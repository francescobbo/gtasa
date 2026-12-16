# Timer, time step and game clock

## Purpose

The timer turns real time into the game's time. Once per frame it measures how long the last
frame took, scales that by the time scale (slow motion), and from it produces the **time step**
(the length of the frame in units of 1/50 s, which almost every moving system multiplies its
per-step constants by) and several **millisecond counters** (game time for timers and scripts,
a counter that keeps running while the game is paused, and others). It also stops game time when
the game is paused or busy loading. The **game clock** (hours and minutes of the in-game day,
the date and the day of the week) runs on top of the game millisecond counter.

## Concepts

- **Tick counter**: the high-resolution counter of the system. The engine reads it as a 64-bit
  tick count and converts ticks to milliseconds with an integer "ticks per millisecond".
- **Timer update**: the step, normally once per frame, that measures the ticks since the previous
  update and advances every counter. The frame page says when it runs: [frame.md](frame.md).
- **Time step** (*t*): frame length in units of **20 ms** (1/50 s). A 20 ms frame has *t* = 1.0;
  a frame at 30 fps has *t* ≈ 1.667. Units and how constants are scaled: [conventions.md](conventions.md).
- **Time scale**: a factor on the measured frame length. 1.0 is normal speed, below 1 is slow
  motion, 0 freezes game time.
- **User pause**: set while the pause menu is open. **Code pause**: set while the engine waits
  in a modal loop (for example for the audio disc to be put back). Both stop game time.
- **Suspension**: blocking work done in the middle of a frame (loading, saving a screenshot)
  can be excluded from the next frame's measured length.
- **Game clock**: the in-game time of day and date. One game minute lasts a fixed number of game
  milliseconds (1000 in a new game).

## Data

### Timer state **[V]**

| Item | Type | Initial value (timer initialise) | Meaning |
|---|---|---|---|
| Counter source | – | – | The system's performance counter if the system reports a frequency; otherwise the system millisecond clock, read at the best resolution the system offers (one tick = 1 ms). |
| Ticks per ms | unsigned 32-bit | performance-counter frequency ÷ 1000 (integer division of the **low 32 bits** of the frequency), or 1 for the millisecond clock | |
| Counter start | 64-bit ticks | the counter value at initialise | The tick value of the last timer update (minus suspended ticks, below). |
| Game ms | unsigned 32-bit | 0 | Game time. Advances by at most 300 per update; stops in pause. Read by every timer, script wait and clock. |
| Game ms history | 4 × unsigned 32-bit | 0 | The game ms of the previous update, and of the three updates before that. |
| Non-clipped ms | unsigned 32-bit | **1** | Like game ms but without the 300 ms limit. |
| Previous non-clipped ms | unsigned 32-bit | 0 | Its value at the previous update. |
| Pause-mode ms | unsigned 32-bit | **1** | Keeps running while the game is paused (used by the audio engine, which plays in the pause menu). |
| Time step | float | 1.0 | *t*, clamped. |
| Previous time step | float | 1.0 | *t* of the previous update. |
| Non-clipped time step | float | not reset | The time step before the upper and lower limits (but with the 0.01 floor, below). |
| Time scale | float | 1.0 | |
| User pause, code pause | byte flags | 0 | |
| Frame counter | unsigned 32-bit | 0 | +1 per timer update. Many systems spread their work over frames with it (for example "every 8th frame", "1/32 of the entries per frame"). |
| Frames-per-second value | float | 0 | 1000 ÷ the non-clipped ms of the previous frame. No other system reads it. |
| Suspension enabled, depth, tick at suspension | flag, counter, 64-bit | off, 0 | |

Two more flags are cleared by initialise and are never set by any code of the original: a
"skip the processing of this frame" flag (the game step tests it, so its guarded block always
runs: [frame.md](frame.md)) and one other byte. **[V]** (no write other than the clear exists in
the executable)

### Game clock state **[V]**

| Item | Type | Range | New game |
|---|---|---|---|
| Month | byte | 1–12 | 1 |
| Day of month | byte | 1–31 | 1 |
| Hours | byte | 0–23 | 12 |
| Minutes | byte | 0–59 | 0 |
| Seconds | 16-bit | 0–59 (derived each frame) | 0 |
| Day of week | byte | 1–7 | **4** |
| ms per game minute | 32-bit | – | **1000** |
| Last minute tick | 32-bit game ms | – | the game ms at initialise |
| Stored clock | month, day, hours, minutes, seconds + "stored" flag | – | flag cleared |

