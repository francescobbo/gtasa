# Input: keyboard, mouse and game controllers

## Purpose

The game logic never reads a device. It reads a **logical pad**: a small set of buttons and
analog sticks with fixed meanings, the same on every platform the engine was built for. The input
layer reads the keyboard, the mouse and one game controller once per frame, turns the bound keys
and buttons into pad values through a table of **control actions**, merges the three sources into
one pad state and keeps the previous frame's state for "just pressed" and "just released" tests.
Gameplay code then asks the pad questions ("accelerate?", "fire just pressed?") whose answers
depend on a **pad configuration**, on the player's options and on reasons that disable the
controls. The same layer collects typed keys for cheat codes and keeps the vibration state.

The detailed default bindings and the cheat-code list are in the companion page
[input-bindings.md](input-bindings.md).

## Concepts

- **Pad**: the logical controller. There are **two pads** (index 0 and 1). Only pad 0 receives
  input from the devices of a PC; pad 1 stays idle (its queries return the "nothing pressed"
  answers) **[D]**.
- **Pad state**: 24 signed 16-bit values, written here **P0 … P23**. P0–P3 are the two analog
  sticks, the rest are buttons. A button value is 0 (up) or 255 (down); a stick value is −128 …
  +128 (see *Data*).
- **New and old state**: each pad keeps this frame's state ("new") and last frame's ("old").
  *Held* = new ≠ 0. *Just pressed* = new ≠ 0 and old = 0. *Just released* = new = 0 and old ≠ 0.
- **Temporary states**: three more pad states per pad, one per device class (keyboard, joystick,
  mouse). Each frame the bound inputs are written into them; they are merged into the new state
  and then zeroed.
- **Control action**: one of 59 named functions of the controls menu (`PED_SPRINT`,
  `VEHICLE_HORN`, …). An action has up to **4 bindings**: two keyboard keys, one mouse button, one
  controller button. Pressing any binding writes the action's pad value.
- **Key code**: the engine's number for a keyboard key (characters by their character code,
  other keys 1000–1055, 1056 = "no key").
- **Control method**: a player option, *mouse + keys* or *joypad*. It changes a few bindings,
  some query results and which settings the menu offers.
- **Pad configuration** (pad mode 0–3): selects which pad word answers which gameplay question.
  The PC game always uses configuration 0 unless a saved game carries another value (see
  *Pad configurations*).
- **Disable reasons**: a set of bit flags per pad. While any flag is set, almost every gameplay
  query answers "nothing pressed". Separate per-action flags block single actions (jump, duck,
  fire, …).
- **Front end**: the pause and options menus. While the front end is open, the keyboard and mouse
  bindings are not applied and controller buttons use a fixed mapping.

## Data

### The pad state **[D]**

| Word | Kind | Value range | Written by (default meaning) | Script button number |
|---|---|---|---|---|
| P0 | left stick X | −128 (left) … +128 (right) | walk left/right, steer left/right | 0 |
| P1 | left stick Y | −128 (forward / up) … +128 (back / down) | walk forward/back, lean forward/back | 1 |
| P2 | right stick X | −128 (left) … +128 (right) | first-person look left/right, turret left/right | 2 |
| P3 | right stick Y | +128 (up) … −128 (down) | first-person look up/down, turret up/down | 3 |
| P4 | button | 0 / 255 | fire alternative, answer phone, vehicle fire alternative | 4 |
| P5 | button | 0 / 255 | cycle weapon left, vehicle look left | 5 |
| P6 | button | 0 / 255 | lock target, handbrake | 6 |
| P7 | button | 0 / 255 | cycle weapon right, vehicle look right | 7 |
| P8 | d-pad up | 0 / 255 | group control forward, radio station up | 8 |
| P9 | d-pad down | 0 / 255 | group control back, radio station down | 9 |
| P10 | d-pad left | 0 / 255 | conversation no | 10 |
| P11 | d-pad right | 0 / 255 | conversation yes | 11 |
| P12 | button (start) | 0 / 255 | (no action; see *Front end*) | 12 |
| P13 | button (select) | 0 / 255 | change camera view | 13 |
| P14 | face button | 0 / 255 | jump, brake, sniper zoom in | 14 |
| P15 | face button | 0 / 255 | enter / exit vehicle | 15 |
| P16 | face button | 0 / 255 | sprint, accelerate, sniper zoom out | 16 |
| P17 | face button | 0 / 255 | fire, vehicle fire | 17 |
| P18 | stick click | 0 / 255 | duck, horn | 18 |
| P19 | stick click | 0 / 255 | look behind, toggle sub-missions | 19 |
| P20 | flag | 0 / 255 | network talk | – |
| P21 | flag | 0 / 255 | sneak (walk slowly) | – |
| P22 | flag | 0 / 255 | vehicle mouse look | – |
| P23 | flag | 0 / 255 | radio track skip | – |

The script commands that read a pad button take the word number 0–19 as their "button" argument
**[V]**; words 20–23 cannot be read by scripts. Stick values from a controller can be any value in
the range; keys and buttons give exactly ±128 or 255.

The "has input" test of a pad state (used for the last-touched time) looks at words **P0–P19
only** **[V]**.

### Per-pad record **[D]**

| Item | Type | Meaning |
|---|---|---|
| New state, old state | 2 × pad state | see above |
| Temporary states | 3 × pad state | keyboard, joystick, mouse; zeroed every frame |
| Steering history | 10 × int16 | the left-stick X value of the last 10 frames, newest first |
| Steering delay | int32, 0–9 | which history entry the steering query returns (script "drunk driving" control) |
| Pad configuration | uint16, 0–3 | see *Pad configurations*; saved in the save file |
| Disable reasons | uint16 bit set | see *Disabling the player's controls* |
| Per-action disables | 7 bytes | enter/exit vehicle, duck, fire, fire with the alternative button, cycle weapon, jump, show vital stats |
| Apply brakes | byte | set by a script command; read by the car physics (phase 3) |
| Horn history | 5 bytes + index | the horn button of the last 5 frames (ring buffer) |
| Just out of front end | byte, counts down | non-zero for a few frames after leaving the menu or a cutscene |
| Last touched time | int32 ms | game time of the last frame with any input on this pad |
| Shake state | duration int16, frequency uint8, end time uint32, last frequency uint8 | vibration request, see *Vibration* |
| Unknown byte | byte | cleared by *Clear* when its second argument is set; meaning **[?]** |

