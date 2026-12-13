#!/usr/bin/env python3
"""Find our functions that saga-pc already has, byte for byte.

    tools/sagapc_match.py [-o hits.tsv]

saga-pc (ref/saga-pc: TCS PC, same engine, VC8 SP1) names and sources
nearly all of its functions. This compiles each of its units with its own
flags (/O2 /Gy /GS /MT) into build/sagapc/, then tests every function against
tools/symbols/manifest.tsv with manifest.check(): the same test CI runs on
src/. A hit at an address means saga-pc's source compiles to our original's
bytes there, relocations masked: a name, a source and a free match.

Masked relocations hide what a function calls, so a few-byte wrapper can hit
many addresses. Each hit says how unique it is and whether the callees agree:
every call target we already have a name for must be the same function
saga-pc calls. Some saga-pc names are its own guesses: "in saga" means the
name is also in ref/saga (TCS Android, built with symbols), so it's real.
Prints counts; -o writes one line per hit.
"""
import argparse, json, os, re, subprocess, sys
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import manifest, match, progress  # noqa: E401,E402

ROOT = match.ROOT
SAGA = ROOT / "ref/saga-pc"
OUT = match.BUILD / "sagapc"
FLAGS = ["/nologo", "/c", "/O2", "/Gy", "/GS", "/MT"]  # ref/saga-pc/Makefile CXXFLAGS
ILT = (0x401005, 0x402996)  # incremental-link thunks: calls go through these


def build():
    """Compile every saga-pc unit; {unit: .obj} for the ones that compile."""
    head = subprocess.run(["git", "-C", str(SAGA), "rev-parse", "HEAD"], capture_output=True, text=True).stdout
    stamp = OUT / "HEAD"
    if stamp.exists() and stamp.read_text() != head:  # new pin: headers changed under every object
        for o in OUT.rglob("*.obj"):
            o.unlink()
    OUT.mkdir(parents=True, exist_ok=True)
    stamp.write_text(head)
    units = sorted(p for p in (SAGA / "src").rglob("*") if p.suffix in (".c", ".cpp") and "debug" not in p.parts)

    def cl(src):
        unit = src.relative_to(SAGA).as_posix()
        obj = OUT / (unit.replace("/", "__") + ".obj")
        if not obj.exists():
            subprocess.run(["wibo", str(match.VC8 / "Bin/cl.exe"), *FLAGS, f"/IZ:{SAGA / 'src'}",
                            f"/IZ:{match.VC8 / 'INCLUDE'}", f"/IZ:{match.WINSDK6 / 'Include'}",
                            f"/IZ:{match.DXSDK / 'Include'}", f"/FoZ:{obj}", f"Z:{src}"], capture_output=True)
        return unit, obj if obj.exists() else None
    with ThreadPoolExecutor(os.cpu_count()) as ex:
        built = dict(ex.map(cl, units))
    failed = sorted(u for u, o in built.items() if o is None)
    if failed:
        print(f"{len(failed)} of {len(units)} units don't compile here, skipped: {', '.join(failed[:5])}"
              + (" ..." if len(failed) > 5 else ""), file=sys.stderr)
    return {u: o for u, o in built.items() if o}


def short(name):
    """'int __cdecl Ns::Fn(int)' or '_Fn' -> 'Ns::Fn' / 'Fn', as our names read."""
    return re.sub(r".*?(\b[\w:~]+)\s*\(.*", r"\1", name).lstrip("_").split("@")[0]


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("-o", type=Path, help="write the hits here as TSV")
    args = ap.parse_args()

    man = manifest.load()
    groups = defaultdict(lambda: defaultdict(list))  # (len, masked offsets) -> {hash: [addr]}
    for a, entries in man.items():
        for n, (h, r, v) in entries.items():
            groups[n, frozenset(r) | frozenset(v)][h].append(a)
    by_len = defaultdict(list)
    for n, m in groups:
        by_len[n].append(m)

    funcs, lib, names, state = progress.load()
    known = {a: short(n) for a, n in names.items()}
    known.update({a: short(n) for a, (_, n) in funcs.items() if a in lib})

    def target(t):  # through the incremental-link thunk
        if ILT[0] <= t < ILT[1] and t in man:
            r = next(iter(man[t].values()))[1]
            return next(iter(r.values()), t)
        return t

    pc = json.loads((SAGA / "matching.json").read_text())["functions"]
    dem = match.demangle([f["symbol"] for f in pc])
    status = {(u, dem.get(f["symbol"], f["symbol"])): f["status"] for f in pc for u in f.get("units", [])}

    hits = []  # (addr, len, saga unit, saga name, saga status, callees agree)
    for unit, obj in build().items():
        for name, (code, relocs) in match.functions_in_obj(obj).items():
            for m in by_len.get(len(code), ()):
                addrs = groups[len(code), m].get(manifest.digest(manifest.masked(code, m)))
                for a in addrs or ():
                    if manifest.check(man[a], code, relocs) is not None:
                        continue
                    r = man[a][len(code)][1]
                    clash = [o for o, t in r.items() if relocs.get(o) and known.get(target(t), short(relocs[o])) != short(relocs[o])]
                    hits.append((a, len(code), unit, name, status.get((unit, name), "-"), not clash))

    per_fn = defaultdict(set)
    per_addr = defaultdict(set)
    for a, _, unit, name, *_ in hits:
        per_fn[unit, name].add(a)
        per_addr[a].add(short(name))

    def kind(a):
        if a in lib:
            return "library"
        return state.get(a) or ("named" if a in names else "unnamed")

    saga = progress.saga_bodies()
    rows = []
    for a, n, unit, name, st, agree in sorted(hits):
        unique = len(per_fn[unit, name]) == 1 and len(per_addr[a]) == 1
        rows.append((a, n, kind(a), names.get(a, ""), unit, name, st, unique, agree, short(name) in saga))
    if args.o:
        with open(args.o, "w") as f:
            f.write("# addr\tlen\tours\tour name\tsaga-pc unit\tsaga-pc function\tsaga-pc status\tunique\t"
                    "callees agree\tin saga\n")
            for a, n, k, ours, unit, name, st, *flags in rows:
                f.write(f"{a:08x}\t{n}\t{k}\t{ours}\t{unit}\t{name}\t{st}\t"
                        + "\t".join("yes" if x else "no" for x in flags) + "\n")

    addrs = {}
    for r in rows:  # per address: unique and agreeing if any hit there is
        good = r[7] and r[8]
        addrs[r[0]] = (r[2], addrs.get(r[0], (None, False))[1] or good)
    print(f"{len(rows)} hits on {len(addrs)} of our addresses (saga-pc function x address)")
    for k in ("unnamed", "named", "stub", "matched", "library"):
        n = sum(1 for kk, _ in addrs.values() if kk == k)
        g = sum(1 for kk, good in addrs.values() if kk == k and good)
        print(f"  {k:8} {n:5}   {g:5} with a unique hit whose known callees agree")


if __name__ == "__main__":
    main()
