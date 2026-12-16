# Peds: the ped as a physical entity

## Purpose

A ped is a person in the world: the player or any other character. This page describes the parts
every ped shares: its per-frame control step, how its animations move it, how it turns, how it
stands on and collides with the world, falls and lands, takes damage, floats in water and sits in
vehicles. What a ped decides to do (tasks and events) is on [ai/tasks.md](../ai/tasks.md),
[ai/events.md](../ai/events.md) and [ai/task-catalogue.md](../ai/task-catalogue.md). The player's
own rules are on [peds/player.md](player.md).

## Concepts

- **Ped state**: a number that says what the ped is doing at the highest level (for example
  "dying", "dead", "arrested", "driving"). Tasks set it. The states this page needs: **1** (a
  state with harder landing limits, see *Landing damage*), **9**, **41**, **54** dying, **55**
  dead, **63** arrested. **[D]**
- **Move state**: how the ped's legs move. **[D]**

  | Value | Meaning |
  |---|---|
  | 0 | none (not set yet) |
  | 1 | still |
  | 2 | turning left on the spot |
  | 3 | turning right on the spot |
  | 4 | walking |
  | 5 | (jogging; no move animation of its own) |
  | 6 | running |
  | 7 | sprinting |

- **Animation shift**: the root motion of this frame's animations ([peds/animation.md](animation.md#root-motion-v)),
  in the ped's own axes (x right, y forward). It is the ped's wanted movement.
- **Heading**: the ped's current heading and its **aim heading** (the heading it wants). The ped
  turns from one to the other at a rate from its ped stats.
- **Standing**: a ped flag that is set when the ground probe hits ground this frame. The previous
  frame's value is kept as **was standing** (the flag *Set by the ped ground test* on
  [core/entities.md](../core/entities.md) is part of this pair). **[D]**
- **Ped type** 0 and 1 are players ([formats/ped-config.md](../formats/ped-config.md)).

## Data

### Per ped (the parts this page uses) **[D]**

| Value | Type | Meaning |
|---|---|---|
| ped state, move state, last move state | integers | See *Concepts*. |
| current heading, aim heading | float, radians | Facing direction and wanted direction. |
| heading change rate | float, degrees per time step | From the ped stats ([formats/ped-config.md](../formats/ped-config.md)); 15 before stats are set. |
| heading change blend | float, −1 to 1 | Ramps the turn speed up and down. |
| animation shift (local x, y) | float | Root motion of the frame, from the animation update. |
| animation shift (world x, y) | float | The same as a velocity in world axes. |
| slope pitch, slope roll | float, radians | Body lean on slopes. |
| surface normal, contact surface | vector, surface type | From the last ground hit. |
| standing-on entity, contact offset | entity, vector | The entity under the feet (if any) and the contact point. |
| ceiling height | float | Lowest ceiling found this frame; 99999.992 = none. |
| health, max health, armour | float | 100, 100, 0 for a new ped. |
| bleeding frames | integer | Frames of blood drops left. |
| random seed | 16 bits | Per-ped random value, for animation speed and timing spread. |
| money | integer | Cash carried, dropped when killed. |

## Behaviour

### The control step **[D]**

