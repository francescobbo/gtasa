# Vehicle handling (`DATA\HANDLING.CFG`)

## Purpose

`HANDLING.CFG` holds the physical tuning of every vehicle: mass, centre of mass, grip, engine,
gears, brakes, suspension, damage, flags that change the physics, and extra tables for bikes,
boats and aircraft. It also defines the vehicle animation groups: which ped animations are used to
enter and leave each kind of vehicle, and when its doors move. The engine reads the file once at
start-up, converts the human units of the file into its internal units and computes some derived
values (top speeds, the gear table). Vehicle physics then reads only these converted records.

This page is the **parsing layer**: what each column is, how it is converted and what is derived on
load. What the physics does with the values is described in the vehicle pages (phase 3).

## Concepts

- **Handling ID**: a number 0–209. The engine has a built-in list of **210 handling names**, in a
  fixed order (table below). A line of the file is matched to an ID through this list. A vehicle
  model gets its handling ID from the handling name in its IDE line (see [ide.md](ide.md)).
- **Record types**: one car record per ID (all 210 vehicles, including bikes, boats and aircraft),
  plus extra records for bikes (13), aircraft (24) and boats (12), each kept in its own table and
  addressed by handling ID minus a fixed base.
- **Vehicle animation group**: a set of 30 entries that tell the ped code which of two ped
  animation groups to use for each enter/exit animation of a vehicle class, and the timing of
  the door movement. The car record of each vehicle names its animation group.
- **Internal units**: the engine keeps speeds and accelerations in units per physics step. The
  conversion factors are given exactly below; the meaning of the units is described on the physics
  pages.

## Data: file syntax **[V]**

The file is plain ASCII text with CRLF line ends. It is read line by line with the engine's general
text-line reader:

