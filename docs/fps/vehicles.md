# Frame-rate-dependent sites: vehicles (src/Entity/Vehicle/, src/Collision/)

Scope note: src/Collision/ has no per-frame state updates (geometry/tests only): no findings there.
Time step at 30 fps = 50/30 = 1.667; at 165 fps about 0.303 (5.5x more frames).

### V1. src/Entity/Vehicle/Automobile.cpp:1355 CAutomobile::ProcessCarOnFireAndExplode (0x6d5000)
- Pattern: 1 — `if (engine > 0xe1 && m_fHealth > 250.0) m_fHealth = m_fHealth - 2.0;`
- Effect at 165 fps: a car with a badly damaged engine loses health 5.5x as fast (330 hp/s instead of 60 hp/s). It catches fire after about 2 s instead of about 12 s, and then explodes 5 s later.
- Impact: HIGH
- Confidence: high (asm 0x6d55c4: `fsub qword [0x8a1f70]`, no time step; called every frame from ProcessControl)
- Fix: `m_fHealth -= 2.0f * gTimeStep / (50.0f/30.0f)`
- Status: FIXED cc9802ba
- Patch: Automobile.cpp:1359, health drain 2.0*PortK()
- Evidence: 0x6d55ab `cmp byte [ebp-0xd], 0xe1; jbe`; 0x6d55b1 `fld [esi+0x4c0]; fcomp qword [0x8a3940]` (250.0); 0x6d55c4 `fld [esi+0x4c0]; fsub qword [0x8a1f70]` (2.0); `fstp [esi+0x4c0]`; no read of 0xc0fd50 anywhere in 0x6d5000-0x6d55f0; caller: CAutomobile::ProcessControl (0x6dfe40, Automobile.cpp:3926) calls it unconditionally every frame. The 5 s burn timer after that is in ms (GetTimeElapsedInMilliseconds), so only the health drain is wrong.

### V2. src/Entity/Vehicle/Vehicle.cpp:3753 CVehicle::ProcessSirenAndHorn (0x71ab90)
- Pattern: 3 — siren toggle reads the 5-frame `gPads[0].HornHistory` (filled each frame in CPad::Update, src/platform/Pad.cpp:1138). The siren toggles on release (this frame up, last frame down) only if the horn was not down 4 frames ago, so a tap must last 1-3 frames. A hold of 3 frames or more sounds the horn.
- Effect at 165 fps: a tap must be at most 3 frames, about 18 ms (at 30 fps: 100 ms). In police cars, fire trucks, ambulances and similar vehicles, the player in practice cannot switch the siren on or off. Every tap sounds the horn.
- Impact: HIGH
- Confidence: high
- Fix: keep a time-based horn history: in CPad::Update, advance HornHistoryIndex only when a 1000/30 ms gTimeMs accumulator rolls over (carry the remainder), and store the OR of the horn state over all frames in that slot (so a short tap is not lost). Or use the press duration in ms (toggle if released after <= 100 ms; horn once held >= 67 ms, as at 30 fps).
- Status: FIXED cc9802ba
- Patch: Pad.cpp:1138/1158 horn history advances on Port30Tick, ORs between; Vehicle.cpp:3760 siren toggle gated on Port30Tick
- Evidence: 0x71abd1 `movzx ecx, byte [0xc008fe]` (HornHistoryIndex); `lea eax,[ecx+4]; idiv 5`; 0x71abe4 `cmp byte [ecx+0xc008f9], 0` (HornHistory[index]); 0x71abed/0x71abfe tests of [index+4]%5 and [index+1]%5, then 0x71ac0d `mov [esi+0x514], 0` and toggle of bit 0x80 of [esi+0x42d]; 0x71ac37-0x71ac52 horn = 1 if [index], [index+4]%5 and [index+3]%5 are set; no time value read; caller: CAutomobile::ProcessControl (Automobile.cpp:3917) every frame for a player-driven car; HornHistory is written once per CPad::Update (Pad.cpp:1138-1149).

### V3. src/Entity/Vehicle/Buoyancy.cpp:68 CBuoyancy::CalcBuoyancyForce (0x6f6b60)
- Pattern: 6 — `fVar1 = (gTimeStep < 0.7) ? 0.7f : gTimeStep;`. The buoyancy impulse uses a minimum step of 0.7. The port fix only covers swimming peds.
- Effect at 165 fps: buoyancy per frame is computed for 0.7 instead of 0.303, so it is 2.3x too strong compared with gravity. Cars in water, bikes, trains, floating objects and non-swimming peds ride high, bob and bounce; cars that should sink float longer. Boats are NOT affected: they use ProcessBuoyancyBoat (0x6f7440), which scales by gTimeStep (0x6f7624 `fmul [0xc0fd50]`) and does not call 0x6f6b60.
- Impact: MED-HIGH (cars and objects in water; not boats)
- Confidence: high (an explicit clamp; true above 71 fps)
- Fix: port-only, use `gTimeStep` for all entities (generalise the existing ped exception). 30 fps unchanged (1.667 > 0.7).
- Status: FIXED cc9802ba
- Patch: Buoyancy.cpp:69, fVar1 = gTimeStep for all entities
- Evidence: 0x6f6baa `fld [0xc0fd50]; fcom qword [0x8a2270]` (0.7); if below, 0x6f6bbf `fld [0x8a1f90]` (0.7f); 0x6f6bcb `fld [esi+0xbc]; fmul [esi+0x6c]; fmul [ebp+0xc]` (immersion * buoyancy * max(0.7, step)) stored to force.z; caller: CBuoyancy::ProcessBuoyancy (0x6f8240) from CAutomobile::ProcessBuoyancy (0x6d6d70, ProcessControl Automobile.cpp:3750), CBike (BikeControl.cpp:175), CTrain (Train.cpp:1505), CObject (Object.cpp:1358), CPed::ProcessBuoyancy (Ped.cpp:2542), all per frame; the force goes to ApplyMoveForce (no step).

