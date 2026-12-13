# Non-matching functions under 100 bytes

Generated 2026-12-13 from `./match` (full tree: 10,754/14,823). Sorted by size.

All 517 rows of the [original queue](small-nonmatching.tsv) have been reviewed in order. The first pass ended with 192 matches, 229 retries and 96 skips.

The retry round covered all 229 retries and added 28 matches. The queue now has **220 matches, 201 retries and 96 skips**. The full build reached 11,009/14,824 with no previously matched function lost.
The relocation checker left both allocation calls in CColPool (0x41bd30) unresolved. Both target 0x852ef2 in the original, the address mapped to `operator new[]` in `tools/exe/build.py`.

The third round (2026-12-13, eight file-disjoint agents plus an integration pass) covered the 201 retries and matched 186 of them. It also matched 28 other functions in the same files, 10 of them rows marked `skipped`. The queue now has **15 retries and 86 skips**. The full build reached 11,223/14,825 with no previously matched function lost, 0 relocation mismatches and 0 dangerous declarations. The table below lists only the rows that still do not match, with scores from that build.
What worked most often: the Android source shape (inline getters and timer helpers, member-initialiser order), by-value `CVector` returns, `bool` return types, narrow loop counters, `volatile` or file-`static` globals, and reading the original past the listed size (several functions were 2 to 20 times longer than listed). See "Small-function retry round 3" in [matching-patterns.md](matching-patterns.md).

The [remaining functions](small-nonmatching-skipped.tsv) use the same row numbers and addresses, with updated names, reasons and byte scores from the full build. The scores are rounded. Only an explicit `MATCH` removes a row.
`retry` marks a function that still needs a byte match. `skipped` marks likely unused code, compiler-generated code, or a disassembly artifact.
The reference scan checks direct calls, jumps and stored addresses. It can miss indirect uses, so a missing reference alone does not prove a function is dead.

`android` = same `Class::Method` found in ../gtasa-android-matching (file:line), blank if none.

