# camera-render: frame-rate-dependent sites in src/Camera, src/render, src/Fx

Step ratio used below: 30 fps step = 50/30 = 1.667; at 165 fps gTimeStep = 0.303 (5.5x more frames).

### C1. src/Fx/FireUpdate.cpp:184 CFire::ProcessFire (0x54a290)
- Pattern: 4 — `if (m_nNumGenerationsAllowed > 0 && !(rand() & 0x7f)) { ... StartFireAt(p, gen - 1, ...) }` (asm 0x54a845 `test al,0x7f`)
- Effect at 165 fps: each burning fire tries to spawn a child fire 2-3 m away 1/128 per FRAME: 1.3/s instead of 0.23/s. Molotovs, burning cars and explosions spread into fire fields much faster and larger (up to the 25-fire cap).
- Impact: HIGH (gameplay: fire spread, damage, mission fires)
- Confidence: high (CFireMgr::Update runs once per frame, from GameStep.cpp:311; checked against the asm)
- Fix: when gTimeStep < 50/30 only: keep the rand() call (same sequence of calls) and replace the test with a port-only random `rand01 < (1/128) * gTimeStep/(50/30)`. At gTimeStep >= 50/30 run the original test unchanged (the same rule as the particle gate).
- Status: FIXED cc9802ba
- Patch: FireUpdate.cpp:184, above 30 fps rand() kept, PortChance(PortK()/128)
- Evidence: 0x54a836 cmp byte [esi+0x20],0; jle; 0x54a840 call rand (0x853e0c); 0x54a845 test al,0x7f; jne 0x54a986; then counts active fires (0x54a854-0x54a88a) and 0x54a88c cmp ecx,0x19 (25 cap); 0x54a97e call StartFireAt 0x54a170. No read of 0xc0fd50/0xc0fd4c in the block (the only gTimeStep reads are at 0x54a2a1, 0x54a3f2, 0x54a48f, 0x54a807, other branches); caller: CFireMgr::Update (0x54ac90) calls ProcessFire for every active record; gFireManager.Update() runs every game step from src/platform/GameStep.cpp:311

