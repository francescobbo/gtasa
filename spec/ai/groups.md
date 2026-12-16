# Ped groups

## Purpose

A ped group binds up to eight peds (one leader, up to seven followers) so that they act as a unit:
gang members who walk together, the player's recruited gang (the "homies"), mission teams. The
group has its own small intelligence. It keeps one task per member and role, hands these tasks
to the members, and answers some events **for the whole group** (one decision, then tasks for
every member) instead of letting each member answer alone. This page describes the group table,
membership, the group's per-frame update, how a group event becomes member tasks, the default
behaviour of members, the follower positions, and the player's group (recruiting and commands).

The per-ped event system (event lists, priorities, the per-ped decision) is on
[events.md](events.md). The task framework (simple and complex tasks, task slots, abort
urgencies) is on [tasks.md](tasks.md); each task named here is described on its catalogue page.
The decision-maker files (`*.grp`, `*.ped`) are described on
[../formats/ped-config.md](../formats/ped-config.md).

## Concepts

- **Group**: one record of a fixed table of **8** groups. A group is *active* (in use) or free.
- **Leader** and **followers**: member slot 7 is the leader, slots 0–6 are the followers. Code that
  walks "all members" walks slots 0–6 and then 7, so the leader is always last. Most per-member
  loops in this page use that order; a few walk only the followers (said so where it matters).
- **Mission group flag**: a per-group flag. It is set on the player's group and on groups that a
  script marks. It changes the default group decision maker, makes the group always willing to
  fight, and stops new members from getting a cigarette or a bottle.
- **Follow mode** ("members enter the leader's vehicle"): a per-group flag, set (1) when a group is
  made. The player's "follow me" command sets it and "wait here" clears it. While it is clear the
  followers do not follow the leader into vehicles, and the player's group ignores the player's
  attack command and the player's damage.
- **Group task lists**: the group intelligence keeps four lists of 8 entries, one entry per member
  slot (entry *i* belongs to the ped in member slot *i*). Each entry holds at most one task (owned by
  the group) and, for the secondary list, a secondary task slot number:

  | List | Filled by | Used for |
  |---|---|---|
  | event response | the group's response to a group event, event task allocators | the member's current job for the group |
  | secondary | (no user found in the group code; cleared with the event response list) | a secondary task (attack, say, ...) for the member |
  | script command | scripts | a task a script gave the member through the group |
  | default | the default task allocator | what the member does when nothing else applies |

- **Group event**: a wrapper event (type 47, "group event") that carries a **source ped** and an
  **inner event** (for example "damage" or "leader entered car as driver"). Only group events reach a
  group. A group keeps one *current* group event and at most one *pending* one.
- **Group decision maker**: a decision table (from a `.grp` file) that maps the inner event to a
  **group response type** (numbers 1502–1517 below). The response type picks the handler that gives
  the members their tasks.
