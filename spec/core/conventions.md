# Units, axes and frame conventions

## Purpose

Every other page gives positions, speeds, angles and per-frame constants. This page says what
unit each one is in, how the world axes are laid out, how a heading is measured, how the engine
stores an orientation, and how the "per frame" values of the game are scaled to real time. An
implementer who gets one of these conventions wrong gets mirrored maps, cars that turn the wrong
way, or physics that runs at the wrong speed.

## Concepts

- **World space**: one fixed coordinate system for the whole map. All positions in the map
  files, the path files and the scripts are world positions.
- **Local space** (model space): the coordinate system of one model or entity. The entity's
  matrix maps local space to world space.
- **Time step**: a float that says how long the current frame is, in units of
  **1/50 second** (20 ms). A frame of exactly 20 ms has the time step 1.0. Most per-frame
  constants of the game are "per 1/50 s" and are multiplied by the time step. The timer page
  owns the exact computation and its limits: [timer.md](timer.md).
- **Heading**: the rotation of an entity about the vertical axis.

## Data: units **[D]** unless marked

| Quantity | Unit inside the engine | Notes |
|---|---|---|
| Distance, position | **metre** (1 world unit = 1 m) | Consistent with every conversion in the files: maximum velocity in km/h × 1/180 gives the internal speed (below); collision vertices are metres × 128; IFP translations are metres. |
| Game time | integer **milliseconds** | Script timers and waits, ped and task timers, the game clock. |
| Frame length | time step, **1.0 = 20 ms** | [timer.md](timer.md). Animation advances by time step ÷ 50 **seconds** per frame (so 1.0 → 0.02 s). |
| Speed (move speed) | **metres per 20 ms** | × 50 = m/s, × 180 = km/h. The handling file's maximum velocity is converted with the float nearest 1/180 ([../formats/handling.md](../formats/handling.md)). |
| Acceleration | metres per 20 ms, per 20 ms | Example: gravity removes **0.008** × time step from the vertical speed each frame, which is 0.008 × 50 × 50 = **20 m/s²** **[V]**. |
| Turn speed | radians per 20 ms | Applied like move speed. |
| Angle | **radians** in all internal state | Matrices, headings, physics. |
| Angle at interfaces | **degrees** | Script commands take and return headings in degrees (0–360); some data files use degrees (handling steering lock, ped heading change rate, see their pages). The conversions use π as the single-precision value **3.1415927410125732**. |
| Animation data times | seconds; compressed IFP keys in 1/60 s | [../formats/ifp.md](../formats/ifp.md) |
| Melee and some ped timings in data files | frames at **30 fps** | [../formats/ped-config.md](../formats/ped-config.md); converted with 1/30 when loaded. |

Two "frame" rates exist: physics and most gameplay constants are per **1/50 s**; some animation
data is in frames at **30 fps** (or 60 fps for compressed keys). They are not interchangeable.

## Data: axes **[D]**

- The world is **right-handed** with **Z up**. Gravity acts along −Z.
- **+Y is north** (the top of the map and radar), **+X is east**. The radar map is cut into
  12 × 12 tiles of 500 m covering −3000 to +3000 in X and Y; tile row 0 is the row with the
  largest Y.

### World bounds

The playable map covers **−3000 ≤ x < 3000** and **−3000 ≤ y < 3000** metres. The engine's
fixed grids (world sectors, zones, radar tiles, time-cycle boxes) are sized for this square; see
the world pages ([../world/](../world/)) for the grids and for what happens outside it.
**[O]** Every text IPL instance of the game lies inside it: x from −2963.5 to 2994.1, y from
−2913.1 to 2956.4 (check script). Z has no fixed bound: building interiors are placed high
above the map, up to Z ≈ 1071 **[O]**.

Regions by placement **[O]**: Los Santos is in the south-east (x > 0, y < 0), San Fierro in the
west (x < −1000), Las Venturas in the north-east (x > 800, y > 500).

## Behaviour

### Matrix convention **[V]**

An orientation and position is a 4 × 3 matrix stored as four vectors:

| Vector | Meaning |
|---|---|
| **R** ("right") | The entity's local +X axis in world space. |
| **F** ("forward") | The local +Y axis. A vehicle drives and a ped walks along +F. |
| **U** ("up") | The local +Z axis. |
| **P** | The position of the local origin in world space. |

A local point (x, y, z) goes to world space as

  world = P + x·R + y·F + z·U

and a local direction the same way without P. For a rigid (orthonormal) matrix, a world point
goes to local space as (R·d, F·d, U·d) with d = world − P (the inverse is the transpose; see
[math.md](math.md)). R × F = U for a proper rotation.

