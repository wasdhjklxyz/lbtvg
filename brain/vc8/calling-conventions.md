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
- [confirmed] **"Called from another file" often means the static already exists there**:
  when a register-convention static's only caller is a *matched* function in another
  file, the static frequently already sits in that caller's TU as an *unannotated*
  saga-body static (emitted, referenced). Annotate it there and delete the misplaced
  stub — no stand-in needed. 0x6fd880 VisibilityTransformFour / 0x6fd3a0
  VisibilityAbsoluteFour were already in nuportal_unk.cpp (callers 0x717f90/0x717d80).
  **CAVEAT — the LAYOUT rule**: only annotate a static there if its address falls in
  that file's range. 0x6fd880/0x6fd3a0 sit in *numainfilter's* range (0x6fcc80-0x7012f0)
  while nuportal's other functions are 0x717xxx, so annotating them stretched nuportal's
  matched range across 9 files and failed `make check`'s verify_layout. They were left
  unannotated (still emitted for their callers). A static whose address is in another
  file's range needs a LAYOUT_EXEMPT entry or a file-boundary fix before it can count.
- [confirmed] **Static convention by frame shape** (nu3d SSE family, 2026-12-18): a
  *no-frame* leaf static (starts straight into flds/fx, no `and esp,-16`) puts arg1 in
  `ecx`, arg2 in `eax` (VisibilityAbsoluteFour, NuMtxCopyRaw). An *aligned-frame* static
  (`push ebp; mov ebp,esp; and esp,-16`) puts arg1 on the **stack**, arg2 in `ecx`
  (VuVecNormaliseSse out/src, AnimQuatAlign). 3-4 args: arg1->stack, arg2->ecx,
  arg3->edx/eax (VisibilityTransformFour, AnimQuatLerp). **Param order decides which arg
  lands where** — VuVecNormaliseSse matched only as `(out, src_)`, the mirror `(src_, out)`
  flipped it. When a static is dropped, mark it `static` + add an unannotated
  `Unk_InlineUser_<addr>` caller in the same TU (inlining-and-tu.md), then permute the
  param order until the bytes match.
