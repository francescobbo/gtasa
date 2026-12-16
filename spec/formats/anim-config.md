# Animation configuration: groups, IDs and the start-up order

## Purpose

Game code does not play animations by name most of the time. It asks for "animation *N* of group
*G*": walk cycle of the current ped type, reload of the current weapon, door opening of the current
vehicle type. This page defines the **animation groups**: which animation package (block) each
group takes its animations from, which name fills each numbered slot, and the default play flags of
each slot. It also covers the data file `DATA\ANIMGRP.DAT`, which adds the ped walking styles, the
start-up order, and the layout of the cutscene archive `ANIM\CUTS.IMG`.

## Concepts

- **Animation block**: one loaded IFP package (see [ifp.md](ifp.md)).
- **Animation group** ("association group"): a numbered list of slots. Each slot names one
  animation of the group's block. A group has a name (`default`, `colt45`, `man`, …), a block name,
  a **model** used to prepare the animations, and a **first animation ID**.
- **Animation ID**: slot *i* of a group has ID *first ID* + *i*. Code asks for (group number,
  animation ID). Several groups use the same ID range: e.g. every gun group has IDs 224–227, so the
  same request "ID 224" picks a different animation depending on the group.
- **Group number**: the position of the group in the engine's group table: the 118 built-in groups
  are 0–117 (table at the end of this page), the groups of `ANIMGRP.DAT` follow from 118 in file
  order. Other data files name groups (`PEDS.IDE`, `WEAPON.DAT`, `MELEE.DAT`); their loaders find
  the number by exact, case-sensitive name compare (see [ped-config.md](ped-config.md),
  [weapon-config.md](weapon-config.md)).
