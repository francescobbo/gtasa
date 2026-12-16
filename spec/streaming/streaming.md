# Resource streaming

## Purpose

The game world is far larger than the memory the engine allows itself. The **streamer** keeps only
the resources that are needed now (models, texture dictionaries, collision files, map placement
files, path-node areas, animation blocks, vehicle recordings, streamed scripts) and reads the rest
from the IMG archives on demand, in the background, while the game runs. This page describes the
streamer itself: the state of each resource, the request queue, the read channels, how one read
picks up several neighbouring files, the dependencies between resources, the memory budget and
what is thrown out when it is exceeded. *Which* resources the game asks for each frame is on
[world-streaming.md](world-streaming.md).

## Concepts

- **Resource**: one streamable file, identified by its **resource ID** in one shared numbering
  (models 0–19 999, texture dictionaries from 20 000, collision files from 25 000, binary IPL files
  from 25 255, path-node areas from 25 511, animation blocks from 25 575, vehicle recordings from
  25 755, streamed scripts from 26 230). The ranges and how the archive directories fill them are
  in [formats/img-archive.md](../formats/img-archive.md). The table has **26 312** IDs, so the
  streamed-script range is **82** IDs (26 230–26 311).
- **Location**: (image slot, start sector, size in sectors) from the archive directory. A
  resource with size 0 has no file and cannot be streamed.
- **Load state**: one of five values (below).
- **Request flags**: a byte of flags per resource that says *why* it is wanted; they decide what
  may be thrown out and what may be cancelled.
- **Requested list** and **loaded list**: two doubly linked lists threaded through the resource
  table. The requested list is the queue. The loaded list orders loaded resources from the most
  recently touched (front) to the least recently touched (back): it is the eviction order.
- **Channel**: one of **two** read slots. A channel reads one contiguous run of sectors into its
  own buffer; the run may hold up to 16 resources that lie next to each other on disc.
- **Disc chain** ("next on disc"): for each resource, the resource whose file directly follows it
  in the same archive (set by the directory loader, see
  [img-archive.md](../formats/img-archive.md), *Disk chain*).
- **Big resource**: a file larger than one channel buffer. It is read with both buffers and loaded
  in two parts.
- **Memory budget**: a byte count. The streamer counts the bytes of every loaded resource as its
  size in sectors × 2048 (the file size, not the real memory use) and frees resources when a new
  one would push the count over the budget.
- **Reference count**: models, texture dictionaries, animation blocks and scripts each count their
  users (entities, models, peds, running scripts). A resource with users is never thrown out by
  the memory logic. Model reference counting is on [core/model-info.md](../core/model-info.md).

## Data

### Per resource **[V]**

| Field | Type | Meaning |
|---|---|---|
| Image slot | 0–7 | archive the file is in |
| Start sector | unsigned 24 bits | position in the archive |
| Size | sectors | 0 = no file |
| Next on disc | resource ID or none | disc chain |
| Flags | 8 bits | request flags (table below) |
| Load state | 0–4 | below |
| List links | previous, next (resource IDs) or none | membership in the requested or the loaded list (one at a time) |

Load states:

| Value | State | Meaning |
|---|---|---|
| 0 | not loaded | nothing in memory |
| 1 | loaded | in memory and usable |
| 2 | requested | waiting in the requested list |
| 3 | reading | taken out of the queue and put in a channel; the read is in progress |
| 4 | finishing | a big resource whose first half is loaded and whose second half waits |

The lists have fixed sentinel entries at both ends. "Front" of a list means right after its head
sentinel; new entries are always inserted at the front.

### Request flags **[V]** (bit values) / **[D]** (summary of uses)

