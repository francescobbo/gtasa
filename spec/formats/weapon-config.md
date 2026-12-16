# Weapon data (`data/weapon.dat`)

## Purpose

`DATA\WEAPON.DAT` holds the static properties of every weapon type: how it fires, its ranges,
models, inventory slot, ammunition clip, damage, aiming animation group, the animation timing of
its fire loop, its behaviour flags and, for guns used by the player at different skill levels, one
set of values per skill level. A second kind of line gives per-animation-group aiming offsets and
reload sound timing. The engine reads the file once, at game start, into a fixed table of
**weapon records**. Everything that fires, aims or reloads a weapon reads these records.

## Concepts

- **Weapon type**: a number 0–48 that names a weapon (see *Weapon types* below). The file refers
  to weapons by name; the loader converts the name to the type.
- **Weapon record**: one set of weapon properties. There are **80 records**. Records 0–46 belong
  to the weapon types of the same number. Records 47–79 hold the extra skill levels of the eleven
  **skill weapons** (types 22–32).
- **Skill level**: 0 = poor, 1 = standard, 2 = pro, 3 = special (used only by the pistol, the
  police variant). Each skill level of a skill weapon has its own record. All other weapons have
  only one record, with skill level 1.
- **Fire type**: how the weapon delivers its effect: melee, instant hit (a ray), projectile, area
  effect (a cone or stream: flamethrower, spray can, extinguisher), camera, or use (an item).
- **Animation group**: a named set of animations (`colt45`, `rifle`, …). The fixed groups are
  defined by the engine; see [anim-config.md](anim-config.md). A weapon's group decides its
  holding, aiming and firing animations.
- **Aim-offset record**: per gun animation group, the aim point offsets and the reload sound
  times. There are 21, one for each animation group number 11–31.
- **Frame time**: animation times in the file are written in frames at **30 frames per second**.
  The loader converts them to seconds.

## Data: file layout

### Lines **[V]**

The file is text. It is read line by line with the common data-file line reader (see
[data-lists.md](data-lists.md)): at most 511 bytes per read (a longer line is split, and its rest is
read as the next line), every byte below 0x20 and every comma becomes a space (bytes 0x80 and
above are kept), and leading blanks are skipped. Then:

- An empty line, or a line whose first character is `#`, is a comment.
- The first character of each other line selects the line type:

| First byte | Line type |
|---|---|
| `0xA3` (the pound sign `£` in Latin-1) | Melee weapon line |
| `$` | Gun (and other non-melee weapon) line |
| `%` | Aim-offset line |
| anything else | The first word is read. If its first 13 characters are `ENDWEAPONDATA`, loading stops. Otherwise the line is ignored. |

The first word of a melee, gun or aim-offset line is the marker itself (it must be followed by a
blank). Columns are separated by blanks. Lines after `ENDWEAPONDATA` are never read.

The comment block at the top of the game's file describes columns `G, H` ("reload sample times")
that no line contains and the loader does not read. **[O]** Ignore them.

### Melee line (`£`), 12 columns **[V]**

| # | Column | Type | Meaning |
|---|---|---|---|
| 1 | marker | word | `£` |
| 2 | weapon name | word | Weapon type name (see *Weapon types*). |
| 3 | fire type | word | Fire type name (see *Fire types*). All melee lines use `MELEE`. |
| 4 | target range | float, metres | Distance at which the weapon can lock on to a target. |
| 5 | weapon range | float, metres | Reach of the weapon. |
| 6 | model 1 | integer | Model ID of the weapon object, or −1 for none. |
| 7 | model 2 | integer | Second model ID, or −1. |
| 8 | slot | integer | Ped inventory slot, 0–12. |
| 9 | base combo | word | Melee fighting style name (see *Melee base combos*). |
| 10 | number of combos | integer | Stored as one byte. |
| 11 | flags | hexadecimal | Flag word (see *Flags*). Written without `0x`. |
| 12 | stealth animation group | word | Animation group name, or `null`. |

A melee line always writes the record of its weapon type. It does **not** write the skill level,
clip, damage, offsets, accuracy, animation loop times or projectile values: those keep their
defaults.

