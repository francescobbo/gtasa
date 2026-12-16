# Task catalogue: miscellaneous

## Purpose

This page describes the tasks that do not belong to movement, combat, vehicles or ped-to-ped
interaction: using **ped attractors** (cash machines, benches, bus stops, shelters and the other
"use me" points that models carry), the **task sequence** that scripts build, look-at and arm
pointing through **IK**, the **interior** tasks (people in houses, offices and shops), **script
brains** run by peds, a few small waiting and switching tasks, and the generic **animation**
tasks that many other tasks create. The task framework (simple and complex tasks, the three hooks
of a complex task, abort urgencies, task slots, the type ID table) is on [tasks.md](tasks.md);
this page only says what each task of this family does.

Sources and confidence: see the marks per section. **[V]** here means the functions compile
byte-identical, or the writer read the original's machine code for the stated fact
("writer-read" in the provenance file; independent verifier agents could not be started for this
page). **[D]** facts come from a reconstruction that does not yet match byte for byte.

## Concepts

- **Ped attractor**: a point on a model (a 2D effect of type 3, see
  [../formats/ide.md](../formats/ide.md) and [../formats/dff.md](../formats/dff.md)) or a point a
  script creates, where peds go to do something: use a cash machine, sit, wait for a bus, and so
  on. Peds that arrive while the point is busy form a **queue**. The engine keeps one
  **attractor record** per (effect, owning entity) while at least one ped uses it. See
  *Ped attractors* below.
- **Attractor kind** (the byte at the start of the effect record): 0 cash machine, 1 seat, 2 bus
  stop, 3 pizza counter, 4 shelter, 5 script trigger, 6 look-at point, 7 scripted (paired), 8 park
  (sunbathing spot), 9 step (sitting on steps). Names are given by the task each kind starts
  (below) **[V]** (the kind → task table) / **[D]** (the descriptive names).
- **Script sequence**: a list of up to 8 tasks that a script records once and then gives to many
  peds; each ped plays its own copy. The 64 sequences live in one shared **sequence store**.
- **Timer** (used by several tasks here): a start time, a length in ms, a "running" switch and a
  "restart pending" switch. "Out of time" means: if restart is pending, the start time becomes now
  and the switch clears; then the timer is out of time when start + length ≤ now (the game's
  millisecond counter, [../core/timer.md](../core/timer.md)). "Time left" = start + length − now
  while running, else 0. **[V]**
- **IK task**: the secondary task slot 5 holds an **IK manager** (265) with 4 chain slots: slot 0
  is the look-at (266), slots 1 and 2 are arm-pointing chains (272). The bone solver itself is on
  [../peds/animation.md](../peds/animation.md).
- **Run-animation family**: one simple task kind that plays one animation and finishes when it
  ends. Its type number is chosen **per task instance** by the code that creates it (see
  *Generic animation tasks*).
- **Move state**: still (1), walk (4), run (6), sprint (7), as in [tasks.md](tasks.md).
- **Random helpers**: "integer in [lo, hi)" and "float in [a, b]" are the shared helpers of
  [../core/random.md](../core/random.md) (*Range formulas*); "unit float, exclusive" likewise.

## Data

### Attractor record **[V]** (layout of values) / **[D]** (use)

Made when the first ped registers at an (effect, entity) pair; deleted when its last ped leaves.

| Value | Meaning |
|---|---|
| effect, entity | the attractor effect and the entity whose model has it (none for a script effect) |
| position | the effect's position, transformed by the entity's matrix (identity without entity) |
| queue direction | the effect's **first** vector (`v1 v2 v3` of the IDE line), rotated by the entity's matrix |
| use direction | the effect's **second** vector (`v4 v5 v6`), rotated likewise |
| script name | the effect's 8-character name |
| approaching list | peds registered but not yet arrived |
| queue | peds that arrived; the first is the **head** (the user) |
| task list | (ped, task, "taken") entries: the task the attractor wants each ped to run |
| move state | given by the first registering task (walk, run or sprint) |
| per-kind constants | see the table below |

