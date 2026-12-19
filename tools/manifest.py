#!/usr/bin/env python3
"""Match manifest: check matches without the exe (CI, or anyone without one).

    tools/manifest.py generate              write tools/symbols/manifest.tsv (needs orig/)
    tools/manifest.py verify [-s] [file...] compile src/ and check every // FUNCTION:
                                            against the manifest (needs VC8, not the
                                            exe); -s also reports // STUB:s.
                                            Exit code = number of mismatches.

docs/manifest.md says for humans what the manifest publishes and what it
proves. One line per plausible (start, length) of a function in the game:

    addr  len  hash  relocs  values

  hash    sha256 (first 128 bits) of the original's `len` bytes with every
          operand listed in relocs/values zeroed
  relocs  off:target of operands that must be relocations in a match (call
          and jump targets leaving the function, switch jump-table entries)
  values  off:value of operands that may be an address or a constant
          (immediates and displacements inside the image)

The exe has no relocation table, so these are inferred from the original
alone. A candidate (our compiled function, relocation offsets C) passes when

    len(code) == len,  relocs <= C <= relocs | values,
    hash(code with relocs and values zeroed) == hash,
    every value not in C is exactly the recorded value.

Same verdict as tools/match.py (same bytes under the relocations), plus
relocations must sit exactly on the original's operands, plus the length must
be one the original's code allows (see ends()). A wrong inference can only
reject a correct match, never accept a wrong one.

A full verify also resolves each relocation's target without the exe and
compares it with the recorded operand (reloccheck.Checker, fed by Recorded;
floats and strings by the hashes in tools/symbols/consts.tsv), and checks that
no two files' matched address ranges interleave (verify_layout).
"""
import bisect, hashlib, os, re, sys
from collections import namedtuple
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import match  # noqa: E402
import reloccheck  # noqa: E402
from reloccheck import digest8  # noqa: E402
from capstone import Cs, CS_ARCH_X86, CS_MODE_32  # noqa: E402
from capstone.x86 import X86_OP_IMM, X86_OP_MEM  # noqa: E402

ROOT = match.ROOT
MANIFEST = ROOT / "tools/symbols/manifest.tsv"
CONSTS = ROOT / "tools/symbols/consts.tsv"
PAD = (0xCC, 0x90)
STRMAX = 0x1000       # longest string or constant run hashed in consts.tsv
MAXLEN = 0x8000       # longest region considered for a strong start
MAXLEN_WEAK = 0x2000  # same, for starts only weak signals point at

MD = Cs(CS_ARCH_X86, CS_MODE_32)
MD.detail = True
MD.skipdata = True  # keep going over bytes that don't decode (tables, padding)


def digest(b):
    return hashlib.sha256(bytes(b)).hexdigest()[:32]


def masked(code, offs):
    b = bytearray(code)
    for o in offs:
        b[o:o + 4] = b"\0\0\0\0"
    return b


# --- reading the original -----------------------------------------------------------
Insn = namedtuple("Insn", "off size mnem branch imm disp table short")
# imm/disp: (offset in function, 32-bit value); table: jmp [reg*4 + table];
# short: target of a rel8 jump


def decode(region, addr):
    """What we need from each decoded instruction (a region is decoded once)."""
    out = []
    for i in MD.disasm(region, addr):
        if i.id == 0:
            continue
        off, m = i.address - addr, i.mnemonic
        branch = m == "call" or m.startswith(("j", "loop"))
        imm = disp = short = None
        table = False
        for op in i.operands:
            if op.type == X86_OP_IMM and i.imm_size == 1 and branch:
                short = op.imm & 0xFFFFFFFF
            if op.type == X86_OP_IMM and i.imm_size == 4:
                imm = (off + i.imm_offset, op.imm & 0xFFFFFFFF)
            elif op.type == X86_OP_MEM and i.disp_size == 4:
                disp = (off + i.disp_offset, op.mem.disp & 0xFFFFFFFF)
                table = m == "jmp" and bool(op.mem.index) and op.mem.scale == 4
        out.append(Insn(off, i.size, m, branch, imm, disp, table, short))
    return out


def layout(insns, addr, n):
    """(instructions before the data, data offset, jump-table offsets) for length n.

    Switch tables sit after a function's code, so everything from the first
    in-function data reference on is data, not instructions.
    """
    data_at, tables = n, []
    for i in insns:
        if i.off >= data_at:
            break
        if i.disp and addr + i.off < i.disp[1] < addr + n:
            data_at = min(data_at, i.disp[1] - addr)
            if i.table:
                tables.append(i.disp[1] - addr)
    return [i for i in insns if i.off < data_at and i.off + i.size <= n], data_at, tables