### Keyboard state **[V]**

Three copies: *temporary* (written by key events as they arrive), *new* (this frame) and *old*.
Each holds one 16-bit value per key: 255 = down, 0 = up. Keys are identified by **key codes**:

- **Character keys**: the character the key produces without modifiers, as Windows
  `MapVirtualKey(vk, MAPVK_VK_TO_CHAR)` gives it, if below 255. Letters are therefore the
  **upper-case** ASCII letters, the digit row is `0`–`9`, the space bar is 32, punctuation keys
  give the character of the user's keyboard layout.
- **Other keys**:

| Code | Key | Code | Key | Code | Key |
|---|---|---|---|---|---|
| 1000 | Escape | 1019 | Up arrow | 1038 | Numpad 0 (and Insert without the extended flag) |
| 1001–1012 | F1–F12 | 1020 | Down arrow | 1039 | Numpad Enter |
| 1013 | Insert | 1021 | Left arrow | 1040 | Scroll Lock |
| 1014 | Delete | 1022 | Right arrow | 1041 | Pause |
| 1015 | Home | 1023 | Numpad / | 1042 | Backspace |
| 1016 | End | 1024 | Numpad * | 1043 | Tab |
| 1017 | Page Up | 1025 | Numpad + | 1044 | Caps Lock |
| 1018 | Page Down | 1026 | Numpad − | 1045 | Enter |
| | | 1027 | Numpad . (and Delete without the extended flag) | 1046 | Left Shift |
| | | 1028–1032 | Numpad 1–5 | 1047 | Right Shift |
| | | 1033 | Num Lock | 1048 | Shift (one key, older Windows) |
| | | 1034–1037 | Numpad 6–9 | 1049 / 1050 | Left / Right Ctrl |
| | | | | 1051 / 1052 | Left / Right Alt |
| | | | | 1053 / 1054 / 1055 | Left Windows / Right Windows / Menu key |
| | | | | 1056 | no key |

The arrow keys and the six keys above them are told apart from the numpad by the Windows
"extended key" flag: without it they give the numpad codes (Home → 1035, Up → 1036, Page Up →
1037, Left → 1031, Right → 1034, End → 1028, Down → 1029, Page Down → 1030, Insert → 1038,
Delete → 1027). Ctrl and Alt likewise give the right-hand code with the flag. **[V]**

### Mouse state **[V]**

Three copies: *new* (read this frame), *current* and *previous*. Each has: left, right and middle
button, wheel-up, wheel-down, extra button 1, extra button 2 (bytes, non-zero = down), the wheel
movement and the X and Y movement in device counts for this frame (floats). Mouse buttons in
bindings are numbered **1 left, 2 middle, 3 right, 4 wheel up, 5 wheel down, 6 extra 1,
7 extra 2**.

### Controller state **[V]**

The engine polls **one** controller (user index 0 for XInput, the first enumerated DirectInput
game controller otherwise). Its buttons are numbered **1–16** (a 17th is read but never used).
Its analog axes become four floats in −1 … +1 (left X, left Y, right X, right Y). The engine also
remembers the DirectInput device's vendor and product ID: the device with vendor **0x3427** and
product **0x1190** gets its own default layout for buttons 1–4.

### Control actions **[V]**

The identifiers are the names used by `~k~~NAME~` in the text files
([../formats/gxt.md](../formats/gxt.md)). Actions 28, 53 and 58 have no name (an empty name never
matches a token).

| # | Identifier | # | Identifier |
|---|---|---|---|
| 0 | `PED_FIREWEAPON` | 30 | `TOGGLE_SUBMISSIONS` |
| 1 | `PED_FIREWEAPON_ALT` | 31 | `VEHICLE_HANDBRAKE` |
| 2 | `PED_CYCLE_WEAPON_RIGHT` | 32 | `PED_1RST_PERSON_LOOK_LEFT` |
| 3 | `PED_CYCLE_WEAPON_LEFT` | 33 | `PED_1RST_PERSON_LOOK_RIGHT` |
| 4 | `GO_FORWARD` | 34 | `VEHICLE_LOOKLEFT` |
| 5 | `GO_BACK` | 35 | `VEHICLE_LOOKRIGHT` |
| 6 | `GO_LEFT` | 36 | `VEHICLE_LOOKBEHIND` |
| 7 | `GO_RIGHT` | 37 | `VEHICLE_MOUSELOOK` |
| 8 | `PED_SNIPER_ZOOM_IN` | 38 | `VEHICLE_TURRETLEFT` |
| 9 | `PED_SNIPER_ZOOM_OUT` | 39 | `VEHICLE_TURRETRIGHT` |
| 10 | `VEHICLE_ENTER_EXIT` | 40 | `VEHICLE_TURRETUP` |
| 11 | `CAMERA_CHANGE_VIEW_ALL_SITUATIONS` | 41 | `VEHICLE_TURRETDOWN` |
| 12 | `PED_JUMPING` | 42 | `PED_CYCLE_TARGET_LEFT` |
| 13 | `PED_SPRINT` | 43 | `PED_CYCLE_TARGET_RIGHT` |
| 14 | `PED_LOOKBEHIND` | 44 | `PED_CENTER_CAMERA_BEHIND_PLAYER` |
| 15 | `PED_DUCK` | 45 | `PED_LOCK_TARGET` |
| 16 | `PED_ANSWER_PHONE` | 46 | `NETWORK_TALK` |
| 17 | `SNEAK_ABOUT` | 47 | `CONVERSATION_YES` |
| 18 | `VEHICLE_FIREWEAPON` | 48 | `CONVERSATION_NO` |
| 19 | `VEHICLE_FIREWEAPON_ALT` | 49 | `GROUP_CONTROL_FWD` |
| 20 | `VEHICLE_STEERLEFT` | 50 | `GROUP_CONTROL_BWD` |
| 21 | `VEHICLE_STEERRIGHT` | 51 | `PED_1RST_PERSON_LOOK_UP` |
| 22 | `VEHICLE_STEERUP` | 52 | `PED_1RST_PERSON_LOOK_DOWN` |
| 23 | `VEHICLE_STEERDOWN` | 53 | (none; never bound) |
| 24 | `VEHICLE_ACCELERATE` | 54 | `TOGGLE_DPAD` |
| 25 | `VEHICLE_BRAKE` | 55 | `SWITCH_DEBUG_CAM_ON` |
| 26 | `VEHICLE_RADIO_STATION_UP` | 56 | `TAKE_SCREEN_SHOT` |
| 27 | `VEHICLE_RADIO_STATION_DOWN` | 57 | `SHOW_MOUSE_POINTER_TOGGLE` |
| 28 | (none; radio track skip) | 58 | (none; never bound) |
| 29 | `VEHICLE_HORN` | | |

