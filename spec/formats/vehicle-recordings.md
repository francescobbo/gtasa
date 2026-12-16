# Vehicle recordings (`.rrr`)

## Purpose

A vehicle recording is a pre-recorded drive: the position, orientation, velocity and controls of a
vehicle, sampled over time. Missions play recordings back to move vehicles along exact paths (chases,
escapes, scripted traffic), or let a vehicle's AI follow a recorded path. This page gives the file
layout, how the engine registers and loads recordings, and the exact playback math.

## Concepts

- **Recording**: one file `carrecNNN.rrr`, identified by the number NNN.
- **Frame**: one 32-byte sample of a recording.
- **Recording slot**: a registered recording (number, data when loaded, user count). There are at
  most **475** (the size of the recording range of resource IDs, see
  [img-archive.md](img-archive.md)).
- **Playback slot**: one of **16** simultaneous playbacks. Each holds the vehicle, the recording, the
  current frame, a playback clock, a speed factor, and the flags *paused*, *looped* and *AI mode*.
- **Direct mode**: the recording places the vehicle every frame (position, orientation, velocity,
  controls). **AI mode**: the vehicle drives itself with its normal physics and AI and uses the
  recording only as a path to follow (the following logic is phase 3).

## Data: the frame **[V]** (layout) **[O]** (contents)

A recording file is a sequence of 32-byte frames, little-endian, no header:

| Offset | Size | Content |
|---|---|---|
| 0 | 4 | Time, unsigned 32-bit, **milliseconds** from the start of the recording. Frame 0 has time 0; times increase. |
| 4 | 2 × 3 | Velocity x, y, z: signed 16-bit; metres per 1/50 s = value / 16383.5. |
| 10 | 3 | **Right** vector x, y, z: signed bytes, value / 127. |
| 13 | 3 | **Forward** vector x, y, z: signed bytes, value / 127. |
| 16 | 1 | Steering angle: signed byte, radians = value / 20. Files: −17 … 15. |
| 17 | 1 | Accelerator: signed byte, value / 100 (−100 … 100; negative = reverse). |
| 18 | 1 | Brake: signed byte, value / 100 (0 … 100 in the files). |
| 19 | 1 | Handbrake: non-zero = on (0 or 1 in the files). |
| 20 | 4 × 3 | Position x, y, z: 32-bit floats, metres. |

The up vector is not stored; it is the cross product right × forward.

End of the recording **[V]**: the first frame **after frame 0** whose time is 0 ends the recording
(it and everything after it are dropped). In the archive an entry fills whole 2048-byte sectors and
the unused tail is zero, so the zero time of the padding ends the data. A recording without padding
simply ends at the end of its data.

Units check **[O]**: over all 59,824 frames of the game, the distance between consecutive positions
is velocity × (time difference in ms) / 20 (median ratio 0.0506 against the expected 0.05), which
confirms milliseconds for time and metres per 1/50 s for velocity. Frame intervals are 12 … 663 ms.

### Where the files are **[V]**

`data\Paths\carrec.img` is an IMG archive (426 entries in the game, `carrec001.rrr` …), opened as an
image through the `IMG` line of `DATA\GTA.DAT`. The general directory loader registers every entry
with extension `RRR` (any IMG archive could contain them; `gta3.img` contains none **[O]**).

## Behaviour

### Registering **[V]**

For each `RRR` directory entry, in directory order, the engine takes the next recording slot and
reads the number from the name with the pattern `carrec%d`; if that fails, with `CARREC%d`; if
both fail, the number is **850**. The data is not loaded yet. The slot index decides the resource
ID (recording range start + slot index). There is no check against the 475 limit.

Lookup by number scans the slots in order and returns the first slot with that number; when none
has it, the lookup returns **slot 0** (the first registered recording) instead of failing
**(original behaviour)**.

### Loading **[V]**

Scripts request a recording by number (through the streamer, as a mission resource) and test
whether it is loaded (its data exists). When the resource arrives:

1. All bytes of the archive entry are kept as the frame data (whole sectors).
2. The recording is cut at the first frame after frame 0 whose time is 0 (above).
3. The times are **smoothed** (below).

**Time smoothing** **[V]**: if the recording has at least 3 frames, then for i = 1, 2, …, n − 2 in
increasing order (the sum is an unsigned 32-bit addition; the halving truncates):

    time[i] = floor((time[i−1] + time[i+1]) / 2)

where time[i−1] is the value **already smoothed** in the previous step. So the smoothing is a
running average that drifts along the recording, not a symmetric filter. The first and last frames
keep their times.

Unloading: a recording's data is freed when its user count drops to 0 at the end of a playback;
scripts can also free a recording by number (only when it is not in use), or all unused recordings
(at mission cleanup); at a full reset all recordings are freed.

### Starting a playback **[V]**

Inputs: vehicle, recording number, AI mode flag, looped flag. Scripts use three combinations:
(direct, not looped), (direct, looped) and (AI mode, not looped).

1. Find the recording slot by number (slot 0 if not found, see above).
2. Take the first playback slot that is not running. If all 16 run, the engine writes past the end
   of its tables **(original bug)**; never start a 17th playback.
3. Set: vehicle, playback clock 0, looped flag, speed 1.0, current frame 0, running, not paused, AI
   mode flag. The recording's user count increases by one. The vehicle remembers its playback slot.
4. AI mode: the vehicle gets the "follow recording" AI mission, and the current frame becomes the
   frame whose position is nearest (3D) to the vehicle's current position (first such frame on a
   tie).
