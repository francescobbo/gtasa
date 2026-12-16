# Events, scanners, decision makers and relationships

## Purpose

Events are how the world gets a ped's attention: a gunshot, a bump, a car about to run it over,
a hated gang member in sight, a script order. Each ped collects events in a small list, picks the
most important one each frame and, if it beats what the ped is already reacting to, turns it into
**response tasks** for the task slots ([tasks.md](tasks.md)). For most events the choice of
response is not hard-wired: a **decision maker** table (loaded from `DATA\DECISION\`) gives
weighted candidate responses, and the ped's **relationship** to the event's source (friend,
threat, player, other) picks the weight column. This page describes how events are raised,
delivered, filtered, prioritised and answered, the scanners that look for them, the decision
makers and the relationships.

## Concepts

- **Event**: a small record with a **type** (a number; the table below), a **priority** (fixed
  per type, with three exceptions), an **age** (handler passes since it was added), a
  **lifetime** (0 for every type), a "**never expires**" flag, and type-specific data (a source
  entity, a position, a damage record …).
- **Editable event**: most event types carry a **response number** that is decided when the event
  reaches a ped (normally by the ped's decision maker). 200 means "no response". Editable events
  also carry a facial expression (−1 = none) and an "**inform others**" flag (set on original
  events, cleared on copies passed on to other peds, so that copies are not passed on again).
- **Response number**: a task type number ([tasks.md](tasks.md), appendix) or one of: 200 no
  response, 300 look at the source, 1200 inform the group, 1700 inform respected friends. The
  event's response code turns the number into an actual task with parameters.
- **Temporary event**: an event type whose response goes into the "temporary event response"
  primary slot (1) and does not replace the record of the current non-temporary response. The
  temporary types are **1, 2, 3, 4, 5, 6, 12, 13, 33, 44, 46, 56, 59, 60, 67, 74, 93**
  (collisions, potential collisions, in air, escalator, …).
- **Event list**: per ped, at most **16** events. Also one per ped group (see
  [groups.md](groups.md)) and one **global event list** (16) for events that concern everyone
  nearby (gunshots, sounds, explosions …).
- **Event history**: per ped, the event currently being responded to (**current**), a
  **temporary** event being responded to, and a **stored** event (a current event pushed aside by a
  temporary one), plus the **remembered task** (the response task that was active when the handler
  last deferred an event).
- **Source kind**: how the deciding ped relates to the event's source: 3 threat, 2 friend,
  1 player, 0 other (*Relationships*).
- **Relationship**: per ped, five bit masks over the 32 ped types: respect (0), like (1),
  neutral (2, never filled by the data file), dislike (3), hate (4). File side:
  [../formats/ped-config.md](../formats/ped-config.md) (`PED.DAT`).

## Data

### Event types **[V]**

Priorities are read from the exe. "Temporary" as defined above. "Same type interrupts": whether a
new event of the same type may interrupt the response to this one (see step 7 of *Event
handling*); for all other types a new event of the type being responded to is discarded.

| Type | Event | Priority | Temporary | Same type interrupts |
|---|---|---|---|---|
| 1 | vehicle collision | 58 | yes |  |
| 2 | ped collision with ped | 60 | yes |  |
| 3 | ped collision with player | 60 | yes |  |
| 4 | player collision with ped | 60 | yes |  |
| 5 | object collision | 57 | yes |  |
| 6 | building collision | 59 | yes | yes |
| 7 | dragged out car | 40 |  |  |
| 8 | knock off bike | 70 |  |  |
| 9 | damage | 65 |  | yes |
| 10 | death | 73 |  |  |
| 11 | dead ped | 15 |  |  |
| 12 | potential get run over | 51 | yes |  |
| 13 | potential walk into ped | 28 | yes |  |
| 14 | vehicle hit and run | 14 |  |  |
| 15 | gun shot | 35 |  | yes |
| 16 | cop car being stolen | 38 |  |  |
| 17 | ped entered my vehicle | 39 |  |  |
| 18 | revived | 74 |  |  |
| 19 | chat partner | 5 |  |  |
| 20 | sexy ped | 4 |  |  |
| 21 | sexy vehicle | 3 |  |  |
| 25 | ped to chase | 1 |  |  |
| 26 | ped to flee | 2 |  |  |
| 27 | attractor | 0 |  |  |
| 28 | vehicle to steal | 7 |  |  |
| 30 | vehicle threat | 19 |  |  |
| 31 | gun aimed at | 50 |  |  |
| 32 | script command | varies (53/71/75) |  |  |
| 33 | in air | 61 | yes |  |
| 35 | vehicle died | 72 |  |  |
| 36 | acquaintance ped hate | 26 |  | yes |
| 37 | acquaintance ped dislike | 24 |  | yes |
| 38 | acquaintance ped like | 22 |  | yes |
| 39 | acquaintance ped respect | 23 |  | yes |
| 41 | vehicle damage weapon | 49 |  |  |
| 42 | special | 52 |  |  |
| 43 | got knocked over by car | 37 |  |  |
| 44 | potential walk into object | 27 | yes |  |
| 45 | car upside down | 18 |  |  |
| 46 | potential walk into fire | 31 | yes |  |
| 47 | group event | 41 |  |  |
| 48 | scripted attractor | 0 |  |  |
| 49 | gun shot whizzed by | 36 |  | yes |
| 50 | low anger at player | 33 |  |  |
| 51 | high anger at player | 34 |  |  |
| 52 | health really low | 69 |  |  |
| 53 | health low | 68 |  |  |
| 54 | leader entered car as driver | 46 |  | yes |
| 55 | leader exited car as driver | 47 |  |  |
| 56 | potential walk into vehicle | 29 | yes |  |
| 57 | leader quit entering car as driver | 48 |  |  |
| 58 | on fire | 66 |  |  |
| 59 | fire nearby | 17 | yes |  |
| 62 | sound quiet | 8 |  | yes |
| 63 | acquaintance ped hate badly lit | 25 |  | yes |
| 64 | hit by water cannon | 64 |  |  |
| 65 | seen panicked ped | 13 |  |  |
| 66 | in water | 62 |  |  |
| 67 | area codes | 55 | yes |  |
| 70 | create partner task | 6 |  |  |
| 71 | player command to group attack | 44 |  |  |
| 72 | seen cop | 21 |  | yes |
| 73 | vehicle damage collision | 49 |  |  |
| 74 | escalator | 56 | yes |  |
| 75 | danger | 20 |  |  |
| 76 | player command to group gather | 45 |  |  |
| 77 | leader entry exit | 55 |  | yes |
| 79 | vehicle on fire | 54 |  |  |
| 81 | interior use info | 9 |  |  |
| 89 | pass object | 11 |  |  |
| 90 | new gang member | 42 |  |  |
| 92 | lean on vehicle | 12 |  |  |
| 93 | stuck in air | 63 or 75 (see below) | yes | yes |
| 94 | dont join player group | 43 |  |  |

Stuck in air (93): priority 75 when the ped's event list holds more than one event and the ped is not
already responding to a stuck-in-air event; otherwise 63 **[V]**. Script command (32): see
[tasks.md](tasks.md) *Script tasks*.

Types 0, 22–24, 29, 34, 40, 60, 61, 68, 69, 78, 80, 82–88, 91 and 95 have no event of their own in
the engine; see *Per-event rules* for what is known about them. The decision-maker event list
(`PedEvent.txt`, [../formats/ped-config.md](../formats/ped-config.md)) names 61 "sound loud"; no
event of that type is ever raised **[D]**.

The event store holds **200** events in total ([../core/pools.md](../core/pools.md)).

### Per-ped state

| State | Content |
|---|---|
| Event list | ≤ 16 events, in insertion order. |
| History | current event, temporary event, stored event, remembered task (copies of events, owned by the history). |
| Response outputs | five tasks the response code fills: physical response, event response, attack, say, partial animation. |
| Decision maker index | −2, −1, or 0..19; and a saved "in group" index (*Decision makers*). |
| Relationships | 5 masks, copied from the ped type's masks when the ped is created; scripts may change them per ped. |
| Hearing range, seeing range | 15 m each; 40 m for ped types 7..16 (gangs). |
| Inform count, inform radius | 3 peds, 15 m (15 peds and 5 m while the decision maker is 7, *Decision makers*). |
| Last event for scripts | type and priority of the strongest event added since the script last read it. |
| Scanners | 16 nearest vehicles, 16 nearest peds (+ the nearest of each), the sub-scanner timers below. |
| Mental state | health byte, vehicle health byte, anger (0..255), their last values, an anger timer. |

## Behaviour

### Adding an event to a ped's list **[V]**

Adding event E (with a "never expires" flag) to ped P's list:

1. If E is editable:
   1. Three **pseudo-response checks**: for each of 1200, 1700 and 300, the decision maker is asked
      whether that response is a candidate for E (*Making a decision*, with that number as the
      preferred response). A candidate is always chosen, without a random draw; when it is not a
      candidate but other candidates exist, one random draw is made and wasted.
   2. If E's response number is still 200, the **response is decided**: the decision maker picks
      among the candidates, excluding 1700, 1200 and 300 (one random draw when there are
      candidates). The facial expression is set to −1.
   3. If the response is 200 (no response), E will be rejected — except a damage event (9) with
      the "inform others" flag, which is kept anyway (its response is computed later from the damage).
2. If P is not affected by E (a per-type test: range, alive, same group …; *Per-event rules*),
   E is rejected. Nothing else happens.
3. If E is editable, the side effects run (even if E is going to be rejected in step 5):
   - 1200 was a candidate → **inform group** (*Passing events on*).
   - 1700 was a candidate → **inform respected friends**, except for a damage event marked
     "stealth".
   - 300 was a candidate → P **looks at** E's source for 2000 ms (at the head if the source is a ped).
   - Always: **inform vehicle occupants**.
4. P's "last event for scripts" is updated: script-command events are ignored; otherwise E
   replaces the record if the record is empty or E's priority is higher.
5. If E was rejected in step 1.3: done.
6. If the list holds fewer than 16 events, a copy of E is appended with the "never expires" flag;
   a criminal event reports its crime to the wanted system ([wanted.md](wanted.md)). A full
   list drops E silently.

An event added to a group or to the global list skips steps 1–5 (those lists have no ped).

### Lifetime **[V]**

Every event type's lifetime is 0. An event is **valid** while its "never expires" flag is set or
its age ≤ 0 (the script-command event instead stays valid while the ped is alive; three interior /
lean / pass-object events have their own tests, *Per-event rules*). Ages grow by 1 at each handler
pass (step 3 below), and invalid events are deleted at the end of the pass. In practice:

- An event added before the ped's handler runs gets exactly one chance: it is either responded
  to, or **deferred** (its age is put back, step 8), or dropped at the end of that pass.
- An event added after the handler ran this frame survives until the next frame's pass.
- "Never expires" events (used for being dragged out of a car and a few script and car-entry
  cases) wait until they are responded to.

### Event handling (once per frame, per ped) **[V]**

The handler runs in the ped's intelligence main step, after the scanners and before the tasks
([tasks.md](tasks.md) *Per-frame order*). "Active response" = the task in primary slot 0, else
1, else 2.

1. If there is a stored event and no temporary event, the stored event becomes the current event
   (this is how a non-temporary response resumes after a temporary one).
2. Note the active response A, whether slot 1 is filled, and whether slot 0 or 2 is filled.
3. Take the **highest-priority event** E of the list that affects the ped: the highest priority
   wins; among equal priorities the **later** event in the list wins, except script-command events,
   where the earlier wins. Then **every event's age grows by 1**.
4. The remembered task is kept only if it is A (cleared if A is empty or different).
5. If slot 1 is empty, the temporary event is deleted (and, if slots 0 and 2 are empty too, the
   remembered task is cleared). If slots 0 and 2 are both empty, the current event is deleted.
6. If there is no E: if there is no A, the remembered task and the temporary and current events
   are cleared. End of the pass (invalid events are *not* removed on this path).
7. A damage event (9) clears the ped's "static" physics state.
   If the history holds a temporary (else current) event whose type does not allow interruption by
   the same type, and E has that type: E is deleted from the list, invalid events are removed, the
   list is compacted; if there is no A, the remembered task is cleared and the history's current
   and temporary events are deleted. End of the pass.
8. If E **takes priority** over the recorded events (below):
   1. The task of the first non-empty primary slot (0..4) is asked to abort **urgently**, passing
      E. If there is no such task or it agrees, every primary slot's root task gets the *stop
      timer* call with E.
   2. If there is no A:
      - with no remembered task: if the task refused, E's age is put back by 1 (E survives to the
        next frame) and nothing else happens; otherwise E is answered (below);
      - with a remembered task: E is answered even if the task refused; the remembered task is
        cleared.
   3. If there is an A: if the task agreed, E is answered and the remembered task is cleared;
      if it refused, E's age is put back by 1, the task is asked to abort **leisurely** with E, and
      A becomes the remembered task.
   4. *Answering* E: the response code for E's type fills the five response outputs (*Per-event
      rules*); if it produced an event-response task, the history **records** E (below); the
      response is **started** (below); E is deleted from the list.
9. Invalid events are deleted and the list compacted.

**Takes priority over** (default rule): E's priority ≥ the other event's priority. Some types
override it (*Per-event rules*).

**Takes priority over the recorded events:**

1. With a current event: E takes priority over it.
2. Else, with no temporary event: yes.
3. Else, if E is a temporary type: E takes priority over the temporary event.
4. Else E must take priority over the temporary event and, if there is a stored event, over that
   one too.

**Recording** a response to E (script-command events are never recorded):

- E non-temporary: current := copy of E; the stored and temporary events are deleted.
- E temporary: if there is a current event, it moves to "stored" (with the time and a duration of
  2000 ms, which nothing reads); temporary := copy of E.

**Starting** a response:

1. Physical-response task → primary slot 0.
2. Event-response task → if E is a temporary type, slot 1; otherwise slot 1 is emptied and the task
   goes to slot 2. (A temporary response therefore runs on top of a non-temporary one, which
   resumes when it ends.)
3. Attack task → the task in secondary slot 0 (if any) is asked to abort urgently, then the new
   task replaces it.
4. Say task → secondary slot 2. Partial-animation task → secondary slot 4.
5. If E is editable, has a facial expression (not −1), and secondary slot 3 holds the facial task:
   the facial task is asked to show that expression for 10000 ms.

Tasks put into slots this way replace the previous slot task without an abort request
([tasks.md](tasks.md)).

### Making a decision **[V]**

A decision (one per event type and decision maker; the file layout is in
[../formats/ped-config.md](../formats/ped-config.md)) has 6 response slots, each with a response
number, 4 weights (bytes 0–255, by source kind) and 2 allowed flags (on foot, in a vehicle).
Deciding for source kind *k*, "in a vehicle" *v*, excluded numbers X, preferred number *p*:

1. Candidates: the slots, in order, whose weight for *k* is not 0, whose number is not −1 and not in
   X, and whose allowed flag for *v* is set.
2. No candidate: the result is 200 (no response), no random draw.
3. Otherwise build a 6-entry table: the candidates in order, then entries of number 200 with
   weight 0. Running sums of the weights, each sum rounded to a float; each sum is then multiplied
   by 1/total (the reciprocal computed once).
4. If *p* is given and is one of the 6 numbers, it is the result, without a random draw.
5. Otherwise draw u = rand() / 32767.0 (the *inclusive unit float* of
   [../core/random.md](../core/random.md)) and take the first entry whose normalised sum is ≥ u. If
   none is (possible only when u = 1.0 and the last normalised sum rounds below 1), the result is 200.

So the probability of a candidate is its weight divided by the sum of the candidates' weights.
Weights are bytes: file values above 255 wrap ([../formats/ped-config.md](../formats/ped-config.md)).

### Decision makers **[V]**

- **Ped decision maker selection**: the ped's index *d* (or its "in group" index when the caller
  asks for it): *d* = −2 → built-in default 2 (`m_plyr.ped`, players); *d* = −1 → built-in default
  1 (`m_norm.ped`) if the ped was created by a script, else built-in default 0 (`RANDOM.ped`);
  0..19 → that slot's table. A new ped's index is −1.
- **Changing a ped's index** (scripts, tasks, groups): if the ped's index is 0 (`GangMbr.ped`, the
  group-member maker), the new value goes into the saved "in group" index and the index stays 0.
  Else, setting 0 saves the old index as the "in group" index and sets 0; setting another value just
  sets it. Restoring (when a ped leaves a group): an index of 0 is replaced by the saved one.
  Whenever the index ends up 7 (`Indoors.ped`), the inform count becomes 15 and the inform radius
  5 m (they are not restored when the index changes again).
- **Group decision maker selection**: the group's index; −1 → built-in default 4 (`MISSION.grp`)
  if the group is marked as a mission group, else default 3 (`RANDOM.grp`).
- Slot allocation and the built-in tables are on [../formats/ped-config.md](../formats/ped-config.md).
  Removing a ped decision maker sets every ped using it back to its ped stat's default maker;
  removing a group decision maker sets every active group using it to −1.
- **Group response for an event** (used when an event is passed to a group): the deciding member
  is the leader unless the leader is a player, else the first of up to 7 members found; the source
  kind is that member's; excluded 1200, 1700 and 300. With no deciding member the response is
  200. If the result is 200 and the leader is a player, the decision is made again with the leader
  as the deciding ped. **[D]**

### Relationships and source kinds **[V]**

- A ped is **friendly with** Q if Q has the same ped type, or Q's type is in the ped's respect or
  like mask.
- A ped is **threatened by** Q if Q's type is in its dislike or hate mask.
- **Respects** Q: Q's type is in the respect mask.
- **Source kind** of an event for ped P: if the source is not a ped, 0; else 3 if P is threatened
  by it; else 2 if P is friendly with it; else 1 if it is a player; else 0. So a hated player is a
  threat (3), not "player" (1).

Relationships change behaviour in four ways: the source kind picks the decision weight column; the
acquaintance scanner raises hate / dislike / like / respect / seen-cop events (*Scanners*);
"inform respected friends" passes events to respected peds; and many response codes test them
directly (*Per-event rules*).

### Passing events on **[V]**

**Inform vehicle occupants** (every editable event added to a ped in a vehicle, if the event type
allows it and the "inform others" flag is set): a copy with response 200 and the flag cleared is
added to the event list of the vehicle's driver and of every passenger, except the ped itself.
Each occupant then decides its own response.

**Inform respected friends** (when 1700 is a candidate; needs the "inform others" flag and an
inform count > 0): goes through the ped's 16 scanned peds, nearest first, until *count* copies are
queued:

- A cop (ped type 6) informs only other cops, and only while the player's wanted level is 0.
- Any other ped informs peds whose type it respects; a player informs peds that respect the
  player's type.
- The other ped must be within the inform radius (3D).
- The copy (response 200, flag cleared) goes into the **delayed-event queue** (below).

**Delayed-event queue** ("inform friends"): 8 entries of (ped, event, time). A copy is refused if
an entry for the same ped already holds an event of the same type, or no entry is free. Otherwise
time = now + 300 + truncate(u × 500) ms, with u the *exclusive* unit float
([../core/random.md](../core/random.md)), i.e. 300–799 ms. **[D]**

**Inform group** (when 1200 is a candidate and the ped is in a group): a copy (response 200, flag
cleared) goes into the **delayed group-event queue**: 8 entries of (ped, group, event, time),
refused like the queue above. For acquaintance hate/dislike events (36, 37) the group's response
is decided first (*Decision makers*) and the delay is 5000 ms if the ped is not in the player's
group, was not created by a script, the hated ped is in a vehicle, and the group response is not
200; all other delays are 0.

Both queues are processed in the world update ([../world/world.md](../world/world.md) step 3): an
entry whose time is **earlier than now** is delivered — to the ped's own event list (normal adding
rules), or, for the group queue, wrapped in a "group event" (47) for the ped's group if the group is
still active ([groups.md](groups.md)). An entry whose ped has been deleted just drops its event.

### Global events **[V]**

Events that concern everybody near a place (gunshots, quiet sounds, a dead ped, a vehicle on fire,
a stolen cop car, a hit and run, area codes, seen panicked ped …) go into the **global event
list** (16; extra ones are dropped). At the start of the world update
([../world/world.md](../world/world.md) steps 1–4) every ped in the moving-entity list gets each
global event through *Adding an event* (each type's "affects ped" test applies the range, see
*Per-event rules*), every active ped group gets a copy, and the global list is emptied.

### Sound levels **[V]**

Sound events have a level in dB at their source (gunshot 160, silenced 0; quiet sound: the value
given by the raiser). The level heard at a point at distance *d* from the sound's position (or its
source entity), with *d* at least 1 m (1000 m if there is neither): level − 10·log10(*d*²) −
*d*/100. Scripts can query the total heard at a point (the levels of all global events from one
source, or all, combined).

### Scanners

**Order.** In the main step: the vehicle scanner, the ped scanner (alive peds only), then the
event scanner ([tasks.md](tasks.md) *Per-frame order*). The collision event scanner and the stuck
checker run in the earlier first step.

**Entity scanners (vehicles, peds)** **[D]**: each scanner works on every 17th call (a counter
0..16; a new ped scans on its first frame). It empties its list and collects, from the world sectors
around the ped (the square of half-size *r*), the **16 nearest** entities whose 3D distance is
less than *r* = max(seeing range, hearing range), nearest first; the nearest is also kept as "the
closest". The ped scanner skips peds in the "dead" state unless the scanning ped is the player. A
dead ped's vehicle scanner does not scan; a ped in a vehicle scans only if created by a script, and
in any case its closest vehicle becomes its own vehicle. (Sector grid: [../world/sectors.md](../world/sectors.md).)

**Event scanner start delay** **[V]**: when a ped is created, its event scanner's start time is
set to now + truncate(u × 3000) ms (u the exclusive unit float). Until then none of the event
sub-scanners below run; after it they run every frame, each with its own timer (the start time
is never moved again).

**Event sub-scanners, in order** **[D]** (timers are restartable: "every N ms" means the scan runs
when N ms have passed since the last run):

| # | Scanner | Timer | What it raises |
|---|---|---|---|
| 1 | Vehicle potential collision | 500 ms | "Potential walk into vehicle" (56) when the closest scanned vehicle lies across the line to the ped's go-to target. |
| 2 | Ped potential collision | every frame | "Potential walk into ped" (13) for the closest scanned ped in front whose 0.7 m circle the go-to line crosses. |
| 3 | Object potential collision | 500 ms | "Potential walk into object" (44) for the closest scanned object within 7.5 m on the go-to line. |
| 4 | Acquaintance | 500 ms (200 ms / 3000 ms after a hit, below) | Respect (39), like (38), seen cop (72), dislike (37), hate (36), hate badly lit (63). |
| 5 | Attractor | 1500 ms (3000 ms in some tasks) | "Attractor" (27) for the nearest usable attractor; see [tasks-misc.md](tasks-misc.md). |
| 6 | Nearby fire | 100 ms | "Fire nearby" (59) for the nearest fire within 20 m (3D) and less than 2 m above or below; also "potential walk into fire" (46) within 4 m while the ped is walking to a point (not while the active task is "walk round fire", 514). |
| 7 | Mental state | every frame | Health and anger events (below). |
| 8 | In air | every frame | "In air" (33) when the ped is not standing on something and is flagged as in the air or an in-air test says so; otherwise the in-air flag is cleared unless the ped is responding to 33. |
| 9 | On fire | every frame | A ped that is burning: "on fire" (58) if it is a player, or has no simplest active task, or that task accepts an urgent abort; otherwise a fire damage event (weapon type 37, 5 damage). |
| 10 | Sexy ped | 500 ms; 3000 ms after a hit | "Sexy ped" (20): the nearest ped of type 5 with a higher sexiness stat, not in a vehicle, within 100 m, in front and in clear line of sight. Skipped for non-script peds in a vehicle. |
| 11 | Area codes | every frame | "Area codes" (67) when a "kill ped on foot" (1000) task in primary slot 4, 3, 1 or 2 targets a ped standing on something with a different area code than this ped's ground. |
| 12 | Escalator | every frame | "Escalator" (74) while standing on one of the two escalator models. |
| 13 | Boat | every frame | A non-player ped in a boat that the player stands on: "ped entered my vehicle" (17) with response 706 (leave car and flee). |
| 14 | Dead without damage | every frame | A ped with health ≤ 0 that is still alive and has no damage event: a damage event (weapon type 54, 10 damage) is generated, then no other such event for 2000 ms — the cooldown is **one value for all peds**. |

(The ped-potential-collision scanner and the object scanner use scans made on the spot; see Open
questions for their exact geometry.)

**Mental state** **[V]** (writer-read): each scan the ped's health is truncated to an integer and
then to **one byte** (a health of 300 is seen as 44). On foot: from a last value ≥ 50 to a new
value < 10 → "health really low" (52); from ≥ 50 to < 50 → "health low" (53); from ≥ 10 to < 10 →
"health really low". In a vehicle the vehicle's health is used, truncated to a byte the same way,
but compared with 600 and 300: a byte never reaches 600 or 300, so **no health event is ever raised
in a vehicle** **(original bug)**. Anger (a byte that tasks increase, at most once per 3000 ms):
from ≤ 3 to > 6 → "high anger at player" (51); from ≤ 3 to > 3 → "low anger at player" (50); from
≤ 6 to > 6 → high anger.

**Acquaintance scanner** **[D]**: every 500 ms, if the ped may scan:

- It must be alive. A script-created ped scans only if its "scan as script ped" switch is on (on
  by default), or it is in a vehicle with the "scan in vehicle" switch on, or it runs a scripted
  task with the "scan during scripted task" switch on (both off by default).
- If the ped is currently responding to a hate event (36), it scans only if its inform count is not
  0, its decision for hate has 1700 as a candidate, and a respected ped is within the inform radius
  among its first *inform count* scanned peds.

The scan: from the 16 scanned peds it keeps those that are alive and in front of the ped (positive
dot product of the ped's forward direction with the direction to them) — or either ped is in a
vehicle — and that the ped has some relationship with (any of the five masks), or that are cops, or
that are "hostile in a special area" (below). Non-cops are kept only if the ped's decision maker
has a response to at least one acquaintance event. Then for each kept ped with a clear line of
sight, the relationships are tried from hate (4) down to respect (0) and the first one that applies
raises its event, subject to visibility in the dark (below). A raised hate stops the scan. After a
raised event the scanner timer is set to 3000 ms, or 200 ms if it was "hate, badly lit".

Events by relationship: 0 respect (39), 1 like (38), 2 neutral: only for cops → "seen cop" (72),
3 dislike (37), 4 hate: the visibility *L* decides — *L* > 0 → hate (36); *L* < 0 → "hate, badly
lit" (63) with the time and the hated ped's position; *L* = 0 → nothing. For lower relationships
any visibility > 0 is needed.

When a cheat (the one that makes peds attack the player) is active, or the player is in a "special
area" and the ped is "hostile in a special area" towards the target, the hate event is given a
fixed response instead of a decision: 1502 to the ped's group if it has one, else 1000 (kill ped on
foot) to the ped. **[D]**

"Hostile in a special area" (ped P towards Q) **[D]**: never for cops, ped types 18 and 19, players,
script-created peds and members of the player's group; if Q is the player, or Q's group leader is
the player: unless P respects the player; if both are gang members (types 7..16) of the same type:
no; otherwise yes.

**Visibility in the dark** **[V]**: for a target that is a player, with *l* its lighting level
(0..1) and *d* its distance minus 0.7 m: if *l* > 0.3 the result is 0.3. Otherwise
*a* = *l*² − (*d* / 30) × 0.09; if *a* > 0 the result is *a* (seen). Otherwise *b* = *a*² −
(*d* / 50) × 0.09; if *b* > 0 the result is −*b* (badly lit: noticed but not seen); otherwise 0
(not noticed). For any other target the result is 0.3.

**Hearing and seeing ranges** **[D]**: "in hearing range" = 3D distance < hearing range; "in
seeing range" = 3D distance < seeing range and the point is in front of the ped (positive dot
product with its forward direction). Several "affects ped" tests use them.

**Collision event scanner and stuck checker** **[?]**: they run in the first step. The collision
scanner turns the ped's last physical collision into collision events (1–6) and damage events;
the stuck checker detects a ped that cannot move and raises events or teleports it. Their exact
rules are not yet described (Open questions).

### Per-event rules

What each event type does — who raises it, its data, which peds it affects, its priority
overrides and the response for each response number — is in the appendix *Per-event rules* at the
end of this page. Rules that hold for all of them **[V]**:

- Before answering an event the handler clears all five response outputs; a response number that
  the event type's response code does not handle therefore means **no response** (the slots are
  left as they are), not "keep the old response".
- Some raisers preset the response number (for example 1000, 1105, 233, 911, 1505); the decision
  maker is then not asked.
- Some response numbers are not task types: 427, 1023, 1024, 1029, 1030, 1502 select variants
  inside the response code (see the entries).
- Types 12, 44 and 56 are editable, but their response code never reads the decision.
- Several types are only meaningful to groups (47, 54, 55, 57, 71, 76, 77, 90, 92); see
  [groups.md](groups.md).

## Interactions

- [tasks.md](tasks.md): the slots the responses go into; the ordering inside the frame.
- [task-catalogue.md](task-catalogue.md): the response tasks.
- [groups.md](groups.md): group event lists, group decisions, group events (47).
- [wanted.md](wanted.md): criminal events report crimes.
- [../formats/ped-config.md](../formats/ped-config.md): `PED.DAT` (relationships),
  `PEDSTATS.DAT` (default decision maker, sexiness), `DATA\DECISION\` (decision tables).
- [../world/world.md](../world/world.md): global events and delayed events in the world update.
- [../core/random.md](../core/random.md): the random draws (decisions, delays, start delay).
- [../weapons/damage.md](../weapons/damage.md): damage events and their response.

## Fidelity notes

- **Random draws.** Every event added to a ped with an editable response costs up to four random
  draws (three pseudo-response checks that draw only when the checked number is not a candidate but
  others are, and the response decision). Peds that are not affected still pay them, because the
  decision comes before the "affects ped" test.
- **Side effects before rejection.** Informing the group, informing respected friends, the look-at
  and informing vehicle occupants happen even when the ped itself ends up with no response.
- **One chance per event.** Events live for one handler pass unless deferred or flagged "never
  expires". A response task that refuses an urgent abort makes the new event wait, frame by frame,
  while it is asked to stop leisurely.
- **Equal priorities: the later event wins** (script commands excepted).
- **No health events in vehicles** (byte truncation) and **health above 255 wraps** in the mental
  state's view **(original bug)**.
- The "dead without damage" cooldown is shared by all peds.
- The facing test of the acquaintance scanner uses a threshold that is never set (0): "in front"
  means a positive dot product.

## Open questions

- Collision event scanner and stuck checker: exact rules (thresholds, events, teleport).
- Exact geometry of the three potential-collision scanners.
- The in-air test used by sub-scanner 8.
- Response number 1502 (hate in a special area, to a group): which group task it selects.
- The acquaintance scanner passes a list of 4 event types but reads 5; what the fifth value is
  (stack contents) and whether it matters.

## Appendix: per-event rules

### Common responses used by this group of events

These constructions recur in many responses. The task numbers are task IDs ([tasks.md](tasks.md)).
**[V]** (constants read from the exe; the functions that build them are listed in each entry).

- **Standard flee from X**: smart flee entity (911) from X, no scream, safe distance 60 m, time
  limit 1 000 000 ms, position re-check every 1000 ms, position change tolerance 1.0 m. Its move
  state is sprint unless an entry says otherwise.
- **Walking flee from X**: the standard flee with its move state set to walk.
- **Wanted criminal's flee from X**: flee any means (927) from X, scream on, safe distance 60 m, time
  limit 1 000 000 ms, the two shooting timers 4000 ms and 4000 ms, 20 m as the distance the threat must
  keep from a vehicle the ped may take, position re-check every 1000 ms, tolerance 1.0 m (parameter
  meanings: [tasks-combat.md](tasks-combat.md)).
- **Driver's flee**: car drive mission "flee scene" (726) for the ped's vehicle (cruise speed 40,
  driving style 2).
- **Kill X**: kill ped on foot (1000) with target X and no time limit (−1) unless an entry gives a
  time.
- **Kill criminal X**: kill criminal (1105) with target X; the second argument is 0 unless an entry
  says 1.
- **Dares to fight X** (a test): true if the ped is a mission ped (created by a script); otherwise
  false exactly when the ped's current weapon is a melee weapon (fire type 0) and X's current weapon
  is not. **[V]**
- **Wanted criminal facing a cop**: the ped carries the "registered as a criminal by the police"
  ped flag (set when the police add it to their criminal list) and X is a cop (ped type 6).
- **Response preset**: some raisers fill in the response number before they add the event; the
  decision maker then does not choose it (see the response computation in the framework section).

### Vehicle collision (1)
**[V]** (priority rule; affects ped and response: verified) / **[D]** (raiser). Priority 58. Editable response: no. Temporary.
- **Raised by:** the per-ped collision scan, from the ped's last recorded collision when the other
  entity is a vehicle **[D]**. Only for a ped that is not a player, that is not attached to a vehicle,
  and only when the vehicle's speed is at most 0.05 units per frame (squared speed ≤ 0.0025). A faster
  vehicle does not raise this event: the ped is treated as hit by the vehicle instead
  ([weapons/damage.md](../weapons/damage.md)).
- **Data:** the vehicle; the collision impulse ("damage intensity"); the collision normal and
  position; the collision piece; the move state of the ped's go-to task at the time (1 when it has
  none); an "evade" kind and a "side to walk round" value, both always 0 from the only raiser.
- **Affects ped:** the ped is alive, and then:
  1. If the evade kind is not 0, the event is accepted (never happens, see Data).
  2. Rejected if there is no vehicle, the ped is in a vehicle, or the vehicle is a boat (vehicle type 5).
  3. Rejected unless the ped runs into it: −(normal · ped forward) ≥ 0.35.
  4. If the ped's simplest task is a go-to-point (900 or 926) and the ped and that task's target lie
     on the **same side** of the vehicle's outline, it is rejected, unless the vehicle tows or is
     towed; then it is rejected unless the target or the ped is inside all four outline planes of the
     vehicle (at the ped's height).
  5. If the top task of the ped's first occupied primary slot (sub-tasks not examined) is "walk round car (508)": rejected when that task
     already walks round this vehicle; when this vehicle tows or is towed by that task's vehicle,
     the walk-round task is switched to this vehicle (keeping its side) and the event is **accepted**.
     If the active task is "hit ped with car (505)" for this vehicle: rejected.
  6. Otherwise accepted.
- **Priority rule:** always takes priority over the current event **[V]**.
- **Response** (event response slot) **[V]**:
  1. A ped flag (role [?]; set again in step 3) is cleared. The vehicle's current speed is computed.
  2. Evade kind 1: "evasive step (502)" away from the vehicle **(dead in the original)**.
  3. Vehicle speed > 0.05 (it sped up since the scan): "hit ped with car (505)" with the event's
     impulse. For a player standing on the ground, the impulse is first reduced by the ped's own
     forward speed into the normal × the ped's mass (not below 0); for any player it is then capped at
     20 (players never get this event, see Raised by). The ped flag of step 1 is set unless this vehicle is the entity the
     ped ignores collisions with.
  4. Otherwise, if the ped (a non-player, or a player that has a primary task) is walking to a point
     (go-to-point task):
     - standing **on** this vehicle: if the ped's current and wanted headings differ by < 0.01 rad and
       the jump test passes, "jump (211)"; else nothing;
     - else, if the event's move state is 1 (still): nothing; otherwise "walk round car (508)" round
       this vehicle with that move state (**run (6)** when the ped is in a group), toward the go-to
       target, with "going for a car door" from the ped's intelligence and side 0.
  5. Otherwise (no go-to task): a player without a [?] ped flag looks at the vehicle (IK, 1300 ms
     when the player is not moving and the vehicle has a driver, else 800 ms); in the first case the
     player's temper stat rises by 1 if below 52 and, with no weapon or a weapon of slot 1, 2 or 4,
     a "shake fist (302)" partial animation is started. A non-player (or a player with that flag)
     gets "hit ped with car (505)" if the vehicle's speed is > 0.001.
  6. If the response is "hit ped with car (505)" and the vehicle's driver is a player, the ped's anger
     at the player rises by 2.

### Ped collision with ped (2)
**[V]** (affects ped, response: verified; priority rule) / **[D]** (raiser). Priority 60. Editable response: no. Temporary.
- **Raised by:** the per-ped collision scan when the colliding entity is a ped and neither of the
  two is a player **[D]**. Both peds get the event (the other one with the normal reversed, unless it
  recorded its own collision this frame). The data carry both move states (from each ped's go-to
  task; 1 when none).
- **Data:** the other ped; impulse; collision normal and position; piece; this ped's move state; the
  other ped's move state.
- **Affects ped** **[V]**: all must hold:
  - the ped is alive, not attached to anything, and there is another ped;
  - neither ped is in a vehicle;
  - the other ped's "stuck" counter (updates without progress, [peds/ped.md](../peds/ped.md)) is
    at most 30;
  - the ped is not threatened by the other ped;
  - if this ped's move state is below walk (< 4), the other ped must be the leader of its group;
  - the ped is moving into the other: normal · ped forward ≤ −0.5;
  - not both running the same partner task ("partner deal (1202)" or else "partner greet (1203)":
    each ped's first found of the two, compared by type);
  - the top task of the ped's first occupied primary slot is not "avoid other ped while wandering (917)" avoiding this
    other ped;
  - not ("kill ped on foot (1000)" against the other ped while "fighting control (1019)" runs).
- **Priority rule** **[V]**: it takes priority over any temporary event; over other events when its
  priority (60) ≥ theirs.
- **Response** (event response slot; say slot) **[V]**. "This ped faces the other" = (other − this)
  · this forward ≥ 0. "The other faces this ped" = (other − this) · other forward ≤ 0. "Say" = a
  "say (301)" task with phrase 28 in the say slot. "Look" = an IK look-at of the other ped, bone 5,
  2000 ms (blend 500 ms, speed 0.25, priority 3). "Stats pick" = with A = this ped's and B = the
  other's *defend weakness* ([formats/ped-config.md](../formats/ped-config.md), pedstats): if A > 1.5
  and B > 1.5, B < A; else A > 1.5. "Side" = the side of this ped the other ped is on. Move states (here and in (3), (4)): 0 or 1 = still/none, 4 walk, 6 run,
  7 sprint; any other value (for example 5) matches no case.
  - **This ped is in a group:**
    1. If both peds are in the same group, the group's leader among them gets a [?] ped flag.
    2. The other ped is a player: Say only. Done.
    3. Unless one of the two move states is still (1): nothing.
    4. The other ped has no group: evasive step (below).
    5. Different groups: with chance 0.25 (uniform random < 0.25), a second random r: r < 0.33 Look;
       0.33 ≤ r < 0.66 Say; then the evasive step (7).
       Same group and the other is not its leader: nothing unless this ped's leader exists and its
       go-to move state is still (1); then continue at 6.
    6. In the same group, while the ped follows a gang leader ("gang follower (1207)") and the
       leader exists, a "seek entity (907)" runs and either "avoid other ped while wandering (917)"
       or "go to point (900)" runs: with d = horizontal distance from the leader to this ped, the
       avoid task gets a [?] flag, the go-to target radius becomes d + 0.1, the seek radius becomes
       d + 0.1, and if d < 8 the follower's offset becomes (this − leader) horizontally. No response
       task. Same group without such a follow setup but with a gang follower task: nothing.
    7. Otherwise **evasive step (502)** from the other ped along the direction (fx, −fy, 0)
       normalised, where (fx, fy) is this ped's forward (sic: a mirrored, not a perpendicular,
       vector; **(original bug)** [?] intent).
  - **Not in a group** (c = this ped's move state, o = the other's):
    - c = walk: o still/none: if this ped faces the other and walks to a point, a "follow point
      route (905)" (walk, along a detour round the other ped to the go-to target, radius 0.5, 5.0 [?]);
      if it does not face the other, Look; then Say. o = walk: facing: the detour route as above
      (when the simplest task is a go-to) then Look and Say; not facing: Look and Say only if the
      other faces this ped. Other o: as "otherwise" below.
    - c and o both run or sprint: not facing: Say + Look if the other faces this ped. Facing but the
      other does not face this ped: Say + Look. Both face: stats pick → "fall and get up (208)"
      toward the side; else Say + Look + "hit response (230)" toward the side.
    - c still/none, o walk/run/sprint, and the other faces this ped: o run/sprint and stats pick →
      fall and get up (208); else Say + Look, and if o is not walk, hit response (230).
    - Otherwise: o still/none, c walk/run/sprint and the other faces this ped: Say + Look, and if c
      is not walk, hit response (230).
  - Finally: if a response task was made and the other ped is a player, anger at the player +1.

### Ped collision with player (3)
**[V]** (response: verified; acceptance and priority as (2)) / **[D]** (raiser). Priority 60. Editable response: no. Temporary. Same data, acceptance and priority rule as
*ped collision with ped (2)*.
- **Raised by:** the collision scan when a non-player ped collides with a player: the ped gets this
  event (data: the player), its anger at the player rises by 1, it says phrase 28 at once, and if it
  hates the player's ped type (acquaintance "hate") it also gets *acquaintance ped: hate (36)* about
  the player. Also raised for the ped when the player collided with it and the ped had no collision
  of its own this frame (anger +1, hate event as above, no phrase).
- **Response** **[V]**: "facing" and "faces this ped" as in (2); m = the player's current move
  state; "player moving" = m is walk, run or sprint; s = this ped's move state from the event.
  "Group follow" = the ped's "be in group (243)" task exists with group 0 (the player's group).
  1. If group follow and the player's group has ≤ 2 members: no response at all.
  2. The ped says phrase 28 at once (audio, not a task).
  3. If the ped's active task is not "follow leader in formation (913)":
     - The other does not face this ped and this ped does not face it: go to the end step (6).
     - "Keep going" case: s is walk/run/sprint and this ped faces the player (whether or not the
       player faces it): if a gang follower task, a seek entity (907), and an avoid-while-wandering
       (917) or go-to-point (900) task exist, group follow is set and the player is not moving: adjust
       to the leader (as in (2) step 6; the go-to radius only when there is no avoid task). Else, if
       there is no gang follower, or no group follow, or the player is moving: when the simplest task
       is a go-to, the detour "follow point route (905)" round the player (as in (2)), and group
       follow no longer counts for the end step. Then Say and Look (look-at as in (2), 2000 ms); then
       the end step (6).
     - Otherwise: Say and Look; then the group step (5) if group follow, else **evasive step (502)**
       sideways to the player's heading: direction (−fy, fx, 0) normalised from the player's forward.
  4. If the active task is "follow leader in formation (913)": a player "other" (always) → Say. (For a
     non-player other whose own active task is 913: chance 0.25, then r < 0.33 Look, < 0.66 Say.) If
     the other faces this ped and is the formation's leader: group step (5); else the end step (6).
  5. Group step: with a gang follower task: if seek entity (907) and (917 or 900) exist: without group
     follow → evasive step; with group follow and the player not moving → adjust to the leader, done.
     With group follow and the player not moving → done. Otherwise evasive step (502) as above.
  6. End step: if group follow still counts, the group step (5); else done (the response is the
     detour route, if one was made, or nothing).

### Player collision with ped (4)
**[V]** (response: verified; acceptance and priority as (2)) / **[D]** (raiser). Priority 60. Editable response: no. Temporary. Same data, acceptance and priority rule as
*ped collision with ped (2)*.
- **Raised by:** the collision scan when a player collides with a ped (the player gets this event
  about the ped, and the ped says phrase 28 at once), and for a player whom a non-player ped hit
  (when the player had no collision of its own this frame).
- **Response** (for the player ped) **[V]**: c = the player's move state, o = the other ped's (from
  the event); "facing" and "faces this ped" as in (2). "Look" = IK look-at of the other, bone 5,
  2000 ms. "React" = the player's temper stat rises by 1 if below 52.
  1. If the other ped's active task is "follow leader in formation (913)": Say only.
  2. c = walk: o = walk: facing → Look + Say; else if the other faces the player → Look + Say, React.
     Other o: step 5.
  3. c run/sprint and o walk/run/sprint: not facing → if the other faces the player: Say + Look,
     React. Facing, the other does not face the player → Say + Look. Both face: if o ≠ walk and the
     stats pick (as in (2)) → "fall and get up (208)" toward the side, React. Else Say + Look, and if
     c = sprint "hit response (230)" toward the side; React.
  4. c still/none, o walk/run/sprint, the other faces the player: if o ≠ walk "hit response (230)";
     Say + Look; React.
  5. Otherwise, if c is sprint, o still/none and the player faces the other: Look (1000 ms) + Say.

### Object collision (5)
**[V]** (affects ped, priority, response) / **[D]** (raiser). Priority 57. Editable response: no. Temporary.
- **Raised by:** the collision scan when the colliding entity is an object **[D]**. A hard enough hit
  by a moving, non-static object (impulse above a player/non-player limit) becomes a damage event
  instead ([weapons/damage.md](../weapons/damage.md)); otherwise this event, with the ped's go-to
  move state.
- **Data:** the object, impulse, normal, position, piece, move state.
- **Affects ped:** the ped is not attached, the object exists and does not have the physical flag
  that stops move forces on it (role inferred, **[?]**: probably a fixed object), the ped is not a player and is alive.
- **Priority rule:** always takes priority.
- **Response:** only when the simplest task is a go-to-point (900/926) and the move state is not
  still (1): "walk round object (510)" round this object, with the event's move state, toward the
  go-to target. (A head-on test, cos 20° = 0.9397 against the horizontal normal, is computed and
  ignored.)

### Building collision (6)
**[V]** (affects ped, response: verified; priority, same-event interrupt, head-on and small-building
tests). Priority 59. Editable response: no. Temporary.
- **Raised by:** the collision scan when the colliding entity is a building, with the ped's go-to
  move state **[D]**.
- **Data:** the building, impulse, normal, position, piece, move state.
- **Affects ped:** not a player, alive, move state not still (1); the normal's z ≤ 0.707 (a wall),
  unless the building has entity flag 22 ([core/entities.md](../core/entities.md)); not attached;
  the ped faces into the wall: f = ped forward · horizontal normal (normalised) ≤ −0.422. Rejected
  when the current event is a building collision (6) or event type 60 with the same building and
  f > −0.5; when "climb (267)" is active; when the current event is *gun aimed at (31)*.
- **Priority rule:** takes priority over any event of another type, never over another building
  collision; it **can be interrupted by the same event** (yes).
- **Response** (event response slot) **[V]**. "Head-on" = −(ped forward · horizontal normal) > 0.866
  (within 30°). Nothing when the ped has no active task or the move state is still (1). Let K = an
  active "kill ped on foot (1000)" and its target, S = "seek entity (907)", P = "enter car as
  passenger wait (718)".
  1. **Small building** (entity flag 22, or bounding box height < 2 and width or length < 6, or
     width and length both < 6 **[V]**): if the simplest task is a go-to, "walk round object (510)"
     round it toward the go-to target; else nothing.
  2. With 1 chance in 16 the ped is "stubborn" (a random 0..1023, low 4 bits all set).
  3. If the ped stands on the ground and the normal's z > 0.707: nothing.
  4. No go-to task and no K target: if head-on, the climb test fails (below) and the move state is
     faster than walk (> 4) → "hit head (500)"; else nothing.
  5. Target point = K's target position if any, else the go-to target.
  6. **Not head-on:** "walk round building attempt (509)" with the move state, the impact position and
     normal, not head-on: round K's target entity (if K exists and has one), else S's entity (if S
     exists without K and has one), else toward the target point.
  7. **Head-on**, none of K, S, P and not stubborn: walk round building attempt toward the target
     point, head-on.
  8. Head-on otherwise: if the obstacle test passes (the ped can get over it) → "move back and jump
     (511)" when faster than walk, else "jump (211)". Else with K: no target → nothing; [?] a
     facing/visibility test of the ped against K's target with flag 1 true → nothing; else walk
     round building attempt round K's target. Without K: the entity is S's target, or P's car's
     driver (no car → nothing), or (no S, no P) walk round building attempt toward the target point.
     No entity → nothing. If the ped is in a group (and a global switch that is always on), a
     handhold search; if it finds one, "climb (254)" to it (height kind 2 when the handhold is less
     than 1.4 above the ped, else 1). Else, if the entity is a ped, look at it (IK, 3000 ms) unless
     the ped already looks at something; then walk round building attempt round the entity, head-on.

### Dragged out of car (7)

**[V]** (affects ped, sound level; response: verified) / **[D]** (raisers). Priority 40. Editable response: yes
(decision index 0, `EVENT_DRAGGED_OUT_CAR`).

- **Raised by:**
  - The enter-car tasks of a car jacker ([tasks-vehicle.md](tasks-vehicle.md)): when the jacker
    pulls an occupant out (the event goes to the occupant, with "was the driver" = the occupant was
    the driver), and when the jacker takes the driver's seat from a driver who is still in it (the
    event goes to the driver, "was the driver" = yes).
  - A helper of the enter-car code that sends it to a vehicle's driver ("was the driver" = yes).
  - The knocked-off-bike response, when the knock-off event names a ped who caused it: the rider
    gets this event with that ped as the car jacker.
  These raisers add the event with the event group's second add option set (meaning: framework
  section).
- **Data:** the vehicle, the car jacker (a ped; may be missing), "was the driver" (yes/no).
- **Affects ped:** the ped is alive and the car jacker exists.
- **Local sound level:** 100.
- **Response** (event response slot). Nothing for a player or when the vehicle is gone.
  1. If the vehicle's animation group (handling column 35, [formats/handling.md](../formats/handling.md))
     is 15, the response is always the **standard flee** from the car jacker, whatever the decision
     maker chose. Group 15 is used by `COACH` and `AT400` in the shipped `handling.cfg` **[O]**.
  2. If the ped is still the vehicle's driver or its first passenger, a **leave car** (704) of that
     vehicle (door 0, no delay, flags 0 and 1) is prepared.
  3. By response number:

     | Response | Result |
     |---|---|
     | 200 | No response. |
     | 911 | With a car jacker: the **standard flee** from him. Without: if the vehicle has no driver, **steal car** (the steal-car task) of the vehicle; else nothing. |
     | 700 | Get back in: **enter car as driver** (701) if the ped was the driver, else **enter car as passenger** (700) (seat 0, not timed). |
     | 702 | A sequence (244): first a reaction (below); the ped says phrase 120 (volume 1.0); then, if the ped was **not** the driver, **drag ped from car** (703) targeting the car jacker followed by **enter car as passenger** (700); if it was the driver, **steal car** of the vehicle. **(original bug)** Without a car jacker the reaction's heading branch reads the missing jacker's position and crashes. |
     | 1000 | With a car jacker: if the ped **dares to fight** him, a sequence: reaction, **kill** the car jacker, say phrase 120, then enter the car again (as for 700); if it does not dare, the **standard flee** from him. Without a car jacker: like 702 without the phrase, the drag task having no target **(original bug: when the reaction takes its heading branch, about half the time, it reads the missing jacker's position and crashes)**. |
     | 1003 | **Destroy car** (1003) of the vehicle (other arguments 0). |
     | 1105 | With a car jacker who is not a player: **kill criminal** him. A player: no response. |
     | other | No response. |

     The **reaction**: a random number `rand() & 1023`; if it is at most 512, a **pause**
     (simple pause task) of a random 500–1499 ms; otherwise **achieve heading** towards the car jacker
     (heading tolerance 0.5, rate 0.2) and then **shake fist**.
  4. If a leave-car task was prepared in step 2, the result becomes a sequence: leave car, then the
     response of step 3 (also when step 3 produced nothing).
- Inside a group, the group's decision maker can answer this event with a group response
  ([groups.md](groups.md)).

### Knock off bike (8)

**[V]** (data, affects ped, criminal report, response: verified) / **[D]** (raisers).
Priority 70. Editable response: no (listed in `PedEvent.txt` as "knocked off bike", decision index 1,
but the handler never reads a decision for it). Sound level 60. A criminal event.

- **Raised by** (each into the rider's own event list) **[D]**:
  - a bike or quad hitting something hard (vehicle collision code; damage type 49, "collision"), once for
    the driver and once for the passenger;
  - the bike leaving its rider in other ways during bike control (damage type 54, "fall"; push
    direction straight up);
  - a bike or a car-based vehicle sinking (buoyancy; damage type 53, "drowning");
  - an explosion near a BMX: its rider gets one with damage type 51 ("explosion"), push direction from
    the explosion;
  - a ped being jacked off a bike: at the end of the jacked animation, with damage type 55, the jacker,
    the time to stay down, and a "forced" mark (see *Affects ped*);
  - the handler itself builds one internally for damage (9), vehicle died (35) and vehicle on fire (79)
    to a rider of a bike or quad (see *Response*).
- **Data** **[V]**: the vehicle; the vehicle's move speed (copied when raised); a push direction
  (unit vector); a force value; a damage amount; a damage type; a hit direction 0–3 (0 front, 1 left,
  2 back, 3 right, as for damage events); the time to stay on the ground (ms); the jacker (a ped, or
  none); "was the driver"; "forced".
- **Affects ped** **[V]** (writer-read): the ped is alive; the vehicle is not waiting for its collision
  to load (status 12, [core/entities.md](../core/entities.md)); the ped's script-set *fall-off mode*
  (a two-bit ped setting, script command 2246) is not 1, unless the event is "forced"; the vehicle
  exists; the ped is its driver or one of its first three passengers. If the ped is the driver, the
  event's "was the driver" is set.
- **Criminal report** **[V]**: when a cop (ped type 6) reacts and the jacker is a player, the player
  gets crime type 5 at the cop's position.
- **Response** **[V]** (the same response serves 8, and also 9, 35 and 79 for riders of bikes and quads):
  1. *Knock-off data.* For type 8 the event's own data is used. First, a fall damage event (damage
     type 54, torso, the vehicle as source) is tested against the ped; if it would affect the ped, the
     event's damage amount is applied to the ped as fall damage ([weapons/damage.md](../weapons/damage.md));
     this fall damage never takes health below 5. **(original bug)** The damage-response record this
     step passes on is never initialised, so whether the damage is applied at all depends on a value
     left in memory **[?]**.
     For a damage event (9) a knock-off is built: move speed = 0.75 × the move speed of the ped's own vehicle (3D), force
     value 50, damage 0, the damage's weapon type and hit direction; the push direction is taken from
     the ped's own axes by hit direction: 0 → backwards (minus forward), 1 → right, 2 → forward,
     3 → minus right. For vehicle died (35) and vehicle on fire (79) the same, with damage type 51 and
     a random hit direction: ⌊(random 16-bit value ÷ 32768) × 4⌋ (see [core/random.md](../core/random.md)).
     **(original bug)** For any other event type nothing is built and the handler reads through no data
     (only reachable if another response called it).
  2. Nothing happens unless the vehicle exists and the ped is its driver or one of its first three
     passengers.
  3. The ped is offered to the list of interesting events with kind 16 (the list applies its own filters; **[?]** what reads it).
  4. *Safe position.* If the ped cannot be placed safely (below), and it is still in the vehicle, its
     "uses collision" flag is cleared and the response ends with no task.
  5. The ped is taken out of the vehicle through a door: the driver through door 10, a bike passenger
     through door 11; in other vehicles passenger 1 through door 8, passenger 2 through 11, passenger 3
     through 9.
  6. *Forces and animation* (below) give an animation of the standard ped group.
  7. Task by damage type:
     - **53 (drowning):** the ped's standing flags are cleared, the in-air scan flag is set (see In air
       (33)), and two physical flags (in water, and one with unknown role) are set. If the ped's health
       is above 0 the event response is *in air and land (240)*; else *die (217)* (damage type 53, the
       animation, blend 4.0).
     - **health ≤ 0** (other types): if the animation is "none", it is chosen by hit direction:
       0 → `BIKE_fallR`, 1 or 2 → `KO_spin_R`, 3 → `KO_spin_L`. Event response *die (217)* with the
       damage type, the animation, blend 4.0. The standing flag is cleared. Go to step 9 (the jacker is
       ignored).
     - **damage type ≠ 0** (alive): event response *fall and get up (208)* with the animation and the
       stay-down time. If the ped is in a group ([groups.md](groups.md)) and is not its leader and was
       not the driver, and the leader sits in a vehicle and has no knock-off event pending, the response
       becomes a *sequence (244)*: fall and get up, then *enter car as passenger (700)* of this vehicle.
       If the ped is the group's leader, the group receives a group event "leader exited car as driver"
       (55). The standing flag is cleared.
     - **damage type 0** (alive): no task.
  8. If the event has a jacker: a *dragged out car* event (7) with the vehicle, the jacker and "was the
     driver" is added to the ped's own event list; on a bike, the bike's "rider is being knocked off"
     flag **[?]** is set; the response ends.
  9. Otherwise, on a bike, that bike flag is cleared.

  *Safe position* **[V]**: on a bike the lean is reset and the ped put at its seat position. The ped's
  heading becomes the vehicle's heading, turned by π when the vehicle is upside down (its up axis
  points down). A bike passenger is moved backwards along its own forward axis by
  0.8 × (1 − |bike forward · ped forward|) m. Then, with the vehicle ignored by collision tests:
  if the ped's position is clear and the line of sight from the vehicle to the ped is clear, the
  position is kept (for damage type 49 the ped is first lifted by 0.5 m, and put back if that is
  blocked). Else the ped is lifted 0.6 m; if that is blocked, it is put back and lowered by 0.6 m;
  if that is blocked too, the ped is placed clear of the vehicle by the door rules
  ([vehicles/*](../vehicles/)); if that fails, the safe position fails. On success the ped stops
  standing on anything and its standing flags are cleared.

  *Forces and animation* **[V]** (mass ratio r = ped mass ÷ vehicle mass; speeds in game units per
  frame, [core/conventions.md](../core/conventions.md)):

  | Damage type | Ped speed and forces | Animation by hit direction 0 / 1 / 2 / 3 |
  |---|---|---|
  | 0, 55 (jacked) | speed = event speed | none |
  | 49 (collision) | speed = event speed; horizontal force −0.3·r·force value along the push direction (−0.2 on a BMX); then vertical speed += random(3, 5)/70 (random(3, 6)/70 on a BMX) | `KO_skid_back` / `KD_right` / `KO_skid_front` / `KD_left` |
  | 53 (drowning) | speed = 0.2 × vehicle speed horizontally, 0 vertically | `FALL_fall` |
  | 54 (fall) | speed = event speed; force −0.3·r·force value along the push direction horizontally, random(3, 5) up | `KO_skid_back` / `KD_right` / `BIKE_fallR` / `KD_left` |
  | others | by the vehicle's squared speed s² against 0.09: direction 0 → `BIKE_fallR`, pushed off the vehicle (−6, 5) when s² < 0.09; 1 or 2 → slow (s² ≤ 0.09): speed = vehicle speed, `KD_left`, push (8, 4); fast: speed = 0.3 × vehicle speed, `KO_spin_R`, push (6, 5); 3 → slow: `KD_right`, push (−8, 4); fast: 0.3 × vehicle speed, `KO_spin_L`, push (−6, 5) | as stated |

  The pushes of the "others" row are forces along the vehicle's right axis (first number) and up axis
  (second number); in direction 0 the ped's own speed is left unchanged. Collisions between the ped and
  the vehicle are ignored for a while in every case except direction 1–3 of the "others" row. Types 49
  and 54 also set a ped flag of unknown role **[?]**, only when the vehicle has no wheel touching the
  ground (a vehicle that is neither a car nor a bike counts as none). A hit direction above 3 gives
  animation number 15 **[?]** (never seen).

### Damage (9)

**[V]** (sound level, same-event interrupt, source entity; affects ped, priority rule and response: verified) / **[D]** (raisers).
Priority 65. Editable response: yes (decision index 2, "damage").

- **Raised by:** every place that hurts a ped: weapon hits (bullets, melee, projectiles; see
  [weapons/damage.md](../weapons/damage.md)), explosions (weapon type 51), burning (weapon type 37,
  from the player-on-fire task), drowning (weapon type 53, from swimming and from a sinking car, bike
  or boat), vehicle impacts (weapon types 49 and 50, from the "ped hit by vehicle" code and the
  car-ramming tasks), the get-up task (weapon type 50), the stealth kill, script commands and one
  cheat. The damage amount is computed by the damage calculation ([weapons/damage.md](../weapons/damage.md))
  and stored in the event. When the **player** is damaged by a ped, the player's group is also
  told (see [ai/groups.md](groups.md)).
- **Data:** the source entity (a ped, a vehicle or nothing), start time, weapon type, body part hit,
  hit direction (0–3), "jumped out of a moving car" flag, the damage result (health lost, armour
  lost, "the damage killed the ped", "forced death", two "result computed" flags), the hit animation
  (group, animation, blend 8.0 at creation, speed 1.0; animation 191 = "not chosen yet"), a
  "fall down" flag, an "animation already added" flag, a "witnessed in vehicle" flag (the
  constructor always sets it, whatever the caller passes **(original bug)**) and a stealth flag.
  The **source entity reported to other code** is the vehicle's driver when the source is a vehicle
  with a driver **[V]**.
- **Own event and informed copies:** the event the victim receives is the *own* event; the copies
  passed to friends and vehicle occupants (see the framework on this page) are *informed copies*.
- **Affects ped:** in this order:
  1. If the damage result is computed and its second "computed" flag is clear: accepted.
  2. The ped is dead: rejected.
  3. The ped is the player and a player-data flag [?] (role unknown, bit 4 of the player flags) is
     clear: rejected.
  4. Weapon type 53 (drowning) and a ped flag [?] (role unknown) is clear: rejected.
  5. The ped is the player, the source is a ped of ped type 8, the weapon type is 16 or more, and
     that ped's active "kill ped on foot (1000)" task does not target the player (or it has none):
     rejected.
  6. The ped is the player, the player is fire-proof, and the weapon type is 18 or 37: rejected.
  7. The ped has the physical "[?] damage only by player" flag, the source is not the player,
     the weapon type is not 53 or 51, and the ped's health is above 0: rejected.
  8. The ped has a ped flag [?] (role unknown), the weapon's fire type is 1 (instant hit), and
     the body part is 3 or 4: rejected.
  9. For an **informed copy** only: with weapon type 23 the source must be a ped, the
     "witnessed in vehicle" flag set and the receiving ped in a vehicle, else rejected; and when
     the source ped's active task is a **stealth kill (1027)**, the receiving ped must see the
     source (the see-with-lights test, above 0) and face it (forward · direction to source above a
     threshold that the exe never writes, so 0 [?]), else rejected.
  10. The source is a non-player ped in the same group as the ped and the weapon type is not 51:
      rejected.
  11. Otherwise the result is "can this ped be damaged by this weapon type" (see
      [peds/ped.md](../peds/ped.md)); for weapon type 54 the ped is rejected anyway when it is
      attached to something, has the physical flag [?] (bit 20), or is alive and has a jet-pack task.
- **Priority rule:** (in order)
  1. Against "in water (66)", "on fire (58)" or "knocked off bike (8)": an own event whose damage
     killed the ped always wins.
  2. When the source is the player and the other event is also damage: it wins if the other's
     source differs; it wins if this own event killed the ped; else the plain priority comparison.
  3. Against another damage event from a different source: it wins.
  4. Otherwise the plain priority comparison.
- **Can be interrupted by the same event:** yes **[V]**. **Sound level:** 55 **[V]**.
- **Response:** (handler for event 9; nothing happens when the ped is dead)
  - *Informed copy:* if the ped is running "react to attack (1006)", is a player, or its current
    (temporary, else non-temporary) event is damage from the same source with the same weapon type,
    nothing. Otherwise, when the source is a ped: the **response towards the attacker** (below).
  - *Own event:*
    1. A body part may be removed (by weapon type and body part; see
       [weapons/damage.md](../weapons/damage.md)).
    2. Weapon types 49/50: an "interesting event" of kind 15 is recorded for this ped (used by idle
       look-around, see [ai/tasks.md](tasks.md)).
    3. **On a two-wheeler** (the ped is in a vehicle whose model type is 9 or whose vehicle class is
       2 [?]): if the "fall down" flag is set or the damage killed the ped, the handler uses the
       "knocked off bike (8)" response instead; otherwise it goes to step 9.
    4. **Death**: when the damage killed the ped, or its health is below 1, or the ped is in a
       vehicle and "fall down" is set: (two-wheeler → "knocked off bike" response as above.)
       If no animation is chosen yet (191 or 192): if the ped's simplest task is **fall (207)** —
       with weapon type 54 and more than 20 damage (health + armour lost) 10 blood effects are
       spawned at the ped's position with x and y offsets uniform in [−0.5, 0.5] and direction
       (0, 0, 2); then the fall's animation is kept (blend 4.0, speed 1.0) if it is still blending
       in (blend amount > 0.5, blend delta ≥ 0, not finished), or else, when a [?] flag of the fall task
       is set, animation 39 (if the ped has an animation with flag 0x800 running) else 36, group 0. If the
       simplest task is **get up (205)**: animation 39 if the get-up animation is 115 else 36 when
       its progress (time ÷ length) is below 0.5, or else, when a [?] flag of the get-up task is clear,
       the same 39/36 choice from the running animations. If still not chosen: the death animation choice (see
       [peds/animation.md](../peds/animation.md)). With a melee weapon (types 22–33 and 38) from
       the player or a mission ped against a non-player, a special melee death choice may apply [?].
       The **event response** becomes **die (217)** with the weapon type, the animation (group,
       ID, blend, speed), a "stealth" flag (true when the ped's active task is a stealth kill whose
       "keep target alive" flag is clear) and the melee choice. An interesting event of kind 28 is
       recorded. Unless the ped's first primary task is choking (263) and the weapon type is 41, 42
       or 17, the physical-response slot is cleared. The kill is registered: by the player (not
       himself) → +10 havoc, +5 chase value, and the kill is counted for kill-frenzy missions (with a
       "special kill" flag for some weapon and body-part combinations when the damage forced death); by the
       player's vehicle → stat 121 +1; else a kill not by the player. Stop.
    5. No source: stop.
    6. **Weapon type 47 or more** (vehicle and environment damage): stop when the ped is in a vehicle
       or no animation is chosen; only weapon types 49, 50 and 54 continue: the
       **physical response** becomes **fall and get up (208)** with the event's animation and a
       down time of 500 ms for a player, 1000 ms otherwise. If the source is a vehicle, or a ped in
       a vehicle, a **got knocked over by car (43)** event for that vehicle is added to this ped.
       Stop.
    7. **On foot**: if the source ped's active task is a stealth kill (1027), the physical response
       becomes the victim side of the stealth kill (same animation group) and the ped's state is set
       to 56 [?]; stop. Otherwise the hit animation is chosen if not yet (see
       [peds/animation.md](../peds/animation.md)). Then:
       - weapon type 41, 42 or 17 (gas), unless the ped is using a gun in state 5: if its first
         primary task is already **choking (263)**, that task gets the new attacker; else the
         physical response becomes choking (263) (the "tear gas" flag set for type 17);
       - else, "fall down" set: physical response **fall and get up (208)**, down time
         1000 / (b / 40) ms truncated, b = a per-ped byte [?] **(original bug)**: b = 0 divides by zero and
         gives the integer −2 147 483 648;
       - else, no animation chosen: no physical task;
       - else, when the hit animation has the "partial" flag (bit 10): it is blended directly onto
         the ped (animations 28–31: added at blend 0 rising by the event's blend; others: blended
         with the event's blend), speed from the event, time 0, once only;
       - else the physical response becomes **be hit (1008)** with the attacker, body part,
         direction and the damage amount (health + armour lost, truncated).
    8. Then, as for an informed copy: unless "react to attack (1006)" is running, the ped is a
       player, or the current event is the same damage, and when the event's source entity is a
       ped: the **response towards the attacker**.
    9. (two-wheeler without fall) the response towards the attacker when the source is a ped.
  - **Response towards the attacker** (the event response slot; X = the attacker): by the response
    number from the decision maker:

    | Response | Result |
    |---|---|
    | 200, 251 | none |
    | 1000 | if the ped "can fight" X (below): kill ped on foot (1000) X, no time limit; else if the ped has the "[?] flee cops" flag and X is a cop (ped type 6): flee by any means (927) from X; else if the ped drives a vehicle: drive away from the scene (726); else smart flee entity (911) from X |
    | 1105 | X is a player: none; can fight: kill criminal (1105) X; else smart flee entity (911) |
    | 911 | flee by any means (927) in the cop case above, else smart flee entity (911); the ped says speech 178 |
    | 909 | with the "flee cops" flag: flee by any means (927); else flee entity (909); says speech 178 |
    | 513 | dive from attached entity and get up (513) |
    | 415 | duck (415) for a random 2000–5000 ms, unless the ped already has a duck task |
    | 258 / 261 / 262 | use the closest free scripted attractor, walking / running / sprinting |
    | 927 | flee by any means (927); says speech 178 |
    | 726 | in a vehicle as its driver: drive away from the scene (726); else as 911 without speech |
    | 729 | in a vehicle: drive and kill (729) X with the vehicle; else kill ped on foot (1000) X |
    | 1028 | kill ped on foot, stealth (1028) |
    | 427 | duck (415) for 57 599 ms |

    "Can fight": always for a mission ped; otherwise false only when the ped's current weapon is
    a melee weapon (fire type 0) and X's current weapon is not.
    Flee constants used here and by the other gun events: smart flee entity: safe distance 60 m,
    time 1 000 000 ms, position check every 1000 ms, position change tolerance 1.0 m, no scream;
    flee entity (909): the same values; flee by any means (927): scream, 60 m, 1 000 000 ms,
    4000 ms, 4000 ms, 20.0 m, 1000 ms, 1.0 m (meanings on [ai/tasks-movement.md](tasks-movement.md));
    drive away from the scene: drive mission with speed 40 [D].

### Death (10)

**[V]**. Priority 73. Editable response: no.
- **Raised by** **[D]**: the die task when its death animation is over (drowning when that animation is
  the drowning one); the drown-in-car task; being dragged out of a car slowly when the ped has no health
  left. Always into the ped's own event list.
- **Data**: the death time (ms; the current time unless given) and "drowned".
- **Affects ped**: always.
- **Response**: event response *dead (218)* with the death time and "drowned".

### Dead ped (11)

**[V]** (data, sound level, affects ped, response; verified) / **[D]** (raiser).
Priority 15. Editable response: yes (decision index 3, "dead ped"). Sound level 60.
- **Raised by** **[D]**: the dead task (218), once, when the ped becomes dead: into the **global** event
  list (with the dead ped and its death time). Also the "wait for ped" task, when the ped it waits for
  is no longer alive: into the waiting ped's own list, with the response fixed to 600.
- **Data**: the dead ped; a flag from the dead task; the death time.
- **Affects ped** **[V]**: not the dead ped itself; the receiving ped is alive; it is not already looking
  at this dead ped (IK look-at); the dead ped is not in water. Then, with d = dead position − ped
  position (3D): if the dead ped's "died through the die task" flag **[?]** is not set, the ped is
  affected when |d|² < 400 (20 m). If it is set, only when the dead ped lies in front (ped forward · d ≥ 0)
  and |d|² ≤ 64 (8 m).
- **Response** **[V]**:
  - *Player*: within a horizontal distance of 0.75 m (squared distance < 0.5625001), if the player is
    not fighting, not already looking at something (IK), the active camera's mode is none of 7, 8, 16,
    34, 45, 46, 51 and the camera's target does not hold an aiming weapon **[?]**: an IK look-at at the
    dead ped (500 ms, head bone, torso allowed, speed 0.25, blend 500 ms, priority 3). No task.
  - *Others*, by the decision's response:
    - 200: no response;
    - 427: *duck (415)*, duck time 57599 ms;
    - 600: *investigate dead ped (600)*;
    - 911: *smart flee entity (911)* from the dead ped, screaming, safe distance 60 m, time 1 000 000 ms,
      position check every 1000 ms, tolerance 1.0 m;
    - any other: no response.

### Potential get run over (12)

**[V]** (affects ped, sound level; response: verified) / **[D]** (raiser). Priority 51. Editable response: yes
(decision index 4, `EVENT_POTENTIAL_GET_RUN_OVER`), **but the response number is never read**: the
handler decides on its own (below).

- **Raised by:** the traffic code that makes a car slow down for peds in its way
  ([paths/traffic.md](../paths/traffic.md)). For every ped in the scanned box (height within 6 m of
  the vehicle and within 3 m of the vehicle's forward line extended along its slope):
  - If the vehicle is the player's vehicle and its horn is sounding, every ped within 7 m
    (squared distance < 49) gets the event.
  - If the vehicle "warns" (it is the player's vehicle, or a train, or its driving style is not 0 or
    6, or its status is physics; the type tests for heli and plane values never hold because those
    are subtypes **[?]**) and it moves (forward speed ≠ 0), a ped gets the event when it is ahead in
    the direction of travel, beyond the vehicle's half length, the vehicle's speed is above 0.05 (per
    frame unit), the gap (distance along the forward axis minus the half length) is below 50 × speed,
    and its sideways distance is at most the half width + 0.35. If the vehicle's driver is a player,
    the ped's anger at the player rises by 2.
- **Data:** the vehicle.
- **Affects ped:** alive, not attached to another entity, not in a vehicle, the vehicle exists and is
  not a boat.
- **Local sound level:** 100.
- **Response** (event response slot unless stated). Nothing when the vehicle is gone or the ped is in
  a vehicle. Let:
  - *half width* = the vehicle collision model's bounding box maximum x;
  - *facing* = (vehicle position − ped position) · ped forward (positive: the ped faces the vehicle);
  - *forward speed* = vehicle velocity · vehicle forward;
  - *edge point* = the midpoint of the vehicle outline edge at the ped's height that leads in the
    direction of travel (front edge when forward speed > 0, rear edge otherwise);
  - *longitudinal* = |(ped − edge point) · vehicle forward|, *lateral* = (ped − edge point) · vehicle
    right;
  - *escape direction* = the side-step direction computed for evasive steps
    ([tasks-movement.md](tasks-movement.md)).

  **Player:** only if longitudinal < 3.0, longitudinal > |forward speed × 50|, the player's move
  blend ratio < 1.0 and no look-at is running in the player's IK task: the player's temper stat
  rises by 1 (up to 52), the player looks at the vehicle for 1500 ms (in any case) (IK look-at, priority 3, blend
  500 ms, offset 0.25), and if the current weapon type is 0, 5, 22, 23 or 28, a **shake fist** goes
  to the partial-animation slot. Nothing else.

  **Not player, vehicle not about to reach the ped** (longitudinal ≥ |forward speed × 100|): only a
  vehicle controlled by the player (status 0), only a random ped (created by population), only while
  the vehicle's horn sounds, and not if the ped is already responding to this event type. Draw
  `r` = random integer 0–999:
  - `r` < 25 and the ped is not a cop: **flee entity** (909) from the vehicle, no scream, safe
    distance 60 m, time 750–1249 ms (random), check every 1000 ms, tolerance 1.0 m.
  - else `r` < 100: a sequence of **achieve heading** towards the vehicle (0.5, 0.2) and **shake fist**.
  - else `r` < 200: **achieve heading** towards the vehicle, and also a 1300 ms look-at the vehicle.
  - else `r` < 400: only the 1300 ms look-at.

  **Not player, vehicle about to reach the ped:** draw `f` = random float 0–1. Chances by speed:
  if |forward speed| > 0.3: step 0.05, ignore 0.1, face 0.2, margin 0.175; else if > 0.05: step
  0.02, ignore 0.05, face 0.1, margin 0.7; else nothing.
  - Ped faces the vehicle (facing > 0) and is near its side (|lateral| > half width − margin):
    `f` < face × 0.5 → the ped turns to the vehicle (aim heading) and **shakes its fist**; else
    **evasive step** away from the vehicle in the escape direction.
  - Ped faces the vehicle, in its path: `f` < face → the ped is turned at once to the vehicle and
    gets **hands up** for 3000 ms; else falls through to the dive below.
  - Ped does not face the vehicle: `f` > ignore and the horn is not sounding → no response;
    otherwise `f` > step → **evasive step**; otherwise the dive below.
  - Dive: **evasive dive and get up** away from the vehicle in the escape direction.

### Potential walk into ped (13)

**[V]** (affects ped, priority rule; raiser and response: verified). Priority 28. Editable response: yes
(decision index 5, `EVENT_POTENTIAL_WALK_INTO_PED`).

- **Raised by:** the ped's potential-collision scan (part of the periodic event scan, framework),
  only when a gate value passed by the scan is non-zero (**[?]** meaning), the ped uses collision, its simplest active task is
  a go-to task (go to point 900 or go to point fine 926) and its move state from that task is not
  "still". Among the 16 peds of the ped's ped scanner that are alive, use collision and are ahead of the ped
  (offset · forward > 0), it takes the nearest (squared distance below 6.25, i.e. within 2.5 m)
  whose 0.7 m sphere the ped's line to its go-to target crosses. No event if that ped also runs a
  go-to task, the two peds face nearly the same way (dot product of forward vectors ≥ 0.923), the
  nearest squared distance is above 1.0, and the ped is slower than the other (its horizontal speed² below the other's
  horizontal speed² + 0.25, speeds taken as velocity × 50). The
  event carries the other ped, the ped's go-to target and the ped's move state.
- **Data:** the other ped, the target point, the move state.
- **Affects ped:** alive; the other ped exists; the move state is not "still"; not when both peds
  run the same kind of partner task (the first found of partner deal 1202, be in couple 1215,
  partner greet 1203, on each ped); not when the ped follows the other's footsteps (936) or is
  killing it on foot (1000); and the ped's simplest active task is a go-to (900 or 926).
- **Priority rule:** it takes priority over any event of the "physical" set (types 1–6, 12, 13, 33,
  44, 46, 56, 59, 60, 67, 74, 93) whatever their priority; otherwise by priority (≥).
- **Response** (event response slot). Move state for the response: walk, or the event's move state
  when the ped's simplest active task is a go-to (900/926).

  | Response | Result |
  |---|---|
  | 200 | No response. |
  | 917 | **Avoid other ped while wandering** (917) with the other ped, the target point and the move state. If the ped runs a gang follower task (1207) whose leader exists, the move state is faster than walk, the leader's move state (a player's own, else from its go-to task) is below run, and the ped runs a seek-entity task (907): the move state drops to walk unless the horizontal squared distance to the leader is at least twice the square of the seek radius. When the ped runs a gang follower task, the new task gets its "in a group" option. |
  | 1209 | **Partner shove** (1209) of the other ped (name `CompPotPedCollResp`, option on, 0.5, option 1, zero point). |
  | other | No response. |

### Vehicle hit and run (14)

**[V]** (affects ped, sound level, crime) / **[D]** (raiser). Priority 14. Not editable.

- **Raised by:** the kill-ped-with-car task when its car hits the victim
  ([tasks-vehicle.md](tasks-vehicle.md)), into the **global** event group (framework).
- **Data:** the victim ped, the vehicle.
- **Affects ped:** alive.
- **Local sound level:** 100.
- **Crime:** it is a crime when the vehicle's driver is a player; reported as crime 10, or 11 when the
  victim is a cop (ped type 6), at the vehicle's position, by the driver
  ([wanted.md](wanted.md)).
- **Response:** none (no per-ped response in the handler).

### Gun shot (15)

**[V]** (raisers, sound level, priority rule, same-event interrupt; affects ped and response: verified).
Priority 35. Editable response: yes (decision index 6, "shot fired").

- **Raised by:** the weapon code, into the **global event list**, each time a gun fires: instant-hit
  fire, shotgun-type fire, the sniper shot (a line 40 × 16 = 640 m long along the camera direction)
  and projectile launches. Weapon types 17 and 23 make the shot **silent**.
- **Data:** shooter (entity), start point, end point, "silent" flag.
- **Affects ped:** (in order)
  1. No shooter: rejected. Shooter is a ped in the same group as the ped: rejected.
  2. The ped is a passenger in a vehicle that has a driver: rejected.
  3. The ped is a cop (ped type 6), the wanted level is above 0, the cop is in the pursuit or may
     join it, and the shooter is not the player: rejected.
  4. The ped is dead, is the shooter, or is a player: rejected.
  5. Range: for a mission ped, the script hearing-range override when it is above 0 (a script
     command sets it; −1 = off, also after a script reset), else the larger of the ped's hearing
     and seeing ranges; for any other ped 45 m. Rejected when (shooter − ped)² > range² (equal is accepted).
  6. Not silent: accepted. Silent: accepted only when the shot's start point is in front of the
     ped (forward · (start − ped) > 0) and the line from the start point to the ped is clear
     (buildings, vehicles, peds, objects and dummies block).
- **Priority rule:** against a different event type: the plain priority comparison. Against
  another gun shot: it wins only when its shooter is the player and the other's shooter is not
  (a shooter counts as player only when it is a ped) **[V]** (writer-read).
- **Can be interrupted by the same event:** yes. **Sound level:** 160, or 0 when silent.
- **Response:** nothing without a shooter. X = the shooter. By response number:

  | Response | Result |
  |---|---|
  | 200 | none |
  | 911 | smart flee entity (911) from X, **with scream**, 60 m, 1 000 000 ms, 1000 ms, 1.0 m |
  | 427 | duck (415) for 38 527 ms |
  | 415 | duck (415) for 3000 ms, unless the ped already has a duck task |
  | 726 | driver of its vehicle: drive away from the scene (726); otherwise smart flee entity (911) from **the ped's own vehicle** (no scream) **(original bug)**: X is not used |
  | 920 | turn to face X (920), parameters 0.5 and 0.2 |
  | 1000 | only when X is a ped of a **different ped type** (else none): can fight → kill ped on foot (1000) X, no time limit; else driver of its vehicle → drive away from the scene; else in a vehicle with a driver → none; else smart flee entity (911) from X, no scream |
  | 1028 | kill ped on foot, stealth (1028) X, with no further test |
  | 1105 | only when X is a ped of a different ped type: **X** is a player → none; can fight → kill criminal (1105) X; else smart flee entity (911) from X with its move state set to **walk** (4) instead of sprint |
  | other | nothing |

### Cop car being stolen (16)

**[V]** (affects ped) / **[D]** (raisers, response). Priority 38. Editable response: no.
- **Raised by** **[D]**, into the **global** event list, with the player and the vehicle: the player
  driving a law-enforcement vehicle (at most every 2000 ms while driving), the player being set in as
  driver of one, and the player getting at one through a door (enter-car steps).
- **Data**: the hijacker; the vehicle.
- **Affects ped**: both exist; the hijacker and the ped are alive; the ped is a cop (ped type 6), sits in
  a vehicle, and that vehicle is the event's vehicle.
- **Response** **[V]** (writer-read): if the hijacker and the vehicle exist and the ped sits in that
  vehicle: event response *leave car (704)* (door 0, no delay). If the **hijacker** is a player, that
  player's wanted level is raised to at least 1.

### Ped entered my vehicle (17)

**[V]** (affects ped, sound level; response: verified) / **[D]** (raisers). Priority 39. Editable response: yes
(decision index 7, `EVENT_PED_ENTERED_MY_VEHICLE`).

- **Raised by:**
  - The enter-car task when the entering ped gets in: every other occupant of the passenger seats
    (not the ped being dragged out, not one with a [?] ped flag) gets it, with the entering ped,
    the vehicle and the door of that occupant's seat.
  - The event scan of a non-player ped in a boat: when the player stands on that boat, the ped gets
    it with the player, the boat, door 10 and the response **preset to 706** (leave car and flee).
- **Data:** the entering ped, the vehicle, a door number.
- **Affects ped:** alive, in a vehicle, that vehicle is the event's vehicle, and the entering ped
  exists.
- **Local sound level:** 60.
- **Response** (event response slot). Nothing if the vehicle or the entering ped is gone or the ped is
  not in a vehicle.
  1. If the vehicle's animation group is 15 (`COACH`, `AT400`), the **standard flee** from the
     entering ped, whatever the response number.
  2. Otherwise an "interesting event" of kind 20 is recorded at the vehicle (the list of things
     nearby peds and the camera may look at), and a delay `d` = random 300–599 ms is drawn.

  | Response | Result |
  |---|---|
  | 200 | No response. |
  | 704 | **Leave car** (704) by the event's door, delay `d`, flags 0, 1. |
  | 706 | **Leave car and flee** (706) from the vehicle's position, by the event's door, delay `d`. |
  | 707 | **Leave car and wander** (707) by the event's door, delay `d`. |
  | 708 | **Scream in car then leave** (708) by the event's door; but if the entering ped is a player and the player is on a mission (the script's on-mission flag variable, script command 0x180, holds 1), leave car and flee as for 706. |
  | 1000 | If the ped **dares to fight** the entering ped: **kill** him; else leave car and flee as for 706. |
  | 1003 | **Destroy car** (1003) of the vehicle. |
  | 1105 | **Kill criminal** the entering ped, unless he is a player (then no response). |
  | other | No response. |

### Revived (18)

**[V]** (affects ped, response; verified) / **[D]** (raiser). Priority 74. Editable response: no.
- **Raised by**: the give-CPR task (102) when it revives the accident's victim, unless the victim has a
  ped flag of unknown role **[?]**; into the victim's own event list. The victim is also recorded in
  the interesting-event list with kind 11 **[?]**.
- **Affects ped**: the ped is not a mission ped and is not alive.
- **Response** **[V]**: health is set to 100; "uses collision" is set; three ped flags (one of them the
  "died through the die task" flag of Dead ped (11)) and one physical flag are cleared **[?]** (roles);
  the ped state is set to 1 **[?]**; every non-partial animation of the ped gets animation flag bit 0
  **[?]**. Event response *get up and stand still (206)*; say task *say (301)* with speech context 179.
  If the ped has neither a primary nor a default task, its default task becomes the wander task of its
  ped type ([tasks-movement.md](tasks-movement.md)).

### Chat partner (19)
**[V]** (affects ped, response) / **[D]** (raiser).
Priority 5. Editable response: no.
- **Raised by:** the standard wander task (see [tasks-movement.md](tasks-movement.md)), when it looks for
  chat partners. Both peds must stand on pavement, run the same wander task, have no partner chat (1204)
  and no "be in couple" (1215) task, have no chat-partner event queued, and agree to chat; the other
  ped must be closer than 10 m, in front of the ped (positive dot product of the ped's forward axis with the
  offset), and the other's forward axis must point toward the ped (dot product with the same offset
  strictly negative), and the line of sight between them
  must be clear. The ped that searches gets the event with the "lead speaker" mark, the other ped gets
  it without. The search does not run while the player drives faster than 0.2 units per frame
  (squared speed above 0.04), and not in the player's special areas. Further gates exist that are not
  described here: a per-ped-type stat gate, a ped already counted with more than 4 partners, and global
  game-state tests **[?]**. **[D]** (verifier confirmed the constants)
- **Data:** the partner ped; "lead speaker" (yes/no).
- **Affects ped:** the ped is alive and the partner still exists.
- **Response:** nothing when the partner is gone or the ped already runs a partner chat (1204) in any
  primary slot except the physical-response slot. Otherwise the game draws one random number from the
  C library generator and does not use it (see [core/random.md](../core/random.md)), then creates
  **partner chat (1204)** with the partner, the lead-speaker mark, distance 0.5, the constants 4, 1 and 0,
  and a zero offset vector.

### Sexy ped (20)
**[V]** (response, affects ped, scanner: verified) / **[D]** (cheat raiser).
Priority 4. Editable response: yes (decision index 8, `EVENT_SEXY_PED`).
- **Raised by:**
  1. The sexy-ped scanner of every ped, at most every 500 ms, 3000 ms after a hit. A ped in a vehicle
     scans only if a mission created it. Candidates are the 16 peds of the ped scanner that are of ped
     type `CIVFEMALE`, have a higher "sexiness" stat than the scanning ped (signed byte compare) and are
     on foot, closer than 100 m (squared distance below 10 000). The nearest such ped in front of the
     scanning ped with a clear line of sight wins. When the scanning ped is a player, every candidate in range
     is also registered as an "interesting event" of kind 9 **[?]** (consumer not traced).
  2. When a cheat (cheat number 45 in the cheat list, see [game/cheats.md](../game/cheats.md)) is active, each
     newly created `PROSTITUTE` ped gets this event aimed at the player, with its response preset to
     1212.
- **Data:** the sexy ped.
- **Affects ped:** the ped and the sexy ped are alive; the ped's look-at is not already aimed at the sexy
  ped; and not when both peds run a task of the same type among partner deal (1202), be in couple
  (1215) and partner greet (1203) (the first of these found in each ped is compared; the search covers sub-tasks and the secondary
  slots too).
- **Response:** by the decision: 200 = no response; **1212** = gang hassle ped (1212) against the sexy ped,
  with the constants 0, 10 000 and 30 000 (ms). Other numbers: no change.

### Sexy vehicle (21)
**[V]** (affects ped, response, raiser: verified).
Priority 3. Editable response: no.
- **Raised by:** the standard wander task when it looks for sexy cars: the first vehicle of the ped's
  vehicle scanner (not its own vehicle) whose handling value ("monetary value") is above 40 000, whose
  health is above 500, closer than 5 m (squared distance below 25), in front of the ped, with a clear line of sight.
- **Data:** the vehicle.
- **Affects ped:** the ped is alive and the vehicle exists.
- **Response:** registers the vehicle as an "interesting event" of kind 8 **[?]**, creates **stand still
  (203)** for 5000 ms (with the constant 8.0), and makes the ped look at the vehicle for 5000 ms (any bone,
  speed 0.25, blend 500 ms, look-at priority 3).

### Ped to chase (25)
**[V]** (affects ped, response, raiser: verified).
Priority 1. Editable response: no.
- **Raised by:** the cop wander task (see [tasks-movement.md](tasks-movement.md)): a ped of its ped scanner
  that is a gang member (`GANG1`–`GANG10`), or a `CRIMINAL` other than the last one it looked at, that
  runs the same wander task, is closer than 10 m, in front of the cop and in sight. The cop gets "ped to
  chase", the other ped gets **Ped to flee (26)** with the cop as source. The cop then does not scan
  again for 30 000 ms.
- **Data:** the ped to chase.
- **Affects ped:** the ped is alive.
- **Response:** if the ped to chase still exists: **seek entity (907)** towards it, with a time limit of
  30 000 ms, re-targeting every 1000 ms, radii 1.0, 2.0 and 2.0 m and both final flags set (meaning on the
  task's page).

### Ped to flee (26)
**[V]** (affects ped, response) / **[D]** (raiser).
Priority 2. Editable response: no.
- **Raised by:** together with Ped to chase (25); the source is the cop.
- **Data:** the entity to flee from.
- **Affects ped:** the ped is alive.
- **Response:** if the entity still exists: the ped says speech context 69 (see the audio pages), then
  **smart flee entity (911)** from it, screaming, safe distance 100 m, no time limit (−1), position check
  every 1000 ms, position-change tolerance 1.0 m.

### Attractor (27)
**[V]** (affects ped, response) / **[D]** (raisers).
Priority 0. Editable response: yes (decision index 9, `EVENT_ATTRACTOR`).
- **Raised by:**
  1. The attractor scanner of every ped not in a vehicle, every 1500 ms (while the ped's simplest active task is "use effect (233)" it does not scan, it only
     re-arms the timer for 3000 ms). It looks at the ped attractors (2D effects of
     type 3, see [formats/dff.md](../formats/dff.md)) of buildings and dummies in the world sectors
     touched by the square of ±15 m round the ped, and at the script-created attractors that the ped's model or ped type may
     use, and picks the best one. If it is the attractor the scanner already reported, nothing happens.
     An attractor of kind 7 gives **Scripted attractor (48)** (only to the ped that attractor is
     reserved for); any other kind gives this event. The scanner remembers the attractor once the
     event is accepted into the ped's queue. **[D]**
  2. The population, when it creates a ped directly at an attractor (no other ped within 0.35 m in 2D,
     the attractor's queue has space): the event is "forced" (below), its response preset to 233, and
     it is handled at once.
  3. The script command 2208 (`0x8A0`), when a ped with a script brain is to use an attractor: the
     event is forced, its response preset to 233. (Without a brain, the command gives the "use effect"
     task as a script task.)
- **Data:** the attractor (a 2D effect), the entity that owns it, and the "forced" flag.
- **Affects ped** (in this order):
  1. The ped is alive.
  2. For type 27 only: the owner entity exists and the attractor is one of the 2D effects of the owner's
     model.
  3. The ped runs no "be in couple (1215)" task in a primary slot other than physical response.
  4. A `COP` ped and type 27: not while the player has a wanted level; only an attractor of kind 5 whose
     script name the cop's model may use (`COPSIT`, `COPLOOK`, `BROWSE` are for cops only; all other
     names are refused to cops).
  5. Not when the ped's active task is "use effect (233)" and the event is not forced.
  6. An attractor of kind 4: only while the weather's rain value is at least 0.2.
  7. A forced event affects the ped now.
  8. Otherwise a random integer 0–99 is drawn (see [core/random.md](../core/random.md)); if it is not
     below the attractor's first chance byte (the IDE field `i1` **[?]** pairing), the event does not
     affect the ped. A second random integer 0–99: if it is not below the second chance byte (`i2`
     **[?]**), the event affects the ped. Otherwise the event does not affect the ped, and the ped (if
     its look-at is free) looks at the attractor's world position for a random 2000–3999 ms (speed
     0.25, blend 500 ms, look-at priority 3).
- **Response** (shared with 48): for type 27 nothing if the owner entity is gone. By the decision:
  200 = no response; **233** = **use effect (233)** with the attractor and its owner, if the attractor
  still has space (otherwise no response). Other numbers: no change.

### Vehicle to steal (28)
**[V]** (response, affects ped: writer-read; criminal-wander raiser: verified) / **[D]** (police raiser).
Priority 7. Editable response: no.
- **Raised by:**
  1. The criminal wander task: the nearest vehicle of its vehicle scanner that the criminal could steal;
     after a find the task waits 30 000 ms before the next scan (set before the roll), and raises the
     event with chance 0.2 (a uniform random number below 0.2).
  2. The police pursuit task of a cop in a car, when its next step would be "enter car as driver (701)":
     the cop raises the event for its own current vehicle and scratches its head meanwhile.
- **Data:** the vehicle.
- **Affects ped** (in this order): the ped is alive; the vehicle exists; not while the player runs "enter
  car as driver (701)" in the primary slot with a target car (any car); if the vehicle is the player's
  current vehicle: not while the player is on a mission (the script variable named by script command
  384 equals 1) and not while a player-pad state bit is set **[?]**; then yes for a `CRIMINAL` that is
  not in this vehicle, yes for a `COP` that is in this vehicle, no for anybody else.
- **Response:** nothing when the ped is in a vehicle or the vehicle is gone; otherwise **steal car (702)**.

### Vehicle threat (30)

**[V]** (writer-read). Priority 19. Editable response: yes (decision index 10, `EVENT_VEHICLE_THREAT`).

- **Raised by:** nothing. The event's constructor is never called; the event type exists only in the
  decision files. **(dead in the original)**
- **Affects ped:** alive. **Response:** none in the handler.

### Gun aimed at (31)

**[V]** (affects ped, priority rule; response: verified) / **[D]** (raisers).
Priority 50. Editable response: yes (decision index 11, "gun aimed at").

- **Raised by:** the **player** only, when he aims a weapon that is not melee at a ped: free-aim
  target updates (only with weapon flag 1 of the current skill, and when the target can see the
  player), lock-on target switches (fire type not melee), and the on-foot weapon control (fire
  type 1, target sees the player). Not raised when the target's active primary task is "react to
  gun aimed at (601)". The player says speech 176 unless the weapon type is 23. If the target
  belongs to a group, the event is wrapped in a **group event (47)** for that group (unless the
  player is in the same group, see [ai/groups.md](groups.md)); else it goes to the target.
- **Data:** the aiming ped.
- **Affects ped:** accepted when all hold: the ped is not a player; its active task is not
  "react to gun aimed at (601)"; there is an aimer; the aimer's position is in the ped's seeing
  range; the ped is alive; the ped is not in the aimer's group; and it is not a passenger in a
  vehicle that has a driver. When accepted and the ped is a cop, a crime of kind 22 by the player is
  reported ([ai/wanted.md](wanted.md)). **[V]**
- **Priority rule:** when the aimer is the player: against an event from the same source, the
  plain comparison; against damage (9), hate (36) or respect (39) it wins; else the plain
  comparison. When the aimer is not the player: the plain comparison. **[V]** (writer-read)
- **Response:** players do nothing. X = the aimer.
  1. If the ped's active task is flee entity (909) or flee point (908): event response = flee
     entity (909) from X (60 m, 1 000 000 ms, 1000 ms, 1.0 m). If it is smart flee entity (911) or
     smart flee point (910): smart flee entity (911) from X (no scream). Stop.
  2. A random ped (not script-created) on foot whose current weapon is **not** melee, aimed at by a player
     it is not friendly with, gets response number **1000** whatever the decision maker chose.
  3. By response number:

  | Response | Result |
  |---|---|
  | 200 | none |
  | 258 / 261 / 262 | use the closest free scripted attractor, walking / running / sprinting |
  | 412 | cower (412): the animation `Cower` (group 0, animation 143, blend 4.0) |
  | 413 | hands up (413) for 5000 ms |
  | 415 | duck (415) for 5000 ms, unless the ped already has a duck task |
  | 427 | duck (415) for 38 527 ms |
  | 601 | react to gun aimed at (601) X |
  | 726 | driver of its vehicle: drive away from the scene; else as 911 |
  | 909 | flee entity (909) from X |
  | 911 | "flee cops" flag and X is a cop: flee by any means (927); else smart flee entity (911) |
  | 927 | flee by any means (927) from X |
  | 1000 | can fight: kill ped on foot (1000) X; else flee entity (909) from X |
  | 1028 | kill ped on foot, stealth (1028) X |
  | 1105 | X is a player: none; can fight: kill criminal (1105) X; else flee entity (909) |

### Script command (32)
**[V]** (affects ped, priority rule, priority, validity: writer-read; response: verified) / **[D]** (raisers).
Priority: computed (see below). Editable response: no.
- **Raised by:** every place that hands a ped a task "as a script would": the script task commands
  (see [script/commands.md](../script/commands.md)), a ped joining a group (the player's recruiting, the
  gang leader's recruiting), entry/exit transitions, gang wars, pickups, conversations, the population,
  the simple bike AI, the car-drive and hold-entity tasks, and clearing a ped's tasks. A ped that is
  not a player and is in a group gets a script task through its group instead (see
  [groups.md](groups.md)).
- **Data:** the task, the target primary slot (primary or default), "affects dead peds" (yes/no).
- **Priority:** 75 when it affects dead peds; else 71 when the task is "run named anim (401)" with its
  second state bit set **[?]**, or "simple die (212)", "swim (1304)", "use mobile phone (1600)" or
  "complex die (217)"; else 53.
- **Affects ped:** the ped is alive, or the event affects dead peds.
- **Priority rule:** an event that affects dead peds takes priority over Death (10) and Damage (9)
  always; otherwise by priority (equal wins).
- **Validity:** when asked for a ped: valid while that ped is alive, whatever its age; without a ped:
  the general rule.
- **Response:** the task already in the target slot is asked to abort **urgently**. If it refuses, it is
  asked to abort **leisurely**, and the event is put back into the ped's event queue (the script's task
  status record follows the new queue entry). If it agrees (or the slot is empty), **one** event-response
  task is removed (the temporary one if there is one, else the non-temporary one) and a copy of the task becomes the task of the target slot (the script's task
  status record follows the new task). The handler's own event response stays empty.

### In air (33)

**[V]** (affects ped, response) / **[D]** (raiser). Priority 61. Editable response: no.
- **Raised by** **[D]**: the per-ped event scan: when the ped is not standing and (its in-air scan flag is
  set, or the *no-ground test* says there is no ground). When it is standing and the flag is set, the
  flag is cleared, unless the ped's current event is In air (33).
  *No-ground test*: false when the ped is in a vehicle, or (when it has an active task) is swimming, using
  a jet pack, or its simplest task is *climb (254)*. A vertical line from the ped's position down 1.5 m
  is tested against the world; if nothing is hit and the active task is not *jump (211)*, a sphere of
  radius 0.15 m centred 1 m below the ped is tested too. No ground = nothing found.
- **Affects ped**: not when the active task is *use swat rope (108)*, *dive from attached entity and get
  up (513)* or *in air and land (240)*; not when the simplest task is *fall (207)*; not when the ped
  touches something (has a collision entity), does not use collision, or is attached; the no-ground test
  must hold; the ped is alive.
- **Response** **[V]** (writer-read): nothing when the ped is standing; else event response *in air and
  land (240)* with both parameters 0.

### Vehicle died (35)

**[V]** (affects ped, response; verified) / **[D]** (raiser). Priority 72. Editable response: no.
- **Raised by** **[D]**: a vehicle being blown up: every occupant (driver and passengers) gets one in its
  own list. (Each occupant is also registered as a kill by the player with damage type 51, unless a
  two-player game runs.)
- **Data**: the vehicle; "an occupant is leaving".
- **Affects ped**: the ped is alive. Unless "an occupant is leaving" is already set, it is set when the
  ped has an active *leave car (704)* task; when it is still not set and the ped is not in a vehicle, no.
  The vehicle exists and is the ped's vehicle.
- **Response** **[V]**: if the vehicle exists: a physical flag of unknown role **[?]** is set and the ped's
  health set to 0. A ped in a bike or a quad gets the Knock off bike (8) response. Others get event
  response *die (217)*: damage type 51, animation `KO_shot_front`, blend 4.0.

### Acquaintance ped: hate (36)

**[V]** (affects ped, priority rule; acquaintance-scanner raiser and response: verified) / **[D]** (other raisers). Priority 26. Editable response:
yes (decision index 12, `EVENT_ACQUAINTANCE_PED_HATE`). Can be interrupted by the same event: yes.

- **Raised by:**
  - The acquaintance scanner (framework; acquaintances: [peds/ped.md](../peds/ped.md)) for a ped the
    scanning ped hates and **can see**: the sight test with lights returns a positive value. A
    negative value (seen, but badly lit) raises **hate, badly lit (63)** instead; zero raises
    nothing. If the "peds hate the player" cheat (flag 15, [game/cheats.md](../game/cheats.md)) is
    off and not (the player is in the special area below and the pair passes the special-area test),
    the event is added normally. Otherwise the response is forced: a ped not in a group gets it
    with response **preset to 1000** (kill); a ped in a group has it added to its **group** with
    response preset to 1502 ([groups.md](groups.md)).
    - *Special area*: the player is not in an interior, is below height 950, and either the cheat
      flag 69 is on, or a global switch is on and the player is inside x 1620–2824 / y −2178…−1067
      or x 157–1630 / y −1950…−1192.
    - *Special-area test* for a scanning ped and the hated ped: false if the scanning ped is a cop or
      of ped type 18 or 19, is a player, is a mission ped, or is in the player's group; if the hated
      ped is a player: true unless the scanning ped respects him; if the hated ped's group leader is
      a player: true unless the scanning ped respects that leader. (Remaining cases: [D], see
      provenance.)
  - The collision scanner: when a non-player ped bumps into a player (or is bumped by one) and hates
    the player's ped type, it gets this event about the player (besides the collision event).
  - The "peds attack each other" cheat (flag 14) when switched on: every non-player ped gets it
    about the closest ped in its scanner range, response preset to 1000; peds created later while
    the cheat is on get it about the nearest ped in the pool (preset 1000).
  - The "peds hate the player" cheat (flag 15) when switched on, and every ped created while it is
    on (except players): about the player, response preset to 1000 when switched on.
  - The police: a cop chasing a criminal (kill criminal task) gives its partner the event about the
    criminal (preset 1105), the criminal the event about the cop (preset 1000), and the criminal's
    vehicle occupants events with preset 704 (leave car); the road-block / police car setup gives the
    police driver the event about a wanted driver (preset 1105) ([tasks-combat.md](tasks-combat.md),
    [wanted.md](wanted.md)).
- **Data:** the acquaintance ped (the source).
- **Affects ped:** the acquaintance ped exists, the ped is not on fire, both are alive, and they are
  not in the same group.
- **Priority rule** (all acquaintance events 36–39, 63, 72): against an event of another type, by
  priority (≥). Against the same type: it takes priority only when its ped is a player and the other
  event's ped is not.
- **Response** (event response slot; shared with dislike 37). Nothing when the acquaintance ped is
  gone. X = the acquaintance ped.

  | Response | Result |
  |---|---|
  | 200 | No response. |
  | 244 | **Use sequence** (the ped's next event-response sequence, if one is set and not empty). |
  | 258 | **Use closest free scripted attractor** (258). |
  | 261 | The same, running (261). |
  | 262 | The same, sprinting (262). |
  | 412 | **Cower** (the cower animation task). |
  | 413 | **Hands up** for 5000 ms. |
  | 415 | **Duck** for 5000 ms, unless a duck is already in the duck slot. |
  | 427 | **Duck** for 38 527 ms (no check). |
  | 704 | If the ped is in a vehicle: **leave car** (704) (door 0, no delay, flags 0, 1). |
  | 909 | **Flee entity** (909) from X: no scream, 60 m, 1 000 000 ms, check every 1000 ms, tolerance 1.0 m. |
  | 911 | Wanted criminal facing a cop → the **wanted criminal's flee**; else the **standard flee**, made a **walking flee** when the event is a dislike (37). |
  | 927 | The **wanted criminal's flee**. |
  | 933 | **Seek entity aiming** (933) at X, distances 10 m and 5 m. |
  | 940 | The **walking flee** (no null check: **(original bug)** a failed allocation is written through). |
  | 1000 | **Dares to fight** X → **kill** X; else wanted criminal facing a cop → wanted criminal's flee; else in a vehicle as its driver → **driver's flee**; else the standard flee. |
  | 1023 | As 1000, the kill having a 10 000 ms time limit. |
  | 1024 | Dares to fight → sets a [?] ped flag (read by the destroy-car tasks) and **kill** X; else wanted criminal facing a cop → wanted criminal's flee; else standard flee. |
  | 1029 | As 1024 with a second [?] ped flag. |
  | 1020 | **Gun control** (1020) at X, 10 000 ms (options 0, 0, 0, 1). |
  | 1022 | Only for a passenger (in a vehicle, not its driver) that runs a **car drive** task (709) and holds an instant-hit weapon (fire type 1): range = max(weapon range, the ped's field-of-view range + 5.0); if X is nearer than that range, **gang drive-by** (1022) at X with that range, 90, 8, 0; else no response. |
  | 1028 | **Kill ped on foot stealth** (1028) of X. |
  | 1030 | In a vehicle: a sequence of **kill** X then **car drive wander** (vehicle, style 0, speed 10). On foot: **kill** X. |
  | 1105 | X is a player → no response; else **kill criminal** X with the second argument 1. |
  | other | No response. |
- Inside a group, the group's decision maker can answer with a group response ([groups.md](groups.md)).

### Acquaintance ped: dislike (37)

**[V]** (affects ped, priority rule; acquaintance-scanner raiser and response: verified) / **[D]** (other raisers). Priority 24. Editable response:
yes (decision index 13, `EVENT_ACQUAINTANCE_PED_DISLIKE`). Can be interrupted by the same event: yes.

- **Raised by:** the acquaintance scanner for a disliked ped; and the standard wander task of a ped
  not in a group, about a ped among its 16 scanned peds that is within 5 m (squared distance < 25) of
  the ped's next wander node (1 m above it), on the same side of the node as the ped, and that is in
  a group with at least one follower; response **preset to 940** (walking flee).
- **Data, affects ped, priority rule:** as hate (36).
- **Response:** as hate (36); the only difference is the walking flee for response 911.

### Acquaintance ped: like (38)

**[V]** (affects ped, priority rule; response: verified). Priority 22. Editable response: yes
(decision index 14, `EVENT_ACQUAINTANCE_PED_LIKE`). Can be interrupted by the same event: yes.

- **Raised by:** the acquaintance scanner for a liked ped.
- **Data, affects ped, priority rule:** as hate (36).
- **Response** (event response slot; shared with respect 39):

  | Response | Result |
  |---|---|
  | 200 | No response. |
  | 258 | **Use closest free scripted attractor** (258). |
  | 261 / 262 | The same, running / sprinting. |
  | 1309 | **Prostitute solicit** (1309) of the acquaintance ped, unless the ped already has that task or is in a vehicle. |
  | other | No response. |

### Acquaintance ped: respect (39)

**[V]** (affects ped, priority rule; acquaintance-scanner raiser and response: verified) / **[D]** (other raisers). Priority 23. Editable response:
yes (decision index 15, `EVENT_ACQUAINTANCE_PED_RESPECT`). Can be interrupted by the same event: yes.

- **Raised by:** the acquaintance scanner for a respected ped; and the prostitute's wander task,
  every 2000 ms when no cop is among its 16 scanned peds: about each scanned **player** in a vehicle
  (not the player who last used this ped) whose vehicle's handling value exceeds a random 0–50 000,
  moves slowly (speed × 50 squared below 4) and passes a further [?] test; response **preset to 1309**
  (solicit).
- **Response:** as like (38).

### Vehicle damage, weapon (41)

**[V]** (affects ped, sound level, source, crime; response: verified) / **[D]** (raisers). Priority 49.
Editable response: yes (decision index 16, `EVENT_VEHICLE_DAMAGE_WEAPON`).

- **Raised by** (each sends one event to the driver and one to every passenger):
  - A vehicle losing health to a damager that is a ped, while the vehicle is player-controlled,
    simple or physics (status 0, 2 or 3), with the weapon type of the damage
    ([vehicles/damage.md](../vehicles/damage.md)).
  - A bullet bursting a tyre, when the shooter is a ped ([weapons/firing.md](../weapons/firing.md)).
  - A melee hit on a vehicle (weapon type 5 in the event) ([tasks-combat.md](tasks-combat.md)).
  - A ped fleeing by any means that picks a vehicle to take: each non-player occupant gets it with
    weapon type 22 and response **preset to 706** (leave car and flee) **[D]**.
- **Data:** the vehicle, the attacker (an entity), the weapon type.
- **Source entity:** the attacker; when the attacker is a vehicle with a driver, its driver.
- **Affects ped:** alive, the attacker exists, the ped is in the event's vehicle, and it is not a
  passenger of a vehicle that has a driver (only the driver reacts when there is one).
- **Local sound level:** 55.
- **Crime:** a crime when the attacker is a player ped, or a vehicle whose driver is the player;
  reported (crime 8, at the attacker's position) only when the reporting ped is a cop.
- **Response** (event response slot; shared with 73). Nothing unless the ped is in the event's
  vehicle. X = the attacker.

  | Response | Result |
  |---|---|
  | 244 | **Use sequence** (as for 36). |
  | 706 | **Leave car and flee** (706) from the vehicle's position (door 0, no delay). |
  | 726 | The ped drives → **driver's flee**; else the **standard flee** from its vehicle. |
  | 729 | X is a ped or a vehicle: if the source is the player, the player is on a mission, the ped is a random ped and the weapon type is 49, the **driver's flee**; else **car drive mission kill ped** (729) of X with the ped's vehicle. |
  | 1000 | X is a ped the ped does **not dare to fight** → driver's flee if it drives, else standard flee from its vehicle. Else X a ped → **kill** X; X a vehicle → **kill** its driver. |
  | 1031 | **Road rage** (1031) against X (a ped) or X's driver (a vehicle). |
  | 1105 | X a ped: not a player → **kill criminal** X; X a vehicle: its driver not a player → **kill criminal** the driver (also when there is no driver **[?]**). |
  | other (incl. 200) | No response. |
- Inside a group: group responses ([groups.md](groups.md)).

### Special (42)
**[D]** (dead in the original).
Priority 52. Editable response: yes (decision index 17, `EVENT_SPECIAL`).
- **Raised by:** nothing. The event's constructor is never called in this executable; the decision files
  can still hold a decision for it. **[V]** (no reference to the constructor in the executable)
- **Affects ped:** always.
- **Response (dead):** by the decision, against the player: 704 leave car, 707 leave car and wander,
  706 leave car and flee the player's position (if in a vehicle), 1000 kill the player on foot, 726
  drive away (flee scene, no vehicle given), 910 smart flee from the player's position (1000 m, 100 000
  ms), 911 smart flee the player (the global flee defaults: 60 m, 1 000 000 ms, 1000 ms, 1.0), 1101 arrest
  the player, 258/261/262 use the closest free scripted attractor (walk/run/sprint); 200 and 1105 = no
  response.

### Got knocked over by car (43)

**[V]** (affects ped, sound level, source; response: verified) / **[D]** (raiser). Priority 37. Editable
response: yes (decision index 18, `EVENT_GOT_KNOCKED_OVER_BY_CAR`).

- **Raised by:** the damage response ([Damage (9)](#damage-9)) when a ped not in a vehicle is hit
  with weapon type 49, 50 or 54 and falls (fall and get up, 500 ms for a player, 1000 ms otherwise):
  if the damager is a vehicle, or a ped in a vehicle (then its vehicle), the ped gets this event.
- **Data:** the vehicle.
- **Source entity:** the vehicle's driver (none if no driver).
- **Affects ped:** the vehicle exists, the ped is not a player, and it is alive.
- **Local sound level:** 55.
- **Response** (event response slot). D = the vehicle's driver.

  | Response | Result |
  |---|---|
  | 200 | No response. |
  | 911 | The **standard flee** from D, or from the vehicle when it has no driver. |
  | 1000 | With D: **dares to fight** D → **kill** D; else the standard flee from D. |
  | 1105 | With D not a player: **kill criminal** D; a player: no response. |
  | other | No response. |

### Potential walk into object (44)
**[V]** (priority, response; affects ped: verified) / **[D]** (raiser). Priority 27. Editable response: yes
(decision index 19, "potential walk into object"), but the handler ignores the decision maker's
choice. Temporary.
- **Raised by:** the object potential-collision scan, every **500 ms**, for a non-player ped whose
  simplest task is a go-to-point with a move state other than still **[D]**: the closest scanned
  object within **7.5 m** (squared 56.25) that uses collision and lacks two object flags ([?] roles),
  whose vertical extent (bounding-sphere centre ± radius) overlaps the ped's z ± 1, when the go-to
  line from the ped crosses the object's outline with a length > 0.5 and the line from 0.75 below the
  ped's position to the target is blocked by the object's collision model.
- **Data:** the object; the move state of the go-to task.
- **Affects ped** **[V]**: not a player, alive, object exists, move state not still (1), the ped is
  not attached, the object is not attached to this ped, the object is not fixed (physical flag as in
  (5)); its collision bounding box is at least 0.01 in each of x, y, z; and the active event-level
  task is not "avoid entity (939)" for this object nor "walk round object (510)" for this object.
- **Priority rule:** always takes priority **[V]**.
- **Response** **[V]**: nothing if the object is gone, the ped is in a vehicle, the move state is
  still (1), or the simplest task is not a go-to (900/926); else "walk round object (510)" round the
  object with the move state, toward the go-to target.

### Car upside down (45)

**[V]** (affects ped, response) / **[D]** (raiser). Priority 18. Editable response: no.
- **Raised by** **[D]**: the car-drive task (709): while the vehicle is upside down, the driving time is
  summed; when the ped is the group leader or in no group and more than 2000 ms have passed, the event
  goes into the ped's own list (each scan after that). Other occupants get no event, but say speech
  context 34 when the player is in the same vehicle.
- **Data**: the vehicle. **(original bug)** Removing the event adds a reference to the vehicle instead of
  removing one ([core/entities.md](../core/entities.md) *References*).
- **Affects ped**: not a player; the ped's "reacts to car upside down" flag is set (on by default; script
  command 2550 switches it); the ped is in a vehicle; a mission ped only when the vehicle is not a boat;
  the vehicle's class is not bike and not class value 2. **(original bug)** No vehicle has class value 2
  (quads have the car class), so quad riders are not excluded. The ped is alive.
- **Response**: if the ped is in a vehicle and it is the event's vehicle: event response *leave car
  (704)*, door 0, delay random in 100–400 ms ([core/random.md](../core/random.md)).

### Potential walk into fire (46)

**[V]** (raiser, data; affects ped and response: verified).
Priority 31. Editable response: yes (decision index 20).

- **Raised by:** the nearby-fire scanner of every ped, every 100 ms: it looks up the nearest fire
  (see [weapons/fire.md](../weapons/fire.md)); when the ped has an active task that is not
  "walk round fire (514)", its simplest task is a go-to task, and the fire is less than 4 m away
  (distance² < 16) with |Δz| < 2 m, the event goes to that ped.
- **Data:** fire position, fire size, the go-to task's move state, and an avoid radius: 0.7 m for
  a fire size below 1, 1.0 m below 2, else 1.5 m; plus 0.35 m.
- **Affects ped:** alive; move state not 1; its simplest task is a go-to task; and the segment from
  the ped's position to the go-to target crosses the sphere of the avoid radius around the fire.
- **Response:** nothing unless the simplest task is a go-to task. By response number: 200: none;
  514: **walk round fire (514)** with the event's move state, fire position, radius and the go-to
  target; 908: **flee point (908)** from the fire, no scream, 60 m, 1 000 000 ms; 910:
  **smart flee point (910)** from the fire, 60 m, 1 000 000 ms.

### Group event (47)
**[V]**.
Priority 41. Editable response: no.
- **Raised by:** every event meant for a ped group: the code wraps the inner event together with the
  ped that caused it and adds it to the group's event list (see [groups.md](groups.md)); also the
  delayed group events, when their time comes and the ped's group is still active.
- **Data:** the ped, the inner event.
- **Affects ped:** never (it is not a ped event).
- **Affects group:** the group has the ped as a member.
- **Sound level:** 100.
- **Response:** none per ped. The group's own handler chooses a group response by the inner event's type
  (types 7, 9, 15, 20, 31, 36/37, 38/39, 41/73, 54, 55, 57, 71/76, 72, 75, 77, 90, 92; all other inner
  types give no group response). See [groups.md](groups.md).

### Scripted attractor (48)
**[V]** (affects ped, response) / **[D]** (raiser).
Priority 0. Editable response: yes (decision index 21, `EVENT_SCRIPTED_ATTRACTOR`).
- **Raised by:** the attractor scanner, for an attractor of kind 7 reserved for this ped (see
  Attractor (27)).
- **Data, affects ped, response:** as Attractor (27), except that the checks marked "type 27 only"
  (owner entity present, effect belongs to the owner's model, the cop rules) are skipped. The event is
  never forced.

### Shot whizzed by (49)

**[V]** (raisers, same-event interrupt; affects ped and response: verified).
Priority 36. Editable response: yes (decision index 22, "shot fired, whizzed by"). It is a variant
of gun shot (15): same data, priority rule and sound level.

- **Raised by:** with the gun shot (15), into the global event list, for instant-hit and
  shotgun-type fire and the sniper shot (whose whizz line is 40 m long). Silent: weapon type 23
  only for instant-hit fire; 17 and 23 for the others.
- **Affects ped:** not a player and alive. With d = the unit vector from the shot's start to its
  end and t = d · (ped − start): rejected when t ≤ 0 (the ped is behind the shooter). The closest
  point is start + t·d; accepted when the **horizontal** (x, y) distance from the ped to it is below
  2 m (squared distance < 4). The end point does not limit t: a ped beyond the end of the line is
  still affected.
- **Can be interrupted by the same event:** yes **[V]**.
- **Response:** nothing without a shooter. 200: none. 311 (duck while shots whizzing): if the
  ped's simplest task is a duck (415) that counts whizzing shots, or else the ped's duck secondary
  task counts them, that duck is told of the shot and there is no new task; otherwise the event
  response becomes **duck (415)** of control type 1 for a random 3000–5000 ms with whizz parameter
  1000. Other values: nothing.

### Low anger at player (50)

**[V]**. Priority 33. Editable response: yes (decision index 23, `EVENT_LOW_ANGER_AT_PLAYER`).

- **Raised by:** the ped's mental state update (each intelligence update): anger at the player goes
  from at most 3 to 4–6. **[D]** (raiser)
  The anger counter rises by 1 when the player bumps the ped (collision scanner) or by 2 when the
  player's vehicle threatens to run it over (12) or hits it; an increase is accepted at most once per
  3000 ms. **[D]**
- **Affects ped:** alive.
- **Response** (event response slot; X = the player):

  | Response | Result |
  |---|---|
  | 200 | No response. |
  | 911 | Standard flee from the player (move state sprint). |
  | 1000 | **Kill** the player. |
  | 427 | **Duck** for 57 599 ms. |
  | other | No response. |

### High anger at player (51)

**[V]**. Priority 34. Editable response: yes (decision index 24, `EVENT_HIGH_ANGER_AT_PLAYER`).

- **Raised by:** the mental state update when anger rises above 6 from at most 6 (also straight from
  at most 3). **[D]** (raiser)
- **Affects ped:** alive. **Response:** as low anger (50).

### Health really low (52)

**[V]** (affects ped, response; raiser: verified). Priority 69. Editable response: yes
(decision index 25, `EVENT_HEALTH_REALLY_LOW`).

- **Raised by:** the mental state update. Health is kept as one unsigned byte: the ped's health
  converted to an integer, low 8 bits. On foot: previous ≥ 50 and now < 10, or previous 10–49 and now
  < 10. In a vehicle the code tests the vehicle's health, also kept as one byte, against 600 and 300,
  which a byte never reaches: **no health event is ever raised while the ped is in a vehicle
  (original bug)**.
- **Affects ped:** alive.
- **Response** (event response slot): 200 → no response; 513 → **dive from attached entity and get
  up** (513) with a zero direction; other → nothing.

### Health low (53)

**[V]** (affects ped, response; raiser: verified). Priority 68. Editable response: yes (decision index
26, `EVENT_HEALTH_LOW`).

- **Raised by:** the mental state update, on foot: previous health ≥ 50 and now 10–49 (byte values as
  in 52). Never in a vehicle **(original bug)**.
- **Affects ped:** alive. **Response:** as health really low (52).

### Leader entered car as driver (54)
**[V]** (overrides, group test: verified) / **[D]** (raisers).
Priority 46. Editable response: yes (decision index 27).
- **Raised by:** (as a group event, 47) the enter-car task when a group leader starts to enter a car as
  driver, the task that puts a ped into the driver's seat, and script commands.
- **Data:** the vehicle.
- **Affects ped:** never.
- **Affects group:** the vehicle exists, the group's "members enter the leader's vehicle" setting is
  on, and at least one member (empty member places are skipped) is not in a vehicle, or is in another
  vehicle, or runs "leave car (704)" (searched in all slots and sub-tasks).
- **Priority rule:** takes priority over any event. **Can be interrupted by the same event:** yes.
- **Response:** group only (see [groups.md](groups.md)).

### Leader exited car as driver (55)
**[V]**.
Priority 47. Editable response: yes (decision index 28).
- **Raised by:** (as a group event) the leave-car task when the driver is its group's leader, the
  knock-off-bike response, and the enter-car task's later steps.
- **Data:** none.
- **Affects ped:** never.
- **Affects group:** at least one member is in the leader's vehicle, or runs "enter car as passenger
  (700)" or "enter car as passenger, wait (718)" in a primary slot other than physical response.
- **Priority rule:** takes priority over any event.
- **Response:** group only.

### Potential walk into vehicle (56)
**[V]** (priority; affects ped: verified; response, writer-read) / **[D]** (raiser). Priority 29.
Editable response: yes (decision index 29, "potential walk into vehicle"), but the handler ignores the
decision maker's choice. Temporary.
- **Raised by:** the vehicle potential-collision scan, every **500 ms**, while the ped's simplest
  task is a go-to-point **[D]**: the closest vehicle of the ped's vehicle scan, when the ped lies
  between the planes of the vehicle's front and back faces (within 0.5 of both), within **5 m** (10 m
  for vehicle kind 6, train [?]) of the vehicle's position unless a [?] ped flag skips the distance
  test, and the go-to line crosses the vehicle's outline with a length > 0.5.
- **Data:** the vehicle; the move state of the go-to task.
- **Affects ped** **[V]**:
  1. A player is accepted only while entering a car (task 701 active) or walking to a point.
  2. Rejected if dead, in a vehicle, or the move state is still (1).
  3. If "walk round car (508)" is active: rejected; when the event's vehicle tows or is towed by that
     task's vehicle, the walk-round task is first switched to the event's vehicle (keeping its side).
  4. Rejected if attached, no vehicle, or the vehicle's kind is −1, 7 or 8 ([?] kinds).
  5. The target is the simplest task's target when it is exactly a go-to-point (900; a 926 gives no target), or, while entering a car (701), the car-entry
     target, which overrides the go-to target (rejected when the event's vehicle is that car and of
     kind 4). Without either: accepted.
  6. Rejected when the nearest outline point to the ped and the target lie on the same side of the
     vehicle's outline; else accepted.
- **Priority rule:** always takes priority **[V]**.
- **Response** **[V]**: nothing if there is no vehicle, the ped is in a vehicle, the simplest task is
  not a go-to, or the move state is still (1); else "walk round car (508)" round the vehicle with the
  move state (run (6) when the ped is in a group), toward the go-to target, "going for a car door" from
  the ped's intelligence, side 0.

### Leader quit entering car as driver (57)
**[V]**.
Priority 48. Editable response: no.
- **Raised by:** (as a group event) the enter-car task when the leader stops entering as driver.
- **Affects ped:** never.
- **Affects group:** the group's current event is a group event whose inner event is Leader entered
  car as driver (54).
- **Priority rule:** takes priority over any event.
- **Response:** group only.

### On fire (58)

**[V]** (affects ped, response, sound) / **[D]** (raiser). Priority 66. Editable response: no. Sound level 60.
- **Raised by** **[D]**: the per-ped event scan, while the ped burns: added when the ped is a player, has no
  simplest task, or its simplest task agrees to stop for it (urgent abort). Otherwise a damage event
  (damage type 37, 5 damage, torso) by the fire's starter is generated instead.
- **Affects ped** (writer-read): the ped burns; it is not fire-proof; the active task is not *on fire
  (250)*; the partial-animation secondary task is not *player on fire (255)*; the ped is alive.
- **Response** (writer-read): a non-player gets event response *on fire (250)*. A player gets the
  partial-animation secondary task *player on fire (255)*, if that slot is empty.

### Fire nearby (59)

**[V]**. Priority 17. Editable response: yes (decision index 30).

- **Raised by:** the nearby-fire scanner (above), every 100 ms, when the nearest fire is less than
  20 m away (distance² < 400) with |Δz| < 2 m.
- **Data:** the fire's position.
- **Affects ped:** alive and not already running "extinguish fires (604)".
- **Priority rule:** it always wins against the current event, whatever its priority.
- **Response:** 200: none; 604: **extinguish fires (604)** (verified).

### Sound loud (61)

Listed in the event list file (decision index 31) but no event of this type exists in the exe:
decision tables may hold a line for it, it is never raised.

### Sound quiet (62)

**[V]** (same-event interrupt, sound level; affects ped and response: verified) / **[D]** (raisers).
Priority 8. Editable response: yes (decision index 32).

- **Raised by:** into the global event list, with the source entity's position at that moment and
  the current time: a ped's footsteps (level 30 + (f − 1)·20 or 30 + (f − 1)·15 from a footstep
  loudness f above 1.1 or 1.5, or 55 / 65 when sprinting) [D]; a ped's collision with things (40,
  or 30 for a soft hit; at most one each 1000 ms, 2000 ms for spinning vehicles); the player's jump
  (45) and climb (50); landing after a fall (55 or 70; 60 or 75); a missed melee swing by the player
  (40); dropping a held object (60); car doors (60 opening, 120 slamming) and train doors (120 / 60).
- **Data:** source entity, sound level (dB), start time, position.
- **Sound level at the ped** (the rule all events with a sound level use): 0 when the event's level is 0;
  else L = level − 10 · log10(d²) − d / 100, d = max(1, distance) in metres, where the distance is
  from the event position to the ped for this event type, from the source entity for other types,
  and 1000 m when another type has no source. d² is rounded to single precision before the
  logarithm.
- **Affects ped:** not a player, alive, has a source; L ≥ 30. If the ped's current event is also a
  sound quiet event from the same source: accepted when this one started at least 2000 ms later and
  its position differs by at least 1 m (squared distance ≥ 1); else rejected when it is less than 3 dB louder than the
  current one at the ped.
- **Can be interrupted by the same event:** yes. **Sound level:** the event's level.
- **Response:** nothing without a source. 200: none. 935: **investigate disturbance (935)** at the
  event position, of the source entity.

### Acquaintance ped: hate, badly lit (63)

**[V]**. Priority 25. Editable response: yes (decision index 33,
`EVENT_ACQUAINTANCE_PED_HATE_BADLY_LIT`). Can be interrupted by the same event: yes.

- **Raised by:** the acquaintance scanner, when the hated ped is seen only badly lit (see 36); with the
  time and the hated ped's position.
- **Data:** the acquaintance ped, the time it was raised, a position.
- **Affects ped:** as hate (36); and if the event the ped is responding to now (the temporary one, else
  the non-temporary one) is also a badly-lit hate with the same source, the new event is accepted only
  when it is at least 2000 ms newer and its position is at least 1 m (squared distance ≥ 1.0) from the
  old one.
- **Priority rule:** as 36.
- **Response** (event response slot): 200 → no response; 935 → **investigate disturbance** (935) at
  the event's position, about the acquaintance ped; other → nothing.

### Hit by water cannon (64)

**[V]** (affects ped, sound, response; verified) / **[D]** (raiser). Priority 64. Editable response: no. Sound level 55.
- **Raised by** **[D]**: the water cannon: a ped (using collision) within √5 m of a live jet point gets one
  into its own list, with the point and the point's velocity; the cannon code also pushes the ped.
- **Data**: the hit point; the jet's velocity.
- **Affects ped**: alive, and the active task is not *fall and get up (208)*.
- **Response** **[V]**: the ped says speech context 344. Event response *fall and get up (208)*, the fall
  animation from the side of the ped that faces the jet (0 front → `KO_skid_front`, 1 → `KO_spin_R`,
  2 → `KO_skid_back`, 3 → `KO_spin_L`), down time 0. A move force (0, 0, 2 × time step) is applied. Then
  the horizontal speed becomes vx' = (vx + 0.6·jx) × 0.5, vy' = (vy + 0.6·jy) × 0.5 (j = jet
  velocity) and, when its length is above 0.2, is scaled down to 0.2.

### Seen panicked ped (65)

**[V]** (affects ped; response: verified) / **[D]** (raiser).
Priority 13. Editable response: yes (decision index 34).

- **Raised by:** a fleeing ped, into the global event list: the flee-entity task (909) each time it
  re-targets because the entity moved more than its tolerance since the last check; the smart
  flee-entity task (911) the same, but only when its move state is faster than walk.
- **Data:** the panicked ped.
- **Affects ped:** not a player; there is a panicked ped and it is not this ped; the panicked ped
  is responding to an event that has a source entity; and the two peds are less than 10 m apart
  (distance² < 100). Being alive is **not** checked.
- **Response:** T = the source of the event the panicked ped is currently responding to (temporary,
  else non-temporary); nothing when there is none. 427: duck (415) for 57 599 ms; 909: flee entity
  (909) from T, scream, 45 m, 1 000 000 ms, 1000 ms, 1.0 m; 911: smart flee entity (911) from T,
  scream, 45 m, 1 000 000 ms, 1000 ms, 1.0 m. Others: nothing.

### In water (66)

**[V]** (affects ped, priority rule, response). Priority 62. Editable response: no.
- **Raised by** **[D]**: ped buoyancy, when the ped is in water: a non-player gets one with
  "acceleration" 0.75; a player (ped type 0 or 1), unless swimming or climbing, gets one with
  acceleration = buoyancy force z ÷ (mass × 0.008 × time step).
- **Data**: the acceleration (a float).
- **Affects ped**: not a non-player whose active task is *in water (268)*; the ped is alive.
- **Priority rule**: takes priority over Knock off bike (8) and Damage (9) always; over Stuck in air (93)
  when its acceleration is above 1.0; otherwise by priority (≥).
- **Response** (writer-read): event response *in water (268)*.

### Area codes (67)
**[V]** (affects ped: writer-read; priority rule; response) / **[D]** (raisers).
Priority 55. Editable response: no.
- **Raised by:** the ped's event scanner, when the ped runs "kill ped on foot (1000)" in a primary slot
  (default, primary, then the event-response slots are searched) and the target and the ped stand on
  entities of different area codes; also the kill-ped-on-foot task itself and the "go to door and
  open" task. **[D]**
- **Data:** the other ped.
- **Affects ped** (in this order): the other ped exists; the ped's active "kill ped on foot (1000)" task
  targets the other ped, or, if that task targets someone else, its active "arrest ped (1101)" task
  targets the other ped (a ped with an arrest task but no kill task is never affected); if the other ped
  runs "go to door and open (932)" (any primary slot but physical response): yes. Otherwise: not when
  both peds stand on entities with the same area code; both peds alive; neither stands on an entity
  with area code 13 **[?]** (meaning of area 13).
- **Priority rule:** takes priority over every event of the "temporary response" types (the list on the
  framework section), otherwise by priority (equal wins).
- **Response:** **wait until area codes match (1307)** with the other ped (if it still exists).

### Player wanted level (69)
**[D]** (dead in the original).
- No event of this type exists in this executable (no event kind reports type 69). The handler still
  has a case for it: it would create **police pursuit (1103)**. **(dead in the original)**

### Create partner task (70)
**[V]** (affects ped, response: writer-read) / **[D]** (raiser).
Priority 6. Editable response: no.
- **Raised by:** the gang leader task (see [tasks-ped-interaction.md](tasks-ped-interaction.md)) and the
  group task allocators for partner deals and greetings. The gang leader, with a random roll of exactly
  20 out of 0–99, picks a same-type ped of its scanner that a population created (not in its group,
  not in a vehicle, not in the player's group), recruits it if it has no group and the gang has fewer
  than 7 followers, and pairs it with the nearest gang member (squared distance compared with 100 and
  16, so 4–10 m) with a random kind 0–6: both get the event, the recruit as lead, distance 0.5. **[D]**
- **Data:** kind (0 = deal, 1–6 = greet with greeting 0–5), the partner, lead speaker, meeting distance.
- **Affects ped:** always.
- **Response:** nothing when the partner is gone. Kind 0: **partner deal (1202)**; kinds 1–6: **partner
  greet (1203)** with greeting kind − 1; each with the partner, the lead mark, the meeting distance and a
  zero offset. Any other kind: no response.

### Player command to group (71)
**[V]**.
Priority 44. Editable response: yes (decision index 35, `EVENT_PLAYER_COMMAND_TO_GROUP`).
- **Raised by:** (as a group event) the player's group commands: "attack this ped" when the player
  targets a ped and gives the command, and when the player's group starts following (see
  [peds/player.md](../peds/player.md), [groups.md](groups.md)).
- **Data:** the command (0 = attack), the target ped (the event's source entity).
- **Affects ped:** never.
- **Affects group:** the leader is a player and every member has the leader's area code; and at least
  one member lacks a certain ped flag **[?]**.
- **Priority rule:** takes priority over any event.
- **Response:** group only.

### Seen cop (72)

**[V]** (affects ped, response; raiser: verified). Priority 21. Editable response: yes (decision
index 36, `EVENT_SEEN_COP`). Can be interrupted by the same event: yes.

- **Raised by:** the acquaintance scanner for an acquaintance of the "seen cop" kind, only when the
  other ped is a cop (ped type 6).
- **Affects ped:** as hate (36). **Priority rule:** as 36.
- **Response** (event response slot): 200 → no response; 911 → standard flee from the cop; 1000 →
  **kill** the cop; other → nothing.

### Vehicle damage, collision (73)

**[V]** (affects ped, sound level, source, crime; response: verified) / **[D]** (raiser). Priority 49.
Editable response: yes (decision index 37, `EVENT_VEHICLE_DAMAGE_COLLISION`).

- **Raised by:** an automobile's collision damage ([vehicles/damage.md](../vehicles/damage.md)) with
  another vehicle when both have drivers and the scaled damage is above 5.0, with weapon type 49. The
  event goes to the driver of the vehicle that was struck: normally the other vehicle (attacker = this
  one); but when this vehicle's last impact velocity · (other's velocity − this velocity) < 0, to this
  vehicle's driver (attacker = the other one).
- **Data, source, affects ped, sound level, crime, response:** as vehicle damage, weapon (41).

### Escalator (74)

**[V]** (raiser, affects ped, response). Priority 56. Editable response: no.
- **Raised by**: the per-ped event scan, when the ped stands on one of the two escalator step models.
- **Affects ped** (writer-read): alive, not a player, standing on an escalator step model.
- **Priority rule** (writer-read): takes priority over every event of another type, whatever its
  priority; never over another escalator event.
- **Response**: event response *on escalator (1308)*.

### Danger (75)

**[V]** (affects ped; response: verified) / **[D]** (raisers).
Priority 20. Editable response: yes (decision index 38).

- **Raised by:** a helicopter flying low: every 20th frame, when its height above the ground is
  below 20 m (30 m for model 520), with that same radius, into the global event list. The attack
  plane generator: when a generated plane gets a target ped, a danger event of radius 200 m with a
  **preset** response is sent: to the target's group with response 1505 when the group exists and
  is not of kind 1, else to the target itself with response 911 (not for players, mission peds or
  cops).
- **Data:** the dangerous entity, radius (m). Its reported source is the vehicle's driver when the
  entity is a vehicle with a driver.
- **Affects ped:** there is a dangerous entity, it is not the ped's vehicle, the **horizontal**
  distance is at most the radius, and the ped is alive (players are not excluded here). For a group:
  the source must be a ped and the leader within the radius (horizontal).
- **Response:** nothing without the entity. 726: in a vehicle: as its driver → drive away from the
  scene (726), as a passenger → none; on foot → smart flee entity (911). 911: smart flee entity
  (911). Both flee with scream, safe distance 100 000 m, 1 000 000 ms, 1000 ms, 1.0 m.

### Player command to group: gather (76)
**[V]**.
Priority 45. Editable response: yes (decision index 39, `EVENT_PLAYER_COMMAND_TO_GROUP_GATHER`).
- As (71), with command 2 (gather), without the extra member-flag test.

### Leader entry/exit (77)
**[V]** (overrides) / **[D]** (raiser).
Priority 55. Editable response: no.
- **Raised by:** (as a group event) the entry/exit transition, when the ped passing through an
  entry/exit (see [world/world.md](../world/world.md) entry/exits) has a group: at the start and at the
  end of the transition.
- **Data:** the leader ped.
- **Affects group:** the ped is the group's leader.
- **Priority rule:** takes priority over any event. **Can be interrupted by the same event:** yes.
- **Response:** group only.

### Vehicle on fire (79)

**[V]** (affects ped, sound, response; verified) / **[D]** (raiser). Priority 54. Editable response: yes (decision index 40,
"vehicle on fire"). Sound level 60.
- **Raised by** **[D]**: once, when a car, a bike (not a BMX) or a boat starts its engine fire (health below
  250): into the **global** event list.
- **Affects ped**: the vehicle exists; not a ped sitting in another vehicle; not a player; alive. A ped in
  no group or leading its group: affected when in a vehicle (then it is this vehicle). A group follower in
  a vehicle: not affected. Otherwise (on foot) affected when within 10 m (3D, squared distance ≤ 100).
- **Response** **[V]**:
  - If the vehicle is wrecked or its health is ≤ 0, and the ped sits in it: a bike or quad rider gets the
    Knock off bike (8) response; others get event response *die (217)*, damage type 0, animation
    `KO_shot_front`, blend 4.0.
  - Otherwise by the decision's response:
    - 704: *leave any car (714)*;
    - 706: *sequence (244)*: leave any car, then *smart flee entity (911)* from the vehicle, no scream,
      safe distance 15 m, time 1 000 000 ms, check every 1000 ms, tolerance 1.0 m;
    - 707: *sequence (244)* with only leave any car;
    - 726: when the ped drives its vehicle: *car drive mission flee scene (726)* in its vehicle (cruise
      speed 40 **[?]** unit); else *smart flee entity (911)* from the ped's own vehicle (none when it has
      none **[?]**), no scream, 60 m, 1 000 000 ms, 1000 ms, 1.0 m;
    - 909: *flee entity (909)* from the vehicle, no scream, 15 m, 1 000 000 ms, 1000 ms, 1.0 m;
    - 911: *smart flee entity (911)* from the vehicle, no scream, 15 m, 1 000 000 ms, 1000 ms, 1.0 m;
    - any other (including 200): no response.

### Interior use info (81)
**[V]** (affects ped, validity, response: writer-read) / **[D]** (raiser).
Priority 9. Editable response: no.
- **Raised by:** the "be in shop" task's scan: the closest interior use point within 2.0 m that is not
  the current one; a point of kind 8 gives the event with chance "random 0–99 above 50" (else the ped
  looks at it for 3000 ms); a point of kind 9 with chance "above 80" (and the scan stops).
- **Data:** the interior use point, its interior, an action time, "loop the action".
- **Affects ped:** always.
- **Validity:** for a ped: valid while the ped is alive.
- **Response:** **interior use info (1400)** with the event's data.

### Signal at ped (88)
**[D]** (dead in the original).
- No event of this type exists in this executable. The handler's case would create **signal at ped
  (1210)** with the ped, an initial pause and "play the animation at the end".

### Pass object (89)
**[V]** (affects ped, validity, response) / **[D]** (raiser).
Priority 11. Editable response: no.
- **Raised by:** the gang leader and gang follower tasks (idle gang activity).
- **Data:** the giver ped, "don't pass the object".
- **Affects ped:** always. **Validity:** for a ped: valid while the ped is alive.
- **Response:** **pass object (1211)** with the giver and the flag.

### New gang member (90)
**[V]** (event) / **[D]** (raiser).
Priority 42. Editable response: no.
- **Raised by:** (as a group event to the player's group) the player recruiting a ped (see
  [peds/player.md](../peds/player.md)).
- **Data:** the new member.
- **Affects ped:** always (in practice only used as a group event).
- **Response:** no per-ped case in the handler; group only.

### Lean on vehicle (92)
**[V]** (affects ped, validity) / **[D]** (raiser).
Priority 12. Editable response: no.
- **Raised by:** (as a group event) the gang leader task: with a random roll below 5 out of 0–99, for
  every car of its vehicle scanner that is a plain automobile not created by a mission (and not
  flagged **[?]**) within √300 ≈ 17.3 m and less than 5 m above or below the leader, with a random
  lean time 10 000–24 999 ms; afterwards the leader pauses its scan for 60 000 ms. **[D]**
- **Data:** the vehicle, the lean time (ms).
- **Affects ped:** always. **Validity:** for a ped: valid while the ped is alive.
- **Response:** no per-ped case in the handler; group only.

### Stuck in air (93)

**[V]** (affects ped, priority, rules) / **[D]** (raiser). Priority 63, or 75 (below). Editable response: no.
- **Raised by** **[D]**: the ped stuck checker ([peds/ped.md](../peds/ped.md)), when it finds the ped stuck
  above the ground; not when an In water (66) event with acceleration above 1.0 is pending (then the
  ped's standing flag is cleared instead). Into the ped's own list.
- **Data**: the ped.
- **Priority**: 75 when the ped exists, its current event is not Stuck in air, and its event list holds
  more than one event; else 63.
- **Affects ped**: the ped is not standing, and its stuck checker is in a non-zero state.
- **Priority rule**: takes priority over any event of priority below 74 that is not also Stuck in air;
  otherwise by priority (≥).
- **Can be interrupted by the same event**: yes.
- **Response** **[V]** (writer-read): event response *stuck in air (515)*.

### Don't join player group (94)
**[V]** (affects ped, response: writer-read) / **[D]** (raiser).
Priority 43. Editable response: no.
- **Raised by:** the player trying to recruit a ped when the group is already full (see
  [peds/player.md](../peds/player.md)): the ped refuses.
- **Data:** the player.
- **Affects ped:** always.
- **Response:** **gang join respond (1219)** with "join" = no.

### Unused event types
**[D]** (search of the executable for comparisons with these numbers).
- **0, 22, 23, 24, 29, 34, 40, 68, 78, 80, 82–87, 91, 95:** no event of these types exists and no code
  tests for them. Unused.
- **60:** no event of this type exists, but the number is in the list of "temporary response" event
  types, and the "go to point while aiming" task refuses to abort for it (as for 1, 5 and 6). Unused.
- **61** (`EVENT_SOUND_LOUD` in `PedEvent.txt`): has a decision index (31) but no event of this type
  exists. Unused.
- **69, 88:** handler cases without events (see their entries).
