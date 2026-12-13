# VC8 codegen habits

What VC8 (MSVC 2005 SP1) does, and how to make it emit the original's bytes.
Find the card for what your diff looks like. Add what you learn to the right
card with the address you saw it at, tagged as in [`../README.md`](../README.md).

[saga-pc](https://github.com/opensagadev/saga-pc) decompiles TCS PC with the
same compiler and flags, and its
[`docs/compiler/`](https://github.com/opensagadev/saga-pc/tree/main/docs/compiler)
explains VC8 from the compiler's own internals (`c2.dll`). Those notes are
deeper than these cards, so read them first; each card links its matching
note. Keep the cards for what's specific to LEGO Batman or not covered
there, and offer saga-pc what's new to them.

- [`x87.md`](x87.md): x87 code generation, float literals, float compares and conversions, and operand order.
- [`branches-and-returns.md`](branches-and-returns.md): How if/else, ternaries, early returns and boolean expressions decide block layout, epilogue sharing and tail merging.
- [`locals-and-frame.md`](locals-and-frame.md): Stack frame size, local ordering, dead parameter slots, and how local declarations change stores and addressing.
- [`reloads-and-addressing.md`](reloads-and-addressing.md): When VC8 reloads memory or keeps it in a register, how expression spelling changes register allocation, and addressing-mode choices.
- [`gs-cookie.md`](gs-cookie.md): What triggers the /GS security cookie and how it changes the frame.
- [`inlining-and-tu.md`](inlining-and-tu.md): Same-TU inlining, header statics, what VC8 knows about the rest of the TU, and TU boundaries found so far.
- [`calling-conventions.md`](calling-conventions.md): Custom register conventions of statics, ebx/esi/edi arguments, and stack vs register argument puzzles.
- [`structs-bitfields-globals.md`](structs-bitfields-globals.md): Bitfield insert sequences, flag words, global-vs-static behaviour and struct layouts that differ from saga.
- [`loops-and-switch.md`](loops-and-switch.md): Loop guards, rotation, unrolling, search loops, and switch/case lowering.
- [`classes-vtables-eh.md`](classes-vtables-eh.md): Constructors, destructors, vtable layout, virtual calls and EH frames.
- [`tables-and-callbacks.md`](tables-and-callbacks.md): Parser keyword tables, condition tables, gizmo registration and how to name the callbacks they point at.
- [`tooling.md`](tooling.md): make targets, match.py and reloccheck behaviour, annotation markers, and where ghidra and the scripts lie.
- [`third-party-and-flags.md`](third-party-and-flags.md): Vendored libraries, per-TU compiler flags, and code that cannot be matched from C.