- **Default task allocator**: one of six fixed strategies that fill the default list (follow the
  leader, stand still, chat, sit in the leader's car, ...). Each group has exactly one.
- **Task allocator** (event or primary): a small object that some group responses create instead of
  writing the tasks directly. It writes the event response list when the members change and may
  re-write it on a timer (for example "kill threats", re-planned every 5 s).
- **Follower offsets**: a fixed table of 2D offsets, one per follower slot, that the follow tasks
  and the group teleport use.

## Data

### The group table **[V]**

- 8 groups, indexed 0–7, each with an *active* flag. A new group takes the **first free index**
  (all 8 in use: no group, index −1). Making a group flushes it (no members, no events, no tasks,
  no allocators, decision maker index −1, sequence index −1, mission flag clear).
- Freeing a group clears its active flag and flushes it the same way.
- **The player's group**: when the player's ped is made (and it is not itself a group member, as
  in the second player's case), a group is made for it: default allocator *random* (type 5),
  **mission group flag set**, the player becomes its leader, and the group is updated once. The
  player data keeps this group's index. As the player's ped is normally the first to make a group,
  this is group **0**. Some code assumes this and tests group 0 directly for "is in the player's
  group" **[D]** (the index assumption; the tests are [V]).

### One group **[V]**

| Item | Type | Initial value | Meaning |
|---|---|---|---|
| followers | 7 ped references | none | member slots 0–6 |
| leader | ped reference | none | member slot 7 |
| separation range | float, metres | **60.0** | followers farther than this from the leader leave (see *Membership update*) |
| follow mode | flag | **1** | see *Concepts* |
| mission group flag | flag | 0 | see *Concepts* |
| last partner ped | ped | none | the ped the group last answered with a partner task (deal, greet, walk alongside); such peds do not trigger the "like/respect" responses again |
| current group event | event | none | |
| pending group event | event | none | the best group event received since the last update |
| four task lists | 4 × 8 entries | empty | see *Concepts* |
| default task allocator | one of 6 | *stand still* (type 2) | |
| primary task allocator | allocator or none | none | set by scripts |
| event response allocator | allocator or none | none | made by the response to the current group event |
| group decision maker index | integer | −1 | −1: the built-in default (see *Group decision*) |
| sequence index | integer | −1 | a script sequence used by one response (1513, see *Leader entered a car*) |

All member references are entity references: a deleted ped clears its slot.

### Follower offsets **[V]**

A table of 16 (x, y) offsets in metres, built at start-up from a spacing *s* = **1.0** (*t* = *s* + 0.25 = 1.25):

| Slot | x | y | Slot | x | y |
|---|---|---|---|---|---|
| 0 | −1 | 1 | 8 | −1 | 0 |
| 1 | 1 | 1 | 9 | 1 | 0 |
| 2 | 0 | 1 | 10 | 0 | −1.25 |
| 3 | −1 | 0 | 11 | −1.25 | −1.25 |
| 4 | 1 | 0 | 12 | 1.25 | −1.25 |
| 5 | −1 | −1 | 13 | 0 | −2.5 |
| 6 | 0 | −1 | 14 | −1 | −2.5 |
| 7 | 1 | −1 | 15 | 1 | −2.5 |

Follower slot *i* (0–6) uses entry *i*. Entries 7–15 are not used by the group code (the formation
task itself may use the table: see its catalogue page). A second helper of the table returns the
entry for a cell of a 3 × 3 grid (−1..1, −1..1), used by the follow tasks **[V]**.

## Behaviour

### Order inside a frame **[V]**

All groups are updated once per frame by the world update, after the players' per-frame step and
the scripted task records ([../world/world.md](../world/world.md), *The per-frame update*, step 18).
The update visits the 8 groups in index order. For each **active** group:

1. the membership update (below);
2. the group intelligence update (below);
3. if the group now has **no member at all** (no follower and no leader), it is freed. A leader
   alone keeps the group.

Then the **mission decision-maker switch** runs once (see *Group decision*).

Group events reach groups at other times: when a ped's event is passed on to its group (delayed
group event queue, [world/world.md](../world/world.md) step 3), directly from tasks and from the
player's controls (see *Where group events come from*). Each delivery goes through *Adding a group
event*, which only stores a pending event; the reaction happens in the next group update.

### Membership

#### Adding a follower **[V]**

Adding ped *P* as follower:

1. Clear *P*'s "already sat in the leader's car" marker (see *Leader entered a car*). If the leader
   exists and is a player, clear *P*'s "left the player's group" marker.
2. If *P* already is a follower or the leader: stop.
3. Put *P* in the **first empty follower slot** (0–6). No empty slot: stop (the ped is not added).
4. If *P* is not a player: switch *P* to the **group-member decision maker** (see *How membership
   changes a member's own responses*).
5. If the group's mission flag is clear and *P*'s current weapon is the fist (weapon type 0): draw a
   random number *r* = ⌊100 × rand01⌋ (one `rand()`; [../core/random.md](../core/random.md)):
   *r* < 33: *P* gets the model `CJ_CIGGY` in its hand; 33 ≤ *r* < 66: `CJ_BEAR_BOTTLE`;
   otherwise nothing.

#### Setting the leader **[V]**

Setting ped *P* as leader: if *P* is a follower it is first removed from its follower slot; an
existing leader is removed (as in *Removing a member*); *P* becomes the leader (decision maker
switched as in step 4 above); then step 5 above (held object) applies to *P*.

#### Removing a member **[V]**

Removing the ped of member slot *i* (also used by every "leave" path below):

1. The slot is cleared (the reference dropped).
2. If the ped is not a player: if it carries the recruit radar blip (set on recruiting, below) the
   blip is removed; its decision maker is restored (see *How membership changes a member's own
   responses*); and if the group's leader is a player, the ped gets the **"left the player's group"
   marker** (a ped flag; cleared again when it joins a player's group) **[?]** (what reads the marker
   is not traced here).

Removing all followers (the player's "disband", scripts) removes slots 0–6 in order; the disband
variant skips peds that a script made (mission peds).

#### Membership update (each frame) **[V]**

1. For each slot 0–7 in order: a ped that is **not alive** is removed — except the leader when the
   leader is a player (a dead player stays leader).
2. If there is no leader: the **first non-empty follower slot** (lowest index) is promoted: removed
   from its slot (as above) and made leader (decision maker switched to the group-member one when
   not a player). If there is still no leader (no followers), stop.
3. For each follower slot 0–6: a follower that is not marked "stay in group at any distance" (a ped
   flag set while the player's group is hidden, below) is removed when **both**
   - its squared 3D distance to the leader is **greater** than the separation range squared (both
     values rounded to single precision before the comparison), and
   - its area code (interior number) equals the leader's.

   So a follower in another interior than its leader is never dropped for distance.

The separation range is 60 m for every new group; recruiting a ped into the player's group sets the
player's group's range to **120 m**.

#### Group teleport **[D]**

A script can teleport a whole group to a point *p*: the living leader is teleported to *p*. If the
current group event is "leader entry/exit" (77), nothing more happens. Otherwise, if the leader is
on foot, every follower that sits in a vehicle, is alive and was not made by a script is set out of
its vehicle at once. Then each living follower *i* (0–6) is teleported to
*p* + (offset *i*.x, offset *i*.y, 0), moved to a nearby free spot, and its highest non-empty primary
task is asked to abort (leisurely).

#### Hiding the player's group **[V]**

Scripts can hide the player's group (for example around a cut): for each follower not made by a
script, its visibility and collision flags are cleared and it is marked "stay in group at any
distance", the old value of that mark kept per slot. Showing the group sets the flags again
(collision only for followers on foot) and restores the mark.

### How a member runs its group task **[V]**

A member does group work through the task **"be in group" (243)** in one of its primary slots
(recruiting puts it in the primary script slot; scripts and the gang spawner give it too). This
complex task asks the group for the ped's **main group task**, in this priority:

1. the ped's entry in the **script command** list, else
2. its entry in the **event response** list, else
3. its entry in the **default** list.

The be-in-group task runs a **copy** of that task as its sub-task. Every frame it checks the group's
answer again. If the group's task changed (another task object, or another type), it asks its
sub-task to abort (urgent) and, if it agrees, replaces it with a copy of the new one. If the group has
no task for the ped any more, the sub-task is also asked to abort (urgent); on yes the
be-in-group task has no sub-task. When the sub-task finishes by itself, the group's task of the same
type is deleted from the ped's entry (script command list first, then event response, then both the
secondary and the default list), and the next main task is taken. The group's secondary task for the
ped (secondary list) is copied into the ped's secondary task slot the list names, the same way. When
be-in-group is aborted immediately, it hands both tasks back (deletes them from the lists) first.

(The details of the be-in-group task are on [tasks-misc.md](tasks-misc.md).)

### Setting a task in a list **[V]**

Writing task *T* into ped *P*'s entry of a list (used by every response below) works on **copies**:
find *P*'s entry (none: nothing happens). If the entry has a task and its type differs from *T*'s
type, or the write is forced (the script command list always forces), the entry gets a copy of *T*
and the old task is deleted. If the entry has no task, it gets a copy of *T*. **An entry that
already holds a task of the same type keeps the old task** (its parameters are not updated).

### The group intelligence update (each frame) **[V]**

1. **Player made safe**: while the player's control is switched off by a script ("player made safe"
   state of the wanted record), a group whose leader is the player — or whose current event comes from
   a ped in a group the player leads — drops its current event, its event response allocator, and
   all tasks of the event response and secondary lists. Events "leader entry/exit" (77) and "leader
   entered car as driver" (54) are kept.
2. **Current event still valid?** If there is a current event and no primary allocator, the event
   (and the event response allocator) is dropped when **no member has a task** in the event response
   or secondary list (the response is done), or when the event is an "attack" command (71) from a
   ped that is itself a member.
3. **Member change**: for each slot *i* (0–7) whose event response entry does not hold the ped of
   member slot *i*, entry *i* of the event response, secondary and default lists gets that ped
   (the three lists are only written together, when the event response entry differs). If any entry
   changed, then:
   - with a primary allocator: it re-allocates its tasks;
   - otherwise: all default tasks are deleted and the default allocator re-allocates for all
     members; the script command list is re-ordered to the new member slots (a ped keeps its task
     when it moved slot; tasks of peds no longer in the group are deleted); and if there is a current
     event: with an event response allocator, the event response list is cleared (the secondary
     list is not) and the allocator re-allocates; without one, the response is computed again from
     scratch (*Turning a group event into tasks*, which clears both lists).
4. **Pending event**: if there is a pending event, it becomes the current one when there is no
   current event, or when (the inner events have different types, or the pending inner event can be
   interrupted by one of the same type) **and** the pending event takes priority over the current
   one (*Group event priority*). The old current event and its allocator are dropped and the
   response is computed. Otherwise, if the two inner events have the same type and the pending one
   can be interrupted by the same type, a copy of the pending event is kept to be **added again** at
   the end of this update.
5. **Primary allocator**: if there is one, it runs its per-frame step; when that reports "finished",
   the allocator is deleted.
6. A pending event that did not become current is deleted.
7. If there is no primary allocator, there is a current event and it has an event response
   allocator: that allocator runs its per-frame step.
8. The copy kept in step 4, if any, is added (*Adding a group event*) and deleted.

Because step 4 runs before steps 5–7, an allocator made for a new event already runs its per-frame
step in the same update.

### Adding a group event **[V]**

An event offered to a group is accepted only if all of these hold:

1. It is a group event (type 47). Every other event is rejected. **(original behaviour)** The global
   event list is offered to every active group each frame ([../world/world.md](../world/world.md)
   step 2), and one acquaintance-scanner path offers a plain "hate" event to the ped's group; both
   are rejected here unless they are group events.
2. Its source ped is a member of this group.
3. The inner event says it affects this group (*Which inner events affect a group*).
4. The inner event's source entity is not a member of this group.
5. If the inner event has an editable response: the **group response** is computed now
   (*Group decision*); response "none" (200) rejects the event.

An accepted event is copied into the pending slot if the slot is empty; otherwise it replaces the
pending event only if it takes priority over it. The caller learns whether it was accepted (the
player's attack command uses this, below).

### Group event priority **[V]**

Group event *A* takes priority over group event *B*:

1. if *A*'s inner event type is one of **7** (dragged out of car), **54** (leader entered car as
   driver), **55** (leader exited car as driver), **57** (leader quit entering car as driver), **71**
   (player command: attack), **76** (player command: gather), **77** (leader entry/exit): yes;
2. else if *B*'s inner type is in that list: no;
3. else: the inner events' own priority test ([events.md](events.md)).

### Which inner events affect a group

| Inner event | Affects the group when | Mark |
|---|---|---|
| any other | always | [V] |
| dragged out of car (7) | the group's leader is the player | [V] |
| damage (9) | not from weapon 23 (silenced pistol); otherwise always, unless the source ped is doing task 1027 **[?]** (then a test over each member's position against the source decides) | [D] |
| acquaintance ped: hate/dislike/like/respect (36–39) | the other ped exists and is not a member; for like/respect (38, 39) also: it is not the group's last partner ped, the group's leader is not a player, and the other ped is not in the player's group | [V] |
| leader entered car as driver (54) | the event has a vehicle, the group's follow mode is on, and some follower is not yet in that vehicle or is still doing task 704 **[?]** | [D] |
| leader exited car as driver (55) | some follower sits in the leader's vehicle, or is doing task 700 (enter car as passenger) or 718 (enter car as passenger and wait) | [V] |
| leader quit entering car as driver (57) | the group's current event is "leader entered car as driver" (54) | [V] |
| player command (71, 76) | the leader is a player and every follower has the leader's area code; for attack (71) also: at least one follower is not marked "does not listen to the player" | [V] |
| danger (75) | the source is a ped, the group has a leader, and the leader is within the danger radius (2D) of the danger | [D] |

### Group decision **[D]** (**[V]** where marked)

The group response to an event is computed once, when the event is offered:

1. Pick the **deciding member**: the leader if it is not a player, else the first follower (slot
   order). With a deciding member, classify the event's source relative to it (friend / threat /
   player / other, as on [../formats/ped-config.md](../formats/ped-config.md)) and note whether it
   is in a vehicle; ask the group decision table. Without one, the response is "none".
2. If the response is still "none" and the leader is a player, ask again with the player as the
   deciding member.

The response types 1200 (inform group), 1700 (inform respected friends) and 300 (look at) are
excluded from a group's choice.

**Which table** **[V]**: the group's decision maker index; −1 means the built-in default:
`MISSION.grp` when the group's mission flag is set, else `RANDOM.grp`. The slot table (see
ped-config) has `RANDOM.grp` in slot 8 and `RANDOM2.grp` in slot 9.

**Mission decision-maker switch** (after all groups are updated, each frame) **[V]**: let *M* =
"a mission is running" (the script on-mission flag is 1), *W* = the value of *M* remembered from
the last frame, and *K* = a counter that adds 1, while *W* is set, each time the kill bookkeeping
credits a ped's death to the player (the same place that adds to the player's havoc and chase values).