### V4. src/Entity/Vehicle/Vehicle.cpp:8004 CVehicle::UpdateTrailerLink (0x719ed0)
- Pattern: 6 — the link breaks if the hitch gap is `> max(0.7, gTimeStep)` (`local_8 = 0.7f; if (0.7f < gTimeStep) local_8 = gTimeStep; if (local_c <= local_8) ... else BreakTowLink()`).
- Effect at 165 fps: corrected. The threshold is a gap per frame (it scales with the step down to 0.7), so it acts like a relative-speed limit: break when gap/step > 1.0 at 30 fps, but > 2.3 at 165 fps. The correction speed `0.3*gap/max(step,1)` closes 0.3*step of the gap per frame (9% at 165 fps, 30% at 30 fps), which leaves a larger leftover gap per frame. Net: at 165 fps a trailer or towed car most likely breaks off LESS easily on hard hits; the original claim ("comes off far more easily") does not follow from the code. Not measured.
- Impact: LOW (corrected from MED-HIGH)
- Confidence: low (net effect of the two terms not measured)
- Fix: test in game first. If patched: threshold `max(0.7f, gTimeStep)` -> `gTimeStep` (no floor), and correction speed `0.3*gap/max(gTimeStep, 50/30)` for steps below 50/30 (closes the same gap per second as at 30 fps). Both are unchanged at gTimeStep = 50/30.
- Status: VALID (not patched: needs an in-game test first (the threshold may make trailers break off less easily))
- Evidence: 0x719f91 `fld [0x8a1f90]` (0.7f); 0x719f97 `fld [0xc0fd50]; fcom st(1)` (max(0.7, step)); 0x719fb5 `fcompp` with the gap; 0x71a107 `fld [0xc0fd50]; fcom qword [0x8a1dc0]` (1.0: max(step, 1) for the correction); caller: CAutomobile::ProcessControl (Automobile.cpp:6300, trailer side) and bike paths (Automobile.cpp:4050/4054), every frame while towed.

### V5. src/Entity/Vehicle/Automobile.cpp:1923 CAutomobile::ProcessBuoyancyInWater (caller ProcessBuoyancy 0x6d6d70)
- Pattern: 1 — `m_buoyancyConstant = m_buoyancyConstant - m_mass * 0.001 * a2;` each frame in water, down to 80%. Below 100% the engine-on flag is cleared (`m_vehicleFlagBytes[0] &= 0xef`).
- Effect at 165 fps: a car in water loses buoyancy and its engine dies 5.5x faster.
- Impact: MED-HIGH
- Confidence: high
- Fix: multiply the decrement by `gTimeStep/(50/30)`
- Status: FIXED cc9802ba
- Patch: Automobile.cpp:1932, buoyancy decrement *PortK()
- Evidence: 0x6d71da `fld [esi+0x8c]; fld qword [0x8ae520]` (0.008) -> a2 = mass*0.008; 0x6d71e8 `fld [esi+0xa0]` compared with a2*100/125 (0x8a2228, 0x8bc5c8); 0x6d7205 `fld [esi+0x8c]; fmul qword [0x8a1fe8]` (0.001); `fmulp; fsubr [esi+0xa0]; fstp [esi+0xa0]`; 0x6d7223 compare with a2, 0x6d7234 `and byte [esi+0x428], 0xef`; no 0xc0fd50 in the block; caller: CAutomobile::ProcessControl (Automobile.cpp:3750) every frame.

### V6. src/Entity/Vehicle/Automobile.cpp:785 CAutomobile::ProcessCarWheelPair (0x6d2c90)
- Pattern: 5 — burnout yaw: `ApplyTurnForce(points[w1], (m_steerAngle * min(1,3000/turnMass) * -0.002 * turnMass) * right)`, no time step.
- Effect at 165 fps: a burnout with steering (gas + brake at standstill) spins the car 5.5x as fast (donuts).
- Impact: MED
- Confidence: high
- Fix: multiply the force by `gTimeStep/(50/30)`
- Status: FIXED 716448e2
- Patch: Automobile.cpp:797, burnout yaw factor *PortK()
- Evidence: 0x6d2d96 `fld [0x8bc384]; fmul [edx+0x90]` (-0.002*turnMass); 0x6d2dae `fld [eax+0x90]; fdivr qword [0x8a32b0]` (3000/turnMass); call 0x404350 (min); 0x6d2e00 `fld [ecx+0x494]` (steer angle); 0x6d2e58 `call 0x553a40` (ApplyTurnForce); no read of 0xc0fd50 anywhere in 0x6d2c90-0x6d3ef0; caller: CAutomobile::ProcessControl (Automobile.cpp:3902-3913) every frame.

### V7. src/Entity/Vehicle/Automobile.cpp:3809 CAutomobile::ProcessControl (0x6dfe40)
- Pattern: 5 — during a gear change (`m_vehicleFlagBytes[3] & 0x20`, gas > 0.4, player car): `ApplyTurnForce(-0.008f * min(m_turnMass, 2500) * at, -up)`, no time step.
- Effect at 165 fps: the nose-up pitch kick at each gear change is 5.5x as strong (the flag lasts as long as the audio gear-change state, not a set number of frames).
- Impact: MED
- Confidence: med (the flag is set by the vehicle audio, AEVehicleAudioEntity.cpp:3423/4824/..., whose own timing is frame-based in places, see S9/S10)
- Fix: multiply by `gTimeStep/(50/30)`
- Status: FIXED 716448e2
- Patch: Automobile.cpp:3849, gear-change pitch force *PortK()
- Evidence: 0x6e0c91 `fld [ecx+0x10]; fld qword [0x8a1df8]` (-1.0: -up); 0x6e0cb4 `fld [esi+0x90]` vs `[0x8a1fdc]` (2500.0, min); 0x6e0ce1 `fmul qword [0x8ae820]` (-0.008); 0x6e0d2f `call 0x553a40` (ApplyTurnForce); no 0xc0fd50 read between 0x6e0c53 and 0x6e0d2f; runs every frame in ProcessControl while the flag is set.