The world update calls each ped's control step once per frame, after the animation update
([world/world.md](../world/world.md#the-per-frame-update-v)). In order:

1. Audio update. For players holding a molotov: start or stop the flame effect at the right hand.
2. Two early exits: a ped flag that skips control; and a ped flag that skips control when the
   player is in an interior area or below height 950.
3. Every 32 frames (spread by the random seed): drop references to deleted entities.
4. Clump alpha: −8 per frame while a fade-out flag is set (minimum 0), else +16 (maximum 255).
5. Clean up the "ignore collision with my vehicle" flag when the ped no longer touches it.
6. Clear the per-frame flags (standing, was-standing pair handling, in-water and others); ceiling
   height = 99999.992. Fade the gun flashes.
7. Buoyancy (*In water*). Players: wetness +1 per frame (up to 100) while more than 50 % under
   water, else −1.
8. A standing ped on an entity that is itself postponed (or on a train) is postponed too
   ([core/entities.md](../core/entities.md)): the step ends here.
9. Tasks and events, first part ([ai/tasks.md](../ai/tasks.md)).
10. Not standing and z speed > 0.25: players clamp z speed to 0.25; others multiply the whole
    speed by 0.95^*t*.
11. Physics: a non-player that stands still (standing, zero speed, move state 0 or 1, zero
    animation shift, state not 41, not in a vehicle, not on an entity) skips physics this frame;
    every other ped runs the general physical step
    ([physics/rigid-body.md](../physics/rigid-body.md)), which calls *World collision* below.
12. Give a pending weapon. Footsteps.
13. Tasks and events, main part.
14. Turning and lean (not when dead).
15. Move speed.
16. Move animation (*Move animation*).
17. Blood drops while bleeding (every 4th frame, within 50 m of the camera).
18. Ped stats per-frame update, speech, weapon sounds.

### Movement from animation **[D]**

The ped does not push itself with forces. Its walk comes from the root motion of its movement
animations:

1. The animation update writes the root's movement in the ped's local axes (x right, y forward)
   into the animation shift.
2. *Turning and lean* turns it into a world velocity: with *f* = dot(forward, surface normal) and
   *r* = dot(right, surface normal),
   world shift = local y × sqrt(max(1 − *f*², 0)) × forward + local x × sqrt(max(1 − *r*², 0)) × right
   (x and y only), then divided by *t* (per time step). When *t* < 0.01 (and a frame-step flag is
   clear) it is multiplied by 0.01 instead.
3. *Move speed* sets the ped's horizontal speed towards it (next section).

So the walking speed is the animation's root speed × its playback speed × blend. Changing the
animation speed changes the walking speed; see *Move animation speed*.

### Move speed **[D]**

1. Not standing: only swimming, jet pack and one climbing task keep control; they just set the
   matrix to the heading (rotation about z only). Others: nothing.
2. Attached to an entity: nothing.
3. Set the matrix to the current heading (z rotation only).
4. Wanted change *d* (x, y):
   - not on an entity, ground not a steep slope (or a flat normal): *d* = world shift − speed;
   - not on an entity, steep slope: speed = (0, 0, −0.001); *n* = the normal's horizontal part,
     normalised; *d* = world shift + 0.02 *n*; if dot(*d*, *n*) < 0, remove that part (cannot walk
     up the slope);
   - on an entity: *s* = the entity's speed at the contact point (for a non-player on a boat: the
     boat's speed plus turn speed × offset, with a centripetal correction −|turn|² × offset × *t*,
     and the ped's z speed = *s*.z). *d* = world shift + *s* − speed. Both headings turn with the
     entity: += entity turn speed z × *t*.
5. Limit of |*d*| per step:
   - on nothing, or on a static or attached entity: no limit, except 0.01 *t* when a ped flag
     **[?]** is set and the ped is on nothing;
   - on a vehicle: dying → 0.002 *t*; bike moving faster than 0.2 (speed² > 0.04) → 0.0002 *t*;
     car → 0.01 *t*; other vehicle types → no limit;
   - on another physical entity → 0.01 *t*.
6. speed x, y += *d* (scaled to the limit).

On solid ground the speed equals the animation shift every frame: there is no inertia.

### Turning and lean **[D]**

Skipped (except the lean part) when the ped is in a vehicle or entering one, dying, dead or
arrested.

1. Rate *k* = heading change rate × π/180 × *t*. Wrap both headings into one turn; *Δ* = aim −
   current (shortest way).
2. Turn blend: players use 1.0. Others: when *Δ* > 0 and blend < 0, blend = 0.1; when *Δ* < 0 and
   blend > 0, blend = −0.1.
3. *a* = |blend|:
   - *Δ* > *k a*: heading += *k a*; blend += 0.1 *t* (max 1); "turned".
   - *Δ* < −*k a*: heading −= *k a*; blend −= 0.1 *t* (min −1); "turned".
   - player, or |*Δ*| ≤ 0.1 *k*: heading = aim; blend = max(|*Δ*| / *k*, 0.1).
   - otherwise: heading += *Δ*/2; blend /= 2.
4. A non-player that is still (move state 0 or 1), turned, and is not using a gun or fighting gets
   move state 2 (turn left, *Δ* > 0) or 3 (turn right). Move state 2 or 3 otherwise goes back to 1.
5. Slope lean (only when the IK slope option is on): when walking or faster on a non-stair
   surface: pitch = 0.75 pitch + 0.25 asin(*f*), roll = asin(*r*) (dying or a flag: roll only).
   Still, on stairs, or a flag: pitch and roll × 0.9^*t*, and 0 when |pitch| ≤ 0.01 or |roll| ≤
   0.02.
6. World animation shift (see *Movement from animation*).

**Turn on the spot to the aim heading** (used by tasks): heading −= *Δ*/5 per call until |*Δ*| ≤
0.05.

### Move animation **[D]**

Called after the move speed. Nothing happens when the ped is dying or dead, crouching, or
attached. If the move state equals the last one: only re-apply the animation speed when walking or
faster and |slope pitch| > 0.01. Move state 0 only records itself.

When the state changes to walk, run or sprint, every partial animation that has neither *Fade out
at end* nor *Upper-body action* fades out (delta −2.0, *Delete when faded*), and aiming and
look-at stop.

| New move state | Animation blended in | Rate |
|---|---|---|
| 1 still | group's slot 3 (idle) | 4.0 |
| 2 turn left | `default` ID 137 (`Turn_L`) | 16.0 |
| 3 turn right | `default` ID 138 (`Turn_R`) | 16.0 |
| 4 walk | group's slot 0 | 1.0 |
| 6 run | group's slot 1 | 1.0 (3.0 in ped state 9) |
| 7 sprint | group's slot 2; group 54 (`player`) slot 2 when the ped's group leader is running or sprinting | 1.0 |

"Group" is the ped's movement animation group ([formats/anim-config.md](../formats/anim-config.md)).
Then the animation speed is set (unless a ped flag forbids it).

**Move animation speed**: *c* = slope pitch clamped to ±0.3. Mission peds: speed = 1.0 + *c*.
Other peds: speed = 1.2 + *c* − 0.4 × random seed / 32767, so between 0.8 and 1.2 on flat ground,
faster uphill. The player's move animations are on [peds/player.md](player.md#pad-to-movement-d).

### Footsteps **[D]**

Footsteps need the standing flag. The walk-cycle blend is the sum of the blend amounts of
associations with *Walk cycle*; the other blend sums all other associations, except those with
*Upper-body action*, the fight idle (animation ID 223), and non-partial ones while crouching. A
step happens only when walk-cycle blend > 0.5 and other blend < 1.0. Step times in the cycle (of
length *L*): *L* × 1/15 and *L* × 0.5 + *L* × 1/15; crouching adds 0.2 s to both. A step fires
when the cycle time crosses one of them in this frame. A step makes a sound, dust or splashes by
surface, and for the player a loudness event (see [ai/events.md](../ai/events.md)).

On loose surfaces a fat or tired walk loses grip: the root shift is scaled (loose 0.5, sand 0.2,
wet 0.3) **[D]**.

### World collision **[D]** (outline) / **[V]** (landing damage)

The ped's collision model is a set of spheres (from its model's collision,
[formats/col.md](../formats/col.md)); the general rules are on
[physics/collision.md](../physics/collision.md). The ped adds a ground probe and its own contact
response:

1. **Ground probe**: a line from the ped's position down 1.0 (z 0 to −1 in the ped's frame), 0.15
   *t* longer when the ped was standing. The ped's body spheres are not used against the ground.
