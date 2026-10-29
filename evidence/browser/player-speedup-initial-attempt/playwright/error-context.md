# Instructions

- Following Playwright test failed.
- Explain why, be concise, respect Playwright best practices.
- Provide a snippet of code with the fix, if possible.

# Test info

- Name: player-speedup.spec.js >> authored Level1 speed pickup powers movement, pauses, and expires through normal input
- Location: tests/browser/player-speedup.spec.js:5:1

# Error details

```
Test timeout of 90000ms exceeded.
```

# Page snapshot

```yaml
- main "KAO the Kangaroo" [ref=e2]:
  - generic "Game view" [ref=e4]
  - navigation "Main menu":
    - img "KAO the Kangaroo"
    - generic:
      - button "CONTINUE" [disabled] [ref=e5]
      - button "NEW GAME" [ref=e7] [cursor=pointer]
      - button "LOAD GAME" [disabled] [ref=e9]
      - button "OPTIONS" [ref=e11] [cursor=pointer]
      - button "CREDITS" [ref=e13] [cursor=pointer]
      - button "EXIT" [disabled] [ref=e15]
  - dialog [ref=e17]:
    - heading "GAME OVER" [level=1] [ref=e18]
    - paragraph [ref=e19]: There are no lives remaining.
    - button "Back" [active] [ref=e20] [cursor=pointer]
  - generic:
    - generic: Development build · parity incomplete
    - button "Inspect assets" [ref=e21] [cursor=pointer]
    - button "Fullscreen" [ref=e22] [cursor=pointer]
```