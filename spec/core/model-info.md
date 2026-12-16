# Model definitions (model info)

## Purpose

A **model definition** describes one kind of thing that can be placed or created in the world: a
lamp post, a building, a weapon, a car, a pedestrian. It holds the data that all instances share:
the model's name, texture dictionary, draw distance, collision model, 2D effects and property
flags, and, once streaming has loaded it, the model's render object (a RenderWare atomic or
clump). An entity ([entities.md](entities.md)) refers to its definition by **model ID**. Creating
an entity's render object clones the definition's loaded object. The definition also counts how
many entities use it, which tells streaming when the model can be unloaded.

The IDE files fill the definitions ([formats/ide.md](../formats/ide.md)). This page describes the
run-time side and does not repeat the file format.

## Concepts

- **Model ID**: index into one table of **20 000** definitions. An empty table entry means "no
  model".
- **Model kind** (the definition's class). Each kind answers a **kind number**:

  | Kind | Number | Render object | Created by |
  |---|---|---|---|
  | Atomic (simple object) | 1 | one atomic | IDE `objs` without flag `0x1000`; the 8 generic models |
  | Damageable atomic | 1 | atomic + damaged atomic | IDE `objs` with flag `0x1000` |
  | Timed atomic | 3 | one atomic | IDE `tobj` |
  | Weapon | 4 | clump | IDE `weap` |
  | Clump (hierarchical) | 5 | clump | IDE `hier` and `anim` |
  | Vehicle | 6 | clump | IDE `cars` |
  | Ped | 7 | clump | IDE `peds` |
  | LOD atomic | 8 | one atomic | nothing **(dead in the original)** |
  | LOD timed atomic | 3 | one atomic | nothing **(dead in the original)** |

  Atomic-based kinds (1, 3, 8) have render model type **1** (atomic); clump-based kinds (4–7) have
  render model type **2** (clump). **[V]**
- **Model store**: each kind's definitions live in a fixed array of that kind. The capacity of the
  store is a hard limit on how many definitions of that kind the IDE files may create (see *Data*).
- **Reference count**: number of current users of the loaded model (mostly entities that have a
  render object made from it).
- **Day/night twin**: a timed model whose name contains `_nt` or `_dy` is linked to the model with
  the other tag ([formats/ide.md](../formats/ide.md), `tobj`).

## Data

### Common data of every definition **[V]**

| Field | Type | Initial value | Meaning |
|---|---|---|---|
| Name key | 32-bit | – | Case-insensitive hash of the model name ([hash.md](hash.md)). The name itself is not kept. |
| Reference count | signed 16-bit | 0 | See *Reference counting*. |
| Texture dictionary slot | signed 16-bit | −1 | Slot in the texture dictionary store, −1 = none. |
| Alpha | byte | not set by the initialisation | Current fade value used by rendering (render pages). |
| 2D effect count | byte | 0 | Effects from the IDE files plus effects inside the loaded model file. |
| First 2D effect | signed 16-bit | −1 | Index of the model's first effect in the shared 2D effect store. |
| Object data index | signed 16-bit | −1 | Record in the object data table (`OBJECT.DAT`, [formats/world-config.md](../formats/world-config.md)); −1 = none. A placed instance of a model with a record becomes a dummy/object, without one a building ([formats/ipl.md](../formats/ipl.md)). |
| Property flags | 16-bit | `0x00C0` | See *Property flags*. |
| Collision model | reference | none | The model's collision ([formats/col.md](../formats/col.md)). |
| Draw distance | float, metres | 2000.0 | Multiplied at run time by the draw-distance factor (render pages). |
| Render object | reference | none | The loaded atomic or clump; set by streaming. |

### Extra data per kind

| Kind | Extra data |
|---|---|
| Damageable atomic | The damaged atomic (none until loaded). **[V]** |
| Timed atomic | On hour, off hour (bytes), twin model ID (−1 = none). **[V]** |
| LOD atomic | Two child counters **(dead in the original)**. |
| Clump, weapon, vehicle, ped | Animation file: its name while the IDE files load, then the animation block index (−1 = none). **[V]** |
| Weapon | The weapon type the model belongs to **[D]** (weapon pages). |
| Ped | Ped type, stats type, animation group, cars-can-drive mask, ped flags, radio stations, race class, audio voice type and range, the next voice, a hit collision model built from the skinned clump ([formats/ide.md](../formats/ide.md) `peds`; ped pages). **[D]** |
| Vehicle | Vehicle type, handling index, game name, class, frequency, wheels, colours, paint-job dictionaries, upgrades, per-model frame data ([formats/ide.md](../formats/ide.md) `cars`; vehicle pages). |

### Store capacities **[V]**

| Store | Capacity | Used by the game's files **[O]** |
|---|---|---|
| Atomic | 14 000 | 13 976 + 8 generic |
| Damageable atomic | 70 | 69 |
| Timed atomic | 169 | 160 |
| Weapon | 51 | 50 |
| Clump (`hier` + `anim`) | 92 | 89 |
| Vehicle | 212 | 212 (full) |
| Ped | 278 | 276 |
| LOD atomic, LOD timed atomic | 1 each | 0 |

Adding a definition **does not check** the capacity. **(original behaviour: overflows the store)**
An implementer should refuse definitions beyond these limits, or raise them; refusing keeps the
original's behaviour for every file that does not overflow. Counts from
`docs/spec-provenance/scripts/entities/ide_ranges.py`.

### Property flags **[V]** (bits) / **[D]** (meanings)

The 16-bit property word. The IDE conversion that sets most bits is in
[formats/ide.md](../formats/ide.md) (*Flags*); this table adds the bits set at run time.

| Bit | Set by | Meaning |
|---|---|---|
| `0x0001` | Loading an atomic model's render object sets it **[V]**; for other kinds see [formats/ide.md](../formats/ide.md) | **[?]** For atomics it is "has been loaded at least once". |
| `0x0002` | IDE (draw last) | Instances get the entity flag "draw last" ([entities.md](entities.md)). |
| `0x0004`, `0x0008` | IDE | Additive blending, no depth write (render pages). |
| `0x0010` | IDE | Placed buildings get entity flag bit 16 ([formats/ipl.md](../formats/ipl.md)). |
| `0x0020` | Marking an entity as a big building / LOD | "Big-building model" ([formats/ipl.md](../formats/ipl.md), *LOD linking*). |
| `0x0040` | Initial value; IDE clears it for `0x200000` | Backface culling. Entities of a model without it get entity bit 27 cleared. |
| `0x0080` | Initial value; *Collision* | The definition **owns** its collision model (deleting the definition's collision frees it). |
| `0x0100` | IDE (`anim` with an animation file) | Clump models: the clump is animated (an animation is started on every instance; instances are put on the world's moving list). Simple models: see IDE. |
| `0x0200` | Set at run time for some clumps **[?]** (which) | Skinned clump: each atomic keeps its own frame's animation hierarchy instead of one shared hierarchy. |
| `0x0400` | IDE | See IDE. |
| `0x0800`–`0x7800` | IDE (4-bit model kind for simple models) | Bits 11–14 hold the special kind (glass, vegetation, tag, …). For **clump** models bit `0x0800` means "the collision is deleted together with the render object" (*Unloading*). |
| `0x8000` | Vehicle upgrade setup | The model is a vehicle upgrade part; bits 10–14 then hold the part slot (vehicle pages). |

### Model ID ranges **[O]**

From the game's IDE files (`DEFAULT.DAT` and `GTA.DAT` lists), 14 832 distinct IDs, highest 18 630,
no ID defined twice:

| IDs | Use |
|---|---|
| 0 | The player (`peds`, model file name `null`: the player's clump is built by the clothes system). |
| 1 | Cutscene player (`hier`, `csplay`). |
| 7 … 288 (with gaps) | Ordinary peds. |
| 290 … 299 | Special characters `special01` … `special10`: scripts and cutscenes load a named model into them (streaming pages). |
| 300 … 319 | Cutscene objects `cutobj01` … `cutobj20` (`hier`), filled by name the same way. |
| 320 | One simple object (`airtrain_vlo`). |
| 321 … 373 (with gaps) | Weapons (`weap`). |
| 374 … 381 | **Generic models**: 8 simple models created by the engine, not by a file (see *Initialisation*). **[V]** |
| 384 … 393 | Clothes models (`hier`, all named `clothes01` in the file). |
| 394 … 397 | Hand models (`hier`). |
| 400 … 611 | Vehicles (`cars`, all 212 IDs used). The engine searches vehicle models by name in **400 … 630** **[V]**. |
| 615 … 18 630 | Map objects (`objs`, `tobj`, `anim`) with gaps. |

## Behaviour

### Initialisation **[V]**

At start-up, before the IDE files are read:

1. All 20 000 table entries become empty; every store becomes empty; the shared 2D effect store
   becomes empty.
2. Eight **generic** atomic models are created with IDs **374 … 381** (they take the first 8
   atomic-store elements). Each gets: the common initial values, collision = the engine's i-th
   built-in collision model (8 fixed collision models, **not owned**), texture dictionary `generic`
   (found or created), draw distance **80.0**.

### Creating a definition **[V]**

Adding a definition of a kind takes the next element of that kind's store, initialises it with the
common initial values (plus: damaged atomic none; timed twin −1; clump animation file −1) and puts
it at the model ID in the table. An entry already at that ID is replaced in the table; its store
element stays used. The IDE parser then fills the fields ([formats/ide.md](../formats/ide.md)).

### Finding a definition by name **[V]**

- **By name**: hash the name ([hash.md](hash.md)). Search IDs upwards from the ID found by the
  previous search to 19 999, then downwards from that ID to 0. The first non-empty entry with the
  same key wins; it becomes the start of the next search. "Not found" leaves the start unchanged.
  Because of the moving start, **which** of two models with the same name is found depends on the
  previous search; the game's files have no duplicate names that matter **[?]** (not counted).
- **Model ID by name**: the same; not found gives ID **0**.
- **By name within an ID range**: search the range upwards; first match wins.

### Collision **[V]**

Setting a definition's collision model with "owned" or "not owned":

1. Store the collision model.
2. Not owned: clear `0x0080`. Done.
3. Owned: set `0x0080`. If the model is a timed model with a twin, the twin gets the same
   collision model **not owned** (its `0x0080` cleared). The twin's table entry is not checked.

Deleting a definition's collision frees the collision model only when it is owned; the reference
is cleared in both cases.

### Loading the render object (streaming) **[V]**

When streaming has read a model file, it gives the definition its render object
([formats/dff.md](../formats/dff.md); streaming pages):

- **Atomic kinds**: the 2D effect count drops by the count of the previous atomic's effects (if
  any) and grows by the count of the new atomic's geometry effects. The texture dictionary gets a
  reference; the animation block too, if the model has one. The atomic gets the building pipeline
  or the material-effects pipeline. A model whose special kind is a graffiti tag gets its tag set
  up. Property bit `0x0001` is set.
- **Damageable atomic**: the damaged atomic is kept separately and gets the same pipeline choice.
- **Clump kinds**: the same 2D effect accounting with the clump's **first** atomic (a byte-sized
  count), the clump is tagged with its definition, texture dictionary and animation block get a
  reference, every atomic gets its pipeline. If the first atomic is **skinned**:
  - with property `0x0200`: every atomic gets the animation hierarchy of its own frame;
  - without: the first atomic's bounding-sphere radius is multiplied by **1.2000000476837158**
    (the single-precision 1.2 widened to double; the product is stored as single precision), the
    clump's hierarchy is given to the **first atomic only** (the walk over the atomics stops after
    the first one), the 4 bone weights of every vertex are divided by their sum (single
    precision; no check for a zero sum), and the hierarchy's flags are set to "update local
    matrices + update modelling matrices" (RenderWare HAnim flags `0x3000`).

### Creating an instance **[V]**

Creating an instance makes a new render object for one entity:

- **Atomic kinds**: none if the model is not loaded. Otherwise clone the atomic, give it a new
  frame (with the given matrix, when one is given). The reference count goes up and down around
  the clone (no net change).
- **Damageable atomic** while the "create damaged" switch is on (an entity whose *damaged* flag is
  set, [entities.md](entities.md)): clone the **damaged** atomic instead; none if it is not loaded
  (no reference counting on this path).
- **Clump kinds**: none if not loaded. Clone the clump. If its first atomic is skinned and the model
  lacks `0x0200`: the clone's hierarchy is given to its first atomic, an animation is created for
  the hierarchy and made current, hierarchy flags `0x3000`. If property `0x0100` (animated clump):
  initialise the clump's animation data, look up the animation **named like the model** (by key) in
  the model's animation block, and if found start it (blend flags 2, blend delta 1.0). The block
  index is not checked for −1. With a matrix, the clone's frame gets the matrix.

Weapons, vehicles and peds have their own instance steps on top of this (their pages).

The entity then counts as a user: see *Reference counting*.

### Reference counting **[V]**

- **Add a reference**: reference count +1, and the model's texture dictionary gets a reference.
- **Remove a reference**: −1 for both.
- An entity adds a reference when it gets a render object (made or taken over) and removes it when
  it deletes or gives away its render object ([entities.md](entities.md), *Render object*).
- Streaming may unload a model only while its reference count is **0**; when an entity changes
  its model ID, the old model is removed at once if its count is 0 (streaming pages). Population
  code also reads the count to judge how much a model is in use (ped pages).
- The count is signed 16-bit; it is not clamped.

### Unloading the render object **[V]**

- **Atomic kinds**: the 2D effect count drops by the atomic's effects; the atomic, then its frame,
  are destroyed; texture dictionary and animation block references are removed. The damageable
  kind first destroys its damaged atomic and frame.
- **Clump kinds**: the same with the clump's first atomic; then, if bit `0x0800` is set, the
  collision model is deleted (only if owned).
- **Shutdown of a definition**: unload the render object, delete the collision (if owned), set
  `0x0080`, and reset 2D effects (−1, 0), object data index (−1) and texture dictionary (−1).

### 2D effects of a model **[V]**

A model's 2D effects are the IDE effects (in the shared store) followed by the effects inside its
loaded geometry (the DFF 2D effect plugin, [formats/dff.md](../formats/dff.md)).

- **Adding an IDE effect**: if the model has no first effect yet, the effect's store index becomes
  the first and the count becomes 1; otherwise the count grows by 1. The engine **assumes** the
  model's IDE effects are consecutive in the store. **(original behaviour)** If the `2dfx` lines of
  two models are interleaved, the first model's effects include the other model's. Keep the
  store order of the files.
- **Effect number i**: n := count minus the geometry's effect count (when the model is loaded and
  the geometry has effects). If i < n (signed): store effect *first + i*; else geometry effect
  *i − n*. **(original behaviour)** For a model that is not loaded and i ≥ n the original reads an
  unrelated address; callers only ask for i < count.