Actions 53–58 write no pad value; actions 54–57 only take part in conflict removal (below).

### Bindings **[V]**

Per action, 4 bindings, each a pair *(key, priority)*:

| Slot | Device | "Unused" value |
|---|---|---|
| 0 | keyboard key code | 1056 |
| 1 | keyboard key code | 1056 |
| 2 | mouse button 1–7 | 0 |
| 3 | controller button 1–16 | 0 |

The **priority** (1–4, 0 = unused) is the order in which the bindings were made. It only orders
the names the menu and the `~k~` token show; all bindings of an action work at the same time.
Binding a key sets its priority to (number of used bindings of the action) + 1, after
renumbering. **Renumbering** closes gaps: for each rank r = 1 … 4 that no binding has, the
binding with the smallest priority above r gets r (on a tie, the lowest slot). **[V]**

### Player options that affect input **[V]**

| Option (menu label key) | Values | Default | Effect |
|---|---|---|---|
| Control method (`FET_SCN` / `FET_CCN`) | 0 mouse + keys, 1 joypad | 0 | see *Control method* |
| Mouse sensitivity (`FEC_MSH`) | float, 0.0003125 … 0.005 | 0.0025 | horizontal mouse look scale |
| Invert mouse vertically (`FEC_IVV`) | flag F | F = 0 | see *Reading the mouse* |
| Steer with mouse (`FET_MST`) | on/off | on | read by the vehicle pages (phase 3) |
| Fly with mouse (`FET_MFL`) | on/off | on | read by the aircraft pages (phase 3) |
| Invert left stick X / Y (`FEJ_INX`, `FEJ_INY`) | on/off | off | negate the controller's left X / Y |
| Invert right stick X / Y (`FEJ_RNX`, `FEJ_RNY`) | on/off | off | negate the controller's right X / Y |
| Swap left axes (`FEJ_INA`) | on/off | off | left X feeds P1 and left Y feeds P0 |
| Swap right axes (`FEJ_RNA`) | on/off | off | right X feeds P3 and right Y feeds P2 |
| Invert look (no menu row on PC) | flag | off | negates right stick Y in the look and aim queries; stored in the save file |
| Vibration | flag | on (no menu row on PC) | gates *Vibration* |

The vertical mouse scale is a separate value, **0.0015**, with no menu row. Both scales are set to
0.0025 and 0.0015 again when the camera is initialised outside a save-game load (see *Fidelity
notes*). The menu stores these options in the settings file `gta_sa.set` (menus page, phase 4)
together with the binding table (below).

## Behaviour

### Order inside a frame **[V]**

The pad update is the **first step of the game update** ([frame.md](frame.md)); the menu, the
scripts and the world update run after it and see this frame's pad. The cheat-code check runs
later in the same game update, only while the game is not paused. The pad update is also run,
outside the game update, by the front-end frame, the menu's own loop, the mission-pack check
screen, the loading wait loop, the intro-movie loop (any input skips the movie) and the
save-game writer. **[V]**

The pad update does, in this order:

1. **Mouse**: pad 0 reads the mouse (*Reading the mouse*).
2. **Controller**: poll the controller of pad 0 (*Reading the controller*). This also delivers its
   button events, which write the joystick temporary state.
3. Clear the "opposite direction" flags (*Keys to pad values*).
4. **Keyboard bindings**: apply every held bound key to pad 0's keyboard temporary state.
5. **Mouse bindings**: apply every held bound mouse button to pad 0's mouse temporary state.
6. **Pad update** of pad 0, then of pad 1 (*Building the new pad state*).
7. Keyboard: old ← new, new ← temporary.

Key events arrive between frames (window messages) and change only the temporary keyboard state.
Step 4 tests the **new** keyboard state, which step 7 of the previous frame copied. A key pressed
between frame N−1 and frame N therefore reaches the pad in frame N+1, while code that tests the
keyboard directly (cheats, menu, cutscene skip) sees it in frame N. **(original behaviour: one
frame of latency for keyboard-bound actions)** The mouse and the controller have no such delay.

### Keyboard events **[V]**

- A key-down or key-up window message (including the system variants, so Alt combinations work)
  is translated to a key code (table above) and sets the key's value in the temporary keyboard
  state to 255 or 0. Unmapped keys produce code 0 if the character conversion gives 0.
- The Shift keys are not taken from the messages (except on the older Windows type, where Shift
  is one key, code 1048). Instead, every frame and on every Shift message the engine asks Windows
  for the state of the left and right Shift keys and sends a down event (1046 / 1047) for each one
  that is held and an up event for each one that is not.
- On window activation or deactivation both pads are cleared with *Clear(keep disables)*
  (*Clearing*), which also empties all keyboard states and the mouse buttons.

### Reading the mouse **[V]**

Only while the game window is the foreground window. If the mouse device does not exist it is
created: DirectInput system mouse (`DIMOUSESTATE2` format), foreground, **exclusive** when the
front end is closed and a video-mode flag is set (probably "full screen" **[?]**), otherwise
non-exclusive. If the device read fails, the engine
re-acquires the device while it reports "access denied", reads once more and, on failure, keeps
last frame's mouse state unchanged.

With the device state (movement counts lX, lY, lZ and buttons) the engine fills the *new* mouse
state:

1. Sign factors sx = sy = +1. Only while the front end is closed: if the stored flag F of
   "invert mouse vertically" is **set**, sy = −1. (A horizontal invert flag exists but nothing
   sets it.)
2. X = lX · sx, Y = lY · sy, wheel = lZ (as floats).
3. Buttons: left, right, middle, extra 1, extra 2 = DirectInput buttons 0, 1, 2, 3, 4 (bit 7
   of each). Wheel-up = (lZ > 0), wheel-down = (lZ < 0).
