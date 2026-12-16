# Compiled scripts (`main.scm`, `script.img`)

## Purpose

The game's missions, side activities, ambient behaviour and much of its world logic are not in
the engine. They are in **compiled scripts**: bytecode that a small virtual machine in the engine
runs, many "threads" at a time, a few instructions per thread per frame. `DATA\SCRIPT\MAIN.SCM`
holds the main script, the global variables, some tables and every mission.
`DATA\SCRIPT\SCRIPT.IMG` holds **streamed scripts**: small scripts that are loaded only when
needed (shop keepers, casino games, gym machines, ped and object "brains"). This page describes
the container, the instruction encoding and how the engine loads and decodes them. The meaning
of each command is in the script pages (phase 4, `script/`).

## Concepts

- **Script space**: one byte buffer of **269 000 bytes** that holds all script bytecode that is
  in memory, except streamed scripts. Bytes 0 to 199 999 hold the start of `MAIN.SCM`; bytes
  200 000 to 268 999 (69 000 bytes) are the **mission area**, where one mission at a time is
  loaded. All positions in the bytecode ("offsets") are byte positions in script space, or in
  a mission or streamed script (see *Jump targets*).
- **Script (thread)**: one running instance of bytecode. It has an instruction position, a
  return stack of 8 entries, 32 local variables, 2 timers, a condition result and a few flags.
  The engine has **96** script slots.
- **Command** (opcode): a 15-bit number, 0 to 2699, followed by its parameters.
- **Global variable**: a 4-byte cell in script space, named by its byte offset (16 bits). They
  live in the first segment of `MAIN.SCM`, so their initial values are the file's bytes.
- **Local variable**: one of the 32 cells of a script. **Mission scripts** use instead one shared
  block of **1024** mission locals.
- **Timers**: local numbers 32 and 33 are two millisecond timers that count up by themselves.
- **Mission**: a block of bytecode stored inside `MAIN.SCM` after the main script, copied into
  the mission area when started. Only one mission runs at a time.
- **Streamed script**: a block of bytecode stored in `SCRIPT.IMG`, loaded through the streaming
  system into its own memory; several can be in memory at once.
- **Segment**: a part of `MAIN.SCM` that starts with a jump over its own data. The jumps make the
  file executable from byte 0: the main thread starts at offset 0 and jumps through each
  segment's header to the code.

## Data: `MAIN.SCM` layout **[O]** (file) **[V]** (what the engine reads)

All integers are little-endian. "Jump" below means the 7-byte instruction: command word
`0x0002`, type byte `0x01`, then an int32 absolute target offset (see *Instruction encoding*).

| Part | Starts at | Content |
|---|---|---|
| Segment 0: globals | 0 | Jump to segment 1 (7 bytes); 1 byte: target game, `s` (`0x73`) in this file, not read by the engine; then the **global variable area**, from offset 8 to the start of segment 1. |
| Segment 1: model names | target of segment 0's jump | Jump to segment 2; 1 byte segment number (0); then the model name table. |
| Segment 2: missions | target of segment 1's jump | Jump to segment 3; 1 byte segment number (1); then the mission table. |
| Segment 3: streamed scripts | target of segment 2's jump | Jump to segment 4; 1 byte segment number (2); then the streamed-script table. |
| Segment 4 | target of segment 3's jump | Jump to segment 5; 1 byte (3); one int32 (0 in this file). Not read by the engine. |
| Segment 5 | target of segment 4's jump | Jump to the main code; 1 byte (4); two int32: the size of the global variable area in bytes (43 800 in this file) and a second number (569) whose meaning is unknown. Not read by the engine. |
| Main code | target of segment 5's jump | The main script's bytecode, up to "main script size" (from the mission table). |
| Missions | the offsets in the mission table | Each mission's bytecode, back to back, to the end of the file. |

In the shipped file: segment 1 at 43 808, segment 2 at 53 156, segment 3 at 53 720, segment 4 at
55 948, segment 5 at 55 960, main code at 55 976, main script size 194 125, file size 3 079 744.