Per-kind constants (the same for every effect of a kind) **[V]** (writer-read of the record's
constructors' arguments) :

| Kind | Max peds | Spacing (m) | Achieve-queue time | Shuffle time | Arrive range | Heading range | Δ position (m) | Δ heading (rad) |
|---|---|---|---|---|---|---|---|---|
| 0 cash machine | 5 | 1.0 | 30000 | 3000 | 0.2 | 0.15 | 0.1 | 0.1 |
| 1 seat | 1 | 1.0 | 30000 | 3000 | 0.125 | 0.1 | 0.1 | 0.1 |
| 2 bus stop | 5 | 1.0 | 30000 | 3000 | 0.2 | 0.1 | 0.1 | 0.1 |
| 3 pizza | 5 | 1.0 | 30000 | 3000 | 0.2 | 0.1 | 0.1 | 0.1 |
| 4 shelter | 5 | 1.0 | 30000 | 3000 | 0.5 | 6.28 | 0.1 | 0.1 |
| 5–9 | 1 | 1.0 | 30000 | 3000 | 0.125 | 0.1 | 0.1 | 0.1 |

The two times are handed to the "go to attractor" task (915, on
[tasks-movement.md](tasks-movement.md)), with the arrive and heading ranges **[D]** (their exact
use there is that page's). The pizza kind has one extra value, 2000.0, whose reader is not traced
**[?]**.

The manager keeps one list of attractor records per kind. A global list holds every task the
attractors have handed out that no ped has taken yet (see step 4 below).

### Sequence store **[V]**

64 sequences, each: 8 task slots, a current index, a **repeat mode**, a repeat counter, an
"in use" (open) flag, a **reference count** (how many "use sequence" tasks point at it) and a
**flush-when-released** flag. One global value names the **open sequence** (−1: none). Sequences
0–31 belong to normal scripts, 32–63 to mission scripts.

### Scripted brain table **[V]**

48 entries of (ped, task): the task a script brain has given to a ped (see *Use scripted brain
(1800)*). The ped is held by an entity reference (cleared if the ped is deleted).

## Behaviour

### Ped attractors

**Who starts it.** A ped's attractor scanner (part of its event scanner, see
[events.md](events.md)) proposes the nearest usable attractor as an event; the response is "use
effect" (233) or its running/sprinting forms. Scripts can give the same tasks directly. Before a
ped is sent, the engine checks that the attractor has **space** (no record yet, or approaching +
queued < max peds). **[D]**

**Places in the queue** **[V]** (writer-read). For queue place *k* (0 = the head):

- position = record position − (queue direction × k) × spacing, each product rounded to float;
  for k > 0, x and y each get + a "float in [−Δ position, +Δ position]" (the inclusive helper, one
  draw for x, then one for y);
- heading: for k = 0 the heading of the use direction, else the heading of the queue direction
  plus a "float in [−Δ heading, +Δ heading]". "Heading of v" is *Heading between two points* of
  [../core/math.md](../core/math.md) with point 1 = (v.x, v.y) and point 2 = (0, 0).

Shelters (kind 4) have no line: the first time any shelter needs a place, the game makes 5
offsets (shared by all shelters for the rest of the session): each a random angle "float in
[0, 2π)" (inclusive helper on [0, 2π]) and a radius "float in [0, 2]", re-drawn (both) while it is
closer than 1.0 m (squared distance < 1) to an earlier one; place *k* = record position + offset
*k*. **[D]**

**Steps** **[D]** unless marked:

1. **Register** (the ped wants to use effect E of entity X) **[V]**: refused if E is neither a
   script effect nor one of X's model's effects, if the ped is already with an attractor for
   (E, X), or if the effect is not an attractor. The record for (E, X) is found, or made and added
   to its kind's list. Then the ped joins: if it is already in the approaching list it is
   **removed** from it and the join fails; if approaching + queued ≥ max peds the join fails;
   otherwise it is appended to the approaching list and its task becomes **go to attractor**
   (915) toward place *k* = the current queue length, with the record's achieve-queue time and
   move state. Note: the record is returned to the caller even when the join failed (the caller
   then finds no task for the ped).
2. **Arrive** (the go-to-attractor task reports arrival): if the ped is not queued yet, it is
   appended to the queue and removed from the approaching list, and every remaining approaching ped
   gets a new go to attractor (move state walk) to the new last place. Then: the head gets **use
   attractor** (235), or **use paired attractor** (246) for kind 7; any other queued ped gets
   **wait at attractor** (234) with its queue index.
3. **Leave** (a ped is done or gave up): for every ped behind it at index *k*, a new task: a
   sequence (244) of [stand still (203) for k × 2000 ms; go to attractor to place k − 1 with the
   **shuffle** time, move state walk]. The leaver is removed from the queue and the task list.
   Approaching peds are re-sent to the new last place. Shelters skip the shuffle (only the
   approaching peds are re-sent). A ped that leaves while still approaching is simply removed
   from the approaching list. When a record has no approaching and no queued peds left, it is
   removed and deleted.
4. **Task hand-over** **[V]**: setting a ped's task replaces (and deletes) the previous one if
   that one was never taken; the new task is added to the global "not yet taken" list. When the
   ped's "use effect" task asks for its task, the entry is marked taken and removed from that list;
   the task that runs is the one the record holds (the record keeps ownership).

### Sequence store and script commands **[V]** (writer-read) unless marked

Script commands work on the store as follows (command numbers are data in the scripts, see
[../formats/scm.md](../formats/scm.md); their full description belongs to the script pages):

- **Open sequence** (0x615): find a free sequence (mission scripts 32–63, others 0–31; free =
  not in use and slot 0 empty; the lowest index wins). None: the handle −1. Else: mark it in use,
  delete its tasks (index, repeat mode, repeat counter to 0), make it the open sequence, return its
  handle.
- While a sequence is open, a task command whose ped handle is −1 adds its task to the open
  sequence (into the first empty slot; with all 8 used the task is deleted). **[D]** (the
  add-or-give choice is in a non-matching function)
- **Close sequence** (0x616): clears the named sequence's "in use" flag and sets the open
  sequence to −1.
- **Set sequence to repeat** (0x643, handle, value): writes the value as the repeat mode of the
  **open** sequence, not of the one the handle names **(original bug)**. With no sequence open
  this writes outside the store (index −1) **(original behaviour: writes before the table)**.
- **Perform sequence** (0x618, ped, handle) gives the ped "use sequence" (275) on that sequence.
- **Clear sequence** (0x61b): clears "in use"; if its reference count is 0 its tasks are deleted
  now, else it is marked flush-when-released. Mission clean-up does the same for a mission's
  sequences.

### Generic animation tasks

All tasks of this family share one base behaviour **[V]** unless marked.

**State.** The running animation (or none); a **finished** switch (set by the animation's end
callback); a **don't-blend-out** switch (bit 2 of the task flags, the last constructor argument
of each variant); for the named-animation task also a **non-interruptable** switch (bit 1).

**Abort request** (urgency *u*, event *e*):

1. Blend rate b = −4.0; if *u* is immediate: don't-blend-out is cleared and b = −1000.0.
2. Else if non-interruptable and *e* exists and is not a script-command event (32): answer **no**.
3. If *e* is a script-command event whose task is a named animation (401): the animation is only
   marked "delete when it ends" (it keeps playing). Otherwise, if there is an animation: it is
   marked "delete when it ends" and, unless don't-blend-out, it fades: if the animation has flag
   0x10 its blend rate becomes b, else the ped's group idle animation (ID 3 of the ped's animation
   group, `idle_stance` in the default group) is blended in at rate −b.
