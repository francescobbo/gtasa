# Game text (GXT)

## Purpose

Every piece of text the game shows (menus, help boxes, mission objectives, subtitles, zone and
vehicle names) is looked up by a short **key** in a text file of the current language. The files
are `TEXT\AMERICAN.GXT`, `FRENCH.GXT`, `GERMAN.GXT`, `ITALIAN.GXT` and `SPANISH.GXT`. Each file
holds one **main table**, loaded for the whole session, and many **mission tables**, of which at
most one is loaded at a time. Scripts and code ask for text by key; the engine returns the
text, and the text renderer interprets small `~x~` markup tokens inside it.

## Concepts

- **Key**: an ASCII name of up to 7 characters (for example a menu label). The file does not
  store the key names, only a 32-bit **hash** of each.
- **Table**: a pair of blocks: `TKEY` (hash → position) and `TDAT` (the strings).
- **Main table** (named `MAIN`): the text available at all times.
- **Mission table**: extra text for one mission or activity, loaded on request by name (the
  script command "load mission text"). Loading another one replaces it.
- **Game character code**: the strings are 8-bit. Codes below `0x80` are ASCII. Codes from
  `0x80` up are the game's own accented letters (not Latin-1, not a Windows code page).
- **Token**: markup inside a string, written `~` + one letter + `~` (for example a colour
  change or a line break), or `~k~~NAME~` for a control binding.

## Data: file layout **[O]** (layout) **[V]** (how the engine reads it)

All integers are little-endian. Offsets inside a block are counted from the start of the block's
data (after its 8-byte header) unless stated otherwise.

### File header (4 bytes)

| Offset | Size | Content |
|---|---|---|
| 0 | 2 | Format version. The game's files contain **4**. Not checked. |
| 2 | 2 | Bits per character. The game's files contain **8**. Not checked. |

### Blocks

After the header, the file is a sequence of blocks. Each block has an 8-byte header:

| Offset | Size | Content |
|---|---|---|
| 0 | 4 | Tag, 4 ASCII characters: `TABL`, `TKEY` or `TDAT`. |
| 4 | 4 | Size of the block's data in bytes, unsigned. |

The shipped files are laid out as:

1. `TABL` at file offset 4.
2. The main table: `TKEY`, then `TDAT`, directly after the `TABL` block.
3. Each mission table: an 8-byte copy of its name (zero-padded), then `TKEY`, then `TDAT`.
   Mission tables start on 4-byte boundaries (0 to 3 padding bytes after the previous `TDAT`).

### `TABL`: the table directory (12 bytes per entry)

| Offset | Size | Content |
|---|---|---|
| 0 | 8 | Table name, ASCII, zero-padded (at most 7 characters in the shipped files). |
| 8 | 4 | Absolute file offset of the table. For `MAIN`: the offset of its `TKEY` header. For a mission table: the offset of its 8-byte name copy. |

Entry count = block size ÷ 12. The first entry is `MAIN`; the others follow in ascending name
order (127 entries in each shipped language). The engine keeps at most **200** entries and does
not check the count (see *Fidelity notes*).

### `TKEY`: keys (8 bytes per entry)

| Offset | Size | Content |
|---|---|---|
| 0 | 4 | Offset of the string in this table's `TDAT` data. |
| 4 | 4 | Hash of the key (see *Key hash*). |

Entry count = block size ÷ 8. **Entries are sorted by hash, ascending, as unsigned 32-bit
numbers**: the engine finds keys by binary search. In the shipped files no two keys of one table
have the same hash.

### `TDAT`: strings

Zero-terminated 8-bit strings, back to back. Strings are used in place: the engine never copies
them when it returns text.

### Key hash **[V]**

The hash is a CRC-32 of the key with the reflected polynomial `0xEDB88320` (the usual CRC-32
table), with these details:

1. Start value `0xFFFFFFFF`.
2. For each byte of the key, up to its terminating zero: convert `a`–`z` to `A`–`Z` (no other
   byte changes), then `crc = (crc >> 8) XOR table[(crc XOR byte) AND 0xFF]`.
3. **No final inversion.** (The value is the bitwise NOT of the usual CRC-32.)

So keys are case-insensitive. Example: the key `CDERROR` (or `cderror`) hashes to `0xEF128EC3`.
**[O]** this example was checked against `AMERICAN.GXT`.

