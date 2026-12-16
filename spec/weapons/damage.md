# Weapons: damage

## Purpose

Every weapon effect ends as damage to something: a ped (health, armour, body part, death), a
vehicle, or an object. This page describes how a hit becomes damage: the bullet impact, the damage
event a ped receives, the damage calculation (stats, armour, headshots, death), the proofs that make
an entity immune, object damage, and melee strikes with the melee combo data.

## Concepts

- **Damage cause**: the weapon type that caused the damage, or a pseudo-cause: 37 fire (also the
  flamethrower), 49 ramming by a vehicle **[?]**, 50 run over **[?]**, 51 explosion, 53 drowning
  **[?]**, 54 falling **[?]** (the names of 49–54 are inferred from where they are used).
- **Body piece** of a ped: the piece number of the hit sphere of the ped's animated hit model
  ([formats/col.md](../formats/col.md) *piece*). The hit model has 12 spheres on bones:

  | Piece | Body part | Spheres (bone, radius) |
  |---|---|---|
  | 3 | torso | Spine1 (0.2, twice: offset 0.2 and 0 along the bone) |
  | 4 | lower torso | Spine (0.2) |
  | 5 | left arm | L UpperArm, L Forearm (0.14) |
  | 6 | right arm | R UpperArm, R Forearm (0.14) |
  | 7 | left leg | L Calf (0.18), L Foot (0.16) |
  | 8 | right leg | R Calf (0.18), R Foot (0.16) |
  | 9 | head | Head (0.15) |

  (Bone names as in [formats/ifp.md](../formats/ifp.md).) Damage without a hit point uses piece 3.
  On vehicles, collision pieces 13–16 are the wheels.
- **Direction quadrant**: from which side the hit came, relative to the victim's facing (0–3; ped
  pages).
- **Proofs**: per physical entity, five immunity flags (bullet, fire, explosion, collision, melee),
  set by scripts.
- **Damage response**: the result of the calculation: health lost, armour lost, "killed", "forced
  death".

## Behaviour

### Proofs **[V]**

Whether a cause can damage an entity:

| Causes | Blocked by |
|---|---|
| 0–15 (melee) | melee proof |
| 22–34, 38, 52 (guns) | bullet proof |
| 37 (fire) | fire proof |
| 16, 19, 20, 21, 35, 36, 39, 40, 51 (explosives) | explosion proof |
| 18 (molotov) | explosion proof or fire proof |
| 49, 50, 54 | collision proof |
| others (17, 41–48, 53, …) | nothing |

### Bullet impact **[V]**

One bullet (or pellet) from start towards end, with the hit (possibly none). *m* = +1 for an
incremental pellet, −*k* for the last pellet of *k*, 0 for a single bullet. Record: skill 1, or the
shooter's current skill for a ped.

1. A player shooter reports a crime (shooting, [ai/wanted.md](../ai/wanted.md)), even when nothing
   was hit.
2. Nothing hit: only the tracer from start to end. Otherwise the tracer from start (pellets, *m* ≠ 0:
   from 40 % of the way to the hit) to the hit point.
3. **Accuracy statistics** (a player shooter hitting something other than himself, or a shooter with
   status 0): a ped, vehicle or object hit adds 1 to the "hits" stat while it does not exceed the
   "shots" stat. For types 22–32 fired by a ped, a per-weapon "hit" is recorded when the aimed-at
   entity (or else the hit one) is a ped with health > 0, a vehicle with health > 0 that is not
   wrecked and has a "can be hit" vehicle flag but not a "no hit" physical flag, or a breakable object
   (health > 0, a damage effect, collision damage multiplier ≥ 0.5); a wheel hit counts only if the
   tyre-burst call (made here, with its side effect) succeeds; a ped of the shooter's group does not
   count.
4. **Ped hit**:
   1. No damage and nothing else when the shooter is a ped of the same ped type (types 4 and 5
      excepted) and not a player, or the victim is the shooter.
   2. Unless incremental (*m* > 0): the bullet-hit sound (impact angle asin(−normal · direction) in
      degrees, when that dot is negative); damage = record damage (−damage × *m* for a last pellet);
      **point blank**: a player shooter whose start point is within 1 m of the victim's position, a
      victim without the "no point-blank" flag and a weapon other than 25 or 27: damage = **150**. A
      damage event (piece and quadrant of the hit; below); its result gates the blood.
   3. A player shooter reports an assault crime.
   4. Blood: 4 drops for pellets, else 8; a head hit 16; a head hit on a ped below 0 health 32.
