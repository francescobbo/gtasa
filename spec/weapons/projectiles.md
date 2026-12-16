# Weapons: projectiles

## Purpose

Rockets, grenades, molotovs, satchel charges, tear gas, bombs and flares are physical objects that
fly, bounce and then detonate. This page describes how a projectile is created, how it moves each
frame (on top of normal object physics), when it detonates and what explosion it makes.

## Concepts

- **Projectile record**: one of **32** slots: type, owner (a reference), target (a reference),
  end time, active flag, last position, an optional particle effect. Each active record owns one
  **projectile object** (an object of the projectile subtype, [core/entities.md](../core/entities.md))
  that the physics moves.
- **Projectile type**: a weapon type number:

  | Type | Projectile | Created by |
  |---|---|---|
  | 16 | grenade | thrown weapon |
  | 17 | tear gas | thrown weapon |
  | 18 | molotov | thrown weapon |
  | 19 | rocket | rocket launchers, vehicles, scripts |
  | 20 | heat-seeking rocket | heat-seek launcher, vehicles |
  | 21 | free-fall bomb | aircraft, scripts |
  | 39 | satchel charge | thrown weapon |
  | 58 | flare | aircraft (counter-measure) |

- **Force**: for thrown weapons, a number 0–1 from the throw (see [firing.md](firing.md),
  *Firing a weapon*).

## Data

### Projectile record **[V]**

| Field | Initial |
|---|---|
| Type | 16 |
| Owner, target | none |
| End time (ms) | 0 (0 = never) |
| Active | false |
| Last position | object position at creation |
| Effect | none |

All 32 records are reset at game start.

## Behaviour

### Creating a projectile **[V]**

Inputs: creator (required: grenades and satchels read it without a test), type, position, force,
optional direction, optional target.

1. Per type, the end time, initial velocity and orientation (*h* = heading):

   | Type | Lifetime | Speed | Velocity / orientation | Elasticity | Gravity | Object data |
   |---|---|---|---|---|---|---|
   | 16 grenade, 39 satchel | 2000 ms | 0 if force = 0, else force × 0.22 + 0.15; satchel × 0.5 | *h* from the creator's matrix (or placement heading), + π if the creator is a vehicle; velocity (−sin *h* × speed, cos *h* × speed, (force × 0.4 + 0.4) × speed); a creator of model 405 adds its own velocity; transform = rotation by *h* at the given position | 0.5 (satchel 0.03) | on | entry 4 ("projectile") |
   | 17 tear gas | 20000 ms | as grenade | *h* = the creator's heading; same velocity (no model-405 term) | 0.5 | on | entry 4 |
   | 18 molotov | 2000 ms | max(force × 0.22 + 0.15, 0.2) | *h* = the creator's heading; z factor (force × 0.2 + 0.4) | 0.75 | on | – |
   | 19 rocket | 3000 ms | 0.4 | see *Rocket orientation*; velocity = orientation × (0, speed, 0) | 0.75 | **off** | – |
   | 20 heat seeker | 10000 ms | 0.2 | as rocket | 0.75 | **off** | – |
   | 21 bomb | 2 000 000 ms | – | velocity = the creator's (vehicle, ped or object, else 0); transform = the creator's, at the given position | 0.75 | on | – |
   | 58 flare | 10000 ms | – | as bomb; the object's air resistance is 0.9 | 0.75 | on | – |

   (Object data table: [formats/world-config.md](../formats/world-config.md) `object.dat`.)
2. **Rocket orientation**:
   - creator a vehicle: its transform at the given position, and the vehicle's speed (magnitude) is
     added to the speed;
   - creator the player ped: forward = camera front, up = camera up, right = up × front, at the given
     position;
   - another creator with a direction: forward = direction, right = the creator's right, up = right
     × forward, at the given position;
   - otherwise the creator's whole transform, **including its position** (the given position is
     ignored).
3. Take the first inactive record; if all 32 are busy, fail.
4. The object: model 1 of the projectile type's skill-1 record (the flare: the flare model). For
   16, 17, 18 and 39, if the model's collision has no sphere, one sphere of radius 0.75 × bounding
   radius is added to the model's (shared) collision, once.
5. Store type and owner; set the object's transform, velocity, gravity flag; end time, elasticity,
   object data, target; active; add to the world. Last position = object position.
6. Tear gas: a `teargasAD` effect attached to the object and started (only when the object has a
   render object).
7. The object ignores collisions with the creator; a physical creator (vehicle, ped, object) that
   ignores nobody is set to ignore itself **[?]** (purpose unknown).
8. Heat seeker: a radar blip on the object (scale 1), white for missiles of the player (ped or
   vehicle), red for others.
9. A projectile audio event.

### Each frame **[V]**

Skipped entirely during replay playback. For each active record, in index order:

1. If the object is in water, its effect is stopped.
2. An owner ped that is no longer a valid ped (freed, or flagged for removal and not the player) is
   forgotten.
3. **Settling** (grenade, satchel, tear gas): if elasticity > 0.1 and every component of the
   velocity is below 0.05 in magnitude, elasticity becomes 0.03 (it stops bouncing).
4. **Tear gas**: from 17.5 s before its end, with chance 10 % per frame, every ped in the box
   |dx| < 6, |dy| < 6, |dz| < 5 around the canister (not dead, not in a vehicle, not burning, not
   fire proof, not a mission ped; the owner too) gets a damage event (weapon 17, damage 1, piece 3)
   from the owner ([damage.md](damage.md)).
