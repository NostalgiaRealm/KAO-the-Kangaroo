// The game's language while it runs (PD207) and the corrected Polish texts (PD208).
//
//   What the original does (read: kao.exe 0x4516b0, 0x4517c0, 0x451800, 0x4a4870)
//   - 0x4516b0(language) reads text/localize.win/denis.<language> from kao.pak into the table *0x55a884; the start
//     (0x44b880) calls it with kao.ini's Language, kept at 0x55a1dc. 0x4517c0 frees the table at the end.
//   - Every text is looked up in that table when it is drawn: 0x451800 replaces each #Key# of a menu row, a hint or the
//     HUD. A new table therefore shows in the next frame, wherever the game is.
//   - The menu font 0x458080 has 44 fixed letters (0x4d5d54) and 12 places (0x4d5d80, '|' while empty) for the accented
//     ones the loaded texts use, filled while the byte 0x4d5dac is set, once at the start. It draws them into three
//     256x256 textures (0x55ab24). A letter without a place ends the program: "Font '%c' not loaded".
//   What this module does: host.setLanguage(lang) at a present calls 0x4516b0 again, empties the 12 places and calls
//   0x458080 again, which makes three more textures. The table, letters, letter widths and textures of a language stay
//   for a later change back, so each is made once (at most seven tables of a few KB and 18 further textures).
const LANGUAGE = 0x55a1dc, TABLE = 0x55a884;
// 0x4516b0 and the game's allocator 0x49a380(size, line, file), 0x49a740(block, line, file) through their jump thunks,
// the entries the recompiled module has for them
const FONT_LETTERS = 0x4d5d80, FONT_PLACES = 12, FONT_FILL = 0x4d5dac, FONT_PAGES = 0x55ab24, FONT_WIDTHS = 0x55ab3c, FONT = 0x402126;
const LOAD = 0x401d93, ALLOC = 0x403157, FREE = 0x402c8e;
export const LANGUAGES = ['ENG', 'NEE', 'DE', 'FR', 'ES', 'ITA', 'PL'];

// PD208: the 2006 Polish release and the GOG release hold a corrected denis.pl (the same keys; evidence/editions.md).
// Windows-1250 bytes.
const cp1250 = (s) => [...s].map((c) => ({ Ź: 0x8f, Ę: 0xca, Ł: 0xa3, Ó: 0xd3, Ś: 0x8c, Ć: 0xc6 }[c] || c.charCodeAt(0)));
const POLISH = [
  ['Sound', 'DŹWIEK', 'DŹWIĘK'],
  ['Business', 'BIZNES', 'BIZNES X-RAY'],
  ['AddArtwork', 'ADDITIONAL ART', 'DODATKOWA|GRAFIKA'],
  ['ExecutiveProducers', 'EXECUTIVE|PRODUCERS', 'GŁÓWNI PRODUCENCI'],
  ['VPBusinessDev', 'VP BUSINESS|DEVELOPMENT', 'BIZNES TITUS'],
  ['MarketingAssistant', 'MARKETING|ASSISTENT', 'MARKETING'],
  ['QATeamManager', 'QA TEAM|MANAGER', 'KIEROWNIK|KONTROLI JAKOŚCI'],
  ['QATeam', 'QA TEAM', 'KONTROLA JAKOŚCI'],
];

/** The text with each key's old value replaced; a line that is not as expected stays as it is. */
export function correctPolish(bytes) {
  let s = String.fromCharCode(...bytes), n = 0;
  for (const [key, from, to] of POLISH) {
    const b = (t) => String.fromCharCode(...cp1250(t));
    const at = new RegExp('(^|\\n)(' + key + '\\s*=\\s*")' + b(from).replace(/[|]/g, '\\|') + '"');
    s = s.replace(at, (_, nl, head) => { n++; return nl + head + b(to) + '"'; });
  }
  return { bytes: Uint8Array.from(s, (c) => c.charCodeAt(0)), changed: n };
}

export function installLanguage(m, host) {
  const { u32, u8 } = m;
  const str = (a) => { let s = ''; for (let k = 0; k < 256 && u8[a + k]; k++) s += String.fromCharCode(u8[a + k]); return s; };
  if (m.meta.hooks && m.meta.hooks.textopen) {
    // the reader object: +8 the text, +0xc its length (0x4a4870)
    m.wrap('textopen', (esp, ecx, edx, eax, next) => {
      const name = u32[(esp + 4) >> 2], polish = /denis\.pl$/i.test(str(name));
      const r = next(esp, ecx, edx, eax);
      if (polish && host.correctTexts !== false) {
        const at = u32[(ecx + 8) >> 2], n = u32[(ecx + 12) >> 2], fixed = correctPolish(u8.subarray(at, at + n));
        // the reader frees this block with the game's allocator, so the longer text needs one from it as well
        if (fixed.changed) {
          const a = m.call(ALLOC, [fixed.bytes.length + 1, 0x20, name]);
          u8.set(fixed.bytes, a); u8[a + fixed.bytes.length] = 0;
          u32[(ecx + 8) >> 2] = a; u32[(ecx + 12) >> 2] = fixed.bytes.length;
          m.call(FREE, [at, 0x20, name]);
        }
      }
      return r;
    });
  }
  const words = (a, n) => u32.slice(a >> 2, (a >> 2) + n);
  const made = new Map();                        // language -> its table, letters, widths and textures
  const keep = () => ({ table: u32[TABLE >> 2], letters: u8.slice(FONT_LETTERS, FONT_LETTERS + FONT_PLACES), widths: words(FONT_WIDTHS, 58), pages: words(FONT_PAGES, 3) });
  /** At a present: the texts of another language from the next frame on. False when it is not one the game has, or the
   *  game has not made its menu font yet. */
  host.setLanguage = (lang) => {
    const l = String(lang).toUpperCase(), now = str(LANGUAGE).toUpperCase();
    if (!LANGUAGES.includes(l) || !u32[TABLE >> 2] || !u32[FONT_PAGES >> 2]) return false;
    if (now === l) return true;
    made.set(now, keep());
    for (let k = 0; k <= l.length; k++) u8[LANGUAGE + k] = k < l.length ? l.charCodeAt(k) : 0;
    const old = made.get(l);
    if (old) {
      u32[TABLE >> 2] = old.table;
      u8.set(old.letters, FONT_LETTERS); u32.set(old.widths, FONT_WIDTHS >> 2); u32.set(old.pages, FONT_PAGES >> 2);
    } else {
      m.call(LOAD, [LANGUAGE]);
      u8.fill(0x7c, FONT_LETTERS, FONT_LETTERS + FONT_PLACES);
      u8[FONT_FILL] = 1;
      m.call(FONT);
    }
    return true;
  };
}