5. **Other hits**: glass hit by bullet (breaks or cracks glass objects) first; then by kind:
   - **Object**: impact effect (2 drops for pellets, else 8) when visible. An object that breaks on a
     gun hit (damage effect ≥ 200) takes 151 (gun-break mode 1) or smash multiplier × 151 (mode 2);
     with damage effect ≥ 200 and another mode it takes 50 without a push. Otherwise (damage effect <
     200, not fixed, collision damage multiplier < 99.9): a static object without an uproot limit is
     made dynamic; a dynamic object is pushed with −2 × normal (−0.2 for some flags; × 0.2 for
     pellets) at the hit point; then 50 damage.
   - **Vehicle**: a wheel piece (13–16) bursts that tyre (effect) and, if the shooter is a ped, the
     driver and every passenger get a "vehicle damaged by weapon" event (no damage, no push). Else
     the vehicle takes the record's damage
     (× 2 when the player shoots in camera mode 49) at the hit point
     ([vehicles/damage.md](../vehicles/damage.md)), an impact effect, and — at physics level < 2 — a
     push: −10 × normal (−4 for the shotgun and SPAS, −20 for the Desert Eagle and minigun) × min(1,
     mass ÷ 1000) at the hit point.
   - **Building**: impact effect; the player's "last building shot" model.
   - Then (not for pellets) the bullet-hit sound with the impact angle.
6. A player shooter (ped type 0 or 1) gets a pad rumble (240 ms, strength 128).

### The damage event **[V]**

A ped is damaged by a **damage event** ([ai/events.md](../ai/events.md)) carrying: the attacker,
the time, the cause, the piece, the direction quadrant, and a damage response. Creating it for a ped
(*generate damage event*), with an integer damage; the result is "taken" (true) unless stated:

1. A calculator is set up with (attacker, damage as float, cause, piece).
2. **Dead body**: if the ped's health ≤ 0 and its simplest task is the "dead" task: it twitches (a
   hit animation, chosen by whether it lies on its back, blended at 8, restarted), and that is all.
   (Two gates on blood/gore options are always true in this version.)
3. A ped in the dead or dying state gets nothing. If the event does not "affect" the ped (event
   rules), the result is false and nothing happens.
4. The player as attacker: a crime report (assault).
5. The **damage response** is computed (below); this is where health and armour change.
6. For melee causes (fire type melee), and cause 54 from an object, when the ped is not in a
   vehicle: the hit reaction (alive) or death animation is chosen and started now (event rules). One
   special animation result makes the result false, but the event is still added.
7. "Stealth" (attacker is a ped): its primary task is the stealth kill, or the cause is the silenced
   pistol (23).
8. A living ped in a vehicle whose primary task is the drive-by task does not get the event;
   otherwise the event is added to the ped's event group.

### Damage calculation **[V]**

Applied once per event, in this order. *D* is the damage (float).

1. **Stats** **[V]**: a player victim: *D* × 0.33; other peds: *D* × their stats' defend weakness
   ([formats/ped-config.md](../formats/ped-config.md)).
2. **Friendly fire** **[V]**: *D* = min(0.1 × *D*, 12.5) in these cases, tested in order:
   1. The attacker is a player ped: only if victim and attacker are in the same active group, the
      cause is not 51 or 37, and the original damage was not the sentinel value 5555.55 (used by
      scripts for "full damage"). Otherwise no reduction.
   2. Else, the victim is a player and the attacker is a ped that the victim respects or likes
      (acquaintance, [ai/groups.md](../ai/groups.md)): reduced, whatever the cause.
   3. Else, the attacker is a ped, the victim is a mission ped **[D]** (created-by value 2), both are
      in the same group, and the cause is not 51 or 37.
3. **Armour** **[V]**: if the ped has armour and the cause is not 53 or 54: the player's
   "armour lost" time is set; if *D* ≤ armour, armour −= *D* and *D* = 0 (armour lost = *D*); else
   *D* −= armour, armour lost = armour, armour = 0.
