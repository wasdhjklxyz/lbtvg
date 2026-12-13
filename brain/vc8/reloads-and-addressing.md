# reloads, CSE and addressing

saga-pc's notes on the same compiler: [`registers.md`](https://github.com/opensagadev/saga-pc/blob/main/docs/compiler/registers.md), [`instruction-order.md`](https://github.com/opensagadev/saga-pc/blob/main/docs/compiler/instruction-order.md), [`symbol-ids.md`](https://github.com/opensagadev/saga-pc/blob/main/docs/compiler/symbol-ids.md) (local copy under `ref/saga-pc/docs/compiler/`).

When VC8 reloads memory or keeps it in a register, how expression spelling changes register allocation, and addressing-mode choices.

- [confirmed] **Argument pushes are reused** across consecutive calls with identical
  trailing arguments, and `add esp` is deferred over several calls: call order
  in the source must be exact.
- [confirmed] **Distinct globals don't alias**: writing each field of `tab[count]` keeps
  `count` in a register; going through a pointer may not.
- [confirmed] **`s = s + NuStrLen("x") + 1; f(s);`** and `f(s + NuStrLen("x") + 1)`
  allocate registers differently.
- [confirmed] **A pointer walk (`obj++`)** strength-reduces; `Obj[i]` reloads `Obj` after
  every call.
- [confirmed] **Check then reload**: `if (p->x == 0) return; obj = p->x;` gives
  `cmp [mem], 0` followed by a reload of the field.
- [confirmed] **`memset(&node, 0, 8)`** is the `xor eax; mov; mov` that zeroes a list link.
- [confirmed] **The same array access written twice** (`a->p->arr[i] != 0 &&
  a->p->arr[i]->f`) gives "cmp [mem], 0 then reload"; a local gives one load.
  Swapping a repeated expression for a local (or back) is a cheap first try
  on a register-allocation diff.
- [confirmed] **A function pointer tested then called** is copied to a local first.
- [confirmed] **Copying a global table pointer into a local** keeps the loop's compare
  value in a register.
- [confirmed] **`p->u64 |= X` through a global pointer** recomputes the address; copying
  the pointer to a local first gives `[eax+0x58]/[eax+0x5c]`.
- [confirmed] **Check-then-reload**: write the pointer chain out each time
  (`packet->pe4->ai`, `WORLD->x`); caching it in a local doesn't match.
- [confirmed] **`or eax, -1` stored as a dword and `al` as a byte** comes from an i32 -1
  and an i8 -1; a u8 0xff is not CSE'd with them.
- [confirmed] **`memset(p, 0, n)`** gives the runs of stores from one zeroed register.
- [confirmed] **`a = b = c = 0`** stores right to left.
- [confirmed] **Copy a global pointer into a local** to stop it being reloaded (the
  opposite of check-then-reload above: try both).
- [confirmed] **`list += i`** reuses the cached pointer's register; `p = &list[i]` does
  not.
- [confirmed] **Drop a pointer local for `arr[i].f`** to get `cmp [mem]` instead of `lea`.
- [confirmed] **`memset(p, 0xff, n)`** compiles to `or ecx, -1` (a second one right after
  reuses it as `or ecx, ecx`); memsets of <= 0x20 bytes are inlined, 0x40 is
  a call. If the original store function has a clear's stores inline where
  ours calls Clear, write the memsets in the store function.
- [confirmed] **Progress clears with `or eax, -1` before the 0 store** are
  `p[0] = 0; memset(&p[1], 0xff, 8)`.
- [confirmed] **`T *p = &arr[i]; f(&p->f)`** gives add + lea; `arr[i].f` folds into one
  lea.
- [confirmed] **Caching a global per branch** (`list = alloc_list;` /
  `list = head->succ; alloc_list = list;`) keeps it in a register across a
  call.
- [confirmed] **A field reloaded right after a store to it** means an opaque call (e.g.
  `memset`) came between.
- [confirmed] **`value += NuStrLen(key) + 1; f(value);`** gives `lea r, [value+len+1]`;
  a helper returning the pointer gives the swapped form.
- [confirmed] **A matrix local at function scope** (not in an inner block) keeps a
  check-then-reload of `world->table` (Draw3DObjectMtx).
- [confirmed] **A u64 sum into a new local** (`sum = *total + amount`), not
  `amount += *total` (IncreaseScore).
- [confirmed] **`y + (qrand() * k + c)`** matched; `qrand() * k + c + y` did not
  (GizSpinner_PushFail).
- [confirmed] **`if (...) { T *p = &arr[i]; if (fn(p->f)) { ...; continue; } }`** gives
  the separate `lea` + `mov [+0x10]` (LoadGizmoSys).
- [confirmed] **`a = b = call()`** stores the right-hand global first (Game_Configure).
- [confirmed] **The indexed element written out in each branch** (no pointer local)
  gives a separate `lea` per branch (TrueHeroBarActive).
- [confirmed] **Mixed signedness stops CSE**: 0xff stores share one register only when
  every target is `i8` -1 (AddGameObject).
- [confirmed] **Chained assignment stores right to left**: `a = b = -1` stores `b`
  first (GameAISysReset); two plain adjacent stores to externs can also come
  out reversed (NuSpecialClearShadowLights).
- [confirmed] **Check-then-reload of an indexed field**: write `CDataList[model].name_id`
  out at every use (GameObj_GetName).
- [confirmed] **Writes through a global vertex cursor**: NuPrim2DAddXYZ matched writing
  `(*g)->f` at every use, NuPrim2DAddUV needed a local pointer. Try both.
- [confirmed] **A static is aliasable once the TU takes its address anywhere**:
  `TerrPoly = &TerrPolyInfo` in one function made two others reload around
  byte stores; they only matched with that function in the file (terrain.c).
- [confirmed] **Global pointer vs local copy decides registers both ways**: `CurTerr->`
  at every use fixed ebx/esi in AddPickupTerrRot, NewPlatPickupInst needed
  the local; `TerI->f` vs `query->f` flipped an fld/fadd (DeRotatePoint).
