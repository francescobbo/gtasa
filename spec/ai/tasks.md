# The task framework

## Purpose

Everything a ped does — standing, walking to a door, fleeing, driving, fighting, playing an idle
animation — is a **task**. Tasks are small state machines that the ped runs every frame. They nest:
a "steal car" task runs a "go to door" task, which runs a "go to point" task. Each ped has a fixed
set of task **slots**: a ladder of primary slots, where the highest-priority filled slot is the one
that runs, and a set of secondary slots that run in parallel (shooting while walking, ducking,
talking, a facial expression, carrying something, looking at something). Events (see
[events.md](events.md)) fill the higher primary slots with response tasks; scripts and the
population fill the lower ones. This page describes the framework that runs tasks. What each task
type does is in the [task catalogue](task-catalogue.md).

## Concepts

- **Simple task**: a leaf. Each frame it is *processed* once and answers "finished" or "not
  finished". It does the real work: plays animations, sets the ped's desired heading and move
  state, fires a weapon.
- **Complex task**: an inner node. It owns exactly one **sub-task** (simple or complex) and does no
  work of its own. It has three hooks:
  - *create first sub-task*: called when the task starts; returns the first sub-task, or nothing.
  - *create next sub-task*: called when its sub-task has finished; returns the next sub-task, or
    nothing — then this complex task has finished too.
  - *control sub-task*: called every frame before anything is processed; returns the current
    sub-task (keep going) or a different task (switch to it).
- **Task chain**: a root task and its sub-task, the sub-task's sub-task, and so on. The **deepest
  task** of a chain is the one without a sub-task. A chain is *runnable* only if its deepest task is
  simple.
- **Abort request**: any task can be asked to stop, with an **urgency** and optionally the event
  that causes it:

  | Urgency | Name used here | Meaning |
  |---|---|---|
  | 0 | leisurely | "Stop when convenient." The task usually answers no and sets itself up to finish soon (for example a timed idle becomes "finish at the end of this loop"). |
  | 1 | urgent | "Stop now if you can." Most tasks answer yes; tasks in a critical phase (mid-animation of getting into a car, falling) answer no. |
  | 2 | immediate | "Stop now." Used when tasks are flushed; tasks clean up at once (blend animations out instantly) and answer yes. |

  A complex task passes the request down to its sub-task and answers what the sub-task answers,
  unless the task type overrides this (see the catalogue). The table is the usual pattern only:
  some tasks answer no but still pass the request on, or turn a leisurely request into an expired
  timer so that they end on the next frame; some ignore the urgency and decide from the event's type
  or priority; one (turn 180, 228) refuses even an immediate request. Each catalogue entry gives the
  task's own rule.
- **Stop timer**: a hook the root task of every primary slot receives when an event is about to be
  responded to (see *Event handling* in [events.md](events.md)); timed tasks use it to pause their
  clock.
