# Task catalogue: ped interaction

## Purpose

This page describes the tasks that peds use to behave socially: greet, chat, deal, shove, walk as a
couple, wait for each other, stare at and hassle others, give gang hand signals, pass, hold and pick
up objects, make faces, use a mobile phone or night goggles, and the gang leader / gang follower
tasks that drive a gang group's idle life. The task framework (simple and complex tasks, the three
hooks of a complex task, abort urgencies, task slots) is on [tasks.md](tasks.md); this page only
describes each task's own logic.

## Concepts

- **Task IDs.** Every entry is headed with its task type number (the number scripts and the engine
  use; the full table is on [tasks.md](tasks.md)). Five simple animation tasks have no fixed class
  number: their type is a constructor value. Their numbers are given in their entries (chat 416,
  hands up 413, use ATM 420, scratch head 421, look about 422).
- **Partial-animation slot.** Many tasks here start short gestures in the ped's secondary
  *partial animation* slot (the fifth secondary slot, see [tasks.md](tasks.md)). A gesture is started
  only when that slot is empty.
- **Gang gestures.** A "gang gesture" is an animation of the `gangs` block (group `gangs`):
  - empty-handed: one of `prtial_gngtlkA` … `prtial_gngtlkH`, chosen uniformly (8 choices);
  - holding the beer bottle (model `CJ_BEAR_BOTTLE`): with probability ½ the drinking anim
    `drnkbr_prtl` (`drnkbr_prtl_f` for models 103 and 105), else one of `prtial_gngtlkA` … `D`
    (4 choices);
  - holding the cigarette (model `CJ_CIGGY`): with probability ½ the smoking anim `smkcig_prtl`
    (`smkcig_prtl_f` for models 103 and 105), else one of `prtial_gngtlkA` … `H` (8 choices).

  Probability ½ is "the random number (0…32767) is below 16383" **[D]**.
- **Gangs animations wanted.** Tasks that use the `gangs` block keep a reference on it only while
  "gang animations are wanted". They are wanted unless (a) the player is in a vehicle whose speed
  squared exceeds 0.04 (units per frame squared: about 10 m/s), or (b) the streaming system is very
  busy (see [../streaming/streaming.md](../streaming/streaming.md)). While wanted and not loaded, the
  task requests the block every frame; when no longer wanted, it releases its reference. Everything
  below that "needs the gang anims" is skipped while the task holds no reference **[D]**.
- **Stare speech.** When a gang ped (ped types 7–16, see
  [../formats/ped-config.md](../formats/ped-config.md)) looks hard at another ped, it says a speech
  context that depends on the other ped's type: type 7 → context 1; type 8 or a player → 4;
  10 → 7; 11 → 8; 12 → 6; 13 → 5; 14 → 3; any other type (9, 15, 16) → nothing. A target that is
  neither a gang ped nor a player gets nothing. Speech contexts are numbers of the speech system
  ([../audio/speech.md](../audio/speech.md)); this page only says when they are requested **[D]**.
- **Random numbers** ([../core/random.md](../core/random.md), *Range formulas*). "Random fraction"
  is the *exclusive* unit float (draw AND 0xFFFF) × 1/32768, in [0, 1). "Inclusive random" is
  draw / 32767.0, in [0, 1]; it is used where this page says so (hassle-ped seek radius, facial talk
  speed, throw velocities). "Random int in [a, b)" is the shared integer helper. "⌊x⌋" is truncation
  toward zero; times of the form *a* − trunc(*r* × −*k*) in the original equal *a* + ⌊*k*·*r*⌋.
  "Probability 1/*n* per frame" means a random int in [0, *n*) equals one given value.
- **Partner tasks (256).** Greet, deal, chat and shove are four variants of one partner task: two
  peds each run the same variant, each naming the other as partner. The *lead speaker* flag is
  set in one of them. The shared logic is described under *Partner (256)*; each variant adds the
  sequence it plays once the two have met.

## Behaviour

### Present ID to cop (106) — complex **[D]**

Parameter: the cop. The ped turns to face the cop, says speech context 69 and puts its hands up.

1. First sub-task: achieve heading (902) towards the cop, turn rate 0.5, tolerance 0.2.
2. After the turn: say context 69, then *hands up* (413) for 3000 ms.
3. After hands up: the task ends.

Every frame: if the cop no longer exists, the task ends at once **[V]**.

### Partner (256) — complex, the shared logic of 1202–1204 and 1209 **[D]**

