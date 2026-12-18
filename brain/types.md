# One definition per type (#55)

Status of the type dedupe. `python3` over `src/` finds a type defined in more
than one file; a type with several *different* bodies is a set of partial views,
not a copy, so it can't just be deleted.

## Done (one header, copies removed)

| type | header |
|---|---|
| `NUCAMERA` | `nu3d/nucamera.h` |
| `NuMusic`, `music_man` | `numusic/numusic_unk.h` |
| `NUFPAR` (`nufpar_s`) | `nufile/nufpar.h` |
| `NUGSCN_s`, `nuvisibilityresult_s`, `nugscn_instance_bounds_s` | `nu3d/nugscn_unk.h` |
| `NUHGOBJ_EVAL`, `NUHGOBJ_RENDER_PART` | `nu3d/nuhgobj_unk.h` |

## How a partial view goes away

- [confirmed] Replace the view with an `#include` of the full header, then
  `tools/match.py <file>` for each file. The compile errors say which names or
  types the view had that the header lacks. Copies of one `nufpar_s` differed
  only by padding style, plus `name` for `file_name` and `jump`/`jump_ctx` for
  the command stacks (an anonymous union fixes both).
- [confirmed] Put the `#include` where the old definition stood, not in the
  top include block: several files define types between their includes, and
  the new header must not move past its first use.

## Not pure dedupes (left)

- [confirmed] `WORLDINFO_s`: `batman/worldinfo_unk.h` is the widest, but the
  views in `area_unk`, `doors_unk`, `gamepads_unk`, `sfx_unk` and `terrain_unk`
  carry fields the header lacks at offsets it pads over: `doors`/`door_count`/
  `start_door` 0x47a8, `level_sfx[64]` 0x4824 and `level_sfx_count` 0x4c24,
  `part_debris_sys` 0x13c, `loaded` 0x114, `rooms_visible[0x100]` 0x29d5, and
  they type 0x140 as `void *`, `nugscn_s *` or `WorldScene_s *` (same offset,
  different pointer type). Folding means adding those fields to the header
  and renaming their uses. `area_unk.cpp` and `gamepads_unk.cpp` also
  redefine `PART_s` and `GameObject_s`, so including the header there needs
  `gameobject_unk.h`'s copies deleted first (C2011).
  `nusound/nusound3_include_unk.cpp` already uses the header.
- [confirmed] `nuhspecial_s` (16 files, 6 bodies), `numtl_s` (7 bodies, each a
  different slice of the 0x2c0-byte material), `LEVELDATA_s` (10 bodies),
  `numtx_s`/`nuvec_s` (same fields in other spellings: `m[16]` against
  `m00..m33`): views, not copies.
- [likely] `TIMER_s`: three files share a body with an anonymous union, the
  others are prefixes of it; the full one fits all four.