| Bit | Effect |
|---|---|
| `0x02` | **Keep (game)**: a loaded resource with this flag is not on the loaded list, so the memory logic never removes it. Set by the game's own needs (cop models, the population, the default ped). Cleared by the "no longer needed" operation. Models already in memory at start-up get it. |
| `0x04` | **Keep (mission)**: the same protection, set by scripts and a few systems (script model requests use `0x04 | 0x08`, urgent path areas `0x04`). Cleared by the mission release operation, which also releases the model's texture dictionary. |
| `0x08` | **Keep the request**: a resource that is not yet loaded is not cancelled when its keep flags are cleared; a texture dictionary or animation block with any of `0x02`/`0x04`/`0x08` is loaded even when no queued model needs it. Used for normal path areas, gang models, zone cars, animation blocks needed by a model. |
| `0x10` | **Priority**: counted in the priority count. While priority requests exist, only priority requests are read. |
| `0x20` | **Load scene**: set on what a load scene requests; such resources are skipped by the first eviction pass, are shown at once without fading in, and their dictionaries are not freed by the dictionary pass. Cleared from every resource at the end of a load scene. |
| `0x40` | **[?]** no setter found; it is among the flags that save a request from a load scene's clean-up. |
| `0x80` | **Special model**: the model slot was loaded through a special-model request (below). |

A request with none of `0x02`, `0x04`, `0x08`, `0x10` is a **plain request**: every frame, after
the channels have been serviced, all plain requests still waiting are dropped
([world-streaming.md](world-streaming.md), *Per-frame update*). **[V]**

### Global state **[V]**

| State | Value / range |
|---|---|
| Request count | number of entries in state 2 on the requested list |
| Priority count | number of queued requests with flag `0x10` (reset to 0 by the file chooser when no priority request can be read) |
| Memory used | bytes, sum of size × 2048 over loaded resources |
| Memory budget | **52 428 800** bytes (50 MiB) |
| Loaded-vehicle limit | **22** vehicle models |
| Channels | 2, each: up to 16 resource IDs with their sector offsets in the buffer, state (idle, reading, waiting for a second half, error), start position, sector count, retry counter, last status |
| Read buffer | one block of *B* sectors; channel 0 uses the first half, channel 1 the second half |
| Big-file flag | set while a big resource is being read |
| Channel in error | none or a channel number |
| Ped model slots | 8 model IDs (population, [world-streaming.md](world-streaming.md)) |
| Car model lists | the loaded vehicle models, sorted into lists (appropriate for the zone, inappropriate, special, per gang) |

**Read buffer size** *B*: the largest "streaming size" of any directory entry of the streamed
archives, rounded up to an even number. Each channel buffer is *B* / 2 sectors. **[V]** With the
game's archives the largest entry is `vgwsthiway1.txd` (1263 sectors), so *B* = 1264 and each
channel holds **632 sectors (1 294 336 bytes)**. 49 files of `GTA3.IMG`, all texture
dictionaries, are bigger than 632 sectors and are big resources. **[O]**

**Memory budget** **[V]**: the file `stream.ini` (game folder) is read at start-up before the
streamer is initialised. Its `memory` and `devkit_memory` lines set the budget to the value × 1024
(`devkit_memory` wins), `vehicles` sets the loaded-vehicle limit. The streamer's initialisation
then sets the budget to 52 428 800 and the limit to 22 **unconditionally**, so the values of
`stream.ini` have no effect **(original behaviour)**. (The shipped file has `memory 13500`,
`vehicles 12` **[O]**.)

## Behaviour

### Initialisation **[V]**

1. Every resource: state 0, no links, no next on disc, image 0, size 0, offset 0. Both lists empty.
2. Resource IDs **374–381** are marked loaded (state 1). **[?]** No IDE file of the game defines
   models with these IDs; the reason is unknown.
3. Memory used 0, no channel in error, big-file flag clear, both channels idle with all 16 IDs
   empty, priority count 0, 8 ped model slots empty.
4. Every model that already has its graphics in memory (models created by the engine itself) gets
   state 1 and flags = `0x02`; if it is a single-atomic model its fade alpha is 255. Every texture
   dictionary already loaded gets state 1.
5. A directory for up to **550** extra model files ("models without a definition",
   [img-archive.md](../formats/img-archive.md)) is created, then the archive directories are read.
6. The read buffer is allocated (*B* sectors, 2048-byte aligned).
7. Budget and vehicle limit are set (above). **[D]** The initialisation runs while the main data
   list is processed, when its first `IPL` line is reached ([formats/data-lists.md](../formats/data-lists.md)). The **RW-object list** (the entities that currently
   have graphics, [world-streaming.md](world-streaming.md)) gets 1000 nodes.