### V8. src/Entity/Vehicle/Automobile.cpp:366 CAutomobile::PlayCarHorn (0x6d14e0); src/Entity/Vehicle/BikeControl.cpp:331 CBike::PlayCarHorn (0x6e5840); m_hornTimer decrements: Automobile.cpp:3921, 4398, 4984 (ReduceHornCounter 0x6d05b0), Bike.cpp:488, BikeControl.cpp:158/1503
- Pattern: 3 — `m_nCarHornTimer--` (random 150..255 frames between honks or remarks for a blocked AI car) and `m_hornTimer = 0x2d` (45-frame honk), both counted in frames.
- Effect at 165 fps: blocked AI drivers honk and talk ("Say 0x16") 5.5x as often, and each honk lasts 0.27 s instead of 1.5 s. Traffic jams sound like chirping.
- Impact: MED (audio, very noticeable)
- Confidence: high
- Fix: count both timers in ms (e.g. decrement by `gTimeStep/(50/30)` in a float accumulator, or store gTimeMs deadlines). Overlaps with S12 (horn timer, audio group): patch once.
- Status: FIXED 716448e2
- Patch: Automobile.cpp:374/3954/4436/5027, BikeControl.cpp:344/159/1512, Bike.cpp:488: horn timers count 30 fps ticks
- Evidence: 0x6d1515 `mov al, [esi+0x519]; test al, al; dec al; mov [esi+0x519], al` (per-call countdown); 0x6d1529 `call 0x853e0c` (rand); `and al, 0x7f; sub al, 0x6a` (150..255 or 0..21); m_hornTimer = 0x2d stores follow; no time read; callers: PlayHornIfNecessary (0x6d15a0) from CAutomobile::ProcessAI (0x6e2e00, Automobile.cpp:4396/4407) every frame when `m_nCarCtrlFlags & 3` (blocked); Bike.cpp:486/498, Bmx.cpp:726/736; `m_hornTimer--` every frame in ProcessControl (Automobile.cpp:3921) and ProcessAI (4398).

### V9. src/Entity/Vehicle/SimpleBikeAI.cpp:1327 UpdateSimpleBikeAI (0x41ea40)
- Pattern: 4 — vehicles with the siren on: `if ((veh->m_randomSeed ^ rand()) == 0xad) veh->m_hornTimer = 0x2d;` each frame.
- Effect at 165 fps: AI emergency vehicles honk 5.5x as often (each honk is shorter, see V8).
- Impact: LOW-MED
- Confidence: high
- Fix: also require a random roll below `gTimeStep/(50/30)`
- Status: FIXED 716448e2
- Patch: SimpleBikeAI.cpp:1328, siren honk roll on Port30Tick()
- Evidence: 0x42149e `test byte [esi+0x42d], 0x80` (siren on); 0x4214a7 `call 0x853e0c` (rand); `movzx ecx, word [esi+0x20]; xor ecx, eax; cmp cl, 0xad`; 0x4214b7 `mov dword [esi+0x514], 0x2d`; no time read; callers: CAutomobile::ProcessAI (Automobile.cpp:4382/4404), Bike.cpp:471/495, Bmx.cpp:710/734, Boat.cpp:988/996, every frame for AI-driven vehicles.

### V10. src/Entity/Vehicle/Heli.cpp:991 and :1250 SendDownSwat (0x6fb260) / CHeli::ProcessControl (0x6fb920)
- Pattern: 3 — `field_9ba[slot] = 0xaa` (170 frames of rope), decremented once per frame. When it reaches 0 the rope is released.
- Effect at 165 fps: SWAT ropes hang for about 1 s instead of 5.7 s. Rappelling cops lose their rope early.
- Impact: MED
- Confidence: med-high
- Fix: count in time: a float timer decremented by `gTimeStep/(50/30)` (start 170), or a gTimeMs deadline (170 * 1000/30 = 5667 ms). (A fixed `0xaa * 5.5` does not handle variable frame times.)
- Status: FIXED 716448e2
- Patch: Heli.cpp:1261, rope frames count 30 fps ticks
- Evidence: 0x6fb550 `dec byte [esi+0x9b9]`; 0x6fb55e `mov byte [edx+esi+0x9ba], 0xaa`; in CHeli::ProcessControl 0x6fc120 `mov al, [edi]; test al, al; ... dec al; mov [edi], al` for each of the 4 ropes, no 0xc0fd50 read; caller: CHeli::ProcessControl (0x6fb920, vtable slot 11; the scan named it PreRender, which is wrong) every frame.