Parameters: partner ped, lead speaker (yes/no), meeting fraction *f* (where between the two peds
they meet, 0…1), "always face partner" (yes/no), number of exchanges *n* (how many times the
variant's sequence runs), meeting point (a position, (0,0,0) = to be computed).

Each partner task has a state 1…6, starting at 1. A partner task is **valid** while the partner
exists, the partner's active task of the same type exists, and that task names this ped as its
partner. Every hook first checks validity; an invalid task ends (or aborts its sub-task urgently).

First sub-task: the ped stops any gang hand-signal animation it plays and stands still (203) for
50 ms. For the chat variant with a scripted conversation (see 1204), the lead speaker first tries to
start the conversation with the partner; if that fails, the task either ends at once or goes on
without the conversation (a parameter of the chat variant).

Next sub-task, by state (each "stand" below is stand still (203) for 50 ms):

| State | Condition | Action |
|---|---|---|
| 1 | the sub-task was a stand | The lead speaker computes the two meeting points (below), keeps the first and writes the second into the partner's task. State 2; stand. |
| 2 | the sub-task was a stand | If the meeting point is still (0, 0) (x and y both zero) keep standing. Else state 3, reset a frame counter, and go to point and stand still (903) to the meeting point, move state walk, radius 0.1. |
| 3 | after the go-to (903) | Turn to face entity or coord (920) towards the partner, 0.5 / 0.2. |
| 3 | after the turn (920) | State 4; stand. |
| 4 | — | If the partner's state is 4 or 5: this ped (if undecided) is "second"; the partner (if undecided) is "first"; state 5. Else: this ped (if undecided) is "first", the partner (if undecided) "second", and the partner's meeting point is set to this ped's second meeting point. Stand. |
| 5 | always face partner = no | When the partner's state is ≥ 5: if the ped's default-slot task is a wander (912) with no sub-task, a new standard wander (move state walk, heading the opposite of the ped's facing, 8-sector code) replaces it with its next scan time 100 000 ms in the future. State 6. Stand. |
| 5 | first to arrive | When the partner's state is 6: state 6. Stand. |
| 5 | second to arrive | Line up: let *d* be the horizontal distance between the two peds. If 0.99 < *d* < 1.01, state 6. Else the ped's animation shift is set to move it towards the point exactly 1 m from the partner on the line between them, by at most 0.02 per frame (in the ped's local x and y). Stand. |
| 6 | the variant's anims are streamed in and *n* > 0 | *n* decreases by 1; the sub-task is the variant's sequence (below). If not, the task ends. |

**Meeting points.** Let *P* be this ped's position, *Q* the partner's, **u** the unit vector from
*P* to *Q*, and *M* = *P* + *f*·(*Q* − *P*). Except for the chat variant, *M* is pushed so that it
is at least 0.7 m (horizontally) from both peds: up to 11 passes; in each, if *M* is closer than 0.7
to *P* it moves along **u** by 0.75 − distance; then if it is closer than 0.7 to *Q* it moves back
along **u** by 0.75 − distance; the passes stop when neither test moved it. If 11 passes do not
settle it, the task is marked complete (it ends at the next control). The two points are
*M* − 0.5·**u** (this ped) and *M* + 0.5·**u** (the partner): 1 m apart, facing each other.

**Control sub-task** (every frame): if the state is above 1 (or there is no partner, or the task
is complete) and the task is no longer valid or is complete, abort the sub-task urgently and end.
While the sub-task is the go-to (903), count frames; after 150 frames abort it urgently and end.
The ped drops any held entity. The variant's animation block is streamed in (below). Any look-at the
ped has is stopped (500 ms blend).

**Animation streaming.** Greet and deal need the `gangs` block, under the *gangs animations
wanted* rule. Chat and shove need no block (their sequence starts at once).

**Abort.** Partner tasks accept every abort through the sub-task's answer. The chat variant also
ends its scripted conversation when it stops.

### Stare at ped (257) — complex **[D]**

Parameters: the group of the staring ped, the target ped, a duration (ms).

- First sub-task: start the duration timer; stand still (203) for 500 + ⌊1000 × random fraction⌋ ms (500…1499).
- Next sub-task: after a turn (920): another such stand; after anything else: turn to face the
  target (920), 0.5 / 0.2.
- Control sub-task, every frame: keep the `gangs` block (gang anims rule). If the target exists and
  the timer has not run out: stare speech towards the target; look at the target (IK, "forever"
  9 999 999 ms, priority 5, 500 ms blend); if the gang anims are referenced and the target is within
  8 m of the group's leader, with probability 1/100 per frame start a gang gesture (empty-handed
  choice) in the partial-animation slot when it is empty, and keep the sub-task. Otherwise (target
  gone, timer out, no leader, or target farther than 8 m from the leader): stop the look-at (500 ms)
  and end the task.

### Say (301) — simple **[V]**

Parameters: speech context, duration (ms). Each frame the ped requests the speech context; the
task ends when the duration has passed since its first frame. It accepts every abort at once.

### Shake fist (302) — simple **[V]**

Plays `FUCKU` (default group), blend 4, as a partial animation. It ends when the animation is
deleted. Leisurely abort: the animation fades out (blend −4) and the task answers no; urgent or
immediate abort: the animation fades out and is detached; the task stops.

### Facial (303) — simple **[D]**

Parameters: facial type, duration (ms). The types map to animations of the default group:

| Type | 0 | 1 | 2, 4 | 3, 5 | 7 | 8 | 6, other |
|---|---|---|---|---|---|---|---|
| Anim | `facsurp` | `facsurpm` | `facurios` | `facanger` | `factalk` | `facgum` | none |

Per frame:
1. If the ped plays `factalk`: for type 7, with probability 40 % per frame the talk animation's
   speed is set to 0.5 + 2.5 × inclusive random; the task continues. For another type, its own animation
   (if any) is set to auto-delete and fades out (−4); the task ends.
2. First frame: if the animation already plays, end. Else blend it in (blend 4) and start the
   duration timer.
