# Object pools and handles

## Purpose

The engine never allocates game objects one by one from the heap. Every kind of frequently created
object (peds, vehicles, buildings, list nodes, AI tasks, …) lives in a **pool**: a fixed array of
slots created once at start-up. A pool hands out free slots and takes them back. Pools fix the
**capacity** of each kind of object, and they give every live object a small integer **handle**
(slot number plus a reuse counter). Scripts and saved games refer to peds, vehicles and objects
only by these handles, so the slot numbers, the counters and the slot search order are part of
the game's observable behaviour.

## Concepts

- **Slot**: one element of a pool's array, big enough for the **largest** class the pool holds
  (the ped pool's slot fits a police ped; the object pool's slot fits a cutscene object).
- **Slot flag byte**: one byte per slot. Bit 7 = **free**. Bits 0–6 = **counter** (a 7-bit
  generation number).
- **Search start** (`firstFree` below): the index where the next allocation starts searching.
- **Handle**: `slot × 256 + flag byte` of a slot in use, a 32-bit signed integer. See *Handles*.
- **Full**: no free slot. Allocation then returns "nothing"; what the caller does about it is
  described per user (see *Behaviour when full*).

## Data

### Pool state

| State | Type | Notes |
|---|---|---|
| Slots | array of *capacity* elements | created once, never resized |
| Flag bytes | array of *capacity* bytes | start as `0x80` (free, counter 0) |
| Capacity | 32-bit integer | |
| Search start | 32-bit integer | starts at **−1** |

### The entity and AI pools **[V]**

The start-up step creates these 17 pools, in this order (the order only matters for start-up
memory layout; it is given for completeness). The capacity is what an implementer must keep.

| # | Pool | Capacity | What it holds |
|---|---|---|---|
| 1 | Single list nodes | 70 000 | Nodes of the singly linked entity lists (buildings in world sectors, and others). |
| 2 | Double list nodes | 3 200 | Nodes of the doubly linked entity lists (dummies in sectors, the moving list, …). |
| 3 | Entry-info nodes | 500 | Links from a vehicle, ped or object to each sector list it is in ([world/sectors.md](../world/sectors.md)). |
| 4 | Peds | 140 | Every ped, including the player's and police peds. |
| 5 | Vehicles | 110 | Every vehicle of every type. |
| 6 | Buildings | 13 500 | Buildings and animated buildings. |
| 7 | Objects | 350 | Dynamic objects, cutscene objects, hand objects, projectiles. |
| 8 | Dummies | 2 550 | Placeholder entities of placed dynamic objects ([entities.md](entities.md)). |
| 9 | Collision models | 10 150 | Collision models loaded from collision files ([formats/col.md](../formats/col.md)). |
| 10 | Tasks | 500 | AI tasks (AI pages, phase 3). |
| 11 | Events | 200 | AI events (AI pages). |
| 12 | Point routes | 64 | Ped routes of up to 8 points. |
| 13 | Patrol routes | 32 | Ped patrol routes. |
| 14 | Node routes | 64 | Ped routes of up to 8 path nodes. |
| 15 | Task allocators | 16 | Group task allocators (ped groups). |
| 16 | Ped intelligence | 140 | One per ped (same capacity as peds). |
| 17 | Ped attractors | 64 | Ped attractor instances (ped pages). |

If allocating a pool's own header fails, that pool is simply missing (no error) **[V]**; an
implementer can treat this as fatal.

### Other pools

Other subsystems use the same pool mechanism with their own capacities. They are owned by their
pages and listed here only so the reader can find them:

| Pool | Capacity | Owner |
|---|---|---|
| Texture dictionary slots | 5 000 | [formats/img-archive.md](../formats/img-archive.md) (resource IDs) |
| Collision file slots | 255 | [formats/col.md](../formats/col.md) |
| IPL file slots | 256 | [formats/ipl.md](../formats/ipl.md) |
| Entrances/exits | 400 **[V]** | entry/exit pages (phase 4) |
| Stunt jumps | 256 **[V]** | game pages (phase 4) |
| Vehicle structures (per-vehicle-model frame data) | 50 **[V]** | vehicle pages (phase 3) |
| Matrices | 900 | not a pool of this kind: see *Matrices* below |
| Entity references | 3 000 | not a pool of this kind: see [entities.md](entities.md) *References* |

