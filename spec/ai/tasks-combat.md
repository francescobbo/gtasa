# Task catalogue: combat

## Purpose

This page describes the tasks peds use to fight, shoot, react to being hurt, die, and do the work
of the police and the emergency services (medics, fire fighters, SWAT). The task framework
(simple and complex tasks, sub-tasks, abort requests, task slots, the type ID table) is on
[tasks.md](tasks.md); this page only describes what each task of this family does, with the
constants an implementer needs to reproduce it.

## Concepts

- **Task references.** Tasks are named by their descriptive name and type ID, for example
  "stand still (203)". Tasks of other families are described on
  [tasks-movement.md](tasks-movement.md), [tasks-vehicle.md](tasks-vehicle.md),
  [tasks-ped-interaction.md](tasks-ped-interaction.md) and [tasks-misc.md](tasks-misc.md).
  Events are named with their number from [events.md](events.md).
- **Sub-task arguments.** Where a sub-task is created with arguments, they are given in the order
  of the sub-task's own entry ("go to point and stand still (903): move state run, radius 0.125 m,
  2.0 m"). Move states are the ped move states of [../peds/ped.md](../peds/ped.md); in this page
  "walk" and "run" are the two values tasks of this family use (the numeric values 4 and 6).
- **Timers.** A task timer stores a start time and a duration in milliseconds of the game's
  millisecond clock ([../core/timer.md](../core/timer.md)). "The timer has run out" means the clock
  has passed start + duration. A timer that was never started never runs out.
- **Random numbers.** "Random a..b" means the game's integer random source
  ([../core/random.md](../core/random.md)) scaled into that range; where the exact scaling
  matters it is given.
- **Speech.** "Says context N" means the ped asks its speech audio for speech context N (the
  number is the audio's context ID; see the audio pages). The tasks only request; the audio
  decides whether anything is heard.
- **Animations** are named as `group/animation` with the group and animation names of
  [../formats/anim-config.md](../formats/anim-config.md) (for example `medic/CPR`). Blend
  amounts are the per-second blend rates of [../peds/animation.md](../peds/animation.md).
- **Distances** are in metres. Many checks compare squared distances; the page gives the
  distance and says "squared" only where the comparison (`<` or `<=`) matters.
- **Facing a point** means: the heading from the ped's position to that point.
- **Look at.** Several tasks make the ped turn its head toward an entity for a time; that is a
  secondary IK task (see [tasks.md](tasks.md)); this page gives only its duration.

## Behaviour

Entries are ordered by task type ID. IDs 103, 104, 105, 603, 1010-1013, 1023-1026, 1029, 1030
and 1102 have no task in this engine (no task reports them as its type) **[V]**.

### Medic treat injured ped (100), complex **[V]**

The task of an ambulance crew member. Parameters: the ambulance (may be none), the partner medic,
and whether this ped is the driver. Created for both crew members when an ambulance (model 416)
is spawned: each gets "car drive (709)" in a lower slot and this task in the primary slot; the two
partners refer to each other.

**Accidents.** The game keeps a list of 16 accidents (injured or dead peds that a medic can
treat; peds created by a mission script are not listed). An accident is *free* when it is not
being treated, has not been revived, and its victim is not marked as unreachable **[D]** (two
ped flags whose meaning is not proven **[?]**). "Nearest" is by 3D distance.
The *treatment point* of an accident is the midpoint of two of the victim's bones **[D]**
(bone identity not proven).

Sub-task sequence:

1. First sub-task: no vehicle: wander (912) as a medic (walk, random start direction 0..7).
   In the vehicle as driver: drive-wander (711, speed 30, driving mode 2). As passenger: car
   drive (709).
2. While drive-wandering (driver): each frame look for the nearest free accident. If found, mark
   it as being treated, compute its treatment point and drive to that point (710, speed 30,
   mode 2).
3. While driving to the point: if the victim is gone, go back to step 2. When the vehicle is within
   10 m of the point (squared distance < 100), say context 231, and leave the car (704).
4. As passenger in car drive (709): if the partner's primary task is this task and has a victim,
   copy its treatment point; when the vehicle is within 10 m of that point, say context 231 and
   leave the car. As driver in car drive (709): if the partner is a passenger of the vehicle,
   switch to drive-wander (step 2).
5. After leaving the car: send an "interesting event" (type 12) for the ambient attention system.
   If the accident is still held and has a victim, recompute the treatment point and walk to it
   (step 6). Otherwise pick the nearest free accident; if none: the driver re-enters the vehicle
   as driver, the passenger stands still (203) for 10000 ms and then re-enters.
6. Walk to the point: go to point and stand still (903: run, radius 0.125, 2.0). Each frame: if the
   victim is gone, pick the next accident. Unless the ped is already within 5 m (squared < 25) of
   the point and the walk was already retargeted, the ped checks the 16 entities it has scanned
   nearby: if one of them blocks the point (is within 0.125 m of it), pick the next accident;
   otherwise recompute the point and retarget the walk.
7. When the walk finishes: if the horizontal distance to the point is ≤ 1.0 and the height
   difference ≤ 2.0, start treat accident (101). Otherwise pick the next accident, excluding this
   one.
8. After treat accident: pick the nearest accident and continue as in step 5; none: re-enter the
   ambulance (as driver, or as passenger in the passenger door).
9. After entering the car: in the car, car drive (709); otherwise wander (912).

"Pick the next accident" re-targets a running walk in place. When the current sub-task is not a
walk, the original builds a new walk but loses it and returns an invalid result **(original bug)**;
the path is not reached in normal play **[D]**.
There is no time limit. When the task is destroyed, it releases its accident (the accident becomes
free again) unless the victim was revived.

### Treat accident (101), complex **[V]**

Parameter: the accident. First sub-task: if the victim exists and is not marked unreachable,
stamp the victim's time of death with the current time (so the body is not removed while being
treated), say context 232, look at the victim for 5000 ms, and achieve heading (902, 0.5, 0.2)
facing the midpoint of two of the victim's bones; otherwise do nothing (200). After the heading:
if the victim is gone or marked, end; otherwise stamp the victim again, set the ped's heading to
the computed heading and start give CPR (102). After give CPR (or do nothing), end.

### Give CPR (102), simple **[V]**

Parameter: the accident. On its first frame it remembers the ped's health and plays
`medic/CPR` (blend 4.0). It runs until the animation ends, then revives the victim: the accident
is marked revived, and (unless the victim is marked unreachable) an interesting event (type 11)
and a "revived" event (18) are given to the victim. Then it finishes.

Abort: yes for an immediate request. For other urgencies it answers yes only for these events:
death (10), health really low (52), on fire (58), in water (66), hit by water cannon (64), vehicle
damaged by weapon (41), vehicle damaged by collision (73); a damage event (9) when the medic's
health is ≤ 10 or it has lost 40 or more health since the task started; or when the medic's health
is ≤ 0. On yes the animation blends out at rate -1000 (instantly). Otherwise no. A non-immediate
request without an event is not supported (the original reads the event without a check).

### Present ID to cop (106), complex **[V]**

Parameter: a cop. Achieve heading (902, 0.5, 0.2) facing the cop; then say context 69 and hands up
(413) for 3000 ms (`ped/handsup`, blend in 4.0, out -4.0); then end. Ends early when the cop no
longer exists. Nothing in the game creates this task **(dead in the original)**.

### Drive fire truck (107), complex **[V]**

The fire truck crew's task, created like 100 when a fire truck (model 407) is spawned.
Parameters: the truck, the partner, whether this ped is the driver.
*Fire search:* the nearest burning fire by horizontal distance, skipping fires created by a
mission script, fires already being put out, and fires burning on a ped (see
[../weapons/fire.md](../weapons/fire.md)).

1. First sub-task (the ped must be in a vehicle, otherwise the task ends): driver: drive to the
   nearest fire (710: speed 30, mode 2, target radius 25.0); no fire: drive-wander (711: mode 0,
   speed 10). Passenger: car drive (709).
2. Each frame: if the ped is no longer in a vehicle, end. Driver driving to a fire that is now being
   put out: search again: none: drive-wander; another fire: retarget the drive. Driver
   drive-wandering: as soon as any fire exists, restart from step 1.
3. When the drive to the fire ends (still in the vehicle): use water cannon (109) on it. After the
   water cannon: step 1. When car drive or drive-wander end: end.

### Use SWAT rope (108), complex **[V]**

A SWAT member sliding down a rope from a police helicopter. Parameters: the rope; optionally the
helicopter. Created for a helicopter's crew (followed by the cop patrol) and by a script command.

1. First sub-task: abseil (423), animation `ped/abseil`, blend 4.0.
2. Each frame, if a helicopter was given and it is gone, its health is ≤ 0, or it is wrecked
   **[D]** (a helicopter mission value of 58): abort the sub-task urgently; if it agrees, release
   the ped (it falls freely: gravity back on, speed zero) and end.
3. While the sub-task is abseil or pause: if the ground height below the ped is higher than the
   ped's height minus 2.0, the ped has arrived: abort the sub-task and do nothing (200).
   Otherwise move down the rope by time step × 0.003 (rope length units), place the ped on the
   rope point, turn it by −0.05 × time step radians per frame, set its vertical speed to −0.03,
   and say context 177 every frame. When the rope has no more points: abort, do nothing (200).
4. After do nothing or pause: release the ped (as in 2), end. After abseil: pause (202) 100000 ms.

Abort: yes when the request is immediate, or the event is death (10), health really low (52), on
fire (58), in water (66), hit by water cannon (64), vehicle damaged by weapon (41), vehicle damaged
by collision (73), or the ped's health is < 20; then it asks the sub-task, and if that agrees it
releases the ped and answers yes. Otherwise no. The task is never interruptible by the
"interruptable" check.

### Use water cannon (109), complex **[V]**

Parameter: a fire. The ped stays in car drive (709). Each frame, while the vehicle is in the
driven state **[?]** (a vehicle status value 3) and the fire still burns, it aims the fire truck's
water turret at the fire (turret control belongs to [../vehicles/extras.md](../vehicles/extras.md)).
When either stops, it replaces the sub-task with a timed car drive of 0 ms, which ends at once,
and the task ends.

### Extinguish fire on foot (110), complex **[V]**

Parameter: a position. First sub-task: the nearest burning fire not created by a script within
10 m (squared distance < 100); go to point and stand still (903: run, 2.0, 2.0) to it. After the
walk: gun control (1020) aimed at the fire's position (no target entity, mode 4). After gun
control: start again. No fire: end. Nothing in the game creates this task
**(dead in the original)**.

### The death sequence (overview) **[V]**

1. A fatal damage response creates *die* (217) in the event response slot, with the weapon, the
   death animation chosen by the damage code (see [events.md](events.md)), and a fall option.
   The default animation is `ped/KO_shot_front`, blend 4.0.
2. Die (217) picks the sub-task: die (212), drown (213), die in car (215), or fall to death
   (277, [tasks-movement.md](tasks-movement.md)).
3. Die (212) plays the animation, sets the health to 0, and when the animation has ended and the
   body rests, sends the *death* event (10) to the ped itself. It never finishes on its own.
4. The response to the death event is *dead* (218), created with the time of death and the
   "drowned" mark. It never finishes: it is the corpse.

### Die (212), simple **[V]**

