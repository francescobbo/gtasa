# Weapons: explosions

## Purpose

An explosion is a short-lived record at a point. It shows an effect, makes a sound, shakes the
camera and starts fires. Once, it pushes and damages every vehicle, ped and object within its
radius. Grenades, rockets, burning vehicles, mines, scripts and exploding objects all go through it.

## Concepts

- **Explosion record**: one of **16** slots.
- **Explosion type**: a number 0–12 (table below). Scripts use the same numbers.
- **Blast**: the one-time push and damage. It happens when the explosion is created, or when its
  delay ends.
- **Invisible explosion**: an explosion with radius and damage 0 (no blast; effects and sound only).
- **Fuel jets**: up to three short bursts of burning fuel that vehicle explosions throw out.
- **Big blast**: types 2, 5, 8, 9 and 10. Only a big blast shortens a running car-bomb timer.

## Data

### Explosion record **[V]**

| Field | Meaning |
|---|---|
| Type | 0–12 |
| Position | metres (for the molotov the unsnapped point, see below) |
| Radius | metres; starts at 1.0 and is then set by type; grows by the expansion rate |
| Damage | blast strength |
| Force scale | multiplies vehicle damage of the blast (1.0; 0.2 for type 3) |
| Expansion rate | 0.5 per time step |
| Creator, victim | references |
| Start time | ms; 0 = the blast already happened (or there is no delay) |
| Expire time | ms (now + lifetime); decides when the record ends |
| End time | ms; set to now for types 4–7, never read **(dead in the original)** |
| Active | a byte counter: 0 = free, 1, 2, … frames alive |
| Make sound | flag |
| Ground z | molotov, set in its first frame |
| Fuel jets | 3 × (direction, offset, speed); fuel time in ms |

### Explosion types **[V]**

| Type | Use | Radius | Damage | Lifetime (ms) | Effect | Fires | Big |
|---|---|---|---|---|---|---|---|
| 0 | grenade | 9 | 300 | 750 | `explosion_small` | – | no |
| 1 | molotov | 6 | 0 | 3000 | `explosion_molotov` (sound −36 dB) | 0–3 | no |
| 2 | rocket | 10 | 300 | 750 | `explosion_small` | 0–3 | yes |
| 3 | weak rocket | 10 | 200, force scale 0.2 | 750 | `explosion_small` | 0–3 | no |
| 4 | car | 9 | 300 | 4250 | `explosion_medium` at the engine | – | no |
| 5 | quick car | 9 | 300 | 4250 | `explosion_medium` at the engine | – | yes |
| 6 | boat | 25 | 600 | 3000 | `explosion_large` | – | no |
| 7 | aircraft | 25 | 600 | 3000 | `explosion_large` | – | no |
| 8 | mine | 10 | 150 | 750 | none (sound only) | – | yes |
| 9 | object | 10 | 150 | 750 | none (sound only) | 0–3 | yes |
| 10 | tank fire | 10 | 150 | 750 | `explosion_large` | – | yes |
| 11 | small | 3 | 90 | 750 | `explosion_small` | – | no |
| 12 | RC vehicle | 3 | 90 | 750 | `explosion_tiny` | – | no |

Lifetimes count from now (not from the end of the delay). An invisible explosion gets radius 0 and
damage 0. A weak rocket (3) keeps damage 200 even when invisible, but with radius 0 its blast hits
nothing.

## Behaviour

### Creating an explosion **[V]**

Inputs: victim (optional), creator (optional), type, position, delay (ms), make sound, camera shake
(−1 = default), invisible.

1. If the creator is the player ped: the player's havoc counter +5 and the chase value +7.0
   ([ai/wanted.md](../ai/wanted.md)). This happens even if creation then fails.
2. Take the first record with active = 0. If all 16 are in use, fail.
3. Set position, radius 1.0, type, damage 0, ground z 0, force scale 1.0. Replace the creator and
   victim references. Active = 1. Store "make sound". Fuel time = 0.
4. Fuel jets: jet 0 always, jets 1 and 2 each only if rand() < 0x3fff. For a jet, five new draws
   (*r* = rand()/32767) give: direction (*r*·2 − 1, *r*·2 − 1, *r*·0.8 + 0.2), offset *r*·1.5 +
   0.5, speed *r*·10 + 20. A jet that is not made gets offset 0 (it is then never drawn).