### Requesting a resource **[V]**

Request(ID, flags):

1. If the resource is in state 2 and the flags include `0x10` and the resource does not have it
   yet: the priority count increases by 1 and the resource gets `0x10`. If the resource is in state
   1, 3 or 4, bit `0x10` is removed from the incoming flags. Then the incoming flags are OR-ed into
   the resource's flags.
2. **State 1 (loaded)**: if the resource is on a list (the loaded list), it is taken off; then it is
   put back at the **front** of the loaded list unless it is a vehicle model or a ped model, or it
   has `0x02` or `0x04`. This is the "recently used" touch of the eviction order. A loaded
   resource that is on no list stays on no list. Done.
3. **States 2, 3, 4**: nothing more.
4. **State 0**:
   1. A model first requests its texture dictionary with the same flags, then, if it uses an
      animation block, that block with flags `0x08` (always `0x08`, whatever the model's flags).
   2. A texture dictionary that has a parent dictionary requests the parent with the same flags.
   3. The resource is put at the front of the requested list, the request count increases by 1,
      and the priority count by 1 if the flags include `0x10`.
   4. The resource's flags are **replaced** by the incoming flags, and the state becomes 2.

Dependencies are therefore requested first but sit **behind** the resource in the list (each new
request goes to the front). The file chooser handles the order (below).

### Releasing a resource

**No longer needed** (game) **[V]**: clear `0x02`. If `0x04` is set, stop. If the resource is
loaded and on no list, put it at the front of the loaded list. If it is not loaded and has no
`0x08`, remove it (this cancels a pending request). The same operation exists for "a model's texture
dictionary".

**Mission release** **[V]**: clear `0x04`; unless `0x02` is set, apply the same rule (loaded → on
the loaded list; not loaded and no `0x08` → removed). For a model, repeat once for its texture
dictionary.

Once on the loaded list, a resource can be thrown out by the memory logic when nothing references
it.

### Removing a resource **[V]**

Remove(ID) does nothing for state 0. Otherwise:

1. **State 1**: the type-specific unload runs:
   - model: its graphics are destroyed (see [core/model-info.md](../core/model-info.md)); a ped
     model is cleared from every ped model slot that holds it (each one decreases the ped model
     count); a vehicle model is taken out of all car model lists and its drivers' model choices are
     released;
   - texture dictionary: the dictionary is destroyed and its parent loses one user; a parent with
     no users left is removed too ([formats/txd.md](../formats/txd.md));
   - collision file: the collision data of its models is freed ([formats/col.md](../formats/col.md),
     *Unloading a slot*);
   - IPL file: its entities are deleted ([formats/ipl.md](../formats/ipl.md));
   - path-node area: its nodes are freed ([formats/path-nodes.md](../formats/path-nodes.md));
   - animation block: its animations are freed ([formats/ifp.md](../formats/ifp.md));
   - vehicle recording: nothing is freed **(original behaviour)**;
   - streamed script: it is freed.

   Then memory used decreases by size × 2048 (also for recordings).
2. If the resource is on no list and is in state 3, its ID is erased from every slot of both
   channels (the data arrives and is ignored). If it is on a list and in state 2, the request
   count decreases by 1 and, if it has `0x10`, the flag is cleared and the priority count
   decreases. It is then unlinked.
3. **State 4** (first half loaded): the half-built object is freed (dictionary, collision, IPL,
   animation block or script; for a model a renderer call **[?]** that is never reached, because
   models are never loaded in two parts).
4. State becomes 0. **The flags are kept.**

### Choosing the next file **[V]**

The chooser walks the requested list from the front and considers an entry only if priority
requests do not matter for this call, or the priority count is 0, or the entry has `0x10`. For a
considered entry:

1. **Model**: if its texture dictionary is neither loaded nor being read, the dictionary is
   requested with the model's flags and the model is skipped; else if its animation block is
   neither loaded nor being read, the block is requested with `0x08` and the model is skipped.
2. **Texture dictionary** with a parent that is neither loaded nor being read: the parent is
   requested with `0x08`, the dictionary is skipped.
3. **Animation block**: skipped while the game has blocked animation streaming **[?]** (a game
   state flag also set during the start-up loading) or while model 7 (the default ped `male01`) is
   not loaded.
4. The entry's **position** = (the archive's file number × 2²⁴) + start sector, compared as an
   unsigned number. The archive's file number is the order in which the engine opened the
   archive files, so archives compare in opening order, then by sector.

