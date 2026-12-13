# inlining and translation units

saga-pc's notes on the same compiler: [`inlining.md`](https://github.com/opensagadev/saga-pc/blob/main/docs/compiler/inlining.md), [`fragile-flips.md`](https://github.com/opensagadev/saga-pc/blob/main/docs/compiler/fragile-flips.md) (local copy under `ref/saga-pc/docs/compiler/`).

Same-TU inlining, header statics, what VC8 knows about the rest of the TU, and TU boundaries found so far.

- [confirmed] **Callees from another file that appear inlined** (`NuStrCpy`, small file
  readers) match when copied in as a `static inline` helper or an open-coded
  loop; large ones need `__forceinline`.
- [confirmed] **A callee defined in the same file changes the caller's register
  allocation**, even without `/GL`: if a caller stops matching when its callee
  is added next to it, they were in different files.
- [confirmed] **Empty varargs debug statics vanish** when called from an inline helper;
  declare them `extern` to keep the call.
- [confirmed] **An empty static varargs stub** keeps its calls (and the compiler knows it
  clobbers nothing) only if a call passing it a pointer appears earlier in the
  file; an `extern` declaration keeps the call but loses that knowledge.
- [confirmed] **Inlined copies keep the source's store order** even when the standalone
  copy of the callee was scheduled differently: trust the inlined one.
- [confirmed] **`mov eax, 1; mov [x], al` plus a tail-duplicated store** is an inlined
  static helper returning int.
- [confirmed] **Inlined struct-copy helpers** (AIMoveInstruction) need `__forceinline`.
- [confirmed] **Empty static debug functions** (0x6a10a0) vanish from callers compiled
  before the first call that passes it a pointer; declare them
  `static void F(...) {}` in the same TU.
- [confirmed] **A `__forceinline` wrapper lays out differently** from the same body
  written in place (AIMoveInstruction).
- [confirmed] **Known TUs**: 0x6a19a0..0x6b3370 (aiscript + aistate + start of AIBugPit),
  0x6ac0d0..0x6bbf62 (formation). `tools/scratch/callers.py ADDR` finds them.
- [confirmed] **Earlier functions in the TU change codegen**: VC8 reuses what it knows
  about them (callee-preserved registers, "never returns"). CD3DCore::
  PreInitialize only matched in its own file, where ExitNow isn't visibly
  noreturn.
- [confirmed] **`x = p ? (p->Init(), p) : NULL`** gives the `xor esi, esi; mov [x], esi`
  null arm of an inlined constructor.
- [confirmed] **Same-TU callee inlining**: an `extern "C"` callee defined in the TU got
  inlined, the same callee as C++ did not (NuEffectTexCreate2D).
- [confirmed] **Header-static copies**: VC8 emits an out-of-line copy of every static a
  TU references, even when every call was inlined (unreferenced ones are not
  emitted), and its custom register convention comes out identical from the
  same source. Shared bodies live in `nu2api/numath/nuinline_unk.h` and
  `numtx_inline_unk.h`. A TU whose real code is not written yet gets an
  `unk_<addr>.cpp` with the annotated prototypes and an unannotated
  `Unk_InlineUser_<addr>` that references them. **Replace that function with
  the TU's real code** when you match it. `tools/scratch/hdrstatics_*.py`
  finds the copies.
- [confirmed] **A search loop whose miss gives 0** matches as an inline helper with
  `return i` / `return 0`, not as goto.
- [confirmed] **The `nupad_gen.cpp` TU starts before 0x6d5700** and holds nufile, nufpar,
  implode and nurdp code too.
- [confirmed] **Unity TUs**: 0x6d24b0..~0x6e0e16 is ONE translation unit holding what
  saga splits into nufile, nufpar, nufilepak, nuqt, nurdp, nuheap and the pad
  code (in our tree: `src/nu2api/nucore/nupad_gen.cpp`). Static helpers'
  conventions only match with all their callers in that file. Expect more
  engine code to be built this way: check `callers.py` before splitting a
  range into saga's file layout.
- [confirmed] **VC8 knows every function defined anywhere in the TU**, even later in the
  file: it inlines them, knows which don't write memory
  (`for (j < NuStrLen(s))` becomes one call before the loop), and drops
  calls to empty bodies.
- [confirmed] **TU extents**: the nucore unity TU runs to 0x6e1b86
  (NuFileSmallFileManager::Init at 0x6e1b40); numem is its own TU from
  0x6e1b90 (own empty debug statics at 0x6e1b90/0x6e1bb0); 0x6d5320 inlines
  NuTimeSub (shares a TU with nutime).
- [open] **Empty debug hooks inlined into many copies** are dropped in early
  functions but kept in later ones in the original; ours keeps no-arg calls
  everywhere and drops string-arg calls everywhere. Unsolved (0x6d2fe0,
  NuFilePatchAddress, NuDatFileLoadBuffer).
- [confirmed] **Inline budget**: when ours stops inlining a repeated callee (second
  NuStrCpyW), open-code that copy.
- [confirmed] **Inlined memcmp**: the original branches straight to the mismatch path;
  ours computing -1/0/1 first means a different source shape.
- [confirmed] **Identical empty functions may be folded by the linker (ICF)**: declare
  one extern (call kept) and define another in the TU (caller keeps its
  registers); matched 0x6d07b0.
- [guess] **`nufile_pc.cpp` + `nufile_ps_unk.cpp` (+ probably `nutime_pc.cpp`) are
  one TU**: getpointer and NuThreadCriticalSectionBegin inline into
  NuPSFileOpen.
- [confirmed] **A chain the original inlines** matched written in place; a
  `__forceinline` helper moved a pointer from edi to the stack.
- [confirmed] **An empty static varargs hook called with no arguments** is kept, and
  treated as clobbering nothing, only if an earlier call in the TU passes it
  a pointer (LoadGizmoSys; the real earlier caller is RegisterGizmoTypes
  0x5bbb40, stood in for by `Unk_InlineUser_RegisterGizmoTypes` until it is
  matched). Declaring the hook `extern` keeps the call but assumes eax dies.
- [confirmed] **A same-TU helper with a constant-size memset** is inlined at that call
  site only; calls with a variable size stay calls (GizmoBufferAlloc in
  CreateGizmoSys).
- [confirmed] **A dead store survives only through an inlined helper**: SetTrans has to
  call NuVec4Copy and then set `w`; writing the fields directly drops a store.
- [confirmed] **Header-static families**: `tools/scratch/families.py` ranks groups of
  byte-identical functions (calls masked) and names the copy already
  matched, so each remaining copy is an annotation in its own TU. A
  prototype used from C and C++ TUs wants `struct tag` parameter types
  (NuVecNorm).