4. **Forced death** **[V]** (never for a ped with the "no forced death" ped flag **[?]** name):
   - Katana (8) by the player ped whose fight task uses combo 11 (`SWORD`, combo numbering of
     [ped-config.md](../formats/ped-config.md) + 4): on move 2 with chance 1/2, otherwise with
     chance 1/8 → death (decapitation).
   - Guns (22–34, 38, 52), only for a **head** hit (piece 9), when one of:
     1. the victim is an NPC sitting in a vehicle (always);
     2. the victim is an NPC and the shooter is the player aiming at the head bone (bone 5) or with
        a "headshot" player flag;
     3. by chance: always for the country rifle (33) and the sniper rifle (34), else 1 in 8
        (rand & 7 = 0); a player victim is never killed by chance.
   - Explosives (16, 35, 36, 39, 51): when a global "gore" flag is on, an NPC not in a vehicle whose
     health < *D* + 1 is killed (blown apart).
5. **Will it kill** **[V]**: god mode (a cheat) protects a player victim from causes < 47 (nothing
   changes at all); a one-hit cheat sets *D* = health for causes 0, 1 and 46 (any victim). Forced
   death: "killed", health lost = health, health 0. Cause 54 with the calculator's flag: health =
   max(5, health − *D*) (never kills). Otherwise if health − *D* < 1: killed, health 0; else health −=
   *D*. Only a survivor speaks (when speech is asked): cause 53 → choking; *D* ≥ 5 or health ≤ 10 →
   pain (high); else pain (low).
6. Bookkeeping **[V]**: the player (or the player's vehicle) causing more than 3 points of health +
   armour loss to someone else adds 1 to a player counter (havoc, [ai/wanted.md](../ai/wanted.md)).
   A player victim updates his "being hurt" state and, when the attacker is a ped, makes his group
   respond to the attack ([ai/groups.md](../ai/groups.md)). If anything was lost: non-player victims of
   knife, katana or chainsaw (4, 8, 9) bleed for 200 frames; the player's "energy lost" time; the
   ped stores the last cause, and with an attacker the attacker (reference) and the time.

The calculation runs **once per response** (a response already computed is not changed again).

### Vehicles **[V]**

How a vehicle takes weapon and explosion damage is on [vehicles/damage.md](../vehicles/damage.md).
The weapon side: bullets call it with the record damage at the hit point; explosions with
*s* × 1100 × force scale and cause 51; fire with 1.2 × timestep and cause 37; melee hits with
a collision-style damage of (handling mass × *k* × melee damage), *k* = 0.00075 for the chainsaw,
0.01 otherwise, at the strike point (see *Melee*).

### Objects **[D]** (writer-read; fire damage **[V]**)

*Take damage* (amount, hit point, normal, attacker, cause):

1. Only objects that use collision; cause 55 from a vehicle counts as 50; proofs apply.
2. health −= *D* × the object's collision damage multiplier (not below 0) (object data,
   [formats/world-config.md](../formats/world-config.md) `object.dat`).
3. Objects with no damage effect stop here. Objects flagged "only the player" ignore others. One
   special model is only damaged by one vehicle model; attacks by model 530 are ignored.
4. If *D* × multiplier > 150 or health = 0, by damage effect: 1 hide (once); 20 become fixed and
   hidden; 21 first hide, then on the next big hit become fixed; 200 and 202 **break** into pieces
   (with the object data's break velocity; "smashed" when *D* × multiplier > 150 × smash multiplier).
   An object that no longer uses collision gets health 0.
5. A broken object may explode (object data) and plays its destruction sound.
6. The object data's effect plays: always (kind 3), when not broken and *D* > 30 (kind 1), when
   broken (kind 2), at the hit point (when the effect offset is "unset", x < −500) or at the
   object's offset.

**Fire damage** to objects only affects two special burnable models: health −= *D*; one of them
remembers a burn time (now + 3000) and a burn level 1 − health ÷ 2000; at 0 health it hides (with a
scorch shadow) or breaks.

### Melee **[V]** (the move sequencing and sounds **[D]**)

The melee combos come from `melee.dat` ([formats/ped-config.md](../formats/ped-config.md)): per
combo, 5 moves (3 attacks, a ground attack, a moving attack), each with a hit time, a chain time,
a radius, a hit level, a damage byte and two sounds. A melee weapon selects its base combo in
`weapon.dat` ([formats/weapon-config.md](../formats/weapon-config.md)); fists use the ped's fighting
style. The move sequencing (chaining, blocking, the fight task) is on
[ai/task-catalogue.md](../ai/task-catalogue.md).

**Strike**: when the attack animation is more than 90 % blended and its time crosses the move's
**hit time** this frame, and the move's hit level is not "none": the strike point = the attacker's
transform × the hit-level row (for the moving attack, + velocity × timestep). Then:

1. Candidates: the attacker's 16 scanned peds and 16 scanned vehicles, and, for the player, objects
   within 5 m horizontally (at most 16). A ped counts if it uses collision, is dead or dying, or
   rides a motorbike; a vehicle only if it is an automobile; an object if it uses collision.
2. Range (strict): bounding radius + move radius (+ half the move radius for peds when the hit
   level ≥ 4); peds by horizontal distance, others 3D.
3. **Peds**: the strike sphere is tested against the ped's 12 animated hit spheres (distance <
   sphere radius + move radius). A hit damages the ped (piece 3) and stops the tests for it. With
   hit level ≥ 4, a miss moves the point 1.5 × move radius along the attacker's forward axis and
   tests once more (two tests in all); the point moves again after the second miss and **stays
   moved** for later candidates and for the remembered strike point **(original bug)**.