## Behaviour

### Choosing the file **[V]**

The menu's language setting is a number 0–4. It selects the file `TEXT\` + `AMERICAN.GXT`,
`FRENCH.GXT`, `GERMAN.GXT`, `ITALIAN.GXT` or `SPANISH.GXT`, in that order. The same file is used
for the main table and for mission tables.

At first start the setting comes from the Windows language (primary language ID, the low 10 bits
of the language identifier): German (`0x07`) → 2, French (`0x0C`) → 1, Spanish (`0x0A`) → 4,
Italian (`0x10`) → 3, any other → 0 (American). The engine then reloads the text. A saved menu
setting replaces it later (menu page, phase 4).

### Loading the main table **[V]**

At start-up (and after a language change or loading a saved game) the engine loads the main table:

1. Free the main table. Unless the caller asks to keep it, also free the mission table and forget
   its name. Clear all queued on-screen messages.
2. Open the file. Read the 4-byte header and ignore it.
3. Read block headers one after another, until both a `TKEY` and a `TDAT` have been read:
   - A header with size **0** is skipped (no data follows).
   - `TABL`: read the directory (all entries).
   - `TKEY`: read the key array (block size ÷ 8 entries).
   - `TDAT`: read the string data.
   - Any other tag: skip its data.
4. Convert every key's offset into a position in the loaded string data.
5. Close the file. Look up the key `CDERROR` and keep its text, converted to the Windows
   character set (see *Conversion to Windows text*). It is the message for a disc read error.

Because the loop stops at the first `TKEY`+`TDAT` pair, the main table must be the first pair in
the file, which it is.

### Loading a mission table **[V]**

The script command "load mission text" gives a table name (8 bytes). The engine:

1. Clears all queued on-screen messages except the kinds that survive a mission change (see the
   HUD messages page, phase 4), and frees the current mission table.
2. Searches the `TABL` entries for the name: **exact, case-sensitive**, same length. If no entry
   matches, it stops here: **no mission table is loaded** and no error is shown.
3. Opens the language file, seeks to the entry's offset, and reads the 8-byte name copy. The
   copy is not checked.
4. Reads block headers as for the main table, until both `TKEY` and `TDAT` are read; other
   blocks are skipped.
5. Converts the key offsets, closes the file, stores the table name, and marks the mission table
   as loaded.

When the player changes the language in the menu, the engine loads the main table of the new
language and then loads the mission table that had been loaded before, by name.

### Looking up a key **[V]**

To get the text of a key:

1. If the key is empty or **starts with a space**, return an empty string.
2. Hash the key. Binary-search the main table's `TKEY` (indices 0 to count − 1; at each step take
   the middle index rounded down; if the hash equals, return its string; if the wanted hash is
   less or equal, continue in the lower half, else in the upper half).
3. If not found and a mission table is loaded, search the mission table the same way.
4. If still not found, return an **empty string**. No "missing text" marker is shown.

The main table is searched first, so a mission table cannot override a main key.

### Conversion to Windows text **[V]**

For the few places where text leaves the game's own renderer (the disc error message), the engine
converts a game string into Windows (Latin-1) characters, at most 255 characters:

| Game code | Result |
|---|---|
| below `0x80` | unchanged |
| `0x80`–`0x83` | code + `0x40` |
| `0x84`–`0x8D` | code + `0x42` |
| `0x8E`–`0x91` | code + `0x44` |
| `0x92`–`0x95` | code + `0x47` |
| `0x96`–`0x9A` | code + `0x49` |
| `0x9B`–`0xA4` | code + `0x4B` |
| `0xA5`–`0xA8` | code + `0x4D` |
| `0xA9`–`0xCC` | code + `0x50`, kept to 8 bits |
| `0xCD` | `0xD1` |
| `0xCE` | `0xF1` |
| `0xCF` | `0xBF` |
| `0xD0`–`0xFF` | `#` |

**(original bug)** This table does not agree with the game's character set (next section) for
several codes: for example game code `0x83` (Ä) becomes `0xC3` (Ã), and `0xAD`–`0xAF` (Ñ, ñ, ¿)
become control bytes. A faithful engine reproduces it where the converted text is shown.

### The game's character set **[V]**

