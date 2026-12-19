#!/usr/bin/env python3
"""Progress: map and todo list, all derived from src/ annotations.

    tools/progress.py            print the summary (and refresh sizes.tsv if
                                 orig/ has the exe; only this entry point writes
                                 it: load() in make next/brief/new only reads)
    tools/progress.py --write [DIR]   also build the progress site into DIR
                                 (default build/site): site/ plus data.json,
                                 badge.json and todo.md. CI publishes it to
                                 GitHub Pages (.github/workflows/progress.yml);
                                 nothing generated is committed.
        [--claims FILE]          open claims from a `gh issue list --json
                                 number,author,title,body` dump (default: ask
                                 gh, if it's installed and logged in)
        [--contributors FILE]    a `gh api repos/OWNER/REPO/contributors` dump,
                                 for the site's contributor wall (default: ask
                                 gh the same way)

Inputs (all tracked, so this works on a fresh clone, without the exe):
  tools/symbols/functions.tsv   every function ghidra found in game code
  tools/symbols/sizes.tsv       sizes of annotated functions ghidra missed
  tools/symbols/fuzzy.tsv       stub fuzzy %, keyed by source sha1
  tools/symbols/pc-names.csv    PC <-> Mac 1.0.1 names
  tools/symbols/sagapc-names.csv  names saga-pc's byte matches give the rest
                                (tools/sagapc_match.py --names); a Mac name wins
  docs/linkmap.md               leaked source-file anchors
  src/**                        // FUNCTION: / // STUB: annotations
  brain/fn/*.md                 what each stub waits on (the site's stub board)
  git history of src/           the site's progress chart, recent matches, and who matched what
                                (author of each squash-merged PR, models from Co-Authored-By;
                                .github/agent-trailers.txt)
  ref/saga/src (optional)       marks todo items that already have a saga body
  ref/saga-pc/matching.json     (optional) the same for saga-pc, with its match status

Library functions (FID/EH-named by ghidra) are excluded from the denominator.
"""
import bisect, csv, json, os, re, shutil, subprocess, sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TEXT_LO, TEXT_HI = 0x00401000, 0x0073C8FB  # game region of .text (docs/recon.md)
REPO = "wasdhjklxyz/lb1"  # claims live here, also for forks
SITE = "https://lb1.dev"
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


def fuzzy_scores(stale=False):
    """{addr: %} for stubs whose source file is as it was when they were
    scored. stale=True: {addr: (%, fresh)}, also the scores whose file has
    changed since (another function in it, usually: still a fair guess)."""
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
        if stale:
            if a not in out or sha[f] == h:
                out[a] = (float(p), sha[f] == h)
        elif sha[f] == h:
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
    """{addr: (issue, login)} of claimed functions; the oldest claim wins.
    A claimed file covers its own annotated functions and the unannotated ones
    that follow one of them, not every address between its first and last:
    one stray function would otherwise claim the files in between."""
    starts = sorted(funcs)
    files, owner = defaultdict(list), {}
    for f in list(ROOT.glob("src/**/*.c")) + list(ROOT.glob("src/**/*.cpp")):
        name = f.relative_to(ROOT).as_posix()
        for _, a in ANNOT.findall(f.read_text(errors="ignore")):
            files[name].append(int(a, 16))
            owner[int(a, 16)] = name
    out = {}
    for n, who, text in sorted(claims or ()):
        spans = [(int(lo, 16), int(hi, 16) if hi else int(lo, 16) + 1, None) for lo, hi in CLAIM_SPAN.findall(text)]
        spans += [(min(files[f]), max(files[f]) + 1, f) for f in CLAIM_FILE.findall(text) if files.get(f)]
        for lo, hi, name in spans:
            i = bisect.bisect_right(starts, lo) - 1
            if i >= 0 and lo < starts[i] + max(funcs[starts[i]][0], 1):
                lo = starts[i]  # an address inside a function claims all of it
            last = name  # file of the nearest annotated function before this one
            for a in starts[bisect.bisect_left(starts, lo):bisect.bisect_left(starts, hi)]:
                last = owner.get(a, last)
                if name is None or last == name:
                    out.setdefault(a, (n, who))
    return out


