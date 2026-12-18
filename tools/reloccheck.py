#!/usr/bin/env python3
"""Check what tools/match.py masks: every relocation in a matched function.

    tools/reloccheck.py [-v] [ADDR|NAME ...] [src/path/file.cpp ...]

match.py compares bytes with the 4 bytes at each relocation masked, so a
function that loads the wrong global, calls the wrong function, writes a
struct field at the wrong offset (the offset is in the masked addend) or uses
the wrong float constant still "matches". This resolves each relocation of
every // FUNCTION and checks the original's operand against it:

  - a function: by exact mangled name, from the TU that defines its
    // FUNCTION or // SYNTHETIC (overloads can't be confused); a STUB, which
    isn't compiled, by name when that name is unique
  - a global: by its // GLOBAL; the same file's annotation wins, and a symbol
    this object defines as a static (header statics: one copy per TU) or a
    function-local static is only looked up in its own file
  - a label in the function's own section (jump tables, case labels)
  - __real@<hex> float/double constants: the original's operand must point
    at those bytes
  - string literals (??_C@..., $SG...): the same bytes up to the NUL; our
    __FILE__ strings are skipped (the build path is never TT's)

For a resolved target the original's dword must be target + addend (DIR32)
or target + addend - (site + 4) (REL32), after following the re-link's
incremental-link thunks. Anything unresolved counts as unverified.
Exit code = number of bad relocations (capped at 255).

The checking is independent of where the original's operands come from: here
they are read from the exe (Exe); tools/manifest.py verify, which runs with no
exe, feeds the same checks from the manifest's recorded operands and the
hashes in tools/symbols/consts.tsv (docs/manifest.md).
"""
import hashlib, re, struct, sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import match  # noqa: E402
import lief, pefile  # noqa: E402

DIR32 = lief.COFF.Relocation.TYPE.I386_DIR32     # lief packs the arch into the value
REL32 = lief.COFF.Relocation.TYPE.I386_REL32
ILT_LO, ILT_HI = 0x401005, 0x402996  # the re-link's 1309 incremental-link jmp thunks
GLOBAL = re.compile(r"//\s*GLOBAL:\s*" + match.MODULE + r"\s+0x([0-9a-fA-F]+)")
CALLCONV = re.compile(r"(?:__cdecl|__stdcall|__thiscall|__fastcall)\s+([\w:~]+)\s*\(")


def sources():
    return sorted(list(match.SRC.rglob("*.cpp")) + list(match.SRC.rglob("*.c")))


def decl_name(line):
    """The declared identifier of a one-line declaration, or None."""
    s = re.sub(r"//.*|/\*.*?\*/", "", line)
    s = match.DECLSPEC.sub(" ", s)
    s = re.split(r"[=;{]", s)[0].strip()
    m = re.search(r"\(\s*\*\s*([A-Za-z_]\w*)\s*\)", s)     # function pointer
    if m:
        return m.group(1)
    s = re.sub(r"\[[^\]]*\]", "", s).strip()
    m = re.search(r"([A-Za-z_][\w:]*)\s*$", s)
    return m.group(1) if m else None


def globals_by_name():
    """({name: {addr}} over all files, {(file, name): {addr}}) from // GLOBAL."""
    glob, local = defaultdict(set), defaultdict(set)
    for src in sources() + sorted(match.SRC.rglob("*.h")):
        lines = src.read_text(errors="ignore").splitlines()
        for i, line in enumerate(lines):
            m = GLOBAL.search(line)
            if not m:
                continue
            for nxt in lines[i + 1:i + 4]:
                if nxt.strip() and not nxt.strip().startswith("//"):
                    n = decl_name(nxt)
                    if n:
                        a = int(m.group(1), 16)
                        glob[n].add(a)
                        local[(src.resolve(), n)].add(a)
                    break
    return glob, local


def data_key(d, raw):
    """Identifier a data symbol is known by: 'name' / 'Class::name'."""
    d = match.untemplate(d)
    if d == raw:                                   # C symbol
        return re.sub(r"@\d+$", "", raw).lstrip("_@")
    if "`" in d:                                   # function-local static: `f'::`2'::name
        return d.rsplit("::", 1)[-1].strip()
    m = re.search(r"\(\s*(?:__\w+\s*)?\*\s*(?:const\s*)?([A-Za-z_][\w:]*)\s*\)\s*\(", d)
    if m:                                          # function-pointer variable
        return m.group(1)
    m = re.search(r"([A-Za-z_][\w:]*)\s*$", d)
    return m.group(1) if m else d


def headers_hash():
    """One hash over every header in src/ and the flag set: any change
    invalidates every cached object (no per-TU include tracking)."""
    h = hashlib.sha1(repr(match.CFLAGS).encode())
    for p in sorted(match.SRC.rglob("*.h")):
        h.update(p.as_posix().encode()); h.update(p.read_bytes())
    return h.hexdigest()


