#!/usr/bin/env python3
"""List functions declared with more than one distinct prototype under src/.

    tools/protos.py [--engine] [-n N] [-v] [NAME ...]

Every file-scope declaration or definition (not static, not inside a body) is
parsed and normalized, so spelling doesn't count as a difference: whitespace,
i32/int, u32/unsigned int, f32/float, `struct`/`const`, parameter names,
`()`/`(void)`, and typedef aliases (NUVEC = nuvec_s). What remains is return
type + calling convention + parameter types. Names whose normalized forms
differ are printed worst first (by declaration count) with one file per form;
-v lists every file. The last line is the count of such names.

--engine keeps names that are declared under src/nu2api, start with Nu, or
are libc (the shared engine, which saga-pc also declares once).

Shipped via the header, a function is one prototype; a file that needs another
view of it on purpose (void* params, a per-file struct, a register-convention
static) shows up here, and brain/ says why it was left.
"""
import argparse, re, sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

LIBC = {"memset", "memcpy", "memmove", "memcmp", "strlen", "strcpy", "strcmp",
        "strcat", "strncpy", "strncmp", "strstr", "strchr", "strrchr", "sprintf",
        "printf", "sqrt", "sqrtf", "sinf", "cosf", "atan2f", "fabs", "floor",
        "ceil", "malloc", "free", "calloc", "realloc", "rand", "srand", "abs",
        "atoi", "atof", "toupper", "tolower", "qsort", "memchr", "sscanf"}

BASE = {"char", "short", "int", "long", "float", "double", "void", "unsigned",
        "signed", "__int64", "bool", "wchar_t"}
PRIM = {"i8": "signed char", "u8": "unsigned char", "i16": "short",
        "u16": "unsigned short", "i32": "int", "u32": "unsigned int",
        "i64": "__int64", "u64": "unsigned __int64", "f32": "float",
        "f64": "double", "uint": "unsigned int", "size_t": "unsigned int"}
CONV = {"__fastcall", "__stdcall", "__thiscall", "__cdecl"}
DROP = {"struct", "class", "union", "enum", "const", "volatile", "extern",
        "__cdecl", "inline", "__inline", "__forceinline", "__declspec"}

def strip(t):
    """Blank comments, string contents and preprocessor lines, keeping every
    offset (and newline) where it was."""
    out, i, n = [], 0, len(t)
    blank = lambda x: re.sub(r"[^\n]", " ", x)
    while i < n:
        c = t[i]
        if t.startswith("//", i):
            j = t.find("\n", i); j = n if j < 0 else j
            out.append(" " * (j - i)); i = j
        elif t.startswith("/*", i):
            j = t.find("*/", i + 2); j = n if j < 0 else j + 2
            out.append(blank(t[i:j])); i = j
        elif c in "\"'":
            j = i + 1
            while j < n and t[j] != c and t[j] != "\n":
                j += 2 if t[j] == "\\" else 1
            lit = t[i + 1:j]
            out.append(c + (lit if lit in ("C", "C++") else "_" * len(lit)) + c)
            i = j + 1
        elif c == "#" and re.fullmatch(r"[ \t]*", t[t.rfind("\n", 0, i) + 1:i]):
            j = i
            while True:
                e = t.find("\n", j); e = n if e < 0 else e
                if e > j and t[e - 1] == "\\" and e < n:
                    j = e + 1
                else:
                    break
            out.append(blank(t[i:e])); i = e
        else:
            out.append(c); i += 1
    return "".join(out)

def statements(t):
    """Yield (statement, in extern "C" block, start, end): text up to a ';' or a
    body's '{' (offsets into t, the end excluding the terminator)."""
    depth = 0       # braces that are real scopes
    paren = 0
    wrappers = []   # brace depth markers for extern "C" { / namespace {
    clink = []      # parallel to wrappers: is it extern "C"
    start = 0
    top = lambda: depth == 0 and not wrappers or (wrappers and depth == wrappers[-1])
    for i, c in enumerate(t):
        if c == "(":
            paren += 1
        elif c == ")":
            paren -= 1
        if top() and paren == 0 and c in ";{":
            s = t[start:i].strip()
            if c == "{" and re.search(r'extern\s*"(C|C\+\+)"$|namespace\s*\w*$', s):
                wrappers.append(depth + 1); depth += 1
                clink.append(bool(re.search(r'"C"$', s)) or (bool(clink) and clink[-1]))
                start = i + 1
                continue
            yield s + (" {" if c == "{" else ""), bool(clink and clink[-1]), start, i
            start = i + 1
            if c == "{":
                depth += 1
            continue
        if c == "{":
            depth += 1
        elif c == "}":
            if wrappers and depth == wrappers[-1]:
                wrappers.pop(); clink.pop(); depth -= 1
                start = i + 1
                continue
            depth -= 1
            if top():
                start = i + 1

TYPEDEF = re.compile(r"typedef\s+(?:struct|union|enum)\s+(\w+)\s*(?:\{[^{}]*(?:\{[^{}]*\}[^{}]*)*\})?\s*\*?\s*(\w+)\s*;")
TYPEDEF2 = re.compile(r"typedef\s+(?:struct\s+)?(\w+)\s+(\w+)\s*;")

def aliases(texts):
    a = {}
    for t in texts:
        for m in TYPEDEF.finditer(t):
            if m.group(1) != m.group(2) and "*" not in m.group(0).split("}")[-1]:
                a[m.group(2)] = m.group(1)
        for m in TYPEDEF2.finditer(t):
            if m.group(1) not in BASE and m.group(1) != m.group(2):
                a[m.group(2)] = m.group(1)
    return a

