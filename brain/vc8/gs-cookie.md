# /GS cookies

saga-pc's notes on the same compiler: [`stack-frames.md`](https://github.com/opensagadev/saga-pc/blob/main/docs/compiler/stack-frames.md) (local copy under `ref/saga-pc/docs/compiler/`).

What triggers the /GS security cookie and how it changes the frame.

- [confirmed] **A `/GS` cookie on a local struct** with `char` padding arrays: switch the
  padding to `u32` arrays and the cookie goes away.
- [confirmed] **With a /GS buffer, VC8 copies pointer parameters into locals.**
- [confirmed] **A 3-byte `char` padding array** also triggers the /GS cookie.
- [confirmed] **Char padding in a local struct** brings the /GS cookie back; pad with
  `u32` instead (`ADDPART_s`).
- [confirmed] **The /GS frame size** depends on whether locals live at function scope or
  inside an inlined helper.
- [confirmed] **/GS copies a pointer parameter to a local** only if it is dereferenced;
  writing through the member it was stored in avoids the copy.
