# structs, bitfields and globals

saga-pc's notes on the same compiler: [`idioms.md`](https://github.com/opensagadev/saga-pc/blob/main/docs/compiler/idioms.md) (local copy under `ref/saga-pc/docs/compiler/`).

Bitfield insert sequences, flag words, global-vs-static behaviour and struct layouts that differ from saga.

- [confirmed] **`test byte [x+1], 4` on a flags word** means the source tested a byte (or
  bitfield), not `u32 & 0x400`.
- [confirmed] **`static` globals are not reloaded after float stores**; `extern` ones are.
  If a global is re-read in yours but not in the original, make it `static`
  in its file.
- [confirmed] **Adjacent 1-bit bitfields** set from variables merge into one
  and/or/shl sequence.
- [confirmed] **xor/and/xor on a flag word** is a bitfield assignment: use a bitfield
  struct.
- [confirmed] **`static` on file-local globals** (`BT_bolttype`, fade counters) changes
  load scheduling, struct copies included.
- [confirmed] **Neighbouring globals reloaded after pointer stores** are one struct.
- [confirmed] **`volatile` flags** give register loads (`neg/sbb/neg` for `!= 0`).
- [confirmed] **`mov; shr n; not; test al, 1`** is `~(flags >> n) & 1`.
- [confirmed] **Adjacent bools stored as one word** are a `u16`.
- [confirmed] **A static global with an explicit `p = G;` after a call** keeps the
  reload; `static` also lets `buf->addr` be stored once.
- [confirmed] **Assigning a whole byte to a bitfield** gives the add/xor/and insert.
- [confirmed] **`and word [m], imm8` (66 83)** needs an `i16` field; `u16` or bitfields
  give 66 81.
- [confirmed] **`u32 on = x & 1;` assigned to two bitfields** uses different temps than
  repeating `x & 1`.
- [confirmed] **`if (b) x = 1; if (!b) y = 1;`** extracts a bitfield into a register; one
  `if`/`else` gives a plain test.
- [confirmed] **`bitfield |= (u8)v`** gives the or/xor/and/xor insert.
- [confirmed] **Neighbouring globals with rescheduled stores are one struct** (nuapi at
  0xadf648, 0xf4 bytes); index a global array directly
  (`((T *)g)[i].f`), not through a local pointer.
- [confirmed] **Batman's AIPATHINFO is 0x1c bytes, not saga's 0x18**: every
  `AISCRIPTPROCESS_s` field after `path_info` is 4 bytes later than saga's
  names (workarounds: `timer_a0`, `AIPATHINFO1C`). Fix the struct properly.
- [confirmed] **nuapi is one `NUAPI` struct** (`nu2api/nucore/nuapi_unk.h`); Batman's
  layout differs from saga's (`time` 0x28, `time2` 0x38, `frame_count`
  0x44, `NUWIND *` 0x84).
- [confirmed] **GetNamedGameObject 0x44c930 is global** (Mac says static): the 0x45xxxx
  actions call it, the 0x467f50+ actions inline a copy
  (`GetNamedGameObjectInl`).
- [confirmed] **AIPATHINFO is 0x1c** (`u32 unk_0x18` at the end; Mac AISysGetPathPos2
  copies 7 dwords); `AISCRIPTPROCESS_s` now has saga's names at Batman's
  offsets (`action_timer` 0xa0, area 0xa4, `locator` 0xa8, `locator_set`
  0xac, `creature_set` 0xb4). Use the fields, not `(u8 *)p + 0xa0` casts.
- [confirmed] **The global is a file static**: many single-store scheduling, base/index
  swap and `add eax, off` diffs vanish once one global is `static`. The Mac
  nm marks those as local `b`/`d` (curr_dat, LEVELOBJECTMAX,
  pCurrentLoadDataMap, the traffic parse globals); fixed 8 stubs in run 37.
