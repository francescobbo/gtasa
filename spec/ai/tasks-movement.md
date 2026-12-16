# Ped tasks: movement and body states

## Purpose

This page is the catalogue of the tasks that move a ped on foot and keep its body in a basic state:
standing, sitting, falling, getting up, jumping, climbing, swimming, flying a jet pack, walking to a
point, following a route, seeking or fleeing an entity, wandering the pedestrian paths, and the small
detours peds make round cars, objects, fire and each other. Every pedestrian in the game spends most
of its life in these tasks; wander (912) and go to point (900) alone drive almost all ambient walking.
The task framework itself (simple and complex tasks, sub-tasks, abort urgencies, task slots) is on
[tasks.md](tasks.md); the table of all task type numbers is there too.

## Concepts

- **Move state.** A ped has a move state that says how fast it wants to move on foot. The tasks
  on this page set it; the ped's animation code turns it into the walk-cycle animations of the
  ped's animation group (see [peds/animation.md](../peds/animation.md)).

  | Value | Move state | Walk-cycle animation (ID in every ped animation group) | Speed value used by tasks |
  |---|---|---|---|
  | 0 | none | – | 0 |
  | 1 | still | `idle_stance` (3) | 0 |
  | 2, 3 | turning left / right | – | 0 |
  | 4 | walk | walk (0, `Walk_civi` in `default`) | 1 |
  | 5 | jog **[?]** (no task on this page sets it) | – | 0 |
  | 6 | run | run (1, `run_civi`) | 2 |
  | 7 | sprint | sprint (2, `sprint_panic`) | 3 |

  The "speed value" is the move ratio that go to point fine (926) blends with (walk 1, run 2,
  sprint 3; everything else 0). Tasks that take a move state as a parameter store it and copy it to
  the ped every frame while they move it. **[V]** (speed table) / **[D]** (value names, from the
  animations each value selects).
- **Animation IDs.** Ped animations are named by (animation group, ID). IDs 0–5 have the same
  meaning in every ped group (walk, run, sprint, idle, `roadcross`, `walk_start`); the names per
  group are in [formats/anim-config.md](../formats/anim-config.md). This page gives the name in the
  `default` group.
- **Heading.** A ped has a current heading and a **wanted heading**, in radians, with the heading
  convention of [core/conventions.md](../core/conventions.md) (0 = +Y, counter-clockwise). Movement
  tasks set the wanted heading; the ped turns towards it at its own turn rate
  ([peds/ped.md](../peds/ped.md)). "Heading of a vector" means the heading between two points of
  [core/math.md](../core/math.md), then limited to −π…π.
- **Arrival radius.** Go-to tasks finish when the ped is within a radius of the target, measured in
  the horizontal plane (2D) unless stated otherwise.
- **Look ahead.** While walking to a point, a ped turns its head (an IK look-at in the secondary IK
  slot) towards a point 2 m beyond its target; several tasks share these rules (see *Looking past
  the target* below).
- **Stuck counter.** Every frame the ped's intelligence counts how long a walking ped has been
  blocked: see *Stuck counter* below. Several tasks give up or scratch their head when it passes 30.
- **Path node point for wandering.** A pedestrian path node's position moved sideways by the ped's
  personal lane offset: see *Wander node point* below.
- **Compass octant.** Wandering uses 8 directions: 0 north (+y), 1 north-east, 2 east (+x), 3
  south-east, 4 south, 5 south-west, 6 west, 7 north-west.
- **Ped flags used here.** Runtime ped flags are named by their role ([core/entities.md](../core/entities.md)
  owns the entity flags; the ped flags are on [peds/ped.md](../peds/ped.md)): *in a vehicle*,
  *standing* (ground contact), *ducking*, *airborne* (set while an in-air or swim task runs),
  *in-water event* (set by the buoyancy code with the in-water event 66), *jump in progress* and
  *hit head* (the two "jump flags"), *ignore height on go-to*, *jet pack*, *cannot get up*,
  *stay in same place*, *kinda stay in same place*, *put at attractor*. Flags whose role is not
  known are called *U1*–*U6* on this page **[?]**.
- **Time step.** *t* is the frame's time step in 1/50 s units ([core/timer.md](../core/timer.md));
  speeds "per *t*" are metres per 1/50 s step.

## Behaviour

Entries are in task type order. "Abort" lines use the urgencies of [tasks.md](tasks.md); a complex
task that is not said otherwise passes abort requests to its sub-task.

### Player on foot (0)

Simple task. Top-level order and the key constants **[V]**; the inner details of the helper steps are marked per step (**[V]** or **[D]**).

The task runs as the player's default (bottom) task. It never finishes by itself: its per-frame function always answers "not finished". It reads the player's pad every frame and drives movement, fighting, aiming, shooting and idle animations. It does NOT enter vehicles, swim, climb or fall; those are other tasks or events that take over the primary slot (this task is then aborted, or simply not run). It does not start those tasks except the jump (step 4c).

Parameters: none. Creation stores the frame counter of its creation ("last frame it ran"), looks up the animation block `playidles` (used by the idle animations) and clears two internal values (a fight timer, in ms, and a "looking at" entity).

**Per-frame order [V]**

1. No pad for this ped (it is not a player-controlled ped): only the "last frame it ran" counter is updated; nothing else happens.
2. Remember "fast" = the ped's move state *from the previous frame* is walk (4) or faster. Special case: if the held weapon is the chainsaw (weapon type 9) and the running fight task is in its attack-move number 4, "fast" is also true **[D for the meaning of move 4]**.
3. Set the ped's move state to still (1). (Step 4 raises it again: sprint/run.)
4. Choose ONE movement controller (first match wins):
   a. ped flag "ducked" (crouch) is set: **crouch control**;
   b. a fight task exists (secondary attack slot) and not "fast": **fight control**;
   c. a use-gun task exists, it has weapon info, and that weapon's flag bit 1 is clear: **gun control** (aim movement);
   d. otherwise: **free movement** (the normal camera-relative walk/run/sprint/jump/duck control).
5. Always afterwards: **weapon handling** (which weapon task to run, target locking, camera aim mode, looking at the target).
6. Store the current frame counter as "last frame it ran". Answer: not finished.

Camera-relative: the stick direction is taken relative to the camera and the ped turns to it.

**Free movement (step 4d) [V for the order and constants; D for the unnamed helpers]**

1. The fight-movement values (X/Y) are cleared. Read the walk stick (X: left/right, Y: up/down, each -128..127).
2. Speed = stick length / 60. If the ped is attached to something (carried by a vehicle or similar) speed = 0. If the pad's "walk" flag (a pad state value; behaviour confirmed, identity probably "walk modifier button held" **[?]**) is set, speed is limited to 1.0; otherwise it is not limited (a full diagonal stick gives about 3.0).
3. If speed <= 0: move blend ratio := 0 (no target heading change). Else: target heading = stick angle (as atan2 of (-x, y)) minus the camera heading, limited to -pi..pi; stored as the ped's target heading ("aiming rotation"). A direction check (only meaningful in two-player play; in one player it always says yes) can veto: move blend ratio := 0. Else the move blend ratio moves towards "speed" by at most 0.07 x time step per frame (time step in 1/50 s units) **[V]**.
4. Sprint / run state (skipped if the held weapon has weapon flag bit 9 set, or if the ped stands on a physical entity that has flag 4 set and flag 8 clear, or if a hold task has a running animation): if sprinting is not disabled for the player, the surface under the ped does allow sprinting, and the ped's animation group has different run and sprint animations: move state := sprint (7) when the sprint factor (the player page's sprint-energy value for type 0) is >= 1.0; otherwise (disabled, bad surface, same animation) move state := run (6) when the sprint button is held **[V]**.
5. A player-specific movement-animation update runs (player page).
6. Duck: if the duck button was just pressed and the ped is allowed to duck (below), a crouch is started as the secondary duck task (only when jump is allowed, see 7). "May duck" is false when the ped is running or sprinting (move state >= 6) and the "is player" check holds; otherwise true for melee weapons (fire type 0), fire type 5 and the spray can (41), and for other weapons only if the weapon has flag bit 13 **[V]**.
7. Jump (only when this step was called with "no jump" = false, which is the case in step 4d): needs *jump in progress* clear, held weapon flag bit 9 clear, the jump button just pressed, the aim button NOT held, the ped not attached, and the active camera mode not one of 7, 8, 0x33, 0x22, 0x2d, 0x2e (the aiming camera modes); and the ped's currently active primary task must exist and not be Complex jump (211). Then the ped's weapon target is cleared and a Complex jump (211, parameter 0) is set as the primary task **[V]**.
8. Idle animations (below). Then bit 3 is set in the ped's IK flags **[V; meaning ?]**.

**Idle animations [V]**

- Only if not both players exist. Every frame the pad's "last touched" timer is reset ("player is active") when any of: a camera flag is set, the ped is ducked, an unnamed ped flag, a hold task exists, the pad is disabled, move state > 1, or the ped's animation group is not one of `player` (54), `fat` (55), `muscular` (56).
- Idle time = ms since last touched. If <= 10000: if the `playidles` animation block is loaded it is marked deletable and every playing animation with the "idle" flag (0x200) is blended out at rate -8.0; the "last idle time" is set to 0.
- If > 10000: request the block (streaming flag 2). When loaded: do nothing if any playing animation belongs to that block, or if the ped has one of two unnamed ped flags set, or if idle time - last idle time <= 20000. Otherwise pick a random number 0..3, different from the previous one, and play animation `stretch` (261), `time` (262), `shldr` (263) or `strleg` (264) of animation group 49 (`playidles`) with blend rate 8.0 and the "idle" flag 0x200. Remember idle time and number. Then, if a certain stat (id 303 **[?]**) is non-zero and game time > 1,200,000 ms (20 min), the ped says speech 0x150 at volume 0.2.

**Crouch control (4a) [D, constants V]**

Needs the duck task (secondary slot 1) and the duck task not to be in its start/stop phase (two internal fields both 0). Stick scaled by 1/128 (0.0078125); speed = length, 0 when attached, clamped to 1.
- Leave-crouch case (duck button, sprint button, jump button, "exit vehicle" button just pressed, or the ped may not duck): the duck task is removed. If a use-gun task with weapon flag bit 1 clear exists: if speed > 0.5 play animation 50 `GunMove_FWD` of group 0 (blend 4.0, looped flag) with move blend ratio 1.0 and tell the gun control to move forward (1, 0); otherwise (no gun) if speed > 0.5: play `Walk_civi` (0) or, with the sprint button, `run_civi` (1) of the ped's group (blend 4.0, looped flag), move blend ratio 1.5, move state and swim move state := walk (4) or run (6).
- Otherwise: if the aim button is not held (or the held weapon is the melee type for which a function says "melee-like"): turn to the stick direction (camera-relative), move blend ratio := speed, and the duck task gets move (0, -speed). If the aim button is held: the duck task gets the stick relative to the ped's own axes (two-player case; the target heading is the direction to the target); move blend ratio := 0.
Constant: the blend rate 4.0 is a global.

**Fight control (4b) [D; constants V]**

Needs the fight task. Stick scaled by 1/128; step limit = 0.07 x time step (as above). Two modes:
- Target locked (a target entity exists, or in the other-mode flag with the aim button held): the stick is rotated into the ped's own axes; the fight movement X/Y values move towards the stick values by at most the step limit per frame. If the target is more than 4 m away (squared distance > 16) and the fight task's last command is < 11, or the sprint button is held, or a gun is held: send fight command 17 (sprint held), 16 (stick Y < -0.5) or 15. Otherwise send a direction command from the fight movement values: 3 (Y negative, |Y| > |X|), 5 (Y positive), 6 (X positive), 4 (X negative).
- No target: the stick magnitude (max 1) is the movement; with no stick the fight movement is cleared; with stick pushed forward or sideways the fight movement Y follows -magnitude and the ped's target heading is set to the stick angle minus camera heading. The fight timer (ms) grows by the frame time while no target, stick Y <= 0 and the fight task's last command < 11, else it is reset to 0. Command 16 or 15 (magnitude > 0.5) is sent if sprint is held, or the pad's fight-run button, or a gun is held, or stick Y > 0, or the timer >= 2000 ms; if the duck button is pressed and the ped may duck, the duck task is started and command 18 is sent. Otherwise the direction commands above.
Command numbers are the fight task's own (see the Fight task entry).

**Gun control (4c) [D]**

Needs a use-gun task and the ped not attached. Move = stick (or, in first-person aim, the aim-stick values) scaled by 1/128, length clamped to 1, passed to the use-gun task as its movement. In two-player play the stick is first made camera-relative and the target heading set to the direction to the target when locked. If the duck button is pressed and the ped may duck, the duck task is started.

**Weapon handling (step 5) [D, with spot checks V]**

1. If the "has target" player flag (bit 4) is set but there is no target: the aim camera mode is cleared. **[V]**
2. Weapon accuracy of the ped := 95 if the weapon has flag bit 0 (auto-aim) else 100. **[V]**
3. Weapons with flag bit 2 (can be aimed; ped does not currently burn): if the lock-on button was just pressed, or the camera flag is set, or (the aim button is held and the task did not run last frame) then, for the sniper rifle (34) camera mode 7, rocket launcher (35) mode 8, heat-seeking launcher (36) mode 0x33 (and the lock-on timer is reset to now), camera (43) mode 0x2e, any other weapon mode 0x22: switch the camera to that mode and set the ped state to 12 (the aiming state); nothing else this frame. If not in first-person weapon camera and the weapon is one of 34/35/36/43: the use-gun task's "finish" is requested and the "has target" flag is cleared; return. **[V]**
4. Per weapon fire type (field of weapon info): **melee (0)**: the melee buttons start the Fight task (1016, sent as secondary attack, with the target and a start command: 11 for a punch/attack press, 12 for the strong attack unless the weapon flag bit 9, 2 for the third kind; duration 2000 ms), or give new commands to the running one (15 while still and sprint held, 0 / 1 depending on whether the chosen weapon is the held one). With a locked pedestrian target and the aim button, move blend ratio < 1.9, move state not 7, a loaded melee animation group and a successful stealth-kill test, animation 347 `KILL_Partial` of the weapon's group is blended in (rate 8.0); pressing the attack while it has blend > 0.5 starts the stealth kill task with a damage event (event 9) on the target, crime report (type 0x12) and sound 0x9c. **Fire type 5 (detonator, goggles)**: detonator (40) is fired; weapons 44/45 (goggles) start the goggles task. **Throwing, shooting**: only when the fire button is held, the ped is not sprinting and the chosen weapon equals the held weapon. Fire types 1 and 3 start or update a use-gun task (mode 2 normal, 1 when the weapon state is 2 (reloading), 5 for a special case); fire type 2 (projectile) starts the Throw projectile task (1018) or, for 35/36, a use-gun task; fire type 4 (camera mode 0x2e): fires the weapon from a point 0.6 m above the ped each shot when the camera is in mode 0x2e and the weapon's timer has passed. **[D]**
5. Reload animation: when the weapon state is 2 (reloading) and the weapon has flag bit 12: the use-gun task is told (mode 4); or if ducked the crouch reload animation of the weapon (227, group of the weapon; only if not already playing); or the standing reload (226) is blended in at rate 4.0. **[D]**
6. Target lock (aim button held and chosen weapon = held weapon, not first-person camera, not sprinting unless melee): auto-aim weapons acquire the nearest target when the aim button was just pressed (or the task did not run last frame); an existing target is dropped when the aim stick is moved beyond 100 (not in co-op), the target is dead / not valid / out of range, and the "no target" player flag (bit 8) is set; the two "switch target" buttons change the target. When the target is a pedestrian within seeing range and the weapon is an instant-hit one, the pedestrian reacts to "gun aimed at" (event, and speech 0xb0 for the player unless the weapon is 23); if the pedestrian is in a group the group gets the event. Camera mode 0x35 is set while aiming and the camera looks at the target (or a point 5 m in front of the ped, raised by sin of the look pitch). A use-gun task for aiming (mode 1) is created or updated. **[D]**
7. Target looking: the "has target" flag follows whether a target exists. With a target in front of the ped (dot product of forward and target direction > 0): melee weapons without fight task, or weapons with flag bit 1 and the ped not ducked, make the ped look at the target (IK look-at "ProcPlyrWeapon", 250 ms in / 500 ms, offset 0.25; body part 5 (head) for pedestrians) and remember it; otherwise a previous look-at is aborted (250 ms). **[D]**

**Abort answers [V]**
- Leisurely (0): no.
- Immediate (2): yes. The move blend ratio is set to 0 and the ped's animation 3 (`idle_stance` of its group) is blended in at rate 1000 (instant).
- Urgent (1): if the secondary attack task does not exist: yes. Otherwise an event is needed to say yes: an event with priority < 61 gives no (nothing else done). A damage event (9): the attack task is aborted urgently if it is a Throw projectile task (1018) or the damage makes the ped fall down; answer yes. Any other event, or no event: the attack task is asked to abort urgently and its answer is returned; if that is no, the answer is no and nothing else happens.
- After a yes (immediate or urgent), if the ped has a target, or the "no target" player flag is set, or the camera is in first-person weapon mode, and the event is a damage event (9) or an in-water event (66): damage events only count if (they carry a response and the "add to group" flag) or (the ped is not attached and (the damage makes the ped fall down or the weapon type is > 47 and not 52)); then the aim camera mode is cleared, the player's aim state reset and the target removed. **[V]**

**Left to the player page:** which buttons do what (pad mapping, dead zones, the walk/run/sprint ratios in move-blend units, the sprint energy and stamina values, weapon switching, target selection internals, camera weapon modes and ped state 12), entering and leaving vehicles, swimming, climbing, falling, the "other player" co-op rules, and what the stick values mean in the walk/run/sprint animations.

**Original bugs:** none proven. (The "move 2 of fighting: stealth kill start command 0x13" is never produced because the code that would set it cannot be reached; harmless.)

### None (200)
Simple task. **[V]** Does nothing: it finishes in its first frame, and it agrees to every abort request. Used as an empty placeholder. No parameters.

### Uninterruptable (201)
Simple task. **[V]** A task that never finishes by itself: every frame it reports "not finished" and does nothing. Abort answers: leisurely no, urgent no, **immediate yes** (only urgency 2 stops it). No parameters. It is used to keep a ped busy until something forces it out.

### Pause (202)
Simple task. **[V]**. Does nothing for a given time, then finishes.
- Parameter: pause length in ms.
- Timer: starts on the first frame (start = now, interval = pause length). Finished when `start + interval <= now` (unsigned compare, ms game time). A "restart" flag, never set by the task itself, restarts the timer from "now" when it is set (who sets it: **[?]**).
- Abort: every urgency answers yes. The task also sets its interval to 0xFFFFFFFF (-1) and start = now, so if the ped keeps running it, it finishes on the next frame.
- A copy of the task has the same length and a fresh timer.

### Stand still (203)
Simple task. **[V]**.

Parameters (constructor order):

| Parameter | Meaning | Defaults of common users |
|---|---|---|
| duration (ms) | How long to stand. 0 or more: timed. **Negative: the task never starts its timer and never finishes by time** (also no idle animation, see below). | 0 with "looped" (Be still), 100 or a computed time in the mobile phone task, 1000 in the phone subclass |
| looped (flag) | If set, the timer never ends the task (it stands until aborted). | set by Be still and On escalator |
| ends with idle animation (flag) | If set, the task also finishes as soon as the idle animation is almost fully blended in. | clear in all known users |
| blend delta | Blend-in speed of the idle animation (blend amount per second). | 8.0 |

