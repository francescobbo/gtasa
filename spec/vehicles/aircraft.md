# Aircraft: planes and helicopters

## Purpose

Planes and helicopters are automobiles that can leave the ground. They keep the whole automobile
frame update (body, wheels, suspension, damage: [automobile.md](automobile.md)) and add a
**flight model**: thrust, lift, drag, control surfaces and self-righting forces computed from a
per-aircraft table of 21 handling coefficients. This page describes how the player and the AI
fill the four flight controls, how the propeller and the rotor spin up and down, the landing gear,
the Hydra's swivelling nozzles, the flight forces themselves, the height ceiling, rotor blades
striking things, and the aircraft-specific crash, fire and water rules. Ambient air traffic and
the police helicopters are described only where they set flight values.

## Concepts

- **Aircraft models.** The IDE type (`plane` or `heli`, [formats/ide.md](../formats/ide.md)) makes
  a vehicle a plane or a helicopter **[O]**:

  | Kind | Models (ID name) |
  |---|---|
  | Plane | 460 skimmer, 464 rcbaron, 476 rustler, 511 beagle, 512 cropdust, 513 stunt, 519 shamal, 520 hydra, 539 vortex, 553 nevada, 577 at400, 592 androm, 593 dodo |
  | Helicopter | 417 leviathn, 425 hunter, 447 seaspar, 465 rcraider, 469 sparrow, 487 maverick, 488 vcnmav, 497 polmav, 501 rcgoblin, 548 cargobob, 563 raindanc |

  The `vortex` (a hovercraft) and the `skimmer` (a seaplane) are planes to the engine. `rctiger`
  (564) and `rcbandit` (441) are cars, not aircraft.
- **Remote-control (RC) vehicles.** Setting the model gives a vehicle the *RC* flag when its model
  is 441, 464, 465, 501 or 564 (not 594 `rccam`) **[V]** (writer-read). Among aircraft the RC
  ones are `rcbaron` (plane) and `rcraider`, `rcgoblin` (helicopters). The flag selects other
  flight modes and other damage rules below.
- **Body axes and symbols** as on [core/conventions.md](../core/conventions.md) and
  [boat.md](boat.md): R right, F forward, U up (unit rows of the body matrix), *v* move speed,
  *ω* turn speed, *m* mass, *J* turn mass, *t* time step ([core/timer.md](../core/timer.md)),
  *C* the centre-of-mass offset turned into world axes. **Move force** and **turn force at an
  offset** are the impulse operations of [physics/rigid-body.md](../physics/rigid-body.md).
  "×*t*" is written where the original multiplies by the time step. *g* = 0.008 is the weight
  per unit mass per step (the force that cancels gravity is *m* × 0.008 × *t*).
- **Flight controls.** Every aircraft stores four control values: **yaw**, **pitch**, **roll**
  and **throttle**, nominally in [−1, 1]. The player's pad (*Player input*), the AI
  ([paths/traffic.md](../paths/traffic.md)) or the crash behaviour (*Crash*) writes them; the
  per-frame flight driver reads them and passes them to the flight model.
- **Flight model modes.** One shared function computes the flight forces. Its first argument is a
  mode:

  | Mode | Used by |
  |---|---|
  | 1 | `rcbaron` |
  | 2 | RC helicopters |
  | 3 | other planes; every car while the cars-fly cheat is on; the boats' fly cheat uses 5 |
  | 5 | boats while the boats-fly cheat is on ([boat.md](boat.md)) |
  | 6 | other helicopters; the Hydra in hover |
  | 0, 4, 8 | no caller: **(dead in the original)** |

  Modes 1, 3 and 5 run the **plane model**, modes 2 and 6 the **helicopter model** (*Flight
  model* below).
- **Airspeed** *a*: the move speed minus the wind. **Forward airspeed** *f* = *a* · F.
- **Propeller speed** (planes) and **rotor speed** (helicopters): one float each, in radians per
  step. They animate the blades, drive the engine sound and gate the flight model.
- **Height above the ceiling** *h*: how far the aircraft is above the altitude where its lift and
  thrust start to fade (*Height ceiling*). Negative means "below".
- **Landing gear angle**: 0 = down, 1 = up; between them the gear moves; a negative value
  means "going down" (*Landing gear*).
