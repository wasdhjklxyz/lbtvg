# One prototype per function

`tools/protos.py` lists names declared with more than one distinct prototype
under `src/` (`--engine`: only `src/nu2api`, `Nu*` and libc names). The
engine helpers with a plain-typed definition are now declared once, in a
header next to the definer's area:

| header | names |
|---|---|
| `nucore/nustring.h` | `NuStr*`, `NuSPrintf`, ... |
| `nucore/numem.h` | `NuMemCpy`, CRT `memset`/`memcpy` |
| `nucore/nufile.h`, `nucore/nuthread.h` | `NuFileOpen/Close`, `NuThread*` |
| `numath/nufloat.h` | `NuFsqrt`, `NuFmod` |
| `numath/nutrig.h` | `NuAtan2D`, `NuAtan2DA` |
| `numath/nurand.h` | `qrand`, `NuRandFloat` |

The header text is the definer's prototype. Callers drop their local copy.

## Why the rest stay

- [confirmed] Linkage is part of the bytes. VC8 `/EHsc` assumes `extern "C"`
  functions don't throw, so a C++-linkage `NuThreadCriticalSectionBegin` adds an
  SEH/EH frame to `OggReader::OggReader` (0x0053ab50) that the original lacks. The
  thread functions are `extern "C"` everywhere now; the definer's
  C++ linkage was never load-bearing.
- [confirmed] Names with several struct views (`NuVecAdd` with `Unk4198e0Vec`/
  `BugPitV3`, `NuMtlUpdate` with 24 per-file types, `NuFPar*` with
  `Unk5e7980Fpar`/`EpNufpar`/`LAPFpar`, `NuSpecial*` with `void *`) are
  deliberate: each TU defines only the fields it reads. They are overloads, so
  mangled names differ; they cannot share one header yet.
- [confirmed] `numtx.h`/`nuvec.h`/`nufpar.h` could not simply be included from
  every caller. Dozens of TUs define their own `nuvec_s`/`numtx_s` (redefinition
  errors), and the definers' `NuAngVecUnk`/`NUQUAT` params are not declared in
  those headers. A trial pass (130+ files) failed to compile for those reasons.
- [likely] Fix those by first moving the per-file struct definitions onto the
  shared `nuvec_s`/`numtx_s`, then declare `NuVec*`/`NuMtx*`/`NuFPar*` once.
- [confirmed] `__fastcall` register-convention statics and the header-static
  inline copies (`NuVecScaleInline` etc., `nuinline_unk.h`) are left alone;
  they are not external declarations.
- [confirmed] `.c` files keep their own declarations (headers hold C++ linkage).
  `nufloat.h` is C-safe because `gamelib/*.c` reach it via `nuinline_unk.h`.
- [open] `qrand` has two definitions, `numath/nuvec_unk.cpp` and
  `gameapi/utilities_unk.cpp`; the header follows the first.
- [open] Header spelling is the definer's (`int`/`unsigned`, `f32`, ...), so the
  tool normalises i32/int, u32/unsigned int when comparing.