4. If *u* is urgent or immediate, or don't-blend-out is set: the animation is detached (its end
   callback replaced by a no-op), the task is marked finished, answer **yes**. Else answer **no**
   (the task ends when the animation's end callback fires).

**Type numbers** **[V]**:

| Variant | Plays | Type number |
|---|---|---|
| run animation | (group, ID) | given by the creator; 400 when the creator gives none |
| run named animation | (block, animation name) | always 401 |
| run timed animation | (group, ID) for a time | given by the creator; 402 when none |
| run animation looped middle | (group, ID) or (block, name) | 424 |
| abseil | `abseil` (default group ID 152) | 423 |

**Copies lose the number (original bug)** **[V]** (writer-read): copying ("cloning") a run
animation always gives type **400**, a run timed animation **402**, whatever number the original
had. Every path that copies tasks (sequences, group tasks, script tasks: [tasks.md](tasks.md))
therefore turns, for example, "idle sunbathing" (429) into 400.

**Run animation, per frame** **[V]**: finished → done. If it has no animation and the ped is not
already playing an animation with the same ID, the animation (group, ID) is blended in at the
task's blend rate, and its end callback set. (If the ped already plays that ID, the task waits,
checking again each frame.) Not finished → not done.

**Run timed animation, per frame** **[D]**: finished → done. If its timer runs and is out of time,
it asks itself for a **leisurely** abort (so the animation fades and the task ends when it is
deleted). If it has no animation and the ped does not play that ID: the timer starts with the
task's duration, the animation is blended in, and the task finishes when the animation is
**deleted** (not when it reaches its end).

**Run named animation (401)** **[D]**: parameters: animation name, block name (both copied, the
names longer than their buffers overflow **(original behaviour: overflows)**; [?] lengths), the
animation flags, blend rate, a time in ms (−1: none), and switches: non-interruptable, "offset at
end", "in a sequence" and don't-blend-out. The animation is looked up once, when the task is made.
Per frame:

1. If "move to end offset" is pending, the ped is moved by the root's last translation (rotated by
   the ped's matrix) and the pending switch clears.
2. Finished: if "offset at end" is not set, the ped's root bone position is compared with the
   ped's position, and if the blend rate is > 100 and they differ by more than 1.0 m, the
   animation fades out at −blend rate. Done.
3. No animation found in the block (not loaded): done at once.
4. Non-interruptable and (the flags lack 0x8 or have 0x2): the ped's event list drops invalid
   events and is compacted.
5. Timer out of time: without flag 0x8 the task finishes now (animation detached); with 0x8 it
   asks itself for a leisurely abort.
6. No animation: if the ped already plays this animation and it has an end callback, done.
   Otherwise start it: the timer starts (time ≥ 0); without flag 0x8 the flag 0x4 is added; the
   end callback is "record the end offset" when "offset at end" is set, "finished" when the flags
   have 0x8 or "in a sequence" is set, otherwise "finished" on **deletion** of the animation.

Scripts create it with flags 0x10, plus 0x2 when the script asks for looping or gives a time > 0
without "lock F", 0x40 and 0x80 by two script switches, 0x8 unless "lock F", 0x400 for the
secondary-slot form **[D]**. Flag bit meanings belong to [../peds/animation.md](../peds/animation.md).

**Run animation looped middle (424)** **[D]**: plays an animation and, when its time crosses the
"loop end" point (a fraction of the animation length), jumps back to the "loop start" point,
until its timer runs out; then it plays to the end and finishes. Its only creator in the exe is
its own copy function, so no instance is ever made **(dead in the original)** **[V]**.

**Abseil (423)**: a run animation of `abseil` (default group, ID 152) at blend rate 4.0 with
don't-blend-out clear; the descent itself is moved by the rope task (on
[tasks-combat.md](tasks-combat.md) with the emergency services). It has one extra virtual answer,
always "no", whose caller is not traced **[?]**.

### Entries

### Use effect (233) — complex

Uses one attractor effect: registers the ped and then runs whatever task the attractor gives it,
until the attractor has nothing more. Parameters: the effect, the owning entity (or none), a move
state (walk; 259 and 260 below set run and sprint).

- **First sub-task** **[V]**: if "abort" was set, or there is no entity and the effect is not a
  script effect: no attractor. Else the ped registers (step 1 above). With an attractor: the
  attractor's task for the ped; without: "none" (200), which finishes at once.
- **Control** **[V]**: a cop (ped type 6), while the player's wanted level is not 0 and the
  wanted system lets this cop join the pursuit ([wanted.md](wanted.md)): if the sub-task accepts
  an urgent abort, the ped leaves the attractor (step 3) and the task ends. Otherwise the
  attractor's current task for the ped replaces the sub-task if it changed (this is how
  "go to attractor" becomes "wait" or "use"); with no attractor, the first-sub-task step runs again.
- **Next** **[D]**: if the ped still holds the same attractor, its current task for the ped;
  else nothing (end).
- **Abort** **[D]** (writer-read of the constants): if the sub-task agrees, the ped leaves the
  attractor. In addition, when the event is a ped-collision event (2 or 3), the sub-task is "go
  to attractor" (915), the ped is within 1.5 m of the go-to point (horizontal squared distance
  < 2.25), the other ped is too and the other ped's move state is still (1), the task's "abort"
  switch is set: the effect will not be registered again by this task. Answer: what the sub-task
  answered.

### Wait at attractor (234) — complex **[V]**

A queued ped that is not the head. Parameters: the attractor and the queue index. First
sub-task: stand still (203) for 10 000 ms (not looping, blend 8.0). Next: nothing. The attractor
replaces this task through "use effect" when the ped moves up.

### Use attractor (235) — complex

The head of the queue uses the attractor. **First sub-task by kind** **[V]**:

| Kind | Sub-task |
|---|---|
| 0 cash machine | the "use ATM" animation (run animation of default-group ID 151 `ATM`, type 420; [tasks-ped-interaction.md](tasks-ped-interaction.md)) |
| 1 seat, 9 step | sit down, idle, stand up (on [tasks-ped-interaction.md](tasks-ped-interaction.md)); idle time 9 999 999 ms if "integer in [0, 100)" > 40, else "integer in [15000, 60000)"; "on a step" = kind 9 |
| 2 bus stop | wait for bus (237) |
| 3 pizza | stand still for "integer in [6000, 12000)" ms |
| 4 shelter | wait for dry weather (236) |
| 5 script trigger | if the ped is not already run by a script brain and an attractor script brain with the attractor's script name is loaded, and the attractor has an entity: the brain is started for the ped (unless the entity is an object without a certain object flag **[?]**), the ped's old scripted brain task is removed, and the sub-task is use scripted brain (1800) with that name; otherwise none |
| 6 look-at point | stand still for "integer in [3000, 6000)" ms |
| 7 scripted | use scripted attractor (249) |
| 8 park | sunbathe (417), no towel, starting from standing |