5. Start time = now + delay if delay ≠ 0, else 0.
6. Type settings come from the table. Special cases:
   - **Molotov**:
     - Find the ground below z + 3. If found, the explosion's working height becomes the ground. The
       **record keeps the original z**.
     - The snapped height is used for: the effect, the water test, the shadow, the blast and the
       shake.
     - The original height is used for: the sound, the fires, and every later frame.
   - **Car types (4, 5)**:
     - With a victim: a crime report (vehicle blown up, [ai/wanted.md](../ai/wanted.md)).
     - Then the `explosion_medium` effect at the vehicle model's engine position (its dummy 7),
       relative to the vehicle.
     - With no victim, or a victim with no render object: no effect and no sound.
   - **Mine (8)**: a ground test whose result is not used.
7. **Effect and sound**:
   - The effect is created at the position, relative to the victim when there is one.
   - With "make sound", the explosion sound plays at the record's position, **only if the effect was
     created**. Types 8 and 9 have no effect and play the sound directly.
8. If there is a victim: an "interesting event" (explosion) for it.
9. **Molotov over water**:
   - Test: the snapped point is below the water surface (without waves).
   - Result: the explosion is **cancelled**. The record is freed, creation fails, and nothing below
     happens.
   - Already done at this point: steps 1, 3 and 8. The references stay registered.
10. **Fires** (types 1, 2, 3, 9):
    - Count *n* = (rand() − 2) & 3 for the molotov, (rand() + 1) & 3 otherwise (0–3 fires).
    - Position of fire *k*: the record position. For *k* > 0, x then y each move by *r* × 8 − 4.
    - Ground: found below z + 3 (record z). A fire starts only if the ground was found and is within
      10 m of the record's height.
    - Fire parameters: lifetime int((*r* × 0.4 + 0.8) × 7000) ms, 3 generations, the creator as
      starter ([fire.md](fire.md)).
    - If *n* > 0 and the creator is the player ped, a stat counts it.
11. A permanent ground shadow (scorch) at z + 5: size 8, intensity 200, 30 s, draw distance 10.
12. If damage ≠ 0 and start time = 0: the **blast**, now, at the (snapped) position.
13. **Camera shake** at the position:
    - Strength: the argument, or by default 0.2 (molotov) or 0.6 (others).
    - Types other than the molotov also get a pad rumble: 300 ms, strength 128, scaled by distance.
      It runs on pad 0, and also on pad 1 in co-op.

### Each frame **[V]**

For each record with active ≠ 0, in index order:

1. **Delayed explosions**: if start time ≠ 0:
   - while now ≤ start time, wait;
   - then set start time = 0, and if damage ≠ 0 apply the **blast** with the current radius, at the
     record position.
   - Nothing else happens in that frame.
2. Radius += 0.5 × timestep.
3. By type:
   - **0, 2, 3, 7, 8, 9**:
     - On odd frames, a point light: radius 20, colour (1, 1, 0.5).
     - Aircraft (7): each frame a random draw. With chance 5 % and a victim, a new **rocket**
       explosion (2) at the victim's position: chain explosions of a burning aircraft wreck.
   - **1 (molotov)**:
     - Peds in the box |dx|, |dy| < 6 and |dz| < 5 are set on fire. The creator ped counts only
       within 3 in x and y. Skipped: dead peds, peds in a vehicle, peds already burning or fire
       proof. Some peds (by a ped flag) burn only when the creator is the player. Fire: 7000 ms,
       2 generations.
     - Vehicles in the same box are set on fire, except wrecked, burning or fire-proof vehicles.
       Fire: 7000 ms, 100 generations.
     - A world fire starts at the point if a building or object is within 0.1 m and no fire is
       within 2 m. Fire: 7000 ms, 100 generations, no starter
       ([world/queries.md](../world/queries.md)).
     - In its first frame: the ground z, from a vertical line starting at z + 5.
   - **4, 5, 6**:
     - With chance 1/32 and a victim: a ground-tested fire at the victim's position plus a random
       horizontal direction of length 1–2, 2 m up. Fire: 0 generations, test depth 10.
     - On odd frames, a light: radius 15, colour (1, 0.7, 0.5).
   - **10, 11, 12**: nothing.
4. **Lifetime**:
   - If int(expire time − now) > 0, the active counter goes up by 1. Otherwise the record is freed.
   - The counter is a byte. After 255 frames it wraps to 0, and that frees the record early
     **(original bug)**. This happens to long explosions at high frame rates, for example a car
     (4250 ms) above about 60 fps.
5. **Fuel jets**:
   - Fuel time += int(timestep ÷ 50 × 1000).
   - For types 4–7, while fuel time ≤ 200 ms: each jet with offset > 0 spawns
     `explosion_fuel_car` at position + direction × (fuel time × 0.001 × speed + offset).

### The blast **[V]**

Inputs: centre, radius *R*, damage *D*, the victim (an entity to spare), the creator, "big", force
scale *k*.

The blast visits the vehicles, peds and objects of the **repeat sectors** that cover centre ± *R*.
One entity can be visited more than once; see [world/queries.md](../world/queries.md), *Explosion
push*. For each entity, with *d* = |position − centre| (3D):

