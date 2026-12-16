# Wanted level and police

## Purpose

The wanted system turns the player's crimes into a **wanted level** of 0 to 6 stars and sends police
after the player in proportion to it: cops on foot and in cars, helicopters, road blocks, and from
level 4 up SWAT, FBI and army. It also handles **busted** (arrest) and the ways the level goes down.
It applies only to the players; peds' crimes against each other do not count.

## Concepts

- **Chaos**: an integer score per player. Crimes add to it; the level is a function of it.
- **Wanted level**: 0–6. **Maximum wanted level**: a cap set by scripts (6 by default).
- **Crime types**: numbers 0–22 (table below). The names are ours, from the call sites.
- **Witness**: a cop or a police vehicle near the crime. A witnessed crime counts at once; an
  unwitnessed one is queued and counts after half a second unless it was seen meanwhile.
- **Pursuit list**: up to 10 cops that currently chase the player; its size is limited by the level.
- **Back-off flags**: three bits that tell the police to stop (set by scripts and by a respray garage
  while the car is inside, bit 1); any of them zeroes the police limits.
- **Parole**: the 20 s after the level was cleared by a respray, a clothes purchase or a script; a
  new crime in that time brings the old level back.
- **Gang-type victim**: a victim whose ped type is a gang (7–16), `DEALER` (17) or `CRIMINAL` (20).
  Crimes against them count a third.
- **Cop kinds**: the argument of the cop constructor: 0 city cop, 1 bike cop, 2 and 3 SWAT, 4 FBI,
  5 army, 7 a fixed model; other values are a model ID.

Ped type names: [../formats/ped-config.md](../formats/ped-config.md). Weapon numbers:
[../formats/weapon-config.md](../formats/weapon-config.md) (3 nightstick, 22 pistol, 25 shotgun, 28 micro SMG,
29 MP5, 31 M4).

## Data

Per player **[V]**:

| State | Initial |
|---|---|
| chaos, chaos before parole | 0 |
| level, level before parole | 0 |
| time of the last level change, time of parole | 0 |
| multiplier (float) | 1.0 |
| cops in pursuit, maximum cops in pursuit, maximum police cars | 0 |
| road-block chance (0–127 scale) | 0 |
| back-off flags and SWAT/FBI/army request flags (bits 3, 4, 5) | 0 |
| crime queue: 16 records (type, victim, time, position, seen, gang-type flag) | empty |
| pursuit list: 10 cops | empty |

Global: maximum level 6, maximum chaos 9200 (both changed by scripts), the "never wanted" cheat flag.

**Levels** **[V]**:

| Chaos ≥ | Level | Max cops in pursuit | Max police cars | Road-block chance | Chaos set by "set level" | Chaos cap with this maximum level |
|---|---|---|---|---|---|---|
| – | 0 | 0 | 0 | 0 | 0 | – |
| 50 | 1 | 1 | 1 | 0 | 70 | 115 |
| 180 | 2 | 3 | 2 | 0 | 200 | 365 |
| 550 | 3 | 4 | 2 | 12 | 570 | 875 |
| 1200 | 4 | 6 | 2 | 18 | 1220 | 1800 |
| 2400 | 5 | 8 | 3 | 24 | 2420 | 3500 |
| 4600 | 6 | 10 | 3 | 30 | 4620 | 6900 |

**Crime weights** **[V]** (chaos points before the multiplier):

| Type | Crime (from its reporters) | Points | Witness radius |
|---|---|---|---|
| 0 | none | – (ignored) | 14 |
| 1 | weapon fired | 0 | 14 |
| 2 | hurt a ped (melee) | 5 | 14 |
| 3 | hurt a cop (melee) | 45 | 14 |
| 4 | shot or blasted a ped, ped hit by fire weapons | 30 | 14 |
| 5 | same against a cop | 80 | 14 |
| 6 | car jacking | 15 | 14 |
| 7 | (no reporter) | 10 | 14 |
| 8 | damaged a police vehicle / cop dives away | 5 | 14 |
| 9 | cop dives away | 5 | 14 |
| 10 | ped hit by a vehicle | 18 | 14 |
| 11 | cop hit by a vehicle | 80 | 14 |
| 12 | destroyed a helicopter | 400 | 60 |
| 13 | set a ped on fire | 20 | 14 |
| 14 | set a cop on fire | 80 | 14 |
| 15 | set a vehicle on fire | 20 | 14 |
| 16 | destroyed a plane | 400 | 60 |
| 17 | destroyed or exploded a vehicle | 25 | 60 |
| 18 | stealth kill | 35 | 14 |
| 19 | (no reporter) | 100 | 14 |
| 20 | destroyed another vehicle | 70 | 30 |
| 21 | melee on a vehicle | 2 | 14 |
| 22 | aimed a gun at a cop | 2 | 14 |

