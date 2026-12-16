# The player ped

## Purpose

The player is a ped ([peds/ped.md](ped.md)) with extra rules: it is driven by the pad, it can
sprint while it has energy, its abilities grow and shrink with stats (fat, muscle, stamina,
skills), its health and breath maximums come from stats, and it has player info: money, wanted
level, records, and the restart after it is killed ("wasted") or arrested ("busted"). This page
gives those rules. Wanted levels and police response are on [ai/wanted.md](../ai/wanted.md).

## Concepts

- **Player info**: one record per player (two exist; the second only in two-player mode). It holds
  the player ped, money, the displayed money, the wanted link, the player state (playing, wasted,
  busted), records and options such as free health care.
- **Player ped data**: the extra state of a player ped: move blend ratio, sprint value, sprint
  energy, breath, wetness, adrenaline state, and per-frame flags.
- **Move blend ratio** (0 to about 2.5): how fast the player wants to move. Below 1 walk, 1 to 2
  walk/run mix, 2 run; sprint is separate.
- **Sprint value**: grows when the sprint button is tapped, drains otherwise. Above a threshold it
  makes the sprint animation faster.
- **Sprint energy** ("time can run"): drains while sprinting, refills otherwise. Below 0 the
  player is tired.
- **Stats**: float stats (IDs below 82) and integer stats (the others). Their names here are
  those of the game's data files (`STATDISP.DAT`, `AR_STATS.DAT`,
  [formats/config-misc.md](../formats/config-misc.md)). The ones used here:

  | ID | Name | Kind |
  |---|---|---|
  | 21 | `FAT` | float, 0–1000 |
  | 22 | `STAMINA` | float, 0–1000 |
  | 23 | `BODY_MUSCLE` | float, 0–1000 |
  | 24 | max health (`AR_STATS` slots `…_MAX_HEALTH`) | float; 569 at the start |
  | 64 | `RESPECT_TOTAL` | float |
  | 69–79 | `WEAPONTYPE_PISTOL_SKILL` … `WEAPONTYPE_SNIPERRIFLE_SKILL` | float |
  | 160 | driving skill (`AR_STATS` slot `STAT_INC_DRIVING_SKILL`) | integer |
  | 223 | `FLYING_SKILL` | integer |
  | 225 | `UNDERWATER_STAMINA` | integer |
  | 229 | `BIKE_SKILL` | integer |
  | 230 | `CYCLE_SKILL` | integer |

- **Stat modifier**: a number computed from stats that scales an ability (below).
- **`AR_STATS` slot *n***: the tuning value in slot *n* of `AR_STATS.DAT`
  ([formats/config-misc.md](../formats/config-misc.md)); names below are the slot names of the
  shipped file.

## Data

### Sprint table **[V]** (values) / **[D]** (use)

Four rows of eight floats, read from the executable. Row 0: on foot. Row 1: bicycle pedalling.
Rows 2 and 3: swimming (two strokes) **[D]**.

| Row | add per tap | hold decay | release decay | threshold | maximum | energy cost (at or below threshold) | energy cost (above threshold) | speed factor |
|---|---|---|---|---|---|---|---|---|
| 0 | 4 | 0.7 | 0.2 | 5 | 10 | 1 | 0.5 | 0.3 |
| 1 | 4 | 0.7 | 0.2 | 5 | 10 | 0 | 0.4 | 1 |
| 2 | 4 | 0.7 | 0.2 | 5 | 10 | 1 | 0.3 | 0.3 |
| 3 | 4 | 0.7 | 0.2 | 5 | 10 | 0 | 0 | 1 |

A separate global threshold of 5.0 is used by the sprint speed query.

### Player info **[D]**

| Value | Meaning |
|---|---|
| money, displayed money | Integers. Money is capped at 999 999 999. |
| player state | playing, wasted (1), busted (2), and others. |
| max health, max armour | Bytes; both 100 at the start. |
| free health care, get out of jail free | One-shot options: the next wasted or busted costs nothing. |
| does not get tired | Sprinting costs no energy. |
| hours without eating | Hunger counter. |
| records | Wheelie, stoppie and two-wheels times and distances. |

