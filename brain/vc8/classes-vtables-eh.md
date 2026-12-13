# C++ classes, vtables and EH

saga-pc's notes on the same compiler: [`idioms.md`](https://github.com/opensagadev/saga-pc/blob/main/docs/compiler/idioms.md) (local copy under `ref/saga-pc/docs/compiler/`).

Constructors, destructors, vtable layout, virtual calls and EH frames.

- [confirmed] **Vtables point at incremental-link `jmp` thunks**: a plain pointer search
  finds nothing; `tools/scratch/vtable.py ADDR` resolves them. Pair the
  slots with the Mac inline emission order to name a class's inline
  virtuals.
- [confirmed] **Make the class polymorphic**: calls through `void **vtable` casts
  schedule differently from real virtual calls.
- [confirmed] **A constructor gets an EH frame** unless its callees are `extern "C"`
  (or otherwise known not to throw).
- [confirmed] **Overloaded virtuals are laid out in reverse declaration order.**
- [confirmed] **An `align(16)` member** pads the vfptr out to 0x10.
- [confirmed] **A user-defined `operator=`** gives fld/fstp copies and can move a loop's
  base-pointer offset (VuVec).
- [confirmed] **A non-polymorphic base's ctor** stores before the vfptr.
- [confirmed] **Compiler-generated functions** (scalar/vector deleting destructors) have
  no source line: annotate them reccmp-style with the name on the line,
  next to the class's other methods:
  ``// SYNTHETIC: LEGOBATMAN 0x005a3c30 FadeBase::`scalar deleting destructor'``
  (the class needs a `virtual ~X()`; slot 0 of its vtable is the address).
- [confirmed] **Deleting destructors can sit far from their class's dtor** (BaseThing's
  at 0x5923a0); `tools/scratch/sdd.py` lists slot 0 of every RTTI vtable.
- [confirmed] **In a ctor, a field store after the vptr** comes from the derived ctor
  body; before the vptr, from a base-ctor initializer.
- [confirmed] **A scalar deleting destructor is only emitted in TUs that use the vtable**
  (a ctor or an out-of-line dtor); annotate it in the ctor's file even when
  it sits far away (0x729ad0).