### C2. src/Fx/Fire.cpp:252 UpdateFireGridCell (0x549960)
- Pattern: 3 — `x = m_FrameCounter & 31; y = (m_FrameCounter >> 5) & 31; grid[x][y] 6->5->4->0`
- Effect at 165 fps: StartFireAt (0x54a170, Fire.cpp:750) blocks new fires in a 1 m grid cell while it is non-zero. Each cell decays once per 1024 frames, and a cell needs 3 steps to clear: 102 s at 30 fps, 18.6 s at 165 fps. Fire can start again in the same spot 5.5x sooner. Together with #1 this gives much more fire.
- Impact: HIGH (with #1)
- Confidence: high (called once per frame from GameStep.cpp:309)
- Fix: a port-only 30 fps tick counter (float, += gTimeStep/(50/30) per frame, seeded from m_FrameCounter); run the decay once for each whole tick passed, with the tick count as the cell index. At exactly 50/30 this is one call per frame with the same index sequence. (A gTimeMs window would not keep 30 fps exactly unchanged.) The same counter fits C14 and C18.
- Status: FIXED cc9802ba
- Patch: Fire.cpp:250, cell update runs PortTicks30() times on a port tick index (m_FrameCounter at 30 fps)
- Evidence: 0x549960 mov ecx,[0xc0fd40]; and eax,0x1f / shr ecx,5; and ecx,0x1f; cell [0xbfee48+x*32+y]; 4 -> 0 (0x54998e), 5/6 -> dec (0x549989). No time step. StartFireAt (0x54a170) returns early while the cell is non-zero and sets it to 6; caller: called once per game step from src/platform/GameStep.cpp:309

### C3. src/Fx/FireUpdate.cpp:199 CFire::ProcessFire (0x54a290)
- Pattern: 4 — `if (m_Strength <= 2.0f && m_nNumGenerationsAllowed && !(rand() & 0xf))` merges a weak fire nearby: +1 strength, burn time extended to now+7000
- Effect at 165 fps: fires merge and grow 5.5x as often, so they become stronger and burn longer (bigger fx, more damage, bigger lights and shadows).
- Impact: MED
- Confidence: high (asm 0x54a9a9 `test al,0xf`)
- Fix: chance (1/16) * gTimeStep/(50/30), only when gTimeStep < 50/30 (as C1).
- Status: FIXED 716448e2
- Patch: FireUpdate.cpp:212, merge chance scaled (as C1)
- Evidence: 0x54a986 fld [0x8a1f38]=2.0; fcomp [esi+0x1c] (strength <= 2); 0x54a99a cmp byte [esi+0x20],0; 0x54a9a4 call rand; 0x54a9a9 test al,0xf; jne. No time step in the block; caller: same as C1 (ProcessFire per active fire, per game step)

### C4. src/Fx/FireUpdate.cpp:148 CFire::ProcessFire (0x54a290)
- Pattern: 4 — `if (!(rand() & 0x1f))` sets fire to every vehicle within 2 m (a BMX instead sets the player on fire and bursts a tyre)
- Effect at 165 fps: cars next to a fire catch fire about 5.5x sooner (mean 1.07 s -> 0.19 s).
- Impact: MED
- Confidence: high (asm 0x54a5f0 `test al,0x1f`)
- Fix: chance (1/32) * gTimeStep/(50/30), only when gTimeStep < 50/30 (as C1).
- Note: the `rand() & 3` object loop (line 169) is correct: its damage is `gTimeStep * 8`.
- Status: FIXED 716448e2
- Patch: FireUpdate.cpp:148, car-ignite chance scaled (as C1)
- Evidence: 0x54a5eb call rand; 0x54a5f0 test al,0x1f; jne 0x54a75e; then the vehicle pool loop (0x54a5f8 mov eax,[0xc018ac], slot size 0xa18). No time step; caller: same as C1

### C5. src/Camera/Camera.cpp:2308 CHandShaker::Process (0x51a240) — twitch chance
- Pattern: 6 — `ms = (int)(gTimeStepNonClipped/50*1000); frames = ms/33.33; maxTwitch = (int)(twitchFreq*frames); if ((int)(r*(maxTwitch-1))+1 == 2) kick`
- Effect at 165 fps: the chance of a kick per frame is about 1/(maxTwitch-1), and maxTwitch gets smaller as fps goes up. With twitchFreq 20 (gHandShaker[0], idle cam, DW cinematic cams, shake presets 2 and 4): 30 fps = 1/18 per frame = 1.7 kicks/s; 120 fps = 1/3 = 40/s; 165 fps = 1/2 = 82/s. Presets with 10/15 never kick at 165 fps. The handheld "shaky cam" (idle cam after 90 s, cinematic camera button, scripted ProcessShake) jitters violently.
- Impact: MED (visual, obvious in those cams)
- Confidence: high
- Fix: when gTimeStepNonClipped < 50/30: compute maxTwitch with the 30 fps value ms = 33 (frames = 33/33.333 = 0.99, as the original gets at 30 fps; NOT frames = 1, which gives 1/19 instead of 1/18), take p30 = the chance of `(int)(r*(maxTwitch-1))+1 == 2`, and kick with a port-only random `< p30 * gTimeStepNonClipped/(50/30)`. Keep the original code at >= 50/30. Note this function uses gTimeStepNonClipped, not gTimeStep.
- Status: FIXED 716448e2
- Patch: Camera.cpp:2321, above 30 fps the kick chance of a 30 fps frame (PortChance), scaled by gTimeStepNonClipped/(50/30)
- Evidence: 0x51a453 fld [0xc0fd4c]; fdiv [0x8a1d38]=50.0; fmul [0x8a1ee0]=1000.0; fistp (ms, truncated); fdiv [0x8adb08]=33.3333; fild [esi+0x8c] (twitchFreq, int); fmul; _ftol; lea edi,[eax-1]; rand&0xffff*3.05e-5; fimul; _ftol; inc eax; 0x51a4c1 cmp eax,2; jne. Numbers rechecked: 30 fps ms=33, frames 0.99, maxTwitch=(int)19.8=19, p=1/18; 120 fps ms=8, maxTwitch 4, p=1/3; 165 fps ms=6, maxTwitch 3, p=1/2; twitchFreq 10/15 give maxTwitch 1/2 at 165 fps = never; caller: CCamera::Process (0x5397c0) -> ProcessShake -> ProcessShakeAtTime (Camera.cpp:6326, per frame while a shake runs); idle cam Camera.cpp:2703 and the handheld cam Camera.cpp:2410 call gHandShaker[0].Process every frame of those modes

### C6. src/Camera/Camera.cpp:2302 CHandShaker::Process (0x51a240) — per-frame random push
- Pattern: 5 — `velX += motion.x * rand * s` (the sign pushes back toward 0), applied each frame with no time step. Position is integrated with `vel * frames` (scaled).
- Effect at 165 fps: the restoring push is 5.5x stronger per second, so the shake oscillates about 2.3x faster. Same cams as #5.
- Impact: MED (visual)
- Confidence: high
- Fix: scale d[] by gTimeStepNonClipped/(50/30) (the step this function already uses). Not by `frames`: that is 0.99 at 30 fps, so 30 fps would change.
- Status: FIXED 716448e2
- Patch: Camera.cpp:2303, restoring push *gTimeStepNonClipped/(50/30) above 30 fps
- Evidence: 0x51a428 fld [esi+0x24]; fadd [ebp-0x3c]; fstp [esi+0x24]; 0x51a439 fld [esi+0x28]; fadd [ebp-0x38]; fstp; 0x51a44a fld [esi+0x2c]; fadd [ebp-0x34]; fstp: vel += d with no time factor; the first time-step read (0xc0fd4c) comes after it at 0x51a453; caller: same as C5

### C7. src/Camera/Camera.cpp:14777 CCamera::Process (0x5397c0)
- Pattern: 1 — `DrunkRotation += 5.0f;` (degrees, per frame while gShakeStrength > 0)
- Effect at 165 fps: gShakeStrength = player drunkenness/255 (PlayerPedControl.cpp:1092). The drunk camera sway turns 825 deg/s instead of 150 deg/s: a fast wobble, not a slow swim.
- Impact: MED (visual, very obvious when drunk)
- Confidence: high
- Fix: `DrunkRotation += 5.0f * gTimeStep/(50/30)`.
- Status: FIXED 716448e2
- Patch: Camera.cpp:14836, DrunkRotation += 5*PortK()
- Evidence: 0x53a815 fld [0xbfc06c]; fadd qword [0x8a1f28]=5.0; fstp [0xbfc06c]; no time-step read in the block; caller: CCamera::Process (0x5397c0), once per frame from the render/update loop, inside `if (gShakeStrength > 0)`

### C8. src/render/PostEffects.cpp:743 HeatHazeFX (0x740920)
- Pattern: 6 — `gD_cdaa68[i] -= (int)(gTimeStep * 0.5 * gD_cda798[i]);` (speed by quality mode: 12..17, 6..9, 4..7, 5..7; int truncated per frame)
- Effect at 165 fps: 0.1515*speed truncated: blocks with speed <= 6 get 0 and do not rise, 7..13 rise 1 px a frame, 14..17 2 px. Quality modes 2-4 (speeds 4..7) are almost all frozen; mode 0 (12..17) rises at 165-330 px/s instead of 300-420 px/s. The heat haze (desert, fires, jet exhaust) is frozen or uneven.
- Impact: MED/LOW (visual)
- Confidence: high
- Fix: when gTimeStep < 50/30: per-frame move = (int)((50/30) * 0.5 * speed) * gTimeStep/(50/30), with the fraction kept in a port-only float side array (the truncated 30 fps rate, so the speed per second matches the original's; a plain float position of gTimeStep*0.5*speed would not truncate and would be faster than the original). Original code at >= 50/30.
- Status: FIXED 716448e2
- Patch: PostEffects.cpp:743, above 30 fps each block rises at the truncated 30 fps rate *PortK(), fraction kept per block
- Evidence: 0x740ed8 fld [0xc0fd50]; fmul qword [0x8a1dd0]=0.5; 0x740f25 fimul [eax+0xcda798]; 0x740f3c call _ftol (0x853e30, truncation); 0x740f44 sub [ecx+0xcdaa68],eax; jns; caller: PostEffects screen-mode pass (PostEffects.cpp:1599-1613) calls HeatHazeFX every rendered frame while gHeatHazeFX is set or the weather heat-haze control is non-zero

### C9. src/Camera/Camera.cpp:3761 and :11512 Process_M16_1stPerson (0x51d100) / Process_AimWeapon (0x52ed00)
- Pattern: 1 — `m_fHorizontalAngle += CTheScripts::fCameraHeadingStepWhenPlayerIsAttached;` (per frame until the scripted heading is reached)
- Effect at 165 fps: script-driven camera turns for an attached player (turret or attached-aiming missions) are 5.5x faster, almost snaps.
- Impact: LOW/MED (mission-specific)
- Confidence: high (per frame, no time step)
- Fix: step * gTimeStep/(50/30) (keep the "close enough" test against the scaled step).
- Status: FIXED 716448e2
- Patch: Camera.cpp:3781/11552, heading step *PortK()
- Evidence: 0x51d50a fld [0xabbe18] ... 0x51d577 fadd [esi+0xbc] / 0x51d585 fsubr [esi+0xbc]; fstp [esi+0xbc] (M16_1stPerson); 0x52f443 fld [0xabbe18] ... 0x52f4b4 fadd [esi+0xbc] / 0x52f4c2 fsubr [esi+0xbc] (AimWeapon). The step is added as is, no 0xc0fd50 read in either block; caller: CCam::Process (0x534e40) switch: modes 0x2d/0x2e -> Process_M16_1stPerson, 0x41 -> Process_AimWeapon (Camera.cpp:13428-13435), once per frame for the active cam

### C10. src/Camera/Camera.cpp:8806 (also 8811, 9277/9282, 9391/9396, 9503/9508, 9585/9590) Process_DW_* cams (0x528820, 0x5298b0, 0x529e00, 0x52a2b0, 0x52a750)
- Pattern: 3 — `if (timeout-- == 0) exit cam` when the line of sight is blocked; gTimeOutDefault = 100 (30 for BirdyCam) frames
- Effect at 165 fps: the cinematic camera (car "cinema" button, plane spotter/plane cams) gives up after 0.6 s of blocked view (3.3 s at 30 fps), so it cuts much more often.
- Impact: LOW
- Confidence: high
- Fix: port-only float counters: -= gTimeStep/(50/30) when blocked, += the same when clear (clamp as before); exit when it was <= 0 before the step. At exactly 50/30 the steps are 1, as the original. BirdyCam (0x528f70, Camera.cpp:9142-9150, default 30 = 1 s at 30 fps, 0.18 s at 165 fps) has the same counter and needs the same fix.
- Status: FIXED (batch 3)
- Patch: Camera.cpp:8877/9221/9364/9486/9606/9696, blocked-view timeout steps once per 30 fps tick (PortTicks30 loop)
- Evidence: CamManCam 0x528e0c mov eax,[0xbfd3ec]; blocked: dec eax; store; test ecx,ecx; jne (exit when the old value was 0: 0x528e2b mov byte [0xbfc0a5],1); clear: inc eax; cmp with [0x93f4a0] (=100); clamp. The same shape for PlaneSpotter [0xbfd414] (0x529d4c-0x529d74) and the other DW cams; no time-step read; caller: CCamera::Process -> the DW cinematic cam switch (Camera.cpp:10064-10084), once per frame for the active cam

### C11. src/Camera/Camera.cpp:6654 CIdleCam::IsTargetValid (0x5247d0) + ProcessTarget :6724
- Pattern: 3 — `m_TargetLOSCounter++` per blocked frame; `> m_TargetLOSFramesToReject (14)` drops the target
- Effect at 165 fps: the idle cam drops a target after 85 ms of blocked view (470 ms at 30 fps), so it switches targets jumpily.
- Impact: LOW
- Confidence: med (called per idle-cam frame)
- Fix: a port-only float counter: += gTimeStep/(50/30) per blocked check, compared with 14 as before (a limit scaled by the current gTimeStep does not handle variable frame times). The counter resets stay.
- Status: FIXED (batch 3)
- Patch: Camera.cpp:6720, m_TargetLOSCounter on Port30Tick() only
- Evidence: 0x5248d9 mov eax,[esi+0x54]; lea ecx,[eax+1]; mov [esi+0x54],ecx; 0x5248e2 cmp eax,[esi+0x50]; jle (counter +1 per blocked check, no time step); caller: CIdleCam::ProcessTarget (0x524900) calls IsTargetValid (up to twice per frame); it is called from the idle cam process at Camera.cpp:9606, once per idle-cam frame

### C12. src/Camera/Camera.cpp:6025-6032 CCamera::StartTransition (0x522050), used at :14645-14676 CCamera::Process
- Pattern: 6 — the transition momentum is `m_deltas` / `m_f*SpeedOverOneFrame` (KeepTrackOfTheSpeed :652, the change over ONE frame), added once as `start + speed * interValue`
- Effect at 165 fps: the per-frame delta is 5.5x smaller, so camera cuts and blends (enter/exit car, aim, mode changes) lose the original carry-through drift. Blends look stiffer.
- Impact: LOW (visual)
- Confidence: med
- Fix: scale the copied deltas by (50/30)/gTimeStep in StartTransition (only when gTimeStep < 50/30; the deltas were measured over the previous frame, close enough). Impact is small: a car at 30 m/s moves 1 m per 30 fps frame, 0.18 m per 165 fps frame.
- Status: FIXED (batch 3)
- Patch: Camera.cpp:6078, copied transition speeds *1/PortK() (cap 10x)
- Evidence: StartTransition 0x5229a4-0x522a3a copies the active cam's per-frame deltas as raw dwords (mov ecx,[eax+0x298] -> [esi+0x8b4] ... fld [eax+0x1b4] -> [esi+0xf8], [eax+0x1b8] -> [esi+0x108], [eax+0x1e8] -> [esi+0x114]); no time-step read; KeepTrackOfTheSpeed (0x516380) has no read of 0xc0fd50 either; caller: KeepTrackOfTheSpeed runs every frame for the active cam; StartTransition runs on a camera mode change and the transition blend then runs every frame (CCamera::Process). The values are measured per frame, so the size of the carry-through depends on the frame rate even though the start is an event

### C13. src/render/Clouds.cpp:488 FogBallsStep_72eda0 (0x72eda0, called at the end of RenderLowFog 0x72ef20)
- Pattern: 1 — `p->x = gFogBallSpeed[i] * wx + p->x;` with wx = wy = 0.06 (constant, InitCloudState_72b960)
- Effect at 165 fps: low fog banks (SF mornings) drift 5.5x faster. Alpha fade is already time-stepped.
- Impact: LOW (visual)
- Confidence: high (asm reads 0xccd9a8 with no time step)
- Fix: multiply the drift by gTimeStep/(50/30).
- Status: FIXED (batch 3)
- Patch: Clouds.cpp:489, fog-ball drift *PortK()
- Evidence: 0x72edda mov ecx,[0xccd9a8] (wx), [0xccd9ac] (wy); 0x72ee30 fmul [ebp-0x28]; fadd [esi] / 0x72ee3e fmul; fadd [esi+4] (pos += speed*wind, no time step); the fades use [0xc0fd50] at 0x72ee85/0x72eec9. 0xccd9a8 is written only by the init 0x72b9a7 (0.06); caller: RenderLowFog (0x72ef20) ends with this step; it runs each rendered frame while gLowFog != 0

### C14. src/Fx/Birds.cpp:299 UpdateBirds (0x72a630)
- Pattern: 3 — `(CTimer::m_FrameCounter & 0x1ff) == 6` spawn check; `gBirds[m_FrameCounter % 6]` far-removal
- Effect at 165 fps: flocks try to spawn every 3.1 s instead of 17 s, so there are many more birds (up to 6).
- Impact: LOW (visual)
- Confidence: high
- Fix: use the port-only 30 fps tick counter from C2 in place of m_FrameCounter, and test only on frames where its whole value changed (at most once per tick). A gTimeMs window would not keep 30 fps exactly unchanged.
- Status: FIXED (batch 3)
- Patch: Birds.cpp:300, 30 fps tick index replaces m_FrameCounter (spawn test and far-bird slot)
- Evidence: 0x72a68a mov edx,[0xc0fd40]; and edx,0x1ff; cmp edx,6; jne (spawn); 0x72a949 mov ecx,[0xc0fd40]; mul 0xaaaaaaab (% 6, far-bird removal); caller: called from 0x54be39 (game step, src/platform/GameStep.cpp:336), once per frame

### C15. src/Camera/Camera.cpp:14851 CCamera::Process (0x5397c0)
- Pattern: 6 — `m_fCameraAverageSpeed` = average distance moved PER FRAME over N frames
- Effect at 165 fps: 5.5x smaller. Its only reader, AERadioTrackManager.cpp:1392 (`> 0.9f ? 4000 : 2000`, on a radio station change), needs 148 m/s of camera speed at 165 fps instead of 27 m/s at 30 fps, so it almost never picks the 4000 ms wait.
- Impact: LOW (audio)
- Confidence: high
- Fix: divide each frame's distance by gTimeStep/(50/30) when accumulating (factor 1 at 30 fps).
- Status: FIXED (batch 3)
- Patch: Camera.cpp:15026, camera distance per frame /PortK() before the average speed sum
- Evidence: 0x53abd1 mov ecx,[esi+0x94]; fadd [esi+0x128]; inc [esi+0x98]; cmp [esi+0x98],ecx; jne; fidiv; fstp [esi+0x124]: the sum of per-frame distances / frame count, no time step. Reader 0x4f70da fld [0xbfc56c] (gCamera 0xbfc448 + 0x124); fcomp [0x8a1e08]; caller: CCamera::Process (0x5397c0), once per frame

### C16. src/Camera/Camera.cpp:13307 CCam::Process (0x534e40)
- Pattern: 2 — `m_fSpeedVar = 0.105 * speed + 0.895 * m_fSpeedVar;` per frame
- Effect at 165 fps: smoothing is 5.5x faster. m_fSpeedVar goes to the Process_* modes as SpeedVar. FollowCar_SA/FollowPed_SA ignore it, so little is visible (older modes only).
- Impact: LOW
- Confidence: med
- Fix: `k = pow(0.895, gTimeStep/(50/30))`.
- Status: FIXED (batch 3)
- Patch: Camera.cpp:13475, m_fSpeedVar smoothing 0.895^PortK()
- Evidence: 0x535145 fld [esi+0xd4]; fmul qword [0x8adda8]; fld [ebp-8] (speed); fmul qword [0x8adda0]; faddp; fstp [esi+0xd4]: a plain per-call EMA; the time-step reads of the function (0x5352a0 onward) are after it; caller: CCam::Process (0x534e40), once per frame for the active cam

### C17. src/Camera/Camera.cpp:12216 Process_FollowPed_SA (0x530790)
- Pattern: 1 — during a fade (`FadeValue > 200`) with the mouse cam: `stickAlphaOffset = ±0.05f` per frame to return the pitch to default
- Effect at 165 fps: the pitch snaps back 5.5x faster during fades (mostly hidden by the fade).
- Impact: LOW
- Confidence: high
- Fix: 0.05f * gTimeStep/(50/30).
- Status: FIXED (batch 3)
- Patch: Camera.cpp:12350, fade pitch step 0.05*PortK()
- Evidence: after 0x531b9b mov dl,[0xccef37] (FadeValue): 0x531bf0 fld qword [0x8a1e28]=0.05 (defaultAlpha - 0.05 test), 0x531c07 fld [0x8a3244]=0.05 / 0x531c45 fld [0x8a62a8]=-0.05 stored as stickAlphaOffset and added to alpha [edi+0xac]; no time-step read in the block; caller: CCam::Process -> Process_FollowPed_SA (0x530790), once per frame on foot with the mouse cam

### C18. src/Fx/Corona.cpp:1012 / :1014 CEntity::ProcessLightsForEntity (0x731390)
- Pattern: 3 — flag 0x200: `(key + m_FrameCounter) & 3` (on 1 frame in 4); flag 0x1000: `(m_FrameCounter + key) & 0x3f` (full on 1 frame, half on 1 frame, off 62 frames of 64)
- Effect at 165 fps: flickering model lights flicker at 41 Hz instead of 7.5 Hz (reads as steady dim). The 0x1000 strobe blinks every 0.39 s for 12 ms instead of every 2.1 s for 67 ms. The other flash patterns use gTimeMs.
- Impact: LOW (visual)
- Confidence: high
- Fix: use the port-only 30 fps tick counter from C2 (whole part) instead of m_FrameCounter. gTimeMs/33 would change 30 fps (33.3 ms frames).
- Status: FIXED (batch 3)
- Patch: Corona.cpp:811/1030, flicker and strobe on a 30 fps tick index (PortLightTick)
- Evidence: 0x731b06 mov ecx,[0xc0fd40]; test eax,0x200; add edx,ecx (key); test dl,3; je -> else fst intensity=0; 0x731b20 test eax,0x1000; add ecx,[ebp-0x28]; and ecx,0x3f; k==0 full, k==1 fmul 0.5 (0x731b3d), else 0; caller: CEntity::PreRender (0x545dc0, call at 0x545dea) and the vehicle path (call at 0x71051f) call it every frame for visible entities with lights

### C19. src/Fx/FxEmitterBP_c.cpp:160 FxEmitterBP_c::Render (0x4a99f0), trail mode 2
- Pattern: 6 — `k = gTimeStep / 50.0; prev = pos - k*vel - oldCamPos` (streak length = one frame of motion)
- Effect at 165 fps: motion-streak particles (sparks, glass, debris, water drops with trail mode 2) are 5.5x shorter. They look like dots.
- Impact: LOW (visual)
- Confidence: high
- Fix: k = max(gTimeStep, 50/30)/50, and multiply the camera-delta part (oldCamPos - camPos) by max(1, (50/30)/gTimeStep). At 30 fps and below both factors are the original's.
- Status: FIXED (batch 3)
- Patch: FxEmitterBP_c.cpp:166, trail mode 2 uses the 30 fps step; camera delta *1/PortK() (cap 10x)
- Evidence: 0x4a9e46 fld [0xc0fd50]; fdiv qword [0x8a1d38]=50.0; fstp [ebp+8] (k); then k*vel and the old camera position (m_cameraMatrixOld) for the trail; caller: FxEmitterBP_c::Render (0x4a99f0, vtable) is called for every emitter of every visible fx system each rendered frame

### C20. src/Fx/FxInfo.cpp:295 FxInfoNoise_c::GetValue (0x4ac280) and :497 FxInfoJitter_c::GetValue (0x4acd00)
- Pattern: 6 — a random kick of size `v * dt` per update (a random walk: the spread per second goes with sqrt(dt))
- Effect at 165 fps: smoke and fire swirl/jitter is about 2.3x weaker, so the particles look calmer and straighter.
- Impact: LOW (visual)
- Confidence: med
- Fix: `s = v * dt / sqrt(gTimeStep/(50/30))` when gTimeStep < 50/30 (the same variance per second; factor exactly 1 at 30 fps). The proposed `v * sqrt(dt/30)` is not exactly dt at 30 fps and ignores the system's m_timeMult in dt.
- Status: FIXED (batch 3)
- Patch: FxInfo.cpp:310/519, noise/jitter kick /sqrt(PortK())
- Evidence: Noise 0x4ac32c fmul [ebp+0x10] (dt argument) = v*dt, then added to vel and the speed restored; Jitter 0x4acdaa fmul [ebp+0x10] = v*dt, added to pos. No sqrt. UpdateParticle (0x4a8a50) writes mv.m_pos/m_vel back into the particle, so both accumulate (random walk); caller: FxEmitterBP_c::UpdateParticle -> CFxInfoList::ProcessMovement for every live particle, every frame

### C21. src/Fx/CFx.cpp:1835 CFx::AddWater (0x4a6200) (and AddSparks :1594), a side effect of the particle gate
- Pattern: 6 — `count = max(1, (int)|vel * gTimeStep|)`: particles per frame go with the distance moved, then the gate in FxEmitterParticles.cpp thins each one with the chance 30/fps
- Effect at 165 fps: count at 30 fps is above 1 only for |vel| >= 1.2 units/step (60 m/s, 216 km/h); at 165 fps it stays 1 up to 6.6 units/step. So above 60 m/s a vehicle in water gives 2x fewer splash particles (3x above 90 m/s, and so on), because the gate already scales for frame rate and the per-distance count drops it again. Normal speeds are correct.
- Impact: LOW
- Confidence: med
- Fix: when the gate is active, compute count with the 30 fps step (`vel * 50/30`) and keep the spacing.
- Status: FIXED (batch 3)
- Patch: CFx.cpp:1827, AddWater count and spacing use the 30 fps step above 30 fps (AddSparks not changed)
- Evidence: 0x4a6432 fld [0xc0fd50]; vel*step for x,y,z; sqrt (0x853d40); _ftol (0x853e30); 0x4a6484 cmp eax,1; jge / mov ebx,1 (count = max(1,(int)|vel*step|)). Same as the source; the frame-rate problem is the interaction with the port's gate (FxEmitterParticles.cpp PortFxParticleDue); caller: CFx::AddWater is called per frame for each wheel/hull in water of a moving vehicle (with its own m_FrameCounter &1/&3 thinning)

### C22. src/Camera/Camera.cpp:12238-12243 Process_FollowPed_SA (0x530790) and :12702-12707 Process_FollowCar_SA (0x5321c0)
- Pattern: 6 — `if (fabs(gOldAlpha - alpha) < 0.0001f) alpha = gOldAlpha;` (the same for beta): a per-frame dead band
- Effect at 165 fps: camera drift slower than 0.0165 rad/s (0.95 deg/s; 0.17 deg/s at 30 fps) is frozen. The auto-align behind the player stops a little earlier (a residual of under 1 deg).
- Impact: LOW
- Confidence: med
- Fix: tolerance * gTimeStep/(50/30).
- Status: FIXED (batch 3)
- Patch: Camera.cpp:12386/12859, dead-band tolerances *PortK()
- Evidence: FollowPed 0x531ce7 fld [0x93f5bc] (gOldAlpha); fsub [edi+0xac]; fabs; fld [0x93f5b8]=1e-4; fcompp; snap; fstp [0x93f5bc]; the same for beta 0x531d28-0x531d63 ([0x93f5b4]/[0x93f5b0]); FollowCar 0x53390f-0x53398b ([0x93f5f8]/[0x93f5f4], [0x93f5f0]/[0x93f5ec]). The tolerances are never written in the exe (constant 1e-4); no time step; caller: Process_FollowPed_SA / Process_FollowCar_SA, once per frame for the active cam


## Checked and correct (not reported)
- Fx core: FxManager/CFxSystem/FxEmitterBP_c::Update/UpdateParticle, emission (dt*rate), Friction pow(v, dt*50), Force/Wind/Attract * dt. FxSystem looping and culling: all dt-based.
- Particles from FxEmitterBP_c::Render smoke (prt_smoke_huge), CFx::Add* and all CFxSystem::AddParticle(Mat) callers in scope go through the existing gate. The `m_FrameCounter & 1 / & 3` thinning in AddWater, VehicleWaterSpray, AddSparks keeps its ratio with the gate.
- About the brake smoke report: no particle path in src/Fx skips the gate, and continuous emitters use dt. The extra skid smoke is therefore likely on the vehicle side: how often or how long skid smoke is triggered (wheel lock and skid state) is frame-dependent. For the vehicle group.
- Camera FollowCar_SA/FollowPed_SA/AimWeapon/1stPerson/M16/Rocket/WheelCam/DeadBaby: rates use gTimeStep or pow(k, gTimeStep). IdleCam ticker uses ms. Shake decay uses gTimeMs. Zoom ApproachZoom uses gTimeStep.
- Coronas fade, Clouds scroll/height fade/low-fog fade, MarkerQueue rotation, MarkerRecords phase, Skidmarks (100 ms sampling), PlaneTrail, set pieces (40 s gate), night vision count: time-based.
- Cloud rotation/shift Func_72b400 (Birds.cpp:562): unscaled, but gCloudRot/gCloudShift have no reader in the exe: dead.
- Outside scope, seen in passing: src/Entity/Entity.cpp:1301 `mi->m_nAlpha += 16` (model fade-in per frame) and Vehicle.cpp AddExhaustParticles `(modelIndex + m_FrameCounter) & 1` (fine with the gate).