3. Later: if the animation is gone, end. When the duration has passed, fade it out (−4) and end.

Every abort is accepted; the animation fades out (−4).

### Facial (305) — complex: the facial controller **[D]**

Runs permanently in the facial secondary slot. At creation it chooses "chews gum" with probability
30 % (a random fraction × 100, truncated, above 70); the player never chews.

- First sub-task: pause (202) 5000 ms.
- Next sub-task: a dead ped gets a 5000 ms pause. A queued second request (type, duration) is
  played next. After a facial (303): a 5000 ms pause. Else a gum chewer gets *facial gum* (type 8)
  for 5000 ms; others a 5000 ms pause.
- Control sub-task: a dead ped: abort the sub-task immediately, then a 5000 ms pause. A "stop all"
  request (set while a facial plays): urgent abort, then a pause. If the ped plays `idle_chat` (the
  body chat animation): drop any queued second request, mark "talking", and if `factalk` is not
  playing start *facial talk* (type 7, no duration). When not chatting: if it was talking, end the
  talk with an urgent abort and a pause; else a queued first request starts (if the same type already
  plays, its timer is restarted with the new duration instead).
- Abort: only immediate aborts reach the sub-task; others are refused.

### Affect secondary behaviour (306) — simple **[V]**

Parameters: add (yes/no), secondary slot, task. One frame:
- add: if the slot is empty or its task accepts an urgent abort, a copy of the task is put in the
  slot and this task ends; otherwise it tries again next frame;
- remove: an existing slot task gets a leisurely abort and this task **keeps running** (it ends only
  in a later frame when the slot is empty) **(original behaviour)**.

It refuses every abort.

### Hold entity (307), pick up entity (308), put down entity (309) — simple **[D]**

These three share one body. Parameters: the entity, an offset, a bone, bone flags, an animation
(group and ID, or a named animation and block), whether the entity may be dropped when the
animation ends; pick up adds "move the ped until animation time *t*" and a target offset; put down
adds "release at animation time *t*" (default 0.6).

The animation ID 191 of group 0 means "no animation". The carry animations are in groups `carry`
(standing height), `carry05` (low) and `carry105` (floor): `liftup*`, `crry_prtial`, `putdwn*`.

First frame:
1. A put down with no entity and no animation takes over the entity of a hold (307) in the
   partial-animation slot, with its offset and animation group; its animation becomes `putdwn`;
   the height is chosen (below); the hold forgets the entity. With nothing to take, it ends.
2. The entity's collision is switched off; a physical object is made non-static and gets a
   "held" flag; its heading relative to the ped is remembered.

Each frame afterwards: if the animation has not started, start it (blend 4; the hold animation
additionally gets a "partial" flag; for pick up the end of the animation is reported, for the others
its deletion). If the animation is fading out and dropping is allowed, the entity is dropped (below).
Then by type:
- **Hold:** if the animation group is a carry group and the ped is a player whose *exit vehicle*
  button was just pressed, a put down (309) is given to the ped as a script-command event.
- **Pick up:** until the animation time reaches *t*, the ped is pulled towards the target offset
  (in the entity's frame), 0.1 of the remaining distance per time step, and turned to face the
  entity.
- **Put down:** if the partial-animation slot still holds a hold (307), it gets an urgent abort.

**Height of a put down.** A vertical probe from 0.65 m in front of the ped and 0.2 m above its
position, down 1.5 m: ground at or above (ped z − 0.2) → floor (`carry105`, release time 0.4333);
at or above (ped z − 0.7) → low (`carry05`, 0.3667); else standing (`carry`, 0.6).

**Attaching the entity** (every frame while held, after the animation checks): pick up waits until
the animation time reaches *t*; put down releases the entity (no throw) once the animation passes
*t*. Without an entity the task asks to be aborted. The entity copies the ped's visibility flag. It
is placed at the ped's position if the ped's "hold with bones" flag is off; else at the bone with
the offset, either in the bone's frame (bone flag 16), or at the bone position plus the offset
turned with the ped, oriented as the ped turned by the remembered relative heading.

**Dropping.** The entity's collision comes back, it ignores collisions with the ped. A
non-fixed object being thrown gets the ped's velocity plus 0.03…0.06 along the ped's forward
axis, ±0.03 sideways and 0.01 up (all units per frame); if it then collides it is placed instead.
Placing sets it static at the ped's feet (position z − 1 − the model's lowest point). Some special
objects dropped by a player make a quiet sound event (62) of range 60.

**Abort.** Urgent or immediate: the animation fades out (−4), the entity is dropped (thrown) and
the task stops. Leisurely: only the fade starts; the task answers no.

### Go pick up entity (310) — complex **[D]**

Parameters: the entity, the animation group to use.

- First sub-task: compute where to hold the entity (x −0.2, y − (the model's min y) − 0.2, z − (min
  z)) and turn the entity so that its long side suits a pick-up; stop it and make it static; choose
  the side to stand on: 0.4 m beyond the collision box on the side of the ped (x or y); go to point
  and stand still (903) to that point (in the entity's frame), move state walk, radius 0.2.
- Next sub-task: after the go-to, achieve heading (902) towards the entity. After the heading, pick
  up (308) with animation `liftup`, bone 6, flag 1, and with the group chosen from the height of the
  entity's lowest point (above the ped's z: floor group `carry105`, *t* 0.2; above ped z − 0.55: low
  group `carry05`, *t* 0.2667; else `carry`, *t* 0.6) — only when the parameter group is `carry`.
  After the pick up: put a hold (307) with `crry_prtial` of `carry` in the partial-animation slot
  (if empty) and end.
