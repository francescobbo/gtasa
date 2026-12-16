# Input: default bindings and cheat-code hashes

## Purpose

Data tables of the input layer ([input.md](input.md)): the default bindings of the keyboard,
the mouse and the controller, and the list of cheat-code hashes. All of them are built into the
exe; no asset file holds them.

## Data

### Default keyboard bindings **[V]**

Built at start-up and when the bindings are reset. Calls are made in a fixed order; each call
binds one key to one slot of one action with priority = (used bindings of the action) + 1, so the
order decides which key the menu shows first (see *Bindings* in [input.md](input.md)). The table
lists the result. The **keyboard layout** is the primary language of the Windows keyboard layout
active at start-up (`GetKeyboardLayout`): French (AZERTY), German (QWERTZ), or any other
(Italian and Spanish are detected but get the default keys).

| # | Action | Slot 0 | Slot 1 | French layout | German layout |
|---|---|---|---|---|---|
| 0 | `PED_FIREWEAPON` | Numpad 0 | Left Ctrl | | |
| 1 | `PED_FIREWEAPON_ALT` | `\` | – | | |
| 2 | `PED_CYCLE_WEAPON_RIGHT` | `E` | Numpad Enter | | |
| 3 | `PED_CYCLE_WEAPON_LEFT` | `Q` | Numpad . | slot 0 `A` | |
| 4 | `GO_FORWARD` | Up | `W` | slot 1 `Z` | |
| 5 | `GO_BACK` | Down | `S` | | |
| 6 | `GO_LEFT` | Left | `A` | slot 1 `Q` | |
| 7 | `GO_RIGHT` | Right | `D` | | |
| 8 | `PED_SNIPER_ZOOM_IN` | Page Up | `X` | | slot 1 `Y` |
| 9 | `PED_SNIPER_ZOOM_OUT` | Page Down | `Z` | slot 1 `W` | |
| 10 | `VEHICLE_ENTER_EXIT` | Enter | `F` | | |
| 11 | `CAMERA_CHANGE_VIEW_ALL_SITUATIONS` | `V` | Home | | |
| 12 | `PED_JUMPING` | Left Shift | Right Ctrl | | |
| 13 | `PED_SPRINT` | Space | – | | |
| 14 | `PED_LOOKBEHIND` | Numpad 1 | – | | |
| 15 | `PED_DUCK` | `C` | – | | |
| 16 | `PED_ANSWER_PHONE` | Tab | – | | |
| 17 | `SNEAK_ABOUT` | Left Alt | – | | |
| 18 | `VEHICLE_FIREWEAPON` | Right Ctrl | Left Alt | | |
| 19 | `VEHICLE_FIREWEAPON_ALT` | Left Ctrl | Numpad 0 | | |
| 20 | `VEHICLE_STEERLEFT` | `A` | Left | slot 0 `Q` | |
| 21 | `VEHICLE_STEERRIGHT` | `D` | Right | | |
| 22 | `VEHICLE_STEERUP` | Up | – | | |
| 23 | `VEHICLE_STEERDOWN` | Down | – | | |
| 24 | `VEHICLE_ACCELERATE` | `W` | – | slot 0 `Z` | |
| 25 | `VEHICLE_BRAKE` | `S` | – | | |
| 26 | `VEHICLE_RADIO_STATION_UP` | Insert | `4` | slot 1 `` ` `` (code 96) | |
| 27 | `VEHICLE_RADIO_STATION_DOWN` | Delete | `R` | | |
| 28 | (radio track skip) | F5 | – | | |
| 29 | `VEHICLE_HORN` | Caps Lock | `H` | | |
| 30 | `TOGGLE_SUBMISSIONS` | `2` | Numpad + | slot 0 code 233 (`é`) | |
| 31 | `VEHICLE_HANDBRAKE` | Space | Right Ctrl | | |
| 32 | `PED_1RST_PERSON_LOOK_LEFT` | Numpad 4 | – | | |
| 33 | `PED_1RST_PERSON_LOOK_RIGHT` | Numpad 6 | – | | |
| 34 | `VEHICLE_LOOKLEFT` | `Q` | – | slot 0 `A` | |
| 35 | `VEHICLE_LOOKRIGHT` | `E` | – | | |
| 36 | `VEHICLE_LOOKBEHIND` | – | – | | |
| 37 | `VEHICLE_MOUSELOOK` | – | – | | |
| 38 | `VEHICLE_TURRETLEFT` | Numpad 4 | – | | |
| 39 | `VEHICLE_TURRETRIGHT` | Numpad 6 | – | | |
| 40 | `VEHICLE_TURRETUP` | Numpad 2 | End | | |
| 41 | `VEHICLE_TURRETDOWN` | Numpad 8 | Delete | | |
| 42 | `PED_CYCLE_TARGET_LEFT` | `[` | – | | |
| 43 | `PED_CYCLE_TARGET_RIGHT` | `]` | – | | |
| 44 | `PED_CENTER_CAMERA_BEHIND_PLAYER` | `#` | – | | |
| 45 | `PED_LOCK_TARGET` | Delete | Caps Lock | | |
| 47 | `CONVERSATION_YES` | `Y` | – | | slot 0 `Z` |
| 48 | `CONVERSATION_NO` | `N` | – | | |
| 49 | `GROUP_CONTROL_FWD` | `G` | – | | |
| 50 | `GROUP_CONTROL_BWD` | `H` | – | | |
| 51 | `PED_1RST_PERSON_LOOK_UP` | Numpad 2 | – | | |
| 52 | `PED_1RST_PERSON_LOOK_DOWN` | Numpad 8 | – | | |
| 46, 53–58 | | – | – | | |