The result is the considered entry with the smallest position **at or after** the end of the last
read; if there is none, the one with the smallest position overall ("wrap around", as a disc head
would). Ties keep the entry found first. If no entry qualifies and the priority count is not 0, the
priority count is **set to 0** (stale priority requests are forgotten) and the search is repeated
without the priority restriction. Result: a resource ID or none.

### Starting a read on a channel **[V]**

For an idle channel *c*:

1. Choose the next file, starting from the end of the previous read, priority only.
2. While the chosen resource has none of `0x02`/`0x04`/`0x08` and is a texture dictionary that no
   queued or reading model or dictionary needs, or an animation block that no queued or reading
   model needs: remove it (the request is dropped), and choose again starting after its position.
   Stop if nothing is left.
3. If the chosen resource is larger than a channel buffer: if *c* is channel 1 or channel 1 is not
   idle, give up for now (no read). Otherwise set the big-file flag.
4. Fill the batch, at most **16** entries, starting with the chosen resource and then following
   the **disc chain** (next on disc). Stop before an entry when:
   - there is no next entry, or it is not in state 2 (not requested);
   - priority requests exist and it has no `0x10`;
   - it is a model and: a ped model is already in the batch and this is a ped model; or a vehicle
     model is already in the batch and this is a vehicle model; or its texture dictionary or
     animation block is neither loaded nor being read;
   - it is an animation block and animation streaming is blocked or model 7 is not loaded (as
     above);
   - it is a non-model other than an animation block (dictionary, collision, IPL, …), "vehicle in
     batch" is set (below), and this one is **201 sectors or larger**;
   - adding its size would make the batch larger than one channel buffer, and it is not the first
     entry (the first entry is always taken, even when it is a big resource).
5. Each accepted entry gets its sector offset inside the buffer (running total), state 3, is taken
   off the requested list (request count −1; if it has `0x10`, the flag is cleared and the priority
   count −1). A ped model marks "ped in batch", a vehicle model "vehicle in batch"; a non-model
   larger than 200 sectors also marks "vehicle in batch".
6. One read is issued: start = position of the first entry, length = sum of the sizes, into the
   channel's buffer. Because the batch follows the disc chain, the files are contiguous on disc.
   The channel becomes **reading**.

A big resource is read into channel 0's buffer and runs on into channel 1's buffer (the whole
read buffer). While the big-file flag is set, channel 1 is not used.

### Finishing a read **[V]**

When a reading channel's read has completed without error, the channel becomes idle and:

- If it was **waiting for a second half**: the second half of its big resource is loaded (below).
- Otherwise each of its up to 16 resources, in batch order:
  1. A **vehicle model** that arrives while the loaded-vehicle count is at or above the limit,
     when no loaded vehicle model can be freed (see *Freeing memory*, vehicle choice) and the model
     has neither `0x02` nor `0x04`: the model is removed (its data is thrown away). Then if it
     still has neither flag, its texture dictionary is removed if nothing uses it; otherwise it is
     requested again with its flags. **(original bug)** The model's ID is **not** erased from the
     channel slot. It stays there until the channel's next batch overwrites the slots, and until
     then the "is this dictionary / animation block needed by a reading model" tests still count
     it.
  2. Otherwise, unless it is an IPL file, room is made for its size (*Making room*).
  3. The data is converted (*Loading the data*).
  4. If the resource is now in state 4 (first half of a big dictionary), the channel becomes
     **waiting for a second half**, remembering this resource.
- If the big-file flag is set and the channel is not waiting for a second half, the flag is
  cleared and channel 1's resource slots are emptied.

If the read failed (status other than "done", "busy" or "queued"), the channel enters the error
state and the retry procedure starts if no other channel is already in error (*Read errors*).

### Loading the data **[V]**

The data of one resource is read from the channel buffer at its sector offset, as a memory stream
of size × 2048 bytes.

**Model** (the main model load routine):