### V11. src/Entity/Vehicle/Heli.cpp:948 SendDownSwat (0x6fb260)
- Pattern: 4 — `if ((rand() & 0x7f) != 0) return 0;` each frame while the police heli has SWAT left.
- Effect at 165 fps: SWAT teams drop from the police heli 5.5x sooner (mean wait 128 frames: 4.3 s at 30 fps, 0.8 s at 165 fps).
- Impact: MED
- Confidence: high
- Fix: also roll `rand01 < gTimeStep/(50/30)`
- Status: FIXED 716448e2
- Patch: Heli.cpp:952, SWAT drop roll on Port30Tick()
- Evidence: 0x6fb2d1 `call 0x853e0c` (rand); 0x6fb2d6 `test al, 0x7f; jne 0x6fb5b3` (return 0); caller: CHeli::ProcessControl 0x6fc0f7 `call 0x6fb260` every frame when mission 0x28 and field_9b9 > 0 (Heli.cpp:1244).

### V12. src/Entity/Vehicle/AircraftGeneration.cpp:123 PlaneGeneration (0x702200)
- Pattern: 3 — `if ((CTimer::m_FrameCounter & 0x1f) != 0x1e) return;` (one run every 32 frames).
- Effect at 165 fps: corrected. Every choice is gated by gTimeMs (Hydra at 4+ stars: 60 s since the last one; ambient planes: 120 s; gang-zone planes: 350 s) and by count caps (n < 1, n < 5). The frame throttle only sets the delay between choosing a model and spawning it once loaded: about 0.19 s instead of 1.07 s. No police heli is generated here (model 0x208 is the Hydra). Nobody can see the difference.
- Impact: LOW (corrected from MED)
- Confidence: high
- Fix: none needed; if wanted, run on a 1067 ms gTimeMs interval.
- Status: VALID (not patched: the Fix says none needed (choices already gated on gTimeMs))
- Evidence: 0x702218 `mov eax, [0xc0fd40]; and eax, 0x1f; cmp ... 0x1e`; source AircraftGeneration.cpp:237-290 gates every choice on `gTimeMs > GenPlane_LastTimeGenerated + 60000/120000/350000`; caller: the per-frame car generation (CarRoadLinks.cpp:1339 comment: 0x702200 called after 0x707c20).

### V13. src/Entity/Vehicle/Automobile.cpp:1320 CAutomobile::ProcessCarOnFireAndExplode (0x6d5000)
- Pattern: 4 — burning AI heli or plane: `if (RandomRange(0, 250) < 3) AddExplosion(...)` each frame.
- Effect at 165 fps: 5.5x more mid-air explosions on burning AI aircraft (over a 5 s burn: about 2 at 30 fps, about 10 at 165 fps).
- Impact: MED
- Confidence: high
- Fix: scale the chance by `gTimeStep/(50/30)`
- Status: FIXED 716448e2
- Patch: Automobile.cpp:1332, burning-aircraft explode roll on Port30Tick()
- Evidence: 0x6d5455 `push 0xfa; push 0; call 0x407320` (RandomRange 0..250); 0x6d5464 `cmp eax, 3; jge`; then AddExplosion; no 0xc0fd50 read in the function; caller: ProcessControl (Automobile.cpp:3926) every frame; the burn timer that ends the burn is in ms.

### V14. src/Entity/Vehicle/Boat.cpp:519 CBoat::ProcessControlInputs (0x6f1a00)
- Pattern: 2 — `m_brakePedal += (brake/255 - m_brakePedal) * 0.1f;` (the steering next to it uses InputStep).
- Effect at 165 fps: corrected. Full brake crosses the 0.05 dead band on the first frame at both rates. The pedal then rises to full (time constant 10 frames: 0.33 s at 30 fps, 0.06 s at 165 fps) and, after release, falls to 0.05 in 29 frames (about 1 s at 30 fps, 0.18 s at 165 fps). Reverse thrust comes on and stops 5.5x faster.
- Impact: MED
- Confidence: high
- Fix: `* (1 - pow(0.9f, gTimeStep/(50/30)))` (do NOT use `0.1f * InputStep()`: InputStep() is gTimeStep (VehicleInput.h:13), which would change 30 fps behaviour to 0.167)
- Status: FIXED 716448e2
- Patch: Boat.cpp:523, brake pedal blend 1-0.9^PortK()
- Evidence: 0x6f1a33 `fild [ebp+8]; fdiv qword [0x8a3248]` (/255); `fsub [esi+0x4a0]; fmul qword [0x8a1d10]` (0.1); `fadd [esi+0x4a0]; ... fst [esi+0x4a0]`; first 0xc0fd50 read is later at 0x6f1b60 (steering); caller: CBoat::ProcessControl every frame for a player-driven boat.

### V15. src/Entity/Vehicle/Plane.cpp:982, 1006, 1027 CPlane::ProcessFlyingCarStuff (0x700590)
- Pattern: 2 — damaged control surfaces: `m_fLeftRightSkid = (1 - cnt*0.2) * m_fLeftRightSkid` (same for field_98c pitch and field_990 roll), each frame. These inputs are smoothed back toward the stick by `0.2*InputStep()` each frame.
- Effect at 165 fps: with damaged aircraft parts, the steady control authority is much lower (the per-frame cut outweighs the time-scaled recovery: with one damaged part about 23% of stick instead of 62%). A damaged plane barely answers the stick. Corrected: `m_planeDamageWave += ...` (Plane.cpp:927) is NOT frame-based: it adds the elapsed ms (`gTimeStep/50*1000`) each frame.
- Impact: MED-LOW (damaged planes only)
- Confidence: med
- Fix: `pow(1 - cnt*0.2, gTimeStep/(50/30))`
- Status: FIXED 716448e2
- Patch: Plane.cpp:921, damage control cut pow(cut, PortK())
- Evidence: 0x7008ce `fild [ebp-0x1c]; fmul qword [0x8a1fc0]` (cnt*0.2); `fld1; fsubrp; fmul [esi+0x988]; fstp [esi+0x988]`; same at 0x7009fb ([esi+0x98c]) and 0x700b24 ([esi+0x990]); the noise added after it is scaled (`* gTimeStep`); 0x7005ba `fmul qword [0x8a1ee0]` + fistp at the top (damage wave in ms: time-based); caller: CAutomobile::ProcessControl -> ProcessFlyingCarStuff (Automobile.cpp:3924) every frame. (The function is ProcessFlyingCarStuff, not ProcessControl.)

