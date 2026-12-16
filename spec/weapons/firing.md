# Weapons: firing

## Purpose

A weapon in a ped's hand (or a vehicle's gun) turns "pull the trigger" into effects in the world:
a ray that hits the first thing on its line (instant hit), a thrown or launched object
([projectiles.md](projectiles.md)), a short-lived cone of flame or spray, a photograph, or a melee
strike ([damage.md](damage.md)). This page describes one weapon's state machine (ready, firing,
reloading, out of ammo), when it may fire, how ammunition and clips are counted, how each fire
type builds its shot, the bullet line test, accuracy and spread, lock-on and auto-aim, and the
drive-by. The static numbers (range, damage, clip, animation loop times, flags) come from
`weapon.dat` ([formats/weapon-config.md](../formats/weapon-config.md)).

## Concepts

- **Weapon slot**: each ped holds up to 13 weapons, one per inventory slot (the slot column of
  `weapon.dat`). One slot is current.
- **Weapon**: per slot, the weapon type, a **state**, the **total** ammunition (including the clip),
  the rounds **in the clip**, a **timer** (an absolute game time in ms whose meaning depends on the
  state), a flag "second gun" (dual pistols), and the handle of a running particle effect
  (flame / spray).
- **Weapon record**: the `weapon.dat` data, selected by type and **skill level**
  ([weapon-config.md](../formats/weapon-config.md), *Record selection*). Most firing code reads the
  record of the shooter's current skill; a few steps read the standard (skill 1) record. Each step
  below says which.
- **Fire type**: melee, instant hit, projectile, area effect, camera, use.
- **Range multiplier**: a factor (1, 2 or 3) applied to a weapon's ranges for some target/camera
  combinations (see *Range multiplier*).
- **Attack-button counter**: a float of the player that grows with every shot and widens the
  player's spread (its decay belongs to [peds/player.md](../peds/player.md)).
- Weapon type numbers are those of [weapon-config.md](../formats/weapon-config.md). Two internal
  projectile types exist beyond the file: **58** (flare, fired by aircraft) and the explosion
  pseudo-weapon **51** used as the damage cause of explosions; **37** (flamethrower) is also the
  damage cause of fire, **53** and **54** are special damage causes ([damage.md](damage.md)).
- Camera mode numbers are those of [game/camera.md](../game/camera.md).

## Data

### Per weapon (runtime) **[V]**

| Field | Type | Initial value (new weapon of type *t* with *n* rounds) |
|---|---|---|
| Type | weapon type | *t* |
| State | 0 ready, 1 firing, 2 reloading, 3 out of ammo, 4 (see *State 4*) | 0 |
| Total | integer | min(*n*, 99999) |
| In clip | integer | min(total, clip size) if total ≠ 0, else 0. The clip size is that of the record at the owner's skill (when given an owner) or of the skill-1 record. |
| Timer | ms, absolute | 0 |
| Second gun | flag | unchanged by initialisation |
| Effect handle | – | none |

Giving a weapon also takes a reference on the weapon's model 1 and model 2 (if not −1); removing it
releases them and resets type, state, total, clip and timer to 0.