2. **Step up**: on a hit, when the ped was not standing, or its z is below hit z + 1.0 (hit z + 3
   on boats), the ped's z becomes hit z + 1.0, but not above ceiling height − top sphere.
3. **Steep ground**: a hit normal with z below 0.867 slides the ped along the slope (a contact
   point 0.35 along the normal).
4. **Landing damage**: see below. Then standing is set and z speed = 0.
5. **Ceiling**: hits above set the ceiling height.

**Landing damage [V]**: only when the ped was **not** standing in the previous frame, the hit
entity is not its vehicle and not the entity it ignores. Relative speed *v* = ped speed − hit
entity speed (when the entity is a vehicle, ped or object), *h* = its horizontal length.

1. Limits: horizontal 0.33, vertical −0.25; in ped state 1: 0.66 and −0.375.
2. Damage happens when *h* > horizontal limit (unless a ped flag **[?]** says to ignore it) or
   *v*.z < vertical limit.
3. Damage = max(*h* − 0.25, 0) × 100 + max(−0.25 − *v*.z, 0) × 400. On a soft-landing surface
   ([formats/surface-data.md](../formats/surface-data.md)) the two 0.25 become 0.375 and −0.375.
   When *v*.z < −0.6: damage = 500 (fatal).
4. Direction: from the horizontal relative speed reversed (a quadrant), or "front" when the speed
   is below 0.01 on both axes.
