# Frame-rate-dependent logic (port)

The original PC game was tuned for its frame limiter (about 30 fps, time step 50/30). Code that changes state by a
fixed amount per frame, counts frames as time, or rolls a random chance every frame runs up to 5.5x faster or more
often at the port's 120-165 fps. Each finding below gets validated before it is patched (port-only, `#ifdef GTA_PORT`,
scaled to the 30 fps step so 30 fps is unchanged).

Found by a read-only scan of `src/` on 2026-12-20 (one agent per area; brief in `brief.md`).

## Status values
- `FOUND`: reported by the scan, not checked yet.
- `VALID`: checked: the original asm has the same per-frame, unscaled code, and the function runs every frame.
- `REJECTED: <why>`: not a bug (already scaled, not per frame, or a decompilation error to fix on main instead).
- `MAIN-BUG: <why>`: our source differs from the original; fix on main, not with a port scale.
- `FIXED <commit>`: patched.

## Already fixed before the scan
Particles added by game code (FxEmitter_c::AddParticle gate), swim stroke speed, coasting wheel drag, HUD flashes.

## Index (by impact)
| ID | Impact | Site | Status |
|---|---|---|---|
| [W1](world.md) | HIGH | src/World/Weather.cpp:1373 WaterCannonsUpdate (0x75c8c0) (+ Update_OncePerFrame 0x75c770 line 1330) | FIXED cc9802ba |
| [T1](tasks.md) | HIGH | src/Tasks/TaskManager.cpp:171-175 CTaskSimpleInAir::ProcessPed (0x6ac750) | FIXED cc9802ba |
| [S1](scripts-audio-menu.md) | HIGH | src/Scripts/ScriptSearchLightTests.cpp:116 ProcessAllSearchLights (0x4994b0) | FIXED cc9802ba |
| [S2](scripts-audio-menu.md) | HIGH | src/Scripts/TheScripts.cpp:5605 ProcessCommands800To899 case 0x34e SLIDE_OBJECT (0x4867a0) | FIXED cc9802ba |
| [S3](scripts-audio-menu.md) | HIGH | src/Scripts/TheScripts.cpp:~5540 ProcessCommands800To899 case 0x34d ROTATE_OBJECT (0x4867a0) | FIXED cc9802ba |
| [P1](peds.md) | HIGH | src/Entity/Ped/PlayerPedInfo.cpp:78 CPlayerPed::HandlePlayerBreath (0x627620) | FIXED cc9802ba |
| [P2](peds.md) | HIGH | src/Entity/Ped/PlayerInfo.cpp:1005 CPlayerInfo::Process (0x5626e0), upside-down car check | FIXED cc9802ba |
| [P3](peds.md) | HIGH | src/Entity/Physical.cpp:1193 CPhysical::ApplyAirResistance (0x555b90) | FIXED cc9802ba |
| [P4](peds.md) | HIGH | src/Weapon/WeaponProjectiles.cpp:4533 CWeapon::Fire (0x775590), continuous weapons | FIXED cc9802ba |
| [P5](peds.md) | HIGH | src/Weapon/WeaponProjectiles.cpp:1155 and :1176 UpdateExplosions_76a6d0 (0x76a6d0) | FIXED cc9802ba |
| [V1](vehicles.md) | HIGH | src/Entity/Vehicle/Automobile.cpp:1355 CAutomobile::ProcessCarOnFireAndExplode (0x6d5000) | FIXED cc9802ba |
| [V2](vehicles.md) | HIGH | src/Entity/Vehicle/Vehicle.cpp:3753 CVehicle::ProcessSirenAndHorn (0x71ab90) | FIXED cc9802ba |
| [C1](camera-render.md) | HIGH | src/Fx/FireUpdate.cpp:184 CFire::ProcessFire (0x54a290) | FIXED cc9802ba |
| [C2](camera-render.md) | HIGH | src/Fx/Fire.cpp:252 UpdateFireGridCell (0x549960) | FIXED cc9802ba |
| [V3](vehicles.md) | MED-HIGH | src/Entity/Vehicle/Buoyancy.cpp:68 CBuoyancy::CalcBuoyancyForce (0x6f6b60) | FIXED cc9802ba |
| [T2](tasks.md) | MED-HIGH | src/Tasks/TaskTypes/TaskComplexPartner.cpp:750 CTaskComplexPartner::ControlSubTask (0x6b0670) | FIXED cc9802ba |
| [T3](tasks.md) | MED-HIGH | src/Tasks/TaskTypes/TaskSimpleFightingControl.cpp:145 CTaskSimpleFightingControl::ProcessPed (0x64b320) | FIXED cc9802ba |
| [V5](vehicles.md) | MED-HIGH | src/Entity/Vehicle/Automobile.cpp:1923 CAutomobile::ProcessBuoyancyInWater (caller ProcessBuoyancy 0x6d6d70) | FIXED cc9802ba |
| [W2](world.md) | MED | src/World/Weather.cpp:1096 CWaterCannon::PushPeds (0x75ba00), called every 4th frame (line 1393) | FIXED 716448e2 |
| [W3](world.md) | MED | src/Breakable/BreakManager.cpp:314 CBreakManager::Update (0x5b5130) (dead copy 0x5b4cc0 line 233) | FIXED 716448e2 |
| [W4](world.md) | MED | src/World/Weather.cpp:1807 UpdateWeather lightning (0x75df20) | FIXED 716448e2 |
| [W5](world.md) | MED | src/World/Weather.cpp:1606 RenderRainStreaks (0x75d610) | FIXED 716448e2 |
| [W6](world.md) | MED | src/World/Replay.cpp:2350 Func_464d40 / PlayBackThisFrame (0x464d40 / 0x463c50), from UpdateReplay 0x464da0 | FIXED 716448e2 |
| [T4](tasks.md) | MED | src/Tasks/TaskTypes/TaskComplexKillPedOnFoot.cpp:2340-2352 CTaskSimpleFightingControl::CalcMoveCommand (0x644e20) | FIXED 716448e2 |
| [T5](tasks.md) | MED | src/Tasks/TaskTypes/TaskComplexCopInCar.cpp:317 and :345 CTaskComplexCopInCar::ControlSubTask (0x6bda60) | FIXED 716448e2 |
| [T6](tasks.md) | MED | src/Tasks/TaskTypes/TaskGoToPoint.cpp:339 CTaskComplexGoToPointAiming::ControlSubTask (0x6921d0) | FIXED 716448e2 |
| [T7](tasks.md) | MED | src/Tasks/TaskTypes/TaskComplexGangFollower.cpp:184, 203, 234, 256, 265 CTaskComplexGangFollower::ControlSubTask (0x68b4e0); TaskSocialInteractions.cpp:952-1010 CTaskComplexGangLeader::ControlSubTask (0x68add0); TaskSocialInteractions.cpp:747 CTaskGangHasslePed::ControlSubTask (0x688820); TaskSocialInteractions.cpp:879 CTaskComplexStareAtPed::ControlSubTask (0x688e00); TaskGangHassleVehicle.cpp:173, 195, 205 CTaskGangHassleVehicle::ControlSubTask (0x68c370) | FIXED 716448e2 |
| [S4](scripts-audio-menu.md) | MED | src/Scripts/ScriptManager.cpp:704 ProcessScripts (0x46ef30) | FIXED 716448e2 |
| [S5](scripts-audio-menu.md) | MED | src/Scripts/RunningScriptCommands1400.cpp:301 case 0x5a2 (0x4943c0) and src/Scripts/RunningScriptCommands2000.cpp:222 case 0x7db (0x477b70) | FIXED 716448e2 |
| [S7](scripts-audio-menu.md) | MED | src/Audio/Entities/AEGlobalWeaponAudioEntity.cpp:196 and :207 ambience update (0x4e9d60 unit; ambience fn noted as 0x513970) | FIXED 716448e2 |
| [S8](scripts-audio-menu.md) | MED | src/Audio/Entities/AEPedSpeechAudioEntity.cpp:1600 AddSayEvent (0x4f1760) | FIXED 716448e2 |
| [S9](scripts-audio-menu.md) | MED | src/Audio/Entities/AEVehicleAudioEntity.cpp:4868-4879 ProcessPlayerVehicleEngine (0x5077b0) | FIXED 716448e2 |
| [S10](scripts-audio-menu.md) | MED | src/Audio/Entities/AEVehicleAudioEntity.cpp:4820/4854/4868/4912/4970/5029 ProcessPlayerVehicleEngine (0x5077b0) | FIXED 716448e2 |
| [S11](scripts-audio-menu.md) | MED | src/Audio/Entities/AEVehicleAudioEntity.cpp:1126 ProcessRainOnVehicle (0x504f70) | FIXED 716448e2 |
| [S12](scripts-audio-menu.md) | MED | src/Audio/Entities/AEVehicleAudioEntity.cpp:1549 GetHornState (0x501c80) + horn timer decrement (src/Entity/Vehicle/Vehicle.cpp:3734 ProcessSirenAndHorn 0x71ab90, src/Entity/Vehicle/BikeControl.cpp:158) | FIXED 716448e2 |
| [P6](peds.md) | MED | src/Entity/Physical.cpp:1387 CPhysical::ApplyFriction (0x5563b0), rigid-body branch | FIXED 716448e2 |
| [P7](peds.md) | MED | src/Weapon/WeaponProjectiles.cpp:1292 UpdateProjectiles (0x76bc90), tear gas | FIXED 716448e2 |
| [P8](peds.md) | MED | src/Entity/Ped/PlayerPedControl.cpp:1083 CPlayerPed::ProcessControl (0x62c1a0), drunk fade | FIXED 716448e2 |
| [P9](peds.md) | MED | src/Entity/Ped/Ped.cpp:2583-2598 CPed::ProcessControl (0x605200), bleeding | FIXED 716448e2 |
| [V6](vehicles.md) | MED | src/Entity/Vehicle/Automobile.cpp:785 CAutomobile::ProcessCarWheelPair (0x6d2c90?) | FIXED 716448e2 |
| [V7](vehicles.md) | MED | src/Entity/Vehicle/Automobile.cpp:3809 CAutomobile::ProcessControl (0x6dfe40) | FIXED 716448e2 |
| [V8](vehicles.md) | MED | src/Entity/Vehicle/Automobile.cpp:366 CAutomobile::PlayCarHorn (0x6d14e0); src/Entity/Vehicle/BikeControl.cpp:331 CBike::PlayCarHorn (0x6e5840); m_hornTimer decrements: Automobile.cpp:3921, 4398, 4984 (ReduceHornCounter 0x6d05b0), Bike.cpp:488, BikeControl.cpp:158/1503 | FIXED 716448e2 |
| [V10](vehicles.md) | MED | src/Entity/Vehicle/Heli.cpp:991 and :1250 SendDownSwat (0x6fb260) / CHeli::PreRender (0x6fb920) | FIXED 716448e2 |
| [V11](vehicles.md) | MED | src/Entity/Vehicle/Heli.cpp:948 SendDownSwat (0x6fb260) | FIXED 716448e2 |
| [V13](vehicles.md) | MED | src/Entity/Vehicle/Automobile.cpp:1320 CAutomobile::ProcessCarOnFireAndExplode (0x6d5000) | FIXED 716448e2 |
| [V14](vehicles.md) | MED | src/Entity/Vehicle/Boat.cpp:519 CBoat::ProcessControlInputs (0x6f1a00) | FIXED 716448e2 |
| [C3](camera-render.md) | MED | src/Fx/FireUpdate.cpp:199 CFire::ProcessFire (0x54a290) | FIXED 716448e2 |
| [C4](camera-render.md) | MED | src/Fx/FireUpdate.cpp:148 CFire::ProcessFire (0x54a290) | FIXED 716448e2 |
| [C5](camera-render.md) | MED | src/Camera/Camera.cpp:2308 CHandShaker::Process (0x51a240) — twitch chance | FIXED 716448e2 |
| [C6](camera-render.md) | MED | src/Camera/Camera.cpp:2302 CHandShaker::Process (0x51a240) — per-frame random push | FIXED 716448e2 |
| [C7](camera-render.md) | MED | src/Camera/Camera.cpp:14777 CCamera::Process (0x5397c0) | FIXED 716448e2 |
| [V23](vehicles.md) | MED | src/Entity/Vehicle/Transmission.cpp:144 CTransmission::CalcDriveAcceleration (0x70a3d0) | FIXED 716448e2 |
| [T9](tasks.md) | LOW-MED | src/Tasks/TaskTypes/DrivePointRouteAndSeatTasks.cpp:680 CTaskSimpleCarDrive::ProcessPed (0x669290) | FIXED 716448e2 |
| [S13](scripts-audio-menu.md) | LOW-MED | src/Audio/Entities/AEFrontendAudioEntity.cpp:116 AddAudioEvent BULLET_PASS (0x4e8030 unit) | FIXED 716448e2 |
| [P10](peds.md) | LOW-MED | src/Ragdoll/IkMgr.cpp:95 IKChain_c::Func_635630 (0x635630), IK look-at / point chains | FIXED 716448e2 |
| [P12](peds.md) | LOW-MED | src/Entity/Ped/PlayerPedControl.cpp:1336 CPlayerPed::ProcessControl (0x62c1a0), group remark | FIXED 716448e2 |
| [V9](vehicles.md) | LOW-MED | src/Entity/Vehicle/SimpleBikeAI.cpp:1327 (0x41ea40 area) | FIXED 716448e2 |
| [V16](vehicles.md) | LOW-MED | src/Entity/Vehicle/Vehicle.cpp:7398 CVehicle::ProcessBoatControl (0x715e30) | FIXED 716448e2 |
| [V17](vehicles.md) | LOW-MED | src/Entity/Vehicle/Door.cpp:144-170 CDoor::Process (0x6f5ab0) | FIXED 716448e2 |
| [V19](vehicles.md) | LOW-MED | src/Entity/Vehicle/Boat.cpp:953 CBoat::ProcessControl (0x6f2860) | FIXED 716448e2 |
| [V20](vehicles.md) | LOW-MED | src/Entity/Vehicle/CarAISteering.cpp:701 TriggerDogFightMoves (0x42aeb0) | FIXED 716448e2 |
| [C8](camera-render.md) | MED/LOW | src/render/PostEffects.cpp:743 HeatHazeFX (0x740920) | FIXED 716448e2 |
| [C9](camera-render.md) | LOW/MED | src/Camera/Camera.cpp:3761 and :11512 Process_M16_1stPerson (0x51d100) / Process_AimWeapon (0x52ed00) | FIXED 716448e2 |
| [S14](scripts-audio-menu.md) | LOW-MED | src/Audio/Entities/AEVehicleAudioEntity.cpp:2849 JustFinishedAccelerationLoop (0x501830) | FIXED 716448e2 |
| [V4](vehicles.md) | LOW | src/Entity/Vehicle/Vehicle.cpp:8004 CVehicle::UpdateTrailerLink (0x719ed0) | VALID (not patched |
| [V12](vehicles.md) | LOW | src/Entity/Vehicle/AircraftGeneration.cpp:123 PlaneGeneration (0x702200) | VALID (not patched |
| [T8](tasks.md) | LOW | src/Tasks/TaskTypes/TaskComplexPartner.cpp:400 CTaskComplexChat::ControlSubTask (0x6af4f0) | FIXED (batch 3) |
| [T12](tasks.md) | LOW | src/Tasks/TaskManager.cpp:366-373 CTaskSimpleClimb::ProcessPed (0x6aced0) | FIXED (batch 3) |
| [P11](peds.md) | LOW | src/Entity/Ped/PedIK.cpp:1077 CPedIK::Func_619950 (0x619950), arm aim MoveLimb | FIXED (batch 3) |
| [V18](vehicles.md) | LOW | src/Entity/Vehicle/Automobile.cpp:3636-3656 CAutomobile::ProcessControl (0x6dfe40); same in BikeControl.cpp:886, Train.cpp:1484-1490 | FIXED (batch 3) |
| [W7](world.md) | LOW | src/World/TimeCycle.cpp:456 CalcColoursForPoint fog reduction (gFogReduction, 0xc0d060) | FIXED (batch 3) |
| [W8](world.md) | LOW | src/World/Weather.cpp:1580 AddRain gRainAlpha (0x75d000) | FIXED (batch 3) |
| [W9](world.md) | LOW | src/Breakable/Glass.cpp:107 CFallingGlassPane::Update (0x738470) and UpdatePieces (0x738ba0, line 220) | FIXED (batch 3) |
| [W10](world.md) | LOW | src/World/Darkel.cpp:113 CDarkel::DrawMessages (rampage timer) | FIXED (batch 3) |
| [W11](world.md) | LOW | src/Core/Chain.cpp:552 CChain::Update (rope/magnet crane, 0x56da80) and line 684 | FIXED (batch 3) |
| [W12](world.md) | LOW | src/World/Garages.cpp:2346, 2637 CGarage::Update (close checks) | VALID (not patched |
| [T10](tasks.md) | LOW | src/Tasks/TaskTypes/TaskComplexFlee.cpp:610 CTaskComplexFleePoint::ControlSubTask (0x683220); TaskSimpleSitIdle.cpp:66 CTaskSimpleSitIdle::ProcessPed (0x65a780); TaskInterior.cpp:1001 CTaskInteriorSitInChair::ProcessPed (0x6a2250); TaskComplexPartner.cpp:968/975 CTaskComplexBeInCouple::ControlSubTask (0x6b1230); TaskGangHassleVehicle.cpp:161; CarDriveEnterLeaveTasks.cpp:353-357 CTaskSimpleCarDrive::TriggerIK (0x65fcf0) | FIXED (batch 3) |
| [T11](tasks.md) | LOW | src/Tasks/TaskTypes/LeaveCarAndDriveTasks.cpp:115, 135, 141-150 CTaskSimpleCarDrive::HeadTurn (0x666fe0); :202 PlayInCarIdleAnims (0x667220); DrivePointRouteAndSeatTasks.cpp:647 CTaskSimpleCarDrive::ProcessPed (drink anim, `RandomRange(0, 0x3c) == 0xf`) | FIXED (batch 3) |
| [T13](tasks.md) | LOW | src/Tasks/TaskTypes/TaskSimpleSwim.cpp:692, 699, 705 CTaskSimpleSwim::ProcessSwimmingResistance (0x6b7190) | FIXED (batch 3) |
| [T14](tasks.md) | LOW | src/Tasks/TaskTypes/TaskInAirAndJump.cpp:854-866 CTaskSimpleJetPack::DoJetPackEffect (0x6a70c0) | FIXED (batch 3) |
| [T15](tasks.md) | LOW | src/Tasks/TaskTypes/TaskSimpleHoldEntity.cpp:1157-1162 CTaskSimpleHoldEntity::ProcessPed (0x6c2290, pick-up case 0x134) | FIXED (batch 3) |
| [T16](tasks.md) | LOW | src/Tasks/TaskTypes/TaskComplexTrackEntityOffset.cpp:57-61 CTaskComplexTrackEntity::CalcMoveRatio (0x688140) | FIXED (batch 3) |
| [T17](tasks.md) | LOW | src/Tasks/TaskTypes/TaskComplexGangFollower.cpp:141-153 CTaskComplexGangFollower::ControlSubTask; TaskComplexPartner.cpp:1118-1154 CTaskComplexWalkAlongsidePed::ControlSubTask (0x6b1bc0) | FIXED (batch 3) |
| [T18](tasks.md) | LOW | src/Tasks/TaskTypes/TaskComplexKillPedOnFoot.cpp:1192-1195 CTaskSimpleUseGun::ProcessPed (0x64b640); field_38 starts at 0xff (TaskSimpleUseGun.cpp:65) or StartCountDown(frames) | FIXED (batch 3) |
| [T19](tasks.md) | LOW | src/Tasks/TaskTypes/TaskInterior.cpp:545-565 AlignToInfo_6a2850 (inlined in the interior sit/use tasks) | FIXED (batch 3) |
| [T20](tasks.md) | LOW | Timers that convert gTimeStep to integer ms: TaskSimpleChoking.cpp:88, TaskComplexKillPedSubTasks.cpp:309, TaskSocialInteractions.cpp:1714, TaskComplexKillPedOnFoot.cpp:1021 and :2338 | FIXED (batch 3) |
| [S6](scripts-audio-menu.md) | LOW | src/Scripts/RunningScriptCommands1400.cpp:281 case 0x5a1 (0x4943c0) | VALID (not patched |
| [S15](scripts-audio-menu.md) | LOW | src/Audio/Entities/AEVehicleAudioEntity.cpp:318 UpdateGasPedalAudio (0x501890) | FIXED (batch 3) |
| [S16](scripts-audio-menu.md) | LOW | src/Audio/Entities/AEVehicleAudioEntity.cpp:1264 ProcessMovingParts (0x506eb0) | FIXED (batch 3) |
| [S17](scripts-audio-menu.md) | LOW | src/Audio/Entities/AEVehicleAudioEntity.cpp:1234 nitro ratio ProcessNitro (0x506cb0) and :3372/3376/3416/3420 ProcessDummyStateTransition (0x508400) | FIXED (batch 3) |
| [S18](scripts-audio-menu.md) | LOW | src/Audio/Entities/AEGlobalWeaponAudioEntity.cpp:280 and :296 (fog horn states 2/4) | FIXED (batch 3) |
| [S19](scripts-audio-menu.md) | LOW | Per-frame dB fades in sound callbacks (group) | FIXED (batch 3) |
| [S20](scripts-audio-menu.md) | LOW | src/Audio/AEAudioEnvironment.cpp:42 GetDopplerRelativeFrequency (with AESound::SetPosition 0x4fb740) | VALID (not patched |
| [S21](scripts-audio-menu.md) | LOW | src/menu/MenuPages.cpp:564 and :591 HUD clock/counter draw (0x597560 unit) | FIXED (batch 3) |
| [P13](peds.md) | LOW | src/Entity/Object/Object.cpp:1370 CObject::ProcessControl (0x5b9320) | FIXED (batch 3) |
| [P14](peds.md) | LOW | src/Entity/Ped/PedIntelligenceCore.cpp:603 CPedIntelligence::LookAtInterestingEntities (0x61e4c0) | FIXED (batch 3) |
| [P15](peds.md) | LOW | src/Entity/Ped/Conversations.cpp:614 (0x43d720) and src/Entity/Ped/Ped.cpp:2611 CPed::ProcessControl (0x605200) | FIXED (batch 3) |
| [P16](peds.md) | LOW | src/Weapon/WeaponEffects.cpp:300-318 (0x776040), lock-on target marker | FIXED (batch 3) |
| [P17](peds.md) | LOW | src/Entity/Ped/PlayerInfo.cpp:748-760 CPlayerInfo::Process (0x5626e0), money counter | FIXED (batch 3) |
| [P18](peds.md) | LOW | src/Entity/Ped/Ped.cpp:2471-2481 CPed::ProcessControl (0x605200) and src/Entity/Entity.cpp:1301 CEntity::PreRender (0x545dc0) | FIXED (batch 3) |
| [P19](peds.md) | LOW | src/Entity/Ped/Ped.cpp:2545-2551 CPed::ProcessControl (0x605200), wetness | FIXED (batch 3) |
| [P20](peds.md) | LOW | src/Entity/Ped/Ped.cpp:1177 CPed::UpdateHeadingAndLean (0x600f10) and src/Entity/Ped/PedIK.cpp:1260 CPedIK::PitchForSlope (0x61a140) | FIXED (batch 3) |
| [P21](peds.md) | LOW | src/Entity/Object/Object.cpp:1336-1340 CObject::ProcessControl (0x5b9320), rest detection | FIXED (batch 3) |
| [P22](peds.md) | LOW | src/Entity/Ped/PedPopulation.cpp:2629 UpdatePopulation (0x6345c0) | FIXED (batch 3) |
| [V21](vehicles.md) | LOW | src/Entity/Vehicle/Automobile.cpp:5499-5501 CAutomobile::ProcessControlInputs (0x6dbd20) | FIXED (batch 3) |
| [V22](vehicles.md) | LOW | src/Entity/Vehicle/Automobile.cpp:5509-5521 CAutomobile::ProcessControlInputs (0x6dbd20) | FIXED (batch 3) |
| [V24](vehicles.md) | LOW | src/Entity/Vehicle/AutomobileHydraulics.cpp:161-171 CAutomobile::HydraulicControl (0x6ce1a0 area) | FIXED (batch 3) |
| [V25](vehicles.md) | LOW | src/Entity/Vehicle/Automobile.cpp:868-876 ProcessCarWheelPair; BikeControl.cpp:1286-1288, 1355-1360 | FIXED (batch 3) |
| [V26](vehicles.md) | LOW | src/Entity/Vehicle/Automobile.cpp:2332, Bike.cpp:801/808, Bmx.cpp:447 | FIXED (batch 3) |
| [V27](vehicles.md) | LOW | src/Entity/Vehicle/Bmx.cpp:153, 269-270, 287-288 CBmx::ProcessControl / anims (0x6ee730, 0x6ee880) | FIXED (batch 3) |
| [V28](vehicles.md) | LOW | src/Entity/Vehicle/Boat.cpp:1034 CBoat::ProcessControl (0x6f2860) | FIXED (batch 3) |
| [V29](vehicles.md) | LOW | src/Entity/Vehicle/Automobile.cpp:3934-3990 CAutomobile::ProcessControl (0x6dfe40) | FIXED (batch 3) |
| [C10](camera-render.md) | LOW | src/Camera/Camera.cpp:8806 (also 8811, 9277/9282, 9391/9396, 9503/9508, 9585/9590) Process_DW_* cams (0x528820, 0x5298b0, 0x529e00, 0x52a2b0, 0x52a750) | FIXED (batch 3) |
| [C11](camera-render.md) | LOW | src/Camera/Camera.cpp:6654 CIdleCam::IsTargetValid (0x5247d0) + ProcessTarget :6724 | FIXED (batch 3) |
| [C12](camera-render.md) | LOW | src/Camera/Camera.cpp:6025-6032 CCamera::StartTransition (0x522050), used at :14645-14676 CCamera::Process | FIXED (batch 3) |
| [C13](camera-render.md) | LOW | src/render/Clouds.cpp:488 FogBallsStep_72eda0 (0x72eda0, called at the end of RenderLowFog 0x72ef20) | FIXED (batch 3) |
| [C14](camera-render.md) | LOW | src/Fx/Birds.cpp:299 UpdateBirds (0x72a630) | FIXED (batch 3) |
| [C15](camera-render.md) | LOW | src/Camera/Camera.cpp:14851 CCamera::Process (0x5397c0) | FIXED (batch 3) |
| [C16](camera-render.md) | LOW | src/Camera/Camera.cpp:13307 CCam::Process (0x534e40) | FIXED (batch 3) |
| [C17](camera-render.md) | LOW | src/Camera/Camera.cpp:12216 Process_FollowPed_SA (0x530790) | FIXED (batch 3) |
| [C18](camera-render.md) | LOW | src/Fx/Corona.cpp:1012 / :1014 CEntity::ProcessLightsForEntity (0x731390) | FIXED (batch 3) |
| [C19](camera-render.md) | LOW | src/Fx/FxEmitterBP_c.cpp:160 FxEmitterBP_c::Render (0x4a99f0), trail mode 2 | FIXED (batch 3) |
| [C20](camera-render.md) | LOW | src/Fx/FxInfo.cpp:295 FxInfoNoise_c::GetValue (0x4ac280) and :497 FxInfoJitter_c::GetValue (0x4acd00) | FIXED (batch 3) |
| [C21](camera-render.md) | LOW | src/Fx/CFx.cpp:1835 CFx::AddWater (0x4a6200) (and AddSparks :1594), a side effect of the particle gate | FIXED (batch 3) |
| [C22](camera-render.md) | LOW | src/Camera/Camera.cpp:12238-12243 Process_FollowPed_SA (0x530790) and :12702-12707 Process_FollowCar_SA (0x5321c0) | FIXED (batch 3) |
| [V15](vehicles.md) | MED-LOW | src/Entity/Vehicle/Plane.cpp:982, 1006, 1027 CPlane::ProcessControl (0x700590) | FIXED 716448e2 |
| [V30](vehicles.md) | ? | Frame-counter throttles (scan/AI cadence), LOW each | FIXED (batch 3) |
| [S22](scripts-audio-menu.md) | LOW | src/Audio/Entities/AEFrontendAudioEntity.cpp AddAudioEvent (0x4e8030), general / mission-complete chimes | FIXED (batch 3) |
| [T21](tasks.md) | LOW | src/Tasks/TaskTypes/TaskComplexKillPedSubTasks.cpp:1761 CTaskSimpleStealthKill::ManageAnim (0x64a810) | FIXED (batch 3) |

## Found while patching
- S22 (frontend chimes, 5-frame limit): validated and fixed in batch 3.
- T21 (stealth-kill timeout, truncated ms): fixed in batch 3.
- `m_nCarDangerCounter--` in CPlayerPed::ProcessControl (0x62c1b3): not a finding: the counter is never set
  nonzero in SA (dead GTA3 leftover; only the init and the replay copy touch it).
- `WinMain.cpp:607`, the limiter forced while `AudioEngine.IsBeatInfoPresent()` (dance / lowrider minigames):
  being investigated with the port's beat offset (GTA_BEAT_OFFSET_MS).
