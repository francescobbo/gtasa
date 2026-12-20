# Frame-rate-dependent sites: src/Tasks/ (group: tasks)

Scope: src/Tasks/ (all subfolders). Read-only scan. Ratio used below: 165 fps / 30 fps = 5.5x.
Gravity reference: ped z speed falls by 0.008 * gTimeStep per frame.

Validation note (2026-12-20): k = gTimeStep / (50/30) (exactly 1.0 at the 30 fps step). "Tick gate" = `Port30Tick()` (one port flag, set once per frame when an accumulator of gTimeStep passes 50/30, remainder carried; true on every frame at 30 fps). A roll or counter that runs only on tick frames keeps the 30 fps rand() sequence and counts unchanged and has the 30 fps rate at any higher frame rate; an extra rand() call at 30 fps would change the sequence, so the fixes avoid it.

### T1. src/Tasks/TaskManager.cpp:171-175 CTaskSimpleInAir::ProcessPed (0x6ac750)
- Pattern: 3 — `if (++m_nProcessCounter > ms_iNumStuckFallingFramesBeforeQuitting /*10*/) { ped->m_nPedFlags |= 1; hit = true; }` while `-0.05 < moveSpeed.z <= 0` (fall glide only)
- Effect at 165 fps: the "stuck while falling" test counts frames. When a fall starts, z speed needs about 6.25 time-step units (125 ms) to pass -0.05. At 30 fps that is about 4 frames, so the 10-frame limit is never reached. At 165 fps it is about 21 frames, so after 11 frames (66 ms) every fall-glide ped (walk/run off a ledge) is flagged "standing" in mid air and the in-air task ends (`return true`). Possible results: landing anim or stutter in mid air, the fall restarting, odd fall-damage or fall-anim behaviour. Asm checked: `add [esi+0x28],1; cmp eax,[0x948de0]` at 0x6acb63.
- Impact: HIGH (player movement, every ledge drop)
- Confidence: med-high (logic and asm confirmed; in-game effect not seen)
- Fix: tick gate the count: `if (Port30Tick()) ++m_nProcessCounter;` (the reset to 0 stays per frame). Not `GetTimeElapsedInMilliseconds()` vs 333 ms: with the port's ms carry (Timer.cpp) 30 fps frames are 33/34 ms, so 10 frames can pass 333 and the limit trips one frame early. A float sum of gTimeStep vs 10 * (50/30) has the same rounding risk.
- Status: FIXED cc9802ba
- Patch: TaskManager.cpp:172, ++m_nProcessCounter only on Port30Tick()
- Evidence: 0x6acb48 fld [edi+0x4c] (move speed z); fld [0x948de4] (-0.05); fcompp; 0x6acb63 add [esi+0x28],1; cmp eax,[0x948de0] (=10); jle; or [edi+0x46c],1 (standing flag): a pure frame count, no read of 0xc0fd50/0xc0fd74 in the block; caller: CTaskSimpleInAir::ProcessPed (simple task, run every frame by the task manager while the ped is in the air)

### T2. src/Tasks/TaskTypes/TaskComplexPartner.cpp:750 CTaskComplexPartner::ControlSubTask (0x6b0670)
- Pattern: 3 — `if (++field_70 > 150 && m_pSubTask->MakeAbortable(ped, 1, 0)) return 0;` (sub task 0x387 go-to-point-and-stand-still)
- Effect at 165 fps: the walk to the meeting point times out after 0.9 s, not 5 s. Partner tasks (deals, greetings, shoves, chats between peds, gang greet) abort before the peds meet, so these scenes are often missing.
- Impact: MED-HIGH (ambient AI and some mission or gang interactions)
- Confidence: high (runs every frame in ControlSubTask; field_70 is never scaled)
- Fix: tick gate the increment: `if (Port30Tick()) ++field_70;` (field_70 is a short at +0x70; no float fits there without a layout change). 30 fps unchanged.
- Status: FIXED cc9802ba
- Patch: TaskComplexPartner.cpp:750, ++field_70 only on Port30Tick()
- Evidence: 0x6b06e0 inc word [esi+0x70]; mov ecx,0x96; cmp [esi+0x70],cx; jle (150 frames, no time step); caller: CTaskComplexPartner::ControlSubTask (complex-task ControlSubTask, run every frame)