4. previous ← current, current ← new.
5. If *current* has any button down or X ≠ 0 or Y ≠ 0, pad 0's last-touched time = now.

DirectInput reports Y increasing towards the user (mouse pulled back). With F set the stored Y
is positive when the mouse is pushed away. The menu row "invert mouse vertically" shows **on when
F = 0**: the default F = 0 is the inverted setting from the player's point of view, and the
settings loader sets F = 1 before it reads the file. **(original behaviour)** **[V]**

The gameplay code reads the *current* X, Y and wheel values directly. The camera multiplies X by
the horizontal sensitivity and Y by the vertical scale (and by camera-specific factors); the
vehicle code reads them for mouse steering and flying. Those uses are described on
[../game/camera.md](../game/camera.md) and the vehicle pages. The pad itself gets only the mouse
**buttons** (through the bindings).

### Reading the controller **[V]**

Each frame the engine polls controller 0:

1. **XInput first**: if XInput reports a connected controller at user index 0, its state is
   converted (below) and the DirectInput device is not read.
2. Otherwise, if a DirectInput controller was found at start-up, it is polled (re-acquiring it
   while it reports "input lost") and its `DIJOYSTATE2` read. The previous raw state is kept for
   edge tests. Axes were set at start-up to the range −2000 … +2000.
3. If neither exists, nothing more happens for the controller this frame.
4. Button events: one "buttons released" event, then (after the axes are converted) a second
   "buttons released" event and one "buttons held" event (*Controller buttons to pad values*).
5. Axes to floats:
   - XInput: LX = thumbLX / 32768, LY = −thumbLY / 32768, RX = thumbRX / 32768,
     RY = +thumbRY / 32768 (so pushing the left stick forward gives a negative LY, pushing the
     right stick up gives a positive RY).
   - DirectInput: LX = lX / 2000, LY = lY / 2000. If the first point-of-view hat is not
     centred, it **replaces** the left stick: with the hat angle a in degrees,
     LX = sin(a), LY = −cos(a). RX = lZ / 2000 and RY = lRz / 2000, only if the device has both a
     Z axis and a Z rotation axis; otherwise the right stick floats keep the values of the last
     frame that set them.
6. Floats to the joystick temporary state of pad 0, for each axis separately: only if |v| > 0.3
   (otherwise the word stays 0):
   - left X: if "invert left X" negate; write trunc(v · 128) to P0, or to **P1** when "swap left
     axes" is on;
   - left Y: if "invert left Y" negate; write to P1, or to **P0** when swapped;
   - right X / right Y: the same with the right-stick options into P2 / P3.

   The value is not rescaled after the dead zone: the smallest non-zero value is ±38. All four
   stick words go to pad 0 (the pad chosen by the dead debug flag, not by the polled index).

**XInput buttons** become controller button numbers (bit k = button k + 1) **[V]**:

| XInput | Button | XInput | Button |
|---|---|---|---|
| B | 1 | Back | 9 |
| A | 2 | Left thumb click | 10 |
| X | 3 | Right thumb click | 11 |
| Y | 4 | Start | 12 |
| Left shoulder | 5 | D-pad up | 13 |
| Right shoulder | 6 | D-pad right | 14 |
| Left trigger > 0.75 (value / 255) | 7 | D-pad down | 15 |
| Right trigger > 0.75 | 8 | D-pad left | 16 |

In addition, **Start** sends the keyboard events of the **Escape** key (code 1000): a down event
when it is newly pressed, an up event when it is released. This is how a controller opens the
pause menu.

**(original bug)** The button test reads XInput's button bits whenever *any* controller has been
polled: the DirectInput branch also switches the engine to the XInput bits, which only the XInput
branch writes. With a controller that is not seen by XInput, **no button ever registers** (the
bits stay 0); only its axes and hat work. **[V]** A faithful engine reproduces this only if it
wants the exact PC behaviour with old controllers; see *Fidelity notes*.

### Keys to pad values **[V]**

Applying a held binding (key code k in slot s) writes into the chosen temporary state. The engine
first decides the situation:

- **In a vehicle**: the player has a vehicle, the player ped's state is 50 (sitting in a
  vehicle), and pad 0's disable reasons are all clear.
- **Aiming camera**: the active camera mode is one of 7, 8, 16, 34, 46, 51 (the first-person
  weapon and camera modes; [../game/camera.md](../game/camera.md)).

Then, for every action whose binding in slot s equals k (one key may serve several actions):

**In a vehicle:**

| Action | Effect |
|---|---|
| `VEHICLE_FIREWEAPON` | P17 = 255 |
| `VEHICLE_FIREWEAPON_ALT` | P4 = 255 |
| `VEHICLE_LOOKBEHIND` | P5 = 255 and P7 = 255 |
| `VEHICLE_LOOKLEFT` / `VEHICLE_LOOKRIGHT` | P5 / P7 = 255 |
| `VEHICLE_MOUSELOOK` | P22 = 255 |
| `VEHICLE_HORN` | P18 = 255 |
| `VEHICLE_HANDBRAKE` | P6 = 255 |
| `VEHICLE_ACCELERATE` / `VEHICLE_BRAKE` | P16 / P14 = 255 |
| `VEHICLE_STEERUP` / `VEHICLE_STEERDOWN` | P1 = −128 / +128 (*) |
| `VEHICLE_STEERLEFT` / `VEHICLE_STEERRIGHT` | P0 = −128 / +128 (*) |
| `VEHICLE_RADIO_STATION_UP` / `_DOWN` | P8 / P9 = 255 |
| action 28 (radio track skip) | P23 = 255 |
| `TOGGLE_SUBMISSIONS` | P19 = 255 |
| `VEHICLE_TURRETLEFT` / `_RIGHT` | P2 = −128 / +128 (**) |
| `VEHICLE_TURRETUP` / `_DOWN` | P3 = +128 / −128 (**) |
| `VEHICLE_ENTER_EXIT` | P15 = 255 |

**On foot** (always):