Key names are the key codes of [input.md](input.md) (letters are their upper-case character
codes; "Numpad 2" is code 1029, "Up" is 1019, and so on). Several defaults share a key (for
example Space: sprint and handbrake; Delete: radio down, turret down and lock target): the pad
table in use (on foot or in a vehicle) decides which one acts.

Priorities: each action's slot-0 key is bound first (priority 1, shown first) except for
actions 8, 9 and 10, whose slot-1 key (`X`/`Y`, `Z`/`W`, `F`) is bound first. Priority only
changes the order of names in the menu and in `~k~` text.

### Default mouse bindings **[V]**

Made at start-up and on a reset, only for the buttons the mouse reports (wheel: when it reports
3 axes):

| Mouse input | Actions |
|---|---|
| Left button (1) | `PED_FIREWEAPON`, `VEHICLE_FIREWEAPON` |
| Right button (3) | `PED_LOCK_TARGET`, `VEHICLE_MOUSELOOK` |
| Middle button (2) | `VEHICLE_LOOKBEHIND`, `PED_LOOKBEHIND` |
| Wheel up (4) | `PED_CYCLE_WEAPON_LEFT`, `VEHICLE_RADIO_STATION_UP`, `PED_SNIPER_ZOOM_IN` |
| Wheel down (5) | `PED_CYCLE_WEAPON_RIGHT`, `VEHICLE_RADIO_STATION_DOWN`, `PED_SNIPER_ZOOM_OUT` |

### Default controller bindings **[V]**

Slot 3. Made for the first DirectInput controller at start-up (with its button count, at most
16; buttons above the count get nothing) and on a reset. Two layouts differ only for buttons
1–4; the "special pad" is the device with vendor ID 0x3427 and product ID 0x1190.

| Button | Actions (other controllers) | Actions (special pad) |
|---|---|---|
| 1 | `PED_FIREWEAPON`, `VEHICLE_FIREWEAPON` | `VEHICLE_ENTER_EXIT` |
| 2 | `VEHICLE_ACCELERATE`, `PED_SPRINT`, `PED_SNIPER_ZOOM_OUT` | `PED_FIREWEAPON`, `VEHICLE_FIREWEAPON` |
| 3 | `VEHICLE_BRAKE`, `PED_JUMPING`, `PED_SNIPER_ZOOM_IN` | `VEHICLE_ACCELERATE`, `PED_SPRINT`, `PED_SNIPER_ZOOM_OUT` |
| 4 | `VEHICLE_ENTER_EXIT` | `VEHICLE_BRAKE`, `PED_JUMPING`, `PED_SNIPER_ZOOM_IN` |
| 5 | `PED_CYCLE_WEAPON_LEFT`, `VEHICLE_LOOKLEFT` | same |
| 6 | `PED_CYCLE_WEAPON_RIGHT`, `VEHICLE_LOOKRIGHT` | same |
| 7 | `PED_ANSWER_PHONE`, `PED_FIREWEAPON_ALT`, `VEHICLE_FIREWEAPON_ALT` | same |
| 8 | `VEHICLE_HANDBRAKE`, `PED_LOCK_TARGET` | same |
| 9 | `CAMERA_CHANGE_VIEW_ALL_SITUATIONS` | same |
| 10 | `VEHICLE_HORN`, `PED_DUCK` | same |
| 11 | `PED_LOOKBEHIND`, `TOGGLE_SUBMISSIONS` | same |
| 12 | – | – |
| 13 | `GROUP_CONTROL_FWD`, `VEHICLE_RADIO_STATION_UP` | same |
| 14 | `CONVERSATION_YES` | same |
| 15 | `GROUP_CONTROL_BWD`, `VEHICLE_RADIO_STATION_DOWN` | same |
| 16 | `CONVERSATION_NO` | same |