### Gun line (`$`), 26 or 30 columns **[V]**

| # | Column | Type | Meaning | Conversion on load |
|---|---|---|---|---|
| 1 | marker | word | `$` | – |
| 2 | weapon name | word | Weapon type name. | to type number |
| 3 | fire type | word | Fire type name. | to fire type number |
| 4 | target range | float, metres | Lock-on distance. | – |
| 5 | weapon range | float, metres | Maximum range. | – |
| 6 | model 1 | integer | Weapon model ID, −1 = none. | – |
| 7 | model 2 | integer | Second model ID (the satchel charge names the detonator here), −1 = none. | – |
| 8 | slot | integer | Ped inventory slot, 0–12. | – |
| 9 | animation group | word | Animation group name, or `null`. | to group number |
| 10 | clip size | integer | Rounds per clip. | stored as 16-bit |
| 11 | damage | integer | Damage per hit. | stored as 16-bit |
| 12–14 | fire offset x, y, z | float, metres | From the weapon model's origin to the muzzle / launch point. | – |
| 15 | skill level | integer | 0–3, see *Record selection*. | – |
| 16 | required stat | integer | Stat value the player needs for this skill level (0–1000 range in the file, 999 / 5000 used as "never by normal progress"). | – |
| 17 | accuracy | float | Factor, the file uses 0.4–2.0. | – |
| 18 | move speed | float | Factor for movement while aiming, file uses 0.9–1.5. | – |
| 19 | loop start | integer, frames | Start of the fire animation loop. | × 1/30 → seconds |
| 20 | loop end | integer, frames | End of the fire loop. | × 1/30, then quantised (see below) |
| 21 | loop fire | integer, frames | Moment in the loop where the shot is fired. | × 1/30, nudged (see below) |
| 22–24 | loop 2 start, end, fire | integer, frames | The same for the second loop (used while crouching). | as 19–21 |
| 25 | breakout time | integer, frames | Time after which the fire animation can be left. | × 1/30 → seconds |
| 26 | flags | hexadecimal | Flag word (see *Flags*). | – |
| 27 | speed | float | Projectile / particle speed. Optional, default 0. | – |
| 28 | radius | float | Effect radius. Optional, default 0. | – |
| 29 | lifespan | float, milliseconds | Projectile / effect life. Optional, default 0. | – |
| 30 | spread | float | Effect spread. Optional, default 0. | – |

Columns 27–30 are present only for projectile and area-effect weapons (10 lines in the game's
file). If they are missing, they are **0**. Every other column must be present: the loader does not
check, and a missing column keeps the value that column had on an earlier line (or an undefined
value). **[V]**

The 1/30 factor is the single-precision value **0.033333335**: each frame count is multiplied by it
and the product rounded to single precision.

### Aim-offset line (`%`), 10 columns **[V]**

| # | Column | Type | Meaning |
|---|---|---|---|
| 1 | marker | word | `%` |
| 2 | animation group | word | Gun animation group name (exact, case-sensitive). |
| 3 | aim x | float | Horizontal aim-point offset, standing. |
| 4 | aim z | float | Vertical aim-point offset, standing. |
| 5 | duck x | float | Horizontal offset, crouching. |
| 6 | duck z | float | Vertical offset, crouching. |
| 7 | reload A | integer, ms | First reload sound time, standing. |
| 8 | reload B | integer, ms | Second reload sound time, standing. |
| 9 | crouch reload A | integer, ms | First reload sound time, crouching. |
| 10 | crouch reload B | integer, ms | Second reload sound time, crouching. |

The four times are stored as 16-bit values. The line writes aim-offset record number
*(animation group number − 11)*. Group numbers 11–31 are, in order: `python`, `pythonbad`, `colt45`,
`colt_cop`, `colt45pro`, `sawnoff`, `sawnoffpro`, `silenced`, `shotgun`, `shotgunbad`, `buddy`,
`buddybad`, `uzi`, `uzibad`, `rifle`, `riflebad`, `sniper`, `grenade`, `flame`, `rocket`,
`spraycan`. The game's file has exactly one line for each, in this order. **[O]**