- **Task type ID**: every task class has a fixed number (the appendix below). Scripts, decision
  makers (the files in `DATA\DECISION\`, see [../formats/ped-config.md](../formats/ped-config.md))
  and the engine refer to tasks by these numbers.
- **Move state**: what a simple task asks of the ped's legs (still, walk, run, sprint); the ped
  movement page owns the values ([../peds/ped.md](../peds/ped.md)).

## Data **[V]**

Per ped (in its "intelligence", created with the ped):

| State | Content |
|---|---|
| Primary slots | 5 slots, each empty or one root task. |
| Secondary slots | 6 slots, each empty or one root task. |
| Event list, event handler, scanners | See [events.md](events.md). |
| Decision maker indices | Two: the ped's own and a saved "in group" one (−1 = default; see [events.md](events.md)). |
| Hearing range, seeing range | Both 15 m at creation; 40 m for ped types 7 to 16 (the gangs). |
| Number of peds to inform, inform radius | 3 and 15 m at creation (see "inform respected friends" in [events.md](events.md)). |
| Follow-node threshold distance | 30 m at creation (used by route-following tasks). |

### Primary slots, highest priority first

| Slot | Name used here | Filled by |
|---|---|---|
| 0 | physical response | The event handler: physical reactions (being hit, falling over). |
| 1 | temporary event response | The event handler: responses to *temporary* events (bumps, potential collisions; the list is in [events.md](events.md)). |
| 2 | event response | The event handler: responses to all other events. |
| 3 | primary | Scripts (a script task for slot 3), ped groups (the "be in group" task, 243), some tasks. |
| 4 | default | Ped creation and population (wander, stand still, player on foot), scripts (a script task for slot 4), tasks that hand a ped a new default (for example "leave car" ends by giving a wander task). |

### Secondary slots

| Slot | Name used here | Typical tasks |
|---|---|---|
| 0 | attack | fight (1016), use gun (1017), throw projectile (1018) |
| 1 | duck | duck (415) |
| 2 | say | say (301) |
| 3 | facial | the complex facial task (305), given to every non-player ped at creation |
| 4 | partial animation | hold entity (307) and other upper-body animations |
| 5 | IK | look-at and other IK tasks |

The slot numbers are a convention of the callers: the task manager treats all secondary slots the
same way.

## Behaviour

### The active task **[V]**

The **active task** is the root task in the first non-empty primary slot, scanning 0, 1, 2, 3, 4.
Only the active task runs; tasks in lower-priority slots stay suspended, keep their state, and resume
when every slot above them is empty again. (Example: a ped with "wander" in slot 4 that gets a "flee"
response in slot 2 flees; when the flee task ends, slot 2 empties and the wander continues from
where it stopped.)

The event handler uses a narrower notion, the **active response**: the task in slot 0, else 1,
else 2 (none if all three are empty).

The **simplest active task** is the deepest task of the active chain. Many systems ask "what is the
ped doing" by looking at it (for example "is the deepest task a go-to-point task").

### Putting a task into a slot **[V]**

Putting task T into primary slot *s*:

1. If T is nothing: the slot's task (if any) is deleted and the slot emptied. Done.
2. If the slot already holds T: nothing happens.
3. The slot's old task (if any) is deleted **without an abort request**. T goes into the slot.
4. T's chain is built (*Building a chain*, below).
5. If the chain's deepest task is not simple, T is deleted and the slot emptied.

Putting a task into a secondary slot is the same, except that step 1 does not exist (putting
nothing just deletes the old task through step 3).

Deleting a task deletes its whole chain.

### Building a chain **[V]**

Starting at task T:

1. If T is simple: done.
2. Ask T for its first sub-task.
   - A sub-task S: S becomes T's sub-task (replacing and deleting any old one), and T := S; go to 1.
   - Nothing: T cannot start. If T has a parent P, ask P for its *next* sub-task (as if T had
     finished): a task N becomes P's sub-task (deleting T) and N's chain is built; if P has no
     next sub-task, P's sub-task is cleared (deleting T) and P's parent is asked for its next
     sub-task, and so on up the chain (*Advancing*, below). Done.

### Advancing after a finished sub-task **[V]**

When task X has finished (a simple task answered "finished"), its parent P (if any) is asked for
its next sub-task:

1. A task N: N replaces X as P's sub-task (X is deleted) and N's chain is built. Done.
2. Nothing: P's sub-task is cleared (X deleted). P has now finished as well: repeat with P's
   parent, and so on. At the root, nothing more happens here; the caller notices that the root has
   no sub-task.

### Per-frame task management **[V]**

Once per frame, as the last part of the ped's intelligence update (see *Per-frame order*):

**Primary slots.**

1. Find the active task (first non-empty slot 0..4). If none, go to *Secondary slots*.
2. If the deepest task of its chain is not simple, delete the active task, empty its slot, and
   **end the whole task update for this frame** (the secondary slots are not run this frame).
3. Repeat the following *pass*, at most 11 times:
   1. **Control**: walk down the chain from the root. For each complex task, call *control
      sub-task*. If it returns a task different from the current sub-task: the current sub-task
      gets an **urgent** abort request (its answer is ignored), the returned task replaces it (the
      old one is deleted), the new task's chain is built, and the control walk stops. Otherwise
      continue with the sub-task.
   2. If the deepest task is now not simple: advance its parent (as if the deepest task had
      finished). If the deepest task is still not simple, delete the active task, empty the slot,
      and go to *Secondary slots*. A *control sub-task* that returns **nothing** ends up here: the
      complex task is left without a sub-task and counts as finished (its parent's next sub-task
      is asked for; a root is deleted). Many tasks end themselves this way, usually after asking
      their sub-task to abort.
   3. **Process** the deepest (simple) task. If it answers "not finished", go to *Secondary slots*.
   4. It finished: advance its parent (*Advancing*).
   5. If the root task now has no sub-task (it has finished, or it was itself the simple task that
      finished), delete it, empty the slot, and go to *Secondary slots*.
   6. If this was the 11th pass, go to *Secondary slots*; otherwise do another pass.

   Several simple tasks can therefore finish, and the next ones start, in a single frame; the
   newly started task is processed in the same frame. The cap is 11 process calls per frame.

**Secondary slots.** For each secondary slot 0 to 5 that holds a task, the same pass is repeated
without a cap: control; if the deepest task is not simple, the slot's task is deleted; process the
deepest task; if not finished, go on to the next slot; if finished, advance; if the root has no
sub-task left, delete it; else another pass. (Unlike the primary part, a non-simple deepest task
here does not try to advance first: the secondary task is deleted at once.)

A finished root task in a primary slot leaves the slot empty, so the next frame the next
lower-priority slot's task becomes active and continues.

### Who asks tasks to abort **[V]**

| Situation | Urgency | Event passed |
|---|---|---|
| A complex task's *control sub-task* switches to another sub-task | urgent (answer ignored) | none |
| The event handler wants to respond to an event: the task of the first non-empty primary slot (0..4) is asked | urgent | the event |
| … and that task refused, while a response (slot 0–2) is running | leisurely, then the event is kept for the next frame | the event |
| A script task arrives for slot 3 or 4 while that slot holds a task | urgent; if refused, leisurely and the script event is queued again | the script event |
| A new attack task (secondary slot 0) replaces the old one | urgent (answer ignored) | none |
| Flushing all tasks (*Flushing*, below) | immediate | none |
| Clearing tasks for a script | urgent, else leisurely | none |

Putting a task into a slot (by the event handler's response or by anyone else) deletes the
previous task in that slot **without** an abort request. The abort requests above come first,
where the caller wants a clean stop.

### Script tasks **[V]**

A script gives a ped a task as a **script-command event** (event type 32, see
[events.md](events.md)), naming slot 3 or slot 4. On the common path for script tasks, a ped that is in a ped group and is
not a player does not get the event: the task is handed to its group instead, which gives it to the
member (see [groups.md](groups.md)). Which script commands take which path is on the script pages
(phase 4).

The response to the script-command event:

1. The task in the named slot (if any) is asked to abort **urgently**, passing the event.
2. If it refuses: it is asked **leisurely**, and the event is put back into the ped's event list (it
   is tried again next frame, and the next, until the slot's task agrees).
3. If it agrees (or the slot is empty): the event-response slots are cleared — the task in slot 1 if
   there is one, otherwise the task in slot 2 (only one of the two) — and a copy of the script's
   task is put into the named slot.

Because the script task goes to slot 3 or 4, any running event response (slots 0–2) keeps
priority over it.

The script-command event's priority is 53; 71 when its task is die (212), complex die (217), swim
(1304), use mobile phone (1600), or a named animation (401) with the animation flag value 2 set; 75
when the event is marked to apply to dead peds. A dead-ped script event also beats death (10) and
damage (9) events regardless of priority. **[V]**

### Default tasks **[V]**

- Every ped is created with **stand still** (203) in slot 4, and every non-player ped gets the
  complex **facial** task (305) in secondary slot 3. The population code and the player code
  replace the default right after (a wander task of the ped's type, "player on foot" (0) for the
  player; see [../peds/population.md](../peds/population.md) and [../peds/player.md](../peds/player.md)).
- When a ped's tasks are flushed with "set default" (*Flushing*, below), slot 4 gets: "player on
  foot" for a player; for a ped created by a script, stand still (203); for any other ped, the
  wander task of its ped type.

A ped whose five primary slots are all empty does nothing (no task runs) until something fills a
slot.

### Flushing **[D]**

*Flush immediately* (used by scripts and by teleports, with or without "set default"):

1. Keeps copies of three tasks: a "be in group" task (243) in primary slot 3; a "hold entity" task
   (307) in secondary slot 4 that holds something (with the held object's object type and one
   object flag saved); a complex facial task (305) in secondary slot 3.
2. Empties the event list except a script-command event whose task is "be in group" (243).
3. Deletes the event handler's history.
4. Asks every primary and secondary task for an **immediate** abort and deletes each that agrees.
5. Updates the scripted-task records.
6. Puts the kept tasks back: the "be in group" copy into slot 3 only if the ped is still in a group
   and is not a player (the group recomputes the member's default task first); the hold task into
   secondary slot 4 (restoring the saved object values) and processes it once; the facial task into
   secondary slot 3.
7. With "set default": the default task as above, in slot 4.

*Clear tasks* (script, with "primary" and "secondary" switches) **[D]**: for the primary part, the
event list and responses are flushed and the event handler and task manager are run at once; for
the secondary part, each secondary task except slot 3 (facial) is asked to abort urgently and
removed if it agrees, otherwise asked leisurely. (Details: see the Open questions.)

### Looking up tasks **[V]**

- *Find a task of type X among the active tasks*: walk the active chain from the root down; if
  none matches, walk each secondary slot's chain, slots 0 to 5. The first match wins.
- Several systems search specific primary slots in the order 4, 3, 1, 2 (for example the event
  scanner looking for a "kill ped on foot" task).

### Per-frame order of the intelligence update

The ped's own control step ([../peds/ped.md](../peds/ped.md)) calls the intelligence twice; the
world update ([../world/world.md](../world/world.md)) calls it twice more.

**1. First step**, early in the ped's control step, before the ped's physics control step
**[D]**:

1. The static counter: while the simplest active task is a go-to task (900 or 926) in one of the
   three fastest move states, the counter tracks how long the ped has not moved (see Open questions
   for its constants).
2. The stuck checker ([events.md](events.md)). Only if it does not report the ped as stuck: the
   collision event scanner (turns the ped's last collision into collision events).
3. If the ped collided this frame (impulse > 0) with something that is not a ped, and the impact
   velocity points against the ped's forward direction (dot product < −0.5), a "hit something in
   front" ped flag is set.
4. A ped in a vehicle that is a bike gets the bike's two "fix hand" flags cleared.

**2. Main step**, after the ped's physics, pending-weapon and footstep steps, before its heading,
lean and move-speed updates **[V]**:

1. The **vehicle scanner** and (if the ped is alive) the **ped scanner** update their lists of the
   16 nearest vehicles / peds ([events.md](events.md)).
2. The **event scanner** looks for new events and adds them to the ped's event list.
3. The **event handler** picks the highest-priority event and, if it wins, puts response tasks
   into slots ([events.md](events.md)).
4. The **task manager** runs the tasks (*Per-frame task management*).
5. The ped-slot table drops this ped's entry (a 16-entry table that, in practice, is never filled:
   **(dead in the original)**).
6. **Look at interesting entities**: if the ped is not flagged to ignore them, has at least one
   "interesting entity" registered, is not already looking at something, is on screen, and a random
   number 0..99 equals 50 (1 in 100 frames), it gathers the vehicles, peds and objects within 15 m
   that are among its interesting entities, picks one at random and looks at it for a random
   3000–4999 ms. **[V]**

So within one frame the order is: scan → handle events → run tasks; a response chosen this frame
is processed in the same frame.

**3. After collision** (world update, for every moving ped) **[V]**: the simplest active task may
correct the ped's position (a simple task's "set ped position" hook: used by tasks that glue the
ped to something, for example sitting or a car seat); if it does not, the simplest task of the
default slot (4) gets the same chance. When one of them did, the ped's render frame is updated.
Then a ped flag is cleared.

**4. After pre-render** (world update) **[V]**: the partial-animation secondary task (slot 4) may
set the ped's position, and if it did and the attack slot holds a "hold entity" task, that one too;
an attack-slot "use gun" task (1017) sets the ped's position; a held weapon of the type that has a
particle effect (weapon type 18) moves the effect to a point 0.05, 0.05, 0.14 m from the right-hand
bone; a ped in a vehicle that is a bike updates its hand/leg placement on the bike.

New peds made by the population code run the main step once at creation, so their first task is set
up before the first frame ([../peds/population.md](../peds/population.md)).

## Interactions

- [events.md](events.md): the event list, scanners and handler that fill primary slots 0–2 and the
  attack/say/partial-animation secondary slots.
- [task-catalogue.md](task-catalogue.md): what each task type does.
- [groups.md](groups.md): group members get their tasks from the group (slot 3, "be in group").
- [../peds/ped.md](../peds/ped.md): the ped control step that calls the intelligence; move states.
- [../peds/population.md](../peds/population.md), [../peds/player.md](../peds/player.md): default
  tasks.
- [../world/world.md](../world/world.md): the after-collision and after-pre-render steps.
- `script/commands.md` (phase 4): script tasks and sequences.

## Fidelity notes

- **Suspended tasks keep their state.** A lower-priority task is not restarted after a response
  ends; it continues. Tasks with timers rely on the *stop timer* hook to pause.
- **Replacing a task deletes the old one without asking it.** Only the callers listed in *Who asks
  tasks to abort* ask first. An implementation that aborts on every replacement changes behaviour
  (for example animations that would have been left blending).
- **Up to 11 simple-task process calls per frame** in the primary slot. A chain where tasks keep
  finishing instantly is cut off after the 11th and continues next frame.
- **A non-runnable active task blocks the secondary slots for that frame** (step 2 of the primary
  part ends the update).
- In a secondary slot, a non-runnable chain is deleted without trying the parent's next sub-task,
  unlike the primary slot.
- A control-sub-task switch asks the old sub-task to abort urgently and then deletes it even if it
  refused.

## Open questions

- *Clear tasks* (the script version) and *flush immediately* are drafts; the exact order of their
  steps and which events survive are not verified.
- The static counter's distance threshold, its counting and its consumers (stuck detection, see
  [events.md](events.md)).
- The ped flag set in step 3 of the first step: which systems read it.

## Appendix: task type IDs **[V]**

Read from the exe: each task class returns a constant type number (script
`docs/spec-provenance/scripts/ai/vtconst.py` in the repository, not exported). Descriptive names are
derived from the class names; "simple"/"complex" is the task kind. Some numbers are shared by
several classes (variants that the engine treats as the same task type): 903 (go to point and stand
still, and its timed variant), 907 (seek entity with four ways of computing the target point), 912
(wander and its eight per-ped-type variants).

Six animation task classes have no fixed number: the number is given when the task is created.
A copy of a "run animation" or "run timed animation" task (as made by sequences and script tasks)
always gets 400 or 402, losing the given number **(original bug)**; see
[tasks-misc.md](tasks-misc.md).
They are described on the catalogue pages: generic animation tasks ("run animation", "run timed
animation", "run animation looped middle", abseil) in [tasks-misc.md](tasks-misc.md); being hit,
hitting a wall and cowering in [tasks-combat.md](tasks-combat.md); chat, hands up, look about,
scratch head and use ATM in [tasks-ped-interaction.md](tasks-ped-interaction.md).

Numbers that decision files and the engine use as **responses** but that are not task types: 200
(no response), 300 (look at the event's source), 1200 (inform the group), 1700 (inform respected
friends); see [events.md](events.md). Inside some complex tasks (entering and leaving cars, going
to a car door) the number 1302 means "finish": the task's next-sub-task step returns nothing
through it after a clean-up step ([tasks-vehicle.md](tasks-vehicle.md)). No task class has the
numbers 226, 817 or 1206, though some code names them.

| ID | Task | Kind | Page |
|---|---|---|---|
| 0 | player on foot | simple | [tasks-movement](tasks-movement.md) |
| 100 | medic treat injured ped | complex | [tasks-combat](tasks-combat.md) |
| 101 | treat accident | complex | [tasks-combat](tasks-combat.md) |
| 102 | give cpr | simple | [tasks-combat](tasks-combat.md) |
| 106 | present id to cop | complex | [tasks-ped-interaction](tasks-ped-interaction.md) |
| 107 | drive fire truck | complex | [tasks-combat](tasks-combat.md) |
| 108 | use swat rope | complex | [tasks-combat](tasks-combat.md) |
| 109 | use water cannon | complex | [tasks-combat](tasks-combat.md) |
| 110 | extinguish fire on foot | complex | [tasks-combat](tasks-combat.md) |
| 200 | none | simple | [tasks-movement](tasks-movement.md) |
| 201 | uninterruptable | simple | [tasks-movement](tasks-movement.md) |
| 202 | pause | simple | [tasks-movement](tasks-movement.md) |
| 203 | stand still | simple | [tasks-movement](tasks-movement.md) |
| 204 | set stay in same place | simple | [tasks-movement](tasks-movement.md) |
| 205 | get up | simple | [tasks-movement](tasks-movement.md) |
| 206 | get up and stand still | complex | [tasks-movement](tasks-movement.md) |
| 207 | fall | simple | [tasks-movement](tasks-movement.md) |
| 208 | fall and get up | complex | [tasks-movement](tasks-movement.md) |
| 209 | fall and stay down | complex | [tasks-movement](tasks-movement.md) |
| 210 | jump | simple | [tasks-movement](tasks-movement.md) |
| 211 | jump | complex | [tasks-movement](tasks-movement.md) |
| 212 | die | simple | [tasks-combat](tasks-combat.md) |
| 213 | drown | simple | [tasks-combat](tasks-combat.md) |
| 214 | die in car | simple | [tasks-combat](tasks-combat.md) |
| 215 | die in car | complex | [tasks-combat](tasks-combat.md) |
| 216 | drown in car | simple | [tasks-combat](tasks-combat.md) |
| 217 | die | complex | [tasks-combat](tasks-combat.md) |
| 218 | dead | simple | [tasks-combat](tasks-combat.md) |
| 219 | tired | simple | [tasks-movement](tasks-movement.md) |
| 220 | sit down | simple | [tasks-movement](tasks-movement.md) |
| 221 | sit idle | simple | [tasks-movement](tasks-movement.md) |
| 222 | stand up | simple | [tasks-movement](tasks-movement.md) |
| 223 | sit down then idle then stand up | complex | [tasks-movement](tasks-movement.md) |
| 224 | observe traffic lights | complex | [tasks-movement](tasks-movement.md) |
| 225 | observe traffic lights and achieve heading | complex | [tasks-movement](tasks-movement.md) |
| 227 | cross road look and achieve heading | complex | [tasks-movement](tasks-movement.md) |
| 228 | turn180 | simple | [tasks-movement](tasks-movement.md) |
| 230 | hit response | complex | [tasks-combat](tasks-combat.md) |
| 231 | hit by gun response | complex | [tasks-combat](tasks-combat.md) |
| 233 | use effect | complex | [tasks-misc](tasks-misc.md) |
| 234 | wait at attractor | complex | [tasks-misc](tasks-misc.md) |
| 235 | use attractor | complex | [tasks-misc](tasks-misc.md) |
| 236 | wait for dry weather | complex | [tasks-misc](tasks-misc.md) |
| 237 | wait for bus | complex | [tasks-misc](tasks-misc.md) |
| 238 | wait for bus | simple | [tasks-misc](tasks-misc.md) |
| 239 | wait for pizza | simple | [tasks-misc](tasks-misc.md) |
| 240 | in air and land | complex | [tasks-movement](tasks-movement.md) |
| 241 | in air | simple | [tasks-movement](tasks-movement.md) |
| 242 | land | simple | [tasks-movement](tasks-movement.md) |
| 243 | be in group | complex | [tasks-misc](tasks-misc.md) |
| 244 | sequence | complex | [tasks-misc](tasks-misc.md) |
| 246 | use paired attractor | complex | [tasks-misc](tasks-misc.md) |
| 247 | use attractor partner | complex | [tasks-misc](tasks-misc.md) |
| 248 | attractor partner wait | complex | [tasks-misc](tasks-misc.md) |
| 249 | use scripted attractor | complex | [tasks-misc](tasks-misc.md) |
| 250 | on fire | complex | [tasks-combat](tasks-combat.md) |
| 254 | climb | simple | [tasks-movement](tasks-movement.md) |
| 255 | player on fire | simple | [tasks-combat](tasks-combat.md) |
| 256 | partner | complex | [tasks-ped-interaction](tasks-ped-interaction.md) |
| 257 | stare at ped | complex | [tasks-ped-interaction](tasks-ped-interaction.md) |
| 258 | use closest free scripted attractor | complex | [tasks-misc](tasks-misc.md) |
| 259 | use effect running | complex | [tasks-misc](tasks-misc.md) |
| 260 | use effect sprinting | complex | [tasks-misc](tasks-misc.md) |
| 261 | use closest free scripted attractor run | complex | [tasks-misc](tasks-misc.md) |
| 262 | use closest free scripted attractor sprint | complex | [tasks-misc](tasks-misc.md) |
| 263 | choking | simple | [tasks-combat](tasks-combat.md) |
| 264 | IK chain | simple | [tasks-misc](tasks-misc.md) |
| 265 | IK manager | simple | [tasks-misc](tasks-misc.md) |
| 266 | IK look at | simple | [tasks-misc](tasks-misc.md) |
| 267 | climb | complex | [tasks-movement](tasks-movement.md) |
| 268 | in water | complex | [tasks-movement](tasks-movement.md) |
| 269 | trigger look at | simple | [tasks-misc](tasks-misc.md) |
| 270 | clear look at | simple | [tasks-misc](tasks-misc.md) |
| 271 | set char decision maker | simple | [tasks-misc](tasks-misc.md) |
| 272 | IK point arm | simple | [tasks-misc](tasks-misc.md) |
| 274 | be still | complex | [tasks-movement](tasks-movement.md) |
| 275 | use sequence | complex | [tasks-misc](tasks-misc.md) |
| 276 | set kinda stay in same place | simple | [tasks-movement](tasks-movement.md) |
| 277 | fall to death | complex | [tasks-movement](tasks-movement.md) |
| 278 | wait until leader area codes match | simple | [tasks-misc](tasks-misc.md) |
| 301 | say | simple | [tasks-ped-interaction](tasks-ped-interaction.md) |
| 302 | shake fist | simple | [tasks-ped-interaction](tasks-ped-interaction.md) |
| 303 | facial | simple | [tasks-ped-interaction](tasks-ped-interaction.md) |
| 305 | facial | complex | [tasks-ped-interaction](tasks-ped-interaction.md) |
| 306 | affect secondary behaviour | simple | [tasks-ped-interaction](tasks-ped-interaction.md) |
| 307 | hold entity | simple | [tasks-ped-interaction](tasks-ped-interaction.md) |
| 308 | pick up entity | simple | [tasks-ped-interaction](tasks-ped-interaction.md) |
| 309 | put down entity | simple | [tasks-ped-interaction](tasks-ped-interaction.md) |
| 310 | go pick up entity | complex | [tasks-ped-interaction](tasks-ped-interaction.md) |
| 311 | duck while shots whizzing | simple | [tasks-combat](tasks-combat.md) |
| 401 | run named anim | simple | [tasks-misc](tasks-misc.md) |
| 415 | duck | simple | [tasks-combat](tasks-combat.md) |
| 417 | sunbathe | complex | [tasks-misc](tasks-misc.md) |
| 425 | play hand signal anim | simple | [tasks-ped-interaction](tasks-ped-interaction.md) |
| 426 | play hand signal anim | complex | [tasks-ped-interaction](tasks-ped-interaction.md) |
| 500 | hit head | simple | [tasks-combat](tasks-combat.md) |
| 501 | evasive step | simple | [tasks-movement](tasks-movement.md) |
| 502 | evasive step | complex | [tasks-movement](tasks-movement.md) |
| 503 | evasive dive | simple | [tasks-movement](tasks-movement.md) |
| 504 | evasive dive and get up | complex | [tasks-movement](tasks-movement.md) |
| 505 | hit ped with car | complex | [tasks-vehicle](tasks-vehicle.md) |
| 506 | kill ped with car | simple | [tasks-vehicle](tasks-vehicle.md) |
| 507 | hurt ped with car | simple | [tasks-vehicle](tasks-vehicle.md) |
| 508 | walk round car | complex | [tasks-movement](tasks-movement.md) |
| 509 | walk round building attempt | complex | [tasks-movement](tasks-movement.md) |
| 510 | walk round object | complex | [tasks-movement](tasks-movement.md) |
| 511 | move back and jump | complex | [tasks-movement](tasks-movement.md) |
| 512 | evasive cower | complex | [tasks-movement](tasks-movement.md) |
| 513 | dive from attached entity and get up | complex | [tasks-movement](tasks-movement.md) |
| 514 | walk round fire | complex | [tasks-movement](tasks-movement.md) |
| 515 | stuck in air | complex | [tasks-movement](tasks-movement.md) |
| 600 | investigate dead ped | complex | [tasks-combat](tasks-combat.md) |
| 601 | react to gun aimed at | complex | [tasks-combat](tasks-combat.md) |
| 602 | wait for backup | complex | [tasks-combat](tasks-combat.md) |
| 604 | extinguish fires | complex | [tasks-combat](tasks-combat.md) |
| 700 | enter car as passenger | complex | [tasks-vehicle](tasks-vehicle.md) |
| 701 | enter car as driver | complex | [tasks-vehicle](tasks-vehicle.md) |
| 702 | steal car | complex | [tasks-vehicle](tasks-vehicle.md) |
| 703 | drag ped from car | complex | [tasks-vehicle](tasks-vehicle.md) |
| 704 | leave car | complex | [tasks-vehicle](tasks-vehicle.md) |
| 705 | leave car and die | complex | [tasks-vehicle](tasks-vehicle.md) |
| 706 | leave car and flee | complex | [tasks-vehicle](tasks-vehicle.md) |
| 707 | leave car and wander | complex | [tasks-vehicle](tasks-vehicle.md) |
| 708 | scream in car then leave | complex | [tasks-vehicle](tasks-vehicle.md) |
| 709 | car drive | simple | [tasks-vehicle](tasks-vehicle.md) |
| 710 | drive to point | complex | [tasks-vehicle](tasks-vehicle.md) |
| 711 | car drive wander | complex | [tasks-vehicle](tasks-vehicle.md) |
| 712 | enter car as passenger timed | complex | [tasks-vehicle](tasks-vehicle.md) |
| 713 | enter car as driver timed | complex | [tasks-vehicle](tasks-vehicle.md) |
| 714 | leave any car | complex | [tasks-vehicle](tasks-vehicle.md) |
| 715 | enter boat as driver | complex | [tasks-vehicle](tasks-vehicle.md) |
| 716 | leave boat | complex | [tasks-vehicle](tasks-vehicle.md) |
| 717 | enter any car as driver | complex | [tasks-vehicle](tasks-vehicle.md) |
| 718 | enter car as passenger wait | complex | [tasks-vehicle](tasks-vehicle.md) |
| 719 | car drive timed | simple | [tasks-vehicle](tasks-vehicle.md) |
| 720 | shuffle seats | complex | [tasks-vehicle](tasks-vehicle.md) |
| 721 | drive point route | complex | [tasks-vehicle](tasks-vehicle.md) |
| 722 | open driver door | complex | [tasks-vehicle](tasks-vehicle.md) |
| 723 | car set temp action | simple | [tasks-vehicle](tasks-vehicle.md) |
| 724 | car drive mission | complex | [tasks-vehicle](tasks-vehicle.md) |
| 725 | car drive | complex | [tasks-vehicle](tasks-vehicle.md) |
| 726 | car drive mission flee scene | complex | [tasks-vehicle](tasks-vehicle.md) |
| 728 | open passenger door | complex | [tasks-vehicle](tasks-vehicle.md) |
| 729 | car drive mission kill ped | complex | [tasks-vehicle](tasks-vehicle.md) |
| 730 | leave car as passenger wait | complex | [tasks-vehicle](tasks-vehicle.md) |
| 800 | go to car door and stand still | complex | [tasks-vehicle](tasks-vehicle.md) |
| 801 | car align | simple | [tasks-vehicle](tasks-vehicle.md) |
| 802 | car open door from outside | simple | [tasks-vehicle](tasks-vehicle.md) |
| 803 | car open locked door from outside | simple | [tasks-vehicle](tasks-vehicle.md) |
| 804 | pick up bike | simple | [tasks-vehicle](tasks-vehicle.md) |
| 805 | car close door from inside | simple | [tasks-vehicle](tasks-vehicle.md) |
| 806 | car close door from outside | simple | [tasks-vehicle](tasks-vehicle.md) |
| 807 | car get in | simple | [tasks-vehicle](tasks-vehicle.md) |
| 808 | car shuffle | simple | [tasks-vehicle](tasks-vehicle.md) |
| 809 | car wait to slow down | simple | [tasks-vehicle](tasks-vehicle.md) |
| 810 | car wait for door not to be in use | simple | [tasks-vehicle](tasks-vehicle.md) |
| 811 | car set ped in as passenger | simple | [tasks-vehicle](tasks-vehicle.md) |
| 812 | car set ped in as driver | simple | [tasks-vehicle](tasks-vehicle.md) |
| 813 | car get out | simple | [tasks-vehicle](tasks-vehicle.md) |
| 814 | car jump out | simple | [tasks-vehicle](tasks-vehicle.md) |
| 815 | car force ped out | simple | [tasks-vehicle](tasks-vehicle.md) |
| 816 | car set ped out | simple | [tasks-vehicle](tasks-vehicle.md) |
| 820 | car slow drag ped out | simple | [tasks-vehicle](tasks-vehicle.md) |
| 821 | car slow be dragged out | simple | [tasks-vehicle](tasks-vehicle.md) |
| 822 | car set ped slow dragged out | simple | [tasks-vehicle](tasks-vehicle.md) |
| 823 | car slow be dragged out | complex | [tasks-vehicle](tasks-vehicle.md) |
| 824 | car slow be dragged out and stand up | complex | [tasks-vehicle](tasks-vehicle.md) |
| 826 | bike jacked | simple | [tasks-vehicle](tasks-vehicle.md) |
| 827 | set ped as auto driver | simple | [tasks-vehicle](tasks-vehicle.md) |
| 828 | car go to point near door until door not in use | simple | [tasks-vehicle](tasks-vehicle.md) |
| 829 | wait until ped is out car | simple | [tasks-vehicle](tasks-vehicle.md) |
| 830 | go to boat steering wheel | complex | [tasks-vehicle](tasks-vehicle.md) |
| 831 | get on boat seat | complex | [tasks-vehicle](tasks-vehicle.md) |
| 832 | create car and get in | simple | [tasks-vehicle](tasks-vehicle.md) |
| 833 | wait until ped is in car | simple | [tasks-vehicle](tasks-vehicle.md) |
| 834 | car fall out | simple | [tasks-vehicle](tasks-vehicle.md) |
| 900 | go to point | simple | [tasks-movement](tasks-movement.md) |
| 901 | go to point shooting | complex | [tasks-movement](tasks-movement.md) |
| 902 | achieve heading | simple | [tasks-movement](tasks-movement.md) |
| 903 | go to point and stand still | complex | [tasks-movement](tasks-movement.md) |
| 903 | go to point and stand still timed | complex | [tasks-movement](tasks-movement.md) |
| 904 | go to point and stand still and achieve heading | complex | [tasks-movement](tasks-movement.md) |
| 905 | follow point route | complex | [tasks-movement](tasks-movement.md) |
| 906 | follow node route | complex | [tasks-movement](tasks-movement.md) |
| 907 | seek entity (fixed pos position) | complex | [tasks-movement](tasks-movement.md) |
| 907 | seek entity (radius angle offset position) | complex | [tasks-movement](tasks-movement.md) |
| 907 | seek entity (standard position) | complex | [tasks-movement](tasks-movement.md) |
| 907 | seek entity (x y offset position) | complex | [tasks-movement](tasks-movement.md) |
| 908 | flee point | complex | [tasks-movement](tasks-movement.md) |
| 909 | flee entity | complex | [tasks-movement](tasks-movement.md) |
| 910 | smart flee point | complex | [tasks-movement](tasks-movement.md) |
| 911 | smart flee entity | complex | [tasks-movement](tasks-movement.md) |
| 912 | wander | complex | [tasks-movement](tasks-movement.md) |
| 912 | wander cop | complex | [tasks-movement](tasks-movement.md) |
| 912 | wander criminal | complex | [tasks-movement](tasks-movement.md) |
| 912 | wander flee | complex | [tasks-movement](tasks-movement.md) |
| 912 | wander gang | complex | [tasks-movement](tasks-movement.md) |
| 912 | wander medic | complex | [tasks-movement](tasks-movement.md) |
| 912 | wander prostitute | complex | [tasks-movement](tasks-movement.md) |
| 912 | wander standard | complex | [tasks-movement](tasks-movement.md) |
| 913 | follow leader in formation | complex | [tasks-movement](tasks-movement.md) |
| 915 | go to attractor | complex | [tasks-movement](tasks-movement.md) |
| 917 | avoid other ped while wandering | complex | [tasks-movement](tasks-movement.md) |
| 918 | go to point any means | complex | [tasks-movement](tasks-movement.md) |
| 920 | turn to face entity or coord | complex | [tasks-movement](tasks-movement.md) |
| 922 | seek entity any means (x y offset position) | complex | [tasks-movement](tasks-movement.md) |
| 923 | follow leader any means | complex | [tasks-movement](tasks-movement.md) |
| 924 | go to point aiming | complex | [tasks-movement](tasks-movement.md) |
| 925 | track entity | complex | [tasks-movement](tasks-movement.md) |
| 926 | go to point fine | simple | [tasks-movement](tasks-movement.md) |
| 927 | flee any means | complex | [tasks-movement](tasks-movement.md) |
| 928 | flee shooting | complex | [tasks-movement](tasks-movement.md) |
| 931 | follow patrol route | complex | [tasks-movement](tasks-movement.md) |
| 932 | goto door and open | complex | [tasks-movement](tasks-movement.md) |
| 933 | seek entity aiming | complex | [tasks-movement](tasks-movement.md) |
| 934 | slide to coord | simple | [tasks-movement](tasks-movement.md) |
| 935 | investigate disturbance | complex | [tasks-movement](tasks-movement.md) |
| 936 | follow ped footsteps | complex | [tasks-movement](tasks-movement.md) |
| 939 | avoid entity | complex | [tasks-movement](tasks-movement.md) |
| 1000 | kill ped on foot | complex | [tasks-combat](tasks-combat.md) |
| 1001 | kill ped on foot melee | complex | [tasks-combat](tasks-combat.md) |
| 1002 | kill ped on foot armed | complex | [tasks-combat](tasks-combat.md) |
| 1003 | destroy car | complex | [tasks-combat](tasks-combat.md) |
| 1004 | destroy car melee | complex | [tasks-combat](tasks-combat.md) |
| 1005 | destroy car armed | complex | [tasks-combat](tasks-combat.md) |
| 1006 | react to attack | complex | [tasks-combat](tasks-combat.md) |
| 1007 | be kicked on ground | simple | [tasks-combat](tasks-combat.md) |
| 1008 | be hit | simple | [tasks-combat](tasks-combat.md) |
| 1009 | be hit while moving | simple | [tasks-combat](tasks-combat.md) |
| 1014 | kill all threats | complex | [tasks-combat](tasks-combat.md) |
| 1015 | kill ped group on foot | complex | [tasks-combat](tasks-combat.md) |
| 1016 | fight | simple | [tasks-combat](tasks-combat.md) |
| 1017 | use gun | simple | [tasks-combat](tasks-combat.md) |
| 1018 | throw projectile | simple | [tasks-combat](tasks-combat.md) |
| 1019 | fighting control | simple | [tasks-combat](tasks-combat.md) |
| 1020 | gun control | simple | [tasks-combat](tasks-combat.md) |
| 1021 | throw control | simple | [tasks-combat](tasks-combat.md) |
| 1022 | gang drive by | simple | [tasks-combat](tasks-combat.md) |
| 1027 | stealth kill | simple | [tasks-combat](tasks-combat.md) |
| 1028 | kill ped on foot stealth | complex | [tasks-combat](tasks-combat.md) |
| 1031 | road rage | complex | [tasks-combat](tasks-combat.md) |
| 1032 | kill ped from boat | complex | [tasks-combat](tasks-combat.md) |
| 1033 | set char ignore weapon range flag | simple | [tasks-combat](tasks-combat.md) |
| 1034 | seek cover until target dead | complex | [tasks-combat](tasks-combat.md) |
| 1100 | arrest ped | simple | [tasks-combat](tasks-combat.md) |
| 1101 | arrest ped | complex | [tasks-combat](tasks-combat.md) |
| 1103 | police pursuit | complex | [tasks-combat](tasks-combat.md) |
| 1104 | be cop | complex | [tasks-combat](tasks-combat.md) |
| 1105 | kill criminal | complex | [tasks-combat](tasks-combat.md) |
| 1106 | cop in car | complex | [tasks-combat](tasks-combat.md) |
| 1201 | gang leader | complex | [tasks-ped-interaction](tasks-ped-interaction.md) |
| 1202 | partner deal | complex | [tasks-ped-interaction](tasks-ped-interaction.md) |
| 1203 | partner greet | complex | [tasks-ped-interaction](tasks-ped-interaction.md) |
| 1204 | partner chat | complex | [tasks-ped-interaction](tasks-ped-interaction.md) |
| 1205 | gang hassle vehicle | complex | [tasks-ped-interaction](tasks-ped-interaction.md) |
| 1207 | gang follower | complex | [tasks-ped-interaction](tasks-ped-interaction.md) |
| 1208 | walk alongside ped | complex | [tasks-ped-interaction](tasks-ped-interaction.md) |
| 1209 | partner shove | complex | [tasks-ped-interaction](tasks-ped-interaction.md) |
| 1210 | signal at ped | complex | [tasks-ped-interaction](tasks-ped-interaction.md) |
| 1211 | pass object | complex | [tasks-ped-interaction](tasks-ped-interaction.md) |
| 1212 | gang hassle ped | complex | [tasks-ped-interaction](tasks-ped-interaction.md) |
| 1213 | wait for ped | complex | [tasks-ped-interaction](tasks-ped-interaction.md) |
| 1214 | do hand signal | simple | [tasks-ped-interaction](tasks-ped-interaction.md) |
| 1215 | be in couple | complex | [tasks-ped-interaction](tasks-ped-interaction.md) |
| 1216 | go to vehicle and lean | complex | [tasks-ped-interaction](tasks-ped-interaction.md) |
| 1217 | lean on vehicle | simple | [tasks-ped-interaction](tasks-ped-interaction.md) |
| 1218 | chat | complex | [tasks-ped-interaction](tasks-ped-interaction.md) |
| 1219 | gang join respond | complex | [tasks-ped-interaction](tasks-ped-interaction.md) |
| 1301 | toggle ped threat scanner | simple | [tasks-misc](tasks-misc.md) |
| 1303 | jet pack | simple | [tasks-movement](tasks-movement.md) |
| 1304 | swim | simple | [tasks-movement](tasks-movement.md) |
| 1306 | duck toggle | simple | [tasks-movement](tasks-movement.md) |
| 1307 | wait until area codes match | simple | [tasks-misc](tasks-misc.md) |
| 1308 | on escalator | simple | [tasks-movement](tasks-movement.md) |
| 1309 | prostitute solicit | complex | [tasks-ped-interaction](tasks-ped-interaction.md) |
| 1400 | interior use info | complex | [tasks-misc](tasks-misc.md) |
| 1401 | interior go to info | complex | [tasks-misc](tasks-misc.md) |
| 1402 | interior be in house | complex | [tasks-misc](tasks-misc.md) |
| 1403 | interior be in office | complex | [tasks-misc](tasks-misc.md) |
| 1404 | interior be in shop | complex | [tasks-misc](tasks-misc.md) |
| 1405 | interior shop keeper | complex | [tasks-misc](tasks-misc.md) |
| 1406 | interior lie in bed | simple | [tasks-misc](tasks-misc.md) |
| 1407 | interior sit in chair | simple | [tasks-misc](tasks-misc.md) |
| 1408 | interior sit at desk | simple | [tasks-misc](tasks-misc.md) |
| 1600 | use mobile phone | complex | [tasks-ped-interaction](tasks-ped-interaction.md) |
| 1604 | use goggles | complex | [tasks-ped-interaction](tasks-ped-interaction.md) |
| 1800 | use scripted brain | complex | [tasks-misc](tasks-misc.md) |
| 1801 | finish brain | simple | [tasks-misc](tasks-misc.md) |