Parameters: animation group and ID, blend, animation speed (0 = the animation's own speed).
(Two other forms take an animation by name in a named block, or a loaded animation with play
flags; they are used by scripts and cutscene-like callers.) All game creators pass blend 4.0,
speed 0.

- First frame: start the animation (finish callback set; its "move" flag cleared; the speed set when
  > 0), set the ped's health to 0, stop all non-partial animations, record the time of death,
  put the ped in the *die* ped state (54). Animation ID 191 means "no animation": skip to the end
  step at once.
- Every frame the ped's IK is suppressed.
- After the animation ended: if the ped has collision, is not under water and is not being
  pushed **[D]** (a combination of physical flags), wait until it is on the ground (and, for a
  non-player standing on another entity, until that entity is static). Then send the *death*
  event (10) to the ped's own event group, with "drowned" = (the animation is `ped/DROWN`).
  This happens once. The task keeps returning "not finished".
- Abort: immediate: yes (the animation blends out at −1000; the ped goes back to the normal ped
  state and move state "still"). Otherwise yes only when the event is the death event (10);
  otherwise no.

### Drown (213), simple **[V]**

Die (212) with `ped/DROWN`, blend 4.0. On its first frame it also puts the ped in the die state,
clears a swim-related ped flag **[?]**, and for player 1 adds 1 to a statistic **[?]** (stat
170). The death event carries "drowned".

### Die in car (214), simple **[V]**

Die (212) with `ped/CAR_Dead_LHS` for the driver and `ped/CAR_Dead_RHS` for any other occupant,
blend 4.0.

### Die in car (215), complex **[V]**

Parameter: the weapon that killed.

1. Put the ped in the die state. If the ped's current event is a damage event (9), a copy (marked
   so that it is not re-forwarded) is given to every other occupant of the vehicle.
2. If the ped is not marked "stays in vehicle when dead" **[?]** (a ped flag), the weapon is not an
   explosion (51) and the vehicle is not a helicopter or plane: if the vehicle lets the ped get out
   (a per-vehicle-kind check), leave car and die (705). Otherwise, if the vehicle is of the ordinary
   car class **[D]** and the ped drives: stop its AI driving (cruise speed 0, mission none, a 2000 ms
   "stop" temporary action), car drive (709), and start a 2000 ms timer. Otherwise die in car (214).
3. Otherwise: die in car (214).
4. Each frame while driving with the timer: when 2000 ms have passed, die in car (214) if the ped
   was not created by a script and the vehicle does not let it out; otherwise leave car and die (705).
5. After leave car and die: if the ped is still in the vehicle, die in car (214). After 214: end.
6. Abort: leisurely: no; otherwise the sub-task decides.

### Drown in car (216), simple **[V]**

Finishes on its first frame: puts the ped in the die state, clears the swim-related flag, and for
player 1 adds 1 to stat 170 and marks its vehicle as "drowned in" (vehicle status, see
[../core/entities.md](../core/entities.md)); sends the death event (10) with "drowned". No
animation. Abort: always no.

### Die (217), complex **[V]**

Parameters: weapon, animation group, animation ID, blend, animation speed, a "fall to death" flag
with a fall direction (0..3) and a flag passed on to fall to death, and one more flag no code
reads.

1. Play the death cry (sound sample by weapon, volume 1.0): drowning (53): sample 341; weapons 49
   and 50: 342; explosion (51): none; weapon 54: 342 plus a blood sound on the ped, except for the
   player when a player option is set **[?]**; any other weapon: 343. (Sound sample numbers
   belong to the audio pages.)
2. Drowning in a vehicle (weapon 53, in a vehicle that is not a helicopter or plane, and not marked
   "stays in vehicle"): leave car (704, immediately) and stop here.
3. Otherwise put the ped in the die state and clear its other tasks.
4. In a vehicle: die in car (215). Drowning: drown (213). Fall to death flag clear: die (212)
   with the animation. Set: fall to death (277) toward the direction: 0 forward, 1 left (minus the
   right axis), 2 backward, 3 right.
5. Next: after leave car: start again (the ped now drowns on foot) or, still in the vehicle, drown
   in car (216). After 212, 213, 215 or 216, mark the ped as dead-handled **[?]** and end. After
   214 or others: end.
6. Abort: leisurely: no; otherwise the sub-task decides.

Creators: the damage response; the script "kill char" style command (weapon 0, `ped/KO_shot_front`,
blend 4.0); on fire (250); the explosion response (weapon 51); knock off bike; drowning (weapon
53, `ped/DROWN`).

### Dead (218), simple **[V]**

Parameters: time of death and "drowned". Never finishes; always accepts aborts.

First frame:

1. In a vehicle: blend `ped/CAR_Dead_LHS` (the ped sits at the left-hand doors, door codes 10/11)
   or `ped/CAR_Dead_RHS`, blend 4.0.
2. Ped state *dead* (55). Remember whether the ped was in the air ("falling").
3. Unless drowned, standing on another entity, or locked onto by a player: turn off the body's
   collision.
4. Health 0; the current weapon's model is removed and the weapon slot set to fists. A non-player
   drops its weapons as pickups ([../weapons/firing.md](../weapons/firing.md)).
5. Add a "dead ped" event (11) (with "drowned" and the time of death) to the global event group,
   and report an accident (for medics, see 100).

Every frame:

1. Drowned and now on the ground: collision off, "drowned" cleared, blend `ped/FLOOR_hit_f`
   (8.0), and lie along the ground. Else not drowned, on the ground, collision still on, not on an
   entity and not locked onto: collision off, lie along the ground. Else if it was falling: lie
   along the ground.
2. *Lie along the ground*: the body's pitch = asin(forward · ground normal) and roll =
   asin(right · ground normal), each with the dot product clamped to −1..1.
3. *Blood pool* (not drowned): dt = now − time of death. For dt < 2000 nothing. At the first
   frame after 2000 ms, if the water surface is at or above the body, no pool ever. Then until
   dt = 7000 a temporary shadow-like decal with the blood texture, colour (200, 0, 0), intensity
   255, half-size (dt − 2000) × 0.00015 m, drawn up to 40 m; at dt ≥ 7000 one permanent decal of
   size 0.75 m lasting 40000 ms.
4. *Stepping in blood*: with radius r = 0 (dt < 2000), 0.75 (dt > 7000), else (dt − 2000) ×
   0.00015, each of the up to 16 scanned nearby peds within r gets bloody footprints **[D]** (a
   ped flag and a footprint counter of 200).
5. Not drowned: IK suppressed and the move speed zeroed. Drowned: the "on ground" marks are cleared.

### Hit response (230), complex **[V]**

The response to a ped running into another ped. Parameter: the side hit (0 front, 1 left,
2 back, 3 right). Its only sub-task is the matching *hit from* animation task (see "Hit animation
tasks" below: 404, 405, 403, 406). Ends when it ends.

### Hit by gun response (231), complex **[V]**

As 230 with the *hit by gun from* tasks (408, 409, 407, 410). Nothing in the game creates it
**(dead in the original)**. Abort: leisurely no, otherwise the sub-task decides.

### On fire (250), complex **[V]**

The response of a non-player ped to the "on fire" event (58). (The player gets player on fire
(255) in a secondary slot instead.)

1. Sub-task: smart flee (911) from player 1: 1000.0 m, 100000 ms, 1000, 1.0.
2. Each frame: if the ped is under water, its fire goes out. While fleeing: no fire: end (after an
   urgent abort is accepted). Burning: say the burning cry every frame (sample 346, volume 0.1;
   only when the regional content setting allows it **[?]**) and take *fire damage*; if that
   kills, die (217: weapon 0, `ped/KO_shot_front`, blend 4.0), and the kill is credited to the
   fire's creator with weapon 18.
3. Ends when the flee ends.

*Fire damage* per frame (unless the ped is fireproof): damage = fire damage multiplier × 500.0 ×
time step ÷ 1000, weapon 37, body part torso (3), passed to the damage system
([../weapons/damage.md](../weapons/damage.md)).

### Player on fire (255), simple **[V]**

The player's burning: lasts at most 5000 ms. Each frame: no fire: finish. After 5000 ms, or when
swimming: put the fire out and finish. Player 1 fireproof: no damage. Otherwise fire damage (as in
250); if it kills, a damage event (9: no attacker, weapon 37, torso) is sent once (with the
burning cry) and the task waits for the response; otherwise the burning cry. Abort: always no.

### Choking (263), simple **[V]** (re-trigger **[D]**)

Caused by damage from weapons 41 (spraycan), 42 (extinguisher) or 17 (tear gas). Parameters:
attacker, "tear gas". If the ped already chokes, the running task gets the new attacker instead.

1. Initial time left: 1000 + ⌊(r & 0xffff) / 32768 × 1000⌋ ms (r = rand, so 1000..1999).
2. Each frame: if there is an attacker, the ped is not the player and it is not tear gas, and the
   attacker is in front (forward · direction > 0), the ped turns to face the attacker. Time left
   −= time step ÷ 50 × 1000 (truncated, not below 0).
3. First: blend `ped/gas_cwr` (4.0) at speed 0.75 + 0.25 × rand/32767.
4. When the time left reaches 0 during `gas_cwr`: blend `ped/idle_tired` (4.0); the time left
   becomes the time since the start, or, if that is ≥ a random 8000..12000, a new random
   8000..12000. When it reaches 0 during `idle_tired`: blend out (−4.0); the task ends when the
   animation is gone.
5. Every frame the coughing sound (sample 340, volume 1.0).

Re-trigger by a new attacker **[D]**: time left = random 1000..2000; if already recovering, restart
`gas_cwr` at speed 0.8 + 0.3 × rand-fraction. Abort: leisurely: yes (blends out). Urgent/immediate:
no for an event (other than a script command) of priority below 57; otherwise yes. The choking
does no damage itself.

### Hit animation tasks (403-412, 414), simple **[V]**

These tasks play one animation of the `ped` group once (blend 4.0) and finish when it ends. Their
type ID is fixed per kind (every creator passes the same value):

| ID | Name | Animation | Created by |
|---|---|---|---|
| 403 | hit from back | `ped/HIT_back` | hit response (230), side 2 |
| 404 | hit from front | `ped/HIT_front` | 230, side 0 |
| 405 | hit from left | `ped/HIT_L` | 230, side 1 |
| 406 | hit from right | `ped/HIT_R` | 230, side 3 |
| 407 | hit by gun from rear | `ped/Shot_partial_B` | hit by gun response (231), side 2 |
| 408 | hit by gun from front | `ped/SHOT_partial` | 231, side 0 |
| 409 | hit by gun from left | `ped/SHOT_leftP` | 231, side 1 |
| 410 | hit by gun from right | `ped/SHOT_rightP` | 231, side 3 |
| 411 | hit wall | `ped/HIT_wall` | walking around a building (509), move back and jump (511), a failed jump |
| 412 | cower | `ped/handsCOWER` | ped threat and gun aimed at responses, evasive cower (512), react to gun aimed at (601), investigate dead ped (600), a script command |
| 414 | hit from behind | `ped/HIT_behind` | hit ped with car (505) |

Abort (shared by all of them): the animation is told to finish; if it is a "partial" animation it
blends out at −4.0, otherwise the standing idle blends in. Urgent: yes; immediate: yes with blend
−1000; leisurely: no (the task ends when the animation is gone). If the event is a script command
whose task is "run named animation" (401), the animation is left running.

### Duck while shots whizzing (311), simple **[V]**

A duck (415) of the cower kind with a time: if no duck animation runs, it starts
`ped/handsCOWER` (blend 4.0) and then behaves like duck. Created as the response (311) to the
"gun shot whizzed by" event (49) **[D]** (creators not searched).

### Duck (415), simple **[V]**

Ducking or crouching, in the secondary duck slot (or primary). Parameters: kind (0 cower, 1-4
crouch kinds), length in ms (0 = until told), and a shots-whizzing counter (−1 = none).

- Kind 0 plays `ped/handsCOWER`; the other kinds the crouch animation **[D]** (blend 4.0); a running
  `ped/idle_tired` blends out at −2.0. The ped is marked *ducking* while the task runs.
- Kinds 2 and 4 may move: once the duck animation is fully in (blend > 0.99), a *move request*
  (from the controlling task) plays the crouched gun-move forward/back or the crouch roll
  left/right (blend 8.0). Kind 2 must be told to keep moving every frame: if the controller does not
  send a request for 5 frames, the duck aborts itself (urgent).
- Ends: length ≠ 0 and the time passed: leisurely self-abort (blend out −4.0; ends when the
  animation is gone); finished; or health < 1.
- Abort: immediate: yes (−1000). Urgent, for a "gun shot whizzed by" event (49) whose response is
  311 and has a source, while the counter is ≥ 0: yes at once. Otherwise (unless rolling) blend out
  (−8.0): urgent yes, leisurely no.
- Asked again while running: restart the time; with a counter it is re-armed with a random value
  **[?]** (the exact formula is not settled).

### Hit head (500), simple **[V]**

Plays `ped/HIT_wall` (blend 8.0) once and finishes. Created when a jump ends against a ceiling and
by in-air and follow-in-formation tasks. Abort: blend out −4.0; urgent/immediate yes, leisurely no.

### Investigate dead ped (600), complex **[V]**

The response to the "dead ped found" event when the response is 600. Parameter: the dead ped.

1. Remember the ped's own position. Choose a look time: 5000 + ⌊(r / 65536) × 2000⌋ ms, where r
   is a 16-bit random value. Stand still (203) for 1000 ms while looking at the body for 1000 ms.
2. Go to point and stand still (903: run, 0.5, 2.0) to the point 2.0 m from the body on the line
   from the body to the ped, at the body's height. Each frame the point is recomputed; if it moved
   by more than 1.0 m (squared > 1.0) the walk is retargeted.
3. Achieve heading (902, 0.5, 0.2) facing the body; then look at the body for the chosen look
   time and signal at it (1210: forever, no flag).
4. Play animation ID 4 of the ped's own movement group (run animation, 400, blend 4.0); in the
   default group that slot is `roadcross` **[D]** (which group a given ped uses is not proven
   here). During it, say context 181 every frame.
5. Walk back to the remembered position (900: walk, radius 0.5). Then end.

Ends when the body no longer exists.

### React to gun aimed at (601), complex **[V]**

The response to "gun aimed at" when the response is 601. Parameter: the aggressor.

1. Pause (202): 0 ms on foot, random 1000..2000 ms in a vehicle.
2. In a vehicle: leave the car (704). Then achieve heading (902, 0.5, 0.2) facing the aggressor.
3. If the ped's personality allows cowering **[D]** (a ped-stat flag), cower (412, `ped/handsCOWER`,
   blend 4.0), then say context 115 and smart flee (911: from the aggressor, 60.0 m, effectively
   forever, 1000 ms, 1.0). Otherwise say context 114, hands up (413) for random 3000..5000 ms, then
   wander (912: walk, the direction away from the aggressor) for at most 10000 ms.
