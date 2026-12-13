# locals and the stack frame

saga-pc's notes on the same compiler: [`stack-frames.md`](https://github.com/opensagadev/saga-pc/blob/main/docs/compiler/stack-frames.md) (local copy under `ref/saga-pc/docs/compiler/`).

Stack frame size, local ordering, dead parameter slots, and how local declarations change stores and addressing.

- [confirmed] **Extra stack frame (`sub esp, N`) in a small maths function** means
  address-taken locals, i.e. a same-TU helper like `NuVecSub(&tmp, ...)` was
  inlined, not hand-written temporaries.
- [confirmed] **Dead parameter home slots get reused for locals**, and which local lands
  there is not declaration order.
- [confirmed] **Local initialisers are stored in declaration order, floats first.**
  Reordering declarations fixes the store order.
- [confirmed] **Local declaration order** decides `mov ebx, 1` vs `lea ebx, [ebp+1]` and
  the order initial values are stored.
- [confirmed] **Frame order of local structs** follows neither declaration order nor
  names; try an array (`nuvec_s v[2]`, OpponentAngle).
- [confirmed] **A float spill slot between two vectors** is a `nuvec_s` local with only x
  and z used (MaulShouldRunAway).
- [confirmed] **Action prologues**: initialise every local (`x = NULL; y = 1;`) before
  the `flags` check.
- [confirmed] **An address-taken local in an inner scope** reuses a dead parameter's
  home slot.
- [confirmed] **Struct/matrix locals at function scope vs an inner block** change how
  their stores interleave with argument pushes (and can stop a tail call).
- [confirmed] **Dead locals matter**: an unused `T *p = &arr[i];` flipped base/index order
  in the addressing (Signals_Load).
- [confirmed] **Locals split into an inner block can share a stack slot** (NuFrameEnd).
- [confirmed] **Float locals landing in dead parameter slots** mean the source used
  scalar floats, not a NUVEC (SplinePointAngles).
- [confirmed] **`x &= 10; if (x == 8)`** masks the parameter register in place;
  repeating `(x & 10)` copies it first (DrawRectRGBA).
- [confirmed] **A vector copy local at function scope** fixed store interleaving
  (GizSpinner_Find).
- [confirmed] **`nuvec_s *p = &v[i - 1]; NuVec4Set(dst, p->x, p->y, p->z, 1)`** gives the
  y/z stack temporaries (DrawRopeCurvedDC).
- [confirmed] **A 16-byte aligned local array** is `__declspec(align(16)) f32 a[32][4]`.
- [confirmed] **`i32 size = n * sizeof(T); memset(p, 0, size); addr += size;`**: without
  the local, `n` is reloaded after the memset (Game_Configure).
- [confirmed] **A ternary `d = c ? a : b` and an if/else assignment get different frame
  slots.**
- [confirmed] **A dead pointer local** (`AIPATHINFO *path_info`) moved a store ahead of
  a test (UpdateLastSafePosition).
- [open] **Dead parameter slots hold locals**: when the original's frame is smaller
  than ours, it is reusing an unused parameter's stack slot for a local
  (RotateVec, FullDeflectSize). Still open; reuse the parameter as the
  variable if it is dead.
- [confirmed] **VC8 reuses a dead pointer parameter's slot for a float local by itself**
  once the rest matches (RotateTerrain, DeRotatePoint). RotateVec still
  doesn't: the original loads `source` into esi between two NuSinApprox
  calls, freeing the slot.
- [confirmed] **Porting saga-pc's C++ to C, keep a mid-function declaration in an
  inner block at the same point**: `{ NUVEC local = *position; ... }` matched,
  while hoisting `local` to the top moved the `position` parameter load one
  instruction later (NewShadowHandelEx 0x577320; NewShadowEx 0x56b0a0, which
  declares it at the top in saga-pc too, matched at function scope).