Before choosing, the ped is reported to the "interesting events" list with kind 3 **[?]** (role
not traced). If no sub-task results, the ped leaves the attractor (step 3). A ped flag (bit 21
of the ped's third flag word) is cleared after the choice **[?]**.

- **Control** **[V]**: if the attractor's entity is an object with object flag 0x400 set, the
  sub-task gets a leisurely abort request each frame.
- **Next** **[V]** (writer-read): cash machine: the ped's money += 20 × truncate(u × 50) + 20,
  with u the exclusive unit float (so 20 … 1000 in steps of 20; money is an unsigned 16-bit
  value). Pizza: money −= 10, or 0 when it is 10 or less. Then the ped leaves the attractor;
  nothing (end).

### Wait for dry weather (236) — complex **[V]**

Stands at a shelter while it rains. First sub-task: stand still 1000 ms. Next: if the rain
intensity (the weather's rain value, 0 … 1) is < 0.2 (compared with the float 0.2 widened to
double): nothing (end); else another 1000 ms stand still.

### Wait for bus (237) — complex

- **First sub-task** **[V]**: wait for bus (238).
- **Next** **[V]** (writer-read): after 238, the bus it found is remembered and the sub-task is
  enter car as passenger (700, on [tasks-vehicle.md](tasks-vehicle.md)) for that bus. After 700:
  two ped flags are set **[?]** (roles not traced), and if the player ped exists and is a
  passenger of the bus, or is its driver, a counter in the player's data goes up by 5 **[?]**
  (presumably fares). Then nothing (end).

### Wait for bus (238) — simple **[V]** (writer-read)

Each frame, the 16 vehicles of the ped's vehicle scanner are checked in order; the first that
has vehicle flag bit 9 set **[?]** (presumably "is a bus"), a squared speed (x² + y² + z²,
float) < 2.5 × 10⁻⁵ (the double 2.499999936844688e-05) and passengers < max passengers − 1 is
taken: done. Abort: always yes.

### Wait for pizza (239) — simple **[D]**

Starts a 2000 ms timer on its first frame; done when it runs out (a "restart pending" switch,
never set by this task, would restart it). Abort: always yes. No creator was found in the
attractor code (pizza peds stand still instead, see 235) **[?]**.

### Be in group (243) — complex

A group member's root task in primary slot 3: it runs whatever task the group's intelligence
gives this member ([groups.md](groups.md) owns the group logic). Parameters: the group, "is
leader". It remembers the group's task object it copied and that task's type.

- **First sub-task** **[V]**: a copy of the group's main task for the ped (remembering it and its
  type); none (type 200 remembered): nothing.
- **Next** **[V]**: the finished sub-task is reported back to the group; then as the first step.
- **Control** **[V]** (the monitors **[D]**): first the secondary task: the group's secondary
  task and slot for the ped are read; if the remembered secondary task is that one and the ped's
  slot is now empty, it is reported back to the group and forgotten. If the group's task differs
  from the remembered one: the old secondary slot's task gets a leisurely abort; if the new slot's
  current task refuses an urgent abort, nothing more this frame; otherwise a copy of the new task
  goes into its secondary slot and is remembered. Then the main task: if the group has none, the
  sub-task is asked for an urgent abort and, if it agrees, the task ends (nothing); if the group's
  task is the remembered one with the remembered type, keep; else, if the sub-task agrees to an
  urgent abort, a copy of the new task replaces it.
- **Abort** **[V]**: on an immediate request, the remembered main and secondary tasks are reported
  back to the group (only if they still exist in the task pool) and forgotten; then the request
  goes to the sub-task.

### Sequence (244) — complex **[V]**

Plays the tasks of a sequence one after another. Used by scripts (through 275), by attractors
(the queue shuffle above), by groups and by many tasks that build short scripts.

- **First sub-task**: a copy of the task at the current index (0 when made), or nothing if that
  slot is empty.
- **Next** (the step rule, also used by 275): index += 1. Then:
  - repeat mode 0: if index = 8 or the slot is empty: nothing (the sequence ends); else a copy.
  - repeat mode ≠ 0: if index = 8 or the slot is empty, index = 0 and repeat counter += 1. Mode 1:
    a copy (loops forever). Other modes: if repeat counter = repeat mode, nothing; else a copy.
    (So mode *n* > 1 plays the list *n* times; scripts normally use 0 or 1.)
- **Control**: keeps the sub-task. **Abort**: passed to the sub-task unchanged.
- **Copy**: copies of all 8 tasks, the repeat mode and the **current index**; the repeat counter
  starts at 0 in the copy. (A sequence copied while running restarts from the copied index.)

### Use paired attractor (246) — complex **[D]**

The head of a scripted attractor (kind 7). Scripts can join up to 4 **pairs** to a script
attractor; a pair names two script attractors (effect A, effect B) and for each side a "waiting"
sequence, a "partner" sequence and a "partner use mode", plus a "use partner immediately" switch.
When two peds stand at the two attractors of a pair they act together.

- **First sub-task**: forget any partner; use scripted attractor (249).
- **Control** **[V]** (writer-read): the sub-task is kept, but in these cases it first gets a
  leisurely abort request (so it ends soon and *next* moves on):
  - running 249: if there is no partner, look for one (below); if there is (now) a partner and the
    pair's "use partner immediately" is set;
  - running attractor partner wait (248): no partner (the pairing is forgotten); the partner no
    longer runs 246 (the partnership is cleared on both sides); the leader, once the partner also
    runs 248; the follower, once the partner runs 247;
  - running use attractor partner (247): no partner; the partner no longer runs 246; the partner
    runs neither 247 nor 248.
