# workflow

How one function goes from `FUN_xxxxxxxx` to matched. Everything below runs
inside `nix develop` (or the manual environment from `docs/setup.md`) with
the compiler fetched (`make vc8`) and the ghidra project built
(`make ghidra-import`, `make fid`).

## 0. the short way

`make new FUNC=0x...` (or plain `make new` for a random easy todo) does steps
2–4 for you: picks the file (written
neighbours, then subsystem, then saga's file name), inserts saga's body in
address order (pulling missing globals from saga), compiles it and runs the
match. No saga body: it leaves a TODO with the Mac signature. Then fix the
DIFF if there is one, `make fmt`, commit.

## 1. pick a function

Small first. `ghidra/LEGOBatman.exe.stats.tsv` lists every function with its
size; ~475 of them in the game region are 16–48 bytes and make no calls.
Open it in ghidra (`make ghidra`): decompiler for the shape, listing for the
truth, callers for what it is *for*.

## 2. find its home

Source files are laid out in link order and 62 functions reference a leaked
`__FILE__` string, so `docs/linkmap.md` brackets every address between two
known files:

```
tools/linkmap.py 0x0058b6d0
0058b6d0: after [005632c0 terrain.c]  before [0058f350 rtleditor.cpp]
```

- If an anchor pins the file, use it: `src/nu2api/numath/nutrig_gen.cpp`.
- Otherwise use the directory the bracket implies and a placeholder file
  named after the function: `src/gameapi/unk_0058b6d0.cpp`. Move it when
  evidence arrives; the annotation is the identity, not the file.

The tree under `src/` mirrors TT's (`nu2api/`, `gameapi/`, `batman/`), see
`docs/recon.md`.

## 3. write it

reccmp-style annotations, one per function, directly above the definition:

```cpp
// FUNCTION: LEGOBATMAN 0x0058b6d0
int SetUnk0095e230(int value)
{
    int old = g_unk_0095e230;
    g_unk_0095e230 = value;
    return old;
}
```

`// GLOBAL: LEGOBATMAN 0x...` above globals, `// VTABLE:` / `// STRING:`
when those come up (same grammar as reccmp, so its tools apply later).

Naming when the real name is unknown: describe what it does, keep the
address in the name (`SetUnk0095e230`, `struct Unk0051e910`). Rename
everywhere when a caller or a string reveals the real name. Never invent a
plausible-sounding name; that is how wrong names become permanent.

Structs: only declare the fields you have evidence for; pad the rest with
`unsigned char pad[N]` so offsets are explicit. The compiler tells you
types: a field zeroed through `fldz`/`fst` is a float, one zeroed through
`eax` is an int.

## 4. match

```
make match                # every annotated function
make match FUNC=0x0058b6d0
make match-v FUNC=...     # side-by-side disassembly even on a match
```

`tools/match.py` compiles the TU with the VC8 flag set (one place, `CFLAGS`
in the script), finds the function in the `.obj` by demangled name, masks
the 4 bytes at every relocation (the object does not know final addresses;
they show as `??`), and compares against `orig/LEGOBatman.exe` at the
annotated address. Exit code = number of differing functions.

A `DIFF` prints original and recompiled disassembly side by side with `!`
on differing lines. Common causes, in order of likelihood: wrong operation
order or types in the source, a struct field type (`int` vs `float` changes
the instruction), a missing `const`, inlining (`/Ob1` vs `/Ob2`), the
calling convention (`__thiscall` needs a member function).

## 5. commit

`git add src/ && git commit` (no `-m`): with the hooks installed (`make
hooks`, once per clone) the message is pre-filled as `src: <names>` plus the
saga files they came from, and every commit that touches `src/` is
clang-formatted, re-checked with the harness (refused if a `FUNCTION` no
longer matches, or if `tools/reloccheck.py` finds a relocation that points
somewhere the original's doesn't: match.py masks relocations, so a wrong
global, callee, struct offset or float constant would otherwise pass), and
regenerates the README badge, `docs/todo.md` and `site/data.json` (the
progress map at https://wasdhjklxyz.github.io/lbtvg/, published on push)
into the same commit.

## 6. pick the next one

`docs/todo.md` lists every function with a known name that is not done,
grouped by subsystem, smallest first, with the saga file when
opensagadev/saga already has a body for it. It updates itself; never edit it.

## what the numbers mean

`N/M bytes matched` counts only annotated functions. The project-wide
denominator is the game's non-library `.text` (≈3.39 MB, `docs/recon.md`);
progress = matched bytes / that. A progress target will land once there is
enough matched code for the percentage to mean something.

## VC8 habits learned so far

- **Branch order is source order.** `x = a; if (c) x = b;` and
  `if (c) return b; return a;` are the same program and different bytes.
- **`mov eax, ecx` at entry** of a member function usually means it returns
  `this`.
- **Float literals in float arithmetic are promoted to double** (`/fp:precise`):
  the constant lands in `.rdata` as a qword holding the float's value, and
  each float assignment rounds via `fstp`/`fld dword`. Compares and call
  arguments keep dword constants.
- **`x = 0; if (c) x = v;` differs from `if (c) x = v; else x = 0;`** on the
  x87 stack: the first stores the 0 early, the second keeps it and uses `fxch`.
- **Extra stack frame (`sub esp, N`) in a small maths function** means
  address-taken locals, i.e. a same-TU helper like `NuVecSub(&tmp, ...)` was
  inlined, not hand-written temporaries.
- **Duplicate epilogues** (two identical "clear and return 0" tails) mean the
  source had two separate returns; merging them moves callee-saved pushes.
- **Argument pushes are reused** across consecutive calls with identical
  trailing arguments, and `add esp` is deferred over several calls: call order
  in the source must be exact.
- **Static functions can get custom register conventions** even without
  `/GL` (arguments in `esi`/`edi`). They only exist if a caller in the same
  TU references them; match the caller and the static together.
- **Parentheses around a product are visible**: `x + (x3 * -c)` keeps `faddp`
  with a negative constant; `x + x3 * -c` becomes `fsubp` with a positive one.
- **Comparison spelling matters even against zero**: `d < 0.0f` compares
  through `fcomp [mem]`; `0.0f > d` loads a qword 0.0 and compares differently.
  `?:` and if/else differ too (the ternary shares the final `ret`).
- **`test byte [x+1], 4` on a flags word** means the source tested a byte (or
  bitfield), not `u32 & 0x400`.
- **`mov eax, 1; cmp [local], eax`** (the constant parked in the return
  register) comes from wrapping the body in `if (flags) { ... } return 1;`; an
  early `if (!flags) return 1;` gives `cmp [local], 1`.
- **Dead parameter home slots get reused for locals**, and which local lands
  there is not declaration order.
- **Two calls in if/else with different string arguments tail-merge** into
  one call with the shared trailing arguments pushed before the branch; a
  `c ? "A" : "B"` argument instead gives `mov eax, str` in each arm.
- **`static` globals are not reloaded after float stores**; `extern` ones are.
  If a global is re-read in yours but not in the original, make it `static`
  in its file.
- **Callees from another file that appear inlined** (`NuStrCpy`, small file
  readers) match when copied in as a `static inline` helper or an open-coded
  loop; large ones need `__forceinline`.
- **A `/GS` cookie on a local struct** with `char` padding arrays: switch the
  padding to `u32` arrays and the cookie goes away.
- `make new` skips addresses listed in `tools/symbols/skip.txt` when picking at
  random: add the ones you gave up on, with a reason.
- **Local initialisers are stored in declaration order, floats first.**
  Reordering declarations fixes the store order.
- **Distinct globals don't alias**: writing each field of `tab[count]` keeps
  `count` in a register; going through a pointer may not.
- **`s = s + NuStrLen("x") + 1; f(s);`** and `f(s + NuStrLen("x") + 1)`
  allocate registers differently.
- **Adjacent 1-bit bitfields** set from variables merge into one
  and/or/shl sequence.
- **With a /GS buffer, VC8 copies pointer parameters into locals.**
- **A pointer walk (`obj++`)** strength-reduces; `Obj[i]` reloads `Obj` after
  every call.
- **Unsolved:** some originals keep a separate epilogue per early return where
  our build merges them (Action_SetPath, CheckGizAIMessage,
  GetNamedAPIObject). Possibly a per-file flag difference; worth testing
  `/Ob`/`/Oy` variants on one of them.
- **Check then reload**: `if (p->x == 0) return; obj = p->x;` gives
  `cmp [mem], 0` followed by a reload of the field.
- **A loop guard read straight from memory** (`cmp [count]`) means no explicit
  `count > 0` check before the `for`.
- **`b = (x < 0)`** stores through `al`; `if (x < 0) b = 1; else b = 0;`
  stores immediate bytes.
- **`a > b + c` vs `b + c < a`** change the x87 load order.
- **`memset(&node, 0, 8)`** is the `xor eax; mov; mov` that zeroes a list link.
- **A callee defined in the same file changes the caller's register
  allocation**, even without `/GL`: if a caller stops matching when its callee
  is added next to it, they were in different files.
- **Empty varargs debug statics vanish** when called from an inline helper;
  declare them `extern` to keep the call.
- **The same array access written twice** (`a->p->arr[i] != 0 &&
  a->p->arr[i]->f`) gives "cmp [mem], 0 then reload"; a local gives one load.
  Swapping a repeated expression for a local (or back) is a cheap first try
  on a register-allocation diff.
- **An empty static varargs stub** keeps its calls (and the compiler knows it
  clobbers nothing) only if a call passing it a pointer appears earlier in the
  file; an `extern` declaration keeps the call but loses that knowledge.
- **`x = NULL; if ... else if ... x = f(); return x;`** gives a separate
  epilogue per branch.
- **A 3-byte `char` padding array** also triggers the /GS cookie.
- **Inlined copies keep the source's store order** even when the standalone
  copy of the callee was scheduled differently: trust the inlined one.
- `make match FUNC=0x...` on a STUB test-matches it (`STUB-MATCH` means flip it
  to `// FUNCTION:`); stubs never count otherwise.
- **`return c ? 1.0f : 0.0f;`** goes through a stack temporary;
  `if (c) return 1.0f; return 0.0f;` doesn't. A store/reload through the
  parameter slot comes from a *double* ternary (`c ? 1.0 : 0.0`).
- **xor/and/xor on a flag word** is a bitfield assignment: use a bitfield
  struct.
- **A function pointer tested then called** is copied to a local first.
- **`if (a) return 1; if (b) return 1; return 0;`** lays out differently from
  `if (a || b)`.
- **`flags & 0x80000000`** gives `jns`; `(i32)flags < 0` gives `jge`.
- **Copying a global table pointer into a local** keeps the loop's compare
  value in a register.
- **Ghidra misses many small table-reached functions**: scan for `int3`
  padding between known functions to find their starts, then pair them with
  the Mac order.
- **`if (!p) return 1; ...`** gives one shared epilogue; wrapping the body in
  `if (p) { ... }` duplicates the return tails (the other direction of the
  epilogue puzzle above).
- **`p->u64 |= X` through a global pointer** recomputes the address; copying
  the pointer to a local first gives `[eax+0x58]/[eax+0x5c]`.
- **`(u32)x <= 31` and `(u32)x < 32`** compile differently.
- **`obj = c ? x : NULL; if (obj) ...`** matches where nested early returns
  don't.
- **A shared `return 0.0f`** hoists `fldz` above the null checks.
- **Keyword tables name parser callbacks exactly**: .data holds {string,
  code pointer} pairs (through the incremental-link `jmp` thunks);
  `tools/scratch/thunk.py PREFIX TABLE_VA` lists them.
- **Local declaration order** decides `mov ebx, 1` vs `lea ebx, [ebp+1]` and
  the order initial values are stored.
- **`if (a && b) {...}` vs nested `if (a) { if (b) {...} }`** give different
  epilogue-tail order.
- **An explicit `argc > 0` check** loads argc into a register first
  (`mov reg, [argc]; cmp; jle`); a plain `for` guard compares from memory.
- **Float to unsigned `(u8)`/`(u16)`** is inlined with `fnstcw`/`fistp`;
  signed `(i8)`/`(i16)`/`(i32)` call `_ftol2_sse` (checked with cl directly).
- **A statement plus `return 0` duplicated in two branches** was written twice
  in the source.
- **Nested ifs ending in one shared `return 0`** push every callee-saved
  register before the first branch.
- **`cmp` against a qword 1e9, then `jnp`** is a comparison with the double
  literal `1000000000.0`.
- **Char padding in a local struct** brings the /GS cookie back; pad with
  `u32` instead (`ADDPART_s`).
- **Condition tables**: {keyword, condition, init} triples;
  `tools/scratch/condtab.py` lists them with their match state.
- **`if (!a || !b || !c) return 1;` then the body wrapped in `if (obj)`** gives
  the single shared epilogue, and can fix register choice further down
  (EngageBlowup): another angle on the epilogue puzzle.
- **Check-then-reload**: write the pointer chain out each time
  (`packet->pe4->ai`, `WORLD->x`); caching it in a local doesn't match.
- **Frame order of local structs** follows neither declaration order nor
  names; try an array (`nuvec_s v[2]`, OpponentAngle).
- **A float spill slot between two vectors** is a `nuvec_s` local with only x
  and z used (MaulShouldRunAway).
- **Action prologues**: initialise every local (`x = NULL; y = 1;`) before
  the `flags` check.
- **Table entries can be far apart**: a condition's init may live in another
  file (GotCnxCapabilityInit at 0x475e20).
- **`f64 d = call(); x = d * d;`** gives `fmul st0, st0` with no float
  rounding store in between.
- **`-1 - id` and `~id`** compile differently.
- **`static` on file-local globals** (`BT_bolttype`, fade counters) changes
  load scheduling, struct copies included.
- **Half of all keyword-table callbacks are missing from ghidra**: don't
  filter tables by `functions.tsv` sizes (`tools/scratch/kwsumm.py` ranks
  tables by unannotated callbacks; run `kwall.py` first).
- **A static with a register convention called from "another file" means our
  file boundary is wrong**, not LTCG (the Rich header rules `/GL` out; see
  recon). VC8 picks custom conventions for statics when it sees every caller
  in the TU. Find the callers (scan `.text` for `e8`/`e9` rel32 to the
  address) and put them in the static's file. Example: AIScriptCopyString
  0x6a1a90 is called from 0x6a1cd4..0x6a2ddd and 0x6b2f82..0x6b32a3, so
  those are one TU.
- **`or eax, -1` stored as a dword and `al` as a byte** comes from an i32 -1
  and an i8 -1; a u8 0xff is not CSE'd with them.
- **`mov eax, 1; mov [x], al` plus a tail-duplicated store** is an inlined
  static helper returning int.
- **An address-taken local in an inner scope** reuses a dead parameter's
  home slot.
- **fabs via a second local** (`f32 r; *(u32*)&r = *(u32*)&f & 0x7fffffff`)
  differs from the one-slot form.
- **Inlined struct-copy helpers** (AIMoveInstruction) need `__forceinline`.
- **`make new` can paste a huge saga body into a far-off file**: check where
  it landed before matching.
- **Custom-convention register args differ from ours** (AIScriptCopyString:
  our cl passes buf_end in `ebx` too). `ebx` args are rare in the original
  but exist (the OA static 0x533a00 gets one from oaInit 0x533aca), and
  some OA statics where the original uses a register get plain cdecl from
  our cl. It is not the compiler version (RTM does the same; SP1 is
  confirmed, see recon).
  The original reads such args from the stack into `ebx` itself
  (AIScriptCopyString: `mov ebx, [esp+0xc]`), so look for a different
  parameter split. Stub these for now.
- **Empty static debug functions** (0x6a10a0) vanish from callers compiled
  before the first call that passes it a pointer; declare them
  `static void F(...) {}` in the same TU.
- **A `__forceinline` wrapper lays out differently** from the same body
  written in place (AIMoveInstruction).
- **Known TUs**: 0x6a19a0..0x6b3370 (aiscript + aistate + start of AIBugPit),
  0x6ac0d0..0x6bbf62 (formation). `tools/scratch/callers.py ADDR` finds them.
- **Earlier functions in the TU change codegen**: VC8 reuses what it knows
  about them (callee-preserved registers, "never returns"). CD3DCore::
  PreInitialize only matched in its own file, where ExitNow isn't visibly
  noreturn.
- **`x = p ? (p->Init(), p) : NULL`** gives the `xor esi, esi; mov [x], esi`
  null arm of an inlined constructor.
- **Neighbouring globals reloaded after pointer stores** are one struct.
- **`!(a < k)`** gives `fld k; fcomp a; test ah, 0x41`.
- **`memset(p, 0, n)`** gives the runs of stores from one zeroed register.
- **Delete leftover `// TODO LEGOBATMAN` lines** from `make new` when a body
  goes elsewhere; one broke a commit.
- **clang-format sorts `<shellapi.h>` above `<windows.h>`**: keep a comment
  line between them.
- **Vtables point at incremental-link `jmp` thunks**: a plain pointer search
  finds nothing; `tools/scratch/vtable.py ADDR` resolves them. Pair the
  slots with the Mac inline emission order to name a class's inline
  virtuals.
- **`while (n--)` vs `for (; n != 0; n--)`**, and `count > bitcount` vs
  `bitcount < count`, compile differently.
- **`volatile` flags** give register loads (`neg/sbb/neg` for `!= 0`).
- **`int r = 0; if (f() == x) r = 1; return r;`** gives `xor esi, esi` before
  the call and `lea eax, [esi+1]`.
- **Comparing a saved BOOL after a store** gives `sete`.
- **A float ternary assignment** goes through a stack temp.
- **`sign ? v * sign : v` vs `if (sign) return sign * v; return v;`**
  allocate registers differently.
- **x87 commutative operand order** (`fld a; fmul b`) did not follow source
  order in numtx (NuMtxMul, RotateX/Z...); unsolved, stubbed.
- **Make the class polymorphic**: calls through `void **vtable` casts
  schedule differently from real virtual calls.
- **A constructor gets an EH frame** unless its callees are `extern "C"`
  (or otherwise known not to throw).
- **`a = b = c = 0`** stores right to left.
- **`mov; shr n; not; test al, 1`** is `~(flags >> n) & 1`.
- **Separate `if (x) return 0;` lines vs one `||` condition** place the shared
  return tail differently.
- **Copy a global pointer into a local** to stop it being reloaded (the
  opposite of check-then-reload above: try both).
- `make match` handles overloads (parameter lists compared), destructors and
  return types on their own line; no `// clang-format off` needed.
- **Overloaded virtuals are laid out in reverse declaration order.**
- **`(i32)f << 24` stored to a `u32`** inlines a qword `fistp`; stored to an
  `i32` it calls `_ftol`.
- **An `align(16)` member** pads the vfptr out to 0x10.
- **A user-defined `operator=`** gives fld/fstp copies and can move a loop's
  base-pointer offset (VuVec).
- **`for (i = 0; i != N; i++)` over a global array** gives `cmp esi, addr; jne`.
- **Identical if/else bodies** need the shared global store inside both
  branches, or cl merges them.
- `make match` also parses `operator=`/`operator()` and template members
  (`PushBack<u16>`), and treats `i32`/`int`, `u16`/`short`, `f32`/`float`...
  as the same type when telling overloads apart.
- **Same-TU callee inlining**: an `extern "C"` callee defined in the TU got
  inlined, the same callee as C++ did not (NuEffectTexCreate2D).
- **A non-polymorphic base's ctor** stores before the vfptr.
- **`case 0: break; case 1: break;`** gives the `sub eax, 0; je` chain;
  merged labels give a range check.
- **Dllimport functions (Bink, Sleep) are cached in registers**;
  function-pointer globals are not.
- **The /GS frame size** depends on whether locals live at function scope or
  inside an inlined helper.
- **Adjacent bools stored as one word** are a `u16`.
- **Third-party libs** (libvorbis 1.2.0, libogg 1.1.3): match them from the
  real source in `ref/` (see setup.md), in file order, so their own
  custom-convention statics come out right.
- **/GS copies a pointer parameter to a local** only if it is dereferenced;
  writing through the member it was stored in avoids the copy.
- **`goto fail` into a later failure block** reproduces two failure tails
  sharing one block.
- **Per-TU flags** (`NO_GS` in `tools/match.py`): the libvorbis 1.2.0 core
  was built with `/GS-`; vorbisfile.c (libvorbisfile upstream) and libogg
  1.1.3 match with the game's `/GS`. Third-party code goes under `src/lib/`.
- **Header-static copies**: VC8 emits an out-of-line copy of every static a
  TU references, even when every call was inlined (unreferenced ones are not
  emitted), and its custom register convention comes out identical from the
  same source. Shared bodies live in `nu2api/numath/nuinline_unk.h` and
  `numtx_inline_unk.h`. A TU whose real code is not written yet gets an
  `unk_<addr>.cpp` with the annotated prototypes and an unannotated
  `Unk_InlineUser_<addr>` that references them. **Replace that function with
  the TU's real code** when you match it. `tools/scratch/hdrstatics_*.py`
  finds the copies.
- **A constant 8-iteration inner loop is fully unrolled** (`CRC_Init`).
- **Not matchable from C**: the NVIDIA PerfKit `nvpmapi` loader stub at
  0x532820..~0x5329b7 (hand-written asm, `pushal`). OpenAutomate SDK 0.5.0.7
  is at 0x533490..0x533be6 (`batman/pc/openautomate_unk.cpp`).
- **Compiler-generated functions** (scalar/vector deleting destructors) have
  no source line: annotate them reccmp-style with the name on the line,
  next to the class's other methods:
  ``// SYNTHETIC: LEGOBATMAN 0x005a3c30 FadeBase::`scalar deleting destructor'``
  (the class needs a `virtual ~X()`; slot 0 of its vtable is the address).
- **A search whose miss returns directly** is
  `for (...) if (c) goto found; return; found:`.
- **A static global with an explicit `p = G;` after a call** keeps the
  reload; `static` also lets `buf->addr` be stored once.
- **`list += i`** reuses the cached pointer's register; `p = &list[i]` does
  not.
- **Jump-table switches can match**: write the case bodies in jump-target
  address order.
- **Gizmo callbacks are statics** referenced by `*_RegisterGizmo`; the
  ADDGIZMOTYPE slot order names them (`tools/scratch/gizreg.py`).
- **A register-convention function can't carry a global's name**: if the
  Mac symbol is global (`T`) and called from another file, the pairing is
  wrong (rejected.txt).
- **Annotation comments are never reflowed** (`CommentPragmas` in
  `.clang-format`): no `// clang-format off` needed around long `SYNTHETIC`
  lines.
- **Progress-bit loops** that matched four times:
  `if (!p) return; Clear(NULL, p); for (...; i++, obj++) { if (i >= N) break;
  i32 word = i / 32; u32 bit = 1 << (i & 31); ... }`; use `i % 32` where the
  original has `and 0x8000001f; jns`.
- **Gizmo name/prefix strings are often `static char *` globals**
  (`mov eax, [g]`).
- **RegisterGizmo**: write only the `fns[k] = NULL` stores the original makes.
- **Assigning a whole byte to a bitfield** gives the add/xor/and insert.
- **`if (!g) return 0; obj = g->object; if (!obj) return 0;`** puts the first
  `return 0` early.
- **Drop a pointer local for `arr[i].f`** to get `cmp [mem]` instead of `lea`.
- **Deleting destructors can sit far from their class's dtor** (BaseThing's
  at 0x5923a0); `tools/scratch/sdd.py` lists slot 0 of every RTTI vtable.
- **`memset(p, 0xff, n)`** compiles to `or ecx, -1` (a second one right after
  reuses it as `or ecx, ecx`); memsets of <= 0x20 bytes are inlined, 0x40 is
  a call. If the original store function has a clear's stores inline where
  ours calls Clear, write the memsets in the store function.
- **Two-register statics** (esi = object, edi = world) match from plain C; a
  static whose only callers inline it is still emitted out of line with the
  custom convention.
- **RegisterGizmo store order follows the source**: NULL stores, then
  `id = type_id`, then name; a NULL-filling loop unrolls to the same bytes.
- **In a ctor, a field store after the vptr** comes from the derived ctor
  body; before the vptr, from a base-ctor initializer.
- **A scalar deleting destructor is only emitted in TUs that use the vtable**
  (a ctor or an out-of-line dtor); annotate it in the ctor's file even when
  it sits far away (0x729ad0).
- **`i != n` as a loop condition** gives `jne`.
- **Solved (run 36): no custom-convention arg ever goes in `ebx`** in a TU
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
- **`variants.py`** (tools/scratch) tries a list of source variants against
  one address and keeps the first full match.
- **Progress clears with `or eax, -1` before the 0 store** are
  `p[0] = 0; memset(&p[1], 0xff, 8)`.
- **A flag re-tested where two branches join** is two identical tail-merged
  calls: `if (a && !b) X; else if (a) Y; else X;`.
- **`T *p = &arr[i]; f(&p->f)`** gives add + lea; `arr[i].f` folds into one
  lea.
- **`and word [m], imm8` (66 83)** needs an `i16` field; `u16` or bitfields
  give 66 81.
- **A float sum compared, then assigned in both arms** stays unrounded:
  write the sum twice (CSE'd), not via a local.
- **A search loop whose miss gives 0** matches as an inline helper with
  `return i` / `return 0`, not as goto.
- **`u32 on = x & 1;` assigned to two bitfields** uses different temps than
  repeating `x & 1`.
- **Struct/matrix locals at function scope vs an inner block** change how
  their stores interleave with argument pushes (and can stop a tail call).
- **`extern const f32`** is loaded as a dword and kept in an x87 register; a
  literal is folded.
- **Nested `if (v >= 28) { if (v < 29) ... }`** avoids the `lea/test/ja`
  range check that `&&` produces.
- **The parser/version-in-a-register puzzle also shows as `eax` (ours) vs
  stack (original)** (GizmoPickupsFixDrawDistanceUnk00634880, GizmoPickups_Load), not just `ebx`.
- **`if (count == 0) { ...; return 1; } return 0;`** gives a separate
  early-out epilogue; `if (!count) return 1;` merges the epilogues.
- **`if (b) x = 1; if (!b) y = 1;`** extracts a bitfield into a register; one
  `if`/`else` gives a plain test.
- **Dead locals matter**: an unused `T *p = &arr[i];` flipped base/index order
  in the addressing (Signals_Load).
- **Same-TU register-convention statics mostly come out right** (edi in
  Techno, esi in turret/obstacle); the size/parser-on-stack puzzle remains.
- **Stack vs register args, partly solved**: making a static non-static gave
  the original's stack args (read_offset_len/read_literal_len). A char
  array in a struct copied as a local adds /GS and can change a static's
  convention too; removing it restored `eax` (GizFlock).
- **`ecx`/`edx` + stack with caller cleanup** also exists
  (GizmoPickupsFixDrawDistanceUnk00634880); `__fastcall` gets the registers but adds
  `ret N`. Open.
- **`case 0: return;`** gives the `sub eax, 0; je` chain; an explicit
  `return 0` per case keeps separate tails.
- **For MIN, repeat the expression in the ternary**; a float product used in
  two compares is written twice; a clamping float function wants a single
  exit through if/else.
- **`bitfield |= (u8)v`** gives the or/xor/and/xor insert.
- **The `nupad_gen.cpp` TU starts before 0x6d5700** and holds nufile, nufpar,
  implode and nurdp code too.
- `make match` reports `MISS` (fails) for an annotated function missing from
  the .obj, e.g. a static nothing references, instead of aborting the file;
  `__declspec(...)` before a definition is skipped. `tools/disasm.py` now
  disassembles to the first int3 or next known start, not ghidra's size.
- **Unity TUs**: 0x6d24b0..~0x6e0e16 is ONE translation unit holding what
  saga splits into nufile, nufpar, nufilepak, nuqt, nurdp, nuheap and the pad
  code (in our tree: `src/nu2api/nucore/nupad_gen.cpp`). Static helpers'
  conventions only match with all their callers in that file. Expect more
  engine code to be built this way: check `callers.py` before splitting a
  range into saga's file layout.
- **VC8 knows every function defined anywhere in the TU**, even later in the
  file: it inlines them, knows which don't write memory
  (`for (j < NuStrLen(s))` becomes one call before the loop), and drops
  calls to empty bodies.
- **`if (x) return true; return false;`** gives `sete`; `return x == 0;`
  gives neg/sbb.
- **`int r = 0; if (c) {} else r = f(); return r;`** parks the 0 in a
  register also used for the compares.
- **`idx = file - 0x2000`** gives `add -0x2000`; `file -= 0x2000` gives
  `sub`.
- **TU extents**: the nucore unity TU runs to 0x6e1b86
  (NuFileSmallFileManager::Init at 0x6e1b40); numem is its own TU from
  0x6e1b90 (own empty debug statics at 0x6e1b90/0x6e1bb0); 0x6d5320 inlines
  NuTimeSub (shares a TU with nutime).
- **Empty debug hooks inlined into many copies** are dropped in early
  functions but kept in later ones in the original; ours keeps no-arg calls
  everywhere and drops string-arg calls everywhere. Unsolved (0x6d2fe0,
  NuFilePatchAddress, NuDatFileLoadBuffer).
- **Inline budget**: when ours stops inlining a repeated callee (second
  NuStrCpyW), open-code that copy.
- **`goto next` at the loop end** reproduces an out-of-line "found" block
  jumping to the outer loop's increment.
- **Caching a global per branch** (`list = alloc_list;` /
  `list = head->succ; alloc_list = list;`) keeps it in a register across a
  call.
- **Neighbouring globals with rescheduled stores are one struct** (nuapi at
  0xadf648, 0xf4 bytes); index a global array directly
  (`((T *)g)[i].f`), not through a local pointer.
- **Inlined memcmp**: the original branches straight to the mismatch path;
  ours computing -1/0/1 first means a different source shape.
- `make new FUNC=0x... NAME=SagaName` uses that name when the address has no
  pairing yet; `tools/scratch/bytesearch.py` searches `.text` for a byte
  pattern.
- **A field reloaded right after a store to it** means an opaque call (e.g.
  `memset`) came between.
- **A search loop VC8 rotates** (header duplicated) matches as
  `do { ... } while (loc != NULL)`.
- **Locals split into an inner block can share a stack slot** (NuFrameEnd).
- **A `1` for the return value sitting in eax early**: give every
  `return 1` exit one tail (wrap the body in `if (first_time) {}`).
- **Batman's AIPATHINFO is 0x1c bytes, not saga's 0x18**: every
  `AISCRIPTPROCESS_s` field after `path_info` is 4 bytes later than saga's
  names (workarounds: `timer_a0`, `AIPATHINFO1C`). Fix the struct properly.
- **nuapi is one `NUAPI` struct** (`nu2api/nucore/nuapi_unk.h`); Batman's
  layout differs from saga's (`time` 0x28, `time2` 0x38, `frame_count`
  0x44, `NUWIND *` 0x84).
- **GetNamedGameObject 0x44c930 is global** (Mac says static): the 0x45xxxx
  actions call it, the 0x467f50+ actions inline a copy
  (`GetNamedGameObjectInl`).
- **AIPATHINFO is 0x1c** (`u32 unk_0x18` at the end; Mac AISysGetPathPos2
  copies 7 dwords); `AISCRIPTPROCESS_s` now has saga's names at Batman's
  offsets (`action_timer` 0xa0, area 0xa4, `locator` 0xa8, `locator_set`
  0xac, `creature_set` 0xb4). Use the fields, not `(u8 *)p + 0xa0` casts.
- **`value += NuStrLen(key) + 1; f(value);`** gives `lea r, [value+len+1]`;
  a helper returning the pointer gives the swapped form.
- **`T *p = base; for (...; i++, p++)`** folds counter and pointer into one
  register; `&Obj[i]` in the loop does not.
- **`if (x) {...; return 1;} return 1;`** puts the early-out epilogue at the
  end.
- **`(dword & 0x80) != 0` in an `&&` chain** gives `test al, al; jns`.
- **`f <= 0.0f`** gives `fcom; test ah, 1`; `!(f > 0.0f)` gives `test ah, 5`.
- **An if/else with two calls in a loop** is tail-merged into one call with
  the `push 0` hoisted (a ternary gives `sete`).
- **Identical empty functions may be folded by the linker (ICF)**: declare
  one extern (call kept) and define another in the TU (caller keeps its
  registers); matched 0x6d07b0.
- **`x *= m` vs `m * x`** flips the x87 load order depending on context.
- **`nufile_pc.cpp` + `nufile_ps_unk.cpp` (+ probably `nutime_pc.cpp`) are
  one TU**: getpointer and NuThreadCriticalSectionBegin inline into
  NuPSFileOpen.

### x87 operand order (run 30 lab, VC8 /O2)

1. **Swapping operands of a commutative op on memory leaves changes
   nothing** (derefs, stack params, locals): `x *= y` / `x = x * y` /
   `y * x`, parentheses, float temps, inline vs macro, `(f32)` casts,
   `const`, `p->x` vs `((f32 *)p)[0]`, local pointer copies, local
   declaration order. Exception: two globals load the right operand first.
   Constants and global scalars always end up as the fmul/fadd memory
   operand.
2. **Two single-use memory leaves**: the one with the bigger addressing mode
   is loaded first (`[reg+disp32]` > `[reg+disp8]` > `[reg]` > global >
   stack slot); the other is the memory operand. Tie: the leaf whose base
   register is used again sooner gets the `fld`. Source order is irrelevant.
3. **Leaves reused across statements (CSE)**: an already-seen leaf becomes
   the memory operand; the new one is loaded first. Statement order, even of
   later statements, can flip an earlier product.
4. **The knob for `A - B`: write `-(B) + A`.** Same ops, different internal
   order: flips `fld mem; fmul st(i)` <-> `fld st(i); fmul mem` and moves
   `fxch`, in that row and later ones. `A + -(B)` does nothing;
   `A - -(B)` flips too but adds an `fchs`. (Fixed NuMtxRotateX/Z/PreRotateY,
   PreRotateY180X.)
5. **Compares, from mask + jcc (the jump skips the body)**: `a < b` 0x41
   jne; `a <= b` 0x01 jne; `a > b` 0x05 jp; `a >= b` 0x41 jp; `!(...)` keeps
   the mask and flips jne<->je / jp<->jnp. Constant on the right
   (`t < 0.5f`): fld/fldz the constant, `fcomp t` (a constant reused in a
   loop stays a dword in st0). Constant on the left (`0.5f > t`): load `t`,
   `fcomp` a qword.

Still open: memory-only leaves under CSE (NuVecCross, NuMtxAlignX/Y),
term order inside sums (NuMtxMul/MulR), pointer tie-breaks (Action_BigJump).
- **x87 rule 5 caveat**: when both compare operands are already on the x87
  stack (`fcom st(i)`), st0 is the source's left operand, so the mask/jcc
  table reads differently (`dist < (r-a)*(r-a)` gave 0x05 + jp).
- **One `return 0` branch with its own epilogue copy** while the others share
  the final epilogue is `if (A) {...} else if (B) { rest }` with a single
  `return 0` at the bottom, not early returns.
- **A chain the original inlines** matched written in place; a
  `__forceinline` helper moved a pointer from edi to the stack.
- **Use a float field directly** (not a local copy) to reproduce reloads.
- **`if (d <= step) return target; return cur + step;` in each branch**
  emits the shared `return target` tail first, reached by backward jumps
  (TurnRot). `return (A && B) || (C && D);` as one expression fixed
  RotatingSameDirection.
- **Float locals landing in dead parameter slots** mean the source used
  scalar floats, not a NUVEC (SplinePointAngles).
- **The first half of an `&&` is re-tested on the fall-through** of
  `if (i + 1 >= len && looping) ... else if (i + 1 < len)` (SplinePointAngles).
- **`x &= 10; if (x == 8)`** masks the parameter register in place;
  repeating `(x & 10)` copies it first (DrawRectRGBA).
- **A matrix local at function scope** (not in an inner block) keeps a
  check-then-reload of `world->table` (Draw3DObjectMtx).
- **`fucompp` equality**: the left operand is loaded first (EvalAnim2).
- **`do { p--; a = p->x; n--; if (a) ... } while (n != 0)`** puts the
  decrement before the test (SaveSceneObjectAnimTFactors).
- **`(1.0f / p) * 65536.0f * FT`**: the parentheses stop VC8 folding
  `1/p*C` into `C/p` (FloorTarget_Update).
- **A u64 sum into a new local** (`sum = *total + amount`), not
  `amount += *total` (IncreaseScore).
- **`&save[i]` indexing** matched where `save++` did not (GizSpinner_ResetAll).
- **A vector copy local at function scope** fixed store interleaving
  (GizSpinner_Find).
- **`y + (qrand() * k + c)`** matched; `qrand() * k + c + y` did not
  (GizSpinner_PushFail).
- **x87 pair compare**: flipping to `anim->frame < t + tol` fixed the load
  order (GizSpinner_WithinOutput, still a stub for an unrelated `mov eax, ecx`).
- **An empty static varargs hook called with no arguments** is kept, and
  treated as clobbering nothing, only if an earlier call in the TU passes it
  a pointer (LoadGizmoSys; the real earlier caller is RegisterGizmoTypes
  0x5bbb40, stood in for by `Unk_InlineUser_RegisterGizmoTypes` until it is
  matched). Declaring the hook `extern` keeps the call but assumes eax dies.
- **`if (...) { T *p = &arr[i]; if (fn(p->f)) { ...; continue; } }`** gives
  the separate `lea` + `mov [+0x10]` (LoadGizmoSys).
- **`nuvec_s *p = &v[i - 1]; NuVec4Set(dst, p->x, p->y, p->z, 1)`** gives the
  y/z stack temporaries (DrawRopeCurvedDC).
- **A 16-byte aligned local array** is `__declspec(align(16)) f32 a[32][4]`.
- **`a = b = call()`** stores the right-hand global first (Game_Configure).
- **`i32 size = n * sizeof(T); memset(p, 0, size); addr += size;`**: without
  the local, `n` is reloaded after the memset (Game_Configure).
- **Two constants picked by a flag**: `r = 255; g = 63; if (f) { r = 191;
  g = 31; }` matched; saga's ternaries did not (MenuDrawEndChallenge).
- **The indexed element written out in each branch** (no pointer local)
  gives a separate `lea` per branch (TrueHeroBarActive).
- **A same-TU helper with a constant-size memset** is inlined at that call
  site only; calls with a variable size stay calls (GizmoBufferAlloc in
  CreateGizmoSys).
- **Masked relocations accept the wrong global**: PlayerToggle_UpdateHint
  "matched" reading Player[0] (0xab3960) instead of `player` (0xab3980).
  Check GLOBAL addresses by hand until the harness checks them.
- **Mixed signedness stops CSE**: 0xff stores share one register only when
  every target is `i8` -1 (AddGameObject).
- **A returning chain wrapped in one `||` condition** puts the `return 0`
  tail last (PlayerToggle_UpdateHint).
- **`return *found ? true : false;`** matched where `!= NULL` didn't
  (FindFurthestPlayerFromVec).
- **Check `tools/reloccheck.py FILE` before committing**: match.py masks
  relocations, reloccheck verifies them (globals, callees, struct offsets in
  addends, `__real@` constants, strings, jump tables). A BAD line means the
  function is not matched yet.
- **The global is a file static**: many single-store scheduling, base/index
  swap and `add eax, off` diffs vanish once one global is `static`. The Mac
  nm marks those as local `b`/`d` (curr_dat, LEVELOBJECTMAX,
  pCurrentLoadDataMap, the traffic parse globals); fixed 8 stubs in run 37.
- **A static's parameter order picks the stack arg**: the first parameter
  went on the stack, later ones in registers (GizmoPickupsFixDrawDistanceUnk00634880);
  order also decides eax vs edx (GizForce).
- **An arg in `ebx` proves the TU does not include common.h** (see the ebx
  rule): the oa* SDK client is its own TU, and its globals are the Mac's
  statics (FuncTable, InitFlag, PluginPath).
- **`G = 1; return 1;`** shares one `mov eax, 1` when the store comes before
  the struct copy (oaInit).
- **Float constants follow the source's grouping**: `x * 65536 / -360`
  compiled to -65536/360; parenthesising the product restored +65536 and
  -360 (CC_headlight_angle, caught by reloccheck).
- **Chained assignment stores right to left**: `a = b = -1` stores `b`
  first (GameAISysReset); two plain adjacent stores to externs can also come
  out reversed (NuSpecialClearShadowLights).
- **Float literal provenance shows in `__real@`**: `1.0f / 65535.0f` widened
  to double is 0x3ef0001000000000, not the double 1/65535 (GizRandom,
  GizTimer); `0.4f * 0.4f` folds one ulp away from `0.16f` (Levers);
  `0.7853982f` widened, not the double pi/4 (NuSSAOFilter).
  `(x * k) * -C` keeps the sign on the second constant.
- **A ternary `d = c ? a : b` and an if/else assignment get different frame
  slots.**
- **RegisterGizmo slot stores in slot order**, whatever saga's order.
- **A STUB marker binds to the next non-preprocessor line**: put it directly
  above the definition (or above its `#if 0`); match.py warns otherwise.
- **`extern volatile f32 FRAMETIME`** made it the fmul/fadd memory operand
  and fixed GameObjectOrigin's sibling UpdateLastSafePosition (game_object
  TU only). Caveat: `volatile` is part of a C++ data symbol's mangled name
  (`?FRAMETIME@@3MC` vs `3MA` in the 16 other TUs), so this is byte-correct
  but would not link; treat it as a stand-in for an unknown real cause.