- Control sub-task: keeps the group's block referenced. A pick up that has neither an animation nor
  a dropped entity 8000 ms after it started is aborted and the task ends. The heading (902) is
  aborted after 5000 ms. While a player walks there, a sprint, a "jump/other" button, or a stick push
  above 0.75 of full range more than 45° away from the walking direction aborts the task.

### Hand signal, simple (425) — simple **[D]**

Parameters: the hand animation ID (or none), blend, "fat hands". Plays one of the gang sign
animations `gsign1` … `gsign5` (chosen uniformly) on the ped: the two-handed group `handsignal`
when the ped holds nothing, has no arm IK and is unarmed, else the left-hand group `handsignalL`.
With a hand animation, small hand objects are created and animated (left: model `SHANDL` or
`FHANDL` with group `lhand`; right, only for two hands: `SHANDR` / `FHANDR` with `rhand`).
It does not start while there are 149 or more temporary objects, or while the ped has an arm IK
chain; it ends when the animation finishes. The hand objects are removed when the task is deleted.

### Hand signal, complex (426) — complex **[D]**

Parameters: hand animation ID (−1 = by ped type), blend. By ped type: 7 → `lhgsign1`/`rhgsign1`,
8 → 2, 9 → 3, 14 → 4, 11 → 5; other types: no signal (the task ends). Models 103, 105 and 107 use
fat hands. It does not start while the ped has an arm IK chain.

1. First sub-task: stand still (203) for 0 ms "endless" while the two hand models and the `ghands`
   block stream in.
2. Control: when everything is referenced and the sub-task is the stand, it becomes a sequence:
   stand still random fraction × 1500 ms, then hand signal (425).
3. The task ends after the sequence. On deletion the references are released (the block is
   unloaded if nothing else uses it).

### Gang leader (1201) — complex **[D]**

Parameter: the gang group. It keeps the `gangs` block (gang anims rule).

- Next sub-task: after a stand still (203) or a hand signal (426), turn to face (920) a random
  member of the group if one exists. Else, with 3 or more members, with probability 96 %, stand
  still for 5000 ms. Else start a timer of 15 000 + ⌊15 000 × random fraction⌋ ms (15 000…29 999) and wander as a gang (912), move state
  walk, random heading, 5000 ms, 0.05.
- Control sub-task, every frame:
  1. If wandering and the timer has run out and the ped is within √2 m of a path node: the group's
     default task allocator becomes type 5 (see [groups.md](groups.md)); stand still 500 ms.
  2. A pending smoke exhale (see below) plays the `exhale` particle effect at the ped's head when
     its timer runs out.
  3. Scan for things (below).
  4. Only while visible on screen: with no look-at running, probability 4 % per frame: look at a
     random group member for 3000…5000 ms.
  5. With gang anims and the ped not running: if empty-handed and nothing plays in the
     partial-animation slot: per frame, probability 5/500 a gang gesture, 1/500 a hand signal (426).
     If holding the bottle or cigarette: while a drinking or smoking anim plays, stop the look-at and
     (in the first half second of the anim) arm a 2700 ms timer for the smoke exhale; say context 23
     (bottle) or 200 (cigarette) at volume 0.2 every frame; with probability 1/500 per frame and no
     drink/smoke playing: the nearest group member within 4 m who holds nothing and is unarmed says
     24 (bottle) or 201 (cigarette), gets a *pass object* event (89), and the leader starts pass
     object (1211) as giver; else with probability 1/100 per frame the held object plays a gesture
     (the holding choice). Nothing of this while a pass object (1211) is active.
- **Scan for things** (when its timer allows; it starts free): one random draw *r* (0…99):
  - *r* < 5: for each vehicle the ped sees that is an automobile, not reserved for leaning, not
    created by a mission, within √300 m and with a height difference under 5 m: the group gets a
    *lean on vehicle* event (92) for that vehicle with a duration of 10 000…25 000 ms; the scan
    timer becomes 60 000 ms.
  - *r* = 20: the first ped seen who is a random ped of the leader's ped type, not in this group,
    on foot, not in the player's group (and not a gang wanderer that refuses): if in no group and
    the group has fewer than 7 followers, it gets a *be in group* task by script-command event and
    joins as follower. Then the member nearest to it is found; if that distance is between 4 and
    10 m, both get a *create partner task* event (70) of a random kind 0…6 (0 = deal, 1…6 = greet
    with handshake style 0…5), meeting fraction 0.5, the newcomer as lead speaker. The scan timer
    becomes 10 000 ms.
- Abort: the sub-task's answer.

### Deal (1202) — complex, a partner variant **[D]**

Created as a gang member's response to a *create partner task* event of kind 0. Exchanges: 1;
always faces the partner. Sequence: turn to face the partner (920, 0.5 / 0.02), then `dealer_deal`
(lead speaker) or `drugs_buy` (the other), group `gangs`, blend 4.

