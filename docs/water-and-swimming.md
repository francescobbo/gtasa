# Water and swimming — function index

Scope: sea / river / lake water, water level, waves, water surfaces, buoyancy,
boats, swimming / diving / drowning, water cannon, underwater camera / render /
audio, water creatures, and the water-related script and save state.

Not in scope: rain (particles, rain grain, wet roads, lightning) even where it
lives in `World/Weather.cpp`; only the weather values that directly drive water
are listed (wind-driven `gWaterWobble`, water fog density).

This is an index, not a verification run. Addresses and bodies come from `src/`
annotations and `build/functions.tsv`; unit ranges and match counts come from
`units.txt` (2026-12-16). `MATCH` is only written where `units.txt` says so.

Android reference: `../gtasa-android-matching/src/Code/Vehicles/WaterLevel.cpp`
(`CWaterLevel`; DWARF locals). Per `docs/matching-patterns.md`, port its shape
and locals first, then tune the PC build.

The filtered non-matching work list generated from this index is
`docs/water-and-swimming-nonmatching.tsv`. Statuses there are from
fresh `./match --file` runs for the primary units and the 2026-12-16 full run
for the rest.

## Primary units

| Range | Unit | Funcs | State |
|---|---|---|---|
| `0x71fe90-0x7296c0` | `src/World/WaterLevel.cpp` | 55 in Ghidra, 57 real | wip; current `./match --file`: 18/59 MATCH; 40 water non-matches in the TSV; two functions missed by Ghidra: `0x729630`, `0x729690` |
| `0x6f6b60-0x6f8470` | `src/Entity/Vehicle/Buoyancy.cpp` | 18 | wip, 11/18 MATCH |
| `0x6f0fc0-0x6f3e47` | `src/Entity/Vehicle/Boat.cpp` | 41 | wip; `CBoat::ProcessControl` and `ProcessControlInputs` MATCH |
| `0x6b5690-0x6b876a` | `src/Tasks/TaskTypes/TaskSimpleSwim.cpp` | 17 | wip; current `./match --file`: 15/19 MATCH |
| `0x652200-0x65230a` | `src/Tasks/TaskTypes/TaskSimpleDrownInCar.cpp` | 4 | wip; current `./match --file`: 5/5 MATCH |
| `0x656b20-0x65d753` | mixed tasks unit (`TaskComplexUseMobilePhone.cpp` etc.) | 211 | wip; contains `CTaskComplexInWater`, `CTaskSimpleDrown`, `CTaskComplexUseGoggles` |
| `0x67f8f0-0x682ea0` | `src/Tasks/TaskTypes/TaskEmergencyServices.cpp` | 8 + 88 | wip; contains `CTaskComplexUseWaterCannon` |
| `0x50e3e0-0x50e7b0` | `src/Audio/Entities/AEWaterCannonAudioEntity.cpp` | 7 | wip |
| `0x75a140-0x75cb80` | `src/World/Weather.cpp` | 27 | wip; contains `CWaterCannon` |
| part of `0x70ad60-0x71fe90` | `src/Entity/Vehicle/Vehicle.cpp` | 12 water-creature functions (11 in `0x71e5f0-0x71f760` + the dtor `0x71e590`) | wip |

---

## 1. Water surface and water level — `src/World/WaterLevel.cpp`

The unit owns the whole water model: the `water.dat` tables, the 12 × 12 grid of
500-unit blocks used for lookup, the wave field, the water-level queries, the
subdivision renderer and the water fog. It also renders boat wakes (the block
and query helpers are used by buoyancy, camera, scripts, weapons, markers and
peds).

Data model and format:

* `m_aVertices[1021]` at `0xcbef90`, `CWaterVertex` (x, y as shorts,
  `CRenPar` = z, big waves, small waves, flow). Count `m_nNumOfWaterVertices`.
* `m_aQuads[301]` at `0xcbe320`, `CWaterQuad` (4 vertex indices,
  flags). Count `m_nNumOfWaterQuads`.
* `m_aTriangles[6]` at `0xcbeee4`, `CWaterTriangle` (3 vertex indices,
  flags). Count `m_nNumOfWaterTriangles`.
* `m_QuadsAndTrianglesInEachBlock[12*12]` at `0xcbe200`: one entry per 500-unit block,
  `type << 14 | index`, or `0xc000 | offset` for a list in
  `m_QuadsAndTrianglesList[700]`. Count `m_ElementsOnQuadsAndTrianglesList`.
* `gWaterConfiguration` at `0xcbef30`: 0 = `DATA\water.dat`, 1 = `DATA\water1.dat`
  (`ChangeWaterConfiguration`).
* Textures: `gWaterClearTexture` (`waterclear256`), `gSeaBedTexture`
  (`seabd32`), `gWaterWakeTexture` (`waterwake`), rasters at `0xcbef38`,
  `0xcbef40`, `0xcbef48`.

### 1.1 Grid construction, visibility and load-time helpers

| Address | Symbol | Role | Status |
|---|---|---|---|
| `0x71fe90` | `AddToQuadsAndTrianglesList` | add a quad/triangle to a block; start a block list when the block is occupied | written |
| `0x71ff40` | `MarkQuadsAndPolysToBeRendered` | flag 1 the block's quads/triangles whose first vertex is above/below 950 and match the interior flag | written |
| `0x720170` | `AddWaterLevelVertex` | reuse/add a vertex; clamp to ±3000 and flatten the wave params there | written |
| `0x7221e0` | `FillQuadsAndTrianglesList` | put every quad and triangle into the blocks its x/y range touches (after load) | written |
| `0x7223f0` | `AddWaterLevelTriangle` | append a triangle, order the two vertices on the shared y by x, then the third | written |
| `0x7225a0` | `AddWaterLevelQuad` | append a quad, order the lowest-y pair by x, then the other pair (the original has an unchecked `lo[2]`/`hi[2]` write, `// sic`) | written |
| `0x721310` | `BlockHit` | scan callback: mark the block's water and collect edge blocks (max 70) | written |
| `0x721380` | `ScanThroughBlocks` | transform the camera frustum polygon and scan the covered blocks into `0x721310` | written |
| `0x729660` | `GetSurfaceEntry` | plant/surface properties entry for a surface id (< 0xb2), else 0 | written |

### 1.2 Queries and waves

