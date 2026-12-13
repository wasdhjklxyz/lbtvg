# contributing

Help is welcome: humans, AI agents, or both. The goal right now is getting to
100% matched; naming and struct cleanup come after.

## 1. set up

You need your own copy of the game (Steam app 21000). Nothing from the game is
in this repo and nothing ever will be. Full details are in `docs/setup.md`;
the minimum to match functions is:

```
git clone --recurse-submodules https://github.com/wasdhjklxyz/lbtvg
cd lbtvg
nix develop          # or the manual path in docs/setup.md
make hooks           # once per clone
# copy LEGOBatman.exe from your install into orig/
make verify          # sha1 must match orig/checksum.sha1
make vc8 dxsdk       # compiler + DirectX SDK, fetched from Microsoft
make match           # should end with 0 differ
```

Ghidra (`make ghidra-import`, 30-60 min) is optional: `make new` and
`make match` don't need it, but it is the easiest way to read the original.

## 2. claim something

Comment on the pinned tracking issue with what you're taking: a source file,
a subsystem, or an address range (`docs/todo.md` and the
[progress map](https://wasdhjklxyz.github.io/lbtvg/) show what's open). Claims
with no PR or update after two weeks are up for grabs again.

## 3. match

`docs/workflow.md` is the whole loop. The short version:

```
make new                 # random small todo that saga has a body for
make new FUNC=0x5b2ce0   # or a specific one
make match FUNC=0x5b2ce0 # until it says matched
```

- **matched** = a `// FUNCTION: LEGOBATMAN 0x...` annotation and `make match`
  shows no DIFF for it. That's the only definition.
- **close but not exact?** Mark it `// STUB:` and send it anyway. Stubs show
  up on the map with a fuzzy %, and someone can finish it later.
- Read the card in [`brain/vc8/`](brain/vc8/README.md) for your kind of diff
  before fighting the compiler: most diffs have been seen before.

## 4. send a PR

- Commit through the hooks (`make hooks`). They format, re-check every
  matched function you touched (the whole tree if a header changed), and
  refresh `tools/symbols/sizes.tsv` / `fuzzy.tsv`. Don't use `--no-verify`.
- Don't commit `docs/todo.md` or `site/data.json`. CI
  regenerates them after merge, so PRs never conflict on them.
- Smaller PRs merge faster: one file or subsystem is ideal.
- Title it `area: what changed` (`gameapi: match Door_RegisterGizmo`); it
  becomes the commit subject. PRs touching only `src/` (and `brain/`) merge
  themselves when CI is green; anything else waits for a maintainer.
- CI re-checks every match without the exe (`make check`, same thing locally;
  how: `docs/manifest.md`). Red means something doesn't match; the job
  summary says what.

## shared headers

Struct layouts and globals live in shared headers (`*_unk.h` etc.), and a
wrong field can break functions you never touched. Edit them freely, but
always run a full `make match` after (the hook does this when a header is
staged). If a function is blocked on a type nobody has worked out yet, open an
issue with the `blocked` label naming the type and the functions waiting on
it.

## AI agents

Fully allowed. Agents should read `CLAUDE.md`, `docs/setup.md` and
`docs/workflow.md` first, run everything inside `nix develop`, and never write
to `orig/`. The same rule applies to everyone: it counts if it matches.

One hard rule, for transparency: a commit an AI helped write ends with a
trailer naming it, e.g. `Co-Authored-By: Claude <noreply@anthropic.com>`.
PRs with one get the `agent` label automatically
(`.github/agent-trailers.txt`; add your tool's if it's missing).

## never commit

Game files, exes or DLLs, disassembly dumps, the Ghidra project, or anything
from leaked or confidential sources. `orig/*.exe`, `ghidra/`, `toolchain/`
and `build/` are gitignored for a reason.