# --- stubs: what each one waits on --------------------------------------------
# From the last finding in brain/fn/<addr>.md, by keyword; the first group that
# fits wins. The site counts them, so the habit that would free the most stubs
# is the one to work out and write up in brain/vc8/ next.
BLOCKERS = (  # code, label, brain/vc8 card, what the note says
    ("caller", "needs its caller", "calling-conventions.md",
     r"needs? (a |its |the )?caller|calling[ -]convention|reg(ister)?[ -]arg|"
     r"(arrives?|args?|passed|takes \w+( \w+)?) in (e[a-ds][xi]|st0|registers?)"),
    ("x87", "x87 order", "x87.md", r"x87|\bfpu\b|\bst\(?[0-7]\)?|\bf(ld|stp|xch)\b"),
    ("flow", "loop and branch layout", "loops-and-switch.md",
     r"loop|unroll|block (layout|order)|branch|jump table|switch|tail (call|merge)"),
    ("regs", "register allocation", "reloads-and-addressing.md",
     r"reg(ister)?[ -]?alloc|regalloc|schedul|\bsched\b|(instruction|operand) order|reload"),
    ("frame", "stack frame", "locals-and-frame.md", r"frame|stack slot|spill|locals? order|align"),
    ("inline", "inlining", "inlining-and-tu.md", r"inlin|needs callee"),
    ("other", "something else", "README.md", None),
    ("none", "no note yet", "README.md", None),
)


def stub_notes(state):
    """{addr: (blocker code, the finding)} for every stub."""
    out = {}
    for a, st in state.items():
        if st != STUB:
            continue
        p = ROOT / f"brain/fn/{a:08x}.md"
        finds = [l[2:].strip() for l in p.read_text(errors="ignore").splitlines()
                 if l.startswith("- ") and "tried by" not in l] if p.exists() else []
        text = re.sub(r"^\[\w+\]\s*", "", finds[-1]) if finds else ""
        code = next((c for c, _, _, pat in BLOCKERS if pat and re.search(pat, text, re.I)), "other" if text else "none")
        out[a] = (code, text[:220] or None)
    return out


def homes(funcs, where):
    """{addr: path} for functions nobody has annotated: the file both annotated
    neighbours are in (a .cpp is one contiguous run of the exe), else the
    directory the two share; nothing when they share none."""
    placed, out = sorted(where), {}
    for a in funcs:
        if a in where:
            continue
        i = bisect.bisect_left(placed, a)
        if 0 < i < len(placed):
            fp, fn = where[placed[i - 1]], where[placed[i]]
            common = fp if fp == fn else os.path.commonpath([fp, fn]) + "/"
            if common not in ("/", "src/"):
                out[a] = common
    return out