| Address | Symbol | Role | Status |
|---|---|---|---|
| `0x720900` | `TestLineAgainstWater` | segment crossing z = 0: returns the crossing point when a water quad of its block contains it in x/y | draft |
| `0x7202c0` | `TestQuadToGetWaterLevel` | interpolated level, big-wave and small-wave factors in a quad; z tolerance and quad flag 4 | written |
| `0x7205b0` | `TestTriangleToGetWaterLevel` | the same for a water triangle | written |
| `0x7218c0` | `CalculateWavesOnlyForCoordinate` | **wave height at one grid vertex (x, y in half-cell units)**: two sine terms plus a third at 0.5 scale, times the wobble and the block scale tables `MultX[8]` / `MultY[8]` | written |
| `0x722b90` | `AddWaveToResultAtGrid` | one-line wrapper of `0x7218c0` | written |
| `0x722bc0` | `GetWaterLevelNoWaves` | level from the block grid without waves (flat level 0, a = 1, b = 0 outside the grid); `water` query for shadows/markers/camera | written |
| `0x722820` | `AddWaveToResult` | add the wave field on top of the level; optional triangle normal; **MATCH** | MATCH |
| `0x725b30` | `GetWaterLevel` | main public query with waves; the API every subsystem calls | written |
| `0x724f70` | `GetWaterDepth` | water level + vertical ground probe: depth, waterZ, groundZ | written |

### 1.3 Init, shutdown, file select, per-frame state

| Address | Symbol | Role | Status |
|---|---|---|---|
| `0x7254a0` | `WaterLevelInitialise` | clear the tables, parse `water.dat` / `water1.dat`, fill blocks, load the three textures | written |
| `0x720110` | `ShutdownWaterLevel` | destroy the clear / seabed / wake textures | written |
| `0x7275c0` | `ChangeWaterConfiguration` | switch `gWaterConfiguration` and reload the water file when it changes | written |
| `0x89c900` | `??__EgGameAccelerationConstX10_WaterLevel1@@YAXXZ` | static init of `gGameAccelerationConstX10_WaterLevel1 = gGameAccelerationConst_WaterLevel1 * 10` | dyn-init |
| `0x89c990` | `??__EgGameAccelerationConstX10_WaterLevel2@@YAXXZ` | static init of `gGameAccelerationConstX10_WaterLevel2 = gGameAccelerationConst_WaterLevel2 * 10` | dyn-init |
| `0x725bc0` | `PreRenderWater` | per-frame water update: visible blocks, nearest wavy water every 32 frames, flow blend, initial player position | written |
| `0x724300` | `FindNearestWaterAndItsFlow` | nearest wavy quad to the camera: distance, level, flow blend target | written |
| `0x7241e0` | `SetCameraRange` | even-aligned water bounds around the camera (`gWaterRadius`) | written |
| `0x725050` | `SetUpWaterFog` | remember a rendered water rect (max 70), note the player inside it | written |
| `0x721e00` | `RenderWaterFog` | stacked translucent water-fog layers and the screen tint; empties the rect list | written |
| `0x7251b0` | `RememberInitialPlayerPosition` | first-run player position static (called from `PreRenderWater`) | written |
| `0x725200` | `CreateBeachToy` | object factory (models by kind 1..0xb), used by the sunbathe/towel path in `PedPopulation.cpp`; unit resident, not water-specific | draft |
| `0x721d50` | `SyncWater` | reset the wave start time (11-byte function) | written |
| `0x721d60` | `IsLocationOutOfWorldBounds_WS` | point-outside-map test on the 50-unit grid | written |
| `0x7214a0` | `WaterDistanceFade` | 0 past `gWaterRadius`, linear 1→0 between 0.75 and 1 radius | written |
| `0x724f30` | `GetGroundLevel_WS` | outside-map test, else `GetGroundLevel` | written |
| `0x724eb0` | `GetGroundLevel` | vertical line probe at the point; writes ground z and surface bytes | written |
| `0x720e30` | `IsWaterPointOnScreen` | camera-space near/far clip test for a point; no caller in the source | written |

### 1.4 Rendering

| Address | Symbol | Role | Status |
|---|---|---|---|
| `0x720ef0` | `RenderSeaBedSegment` | flat far water block outside the map at z = -70, grey | written |
| `0x7210a0` | `RenderDetailedSeaBedSegment` | detailed near edge block (4 quads per unit) | written |
| `0x721500` | `CalculateWavesForCoordinate` | per-vertex wave lighting: height, diffuse, glare, normal | written |
| `0x722df0` | `RenderHighDetailWaterTriangle_OneLayer` | detailed water triangle grid, one texture layer | draft |
| `0x7234a0` | `RenderFlatWaterTriangle_OneLayer` | one detailed water cell (draft, mode 0/1/2 layer) | draft |
| `0x723e90` | `RenderFlatWaterRectangle_OneLayer` | flat water rectangle | written |
| `0x7237b0` | `RenderHighDetailWaterRectangle_OneLayer` | detailed water rectangle, one layer | written |
| `0x726080` | `RenderFlatWaterRectangle` | flat rectangle (the second flat variant) | written |
| `0x7265a0` | `RenderWaterRectangle` | dispatcher: detailed vs flat rect, clipping | written |
| `0x721ad0` | `SplitWaterRectangleAlongXLine` | clip a water rect at x = at | written |
| `0x7269c0` | `SplitWaterTriangleAlongXLine` | clip a water triangle at x = at | draft |
| `0x726f90` | `SplitWaterRectangleAlongYLine` | clip a water rect at y = at | written |
| `0x725cf0` | `RenderHighDetailWaterRectangle` | detailed water rect | written |
| `0x721cf0` | `RenderAndEmptyRenderBuffer` | flush the temporary vertex/index buffers | written |
| `0x728ae0` | `RenderWater` | main render: edge blocks, scroll/wobble, triangles, quads, outside-grid water, wakes | written |
| `0x7275e0` | `RenderHighDetailWaterTriangle` | visibility test, then leaf or split | draft |
| `0x727860` | `RenderFlatWaterTriangle` | triangle leaf, 3 vertices + 3 indices into the temp buffers | draft |
| `0x727c30` | `RenderWaterTriangle` | clip the triangle against the water bounds, dispatch to split/leaf/subdivide | draft |
| `0x727fb0` | `SplitWaterTriangleAlongYLine` | clip the triangle at the horizontal water bound | draft |
| `0x729630` | `DeadCode_729630` | identity fastcall thunk (`ret ecx`); missing from Ghidra's list | written |
| `0x7247d0` | `RenderWakeSegment` | one boat-wake segment: 4 quads along it, wind wave, alpha curve | written |
| `0x7271a0` | `RenderBoatWakes` | wakes of up to 4 near boats; calls `FillBoatList` (Boat.cpp) to collect them | written |
| `0x729690` | `tUserList::~tUserList` | unit tail, no water content | written |