5. A damage event with weapon type 54 (fall), body part 3 (torso), is made; if it affects the ped,
   the damage is computed and the event is queued ([ai/events.md](../ai/events.md)).

If there is no hard landing, but the fall animation (`default` ID 120, `FALL_fall`) is playing and
*v*.z < −0.016 *t*: a damage event of 15.

**Collision sub-steps**: attached peds: 1. A non-player with |speed|² × *t*² < 0.09: 1. Player:
ceil(distance / 0.3), at least 2; standing on an entity: ceil(2 × distance / 0.3), at least 4.
Other non-players: ceil(distance × 1.5 / 0.3), and the elasticity is doubled. **[D]**

### Falling **[D]**

Being in the air is the absence of the standing flag. Gravity is the general one
([physics/rigid-body.md](../physics/rigid-body.md)); a rising non-player loses 5 % of its speed
per time step above z speed 0.25, a player is clamped to 0.25 (step 10 of the control step).
Falling, landing and getting up are tasks (in air, fall, land, get up:
[ai/task-catalogue.md](../ai/task-catalogue.md)). There is no physical ragdoll in this game:
deaths and falls play animations; the IK system only bends limbs for aiming, looking and slopes.

### Health, armour and damage **[D]** (unless marked)

Damage reaches a ped as a damage event with an amount, a weapon type and a body part. The weapon
side (amounts per weapon, hit tests) is on [weapons/damage.md](../weapons/damage.md). The ped side:

1. **Damage stats [V]**: the player takes the damage × 0.33 (double constant); other peds ×
   their ped stat's defend weakness ([formats/ped-config.md](../formats/ped-config.md)). Then
   friendly fire is reduced to damage × 0.1, capped at 12.5, in three cases:
   - the attacker is a player, the victim is in the same ped group, the weapon type is not 51 or
     37 (`FTHROWER`), and the damage is not the special value 5555.55;
   - the attacker is a non-player ped and the victim is a player who respects or likes the
     attacker (no weapon or special-value test);
   - the attacker is a non-player ped, the victim is a mission ped in the same group, and the
     weapon is not 51 or 37.
2. **Armour** absorbs the damage first, except for drowning (53) and falling (54).
3. **Instant kill** rules (headshots and similar) are on [weapons/damage.md](../weapons/damage.md).
4. **Will it kill**: health − damage < 1 → the ped dies. Falling damage does not go below 5 when a
   ped flag protects it.
5. Hit speech; bleeding for 200 frames from knives, katanas and chainsaws (weapon types 4, 8, 9).

### Death **[D]**

