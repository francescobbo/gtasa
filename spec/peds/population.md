# Ped and vehicle population

## Purpose

The population system fills the world around the player with **random** people and traffic and
takes them away again when the player can no longer see them. It decides how many pedestrians and
cars of each kind should exist from the zone the player is in, the day and the hour
(`popcycle.dat`), chooses their models from the loaded model sets, places them on path nodes out of
the player's view (or far enough away), gives them their first tasks, and deletes them when they are
far away or off screen. It also runs the **car generators** (parked cars placed by the map and by
scripts) and the population of temporary objects near the player. Mission (script) peds and
vehicles are not created here and are never removed by it.

## Concepts

- **Random entity**: a ped or vehicle created by the population (created-by value 1 for vehicles;
  "random" for peds). Only random entities count toward the targets below and only they are removed.
- **Population cycle**: the six numbers and 18 percentages per (zone type, day type, time slot) of
  `popcycle.dat` ([formats/world-config.md](../formats/world-config.md)). Column numbers on this
  page are the file's: 1 #Peds, 2 #Cars, 3 Dealers, 4 Gang, 5 Cops, 6 Other, 7–24 the 18 ped-group
  percentages ("group kinds").
- **Zone type**: the population type of the zone info at the player ([world/zones.md](../world/zones.md)).
- **Day type**: weekday (0) or weekend (1). **Time slot**: hour ÷ 2, 0–11.
- **Ped categories**: male civilians (ped types `CIVMALE` and `CRIMINAL`), female civilians
  (`CIVFEMALE`, `PROSTITUTE`), cops (`COP`), the ten gangs (`GANG1`…`GANG10`, each counted on its
  own), dealers (`DEALER`), emergency staff (`MEDIC`, `FIREMAN`). `BUM` (21) and the mission types
  are not counted. A ped is counted once (a per-ped flag) and uncounted when deleted. Ped type names and numbers:
  [formats/ped-config.md](../formats/ped-config.md).
- ***r***: one rand() as (rand() & 0xFFFF) ÷ 32768, a float in [0, 1) ([core/random.md](../core/random.md)).
  "rand() ÷ 32767" is a different form, used where stated.
- **Quota**: the target number of peds (or cars) of a category, a float.
- **Region index**: 0 for Los Santos and the countryside, 1 for San Fierro, 2 for Las Venturas; it
  picks one of three ped groups for each group kind. It comes from the **weather region**
  (0 countryside, 1 Los Santos, 2 San Fierro, 3 Las Venturas, 4 desert; render/weather page, phase
  5): region 2 → 1, region 3 → 2, others → 0.
- **Ped model slots**: the eight ped models streamed for the current zone, and the cop, gang and
  zone-car models ([streaming/world-streaming.md](../streaming/world-streaming.md), *Population
  models*). The population only uses models that are already loaded; it never waits for one.
- **Car lists**: loaded vehicle models sorted into *appropriate* (for the zone), *inappropriate*,
  *special* (boats) and one list per gang ([streaming/world-streaming.md](../streaming/world-streaming.md)).
- **Distance factor *f***: 1.0 on foot; in a vehicle, clamp(horizontal speed − 0.1 + 1.0, 1.0, 1.5)
  with the speed in the game's units per frame (single precision, the subtraction in double).
  Ped creation and removal distances are multiplied by it, so a fast player gets peds farther away.
- **Camera factor *c***: 70 ÷ (camera field of view in degrees), 1.0 during cutscenes (camera page,
  phase 4). Distances "in view" are multiplied by it, so zooming in pushes population farther out.
- **Big road factor**: 1.7 when the player is "near a big road"
  ([formats/path-nodes.md](../formats/path-nodes.md), speed class), else 1.0.
- **Special area**: a state with its own population rules (more police cars, criminals, random
  damage). It is on when the player is outside (area 0) and not above z = 950, and either cheat slot
  69 is on, or a script switch (script command `0x6C8`) is on and the player is inside one of two
  boxes: x 1620…2824 × y −2178…−1067, or x 157…1630 × y −1950…−1192 (all strict). **[V]**
  (The name is ours; the behaviour looks like a city riot.)
- **Cheat slots** are numbered as in the cheats page (phase 4); the effects used here are given
  where they apply.

## Data

| State | Type | Initial / new game |
|---|---|---|
| Day type, time slot, zone type, current zone info | ints, pointer | 0, 0, −1, none (set by the popcycle loader) |
| Region index | int 0–2 | – |
| Ped counts: male civ., female civ., cops, 10 gangs, dealers, emergency | ints | 0 (the dealer count is **not** reset by the population reset **(original bug)**, see *Fidelity notes*) |
| Derived totals: civilians, gangs, all peds | ints | recomputed each frame |
| Ped quotas: dealers, gangs, cops, civilians | floats | – |
| Car quotas: dealers, gangs, cops, civilians | floats | – |
| Ped density multiplier | float | 1.0 (scripts) |
| Ped budget outside / in interiors | ints | 25 / 40 (scripts can change) |
| Forced ped type | int | −1 = none (scripts) |
| Switches: no gangs, only gangs, no cops, cops everywhere | bytes | 0 (scripts; "only gangs" also by cheat 43) |
| Start-up countdown | byte | 5 |
| Car counts | 7 ints | 0 |
| Car density multiplier | float | 1.0 (scripts) |
| Maximum cars | int | 12 |
| Generation countdown (cars) | byte | 2 |
| Chase-scene timer | float seconds | 600 + 600 × rand()/32767 |
| Time of the last police car | int ms | 0 |
| Two "kept car" slots and their times | vehicle, ms | empty |

