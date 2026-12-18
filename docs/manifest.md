# match manifest

CI has no copy of the game, so it can't compare our code with the original.
`tools/symbols/manifest.tsv` lets it anyway: per function, a hash of the
original's bytes. CI compiles `src/`, hashes our bytes the same way, compares.

```
make check                   # what CI runs (needs VC8, not the exe)
tools/manifest.py generate   # rebuild it (needs the exe; maintainers)
```

## what's in it

One line per possible (start, length) of a function in the game:

| column | what |
|---|---|
| `addr` | where the function starts |
| `len` | how long it could be (601 addresses have 2+ candidates) |
| `hash` | sha256 (128 bits) of the original's bytes, operands below zeroed |
| `relocs` | `offset:target` the original calls/jumps to (must be relocations in ours) |
| `values` | `offset:value` address-like operands (relocation in ours, or exactly this value) |

`tools/symbols/consts.tsv` goes with it: `addr kind hash` for read-only data the
operands point at (`4`/`8` = a float/double of that size, `s`/`w` = a narrow/wide
string up to its NUL), 64 bits of sha256 each, so a float constant or string
literal can be compared without the bytes being published.

Built from the exe and `tools/symbols/functions.tsv` only: never from `src/`,
so a PR can't change what it's checked against. `tools/symbols/starts.txt` lists
the 3 starts nothing in the exe points at.

## what a pass proves

Same as `make match`: identical bytes outside relocations, plus relocations
sit exactly where the original's operands are, plus the length is one the
original's code allows (ends on an instruction, nothing earlier jumps past it,
only padding up to Ghidra's size). A wrong guess in the manifest can make a correct match fail
(tell us), never a wrong one pass.

**Relocation targets** (a whole-tree `make check`; not when you name files):
every relocation of our object is resolved to a game address without the exe
and compared with what the manifest recorded for that operand: target +
addend must equal it, after following the re-link's incremental-link thunks.
Resolved by `// GLOBAL:` (the same file's annotation wins), the exact mangled
name of an annotated function (a `// STUB:` by unique name), a label in the
function's own section (jump tables), `__real@` float constants and string
literals (our bytes hashed and compared with `consts.tsv`; `__FILE__` strings
are skipped). So loading the wrong global, calling the wrong function or a
wrong struct offset in an addend fails with `DIFF ... relocation at +0x..`.
A target nothing names (a global without `// GLOBAL:`, an overloaded or
template function nobody annotated) is counted as "unverified" and not
checked: annotate it to get it checked. The same logic runs against the exe as
`tools/reloccheck.py` (pre-commit hook).

**Layout:** the linker lays one translation unit out contiguously, so the
matched functions of one `.cpp` must sit in one address range that no other
file's functions interleave with. `make check` fails with `LAYOUT` naming both
files and the functions that cross. Files that don't hold yet (names from the
Mac build that mix several originals, functions filed in the wrong place) are
listed with a measurement in `LAYOUT_EXEMPT` in `tools/manifest.py`; split the
file and delete its entry (an entry that no longer interleaves is an error).
Folded inlines and templates that land elsewhere go in the same table.

CI also refuses, in `src/`: inline asm, `_emit`, `naked`, custom code sections
(hand-written bytes aren't decompiling), odd file names, and annotations it
can't check (in headers, or not on a function), `#line`, symlinks, and
includes from outside `src/` and the toolchain.

## what it publishes

Measured 2026-12-13, 17,357 entries, 2.6 MB (plus 23,068 constant hashes, 0.6 MB):

- **in the clear:** function addresses and lengths, call targets, every
  address-like operand. That's the call graph: anyone with the game gets it from Ghidra.
- **hashed:** the rest. A hash can be brute-forced only when few bytes are
  unknown: 2,221 functions have 4 or fewer (11 KB, 0.4% of the code, 2^32
  guesses each), nearly all thunks and 1-3 instruction stubs. A smarter attack
  in testing got 555 functions of 24 bytes or less; nothing bigger.
- **hashed, short:** the 4- and 8-byte float constants and the strings in
  `consts.tsv` (64 bits each). Those can be guessed: a float from its hash in
  seconds, a short string from a dictionary. They are values and identifiers,
  not code; the hash only lets CI confirm a literal without the original's text.

For scale: the 5,000+ functions already matched in `src/` compile to the exact
original bytes, over half a megabyte. That's what a matching decomp is.

## when it's wrong

`make check` says `no manifest entry` or `the original's could be N B` but
`make match` says MATCH: open an issue with the address. Fix goes in
`starts()`/`ends()` in `tools/manifest.py` (or `starts.txt`), then regenerate.
