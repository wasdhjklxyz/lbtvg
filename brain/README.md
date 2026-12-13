# brain

What we know that isn't code yet. Read the part you need, not all of it;
`make brief FUNC=0x...` pulls in the function's own note for you.

| where | what |
|---|---|
| [`vc8/`](vc8/README.md) | compiler habits: what makes VC8 emit the original's bytes |
| [`game.md`](game.md) | the engine, its history, and the binary's quirks |
| `fn/<addr>.md` | one function: what was tried, what blocks it (e.g. `fn/005bf1c0.md`) |
| `type/<name>.md` | one struct: layout so far and the evidence for each field |

Write a note when you stop on something half done, or learn something the
next person would otherwise rediscover. Say how sure you are, at the start of
the line:

- `[confirmed]` seen in a match or a compiler test (say which address)
- `[likely]` strong evidence, not proven
- `[guess]` a hunch worth checking
- `[open]` a question nobody has answered

Wrong note? Fix it or delete it. PRs touching only `src/` and `brain/` merge
themselves when CI is green.