- *M* and not *W* (a mission just started): *K* = 0; value 9.
- not *M* and *W* (a mission just ended): *K* = 0; value −1.
- *M* and *K* = 8: value −1.
- otherwise *M*: value 9.
- otherwise: no change.

With a value, every active group **without** the mission flag gets that decision maker index.
Then *W* = *M*, and *K* = 0 when not *M*.

So during a mission, non-mission groups use `RANDOM2.grp` (gang members who sometimes hassle instead
of attacking: see the observed table below) until the player has killed **8** peds in that
mission; from then on (and outside missions) they use `RANDOM.grp`. Groups set to another maker by a
script are overwritten too, unless they carry the mission flag.

**Observed group decisions** **[O]**: the shipped `.grp` files (in `Allowed`) give these response
types (weights per source kind in file order are on ped-config; "V"/"F" = allowed in a vehicle / on
foot):

| Event | `RANDOM.grp` | `RANDOM2.grp` | `MISSION.grp` |
|---|---|---|---|
| 7 dragged out of car | 1502, 1505 | 1502, 1505 | 1511 |
| 9 damage | 1502, 1505 | 1502, 1505 | 1502 |
| 15 shot fired | 1502, 1505 | 1502, 1505 | – |
| 20 sexy ped | 200, 1504, 1508 | same | – |
| 31 gun aimed at | 1502, 1505 | same | 1502 |
| 36 hate | 200, 1502 (F), 1516 (V) | 200, 1516 (V), 1517 (F) | 1502 (F), 1516 (V) |
| 37 dislike | 1504, 200, 1509 (F), 1516 (V) | 1504, 200, 1516 (V), 1517 (F) | 1502 (F), 1516 (V) |
| 38 like, 39 respect | 200, 1506, 1507 | same | – |
| 41 vehicle damage (weapon) | 200, 1502 (V) | same | 1516 (V) |
| 54 leader entered car | 1512 | 1512 | 1512 |
| 55 leader exited car | 1511 | 1511 | 1511 |
| 61 sound loud | 1503 | 1503 | – |
| 71 command: attack | – | – | 1514 |
| 72 seen cop | 200, 1515 | same | – |
| 73 vehicle damage (collision) | 200, 1502 (V) | same | 1516 (V) |
| 75 danger | 1505 | 1505 | – |

