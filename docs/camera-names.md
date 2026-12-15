# Camera names in Steam and Android

The reference is `../gtasa-android-matching` at `3522df15`. Paths below start at
`src/Code`. Use the Android names to interpret the Steam code. Offsets and sizes
below are from the Steam build.

## Two levels of camera state

`CCamera` derives from `CPlaceable`. The global `gCamera` at 0xbfc448 corresponds
to Android's `TheCamera`. It owns three `CCam` objects at +0x174, each 0x238 bytes.
Android declares `CCam Cams[3]` in `Core/Camera.h`. Steam's active index at
+0x59 selects a slot in `m_cams`. For example, the first source vector is at
0xbfc448 + 0x174 + 0x19c = 0xbfc758.

`CCamera::CamControl` (0x536010) selects the mode. `CCamera::Process` (0x5397c0)
coordinates the frame and transitions. `CCam::Process` (0x534e40) dispatches
the selected slot's mode and updates its vectors. Both classes have code in
Camera.cpp. The file split alone doesn't establish ownership.

## Records and spelling differences

| Steam source | Android source | Evidence |
| --- | --- | --- |
| `CHandShaker` (formerly `CCamShakeEntry_94`) | `CHandShaker` | `Core/Camera.h` and the six `gHandShaker` entries. Reset, Process and SetDefaults agree at 0x51a180, 0x51a240 and 0x524370. Steam keeps ang and vel as separate floats per axis. |
| `CHeliCamSettings` (formerly `CCamSettings`) | `CHeliCamSettings` | `Core/Camera.cpp` defines `gHCM[1]`. The constructor at 0x524420 calls `SetDefault` (0x51aaf0). The chase camera calls it and `RandomiseABit` (0x51a9c0) on the same record. |
| `SCamColVars` (formerly `CCamZoomRecord`) | `SCamColVars` | `Core/Camera.h` gives six floats per row. The 28 rows at 0x93ef60 control collision radius, clipping and zoom recovery. |
| `CVehicleCamTweak` (formerly `CamTweak`) | `CCamera::CVehicleCamTweak` | Five records at +0xcf4. The model ID selects length, target height and pitch modifiers at 0x516a80. |
| `CCamAimRecord` | Row of `AIMWEAPON_SETTINGS[4][7]` | `Core/Camera.cpp` uses AIMWEAPON_SETTING_* indices. Steam uses the same seven values at 0x93eb48, stride 0x1c. |
| `CCullZone` | `CAttributeZone` | `Renderer/zonecull.h` returns this type from FindZoneWithStairsAttributeForPlayer. Steam flattens the embedded CZoneDef and flags. |
| `CColData` | `CCollisionData` | `Collision/ColModel.h` declares CColModel::m_pColData. |
| `CVehicleStructure` | `CVehicleModelInfo::CVehicleStructure` | Nested in Android's `ModelInfo/VehicleModelInfo.h`. |
| `RwMatrix` | `RwMatrix` | Android's RenderWare SDK names the underlying struct RwMatrixTag. |

The other explicit type names in Camera.cpp have the same spelling in Android.
This checks names only, without assuming matching layouts or signatures.

- Camera and events — CIdleCam, CCamPathSplines, CQueuedMode, TInterestingEvent.
- World and actors — CEntity, CPhysical, CPlaceable, CObject, CGarage, CPed,
  CPedIntelligence, CPedModelInfo, CPlayerPed, CPlayerPedData, CAutomobile,
  CBike, CVehicle, CVehicleModelInfo, CWeaponInfo.
- Tasks — CTask, CTaskManager, CTaskComplexEnterCar, CTaskComplexProstituteSolicit,
  CTaskSimpleArrestPed, CTaskSimpleClimb, CTaskSimpleDuck, CTaskSimpleGangDriveBy,
  CTaskSimpleHoldEntity, CTaskSimpleSwim, CTaskSimpleUseGun.
- Maths, collision and rendering — CVector, CMatrix, CMatrixLink, CRect, CRGBA,
  CColModel, CColPoint, CColSphere, RpHAnimHierarchy, RwCamera, RwFrame.
- Other systems — CAudioEngine, CGameLogic, CPad, CText.

## Limits of the names

- `SetRollAndCollisionFrame` (0x515ed0) and `SetPositionDeltaZLowBit`
  (0x515ef0) describe the writes under the current `CCam` layout. Their
  original names and owner remain uncertain. The latter writes bit 0 of
  the float at +0x12c.
- MSVC's `tanf` and `tan(float)` produce identical code and call the same
  CRT routine at 0x857060. Their order at 0x515cb0 and 0x515cd0 is tentative.
- Only Android source order after DoAverageOnVector distinguishes the two
  return-true bodies at 0x51ad70 and 0x51ad80. Their names are tentative.
- The six ResetOnlyFloat variables in the first-person, M16 and rocket modes
  have observed zero stores. Their original purpose is unknown.