def operands(code, insns, addr, img):
    """({offset: target} that must be relocations, {offset: value} that may be)."""
    lo, hi = img
    n, end = len(code), addr + len(code)
    body, _, tables = layout(insns, addr, n)
    relocs, values = {}, {}
    for i in body:
        if i.imm:
            so, v = i.imm
            if i.branch:
                if i.mnem == "call" or not (addr <= v < end):
                    relocs[so] = v
            elif lo <= v < hi:
                values[so] = v
        if i.disp and lo <= i.disp[1] < hi:
            values[i.disp[0]] = i.disp[1]
    for t in tables:  # jump-table entries: addresses inside the function
        while t + 4 <= n and addr <= (v := int.from_bytes(code[t:t + 4], "little")) < end:
            relocs[t] = v
            values.pop(t, None)
            t += 4
    return ({o: v for o, v in relocs.items() if o + 4 <= n},
            {o: v for o, v in values.items() if o + 4 <= n})


# --- generate --------------------------------------------------------------------
def text_bounds(pe, base):
    s = next(s for s in pe.sections if s.Name.rstrip(b"\0") == b".text")
    return base + s.VirtualAddress, base + s.VirtualAddress + s.Misc_VirtualSize


# Which signals end the region of the start before them. Cutting can only
# make a correct match fail (its length is lost), never let a wrong one pass,
# so this is tuned by measurement: tools/manifest.py verify over src/.
# Data pointers don't cut: SEH scope tables point at __except blocks inside
# functions.
CUTS = ("ghidra", "call", "ilt", "post-int3", "extra")
ILT = (0x401005, 0x402996)  # the re-link's incremental-link jmp thunks


def starts(pe, base):
    """(ghidra sizes, {signal: starts}, end of .text), from the exe alone.

    Signals: ghidra's functions (tools/symbols/functions.tsv), call targets,
    incremental-link thunk targets, code after int3 padding, pointers in data
    (vtables, callback tables), address immediates (callbacks), jmp rel32
    targets, code right after a ret, and tools/symbols/starts.txt (starts
    none of these find). Game functions are 16-aligned (the CRT's and the
    thunks aren't, and calls to them don't cut), so other signals only count
    when aligned. src/
    annotations are deliberately not used: the manifest must cover functions
    nobody has annotated yet, and a PR must not decide what it's checked against.
    """
    ghidra = {}
    for line in open(ROOT / "tools/symbols/functions.tsv"):
        if not line.startswith("#"):
            a, s, _ = line.rstrip("\n").split("\t")
            ghidra[int(a, 16)] = int(s)
    lo, hi = text_bounds(pe, base)
    text = pe.get_data(lo - base, hi - lo)
    ok = lambda v: lo <= v < hi and v % 16 == 0  # noqa: E731
    sig = {k: set() for k in ("call", "ilt", "jmp", "imm", "after-ret", "post-int3", "data", "extra")}
    # ghidra's unaligned starts outside the thunks are catch blocks inside
    # functions: starts, but they must not cut their parent
    sig["ghidra"] = {a for a in ghidra if lo <= a < hi and (a % 16 == 0 or ILT[0] <= a < ILT[1])}
    sig["catch"] = {a for a in ghidra if lo <= a < hi} - sig["ghidra"]
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.skipdata = True
    before_pad, run, prev = None, 0, None  # instruction before the int3 run, its length
    for a, size, mnem, _ in md.disasm_lite(text, lo):
        o = a - lo
        # code after int3 padding (decoded int3s: a 0xcc can be an operand
        # byte). Inside a function VC8 puts one int3 behind a call that never
        # returns, so a single int3 after a call is not padding.
        if prev == "int3" and mnem not in ("int3", "nop") and ok(a) and not (before_pad == "call" and run == 1):
            sig["post-int3"].add(a)
        if mnem == "int3":
            before_pad, run = (prev, 1) if prev != "int3" else (before_pad, run + 1)
        prev = mnem
        if size == 5 and text[o] in (0xE8, 0xE9):  # call / jmp rel32
            t = (a + 5 + int.from_bytes(text[o + 1:o + 5], "little", signed=True)) & 0xFFFFFFFF
            if lo <= t < hi and (t % 16 == 0 or ILT[0] <= t < ILT[1]):
                sig["call" if text[o] == 0xE8 else "ilt" if ILT[0] <= a < ILT[1] else "jmp"].add(t)
        elif size >= 5:  # push/mov offset fn
            v = int.from_bytes(text[o + size - 4:o + size], "little")
            if ok(v):
                sig["imm"].add(v)
        if mnem == "ret" and ok(a + size):
            sig["after-ret"].add(a + size)
    for s in pe.sections:
        if s.Name.rstrip(b"\0") in (b".rdata", b".data", b"CONST"):
            d = s.get_data()
            for o in range(0, len(d) - 3, 4):
                v = int.from_bytes(d[o:o + 4], "little")
                if ok(v):
                    sig["data"].add(v)
    for line in open(ROOT / "tools/symbols/starts.txt"):
        line = line.split("#", 1)[0].strip()
        if line:
            sig["extra"].add(int(line, 16))
    return ghidra, sig, hi