Day-of-week numbering **[D]**: the ped population treats day 6 from 20:00 until day 1 at 19:59
as weekend (days 7 and 0 always), which fits 1 = Sunday … 7 = Saturday; a new game then starts on
a Wednesday. The engine itself never names the days.

Days per month (a table in the executable, indexed by month − 1) **[V]**:

| Month | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Days | 31 | **29** | 31 | 30 | 31 | 30 | 31 | 31 | 30 | 31 | 30 | 31 |

There are no years and no leap-year rule.

## Behaviour

### Initialise **[V]**

Runs when the engine starts (after the text is loaded, before the first loading screen of the
game data: [startup.md](startup.md)), at the start of every new game or loaded game, and when a
load fails. It sets every value of the timer table above to its initial value, selects the
counter source and ticks per ms, and sets the counter start to the current tick count.

### The timer update **[V]**

The update is skipped if the timer was never initialised. Otherwise, in this order:

1. Enable suspension (see *Suspension*).
2. Frames-per-second value = 1000 ÷ (non-clipped ms − previous non-clipped ms), the subtraction
   in unsigned 32-bit, the divisor converted to float (a 0 difference gives +infinity).
3. Shift the history: oldest ← second, second ← third, third ← previous, previous ← game ms.
4. Previous non-clipped ms ← non-clipped ms.
5. Read the tick counter: *now*. *d* = *now* − counter start, as a 64-bit unsigned value converted
   to **float**.
6. If neither pause flag is set: *d* = time scale × *d* (float).
7. Counter start ← *now*.
8. Pause-mode ms ← truncate(*d* ÷ ticks per ms + pause-mode ms) (double precision division by the
   ticks per ms rounded to float; the sum truncated to an unsigned integer). This happens **before**
   step 9, so this counter advances during a pause, at the unscaled rate.
9. If a pause flag is set: *d* = 0.
10. Advance the time by *d* ticks (next section).
11. Frame counter + 1.

### Advancing the time by *d* ticks **[V]**

1. *ms* = *d* ÷ ticks per ms (ticks per ms converted as an unsigned number), rounded to float.
2. Non-clipped ms ← truncate(non-clipped ms + *ms*) (sum at full x87 precision, truncated toward
   zero).
3. Non-clipped time step ← *ms* ÷ 20 (the division in double precision, the result stored as
   float).
4. *step* = truncate(*ms*) as an unsigned integer; if *step* > **300**, *step* = 300.
   Game ms ← game ms + *step*.
5. If the non-clipped time step < **0.01** (single precision 0.00999999978) and neither pause flag
   is set and the **photo flag** is not set, the non-clipped time step is set to 0.01. The photo
   flag is set for about 20 frames after the player takes a photograph (the time scale is 0 meanwhile);
   it lets the step drop below the floor (render page, phase 5).
6. Previous time step ← time step.
7. Time step ← the non-clipped time step, limited to at most **3.0**, then to at least
   **1e-5** (single precision 9.99999975e-6).

Consequences an implementer must keep:

- *t* is never larger than 3.0 (60 ms). Below about 16.7 fps the game runs in slow motion: game
  time and every per-step system fall behind real time. There is no sub-stepping and no catch-up.
- Game ms advances by at most 300 per update. A long stall (a blocking load that is not
  suspended, a minimised window) costs the world at most 300 ms of game time and one step of 3.0.
- **All millisecond counters lose the fraction of a millisecond on every update**: game ms,
  non-clipped ms and pause-mode ms each add the truncated frame length. At 60 fps (16.67 ms
  frames) game time runs about 4 % slower than real time; at 30 fps about 2 % (33.33 → 33).
  The time step does not lose the fraction. Timers in ms and movement in *t* therefore drift
  against each other in the original, and a faithful engine reproduces this.
- In pause: game ms and non-clipped ms stay, the non-clipped step is 0, *t* = 1e-5 (not 0), the
  frame counter still counts, pause-mode ms runs at real speed.
- With time scale 0 and no pause (a scripted freeze): *t* = 0.01 (the floor), game ms stays.

### Stopping the timer around blocking work **[V]**

