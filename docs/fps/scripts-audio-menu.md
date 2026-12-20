# FPS scan: scripts-audio-menu (src/Scripts, src/Audio, src/menu)

Ratio used below: at 165 fps a frame is ~6 ms; at 30 fps ~33 ms. A per-frame fixed step runs ~5.5x faster.
Fix factor shorthand: K = gTimeStep / (50.0f/30.0f).

### S1. src/Scripts/ScriptSearchLightTests.cpp:116 ProcessAllSearchLights (0x4994b0)
- Pattern: 1/5 — `pos->x += speed * d.x;` (and y, z); m_fPathSpeed is a distance per call, called once per frame from ProcessScripts.
- Effect at 165 fps: script search lights (stealth missions) sweep between their points / chase the player 5.5x faster; much harder to avoid.
- Impact: HIGH
- Confidence: high (objdump of 0x4994b0-0x499910 has no gTimeStep 0xc0fd50/0xc0fd4c reference)
- Fix: use `step = speed * K` for both the move and the `SearchLightFar(..., step, ...)` arrival test.
- Status: FIXED cc9802ba
- Patch: ScriptSearchLightTests.cpp:129, step = speed*PortK() for moves and arrival tests
- Evidence: 0x4994b0: 0x49971b fld [esi+0x28] (m_fPathSpeed); fmul [ebp-0x1c]/[ebp-0x18]/[ebp-0x14] (normalised d); 0x49973a fld; fadd [esi-0x4] (target pos) - no read of 0xc0fd50/0xc0fd4c in 0x4994b0-0x499910; the 4 arrival tests (sqrt calls 0x49953c/0x4995bc/0x49964d/0x4996d7) compare the same raw speed; caller: CTheScripts::Process 0x46ef30 calls it at 0x46efa8 every frame (ProcessGameStep, src/platform/GameStep.cpp:266/300)