---

## 2. Buoyancy and floating — `src/Entity/Vehicle/Buoyancy.cpp`

`CBuoyancy` is the shared floating solver, one global object `gBuoyancy` at
`0xcac938`. `tWaterLevel`: above / colliding / completely under.

| Address | Symbol | Role |
|---|---|---|
| `0x6f6b60` | `CBuoyancy::CalcBuoyancyForce` | force and torque at each sampled point of the entity's collision box |
| `0x6f6c60` | `CBuoyancy::FindWaterLevel` | level at the initial z position, offset and in-water state |
| `0x6f6d20` | `CBuoyancy::FindWaterLevelNorm` | the same and the water normal |
| `0x6f6de0` | `CBuoyancy::SimpleSumBuoyancyData` | sum one point's buoyancy by its water state |
| `0x6f6fe0` | `CBuoyancy::PreCalcSetup` | copy the collision box, compute the immersion and centre offsets |
| `0x6f7440` | `CBuoyancy::ProcessBuoyancyBoat` | boat variant (immersion, submersion, force, turn point) |
| `0x6f78a0` | `CBuoyancy::AddSplashParticles` | splash particles and `ReportWaterSplash` |
| `0x6f7eb0` | `CBuoyancy::SimpleCalcBuoyancy` | per-point sample loop |
| `0x6f8240` | `CBuoyancy::ProcessBuoyancy` | general entry: in water / splash / in-water event |

Callers: `CAutomobile::ProcessBuoyancy` `0x6d6d70`, `CPed::ProcessBuoyancy`
`0x5fdc70`, `CObject::ProcessControl` `0x5b9320`, `CTrain::ProcessControl`
`0x708a20`, and `CVehicle::ProcessBoatControl` `0x715e30` (boat variant).
`CBike` has a call at `0x6e4740` inside its control (`CBike::ApplyBuoyancy`).

---

## 3. Boats — `src/Entity/Vehicle/Boat.cpp` and boat physics

| Address | Symbol | Role |
|---|---|---|
| `0x6f0fc0` | `CBoat::~CBoat` | destructor |
| `0x6f11a0` | `CBoat::ProcessOpenDoor` | door animation (empty override) |
| `0x6f11f0` | `CBoat::GetComponentWorldPosition` | world position of a boat node |
| `0x6f1220` | `CBoat::IsComponentPresent` | boat components are present |
| `0x6f1230` | `CBoat::Render` | render |
| `0x6f1a00` | `CBoat::ProcessControlInputs` | player/steering inputs; **MATCH** |
| `0x6f1d60` | `CBoat::DisplayHandlingData` | debug handling display |
| `0x6f1dc0` | `CBoat::AdjustRudderAngle` | rudder angle by input |
| `0x6f1e00` | `CBoat::PruneWakeTrail` | drop old wake points |
| `0x6f1e60` | `Func_6f1e60` | tests whether a point lies in a near boat's wake trail; reports that boat through `param_4` |
| `0x6f1f80` | `Func_6f1f80` | wake hit circle / ramp intensity (draft) |
| `0x6f21c0` | `CVehicle::GetHeightAboveRoad` | height above road (emitted in this unit) |
| `0x6f21f0` | `??_GCBoat@@UAEPAXI@Z` | deleting destructor |
| `0x6f2220` | `CBoat::SetModelIndex` | set model, boat nodes, flags |
| `0x6f2270` | `CBoat::PreRender` | propellers, steering parts, boat_prop effects while in water, splashes |
| `0x6f2860` | `CBoat::ProcessControl` | boat control and status; **MATCH** |
| `0x6f31d0` | `CBoat::Teleport` | teleport and reset |
| `0x6f3290` | `CBoat::BlowUpCar` | destruction |
| `0x6f3640` | `CBoat::AddWakePoint` | append a wake point (position, time, flags) |
| `0x6f3810` | `FillBoatList` | collects the up-to-4 near boats for `RenderBoatWakes` |
| `0x6f3a90` | `CBoat::CBoat` | constructor |

Not boat-specific: `0x6f1060-0x6f1190` are `CVehicle` default overrides emitted
in this unit.

Boat physics outside `Boat.cpp`:

| Address | Symbol | Role |
|---|---|---|
| `0x70c8b0` | `ApplyBoatWaterResistance` (draft) | boat drag / movement resistance |
| `0x715e30` | `CVehicle::ProcessBoatControl` | boat handling: buoyancy, thrust, aq planes, wave audio, flags |
| `0x717310` | `CVehicle::DoBoatSplashes` | `prt_boatsplash` at the boat's nodes while moving |

Boat tasks (all in `include/tasks/TaskComplexClasses.h`; RTTI vtables in
`build/classes.tsv`):

| Class | Key functions |
|---|---|
| `CTaskComplexEnterBoatAsDriver` | ctor `0x65ee00`, dtor `0x65ee70`, `CreateSubTask` `0x65eee0`, `ControlSubTask` `0x65eed0`, `Clone` `0x6614c0`, deleting dtor `0x664e60` |
| `CTaskComplexLeaveBoat` | ctor `0x65f380`, dtor `0x65f3f0`, `CreateSubTask` `0x65f470`, `CreateNextSubTask` `0x65f450`, `ControlSubTask` `0x65f460`, `Clone` `0x661650`, deleting dtor `0x666690`; the first subtask is a `CTaskSimpleCarSetPedOut` (`LeaveCarAndDriveTasks.cpp`) |
| `CTaskComplexGoToBoatSteeringWheel` | ctor `0x66e250`, `GetWheelPosition` `0x66e320`, dtor `0x66e2c0`, `CreateSubTask_672fb0` `0x672fb0`, `Clone` `0x66f890`, deleting dtor `0x672f40` |
| `CTaskComplexGetOnBoatSeat` | ctor `0x66e3c0`, `CreateFirstSubTask` `0x66e4d0`, `MakeAbortable` `0x66e490`, `Clone` `0x66f920`, deleting dtor `0x6730a0` |
| `CTaskComplexKillPedFromBoat` | ctor `0x642790`, `GetTaskType` `0x6427f0`, dtor `0x642800`, `CreateFirstSubTask` `0x6428d0`, `CreateNextSubTask` `0x642860`, `ControlSubTask` `0x642950`, `Clone` `0x643a10`, deleting dtor `0x64aa20` |

