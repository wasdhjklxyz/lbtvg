#!/usr/bin/env python3
"""Progress: map and todo list, all derived from src/ annotations.

    tools/progress.py            print the summary (and refresh sizes.tsv if
                                 orig/ has the exe; only this entry point writes
                                 it: load() in make next/brief/new only reads)
    tools/progress.py --write [DIR]   also build the progress map into DIR
                                 (default build/site): site/ plus data.json
                                 and todo.md. CI publishes it to GitHub Pages
                                 (.github/workflows/progress.yml); nothing
                                 generated is committed.
        [--claims FILE]          open claims from a `gh issue list --json
                                 number,author,title,body` dump (default: ask
                                 gh, if it's installed and logged in)

Inputs (all tracked, so this works on a fresh clone, without the exe):
  tools/symbols/functions.tsv   every function ghidra found in game code
  tools/symbols/sizes.tsv       sizes of annotated functions ghidra missed
  tools/symbols/fuzzy.tsv       stub fuzzy %, keyed by source sha1
  tools/symbols/pc-names.csv    PC <-> Mac 1.0.1 names
  tools/symbols/sagapc-names.csv  names saga-pc's byte matches give the rest
                                (tools/sagapc_match.py --names); a Mac name wins
  docs/linkmap.md               leaked source-file anchors
  src/**                        // FUNCTION: / // STUB: annotations
  ref/saga/src (optional)       marks todo items that already have a saga body
  ref/saga-pc/matching.json     (optional) the same for saga-pc, with its match status

Library functions (FID/EH-named by ghidra) are excluded from the denominator.
"""
import bisect, csv, json, os, re, shutil, subprocess, sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TEXT_LO, TEXT_HI = 0x00401000, 0x0073C8FB  # game region of .text (docs/recon.md)
REPO = "wasdhjklxyz/lbtvg"  # claims live here, also for forks
ANNOT = re.compile(r"//\s*(FUNCTION|STUB|SYNTHETIC):\s*LEGOBATMAN\s+0x([0-9a-fA-F]+)")
EXE = Path(os.environ.get("EXE", ROOT / "orig/LEGOBatman.exe"))
SIZES = ROOT / "tools/symbols/sizes.tsv"
FUZZY = ROOT / "tools/symbols/fuzzy.tsv"

MATCHED, STUB, NAMED, UNKNOWN = "matched", "stub", "named", "unknown"
METHOD = {}                   # addr -> how its name was paired (tools/macnames.py)
WEAK = ("order", "gapfill", "saga-pc-guess")
SAGAPC_NAMES = ROOT / "tools/symbols/sagapc-names.csv"


