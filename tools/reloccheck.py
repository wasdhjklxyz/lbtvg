#!/usr/bin/env python3
"""Check what tools/match.py masks: every relocation in a matched function.

    tools/reloccheck.py [-v] [ADDR|NAME ...] [src/path/file.cpp ...]

match.py compares bytes with the 4 bytes at each relocation masked, so a
function that loads the wrong global, calls the wrong function or uses the
wrong float constant still "matches". This resolves each relocation of every
// FUNCTION and checks the original's operand against it:

  - a symbol with a known address (// FUNCTION, STUB, SYNTHETIC or GLOBAL in
    src/; a GLOBAL in the same file wins, so per-TU statics work): the
    original's dword must be target + addend (DIR32) or
    target + addend - (site + 4) (REL32)
  - a label in the function's own section (jump tables, case labels): same,
    with the function's own address as the base
  - __real@<hex> float/double constants: the original's operand must point
    at those bytes
  - string literals (??_C@..., $SG...): the original's operand must point at
    the same bytes up to and including the NUL

Anything else (an extern nobody annotated, a TU-local static without a
GLOBAL) is counted as unverified. Exit code = number of bad relocations.
"""
import re, struct, sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import match  # noqa: E402
import lief, pefile  # noqa: E402

match.BUILD = match.ROOT / "build/reloccheck"  # own objects: may run beside match.py
DIR32 = lief.COFF.Relocation.TYPE.I386_DIR32     # lief packs the arch into the value
REL32 = lief.COFF.Relocation.TYPE.I386_REL32
ILT_LO, ILT_HI = 0x401005, 0x402996  # the re-link's 1309 incremental-link jmp thunks
GLOBAL = re.compile(r"//\s*GLOBAL:\s*" + match.MODULE + r"\s+0x([0-9a-fA-F]+)")
ALT = re.compile(r"//\s*(?:STUB|SYNTHETIC):\s*" + match.MODULE + r"\s+0x([0-9a-fA-F]+)")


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


def known_addresses():
    """({name: {addr}} over all files, {(file, name): {addr}} for GLOBALs)."""
    glob, local = defaultdict(set), defaultdict(set)
    for src in sorted(list(match.SRC.rglob("*.c")) + list(match.SRC.rglob("*.cpp"))
                      + list(match.SRC.rglob("*.h"))):
        if src.suffix != ".h":
            for a, n in match.annotations(src) + match.annotations(src, stubs=True):
                glob[n].add(a)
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


def sym_key(dem, raw):
    """Identifier a relocation symbol is known by: 'Name' / 'Class::name'."""
    d = match.untemplate(dem.get(raw, raw))
    if d == raw:                                   # C symbol: _name, _name@N, @name@N
        return re.sub(r"@\d+$", "", raw).lstrip("_@")
    if "`" in d:                                   # function-local static: `f'::`2'::name
        return d.rsplit("::", 1)[-1].strip()
    m = re.search(r"\(\s*(?:__\w+\s*)?\*\s*(?:const\s*)?([A-Za-z_][\w:]*)\s*\)\s*\(", d)
    if m:                                          # function-pointer data
        return m.group(1)
    m = re.search(r"(?:__cdecl|__stdcall|__thiscall|__fastcall)\s+([\w:~]+)\s*\(", d)
    if m:                                          # function
        return m.group(1).lstrip("_")
    m = re.search(r"([A-Za-z_][\w:]*)\s*$", d)
    return m.group(1) if m else d


def thunk(pe, base, va):
    """Follow the re-link's incremental-link thunks (jmp rel32) to the target."""
    for _ in range(2):
        try:
            b = pe.get_data(va - base, 5)
        except Exception:
            return va
        if len(b) < 5 or b[0] != 0xE9 or not (ILT_LO <= va < ILT_HI and (va - ILT_LO) % 5 == 0):
            return va
        va = (va + 5 + struct.unpack_from("<i", b, 1)[0]) & 0xffffffff
    return va


def string_at(pe, base, va, n):
    try:
        return pe.get_data(va - base, n)
    except Exception:
        return b""