def canon_tokens(s, al):
    toks = re.findall(r"[A-Za-z_]\w*|\*|&|\.\.\.", s)
    out = []
    for w in toks:
        if w in DROP:
            continue
        w = PRIM.get(w, w)
        seen = 0
        while w in al and seen < 8:
            w = PRIM.get(al[w], al[w]); seen += 1
        out.append(w)
    return out

def norm_type(tokens):
    s = " ".join(tokens)
    s = s.replace("unsigned unsigned", "unsigned")
    s = re.sub(r"\bunsigned\b(?! (int|char|short|__int64))", "unsigned int", s)
    s = re.sub(r"\blong\b", "int", s)
    s = re.sub(r"\bsigned int\b", "int", s)
    return s.replace(" *", "*")

def norm_param(p, al):
    p = re.sub(r"\[[^\]]*\]", " *", p.strip())
    if p == "..." or not p:
        return p
    if "(" in p:   # function pointer: keep the whole thing, minus names
        return norm_type(canon_tokens(re.sub(r"\(\s*\*\s*\w*\s*\)", "(*)", p), al))
    t = canon_tokens(p, al)
    # drop the parameter name: a trailing identifier after >=1 type token
    if len(t) >= 2 and t[-1] not in BASE and t[-1] not in ("*", "&") \
            and not (t[-1] in al or t[-1] in PRIM.values()):
        # `unsigned x` style: previous token must be a type/pointer
        t = t[:-1]
    return norm_type(t)

def split_params(s):
    out, d, cur = [], 0, []
    for c in s:
        if c in "(<":
            d += 1
        elif c in ")>":
            d -= 1
        if c == "," and d == 0:
            out.append("".join(cur)); cur = []
        else:
            cur.append(c)
    out.append("".join(cur))
    return out

SIG = re.compile(r"^(?P<ret>[^()=]*?[\s*&])(?P<name>[A-Za-z_]\w*)\s*\((?P<args>.*)\)\s*(?:const\s*)?(?P<body>\{)?$", re.S)

def parse(stmt, al, clink=False):
    """(name, signature, is_definition) of a function statement, else None."""
    stmt = re.sub(r"\s+", " ", stmt).strip()
    clink = clink or bool(re.match(r'extern "C"(?!\+)', stmt))
    if not stmt or "=" in stmt.split("(")[0] or stmt.startswith(("typedef", "using", "friend")):
        return None
    if re.search(r"\bstatic\b", stmt.split("(")[0]) or "template" in stmt.split("(")[0]:
        return None
    stmt = re.sub(r'extern\s*"C(\+\+)?"\s*', "", stmt)
    stmt = re.sub(r"__declspec\s*\([^)]*\)", "", stmt)
    m = SIG.match(stmt)
    if not m or "::" in m.group("name"):
        return None
    ret = m.group("ret")
    if re.search(r"\b(return|else|delete|new|goto|case)\b", ret):
        return None
    conv = [w for w in re.findall(r"__\w+", ret) if w in CONV and w != "__cdecl"]
    rt = canon_tokens(ret, al)
    rt = [w for w in rt if w not in CONV]
    if not rt:
        return None   # macro call, constructor, ...
    args = m.group("args").strip()
    ps = [] if args in ("", "void") else [norm_param(p, al) for p in split_params(args)]
    sig = " ".join(conv + [norm_type(rt)]) + "(" + ", ".join(ps) + ")"
    return m.group("name"), ('extern "C" ' if clink else "") + sig, bool(m.group("body"))

def records(root):
    """Every function statement under src/: (name, signature, is_definition, file)."""
    files = sorted(p for p in (root / "src").rglob("*") if p.suffix in (".h", ".cpp", ".c"))
    texts = {p: strip(p.read_text(errors="ignore")) for p in files}
    al = aliases(texts.values())
    out = []
    for p, t in texts.items():
        rel = str(p.relative_to(root))
        for st, c, *_ in statements(t):
            r = parse(st, al, c and p.suffix != ".c")   # a .c file's linkage is its language's
            if r:
                out.append((*r, rel))
    return out

def survey(root):
    d = defaultdict(lambda: defaultdict(list))
    for name, sig, _, rel in records(root):
        d[name][sig].append(rel)
    return d

def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--engine", action="store_true", help="only src/nu2api, Nu*, and libc names")
    ap.add_argument("-n", type=int, default=0, help="print only the worst N")
    ap.add_argument("-v", action="store_true", help="list every file")
    ap.add_argument("names", nargs="*")
    a = ap.parse_args()
    d = survey(ROOT)
    rows = []
    for name, forms in d.items():
        if a.names and name not in a.names:
            continue
        if len(forms) < 2:
            continue
        if a.engine and not (name in LIBC or name.startswith("Nu") or
                             any(f.startswith("src/nu2api/") for fs in forms.values() for f in fs)):
            continue
        rows.append((sum(len(v) for v in forms.values()), name, forms))
    rows.sort(key=lambda r: (-r[0], r[1]))
    for c, name, forms in rows[:a.n or None]:
        print(f"\n{name} ({c} declarations, {len(forms)} prototypes)")
        for sig, fs in sorted(forms.items(), key=lambda kv: -len(kv[1])):
            print(f"  {sig}  x{len(fs)}  {', '.join(fs) if a.v else fs[0]}")
    print(f"\n{len(rows)} names with more than one distinct prototype"
          f" (of {len(d)} declared{', engine only' if a.engine else ''})")

if __name__ == "__main__":
    main()