| Action | Effect |
|---|---|
| `PED_FIREWEAPON` | P17 = 255 |
| `PED_FIREWEAPON_ALT` | P4 = 255 |
| `PED_LOCK_TARGET` | P6 = 255 |
| `GO_FORWARD` / `GO_BACK` | P1 = −128 / +128 (*) |
| `GO_LEFT` / `GO_RIGHT` | P0 = −128 / +128 (*) |
| `SNEAK_ABOUT` | P21 = 255 |
| `GROUP_CONTROL_FWD` | if P9 ≠ 0: P8 = P9 = 0, else P8 = 255 |
| `GROUP_CONTROL_BWD` | if P8 ≠ 0: P8 = P9 = 0, else P9 = 255 |
| `PED_1RST_PERSON_LOOK_LEFT` / `_RIGHT` | P2 = −128 / +128 (**) |
| `PED_1RST_PERSON_LOOK_UP` / `_DOWN` | only with the *joypad* control method: P3 = +128 / −128 (**) |

then, **on foot in an aiming camera**:

| Action | Effect |
|---|---|
| `PED_SNIPER_ZOOM_IN` / `_OUT` | P14 / P16 = 255 |
| `PED_DUCK` | P18 = 255 |

or, **on foot otherwise**:

| Action | Effect |
|---|---|
| `PED_LOOKBEHIND` | P19 = 255 |
| `PED_JUMPING` | P14 = 255 |
| `PED_ANSWER_PHONE` | P4 = 255 |
| `PED_CYCLE_WEAPON_LEFT` / `_RIGHT` | P5 / P7 = 255 |
| `PED_SPRINT` | P16 = 255 |
| `PED_DUCK` | P18 = 255 |
| `PED_CENTER_CAMERA_BEHIND_PLAYER` | only with the *joypad* control method: P4 = 255 |
| `VEHICLE_ENTER_EXIT` | P15 = 255 |

**Always** (last):

| Action | Effect |
|---|---|
| `CAMERA_CHANGE_VIEW_ALL_SITUATIONS` | P13 = 255 |
| `CONVERSATION_NO` | if P11 ≠ 0: P10 = P11 = 0, else P10 = 255 |
| `CONVERSATION_YES` | if P10 ≠ 0: P10 = P11 = 0, else P11 = 255 |
| `NETWORK_TALK` | P20 = 255 |

Note that `VEHICLE_ENTER_EXIT` is **not** applied in an aiming camera, and that the sniper zoom
and look-behind actions are never applied in a vehicle.

(*) **Walking and steering keys**: these write the value directly. There is a per-axis,
per-slot "opposite direction" flag (cleared at the start of each frame) which, when set, makes the
key write 0 instead and keeps the flag set, but nothing ever sets it for these axes, so the key
processed last wins. Keys are processed in action order (*Applying the bindings*), so with both
keys held: **right beats left, back beats forward**.

(**) **Look and turret keys**: if the opposite value (±128) is already in the word, or the
axis flag is set, the word becomes 0 and the flag is set; otherwise the value is written. So
holding both directions gives 0 for the rest of the frame.

### Applying the bindings **[V]**

**Keyboard** (step 4 of the frame): only while the front end is closed. For each action 0 … 58 in
order: if its slot-0 key is held (in the *new* keyboard state) and is not 1056, apply it with slot
0 to pad 0's keyboard temporary state; then the same for its slot-1 key. A key bound to several
actions is applied once per such action (the result is the same). **[V]**

Then, still for the same action, a **release pass** (only while the front end is closed; it
ignores the debug flag): if the slot-0 key is held, it uses the slot-1 key (and stops if that is
held too); otherwise it uses the slot-0 key, even when the slot-1 key is held. If that key is
1056, it stops. If the key equals `NETWORK_TALK`'s binding in that slot, P20 of the keyboard
temporary state becomes 0; if it equals `VEHICLE_MOUSELOOK`'s binding in that slot, P22 becomes
0. **(original behaviour)** So when `NETWORK_TALK` or `VEHICLE_MOUSELOOK` is held only through its
slot-1 key, the pass for that action (and for any later action whose slot-0 key is the released
slot-0 key) clears the word again in the same frame. With the default bindings neither action has
a keyboard key, so this has no visible effect. **[V]**

**Mouse** (step 5): the same with the slot-2 mouse button (tested in the *current* mouse state)
into the mouse temporary state.

**Controller buttons**: the "buttons held" event tests each controller button 1 … 16. Outside the
front end, each held button b is applied as key b with slot 3 into the joystick temporary state,
using the same table. Inside the front end, held buttons use the **fixed front-end mapping**
instead:

| Button | Word | Button | Word |
|---|---|---|---|
| 1 | P17 (special pad: P15) | 9 | P13 |
| 2 | P16 (special pad: P17) | 10 | P18 |
| 3 | P14 (special pad: P16) | 11 | P19 |
| 4 | P15 (special pad: P14) | 12 | P12, **only for pad 1** (so never on PC) |
| 5 | P5 | 13 | P8 |
| 6 | P7 | 14 | P11 |
| 7 | P4 | 15 | P9 |
| 8 | P6 | 16 | P10 |

("Special pad" = the DirectInput device with vendor 0x3427, product 0x1190.) The "buttons
released" event of the front end clears the same words; in game it only clears P20 and P22 of the
joystick state for the talk and mouse-look bindings. It skips button 1 and is also routed to the
front-end mapping while the camera mode is 15 or 17. Since the temporary states are zeroed every
frame anyway, release events have no further effect.

### Building the new pad state **[V]**

For each pad, each frame:

1. old ← new.
2. new ← merge(keyboard temporary, joystick temporary), then new ← merge(mouse temporary, new).
3. Zero the three temporary states.
4. If the new state "has input" (any of P0–P19 ≠ 0), last-touched time ← game time (ms).
5. Horn history: index ← (index + 1) mod 5; entry[index] ← (no disable reason) and (the horn word
   of the configuration ≠ 0): configuration 0 and 3 P18, 1 P4, 2 P6.
6. Steering history: shift entries 0 … 8 to 1 … 9 (entry 0 keeps its value).
7. If "just out of front end" > 0, decrement it.

**Merge(a, b)** produces a fresh state:

1. Every button word (P4–P23): 255 if a or b is non-zero, else 0.
2. Every stick word (P0–P3): if both values are ≥ 0, the larger; if both are ≤ 0, the smaller
   (more negative); if they have opposite signs, **0**.
3. **D-pad against stick**: if (P8 ≠ 0 or P1 < 0) and (P9 ≠ 0 or P1 > 0), then P8 = P9 = P1 = 0.
   If (P10 ≠ 0 or P0 < 0) and (P11 ≠ 0 or P0 > 0), then P10 = P11 = P0 = 0.