### V16. src/Entity/Vehicle/Vehicle.cpp:7398 CVehicle::ProcessBoatControl (0x715e30)
- Pattern: 6 (inverse) — wave slam: `sVar10 = (short)((volume - *prevVolume) * 10000.0); if (sVar10 > 200) {slam impulse + audio}`. The per-frame volume change shrinks with the step.
- Effect at 165 fps: a boat rarely gets wave-slam impulses or the slam sound (audio event 99 uses the same delta). The hull feels softer.
- Impact: LOW-MED
- Confidence: med
- Fix: compute `k = gTimeStep/(50/30)`; divide the delta by k before the audio test and the `> 200` test, and multiply the slam impulse by k (it is added per frame, without a step).
- Status: FIXED 716448e2
- Patch: Vehicle.cpp:7407/7447, slam delta /PortK(), slam force *PortK()
- Evidence: 0x7170ab `fld [ebp-0x64]; fsub [edx]` (immersion - *prevVolume); 0x7170b0 `fmul qword [0x8a8cb0]` (10000.0); `call 0x853e30` (ftol); 0x717113 `push 0x63` audio event; 0x71711e `mov edx, 0xc8; cmp di, dx; jle` (200); local_68 is gBuoyancy.m_fEntityWaterImmersion (not step-scaled); *prevVolume updated each call (Vehicle.cpp:7442/7447); caller: CBoat::ProcessControl (0x6f2860, 0x6f301f `call 0x715e30`) every frame.

### V17. src/Entity/Vehicle/Door.cpp:144-170 CDoor::Process (0x6f5ab0)
- Pattern: 6 — swinging doors, boot and bonnet: `speed *= 0.97f` (0.98 / 0.92) and `angle += speed` have no step, while the impulse and gravity term are scaled by `step`. In the 0x40-flag path the spring `speed -= angle*0.06*step` is followed by `angle += speed` per frame.
- Effect at 165 fps: open or broken doors are damped far more (0.97^165 = 0.007 per second instead of 0.97^30 = 0.40) and settle almost at once. Spring-loaded panels oscillate about 2.3x faster (sqrt(165/30)). Per-frame clamp `maxSpeed` allows 5.5x angular speed.
- Impact: LOW-MED (visual)
- Confidence: med
- Fix: `pow(0.97, step/(50/30))`, `angle += speed * step/(50/30)`, and scale the clamp
- Status: FIXED 716448e2
- Patch: Door.cpp:146/192, decays pow(x, PortK()), angle += speed*PortK(), dead band *PortK()
- Evidence: 0x6f5e0c 0.98 (`[0x8ae878]`), 0x6f5e1e `fmul qword [0x8adc30]` (0.92), 0x6f5e40 `fmul qword [0x8b1e50]` (0.97), `fstp [esi+0x14]` (speed) with no step; only the 0x220 model's spring term reads it (0x6f5e30 `fmul [0x8a1ef0]` 0.01, `fmul [0xc0fd50]`); 0x40 path: 0x6f5dbf `fld [0xc0fd50]; call 0x854b20` (pow) and 0x6f5de5 `fmul [0x8a3110]` (0.06) `fmul [0xc0fd50]`; caller: CAutomobile::ProcessSwingingDoor (Automobile.cpp:2644-2649) from PreRender (0x6d8e40) every frame, and CBoat (Boat.cpp:810).

### V18. src/Entity/Vehicle/Automobile.cpp:3636-3656 CAutomobile::ProcessControl (0x6dfe40); same in BikeControl.cpp:886, Train.cpp:1484-1490
- Pattern: 3/6 — rest detection: `m_vecForce = (m_vecForce + m_vecMoveSpeed)*0.5` each frame, compared with `(gTimeStep*moveLimit)^2` (a velocity compared with a step-scaled limit), then `m_restFrames > 10` frames.
- Effect at 165 fps: corrected. The 10-frame wait lasts 60 ms instead of 333 ms, so cars go to rest sooner once the test passes. The velocity limit is 5.5x tighter, but the residual speed of a resting car (one frame of gravity, `0.008*step`) also scales with the step, so the claim "slow cars rarely go to rest and keep creeping" is not shown; the net effect is unclear.
- Impact: LOW
- Confidence: low-med
- Fix: count restFrames as time (about 333 ms: accumulate `gTimeStep/(50/30)` and compare with 10); leave the step-scaled limits as they are unless a test shows creep.
- Status: FIXED (batch 3)
- Patch: Automobile.cpp:3714, BikeControl.cpp:896, Train.cpp:1494, m_restFrames counts 30 fps ticks
- Evidence: 0x6e01ef `fld [0xc0fd50]; fmul [ebp-4]` (step*moveLimit) for the compare; 0x6e0331 `inc byte [esi+0xb8]`; 0x6e0339 `cmp byte [esi+0xb8], bl` (10); resets `mov byte [esi+0xb8], 0` at 0x6e04a3...; caller: every frame in ProcessControl.

