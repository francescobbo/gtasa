# Entities

## Purpose

An **entity** is anything that exists at a place in the world and is drawn or collided with:
buildings, trees and lamp posts, dynamic objects, vehicles, pedestrians, and the cheap placeholders
of objects that are not active yet. All of them share one base: a position and orientation, a model
ID ([model-info.md](model-info.md)), a type and a status, a set of flags, an area (interior) code,
an optional LOD parent, and a list of registered references. This page describes that shared base,
the type hierarchy, and the life of an entity from creation to deletion. Physics, AI, driving and
rendering of the subtypes are on their own pages.

## Concepts

- **Placeable**: anything with a position and orientation. It starts with a **simple transform**
  (position + heading about the z axis) and gets a full **matrix** only when it needs one (tilt,
  physics). Matrices are a limited resource ([pools.md](pools.md), *Matrices*).
- **Entity**: a placeable with a model, a render object, flags and world membership.
- **Physical entity**: an entity that moves and collides with physics: vehicles, peds, objects. It
  has mass, velocities, forces and a collision record (physics pages, phase 3).
- **Render object**: the RenderWare atomic or clump that draws the entity, cloned from the model
  ([model-info.md](model-info.md), *Creating an instance*).
- **LOD parent**: a low-detail entity drawn instead of this one from far away. A LOD entity counts its
  children ([formats/ipl.md](../formats/ipl.md), *LOD linking*).
- **Reference**: the address of a variable that holds a pointer to this entity, registered with the
  entity so that the variable is cleared when the entity is deleted.
- **In the world**: an entity is in the world when it is in the sector lists
  ([world/world.md](../world/world.md), [world/sectors.md](../world/sectors.md)). Creating an entity
  does not put it there.

## Data

### Type hierarchy **[V]**

Every entity has a **type number** (3 bits):