**(original bug)** The group lookup is not checked. A name that is not an animation group gives the
group count (not a valid group) and the line writes outside the 21 records. A name of a group below
11 writes before the first record. An implementer should ignore such lines.

## Data: tables

### Weapon types **[V]**

Name lookup ignores case. **An unknown name gives type 0** (`UNARMED`): a misspelled line
overwrites the unarmed record. **(original behaviour)**

| Type | Name | Type | Name | Type | Name |
|---|---|---|---|---|---|
| 0 | `UNARMED` | 17 | `TEARGAS` | 34 | `SNIPERRIFLE` |
| 1 | `BRASSKNUCKLE` | 18 | `MOLOTOV` | 35 | `RLAUNCHER` |
| 2 | `GOLFCLUB` | 19 | `ROCKET` | 36 | `RLAUNCHER_HS` |
| 3 | `NIGHTSTICK` | 20 | `ROCKET_HS` | 37 | `FTHROWER` |
| 4 | `KNIFE` | 21 | `FREEFALL_BOMB` | 38 | `MINIGUN` |
| 5 | `BASEBALLBAT` | 22 | `PISTOL` | 39 | `SATCHEL_CHARGE` |
| 6 | `SHOVEL` | 23 | `PISTOL_SILENCED` | 40 | `DETONATOR` |
| 7 | `POOLCUE` | 24 | `DESERT_EAGLE` | 41 | `SPRAYCAN` |
| 8 | `KATANA` | 25 | `SHOTGUN` | 42 | `EXTINGUISHER` |
| 9 | `CHAINSAW` | 26 | `SAWNOFF` | 43 | `CAMERA` |
| 10 | `DILDO1` | 27 | `SPAS12` | 44 | `NIGHTVISION` |
| 11 | `DILDO2` | 28 | `MICRO_UZI` | 45 | `INFRARED` |
| 12 | `VIBE1` | 29 | `MP5` | 46 | `PARACHUTE` |
| 13 | `VIBE2` | 30 | `AK47` | 47 | (empty name, unused) |
| 14 | `FLOWERS` | 31 | `M4` | 48 | `ARMOUR` |
| 15 | `CANE` | 32 | `TEC9` | | |
| 16 | `GRENADE` | 33 | `COUNTRYRIFLE` | | |

Types 47 and 48 have no lines in the file. Their record numbers coincide with the poor-skill
records of `PISTOL` and `PISTOL_SILENCED` (see below).

### Fire types **[V]**

| Name | Number |
|---|---|
| `MELEE` | 0 |
| `INSTANT_HIT` | 1 |
| `PROJECTILE` | 2 |
| `AREA_EFFECT` | 3 |
| `CAMERA` | 4 |
| `USE` | 5 |
| anything else | 1 (instant hit) |

The compare is exact (case-sensitive).

### Melee base combos **[V]**

The base-combo column of a melee line names a fighting style. It is stored as a melee combo number,
an index into the combo table of [melee.dat](ped-config.md):

| Name | Combo number |
|---|---|
| `UNARMED` | 4 |
| `BBALLBAT` | 8 |
| `KNIFE` | 9 |
| `GOLFCLUB` | 10 |
| `SWORD` | 11 |
| `CHAINSAW` | 12 |
| `DILDO` | 13 |
| `FLOWERS` | 14 |
| anything else | 4 |

The compare is exact (case-sensitive).

### Flags

The flag word is written in hexadecimal. The names below come from the comment block of the game's
file, which numbers the hexadecimal digits from the right **[O]**. Bits that the engine is seen
to test with this meaning are marked; the use of the others belongs to the weapon pages.