The engine has a table that converts Windows (Latin-1) characters to game codes (used for text
that comes from outside the game files). Read backwards, it defines the game codes `0x80` and up:

| Game code | Character | Game code | Character | Game code | Character |
|---|---|---|---|---|---|
| `0x80` | À | `0x91` | Ö | `0xA2` | í |
| `0x81` | Á | `0x92` | Ù | `0xA3` | î |
| `0x82` | Â | `0x93` | Ú | `0xA4` | ï |
| `0x83` | Ä | `0x94` | Û | `0xA5` | ò |
| `0x84` | Æ | `0x95` | Ü | `0xA6` | ó |
| `0x85` | Ç | `0x96` | ß | `0xA7` | ô |
| `0x86` | È | `0x97` | à | `0xA8` | ö |
| `0x87` | É | `0x98` | á | `0xA9` | ù |
| `0x88` | Ê | `0x99` | â | `0xAA` | ú |
| `0x89` | Ë | `0x9A` | ä | `0xAB` | û |
| `0x8A` | Ì | `0x9B` | æ | `0xAC` | ü |
| `0x8B` | Í | `0x9C` | ç | `0xAD` | Ñ |
| `0x8C` | Î | `0x9D` | è | `0xAE` | ñ |
| `0x8D` | Ï | `0x9E` | é | `0xAF` | ¿ |
| `0x8E` | Ò | `0x9F` | ê | `0xB0` | ¡ |
| `0x8F` | Ó | `0xA0` | ë | `0xB1` | ´ |
| `0x90` | Ô | `0xA1` | ì | | |

The table also maps Latin-1 `º` to the game code `0x5F`; every other Latin-1 character from
`0x80` up maps to code 0.

**[O]** The shipped files use only codes from this list above `0x7F`, and no codes below `0x20`.

How each code is drawn (glyph positions in the font textures) belongs to the font page
(`render/font.md`, phase 5). In short: the renderer uses glyph index = code − `0x20`.

### Upper case **[V]**

The engine has an upper-case conversion for single characters that depends on a language letter
(`e`, `f`, `g`, `i`, `s`). **The letter is set to `e` once and never changed**, whatever language
is chosen, so in practice the conversion is always the English one: `a`–`z` → `A`–`Z`, every
other code unchanged. **(original behaviour: the accent tables below are dead.)**

For completeness, the unused branches: with `f`, codes `0x80` and up go through a French table;
with `g`, `i` or `s`, through another table (and `a`–`z` are converted too). With any other letter
nothing is converted. Both tables keep every code except these:

| Codes | German, Italian, Spanish | French |
|---|---|---|
| `0x97`–`0xAC` (lower-case letters) | the upper-case letter `0x80`–`0x95` at the same position (`0x97`→`0x80` … `0xAC`→`0x95`) | `à á â ä` → `A`; `æ` → `Æ`, `ç` → `Ç`; `è é ê ë` → `E`; `ì í î ï` → `I`; `ò ó ô ö` → `O`; `ù ú û ü` → `U` (accents removed) |
| `0xAE` (ñ) | `0xAD` (Ñ) | `0xAD` (Ñ) |

### Tokens inside strings

A token is `~`, one letter, then everything up to the next `~`. Most tokens are one letter long
(`~r~`). The renderer treats upper and lower case alike, except `~l~` (lower case only; `~L~`
has no effect). The search for the closing `~` starts **at the letter**, so `~~` is a complete
token. **(original bug)** If no closing `~` follows, the token's effect still applies and the
reader continues one byte past the end of the string.

#### Tokens the text renderer interprets **[V]**

| Token | Effect |
|---|---|
| `~r~` | Colour: HUD colour 0 |
| `~g~` | Colour: HUD colour 1 |
| `~b~` | Colour: HUD colour 2 |
| `~w~`, `~s~` | Colour: HUD colour 4 |
| `~l~` | Colour: HUD colour 5 |
| `~p~` | Colour: HUD colour 7 |
| `~y~` | Colour: HUD colour 11 |
| `~h~` | Brighten: the current red, green and blue are each multiplied by 1.5, clamped to 255 and truncated |
| `~n~` | Line break |
| `~u~` `~d~` `~<~` `~>~` `~x~` `~o~` `~q~` `~t~` `~k~` `~m~` `~a~` `~j~` `~v~` `~c~` | Draw a button icon, number 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14 in this order (pad buttons; see the font page) |
| any other letter (for example `~z~`) | No effect; the token is not drawn |