def ends(region, insns, addr, starts_set, gbytes, capped):
    """Lengths the function at addr could have, inside its region.

    Candidates: VC8 16-aligns functions with int3 padding, so a function ends
    where padding runs to the next 16-byte boundary, flush against a 16-aligned
    neighbour after ret/jmp, or after the int3 VC8 puts behind a call that never
    returns. In code an end must be an instruction boundary (a 0x90 or 0xcc
    inside an instruction is not padding); in a trailing data table any byte.
    The region's end counts only if a start is there (capped: it isn't).

    A candidate is then dropped if it can't be the whole function:
    - code before it branches or points into the cut-off rest of the region,
      except to a known start there (a tail jump to the next function);
    - at a ghidra start, the original's bytes after it up to ghidra's size
      (gbytes, read past the region if need be) aren't all padding
      (tools/match.py's rule).
    """
    n = len(region)

    def pads_to_boundary(e):
        stop = min(n, e + (-(addr + e) % 16))
        return e < stop and all(b in PAD for b in region[e:stop])

    body, data_at, _ = layout(insns, addr, n)
    cand = set()
    for i in body:
        e = i.off + i.size
        if e >= n:
            if e == n and not capped and i.mnem in ("ret", "jmp"):  # never padding: VC8 doesn't emit it
                cand.add(e)
            continue
        if i.mnem not in ("int3", "nop") and region[e] in PAD and pads_to_boundary(e):
            cand.add(e)
        if i.mnem in ("ret", "jmp") and (addr + e) % 16 == 0:
            cand.add(e)
        if i.mnem == "call" and region[e] == 0xCC:
            cand.add(e + 1)
    for e in range(data_at + 1, n + 1):  # trailing data table: byte level
        if region[e - 1] in PAD:
            continue
        if (e == n and not capped) or pads_to_boundary(e) or \
                (e < n and (addr + e) % 16 == 0 and (region[e] in PAD or addr + e in starts_set)):
            cand.add(e)

    # (offset of the referencing instruction, target) for references, short
    # jumps included, that stay inside the region and don't land on a known
    # start. Past the region they prove nothing: VC8 jumps into its neighbours.
    refs = [(i.off, v) for i in body for v in (i.imm and i.imm[1], i.disp and i.disp[1], i.short)
            if v and addr < v < addr + n and v not in starts_set]
    out = []
    for e in sorted(c for c in cand if 0 < c <= n):
        if gbytes and e < len(gbytes) and any(b not in PAD for b in gbytes[e:]):
            continue
        if any(off < e <= v - addr for off, v in refs):
            continue
        out.append(e)
    return out


