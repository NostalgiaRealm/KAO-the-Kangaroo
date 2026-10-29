# Instructions

- Following Playwright test failed.
- Explain why, be concise, respect Playwright best practices.
- Provide a snippet of code with the fix, if possible.

# Test info

- Name: frontend-menus.spec.js >> original submenu controls, brightness, save previews and modern settings remain usable
- Location: tests/browser/frontend-menus.spec.js:4:1

# Error details

```
Test timeout of 90000ms exceeded.
```

# Page snapshot

```yaml
- main "KAO the Kangaroo" [ref=e2]:
  - generic "Game view" [ref=e4]
  - region "World map" [ref=e5]:
    - generic [ref=e6]:
      - generic "Original world map" [ref=e7]
      - generic [ref=e8]:
        - button "LEVEL.01" [pressed] [ref=e9] [cursor=pointer]
        - button "LEVEL.02" [disabled] [ref=e10]
        - button "LEVEL.03" [disabled] [ref=e11]
        - button "LEVEL.04" [disabled] [ref=e12]
        - button "LEVEL.05" [disabled] [ref=e13]
        - button "LEVEL.06" [disabled] [ref=e14]
        - button "BOSS.01" [disabled] [ref=e15]
        - button "LEVEL.08" [disabled] [ref=e16]
        - button "LEVEL.09" [disabled] [ref=e17]
        - button "LEVEL.10" [disabled] [ref=e18]
        - button "LEVEL.11" [disabled] [ref=e19]
        - button "LEVEL.12" [disabled] [ref=e20]
        - button "BOSS.02" [disabled] [ref=e21]
        - button "LEVEL.14" [disabled] [ref=e22]
        - button "LEVEL.15" [disabled] [ref=e23]
        - button "LEVEL.16" [disabled] [ref=e24]
        - button "LEVEL.17" [disabled] [ref=e25]
        - button "LEVEL.18" [disabled] [ref=e26]
        - button "BOSS.03" [disabled] [ref=e27]
        - button "LEVEL.20" [disabled] [ref=e28]
        - button "LEVEL.21" [disabled] [ref=e29]
        - button "LEVEL.22" [disabled] [ref=e30]
        - button "LEVEL.23" [disabled] [ref=e31]
        - button "BOSS.04" [disabled] [ref=e32]
        - button "LEVEL.25" [disabled] [ref=e33]
        - button "LEVEL.26" [disabled] [ref=e34]
        - button "LEVEL.27" [disabled] [ref=e35]
        - button "LEVEL.28" [disabled] [ref=e36]
        - button "LEVEL.29" [disabled] [ref=e37]
        - button "BOSS.05" [disabled] [ref=e38]
        - button "EXTRA" [disabled] [ref=e39]
    - paragraph [ref=e40]: LEVEL.01. Coins 0 of 100.
    - generic [ref=e41]:
      - button "Start LEVEL.01" [ref=e42] [cursor=pointer]
      - button "Menu" [ref=e43] [cursor=pointer]
  - region "CONTINUE" [ref=e44]:
    - generic [ref=e45]:
      - button "CONTINUE" [active] [ref=e46] [cursor=pointer]
      - button "LOAD GAME" [disabled] [ref=e47]
      - button "SAVE GAME" [ref=e48] [cursor=pointer]
      - button "OPTIONS" [ref=e49] [cursor=pointer]
      - button "MAIN MENU" [ref=e50] [cursor=pointer]
  - generic:
    - generic: Development build · parity incomplete
    - button "Browser settings" [ref=e51] [cursor=pointer]
    - button "Inspect assets" [ref=e52] [cursor=pointer]
    - button "Fullscreen" [ref=e53] [cursor=pointer]
```