Death is a task ([ai/task-catalogue.md](../ai/task-catalogue.md)). When the ped state becomes
dying (54) or dead (55), the ped leaves its cover point and loses its radar blip. Dying or dead
peds: no move animation, no turning (dead), buoyancy factor 1.8. The player's death leads to
*Wasted* on [peds/player.md](player.md#wasted-and-busted-d).

### In water **[D]**

Each control step (unless the ped is in a vehicle):

1. Buoyancy factor = 1.1 (1.8 when dying or dead) × mass × 0.008, passed to the buoyancy test
   ([physics/buoyancy.md](../physics/buoyancy.md)).
2. Not in water: clear the in-water flag; done.
3. In water: a splash when z speed < −0.01 on entry; the buoyancy force is applied; a non-player
   that is deep enough (0.75 of its height) gets an in-water event; speed is damped × 0.9^*t*.
4. Players: the head (bone 5, + 0.1) below the water surface drains breath
   ([peds/player.md](player.md#breath-under-water-d)).

Swimming and climbing are tasks ([ai/task-catalogue.md](../ai/task-catalogue.md)).

### Placement in a vehicle **[D]**

While a ped sits in a vehicle, its matrix is set each frame from the vehicle:

1. Seat offset from the vehicle model's seat dummies: the driver uses the front seat, mirrored to
   the left (x negated) except on boats and bikes; a BMX lowers it by |jump input| × 0.001.
   Passenger 1 uses the rear seat on bikes and quads, else the front seat; passenger 2 the rear
   seat mirrored; passenger 3 the rear seat. Boats use their own seat dummy.
2. The base matrix is the vehicle's; bikes use their lean matrix; model 532 adds the rotation of
   its moving part.
3. Position = base position + base rotation × offset.
4. Heading = the vehicle's heading. With handling animation group 13, passenger 2 faces −90°
   (and sits 0.6 forward), passenger 3 faces +90°. Aim heading = heading.

Getting in and out are tasks ([ai/task-catalogue.md](../ai/task-catalogue.md)).

### Creating a ped **[D]**

When the model is set: animation data is created, the root-motion output of the clump is the
ped's animation shift, and the money carried is rand() % 50 + 20 for ped model groups 1 and 6
(**[?]** which groups), else rand() % 25; 3 % of peds carry 400.

## Interactions

- Animation: [peds/animation.md](animation.md).
- Physics: [physics/rigid-body.md](../physics/rigid-body.md),
  [physics/collision.md](../physics/collision.md), [physics/buoyancy.md](../physics/buoyancy.md).
- Tasks and events: [ai/tasks.md](../ai/tasks.md), [ai/events.md](../ai/events.md),
  [ai/task-catalogue.md](../ai/task-catalogue.md).
- Damage per weapon: [weapons/damage.md](../weapons/damage.md); weapon types:
  [formats/weapon-config.md](../formats/weapon-config.md).
- Ped stats (heading change rate, defend weakness): [formats/ped-config.md](../formats/ped-config.md).
- Surfaces (soft landing, steep slope, stairs, footstep effects):
  [formats/surface-data.md](../formats/surface-data.md).
- Time-step scaling: [core/conventions.md](../core/conventions.md#scaling-by-the-time-step-d).

## Fidelity notes

- Ped walking speed comes from animation root motion, not from a speed value. On solid ground
  there is no acceleration.
- Landing damage is checked only on the first contact after being in the air.
- The fall damage of 500 for *v*.z < −0.6 replaces (does not add to) the formula.
- When the lean decays for a walking non-player without slope IK, the decayed roll is set to 0
  anyway **(original bug)**: the decay has no effect.
- Off-screen peds keep walking (root motion is still produced).

## Open questions

- Names of the ped flags marked **[?]**: the "ignore horizontal landing speed" flag and the
  move-speed limit flag.
- Ped states other than 54, 55 and 63 (their full list belongs to the task pages).
- Which model groups give the higher money roll.