def load(refresh=False):
    """refresh: rewrite SIZES from the exe. Only progress.py's own run (make
    progress, the pre-commit hook) asks for it; make next/brief/new read."""
    funcs = {}  # addr -> (size, ghidra name)
    for line in open(ROOT / "tools/symbols/functions.tsv"):
        if line.startswith("#"):
            continue
        a, s, n = line.rstrip("\n").split("\t")
        funcs[int(a, 16)] = (int(s), n)
    lib = {a for a, (_, n) in funcs.items() if not n.startswith(("FUN_", "thunk_"))}

    names = {}
    for r in csv.DictReader(open(ROOT / "tools/symbols/pc-names.csv")):
        names[int(r["pc_addr"], 16)] = r["demangled"]
        METHOD[int(r["pc_addr"], 16)] = r["method"]
    if SAGAPC_NAMES.exists():
        for r in csv.DictReader(l for l in open(SAGAPC_NAMES) if not l.startswith("#")):
            a = int(r["pc_addr"], 16)
            if a not in names:
                names[a], METHOD[a] = r["name"], r["method"]
    state = {}
    for f in list(ROOT.glob("src/**/*.c")) + list(ROOT.glob("src/**/*.cpp")):
        for kind, a in ANNOT.findall(f.read_text(errors="ignore")):
            a = int(a, 16)
            if state.get(a) != MATCHED:
                state[a] = STUB if kind == "STUB" else MATCHED
    # functions annotated in src/ that ghidra never found: size them from the exe
    # (linear disassembly up to the first int3 or the next known start; the
    # next start alone can swallow other functions ghidra missed)
    # Without the exe (CI) the sizes come from SIZES, which every run with the
    # exe rewrites. It is merge=union (.gitattributes), so an address can appear
    # twice after a merge; sizes only shrink as more starts become known, so the
    # smaller one is the newer.
    missing = [a for a in state if a not in funcs and TEXT_LO <= a < TEXT_HI]
    if missing and EXE.exists():
        import bisect, pefile
        from capstone import Cs, CS_ARCH_X86, CS_MODE_32
        md = Cs(CS_ARCH_X86, CS_MODE_32)
        pe = pefile.PE(str(EXE), fast_load=True)
        base = pe.OPTIONAL_HEADER.ImageBase
        starts = sorted(set(funcs) | set(state))
        for a in missing:
            i = bisect.bisect_right(starts, a)
            end = starts[i] if i < len(starts) else TEXT_HI
            body = pe.get_data(a - base, min(end - a, 0x4000))
            n = len(body)
            for i in md.disasm(body, a):
                if i.mnemonic == "int3":
                    n = i.address - a
                    break
            while n and body[n - 1] in (0xCC, 0x90):
                n -= 1
            funcs[a] = (n, "FUN_%08x" % a)
        if refresh:
            SIZES.write_text("# addr\tsize  (annotated functions ghidra missed; tools/progress.py "
                             "writes this when orig/ has the exe)\n" +
                             "".join(f"{a:08x}\t{funcs[a][0]}\n" for a in sorted(missing)))
    elif missing:
        cached = {}
        if SIZES.exists():
            for line in SIZES.read_text().splitlines():
                if line and not line.startswith("#"):
                    a, s = line.split("\t")
                    a, s = int(a, 16), int(s)
                    cached[a] = min(s, cached.get(a, s))
        # not in SIZES yet (added since the last refresh): the manifest has every
        # function of the original, generated from the exe, so PRs can't fake it
        man = manifest_sizes() if any(a not in cached for a in missing) else {}
        for a in missing:
            if a not in cached and a in man:
                cached[a] = man[a]
        unsized = [a for a in missing if a not in cached]
        if unsized:
            sys.exit(f"progress: no exe and {len(unsized)} annotated functions have no size in "
                     f"{SIZES.relative_to(ROOT)} (first {unsized[0]:08x}); run tools/progress.py "
                     "where orig/ has the exe and commit it")
        for a in missing:
            funcs[a] = (cached[a], "FUN_%08x" % a)
    # ghidra sometimes merged two functions into one entry: cut every function
    # at the next known start (ghidra's or an annotation) so no byte counts twice
    order = sorted(set(funcs) | {a for a in state if TEXT_LO <= a < TEXT_HI})
    for i, a in enumerate(order[:-1]):
        if a in funcs and a + funcs[a][0] > order[i + 1]:
            funcs[a] = (order[i + 1] - a, funcs[a][1])
    for a in funcs:
        if a not in state:
            state[a] = NAMED if a in names else UNKNOWN
    return funcs, lib, names, state


def saga_bodies():
    root = ROOT / "ref/saga/src"
    defs = {}
    if not root.is_dir():
        return defs
    pat = re.compile(r"^[A-Za-z_][\w\s\*&:<>,]*?\b((?:\w+::)?~?\w+)\s*\([^;{]*\)\s*(?:const\s*)?\{", re.M)
    for f in list(root.rglob("*.c")) + list(root.rglob("*.cpp")):
        # saga marks some definitions `static __attribute__((noinline)) void F(`
        text = re.sub(r"__attribute__\s*\(\(.*?\)\)\s*", "", f.read_text(errors="ignore"))
        for m in pat.finditer(text):
            defs.setdefault(m.group(1), f.relative_to(root).as_posix())
    if not defs:
        sys.exit("progress: ref/saga/src exists but no saga definitions were found; "
                 "check the submodule (git submodule update --init) before regenerating")
    return defs