Before a long blocking operation that is done in the middle of the game (a teleport with a scene
load, a cutscene load, a mission restart), the engine **stops** the timer, and afterwards runs
an extra timer update:

- **Stop**: all four history values and the previous game ms ← game ms; previous non-clipped ms
  ← non-clipped ms; suspension disabled. The counter start is **not** reset.
- The following timer update therefore measures the whole blocking time. It is limited as usual
  (game ms + at most 300, *t* at most 3.0) and counts as a frame (frame counter + 1).

A separate entry point only disables suspension; it runs when the game is shut down for a restart.

### Suspension **[V]**

Suspend and resume calls are nested. While suspension is enabled (from every timer update until
the next stop):

- the outermost **suspend** remembers the current tick count;
- the matching **resume** adds the ticks spent since then to the counter start, so the next timer
  update does not count them.

When suspension is disabled both calls do nothing (the nesting depth does not change). The engine
suspends around blocking file work during play: streaming of map and collision files, cutscene
loading and unloading, saving a photograph, and some script file operations (their pages).

### Elapsed milliseconds since the last update **[V]**

The frame limiter and the game step read "ms since the last timer update" as:
(low 32 bits of the performance counter − low 32 bits of the counter start) ÷ ticks per ms, an
unsigned 32-bit integer division. This reads the performance counter directly even when the
counter source is the millisecond clock. Its users: [frame.md](frame.md).

### Time scale and slow motion **[V]**

The time scale multiplies the measured frame length (step 6 of the update), so every counter and
*t* follow it, except pause-mode ms during a pause. "Slow motion is active" means time scale < 1.
The value is written by: cheats (speed up, slow down; cheat reset sets 1.0), the player's
adrenaline effect and its end, unique stunt jumps, the photograph freeze (0 for 20 frames, then
1.0), script commands, the player ped's initial state (1.0), and a loaded save. Owners: the
cheats and script pages (phase 4), the player page (phase 3).

### Frame limiter

The frame-rate limit (30 fps, menu option) and the minimum frame length (10 ms) are applied by the
main loop and the frame, not by the timer: [frame.md](frame.md), *Frame pacing*.

### Game clock: initialise **[V]**

Sets ms per game minute to the given value (the engine always passes **1000**), month 1, day 1,
12:00:00, day of week 4, last minute tick = game ms, and clears the "stored" flag. Runs when the
game data is loaded and at every new game or restart ([startup.md](startup.md)); a loaded save
then overwrites the clock, including ms per game minute and the last minute tick.

### Game clock: per-frame update **[V]**

Runs once per frame inside the game step, after the cheats and before the weather (only when not
paused: [frame.md](frame.md)).

1. If (game ms − last minute tick), as a **signed** 32-bit value, is **greater than** ms per game
   minute, or the **fast-clock cheat** (cheat 11) is on, **and** neither of the two clock-freeze
   cheats (cheats 55 and 56) is on:
   1. Minutes + 1. Last minute tick + ms per game minute; with the fast-clock cheat, last minute
      tick = game ms instead.
   2. If minutes ≥ 60: minutes = 0, hours + 1. If then hours ≥ 24: day of month + 1, hours = 0,
      day of week + 1 (7 wraps to 1), statistic 134 + 1.0, and if day of month **≥** the
      month's day count: day = 1, month + 1 (13 wraps to 1).
2. Seconds = (game ms − last minute tick) × 60 ÷ ms per game minute, in unsigned 32-bit
   arithmetic, kept as 16 bits.

At most one game minute is added per frame. If a frame is longer than one game minute
(1000 game ms; impossible with the 300 ms limit unless ms per minute is changed by a save), the
clock lags and catches up one minute per frame. A game day lasts 24 × 60 × 1000 game ms = 24
real minutes at time scale 1 (longer in real time because of the ms truncation above).

### Game clock: setting the time of day **[V]**

Arguments: hours, minutes, day of week (0 = keep the day).

1. Last minute tick = game ms. Hours and minutes = the arguments.
2. If the day-of-week argument is not 0: day of month + 1 (exactly one day, whatever the
   argument), day of week = the argument.
3. Seconds = 0. Then normalise (next section).

Used by the script command that sets the time (with day 0), by passing time after the player is
wasted or busted, and by the replay and restart systems.

### Game clock: normalise **[V]**