| Type | Kind | Pool ([pools.md](pools.md)) | Subtypes |
|---|---|---|---|
| 0 | none (base value, never in the world) | – | – |
| 1 | building | buildings | animated building (an `anim` model with an animation) |
| 2 | vehicle | vehicles | automobile; helicopter, plane, monster truck, quad bike and trailer (all built on the automobile); bike; BMX (built on the bike); boat; train |
| 3 | ped | peds | player ped, civilian ped, police ped, emergency ped |
| 4 | object | objects | cutscene object, hand-held object (the weapon model in a ped's hand), projectile |
| 5 | dummy | dummies | dummy object (placeholder of a placed dynamic object); dummy ped (unused, **[?]**) |
| 6 | (accepted by the pointer validity test, no entity found with it **[?]**) | – | – |

Vehicles, peds and objects are **physical** entities. The vehicle subtype is chosen from the model's
vehicle type ([formats/ide.md](../formats/ide.md) `cars`; vehicle pages).

The camera is also a placeable (it has a position and matrix) but not an entity.

### Data of every placeable **[V]**

| Data | Type | Initial value |
|---|---|---|
| Position | 3 floats, metres | (0, 0, 0) |
| Heading | float, radians, about +z | 0 |
| Matrix | 4×3 floats (right, forward, up, position), or none | none |

While the placeable has a matrix, the matrix's position and axes are the truth and the simple
transform is not used. **The position of a placeable** is the matrix position if it has a matrix,
else the simple transform's position.

A simple transform turns a local point `(x, y, z)` into world `(x·cos h − y·sin h + px,
x·sin h + y·cos h + py, z + pz)`; its right axis is `(cos h, sin h, 0)` and forward axis
`(−sin h, cos h, 0)`.

Converting a matrix back to a simple transform (when the matrix is given back) keeps its position and
the heading `atan2(−forward.x, forward.y)`. Setting a matrix on a placeable without one stores only a
simple transform when the matrix's up axis has z exactly 1.0; otherwise a matrix is allocated.

### Data of every entity **[V]**

| Data | Type | Initial value | Notes |
|---|---|---|---|
| Model ID | signed 16-bit | −1 | |
| Render object | atomic, clump, or none | none | |
| Type | 3 bits | 0 (set by the subtype) | see above |
| Status | 5 bits, 0–31 | **4** | see *Status* |
| Flags | 32 bits | `0x08000080` (bits 7 and 27) | see *Flags* |
| Random seed | unsigned 16-bit | `rand()` at construction | per-entity random value used by rendering, animation and AI |
| Area code | byte | 0 | interior number; 13 = every area ([world/world.md](../world/world.md), *Areas and interiors*) |
| IPL slot | byte | 0 | the IPL file the entity was placed by (0 = none or `generic`) ([formats/ipl.md](../formats/ipl.md)) |
| LOD parent | entity or none | none | while an IPL file loads, it holds the parent's instance index (−1 = none) |
| LOD child count | byte | 0 | wraps at 256 |
| LOD children drawn | byte | 0 | used by rendering (render pages) |
| Scan code | unsigned 16-bit | 0 | used by the world queries ([world/sectors.md](../world/sectors.md), *The scan code*) |
| References | list | empty | see *References* |
| Streaming link | – | none | the entity's entry in streaming's list of entities with render objects (streaming pages) |

The constructor calls `rand()` once (the C runtime generator; [random.md](random.md)). Every entity
creation therefore advances the shared random sequence.

### Flags

The 32-bit flag word. Meanings come from how the code uses each bit; a bit used only by one subsystem
is described there. **[V]** where the evidence is in byte-matching code, **[D]** otherwise.

| Bit | Mask | Meaning | Set / cleared by |
|---|---|---|---|
| 0 | `0x00000001` | **Uses collision.** Collision scans and line tests skip entities without it. | Set by building and physical construction. Cleared on big buildings (*LOD*), on placed instances whose collision model is empty ([formats/ipl.md](../formats/ipl.md)), on a dummy whose real object exists. Some code clears it around its own collision tests and restores it. **[V]** |
| 1 | `0x00000002` | **[?]** Set by the ped ground test. | **[D]** |
| 2 | `0x00000004` | **Static**: a physical entity at rest; not on the moving list. | Objects start static. Collisions and explosions clear it ([world/world.md](../world/world.md)). **[V]** |
| 3 | `0x00000008` | Friction was applied in a contact this frame (physics pages). | **[D]** |
| 4 | `0x00000010` | Collision not settled this frame (physics pages; "unsettled" in [world/world.md](../world/world.md)). | **[D]** |
| 5 | `0x00000020` | Collision processing done this frame ("settled"). | **[D]** |
| 6 | `0x00000040` | **Postponed**: the control step was postponed; it runs again in a forced second pass ([world/world.md](../world/world.md)). | **[V]** |
| 7 | `0x00000080` | **Visible**: the entity has a render object and is drawn. Without it no render object is created. | On at construction; cleared for placed glass and models with draw distance < 2 ([formats/ipl.md](../formats/ipl.md)); script commands switch it. **[V]** |
| 8 | `0x00000100` | **Big building / LOD**: stored in the coarse LOD grid ([world/sectors.md](../world/sectors.md)), drawn by the LOD pass. For objects: always passes the pointer validity test ([pools.md](pools.md)). | *LOD* below. **[V]** |
| 9 | `0x00000200` | **Damaged**: the render object is made from the model's damaged atomic. | Object damage; copied between a dummy and its object. **[V]** |
| 10 | `0x00000400` | In use by a ped or a cutscene: streaming keeps its render object. | Holding an object, cutscene objects. **[D]** |
| 11 | `0x00000800` | **Marked for removal**: at its next control step the entity is removed and destroyed (a ped other than the player through the ped population's removal; the player ped is only removed) ([world/world.md](../world/world.md)). | **[V]** |
| 12 | `0x00001000` | Hit a fixed obstacle (building or static entity) this frame (physics pages). | **[D]** |
| 13 | `0x00002000` | Render object busy (being drawn or handed over): streaming must not delete it. | Set and cleared around drawing and around the dummy/object swap. **[V]** |
| 14 | `0x00004000` | **Draw last** (sorted render list). | From model property `0x2`. **[V]** |
| 15 | `0x00008000` | Fading (model alpha below 255) (render pages). | **[D]** |
| 16 | `0x00010000` | **[?]** Excluded from real-time shadows; needed for fires to start on it. | From model property `0x10`; set on big buildings. **[V]** (setting) |
| 17 | `0x00020000` | **Off screen** this frame: animation is updated as off screen; streaming may delete the render object. | Render list and animation update. **[V]** |
| 18 | `0x00040000` | **Frozen, waiting for collision**: treated like static, not added to the moving list. | Script-created entities while their area's collision/IPL is not loaded. **[V]** (effect) |
| 19 | `0x00080000` | **[?]** Set on parts that fly off vehicles; ignored by the map render list. | **[D]** |
| 20 | `0x00100000` | **Underwater** (below sea level): underwater alpha list. | IPL flag `0x400` or bounding box below z = 0 ([formats/ipl.md](../formats/ipl.md)). **[V]** (render use) |
| 21 | `0x00200000` | **Has pre-render effects** (lights, particles of its model's 2D effects). | Set from the model when the model ID is set; vehicles always. **[V]** |
| 22 | `0x00400000` | **[?]** A building with an interior bounding box (read only; no writer found). | – |
| 23 | `0x00800000` | Bone matrices already updated by hand this frame; skip the automatic skinned update. | Cleared at each animation update. **[V]** |
| 24 | `0x01000000` | Has road-sign 2D effects. | From the model's 2D effects. **[V]** |
| 25 | `0x02000000` | LOD entity waiting to be drawn this frame (render pages). | **[D]** |
| 26 | `0x04000000` | **[?]** (read only by the weather shadow loop; no writer found). | – |
| 27 | `0x08000000` | **Backface culling on**. Cleared when the model lacks property `0x40`. | **[V]** |
| 28 | `0x10000000` | **Lit dynamically** (the render object is not a pre-lit building atomic). | Set when the render object is created and is not a building atomic. **[V]** |
| 29 | `0x20000000` | **[?]** From IPL instance flag `0x100`; no reader found. | – |
| 30 | `0x40000000` | Belongs to one of two location groups that rendering can hide by a global switch; vehicles copy it from the building they stand on. From IPL instance flag `0x800`. | **[D]** |
| 31 | `0x80000000` | Never hidden by that switch. From IPL instance flag `0x1000`; trains set it at construction **[V]**. | **[D]** |

Bits 22 and 26 also allow references on buildings (see *References*).

### Status

The 5-bit status says who or what controls the entity. Vehicles use most values; peds and ordinary
objects keep the default 4. **[V]** for the assignments listed, **[D]** for the meanings of values
whose only evidence is how other code tests them (marked).

| Value | Meaning | Set by |
|---|---|---|
| 0 | Controlled by the player. | A player becomes the driver. |
| 1 | Replay playback **[D]**. | Replay code. |
| 2 | **Simple**: follows its path without full physics. | Automobile and bike construction (status 2); cutscene and hand objects. Becomes 3 on a collision **[D]**. |
| 3 | **Physics**: full physics, AI-driven. | A non-player driver gets in (see below); population, car generators, scripts **[D]**. |
| 4 | **Abandoned** (default of every entity): nobody controls it. | Entity construction (other vehicle types keep it); the driver is removed (unconditionally, even from a wrecked vehicle). |
| 5 | **Wrecked**. | Blowing up a vehicle (only when the vehicle can be blown up at that moment). Many checks test "not 5" **[D]**. |
| 6 | Train (track-driven). | Train construction. |
| 7 | Like 3, for vehicles of one AI subtype **[?]** (which). | A non-player driver gets in and the vehicle's subtype value is 6. |
| 8 | Remote-controlled by the player. | Starting a remote-controlled vehicle. |
| 9 | The player's own vehicle while he controls something else (remote control), is arrested or drowns in it. | Same; arrest and drowning code **[D]**. |
| 10 | Being towed. | A tow link: the towed vehicle must have status 2, 3, 4 or 10 (from 2 it is first switched to physics) and no tower yet. |
| 11 | **[?]** (only tested together with 10). | – |
| 12 | Waiting for collision: a status-3 AI vehicle whose collision is not loaded at its position. | Car control: 3 → 12 when the collision is missing, 12 → 3 when it is loaded. |

**A driver gets in**: a player sets 0. A non-player driver leaves a **simple** (2) vehicle simple
unless the driver is a mission ped; otherwise the status becomes 3, or 7 for the AI subtype above.

### Object types **[V]**

Objects have an object type that decides who owns and may delete them:

| Value | Meaning |
|---|---|
| 0 | Not set (an object constructed without a model). |
| 1 | **Map object**: the default of a new object; dynamic objects of the map. Deleted by streaming when out of area. |
| 2 | **Mission object**: created by a script that is not streamed and has no brain. Saved with the game. |
| 3 | **Temporary object**: counted (a global count of temporary objects, decreased on destruction); deleted by clean-ups (also when the object pool is full, [pools.md](pools.md)). |
| 4 | Cutscene object. |
| 5 | Owned by another system (pickup, projectile, hand-held object, chains, object groups) **[D]**. |
| 6 | Mission object of a streamed script or a script brain; treated like 2. |

**Releasing a mission object** (script): type 2 or 6 becomes 3, the temporary count increases, and
its removal time is set to *now* + **20 000 000 ms**.

**Can be deleted** (generic clean-up): yes for types 1, 3, 0 and anything above 6; no for 2, 4, 5, 6.

A new object (from a model) also gets **area code 13** ("every area") until its creator sets
another one, and starts *static*.

## Behaviour

### Creating an entity **[V]**

1. Take a slot from the type's pool ([pools.md](pools.md)). A failed allocation means no entity.
2. Construct, base first: placeable (zero transform, no matrix), entity (initial values above),
   then the subtype. Physical entities take a **static matrix**, set it to identity, and set the
   *uses collision* flag. Buildings set type 1 and *uses collision*; dummies set type 5.
3. **Set the model**: either *set model ID* (model only) or *set model ID and create the render
   object*.

**Set model ID** (no render object):

1. Store the ID.
2. *Has pre-render effects* := a test on the model's 2D effects and special kind **[?]** (the exact
   rule; render pages).
3. If the model has property `0x2`: set *draw last* (never cleared here).
4. If the model lacks property `0x40`: clear *backface culling*.
5. If the model is an atomic model that is not a vehicle upgrade and whose special kind is the
   graffiti-tag kind: the entity is appended to the list of graffiti tags with spray level 0 (no
   capacity check here; tag pages, phase 4).

### Render object **[V]**

**Create the render object** (when the entity is added near the camera, or at once for physical
entities):

1. If not *visible*: nothing.
2. Make an instance of the model ([model-info.md](model-info.md)); with *damaged* set, the damaged
   instance. None (model not loaded): stop.
3. Count buildings with render objects (statistics for streaming).
4. Copy the entity's transform into the render object's frame.
5. Atomic: if the entity is breakable glass, set up the glass; set the atomic's pipeline. Clump of an
   animated model (property `0x100`): objects are put on the world's moving list and made non-static;
   other entities (animated buildings) are put on the global list of animated entities. If the LOD
   parent has an animated clump, this clump's animation starts at the LOD's current time.
6. Add a model reference ([model-info.md](model-info.md), *Reference counting*). Add the entity to
   streaming's list of entities with render objects. Set up its 2D effects (lights, particles,
   escalators, entrances, road signs, …; their pages).
7. If the (first) atomic is not a pre-lit building atomic: set *lit dynamically*.

**Delete the render object**:

1. Destroy the atomic and its frame, or the clump (detaching skin animation first).
2. Remove the model reference and the streaming-list entry; uncount a building.
3. Animated clump models: remove the entity from the animated-entity list (not for objects).
4. Remove its 2D effects and the object groups it owns.

**Take over / give away** a render object (used when a dummy becomes an object and back): the same as
create and delete without making or destroying the render object itself. Taking over also takes
the render object's frame as the entity's matrix when asked to.

**Change the model ID of a living entity**: delete the render object; if the old model's reference
count is now 0, ask streaming to remove the old model; store the new ID (no render object yet).

### LOD **[V]**

- A placed entity names its LOD parent; linking and the "big building" decision are in
  [formats/ipl.md](../formats/ipl.md) (*LOD linking*).
- **Making an entity a big building**: set flags 8 and 16, **clear *uses collision*** (big buildings
  never collide; their detailed children do), and set the model's big-building property (`0x20`).
- When an entity is destroyed, its LOD parent's child counter decreases by 1.
- When a dummy becomes an object, the object takes the dummy's LOD parent and the dummy loses it;
  the reverse when the object becomes a dummy again.

### Dummies and their objects **[V]**

A placed instance of a model with object data becomes a **dummy** ([formats/ipl.md](../formats/ipl.md)).
When the object system activates it (when and why: objects page, phase 3):

1. The dummy is marked *render object busy* while a new **map object** (object type 1) is created from
   it. If the object pool is full ([pools.md](pools.md), *Behaviour when full*) the dummy stays.
2. The object takes the dummy's model, render object (and the frame's matrix; without a render object,
   the dummy's transform), IPL slot, area code and *damaged* flag, and *lit dynamically* if its
   render object is not a building atomic. The dummy gives its render object away.
3. Scripts attached to the model are started for the object (script pages).
4. The dummy loses *uses collision* and *visible*; the object takes the dummy's LOD parent.

Turning the object back into the dummy (object system) **[D]**: the dummy sets *uses collision* and
*visible*, takes over the object's render object (keeping its own transform), and the object gives it
away; if the object's IPL slot has dynamic streaming disabled, the dummy copies the object's
*damaged*, *visible* and *uses collision* flags; the dummy takes back the LOD parent.

### References **[V]**

A system that keeps a pointer to an entity in a variable registers the variable's address with the
entity. When the entity is deleted, every registered variable that still points to it is set to
none.

- There are **3 000** reference records shared by all entities, on one free list.
- **Register** (variable `v`):
  1. A **building** that has neither flag 22 nor flag 26 and no IPL slot does not keep references:
     nothing is registered.
  2. If `v` is already registered with this entity: nothing.
  3. If no record is free: **prune** the references of peds (from the last pool slot down), stopping
     as soon as a record is free; then vehicles; then objects. If none is free after all: the
     registration is silently dropped.
  4. Take a free record, put it at the front of the entity's list, store `v`.
- **Unregister** `v`: remove the first record with `v` from the entity's list and free it.
- **Prune** an entity: free every record whose variable no longer points to this entity.
- **Resolve** (on destruction): set every registered variable that still points to the entity to
  none; free all its records.
- **Prune all**: prune every ped, then every vehicle, then every object (no early stop).

### Lifecycle **[V]**

| Step | What happens |
|---|---|
| Create | *Creating an entity* above. Not in the world, no world update. |
| Add to world | Transform copied to the render object, inserted into the sectors, physical non-static entities put on the moving list ([world/world.md](../world/world.md), *Adding an entity*). |
| Live | Control, collision, shift, pre-render, render: world, physics and render pages. |
| Remove from world | Out of the sectors and the moving list. The entity still exists ([world/world.md](../world/world.md), *Removing an entity*). |
| Delete | Subtype destruction first (physical entities release their own data; their pages). Then the entity part: the LOD parent's child counter −1, *delete the render object*, *resolve* references. Then the placeable part: give back the matrix. Finally the pool slot is freed ([pools.md](pools.md)). |

An entity must be removed from the world before it is deleted; deletion does not remove it from the
sectors. Code that deletes "through the world" does both ([world/world.md](../world/world.md)).

**(original behaviour)** After destruction the placeable's matrix reference points at a fixed
identity matrix instead of none, so code that reads a deleted entity's position finds a valid
matrix. Not relied on by correct code.

## Interactions

- [pools.md](pools.md): slots, handles, matrices, validity tests.
- [model-info.md](model-info.md): models, instances, reference counting.
- [world/world.md](../world/world.md), [world/sectors.md](../world/sectors.md): adding, removing, the
  moving list, areas.
- [formats/ipl.md](../formats/ipl.md): creating placed entities, LOD linking.
- Streaming pages: render-object lists, model removal.
- Physics, vehicle, ped, object, render pages (later phases): the subtype behaviour behind the
  flags.

## Fidelity notes

- Every entity creation calls `rand()` once.
- New entities are *visible* and *backface culled* by default; physical entities and buildings collide
  by default; objects start *static*.
- Big buildings do not collide.
- A dropped reference registration (no free record after pruning) is silent: the variable will not
  be cleared when the entity dies.
- Buildings placed without an IPL slot (and without flags 22/26) never keep references.
- Losing a matrix to another entity flattens pitch and roll ([pools.md](pools.md)).

## Open questions

- Meanings of flags 1, 16, 19, 22, 26, 29; status 7 and 11; entity type 6.
- The exact rule for *has pre-render effects*.
- Whether dummy peds are ever created.