| Bit value | Name (file comment) | Evidence |
|---|---|---|
| 0x1 | CANAIM | [O] |
| 0x2 | AIMWITHARM | [O] |
| 0x4 | 1STPERSON | [O] |
| 0x8 | ONLYFREEAIM | [O] |
| 0x10 | MOVEAIM | [O] |
| 0x20 | MOVEFIRE | [O] |
| 0x40, 0x80 | (no name; not used by the file) | [O] |
| 0x100 | THROW | [O] |
| 0x200 | HEAVY | [O] |
| 0x400 | CONTINUOUSFIRE | [O] |
| 0x800 | TWIN_PISTOL | [V] doubles the reload time (see below) |
| 0x1000 | RELOAD | [V] the weapon has a reload; selects the reload time rule |
| 0x2000 | CROUCHFIRE | [D] together with 0x1000, the crouching reload uses the crouch reload animation |
| 0x4000 | RELOAD2START | [O] |
| 0x8000 | LONG_RELOAD | [V] fixed 1000 ms reload time |
| 0x10000 | SLOWSDWN | [O] |
| 0x20000 | RANDSPEED | [O] |
| 0x40000 | EXPANDS (the file's name). The shot-radius growth tests bit 0x80000, not this bit, and no shipped record sets 0x80000: see [weapons/firing.md](../weapons/firing.md) | [O] / [V] |

Example: the standard-skill pistol has `3033` = CANAIM + AIMWITHARM + MOVEAIM + MOVEFIRE + RELOAD +
CROUCHFIRE; the pro pistol has `3833`, which adds TWIN_PISTOL (the pro skill level gives two
pistols).

## Behaviour

### Defaults before loading **[V]**

Before the file is read, all 80 records are reset to: fire type 0 (melee), target range 0, range 0,
model −1, model 2 −1, slot −1, flags 0, animation group 0, clip 0, damage 0, fire offset (0, 0, 0),
skill level 1, required stat 0, accuracy 1.0, move speed 1.0, all six loop times 0, breakout 0,
speed / radius / lifespan / spread 0, aim-offset record 0, melee base combo 4, number of combos 1.
All 21 aim-offset records are reset to zero.

A record that no line writes keeps these values. In the game's file, the skill-3 records of all skill
weapons except the pistol, and the poor/pro records of the country rifle and the sniper rifle (whose
lines are commented out), are such records.

### Record selection for a gun line **[V]**

1. Find the weapon type from the name.
2. If the type is a skill weapon (22–32, `PISTOL` to `TEC9`), the skill column selects the record:

   | Skill | Record |
   |---|---|
   | 0 (poor) | type + 25 (records 47–57) |
   | 1 (standard) | type (records 22–32) |
   | 2 (pro) | type + 36 (records 58–68) |
   | 3 (special) | type + 47 (records 69–79) |
   | other | **the record of the previous gun line**, and the raw skill value is stored in it. Before the first gun line this record number is undefined. (original bug; no line of the game has it) |

3. Otherwise the record is the type itself, and the skill level stored is **forced to 1**, whatever
   the column says.

The engine's later lookup "weapon record for (type, skill)" uses the same table: skill 0 → type +
25, 1 → type, 2 → type + 36, 3 → type + 47. **[V]** For any other skill value it returns record 47.
**[V]**

A melee line always uses record = type.

### Values written by a gun line **[V]**

All columns of the table above are stored in the selected record, with these conversions:

1. Each frame column (loop start/end/fire, loop 2 start/end/fire, breakout) is multiplied by
   0.033333335 (single precision).
2. **Fire-time nudge**: if the converted loop-fire time is exactly equal to the converted loop-start
   time, the loop-fire time becomes *loop start + 0.001*. The same for loop 2. (This keeps the shot
   from happening at the very first instant of the loop.)
3. The animation group column is applied (see *Animation group column*).
4. If the record's animation group (from the line or, if the line had `null`, the value already in
   the record) is 11–31, the record's aim-offset record is set to *group − 11*. Otherwise it is
   unchanged (default 0, the `python` aim-offset record).