Events 61 (sound loud) and 76 have no handler or row that does anything (see the dispatch table):
a 1503 for event 61 has no effect. `MISSION.grp` also has a line for event 0 (it lands on decision
index 0, i.e. event 7, as described on ped-config; the final decision 7 there is 1511 since the
event-7 line comes later).

### Turning a group event into tasks

When an event becomes current, the event response and secondary lists are cleared, and the inner
event's **type** selects a handler; most handlers then switch on the **group response type**.
A handler either writes tasks straight into the event response list (and the event ends when all
those tasks are done: update step 2) or returns a task allocator that stays with the event.

#### Dispatch **[V]**

| Inner event | Handler |
|---|---|
| 7 dragged out of car | *Threat* (source: the car-jacker), see below |
| 9 damage | *Threat* (source: the damager), "kill on foot" variant |
| 15 shot fired | *Threat* (source: the shooter) |
| 20 sexy ped | *Sexy ped* |
| 31 gun aimed at | *Threat* (source: the aiming ped) |
| 36, 37 hate, dislike | *Hate/dislike* |
| 38, 39 like, respect | *Like/respect* |
| 41, 73 vehicle damage | *Threat* (source: the attacker), "drive-by" variant |
| 54 leader entered car as driver | *Leader entered a car* |
| 55 leader exited car as driver | *Leave vehicles* (with fire check) |
| 57 leader quit entering car as driver | *Leave vehicles* (plain) |
| 71, 76 player command | *Player command* |
| 72 seen cop | *Seen cop* |
| 75 danger | flee (as 1505) from the source ped when the response is 1505 |
| 77 leader entry/exit | *Leader entry/exit* |
| 90 new gang member | *New member* |
| 92 lean on vehicle | the leader goes to the vehicle and leans on it ("go to vehicle and lean" 1216, with the event's duration) |
| any other | nothing |

#### Group response types **[V]**

These are the actions behind the response numbers. "Members" means all members, leader included,
unless stated. "Near" tests use the **squared 3D distance from the leader** to the other ped.

| Response | Action |
|---|---|
| 1502 attack | If the group *may fight* the ped: a "kill threats" allocator — the **random-group** kind when the group's mission flag is clear, the **basic** kind when set. Otherwise: as 1505. |
| 1503 kill on foot | If the group may fight: every member gets "kill ped on foot" (1000) against the ped. Otherwise as 1505. (Used only by the damage and vehicle-damage handlers.) |
| 1504 stare | If the ped is within **8 m** (squared distance ≤ 64) of the leader: every member gets "stare at ped" (257) for a duration *T* + ⌊rand01 × 2*V*⌋ − *V* ms (each member its own draw). Hate/dislike: *T* = 99 999 999, *V* = 0. Sexy ped: *T* = random 3000–4999, *V* = 1000. |
| 1505 flee | If the ped is within 8 m of the leader: every member gets "smart flee from entity" (911) away from the ped, safe distance **60 m**, for **10 000 ms**. One `rand()` is drawn and discarded per member **(original behaviour)**. |
| 1506 drug deal | *Partner response*, deal (below). |
| 1507 greet | *Partner response*, greet (below). |
| 1508 hassle (some) | Each follower draws ⌊100 × rand01⌋; above **75** it gets "gang hassle ped" (1212) against the ped, mode 0, 8000–12000 ms. The draw happens for empty slots too. |
| 1509, 1517 hassle | If the ped is within **12 m** (squared ≤ 144) of the leader: if the ped is in an automobile (vehicle subtype 0): for 1509 every member gets "gang hassle vehicle" (1205) on that vehicle while it has a free seat (parameters −1, 0, 0.25, 0.65); for 1517 nothing. Otherwise every member gets "gang hassle ped" (1212), mode **1** for 1509 / **2** for 1517, 12000–20000 ms. |
| 1510 each alone | A copy of the event is made; each **living** member computes its **own** response to it with its personal (pre-group) decision maker, and the resulting task is put in its event response entry. |
| 1511 leave vehicles | (event 7 handler and event 55) *Leave vehicles* (below). |
| 1512 / 1513 | See *Leader entered a car*. |
| 1514 | Player command (the response to commands; any response other than "none" lets them through). |
| 1515 signal | Every member that is not a player gets "signal at ped" (1210) at the ped. |
| 1516 drive-by | A "kill threats from a vehicle" allocator (see *Task allocators*). |

**May fight** **[V]**: the group may fight ped *X* when its mission flag is set, or *X*'s current
weapon is a melee weapon (fire type melee, the fist included), or at least one member holds a
non-melee weapon. An unarmed gang therefore flees from a ped with a gun.

#### The threat handlers **[V]** (switch) / **[D]** (the respect test of event 7)

They take the source ped of the inner event (no ped: nothing) and switch on the response:

- shot fired (15), gun aimed at (31): 1502 attack, 1505 flee, 1510 each alone.
- gun aimed at (31) first: if the group's mission flag is clear, the aiming ped is a player, and the
  leader holds a **non-melee** weapon and is not friendly with the player, the response is
  **changed to 1502** before the switch.
- dragged out of car (7): 1502 attack — but if the car-jacker is a player whom the deciding ped
  respects and the mission flag is clear, flee instead; 1505 flee; 1510 each alone; 1511 leave
  vehicles.
- damage (9): the same change to 1502 as for 31 is written into the event, **but the switch uses the
  response read before the change (original behaviour)**; then 1502 attack, 1503 kill on foot,
  1505 flee, 1510 each alone. The fight responses pass "strong" to the allocator.
- vehicle damage (41, 73): 1502 attack, 1503 kill on foot, 1505 flee, 1510 each alone, 1516
  drive-by.

#### Hate/dislike, seen cop, like/respect, sexy ped **[V]** (switch) / **[D]** (details)

- **Hate/dislike** (36, 37), about a ped that is not a member: 1502 attack, 1504 stare (forever),
  1505 flee, 1509 hassle, 1510 each alone, 1516 drive-by, 1517 hassle (mode 2).
- **Seen cop** (72): 1502 attack, 1505 flee, 1515 signal at the cop.
- **Like/respect** (38, 39): ignored for the player's group, when the other ped is in the player's
  group, is the group's last partner ped or is a member; then 1506 deal, 1507 greet.
- **Sexy ped** (20): ignored when the other ped is a member, for the player's group, or when the
  other ped is in the player's group; then 1504 stare (3–5 s ± 1 s), 1508 hassle (some).

**Partner responses** (deal 1506, greet 1507) **[D]**: only when the other ped *O* has "wander gang" (912) among its active tasks (so *O* walks
with a gang of its own), the leader's
move state is "still", and *O*'s ped type is not a player (0, 1). The follower nearest to *O* (squared
3D distance; followers only) is chosen; nothing happens unless that squared distance is between **16
and 100** (4–10 m). The chosen follower gets "partner deal" (1202) or "partner greet" (1203; greeting
kind = random 0–5) with *O*, labelled `CompDoDealResp` / `CompGreetResp`; *O* gets an event telling it
to take the matching partner task with that follower (partner type 0 for a deal, greeting + 1 for a
greet); every other member (leader included) looks at the chosen follower for a random 3000–5999 ms;
and *O* becomes the group's last partner ped.

