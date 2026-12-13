# calling conventions and registers

saga-pc's notes on the same compiler: [`calls-and-hooks.md`](https://github.com/opensagadev/saga-pc/blob/main/docs/compiler/calls-and-hooks.md), [`registers.md`](https://github.com/opensagadev/saga-pc/blob/main/docs/compiler/registers.md) (local copy under `ref/saga-pc/docs/compiler/`).

Custom register conventions of statics, ebx/esi/edi arguments, and stack vs register argument puzzles.

- [confirmed] **`mov eax, ecx` at entry** of a member function usually means it returns
  `this`.
- [confirmed] **Static functions can get custom register conventions** even without
  `/GL` (arguments in `esi`/`edi`). They only exist if a caller in the same
  TU references them; match the caller and the static together.
- [confirmed] **A static with a register convention called from "another file" means our
  file boundary is wrong**, not LTCG (the Rich header rules `/GL` out; see
  recon). VC8 picks custom conventions for statics when it sees every caller
  in the TU. Find the callers (scan `.text` for `e8`/`e9` rel32 to the
  address) and put them in the static's file. Example: AIScriptCopyString
  0x6a1a90 is called from 0x6a1cd4..0x6a2ddd and 0x6b2f82..0x6b32a3, so
  those are one TU.
- [confirmed] **Custom-convention register args differ from ours** (AIScriptCopyString:
  our cl passes buf_end in `ebx` too). `ebx` args are rare in the original
  but exist (the OA static 0x533a00 gets one from oaInit 0x533aca), and
  some OA statics where the original uses a register get plain cdecl from
  our cl. It is not the compiler version (RTM does the same; SP1 is
  confirmed, see recon).
  The original reads such args from the stack into `ebx` itself
  (AIScriptCopyString: `mov ebx, [esp+0xc]`), so look for a different
  parameter split. Stub these for now.
- [confirmed] **Dllimport functions (Bink, Sleep) are cached in registers**;
  function-pointer globals are not.
- [confirmed] **A register-convention function can't carry a global's name**: if the
  Mac symbol is global (`T`) and called from another file, the pairing is
  wrong (rejected.txt).
- [confirmed] **Two-register statics** (esi = object, edi = world) match from plain C; a
  static whose only callers inline it is still emitted out of line with the
  custom convention.
- [confirmed] **Solved (run 36): no custom-convention arg ever goes in `ebx`** in a TU
  that contains a function with an over-aligned stack local
  (`__declspec(align(8|16))`; plain `double` arrays and aligned globals
  don't count). `<xmmintrin.h>` alone triggers it: its inline
  `_mm_cvtpi8_ps` references `_mm_cvtpi16_ps`, which has a `__m128` local,
  so c2 compiles it even though nothing is emitted. `common.h` includes it;
  that flipped 25 stubs unchanged (AIScriptCopyString, CC_ParseLayer*,
  make_code, ImplodeMakeTree, NuHeapBlock_SplitFreeBlock, ...). The arg
  that would have been in `ebx` goes on the stack instead, so **which
  register a param wants depends on the callee's own register allocation**:
  adding/removing locals moves it (two length locals pushed gizmo_sys
  esi -> ebx -> stack in GizmoSys_WriteToErrorLog). The caller never
  decides. Ruled out alone: alloca, EH, SEH, varargs, inline asm, /GS
  buffers, i64 math, `_ftol`, setjmp, `<mmintrin.h>`, d3dx9.
  Still open: spline in edi (ours) vs eax (SplinePointAngles).
- [confirmed] **The parser/version-in-a-register puzzle also shows as `eax` (ours) vs
  stack (original)** (GizmoPickupsFixDrawDistanceUnk00634880, GizmoPickups_Load), not just `ebx`.
- [confirmed] **Same-TU register-convention statics mostly come out right** (edi in
  Techno, esi in turret/obstacle); the size/parser-on-stack puzzle remains.
- [confirmed] **Stack vs register args, partly solved**: making a static non-static gave
  the original's stack args (read_offset_len/read_literal_len). A char
  array in a struct copied as a local adds /GS and can change a static's
  convention too; removing it restored `eax` (GizFlock).
- [open] **`ecx`/`edx` + stack with caller cleanup** also exists
  (GizmoPickupsFixDrawDistanceUnk00634880); `__fastcall` gets the registers but adds
  `ret N`. Open.
- [confirmed] **A static's parameter order picks the stack arg**: the first parameter
  went on the stack, later ones in registers (GizmoPickupsFixDrawDistanceUnk00634880);
  order also decides eax vs edx (GizForce).
- [confirmed] **An arg in `ebx` proves the TU does not include common.h** (see the ebx
  rule): the oa* SDK client is its own TU, and its globals are the Mac's
  statics (FuncTable, InitFlag, PluginPath).