1. A line is read up to its end, at most **511 characters** (longer lines are split; no line of the
   game's file comes close: the longest has 215 characters).
2. Every byte below 0x20 (tab, CR and LF included) and every comma becomes a space.
3. Leading spaces are skipped. Trailing spaces stay.

Then the loader looks at the line:

- If it is exactly `;the end`, loading stops. **(original behaviour)** Because the CR and LF at the
  end of the line became spaces, the last line of the game's file (`;the end` + CRLF) does **not**
  compare equal; it is skipped as a comment and loading ends at the end of the file instead. The
  result is the same. Only a `;the end` without a line end (the last bytes of a file) would match.
- A line whose first character is `;` is a comment.
- The first character selects the record type: `!` bike, `$` aircraft ("flying"), `%` boat,
  `^` animation group. Any other line is a car line.
- The line is cut into tokens separated by spaces and tabs (runs of separators count as one).
  For `!`, `$`, `%` and `^` lines, token 0 is the marker itself; the data starts at token 1.
  For car lines, token 0 is the vehicle name.
- Extra tokens after the last known column are ignored. Missing columns leave the field as it was
  (see *Defaults*).

Numbers are converted with the C library functions: `atof` for real values (it reads the longest
valid prefix, so `0.1s` reads as 0.1, and gives 0 for text that is not a number) and `atoi` for
integers (`0.5` reads as 0). Values stored as one byte keep only the low 8 bits.

Counts in the game's file **[O]**: 210 car lines (every handling ID exactly once), 13 bike lines,
24 aircraft lines, 12 boat lines, 30 animation group lines. No empty lines.

### Name lookup **[V]**

The name token is compared with the 210 built-in names in table order. For each table name of
length *n*, the first *n* characters of the token are compared with it, case-sensitively. The
first table name that matches is the handling ID. So the token only has to **start with** a table
name: `BIKEXYZ` matches `BIKE`. No table name is a prefix of a later one, so the game's own names
always find themselves. A name that matches nothing gives the ID **210**, which is one past the
table (see *Fidelity notes*).

(The IDE loader uses a different, exact comparison of up to 14 characters; see [ide.md](ide.md).)

### The 210 handling names **[V]**

| IDs | Names |
|---|---|
| 0–9 | LANDSTAL BRAVURA BUFFALO LINERUN PEREN SENTINEL DUMPER FIRETRUK TRASH STRETCH |
| 10–19 | MANANA INFERNUS VOODOO PONY MULE CHEETAH AMBULAN MOONBEAM ESPERANT TAXI |
| 20–29 | WASHING BOBCAT MRWHOOP BFINJECT PREMIER ENFORCER SECURICA BANSHEE BUS RHINO |
| 30–39 | BARRACKS HOTKNIFE ARTICT1 PREVION COACH CABBIE STALLION RUMPO RCBANDIT ROMERO |
| 40–49 | PACKER MONSTER ADMIRAL TRAM AIRTRAIN ARTICT2 TURISMO FLATBED YANKEE GOLFCART |
| 50–59 | SOLAIR TOPFUN GLENDALE OCEANIC PATRIOT HERMES SABRE ZR350 WALTON REGINA |
| 60–69 | COMET BURRITO CAMPER BAGGAGE DOZER RANCHER FBIRANCH VIRGO GREENWOO HOTRING |
| 70–79 | SANDKING BLISTAC BOXVILLE BENSON MESA BLOODRA BLOODRB SUPERGT ELEGANT JOURNEY |
| 80–89 | PETROL RDTRAIN NEBULA MAJESTIC BUCCANEE CEMENT TOWTRUCK FORTUNE CADRONA FBITRUCK |
| 90–99 | WILLARD FORKLIFT TRACTOR COMBINE FELTZER REMINGTN SLAMVAN BLADE FREIGHT STREAK |
| 100–109 | VINCENT BULLET CLOVER SADLER RANGER HUSTLER INTRUDER PRIMO TAMPA SUNRISE |
| 110–119 | MERIT UTILITY YOSEMITE WINDSOR MTRUCK_A MTRUCK_B URANUS JESTER SULTAN STRATUM |
| 120–129 | ELEGY RCTIGER FLASH TAHOMA SAVANNA BANDITO FREIFLAT CSTREAK KART MOWER |
| 130–139 | DUNE SWEEPER BROADWAY TORNADO DFT30 HUNTLEY STAFFORD NEWSVAN TUG PETROTR |
| 140–149 | EMPEROR FLOAT EUROS HOTDOG CLUB ARTICT3 RCCAM POLICE_LA POLICE_SF POLICE_VG |
| 150–159 | POLRANGER PICADOR SWATVAN ALPHA PHOENIX BAGBOXA BAGBOXB STAIRS BOXBURG FARM_TR1 |
| 160–161 | UTIL_TR1 ROLLER |
| 162–174 (bikes) | BIKE MOPED DIRTBIKE FCR900 NRG500 HPV1000 BF400 WAYFARER QUADBIKE BMX CHOPPERB MTB FREEWAY |
| 175–186 (boats) | PREDATOR SPEEDER REEFER RIO SQUALO TROPIC COASTGRD DINGHY MARQUIS CUPBOAT LAUNCH SEAPLANE |
| 186–209 (aircraft) | SEAPLANE VORTEX RUSTLER BEAGLE CROPDUST STUNT SHAMAL HYDRA NEVADA AT400 ANDROM DODO SPARROW SEASPAR MAVERICK COASTMAV POLMAV HUNTER LEVIATHN CARGOBOB RAINDANC RCBARON RCGOBLIN RCRAIDER |

ID 186 (SEAPLANE) is the last boat and the first aircraft: it has both a boat and a flying record.

## Data: car lines **[V]**

36 columns. "Stored as" gives the type the value has after parsing. Conversions marked → are
applied after the whole line is read (see *Derived car values*).

| Col | Content (unit in the file) | Read as | Stored as / conversion |
|---|---|---|---|
| 0 | Handling name | name lookup | handling ID |
| 1 | Mass (kg) | atof | float; → inverse mass also stored |
| 2 | Turn mass (moment of inertia, kg·m²) | atof | float |
| 3 | Drag multiplier | atof | float |
| 4–6 | Centre of mass x, y, z (m, model space) | atof | 3 floats |
| 7 | Percent submerged (buoyancy; > 100 sinks) | atoi | unsigned byte; → buoyancy constant |
| 8 | Traction multiplier | atof | float |
| 9 | Traction loss | atof | float |
| 10 | Traction bias (front/rear share) | atof | float |
| 11 | Number of gears | atoi | unsigned byte |
| 12 | Maximum velocity (km/h) | atof | float; → internal speed, top speeds |
| 13 | Engine acceleration (m/s²) | atof | **× 0.4** (double), then float; → internal units |
| 14 | Engine inertia | atof | float |
| 15 | Drive type: `F` front, `R` rear, `4` four-wheel | first character | byte |
| 16 | Engine type: `P` petrol, `D` diesel, `E` electric | first character | byte |
| 17 | Brake deceleration (m/s²) | atof | float; → internal units |
| 18 | Brake bias (front share) | atof | float |
| 19 | ABS | atoi | true if not 0 |
| 20 | Steering lock (degrees) | atof | float, **kept in degrees** |
| 21 | Suspension force level | atof | float |
| 22 | Suspension damping level | atof | float |
| 23 | Suspension high-speed compression damping | atof | float |
| 24 | Suspension upper limit (m) | atof | float |
| 25 | Suspension lower limit (m) | atof | float |
| 26 | Suspension bias between front and rear | atof | float |
| 27 | Suspension anti-dive multiplier | atof | float |
| 28 | Seat offset distance (m, towards the car's centre) | atof | float |
| 29 | Collision damage multiplier | atof | float; → scaled by mass |
| 30 | Monetary value | atoi | 32-bit integer |
| 31 | Model flags | hexadecimal (`%x`) | 32-bit word (table below) |
| 32 | Handling flags | hexadecimal (`%x`) | 32-bit word (table below); a copy goes to the transmission |
| 33 | Front lights type (0 long, 1 small, 2 big, 3 tall) | atoi | byte |
| 34 | Rear lights type (same codes) | atoi | byte |
| 35 | Vehicle animation group (0–29) | atoi | byte |

The file's column comments list a column "E (not used)" between drag and centre of mass. It is
not present in the data lines: the centre of mass follows the drag directly. **[O]**

Ranges in the game's file **[O]**: gears 1, 3, 4 or 5; percent submerged 5–110; drive types
`F`, `R`, `4`; engine types `P`, `D`, `E`; lights 0–2 (front) and 0–3 (rear).

The hexadecimal words are parsed by the C runtime's `%x`: digits are accumulated in 32 bits, so a
value with more than 8 digits keeps its **low 32 bits**. **[D]** (behaviour of the same compiler's
runtime, tested) The game's file has one such value: the model flags of TORNADO are written
`400220000` and load as `0x00220000`. **(original data bug: the leading digit is lost)**

### Model flags (column 31) **[O]**

Hex digit 1 is the least significant. Names are the ones the file's own comment block gives; what
each flag does is described on the vehicle pages.

| Bit | Name | Bit | Name |
|---|---|---|---|
| 0x00000001 | IS_VAN | 0x00010000 | AXLE_F_NOTILT |
| 0x00000002 | IS_BUS | 0x00020000 | AXLE_F_SOLID |
| 0x00000004 | IS_LOW | 0x00040000 | AXLE_F_MCPHERSON |
| 0x00000008 | IS_BIG | 0x00080000 | AXLE_F_REVERSE |
| 0x00000010 | REVERSE_BONNET | 0x00100000 | AXLE_R_NOTILT |
| 0x00000020 | HANGING_BOOT | 0x00200000 | AXLE_R_SOLID |
| 0x00000040 | TAILGATE_BOOT | 0x00400000 | AXLE_R_MCPHERSON |
| 0x00000080 | NOSWING_BOOT | 0x00800000 | AXLE_R_REVERSE |
| 0x00000100 | NO_DOORS | 0x01000000 | IS_BIKE |
| 0x00000200 | TANDEM_SEATS | 0x02000000 | IS_HELI |
| 0x00000400 | SIT_IN_BOAT | 0x04000000 | IS_PLANE |
| 0x00000800 | CONVERTIBLE | 0x08000000 | IS_BOAT |
| 0x00001000 | NO_EXHAUST | 0x10000000 | BOUNCE_PANELS |
| 0x00002000 | DOUBLE_EXHAUST | 0x20000000 | DOUBLE_RWHEELS |
| 0x00004000 | NO1FPS_LOOK_BEHIND | 0x40000000 | FORCE_GROUND_CLEARANCE |
| 0x00008000 | FORCE_DOOR_CHECK | 0x80000000 | IS_HATCHBACK |

The digit order is confirmed by the data: every bike line has 0x01000000, every helicopter
0x02000000, every plane 0x04000000, every boat 0x08000000.

### Handling flags (column 32) **[O]**

| Bit | Name | Bit | Name |
|---|---|---|---|
| 0x00000001 | 1G_BOOST | 0x00010000 | HYDRAULIC_GEOM |
| 0x00000002 | 2G_BOOST | 0x00020000 | HYDRAULIC_INST |
| 0x00000004 | NPC_ANTI_ROLL | 0x00040000 | HYDRAULIC_NONE |
| 0x00000008 | NPC_NEUTRAL_HANDL | 0x00080000 | NOS_INST |
| 0x00000010 | NO_HANDBRAKE | 0x00100000 | OFFROAD_ABILITY |
| 0x00000020 | STEER_REARWHEELS | 0x00200000 | OFFROAD_ABILITY2 |
| 0x00000040 | HB_REARWHEEL_STEER | 0x00400000 | HALOGEN_LIGHTS |
| 0x00000080 | ALT_STEER_OPT | 0x00800000 | PROC_REARWHEEL_1ST |
| 0x00000100 | WHEEL_F_NARROW2 | 0x01000000 | USE_MAXSP_LIMIT |
| 0x00000200 | WHEEL_F_NARROW | 0x02000000 | LOW_RIDER |
| 0x00000400 | WHEEL_F_WIDE | 0x04000000 | STREET_RACER |
| 0x00000800 | WHEEL_F_WIDE2 | 0x08000000 | (no name; unused in the file) |
| 0x00001000 | WHEEL_R_NARROW2 | 0x10000000 | SWINGING_CHASSIS |
| 0x00002000 | WHEEL_R_NARROW | 0x20000000–0x80000000 | (no name; unused in the file) |
| 0x00004000 | WHEEL_R_WIDE | | |
| 0x00008000 | WHEEL_R_WIDE2 | | |

The loader itself reads one of these bits: USE_MAXSP_LIMIT (0x01000000) changes the derived top
speeds **[V]** (see below). In the game's file it is set for DUMPER, MONSTER, PETROL, TOWTRUCK,
FORKLIFT, TRACTOR, MTRUCK_A, MTRUCK_B, MOWER, DUNE, SWEEPER, RCCAM and SWATVAN. **[O]**

## Data: bike lines (`!`) **[V]**

17 tokens: marker, name, 15 values, all `atof` → float. The record is the bike record of the
handling ID minus **162**.

| Col | Content | Conversion |
|---|---|---|
| 1 | Handling name | name lookup |
| 2 | Lean forward: centre-of-mass shift | – |
| 3 | Lean forward: force | – |
| 4 | Lean back: centre-of-mass shift | – |
| 5 | Lean back: force | – |
| 6 | Maximum lean (degrees) | stored as **sin(angle)** |
| 7 | Lean angle at full animation (degrees) | stored in **radians** |
| 8 | Desired lean | – |
| 9 | Speed steer | – |
| 10 | Slip steer | – |
| 11 | Centre-of-mass z offset without a rider | – |
| 12 | Wheelie angle (degrees) | stored as **sin(angle)** |
| 13 | Stoppie angle (degrees) | stored as **sin(angle)** |
| 14 | Wheelie steer | – |
| 15 | Wheelie stability multiplier | – |
| 16 | Stoppie stability multiplier | – |

The angle conversions run once at the end of each bike line: the angle in degrees is multiplied
by π and divided by 180 in double precision, with π = **3.1415927410125732** (the single-precision
π), and the result is rounded to float. For columns 6, 12 and 13 the sine of that float is taken
and rounded to float again; column 7 keeps the radians.

The 13 bike lines of the game's file name IDs 162–174 (BIKE … FREEWAY, QUADBIKE included). **[O]**

## Data: aircraft lines (`$`) **[V]**

23 tokens: marker, name, 21 values, all `atof` → float, no conversion. The record is the flying
record of the handling ID minus **186**. The same record type serves planes and helicopters.

| Col | Content |
|---|---|
| 1 | Handling name |
| 2 | Thrust |
| 3 | Thrust fall-off |
| 4 | Yaw |
| 5 | Yaw stability |
| 6 | Side slip |
| 7 | Roll |
| 8 | Roll stability |
| 9 | Pitch |
| 10 | Pitch stability |
| 11 | Form lift |
| 12 | Attack lift |
| 13 | Gear-up resistance |
| 14 | Gear-down lift |
| 15 | Wind multiplier |
| 16 | Move resistance |
| 17–19 | Turn resistance x, y, z |
| 20–22 | Speed resistance x, y, z |

The 24 lines of the game's file name IDs 186–209 (SEAPLANE … RCRAIDER). One value in the file is
written `0.1s` (RCRAIDER, column 16); it reads as 0.1. **[O]**

## Data: boat lines (`%`) **[V]**

16 tokens: marker, name, 14 values, all `atof` → float, no conversion.

| Col | Content |
|---|---|
| 1 | Handling name |
| 2 | Thrust Y (forward) |
| 3 | Thrust Z |
| 4 | Thrust application point Z |
| 5 | Aquaplane force |
| 6 | Aquaplane limit |
| 7 | Aquaplane offset |
| 8 | Wave audio multiplier |
| 9–11 | Move resistance x, y, z |
| 12–14 | Turn resistance x, y, z |
| 15 | Camera height when looking left/right/behind |

The record is chosen differently from the other types: handling IDs **175–186** use boat record
ID − 175; **any other ID uses boat record 0** (PREDATOR's), so a boat line with a wrong name
overwrites PREDATOR's boat data. **(original behaviour)**

The 12 lines of the game's file name IDs 175–186. Boats also have a car line; the file's comment
says that some car columns have other meanings for boats (for example traction multiplier as
"bank force", traction loss as "rudder turn force"). The loader treats boat car lines exactly like
other car lines; the reuse is a matter of the boat physics (phase 3). **[O]**

## Data: animation group lines (`^`) **[V]**

36 tokens. 30 such lines in the game's file, group indices 0–29.

| Col | Content | Read as |
|---|---|---|
| 1 | Vehicle animation group index (0–29) | atoi |
| 2 | First ped animation group number | atoi |
| 3 | Second ped animation group number | atoi |
| 4–21 | 18 choices, one per enter/exit animation: 0 = take it from the first group, non-zero = from the second | atoi |
| 22–26 | 5 general timings | atof |
| 27–34 | 4 door timing pairs (start, stop) | atof |
| 35 | Special flags | atoi |

The 18 choice columns become one **choice word**: column *k* sets bit *(k − 4)* when its value is
not 0. In file order, the animations are (names from the file's comment **[O]**): align,
open door outside (front), open outside (rear), get in (front), get in (rear), jack, close door
inside (front), close inside (rear), shuffle, get out (front), get out (rear), be jacked, close
outside (front), close outside (rear), jump out, close roll, fall and die, open locked door.

General timings, in order: get in, jump out, get out, jacked out, fall. Door timing pairs, in
order: open from outside, close from inside, open from inside, close from outside; each pair is
*start, stop* in the file. The engine keeps the four starts in one list and the four stops in
another.

The two ped animation group numbers are stored **plus 88**, each kept as one byte: the file counts
from the first vehicle-related ped animation group, which is group 88 of the ped animation group
list ([anim-config.md](anim-config.md)).

Special flags (meanings from the file's comment **[O]**; the values in the file are 0, 1, 2, 3,
4, 8, 40, 41 and 66):

| Value | Meaning |
|---|---|
| 1 | Do not close the door after getting out |
| 2 | Do not close the door after getting in |
| 4 | Use kart drive animations |
| 8 | Use truck drive animations |
| 16 | Use hover drive animations |
| 32 | Run the special locked-door sequence |
| 64 | Do not open the door when getting in |

The line replaces the whole data part of the animation group at the given index (both group
numbers, the choice word, the special flags, all 13 timings). Other parts of a vehicle animation
group (door positions) are not in this file.

## Behaviour

### When the file is loaded **[V]**

Once, in the first stage of game initialisation, from the `DATA` folder. Before loading, every
record is zero. After the file, five global handling constants are set (they are not in the file):
**0.1, 0.9, 1.0, 0.8, 0.98** (floats; their use is on the vehicle physics pages).

### Defaults **[V]**

The loader writes no defaults. A column that is missing from a car, bike, aircraft or boat line
leaves the field at its earlier value (zero, if no earlier line wrote that record).

Animation group lines are different: the line always replaces the whole data part of the group.
The choice word and the special flags start at 0 for each line, but a missing index, group number
or timing column keeps the value of the **previous `^` line** (and is undefined on the first one).
**(original behaviour)** All `^` lines of the game's file are complete. The derived values of a car record are always
computed, from whatever the fields hold.

### Derived car values **[V]**

After each car line, these steps run on its record, in this order. *a*, *b* and *V* are working
values. "float(…)" means: computed in extended precision, then rounded to single precision.

1. Engine acceleration: *a* = float(acceleration × 0.0004), with 0.0004 as a float
   (0.00039999998989515007). With the parser's factor 0.4 the file value is scaled by 0.00016 in
   total (before step 12).
2. Maximum velocity: *b* = float(max velocity × 0.005555559881031513) (the float nearest 1/180).
   Stored as the maximum velocity.
3. Brake deceleration = float(brake deceleration × 0.0004 (float)).
4. Inverse mass = 1 / mass.
5. Buoyancy constant = float(mass × 0.00800000037997961 × 100 / percent submerged), in double
   precision. A percent of 0 gives infinity.
6. Collision damage multiplier = float(collision damage multiplier × 2000 / mass).
7. **Top-speed search**: start with *v* = *b*. Repeat:
   1. If *v* ≤ 0, stop; *V* = *v*.
   2. *next* = float(*v* − 0.01) (0.01 as a double).
   3. *limit* = float(*a* × 0.16666666666666663).
   4. If drag multiplier < 0.01 (float 0.009999999776482582):
      *r* = float(−*next* × (1 / (drag × *next*² + 1) − 1)).
      Else: *r* = float(*next*² × drag × 0.5 / 1000).
   5. *v* = *next*. If *r* > *limit*, repeat; else stop with *V* = *next*.

   The search walks down from the top speed in steps of 0.01 until the drag term *r* is no longer
   above one sixth of the engine acceleration.
8. Top speeds, by case (the cases are tested in this order):

   | Case | Max flat velocity | Max velocity | Max reverse velocity |
   |---|---|---|---|
   | Handling ID 38 (RCBANDIT) | *b* | *b* (unchanged) | −*b* (no clamp) |
   | Else, handling flag USE_MAXSP_LIMIT | *t* = float(*b* / 1.2000000476837158) | *b* (unchanged) | clamp(*t* × −0.25) |
   | Else, handling ID 162–174 (bikes) | *V* | float(*V* × 1.2000000476837158) | −0.05 (float, no clamp) |
   | Else | *V* | float(*V* × 1.2000000476837158) | clamp(stored max flat velocity × −0.30000001192092896) |

   clamp(*x*) = the smaller of *x* and −0.20000000298023224: a reverse speed is at least 0.2 in
   size.
9. Engine acceleration = float(*a* × 0.25) for drive type `4`, else float(*a* × 0.5).
10. The gear table is built (next section).

### Gear table **[V]**

The transmission has 6 entries: entry 0 is reverse, entries 1 … *n* the forward gears (*n* = number
of gears; the game uses up to 5). Each entry has a maximum velocity, a change-up velocity and a
change-down velocity. With *M* = maximum velocity (after step 8):

1. All entries are set to 0.
2. *inv* = float(1 / *n*). *X* = float(0.5 × *inv* × *M*). *Y* = float(*M* − *X*).
3. For gear *i* = 1 … *n*:
   - max(*i*) = float(*X* + *i* × *inv* × *Y*);
   - *d* = float(max(*i*) − max(*i* − 1)). For *i* = 1, max(0) is still 0 here.
   - If *i* < *n*: change-up(*i*) = float(max(*i* − 1) + *d* × 0.666700005531311) and
     change-down(*i* + 1) = float(max(*i* − 1) + *d* × 0.41999998688697815).
   - If *i* = *n*: change-up(*n*) = *M*.
4. Reverse: max(0) = change-down(0) = max reverse velocity; change-up(0) = −0.01 (float).
   Change-down(1) = −0.01 (float).

The gear maxima are spread evenly between *X* (half a gear step) and *M*. Worked example: *M* = 1.0,
*n* = 5: *inv* = 0.2, *X* = 0.1, *Y* = 0.9; gear maxima 0.28, 0.46, 0.64, 0.82, 1.0; change-up of
gear 1 = 0 + 0.28 × 0.6667 ≈ 0.1867; change-down of gear 2 = 0 + 0.28 × 0.42 = 0.1176.

## Interactions

- **IDE files** ([ide.md](ide.md)): each vehicle model names its handling line; the model gets the
  handling ID from it.
- **Vehicle physics** (phase 3, `vehicles/`): reads the converted car, bike, boat and flying
  records, the gear table and the five global constants.
- **Peds entering and leaving vehicles** (phase 3): use the vehicle animation groups.
- **Ped animation groups** ([anim-config.md](anim-config.md)): the group numbers of `^` lines refer
  to them (plus 88).
- **Tuning** (phase 3): nitro and hydraulics change handling flags at run time; the loaded record
  is the starting value.

## Fidelity notes

- **No range checks.** A car line with an unknown name writes record 210, one past the 210 car
  records (in the original this overwrites the first bike record). A bike line whose name is not
  a bike writes outside the 13 bike records; the same for aircraft. Boat lines fall back to record 0
  instead. **(original bugs)** The game's file triggers none of them; an engine can reject such
  lines.
- **Prefix match**: the line's name only has to start with a handling name.
- An empty car line (no tokens) would re-run the derived-value steps on the **previous** car
  record, converting it twice (and crash on the first line). A bike line with only the marker
  does the same to the previous bike record's angles. **(original bugs)** The game's file has no
  such lines.
- A missing file is not handled (the original crashes).
- The derived steps run **per line**, so a car line that appears twice is parsed twice from
  scratch; values are not converted twice unless the line is empty.
- A gear count of 6 or more writes past the 6-entry gear table, over the transmission's own
  drive type and gear count. **(original bug)** The game's file uses at most 5. A gear count of 0
  makes *inv* infinite; only the reverse entry is then set.
- Steering lock stays in degrees; only the bike angles are converted.
- The engine acceleration of four-wheel-drive vehicles is halved again (× 0.25 instead of × 0.5).
- The top-speed search and the conversions depend on single-precision rounding at each named
  step. Different rounding moves the top speed by one 0.01 step for some vehicles.
- The reverse-speed clamp compares the unrounded product (USE_MAXSP_LIMIT and normal cases) with
  −0.2; rounding the product to float first gives the same stored result.
- The buoyancy constant uses 0.00800000037997961 (the float 0.008 widened to double), not the
  double 0.008.
- `;the end` is not recognised in the shipped file (see *File syntax*); an engine that trims line
  ends recognises it and gets the same result.
- TORNADO's model flags lose their 9th hex digit (see above).

## Open questions

- The meaning of each model and handling flag in the physics: phase 3 pages.
- The physical meaning of the internal units (factors 1/180 and 0.0004): phase 3 physics pages.