- **Looking for a partner**: over the attractor's pairs, starting at the last used pair index + 1
  (wrapping over 4): a pair with both effects set, whose effect B has a head ped that runs 246 and
  has no partner, while this ped has none: the two become partners; this ped **leads**, the
  other follows, both remember the pair.
- **Next**: after 249: the use count goes up; with a partner: attractor partner wait (248); without:
  if the script attractor's "keep using" switch **[?]** is off, the ped leaves the attractor and
  the task ends, else 249 again. After 248: with a partner, use attractor partner (247); else 249
  again. After 247: the leader advances its pair index; the side's partner use mode decides: 0 →
  the ped leaves the attractor and the task ends; 1 → 249 again; the partnership is forgotten in
  all cases.

### Use attractor partner (247), attractor partner wait (248) — complex **[V]**

Each plays a script sequence through use sequence (275): 247 the side's **partner** sequence,
248 the side's **waiting** sequence (the leader's side is effect A, the follower's effect B).
Next: nothing.

### Use scripted attractor (249) — complex **[D]**

Finds the attractor's script effect among the 64 script attractors and plays that attractor's
sequence through use sequence (275); not found: nothing.

### Use closest free scripted attractor (258) and run (261) / sprint (262) — complex **[D]**

First sub-task: the nearest script attractor the ped may use: over the 64 script attractors in
use, skipping those whose **user list** is on and names neither the ped's model (4 entries) nor
the ped's type (an entry of −2 with a ped type); nearest by 3D squared distance among those with
space (see *Ped attractors*). None: nothing. Else the ped is reported to the "interesting events"
list (kind 3) and the sub-task is use effect on it (no entity): walking (233) for 258, running
(259) for 261, sprinting (260) for 262. Next: nothing.

### Use effect running (259), use effect sprinting (260) — complex **[V]**

Use effect (233) with move state run (6) / sprint (7) for the approach.

### IK chain (264) — simple

The common base of 266 and 272; never created directly **[D]**. A chain has: effector bone and
offset, pivot bone, a target (entity with a bone tag and offset, or a point), speed, a duration
in ms (−1: forever), a blend time in ms, a blend value (0…1), a target blend and its time, an end
time, and a "blending out" switch.

**Per frame** **[V]** (writer-read):

1. dt = time step / 50.0 (as float), step = truncate(dt × 1000.0) (ms).
2. No chain yet: if the target entity existed and has gone: done. Create the chain at the IK
   solver; failure: done. End time = duration + now (or −1 when the duration is −1); target blend
   1.0 reached at now + blend time. (The blend is not advanced this frame.)
3. Chain running: if the duration ≠ −1 and now > end time: the chain is released; done. If the
   target entity existed and has gone: the solver stops following it and the task blends out over
   250 ms (see *blend out*). If the duration ≠ −1 and now ≥ end time − blend time: target blend 0
   at the end time.
4. Blend: if now > target time, blend = target blend; else t = step / (target time − step − now)
   (integer division done in floating point, rounded to float), at most 1.0, and blend += (target
   blend − blend) × t.
5. The blend goes to the solver. Not done.

**Blend out (time T)**: unless already blending out: a duration of −1 becomes 0, end time = now +
T, "blending out" set.

**Abort** **[V]**: immediate → yes. Otherwise blend out over 250 ms and answer no.

### IK manager (265) — simple **[V]**

The task in secondary slot 5 that holds up to 4 chain tasks. Per frame: if an abort was asked,
done; else each chain runs its per-frame step and is deleted when done; when no chain is left,
done. Abort: immediate → all chains deleted, yes; else "abort asked" is set, no (it ends next
frame).

### IK look-at (266) — simple

Turns the head (bone 5) toward a target, optionally with the torso. Made only by the look-at
request below **[V]**. Its chain uses effector bone 5 with offset (0, 0.05, 0), pivot bone 4; the
head bone gets the solver's limits for a look-at (set at creation) **[D]**.

**Look-at request** (used by scripts through 269, by interiors and by many systems) **[V]**:
inputs: target entity (or none) with bone tag (−1: none) and offset / point, time in ms, "use
torso", speed, blend time, **priority**, and "force".

1. Unless forced, the request is dropped when the ped cannot accept a look-at now: the ped must
   have a model and be alive and on screen, and within 20 m of the camera (in camera mode 7 always
   accepted); a ped with a certain ped flag (bit 22 of the third flag word) instead blends out a
   running look-at over 250 ms and refuses; refused also while the ped's IK is busy (an IK flag),
   while it plays one of the animations 299–302 of the default group, or while look-ats are
   switched off globally **[D]** (the global switch).
2. The IK manager (265) is created in secondary slot 5 if missing.
3. If slot 0 has a look-at: a request of **lower** priority is dropped. If the request wants the
   torso but the running one does not, the torso is not used. If the request does not want the
   torso but the running one uses it, the running one blends out over 250 ms and the request is
   dropped. Otherwise the running look-at takes the new target, time, bone, offset, torso, speed
   and blend time: end time = now + time, target blend 1.0 at now + blend time, "blending out"
   cleared.
4. Else a new look-at task goes into slot 0.

**Abort look-at (T)**: the slot-0 chain blends out over T ms.

### Trigger look-at (269) — simple **[V]**

A one-frame task that makes a look-at request (not forced) with its stored parameters, then is
done. If it was made with a target entity that has since been deleted, it does nothing. A copy of
a trigger whose bone tag is set but whose target is gone gets bone tag −1 and time 100 ms.
Scripts make it with speed 0.25, blend time 1000, priority 3, use torso. Abort: yes.

### Clear look-at (270) — simple **[V]**

One frame: if the ped has a look-at running, it blends out over 500 ms. Done. Abort: yes.

### Set decision maker (271) — simple **[V]**

One frame: sets the ped's decision maker ([events.md](events.md)) to the stored one. Done.
Abort: always no (the task is instant).

### IK point arm (272) — simple **[D]**