Boat data: `CBoat` model type 5; `tBoatHandlingData` (thrust, aq plane,
resistance, wave audio) is read in `CVehicle::ProcessBoatControl`; boat engine
sound constants are in `AEVehicleAudioEntity.cpp` (`gBoatEngine*`,
`gBoatWater*`, `gBoatWaveHit*`).

---

## 4. Swimming, diving, drowning

### 4.1 `CTaskSimpleSwim` — `src/Tasks/TaskTypes/TaskSimpleSwim.cpp`

| Address | Symbol | Role | Status |
|---|---|---|---|
| `0x6b5690` | `CTaskSimpleSwim::CTaskSimpleSwim` | ctor: target position, entity, state, anim group 71 (`ANIM_GROUP_SWIM`) | MATCH |
| `0x6b5750` | `CTaskSimpleSwim::GetTaskType` | 1304 | written |
| `0x6b5760` | `CTaskSimpleSwim::~CTaskSimpleSwim` | dtor, removes the anim block ref | MATCH |
| `0x6b57f0` | `CTaskSimpleSwim::ProcessControlInput` | stick, jump/dive buttons; state 0..5; water levels ahead/behind set the pitch | MATCH |
| `0x6b64c0` | `CTaskSimpleSwim::ProcessControlAI` | places the swim target between the ped and its entity | draft |
| `0x6b6900` | `CTaskSimpleSwim::ProcessSwimAnims` | idle swim blend, weapon fx kill, underwater state 4 | MATCH |
| `0x6b7190` | `CTaskSimpleSwim::ProcessSwimmingResistance` | per-frame stroke vector, water test, climbs | MATCH |
| `0x6b7940` | `CTaskSimpleSwim::ApplyRollAndPitch` | roll/pitch from the swim frame | draft |
| `0x6b7ae0` | `CTaskSimpleSwim::ProcessEffects` | water splashes, ripples, `water_swim` bone effects, climb-out splash | draft |
| `0x6b7a70` | `CTaskSimpleSwim::CreateFxSystem` | `water_ripples` system | written |
| `0x6b7ac0` | `CTaskSimpleSwim::DestroyFxSystem` | stop it | written |
| `0x6b8200` | `CTaskSimpleSwim::Clone` | clone | written |
| `0x6b82a0` | `??_GCTaskSimpleSwim@@UAEPAXI@Z` | deleting dtor | written |
| `0x6b82d0` | `CTaskSimpleSwim::MakeAbortable` | swim-end anim, fx stop, event rules | written |
| `0x6b8390` | `CTaskSimpleSwim::ProcessPed` | per-frame: climb out, end anim, player dive/heading, anims + resistance | MATCH |
| `0x6b8160` | `CTaskSimplePlayerOnFoot::Clone` | **not swim**: neighbour emitted in this unit | — |
| `0x6b8270` | `??_G` of the neighbour (vtable `0x8bbbac`) | **not swim**: `CTaskSimplePlayerOnFoot` deleting dtor, from the disassembly (not annotated in the source) | — |

### 4.2 In-water / drowning / goggles tasks

| Address | Symbol | Role |
|---|---|---|
| `0x6575d0` | `CTaskComplexInWater::CTaskComplexInWater` | ctor |
| `0x6575f0` | `CTaskComplexInWater::GetTaskType` | 268 |
| `0x657610` | `CTaskComplexInWater::CreateNextSubTask` | climb out if the swim task found a climb point |
| `0x657700` | `CTaskComplexInWater::CreateFirstSubTask` | a `CTaskSimpleSwim`, player / group leader / target |
| `0x657910` | `CTaskComplexInWater::ControlSubTask` | pass-through |
| `0x6599a0` | `CTaskComplexInWater::Clone` | clone |
| `0x65ca30` | `??_GCTaskComplexInWater@@UAEPAXI@Z` | deleting dtor |
| `0x652150` | `CTaskSimpleDrown::CTaskSimpleDrown` | ctor (`CTaskSimpleDie(0, 0x8c, 4.0, 0)`) |
| `0x652190` | `CTaskSimpleDrown::GetTaskType` | 213 |
| `0x6521a0` | `CTaskSimpleDrown::~CTaskSimpleDrown` | dtor |
| `0x658430` | `CTaskSimpleDrown::Clone` | clone |
| `0x65a4f0` | `??_GCTaskSimpleDrown@@UAEPAXI@Z` | deleting dtor |
| `0x65cd80` | `CTaskSimpleDrown::ProcessPed` | drown state, death event |
| `0x652200` | `CTaskSimpleDrownInCar::CTaskSimpleDrownInCar` | ctor |
| `0x652220` | `CTaskSimpleDrownInCar::GetTaskType` | 216 |
| `0x652230` | `CTaskSimpleDrownInCar::MakeAbortable` | always false |
| `0x652250` | `CTaskSimpleDrownInCar::ProcessPed` | state 0x36, player stat, vehicle flag, death event |
| `0x6585c0` | `CTaskSimpleDrownInCar::Clone` | clone |
| `0x65a560` | `??_GCTaskSimpleDrownInCar@@UAEPAXI@Z` | deleting dtor |
| `0x6524e0` | `CTaskComplexDie::CreateNextSubTask` | picks `CTaskSimpleDrownInCar` |
| `0x6525d0` | `CTaskComplexDie::CreateFirstSubTask` | picks `CTaskSimpleDrown` |
| `0x6573f0` | `CTaskComplexUseGoggles::CTaskComplexUseGoggles` | ctor |
| `0x657410` | `CTaskComplexUseGoggles::GetTaskType` | 1604 |
| `0x657430` | `CTaskComplexUseGoggles::MakeAbortable` | pass-through |
| `0x657440` | `CTaskComplexUseGoggles::CreateNextSubTask` | `PutOnGoggles` / `TakeOffGoggles` |
| `0x657490` | `CTaskComplexUseGoggles::CreateFirstSubTask` | `GogglesOn` / `GogglesOff` anims |
| `0x657550` | `CTaskComplexUseGoggles::ControlSubTask` | pass-through |
| `0x659950` | `CTaskComplexUseGoggles::Clone` | clone |
| `0x65ca00` | `??_GCTaskComplexUseGoggles@@UAEPAXI@Z` | deleting dtor |