def compile_cached(src, hh):
    """match.compile_tu, skipped when this source and all headers are unchanged."""
    obj = match.BUILD / (src.relative_to(match.SRC).as_posix().replace("/", "__") + ".obj")
    stamp = obj.with_suffix(".key")
    key = hashlib.sha1(hh.encode() + src.read_bytes()).hexdigest()
    if obj.exists() and stamp.exists() and stamp.read_text() == key:
        return obj
    obj = match.compile_tu(src)
    stamp.write_text(key)
    return obj


class TU:
    def __init__(self, src, obj):
        self.src = src
        self.obj = lief.COFF.parse(str(obj))
        self.secs = list(self.obj.sections)
        self.dem = match.demangle(sorted({s.name for s in self.obj.symbols}))
        self.funcs = {self.dem.get(s.name, s.name): s
                      for s in self.obj.symbols if s.type == 32 and s.section_idx > 0}
        self.ann = match.annotations(src)

    def symbol(self, addr, name):
        _, key = match.find({k: None for k in self.funcs}, name, match.SIG.get((self.src, addr)))
        return self.funcs[key]


def digest8(b):
    """What consts.tsv publishes of a float constant or string: 64 bits of sha256."""
    return hashlib.sha256(bytes(b)).hexdigest()[:16]


class Exe:
    """The original's operands, from the exe."""

    def __init__(self):
        self.pe = pefile.PE(str(match.EXE))
        self.base = self.pe.OPTIONAL_HEADER.ImageBase

    def read(self, va, n):
        try:
            return self.pe.get_data(va - self.base, n)
        except Exception:
            return b""

    def operand(self, addr, n, off, rel32):
        """The address the original's operand at addr+off refers to."""
        got = struct.unpack("<I", self.read(addr + off, 4))[0]
        return (got + addr + off + 4 if rel32 else got) & 0xffffffff

    def thunk(self, va):
        """Follow the re-link's incremental-link thunks (jmp rel32) to the target."""
        for _ in range(2):
            b = self.read(va, 5)
            if len(b) < 5 or b[0] != 0xE9 or not (ILT_LO <= va < ILT_HI and (va - ILT_LO) % 5 == 0):
                return va
            va = (va + 5 + struct.unpack_from("<i", b, 1)[0]) & 0xffffffff
        return va

    def holds(self, va, want, tag):
        """None if the original's bytes at va are want, else what is there."""
        have = self.read(va, len(want))
        return None if have == want else f"holds {have[:40].hex() if tag in '48' else repr(have[:40])}"


def literal(secs, sym, addend):
    """Our bytes of a string literal symbol, terminator included."""
    data = bytes(secs[sym.section_idx - 1].content)
    st = sym.value + addend
    if sym.name.startswith("??_C@_1"):             # wide
        k = st
        while k + 1 < len(data) and data[k:k + 2] != b"\0\0":
            k += 2
        return data[st:k + 2]
    end = data.find(b"\0", st)
    return data[st:end + 1 if end >= 0 else len(data)]