def manifest_sizes():
    """{addr: length} from tools/symbols/manifest.tsv, the shortest entry per
    address. The exe-measured size is always one of an address's manifest
    lengths, and the shortest is it 98.5% of the time (2684 of 2725 in
    sizes.tsv); otherwise it undercounts, never inflates."""
    out = {}
    for line in open(ROOT / "tools/symbols/manifest.tsv"):
        if line.startswith("#"):
            continue
        a, n = line.split("\t", 2)[:2]
        a, n = int(a, 16), int(n)
        out[a] = min(n, out.get(a, n))
    return out


def msvc_short(sym):
    """An MSVC symbol as our names read: '?Set@Cls@@QAEXH@Z' -> 'Cls::Set',
    '??1Cls@@QAE@XZ' -> 'Cls::~Cls', '_NuStrLen' -> 'NuStrLen'. None for
    operators and other special names."""
    if not sym.startswith("?"):
        return sym.lstrip("_")
    parts = sym[1:].split("@@")[0].split("@")
    if parts[0][:2] in ("?0", "?1"):
        cls = parts[0][2:]
        scope = "::".join(reversed([cls] + parts[1:]))
        return f"{scope}::{'~' if parts[0][1] == '1' else ''}{cls}"
    if parts[0].startswith("?"):
        return None
    return "::".join(reversed(parts))


def saga_pc():
    """{short name: (unit, status, size)} from opensagadev/saga-pc, the TCS PC
    decomp built with our compiler (VC8 SP1, same flags): its matching.json
    lists every function with its source unit and whether it's byte-exact
    there. An exact one is VC8 source for the same engine, often a drop-in."""
    p = ROOT / "ref/saga-pc/matching.json"
    if not p.exists():
        return {}
    out = {}
    for f in json.loads(p.read_text())["functions"]:
        s = msvc_short(f["name"])
        if not s or not f.get("units"):
            continue
        if s not in out or (f["status"] == "exact" and out[s][1] != "exact"):
            out[s] = (f["units"][0], f["status"], f.get("target_size"))
    return out


def anchors():
    out = []
    p = ROOT / "docs/linkmap.md"
    if p.exists():
        for m in re.finditer(r"^\| `([0-9a-f]{8})` \| `([^`]+)`", p.read_text(), re.M):
            out.append((int(m.group(1), 16), m.group(2).split("/")[-1]))
    return sorted(out)


def summary(funcs, lib, state):
    game = {a: s for a, (s, _) in funcs.items() if a not in lib}
    total = sum(game.values())
    by = defaultdict(lambda: [0, 0])
    for a, s in game.items():
        by[state[a]][0] += 1
        by[state[a]][1] += s
    pct = 100.0 * by[MATCHED][1] / total if total else 0.0
    return total, by, pct


# --- todo.md: named functions not done yet -----------------------------------
def group_of(name):
    base = name.split("(")[0].strip()
    base = base.split(" ")[-1] if " " in base and "operator" not in base else base
    if "::" in base:
        return base.split("::")[0]
    base = base.lstrip("_")
    if "_" in base:
        return base.split("_")[0]
    m = re.match(r"(Nu[A-Z][a-z0-9]+)", base)
    return m.group(1) if m else None


def todo(funcs, state, names, saga):
    """{group: [(size, addr, name, state, saga body)]}: named functions not done."""
    groups = defaultdict(list)
    anc = anchors()
    for a, (s, _) in funcs.items():
        if state[a] in (NAMED, STUB) and a in names:
            n = names[a]
            short = n.split("(")[0].lstrip("_")
            g = group_of(n)
            if g is None:
                prev = [f for x, f in anc if x <= a]
                g = f"near {prev[-1]}" if prev else "start of .text"
            groups[g].append((s, a, n, state[a], saga.get(short)))
    return groups