5. **Rocket trails** (19, 20): *n* = max(1, int(|velocity × timestep|)) smoke particles along the
   step: grey *g* = *r* × 0.25 + 0.25, life *r* × 0.04 + 0.08, at position − (1 − *k*/*n*) × step,
   drifting at 1.5 × (direction × a random unit vector).
6. **Time-out**: if end ≠ 0 and now > end:
   - satchel: nothing explodes. If the owner is a player ped without a detonator with ammunition,
     the end time is cleared (it never times out again). Any other owner: nothing happens. With no
     owner the game reads through a null pointer **(original bug)**.
   - every other type **detonates** (below).
7. Otherwise by type:
   - **Rocket (19)**: velocity += forward × 0.008 × timestep; speed capped at 9.9.
   - **Flare (58)**: line of sight from the last to the current position (owner ignored); if
     blocked, velocity 0 and the object is put back at the last position.
   - **Molotov (18), bomb (21)**: if the **last** position is within √2 m of the owner (squared
     distance < 2), nothing; else detonate if the object touched something this step, or the line of
     sight last → current (owner ignored) is blocked.
   - **Heat seeker (20)** with a target: see *Homing*. Without a target it flies straight.
   - Rockets (19, 20): if the object did not touch anything and the line of sight last → current is
     clear, continue. Otherwise, if the first touched entity is the owner or model 345, continue;
     else **detonate**.
   - **Satchel (39)**: when it touched an entity with a positive impulse and is not attached, it
     sticks: it is attached to that entity (keeping its offset) and stops colliding.
8. Last position = object position. After a detonation this reads the deleted object
   **(original bug)** (harmless in practice: the record is inactive).

### Homing (heat seeker) **[V]**

1. If the original target is the player's vehicle, a warning sound plays every frame.
2. Score the target and each active flare with the target evaluator (from the missile's position +
   forward, along forward, ratio 1.2, favour aircraft). The flare kept is the one with the **highest**
   score; it replaces the target when the target's score is lower than that flare's. The evaluator
   treats lower as better, so a flare wins only when it is a **worse** match than the target, or the
   target is outside the cone (−1) **(original bug)**.
3. **Locked mode**: the chosen target is a plane (vehicle subtype 4) and the missile was fired by the
   player (ped or vehicle).
4. Aim point = position + velocity × 100 (locked: the position). Lead = min(distance, 50) (locked:
   min(distance, 1.5)). Desired = target position + lead × target velocity − aim point. If desired
   points backwards (dot with the velocity direction < 0), its backward part is removed. Normalise.
5. Turn rate 0.009 (missiles fired by the player ped or vehicle: 0.0117), × 1.2 when the target's
   speed exceeds 0.8; locked: 0.15 (the × 1.2 is lost), and the velocity is first damped by
   0.95^timestep.
6. velocity += desired × turn rate × timestep; speed capped at 9.9.
7. The object's forward axis is set to the velocity direction **before** this change; its other
   axes are not updated (the transform is no longer orthonormal).

**Target evaluator** (lower is better): dist = |target − point|; *L* = the distance from the target
to the line point → point + direction × 250; score = √dist × 0.1 + *L* ÷ dist; **−1** (reject)
unless *L* × ratio < dist; × 0.25 for helicopters and planes (subtypes 3, 4) when aircraft are
favoured; × 0.25 again for a preferred entity.

**Target pick** (heat-seek lock-on): from the point 5 m ahead, over the vehicle pool (last slot
first), vehicles other than the excluded one with a "can be locked on" vehicle flag and health > 0;
the smallest score ≥ 0 and below 99999.9 wins (ties: the first found).

### Detonation **[V]**

| Type | Explosion ([explosions.md](explosions.md)) | Creator |
|---|---|---|
| 16 grenade, 21 bomb | grenade (0) | owner |
| 18 molotov | molotov (1); an object-destruction sound | owner |
| 19 rocket | rocket (2) | the vehicle's driver if the owner is a vehicle |
| 20 heat seeker | rocket (2) if the owner is the player ped, else weak rocket (3) | owner |
| 17, 39, 58 | none | – |

The explosion is at the object's position, no victim, no delay, with sound and default camera
shake. Then the record becomes inactive, its effect stops, its blip is removed, and the object is
removed from the world and deleted.

**Detonator**: every active satchel charge makes a grenade explosion (0) at its object; its record
becomes inactive and its effect stops; the object is flagged to be removed by the object system (its
blip is not cleared).

**Clearing an area**: scripts test (and optionally remove) all projectiles of types 16–20 inside a
box (inclusive); removal makes no explosion. The test reports whether any was inside.

**A projectile that cannot be launched** (the launch line is blocked, see [firing.md](firing.md))
explodes immediately: 16/39 grenade, 18 molotov, 19/20 rocket; others (17, 21, 58) none.

## Interactions

- [firing.md](firing.md): who creates projectiles, the force.
- [explosions.md](explosions.md): detonation.
- [world/queries.md](../world/queries.md): line of sight.
- [damage.md](damage.md): tear gas damage.
- [core/entities.md](../core/entities.md): the projectile object, attachment.

## Fidelity notes

- The rocket's thrust is added after the physics step of the frame; the speed cap 9.9 m per time
  step applies to rockets and heat seekers.
- A satchel never times out; a teargas canister ends silently after 20 s.
- The molotov and the bomb cannot explode while their last position is within √2 m of their owner.
- Flares decoy a heat seeker only when they are worse targets (see *Homing*).
- The heat seeker's forward axis lags its velocity by one frame, and its transform drifts from
  orthonormal.
- A rocket fired by an entity with no direction starts at that entity's position, not at the given
  point.

## Open questions

- The model 345 that rockets pass through (a model of the shipped files; which one).
- Why a physical creator is set to ignore itself.