Points an arm at a target. Parameter: which arm (0 or 1); effector bone 24 for arm 0, 34 for
arm 1, offset (0.05, 0, 0), pivot bone 4, duration 999 999 ms. Made by the "point arm" request:
the ped must pass the general IK check with the caller's range (no look-at conditions); the
chain goes to IK manager slot arm + 1, or the running one takes the new target (end time = now +
999 999).

### Use sequence (275) — complex **[V]**

Plays script sequence *s* for this ped with its **own** progress index, nested progress and repeat
counter, so many peds can play the same sequence at once.

- **Made**: progress 0, nested progress −1, repeat counter 0; the sequence's reference count += 1.
  A script command (0x7a0) can set the starting progress and the nested progress.
- **First sub-task**: index −1 → nothing. A copy of the sequence's task at the progress index; if
  the nested progress is not −1 and that copy is itself a use sequence (275), the copy's progress
  = the nested progress and its nested progress = −1 (resuming a sequence inside a sequence).
- **Next**: the step rule of 244, with this task's progress and repeat counter (the shared
  sequence's own counters are not touched).
- **Control**: keep.
- **Abort**: passed to the sub-task. If the sub-task agreed and the event is a damage event (9)
  whose damage takes all the ped's remaining health and whose response is enabled, the task
  **releases** its sequence now and its index becomes −1.
- **Release** (also when the task is deleted with index ≠ −1): reference count −= 1; if it reaches
  0 and flush-when-released is set, the flag clears and the sequence's tasks are deleted.
- **Copy**: a new use sequence on the same sequence (so the count goes up), with the progress and
  nested progress copied; the repeat counter is not copied.

Script command 0x7a4 reads back a ped's progress and the progress of a nested use sequence **[D]**.

### Wait until leader area codes match (278) — simple **[D]**

As 1307 for a group member waiting for its leader, with extra ped-flag handling: whenever it is
done it sets a ped flag (bit 0 of the ped's first flag word, "uses collision" **[?]**); while
waiting, once it sees itself in the ped's active tasks it clears that flag (the ped stops colliding
while it waits). Abort: immediate → the flag set, yes; else no.

### Sunbathe (417) — complex **[V]** (writer-read) unless marked

A ped at a park attractor (kind 8) lies down, sunbathes, sits up and leaves. Parameters: a towel
object (or none; while held its object type is set to 5 and restored to 3 at the end), "start
standing".

**Animation variant** (chosen in the first step; anim IDs from
[../formats/anim-config.md](../formats/anim-config.md), groups 47 `beach` and 48 `sunbathe`):

| Variant | Ped | Loop (group 47) | In / out (group 48) | Idles (group 48) |
|---|---|---|---|---|
| 0 | beach stat, 50 % | 239 `ParkSit_M_Loop` | 244 / 249 | 254–256 `ParkSit_M_IdleA`–`C` |
| 1 | beach stat 50 %, or any other non-female ped | 240 `Lay_Bac_Loop` | 245 / 250 | none |
| 2–4 | civilian female (ped type 5): 2 + truncate(3u) | 241 / 242 / 243 | 246–248 / 251–253 | 257–259 for variant 2 only |

The choice: one generator draw is made and discarded; ped type 5 → 2 + truncate(u × 3) with u
the exclusive unit float; else if the model's ped stat is 38 or 39 (`STAT_BEACH_GUY`,
`STAT_BEACH_GIRL` in the shipped `PEDSTATS.DAT` **[O]**): 1 if the next draw < 16383, else 0;
else 1.

**"Calm"** below means: the player is not in a vehicle, or the vehicle's squared speed is ≤
0.040000003 (float). Sunbathing **weather** means: the game hour is 10 … 17 and the new (target)
weather type is one of 0, 1, 2, 3, 5, 6, 10, 11, 13, 14, 17, 18.

**First sub-task**: the two animation blocks `beach` and `sunbathe` are requested (streaming
priority flag 8) if not loaded; "lying" = no.

- Start standing and calm: with no towel and `sunbathe` loaded: "start sunbathing" (run
  animation, group 48, ID 244 + variant, blend 4.0, type **428**, don't-blend-out); otherwise a
  pause (below).
- Otherwise: with `beach` loaded: the sunbathing **timer** starts with length 20 000 −
  truncate(u × −80 000) (20 000 … 100 000 ms), "lying" = yes, and the sub-task is "sunbathe"
  (below); with `beach` not loaded: a pause if calm, else nothing (the task ends).

**Sub-tasks it makes**:

- *pause* (202): 10 000 ms if (`sunbathe` not loaded and calm) or `beach` not loaded, else
  "integer in [1000, 5000)" ms.
- *sunbathe*: run timed animation, group 47, ID 239 + variant, blend 4.0, type **418**,
  don't-blend-out; duration: for variants 0 and 2 with `sunbathe` loaded, "integer in [3000,
  min(time left + 1000, 12 000))"; otherwise time left + 1000.
- *idle sunbathing*: run animation, group 48, 254 + "integer in [0, 3)" (variant 0) or 257 + the
  same (variant 2), blend 4.0, type **429**, don't-blend-out. (For other variants it would use
  animation ID 429, a slip of the original; this path is never taken **(dead in the original)**.)
- *stop sunbathing*: run animation, group 48, ID 249 + variant, blend 4.0, type **430**, may blend
  out.