### V19. src/Entity/Vehicle/Boat.cpp:953 CBoat::ProcessControl (0x6f2860)
- Pattern: 1 — sinking boat (flag 0x20000000): `m_buoyancyConstant -= m_mass*0.001f*0.008f` each frame.
- Effect at 165 fps: wrecked or sinking boats go down 5.5x faster.
- Impact: LOW-MED
- Confidence: high
- Fix: multiply by `gTimeStep/(50/30)`
- Status: FIXED 716448e2
- Patch: Boat.cpp:964, sinking buoyancy step *PortK()
- Evidence: 0x6f2896 `test dword [esi+0x40], 0x20000000`; 0x6f28a5 `fld [esi+0x8c]; fld qword [0x8ae520]` (0.008) ... compare with mass*0.008*100/125; 0x6f28cc `fld [esi+0x8c]; fmul qword [0x8a1fe8]` (0.001); `fmulp; fsubr [esi+0xa0]; fstp [esi+0xa0]`; no 0xc0fd50 read; CBoat::ProcessControl is the boat's per-frame update (vtable).

### V20. src/Entity/Vehicle/CarAISteering.cpp:701 TriggerDogFightMoves (0x42aeb0)
- Pattern: 4 — `switch ((unsigned char)rand())` cases 0xc..0xf (4/256 per frame) start evasive moves.
- Effect at 165 fps: AI planes in dogfights start evasive moves 5.5x as often.
- Impact: LOW-MED
- Confidence: high (runs every frame for an AI plane on mission 0x3b while the player flies a plane, within 70 m and 15 m height)
- Fix: gate with `rand01 < gTimeStep/(50/30)`
- Status: FIXED 716448e2
- Patch: CarAISteering.cpp:702, dogfight move roll on Port30Tick()
- Evidence: 0x42afd9 `call 0x853e0c` (rand); `and eax, 0xff; add eax, -0xc; cmp eax, 3; ja` -> jump table; no time read; caller: GetAIPlaneToAttackPlayer (0x42b390, CarAISteering.cpp:807) <- VehicleMissionInputs.cpp:171 (mission 0x3b) <- the per-frame AI steering.

### V21. src/Entity/Vehicle/Automobile.cpp:5499-5501 CAutomobile::ProcessControlInputs (0x6dbd20)
- Pattern: 2 — handbrake rear-wheel steer (handling flag 0x40): `m_f2ndSteerAngle = gRearSteerSmoothing*m_f2ndSteerAngle - (1-gRearSteerSmoothing)*steer` while the handbrake is on (`m_vehicleFlagBytes[0] & 0x20`), else `*= gRearSteerReturnRate`.
- Effect at 165 fps: the rear steer of vehicles with this handling flag follows and returns 5.5x faster (corrected: it is handbrake rear steer, not general 4-wheel steer).
- Impact: LOW
- Confidence: high
- Fix: `pow(k, gTimeStep/(50/30))`
- Status: FIXED (batch 3)
- Patch: Automobile.cpp:5605, rear-steer blend and return rate pow(rate, PortK())
- Evidence: 0x6dc390 `test byte [esi+0x428], 0x20`; 0x6dc399 `fld [esi+0x498]; fld [0x94a534]` (0.9) blend, `fstp [esi+0x498]`; 0x6dc3bb `fld [esi+0x498]; fmul [0x94a530]` (0.9); no step; caller: ProcessControl (Automobile.cpp:4311/4315) every frame for the player car.

### V22. src/Entity/Vehicle/Automobile.cpp:5509-5521 CAutomobile::ProcessControlInputs (0x6dbd20)
- Pattern: 4 — "comedy controls" flag: `rand()%10` state changes each frame, and `m_steerAngle ±= 0.05f` per frame (a per-frame offset on the current steer, not accumulated).
- Effect at 165 fps: the random steer jitter flips 5.5x as often (a state lasts about 5 frames: 170 ms at 30 fps, 30 ms at 165 fps), so the wobble averages out and is weaker.
- Impact: LOW
- Confidence: high
- Fix: roll the state change with a time-scaled chance: `1-(1-p)^(gTimeStep/(50/30))` (p = 0.2 / 0.4 is not small)
- Status: FIXED (batch 3)
- Patch: Automobile.cpp:5621, steer state rolled on Port30Tick() only
- Evidence: 0x6dc3d1 `test byte [esi+0x429], 0x10`; 0x6dc3da `call 0x853e0c` (rand); `idiv 10`; state byte [esi+0x51a]; 0x6dc404 `fld [esi+0x494]; fsub qword [0x8a1e28]` (0.05); no step; same caller as V21.