#### Leave vehicles **[V]**

For follower slots 0–6 in order, with a per-slot delay *d* = 0, 500, …, 3000 ms:

- **Event 55** (leader exited car as driver): the vehicle is the follower's own if it sits in the
  leader's vehicle, else the vehicle of its active "enter car as passenger and wait" (718) task, else
  of its active "enter car" task (700). No vehicle: skip. Then:
  - a vehicle of handling class bike or BMX: "leave car as passenger and wait" (730); if the vehicle
    has a fire effect that is **playing**, a sequence of that and "smart flee" from the vehicle
    (15 m) instead;
  - other vehicles with a fire effect that is playing: a sequence of "leave car" (704) with delay
    *d* + 500 + random −250…249, then smart flee from the vehicle (15 m);
  - otherwise "leave car" (704) with delay *d* + 250 + ⌊rand01 × 500⌋.
  The leader is not checked for existence here: with no leader the original crashes
  **(original bug; an engine should skip the "same vehicle as the leader" test)**.
- **Event 57** (leader quit entering): a follower in a vehicle leaves its own vehicle with delay *d*;
  otherwise the vehicle of its enter-as-passenger-and-wait (718) or enter-car (700) task: leave car
  with delay *d* + 250 + ⌊rand01 × 500⌋.

#### Leader entered a car **[V]**