## Behaviour

### Pad to movement **[D]**

On foot, without crouching, fighting or aiming (those have their own controls on
[ai/task-catalogue.md](../ai/task-catalogue.md)), each frame:

1. Read the walk stick (P0, P1 on [core/input.md](../core/input.md)), *x* and *y*. Wanted speed
   *s* = sqrt(*x*² + *y*²) / 60; 0 when attached. With the sneak flag (P21) *s* is at most 1.0.
2. *s* = 0: move blend ratio = 0.
3. Otherwise: aim heading = angle of the vector (−*x*, *y*) − camera heading, wrapped. If the way
   ahead is blocked (a test along that heading), move blend ratio = 0. Else the move blend ratio
   approaches *s* by at most 0.07 *t* per frame.
4. Sprint: unless the weapon in hand forbids it (weapon flag `HEAVY` 0x200), the player stands on
   a moving entity, or holds an object with an animation:
   - when sprinting is allowed (not disabled by a script, the surface allows it, and the movement
     group's run and sprint animations differ): if the sprint query (row 0, below) ≥ 1.0, move
     state = 7 (sprint);
   - otherwise, if the sprint button is held, move state = 6 (run).
5. Player move animations (next section).
6. Duck button: start crouching (if allowed). Jump button (not with a `HEAVY` weapon, not while
   aiming, not attached, not in six camera modes): start the jump task.
7. Idle animations (below).

The player's heading then turns at full rate (turn blend 1.0) towards the aim heading
([peds/ped.md](ped.md#turning-and-lean-d)).

### Player move animations **[D]**

The player does not use the general move animation of [peds/ped.md](ped.md#move-animation-d). Its
own logic, each frame, with walk = slot 0, run = slot 1, sprint = slot 2, idle = slot 3,
walk start = slot 5, run stops = `default` IDs 6 and 7 of the player's movement group
(`player`, `fat` or `muscular`: groups 54–56 on [formats/anim-config.md](../formats/anim-config.md)):

1. A run-stop animation playing: move state 6; done.
2. A run-stop animation fading in: fade it out (−8), blend the idle in (+8); done.
3. Moving (move blend ratio ≠ 0) or sprinting:
   - coming from idle: play walk start (or reset it to full blend), restart walk and run at 0,
     remove idle and sprint, fade the tired idle (−4); move state 4.
   - remove run stops and turn animations; add walk and run at blend 0 if missing.
   - when walk start ends, remove it and start walk and run.
   - leaving sprint (not sprinting, or move blend ratio < 0.4): a sprint at full blend is removed
     at once; a sprint at blend ≥ 0.8 (or fading in fast): if the move blend ratio < 0.4, play a
     run stop (ID 6 when the sprint cycle is in its first half, else ID 7), set the heading
     change rate to 0 and stop walk and run; else fade sprint out (−1) and run in (+1). Otherwise
     sprint −8, run +8. Move state 6 when the ratio > 1, else 4.
   - sprint state: blend run in at 4.0 until it is full, then the sprint at 2.0 (sprint +2, run
     −2 while it fades in); sprinting counts for the sprint stats.
   - ratio < 1: walk 1, run 0, state 4. Ratio 1 to 2: walk = 2 − ratio, run = ratio − 1, state 6.
     Ratio ≥ 2: run only, state 6, the running stats count.
4. Still: in one camera mode, aiming left/right plays the turn animations (`Turn_L`/`Turn_R`,
   rate 16) at speed |aim input| × a constant / 128; otherwise blend idle in at 4.0. With sprint
   energy < 0 (and not fighting, aiming, crouching, throwing or using the jet pack, with room
   around): play the tired idle (`default` ID 10, `idle_tired`; group 76 `fat_tired` for the fat
   group) looped; move state 1.
5. Adrenaline active: time scale 1/3 and all move animations at speed 2.0, until it runs out
   ([core/timer.md](../core/timer.md#time-scale-and-slow-motion-v)).
6. Sprint animation speed = the sprint speed query (at least 1.0); 0.7 in one camera mode.

**Set move blend ratio from a move state** (scripts and tasks): walk 1.0, run 1.8, sprint 2.5; to
a target point: 2 × distance, at least 2. **[D]**

### Sprinting **[V]** (table) / **[D]** (logic)

**Sprint query** for row *r* (each frame while on foot or pedalling):

1. "Allowed" = sprint not disabled and (sprint value > 0 or sprint energy > 0).
2. A tap of the button (accelerate on a bicycle, sprint otherwise), when allowed: sprint value +=
   add per tap, up to the maximum. Held, when allowed: sprint value −= hold decay × *t*, but not
   below 1.0. Otherwise: −= release decay × *t*, not below 0.
3. If sprint value > threshold: *q* = sprint value / threshold, cost = the above-threshold cost.
   Else, if sprint value > 0 and allowed: *q* = 1, cost = the normal cost. Else return 0.
4. Use energy at that cost (below). If refused: sprint value = 0; return 0.
5. Return 1 + speed factor × max(*q* − 1, 0).

**Sprint speed query** (for the animation speed): sprint value > 5.0 → 1 + speed factor ×
max(value/5 − 1, 0); > 0 → 1.0; else 0.

**Use energy** at rate *c*: free (true) when the player "does not get tired", while adrenaline is
active, or *c* = 0. Refused when the energy is already ≤ −150. Else energy −= *c* × *t*, not
below −150.

**Regain energy** at rate *c*: when the energy is below the maximum (stat modifier 7), energy +=
*c* × *t* × 0.5. The player's control step regains at 0.3 while running (move state 6), 1.0 in
a vehicle other than a bicycle, and 1.0 in all other states except sprinting.

### Stat modifiers **[V]** (constants) / **[D]** (formulas)

With *F* = (fat − 200) / 800 and *M* = (muscle − 50) / 950 (both can be negative):

| Modifier | Use | Formula | Clamp |
|---|---|---|---|
| 0 | body shape | 2 if fat > 800; 1 if fat > 400; else 0 | |
| 1 | **[?]** | 1 − 0.4 max(*F*, 0) + 0.2 *M* | at least 0.7 |
| 2 | **[?]** | 1 − 0.2 max(*F*, 0) − 0.1 *M* | at least 0.8 |
| 3 | **[?]** | 1 − 0.2 *F* − 0.1 *M* | at least 0.8 |
| 4 | **[?]** | 1 + 0.5 *F* + 1.0 *M* | at most 2 |
| 5 | **[?]** | 1 − 1.0 *F* + 0.5 *M* + 0.5 stamina/1000 + 1.0 cycle skill/1000 | 0.25 to 2 |
| 6 | **[?]** | 1 − 0.5 *F* + 1.0 cycle skill/1000 | 0.5 to 2 |
| 7 | max sprint energy | 150 + 3000 × stamina/1000 | |
| 8 | max breath | 1000 + 3000 × (stamina + underwater stamina)/2000 | |
| 9 | max health | stat 24/1000 × 176 | |
| 10 | **[?]** | 176 | |
| 11 | motorbike skill | 1 + 0.5 min(bike skill/1000, 1) | |
| 12 | motorbike skill | 1 + 0.3 min(bike skill/1000, 1) | |
| 13 | motorbike skill | 1 + 0.25 min(bike skill/1000, 1) | |
| 14 | driving skill | 1 + 0.5 driving/1000 + 0.5 *F* | at most 1 |
| 15 | **[?]** | 1 − 0.5 *F* − 0.25 *M* | at least 0.5 |

Max health from the start value 569: 569/1000 × 176 = 100.1 (derived, not measured). The
modifiers marked **[?]** under *Use* are read by vehicle, fight and swim code; which ability each
scales is not settled here.

### Health, armour and their maximums **[D]**

Each frame the player ped's max health = modifier 9, and the player info's max health byte =
that value truncated. Armour maximum is the player info's max armour byte. Both bytes start at
100. Health and armour pick-ups and cheats fill up to these maximums.

Eating adds health; health above the maximum turns into fat (the excess × 0.5) and the hunger
counter goes down.

### Breath under water **[D]**

1. Head under water (and the infinite-breath cheat off): while breath > 0 (and a breath flag is
   set), breath −= rate × *t* (rate 1.0 from the buoyancy step, see
   [peds/ped.md](ped.md#in-water-d)). At 0: a damage event each frame, weapon type 53 (drowning),
   amount = trunc(loss × 3), body part 3.
2. Out of water: breath += 2 × rate × *t*, up to modifier 8.

Breath is reset to its maximum when the player is restarted.

### Stat growth and decay **[D]**

All timers count seconds of the named activity; slot values are those of the shipped
`AR_STATS.DAT`.

- **Exercise**: every `STAT_TIMELIMIT_FAT_ADJUST` (150 s): if fat > 0, fat −= `STAT_DEC_FAT`
  (15) and muscle += `STAT_INC_BODY_MUSCLE` (10); otherwise muscle −= `STAT_DEC_BODY_MUSCLE` (15).
  Every `STAT_TIMELIMIT_MAX_HEALTH` (600 s) of exercise: stat 24 += `STAT_INC_MAX_HEALTH` (20).
- **Running**: the run timer grows at `STAT_EXERCISE_RATE_RUN`; every `STAT_TIMELIMIT_RUNNING`
  (300 s): stamina += `STAT_INC_RUNNING` (5).
- **Driving**: every `STAT_TIMELIMIT_DRIVING_SKILL` (300 s): driving skill +=
  `STAT_INC_DRIVING_SKILL` (20). The timer runs ×1.5 when the speed > 0.8 or the car is in the
  air, ×1.0 when > 0.2, ×0.5 otherwise **[?]** (exact steps).
- **Flying**: as driving with `FLYING_SKILL`; ×1.5 above speed 1.3 or upside down, ×0.5 below 0.5.
- **Motorbike** (`BIKE_SKILL`) and **cycling** (`CYCLE_SKILL`, timer scale 3 / 1.5 / 1): the same
  pattern with their slots.
- **Death**: every `STAT_TIMELIMIT_DEATH_HEALTH` (5) deaths, stat 24 −= `STAT_DEC_MAX_HEALTH` (10)
  when it is above 400.
- **Hunger**: the hours-without-eating counter grows with the game clock. Above 48 hours, every
  game hour: fat −25, muscle −25, health −2, a help message and a pad vibration of 400.

A stat change can show a stat message ([formats/config-misc.md](../formats/config-misc.md)).

### Weapon skill **[D]**

For the skill weapons (types 22–32, [formats/weapon-config.md](../formats/weapon-config.md)):
a player ped's level is 2 (pro) when its weapon stat ≥ the pro record's required stat, 1 when ≥
the standard record's required stat, else 0 (poor). A cop (ped type 6) with a pistol has level 3.
Other peds use their own skill value. Non-skill weapons: level 1.

### Idle animations **[D]**

Only in one-player mode. The pad's "last touched" time is refreshed (so no idle starts) while the
camera is in a cutscene mode, the player crouches, holds something, has a pad flag set, moves, or
uses another movement group than 54–56.

1. Touched within 10 s: if the idle block is loaded, release it and give every association with
   *Player idle* a blend delta of −8 ([peds/animation.md](animation.md)). Done.
2. Otherwise request the `playidles` block. When it is loaded, no idle is playing, the ped is not
   in a vehicle, and more than 20 s have passed since the last idle started: pick one of the four
   (`stretch`, `time`, `shldr`, `strleg`, group 49) at random, not the same as the last, blend it
   in at 8.0 and set *Player idle*. After 20 minutes of game time the player may also say a bored
   line.

### Player info per-frame update **[D]**

1. Taxi money: +1 per second while driving a taxi model (420 or 438) with a passenger.
2. Wheelie (≥ 5 s), stoppie (≥ 2 s) and two-wheels car (≥ 2 s) records, with a 500 ms grace when a
   wheel touches down.
3. Hunger.
4. Displayed money steps towards money: by 12345, 1234, 123, 42 or 1 per frame, by the size of
   the gap.
5. Max health from modifier 9.
6. A parachute is given when the flying skill ≥ 400 and the player jumps from a plane **[?]**.
7. Every 16 frames: road density around the player.
8. Enter/exit vehicle within 10 m.
9. In an upside-down vehicle the player's health is capped at 249 **[?]**.
10. Distance stats.
11. The chase value approaches its target at *t*/10000 per frame: wanted level 1–6 → 31, 62,
    125, 250, 500, 1000 ([ai/wanted.md](../ai/wanted.md)).

### Wasted and busted **[D]**

Checked by the game logic every frame:

- Ped state 55 (dead), or 54 (dying) with a ped flag: the player is **wasted**: player state 1,
  the "dead" big message for 4000 ms, the deaths stat +1.
- Ped state 63 (arrested): **busted**: player state 2, the arrests stat +1.

3 s after that, the screen fades out over 2.0 s. When the fade is done, the player is restarted:

1. **Cost**:
   - wasted: −$100, unless free health care is set (then it is cleared);
   - busted: the fine by wanted level 2/3/4/5/6 is 200/400/600/900/1500 (100 otherwise), unless
     get out of jail free is set; taken only when a game option is on. All weapons are removed.
   - Money never goes below 0, and nothing is taken when money ≤ 0.
2. **Restart point**: the nearest point of the hospital list (wasted) or the police list (busted),
   at most 10 each. A point counts only if its required value ≤ stat 181. Distance × 6 to a point
   on another island. A script can override the point and heading once, and set an extra-radius
   point.
3. Time passes: 720 minutes ([core/timer.md](../core/timer.md#game-clock-passing-time-v)). Wasted:
   the hunger counter is reset.
4. **Resurrection**: health = max health, armour 0, drunkenness 0, sprint reset, breath full;
   position = point + 1.0 in z; heading from the point (degrees); the area around it is cleared
   ([world/world.md](../world/world.md#clearing-an-area-v), radius 4000).

The mission "skip" feature (a trip skip) uses 25 m, 35 s, a 2.5 s fade and passes
distance/20 + 23 minutes.

## Interactions

- Pad: [core/input.md](../core/input.md). Camera heading and modes: later camera page.
- Ped behaviour shared with all peds: [peds/ped.md](ped.md); animation: [peds/animation.md](animation.md).
- Stats tuning file: [formats/config-misc.md](../formats/config-misc.md); weapon records:
  [formats/weapon-config.md](../formats/weapon-config.md).
- Wanted level: [ai/wanted.md](../ai/wanted.md). Tasks (jump, crouch, fight, aim):
  [ai/task-catalogue.md](../ai/task-catalogue.md).
- Restart and the frame order: [core/startup.md](../core/startup.md), [core/frame.md](../core/frame.md).

## Fidelity notes

- The tap adds to the sprint value, holding only slows its decay (to a floor of 1.0): fast
  tapping sprints faster.
- The energy cost above the threshold is lower than the cost at or below it in rows 0 and 2.
- Stat 24 is the max-health stat (`AR_STATS` slots 11, 25, 45).
- Modifier 1 and 2 clamp the fat term at 0; the others do not.

## Open questions

- Which ability modifiers 1–6, 10 and 15 scale.
- The exact driving and flying timer scale steps.
- The name of stat 181 (the restart point requirement).
- Upside-down health cap and the parachute rule: read from a draft, unchecked.