4. End when the flee or wander ends, when the 10 s of wandering are over and the wander agrees to
   stop, or when the aggressor no longer exists.

### Wait for backup (602), complex **[V]**

Parameters: the aggressor, the backup ped, a wait distance. Starts a 20000 ms timer, then pauses
and faces the aggressor exactly as 601 steps 1-2. If the ped's current weapon is a gun (instant-hit
fire type), gun control (1020: the aggressor, mode 1, 100, 2000 ms); otherwise end. After the gun
control it faces the aggressor and fires again while the backup exists and is alive, the timer has
not run out and the ped is at least the wait distance (horizontal) away from the backup; otherwise
it ends. Nothing in the game creates this task **(dead in the original)**.

### Extinguish fires (604), complex **[V]**

The response to the "fire nearby" event when the response is 604. No parameters. *Nearest fire:*
the nearest burning fire (by horizontal distance, any origin, not on a ped) within 20 m (3D,
`<=`).

1. No fire: end. Otherwise go to point and stand still (903: run, radius 1.5, 2.0) to it; each
   frame, if the nearest fire changes, retarget; if none, end.
2. At the fire, if it is still the nearest: with a fire extinguisher (weapon 42), gun control (1020)
   aimed at the fire's position (mode 5); otherwise stand still for 2000 ms. If another fire is now
   nearest, start again.
3. While spraying: if another fire becomes the nearest and the sub-task agrees to an urgent abort,
   start again.
4. After the spraying or standing: if the target is still the nearest fire, put it out at once
   (the fire ends), then start again.

If both the target and the nearest fire are gone at step 4 the original acts on no fire
**(original bug)**; an implementer ends the task instead.

### Kill ped on foot (1000), complex **[V]**

The general "attack this ped" task. It decides between fighting with fists or a melee weapon
(1001) and shooting (1002), deals with a target in a vehicle, and ends when the target is dead.

**Parameters.**

| Parameter | Meaning |
|---|---|
| target | the ped to kill (a reference: cleared when the ped is removed) |
| time limit | ms from creation; ≤ 0 = none. Almost all creators pass none. |
| ducking conditions, duck length, duck chance, competence | passed unchanged to the armed attack (1002), see there |

Who passes what **[V]**: nearly every creator (event responses to anger, threats, guns aimed,
being dragged out of a car, shots, vehicle damage; road rage; cop and gang tasks; the script
command 1506) passes (no limit, 0, 0, 0, competence 1). The ped threat response passes a time limit
of 10000 ms when its response is 1023 **[D]** (the response code value, not a task). Script command
1588 passes three script values as the ducking parameters. Script command 1957 passes a script
value as the time limit. Gang wars, the wanted-level spawner, group attack allocators and the
player's "attack" command to group members pass competence 2. A conversation partner that turns
on the player passes competence 0.