# --- history: main's past, from git ---------------------------------------------
def history(funcs, lib, samples=90):
    """[[unix time, sha, functions matched, bytes matched, stubs]], oldest
    first: the annotations main had at the last commit of each day and at
    `samples` commits spread over its history, sized as known today. Empty
    without git, one entry in a shallow clone."""
    def git(*a):
        return subprocess.run(["git", "-C", str(ROOT), *a], capture_output=True, text=True, check=True).stdout
    try:
        commits = [l.split() for l in git("log", "--first-parent", "--format=%H %at %as", "HEAD").splitlines()]
    except (OSError, subprocess.SubprocessError):
        return []
    keep, day = set(range(0, len(commits), max(1, len(commits) // samples))) | {len(commits) - 1}, None
    for i, (_, _, d) in enumerate(commits):  # newest first: the first of a day is its last commit
        if d != day:
            keep.add(i)
            day = d
    out = []
    for i in sorted(keep, reverse=True):
        sha, t, _ = commits[i]
        try:
            hits = git("grep", "-hoE", r"(FUNCTION|SYNTHETIC|STUB):[[:space:]]*LEGOBATMAN[[:space:]]+0x[0-9a-fA-F]+",
                       sha, "--", "src")
        except subprocess.SubprocessError:  # nothing annotated yet
            hits = ""
        kind = {}
        for line in hits.splitlines():
            a = int(line.rsplit("0x", 1)[1], 16)
            if a in funcs and a not in lib and kind.get(a) != MATCHED:
                kind[a] = STUB if line.startswith("STUB") else MATCHED
        done = [a for a, k in kind.items() if k == MATCHED]
        out.append([int(t), sha, len(done), sum(funcs[a][0] for a in done), len(kind) - len(done)])
    return out


def crew(path=None):
    """([[login, id, commits]], [[name, commits]]): the people GitHub counts as
    contributors (a `gh api repos/OWNER/REPO/contributors` dump, or gh itself;
    nobody when neither is there) and the models named in Co-Authored-By
    trailers. Most commits first."""
    try:
        raw = Path(path).read_text() if path else subprocess.run(
            ["gh", "api", f"repos/{REPO}/contributors?per_page=100"], capture_output=True, text=True, check=True,
            timeout=30).stdout
        people = [[c["login"], c["id"], c["contributions"]] for c in json.loads(raw) if c.get("type") == "User"]
    except (OSError, subprocess.SubprocessError, ValueError, KeyError, TypeError, AttributeError):  # or GitHub's error object
        people = []
    try:
        out = subprocess.run(["git", "-C", str(ROOT), "log", "--first-parent",
                              "--format=%(trailers:key=Co-authored-by,valueonly,unfold)", "HEAD"],
                             capture_output=True, text=True, check=True).stdout
    except (OSError, subprocess.SubprocessError):
        out = ""
    known, count = {p[0].lower() for p in people}, {}
    for line in out.splitlines():
        name = line.split("<")[0].strip()
        if name and name.lower() not in known:
            count[name] = count.get(name, 0) + 1
    return people, sorted(([n, c] for n, c in count.items()), key=lambda r: -r[1])

AGENTS = ROOT / ".github/agent-trailers.txt"
# Plain-words areas for the site: the first pattern found in a file's path wins
# (src/ is organised by the original engine layers, not by what a player sees).
AREAS = (
    ("Sound and music", "playing sound effects and music", r"nusound|numusic|/sfx|radio|libvorbis|libogg|pc/nusound"),
    ("Rendering", "drawing the 3D world: models, textures, lighting, effects", r"nu3d|nulgt|nuvp|nuportal|d3d|nuspecial|nuqfnt|lighting|fade|ripples|screen_|backdrop"),
    ("Maths", "vectors, matrices and geometry helpers", r"numath"),
    ("Files and saves", "reading game files and save games", r"nufile|nufpar|saveload|textload"),
    ("Engine core", "memory, timers, lists, input, the Windows layer", r"nucore|nuwin32|gamelib|nuapi|pcbatman|pcsettings|batman/pc/|nuconsole|cnuconsole|openautomate"),
    ("Enemies and AI", "what enemies and companions do", r"/ai/|aiactions|aiconditions|aisys|aiscript|aistate|beast|traffic|bugpit"),
    ("Cutscenes and credits", "story scenes and the end credits", r"cutscene|credits"),
    ("Levels and hubs", "level setup, the hub, the world map, doors", r"level|hub|worldmap|worldinfo|area_|doors|terrain|collection|minikits|supercounter|scoremultiplier|arcade"),
    ("Menus and text", "menus, shops, on-screen text, cheats", r"menu|text_|shop|status|cheats|customiser|gamemessages"),
    ("Puzzles and gadgets", "buildable and interactive objects", r"giz|cable|sockpar|thermal|killobj|creaturecrate|bolts|techno|losehat"),
    ("Characters and movement", "playable characters, abilities and controls", r"players|characters|charconfig|jumping|flight|move_|specialmove|grabber|carrying|powerup|playeritems|gamepads|parts_"),
    ("Level editor tools", "tooling code left in the shipped game", r"edtools|edsplines|edfile|definedlocators"),
)
AREA_REST = ("Everything else", "game code nobody has sorted yet")


def area_of(path):
    for i, (_, _, pat) in enumerate(AREAS):
        if re.search(pat, path or "", re.I):
            return i
    return len(AREAS)


def credits(funcs, lib, people):
    """(table, recent): who got each function to FUNCTION, from main's history.
    A function counts for the commit (a squash-merged PR) that last turned it
    into a non-STUB annotation and is credited to that commit's author, which
    is the PR's opener; Co-Authored-By trailers that match AGENTS add the
    model. Only functions matched at HEAD count. table: [[name, login or
    None, functions, bytes, [models]]], most bytes first. recent: newest
    first [[unix time, sha, PR number or None, who, [models], functions, bytes,
    [first addresses]]], at most 12 entries. sources: [[name, url, functions,
    bytes]], whose code it was before we matched it: functions whose matching PR
    says it ported them from saga / saga-pc, and the Xiph libraries built from
    upstream source."""
    try:
        out = subprocess.run(
            ["git", "-C", str(ROOT), "log", "--first-parent", "-p", "-U0", "--no-renames", "--reverse",
             "--format=%x01%H%x1f%at%x1f%an%x1f%ae%x1f%s%x1f%(trailers:key=Co-authored-by,valueonly,unfold)%x1f",
             "HEAD", "--", "src"], capture_output=True, text=True, check=True).stdout
    except (OSError, subprocess.SubprocessError):
        return [], [], []
    agent = [re.compile(l, re.I) for l in AGENTS.read_text().splitlines() if l.strip() and not l.startswith("#")]
    logins = {p[0].lower(): p[0] for p in people}
    line = re.compile(r"^([+-])\s*//\s*(FUNCTION|STUB|SYNTHETIC):\s*LEGOBATMAN\s+0x([0-9a-fA-F]+)")
    owner, commits = {}, []  # addr -> index into commits, while matched
    for chunk in out.split("\x01")[1:]:
        sha, t, name, email, subject, trailers, diff = chunk.split("\x1f", 6)
        add, rem = set(), set()
        for l in diff.splitlines():
            m = line.match(l)
            if m and (a := int(m.group(3), 16)) in funcs and a not in lib and m.group(2) != "STUB":
                (add if m.group(1) == "+" else rem).add(a)
        for a in rem - add:  # un-annotated or regressed to STUB
            owner.pop(a, None)
        won = [a for a in add - rem if a not in owner]
        if not won:
            continue
        m = re.match(r"(?:\d+\+)?([\w-]+)@users\.noreply\.github\.com$", email)
        login = m.group(1) if m else logins.get(name.lower())
        models = sorted({t.split("<")[0].strip() for t in trailers.splitlines()
                         if any(r.search("co-authored-by: " + t) for r in agent)})
        pr = re.search(r"\(#(\d+)\)$", subject)
        commits.append([int(t), sha, int(pr.group(1)) if pr else None, login or name, bool(login), models, won,
                        "saga" if re.search(r"\bsaga", subject, re.I) else
                        "xiph" if re.search(r"libvorbis|libogg", subject, re.I) else None])
        for a in won:
            owner[a] = len(commits) - 1
    by, per = {}, defaultdict(list)
    for a, i in owner.items():
        per[i].append(a)
    for i, addrs in per.items():
        _, _, _, who, linked, models, _, _ = commits[i]
        r = by.setdefault(who.lower(), [who, who if linked else None, 0, 0, set()])
        r[2] += len(addrs)
        r[3] += sum(funcs[a][0] for a in addrs)
        r[4].update(models)
    table = sorted(([w, lg, n, b, sorted(ms)] for w, lg, n, b, ms in by.values()), key=lambda r: (-r[3], r[0].lower()))
    sources = []
    for key, name, url in (("saga", "opensaga.dev: saga and saga-pc", "https://github.com/opensagadev"),
                           ("xiph", "Xiph: libogg 1.1.3 and libvorbis 1.2.0", "https://xiph.org")):
        got = [a for i, addrs in per.items() if commits[i][7] == key for a in addrs]
        if got:
            sources.append([name, url, len(got), sum(funcs[a][0] for a in got)])
    recent = []
    for c in reversed(commits):
        addrs = sorted((a for a in c[6] if a in owner and commits[owner[a]] is c), key=lambda a: -funcs[a][0])
        if addrs:
            recent.append([c[0], c[1], c[2], c[3], c[5], len(addrs), sum(funcs[a][0] for a in addrs), addrs[:3]])
        if len(recent) == 12:
            break
    return table, recent, sources


def ready(claims, n=12):
    """[[addr, effort, why]]: what `make next` would hand out, for the site."""
    sys.path.insert(0, str(ROOT / "tools"))
    import brief
    w = brief.World(claims)
    order, fuzzy = brief.ranked(w)
    return [[a, w.effort(a), "; ".join(brief.why(w, a, fuzzy))] for a in order[:n]]


# --- data.json: everything the GitHub Pages site needs ------------------------
def write_site(out, funcs, lib, names, state, saga, total, by, pct, claims, hist, who, paid):
    import datetime
    where, src_name = {}, {}
    # the declarator after the annotation: past comments, #if 0 and externs, up to its { or ;
    decl = re.compile(r"//\s*(?:FUNCTION|STUB):\s*LEGOBATMAN\s+0x([0-9a-fA-F]+)\n"
                      r"(?:\s*(?://|#).*\n|\s*extern\b[^(\n]*;.*\n)*\s*([^{;#]{0,400}?)\s*[{;]")
    for f in list(ROOT.glob("src/**/*.c")) + list(ROOT.glob("src/**/*.cpp")):
        text = f.read_text(errors="ignore")
        for m in decl.finditer(text):
            a = int(m.group(1), 16)
            where.setdefault(a, f.relative_to(ROOT).as_posix())
            src_name.setdefault(a, " ".join(m.group(2).split()))
    code = {MATCHED: "m", STUB: "s", NAMED: "n", UNKNOWN: "u"}
    fuzzy = fuzzy_scores(stale=True)
    notes = stub_notes(state)
    home = homes({a: f for a, f in funcs.items() if a not in lib}, where)
    units = sorted(set(where.values()) | set(home.values()))
    unit = {u: i for i, u in enumerate(units)}
    rows = []
    for a in sorted(funcs):
        s, gname = funcs[a]
        st = code[state[a]] if state[a] in (MATCHED, STUB) else "l" if a in lib else code[state[a]]
        name = src_name.get(a) or names.get(a) or (None if gname.startswith(("FUN_", "thunk_")) else gname)
        short = (name or "").split("(")[0].split(" ")[-1].lstrip("_")
        stub = state[a] == STUB
        row = [a, s, st, name,
               unit[where[a]] if a in where else None,
               saga.get(short) if name else None,
               "confirmed" if METHOD.get(a) == "confirmed" else
               None if a in src_name else METHOD.get(a),
               fuzzy[a][0] if stub and a in fuzzy else None,
               claims[a][0] if a in claims else None,
               notes[a][0] if stub else None,
               unit[home[a]] if a in home else None,
               1 if stub and a in fuzzy and not fuzzy[a][1] else None]
        while row[-1] is None:
            row.pop()
        rows.append(row)
    areas = [[n, d, 0, 0, 0, 0, 0] for n, d in [a[:2] for a in AREAS] + [AREA_REST]]
    for a, (size, _) in funcs.items():
        if a not in lib:
            r = areas[area_of(where.get(a) or home.get(a))]
            r[2] += 1
            r[4] += size
            if state[a] == MATCHED:
                r[3] += 1
                r[5] += size
            elif state[a] == STUB:
                r[6] += size
    areas.sort(key=lambda r: (r[0] == AREA_REST[0], -r[4]))
    try:
        sha = subprocess.run(["git", "-C", str(ROOT), "rev-parse", "HEAD"], capture_output=True, text=True,
                             check=True).stdout.strip()
    except (OSError, subprocess.SubprocessError):
        sha = None
    data = {
        "generated": datetime.date.today().isoformat(), "sha": sha, "repo": REPO,
        "text": [TEXT_LO, TEXT_HI], "total": total, "pct": round(pct, 3),
        "counts": {k: by[k][0] for k in (MATCHED, STUB, NAMED, UNKNOWN)},
        "bytes": {k: by[k][1] for k in (MATCHED, STUB, NAMED, UNKNOWN)},
        "anchors": anchors(),
        "claims": {n: who for n, who in set(claims.values())},
        # a function row: addr, size, state (m s n u l), name, unit it is
        # annotated in, saga body, how its name was paired, stub's fuzzy %,
        # claim issue, stub's blocker, unit it probably belongs to, 1 when the
        # fuzzy % is from before its file last changed; trailing nulls dropped
        "units": units,
        "functions": rows,
        "blockers": [list(b[:3]) for b in BLOCKERS],
        "notes": {a: n for a, (_, n) in notes.items() if n},
        "history": hist,
        "people": who[0],
        "machines": who[1],
        # [name, what it is, functions, matched, bytes, matched bytes, stub bytes]
        "areas": areas,
        # [who, GitHub login or null, functions, bytes, models], most bytes first
        "credits": paid[0],
        # [time, sha, PR, who, models, functions, bytes, biggest addresses], newest first
        "recent": paid[1],
        # [name, url, functions, bytes]: code that was someone else's before we matched it
        "sources": paid[2],
        "next": ready(claims),
    }
    shutil.copytree(ROOT / "site", out, dirs_exist_ok=True)
    (out / "data.json").write_text(json.dumps(data, separators=(",", ":")))
    # https://shields.io/badges/endpoint-badge, for the README
    (out / "badge.json").write_text(json.dumps({
        "schemaVersion": 1, "label": "matched", "message": f"{pct:.2f}%",
        "color": "ffd500", "labelColor": "0b0d12"}))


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
        who = crew(argv[argv.index("--contributors") + 1] if "--contributors" in argv else None)
        write_site(out, funcs, lib, names, state, saga, total, by, pct, claims, history(funcs, lib), who,
                   credits(funcs, lib, who[0]))
        write_todo(out, funcs, state, names, saga, by, claims, pc)
        print(f"site: {out}/index.html, todo: {out}/todo.md")


if __name__ == "__main__":
    main(sys.argv[1:])