- **Nozzle angle** (Hydra only): an integer 0 … 5000; 5000 = nozzles pointing down (hover).

## Data

### Per-aircraft state

| State | Type | Start | Meaning |
|---|---|---|---|
| Yaw, pitch, roll, throttle | 4 floats | 0 (planes: an AI throttle copy starts at 1) | flight controls |
| Propeller speed (planes) | float | 0 | radians per step |
| Propeller angle (planes) | float | 0 | 0 … 2π |
| Rotor speed (helicopters) | float | 0 | radians per step |
| Main and tail rotor angles (helicopters) | 2 floats | 0 | −2π … 0 |
| Landing gear angle (planes) | float | 0 | see *Landing gear* |
| Nozzle angle (Hydra) | int16 | 5000 | see *Hydra nozzles* |
| Stall time (planes) | int, ms | 0 | time spent above the stall angle this frame, handed to the engine sound and cleared |
| Damage wave (planes) | unsigned int | 0 | a random clock that makes damaged engines sputter |
| Started-flying time (planes) | int, ms | 0 | the last time a wheel touched; the AI take-off phase uses it |
| Smoke trail on (planes) | flag | off | `cropdust` and `stunt` smoke |
| Crash yaw (helicopters) | float | random in [2, 8) | the yaw a crashing AI helicopter spins with |
| AI altitudes, headings | floats | see *AI flight* | autopilot targets |

### The flying record at run time

The `$` lines of [formats/handling.md](../formats/handling.md) give 21 coefficients. Each aircraft
points at the record of its model's handling ID (the Hydra in hover borrows the `hunter` record).
Their run-time use **[V]** (see *Flight model*):

| Coefficient | Plane model | Helicopter model |
|---|---|---|
| Thrust | engine force per unit mass, × 0.008 | lift per unit throttle, × 0.008 |
| Thrust fall-off | how thrust fades with forward speed | how lift fades with climb rate |
| Yaw | rudder torque per unit yaw × forward speed | tail-rotor torque per unit yaw |
| Yaw stability | weather-vane torque from the tail's side speed | the same from the side speed |
| Side slip | side force from the side airspeed | the same |
| Roll | aileron torque per unit roll × forward speed | roll torque per unit roll |
| Roll stability | torque that levels the wings | stick scale of the horn hover-assist |
| Pitch | elevator torque per unit pitch × forward speed | pitch torque per unit pitch |
| Pitch stability | torque from the tail's vertical speed | stick scale of the horn hover-assist |
| Form lift | lift at zero angle of attack | limit of the self-righting lean |
| Attack lift | lift per radian of angle of attack | self-righting gain |
| Gear-up resistance | air resistance factor with the gear up; ≥ 1 disables the gear toggle | – |
| Gear-down lift | lift factor while the gear is not fully up | – |
| Wind multiplier | how much of the wind enters the airspeed | the same, and the wind's tilt of "level" |
| Move resistance | – | speed damping per step |
| Turn resistance x, y, z | turn speed damping per step about R, F, U | the same |
| Speed resistance x, y, z | extra turn damping that grows with the turn rate | the same |

The car record of an aircraft is used as for any automobile: mass, turn mass, centre of mass,
suspension, brakes. Its drag multiplier sets the air resistance (*Landing gear*), its steering
lock the nose-wheel steering. The transmission is never used: helicopters and planes get no drive
force from the engine ([engine-transmission.md](engine-transmission.md)).

### Built-in constants **[V]**

| Value | Meaning |
|---|---|
| 0.05, 0.18, 0.34 | propeller speed: minimum, idle, maximum |
| 0.01 | propeller speed easing factor per step |
| 0.22 | rotor speed above which spin-up stops |
| 0.15 | rotor speed above which a helicopter flies |
| 5000 | Hydra nozzle angle: fully down |
| 3000 | Hydra nozzle angle from which it hovers |
| 0.75 | damage-wave random spread (± 75 %) |
| 2500 | damage-wave period |
| 1.5 | top move speed of every flying vehicle (units per step) |
| 0.2 | top turn speed of every flying vehicle (radians per step) |

## Behaviour

(to be filled)

## Interactions

## Fidelity notes

## Open questions