- **A dead pointer local** (`AIPATHINFO *path_info`) moved a store ahead of
  a test (UpdateLastSafePosition).
- **`if (u && A && B && x > 0.0f) u = 0;`** matched where `u = !(x > 0.0f)`
  did not.
- **Polynomial terms want parentheses around each product** to keep `faddp`
  with negative constants (NuASin, a header static: 16 identical copies).
- **Check-then-reload of an indexed field**: write `CDataList[model].name_id`
  out at every use (GameObj_GetName).
- **RotateX/Z matrix builders want the first row as `-(B) + A`**; that also
  flips the next row's operand order (NuMtxRotateX/ZInline, 18 copies).
- **A dead store survives only through an inlined helper**: SetTrans has to
  call NuVec4Copy and then set `w`; writing the fields directly drops a store.
- **Writes through a global vertex cursor**: NuPrim2DAddXYZ matched writing
  `(*g)->f` at every use, NuPrim2DAddUV needed a local pointer. Try both.
- **Two branches share a tail only through the variable**: with
  `pause_i_pad != player` (player an i32), cl tail-merged the P0/P1 code;
  a constant in its place kept them apart (LoseHitPoints).
- **Header-static families**: `tools/scratch/families.py` ranks groups of
  byte-identical functions (calls masked) and names the copy already
  matched, so each remaining copy is an annotation in its own TU. A
  prototype used from C and C++ TUs wants `struct tag` parameter types
  (NuVecNorm).