### Greet (1203) — complex, a partner variant **[D]**

Exchanges: 1; always faces the partner. Parameter: handshake style 0…5. Sequence:
1. Turn to face the partner (920, 0.5 / 0.001).
2. The handshake animation of group `gangs` by style: 0 `hndshkaa`, 1 `Hndshkba`, 2 `Hndshkca`
   (lead) / `Hndshkcb` (other), 3 `Hndshkda`, 4 `Hndshkea`, 5 `Hndshkfa`; blend 4.
3. Four random times *t0…t3*, each 3000 + ⌊4000 × random fraction⌋ ms (3000…6999), drawn in this
   order, then a "second round" draw (C `rand()` below 16383: about 50 %).
   Lead speaker: hand signal (1214); stand still 1000 ms; stand still *t0*; chat (416) for *t1*; if
   second round: stand still *t2*, chat *t3*.
   Other: stand still 1000 ms; hand signal (1214); chat *t0*; stand still *t1*; if second round:
   stand still *t2*, chat *t3*.

### Partner chat (1204) — complex, a partner variant **[D]**

Created by script and as the response to a *chat partner* event (19) (4 exchanges, meeting
fraction 0.5, with a scripted conversation, ends if the conversation cannot start). Does not face
the partner after meeting; the meeting point is not pushed apart.

Sequence per exchange: turn to face the partner (920, 0.5 / 0.001), then:
- With a scripted conversation (the non-lead copies the lead's setting): the exchange index is
  3 − *n* (with *n* the exchanges left, after this one was counted); the conversation table has up to
  4 exchanges, each with two speech lines; at the last exchange of the conversation *n* becomes 0.
  Lead: chat (1218) as speaker then as listener, both with the exchange's first line. Other: chat
  (1218) as listener then as speaker, with the second line.
- Without: *h* = (16·*n* + meeting point x + y + z) truncated, masked to 0…127; *a* = *h*/128;
  *t0* = 3500 + 3000·*a*, *t1* = 3500 + 3000·(1 − *a*) (ms, truncated). Lead: chat (416) *t0*,
  stand still *t1*. Other: stand still *t0*, chat (416) *t1*.

Abort: if the sub-task accepts, an active conversation is ended.

### Gang hassle vehicle (1205) — complex **[D]**

Parameters: the vehicle, "attack after the timer" flag, stop distance *s*, side offset *o*.

- First sub-task: remember the driver; refuse (end) if the vehicle's collision box is wider than
  4 m or longer than 8 m, or it has no free hassle position (six positions per vehicle, each taken
  by one ped; the vehicle hands out the first free one). Take the position and compute the target
  offset in the vehicle's frame (x across, y forward; box = the collision model's bounding box):

  | Position | 0 | 1 | 2 | 3 | 4 | 5 |
  |---|---|---|---|---|---|---|
  | x | min x − *o* | max x + *o* | min x − *o* | max x + *o* | 0 | 0 |
  | y | ½ max y | ½ max y | ½ min y | ½ min y | min y − *o* | max y + *o* |

  (0/1: left/right of the front half, 2/3: left/right of the rear half, 4 behind, 5 in front.)
  Drop any held entity, start a timer of 150 000…249 999 ms (random int). A ped in a vehicle first
  leaves it (704).
- Next sub-task: none after a flee; a vehicle with health under 250: smart flee entity (911) from it
  (30 m); after a track (925) or kill (1000): end; else track entity (925) of the vehicle at the
  offset, 10…40 m.
- Control sub-task: keep the `gangs` block. After the timer, with the attack flag: kill ped on foot
  (1000) on the driver. If the vehicle lost its driver: hassle ped (1212) on the former driver, mode
  2 (attack flag) or 1, 12 000…20 000 ms. Close to the target (tracked distance squared under 4),
  visible, no look-at, random int in [0, 100) above 60 (39 %): look at the driver for a random
  1000…2999 ms. Then a three-state
  machine:
  - 0 approach: when the partial slot is empty, 39 % per frame a shake fist (302) there; say context 257; within *s*:
    state 1.
  - 1 face: set the wanted heading to the position's heading (facing the vehicle side); within *s*
    and within 0.05 rad: state 2; beyond *s*: state 0.
  - 2 hassle: tracked distance squared above *s*² + 0.05: state 0; heading off by 0.1 rad or more:
    state 1; say one of
    contexts 254, 255, 256; with gang anims and not running, when the partial slot is empty, draw
    0…199: > 166 `shake_cara`, > 133 `shake_carSH`, > 100 `shake_carK`, > 70 a gang gesture, > 60 a
    hand signal (426), > 40 back to state 0. When one of the three shake animations passes its hit
    time (0.5 s, 0.7 s, 0.5 s), the vehicle is pushed (a turn force of 0.02 × its mass, upwards,
    at its side) and a fight-hit is processed against it (its health is restored afterwards); a
    vehicle impact sound plays.
- Deleting the task frees the hassle position.

### Gang follower (1207) — complex **[D]**