def write_todo(out, funcs, state, names, saga, by, claims, pc=None):
    groups = todo(funcs, state, names, saga)
    pc = pc or {}

    def pc_of(n):
        return pc.get(n.split("(")[0].lstrip("_"))
    lines = [
        "# todo",
        "",
        "Generated by `tools/progress.py` from `src/` on every push to main. A",
        "function disappears from here once a `// FUNCTION:` annotation for it",
        "lands; `make new` picks from this list. Only functions whose name is known",
        "(paired from the Mac build, or through saga-pc) are listed; the other "
        f"{by[UNKNOWN][0]:,} are in `tools/symbols/functions.tsv`.",
        "",
        "Smallest first inside each group. **saga-pc** = opensagadev/saga-pc (TCS PC,",
        "same compiler and flags) has it under `ref/saga-pc/`; *exact* there means",
        "VC8 source for the same engine, so try it first. **saga** = opensagadev/saga",
        "(TCS Android) has a body under `ref/saga/src/` (a starting point, not VC8).",
        "**stub** = written but not byte-identical yet. **hint** = the name comes",
        "from a weak pairing (Mac order/gapfill, or saga-pc's own guess where TCS's",
        "symbols lack the name): check the code agrees; fix it in",
        "`tools/symbols/confirmed.txt` or `rejected.txt`. **claimed** = someone's on it",
        "(that issue); pick something else or ask there.",
        "",
    ]
    def exact(items):
        return sum(1 for x in items if (pc_of(x[2]) or (0, ""))[1] == "exact")
    order = sorted(groups.items(), key=lambda kv: (-exact(kv[1]), -sum(1 for x in kv[1] if x[4]), kv[0].lower()))
    lines.append("| group | todo | exact in saga-pc | with saga body |")
    lines.append("|---|---|---|---|")
    for g, items in order:
        slug = re.sub(r"[^a-z0-9 _-]", "", g.lower()).replace(" ", "-")
        lines.append(f"| [{g}](#{slug}) | {len(items)} | {exact(items)} | {sum(1 for x in items if x[4])} |")
    lines.append("")
    for g, items in order:
        lines.append(f"## {g}")
        lines.append("")
        for s, a, n, st, sg in sorted(items):
            tags = []
            if st == STUB:
                tags.append("**stub**")
            if METHOD.get(a) in WEAK:
                tags.append(f"**hint** name ({METHOD[a]})")
            p = pc_of(n)
            if p:
                tags.append(f"**saga-pc** {'*exact*' if p[1] == 'exact' else p[1]} `{p[0]}`")
            if sg:
                tags.append(f"**saga** `{sg}`")
            if a in claims:
                tags.append(f"**claimed** #{claims[a][0]}")
            lines.append(f"- [ ] `{a:08x}` {s} B `{n}`" + ("  " + " · ".join(tags) if tags else ""))
        lines.append("")
    (out / "todo.md").write_text("\n".join(lines))


# --- fuzzy % for stubs (tools/fuzzy.py) ---------------------------------------
# Computing them needs the exe and VC8, so runs that have both record them in
# FUZZY with the sha1 of the stub's source file; a run without them (CI) only
# trusts a score whose file is unchanged. FUZZY is merge=union like SIZES.
def stub_files():
    out = {}
    for f in list(ROOT.glob("src/**/*.c")) + list(ROOT.glob("src/**/*.cpp")):
        for kind, a in ANNOT.findall(f.read_text(errors="ignore")):
            if kind == "STUB":
                out[int(a, 16)] = f.relative_to(ROOT).as_posix()
    return out


