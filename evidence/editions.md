# Local and obtainable editions compared

2026-12-23, for the rule that a port carries every edition and language there is. Members of `kao.pak` compared by name, size and content.

| Edition | `kao.pak` | `kao.exe` |
|---|---|---|
| This port's: Windows disc, 2000 (`original-game/`) | 2979 members | `cd6b14349ed8…` |
| "Świat Kangurka Kao", Poland, 2006 | 2979 members, `cc96836326311ce9…` | `8325ec73e9b23d93…` (`rdx6f.dll` as ours, `7989ea65…`) |
| GOG 1.7 | the same file as the 2006 one | `e90dd5d8e086d63a…` |

2969 of the 2979 members equal ours. The other ten:

| Member | Difference | Here |
|---|---|---|
| `text/localize.win/denis.pl` | corrected spelling and line breaks, the same keys | taken over (PD208) |
| `text/localize.win/denis.cz` | a Polish word left in, two line breaks, "180°" | Czech is not offered |
| `misc/fontstga/cz_{cptak,eptak,nptak,rptak,sptak,yprzecinek,zptak}.tga` | drawn letters; blank in ours | Czech is not offered |
| `misc/start.win/lem.bmp` | LEM's or CENEGA's logo: the publisher's | ours kept |

No edition has extra levels, music or speech: the game's speech is the same in every language, only the texts differ. The port offers all seven complete text languages of the disc (English, Dutch, German, French, Spanish, Italian, Polish) in one build; one archive serves them all, so a language costs no extra download. GOG offers six of them (no Dutch).

**Czech** is left out: this disc's launcher does not offer it and its letters are blank in our archive. Rick closed the item on 2026-12-20.

**Dreamcast** (2000): the same game on another program. Only its vibration is taken over ([dreamcast-vibration.md](dreamcast-vibration.md)).

**Printing**: `kao.exe` has no print command (no `StartDoc`, `PrintDlg`, `winspool` or `comdlg32` in it), so there is nothing to carry over.