The four vectors are stored in the order R, F, U, P, which is also the order of the three rows
and the position in a RenderWare frame matrix in a DFF file ([../formats/dff.md](../formats/dff.md)).
RenderWare calls them *right*, *up*, *at*, *pos*: RenderWare's "up" is this page's **forward**
and its "at" is this page's **up**. The names are a known trap; the meaning above is what the
game's code uses.

A product A·B means "first B, then A": its vectors are A applied to the vectors of B, and its
position is A applied to B's position (with A's translation). See [math.md](math.md).

### Heading **[V]**

The heading *h* is a rotation about +Z, in radians:

- **h = 0**: the entity faces **+Y** (north).
- **Positive h turns counter-clockwise seen from above**: h = +π/2 faces −X (west),
  h = −π/2 faces +X (east).
- Forward vector of heading h: F = (−sin h, cos h, 0). Right vector: R = (cos h, sin h, 0).

**Heading from a matrix**: h = atan2(−F.x, F.y). The result is in [−π, π] (−π only for an
exactly south-facing F with F.x = +0, by the sign rules of atan2). Only F is used: a
tilted entity reports the heading of its forward vector projected on the ground.

**Setting a heading** on an entity with a matrix replaces the rotation with a pure rotation
about Z: R = (cos h, sin h, 0), F = (−sin h, cos h, 0), U = (0, 0, 1). The position is kept.
Any tilt is lost. An entity without a matrix (a simple placement) stores only position and
heading, and builds the same matrix when it needs one.

The script interface uses degrees with the same zero direction and sign (degrees =
h × 180 / π). **[D]** For example the script command that returns the heading of a 2D vector
takes its angle from +X (see [math.md](math.md), *angle of a vector*), subtracts 90° and adds
360° until the result is not negative, so it returns 0–360. Each command's own range is on the
script pages (phase 4).

### Two angle conventions **[V]**

The engine measures angles in two ways. Mixing them is a common error:

| Convention | Zero direction | Positive direction | Typical range | Used by |
|---|---|---|---|---|
| **Heading** | +Y | counter-clockwise | (−π, π] | entity heading, heading between two points |
| **Angle of a vector** | +X | counter-clockwise | [0, 2π) | the "arctangent of x, y" helper |

Heading = angle of the vector − π/2 (then wrapped). The helpers that produce each are in
[math.md](math.md).

### Scaling by the time step **[D]**

The game writes its constants for one 1/50 s step and scales them by the time step *t* of the
frame ([timer.md](timer.md)). Three patterns cover almost all uses; each system page says which
one applies to each constant:

1. **Rates** are multiplied by *t*: position += speed × *t*; speed += acceleration × *t*;
   angle += turn rate × *t*. **[V]** for the position and gravity updates.
2. **Damping factors** are raised to the power *t*: speed × k^*t*, so that a factor k per
   1/50 s gives the same decay at any frame rate.
3. **Counters and timers** in milliseconds advance by the frame's milliseconds, not by *t*.

A step of 1.0 is exactly the original's frame at 50 fps. At other frame rates the result is the
same only to first order: pattern 1 integrates differently at different step sizes. The
original does not sub-step (except where a system page says so), so its behaviour changes
slightly with the frame rate; a faithful engine uses the same step formula.

## Interactions

- [timer.md](timer.md): computes the time step and the millisecond clock.
- [math.md](math.md): matrix, vector and angle helpers that implement these conventions.
- [entities.md](entities.md): entities store either a full matrix or a simple placement
  (position + heading).
- [../formats/dff.md](../formats/dff.md), [../formats/ipl.md](../formats/ipl.md): file data in
  these units (IPL rotations are stored inverted, see that page).

## Fidelity notes

- Do not mix up RenderWare's names ("up" = forward, "at" = up) with the meaning.
- Heading 0 is north (+Y), not east. The "angle of a vector" helper is the exception and starts
  at east (+X).
- Physics constants are per 1/50 s, animation data per 1/30 s or 1/60 s. Converting one with the
  other's rate makes the game run 5/3 too fast or too slow.
- Gravity is 20 m/s² in real units, about twice the Earth's.
- All gameplay arithmetic of the original runs at single precision, even where its constants
  are doubles: see [math.md](math.md), *x87 precision mode*.

## Open questions

- The exact limits of the time step (lower and upper clamps, pause behaviour) belong to
  [timer.md](timer.md).
- Behaviour of entities outside ±3000 m (sector clamping, wrapping) belongs to the world pages.
