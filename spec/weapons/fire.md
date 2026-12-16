# Weapons: fire

## Purpose

Fires burn at a point or on an entity (a ped, a vehicle, an object). They hurt what they burn,
spread to nearby vehicles, objects, the player and new points on the ground, merge with weak
neighbours, show a particle effect and light, and go out after a time or when extinguished. Fires
come from explosions, molotovs, flamethrowers, burning vehicles, scripts and riots.

## Concepts

- **Fire record**: one of **60** slots.
- **Strength**: a float, 1.0 at the start, growing slowly up to 3.0. It selects the effect size and
  is the amount the fire can lose before going out.
- **Generations**: how many times a fire may spawn new fires around itself (a signed byte). Each
  spawned fire has one generation less. A global maximum caps it (default 999999, so no cap; scripts
  can lower it).
- **Script fire**: a fire created or claimed by a script; it is not removed by distance and has a
  script handle.
- **Fire grid**: a 32 × 32 byte grid over the world (cell = (int x & 31, int y & 31), so it wraps
  every 32 m) that stops new ground fires from starting in the same place again and again.

## Data

### Fire record **[V]**

| Field | Initial (game start) |
|---|---|
| Active | false |
| Script | false |
| Flag "makes damage" (set for entity fires) | – |
| Being extinguished | false |
| Flag (set when created, meaning **[?]**) | true |
| Position | (0, 0, 0) |
| Burning entity | none (a reference) |
| Starter (creator) | none (a reference) |
| End time | 0 ms |
| Strength | 1.0 |
| Generations | 100 |
| Visibility radius | 60 m |
| Particle effect | none |

## Behaviour

### Starting a fire at a point **[V]**

Inputs: position, size (ignored: the strength always starts at 1.0), starter, lifetime, generations.

1. If the point is below the water surface (without waves), no fire.
2. Take the first record that is neither active nor script; none → no fire.
3. Active, not script. End time = now + lifetime × (*r* × 0.3 + 1), *r* = rand()/32767 (as unsigned
   integers converted to float). No burning entity. Starter reference. Generations = min(given, the
   global maximum). Strength 1.0. The effect is created (see *Effect*).

**Ground-tested start** (molotov fires, flamethrower, spreading): position, generations, script flag,
test depth *t*:

1. If the fire-grid cell of (x, y) is not 0, nothing.
2. At least **6** records must be inactive, else nothing.
3. A vertical line from the point down to z − *t* must hit the ground (buildings only); the fire is
   placed at the hit.
4. The cell is set to 6; a fire is started (size 0.8, lifetime **20000 ms**, the given generations);
   the record's script flag = the given flag.

The fire grid cools: each frame one cell (chosen by the frame counter, so each cell every 1024
frames) steps 6 → 5 → 4 → 0 ([core/frame.md](../core/frame.md) step 23).

### Setting an entity on fire **[V]**

Inputs: entity, starter, size (ignored), lifetime, generations.

1. Refused if the entity is: a ped that already burns, is not "in control" (dead, dying, falling…),
   or is fire proof; a vehicle that already burns, is an automobile whose engine damage state is
   225 or more, or is fire proof; an object that already burns.
2. Take the first record that is neither active nor script; none → refused.
3. The entity points to the fire. A crime report when there is a starter: setting a cop on fire
   (14), another ped (13), a vehicle (15) ([ai/wanted.md](../ai/wanted.md)).
4. Strength 1.0, position = the entity's, active, not script, not being extinguished.
5. End time: the player now + 2333 ms; a vehicle now + 3000 + random(0…999); others now + lifetime +
   random(0…999).
6. Burning entity and starter references; flag "makes damage"; generations = min(given, global
   maximum); effect created.

### Script fires **[V]**

A script fire at a point or on an entity: an existing fire on that ped or vehicle is put out first;
an automobile whose engine damage is 225 or more gets it set to 215. A record is taken even if all are
busy (*forced*: the first record that is not a script fire, or whose flag 4 is clear, is put out and
reused). The record is active, script, "makes damage"; strength = the given strength (an integer);
generations as given (capped); no starter; the effect is created (not for objects). The script gets a
handle.

### Each frame **[V]**

The fire manager runs once per frame ([core/frame.md](../core/frame.md) step 25); skipped during
replay playback. Each active record, in index order:

1. **Growth**: strength += 0.002 × timestep, at most 3.0; if this would change the integer part, the
   old value is kept: **growth never crosses a whole number** (only merging raises the integer part).
2. **On a ped**: the position follows the ped; if the ped's fire is not this record, the fire goes
   out. A dead or dying ped: z − 1. A ped in a vehicle: an automobile (except model 407) gets its
   health set to **75**. A dead non-player ped gets a "burnt" flag.
3. **On a vehicle**: if the vehicle's fire is not this record, the fire goes out. If not a script
   fire: the vehicle takes damage 1.2 × timestep (cause 37) from the starter
   ([vehicles/damage.md](../vehicles/damage.md)). An automobile: the position = the vehicle
   transform × (engine position + 0.15 z). The effect is moved to position + 2 × timestep ×
   vehicle velocity.
4. **Player**: if the fire is not on a vehicle, the player is not in a vehicle, not burning, not
   fire proof, not attached, and the player's squared distance < 1.2: the player is set on fire
   (size 0.8, 7000 ms, 100 generations) by this fire's starter.