### 4.3 Ped side

| Address | Symbol | Role |
|---|---|---|
| `0x5ff800` | `CPed::PutOnGoggles` | create the goggles object on the head |
| `0x6023d0` | `CPed::TakeOffGoggles` | remove it |
| `0x5fb240` | `CPed::RemoveHeadClump` | destroys the goggles object during cleanup |
| `0x600cb0` | `CPed::SetMoveAnim` | reads `m_nSwimmingMoveState` |
| `0x601700` | `CPed::AddFootstepEffects` | water splash / shallow-water step effects |
| `0x602990` | `CPed::DoPreRender` | `prt_watersplash` from the player's collision spheres in shallow water |
| `0x603ae0` | `CPed::Render` | hides the weapon while swimming |
| `0x605200` | `CPed::ProcessControl` | calls `ProcessBuoyancy`, wetness from water cover, drowning checks |
| `0x5fdc70` | `CPed::ProcessBuoyancy` | buoyancy, entering-water splash, `CEventInWater`, swim stop timer |
| `0x62c1a0` | `CPlayerPed::ProcessControl` | water height and `m_nWaterCoverPerc` (0..100) |
| `0x4c40c0` | `CEventHandler::ComputeInWaterResponse` | creates `CTaskComplexInWater` |
| `0x61f030` | `CPedStuckChecker::TestPedStuck` | reacts to `CEventInWater` acceleration > 1 |
| `0x60dae0` | `IsPedInAir` | swim-aware obstacle routing |
| `0x60edf0` | `IsWanderPathClear` | line probe that rejects water |
| `0x61d410` | `CPedIntelligence::GetTaskSwim` | accessor used everywhere |

Breath / HUD:

| Address | Symbol | Role |
|---|---|---|
| `0x5952f0` | `DrawBreathBar` | breath bar widget (`m_fBreath`) |
| `0x595890` | `DrawVitalStats` | draws breath when swimming / with weapon rules |
| `0x59b2f0` | `DrawPlayerInfo` | health / armour / breath bars |

`m_nSwimmingMoveState` is also set from many non-swim tasks (jump, hold
entity, car exit, etc.); those files are consumers, not water units.

---

## 5. Water cannon

`CWaterCannon`: three records at `0xd0c498` (`gWaterCannons[3]`), 0x3cc bytes
each; the audio entity is embedded at +0x32c. Fire trucks use it.

| Address | Symbol | Role |
|---|---|---|
| `0x75af00` | `CWaterCannon::CWaterCannon` | ctor (inlines the audio entity ctor) |
| `0x75af20` | `CWaterCannon::~CWaterCannon` | dtor |
| `0x75af80` | `CWaterCannon::Init` | reset, init audio, section index table |
| `0x75b030` | `CWaterCannon::Update_NewInput` | add points from the nozzle |
| `0x75b290` | `CWaterCannon::Render` | stream rendering, collision with world → splash + audio |
| `0x75ba00` | `CWaterCannon::PushPeds` | hits peds: `CEventHitByWaterCannon`, push, splash particles |
| `0x75c770` | `CWaterCannon::Update_OncePerFrame` | one record's particle step (no caller) |
| `0x6809f0` | `CTaskComplexUseWaterCannon::CTaskComplexUseWaterCannon` | task ctor |
| `0x680a10` | `CTaskComplexUseWaterCannon::GetTaskType` | 109 |
| `0x680a30` | `CTaskComplexUseWaterCannon::CreateNextSubTask` | task chain |
| `0x680a40` | `CTaskComplexUseWaterCannon::CreateFirstSubTask` | task chain |
| `0x680ab0` | `CTaskComplexUseWaterCannon::UpdateFireTruckControl` | drive/aim the fire truck |
| `0x681d90` | `CTaskComplexUseWaterCannon::ControlSubTask` | control |
| `0x681040` | `CTaskComplexUseWaterCannon::Clone` | clone |
| `0x681d60` | `??_GCTaskComplexUseWaterCannon@@UAEPAXI@Z` | deleting dtor |
| `0x50e3e0` | `CAEWaterCannonAudioEntity::UpdateParameters` | drop finished sounds |
| `0x50e410` | `CAEWaterCannonAudioEntity::ClearSplashInfo` | clear splash state |
| `0x50e450` | `CAEWaterCannonAudioEntity::SetSplashInfo` | splash position / magnitude |
| `0x50e480` | `CAEWaterCannonAudioEntity::UpdateGenericWaterCannonSound` | one sound slot |
| `0x50e570` | `CAEWaterCannonAudioEntity::Initialise` | init owner and state |
| `0x50e5c0` | `CAEWaterCannonAudioEntity::Func_50e5c0` | stop the four sounds |
| `0x50e5f0` | `CAEWaterCannonAudioEntity::Service` | spray and splash sounds |
| `0x75aea0` | `CAEWaterCannonAudioEntity::~CAEWaterCannonAudioEntity` | dtor (emitted in Weather.cpp) |

FX side: `CWaterCannon::Render` uses `gFx.prt_watersplash`; the water-cannon
audio entity's 4 sounds are banks 0x3b / 0x27, table `gWaterCannon_93c5cc[9]`.

---

## 6. Water events

| Address | Symbol | Role |
|---|---|---|
| `0x4b8c80` | `CEventInWater::CEventInWater` | acceleration ctor |
| `0x4b8ca0` | `CEventInWater::GetEventType` | 66 |
| `0x4b8cb0` | `CEventInWater::GetLifeTime` | 0 |
| `0x4b8cc0` | `CEventInWater::GetEventPriority` | 62 |
| `0x4b8cd0` | `CEventInWater::~CEventInWater` | dtor |
| `0x4b8ce0` | `CEventInWater::AffectsPed` | not for a non-player with task type 0x10c; alive only |
| `0x4b8d40` | `CEventInWater::TakesPriorityOver` | priority rules |
| `0x4c05f0` | `CEventInWater::Clone` | clone |
| `0x4bee40` | `??_GCEventInWater@@UAEPAXI@Z` | deleting dtor |
| `0x4b8ba0` | `CEventHitByWaterCannon::CEventHitByWaterCannon` | point + move speed |
| `0x4b8be0` | `CEventHitByWaterCannon::GetEventType` | 64 |
| `0x4b8bf0` | `CEventHitByWaterCannon::GetLifeTime` | 0 |
| `0x4b8c00` | `CEventHitByWaterCannon::GetLocalSoundLevel` | 55 |
| `0x4b8c10` | `CEventHitByWaterCannon::GetEventPriority` | 64 |
| `0x4b8c20` | `CEventHitByWaterCannon::~CEventHitByWaterCannon` | dtor |
| `0x4b8c30` | `CEventHitByWaterCannon::AffectsPed` | alive and not already in task 0xd0 |
| `0x4c05a0` | `CEventHitByWaterCannon::Clone` | clone |
| `0x4bedf0` | `??_GCEventHitByWaterCannon@@UAEPAXI@Z` | deleting dtor |