def generate():
    import pefile
    pe = pefile.PE(str(match.EXE), fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    img = (base, base + pe.OPTIONAL_HEADER.SizeOfImage)
    ghidra, sig, text_hi = starts(pe, base)
    cut = sorted(set().union(*(sig[k] for k in CUTS)))
    every = set().union(*sig.values())
    rows = found = 0
    targets = set()  # addresses operands point at, for consts.tsv
    with open(MANIFEST, "w") as out:
        out.write("# addr\tlen\thash\trelocs (off:target)\tvalues (off:value)   what this is: docs/manifest.md; "
                  "regenerate: tools/manifest.py generate\n")
        for a in sorted(every):
            k = bisect.bisect_right(cut, a)
            nxt = cut[k] if k < len(cut) else text_hi
            cap = MAXLEN if a in ghidra else MAXLEN_WEAK
            region = pe.get_data(a - base, min(nxt - a, cap))
            capped = nxt - a > cap
            insns = decode(region, a)
            gbytes = pe.get_data(a - base, ghidra[a]) if a in ghidra else None
            ns = ends(region, insns, a, every, gbytes, capped)
            found += bool(ns)
            for n in ns:
                code = region[:n]
                r, v = operands(code, insns, a, img)
                h = digest(masked(code, set(r) | set(v)))
                targets.update(v.values())
                out.write(f"{a:x}\t{n}\t{h}\t" + ",".join(f"{o:x}:{x:x}" for o, x in sorted(r.items())) + "\t"
                          + ",".join(f"{o:x}:{x:x}" for o, x in sorted(v.items())) + "\n")
                rows += 1
    print(f"manifest: {rows} entries for {found} of {len(every)} possible function starts -> {MANIFEST.relative_to(ROOT)}")
    write_consts(pe, base, targets)


def write_consts(pe, base, targets):
    """Hashes of what read-only data operands point at, for reloccheck's float
    constants and string literals: the bytes themselves stay out of the repo.
    One line per (address, kind): 4/8 = that many bytes (float, double),
    s/w = a NUL-terminated (narrow/wide) string, terminator included."""
    secs = [(base + s.VirtualAddress, base + s.VirtualAddress + s.Misc_VirtualSize) for s in pe.sections
            if s.Name.rstrip(b"\0") in (b".rdata", b"CONST")]
    n = 0
    with open(CONSTS, "w") as out:
        out.write("# addr\tkind\thash   what this is: docs/manifest.md; regenerate: tools/manifest.py generate\n")
        for a in sorted(t for t in targets if any(lo <= t < hi for lo, hi in secs)):
            hi = next(hi for lo, hi in secs if lo <= a < hi)
            data = pe.get_data(a - base, min(hi - a, STRMAX))
            want = {"4": data[:4], "8": data[:8]}
            if (k := data.find(b"\0")) >= 0:
                want["s"] = data[:k + 1]
            for k in range(0, len(data) - 1, 2):
                if data[k:k + 2] == b"\0\0":
                    want["w"] = data[:k + 2]
                    break
            for kind, b in want.items():
                if len(b) >= (int(kind) if kind.isdigit() else 1):
                    out.write(f"{a:x}\t{kind}\t{digest8(b)}\n")
                    n += 1
    print(f"manifest: {n} constants -> {CONSTS.relative_to(ROOT)}")


# --- verify ----------------------------------------------------------------------
def parse_pairs(s):
    return {int(o, 16): int(x, 16) for o, x in (p.split(":") for p in s.split(",") if p)}


def load():
    man = {}
    for line in open(MANIFEST):
        if line.startswith("#"):
            continue
        a, n, h, r, v = line.rstrip("\n").split("\t")
        man.setdefault(int(a, 16), {})[int(n)] = (h, parse_pairs(r), parse_pairs(v))
    return man


class Recorded:
    """The original's operands as the manifest records them (reloccheck.Exe's
    counterpart for runs without the exe)."""

    def __init__(self, man):
        self.man = man
        # the incremental-link thunks (5-byte jmp rel32): a row there may run on
        # over several of them, each recorded as a call/jump target at off+1
        self.thunks = {a + o - 1: t for a, es in man.items() if reloccheck.ILT_LO <= a < reloccheck.ILT_HI
                       for _, r, _ in es.values() for o, t in r.items()}
        self.consts = {}
        for line in open(CONSTS):
            if not line.startswith("#"):
                a, kind, h = line.rstrip("\n").split("\t")
                self.consts[int(a, 16), kind] = h

    def operand(self, addr, n, off, rel32):
        e = self.man.get(addr, {}).get(n)
        return e and e[1].get(off, e[2].get(off))  # a call/jump's target, or an operand's value

    def thunk(self, va):
        for _ in range(2):
            va = self.thunks.get(va, va)
        return va

    def holds(self, va, want, tag):
        h = self.consts.get((va, tag))
        if h is None:
            return "isn't read-only data the original uses that way"
        return None if h == digest8(want) else "hashes differently"


def check(entries, code, relocs):
    """None if the candidate matches, else why not."""
    if not entries:
        return "no manifest entry at this address"
    e = entries.get(len(code))
    if not e:
        return f"{len(code)} B; the original's could be {' or '.join(map(str, sorted(entries)))} B"
    h, r, v = e
    c = set(relocs)
    if set(r) - c:
        return "the original calls/jumps out at " + ", ".join(f"+{o:#x}" for o in sorted(set(r) - c)) + "; yours doesn't"
    if c - set(r) - set(v):
        return "relocation where the original has none: " + ", ".join(f"+{o:#x}" for o in sorted(c - set(r) - set(v)))
    if digest(masked(code, set(r) | set(v))) != h:
        return "bytes differ"
    for o, x in sorted(v.items()):
        got = int.from_bytes(code[o:o + 4], "little")
        if o not in c and got != x:
            return f"operand at +{o:#x} is {got:#x}, the original's is {x:#x}"
    return None


# Source that CI compiles. File names reach a compiler command line, so keep
# them boring. Hand-written machine code (inline asm, _emit, naked functions,
# custom code sections) would "match" without being decompiled and would put
# the game's code into the repo, so it is refused here, not left to review.
SAFE_PATH = re.compile(r"[A-Za-z0-9_./-]+")
LOOSE = re.compile(r"//\s*(FUNCTION|STUB|SYNTHETIC):\s*" + match.MODULE + r"\s+0x([0-9a-fA-F]+)")  # = progress.py
FORBIDDEN = re.compile(r"\b(?:__asm|_asm|_emit|naked|code_seg|alloc_text|allocate)\b")
# Third-party code the game really was built from, asm and all. Pinned by
# content: an edit to one of these files is checked like any other file.
ALLOWED = {
    "src/lib/libvorbis/lib/os.h":  # libvorbis 1.2.0 vorbis_ftoi (x87 fistp)
        "1b83550e5e4f2f5ebe0cf5e2c2fa8a163b4b56710a59194bbb4f70e29422fafd",
}


TRIGRAPH = {"??=": "#", "??/": "\\", "??'": "^", "??(": "[", "??)": "]", "??!": "|", "??<": "{", "??>": "}", "??-": "~"}
LINE_DIRECTIVE = re.compile(r"^\s*#\s*(?:line\b|\d)", re.M)


def as_compiled(text):
    """text after translation phases 1-2 (VC8 still does trigraphs), so a
    check can't be dodged with ??= or a backslash-newline."""
    text = re.sub(r"\?\?[=/'()!<>-]", lambda m: TRIGRAPH[m.group()], text)
    return re.sub(r"\\\r?\n", "", text)


def lint(src):
    rel = src.relative_to(ROOT).as_posix()
    if not SAFE_PATH.fullmatch(rel):
        return f"{rel}: file names may only use A-Z a-z 0-9 _ . / -"
    if ALLOWED.get(rel) == hashlib.sha256(src.read_bytes()).hexdigest():
        return None
    text = as_compiled(src.read_text(errors="replace"))
    # lint_expanded() trusts the preprocessor's idea of which file a line
    # came from; #line would let source claim to be a system header
    if LINE_DIRECTIVE.search(text):
        return f"{rel}: #line isn't allowed in src/"
    for k, line in enumerate(text.splitlines(), 1):
        if FORBIDDEN.search(line.split("//", 1)[0]):
            return f"{rel}:{k}: inline asm, naked functions and custom code sections aren't allowed in src/"
    # tools/progress.py counts every annotation it sees, so each one must be
    # one this check compiles and verifies
    loose = sorted(int(a, 16) for _, a in LOOSE.findall(text))
    if loose and src.suffix not in (".c", ".cpp"):
        return f"{rel}: annotations go in the .c/.cpp that defines the function"
    if loose and loose != sorted(a for a, _ in match.annotations(src) + match.annotations(src, stubs=True)):
        return f"{rel}: an annotation isn't attached to a function (or a // SYNTHETIC: has no name)"
    # an address the manifest has no entry for is no function start it knows:
    # a // FUNCTION: there can't be verified, a // STUB: can never be promoted,
    # and tools/progress.py has no size for either
    unknown = [a for a in loose if a not in known_starts()]
    if unknown:
        return (f"{rel}: 0x{unknown[0]:08x} is not a function start in the manifest; fix the address, or "
                "add it to tools/symbols/starts.txt and regenerate (docs/manifest.md)")
    return None


_STARTS = None


def known_starts():
    global _STARTS
    if _STARTS is None:
        _STARTS = set(load())
    return _STARTS


def on_disk(path):
    """Where a path cl reports really is: cl lowercases some paths and wibo
    opens them case-insensitively, so match each component that way and
    resolve symlinks as we go. None if it can't be found."""
    cur = "/"
    for c in Path(path).parts[1:]:
        nxt = os.path.join(cur, c)
        if c not in (".", "..") and not os.path.lexists(nxt):
            try:
                hits = [e for e in os.listdir(cur) if e.lower() == c.lower()]
            except OSError:
                return None
            if len(hits) != 1:
                return None
            nxt = os.path.join(cur, hits[0])
        cur = os.path.realpath(nxt)
    return cur if os.path.exists(cur) else None


def lint_expanded(src):
    """After the preprocessor: every line comes from src/ or the toolchain's
    headers (nothing else on the machine gets read into a build log), and
    lint()'s code check holds for the src/ ones, so a macro can't paste a
    forbidden keyword together. The headers have asm of their own."""
    norm = lambda p: os.path.realpath(p).lower() + "/"  # noqa: E731
    tools = tuple(norm(d) for d in (match.VC8, match.DXSDK, match.WINSDK6))
    root = norm(match.SRC)
    allowed = {norm(ROOT / k) for k in ALLOWED}  # lint() already pinned their content
    rel = src.relative_to(ROOT)
    try:
        lines = match.preprocess(src)
    except LookupError as e:
        return f"{rel}: {e}"
    real = {}  # origin as cl spells it -> where it really is
    for f, line in lines:
        if f not in real:
            real[f] = on_disk(f) if f else None
        if real[f] is None:
            return f"{rel}: includes {f}, which can't be located"
        f = norm(real[f])
        if f.startswith(tools) or f in allowed:
            continue
        if not f.startswith(root):
            return f"{rel}: includes {f[:-1]}, which is outside src/ and the toolchain"
        code = re.sub(r'"(?:\\.|[^"\\])*"', '""', line)  # not inside string literals
        if FORBIDDEN.search(code):
            return f"{rel}: after macros, inline asm / naked / code sections: {line.strip()[:80]}"
    return None


# Files whose matched functions are not one contiguous run of the exe, though
# the linker lays a translation unit out contiguously: the file name came from
# the Mac build and holds functions of several originals, or functions filed
# in the wrong place (measured by the first `make check` of this rule; the
# reason says how bad). Inlines and templates the linker folded away can land
# elsewhere too, and would be listed here with what they are. Each entry is
# debt: split the file, delete the entry (one that no longer interleaves with a
# file outside this table is an error, so the table only shrinks).
LAYOUT_EXEMPT = {
    "src/batman/aiconditions_unk.cpp":
        "323 matched functions in 3 runs of the exe with 219 functions of 2 other files between them",
    "src/batman/cnuconsole_unk.cpp":
        "56 matched functions in 2 runs of the exe with 6 functions of 1 other file between them",
    "src/batman/credits_unk.cpp":
        "23 matched functions in 2 runs of the exe with 55 functions of 1 other file between them",
    "src/batman/gizactions_unk.cpp":
        "44 matched functions in 2 runs of the exe with 17 functions of 1 other file between them",
    "src/batman/hub_unk.cpp":
        "54 matched functions in 2 runs of the exe with 5 functions of 1 other file between them",
    "src/batman/levels_unk.cpp":
        "135 matched functions in 10 runs of the exe with 2926 functions of 125 other files between them",
    "src/batman/nuwin32_unk.cpp":
        "21 matched functions in 2 runs of the exe with 13 functions of 1 other file between them",
    "src/batman/players_unk.cpp":
        "107 matched functions in 10 runs of the exe with 3357 functions of 136 other files between them",
    "src/batman/status_unk.cpp":
        "11 matched functions in 3 runs of the exe with 8 functions of 2 other files between them",
    "src/batman/text_unk.cpp":
        "29 matched functions in 5 runs of the exe with 3093 functions of 139 other files between them",
    "src/batman/unk_00512530.cpp":
        "4 matched functions in 2 runs of the exe with 4 functions of 1 other file between them",
    "src/batman/unk_0053a4b0.cpp":
        "29 matched functions in 2 runs of the exe with 1 functions of 1 other file between them",
    "src/batman/unk_005a63c0.cpp":
        "18 matched functions in 2 runs of the exe with 5 functions of 1 other file between them",
    "src/batman/unk_0067a810.cpp":
        "7 matched functions in 2 runs of the exe with 1 functions of 1 other file between them",
    "src/gameapi/ai/aistate_unk.cpp":
        "71 matched functions in 2 runs of the exe with 69 functions of 1 other file between them",
    "src/gameapi/area_unk.cpp":
        "24 matched functions in 3 runs of the exe with 24 functions of 3 other files between them",
    "src/gameapi/cutscene/gcutscn.cpp":
        "36 matched functions in 2 runs of the exe with 16 functions of 1 other file between them",
    "src/gameapi/doors_unk.cpp":
        "42 matched functions in 3 runs of the exe with 3 functions of 1 other file between them",
    "src/gameapi/gamemessages_unk.cpp":
        "17 matched functions in 2 runs of the exe with 26 functions of 2 other files between them",
    "src/gameapi/gameobjects_unk.cpp":
        "9 matched functions in 5 runs of the exe with 85 functions of 4 other files between them",
    "src/gameapi/gamepads_unk.cpp":
        "54 matched functions in 7 runs of the exe with 100 functions of 8 other files between them",
    "src/gameapi/gizturret_unk.cpp":
        "39 matched functions in 2 runs of the exe with 22 functions of 2 other files between them",
    "src/gameapi/lighting_unk.cpp":
        "45 matched functions in 6 runs of the exe with 25 functions of 5 other files between them",
    "src/gameapi/playeritems_unk.cpp":
        "81 matched functions in 6 runs of the exe with 969 functions of 36 other files between them",
    "src/gameapi/ripples_unk.cpp":
        "21 matched functions in 2 runs of the exe with 11 functions of 1 other file between them",
    "src/gameapi/sfx_unk.cpp":
        "37 matched functions in 7 runs of the exe with 3059 functions of 138 other files between them",
    "src/gameapi/unk_005dfa40.cpp":
        "4 matched functions in 2 runs of the exe with 4 functions of 1 other file between them",
    "src/gameapi/unk_0062d7c0.cpp":
        "4 matched functions in 2 runs of the exe with 7 functions of 1 other file between them",
    "src/gameapi/unk_006334f0.cpp":
        "30 matched functions in 2 runs of the exe with 17 functions of 4 other files between them",
    "src/nu2api/nu3d/nuanim_gen.cpp":
        "41 matched functions in 3 runs of the exe with 295 functions of 11 other files between them",
    "src/nu2api/nu3d/numtl_unk.cpp":
        "27 matched functions in 3 runs of the exe with 553 functions of 19 other files between them",
    "src/nu2api/nu3d/nuprocesscolourfilter_gen.cpp":
        "6 matched functions in 2 runs of the exe with 352 functions of 13 other files between them",
    "src/nu2api/nu3d/unk_0069c890.cpp":
        "4 matched functions in 2 runs of the exe with 6 functions of 1 other file between them",
    "src/nu2api/nu3d/unk_007040c0.cpp":
        "23 matched functions in 2 runs of the exe with 327 functions of 12 other files between them",
    "src/nu2api/nucore/implode_unk.cpp":
        "27 matched functions in 5 runs of the exe with 163 functions of 5 other files between them",
    "src/nu2api/nucore/nucmdline_unk.cpp":
        "13 matched functions in 3 runs of the exe with 238 functions of 7 other files between them",
    "src/nu2api/nucore/nuerror_unk.cpp":
        "20 matched functions in 2 runs of the exe with 6 functions of 1 other file between them",
    "src/nu2api/nucore/numemblk_gen.cpp":
        "8 matched functions in 2 runs of the exe with 230 functions of 8 other files between them",
    "src/nu2api/nucore/nupad_gen.cpp":
        "318 matched functions in 18 runs of the exe with 138 functions of 13 other files between them",
    "src/nu2api/nucore/pc/nufile_pc.cpp":
        "22 matched functions in 2 runs of the exe with 7 functions of 1 other file between them",
    "src/nu2api/nufile/nufpar_com_unk.cpp":
        "10 matched functions in 2 runs of the exe with 90 functions of 2 other files between them",
    "src/nu2api/nufile/nufpar_unk.cpp":
        "6 matched functions in 3 runs of the exe with 83 functions of 5 other files between them",
    "src/nu2api/numath/nuvec_unk.cpp":
        "205 matched functions in 2 runs of the exe with 1 functions of 1 other file between them",
    "src/nu2api/nuportal_unk.cpp":
        "36 matched functions in 3 runs of the exe with 328 functions of 12 other files between them"
        " (its statics VisibilityAbsoluteFour 0x6fd3a0 and VisibilityTransformFour 0x6fd880 sit among"
        " numainfilter's helpers; they only take the original's register convention beside their callers)",
    "src/nu2api/nusound/nusound3_include_unk.cpp":
        "15 matched functions in 2 runs of the exe with 12 functions of 4 other files between them",
}


def layout_violations(placed):
    """[(file, other, [functions of file inside other's range], [functions of
    other inside file's range])] for files whose address ranges overlap.
    placed: {file: [(start, end, name)]}. An overlap always puts a start of
    one file inside the other's range, i.e. a function between its functions."""
    rng = {f: (min(a for a, _, _ in fs), max(e for _, e, _ in fs)) for f, fs in placed.items() if fs}
    order = sorted(rng, key=rng.get)
    out = []
    for i, f in enumerate(order):
        for g in order[i + 1:]:
            if rng[g][0] >= rng[f][1]:
                break
            inside = lambda x, y: [(a, n) for a, _, n in placed[x] if rng[y][0] <= a < rng[y][1]]  # noqa: E731
            out.append((f, g, inside(f, g), inside(g, f)))
    return out


def verify_layout(placed):
    """Problems with where the matched functions of each file sit."""
    live = {f: fs for f, fs in placed.items() if f not in LAYOUT_EXEMPT}
    probs = []
    for f, g, fin, gin in layout_violations(live):
        show = lambda xs: ", ".join(f"{n} {a:#x}" for a, n in xs[:3]) + (f" (+{len(xs) - 3})" if len(xs) > 3 else "")  # noqa: E731
        probs.append(f"{f} and {g} interleave: " + "; ".join(
            m for m in (fin and f"{f}'s {show(fin)} lie in {g}'s range", gin and f"{g}'s {show(gin)} lie in {f}'s range") if m))
    for f, why in LAYOUT_EXEMPT.items():
        if f in placed and not any(f in (a, b) for a, b, _, _ in layout_violations(
                {k: v for k, v in placed.items() if k == f or k not in LAYOUT_EXEMPT})):
            probs.append(f"{f} no longer interleaves with another file: delete its LAYOUT_EXEMPT entry")
    return probs


def verify(argv):
    stubs = "-s" in argv
    files = {Path(a).resolve() for a in argv if a.endswith((".c", ".cpp"))}
    man = load()
    good = bad = stub_good = stub_bad = 0
    fails = []
    every = sorted(match.SRC.rglob("*"))
    for src in every:  # lint first, headers included: they get compiled too
        # a symlink could pull any file on the machine into a build log
        why = f"{src.relative_to(ROOT)}: no symlinks in src/" if src.is_symlink() else lint(src) if src.is_file() else None
        if why:
            bad += 1
            fails.append((0, "-", src.relative_to(ROOT), why))
            print(f"LINT  {why}")
    srcs = [] if bad else [p for p in every if p.suffix in (".c", ".cpp")]  # never compile a refused tree
    placed = {}  # file -> [(start, end, name)] of the matched functions
    built = []   # (TU, [(addr, name)] that matched): relocation targets are checked once every TU exists
    for src in srcs:
        if files and src.resolve() not in files:
            continue
        ann = [(a, n, False) for a, n in match.annotations(src)]
        if stubs:
            ann += [(a, n, True) for a, n in match.annotations(src, stubs=True)]
        if not ann:
            continue
        rel = src.relative_to(ROOT)
        why = lint_expanded(src)
        if why:
            bad += 1
            fails.append((0, "-", rel, why))
            print(f"LINT  {why}")
            continue
        obj = match.compile_tu(src)
        objf = match.functions_in_obj(obj)
        ok = []
        for addr, name, is_stub in ann:
            try:
                (code, relocs), _ = match.find(objf, name, match.SIG.get((src, addr)))
                why = check(man.get(addr), code, relocs)
            except LookupError as e:
                why = str(e)
            if is_stub:
                stub_good += why is None
                stub_bad += why is not None
                if why is None:
                    print(f"STUB-MATCH {addr:08x} {name} (change // STUB: to // FUNCTION:)   [{rel}]")
                continue
            if why is None:
                good += 1
                ok.append((addr, name))
                placed.setdefault(rel.as_posix(), []).append((addr, addr + len(code), name))
            else:
                bad += 1
                fails.append((addr, name, rel, why))
                print(f"DIFF  {addr:08x} {name}: {why}   [{rel}]")
        built.append((src, obj, ok))
    if not files and not bad:  # whole-tree checks: they need every file
        for why in verify_layout(placed):
            bad += 1
            fails.append((0, "-", "layout", why))
            print(f"LAYOUT  {why}")
        tus = [(reloccheck.TU(src, obj), ok) for src, obj, ok in built]
        ck = reloccheck.Checker([tu for tu, _ in tus], Recorded(man))
        for tu, ok in tus:
            for addr, name in ok:
                for off, msg in ck.check(tu, addr, name, False):
                    good -= 1
                    bad += 1
                    rel = tu.src.relative_to(ROOT)
                    fails.append((addr, name, rel, f"relocation at +{off:#x}: {msg}"))
                    print(f"DIFF  {addr:08x} {name}: relocation at +{off:#x}: {msg}   [{rel}]")
                    break
        s = ck.stats
        print(f"relocation targets: {s['checked']} symbol, {s['const']} constant, {s['string']} string checked; "
              f"{s['unverified']} unverified, {s['ambiguous']} ambiguous, {s['file']} __FILE__ skipped")
    line = f"{good} functions match the manifest, {bad} differ"
    if stubs:
        line += f"; stubs: {stub_good} match, {stub_bad} don't"
    print(line)
    summary = os.environ.get("GITHUB_STEP_SUMMARY")
    if summary:
        with open(summary, "a") as s:
            s.write(f"### {'✅' if not bad else '❌'} {line}\n\n")
            if fails:
                s.write("| address | function | file | why |\n|---|---|---|---|\n")
                for a, n, f, why in fails:
                    s.write(f"| `{a:08x}` | `{n}` | `{f}` | {why} |\n")
                s.write("\nSee the diff locally: `make match FUNC=0x...` (needs your exe).\n")
    return bad


if __name__ == "__main__":
    if sys.argv[1:2] == ["generate"]:
        generate()
    elif sys.argv[1:2] == ["verify"]:
        sys.exit(min(verify(sys.argv[2:]), 125))
    else:
        sys.exit(__doc__)