Colour tokens keep the current alpha. The HUD colour numbers refer to the HUD colour table
(`game/hud.md`, phase 4). Colour and brighten tokens do not change the shadow or outline copies
of the text.

An icon is drawn as a white sprite (alpha of the text) 17 × 17 units scaled by the text's
vertical scale, placed 2 × vertical scale lower than the text's top, and the pen moves on by the
edge size + 17 × vertical scale. Colour tokens do not tint icons. Shadow and outline copies do not
draw icons but still advance the pen. **(original bug)** The line layout measures icons as zero
width, so a line with icons can run past the wrap limit.

When the layout breaks a line, the last colour token letter seen in that line (`b g h l p r s w
y`, either case) is written again in front of the next line, so the colour carries over. This
includes `~h~`: brightening is applied again on each continued line and compounds. **(original
behaviour)**

#### Tokens that are replaced before drawing **[V]**

These are expanded by the message system before the text reaches the renderer:

| Token | Replaced by |
|---|---|
| `~1~` | The next number of the message, in decimal. A message carries up to 6 numbers: the first `~1~` gets number 1, the second number 2, and so on; the 6th and later `~1~` get number 6. |
| `~a~` | The message's extra string (all occurrences get the same string). The output length is fixed in advance to len(text) + len(string): with two or more `~a~`, the tail of the result is cut off **(original bug)**. If that length is under 400 the buffer is zero-filled to 400 bytes; otherwise nothing bounds it. |
| `~k~~NAME~` | The name of the key or button bound to the control action `NAME` (one of the 56 named control actions in [core/input.md](../core/input.md); actions 28, 53 and 58 have no name; for example `PED_SPRINT`; exact case, must be followed by `~`). The 4th character after `~k~` is skipped without being checked. If no action name matches, `~k~~` is dropped and `NAME~` stays as plain text. |

#### `~z~`: subtitles **[V]**

A string that **starts with** `~z~` is speech subtitle text. The script commands that print
messages do not show such a string when subtitles are switched off in the menu. Elsewhere `~z~`
has no effect.

## Interactions

- **Script** (phase 4, `script/`): the "load mission text" command; print commands pass keys and
  use the `~z~` rule.
- **HUD messages** (phase 4, `game/hud.md`): message queues, the brief list, `~1~` / `~a~`
  expansion, HUD colour table.
- **Controls** ([core/input.md](../core/input.md)): the action names and key names for `~k~`.
- **Font** (phase 5, `render/font.md`): glyphs, widths (`DATA\FONTS.DAT`), icons, line layout.
- **Menu** (phase 4): language setting; language change reloads the tables.

## Fidelity notes

- The hash is the **bitwise NOT** of the standard CRC-32 of the upper-cased key. A key that
  differs only in case is the same key.
- Binary search needs the `TKEY` entries sorted by **unsigned** hash. Tools that rebuild GXT files
  must sort them.
- A missing key gives an **empty** string, not an error marker. Text that silently disappears is
  the original behaviour.
- A key that starts with a space is always empty, even if the file has such a key.
- Mission table names are matched **case-sensitively** against `TABL`, unlike keys.
- **(original bug)** The `TABL` reader stores at most 200 entries and does not check: a file with
  more overruns memory. The shipped files have 127.
- **(original bug)** Blocks of unknown tag are skipped with a 16-bit counter: an unknown block of
  65536 bytes or more never finishes. The shipped files have no unknown blocks.
- The main table is loaded with only the first `TKEY`/`TDAT` pair; nothing else in the file is
  read until a mission table is requested.
- **(original bug)** If the file ends before both `TKEY` and `TDAT` were read, the loader never
  finishes: a short read leaves the previous block header in place and it is processed again and
  again. A missing or truncated GXT file hangs the game. Read results inside a block are not
  checked either. An implementer may report an error instead; no shipped file triggers this.
- The language file is opened without a check that it exists.

## Open questions

- None for the shipped files. (Mission-pack text, an unused PC feature that loads
  `MPACK\MPACKn\TEXT.GXT` from the user folder into the mission table, is not described here.)