1. Skip if *d* ≥ *R*.
2. An object first gets a chance to explode itself (object rules).
3. Skip entities with the "explosion proof" flag, and peds in vehicles.
4. Scale *s* = min(1, 2 × (*R* − *d*) ÷ *R*). It is at full strength inside half the radius.
5. **Static entities** (flag "static" or "waiting for collision"):
   - An object that is not fixed becomes dynamic if its uproot limit < *D*, or if it is one of two
     special models. A glass object is shattered instead.
   - One special breakable model creates its effect once.
   - One special model is meant to lose 2*s* health when the player caused the blast. The code
     subtracts a value that is not the scale, so in practice it loses about nothing
     **(original bug)**.
   - Static objects take *s* × 300 damage (cause 51) ([damage.md](damage.md), *Objects*).
   - Other static entities that use collision become dynamic.
6. Entities that are still static, or do not use collision, stop here.
7. **Common push**:
   - Impulse *I* = *s* × *D* × (mass ÷ 1400).
   - Direction = (position − centre) ÷ max(*d*, 0.01). A negative z is set to 0.
8. **Vehicles**:
   1. A bike (subtype 10) with a driver: the driver gets a knock-off-bike event and a damage event
      (cause 51) of int(*s* × 1100 × *k*).
   2. Vehicles on a simple path are taken off it.
   3. The vehicle takes damage *s* × 1100 × *k* (cause 51) from the creator
      ([vehicles/damage.md](../vehicles/damage.md)).
   4. A "big" blast with a running bomb timer: timer = timer ÷ 10 + 1, so the bomb goes off almost
      at once.
   5. The push point is found with a sphere of radius *d* around the centre, tested against the
      vehicle's collision box:
      - direction: the inward box normal, in world space. A z below −0.2 becomes −0.2; a z between
        0 and 0.2 gets + 0.2;
      - *s'* = min(1, 2 × (*R* − *d'*) ÷ *R*), with *d'* the distance from the centre to that point.
        For the spared victim, *s'* × 0.2;
      - impulse = min(1, mass ÷ 3000) × *D* × *s'*. If 3 × impulse < (velocity of that point ·
        direction) × mass, the impulse is reduced by that amount, but not below 0;
      - the force is applied at the point, except on fixed vehicles.
   6. Planes (subtype 4) also take 1000 collision damage at that point (cause 51). This happens even
      when the sphere test fails; the point is then the centre of the plane.
9. **Peds**:
   - **Attached to something**:
     - if it is attached to a wrecked vehicle: a damage event of 1000;
     - otherwise: a damage event of *s* × 250;
     - in both cases there is no push.
   - **Not attached**:
     1. *I* is capped at mass × 0.25. If 2 × *I* < (velocity · direction) × mass, *I* is reduced by
        that amount, but not below 0.
     2. Lift: 4.0 if the ped stood on the ground (it then no longer does), else mass × 0.008 ×
        timestep.
     3. Move force = direction × *I* + (0, 0, lift).
     4. A damage event of *s* × 250 (cause 51, piece 3).
   - A ped creator gets a crime report: 5 for a cop victim, else 4.
   - The force scale *k* does **not** apply to peds.
10. **Objects** (not fixed and not "explosion-move proof"):
    1. A direction z below 0.1 becomes 0.2.
    2. *I* is reduced as for vehicles, but with 4 × *I*.
    3. Move force direction × *I*.
    4. Turn force direction × *I* × min(1, turn mass ÷ mass), applied at half the bounding radius
       above the centre.
    5. Then *s* × 300 damage (cause 51). Objects that skip the push also take this damage.

## Interactions

- [projectiles.md](projectiles.md), [firing.md](firing.md): sources.
- [fire.md](fire.md): fires that explosions start.
- [damage.md](damage.md): the damage events. [vehicles/damage.md](../vehicles/damage.md).
- [world/queries.md](../world/queries.md): the sector walk.
- [game/camera.md](../game/camera.md): camera shake.

## Fidelity notes

- The blast of a delayed explosion happens once, when the delay ends. Its lifetime still counts from
  creation.
- Explosions with damage 0 (molotov, invisible) never push.
- A burning aircraft wreck keeps spawning rocket explosions at its position (5 % per frame).
- An entity in two repeat sectors is pushed and damaged twice (see world/queries.md).
- The frame counter in a byte ends long explosions early at high frame rates.
- A molotov's later frames use its unsnapped height.
- A car explosion without a victim is silent.

## Open questions

- The two special models that always uproot, the special breakable model and the special
  health model. They are runtime model ids; see the object pages.
- What the "interesting event" list is used for (ai pages).