4. **Vehicles and objects**: the strike sphere against the collision model; the first contact is
   the hit point.
5. A missed player strike makes a quiet sound event (radius 40).
6. The strike point is remembered.

**Melee damage**: the move's damage byte (of the attacker's combo and move); the player: 50 with
a "super punch" player flag, else × a fighting stat modifier (whatever the weapon); NPCs: × 1.5
with brass knuckles (1), × a ped-stats value (attack strength **[?]** name) with fists (0), else
unchanged.

**Ped hit**:

1. A player victim in a certain task is not hit. If the victim is fighting in its block window and
   the attacker is in front of it (victim forward · (attacker − victim) ≥ 0.3, not normalised), the
   block may catch the attack: combos 8, 10, 11, 12 are blockable only by a victim whose combo is 8–12
   but not 9; combo 9 by a victim with combo 8–12; the second move of combo 7 never. A blocked hit
   plays the block sound and nothing else. (Combo numbers as indexed in code: `melee.dat` number + 4.)
2. Damage event (the damage above, piece, quadrant). Chainsaw: its sound.
3. Hit sounds from the combo's sound numbers (boxing and two other combos add delayed second
   sounds, at 300/400/500 ms).
4. The player says a fight phrase; a quiet sound event (radius 55).
5. Blood with chance: always for weapon combos (8–12), never for move 4 of combo 4, else
   (100 − victim health) %; 8 drops (16 for weapon combos), towards the attacker (normalised; × 1.5
   for weapon combos) on a living victim, (0, 0, 2) on a dead one.

**Vehicle hit**: damage = handling mass × *k* × melee damage (*k* = 0.00075 chainsaw, 0.01
otherwise) at the point, with the weapon and piece ([vehicles/damage.md](../vehicles/damage.md));
the chainsaw also makes sparks and its sound; a crime report; driver and passengers get a "vehicle
damaged by weapon" event; if the health dropped, the vehicle remembers the weapon and the attacker.

**Object hit**: damage = melee damage × 10 (object *take damage*). Unless the object breaks on hits
(damage effect ≥ 200), is fixed, or has a collision damage multiplier ≥ 99.9: a static object
without an uproot limit is made dynamic, and it is pushed with −0.5 × normal (−0.1 for some objects)
at the point. Chainsaw: its sound.

## Interactions

- [firing.md](firing.md), [explosions.md](explosions.md), [fire.md](fire.md): damage sources.
- [ai/events.md](../ai/events.md): the damage event, hit reactions, death.
- [vehicles/damage.md](../vehicles/damage.md): vehicle damage.
- [formats/ped-config.md](../formats/ped-config.md): defend weakness, attack strength, melee data.
- [ai/wanted.md](../ai/wanted.md): crime reports.

## Fidelity notes

- The last shotgun pellet carries the damage of all pellets that hit.
- Point-blank shots by the player deal 150, whatever the weapon (except the two pump shotguns).
- Armour absorbs everything up to its value, except causes 53 and 54.
- The player takes only 33 % of the nominal damage; the stats scaling and the friendly-fire cap
  are applied before armour.
- A wheel hit that counts for the accuracy statistic already bursts the tyre in that check.

## Open questions

- The exact names of causes 49, 50, 53, 54, 55.
- The name of the ped flag that blocks forced death and point-blank damage.