### T3. src/Tasks/TaskTypes/TaskSimpleFightingControl.cpp:145 CTaskSimpleFightingControl::ProcessPed (0x64b320)
- Pattern: 4 — `else if (m_target->m_type == 3 && field_20 == 0 && RandomFloat(0.0f, 100.0f) < 2.0f * skill / 40.0) { field_20 = RandomRange(500, 2000); move = 2; }`
- Effect at 165 fps: melee AI rolls a "block/guard" chance every frame (2 % at skill 40). At 30 fps about 45 % per second, at 165 fps about 96 % per second. AI fist-fighters guard almost all the time and attack less. (Checked: the guard then lasts 500-2000 ms on the ms clock; mean wait before a guard is 1.67 s at 30 fps and 0.3 s at 165 fps, so the time spent guarding goes from about 43 % to about 80 %.)
- Impact: MED-HIGH (melee combat feel)
- Confidence: high
- Fix: scale the threshold, no extra rand(): `RandomFloat(0,100) < (2*skill/40) * k` (p * k; p is small; exact at k = 1). Or tick gate the roll.
- Status: FIXED cc9802ba
- Patch: TaskSimpleFightingControl.cpp:145, guard threshold *PortK()
- Evidence: 0x64b4b9 cmp [edi+0x20],0; 0x64b4d0 call 0x41cc40 (RandomFloat 0..100 [0x8a24c8]); fld [0x946728] (2.0); fmul skill; fdiv [0x8a1bc8] (40.0); fcompp: per-frame roll, no 0xc0fd50; the guard hold (field_20) counts down in ms (0x64b518 call 0x41cbe0 GetTimeElapsedInMilliseconds), so only the roll is frame-bound; caller: CTaskSimpleFightingControl::ProcessPed (simple task, every frame while fighting)

### T4. src/Tasks/TaskTypes/TaskComplexKillPedOnFoot.cpp:2340-2352 CTaskSimpleFightingControl::CalcMoveCommand (0x644e20)
- Pattern: 4 — `bool bNecessaryMoveFwd = (rand() & 15) == 0; ... else if ((rand() & 63) == 0) return 8; else if ((rand() & 63) == 0) return 10;`
- Effect at 165 fps: called every frame from FightingControl::ProcessPed. AI melee fighters step in/out (7/9) and shuffle sideways (8/10) 5.5x more often: twitchy fighters that circle a lot.
- Impact: MED (melee AI)
- Confidence: high
- Fix: tick gate the three rolls (on a non-tick frame treat them as failed and do not call rand()). An extra rand() against k would change the 30 fps sequence. A per-ped 33 ms timer would also work but needs a field.
- Status: FIXED 716448e2
- Patch: TaskComplexKillPedOnFoot.cpp:2340/2356, move rolls only on Port30Tick()
- Evidence: 0x644f4e call 0x853e0c (rand); test al,0xf; 0x644fc9 call rand; test al,0x3f; 0x644fe0 call rand; test al,0x3f: no time step; caller: CTaskSimpleFightingControl::ProcessPed (src TaskSimpleFightingControl.cpp:167, when the combo set <= 1), every frame

### T5. src/Tasks/TaskTypes/TaskComplexCopInCar.cpp:317 and :345 CTaskComplexCopInCar::ControlSubTask (0x6bda60)
- Pattern: 6 — `float fMoveSpeedSqr = gTimeStep * vTargetCarMoveSpeed.MagnitudeSqr() * 50.0f; if (fMoveSpeedSqr > 1.0f || dist2 > 100.0f) ...`
- Effect at 165 fps: a speed test is scaled by the frame step (original quirk: asm `fmul [0xc0fd50]` at 0x6bdcf1 and 0x6bdf89). At 30 fps the threshold is about 0.11 (5.5 m/s). At 165 fps it is 0.26 (12.8 m/s). Cops on foot next to the player's car keep trying to arrest/drag (do not go back to their car or chase) until the player drives 2.3x faster.
- Impact: MED (police, wanted-level gameplay)
- Confidence: high (asm confirmed)
- Fix: use the 30 fps step: replace `gTimeStep` with `50.0f/30.0f` under GTA_PORT.
- Status: FIXED 716448e2
- Patch: TaskComplexCopInCar.cpp:317/352, speed test uses 50/30 for gTimeStep above 30 fps
- Evidence: 0x6bdcf1 and 0x6bdf89 fmul [0xc0fd50]; fmul [0x8a1d38] (50.0); compared with [0x8a1dcc] (1.0) / fld1: the original scales a speed test by the frame step (original quirk, decomp correct); caller: CTaskComplexCopInCar::ControlSubTask, every frame