1. If its texture dictionary is not loaded, or it uses an animation block that is not loaded:
   *fail and request again* (below).
2. Otherwise one user is added to the dictionary and to the animation block, and the dictionary
   is made current.
3. A **single-atomic** model (buildings, objects): if the data starts with a UV-animation
   dictionary chunk (type `0x2B`), that dictionary is read and made current; the stream is then
   restarted from the beginning and the model is read as described in
   [formats/dff.md](../formats/dff.md), *Loading a streamed model*; the UV-animation dictionary is
   destroyed afterwards (the model keeps what it needs). Any other model is read as a whole clump.
4. The users added in step 2 are released (the animation block without unloading it). On failure:
   fail and request again. A **vehicle** model is then added to the car model lists (below), which
   always succeeds.

**Texture dictionary**: if its parent is not loaded: fail and request again. If it has none of
`0x02`/`0x04`/`0x08` and no queued or reading model or dictionary needs it: it is removed and the
load ends (no new request). If the big-file flag is clear the dictionary is read whole; otherwise
only its first half is read ([formats/txd.md](../formats/txd.md), *Split loading*) and the state
becomes 4. Failure: fail and request again.

**Collision file**, **IPL file**: their loaders ([formats/col.md](../formats/col.md),
[formats/ipl.md](../formats/ipl.md)); failure: fail and request again.

**Path-node area**: read by [formats/path-nodes.md](../formats/path-nodes.md); never fails.

**Animation block**: as for a dictionary, if it has none of `0x02`/`0x04`/`0x08` and no queued or
reading model uses it, it is removed and the load ends. Otherwise the animation file is read
([formats/ifp.md](../formats/ifp.md)) and the animation groups are rebuilt.

**Vehicle recording**, **streamed script**: their loaders (phase 3 / phase 4 pages).

After a successful load:

- For a single-atomic model: its **fade alpha** starts at 255 (shown at once) if the resource has
  `0x04` or `0x20`, else at 0 (fades in).
- The resource is put at the front of the loaded list **unless** it has `0x02` or `0x04`, or it is
  a vehicle model, a ped model, a collision file, an IPL file, a path-node area or a vehicle
  recording. So the loaded list (and with it the eviction) only ever holds **models other than
  vehicles and peds, texture dictionaries, animation blocks and streamed scripts**.
- Unless the state is 4: state becomes 1 and memory used increases by size × 2048.

**Fail and request again**: the resource is removed and requested again with its own flags (so it
goes back to the front of the queue).

### Big resources: the second half **[V]**

When a channel is waiting for a second half, the next time it is serviced the second half is
loaded from the same buffer (no new read):

- **Texture dictionary**: one user is added, the rest of the textures is read
  ([formats/txd.md](../formats/txd.md)), the parent link is made, the user is released.
- **Model**: the two-part path for models exists (finish the clump, then the model, dictionary
  and animation block users are released) but no model is ever started in two parts: **(dead in
  the original)**. Only texture dictionaries are big resources in practice.
- If the resource is not in state 4 any more (it was removed meanwhile), a model resource releases
  one model user (which also releases a user of its dictionary, possibly unloading it) and
  nothing else happens; the load counts as failed.

Then memory used increases by size × 2048 and the state becomes 1, **before** the result is
checked. On failure the resource is removed (which subtracts the bytes again) and requested again.

### Servicing the channels each frame **[V]**

Once per frame (from the per-frame update, [world-streaming.md](world-streaming.md)) with a
**current channel** that alternates:

1. If the big-file flag is set, the current channel is 0.
2. If the current channel is not idle, its read is checked: if complete, it is finished as above;
   if busy, nothing happens.
3. If the big-file flag is clear: if the **other** channel is idle, a read is started on it; then if
   the current channel is idle (and the flag is still clear), a read is started on it.
4. Unless the current channel is waiting for a second half, the current channel switches to the
   other one.

A second half is therefore loaded one frame after its first half, at the earliest. The streamer
never waits for the disc during a normal frame.

### Loading everything now **[V]**

"Load all requested" (optionally *priority only*) is the blocking load used by load scene, the
collision and IPL "now" loads, scripts and start-up. It does nothing if it is already running
(no nesting). Otherwise:

1. Flush: wait for both channels and finish what they hold (a waiting second half too).
2. *n* = max(10, 2 × request count) iterations at most. Starting with channel 0:
   1. Stop when the requested list is empty and both channels are idle.
   2. With the big-file flag set, use channel 0.
   3. If the channel is busy, wait for its read; if it was reading, finish it, and if that left it
      waiting for a second half, finish the second half at once.
   4. If *priority only* and the priority count is 0: stop.
   5. If the big-file flag is clear: start a read on the other channel if idle, then on this one if
      idle.
   6. Stop if both channels are idle; otherwise switch channels.
3. Flush again.

Requests that cannot be read yet (a model whose dictionary is missing) make the chooser request
the dependency, which is read in a later iteration; the iteration limit bounds the work.

### The "very busy" test **[V]**

The streamer is **very busy** when the renderer found a visible entity whose model is missing in
this frame ([world-streaming.md](world-streaming.md), *Requests from the renderer*) or when more
than **5** requests are queued. Optional work is skipped while very busy: the per-frame zone
model requests ([world-streaming.md](world-streaming.md)), and some audio and other systems that
want to load something optional.

### Read errors **[V]**

A read error (a failed file read) puts the channel in the error state. If no other channel is in
error, this channel becomes the channel in error and the retry loop runs **inside the frame**
(the game stops):

1. Loop until the error is over (no channel in error). Each turn: the full-screen message
   `CDERROR` is shown; then by the channel's state:
   - idle: the read is issued again;
   - reading: the channel is checked; if the read completed it is finished (and a waiting second
     half is finished at once) and the error is over; otherwise loop;
   - error: the retry counter increases; the channel's status is read; busy or queued → loop;
     anything else → the same read is issued again, the channel becomes reading, its counter is set
     to −600;
   - waiting for a second half: loop.
2. On leaving, the loading-screen timer is resumed (it matters only during the loading screen).

The finishing of a channel that is already in error marks it as in error again, but only the first
channel in error runs the loop. There is no limit on retries and no wait between turns: a
permanently failing read hangs the game in this loop **(original behaviour)**.

### Making room **[V]**

Before a resource of *s* bytes is converted ("make room for *s*"), with *L* = budget − *s*:

1. If memory used < *L*: nothing to do. (Unsigned compare: if *s* > budget, *L* wraps around to a
   huge value and nothing is done.)
2. Repeat while memory used ≥ *L*: free one resource with protection mask `0x20` (*Freeing one
   resource*). If that finds nothing, run the sector sweep down to *L* (below) and stop.

Room is made **before** the conversion but the new resource's bytes are added after it, so memory
used can exceed the budget by up to one resource. If nothing can be freed the resource is loaded
anyway: the budget is a target, not a hard limit.

The memory manager also calls "make room" when an allocation fails, with
*s* = budget − memory used + **256 000**: this frees about 256 000 bytes of streamed data. **[V]**
(What else the memory manager does is not part of this page.)

### Freeing one resource **[V]**

Free-one(mask) returns whether something was removed. In order:

1. **Least recently used**: walk the loaded list from the **back**. Skip entries whose flags
   intersect *mask*. The first removable entry is removed: a model with no users; a texture
   dictionary with no users that no queued or reading model or dictionary needs; an animation
   block with no users that no queued or reading model needs; a streamed script with no users.
2. **High above the ground** (camera more than **50 m** above the ground under it): free a ped
   model if at least **5** are loaded; else free a vehicle model if at least **5** are loaded.
3. If no load scene is running: the oldest entity far from the camera (*Distant entities*, any
   screen position); else a ped model if at least 5 are loaded; else a vehicle model if at least
   **8** are loaded, or at least **5** in an interior (current area ≠ 0).
4. The oldest entity far from the camera or off screen (*Distant entities*, on-screen required).
5. A vehicle model under the same condition as in step 3.
6. A ped model if at least 5 are loaded.

**Free a ped model**: none while population streaming is reset or a special population (cheat)
is active; otherwise the first of the 8 ped model slots whose model is loaded, has neither `0x02`
nor `0x04`, and has no users. **[V]**