def refresh_fuzzy(funcs):
    if not EXE.exists():
        return  # CI: match.py needs lief/pefile, which CI doesn't install
    sys.path.insert(0, str(ROOT / "tools"))
    import match
    if not (match.VC8 / "Bin/cl.exe").exists():
        return  # without the compiler every stub would score 0
    try:
        from fuzzy import stub_scores
        scores = stub_scores(lambda a: funcs[a][0] if a in funcs else None)
    except Exception as e:
        print(f"progress: fuzzy scores not refreshed ({e})", file=sys.stderr)
        return
    import hashlib
    files, sha = stub_files(), {}
    rows = []
    for a in sorted(scores):
        if a in files:
            f = files[a]
            sha.setdefault(f, hashlib.sha1((ROOT / f).read_bytes()).hexdigest())
            rows.append(f"{a:08x}\t{scores[a]}\t{f}\t{sha[f]}\n")
    FUZZY.write_text("# addr\tpct\tfile\tsha1 of file  (stub scores; tools/progress.py writes this "
                     "when it has the exe and VC8)\n" + "".join(rows))


def fuzzy_scores():
    import hashlib
    if not FUZZY.exists():
        return {}
    files, sha, out = stub_files(), {}, {}
    for line in FUZZY.read_text().splitlines():
        if not line or line.startswith("#"):
            continue
        a, p, f, h = line.split("\t")
        a = int(a, 16)
        if files.get(a) != f:
            continue
        if f not in sha:
            sha[f] = hashlib.sha1((ROOT / f).read_bytes()).hexdigest()
        if sha[f] == h:
            out[a] = float(p)
    return out


# --- claims (#6): open issues labelled `claim` --------------------------------
# Only the issue title and the form's first answer ("What are you taking?")
# count, so an address mentioned in a note claims nothing. A claim names
# addresses (0x6dc300: the function containing it), ranges (0x5ae000-0x5b2000,
# end exclusive)
# or src/ files (every function between the file's first and last annotated
# address: a .cpp is one contiguous run of the exe).
CLAIM_SPAN = re.compile(r"\b0x([0-9a-fA-F]{5,8})(?:\s*(?:-|\.\.|to)\s*0x([0-9a-fA-F]{5,8}))?")
CLAIM_FILE = re.compile(r"\bsrc/[\w./-]+\.(?:c|cpp)\b")


def first_answer(body):
    """The text under an issue form's first heading (the whole body if none)."""
    parts = re.split(r"^### ", body, flags=re.M)
    return parts[1] if len(parts) > 1 else parts[0]


def fetch_claims(path=None):
    """[(issue, login, text)] for open claims, from a gh JSON dump or gh
    itself; None when there's no way to know (offline, no gh)."""
    try:
        raw = Path(path).read_text() if path else subprocess.run(
            ["gh", "issue", "list", "-R", REPO, "-l", "claim", "-s", "open", "-L", "1000",
             "--json", "number,author,title,body"],
            capture_output=True, text=True, check=True, timeout=30).stdout
        return [(i["number"], i["author"]["login"], i["title"] + "\n" + first_answer(i["body"] or ""))
                for i in json.loads(raw)]
    except (OSError, ValueError, KeyError, TypeError, subprocess.SubprocessError):
        return None


def claimed(funcs, claims):
    """{addr: (issue, login)} of claimed functions; the oldest claim wins."""
    starts = sorted(funcs)
    files = defaultdict(list)
    for f in list(ROOT.glob("src/**/*.c")) + list(ROOT.glob("src/**/*.cpp")):
        files[f.relative_to(ROOT).as_posix()] += [int(a, 16) for _, a in ANNOT.findall(f.read_text(errors="ignore"))]
    out = {}
    for n, who, text in sorted(claims or ()):
        spans = [(int(lo, 16), int(hi, 16) if hi else int(lo, 16) + 1) for lo, hi in CLAIM_SPAN.findall(text)]
        spans += [(min(files[f]), max(files[f]) + 1) for f in CLAIM_FILE.findall(text) if files.get(f)]
        for lo, hi in spans:
            i = bisect.bisect_right(starts, lo) - 1
            if i >= 0 and lo < starts[i] + max(funcs[starts[i]][0], 1):
                lo = starts[i]  # an address inside a function claims all of it
            for a in starts[bisect.bisect_left(starts, lo):bisect.bisect_left(starts, hi)]:
                out.setdefault(a, (n, who))
    return out