5. Direct mode: the vehicle is marked as driven by a recording, and a second vehicle mark is
   cleared; the effect of both marks on physics is phase 3 **[?]**.

### Each frame **[V]**

Once per game frame, after the world's physics step (and not at all while the replay system is
playing back), for each running playback slot:

1. If the vehicle no longer exists, or is being removed, the playback stops (see *Stopping*).
2. Otherwise, AI-mode playbacks are skipped here (the vehicle AI reads the recording itself).
3. Unless paused, the playback clock advances:

       clock += (current game time ms − previous frame's game time ms) × speed × 0.25

   (the difference is an unsigned 32-bit number). **Note the factor 0.25**: at speed 1.0 the clock
   runs at a quarter of game time, so a recording plays four times slower than it was recorded
   unless a script sets the speed (see *Open questions*). A step over 500 clock units only prints a
   debug message.
4. Move the current frame: while the clock is later than the **next** frame's time and the next
   frame is inside the recording, step forward. Then, while the clock is earlier than the current
   frame's time and the current frame is not frame 0, step back. (Times compare as floats.)
5. If the next frame is at or past the end of the recording: a looped playback restarts (current
   frame 0, clock 0); otherwise the playback stops. Nothing else is done this frame.
6. Otherwise, apply the current frame A, then blend toward the next frame B with

       t = (clock − time_A) / (time_B − time_A)

   (single precision; t is not clamped).
7. A train is then placed on its track by the train code; the vehicle's collision processing runs;
   the vehicle is re-entered in the world sectors and its render frame updated; and the world is
   told that a vehicle moves here (a 5 m radius around its position, used to keep other traffic
   clear; phase 3).

#### Applying a frame **[V]**

1. Orientation: right = right bytes / 127, forward = forward bytes / 127, up = right × forward;
   position = the frame's position. These form the vehicle's matrix (not normalised).
2. Velocity = velocity shorts / 16383.5. Turning speed = 0.
3. Steering angle = steer / 20; accelerator = byte / 100; brake = byte / 100; handbrake on when the
   byte is non-zero.
4. If the vehicle is a motorbike, two of its riding-state flags are cleared **[?]** (phase 3).

(The "stop" variant, used by nothing in normal playback, also clears handbrake, pedals and velocity.)

#### Blending toward the next frame **[V]**

With M_A the matrix set from frame A and M_B the matrix decoded from frame B:

- every element of the right, forward and up vectors and of the position:
  `value = value_B × t + value_A × (1 − t)` (element by element, **no re-normalisation**: the
  blended axes can be slightly shorter than 1). The products and the sum are single precision;
  1 − t is rounded to single precision for the matrix;
- velocity: `v = t × (velocity_B / 16383.5) + v_A × (1 − t)` (here 1 − t is not rounded first);
- steering, pedals and handbrake keep the values of frame A (they are not blended); turning speed
  stays 0.

### Script controls **[V]** unless marked

- **Pause / unpause**: the clock stops advancing (step 3). If the vehicle has no playback, the
  engine writes the flag one entry past the table (it lands on the *looped* flag of slot 0)
  **(original bug)**.
- **Set speed**: sets the slot's speed factor.
- **Is playback going on** for a vehicle: true when a running slot has this vehicle.
- **Stop playback**: see *Stopping*.
- **Skip by distance d** **[V]**: walks the frames from the current one, forward when d > 0 (while
  a next frame exists), backward otherwise (while the current frame is past frame 1), subtracting
  (forward) or adding (backward) the **2D** distance (x and y only) between consecutive frame
  positions, until d reaches 0 (stepping back never reaches frame 0); the clock is set to the time of the reached frame. In AI mode the reached frame is also
  applied to the vehicle and its collision processing runs. If the vehicle has no playback, the
  engine uses slot 16 (past the table) **(original bug)**.
- **Switch to AI mode**: the slot enters AI mode, the vehicle gets the "follow recording" mission,
  the current frame becomes the frame nearest to the vehicle, the recording flag of the vehicle is
  cleared and the vehicle returns to normal physics.
- **Stop and keep the final state**: clears the vehicle's recording mark, applies the **last**
  frame of the recording to the vehicle (in either mode), runs its collision processing, then stops
  the playback as below.

### Stopping **[V]**

The vehicle (if any) forgets its playback slot and loses its "driven by recording" mark; the slot is
cleared and no longer running; the recording's user count decreases; at 0 the recording's data is
freed (the user count is one byte: stopping a playback whose count is already 0 wraps it to 255
**(original bug)**, unreachable in normal use) and its resource removed from the streamer.

## Interactions

- [img-archive.md](img-archive.md): the archive, the `RRR` extension and the resource ID range.
- Streaming (phase 2): loading and removal of recordings as mission resources.
- Scripts (phase 4): all playback commands.
- Vehicles and vehicle AI (phase 3): the "driven by recording" state, AI following a recording,
  trains on recordings.

## Fidelity notes

- Recording times are milliseconds, but the playback clock runs at 0.25 × game time × speed.
- The time smoothing uses the already-smoothed previous value.
- Blending is linear per matrix element, without re-normalisation, and only between the current
  frame (applied first) and the next one; controls are not blended.
- The recording ends at the first zero time after frame 0, not at the file end.
- An unknown recording number silently plays the first registered recording.

## Open questions

- The factor 0.25 on the playback clock: confirmed in the machine code, but it means playback at a
  quarter of real speed unless scripts raise the speed. Check how often the mission scripts set the
  playback speed (and to what) before treating it as the normal case.
- The exact meaning of the vehicle flags set and cleared by playback (phase 3).
- How AI mode follows the recording (phase 3, vehicle AI).