**Next sub-task** (a civilian female or a prostitute (22) is first reported to the "interesting
events" list with kind 2 **[?]**):

| Finished | Result |
|---|---|
| pause | lying: if calm and `sunbathe` loaded → stop sunbathing, else end. Not lying: if both blocks loaded → start sunbathing, else end. |
| start sunbathing (428) | `beach` loaded: timer = now, length "integer in [20000, 100000)", lying = yes, sunbathe. Else end. |
| sunbathe (418) | `sunbathe` not loaded → pause. Not sunbathing weather, or the timer out of time, or a variant other than 0 and 2 → stop sunbathing. Else idle sunbathing. |
| idle (429) | `beach` loaded → sunbathe; else end. |
| stop (430) | lying = no; end. |

**Control**: if the task was aborted, it ends (nothing). Each frame, while not yet referenced, a
loaded `beach` block gets a reference (else it is requested again), and likewise `sunbathe` but
only while calm. While lying, an IK flag (bit 3) and a ped flag (bit 20 of the third flag word)
are set **[?]** (roles). If it is not sunbathing weather: a running timer is paused (length −=
now − start; restart pending), and a running sunbathe (418) gets a leisurely abort.

**Abort**: ped-collision events (2, 3) are refused; otherwise the sub-task decides; if it agrees
the task is marked aborted. At the end the animation block references are released.

### Toggle ped threat scanner (1301) — simple **[D]**

One frame: sets the three switches of the ped's acquaintance (threat) scanner and is done. The
scanner (see [events.md](events.md)) looks at a ped created by a script only when switch 1 is on,
or when switch 2 is on and the ped is in a vehicle, or when switch 3 is on and the ped has a
script task. Abort: no. The script command (0x688) with a ped handle applies the switches at once
without a task; with −1 it adds the task to the open sequence.

### Wait until area codes match (1307) — simple **[D]**

A stand still (203: 1000 ms, looping, blend 8.0) that waits for another ped. Per frame: done if
the other ped is gone, or (unless a global "ignore area codes" switch **[?]** is on) both peds
are in the same area code (interior / exterior, [../core/entities.md](../core/entities.md)).
Otherwise, if the ped is not in a vehicle, the stand still runs (it can finish by itself after
its time); in a vehicle it just waits. Abort: only an immediate request.

### Interior tasks (1400–1408)

Peds placed inside houses, offices and shops by the interior system use **interior info**
points: each has a position, a direction, a kind, an "in use" switch and optionally an entity
whose collision the ped ignores while using it. Kinds by use: 1 chair, 2 stand, 3 bed (left
side), 4 bed (right side), 5 wash, 6 desk, 7 office stand, 8 shop shelf, 9 shop till, 10 shop
keeper's place **[D]** (names by the task each starts). The interior groups and how infos are
found belong to the interior system page (phase 4 **[?]**). Animation groups: 84 `int_house`,
85 `int_office`, 86 `int_shop`.

#### Use info (1400) — complex **[D]**

Parameters: the info, its interior, a time (−1: unlimited), "do instantly". First sub-task: the
info is marked in use; go to info (1401). Control: while the info has an entity, the ped ignores
its collision; no info → end. Next (after 1401), by the info's kind:

| Kind | Sub-task |
|---|---|
| 1 | sit in chair (1407) |
| 2 | stand still 9 999 999 ms |
| 3 / 4 | lie in bed (1406), left / right |
| 5 | if the house animations are loaded: run timed animation 346 `wash_up` (group 84), blend 1000 if instant else 4.0, out blend 4.0, the time |
| 6 | sit at desk (1408) |
| 7 | if the office animations are loaded: stand still 5000 ms |
| 8 | if the shop animations are loaded: the ped says speech context 188 and plays 325 `shop_shelf` |
| 9 | if the shop animations are loaded and the interior's shop keeper (the first ped of the interior's group) runs shop keeper (1405): the keeper is told to serve, the ped says speech context 189 and plays a sequence of 326 `shop_pay` |
| 10 | stand still, looping, 0 ms |

After any other sub-task (the use finished): the ignored-collision entity is cleared; end. Abort:
the same clearing, then the sub-task decides.

#### Go to info (1401) — complex **[D]**

First sub-task: "do instantly": the ped is placed on the info's position, facing its direction;
nothing. Else, if the ped is not in the info's interior, it follows the node route (906) to the
interior's entry node (walk, radius 0.2); else go to point (900), walk, radius 0.2. Next (after
900 or 906): within 0.2 m (horizontal squared distance ≤ 0.04): achieve heading toward the info's
direction (heading-rate 0.5, tolerance 0.2); else follow the node route to the info's position.
After the heading: end. Control: no info → end.

#### Be in house (1402) — complex **[D]**

Repeats "use info" on infos it picks. Gang members (ped types 7–16) pick with a "low" threshold 0
and span 100, others 90 and 10: with roll = truncate(u × 100): roll < low: a bed (kind 3 or 4,
50 % each, falling back to the other), time −1; else roll < low + span: a chair (1), time −1; if
none, a wash place (5) with time 5000 + truncate(u × 25 000); if still none: a chair, then a stand
(2), time −1. First use: "do instantly"; later ones walk. Each later pick sets a ped flag (bit 7
of the third flag word) **[?]**.

#### Be in office (1403) — complex **[D]**

Alternates between the desk (6) and an office stand (7): after a desk the next is a stand, else a
desk; repeats until an info is found. Desk time: 5000 + truncate(u × 25 000) when "integer
truncate(u × 100)" ≤ 20, else −1 (unlimited); stand time 5000 + truncate(u × 5000). First use
instant; later ones set the same ped flag as 1402.

#### Be in shop (1404) — complex **[D]**

A wander (912; walk, start direction truncate(u × 8) of the 8 sectors, wander type 5) that,
each time the wander scans, looks for the nearest info of any kind within 2.0 m that is not the
last one it saw. A shelf (8): if "integer in [0, 100)" > 50, an "interior use info" event for it
goes to the ped (its response runs use info), else a look-at at its position (3000 ms, torso,
speed 0.25, blend 500, priority 3). A till (9): if "integer in [0, 100)" > 80, the event, and
the scanning stops for good. The info becomes "the last one seen". The event is on
[events.md](events.md).

#### Shop keeper (1405) — complex **[D]**

Finds the keeper's place (kind 10) once, marks it in use, and runs use info on it (instant the
first time). When a customer pays (see kind 9 above), the next control step replaces the
sub-task with 327 `shop_cashier` (group 86, blend 4.0). Next: use info again.

#### Lie in bed (1406) — simple **[D]**