def check_tu(src, ann, pe, base, glob, local, verbose):
    o = lief.COFF.parse(str(match.compile_tu(src)))
    secs = list(o.sections)
    syms = list(o.symbols)
    fsyms = [s for s in syms if s.type == 32 and s.section_idx > 0]
    names = {s.name for s in syms}
    dem = match.demangle(sorted(names))
    funcs = {dem.get(s.name, s.name): s for s in fsyms}
    stats = defaultdict(int)
    bad = []
    for addr, name in ann:
        try:
            _, key = match.find({k: None for k in funcs}, name, match.SIG.get((src, addr)))
        except LookupError:
            continue
        fs = funcs[key]
        sec = secs[fs.section_idx - 1]
        content = bytes(sec.content)
        for r in sec.relocations:
            if r.address < fs.value or r.type not in (DIR32, REL32):
                continue
            sym = r.symbol
            off = r.address - fs.value
            site = addr + off
            addend = struct.unpack_from("<i", content, r.address)[0]
            got = struct.unpack("<I", pe.get_data(site - base, 4))[0]
            as_target = (got if r.type == DIR32 else (got + site + 4)) & 0xffffffff
            as_target = thunk(pe, base, as_target)
            what = None
            raw = sym.name
            if sym.section_idx == fs.section_idx:                   # own section
                exp = addr + (sym.value - fs.value) + addend
                what = ("label", exp)
            elif raw.startswith("__real@"):
                hx = raw[len("__real@"):]
                val = bytes.fromhex(hx)[::-1]
                ok = string_at(pe, base, as_target - addend, len(val)) == val
                stats["const"] += 1
                if not ok:
                    bad.append((addr, name, off, f"{raw}: original points at {as_target:#x}, "
                                f"which holds {string_at(pe, base, as_target - addend, len(val)).hex()}"))
                continue
            elif (raw.startswith("??_C@") or raw.startswith("$SG")) and sym.section_idx > 0:
                ssec = bytes(secs[sym.section_idx - 1].content)
                st = sym.value + addend
                end = ssec.find(b"\0", st)
                want = ssec[st:end + 1 if end >= 0 else len(ssec)]
                if raw.startswith("??_C@_1"):                       # wide string: up to L'\0'
                    k = st
                    while k + 1 < len(ssec) and ssec[k:k + 2] != b"\0\0":
                        k += 2
                    want = ssec[st:k + 2]
                if str(match.ROOT).encode() in want.replace(b"\\", b"/"):
                    stats["file"] += 1                  # our __FILE__ is never TT's path
                    continue
                have = string_at(pe, base, as_target, len(want))
                stats["string"] += 1
                if have != want:
                    bad.append((addr, name, off, f"string {want[:40]!r}: original points at "
                                f"{as_target:#x} = {have[:40]!r}"))
                continue
            else:
                k = sym_key(dem, raw)
                mine = local.get((src.resolve(), k), set())
                if len(mine) > 1:                 # same-named statics in one file
                    stats["ambiguous"] += 1
                    continue
                a = next(iter(mine)) if mine else None
                # defined in this object as a static (header statics have one
                # copy per TU), or a function-local static: only this file's
                # annotation may name it
                tu_static = ("`" in dem.get(raw, "") or
                             sym.section_idx > 0 and str(sym.storage_class).endswith("STATIC"))
                if a is None and not tu_static:
                    cands = glob.get(k, set())
                    if len(cands) == 1:
                        a = next(iter(cands))
                    elif len(cands) > 1:
                        stats["ambiguous"] += 1
                        if verbose:
                            print(f"  ambiguous {k}: {sorted(hex(c) for c in cands)}")
                        continue
                if a is None:
                    stats["unverified"] += 1
                    if verbose:
                        print(f"  unverified {addr:08x}+{off:#x} {k}")
                    continue
                what = (k, a + addend)
            label, exp = what
            stats["checked"] += 1
            if as_target != exp & 0xffffffff:
                bad.append((addr, name, off, f"{label}: expected {exp & 0xffffffff:#x}, "
                            f"original has {as_target:#x}"))
    return stats, bad


def main(argv):
    verbose = "-v" in argv
    only, only_names = match.parse_selectors(argv)
    files = {Path(a).resolve() for a in argv if a.endswith((".c", ".cpp"))}
    pe = pefile.PE(str(match.EXE))
    base = pe.OPTIONAL_HEADER.ImageBase
    glob, local = known_addresses()
    total = defaultdict(int)
    allbad = []
    for src in sorted(list(match.SRC.rglob("*.cpp")) + list(match.SRC.rglob("*.c"))):
        if files and src.resolve() not in files:
            continue
        ann = [(a, n) for a, n in match.annotations(src)
               if (not only and not only_names) or a in only or n in only_names
               or n.split("::")[-1] in only_names]
        if not ann:
            continue
        stats, bad = check_tu(src, ann, pe, base, glob, local, verbose)
        for k, v in stats.items():
            total[k] += v
        for addr, name, off, msg in bad:
            print(f"BAD  {addr:08x}+{off:#05x}  {name}: {msg}   [{src.relative_to(match.ROOT)}]")
        allbad += bad
    print(f"\n{total['checked']} symbol, {total['const']} constant, {total['string']} string "
          f"relocations checked; {total['unverified']} unverified, {total['ambiguous']} ambiguous, "
          f"{total['file']} __FILE__ skipped; {len(allbad)} bad in "
          f"{len({(a, n) for a, n, _, _ in allbad})} function(s)")
    return len(allbad)


if __name__ == "__main__":
    sys.exit(min(main(sys.argv[1:]), 255))