- **Static association**: the prepared form of one slot: the animation, its ID, its group number,
  its default flags, and its sequences bound to the nodes of the group's model (binding: see
  [ifp.md](ifp.md#binding-sequences-to-bones-or-parts)). Playing an animation copies this.
- **Flags**: a 16-bit set of play options per slot (looping, partial body, movement and others).
  Their meaning is on [peds/animation.md](../peds/animation.md); this page gives their values.

## Data

### The group table **[V]**

There are at most **145** group definitions. Each has:

| Field | Type | Meaning |
|---|---|---|
| group name | text, ≤ 15 characters | Name used by data files and scripts. |
| block name | text, ≤ 15 characters | Name of the IFP block the animations come from. Several groups can share a block. |
| model | model ID or none | Model instanced to bind the sequences (7 for all groups but `door`, which has none). |
| slot count | integer | Number of slots. |
| slot names | text, ≤ 23 characters each | Animation name per slot; an empty name is an empty slot. |
| descriptors | list of (animation ID, flags) | Default flags per animation ID. The first descriptor's ID is the group's first animation ID. |

The 118 built-in definitions (numbers 0–117) are fixed in the engine. Their full contents are in
the *Appendix* below. They were read directly from the original executable's data; every name was
checked to exist in the named block of the game's files **[O]**.

### `DATA\ANIMGRP.DAT` **[V]**

A text file of group definitions. In the game it defines 21 groups: the ped walking styles `man`,
`shuffle`, `oldman`, `gang1`, `gang2`, `oldfatman`, `fatman`, `jogger`, `drunkman`, `blindman`,
`swat`, `woman`, `shopping`, `busywoman`, `sexywoman`, `pro`, `oldwoman`, `fatwoman`, `jogwoman`,
`oldfatwoman` (all from block `ped`) and `skate` (block `skate`), each with 6 animations. They get
group numbers 118–138.

Format:

```
# comment
<group name>, <block name>, <type>, <slot count>
    <animation name>
    ...
end
```

- Lines are read with the engine's common line reader: commas and control characters become
  spaces, leading spaces are skipped (see the data-files page). Empty lines and lines starting with
  `#` are ignored everywhere.
- The header line gives four words. The third (`walkcycle` in all lines) is **ignored**.
- Each following line gives one animation name (its first word). A line whose first word is exactly
  `end` (lower case) closes the group.

## Behaviour

### Start-up order **[V]**

1. The animation system is reset: no animations, no blocks, 118 group definitions (the built-in
   ones), an empty uncompressed cache of 50 entries (see [ifp.md](ifp.md#uncompressed-cache)).
2. `DATA\ANIMGRP.DAT` is read; its groups are appended.
3. Block `ped` is registered (empty).
4. Later, the IMG directories register every `.ifp` entry as a block (see
   [img-archive.md](img-archive.md)).
5. Later still (loading screen "Load animations"): `ANIM\PED.IFP` is loaded into block `ped`; the
   table of association groups is created, one per group definition; then *Creating the groups'
   associations* runs. At this point only groups whose block is `ped` can be prepared (17 built-in
   ones: `default`, `door`, `melee_1`, `pistlwhp`, the 7 `player*` groups on block `ped`,
   `stdcaramims`, `lowcaramims`, `stdbikeanims`, `convcaranims`, `stdtallcaramims`,
   `stdcarupright`), plus the 20 walking styles of `ANIMGRP.DAT`.
6. Each time the streaming system finishes loading an IFP block, *Creating the groups'
   associations* runs again; it prepares the groups whose block has just become available.

### Reading `ANIMGRP.DAT` **[V]**

The reader has two states, *outside* and *inside* a group.

- *Outside*: the line is split into group name, block name, type and count. A new definition is
  made in the first free entry from the current definition count on: names copied, model 7,
  descriptors = the descriptors of the built-in `default` group, *count* empty slots. The count of
  definitions goes up by one. State becomes *inside*.
- *Inside*: if the line yields a word, and the word is `end`, state becomes *outside*; otherwise the
  word fills the first empty slot of the current group.

Consequences:

- A file group's slot *i* has animation ID *i* (IDs 0 … count − 1, the same IDs as the walk-cycle
  slots of `default`) and the default flags of `default`'s ID *i*: 0x162, 0x162, 0x162, 0x2, 0x1c,
  0x40 for IDs 0–5. So the six names must be, in order, the equivalents of `walk_civi`,
  `run_civi`, `sprint_panic`, `idle_stance`, `roadcross`, `walk_start`.
- No checks: more names than the count write past the slot list, and group or block names longer
  than 15 characters overrun their fields **(original bug; the game's file has neither)**. More
  than 27 file groups overflow the 145-entry table.
- Fewer names than the count leave empty slots (ID −1, see below).
- Animation names longer than 23 characters overrun their slot **(original bug)**.
- An `end` line outside a group is read as a header line: a group is created from whatever the
  previous header left in the reader's buffers **(original bug; the game's file has none)**.
- A group still open at the end of the file is kept as it is.

### Creating the groups' associations **[V]**

For every group number *g* in order:

1. Find the **first** loaded-or-not block whose name equals the group's block name (case-insensitive).
   If there is none, skip the group.
2. Skip the group unless that block is loaded and the group has no associations yet.
3. If the group has a model, create a temporary instance of it and set up its animation nodes.
4. The group's first animation ID = the ID of its first descriptor.
5. For each slot *i*: if its name is empty, the slot gets ID −1 and no animation. Otherwise the
   animation with that name (hash compare) is found in the block and bound to the instance's nodes;
   the slot gets ID *first ID* + *i* and group number *g*.
6. For each descriptor *k* from 0 to slot count − 1: the slot whose ID equals descriptor *k*'s ID
   gets descriptor *k*'s flags (bitwise or, low 16 bits). The slot is found by ID, not by *k*: in `default` the
   descriptors for IDs 62–65 are stored in the order 64, 65, 62, 63, which changes nothing because
   lookup is by ID.
7. Destroy the temporary instance.

A name that is not in the block leaves the slot without an animation; the engine does not check
this **(original bug: the binding step then reads through a null animation)**. All names of the
game's data exist.

When a streamed block is unloaded, every group that uses it loses its associations (see
[ifp.md](ifp.md#blocks)); they are prepared again when the block is loaded again.

The block also remembers a "group number": the first **built-in** group (0–117) whose block name
equals its name, or 118 if none. The file groups are never found by this search.

### Map animation packages **[D]**

The 16 map packages in `GTA3.IMG` (`countryn`, `countn2`, `countrye`, `counxref`, `las`, `law`,
`law2`, `lawn`, `levelxre`, `sfe`, `sfs`, `sfse`, `sfw`, `vegase`, `vegasn`, `vegasw`) are not used
by any group. They animate map objects that the IDE files declare as animated, by animation name
(see the data-files page, to do).

### Cutscene container `ANIM\CUTS.IMG` **[V]**

`ANIM\CUTS.IMG` is a VER2 archive ([img-archive.md](img-archive.md) layout) that is **not** put
in an image slot. Its directory is read into a private table of at most **512** entries (more are
dropped with the message "Too many objects without modelinfo structures") when the first cutscene
is loaded. Entries are found by full name including extension, case-insensitively, first match;
the size used is the entry's size field at offset 4 (the offset-6 field is ignored here).

For each cutscene `<name>` (148 in the game, names of at most 7 characters) it holds three entries
**[O]**:

| Entry | Content |
|---|---|
| `<name>.cut` | Text: the cutscene description, in sections `info`, `model`, `text`, `uncompress`, `motion` … each closed by `end`. The format belongs to the cutscene page (phase 4). |
| `<name>.ifp` | The cutscene's animations, ANPK format (see [ifp.md](ifp.md)). Its block name is the cutscene name. |
| `<name>.dat` | Text: the camera splines (phase 4). |

The `uncompress` section of the `.cut` file lists animation names that must be loaded as floats:
the loader passes them as the "keep uncompressed" list of [ifp.md](ifp.md#old-format-one-animation-v).
The list has room for 8 names of at most 31 characters, including the empty name that ends it, so
7 names are safe **[D]**; the game's files list at most 5 (8 cutscenes have a non-empty list)
**[O]**. Then the cutscene's animations are bound to models through a private group, not one from the
table above **[V]**: for each animation *i* of the block, the `.cut` file's animation-name list is
searched (hash compare, the **last** matching entry wins); the model named at the same position of
its model-name list is instanced and the animation bound to it, with ID *first ID* + *i*.
Animations with no list entry or no such model are skipped, and the created associations are
packed without gaps. The `.cut` grammar itself belongs to the cutscene page (phase 4).

## Interactions

- [ifp.md](ifp.md): the packages, names and binding.
- [img-archive.md](img-archive.md): `.ifp` entries register blocks; `CUTS.IMG` layout.
- [ped-config.md](ped-config.md), [weapon-config.md](weapon-config.md): data files that refer to
  group names.
- Streaming (phase 2): loads blocks on request and triggers the group preparation.
- Animation playback ([peds/animation.md](../peds/animation.md)): uses (group, ID) requests, the slot flags and the bound nodes.
- Cutscenes (phase 4): the `.cut` and `.dat` formats.

## Fidelity notes

- Group numbers are positional. Built-in groups are 0–117 and the file's groups follow in file
  order; anything that stores group numbers (save games, scripts) depends on this order.
- Group names are compared case-sensitively by the data loaders, block and animation names
  case-insensitively.
- Several groups share a block: e.g. `colt45`, `colt_cop`, `colt45pro`, `sawnoff`, `sawnoffpro` all
  take their animations from block `colt45`; `sniper` and `rifle` use the very same names.
- The player's groups for the fat and muscular body shapes use blocks `fat` and `muscular`; other
  `player*` groups use block `ped`.
- Vehicle groups (88–117) have 40 slots, many of them empty; a request for an empty slot's ID
  finds a slot with ID −1 (its playback behaviour belongs to phase 3).

## Open questions

- How map packages are attached to animated map objects (data-files / IDE page).

## Appendix: built-in groups **[V]**

Read from the original executable's data. Model 7 is the model with ID 7 (a ped model, used only as
a skeleton to bind the sequences). For each group: the ID of each slot, the animation name (matched
case-insensitively in the block), and the slot's default flags (bitwise or of the descriptors with
that ID; 0 = no descriptor). Empty slots are listed by ID only.

#### 0 `default`

Block `ped`, model 7, 191 slots, first anim ID 0.

| ID | Animation | Flags |
|---|---|---|
| 0 | `Walk_civi` | 0x162 |
| 1 | `run_civi` | 0x162 |
| 2 | `sprint_panic` | 0x162 |
| 3 | `idle_stance` | 0x2 |
| 4 | `roadcross` | 0x1c |
| 5 | `walk_start` | 0x40 |
| 6 | `run_stop` | 0x44 |
| 7 | `run_stopR` | 0x44 |
| 8 | `idle_hbhb` | 0x12 |
| 9 | `idle_hbhb` | 0x12 |
| 10 | `idle_tired` | 0x16 |
| 11 | `idle_armed` | 0x12 |
| 12 | `idle_chat` | 0x12 |
| 13 | `idle_taxi` | 0x18 |
| 14 | `Swim_Tread` | 0x6 |
| 15 | `KO_shot_front` | 0x850 |
| 16 | `KO_shot_front` | 0x850 |
| 17 | `KO_shot_front` | 0x850 |
| 18 | `KO_shot_front` | 0x850 |
| 19 | `KO_shot_face` | 0x50 |
| 20 | `KO_shot_stom` | 0x50 |
| 21 | `gas_cwr` | 0x56 |
| 22 | `KD_left` | 0x10 |
| 23 | `KD_right` | 0x10 |
| 24 | `KO_skid_front` | 0x10 |
| 25 | `KO_spin_R` | 0x10 |
| 26 | `KO_skid_back` | 0x810 |
| 27 | `KO_spin_L` | 0x10 |
| 28 | `SHOT_partial` | 0x418 |
| 29 | `SHOT_leftP` | 0x418 |
| 30 | `Shot_partial_B` | 0x418 |
| 31 | `SHOT_rightP` | 0x418 |
| 32 | `HIT_front` | 0x58 |
| 33 | `HIT_L` | 0x18 |
| 34 | `HIT_back` | 0x58 |
| 35 | `HIT_R` | 0x18 |
| 36 | `FLOOR_hit` | 0x14 |
| 37 | `HIT_walk` | 0x58 |
| 38 | `HIT_wall` | 0x58 |
| 39 | `FLOOR_hit_f` | 0x814 |
| 40 | `HIT_behind` | 0x18 |
| 41 | `FightSH_FWD` | 0x172 |
| 42 | `FightSH_Left` | 0x1f2 |
| 43 | `FightSH_BWD` | 0x172 |
| 44 | `FightSH_Right` | 0x1f2 |
| 45 | `FightShF` | 0x58 |
| 46 | `FightShB` | 0x58 |
| 47 | `FIGHT2IDLE` | 0x58 |
| 48 | `bomber` | 0x18 |
| 49 | `Gun_stand` | 0x2 |
| 50 | `GunMove_FWD` | 0x162 |
| 51 | `GunMove_L` | 0x1e2 |
| 52 | `GunMove_BWD` | 0x162 |
| 53 | `GunMove_R` | 0x1e2 |
| 54 | `Gun_2_Idle` | 0x5c |
| 55 | `WEAPON_crouch` | 0x6 |
| 56 | `GunCrouchFwd` | 0x156 |
| 57 | `Crouch_Roll_L` | 0xd8 |
| 58 | `GunCrouchBwd` | 0x156 |
| 59 | `Crouch_Roll_R` | 0xd8 |
| 60 | `CAR_sit` | 0x4 |
| 61 | `CAR_Lsit` | 0x4 |
| 62 | `CAR_sit_weak` | 0x4 |
| 63 | `CAR_sit_pro` | 0x4 |
| 64 | `CAR_sitp` | 0x4 |
| 65 | `CAR_sitpLO` | 0x4 |
| 66 | `DRIVE_L` | 0x1014 |
| 67 | `Drive_R` | 0x1014 |
| 68 | `Drive_LO_l` | 0x1014 |
| 69 | `Drive_LO_R` | 0x1014 |
| 70 | `Drive_L_weak` | 0x1014 |
| 71 | `Drive_R_weak` | 0x1014 |
| 72 | `Drive_L_pro` | 0x1014 |
| 73 | `Drive_R_pro` | 0x1014 |
| 74 | `Driveby_L` | 0x1014 |
| 75 | `Driveby_R` | 0x1014 |
| 76 | `DrivebyL_L` | 0x1014 |
| 77 | `DrivebyL_R` | 0x1014 |
| 78 | `CAR_LB` | 0x1014 |
| 79 | `CAR_LB_weak` | 0x1014 |
| 80 | `CAR_LB_pro` | 0x1014 |
| 81 | `DRIVE_BOAT` | 0x1004 |
| 82 | `DRIVE_BOAT_L` | 0x1014 |
| 83 | `DRIVE_BOAT_R` | 0x1014 |
| 84 | `DRIVE_BOAT_back` | 0x1014 |
| 85 | `Drive_L_slow` | 0x1014 |
| 86 | `Drive_R_slow` | 0x1014 |
| 87 | `Drive_L_weak_slow` | 0x1014 |
| 88 | `Drive_R_weak_slow` | 0x1014 |
| 89 | `Drive_L_pro_slow` | 0x1014 |
| 90 | `Drive_R_pro_slow` | 0x1014 |
| 91 | `Drive_truck` | 0x4 |
| 92 | `Drive_truck_L` | 0x1014 |
| 93 | `Drive_truck_R` | 0x1014 |
| 94 | `Drive_truck_back` | 0x1014 |
| 95 | `Kart_drive` | 0x4 |
| 96 | `Kart_L` | 0x1014 |
| 97 | `Kart_R` | 0x1014 |
| 98 | `Kart_LB` | 0x1014 |
| 99 | `BIKE_pickupR` | 0x18 |
| 100 | `BIKE_pickupL` | 0x18 |
| 101 | `BIKE_pullupR` | 0x18 |
| 102 | `BIKE_pullupL` | 0x18 |
| 103 | `BIKE_elbowL` | 0x18 |
| 104 | `BIKE_elbowR` | 0x18 |
| 105 | `BIKE_fall_off` | 0x54 |
| 106 | `BIKE_fallR` | 0x54 |
| 107 | `car_hookertalk` | 0x12 |
| 108 | `CAR_crawloutRHS` | 0x18 |
| 109 | `CAR_crawloutRHS` | 0x18 |
| 110 | `CAR_rollout_LHS` | 0x8d4 |
| 111 | `CAR_rollout_RHS` | 0x8d4 |
| 112 | `Getup` | 0x58 |
| 113 | `Getup` | 0x58 |
| 114 | `Getup` | 0x58 |
| 115 | `Getup_front` | 0x858 |
| 116 | `JUMP_launch` | 0x58 |
| 117 | `JUMP_launch_R` | 0x58 |
| 118 | `JUMP_glide` | 0x14 |
| 119 | `JUMP_land` | 0x58 |
| 120 | `FALL_fall` | 0x16 |
| 121 | `FALL_glide` | 0x14 |
| 122 | `FALL_land` | 0x58 |
| 123 | `FALL_collapse` | 0x58 |
| 124 | `FALL_back` | 0x14 |
| 125 | `FALL_front` | 0x814 |
| 126 | `EV_step` | 0x58 |
| 127 | `EV_dive` | 0x850 |
| 128 | `CLIMB_jump` | 0x14 |
| 129 | `CLIMB_idle` | 0x16 |
| 130 | `CLIMB_Pull` | 0x14 |
| 131 | `CLIMB_Stand` | 0x14 |
| 132 | `CLIMB_Stand_finish` | 0x1c |
| 133 | `CLIMB_jump_B` | 0x14 |
| 134 | `CLIMB_jump2fall` | 0x1c |
| 135 | `XPRESSscratch` | 0x218 |
| 136 | `TURN_180` | 0x18 |
| 137 | `Turn_L` | 0x6 |
| 138 | `Turn_R` | 0x6 |
| 139 | `ARRESTgun` | 0x54 |
| 140 | `DROWN` | 0x10 |
| 141 | `DUCK_cower` | 0x14 |
| 142 | `handsup` | 0x50 |
| 143 | `handsCOWER` | 0x58 |
| 144 | `FUCKU` | 0x41c |
| 145 | `PHONE_in` | 0x418 |
| 146 | `PHONE_out` | 0x418 |
| 147 | `PHONE_talk` | 0x416 |
| 148 | `SEAT_down` | 0x1c |
| 149 | `SEAT_up` | 0x1c |
| 150 | `SEAT_idle` | 0x1e |
| 151 | `ATM` | 0x1c |
| 152 | `abseil` | 0x14 |
| 153 | `walk_doorpartial` | 0x1c |
| 154 | `facsurp` | 0x8416 |
| 155 | `facsurpm` | 0x8416 |
| 156 | `facurios` | 0x8416 |
| 157 | `facanger` | 0x8416 |
| 158 | `facanger` | 0x8416 |
| 159 | `facanger` | 0x8416 |
| 160 | `factalk` | 0x8416 |
| 161 | `facgum` | 0x8416 |
| 162 | `Tap_hand` | 0x1014 |
| 163 | `tap_handP` | 0x1014 |
| 164 | `Shove_Partial` | 0x1c |
| 165 | `flee_lkaround_01` | 0x1c |
| 166 | `endchat_01` | 0x1c |
| 167 | `endchat_02` | 0x1c |
| 168 | `endchat_03` | 0x1c |
| 169 | `Smoke_in_car` | 0x41c |
| 170 | `pass_Smoke_in_car` | 0x41c |
| 171 | `dam_arml_frmbk` | 0x18 |
| 172 | `dam_arml_frmft` | 0x18 |
| 173 | `dam_arml_frmlt` | 0x18 |
| 174 | `dam_armr_frmbk` | 0x18 |
| 175 | `dam_armr_frmft` | 0x18 |
| 176 | `dam_armr_frmrt` | 0x18 |
| 177 | `dam_legl_frmbk` | 0x18 |
| 178 | `dam_legl_frmft` | 0x18 |
| 179 | `dam_legl_frmlt` | 0x18 |
| 180 | `dam_legr_frmbk` | 0x18 |
| 181 | `dam_legr_frmft` | 0x18 |
| 182 | `dam_legr_frmrt` | 0x18 |
| 183 | `dam_stomach_frmbk` | 0x18 |
| 184 | `dam_stomach_frmft` | 0x18 |
| 185 | `dam_stomach_frmlt` | 0x18 |
| 186 | `dam_stomach_frmrt` | 0x18 |
| 187 | `CAR_Dead_LHS` | 0x14 |
| 188 | `CAR_Dead_RHS` | 0x14 |
| 189 | `Car_tune_radio` | 0x1c |
| 190 | `gang_gunstand` | 0x6 |

#### 1 `door`

Block `ped`, model none, 2 slots, first anim ID 192.

| ID | Animation | Flags |
|---|---|---|
| 192 | `DOOR_LHinge_O` | 0x8 |
| 193 | `DOOR_RHinge_O` | 0x8 |

#### 2 `bikes`

Block `bikes`, model 7, 12 slots, first anim ID 194.

| ID | Animation | Flags |
|---|---|---|
| 194 | `BIKEs_Ride` | 0x4 |
| 195 | `BIKEs_Still` | 0x1014 |
| 196 | `BIKEs_Left` | 0x1010 |
| 197 | `BIKEs_Right` | 0x1010 |
| 198 | `BIKEs_Back` | 0x1010 |
| 199 | `BIKEs_Fwd` | 0x1010 |
| 200 | `BIKEs_pushes` | 0x1016 |
| 201 | `BIKEs_hit` | 0x18 |
| 202 | `BIKEs_drivebyLHS` | 0x1014 |
| 203 | `BIKEs_drivebyRHS` | 0x1014 |
| 204 | `BIKEs_drivebyFT` | 0x1014 |
| 205 | `BIKEs_passenger` | 0x4 |

#### 3 `bikev`

Block `bikev`, model 7, 12 slots, first anim ID 194.

| ID | Animation | Flags |
|---|---|---|
| 194 | `BIKEv_Ride` | 0x4 |
| 195 | `BIKEv_Still` | 0x1014 |
| 196 | `BIKEv_Left` | 0x1010 |
| 197 | `BIKEv_Right` | 0x1010 |
| 198 | `BIKEv_Back` | 0x1010 |
| 199 | `BIKEv_Fwd` | 0x1010 |
| 200 | `BIKEv_pushes` | 0x1016 |
| 201 | `BIKEv_hit` | 0x18 |
| 202 | `BIKEv_drivebyLHS` | 0x1014 |
| 203 | `BIKEv_drivebyRHS` | 0x1014 |
| 204 | `BIKEv_drivebyFT` | 0x1014 |
| 205 | `BIKEv_passenger` | 0x4 |

#### 4 `bikeh`

Block `bikeh`, model 7, 12 slots, first anim ID 194.

| ID | Animation | Flags |
|---|---|---|
| 194 | `BIKEh_Ride` | 0x4 |
| 195 | `BIKEh_Still` | 0x1014 |
| 196 | `BIKEh_Left` | 0x1010 |
| 197 | `BIKEh_Right` | 0x1010 |
| 198 | `BIKEh_Back` | 0x1010 |
| 199 | `BIKEh_Fwd` | 0x1010 |
| 200 | `BIKEh_pushes` | 0x1016 |
| 201 | `BIKEh_hit` | 0x18 |
| 202 | `BIKEh_drivebyLHS` | 0x1014 |
| 203 | `BIKEh_drivebyRHS` | 0x1014 |
| 204 | `BIKEh_drivebyFT` | 0x1014 |
| 205 | `BIKEh_passenger` | 0x4 |

#### 5 `biked`

Block `biked`, model 7, 12 slots, first anim ID 194.

| ID | Animation | Flags |
|---|---|---|
| 194 | `BIKEd_Ride` | 0x4 |
| 195 | `BIKEd_Still` | 0x1014 |
| 196 | `BIKEd_Left` | 0x1010 |
| 197 | `BIKEd_Right` | 0x1010 |
| 198 | `BIKEd_Back` | 0x1010 |
| 199 | `BIKEd_Fwd` | 0x1010 |
| 200 | `BIKEd_pushes` | 0x1016 |
| 201 | `BIKEd_hit` | 0x18 |
| 202 | `BIKEd_drivebyLHS` | 0x1014 |
| 203 | `BIKEd_drivebyRHS` | 0x1014 |
| 204 | `BIKEd_drivebyFT` | 0x1014 |
| 205 | `BIKEd_passenger` | 0x4 |

#### 6 `wayfarer`

Block `wayfarer`, model 7, 12 slots, first anim ID 194.

| ID | Animation | Flags |
|---|---|---|
| 194 | `WF_Ride` | 0x4 |
| 195 | `WF_Still` | 0x1014 |
| 196 | `WF_Left` | 0x1010 |
| 197 | `WF_Right` | 0x1010 |
| 198 | `WF_Back` | 0x1010 |
| 199 | `WF_Fwd` | 0x1010 |
| 200 | `WF_pushes` | 0x1016 |
| 201 | `WF_hit` | 0x18 |
| 202 | `WF_drivebyLHS` | 0x1014 |
| 203 | `WF_drivebyRHS` | 0x1014 |
| 204 | `WF_drivebyFT` | 0x1014 |
| 205 | `WF_passenger` | 0x4 |

#### 7 `bmx`

Block `bmx`, model 7, 15 slots, first anim ID 194.

| ID | Animation | Flags |
|---|---|---|
| 194 | `BMX_Ride` | 0x4 |
| 195 | `BMX_still` | 0x1014 |
| 196 | `BMX_Left` | 0x1010 |
| 197 | `BMX_Right` | 0x1010 |
| 198 | `BMX_back` | 0x1010 |
| 199 | `BMX_fwd` | 0x1010 |
| 200 | `BMX_pushes` | 0x1016 |
| 201 | `BMX_still` | 0x18 |
| 202 | `BMX_driveby_LHS` | 0x1014 |
| 203 | `BMX_driveby_RHS` | 0x1014 |
| 204 | `BMX_drivebyFT` | 0x1014 |
| 205 | `BMX_Ride` | 0x4 |
| 206 | `BMX_bunnyhop` | 0x1018 |
| 207 | `BMX_pedal` | 0x1032 |
| 208 | `BMX_sprint` | 0x1032 |

#### 8 `mtb`

Block `mtb`, model 7, 15 slots, first anim ID 194.

| ID | Animation | Flags |
|---|---|---|
| 194 | `MTB_Ride` | 0x4 |
| 195 | `MTB_still` | 0x1014 |
| 196 | `MTB_Left` | 0x1010 |
| 197 | `MTB_Right` | 0x1010 |
| 198 | `MTB_back` | 0x1010 |
| 199 | `MTB_fwd` | 0x1010 |
| 200 | `MTB_pushes` | 0x1016 |
| 201 | `MTB_still` | 0x18 |
| 202 | `MTB_driveby_LHS` | 0x1014 |
| 203 | `MTB_driveby_RHS` | 0x1014 |
| 204 | `MTB_drivebyFT` | 0x1014 |
| 205 | `MTB_Ride` | 0x4 |
| 206 | `MTB_bunnyhop` | 0x1018 |
| 207 | `MTB_pedal` | 0x1032 |
| 208 | `MTB_sprint` | 0x1032 |

#### 9 `choppa`

Block `choppa`, model 7, 15 slots, first anim ID 194.

| ID | Animation | Flags |
|---|---|---|
| 194 | `CHOPPA_Ride` | 0x4 |
| 195 | `CHOPPA_still` | 0x1014 |
| 196 | `CHOPPA_Left` | 0x1010 |
| 197 | `CHOPPA_Right` | 0x1010 |
| 198 | `CHOPPA_back` | 0x1010 |
| 199 | `CHOPPA_fwd` | 0x1010 |
| 200 | `CHOPPA_pushes` | 0x1016 |
| 201 | `CHOPPA_still` | 0x18 |
| 202 | `CHOPPA_driveby_LHS` | 0x1014 |
| 203 | `CHOPPA_driveby_RHS` | 0x1014 |
| 204 | `CHOPPA_drivebyFT` | 0x1014 |
| 205 | `CHOPPA_Ride` | 0x4 |
| 206 | `CHOPPA_bunnyhop` | 0x1018 |
| 207 | `CHOPPA_pedal` | 0x1032 |
| 208 | `CHOPPA_sprint` | 0x1032 |

#### 10 `quad`

Block `quad`, model 7, 12 slots, first anim ID 194.

| ID | Animation | Flags |
|---|---|---|
| 194 | `QUAD_ride` | 0x4 |
| 195 | `QUAD_ride` | 0x1014 |
| 196 | `QUAD_Left` | 0x1010 |
| 197 | `QUAD_Right` | 0x1010 |
| 198 | `QUAD_back` | 0x1010 |
| 199 | `QUAD_FWD` | 0x1010 |
| 200 | `QUAD_reverse` | 0x1014 |
| 201 | `QUAD_ride` | 0x18 |
| 202 | `QUAD_driveby_LHS` | 0x1014 |
| 203 | `QUAD_driveby_RHS` | 0x1014 |
| 204 | `QUAD_driveby_FT` | 0x1014 |
| 205 | `QUAD_passenger` | 0x4 |

#### 11 `python`

Block `python`, model 7, 4 slots, first anim ID 224.

| ID | Animation | Flags |
|---|---|---|
| 224 | `python_fire` | 0x41c |
| 225 | `python_crouchfire` | 0x1c |
| 226 | `python_reload` | 0x41c |
| 227 | `python_crouchreload` | 0x1c |

#### 12 `pythonbad`

Block `python`, model 7, 4 slots, first anim ID 224.

| ID | Animation | Flags |
|---|---|---|
| 224 | `python_fire_poor` | 0x5c |
| 225 | `python_crouchfire` | 0x1c |
| 226 | `python_reload` | 0x41c |
| 227 | `python_crouchreload` | 0x1c |

#### 13 `colt45`

Block `colt45`, model 7, 4 slots, first anim ID 224.

| ID | Animation | Flags |
|---|---|---|
| 224 | `colt45_fire` | 0x41c |
| 225 | `colt45_crouchfire` | 0x1c |
| 226 | `colt45_reload` | 0x41c |
| 227 | `colt45_crouchreload` | 0x1c |

#### 14 `colt_cop`

Block `colt45`, model 7, 4 slots, first anim ID 224.

| ID | Animation | Flags |
|---|---|---|
| 224 | `colt45_fire_2hands` | 0x41c |
| 225 | `colt45_crouchfire` | 0x1c |
| 226 | `colt45_reload` | 0x41c |
| 227 | `colt45_crouchreload` | 0x1c |

#### 15 `colt45pro`

Block `colt45`, model 7, 4 slots, first anim ID 224.

| ID | Animation | Flags |
|---|---|---|
| 224 | `colt45_fire` | 0x41c |
| 225 | `2guns_crouchfire` | 0x1c |
| 226 | `colt45_reload` | 0x41c |
| 227 | `colt45_crouchreload` | 0x1c |

#### 16 `sawnoff`

Block `colt45`, model 7, 4 slots, first anim ID 224.

| ID | Animation | Flags |
|---|---|---|
| 224 | `colt45_fire` | 0x41c |
| 225 | `colt45_crouchfire` | 0x1c |
| 226 | `sawnoff_reload` | 0x41c |
| 227 | `colt45_crouchreload` | 0x1c |

#### 17 `sawnoffpro`

Block `colt45`, model 7, 4 slots, first anim ID 224.

| ID | Animation | Flags |
|---|---|---|
| 224 | `colt45_fire` | 0x41c |
| 225 | `2guns_crouchfire` | 0x1c |
| 226 | `sawnoff_reload` | 0x41c |
| 227 | `colt45_crouchreload` | 0x1c |

#### 18 `silenced`

Block `silenced`, model 7, 4 slots, first anim ID 224.

| ID | Animation | Flags |
|---|---|---|
| 224 | `Silence_fire` | 0x41c |
| 225 | `SilenceCrouchFire` | 0x1c |
| 226 | `Silence_reload` | 0x41c |
| 227 | `CrouchReload` | 0x1c |

#### 19 `shotgun`

Block `shotgun`, model 7, 2 slots, first anim ID 224.

| ID | Animation | Flags |
|---|---|---|
| 224 | `shotgun_fire` | 0x41c |
| 225 | `shotgun_crouchfire` | 0x1c |

#### 20 `shotgunbad`

Block `shotgun`, model 7, 2 slots, first anim ID 224.

| ID | Animation | Flags |
|---|---|---|
| 224 | `shotgun_fire_poor` | 0x5c |
| 225 | `shotgun_crouchfire` | 0x1c |

#### 21 `buddy`

Block `buddy`, model 7, 4 slots, first anim ID 224.

| ID | Animation | Flags |
|---|---|---|
| 224 | `buddy_fire` | 0x41c |
| 225 | `buddy_crouchfire` | 0x1c |
| 226 | `buddy_reload` | 0x41c |
| 227 | `buddy_crouchreload` | 0x1c |

#### 22 `buddybad`

Block `buddy`, model 7, 4 slots, first anim ID 224.

| ID | Animation | Flags |
|---|---|---|
| 224 | `buddy_fire_poor` | 0x5c |
| 225 | `buddy_crouchfire` | 0x1c |
| 226 | `buddy_reload` | 0x41c |
| 227 | `buddy_crouchreload` | 0x1c |

#### 23 `uzi`

Block `uzi`, model 7, 4 slots, first anim ID 224.

| ID | Animation | Flags |
|---|---|---|
| 224 | `UZI_fire` | 0x41c |
| 225 | `UZI_crouchfire` | 0x1c |
| 226 | `UZI_reload` | 0x41c |
| 227 | `UZI_crouchreload` | 0x1c |

#### 24 `uzibad`

Block `uzi`, model 7, 4 slots, first anim ID 224.

| ID | Animation | Flags |
|---|---|---|
| 224 | `UZI_fire_poor` | 0x1c |
| 225 | `UZI_crouchfire` | 0x1c |
| 226 | `UZI_reload` | 0x41c |
| 227 | `UZI_crouchreload` | 0x1c |

#### 25 `rifle`

Block `rifle`, model 7, 4 slots, first anim ID 224.

| ID | Animation | Flags |
|---|---|---|
| 224 | `RIFLE_fire` | 0x41c |
| 225 | `RIFLE_crouchfire` | 0x1c |
| 226 | `RIFLE_load` | 0x41c |
| 227 | `RIFLE_crouchload` | 0x1c |

#### 26 `riflebad`

Block `rifle`, model 7, 4 slots, first anim ID 224.

| ID | Animation | Flags |
|---|---|---|
| 224 | `RIFLE_fire_poor` | 0x1c |
| 225 | `RIFLE_crouchfire` | 0x1c |
| 226 | `RIFLE_load` | 0x41c |
| 227 | `RIFLE_crouchload` | 0x1c |

#### 27 `sniper`

Block `rifle`, model 7, 4 slots, first anim ID 224. Same names and flags as group 25 `rifle`.

#### 28 `grenade`

Block `grenade`, model 7, 3 slots, first anim ID 228.

| ID | Animation | Flags |
|---|---|---|
| 228 | `WEAPON_start_throw` | 0x1c |
| 229 | `WEAPON_throwu` | 0x1c |
| 230 | `WEAPON_throw` | 0x1c |

#### 29 `flame`

Block `flame`, model 7, 1 slots, first anim ID 224.

| ID | Animation | Flags |
|---|---|---|
| 224 | `FLAME_fire` | 0x41c |

#### 30 `rocket`

Block `rocket`, model 7, 1 slots, first anim ID 224.

| ID | Animation | Flags |
|---|---|---|
| 224 | `RocketFire` | 0x41c |

#### 31 `spraycan`

Block `spraycan`, model 7, 1 slots, first anim ID 224.

| ID | Animation | Flags |
|---|---|---|
| 224 | `spraycan_fire` | 0x41c |

#### 32 `goggles`

Block `goggles`, model 7, 1 slots, first anim ID 224.

| ID | Animation | Flags |
|---|---|---|
| 224 | `goggles_put_on` | 0x41c |

#### 33 `melee_1`

Block `ped`, model 7, 10 slots, first anim ID 214.

| ID | Animation | Flags |
|---|---|---|
| 214 | `FightA_1` | 0x58 |
| 215 | `FightA_2` | 0x58 |
| 216 | `FightA_3` | 0x58 |
| 217 | `FightA_G` | 0x18 |
| 218 | `FightA_M` | 0x418 |
| 219 | `HitA_1` | 0x58 |
| 220 | `HitA_2` | 0x58 |
| 221 | `HitA_3` | 0x58 |
| 222 | `FightA_Block` | 0x41c |
| 223 | `FIGHTIDLE` | 0x42 |

#### 34 `melee_2`

Block `fight_b`, model 7, 10 slots, first anim ID 214.

| ID | Animation | Flags |
|---|---|---|
| 214 | `FightB_1` | 0x58 |
| 215 | `FightB_2` | 0x58 |
| 216 | `FightB_3` | 0x58 |
| 217 | `FightB_G` | 0x18 |
| 218 | `FightB_M` | 0x418 |
| 219 | `HitB_1` | 0x58 |
| 220 | `HitB_2` | 0x58 |
| 221 | `HitB_3` | 0x58 |
| 222 | `FightB_Block` | 0x41c |
| 223 | `FightB_Idle` | 0x42 |

#### 35 `melee_3`

Block `fight_c`, model 7, 10 slots, first anim ID 214.

| ID | Animation | Flags |
|---|---|---|
| 214 | `FightC_1` | 0x58 |
| 215 | `FightC_2` | 0x58 |
| 216 | `FightC_3` | 0x58 |
| 217 | `FightC_G` | 0x18 |
| 218 | `FightC_M` | 0x58 |
| 219 | `HitC_1` | 0x58 |
| 220 | `HitC_2` | 0x58 |
| 221 | `HitC_3` | 0x58 |
| 222 | `FightC_Block` | 0x41c |
| 223 | `FightC_Idle` | 0x42 |

#### 36 `melee_4`

Block `fight_d`, model 7, 10 slots, first anim ID 214.

| ID | Animation | Flags |
|---|---|---|
| 214 | `FightD_1` | 0x58 |
| 215 | `FightD_2` | 0x58 |
| 216 | `FightD_3` | 0x58 |
| 217 | `FightD_G` | 0x18 |
| 218 | `FightD_M` | 0x418 |
| 219 | `HitD_1` | 0x58 |
| 220 | `HitD_2` | 0x58 |
| 221 | `HitD_3` | 0x58 |
| 222 | `FightD_Block` | 0x41c |
| 223 | `FightD_Idle` | 0x42 |

#### 37 `bbbat_1`

Block `baseball`, model 7, 10 slots, first anim ID 214.

| ID | Animation | Flags |
|---|---|---|
| 214 | `Bat_1` | 0x58 |
| 215 | `Bat_2` | 0x58 |
| 216 | `Bat_3` | 0x58 |
| 217 | `Bat_4` | 0x18 |
| 218 | `BAT_PART` | 0x418 |
| 219 | `Bat_Hit_1` | 0x58 |
| 220 | `Bat_Hit_2` | 0x58 |
| 221 | `Bat_Hit_3` | 0x58 |
| 222 | `Bat_Block` | 0x41c |
| 223 | `Bat_Idle` | 0x42 |

#### 38 `gclub_1`

Block `baseball`, model 7, 10 slots, first anim ID 214. Same names and flags as group 37 `bbbat_1`.

#### 39 `knife_1`

Block `knife`, model 7, 10 slots, first anim ID 214.

| ID | Animation | Flags |
|---|---|---|
| 214 | `knife_1` | 0x58 |
| 215 | `knife_2` | 0x58 |
| 216 | `knife_3` | 0x58 |
| 217 | `knife_G` | 0x18 |
| 218 | `knife_part` | 0x418 |
| 219 | `knife_hit_1` | 0x58 |
| 220 | `knife_hit_2` | 0x58 |
| 221 | `knife_hit_3` | 0x58 |
| 222 | `knife_block` | 0x41c |
| 223 | `WEAPON_knifeidle` | 0x42 |

#### 40 `sword_1`

Block `sword`, model 7, 10 slots, first anim ID 214.

| ID | Animation | Flags |
|---|---|---|
| 214 | `sword_1` | 0x58 |
| 215 | `sword_2` | 0x58 |
| 216 | `sword_3` | 0x58 |
| 217 | `sword_4` | 0x18 |
| 218 | `sword_part` | 0x418 |
| 219 | `sword_Hit_1` | 0x58 |
| 220 | `sword_Hit_2` | 0x58 |
| 221 | `sword_Hit_3` | 0x58 |
| 222 | `sword_block` | 0x41c |
| 223 | `sword_idle` | 0x42 |

#### 41 `dildo_1`

Block `dildo`, model 7, 10 slots, first anim ID 214.

| ID | Animation | Flags |
|---|---|---|
| 214 | `Dildo_1` | 0x58 |
| 215 | `Dildo_2` | 0x58 |
| 216 | `Dildo_3` | 0x58 |
| 217 | `Dildo_G` | 0x18 |
| 218 | `Dildo_1` | 0x418 |
| 219 | `Dildo_Hit_1` | 0x58 |
| 220 | `Dildo_Hit_2` | 0x58 |
| 221 | `Dildo_Hit_3` | 0x58 |
| 222 | `Dildo_block` | 0x41c |
| 223 | `Dildo_idle` | 0x42 |

#### 42 `flowers_1`

Block `flowers`, model 7, 8 slots, first anim ID 214.

| ID | Animation | Flags |
|---|---|---|
| 214 | `Flower_attack` | 0x58 |
| 215 | `Flower_attack` | 0x58 |
| 216 | `Flower_attack` | 0x58 |
| 217 | `Flower_attack` | 0x18 |
| 218 | `Flower_attack` | 0x418 |
| 219 | `Flower_hit` | 0x58 |
| 220 | `Flower_hit` | 0x58 |
| 221 | `Flower_hit` | 0x58 |

#### 43 `csaw_1`

Block `chainsaw`, model 7, 10 slots, first anim ID 214.

| ID | Animation | Flags |
|---|---|---|
| 214 | `CSaw_1` | 0x58 |
| 215 | `CSaw_2` | 0x58 |
| 216 | `CSaw_3` | 0x58 |
| 217 | `CSaw_G` | 0x18 |
| 218 | `CSaw_Part` | 0x418 |
| 219 | `CSaw_Hit_1` | 0x58 |
| 220 | `CSaw_Hit_2` | 0x58 |
| 221 | `CSaw_Hit_3` | 0x58 |
| 222 | `CSaw_Part` | 0x41c |
| 223 | `Idle_CSaw` | 0x42 |

#### 44 `kick_std`

Block `fight_e`, model 7, 7 slots, first anim ID 214.

| ID | Animation | Flags |
|---|---|---|
| 214 | `FIGHTkick` | 0x58 |
| 215 | `FIGHTkick_B` | 0x58 |
| 216 | `FIGHTkick` | 0x58 |
| 217 | `FIGHTkick` | 0x18 |
| 218 | `FIGHTkick` | 0x418 |
| 219 | `HIT_FightKick` | 0x58 |
| 220 | `Hit_FightKick_B` | 0x58 |

#### 45 `pistlwhp`

Block `ped`, model 7, 7 slots, first anim ID 214.

| ID | Animation | Flags |
|---|---|---|
| 214 | `GUN_BUTT` | 0x58 |
| 215 | `GUN_BUTT_crouch` | 0x58 |
| 216 | `GUN_BUTT` | 0x58 |
| 217 | `GUN_BUTT` | 0x18 |
| 218 | `GUN_BUTT` | 0x418 |
| 219 | `HIT_GUN_BUTT` | 0x58 |
| 220 | `HIT_GUN_BUTT` | 0x58 |

#### 46 `medic`

Block `medic`, model 7, 1 slots, first anim ID 260.

| ID | Animation | Flags |
|---|---|---|
| 260 | `CPR` | 0x18 |

#### 47 `beach`

Block `beach`, model 7, 5 slots, first anim ID 239.

| ID | Animation | Flags |
|---|---|---|
| 239 | `ParkSit_M_Loop` | 0x12 |
| 240 | `Lay_Bac_Loop` | 0x12 |
| 241 | `ParkSit_W_Loop` | 0x12 |
| 242 | `bather` | 0x12 |
| 243 | `SitnWait_loop_W` | 0x12 |

#### 48 `sunbathe`

Block `sunbathe`, model 7, 16 slots, first anim ID 244.

| ID | Animation | Flags |
|---|---|---|
| 244 | `ParkSit_M_in` | 0xd0 |
| 245 | `Lay_Bac_in` | 0xd0 |
| 246 | `ParkSit_W_in` | 0xd0 |
| 247 | `batherdown` | 0xd0 |
| 248 | `SitnWait_in_W` | 0xd0 |
| 249 | `ParkSit_M_out` | 0xd0 |
| 250 | `Lay_Bac_out` | 0xd0 |
| 251 | `ParkSit_W_out` | 0xd0 |
| 252 | `batherup` | 0xd0 |
| 253 | `SitnWait_out_W` | 0xd0 |
| 254 | `ParkSit_M_IdleA` | 0x10 |
| 255 | `ParkSit_M_IdleB` | 0x10 |
| 256 | `ParkSit_M_IdleC` | 0x10 |
| 257 | `ParkSit_W_IdleA` | 0x10 |
| 258 | `ParkSit_W_IdleB` | 0x10 |
| 259 | `ParkSit_W_IdleC` | 0x10 |

#### 49 `playidles`

Block `playidles`, model 7, 4 slots, first anim ID 261.

| ID | Animation | Flags |
|---|---|---|
| 261 | `stretch` | 0x1c |
| 262 | `time` | 0x1c |
| 263 | `shldr` | 0x1c |
| 264 | `strleg` | 0x1c |

#### 50 `riot`

Block `riot`, model 7, 7 slots, first anim ID 265.

| ID | Animation | Flags |
|---|---|---|
| 265 | `riot_angry` | 0x1a |
| 266 | `riot_angry_b` | 0x1a |
| 267 | `riot_chant` | 0x1a |
| 268 | `riot_punches` | 0x1a |
| 269 | `riot_shout` | 0x1a |
| 270 | `riot_challenge` | 0x18 |
| 271 | `riot_fuku` | 0x18 |

#### 51 `strip`

Block `strip`, model 7, 7 slots, first anim ID 272.

| ID | Animation | Flags |
|---|---|---|
| 272 | `strip_A` | 0x1a |
| 273 | `strip_B` | 0x1a |
| 274 | `strip_C` | 0x1a |
| 275 | `strip_D` | 0x1a |
| 276 | `strip_E` | 0x18 |
| 277 | `strip_F` | 0x1a |
| 278 | `strip_G` | 0x18 |

#### 52 `gangs`

Block `gangs`, model 7, 29 slots, first anim ID 279.

| ID | Animation | Flags |
|---|---|---|
| 279 | `prtial_gngtlkA` | 0x41c |
| 280 | `prtial_gngtlkB` | 0x41c |
| 281 | `prtial_gngtlkC` | 0x41c |
| 282 | `prtial_gngtlkD` | 0x41c |
| 283 | `prtial_gngtlkE` | 0x41c |
| 284 | `prtial_gngtlkF` | 0x41c |
| 285 | `prtial_gngtlkG` | 0x41c |
| 286 | `prtial_gngtlkH` | 0x41c |
| 287 | `dealer_deal` | 0x1c |
| 288 | `drugs_buy` | 0x1c |
| 289 | `hndshkaa` | 0x1c |
| 290 | `Hndshkba` | 0x1c |
| 291 | `Hndshkca` | 0x1c |
| 292 | `Hndshkcb` | 0x1c |
| 293 | `Hndshkda` | 0x1c |
| 294 | `Hndshkea` | 0x1c |
| 295 | `Hndshkfa` | 0x1c |
| 296 | `shake_cara` | 0x1c |
| 297 | `shake_carSH` | 0x1c |
| 298 | `shake_carK` | 0x1c |
| 299 | `drnkbr_prtl` | 0x41c |
| 300 | `smkcig_prtl` | 0x41c |
| 301 | `drnkbr_prtl_f` | 0x41c |
| 302 | `smkcig_prtl_f` | 0x41c |
| 303 | `leanIN` | 0x1c |
| 304 | `leanIDLE` | 0x1e |
| 305 | `leanOUT` | 0x1c |
| 306 | `Invite_yes` | 0x1c |
| 307 | `Invite_no` | 0x1c |

#### 53 `attractors`

Block `attractors`, model 7, 3 slots, first anim ID 308.

| ID | Animation | Flags |
|---|---|---|
| 308 | `Stepsit_in` | 0x1c |
| 309 | `Stepsit_out` | 0x1c |
| 310 | `Stepsit_loop` | 0x1e |

#### 54 `player`

Block `ped`, model 7, 6 slots, first anim ID 0.

| ID | Animation | Flags |
|---|---|---|
| 0 | `walk_player` | 0x162 |
| 1 | `run_player` | 0x162 |
| 2 | `SPRINT_civi` | 0x162 |
| 3 | `IDLE_STANCE` | 0x2 |
| 4 | `roadcross` | 0x1c |
| 5 | `walk_start` | 0x40 |

#### 55 `fat`

Block `fat`, model 7, 6 slots, first anim ID 0.

| ID | Animation | Flags |
|---|---|---|
| 0 | `fatwalk` | 0x162 |
| 1 | `fatrun` | 0x162 |
| 2 | `fatsprint` | 0x162 |
| 3 | `fatidle` | 0x2 |
| 4 | `fatidle` | 0x1c |
| 5 | `fatwalkstart` | 0x40 |

#### 56 `muscular`

Block `muscular`, model 7, 6 slots, first anim ID 0.

| ID | Animation | Flags |
|---|---|---|
| 0 | `musclewalk` | 0x162 |
| 1 | `musclerun` | 0x162 |
| 2 | `musclesprint` | 0x162 |
| 3 | `muscleidle` | 0x2 |
| 4 | `muscleidle` | 0x1c |
| 5 | `musclewalkstart` | 0x40 |

#### 57 `playerrocket`

Block `ped`, model 7, 6 slots, first anim ID 0.

| ID | Animation | Flags |
|---|---|---|
| 0 | `walk_rocket` | 0x162 |
| 1 | `run_rocket` | 0x162 |
| 2 | `run_rocket` | 0x162 |
| 3 | `idle_rocket` | 0x2 |
| 4 | `roadcross` | 0x1c |
| 5 | `walk_start_rocket` | 0x40 |

#### 58 `playerrocketf`

Block `fat`, model 7, 6 slots, first anim ID 0.

| ID | Animation | Flags |
|---|---|---|
| 0 | `fatwalk_rocket` | 0x162 |
| 1 | `fatrun_rocket` | 0x162 |
| 2 | `fatrun_rocket` | 0x162 |
| 3 | `fatidle_rocket` | 0x2 |
| 4 | `fatidle_rocket` | 0x1c |
| 5 | `fatwalkst_rocket` | 0x40 |

#### 59 `playerrocketm`

Block `muscular`, model 7, 6 slots, first anim ID 0.

| ID | Animation | Flags |
|---|---|---|
| 0 | `musclewalk_rocket` | 0x162 |
| 1 | `mscle_rckt_run` | 0x162 |
| 2 | `mscle_rckt_run` | 0x162 |
| 3 | `muscleidle_rocket` | 0x2 |
| 4 | `muscleidle_rocket` | 0x1c |
| 5 | `mscle_rckt_walkst` | 0x40 |

#### 60 `player2armed`

Block `ped`, model 7, 6 slots, first anim ID 0.

| ID | Animation | Flags |
|---|---|---|
| 0 | `walk_armed` | 0x162 |
| 1 | `run_armed` | 0x162 |
| 2 | `run_armed` | 0x162 |
| 3 | `idle_armed` | 0x2 |
| 4 | `roadcross` | 0x1c |
| 5 | `walk_start_armed` | 0x40 |

#### 61 `player2armedf`

Block `fat`, model 7, 6 slots, first anim ID 0.

| ID | Animation | Flags |
|---|---|---|
| 0 | `fatwalk_armed` | 0x162 |
| 1 | `fatrun_armed` | 0x162 |
| 2 | `fatrun_armed` | 0x162 |
| 3 | `fatidle_armed` | 0x2 |
| 4 | `fatidle_armed` | 0x1c |
| 5 | `fatwalkst_armed` | 0x40 |

#### 62 `player2armedm`

Block `muscular`, model 7, 6 slots, first anim ID 0.

| ID | Animation | Flags |
|---|---|---|
| 0 | `musclewalk_armed` | 0x162 |
| 1 | `musclerun_armed` | 0x162 |
| 2 | `musclerun_armed` | 0x162 |
| 3 | `muscleidle_armed` | 0x2 |
| 4 | `muscleidle_armed` | 0x1c |
| 5 | `msclewalkst_armed` | 0x40 |

#### 63 `playerBBBat`

Block `ped`, model 7, 6 slots, first anim ID 0.

| ID | Animation | Flags |
|---|---|---|
| 0 | `walk_player` | 0x162 |
| 1 | `run_player` | 0x162 |
| 2 | `run_player` | 0x162 |
| 3 | `IDLE_STANCE` | 0x2 |
| 4 | `roadcross` | 0x1c |
| 5 | `walk_start` | 0x40 |

#### 64 `playerBBBatf`

Block `fat`, model 7, 6 slots, first anim ID 0.

| ID | Animation | Flags |
|---|---|---|
| 0 | `fatwalk` | 0x162 |
| 1 | `fatrun` | 0x162 |
| 2 | `fatrun` | 0x162 |
| 3 | `fatidle` | 0x2 |
| 4 | `fatidle` | 0x1c |
| 5 | `fatwalkstart` | 0x40 |

#### 65 `playerBBBatm`

Block `muscular`, model 7, 6 slots, first anim ID 0.

| ID | Animation | Flags |
|---|---|---|
| 0 | `musclewalk` | 0x162 |
| 1 | `musclerun` | 0x162 |
| 2 | `musclerun` | 0x162 |
| 3 | `muscleidle` | 0x2 |
| 4 | `muscleidle` | 0x1c |
| 5 | `musclewalkstart` | 0x40 |

#### 66 `playercsaw`

Block `ped`, model 7, 6 slots, first anim ID 0.

| ID | Animation | Flags |
|---|---|---|
| 0 | `walk_csaw` | 0x162 |
| 1 | `run_csaw` | 0x162 |
| 2 | `run_csaw` | 0x162 |
| 3 | `IDLE_csaw` | 0x2 |
| 4 | `roadcross` | 0x1c |
| 5 | `walk_start_csaw` | 0x40 |

#### 67 `playercsawf`

Block `fat`, model 7, 6 slots, first anim ID 0.

| ID | Animation | Flags |
|---|---|---|
| 0 | `fatwalk_csaw` | 0x162 |
| 1 | `fatrun_csaw` | 0x162 |
| 2 | `fatrun_csaw` | 0x162 |
| 3 | `fatidle_csaw` | 0x2 |
| 4 | `fatidle_csaw` | 0x1c |
| 5 | `fatwalkstart_csaw` | 0x40 |

#### 68 `playercsawm`

Block `muscular`, model 7, 6 slots, first anim ID 0.

| ID | Animation | Flags |
|---|---|---|
| 0 | `musclewalk_csaw` | 0x162 |
| 1 | `mscle_run_csaw` | 0x162 |
| 2 | `mscle_run_csaw` | 0x162 |
| 3 | `muscleidle_csaw` | 0x2 |
| 4 | `muscleidle_csaw` | 0x1c |
| 5 | `msclewalkst_csaw` | 0x40 |

#### 69 `playersneak`

Block `ped`, model 7, 6 slots, first anim ID 0.

| ID | Animation | Flags |
|---|---|---|
| 0 | `player_sneak` | 0x162 |
| 1 | `run_player` | 0x162 |
| 2 | `SPRINT_civi` | 0x162 |
| 3 | `IDLE_STANCE` | 0x2 |
| 4 | `roadcross` | 0x1c |
| 5 | `player_sneak_walkstart` | 0x40 |

#### 70 `playerjetpack`

Block `ped`, model 7, 6 slots, first anim ID 0.

| ID | Animation | Flags |
|---|---|---|
| 0 | `walk_player` | 0x162 |
| 1 | `run_player` | 0x162 |
| 2 | `SPRINT_civi` | 0x162 |
| 3 | `Jetpack_Idle` | 0x2 |
| 4 | `roadcross` | 0x1c |
| 5 | `walk_start` | 0x40 |

#### 71 `swim`

Block `swim`, model 7, 6 slots, first anim ID 311.

| ID | Animation | Flags |
|---|---|---|
| 311 | `Swim_Breast` | 0x76 |
| 312 | `SWIM_crawl` | 0x76 |
| 313 | `Swim_Dive_Under` | 0x58 |
| 314 | `Swim_Under` | 0x54 |
| 315 | `Swim_Glide` | 0x16 |
| 316 | `Swim_jumpout` | 0x1c |

#### 72 `drivebys`

Block `drivebys`, model 7, 8 slots, first anim ID 231.

| ID | Animation | Flags |
|---|---|---|
| 231 | `Gang_DrivebyLHS` | 0x1c |
| 232 | `Gang_DrivebyTop_LHS` | 0x1c |
| 233 | `Gang_DrivebyLHS_Fwd` | 0x1c |
| 234 | `Gang_DrivebyLHS_Bwd` | 0x1c |
| 235 | `Gang_DrivebyRHS` | 0x1c |
| 236 | `Gang_DrivebyTop_RHS` | 0x1c |
| 237 | `Gang_DrivebyRHS_Fwd` | 0x1c |
| 238 | `Gang_DrivebyRHS_Bwd` | 0x1c |

#### 73 `bike_dbz`

Block `bike_dbz`, model 7, 4 slots, first anim ID 231.

| ID | Animation | Flags |
|---|---|---|
| 231 | `Pass_Driveby_LHS` | 0x1c |
| 232 | `Pass_Driveby_RHS` | 0x1c |
| 233 | `Pass_Driveby_FWD` | 0x1c |
| 234 | `Pass_Driveby_BWD` | 0x1c |

#### 74 `cop_dbz`

Block `cop_dvbyz`, model 7, 4 slots, first anim ID 231.

| ID | Animation | Flags |
|---|---|---|
| 231 | `COP_Dvby_L` | 0x1c |
| 232 | `COP_Dvby_R` | 0x1c |
| 233 | `COP_Dvby_FT` | 0x1c |
| 234 | `COP_Dvby_B` | 0x1c |

#### 75 `quad_dbz`

Block `quad_dbz`, model 7, 4 slots, first anim ID 231.

| ID | Animation | Flags |
|---|---|---|
| 231 | `Pass_Driveby_LHS` | 0x1c |
| 232 | `Pass_Driveby_RHS` | 0x1c |
| 233 | `Pass_Driveby_FWD` | 0x1c |
| 234 | `Pass_Driveby_BWD` | 0x1c |

#### 76 `fat_tired`

Block `fat`, model 7, 1 slots, first anim ID 10.

| ID | Animation | Flags |
|---|---|---|
| 10 | `idle_tired` | 0x16 |

#### 77 `handsignal`

Block `ghands`, model 7, 5 slots, first anim ID 320.

| ID | Animation | Flags |
|---|---|---|
| 320 | `gsign1` | 0x18 |
| 321 | `gsign2` | 0x18 |
| 322 | `gsign3` | 0x18 |
| 323 | `gsign4` | 0x18 |
| 324 | `gsign5` | 0x18 |

#### 78 `handsignalL`

Block `ghands`, model 7, 5 slots, first anim ID 320.

| ID | Animation | Flags |
|---|---|---|
| 320 | `gsign1LH` | 0x18 |
| 321 | `gsign2LH` | 0x18 |
| 322 | `gsign3LH` | 0x18 |
| 323 | `gsign4LH` | 0x18 |
| 324 | `gsign5LH` | 0x18 |

#### 79 `lhand`

Block `ghands`, model 7, 5 slots, first anim ID 320.

| ID | Animation | Flags |
|---|---|---|
| 320 | `lhgsign1` | 0x0 |
| 321 | `lhgsign2` | 0x0 |
| 322 | `lhgsign3` | 0x0 |
| 323 | `lhgsign4` | 0x0 |
| 324 | `lhgsign5` | 0x0 |

#### 80 `rhand`

Block `ghands`, model 7, 5 slots, first anim ID 320.

| ID | Animation | Flags |
|---|---|---|
| 320 | `rhgsign1` | 0x0 |
| 321 | `rhgsign2` | 0x0 |
| 322 | `rhgsign3` | 0x0 |
| 323 | `rhgsign4` | 0x0 |
| 324 | `rhgsign5` | 0x0 |

#### 81 `carry`

Block `carry`, model 7, 3 slots, first anim ID 317.

| ID | Animation | Flags |
|---|---|---|
| 317 | `liftup` | 0x1c |
| 318 | `crry_prtial` | 0x414 |
| 319 | `putdwn` | 0x1c |

#### 82 `carry05`

Block `carry`, model 7, 3 slots, first anim ID 317.

| ID | Animation | Flags |
|---|---|---|
| 317 | `liftup05` | 0x1c |
| 318 | `crry_prtial` | 0x414 |
| 319 | `putdwn05` | 0x1c |

#### 83 `carry105`

Block `carry`, model 7, 3 slots, first anim ID 317.

| ID | Animation | Flags |
|---|---|---|
| 317 | `liftup105` | 0x1c |
| 318 | `crry_prtial` | 0x414 |
| 319 | `putdwn105` | 0x1c |

#### 84 `int_house`

Block `int_house`, model 7, 10 slots, first anim ID 337.

| ID | Animation | Flags |
|---|---|---|
| 337 | `BED_In_L` | 0x1c |
| 338 | `BED_Loop_L` | 0x1e |
| 339 | `BED_Out_L` | 0x1c |
| 340 | `BED_In_R` | 0x1c |
| 341 | `BED_Loop_R` | 0x1e |
| 342 | `BED_Out_R` | 0x1c |
| 343 | `LOU_In` | 0x1c |
| 344 | `LOU_Out` | 0x1c |
| 345 | `LOU_Loop` | 0x1e |
| 346 | `wash_up` | 0x1e |

#### 85 `int_office`

Block `int_office`, model 7, 9 slots, first anim ID 328.

| ID | Animation | Flags |
|---|---|---|
| 328 | `OFF_Sit_In` | 0x1c |
| 329 | `OFF_Sit_2Idle_180` | 0x1c |
| 330 | `OFF_Sit_Idle_Loop` | 0x1e |
| 331 | `OFF_Sit_Type_Loop` | 0x1e |
| 332 | `OFF_Sit_Bored_Loop` | 0x1e |
| 333 | `OFF_Sit_Crash` | 0x1c |
| 334 | `OFF_Sit_Drink` | 0x1c |
| 335 | `OFF_Sit_Read` | 0x1c |
| 336 | `OFF_Sit_Watch` | 0x1c |

#### 86 `int_shop`

Block `int_shop`, model 7, 3 slots, first anim ID 325.

| ID | Animation | Flags |
|---|---|---|
| 325 | `shop_shelf` | 0x1c |
| 326 | `shop_pay` | 0x1c |
| 327 | `shop_cashier` | 0x1c |

#### 87 `stealth_kn`

Block `knife`, model 7, 4 slots, first anim ID 347.

| ID | Animation | Flags |
|---|---|---|
| 347 | `KILL_Partial` | 0x414 |
| 348 | `KILL_Knife_Player` | 0x18 |
| 349 | `KILL_Knife_Ped_Damage` | 0x18 |
| 350 | `KILL_Knife_Ped_Die` | 0x54 |

#### 88 `stdcaramims`

Block `ped`, model 7, 40 slots, first anim ID 351. Empty slots (ID −1, no animation): 363, 366, 377.

| ID | Animation | Flags |
|---|---|---|
| 351 | `CAR_align_LHS` | 0x18 |
| 352 | `CAR_align_RHS` | 0x18 |
| 353 | `CAR_alignHI_LHS` | 0x18 |
| 354 | `CAR_alignHI_RHS` | 0x18 |
| 355 | `CAR_open_LHS` | 0x18 |
| 356 | `CAR_open_RHS` | 0x18 |
| 357 | `CAR_open_LHS` | 0x18 |
| 358 | `CAR_open_RHS` | 0x18 |
| 359 | `CAR_getin_LHS` | 0x18 |
| 360 | `CAR_getin_RHS` | 0x18 |
| 361 | `CAR_getin_LHS` | 0x18 |
| 362 | `CAR_getin_RHS` | 0x18 |
| 364 | `CAR_pullout_LHS` | 0x18 |
| 365 | `CAR_pullout_RHS` | 0x18 |
| 367 | `CAR_closedoor_LHS` | 0x18 |
| 368 | `CAR_closedoor_RHS` | 0x18 |
| 369 | `CAR_closedoor_LHS` | 0x18 |
| 370 | `CAR_closedoor_RHS` | 0x18 |
| 371 | `CAR_shuffle_RHS` | 0x18 |
| 372 | `CAR_shuffle_RHS` | 0x18 |
| 373 | `CAR_getout_LHS` | 0x18 |
| 374 | `CAR_getout_RHS` | 0x18 |
| 375 | `CAR_getout_LHS` | 0x18 |
| 376 | `CAR_getout_RHS` | 0x18 |
| 378 | `CAR_jackedLHS` | 0x14 |
| 379 | `CAR_jackedRHS` | 0x14 |
| 380 | `CAR_close_LHS` | 0x18 |
| 381 | `CAR_close_RHS` | 0x18 |
| 382 | `CAR_close_LHS` | 0x18 |
| 383 | `CAR_close_RHS` | 0x18 |
| 384 | `CAR_rollout_LHS` | 0x8d4 |
| 385 | `CAR_rollout_RHS` | 0x8d4 |
| 386 | `CAR_rolldoor` | 0x18 |
| 387 | `CAR_fallout_LHS` | 0x14 |
| 388 | `CAR_fallout_RHS` | 0x14 |
| 389 | `CAR_doorlocked_LHS` | 0x18 |
| 390 | `CAR_doorlocked_RHS` | 0x18 |

#### 89 `lowcaramims`

Block `ped`, model 7, 40 slots, first anim ID 351. Empty slots (ID −1, no animation): 363, 366, 377.

| ID | Animation | Flags |
|---|---|---|
| 351 | `CAR_align_LHS` | 0x18 |
| 352 | `CAR_align_RHS` | 0x18 |
| 353 | `CAR_alignHI_LHS` | 0x18 |
| 354 | `CAR_alignHI_RHS` | 0x18 |
| 355 | `CAR_open_LHS` | 0x18 |
| 356 | `CAR_open_RHS` | 0x18 |
| 357 | `CAR_open_LHS` | 0x18 |
| 358 | `CAR_open_RHS` | 0x18 |
| 359 | `CAR_getinL_LHS` | 0x18 |
| 360 | `CAR_getinL_RHS` | 0x18 |
| 361 | `CAR_getinL_LHS` | 0x18 |
| 362 | `CAR_getinL_RHS` | 0x18 |
| 364 | `CAR_pulloutL_LHS` | 0x18 |
| 365 | `CAR_pulloutL_RHS` | 0x18 |
| 367 | `CAR_closedoorL_LHS` | 0x18 |
| 368 | `CAR_closedoorL_RHS` | 0x18 |
| 369 | `CAR_closedoorL_LHS` | 0x18 |
| 370 | `CAR_closedoorL_RHS` | 0x18 |
| 371 | `CAR_Lshuffle_RHS` | 0x18 |
| 372 | `CAR_Lshuffle_RHS` | 0x18 |
| 373 | `CAR_getoutL_LHS` | 0x18 |
| 374 | `CAR_getoutL_RHS` | 0x18 |
| 375 | `CAR_getoutL_LHS` | 0x18 |
| 376 | `CAR_getoutL_RHS` | 0x18 |
| 378 | `CAR_LjackedLHS` | 0x14 |
| 379 | `CAR_LjackedRHS` | 0x14 |
| 380 | `CAR_close_LHS` | 0x18 |
| 381 | `CAR_close_RHS` | 0x18 |
| 382 | `CAR_close_LHS` | 0x18 |
| 383 | `CAR_close_RHS` | 0x18 |
| 384 | `CAR_rollout_LHS` | 0x8d4 |
| 385 | `CAR_rollout_RHS` | 0x8d4 |
| 386 | `CAR_rolldoorLO` | 0x18 |
| 387 | `CAR_fallout_LHS` | 0x14 |
| 388 | `CAR_fallout_RHS` | 0x14 |
| 389 | `CAR_doorlocked_LHS` | 0x18 |
| 390 | `CAR_doorlocked_RHS` | 0x18 |

#### 90 `trkcaranims`

Block `truck`, model 7, 40 slots, first anim ID 351. Empty slots (ID −1, no animation): 363, 366, 377, 384, 385, 386, 387, 388, 389, 390.

| ID | Animation | Flags |
|---|---|---|
| 351 | `TRUCK_ALIGN_LHS` | 0x18 |
| 352 | `TRUCK_ALIGN_RHS` | 0x18 |
| 353 | `TRUCK_ALIGN_LHS` | 0x18 |
| 354 | `TRUCK_ALIGN_LHS` | 0x18 |
| 355 | `TRUCK_open_LHS` | 0x18 |
| 356 | `TRUCK_open_RHS` | 0x18 |
| 357 | `TRUCK_open_LHS` | 0x18 |
| 358 | `TRUCK_open_RHS` | 0x18 |
| 359 | `TRUCK_getin_LHS` | 0x18 |
| 360 | `TRUCK_getin_RHS` | 0x18 |
| 361 | `TRUCK_getin_LHS` | 0x18 |
| 362 | `TRUCK_getin_RHS` | 0x18 |
| 364 | `TRUCK_pullout_LHS` | 0x18 |
| 365 | `TRUCK_pullout_RHS` | 0x18 |
| 367 | `TRUCK_closedoor_LHS` | 0x18 |
| 368 | `TRUCK_closedoor_RHS` | 0x18 |
| 369 | `TRUCK_closedoor_LHS` | 0x18 |
| 370 | `TRUCK_closedoor_RHS` | 0x18 |
| 371 | `TRUCK_Shuffle` | 0x18 |
| 372 | `TRUCK_Shuffle` | 0x18 |
| 373 | `TRUCK_getout_LHS` | 0x18 |
| 374 | `TRUCK_getout_RHS` | 0x18 |
| 375 | `TRUCK_getout_LHS` | 0x18 |
| 376 | `TRUCK_getout_RHS` | 0x18 |
| 378 | `TRUCK_jackedLHS` | 0x14 |
| 379 | `TRUCK_jackedRHS` | 0x14 |
| 380 | `TRUCK_close_LHS` | 0x18 |
| 381 | `TRUCK_close_RHS` | 0x18 |
| 382 | `TRUCK_close_LHS` | 0x18 |
| 383 | `TRUCK_close_RHS` | 0x18 |

#### 91 `stdbikeanims`

Block `ped`, model 7, 40 slots, first anim ID 351. Empty slots (ID −1, no animation): 355, 356, 357, 358, 359, 360, 361, 362, 363, 367, 368, 369, 370, 371, 372, 373, 374, 375, 376, 377, 378, 379, 380, 381, 382, 383, 384, 385, 386, 389, 390.

| ID | Animation | Flags |
|---|---|---|
| 351 | `BIKE_pickupR` | 0x18 |
| 352 | `BIKE_pickupL` | 0x18 |
| 353 | `BIKE_pullupR` | 0x18 |
| 354 | `BIKE_pullupL` | 0x18 |
| 364 | `BIKE_elbowL` | 0x18 |
| 365 | `BIKE_elbowR` | 0x18 |
| 366 | `BIKE_elbowL` | 0x18 |
| 387 | `BIKE_fall_off` | 0x14 |
| 388 | `BIKE_fall_off` | 0x14 |

#### 92 `sportbikeanims`

Block `bikes`, model 7, 40 slots, first anim ID 351. Empty slots (ID −1, no animation): 351, 352, 353, 354, 355, 356, 357, 358, 364, 365, 366, 367, 368, 369, 370, 371, 372, 378, 379, 380, 381, 382, 383, 386, 387, 388, 389, 390.

| ID | Animation | Flags |
|---|---|---|
| 359 | `BIKEs_jumponR` | 0x18 |
| 360 | `BIKEs_jumponL` | 0x18 |
| 361 | `BIKEs_jumponR` | 0x18 |
| 362 | `BIKEs_jumponL` | 0x18 |
| 363 | `BIKEs_kick` | 0x18 |
| 373 | `BIKEs_getoffRHS` | 0x18 |
| 374 | `BIKEs_getoffLHS` | 0x18 |
| 375 | `BIKEs_getoffRHS` | 0x18 |
| 376 | `BIKEs_getoffLHS` | 0x18 |
| 377 | `BIKEs_getoffBACK` | 0x18 |
| 384 | `BIKEs_getoffBACK` | 0x8d8 |
| 385 | `BIKEs_getoffBACK` | 0x8d8 |

#### 93 `vespabikeanims`

Block `bikev`, model 7, 40 slots, first anim ID 351. Empty slots (ID −1, no animation): 351, 352, 353, 354, 355, 356, 357, 358, 364, 365, 366, 367, 368, 369, 370, 371, 372, 378, 379, 380, 381, 382, 383, 386, 387, 388, 389, 390.

| ID | Animation | Flags |
|---|---|---|
| 359 | `BIKEv_jumponR` | 0x18 |
| 360 | `BIKEv_jumponL` | 0x18 |
| 361 | `BIKEv_jumponR` | 0x18 |
| 362 | `BIKEv_jumponL` | 0x18 |
| 363 | `BIKEv_kick` | 0x18 |
| 373 | `BIKEv_getoffRHS` | 0x18 |
| 374 | `BIKEv_getoffLHS` | 0x18 |
| 375 | `BIKEv_getoffRHS` | 0x18 |
| 376 | `BIKEv_getoffLHS` | 0x18 |
| 377 | `BIKEv_getoffBACK` | 0x18 |
| 384 | `BIKEv_getoffBACK` | 0x8d8 |
| 385 | `BIKEv_getoffBACK` | 0x8d8 |

#### 94 `harleybikeanims`

Block `bikeh`, model 7, 40 slots, first anim ID 351. Empty slots (ID −1, no animation): 351, 352, 353, 354, 355, 356, 357, 358, 364, 365, 366, 367, 368, 369, 370, 371, 372, 378, 379, 380, 381, 382, 383, 386, 387, 388, 389, 390.

| ID | Animation | Flags |
|---|---|---|
| 359 | `Bikeh_jumponL` | 0x18 |
| 360 | `Bikeh_jumponR` | 0x18 |
| 361 | `Bikeh_jumponL` | 0x18 |
| 362 | `Bikeh_jumponR` | 0x18 |
| 363 | `Bikeh_kick` | 0x18 |
| 373 | `Bikeh_getoffRHS` | 0x18 |
| 374 | `Bikeh_getoffLHS` | 0x18 |
| 375 | `Bikeh_getoffRHS` | 0x18 |
| 376 | `Bikeh_getoffLHS` | 0x18 |
| 377 | `Bikeh_getoffBACK` | 0x18 |
| 384 | `Bikeh_getoffBACK` | 0x8d8 |
| 385 | `Bikeh_getoffBACK` | 0x8d8 |

#### 95 `dirtbikeanims`

Block `biked`, model 7, 40 slots, first anim ID 351. Empty slots (ID −1, no animation): 351, 352, 353, 354, 355, 356, 357, 358, 364, 365, 366, 367, 368, 369, 370, 371, 372, 378, 379, 380, 381, 382, 383, 386, 387, 388, 389, 390.

| ID | Animation | Flags |
|---|---|---|
| 359 | `Biked_jumponR` | 0x18 |
| 360 | `Biked_jumponL` | 0x18 |
| 361 | `Biked_jumponR` | 0x18 |
| 362 | `Biked_jumponL` | 0x18 |
| 363 | `Biked_kick` | 0x18 |
| 373 | `Biked_getoffRHS` | 0x18 |
| 374 | `Biked_getoffLHS` | 0x18 |
| 375 | `Biked_getoffRHS` | 0x18 |
| 376 | `Biked_getoffLHS` | 0x18 |
| 377 | `Biked_getoffBACK` | 0x18 |
| 384 | `Biked_getoffBACK` | 0x8d8 |
| 385 | `Biked_getoffBACK` | 0x8d8 |

#### 96 `wayfbikeanims`

Block `wayfarer`, model 7, 40 slots, first anim ID 351. Empty slots (ID −1, no animation): 351, 352, 353, 354, 355, 356, 357, 358, 364, 365, 366, 367, 368, 369, 370, 371, 372, 378, 379, 380, 381, 382, 383, 386, 387, 388, 389, 390.

| ID | Animation | Flags |
|---|---|---|
| 359 | `wf_jumponL` | 0x18 |
| 360 | `wf_jumponR` | 0x18 |
| 361 | `wf_jumponL` | 0x18 |
| 362 | `wf_jumponR` | 0x18 |
| 363 | `wf_kick` | 0x18 |
| 373 | `wf_getoffLHS` | 0x18 |
| 374 | `wf_getoffRHS` | 0x18 |
| 375 | `wf_getoffLHS` | 0x18 |
| 376 | `wf_getoffRHS` | 0x18 |
| 377 | `wf_getoffBACK` | 0x18 |
| 384 | `wf_getoffBACK` | 0x8d8 |
| 385 | `wf_getoffBACK` | 0x8d8 |

#### 97 `bmxbikeanims`

Block `bmx`, model 7, 40 slots, first anim ID 351. Empty slots (ID −1, no animation): 351, 352, 353, 354, 355, 356, 357, 358, 363, 364, 365, 366, 367, 368, 369, 370, 371, 372, 378, 379, 380, 381, 382, 383, 386, 387, 388, 389, 390.

| ID | Animation | Flags |
|---|---|---|
| 359 | `bmx_jumponL` | 0x18 |
| 360 | `bmx_jumponR` | 0x18 |
| 361 | `bmx_jumponL` | 0x18 |
| 362 | `bmx_jumponR` | 0x18 |
| 373 | `bmx_getoffLHS` | 0x18 |
| 374 | `bmx_getoffRHS` | 0x18 |
| 375 | `bmx_getoffLHS` | 0x18 |
| 376 | `bmx_getoffRHS` | 0x18 |
| 377 | `bmx_getoffBACK` | 0x18 |
| 384 | `bmx_getoffBACK` | 0x8d8 |
| 385 | `bmx_getoffBACK` | 0x8d8 |

#### 98 `mtbbikeanims`

Block `mtb`, model 7, 40 slots, first anim ID 351. Empty slots (ID −1, no animation): 351, 352, 353, 354, 355, 356, 357, 358, 363, 364, 365, 366, 367, 368, 369, 370, 371, 372, 378, 379, 380, 381, 382, 383, 386, 387, 388, 389, 390.

| ID | Animation | Flags |
|---|---|---|
| 359 | `mtb_jumponL` | 0x18 |
| 360 | `mtb_jumponR` | 0x18 |
| 361 | `mtb_jumponL` | 0x18 |
| 362 | `mtb_jumponR` | 0x18 |
| 373 | `mtb_getoffLHS` | 0x18 |
| 374 | `mtb_getoffRHS` | 0x18 |
| 375 | `mtb_getoffLHS` | 0x18 |
| 376 | `mtb_getoffRHS` | 0x18 |
| 377 | `mtb_getoffBACK` | 0x18 |
| 384 | `mtb_getoffBACK` | 0x8d8 |
| 385 | `mtb_getoffBACK` | 0x8d8 |

#### 99 `choppabikeanims`

Block `choppa`, model 7, 40 slots, first anim ID 351. Empty slots (ID −1, no animation): 351, 352, 353, 354, 355, 356, 357, 358, 363, 364, 365, 366, 367, 368, 369, 370, 371, 372, 378, 379, 380, 381, 382, 383, 386, 387, 388, 389, 390.

| ID | Animation | Flags |
|---|---|---|
| 359 | `choppa_jumponL` | 0x18 |
| 360 | `choppa_jumponR` | 0x18 |
| 361 | `choppa_jumponL` | 0x18 |
| 362 | `choppa_jumponR` | 0x18 |
| 373 | `choppa_getoffLHS` | 0x18 |
| 374 | `choppa_getoffRHS` | 0x18 |
| 375 | `choppa_getoffLHS` | 0x18 |
| 376 | `choppa_getoffRHS` | 0x18 |
| 377 | `choppa_getoffBACK` | 0x18 |
| 384 | `choppa_getoffBACK` | 0x8d8 |
| 385 | `choppa_getoffBACK` | 0x8d8 |

#### 100 `quadbikeanims`

Block `quad`, model 7, 40 slots, first anim ID 351. Empty slots (ID −1, no animation): 351, 352, 353, 354, 355, 356, 357, 358, 364, 365, 366, 367, 368, 369, 370, 371, 372, 378, 379, 380, 381, 382, 383, 386, 387, 388, 389, 390.

| ID | Animation | Flags |
|---|---|---|
| 359 | `quad_geton_LHS` | 0x18 |
| 360 | `quad_geton_RHS` | 0x18 |
| 361 | `quad_geton_LHS` | 0x18 |
| 362 | `quad_geton_RHS` | 0x18 |
| 363 | `quad_kick` | 0x18 |
| 373 | `quad_getoff_LHS` | 0x18 |
| 374 | `quad_getoff_RHS` | 0x18 |
| 375 | `quad_getoff_LHS` | 0x18 |
| 376 | `quad_getoff_RHS` | 0x18 |
| 377 | `quad_getoff_B` | 0x18 |
| 384 | `quad_getoff_B` | 0x8d8 |
| 385 | `quad_getoff_B` | 0x8d8 |

#### 101 `vancaranims`

Block `van`, model 7, 40 slots, first anim ID 351. Empty slots (ID −1, no animation): 351, 352, 353, 354, 355, 356, 359, 360, 363, 364, 365, 366, 367, 368, 371, 372, 373, 374, 377, 378, 379, 380, 381, 382, 383, 384, 385, 386, 387, 388, 389, 390.

| ID | Animation | Flags |
|---|---|---|
| 357 | `VAN_open_back_LHS` | 0x18 |
| 358 | `VAN_open_back_RHS` | 0x18 |
| 361 | `VAN_getin_back_LHS` | 0x18 |
| 362 | `VAN_getin_back_RHS` | 0x18 |
| 369 | `VAN_close_back_LHS` | 0x18 |
| 370 | `VAN_close_back_RHS` | 0x18 |
| 375 | `VAN_getout_back_LHS` | 0x18 |
| 376 | `VAN_getout_back_RHS` | 0x18 |

#### 102 `rustplaneanims`

Block `rustler`, model 7, 40 slots, first anim ID 351. Empty slots (ID −1, no animation): 352, 353, 354, 356, 357, 358, 360, 361, 362, 363, 364, 365, 366, 368, 369, 370, 371, 372, 374, 375, 376, 377, 378, 379, 380, 381, 382, 383, 384, 385, 387, 388, 389, 390.

| ID | Animation | Flags |
|---|---|---|
| 351 | `Plane_align_LHS` | 0x18 |
| 355 | `Plane_open` | 0x18 |
| 359 | `Plane_getin` | 0x18 |
| 367 | `Plane_close` | 0x18 |
| 373 | `Plane_getout` | 0x18 |
| 386 | `Plane_close` | 0x18 |

#### 103 `coachcaranims`

Block `coach`, model 7, 40 slots, first anim ID 351. Empty slots (ID −1, no animation): 351, 352, 353, 354, 363, 364, 365, 366, 367, 368, 369, 370, 371, 372, 377, 378, 379, 380, 381, 382, 383, 384, 385, 386, 387, 388, 389, 390.

| ID | Animation | Flags |
|---|---|---|
| 355 | `COACH_opnL` | 0x18 |
| 356 | `COACH_opnR` | 0x18 |
| 357 | `COACH_opnL` | 0x18 |
| 358 | `COACH_opnR` | 0x18 |
| 359 | `COACH_inL` | 0x18 |
| 360 | `COACH_inR` | 0x18 |
| 361 | `COACH_inL` | 0x18 |
| 362 | `COACH_inR` | 0x18 |
| 373 | `COACH_outL` | 0x18 |
| 374 | `COACH_outR` | 0x18 |
| 375 | `COACH_outL` | 0x18 |
| 376 | `COACH_outR` | 0x18 |

#### 104 `buscaranims`

Block `bus`, model 7, 40 slots, first anim ID 351. Empty slots (ID −1, no animation): 351, 352, 353, 354, 358, 362, 363, 366, 368, 370, 371, 372, 376, 377, 381, 383, 384, 385, 386, 387, 388, 389, 390.

| ID | Animation | Flags |
|---|---|---|
| 355 | `BUS_open` | 0x18 |
| 356 | `BUS_open_RHS` | 0x18 |
| 357 | `BUS_open` | 0x18 |
| 359 | `BUS_getin_LHS` | 0x18 |
| 360 | `BUS_getin_RHS` | 0x18 |
| 361 | `BUS_getin_LHS` | 0x18 |
| 364 | `BUS_pullout_LHS` | 0x18 |
| 365 | `BUS_pullout_LHS` | 0x18 |
| 367 | `BUS_close` | 0x18 |
| 369 | `BUS_close` | 0x18 |
| 373 | `BUS_getout_LHS` | 0x18 |
| 374 | `BUS_getout_RHS` | 0x18 |
| 375 | `BUS_getout_LHS` | 0x18 |
| 378 | `BUS_jacked_LHS` | 0x14 |
| 379 | `BUS_jacked_LHS` | 0x14 |
| 380 | `BUS_close` | 0x18 |
| 382 | `BUS_close` | 0x18 |

#### 105 `dozercaranims`

Block `dozer`, model 7, 40 slots, first anim ID 351. Empty slots (ID −1, no animation): 355, 356, 357, 358, 363, 366, 367, 368, 369, 370, 371, 372, 377, 380, 381, 382, 383, 384, 385, 386, 387, 388, 389, 390.

| ID | Animation | Flags |
|---|---|---|
| 351 | `DOZER_align_LHS` | 0x18 |
| 352 | `DOZER_align_RHS` | 0x18 |
| 353 | `DOZER_align_LHS` | 0x18 |
| 354 | `DOZER_align_LHS` | 0x18 |
| 359 | `DOZER_getin_LHS` | 0x18 |
| 360 | `DOZER_getin_RHS` | 0x18 |
| 361 | `DOZER_getin_LHS` | 0x18 |
| 362 | `DOZER_getin_RHS` | 0x18 |
| 364 | `DOZER_pullout_LHS` | 0x18 |
| 365 | `DOZER_pullout_RHS` | 0x18 |
| 373 | `DOZER_getout_LHS` | 0x18 |
| 374 | `DOZER_getout_RHS` | 0x18 |
| 375 | `DOZER_getout_LHS` | 0x18 |
| 376 | `DOZER_getout_RHS` | 0x18 |
| 378 | `DOZER_Jacked_LHS` | 0x14 |
| 379 | `DOZER_Jacked_RHS` | 0x14 |

#### 106 `kartcaranims`

Block `kart`, model 7, 40 slots, first anim ID 351. Empty slots (ID −1, no animation): 351, 352, 353, 354, 355, 356, 357, 358, 361, 362, 363, 364, 365, 366, 367, 368, 369, 370, 371, 372, 375, 376, 377, 378, 379, 380, 381, 382, 383, 384, 385, 386, 387, 388, 389, 390.

| ID | Animation | Flags |
|---|---|---|
| 359 | `KART_getin_LHS` | 0x18 |
| 360 | `KART_getin_RHS` | 0x18 |
| 373 | `KART_getout_LHS` | 0x18 |
| 374 | `KART_getout_RHS` | 0x18 |

#### 107 `convcaranims`

Block `ped`, model 7, 40 slots, first anim ID 351. Empty slots (ID −1, no animation): 363, 366, 377.

| ID | Animation | Flags |
|---|---|---|
| 351 | `CAR_align_LHS` | 0x18 |
| 352 | `CAR_align_RHS` | 0x18 |
| 353 | `CAR_alignHI_LHS` | 0x18 |
| 354 | `CAR_alignHI_RHS` | 0x18 |
| 355 | `CAR_open_LHS` | 0x18 |
| 356 | `CAR_open_RHS` | 0x18 |
| 357 | `CAR_open_LHS` | 0x18 |
| 358 | `CAR_open_RHS` | 0x18 |
| 359 | `CAR_jumpin_LHS` | 0x18 |
| 360 | `CAR_getin_RHS` | 0x18 |
| 361 | `CAR_jumpin_LHS` | 0x18 |
| 362 | `CAR_getin_RHS` | 0x18 |
| 364 | `CAR_pullout_LHS` | 0x18 |
| 365 | `CAR_pullout_RHS` | 0x18 |
| 367 | `CAR_closedoor_LHS` | 0x18 |
| 368 | `CAR_closedoor_RHS` | 0x18 |
| 369 | `CAR_closedoor_LHS` | 0x18 |
| 370 | `CAR_closedoor_RHS` | 0x18 |
| 371 | `CAR_shuffle_RHS` | 0x18 |
| 372 | `CAR_shuffle_RHS` | 0x18 |
| 373 | `CAR_getout_LHS` | 0x18 |
| 374 | `CAR_getout_RHS` | 0x18 |
| 375 | `CAR_getout_LHS` | 0x18 |
| 376 | `CAR_getout_RHS` | 0x18 |
| 378 | `CAR_jackedLHS` | 0x14 |
| 379 | `CAR_jackedRHS` | 0x14 |
| 380 | `CAR_close_LHS` | 0x18 |
| 381 | `CAR_close_RHS` | 0x18 |
| 382 | `CAR_close_LHS` | 0x18 |
| 383 | `CAR_close_RHS` | 0x18 |
| 384 | `CAR_rollout_LHS` | 0x8d4 |
| 385 | `CAR_rollout_RHS` | 0x8d4 |
| 386 | `CAR_rolldoor` | 0x18 |
| 387 | `CAR_fallout_LHS` | 0x14 |
| 388 | `CAR_fallout_RHS` | 0x14 |
| 389 | `CAR_doorlocked_LHS` | 0x18 |
| 390 | `CAR_doorlocked_RHS` | 0x18 |

#### 108 `mtrkcaranims`

Block `truck`, model 7, 40 slots, first anim ID 351. Same names and flags as group 90 `trkcaranims`.

#### 109 `traincarranims`

Block `coach`, model 7, 40 slots, first anim ID 351. Same names and flags as group 103 `coachcaranims`.

#### 110 `stdtallcaramims`

Block `ped`, model 7, 40 slots, first anim ID 351. Same names and flags as group 88 `stdcaramims`.

#### 111 `hovercaranims`

Block `vortex`, model 7, 40 slots, first anim ID 351. Empty slots (ID −1, no animation): 351, 352, 353, 354, 355, 356, 357, 358, 361, 362, 363, 364, 365, 366, 367, 368, 369, 370, 371, 372, 375, 376, 377, 378, 379, 380, 381, 382, 383, 384, 385, 386, 387, 388, 389, 390.

| ID | Animation | Flags |
|---|---|---|
| 359 | `CAR_jumpin_LHS` | 0x18 |
| 360 | `CAR_jumpin_RHS` | 0x18 |
| 373 | `vortex_getout_LHS` | 0x18 |
| 374 | `vortex_getout_RHS` | 0x18 |

#### 112 `tankcaranims`

Block `tank`, model 7, 40 slots, first anim ID 351. Empty slots (ID −1, no animation): 352, 353, 354, 356, 357, 358, 360, 361, 362, 363, 364, 365, 366, 368, 369, 370, 371, 372, 374, 375, 376, 377, 378, 379, 380, 381, 382, 383, 384, 385, 386, 387, 388, 390.

| ID | Animation | Flags |
|---|---|---|
| 351 | `TANK_align_LHS` | 0x18 |
| 355 | `TANK_open_LHS` | 0x18 |
| 359 | `TANK_getin_LHS` | 0x18 |
| 367 | `TANK_close_LHS` | 0x18 |
| 373 | `TANK_getout_LHS` | 0x18 |
| 389 | `TANK_doorlocked` | 0x18 |

#### 113 `bfinjcaramims`

Block `BF_injection`, model 7, 40 slots, first anim ID 351. Empty slots (ID −1, no animation): 351, 352, 353, 354, 355, 356, 357, 358, 361, 362, 363, 364, 365, 366, 367, 368, 369, 370, 371, 372, 375, 376, 377, 378, 379, 380, 381, 382, 383, 384, 385, 386, 387, 388, 389, 390.

| ID | Animation | Flags |
|---|---|---|
| 359 | `BF_getin_LHS` | 0x18 |
| 360 | `BF_getin_RHS` | 0x18 |
| 373 | `BF_getout_LHS` | 0x18 |
| 374 | `BF_getout_RHS` | 0x18 |

#### 114 `learplaneanims`

Block `shamal`, model 7, 40 slots, first anim ID 351. Empty slots (ID −1, no animation): 352, 353, 354, 356, 357, 358, 360, 361, 362, 363, 364, 365, 366, 367, 368, 369, 370, 371, 372, 374, 375, 376, 377, 378, 379, 380, 381, 382, 383, 384, 385, 386, 387, 388, 389, 390.

| ID | Animation | Flags |
|---|---|---|
| 351 | `SHAMAL_align` | 0x18 |
| 355 | `SHAMAL_open` | 0x18 |
| 359 | `SHAMAL_getin_LHS` | 0x18 |
| 373 | `SHAMAL_getout_LHS` | 0x18 |

#### 115 `harrplaneanims`

Block `rustler`, model 7, 40 slots, first anim ID 351. Empty slots (ID −1, no animation): 351, 352, 353, 354, 356, 357, 358, 360, 361, 362, 363, 364, 365, 366, 368, 369, 370, 371, 372, 374, 375, 376, 377, 378, 379, 380, 381, 382, 383, 384, 385, 387, 388, 389, 390.

| ID | Animation | Flags |
|---|---|---|
| 355 | `Plane_open` | 0x18 |
| 359 | `Plane_getin` | 0x18 |
| 367 | `Plane_close` | 0x18 |
| 373 | `Plane_getout` | 0x18 |
| 386 | `Plane_close` | 0x18 |

#### 116 `stdcarupright`

Block `ped`, model 7, 40 slots, first anim ID 351. Same names and flags as group 88 `stdcaramims`.

#### 117 `nvadaplaneanims`

Block `nevada`, model 7, 40 slots, first anim ID 351. Empty slots (ID −1, no animation): 351, 352, 353, 354, 355, 356, 357, 358, 360, 361, 362, 363, 364, 365, 366, 367, 368, 369, 370, 371, 372, 374, 375, 376, 377, 378, 379, 380, 381, 382, 383, 384, 385, 386, 387, 388, 389, 390.

| ID | Animation | Flags |
|---|---|---|
| 359 | `NEVADA_getin` | 0x18 |
| 373 | `NEVADA_getout` | 0x18 |