### S2. src/Scripts/TheScripts.cpp:5605 ProcessCommands800To899 case 0x34e SLIDE_OBJECT (0x4867a0)
- Pattern: 1 — `nx = f[4] + cx;` / `cx - f[4]` (same for f[5], f[6]): fixed distance per call. The SCM calls it in a `WAIT 0` loop until it returns true.
- Effect at 165 fps: script gates, doors, lifts, ramps, moving platforms slide 5.5x faster (mission set pieces, garage gates, timing-sensitive sequences).
- Impact: HIGH
- Confidence: high (per call fixed step; no gTimeStep reference anywhere in 0x47c000-0x484000; the 800-899 dispatcher shows the same inline form)
- Fix: scale the three step params: `f[4..6] *= K` before the clamp (one-shot calls with a large step still reach the target). At a steady 30 fps K averages 1.0 (gTimeStep 1.65/1.70 for 33/34 ms frames), so 30 fps motion is unchanged on average. Risk: a script that calls it once with step == the remaining distance and expects arrival would need two calls at K < 1; the clamp keeps the end point exact.
- Status: FIXED cc9802ba
- Patch: TheScripts.cpp:5618, f[4..6] *= PortK() before the clamp
- Evidence: dispatcher 0x4867a0: 0x4867d4 add eax,-0x321; 0x4867e5 movzx eax,[eax+0x488a68]; jmp [4*eax+0x4889b0] -> 0x34e = index 26 -> 0x48778d. Case code: CollectParameters(8) (0x48778f), cur pos from [ebx+0x14]+0x30 / ebx+4, 0x487855 fld [0xabb620] / 0x48785e fld [0xabb624] / 0x487867 fld [0xabb628] (the three step params) used raw in the per-axis clamp; no 0xc0fd50/0xc0fd4c read anywhere in 0x487177-0x487e33 (other GTA versions' timestep scaling is NOT in PC 3.0); caller: the SCM runs it once per script resume, i.e. once per frame inside a `WAIT 0` loop (CTheScripts::Process 0x46ef30, every frame)

### S3. src/Scripts/TheScripts.cpp:~5540 ProcessCommands800To899 case 0x34d ROTATE_OBJECT (0x4867a0)
- Pattern: 1 — `nh = ... h + step` / `h - step`: fixed degrees per call, called per frame by SCM loops.
- Effect at 165 fps: script-rotated objects (barriers, doors, bridges, turntables) turn 5.5x faster.
- Impact: HIGH
- Confidence: high (same reasoning as 0x34e)
- Fix: `step *= K` (in degrees, before the cw/ccw compare; same 30 fps note and one-shot risk as S2).
- Status: FIXED cc9802ba
- Patch: TheScripts.cpp:5550, step *= PortK() before the cw/ccw compare
- Evidence: same jump table: 0x34d = index 25 -> 0x487177. Case code: CollectParameters(4) (0x48717b), GetHeading 0x444b40, *180/PI (0x48719a/0x4871a2), step = 0x4871dc fld [0xabb618] (param 2) stored [ebp-0x18] and used raw: 0x48727e faddp (h + step) / 0x48729a fsubrp (h - step), then 0x48729c fstp new heading; no 0xc0fd50/0xc0fd4c read in 0x487177-0x48778d; caller: SCM `WAIT 0` loop, once per frame (CTheScripts::Process 0x46ef30)

### S4. src/Scripts/ScriptManager.cpp:704 ProcessScripts (0x46ef30)
- Pattern: 6 — `int ms = (int)(unsigned)(gTimeStepNonClipped / 50.0 * 1000.0); gMissionLocals[32] += ms; [33] += ms;` (TIMERA/TIMERB), fraction dropped every frame.
- Effect at 165 fps: script timers run slow: 165 fps 6.06->6 ms (-1%), 144 fps 6.94->6 (-13.5%), 120 fps 8.33->8 (-4%); with frame jitter the average loss is ~0.5 ms/frame (~8% at 165 fps). Mission countdowns, race timers, script delays all stretch.
- Impact: MED
- Confidence: high
- Fix: carry the fraction (like the port's gTimeMs fix in Timer.cpp), or use `gTimeMs - gPrevTimeInMs`. Same truncation in all `(int)(gTimeStep / 50.0 * 1000.0)` HUD timers (MenuPages.cpp:196/505/704/930/970/1013/1215/1702, HudMessages.cpp:245, MenuRows.cpp:418, HudColours.cpp:413, LoadingScreen.cpp:416, MenuMgr.cpp:734) and the shared `GetTimeElapsedInMilliseconds()` (src/Entity/Vehicle/AutoPilot.cpp:155, 0x41cbe0, out of my scope: one fix there covers many callers).
- Status: FIXED 716448e2
- Patch: ScriptManager.cpp:704, above 30 fps the ms fraction carries to the next frame (static double)
- Evidence: 0x46ef43 fld [0xc0fd4c]; fdiv [0x8a1d38] (50.0); fmul [0x8a1ee0] (1000.0); fldcw chop; fistp -> [ebp-0x4]; 0x46f111 mov eax,[ebp-0x4]; add [0xac0350],eax; add [0xac0354],eax (TIMERA/B), 0x46f13c add [esi+0xbc] / [esi+0xc0] (each script's local timers): the ms fraction is dropped every frame; caller: ProcessGameStep (src/platform/GameStep.cpp:266/300), every frame. Note: the port's Timer.cpp carry fixes gTimeMs only, not this copy

### S5. src/Scripts/RunningScriptCommands1400.cpp:301 case 0x5a2 (0x4943c0) and src/Scripts/RunningScriptCommands2000.cpp:222 case 0x7db (0x477b70)
- Pattern: 6 — `SetTurnSpeed(ts * f / 50)`: a rate (turn speed is per 1/50 s step, already multiplied by gTimeStep in physics) is multiplied by gTimeStep again.
- Effect at 165 fps: object/vehicle rotation velocity set by script is 5.5x smaller -> spins 5.5x slower.
- Impact: MED
- Confidence: med (original code; depends on which SCM scripts use these opcodes)
- Fix: replace `ts` with the 30 fps step `50.0f/30.0f` (i.e. multiply result by 1/K).
- Status: FIXED 716448e2
- Patch: RunningScriptCommands1400.cpp:305 / 2000.cpp:228, ts = gTimeStep / PortK() (50/30 above 30 fps)
- Evidence: 0x5a2: jump table [4*eax+0x496588] (eax = cmd-0x57b) -> 0x494b8d; 0x494ba6 fld [0xc0fd50]; fmul [0xabb614]/[0xabb618]/[0xabb61c]; call 0x5b3260 (Multiply3x3); 0x494c34 fdiv [0x8a1d38] (50.0) -> SetTurnSpeed. 0x7db (0x477b70): 0x477f42 fld [0xc0fd50]; fmul [0xabb614]/[0xabb618]/[0xabb61c]; call 0x5b3260; fdiv 50 at 0x477fc9/0x477fda. The time step is in the original; caller: script command, set once or (usually) each frame in a `WAIT 0` loop; either way the resulting turn speed is proportional to that frame's step

### S6. src/Scripts/RunningScriptCommands1400.cpp:281 case 0x5a1 (0x4943c0)
- Pattern: 5 — `turnSpeed += f / 50` per call, no time step.
- Effect at 165 fps: if the SCM calls it each frame, rotation builds up 5.5x faster.
- Impact: LOW
- Confidence: low (only per frame if a script loops it)
- Fix: `f *= K` when called in a loop (cannot tell from C++; leave unless a mission shows it).
- Status: VALID (not patched: the opcode adds a turn speed once; only a script loop makes it per frame, and C++ cannot tell the uses apart)
- Evidence: 0x5a1: jump table -> 0x494a91; fld [0xabb614]; 0x494aaf fld [0x8a1d38] (50.0); fdiv; reads turn speed [esi+0x50..0x58]; fdiv [0xabb618], fdivr [0xabb61c]; call 0x5b3260; then adds to the turn speed - no 0xc0fd50 read in the case; caller: script command, per frame only when an SCM loop calls it

### S7. src/Audio/Entities/AEGlobalWeaponAudioEntity.cpp:196 and :207 ambience update (0x4e9d60 unit; ambience fn noted as 0x513970)
- Pattern: 3 — `if (CTimer::m_FrameCounter & 0x3ff) break;` (ambient distant gunfire in weather region 1) and `!(m_FrameCounter & 0x3ff)` (fog horn).
- Effect at 165 fps: a distant-gunfire burst / fog horn chance every 1024 frames = every ~6 s instead of ~34 s. Distant gunfire in LS ~5.5x more often.
- Impact: MED
- Confidence: high
- Fix: timer on gTimeMs: trigger when `gTimeMs - last >= 1024 * 1000/30` (~34 s), or keep the frame test but scale with a time accumulator.
- Status: FIXED 716448e2
- Patch: AEGlobalWeaponAudioEntity.cpp:149, PortAmbienceDue_4e9(): a 30 fps frame counter replaces m_FrameCounter & 0x3ff
- Evidence: 0x4e9d60 (CAEGlobalWeaponAudioEntity::Service): 0x4e9ec8 test dword [0xc0fd40],0x3ff (gunfire, region 1); 0x4ea01c test dword [0xc0fd40],0x3ff (fog horn); no 0xc0fd50 read; caller: CAudioEngine::Service 0x513970 (src/Audio/AudioEngine.cpp:371) <- Idle 0x54ecc0 call at 0x54ed2f, every frame

### S8. src/Audio/Entities/AEPedSpeechAudioEntity.cpp:1600 AddSayEvent (0x4f1760)
- Pattern: 3/4 — context 0x2d (ped chat; called from TaskComplexWander.cpp:3311 with p=0.1 and TaskComplexGangFollower) is only allowed when `(m_FrameCounter & 0x3f) == 0`.
- Effect at 165 fps: the window opens every ~0.4 s instead of ~2.1 s -> ambient ped chatter ~5.5x more often.
- Impact: MED
- Confidence: high
- Fix: replace the frame test with a global window that opens on the frame where a time accumulator crosses a 64-step boundary: once per frame `acc += K`, open when `floor(acc / 64)` changes (at a steady 30 fps this is the same 1-in-64-frames cadence). Do not scale the caller's p instead: the gate, not p, sets the rate; and all peds roll in the same open frame as in the original.
- Status: FIXED 716448e2
- Patch: AEPedSpeechAudioEntity.cpp:1600, the same 30 fps counter, open on multiples of 64
- Evidence: 0x4f1760: 0x4f17c4 test byte [0xc0fd40],0x3f for context 0x2d, then RandomBool(a3); caller: CTaskComplexWander::ControlSubTask (src/Tasks/TaskTypes/TaskComplexWander.cpp:3311, ped->Say(45,..,0.1)) runs each frame per wandering ped, so every ped rolls p=0.1 in each open frame

### S9. src/Audio/Entities/AEVehicleAudioEntity.cpp:4868-4879 ProcessPlayerVehicleEngine (0x5077b0)
- Pattern: 1 — `m_CrzCount = min(m_CrzCount + 1.0, gPlayerCruiseCountLimit /*150*/)` / `m_CrzCount - 0.25`; used for cruise pitch/volume (lines 2822, 3049, 3051).
- Effect at 165 fps: the player car's cruise engine note rises to full in ~0.9 s instead of 5 s; engine sounds "revvier" right after shifting.
- Impact: MED
- Confidence: high
- Fix: `+ 1.0 * K`, `- 0.25 * K`.
- Status: FIXED 716448e2
- Patch: AEVehicleAudioEntity.cpp:4887/4897, m_CrzCount steps *PortK()
- Evidence: 0x5077b0: 0x507cb6 fld [edi+0x34] (PrevSpeed); fsub [0x93bff8]; fcompp vs [edi+0x1c] (Speed); 0x507cc3 fld [esi+0xac] (m_CrzCount); 0x507cd5 fadd qword [0x8a1dc0] (1.0) clamped to fild word [0x93bff4] (150); 0x507cee fsub qword [0x8a23f8] (0.25); 0x507d03 fstp [esi+0xac]; no 0xc0fd50 read in 0x5077b0-0x508400; caller: CAutomobile::ProcessControl 0x6dfe40 -> CAEVehicleAudioEntity::Service 0x50de40 -> ProcessVehicle -> ProcessPlayerVehicleEngine, every frame

### S10. src/Audio/Entities/AEVehicleAudioEntity.cpp:4820/4854/4868/4912/4970/5029 ProcessPlayerVehicleEngine (0x5077b0)
- Pattern: 6 — per-frame speed change compared to fixed thresholds: `gPlayerAccelerateSpeedIncreaseThreshold(0.0015) + PrevSpeed < Speed`, `Speed < gPlayerCruiseSpeedIncreaseThreshold(0.001) + PrevSpeed`, `Speed <= PrevSpeed - gPlayerCruiseSpeedDecreaseThreshold(0.05)`. PrevSpeed is last frame's (line 3678/3620).
- Effect at 165 fps: the speed gain per frame is 5.5x smaller, so the "accelerating" (gear-climb) state is left for "cruise" much sooner and re-entered rarely; gear-change sound pattern and the 0x20 gear flag differ from 30 fps.
- Impact: MED
- Confidence: med-high
- Fix: multiply the three thresholds by K (or compare `(Speed - PrevSpeed) / K`).
- Status: FIXED 716448e2
- Patch: AEVehicleAudioEntity.cpp:4805, PrevSpeed = Speed - (Speed - PrevSpeed) / PortK() (thresholds per 30 fps frame)
- Evidence: 0x5077b0: 0x507a76 fld [0x93c0a0] (threshold); fadd [edi+0x34] (PrevSpeed); fcompp vs [edi+0x1c] (Speed) - same at 0x507baa/0x507e2a/0x507fdc/0x508221; 0x507cb9 PrevSpeed - [0x93bff8]; Speed = DotProduct(m_vecMoveSpeed, up) (per 1/50 s unit), PrevSpeed = last frame's (AEVehicleAudioEntity.cpp:3678), so the per-frame difference is accel * gTimeStep; no 0xc0fd50 read; caller as S9, every frame

### S11. src/Audio/Entities/AEVehicleAudioEntity.cpp:1126 ProcessRainOnVehicle (0x504f70)
- Pattern: 3 — `m_RainDropCounter++; if (< gVehicleRainEventInterval /*3*/) return;` -> one drop sound every 3 frames.
- Effect at 165 fps: 55 rain-drop sounds/s on each car instead of 10/s; louder, hissy rain on cars.
- Impact: MED
- Confidence: high
- Fix: timer on gTimeMs (every 100 ms) or accumulate `K` and fire at >= 3.
- Status: FIXED 716448e2
- Patch: AEVehicleAudioEntity.cpp:1126, m_RainDropCounter += PortTicks30()
- Evidence: 0x504f70: 0x504fac inc word [esi+0xb2] (m_RainDropCounter); 0x504fc3 cmp ax,[0x93c0fc] (3); jl return; then a drop sound; no time read; caller: ProcessVehicle (AEVehicleAudioEntity.cpp:3591/3619/3642/...) from Service 0x50de40 <- CAutomobile::ProcessControl, every frame per car

### S12. src/Audio/Entities/AEVehicleAudioEntity.cpp:1549 GetHornState (0x501c80) + horn timer decrement (src/Entity/Vehicle/Vehicle.cpp:3734 ProcessSirenAndHorn 0x71ab90, src/Entity/Vehicle/BikeControl.cpp:158)
- Pattern: 3 — `gVehicleHornPatterns[pattern][0x2c - m_hornTimer]`: the 44-step honk pattern is indexed by a per-frame countdown.
- Effect at 165 fps: AI honk patterns (beep-beep) play 5.5x faster and shorter (blips).
- Impact: MED
- Confidence: med (the decrement is outside my scope; check it is per frame and unscaled)
- Fix: decrement m_hornTimer on time (accumulate K), not per frame.
- Status: FIXED 716448e2
- Patch: horn pattern steps on 30 fps ticks (the V8 timers)
- Evidence: 0x501c80: 0x501cbe mov ecx,[eax+0x514] (m_hornTimer); clamp 0x2c (0x501cce); index gVehicleHornPatterns[pattern][0x2c - timer]; decrement: CAutomobile::ProcessControl 0x6dfe40 at 0x6e1252 mov eax,[esi+0x514]; test; 0x6e125c dec eax; mov [esi+0x514],eax (once per ProcessControl, AI cars); timer set to 0x2d in Automobile.cpp:376/380; GetHornState from ProcessDummyVehicleEngine (AEVehicleAudioEntity.cpp:3473), every frame

### S13. src/Audio/Entities/AEFrontendAudioEntity.cpp:116 AddAudioEvent BULLET_PASS (0x4e8030 unit)
- Pattern: 3 — `if (m_FrameCounter < m_LastFrameBulletPass + 5) break;` rate limit in frames.
- Effect at 165 fps: bullet whizz-by sounds can play every 30 ms instead of 167 ms; heavy fire gives a dense whizz stream and banks swap faster.
- Impact: LOW-MED
- Confidence: high
- Fix: store gTimeMs and require 167 ms.
- Status: FIXED 716448e2
- Patch: AEFrontendAudioEntity.cpp:104/127, above 30 fps 167 ms of gTimeMs between whizz-bys
- Evidence: 0x4e8030 AddAudioEvent bullet-pass case: 0x4e861e mov ecx,[esi+0x84] (m_LastFrameBulletPass); 0x4e8624 mov eax,[0xc0fd40]; add ecx,5; cmp; jb skip (same at 0x4e872f, 0x4e8930, 0x4e8a99, ...); caller: bullet-pass events (each bullet near the player), so not every frame, but the limit itself is 5 frames of time and binds under sustained fire
- Evidence correction: the bullet-pass field is +0x8c (tests 0x4e8a93, 0x4e8bc0, 0x4e8c70, 0x4e8d20); 0x4e861e/0x4e872f/0x4e8930 read +0x84 (m_LastFrameGeneral, see S22).

### S14. src/Audio/Entities/AEVehicleAudioEntity.cpp:2849 JustFinishedAccelerationLoop (0x501830)
- Pattern: 3 — `m_FramesAgoACLooped < gEngineAccelerateLoopFrameLimit /*10*/` frames between gear steps.
- Effect at 165 fps: minimum gap between audio gear-ups drops from 333 ms to 60 ms. The end-of-loop window is 120 ms (gEngineAccelerateLoopPositionMargin): at 30 fps the 10-frame lock-out (333 ms) covers it, at 165 fps it does not, so one loop end can count as two gear steps.
- Impact: LOW-MED (double gear steps per loop end, if the play position updates every frame)
- Confidence: high
- Fix: ms timer: store gTimeMs at the last true, require `gTimeMs - last > 333` (10 frames at 30 fps).
- Status: FIXED 716448e2
- Patch: AEVehicleAudioEntity.cpp:2856, m_FramesAgoACLooped += PortTicks30()
- Evidence: 0x501830: movzx eax,word [ecx+0x14c] (m_FramesAgoACLooped); cmp ax,[0x93c02c] (10); jge; inc eax; store; return 0; else play-position test vs Length - [0x93c028] (120 ms); caller: ProcessPlayerVehicleEngine (AEVehicleAudioEntity.cpp:4979) in the accelerating state, every frame

### S15. src/Audio/Entities/AEVehicleAudioEntity.cpp:318 UpdateGasPedalAudio (0x501890)
- Pattern: 2 — `*p += gGasPedalAudioRiseStep (0.09)` / `-= gGasPedalAudioFallStep (0.07)` per frame.
- Effect at 165 fps: engine rev response to the throttle (also used for skid type, line 1029/1038) is 5.5x snappier.
- Impact: LOW
- Confidence: high
- Fix: steps * K.
- Status: FIXED (batch 3)
- Patch: AEVehicleAudioEntity.cpp:328, gas pedal audio rise/fall steps *PortK()
- Evidence: 0x501890: fabs [eax+0x49c] (gas pedal); 0x5018d1 fadd [0x93bf84] (0.09); 0x5018e8 fsub [0x93bf88] (0.07); fstp [ecx]; no time read; caller: ProcessVehicle (AEVehicleAudioEntity.cpp:3606/3625/3640/...) every frame

### S16. src/Audio/Entities/AEVehicleAudioEntity.cpp:1264 ProcessMovingParts (0x506eb0)
- Pattern: 6 + 2 — `d = (angle - anglePrev) / gMovingPartAngleDivisor` (per-frame displacement used as a speed), then smoothed ±0.2 per frame.
- Effect at 165 fps: dozer/forklift/packer/dumper/Andromada arm sound ~5.5x weaker (about -15 dB) or silent.
- Impact: LOW
- Confidence: high
- Fix: `d /= K`; rise/fall steps * K.
- Status: FIXED (batch 3)
- Patch: AEVehicleAudioEntity.cpp:1309/1323, moving-part delta /PortK(), rise/fall steps *PortK()
- Evidence: 0x506eb0: 0x506f04 movzx [ecx+0x86e] / [ecx+0x86c] (angle prev / angle); 0x506f1a fdiv [0x93c3bc] (30.0); 0x506f9f fadd [0x93c3b4] (0.2); 0x506fb2 fsub [0x93c3b8] (0.2); no 0xc0fd50 read; caller: ProcessVehicle (AEVehicleAudioEntity.cpp:3643/3675), every frame

### S17. src/Audio/Entities/AEVehicleAudioEntity.cpp:1234 nitro ratio ProcessNitro (0x506cb0) and :3372/3376/3416/3420 ProcessDummyStateTransition (0x508400)
- Pattern: 2 — `m_CurrentNitroRatio ± 0.075/0.085`, `m_FadeIn/m_FadeOut + 0.05/0.1` per frame.
- Effect at 165 fps: nitro sound and AI-car idle/rev crossfades 5.5x faster (abrupt).
- Impact: LOW
- Confidence: high
- Fix: steps * K.
- Status: FIXED (batch 3)
- Patch: AEVehicleAudioEntity.cpp:1258/3427, nitro ratio and dummy-state fade steps *PortK()
- Evidence: ProcessNitro 0x506cb0: 0x506d53 fadd [0x93c3ac], 0x506d66 fsub [0x93c3b0]; ProcessDummyStateTransition 0x508400: 0x50843b fadd [0x93bf40], 0x5084ba fadd [0x93bf44], 0x508761 fadd [0x93bf48], 0x5087d5 fadd [0x93bf3c] (fade steps), no 0xc0fd50 read in either; callers: ProcessVehicle (3674) and ProcessDummyVehicleEngine (3540), every frame

### S18. src/Audio/Entities/AEGlobalWeaponAudioEntity.cpp:280 and :296 (fog horn states 2/4)
- Pattern: 1 — `gGateSound->m_Volume -= gFogHornVolumeDec (3.3)` per frame.
- Effect at 165 fps: fog horn fade-out 5.5x shorter (cut off).
- Impact: LOW
- Confidence: high
- Fix: `* K`.
- Status: FIXED (batch 3)
- Patch: AEGlobalWeaponAudioEntity.cpp:313/340, fog horn fade *PortK()
- Evidence: 0x4e9d60: state 2: 0x4ea4fb gTimeMs > [0x91e780]+last; 0x4ea517 fld [eax+0x14] (m_Volume); fsub [0x91e77c] (3.3); fstp [eax+0x14]; state 4 jumps to the same block (0x4ea5fd jbe 0x4ea4fb); caller as S7 (every frame)

### S19. Per-frame dB fades in sound callbacks (group)
- Pattern: 1 — fixed dB/speed steps per UpdateParameters/Service call:
  - src/Audio/Entities/AEWeatherAudioEntity.cpp:158-163 (0x510a00) rain volume ±0.5 dB/frame
  - src/Audio/Entities/AEPedAudioEntity.cpp:878-884 UpdateWindRush (0x4edce0) wind +5/-2 dB
  - src/Audio/Entities/AEPedAudioEntity.cpp:934-944 UpdateParameters (0x4ebea0) swim wake ±0.6 dB
  - src/Audio/Entities/AEFireAudioEntity.cpp:41-62 UpdateParameters (0x4e7a90) fire +2 / -0.75 / -1 dB
  - src/Audio/Entities/AEWeaponAudioEntity.cpp:509-593 UpdateParameters (0x5101a0) -1, +2, -1.5 dB, speed +0.01 / -0.15 (minigun spin, chainsaw)
  - src/Audio/Entities/AEScriptAudioEntity.cpp:930-980 (crane) -0.1 and ramps
  - src/Audio/Entities/AEPoliceScannerAudioEntity.cpp:438 scanner stop fade
- Effect at 165 fps: fades and spin-up/down 5.5x faster (fire bursts cut short, minigun spins up too fast, wind gusts jumpy).
- Impact: LOW
- Confidence: high (UpdateParameters runs per sound service = per frame)
- Fix: scale each step by K.
- Status: FIXED (batch 3)
- Patch: AEWeatherAudioEntity.cpp:160, AEPedAudioEntity.cpp:884/958, AEFireAudioEntity.cpp:44, AEWeaponAudioEntity.cpp:506, AEScriptAudioEntity.cpp:917, AEPoliceScannerAudioEntity.cpp:439: dB and speed steps *PortK()
- Evidence: no 0xc0fd50/0xc0fd4c read in any of them, fixed steps per call: 0x510a00 fsub/fadd qword [0x8a1dd0] at 0x510d87/0x510da3; 0x4edce0 fadd [0x91e828]/[0x91e838] at 0x4ede72/0x4ee049; 0x4ebea0 fsub/fadd qword [0x8a23c8] at 0x4ec013/0x4ec05f (gated by gTimeMs > last+100 at 0x4ebfb4, step still per frame); 0x4e7a90 fadd [0x8a1f70] 0x4e7af7, fsub 0x4e7b45/0x4e7bc8; 0x5101a0 fsub [0x8a1dc0] 0x5101e3, fadd [0x8a1ef0] 0x5102e1, ...; 0x4f8340 (crane) fsub qword [0x8a1fe8] 0x4f84ef; 0x4f2820 (scanner) fsub [0x938398] 0x4f286e; caller: these are UpdateParameters/Service callbacks run by CAESoundManager::Service per playing sound, from CAudioEngine::Service <- Idle 0x54ecc0, every frame

### S20. src/Audio/AEAudioEnvironment.cpp:42 GetDopplerRelativeFrequency (with AESound::SetPosition 0x4fb740)
- Pattern: 6 — `distanceDelta * 1000 / (currentTime - previousTime)` with integer gTimeMs deltas of 6 or 7 ms.
- Effect at 165 fps: frames are 6.06 ms but gTimeMs adds 6 or (about 1 in 16 frames, the carried fraction) 7 ms, so the relative speed is +1% or -13% on those frames (30 fps: 33/34 ms, +-3%). The doppler factor is at most +-10% (speed clamped to 35 of 340), so the pitch error is at most ~1.3%: a faint periodic blip, probably not audible.
- Impact: LOW
- Confidence: med
- Fix: use a float frame time (gTimeStep*20 ms) or smooth over several frames.
- Status: VALID (not patched: at most ~1.3% pitch error, not audible; a fix would change how CAESound::SetPosition stores time)
- Evidence: 0x4e2110: 0x4e2168 fmul [0x8a1ee0] (1000.0); 0x4e2173 fild dword [ebp+0xc] (integer ms delta); fdivp; the times are gTimeMs copies stored by CAESound::SetPosition 0x4fb740 (0x4fb7ce mov ecx,[0xc0fd74], once per m_FrameCounter 0x4fb7c6/0x4fb7e3); callers: AESound.cpp:287, AESoundManager.cpp:43, every frame per moving sound

### S21. src/menu/MenuPages.cpp:564 and :591 HUD clock/counter draw (0x597560 unit)
- Pattern: 3 — `gClockFlashFrames++ ... > 50`, `gCounterFlashFrames[i]++ ... > 50` (flash duration in frames; the phase uses gFlashFrame).
- Effect at 165 fps: the "new timer/counter" flash lasts 0.3 s instead of 1.7 s.
- Impact: LOW
- Confidence: high
- Fix: duration on gTimeMs (1667 ms).
- Status: FIXED (batch 3)
- Patch: MenuPages.cpp:565/598, flash counters += PortTicks30()
- Evidence: 0x597560 (CHud::DrawMissionTimers): 0x597750 inc ax; 0x597758 cmp ax,0x32 (clock flash frames); 0x597902 inc eax; 0x597906 cmp ax,0x32 (counter flash frames); the phase is 0x597781/0x597911 test byte [0xc0fd40],4 (already moved to time in the port by the gFlashFrame macro, src/platform/Timer.h:19); caller: HUD draw, every frame

## Cross-scope notes (not in my folders)
- src/Entity/Ped/PlayerInfo.cpp:748 CPlayerInfo display-money step per frame: HUD money counter rolls 5.5x faster.
- src/Entity/Vehicle/AutoPilot.cpp:155 GetTimeElapsedInMilliseconds truncates ms per frame (see #4).
- SCM-side loops (`WAIT 0` with fixed `+=` or random rolls) cannot be fixed in C++; opcodes #2/#3 are the common ones.

## Checked, not reported
Audio doppler/position timing, collision/door/explosion audio (gTimeMs), twin-loop swaps (gTimeMs), radio/ambience/cutscene managers (event based), AudioZones `&0xf` (check cadence only), Radar airstrip `&4` (cadence only), radar range (state), HUD fades (GetTimeElapsedInMilliseconds), cutscene clocks (float time), script `+=@` opcodes (scaled), 0x5a7/0x815 (scaled), IsVehicleStopped/IsPedStopped (scaled), AESound frame delay (1 frame).

### S22. src/Audio/Entities/AEFrontendAudioEntity.cpp AddAudioEvent (0x4e8030), m_LastFrameGeneral / m_LastFrameMissionComplete
- Pattern: 3 — one-shot frontend chimes (pickups, garages, rampage, script) limited to one per 5 frames.
- Effect at 165 fps: in bursts (several pickups or rampage kills close together) one chime per 30 ms instead of per 167 ms.
- Impact: LOW
- Status: FIXED (batch 3)
- Evidence: frame counter [0xc0fd40] compared with +0x84 + 5 at 0x4e861e, 0x4e8729, 0x4e892a (stores 0x4e864f, 0x4e875a, 0x4e895b) and +0x88 + 5 at 0x4e9228 (store 0x4e9259). Callers: Pickups, Garages, Darkel, CFx, WeaponProjectiles, AEScriptAudioEntity (one-shot events).
- Patch: AEFrontendAudioEntity.cpp:116/232/250/287/385, above 30 fps 167 ms of gTimeMs between chimes (as S13)