Event 54 carries the vehicle. Nothing happens without a leader or vehicle. The followers are ordered:
first those made by a script (mission peds), then the others, each part in slot order. Seats *N* =
the vehicle's maximum passengers. For each ordered follower *F*, with *previous* = the leader at first:

- while fewer than *N* followers were seated so far:
  - *F* gets "enter car as passenger and wait" (718) for the vehicle, following *previous*. A flag
    "take the front seat" is set when the group has exactly one follower, the vehicle is not a bike
    and not of subtype 2, and the front passenger seat is empty, held by *F* itself, or held by a ped
    that is not a member and does not carry a certain ped flag **[?]** (flag meaning unknown; the
    flag's use is the task's).
  - with response **1513** and a valid script sequence index: *F* gets a sequence of that task then
    "use sequence" (275) with the group's sequence index instead;
  - otherwise, the first time only (the "already sat in the leader's car" marker, cleared when the ped
    joins a group): *F*'s **default** task becomes a sequence of "car drive" (709) in the vehicle
    followed by a copy of its old default task.
  - *previous* = *F*.
- when the seats are full: *F* gets "leave any car" (714).

Finally, if the leader is not a player and does not yet carry the marker, its default task becomes
the same "car drive, then the old default" sequence. The handler returns no allocator.

Note: the shipped files answer event 54 with 1512, so the sequence branch (1513) is reached only if
a script sets the response.

#### Leader entry/exit (77) **[V]**

For each follower on foot: a "wait until leader area codes match" task (278) is tried at once. If
the follower is already in the leader's area (the task ends at once), the follower's visibility flag
is set. Otherwise its tasks are flushed immediately and the task goes to its event response entry.

#### New member (90) **[D]**

The event's ped (the new member; must be a follower or the leader) gets a sequence: "leave any car"
(714, without delay, forced), "gang join respond" (1219), and — when the group's leader is the player
— "go to point" (900) to the player's position (move state 6, radius 3 m; see the task page).

#### Player command (71, 76) **[D]**

The command carries a kind and a target: **0 = attack** (the target ped), **2 = gather** (no target).

- gather: every follower gets "seek entity" (907) towards the commanding ped: for 50 000 ms,
  re-aiming every 1000 ms, radius 7.5 m (**[V]**).
- attack: with a target, a **player-command attack** allocator on the target, its group index (or
  −1) and its ped type.

### Task allocators

#### Default task allocators **[V]**

| Type | Name (descriptive) | Followers (slot *i*) | Leader |
|---|---|---|---|
| 0 | follow any means | "follow leader any means" (923) with offset *i* | "wander gang" (912) |
| 1 | follow limited | "follow leader in formation" (913) with offset *i*, range 10 m | "wander gang" (912) |
| 2 | stand still | "be still" (274) | "be still" (274) |
| 3 | chat | see below | see below |
| 4 | sit in leader's car | see below | see below |
| 5 | random (the gang default) | "gang follower" (1207) with slot *i*, offset *i*, range 10 m; it is told the group's follow mode | "gang leader" (1201) |