Both event classes are part of the `0x4b3370-0x4b9905` `Events/CEvent.cpp` unit.

---

## 7. Water interactions outside the primary units

| Address | Function | File | What it does |
|---|---|---|---|
| `0x6d6d70` | `CAutomobile::ProcessBuoyancy` | `Automobile.cpp` | buoyancy, in-water damage/drowning of occupants, bike hit on entry |
| `0x6dfe40` | `CAutomobile::ProcessControl` | `Automobile.cpp` | calls `ProcessBuoyancy` every frame |
| `0x5b9320` | `CObject::ProcessControl` | `Object.cpp` | floats objects with `gBuoyancy` |
| `0x708a20` | `CTrain::ProcessControl` | `Train.cpp` | train buoyancy |
| `0x7181a0` | `CVehicle::AddWaterSplashParticles` | `Vehicle.cpp` | **rain-only** (gated by `gRain`); excluded from the sea/river scope |
| `0x715e30` | `CVehicle::ProcessBoatControl` | `Vehicle.cpp` | boat handling (see §3) |
| `0x717310` | `CVehicle::DoBoatSplashes` | `Vehicle.cpp` | boat splash particles |
| `0x70cf00` | `CVehicle::AddSurfaceParticles` | `Vehicle.cpp` | `wet` (water) wheel surface → `gFx.AddWater` |
| `0x431fb0` | `GenerateOneRandomCar` | `CarGeneration.cpp` | rejects spawn points in water (`GetWaterLevel`) |
| `0x455230` | `CPathFind::DoPathSearch` | `PathFind.cpp` | `water` flag for car path nodes |
| `0x5cea20` | `LoadCarPathNode_5cea20` | `FileLoader.cpp` | car path node with a `water` flag (type 2 = car in water) |
| `0x45baa0` | `CPickup::Update` | `Pickups.cpp` | pickup floats on `GetWaterLevel` |
| `0x751860` | `PlaceMarker` | `MarkerQueue.cpp` | checkpoint type 1 is raised to the water surface |
| `0x7522c0` | `CCheckpoint::Render` | `MarkerQueue.cpp` | checkpoint on water |
| `0x769940` | `AddExplosion` | `WeaponProjectiles.cpp` | type-1 (molotov) explosion over water is suppressed |
| `0x770fe0` | `FireOneInstantHitRound` | `WeaponProjectiles.cpp` | bullet splash on water |
| `0x772d40` | `CWeapon::Func_772d40` | `WeaponProjectiles.cpp` | water splash test around a vehicle |
| `0x772e30` | `CWeapon::FireInstantHit` | `WeaponProjectiles.cpp` | water splash for a shot |
| `0x746960` | `StoreShadowToBeRendered` | `StaticShadows.cpp` | `drawOnWater` flag |
| `0x74a120` | `RenderStoredShadows` | `StaticShadows.cpp` | shadow raised off the water surface |
| `0x4a6200` | `CFx::AddWater` | `CFx.cpp` | vehicle water splash FX (also used by the wet-road spray path) |
| `0x4a7570` | `CFx::TriggerWaterHydrant` | `CFx.cpp` | `water_hydrant` |
| `0x4a7890` | `CFx::TriggerWaterSplash` | `CFx.cpp` | `water_splash_big` |
| `0x4a7920` | `CFx::TriggerBulletSplash` | `CFx.cpp` | `water_splash` |
| `0x4a79b0` | `CFx::TriggerFootSplash` | `CFx.cpp` | `water_splsh_sml` |
| `0x4a4c10` | `CFx::InitStaticSystems` | `CFx.cpp` | creates `prt_boatsplash`, `prt_splash`, `prt_watersplash` |
| `0x4a4df0` | `CFx::ExitStaticSystems` | `CFx.cpp` | destroys them |

Surface predicates (`Collision/SurfaceInfos.cpp`, unit `0x573f40-0x577c00`,
52/52 annotated functions match):

| Address | Function | Role |
|---|---|---|
| `0x576eb0` | `CSurfaceInfos::IsWater` | surface id is water |
| `0x576ed0` | `CSurfaceInfos::IsShallowWater` | shallow water |
| `0x577270` | `CSurfaceInfos::IsAudioWater` | water audio surface |
| `0x577330` | `CSurfaceInfos::LoadSurfaceInfos` | parses `data\surfinfo.dat`, including the `water`, `shallowWater` and `beach` columns |
| `0x577a90` | `CSurfaceInfos::LoadSurfaceAudioInfos` | parses `data\surfaud.dat`, including the water audio flag |

Surface names `WATER_RIVERBED` (38) and `WATER_SHALLOW` (39), plant surfaces
`P_UNDERWATERLUSH/BARREN/CORAL/DEEP` (96..99).

---

## 8. Camera and rendering

Camera (`src/Camera/Camera.cpp`, unit `0x515c40-0x53ae90`):

| Address | Function | Water role |
|---|---|---|
| `0x517f90` | `CameraObscuredByWaterLevel` | camera point under the water level |
| `0x51ee50` | `CCam::Process_WheelCam` | underwater blur colour from `gCurColours.m_fWater` |
| `0x51f890` | `CCam::Process_AttachedCam` | underwater blur, boat camera |
| `0x523a30` | `CCamera::ImproveNearClip` | swim near clip (`CTaskSimpleSwim`, state 4) |
| `0x525070` | `CCam::Process_1stPerson` | underwater blur |
| `0x526710` | `CCam::ProcessPedsDeadBaby` | water level for the dead-ped camera |
| `0x52aac0` | `CCam::Process_Fixed` | under water screen colour / blur |
| `0x52bac0` | `CCamera::TryToStartNewCamMode` | water occlusion and min height above water (heli/seaplane) |
| `0x52dde0` | `CCam::LookBehind` | swim-aware look-behind |
| `0x530790` | `CCam::Process_FollowPed_SA` | swim state changes the follow-cam offset |
| `0x534990` | `CCamera::ProcessObbeCinemaCameraHeli` | water occlusion |
| `0x534b20` | `CCamera::ProcessObbeCinemaCameraPlane` | water occlusion |
| `0x5397c0` | `CCamera::Process` | water depth / `gUnderWaterness` / `gCamWaterDepth` |