So any two devices pushing a stick in opposite directions cancel, devices pushing the same way
give the strongest push, and holding a d-pad direction while the stick points the opposite way
cancels both (for example `GROUP_CONTROL_FWD` while walking backwards).

### Pad configurations **[V]**

Gameplay code asks the pad through **queries**. Each query returns "nothing" (0 or false) while
any disable reason is set, except where noted. The answer depends on the pad configuration
(0–3); other values give "nothing". The PC game uses configuration 0 (it is only changed by
loading it from a saved game). "J" = just pressed, "R" = just released, "H" = held, value = the
word's value.

| Query | Config 0 | Config 1 | Config 2 | Config 3 |
|---|---|---|---|---|
| Steering left/right | delayed P0 (below) | same | same | same |
| Steering up/down (lean, pitch) | P1 | P1 | P1 | P1 |
| Walk left/right | P0 | P0 | P0 | P0 |
| Walk forward/back | P1 | P1 | P1 | P1 |
| Accelerate | P16 | P16 | P16 | max(0, −2·P3) |
| Accelerate, just pressed | J P16 | J P16 | J P16 | P3 ≠ 0 and old P3 = 0 |
| Brake | P14 | P14 | P14 | max(0, 2·P3) |
| Handbrake | P6 | P6 | P15 | P4 |
| Horn (H / J) | P18 | P4 | P6 | P18 |
| Exit vehicle (H / J) (†) | P15 | P15 | P4 | P15 |
| Vehicle fire (H) | P17 → 1, else P4 → 2 (‡) | same | same | P6 → 1 |
| Vehicle fire (J) | J P17 → 1, else J P4 → 2 (‡) | same | same | J P6 → 1 |
| Vehicle gun up/down | P3 | P3 | P3 | (P8 − P9) / 2 |
| Vehicle gun left/right | P2 | P2 | P2 | (P11 − P10) / 2 |
| Look left (vehicle) | see below | same | same | same |
| Look behind (vehicle) | (P5 new or old) and (P7 new or old) | same | same | same |
| Fire weapon (H) (§) | P17 + (alt ? P4 : 0) | same | P16 | P6 |
| Fire weapon (J) (§) | J P17, or alt and J P4 | same | J P16 | J P6 |
| Target (H) | P6 | P6 | P6 | P4 |
| Target (J) | J P6 | J P6 | J P6 | J P4 |
| Sprint (H / J) | P16 | P16 | P17 | P16 |
| Jump (H / J) (†) | P14 | P14 | P14 | P14 |
| Duck (H / J) (†) | P18 | P18 | P18 | P18 |
| Cycle weapon left / right (J) (†) | P5 / P7 | same | same | same |
| Collect pickup (J) | P4 | P4 | P15 | P17 |
| Answer / use (H) | P4 | P4 | P15 | P17 |
| Sniper zoom in (H) | P5 or P14 | P5 or P14 | P15 | P5 or P14 |
| Sniper zoom out (H) | P7 or P16 | P7 or P16 | P14 | P7 or P16 |
| Show vital stats (H) (†) | P4, if mode ≤ 3 and the ped is not busy | same | same | same |
| Change camera view (J), **ignores disables** | P13 | P8 | P13 | P13 |
| Second camera-view button (J), **ignores disables** | – | P9 | – | – |
| Melee attack (H) | P17 → 1; with the "combo" argument also P16 → 2, P14 → 3, P15 → 4 | same | same | same |
| Melee attack (J) | J P17 → 1; with the argument J P16 → 2, **H** P14 → 3, J P15 → 4 | same | same | same |
| Next / previous radio station | R P8 / R P9 | same | same | same |
| Radio track skip | J P23, **ignores disables** | same | same | same |
| Group recruit / dismiss (H) | P8 / P9 | same | same | same |
| Group (J) | J P8, **ignores disables** | same | same | same |
| Conversation yes / no | R P11 / R P10 | same | same | same |
| Look behind on foot (H) | P19 | same | same | same |
| Cutscene skip | keyboard Enter or numpad Enter, just pressed | | | |

(†) Also "nothing" while the matching per-action disable is set: exit vehicle — *enter/exit
disabled*; jump — *jump disabled*; duck — *duck disabled*; cycle weapon — *cycle disabled*;
vital stats — *vital stats disabled*.

(‡) The "→ 2" alternative is skipped while *fire with alternative button disabled* is set.

(§) Fire weapon is "nothing" while *fire disabled* is set. **alt** = the ped is given and (its
primary task slot holds a task of type 1017, or its simplest active task is the gang drive-by task
(type 1022), or it is attached to another entity), and *fire with alternative button disabled* is
clear. The vital-stats query calls the ped **busy** with the same first two tests, without the
attachment. Task types: `ai/` pages (phase 3).

**Look left / right in a vehicle** (left shown; right swaps P5 and P7): false if P5 was just
pressed, false if P7 was just released, else P5 held and P7 not held. Together with *look
behind* this makes "both buttons" mean look behind, without a frame of look-left or look-right
when the second button follows.

**Delayed steering**: the query writes the current P0 into steering history entry 0 and returns
entry *d*, d = the steering delay (0 normally; a script command sets 0–9 for drunk driving;
mission clean-up resets it to 0). Because the history shifts once per frame (step 6 above), entry
d holds the value the query stored d frames ago. If the query is not called in a frame, entry 0
keeps the older value. **[V]**

### Analog look and aim queries **[V]**

The look queries use pad 0 for the camera and apply dead zones; the aim queries do not.

- **Aim left/right** (ped given): P2, but if the control method is *joypad* and the ped is
  attached to an entity or is a passenger (in a vehicle and not its driver), and |P0| > |P2|, then
  P0. **Aim up/down**: the same with P3 / P1, then negated if *invert look* is on.
- **Look around left/right** (camera): v = P2; with the *joypad* control method, if |P0| > |P2|,
  v = P0 (a tie keeps P2). If |v| > 35: return (v − 35 · sign(v)) × 1.376344084739685 truncated to an integer
  (so 36 … 128 maps to 1 … 128); else 0. **Look around up/down**: the same with P3 / P1, negated
  before the dead zone if *invert look* is on.