**Car counts** (by the vehicle's created-by value) **[D]**:

| Counter | Holds |
|---|---|
| 0 | random vehicles |
| 1 | random law-enforcement vehicles (a subset of 0) |
| 2 | mission vehicles |
| 3 | created-by 3 (parked: car generators) **[?]** |
| 4 | created-by 4 **[?]** |
| 5 | ambulances sent to accidents |
| 6 | fire engines sent to fires |

A vehicle is counted when it is created and uncounted when it is destroyed; a counter never goes
below 0. When a random law vehicle becomes a mission vehicle, counter 1 loses it.

## Behaviour

### Where it runs in the frame

From the game step ([core/frame.md](../core/frame.md), *The game step*):

1. Step 26: the **ped population update** (below), with generation allowed only when the earlier
   work of the frame took less than 4 ms of real time.
2. Step 28: the car generators (not during a cutscene).
3. Step 40: the **zone and time tables**.
4. Step 55: random car generation (same 4 ms rule), road blocks ([../ai/wanted.md](../ai/wanted.md)),
   removal of distant cars, removal of a car when the vehicle pool is nearly full.

The zone tables are therefore one frame old when the peds of the next frame use them.

### Zone and time tables **[V]** (writer-read)

Each frame:

1. **Day type** from the day of the week *d* and the hour *h* ([core/timer.md](../core/timer.md)):
   *d* = 0 or 7 → weekend; *d* = 1 → weekend if *h* < 20; *d* = 2…5 → weekday; *d* = 6 → weekend if
   *h* ≥ 20. Any other *d* keeps the previous value.
2. **Time slot** = *h* ÷ 2 (integer).
3. If the player's z < 950 or there is no current zone info: the zone info at the player's position
   becomes current (and gives the zone type). Above 950 (high interiors) the old zone is kept.
4. The quotas (next section).
5. Dealer growth (below).
6. **Gang presence flag** = (sum of the ten gang strengths) > 20. The traffic AI reads it: a random
   car with a driver then sets a speed value to max(1, 10 − the number of gang and dealer peds (types
   7–17) within 10 m of it) **[D]** (writer-read; [../paths/traffic.md](../paths/traffic.md)).

### Quotas **[V]** (writer-read)

With *z* = current zone info and the popcycle columns at [slot][day][zone type]:

1. *dealerShare* = min(dealer strength ÷ 100, 0.1).
2. *gangShare* = min(sum of the 10 gang strengths ÷ 100, 0.5).
3. *copShare* = max(*gangShare*, 0.02) if *gangShare* < 0.15, else max(0.3 − *gangShare*, 0.03).
4. By zone type: 4 (RESIDENTIAL_RICH), 14 (SHOPPING_POSH), 16 (AIRPORT): *copShare* at least 0.1;
   5 (RESIDENTIAL_AVERAGE): at least 0.05; 8 (BEACH) and 17 (GOLF_CLUB): *copShare* = 0.
5. *sum* = *dealerShare* + *gangShare* + *copShare*. If *sum* > 1: the three are divided by *sum* and
   *civShare* = 0; else *civShare* = 1 − *dealerShare* − *gangShare* − *copShare*.
6. Kind fractions (the constants are the float 0.01 widened to double):
   *dealers* = col 3 × *dealerShare* × 0.01; *gangs* = col 4 × *gangShare* × 0.01;
   *cops* = col 5 × *copShare* × 0.01; *civCars* = col 6 × *civShare* × 0.01;
   *civPeds* = *other* × *civShare* × 0.01, where *other* = int(col 6 × *w*) with the weather factor
   *w* = 1 − √(rain) × 0.8 (rain intensity 0…1), *w* = 1 during a kill frenzy, and *w* = 1 when a
   script flag is set and the player is in a `taxi` or `cabbie`.
7. *limit* = col 1 (#Peds); in the special area at least 20.
   Between these two steps a render value is ramped: with *e* = a lighting value of the time cycle
   (0…1, 1.0 by default **[?]**), in the special area while 1 − *e* > 0.5 a light factor decreases by
   0.01 per frame down to 0.6; otherwise it increases by 0.01 up to 1.0. Three colour readers in the
   ped/plant lighting use it (render pages) **[?]**.
8. **Ped quotas** = each kind fraction × *limit* (civilians: *civPeds*).
9. **Car quotas** = each kind fraction × col 2 (#Cars) (civilians: *civCars*); in the special area
   all four × 0.75.

The 18 group percentages (columns 7–24) are not used for counts; they choose models (below).

### Dealer growth **[V]**

Once per game minute (when game time ÷ 60000 changes), and only while **gang wars are switched on**
(the gang-war switch set by script; gang war page), for **every** zone info whose strength of gang 1,
2 or 3 is above 10: *k* = min(dealer strength, 14); one rand() (drawn even when the strength is
already 15); if rand() ÷ 32767 < *chance*[*k*] (strict) and the dealer strength is below 15, it
increases by 1.

| *k* | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9–14 |
|---|---|---|---|---|---|---|---|---|---|---|
| chance | 0.05 | 0.2 | 0.3 | 0.35 | 0.4 | 0.5 | 0.55 | 0.6 | 0.65 | 0.7 |

### The ped population update **[V]**

Each frame:

1. Region index from the weather region.
2. If a replay is playing back: stop.
3. **Removal pass** (*Ped removal*), then **pool-full removal**.
4. If the start-up countdown is not 0: decrease it; when it reaches 0 run the **initial fill**.
   Stop either way (so the population starts on the 5th frame after a reset).
5. Totals: civilians = male + female; gangs = sum of the ten gang counts; **all peds** = emergency +
   cops + gangs + civilians. **Dealers are not part of the total.**
6. If the cutscene flag is set or generation is not allowed this frame: stop.
7. **Add-ped tick** with the ranges near = *c* × 42.5 × *f*, near₂ = *c* × 50.5 × *f*,
   far₁ = 25 × *f* − 10, far₂ = 25 × *f* (see the tick for their meaning).
8. If the tick reported "under budget": **peds at attractors** around the player, with the same
   four distances, mode = −1 outside, 7 in an interior, at most one ped.

So at most one ped (or one couple, or one gang group) and one attractor ped are added per frame.

### Choosing the next ped kind **[V]**

Inputs: two switches *noGangs*, *noCops*. Fails without a current zone info.

1. "Cops everywhere" switch: one rand(); if int(*r* × 100) < 70 (*r* = (rand() & 0xFFFF) ÷ 32768)
   the result is a cop (cop kind 0); done. Otherwise go on (the rand() stays used).
2. Needs: *dealers* = dealer quota − dealer count; *gangs* = gang quota − gang total (50 with "only
   gangs"; −10 with "no gangs" or *noGangs*); *cops* = cop quota − cop count (−10 during gang-war
   fighting, with "no cops", with *noCops*, or when the zone info's **no-cops bit** is set);
   *civs* = civilian quota − civilian total. ("No gangs" wins over "only gangs".)
3. Each need below 2.0 (strict) is multiplied by rand() ÷ 32767 (rand calls in the order civs, cops,
   dealers, gangs; only for needs below 2.0). In an interior *dealers* = −10 afterwards (its rand()
   is still drawn).
4. Repeat: *m* = the largest need (ties: dealers, gangs, cops, civs in this order); if *m* ≤ 0: fail.
   - *m* = dealers: type `DEALER`; the model is the **last** member of ped group 52 (dealers) that is
     loaded (the group number is a variable, 52 by default). None loaded: *dealers* = 0, repeat.
   - *m* = gangs: a gang (below); its next model (gang page, phase 3); success if it has one;
     otherwise fail if "only gangs" is on, else *gangs* = 0 and repeat.
   - *m* = cops: a cop (cop kind 0).
   - *m* = civs: a civilian model (*Choosing a civilian model*, normal filters); fail if none or if it
     is `male01` (the fallback); the type is the model's ped type.

**Which gang** **[V]**: with cheat slot 43, ped type 7 − int(*r* × −8) = 7…14 (gangs 1–8). Otherwise,
with *S* = sum of the zone's gang strengths (fail if *S* ≤ 0): for each gang *i*, *v* =
strengthᵢ ÷ *S* − countᵢ ÷ gang quota (no guard against a quota of 0); *best* starts at 0 with gang
1 chosen; gang 1 sets *best* only when *v* > 0, later gangs win when *v* > *best* (strict). If no
gang has *v* > 0, **gang 1 is still chosen** (`GANG1`).

### Choosing a civilian model **[V]**

From the eight ped model slots, a model that is loaded and passes the filters. The search runs in
rounds by **use count** (how many entities currently use the model): round *u* accepts only models
with exactly *u* users, so the least used model is preferred. 3 rounds; 5 in an interior when the
interior budget is above 20; 7 for the "fallback allowed" variant.

Filters (all must pass):

- not the excluded model (used for the second of a couple);
- outside an interior: the **race test**: a model with race class *r* ≠ 0
  ([formats/ide.md](../formats/ide.md): B = 1, W = 2, I/O = 3, H = 4) needs bit *r* − 1 of the zone
  info's four race bits (this is what those bits mean); skipped while a special-models switch is on;
- in an interior: not ped types 6–22 (cops, gangs, dealers, emergency, criminals, bums, prostitutes);
- optional filters per caller: male only (type 4) / female only (type 5), animation group, may
  drive a car (bit 12 of the model's car mask), the attractor filter (not types 17–22, then the
  attractor's model rule, *Peds at attractors*), a partner's stat type (couples);
- with rain ≥ 0.1 (not < 0.10000000149011612), not the beach stats (`STAT_BEACH_GUY`, `STAT_BEACH_GIRL`).

The first model that passes is taken. None: −1, or `male01` for the fallback variant.

**Couples** **[V]**: two filters *A*, *B* start as *A* = male only, *B* = female only. Only in San
Fierro (weather region 2): if (rand() & 0x10) ≠ 0, a second rand(): (rand() & 0x20) ≠ 0 → both
filters on, else both off. The first model uses (male = *A*, female = *B*), the second (male = *B*,
female = *A*), must not be the first and must pass the **pair rule** with the first's stat type (index
in `PEDSTATS.DAT`): neither may be 0–10 or 26–42, and an old guy (18) or old girl (24) pairs only with
an old guy or old girl. So with both filters on no model can pass (a model cannot be both types) and
the couple fails; with both off any two civilians pair. (Derived, not measured: San Fierro has about
one same-sex or mixed pair attempt in four, and as many failed attempts.) If the first fails, the
second is not chosen and keeps its old value **(original bug: the following stat check reads model
data at a negative index)**. Both are kept only if both or neither have stat 40 (`STAT_SKATER`);
otherwise both are −1.

### The add-ped tick **[V]**

Returns "under budget" (true when the ped budget is above the total). Nothing (false) while the
gang-war state blocks civilians **[?]** (gang war page) or with cheat slot 74.

1. **Forced cop**: the player's wanted level > 2, cops < the wanted state's maximum cops in pursuit,
   no gang-war fighting, the player on foot, and any of: police-car count (counter 1) ≥ the wanted
   state's maximum police cars; random-car count ≥ the zone's car density × car density multiplier;
   or car counts 0+1+2+3+5+6 ≥ 12 (all non-strict). Then a cop is forced and near = 42.5 × *f*,
   near₂ = 50.5 × *f* (no camera factor; far₁, far₂ unchanged). Also forced (ranges unchanged) in the
   special area while the ped density multiplier > 0.1 and there are no cops.
2. **Budget** = min(25, sum of the four ped quotas); in an interior 40 (replacing it, no minimum);
   × 0.6 when the cull zone at the player has attribute `0x400` ([formats/ipl.md](../formats/ipl.md),
   `cull`); × ped density multiplier. Under budget = budget > total (strict). A frenzy test here has
   no effect **(dead in the original)**.
3. Under budget and not forced: next ped kind (*noGangs* = *noCops* = player above z = 950). For a
   civilian (type 4 or 5), with RandomFloat(0, 1) > 0.9 (strict, the double 0.8999999761) a
   **couple** (both models must exist, else return; the type becomes the first's). A forced ped type
   from a script (> 0) replaces the type. Gang members come in groups of RandomRange(1, 5) =
   1 + int(*r* × 4) = 1–4; everything else 1. Not under budget and not forced: return.
   Forced: a cop (kind 0), count 1.
4. Gangs (types 7–16) add 30 to near and near₂.
5. **Creation point** on the ped path network (below), around the player's position; switched-off
   nodes are allowed only for a cop while the player is wanted. Fail → return.
6. **Spawn rate**: if (rand() & 0xF) > the smaller spawn rate of the link's two nodes: return.
   ([formats/path-nodes.md](../formats/path-nodes.md), *Spawn rate*.)
7. The point is moved sideways by the link width (*Width*, path-nodes page) seeded by the next
   rand().
8. **Gangs**: the group placement (below); return. A group of one places nobody (*Gang groups*), so
   one gang roll in four adds no ped.
9. **Couples**: not in the special area; if the point is in view (sphere radius 1.5) and closer than
   42.5 × *f* (2D) to the player: return. No entity within the first model's bounding radius; ground
   z under (x, y, z + 1) + 1, not below z; the first model loaded; the first ped is added (with
   tasks), then the second if its model is loaded; when the second fails the first stays alone
   **(original bug)**. Both walk speeds must be ≥ 0.75 and differ by at most 0.45; the faster ped leads ("be in
   couple" tasks, distance 10). The woman is moved by the couple offset onto the ground; if another
   entity overlaps her, both are deleted.
10. **Single peds**: the model must be loaded (for cops only kinds 2, 4, 5 check their ped and weapon
    models; kind 0 is not checked). z += 0.7. One rand() result is thrown away. No entity may overlap
    the point. Refused when the point is in view (sphere 2.0) and closer than 42.5 × *f* (2D,
    strict); skater models (stat 40) out of view or far need a skateable surface below; beach models
    (stats 38, 39) only from 08:00 to 19:59; a dealer not closer than 20 m (3D) to another dealer.
    (Code for several followers and a gang exclusion box at x 2400…2540, y −1730…−1625 exists but
    cannot run: the count is always 1 here **(dead in the original)**.)
11. The ped is added with its default tasks (*Creating a ped*).
12. Beach models, 3 times in 4: if the ground below is beach sand (or surface 34 or 160, or cheat
    41) and the weather allows sunbathing (or cheat 41): if nothing else is within 3 m and the ground
    normal's z > 0.95: random heading (RandomFloat(0, 1) × 2π), a towel object 0.04 above the ground
    (not on surface 160), 1 in 4 with a second beach object beside it (offsets RandomFloat(−0.5, 0.5)
    along the towel's right vector, RandomFloat(−1, 1) along its forward vector), and a sunbathe task
    (variant 1 one time in 4, else variant 0).
13. Not sunbathing: in the special area 3 times in 4 a riot-wander task (RandomRange(0, 8) direction),
    otherwise (not for cops) the ped carries a new object (a fixed model, held at (0, 0.45, 0.35)) in
    its hands; outside the special area the script brains may attach a ped script (script pages).

### Ped creation point **[V]**

On the ped nodes of the one path area (750 m square, 8 × 8 grid from −3000) that contains the
player:

1. *density* = int(*r* × 15) = 0–14 (one rand(), before the tries). Up to 300 tries: a random ped
   node of the area ((rand() >> 6) mod ped node count); it must be closer than near₂ + 30 (2D,
   strict), have a spawn rate above *density* and at least one link.
2. For each of its links (not marked by link flag bit 0, in a loaded area, both nodes not switched
   off unless allowed, the other node's spawn rate above *density*, one end within near₂ (strict)):
   five random points along the link (fraction (rand() & 0xFF) ÷ 256, z interpolated too). A point
   in view (2 m sphere) must lie strictly between near and near₂ (2D); a point out of view strictly
   between far₁ and far₂, and then is taken only if rand() & 1.
3. Ground under the point (from z + 2): none → next point; more than 3 m away (strict) → **the
   whole search fails**; else z = ground.

The result: in view, peds appear between about 42.5 and 50.5 m (× *c* × *f*); out of view, between
15 and 25 m (× *f*).

### Gang groups **[V]**

A group of *n* members; *n* < 2 fails. A free ped group is needed. *R* = √(0.5 ÷ (1 − cos(2π ÷
*n*))). Fail if the sphere of radius *R* at the point is visible and the point is closer than
42.5 × *f* (2D, strict) to the player, or the sphere is not free. Member *i*: two jitters *j* =
rand() ÷ 32767 × 0.4 − 0.2 (angle first): angle = (*i* + *j*₁) × 2π ÷ *n*, radius *R* × (1 + *j*₂).
Then the ground at z + 1 (+1, not below the point); no ground, model not loaded, or another entity
overlapping → that member is skipped; members after the first need a clear line of sight to the first
and |dz| < 1 (strict). Each faces away from the centre. At least one member must be created, else all
are removed and it fails. The first is the leader; all get the gang-wander tasks.

### Peds at attractors **[V]**

Objects (up to 512) within the outer range of the position that are in the current area and have a
**ped attractor** effect ([formats/dff.md](../formats/dff.md), 2D effects); an attractor with its
"object only" bit needs an object with a matching flag **[?]**. Up to 12 passes without a success
(a success restarts the count). Attractors of types 0, 1, 2 and 8 work only from 09:00 to 19:59. The
attractor's world position (3D distance) must be strictly between the in-view pair of distances
(visible, sphere 2.0) or the out-of-view pair. Model: with "cops everywhere", RandomRange(0, 100) ≤ 70
(71 %) and the attractor allows cops: a loaded cop (and the mode becomes 1); else a civilian model
whose race passes and which the attractor allows (none, or `male01` → skip):

- `COPSIT`, `COPLOOK`, `BROWSE`: cops only; cops use no other attractor;
- `DANCER`: only the models 12, 20, 22, 40, 46, 56, 58, 59, 60, 91, 93, 98, 101;
- `BARGUY`, `PEDROUL`, `PEDCARD`, `PEDSLOT`: all models except 27, 35, 50, 69, 71, 72, 73, 77, 134,
  135, 136, 137, 142, 153, 170, 218, 225, 226, 229, 230, 232, 233, 236, 239;
- `STRIPW`: only 87, 244, 246, 256, 257; `STRIPM`: not female civilians.

The ped is added only if no ped is within 0.35 m (2D) of the attractor and the attractor's queue
has room **[?]**; it gets a decision maker (mode −1 → 2), the wander task, joins the attractor and
handles the attractor event at once. Mode −1 stops after the first ped; other modes count down.

### Initial fill **[V]**

On the 5th population frame after a reset: 100 add-ped ticks with ranges (10, 50.5 × *f*, 10,
50.5 × *f*) (totals recomputed before each, here as emergency − an extra counter that is normally 0
+ cops + gangs + civilians), then attractor peds with the same ranges (one ped).

Entering a high interior (z ≥ 900) with a requested count: every removable ped is deleted,
collision and models around the point are loaded at once, 95 % of the count is placed at attractors
within 150 m, and up to 25 tries add the rest on interior ped nodes (they get decision maker 7;
joggers become plain walkers) **[D]**.

### Creating a ped **[V]**

By ped type: civilians (4, 5); cops (6: the "model" is the cop kind, see
[../ai/wanted.md](../ai/wanted.md)); gang members (7–16); emergency staff (18, 19); other civilian
types (17, 20, 22–31). Type 21 (`BUM`) and types outside 4–31 create nothing and the routine goes on
with an undefined ped **(original bug; no caller passes them)**; a full ped pool crashes it the same
way **(original bug)**.

- **Gang weapons**: with cheat 44, gang 7 (type 13) get weapon 8; else a 33 % chance
  (RandomRange(0, 100) < 33) of a weapon from the gang's three (gang page); then a second
  *r* = RandomRange(0, 100): with a third weapon: *r* < 33 → first, < 66 → second, else third;
  without: the second if it exists and *r* ≥ 50, else the first. Weapon 0 means none. Weapons come
  with 25001 rounds and are selected.
- Civilians with cheat 16 or 14: one weapon by rand() mod 5 of 22, 5, 25, 31, 35.
- Position set, heading 0, added to the world. With tasks only: cops get a cop-wander task
  (direction int(*r* × 8), 0–7) in the primary slot and a second task (radius 8.0) in the secondary
  slot; others the wander task of their ped type.
- With tasks only: cheat 45 and a prostitute (type 22): an attraction event toward the player and
  weapon 10 − int(*r* × −4) = 10–13 with no ammo, selected. Cheat 14: an "acquaintance hate" event
  toward the nearest other ped (squared 3D distance, the first of equal ones).

### Ped removal **[V]** (writer-read)

Each frame, for every ped (and for 1/32 of the object and dummy pools, *Objects near the player*):

1. Skip the players, peds that may not be removed (mission peds), peds in a vehicle, peds attached
   to a vehicle.
2. A dead ped gets "remove when unseen" 30 s after death, 15 s during a kill frenzy, 8 s during
   gang-war fighting. A flagged ped that is not drawn is deleted.
3. *d* = 2D distance to the player × the ped's removal multiplier; gang members *d* − 30; peds
   created dead in front of a vehicle *d* = 0.
4. *d* > *c* × 65 × *f* → remove-or-flag. A ped without the "stay longer" flag with *d* >
   54.5 × *f* × *c* → remove-or-flag.
5. *d* ≤ 25 × *f*: the ped's "needed until" = now + 10 000 ms (cops) or 4000 ms; done.
6. Otherwise: if it is on screen: "needed until" reset as in step 5. If it is not on screen and now
   is past "needed until": remove-or-flag, unless the camera is in modes 7, 39 or 46 or looking
   left, right or behind.
7. **Remove-or-flag**: if on screen, the ped only gets "remove when unseen"; else it is deleted.

**Pool nearly full**: on frames with (frame counter & 7) = 5, if fewer than 8 ped slots are free,
the removable ped nearest the **camera** (3D) is deleted.

### Peds put into vehicles **[V]**

Occupants of random vehicles ([SetUpCarOccupants] in *Random cars*):

1. Special vehicles have a fixed driver model if it is loaded: `bmx` → `WMYBMX`, `pizzaboy` →
   `WMYPIZZ`, `taxi`/`cabbie` → a regional taxi driver, `freeway` → `BIKERA` or `BIKERB`
   (RandomRange(0, 3): 0, 1; 2 gives none), `stretch` → `WMYCH`, `mrwhoop` → `WMOICE`, `securica`
   → `WMYSGRD`. These models are requested (flag `0x0A`) when the vehicle is chosen and released with
   it. The special-driver choice runs for every occupant, driver or not, so its rand() calls
   (`freeway`, taxis) are always drawn; the result is used only for the driver, if loaded.
2. Law and service vehicles: `enforcer` → cop kind 2; `predator`, `polmav`, `copcarla`, `copcarsf`,
   `copcarvg`, `copcarru` → kind 0; `rhino`, `barracks` → kind 5; `fbiranch` → kind 4; `copbike` → kind
   1; `ambulan` → a medic; `firetruk` → a fireman; `streakc` (train carriage) → a civilian from the
   slots.
3. Gang vehicles: a member of the gang (its next gang model; `male01` if the model has no data).
4. Otherwise a loaded slot model, round by round by use count (0–3, then any), that passes the race
   test (or a special-models switch) and whose car mask allows the vehicle's class, male civilians
   only when asked; the first of two passes refuses models already sitting in the vehicle; none →
   `male01`.
5. Peds are created without tasks and put in the seat. Mission-related callers turn the ped into
   type 20 (`CRIMINAL`), recounted.

### Random cars **[V]**

Each frame (step 55, with the 4 ms rule):

1. While a cutscene flag is set **[?]** (which of the two cutscene flags): the generation countdown is
   set to 2; nothing else.
2. Nothing during a gang war that blocks civilians or in an interior.
3. Chase-scene timer: in the special area, when above 480 (strict) it becomes RandomFloat(240, 480);
   then it decreases by the time step ÷ 50 (seconds), every frame.
4. If car counter 0 < 45 (signed): countdown 0 → **two attempts**; else the countdown decreases and
   when it reaches 0, **100 attempts** at once (the first frame after a reset or a cutscene) and the
   car generators' forced counter is set to 20 (*Car generators*).
5. Trains ([../vehicles/train.md](../vehicles/train.md)) and planes (*Aircraft*), also when step 4
   made nothing.
6. Each time the game time crosses a multiple of 4096 ms: emergency vehicles (*Emergency services*).

**One attempt**:

1. *density* = car density multiplier × (0.6 when the cull zone at the player has attribute
   `0x8000` **[D]**). *total* = car counts 0+1+2+5+6 (random police cars are in both 0 and 1, so they
   count twice). Stop if 12 × *density* × big road factor ≤ *total*, or if (sum of the four car
   quotas) × big road factor × *density* ≤ *total*.
2. **Police car first**: wanted level > 1, police cars < the wanted maximum, cops in pursuit < the
   maximum, outside, no gang-war fighting, and (level > 3, or level > 2 and 5 s since the last police
   car, or 8 s since it; the times use unsigned compares) → a police car for the level, type
   *police* (13). Otherwise the **model choice** below; none → stop; type 13 or 24 while wanted
   (level ≥ 1) → stop.
3. Then, in the special area, unless a second script switch is on: one rand(); (rand() & 0x7F) < 55
   → a police car (`ChoosePoliceCarModel` rule of [../ai/wanted.md](../ai/wanted.md)), type 13. This
   overrides step 2.
4. **Direction and cone**: camera looking straight down (up.z < −0.9): direction (0.707, 0.707),
   any position. Player vehicle faster than 0.4: its direction; by frame counter & 3: 0, 1 → ahead
   within cos 0.85; 2 → ahead within 0.707; 3 → **outside** 0.707 (behind or beside). Faster than
   0.1: 0 → 0.85 ahead; 1 → 0.707 ahead; 2, 3 → outside 0.707. Otherwise the camera's horizontal
   forward, 0.707, ahead on even frames, outside on odd frames.
5. **Spawn point** on the car network (below) with in-view distance *c* × 160 and out-of-view
   distance 38.
6. Spawn rate test as for peds (one rand() right after the spawn point).
7. On a **water node**: police → `predator` (type 24; if not loaded it is requested with flag `0x08`
   and the attempt stops); others: the least-used loaded boat of the special list. Clear radius 40
   (8 on land): stop if any vehicle or ped is inside (search for at most 2).
8. Lanes on the link in the driving direction: 0 → stop; more than one: no BMX (vehicle class 10);
   one: no `coach` or `bus`.
9. If the spawn point's zone type is 17, 18 or 19 (GOLF_CLUB, OUT_OF_TOWN_FACTORY, AIRPORT_RUNWAY),
   it must equal the player's zone type; the car is then a **restricted-zone** car.
10. The vehicle is created (by the class of its model). Driving: police with no wanted level cruise
    at RandomFloat(18, 24), "cruise" mission; police while wanted get a pursuit mission and style 2
    (traffic page); type 24 (boats) RandomFloat(14, 18) style 2; others RandomFloat(13, 21) (type 3:
    18–27; type 1: 10–15), × 3/4 (integer) for vehicles longer than 10 m or type 5; boats `squalo`,
    `speeder`, `jetmax` 25–35, other boats 15–24 (boats: cruise mission, style 0). `fbiranch` gets
    colours 0/0; `mrwhoop` its music on. Types 13 and 24 get the law flag. Lane = rand() mod lanes.
    Ranges are RandomRange-style integer draws with truncation.
11. **Start moving**: not for boats, police or restricted-zone cars; RandomRange(0, *n*) = 0 with *n*
    = 80 in the special area, else 50 (vehicle class 2), 10 (class 4), 200; or cheat 31.
12. Position along the link (fraction *t*, 1.0 for a moving start): *h* = length × 0.5 + 1.0; if
    *h* > link length × 0.5, *t* = 0.5; else *t* is clamped to [*h* ÷ length, 1 − *h* ÷ length]
    (2D length). The next link is chosen at random (not the one it came from); a dead end (one link)
    deletes the car. Heading along the link; the car is placed on its lane curve (traffic page).
13. Ground: a probe 2 m back toward the first node; boats need water there; cars take the nearer of
    the ground above (up to 1000 m) and below; none or more than 7 m away → delete. z = ground +
    the vehicle's height above road (boats: the water level, and the removal range becomes 255).
14. **Visibility** (all 2D, strict): if the car is on screen: delete if its distance to the player is
    above *c* × max(removal range, 170) or below *c* × 150, or its distance to the camera is below
    *c* × 120, or the camera looks down, or the model is `marquis`. Off screen: delete if farther than
    max(removal range, 170) ÷ 170 × 45, unless looking down.
15. Delete if any vehicle or ped is within the car's bounding radius (search for at most 2), or if the
    car's velocity (a scaled form **[?]**) minus the player's velocity does not point toward the player
    (2D dot ≥ 0).
16. Colours chosen ([formats/vehicle-config.md](../formats/vehicle-config.md)); added to the world.
    `tractor`, `combine` and BMX cruise speeds ÷ 3 (integer); in the special area health = rand()
    mod 1000; a police car records the time of the last police car; `caddy` gets status "parked-like"
    and style 2; random damage only on vehicles without a ped attached, types ≤ 23: by a type table,
    kind 0 (type 13 and others) RandomRange(0, 20) = 0 → light damage, kind 1 (types 14–23 gangs)
    RandomRange(0, 8) = 0 → heavy damage. Bikes with style 0 get style 6.
17. **Occupants and scenes**: (a) not a boat, not police, the player not wanted, the chase-scene
    timer ≤ 0 (or cheat 31), not restricted-zone: a **chase scene** (a police car chasing this car);
    on success the timer restarts at RandomFloat(600, 1200) (240–480 in the special area). (b)
    Else a moving start: some motorbikes (`pcj600`, `freeway`, `fcr900`, `nrg500`, `bf400`,
    `wayfarer`), outside the special area (switch off), RandomRange(0, 7) = 0 and the convoy made: a
    **convoy**; otherwise driver and passengers, cruise + 10 (truncated), style 2, initial speed
    forward × cruise × 0.02; in the special area (or cheat 31) the driver gets a flag **[?]**. (c)
    Else: types 13 and 24 get a police crew; others driver and passengers.
18. Police and boat police get their siren/light setting; the model is marked used **[?]**.

**Occupants**: the driver; for gang vehicles the driver (and each passenger) holds an object half
the time (rand() < 0x3FFF); passengers: up to min(maximum, seats), each of the extra places filled
with chance 1/8; vehicles using the `van` animations carry at most one passenger.

**Model choice**: *T* = int(sum of the four car quotas); *T* < 1 → none. With cheat 74: one rand(),
none unless int(*r* × 100) = 0. *x* = rand() ÷ 32767:

1. *x* < dealer car quota ÷ *T* (strict; not with cheat 43): the first model of car group 28
   (dealers) if loaded, type 25.
2. *x* < (dealer + gang) ÷ *T* (or cheat 43): none with "no gangs" or no gang strength in the zone;
   one rand() picks a gang weighted by strength (always drawn); with cheat 43 another rand() makes it
   int(*r* × 9); type 14 + gang; the gang must have a loaded car; up to 10 tries of a random member
   int(*r* × 23) of its car group (18–27) (an empty entry is re-rolled without using a try).
3. *x* ≥ (dealer + gang + cop) ÷ *T*: a civilian car: the script-forced model, else a random
   **appropriate** model weighted by its frequency value, only classes 0–2 and 8 when filtered,
   not in use by a script list, preferring models with fewer than 3 users (10 tries).
4. Otherwise (the cop band): a police car unless gang-war fighting or "no cops".

### Car spawn point **[D]** (steps 1–2 [V])

1. The closest car-node pair and ped-node pair to the player are refreshed after the player moved
   10 m (2D) or every 5 s (this also sets "near big road": a link flag of the closest pair).
2. Start node: 1 in 16 (rand() & 0xF = 4) the closest node within 50 m and the in-view distance
   × 1.5; otherwise one end of the closest pair (3 in 4 the first).
3. Walk up to 30 nodes and 230 m along random unvisited links. A link crossing the in-view circle
   gives a point if a 5 m sphere there is visible (also in the mirror view); else a link crossing the
   out-of-view circle gives a point if it is not visible. The link must not be steeper than 1 : 2.
   The driving direction is random (rand() & 8); a no-through road into a dead end is refused.
4. The point must be inside (or outside) the cone of step 4 above.

### Car removal **[V]**

Every vehicle each frame:

1. Not while someone gets in, or for a convoy car following another.
2. A deletable random vehicle (not a mission or parked vehicle) flagged "remove when unseen" that is
   not drawn is deleted.
3. Range: *c* × 170 if the car is on screen, the camera looks left/right/behind or is in a special
   mode, the car is parked (created-by 3), an ambulance or fire engine, a law vehicle, or "needed"
   for a while; else 45 m. Looking straight down: 70. × max(170, removal range) ÷ 170. Beyond it
   (2D), outside garages: a kept car stays (rest counter 10); a car on screen gets "remove when
   unseen"; else it is deleted.
4. Wrecked vehicles (status wrecked) lying on their side (|up-axis z| < 0.74) are deleted; abandoned
   or wrecked helicopters and planes with an entity flag **[?]** are deleted.
5. Abandoned vehicles (not helicopters or planes, not a specific mission **[?]**) more than 5 s after
   switching to real physics, off screen, more than 22 m (2D) away, not kept, not attached as a tow:
   deleted unless in a garage.
6. Blown-up cars 60 s after the explosion, off screen, farther than 6.5 m (3D): deleted.
7. Right after the removal test, cars with a road-block flag within 54.5 m (2D) of the player put out
   their road-block peds ([../ai/wanted.md](../ai/wanted.md)); the flag is read even when the car was
   just deleted **(original bug: reads a freed slot)**.

**Pool nearly full**: on frames with (frame counter & 7) = 3, if fewer than 8 vehicle slots are free,
the deletable non-kept random car nearest the camera is deleted.

**Kept cars**: two slots (the player's last vehicles **[?]**) protect a car from distance removal;
every 64 frames (on frame 19 mod 64), with the player below z = 950, a slot expires 180 s after it
was set.

### Emergency services **[V]**

Each time the game time crosses a multiple of 4096 ms (from *Random cars*), if the emergency switch
is on (default on), no gang-war fighting, the player's wanted level ≤ 3, outside, and the zone has a
service level (1–3; 0 = none):

1. If car counts 0+1+2+3+5+6 ≤ 12:
2. **Ambulance** (none out): fewer than 2 free accidents → its models are released; else the nearest
   free accident; if the ambulance (`ambulan`) and medic models are loaded (requested otherwise) and
   more than 30 000 ms passed since the last one: an ambulance is sent.
3. **Fire engine** (none out): fewer than 3 active fires → models released; else the nearest fire;
   with `firetruk` and firemen loaded and more than 35 000 ms since the last: a fire engine is sent.

Service models by zone level: ambulance `ambulan` (416), medics 274, 276, 275; fire engine `firetruk`
(407), firemen 277, 279, 278 (levels 1, 2, 3).

**Sending a vehicle**: up to 5 tries of a car spawn point around the player (direction (0.707,
0.707), any cone, both distances 160); a node with the water flag is refused; nothing within 10 m.
The vehicle faces the target (2D; (1, 0) if on it); z = the nearer of the ground hits above and below
the node height (none → deleted) + its base height; siren on; ambulance counter or fire counter + 1;
driver and passenger with the medic or fireman tasks. Scripts can send one to a point.

### Aircraft **[V]**

Every 32 frames (frame & 31 = 30), with the plane switch on. *n* = number of helicopters and planes
in the world (any origin). States: idle, or "model chosen" (then the model is requested with flag
`0x08` until loaded, the aircraft created, the last time set, back to idle).

Idle, in order:

1. In an interior, *n* ≥ 5, near two no-fly places (3D within 200 m of (−1073, −675, 50), or x in
   (−2743, −2626) and y in (1300, 2200)), or during a cutscene: the last time = now; stop.
2. **Hydra**: wanted level > 3, the player in a helicopter or plane that is not `at400` or
   `androm`, more than 60 s since the last, and fewer than 1 hunting Hydra (or exactly 1 at level
   > 4): `hydra` (520).
3. *n* ≥ 1 or a model chosen: stop.
4. Weather region 0 or 4, no sandstorm (weather 19), the player not in a plane/heli class vehicle,
   more than 120 s since the last: rand() & 7: 0, 1, 2, 7 → `rustler` (476); 3, 4 → `cropdust` (512);
   5, 6 → `beagle` (511).
5. Gang presence flag (*Zone and time tables*), the script variable not 1, more than 350 s: `polmav`.
6. Special area: `polmav`.
7. Else, outside regions 0 and 4, no gang presence, no sandstorm, more than 200 s, not within 800 m
   (2D) of (1522, −1237), the player not in an aircraft: rand() & 1: `at400` (577) or `androm` (592).

**Creating**: a point 140 (`at400`/`androm`: 340) m from the player at a random bearing
(rand() mod 360 degrees), at altitude (rand() & 15) + 25 (`at400`/`androm`: 200) + 10 × try, up to 50 tries
until a line toward a point ahead of the camera is clear of buildings; then 20 m higher. The
aircraft flies toward that point at 0.6666667 per frame. A `polmav` then picks a target (a vehicle
or a ped near the player, rand() mod 2) and warns its group with a danger event (200 m). Planes keep
their gear up; removal range 150 (`at400`, `androm`, `hydra`: 360).

Military here means `at400` and `androm` (the reconstruction's name). Police helicopters of the
wanted level are on [../ai/wanted.md](../ai/wanted.md); flight AI on
[../vehicles/aircraft.md](../vehicles/aircraft.md).

### Car generators **[V]**

A **car generator** is a point where a parked vehicle appears when the player comes near: the
`cars` lines of map IPL files ([formats/ipl.md](../formats/ipl.md), *Car generator record*) and
generators made by scripts. Vehicles they create have created-by value **3** ("parked") and are
counted in car counter 3.

**Table**: 500 generators. Each holds:

| Field | Meaning |
|---|---|
| model | a vehicle model ID; −1 = choose a random car when spawning; after a random choice, −(chosen ID) |
| colour 1, colour 2 | bytes; 255 = random (a −1 argument becomes 255; a value of 255 also means random) |
| x, y, z | 16-bit fixed point, 1/8 m: stored as truncate(value × 8), low 16 bits (so wraps outside ±4096 m); read back as value × 0.125 |
| heading | 1 byte: truncate(degrees × 0.01745329238474369 (float) × 40.7436637878418), low byte; read back as byte × 0.02454369328916073 radians |
| alarm chance, door-lock chance | percent bytes |
| flags | *blocked* (bit 0), *force* (bit 1), *script flag* (bit 3), *no parked limit* (bit 4) |
| minimum and maximum delay | 16-bit; stored and saved but **never used** |
| next time | game ms |
| vehicle | the vehicle it created (none, or a reference that goes stale when the vehicle is destroyed) |
| count | 16-bit; 0 = off, anything else = on |
| IPL slot, in use | owner IPL slot (0 for scripts and text IPLs), slot taken |

**Adding** (from an IPL record or a script):

1. A model other than −1 must be in 400–630 (signed), else nothing is added (result −1).
2. The first free slot is taken; a full table adds nothing (result −1). Duplicates are not checked.
3. Position, heading, colours, chances, delays as above; next time = now + 1; no vehicle; **count 0
   (off)**; the in-use count + 1.
4. Flags: *force* = the force argument bit 0; *no parked limit* = the second flag bit 0; *blocked*
   and *script flag* cleared; the other bits keep the old content of the slot.

From an IPL record: the angle is in **radians** and converted to degrees (× 180 ÷ 3.1415927410125732
in double); force = flags bit 0; the second flag = flags **bit 1 masked by bit 0**, which is always 0
**(original bug: IPL generators never get "no parked limit")**. The generator is switched on at once.
Scripts add with IPL slot 0, the second flag set, z + 0.015 when z > −100, and must switch it on
with a count: 0 → off; above 100 → on; otherwise on (the count value is irrelevant: see below).

**Switching on**: count = 65535, next time = now + 4.

**Per frame** (not during a cutscene or replay playback, and not while the player rides a train):
a phase counter cycles 1, 2, 3, 0, …; every in-use generator whose index ≡ phase (mod 4) is processed
(a quarter of the table per frame). Afterwards a *forced* counter, if above 0, decreases by 1. The
forced counter is set to 20 when the random-car countdown makes its 100 cars at once (start of a
game, after a cutscene), so parked cars also appear at once then.

**Processing one generator**:

1. If it has no vehicle, (forced counter > 0 or now ≥ next time), count ≠ 0 and the **range test**
   passes: **create** (below).
2. If it has a vehicle: a stale reference (vehicle destroyed) → no vehicle; done. While the vehicle
   still has the parked status, nothing. If the vehicle's status became "player" (the player took
   it): next time = old next time + 60 000 ms, *blocked* set, no vehicle; the vehicle keeps playing
   as a normal car (its removal range reset to 0); a randomly chosen model is forgotten (model = −1).

There is **no countdown**: the count is never decreased **(original bug)**, so a switched-on
generator creates a new vehicle each time the old one is gone and the range test passes. After a
destroyed vehicle the next time is already past, so it can respawn at the next range pass.

**Range test** (only the current player):

1. *G* = the generator's position. |player z − *G*.z| > 50 → no (*blocked* kept).
2. *d* = 2D distance; *range* = *c* × 160 (camera factor).
3. A boat generator (model > 0 and a boat) within *c* × 240 counts as in range when its position is
   in the camera view and passes a further screen test **[?]**.
4. Not in range (*d* ≥ *range*) and not the boat case: clear *blocked*; no.
5. Forced counter > 0: yes (skips everything below, including *blocked*).
6. *blocked*: no.
7. Inside / outside: *G*.z ≥ 950 is an interior generator; it needs the player in an interior (area
   ≠ 0); others need area 0.
8. Without *force*: no when *d* < *range* − 20. So ordinary generators fire only in the ring
   *c* × 140 ≤ *d* < *c* × 160; *force* generators anywhere inside the range.
9. No if the player's velocity points away from it (velocity · (player − *G*) > 0); standing still
   or moving toward it passes.

**Creating**:

1. Night = hour > 21 or hour < 7. Unless *no parked limit*: stop if car counter 3 ≥ 10 at night or ≥ 5
   by day (next time unchanged).
2. Model: a fixed model: the blockage test (below) fails → next time + 4 ms, stop; the model is
   requested (flag `0x08`; `hotdog` (588) also requests the ped model 168, `BMOCHIL`, flag `0x08`).
   Model −1, or a remembered random model that is no longer loaded: a random **appropriate** car
   (filtered: classes 0–2 and 8, *Random cars*); none, or class 5, or longer than 8 m → stop; the
   generator now remembers it (model = −ID, colours random). Blockage test → +4 ms, stop.
3. The model must be loaded (else stop and retry on its next turn).
4. Boats and models 460 (`skimmer`), 447 (`seaspar`), 417 (`leviathn`): created as heli/plane/boat by
   type, at *G*.z (ground height when *G*.z ≤ −100), removal range 255. Other vehicles: a vertical
   probe against buildings from (*G*.x, *G*.y, *G*.z + 1) (from z = 1000 when *G*.z ≤ −100) down to
   −1000; no hit → stop (retry). A special number plate text (scripts) is applied to the model before
   the vehicle is built.
5. Placed at ground z + the distance from its centre of mass to its base, heading from the
   generator, status "parked", doors unlocked; the script flag is copied to the vehicle.
6. **Tractors** (`tractor`, `combine`) by day: if a car path node is within 20 m, the vehicle becomes
   a random car driving on the road (cruising, speed 7) and the generator is *blocked*; occupants are
   added.
7. Added to the world (occupants added for the tractor case). `hotdog` whose generator model is
   `hotdog` and with `BMOCHIL` loaded: a civilian `BMOCHIL` is created 3 m behind the vehicle (along
   its right axis **[?]**: the first matrix row) and attached to it at offset (0, 0, 0.6).
8. **Alarm**: RandomRange(0, 100) < alarm chance → the alarm is armed. **Lock**: RandomRange(0, 100) <
   lock chance → doors locked. (Exactly these two rand() calls, in this order.)
9. Colours: fixed colours if both are set; otherwise, for a remembered random model, the generator
   stores the vehicle's random colours so a respawn looks the same.
10. next time = now + 4.

**Blockage test**: radius = the model's collision sphere radius (2.0 without collision); any vehicle
or ped within it (2D search, up to 8) whose height range, widened by 1 m both ways, overlaps the
model's height range at *G* (or *G*.z ± 1 without collision) → *blocked* is set and the test fails.

**Removing for an IPL slot**: when a streamed IPL is removed, every generator entry with that owner
slot is freed and the in-use count decreases, **without checking in use** **(original bug)**: removing
slot 0 would also "free" unused entries and push the count below the real number. The vehicles stay.

**Reset** (new game, load): all slots free, counters 0, plate table cleared. **Saving**: only
generators of IPL slot 0 (scripts and text IPLs) are saved, with their raw state.

### Objects near the player **[D]**

Each frame 1/32 of the object pool and of the dummy pool is checked against the player position:

- A **dummy** (a map object not yet real) in the current area (or 13) with its "may become real"
  flag within 80 m (750 m for two fixed models) becomes a real object if nothing overlaps it; real
  objects of a few kinds start physics at once.
- A temporary object that may be deleted: an object made from a dummy turns back into the dummy
  when both are farther than 80 m (750 m); temporary objects of some fixed models are deleted beyond
  120 m; others beyond 54.5 m, or beyond 25 m when off screen and past their removal time.

## Interactions

- [formats/world-config.md](../formats/world-config.md): `popcycle.dat`. 
  [formats/ped-config.md](../formats/ped-config.md): ped types, stats, `pedgrp.dat` groups.
  [formats/vehicle-config.md](../formats/vehicle-config.md): `cargrp.dat` car groups.
- [world/zones.md](../world/zones.md): zone info at the player (population type, gang and dealer
  strengths, race bits, no-cops bit).
- [streaming/world-streaming.md](../streaming/world-streaming.md): which models are loaded; the
  model choice for the ped slots uses the group percentages (*Zone model choice* below).
- [formats/path-nodes.md](../formats/path-nodes.md): spawn rates, widths, switched-off nodes;
  [../paths/traffic.md](../paths/traffic.md): how the created cars drive.
- [../ai/wanted.md](../ai/wanted.md): forced cops and police cars by wanted level.
- [../ai/tasks.md](../ai/tasks.md), [../ai/groups.md](../ai/groups.md): wander, couple and gang tasks.
- [core/frame.md](../core/frame.md): the steps that call this page.

### Zone model choice (used by streaming) **[D]**

**Ped model for a slot**: up to 10 tries: *v* = int(*r* × 100); walk the 18 group percentages of
the current [slot][day][zone type] subtracting while the percentage is ≤ *v*; the group kind found
gives ped group `table[kind × 3 + region index]` (groups 0–41 of `pedgrp.dat`, region variants for
workers, business, clubbers, park folk, casual rich/average/poor, prostitutes, criminals,
servants, aircrew, entertainers; one group for the others). Then the group's members are cycled from
a per-kind cursor; the first that is in none of the eight slots and passes the race test is taken.

**Car group for zone cars**: the same walk (with strict <) gives the group kind, which is the car group
number (0–17). A random member of that car group that is not loaded is requested (16 tries).

## Fidelity notes

- Dealers are not counted in the ped total and their counter is not reset by the population reset:
  after a new game the dealer quota is reduced by dealers of the previous session **[?]** (depends
  on whether all peds are removed with their count decreased).
- *dt* for the 4 ms rule is real time; slow machines generate fewer peds and cars.
- A gang roll of 1 member places nobody (the group placer needs 2): a quarter of gang rolls are
  lost (derived, not measured).
- The ped creation search gives up entirely when one candidate point has ground more than 3 m away.
- Peds appear only on the player's own 750 m path area.
- The zone tables also compute a dealer/gang density factor (dealer strength × 0.07 + Σ gang
  strengths × 0.01, at most 1.0) that nothing reads **(dead in the original)**.
- Distances use the camera field of view: zooming a sniper scope pushes creation and removal out.

## Open questions

- Which game switch enables dealer growth.
- Car counters 3 and 4: which created-by values exactly.