**Free a vehicle model**: the first model with no users, neither `0x02` nor `0x04`, and loaded,
taken from: the list of vehicles **inappropriate** for the current zone; then the **special**
list (boats) if it holds more than 0 entries (more than 2 when water is near, see
[world-streaming.md](world-streaming.md)); then the **appropriate** list sorted by usage (least
used first). **[V]**

### Distant entities **[V]**

Walk the RW-object list (the entities that have graphics, [world-streaming.md](world-streaming.md))
from its **oldest** end. For each entity not flagged "keep graphics" (the entity flags that also
protect it in the sector sweep):

1. *range* = model draw distance × the camera's LOD distance factor; for a big building (LOD
   entity) also × the **big-building distance factor** of this frame (render pages, phase 5).
2. *d* = 3D distance from the camera to the entity's **immediate LOD parent** if it has one, else
   to the entity (each difference rounded to single precision, the result rounded to single).
3. The entity is **kept** if: no load scene is running, and (on-screen not required or the **root
   of its LOD chain** is on screen), and its area is the current area or 13 (visible everywhere),
   and *d* ≤ *range* + 20 + 30 (i.e. + **50**, extended precision), and *d* ≤ its model's collision
   bounding-sphere radius + the camera's far clip distance (read once per call). NaN counts as
   kept.
4. Otherwise: skip it if its model is not on the loaded list (protected) or has a flag of *mask*;
   skip it if the player exists, is on foot and stands on it. Else its graphics are deleted (even
   if it has none), and if its model now has no users the model is removed and the search ends
   (success). The memory count is not checked here.

### The sector sweep **[V]**

Sweep(*L*) frees memory until memory used < *L*, starting near the camera and **behind** it:

1. Nothing to do if memory used < *L*.
2. Take the camera's sector (cx, cy) (50 m sectors, [world/sectors.md](../world/sectors.md)) and the
   camera's cached **front vector** (x, y) (kept by the camera code, phase 4). If |front x| ≤
   |front y| (or a NaN) the sweep runs along rows (y), else along columns (x). The other axis
   covers c − 10 … c + 10 inclusive, clamped to 0…119.
3. Along the sweep axis, with *c* the camera's cell, *F* = +1 when the camera faces the positive
   direction, else −1:
   - **Pass A** (behind): from *c* − 10*F* towards the camera, stopping before *c* − 2*F*. For each
     cell, its building list, dummy list and the object list of its repeat sector: every entity
     with graphics (once per sweep pass, scan code) whose model is on the loaded list loses its
     graphics unless the player stands on it; when its model has no users the model is removed.
   - **Pass B**: from *c* + 10*F* back to *c* − 2*F* (exclusive), the same but only for entities
     **not visible on screen** (or flagged as hidden by the renderer this frame).
   - **Pass C** (row sweep only): texture dictionaries: walk the loaded list from the back and
     remove every dictionary without `0x20` that has no users (no check for queued users).
   - **Pass D**: the cells of pass B again, as in pass A (any entity).
   Each pass takes a new scan code, **except pass D of the row sweep (original bug)**: it reuses
   pass B's code, so every entity pass B visited is skipped and pass D of the row sweep does
   nothing. The column sweep has no pass C, and its pass D works.
   After every removal that leaves memory used < *L* (signed compare) the sweep ends. Entities
   flagged "keep graphics" or without graphics are skipped in all passes. Loop variables are not
   clamped; only the sector lookup is clamped to 0…119 (repeat sectors use the unclamped values
   mod 16). Passes A and D test "the player stands on it" with no check that a player exists
   **(original behaviour: crashes without a player)**; pass B has no player test.
4. Finally, while memory used ≥ *L*: free one resource with mask 0 (no `0x20` protection); stop
   when nothing can be freed.

### Special models **[V]**

A few model IDs are **slots** that scripts and cutscenes fill with a file by name: special
characters (IDs 290–299), cutscene objects (IDs 300–319) and others (IDs 384–393). Request
special(ID, name, flags):

1. If the slot already holds that name (name hash equal) and has a location: a normal request,
   then flag `0x80`. Done.
2. Otherwise, if the model has users: every ped of that model that is not a player and may be
   deleted is deleted, then every deletable object of that model, until no user is left (the pools
   are walked from the last entry).