The engine finds segments 1, 2 and 3 only by following the jump targets (it reads the int32 at
3 bytes past each segment's start). Each segment's data starts **8 bytes** after the segment start.

### Segment 1: model name table **[V]**

| Offset (from segment start) | Size | Content |
|---|---|---|
| 8 | 4 | Number of names *N* (the engine reads the low 16 bits). |
| 12 | 24 × *N* | Model names, ASCII, zero-padded, 24 bytes each. |

Name 0 is empty and not used. A command parameter that names a model can be **negative**: −*k*
means "the model whose name is entry *k* of this table". At load time the engine looks up the
model index of every name from entry 1 on (−1 if no model has that name). The engine holds at
most **395** names. (Which parameters accept negative model numbers is per command, phase 4.)

### Segment 2: mission table **[V]**

| Offset | Size | Content |
|---|---|---|
| 8 | 4 | Main script size: the end of the main code, as an offset in the file. Signed. |
| 12 | 4 | Size of the largest mission, in bytes. |
| 16 | 2 | Number of missions *M*, signed. |
| 18 | 2 | Number of "exclusive" missions, unsigned (0 in this file). |
| 20 | 4 | Size of the largest exclusive mission. |
| 24 | 4 × *M* | File offset of each mission, int32. |

The engine holds at most **200** mission offsets and does not check *M*. The shipped file has 135
missions; mission 0 starts exactly at the main script size, and the largest is 68 439 bytes.
A mission's size is not stored: it is the distance to the next mission's offset (the last one
runs to the end of the file). The engine does not use sizes; it always reads 69 000 bytes.

### Segment 3: streamed-script table **[V]**

| Offset | Size | Content |
|---|---|---|
| 8 | 4 | Size in bytes of the largest streamed script. |
| 12 | 4 | Number of records (79 in this file). **Not read by the engine.** |
| 16 | 28 × count | Records, below. |

Record (28 bytes):

| Offset | Size | Content |
|---|---|---|
| 0 | 20 | Script name, ASCII, zero-padded, without `.scm` (for example a shop script's name). |
| 20 | 4 | Position of the script in the compiler's output (in this file: the running sum of sizes, starting at the size of `MAIN.SCM`). **Not read by the engine.** |
| 24 | 4 | Size of the script's bytecode in bytes. |

The last record of the shipped file is a dummy script of 8 bytes, which is also in `SCRIPT.IMG`.

## Data: `SCRIPT.IMG` **[O]**

An IMG archive (see [img-archive.md](img-archive.md)) of `.scm` entries, one per streamed
script, named `<name>.scm`, in alphabetical order. The archive is added by the line
`IMG DATA\SCRIPT\SCRIPT.IMG` of `DATA\GTA.DAT`. Each entry is the raw bytecode, padded to whole
sectors; its real length is the size in segment 3. The shipped archive has the same 79 names as
segment 3, in a different order.

## Data: instruction encoding **[V]**

### Command word

An instruction starts with a 16-bit little-endian word:

- Bits 0–14: the **command number**, 0 to 2699 (`0x0000`–`0x0A8B`).
- Bit 15: the **negate flag**. When set, the result of this command's condition is inverted
  before it is combined (see *Conditions*). It has no effect on commands that are not conditions.

The parameters follow directly. Instructions are not aligned: any byte position is valid.

How many parameters a command reads, and of which kinds, is defined by the command (phase 4).
A few commands read a **variable-length list**: values until a type byte `0x00` (which ends the
list and is consumed). Command `0x05B6` is followed by **128 bytes** of raw inline data, which
the command skips. **[D]**

### Parameter types

Each parameter starts with a 1-byte **type**. Then:

| Type | Name | Bytes after the type | Value |
|---|---|---|---|
| `0x00` | end of list | 0 | Ends a variable-length list. |
| `0x01` | int32 | 4 | Signed 32-bit integer. |
| `0x02` | global variable | 2 | uint16 byte offset into script space; the variable is the 4 bytes there. |
| `0x03` | local variable | 2 | uint16 local number (0–31, 32–33 for the timers; up to 1023 in missions). |
| `0x04` | int8 | 1 | Signed 8-bit integer, sign-extended. |
| `0x05` | int16 | 2 | Signed 16-bit integer, sign-extended. |
| `0x06` | float | 4 | IEEE-754 single-precision float. (No fixed-point form exists in this game.) |
| `0x07` | global array element | 6 | See *Arrays*. 4-byte elements. |
| `0x08` | local array element | 6 | See *Arrays*. 1 local per element. |
| `0x09` | short string | 8 | 8 raw bytes (a text label, zero-padded). |
| `0x0A` | global short-string variable | 2 | uint16 byte offset; 8 bytes there. |
| `0x0B` | local short-string variable | 2 | uint16 local number; 8 bytes (2 locals). |
| `0x0C` | global short-string array element | 6 | See *Arrays*. 8-byte elements. |
| `0x0D` | local short-string array element | 6 | See *Arrays*. 2 locals per element. |
| `0x0E` | counted string | 1 + *L* | 1 length byte *L*, then *L* raw bytes, no terminator. |
| `0x0F` | long string | 16 | 16 raw bytes, zero-padded. |
| `0x10` | global long-string variable | 2 | uint16 byte offset; 16 bytes there. |
| `0x11` | local long-string variable | 2 | uint16 local number; 16 bytes (4 locals). |
| `0x12` | global long-string array element | 6 | See *Arrays*. 16-byte elements. |
| `0x13` | local long-string array element | 6 | See *Arrays*. 4 locals per element. |

A variable holds raw 32 bits: the same global can be read as an integer by one command and as a
float by another. The type byte tells only where the value is, not how to interpret it.

Which types the engine accepts depends on how the command reads the parameter:

- **Value** (number) parameters: types 1–8. A float literal is read exactly like an int32
  literal (raw bits). Any other type consumes only the type byte and **leaves the previous value
  of that parameter slot in place**.
- **Output variable** parameters (a command stores a result): types 2, 3, 7, 8. Other types
  consume only the type byte and store nothing.
- **Variable reference** parameters (a command changes a variable in place): types 2, 3, 7, 8 and
  the string-variable types 0x0A–0x0D, 0x10–0x13.
- **Text** parameters: types 9–0x13 (see *Strings*).

### Arrays

An array element operand is three uint16 words:

| Word | Content |
|---|---|
| 0 | Array base: a byte offset (global arrays) or a local number (local arrays). |
| 1 | The index variable: a byte offset of a global, or a local number. |
| 2 | Flags. Bit 15 set: the index variable (word 1) is a **global**; clear: a **local**. The low 8 bits hold the array length and bits 8–14 the element kind (0 integer, 1 float, 2 short string), written by the compiler. |

The engine uses **only bit 15** of word 2. It does **not** check the index against the length.

- Global arrays: element address = base + index × element size (4, 8 or 16 bytes), with the
  full 32-bit index.
- Local arrays: element's local number = base + index × locals per element (1, 2 or 4), where
  the index is first cut to its low 16 bits.

### Strings

A text parameter is read into a buffer of the size the command wants (8 or 16 bytes, sometimes
other sizes). By type:

- `0x09`: always 8 bytes copied, whatever the buffer size.
- `0x0A`, `0x0B`, `0x0C`, `0x0D`: up to 8 bytes copied, stopping after a zero byte (the rest of
  the 8 is zero-filled).
- `0x0F`: the first min(size, 16) bytes copied; the instruction position always moves 16 bytes.
- `0x10`, `0x11`, `0x12`, `0x13`: like the 8-byte variables, with min(size, 16) bytes.
- `0x0E`: the *L* bytes are copied, then the buffer is zero-filled from *L* to its size when *L*
  is smaller. When *L* is larger than the buffer, it overflows. **(original bug)** The copy count
  is the length byte read as a **signed** 8-bit number: for *L* ≥ 128 nothing is copied and the
  position stays on the first character, so the following bytes are decoded as instructions.
  **(original bug)** (The zero-fill test uses *L* as unsigned.)

### Jump targets **[V]**

A jump target is a value parameter (normally an int32). It means:

- **Zero or positive**: an offset from the start of script space, i.e. an offset in `MAIN.SCM`.
- **Negative**: an offset from the start of the **current script's own code block**: the new
  position is block start + |target|. Missions and streamed scripts are compiled this way: all
  their jumps are negative, so they work wherever they are loaded. The block start is the mission
  area for a mission, and the script's own memory for a streamed script.

This rule applies to the commands that jump, call a subroutine, or set the scene-skip position.
**The commands that start a new script take only non-negative offsets in `MAIN.SCM`**:

- "Start new script" (`0x004F`): a target of 0 or more is counted from the start of script space.
  A **negative** target does not use the block start: the new script starts at script-space
  offset **79** (`0x4F`, the command's own number). **(original bug)**
- "Start mission script" (`0x00D7`): the target is always counted from the start of script space,
  also when negative (a negative target gives a position before script space). **(original bug)**

A script started by either command has **no block start** (zero): a negative jump inside it goes
to an invalid position. Code started this way must use only non-negative jumps.

## Behaviour

### Start-up loading **[V]**

When a new game starts (or a saved game is loaded):

1. Fill the whole script space with zeros, clear the 1024 mission locals, put all 96 script slots
   on the idle list.
2. Open `DATA\SCRIPT\MAIN.SCM` and read **at most 200 000 bytes** into the start of script space.
   The rest of the file (the missions) stays on disc. The read size is not checked.
3. Read segment 1 (model names), resolve the names to model indices.
4. Read segment 2 (mission table).
5. Read segment 3 (streamed-script table), see below.
6. After this start-up, the game starts one script at offset 0 (the main thread). It runs
   through the segment jumps into the main code.

A saved game then replaces script space and the running scripts with its own copy (save page,
phase 4).

### Streamed scripts **[V]**

1. **Registration**: while the IMG directories are read at start-up, every entry with extension
   `SCM` is given the next free streamed-script slot, in directory order, named after the entry
   (name without extension). There are **82** slots. The slot's resource ID is 26 230 + slot.
   Registration happens even when the asset turns out to be a duplicate of one in an earlier
   archive, so a duplicate uses up a slot (see [img-archive.md](img-archive.md)).
2. **Sizes**: at script start-up, for each record *k* of segment 3, from 0 up to the number of
   **registered** slots − 1, the engine finds the registered slot with the same name (ignoring
   case) and stores in it the record's size and the record number *k*. Scripts refer to a
   streamed script by this record number; the engine turns it into the slot.
3. **Loading**: when a streamed script is requested, the streaming system reads its IMG entry;
   the engine allocates a buffer of the stored size and copies that many bytes into it.
4. **Starting**: a script command (or a ped or object brain) starts it. The command's parameter is
   the record number *k* of segment 3; the engine searches its slots for it. If its code is in memory,
   a new script begins at the first byte of the code, with that code as its block start for
   negative jumps, and the slot's user count is increased by 1. When the script ends, the count
   is decreased. Parameters given to the start command go into the new script's locals 0, 1, 2 …
   If the code is **not** in memory, no script starts, and a non-empty parameter list is written
   through a null script: the original crashes. **(original bug)** Scripts always request and wait
   for the streamed script before starting it.

The same rule applies to the "start new script" command for `MAIN.SCM` code: the value list
after the target goes into the new script's own locals 0, 1, 2 … (never into the mission locals,
even when the caller is a mission; the values themselves are read with the caller's locals).
**The list length is not checked against 32.** **(original bug: a longer list writes past the
locals.)**

### Starting a mission **[V]**

The "load and launch mission" command gives a mission number:

1. If the exclusive-mission count is above 0, a number up to 65 532 makes the command do nothing;
   a larger one selects mission 65 535 − number. (Not used by the shipped file, which has no
   exclusive missions.)
2. Open `MAIN.SCM`, seek to the mission's offset, read **69 000 bytes** into the mission area.
   (The read starts at the mission and runs on into the next missions; only the mission's own
   bytes are executed.)
3. Clear all 1024 mission locals.
4. Start a new script at the start of the mission area, with the mission area as its block start,
   marked as a **mission** (its locals are the mission locals) and with **mission clean-up**
   enabled.
5. Set the "a mission is running" state and reset some game logic for missions (phase 4).

The mission's bytecode is read from the file each time; a mission cannot be longer than 69 000
bytes.

### Decoding loop **[V]**

Each frame, the engine runs the active scripts in list order (newest started first). Scripts
started during the frame are put at the head of the list and so first run next frame. The engine
has no check for running out of the 96 slots (starting a 97th script crashes the original).
For one script:

1. If the script's wake-up time is later than now, skip it this frame.
2. Otherwise, repeat:
   1. Read the command word at the instruction position; move on 2 bytes.
   2. Remember the negate flag (bit 15) for this command.
   3. Run the command (number = word AND `0x7FFF`). It reads its parameters, moving the position.
   4. If the command says "stop for this frame" (wait, end of script, and a few others), stop.
      Otherwise continue with the next command.

There is no limit on the number of commands per frame: a script that never waits freezes the game.

### Command groups **[V]**

The engine dispatches by hundreds: commands 0–99 go to the first handler, 100–199 to the second,
…, 2600–2699 to the 27th. There is no handler for 2700 and above. Inside a group, a command number
with no meaning does nothing and reads no parameters. **[D]**

### Variables **[V]**

- A **local** number *n* means the script's own local *n*, or, in a mission script, mission local
  *n* (0–1023).
- Locals 32 and 33 are the two **timers**. Every frame, before a script runs, the frame time in
  milliseconds is added to its two timers. The frame time in ms is (time step ÷ 50 × 1000),
  computed in double precision and truncated toward zero to an integer (the time step is in
  units of 1/50 s). For mission scripts, mission locals 32 and 33 are the
  timers; they are increased once per frame (before any script runs).
- A **global** at byte offset *o* is the 4 bytes at script space + *o*. Globals can be anywhere in
  the first 65 536 bytes; the compiler puts them in segment 0.

### Conditions **[V]**

Conditions are commands that compute true or false. They combine into one **condition result**
per script:

1. A condition command computes its value. If its negate flag is set, the value is inverted.
2. The combine state, set by the "and/or" command (`0x00D6`) before a group of conditions, says
   what to do:
   - State 0: the result becomes the value.
   - State 1–8 (AND group): result = result AND value; then the state counts down by 1 (from 1 it
     becomes 0).
   - State 21–28 (OR group): result = result OR value; then the state counts down by 1 (from 21
     it becomes 0).
   - Any other state: nothing happens.
3. The "and/or" command's parameter *N*: 0 → state 0 and result false; 1–8 → state *N* + 1 and
   result **true** (the next *N* + 1 conditions are ANDed); 21–28 → state *N* + 1 and result
   **false** (the next *N* − 19 conditions are ORed). Any other *N* is stored as the state and the
   result is not changed.
4. The conditional jump (`0x004D`) jumps when the result is false.

### Subroutines **[V]**

The call command (`0x0050`) pushes the position after its own parameter and jumps; the return
command (`0x0051`) pops it. The stack has **8** entries per script and **no overflow or underflow
check**. **(original bug: a ninth nested call corrupts the script; a return with an empty stack
reads far outside it.)**

## Interactions

- [img-archive.md](img-archive.md): `SCRIPT.IMG` entries, resource IDs, the disk chain.
- Streaming (phase 2): loads streamed scripts on request.
- Model information (`formats/data-files.md`, IDE): model names of segment 1.
- Script VM and commands (phase 4, `script/`): the meaning of each command, the per-script state,
  brains, mission clean-up, saving of script space.
- Text: [gxt.md](gxt.md): text labels in string parameters are GXT keys.

## Fidelity notes

- A float literal and an integer literal are interchangeable at the byte level: the engine does
  not convert between them. A command that wants a float and gets an int32 literal sees its bits.
- A parameter of a wrong type does **not** reset the value: the parameter slot keeps whatever the
  previous command left there.
- Local array indices are cut to 16 bits; global array indices are not. Neither is checked.
- Negative jump targets are relative to the script's block start; new-script start offsets are
  not. A compiler that emits negative offsets for a "start new script" inside a mission produces
  code that runs garbage.
- The engine reads only the first 200 000 bytes of `MAIN.SCM` at start-up: the main code and the
  tables must fit there (the shipped main script ends at 194 125).
- The mission table and the streamed-script records are trusted: no counts are checked against
  the engine's capacities (200 missions, 82 streamed scripts, 395 model names).

## Open questions

- The meaning of the second number of segment 5 (569) and of segment 4; the engine does not read
  them.
- Behaviour when a segment-3 name matches no registered streamed script (see provenance).
