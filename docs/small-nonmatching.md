# Non-matching functions under 100 bytes

Generated 2026-12-13 from `./match` (full tree: 10,754/14,823). Sorted by size.

`android` = same `Class::Method` found in ../gtasa-android-matching (file:line), blank if none.

| # | addr | size | score | function | source file | android |
|---|---|---|---|---|---|---|
| 1 | `0x520044` | 2 | 50.0% | `__break` | `src/Camera/Camera.cpp` |  |
| 2 | `0x637980` | 5 | 80.0% | `Func_637980` | `src/app/platform/platform.cpp` |  |
| 3 | `0x6a35a0` | 8 | 0.0% | `CValueHolder::Func_6a35a0` | `src/Core/ValueHolder.cpp` |  |
| 4 | `0x766a60` | 14 | 64.3% | `Func_766a60` | `src/render/VisibilityPlugins.cpp` |  |
| 5 | `0x65c320` | 15 | 0.0% | `CTaskComplexOnFire::CreateNextSubTask` | `src/Tasks/TaskTypes/TaskComplexUseMobilePhone.cpp` | Task/TaskBasic.cpp:2859 |
| 6 | `0x4219c0` | 18 | 33.3% | `CBulkView_41b0e0::Func_4219c0` | `src/Path/PathFindHelpers.cpp` |  |
| 7 | `0x5a16b0` | 20 | 80.0% | `Func_5a16b0` | `src/menu/RadarBlipMarker.cpp` |  |
| 8 | `0x617e00` | 20 | 45.0% | `CPedGroup::~CPedGroup` | `src/Entity/Ped/PedIK.cpp` |  |
| 9 | `0x76d640` | 20 | 90.0% | `Func_76d640` | `src/Weapon/WeaponProjectiles.cpp` |  |
| 10 | `0x548ac0` | 21 | 57.1% | `Func_548ac0` | `src/Fx/Fire.cpp` |  |
| 11 | `0x606c10` | 22 | 18.2% | `CPedAttractor::GetHeadOfQueue` | `src/Entity/Ped/PedAttractor.cpp` | Peds/PedAttractor.cpp:414 |
| 12 | `0x410460` | 23 | 52.2% | `CColPoint::GetSurfaceA_410460` | `src/Collision/CollisionTests.cpp` |  |
| 13 | `0x4104c0` | 23 | 52.2% | `CColPoint::GetSurfaceB_4104c0` | `src/Collision/CollisionTests.cpp` |  |
| 14 | `0x4d2e20` | 23 | 34.8% | `AppendMaterial_4d2e20` | `src/Models/VehicleModelInfo.cpp` |  |
| 15 | `0x4d4fa0` | 23 | 87.0% | `RasterRender_4d4fa0` | `src/render/RasterTracking.cpp` |  |
| 16 | `0x4d4fc0` | 23 | 87.0% | `RasterRenderFast_4d4fc0` | `src/render/RasterTracking.cpp` |  |
| 17 | `0x4cf6b0` | 25 | 76.0% | `CTimeModelInfo::~CTimeModelInfo` | `src/Models/ModelInfoClasses.cpp` |  |
| 18 | `0x4508c0` | 26 | 19.2% | `CVector2D::Func_4508c0` | `src/Path/PathFind.cpp` |  |
| 19 | `0x4d4fe0` | 26 | 88.5% | `RasterRenderScaled_4d4fe0` | `src/render/RasterTracking.cpp` |  |
| 20 | `0x65d810` | 26 | 80.8% | `Func_65d810` | `src/Tasks/MoveTargetData.cpp` |  |
| 21 | `0x688d50` | 26 | 34.6% | `CTaskComplexStareAtPed::CreateFirstSubTask` | `src/Tasks/TaskTypes/TaskSocialInteractions.cpp` | Task/TaskGangs.cpp:2022 |
| 22 | `0x76d5f0` | 26 | 15.4% | `CWeaponInfo::Func_76d5f0` | `src/Weapon/WeaponProjectiles.cpp` |  |
| 23 | `0x4c1d10` | 27 | 3.7% | `CEventHandler::GetCurrentEventType` | `src/Tasks/TaskCarDriveAndAttractors.cpp` | EventHandler/EventHandler.cpp:263 |
| 24 | `0x63b950` | 27 | 77.8% | `CWeaponInfoSetters::Func_63b950` | `src/Weapon/WeaponInfoSetters.cpp` |  |
| 25 | `0x656580` | 27 | 77.8% | `CTaskSimpleIKChain::GetTargetVector` | `src/Tasks/TaskTypes/TaskSimpleIKChain.cpp` |  |
| 26 | `0x6ae160` | 27 | 77.8% | `CTaskComplexPartner::Func_6ae160` | `src/Tasks/TaskTypes/TaskComplexPartner.cpp` |  |
| 27 | `0x4ba1d0` | 28 | 39.3% | `CEventVehicleHitAndRun::IsCriminalEvent` | `src/Events/CEvent.cpp` |  |
| 28 | `0x63dc90` | 28 | 17.9% | `CTaskSimpleUseGun::StartCountDown` | `src/Tasks/TaskTypes/TaskSimpleUseGun.cpp` | Task/TaskAttack.cpp:2229 |
| 29 | `0x68da50` | 28 | 21.4% | `CEntitySeekPosCalculatorXYOffset::Func_68da50` | `src/Tasks/TaskTypes/TaskSocialInteractions.cpp` |  |
| 30 | `0x6cb870` | 28 | 85.7% | `ClearScriptTimers` | `src/menu/Text.cpp` |  |
| 31 | `0x70a810` | 28 | 78.6% | `Func_70a810` | `src/Entity/Vehicle/VehicleRender.cpp` |  |
| 32 | `0x899620` | 28 | 78.6% | `__EMissionCleanUp::~__EMissionCleanUp` | `src/Scripts/TheScripts.cpp` |  |
| 33 | `0x440ac0` | 29 | 58.6% | `Func_440ac0` | `src/World/Darkel.cpp` |  |
| 34 | `0x4b1d40` | 29 | 44.8% | `CFxSystem::SetRateMult` | `src/Fx/FxSystem.cpp` |  |
| 35 | `0x4b1d80` | 29 | 44.8% | `CFxSystem::Func_4b1d80` | `src/Fx/FxSystem.cpp` |  |
| 36 | `0x59f850` | 29 | 82.8% | `Func_59f850` | `src/menu/MenuRows.cpp` |  |
| 37 | `0x65bb70` | 29 | 34.5% | `CTaskComplexSequence::CreateFirstSubTask` | `src/Tasks/TaskTypes/TaskComplexUseMobilePhone.cpp` | Task/TaskBasic.cpp:2210 |
| 38 | `0x425900` | 30 | 26.7% | `Func_425900` | `src/Entity/Vehicle/CarCtrl.cpp` |  |
| 39 | `0x4cf700` | 30 | 83.3% | `CLodTimeModelInfo::~CLodTimeModelInfo` | `src/Models/ModelInfoClasses.cpp` |  |
| 40 | `0x653860` | 30 | 60.0% | `CTaskComplexObserveTrafficLights::~CTaskComplexObserveTrafficLights` | `src/Tasks/TaskTypes/TaskComplexObserveTrafficLights.cpp` |  |
| 41 | `0x654ea0` | 30 | 60.0% | `CTaskSimpleWaitForPizza::~CTaskSimpleWaitForPizza` | `src/Tasks/TaskTypes/TaskSimpleWaitForPizza.cpp` |  |
| 42 | `0x7465f0` | 30 | 40.0% | `Func_7465f0` | `src/render/StaticShadows.cpp` |  |
| 43 | `0x778dd0` | 30 | 43.3% | `CRecord16Table::Clear_778dd0` | `src/platform/MemoryMgr.cpp` |  |
| 44 | `0x4b34f0` | 31 | 29.0% | `CTaskSimpleFight::GetComboAnimGroup` | `src/Tasks/CTaskSimpleFightCombo.cpp` |  |
| 45 | `0x63f4b0` | 31 | 19.4% | `ThrowAnimFinishCB` | `src/Tasks/TaskTypes/TaskSimpleThrowProjectile.cpp` |  |
| 46 | `0x421f90` | 32 | 18.8% | `CVehicle::Func_421f90` | `src/Path/PathFindHelpers.cpp` |  |
| 47 | `0x638710` | 32 | 37.5% | `Func_638710` | `src/Entity/Ped/PedSlots.cpp` |  |
| 48 | `0x421990` | 33 | 75.8% | `Func_421990` | `src/Path/PathFindHelpers.cpp` |  |
| 49 | `0x4b3230` | 33 | 42.4% | `CEventGlobalGroup::~CEventGlobalGroup` | `src/Events/EventGlobalGroup.cpp` |  |
| 50 | `0x4d9a00` | 33 | 39.4% | `CAnimBlendHierarchy::GetSequenceBlock_4d9a00` | `src/Animation/AnimBlendHierarchy.cpp` |  |
| 51 | `0x5cb390` | 33 | 39.4% | `Func_5cb390` | `src/Scripts/Cutscene.cpp` |  |
| 52 | `0x6559b0` | 33 | 54.5% | `CTaskSimplePlayerOnFire::~CTaskSimplePlayerOnFire` | `src/Tasks/TaskTypes/TaskSimplePlayerOnFire.cpp` |  |
| 53 | `0x65a040` | 33 | 45.5% | `CTaskComplexDieInCar::~CTaskComplexDieInCar` | `src/Tasks/TaskTypes/TaskComplexUseMobilePhone.cpp` |  |
| 54 | `0x65a5f0` | 33 | 45.5% | `CTaskSimpleTired::~CTaskSimpleTired` | `src/Tasks/TaskTypes/TaskComplexUseMobilePhone.cpp` |  |
| 55 | `0x65baa0` | 33 | 45.5% | `CTaskSimpleWaitForPizza::~CTaskSimpleWaitForPizza` | `src/Tasks/TaskTypes/TaskComplexUseMobilePhone.cpp` |  |
| 56 | `0x65c4c0` | 33 | 45.5% | `CTaskSimplePlayerOnFire::~CTaskSimplePlayerOnFire` | `src/Tasks/TaskTypes/TaskComplexUseMobilePhone.cpp` |  |
| 57 | `0x65c9d0` | 33 | 45.5% | `CTaskComplexUseMobilePhone::~CTaskComplexUseMobilePhone` | `src/Tasks/TaskTypes/TaskComplexUseMobilePhone.cpp` |  |
| 58 | `0x735cb0` | 33 | 12.1% | `Func_735cb0` | `src/render/Font.cpp` |  |
| 59 | `0x65d9f0` | 34 | 32.4% | `CEventLeaderQuitEnteringCarAsDriver::~CEventLeaderQuitEnteringCarAsDriver` | `src/Events/CEventLeaderQuitEnteringCarAsDriver.cpp` |  |
| 60 | `0x7297f0` | 34 | 29.4% | `GetEffectIndex` | `src/Fx/ScriptEffects.cpp` |  |
| 61 | `0x72b9d0` | 34 | 55.9% | `Func_72b9d0` | `src/render/Clouds.cpp` |  |
| 62 | `0x7586f0` | 34 | 44.1% | `Func_7586f0` | `src/render/Sprite2d.cpp` |  |
| 63 | `0x44abf0` | 35 | 51.4% | `IsGarageDoorState1Or4` | `src/World/Garages.cpp` |  |
| 64 | `0x468210` | 35 | 14.3% | `CRGBA::Func_468210` | `src/Tasks/TaskTypes/CTaskSimpleNone.cpp` |  |
| 65 | `0x4b1d00` | 35 | 42.9% | `CFxSystem::SetConstTime` | `src/Fx/FxSystem.cpp` |  |
| 66 | `0x655c20` | 35 | 65.7% | `CTaskSimpleIKManager::~CTaskSimpleIKManager` | `src/Tasks/TaskTypes/TaskSimpleIKManager.cpp` |  |
| 67 | `0x6c07f0` | 35 | 37.1% | `CTaskSimpleDuck::Func_6c07f0` | `src/Tasks/TaskTypes/TaskSimpleHoldEntity.cpp` |  |
| 68 | `0x7587a0` | 35 | 34.3% | `Func_7587a0` | `src/render/Sprite2d.cpp` |  |
| 69 | `0x7780b0` | 35 | 48.6% | `PadHandler` | `src/platform/InputHandlers.cpp` |  |
| 70 | `0x421b40` | 36 | 11.1% | `CAutoPilotNodeAddress::Func_421b40` | `src/Path/PathFindHelpers.cpp` |  |
| 71 | `0x421b60` | 36 | 11.1% | `CAutoPilotNodeAddress::Func_421b60` | `src/Path/PathFindHelpers.cpp` |  |
| 72 | `0x5f9030` | 36 | 63.9% | `Func_5f9030` | `src/render/CustomPipelines.cpp` |  |
| 73 | `0x6f1dc0` | 36 | 16.7% | `CBoat::Func_6f1dc0` | `src/Entity/Vehicle/Boat.cpp` |  |
| 74 | `0x742760` | 36 | 44.4% | `PickupSpecialCoronaZone` | `src/render/PostEffects.cpp` |  |
| 75 | `0x7616c0` | 36 | 44.4% | `Get2dEffectAtomicCB_7616c0` | `src/RenderWare/RwHelpers.cpp` |  |
| 76 | `0x763b50` | 36 | 44.4% | `Func_763b50` | `src/Plugins/NodeNamePlugin/NodeNamePlugin.cpp` |  |
| 77 | `0x454f40` | 37 | 37.8% | `CPathFind::Func_454f40` | `src/Path/PathFind.cpp` |  |
| 78 | `0x4987d0` | 37 | 40.5% | `CTaskComplexDiveFromAttachedEntityAndGetUp::~CTaskComplexDiveFromAttachedEntityAndGetUp` | `src/Tasks/TaskTypes/TaskComplexDiveFromAttachedEntityAndGetUp.cpp` |  |
| 79 | `0x4a7c00` | 37 | 54.1% | `Func_4a7c00` | `src/Fx/CFx.cpp` |  |
| 80 | `0x54fbe0` | 37 | 21.6% | `CKeyboardState::Clear` | `src/platform/Pad.cpp` | Core/Pad.cpp:148 |
| 81 | `0x5f6800` | 37 | 40.5% | `Func_5f6800` | `src/render/CustomPipelines.cpp` |  |
| 82 | `0x61aaa0` | 37 | 40.5% | `CIdMatchSet::Func_61aaa0` | `src/Entity/Ped/PedIK.cpp` |  |
| 83 | `0x61c830` | 37 | 83.8% | `CDecision::Reset` | `src/Entity/Ped/Decision.cpp` |  |
| 84 | `0x89dc20` | 37 | 97.3% | `__Fg_c97e88::~__Fg_c97e88` | `src/Entity/Ped/PedIntelligenceCounters.cpp` |  |
| 85 | `0x421d10` | 39 | 12.8% | `CPlaceable::SetPosn` | `src/Path/PathFindHelpers.cpp` |  |
| 86 | `0x5b5ea0` | 39 | 48.7% | `CHandObject::~CHandObject` | `src/Entity/Object/HandObject.cpp` |  |
| 87 | `0x547a50` | 40 | 90.0% | `GetColSlotMinId_547a50` | `src/Entity/AnimatedBuilding.cpp` |  |
| 88 | `0x547a80` | 40 | 90.0% | `GetColSlotMaxId_547a80` | `src/Entity/AnimatedBuilding.cpp` |  |
| 89 | `0x624ec0` | 40 | 22.5% | `GetScriptedTaskSlot` | `src/Entity/Ped/PedScriptedTaskRecordData.cpp` |  |
| 90 | `0x66a530` | 40 | 55.0% | `Func_66a530` | `src/Tasks/TaskTypes/CarTaskSteeringAndGroupHelpers.cpp` |  |
| 91 | `0x675750` | 40 | 12.5% | `Func_675750` | `src/Entity/Vehicle/CarEnterExit.cpp` |  |
| 92 | `0x72ba20` | 40 | 47.5% | `Func_72ba20` | `src/render/Clouds.cpp` |  |
| 93 | `0x422000` | 41 | 34.1% | `CTimer::IsOutOfTime` | `src/Path/PathFindHelpers.cpp` |  |
| 94 | `0x4b9fe0` | 41 | 68.3% | `CEventEscalator::TakesPriorityOver` | `src/Events/CEventPlayerCommandToGroupAttack.cpp` | Event/Events.cpp:4086 |
| 95 | `0x4db7a0` | 41 | 26.8% | `CAnimBlendSequence::MoveMemory_4db7a0` | `src/Animation/AnimBlendSequence.cpp` |  |
| 96 | `0x651810` | 41 | 22.0% | `CTaskSimpleSetStayInSamePlace::ProcessPed` | `src/Tasks/TaskTypes/TaskSimpleDie.cpp` | Task/TaskBasic.cpp:155 |
| 97 | `0x686d90` | 41 | 24.4% | `Func_686d90` | `src/Tasks/TaskTypes/StareAtPedHelpers.cpp` |  |
| 98 | `0x686db0` | 41 | 24.4% | `Func_686db0` | `src/Tasks/TaskTypes/StareAtPedHelpers.cpp` |  |
| 99 | `0x4758e0` | 42 | 11.9% | `CCameraFieldAccessors::Func_4758e0` | `src/Scripts/ScriptFieldAccessors.cpp` |  |
| 100 | `0x476130` | 42 | 38.1% | `CStreamedScripts::FindByBase` | `src/Scripts/StreamedScripts.cpp` |  |
| 101 | `0x494050` | 42 | 61.9% | `CTaskSimplePause::~CTaskSimplePause` | `src/Tasks/TaskTypes/TaskSimplePause.cpp` |  |
| 102 | `0x4b0300` | 42 | 64.3% | `CList::AddToFront` | `src/Fx/List.cpp` |  |
| 103 | `0x5cb480` | 42 | 40.5% | `Func_5cb480` | `src/Scripts/Cutscene.cpp` |  |
| 104 | `0x5fc1b0` | 42 | 95.2% | `CPed::StopHandSignalAnim` | `src/Entity/Ped/PedMethods.cpp` |  |
| 105 | `0x6250b0` | 42 | 54.8% | `GetScriptedTaskStatusOfPed` | `src/Entity/Ped/PedTypes.cpp` |  |
| 106 | `0x651f00` | 42 | 71.4% | `CTaskComplexDieInCar::~CTaskComplexDieInCar` | `src/Tasks/TaskTypes/TaskSimpleDie.cpp` |  |
| 107 | `0x4a7c40` | 43 | 62.8% | `Func_4a7c40` | `src/Fx/CFx.cpp` |  |
| 108 | `0x4dbc50` | 43 | 37.2% | `GetAnimHierarchy` | `src/Animation/AnimBlendAggregate.cpp` |  |
| 109 | `0x59ebd0` | 43 | 25.6% | `Func_59ebd0` | `src/menu/LoadingScreen.cpp` |  |
| 110 | `0x62f520` | 43 | 76.7% | `Func_62f520` | `src/Entity/Ped/PedPopulation.cpp` |  |
| 111 | `0x687620` | 43 | 34.9% | `GetMoveSpeed` | `src/Tasks/TaskTypes/TaskSimpleGoToPointFine.cpp` |  |
| 112 | `0x6937d0` | 43 | 37.2% | `CTaskComplexWanderGang::Func_6937d0` | `src/Tasks/TaskTypes/TaskComplexWanderPathNodes.cpp` |  |
| 113 | `0x7539a0` | 43 | 27.9% | `Func_7539a0` | `src/render/MirrorZone.cpp` |  |
| 114 | `0x4b03e0` | 44 | 65.9% | `CList::AppendItem` | `src/Fx/List.cpp` |  |
| 115 | `0x4d26d0` | 44 | 34.1% | `ClearTranslucentMaterial_4d26d0` | `src/Models/VehicleModelInfo.cpp` |  |
| 116 | `0x617520` | 44 | 38.6% | `FlushAllGroups_617520` | `src/Entity/Ped/PedIK.cpp` |  |
| 117 | `0x61aad0` | 44 | 36.4% | `CIdMatchSet::Func_61aad0` | `src/Entity/Ped/PedIK.cpp` |  |
| 118 | `0x61ac90` | 44 | 13.6% | `CGroupDecisionParams::Func_61ac90` | `src/Entity/Ped/PedIK.cpp` |  |
| 119 | `0x62e6e0` | 44 | 15.9% | `CBitFlagSetters::Func_62e6e0` | `src/Entity/Ped/PedPopulation.cpp` |  |
| 120 | `0x63fa60` | 44 | 59.1% | `CTaskSimpleBeHitWhileMoving::~CTaskSimpleBeHitWhileMoving` | `src/Tasks/TaskTypes/TaskSimpleBeHitWhileMoving.cpp` |  |
| 121 | `0x652fb0` | 44 | 59.1% | `CTaskSimpleTired::~CTaskSimpleTired` | `src/Tasks/TaskTypes/TaskSimpleTired.cpp` |  |
| 122 | `0x680af0` | 44 | 68.2% | `CTaskComplexExtinguishFireOnFoot::~CTaskComplexExtinguishFireOnFoot` | `src/Tasks/TaskTypes/TaskEmergencyServices.cpp` |  |
| 123 | `0x6a51e0` | 44 | 59.1% | `CTaskSimpleJump::~CTaskSimpleJump` | `src/Tasks/TaskTypes/TaskInAirAndJump.cpp` |  |
| 124 | `0x4cfa50` | 45 | 93.3% | `GetModelId_4cfa50` | `src/Models/ModelInfoClasses.cpp` |  |
| 125 | `0x5d4430` | 45 | 46.7% | `CAECutsceneTrackManager::Initialise` | `src/Audio/AudioInitialise.cpp` | Audio/AudioEngineInit_overlay.cpp:234 |
| 126 | `0x60bcd0` | 45 | 8.9% | `CPed::SayScript` | `src/Entity/Ped/PedObstacleRouting.cpp` | Peds/PedComments.cpp:35 |
| 127 | `0x656060` | 45 | 88.9% | `CTaskSimpleIKChain::StartBlendOut` | `src/Tasks/TaskTypes/TaskSimpleIKChain.cpp` |  |
| 128 | `0x664fb0` | 45 | 20.0% | `CTaskComplexEnterBoatAsDriver::CreateFirstSubTask` | `src/Tasks/TaskTypes/CarTaskDeletingDtorDrafts.cpp` | Task/TaskCar.cpp:1828 |
| 129 | `0x7619c0` | 45 | 15.6% | `Func_7619c0` | `src/RenderWare/RwHelpers.cpp` |  |
| 130 | `0x4e04c0` | 46 | 84.8% | `FindFrameFromBoneId` | `src/Animation/AnimBlendAggregate.cpp` |  |
| 131 | `0x585a10` | 46 | 13.0% | `Func_585a10` | `src/World/TheZones.cpp` |  |
| 132 | `0x5c07f0` | 46 | 32.6% | `Func_5c07f0` | `src/menu/Credits.cpp` |  |
| 133 | `0x5cb360` | 46 | 50.0% | `Func_5cb360` | `src/Scripts/Cutscene.cpp` |  |
| 134 | `0x656d50` | 46 | 65.2% | `CTaskComplexUseMobilePhone::~CTaskComplexUseMobilePhone` | `src/Tasks/TaskTypes/TaskComplexUseMobilePhone.cpp` |  |
| 135 | `0x6966f0` | 46 | 8.7% | `PointInfo::Func_6966f0` | `src/Tasks/TaskTypes/TaskComplexWander.cpp` |  |
| 136 | `0x4b3510` | 47 | 23.4% | `CTaskSimpleFight::Func_4b3510` | `src/Tasks/CTaskSimpleFightCombo.cpp` |  |
| 137 | `0x4db9f0` | 47 | 6.4% | `CAnimBlendAssociation::UpdateTimeStep` | `src/Animation/AnimBlendAggregate.cpp` | Animation/AnimBlendUpdate.cpp:13 |
| 138 | `0x57cb60` | 47 | 95.7% | `Func_57cb60` | `src/World/World.cpp` |  |
| 139 | `0x6205d0` | 47 | 87.2% | `CDecision::~CDecision` | `src/Entity/Ped/DecisionMakerResponses.cpp` |  |
| 140 | `0x624ef0` | 47 | 59.6% | `GetRecordAssociatedWithEvent` | `src/Entity/Ped/PedScriptedTaskRecordData.cpp` |  |
| 141 | `0x624f20` | 47 | 59.6% | `GetRecordAssociatedWithTask` | `src/Entity/Ped/PedScriptedTaskRecordData.cpp` |  |
| 142 | `0x655bd0` | 47 | 91.5% | `CTaskSimpleTogglePedThreatScanner::ProcessPed` | `src/Tasks/TaskTypes/TaskSimpleTogglePedThreatScanner.cpp` | Task/TaskBasic.cpp:2996 |
| 143 | `0x6bee20` | 47 | 42.6% | `CTaskSimpleFacial::~CTaskSimpleFacial` | `src/Tasks/TaskTypes/TaskSimpleHoldEntity.cpp` |  |
| 144 | `0x744d00` | 47 | 42.6% | `Func_744d00` | `src/render/RealTimeShadow.cpp` |  |
| 145 | `0x7789f0` | 47 | 89.4% | `Func_7789f0` | `src/platform/MemoryMgr.cpp` |  |
| 146 | `0x493c40` | 48 | 70.8% | `CTaskSimpleSay::~CTaskSimpleSay` | `src/Tasks/TaskTypes/TaskSimpleSay.cpp` |  |
| 147 | `0x4b0380` | 48 | 27.1% | `CList::RemoveHead` | `src/Fx/List.cpp` |  |
| 148 | `0x568870` | 48 | 20.8% | `3CQuadTreeNode::~3CQuadTreeNode` | `src/Collision/QuadTree.cpp` |  |
| 149 | `0x57b660` | 48 | 41.7% | `CWanted::CheatWantedLevel` | `src/Entity/Ped/Wanted.cpp` | Core/Wanted.cpp:347 |
| 150 | `0x5c0020` | 48 | 41.7% | `COctTreeBase::FillPalette` | `src/Core/OctTree.cpp` | Clothes/OctTree.cpp:292 |
| 151 | `0x613110` | 48 | 27.1% | `CPedGroupIntelligence::GetPairTask` | `src/Entity/Ped/PedGroupTaskAllocation.cpp` |  |
| 152 | `0x65e840` | 48 | 60.4% | `CTaskComplexEnterCarAsDriverTimed::StopTimer` | `src/Tasks/TaskTypes/CarDriveEnterLeaveTasks.cpp` | Task/TaskCar.cpp:1394 |
| 153 | `0x65eb10` | 48 | 60.4% | `CTaskComplexEnterCarAsPassengerTimed::StopTimer` | `src/Tasks/TaskTypes/CarDriveEnterLeaveTasks.cpp` | Task/TaskCar.cpp:1473 |
| 154 | `0x691e70` | 48 | 60.4% | `CTaskComplexGoToPointAndStandStillTimed::StopTimer` | `src/Tasks/TaskTypes/TaskGoToPoint.cpp` | Task/TaskGoTo.cpp:573 |
| 155 | `0x692d80` | 48 | 60.4% | `CTaskComplexFollowNodeRoute::StopTimer` | `src/Tasks/TaskTypes/TaskGoToPoint.cpp` | Task/TaskGoTo.cpp:1340 |
| 156 | `0x6d0b50` | 48 | 31.2% | `CAutomobile::CustomCarPlate_BeforeRenderingStart` | `src/Entity/Vehicle/Automobile.cpp` | Vehicles/Automobile.cpp:5413 |
| 157 | `0x6f6470` | 48 | 14.6% | `CPanel::Func_6f6470` | `src/Entity/Vehicle/Door.cpp` |  |
| 158 | `0x735d00` | 48 | 33.3% | `Func_735d00` | `src/render/Font.cpp` |  |
| 159 | `0x743ac0` | 48 | 52.1% | `Func_743ac0` | `src/render/PostEffects.cpp` |  |
| 160 | `0x758730` | 48 | 37.5% | `Func_758730` | `src/render/Sprite2d.cpp` |  |
| 161 | `0x4114d0` | 49 | 40.8% | `DistAlongLine2D` | `src/Collision/CollisionTests.cpp` |  |
| 162 | `0x4b12e0` | 49 | 65.3% | `CFxMemoryPool::GetMem` | `src/Fx/FxMemoryPool.cpp` |  |
| 163 | `0x549960` | 49 | 20.4% | `Func_549960` | `src/Fx/Fire.cpp` |  |
| 164 | `0x5bcf40` | 49 | 91.8% | `Func_5bcf40` | `src/Entity/Ped/Clothes.cpp` |  |
| 165 | `0x5d1400` | 49 | 71.4% | `SetTxdSlotWord6_5d1400` | `src/streaming/FileLoader.cpp` |  |
| 166 | `0x613150` | 49 | 26.5% | `CPedGroupIntelligence::GetPairField8` | `src/Entity/Ped/PedGroupTaskAllocation.cpp` |  |
| 167 | `0x45f4a0` | 50 | 92.0% | `CMatrix::Func_45f4a0` | `src/World/Replay.cpp` |  |
| 168 | `0x46fe80` | 50 | 72.0% | `CTaskSimpleCarDriveTimed::~CTaskSimpleCarDriveTimed` | `src/Scripts/ScriptBrainsAndTaskHelpers.cpp` |  |
| 169 | `0x470250` | 50 | 8.0% | `CBulkView_46f3a0::Func_470250` | `src/Scripts/ScriptBrainsAndTaskHelpers.cpp` |  |
| 170 | `0x498640` | 50 | 82.0% | `tUserList::Func_498640` | `src/Entity/PedFieldSetters.cpp` |  |
| 171 | `0x5d7580` | 50 | 64.0% | `Func_5d7580` | `src/platform/GameStartup.cpp` |  |
| 172 | `0x470200` | 51 | 92.2% | `CMatrix::Func_470200` | `src/Scripts/ScriptBrainsAndTaskHelpers.cpp` |  |
| 173 | `0x4b0340` | 51 | 58.8% | `CList::Remove` | `src/Fx/List.cpp` |  |
| 174 | `0x614330` | 51 | 9.8% | `CPedGroupIntelligence::GetDefaultTask` | `src/Entity/Ped/PedGroupIntelligence.cpp` |  |
| 175 | `0x653210` | 51 | 72.5% | `CTaskSimpleSitIdle::~CTaskSimpleSitIdle` | `src/Tasks/TaskTypes/TaskSimpleSitIdle.cpp` |  |
| 176 | `0x680ab0` | 51 | 62.7% | `CTaskComplexUseWaterCannon::Func_680ab0` | `src/Tasks/TaskTypes/TaskEmergencyServices.cpp` |  |
| 177 | `0x777f30` | 51 | 31.4% | `KeyboardHandler` | `src/platform/InputHandlers.cpp` |  |
| 178 | `0x41cc90` | 52 | 32.7% | `CVehicle::Func_41cc90` | `src/Entity/Vehicle/AutoPilot.cpp` |  |
| 179 | `0x450d00` | 52 | 11.5% | `CPathFind::UnMarkAllRoadNodesAsDontWander` | `src/Path/PathFind.cpp` | Control/pathfind.cpp:1932 |
| 180 | `0x4b1f70` | 52 | 40.4% | `CFxSystem::GetCompositeMatrix` | `src/Fx/FxSystem.cpp` |  |
| 181 | `0x4d5560` | 52 | 76.9% | `AddRasterToList` | `src/render/RasterTracking.cpp` |  |
| 182 | `0x6ae5d0` | 52 | 80.8% | `CTaskComplexPartner::Func_6ae5d0` | `src/Tasks/TaskTypes/TaskComplexPartner.cpp` |  |
| 183 | `0x4cde70` | 53 | 62.3% | `CEventHandler::~CEventHandler` | `src/Events/EventHandler.cpp` |  |
| 184 | `0x5426b0` | 53 | 62.3% | `CEntity::Func_5426b0` | `src/Entity/Entity.cpp` |  |
| 185 | `0x55fc60` | 53 | 17.0% | `CSimpleTransform::Func_55fc60` | `src/Entity/Physical.cpp` |  |
| 186 | `0x5a1e70` | 53 | 96.2% | `Func_5a1e70` | `src/menu/Radar.cpp` |  |
| 187 | `0x5f48a0` | 53 | 45.3% | `Func_5f48a0` | `src/render/CustomPipelines.cpp` |  |
| 188 | `0x6a39e0` | 53 | 66.0% | `CTaskSimpleFall::~CTaskSimpleFall` | `src/Tasks/TaskTypes/TaskFall.cpp` |  |
| 189 | `0x6a4760` | 53 | 94.3% | `CTaskSimpleLand::RightFootLanded` | `src/Tasks/TaskTypes/TaskSimpleLandAnim.cpp` | Task/TaskJumpFall.cpp:1206 |
| 190 | `0x6a47a0` | 53 | 94.3% | `CTaskSimpleLand::LeftFootLanded` | `src/Tasks/TaskTypes/TaskSimpleLandAnim.cpp` | Task/TaskJumpFall.cpp:1215 |
| 191 | `0x735d40` | 53 | 7.5% | `Func_735d40` | `src/render/Font.cpp` |  |
| 192 | `0x779220` | 53 | 52.8% | `ShowCameraRaster` | `src/platform/Win32Platform.cpp` |  |
| 193 | `0x421bd0` | 54 | 55.6% | `CAutoPilotNodeAddress::ToVector` | `src/Path/PathFindHelpers.cpp` |  |
| 194 | `0x72a030` | 54 | 27.8% | `Func_72a030` | `src/Fx/ScriptEffects.cpp` |  |
| 195 | `0x4da5e0` | 55 | 16.4% | `CQuaternion::Copy` | `src/Animation/AnimBlendAggregate.cpp` |  |
| 196 | `0x56fd00` | 55 | 32.7% | `Func_56fd00` | `src/Core/Stats.cpp` |  |
| 197 | `0x6cc7a0` | 55 | 92.7% | `Func_6cc7a0` | `src/menu/Text.cpp` |  |
| 198 | `0x73b110` | 55 | 36.4% | `Func_73b110` | `src/Breakable/Glass.cpp` |  |
| 199 | `0x777250` | 55 | 36.4% | `Func_777250` | `src/Weapon/WeaponEffects.cpp` |  |
| 200 | `0x46a650` | 56 | 55.4% | `IsCarUpsideDownByHandle_46a650` | `src/Entity/Vehicle/StuckCarCheck.cpp` |  |
| 201 | `0x4b8390` | 56 | 75.0% | `CEventScriptCommand::IsValid` | `src/Events/CEvent.cpp` | Event/Events.cpp:3280 |
| 202 | `0x4b8f60` | 56 | 75.0% | `CEventInteriorUseInfo::IsValid` | `src/Events/CEventInteriorUseInfoIsValid.cpp` | Event/Events.cpp:3629 |
| 203 | `0x4d2130` | 56 | 96.4% | `Func_4d2130` | `src/Models/VehicleModelInfo.cpp` |  |
| 204 | `0x4d5e90` | 56 | 41.1% | `CheckTextureFormat` | `src/render/RasterTracking.cpp` |  |
| 205 | `0x4d5fa0` | 56 | 41.1% | `CheckCubeTextureFormat_4d5fa0` | `src/render/RasterTracking.cpp` |  |
| 206 | `0x63bc70` | 56 | 42.9% | `CTaskSimpleDuck::StopFireGun` | `src/Tasks/TaskTypes/TaskSimpleFightCombo.cpp` |  |
| 207 | `0x685fd0` | 56 | 12.5% | `CPhysical::Func_685fd0` | `src/Entity/PhysicalApplyTurnForce.cpp` |  |
| 208 | `0x46fb40` | 57 | 64.9% | `CBrains::MarkAttractorScriptBrainWithThisNameAsNoLongerNeeded` | `src/Scripts/ScriptBrainsAndTaskHelpers.cpp` |  |
| 209 | `0x542030` | 57 | 87.7% | `IsValidPoolDummy_542030` | `src/Entity/Dummy/Dummy.cpp` |  |
| 210 | `0x606bd0` | 57 | 15.8% | `CPedAttractor::Func_606bd0` | `src/Entity/Ped/PedAttractor.cpp` |  |
| 211 | `0x6f8cb0` | 57 | 31.6% | `Release_6f8cb0_slot` | `src/Entity/Vehicle/Heli.cpp` |  |
| 212 | `0x4e0900` | 58 | 29.3% | `GetNthMainAssoc_4e0900` | `src/Animation/AnimBlendAggregate.cpp` |  |
| 213 | `0x4e0950` | 58 | 29.3% | `GetNthPartialAssoc_4e0950` | `src/Animation/AnimBlendAggregate.cpp` |  |
| 214 | `0x5475b0` | 58 | 12.1% | `CColData::CountShadowVertices` | `src/Models/ModelFileLoad.cpp` |  |
| 215 | `0x5f4530` | 58 | 17.2% | `Func_5f4530` | `src/render/CustomPipelines.cpp` |  |
| 216 | `0x6a4600` | 58 | 55.2% | `CTaskSimpleLand::~CTaskSimpleLand` | `src/Tasks/TaskTypes/TaskSimpleLand.cpp` |  |
| 217 | `0x70a8b0` | 58 | 20.7% | `CVehicle::GetDirtLevel` | `src/Entity/Vehicle/VehicleRender.cpp` |  |
| 218 | `0x46f930` | 59 | 79.7% | `CBrains::Func_46f930` | `src/Scripts/ScriptBrainsAndTaskHelpers.cpp` |  |
| 219 | `0x567c30` | 59 | 81.4% | `CPtrNode::Func_567c30` | `src/Core/Pools.cpp` |  |
| 220 | `0x41cdd0` | 60 | 23.3% | `CTaskComplexSequence::HasTaskOfType` | `src/Entity/Vehicle/SimpleBikeAI.cpp` |  |
| 221 | `0x494140` | 60 | 30.0% | `CTaskSimplePause::ProcessPed` | `src/Tasks/TaskTypes/TaskSimplePause.cpp` |  |
| 222 | `0x5ba060` | 60 | 80.0% | `CMatrix::ScaleXYZ` | `src/Plant/ProcObjectMan.cpp` |  |
| 223 | `0x5bb710` | 60 | 6.7% | `CClothes::Func_5bb710` | `src/Entity/Ped/Clothes.cpp` |  |
| 224 | `0x636e50` | 60 | 71.7% | `SaveSlot` | `src/save/SaveFiles.cpp` |  |
| 225 | `0x638680` | 60 | 23.3% | `Func_638680` | `src/Entity/Ped/PedSlots.cpp` |  |
| 226 | `0x7619f0` | 60 | 25.0% | `Func_7619f0` | `src/RenderWare/RwHelpers.cpp` |  |
| 227 | `0x4b3540` | 61 | 32.8% | `CTaskSimpleFight::Func_4b3540` | `src/Tasks/CTaskSimpleFightCombo.cpp` |  |
| 228 | `0x541f10` | 61 | 82.0% | `IsValidPoolDummy_541f10` | `src/Entity/Dummy/Dummy.cpp` |  |
| 229 | `0x59ce10` | 61 | 86.9% | `Func_59ce10` | `src/menu/LoadingScreen.cpp` |  |
| 230 | `0x625070` | 61 | 39.3% | `GetScriptedTaskStatus` | `src/Entity/Ped/PedTypes.cpp` |  |
| 231 | `0x676300` | 61 | 75.4% | `CDriveTarget::~CDriveTarget` | `src/Entity/Vehicle/CarEnterExit.cpp` |  |
| 232 | `0x4b8fa0` | 62 | 87.1% | `CEvent::Func_4b8fa0` | `src/Events/CEvent.cpp` |  |
| 233 | `0x5626a0` | 62 | 45.2% | `CPlayerPedData::ClearIntelligence` | `src/Entity/Ped/PlayerPedData.cpp` |  |
| 234 | `0x5647f0` | 62 | 38.7% | `CPlayerPedData::~CPlayerPedData` | `src/Entity/Ped/PlayerPedData.cpp` |  |
| 235 | `0x57cb90` | 62 | 80.6% | `Func_57cb90` | `src/World/World.cpp` |  |
| 236 | `0x59cba0` | 62 | 85.5% | `InitLoadingScreen` | `src/menu/LoadingScreen.cpp` |  |
| 237 | `0x651550` | 62 | 45.2% | `CTaskSimpleStandStill::~CTaskSimpleStandStill` | `src/Tasks/TaskTypes/TaskSimpleDie.cpp` |  |
| 238 | `0x6cab20` | 62 | 71.0% | `CTaskAllocatorAttack::ProcessGroup` | `src/Tasks/TaskAllocator.cpp` | Task/TaskAllocator/taskallocator.cpp:190 |
| 239 | `0x493dd0` | 63 | 76.2% | `CTaskComplexWanderStandard::~CTaskComplexWanderStandard` | `src/Tasks/TaskTypes/TaskComplexWanderStandard.cpp` |  |
| 240 | `0x493f00` | 63 | 76.2% | `CTaskComplexWanderCriminal::~CTaskComplexWanderCriminal` | `src/Tasks/TaskTypes/TaskComplexWanderStandard.cpp` |  |
| 241 | `0x651c20` | 63 | 90.5% | `CTaskSimpleDie::~CTaskSimpleDie` | `src/Tasks/TaskTypes/TaskSimpleDie.cpp` |  |
| 242 | `0x724f30` | 63 | 30.2% | `Func_724f30` | `src/World/WaterLevel.cpp` |  |
| 243 | `0x4106c0` | 64 | 39.1% | `CCompressedVector::Uncompress` | `src/Collision/CollisionTests.cpp` |  |
| 244 | `0x41acf0` | 64 | 10.9% | `CColSphere::IsPointWithin` | `src/Collision/ColModel.cpp` |  |
| 245 | `0x54ec70` | 64 | 4.7% | `?$CLinkList::RemoveAll` | `src/streaming/LoadingScreen.cpp` |  |
| 246 | `0x657b50` | 64 | 45.3% | `CTaskSimpleWaitUntilAreaCodesMatch::ProcessPed` | `src/Tasks/TaskTypes/TaskComplexUseMobilePhone.cpp` | Task/TaskBasic.cpp:3972 |
| 247 | `0x707480` | 64 | 23.4% | `Func_707480` | `src/Entity/Vehicle/Train.cpp` |  |
| 248 | `0x7685a0` | 64 | 4.7% | `?$CLinkList::RemoveAll` | `src/render/VisibilityPlugins.cpp` |  |
| 249 | `0x778bd0` | 64 | 71.9% | `Func_778bd0` | `src/platform/MemoryMgr.cpp` |  |
| 250 | `0x4221e0` | 65 | 52.3% | `CMentalState::IncrementAnger` | `src/Entity/Ped/MentalState.cpp` |  |
| 251 | `0x458d50` | 65 | 40.0% | `CPickup::GetPosn` | `src/World/PhoneBooth.cpp` |  |
| 252 | `0x468900` | 65 | 6.2% | `CStuckCarCheck::Init` | `src/Entity/Vehicle/StuckCarCheck.cpp` | Control/script.cpp:884 |
| 253 | `0x4b0480` | 65 | 12.3% | `CList::InsertBeforeItem` | `src/Fx/List.cpp` |  |
| 254 | `0x605b20` | 65 | 33.8% | `CPedAttractor::ComputeDeltaPos` | `src/Entity/Ped/PedAttractorQueues.cpp` | Peds/PedAttractor.cpp:327 |
| 255 | `0x605b70` | 65 | 33.8% | `CPedAttractor::ComputeDeltaHeading` | `src/Entity/Ped/PedAttractorQueues.cpp` | Peds/PedAttractor.cpp:332 |
| 256 | `0x6387f0` | 65 | 30.8% | `CCoverPoint::Func_6387f0` | `src/Entity/Ped/PedSlots.cpp` |  |
| 257 | `0x66e5a0` | 65 | 86.2% | `CTaskSimpleCreateCarAndGetIn::~CTaskSimpleCreateCarAndGetIn` | `src/Tasks/TaskTypes/CarTaskDoorStatesAndExit.cpp` |  |
| 258 | `0x6864f0` | 65 | 36.9% | `CTaskComplexGangLeader::~CTaskComplexGangLeader` | `src/Tasks/TaskTypes/TaskComplexGangLeader.cpp` |  |
| 259 | `0x690970` | 65 | 20.0% | `CPathNode::Func_690970` | `src/Path/PatrolRoute.cpp` |  |
| 260 | `0x6af070` | 65 | 52.3% | `CTaskComplexPartnerChat::MakeAbortable` | `src/Tasks/TaskTypes/TaskComplexPartner.cpp` | Task/TaskPartner.cpp:607 |
| 261 | `0x7104a0` | 65 | 69.2% | `CVehicle::DeleteRwObject` | `src/Entity/Vehicle/Vehicle.cpp` | Vehicles/Vehicle.cpp:434 |
| 262 | `0x73fd80` | 65 | 9.2% | `IntPow` | `src/render/PostEffects.cpp` |  |
| 263 | `0x541d20` | 66 | 80.3% | `CRecordBuffer::SaveToFile` | `src/streaming/Directory.cpp` |  |
| 264 | `0x54c6f0` | 66 | 13.6% | `CPtrVec::Func_54c6f0` | `src/Core/PtrVec.cpp` |  |
| 265 | `0x5ae050` | 66 | 45.5% | `InteriorManager_c::AreAnimsLoaded` | `src/Interior/InteriorManager.cpp` | Interiors/InteriorManager.cpp:183 |
| 266 | `0x5f29a0` | 66 | 78.8% | `Func_5f29a0` | `src/render/CustomPipelines.cpp` |  |
| 267 | `0x5f3620` | 66 | 78.8% | `Func_5f3620` | `src/render/CustomPipelines.cpp` |  |
| 268 | `0x5fa550` | 66 | 25.8% | `Func_5fa550` | `src/Entity/Ped/GangInfo.cpp` |  |
| 269 | `0x683a40` | 66 | 21.2% | `CTaskComplexSmartFleePoint::ComputeFleeDir` | `src/Tasks/TaskTypes/TaskComplexFlee.cpp` | Task/TaskFlee.cpp:325 |
| 270 | `0x71df20` | 66 | 27.3% | `CVehicle::Func_71df20` | `src/Entity/Vehicle/Vehicle.cpp` |  |
| 271 | `0x7214a0` | 66 | 25.8% | `Func_7214a0` | `src/World/WaterLevel.cpp` |  |
| 272 | `0x454f70` | 67 | 10.4% | `CPathFind::ReturnInteriorNodeIndex` | `src/Path/PathFind.cpp` | Control/pathfind.cpp:2872 |
| 273 | `0x4b0420` | 67 | 10.4% | `CList::InsertAfterItem` | `src/Fx/List.cpp` |  |
| 274 | `0x5868c0` | 67 | 46.3% | `Func_5868c0` | `src/World/TheZones.cpp` |  |
| 275 | `0x6363c0` | 67 | 68.7% | `IKChain_c::Func_6363c0` | `src/Ragdoll/IkMgr.cpp` |  |
| 276 | `0x63be20` | 67 | 89.6% | `CTaskSimpleFight::Func_63be20` | `src/Tasks/TaskTypes/TaskSimpleFightCombo.cpp` |  |
| 277 | `0x651d00` | 67 | 50.7% | `CTaskSimpleDie::~CTaskSimpleDie` | `src/Tasks/TaskTypes/TaskSimpleDie.cpp` |  |
| 278 | `0x654ef0` | 67 | 79.1% | `CTaskSimpleWaitForPizza::ProcessPed` | `src/Tasks/TaskTypes/TaskSimpleWaitForPizza.cpp` | Task/TaskBasic.cpp:2127 |
| 279 | `0x668aa0` | 67 | 26.9% | `CTaskComplexLeaveCarAsPassengerWait::CreateNextSubTask` | `src/Tasks/TaskTypes/CarDriveEnterLeaveTasks.cpp` | Task/TaskCar.cpp:1695 |
| 280 | `0x66d680` | 67 | 49.3% | `CTaskComplexCarSlowBeDraggedOut::Func_66d680` | `src/Tasks/TaskTypes/CarTaskDoorStatesAndExit.cpp` |  |
| 281 | `0x762330` | 67 | 44.8% | `AtomicRemoveAnimFromSkin` | `src/RenderWare/RwSkinLights.cpp` |  |
| 282 | `0x63f5d0` | 68 | 92.6% | `CTaskSimpleThrowControl::MakeAbortable` | `src/Tasks/TaskTypes/TaskSimpleThrowControl.cpp` | Task/TaskAttack.cpp:3286 |
| 283 | `0x6f5780` | 68 | 7.4% | `CDamageManager::ProgressAeroplaneDamage` | `src/Entity/Vehicle/DamageMgr.cpp` | Vehicles/DamageMgr.cpp:285 |
| 284 | `0x740310` | 68 | 66.2% | `Func_740310` | `src/render/PostEffects.cpp` |  |
| 285 | `0x765f30` | 68 | 88.2% | `FindTxdSlotByHash_765f30` | `src/streaming/TxdStore.cpp` |  |
| 286 | `0x547560` | 69 | 49.3% | `LoadCollisionBounds_547560` | `src/Models/ModelFileLoad.cpp` |  |
| 287 | `0x5aadd0` | 69 | 43.5% | `InteriorGroup_c::CalcIsVisible` | `src/Interior/InteriorGroup.cpp` | Interiors/InteriorGroup.cpp:1023 |
| 288 | `0x617150` | 69 | 40.6% | `Func_617150` | `src/Entity/Ped/PedGroupResponses.cpp` |  |
| 289 | `0x61ef00` | 69 | 21.7% | `CDecisionMaker::Func_61ef00` | `src/Entity/Ped/InterestingEvents.cpp` |  |
| 290 | `0x654750` | 69 | 21.7% | `CTaskComplexUseEffect::CreateNextSubTask` | `src/Tasks/TaskTypes/TaskComplexUseEffect.cpp` | Task/TaskBasic.cpp:1820 |
| 291 | `0x732ff0` | 69 | 14.5% | `RoadSignGlyph_732ff0` | `src/render/RoadSigns.cpp` |  |
| 292 | `0x407d10` | 70 | 81.4% | `DeleteRwObjectsInList_407d10` | `src/streaming/Streaming.cpp` |  |
| 293 | `0x5a0cc0` | 70 | 31.4% | `RadarBlipZoneVisible_5a0cc0` | `src/menu/Radar.cpp` |  |
| 294 | `0x5b58a0` | 70 | 90.0% | `CBreakManager::Func_5b58a0` | `src/Breakable/BreakManager.cpp` |  |
| 295 | `0x5f9170` | 70 | 65.7% | `Func_5f9170` | `src/render/CustomPipelines.cpp` |  |
| 296 | `0x5faf80` | 70 | 32.9% | `CPed::Func_5faf80` | `src/Entity/Ped/PedMethods.cpp` |  |
| 297 | `0x5fbe50` | 70 | 25.7% | `CPed::ReloadModel` | `src/Entity/Ped/PedMethods.cpp` |  |
| 298 | `0x5fbfc0` | 70 | 91.4% | `CPed::Func_5fbfc0` | `src/Entity/Ped/PedMethods.cpp` |  |
| 299 | `0x617db0` | 70 | 11.4% | `CPedGroup::~CPedGroup` | `src/Entity/Ped/PedIK.cpp` |  |
| 300 | `0x6209c0` | 70 | 91.4% | `CDecisionMakers::Func_6209c0` | `src/Entity/Ped/Decision.cpp` |  |
| 301 | `0x67b2b0` | 70 | 94.3% | `CTaskComplexWalkRoundBuildingAttempt::OffsetAlongDetourDirection` | `src/Tasks/TaskTypes/EvasiveAndHitWithCarTasks.cpp` |  |
| 302 | `0x7251b0` | 70 | 64.3% | `Func_7251b0` | `src/World/WaterLevel.cpp` |  |
| 303 | `0x41b410` | 71 | 64.8% | `Func_41b410` | `src/Collision/ColStore.cpp` |  |
| 304 | `0x4d6050` | 71 | 45.1% | `CheckAutoMipFormat` | `src/render/RasterTracking.cpp` |  |
| 305 | `0x4d60a0` | 71 | 43.7% | `CheckAutoMipRenderTargetFormat` | `src/render/RasterTracking.cpp` |  |
| 306 | `0x4d60f0` | 71 | 45.1% | `CheckAutoMipCubeFormat` | `src/render/RasterTracking.cpp` |  |
| 307 | `0x4d6140` | 71 | 43.7% | `CheckAutoMipCubeRenderTargetFormat_4d6140` | `src/render/RasterTracking.cpp` |  |
| 308 | `0x6a1000` | 71 | 53.5% | `CTaskInteriorSitInChair::~CTaskInteriorSitInChair` | `src/Tasks/TaskTypes/TaskInterior.cpp` |  |
| 309 | `0x450350` | 72 | 87.5% | `COnscreenTimer::Init` | `src/World/OnscreenTimer.cpp` | Control/onsctime.cpp:91 |
| 310 | `0x684510` | 72 | 15.3% | `CTaskComplexSmartFleeEntity::CreateNextSubTask` | `src/Tasks/TaskTypes/TaskComplexFlee.cpp` | Task/TaskFlee.cpp:503 |
| 311 | `0x691db0` | 72 | 80.6% | `CTaskComplexGoToPointAndStandStillTimed::~CTaskComplexGoToPointAndStandStillTimed` | `src/Tasks/TaskTypes/TaskGoToPoint.cpp` |  |
| 312 | `0x705640` | 72 | 23.6% | `CTrainNode::Func_705640` | `src/Entity/Vehicle/TrainNode.cpp` |  |
| 313 | `0x41d900` | 73 | 46.6% | `Func_41d900` | `src/Entity/Vehicle/SimpleBikeAI.cpp` |  |
| 314 | `0x4a3000` | 73 | 39.7% | `Func_4a3000` | `src/Fx/CFx.cpp` |  |
| 315 | `0x4cebb0` | 73 | 11.0% | `CBaseModelInfo::SetColModel` | `src/Models/BaseModelInfo.cpp` | ModelInfo/BaseModelInfo.cpp:75 |
| 316 | `0x55f850` | 73 | 28.8% | `CMatrixLinkList::AddToList` | `src/Entity/Physical.cpp` |  |
| 317 | `0x63efa0` | 73 | 17.8% | `UseGunAnimFinishCB` | `src/Tasks/TaskTypes/TaskSimpleUseGun.cpp` |  |
| 318 | `0x6e40f0` | 73 | 38.4% | `CBike::GetComponentWorldPosition` | `src/Entity/Vehicle/BikeControl.cpp` | Vehicles/Bike.cpp:395 |
| 319 | `0x4505c0` | 74 | 12.2% | `COnscreenTimer::AddClock` | `src/World/OnscreenTimer.cpp` | Control/onsctime.cpp:167 |
| 320 | `0x4d0f40` | 74 | 23.0% | `SwapAtomicCB_4d0f40` | `src/Models/ModelInfoClasses.cpp` |  |
| 321 | `0x63bc20` | 74 | 52.7% | `CTaskSimpleDuck::IsTaskInUseByOtherTasks` | `src/Tasks/TaskTypes/TaskSimpleFightCombo.cpp` |  |
| 322 | `0x675620` | 74 | 85.1% | `Func_675620` | `src/Entity/Vehicle/CarEnterExit.cpp` |  |
| 323 | `0x70bab0` | 74 | 39.2% | `CVehicle::SetUpDriver` | `src/Entity/Vehicle/Vehicle.cpp` | Vehicles/Vehicle.cpp:1747 |
| 324 | `0x767400` | 74 | 17.6% | `Func_767400` | `src/render/VisibilityPlugins.cpp` |  |
| 325 | `0x40a060` | 75 | 37.3% | `SetModelIsDeletable_40a060` | `src/streaming/Streaming.cpp` |  |
| 326 | `0x560c30` | 75 | 74.7% | `CPlayerInfo::GetSpeed_Hook` | `src/Entity/Ped/PlayerInfo.cpp` |  |
| 327 | `0x5aa230` | 75 | 41.3% | `InteriorGroup_c::Func_5aa230` | `src/Interior/InteriorGroup.cpp` |  |
| 328 | `0x5fc410` | 75 | 52.0% | `CPed::SetPedDefaultDecisionMaker` | `src/Entity/Ped/PedMovement.cpp` | Peds/Ped.cpp:509 |
| 329 | `0x655200` | 75 | 36.0% | `FindFreeSequence` | `src/Tasks/TaskComplexSequenceSlots.cpp` |  |
| 330 | `0x664ed0` | 75 | 16.0% | `CTaskComplexEnterBoatAsDriver::CreateNextSubTask` | `src/Tasks/TaskTypes/CarTaskDeletingDtorDrafts.cpp` | Task/TaskCar.cpp:1807 |
| 331 | `0x689a10` | 75 | 26.7% | `Func_689a10` | `src/Tasks/TaskTypes/TaskSocialInteractions.cpp` |  |
| 332 | `0x703f50` | 75 | 14.7% | `CTrailer::ResetSuspension` | `src/Entity/Vehicle/Trailer.cpp` | Vehicles/Trailer.cpp:393 |
| 333 | `0x746170` | 75 | 26.7% | `CRealTimeShadowManager::Shutdown` | `src/render/RealTimeShadow.cpp` |  |
| 334 | `0x75cbf0` | 75 | 61.3% | `Func_75cbf0_4f5` | `src/World/Weather.cpp` |  |
| 335 | `0x76d0c0` | 75 | 32.0% | `GetProjectilePos_48df` | `src/Weapon/WeaponProjectiles.cpp` |  |
| 336 | `0x4990c0` | 76 | 85.5% | `RemoveScriptCheckpoint` | `src/Scripts/ScriptSearchLights.cpp` |  |
| 337 | `0x515040` | 76 | 23.7% | `CBugstarMessage::Func_515040` | `src/app/BugstarInterface.cpp` |  |
| 338 | `0x5410b0` | 76 | 64.5% | `CControllerConfig::Func_5410b0` | `src/platform/ControllerConfig.cpp` |  |
| 339 | `0x5a1e20` | 76 | 51.3% | `Func_5a1e20` | `src/menu/Radar.cpp` |  |
| 340 | `0x63a540` | 76 | 39.5% | `CTaskSimplePlayHandSignalAnim::~CTaskSimplePlayHandSignalAnim` | `src/Tasks/TaskTypes/TaskAnimations.cpp` |  |
| 341 | `0x5510e0` | 77 | 67.5% | `CPad::GetEnterTargeting` | `src/platform/Pad.cpp` | Core/Pad.cpp:1952 |
| 342 | `0x694fd0` | 77 | 83.1% | `CTaskComplexGoToPointAnyMeans::~CTaskComplexGoToPointAnyMeans` | `src/Tasks/TaskTypes/TaskComplexWander.cpp` |  |
| 343 | `0x6bfb90` | 77 | 18.2% | `CTaskSimplePutDownEntity::~CTaskSimplePutDownEntity` | `src/Tasks/TaskTypes/TaskSimpleHoldEntity.cpp` |  |
| 344 | `0x41b180` | 78 | 76.9% | `Func_41b180` | `src/Collision/ColStore.cpp` |  |
| 345 | `0x4b1ef0` | 78 | 37.2% | `CFxSystem::Exit` | `src/Fx/FxSystem.cpp` |  |
| 346 | `0x5f1290` | 78 | 38.5% | `Func_5f1290` | `src/save/SaveGame.cpp` |  |
| 347 | `0x6173e0` | 78 | 26.9% | `AddPedGroup` | `src/Entity/Ped/PedIK.cpp` |  |
| 348 | `0x6758b0` | 78 | 69.2% | `Func_6758b0` | `src/Entity/Vehicle/CarEnterExit.cpp` |  |
| 349 | `0x465600` | 79 | 63.3% | `CTaskComplexWanderCop::~CTaskComplexWanderCop` | `src/Tasks/TaskTypes/TaskComplexWanderCop.cpp` |  |
| 350 | `0x4b9f80` | 79 | 36.7% | `CEventEscalator::AffectsPed` | `src/Events/CEventPlayerCommandToGroupAttack.cpp` | Event/Events.cpp:4076 |
| 351 | `0x4e08b0` | 79 | 63.3% | `RpAnimBlendClumpGetMainPartialAssociation` | `src/Animation/AnimBlendAggregate.cpp` |  |
| 352 | `0x5f46b0` | 79 | 77.2% | `Func_5f46b0` | `src/render/CustomPipelines.cpp` |  |
| 353 | `0x65a490` | 79 | 26.6% | `CTaskComplexDieInCar::CreateNextSubTask` | `src/Tasks/TaskTypes/TaskComplexUseMobilePhone.cpp` | Task/TaskBasic.cpp:483 |
| 354 | `0x6a11e0` | 79 | 29.1% | `Func_6a11e0` | `src/Tasks/TaskTypes/TaskInterior.cpp` |  |
| 355 | `0x6a13d0` | 79 | 13.9% | `Func_6a13d0` | `src/Tasks/TaskTypes/TaskInterior.cpp` |  |
| 356 | `0x6a15f0` | 79 | 30.4% | `Func_6a15f0` | `src/Tasks/TaskTypes/TaskInterior.cpp` |  |
| 357 | `0x404ba0` | 80 | 15.0% | `FindIplSlot` | `src/streaming/IplStore.cpp` |  |
| 358 | `0x405810` | 80 | 26.2% | `RemoveUnneededIpls_405810` | `src/streaming/IplStore.cpp` |  |
| 359 | `0x41bbb0` | 80 | 26.2% | `RemoveUnusedCollision` | `src/Collision/ColStore.cpp` |  |
| 360 | `0x5fb1d0` | 80 | 96.2% | `CPed::CanBeRemoved` | `src/Entity/Ped/PedMethods.cpp` |  |
| 361 | `0x60ba00` | 80 | 80.0% | `CPedShelterAttractor::ComputeAttractPos` | `src/Entity/Ped/PedAttractor.cpp` | Peds/PedAttractor.cpp:559 |
| 362 | `0x69daf0` | 80 | 97.5% | `CTaskComplexFollowNodeRoute::Func_69daf0` | `src/Tasks/TaskTypes/TaskComplexWander.cpp` |  |
| 363 | `0x6c7c10` | 80 | 50.0% | `Func_6c7c10` | `src/Entity/Ped/Formation.cpp` |  |
| 364 | `0x468a80` | 81 | 25.9% | `CStuckCarCheck::RemoveCarFromCheck` | `src/Entity/Vehicle/StuckCarCheck.cpp` | Control/script.cpp:1085 |
| 365 | `0x493a90` | 81 | 81.5% | `CEventLeaderEnteredCarAsDriver::~CEventLeaderEnteredCarAsDriver` | `src/Events/CEventLeaderEnteredCarAsDriverAccessors.cpp` |  |
| 366 | `0x57c160` | 81 | 18.5% | `Func_57c160` | `src/Entity/Ped/PursuitCopJoin.cpp` |  |
| 367 | `0x5b3880` | 81 | 55.6% | `Func_5b3880` | `src/Breakable/BreakManager.cpp` |  |
| 368 | `0x63f8d0` | 81 | 46.9% | `CTaskSimpleBeKickedOnGround::MakeAbortable` | `src/Tasks/TaskTypes/TaskSimpleBeKickedOnGround.cpp` | Task/TaskAttack.cpp:3351 |
| 369 | `0x66e960` | 81 | 48.1% | `Func_66e960` | `src/Tasks/TaskTypes/CarTaskDoorStatesAndExit.cpp` |  |
| 370 | `0x6a1420` | 81 | 56.8% | `CTaskInteriorSitAtDesk::~CTaskInteriorSitAtDesk` | `src/Tasks/TaskTypes/TaskInterior.cpp` |  |
| 371 | `0x6cc7e0` | 81 | 85.2% | `Func_6cc7e0` | `src/menu/Text.cpp` |  |
| 372 | `0x71df70` | 81 | 64.2% | `IsVehiclePointerValid` | `src/Entity/Vehicle/Vehicle.cpp` |  |
| 373 | `0x74ed20` | 81 | 27.2% | `Func_74ed20` | `src/render/MarkerRecords.cpp` |  |
| 374 | `0x766640` | 81 | 25.9% | `FreeTextureDictionaryPool` | `src/streaming/TxdStore.cpp` |  |
| 375 | `0x41bc10` | 82 | 24.4% | `LoadAllCollision_41bc10` | `src/Collision/ColStore.cpp` |  |
| 376 | `0x424ea0` | 82 | 35.4% | `Func_424ea0` | `src/Entity/Vehicle/CarCtrl.cpp` |  |
| 377 | `0x49f280` | 82 | 58.5% | `CTaskComplexBeCop::~CTaskComplexBeCop` | `src/Tasks/TaskTypes/TaskComplexBeCop.cpp` |  |
| 378 | `0x4b9910` | 82 | 15.9% | `CEventGunShotWhizzedBy::~CEventGunShotWhizzedBy` | `src/Events/CEventGunShotWhizzedBy.cpp` |  |
| 379 | `0x560c80` | 82 | 87.8% | `CPlayerInfo::GetPos` | `src/Entity/Ped/PlayerInfo.cpp` | Core/player.cpp:1058 |
| 380 | `0x5cd490` | 82 | 18.3% | `LoadColBounds` | `src/Collision/ColAccel.cpp` |  |
| 381 | `0x5f5190` | 82 | 80.5% | `EnvMatCopy` | `src/render/CustomPipelines.cpp` |  |
| 382 | `0x5fb600` | 82 | 48.8% | `CPed::GetBikeRidingSkill` | `src/Entity/Ped/PedMethods.cpp` | Peds/Ped.cpp:3411 |
| 383 | `0x699480` | 82 | 48.8% | `CTaskComplexWander::~CTaskComplexWander` | `src/Tasks/TaskTypes/TaskComplexWander.cpp` |  |
| 384 | `0x6c0290` | 82 | 43.9% | `CTaskSimpleDuck::~CTaskSimpleDuck` | `src/Tasks/TaskTypes/TaskSimpleHoldEntity.cpp` |  |
| 385 | `0x405210` | 83 | 19.3% | `RemoveRelatedIpls` | `src/streaming/IplStore.cpp` |  |
| 386 | `0x46ff70` | 83 | 81.9% | `CTaskSimpleCarDriveTimed::ProcessPed` | `src/Scripts/ScriptBrainsAndTaskHelpers.cpp` |  |
| 387 | `0x682a50` | 83 | 27.7% | `CTaskComplexPresentIDToCop::CreateNextSubTask` | `src/Tasks/TaskTypes/TaskEmergencyServices.cpp` | Task/TaskEmergencyServices.cpp:566 |
| 388 | `0x6931e0` | 83 | 47.0% | `CTaskComplexFollowNodeRoute::GetNextWaypoint` | `src/Tasks/TaskTypes/TaskComplexWander.cpp` | Task/TaskGoTo.cpp:1687 |
| 389 | `0x695430` | 83 | 81.9% | `CTaskComplexGotoDoorAndOpen::~CTaskComplexGotoDoorAndOpen` | `src/Tasks/TaskTypes/TaskComplexWander.cpp` |  |
| 390 | `0x6c09d0` | 83 | 50.6% | `CTaskSimpleDuckWhileShotsWhizzing::~CTaskSimpleDuckWhileShotsWhizzing` | `src/Tasks/TaskTypes/TaskSimpleHoldEntity.cpp` |  |
| 391 | `0x6cab70` | 83 | 57.8% | `CTaskAllocatorPlayerCommandAttack::ProcessGroup` | `src/Tasks/TaskAllocator.cpp` | Task/TaskAllocator/taskallocator.cpp:276 |
| 392 | `0x4259e0` | 84 | 7.1% | `CPlaceable::SetPosnV` | `src/Entity/Vehicle/CarCtrl.cpp` |  |
| 393 | `0x5fc130` | 84 | 92.9% | `CPed::Func_5fc130` | `src/Entity/Ped/PedMethods.cpp` |  |
| 394 | `0x623aa0` | 84 | 33.3% | `Func_623aa0` | `src/Entity/Ped/PedIntelligenceProcess.cpp` |  |
| 395 | `0x71d280` | 84 | 33.3% | `2CVehicle::~2CVehicle` | `src/Entity/Vehicle/Vehicle.cpp` |  |
| 396 | `0x413790` | 85 | 56.5% | `IsWheelEntity_413790` | `src/Collision/CollisionTests.cpp` |  |
| 397 | `0x465030` | 85 | 36.5% | `AddToListA` | `src/World/Restart.cpp` |  |
| 398 | `0x465080` | 85 | 36.5% | `AddToListB` | `src/World/Restart.cpp` |  |
| 399 | `0x600030` | 85 | 89.4% | `CPed::IsPointerValid` | `src/Entity/Ped/Ped.cpp` | Peds/Ped.cpp:4281 |
| 400 | `0x6016a0` | 85 | 81.2% | `CPed::Func_6016a0` | `src/Entity/Ped/Ped.cpp` |  |
| 401 | `0x653800` | 85 | 64.7% | `CTaskComplexSitDownThenIdleThenStandUp::ControlSubTask` | `src/Tasks/TaskTypes/TaskSimpleStandUp.cpp` | Task/TaskBasic.cpp:1209 |
| 402 | `0x675900` | 85 | 30.6% | `Func_675900` | `src/Entity/Vehicle/CarEnterExit.cpp` |  |
| 403 | `0x732ea0` | 85 | 65.9% | `Func_732ea0` | `src/Entity/Vehicle/LicensePlates.cpp` |  |
| 404 | `0x45f500` | 86 | 19.8% | `Func_45f500` | `src/World/Replay.cpp` |  |
| 405 | `0x4b9a70` | 86 | 48.8% | `CEventSeenPanickedPed::~CEventSeenPanickedPed` | `src/Events/CEventSeenPanickedPed.cpp` |  |
| 406 | `0x4d92f0` | 86 | 27.9% | `CAnimBlendAssociation::~CAnimBlendAssociation` | `src/Animation/AnimBlendAssociation.cpp` |  |
| 407 | `0x5617d0` | 86 | 91.9% | `CPlayerInfo::BlowUpRCBuggy` | `src/Entity/Ped/PlayerInfo.cpp` | Core/player.cpp:1383 |
| 408 | `0x568440` | 86 | 17.4% | `CQuadTreeNode::GetAllMatchingPos` | `src/Collision/QuadTree.cpp` |  |
| 409 | `0x606ef0` | 86 | 82.6% | `CPedAttractorManager::Func_606ef0` | `src/Entity/Ped/PedAttractor.cpp` |  |
| 410 | `0x691ea0` | 86 | 15.1% | `CTaskComplexGoToPointAiming::Func_691ea0` | `src/Tasks/TaskTypes/TaskGoToPoint.cpp` |  |
| 411 | `0x4a09d0` | 87 | 92.0% | `Func_4a09d0` | `src/Fx/NameToKey.cpp` |  |
| 412 | `0x4a3130` | 87 | 98.9% | `IsGlassBreakable` | `src/Fx/CFx.cpp` |  |
| 413 | `0x4b2f70` | 87 | 96.6% | `CEventGroup::HasScriptCommandOfTaskType` | `src/Events/CEventGroup.cpp` | Event/EventGroup.cpp:261 |
| 414 | `0x567ec0` | 87 | 4.6% | `CPtrList::Flush` | `src/Core/Pools.cpp` |  |
| 415 | `0x59cbf0` | 87 | 55.2% | `CdStreamRead` | `src/menu/LoadingScreen.cpp` |  |
| 416 | `0x5b9e10` | 87 | 56.3% | `IsValidPoolObject_5b9e10` | `src/Plant/ProcObjectMan.cpp` |  |
| 417 | `0x664390` | 87 | 69.0% | `CTaskComplexDragPedFromCar::ControlSubTask` | `src/Tasks/TaskTypes/DragPedFromCarTasks.cpp` | Task/TaskCar.cpp:1329 |
| 418 | `0x669050` | 87 | 36.8% | `CTaskComplexScreamInCarThenLeave::CreateNextSubTask` | `src/Tasks/TaskTypes/CarDriveEnterLeaveTasks.cpp` | Task/TaskCar.cpp:2649 |
| 419 | `0x6f8990` | 87 | 50.6% | `CAutomobile::Func_6f8990` | `src/Entity/Vehicle/HandlingMgr.cpp` |  |
| 420 | `0x757ee0` | 87 | 48.3% | `CSprite2d::Func_757ee0` | `src/render/Sprite2d.cpp` |  |
| 421 | `0x4a6dd0` | 88 | 21.6% | `CFx::Func_4a6dd0` | `src/Fx/CFx.cpp` |  |
| 422 | `0x4a71a0` | 88 | 21.6% | `CFx::Func_4a71a0` | `src/Fx/CFx.cpp` |  |
| 423 | `0x4d55a0` | 88 | 25.0% | `RemoveRasterFromList` | `src/render/RasterTracking.cpp` |  |
| 424 | `0x5b4850` | 88 | 14.8% | `CBreakObject::Func_5b4850` | `src/Breakable/BreakManager.cpp` |  |
| 425 | `0x5bc170` | 88 | 79.5% | `Func_5bc170` | `src/Entity/Ped/Clothes.cpp` |  |
| 426 | `0x612990` | 88 | 64.8% | `Func_612990` | `src/Entity/Ped/PedGroupTaskAllocation.cpp` |  |
| 427 | `0x638080` | 88 | 53.4% | `Func_638080` | `src/Entity/Ped/PedSlots.cpp` |  |
| 428 | `0x64cec0` | 88 | 15.9% | `CTaskComplexKillPedOnFootStealth::CreateNextSubTask` | `src/Tasks/TaskTypes/TaskComplexKillPedOnFootStealth.cpp` | Task/TaskAttack.cpp:4443 |
| 429 | `0x498e40` | 89 | 87.6% | `MoveSearchLightToEntity` | `src/Scripts/ScriptSearchLights.cpp` |  |
| 430 | `0x4d37b0` | 89 | 61.8% | `CVehicleModelInfo::SetupPlate_4d37b0` | `src/Models/VehicleModelInfo.cpp` |  |
| 431 | `0x6ca120` | 89 | 59.6% | `CTaskAllocatorKillThreatsBasic::~CTaskAllocatorKillThreatsBasic` | `src/Tasks/TaskAllocator.cpp` |  |
| 432 | `0x6ca530` | 89 | 59.6% | `CTaskAllocatorKillThreatsDriveby::~CTaskAllocatorKillThreatsDriveby` | `src/Tasks/TaskAllocator.cpp` |  |
| 433 | `0x451190` | 90 | 94.4% | `Func_451190` | `src/Path/PathFind.cpp` |  |
| 434 | `0x4f5470` | 90 | 61.1% | `CAERadioTrackManager::SetBassEnhanceOnOff` | `src/Audio/Managers/AERadioTrackManager.cpp` | Audio/AERadioTrackManager.cpp:832 |
| 435 | `0x5a7770` | 90 | 73.3% | `Interior_c::~Interior_c` | `src/Interior/Interior.cpp` |  |
| 436 | `0x5b5910` | 90 | 31.1% | `CDummyObject::Func_5b5910` | `src/Entity/Dummy/DummyObject.cpp` |  |
| 437 | `0x65a620` | 90 | 63.3% | `CTaskSimpleTired::ProcessPed` | `src/Tasks/TaskTypes/TaskComplexUseMobilePhone.cpp` | Task/TaskBasic.cpp:859 |
| 438 | `0x680500` | 90 | 25.6% | `CTaskComplexPresentIDToCop::Func_680500` | `src/Tasks/TaskTypes/TaskEmergencyServices.cpp` |  |
| 439 | `0x73b180` | 90 | 46.7% | `Func_73b180` | `src/Breakable/Glass.cpp` |  |
| 440 | `0x759870` | 90 | 28.9% | `MoveRec_759870` | `src/World/Weather.cpp` |  |
| 441 | `0x77b7f0` | 90 | 54.4% | `InitPads` | `src/platform/PlatformHelpers.cpp` |  |
| 442 | `0x40c3e0` | 91 | 35.2% | `SetSpecialCharIsDeletable_40c3e0` | `src/streaming/Streaming.cpp` |  |
| 443 | `0x41bd30` | 91 | 19.8% | `CColPool::~CColPool` | `src/Collision/ColStore.cpp` |  |
| 444 | `0x458260` | 91 | 82.4% | `Func_458260` | `src/World/PhoneBooth.cpp` |  |
| 445 | `0x4993c0` | 91 | 75.8% | `Func_4993c0` | `src/Scripts/ScriptSearchLightTests.cpp` |  |
| 446 | `0x4d93c0` | 91 | 44.0% | `CAnimBlendAssociation::~CAnimBlendAssociation` | `src/Animation/AnimBlendAggregate.cpp` |  |
| 447 | `0x5474a0` | 91 | 49.5% | `Func_5474a0` | `src/Models/ModelFileLoad.cpp` |  |
| 448 | `0x5686f0` | 91 | 19.8% | `CQuadTreePool::~CQuadTreePool` | `src/Collision/QuadTree.cpp` |  |
| 449 | `0x5adff0` | 91 | 87.9% | `InteriorManager_c::GetBoundingBox` | `src/Interior/InteriorManager.cpp` | Interiors/InteriorManager.cpp:160 |
| 450 | `0x666e40` | 91 | 89.0% | `CTaskSimpleCarDrive::Func_666e40` | `src/Tasks/TaskTypes/LeaveCarAndDriveTasks.cpp` |  |
| 451 | `0x6a1230` | 91 | 45.1% | `CTaskInteriorLieInBed::~CTaskInteriorLieInBed` | `src/Tasks/TaskTypes/TaskInterior.cpp` |  |
| 452 | `0x757690` | 91 | 54.9% | `DrawRect` | `src/render/DrawRect.cpp` |  |
| 453 | `0x766130` | 91 | 19.8% | `CTxdPool::~CTxdPool` | `src/streaming/TxdStore.cpp` |  |
| 454 | `0x41ad60` | 92 | 13.0% | `CColSphere::IntersectSphere` | `src/Collision/ColModel.cpp` | Collision/ColSphere.cpp:101 |
| 455 | `0x4b3130` | 92 | 80.4% | `CEventGroup::CopyToPed` | `src/Events/CEventGroup.cpp` |  |
| 456 | `0x4b9dc0` | 92 | 45.7% | `CEventPlayerCommandToGroup::~CEventPlayerCommandToGroup` | `src/Events/CEventPlayerCommandToGroup.cpp` |  |
| 457 | `0x4ba010` | 92 | 44.6% | `CEventDanger::~CEventDanger` | `src/Events/CEventDanger.cpp` |  |
| 458 | `0x4d8f40` | 92 | 63.0% | `CAnimBlendAssociation::~CAnimBlendAssociation` | `src/Animation/AnimBlendAssociation.cpp` |  |
| 459 | `0x5167b0` | 92 | 31.5% | `CIdleCam::Func_5167b0` | `src/Camera/Cam.cpp` |  |
| 460 | `0x547500` | 92 | 42.4% | `FinishLoadClumpFile` | `src/Models/ModelFileLoad.cpp` |  |
| 461 | `0x5f7210` | 92 | 37.0% | `Func_5f7210` | `src/Plant/PlantRecords.cpp` |  |
| 462 | `0x606980` | 92 | 55.4% | `CPedAttractor::IsRegisteredWithPed` | `src/Entity/Ped/PedAttractor.cpp` | Peds/PedAttractor.cpp:236 |
| 463 | `0x654450` | 92 | 14.1% | `IsSunbathingWeather` | `src/Tasks/TaskTypes/TaskComplexSunbathe.cpp` |  |
| 464 | `0x66ba00` | 92 | 79.3% | `CTaskSimpleCarWaitToSlowDown::~CTaskSimpleCarWaitToSlowDown` | `src/Tasks/TaskTypes/CarTaskDoorStatesAndExit.cpp` |  |
| 465 | `0x693180` | 92 | 82.6% | `CTaskComplexFollowNodeRoute::GetLastWaypoint` | `src/Tasks/TaskTypes/TaskComplexWander.cpp` | Task/TaskGoTo.cpp:1678 |
| 466 | `0x43cd50` | 93 | 82.8% | `Func_43cd50` | `src/Entity/Ped/Conversations.cpp` |  |
| 467 | `0x567f20` | 93 | 7.5% | `CPtrListDouble::Flush` | `src/Core/Pools.cpp` |  |
| 468 | `0x57ad50` | 93 | 47.3% | `CCurrentVehicle::Process` | `src/Entity/Ped/Wanted.cpp` | Core/user.cpp:122 |
| 469 | `0x5bc920` | 93 | 40.9% | `Func_5bc920` | `src/Entity/Ped/Clothes.cpp` |  |
| 470 | `0x6848f0` | 93 | 97.8% | `CTaskComplexFleeShooting::MakeAbortable` | `src/Tasks/TaskTypes/TaskComplexFlee.cpp` | Task/TaskFlee.cpp:603 |
| 471 | `0x68cf60` | 93 | 20.4% | `CTaskGangHasslePed::CreateNextSubTask` | `src/Tasks/TaskTypes/TaskSocialInteractions.cpp` | Task/TaskGangs.cpp:1888 |
| 472 | `0x407660` | 94 | 93.6% | `CStreamingInfo::AddToList` | `src/streaming/Streaming.cpp` | Renderer/streaming.cpp:176 |
| 473 | `0x479fe0` | 94 | 69.1% | `InitScriptRecords` | `src/Tasks/TaskTypes/TaskSimpleSetCharIgnoreWeaponRangeFlag.cpp` |  |
| 474 | `0x546eb0` | 94 | 7.4% | `CEntryInfoList::Flush` | `src/World/EntryInfoNode.cpp` | Core/EntryInfoList.cpp:15 |
| 475 | `0x5d4ad0` | 94 | 60.6% | `CAECollisionAudioEntity::Initialise` | `src/Audio/AudioInitialise.cpp` | Audio/AudioEngineInit_overlay.cpp:442 |
| 476 | `0x63a180` | 94 | 63.8% | `Func_63a180` | `src/Tasks/TaskTypes/TaskAnimations.cpp` |  |
| 477 | `0x6c60f0` | 94 | 60.6% | `CTaskComplexReactToGunAimedAt::~CTaskComplexReactToGunAimedAt` | `src/Tasks/TaskTypes/TaskComplexInvestigateDeadPed.cpp` |  |
| 478 | `0x41dbf0` | 95 | 93.7% | `CPlaceable::GetForward` | `src/Entity/Vehicle/SimpleBikeAI.cpp` |  |
| 479 | `0x4428b0` | 95 | 31.6% | `RemoveEntryExit` | `src/World/EntryExitManager.cpp` |  |
| 480 | `0x456e00` | 95 | 76.8% | `Func_456e00` | `src/Path/PathFind.cpp` |  |
| 481 | `0x5d2f90` | 95 | 80.0% | `CVehicleStructurePool::~CVehicleStructurePool` | `src/streaming/FileLoader.cpp` |  |
| 482 | `0x5d7ce0` | 95 | 54.7% | `LoadHudTextures` | `src/platform/GameStartup.cpp` |  |
| 483 | `0x6178d0` | 95 | 27.4% | `Func_6178d0` | `src/Entity/Ped/PedIK.cpp` |  |
| 484 | `0x6434c0` | 95 | 34.7% | `CTaskComplexKillPedOnFootMelee::Clone` | `src/Tasks/TaskTypes/TaskComplexKillPedOnFoot.cpp` |  |
| 485 | `0x666800` | 95 | 60.0% | `CTaskComplexLeaveCarAndWander::CreateNextSubTask` | `src/Tasks/TaskTypes/LeaveCarAndDriveTasks.cpp` | Task/TaskCar.cpp:2495 |
| 486 | `0x6ca1f0` | 95 | 26.3% | `CTaskAllocatorKillThreatsBasic::ProcessGroup` | `src/Tasks/TaskAllocator.cpp` | Task/TaskAllocator/taskallocator.cpp:305 |
| 487 | `0x6cb810` | 95 | 91.6% | `ClearPrints` | `src/menu/Text.cpp` |  |
| 488 | `0x6f8470` | 95 | 66.3% | `CHandlingMgr::Func_6f8470` | `src/Entity/Vehicle/HandlingMgr.cpp` |  |
| 489 | `0x732560` | 95 | 4.2% | `GetPlateCharCell_732560` | `src/Entity/Vehicle/LicensePlates.cpp` |  |
| 490 | `0x422240` | 96 | 71.9% | `CPedIntelligence::IncrementAngerAtPlayer` | `src/Entity/Ped/MentalState.cpp` |  |
| 491 | `0x4d2e50` | 96 | 16.7% | `CollectMaterialsCB_4d2e50` | `src/Models/VehicleModelInfo.cpp` |  |
| 492 | `0x6579d0` | 96 | 25.0% | `CTaskComplexUseSequence::CreateFirstSubTask` | `src/Tasks/TaskTypes/TaskComplexUseMobilePhone.cpp` | Task/TaskBasic.cpp:3931 |
| 493 | `0x6ce140` | 96 | 26.0% | `CAutomobile::SetupModelNodes` | `src/Entity/Vehicle/AutomobileHydraulics.cpp` | Vehicles/Automobile.cpp:374 |
| 494 | `0x71bb30` | 96 | 89.6% | `CVehicle::DoHeadLightReflection` | `src/Entity/Vehicle/Vehicle.cpp` | Vehicles/Vehicle.cpp:6679 |
| 495 | `0x7771e0` | 96 | 35.4% | `GetWeaponInfo_7771e0` | `src/Weapon/WeaponEffects.cpp` |  |
| 496 | `0x5a7080` | 97 | 35.1% | `Interior_c::GetTileCentre` | `src/Interior/Interior.cpp` | Interiors/Interior.cpp:1088 |
| 497 | `0x63a2c0` | 97 | 40.2% | `CTaskSimpleRunTimedAnim::~CTaskSimpleRunTimedAnim` | `src/Tasks/TaskTypes/TaskAnimations.cpp` |  |
| 498 | `0x65efe0` | 97 | 55.7% | `CTaskComplexStealCar::~CTaskComplexStealCar` | `src/Tasks/TaskTypes/CarDriveEnterLeaveTasks.cpp` |  |
| 499 | `0x70a9c0` | 97 | 17.5% | `CVehicle::GetRemapIndex` | `src/Entity/Vehicle/VehicleRender.cpp` | Vehicles/Vehicle.cpp:441 |
| 500 | `0x744c00` | 97 | 62.9% | `CShadowCamera::SetFrameFrom` | `src/render/RealTimeShadow.cpp` |  |
| 501 | `0x758050` | 97 | 51.5% | `CSprite2d::Func_758050` | `src/render/Sprite2d.cpp` |  |
| 502 | `0x4d5e30` | 98 | 44.9% | `CheckDepthSurfaceFormat` | `src/render/RasterTracking.cpp` |  |
| 503 | `0x4d5f40` | 98 | 44.9% | `CheckDepthTextureFormat` | `src/render/RasterTracking.cpp` |  |
| 504 | `0x4d9350` | 98 | 81.6% | `CAnimBlendAssociation::~CAnimBlendAssociation` | `src/Animation/AnimBlendAssociation.cpp` |  |
| 505 | `0x63a250` | 98 | 42.9% | `CTaskSimpleRunTimedAnim::~CTaskSimpleRunTimedAnim` | `src/Tasks/TaskTypes/TaskAnimations.cpp` |  |
| 506 | `0x6ccf90` | 98 | 34.7% | `CData::Load` | `src/menu/GxtTables.cpp` | Text/text.cpp:149 |
| 507 | `0x763e50` | 98 | 39.8% | `Func_763e50` | `src/RenderWare/D3DResourceSystem.cpp` |  |
| 508 | `0x767140` | 98 | 48.0% | `TestClumpVisibility` | `src/render/VisibilityPlugins.cpp` |  |
| 509 | `0x4d6190` | 99 | 26.3% | `CheckFormatForType_4d6190` | `src/render/RasterTracking.cpp` |  |
| 510 | `0x51b4e0` | 99 | 88.9% | `CIdleCam::GetLookAtPositionOnTarget` | `src/Camera/Camera.cpp` | Core/Camera.cpp:2591 |
| 511 | `0x691e10` | 99 | 66.7% | `CTaskComplexGoToPointAndStandStillTimed::MakeAbortable` | `src/Tasks/TaskTypes/TaskGoToPoint.cpp` | Task/TaskGoTo.cpp:550 |
| 512 | `0x69d180` | 99 | 46.5% | `CTaskComplexWanderProstitute::~CTaskComplexWanderProstitute` | `src/Tasks/TaskTypes/TaskComplexWander.cpp` |  |
| 513 | `0x6a5a30` | 99 | 40.4% | `CTaskSimpleClimb::StartSpeech` | `src/Tasks/TaskTypes/TaskGetUp.cpp` | Task/TaskJumpFall.cpp:1969 |
| 514 | `0x6ca600` | 99 | 23.2% | `CTaskAllocatorKillThreatsDriveby::ProcessGroup` | `src/Tasks/TaskAllocator.cpp` | Task/TaskAllocator/taskallocator.cpp:570 |
| 515 | `0x719df0` | 99 | 76.8% | `CVehicle::GetTowHitchPos` | `src/Entity/Vehicle/Vehicle.cpp` | Vehicles/Vehicle.cpp:5302 |
| 516 | `0x719e60` | 99 | 76.8% | `CVehicle::GetTowBarPos` | `src/Entity/Vehicle/Vehicle.cpp` | Vehicles/Vehicle.cpp:5313 |
| 517 | `0x761c50` | 99 | 66.7% | `ReplaceGeometryMaterial_761c50` | `src/RenderWare/RwHelpers.cpp` |  |