5. **Vehicles** (chance 1/32 per frame): each vehicle without a fire within **2 m** (not model 407):
   a bike (vehicle subtype 10) is not set on fire; instead the **player** is set on fire (0.8,
   7000 ms, 100 generations, the player's own refusals apply, no distance test to the player)
   **(original bug?)** **[?]**, and the bike's tyre on the fire's side bursts; other vehicles are
   set on fire (0.8, 7000 ms, 0 generations).
6. **Objects** (chance 1/4): every object within 3 m takes fire damage 8 × timestep
   ([damage.md](damage.md), *Objects*).
7. **Spreading**: if generations > 0, chance 1/128, and fewer than 25 fires are active: a
   ground-tested fire at a random horizontal direction, distance *r* + 2, 2 m higher, with
   generations − 1, the record's script flag, test depth 10.
8. **Merging**: if strength ≤ 2, generations ≠ 0, chance 1/16: a random record (index int(*u* × 60),
   *u* a 16-bit random fraction) other than this one, active, not script, with strength ≤ 1 and within
   3.5 m is merged: position = 0.7 × this + 0.3 × other, strength + 1, end time = max(end, now +
   7000), the effect is re-created, generations = min of both; the other fire goes out.
9. **Effect timing**: the effect's time is set to min((end − now) ÷ 3500, fractional part of
   strength).
10. **Life**: before the end time, the fire is kept while the camera's horizontal distance is below
    the visibility radius (60 m), and always if it is a script fire. After the end time only script
    fires are kept. A fire that is not kept: if strength > 1, it loses 1, its end time becomes now +
    7000 and the effect is re-created (a big fire burns down step by step); else it **goes out**.
11. A kept fire adds a point light, radius 8, colour (*f*, *f*, 0), *f* = (rand & 0x7f) ÷ 512.

**Effect**: strength ≤ 1: `fire`; > 2: `fire_large`; else `fire_med`; the old effect is stopped.

**Going out**: the record becomes inactive (keeping its script flag), end time 0, the effect stops,
the burning entity's fire link is cleared. The starter reference is kept until the record is reused.

After the records, the manager (skipped while a global "no riot" switch is 1): when the riot is on
and the player is in one of the two riot boxes, every 500 ms (when the game time ÷ 500 changes) it
picks a point at a random angle, 35 + 25*r* m from the camera; the ground height there must come
from a hit entity and be above 0.5 m. If the point is in front of the camera (direction · camera
forward > 0.2) it gets a `riot_smoke` effect; otherwise a riot fire with chance 1/2 (30000 ms, 5
generations; its size argument 0.5–2.5 is ignored, strength 1.0), else the smoke. Then **grouping**
for light: repeatedly, the strongest unvisited active fire and all unvisited active fires within 6 m
(horizontally) form a group; with total strength > 4: a static shadow at the strongest fire (size
min(7, total − 3) × 1.2, colour (64, 50, 32) × (0.6 + 0.4 *r*)); with total > 6 also 4 coronas
around the strongest fire. **[V]** (the shadow and corona parameters **[D]**)

### Extinguishing **[V]** (spray and point; the script commands and ped cases **[D]**)

- **Spray / water** (extinguisher, fire truck cannon, rain of water): every active fire within the
  radius loses (amount ÷ 50) × timestep strength and makes steam particles; it is flagged "being
  extinguished". Below 0 (exactly 0 survives) it goes out; if the integer part of the strength changed, the effect is
  re-created (smaller). Returns whether any fire was hit.
- **Point**: all fires within a radius go out (and lose their script flag).
- Script commands put out one script fire, all script fires, or clear the script flags.
- A ped entering deep water, dying in some ways, or a fire-proof ped's own fire also go out (ped
  pages).

### Damage of burning peds

A burning ped gets, from its AI each frame, an "on fire" event; if its current task cannot be aborted
it gets a damage event instead (cause 37, damage 5, piece 3) ([damage.md](damage.md)). While burning
(the burning task), each frame the ped's damage response is computed directly — no damage event, no
hit animation — with damage = the ped's fire damage multiplier × 500 × timestep ÷ 1000 (cause 37,
piece 3, the fire's starter as attacker); the stats scaling and armour still apply. None for a
fire-proof ped. **[V]** The player burns for 5 s at most (or until swimming)
and then the fire goes out.

## Interactions

- [explosions.md](explosions.md), [firing.md](firing.md) (flamethrower, molotov), scripts: sources.
- [damage.md](damage.md), [vehicles/damage.md](../vehicles/damage.md): what burning does.
- [world/queries.md](../world/queries.md): ground tests, the "fire if something is there" helper.
- [ai/tasks.md](../ai/tasks.md): burning peds, firemen.

## Fidelity notes

- The size argument of most start calls is unused; fires always start at strength 1.0.
- Growth stops just below each whole number; only merges cross it.
- The fire grid wraps every 32 m: two places 32 m apart share a cell.
- A ped in a burning car keeps the car at 75 health while the fire lasts.

## Open questions

- The meaning of record flag 4 (set when created, tested when a record is forced).
- Why fire near a bike sets the player on fire, wherever the player is.
