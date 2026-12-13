# third-party libs and per-TU flags

saga-pc's notes on the same compiler: [`README.md`](https://github.com/opensagadev/saga-pc/blob/main/docs/compiler/README.md) (local copy under `ref/saga-pc/docs/compiler/`).

Vendored libraries, per-TU compiler flags, and code that cannot be matched from C.

- [confirmed] **Third-party libs** (libvorbis 1.2.0, libogg 1.1.3): match them from the
  real source in `ref/` (see setup.md), in file order, so their own
  custom-convention statics come out right.
- [confirmed] **Per-TU flags** (`NO_GS` in `tools/match.py`): the libvorbis 1.2.0 core
  was built with `/GS-`; vorbisfile.c (libvorbisfile upstream) and libogg
  1.1.3 match with the game's `/GS`. Third-party code goes under `src/lib/`.
- [confirmed] **Not matchable from C**: the NVIDIA PerfKit `nvpmapi` loader stub at
  0x532820..~0x5329b7 (hand-written asm, `pushal`). OpenAutomate SDK 0.5.0.7
  is at 0x533490..0x533be6 (`batman/pc/openautomate_unk.cpp`).