class Checker:
    def __init__(self, tus, orig):
        self.orig = orig
        self.glob, self.local = globals_by_name()
        # functions: exact mangled name -> {addr}; STUBs (not compiled) by name
        self.mangled = defaultdict(set)
        self.by_name = defaultdict(set)            # compiled functions by name
        self.mismatch = defaultdict(int)
        for tu in tus:
            for addr, name in tu.ann:
                try:
                    self.mangled[tu.symbol(addr, name).name].add(addr)
                    self.by_name[name].add(addr)
                except LookupError:
                    pass
        self.stubs = defaultdict(set)
        for src in sources():
            for addr, name in match.annotations(src, stubs=True):
                self.stubs[name].add(addr)
        self.stats = defaultdict(int)

    def resolve(self, tu, sym):
        """Expected target address of sym, or a reason it can't be checked."""
        raw, d = sym.name, tu.dem.get(sym.name, sym.name)
        if raw in self.mangled:
            a = self.mangled[raw]
            return next(iter(a)) if len(a) == 1 else "ambiguous"
        m = None if "`" in d else CALLCONV.search(match.untemplate(d))
        cname = re.sub(r"@\d+$", "", raw).lstrip("_@") if d == raw else None
        if m or (cname and (cname in self.by_name or cname in self.stubs)):
            name = m.group(1).lstrip("_") if m else cname
            a = self.by_name.get(name, set()) | self.stubs.get(name, set())
            if len(a) == 1 and name in self.by_name:
                # defined under another mangled name: the caller's prototype
                # disagrees with the definition (C vs C++ linkage, params);
                # same function by its unique name, but a real link would fail
                self.mismatch[name] += 1
            return next(iter(a)) if len(a) == 1 else "ambiguous" if a else "unverified"
        k = data_key(d, raw)
        mine = self.local.get((tu.src.resolve(), k), set())
        if len(mine) > 1:
            return "ambiguous"
        if mine:
            return next(iter(mine))
        if "`" in d or (sym.section_idx > 0 and str(sym.storage_class).endswith("STATIC")):
            return "unverified"                    # a TU-local object: only its own file may name it
        a = self.glob.get(k, set())
        return next(iter(a)) if len(a) == 1 else "ambiguous" if a else "unverified"

    def check(self, tu, addr, name, verbose):
        bad = []
        try:
            fs = tu.symbol(addr, name)
        except LookupError:
            return bad
        sec = tu.secs[fs.section_idx - 1]
        content = bytes(sec.content)
        orig, n = self.orig, len(content) - fs.value
        for r in sec.relocations:
            if r.address < fs.value or r.type not in (DIR32, REL32):
                continue
            sym, off = r.symbol, r.address - fs.value
            addend = struct.unpack_from("<i", content, r.address)[0]
            target = orig.operand(addr, n, off, r.type == REL32)
            if target is None:
                continue                                           # not an operand the original has
            target = orig.thunk(target)
            raw = sym.name
            if sym.section_idx == fs.section_idx:                  # own section
                label, exp = "label", addr + (sym.value - fs.value) + addend
            elif raw.startswith("__real@"):
                want = bytes.fromhex(raw[len("__real@"):])[::-1]
                self.stats["const"] += 1
                why = orig.holds(target - addend, want, str(len(want)))
                if why:
                    bad.append((off, f"{raw}: original points at {target:#x}, which {why}"))
                continue
            elif (raw.startswith("??_C@") or raw.startswith("$SG")) and sym.section_idx > 0:
                want = literal(tu.secs, sym, addend)
                if str(match.ROOT).encode() in want.replace(b"\\", b"/"):
                    self.stats["file"] += 1
                    continue
                self.stats["string"] += 1
                why = orig.holds(target, want, "w" if raw.startswith("??_C@_1") else "s")
                if why:
                    bad.append((off, f"string {want[:40]!r}: original points at {target:#x}, which {why}"))
                continue
            else:
                a = self.resolve(tu, sym)
                if isinstance(a, str):
                    self.stats[a] += 1
                    if verbose:
                        print(f"  {a} {addr:08x}+{off:#x} {tu.dem.get(raw, raw)}")
                    continue
                label, exp = tu.dem.get(raw, raw), a + addend
            self.stats["checked"] += 1
            if target != exp & 0xffffffff:
                bad.append((off, f"{label}: expected {exp & 0xffffffff:#x}, original has {target:#x}"))
        return bad


def main(argv):
    match.BUILD = match.ROOT / "build/reloccheck"  # own objects: may run beside match.py
    verbose = "-v" in argv
    only, only_names = match.parse_selectors(argv)
    files = {Path(a).resolve() for a in argv if a.endswith((".c", ".cpp"))}
    # every TU with a FUNCTION is compiled: the mangled-name map needs them all
    hh = headers_hash()
    tus = [TU(src, compile_cached(src, hh)) for src in sources()
           if re.search(r"//\s*(FUNCTION|SYNTHETIC):", src.read_text(errors="ignore"))]
    ck = Checker(tus, Exe())
    nbad, funcs = 0, set()
    for tu in tus:
        if files and tu.src.resolve() not in files:
            continue
        for addr, name in tu.ann:
            if (only or only_names) and not (addr in only or name in only_names
                                             or name.split("::")[-1] in only_names):
                continue
            for off, msg in ck.check(tu, addr, name, verbose):
                print(f"BAD  {addr:08x}+{off:#05x}  {name}: {msg}   [{tu.src.relative_to(match.ROOT)}]")
                nbad += 1
                funcs.add(addr)
    s = ck.stats
    print(f"\n{s['checked']} symbol, {s['const']} constant, {s['string']} string relocations checked; "
          f"{s['unverified']} unverified, {s['ambiguous']} ambiguous, {s['file']} __FILE__ skipped; "
          f"{nbad} bad in {len(funcs)} function(s)")
    if ck.mismatch:
        print(f"{sum(ck.mismatch.values())} calls to {len(ck.mismatch)} functions use a prototype "
              f"that disagrees with the definition (a full link would fail): "
              + ", ".join(sorted(ck.mismatch)[:12]) + (" ..." if len(ck.mismatch) > 12 else ""))
    return nbad


if __name__ == "__main__":
    sys.exit(min(main(sys.argv[1:]), 255))