Parameters: the group, the leader, the follower's slot index, its offset, a range. The offsets are
the formation table of [groups.md](groups.md): when the leader walks, runs or sprints, the slot's
moving offset is turned with the leader's heading each frame; when the leader is still, the slot's
fixed offset is used in world axes and only refreshed after the leader moved more than 3 m.

- First sub-task: no leader: end. In the leader's vehicle: car drive (709). In another vehicle:
  leave it (704). If following is on and the ped is not stuck (stuck counter ≤ 30): seek entity with
  XY offset (907) on the leader (50 000 ms, retarget 1000 ms, radius 0.5, 5, 2), move state sprint,
  tracking. Else stand still 500 ms.
- Next sub-task: no leader: end. A follower marked "leaving" whose sub-task was a pass object
  (1211) leaves the group and gets a gang wander (912) in its primary slot (30 000 ms). If stuck, or
  if the sub-task was a seek while the leader stands: stand still 500 ms (a player leader makes the
  follower say context 90, volume 0.3). After a stand or a hand signal (426): a leaving follower
  signals at the leader (1210); else 1 in 30: turn to face a random member (or the leader); else
  pause (202) 50 ms. After a car drive: the first sub-task again. Following on: the seek again.
  Else stand 500 ms.
- Control sub-task: no leader: abort urgently and end. In a car: nothing. While seeking: refresh
  the seek offset, set its stand-still radius to 2; if a simple go-to is active (not a route), aim at
  leader + offset; when the leader moves and the follower is behind the target line, aim 2 m further
  ahead and, if within (go-to radius + 1), slow the walk animation by 0.0125 per frame (not under
  0.85), else bring its speed towards the normal speed in 0.0125 steps. Stuck (counter > 8) and
  within 8 m: the seek is aborted, the offset becomes the vector to the leader, stand 500 ms.
  The anim-sync ped flag is set while the speed is being adjusted. Keep the `gangs` block. In a group
  of more than 3 members that is not marked special, a non-player follower is marked "leaving" with
  probability 1/2000 per frame. The pending exhale effect, look-at at random members (4 %),
  gestures, drink/smoke speech and passing work as for the gang leader, except: the giver says 23
  (bottle) or 200 (cigarette) with a 1500 ms delay, or the receiver says 24 / 201 (50 % each); a
  gesture or hand signal at walk speed 0 also says one of contexts 45 (30 %), 166 (50 %), 24, 201
  (10 % each).
- Abort: the sub-task's answer; when it stops, the anim-sync and drinking flags are cleared.

### Walk alongside ped (1208) — complex **[D]**

Parameters: the ped to walk with, give-up distance. The side offset is set by *be in couple*.

- First sub-task: in a vehicle: leave it (704). Else seek entity with XY offset (907) on the ped,
  50 000 ms, retarget 1000 ms, radius 0.5, 5, 2, move state sprint, tracking.
- Next sub-task: after a stand (203) or leaving the car: the seek; after the seek: stand still 10 ms.
- Control sub-task: no ped: abort urgently and end. Farther than the give-up distance (horizontal):
  end. While seeking: same speed matching as for the gang follower but with these limits: target
  2 m ahead when within √2 m, slow down (−0.0125, min 0.85) when closer than 0.25 m and the other
  speeds up (+0.0125, max 1.25), the reverse when farther; the anim-sync flag is set on both. Stuck
  (counter > 8) and within 2 m: abort the seek, the offset becomes the vector to the other ped, stand
  still 10 ms.

### Partner shove (1209) — complex, a partner variant **[D]**

The response to a potential collision with a ped while walking (lead speaker, 1 exchange, meeting
fraction 0.5). Sequence: turn to face (920, 0.5 / 0.001), then the lead plays `Shove_Partial` and
the other `handsup` (default group), blend 4.

### Signal at ped (1210) — complex **[D]**

Parameters: the ped, an initial pause (ms, −1 = random), "gesture at end".

- First sub-task: needs the gang anims to be wanted; stop any hand signal; look at the ped (5000 ms);
  turn to face (920, 0.5 / 0.2).
- Next: after the turn: stand still for the pause (−1: random fraction × 2000 ms). After the stand:
  do hand signal (1214). After that, with gang anims and "gesture at end": a gang gesture (empty-
  handed) as a body animation. Then end.
- Control: keep the `gangs` block; the wanted heading always points at the ped.

### Pass object (1211) — complex **[D]**

Parameters: the partner, giver (yes/no). Neither ped may be a player.

- First sub-task: remember the giver's held entity. If the peds are within 1.5 m: a 1000 ms timer,
  the hand target is the partner's position plus half the vector from this ped to the partner (a
  point beyond the partner, not the midpoint) **(original behaviour)**, turn to face the partner
  (920, 0.5 / 0.2).
- Next: after the turn, the right arm points at the midpoint (arm IK, 250 ms blend), and the ped
  stands still "forever". Otherwise the arm IK is stopped (500 ms) and the task ends.
- Control: when the timer runs out, the receiver takes over the giver's hold (307): the giver's
  hold drops the entity without throwing, and the receiver gets a hold of it in its partial slot
  (bone 6, flag 16, no animation). Then the arm IK stops and the task ends.

### Gang hassle ped (1212) — complex **[D]**

Parameters: the ped, mode (0 jeer, 1 hassle, 2 hassle then attack), minimum and maximum time.