The leader's wander gang task: parameters (4, a random direction ⌊8 × rand01⌋, 5000, true, 0.5).
An allocator writes only entries whose member exists (and, when it is run for one ped, only that
ped's entry); the old task is deleted.

- **Sit in leader's car** (4): needs a leader in a vehicle. The leader gets a sequence "enter car as
  driver" (701), then "car drive" (709). The followers (slot order) while fewer than the vehicle's
  maximum passengers were handled: the *n*-th gets a sequence "enter car as passenger" (700) into
  the *n*-th passenger seat, then "car drive" (709).
- **Chat** (3): every member gets a looping sequence: "go to point and stand still" (903) to its
  current position (radius 0.5), "achieve heading" (902) to its current heading, then *n* rounds
  (*n* = member count): in each round one member chosen at random chats (simple chat task) for a
  random time 3000–5999 ms, the others "stand still" (203) for the same time.

Choosing an allocator (by type number) deletes all default tasks and runs the new allocator for all
members at once. Types outside 0–5 give no allocator **(original behaviour: a later update would
use it; do not do that)** **[V]** (the type mapping and the immediate run).

#### Event task allocators **[V]**

| Allocator | Made by | Behaviour |
|---|---|---|
| kill threats, basic | 1502 with mission flag | Every 5 s (first run at once): the event response and secondary lists are cleared. If the target is in no group: every non-player member gets a sequence "kill ped on foot" (1000) then "look about". If the target is in a group (another one): each member is paired with a target member (below) and gets "kill ped group on foot" (1015) for that group and member. |
| kill threats, random group | 1502 without mission flag | As basic, but a member holding a **melee** weapon whose target holds a **non-melee** weapon gets "seek cover until target dead" (1034) instead. Look about lasts 1000–1999 ms. |
| kill threats from a vehicle | 1516 | Every 5 s: lists cleared. If the target is doing "kill ped group on foot" against another group: members on foot attack their paired member of that group (1015); members in a vehicle that are not its driver get "gang drive-by" (1022) on their paired target. Otherwise: members in a vehicle (not drivers) do a gang drive-by on the target, members on foot "kill ped on foot" then look about (1000–1999 ms). |
| attack | (used by the player-command attack) | Re-plans every 3 s: every follower (not those that do not listen to the player, when the leader is a player) that is not already doing a kill task gets: leave the car if in one, then "kill ped on foot" (1000) or "kill ped group on foot" (1015) against the target's group. If a "force cover" switch is on, or the target holds a non-melee weapon: the followers holding a non-melee weapon are first spread over cover points within 30 m of the target (see *Formation helpers*) and get leave car (if in one), then "kill ped on foot" then look about (or "kill ped group on foot"); the second pass then covers only the remaining (melee) followers. |
| player-command attack | command 0 | As *attack*, but when a ped type is given (always, as the command passes the target's type): the follower list is filtered to followers that already run a "kill ped on foot" (1000) task (searched in their primary slots) whose target has that ped type — others drop out of this allocation; all peds of that type (up to 30) are shared out among them, each gets leave car (if in one), "kill ped on foot" (1000) on its assigned ped, then "stand still" for 999 999 ms. It ends when no member has an event response task left. |

**Pairing members to a hostile group** **[D]**: all pairs (living non-player member *a* of our group,
living member *b* of theirs) get their squared 3D distance. Eight times, the closest remaining pair
is taken and its row and column removed. Members of ours that got nothing are given the hostile
group's leader (if alive) or else its first living follower.

### Formation helpers **[D]**

A shared helper spreads up to 30 peds over up to 24 points or target peds:

- **Destinations around a ped**: points on a circle round the ped, radius by the ped count (1:
  1.25 m, 2: 1.5 m, 3: 1.75 m, 4: 2.125 m, more: 2.5 m); angle *h* − 2π*i*/*n* + π/*n* from the ped's
  heading *h* (one ped: *h* + π/2); position = ped + (sin *a*·*r*, cos *a*·*r*, 0).
- **Destinations around a car**: half the peds (rounded down) on the left side, the rest on the right,
  1.5 m outside the car's collision box, spread along its length.
- **Assignment**: the peds' positions are scaled about their centre to the spread of the points, then
  each ped in turn takes the nearest free point; the assignment with the smallest total distance is
  kept.

These two destination builders are used only by a "gather" routine that nothing calls **(dead in the
original)**: the gather command uses "seek entity" instead (above). The cover-point search and the
"peds to attack" sharing are used by the attack allocators.

### The player's group

#### Group buttons **[V]**

Only while the player is on foot. The pad buttons are "group control forward" and "group control
back" ([../core/input.md](../core/input.md)). The *target* is the ped the player targets (or the
mouse target).

**Forward** (also "follow me" / recruit):

- While held: a counter adds ⌊*timestep* ÷ 50 × 1000⌋ (truncated) each frame. The group is
  **disbanded** in the frame the counter is **exactly 1200**. **(original bug)** The counter grows in
  whole steps of the frame time, so it often jumps over 1200 and the hold never disbands (at 30 fps:
  33 per frame).
- On release with 0 < counter < 1200 (a tap):
  - if the target is a ped of type `GANG2` (8), or a recruit-anyone cheat is on (cheats 76, 77, 78):
    **recruit** the target, unless recruiting is blocked by the player flag *no recruit* **[?]**
    (set by scripts);
  - else, unless the player flag *never follow* is set, and when the group has followers: **follow
    me**: follow mode on, default allocator type 5 (random); a "gather" command is sent if the group
    decision for a player attack command (71) gives a response; the player says a line chosen by the
    follower count (one or more) and the distance of the farthest follower (< 3 m, < 10 m, else).
  - the counter is reset.

Then, if *no recruit* is set, the rest is skipped.

**Back** ("wait here" / recruit):

- While held: a counter adds the real frame time in ms; when it is **≥ 1200** the group is disbanded
  (each frame while held).
- On a tap: if the target is a `GANG2` ped: recruit it (no cheat test here); else, unless the player
  flag *always follow* is set, and with followers: **wait here**: follow mode off, default allocator
  type 5; the player says a line by follower count.

**Disband**: the player says a line by follower count; all followers not made by a script leave.

Every 32 frames (frame counter & 31 = 6) every ped of type `GANG2` hates cops while the player's
wanted level is above 0, and stops hating them otherwise (see the acquaintance system on
[events.md](events.md)).

#### Recruiting **[V]**

Recruiting ped *R*:

1. If *R* carries the "cannot recruit" ped flag **[?]**: the player says a refusal line; stop.
2. If *R* is doing "kill ped on foot" (1000): stop. If *R* is not `GANG2` and no recruit-anyone cheat
   is on: stop. If *R* already is in the player's group: stop.
3. The player's mood is set and he says a "join me" line.
4. **Group size limit** *L*: from the respect stat (float stat 64, a weighted sum of other stats):

   | Respect | < 10 | < 60 | < 160 | < 330 | < 540 | < 800 | ≥ 800 |
   |---|---|---|---|---|---|---|---|
   | *L* | 0 | 2 | 3 | 4 | 5 | 6 | 7 |

   *L* = min(*L*, the script limit to gang size). If stat 181 equals 1.0 or 2.0, *L* = 0 **[?]**
   (stat 181's meaning).
5. Without a recruit-anyone cheat: refuse when followers ≥ *L*. With one: accept while followers < 7,
   else refuse when followers ≥ *L*.
6. **Refusal**: *R* says a refusal line and gets the event "don't join player group" (94); stop.
7. **Acceptance**: *R* leaves its old group; *R* gets a script-command event that puts "be in group"
   (243, the player's group) in its primary script slot; *R* is added as follower; the player's group
   is updated at once (membership and intelligence); *R* gets a weapon if it has none and the cheat
   says so (cheat 77: weapon 30, cheat 78: weapon 35, otherwise weapon 22 — only when *R* is unarmed
   and has the default pending weapon **[V]**); the group gets the group event "new gang member" (90)
   from the player; *R*'s "left the player's group" marker is cleared; stat 238 + 1 and a stat display;
   a radar blip (`CODEPLR`, gang colour 1, scale 2, friendly) is put on *R*; the separation range of
   the player's group becomes **120 m**; *R* says an acceptance line.

#### Attack command **[V]**

Triggered from the player's weapon handling (the "group attack" input while targeting:
[peds/player.md](../peds/player.md)). Needs at least one follower and follow mode on. The event
response and secondary list tasks are deleted. The target is the targeted entity (or mouse target):
a ped is used directly; a breakable glass or a targetable object stops the command; otherwise the
ped nearest to the camera's view line is picked (below). With a target, the group gets the group
event "player command: attack" (71) from the player; if the group accepted it and the target is
not `GANG2`, the player says a line (one line for gang types 7–16, another for the rest).

**Picking a ped for the attack command** **[V]**: over all peds that are alive, not players, not in
the player's group and not `GANG2`: score = 2D distance from the ped to the **segment** from the player
to a point 100 m along the camera's forward direction (clamped at both ends); if the ped is more than 20 m from
the player (2D) add 0.2 × (distance − 20); for gang peds (types 7–16) the score becomes
max(0, score × 0.5 − 2). The lowest score below 99 999.9 wins.

#### The player taking damage **[D]**

When the player gets a damage event from a source entity and the group has a follower and follow
mode on, the player's group gets a group event with a copy of the damage event (the response then
follows *Threat handlers*).

### Where group events come from **[D]**

- **A member's own event**: when a ped in a group gets an event whose decision (with the ped's
  decision maker) includes the response type **1200 "inform group"**, a copy of the event (response
  unset) is queued for its group (8 queue entries; an entry per ped and event type at most). Hate and
  dislike events (36, 37) get the group's response at once; if the ped is not in the player's group,
  was not made by a script, the other ped is in a vehicle and the group would respond, the delivery
  is **delayed 5000 ms**; otherwise 0. When due, the event is delivered to the ped's group (if still
  active) as a group event from that ped. ([events.md](events.md) owns the per-ped side.)
- **Leader car events** from the enter/exit-car tasks: leader entered car as driver (54) when the
  leader gets in as driver; leader exited car as driver (55) when the leader is dragged out or
  knocked off a bike; leader quit entering car (57) when the leader gives up entering.
- **Leader entry/exit** (77) when the leader uses an interior entrance.
- **Lean on vehicle** (92) from the gang leader task (duration 10–25 s).
- **Gun aimed at** (31) when the player aims at a member of a group the player is not in.
- **Danger** (75) from an aircraft near a group's peds (radius 200 m).
- **Player commands** (71, 76), **new gang member** (90), **damage to the player** (9): above.

### How membership changes a member's own responses **[V]**

- Joining a group (as follower or leader, not a player) switches the ped to decision maker **slot 0**
  (`GangMbr.ped`): if the ped's maker was not slot 0, it is remembered as the ped's *own* maker. If
  it already was slot 0, the remembered maker becomes 0. Leaving the group restores the remembered
  maker (only if the current one is still slot 0).
- Response 1510 ("each alone") makes each member decide with its **remembered own** maker.
- The be-in-group task makes the member's group task its main task (above); per-ped events still
  interrupt it through the normal event slots ([events.md](events.md)).

## Interactions

- [tasks.md](tasks.md): task framework; the catalogue pages describe the tasks named here
  (be in group 243 and the follow tasks on [tasks-movement.md](tasks-movement.md) /
  [tasks-misc.md](tasks-misc.md), kill tasks on [tasks-combat.md](tasks-combat.md), car tasks on
  [tasks-vehicle.md](tasks-vehicle.md), partner, hassle, stare, chat tasks on
  [tasks-ped-interaction.md](tasks-ped-interaction.md)).
- [events.md](events.md): per-ped events, the decision of one ped, "inform group" (1200).
- [../formats/ped-config.md](../formats/ped-config.md): decision files and slots, ped types.
- [../world/world.md](../world/world.md): when groups are updated and when queued group events are
  delivered.
- [../peds/player.md](../peds/player.md): the player's targeting and controls.
- [../core/random.md](../core/random.md): `rand()` use.
- Scripts create groups, set leaders and members, the default allocator, the group decision maker,
  the separation range, and hide/show the player's group (script commands, phase 4).

## Fidelity notes

- Group events are compared and copied as **copies**: a task in a list is a template; members run
  copies. An entry that already holds a task of the same type is **not** replaced, so a new response
  of the same task type keeps the old parameters (for example a new flee target).
- The damage handler changes the response to "attack" but acts on the old response in that call.
- The forward-button hold uses an exact-equality test on a counter of truncated frame times: holding
  "forward" usually never disbands. Holding "back" does.
- The mission decision-maker switch overwrites the decision maker index of every non-mission group
  each frame during a mission, even one a script set.
- A pending group event that loses to the current one is deleted, except that a same-type event that
  may interrupt itself is re-added at the end of the update.
- Member loops include the leader as the eighth entry; follower-only loops (offsets, leave vehicles,
  chat order) do not. The leave-vehicles delays use the slot number, also for empty slots.
- The "hassle some" response draws a random number for every follower slot, also empty ones; the flee
  response draws and discards one per member. Keep these draws for an identical random sequence.

## Open questions

- Which script commands call the group teleport, the hide/show functions, the follow-always /
  follow-never flags and the sequence index (phase 4, script pages).
- What reads the "left the player's group" marker; the meaning of the "cannot recruit" ped flag and of
  stat 181 (recruiting is refused when it is 1 or 2).
- The "does not listen to the player" ped flag: which code sets it.
- The player-command attack keeps only followers that already attack a ped of the target's type; how
  followers get that first kill task (probably from their own event responses) is not traced.
- The damage event's group test when the source ped does task 1027.
- The secondary list: no group response writes it in the code read for this page.