5. **Loop-end quantisation**, first for loop 1, then for loop 2. Every step is rounded to single
   precision:
   1. *L* = end − start.
   2. *q* = *L* / 0.02 + 0.1.
   3. *q* = floor(*q*).
   4. *t* = *q* × 0.02 − 0.006 (two roundings: after the product and after the difference).
   5. end = start + *t*.

   The constants are the single-precision values 0.02 (0.0199999995529651641845703125),
   0.1 (0.100000001490116119384765625) and 0.006 (0.006000000104308128...). The effect: the loop
   length is cut to a whole number of 20 ms steps (rounding up only when within 2 ms of the next step)
   and then shortened by 6 ms, so that a fixed-step animation clock reliably reaches the loop end
   before passing it.

   Worked example, standard pistol (`6 15 6`): start = 6 × 0.033333335 = 0.20000002, end = 15 ×
   0.033333335 = 0.5, *L* = 0.29999998, *q* = floor(15.1) = 15, *t* = 0.3 − 0.006 = 0.294, final
   end = **0.494** s. Fire = start, so fire is nudged to **0.201** s.

The steps run in the order 1, 2, (fields stored), 3, 4, 5. Step 2 compares the converted values, before
quantisation; step 5 does not change start or fire.

### Animation group column **[V]**

For melee and gun lines: if the column's first 4 characters are `null`, nothing changes. Otherwise
the animation group with exactly this name (case-sensitive) is looked up among all animation groups
the engine knows at this point; if it exists, its number is stored in the record; if not, the record
keeps its previous group (default 0, the default ped group). No error is reported.

### Weapon model link **[V]**

The loader also tells each weapon model which weapon type it shows:

- for a melee line, if model 1 > 0;
- for a gun line, if model 1 > 0, the stored skill level is 1 (standard, or forced to 1 for
  non-skill weapons), and the type is not 40 (`DETONATOR`).

The model with ID *model 1* gets the weapon type. Poor, pro and special skill lines never set it.
The detonator is excluded because its model (364) is the second model of the satchel charge; the
satchel charge line comes first and its link stays. **(the exclusion is in the engine; the reason is
inferred)** The model must already be defined as a weapon model (see [ide.md](ide.md)).

### Reload time derived from the record **[V]**

The weapon system derives a reload time (in ms) from the flags and the aim-offset record:

1. If RELOAD (0x1000) is set: 2000 if TWIN_PISTOL (0x800) is also set, else 1000.
2. Else, if LONG_RELOAD (0x8000) is set: 1000.
3. Else take the aim-offset record's times in the order reload A, crouch reload A, reload B, crouch
   reload B; the first one for which *time + 100 > 400* gives *time + 100*. If none, 400.

This is the only place where this page's data is combined; the rest of the use is described on the
weapon pages (phase 3).

## Interactions

- **Animation groups**: the fixed groups and those of `animgrp.dat` must exist before this file is
  read ([anim-config.md](anim-config.md)).
- **Model definitions**: weapon models (IDE `weap` section, [ide.md](ide.md)) must be loaded first.
- **Melee combos**: base combo numbers index the combo table of `melee.dat` ([ped-config.md](ped-config.md)).
- **Consumers**: the weapon, aiming, projectile and fighting systems (phase 3, `peds/` and
  `vehicles/` weapon pages), the player's weapon skill stats (required stat column), the HUD
  (clip size).

## Fidelity notes

- A misspelled weapon name silently overwrites the `UNARMED` record.
- Only gun lines of types 22–32 use the skill column. A sniper rifle line with skill 2 still writes
  record 34 with skill 1.
- Lines are processed in file order; for skill weapons the order of the skill lines does not matter,
  but a bad skill value reuses the previous gun line's record.
- The loop-end quantisation uses 0.1 as the rounding margin, not 0.5: a loop of 14.95 steps becomes
  14 steps, not 15.
- All conversions are single precision; the 1/30 factor is 0.033333335, not an exact third.
- The fire-time nudge compares exact float equality after conversion.
- `ENDWEAPONDATA` must be present, or the loader reads to the end of the file (that is harmless).
- Missing optional columns 27–30 read as 0; any other missing column is undefined behaviour in the
  original.

## Open questions

- Exact meaning and use of most flag bits (CANAIM … EXPANDS): the names are the file's own; their
  effects are to be traced on the weapon pages.
- Units of speed, radius and spread (projectile and particle systems, phase 3/5).
- Whether the "number of combos" byte is used by the fighting system (phase 3).