Types above 22 give no points.

## Behaviour

### Who reports which crime **[V]**

Only crimes by a player (ped type 0 or 1) count; a crime without a criminal is ignored.

- **1**: a player's bullet impact, sniper shot, flame thrower step, and projectile fired from a vehicle
  with a driver. One weapon routine reports type 1 with the **player** as criminal whoever fired
  **(original bug)** (it gives no points).
- **2/3, 4/5**: from the damage event handled by the victim: melee weapons (weapon type below 10) →
  2, or 3 when the victim is a cop; weapon types 10–41 → 4, or 5 when the victim is a cop. Also
  directly: a bullet hitting a ped that is not dying or dead → 4 (5 for a cop victim in the bullet
  update; the bullet-impact path always reports 4); an explosion blast created by a player → 4/5;
  a player on foot damaging a living ped → 2; knocking a cop off a bike → 5.
- **6**: the player gets into a vehicle as driver or passenger for the first time (a vehicle flag is
  set so each vehicle reports once).
- **8**: a cop's vehicle-damage event caused by the player or a player-driven vehicle; **8 and 9**
  (both, immediately, at the cop's position) when a cop dives away from a player-driven vehicle.
- **10/11**: a ped (not a player) hit by a vehicle with a driver with an impulse above 12; again
  through the hit-and-run event, so the same hit can report twice **(original bug, harmless: the
  queue merges it)**; weapon types 49/50 in the damage event.
- **12/16/20**: a vehicle's health reaches 0 from damage by the player on foot: helicopter → 12, plane
  → 16 (when a vehicle flag is clear **[?]**), else 20.
- **13/14/15**: a fire started by a player on a ped (14 for a cop) or on a vehicle (15).
- **17**: the player's car crashing through other cars at speed (a special ramming mode) and a
  projectile exploding with a ped owner. Explosions report 17 without a criminal **(original bug:
  no effect)**.
- **18**: a stealth kill. **21**: any ped (only players count) meleeing a vehicle. **22**: the player
  aiming at a living, non-player cop in range and in sight that is not in his group.

### Reporting a crime **[V]**

1. No criminal, the criminal not a player, or type 0: nothing.
2. **Good citizen**: type 2, the victim a ped with a special flag **[?]**, and the player's level 0:
   if the victim is dying or dead nothing happens; otherwise the text `GOODBOY` is shown for 5000 ms
   and the player gets $50; done. (Type 2 without a victim crashes **(original bug)**.)
3. Gang-type flag from the victim.
4. If the multiplier ≥ 0: count witnesses within the type's radius of the criminal: living peds of
   type `COP` and vehicles that are law vehicles or `polmav`, not the player's vehicle and not
   wrecked or abandoned, at a 3D distance strictly below the radius. A language flag (set by the game
   version **[?]**) makes types 4, 5, 13, 14 always witnessed.
   - Witnessed: the crime is queued as *seen* and, if it was not in the queue, scored at once; then
     the level is raised to at least 1.
   - Not witnessed: queued unseen.
5. Type 3 raises the level by 1 **(dead in the original: no reporter)**; types 5 and 19 raise it by 2
   (both "no drop", below).

**Queue**: a record with the same type and victim already present: if it is already seen, nothing
(no points); else only the seen flag is set (when this report is seen). Otherwise the first of 16
free records takes it; a full queue drops the crime. Once per second: unseen records older than
500 ms are scored and marked seen; records older than 10 000 ms are freed.

**Scoring**: nothing with the never-wanted cheat (cheat slot 65).

1. *base* = multiplier; × 0.3 during a kill frenzy; 0 during gang-war fighting; × 0.333 for a
   gang-type victim.
2. chaos = truncate(*base* × points + chaos).
3. chaos = max(chaos, chaos before parole).
4. Recompute the level. If it rose: police scanner event ([../audio/speech.md](../audio/speech.md))
   with the crime type and position.

### Level from chaos **[V]**

1. chaos = min(chaos, maximum chaos).
2. The level from the table; with it the three limits.
3. Back-off flags set: max cops in pursuit and road-block chance are 0.
4. If the level changed: the time of the change is stored; a statistic counts levels gained, another
   the levels dropped.

**Set level *n*** (scripts, cheats): nothing with the never-wanted cheat; *n* = min(*n*, maximum
level); the crime queue is cleared; chaos from the table; recompute.
**No drop *n***: if the level is below the level before parole, set that; then if *n* > level, set *n*.
**Maximum level *m***: the maximum chaos becomes the cap of the table (*m* = 0: 0 **[?]**).

### Each second **[D]**

1. At level ≥ 5: a chase timer (whole seconds, statistics for the longest chase).
2. 20 s after parole: chaos and level before parole are forgotten.
3. **Decay**, each time more than 1000 ms have passed: if the level ≤ 1, or the player is outside in
   weather region 0 or 4 (countryside, desert): when the player is in a law vehicle or on a bike,
   only the timer restarts; else, if no living cop and no police vehicle (not the player's, not
   wrecked) is within 18 m (3D): chaos −2 in region 0/4, else −1, not below 0; recompute; the
   restricted-area test (forced). In a city above level 1 the level never decays on its own.
4. The crime queue update; repair of the pursuit list.
5. A change in the back-off state recomputes the limits.

### Restricted areas **[D]**

On frames with (frame counter & 31) = 18, or when forced by the decay: player z ≤ 950, not
swimming, level < 4: inside area A (polygon of 10 points: (3000, 535), (1759, 576), (989, 693),
(−128, 490), (−845, 707), (−1477, 1677), (−2154, 2497), (−2971, 2180), (−3000, 3000), (3000, 3000))
while a progress statistic (181) is below 1, or inside area B ((28, −3000), (−30, −1280),
(−148, −911), (−487, −372), (−1028, −424), (−1145, 479), (−1461, 1488), (−3000, 1668),
(−3000, −3000)) while it is ≤ 0: the level becomes 4. These are the parts of the map closed early in
the story.

### Other ways the level changes **[V]**

Down: respray garage at the end of its door cycle (parole); buying clothes of some kinds (parole);
scripts (parole, set level, clear); cheats; a finished kill frenzy (set 0); saving the game (set 0);
a "bribe" pickup (level − 1, statistic); death or arrest (full reset, multiplier 1.0).
Up: crimes; restricted areas; a weather zone with attribute `0x1000` (level 5 **[D]**); entering a
police vehicle, car alarms, and some vehicle damage (no drop 1, alarm and stolen-car checks within
20 m).

**Parole** ("clear and go on parole"): a statistic + level; chaos and level before parole =
current; parole time = now; chaos = 0; level = 0 (the limits are **not** recomputed until the next
change **[V]**).

### Police dispatch per level **[V]**

| Level | Pursuit cops | Police cars | Road blocks | Helicopters | Special units |
|---|---|---|---|---|---|
| 1 | 1 | 1 | – | 0 | – |
| 2 | 3 | 2 | – | 0 | – |
| 3 | 4 | 2 | 12/128 | 1 | – |
| 4 | 6 | 2 | 18/128 | 2 | SWAT (`enforcer`, `swat`) |
| 5 | 8 | 3 | 24/128 | 2 | FBI (`fbiranch`, `fbi`) |
| 6 | 10 | 3 | 30/128 | 2 | army (`rhino`, `barracks`, `army`) |

SWAT/FBI/army are also requested by the flag bits 3/4/5 (scripts). With a back-off flag: no helis,
no pursuit cops, no road blocks.

**Police cars** come from random car generation
([../peds/population.md](../peds/population.md), *Random cars*): while wanted above 1, a police car
is preferred when police cars < the maximum and pursuit cops < the maximum and (level > 3, or level >
2 and 5 s since the last one, or 8 s since it). The model **[V]**, in this order:
   1. SWAT required (level 4 or flag bit 3) and `enforcer` and `swat` loaded: `enforcer` when
      int(*r* × 3) = 2 (*r* = (rand() & 0xFFFF) ÷ 32768), else the loaded cop car.
   2. FBI required and `fbiranch` and `fbi` loaded: `fbiranch`.
   3. Army required and `rhino`, `barracks` and `army` loaded: `barracks` when rand() < 0x3FFF, else
      `rhino`.
   4. Else the loaded cop car of the zone (`copcarla`, `copcarsf`, `copcarvg`, `copcarru`, or
      `copbike`, [../streaming/world-streaming.md](../streaming/world-streaming.md), *cop models*).

On water `predator`. They get a pursuit mission (traffic page).

**Cops on foot**: forced in the population above level 2 (*Add-ped tick* of the population page) when
the player is on foot and the car limits are reached; they spawn 42.5–50.5 m away (× distance factor).

### Cops **[V]**

By cop kind:

| Kind | Model | Weapons | Armour | Shooting rate | Accuracy |
|---|---|---|---|---|---|
| 0 | the zone's loaded cop model | nightstick (1000) + pistol (1000, given when the model loads) | 0 | 30 | 60 |
| 1 | `lapdm1` (284, bike cop) | same | 0 | 30 | 60 |
| 2, 3 | `swat` (285) | micro SMG 28 (1000), selected | 50 | 70 | 68 |
| 4 | `fbi` (286) | MP5 29 (1000) | 100 | 60 | 76 |
| 5 | `army` (287) | M4 31 (1000) | 100 | 80 | 84 |
| 7 | `csher` (283) | as kind 0 | 0 | 30 | 60 |

All: decision-maker scan radius 60, 8 peds; no partner; five criminal slots empty.

Each frame a cop: while the player is wanted, a cop with decision maker 7 switches to 1; normal ped
update; a dead cop stops; a cop with "remove when not seen" is removed off screen, and on screen, once
every 32 frames, removed if the line from the camera to 0.7 m above it is blocked.

**Criminals**: a cop keeps up to 5 peds to kill (not players, cops, medics, firemen, mission types or
mission peds). Adding one: dead criminals are dropped; the new one must be alive; it is marked (removal
multiplier 0.3, kept 300 s, "stay longer"; its vehicle too) and the cop's partner gets it as well.

**Weapon in a pursuit**: level > 1: a cop with fists takes the shotgun (25) if it has one, else the
pistol. Level 1 with the player on foot: the nightstick, unless the player holds a gun (then as above).

### Pursuit list **[V]**

- **Can join**: not with back-off; with the maximum 0 no; while full, a member must be removable (a
  dead one, or the living one farthest from the player and farther than the new cop, squared
  distances, at least 1).
- **Join**: the same removal on the real list until it has room; the cop takes the first free slot
  (no duplicate check).
- Each second excess cops (above the maximum) are dropped, dead ones and the farthest first.
- **Closest *n***: a cop is among the *n* list members nearest the player.

### Road blocks **[V]**

Run each frame (not in replay playback), after the population's car steps.

**Data**: `data\paths\roadblox.dat`: a 4-byte count, then 325 node references (4 bytes each: path
area, node index) ([../formats/path-nodes.md](../formats/path-nodes.md)). 325 "done" flags.
A script queue of 16 road blocks (two end points, a flag).

1. Road-block chance 0 or the player not in a vehicle: inactive; go to step 5.
2. Becoming active: all done flags set (nodes already near fire nothing).
3. The nodes with index from ((frame & 15) × 325) ÷ 16 to (((frame & 15) × 325) + 325) ÷ 16 (each node
   once per 16 frames): a node at |dx| ≥ 90, |dy| ≥ 90 or 2D distance ≥ 90 from the player is reset
   (not done). A near node not yet done becomes done; then (rand() & 0x7F) < chance and the node's
   road can be read: a road block.
4. **Placing at a node**: the wider of the node's two links gives lanes; width = 5 + 5 × lanes; the
   direction across the road. With a median (*m* = median × 0.0625): two blocks, one per side. Else a
   partner node (not done, within 30 m in x and y, the same width, directions with |dot| > 0.7, clear
   line of sight 1 m above) gives one block across both (the partner is done); no partner: one block
   across the width.
5. Script queue slot (frame & 15), if used: its middle ≥ 90 m from the player arms it; armed and
   nearer: the block is built and disarmed. A used slot is never cleared, so it rebuilds on every
   return **[V]**.

**Building a block** from *a* to *b* (police, or flag set = gang wreck block):

1. Model: army → `barracks`, FBI → `fbiranch`, SWAT → `enforcer`, else the loaded cop car; a model
   not loaded → the cop car; `copbike` → no block. Gang blocks: a gang car model.
2. Up to 5 vehicles fit: each parallel (length + 0.2, + 0.5 for gang) or, with rand() & 1 (never for
   `barracks` or gang blocks), across (width + 2); equal gaps.
3. Each car with a small random yaw ((rand() & 0xFF) − 128) × 0.003 (across: 0.002; gang ×2), some
   turned 180°, some gang wrecks on their side (25 %). The area must be clear; random peds, empty
   cars and objects in the way are deleted; anything else cancels that car.
4. Gang blocks: 25 % of places (and all flipped ones) get a burning wreck object (`la_fuckcar1`,
   removed after 600 s); cars: 1 in 4 intact, 3 in 4 blown up and burning.
5. Police cars: siren on with rand() & 1; doors unlocked; parked; a car tilted (up z ≤ 0.94) is
   deleted. Each car holds 2 peds (1 when the block has more than 3 cars).
6. Police blocks: up to 8 `DYN_ROADBARRIER_6` barriers 5 m in front on the player's side, with small
   random offsets, on the ground; old temporary objects there are cleared first. Removed after 600 s.

**Road-block peds**: each frame, a car with the road-block flag within 54.5 m (2D) of the player gets
its peds (then the flag is cleared): police cars → cops of the car's kind (`enforcer` SWAT, `fbiranch`
FBI, `barracks` army, else city), gang cars → members of the first gang present in the zone with a
model (gang weapon rule of the population page, 25001 rounds). Positions beside the doors (offset
tables per car kind, scaled by car size). They are kept 10 s, stay longer, and get a "kill the player
on foot" task.

