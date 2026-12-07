#!/usr/bin/env python3
"""families.py [-a] [-n N] [LO HI]: groups of byte-identical functions
(call/jmp rel32 targets masked; with -a also every base-relocated dword),
ranked by unannotated bytes. These are header statics / inline copies: one
source body matches every member, so the annotated copy (if any) is shown
with its name and file. Function starts come from functions.tsv plus
int3-padded 16-byte boundaries (ghidra misses many small copies).

-a groups copies that differ only in globals or float constants; then the
body needs those as parameters or is a different function, and
tools/reloccheck.py will say which, so the default leaves them apart.
"""
import collections, sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import match  # noqa: E402
import pefile  # noqa: E402

args = sys.argv[1:]
absmask = "-a" in args
args = [a for a in args if a != "-a"]
top = 60
if "-n" in args:
    i = args.index("-n")
    top = int(args[i + 1])
    del args[i:i + 2]
lo, hi = (int(args[0], 16), int(args[1], 16)) if len(args) == 2 else (0x401000, 0x7a1000)

pe = pefile.PE(str(match.EXE), fast_load=True)
B = pe.OPTIONAL_HEADER.ImageBase
img = pe.get_memory_mapped_image()
relocs = set()
if absmask:
    pe.parse_data_directories(directories=[pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_BASERELOC"]])
    for blk in getattr(pe, "DIRECTORY_ENTRY_BASERELOC", []):
        for e in blk.entries:
            if e.type == 3:  # HIGHLOW
                relocs.add(e.rva + B)

ann = {}  # addr -> (name, file, kind)
for src in sorted(list(match.SRC.rglob("*.c")) + list(match.SRC.rglob("*.cpp"))):
    rel = src.relative_to(match.ROOT)
    for a, n in match.annotations(src):
        ann[a] = (n, rel, "F")
    for a, n in match.annotations(src, stubs=True):
        ann.setdefault(a, (n, rel, "S"))

starts = {a for a in match.orig_sizes() if lo <= a < hi}
i = lo
while i < hi:  # function starts after int3 padding
    if img[i - B] == 0xCC:
        j = i
        while j < hi and img[j - B] == 0xCC:
            j += 1
        if j % 16 == 0:
            starts.add(j)
        i = j
    else:
        i += 1
starts = sorted(starts)

groups = collections.defaultdict(list)
for k, a in enumerate(starts):
    e = starts[k + 1] if k + 1 < len(starts) else hi
    while e > a and img[e - 1 - B] == 0xCC:
        e -= 1
    if not 8 <= e - a <= 400:
        continue
    x = bytearray(img[a - B:e - B])
    for r in relocs:
        if a <= r <= e - 4:
            x[r - a:r - a + 4] = b"\0\0\0\0"
    j = 0
    while j < len(x) - 4:  # a heuristic: an e8/e9 byte inside an operand also gets masked
        if x[j] in (0xE8, 0xE9):
            x[j + 1:j + 5] = b"\0\0\0\0"
            j += 5
        else:
            j += 1
    groups[bytes(x)].append(a)

rows = []
for body, v in groups.items():
    un = [a for a in v if a not in ann or ann[a][2] == "S"]
    if len(v) >= 2 and un:
        rows.append((len(un) * len(body), len(body), v, un))
rows.sort(key=lambda r: -r[0])
for score, size, v, un in rows[:top]:
    done = [a for a in v if a in ann and ann[a][2] == "F"]
    stub = [a for a in v if a in ann and ann[a][2] == "S"]
    print("%6d B  %3d B x%-3d %d todo  %s" % (score, size, len(v), len(un), " ".join("%x" % a for a in un[:10]) + (" ..." if len(un) > 10 else "")))
    if done:
        n, f, _ = ann[done[0]]
        print("        matched as %s (%x, %s; %d copies annotated)" % (n, done[0], f, len(done)))
    elif stub:
        n, f, _ = ann[stub[0]]
        print("        stub %s (%x, %s)" % (n, stub[0], f))