# --- data.json: everything the GitHub Pages map needs -------------------------
def write_site(out, funcs, lib, names, state, saga, total, by, pct, claims):
    import datetime
    where, src_name = {}, {}
    decl = re.compile(r"//\s*(?:FUNCTION|STUB):\s*LEGOBATMAN\s+0x([0-9a-fA-F]+)\n(?:\s*//.*\n)*\s*([^\n{;]*?)\s*(?:\{|;|$)", re.M)
    for f in list(ROOT.glob("src/**/*.c")) + list(ROOT.glob("src/**/*.cpp")):
        text = f.read_text(errors="ignore")
        for m in decl.finditer(text):
            a = int(m.group(1), 16)
            where.setdefault(a, f.relative_to(ROOT).as_posix())
            src_name.setdefault(a, m.group(2).strip())
    code = {MATCHED: "m", STUB: "s", NAMED: "n", UNKNOWN: "u"}
    fuzzy = fuzzy_scores()
    rows = []
    for a in sorted(funcs):
        s, gname = funcs[a]
        st = code[state[a]] if state[a] in (MATCHED, STUB) else "l" if a in lib else code[state[a]]
        name = src_name.get(a) or names.get(a) or (None if gname.startswith(("FUN_", "thunk_")) else gname)
        short = (name or "").split("(")[0].split(" ")[-1].lstrip("_")
        rows.append([a, s, st, name, where.get(a), saga.get(short) if name else None,
                     "confirmed" if METHOD.get(a) == "confirmed" else
                     None if a in src_name else METHOD.get(a),
                     fuzzy.get(a) if state[a] == STUB else None,
                     claims[a][0] if a in claims else None])
    data = {
        "generated": datetime.date.today().isoformat(),
        "text": [TEXT_LO, TEXT_HI], "total": total, "pct": round(pct, 3),
        "counts": {k: by[k][0] for k in (MATCHED, STUB, NAMED, UNKNOWN)},
        "bytes": {k: by[k][1] for k in (MATCHED, STUB, NAMED, UNKNOWN)},
        "anchors": anchors(),
        "claims": {n: who for n, who in set(claims.values())},
        "functions": rows,
    }
    shutil.copytree(ROOT / "site", out, dirs_exist_ok=True)
    (out / "data.json").write_text(json.dumps(data, separators=(",", ":")))


def main(argv):
    funcs, lib, names, state = load(refresh=True)
    total, by, pct = summary(funcs, lib, state)
    print(f"{by[MATCHED][0]} functions matched, {by[MATCHED][1]:,} / {total:,} bytes of game code "
          f"({pct:.2f}%); {by[STUB][0]} stubs; {by[NAMED][0]} named todo; {by[UNKNOWN][0]} unnamed todo.")
    refresh_fuzzy(funcs)
    if "--write" in argv:
        i = argv.index("--write") + 1
        out = Path(argv[i]) if i < len(argv) and not argv[i].startswith("--") else ROOT / "build/site"
        out.mkdir(parents=True, exist_ok=True)
        saga = saga_bodies()
        pc = saga_pc()
        path = argv[argv.index("--claims") + 1] if "--claims" in argv else None
        claims = claimed(funcs, fetch_claims(path))
        write_site(out, funcs, lib, names, state, saga, total, by, pct, claims)
        write_todo(out, funcs, state, names, saga, by, claims, pc)
        print(f"map: {out}/index.html, todo: {out}/todo.md")


if __name__ == "__main__":
    main(sys.argv[1:])