### Helicopters **[V]**

Each frame:

1. Allowed: 0 with back-off; 1 at level 3, 2 at 4–6; 0 in an interior, while the player is in a
   specific state **[?]**, when the helicopters switch is off, or in weather 19 (sandstorm).
2. When the police are backing off or the level is outside 3–6 a **news** helicopter (`vcnmav`, 488)
   may come instead (only while a police heli exists and no news heli does).
3. If the model is loaded and 15 s have passed since the last attempt: a new heli when fewer than
   allowed: 250 m from the player in a random direction ((rand() & 0xFF) × 0.0245312508, turned 180°
   when outside ±3000), 50 m above the player and at least 20 m above the ground; near Mount Chiliad
   (within 350 m of (−2322, −1653)) above the player at max(player z + 200, 560). It faces the
   player. Police: speed value 70, heights 20/12; news: 35, 30/27.
4. A heli that is gone loses its slot; one in "leave" mode farther than 170 m is deleted. Excess helis
   switch to leave mode.

### Busted **[V]**

A cop arrests a target that is falling or getting up, within 2.0 m height and 9.0 m horizontal
distance (the target stays down). The arrest animation sets the target's state to *arrested*.
When the player is arrested:

1. Adrenaline cleared, player state "busted", statistic, the gang war ends, text `BUSTED` (5000 ms,
   player 1).
