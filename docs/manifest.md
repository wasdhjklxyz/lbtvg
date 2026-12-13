# match manifest

CI has no copy of the game, so it can't compare our code with the original.
`tools/symbols/manifest.tsv` lets it anyway: per function, a hash of the
original's bytes. CI compiles `src/`, hashes our bytes the same way, compares.

```
make check                   # what CI will run (needs VC8, not the exe)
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

Built from the exe and `tools/symbols/functions.tsv` only: never from `src/`,
so a PR can't change what it's checked against. `tools/symbols/starts.txt` lists
the 3 starts nothing in the exe points at.

## what a pass proves

Same as `make match`: identical bytes outside relocations, plus relocations
sit exactly where the original's operands are, plus the length is one the
original's code allows (ends on an instruction, nothing earlier jumps past it,
only padding up to Ghidra's size). A wrong guess in the manifest can make a correct match fail
(tell us), never a wrong one pass.

**Not checked yet:** what a relocation points at. Loading the wrong global
still passes, same as `make match`. `tools/reloccheck.py` (pre-commit hook,
needs the exe) catches it. Moving that into CI is the next step.

CI also refuses, in `src/`: inline asm, `_emit`, `naked`, custom code sections
(hand-written bytes aren't decompiling), odd file names, and annotations it
can't check (in headers, or not on a function), `#line`, symlinks, and
includes from outside `src/` and the toolchain.

## what it publishes

Measured 2026-12-13, 17,357 entries, 2.6 MB:

- **in the clear:** function addresses and lengths, call targets, every
  address-like operand. That's the call graph: anyone with the game gets it from Ghidra.
- **hashed:** the rest. A hash can be brute-forced only when few bytes are
  unknown: 2,221 functions have 4 or fewer (11 KB, 0.4% of the code, 2^32
  guesses each), nearly all thunks and 1-3 instruction stubs. A smarter attack
  in testing got 555 functions of 24 bytes or less; nothing bigger.

For scale: the 5,000+ functions already matched in `src/` compile to the exact
original bytes, over half a megabyte. That's what a matching decomp is.

## when it's wrong

`make check` says `no manifest entry` or `the original's could be N B` but
`make match` says MATCH: open an issue with the address. Fix goes in
`starts()`/`ends()` in `tools/manifest.py` (or `starts.txt`), then regenerate.