Per-frame behaviour:
1. **First frame only** (start flag clear and duration >= 0): start flag set, timer start = now, timer length = duration. Then, if the ped is **not in a vehicle** (the *in a vehicle* flag clear):
   - ped move state := still (1); the ped's second ("swimming") move state := 1;
   - if the ped is ducking (the ped's *ducking* flag) and has a duck task (secondary duck slot, or a duck task as the simplest active primary task): tell that duck task to control its duck move with (0, 0); otherwise blend in animation 3 (`idle_stance`, same ID in every ped animation group) of the ped's current animation group with the blend delta;
   - if the ped has player data: its move blend ratio := 0.
   In a vehicle none of this happens (the timer still starts).
2. **Every frame** (also the first): if the ped is ducking and has a duck task, duck move control (0, 0); otherwise ped move state := still (1).
3. If "ends with idle animation": find the ped's animation 3; if it exists and its blend amount > 0.99, the task finishes now.
4. Otherwise, if not looped and the timer was started: if the restart flag is set the start time becomes now and the flag clears; the task finishes when `start + duration <= now` (unsigned, ms). Else it continues.

Notes: a negative duration skips step 1 entirely, so such a task is "stand forever" **without** setting the idle animation; the move state is still forced to still every frame by step 2. A duration of 0 not looped ends on the second frame at the latest (first frame: start = now, length 0, finished at once).
Abort: always answers **yes**; if the urgency is **leisurely** (0) it also sets start = now, duration = -1 and the start flag, so a task that is not aborted anyway finishes on the next frame unless it is looped. (A leisurely request does not stop looped stand-still by that path; the yes answer does.)
A copy keeps the duration, both flags and the blend delta, with a fresh timer.
Users: Be still (274), On escalator (1308), the mobile phone task and many tasks that "wait a moment".

### Set stay in same place (204)
Simple task. **[V]** Sets the ped flag "stay in same place" from the parameter, then finishes in the same frame. The parameter is one byte of which **only its lowest bit counts**. Abort: yes. Used by the script commands that set the flag on a ped. The flag's effect is read elsewhere **[?]**.

### Get up (205)

Simple task. **[V]** for the flow; the choice of the get-up animation **[V]**.

The ped stands up from lying on the floor. No parameters.

1. Each frame, set the ped's IK-disable flag (the "no IK this frame" bit of its IK flags) first.
2. If the task is already finished (see below), end (return "finished").
3. If there is no get-up animation yet, start one:
   - Look for a vehicle touching the ped (not a bike or a quad, not the vehicle the ped is attached to or standing on). If there is one, or the ped's "ignored collision" vehicle is a car that still overlaps the ped (the overlap is tested only every 8th frame), the ped **cannot** get up: the task sets the ped flag *cannot get up* (read elsewhere **[?]**) and, instead of an animation, gives the ped a damage event (event 9, damage type 50 = 0x32, area 3, from that vehicle). The damage amount is the frame step for a player, and 1000 for a non-player but only while pad 0's "input disabled" state is non-zero (otherwise no damage and nothing happens). The task then stays unfinished and tries again next frame.
   - Otherwise: clear the ignored-collision vehicle and blend in `Getup_front` (animation ID 115, group `default`) when any playing animation carries the "ends lying face down" flag (0x800), else `Getup` (ID 112); blend rate 1000 (instant). Set the ped state to 1. Hook the animation's finish callback.
4. While the animation exists: clear the *cannot get up* flag. During the first 75% of the animation's duration (and also when there is no animation) the unnamed ped flag *U1* is set each frame **[?]** (its meaning is not decoded; it is also set every frame by the fall task).
5. The task never returns "finished" by itself; the finish callback does: when the animation ends it sets both internal flags (**dropped** and **finished**), fades the animation out at once (blend delta -1000) and forgets it. The next frame returns "finished".

**Abort.** Immediate (2): fade the get-up animation (-1000), clear the *cannot get up* flag, answer **yes**. Leisurely (0): **no**. Urgent (1), with an event:
- a damage event (9): "already down" is true when two of the event's fields (its "knocked down" response field and its "add to event group" flag) are both set; otherwise "cut" is true when 3 x the last frame's duration (ms) is less than the time since the event started. Any other event: priority below 61 (0x3d) answers **no**.
- If the animation exists and is not "cut": detach the finish callback, forget the animation, set dropped and finished, clear the ped flag, answer **yes** (the animation is not faded: it plays out by itself).
- Otherwise (no animation, or cut): **yes** if the dropped flag is set or "already down" is true (clear the ped flag), else **no**.

### Get up and stand still (206)

Complex task. **[V]**.

Runs a get up (205) and then a stand still (203).

| Step | Sub-task | Next |
|---|---|---|
| first | Get up (205) | stand still (203): time 0, no animation options, blend-in rate 8.0 — only if the get-up's "dropped" flag is set (it always is when the get-up finished); else nothing |
| after stand still (203) | | nothing (the task ends) |

Control sub-task keeps the current sub-task. Passes abort requests to its sub-task.

### Fall (207)

Simple task. **[V]** for abort, per-frame, animation choice; **[?]** for what two ped flag bits and the pad field mean (named below).

The ped plays a fall-down animation, lies for a down time, then ends (the owner, a fall-and-get-up (208), follows with a get up).

Parameters: animation ID, animation group, down time in ms. The total and the current down time start equal to the parameter.

Each frame:
1. Set the ped's IK-disable flag and the unnamed ped flag *U1* (see Get up).
2. If the fall animation has finished (internal "finished" flag, set by the animation's finish callback, which also forgets the animation) **and** the ped is standing (or its *in-water event* flag is set): count down. The step is the frame duration in ms (time step / 50 * 1000, truncated to an integer). When the remaining time is not greater than the step: set it to 0 and end. Otherwise subtract the step. Shortcut: when the remaining time is above 500 ms and the ped is the player, the unnamed ped flag *U2* is clear, its ped state is not 63 (arrested) and its pad exists with "input disabled" = 0, the remaining time is set to 500 - frame duration (ms): a player who is up to something does not wait the full time. Return "not finished".
3. Otherwise, if there is no animation and the animation has not finished: start it (below).
4. Run the fall-pose control (below). Return "not finished".

**Starting the animation.** Not done when the ped is attached to something. Animation ID 191 (0xbf, not an ID of group `default`) is a marker for "a bike code already started the fall": take the playing `BIKE_fall_off` (ID 105) or `BIKE_fallR` (ID 106) and just hook its finish callback. Otherwise: if an animation with the given ID is already playing, restart it (time 0, blend amount 0, blend delta +8.0, flags: playing and delete-when-faded set, fade-out-at-end clear). If not, blend it in from the given group at rate 8.0 with delete-when-faded set and fade-out-at-end clear; for ID 106 (`BIKE_fallR`) its time is then set to 0.4 s. In both cases hook the finish callback.

**Fall-pose control** (every frame; applies to the "fall front/back" animations `FALL_back` ID 124 and `FALL_front` ID 125 of group `default`, which are started by other code while the ped is in the air). It acts only when one of two ped flags is set (two unnamed ped flags *U3* and *U4* **[?]**, "in a falling pose"):
- Player, ped not standing: take the first playing partial animation if it is ID 124/125, else animation 124, else 125. If found and its blend amount > 0.3, its blend delta >= 0, and its time is between 0.667 s and 0.667 s + one time step of the animation: set its time back to 0 and set "playing" - the pose is held while falling. If none of 124/125 plays but a partial animation does, and that animation is past 80% of its duration: blend in `FALL_front` (125) if it carries the "ends lying face down" flag (0x800) else `FALL_back` (124), rate 8.0.
- Non-player, ped standing and the unnamed ped flag *U5* clear: if 124 or 125 plays, clear *U3* and set that animation's speed to 3.0; else if a partial animation exists and is no longer playing, clear the bit.

**Abort.** Immediate (2): fade `FALL_back`/`FALL_front` and the fall animation (-1000), set finished, down time 0, answer **yes**. Urgent (1) with an event: **yes** only for a death-causing damage event (9 when the ped's health is below 1), an in-water event (66), any event of priority 71 (0x47) or a stuck-in-air event (93); then fade the 124/125 animation and the fall animation at -2.0 (-8.0 for events 66 and 93), drop the finish callback, set finished and the down time to 0. Everything else: **no**.

### Fall and get up (208)

Complex task. **[V]**.

Parameters: animation ID, animation group, down time (ms) - or the short form (direction, down time): the animation is `KO_skid_front` (24) for direction 0, `KO_spin_R` (25) for 1, `KO_skid_back` (26) for 2, `KO_spin_L` (27) for 3, group 0; any other direction leaves the animation ID unset.

| Step | Sub-task | Next |
|---|---|---|
| first | Fall (207) with the parameters | get up (205) |
| after get up (205) | | nothing (the task ends) |

Control sub-task keeps the current sub-task. A helper changes the down time (sets it also in a running fall sub-task) and one answers "is falling" (the sub-task is a fall (207)).

**Abort.** Immediate (2): passed to the sub-task. Otherwise, when the ped state is 63 (arrested) or the unnamed ped flag *U2* is set: **no**. Urgent (1): the sub-task's answer. Leisurely (0): the answer is **no**; when the sub-task is not a fall (207) the down time is set to 0 and the abort request (leisurely) is passed to the sub-task.

### Fall and stay down (209)

Complex task. **[V]**.

Parameters: animation ID, animation group - or the short form (direction) with the same table as Fall and get up (208).

First sub-task: Fall (207) with the down time 99999999 ms (about 27.8 hours: effectively forever). Next sub-task: nothing - the task ends when the fall ends. Control keeps the sub-task.

**Abort.** Immediate (2): passed to the sub-task. Urgent (1): the sub-task's answer when the sub-task is not a fall (207) (so, a get-up sub-task would be asked), else **no**. Leisurely (0): when the sub-task is not a fall the request is passed on (answer ignored); the answer is **no**. A ped in this task cannot be made to stand up by an ordinary urgent abort while it is in the fall (a ped that stays down).

### Simple jump (210)

Simple task. **[V]** for launch speed and force (Launch), launch animation choice, blocked tests; **[D]** for the blood-stain code and the detail of climb detection (see "Climb detection" below).

The ped plays the launch animation, and when it ends the ped leaves the ground (or the task prepares a climb or a bump on the head).

Parameter: "can climb" (bool: the ped may look for something to grab even if it is not the player). A "high jump" flag (default off) is set by the owner.

**Per frame:**
1. Launch animation not finished: if there is no launch animation yet, start one (below); when none can be started the task ends at once with "no jump" (the owner sees "launch not started"). Return "not finished".
2. Launch animation finished (its finish callback sets the flag): when the ped is the player or "can climb" is set, and the ped is not in an interior area (the global "current area" is 0): run climb detection (below) with the ground-jump mode on; the entity found (or none) is the "climb entity" and the grab point, heading and surface are stored. When there is no climb entity: run the blocked test (below). When the jump is not blocked: **launch** (below) and end. When it is blocked: the player makes a quiet-sound event (event 62, radius 45 m, no source position) in the global event group; end (the owner builds a head bump).

**Starting the launch animation.** If `JUMP_launch` (ID 116) or `JUMP_launch_R` (ID 117) already plays: use it and answer "not started" (the task ends, no jump). If the ground the ped stands on is a "steep slope" surface: when the dot product of the ped's forward direction with the contact normal is negative, refuse: set the ped's IK-disable flag (and answer "not started"). For other surfaces and the player: a probe 5 m ahead along the heading (a check of a helper that reads the world; [?] its exact test) refuses in the same way. Otherwise choose the leg phase: take the first of `sprint_panic` (ID 2), `run_civi` (ID 1), `Walk_civi` (ID 0) whose blend amount is at least 0.3 (and, for the final test, above 0.3); its phase is (time / duration + 0.367) taken modulo 1 (subtract 1 when above 1). A phase of 0.5 or more gives `JUMP_launch_R` (117) else `JUMP_launch` (116); when no such animation, `JUMP_launch` (116). Blend it in (group `default`, rate 8.0). For a ped with player data (the player), set its speed to the stat modifier 2 (see Launch). Hook the finish callback. The ped's aim heading is set to its current heading.

**Blocked test.** Not done when an unnamed general entity flag of the ped **[?]** is set, or when the ped's current event has type 93 (stuck in air). Two probes, both from the ped's position:
1. A sphere of radius 0.25 m centred 0.25 m ahead along the ped's forward direction, raised by 0.25 m plus the z centre of the third sphere of the ped's collision model: solid (buildings, vehicles, objects; no peds, no dummies) there sets the "obstacle ahead" flag (used by Launch).
2. The ped is moved up (0,0,0.75) in its own frame, the radius of all spheres of its collision model set to 0.3 m, and a normal collision test run; a hit sets "blocked" (a ceiling above). The position and the radius (now 0.35 m) are put back.

**Launch** (what the jump does; the ped's move speed is in metres per time step of 1/50 s):
- Horizontal speed *t*: 0.1; if the ped has an animation `sprint_panic` (2): *t* = 0.17 + 0.05 * its blend amount; else if `run_civi` (1): *t* = 0.1 + 0.07 * its blend amount.
- Force *s*: 4.5; 8.5 when the ped is the player or the "high jump" flag is set.
- A ped with player data: *t* and *s* are both multiplied by stat modifier 2, which is max(0.8, 1 - 0.2 * max(0, (A - 200) / 800) - 0.1 * (B - 50) / 950) for two player stats A and B (A is probably fat **[?]**, B unknown **[?]**).
- Cheat 60 active and the ped is the player: *s* x 10. **[?]** which cheat.
- The ped's z speed grows by *s* / mass (a move force (0, 0, *s*)).
- Horizontal: if the "obstacle ahead" flag is set: x and y speed are set to 0 (a vertical jump). Otherwise, unless a climb entity was found, or the current horizontal speed squared is at least *t* squared while the ped does not stand on an entity: speed = (-sin(heading), cos(heading)) * *t*, plus the standing entity's speed when the ped stands on one.
- The ped's standing flag is cleared and the ped flag *jump in progress* set.
- When no climb entity was found: obstacle ahead -> blend `CLIMB_jump` (ID 128, group `default`, rate 8.0) and set its "fade out at end" flag; else blend `JUMP_glide` (ID 118, rate 8.0).
- If the ped is bleeding (a ped flag) and blood is on (a global option): two blood stains are put on the floor at the bones 9 and 10 (the shadow texture index 8, 3000 ms) and the bleeding counter drops by 40 ms per jump (at or below 40 the flag is cleared). **[D]**

**Abort.** Whatever the urgency, the launch animation (if any) is faded out (delete-when-faded, blend delta -4.0). The answer is **yes** only for immediate (2). **(Possible original bug)** the answer "no" for the other urgencies still fades the animation. **[V]**

### Jump (211)

Complex task. **[V]** for the control flow, **[?]** nothing important.

Parameter: "force climb" (int; 0 normal, 1 = always allowed to climb and the climb does not wait for the player, -1 = never climb). A second flag "use player launch force" (default off, set by the owner). Both stay in the task.

First sub-task: Simple jump (210) with "can climb" = (force climb == 1); its "high jump" flag is set when "use player launch force" is on or the ped is a member of a group (see ai/groups.md) .

Create next sub-task, by the finished sub-task:

| Finished sub-task | Condition | Next |
|---|---|---|
| Simple jump (210) | launch not started | nothing; clear the ped's jump flags (*jump in progress* and *hit head*) |
| Simple jump (210) | blocked above | set the ped flag *hit head*, then a "hit head" task (500) |
| Simple jump (210) | climb entity found and force climb is not -1 | set *jump in progress*, Simple climb (254) (see below) |
| Simple jump (210) | else | set *jump in progress*, in the air and land (240) with the jump glide on, fall glide off |
| Simple climb (254) | *jump in progress* is set | in the air and land (240) (jump glide on) |
| Simple climb (254) | *jump in progress* clear | nothing; clear that flag |
| in the air and land (240) or hit head (500) | | nothing; clear the jump flags (*jump in progress* and *hit head*) |
| anything else | | nothing |

Create the climb (a helper): the climb gets the climb entity, the grab point, the heading and the surface from the jump; its height class is **1** (a high grab) when the grab point is at least **1.4 m** above the ped's z, else **2** (a low grab: strictly below 1.4 m); "has to force climb" = (force climb == 1). When a built "in the air and land" follows a climb sub-task whose field "failed" is set (the climb gave up), the land task is marked "invalid climb" (no new climb detection in the air).

Control sub-task keeps the sub-task.

**Abort.** Urgent (1) with an event: a damage event (9) of damage type 54 (0x36) whose two fields (the "knocked down" response and the "add to group" flag) are both set, or a death event (10): clear the ped's jump flags (*jump in progress* and *hit head*) and answer **yes**. Otherwise the request goes to the sub-task, and when it says yes the jump flags are cleared too; the sub-task's answer is the answer.

### Tired (219)

Simple task. **[V]**

Makes the ped stand in the "tired" idle for a fixed time. Parameter: duration in ms.

1. On the first frame it sets the move state to still (1), calls the ped's "stop moving" virtual, records the start time (now) and the duration, and starts a looping idle animation with blend-in rate 4.0: `idle_tired` (ID 10) of group `default`, or, if the player's body type is fat and the fat animation block is loaded, `idle_tired` of group `fat_tired` (the same ID 10 inside that group).
   The fat choice is made for any ped that is the player ped; other peds always use group `default`.
2. Every later frame it only checks the clock: the task finishes when start + duration <= game time (unsigned compare). On finishing it asks itself to abort (leisurely), which blends the animation out, and returns "finished".
3. A "restart timer" flag (set from outside; nothing in this class sets it) makes the next frame reset the start time to now.

Abort: always answers yes, for every urgency. If its animation is still the ped's `idle_tired` association, it sets the animation's blend rate to -4.0 (fade out) and drops nothing else. The animation is not removed immediately.

### Sit down (220)

Simple task. **[V]**

Plays the sit-down animation once, then finishes. Parameter: "sit on step" flag (byte).

- Animation, blend-in 4.0, started on the first frame: flag clear: `SEAT_down` (ID 148) of group `default`; flag set: `Stepsit_in` (ID 308) of group `attractors`.
- A finish callback on the animation marks the task finished (and forgets the animation). Next frame the task returns "finished".
- Abort: immediate (2): animation blend rate -1000 (cut), callback removed, animation forgotten, yes. Urgent (1): callback removed, animation forgotten (it keeps playing, unowned), yes. Leisurely (0): animation flag 4 set and blend rate -4.0, answer no; the task ends when the animation has faded out and the callback fires.
- The destructor removes the callback if the animation is still owned.

### Sit idle (221)

Simple task. **[V]**

Loops a seated idle animation for a time and makes the ped glance around. Parameters: duration in ms (the attractor user passes 9999999 or 15 s..60 s), "on step" flag.

1. First frame: records start time and duration, then starts the animation with blend-in 256 (instant): flag clear: `SEAT_idle` (ID 150) of `default`; flag set: `Stepsit_loop` (ID 310) of `attractors`. Its playback speed is set to random * 0.6 + 0.9 (0.9 .. 1.5).
2. Look-around, every frame while the ped has no look-at IK active: with 5 % probability (random in [0,1) times 100, truncated, below 5):
   - Look time = 3000 + random*5000 ms (3 .. 8 s).
   - Take the closest ped found by the ped's scanner (the closest-ped result of the ped's intelligence). If one exists and the vector to it, dotted with the ped's forward vector, is > 0.2 (m, unnormalised), and a random integer 0..99 is < 25 (25 %): look at that ped.
   - Otherwise look at a point: ped position + forward * (1 + random*4) + right * (random*8 - 4), so 1..5 m ahead and up to 4 m to either side (the forward vector's z is included).
   - Both are "TaskSitIdle" look-at requests with blend/fade 750 ms, weight 0.25, mode values 3 and, for the ped case, 5 (the exact meaning of these look-at parameters is **[?]**; see the IK page).
3. End: when the "timer running" flag is set and start + duration <= game time (unsigned), it aborts the look-at (750 ms) if one is active and finishes. A "restart timer" flag resets the start time on the next frame. The animation is not blended out here; the following task (stand up) replaces it.
4. A non-immediate restart helper can set a new duration and restart the timer.

Abort: immediate (2): animation blend rate -1000, callback cleared, look-at aborted (750 ms), yes. Urgent or leisurely (anything else): sets the duration to -1 and the start to now. Because the end test adds them as unsigned numbers (start - 1 <= now), the task finishes on the next frame, not "never"; the answer is no now, yes by itself one frame later.

### Stand up (222)

Simple task. **[V]**

Plays the stand-up animation once. Parameter: "sit on step" flag.

- Animation, blend-in 4.0: flag clear: `SEAT_up` (ID 149) of `default`; flag set: `Stepsit_out` (ID 309) of `attractors`.
- Finishes when the animation's finish callback fires. Abort answers are exactly those of Sit down (220): immediate cut with yes, urgent detach with yes, leisurely fade (-4.0, flag 4) with no.

### Sit down, idle, stand up (223)

Complex task. **[V]** for the sequencing, parameters, abort and control; the original order of "which sub-task" was read from the jump table.

Used by seat attractors. Parameters: duration of the idle in ms, "on step" flag, "do instantly" flag. It keeps one reference to the animation block `attractors` while it needs it.

- First sub-task: a stand-still (203) of 100 ms, blend 8.0.
- Next sub-task, by the type of the sub-task that just finished:

| Finished | Condition | Next |
|---|---|---|
| Stand still (203) | "on step" set and the `attractors` block reference not yet taken | another 100 ms stand-still (waits for the block) |
| Stand still (203) | "do instantly" clear | Sit down (220) with the on-step flag |
| Stand still (203) | "do instantly" set | Sit idle (221) with the duration and flag |
| Sit down (220) | | Sit idle (221) |
| Sit idle (221) | | Stand up (222) |
| Stand up (222) or anything else | | nothing: the task ends |

- Control sub-task, every frame: when the on-step flag is set and the block reference is not taken yet, it looks up `attractors`; if the block is loaded it takes a reference (once), otherwise it requests the block's model (blocks have model IDs starting at 25575 + index; request flag 8). It always keeps the current sub-task. The reference is released when the task is destroyed.
- Abort: immediate (2): passes to the sub-task. Any other urgency: sets the stored idle duration to 0 and asks the sub-task to abort leisurely; answers no. (A later sit-idle created after this would therefore end at once.)

### Observe traffic lights (224)

Complex task. **[V]**

The ped stands and looks around while the pedestrian light says "wait". No parameters.

- Sub-tasks alternate: look animation (Run animation, 400: `roadcross`, ID 4 of the ped's own animation group, blend 4.0), then a stand-still (203, random 3000 + random*2000 ms, i.e. 3.0 .. 5.0 s, blend 8.0), then the look animation again, and so on. Any other finished sub-task type gives nothing. The first sub-task is chosen the same way (no sub-task yet = look animation).
- Control sub-task each frame: reads the pedestrian light phase (below). If the phase is "walk" (0), it asks the sub-task to abort leisurely; if the sub-task agrees the task ends (control returns nothing), else it keeps the sub-task. In other phases it keeps the sub-task.
- Abort: always yes, for every urgency.
- **Pedestrian light phase** (the helper this task polls; time is game time in ms): t = (time / 2) mod 16384 (period 32.768 s). t < 12000 (first 24 s): returns 2 (wait); 12000 <= t < 15384 (next 6.77 s): returns 0 (walk); t >= 15384 (last 2 s): returns 1 (flashing, wait). The task treats 0 as "may go" and anything else as "keep waiting". The names of the phases are inferred from the behaviour. This is not tied to any actual traffic light object.

### Observe traffic lights and achieve heading (225)

Complex task. **[V]**

Turns the ped to a heading, then runs Observe traffic lights (224). Parameters: a duration in ms (stored, never read by this task), target heading in radians.

| Step | Sub-task |
|---|---|
| First | Achieve heading (902) with heading = target, change-rate factor 0.5, tolerance 0.2 rad |
| After Achieve heading | Observe traffic lights (224) |
| After Observe traffic lights | nothing: the task ends |

The creation helper also knows type 1302 (it returns nothing for it) and nothing else. Control sub-task: keeps the sub-task. Abort: immediate (2) and urgent (1) pass to the sub-task; leisurely answers no and does nothing.

### Task type 226

No class with type 226 was found in the executable's task classes. **[?]** (not exhaustively proven; no class of this family returns it)

### Cross road: look and achieve heading (227)

Complex task. **[V]**

Parameters: duration in ms (stored, never read), target heading in radians.

| Step | Sub-task |
|---|---|
| First | Achieve heading (902) with target heading, factor 0.5, tolerance 0.2 rad |
| After Achieve heading | Run animation (400): `roadcross` (ID 4) of the ped's own animation group, blend 4.0 |
| After Run animation | nothing: the task ends |

Control sub-task: keeps it. Abort: urgent and immediate pass to the sub-task; leisurely answers no.

### Turn 180 (228)

Simple task. **[V]**

Turns the ped half a turn with an animation. No parameters.

1. First frame: sets the ped's heading change rate to 0 (the animation does the turning) and starts `TURN_180` (ID 136 of group `default`), blend-in 4.0, with a finish callback.
2. When the animation finishes, the callback marks the task finished and forgets the animation. The next frame resets the ped's heading change rate to the value from its ped stats and returns "finished".
3. Abort: always answers no, for every urgency (the turn cannot be interrupted). The destructor removes the callback if the animation is still owned.

### In air and land (240)
Complex task. **[V]**.
Parameters: *jump glide* flag, *fall glide* flag (both default 0 when created by the "in air" event response, event
33, which creates it as (0, 0)). One more internal flag, *invalid climb*, starts 0.

- First sub-task: In air (241) with the same two flags (climb-jump flag 0).
- Control sub-task (each frame): if *fall glide* is off and the current sub-task is In air (241) and *invalid climb*
  is off and the In air task has found a climbable ledge (see In air), the sub-task is replaced by Climb (254)
  taking that ledge (entity, hand-hold point, heading, surface type). The climb type is 1, but 2 when
  (hand-hold height - ped height) < 1.1 m (1.4 - 0.3). Otherwise it keeps the current sub-task.
- Create next sub-task, by the type of the sub-task that just ended:

| Ended | Condition | Next |
|---|---|---|
| Simple fall (207) | any | Get up (205) |
| In air (241), *fall glide* on | ped's vertical speed < -0.1 (per t) | Land (242) with anim 26 (`KO_skid_back`) |
| In air, *fall glide* on | otherwise | Land with no animation (id -1) |
| In air, *fall glide* off | the in-air anim still playing is `FALL_fall` (120), and the lowest vertical speed seen < -0.4 | Simple fall (207): anim 26 `KO_skid_back`, anim group 0, 700 ms down time |
| In air, off | `FALL_fall` playing, lowest speed >= -0.4 | Land with anim 123 (`FALL_collapse`) |
| In air, off | other anim, ped is not the player | Land with anim 122 (`FALL_land`) |
| In air, off | other anim, player, in-air anim is anim 9 | Land with anim 10 |
| In air, off | other anim, player, move blend ratio > 1.5 and the pad's stick x or y is not 0 | Land with anim 119 (`JUMP_land`) |
| In air, off | other anim, player, otherwise | Land with anim 122 (`FALL_land`) |
| anything else (Land, Climb ...) | | nothing: the task ends |

  Side effects of the "In air, off" rows: for `FALL_fall` landings the ped audio plays sound 0x3b and, if the ped
  has player data, a "quiet sound" event (62) of loudness 60 (75 when the player wears the balaclava) is added to
  the global event group at position (0,0,0); for all other landings sound 0x3a and loudness 55 (70 with the
  balaclava). The anim 9 / anim 10 pair is the same two IDs in the ped group (`idle_hbhb`, `idle_tired` by the ID
  table); why a player landing uses them is **[?]**. When In air ended with *fall glide* on, its anim is first
  blended out at rate -8 and no sound/event is made.
- Abort: passes abort requests to its sub-task.

### Simple in air (241)
Simple task. **[V]**. Parameters: *jump glide*, *fall glide*, *climb jump*
(unused). Internal: the lowest vertical speed seen (starts 0), an anim handle, a frame counter, a 500 ms speech
timer (armed at creation), the found climb ledge (entity, point x/y/z, heading, surface type).
Runs every frame until the ped lands; returns "finished" only on landing.
1. Speech: while the timer is armed and 500 ms have elapsed, if ped state != 39 and the vertical speed x 50 <= -20
   (that is <= -0.4 per t, 20 m/s) the ped says speech 358 (player) or 346 (others), once, and the timer is disarmed.
2. If no anim is held: set the airborne flag, then
   - *jump glide*: take the ped's existing anim 118 (`JUMP_glide`), else 128 (`CLIMB_jump`); if neither exists, or it
     exists but blend < 1 and not fading in, blend in `JUMP_glide` at rate 4.0. The newly blended anim is **not**
     kept (the task keeps only the pre-existing one, possibly nothing) **(original bug / quirk)**;
   - *fall glide* (no jump glide): only if vertical speed <= 0: blend in 121 (`FALL_glide`) at rate 4.0, keep it,
     set its blend delta 0.5 and blend amount 1.0;
   - neither: take an existing 128 (`CLIMB_jump`), else (or if it is fading out) blend in 121 (`FALL_glide`) at 4.0.
   A kept anim gets a delete callback that clears the task's handle.
3. Physics/landing, first matching branch:
   - **A. Climb-jump anim running** (held anim is 128, ped not standing, anim time < its length, and fully blended or
     blending in): apply an upward force of mass x 0.0028 x t (z only).
   - **B. Moving up** (vertical speed > 0), or (not *fall glide* and ped state 54 or 55): if not *fall glide* and the
     parent's parent task is Jump (211): d = forward vector . velocity; if d < 0.05 and the frame counter < 1000, push
     the ped along its forward vector with force (0.05 - d) x mass and add the frame time (ms) to the counter.
   - **C. Falling:** lowest vertical speed = min(it, current). Unless standing, probe straight down 4.0 m below the ped
     (solid map, vehicles, objects, no peds). With *fall glide*: while -0.05 < vertical speed <= 0 count frames and
     after more than 10 set the standing flag (treated as landed); any other speed resets the counter.
     "Landed" = (ground found) and (ped height - ground height < 1.3 m, or standing flag, or ped attached to something).
     On landing: if *fall glide* and an anim is held, blend it out at -1000 and drop it; clear the airborne flag; finish.
     If no ground was found, ped state != 39, vertical speed < -0.1 and the held anim is not 120 (`FALL_fall`): switch to
     `FALL_fall` (blend rate 4.0).
4. Ledge search (jump glide only): if no ledge yet, ped state not 54/55, ped is the player, the ped is outdoors
   (current area 0), vertical speed > -0.2 and horizontal speed > 0.05, then (unless the parent In-air-and-land task
   has *invalid climb* set, then return) search ahead for a ledge (see Climb (254)). Found: remember it and register
   the entity reference; if the search reports the "no ledge possible" heading (< -1000), the parent's *invalid climb*
   is set so searching stops.
- Abort: immediate (2): yes. Urgent (1): yes only if the ped has the "in water event" flag, or the cause is a script
  command event (32) of priority 71, or a stuck-in-air event (93); otherwise no. Leisurely: no. Yes = the anim is
  faded out (-8), its callbacks removed, airborne flag cleared. **[V]**

### Simple land (242)
Simple task. **[V]**. Parameter: land anim ID (or -1 = none). Flags: finished, no-animation (set when the ID is -1),
start-pending (always set at creation).
- Each frame: if finished: clear ped flag "landing" (bit 10), and unless no-animation set the playback time of the
  ped's anims 0, 1, 2 (walk, run, sprint cycles) to 0; end the task.
- Else, first frame with an animation: blend in the land anim (ped group 0) with rate 100 (instant) and a finish
  callback; the callback sets "finished" and, for anims 119 (`JUMP_land`) and 10, sets the anim's blend delta to -100.
- Start-pending (first frame): if the ped is not upright (matrix z axis z != 1) or turns (any turn speed != 0), the
  turn speed is zeroed and the ped is turned upright keeping its heading. Set ped flag "landing". For the player: if
  move state is sprint (7) and the sprint button is held, anim speed = 2.0; unless the anim ID is 10, anim speed is
  multiplied by the stat modifier 2 value. Clear start-pending; if no animation, set finished (ends next frame).
  (With no animation and a player pressing sprint the anim handle is null and is dereferenced: **(original bug,
  latent)**.)
- Abort: only immediate (2): anim blended out at -1000, callbacks removed, "landing" flag cleared, yes. Others: no.
- Not virtual: "right foot landed" / "left foot landed" tests ask whether the land anim time is in [0.1, 0.1 + step)
  / [0.2, 0.2 + step) **[D]**.

### Simple climb (254)

Simple task. **[V]** for the constants, state offsets and the finish conditions; **[D]** for the exact order of a few branches in the frame code.

The ped grabs the edge of a ledge and pulls itself up. Parameters: the climbed entity (referenced), the grab point (x, y, z), the heading toward the wall (radians), the surface type, the **height class** (1 high, 2 low), and "has to force climb".

Internal states: the **animation stage** (1..6: the class the animation plays) and the **position stage** (the stage the ped's position follows). Stage animations: 1 `CLIMB_jump` (ID 128) then `CLIMB_idle` (129) hanging; 2 `CLIMB_Pull` (130); 3 `CLIMB_Stand` (131); 4 `CLIMB_Stand_finish` (132); 5 `CLIMB_jump_B` (133, a vault); 6 `CLIMB_jump2fall` (134). All in group `default`.

**Target position by position stage** (the target is x = gx - sin(heading) * *h*, y = gy + cos(heading) * *h*, z = gz + *v*, with the grab point (gx, gy, gz); the heading points toward the wall, so a negative *h* is in front of the wall, on the ped's side):

| Position stage | *h* | *v* | Meaning |
|---|---|---|---|
| 1, 2 | -0.4 | -1.1 | hanging below the edge, 0.4 m from the wall |
| 3, 5 | -0.4 | 0 | the hands at the edge level |
| 4 | 0.15 | 1.0 | standing on top |
| 6 | 0.5 | 0 | the end of the jump-to-fall |

(The two constants for 3, 5 and 6 are 0.0 in the exe: they are never written; read as zero.) If the climbed entity is a vehicle, ped or object, the grab point and heading are transformed by its matrix each frame, and the ped's speed gets the entity's speed at that point added.

**Per frame:**
1. If finished: clear the ped's ignored-collision entity when it is the climbed entity; end.
2. The climbed entity must exist; an object that has none of three flags (static, an unnamed entity flag, the physical "frozen" bit **[?]**) ends the climb (abort at once). A train (vehicle type 6) moving faster than 0.1 ends it. A vehicle climbed is set as the ped's ignored-collision entity.
3. If there is no animation or the animation must change: start the animation of the stage (below) and say a phrase.
4. When the position must change and the stage animation's blend amount is exactly 1: the position stage becomes the animation stage and the ped is teleported to the target (speed = the entity's speed).
5. Move toward the target (not done in the frame of the teleport): clear the standing flag. Let *d* be the vector to the target. If |*d*|^2 >= 0.1: speed = *d* x 0.25 per time step, limited to a length of 0.2 m per step, plus the entity's speed; if the stage animation is not looping (or is `CLIMB_idle`), a timer (ms, signed 16 bit) grows by the frame time; above 1000 ms (above 500 ms for `CLIMB_idle`) the climb **gives up**: its "failed" flag is set, it aborts, and the ped receives a move force of mass * -0.1 along its forward direction (it is pushed off). If |*d*|^2 < 0.1: speed = *d* per time step (plus the entity's speed); when the animation is not playing and the animation stage is 3: if the vault test (below) passes the animation stage becomes 5 (vault), else the animation resumes (playing).
6. A stage-4 or stage-6 position at the blend end **finishes** the climb: clear the jump flags (*jump in progress* and *hit head*). Stage 6: standing cleared, *U5* set, speed = forward * 0.02 and z -0.05. Stage 4: standing and *U5* set, speed = forward * 0.05 and z = forward.z * 0.05 - 0.01. The player makes a quiet-sound event (62, 50 m radius). The animation fades at -8.0.
7. When the animation blend amount is 1, the animation advances the stage by one when: `CLIMB_jump` (128): time + step >= duration, and "force climb" or the player holds the jump button -> stage + 1; else the stage animation restarts (to `CLIMB_idle`); `CLIMB_idle` (129): "force climb", no pad, or the jump button held; `CLIMB_Pull`/`CLIMB_Stand` (130, 131): the animation has reached its end; `CLIMB_jump_B` (133): time + step >= duration; `CLIMB_Stand_finish` (132): ended and (the player pressed the jump button anew or "force climb").
8. The player pressing the enter/exit-vehicle button aborts the climb. While the position stage is 3 or 5 and the animation is playing, a "hang check" (a body probe at the target position, below) failing aborts it; an animation stage 3 below position stage 3 with a passing vault test becomes 5.
9. The ped's heading and aim heading are set to the heading (toward the wall) every frame.

**Starting the animation (stage -> animation, blend rate).** Stage 1: `CLIMB_jump` 128 at rate 8.0 (the first time; position stage 1), else `CLIMB_idle` 129 at 4.0. Stage 2: when the position stage is still 0 (a low grab) go straight to stage 3 (`CLIMB_Stand` 131 at 4.0, not playing); else `CLIMB_Pull` 130 at 1000. Stage 3: `CLIMB_Stand` 131 at 1000. Stage 4 and 6: first the idle stance (group slot 3 of the ped's own group) is blended in, the ped's move state is set to still (1), and for the player the move blend ratio is zeroed; then `CLIMB_Stand_finish` 132 (stage 4) or `CLIMB_jump2fall` 134 (stage 6) at 1000. Stage 5: `CLIMB_jump_B` 133 at 1000 (16.0 when the previous animation was 131). A player's `CLIMB_Pull`/`CLIMB_Stand`/`CLIMB_jump_B` (130, 131, 133) plays at the speed of stat modifier 1. When the animation is deleted the task forgets it.

**Phrase.** For the player: animation stage 3 -> speech 355, stage 2 -> speech 354 (phrase IDs; see audio).

**Vault test.** True (a vault is possible) when the climbed entity is not a vehicle and a probe model of 6 spheres of radius 0.3 m (centres at x 0: (y 1.1; z -0.2, 0.2, 0.6), (y 0.7, 0.35, 0; z 0.6)) placed with the ped at the grab point moved 0.4 m back from the wall (and + 0 in z) touches nothing.
**Hang check.** True when a probe of 7 spheres of radius 0.35 m (centres at x 0: (y 0.6; z 1.75, 1.3, 0.85), (0.3; 0.65), (0; 0.5, 0.1, -0.3)) placed the same way touches nothing.

**Abort** (any urgency). With an event of priority below 71 (0x47) and the ped's health above 0: **no**. Otherwise: fade the animation at -4.0, drop its delete callback, set the ped's speed to (0, 0, -0.05), set finished; answer **yes**. **[V]**

### Climb detection (shared by Simple jump (210) and the in-the-air-and-land task (240))

**[V]** for the probe shape, the sphere indices and the rule table; **[D]** for the exact search order inside the world's sector lists.

The search places a probe of **22 spheres of radius 0.4 m** in the ped's frame (x = 0, y = forward, z = up; bounding sphere centre (0, 0.75, 1.65), radius 2.02; bounding box x +-0.4, y -0.46..1.9, z 0..3.3):

| Sphere index (its "piece") | y | z |
|---|---|---|
| 0, 1, 2, 3 | -0.06 | 1.2, 1.7, 2.2, 2.5 |
| 4..9 | 0.5 | 2.9, 2.4, 1.9, 1.4, 0.9, 0.4 |
| 10..15 | 1.0 | 2.9, 2.4, 1.9, 1.4, 0.9, 0.4 |
| 16..21 | 1.5 | 2.9, 2.4, 1.9, 1.4, 0.9, 0.4 |

It scans the buildings of the sectors under the probe (and the repeat-sector lists of dummies/objects) and collision-tests each candidate entity (buildings, objects that are static, and vehicles only if they are a train slower than 0.1 or, while the ped swims, a boat). For each contact point (the contact's "piece" = the touching sphere):
1. Pieces 0-3 (the body column in front of the ped): the search ends with "blocked" (no climb).
2. A contact point not higher than the best so far must also be nearer along the forward direction than it, else it is skipped.
3. The surface must be climbable (a per-surface flag) and the piece must pass the **skill table**. The skill tier is the stat modifier 0: 0 for the stat *A* <= 400, 1 for <= 800, 2 above (A is probably fat **[?]**). *wantB* is the "ground-jump mode" (on when the search is started by the simple jump, off from the air):

   | Piece group (z of the sphere) | Allowed when |
   |---|---|
   | 4, 10, 16 (z 2.9) | never |
   | 5, 11, 17 (z 2.4) | ground-jump mode and tier 0 |
   | 6, 12, 18 (z 1.9) | tier 0 (any mode), or ground-jump mode with tier 1 |
   | 7-9, 13-15, 19-21 (z <= 1.4) | always |

   (So: ground jump reaches the 2.4 m spheres at tier 0, the 1.9 m ones at tier 1, the 1.4 m ones at tier 2; from the air one step lower.)
4. A wall (contact normal with |x| or |y| above 0.05): the normal is turned to point into the wall; it must be within a dot product of more than 0.3 with the ped's forward direction. The grab point is the contact point, the heading atan2(-nx, ny). A floor (near-vertical normal): the grab point is the contact point, the heading the ped's current heading. The same contact is then refined with a 16-sphere probe of radius 0.3 m (x 0; y -0.5, -0.3, -0.1, 0.1; z 0.5, 0.3, 0.1, -0.1; bounding sphere centre (0, -0.2, 0.2), radius 0.9) placed at the contact point.
5. The result entity is returned. For a moving entity (vehicle, ped, object) the point is moved into the entity's frame and the heading turned by its heading.

After a find the search is run once more with a **body probe** (7 spheres of radius 0.35 m, centres x 0: (y 0.6; z 1.75, 1.3, 0.85), (0.3; 0.65), (0; 0.5, 0.1, -0.3); bounding sphere centre (0, 0.3, 0.7), radius 1.5) placed with the ped at the grab point moved 0.4 m back from the wall (z + 0): when it touches anything the climb is refused (the heading result is set to -9999.9 and no entity is returned; the in-the-air task then marks the climb invalid).

### Complex climb (267)

Complex task. **[V]** (type, clone, flow are those of Jump (211)).

A Jump (211) built with "force climb" = 1; used by scripts. Everything of Jump (211) applies, with these consequences: the Simple jump (210) has "can climb" on, so even a non-player ped looks for a ledge; the climb that follows has "has to force climb" on, so it does not wait for the jump button (see Simple climb (254)).

### In water (268)
Complex task. First sub-task **[V]**, create-next and control **[V]**. Created for the in-water event (66).
- First sub-task, first match:
  1. ped is the player, or its model's ped-stat type is 38 or 39 (swimmer types): Swim (1304) without target.
  2. the unnamed ped flag *U6* is set (**[?]**; the same bit lets
     the player's breath run down, see Swim): Die (217): drowning (weapon 53), anim 140 `DROWN`, blend 4.0, speed 0.0.
  3. ped is in a group whose leader has player data: Swim with the leader as the entity to follow.
  4. ped was created by a mission script and has Go to point (900) running: Swim to that point.
  5. else: run anim `Swim_Tread` (ID 14, group 0, blend 8) as a plain anim task.
- Create next sub-task: only after Swim (1304) with a climb entity (it found a ledge): set the airborne flag,
  and Climb (254) (entity, point, heading, surface); the climb type is 1, or 2 when (point height - ped height)
  < 1.4 m. Otherwise nothing: the task ends.
- Control sub-task: keeps the current sub-task. Abort: passes abort requests to its sub-task.

### Be still, complex (274)
Complex task. **[V]**
- First sub-task: if the ped is in a vehicle: Car drive (709) with the ped's vehicle and both extra arguments 0. Otherwise: Stand still (203) with duration 0, looped, no idle animation, blend delta 8.0.
- Next sub-task: if the finished sub-task is Stand still (203) or Car drive (709): a new first sub-task (chosen again from the in-vehicle test); any other type: nothing, so the task ends.
- Control sub-task: returns the current sub-task unchanged (never replaces it).
- Aborts: passes abort requests to its sub-task. The task never ends by itself (Stand still is looped, and a finished Car drive or Stand still always gives a new first sub-task); it ends only through an abort.

### Set "kinda" stay in same place (276)
Simple task. **[V]** Same as 204 but for the ped flag "kinda stay in same place": set to bit 0 of the parameter byte, finish in the same frame, abort yes. Used by a script command. Effect of the flag **[?]**.

### Fall to death (277)
Complex task. First sub-task / next / control: **[V]**; constants **[V]**.
Parameters: direction byte 0..3, a force vector (3 floats), flag A (picks the up-force), flag B (unused by this task).
Created by the die task (217) for falling deaths.
- First sub-task: clear the standing flag; apply to the ped a force (vector.x x 6, vector.y x 6, z) where z = 9.0 if
  flag A else 4.5; pick the "start anim" ID from the direction: 0 -> 26 (`KO_skid_back`), 1 -> 27 (`KO_spin_L`),
  2 -> 24 (`KO_skid_front`), 3 -> 25 (`KO_spin_R`). The code then only starts it if the ID is below 4, which never
  holds, so the anim is **never played** **(original bug)**. Sub-task: In air (241) with *fall glide* on.
- Create next sub-task:

| Ended | Condition | Next |
|---|---|---|
| In air (241) | abs(vertical speed) < 0.1 | Land with no animation; remember "land had anim" = no |
| In air | otherwise | Land with anim 24 (`KO_skid_front`); remember "land had anim" = yes |
| Land (242) | not yet resumed, abs(vertical speed) >= 0.01, and the ped touches nothing or a building | mark resumed; In air (fall glide) again |
| Land | otherwise | ends the sequence: if "land had anim" is no, the start anim (if the ped has it) is blended out and anim 24 `KO_skid_front` is blended in at rate 8; the ped's secondary tasks are cleared; sub-task Dead (218) with the current time |
| other | | nothing |

- Control sub-task: if the ped is in water (physical flag) and not yet handled: set "handled" and the ped's
  "in water event" flag, and replace with Die (217) (drowning weapon 53, anim 140 `DROWN`, blend 4.0, speed 1.0).
  Else, once resumed and not handled and the sub-task is not Dead and abs(vertical speed) < 0.01: set handled and
  "land had anim", blend out the start/lie anims (-1000) and replace the sub-task with Land (anim 24).
- Abort: immediate (2): blends out the two anims it started (-1000) and says yes; else no. **[V]**

### Evasive step, simple (501)

Simple task. **[V]**

The ped plays one step-away animation. Parameter: the entity to evade (may vanish, the task keeps a
tracked reference).

- Each frame: finished at once if the step is done or the entity is gone (or was never set). Otherwise, if
  no animation is playing yet: when the entity is a vehicle (entity type 2) the ped says speech context 74
  (0x4A, volume 1.0); then blends in animation `EV_step` (ID 126 of group `default`, blend rate 8.0) with
  its "freeze last frame" flag (4) cleared, and registers an on-finish callback. Not finished.
- On animation finish (callback): the animation gets "freeze last frame" set, and if its blend delta is
  >= 0 it is set to -4.0 (it fades out); the task is marked done (so the next frame it finishes).
- Abort: leisurely: no (it stops by itself). Urgent or immediate: the animation fades (blend delta -4.0),
  the callback is dropped, answer yes.

### Evasive step, complex (502)

Complex task. **[V]**

Parameters: the entity to evade, a direction vector (the move direction, ground plane x, y used).

| After | Next sub-task |
|---|---|
| (first) | Achieve heading (902): heading of the direction vector (x, y), rate 2.0, tolerance 0.2 |
| Achieve heading (902) | Evasive step (501) on the same entity |
| Evasive step (501) | nothing: the task ends |

Control sub-task does nothing (keeps the current one). Aborts: passed to the sub-task. (Hit ped with car (505) creates it when the car is slow **[D]**.)

### Evasive dive, simple (503)

Simple task. **[V]**

Parameter: the vehicle being dodged (tracked reference, may be none).

- Each frame: finished once the dive animation has ended. Otherwise, when no animation is running yet,
  starts the dive and answers "not finished":
  1. The ped says speech context 74 (volume 1.0).
  2. Blends in animation `EV_dive` (ID 127 of group `default`, blend rate 8.0) and registers an on-finish
     callback (which marks the task done).
  3. If the dodged vehicle exists, the ped's ped type is 6 (cop), the vehicle's driver exists and is a
     player: report two crimes of the player's wanted record at the ped's position with the ped as
     victim (witnessed): crime 8 ("damaged a police vehicle / cop dives away") then crime 9 ("cop
     dives away"), see ai/wanted.md.
- Abort: immediate: the animation's blend delta is set to -1000 (it vanishes) and yes. Otherwise yes only if
  the request carries a damage event (event 9) whose source entity is a vehicle (entity type 2) and whose
  weapon type is 49 or 50 (the two vehicle damage types of weapons.md: run over / rammed by car);
  else no. So a normal leisurely or urgent request cannot stop the dive.

### Evasive dive and get up, complex (504)

Complex task. **[V]**

Parameters: the vehicle being dodged, the pause time in ms (how long the ped lies), a direction vector, a
"turn first" flag. Internally an "aborted" flag starts false.

| After | Next sub-task |
|---|---|
| (first) | with "turn first": Achieve heading (902), heading of the vector (-x, -y) of the direction (i.e. facing opposite to the direction vector), rate 2.0, tolerance 0.2; without it: Evasive dive (503) |
| Achieve heading (902) | if the aborted flag is set: nothing; else Evasive dive (503) on the vehicle |
| Evasive dive (503) | Pause (202) with the pause time in ms |
| Pause (202) | the ped's current and aiming rotations are set to LimitAngle(current rotation) - pi/2 (1.5707964), then Get up (205) |
| Get up (205) | nothing: the task ends |

Control sub-task keeps the current sub-task. Abort:
- Immediate: asked of the sub-task; if it stops, the ped's `EV_dive` animation (ID 127) if present gets
  blend delta -1000; answer = the sub-task's.
- Leisurely/urgent: during Achieve heading (902): the aborted flag is set and the sub-task's answer is
  returned (the next-sub-task rule then ends the task instead of starting the dive). During Evasive dive
  (503), Pause (202) or Get up (205): the request is passed to the sub-task, but the answer is always no
  (the sub-task may still stop itself, for instance the dive on a car-damage event, which makes the task
  advance). Any other sub-task: no.

Subclass: dive from attached entity (513).

### Shared geometry: object outline, sides and detour (used by 508 and 510)

**[V]** unless marked. This is the geometry both walk-round-car (508) and walk-round-object (510) use; walk
round building attempt (509) does not use it (it works with line-of-sight tests), and walk round fire (514)
uses a sphere (see its entry).

**Outline of an entity at height z (margin m).** A rectangle in the ground plane, all four corners at height
z. Default margin m = 0.35 m (it is a global that three callers change temporarily, see below).

1. The box. Normally the entity's collision-model bounding box (min, max corners in model space). Two
   special cases: (a) a building flagged "interior" (an entity flag) uses the interior manager's
   bounding box for it, with its four corners' height set to z and the rest of the steps skipped;
   (b) an object (entity type 4) whose collision model has box or sphere data and is taller than 6 m
   (max z - min z > 6.0): the box is the union (in model space) of the boxes and spheres whose transformed
   corners overlap the height window [z - 1, z + 1] (a box or sphere counts when one of its two
   transformed diagonal corners is at or above z - 1 and one is at or below z + 1; a sphere is taken as its
   axis-aligned cube centre +/- radius). With nothing found the box stays empty (min = +max float,
   max = -max float).
2. The box grows by m on all six faces (min - m, max + m).
3. Choose the main axis. With half sizes hx, hy, hz of the grown box and the entity's matrix axes right,
   up (forward), at: ex = hx*2 * (right.x^2 + right.y^2), ey = hy*2 * (up.x^2 + up.y^2),
   ez = hz*2 * (at.x^2 + at.y^2) (here "hx" is already half of the box width, the "*2" is the
   constant 2.0 in the code, so ex = width_x * horizontal-length-squared of right). The main axis is
   right if ey < ex and ez < ex (both strictly); else up if ez < ey; else at. (A tie therefore picks
   up over right, at over up.) For an ordinary car the main axis is its forward (up) axis.
4. M = the main axis projected to the ground (x, y) and normalised; R = (M.y, -M.x) (the right-hand side
   when facing M, x east, y north). Centre C = the entity matrix applied to the box middle. The two other
   axes o1, o2 (with half sizes h1, h2) contribute along = |o1.xy . M|*h1 + |o2.xy . M|*h2 (using the
   ground dot product) and across = |cross(o1.xy, M)|*h1 + |cross(o2.xy, M)|*h2. The main axis itself
   contributes hMain * (main.x, main.y) along M (so its length is hMain times the length of its ground
   projection). Let p1 = C + hMain*(main.x, main.y), p2 = C - hMain*(main.x, main.y).
5. Corners, numbered 0 to 3:
   corner 0 = p1 + along*M - across*R (front, left); corner 1 = p2 - along*M - across*R (rear, left);
   corner 2 = p2 - along*M + across*R (rear, right); corner 3 = p1 + along*M + across*R (front, right).
   (**[V]** for corners 0 and 1; **[D]** for the signs of corners 2 and 3.) "Front" is the +M end. The corners run counter-clockwise seen from above.
   Corner z values are all set to z.

**Sides.** Side i (i = 0 front, 1 left, 2 rear, 3 right, relative to M) is the edge from corner i-1 to
corner i (corner -1 = corner 3).

- **Edge planes** (used for "inside / outside" tests): for edge i with direction d = corner i - corner i-1
  (normalised, 3D), the plane normal is n_i = (d.y, -d.x, 0) (pointing out of the rectangle) and the offset
  is -(n_i . corner i-1). The signed distance of a point P is n_i . P + offset_i; positive means outside
  that edge.
- **Sector planes** (used to name the side a point is "in front of"): with centre C' = the mean x, y of the
  four corners (z = the given z), the plane i passes through C' and corner i with normal
  (-(c_i.y - C'.y), c_i.x - C'.x, 0) and offset -(normal . c_i). Side of a point P = the first i in 0..3
  such that dist_{i-1}(P) >= 0 and dist_i(P) < 0 (distances to the sector planes), else 0. So the plane
  fan is the four wedges between the rays centre-to-corner; wedge i holds the point in front of edge i.
  A point exactly on no wedge boundary always gets exactly one side; the fallback 0 is only reached by
  degenerate input.
- **Side directions** of an entity (used by 513): front = its forward (up) axis, left = minus its right
  axis, rear = minus forward, right = its right axis (ground-projected from the placement heading when
  the entity has no matrix: forward = (-sin h, cos h), right = (cos h, sin h)). **[D]** for the no-matrix
  branch, **[V]** structure.
- **Nearest point on the outline** to P (used by 510 and the upright-car route): the outline is built at
  P's own height. For each of the four edges, project P on the edge; if the projection lies on the
  edge (0 <= t <= edge length) it is a candidate; the candidate with the smallest distance wins. If no
  edge has a projection on it, the nearest corner wins. **[D]**.

**Detour route round an outline** (builds the route; direction D: 0 = choose, 1 = clockwise, any other = counter-clockwise).
The inputs are the ped (z = ped height, start = the ped's position), the obstacle and the destination.

1. Route emptied. Outline made with margin **0.175** (a constant independent of the global margin) as a
   "slim" outline: if for some edge plane both the start and the destination are strictly outside
   (distance > 0), there is nothing to go round: result no route.
2. Outline and sector planes at the normal margin. If start and destination are in the same side wedge:
   no route.
3. Clip the start-to-destination segment against the outline's edge planes with a 0.2 m dead band: for each
   edge, classify the two ends as outside (distance > 0.2), inside (< -0.2) or on the band; if the start
   is inside and the end outside, the end moves to where the segment crosses that plane; if the start is
   outside and the end inside, the start moves there; if both are outside or on the band the segment
   "touches" the outline, and an end lying on the band is pushed to 0.2 m outside the plane. If the
   segment never touched: take a bounding circle (centre = mean of the corners, radius = 1.1 times the
   farthest corner distance) and shoot the horizontal segment ray through it; no hit means no route; the
   two hit points replace the ends. (A zero-length horizontal segment: no route.)
4. With the clipped ends a, b: for every edge compute the distances; the plane where a is outside and b is
   not (or on the band the wrong way) is the **entry** side, the plane where b is outside and a not is the
   **exit** side (a, b move to the crossing points). No entry or no exit: no route.
5. Two candidate corner walks. Path 1 goes from corner entry-1 downwards (3, 2, 1, 0, 3, ...: clockwise
   seen from above) until it has added corner "exit"; path 2 goes from corner entry upwards (counter-
   clockwise) until it has added corner exit-1 (indices mod 4). Each path is: the start point, its corners,
   then the destination.
6. Pick the path. D = 1: path 1. D other than 0 and 1: path 2. D = 0: test both paths segment by segment
   (below); each path is either clear or blocked, with the index of its first blocked segment (1 = the
   segment leaving the ped) and the blocking entity. Then: path 1 clear, path 2 blocked: path 1; path 1
   blocked, path 2 clear: path 2; both clear: path 2 if its total length <= path 1's, else path 1; both
   blocked: if path 1's first blocked segment is segment 1 and path 2's is a later one: path 2; if path 2's
   is segment 1 and path 1's is later: path 1; otherwise, if both are blocked by the same entity: compare
   lengths as for "both clear"; otherwise path 2 if the blocker of path 2 has a collision bounding sphere
   radius <= that of path 1's blocker, else path 1.
   Segment test, for each segment from the point before to the point after: build a side offset of 0.5 m
   perpendicular to the segment (ground plane, pointing away from the outline centre), run a line of sight
   against buildings, vehicles, peds and objects; if blocked, retry with both ends shifted by the offset;
   a block by the ped itself or by the obstacle is ignored; a block by a ped that is not standing still
   is ignored when the segment points along that ped's forward axis (dot >= 0). Otherwise the segment is
   blocked at its index.
7. The result route = the chosen path's corners (the start point is not stored). If the second route point
   is in the same side wedge as the start (wedges evaluated at the ped's z), the first corner is
   dropped. The destination is not part of the route. Return 1 (path 1) or 2 (path 2), 0 for no route.

The line-of-sight tests in step 1 to 3 are geometry only. The 0.175 and 0.2 constants are in metres.

### Walk round car (508)

Complex task. Control, create-first and route building **[V]**;
create-next, abort and SetCar **[V]**.

Walks a ped round a car that is in the way to a target point. Parameters: move state (4 walk, 6 run, ...),
target point, the car, an "adjust target" flag (if set the target is pushed out of the car's outline
when inside it), a detour direction D (-8..7; 0 choose, 1 clockwise, other counter-clockwise, see the
shared detour). State: a route (8 points), a "restart" flag, a timer (start, duration, started flag,
"reset" flag), the car's remembered position/forward/right axes, an "enter car start time" (default -1:
none), a vehicle flag test (see below). A "set car" request (used by other tasks) replaces the car, sets D
and the restart flag, and empties the route.

**Create first sub-task** (also used again at a restart):
1. Route emptied. Build it: normally the detour route below; if the car's vehicle flag byte 1 bit 2
   (value 4) is set, the "upright car" route (below). If the route is empty: no sub-task (the task ends).
2. Timer: duration 15000 ms, or 20000 ms when the move state is walk (4); times 4 (float multiply) if the
   car is towing or being towed (it has a trailer or tow vehicle). Start = now, timer started.
3. Remember the car's position, forward (up) axis and right axis.
4. Unit vector from the ped to the first route point, its length `dist`, `fwd` = ped's forward . that vector.
   Threshold T = 2.0 (move state 4), 4.0 (move state 6), else 6.0. If the ped is a player, look in primary
   slot 3 for task Enter car as driver (701) and remember its enter start time.
5. If the vehicle flag is NOT set and dist > T and the ped's distance from the car's side plane
   (returned by the route building) > T and fwd > 0: sub-task Follow point route (905) over the route
   (target radius 0.5, slow-down radius 0.0, flags true, false, false). (Far enough away and already
   facing roughly the route: go.)
6. Otherwise (close, or facing away, or flagged): a stand-still task (203; time 0, blend 8.0) is created
   on the stack and its per-frame work is run once for this ped immediately (this stops the ped's
   movement) **[D]** for the exact effect of that call, then Achieve heading (902) towards the first
   route point (heading of the vector first point - ped position, limited to the legal angle range),
   rate 1.0, tolerance 0.1.

**Detour route (normal case).**
1. Outline of the car at the ped's z (margin 0.35); outline planes; the ped's side (sector wedge).
   `d` = the ped's signed distance from that side's edge plane (n . pos + offset) (0 if no side).
2. If the "adjust target" flag is set: compute the target's distance to each of the four edge planes in
   order; if the target is inside all four (every distance < 0), find the target's side wedge and move the
   target to 0.05 m outside that side's edge plane (target += n * (0.05 - dist)).
3. Run the shared detour (start = ped position, destination = the target point, direction D). The
   result (0, 1, 2 = none, clockwise path, counter-clockwise path) is stored in the task's state bits.
   Return `d`.

**Upright-car route** (flag set): uses margin 0.7 for the nearest-point searches. Let pedSide and
targetSide be the side wedges of the ped and of the target. If equal: route = [nearest outline point to the
ped, nearest outline point to the target], return 0. Otherwise: entry = nearest point to the ped, exit =
nearest to the target. Temporarily move the ped to `entry` and the task's target to `exit`, run the normal
detour route, restore both, then rebuild the route as [entry, (the detour route's points), nearest outline
point to the target], return 0. (The vehicle flag's meaning is not established **[?]**; the effect is that
the ped is routed along the outline's edge instead of using clockwise/counter-clockwise path walking.)

**Next sub-task:** after Achieve heading (902): Follow point route (905) over the route (the same
parameters; nothing if the route is empty). After anything else: nothing, the task ends.

**Control sub-task** (every frame):
1. If the restart flag is set: clear it and rebuild (create first sub-task) at once.
2. Replan reason "none" by default. If the ped is a player, a car is set, an enter start time is set and
   the "enter car" helper test says (for the ped, car, start time and sub-task) that the ped has waited
   long enough, and the sub-task is Follow point route (905): the task gives up (and later also aborts the
   player's Enter car as driver (701) in primary slot 3, leisurely, if present).
   Else if the sub-task is Follow point route (905) and the timer is started: if the reset flag is set,
   restart the timer at now and clear the flag; if start + duration <= now: replan.
3. If a car is set: it is considered unchanged only if all of: the squared distance between the remembered
   and current car position is <= 0.0625; (remembered forward . current forward) >= 0.9; (remembered right .
   current right) >= 0.9; and the replan reason is "none". When unchanged: keep the sub-task.
   (If no car is set: always go to step 4.)
4. Ask the sub-task to stop (urgent, no event). If it refuses: keep it. If it stops: (when the ped gave up
   as in step 2, the Enter car as driver (701) task in primary slot 3, if any, gets a leisurely abort
   request) and return nothing: the task ends (see "framework note" in the report).

Abort requests: passed to the sub-task.

### Walk round building attempt (509)

Complex task. Constructors, create-first, sub-task factory, abort, the "perpendicular direction" helper
**[V]**; create-next, control, route search, fallback route **[V]**.

Used when a ped bumps a wall or building: it tries a few random side points, then gives up. Parameters,
two forms: (a) move state, target point, a contact point P, a wall normal N, a "head-on" flag; (b) move
state, an entity (tracked reference), a target offset in that entity's space, P, N, head-on flag. N is
flattened (z = 0) and normalised. In form (b) the target is recomputed every time as the entity's
matrix applied to the offset. State: a route, a "fallback" route, an attempt counter, flags: route ready,
fallback exists, finished, sub-task replaced.

**Create first sub-task.** Form (b): no entity: clear the ped flag *ignore height on go-to* and end.
Else recompute the target. Set the ped flag *ignore height on go-to* (cleared again whenever the task
ends through its normal exits). By move state: still/turn (1, 2, 3) and walk (4): scratch head (421);
run and sprint (6, 7): hit wall (411); anything else (5 jog, 0): flag cleared, no sub-task.

**Sub-task factory** (type -> task): follow route (905): (move state, route, 0, radius 0.5, slow radius 0.5,
flags false, false, true); scratch head (421); hit wall (411); go to point (900): (move state, target,
0.5, false, false); look about (422): 1000 ms; achieve heading (902): face the first route point
(heading of unit(first route point - ped position)), rate 1.0, tolerance 0.1; stand still (203): 1000 ms,
false, false, blend 8.0.

**Next sub-task.** If the finished flag is set: clear the ped flag and end. By the finished sub-task:
- scratch head (421), hit wall (411), go to point (900), look about (422): "prepare": if the route-ready
  flag is set: achieve heading (902) (factory), else look about (422) for 1000 ms;
- achieve heading (902): follow route (905) over the route (radius 0.5, slow radius 0.5, flags false,
  false, true);
- follow route (905): nothing (the ped flag stays set!, original behaviour; the task ends);
- stand still (203): clear the ped flag, end; anything else: clear the ped flag, end.

**Control sub-task** (every frame):
1. Finished flag set: keep the sub-task.
2. Form (b): if the entity is gone: finished flag, stand still (203) 1000 ms. If the target (entity matrix
   x offset) has moved more than 4 m (squared distance > 16.0) from the stored target: finished flag,
   stand still (203) 1000 ms.
3. If the route is not ready: run the **side-point search** (below); then continue with step 5.
   Else if the "sub-task replaced" flag is not yet set and the sub-task agrees to stop (urgent): set that
   flag; if the route has points: follow route (905) as above; else finished flag and hit wall (411).
4. (reached when the above does not return) If the sub-task is follow route (905), the ped's static
   counter is above 30 (a stuck counter of the ped's intelligence) and the sub-task agrees to stop
   (urgent): finished flag, hit wall (411).
5. Keep the sub-task.

**Side-point search** (each call = one attempt): route emptied; counter += 1 (byte). If the counter is
< 20: let sides = 2 if head-on else 1; blocked = 0; fwd = N*2. Try side s = +1; then (if head-on) s = -1:
 1. u = the unit horizontal vector from the ped's perspective perpendicular to N pointing towards the
    target: delta = (target - ped position, z=0) minus its component along N, normalised; if the
    result is tiny (< 1e-8 squared) use the ped's right axis. (This helper is exact.)
 2. offset length o = rand/32767 * 0.4 - 0.2 + counter; lateral = u * o * s + N * 0.35.
 3. candidate = P + lateral, with z = P.z + lateral.z - 0.5 (u.z = N.z = 0, so P.z - 0.5); rear =
    candidate - 0.7 * normalised(lateral).
 4. Line of sight (buildings only) from the ped's position (z - 0.5) to the candidate: blocked: blocked += 1
    and try the next side.
 5. Candidate to target clear: route = [candidate], route-ready flag, return immediately.
 6. Else if the lines candidate -> candidate - fwd and rear -> rear - fwd are both clear: if no fallback
    route exists yet, fallback = [candidate, candidate - fwd] and the fallback flag is set; if the line from
    candidate - fwd to the target is clear: append candidate and candidate - fwd to the route, route-ready
    flag (no return: the next side is still tried and may append more points: original quirk).
 After the sides: if counter == 1 and blocked == sides: counter = 20 (all sides blocked at once: skip to the
 fallback).
If the counter reaches 20 (or more): if no fallback exists, build one (below); route = the fallback route;
route-ready flag.

**Fallback route**: forward = N * (1 + rand), side = cross(N, up) * (2 * rand - 1) (rand uniform in
[0, 1], rand/32767); end = ped position (z - 0.5) + forward + side. Line of sight against buildings: if it
hits, pull back: end = hit point - 0.35 * unit(hit - start) (if the hit is nearer than 0.35 m: no fallback
point is added, and the fallback flag stays unset). Add end to the fallback route and set the flag.

Abort: passed to the sub-task; if it accepts, the ped flag *ignore height on go-to* is cleared.
Dead code: the original defines an "offset along detour direction" helper (point += N * 0.35) that no
function of this group calls **[?]**.

### Walk round object (510)

Complex task. Create-first, create-next, control, build route **[V]**; factory **[V]**.

Walks a ped around an object that is in the way, to a target point. Parameters: move state, target point,
the object (tracked reference). State: a route, a timer (start, duration, started, reset), the object's remembered position, forward and right axes.

**Create first sub-task.** No object: no sub-task. Route emptied; route = the shared detour with margin
**0.7** for the outline (set around the call only) and direction 0; plane distance d = the ped's signed
distance from its side's edge plane at margin 0.35 (side found by the wedge test at the ped's position).
Empty route: no sub-task. Timer: duration 8000 ms for move state 4 (walk) else 4000 ms, start = now. Remember
the object's position and its forward and right axes. As in 508: dist = distance to the first route point,
fwd = ped forward . direction to it, threshold T = 2.0 (state 4), 4.0 (state 6), 6.0 otherwise. If T <
dist and T < d and fwd > 0: follow route (905) (radius 0.5, slow radius 0.0, flags true, false, false);
else Achieve heading (902) towards the first route point, rate 1.0, tolerance **0.2** (508 uses 0.1).

**Next sub-task.** No object: nothing. After go to point and stand still (903): follow route (905). After
stand still (203): nothing. After achieve heading (902): if the route has points: follow route (905);
otherwise (not reachable in practice, because create-first only starts when the route is non-empty): find the
nearest outline point of the object to the ped; if it is in a different side wedge than the target, go
to point and stand still (903) to that point (target radius 0.5, 2.0, flags 0, 0, move state 4 walk); if
the same wedge: route = [that point, nearest outline point to the target] then follow route (905). After
follow route (905) and anything else: nothing.

**Control sub-task.** The abort path: ask the sub-task to stop (urgent); if it stops: new sub-task = stand
still (203) for 500 ms (blend 8.0); else keep. Triggers of the abort path, in order: no object; the
sub-task is follow route (905), the timer is started, (reset flag: restart the timer at now) and
start + duration <= now; the ped's static counter > 30. Not aborting when the sub-task is stand still (203)
(keep it). Otherwise abort when the object moved (squared distance to its remembered position > 0.0625) or
turned (remembered forward . current forward < 0.9, or remembered right . current right < 0.9); else
keep.

Abort requests: passed to the sub-task. The 508/510 difference: 508 ends at once when it aborts; 510
inserts a 0.5 s stand-still first.

### Move back and jump (511)

Complex task. **[V]** for control, abort and structure; first/next sub-task **[V]**.

No parameters. First sub-task: hit wall (411): the "HIT_wall" animation (ID 38 of group `default`, blend
rate 4.0). After hit wall (411): jump (211) with argument 0 (see the jump task). After the jump (211) or
anything else: nothing. Control sub-task keeps the current one. Aborts: passed to the sub-task.

### Evasive cower (512)

Complex task. **[V]**

Parameters: the entity to hide from (tracked reference), a direction vector (x, y used).

| After | Next sub-task |
|---|---|
| (first) | Achieve heading (902): heading of the stored direction vector (x, y), rate 2.0, tolerance 0.2 |
| Achieve heading (902) | Cower (412): animation ID 143 `handsCOWER` of group `default`, blend rate 4.0 |
| Cower (412) | nothing: the task ends |

The ped turns to face along the stored direction. Control keeps the current sub-task. Aborts: passed to the sub-task.

### Dive from attached entity and get up (513)

Complex task. Create-next, control, abort **[V]**; create-first **[V]**.

A subclass of evasive dive and get up (504), for a ped riding on an entity (for example standing on a
moving vehicle): parameter: the pause time in ms. It starts the base task with no vehicle, "turn first"
set and a zero direction vector, then computes the direction when it starts.

**Create first sub-task.** If the ped is attached to an entity (the "attached to" link):
1. side = the ped's side wedge of that entity (shared geometry, ped's z); the directions of the four
   sides give the dive direction = the direction of side `side`.
2. If the entity is a vehicle (entity type 2) and the side is 0 (front) or 2 (rear) and the entity's
   velocity . dive direction > 0 (it is moving towards that side): outline planes of the entity at the
   ped's z; leftDist = |n1 . ped + d1|, rightDist = |n3 . ped + d3| (distances to the left and right edge
   planes); the dive direction becomes the left direction if leftDist < rightDist, else the right
   direction (dive sideways off the nearer side).
3. The ped's "attach heading range" field is set to 2 pi (6.2831855): the ped may turn freely while
   attached.
If not attached: the dive direction = the ped's own forward axis. Then the base create-first applies:
Achieve heading first (opposite of the dive direction), etc.

**Next sub-task:** if the finished sub-task is the heading (902): the ped is detached from the attached
entity first; then as in 504.
Clone: a fresh task with the same pause time (the direction is recomputed on start). Abort: as in 504.

### Walk round fire (514)

Complex task. **[V]**.

Parameters: move state, fire centre (x, y, z), fire radius, destination. On create first it stores the ped's
position as `start`.

The detour point is recomputed with the sphere (centre = fire centre, radius = fire radius): `detour(ped, start,
destination)` = (see below). **First sub-task:** go to point (900): (move state, the detour point, target
radius 0.5, false, false). **Next sub-task:** nothing (the task ends when the go-to-point finishes).
**Control sub-task:** every frame the detour point is recomputed; if it equals (exactly, floats) the
sub-task's current target point and the sub-task's radius is 0.5 the sub-task is kept as is; otherwise the
sub-task's target is overwritten with the new detour point, its radius 0.5, and its circled bits cleared and *target changed* set (as "set target and radius", see Go to point (900)), and the same sub-task is kept (never replaced). Aborts:
passed to the sub-task.

**Detour point**: the sphere detour described under Avoid other ped while wandering (917) (*Detour point*), with the fire's sphere, the stored start and the destination. **[V]**

### Stuck in air (515)
Complex task. **[V]** for sub-task choice and control; created by the stuck-in-air event response (event 93, raised
by the stuck checker when a ped is held up in the air, state recorded on the ped: 0 = free, non-zero = stuck, 2 = it
was pushed sideways by 4 units).
Let S be the ped's stuck state. Stand-still(5000) = Stand still (203) for 5000 ms; every creation of one, and
most others below, set the ped's standing flag first.
- First sub-task: if S == 2: reset the stuck counter and state to 0, sub-task Fall and get up (208) with anim 26
  (`KO_skid_back`), anim group 0, 1000 ms. Else standing flag set, Stand still 5000 ms.
- Create next sub-task:

| Ended | If S == 0 | If S != 0 |
|---|---|---|
| Fall and get up (208) | ends | Stand still 5000 ms |
| Stand still (203) | ends | player: Stand still 5000 ms again; non-player: reset stuck counter/state, Jump (211, parameter -1) |
| Jump (211) | player: ends; non-player: Flee point (908) | Stand still 5000 ms |
| Flee point (908) | ends | Stand still 5000 ms |

  The flee point is 0.5 m behind the ped plus 0.5 m to a random side (random number odd = right, even = left);
  Flee point (908) is created with parameters (0, 5.0, 10000 ms) **[V for the values; the meaning of the first two is [?]]**.
  Before the Jump (211) / Fall and get up (208) / Stand still (203) tasks are created the stuck counter/state are
  reset where the table says so.
- Control sub-task: by current sub-task:
  - 208: if its own sub-task is Simple fall (207) that is finished, and S != 0: set standing flag.
  - 203: if S == 0: return no sub-task (the stuck state is over, the task ends). Else if the ped is the player: read
    the stick; if the stick is not centred the ped's aim heading is set to the stick direction relative to the
    camera; if the jump button is pressed: standing flag set, stuck counter/state reset, replace with Jump (211, -1).
    Then (S != 0) the ped's airborne flag is cleared, the standing flag set, and every one of the anims 116..121
    (`JUMP_launch` .. `FALL_glide`) that is playing and not fading out is faded out at -8.
  - 211: if S != 0 and its sub-task (or that one's sub-task) is In air (241): standing flag set, replace with
    Stand still 5000 ms.
  - 908: if S != 0: standing flag set, replace with Stand still 5000 ms.
  When the result differs from the current sub-task, the current one is asked to abort (urgent, no event).
- Abort: passes abort requests to its sub-task.

### Go to point (900)

Simple task. **[V]**

The basic "walk (or run) to this point" step that most movement tasks on this page use as their
sub-task. Parameters: move state; target point; arrival radius (m); **flag A** (the player's move
blend is aimed at the target); **flag B** (must pass the target: arrival also needs the ped to have
crossed it). Internal state: the four *circled* bits and the *target changed* bit shared by all
go-to tasks (see *Circling the target*), a *quit* bit, an *arrived* bit (read by Go to point and
stand still (903)), a *skip arrival once* bit (set from outside by tasks that move the target every
frame; cleared at the end of every frame), and the ped's position of the previous frame.

Each frame, in order:
1. Ask the ped's IK for the walking pose (an IK flag of the ped, see
   [peds/animation.md](../peds/animation.md)).
2. If the ped has **circled** the target and *skip arrival once* is clear: set *arrived*, end the
   look, finished.
3. If the ped has a pending "scan for events now" request (two kinds, set by the event code), run the
   ped's event scan of that kind now, clear the request, and jump to step 9: this frame does no
   movement, no arrival test and no heading change.
4. Horizontal vector to the target *v* = target − position (x, y), distance² *d²* = |v|²; *v* is
   then normalised.
5. **Movement**:
   - A ducking ped (it has a duck task in its secondary duck slot) only drives the duck: duck move
     (0, −1.1), or (0, −0.75) when the task's move state is walk. The move state is not set.
   - Otherwise the ped's move state := the task's move state. For the player: if a pad value used by
     the player code is zero **[?]**, the move blend is set from no target. Else the player may
     **sprint**: when the current weapon does not forbid sprinting (a weapon-info flag), the player
     is not holding an object with an animation, sprinting is not disabled for the player, the
     contact surface is not "can't sprint on" ([formats/surface-data.md](../formats/surface-data.md)),
     the run and sprint animations of the player's group differ, and the player's sprint input
     value is at least 1.0, the move state becomes sprint (7) whatever the task's move state; if any
     test fails, a sprint move state drops to run (6). Then the player's move blend is aimed at the
     target (flag A) or set with no target (see [peds/player.md](../peds/player.md)). For other peds
     the ped's move animation is updated from the move state.
6. **Arrival** (also on the duck path): the ped has arrived when
   - *d²* < radius² (strict), *skip arrival once* is clear, and either the "ignore height on go-to"
     ped flag is set (Avoid other ped 917 sets it) or |ped z − target z| < 2.0 m; and, with flag B,
     the ped has **passed** the target: (target − previous position) · (target − position) < 0 (2D);
   - or, without flag B and with *skip arrival once* clear: the position predicted for the next step
     (position + velocity × time step, x and y) is not in front of the ped, i.e.
     (target − position) · (target − predicted) ≤ 0 (2D). This stops a fast ped one step early
     instead of overshooting.

   The previous position is then set to the current one. On arrival: set *arrived*, end the look,
   finished.
7. If *quit* is set (a leisurely abort was asked earlier): end the look, finished (without
   *arrived*).
8. Wanted heading := heading of *v*.
9. If *target changed* is set: end the look and clear it. Then *Looking past the target*. Clear
   *skip arrival once*. Not finished.

Aborts: the look always ends first. Immediate: the ped stands still at once (one frame of Stand still
(203), 0 ms, blend 8.0), yes. Urgent: yes. Leisurely: sets *quit*, no (the task ends on its next
frame).

The previous position is not set when the task is made: on the first frame, the "passed" test with
flag B reads a value left in memory **[?]** (original behaviour; an implementer can start it at the
ped's position).

#### Circling the target **[V]**

Each frame a go-to task tests whether the ped has been on every side of the target: only when the
height difference is below 2.0 m (or the "ignore height on go-to" flag is set), it records
"target east of ped" / "west of ped" / "north of ped" / "south of ped" (strict comparisons of x
and y). Once all four have been seen since the target was last set, the ped has *circled* the
target and the go-to counts as arrived. This ends the walk of a ped that keeps orbiting its target
(too large a turn circle for a small radius).

Setting a new target (by other tasks: "set target and radius", or "set target" which also sets the
radius to 0.5) does nothing if the point and radius are unchanged and the change is not forced;
otherwise it clears the circled bits and sets *target changed*.

#### Looking past the target **[V]**

While walking, go-to tasks (900, 926), avoid tasks (917, 939) and achieve heading (902) turn the
ped's head with an IK look-at. The look is started at most once per task, and not when: the ped is
not on screen; it is already looking at something; the secondary IK slot has a task; the ped is the
player and a pad value is zero **[?]**; or the task's parent is 917 or 939. It also needs the target
more than 3 m away (3D, distance² > 9) and at least 22.5° off the ped's forward direction
(dot of the normalised 3D direction with the ped's forward < cos(π/8), computed in single precision
at start-up). The look point is target + 2 × direction in x and y, and ped z + 2 × direction.z +
0.61 in z; the look lasts 5000 ms (blend 0.25, 500 ms, priority 3; see the IK page,
[peds/animation.md](../peds/animation.md)). Ending a look blends it out over 250 ms, only if the
ped's IK is still running this task's look.

### Go to point shooting (901), go to point aiming (924)

Complex tasks. **[V]**

Walk to a point with a gun while aiming at (924) or firing at (901) an entity or a point.
Parameters: move state, target, entity to aim at, aim point, radius, move-state radius. 901 is the
same task with a different type number; the differences are listed.

- First sub-task: if the current weapon can be aimed while moving (a weapon-info flag): if the
  secondary attack slot is empty, start a Use gun task (1017) aimed at the entity / point, in mode
  (1, 1) for 924 or (3, 3) for 901; else ask the existing attack task for an urgent abort. Then Go to
  point and stand still (903) (radius, move-state radius). Otherwise, if the weapon has another
  weapon-info flag and fire type 1 or 3, the sub-task is Gun control (1020; mode 0 for 924, 3 for
  901, 600000 ms). Otherwise 903.
- Control: a new target restarts. With Gun control: if the ped has a Use gun task, the move input
  given to it is the target direction in the ped's frame (right component, −forward component, 3D
  dot products), normalised, or (0, 0) when the ped is within the radius. With 903: its target is
  set again (radius 0.5, move-state radius 2.0); with an aim-while-moving weapon: no attack task →
  start Use gun (1, 1); a Use gun task → re-aim it at the entity (901: one frame in 64, when
  `rand() & 63` is 0, in burst mode 2, else mode 1); another attack task → urgent abort.
- Next: nothing (the task ends after its first sub-task).
- Aborts: a request carrying event 1 (vehicle collision), 5 (object collision), 6 (building
  collision) or 60 gives the sub-task a leisurely abort and answers no; anything else is passed to
  the sub-task.

### Achieve heading (902)

Simple task. **[V]**

Turns a standing ped to a heading. Parameters: heading (rad), turn-rate multiplier, tolerance (rad).
Each frame:
1. A ped in a vehicle: finished at once.
2. Reset the ped's turn speed; the ped's heading-change rate := its stat value × the multiplier
   (reset from the stat each frame, not accumulated); move state still (1); wanted heading := the
   heading.
3. Finished when tolerance > |limit(|heading − current heading|)| (limited to −π…π): the wanted
   heading is set to the current one, the turn speed reset and the look ended.
4. Otherwise a look-at as in *Looking past the target* (name `TaskAchvHeading`) at the point
   (ped x + 2 sin h, ped y + 2 cos h, ped z + 0.61). Since the forward vector of heading h is
   (−sin h, cos h), the look point is mirrored in x: the ped looks to the wrong side when turning
   east or west **(original bug)**.

Aborts: immediate: wanted heading := current heading, turn speed reset, yes. Otherwise: the
tolerance becomes 2π (so the task finishes on its next frame), wanted heading := current, no.

### Go to point and stand still (903)

Complex task. **[V]**

Walk to a point, then stop properly. Parameters: move state; target; arrival radius; **move-state
radius**; *must overshoot* (passed to the go-to as flag B); *stop exactly*. A second variant with a
time limit has the same type number (below).

- **Stop exactly**: *must overshoot* is cleared, the radius is raised to at least 1.0 m when the
  move state is run or sprint (above walk) and to at least 0.5 m otherwise, and the move-state
  radius becomes 0.
- **Move state by distance**: when the move state is run, the go-to runs, but walks once the ped is
  within the move-state radius (2D, strict). When the move state is sprint: walk within the
  move-state radius, run within 10 m, sprint beyond. Applied when the go-to is created and every
  frame. With walk the go-to always walks.
- **New target**: setting a target (at construction, or by a caller later) sets the *new target*
  flag when the point or the move-state radius changed. The arrival radius is **not** compared
  (the original compares it with itself) **(original bug)**: a change of radius alone does not
  restart the walk. At construction the comparison is against values left in memory, so the flag is
  in practice always set **[?]**.

Sub-tasks:

| When | Sub-task |
|---|---|
| first: ped in a vehicle | Leave car (704) |
| first: otherwise | Go to point (900): the move state (by distance as above), point, radius, flag B = must overshoot; a caller that tracks an entity (seek, 907) makes the go-to skip its arrival test on the first frame |
| after Leave car | still in the vehicle: nothing (ends); else Go to point |
| after Go to point | remember whether it *arrived*; Stand still (203) |
| after Stand still | nothing (ends) |

The stand-still: plain: 1 ms, blend 8.0. With *stop exactly* after a go-to: forward distance *f* =
(target − position) · ped forward (3D); *s* = the ped's forward animation speed per step: *s* < 0.01
→ blend 8.0; else *f* ≤ 0.01 → 16.0; else *t* = *f* / (0.5 *s*) and blend = 50 / ((*t* − 1) ×
time step), capped at 16.0 (no lower bound: *t* < 1 gives a negative blend **(original
behaviour)**); the stand still then lasts 2000 ms and ends as soon as the idle animation is fully
blended in. So the ped blends to its idle pose just as it would come to rest on the target.

Control: with *new target*: ask the sub-task for an urgent abort; if it agrees, restart with a new
first sub-task. Otherwise re-apply the move state by distance to a Go to point sub-task.
Aborts: passed to the sub-task.

**Timed variant (903)** **[V]**: one more parameter, a time in ms (negative: no limit). The timer
starts with the first sub-task. Once the time is over (unsigned comparison) and the sub-task is not
yet the stand still, each frame the ped is **placed** at the target, if a ground test of the target
point succeeds (it is moved onto the ground + 1 m). An urgent abort that the sub-task accepts, with no
event or with an event that is not one of the "temporary" kinds, pauses the timer (the remaining
time is kept and runs on when the task resumes); the same when the task is interrupted by such an
event.

### Go to point and stand still and achieve heading (904)

Complex task. **[V]**

Parameters: move state, target, heading, radius, turn-rate multiplier, tolerance. Sub-tasks: Go to
point (900; the radius, flags clear) → Stand still (203; 0 ms, blend 8.0) → Achieve heading (902)
→ nothing. Control: a new target (set at construction and by callers) restarts with a new first
sub-task; otherwise the go-to's move state is kept equal to the task's. Aborts: passed to the
sub-task.

### Follow point route (905)

Complex task. **[V]**.

Walks a ped along a fixed list of points. The list is copied into the task (**at most 8 points**; the copy
loop trusts the caller's count, so more than 8 would overflow (original bug, never hit in practice)).

Parameters: move state; the points; **mode** (0 = once, 1 = forth and back once, 2 = back and forth for
ever, 3 = loop for ever); end radius; end slow-down radius; option A (handed to every go-to-point it creates
as that task's option bit 3); option B (smooth corners, see below); option C ("stand still at the last
point"). The route can be replaced later (set-route call): the new list, radii and mode laps are copied, the
index goes back to 0, and the task restarts itself on the next frame (the "restart" flag is also set by the
constructor).

**Sub-task for the current point** (index i, n points, counted from 0):

| Situation | Sub-task |
|---|---|
| n = 0 | none (task ends, the control step ends it) |
| i + 1 < n | go to point (900) to point i, move state of the task, radius **0.5 m** (not the end radius), option A |
| i + 1 = n | with option C: go to point and stand still (903) to point i, radius = end radius, slow-down radius = end slow-down radius, except it is **0** for modes 2 and 3 and for mode 1 on the first pass. Without option C: plain go to point (900) as above |
| i = n (one past the end) | a lap is counted (lap counter + 1) and the mode decides, see below |
| i > n | none (finished) |

**End of a lap** (i = n; only reachable after a 903 at the last point, so only with option C): mode 0 =
finished; mode 1 = finished when the lap counter is not 1, otherwise reverse the point list in place and
start at index 0 (the new point 0 is where the ped stands); mode 2 = reverse the list, index 0, continue;
mode 3 = index 0, continue. After a reversal the choice above is made again at once. **Without option C the
task ends after the plain go-to-point to the last point, whatever the mode**: the modes 1-3 only work with
option C **[V]**.

**First sub-task**: clears the restart flag. Empty route: "none". If the ped is in a vehicle: leave car (704)
(vehicle = the ped's). Otherwise, **for modes 1-3 only**, the start index is chosen:
1. For each consecutive pair of points (i, i+1, and also last -> first, even in the "once" modes 1 and 2):
   t = projection of (ped position - point i) on the segment direction. If 0 < t < segment length, the
   distance from the ped to the closest point on the segment is d (squared, 3D). The segment is chosen when
   d < best^2, where best is the *squared* distance of the previous candidate (**(original bug)**: a
   squared distance is compared with a squared squared distance; with the start value of 3.4e38 the first
   segment always wins, and later ones win only when they are not farther than the square of the best
   squared distance). The chosen index is the **end** point of the segment.
2. If no segment qualified: the nearest point wins with the same squared-squared comparison.
Mode 0 keeps the current index (0 at first). Then the sub-task for that index is made as in the table.

**Next sub-task** (current sub-task finished): leave car -> if the ped is still in a vehicle end, else
start over (first sub-task logic). Stand still (203) or none (200) -> end. Go to point (900) at the last
point without option C -> end. Anything else: index + 1, pick the sub-task as in the table (so a 903 at the
last point leads to the lap logic).

**Control (every frame)**: leave car runs undisturbed. The task ends when the ped's stuck counter (a counter
in the ped's intelligence, compared with 30 by several follow tasks) is above 30, or the list is empty.
With the restart flag it starts over. With option B the slow-down below is applied.

**Corner slow-down (option B)** only for move states above walk (jog 5, run 6, sprint 7): whenever a point
is chosen, the turn at that point is measured: u = unit XY direction previous point -> this point, v = unit
XY direction this point -> next point, dot = u.v. Previous point: the point before (for index 0: the last
point if a lap has passed, else the ped's position; for a 1-point route the point itself; mode above 3:
(0,0,0)). Next point: the point after; for the last point in modes 0-2 the point before it; mode 3 the first
point; 1-point route the point itself. If dot < 0.707: factor = clamp(1 - (dot + 1) / 1.707, 0, 1); slow
amount = factor x 3.0 (sprint) or factor x 1.5 (run, jog); slow distance D = 5.0 m (sprint) or 4.0 m. A
slow-down is "pending". While pending and the ped is within D of the target point (3D), the go-to-point is
replaced by go to point fine (926) and each frame its speed is set to
max(walk speed 1.0, move speed - amount x (0.5 + 0.5 cos(pi x d^2 / D^2))) with d the 3D distance to the
point. After the corner the next go-to is a 926 too ("departure": same formula against the previous point
and the amount of the previous corner) until the ped is farther than D from the previous point, then a
plain 900 again. Speed -1 from the formula means "outside the radius". The test that starts a slow-down
accepts speed >= 0 **[V]**. Corner state is cleared when the route ends or a "none" sub-task runs.

**Abort**: passes abort requests to its sub-task, with two extras. A **leisurely** (0) request empties the
route (so the task ends after the sub-task stops). If the event is a vehicle collision (1) or "potential
walk into vehicle" (56), the route has a following point, and the sub-task is 900 or 926: when the vehicle's
speed is below 0.125 per frame-unit (squared speed < 0.015625) and the vehicle blocks the sub-task's target
point (a vehicle-shape test with the sub-task's radius, [?] details), the sub-task's radius is set to the
2D distance between ped and vehicle (so the ped counts as arrived and walks on) **[V]**.

### Follow node route (906)

Complex task. **[V]** for the flow, route building and timer; **[?]** for the path search itself
(see paths/routing.md).

Walks a ped to one target position along ped path nodes, then stands there. Parameters: move state; target
position; **tolerance** r1 (stand-still radius at the end); **slow-down distance** r2; **height-change
threshold** r3 (metres); option A ("skip the 'route leads away' cut", see 3); time limit in ms (-1 = none);
option B (smooth corners, same as in follow point route (905)). Defaults used by callers (patrol route,
go to point any means): r1 0.5 or the caller's radius, r2 3.0, r3 2.0, A false, time -1, B true.

**Route building** (first sub-task, and again whenever the target is changed from outside; a changed target
sets the "restart" flag so the next frame starts over):
1. Ground height is looked up at the target (x, y) from z + 1.0; if found the stored target z becomes
   ground + 1.0.
2. "Walk straight" test: the ped has no path nodes if the 3D distance ped -> target is within the ped's
   follow-node distance (a per-ped value from its intelligence) and either the ped has a flag that skips the
   test or a walkability probe along the line (with height tolerance r3) succeeds. Otherwise the path
   finder returns a node list of **at most 8 path nodes** from the ped to the target (ped network).
3. Unless option A: if the list is non-empty and 2D distance(target, first node) > 2D distance(target, ped)
   + slack, the list is dropped (walk straight). slack = **3.0 m** when |ped z - target z| < r3, else
   **50.0 m**.
4. Not in an interior: for each node in order, "walk straight from this node (z + 1.0) to the target"; at
   the first node where it works the list is cut after that node. In an interior: if the first node belongs
   to another interior than the ped's, the route is searched again from the interior's own node [?].
5. The node list becomes a **point list**: node coordinates (stored as 1/8 m) as they are (no height
   offset), then the target appended. The list holds 8 points, so if the nodes plus the target exceed 8
   the target is dropped and the route is "incomplete" **[V]**. Complete route = flag "reaches target".

**Sub-task choice for point index i of n points**: complete route: i = n -> finished; i + 1 = n -> go to
point and stand still (903) with radius r1 and slow-down r2 (no extra parameters); else go to point (900)
radius **0.5**. Incomplete route: always go to point (900). With option B a 900 can become 926 (see 905).
First sub-task: starts the time limit (when time >= 0, **every time the first sub-task is built**, so a
restart gives the full time again); if option B resets the corner state; if the ped is in a vehicle first
leave car (704); else route is built and index 0 chosen.

**Next sub-task**: if the time limit is running and has run out and the sub-task is stand still (203): the
ped is put at the target and the task ends. Leave car -> if still in the vehicle end, else start over.
Complete route: after 903 index + 1 (then end), after 900/926 index + 1 and the current node is updated;
other sub-task types end the task. Incomplete route: when the point list is used up the target is set again
(forced), which rebuilds the route from where the ped is, and the task starts over; else index + 1.

**Control**: if the restart flag is set (and the sub-task is not leave car) start over. **Time limit** (when
set): when it has run out and the sub-task is not stand still, the sub-task is asked to stop (urgent); if it
refuses nothing happens this frame; if it stops, the ped is **put at the target position** and a stand still
(203) with time 0 replaces it (next step then ends the task and puts the ped there again). The limit is
paused by the stop-timer hook: any event whose type is not in the list {1, 2, 3, 4, 5, 6, 12, 13, 33, 44,
46, 56, 59, 60, 67, 74, 93} (collision, walk-into and similar short events; see ai/events.md) stores the
remaining time (limit minus time already run) and the clock restarts on the next check; events in the list
leave the clock running. With
option B the corner slow-down of 905 applies, differences: the floor of the speed is **walk speed + 0.75**
(not walk speed) and only 900 is replaced by 926 (903 is not).

**Abort**: passes to the sub-task; same vehicle-collision radius trick as 905 (vehicle events 1 / 56 when the
sub-task is 900/926 and the point is not the last).

### Seek entity (907)

Complex task. **[V]**.

Walks or runs a ped to an entity and keeps following it. One task type, four variants that differ only in **where the target point is** (the "position calculator", below). Everything else is shared and described once here. The task is used by many callers (group followers, police, kill-ped and destroy-car tasks, gang tasks, script commands, formation and partner tasks).

**Parameters** (the same for all four variants): entity to seek; time limit (ms, -1 = none); re-plan interval (ms); arrival radius; second radius; route height threshold; two flags ("tired after the limit", "face the entity when arrived"). Defaults inside the task: third radius 0, move state run (6), the "target moves" flag off. Typical callers pass: limit 50000 ms (also 20000, 30000, 999999), re-plan 1000 ms, arrival radius 1.0 (0.5 to 6.0 occur), second radius 2.0, route height threshold 2.0, both flags on. **[V]** for the formation, aiming, footsteps users; **[D]** for the other callers.

The second radius is handed on as the "slow-down distance" of Follow node route (906) and as the "move-state radius" of Go to point and stand still (903). The route height threshold is handed to the route task unchanged (its meaning belongs to that task). **[V]**

**Distances.** Every distance test of the task is 2D (height ignored), compared as squared distances. The point tested is the calculator's point (not the entity's own position, except for the standard calculator, which is the same).

**Sub-tasks used**

| Sub-task | When |
|---|---|
| Tired (219), 1000 ms | no entity (at start); after the time limit when the "tired after the limit" flag is set |
| Leave car (704) | ped is in a vehicle at start |
| Car drive for a time (719), 2000 ms | after Leave car, when the ped is no longer in a vehicle (odd, but exactly what the code does; it just restarts the seek afterwards) |
| Sequence (244): [Turn to face entity or coord (920)] + Stand still (203, 100 ms) | already within the arrival radius at start |
| Follow node route (906) | the normal way to get to the point |
| Go to point and stand still (903) | only when the "third radius" is set and the ped is within it |
| Turn to face entity or coord (920), tolerance 0.5 rad, rate 0.2 | arrived, and the "face the entity when arrived" flag is on |
| Stand still (203), 2000 ms | after attaching to a boat (see Boat boarding) |

Turn to face entity uses 0.5 and 0.2 as its two parameters (meaning belongs to 920).

**First sub-task**
1. The re-plan timer is started (length = re-plan interval). If the time limit is not -1, the limit timer is started (length = limit).
2. No entity: Tired (219).
3. Ped is in a vehicle: Leave car (704).
4. Compute the point. If the ped is closer than the arrival radius (strictly): set an "arrived" flag in the task (nothing on this page reads it), set the ped's move state to still (1) and use the Sequence (244) above (turn only when the face flag is on).
5. Otherwise: if the third radius is 0, or the ped is farther than it, use Follow node route (906) to the point; else Go to point and stand still (903) to the point. Both get the task's move state, arrival radius and second radius (the route also the height threshold). In the 903 case the "target moves" flag is copied into that sub-task.

**Next sub-task** (when the current sub-task ended)
- No entity: the task ends.
- After Follow node route (906) or Go to point and stand still (903): recompute the point; if the ped is farther than the arrival radius (<= counts as arrived here, unlike step 4 above), pick 906 or 903 again by the third-radius rule (906 if the third radius is 0 or the ped is beyond it, else 903); else set the "arrived" flag; if the face flag is on, use Turn to face entity (920), else the task ends.
- After Sequence (244) or Turn to face entity (920): the task ends.
- After Tired (219): run Stand still once on the ped (infinite duration, one step; no new sub-task) and the task ends.
- After Stand still (203): if the ped is attached to something (boat boarding), Stand still 2000 ms again; else restart with the first-sub-task rules.
- After Leave car (704): if the ped is still in a vehicle the task ends; else Car drive for a time (719).
- After Car drive for a time (719): restart with the first-sub-task rules.

**Control sub-task** (every frame), in this order
1. *Boat boarding (group members only).* If the entity is a ped in the same group as this ped, and the entity is not submerged [?] and stands on or touches a vehicle of vehicle type 5 (a boat [?]) that this ped also stands on or touches: if this ped is not attached to anything and the current sub-task is not Stand still, and the sub-task agrees to an urgent abort, attach the ped to that boat at a spot 0.25 m from the ped towards the boat's centre (ground-adjusted [?]), with an attach "heading" argument of the facing angle truncated to a whole number of radians **(original bug)**, tolerance 0.2, and the ped's current weapon type; the new sub-task is Stand still 2000 ms. If this ped is already attached but the boat condition no longer holds, it is detached. **[V]**, the attach function itself is outside this page.
2. *Limit and re-plan, only while the sub-task is a route (906) or go-to (903).*
   - No entity: abort urgently; if it agrees, the task ends.
   - Limit timer set and expired (start + length <= now; a timer marked "reset" first restarts from now): abort urgently; if it agrees, then the task ends (or Tired 1000 ms when the "tired after the limit" flag is set); if not, nothing else happens this frame.
   - Else re-plan timer set and expired (same rule): restart it (length = re-plan interval), recompute the point and the 2D distance, then
     - sub-task is 906: if the third radius is not 0 and the ped is nearer than (third radius - 1.0): abort urgently and, if it agrees, switch to 903 with the new point; otherwise give the route task the new point and radii (no force). 
     - sub-task is 903: if its "no retarget" flag (bit 4 of its flag byte; meaning unknown [?]) is set, nothing; else if the third radius is not 0 and the ped is farther than (third radius + 1.0): abort urgently and, if it agrees, switch to 906; otherwise give 903 the new point, radius and second radius.
3. *Speech.* If the entity is the player ped, and this ped is in the player's group, and its move state is run (6), sprint (7) or 5, and ((ped's random seed, 16 bit) + frame counter) AND 0x3fff == 0: the ped says sound 91 (0x5b), volume 1.0. That is about once per 16384 frames per ped.
4. The result is the current sub-task unless step 1 or 2 replaced it or ended the task.

**Abort requests** (identical for all four variants). If the urgency is leisurely (0): the time limit is set to "none" and the limit timer is armed with start = now and length 0xFFFFFFFF, which makes it expire at the next control step (start + length wraps to start - 1); so a leisurely abort ends the seek on the next frame, via step 2 (with Tired 1000 ms if that flag is set). In every case the request is passed to the sub-task; if the sub-task says yes, the re-plan timer is rearmed with length 0 (re-plan at once). The answer is the sub-task's answer. **[V]**

**Other facts**
- Changing the arrival radius from outside (used by Follow leader in formation (913) and some event handlers) stores the new radius and arms the re-plan timer with length 0 when the value really changed. **[V]**
- Cloning a seek task always sets the "face the entity" flag on, whatever the original had **(original bug)**; time limit and re-plan interval are copied, the timers are not (the clone starts a fresh limit). It copies move state, "target moves" flag, third radius, calculator data. **[V]**
- The task only holds a reference to the entity (cleared when the entity goes away); control then treats it as "no entity".
- The move state handed to the sub-tasks is the task's own (default run 6; formation, partner and train users set sprint 7); the seek never changes it. Walking near the target is the sub-task's business: Follow node route (906) uses the slow-down distance (second radius); Go to point and stand still (903) uses the second radius as its "move-state radius" (its page gives the walk/run/sprint rule). **[V]** for what the task passes. Whether any caller sets the third radius to a non-zero value was not established (constructor sites showed no such store nearby); if none does, the seek always uses Follow node route (906) and never Go to point and stand still (903). **[?]**

**Position calculators** (what "the point" is). All are called with the seeking ped and the entity.

| Variant | Point | Mark |
|---|---|---|
| Standard | the entity's position (matrix position; the stored placement position when it has no matrix), unchanged, no obstacle step | **[V]** |
| Fixed position | a stored position (initially 0,0,0; callers set it, for example Investigate disturbance) passed through the *obstacle step* below. The entity is only used for the other checks (existence, group, player). | **[V]** |
| Radius and angle offset | take the entity's forward vector (matrix) or, without a matrix, (-sin h, cos h) of its stored heading h; angle a0 = LimitAngle(heading angle of that vector); a = LimitAngle(offset angle + a0) (radians, positive = to the left); point = entity position + radius * (-sin a, cos a, 0); then the obstacle step. Radius and angle are 0 until a caller sets them. | **[V]** |
| XY offset | entity position + offset (x, y, z), the offset in world axes (**not** turned with the entity); then the obstacle step. Offset 0,0,0 until set. | **[V]** |

*Obstacle step* (shared by three of the calculators): if the point is within 50 m (2D) of the ped, it is pushed out of the outlines of nearby vehicles and peds (those within 5 m of the point, from the ped's two nearby-entity lists of 16 entries) and then moved back towards the ped in 0.35 m steps, at most 15, while the ped could see it. **[D]**.

Seek entity (907) is the task that Follow leader in formation (913), Seek entity aiming (933) and Follow ped footsteps (936) use as their main sub-task.

### Flee from point (908)

Complex task. **[V]** for the flow, the timers and the target-point formula.

The ped runs away from a fixed point in short legs of random length and then rests. It is the simple,
"dumb" flee: it picks a target near the ped, never looks at paths (compare "Smart flee from point (910)").

Parameters: the point to flee from (x, y, z), a scream flag, the safe distance (m), the time limit (ms;
-1 = none). The time limit starts when the task object is created, not when it first runs.

Sub-tasks (move state is always sprint (7); the arrival radius of a go-to-point is 0.5 m):

| Situation | Sub-task |
|---|---|
| First (ped not in a vehicle) | Go to point (900) to a new **target point** (below) |
| First, ped is in a vehicle | Leave any car (714): delay 0 ms, "sensible" leave on, force off |
| After leave-car ends | new target point, then go to point (900) |
| After a go-to-point (900) ends | new target point. If the new target is **farther than the safe distance** from the flee point: go to point and stand still (903) to it (radius 0.5, stand-still radius 2.0). Otherwise another go-to-point (900) |
| After go-to-point-and-stand-still (903) ends | the **tired sequence** (below) |
| After the tired sequence ends | nothing: the task ends |

Tired sequence (type 244, a sequence): play the animation `flee_lkaround_01` of group `ped` (blend 4.0) as
a run-animation task, then the tired task for 2000 ms (animation `idle_tired`). **[V]** for the order and the
2000 ms; the name `flee_lkaround_01` is animation ID 165 of the ped group's name table.

Target point (new on every leg): take the horizontal vector from the flee point to the ped, normalise it
(z = 0). Draw two uniform random numbers r1, r2 in [0, 1] (each rand / 32767). Angle a = 0.66 * r1 - 0.33 rad
(about +-18.9 degrees); distance factor s = 3 + 3 * r2. The offset is
`X = (vx * cos a + vy * sin a) * s`, `Y = (vx * cos a - vy * sin a) * s`; the target is the ped's position plus
this offset (z = the ped's z). **(original bug)** This is not a rotation: Y should use `vx * sin a + vy * cos a`.
A faithful engine keeps the formula as given: when fleeing along +y the target is only about 0 to 2.8 m away
(and slanted), along +x it is about 4.0 to 8.5 m away on the diagonal.

Control (each frame, only while the sub-task is go-to-point (900) or go-to-point-and-stand-still (903); in any
other sub-task it keeps the sub-task and, if a look-at is active, aborts it with a 250 ms blend):
1. If the scream flag is set the ped says speech context 347 (second parameter 0.1) every frame (the speech
   system limits how often it plays).
2. If a "new flee point" flag is set (see below): clear it, restart the time limit (start = now, length = the
   limit), and ask for the **first sub-task** again (leave-car or a new go-to-point). This replaces the current sub-task.
3. Otherwise, if the time limit is running and has elapsed (start + length <= now): replace the sub-task by the
   tired sequence (which ends the task).
4. If the ped has no look-at active: with probability about 6 % per frame (floor(100 * r) <= 5, r = rand / 32768) start a
   look-at at the flee point: 2000 ms, head+torso off, speed 0.25, blend 500 ms, priority 3.

Other: setting a new flee point (position or safe distance different) stores them and raises the "new flee point"
flag; the scream flag is always overwritten. Abort: a leisurely request sets the time limit to "elapsed" (the
ped will finish by going tired); every request, any urgency, is passed to the sub-task and its answer is returned.
Clone copies point, scream flag, safe distance and the time limit.

### Flee from entity (909)

Complex task. **[V]**.

The ped flees from an entity (usually a ped) by running "Flee from point (908)" from the entity's position
and refreshing that point when the entity moves.

Parameters: the entity (a weak reference; the task ends if it disappears), scream flag, safe distance (m),
time limit (ms), position check period (ms), position change tolerance (m).

1. First sub-task: record an "interesting event" of kind 13 for the ped. If the ped has no look-at active, look at the
   entity for 3000 ms (head+torso on, speed 0.25, blend 500 ms, priority 3; the "bone" parameter is 5 if the entity
   is a ped, else -1). Start the position timer (length = check period). Store the entity's position.
   Sub-task = Flee from point (908) with that position and the scream flag, safe distance, time limit.
2. Create next sub-task: nothing. The task ends when the flee-from-point sub-task ends.
3. Control, every frame: if the entity has gone, ask the sub-task to stop (leisurely) and keep it. Otherwise,
   while the sub-task is 908 and the timer runs: once the period has elapsed, measure how far the entity is from the
   stored position. If farther than the tolerance (strictly, compared as squares): restart the timer, store the new
   position, give it to the sub-task (new flee point, same safe distance, scream flag) and add the global
   event "seen panicked ped" (65) for this ped. If not farther the timer is **not** restarted, so the check
   repeats every frame until the entity has moved.
4. Abort requests pass to the sub-task.

### Smart flee from point (910)

Complex task. **[V]** for the control, the end tests and the creation rules.

The ped flees along path nodes in one of eight compass directions, using "wander, flee variant (912)" as the
moving sub-task, away from a point, until it is far enough or time is up.

Parameters: the point, scream flag, safe distance (m), time limit (ms, -1 = none; the timer starts when the
task is created), a move state (default and normal: sprint (7); the entity-level tasks overwrite it).
The task remembers the ped's position when it first ran (the **start position**).

**Flee direction**: an integer 0 to 7 from the vector (ped - flee point), horizontal: the compass bearing
clockwise from +y, rounded to 45 degree sectors: 0 = +y, 1 = +x+y, 2 = +x, 3 = +x-y, 4 = -y, 5 = -x-y, 6 = -x,
7 = -x+y. Each sector is 45 degrees wide centred on its direction (sector k covers bearing 45k - 22.5 to 45k + 22.5).

| Situation | Sub-task |
|---|---|
| First, ped in a vehicle | Leave any car (714), delay 0, "sensible" off, forced on |
| First, otherwise | Wander, flee variant (912): move state, direction (computed as above), flag 0, 0.5 |
| After leave-car ends | recompute the direction from the ped's current position, then wander flee (912) |
| After stand-still (203) ends | a sequence (244) only when the move state is 6 (run): `flee_lkaround_01` then tired 2000 ms; with any other move state the task ends |
| After wander flee (912) or the sequence ends | nothing: the task ends |

"Stand still" here is a stand-still task of 0 ms, blend 8.0. Whenever the task creates it, it first tells
the ped's default task (primary slot 4), if that is a wander flee (912), to take over the current sub-task's
path nodes and direction, so the ped goes on wandering the same way afterwards.

Control (each frame):
1. If the sub-task is not wander flee (912): abort an active look-at (250 ms blend) and keep the sub-task.
2. Scream flag set: speech context 347 (second parameter 0.1), every frame.
3. Copy this task's move state into the wander flee sub-task.
4. **If the flee point was changed** (flag set by "set flee position", which stores point and safe distance when
   either differs): clear the flag, restart the time limit if one runs, recompute the direction from the ped to the
   new point and, if it differs, store it and tell the wander sub-task (it then re-picks nodes). Nothing else is
   tested this frame.
5. Otherwise, **time limit** elapsed -> stand-still sub-task. Else, **distance end test**: the ped is farther than
   the safe distance from the flee point **and** farther than the safe distance from the start position
   (both strict, compared as squares of 3D distances) -> stand-still sub-task.
6. If the move state is run (6), the ped has no look-at active, and with probability about 6 % (floor(100 * r) <= 5):
   look at the flee point: 2000 ms, speed 0.25, blend 500 ms, priority 3, no entity.

Abort: leisurely sets the time limit to "elapsed"; every request goes to the sub-task, its answer is returned.
Clone copies point, scream flag, safe distance and the current time limit, **not** the move state.

### Smart flee from entity (911)

Complex task. **[V]** for the flow; **[D]** for the unused stand-still option.

Wraps Smart flee from point (910) around a moving entity.

Parameters: the entity (weak reference), scream flag, safe distance (m), time limit (ms), position check period
(ms), position change tolerance (m). Move state field: starts at sprint (7); the subclasses below change it.
Typical values from the event responses: scream on, safe distance 60 m, time limit 1 000 000 ms, check period
1000 ms, tolerance 1.0 m (one caller uses a 15 m safe distance).

1. First sub-task: nothing (task ends at once) if the entity is gone. Otherwise record an "interesting event" kind
   13 for the ped; if the ped is **not in a vehicle** and has no look-at active, look at the entity for 3000 ms
   (priority parameter 5 if the entity is a ped, else -1; speed 0.25; blend 500 ms; priority 3). Then create
   Smart flee from point (910): start the position timer (length = check period), store the entity's position,
   point = that position with the scream flag, safe distance, time limit.
2. Create next sub-task: if the entity is present and the sub-task was a stand-still (203), a new Smart flee from
   point (910) as above; otherwise nothing, so the task ends when the sub-task (910) ends. (The factory also knows a
   random stand-still of 0 to 50 ms, but nothing uses it.)
3. Control: entity gone -> ask the sub-task to stop (leisurely) and keep it. While the sub-task is 910: copy this
   task's move state into it; once the check period has elapsed, if the entity is farther than the tolerance from
   the stored position: restart the timer, store the new position, give it to the sub-task (changing its flee
   point), and only if the move state is above 4 (jog, run or sprint) add the global event "seen panicked ped"
   (65). Same "repeat every frame until moved" behaviour as Flee from entity.
4. Abort requests pass to the sub-task. Clone copies all parameters and the move state.

### Wander (912)

Complex task. **[V]**

The ambient walk of pedestrians: walk from pedestrian path node to path node, choosing at each node
the link most in line with a compass direction, sometimes turning at junctions, stopping at
pedestrian lights and road crossings. All eight wander variants share task type 912 and this
behaviour; they differ in a **wander type** number and in what they look for while walking (the
*scan*, below).

Parameters: move state; start direction (compass octant 0–7); a **sensible** flag (random turns at
junctions, lights and crossings are used only when it is set); arrival radius of each go-to (0.5 m
for every variant except gang, which takes it as a parameter). State: the previous node and the next
node (both start empty), the current direction, and three flags: *restart* (set when another task
changes the direction from outside), *take over* (set when the nodes were copied from another
wander task), *blocked* (set by the blocked-node scan).

| Wander type | Variant | Created for | Sensible | Scan |
|---|---|---|---|---|
| 0 | standard | every ped type not listed below | yes | gang members, chat partners, valuable cars |
| 1 | cop | ped type 6 (cop) | yes | car alarms, stolen police cars, criminals |
| 2 | medic | ped type 18 (medic) | yes | none |
| 3 | criminal | ped type 20 (criminal) | yes | cars to steal |
| 4 | gang | (created by gang tasks; time parameter) | parameter | none |
| 6 | flee | the flee tasks ([wander, flee variant](#wander-912)) | no | none |
| 7 | prostitute | ped type 22 (prostitute) | yes | as standard, plus clients |

**Default wander for a ped type** **[V]**: the variant from the table, move state walk (4), sensible,
random start direction 0–7 (the special types use the "random integer in a range" helper; the
standard one takes `(rand() & 0xFFFF) / 32768 × 8`, truncated; see [core/random.md](../core/random.md)).

#### Wander node point **[V]**

The go-to target for a node is the node position plus the ped's personal lane offset: with the
ped's 16-bit random seed *s* and the node's width byte *w*,

    x = node.x + ((s & 15) − 7) × w × 0.00775
    y = node.y + (((s >> 4) & 15) − 7) × w × 0.00775
    z = node.z + 1.0

(node position in metres; the formula is the one of [formats/path-nodes.md](../formats/path-nodes.md),
*Width*). A node that is empty or whose area is not loaded gives (0, 0, 1). A ped keeps the same
offset for its whole life, so each ped walks its own line along the pavement.

#### Choosing the next node **[V]**

The path system's wandering query ([paths/routing.md](../paths/routing.md)) takes the ped position,
the previous node, and a direction octant *d*, and returns the next node and the octant of the link
it chose:

1. **Start node** = the previous node, unless it is empty or the ped is farther (3D, strictly) than
   max(node width / 8, 7.0) m from it; then the pedestrian node closest to the ped (search radius
   999999.875). The query writes the start node back as the new *previous* node. If the start
   node's area is not loaded: next = empty, octant 0, stop.
2. Among the start node's links whose node's area is loaded, skipping nodes that are *switched off*
   (byte 24 bit 5) when the start node is not, and *don't wander* (byte 25 bit 2) when the start node
   is not: for each link compute the horizontal unit vector *e* from the start node to the linked
   node and the score `e.x × sin(d·π/4) + e.y × cos(d·π/4)`. Starting from −999999, a link whose
   score is **greater than or equal to** the best so far becomes the best: on a tie **the last**
   link wins.
3. The returned octant comes from the chosen *e* (x east, y north): if e.x ≥ 0: e.x > 2|e.y| → 2
   (east); else e.y > 2·e.x → 0 (north), e.y < −2·e.x → 4 (south), otherwise 1 (north-east, e.y > 0) or
   3 (south-east). Mirrored for e.x < 0: 6 (west), 0, 4, 7 (north-west) or 5 (south-west).
4. No link chosen: next = start node, octant 0.
5. **Dead end**: if the result equals the previous node the caller passed in, the next node becomes
   the first link of that node whose area is loaded (the octant is not changed).

#### Random turns **[V]**

Before the first sub-task and after each reached node the wander may change direction, at most once
per frame: only if the sensible flag is set and the next node has 3 or more links. With
`r = (ped random seed + frame counter × 3) mod 100` (unsigned): r > 90 → candidate = (d + 6) mod 8
(a left turn of 90°); 80 < r ≤ 90 → candidate = (d + 2) mod 8 (a right turn); otherwise no change.
A trial query is run with the candidate; the candidate is kept only if
`max(o, d) − min(o, d) ≤ 3`, where *o* is the octant the trial returned and *d* the old direction.
This difference is **not** taken round the circle: octants 7 and 0 count as 7 apart **(original
behaviour)**. Because the "random" number depends on the seed and the frame counter, two peds with
the same seed at the same frame turn the same way.

#### Sub-tasks **[V]**

First sub-task: a ped in a vehicle gets Leave car (704). Otherwise: random turn, query, then Go to
point (900) to the node point with the wander's move state and radius.

Next sub-task, by the sub-task that finished:

| Finished | Next |
|---|---|
| Go to point (900) or a sequence (244) | If *blocked* is set: clear it, Scratch head (421). Else: random turn; query. If the new next node equals the node the ped just came from (it turned back): a sequence of Stand still (203) 500 ms, the `roadcross` animation (ID 4 of the ped's group, blend 4.0), Scratch head (421), Go to point to the node. If either node is invalid or both are the same node: Scratch head. With the sensible flag, if the link from previous to next node has the **pedestrian traffic light** link flag: Observe traffic lights and achieve heading (225) with 2000 and the heading from the ped to the next node point; else if it has the **road crossing** link flag: Cross road look and achieve heading (227) with the same arguments. Otherwise Go to point to the next node point. |
| Observe traffic lights (225) or cross road (227) | Go to point to the next node point. |
| Scratch head (421) | Direction + 1 (no wrap: it can reach 8, which points north like 0 **(original quirk, harmless)**); query; if both nodes valid and different, Go to point, else Scratch head again. |
| Leave car (704) | Still in a vehicle: Car drive timed (719) for 2000 ms. Else the first sub-task. |
| Car drive timed (719) | The first sub-task. |
| anything else | Nothing: the wander ends. |

Control sub-task, every frame:
1. Sub-task Leave car (704) or Car drive timed (719): keep it.
2. *Restart* set and sub-task is Go to point: clear it, forget both nodes, return a new first sub-task.
3. *Take over* set and sub-task is Go to point: clear it, retarget the go-to to the node point
   (radius 0.5). Otherwise: the blocked-node scan, then the variant's scan.
4. Sub-task Go to point: copy the wander's move state into it; if the move state is walk or slower,
   the ped is asked to say speech context 45 with probability argument 0.1 (every frame; the speech
   system decides, see audio/speech.md).
5. Stuck counter above **30** and the sub-task agrees to an urgent abort: Scratch head (421).

Aborts: the default of complex tasks (passes requests to its sub-task).

**Blocked-node scan** **[V]**: only while the sub-task is Go to point and the next node is valid. The
next node is *blocked* when its node point is within 3 m of the ped (2D, distance² ≤ 9.0) and within
(bounding-sphere radius + 1.0) m (2D) of the closest ped found by the ped's ped scanner, or else of
the closest vehicle of its vehicle scanner. Then the go-to gets a leisurely abort, and a trial query
from the current direction is made; if that node is blocked too, or is the node the ped came from,
the *blocked* flag is set (so the next step is a Scratch head).

#### Scans of the variants

All scans that run on a timer use a 50 ms interval, started on their first call.

- **Standard** **[V]**: every 50 ms, once the game time has reached a "next scan" time, try in order
  and stop at the first success:
  1. *Gang members*: only if the ped is not in a group. A scanned ped that is on the same side of the
     next node point (raised 1 m) as the ped (dot product of the two offsets > 0), within 5 m of that
     point, and leads a group with at least one follower → event "acquaintance ped: dislike" for the
     ped, with response task 940.
  2. *Chat partners*: only if the ped stands on pavement, its move state is walk or slower, the
     player is not in a vehicle moving faster than 10 m/s (speed² > 0.04 in metres per 1/50 s step), the game is
     not "very busy" and the player is not in a special area. A scanned ped on pavement whose active
     primary task has the same task type, where neither ped has task 1204 or 1215 nor a pending event
     19, that both are willing to chat with (neither is a cop (6), a criminal (20), a player, or a gang
     ped (types 7–16), and they respect or like each other), within 10 m, in front of the ped
     (dot > 0) while the ped is in front of it (dot < 0), with a clear line of sight → a "chat
     partner" event for each.
  3. *Valuable cars*: a scanned vehicle that is not the ped's own, worth more than 40000, with more
     than 500 health, within 5 m, in front of the ped and in sight → a "sexy vehicle" event.

  A success sets the next scan time to now + 100000 ms on each ped involved whose active task is a
  wander of the same wander type.
- **Criminal** **[V]**: the first call sets the next scan time to now + random(0…1) × 30000 ms; then
  every 50 ms after it: the nearest scanned vehicle the ped could steal → next scan = now + 30000
  ms, and with probability 0.2 an event "vehicle to steal" for it.
- **Cop** **[V]**: not while the sub-task is the police
  pursuit (1103). Every 50 ms: once the game time has passed a time field (no code that sets it was found, so it
  stays 0 and the test always passes **[?]**), *car alarms* (the player is in an automobile
  whose alarm is sounding, whose control status is not 5 and with one more vehicle value
  equal to 0 **[?]**, within 20 m (3D), no line of sight needed → the player's wanted level is raised to 1) and *stolen police
  cars* (an unwanted player in a vehicle that has the police-vehicle flag, at any distance → wanted level 1); once past the
  "no criminal scan" time, *criminals*: a scanned gang ped (types 7–16), or a criminal (20) other
  than the last one chased, running the same task type, within 10 m, in front and in sight → a
  "ped to chase" event for the cop and a "ped to flee" event for that ped; no criminal scan for
  30000 ms.

  The cop variant also changes the sub-tasks for peds of type 6: first sub-task: a cop marked "do not
  pursue" stands still (looped, so for ever); if the player is wanted and the wanted system lets this
  cop join, police pursuit (1103); if the cop has a stored go-to-and-stand-still task, a copy of it;
  else the wander's first sub-task. Next sub-task: "do not pursue" → nothing; after the pursuit, a
  3000 ms timer starts and the stored task (copy) or the wander's first sub-task follows; a stored
  task of the type already running → nothing; else the stored task's copy or the wander's next
  sub-task. Control: when the cop should pursue, the 3000 ms timer is over and the sub-task agrees
  to an urgent abort → police pursuit; a pursuit is kept; without a stored task, the wander's control.
- **Prostitute** **[V]**: the standard scan, then every 2000 ms: if
  no cop is among the scanned peds, every scanned ped that is a player driving a vehicle, other than
  the last client, whose vehicle is worth more than random(0…1) × 50000 and moves slower than
  2 m/s (speed × 50, squared, < 4.0) and who passes a further test gets an "acquaintance
  ped: respect" event with response task 1309.
- **Medic, gang, flee**: no scan. The gang variant has a timer that runs out after its time
  parameter (read by the gang tasks).

### Follow leader in formation (913)

Complex task. **[V]**.

A group member keeps a fixed offset from the group leader. Parameters: the group, the leader, the offset (x, y, z; z unused), max distance (callers: -1 from Follow leader any means (923)). The offset can also be taken from the group's follower-offset table by a slot number and a flag (see ai/groups.md for the formation offsets themselves). The task stores a move state 4 that nothing reads.

The sub-task is almost always a Seek entity (907) of the XY-offset kind created like this: entity = leader, limit 50000 ms, re-plan 1000 ms, arrival radius 1.0, second radius 2.0, route height threshold 2.0, "tired" flag off, "face the entity" flag on, offset = the formation offset (world axes), move state **sprint (7)**. **[V]** I call this "a formation seek".

| Sub-task ended | Next |
|---|---|
| formation seek (907) | leader's move state still (1) or none (0): Stand still 500 ms; else a new formation seek |
| Stand still (203) | a formation seek |
| Leave car (704) | a formation seek |
| Pause (202) | Pause 2000 ms again |
| Car drive (709) | a formation seek |
| Enter car as passenger (700) | restart with First |

**First sub-task:** the ped is in a vehicle: if the leader is in the very same vehicle, Car drive (709) for that vehicle; else Leave car (704). Not in a vehicle: a formation seek.

**Control (every frame)**
1. No leader: the task ends.
2. Sub-task is Car drive (709): keep it.
3. Leader in a vehicle:
   - sub-task is a seek (907): set the seek's arrival radius to the bounding radius of the collision model of the leader's vehicle (through the "change the arrival radius" call of 907). If the max distance is > 0 and the ped is farther from the leader than it (squared compare): leisurely abort of the seek; if it agrees, run Stand still once and replace it with Pause 2000 ms.
   - sub-task is Stand still (203) and the ped belongs to no group: if the ped is inside the bounding radius of the leader's vehicle (squared 3D distance compared with the squared radius): when the vehicle has a free passenger seat (passenger count < maximum) and a leisurely abort succeeds, replace with Enter car as passenger (700) for the leader's vehicle. If the ped is outside that radius but nearer than the max distance: leisurely abort, then a formation seek.
4. Leader not in a vehicle:
   - sub-task is Enter car as passenger (700): leisurely abort; if it agrees, take the First-sub-task rules (leaves the car or seeks).
   - sub-task is Pause (202) or Stand still (203): if the ped is nearer to the leader than the max distance (3D squared; with -1 this means 1 m), a formation seek.
5. Otherwise the current sub-task.

A sub-task for "achieve heading" towards a random group member (Achieve heading (902); picks a random member, takes the leader if it picked itself, then one time in 50 turns to face it, else keeps its own heading, tolerance 0.5 / 0.2) exists in the task's sub-task factory but nothing in this build asks for it (dead code). **[V]**

Abort: passes requests to its sub-task.

### Go to attractor (915)

Complex task. **[V]**

Walks a ped to the point of a ped attractor (a bench, a shop window, a cash machine; see
[tasks-ped-interaction.md](tasks-ped-interaction.md)) and lines it up there. Parameters: the
attractor, the position, the heading to take there, a float stored but not used by this task
**[?]**, the ped's slot in the attractor's queue, move state.

- First sub-task: an attractor of type 4 makes the ped **run** (6) whatever the move state
  parameter says. If the ped has the "put at attractor" ped flag set (set by the attractor code
  **[?]**), the position's height is first fitted to the ground (ground + 1.0 m when a ground is
  found), the ped is placed there at once with both its current and wanted heading set to the
  heading, and the sub-task is Stand still (203: 0 ms, blend 8.0). Otherwise the sub-task is a
  sequence of Go to point and stand still (903: the position, radius 0.5, move-state radius 2.0) and
  Slide to coord (934: the position, the heading, speed 0.5).
- Next sub-task: tells the attractor manager that the ped arrived at this attractor; if the ped
  has the "put at attractor" flag and is not the head of the attractor's queue, the flag is
  cleared. Then nothing: the task ends.
- Control keeps the sub-task. Aborts are passed to the sub-task.

### Avoid other ped while wandering (917)

Complex task. **[V]**

Started by the event of walking into another ped ([events.md](events.md)): the ped steps round the
other ped (and the peds standing close to it) to a point on a circle round them, then goes on.
Parameters: the ped to avoid, the target point the ped was walking to, move state.

**Avoidance circle** **[V]**: start with a sphere of radius 1.05 m round the avoided ped. A scanned
ped (of the ped's ped scanner; never the avoided ped nor a member of the ped's own group) whose own
1.05 m sphere intersects the current sphere (3D, strict) joins the cluster (at most 16 peds). After
each pass that adds anybody the sphere is rebuilt: centre = mean position of the cluster (x, y, z),
radius = the largest horizontal distance from the centre to a member + 1.05. Repeat until a pass
adds nobody. The centre's height, the start point and the target are then set to the ped's height,
so the detour is flat.

**Detour point** (shared with avoid entity 939) **[V]**:
1. If the target lies inside the sphere, it is moved to the point where the line from the ped,
   in the direction from the start point to the target, leaves the sphere (the *clipped target*).
2. If the line through the clipped target in the direction ped → clipped target does not meet the
   sphere, or meets it farther from the ped than the clipped target, there is **no detour**: the
   detour point is the clipped target.
3. Otherwise the detour point is on the sphere surface: take the point of the line ped → clipped
   target closest to the sphere centre and push it out radially to the surface
   (centre + radius × unit vector from the centre to that point). There is no extra margin.
   A line through the exact centre gives an undefined direction **(original behaviour, unguarded)**.

Sub-tasks:
- First: no ped to avoid → nothing. Remember the ped's position as the start point; compute the
  detour; no detour → end the look and nothing. Else set the ped's "ignore height on go-to" flag
  (go to point (900) then accepts arrival at any height difference), Go to point (900) to the
  detour point, radius 0.5, and start a 2000 ms timer.
- Next: after a Stand still (203), a new first sub-task; otherwise nothing (task ends).
- Control, every frame, in order:
  1. Avoided ped gone: end.
  2. An abort was requested earlier and the sub-task now agrees to an urgent abort: end.
  3. Start the 200 ms re-check timer if it is not running.
  4. Look at the target (*Looking past the target*, name `TaskAvoidOthPed`).
  5. Sub-task is Stand still: keep it.
  6. Stuck counter > 30: Stand still (203) for 500 + random(0…1999) ms, blend 8.0.
  7. Height difference to the avoided ped > 3.0 m: end.
  8. **Same-way walkers**: if the 2000 ms timer has run out, the avoided ped's simplest task is a
     go-to (900 or 926), and the two peds face nearly the same way (dot product of their forward
     vectors ≥ 0.923), compare horizontal speeds (velocity × 50, squared): unless the ped is faster
     (other² + 0.25 < own²), and if the peds are more than 1 m apart, end (the ped just follows).
  9. Horizontal distance² to the avoided ped > 7.25 (2.5² + 1): end (passed it).
  10. Every 200 ms: a ped that is a gang follower (task 1207, when the task was created with that
      option) re-aims at its place in the formation (leader position + its follow offset, see
      [groups.md](groups.md)); recompute the detour; found → retarget the go-to to it (radius 0.5);
      none → end.
- Ending always ends the look-at and clears the "ignore height on go-to" flag.
- Aborts: passed to the sub-task; when it agrees, the look ends and the flag is cleared.

### Go to point any means (918)

Complex task. **[V]**.

Goes to a target position by foot or by car. Parameters: move state; target position; optional vehicle
(referenced); radius; car model id (-1 = none, else a car of that model is created for the ped after 3 s).

| Situation | Sub-task |
|---|---|
| **First**, a vehicle is stored and the ped is in a vehicle | drive to point (710): the stored vehicle, the target, speed -1, 0, -1, -1.0, 0 (the -1 values mean "default") |
| first, vehicle stored, ped not in a vehicle | enter car as driver (701) with that vehicle |
| first, no vehicle, ped is the driver of the vehicle it sits in | drive to point (710) **with no vehicle** (original bug: the stored vehicle is none) |
| first, otherwise | follow node route (906): target, r1 = radius, r2 3.0, r3 2.0, A false, no time limit, B true |
| **Next** after create car and get in (832) | ped in a vehicle: drive to point (710) with the stored vehicle (none when the car was created: original bug); else follow node route (906) as above |
| next after enter car as driver (701) | ped in a vehicle and the ped has a vehicle: drive to point (710) with the stored vehicle; else follow node route (906) |
| next after leave car (704) | go to point and stand still (903): move state, target, radius, slow-down 2.0 |
| next after drive to point (710) | leave car (704) |
| next after anything else | finished |

**Control** (only while the sub-task is the node route (906)): (1) when a model id is set and no timer is
running, a 3000 ms timer starts; when it runs out, create car and get in (832) at the ped's position with
that model replaces the sub-task and the timer restarts for 3000 ms. (2) If the ped is more than **50 m**
(3D, squared distance > 2500) from the target, the closest vehicle found by the ped's vehicle scanner is
taken when it differs from the stored vehicle and the ped may use it (a vehicle-usability test:
rejects some vehicle states, occupied/locked-type cases [?]): it is stored (referenced) and enter car as
driver (701) replaces the sub-task. **Abort**: passes to the sub-task.

### Turn to face entity or coord (920)

Complex task. **[V]**.

Parameters: an entity or a coordinate; change-rate multiplier; heading tolerance (radians). It creates one
sub-task, achieve heading (902), with the heading of the direction ped -> target
(heading = atan2(-dx, dy); a dy of exactly 0 is taken as 0.0001 in that formula), the same
change-rate multiplier and tolerance. In **entity mode** it recomputes the heading every frame and updates
the sub-task's heading, rate and tolerance (if the entity reference has become empty, it holds the ped's
current heading, i.e. stops turning). **Create first**: in entity mode with an empty entity: finished at
once. **Create next**: finished (task ends when the heading is achieved). Coordinate mode: no updating.
**Abort**: passes to the sub-task.

### Seek entity any means (922) (XY offset)

Complex task. **[V]**

Makes a ped *drive* to the entity's point: the ped in a vehicle follows an entity at a fixed world-axis offset. Parameters: entity, re-plan interval (ms), arrival radius (callers: 1000 ms, 8.0 m). Offset starts at 0,0,0 (callers set it). The point is that of the XY offset calculator of Seek entity (907): entity position + offset, then the obstacle step. **[V]**

- First sub-task: compute the point, arm the re-plan timer (length = interval), and use Drive to point (710) with: no vehicle given, the point, cruise speed 30.0, mode 0, a second parameter of -1, arrival radius = the task's radius, driving style 0.
- Next sub-task: never one; the task ends when the drive task ends.
- Control (every frame): no entity: Leave any car (714, delay 0, sensible-leave on, force off) replaces the sub-task. Otherwise, when the re-plan timer (set, with the "reset" rule; start + length <= now) has expired it is rearmed and the sub-task's target point is overwritten with the newly computed point. The result is the current sub-task.
- Abort: passes the request to its sub-task.
- Clone: a new task with re-plan 1000 ms and radius 8.0 whatever the original had (**original bug**), and the offset copied.

### Follow leader any means (923)

Complex task. **[V]**

Like Follow leader in formation (913), but when the leader is in a vehicle the follower drives after it. Parameters: group, leader, offset (x, y, z). Type number 923; created sub-tasks are Follow leader in formation (913) with max distance -1.0, Seek entity any means (922) (re-plan 1000 ms, radius 8.0, the offset, **move state 7 is stored through the wrong object type, sic; harmless because tasks live in oversized pool slots [?]**), Stand still 2000 ms and Car drive for a time (719) 2000 ms.

- First sub-task: Follow leader in formation (913).
- Next sub-task: after 913: the task ends. After Stand still (203) or Car drive for a time (719): if the leader is in a vehicle, Seek entity any means (922); else Follow leader in formation (913). After 922: if the follower is not in a vehicle, Stand still 2000 ms, else Car drive for a time 2000 ms. Anything else: the task ends.
- Control (every frame): no leader: the task ends. If the sub-task is 913 and the leader is in a vehicle, the sub-task is replaced by Seek entity any means (922) (no abort request is made before the replacement; the framework asks the old sub-task to abort).
- Abort: passes requests to its sub-task.

### Track entity (925)

Complex task. **[V]**.

Keeps a ped near a moving entity (a ped or vehicle) inside a distance band, with a smooth speed. Only users found in the executable: Gang hassle vehicle (the vehicle, an offset, sprint allowed, no time, band 10 to 40 m, offset in the entity's frame).

**Parameters:** the entity; an offset (x, y, z); "may sprint" flag; time argument (stored; the timer is never started anywhere in the executable, so the task has no time limit **[V]**, only the clone code reads it); minimum range (the "fine" radius); maximum range; "offset in the entity's frame" flag. The current speed ratio starts at -1 (unset).

**The tracked point** (computed every control frame): the entity's position; plus the offset: if the frame flag is set, the offset is applied along the entity's right axis (x) and forward axis (y), the z of the offset is ignored; if not, x and y are added in world axes (z ignored). If the entity is a ped or a vehicle, its velocity times the frame time step is added (prediction). The 2D squared distance from the ped to this point is kept.

**Speed ratio** (0 = still, 1 = walk, 2 = run, 3 = sprint). Start: from the ped's move state when unset (still 1: 0; walk 4: 1.0; run 6: 2.0; anything else: 3.0). Each control step while the sub-task is a go-to-point-fine (926) the target ratio is computed from the 2D distance D to the tracked point: D < 0.2 m: 0; 0.2 to 1 m: 0.625 * (D - 0.2); 1 to 5 m: 0.5 + 0.125 * (D - 1); beyond 5 m: 1; then target = 3 * sqrt(that value). The target is capped to 2.0 unless the "may sprint" flag is set. The current ratio moves to the target at once when the target is lower or at most 0.2 above, else it rises by 0.2 per control step. **[V]**

**Sub-tasks**
- First sub-task: sets the speed ratio as above (when unset) and then behaves as Next.
- Next sub-task: no entity: the task ends. After Stand still (203): if the squared distance is smaller than the minimum range squared, Go to point fine (926) to the tracked point (move state 4 argument, radius 0.25, with the current speed ratio); else Follow node route (906) to the entity's own position (move state run 6, tolerance 0.5, slow-down 0.2, height threshold 2.0). In all other cases (first sub-task, after a route or fine go-to): Stand still 50 ms.
- Control (every frame): no entity, or the (never started) timer expired: abort urgently and end the task if the sub-task agrees, else keep it. Otherwise compute the tracked point; then
  - sub-task is a route (906): if the squared distance is greater than the maximum range squared, the task ends at once (without asking the sub-task); else if it is smaller than the minimum range squared and an urgent abort succeeds, take Next.
  - sub-task is Go to point fine (926): if the squared distance is >= minimum range squared and an urgent abort succeeds, take Next; otherwise (also when the abort is refused) update the speed ratio, give the go-to the new tracked point and the current speed ratio.
  - other sub-tasks (the 50 ms Stand still): keep.
- Abort: passes requests to its sub-task and answers yes only if that does.
- Clone: copies the offset, flags, ranges, the stored time argument (the remaining time if the timer ran, which it never does) and the speed ratio.

### Go to point fine (926)

Simple task. **[V]**

A go-to whose speed is a continuous **move ratio** from 0 to 3 (0 still, 1 walk, 2 run, 3 sprint)
instead of a move state; it blends the walk-cycle animations itself. Parameters: move ratio, target,
radius. Each frame:
1. Arrived when the 2D distance² ≤ radius² (inclusive, unlike 900), or the ped has circled the target:
   end the look, set the move state still and update the move animation, then set the move state
   back to the task's and update again; finished.
2. Blend the walk cycle (below). Wanted heading := heading of the vector to the target. Look past the
   target.

Blending, by ratio *m* (animations of the ped's group; blend amounts set directly, blend speed 0):
- A ducking ped with a duck task: only duck move (0, −min(0.5 *m*, 1)); nothing else this frame.
- If a ped flag asks for it, the walk, run and sprint animations restart at time 0 (the flag is
  cleared).
- *m* = 0: blend in `idle_stance` (ID 3) at 4.0 if absent; remove walk, run, sprint; move state still.
- *m* > 0: remove `idle_stance` (restarting walk and run at time 0 if it was there); blend out ID 10
  (`idle_tired`) at −4.0.
- 0 < *m* ≤ 1: walk at amount 1.0; remove run, sprint; move state walk.
- 1 < *m* ≤ 2: walk at 2 − *m*, run at *m* − 1; remove sprint; move state run.
- 2 < *m* ≤ 3: run at 3 − *m*, sprint at *m* − 2; remove walk; move state sprint.
- *m* > 3: nothing changes.

Animations created here start with amount 0 and speed 1.0 and are looped. Aborts: always yes; the look ends and the move
state is set still, then back to the task's, each time updating the move animation (as on arrival).

#### Stuck counter **[V]**

The ped's intelligence keeps, every frame, a *stuck count*. It counts only while the ped's simplest
active task is Go to point (900) or Go to point fine (926) with move state walk, run or sprint:
- A "frames since contact" counter is 0 while the ped touches an entity, and counts up otherwise.
  When contact starts again after more than 4 frames without contact, an anchor point is set to the
  ped's position.
- With more than 4 frames without contact, the stuck count is 0.
- Otherwise (touching, or touched within the last 4 frames): if the ped is less than 0.25 m (3D) from
  the anchor, the stuck count goes up by 1; else it is 0 and the anchor moves to the ped.

With any other task the stuck count is 0 (and the contact counter counts up). Tasks on this page
react when the stuck count is **above 30** (30 frames of pushing without progress): wander (912),
follow point route (905), avoid tasks (917, 939), and others.

### Flee with any means (927)

Complex task, derived from Smart flee from entity (911). **[V]** for the creation rules, the next-sub-task
table and the vehicle search conditions; **[D]** for the car-eligibility check and the "can step out" test
(non-matching functions, only their use is checked).

The ped runs from an entity but looks for a car to take: it may steal one it passes, optionally shooting first.

Parameters: as 911 (the scream flag is forced off; the first constructor argument is "shoot while fleeing"),
plus shoot time (ms), shoot recover time (ms) (both passed to flee shooting (928)), and a minimum distance
from the entity to steal a car (m). Typical caller: shoot on, safe 60 m, time 1 000 000 ms, shoot time 4000,
recover 4000, minimum distance 20 m, check period 1000 ms, tolerance 1.0 m.

First sub-task: if the ped is in a vehicle: Car drive mission (724) with the ped's car (target none, mission 1, style 3,
speed 40). Else if "shoot while fleeing": Flee shooting (928) with all this task's parameters. Else wander flee (912)
with move state 7 and direction **floor(8 * rand / 32768)** (0 to 7, truncated).

Next sub-task:

| Finished | Next |
|---|---|
| Steal car (702) | ped now in a vehicle: Car drive mission (724) as above; else the first sub-task again. The target car is forgotten in both cases |
| Car drive mission (724) | ped not in a vehicle: first sub-task again; else the same Car drive mission again |
| Go to point, shooting (901) | no target car: first sub-task; else Steal car (702) |
| Wander flee (912), Flee shooting (928), other | nothing: the task ends |

Control (every frame):
1. Entity gone: ask the sub-task to stop (leisurely); if it agrees the task ends (returns nothing), else keep it.
2. Take the closest vehicle of the ped's vehicle scanner; none -> keep the sub-task. The sub-task must be flee shooting (928) or wander
   flee (912), else keep.
3. Distance from the ped to the entity must be **greater** than the minimum distance (square compare, 3D).
4. The direction from the ped to the vehicle (normalised) dotted with the ped's forward vector must be **greater than 0**
   (the car is in front of the ped).
5. The "ped may take this car" test must pass (the same test the wanderer uses: not a bike/boat-like subtype, normal
   vehicle type, not law-enforcement, no player or friendly or same-group driver, nobody of the ped's group in it, not on fire,
   health above 600, not on its side or upside down).
6. Store the car as target (weak reference). If "shoot while fleeing": wanted sub-task = go to point, shooting (901); the
   car's driver and each passenger that is not a player receive the event "vehicle damaged by weapon" (41,
   weapon type 22, attacker = the ped; the event also carries a 16-bit field set to 706 whose meaning is **[?]**). Otherwise the car must pass the "can a ped step out" test (the car is nearly
   still: horizontal speed <= 0.01, vertical <= 0.05, turn rate squared <= 0.0004; the test is made with its
   ignore-speed flag off) and the wanted sub-task is Steal car (702).
7. Ask the current sub-task to stop (leisurely). If it agrees, replace it with the wanted sub-task.

Wanted sub-task contents: Steal car (702) = steal the target car. Go to point, shooting (901): move state 6 (run), to the
car's position, aiming at the car, radius = the car model's bounding-sphere radius + 0.35 m, second radius 4.0 m.
Original quirk **(original bug)**: when the next-sub-task table forgets the target car it clears the pointer without
releasing the weak reference.

### Flee shooting (928)

Complex task, derived from Smart flee from entity (911). **[V]** for the control logic and abort, **[?]** for the meaning of the weapon flag bit and of the gun task's state 3.

The ped flees from an entity while firing at it with its current weapon at intervals. Move state is switched
every frame: sprint (7) while no attack-slot task exists, run (6) while one does.

Parameters: as 911 plus shoot time and shoot recover time (ms). A **gun timer** is started at creation of the
first sub-task with length -1 (already elapsed, so the first shot is immediate).

Control each frame (then the 911 control runs):
- No attack-slot (secondary slot 0) task: move state 7. If the gun timer runs (restart first if flagged) and has elapsed,
  and the weapon info of the held weapon (current weapon slot, the ped's skill level) has *U5* set: restart the
  gun timer with length = shoot time and put a use-gun task (target = the entity, zero offset, start command level 3) in the attack slot.
- An attack-slot task exists: move state 6. If it is a use-gun task (1017): when the timer runs and has elapsed and the gun
  task's state value is 3, restart the timer with length = recover time and give the gun task command 6 (fire) against
  the entity; if elapsed but the state is not 3, give no command; if the timer is not elapsed (or not running) give
  command 3 (aim). (The gun task keeps the highest command given in a frame.)
Abort: the use-gun task of the attack slot, if any, is asked first (same arguments), then the sub-task; the answer
of the sub-task is returned. Clone copies the parameters, not the move state or the gun timer.

### Follow patrol route (931)

Complex task. **[V]** (function-level checks of next/first/control/abort).

Walks a ped along a "patrol route" (up to 8 points; each point may carry an animation name + animation block
name). Parameters: move state; the route; mode (0 = once, 1 = forth and back once, 2 = back and forth,
3 = loop); radius (go-to radius); radius 2 (end slow-down). Unlike 905 the last point is always handled with
go to point and stand still, so modes 1-3 always work.

| Situation (index i of n points) | Sub-task |
|---|---|
| n = 0 | none (200), then the task ends |
| i + 1 < n | go to point (900), the task's move state, radius = **radius** (parameter) |
| i + 1 = n | go to point and stand still (903), radius, slow-down = radius 2 except **0** for modes 2, 3 and mode 1 on the first pass |
| i = n | lap counted: mode 0 finished; mode 1 finished unless this is lap 1, otherwise reverse the whole route (positions and animation names), index 0; mode 2 reverse, index 0; mode 3 index 0; the choice is then repeated |
| (point animation) | run named animation (401): the point's animation name and block, flags 0x58, blend 4.0, no time limit |
| (re-entry) | follow node route (906): to point i with r1 0.5, r2 3.0, r3 2.0, option A false, no time limit, option B true |

**Next**: after the node route: continue with the choice above. After "none": finish. After a go-to
(any type that is not the animation): if the current point has an animation name, play it; after it (or
without one) index + 1 and the choice above. **First sub-task**: clears the "new route" flag; empty route:
none. Otherwise the start index is chosen **with the same nearest-segment rule as follow point route (905)
but always** (also for mode 0; segments include last -> first; same squared-squared comparison bug; the
chosen index is the end point of the nearest segment, else the nearest point). If the "abort was accepted"
flag is set (see abort) the ped first walks back with a follow node route (906) to the chosen point;
otherwise the choice table is used.

**Control**: if the new-route flag or the abort-accepted flag is set, start over (index set to 0 and the
first sub-task logic runs). **Abort**: a leisurely (0) request empties the route; the ped's position is
stored; the sub-task is asked; the answer is remembered in the "abort accepted" flag (bit set when yes,
cleared when no) and returned. So after an accepted abort that did not end the task, the next frame
re-joins the route through the paths. Setting a new route (set-route call) copies it, sets index 0, lap 0
and the new-route flag.

### Go to door and open (932)

Complex task. **[V]**.

A ped walks to a door, opens it with an animation and walks through; the whole task is limited to **1 s**.
Two constructors: from a door entity, or from two positions (start, end). Max duration: the time limit is
set when the first sub-task is made: 1000 ms, whichever constructor.

**First sub-task**: (a) for the player: a flag of the first pad is set (probably "controls off",
[?]) and remembered, so the destructor clears it again. (b) An "area codes" event (67) for the ped is added
to the global event group. (c) Start the 1000 ms timer. (d) With a door entity: let P = door position, R =
door's right axis (first matrix row), U = the door's second matrix row (forward axis). C = P + 0.75 x R.
Let s = U . (P - ped position). If s <= 0: A = C + 0.5 U, B = C - 2.0 U; else A = C - 0.5 U, B = C + 2.0 U
(A = 0.5 m in front of the door on the ped's side, B = 2 m beyond it). If the door is fixed in place (a physical flag)
it is freed: that flag and one more physical flag (*P1* **[?]**) are cleared, and the task remembers "was
locked" (it is not restored afterwards). If the ped is playing the animation with ID 2 (any group, [?]), it
is blended to animation 0 of its group at blend rate 1000. The first sub-task is go to point (900), move
state **walk (4)**, to A, radius **0.35**. (e) Without a door entity: if the task was made from a door
entity (that has since vanished) finish at once; else mark "going through" and go to B (900, walk, radius
0.5).

**Next sub-task**: after a 900: if "going through" is set: finished (player: the pad bit again). Else: if the
ped's partial-animation secondary slot (4) is empty, it is filled with a run-animation task (animation ID
153 (0x99) of group 0 [?], blend 8.0) "open door"; then go to point (900, walk) to B with radius **0.2**;
"going through" set.

**Control**: when the 1000 ms timer is out, or (no door entity any more but the task was made from one):
the sub-task is asked to stop (urgent); if yes the task finishes (player pad bit set), else it continues.
**Abort**: only an **immediate** (2) request is passed to the sub-task; leisurely and urgent requests are
refused (answer no).

### Seek entity aiming (933)

Complex task. **[V]**

Walks to an entity until it is closer than a seek radius, and keeps a use-gun secondary task aimed at it when closer than an aim radius. Parameters: entity, seek radius, aim radius (callers: event response 10.0 / 5.0; scripts pass their own).

- First sub-task: if there is an entity, Seek entity (907, standard) of it: limit 50000 ms, re-plan 1000 ms, radius = the seek radius, second radius 2.0, route height threshold 2.0, both flags on. No entity: the task ends.
- Next sub-task: after a seek (907): Stand still 2000 ms; after Stand still (203): a new Seek entity as above; always only while the entity exists; otherwise the task ends.
- Control (every frame): squared 2D distance d to the entity; the ped's attack secondary slot (slot 0) is looked at.
  - Sub-task Stand still (203): if the secondary task is a Use gun (1017) task, tell it "target = the entity, mode 1" (the call only raises its mode value, never lowers it). If d >= seek radius: leisurely abort of the stand still, so the next sub-task is a new seek.
  - Sub-task seek (907): if d < aim radius: with no secondary task, create Use gun (1017) with the entity, offset (0,0,0), and two flags set (1, 1) and a third parameter 0, and put it in the attack slot; if the secondary task is already a Use gun, tell it the entity and mode 1. If d >= aim radius and the secondary task is a Use gun, tell it the entity and mode 6.
  - The task never ends by itself except when the entity is gone (Next returns nothing).
- Abort: passes requests to its sub-task.

### Slide to coord (934)

Simple task (derived from "run named animation" (401)). **[V]** for the constants and structure,
**[?]** the exact meaning of the animation-finished result.

Moves the ped sideways/forward onto an exact position and heading, used e.g. when a ped has to line up. Two
constructors: (target position, heading, speed) without animation (option bits: "set heading" on, "has
animation" off); and (target, heading, speed, animation name, block name, animation flags, blend, option,
time) with animation (both bits on, end time = "not set" (-1)). The constructor without animation leaves the
end time unset in the object (not initialised by the constructor (original bug?)).

Per frame: (1) if it has an animation, the animation part runs; its result "ok" says whether the animation
phase is over (without an animation: always ok). (2) End time: while not set: without animation = now +
2000 ms (set in the first frame); with animation = now + 500 ms, set in the first frame in which "ok" is
true. (3) First frame with "set heading" on: a stand-still (203) behaviour runs once (time 20000, blend 8.0)
to stop the ped; if the ped is the player the primary task in slot 4 is asked to stop (immediate); the
ped's aiming heading is set to the task's heading; the bit is cleared. (4) Movement: d = (ped x - target x,
ped y - target y) squared length. If d < **0.0025** (0.05 m): the ped's walking shift is zero. Else the
vector from the ped to the target (3D) is multiplied by **speed** and split into the ped's forward and right
axes: the forward part is the ped's forward shift, the right part its sideways shift (a proportional
controller: the shift is distance x speed). (5) **Finished** when the end time is in the past, or when ok and
d < 0.0025 and the angle between the ped's heading and its aiming heading (normalised to -pi..pi) is below
**0.1 rad**. **Abort**: with animation: asks the animation part; without: always yes.

### Investigate disturbance (935)

Complex task. **[V]** (all hooks read).

A ped reacts to a disturbance at a position (and optionally an entity): turns to it, goes there, looks around.
Parameters: position; optional entity (referenced). Flow:

| Step | What |
|---|---|
| First | see below, sub-task = turn to face entity or coord (920) with change-rate multiplier **3.0** and heading tolerance **0.2 rad** (entity if set, else the position) |
| after 920 | no entity: go to point and stand still (903), move state walk (4), the position, radius **0.5**, slow-down **2.0**. With entity: seek entity (907, fixed-position variant): entity, 50000 ms, 1000 ms, 0.5, 2.0, 2.0, two options true, and its fixed position = the task's position |
| after 903 or 907 | run animation: animation **ID 4 of the ped's own animation group** [?], blend 4.0 |
| after that animation (type 400) | the ped says sound/speech ID 206 (0xCE) and plays the animation **"ScratchHead"** (ID 135 of group 0, blend 4.0, task type 421) |
| after that | finished |

**First sub-task**: if the ped's current event (the one it responds to) has type 62 (quiet sound) or 63
(a hate-acquaintance event), the ped says speech ID 202 (0xCA) for 62 / 203 (0xCB) for 63, but **204 (0xCC)
with 20 % chance** (random in [0,1) below 0.2) for both. Then: d = unit vector ped -> position; if
d . ped forward >= 0.707 (the point is within 45 degrees in front) the ped ducks (secondary duck task, 5000
ms); else an IK look-at at the position named "TaskInvDisturb" for 5000 ms runs (other parameters 0.25,
500 ms, 3 [?]). **Control**: nothing (keeps the sub-task). **Abort**: passes to the sub-task (yes if none).

### Follow ped footsteps (936)

Complex task. **[V]** for the structure and constants, the three small helper functions are of unknown purpose where noted.

A ped follows a target ped, recording the target's path as a list of up to 8 points (the "footsteps") and walking along it when the target is out of sight. Parameter: the target ped. It keeps: a route list of up to 8 points, a stored move state (starts walk 4), a line-of-sight bit, a 500 ms line-of-sight timer, a 166 ms point-sampling timer (the one the code calls "sub-task create check").

**Sub-tasks** (by the type numbers they are created with): Seek entity (907, standard; radius 4.0 when the target is in a vehicle, else 1.0; limit 50000 ms, re-plan 1000 ms, second radius 2.0, route height threshold 2.0, both flags on); Stand still (203) 10000 ms; Go to point (900) to the first recorded point, move state = stored move state, radius 0.01 m, the point is removed from the list; Hit head (500).

- First sub-task: no target: the task ends. Squared 3D distance to the target > 1.4: Seek entity (907); else Stand still (203).
- Next sub-task: no target: the task ends. After Hit head (500): Stand still (203). After Stand still (203) or Go to point (900): if the route list has a point, Go to point (900), else Stand still (203). After Seek entity (907): squared distance to the target > 1.4: another seek, else Stand still (203). Anything else: the task ends.
- Control (every frame), in this order:
  1. No target, no route list, or the target is dead (ped state 54 or 55): abort urgently the current sub-task and end the task (Next with nothing).
  2. Sub-task is a seek (907): keep it (nothing else is checked).
  3. Target in a vehicle: abort urgently, new sub-task Seek entity (907).
  4. The ped's stuck counter (ped intelligence; same counter other tasks compare against 30) is greater than 30: abort urgently, new sub-task Hit head (500).
  5. If more than 500 ms passed since the last check: store now and test the line of sight from the ped to the target (buildings and objects block it, vehicles and peds do not [D]) and keep the result in a bit.
  6. d = squared 3D distance, d2 = 2D distance, dz = height difference (target - ped).
     - d < 1.96 (1.4 m) and the sub-task is not Stand still: if there is no line of sight, keep the sub-task; else empty the list and Stand still (203).
     - d > 64 (8 m), or d2 < 1.0 and |dz| > 2.0: seek (907).
     - Otherwise: with line of sight, empty the list, add the target's position, pretend the last sampling happened 332 ms ago, and if the ped's current simplest active task is a go-to-point of the Go to point (900) kind, retarget it to the target's position with radius 0.5 (its own radius parameter). Then: if the last sampling is less than 166 ms ago or the list has 8 points: when the sub-task is Stand still and the list has at least 2 points, start Go to point (900); else keep. Otherwise take a new sample: the time of sampling = now; with an empty list add the target position; else with the last point L: if the target is farther than 0.35 m from L (squared 0.1225) then (when the list has at least 2 points and the direction last-previous and the direction target-last are within about 18 degrees of each other, i.e. their dot product >= 0.95, remove L) append the target position. Then compute: sum over the points after the first of the squared distance to the first point (sic: not segment lengths) plus the squared distance ped-target. If that sum is <= 12.25 the stored move state is walk (4) else run (6); if the current sub-task is Go to point (900) its move state is updated to the stored one.
  7. When a new sub-task is chosen, the current one is aborted urgently first; the new one replaces it only when it agrees.
- Abort: passes requests to its sub-task.

### Avoid entity (939)

Complex task. **[V]**

Steps round an entity (typically a parked vehicle or an object) on the way to a target.
Parameters: move state, the entity, the target.

- The circle: centred on the entity's position (x, y; height of the ped), radius = the entity's
  collision bounding-sphere radius + 0.7 m (the bounding sphere's own offset is ignored).
- First: start point = ped position; detour point as for 917; if there is a detour, Go to point
  (900) to it, radius 0.5; else nothing. The detour is never recomputed.
- Control: look at the target (`TaskAvoidEntity`); end when the entity is gone, the stuck counter
  is above 30, or the ped is more than 15 m (3D) from the entity.
- Next: nothing. Aborts: always yes (the look ends).

### Jet pack (1303)
Simple task, never finishes by itself. Parameters: target position (unused here), cruise height (stored, unused),
hover time (stored, unused), target entity (stored). The script/cheat/pickup code creates it with (none, 10.0, 0, none)
or (none, 1.0, 0, none). **[V]** for abort, constants, the per-frame skeleton and the thrust step; **[D]** only
where marked. Model 370 (the jet pack object) is requested (priority 8) and an instance made; until it is loaded
nothing below runs. Terms: ped "stick" x, y are the pad's walk values (-128..127; up = negative y), "mag" =
sqrt(x^2 + y^2) / 60. "Strafe" = sideways lean value (-1..1), "lean angle" = forward thrust angle (about -75 to +75 deg),
"thrust mode" = forward thrust -1 / 0 / 1, "brake" = hover flag. All forces are applied to the ped as
(direction x amount x mass x t); acceleration unit 0.008 = one gravity (the ped's gravity is 0.008 per t).

Per frame:
1. If aborted ("finished"): restore the weapon the task put away (player only), kill both jet flames, finish.
2. First frame: the player's current weapon is put away (to be restored at the end). Every frame: set the ped's
   *jet pack* ped flag; if the jet pack clump is not ready the frame ends here.
   If the ped is standing: the player gets a special on-ground handling (not named **[?]**), other peds nothing. If
   not standing: anim 3 of the ped's group (`idle_stance`) is blended at rate 4 and the move state set to still (1).
3. If the ped's health < 1 (dead): brake and thrust mode cleared, lean angle 0; strafe changes by +1 or -1 at random
   per frame, clamped to +-3; the ped's aim heading changes by random(0..1) x (-0.05 x sin(time_ms x pi/2 / 1000)) x t
   (tumbling); move blend ratio set to 0.
   Else if the ped is the player: *control input* (below). (Non-player jet-pack peds get no control.)
4. *Thrust step* (below). Then if thrust mode > 0 or abs(strafe) > 0.1: clear the standing flag.
5. Return "not finished".

**Control input** (player). If a weapon in the current slot is of fire type 1 with a flag bit and the primary
slot holds task 0 (player on foot), that task handles weapon input. If the ped is standing, move state < 4 and the
exit-vehicle button is pressed: drop the jet pack (create a pickup, model 370 type 5 near the ped, abort this task,
clear thrust/strafe) and stop. Let C = the global mouse-style third-person control flag (the same one the swim and
on-foot tasks test) **[?]** for its name.
 - If C is on and the ped is not standing (camera-relative): aim heading = atan2(-front.x, front.y) of the active
   camera (front x, y negated when the camera mode is not 3); lean angle = 0.9^t x old + (1 - 0.9^t) x (1.309 x y/128);
   x < 0: strafe -= 0.1t (>= -1); x > 0: strafe += 0.1t (<= 1); x = 0: strafe moves 0.05t toward 0. 
 - Else (classic):
   - no targeted entity, not standing, aim button not held: x != 0 turns the heading by x/128 x (-0.05) x t and wraps
     to +-pi; lean angle smoothed the same way with y/128.
   - else if mag > 0: aim heading = direction of the stick relative to the camera heading; lean angle =
     1.309 x (-0.75) x mag x 0.46875; if mag <= 0 move blend ratio = 0.
 - A targeted entity (lock-on) while not standing pushes the ped away from it: let d = ped - target, h = |d.z| x 0.2 + 3.0,
   r = horizontal distance; if r < h the force is the horizontal unit vector of d (r floored at 0.1) x 3 x (1 - r/h) x
   0.008 x 0.6 x mass x t.
 - Thrust inputs: C on and not standing: brake off; brake button -> thrust mode -1; else accelerate button or
   y != 0 -> +1, else 0. Classic: "look behind" button -> brake on, mode 0, strafe 0; else sprint -> +1,
   a "reverse" button -> -1; look left (no aim button) strafe -= 0.1t (>= -1), look right strafe += 0.1t (<= 1);
   if neither strafe moved this frame it moves 0.05t toward 0 (in C mode it always moves 0.05t toward 0 after the
   x-based change above).
 - Move blend ratio -> mag, rising at most 0.07t per frame (instant fall, 0 when mag <= 0).

**Thrust step** (every frame, all peds). Remember the ped's velocity v0.
 - Brake on: cancel gravity (force = ped's vertical axis x 0.008 x mass x t); then deceleration limit a = 0.5 x 0.008 x t;
   if |v|^2 < a^2 then a = 0.75a; if |v|^2 < a^2 (new) velocity = 0, else force = -v/|v| x a x mass.
 - Brake off: base thrust 0.8 (0.4 when thrust mode < 0): force = vertical axis x 0.008 x thrust x mass x t.
   If thrust mode > 0: direction = vertical axis x cos(lean) + forward axis x (-sin(lean)), its z clamped to <= 0.75;
   ceiling scale: with G = camera ground height + 100 m, if ped z > G the scale = max(0, 1 - (z - G)/20), else 1;
   force = direction x 0.008 x scale x 0.6 x mass x t. Strafe != 0: force = right axis x strafe x 0.008 x 0.3 x mass x t.
 - Body lean (cosmetic, used by the legs: two angles, forward and sideways, each limited to +-0.785 rad (45 deg)):
   a = (v - v_prev_task + (v - v0)) dotted with forward (resp. right) axis, 0 if standing/second flag bit set;
   rate = rate - a x (-0.2); rate = (rate - sin(angle) x 0.01 x t) x 0.98^t; angle += rate x t, clamp. The third value
   decays by 0.98^t.
 - Drag: v = v x (1 - 0.02 x |v|)^t. The task stores the new v as "previous". The jet pack sound is switched on and
   updated with loudness = max(abs(strafe), thrust mode) and lean angle.

Effects **[D, constants V]**: two particle systems named `jetpack` are made on the ped's frame and tied to the model's
nodes `jetball1` / `jetball2` (offset (0,0,-0.15)); a flame intensity moves by 0.1 per call toward 1 when thrust mode != 0 or strafe != 0, else toward 0.
(Which function calls this each frame is **[?]**.)
- Abort **[V]**: the urgency is **ignored**; the answer comes from the event. With an event: type 9 (damage) is
  refused while health > 0, or (not standing and not in water); the player accepts an on-fire event (58); any event
  of priority < 63 is refused. With no event, or any accepted event: put the weapon back (player), mark finished,
  kill the flames, jet pack sound off; yes.

### Swim (1304)
Simple task. Parameters: target position (none = 0,0,0 = no target), entity to follow. Created by In water (268), and by
script/other peds. State S (0..5): 0 tread water, 1 breaststroke, 2 crawl, 3 dive down, 4 swim underwater, 5 climb out.
Overall **[D]** for the control formulas, **[V]** for the end
conditions, abort, the water-surface physics constants and the breath logic. Anim IDs: swim group 71: 311
`Swim_Breast`, 312 `SWIM_crawl`, 313 `Swim_Dive_Under`, 314 `Swim_Under`, 315 `Swim_Glide`, 316 `Swim_jumpout`; ped
group: 14 `Swim_Tread`, 128 `CLIMB_jump`.

Per frame (**[V]**):
1. If a climb entity was found (state 5 reached it): blend `idle_stance` (rate 8), move states 1; kill ripple fx; end.
2. Else end when the swim-stop timer > 15 (= 0.3 s; maintained by the water code: 0 while the ped is in deep water,
   +t per frame when it stands in shallow water or on a boat, set to 1000 when buoyancy no longer applies) or the
   ped is in a vehicle: blend `idle_stance` (rate 4) - unless the swim anim is 311 (then walk anim 0, move state walk
   (4)) or 312 (run anim 1, move state run (6)) - the end anim handling (if 128 its flag |= 8 else faded at -4),
   turn speed reset, kill fx, end.
3. Else (swimming): clear the airborne flag.
   - Player: if a countdown is running and S != 4: the "swim to point" mode: steer toward the target,
     decrement the countdown by the frame ms; move blend ratio = horizontal distance to the target (clamped
     to 1; below 0.5 the swim ends: ratio 0, idle anim at rate 4, ripples off). Else read the control (below)
     and clear the countdown.
     Then tell the player: underwater flag = (S == 4), rate = 1 (when S == 4 and anim 314 `Swim_Under` exists:
     its speed x blend + 1). If the first-frame flag is set and S != 4 and breath < 0.5 x stat modifier 8: say
     speech 356 each frame. Move state is set to none (0).
   - Not a player: run the AI steering; if S == 4: a drowning damage event (weapon 53, 3 = piece?) each frame.
   - Then run the three sub-steps: anim state machine, water motion, effects.
4. Return "not finished".

Breath (player, called every frame with the flag above, **[V]**): underwater and the cheat flag 62 off (cheat
meaning **[?]**): the loss = t x rate; if breath > 0 and the ped has flag *U6*: breath -= loss (min 0); else a
drowning damage event (weapon 53) of int(3 x loss). Otherwise (above water) breath += 2 x rate x t up to the value of
stat modifier 8. So full breath is the stat-8 value; the rate is 1, higher while the 314 anim plays.

Control (player; **[D]**, constants V): inputs lx = x/128, ly = y/128, len = sqrt(lx^2 + ly^2).
Nothing happens until the tread anim is fully blended in and the swim anim block is loaded (move blend ratio 0 until).
If S < 2: jump button -> S = 5; fire button -> S = 3 and move blend ratio 0.
- S = 4 (underwater): classic stick: heading -= 0.03 x turn x t, turn = lx/len, pitch = ly/len; body rolls: roll_y += 0.04
  x turn x t, aim += 0.08 x turn x t. With the mouse option C on: heading follows the camera; turn = clamp((camera
  heading - ped heading) x 10, +-1), pitch = clamp((asin(camera front z) - tilt) x 10, +-1). The tilt changes by
  0.02 x pitch x t (unless the state changer is non-zero and pitch <= 0), plus 0.001 t per frame, limited to +-1.396 rad (80 deg);
  the upper torso x angle -= 0.08 x t x clamp(pitch - clamp(2 x roll_y) x (0.08 x turn)). If the player's run timer
  <= 0 it is set to 0.1. The sprint-energy helper is told state 3.
- S = 0..2: if C on: heading = camera; move blend ratio moves toward -pitch at 0.07t; turn = clamp((camera - ped) x 10).
  Else if len > 0: heading -= turn x 0.03 x t; target ratio = len (S = 0: -pitch; S = 1: len - pitch if pitch > 0); ratio moves to
  target at 0.07t. If len = 0 the ratio decays 0.05t. aim += 0.08 x turn x t; S = 2: roll_y += 0.04 x turn x t; S = 1:
  torso += abs(turn) x 0.04 x t. S = 2: the tilt is atan2(water level 1 m ahead - 1 m behind, 2). New S: crawl (2) if the
  sprint helper value >= 1, else 0 if ratio < 0.5 else 1.
- Damping each frame: roll_y *= 0.95^t (to 0 below 0.01); tilt *= 0.95^t when S not 4/2; aim and torso *= base^t where
  base = 0.95 if S is 3 or 5 else 0.92. The sprint energy helper is told: S = 1 -> 0.5; S != 2 -> 1.0.

AI steering (non-players and "swim to point" mode; **[D]**, constants V): S = 0. If following an entity:
the target is a point (1.5 + 0.5 x (random 0..3)) m before the entity along the line from the ped (the random value is
fixed at first use). If the target is set: heading = atan2 toward it; S = 1 when the horizontal distance exceeds the min
distance (0.5 for players, 1.0 otherwise); S = 2 if following the group leader who is in state 2 and the distance > 5 m,
or (else) if the requested speed field > 1 and the distance > 2 m. When the followed ped stands on the ground (not in
water) or (the ped is stuck and the target is < 1 m away), every 128 frames (by random seed + frame counter) a ledge
search runs; found -> S = 5. The aim/torso angles are zeroed; a non-player's shift speeds are halved each frame
when no speed request is set.

Anim state machine ( **[D]**, constants V). Tread anim (ped group 14) is kept playing blended at rate 8
until the task has "started" (blend reached 1). While the swim block is not loaded it is requested. The player starting
in S = 0 more than 2 m under the surface goes straight to S = 4. Per S: 5 climb out: first frame blend `Swim_jumpout`
(316) (group 71, rate 8), set the ped's vertical speed to 8 / mass and search for the ledge (the found entity ends the
task, see step 1); once 316 has played 25 % of its length blend `CLIMB_jump` (128, rate 8, flag 8) and keep it; if the
anim is gone, or the ped sinks more than 0.5 m below the water level while 128 plays, S returns to 0; 3 dive: `Swim_Dive_Under` (313) until its end, then S = 4; 4 under:
`Swim_Under` (314) (speed from the sprint helper, min 0.7) or `Swim_Glide` (315) when the helper value < 1; first entry:
the state changer is -1 / -2 and the tilt is set to -35 deg or +80 deg; 1: `Swim_Breast` (311) blend rate 2, anim speed =
move blend ratio (non-player: the requested speed if in (0, 1]); 2: `SWIM_crawl` (312) blend rate 2, speed = max(1, helper)
(non-player: min(1.5, speed request - 1)); 0: fade all swim anims (rates -1/-4/-2) and play 14.

Water motion ( **[D]**, constants V): the stroke vector is the ped's anim-driven shift (x along right,
y along forward). Velocity is blended v = v x 0.9^t + (1 - 0.9^t) x stroke. In S 0-2 the ped floats with its origin k m
below the water surface: k = 0.4 x blend(311) + 0.2 x blend(312) + 0.55 x remaining weight. Vertical speed
steered toward (surface - k - z)/t limited to +-0.1 x t, with its change limited to +-0.02 x t per frame. S 3: vz =
-0.1 x anim time/length. S 4: stroke tilts by cos/sin of the tilt, +0.01 up. S 5: while 128 or 316 plays: upward force mass x 0.0024 x t.
In S 4 (with the state changer >= 0) the tilt is driven by a "state changer" rate: surfacing when the ped's z + 0.65 m
reaches the surface; the rate decays x0.95 or grows by 0.002 t (limits 0.025 / 0.05), the tilt integrates it and the
water float k is then 0.2 + 0.35 x 0.75 x tilt/0.785 **[D]**. The ped's z never goes below -69.
Effects: water ripples `water_ripples` at the ped (S = 0), wake particles and sound 0x4c in S 1/2, `water_swim`
splashes (sound 0x4a) when a hand/foot bone is within 0.05 m of the surface in S 2, splash + sound 0x4b on starting a
dive (S 3), and bubbles in S 4 (chance per frame in % = (100 - 100 x breath/stat8)/3 for the player, 5 for others).
- Abort **[V]**: immediate (2): blend `idle_stance` instantly (rate 1000), move states 1, fade the swim anim at -1000,
  reset turn speed, stop fx, yes. Leisurely/urgent without an event: no. With an event: priority >= 71: yes; a damage
  event (9) with its two response flags set: yes; else no. Yes with an event only stops the fx.

### Duck toggle (1306)
Simple task. **[V]** for the control flow below; the exact meaning of duck control type 4 is **[?]**.
Parameter: a command number: **0** = stand up, **1** = duck, **-1** = toggle (stand up if the ped has a duck task, else duck). Any other value: nothing. It always finishes in the same frame; abort: yes.
"Duck task" = a Duck task (415) in the secondary duck slot, or (when looked up with the general flag) a Duck task that is the ped's simplest active primary task.
- Stand up (0 or -1) and the ped has a duck task: ask it to abort leisurely. Then, if the ped has a Use gun task (1017, secondary attack slot), clear its animation.
- Duck (1 or -1, and no duck task found for 0/-1):
  1. If a Duck task is the simplest active primary task, remember it.
  2. No Duck task in the secondary duck slot: if one was remembered, abort it (urgent); create Duck (415) with control type 4, length 0, third argument -1 and make it the secondary duck task; then clear the Use gun task's animation (as above).
  3. A secondary Duck task exists: if its control type is already 4, nothing. Else the remembered primary duck (if any) is told "abort because of other duck"; then the secondary one is switched to control type 4 (this fails when the task is in its ending state); if the switch fails the secondary one is aborted "because of other duck" and a new type-4 Duck is set (no Use gun clearing in these two sub-cases).

### On escalator (1308)
Simple task. **[V]** Derives from Stand still (203): constructed with duration 0, **looped**, no idle animation, blend delta 8.0.
Each frame: run Stand still (result ignored). Then if the ped's contact entity (the thing it stands on) exists and has one of the two escalator object models (two model indices registered at start-up, none = 65535), set the ped's heading (its wanted heading) to the heading of the contact entity's horizontal velocity, limited to [-pi, pi]; the task continues (not finished). Otherwise the task **finishes**. Aborts as Stand still (yes). The sign convention of the heading was only derived from the arguments (velocity x,y against origin, the idiom the game uses for "heading of this vector") **[D]**.

## Interactions

- **Task framework** ([tasks.md](tasks.md)): slots, sub-task replacement, abort urgencies. Most tasks
  here run as sub-tasks of other tasks; wander (912) is the default task of ambient peds, player on
  foot (0) the default task of the player.
- **Events** ([events.md](events.md)): event responses create many of these tasks (in air 240,
  in water 268, stuck in air 515, avoid other ped 917, flee tasks, evasive tasks); the wander scans
  and other tasks add events (chat partner, sexy vehicle, vehicle to steal, ped to chase, ped to flee,
  acquaintance events). Abort answers often depend on the event's type and priority.
- **Groups and formations** ([groups.md](groups.md)): follow leader in formation (913), follow leader
  any means (923), gang wander, the gang-follower retarget of 917.
- **Ped** ([peds/ped.md](../peds/ped.md)), **animation** ([peds/animation.md](../peds/animation.md)),
  **player** ([peds/player.md](../peds/player.md)): move state, wanted heading, turn rate, move blend
  ratio, IK look-at, animation blending; the player's sprint and input.
- **Path system** ([paths/routing.md](../paths/routing.md)): the wandering next-node query, node
  route search (906), the node data of [formats/path-nodes.md](../formats/path-nodes.md) (node width,
  "switched off", "don't wander", link flags for lights and crossings).
- **Pedestrian lights** (224): read the pedestrian light phase from the game time.
- **Vehicles** ([tasks-vehicle.md](tasks-vehicle.md)): leave car (704), car drive (709, 719), enter car
  (go to point any means 918, flee any means 927).
- **Combat** ([tasks-combat.md](tasks-combat.md)): use gun (1017), gun control (1020), die (217), dead
  (218), hit head (500), hit ped with car (505–507).
- **Speech and audio**: the speech contexts these tasks request (audio/speech.md, phase 5).
- **Random numbers** ([core/random.md](../core/random.md)): `rand()` draws in the wander, flee and
  evasive tasks, and the "random" turns of wander that come from the ped's seed and the frame counter.

## Fidelity notes

- **Wander node choice ties go to the last link**, and the random-turn test compares octants without
  wrapping round the compass (7 and 0 are "7 apart"). Both change which way a ped walks at a junction.
- **Wander random turns are deterministic**: they come from the ped's random seed and the frame
  counter, not from `rand()`. Peds created with the same seed turn alike.
- **Go to point arrival is 2D** with a separate height window of 2 m, plus the "next step would pass
  the target" test; go to point fine uses an inclusive radius test (≤) where go to point uses a strict
  one (<).
- **Go to point and stand still ignores a change of the arrival radius alone** when a caller sets a new
  target **(original bug)**.
- **Achieve heading looks at a point mirrored in x** **(original bug)**: visible as a head turn the wrong
  way while turning east or west.
- **Stand still is used as a frame-long brake**: an immediate abort of go to point runs one frame of it.
- **Stuck counter units are frames**, not time: at high frame rates peds give up sooner in real time.
- Many per-frame constants are per 1/50 s step and scaled by the time step (see
  [core/conventions.md](../core/conventions.md)); the entries say which.
- **A complex task can also end from its control step** (several tasks return "no sub-task" there:
  follow point route 905, avoid other ped 917, avoid entity 939, track entity 925, flee any means 927,
  stuck in air 515) and some tasks end through a leisurely abort that arms a timer instead of
  answering yes (seek entity 907, flee point 908, smart flee point 910).

## Open questions

- Names of several ped flags used here only by bit (*U1*–*U6* and the "put at attractor",
  "ignore height on go-to", "stay in same place" flags' other readers): their meaning outside these
  tasks.
- Task type 226: no task class with this number was found.
- Speech contexts and sound IDs requested by these tasks (45, 91, 202–206, 347, the swim and landing
  sounds): their names belong to the audio pages.
- Jog (move state 5): no task on this page sets it.
- The meaning of several IK look-at parameters (priority 3, blend 0.25, 500 ms) is left to the IK page.
- The fourth parameter of go to attractor (915) is stored but not read by the task.