## Interactions

- [formats/ide.md](../formats/ide.md): fills the definitions.
- [formats/img-archive.md](../formats/img-archive.md): matches `.dff` entries to definitions by
  name; models without a definition.
- [formats/col.md](../formats/col.md): collision models given to definitions.
- [entities.md](entities.md): entities create render objects from their definition and count as
  references.
- [formats/ipl.md](../formats/ipl.md): which entity class a placed instance becomes; big-building
  models.
- Streaming pages (`streaming/`): load and unload render objects, the reference-count rule,
  special models.
- [hash.md](hash.md): the name key.

## Fidelity notes

- Store capacities are fixed and unchecked; the vehicle store is exactly full with the game's data.
- The "find by name" start position moves with every successful search.
- A skinned clump without `0x0200` gets the shared hierarchy on its **first** atomic only. With the
  game's models (one skinned atomic per clump **[?]** not counted) this is the same as "all".
- The 1.2 radius factor is `1.2000000476837158`, not 1.2.
- Creating a damaged instance does not touch the reference count, but the entity still adds its own
  reference.
- IDE 2D effects of one model must be consecutive.

## Open questions

- Which clumps get property `0x0200`, and the meaning of `0x0001` for clumps.
- Whether two models in the game's files share a name key (affects *Finding a definition by name*).
- The run-time meaning of the weapon model's weapon type field.