- First sub-task: a timer of min + random × (max − min); seek entity (907) on the ped, radius
  3 + 2 × inclusive random (3…5 m), 2, 2.
- Next: after a kill (1000): end. Else the seek again (new random radius).
- Control: no ped: end. When the timer runs out: mode 2 attacks (kill ped on foot, 1000); mode 0
  ends. Keep the `gangs` block; when nothing plays in the partial slot: draw 0…199: 51…55 a gang
  gesture, 100 a hand signal (426). Mode 0 says context 86 each frame; modes 1 and 2 use stare
  speech.

### Wait for ped (1213) — complex **[D]**

Parameters: the ped to wait for, a distance, a timeout (ms), "look at the ped".

- First sub-task: start the timer; stand still "forever".
- Control: if the ped is dead, a *dead ped* event (11) about it is given to the waiting ped with
  response task 600, and the task ends. When the timer runs out: end. If the ped is walking
  alongside someone, the test point is the walk-alongside offset transformed by **the waiting ped's**
  matrix **(original bug)**, minus the other ped's position; else the vector between the two. Within
  the distance: end. With "look at", every 11th frame the wanted heading is turned towards the ped.
- It accepts every abort.

### Do hand signal (1214) — simple **[D]**

A wrapper used by greet and signal-at. Off screen it ends at once. The first frame, if the
partial-animation slot is empty, it puts a hand signal (426) there; if the slot holds a hand signal
already, it ends; else it asks that task to abort urgently and retries. Afterwards it ends when the
slot no longer holds a hand signal. It accepts every abort.

### Be in couple (1215) — complex **[D]**

Parameters: the partner, leader (yes/no), "hold hands", "look at each other", give-up distance.

- Next (and first) sub-task: no partner: end. Leader: standard wander (912), random heading (eight
  sectors). Other: walk alongside (1208) the partner with the give-up distance. Arm IK is stopped.
- Control: ends (stopping the arm IKs) if the partner is dead, does not run a matching couple task
  (leader ↔ non-leader) naming this ped, either ped has no active couple task, or the horizontal
  distance exceeds the give-up distance. The partner's side (left/right of the partner's right axis)
  sets the walk-alongside offset of the non-leader to ±1.05 m sideways. A leader more than 2 m ahead
  waits (1213, distance 0.75, 20 000 ms) if it does not wait already. Holding hands: within 1.5 m,
  the arm on the partner's side points at the midpoint (250 ms blend, at most 30°); farther, the arm
  IKs stop. Looking: for each ped without a look-at, probability 19 % per frame, look at the other
  for 2000…4000 ms.
- Abort: always accepted. A damage (9), gun shot (15) or gun aimed at (31) event is also passed to
  the partner. The arm IKs stop.

### Go to vehicle and lean (1216) — complex **[D]**

Parameters: the vehicle, lean duration.

- First sub-task: if the vehicle is free for leaning, reserve it and compute the lean point: 0.5 m
  beyond the collision box on the ped's side (left or right). Already within 1 m: end. Else go to point
  and stand still (903), walk, radius 0.05. A reserved vehicle: end.
- Next: after the go-to, achieve heading (902) facing away from the vehicle side; after the heading
  or a stand: lean on vehicle (1217) if the `gangs` block is referenced, else stand 500 ms.
- Control: end (releasing the reservation) if the vehicle is gone, the ped is stuck (> 30), the
  vehicle has a driver or moves (> 0.01 at the ped), or the lean point moved more than 0.1 m. Keep
  the `gangs` block.
- Abort: immediate: abort and release; else release only if the sub-task agrees.

### Lean on vehicle (1217) — simple **[D]**

Parameters: vehicle, duration (ms; negative = until told), skip lean-in. The ped ignores collisions
with the vehicle while leaning; move state still.

1. Unless skipped, play `leanIN` (group `gangs`, blend 4); when it finishes: `leanIDLE` (blend 1000)
   with the duration timer.
2. When the timer runs out: `leanOUT` (blend 1000); when it finishes the task ends.
3. A leisurely or urgent abort requests the lean-out: during `leanIN` that animation fades out (−8),
   during `leanIDLE` `leanOUT` starts, during `leanOUT` it plays at speed 3. Immediate abort: stop
   at once.

### Chat (1218) — complex **[V]**

Parameters: speaker (yes/no), partner, stage, speech line. One line of a partner chat.

- First sub-task: speaker: says the line (if ≥ 0), records an *interesting event*; for lines 164,
  167 or 168 one of `endchat_01`, `endchat_02`, `endchat_03` (default group, uniform); other lines:
  chat (416) "forever". Listener: stand still "forever".
- Control: done (then an urgent abort of the sub-task ends the task) when the partner's chat task is
  at an earlier stage, or when both are on the same side and the partner is not done. A speaker who
  has stopped speaking ends the listener's and its own step; and after 50 silent frames both are done.

### Gang join respond (1219) — complex **[V]** (next sub-task writer-read)

Parameter: yes/no. Turn to face the player (920); wait for the `gangs` block (stand 250 ms, at most
10 times, then end); play `Invite_yes` or `Invite_no`; end. The wanted heading always points at the
player. Every abort is accepted.

### Prostitute solicit (1309) — complex **[D]**