- **Camera look X** (pad 0's P2, as a signed value): if |v| > 100 and not (no disable reason and
  P19 held): v − 50 · sign(v) (so 101 … 128 → 51 … 78). Otherwise, if the active camera is the
  control method is *mouse + keys* and camera 0's mode is 4 (the player-follow camera,
  [../game/camera.md](../game/camera.md)) and |v| > 50: trunc((v − 50 · sign(v)) × 0.5).
  Otherwise 0.
  **Camera look Y**: the same with P3, negated first if *invert look* is on.
- **Walk direction for mouse + keys** (used by the on-foot player task): with the *mouse + keys*
  method and the ped not attached to an entity: P0 (left/right) or P1 (forward/back); otherwise 0.

### Menu stick edges **[V]**

Four queries for menu navigation read pad 0's left stick without the disable check: "up just
pushed" is true when P1 < −15 and the value remembered from the previous call was ≥ −5; then
the current value is remembered. Down: P1 > 15 and previous ≤ 5; left / right: the same on P0.
Each query has its own remembered value, updated on every call. There is **no auto-repeat** in the
pad layer; menu repeat rules belong to the menu page (phase 4).

Other direct tests used by the front end: Escape just pressed; mouse wheel up / wheel down /
extra 1 / extra 2 just pressed (current and previous mouse states); Tab just pressed; left or
right Alt just pressed.

### Control method **[V]**

The *control method* option changes:

- the first-person look up/down keys and `PED_CENTER_CAMERA_BEHIND_PLAYER` are applied only with
  *joypad* (above);
- the aim and look-around queries take the larger stick only with *joypad*;
- the "walk direction for mouse + keys" query answers only with *mouse + keys*;
- conflict removal (below) treats a few actions differently;
- the menu shows the mouse settings (mouse + keys) or the joypad settings (joypad).

### Disabling the player's controls **[D]**

**Disable reasons** (bits of a 16-bit word per pad; any bit set disables the queries):

| Bit | Set by | Cleared by |
|---|---|---|
| 0x01 | the camera, while a fixed "look at the player" idle situation holds | the camera |
| 0x04 | garages, while a garage door sequence runs | garages |
| 0x08 | entering/leaving an interior through an entry exit; the "go to door and open" task for the player | the same |
| 0x20 | the script command that turns player control off (also used by the phone-booth-style sequences and others that "make the player safe") | turning control on; mission clean-up |
| 0x40 | a booth-like sequence (one caller) | its end |
| 0x80 | cutscenes (start), and one script command that starts a cutscene-like sequence | cutscene end |
| 0x100 | game logic (the wasted/busted restart sequence) and entry-exit handling | game logic |

All bits are cleared when the player is restarted after death or arrest, and by *Clear(…)* with
its first argument set. The owners of each bit describe when they set it (garages, cutscenes,
script pages). While any bit is set, the keyboard bindings are also applied with the on-foot
table even in a vehicle (it makes no difference: the queries answer nothing).

**Per-action disables** (bytes, set by script commands, all cleared by mission clean-up):

| Flag | Script command (opcode) | Blocks |
|---|---|---|
| enter/exit vehicle | 0x07CC (parameter 0 = disable) | exit vehicle queries |
| duck | 0x082A | duck queries |
| fire | 0x0881 | fire weapon queries |
| fire with alternative button | (no script setter found) | the "→ 2" vehicle fire and the alt fire |
| cycle weapon | 0x0992 | cycle weapon queries |
| jump | 0x0901 | jump queries |
| show vital stats | 0x0960 | vital stats query |

The **apply brakes** byte (script command 0x0221) is not a disable; the car code reads it.
**[D]** Script opcodes are from the reconstructed interpreter; the commands themselves are
described on the `script/` pages (phase 4).

**Just out of front end**: set to 1 when leaving the menu, after a cutscene and on a camera
restore; decremented once per frame. While it is non-zero, the script test "is button pressed"
answers false, and some HUD stat messages wait. **[D]**

### Cheat-code input **[V]**

Once per game update (not while paused, not during a cutscene), for every character key code
k = 0 … 255 in increasing order that was **just pressed** (new ≠ 0, old = 0 in the keyboard
state):

1. Shift the 30-byte cheat buffer one place towards the end (the oldest character falls off) and
   put k at the front. The buffer is a zero-terminated string, **newest character first**.
2. If the string has fewer than 6 characters, go to the next key.
3. For lengths n = (string length) down to 6: hash the first n characters (the n newest keys,
   newest first) with the CRC-32 key of [hash.md](hash.md) **without case folding**, and compare
   with the 92 built-in hashes in order ([input-bindings.md](input-bindings.md)). On the first
   match *i*:
   - show the help message "cheat activated" (text key `CHEAT1`) or, when cheat *i* is currently
     active, "cheat deactivated" (`CHEAT8`);
   - add 1 to the "cheats used" statistic (stat 137) and set the "has cheated" flag;
   - run cheat *i*'s action, or, for cheats without an action, toggle its *active* flag (the cheat
     effects belong to the cheats page, phase 4);
   - empty the buffer (first byte = 0) and stop checking this key.

Consequences: a cheat is the reverse of its typed text; since letters arrive as upper-case codes
the stored hashes are of upper-case text; typing is matched as a **suffix** of everything typed
(so any prefix before the code is harmless); several keys pressed in the same frame enter the
buffer in key-code order, not in the order they were pressed. Mouse and controller input never
reach the buffer.

### Vibration **[V]**

A shake request carries a duration, a frequency (0–255) and, for the direct form, a time.
Requests are ignored while the vibration option is off or a cutscene runs.

- **Direct** (duration, frequency, time): frequency 0 stops the shake (duration = frequency = 0).
  Otherwise, if the time now is before the end time of the last request and the frequency is not
  higher than the last request's, the request is ignored. Otherwise: if the new duration is longer
  than the current one, the current duration and frequency become the new ones; the last
  frequency and end time = now + time are stored.
- **By distance** (duration, frequency, point): only when the camera is within **70 m** (3D) of
  the point. Frequency 0 stops; else the longer duration wins as above. No end time.
- **Train passing** (point): not while the player's vehicle is of vehicle type 6 (the train); when the horizontal distance d
  from the camera is below 70 m and the current duration is below 100: duration = 100,
  frequency = trunc(((70 − d) · 70) / 70 + 30) (so 30 … 100).