1. If seconds ≥ 60: minutes + seconds ÷ 60, seconds = seconds mod 60.
2. If minutes ≥ 60: hours + minutes ÷ 60, minutes = minutes mod 60.
3. If hours ≥ 24: day of month + hours ÷ 24, hours = hours mod 24.
4. If day of month > **31** (whatever the month): month + 1, day = 1.
5. If month > 12: month = 1.

Bytes wrap at 256. The day of week is not changed.

### Game clock: passing time **[V]**

Used by the game logic after the player is wasted or busted (game page, phase 4); argument *n*
minutes.

1. *m* = minutes + *n*; if *m* ≥ 60: hours + *m* ÷ 60, *m* = *m* mod 60.
2. If hours ≥ 24: *k* = hours ÷ 24, hours = hours mod 24; *k* times: day of week + 1 (above 7
   wraps to 1) and statistic 134 + 1.0.
3. Set the time of day (hours, *m*, day of week). The day of week is never 0, so the day of
   month advances by **exactly one** on every call, even when no day passed and even when
   several days passed **(original bug)**.
4. The pickups are told that *n* × 1000 ms passed (pickups page, phase 4).

### Game clock: next or previous day **[V]**

A script command moves the date by one day:

- Forward: day + 1; if day **>** the month's day count: day = 1, month + 1 (13 → 1). Day of
  week + 1 (8 → 1).
- Backward: day − 1; if 0: month − 1 (0 → 12) and day = that month's day count. Day of week − 1
  (0 → 7).

### Game clock: queries **[V]**

- **Minutes until a time of day** (h, m): target = h × 60 + m, now = hours × 60 + minutes; if
  target < now, target + 1440; result = target − now (0 when equal).
- **Is the hour in a range** (on, off), half-open [on, off): if on ≤ off: on ≤ hours < off;
  otherwise (range over midnight) hours ≥ on or hours < off. Minutes are ignored.

### Game clock: store and restore **[V]**

**Store** copies month, day, hours, minutes and seconds and sets the "stored" flag. **Restore**
copies them back. It does not restore the day of week (never stored), does not clear the flag
and does not reset the last minute tick, so the next per-frame update recomputes the seconds from
the current game ms. Both are script commands.

## Interactions

- [frame.md](frame.md): when the timer update runs, the frame limiter, the game step that runs
  the clock update.
- [startup.md](startup.md): when timer and clock are initialised, stopped and restarted.
- [conventions.md](conventions.md): how systems scale their constants by *t*.
- [../world/world.md](../world/world.md) and every system page: readers of *t*, game ms and the
  frame counter.
- Writers of the time scale and the pause flags: the menu (pause), cheats, scripts, stunt jumps,
  the player, the photograph effect (their pages, phases 3–5).
- Save games store and restore the clock (including ms per game minute and the last minute
  tick) and the time scale (save page, phase 4).
- The audio engine uses pause-mode ms (audio pages).

## Fidelity notes

- **Truncation drift**: game ms gains floor(frame ms) per frame, not the exact frame length. Do
  not keep a fractional remainder: the original does not.
- *t* is computed from the frame's own measured length (no smoothing, no averaging).
- The time step lower floor 0.01 applies to the non-clipped step only when not paused and no
  photo freeze; *t* in pause is 1e-5, never 0. Code that divides by *t* relies on this.
- The month rollover tests differ: the per-minute update uses "day ≥ day count" (so in normal
  play a month shows days 1 to count − 1: January ends on the 30th, February on the 28th)
  **(original bug)**; the one-day script command uses "day > day count"; normalise always uses 31.
- Ticks per ms uses only the low 32 bits of the counter frequency and an integer division; the
  millisecond readout for the frame limiter uses only the low 32 bits of the counter.
- The time step is clamped at 3.0, game ms at +300 per frame, independently: after a 1 s stall
  *t* = 3.0 (60 ms) but game ms + 300.
- The clock's elapsed test is signed and strictly greater: with 1000 ms per minute a minute is
  added on the first frame where at least 1001 game ms have passed since the last tick, but the
  last tick advances by exactly 1000, so the long-run rate is one minute per 1000 game ms.

## Open questions

- Which cheats are numbers 11, 55 and 56 (fast clock, two clock freezes) is owned by the cheats
  page (phase 4).
- The script command numbers that set, store, restore and step the clock are owned by the script
  pages (phase 4).
- The meaning of statistic 134 (incremented once per game day) is owned by the statistics page.