Rendering / colour:

| Address | Function | Water role |
|---|---|---|
| `0x743b00` | `RenderPostEffects` | underwater fade, wobble, colour, `gUnderWaterLevel` |
| `0x742c40` | `Wobble_742c40` | underwater screen wobble primitive |
| `0x578e80` | `CalcColoursForPoint` | water colour from time cycle; underwater fog / fog colour |
| `0x577c50` | `CColourSet::CColourSet` | water colour and water fog alpha from the time-cycle tables |
| `0x578010` | `CColourSet::Interpolate` | interpolates `m_fWater` |
| `0x768300` | `Func_768300` | inits the underwater alpha entity list (`gAlphaUnderwaterEntityList`) |
| `0x768040` | `Func_768040` | renders that list back-to-front |
| `0x767620` | `FreeRenderBuffers_54b` | shuts the underwater list down |
| `0x768be0` | `Func_768be0` | clears the underwater list |
| `0x768c10` | `AddToRenderList` | queues entities, including the underwater list |
| `0x768410` | `Func_768410` | inserts into the underwater list |

`World/Weather.cpp` water-render state (not rain): `gWaterWobble` (`0xd0d038`,
set from wind), `gWaterFogFXControl`, `gUnderWaterness` (`0xd0d07c`),
`gCamWaterDepth` (`0xd0d080`), `gCurrentFlags_Camera`.

---

## 9. Audio

| Address | Function | File | Role |
|---|---|---|---|
| `0x513060` | `CAudioEngine::ReportWaterSplash` | `AudioEngine.cpp` | forward to the collision audio entity |
| `0x513090` | `CAudioEngine::ReportWaterSplashAtPosition` | `AudioEngine.cpp` | position splash |
| `0x4e48e0` | `CAECollisionAudioEntity::ReportWaterSplashAtPosition` | `AECollisionAudioEntity.cpp` | splash sound at a point |
| `0x4e5600` | `CAECollisionAudioEntity::ReportWaterSplash` | `AECollisionAudioEntity.cpp` | ped/vehicle water splash |
| `0x4ed480` | `CAEPedAudioEntity::HandleSwimSplash` | `AEPedAudioEntity.cpp` | swim splash event |
| `0x4ed570` | `CAEPedAudioEntity::HandleSwimWake` | `AEPedAudioEntity.cpp` | swim wake event (100 ms throttle) |
| `0x501ec0` | `CAEVehicleAudioEntity::AddAudioEvent` | `AEVehicleAudioEntity.cpp` | boat wave-hit splash event |
| `0x505b20` | `CAEVehicleAudioEntity::UpdateBoatSound` | `AEVehicleAudioEntity.cpp` | boat sound slot |
| `0x505d50` | `CAEVehicleAudioEntity::ProcessBoatMovingOverWater` | `AEVehicleAudioEntity.cpp` | boat moving-over-water loop |
| `0x50bf60` | `CAEVehicleAudioEntity::ProcessBoatEngine` | `AEVehicleAudioEntity.cpp` | boat engine loop / underwater |
| `0x4e7dd0` | `CAEFireAudioEntity::PlayWaterSounds` | `AEFireAudioEntity.cpp` | water/fire hiss |
| `0x50e3e0-0x50e5f0` | `CAEWaterCannonAudioEntity` | `AEWaterCannonAudioEntity.cpp` | see §5 |
| `0x4e2320` | `GetReverbEnvironmentAndDepth` | `AEAudioEnvironment.cpp` | underwater reverb environment 0x16 / depth -12 |
| `0x4e9d60` | `CAEGlobalWeaponAudioEntity::Service` | `AEGlobalWeaponAudioEntity.cpp` | waterfall ambience (3 fixed positions) |
| `0x4f86d0` | `CAEScriptAudioEntity::ProcessMissionAudioEvent` | `AEScriptAudioEntity.cpp` | mission water splash event |

Audio tables: `gBoatEngineSpeedRange` / `gBoatWater*` / `gBoatWaveHit*` in
`AEVehicleAudioEntity.cpp`; `gWaterCannon_93c5cc[9]` in
`AEWaterCannonAudioEntity.cpp`; `gWaterfall*` position/frequency/volume in
`AEGlobalWeaponAudioEntity.cpp`.

---

## 10. Water creatures

`WaterCreatureManager_c` / `WaterCreature_c` (names from gta-reversed), global
`g_waterCreatureMan` at `0xcba5c8`; 128 creatures of 0x34 bytes, pool and used
lists, 7 types at `0x94bbf8`.

| Address | Function | Role |
|---|---|---|
| `0x71e5f0` | `WaterCreatureManager_c::WaterCreatureManager_c` | ctor |
| `0x71e660` | `WaterCreatureManager_c::~WaterCreatureManager_c` | dtor |
| `0x71e6d0` | `WaterCreatureManager_c::Init` | put all 128 on the pool list |
| `0x71e710` | `WaterCreatureManager_c::Exit` | free live creatures |
| `0x71e790` | `WaterCreatureManager_c::GetRandomWaterCreatureId` | 80/90/97 of 100 split |
| `0x71e840` | `WaterCreatureManager_c::TryToFreeUpWaterCreatures` | free when the object pool is full |
| `0x71e8c0` | `WaterCreature_c::Init` | spawn one creature (type, position, leader, speed bounds) |
| `0x71ec60` | `WaterCreatureManager_c::CanAddWaterCreatureAtPos` | deep-water / range / follower rules |
| `0x71ed30` | `WaterCreatureManager_c::TryToExitGroup` | flag group entries for removal |
| `0x71ee20` | `WaterCreature_c::Update` | swim / follow / direction |
| `0x71f760` | `WaterCreatureManager_c::Update` | spawn and update all creatures |
| `0x71e590` | `WaterCreature_c::~WaterCreature_c` | dtor |

The 18-function `0x71e5f0-0x71fc50` group also contains non-creature helpers
(`CPosWithFixedPoint` ctor at `0x71fa50`); only the list above is creature code.
The manager is initialised in `CGame::Init3` `0x5d7830`, updated in
`ProcessGameStep` `0x54bc50`, and its `Exit` is called from the object/pool
teardown (`Core/PtrVec.cpp`, `Core/Hash.cpp`).

