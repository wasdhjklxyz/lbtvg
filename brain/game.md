# the game

LEGO Batman: The Videogame (2008, Traveller's Tales), PC. Details and
evidence: `docs/recon.md`.

## the code

- [confirmed] Three layers, from leaked `__FILE__` paths:
  - `nu2api/` is TT's engine ("NuCore"): `nucore` files and memory, `nu3d`
    rendering, `numath`, `gamelib`.
  - `gameapi/` is the game framework shared across TT's LEGO games: AI
    scripts, cutscenes, the editor, terrain, menus.
  - `batman/` is this game.
- [confirmed] File naming: `*_gen.cpp` is platform-generic, `*_pc.cpp` or
  `pc/` is the PC backend, `nu*` is engine, `Ed*` is the editor (which shipped
  in the retail exe).
- [confirmed] Mixed C and C++ (`terrain.c` next to `.cpp`); C functions need
  `extern "C"` in C++ headers. RTTI is off in most files, so classes come
  from vtables and constructors, not type info.
- [confirmed] Source files are laid out in link order. A `.cpp` is one
  contiguous run of the exe, so a function's neighbours tell you its file
  (`make brief` says which; `tools/linkmap.py` brackets it between two known
  files).
- [confirmed] Static libraries matched from their own sources: libvorbis
  1.2.0, libogg 1.1.3. [likely] The VC8 CRT, dxerr9, NVIDIA PerfKit and
  OpenAutomate are library code, not counted in progress.

## where it comes from

- [likely] LEGO Star Wars: The Complete Saga, LEGO Indiana Jones and LEGO
  Batman share one codebase; TCS even contains half of Batman's code (per a
  [saga](https://github.com/opensagadev/saga) contributor).
- saga decompiles TCS for Android (`ref/saga`). Its bodies are a starting
  point, not an answer: different compiler, different options, sometimes a
  different version of the function. Names and types carry over best.
- [confirmed] saga-pc decompiles TCS for PC (GOG) with our compiler and flags
  (VC8 SP1 14.00.50727.762, `/O2 /Gy /GS /MT`; `ref/saga-pc`). A function
  that's exact there is VC8 source for this engine. When its size there equals
  ours it is usually a drop-in, give or take names and struct changes. TCS PC
  even carries Batman's PC layer (`pcbatman.cpp`, `PcbatmanNuError` at its
  0x401000). Look there before writing anything from scratch; `make brief`
  does it for you.
- [confirmed] Names come from the Mac build's symbols, paired by
  similarity. `make brief` says how each pairing was made; weak methods can
  be wrong, so check that the code agrees with the name.

## the binary

- [confirmed] `LEGOBatman.exe` is a 2025 re-link of the 2008 code with the
  same compiler (VC8 SP1, `/O2`-style, x87 floats, static CRT). The 2008
  PC demo (`LEGOBatmanDemo.exe`) has the same Rich header and a debug menu
  whose strings name functions that retail has unnamed.
- [confirmed] Calls go through incremental-link `jmp` thunks at
  0x401005-0x402996; vtables and callback tables point at thunks, not
  functions.
- [confirmed] Jump tables sit in `.text` right after their function, and
  `catch` blocks are separate small functions that are not 16-aligned. Tools
  (ghidra included) miss starts around both; see `vc8/tooling.md`.
- [confirmed] Every game function except those `catch` blocks starts
  16-aligned, padded with `int3`.