- **A static is aliasable once the TU takes its address anywhere**:
  `TerrPoly = &TerrPolyInfo` in one function made two others reload around
  byte stores; they only matched with that function in the file (terrain.c).
- **`(-a * b) + (-c * d) + K` keeps one `fchs` per term only with the
  parentheses**; without them the negation folds into `fsubr` (FullDeflect).
- **An inlined `NuFdiv(1.0f, r)` looks like a ternary through a stack temp**
  (`fldz; fld st0; fucomp st2; jnp`); call the header static, don't write
  the ternary (NewScanHandel).
- **Inlined find-index loop** (`cmp eax, -1; jne` after it): `found = -1;
  for (...) if (...) { found = i; break; } if (found == -1) return X;`.
- **`index > -1` is `cmp -1; jle`; `index >= 0` is `test; jl`.**
- **A separate `if (p == NULL) return -1;` ahead of an `||` chain** puts
  that epilogue first even when the chain shares its tail.
- **Dead parameter slots hold locals**: when the original's frame is smaller
  than ours, it is reusing an unused parameter's stack slot for a local
  (RotateVec, FullDeflectSize). Still open; reuse the parameter as the
  variable if it is dead.
- **Function starts the tools miss**: after a jump table (no int3 gap,
  0x563210) and after a function ending flush on a 16-byte boundary
  (0x578d70); rng.py can also report a mid-function start (0x566a40).
  Check the disassembly before trusting a start.
- **Prototype linkage**: a function the Mac shows unmangled (`_NuFsqrt`) is
  C; declare it `extern "C"` in C++ headers, not a C++ prototype. Moving
  code between C and C++ TUs surfaces these in reloccheck's mismatch line;
  don't let that count grow.