3. The slot takes the new name. The previous model with the old name (the last one in ID order)
   is looked up; if it exists and has a loaded texture dictionary, that dictionary is held by one
   extra user while the slot is removed, so it stays in memory; else the slot is just removed.
4. The file is looked up by name in the extra model directory (the models without a definition,
   [img-archive.md](../formats/img-archive.md)); its location becomes the slot's location, with no
   next on disc. The model's texture dictionary becomes the dictionary with the same name if one
   exists, else `generic`.
5. Normal request with the flags, then flag `0x80`.

A special character is released with the mission release operation. If the name is not in the
extra directory, the location is taken from uninitialised memory **[?]** (the lookup's result is
not checked; an implementer should reject such a name).

**Request at a location** **[V]** (used by the clothing system with flags `0x12`): Request(ID) with
an explicit (image slot, start sector, size). If the resource already has a location with the same
size and the same position, it is a normal request. Otherwise it is removed, takes the new
location, and is requested. **(original bug)** The "same position" test compares the stored
position (archive file number × 2²⁴ + sector) with *image slot* × 2²⁴ + sector: it only matches
when the image slot number equals the archive's file number, otherwise the resource is always
removed and read again.

### Resetting the streamer **[D]**

"Remove all streamed models" (new game, load): streamed scripts are reset; every queued request is
removed and the channels flushed; every streamed entity loses its graphics; up to 50 vehicle models
are freed; every loaded model with ID ≥ 1000 and no users is removed and its flags cleared; every
resource with `0x04` gets the mission release; every streamed script is removed; IPL/collision
streaming is re-enabled; the population state is reset; every special model slot (IDs 290–319 and
384–393) is removed and its name cleared.

## Interactions

- [formats/img-archive.md](../formats/img-archive.md): archives, directory, resource IDs, disc chain.
- Loaders: [formats/dff.md](../formats/dff.md), [formats/txd.md](../formats/txd.md),
  [formats/col.md](../formats/col.md), [formats/ipl.md](../formats/ipl.md),
  [formats/path-nodes.md](../formats/path-nodes.md), [formats/ifp.md](../formats/ifp.md),
  [formats/vehicle-recordings.md](../formats/vehicle-recordings.md), [formats/scm.md](../formats/scm.md).
- [core/model-info.md](../core/model-info.md): model users (reference counts), graphics creation
  and destruction.
- [world-streaming.md](world-streaming.md): who requests what, and when the per-frame service runs.
- [core/frame.md](../core/frame.md): where the per-frame streaming update sits in the frame.
- Renderer (phase 5): requests visible models, sets the "visible model missing" flag, owns the
  big-building distance factor.
- Population (phase 3): uses the ped model slots and car model lists filled here.

## Fidelity notes

- **New requests go to the front** of the queue, but the chooser reads in **disc order** from the
  last read position, not in queue order. Queue order only matters for ties and for the
  dependency requests made while walking.
- A batch follows the **disc chain**, so only resources that are next to each other in the same
  archive *and* all requested are read together. The archive's file order therefore changes load
  speed, not results.
- Priority requests block all other reads while any exist; a priority request that can never be
  read (its dependencies are missing) is forgotten when the chooser finds nothing (the priority
  count is reset to 0 while the flags stay on the resources).
- Memory is counted in **file sectors** (size × 2048), not in real bytes.
- Remove keeps the flags; a later Request in state 0 replaces them.
- The vehicle limit is checked when a vehicle model **arrives**, not when it is requested: an
  excess vehicle model is read from disc and thrown away.
- Plain requests (no flag) live for one frame only.
- The `stream.ini` budget is overwritten by 50 MiB.
- Big resources need channel 1 idle and keep channel 1 unused until their second half is done.

## Open questions

- Resource IDs 374–381 marked loaded at start-up: why.
- Flag `0x40`: no setter found.
- The game state flag that blocks animation-block streaming: which systems set it (it is set
  during loading and by scripts).
- The `MODELS\CINFO.BIN` collision/IPL bounds cache (written and read at start-up when enabled;
  not shipped with the game): format and enabling condition are not described here.