**Reload (clip refill)**: if total ≠ 0, in clip = min(total, clip size of the record at the
owner's skill, or the skill-1 record when there is no owner). The comparison is unsigned.

**Has ammunition to use**: always true for types 0–5, 8–14 and 46 (fists, melee items, parachute);
otherwise true when total ≠ 0. **[V]**

### Constants **[V]**

| Constant | Value |
|---|---|
| Ammunition cap | 99999 |
| "Infinite" NPC ammunition threshold | 25000 |
| Base spread distance | 5.0 m |
| Spread growth per attack-button unit | 0.75 |
| Spread rotation rate | 0.0062831854 rad per ms (one turn per 1000 ms) |
| Shotgun spread constant | 0.05 |
| Shotgun pellets | 15 (SPAS-12: 8) |
| Pellet cone scale | 1.3 |

## Behaviour

### State machine **[V]**

```mermaid
stateDiagram-v2
    [*] --> Ready
    Ready --> Firing: shot fired
    Firing --> Firing: shot fired (timer passed)
    Firing --> Ready: now > timer
    Firing --> OutOfAmmo: now > timer, non-melee, total = 0
    Firing --> Reloading: clip emptied, total > 0
    Reloading --> Ready: now > timer (clip refilled)
    State4 --> Ready: next update
```

The **update** runs every frame for the current weapon of every ped (the ped pages call it) and for
a drive-by weapon. With the record at the owner's skill (skill 1 without an owner):

- **Firing (1)**:
  1. Shotgun and SPAS-12 only (types 25, 27): the two reload sounds of the record's aim-offset
     line (crouching times if the ped is crouching, standing otherwise) play when
     *timer + time* falls in (previous frame time, now]. A time of 0 is skipped.
  2. If now > timer: state 3 if the fire type is not melee and total = 0, else state 0.
- **Reloading (2)**, only with an owner and type < 47:
  1. If the record has the RELOAD flag (0x1000) and not (the owner is a player with the "fast
     reload" ability): the reload follows the reload animation. The animation is the standard
     reload, or else the crouching reload. If it plays, the two reload sounds trigger when the
     animation's time crosses *time × 0.001* s in this frame; and if now > timer while the
     animation is less than 90 % (0.9) through, the timer is set to now (the reload waits for the
     animation). If there is no reload animation but the ped has a "use gun" task, the timer is also
     held at now. If neither, fall through to step 2.
  2. Otherwise: the two reload sounds play at *(timer − reload time) + time*, as in state 1.
  3. If now > timer: refill the clip and set state 0.
- **State 4** becomes 0. **[?]** what sets state 4.
- After states 2, 3 and 4 (and any other value), a running effect (flame / spray) is stopped,
  except for the molotov (type 18). The firing → ready/out-of-ammo transition returns without
  stopping it.

The reload time is derived from the record ([weapon-config.md](../formats/weapon-config.md),
*Reload time*).

### Firing a weapon **[V]**

Inputs: the shooter (ped or other entity), an optional start point, a direction point, an optional
target entity, an optional target point, an optional second point. Steps:

1. Record: skill 1; if the shooter is a ped, the record at the ped's skill for this weapon.
2. **Start point**: if none is given, the start is the shooter's transform applied to (0, 0, 0.6),
   and the direction point is that same point **(original behaviour)**.
3. **Second gun**: if the weapon's "second gun" flag is set, the start moves 0.15 m along the
   shooter's left-right axis (only the start used by instant hits: projectiles and area effects use
   the direction point, which moves too only when it is the same point, see step 2): x −= sin(*h*) × 0.15, y += cos(*h*) × 0.15, with *h* the shooter's
   heading converted to degrees (× 180/π) and back to radians with the single-precision factor
   0.017453216 (not exactly π/180).
4. **Gate**: only states 0 and 1 fire. If the clip is empty: with total ≤ 0, fail; in state 2,
   fail; otherwise refill the clip from total (min(total, clip size of the **skill-1** record)).
5. **Dispatch** by type:

   | Types | Shot |
   |---|---|
   | 25, 26, 27 (shotguns) | Instant hit (with pellets). |
   | 34 (sniper rifle) | The **sniper bullet** when the shooter is the player ped (ped type 0) in camera mode 7; otherwise instant hit (without the second point). |
   | 22–24, 28–33, 38 | The **first-person shot** when the shooter is the player ped (ped type 0) in camera mode 34 or 45; otherwise instant hit. After an instant hit by a ped (player included) that is on foot, or in a vehicle with the drive-by task as primary task, the shot interval is **not** started (see step 10): on foot the fire rate comes from the fire animation. |
   | 35, 36 (rocket launchers) | Projectile. A ped shooter that is not a player and has a target (entity or point) within **8 m** does not fire (fail). |
   | 16, 17, 18, 39 (thrown) | Projectile with a force: with a target point, *f* = (distance from the shooter − 10) × 0.1 clamped to [0.2, 1.0]; else the player: attack-button counter ÷ 26.666666; others: 0.3. |
   | 37, 41, 42 | Area effect; the shot interval is not started. |
   | 40 (detonator) | All satchel charges explode ([projectiles.md](projectiles.md)); total and clip set to 1; success, skipping step 6. |
   | 43 (camera) | Photograph. |
   | other | Nothing. The result is the top byte of the target-entity argument: in practice success when a target entity was given, failure otherwise **(original bug)** (types 0 and 5: see step 11). |

6. On success, if the shooter is a ped: if the weapon is not the camera, the ped is marked "has
   fired" (a ped flag) and "fired by a player" is noted when the ped is a player. The weapon sound
   event "fire" plays. A player shooting a ped target (not with the silenced pistol, 23) says a
   taunt.
7. Satchel charge (39): the shooter is given a detonator (1 round); if the satchel total is now ≤ 1
   the detonator is set ready and made the current weapon.
8. Statistics (player shots only): types 22–34 and 38 add 1 to the "bullets fired" stat; types 16,
   18, 19, 35, 36, 39, 40 add 1 to the "explosives fired" stat. **[D]** (stat names inferred)
9. **Ammunition**, unless the infinite-ammunition cheat is on:
   - in clip −1 if > 0;
   - total −1 if > 0, except: for shots not fired by a player, a total ≥ 25000 is never reduced;
     for player shots, total is reduced only while the game-progress percentage is below 100 or the
     weapon is the detonator (at 100 % progress the player has infinite ammunition).
10. **Timer**: state = 1. Then:
    - clip now 0 and total 0: the weapon stays in state 1 (it goes to "out of ammo" at the next
      update); in camera mode 46 the player's fire input is cleared;
    - clip now 0 and total > 0: state 2 (reloading), timer = now + reload time; for the player with
      fast reload, now + reload time ÷ 4 (integer division);
    - otherwise, if the shot interval is started: the camera uses now + 1100 ms; other weapons
      now + int((loop end − loop start) × 900) ms (the record's fire animation loop, at 0.9 of its
      length); if not started: timer = now.
11. Result: types 0 and 5 always report success; others the shot's result.

### Instant hit **[V]**

The record is the one at the shooter's skill (peds) or skill 1.

**Accuracy** *a* for a ped shooter: *a* = (100 − the ped's accuracy, 0–100) ÷ the record's accuracy;
halved for a player who is crouching. Non-ped shooters: *a* = 0. For the shotguns (25, 26, 27)
instead: the **pellet spread** *s* = 0.05 ÷ record accuracy, and *a* = 0 (*s* is reset to 0 after
the shot).

**End point**, first matching case:

1. **Arm aiming**: a ped whose "use gun" task aims with the arm: end = the transform of the ped's
   bone in hierarchy slot 6 (the gun arm) applied to (range, 0, 0). The line start → end is tested,
   ignoring only the ped's vehicle or the vehicle it is attached to. No range drop and no occupant
   check.
2. **Camera aiming**: the player (ped type 0 or 1) with no target and no target point, in active
   camera mode 53, 55, 65 or 49: the camera's aim line of length 3 × range gives the line start *S*
   and end *E* ([game/camera.md](../game/camera.md)). If *a* ≠ 0:
   1. *a* ×= min(1, 5 × 3 ÷ range) × (attack-button counter × 0.75);
   2. two axes, by the mode of **camera 0** (not the active camera): modes 53, 55 and 49: the
      camera up and the camera right (front × up, normalised); otherwise the axis side = normalise(*E*
      × world up) and up = normalise(side × *E*), built from the **absolute** end position, not the
      direction **(original bug)**;
   3. *E* += side × *a* × sin(*t*) + up × *a* × cos(*t*), *t* = now (ms, unsigned) × 0.0062831854:
      the aim point circles once per second at radius *a*;
   4. attack-button counter += damage ÷ 25.

   The line *S*→*E* is tested (dead peds, peds in vehicles and see-through surfaces included),
   ignoring the player's vehicle (or the vehicle he is attached to) unless that vehicle has an "open
   for shooting" flag, else ignoring the player. A hit whose **horizontal** distance from *S* is
   greater than range × range multiplier (hit entity, shooter) is dropped; then the occupant check
   runs (*Hits on vehicle occupants*).
3. **Ped with a target**: a ped shooter with a target entity or point, and its aiming IK active (or
   the caller's "force" argument). Without either, no line is tested, but the events and the flash
   below still run.
   - End: the target point if given; else a non-ped's position; else a ped target: the player aims
     at its chosen target bone and offset, an NPC at the target's bone 3 (spine).
   - dir = normalise(end − start) (the length is clamped below at 0.01); end = start + dir ×
     range × range multiplier (target, shooter).
   - Player with *a* ≠ 0: *a* ×= min(1, 5 ÷ range) × counter × 0.75; *a* = a random float between
     min(*a*/2, 0.2) and *a*; the circular offset of case 2, but only modes 53 and 55 use the camera
     axes (49 uses the end-position construction); counter += damage ÷ 25.
   - NPC with *a* > 0: if the target is a player ped, *a* ×= min(speed, 0.33) × 0.3 ÷ 0.33 + 0.8
     (a moving player is harder to hit); end += *a* × (random(−0.2, 0.2), random(−0.2, 0.2),
     random(−0.1, 0.1)), drawn in that order.
   - The line ignores the shooter's vehicle (as in case 2) but never the shooter himself; no range
     drop and no occupant check.
4. **Vehicle shooter**: dir = the vehicle's forward axis.
   - For the player's vehicle (status 0) or a remote-controlled one (status 8): end = start + forward
     × range, drive-by auto-aim (below; owner the driver, or the player for RC vehicles; the vehicle
     pass for helicopters and planes), dir = normalise(end − start), scatter *v* = 0.1 for models 447,
     469 and 564, 0.3 otherwise.
   - Other vehicles: *v* = 0.6.
   - Three random floats in [0, 1] are drawn as *r*z, *r*y, *r*x (in that order): dir += *v* ×
     (*r*x × 0.4 − 0.2, *r*y × 0.4 − 0.2, *r*z × 0.2 − 0.1), normalised; end = start + dir × range.
     The line ignores the vehicle.
5. **Any other shooter**: end = muzzle + forward × range (the line itself starts at the start point).
   A ped with the "aim at nearest" ped flag uses *Doom aiming* (below), unless it is a player with a
   CANAIM (0x1) weapon. The line ignores the ped's vehicle, else the shooter.

The **line test** ([world/queries.md](../world/queries.md), process line of sight) covers buildings,
vehicles, peds, objects and dummies, includes see-through surfaces, and uses the weapon options
(dead peds and peds in vehicles are hit; the grow factor makes far targets easier to hit).

**After the line test**, in order (for every call, also with no line and no hit):

1. Events: a "gun shot" event (silenced for types 23 and 17) and a "shot whizzed by" event
   (silenced for 23 only) from start to end ([ai/events.md](../ai/events.md)); an "interesting
   event" (gunfire) for the shooter.
2. **Muzzle flash** (only when asked by the caller), per type:

   | Types | Flash offset | Shell scale |
   |---|---|---|
   | 22, 23, 24, 34 | 0.2 | 0.25 |
   | 25, 26, 27 | 0.3 | 0.45 |
   | 28, 29, 32 | 0.2 | 0.3 |
   | 30, 31, 38 | 0.65 | 0.25 |
   | others | no flash | |

   For 30, 31 and 38, when the animation interval int((loop end − loop start) × 900) is below 50,
   a global counter (shared by all weapons) is incremented and the flash is skipped on odd counts,
   the first shot included.
   The flash: the gun-flash effect at the muzzle (it also sets the shot direction used for the
   shell), a point light radius 3, colour (0.25, 0.22, 0), and one ejected shell at muzzle −
   direction × offset (render pages, later phase).
3. **Water**: when the target is an entity in water, or (no target) the end is lower than the start
   and the shooter is a player ped or has status 0 or 8: the segment to the hit (or the end) is
   tested against the water surface; at the crossing a splash effect and a bullet-hit sound
   (surface 39).
4. **Impact**:
   - With pellets (*s* > 0), when something was hit that is not a vehicle wheel (pieces 13–16): see
     *Shotgun pellets*.
   - Otherwise one bullet impact ([damage.md](damage.md), *Bullet impact*) with the hit (possibly
     none: then only the tracer is drawn).

The function always reports success.

### Shotgun pellets **[V]**

Repeat (at most 2 casts):

1. *n* = 8 for the SPAS-12 (27), 15 otherwise. *h* = |hit point − start| × *s* × 1.3.
2. A collision volume of *n* lines around the shot axis, in a local frame (y = along the shot):
   line 0 from (0, −*h*, 0) to (0, *h*, 0); for *i* = 1…*n*−1, angle α = *r* × 2π − π and radius ρ
   = 0.2*h* + *r* × 0.8*h*: line from (cos α × ρ, −2*h*, sin α × ρ) to (the same, +2*h*). Bounding
   radius 2.5*h*.
3. Frame: if a building was hit, the axis is −(surface normal), the side axis normal × (world x, or
   world y if |normal.x| ≥ 0.9). Else the axis is the shot direction and the side axis is
   direction × world up, or, if |direction.z| > 0.9, the shooter's forward × direction (ped) or
   direction × world x. The frame is placed at the hit point; for non-buildings it is moved by −*h* ×
   (normal · axis) along the axis.
4. The volume is tested against the hit entity's collision (a ped's animated hit spheres). Every
   pellet line that hits (fraction < 1) gives one bullet impact from the muzzle to its own hit
   point; all but the last hitting pellet are incremental (+1), the last carries −*hits* so that it
   delivers damage × *hits* at once.
5. A ped or vehicle hit: a second cast follows when this was the first cast and (line 0 missed, or
   fewer than half the pellets hit): the line continues from the hit point to the end, ignoring the
   hit entity, and the next cast handles the new hit. Any other entity: one plain bullet impact at
   the hit, and stop.

### Hits on vehicle occupants **[D]**

After a line hits a vehicle: for the driver and each of the 8 passenger seats whose ped has the
"head visible / can be shot" ped flag, a sphere of radius 0.2 at the ped's neck-area bone + 0.12 z
(piece 9, head) is tested against the line; the nearest hit makes that ped the hit entity. For an
automobile, a shot from the front or the side (not from behind) that crosses a glass triangle of the
car's collision breaks the windscreen panel ([vehicles/damage.md](../vehicles/damage.md)). If no
occupant was hit, the original hit is kept.

### Range multiplier **[V]**

For a target *T* and a shooter *P*:

1. If either is missing: 1.
2. 3 if *T* is a vehicle that is not a motorbike (vehicle class bike; a BMX counts as "not a
   bike" here), or a ped in such a vehicle, or a ped attached to such a vehicle.
3. Else, if *P* is a player ped: 2 in camera mode 49, 3 in camera mode 45.
4. Else 1.

### Doom aiming **[V]**

Used by peds flagged to aim at "whatever is in front" (the shot keeps its horizontal direction; only
its height is corrected):

1. Candidates: vehicles and peds within the shot length (at most 15), not the shooter, not wrecked
   (status 5, 6, 7 skipped), whose direction is within ±22.5° (0.3926991 rad) of the shooter's
   heading, with horizontal distance from the shooter > 1.5 × |height difference|. The nearest (3D,
   below 9000) wins.
2. If the line from the start to it is blocked by a building, nothing changes.
3. Otherwise the end's height is set so the line passes through *z'* = target height + 0.3 (− 0.8
   more for a crouching ped target): end.z = start.z + (horizontal |end − start| ÷ horizontal
   |target − start|) × (*z'* − start.z).

### First-person shot **[V]**

Player only, in camera modes 34, 7, 46, 8, 51, 42, 39, 40, 52, 45 (else nothing fires). Line from
the camera position along camera front × 3 × range (skill-1 record), ignoring the shooter. An
occupant check runs on a hit; then a hit farther than range × range multiplier horizontally is
dropped. One bullet impact. No events and no flash. Then recoil for player peds (ped type 0 or 1): the camera's horizontal and vertical angles each change by
((rand & 0x7f) − 64) × *k* (two draws), *k* = 0.00015 for the AK-47 (30), 0.0003 for the M4 (31),
0.0002 otherwise; × 0.3 when the player ped is crouching or attached. A pad rumble of strength
130 + 80 × clamp((20 − *i*) ÷ 80, 0, 1), *i* = the animation interval int((loop end − loop start) ×
900), and duration timestep × 20000 ÷ strength.

### Sniper bullet **[V]**

When the shooter is the player ped, only in camera modes 34, 7, 46, 8, 51, 42, 39, 40, 52 (else
it fails); other shooters skip this test and use the active camera too. A **bullet** starts at the camera
position with velocity normalise(camera front) × 16 (m per time step). If the camera front, dotted
with the fixed direction (0, −0.9894, 0.145), exceeds 0.997, the **moon size** steps by one (mod 8)
**(original behaviour: shooting the moon changes its size)**. Pad rumble 240 ms strength 128 and a
camera shake 0.2 for player peds. A crime report, and gun-shot, whizzed-by and interesting events
as for instant hit (line of length 40).

**Bullets** (8 records; damage from the skill-1 record; life 1000 ms; none added when all 8 are
busy), updated each frame **[V]**:

1. A bullet past its end time is marked inactive (but still moves this frame).
2. An owner ped that is no longer valid is forgotten.
3. Step: to = position + velocity × timestep × 0.5. If to.x or to.y is ≤ −3000 or ≥ 3000, the bullet
   ends.
4. The segment is tested (owner ignored, weapon options). On a hit: occupant check; a ped that is
   not dead or dying and is not the owner gets a damage event (piece and direction from the hit;
   crime 5 for a cop, else 4); blood (8); a dead ped twitches (a "shot while dead" animation). A
   vehicle (unless the owner stands on it): a wheel piece bursts the tyre, else the vehicle takes
   the bullet's damage (with the flamethrower type it is also set on fire). Other
   entities: impact effect; objects break, get a push of −7.5 × normal and 50 damage (see
   [damage.md](damage.md), *Objects*); buildings record "last building shot" for the player.
   Sniper bullets report the hit sound with the impact angle; glass is hit.
5. Sniper bullets record their segment every frame (a trace test) **[D]**.
6. position = to; a bullet that hit anything ends. **[?]** The "hit" value is set once per update,
   not per bullet; whether a miss after an earlier hit can end a bullet depends on the line test
   clearing it.

### Projectile weapons **[V]**

Rocket launchers (35, 36), thrown weapons (16, 17, 18, 39), and the vehicle/scripted users of the
same path:

1. **Rockets**: projectile type 19 (20 for the heat seeker). The player may fire only in camera modes
   34, 7, 8, 51, 42, 39, 40, 52 (else fail); the start moves by the camera front (one metre). Others:
   by the shooter's forward axis.
   - Heat seeker fired by the player: if the lock-on has been held for more than **1500 ms** and the
     target found by the heat-seeking pick (ratio 1.2, from the shooter's position along its forward
     axis) is the one being held, the crosshair turns red and locked and the missile gets that target;
     otherwise it is fired as a plain rocket (type 19, no target).
   - A non-player ped with a target entity or point: the line from the start 8 m towards the
     target must be clear of buildings, else fail.
2. **Thrown**: the start is pushed forward so that its distance in front of the shooter is at least
   0.3 m; the test end is the start (+ 0.6 × forward when the start is above the shooter's position).
3. The line of sight (buildings, vehicles, objects; ignoring the shooter) from the point on the
   shooter's plane to the start is tested. If **blocked**: a projectile whose type is not 16 or 39
   explodes at the start at once (types 16/39 → grenade, 18 → molotov, 19/20 → rocket explosion;
   [explosions.md](explosions.md)); a grenade or satchel thrown by a ped is instead placed at the
   shooter's position − forward, 0.4 m lower, with force 0, if a 0.3 m sphere there touches no ped,
   else it explodes; a blocked grenade or satchel from a non-ped does nothing. If **clear**: the
   projectile is created with the force ([projectiles.md](projectiles.md)); a plain rocket (19)
   fired at a target or point gets the normalised direction to it; a heat seeker gets its target
   entity.
4. A crime report (for a ped shooter, or for a vehicle's driver), an interesting event, and a
   "gun shot" event from the start to the target (silenced for types 23 and 17).

### Area effect (flamethrower, spray can, extinguisher) **[V]**

1. Direction and end, first match: towards the target point (end = the point); towards the target
   entity (its bone 3 for a ped; end = that point); the player in the third-person mouse camera: the
   camera aim line of length range (end = its end); otherwise the shooter's heading, dir = (−sin *h*,
   cos *h*, 0), with dir.z = −tan(look pitch) for a ped with player data, normalised, and end =
   start + dir.
2. A **shot record** is added from the start to the end.
3. The weapon's continuous particle effect (`flamethrower`, `spraycan`, `extinguisher`) is started or
   moved to the start, aligned with dir.
4. Flamethrower: with chance 1/4 a ground-tested fire at start + dir × (*r* × 2.5 + 3.5), 0.5 m
   higher, generations 0, test depth 2.3 ([fire.md](fire.md)); a stat counts started fires.
5. A crime report (1).

**Shot records** (100), each frame, in index order **[V]**:

1. The owner is forgotten if it is a dead ped.
2. A record past its end time becomes inactive (it still runs this frame).
3. SLOWSDWN (0x10000): velocity ×= 0.96^timestep. Flag bit 0x80000: radius += 0.075 × timestep.
   This is not the file's EXPANDS bit (0x40000), and no shipped record sets 0x80000, so with the
   shipped data the radius never grows (writer-read of the shipped `weapon.dat`; the flamethrower
   has 0x30238) **[D]**.
4. position += velocity × timestep.
5. With an owner: for each of the owner's 16 scanned nearby peds, valid, not in a vehicle, not
   fireproof, in control, and with **squared distance < max(radius, 1)** (a squared distance
   compared with a radius) **(original bug)**: the spray can and extinguisher send one damage event
   per record (piece 3) and mark the record; the flamethrower sets the ped on fire (7000 ms, 100
   generations) every frame.
6. Spray can: once per record, nearby **graffiti tags** are sprayed (their alpha rises; render pages, later
   phase); when a tag becomes fully sprayed (255) and the owner is the
   player, a frontend sound; on a hit the spray bounces: its velocity is reflected against the tag's
   forward axis and doubled.
   Extinguisher: once per record, fires within the radius are extinguished with strength 2
   ([fire.md](fire.md)). Flamethrower: every 4th frame (by frame counter + index) vehicles within
   4 m catch fire; every frame a world fire is started at the point if a building or object is
   within 0.1 m and no fire is within 2 m ([world/queries.md](../world/queries.md)).

A new shot record: position = start, velocity = end − start; radius = the record's radius; with a
spread *σ* ≠ 0: velocity.x += *T*[rand % 20] × *σ*, velocity.y += *T*[rand % 20] × *σ*, velocity.z
+= *T*[rand % 20] (not scaled by *σ*) **(original behaviour)**; normalise; multiply by the record's
speed (+ *T*[rand % 20] with RANDSPEED 0x20000); end time = now + lifespan. *T*[*i*] = −0.05 +
0.005 × *i* (built by repeated single-precision addition). If all 100 records are busy, nothing is
added.

### Photograph **[D]**

A `camflash` effect at the given point. Only in camera mode 46 is a picture taken: the pickup system
is told a picture was taken, a "photo taken" flag is set, a stat increments; every ped and object
within 125 m of the camera whose (ped: head bone) screen position lies inside the central 12 %–90 %
of the screen in both axes, and that a line from the camera (offset 2 m along the camera's forward
direction) reaches unobstructed (or hits only it), is marked "photographed" (scripts read it).

### Lock-on (player) **[V]**

Each time the player looks for a target with an aiming weapon:

1. A held target is kept while its horizontal distance ≤ target range × range multiplier; else it is
   released, and nothing is chosen this call.
2. Heading: the ped's facing; if the left stick's x or y magnitude exceeds 60, the stick direction
   relative to the camera instead.
3. **Spray can (41)**: the target is a **graffiti tag** (a building), not yet fully sprayed, among
   at most 15 buildings within 8 m of a point 8 m ahead, within the target range (3D, not multiplied).
   The smallest angle to the heading wins (start π). If its line of sight is blocked, the search goes
   on with peds and objects.
4. **Every candidate** must also be visible (rendered this frame), within target range × range
   multiplier in 3D, and reachable by the arm IK ([peds/player.md](../peds/player.md)).
5. **Peds**:
   - Not dead or dying.
   - Not in a vehicle, unless it is a motorbike (vehicle class bike, BMX excluded) or a vehicle with
     an "open for shooting" flag.
   - Not flagged untargetable. Not another player when a global switch forbids it. Not in the
     player's group.
   - Within ±70° (strict) of the heading, measured horizontally from the player. Also within ±45° of
     the heading, as seen from a point 3 m behind the player.
   - Score = (1 − |angle in degrees| ÷ 140) × *f* × priority, with *f* = dist^−0.25 (3D distance)
     when dist > 1, else 1.
   - The highest score wins (start −10000, strict). Its line of sight must be clear: head-area bone
     (bone 4) to head-area bone, +0.35 if the player crouches, buildings and objects only.
   - Priority:

     | Target | Priority |
     |---|---|
     | flag "always priority" (ped flag) | 1.0 |
     | ped attacking or threatening (two task/event kinds) | 0.8 |
     | mission ped (created-by 2) | 0.25 |
     | ped type 8 | 0.06 |
     | member of a group | 0.05 |
     | other peds, vehicles | 0.1 |
     | objects of two target kinds | 0.1, other objects 0 |

     **[D]** for the order of these tests.
6. **Objects**: they must be targetable (object flag), not already used, and have a render object.
   **Vehicles** are candidates only when a second player exists (co-op). They must not be bikes of
   class BMX and must not carry a "not targetable" flag.
7. **Switch target** (stick flick):
   - Reference: the angle from the camera to the current target, or the camera front when there is
     no target.
   - Candidates: within ±50° (0.87266 rad, strict) of the reference, on the requested side only.
     The same filters apply, the current target excluded.
   - The candidate closest to the reference angle on that side wins.
   - A newly chosen ped is sent a "gun aimed at" event (through its group if it has one) when the
     weapon has a fire type.

### Drive-by **[V]**

- **Driver of a bike or open vehicle** (the player):
  - Allowed only with a slot-4 weapon (sub-machine guns), and only when the player may do drive-bys.
  - Looking left or right blends in the aim animation at rate 16. On vehicles with their own riding
    animations, the fire button does the same, with a "back" animation.
  - Firing waits until the animation is more than 99 % blended in.
  - The weapon fires every **70 ms** while the fire button is held.
  - When not aiming, the clip is refilled and the aim animations fade out (−8).
- **Shot** (car or bike):
  - Muzzle: the record's fire offset, transformed by a bone of the driver, plus the vehicle velocity
    × timestep. For a car shooting to the right, the whole offset is first × 1.8 and 0.1 lower.
  - End: the muzzle + forward (or ± the vehicle's right axis when looking sideways) × the weapon
    range, plus a jitter of (*b* × 0.01 − 1.28) per axis (*b* a random byte).
  - Then drive-by auto-aim (the player ped is always excluded) and a single bullet impact from muzzle
    to end (crime, gun-shot event, light).
  - Motorbikes, also without a driver, use a separate path with the model's dummy positions **[D]**.
- **Ammunition**:
  - States 0 and 1 only. The clip must not be empty.
  - Clip −1. Total −1 only when 0 < total < 25000 and the vehicle is not the player's, or the
    game progress is below 100 %.
  - State 1. An empty clip with total > 0 starts a reload (state 2, no fast reload). Otherwise the
    next shot is allowed after 1000 ms.
- **Drive-by auto-aim**:
  - Candidates: within the shot length (horizontal search). Peds first, then, in the helicopter and
    plane pass, vehicles. Not entities attached to the shooting vehicle; only ahead of the shooter.
  - Score: for helicopters and planes, distance from the aim line ÷ max(5, distance to the vehicle);
    otherwise, line distance + 0.15 × distance to the shooter.
  - Accept the best (start 10000) if its score < tan(the vehicle's auto-aim angle) when that angle
    (degrees) > 0.5, else < 2.5.
  - The end point moves onto the target, keeping the length.

### Vehicle guns (fixed guns) **[D]**

While the camera looks in direction 3 and the fire button is held: every 150 ms two shots from the
vehicle's transform × (±2, 2.5, 1), 60 m along the horizontal forward direction, with a jitter of
((rand & 0xff) − 128) × 0.015 in x and y and × 0.02 in z, each aimed by a nearest-target search and
fired as a gun shot; 20 rounds per burst, then a 1400 ms pause.

## Interactions

- [formats/weapon-config.md](../formats/weapon-config.md): records, flags, reload time.
- [world/queries.md](../world/queries.md): line of sight, process line of sight, sphere test.
- [projectiles.md](projectiles.md), [explosions.md](explosions.md), [fire.md](fire.md),
  [damage.md](damage.md): what the shots cause.
- [ai/events.md](../ai/events.md): gun-shot, whizzed-by, gun-aimed-at events.
- [peds/player.md](../peds/player.md): attack-button counter, target priority, fast reload.
- [game/camera.md](../game/camera.md): camera modes, aim line, shake.
- [ai/wanted.md](../ai/wanted.md): crime reports.
- [core/frame.md](../core/frame.md): the order of the weapon updates in the frame: shot records,
  explosions, projectiles, bullets.

## Fidelity notes

- The spread circles with game time (one turn per second); it is not random for the player in the
  camera-aiming modes, and only its radius is random with a lock-on target.
- The shotgun's last pellet carries the damage of all hitting pellets.
- The SPAS-12 fires 8 pellets, the other shotguns 15.
- The range check after a hit uses the **horizontal** distance only.
- A clip is refilled from the skill-1 clip size when firing, but from the skill clip size on reload.
- Shot-record vertical spread is not scaled by the spread value.
- Ped proximity of area effects compares a squared distance with a radius.
- At 100 % game progress the player never loses ammunition.
- On foot, the instant-hit fire rate is set by the fire animation: the shot interval timer is
  not started.
- The camera-aiming spread axes are built from the absolute end position outside modes 49, 53 and
  55 **(original bug)**: the circle is tilted by where on the map the player stands.
- The lock-on distance factor is dist^−0.25: far targets lose priority only slowly.

## Open questions

- What sets weapon state 4.
- The exact meaning of camera modes 49, 53, 55, 65 (the aiming modes).
- The decay of the attack-button counter (player page).
- Whether the 0x80000 test for the shot radius is a mistake for EXPANDS (0x40000).
- The weapon dispatch tests camera modes 7, 34 and 45 on a camera field other than the active
  camera's mode (the other tests use the active mode); what that field is.