## Behaviour

### Allocating a slot **[V]**

1. `wrapped := false`.
2. Repeat:
   1. `firstFree := firstFree + 1`.
   2. If `firstFree = capacity`: `firstFree := 0`; if `wrapped` is already true, **return nothing**
      (the pool is full; `firstFree` stays 0); else `wrapped := true`.
   3. Stop repeating when slot `firstFree` is free.
3. Clear the slot's free bit. Counter := `(counter + 1) mod 128`.
4. Return slot `firstFree`.

The search starts **after** `firstFree`, not at it. Allocation never zeroes the slot: the object's
constructor fills it.

### Freeing a slot **[V]**

1. Set the slot's free bit. The counter is **kept**.
2. If the slot index is below `firstFree`: `firstFree := slot index`.

Consequence: the next allocation searches from `slot index + 1`, so **the slot that was just freed
is not reused by the next allocation**; it is found again only after the search wraps around. An
implementer who uses "lowest free slot" or a free list gets different slot numbers and therefore
different handles.

Example: capacity 4, slots 0–2 in use, `firstFree` = 2. Free slot 1 → `firstFree` = 1. Allocate →
tries 2 (used), 3 (free) → slot 3. Allocate again → tries 0 after the wrap, 1 (free) → slot 1.

### Allocating a given slot (loading a save) **[V]**

Saved peds, vehicles and objects are recreated in the slot of their saved handle:

1. Slot := `handle >> 8` (arithmetic shift). It is not range-checked.
2. Clear the slot's free bit; counter := `handle & 0x7F`.
3. `firstFree :=` the lowest index whose slot is free, searching from 0 (no bound check: with a
   full pool the original reads past the flag array).
4. Return that slot.

If the slot is already in use, it is **overwritten** without a check. The object loader therefore
empties the slot first (see *Emptying an object slot*). The ped, vehicle and object variants are
the same.

### Handles **[V]**

- **Handle of a live object** = `slot index × 256 + flag byte`. A live slot has the free bit clear,
  so the low byte is the counter (0–127) and the handle is non-negative.
- **Object of a handle** (peds, vehicles, objects):
  1. Slot := `handle >> 8` (arithmetic shift).
  2. If the slot's whole flag byte, read as a **signed** byte, equals the low byte of the handle read
     as a signed byte: the object in that slot. Otherwise: nothing.
  Because the free bit is part of the comparison, a handle never matches a free slot. Because the
  counter changes on every reuse, a stale handle does not match the new occupant, unless the slot
  was reused a multiple of 128 times.
- The slot index is **not checked** against the capacity, and a negative handle gives a negative
  slot index. **(original behaviour: reads outside the flag array)** A faithful engine returns
  "nothing" for a handle whose slot index is outside `0 … capacity − 1`; −1 is the usual "no
  object" value of scripts.