**The PC exe never sends these values to a device**: it imports only the XInput read function and
no code reads the duration or frequency except the requests themselves. On PC, vibration has no
effect. An implementer may drive real rumble from these values; that is an extension.

### Clearing **[V]**

*Clear(keep-or-reset disables a, reset b)*: zeroes the new, old and temporary states, the steering
history and delay, the three keyboard states and the buttons (not the movement) of the three mouse
states; the shake duration and frequency, the horn history and its index, "just out of front end",
*apply brakes*, the last-touched time, the shake end time and last frequency. With **a**: also the
disable reasons and the 7 per-action disables. With **b**: also the unknown byte. At start-up both
pads are cleared with both arguments; window (de)activation uses (no, yes).

### Start-up and the binding table **[V]**

1. When the window exists: all bindings set to unused, then the default keyboard bindings for the
   keyboard layout detected at start-up ([input-bindings.md](input-bindings.md)).
2. The mouse device is created (non-exclusive) and the controllers enumerated: the first two
   DirectInput game controllers (foreground, non-exclusive, `DIJOYSTATE2` format, axes −2000 …
   +2000). If there is a first one, its vendor/product ID is stored and the default controller
   bindings for 16 buttons are made.
3. Default mouse bindings for the buttons and wheel the mouse reports: 1 button → left only;
   2 → left and right; 3 to 8 → left, right and middle; 0 or more than 8 → none (sic); the wheel
   when the mouse reports exactly 3 axes.
4. The settings file's binding block is read (below). If the block is malformed, all defaults are
   rebuilt (the same reset as the controls page's "restore defaults"): keyboard, mouse, and controller (by the controller's reported button count before the
   first poll, the 16-button layout afterwards).

**Binding block of the settings file** (little-endian): after the 4-byte settings version, for
slot 0 … 3, for action 0 … 58: `int32 action index`, `int32 key`, `int32 priority`
(4 × 59 × 12 = 2832 bytes). Reading: a file that starts with the 26 characters
`THIS FILE IS NOT VALID YET`, or whose version is below 7, keeps the current bindings. Otherwise
every record's action index must equal its position; if one does not, the block is rejected
(defaults are rebuilt). If all match, the table is reset to unused and every key and priority is
read. The rest of the settings file belongs to the menus page (phase 4).

**Conflict removal** (when the player binds key k to action A in slot s in the menu): other
actions in the same slot that are bound to k lose that binding (set to unused, then renumbered).
Which actions are checked depends on A's group:

| Group of A | Members | Checked actions |
|---|---|---|
| On foot, movement and fire | 0, 1, 4–9, 32, 33, 45, 51, 52 | sets S, Z, M, F, E |
| On foot, other | 2, 3, 12–17, 42–44, 47–50 | sets S, M, F, E |
| Enter / exit | 10 | sets S, M, F, V |
| Shared | 11, 46, 54–57 | sets S, Z, M, F, V, E |
| Vehicle | 18–31, 34–41 | sets S, V, E |

with S = {11, 46, 54, 55, 56, 57}, Z = {8, 9}, M = {0, 1 (‡), 4, 5, 45; with *joypad* also 32,
33, 51, 52}, F = {2, 3, 6, 7, 12–15, 16 (‡), 17, 47–50; with *joypad* also 44},
V = {18–31, 34–41}, E = {10}. (‡) Action 1 is not removed when A is 16 and the method is
*joypad*; action 16 is not removed when A is 1 and the method is *joypad* — `PED_FIREWEAPON_ALT`
and `PED_ANSWER_PHONE` may share a key there. Actions 53 and 58 never remove anything.
The action being bound is in its own checked sets, so its old binding with the same key is
cleared first.

## Interactions

- [frame.md](frame.md): when the pad update runs in the frame; [timer.md](timer.md): the game
  time in ms used for the last-touched time and shake end times.
- [hash.md](hash.md): the CRC-32 key used for cheat codes.
- [../formats/gxt.md](../formats/gxt.md): `~k~~NAME~` uses the action identifiers and the names
  of the bound keys (text keys `FEC_*`, menus page).
- [startup.md](startup.md): device creation and keyboard-layout detection order.
- Camera ([../game/camera.md](../game/camera.md), phase 4): reads the mouse movement, the look
  queries and the camera-view button; its mode decides the aiming-camera binding table.
- Peds, vehicles, tasks (phase 3): call the queries; the car physics reads *apply brakes*; the
  bike, quad, plane and helicopter code read the raw mouse movement with the steer/fly options.
- Scripts (phase 4): read pad words 0–19, set the disables, the steering delay, the vibration
  requests (direct form), and test "just out of front end".
- Menus (phase 4): own the options and the settings file; read the pad words while open; the
  redefine screen uses the binding table and conflict removal.
- Save files (phase 4): store the pad configuration and the invert-look flag.

## Fidelity notes

- Keyboard-bound actions lag one frame behind the keyboard (see *Order inside a frame*); mouse
  buttons and controller input do not.
- Opposite inputs: two keys on the walking/steering axes → the later action wins (right, back);
  two look/turret keys → 0; two devices in opposite directions → 0; d-pad against stick → both 0.
- The controller dead zone is applied per axis, not radially, and the value jumps from 0 to about
  ±38 at the edge. The look queries add a second dead zone of 35 and rescale.
- Right stick Y has opposite signs on the two controller paths if the DirectInput device reports
  Z rotation increasing downwards (as the Y axis does): XInput "up" is positive, DirectInput "up"
  may be negative. **[?]**
- DirectInput-only controllers lose all buttons after the first poll (original bug above). An
  engine that wants modern controller support should not copy this; one that wants identical
  behaviour with a given device must.
- Mouse movement is raw device counts per frame, not scaled by the frame time; at a different
  frame rate the same hand movement turns the camera by the same angle per count.
- Both mouse scales are reset to 0.0025 / 0.0015 whenever the camera is initialised outside
  a save-game load, so the sensitivity from the settings file is lost when a new game starts
  **(original behaviour)**.
- The cheat buffer takes only character keys; numpad keys do not count as digits.

## Open questions

- The meaning of the pad byte cleared only by *Clear(…, b)*.
- The sign convention of DirectInput controllers' Z rotation axis in practice (device-dependent).
- Which camera modes 7, 8, 15, 16, 17, 34, 46, 51 are (camera page).
- Mission packs and network play (`NETWORK_TALK`) are unused on PC.