Parameters: the info, the time (−1: forever), the side (left: anims 337 `BED_In_L`, 338 loop, 339
out; right: 340–342), "do instantly". On the first animation the threat scanner switches are all
turned off; when the task ends they are set to (1, 0, 0). Get-in (blend 4.0) then loop (blend
1000, timer started with the time), or straight to the loop when instant. When the timer runs
out, the out animation (blend 1000). After the in and out animations the ped is moved by a fixed
offset (in ped space, height kept) and after "in" it is turned 180°. While "in" plays, the ped is
pulled toward the info's position by at most 0.02 m per frame and turned to its direction.
Abort: immediate → the animation stops at once (blend −1000), yes; else "leaving" is set: "in"
fades (−8.0), the loop is replaced by "out", "out" plays at speed 3; no. Done when the out
animation has finished and is gone.

#### Sit in chair (1407) — simple **[D]**

As 1406 with 343 `LOU_In`, 345 `LOU_Loop`, 344 `LOU_Out` (group 84). While sitting, with no
look-at running and "integer in [0, 1000)" > 980, the ped looks at the nearest info found by a
search with kind 0 (meaning of kind 0 in that search **[?]**) within 10 m of it, for "integer in [10000, 20000)" ms (no torso, speed
0.25, blend 500, priority 3); when not sitting, a running look-at blends out over 250 ms.

#### Sit at desk (1408) — simple **[D]**

As 1406 with 328 `OFF_Sit_In` and the exit 329 `OFF_Sit_2Idle_180` (after which the ped turns
180°). While seated it alternates idles: a sit animation (roll = truncate(u × 100): < 11 → 332
`OFF_Sit_Bored_Loop`, < 41 → 330 `OFF_Sit_Idle_Loop`, for 2000 + truncate(u × 3000) ms; else 331
`OFF_Sit_Type_Loop` for 7000 + truncate(u × 5000) ms); when that timer runs out, with probability
½ (draw < 16383) a one-off (roll > 60 → 335 `OFF_Sit_Read`, > 35 → 334 `OFF_Sit_Drink`, > 10 →
336 `OFF_Sit_Watch`, else 333 `OFF_Sit_Crash`), else a new sit animation; after a one-off a sit
animation follows.

### Use scripted brain (1800) — complex

The ped runs tasks that an attractor script brain hands it through the scripted brain table.
Parameter: the brain's name (copied; [?] length).

- **First sub-task** **[D]**: the table's task for the ped: remembered, and a copy is the
  sub-task; none: pause (202) 2000 ms.
- **Next** **[D]**: the remembered task is removed from the table (and deleted). If the finished
  sub-task was finish brain (1801): nothing (end). Else as the first step.
- **Control** **[V]**: if the table's task for the ped is not the remembered one and the sub-task
  accepts an urgent abort: the new one is remembered and a copy replaces the sub-task (none: end).
- **Abort** **[V]**: a script-command event whose task is use effect (233) is refused (an
  "aborting" switch is set); otherwise the sub-task decides.
- **Table** **[V]** (writer-read for set): setting a ped's task replaces (and deletes) its old
  one, else takes the first free entry and references the ped; with no free entry the new task is
  deleted. When a script inside a brain gives a ped a task, it goes to this table instead of the
  ped. Deleting the task removes the entry.

### Finish brain (1801) — simple **[V]**

A "none" task (200) with its own number: done at once. A brain script ending gives it to its ped
so that use scripted brain ends.

## Interactions

- [tasks.md](tasks.md): the framework, slots, script tasks, copying.
- [events.md](events.md): the attractor scanner and its event, the acquaintance scanner (1301),
  decision makers (271), ped-collision and damage events used by the abort rules here.
- [groups.md](groups.md): the group intelligence that 243 relays.
- [tasks-movement.md](tasks-movement.md): go to attractor (915), stand still (203), pause (202),
  go to point (900), follow node route (906), achieve heading, wander (912).
- [tasks-ped-interaction.md](tasks-ped-interaction.md): use ATM, sit down / idle / stand up.
- [tasks-vehicle.md](tasks-vehicle.md): enter car as passenger (700).
- [../peds/animation.md](../peds/animation.md): blending, animation flags, the IK solver.
- [../formats/ide.md](../formats/ide.md), [../formats/dff.md](../formats/dff.md): the attractor
  effect records; [../formats/anim-config.md](../formats/anim-config.md): animation IDs.
- [wanted.md](wanted.md): whether a cop may join a pursuit (233).
- Script pages (phase 4): the commands that build sequences, script attractors and pairs, brains.

## Fidelity notes

- Copies of run animation / run timed animation tasks get type 400 / 402. Anything that checks a
  copied task's type (scripts asking for task status, decision makers) sees 400, not the original
  number. **(original bug)**
- "Set sequence to repeat" writes to the open sequence, whatever handle the script gives.
  **(original bug)**
- A sequence's repeat counter is not copied; a use sequence keeps its own counters, so a shared
  sequence does not advance when one ped plays it.
- Registering at a full attractor still returns the record, and use effect then gets no task:
  its first sub-task is nothing and the task ends at once.
- Many sub-tasks above are made with timers in ms compared with the game's millisecond counter;
  the attractor's random queue offsets use the **inclusive** unit float, the money and time picks
  the **exclusive** one. Use the exact form.
- The IK blend step divides an integer frame time by an integer time difference in floating
  point; when the target time is within one frame the divisor can be 0 or negative, giving an
  infinite or negative step (the clamp only limits values above 1) **[?]** (effect not traced).

## Open questions

- Independent verification: no verifier agent could be started for this page; the [D] entries
  (interiors, paired attractors, be-in-group monitors, run named animation, timed animation)
  still need one.
- The roles of several ped and vehicle flags named by bit only (above).
- What reads the pizza kind's extra value 2000.0; who creates wait for pizza (239).
- The "interesting events" list (kinds 2 and 3 reported here) belongs to a page not yet written.
- The interior info kinds and how infos are found (the interior system).
- The second-last sentence of *Use paired attractor* control (the 248 stage checks).
- The extra "always no" virtual of abseil: its caller.
- Name buffer sizes of run named animation and use scripted brain.