| # | addr | size | score | function | source file | android |
|---|---|---|---|---|---|---|
| 1 | `0x520044` | 2 | 50.0% | `__break` | `src/Camera/Camera.cpp` |  |
| 3 | `0x6a35a0` | 8 | 0.0% | `CValueHolder::Func_6a35a0` | `src/Core/ValueHolder.cpp` |  |
| 14 | `0x4d2e20` | 23 | 34.8% | `AppendMaterial_4d2e20` | `src/Models/VehicleModelInfo.cpp` |  |
| 22 | `0x76d5f0` | 26 | 15.4% | `CWeaponInfo::Func_76d5f0` | `src/Weapon/WeaponProjectiles.cpp` |  |
| 43 | `0x778dd0` | 30 | 43.3% | `CRecord16Table::Clear_778dd0` | `src/platform/MemoryMgr.cpp` |  |
| 50 | `0x4d9a00` | 33 | 39.4% | `CAnimBlendHierarchy::GetSequenceBlock_4d9a00` | `src/Animation/AnimBlendHierarchy.cpp` |  |
| 81 | `0x5f6800` | 37 | 40.5% | `Func_5f6800` | `src/render/CustomPipelines.cpp` |  |
| 85 | `0x421d10` | 39 | 7.0% | `CPlaceable::SetPosn` | `src/Path/PathFindHelpers.cpp` |  |
| 99 | `0x4758e0` | 42 | 81.8% | `CCameraFieldAccessors::Func_4758e0` | `src/Scripts/ScriptFieldAccessors.cpp` |  |
| 110 | `0x62f520` | 43 | 90.2% | `Func_62f520` | `src/Entity/Ped/PedPopulation.cpp` |  |
| 117 | `0x61aad0` | 44 | 36.4% | `CIdMatchSet::Func_61aad0` | `src/Entity/Ped/PedIK.cpp` |  |
| 118 | `0x61ac90` | 44 | 13.6% | `CGroupDecisionParams::Func_61ac90` | `src/Entity/Ped/PedIK.cpp` |  |
| 119 | `0x62e6e0` | 44 | 14.7% | `CBitFlagSetters::Func_62e6e0` | `src/Entity/Ped/PedPopulation.cpp` |  |
| 125 | `0x5d4430` | 45 | 71.1% | `CAECutsceneTrackManager::Initialise` | `src/Audio/AudioInitialise.cpp` | Audio/AudioEngineInit_overlay.cpp:234 |
| 129 | `0x7619c0` | 45 | 15.6% | `Func_7619c0` | `src/RenderWare/RwHelpers.cpp` |  |
| 133 | `0x5cb360` | 46 | 50.0% | `Func_5cb360` | `src/Scripts/Cutscene.cpp` |  |
| 137 | `0x4db9f0` | 47 | 5.1% | `CAnimBlendAssociation::UpdateTimeStep` | `src/Animation/AnimBlendAggregate.cpp` | Animation/AnimBlendUpdate.cpp:13 |
| 138 | `0x57cb60` | 47 | 95.7% | `Func_57cb60` | `src/World/World.cpp` |  |
| 145 | `0x7789f0` | 47 | 89.4% | `Func_7789f0` | `src/platform/MemoryMgr.cpp` |  |
| 160 | `0x758730` | 48 | 37.5% | `Func_758730` | `src/render/Sprite2d.cpp` |  |
| 165 | `0x5d1400` | 49 | 71.4% | `SetTxdSlotWord6_5d1400` | `src/streaming/FileLoader.cpp` |  |
| 176 | `0x680ab0` | 51 | 62.7% | `CTaskComplexUseWaterCannon::Func_680ab0` | `src/Tasks/TaskTypes/TaskEmergencyServices.cpp` |  |
| 182 | `0x6ae5d0` | 52 | 80.8% | `CTaskComplexPartner::Func_6ae5d0` | `src/Tasks/TaskTypes/TaskComplexPartner.cpp` |  |
| 185 | `0x55fc60` | 53 | 17.0% | `CSimpleTransform::Func_55fc60` | `src/Entity/Physical.cpp` |  |
| 191 | `0x735d40` | 53 | 7.8% | `Func_735d40` | `src/render/Font.cpp` |  |
| 198 | `0x73b110` | 55 | 36.4% | `Func_73b110` | `src/Breakable/Glass.cpp` |  |
| 200 | `0x46a650` | 56 | 55.4% | `IsCarUpsideDownByHandle_46a650` | `src/Entity/Vehicle/StuckCarCheck.cpp` |  |
| 203 | `0x4d2130` | 56 | 96.4% | `Func_4d2130` | `src/Models/VehicleModelInfo.cpp` |  |
| 207 | `0x685fd0` | 56 | 81.4% | `CPhysical::Func_685fd0` | `src/Entity/PhysicalApplyTurnForce.cpp` |  |
| 210 | `0x606bd0` | 57 | 15.8% | `CPedAttractor::Func_606bd0` | `src/Entity/Ped/PedAttractor.cpp` |  |
| 215 | `0x5f4530` | 58 | 68.1% | `Func_5f4530` | `src/render/CustomPipelines.cpp` |  |
| 216 | `0x6a4600` | 58 | 55.2% | `CTaskSimpleLand::~CTaskSimpleLand` | `src/Tasks/TaskTypes/TaskSimpleLand.cpp` |  |
| 219 | `0x567c30` | 59 | 81.4% | `CPtrNode::Func_567c30` | `src/Core/Pools.cpp` |  |
| 225 | `0x638680` | 60 | 23.3% | `Func_638680` | `src/Entity/Ped/PedSlots.cpp` |  |
| 226 | `0x7619f0` | 60 | 25.0% | `Func_7619f0` | `src/RenderWare/RwHelpers.cpp` |  |
| 228 | `0x541f10` | 61 | 82.0% | `IsValidPoolDummy_541f10` | `src/Entity/Dummy/Dummy.cpp` |  |
| 232 | `0x4b8fa0` | 62 | 87.1% | `CEvent::Func_4b8fa0` | `src/Events/CEvent.cpp` |  |
| 235 | `0x57cb90` | 62 | 80.6% | `Func_57cb90` | `src/World/World.cpp` |  |
| 242 | `0x724f30` | 63 | 30.2% | `Func_724f30` | `src/World/WaterLevel.cpp` |  |
| 243 | `0x4106c0` | 64 | 39.1% | `CCompressedVector::Uncompress` | `src/Collision/CollisionTests.cpp` |  |
| 245 | `0x54ec70` | 64 | 4.7% | `?$CLinkList::RemoveAll` | `src/streaming/LoadingScreen.cpp` |  |
| 248 | `0x7685a0` | 64 | 4.7% | `?$CLinkList::RemoveAll` | `src/render/VisibilityPlugins.cpp` |  |
| 249 | `0x778bd0` | 64 | 71.9% | `Func_778bd0` | `src/platform/MemoryMgr.cpp` |  |
| 254 | `0x605b20` | 65 | 33.8% | `CPedAttractor::ComputeDeltaPos` | `src/Entity/Ped/PedAttractorQueues.cpp` | Peds/PedAttractor.cpp:327 |
| 255 | `0x605b70` | 65 | 33.8% | `CPedAttractor::ComputeDeltaHeading` | `src/Entity/Ped/PedAttractorQueues.cpp` | Peds/PedAttractor.cpp:332 |
| 263 | `0x541d20` | 66 | 80.3% | `CRecordBuffer::SaveToFile` | `src/streaming/Directory.cpp` |  |
| 264 | `0x54c6f0` | 66 | 13.6% | `CPtrVec::Func_54c6f0` | `src/Core/PtrVec.cpp` |  |
| 266 | `0x5f29a0` | 66 | 78.8% | `Func_5f29a0` | `src/render/CustomPipelines.cpp` |  |
| 267 | `0x5f3620` | 66 | 78.8% | `Func_5f3620` | `src/render/CustomPipelines.cpp` |  |
| 269 | `0x683a40` | 66 | 21.2% | `CTaskComplexSmartFleePoint::ComputeFleeDir` | `src/Tasks/TaskTypes/TaskComplexFlee.cpp` | Task/TaskFlee.cpp:325 |
| 270 | `0x71df20` | 66 | 27.3% | `CVehicle::Func_71df20` | `src/Entity/Vehicle/Vehicle.cpp` |  |
| 271 | `0x7214a0` | 66 | 25.8% | `Func_7214a0` | `src/World/WaterLevel.cpp` |  |
| 272 | `0x454f70` | 67 | 10.4% | `CPathFind::ReturnInteriorNodeIndex` | `src/Path/PathFind.cpp` | Control/pathfind.cpp:2872 |
| 274 | `0x5868c0` | 67 | 46.3% | `Func_5868c0` | `src/World/TheZones.cpp` |  |
| 275 | `0x6363c0` | 67 | 68.7% | `IKChain_c::Func_6363c0` | `src/Ragdoll/IkMgr.cpp` |  |
| 277 | `0x651d00` | 67 | 50.7% | `CTaskSimpleDie::~CTaskSimpleDie` | `src/Tasks/TaskTypes/TaskSimpleDie.cpp` |  |
| 285 | `0x765f30` | 68 | 88.2% | `FindTxdSlotByHash_765f30` | `src/streaming/TxdStore.cpp` |  |
| 286 | `0x547560` | 69 | 49.3% | `LoadCollisionBounds_547560` | `src/Models/ModelFileLoad.cpp` |  |
| 289 | `0x61ef00` | 69 | 21.7% | `CDecisionMaker::Func_61ef00` | `src/Entity/Ped/InterestingEvents.cpp` |  |
| 292 | `0x407d10` | 70 | 81.4% | `DeleteRwObjectsInList_407d10` | `src/streaming/Streaming.cpp` |  |
| 295 | `0x5f9170` | 70 | 65.7% | `Func_5f9170` | `src/render/CustomPipelines.cpp` |  |
| 296 | `0x5faf80` | 70 | 32.9% | `CPed::Func_5faf80` | `src/Entity/Ped/PedMethods.cpp` |  |
| 298 | `0x5fbfc0` | 70 | 91.4% | `CPed::Func_5fbfc0` | `src/Entity/Ped/PedMethods.cpp` |  |
| 301 | `0x67b2b0` | 70 | 94.3% | `CTaskComplexWalkRoundBuildingAttempt::OffsetAlongDetourDirection` | `src/Tasks/TaskTypes/EvasiveAndHitWithCarTasks.cpp` |  |
| 303 | `0x41b410` | 71 | 64.8% | `Func_41b410` | `src/Collision/ColStore.cpp` |  |
| 320 | `0x4d0f40` | 74 | 23.0% | `SwapAtomicCB_4d0f40` | `src/Models/ModelInfoClasses.cpp` |  |
| 322 | `0x675620` | 74 | 98.8% | `Func_675620` | `src/Entity/Vehicle/CarEnterExit.cpp` |  |
| 324 | `0x767400` | 74 | 17.6% | `Func_767400` | `src/render/VisibilityPlugins.cpp` |  |
| 326 | `0x560c30` | 75 | 74.7% | `CPlayerInfo::GetSpeed_Hook` | `src/Entity/Ped/PlayerInfo.cpp` |  |
| 327 | `0x5aa230` | 75 | 41.3% | `InteriorGroup_c::Func_5aa230` | `src/Interior/InteriorGroup.cpp` |  |
| 334 | `0x75cbf0` | 75 | 90.7% | `Func_75cbf0_4f5` | `src/World/Weather.cpp` |  |
| 337 | `0x515040` | 76 | 23.7% | `CBugstarMessage::Func_515040` | `src/app/BugstarInterface.cpp` |  |
| 344 | `0x41b180` | 78 | 76.9% | `Func_41b180` | `src/Collision/ColStore.cpp` |  |
| 352 | `0x5f46b0` | 79 | 77.2% | `Func_5f46b0` | `src/render/CustomPipelines.cpp` |  |
| 362 | `0x69daf0` | 80 | 97.5% | `CTaskComplexFollowNodeRoute::Func_69daf0` | `src/Tasks/TaskTypes/TaskComplexWander.cpp` |  |
| 363 | `0x6c7c10` | 80 | 50.0% | `Func_6c7c10` | `src/Entity/Ped/Formation.cpp` |  |
| 369 | `0x66e960` | 81 | 48.1% | `Func_66e960` | `src/Tasks/TaskTypes/CarTaskDoorStatesAndExit.cpp` |  |
| 392 | `0x4259e0` | 84 | 7.1% | `CPlaceable::SetPosnV` | `src/Entity/Vehicle/CarCtrl.cpp` |  |
| 393 | `0x5fc130` | 84 | 92.9% | `CPed::Func_5fc130` | `src/Entity/Ped/PedMethods.cpp` |  |
| 394 | `0x623aa0` | 84 | 33.3% | `Func_623aa0` | `src/Entity/Ped/PedIntelligenceProcess.cpp` |  |
| 396 | `0x413790` | 85 | 56.5% | `IsWheelEntity_413790` | `src/Collision/CollisionTests.cpp` |  |
| 404 | `0x45f500` | 86 | 19.8% | `Func_45f500` | `src/World/Replay.cpp` |  |
| 409 | `0x606ef0` | 86 | 82.6% | `CPedAttractorManager::Func_606ef0` | `src/Entity/Ped/PedAttractor.cpp` |  |
| 410 | `0x691ea0` | 86 | 15.1% | `CTaskComplexGoToPointAiming::Func_691ea0` | `src/Tasks/TaskTypes/TaskGoToPoint.cpp` |  |
| 421 | `0x4a6dd0` | 88 | 59.6% | `CFx::Func_4a6dd0` | `src/Fx/CFx.cpp` |  |
| 422 | `0x4a71a0` | 88 | 60.0% | `CFx::Func_4a71a0` | `src/Fx/CFx.cpp` |  |
| 426 | `0x612990` | 88 | 64.8% | `Func_612990` | `src/Entity/Ped/PedGroupTaskAllocation.cpp` |  |
| 427 | `0x638080` | 88 | 53.4% | `Func_638080` | `src/Entity/Ped/PedSlots.cpp` |  |
| 429 | `0x498e40` | 89 | 87.6% | `MoveSearchLightToEntity` | `src/Scripts/ScriptSearchLights.cpp` |  |
| 430 | `0x4d37b0` | 89 | 61.8% | `CVehicleModelInfo::SetupPlate_4d37b0` | `src/Models/VehicleModelInfo.cpp` |  |
| 433 | `0x451190` | 90 | 94.4% | `Func_451190` | `src/Path/PathFind.cpp` |  |
| 436 | `0x5b5910` | 90 | 31.1% | `CDummyObject::Func_5b5910` | `src/Entity/Dummy/DummyObject.cpp` |  |
| 439 | `0x73b180` | 90 | 46.7% | `Func_73b180` | `src/Breakable/Glass.cpp` |  |
| 447 | `0x5474a0` | 91 | 49.5% | `Func_5474a0` | `src/Models/ModelFileLoad.cpp` |  |
| 461 | `0x5f7210` | 92 | 37.0% | `Func_5f7210` | `src/Plant/PlantRecords.cpp` |  |
| 462 | `0x606980` | 92 | 55.4% | `CPedAttractor::IsRegisteredWithPed` | `src/Entity/Ped/PedAttractor.cpp` | Peds/PedAttractor.cpp:236 |
| 469 | `0x5bc920` | 93 | 40.9% | `Func_5bc920` | `src/Entity/Ped/Clothes.cpp` |  |
| 478 | `0x41dbf0` | 95 | 93.7% | `CPlaceable::GetForward` | `src/Entity/Vehicle/SimpleBikeAI.cpp` |  |
| 481 | `0x5d2f90` | 95 | 80.0% | `CVehicleStructurePool::~CVehicleStructurePool` | `src/streaming/FileLoader.cpp` |  |
| 496 | `0x5a7080` | 97 | 35.1% | `Interior_c::GetTileCentre` | `src/Interior/Interior.cpp` | Interiors/Interior.cpp:1088 |
| 501 | `0x758050` | 97 | 51.5% | `CSprite2d::Func_758050` | `src/render/Sprite2d.cpp` |  |