**Internal marks.** *shot by player* (set from outside **[?]**, passed every frame to the
current attack and cleared), *restart*, *can drag out* (the target's door can be reached),
*target dead handled*, *aim immediately* (passed once to the next armed attack), *stand-down
resume* and *standing down*. A 2000 ms *re-check timer* is started whenever the task creates a
drag-out, melee or armed sub-task.

**Melee or armed.** The ped's current weapon is a *melee weapon* when its fire type in the weapon
data (at skill level "standard") is melee ([../formats/weapon-config.md](../formats/weapon-config.md)).
Fists count as melee.

**Moving vehicle.** A target vehicle *moves* when the length of its horizontal move speed is
greater than 0.1 (metres per 1/50 s, = 5 m/s).

**Weapon gift.** When the target is a player, and either the player is in a zone where police
are not allowed **[?]** (a zone attribute) or the player stands on another entity than the ped and
is closer than 5.0 m, and a player option is set **[?]**, and the ped is a cop or a gang member
(ped types 6..16) not created by a mission script: the ped gets a pistol (22) with 1000 rounds,
selects it, and its move state is set to "still".

**First sub-task.**

1. No target: end. Target health ≤ 0: mark *target dead handled*.
2. The ped is in a vehicle: leave car (704).
3. Weapon gift check.
4. The target is driver or passenger of a vehicle: destroy car (1003) if the vehicle is a
   helicopter or plane, or the ped must stay in place **[D]**, or the vehicle *moves*, or the
   vehicle is locked against this ped, or it is a bike and the ped's weapon is not melee, or it is a
   boat, or the target's door cannot be reached, or the target is marked as not to be dragged out
   **[?]**; otherwise drag ped from car (703) on the target.
5. Otherwise: melee weapon: kill ped on foot melee (1001); else kill ped on foot armed (1002)
   with the ducking parameters, competence and *aim immediately*.
6. On every path after step 1 the ped drops anything it holds.

**Every frame.**

1. Mark the ped as attacking **[D]** (a ped flag that gang code reads; cleared when the task ends
   or is aborted).
2. No target: end.
3. While the sub-task is a pause (202) of a stand-down: if *standing down* and the target player
   is no longer under "everybody back off" **[?]** (a wanted-state flag), ask the pause to stop
   (urgent). Keep the pause; nothing else runs this frame.
4. Time limit passed: if the sub-task agrees to an urgent abort, stand still (203); otherwise go to
   step 8.
5. *restart*: if the sub-task agrees, start again with the first sub-task.
6. If the target is not yet *dead handled*:
   - Target health ≤ 0: if the sub-task agrees to an urgent abort: mark it; a signal at ped (1210)
     in progress is kept; a cop whose target is not a player says context 14; a ped marked to
     gloat **[?]** gets signal at ped (1210); otherwise do nothing (200), which ends the task.
   - Target is a living player whose wanted state says "everybody back off", or the ped is a cop
     marked "don't pursue" while the wanted state's road-block counter is 0 **[?]**: pause (202)
     (and *standing down* if *stand-down resume* is set).
7. By sub-task (vehicle tests are on the target's vehicle when it is driver or passenger):
   - melee (1001): pass *shot by player*. Weapon no longer melee: armed (1002). Target in a
     helicopter or plane: destroy car. Target in another non-boat vehicle the ped may open (and
     the ped need not stay in place): re-test *can drag out*: drag out or destroy car.
   - drag out (703): vehicle *moves*: destroy car. Else when the re-check timer runs out: re-test
     *can drag out*; if not, destroy car; restart the timer.
   - armed (1002): pass *shot by player*. A non-player whose weapon became melee: melee (1001).
     A non-player whose current weapon has no ammunition: select the first of the 13 weapon slots
     with ammunition (stay armed); if there is none, select fists and switch to melee. Then the
     vehicle tests: helicopter/plane: destroy car; bike, boat or must-stay-in-place: no change;
     not moving and not locked: drag out if *can drag out*, else destroy car.
   - destroy car (1003): target out of the vehicle: melee or armed by weapon. Vehicle wrecked
     **[D]**: signal at ped (1210). Target marked not to be dragged out: no change. Otherwise (same
     vehicle tests as above, vehicle not moving): *can drag out*: drag out; else when the re-check
     timer runs out, re-test, drag out if possible, restart the timer.
8. Clear *shot by player*. If the target and the ped stand on entities of different areas
   (interiors), the ped gets the "area codes" event (67) about the target.
9. If a new sub-task was chosen and the current one agrees to an urgent abort, create it.
   Otherwise, for a gang member (ped types 7..16) attacking a gang member or a player, the ped
   taunts: says context 17 (target type 7), 18 (type 9) or 19 (type 14) (the audio throttles it).

**Signal at ped (1210) as created here:** if the target is the player, say context 259; else if
the target is not in a group led by the player, say context 258; then signal at the target for a
random 0..1499 ms.

**Pause (202) as created here:** the ped stops at once, then pauses 10000 ms when standing down
under *stand-down resume*, else 2000 ms.

**Next sub-task.**

| Finished | Next |
|---|---|
| (no target) | end |
| do nothing (200), stand still (203) | end |
| pause (202) | a "don't pursue" cop: if the road-block counter > 0, armed attack; else another pause. Otherwise, standing down and the back-off is over: start again (first sub-task). Otherwise end. |
| leave car (704) | weapon gift check; still in a vehicle: car drive timed (719) 2000 ms; else melee or armed (re-check timer started) |
| car drive timed (719) | leave car (704) |
| drag out (703) | the drag ended with a forced entry **[D]**: destroy car; else melee or armed |
| melee, armed, destroy car | end |
| signal at ped (1210), others | end (without clearing the attacking mark) |

**Abort:** clears the attacking mark; no sub-task: yes; otherwise the sub-task decides.

### Kill ped on foot, melee (1001), complex **[V]**

Approach and fight with fists or a melee weapon. Parameter: the target.

- *Ranges*, recomputed before every distance test: attack range 8.0 m; arrive range = the
  "range" value of the ped's fight style from the melee data **[O]** (`melee.dat`; the style of the
  fight task (1016) in the ped's attack slot, or the first style if there is none). Distances are
  3D.
- *Target in water*: the target is under water **[D]**.
- Sub-tasks: seek entity (907: the target, 50000 ms, retarget 1000 ms, radius 1.0, 2.0, 2.0);
  fighting control (1019: the target, angle 0, range 8.0); pause (202): the ped stops, 100 ms;
  stand still (203) 2000 ms; *shake fist*: a sequence of achieve heading toward the target (0.5, 0.2)
  and shake fist.
- The ped says context 89 every frame.

1. First sub-task: register an interesting event (19). No target: end. Within the arrive range
   (`<=`): fighting control. Otherwise: seek, or (ped must stay in place) pause.
2. Every frame: target gone or dead: end. Shake fist or stand still: unless the target is in
   water, fighting control (after an urgent abort). Pause or seek: target in water: shake fist;
   strictly within the arrive range: fighting control. Fighting control: target in water: shake
   fist; strictly farther than 8.0 m: pause (must stay) or seek.
3. Next: after fighting control: pause (must stay); within arrive range: pause; else seek. After
   seek: fighting control. After pause: within arrive range: fighting control; else seek (may
   move); else if the ped has been pausing for more than 3000 ms: end; else pause again. After
   shake fist or stand still: target not in water: start again; else stand still.
4. Abort: the sub-task decides.

### Kill ped on foot, armed (1002), complex **[V]**

The gunfight: approach to shooting range, shoot in bursts, strafe, duck and use cover. Normally
a sub-task of kill ped on foot (1000), which passes on its own target, flags and the three
ducking parameters and the competence below, and which switches the ped to melee (this task never
does).

**Parameters.**

| Parameter | Meaning |
|---|---|
| target | the ped to kill. The task ends when it no longer exists or its health is ≤ 0. |
| ducking conditions | bit mask. Value 1: roll for a duck when the attacker's parent says the player has just shot. Value 4: roll for a duck periodically while the target is closer than 20 m. Other bits are not read. |
| duck length | ms (16 bits). Length of every duck started by the conditions above; plus 2000 ms it is also the minimum time between periodic rolls. |
| duck chance | percent: a roll of random 0..99 below it ducks. |
| competence | signed. > 0 enables cover seeking, the 6 s crouch after an attack, and cover use; the value 2 also changes the cover search **[?]** (a search option whose effect is not traced). |
| aim immediately | one-shot flag set by the parent: the next gun control it builds skips the aim-up delay; then cleared. |

**Terms.** *R* = the *target range* of the ped's current weapon at its skill level
([../formats/weapon-config.md](../formats/weapon-config.md)). *dist* = 3D distance ped-target.
*Stay* flags: two ped behaviour flags set by scripts **[D]** ("stay in place" and "stay in place,
but may shoot"), written here *stay-1* and *stay-2*. *Armed target*: the target's current weapon
is not a melee weapon. "rand" is the C-library style random source; "random a..b" the game's
range random ([../core/random.md](../core/random.md)).

**Attack line of sight (cached).** A line test from the ped's head bone **[?]** (bone 5; or the
ped's position + 0.25 m up when ducking) to the target's same bone, against buildings, vehicles
and objects (not peds), see-through surfaces ignored; the target's own vehicle is excluded.
The result is cached:

1. Check interval 10000 ms and "moved" threshold 3 m. If the ped is in an interior, or the target
   is the player and (the current area is an interior or the ped is a mission ped), the interval
   is 5000 ms, and the threshold 2 m when the load level is below 2 **[D]**.
2. Clear less than one interval ago: clear, without a test.
3. Blocked no more than one interval ago: test again only if the ped or the target moved more than
   the threshold from where they were at the blocked test; otherwise blocked.
4. After a test, remember the time of the result (and, when blocked, both positions).

**In the leader's firing line.** True when the ped's group leader is the player, the leader has
a locked-on target and a non-melee weapon, the ped is less than 2.0 m (horizontal, perpendicular)
from the horizontal line leader→target, in front of the leader (positive 3D dot product of
leader→target and leader→ped), and within 10 m of the leader (squared < 100).

**Building the attack.** With a thrown weapon: throw control (1021) at the target. Otherwise gun
control (1020): command "timed bursts" if the line of sight is clear, "aim only" if blocked;
burst of 5; no time limit; attack interval multiplier 1.0; the aim-immediately flag. The
*attack phase* ends 4000 + ⌊(r & 0xffff) / 32768 × 4000⌋ ms from now (4 to 8 s; r = rand); the
*last attack* time is set to now and the line-of-sight cache is forced to re-test. A ped in a
group says context 207.

**Building the approach (seek).** t = time since the approach started (0 if not started).
t < 3000 ms: seek entity (907) on the target: 50000 ms, retarget 1000 ms, radius 6.0 m, 2.0, 2.0.
3000 ≤ t ≤ 8000: the same with radius 6 − (t − 3000) × 5 / 5000 (shrinks from 6 to 1 m).
t > 8000: *side-step*: with d the horizontal unit vector ped→target and s = (−d.y, d.x) × 1.5 m,
try the points target + s, then target − s; the first one with a clear line from the target
(buildings, vehicles, dummies) gets go to point and stand still (903: run, radius 0.5, 2.0); if
neither: seek with radius 1.0. Speech: if the target is the player, a cop says context 43 when
more than one cop pursues, else 199 (and in either case the player answers with context 44);
other peds in a group say 43.

**Building a pause.** The ped stops at once (one stand-still step) and pauses (202) 100 ms.

**First sub-task.**

1. No target: end.
2. *Cover attempt*, when not stay-1, the low bit of rand is 1, competence > 0, and (dist > 30 m,
   or dist > 6 m and the target is armed): ask the cover system ([../peds/ped.md](../peds/ped.md))
   for a cover point against the target; its standing position + 1.0 m up must have a clear line to
   the ped (buildings and vehicles). Then start a 6000 ms crouch (secondary duck) and go to
   point (900: run, radius 0.5) there. Otherwise drop the cover point and continue.
3. dist ≤ R/2 and line of sight clear: attack.
4. No stay flag: approach.
5. A stay flag: line of sight clear: pause; blocked: pause with a thrown weapon, else gun control
   with "aim only".

**Every frame.**

1. Target gone or dead: end.
2. Ducks: with condition 4, when now > last roll + duck length + 2000 ms and the ped is not ducking:
   if dist < 20 m (squared < 400, strict) and random 0..99 < chance, start a secondary duck of
   the duck length; the roll time is updated in every case. Else with condition 1, when the
   player has just shot and random 0..99 < chance: restart the running secondary duck's timer, or
   start one.
3. While a secondary duck exists it is marked as controlled by this attack **[?]**.
4. While approaching (907): attack (with the line-of-sight result as command) when the ped is in
   its leader's firing line; or when the line of sight is clear and (stay-1 is set, or dist < R/2
   and not stay-1 and (the target moves toward the ped's facing side: target velocity · ped
   forward < 0, or more than 2000 ms since the last attack)); or when the line of sight is clear
   and the target is under water. Otherwise a ped in a group says context 65.
5. While shooting (1020), tell the gun control to finish (command "finish") when: dist > R; or
   dist > R/2, not stay-1, and more than 2500 ms since the last attack; or dist > 4 m, not stay-1,
   and the attack phase is over; otherwise when the line of sight is blocked. Then, if the ped
   has a use-gun secondary task, it says context 207 (in a group) and sends a *move request*:
   - target under water: none;
   - strafing (now before the strafe end, not stay-1): side 0 left, 1 right, 2 forward, 3 back;
   - else dist < 4 m and not stay-1: back away;
   - else none; and if a reverse is armed, flip the side (left↔right, forward↔back), disarm it, and
     strafe 2500 ms more.
   With a secondary duck, the request goes to the duck (left/right at most once per 3000 ms,
   forward/back every frame), otherwise to the gun task.

**Next sub-task**, by the one that finished:

| Finished | Next |
|---|---|
| seek (907), go to point and stand still (903) | line of sight clear: attack (approach timer cleared); else pause (approach timer started if not running) |
| go to point (900) | clear: attack; else pause |
| pause (202), stand still (203) | no stay flag: say context 144, approach (start the approach timer if not running). A stay flag: dist < R and clear: attack; else pause |
| duck (415) | clear: attack; else pause; the ducking mark is removed |
| gun control (1020), throw control (1021), and type 901 | the *re-attack table* below |
| anything else | end |

*Re-attack table* (m = min(0.8 R, 23 m)):

1. stay-1: pause (last attack = now).
2. dist < 3 m: attack.
3. dist > m: stay-2: pause; otherwise seek with radius min(0.6 R, 20 m), 2.0, 2.0.
4. Otherwise (3 m ≤ dist ≤ m), in this order (sub-steps 4 and 5 are evaluated independently, so
   5 can override the strafe chosen in 4):
   1. The finished sub-task was gun control, it reports a flag **[?]** (copied from the use-gun task;
      meaning not proven), and no stay flag: say 144 and seek with radius 2.0.
   2. *Use cover*: the target is armed, the ped has a cover point that is still valid against the
      target, and the ped is within 0.75 m (horizontal) of its standing point. Low cover: when
      dist < 12, ducking is allowed, (rand & 3) = 0 and no secondary duck runs: say context 85 and
      duck (415) for 2500 ms. High cover (two kinds): when (rand & 1) = 0 and the weapon is not
      thrown: attack, with the attack phase 5000 ms, last attack now, a 2500 ms strafe out of
      cover to the side of the cover kind (left or right) with a reverse armed (so the ped steps
      back), and the secondary duck removed. If no case applies, the cover point is dropped.
   3. *New cover*: competence > 0, dist > 6, armed target and (rand & 1) = 1: find a new cover
      point whose standing point is within 0.75 R of the target (horizontal) and has a clear line
      to the ped; say 65 (in a group), crouch 6000 ms, go to point (900) there (+1.0 m up).
   4. dist > 10 m: (rand & 3) = 0: unless stay-2, say 144 and seek with radius dist − 4 m;
      = 1: unless stay-2, strafe forward for 2000 ms.
   5. (if no task was built yet) dist > 5 m and a new (rand & 3) = 0: strafe to a random side (rand & 1) for 2000 ms; if a 2.5 m
      line toward that side (buildings, vehicles, objects) is blocked, the other side.
   6. Nothing chosen: line of sight clear: attack. Blocked: with (rand & 3) = 0 strafe 2000 ms to
      the side (rand < 16383 → side 1, else 0); then pause.
5. After any result of this table: when (rand & 1) = 1, competence > 0, ducking is allowed and the
   ped is not at a high cover point, start a 6000 ms secondary crouch. The approach timer is
   cleared.

**Abort.** Leisurely: no. Urgent: no if the event is "gun aimed at" (31) from the ped's own target;
otherwise the sub-task decides. Immediate: the sub-task decides.

This task passes no accuracy value; accuracy belongs to the ped and its weapon skill
([../weapons/firing.md](../weapons/firing.md)).

### Destroy car (1003), complex **[V]**

Attack a vehicle. Parameters: the vehicle and three values passed on to the armed variant (1005).

1. First sub-task: no vehicle: end. The ped is in a vehicle: leave car (704). Melee weapon:
   destroy car melee (1004); otherwise destroy car armed (1005).
2. Each frame: vehicle gone or its health ≤ 0: end. A restart request **[?]** restarts. Melee
   sub-task but the weapon is no longer melee: armed (after an urgent abort). Armed sub-task and a
   non-player without ammunition: first weapon slot (0..12) with ammunition, else fists and melee.
3. Next: after leave car or drag ped from car: melee or armed by weapon; otherwise end.

### Destroy car melee (1004), complex **[V]**

*Range* = the vehicle's bounding sphere radius + 0.35 m; *angle* = the direction from the vehicle
to the ped.

1. First: within range (squared): the ped turns to the vehicle and gets fighting control (1019:
   the vehicle, angle, range). Else must stay in place: pause (202) 100 ms. Else seek entity
   (907: the vehicle, 50000 ms, 1000 ms, 1.0, 2.0, 2.0).
2. Each frame: while seeking, switch to fighting when in range. While fighting: if the distance is
   more than range + 0.6, seek; otherwise update angle and range.
3. Next: a leisurely abort was requested: end. After seek: fighting control. After go to point:
   test range again. After pause or fighting: may move: seek; must stay: pause again, or end after
   3000 ms of pausing.
4. Abort: immediate: the sub-task decides. Leisurely: remember to end when idle; no. Urgent: no for
   a collision with this vehicle while it is still, or while it is slow (squared speed < 0.0225)
   and coming toward the ped, or a "potential walk into vehicle" event for this vehicle; otherwise
   the sub-task decides.

### Destroy car armed (1005), complex **[V]**

*Range* = weapon range × 0.5; *search distance* = max(0.8, 0.45 × range) × 1.1 **[D]** (the exact
combination of the two numbers was read from the reconstruction).

1. First: no vehicle: end. Farther than the search distance: must stay: pause 100 ms; told to go
   to the vehicle **[?]**: go to point and stand still (903: run, the vehicle position, 0.5, 2.0);
   else seek (907). In range: turn to the vehicle and attack: thrown weapon: throw control (1021);
   otherwise gun control (1020: the vehicle, timed bursts, burst 5, 5000 ms, multiplier 1.0).
2. Each frame while approaching: closer than 0.55 × weapon range, or must stay: stop and attack.
3. Next: after the approach: attack. After a pause: may move: seek; else attack if in range,
   otherwise pause. After the attack: must stay: pause; else seek.

### React to attack (1006), complex **[V]**

The response to being hit in a fight. Parameters: the attacker, the body part, the direction,
the hit power, and the attack kind. First sub-task: the player gets do nothing (200) in some
control states **[?]**. For a strong hit while ducking (or, for non-players, certain hit kinds
**[?]**), or a hit of kind < 9 when health < 30: the ped is pushed away from the attacker and
falls (fall and get up (208), 1000 ms; the back-fall animation for direction 2). Otherwise be hit
(1008) with the attacker (if a ped), part, direction and power.

### Be kicked on ground (1007), simple **[V]**

Plays `ped/FLOOR_hit` once (or `ped/FLOOR_hit_f` when the ped lies face down **[D]**), blend 8.0,
from the start; ends when it ends. Abort: urgent/immediate yes; leisurely: blend out −4.0, no.
Nothing in the game creates it **(dead in the original)**.

### Be hit (1008), simple **[V]**

A standing hit reaction. Parameters: attacker, body part, direction (0 front, 1 left, 2 back,
3 right), hit power; optionally the animation chosen by the damage code.

1. Each frame: hit from the front by an attacker and not the player: turn to face the attacker.
2. First frame: the hit cry (sample 345; a ped of type 8 hit by a player first tries a speech
   context 16 with 1000 ms delay **[D]**). Animation, if none was given: hit from the front by an
   attacker in a fight (combo moves 0-2 of a fighting style): the hit reaction of that style for
   that move (`<style group>` reaction 1..3); else torso hit: `ped/HIT_front`; else by direction:
   `ped/HIT_L`, `ped/HIT_back`, `ped/HIT_R`; front: `ped/HIT_walk` if power > 5, else
   `ped/HIT_front`. Blend 8.0. The task ends with the animation.
3. Abort: urgent/immediate: no for an event of priority < 62, otherwise yes. Leisurely: blend out
   (−4.0), no.

### Be hit while moving (1009), simple **[V]**

Nothing in the game creates it **(dead in the original)**. It picks a knock-down or hit animation
from a strength class and direction with random rolls; its non-player paths leave the task without
an animation reference in several cases **(original bug: would crash)**.

### Kill all threats (1014), complex **[V]** (threat choice **[D]**)

Parameters: three values passed on as the ducking parameters of kill ped on foot. It takes the
first ped in the ped's scan list (16 entries) that it hates (acquaintance "hate"), and runs kill
ped on foot (1000: that ped, no limit, the three values, competence 1) on it; then the next
threat; when there is none: stand still (203), then end.

### Kill ped group on foot (1015), complex **[V]**

Parameters: a ped group and a ped. *Nearest member*: of the group's 8 member slots, the nearest
(squared distance) living member that is not the ped itself, not in the ped's own group, and not
the leader's target; a player member is skipped when a player option is set and the ped is not a
cop created by the population **[?]**. If none is found, the leader's target is used. First: no
target: do nothing (200); otherwise kill ped on foot (1000: no limit, 0, 0, 0, 1). After it ends:
the next nearest member, or look about (422) for random 3000..4000 ms, then end.

### Fight (1016), simple **[V]**

The melee engine. It runs in the ped's secondary *attack* slot and is driven by a command sent
every frame, by fighting control (1019) for AI peds and by the player's on-foot control for the
player. Parameters: target (may be none), first command, idle period (ms, at most 60000; AI
60000, player 2000).

**Fight data** ([../formats/weapon-config.md](../formats/weapon-config.md), `melee.dat` **[O]**):
13 *combos* (fighting styles and melee weapons): the four unarmed styles (standard, boxing,
kung fu, "tough guy"), bat (also golf club animations), knife, golf club, sword, chainsaw, dildo,
flowers, kick, and pistol whip. Each has 5 *moves* (attack 1, attack 2, attack 3, ground attack,
running attack) with hit time, chain time, radius, hit level, damage and sounds; block times; a
flag set; and a range (1.6 m for all **[O]**). File times are 1/30 s frames. Flags: attack 2,
attack 3, ground attack and running attack allowed; per move "target falls" and "target never
falls"; "has block"; "has own idle". The hit level is parsed from its first character only:
H, L, G, B, or none **(original behaviour: "HL" reads as H)**. The strike point of each level
in the attacker's frame (x right, y forward, z up, metres): H (0, 0.7, 0.5), L (0, 0.7, 0),
G (0, 0.7, −1.0), B (0, 0.7, 0.4) **[O]** (from the file; it also defines levels HL, LL and GL,
which no move can select). The combo's animation group holds, by animation slot: attacks
1..running (5 slots), hit reactions 1..3, block, idle stance.

The *weapon combo* comes from the weapon's melee style (fists: the standard style); unarmed peds
use their *fighting style* (a ped property; the player learns it in gyms).

**Commands.** A new command replaces the pending one only if its number is higher.

| # | Meaning |
|---|---|
| 0 | none: back to the fight stance |
| 1 | end the fight |
| 2 | block (held while re-sent) |
| 3, 4, 5, 6 | step forward, left, back, right (`ped/FightSH_FWD`, `FightSH_Left`, `FightSH_BWD`, `FightSH_Right`); 3 holds its last frame while re-sent |
| 7 | short step forward (`ped/FightShF`) (AI feint) |
| 8 | side step (`ped/FightSH_Left`, fades after 40 % of its length) (AI) |
| 9 | short step back (`ped/FightShB`) (AI) |
| 10 | step back (`ped/FightSH_BWD`, fades after 40 %) (AI) |
| 11 | attack with the weapon combo |
| 12 | attack with the ped's fighting style |
| 13, 14 | treated as attacks; no sender **[?]** |
| 15 | leave the fight to idle (blend 4.0) |
| 16 | leave into walk |
| 17 | leave into run (no sender **[?]**) |
| 18 | leave into the crouch idle when ducking, else idle |

**Per frame** (returns "finished"):

1. Finished: remove the stance; if it was visible, blend the ped's idle (8.0). Finish.
2. Idle timer: reset to 0 when the fight is in a combo and the task was commanded this frame;
   otherwise += time step ÷ 50 × 1000 ms (truncated).
3. Not commanded this frame: do nothing if no command is pending (or the "fight to idle" animation
   plays). *The fight freezes without a controller.*
4. No stance animation: if the last command was an "end/leave" command (1, 15, 16, 17), finish.
   Otherwise, if no attack plays: pick the stance combo (the weapon combo; fists use the fighting
   style; a combo without its own idle uses the standard style; an animation group not yet loaded
   is requested and the standard style is used meanwhile, and a pending attack becomes 11), blend
   its idle stance (4.0), set the ped's move state to "still".
5. No attack animation: the player ends the fight after the idle period with no command. With a
   pending command (or in a combo), start the next move: AI: the *random attack choice*; player:
   the *next combo move* (steps 3..6 blend the step animations from the stick).
6. An attack animation plays (and is fully in, blend > 0.9, not fading); t = animation time,
   dt = time advanced this frame:
   - *Hit frame* (hit time < t and t − dt < hit time): the swish sound; a pending attack is
     consumed; unless the move has no hit level, the strike point (with the ped's move speed ×
     time step added for the running attack) is tested (*hit test*).
   - Otherwise, *chain window* (t ≥ chain time) with an attack pending: moves 1, 2: start the
     next move (AI: the following move, no flag check); ground attack: the player may repeat it;
     running attack with the chainsaw (player): loop back to just before the hit time.
   - Steps: commands 8, 10 fade at 40 %; step forward fades when the command stops.
   - Block: held while command 2 arrives (the animation pauses at the block time); otherwise it
     fades (−4.0).
7. Facing: with a target, the wanted heading is toward it (the ped turns at its normal turn rate,
   [../peds/ped.md](../peds/ped.md)).

**Random attack choice (AI).** r = rand/32767. If r > 0.8 and attack 3 is allowed: attack 3
(if the combo has a "go easy" flag **[?]**, only when the target is not a ped, or not a wanted
player, or has health ≤ 20; otherwise skip straight to the attack 2 / attack 1 step). Else if a downed target is in reach and the ground
attack is allowed: ground attack. Else r > 0.5 and attack 2 allowed: attack 2; else attack 1.
(Fully allowed combo: 20 % / 30 % / 50 %.) For the gym styles the allowed moves are also limited
by the ped's learned moves **[D]**.

**Downed target in reach.** base = the combo's ground radius + the forward offset of level G
(0.7 with the shipped data). The target ped must be lying:
its spine bone lower than its position − 0.2 (otherwise it must be crouching, and then a smaller
box is used); not in the middle of falling. With d the offset target − attacker:
|d · target forward| < base + 0.4 (crouching: base) and |d · target right| < base + 0.2. For the
player without a target, the nearest-bearing downed ped within 60° of the facing is picked (a
living one beats a dead one).

**Hit test.** Against the 16 scanned peds, 16 scanned vehicles and (player only) objects within
5.0 m: a ped is hit if its collision is on (or it is dead or on a motorbike), the horizontal
distance from its bounding centre is < bound radius + move radius, and one of its animated
collision spheres is within sphere radius + move radius (3D). Cars are tested against their
collision model and damaged; objects are pushed and damaged. One swing can hit several. The hit
makes a noise event (loudness 55; a player's miss 40). Effects on a hit ped (block check, damage,
blood, reaction animation and fall) belong to [../weapons/damage.md](../weapons/damage.md); the
*block check*: the victim blocks (command 2, block pose held) and faces the attacker
(dot ≥ 0.3); armed attacks can only be blocked by an armed victim, the knife by any armed
victim, and the "tough guy" style's second attack cannot be blocked.

**Abort.** Leisurely: queues "end" (1); no. Urgent/immediate: no for an event of priority ≤ 31
or = 60; otherwise the animations go (immediate −1000), the idle blends in, yes.

### Use gun (1017), simple **[V]**

The gun engine: plays the weapon's fire animation, holds it at the aim pose, resumes it to shoot,
and asks the weapon to fire at the animation's fire time. Runs in the ped's secondary *attack*
slot, commanded every frame by gun control (1020) for AI peds and by the player's on-foot control
for the player. Parameters: target entity (may be none), aim position (none when x or y is 0),
first command, burst length, aim immediately.

**Commands** (a higher number replaces a pending lower one; cleared each frame except 6, 7, and 4
while firing):

| # | Meaning |
|---|---|
| 1 | aim (hold the aim pose) |
| 2 | fire: one shot per animation pass, repeated while 2 keeps coming |
| 3 | burst: as 2, with a shot counter loaded from the burst length |
| 4 | play the reload animation |
| 5 | pistol-whip strike |
| 6 | end now |
| 7 | end when the shot animation passes the weapon's breakout time |

**Weapon data** ([../formats/weapon-config.md](../formats/weapon-config.md)) at the ped's skill:
the weapon's animation group (slots: fire, crouch fire, reload, crouch reload), the animation
times A = loop start, B = loop end, C = fire time (crouch variants), breakout time, and flags.
D = C + (B − A)/2 is the second hand's fire time.

**Per frame:**

1. First frame: a weapon whose fire type is melee, or a thrown weapon: finish at once. Later: if
   the weapon (or skill) changed, abort urgently.
2. Without a command this frame: the move input is zeroed and a countdown (start 255, reset to 255
   when commanded) decrements; the task finishes on the uncommanded frame that finds it already at 0
   (the 256th). (Gun control shortens it to 2 or 10 when it stops.)
3. *Aim blocked* (the ped is marked as unable to aim **[D]** (two ped flags, standing/crouched), and
   not pistol-whipping): fade the animation, drop the arm IK, report "blocked" to gun control.
4. No animation: start the pending command's animation (below).
5. With an animation:
   - Firing states: the animation pauses at A while its blend is < 0.99 or the weapon reloads
     (otherwise it resumes). *Continuous-fire* weapons (flag) fire every frame the animation plays
     strictly between A and B while shots are allowed; others fire when the time crosses C, and
     twin-handed weapons (dual pistols, unless the ped is marked one-handed **[?]**) the left hand
     at D. Crossing B: with fire or burst still commanded (or shots left), jump back to A (paused
     while reloading); with aim commanded, jump to A and pause there.
   - *Firing* here only marks the hand as "due"; the shot itself is made after the animation step
     (*fire*, below).
   - Reload state: the reload animation fades when not commanded.
   - Pistol-whip: when the strike time of the pistol-whip combo passes, a one-off fight strike is
     delivered at the target (see 1016).
6. *Aim limit*: with arm aiming, the pose is dropped when the target is more than 115° to one side
   or 130° to the other (40° less each when the target ped is dead), or behind (aim vector ·
   forward < −0.8 for a dead target).
7. Arm IK and torso turn toward the target's chest bone (or the aim position) while aiming or
   firing; weight 0.5, blend in 250 ms (aim immediately: 1.0, 0 ms). A non-player says context 220
   every frame while it has a target.
8. Move animations while aiming (*gun move*): a move input (x, y in −1..1, eased by 0.07 × time
   step per frame) plays `ped/Gun_stand` (still, |x|+|y| < 0.1) or `ped/GunMove_FWD` / `_BWD` /
   `_L` / `_R`. Gang members and cops with arm-aim weapons stand in `ped/gang_gunstand`.

**Fire.** For each due hand: the muzzle start is the hand bone with the weapon's fire offset
(+0.15 m up), or the ped's position + 0.7 m up for peds without hand positions **[D]**; the weapon's
fire function is called with the target entity and aim position
([../weapons/firing.md](../weapons/firing.md): spread and damage live there; this task adds no
randomness). A muzzle flash follows.

**Starting animations.** Aim: needs no move input (or a weapon that may move while firing).
Fire/burst: the weapon's fire animation (crouch fire when crouched and the weapon has one), blend
8.0. Reload: the reload animation (twice for twin-handed weapons), blend 8.0. Pistol whip:
`pistlwhp/GUN_BUTT` (crouched: `GUN_BUTT_crouch`). End: the gun animations are removed and the
ped returns to idle (or `ped/Gun_2_Idle`).

**Pistol-whip check** (used by gun control and the player): a target (or scanned ped) alive (a
ped with a certain ped flag **[?]** only while it is getting up (205)), its
neck between the shooter's feet and 1.5 m above, in front, horizontally closer than 1.0 m and
within 30° (|side| / forward < 0.5773): fire (3) becomes pistol whip (5).

**Abort.** Leisurely: queues "end" (6); no. Urgent/immediate: removes the animations (immediate:
idle blended in at 1000), yes.

### Throw projectile (1018), simple **[V]**

Throws the current thrown weapon (grenade, molotov, satchel...). Parameters: target entity,
target position.

1. Not a thrown weapon: finish.
2. Phase 1: the `grenade` group's throw start animation (blend 16.0); its end starts phase 2.
3. Phase 2: underarm throw when the target is near (squared distance ≤ 100, i.e. 10 m) and (the
   player released the button, or the weapon is 39 **[?]**), otherwise overarm; blend 1000. The
   throw happens on the frame the animation passes the weapon's release time; the projectile
   starts at the weapon's fire offset from the right hand and flies at the target position
   ([../weapons/projectiles.md](../weapons/projectiles.md)). For the player the throw strength comes
   from the time the button was held (capped at 533 ms).
4. Ends when the phase 2 animation ends; a damage event with a hit reaction ends it at once.
5. Abort: always yes (immediate: blend −1000).

### Fighting control (1019), simple **[V]**

The AI driver of fight (1016). Parameters: target (ped or vehicle), angle, range (both unused:
the range comes from the fight data every frame).

**Skill**: the ped's *shooting rate* stat (0..100, default 40, settable by scripts); for
ambient non-cop peds with the default 40 the ped-stat value is used.

1. No target: finish.
2. The attack slot is empty: create fight (1016: target, 0, 60000) and command nothing. Holds
   another task: abort it urgently. Holds the fight:
   - *Attack due* (the attack time has passed): command 11, or 12 when the ped has a non-standard
     fighting style and no weapon.
   - Else, a ped target, not blocking, and random 0..100 < 2 × skill / 40 (per frame): block for a
     random 500..1999 ms (command 2).
   - Else while blocking: block time −= frame time; command 2.
3. Range = the fight's combo range.
4. When an attack was just commanded (or none is planned): next attack time = now + 2000 ×
   (rand01 + 0.25) / (0.3 + 0.7 × m × skill / 40) ms, truncated, where m is a multiplier of the
   task that is always 1.0 (skill 40: 500..2500 ms).
5. While the fight is not in an attack (stance or stepping), a *move command* replaces the command
   if it is ≥ 0:
   - bearing = heading to the target − the ped's heading (−π..π). |bearing| > 15° (0.2618):
     command 0 and the next attack time is pushed later by this frame's time.
   - Ped target, x = distance − range, *rare* = (rand & 15) = 0: x > 0.1: step forward (3);
     −0.1 < x ≤ 0.1: rare: short step forward (7), else none; x ≤ −0.1: distance < 0.8: rare: short
     step back (9), else none; otherwise 1/64: side step (8), else 1/64: step back (10), else none.
   - Vehicle target: farther than 0.7 m from the facing side of its outline: step forward.
   - Other target: x > 0.3: step forward.
6. Send the command. Never finishes while the target exists.

So the AI attacks only when facing the target within 15° and within range + 0.1 m.

Abort: leisurely: no. Immediate: yes (the fight in the attack slot is left running). Urgent with an
event: no for priority < 22, for ped collision events (2, 3, 4), and for a building / vehicle /
object collision (1, 5, 6) whose normal does not oppose the direction to the target by at least
45°; otherwise the fight's answer (yes when there is no fight).

### Gun control (1020), simple **[V]**

The AI driver of use gun (1017), used as the attack sub-task of the armed tasks (1002, 1005) and
others. Parameters: target entity, aim position, a move target (unused), *firing pattern*, burst
length, duration (ms, −1 = unlimited). Set after creation: aim immediately; attack interval
multiplier (1.0).

| Pattern | Meaning |
|---|---|
| 0 | aim only |
| 1 | fire once, then end |
| 2 | fire once, then keep aiming |
| 3 | timed bursts |
| 4 | fire until the weapon reloads, then end |
| 5 | fire continuously |
| 6 | end |

**Per frame:**

1. Finished: clamp use gun's countdown to ≤ 4 and finish.
2. The ped's move state is "still".
3. No task in the attack slot: create use gun (target, position, aim, burst length, aim
   immediately). Another task there: abort it urgently. Changed parameters: reset use gun.
4. Gang members (types 7..15), and cops standing still with an arm-aim weapon, stand in
   `ped/gang_gunstand` (4.0).
5. Command: weapon reloading (with a reload animation): reload. Else by pattern: 0: aim. 1, 2:
   fire when the next-shot time is 0, else aim (1 then ends). 3: *burst rule*. 4: fire; once use gun
   is reloading: end. 5: fire. 6: end.
6. *Burst rule*: when now ≥ the next-burst time: burst; burst length = clip size, or, if the clip
   holds more than 1 and the shooting rate < 100, n = ⌊rate × 4 / 30⌋ capped at the clip. Two
   random values r1, r2 in {0, 1} are drawn: if n − r1 ≥ 1 the burst is n − r2, otherwise 1. So
   for n ≥ 2 the burst is n or n − 1, and for n = 1 it can be 0 **(original bug)**. Between bursts:
   aim.
7. Duration −= time step ÷ 50 × 1000 (truncated, ≥ 0). When it reaches 0, or after "fire once":
   finish once use gun has fired (and is not mid-burst), or tell it to end.
8. After a burst starts, the next-burst time = now + base × (0.75 + 0.5 × rand01) ÷ (rate × multiplier
   ÷ 25) (truncated), base 2000 ms (4000 for projectile-type weapons) (rate 40: ≈ 940..1560 ms).
   A shooting rate of 0 divides by zero **(original bug)**; an implementer treats it as "never".
9. Burst with the pistol-whip check true: pistol whip. Aim blocked: aim and *retreat*.
10. The ped faces the target (or position).
11. *Back-pedal*: unless the ped must stay in place: when closer than √6 m (squared < 6.0) (and not
    mid-burst with a weapon that cannot move while firing), or retreating: move input "backward"
    (`GunMove_BWD`).
12. A target beyond the weapon range (squared), unless the ped ignores weapon range (1033): duration
    0 (the task ends).

Abort: urgent with an event of priority < 22 or a collision event (1..6): no; otherwise yes, and
use gun's countdown is set to 2 (urgent) or 10.

### Throw control (1021), simple **[V]**

Drives throw projectile (1018) in the attack slot. Parameters: target, optional position. Each
frame: move state "still"; another task in the slot: abort it urgently; no task and a throw was
started: finish; otherwise create throw projectile; turn the ped to the target; when the throw is
done: finish. Abort: passed to the throw task (yes if none).

### Gang drive-by (1022), simple **[V]** (firing geometry, arm IK **[D]**)

Shooting from a vehicle. Parameters: target (entity or position), abort range, frequency (%),
style, seat side. Created by the police tasks (the criminal's passengers: 70.0 m, 70, style 8) and
by route driving (100.0 m, 100).

- Animation group: quad: `quad_dbz`; bike: `cop_dbz` for a cop rider driving, else `bike_dbz`;
  car: the drive-by group, side by seat. Blend 4.0. Of each animation, 0.2667 is the hold point,
  0.4333 the repeat point, 0.3 the fire point (fractions of its length).
- Commands: 0 none, 1 aim, 2 single shot, 3 burst, 6 stop softly, 7 finish.
- Fires when the animation passes the fire point while a shot or burst is commanded. Burst count:
  random 2..clip size; first: random 1..half the clip.
- Gap between attacks: random 200..(100 − frequency) × 100 ms. The player follows the fire button.
- Line of sight from the ped (+0.5 m up) to the target, ignoring the target, re-tested every
  1750 + random 0..499 ms. Shoots only when the weapon range is greater than the distance and the
  aim angle (relative to the vehicle heading) falls in the animation's window.
- Ends: abort range reached and then exceeded; target dead; not a gun; vehicle does not allow
  leaning out; not in a vehicle; health < 1.
- Abort: leisurely: soft stop, no. Urgent/immediate: no only for a damage event (9) without a hit
  reaction; otherwise yes.

### Stealth kill (1027), simple **[V]**

The knife kill from behind, for both peds. Parameters: role (attacker or victim), the other ped,
animation group.

- Attacker (created by the player's melee control): plays `KILL_Knife_Player` (8.0); each frame
  faces the victim and slides to 1.0 m from it (if |distance − 1| > 0.02, moves by at most
  0.05 × time step); ends when the animation ends.
- Victim (created by the event handler when the attacker's task is 1027): ped state "dying",
  plays `KILL_Knife_Ped_Damage` (8.0) turned away from the attacker, then `KILL_Knife_Ped_Die`
  (8.0) and takes lethal damage (5555.55, the attacker's weapon, torso); ends when the death
  animation ends; if the animation group is not loaded, gives up after 10000 ms.
- Abort: immediate yes; urgent: yes only for the victim during the death animation and a damage
  event from the attacker; otherwise no.

### Kill ped on foot, stealth (1028), complex **[V]**

Kill ped on foot (1000) with a search when the target is lost. First: say context 205, then as
1000. Each frame: the target is *visible* when a line of sight from the eye (+0.75 m, −1.0 m when
ducking) is clear and the target is inside the ped's view cone **[?]** (a cone value set at run
time). While visible the last known position is stored. Lost for more than 5000 ms: say context 206;
with a known position: investigate disturbance (935) there; without: a sequence of stand still
1000 ms, an animation, and scratch head. Visible again during the search: start again. Next: after
the search, if visible: start again; else end.

### Road rage (1031), complex **[V]** (control tail **[D]**)

A driver attacks another driver. Parameter: the target. First: end if no target, the ped is not
in a vehicle, or the target is a cop. Gang members get a pistol (22, 2000 rounds); others with
chance ½ a melee weapon (random 0..100: ≤ 33: weapon 5, > 66: weapon 6, else 2). The target on
foot: kill ped on foot (1000); in a vehicle: leave car (704), achieve heading toward the target,
shake fist, seek (907) its vehicle (20000 ms, 1000 ms, radius + 1.0), then destroy car (1003) if
the ped has a weapon, else kill ped on foot. While killing on foot, if the target drives off and is
more than 20 m away, the ped gets back in its car (701); after that it drives on (mission 1, speed
10) and the task ends.

### Kill ped from boat (1032), complex **[V]**

A cop in a boat: marks the ped to stay in place and stands still (203). For a cop targeting the
player: when the player is wanted, kill ped on foot (1000); while attacking, the cop shouts
(contexts 52/173 for a player in a boat **[?]**, 52/175 for a swimming player); wanted level 0: back
to standing still.

### Set ignore weapon range flag (1033), simple **[V]**

Sets or clears the ped's "ignore weapon range" mark (used by gun control, 1020) and finishes at
once. Abort: no.

### Seek cover until target dead (1034), complex **[V]** (cover ped **[D]**)

Parameters: a ped group or one ped. *Target*: the group's leader if alive, else the first living
member; or the given ped if alive. *Cover ped*: the nearest living member of the ped's own group
that holds a gun. First: both found: a sequence of seek (907) the cover ped (radius 1.5), achieve
heading toward the target, stand still 2000 ms; else end. Each frame: target dead: find another;
none: stand still forever. Cover ped dead: find another and rebuild.

### Arrest ped (1100), simple **[V]**

The cop's half of an arrest. Parameter: the ped to arrest.

- First frame: if the cop holds a melee weapon (or no weapon), it is given a pistol (weapon 22)
  with 10 rounds and equips it. It plays `ped/ARRESTgun` (blend 4.0). If the arrested ped is the
  player, the cop says context 13. The arrested ped is put in the "arrested" ped state **[?]**
  (state value 63) and marked *being arrested*; the cop is put in the "arresting" state (49). If
  the cop is a police ped and the arrested ped is a player, the cop is recorded as the player's
  arresting cop (when none is recorded yet).
- Every later frame: the cop turns (heading and aim) toward one bone of the arrested ped **[?]**
  (bone 3, identity not proven) and looks at it.
- It never finishes by itself.
- Abort: immediate: yes (the animation blends out at rate −1000). Otherwise yes only for a damage
  event (9) that has its response set: the arrested ped goes back to its normal state (or the
  in-vehicle state when in a vehicle) and loses the *being arrested* mark. Otherwise no.

### Arrest ped (1101), complex **[V]**

How a cop gets hold of a ped to arrest. Parameter: the target. Sub-tasks it uses:

| Name used below | Sub-task and arguments |
|---|---|
| chase on foot | kill ped on foot (1000): the target, no time limit, flag "arrest" |
| seek | seek entity (907) of the target: 50000 ms, retarget every 1000 ms, radius 3.0 (4.0 if the target is already *being arrested*), 2.0, 2.0 |
| drag out | drag ped from car (703), 100000 ms |
| open driver door / open passenger door | (722) / (728) on the target's vehicle |
| wait out | wait until ped is out of car (829) |
| arrest | arrest ped (1100) |
| destroy car | destroy car (1003) on the target's vehicle |

*Near* means: height difference ≤ 2.0 and horizontal distance ≤ 3.0 (squared ≤ 9.0).
*Arm for the car* means: if the cop holds a melee weapon, equip the shotgun (25) if it has one,
otherwise a pistol (22) (given with 10 rounds if missing).

1. First sub-task: no target: none. Target on foot: chase on foot. Target in a vehicle: bike or
   quad-like vehicle **[D]** (vehicle type 9 or sub-type 2): drag out; vehicle sub-type 5 **[?]**:
   arm for the car, destroy car; vehicle upside down or on its side: destroy car; otherwise open
   driver door.
2. Each frame: target gone or health ≤ 0: end. If the target is *being arrested* and the
   sub-task is neither arrest nor seek: seek. Otherwise by sub-task:
   - open driver door: if the target is leaving its car and is within 5 m (3D, squared < 25):
     wait out. If it is not leaving: on foot: chase on foot; in a vehicle: keep the driver door if
     it is usable, else switch to the passenger door if that is usable.
   - open passenger door: the same with the doors swapped; if neither door is usable: arm for
     the car, destroy car.
   - drag out, destroy car: if the target has left the vehicle: chase on foot.
   - chase on foot: if the target is falling over (its fall-and-get-up task (208) is in the fall
     phase): near: set the target's time on the ground to 100000 ms and arrest; otherwise seek.
     If the target is in a vehicle: car of vehicle type 5 or sub-types 3, 4: arm for the car,
     destroy car. Otherwise, if the cop holds a melee weapon and is not one of the 2 closest
     pursuing cops: keep chasing. Otherwise (unless this is a car the cop already failed to open,
     or the target is leaving it): bike/sub-type 2: drag out; not upside down or on its side: open
     driver door; else destroy car.
   - If the target is the player and exactly one cop is in the player's pursuit, the cop says
     context 199 (every frame this holds).
   A new choice replaces the sub-task only if the sub-task agrees to an urgent abort.
3. Next sub-task, by the finished one (if the target is *being arrested* and the sub-task was not
   arrest: a seek that reached the target gives arrest, otherwise seek):
   - seek: target falling and reached: near: arrest (time on ground 100000 ms); otherwise chase
     on foot.
   - drag out: target falling and near: arrest; otherwise chase on foot.
   - open a door: if the door could not be opened because the car is locked against the cop,
     remember that car. Target not alive: arrest. Target still in the vehicle and not leaving it:
     arrest; otherwise chase on foot.
   - wait out: chase on foot.
   - chase on foot: target health ≤ 0: arrest; falling and near: arrest; falling: seek. If the
     arresting ped is not a cop, the target is the player and at least one cop is pursuing him:
     end. Otherwise chase on foot again.
   - destroy car, arrest: end.
4. Abort requests are passed to the sub-task.

### Police pursuit (1103), complex **[V]**

A cop joins the pursuit of a wanted player. Pursuit membership and the number of pursuing cops are
owned by the wanted system ([wanted.md](wanted.md)).

1. First sub-task: pick the nearest player ped (3D). A player in a vehicle is a candidate only if
   (vehicle speed)² × (distance)² < 16.0. The wanted state must accept the cop as a pursuer; if it
   does: arrest ped (1101) on that player; otherwise the task ends at once.
2. Each frame:
   1. The cop leaves the pursuit if its health is ≤ 0. If the player is in a zone where the
      police stand down **[?]** (a zone attribute) and the cop is marked as able to stand down
      **[?]**, it stands down and leaves the pursuit; when the player leaves that zone, or the
      wanted level drops to 0 while standing down, the stand-down ends and the cop leaves the
      pursuit. Then the wanted system removes excess pursuers.
   2. If the cop is still a pursuer: keep the sub-task.
   3. Otherwise: if it stood down and is not yet marked as having been armed with the pistol,
      equip a pistol (22), mark it, and arrest (1101). If the sub-task is an arrest: in a vehicle:
      end. On foot with a vehicle: wanted level 0: the cop wants its car back (it adds a "vehicle
      to steal" event (28) about its own car to itself and plays `ped/XPRESSscratch` (scratch
      head (421), blend 4.0)); otherwise within 5 m (squared < 25) of its car: seek (907) the car
      (50000 ms, 1000 ms, radius = the car model's bounding radius + 1.0, 2.0, 2.0); farther:
      stand still (203). On foot without a vehicle: stand still.
   4. *Weapon choice*, whenever the sub-task or the new choice is an arrest, by the player's wanted
      level L: L ≥ 2 and the cop holds no weapon: equip the shotgun (25) if owned, else a pistol
      (22). L = 1 (and the cop is not arresting, and the player is not standing on an entity
      **[D]**): if the cop owns weapon 3 (nightstick) and the player's current weapon is not a
      gun (fire type neither instant-hit nor projectile **[D]**), equip weapon 3; otherwise the
      shotgun or pistol as for L ≥ 2. L = 0: no change.
3. The task ends when its sub-task ends. Abort requests are passed to the sub-task. When the task
   is destroyed, the cop leaves the pursuit.

### Be cop (1104), complex **[V]**

A cop patrol on foot: it behaves exactly like the cop wander task (see
[tasks-movement.md](tasks-movement.md)) and only reports a different type ID. Parameters: move
state, start direction, and an owned "go to point and stand still" task that the wander uses.
Created with (walk, direction 0) by one effects-related caller **[D]**.

### Kill criminal (1105), complex **[V]** (next sub-task **[D]**)

A cop (on foot or in a car, with its partner) goes after an ambient criminal. Parameters: the
criminal and a "randomize" flag. *Criminal valid:* not the player, not a cop, not of ped types
18, 19 or ≥ 24, and not created by a mission script.

1. First sub-task: none (the cop declines) if the criminal is invalid, the player is wanted
   (level ≠ 0), ambient crime is switched off **[?]** (a global "cops chase criminals" switch), the
   ped is not a cop, or the player is in the criminal's vehicle. With "randomize" (and the
   criminal not marked as always chased **[?]**), only a criminal in a vehicle marked as a
   criminal's vehicle **[?]** is chased, and only with chance 1 in 3 (random 0..2 = 0). The
   criminal is added to the cop's targets.
   - Roles: a driving cop is the *driver*; it takes the first cop passenger as partner, and the
     partner gets a "hate" event (36) whose response is kill criminal (1105). A passenger cop takes
     the cop driver as partner; with no driver it becomes the driver and first leaves the car
     (704). If the partner driver does not already run kill criminal on the same criminal, the
     partner gets the hate event and this ped declines.
   - Chase: criminal in a vehicle: the driver gets a car chase (724) and a passenger car drive
     (709); criminal on foot: kill ped on foot (1000) and the cop equips a pistol (22). A cop on
     foot is the driver if it has no live partner and chases on foot.
   - *Car chase (724)*: criminal on foot (or without vehicle): car mission 55, driving style 2,
     speed 20.0; criminal in a vehicle: mission 53 when the cop is on a bike, else 18, style 2,
     speed = the criminal car's cruise speed + 10.0.
   - The criminal is armed: on foot, with chance ½ (low random bit) it gets a pistol with 1000
     rounds and a hate event (response 1000) against the cop. In a marked criminal's vehicle with
     passengers, the criminal and all passengers get pistols (1000 rounds) and the passengers are
     added as targets; without passengers chance ½ for the criminal.
   - The cop is kept alive in the world: its removal distance is scaled by 0.3 and it is marked
     needed for 300000 ms; its car gets the maximum extended removal range.
2. Each frame:
   1. End if: the criminal is invalid; the player is wanted, the wanted state lets this cop join
      the pursuit and the sub-task agrees to an urgent abort; ambient crime is off; the cop's
      health is ≤ 0.
   2. A passenger without a live partner becomes the driver (and leaves the car if in it).
   3. Criminal gone or dead: unless the cop is chasing on foot, entering a car, or could take over
      another target: a cop with a vehicle who is on foot (and did not deliberately leave it)
      re-enters it (driver 701 / passenger 700 by role); in the car: keep driving if the partner is
      alive and on foot, otherwise end. Without a vehicle: end.
   4. Passenger role: chase on foot; but if the partner is in (or entering) the vehicle: on foot,
      enter as passenger; in the vehicle: drive-by (1022) when within 60.0 m of the criminal,
      otherwise car drive (709).
   5. Driver role, criminal on foot: in the vehicle: farther than 15 m (squared > 225): car chase
      (only when the partner is out); within 15 m: kill ped on foot when the car mission is not
      54/55 or the distance is < √5 m (bike) / 4 m (squared < 16). On foot (and not deliberately
      out of the car): if the criminal is farther than 25 m (squared > 625) or the car farther
      than √250 m (squared > 250) **[D]**: take over the nearest other target and chase on foot;
      otherwise enter as driver. (The function also compares a speed with 0.2 and a squared distance
      with 400.0 (20 m) on one path whose role was not settled **[?]**.)
   6. Driver role, criminal in a vehicle: in the vehicle, during car chase or drive-by: a 3.0 s
      "time to get out" counter drops by time step ÷ 50 per frame while the criminal's car speed is
      < 0.12 (6 m/s), and is reset to 1.0 otherwise; when it reaches 0 and the criminal is not
      already hating, and the two cars are within 15 m: kill ped on foot and take over the nearest
      other target. During car drive: car chase when the partner is out. On foot: criminal's car
      slower than 0.2 (10 m/s) and the cop (or its partner on foot) within 6 m (squared < 36) of
      the criminal: provoke; faster: re-enter the car.
   7. *Provoke*: the criminal gets a hate event (36) whose response is leave car (704) when its
      vehicle health is < 250.0, otherwise response 1030 **[?]** (no task has that ID); the same
      event goes to the other occupants.
   8. On a bike: during a car chase within 60.0 m: drive-by (1022) and the bike's mission
      becomes 53 (or 55 on foot) as in the car chase.
   9. If the criminal's vehicle has passengers and is within 60.0 m, each passenger without a
      drive-by gets gang drive-by (1022: at the cop, 70.0 m, 70, 8) in a secondary slot.
   10. A new choice replaces the sub-task only if it agrees to an urgent abort and has another
       type. Kill ped on foot and drive-by also equip a pistol.
3. Next sub-task, by the finished one **[D]**: leave car: re-enter as driver if the cop has a car
   and either has given up, the criminal is gone, dead, in a vehicle or > 25 m away; otherwise
   kill ped on foot. Enter as passenger: in the car: car drive; otherwise mark "left the car" and
   chase on foot (or end). Enter as driver: chase by car or on foot as in step 1; criminal dead:
   take the nearest other target, or end/drive. Kill ped on foot: chase the next target; none: back
   to the car with the "given up" mark, or end without a car. Drive-by: become passenger, car drive.
4. Abort: events damage (9), hate (36), vehicle damaged by weapon (41), vehicle damaged by
   collision (73), gun aimed at (31) and gun shot (15) are refused. If such an event (damage or
   weapon damage to the vehicle) comes from another ordinary ped that can be a criminal, and the
   current criminal is absent or within 25 m, the cop switches to that ped. Other events and
   requests without an event go to the sub-task.
5. *Nearest other target:* among the cop's 5 target slots, the live one nearest to the cop. When
   the task is destroyed the cop's removal settings are restored and its car resumes normal
   cruising (style 2, mission 1, cruise speed 10).

The task never times out.

### Cop in car (1106), complex **[V]**

A cop (driver or passenger) in a police vehicle chasing a suspect (in practice the player).
Parameters: vehicle, partner, suspect, whether this cop drives. Created by the police bike AI for
both riders **[D]**. *Wander* below means: start a 3000 ms hold timer and wander as a cop (912:
walk, random direction 0..7).

1. First sub-task: car drive (709). A cop without a partner becomes the driver.
2. Each frame: suspect gone or dead (state 55 **[D]**): end (after an urgent abort is accepted).
   A car without a driver has its mission cleared. A passenger whose partner is gone becomes the
   driver. By sub-task:
   - wander: when the hold timer runs out: police pursuit (1103).
   - car drive, driver: on first use a wait timer is set to 3000 + random 0..1999 ms (while the
     pursuit is still wanted) or 250 + random 0..1249 ms. If the suspect is in another vehicle and
     moves (squared speed × time step × 50 > 1.0) or is farther than 10 m (squared > 100): car
     chase (724). When the wait runs out: next sub-task (leave the car).
   - car chase: if the suspect got into or out of a vehicle, rebuild the chase; when marked to
     stop: car drive.
   - police pursuit (driver, suspect in another vehicle that moves or is > 10 m away, own car
     intact (health > 0, not burning, not upside down or on its side) and within 4 m of the cop):
     enter the car as driver (701).
3. Next sub-task: car drive: the car's mission is cleared, leave car (704). Enter car: in the
   vehicle: car chase; otherwise police pursuit. Leave car: police pursuit. Car chase: car drive.
   Police pursuit: wanted level 0: end; target being arrested: end; otherwise in the vehicle: car
   drive; on foot within 4 m of the car (and driver, and the suspect in another vehicle): enter as
   driver; otherwise wander.
4. *Car chase (724)* arguments: target = the suspect's vehicle (or the suspect). For the player the
   mission and speed come from the wanted level ([wanted.md](wanted.md)); for another suspect:
   mission 2 or 4 (chance ½ each) when in a vehicle, else 55, and speed = the car's handling
   maximum velocity × 60.0 × 0.9.
5. Abort: no sub-task: yes; otherwise passed to the sub-task. If accepted for a damage event while
   the cop drives, the car is stopped (mission and cruise speed 0).

## Interactions

- **Events** ([events.md](events.md)): most tasks of this page are event responses (damage, death,
  on fire, gun aimed at, dead ped, fire nearby, threats, hate). Die (212), drown in car (216) and
  dead (218) send or are created by the death event (10); dead (218) adds the "dead ped" event (11);
  give CPR (102) sends "revived" (18); kill ped on foot (1000) adds "area codes" (67); kill criminal
  (1105) sends "hate" (36) with a response task; police pursuit (1103) adds "vehicle to steal" (28).
- **Weapons**: the shot itself, spread, damage, projectiles and fire belong to
  [../weapons/firing.md](../weapons/firing.md), [../weapons/damage.md](../weapons/damage.md),
  [../weapons/projectiles.md](../weapons/projectiles.md) and [../weapons/fire.md](../weapons/fire.md).
  The tasks here call into them at the times stated (use gun: the fire time of the animation; fight:
  the hit time of the move; throw: the release time).
- **Wanted level and pursuit** ([wanted.md](wanted.md)): police tasks read the wanted level, the
  "everybody back off" flag, the road-block counter, and ask to join or leave the pursuit.
- **Groups** ([groups.md](groups.md)): group membership decides speech, leader firing line checks
  (1002) and targets (1015, 1034).
- **Peds** ([../peds/ped.md](../peds/ped.md), [../peds/animation.md](../peds/animation.md)): ped
  states (die 54, dead 55, arrested, arresting), stats (shooting rate, fighting style, turn rate),
  IK, cover points, animations.
- **Other task families**: movement tasks (seek entity 907, go to point 900/903, achieve heading 902,
  wander 912, flee 911, fall 208/277), vehicle tasks (enter/leave car 700-705, drag out 703, car drive
  709/710/711/719/724), and others are described on the other catalogue pages.

## Fidelity notes

- **Secondary attack slot.** Fight (1016), use gun (1017) and throw projectile (1018) live in the
  ped's secondary attack slot and do nothing useful without a controller sending a command every
  frame. The controllers (1019, 1020, 1021, and the player's on-foot control) are simple tasks in a
  primary slot that create and feed them. A command replaces a pending one only if its number is
  higher, so attacks win over steps and aiming.
- **Abort then replace.** Most complex tasks here ask their sub-task to abort (urgent) themselves
  before returning a replacement, and keep the current sub-task when it refuses.
- **Returning no sub-task from control** ends the task in 1000, 1001, 1002, 1101, 1103, 1105 and
  1106 (target dead, gone, or declined).
- **Tasks that never finish.** Die (212), dead (218) and arrest ped (1100) never report "finished";
  they end only by being replaced or aborted.
- **Speed thresholds.** The vehicle "moves" threshold in 1000 is 0.1 (not 0.12); fighting control's
  step thresholds are ±0.1 m and the skill divisor is 40.
- **Per-frame random rolls.** The block chance (1019), the feint/step rolls (1019) and the duck
  rolls (1002) are evaluated every frame, so their real rate depends on the frame rate. Reproduce
  them per frame.
- **The C-library random source** ("rand") and the game's range random are different sources
  ([../core/random.md](../core/random.md)); this page says which one each roll uses.
- **Original bugs** to keep: medic "pick next accident" on a non-walk sub-task (100); extinguish
  fires acting on no fire (604); be hit while moving's missing animation reference (1009, dead code);
  the melee data hit level read from one character (1016); kill criminal's hate event sent even when
  the vehicle health is ≥ 250 with the non-existent response 1030 (1105).

## Open questions

- Names of the speech contexts quoted by number (audio pages).
- Ped flags quoted by role only: "must stay in place" (two kinds), "gloat after kill", "stays in
  vehicle when dead", "unreachable" accident victims, "not to be dragged out", the cower permission
  ped-stat flag; which script commands set them.
- The zone attribute "police not allowed" and the player option read by the weapon gift (1000)
  and police stand-down (1103).
- Who sets the *shot by player*, *restart*, *stand-down resume* marks of 1000 (no writer found in
  the task itself).
- The cover system (cover points, usage kinds) used by 1002 is not described on any page yet.
- Duck (415): the formula used when a running duck with a shots-whizzing counter is re-triggered.
- Kill criminal (1105): the role of the 0.2 speed / 20 m check; the "next sub-task" table is
  only spot-checked.
- Stealth (1028): the view cone value set at run time.
- Creators of duck while shots whizzing (311) were not searched.
- Vehicle sub-types 2 and 5 in arrest ped (1101) and the "ordinary car class" in die in car (215).