### V23. src/Entity/Vehicle/Transmission.cpp:144 CTransmission::CalcDriveAcceleration (0x70a3d0)
- Pattern: 2 and 6 — `damping = blend * *shiftDamping + damping * (1 - blend)` (blend 0.85) each frame. Also (missed by the scan): `damping = 1 - m_EngineInertia * change`, where `change = progress/interval - *shiftProgress` is the change of the in-gear speed fraction since the last frame. That change is per frame, so it is 5.5x smaller at 165 fps.
- Effect at 165 fps: corrected and raised. The engine-inertia torque cut is much weaker while accelerating in gear, not only after a shift. Example: 10 m/s² engine, inertia 10, gear interval 0.2: damping about 0.67 at 30 fps but about 0.94 at 165 fps, so cars accelerate noticeably harder at high frame rates (up to about 40% in this example; more for high-inertia handling). The post-shift cut (shiftProgress reset to 0) also recovers 5.5x faster.
- Impact: MED (corrected from LOW: driving feel of every car)
- Confidence: med (size depends on each handling line's inertia; the per-frame dependence is certain)
- Fix: `k = gTimeStep/(50/30)`; use `change / k` (the change per 30 fps frame) in the damping formula, and `blend = pow(0.85, k)`. Both are identical at k = 1. Bikes pass null pointers and skip this block.
- Status: FIXED 716448e2
- Patch: Transmission.cpp:143, speed change /PortK(), blend 0.85^PortK()
- Evidence: 0x70a57e `fld [0xc0fd50]` only for fAcceleration (stored 0xcb9214); 0x70a646-0x70a664 progress/interval; 0x70a669 `fsub dword [ebx]` (minus *shiftProgress); 0x70a672/0x70a67e inertia multipliers [0x94b9b8]/[0x94b9bc]; the damping and the 0.85 blend ([0x94b9ac]) that follow read no time value; caller: CAutomobile::ProcessControl (Automobile.cpp:3856) every frame with &m_fIntertiaValue1/2 (non-null for cars).

### V24. src/Entity/Vehicle/AutomobileHydraulics.cpp:161-171 CAutomobile::HydraulicControl (0x6ce1a0)
- Pattern: 3 — auto ride-height counter `m_wMiscComponentAngle` counts frames 20..60 (`++` while moving, `--` while stopped).
- Effect at 165 fps: corrected. Starting to move from 0 jumps to 20 at once (no delay at any rate). The delay is when stopping: the car drops after 20 frames (0.12 s instead of 0.67 s), or 60 frames after a horn press (0.36 s instead of 2 s). Recovering from a partial count (1..19) is also 5.5x faster.
- Impact: LOW
- Confidence: high
- Fix: count in time (accumulate `gTimeStep/(50/30)` in a float, keep the 20/60 thresholds)
- Status: FIXED (batch 3)
- Patch: AutomobileHydraulics.cpp:171, m_wMiscComponentAngle steps on Port30Tick() only
- Evidence: 0x6ce564 `movzx ecx, word [ebx+0x86c]; cmp ecx, 0x14; jae`; 0x6ce5a3 `mov edx, 0x14` (0 -> 20 at once); 0x6ce5c2 `inc ecx; mov [ebx+0x86c], cx`; 0x6ce5d1 `cmp ecx, 0x3d` / 0x6ce5e9 `lea eax, [ecx-1]; mov [ebx+0x86c], ax`; no step; caller: CAutomobile::ProcessControl (Automobile.cpp:3698) every frame.

### V25. src/Entity/Vehicle/Automobile.cpp:868-876 ProcessCarWheelPair (0x6d2c90); BikeControl.cpp:1286-1288, 1355-1360 (0x6e7b10)
- Pattern: 1/2 — wheels in the air: `spin *= 0.95`, `spin += 0.05`, `spin -= 0.1` each frame. Also the bike front wheel: `m_wheelRotation[0] += m_wheelSpeed[0]` (no step).
- Effect at 165 fps: airborne wheels spin up and down 5.5x faster. The bike front wheel turns 5.5x faster in the air (visual).
- Impact: LOW
- Confidence: high
- Fix: scale by `gTimeStep/(50/30)` and use pow
- Status: FIXED (batch 3)
- Patch: Automobile.cpp:906, BikeControl.cpp:1302/1382, airborne wheel decay and steps scaled by PortK()
- Evidence: car: 0x6d3c60/0x6d3dc9 `fadd qword [0x8a1e28]` (0.05), 0x6d3cbd/0x6d3e26 `fmul qword [0x8a2258]` (0.95), 0x6d3c1b/0x6d3d84 `fsub qword [0x8a1d10]` (0.1), no 0xc0fd50 read in 0x6d2c90-0x6d3ef0; bike: 0x6e9522 `fmul qword [0x8a2258]; ... fst [esi+0x758]; fadd [esi+0x750]; fstp [esi+0x750]` (no step; the other branch at 0x6e9f6d does `fmul [0xc0fd50]`); callers: ProcessControl every frame.

### V26. src/Entity/Vehicle/Automobile.cpp:2332, Bike.cpp:801/808, Bmx.cpp:447
- Pattern: 2 — visual wheel height `pos = (z - pos)*0.75 + pos` each frame.
- Effect at 165 fps: the wheel's visual suspension is stiffer. Small effect (already 94% settled after 2 frames at 30 fps).
- Impact: LOW
- Confidence: high
- Fix: `1 - pow(0.25, gTimeStep/(50/30))`
- Status: FIXED (batch 3)
- Patch: Automobile.cpp:2393, Bike.cpp:807, Bmx.cpp:472, wheel-height blend 1-0.25^PortK()
- Evidence: car: 0x6d8f11 `fld qword [0x8a30c0]` (0.75); 0x6d8f2e `fsub [esi+0x838]; fmul st, st(1); fadd [esi+0x838]; fstp [esi+0x838]`; no step; caller: CAutomobile::PreRender (0x6d8e40) every frame. Bike 0x6ebbd0 and Bmx 0x6ef610: `fld qword [0x8a30c0]` (0.75); `fmul st(1), st`; `fld [esi+0x760]`; `faddp`: the same unscaled blend (checked by the integrator).

### V27. src/Entity/Vehicle/Bmx.cpp:153, 269-270, 287-288 CBmx::ProcessControl / ProcessDrivingAnims (0x6ee730, 0x6ee880)
- Pattern: 2 — `m_fSprintLeanAngle *= 0.95f`, `m_animLeanLeft/Fwd *= 0.95` each frame.
- Effect at 165 fps: BMX lean poses relax 5.5x faster (visual).
- Impact: LOW
- Confidence: high
- Fix: `pow(0.95, gTimeStep/(50/30))`
- Status: FIXED (batch 3)
- Patch: Bmx.cpp:157/278/304, lean decays 0.95^PortK()
- Evidence: 0x6ee86e `fmul qword [0x8a2258]` (0.95) on the sprint lean, no 0xc0fd50 read in 0x6ee730; 0x6ee880 loads [0x8a2258] twice for the anim leans (its two 0xc0fd50 reads, 0x6eed71/0x6eef71, belong to other terms); callers: CBmx::ProcessControl (vtable) and ProcessDrivingAnims from the bike's per-frame update.

### V28. src/Entity/Vehicle/Boat.cpp:1034 CBoat::ProcessControl (0x6f2860)
- Pattern: 2 — `m_EngineSpeed *= 0.95f` when not driven (the driven branch uses gTimeStep).
- Effect at 165 fps: the engine sound or prop of an abandoned boat winds down 5.5x faster.
- Impact: LOW
- Confidence: high
- Fix: `pow(0.95, gTimeStep/(50/30))`
- Status: FIXED (batch 3)
- Patch: Boat.cpp:1049, undriven engine speed decay 0.95^PortK()
- Evidence: 0x6f2b3e `fld [esi+0x5a4]; fmul qword [0x8a2258]` (0.95) -> 0x6f2bf7 `fstp [esi+0x5a4]`; no step in that branch (the driven branch at 0x6f2be2-0x6f2bf1 is step-scaled); per-frame CBoat::ProcessControl.

### V29. src/Entity/Vehicle/Automobile.cpp:3934-3990 CAutomobile::ProcessControl (0x6dfe40)
- Pattern: 6 (inverse) — pad rumble on a bump: per-frame suspension change `d > 0.3f` triggers StartShake. The per-frame change shrinks with the step.
- Effect at 165 fps: almost no controller rumble on bumps and landings (the port does drive rumble: port/posix/platform/input.cpp:641 SDL_RumbleGamepad).
- Impact: LOW
- Confidence: med
- Fix: compare `d / (gTimeStep/(50/30)) > 0.3`
- Status: FIXED (batch 3)
- Patch: Automobile.cpp:4028, compression change /PortK() before the 0.3 test
- Evidence: 0x6e1303 `fld [edi+0x10]; fsub [edi]` (prev - current compression, edi = esi+0x7d4); 0x6e130b `fld [0x8a1e10]` (0.3) `fcomp`; no step; StartShake calls at 0x6e1618/0x6e16c0 (`call 0x550480`); every frame in ProcessControl.

### V30. Frame-counter throttles (scan/AI cadence), LOW each
- Automobile.cpp:3927 `(m_FrameCounter & 7) == 5` MakeWayForCarWithSiren: traffic is cleared for the player's siren 5.5x as often.
- Automobile.cpp:4261 `(m_randomSeed + m_FrameCounter) & 0xf` parked-car-to-curb check.
- Automobile.cpp:5966 `% 20` heli-dust danger event: peds flee 5.5x as often.
- CarGeneration.cpp:731 `& 7` RemoveCarsIfThePoolGetsFull; CarCtrl.cpp:1108 `& 0x3f` cars-to-keep expiry check (the expiry itself is on time).
- SimpleBikeAI.cpp:1363 `& 0xf` cruise-speed update near gangs; PathSteering.cpp:804 `& 3` slow-down scan. (SimpleBikeAI also has two more `& 7` throttles at 0x41f494/0x41f595, same kind.)
- Effect: more frequent checks. Mostly harmless, but costs CPU, and the siren clear and flee events are 5.5x more frequent.
- Fix: run on gTimeMs intervals where the effect is visible (MakeWayForCarWithSiren, heli dust event)
- Status: FIXED (batch 3)
- Patch: Automobile.cpp:74/4011/6089, PortFrame30() for the siren make-way and heli dust cadence; other sites only spread work (not patched)
- Evidence: 0x6e128e `mov edx, [0xc0fd40]; and edx, 7; cmp dl, 5` (ProcessControl); 0x6decd6 `mov edi, [0xc0fd40]; mul 0xcccccccd` (% 20, 0x6deb10); 0x6e30c7 `add ecx, [0xc0fd40]; test cl, 0xf` (ProcessAI 0x6e2e00); 0x4344a3 `and eax, 7; cmp al, 3` (0x4344a0); 0x4256d3 `and eax, 0x3f; cmp al, 0x13` (0x4256d0); 0x421654 `and edx, 0xf; cmp dl, 0xe` (0x41ea40); 0x436c4d `add eax, [0xc0fd40]; test al, 3` (0x436c40); all per-frame AI/control/generation paths.

## Checked and OK (already scaled or time-based)
Steering, gas and lean inputs (InputStep), bike lean (pow(..., gTimeStep)), ProcessWheel/ProcessBikeWheel brake and adhesion (both scaled; coasting drag is port-fixed), transmission acceleration, flying control forces and damping, boat forces, boat buoyancy (ProcessBuoyancyBoat, scaled), plane damage wave (ms), train speed, AI cruise speed change (PathSteering.cpp:814), nitro, tire temperature, wheel-spin audio, car alarm and bike fire timers (ms), heli minigun and search light (gTimeMs), water creatures (deltaTime), suspension springs and damping (Physical.cpp, scaled).

On "more brake smoke at 165 fps": the skid-state decision in ProcessWheel keeps the brake/adhesion ratio at any rate (both scale with gTimeStep). AddSingleWheelParticles (Vehicle.cpp:2754) emits on every frame within 8 m of the player car (`emit` true), else on alternate frames, with `count = |v|*2` particles. That is correct only if the FxEmitter gate thins it. In this scope I found no unscaled cause for more skidding. Possible causes outside this scope: a gFx.Add*/FxSystem path that skips FxEmitter_c::AddParticle, or the skid sound.
- Status: REJECTED: a note, not a finding (no site to patch in this scope)
- Evidence: none needed; see V23 for a confirmed per-frame driving-feel difference (stronger in-gear acceleration at high frame rates).