With the XInput button numbering of [input.md](input.md) this gives, for an XInput controller
seen by DirectInput as an "other" controller: B fire, A sprint / accelerate, X jump / brake,
Y enter / exit, shoulders cycle weapon / look, left trigger alternative fire, right trigger
target / handbrake, Back camera view, stick clicks horn / duck and look behind, d-pad group
control, radio, conversation. **[D]**

Note that if no DirectInput controller exists at start-up, no controller defaults are made;
an XInput-only controller then has no bindings until the player resets the controls. **[D]**

### Cheat-code hashes **[V]**

92 entries, compared in this order. Each is the key of [hash.md](hash.md) (no case
folding) of the code's characters **in reverse order** (newest key first), upper-case. Entries
19, 34, 59, 90 and 91 are 0 and never match in practice (19 and 59 have an action that is
therefore unreachable by typing); the cheat page (phase 4) gives each entry's
effect.

| # | Hash | # | Hash | # | Hash | # | Hash |
|---|---|---|---|---|---|---|---|
| 0 | 0xDE4B237D | 1 | 0xB22A28D1 | 2 | 0x5A783FAE | 3 | 0xEECCEA2B |
| 4 | 0x42AF1E28 | 5 | 0x555FC201 | 6 | 0x2A845345 | 7 | 0xE1EF01EA |
| 8 | 0x771B83FC | 9 | 0x5BF12848 | 10 | 0x44453A17 | 11 | 0xFCFF1D08 |
| 12 | 0xB69E8532 | 13 | 0x8B828076 | 14 | 0xDD6ED9E9 | 15 | 0xA290FD8C |
| 16 | 0x3484B5A7 | 17 | 0x43DB914E | 18 | 0xDBC0DD65 | 19 | 0x00000000 |
| 20 | 0xD08A30FE | 21 | 0x37BF1B4E | 22 | 0xB5D40866 | 23 | 0xE63B0D99 |
| 24 | 0x675B8945 | 25 | 0x4987D5EE | 26 | 0x2E8F84E8 | 27 | 0x1A9AA3D6 |
| 28 | 0xE842F3BC | 29 | 0x0D5C6A4E | 30 | 0x74D4FCB1 | 31 | 0xB01D13B8 |
| 32 | 0x66516EBC | 33 | 0x4B137E45 | 34 | 0x00000000 | 35 | 0x78520E33 |
| 36 | 0x3A577325 | 37 | 0xD4966D59 | 38 | 0x5FD1B49D | 39 | 0xA7613F99 |
| 40 | 0x1792D871 | 41 | 0xCBC579DF | 42 | 0x4FEDCCFF | 43 | 0x44B34866 |
| 44 | 0x2EF877DB | 45 | 0x2781E797 | 46 | 0x2BC1A045 | 47 | 0xB2AFE368 |
| 48 | 0xFA8DD45B | 49 | 0x8DED75BD | 50 | 0x1A5526BC | 51 | 0xA48A770B |
| 52 | 0xB07D3B32 | 53 | 0x80C1E54B | 54 | 0x5DAD0087 | 55 | 0x7F80B950 |
| 56 | 0x6C0FA650 | 57 | 0xF46F2FA4 | 58 | 0x70164385 | 59 | 0x00000000 |
| 60 | 0x885D0B50 | 61 | 0x151BDCB3 | 62 | 0xADFA640A | 63 | 0xE57F96CE |
| 64 | 0x040CF761 | 65 | 0xE1B33EB9 | 66 | 0xFEDA77F7 | 67 | 0x8CA870DD |
| 68 | 0x9A629401 | 69 | 0xF53EF5A5 | 70 | 0xF2AA0C1D | 71 | 0xF36345A8 |
| 72 | 0x8990D5E1 | 73 | 0xB7013B1B | 74 | 0xCAEC94EE | 75 | 0x31F0C3CC |
| 76 | 0xB3B3E72A | 77 | 0xC25CDBFF | 78 | 0xD5CF4EFF | 79 | 0x680416B1 |
| 80 | 0xCF5FDA18 | 81 | 0xF01286E9 | 82 | 0xA841CC0A | 83 | 0x31EA09CF |
| 84 | 0xE958788A | 85 | 0x02C83A7C | 86 | 0xE49C3ED4 | 87 | 0x171BA8CC |
| 88 | 0x86988DAE | 89 | 0x2BDD2FA1 | 90 | 0x00000000 | 91 | 0x00000000 |

## Open questions

- Whether any 6–29 character key sequence hashes to 0 (it would trigger entry 19, the first
  zero entry).