Parameter: the client (the player). The service is valid while the client is the player, driving
(on the driver seat, upright, not on its side, his simplest task being car drive) a car with
passenger seats that is not flagged as unsuitable by its handling, the prostitute is either on foot
with the car empty of passengers or already its only passenger, the two are within 10 m, and no
mission or co-op game prevents it.

- First sub-task: remember the car position; the player's current prostitute becomes this ped;
  seek entity with XY offset (907) on the car to the nearer of two door points (radius 1, 2, 2).
- Next: after the seek: look at the client 5000 ms, turn to face (920). After the turn: say 192,
  show text `PROS_04` for 5000 ms, stand 5000 ms. After the stand (if the player accepted): if he
  has under $20 (and no money cheat): text `PROS_06`, `PROS_09`, end; else enter car as passenger.
  After entering: say 197, remember the car position, car drive (725). After leaving: look 2500 ms.
- Control: the main state machine (accept with horn button, decline with another button, the
  car must not move away (> 4 m) during the approach, a parked spot is required: car speed below
  0.75 m/s and no peds within 7.5 m (and no cop with line of sight while unwanted), the rocking with
  random impulses whose interval shortens with time, $2 per second paid, +2 health per second, the
  end texts `PROS_01`, `PROS_02`, `PROS_09`) is **[?]**: see Open questions.

### Use mobile phone (1600) — complex **[D]**

Parameter: talk duration (ms; negative = until told).

- First sub-task: set the "on phone" flags; remember the weapon in hand and switch to no weapon;
  forbid weapon changes; stand still once; `PHONE_in` (default group, blend 4, type 1602).
- Next: after `PHONE_in`: start the talk timer (if ≥ 0) and play `PHONE_talk` (type 1601); after
  the talk: `PHONE_out` (type 1603); after `PHONE_out`, if an abort was requested and the task is
  not quitting: pause (202) 1000 ms; after that pause, unless quitting, the whole call starts again
  (first sub-task). Otherwise the task ends, clearing the flags.
- Control: at `PHONE_in` time 0.85 the phone model (330 `cellphone`) is attached; at `PHONE_out`
  time 1.566 the phone is put away and the saved weapon comes back; when the talk timer runs out,
  `PHONE_out` starts. For a player, sprinting is disabled and the on-foot control runs in "walk only"
  mode.
- Abort: immediate: the sub-task's answer; if it agrees the phone is put away. During the 1000 ms
  pause: yes. An *on fire* event (58) on a player: yes. Else (other events mark "abort requested"):
  the talk timer restarts with the talk duration, a running `PHONE_out` is asked to stop, and the
  answer is no.

### Use goggles (1604) — complex **[V]**

Plays `goggles_put_on` (group `goggles`, blend 4) as task 1605 (put on) or 1606 (take off),
depending on whether the ped wears goggles. When it ends, the goggles are put on (with a sound) or
taken off. Weapon changes are forbidden, the player cannot sprint. Abort: the sub-task's answer.

### Animation tasks with an instance type: chat (416), hands up (413), use ATM (420), scratch head (421), look about (422) — simple **[V]** (IDs and animations) / **[D]** (timing)

| Type | Name | Animation (default group) | Kind |
|---|---|---|---|
| 413 | hands up | `handsup` | timed: runs for the given ms |
| 416 | chat | `idle_chat` | timed |
| 420 | use ATM | `ATM` | runs once |
| 421 | scratch head | `XPRESSscratch` | runs once |
| 422 | look about | `idle_hbhb` | timed |

Timed ones blend in at 4 and out at −4 (see the run-anim tasks on [tasks-misc.md](tasks-misc.md)).

## Interactions

- [tasks.md](tasks.md): framework, slots, type table. [events.md](events.md): the events named
  above (11, 19, 58, 62, 70, 89, 92, script command, group event).
- [groups.md](groups.md): gang groups, formations, follower offsets, the default task allocator.
- [../peds/animation.md](../peds/animation.md) and [../formats/anim-config.md](../formats/anim-config.md):
  animation groups and IDs. [../peds/ped.md](../peds/ped.md): move states, held objects, IK.
- [../audio/speech.md](../audio/speech.md): speech contexts and scripted conversations.
- [tasks-movement.md](tasks-movement.md): go-to, seek, turn, wander tasks used as sub-tasks.
- [tasks-combat.md](tasks-combat.md): kill ped on foot (1000). [tasks-vehicle.md](tasks-vehicle.md):
  leave / enter car, car drive.

## Fidelity notes

- Many tests are per frame with a fixed probability (gestures, look-ats): the rate of gestures
  depends on the frame rate.
- Wait for ped transforms the walk-alongside offset by the waiting ped's own matrix
  **(original bug)**.
- Affect secondary behaviour in "remove" mode does not end in the frame it removes.

## Open questions

- Prostitute solicit control sub-task: not verified; the reconstruction is a partial draft.
- Task type 1206 lies inside the gang range but no task of that type exists in the executable.
- Most [D] entries above were not checked by an independent reader; their constants were checked
  against the executable, their branch structure was not.
- The exact rules of the scripted conversation (which lines, how they are chosen) belong to
  [../audio/speech.md](../audio/speech.md).
