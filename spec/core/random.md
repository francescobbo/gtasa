# Random numbers

## Purpose

Almost every system of the game draws random numbers: traffic and pedestrian choice, AI
decisions, damage, effects, speech, radio, weather. All of them draw from **one** generator, the
C runtime's `rand()`. This page describes that generator exactly, when it is reseeded, the
formulas the game uses to turn its output into ranges, and what this means for determinism.

## Concepts

- **Generator state**: one 32-bit number. Each draw advances it.
- **Draw**: one call of the generator; it returns an integer 0–32767.
- **Seed**: a value written into the state.
- **Range formula**: the arithmetic a caller applies to a draw to get, for example, a float in
  [a, b] or an integer below *n*. The formulas differ between call sites; they are listed below.

## Data

### The generator **[V]**

The linear congruential generator of the Microsoft C runtime:

- state ← (state × **214013** + **2531011**) mod 2³²
- draw = (state >> 16) AND **0x7FFF** (bits 16–30 of the new state; 0 to 32767)

The state belongs to the **thread** (each thread has its own copy) and starts at **1** when the
thread first uses the runtime. A seed call sets the state to the seed value (all 32 bits).
**[V]** (writer-read; see *Threads* for which threads draw)

With the initial state 1 the first draws are 41, 18467, 6334, 26500, 19169 **[O]** (computed
with the formula).

## Behaviour

### Range formulas **[V]** unless marked

The game converts draws in a few ways. Across the 912 calls of the generator in the game code
**[O]** (count from the disassembly, check script):

| Form | Result | Calls |
|---|---|---|
| **Unit float, inclusive**: draw / 32767.0 (double), rounded to float | [0, 1], 1.0 possible | ≈ 310 |
| **Unit float, exclusive**: (draw AND 0xFFFF) × (1/32768) (the double 3.0517578125e-05), rounded to float | [0, 32767/32768] | ≈ 245 |
| **Modulo**: draw mod *n* | 0 … *n* − 1, slightly biased toward small values unless *n* divides 32768 | most of the rest; e.g. mod 10000 for effects |
| **Bit mask**: draw AND (2^k − 1) | 0 … 2^k − 1 (k = 1, 2, 3, 6, 8, 14 seen) | most of the rest |

Because draw ≤ 32767, "AND 0xFFFF" never changes it. The two unit-float forms differ: the first
can return exactly 1.0; the second never reaches 1.0.

Common uses of the unit floats, and the shared helper functions built on them:

- **Float in [a, b]**: a + (b − a) × u with u from the *inclusive* form. One shared helper
  computes exactly float(draw / 32767.0) × (b − a) + a, in that order, the multiply and add in
  float. **[V]** (writer-read)
- **Integer in [lo, hi)**: lo + truncate(u × (hi − lo)) with u from the *exclusive* form,
  rounded to float before the multiply; the product (float × integer, rounded to single
  precision, see [math.md](math.md) *x87 precision mode*) is truncated toward zero. One shared
  helper does this (≈ 190 calls) **[V]**. With hi > lo the result is lo … hi − 1; hi itself
  is never returned.
- **Audio helpers** **[V]**:
  - integer in [lo, hi] (inclusive): lo + truncate(u × (hi − lo + 1)) with the exclusive u;
  - float in [lo, hi]: (hi − lo) × u + lo with the inclusive u;
  - "true with probability p": if p ≥ 1.0, return true **without drawing**; else draw an
    inclusive u and return u < p.
- **Effects**: (draw mod 10000) × 0.0001 (float constant 9.9999997e-05) for [0, 0.9999], and
  (draw mod 10000) × 0.0002 − 1 for [−1, 0.9998]. **[O]** (constants seen after the draw calls)

Each system page gives the exact form at each of its call sites. An implementer must use the
exact form: the inclusive and exclusive unit floats give different values for the same draw
and different end-point probabilities.

### Seeding **[V]**

The main thread's state starts at 1. It is reseeded only at these places (the complete list of
seed calls in the exe):

| When | Seed | State afterwards |
|---|---|---|
| Loading screens are loaded (start-up) | low 32 bits of the high-resolution performance counter | **not restored**: the whole game continues from a clock-based state |
| An entity's entry-exit 2D effect is processed, if the effect's flag asks for a daily random choice | game day number + the entity's **memory address**; the day is reduced by 1 when the effect's on-hour is later than its off-hour (a window over midnight) and the current hour is before the off-hour | not restored |
| Vehicle route choice, for a vehicle with a forced route seed (non-zero): four route-planning steps each reseed | the vehicle's 16-bit route seed | not restored |
| Interior furnishing (not for interiors of the type with code `c`, which keep the current state) | from the interior's configured seed and position values, each truncated to an integer (interiors page, phase 4) | not restored |
| Procedural objects placed on a collision triangle | sum of the nine vertex coordinates + the model number, rounded to float, then truncated to an integer | **restored**: one draw is taken first and used as the seed afterwards |
| Plants drawn by the plant renderer | each plant's own stored seed (truncated to an integer), before each plant | **restored** in the same way around the whole batch |
| Film grain noise texture refill (only when a refill is requested) | the wall-clock time in seconds + the game time in ms, then the elapsed high-resolution timer in ms; during the 65 536 draws of the refill, reseeded every 100 draws with an incrementing counter + the wall-clock seconds + the game ms | not restored |
| Noise texture creation | 10 | not restored |

"Restored" means: the caller draws one value r, seeds with its own seed, draws what it needs,
then seeds with r. This keeps the placement of procedural objects and plants the same on every
visit, but it does **not** return the generator to the state it had before: the state becomes
r, a value 0–32767, not the old 32-bit state. **(original behaviour)**

### Threads **[V]**

The game creates four other threads (file streaming and audio streaming). No direct call path
from them reaches the generator; their indirect calls (audio decoders) were not all followed.
Even if one drew, it would use its own state (the state is per thread), so the main thread's
sequence is not affected.

## Interactions

- Every system page that draws random numbers gives its call sites and forms.
- [timer.md](timer.md): the order of the per-frame updates decides the order of the draws.

## Fidelity notes

- **The game is not deterministic across runs.** The generator is seeded from a hardware clock
  when the loading screens are set up (start-up), the film grain reseeds from the clock, and the
  entry-exit seed uses a memory address. Two runs
  of the original with the same input do not produce the same random sequence.
- Within a run, the sequence of values is fully determined by the **number and order of draws**.
  Any extra or missing draw (for example an extra probability test, or a test that the original
  skips because p ≥ 1) shifts every later random choice of every system. Replays and vehicle
  recordings therefore do not rely on the generator to reproduce motion: they store the results
  ([../formats/vehicle-recordings.md](../formats/vehicle-recordings.md)).
- The film grain refill reseeds the one shared generator from the clock. Every random choice of
  gameplay after a refill comes from a clock-based state.
- Forced route seeds make a scripted vehicle's route choices repeatable, because the vehicle
  reseeds before each choice.
- The "restore" of procedural objects and plants collapses the state to 15 bits. A faithful
  implementation reproduces the collapse, not a full save and restore of the state.
- Use 32-bit unsigned arithmetic for the state (wrap-around is intended).
- Seeds made from float sums (procedural objects, plants, interiors) depend on the
  single-precision arithmetic of the original ([math.md](math.md), *x87 precision mode*):
  computing them in double can change the truncated seed and so the whole placement.

## Open questions

- Whether an implementer should reproduce the clock seed (it only makes runs differ) or use a
  fixed seed; both are faithful to the original's distribution.
- The memory-address part of the entry-exit seed cannot be reproduced; any value that is
  constant per entity for the session gives the same behaviour class.
