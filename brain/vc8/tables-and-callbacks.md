# keyword and condition tables, gizmo callbacks

Parser keyword tables, condition tables, gizmo registration and how to name the callbacks they point at.

- [confirmed] **Keyword tables name parser callbacks exactly**: .data holds {string,
  code pointer} pairs (through the incremental-link `jmp` thunks);
  `tools/scratch/thunk.py PREFIX TABLE_VA` lists them.
- [confirmed] **Condition tables**: {keyword, condition, init} triples;
  `tools/scratch/condtab.py` lists them with their match state.
- [confirmed] **Table entries can be far apart**: a condition's init may live in another
  file (GotCnxCapabilityInit at 0x475e20).
- [confirmed] **Half of all keyword-table callbacks are missing from ghidra**: don't
  filter tables by `functions.tsv` sizes (`tools/scratch/kwsumm.py` ranks
  tables by unannotated callbacks; run `kwall.py` first).
- [confirmed] **Gizmo callbacks are statics** referenced by `*_RegisterGizmo`; the
  ADDGIZMOTYPE slot order names them (`tools/scratch/gizreg.py`).
- [confirmed] **Gizmo name/prefix strings are often `static char *` globals**
  (`mov eax, [g]`).
- [confirmed] **RegisterGizmo**: write only the `fns[k] = NULL` stores the original makes.
- [confirmed] **RegisterGizmo store order follows the source**: NULL stores, then
  `id = type_id`, then name; a NULL-filling loop unrolls to the same bytes.
- [confirmed] **RegisterGizmo slot stores in slot order**, whatever saga's order.