- The rocket flag at 0xbfd378 has a byte store at 0x51e8ac. The current
  declaration still uses unsigned int pending a separate matching pass.
- Steam copies the 0x20 bytes at +0xd58 through +0xd77 as part of the full
  object at 0x463a40. Android's corresponding tail after the vehicle tweaks
  contains FOV lock-on state. No individual Steam accesses have established
  those fields, so their offset names remain in Camera.h.
- At 0x51ad90 the constant world-up vector agrees with Android
  `CSimpleTransform::GetUp` in Placeable.h. The current Steam declaration on
  CCam preserves the existing calling convention. The name describes the
  operation, and the Steam owner remains uncertain.

## Shared names and storage

- `bIsLampPost` tests 14 model IDs. The lookup strings in Steam's
  `FileLoader.cpp` correspond to Android's `Core/FileLoader_overlay.cpp`.
  Both loaders look up `lamppost1` twice. The test uses the first entry
  (0x93fda0, `MI_SINGLESTREETLIGHTS1`), adjacent to the other two streetlights.
- `CIdleCam::VectorToAnglesRotXRotZ` (0x516920) passes horizontal distance
  first and Z second to `GetATanOfXY` for elevation. Steam places Z on
  the stack before calling the square root routine at 0x853d40.
- `CamControl` keeps separate garage offsets for vehicle and pedestrian
  targets. Steam stores each door length as -10 and adds the scaled vector.
  Android stores +10 and negates it at the use. Steam also reads the two
  dead-target thresholds from memory (0x93f650 and 0x93f64c) where Android
  uses literals. Their block scope is inferred from the Steam uses.
- `CWorld::pIgnoreEntity` selects the entity skipped by line tests.
  `CCollision` owns the four camera collision flags and the squared
  relative velocity threshold. The editor camera checks
  `CHud::m_Wants_To_Draw_Hud` before formatting its debug coordinates.
- `CTimer::m_FrameCounter` is the frame stamp used by the cinematic and idle
  cameras. The previous Steam type named `CTimer` was an embedded task
  timer. Its out-of-line methods now use the descriptive name
  `CTaskTimerData` to distinguish the signed duration and caller-managed
  initialization from the inline `CTaskTimer` in the same header.
- Android's `Renderer/Draw.h` puts projection, LOD and fade state on `CDraw`.
  The Steam clip setters and FOV and aspect getters at 0x515c40–0x515c70
  are emitted copies of the inline accessors. The separate `SetFOV` at
  0x734230 takes just the angle in Steam. `CalculateAspectRatio` at 0x734240
  selects a Steam widescreen constant and stores it at 0xccef30.
- Android's `Control/script.h` puts the attached player's camera heading and
  step on `CTheScripts`. Steam opcode 0x858 writes the two angles in radians,
  opcode 0x861 tests for a zero step, and the camera clears the step when
  it reaches the requested heading.
- Android declares the four `CAM_BUMPED_*` settings on `CCam` and the two
  mouse acceleration and two crosshair values on `CCamera`. All eight are
  static members. Steam confirms the integer period (800) and end time (600)
  with `fidiv` at 0x51d90f and integer addition at 0x51d9ad.
- Each cinematic vehicle mode has its own `OldMode` and `TimeForNext`.
  The two follow modes likewise keep separate angle histories. In contrast,
  Steam's `ProcessArrestCamOne` and `ProcessDWBustedCam1` access the same
  offsets and timers, so those remain together at file scope.
- `SetFadeColour` (0x518690) takes RGB and writes the fade components.
  `RestoreWithJumpCut` (0x518230) selects switch type 2 and restores the
  player target. `Restore` (0x5180a0) selects switch type 1.
- `HandleCameraMotionForDucking` (0x5197b0) and
  `HandleCameraMotionForDuckingDuringAim` (0x5198a0) follow the separate
  offset calculations in Android. The four duck status bytes stay together
  in Steam. Index 1 is the abort flag from Task/TaskSecondary.h.
- The two idle-camera aliases at 0x93f2f8 and 0x93f364 are members at +0x28
  and +0x94. The wheel getter reads gMouseCur.z and the three water getters
  read gCurColours.m_fWater. These six accesses use the existing objects.
- Steam's five cinematic sequences at 0x93eeac–0x93ef43 match Android's
  car, train, helicopter, plane and boat tables, including the fallback slots.
  `gbExitCam` has nine entries for IDs 20–28. Slots 4 and 5 keep the plane
  flags at indices 6–8. The active camera is `m_cams[m_nActiveCam]` because
  the offset and stride change from 0x174 and 0x238 on x86 to 0x180 and
  0x250 on arm64.
- The first five floats at 0x93ead4
  match ZmThreeAlphaOffset. The next five floats in the same Steam declaration
  correspond to Android's adjacent syphon tuning values.
