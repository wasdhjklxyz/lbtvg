# branches and returns

saga-pc's notes on the same compiler: [`control-flow.md`](https://github.com/opensagadev/saga-pc/blob/main/docs/compiler/control-flow.md), [`instruction-order.md`](https://github.com/opensagadev/saga-pc/blob/main/docs/compiler/instruction-order.md) (local copy under `ref/saga-pc/docs/compiler/`).

How if/else, ternaries, early returns and boolean expressions decide block layout, epilogue sharing and tail merging.

- [confirmed] **Branch order is source order.** `x = a; if (c) x = b;` and
  `if (c) return b; return a;` are the same program and different bytes.
- [confirmed] **Duplicate epilogues** (two identical "clear and return 0" tails) mean the
  source had two separate returns; merging them moves callee-saved pushes.
- [confirmed] **`mov eax, 1; cmp [local], eax`** (the constant parked in the return
  register) comes from wrapping the body in `if (flags) { ... } return 1;`; an
  early `if (!flags) return 1;` gives `cmp [local], 1`.
- [confirmed] **Two calls in if/else with different string arguments tail-merge** into
  one call with the shared trailing arguments pushed before the branch; a
  `c ? "A" : "B"` argument instead gives `mov eax, str` in each arm.
- [open] **Unsolved:** some originals keep a separate epilogue per early return where
  our build merges them (Action_SetPath, CheckGizAIMessage,
  GetNamedAPIObject). Possibly a per-file flag difference; worth testing
  `/Ob`/`/Oy` variants on one of them.
- [confirmed] **`b = (x < 0)`** stores through `al`; `if (x < 0) b = 1; else b = 0;`
  stores immediate bytes.
- [confirmed] **`x = NULL; if ... else if ... x = f(); return x;`** gives a separate
  epilogue per branch.
- [confirmed] **`if (a) return 1; if (b) return 1; return 0;`** lays out differently from
  `if (a || b)`.
- [confirmed] **`flags & 0x80000000`** gives `jns`; `(i32)flags < 0` gives `jge`.
- [confirmed] **`if (!p) return 1; ...`** gives one shared epilogue; wrapping the body in
  `if (p) { ... }` duplicates the return tails (the other direction of the
  epilogue puzzle above).
- [confirmed] **`(u32)x <= 31` and `(u32)x < 32`** compile differently.
- [confirmed] **`obj = c ? x : NULL; if (obj) ...`** matches where nested early returns
  don't.
- [confirmed] **`if (a && b) {...}` vs nested `if (a) { if (b) {...} }`** give different
  epilogue-tail order.
- [confirmed] **A statement plus `return 0` duplicated in two branches** was written twice
  in the source.
- [confirmed] **Nested ifs ending in one shared `return 0`** push every callee-saved
  register before the first branch.
- [confirmed] **`if (!a || !b || !c) return 1;` then the body wrapped in `if (obj)`** gives
  the single shared epilogue, and can fix register choice further down
  (EngageBlowup): another angle on the epilogue puzzle.
- [confirmed] **`-1 - id` and `~id`** compile differently.
- [confirmed] **`int r = 0; if (f() == x) r = 1; return r;`** gives `xor esi, esi` before
  the call and `lea eax, [esi+1]`.
- [confirmed] **Comparing a saved BOOL after a store** gives `sete`.
- [confirmed] **`sign ? v * sign : v` vs `if (sign) return sign * v; return v;`**
  allocate registers differently.
- [confirmed] **Separate `if (x) return 0;` lines vs one `||` condition** place the shared
  return tail differently.
- [confirmed] **Identical if/else bodies** need the shared global store inside both
  branches, or cl merges them.
- [confirmed] **`goto fail` into a later failure block** reproduces two failure tails
  sharing one block.
- [confirmed] **`if (!g) return 0; obj = g->object; if (!obj) return 0;`** puts the first
  `return 0` early.
- [confirmed] **A flag re-tested where two branches join** is two identical tail-merged
  calls: `if (a && !b) X; else if (a) Y; else X;`.
- [confirmed] **Nested `if (v >= 28) { if (v < 29) ... }`** avoids the `lea/test/ja`
  range check that `&&` produces.
- [confirmed] **`if (count == 0) { ...; return 1; } return 0;`** gives a separate
  early-out epilogue; `if (!count) return 1;` merges the epilogues.
- [confirmed] **`if (x) return true; return false;`** gives `sete`; `return x == 0;`
  gives neg/sbb.
- [confirmed] **`int r = 0; if (c) {} else r = f(); return r;`** parks the 0 in a
  register also used for the compares.
- [confirmed] **`idx = file - 0x2000`** gives `add -0x2000`; `file -= 0x2000` gives
  `sub`.
- [confirmed] **A `1` for the return value sitting in eax early**: give every
  `return 1` exit one tail (wrap the body in `if (first_time) {}`).
- [confirmed] **`if (x) {...; return 1;} return 1;`** puts the early-out epilogue at the
  end.
- [confirmed] **`(dword & 0x80) != 0` in an `&&` chain** gives `test al, al; jns`.
- [confirmed] **An if/else with two calls in a loop** is tail-merged into one call with
  the `push 0` hoisted (a ternary gives `sete`).
- [confirmed] **One `return 0` branch with its own epilogue copy** while the others share
  the final epilogue is `if (A) {...} else if (B) { rest }` with a single
  `return 0` at the bottom, not early returns.
- [confirmed] **`if (d <= step) return target; return cur + step;` in each branch**
  emits the shared `return target` tail first, reached by backward jumps
  (TurnRot). `return (A && B) || (C && D);` as one expression fixed
  RotatingSameDirection.
- [confirmed] **The first half of an `&&` is re-tested on the fall-through** of
  `if (i + 1 >= len && looping) ... else if (i + 1 < len)` (SplinePointAngles).
- [confirmed] **Two constants picked by a flag**: `r = 255; g = 63; if (f) { r = 191;
  g = 31; }` matched; saga's ternaries did not (MenuDrawEndChallenge).
- [confirmed] **A returning chain wrapped in one `||` condition** puts the `return 0`
  tail last (PlayerToggle_UpdateHint).
- [confirmed] **`return *found ? true : false;`** matched where `!= NULL` didn't
  (FindFurthestPlayerFromVec).
- [confirmed] **`G = 1; return 1;`** shares one `mov eax, 1` when the store comes before
  the struct copy (oaInit).
- [confirmed] **`if (u && A && B && x > 0.0f) u = 0;`** matched where `u = !(x > 0.0f)`
  did not.
- [confirmed] **Two branches share a tail only through the variable**: with
  `pause_i_pad != player` (player an i32), cl tail-merged the P0/P1 code;
  a constant in its place kept them apart (LoseHitPoints).
- [confirmed] **`index > -1` is `cmp -1; jle`; `index >= 0` is `test; jl`.**
- [confirmed] **A separate `if (p == NULL) return -1;` ahead of an `||` chain** puts
  that epilogue first even when the chain shares its tail.
- [confirmed] **Early `return -1` checks as separate `if`s keep each return inline
  after its test**; one `||` chain moves the return block to the end
  (NewMSituTerrEx, NewPlatInst, NewPlatInstMSitu, AddPickupTerrRot; terrain.c).