### T6. src/Tasks/TaskTypes/TaskGoToPoint.cpp:339 CTaskComplexGoToPointAiming::ControlSubTask (0x6921d0)
- Pattern: 4 — `if (GetTaskType() == 0x385 && (rand() & 0x3f) == 0) ControlGun(ped, m_aimAtEntity, 2); else ControlGun(..., 1);`
- Effect at 165 fps: peds that walk and shoot (type 0x385) get a "fire" command (2) on 1/64 of frames: 5.5x more fire commands per second, so more shots from moving AI gunmen.
- Impact: MED (AI combat damage)
- Confidence: med (the anim cycle may limit the real fire rate)
- Fix: tick gate the roll: `GetTaskType() == 0x385 && Port30Tick() && (rand() & 0x3f) == 0` (no rand() call on non-tick frames).
- Status: FIXED 716448e2
- Patch: TaskGoToPoint.cpp:339, fire roll only on Port30Tick()
- Evidence: 0x69241a call [vtbl+GetTaskType]; 0x692423 call 0x853e0c (rand); test al,0x3f; then ControlGun(...,2 or 1) (0x6ad9d0/0x63db60 calls): per-frame 1/64 roll, no time step; caller: CTaskComplexGoToPointAiming::ControlSubTask, every frame

### T7. src/Tasks/TaskTypes/TaskComplexGangFollower.cpp:184, 203, 234, 256, 265 CTaskComplexGangFollower::ControlSubTask (0x68b4e0); TaskSocialInteractions.cpp:952-1010 CTaskComplexGangLeader::ControlSubTask (0x68add0); TaskSocialInteractions.cpp:747 CTaskGangHasslePed::ControlSubTask (0x688820); TaskSocialInteractions.cpp:879 CTaskComplexStareAtPed::ControlSubTask (0x688e00); TaskGangHassleVehicle.cpp:173, 195, 205 CTaskGangHassleVehicle::ControlSubTask (0x68c370)
- Pattern: 4 — per-frame `RandomRange(0, 500)` in (51..55) -> gesture + Say, `== 100` -> hand signal, `RandomRange(0,500)==200` -> pass drink/joint, `RandomRange(0,100)==50` -> held-object gesture, `RandomRange(0,2000)==500` -> gang flag bit1, `RandomRange(0,100) > 60` -> shake fist
- Effect at 165 fps: CJ's recruits and street gangs gesture, flash gang signs, pass bottles/joints and talk 5.5x more often. Hassling gang members shake their fists almost all the time. (Checked: the shake-fist roll (`> 60`, 39 % a frame, only while secondary slot 4 is free) is near-continuous at 30 fps too (mean gap 85 ms vs 15 ms), so that part changes little; the Say() calls are also limited by the speech system. The gesture / hand-signal / pass-object rolls are the visible part; the follower ones run only when the ped is on screen.)
- Impact: MED (very visible and audible in gang areas)
- Confidence: high (ControlSubTask runs every frame)
- Fix: tick gate each roll (`Port30Tick() && RandomRange(...) == ...`); in the follower and leader the single `r = RandomRange(0, 500)` feeds both the gesture and the hand signal, so gate that one call. One global per-frame flag, not a per-call-site accumulator (a per-site accumulator shared by all peds would let only the first ped processed roll).
- Status: FIXED 716448e2
- Patch: TaskComplexGangFollower.cpp, TaskSocialInteractions.cpp, TaskGangHassleVehicle.cpp: each roll gated by Port30Tick()
- Evidence: all through RandomRange 0x407320, none reads 0xc0fd50: follower 0x68b9ef push 0x7d0/0; cmp eax,0x1f4 (==500); 0x68bc56 push 0x1f4; cmp eax,0xc8 (==200); 0x68bdd8 cmp eax,0x32 (==50); 0x68be4f lea ecx,[eax-0x33]; cmp ecx,4 (51..55); 0x68bf14 cmp eax,0x64 (==100); hassle ped 0x688988 push 0xc8 (0..200); lea [eax-0x33]; cmp 4; stare 0x68900d push 0x64 (==50); leader 0x68b1de push 0x1f4; cmp 0xc8; 0x68b317 push 0x64; cmp 0x32; 0x68b38c push 0x1f4; lea [eax-0x33]; hassle vehicle 0x68c70c push 0x64; cmp eax,0x3c (>60); callers: the ControlSubTask of each complex task, every frame

