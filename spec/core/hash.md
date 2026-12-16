# Name hash

## Purpose

The engine identifies most named assets by a 32-bit **key** made from the name, not by the name
itself. Model names, texture dictionary names, animation and bone names, effect system names,
clothing names, archive directory entries and text keys are all compared by key. One function
makes almost all of these keys. An implementer who uses the same function can read the keys
that are stored in the game's files (the text keys of the GXT files) and gets the same lookup
results, including the case rules.

## Concepts

- **Key**: an unsigned 32-bit number computed from a name.
- **Folded key**: the key of a name after lower-case ASCII letters are changed to upper case.
  This makes lookups case-insensitive. It is the normal key.
- **Exact key**: the same computation without the case change. Few users.
- **Continued key**: a key that is extended with more characters, as if they were appended to
  the original name.

## Data

The function uses the standard 256-entry table of the reflected CRC-32 with polynomial
`0xEDB88320` (the table of zlib, PNG and Ethernet CRC-32). The table is built into the exe.
**[V]** (the table in the exe is identical to the standard table: checked by script)

## Behaviour

### Folded key **[V]**

For a name (a zero-terminated byte string):

1. `crc = 0xFFFFFFFF`.
2. For each byte *b* of the name, up to (not including) the terminating zero:
   1. If *b* is in `0x61`–`0x7A` (`a`–`z`), subtract `0x20`. No other byte changes: bytes
      `0x80`–`0xFF` (accented letters in any code page) keep their value.
   2. `crc = (crc >> 8) XOR table[(crc XOR b) AND 0xFF]`.
3. The key is `crc`. There is **no final inversion**.

So the key is the bitwise NOT of the standard CRC-32 of the upper-cased name:
`key(name) = NOT crc32(upper(name))`.

- The empty name has the key `0xFFFFFFFF`.
- The case change uses the C runtime's character conversion in the default "C" locale. The game
  never selects another locale (the only locale changes in the exe set the numeric locale to
  "C" and restore it), so only `a`–`z` change. **[V]** (writer-read)

Examples **[O]** (computed with the check script; the first is also found in `AMERICAN.GXT`):

| Name | Key |
|---|---|
| `CDERROR` or `cderror` | `0xEF128EC3` |
| `infernus` or `INFERNUS` | `0xDF870780` |

### Exact key **[V]**

The same steps without step 2.1. The game uses it for:

- the cheat codes: the recently typed letters are hashed and compared with a built-in list of
  keys (see the cheats page, phase 4);
- the save-file version number: the exact key of the text `GTASA2`, which is `0xFD148DF6`
  **[O]** (computed) (see the save page, phase 4).

### Continued key **[V]**

Takes a start key instead of `0xFFFFFFFF` and processes more bytes as in step 2, **without**
the case change. Users append a fixed upper-case suffix to an existing folded key:

- clothing items: the folded key of an item name, continued with `.DFF` or `.TXD`, is looked up
  in the directory of `PLAYER.IMG` (see [../formats/img-archive.md](../formats/img-archive.md));
- weapon icons: the folded key of the weapon's model name, continued with `ICON` or
  `CROSSHAIR`, finds the texture of the icon.

Because the suffixes are already upper case, the result equals the folded key of the whole name:
folded key of `vest`, continued with `.DFF` = folded key of `VEST.DFF` = `0x56CC626C` **[O]**
(computed). An implementer can build the full name and use the folded key.

### Who uses the folded key **[V]**

The same function serves every one of these lookups (there is no second name-hash algorithm in
the game code):

| Lookup | Notes |
|---|---|
| Model names (IDE files, special models, cutscene models) | [../formats/ide.md](../formats/ide.md), [../formats/img-archive.md](../formats/img-archive.md) |
| Texture dictionary slots | Search and creation by name. |
| Textures by key inside a dictionary | Used for the weapon icons above. |
| IMG directories read by name (`PLAYER.IMG`) | Entry names are hashed when the directory is read. |
| Animation names, animation hierarchies, bone (sequence) names | [../formats/ifp.md](../formats/ifp.md) |
| Text keys of the GXT files | [../formats/gxt.md](../formats/gxt.md): the "key hash" described there is this folded key. The two pages describe the same function. |
| Effect system names, clothing names and rules, some script commands that take names | Pages of phase 3 to 5. |

## Interactions

- [../formats/gxt.md](../formats/gxt.md): stores folded keys of the text keys, sorted for a
  binary search.
- [../formats/img-archive.md](../formats/img-archive.md): the model lookup of the directory
  loader compares folded keys.
- [model-info.md](model-info.md): each model definition keeps the folded key of its name.

## Fidelity notes

- Lookups compare **keys only**, never the strings. Two different names with the same key are the
  same name for the engine. None of the 14 823 model names and 3 002 texture dictionary names of
  the IDE files of the game collide **[O]** (check script); mods can create collisions.
- Do not apply a final inversion: the stored GXT keys would not match.
- Do not fold bytes above `0x7F`: a name with `é` and one with `É` have different keys.
- The exact key (cheats, save version) is case-sensitive: `GTASA2` and `gtasa2` differ.

## Open questions

- None for the algorithm. The list of keys of the cheat codes belongs to the cheats page.
