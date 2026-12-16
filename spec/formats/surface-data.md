# Surface data (surface.dat, surfinfo.dat, surfaud.dat)

## Purpose

Every piece of collision geometry carries a one-byte **surface type** (see [col.md](col.md)). Three
text files in `DATA\` say what each surface type means: how much grip tyres have on it, whether
bullets pass through it, which effects and sounds it makes, and how strongly two kinds of surface
hold each other. The engine reads the three files once at start-up into one table of 179 entries
and a 6 × 6 friction table. Physics, vehicles, peds, effects, camera and audio all query this table.

## Concepts

- **Surface type**: a number 0 to 178. Collision files store it in the material byte of each
  sphere, box and triangle. The number is fixed by the engine; the text files name the surface and
  the engine converts the name to the number (table below).
- **Adhesion group**: each surface belongs to one of six groups. Friction between two touching
  surfaces depends only on their two groups.
- **Flags**: yes/no properties ("is glass", "can climb", "is audio grass") and small enumerations
  (roughness 0–3, flammability 0–3, bullet effect).

## Data **[V]**

### The surface table

179 entries, indexed by surface type. Before the files are read, every value is zero.

| Property | Type | Range / values |
|---|---|---|
| Adhesion group | 3 bits | 0 RUBBER, 1 HARD, 2 ROAD, 3 LOOSE, 4 SAND, 5 WET |
| Tyre grip | signed 8-bit | file value × 10, truncated, low 8 bits kept |
| Wet grip | signed 8-bit | file value × 100, truncated, low 8 bits kept |
| Skidmark type | 2 bits | 0 DEFAULT, 1 MUDDY, 2 SANDY |
| Friction effect | 3 bits | 0 NONE, 1 SPARKS |
| Bullet effect | 3 bits | 0 NONE, 1 SPARKS, 2 SAND, 3 WOOD, 4 DUST |
| Roughness | 2 bits | 0–3 |
| Flammability | 2 bits | 0–3 |
| 27 one-bit flags from `surfinfo.dat` | 1 bit each | see the column table |
| 9 one-bit audio flags from `surfaud.dat` | 1 bit each | see [audio-config.md](audio-config.md) |

Note the numbering of the skidmark types: **MUDDY is 1 and SANDY is 2**, although the file's
comment lists them as "DEFAULT, SANDY, MUDDY".

### The adhesion table

A 6 × 6 table of floats, indexed by two adhesion groups (order above). It is symmetric.

### Surface type numbers

The engine maps names to numbers with this fixed list (exact, case-sensitive comparison). A name
that is not in the list maps to **0** (`DEFAULT`).

| # | Name | # | Name | # | Name | # | Name |
|---|---|---|---|---|---|---|---|
| 0 | DEFAULT | 45 | GLASS | 90 | P_OFFICEDESK | 135 | P_DOCKLANDS |
| 1 | TARMAC | 46 | GLASS_WINDOWS_LARGE | 91 | P_711SHELF1 | 136 | P_INDUSTRIAL |
| 2 | TARMAC_FUCKED | 47 | GLASS_WINDOWS_SMALL | 92 | P_711SHELF2 | 137 | P_INDUSTJETTY |
| 3 | TARMAC_REALLYFUCKED | 48 | EMPTY1 | 93 | P_711SHELF3 | 138 | P_CONCRETELITTER |
| 4 | PAVEMENT | 49 | EMPTY2 | 94 | P_RESTUARANTTABLE | 139 | P_ALLEYRUBISH |
| 5 | PAVEMENT_FUCKED | 50 | GARAGE_DOOR | 95 | P_BARTABLE | 140 | P_JUNKYARDPILES |
| 6 | GRAVEL | 51 | THICK_METAL_PLATE | 96 | P_UNDERWATERLUSH | 141 | P_JUNKYARDGRND |
| 7 | FUCKED_CONCRETE | 52 | SCAFFOLD_POLE | 97 | P_UNDERWATERBARREN | 142 | P_DUMP |
| 8 | PAINTED_GROUND | 53 | LAMP_POST | 98 | P_UNDERWATERCORAL | 143 | P_CACTUSDENSE |
| 9 | GRASS_SHORT_LUSH | 54 | METAL_GATE | 99 | P_UNDERWATERDEEP | 144 | P_AIRPORTGRND |
| 10 | GRASS_MEDIUM_LUSH | 55 | METAL_CHAIN_FENCE | 100 | P_RIVERBED | 145 | P_CORNFIELD |
| 11 | GRASS_LONG_LUSH | 56 | GIRDER | 101 | P_RUBBLE | 146 | P_GRASSLIGHT |
| 12 | GRASS_SHORT_DRY | 57 | FIRE_HYDRANT | 102 | P_BEDROOMFLOOR | 147 | P_GRASSLIGHTER |
| 13 | GRASS_MEDIUM_DRY | 58 | CONTAINER | 103 | P_KIRCHENFLOOR | 148 | P_GRASSLIGHTER2 |
| 14 | GRASS_LONG_DRY | 59 | NEWS_VENDOR | 104 | P_LIVINGRMFLOOR | 149 | P_GRASSMID1 |
| 15 | GOLFGRASS_ROUGH | 60 | WHEELBASE | 105 | P_CORRIDORFLOOR | 150 | P_GRASSMID2 |
| 16 | GOLFGRASS_SMOOTH | 61 | CARDBOARDBOX | 106 | P_711FLOOR | 151 | P_GRASSDARK |
| 17 | STEEP_SLIDYGRASS | 62 | PED | 107 | P_FASTFOODFLOOR | 152 | P_GRASSDARK2 |
| 18 | STEEP_CLIFF | 63 | CAR | 108 | P_SKANKYFLOOR | 153 | P_GRASSDIRTMIX |
| 19 | FLOWERBED | 64 | CAR_PANEL | 109 | P_MOUNTAIN | 154 | P_RIVERBEDSTONE |
| 20 | MEADOW | 65 | CAR_MOVINGCOMPONENT | 110 | P_MARSH | 155 | P_RIVERBEDSHALLOW |
| 21 | WASTEGROUND | 66 | TRANSPARENT_CLOTH | 111 | P_BUSHY | 156 | P_RIVERBEDWEEDS |
| 22 | WOODLANDGROUND | 67 | RUBBER | 112 | P_BUSHYMIX | 157 | P_SEAWEED |
| 23 | VEGETATION | 68 | PLASTIC | 113 | P_BUSHYDRY | 158 | DOOR |
| 24 | MUD_WET | 69 | TRANSPARENT_STONE | 114 | P_BUSHYMID | 159 | PLASTICBARRIER |
| 25 | MUD_DRY | 70 | WOOD_BENCH | 115 | P_GRASSWEEFLOWERS | 160 | PARKGRASS |
| 26 | DIRT | 71 | CARPET | 116 | P_GRASSDRYTALL | 161 | STAIRSSTONE |
| 27 | DIRTTRACK | 72 | FLOORBOARD | 117 | P_GRASSLUSHTALL | 162 | STAIRSMETAL |
| 28 | SAND_DEEP | 73 | STAIRSWOOD | 118 | P_GRASSGRNMIX | 163 | STAIRSCARPET |
| 29 | SAND_MEDIUM | 74 | P_SAND | 119 | P_GRASSBRNMIX | 164 | FLOORMETAL |
| 30 | SAND_COMPACT | 75 | P_SAND_DENSE | 120 | P_GRASSLOW | 165 | FLOORCONCRETE |
| 31 | SAND_ARID | 76 | P_SAND_ARID | 121 | P_GRASSROCKY | 166 | BIN_BAG |
| 32 | SAND_MORE | 77 | P_SAND_COMPACT | 122 | P_GRASSSMALLTREES | 167 | THIN_METAL_SHEET |
| 33 | SAND_BEACH | 78 | P_SAND_ROCKY | 123 | P_DIRTROCKY | 168 | METAL_BARREL |
| 34 | CONCRETE_BEACH | 79 | P_SANDBEACH | 124 | P_DIRTWEEDS | 169 | PLASTIC_CONE |
| 35 | ROCK_DRY | 80 | P_GRASS_SHORT | 125 | P_GRASSWEEDS | 170 | PLASTIC_DUMPSTER |
| 36 | ROCK_WET | 81 | P_GRASS_MEADOW | 126 | P_RIVEREDGE | 171 | METAL_DUMPSTER |
| 37 | ROCK_CLIFF | 82 | P_GRASS_DRY | 127 | P_POOLSIDE | 172 | WOOD_PICKET_FENCE |
| 38 | WATER_RIVERBED | 83 | P_WOODLAND | 128 | P_FORESTSTUMPS | 173 | WOOD_SLATTED_FENCE |
| 39 | WATER_SHALLOW | 84 | P_WOODDENSE | 129 | P_FORESTSTICKS | 174 | WOOD_RANCH_FENCE |
| 40 | CORNFIELD | 85 | P_ROADSIDE | 130 | P_FORRESTLEAVES | 175 | UNBREAKABLE_GLASS |
| 41 | HEDGE | 86 | P_ROADSIDEDES | 131 | P_DESERTROCKS | 176 | HAY_BALE |
| 42 | WOOD_CRATES | 87 | P_FLOWERBED | 132 | P_FORRESTDRY | 177 | GORE |
| 43 | WOOD_SOLID | 88 | P_WASTEGROUND | 133 | P_SPARSEFLOWERS | 178 | RAILTRACK |
| 44 | WOOD_THIN | 89 | P_CONCRETE | 134 | P_BUILDINGSITE | | |

**[O]** In the game's files, `surfinfo.dat` and `surfaud.dat` each list all 179 names exactly
once, in this numeric order. The names prefixed `P_` are the surfaces used by procedural plants
and objects.

## Behaviour

### Line reading (all three files) **[V]**

Lines are read with the engine's common text-line reader (see `formats/data-files.md`): at most
511 characters per read (a longer line is continued as the next "line"). Every byte below 0x20
(tabs, CR, LF) and every comma becomes a space; bytes 0x80 and above are kept. Leading spaces are
skipped. A line that is then empty, or that starts with the file's comment character, is skipped.

### Load order **[V]**

At start-up the engine loads, in this order: `DATA\SURFACE.DAT` (adhesion table),
`DATA\SURFINFO.DAT`, `DATA\SURFAUD.DAT`.

### surface.dat: adhesion table **[V]**

Comment character: `;`.

Each data line is one row of the lower triangle of the table. Row *r* (counting data lines from 0)
has a name word, then *r* + 1 values, for columns 0 to *r*. The name word is ignored: the row
number comes only from the line order. Reading a row:

1. Skip the first word (the name), up to the first space.
2. For each column *c* = 0 … *r*: skip spaces; if the next character is `-`, the value is **0**,
   otherwise read a float (a field that cannot be read, such as the end of the line, also gives 0);
   then skip to the next space or the end of the line.
3. Store the value at (*r*, *c*) **and** at (*c*, *r*).

The game's file gives these values (rows and columns in group order RUBBER, HARD, ROAD, LOOSE,
SAND, WET) **[O]**:

| | RUBBER | HARD | ROAD | LOOSE | SAND | WET |
|---|---|---|---|---|---|---|
| RUBBER | 6.0 | 3.6 | 4.5 | 3.2 | 3.0 | 2.8 |
| HARD | 3.6 | 2.0 | 3.0 | 3.5 | 4.0 | 2.0 |
| ROAD | 4.5 | 3.0 | 6.0 | 2.0 | 2.0 | 1.0 |
| LOOSE | 3.2 | 3.5 | 2.0 | 1.0 | 1.0 | 1.0 |
| SAND | 3.0 | 4.0 | 2.0 | 1.0 | 1.0 | 1.0 |
| WET | 2.8 | 2.0 | 1.0 | 1.0 | 1.0 | 0.5 |

There is no limit check on the row count: a seventh data line would write outside the table.

### surfinfo.dat: surface properties **[V]**

Comment character: `#`. Each data line has whitespace-separated columns, read in this order:

| Col | File header name | Read as | Meaning (from the file's own comments; the engine use is in other pages) |
|---|---|---|---|
| 1 | SURFACE NAME | word | Surface name → number (table above) |
| 2 | ADHESION_GROUP | word | `RUBBER`, `HARD`, `ROAD`, `LOOSE`, `SAND`, `WET` |
| 3 | TYRE_GRIP | float | Stored as value × 10, truncated toward zero, as a signed byte |
| 4 | WET_GRIP | float | Stored as value × 100, truncated toward zero, as a signed byte |
| 5 | SKIDMARK | word | `DEFAULT`, `SANDY`, `MUDDY` |
| 6 | FRICTION_EFFECT | word | `NONE`, `SPARKS` |
| 7 | SOFTLAND | int | Soft landing |
| 8 | SEE_THRO | int | See-through (the camera ignores it) |
| 9 | SHOOT_T | int | Shoot-through (bullets pass) |
| 10 | SAND | int | Is sand |
| 11 | WATER | int | Is water |
| 12 | S_WATER | int | Is shallow water |
| 13 | BEACH | int | Is beach |
| 14 | STEEP_SL | int | Is steep slope |
| 15 | GLASS | int | Is glass |
| 16 | STAIRS | int | Is stairs |
| 17 | SKATEABLE | int | Is skateable |
| 18 | PAVEMENT | int | Is pavement |
| 19 | ROUGHNESS | int | Roughness, 2 bits |
| 20 | FLAME | int | Flammability, 2 bits |
| 21 | SPARKS | int | Creates sparks |
| 22 | SPRINT | int | Cannot sprint on it |
| 23 | FOOTSTEPS | int | Leaves footsteps |
| 24 | FOOTDUST | int | Produces foot dust |
| 25 | CARDIRT | int | Makes cars dirtier |
| 26 | CARCLEAN | int | Makes cars cleaner |
| 27 | W_GRASS | int | Creates wheel grass |
| 28 | W_GRAVEL | int | Creates wheel gravel |
| 29 | W_MUD | int | Creates wheel mud |
| 30 | W_DUST | int | Creates wheel dust |
| 31 | W_SAND | int | Creates wheel sand |
| 32 | W_SPRAY | int | Creates wheel spray |
| 33 | PROC_PLANT | int | Creates procedural plants |
| 34 | PROC_OBJ | int | Creates procedural objects |
| 35 | CLIMBABLE | int | Can climb |
| 36 | BULLET_FX | word | `NONE`, `SPARKS`, `SAND`, `WOOD`, `DUST` |

For each line, in this order:

1. Find the entry by the name in column 1.
2. Adhesion group, skidmark, friction effect and bullet effect: compare the word with the listed
   values (exact, case-sensitive). **If the word matches none of them, the property keeps its
   previous value** (zero for a fresh table).
3. Tyre grip and wet grip: multiply by 10 and 100, truncate toward zero to an integer, keep its
   low 8 bits as a signed byte.
4. Integer columns: only the **lowest bit** is kept for one-bit flags, the **lowest 2 bits** for
   roughness and flammability. A value of 2 in a one-bit column therefore means "no".

**[O]** Each data line of the game's file has a 37th column, a copy of the surface name. The
loader reads only 36 columns and ignores the rest of the line.

**[O]** Values in the game's file: tyre grip is 1.0 for every surface (stored 10). Wet grip is
one of −0.25, −0.40, 0.00, 0.40, 0.50 (stored −25, −40, 0, 40, 50).

### surfaud.dat: audio families

`DATA\SURFAUD.DAT` sets the nine audio-family flags of each entry of this table. Its format is
specified in [audio-config.md](audio-config.md). It is read last and changes only those nine flags.

### Derived values the engine reads **[V]**

- **Tyre grip** of a surface = stored grip ÷ 10.0 (so 1.0 for the game's data).
- **Wet multiplier** of a surface = 1.0 + (stored wet grip ÷ 100.0) × *road wetness*, where road
  wetness is the weather system's current wetness (0 to 1; see the weather page, phase 5).
  Example: a surface with wet grip −0.25 at full wetness gives 0.75.
- **Adhesive limit** of a contact = the adhesion table entry for (group of the surface of the
  other side, group of the surface of this side). The table is symmetric, so the order does not
  change the value.

## Interactions

- [col.md](col.md): the material byte of collision spheres, boxes and triangles is the surface
  type number.
- Vehicle handling, tyres and skidmarks (phase 3): tyre grip, wet multiplier, adhesion group,
  skidmark type, wheel effect flags, "sand" (wheels sink).
- Ped movement (phase 3): stairs, steep slope, "cannot sprint", climbable, footsteps, foot dust.
- Weapons and effects: shoot-through, glass, bullet effect, friction effect, flammability.
- Camera: see-through.
- Procedural plants and objects (phase 5): the plant/object flags.
- Audio (footsteps, collisions, tyres): the nine audio flags.

## Fidelity notes

- An unknown surface name in either file silently overwrites entry 0 (`DEFAULT`).
- Grip values are kept only to 0.1 (tyre) and 0.01 (wet) steps, by truncation. The truncated
  integer keeps only its **low 8 bits** (no clamp): tyre grip 12.8 would wrap to −12.8. A value
  such as 0.29 can become 28 instead of 29 because of binary rounding: the file value is parsed to
  a single-precision float and multiplied in the FPU without rounding the product to float before
  the truncation. The game's own values are all exact after this (checked).
- In `surface.dat` only the line order counts, not the row names.
- Words in `surfinfo.dat` are compared case-sensitively; `sandy` is not `SANDY`.

## Open questions

- None for the file formats. The meaning of each flag in play is described by the pages that use
  it.