- A handle of 0 is valid: slot 0 with counter 0 (only after the slot's counter wrapped).

Handles exist for the ped, vehicle and object pools (scripts, saves). Other pools have the same
encoding internally (the ped intelligence pool uses it when loading).

### Validity tests for entity pointers

Several systems keep raw entity pointers and check them before use. The test depends on the
entity type **[V]**. The slot index is the pointer's distance from the pool start divided by the slot
size, truncated toward zero (so a pointer **inside** a slot counts as that slot).

| Entity type | The pointer is valid when |
|---|---|
| Building | It points into the building pool (index `0 … capacity − 1`) and the slot is in use. |
| Vehicle | Index in range, slot in use, and the vehicle is in the world (it is in at least one sector list) or it is of type 8 (`f_plane`, see [formats/ide.md](../formats/ide.md)). |
| Ped | Index in range and slot in use; then: if the ped is in a vehicle, the result is the vehicle's validity; otherwise the ped must be in the world, unless it is the player's ped. |
| Object | Index in range, slot in use, and (entity flag *bit 8* set, see [entities.md](entities.md), or the object is in the world). |
| Dummy | Index `0 … capacity` (**inclusive**) only; the free bit is **not** tested **(original bug)**. |
| Entity type 6 | Always valid. Type 0, a null pointer, or a type above 6: never. |

### Behaviour when full

- **Objects** **[V]**: the general "create an object" step tries the pool once; if it is full, it
  deletes up to **5** temporary objects (object type 3, see [entities.md](entities.md)) that are not
  visible on screen, searching from the **last** slot down, then asks the water-creature system to
  free up to 5 of its objects, then tries once more. A second failure returns nothing.
- **List nodes** **[V]**: an allocation failure of a double list node while an animated entity is
  being set up is not handled (original behaviour: null write, a crash). Not reached with the
  game's data.
- **References** and **matrices** have their own recovery (see [entities.md](entities.md)).
- Peds, vehicles, buildings, dummies, tasks, events: the caller receives nothing; each caller's
  page states what it does **[?]** (population code avoids it by keeping counts below the limits).

### Emptying an object slot (loading a save) **[V]**

Before an object is recreated in its saved slot:

1. If the slot is free: nothing to do.
2. If the occupant is a temporary object (object type 3): remove it from the world and destroy it.
3. Else, if the occupant is registered in a 32-entry table of another system **[?]** (which system):
   that system releases its record of it (and reports the release with the object's handle), the
   object is removed from the world and destroyed. Done.
4. Otherwise move it: allocate and construct a new object of the same model (normal allocation),
   remove the occupant from the world, copy the occupant's whole slot onto the new object, add the
   new object to the world, detach the occupant's render object (so it is not destroyed twice),
   destroy the occupant, and clear the new object's reference list. **(original behaviour)** The
   new object is not checked: with a full pool the original crashes.

### Matrices **[V]**

A placeable entity stores only position and heading until it needs a full rotation matrix
([entities.md](entities.md)). Full matrices come from a fixed set of **900**, kept on three lists:

- **free**: unused;
- **used**: may be **taken back**; new entries go to the front, so the back is the least recently
  allocated;
- **keep** ("static"): never taken back.

At start-up all 900 are on the free list.

*Get a matrix* (used list): if the free list is empty, the entity at the **back** of the used list
loses its matrix (see below); then the first free matrix moves to the front of the used list.

*Get a static matrix*: if the entity already has a matrix, move it to the front of the keep list.
Otherwise take the first free one onto the keep list; if none is free, take one back from the back
of the used list first. Vehicles, peds and objects get static matrices when they are created; placed
buildings and dummies get them when their placement has a tilt ([formats/ipl.md](../formats/ipl.md)).

*Losing a matrix*: the entity keeps the matrix's position and the heading `atan2(−fx, fy)` of its
forward vector `(fx, fy, fz)`; **pitch and roll are lost**. The matrix goes to the front of the free
list.

**(original behaviour)** If the free list is still empty after taking one back (it cannot be, with
the lists above), the original writes through a null pointer.

## Interactions

- [entities.md](entities.md): every entity class allocates from its pool; entity deletion frees the
  slot after the destructors ran.
- [world/sectors.md](../world/sectors.md), [world/world.md](../world/world.md): list nodes and
  entry-info nodes.
- Scripts (phase 4): ped, vehicle and object handles.
- Saves (phase 4): handles of saved peds, vehicles and objects; *Allocating a given slot*.

## Fidelity notes

- Keep the **capacities** of the ped (140), vehicle (110) and object (350) pools at least as large
  as the original: saved games contain handles whose slot numbers go up to these limits.
- Keep the **slot search order** (start after the search start, wrap once). Scripts that store a
  handle, delete the object and create another can observe whether they got the same slot.
- The counter is 7 bits and wraps: handle reuse after 128 reuses of a slot is original behaviour.
- A freed slot's counter is not reset, and a loaded slot takes the counter from the save.
- Allocation does not clear memory. An implementer must initialise every field in the constructors.
- The dummy validity test accepts any address up to one past the last slot, free or not.

## Open questions

- Which system owns the 32-entry object table in *Emptying an object slot*.
- A byte in each pool header is set around some allocations (object and building creation, the
  entrance/exit pool permanently); no reader of it has been found.
- What each caller does when the ped, vehicle, task or event pool is full.