2. After 3000 ms: camera jump cut, fade out (2.0 s). At 4000 ms with the fade done:
3. **Fine** (when the fines switch is on, default on): by level 2 → $200, 3 → $400, 4 → $600, 5 → $900,
   6 → $1500, others $100; money floored at 0. A "get out of jail free" flag cancels the fine (and is
   used up). All weapons are taken (unless the flag was used **[?]**).
4. The player is moved to the police-station restart point, 720 game minutes pass, the wanted record is
   reset, health full, armour 0, fade in (3.0).

Wasted (death) is the same with the hospital, $100, and the "free health care" flag.

### Gang wars **[V]**

During gang-war fighting: crimes give 0 points; no cops are chosen by the population; police cars
are not generated; emergency vehicles are not sent. Rest: the gang-war page.

## Interactions

- [../peds/population.md](../peds/population.md): police cars, forced cops, cops in the zone.
- [../paths/traffic.md](../paths/traffic.md): police car pursuit driving.
- [../ai/tasks.md](../ai/tasks.md), [../ai/events.md](../ai/events.md): crimes from events; pursuit
  and arrest tasks.
- [../audio/speech.md](../audio/speech.md): police scanner.
- [../vehicles/aircraft.md](../vehicles/aircraft.md): police heli and military planes from aircraft
  generation.

## Fidelity notes

- One weapon routine reports any shot as the player's (type 1, no points).
- The crime-type names are derived from the reporters, not from strings.
- Witnesses use 3D distance; a cop behind a wall still witnesses.

## Open questions

- The good-citizen victim flag; the vehicle flag of types 12/16.
- Bike cop model ID for kind 1.
- Who chooses to start an arrest (level, speed limits).
