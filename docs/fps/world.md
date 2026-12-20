# world group: src/World, src/Path, src/Interior, src/Breakable, src/Plant, src/Events, src/Core

Scanned: all per-frame updaters in scope (Weather, WaterLevel, TimeCycle, Clock, Garages, Pickups, World::Process,
GangWars, GameLogic, Darkel, Replay, PhoneBooth, EntryExit*, TheZones, RoadBlocks, PathFind, Interior*, Glass,
BreakManager, Plant*, Events/*, Core/Stats, Core/Chain). Most frame-counter uses (`m_FrameCounter & N`) are
round-robin load spreading (pickups, roadblocks, garages tidy, weather region, PruneAllReferences, ground-Z
refresh) and are not listed. Stats timers, garage doors, glass/break piece motion, explosions radius, pickup
fall, water flow, tunnel/extra-colour fades are already scaled by gTimeStep / gTimeMs.

### W1. src/World/Weather.cpp:1373 WaterCannonsUpdate (0x75c8c0) (+ Update_OncePerFrame 0x75c770 line 1330)
- Pattern: 3 — `if (gTimeMs > m_nCreationTime + 150) { k = (k + 1) % 32; aPointsUsed[k] = 0; }` runs EVERY frame
  after the first 150 ms (creation time is set only at Init). FireTruckControl (0x75bf90, line 1199) adds one
  new section per frame via WaterCannonsUpdateOne/Update_NewInput into slot k. So the jet is a 32-frame ring.
  Verified in the asm at 0x75c8f4..0x75c91c.
- Effect at 165 fps: each water section lives 32 frames = 0.19 s instead of ~1.07 s at 30 fps. Section travel
  per frame is speed*gTimeStep, so the jet reaches ~1/5 of its normal length. Fire truck and SWAT tank water
  cannons barely reach anything: fires are hard to put out (Firefighter side missions), peds far away not pushed.
- Impact: HIGH
- Confidence: high
- Fix: advance the ring only every 1/30 s: `acc += gTimeStep; while (acc >= 50/30.f) { acc -= 50/30.f; k = (k+1)%32; alive[k]=0; }`
  (per cannon accumulator, reset in Init; Update_NewInput keeps overwriting the current slot until it advances).
  Apply in 0x75c8c0 only (0x75c770 is dead). Note: at a real 30 fps gTimeStep varies 1.65..1.7 (33/34 ms), so
  compare with a small tolerance (e.g. `acc >= 50/30.f - 0.1f`) to keep one advance per frame at 30 fps.
- Status: FIXED cc9802ba
- Patch: Weather.cpp:1369, ring advance runs PortTicks30() times
- Evidence: 0x75c8f4 mov eax,[esi+8]; add eax,0x96; cmp [0xc0fd74],eax; jbe; 0x75c904..0x75c91c movsx eax,word [esi+4]; inc eax; and eax,0x8000001f; mov [esi+4],ax; mov byte [ecx+esi+0x30c],0 (no gTimeStep, runs every call once 150 ms after Init; +8 set only in Init 0x75af80/InitScriptSounds); motion at 0x75c924 uses [0xc0fd50]; <caller: WaterCannonsUpdate 0x75c8c0 is called from the game step at 0x54bdf9 (src/platform/GameStep.cpp:325) every frame; new sections from FireTruckControl 0x75bf90 (CAutomobile::ProcessControl 0x6e057b and the water-cannon tasks 0x680ad8/0x681ddb). 0x75c770 (Update_OncePerFrame) has the same code at 0x75c77b..0x75c7a3 but has no caller and no pointer in the exe: dead, patch only 0x75c8c0.

### W2. src/World/Weather.cpp:1096 CWaterCannon::PushPeds (0x75ba00), called every 4th frame (line 1393)
- Pattern: 2/3 — `dx = (speed->x*0.1f - ped->m_vecMoveSpeed.x)*0.1f; ped->m_vecMoveSpeed.x += dx;` on `(frame+m_FrameCounter)&3`
  (also one CEventHitByWaterCannon per call).
- Effect at 165 fps: called ~41x/s instead of ~7.5x/s: peds converge to the jet velocity ~5.5x faster (pushed
  harder) and receive 5.5x more hit events. (The z force `ApplyMoveForce(0,0,gTimeStep)` is per call, so it is
  also 5.5x/4 frames-mismatched: total lift per second ~ unchanged per call count x smaller step = OK-ish.)
  Partly masked by finding 1 (short jet).
- Impact: MED
- Confidence: high
- Fix: gate the call on time (every ~133 ms: accumulator of gTimeStep >= 4*50/30), not on the frame counter.
- Status: FIXED 716448e2
- Patch: Weather.cpp:1368/1411, PushPeds on every 4th 30 fps tick above 30 fps
- Evidence: 0x75c9f1 mov ecx,[ebp-4]; add ecx,[0xc0fd40]; test cl,3; jne; call 0x75ba00 (frame-counter gate, in the live WaterCannonsUpdate); 0x75bd00 fld qword [0x8a1d10]=0.1; (speed.x*0.1 - [esi+0x44])*0.1 added to move speed, same for y (0x75bd34..0x75bd5f), no gTimeStep; event add 0x75bca6/0x75bcc4 per call; ApplyMoveForce(0,0,[0xc0fd50]) at 0x75bcdb..0x75bcf9; <caller: WaterCannonsUpdate 0x75c8c0, every frame from the game step 0x54bdf9. Effect numbers checked: lift per second unchanged (7.5x1.667 = 41x0.303 = 12.5); velocity pull, hit events and the two prt_smokeII_3_expand particles per call are 5.5x per second.

### W3. src/Breakable/BreakManager.cpp:314 CBreakManager::Update (0x5b5130) (dead copy 0x5b4cc0 line 233)
- Pattern: 1/3 — `if (--grp->pieces[i].life > 0)`; life starts at 256..288 (line 561), set to 32..64 when a piece
  stops (line 710); Render alpha = life*2 (or *8) (line 767, 353). `grp->frames < 5` spin phase also frames.
- Effect at 165 fps: debris of breakable objects (fences, boxes, windows of `breakable` models) lives ~1.6 s
  instead of ~8.5 s and fades out mid-air; resting pieces vanish in ~0.3 s instead of ~1.5 s.
- Impact: MED (visual, very visible after any crash into breakables)
- Confidence: high (motion is scaled by t=gTimeStep, life is not)
- Fix: keep a float accumulator per group: `lifeAcc += gTimeStep/(50/30.f)`, decrement life by whole steps
  (or store life as float and subtract gTimeStep*0.6). Same for `frames`.
- Status: FIXED 716448e2
- Patch: BreakManager.cpp:317/330, piece life and spin phase step by PortTicks30()
- Evidence: 0x5b5341 dec dword [edi+edx+0x70] (piece life, no gTimeStep); 0x5b5388 inc dword [esi+4] (grp->frames); 0x5b51b6 cmp dword [esi+4],5 (spin phase); motion scaled by the float argument; <caller: CGame::Process 0x54bf71 fld [0xc0fd50]; push; call 0x5b5130 every frame (t = gTimeStep). 0x5b4cc0 has no caller: dead. Effect numbers checked: life 256..287 frames = 8.5..9.6 s at 30 fps, 1.55..1.74 s at 165 fps; stopped pieces 32..63 frames = 1.07..2.1 s vs 0.19..0.38 s; the spin phase (5 frames) lasts 0.03 s instead of 0.17 s, so the initial tumble angle is 5.5x smaller.

### W4. src/World/Weather.cpp:1807 UpdateWeather lightning (0x75df20)
- Pattern: 4 (+3) — `else if ((rand() & 0xffff) < 200) { gLightningBurst = 1; gLightningStart = m_FrameCounter; ... }`
  and `if ((rand() & 0xff) < 24)` ends a burst; `n = m_FrameCounter - gLightningStart` (frames) -> flash length,
  thunder delay `(20-len)*150 ms`, pad shake `len*40+100`.
- Effect at 165 fps: in storms (weather 8/16) lightning strikes ~5.5x as often (every ~2 s instead of ~11 s);
  each burst is ~5.5x shorter (0.065 s: usually ends before the first 50 ms flash toggle). The burst length in
  frames (and so the thunder delay and shake) is unchanged now (validation: see Evidence).
- Impact: MED
- Confidence: high
- Fix: scale the chances: `p = 1 - pow(1 - 200/65536.f, gTimeStep/(50/30.f))`, same for 24/256; count the
  burst length in 30-fps frames: `n = (gTimeMs - startMs) * 30 / 1000` (store start in ms).
- Status: FIXED 716448e2
- Patch: Weather.cpp:1850-1880, burst start/end chances PortChance(PortK()*p) above 30 fps; burst length in 30 fps frames
- Evidence: 0x75e0ab call rand; and eax,0xff; cmp eax,0x18 (end burst, per call); 0x75e159 call rand; and eax,0xffff; cmp eax,0xc8 (start burst) then 0x75e17c mov ecx,[0xc0fd40]; mov [0xd0d01c],ecx; 0x75e0ba mov eax,[0xc0fd40]; sub eax,[0xd0d01c]; clamp 0x14; imul (20-len),0x96 + [0xc0fd74]; no gTimeStep; <caller: CGame::Process 0x54bd35 call 0x75df20 every frame. Effect corrected: start chance 200/65536 per frame = mean 10.9 s between strikes at 30 fps, 2.0 s at 165 fps; burst end 24/256 per frame = mean ~10.7 frames = 0.36 s at 30 fps, 0.065 s at 165 fps (under one 50 ms flash toggle). The burst length in FRAMES has the same distribution at any fps, so the thunder delay and pad shake are NOT changed now; they change only if the end chance is scaled without counting n in 30-fps frames (the Fix does both).

### W5. src/World/Weather.cpp:1606 RenderRainStreaks (0x75d610)
- Pattern: 1 — `gStreakZ[i] -= Rnd*0.09 + 0.01;` `gStreakA[i] -= RandomRange(2,5);` `n++ / n--` toward target count
  (gNumRainStreaks), all per frame.
- Effect at 165 fps: rain streak lines fall 5.5x faster and fade/respawn 5.5x faster (frantic flicker of the
  near-camera rain lines); the streak count ramps in/out 5.5x faster.
- Impact: MED (visual, whenever it rains)
- Confidence: high
- Fix: (validation: gStreakZ is an int; a scaled float step still truncates to -1 per frame, so scaling does
  not work) run the per-streak state update (respawn test, z -= step, alpha -= RandomRange(2,5)) and the n ramp
  only on 30-fps ticks (accumulator of gTimeStep, carry the remainder); draw the lines every frame.
- Status: FIXED 716448e2
- Patch: Weather.cpp:1639/1716, streak count ramp and z/alpha steps on Port30Tick() only; drawing every frame
- Evidence: 0x75db60 call rand; fdiv [0x8a1f20]=32767; fmul 0.09; fadd [0x8a1ef0]; 0x75db93 call ftol (streak Z is an int); 0x75db9e call 0x407320 (RandomRange 2..5) for the alpha step; 0x75d65d inc ecx / 0x75d662 dec ecx (streak count ramp); no read of [0xc0fd50] in 0x75d610..0x75dc80; <caller: render pass 0x54e4c0 call 0x75d610 every frame. Note: gStreakZ is int, so `z -= 0.01..0.1` truncates to z-1 every frame (1 m per frame, 30 m/s at 30 fps, 165 m/s at 165 fps).

### W6. src/World/Replay.cpp:2350 Func_464d40 / PlayBackThisFrame (0x464d40 / 0x463c50), from UpdateReplay 0x464da0
- Pattern: 3 — recording is time-based (one record every >26 ms, line 2381) but playback consumes one recorded
  frame per game frame (`PlayBackThisFrame(&gReplayCursor, 1.0f, 0)` each frame; gTimeMs is overwritten from the record).
- Effect at 165 fps: at 30 fps the original records and plays one record per frame (1x). At 165 fps a record is
  taken every 5th frame (~30 ms of game) but is played in 6 ms: replays run ~5x fast.
- Impact: MED if the replay is reachable in the port (debug keys gDebugReplayKeys / replay.rep), else LOW
- Confidence: high
- Fix: during playback, call PlayBackThisFrame only when a real-time accumulator (not gTimeMs, which playback
  rewrites) passes 33 ms (one 30-fps frame, carry the remainder); otherwise just re-render. At 30 fps every frame
  passes, so the behaviour is unchanged.
- Status: FIXED 716448e2
- Patch: WinMain.cpp:607, replay mode limits the frame rate to 30 (the original forces the limiter at gMaxFPS, which the port sets to the display rate)
- Evidence: 0x464e0b mov eax,[0xc0fd74]; sub ecx,[0x9f7504]; cmp ecx,0x1a; jbe (record only after >26 ms); 0x464e04 call 0x464d40 when mode==1, and 0x464d4d call 0x463c50 (PlayBackThisFrame) once per call; <caller: UpdateReplay 0x464da0 from CGame::Process 0x54be03 every frame. Reachable: the F1 key (0x3e9 = rsF1) starts playback while gDebugReplayKeys (0x914ac4, initial 1) is set; CPlayerInfo::MakePlayerSafe clears it only while the player is made safe (0x561755/0x5617c3). Effect corrected: at 165 fps gTimeMs grows ~6 ms per frame, so a record is taken every 5th frame (~30 ms); playback consumes one per 6 ms frame: replays run ~5x fast.

### W7. src/World/TimeCycle.cpp:456 CalcColoursForPoint fog reduction (gFogReduction, 0xc0d060)
- Pattern: 1 — `gFogReduction = max(0, gFogReduction-1)` / `if (++gFogReduction >= 0x40) ...` per frame (0..64);
  used for the far-clip/fog when sheltered or in tunnels (line 321) and the rain streak count (Weather.cpp:1610).
- Effect at 165 fps: the fog/far-clip transition when going under a roof / into a tunnel / looking straight up
  takes ~0.4 s instead of ~2.1 s: visible pop.
- Impact: LOW
- Confidence: high
- Fix: float accumulator: step by `gTimeStep/(50/30.f)`, keep the int view for the readers.
- Status: FIXED (batch 3)
- Patch: TimeCycle.cpp:459, gFogReduction step on Port30Tick() only
- Evidence: 0x579ff5 mov eax,[0xc0d060]; dec eax; clamp to 0; mov [0xc0d060],ecx / 0x57a00d inc eax; cmp eax,0x40; clamp; no gTimeStep; reader 0x579537 fild [0xc0d060]; fmul [0x8afa68]=10.15625 (far clip) and 0x75d623 (rain streak count); <caller: CalcColoursForPoint 0x578e80 from 0x57a55d in 0x57a530 (time-cycle update), called by CGame::Process 0x54be4d every frame. Effect checked: 64 frames = 2.13 s at 30 fps, 0.39 s at 165 fps.

### W8. src/World/Weather.cpp:1580 AddRain gRainAlpha (0x75d000)
- Pattern: 1 — `gRainAlpha += 0.0025` / `-= 0.0025` per frame toward `rain*0.2`.
- Effect at 165 fps: the rain haze (prt_sand2 alpha) fades in/out 5.5x faster when rain starts/stops.
- Impact: LOW
- Confidence: high
- Fix: `0.0025f * gTimeStep/(50/30.f)`.
- Status: FIXED (batch 3)
- Patch: Weather.cpp:1605, gRainAlpha step *PortK()
- Evidence: 0x75d427 fld qword [0x8b6f90]=0.0025; 0x75d432 fadd / 0x75d44f fsubp; fstp [0xd0d0c8] (gRainAlpha), target = rain*[0x8a1fc0]=0.2 (0x75d41c); no gTimeStep; <caller: UpdateWeather 0x75df20 at 0x75ee1a call 0x75d000, every frame from CGame::Process 0x54bd35. Effect checked: 0 -> 0.2 takes 80 frames = 2.7 s at 30 fps, 0.48 s at 165 fps.

### W9. src/Breakable/Glass.cpp:107 CFallingGlassPane::Update (0x738470) and UpdatePieces (0x738ba0, line 220)
- Pattern: 1 — `m.right += CrossProduct(spin, m.right)` (and up, at) per frame, spin = ±0.128 rad per frame; no
  gTimeStep (the position/gravity next to it is scaled).
- Effect at 165 fps: falling window shards spin ~5.5x faster; the matrix is never re-orthonormalised, so the
  extra iterations also skew/grow the shards more.
- Impact: LOW
- Confidence: high
- Fix: scale the cross product by `gTimeStep/(50/30.f)`.
- Status: FIXED (batch 3)
- Patch: Glass.cpp:108/234, shard spin scaled by PortK()
- Evidence: 0x738c50/0x738c77/0x738caf call 0x5b3220 (CrossProduct(spin,row)) then fadd into right/up/at (0x738c55..0x738cd2), no [0xc0fd50] factor (gTimeStep is read only at 0x738bd2/0x738c10 for position/gravity); <caller: UpdatePieces 0x738ba0 from CGame::Process 0x54bd64 every frame. 0x738470 (per-pane Update) has no direct caller.

### W10. src/World/Darkel.cpp:113 CDarkel::DrawMessages (rampage timer)
- Pattern: 3 — `if (left > 4000 || (CTimer::m_FrameCounter & 1)) PrintString(...)` (not converted to gFlashFrame).
- Effect at 165 fps: the last 4 s of a rampage timer flicker at ~82 Hz (looks dim/steady) instead of a 15 Hz blink.
- Impact: LOW
- Confidence: high
- Fix: use `gFlashFrame & 1`.
- Status: FIXED (batch 3)
- Patch: Darkel.cpp:113, blink on gFlashFrame above 30 fps
- Evidence: 0x43f94d cmp esi,0xfa0; ja print; 0x43f956 test byte [0xc0fd40],1; je skip; <caller: CDarkel::DrawMessages 0x43f700 from the 2D render pass 0x54e8b0 every frame. Fix note: gFlashFrame (src/platform/Timer.h, GTA_PORT) is gTimeMs*30/1000, so at 30 fps the blink is still 15 Hz (phase may differ by one frame).

### W11. src/Core/Chain.cpp:552 CChain::Update (rope/magnet crane, 0x56da80) and line 684
- Pattern: 1 and 2 — `speed[i].x += ((rand()&0xf)-8)*0.001f` per frame per segment (jitter);
  held object orientation `m = before*0.9 + after*0.1` per frame (lines 684-692).
- Effect at 165 fps: (validation: the jitter is a dead store, no effect) the object hanging from a crane/heli
  winch aligns to the rope ~5.5x faster (0.06 s instead of 0.33 s time constant: stiffer swing).
- Impact: LOW
- Confidence: med (only in crane/magnet/heli-winch missions)
- Fix: blend only: after-weight `a = 1 - powf(0.9f, gTimeStep/(50/30.f))`, before-weight `1 - a`. Leave the jitter.
- Status: FIXED (batch 3)
- Patch: Chain.cpp:684, held-object blend 0.9^PortK()
- Evidence: only the held-object blend: 0x56e575 fld qword [0x8a1e08]=0.9; fmul (before) and 0x56e586 fld qword [0x8a1d10]=0.1; fmul (after), no gTimeStep; <caller: CChain::Update 0x56da80 from 0x56f4ab (all chains) <- CGame::Process 0x54be43 every frame, branch taken every frame while c->held. The jitter part is not a bug that shows: 0x56dc8b..0x56dcc2 adds ((rand()&0xf)-8)*0.001 to speed[i] (esi-8/esi-4), but pos is never advanced by speed[i] (only pos.z -= gTimeStep*0.15 at 0x56dd36), and after esi+=0xc (0x56dea4) speed[i] is overwritten by (pos-old)/gTimeStep (0x56dea8..0x56deef): the jitter and the damp blend are dead stores. Effect corrected: rope jitter none; held object aligns with time constant ~10 frames = 0.33 s at 30 fps, 0.06 s at 165 fps. Fix corrected: blend only, after-weight `1 - powf(0.9f, gTimeStep/(50/30.f))`; drop the jitter change.

### W12. src/World/Garages.cpp:2346, 2637 CGarage::Update (close checks)
- Pattern: 3 — `if (CTimer::m_FrameCounter & 0x1f) return;` before closing the door when the player is >30 m away.
- Effect at 165 fps: the garage door decides to close ~0.2 s after the condition holds instead of up to ~1 s.
  Barely noticeable.
- Impact: LOW
- Confidence: high
- Fix: none needed; or test on a gTimeMs interval (~1 s).
- Status: VALID (not patched: the Fix says none needed (only when the door decides to close))
- Evidence: 0x44ef7b and 0x44fd68 test byte [0xc0fd40],0x1f; jne skip (both close checks, no gTimeMs test); <caller: CGarage::Update 0x44dfa0 from 0x45005f (UpdateGarages 0x450010, called every frame from the game step). Effect checked: decision every 32 frames = 1.07 s at 30 fps, 0.19 s at 165 fps.

Not reported (checked, OK or not per frame): Clock (gTimeMs), OnscreenTimer (ms from gTimeStep), Stats timers
(ms from gTimeStep), GangWars (provocation * gTimeStep, attack timers in ms), Garages door (gTimeStep),
Pickups (rotation from gTimeMs; fall scaled; 1/32 and 1/6 round robin), WaterLevel (flow scaled, waves gTimeMs),
TimeCycle extra colours (gTimeStep/120), UpdateInTunnelness (scaled), CWorld::Process damping (powf), explosions
in TriggerExplosion (one-shot), RoadBlocks (one roll per entry into range), Interior peds (on visibility change),
Events (responses are one-shot), PhoneBooth ring wobble (stateless), gStreamAfterRainTimer (no reader).