---

## 11. Script interface

| Address | Function | Water role |
|---|---|---|
| `0x47bbc0` | `CRunningScript::ProcessCommands2300To2399` | case `0x92e`: water level at (x, y), waves by param 2, -1000 if none |
| `0x47d870` | `CRunningScript::ProcessCommands2400To2499` | cases `0x965` (ped has a swim task), `0x966` (swim state) |
| `0x47f470` | `CRunningScript::ProcessCommands2600To2699` | case `0xa28`: set `CTaskSimpleSwim::field_10` |
| `0x47fef0` | `CRunningScript::ProcessCommands2500To2599` | case `0x9eb`: goggles task / `TakeOffGoggles` |
| `0x477b70` | `CRunningScript::ProcessCommands2000To2099` | case `0x7e1`: set / create a `CTaskSimpleSwim`; case `0x7fa` clears `gWaterFogScript` |
| `0x484790` | `CRunningScript::ProcessCommands600To699` | water-aware destination helper call |
| `0x484e70` | `CRunningScript::ProcessCommands700To799` | shallow-water check for a vehicle |

---

## 12. Save, replay, start-up

| Address | Function | Water role |
|---|---|---|
| `0x5ed5f0` | `CSimpleVariablesSaveStructure::Construct` | stores `m_WaterConfiguration = gWaterConfiguration` |
| `0x5ed920` | `CSimpleVariablesSaveStructure::Extract` | restores `gWaterConfiguration` |
| `0x460b10` | `CPlayerPedData::Func_460b10` | copies `m_nWaterCoverPerc` and `m_fWaterHeight` |
| `0x462de0` | `RecordThisFrame_462de0` | stores `gUnderWaterness` |
| `0x463c50` | `PlayBackThisFrame` | restores `gUnderWaterness` |
| `0x5d75c0` | `CGame::Init2` | calls `WaterLevelInitialise` |
| `0x5d7830` | `CGame::Init3` | calls `g_waterCreatureMan.Init` |
| `0x54bc50` | `ProcessGameStep` | calls `g_waterCreatureMan.Update` |

---

## 13. Other direct consumers of the water level

These only query the water, but they are the places a wrong `GetWaterLevel` or
`GetWaterLevelNoWaves` shows up:

* `Camera/Camera.cpp`: 13 functions (§8).
* `Entity/Vehicle/Automobile.cpp`: `CAutomobile::ProcessBuoyancy` `0x6d6d70`.
* `Entity/Vehicle/Vehicle.cpp`: `ProcessBoatControl` `0x715e30`,
  `DoBoatSplashes` `0x717310`, `AddSurfaceParticles` `0x70cf00` (the
  `wet`/water branch calls `gFx.AddWater`). Rain-only wheel spray
  (`AddWaterSplashParticles` `0x7181a0`, `AddSingleWheelParticles`
  `0x718b30` wet-road branch) is outside this scope.
* `Entity/Vehicle/CarGeneration.cpp` `0x431fb0`; `CarRoadLinks.cpp` only
  declares `GetWaterLevel` in the reconstructed part.
* `Entity/Ped/PedMovement.cpp` `0x5fdc70`; `PedObstacleRouting.cpp`
  `0x60edf0`; `PlayerPedControl.cpp` `0x62c1a0`.
* `Tasks/TaskTypes/TaskSimpleSwim.cpp` `0x6b57f0`, `0x6b6900`, `0x6b7190`;
  `TaskSimpleDead.cpp` (death position over water).
* `World/Pickups.cpp` `0x45baa0`.
* `World/GameLogic.cpp` `0x444250` (`SkipCanBeActivated`) and `0x444410`
  (`CheckRestrictedAreas`) read `GetTaskSwim`.
* `Audio/Entities/AEPoliceScannerAudioEntity.cpp` `0x4f2460` suppresses the
  scanner for a swimming ped.
* `menu/HudMessages.cpp` `0x595890` / `menu/MenuPages.cpp` `0x59b2f0`: breath
  bar and player info.
* `Tasks/TaskTypes/*`: many tasks set `m_nSwimmingMoveState` or check
  `GetTaskSwim` without being water tasks; they are consumers.
* `render/MarkerQueue.cpp` `0x751860`, `0x7522c0`.
* `render/StaticShadows.cpp` `0x74a120`.
* `Weapon/WeaponProjectiles.cpp` `0x769940`, `0x770fe0`, `0x772d40`,
  `0x772e30`.
* `Fx/FxEmitter_c.cpp` (`FxEmitterBP_c::UpdateParticle` `0x4a8a50`:
  particles on the water surface).
* `Scripts/TheScripts.cpp` `0x47bbc0`; `RunningScriptCommands2000.cpp`
  `0x477b70`.
* A complete call-site list:
  `grep -rn 'GetWaterLevel\|GetWaterLevelNoWaves\|GetTaskSwim' src`.

---

## 14. Notes for matching work

* `CalculateWavesOnlyForCoordinate` (`0x7218c0`) is the wave-height core used by `AddWaveToResult`
  (MATCH) and therefore by `GetWaterLevel`. It is currently 29.9%; its callers
  already match in some cases, so a change there should be checked against
  `AddWaveToResult` and the callers.
* `WaterLevel.cpp` is still mostly unverified: the current `./match --file`
  gives 18/59 MATCH, and 40 water functions remain (see the TSV). The grid
  build, the render and the wave/triangle queries are the bulk of the gap.
  `0x720900`, `0x722df0`, `0x725200`, `0x7269c0`, `0x7275e0`, `0x727860`,
  `0x727c30` and `0x727fb0` are explicitly drafts.
* `0x729630` and `0x729690` are missing from Ghidra's `functions.tsv`; any
  count that uses that file is two short.
* `CBoat::ProcessControl` and `ProcessControlInputs` are the only boat matches;
  every other `CBoat` function is still open.
* Buoyancy has 11/18 matches; the open ones are the force/immersion paths that
  feed cars, peds, objects and trains, so a change there has broad reach.
* The four open functions in the swim unit are `ProcessControlAI`,
  `ApplyRollAndPitch`, `ProcessEffects` and `MakeAbortable`.
* The water levels and colours are data-driven: `water.dat` /
  `water1.dat`, `timecyc.dat` water rows, `surfinfo.dat` water flags. A wrong
  table or index shows up as a wrong level in every consumer above, not just in
  the render.