### T8. src/Tasks/TaskTypes/TaskComplexPartner.cpp:400 CTaskComplexChat::ControlSubTask (0x6af4f0)
- Pattern: 3 — `if (++frames_since_silent > 50) { field_1a = 1; ... }`
- Effect at 165 fps: a chat between two peds ends 0.3 s after the speaker stops talking, not 1.7 s. Ped conversations are cut short and feel rushed. (Checked: the count is a fallback. When the partner has a listening chat task, the chat already ends on the first silent frame (TaskComplexPartner.cpp:397-400). The 50-frame limit only applies when the partner has no 0x4c2 task, or its task is already done; the count is cumulative and never reset.)
- Impact: LOW (fallback path only)
- Confidence: high
- Fix: tick gate the increment: `if (Port30Tick()) ++frames_since_silent;` (30 fps unchanged; a gTimeMs timer is not exact at 30 fps because of the port's ms carry).
- Status: FIXED (batch 3)
- Patch: TaskComplexPartner.cpp:401, frames_since_silent counts 30 fps ticks
- Evidence: 0x6af588 add [esi+0x1c],1; cmp [esi+0x1c],0x32; jle; mov [esi+0x1a],1: frame count, no time step; caller: CTaskComplexChat::ControlSubTask, every frame

### T9. src/Tasks/TaskTypes/DrivePointRouteAndSeatTasks.cpp:680 CTaskSimpleCarDrive::ProcessPed (0x669290)
- Pattern: 3 — `if (!((ped->m_randomSeed + CTimer::m_FrameCounter) & 0x3fff)) { ... ped->Say(0x20/0x27/0x29) }` (passenger comments on the player's driving)
- Effect at 165 fps: passengers comment on fast/slow driving every 1.65 min instead of every 9 min.
- Impact: LOW-MED (audio, e.g. girlfriends and mission passengers)
- Confidence: high
- Fix: test only on tick frames and use a port tick counter (incremented with the tick flag, started equal to m_FrameCounter) in place of m_FrameCounter: `Port30Tick() && !((ped->m_randomSeed + gPort30Ticks) & 0x3fff)`. At 30 fps the counter equals m_FrameCounter, so the result is unchanged.
- Status: FIXED 716448e2
- Patch: DrivePointRouteAndSeatTasks.cpp:680, 30 fps frame counter (m_FrameCounter at 30 fps), test on Port30Tick()
- Evidence: 0x669b49 movzx edx,word [esi+0x20] (random seed); add edx,[0xc0fd40] (m_FrameCounter); test edx,0x3fff; jne: frame-counter period; caller: CTaskSimpleCarDrive::ProcessPed, every frame while a ped sits in a car

### T10. src/Tasks/TaskTypes/TaskComplexFlee.cpp:610 CTaskComplexFleePoint::ControlSubTask (0x683220); TaskSimpleSitIdle.cpp:66 CTaskSimpleSitIdle::ProcessPed (0x65a780); TaskInterior.cpp:1001 CTaskInteriorSitInChair::ProcessPed (0x6a2250); TaskComplexPartner.cpp:968/975 CTaskComplexBeInCouple::ControlSubTask (0x6b1230); TaskGangHassleVehicle.cpp:161; CarDriveEnterLeaveTasks.cpp:353-357 CTaskSimpleCarDrive::TriggerIK (0x65fcf0)
- Pattern: 4 — per-frame chance of an IK look-at while not looking, e.g. `if ((int)(rand01 * 100) <= 5) gIkMgr.LookAt(...)`, `RandomRange(0,100) > 80`
- Effect at 165 fps: the idle gap between head look-ats is 5.5x shorter. Fleeing, sitting and driving peds and couples turn their heads almost all the time. (Checked: the rolls are 5-6 % (flee `<= 5`, sit, TriggerIK), about 2 % (chair, `> 980`), 19-20 % (couple `> 80`) and 39 % (hassle vehicle `> 60`) per frame, and the look-ats last 2-5 s. For the 5 % ones the time spent looking goes from about 80 % to about 95 %; the 20-39 % ones are near-continuous at 30 fps already.)
- Impact: LOW (visual)
- Confidence: high
- Fix: tick gate each roll (no rand() call on non-tick frames).
- Status: FIXED (batch 3)
- Patch: TaskComplexFlee.cpp:609, TaskSimpleSitIdle.cpp, TaskInterior.cpp, TaskComplexPartner.cpp:983/996, TaskGangHassleVehicle.cpp:161, CarDriveEnterLeaveTasks.cpp:353/365: look-at rolls on Port30Tick()
- Evidence: flee 0x683310 call rand; and 0xffff; fmul [0x8a1cf8]; fmul [0x8a2228] (100); call ftol; cmp eax,5; jg; sit idle 0x65a7ac same, cmp eax,5; jge; interior chair 0x6a26f9 RandomRange; cmp eax,0x3d4 (>980, about 2 %); be-in-couple 0x6b1596 and 0x6b15f9 RandomRange(0,100); cmp eax,0x50 (>80); hassle vehicle 0x68c60d RandomRange(0,100); cmp eax,0x3c (>60); TriggerIK 0x65fd56 RandomRange; cmp eax,5 and 0x65fdcd rand ... ftol: no 0xc0fd50 in any; callers: ControlSubTask / ProcessPed of each task every frame; TriggerIK from CTaskSimpleCarDrive::ProcessPed (0x6699fa call 0x65fcf0)

### T11. src/Tasks/TaskTypes/LeaveCarAndDriveTasks.cpp:115, 135, 141-150 CTaskSimpleCarDrive::HeadTurn (0x666fe0); :202 PlayInCarIdleAnims (0x667220); DrivePointRouteAndSeatTasks.cpp:647 CTaskSimpleCarDrive::ProcessPed (drink anim, `RandomRange(0, 0x3c) == 0xf`)
- Pattern: 4 and 1 — `(int)(r*1000) > 995` start/stop head bop per frame; `m_fHeadBoppingFactor += 0.05` per frame; `m_fHeadBoppingOrientation += x` (per-frame lerp); arm-out-of-window idle 0.4 % per frame
- Effect at 165 fps: drivers start head-bopping, lean an arm out and drink 5.5x more often. The bop eases in/out 5.5x faster.
- Impact: LOW (visual)
- Confidence: high
- Fix: tick gate the rolls (both 0.4 % starts, the 0.4 % stops after 5 s, the drink roll); easing step `(double)0.05f * k` (k = 1.0 exactly at 30 fps). The orientation lerp `m_fHeadBoppingOrientation += (target - o) * factor` is also per frame: use `1 - pow(1 - factor, k)` in place of factor (guard k == 1 to keep the 30 fps value bit-exact).
- Status: FIXED (batch 3)
- Patch: LeaveCarAndDriveTasks.cpp:113/138/152/238/297, DrivePointRouteAndSeatTasks.cpp:647: head-turn and idle rolls on ticks, ease step *PortK(), lerp 1-(1-f)^PortK()
- Evidence: HeadTurn 0x667016 / 0x6670d1 call rand ... cmp eax,0x3e3 (>995); 0x667123 fadd [0x8a1e28] (0.05) and 0x66715e fsub [0x8a1e28]; no 0xc0fd50 in 0x666fe0-0x667220; PlayInCarIdleAnims 0x667306 rand; cmp eax,0x3e3 and 0x667576 RandomRange; cmp 0x3e3; drink 0x669966 push 0x3c/0 call 0x407320; cmp eax,0xf; callers: ProcessBopping 0x6675d0 (HeadTurn + PlayInCarIdleAnims) from CTaskSimpleCarDrive::ProcessPed (DrivePointRouteAndSeatTasks.cpp:606-637), every frame

### T12. src/Tasks/TaskManager.cpp:366-373 CTaskSimpleClimb::ProcessPed (0x6aced0)
- Pattern: 2 — `ped->m_vecMoveSpeed = (diff * 0.25f) / gTimeStep;` (clamped to 0.2): moves 25 % of the remaining distance each frame
- Effect at 165 fps: when grabbing a ledge, the ped snaps to the hand-hold faster (exponential approach per frame) until the 0.2 speed clamp. Climbs look snappier and may clip. (Checked: the branch runs only while the distance is >= 0.316 m (distSq >= 0.1); closer, the ped is moved the whole way in one frame at any rate. The 0.2 clamp (10 m/s) holds at 165 fps for any distance > 0.24 m, so the ped moves at 10 m/s; at 30 fps the 25 % step gives about 7.5 m/s at 1 m. From 1 m: about 167 ms at 30 fps, about 70 ms at 165 fps.)
- Impact: LOW (player visual; about 2.4x faster pull-in)
- Confidence: med
- Fix: fraction `k == 1 ? 0.25f : 1 - pow(0.75, k)` in place of 0.25 (the clamp is a speed and stays).
- Status: FIXED (batch 3)
- Patch: TaskManager.cpp:375, climb pull-in 1-0.75^PortK()
- Evidence: 0x6ad405 fld [0x8a23f8] (0.25); fmul diff; 0x6ad431 fld [0xc0fd50]; call 0x4102e0 (CVector / float): speed = diff*0.25/step, a fixed 25 % of the distance per frame; branch taken when distSq >= [0x8a1d10] (0.1); caller: CTaskSimpleClimb::ProcessPed, every frame during the grab

### T13. src/Tasks/TaskTypes/TaskSimpleSwim.cpp:692, 699, 705 CTaskSimpleSwim::ProcessSwimmingResistance (0x6b7190)
- Pattern: 2 — `m_fStateChanger *= 0.95f;` (the other terms are already `* GetTimeStep()`)
- Effect at 165 fps: the pitch rate of a diving player surfacing decays 5.5x faster. Surfacing after a dive is slower or flatter.
- Impact: LOW (player swim feel)
- Confidence: high (not covered by SWIM_TS)
- Fix: `m_fStateChanger *= (k == 1 ? 0.95f : powf(0.95f, k))` at the three sites (the guard keeps 30 fps bit-exact whatever the libm does for pow(x, 1)).
- Status: FIXED (batch 3)
- Patch: TaskSimpleSwim.cpp:614, SWIM_DECAY 0.95^PortK()
- Evidence: 0x6b76dd, 0x6b7735, 0x6b77c6 fmul [0x8a2258] (0.95) with no 0xc0fd50 next to them; the adds are scaled (0x6b769d fld [0xc0fd50]; fmul [0x8a2300] (0.002)); caller: CTaskSimpleSwim::ProcessPed -> ProcessSwimmingResistance (0x6b7190), every frame

### T14. src/Tasks/TaskTypes/TaskInAirAndJump.cpp:854-866 CTaskSimpleJetPack::DoJetPackEffect (0x6a70c0)
- Pattern: 1 — `*lean = *lean + 0.1f` / `- 0.1f` (thruster FX key time, clamped 0..1)
- Effect at 165 fps: the jetpack flame ramps up/down in 0.06 s, not 0.33 s.
- Impact: LOW (visual)
- Confidence: high
- Fix: `0.1f * k`. It runs in the render pass, so use the step of the frame being rendered (gTimeStep), as the other render-side fixes do.
- Status: FIXED (batch 3)
- Patch: TaskInAirAndJump.cpp:854, jetpack FX key-time step 0.1*PortK()
- Evidence: 0x6a7255 fadd [0x8a1d10] (0.1) and 0x6a7285 fsub [0x8a1d10]; no 0xc0fd50 in 0x6a70c0-0x6a72e0; caller: RenderJetPack 0x6ab620 (0x6ab9a0 call 0x6a70c0), called from the ped render 0x603d95: every rendered frame

### T15. src/Tasks/TaskTypes/TaskSimpleHoldEntity.cpp:1157-1162 CTaskSimpleHoldEntity::ProcessPed (0x6c2290, pick-up case 0x134)
- Pattern: 2 — `fScale = fDotProd * 0.1 / gTimeStep; ped->m_fAnimMovingShiftLocalX += fScale;` (10 % of the offset each frame)
- Effect at 165 fps: during a pick-up the ped slides to the object 5.5x faster. (Corrected: worse. The value added is 0.1 * offset / gTimeStep to the anim shift, which is a displacement for this frame (Ped.cpp:1203 divides the shift by the step to get the speed). So each frame closes 0.1/step of the offset: 6 % at 30 fps, 33 % at 165 fps. Per second that is about 30x faster: the slide is done in about 10 frames (60 ms) instead of taking most of the pick-up anim.)
- Impact: LOW (visual)
- Confidence: med
- Fix: replace `0.1 / gTimeStep` with `k == 1 ? 0.1 / gTimeStep : 1 - pow(1 - 0.06, k)` (0.06 = 0.1 / (50/30), the 30 fps fraction per frame). The proposed `1 - pow(0.9, k)` was wrong: the 30 fps fraction is 0.06, not 0.1.
- Status: FIXED (batch 3)
- Patch: TaskSimpleHoldEntity.cpp:1158, pick-up slide 1-0.94^PortK()
- Evidence: 0x6c25ca fld [0x8a1d10] (0.1); fmul; fld [0xc0fd50]; fdivp and 0x6c2609 fdiv [0xc0fd50]; fadd [edi+0x4dc]: 0.1*offset/step added to the anim shift (a per-frame displacement, Ped.cpp:1203 divides it by the step to make the speed); caller: CTaskSimpleHoldEntity::ProcessPed (pick-up 0x134), every frame

### T16. src/Tasks/TaskTypes/TaskComplexTrackEntityOffset.cpp:57-61 CTaskComplexTrackEntity::CalcMoveRatio (0x688140)
- Pattern: 1 — `if (diff > BLEND_UP_AMOUNT /*0.2*/) m_fMoveRatio += BLEND_UP_AMOUNT;`
- Effect at 165 fps: peds that track an entity (followers, hasslers) go from walk to sprint 5.5x faster.
- Impact: LOW
- Confidence: med (called per frame from the control path)
- Fix: `BLEND_UP_AMOUNT * gTimeStep / (50/30)`.
- Status: FIXED (batch 3)
- Patch: TaskComplexTrackEntityOffset.cpp:61, blend step and threshold *PortK()
- Evidence: 0x688282 fsub [esi+0x3c]; 0x68828b fld [0x8a1fc0] (0.2); fcom; 0x68829c fadd [esi+0x3c]: fixed +0.2 per call, no time step; caller: CTaskComplexTrackEntity::ControlSubTask (0x68c2e7 call 0x688140, while the sub task is 0x39e), every frame

### T17. src/Tasks/TaskTypes/TaskComplexGangFollower.cpp:141-153 CTaskComplexGangFollower::ControlSubTask; TaskComplexPartner.cpp:1118-1154 CTaskComplexWalkAlongsidePed::ControlSubTask (0x6b1bc0)
- Pattern: 1 — `anim->speed = sp ± 0.0125f` per frame (walk-anim speed matching)
- Effect at 165 fps: the walk-anim speed corrections run 5.5x faster. Followers match pace more abruptly. Small effect.
- Impact: LOW
- Confidence: high
- Fix: `0.0125f * gTimeStep / (50/30)`.
- Status: FIXED (batch 3)
- Patch: TaskComplexGangFollower.cpp:136, TaskComplexPartner.cpp:1121, speed step 0.0125*PortK()
- Evidence: follower 0x68b7fa fsub [0x8bad88] (0.0125 double), 0x68b87b fsub / 0x68b883 fadd [0x8bad88], tolerance [0x8bad84] (0.013), min [0x8a2524] (0.85); walk-alongside 0x6b1bc0-0x6b2200 uses [0x8bad88] 14 times; no 0xc0fd50 in either function; callers: both ControlSubTask, every frame

### T18. src/Tasks/TaskTypes/TaskComplexKillPedOnFoot.cpp:1192-1195 CTaskSimpleUseGun::ProcessPed (0x64b640); field_38 starts at 0xff (TaskSimpleUseGun.cpp:65) or StartCountDown(frames)
- Pattern: 3 — `char c = field_38; field_38 = c - 1; if (c) return false;` (frames before the gun task ends once nobody controls it)
- Effect at 165 fps: a gun task with no controller ends after 255 frames = 1.5 s, not 8.5 s. AI or player gun stances drop sooner when control lapses. The GunControl path clamps to 4 frames, which is negligible.
- Impact: LOW
- Confidence: med (unclear how often the 0xff path is reached)
- Fix: tick gate the decrement (`if (Port30Tick()) field_38--`, keeping the test of the old value each frame). A ms countdown would need a wider field (+0x38 is a byte) and is not exact at 30 fps with the port's ms carry.
- Status: FIXED (batch 3)
- Patch: TaskComplexKillPedOnFoot.cpp:1198, field_38 countdown on 30 fps ticks
- Evidence: 0x64b7fd cmp byte [esi+9],0 (in control); je 0x64c288; 0x64c294 mov al,[esi+0x38]; lea edx,[eax-1]; mov [esi+0x38],dl; test al,al: a frame countdown; 0x64b807 mov byte [esi+0x38],0xff while in control; caller: CTaskSimpleUseGun::ProcessPed (secondary task), every frame

### T19. src/Tasks/TaskTypes/TaskInterior.cpp:545-565 AlignToInfo_6a2850 (inlined in the interior sit/use tasks)
- Pattern: 1 — `dist = min(len, 0.02f)` used as the per-frame displacement (`m_fAnimMovingShiftLocalX/Y`)
- Effect at 165 fps: peds in interiors (desk, chair, shop) slide into their seat pose 5.5x faster.
- Impact: LOW
- Confidence: med
- Fix: `0.02f * gTimeStep / (50/30)`.
- Status: FIXED (batch 3)
- Patch: TaskInterior.cpp:559, the 0.02 per-frame slide limit *PortK()
- Evidence: inlined in 0x6a2250 (0x6a25c5 fld [0x8a5624] (0.02); fcom; ... 0x6a266a fstp [edi+0x4d8]) and 0x6a2850 (0x6a2c0e fld [0x8a5624]); no 0xc0fd50 in 0x6a2250-0x6a2850: a fixed 0.02 displacement per frame written as the anim shift; callers: ProcessPed of the interior sit/use tasks, every frame while the sit-down anim plays

### T20. Timers that convert gTimeStep to integer ms: TaskSimpleChoking.cpp:88, TaskComplexKillPedSubTasks.cpp:309, TaskSocialInteractions.cpp:1714, TaskComplexKillPedOnFoot.cpp:1021 and :2338
- Pattern: 6 — `(unsigned)(gTimeStep / 50.0 * 1000.0)` truncated per frame
- Effect at 165 fps: 6.06 ms becomes 6 ms each frame, so these timers run about 1 % slow. It gets worse at higher rates (at 300 fps: 3.33 -> 3, 10 % slow). (Corrected: the original also loses 1 % at 30 fps (33.33 -> 33), so 165 fps alone is no worse. The loss depends on the rate: 60 fps 4 %, 120 fps 4 %, 144 fps 14 % (6.94 -> 6), and frame-time jitter adds to it (a 5.9 ms frame gives 5). The port's gTimeStep is fractional ms / 20, so this applies.)
- Impact: LOW
- Confidence: high
- Fix: use GetTimeElapsedInMilliseconds() (gTimeMs delta, which the port already carries in Timer.cpp). This makes 30 fps run at real time (33/34 ms frames, +1 % vs the original 33), the same trade the Timer.cpp port fix already made. If 30 fps must stay bit-exact, keep the original expression when k == 1.
- Status: FIXED (batch 3)
- Patch: TaskSimpleChoking.cpp:88, TaskComplexKillPedSubTasks.cpp:309/1761, TaskSocialInteractions.cpp:1744, TaskComplexKillPedOnFoot.cpp:1021/2349: ms timers use gTimeMs - gPrevTimeInMs (with the port's ms carry)
- Evidence: fld [0xc0fd50]; fdiv [0x8a1d38] (50.0); fmul [0x8a1ee0] (1000.0); then ftol/fistp at 0x640267 (choking), 0x645ac4 (gun control leisure), 0x68ffd7 (0x68ff70), 0x64aba3 (0x64ab10), 0x644f06 (CalcMoveCommand); callers: ProcessPed/ControlSubTask of those tasks, every frame

## Checked and OK (no report)
- Jetpack thrust/steer/leg swing (ProcessControlInput/ProcessThrust): all scaled with GetTimeStep/powf.
- Swim control input rotations/damping: scaled (pow(0.95/0.92, ts)). The stroke is handled by SWIM_TS. The climb test stagger `& 127` (TaskSimpleSwim.cpp:387) only makes checks more frequent.
- InAir jump-glide forward force (TaskManager.cpp:204): set-to-target, rate independent. Its counter is in ms.
- Prostitute solicit (car rocking, money), gang drive-by, gun control burst/attack, choking, fight combo timing: on gTimeMs or anim time.
- CTaskSimpleWander::UpdateDir, StartGetUpAnim, BeHitWhileMoving: frame counter used as a random seed or once per event.
- HurtPedWithCar/KillPedWithCar impulses, GangHassleVehicle turn force, BMX push-off: one-shot or already scaled.

### T21. src/Tasks/TaskTypes/TaskComplexKillPedSubTasks.cpp:1761 CTaskSimpleStealthKill::ManageAnim (0x64a810)
- Pattern: 6 — the 10 s timeout adds the truncated `(int)(gTimeStep / 50 * 1000)` ms each frame (as T20).
- Impact: LOW
- Status: FIXED (batch 3)
- Evidence: 0x64a9d0 fld [0xc0fd50]; fdiv [0x8a1d38] (50.0); fmul [0x8a1ee0] (1000.0); ftol, added to +0x1c; `10000 < field_1c` sets +0x14. Caller: the stealth-kill per-frame step (not traced further in the asm).
- Patch: as T20 (gTimeMs - gPrevTimeInMs above 30 fps)

