# fpsscan: group "peds"

Scope: src/Entity/*.cpp, src/Entity/Ped/, src/Entity/Object/, src/Entity/Dummy/, src/Ragdoll/, src/Weapon/, src/Animation/.
Reference rate: 30 fps = gTimeStep 1.667. At 165 fps gTimeStep = 0.303 (5.5x more frames).
Checked and clean (already scaled): CPhysical ApplyMoveSpeed/TurnSpeed/Gravity/ApplyFrictionSpeeds/ProcessShift/soft
collision, CPed::UpdateMoveSpeed/UpdateHeadingAndLean (heading part)/ProcessBuoyancy, sprint energy
(HandleSprintEnergy, ControlButtonSprint), breath refill, CWanted timers (gTimeMs), chase value, heat-seeker
steering, shot-info (flame) motion, animation blending/time (AnimBlendAggregate), wind sway / crane (gTimeMs),
PedStuckChecker (frame count scaled by step), SAM site / train crossing (gTimeStep), gun-flash fade (ms).

### P1. src/Entity/Ped/PlayerPedInfo.cpp:78 CPlayerPed::HandlePlayerBreath (0x627620)
- Pattern: 6 (scaled, then truncated to int) — `GenerateDamageEvent(this, this, 0x35, (int)(loss * 3.0), 3, 0);` with `loss = gTimeStep * rate`
- Effect at 165 fps: drowning damage per frame is `(int)(0.303 * 1.0 * 3) = 0`. With breath at 0, the player (on foot, in a car or on a bike under water: rate 1.0) takes NO drowning damage at all above ~150 fps (step < 0.333). At 30 fps: `(int)(1.6667*3)` = 4 (exact step, 4.99999988 truncated) or 5 = 120-150 HP/s. At 120 fps: 1/frame = 120 HP/s (about the same). When diving with the swim anim (rate up to ~2) it is 1/frame. Confirmed in asm (0x6276ca fmul 3.0, call _ftol).
- Impact: HIGH (player cannot drown)
- Confidence: high
- Fix: port-only float accumulator that keeps 30 fps exact: `acc += (int)((50.0f/30.0f) * rate * 3.0) * k` with k = gTimeStep/(50/30); emit `(int)acc` as damage when >= 1 and keep the remainder. Note: at exactly 50/30 the original truncates 4.99999988 to 4 (120 HP/s); real 30 fps frames (33/34 ms) give 4 or 5. The formula above gives 4 per 30 fps frame; a plain `acc += loss*3` would give 5 (a change).
- Status: FIXED cc9802ba
- Patch: PlayerPedInfo.cpp:82, above 30 fps a float accumulator of (int)((50/30)*rate*3)*PortK(); damage sent when >= 1
- Evidence: 0x627640 fld [0xc0fd50]; fmul [ebp+0xc] (loss = step*rate); damage path 0x6276c5 fld loss; fmul qword [0x8a2220]=3.0; call 0x853e30 (_ftol); call 0x76d6f0 (GenerateDamageEvent, weapon 0x35): integer damage per frame, no accumulator; caller: CPed::ProcessBuoyancy (0x5fdc70, from CPed::ProcessControl 0x6055ea) with rate 1.0, vehicle buoyancy (Automobile/Bike/Vehicle) and CTaskSimpleSwim::ProcessPed, all per frame

### P2. src/Entity/Ped/PlayerInfo.cpp:1005 CPlayerInfo::Process (0x5626e0), upside-down car check
- Pattern: 3 — `if (!(CTimer::m_FrameCounter & 0x1f)) { ... TimesUpsideDownInARow += at.z < -0.5f ? 2 : 1; } if (TimesUpsideDownInARow > 6 ...) health = min(health, 249)` (engine set on fire)
- Effect at 165 fps: the check runs every 32 frames = 0.19 s instead of 1.07 s. An upside-down, stopped player car (at.z < -0.5: +2 per check, 4 checks) catches fire (health 249) after ~0.6-0.8 s instead of ~3.2-4.3 s at 30 fps; tilted (+1 per check, 7 checks) after ~1.2-1.4 s instead of ~6.4-7.5 s. Player flips car and it ignites almost immediately.
- Impact: HIGH (gameplay, obvious)
- Confidence: high
- Fix: port-only frame-equivalent counter `fc += gTimeStep/(50/30)` (exactly 1.0 per frame at 30 fps); run the block when `(int)(fc/32)` changes. (A gTimeMs/1067 gate is close but not exact at 30 fps.)
- Status: FIXED cc9802ba
- Patch: PlayerInfo.cpp:1005, port frame counter (m_FrameCounter at 30 fps, +1 per Port30Tick above); check when it reaches a multiple of 32
- Evidence: 0x563b86 test byte [0xc0fd40],0x1f; jne skip; then at.z<0 (0x563bfe), |speed|<0.05 (0x563c3a, [0x8a1e28]=0.05), type 0/5, at.z<-0.5 ([0x8a22c0]) -> +2 else +1; caller: CWorld::Process 0x581770 calls CPlayerInfo::Process at 0x581d9d, per frame from CGame::Process

### P3. src/Entity/Physical.cpp:1193 CPhysical::ApplyAirResistance (0x555b90)
- Pattern: 1/2 — `m_vecTurnSpeed.x *= 0.99f; m_vecTurnSpeed.y *= 0.99f; m_vecTurnSpeed.z *= 0.99f;` (move speed above uses `pow(s, gTimeStep)`, turn speed does not). Confirmed in asm (fld qword 0x8ad5f0, three fmul, no gTimeStep).
- Effect at 165 fps: rotational damping per second 0.99^165 = 0.19 vs 0.99^30 = 0.74. Every vehicle (and physical with m_airResistance <= 0.1) loses yaw/roll/pitch rate much faster: spin-outs die quickly, cars in the air stop rotating, rolled cars settle sooner. Turn speed only: linear coasting speed is not affected by this line, so it does not explain "brakes as soon as W is released" by itself.
- Impact: HIGH (driving feel)
- Confidence: high
- Fix: `float t = pow(0.99f, gTimeStep / (50.0f/30.0f)); m_vecTurnSpeed *= t;` (exactly 0.99 per frame at 30 fps). Do not use `pow(0.99f, gTimeStep)`: it changes 30 fps (0.983 per frame).
- Status: FIXED cc9802ba
- Patch: Physical.cpp:1193, turn-speed decay powf(0.99, PortK())
- Evidence: 0x555c07 second branch (m_airResistance <= 0.1 [0x8a1d10], or m_type==2): move speed *= pow(s, [0xc0fd50]) (0x555c76-0x555ca4), then 0x555caa fld qword [0x8ad5f0]=0.99; fmul into +0x50/+0x54/+0x58 (turn speed), no gTimeStep; caller: CPhysical::ProcessControl 0x559670 tail-jumps to it at 0x5596f1, per frame for every physical

### P4. src/Weapon/WeaponProjectiles.cpp:4533 CWeapon::Fire (0x775590), continuous weapons
- Pattern: 1/4 — for types 0x25 flamethrower, 0x29 spraycan, 0x2a extinguisher `flag = false` -> `field_10 = gTimeMs` (no fire interval), so they fire every frame; each frame `inClip--` / `total--`, a new CShotInfo (Func_771be0 -> Func_76cee0), and for 0x25 `(rand() & 3) == 2` -> StartFireAt.
- Effect at 165 fps: flamethrower / spraycan / extinguisher use ammo 5.5x faster; 5.5x more flame shots (100-slot table fills, more ped/vehicle ignitions, more world fires); spraycan/extinguisher choke damage events (GenerateDamageEvent per shot) 5.5x more often.
- Impact: HIGH (ammo drain, fire spam)
- Confidence: med-high (assumes the use-gun task calls Fire every frame for these, as the zero interval implies)
- Fix: port-only, in the `!flag` branch for 0x25/0x29/0x2a: keep a float due time `due = max(due, gTimeMs) + 1000/30.0` and set `field_10 = (int)due - 1` (CWeapon::Update re-arms when `gTimeMs > field_10`, strict). Do NOT use `gTimeMs + 33`: at 30 fps a 33 ms frame does not pass `>` and the weapon would fire every other frame. Ammo, CShotInfo and the `(rand() & 3) == 2` fire roll then follow the shot rate.
- Status: FIXED cc9802ba
- Patch: WeaponProjectiles.cpp:4580, 0x25/0x29/0x2a fire on a 30 Hz grid of gTimeMs above 30 fps
- Evidence: 0x775a48 call 0x771be0 (types 0x25/0x29/0x2a); 0x775a4f mov byte [ebp-1],0 (flag=false); 0x775c8f cmp [ebp-1],0 -> 0x775ce0 mov ecx,[0xc0fd74]; mov [edi+0x10],ecx (next shot time = now). CWeapon::Update (state 1 -> 0 when gTimeMs > field_10) re-arms it the next frame; caller: CTaskSimpleUseGun::SetPedPosition 0x645250 -> FireGun 0x63e6f0 -> Fire, with field_d set every frame in the loop part of the anim for weapon flag 10 (continuous) weapons

### P5. src/Weapon/WeaponProjectiles.cpp:1155 and :1176 UpdateExplosions_76a6d0 (0x76a6d0)
- Pattern: 4 — car/quick-car/boat (types 4,5,6): `if (e->victim && !(rand() & 0x1f)) StartFireAt(...)`; aircraft (type 7): `rand()*100 < 5 && victim -> AddExplosion(victim, ..., 2, ...)`; both every frame while the explosion lives (4250 ms car, 3000 ms boat/aircraft).
- Effect at 165 fps: a car explosion spawns ~22 extra fires around the wreck instead of ~4; an aircraft explosion triggers ~25 chained rocket explosions (limited by the 16 slots) instead of ~4-5. Much more fire/smoke and explosion spam (matches "way too much fire/smoke").
- Impact: HIGH (visible, also damage from chained explosions)
- Confidence: high
- Fix: same draw, scaled chance with k = gTimeStep/(50/30): cars `rand() < 1024 * k` (k=1: exactly `!(rand() & 0x1f)`), aircraft `(rand() & 0xffff) * 3.0517578125e-05 * 100.0 < 5 * k` (k=1: same set as `(int)(..) < 5`).
- Status: FIXED cc9802ba
- Patch: WeaponProjectiles.cpp:1155/1183, same rand(), thresholds *PortK()
- Evidence: 0x76a7d5 call 0x853e0c (rand); test al,0x1f; jne skip -> StartFireAt (types 4/5/6, victim set); 0x76a9be cmp type,7; call rand; and 0xffff; fmul [0x8a1cf8]=1/32768; fmul 100; _ftol; < 5 -> AddExplosion; no gTimeStep in either; caller: Func_76d670 calls 0x76a6d0 at 0x76d675, called from CGame::Process at 0x54bdcf (GameStep.cpp:318), per frame

### P6. src/Entity/Physical.cpp:1387 CPhysical::ApplyFriction (0x5563b0), rigid-body branch
- Pattern: 5 — `imp = -speed * eff; if (imp < -maxImpulse) imp = -maxImpulse;` — the impulse limit is not multiplied by gTimeStep in the non-0x10 branch (the 0x10 branch does `gTimeStep / m_mass * maxImpulse`; ApplyFrictionBetween scales adhesion by gTimeStep too). Callers pass `GetAdhesiveLimit(cp) / n` (ProcessCollisionSector :3038, :3298) unscaled. Confirmed asm has only one gTimeStep read.
- Effect at 165 fps: when sliding friction saturates (car body / roof scraping on the ground or walls, objects sliding on the ground) it removes 5.5x more speed per second: crashed/rolled cars and sliding crates stop very quickly.
- Impact: MED (physics feel)
- Confidence: med-high
- Fix: in the second branch use `maxImpulse * gTimeStep/(50/30)` (port-only; k=1 at 30 fps; keeps the 30 fps limit per second).
- Status: FIXED 716448e2
- Patch: Physical.cpp:1398, rigid-body impulse limit *PortK()
- Evidence: only gTimeStep read is 0x556482 fld [0xc0fd50]; fdiv m_mass; fmul maxImpulse (flag-0x10 branch, ret 0x5564eb); rigid branch 0x556676 fld maxImpulse; fchs; fcom (clamp of -speed*eff) 0x556684, then ApplyFrictionForce 0x5566dd: limit unscaled; caller: CPhysical::ProcessCollisionSector (Physical.cpp:3038, :3298) with GetAdhesiveLimit(cp)/n, per frame per contact from ProcessCollision

### P7. src/Weapon/WeaponProjectiles.cpp:1292 UpdateProjectiles (0x76bc90), tear gas
- Pattern: 4 — `if (type == 0x11 && gTimeMs > endTime - 17500 && rand()*100 < 10) Func_57eaf0(pos, 6.0f, owner);` (Func_57eaf0 = GenerateDamageEvent weapon 0x11, damage 1, to every non-mission ped within 6 m)
- Effect at 165 fps: tear-gas choke events and damage on peds 5.5x more often (peds choke/die faster).
- Impact: MED
- Confidence: high
- Fix: `(rand() & 0xffff) * 3.0517578125e-05 * 100.0 < 10 * k` with k = gTimeStep/(50/30) (k=1: same set as `(int)(..) < 10`).
- Status: FIXED 716448e2
- Patch: WeaponProjectiles.cpp:1307, tear gas chance PortChance(PortK()*3277/32768) above 30 fps
- Evidence: 0x76bd7f cmp type,0x11; 0x76bd88 endTime-0x445c (17500) < [0xc0fd74]; 0x76bd99 call rand; and 0xffff; fmul 1/32768; fmul [0x8a2228]=100; _ftol; cmp 0xa; jge skip; 0x76be0a call 0x57eaf0 (radius [0x8a2460]); no gTimeStep; caller: Func_76d670 calls 0x76bc90 at 0x76d67a, per frame from CGame::Process

### P8. src/Entity/Ped/PlayerPedControl.cpp:1083 CPlayerPed::ProcessControl (0x62c1a0), drunk fade
- Pattern: 1/3 — `if (m_nFadeDrunkenness) m_nDrunkenness--;` per frame (255 -> 0)
- Effect at 165 fps: the drunk camera/handling effect after a mission fades in ~1.5 s instead of ~8.5 s.
- Impact: MED (mission feel)
- Confidence: high
- Fix: port-only float shadow of m_nDrunkenness, decremented by k = gTimeStep/(50/30) per frame; write back its integer part (k=1: one per frame).
- Status: FIXED 716448e2
- Patch: PlayerPedControl.cpp:1082, drunk fade on Port30Tick() only
- Evidence: 0x62c1d1 cmp byte [eax+0x41],0 (fade flag); 0x62c1d7 movzx [eax+0x40]; dec; jg -> 0x62c1f5 dec byte [eax+0x40] (one per frame), else 0 + call 0x73b830; caller: CPlayerPed::ProcessControl (vtable), per frame from CWorld::Process

### P9. src/Entity/Ped/Ped.cpp:2583-2598 CPed::ProcessControl (0x605200), bleeding
- Pattern: 3 — `if (m_nBleedingFrames) m_nBleedingFrames--;` (set to 200 in CDamageCalc) and `if (!(CTimer::m_FrameCounter & 3)) AddPermanentShadow(blood, life 2000-6095 ms)`
- Effect at 165 fps: with flag 0x40000 (continuous bleeding) 5.5x more permanent blood pools per second; the 200-frame bleed lasts 1.2 s instead of 6.7 s (same pool count, packed together).
- Impact: MED (visual)
- Confidence: high
- Fix: port-only float shadow of m_nBleedingFrames decremented by k = gTimeStep/(50/30); pools on a frame-equivalent counter (`fc += k`, add a pool when `(int)fc / 4` changes) instead of `FrameCounter & 3`.
- Status: FIXED 716448e2
- Patch: Ped.cpp:2584, bleeding countdown and blood-pool gate on 30 fps ticks
- Evidence: 0x605829 dec al; mov [esi+0x72f],al (m_nBleedingFrames, one per frame); 0x605831 test byte [0xc0fd40],3; jne skip -> AddPermanentShadow; caller: CPed::ProcessControl 0x605200, per frame from CWorld::Process

### P10. src/Ragdoll/IkMgr.cpp:95 IKChain_c::Func_635630 (0x635630), IK look-at / point chains
- Pattern: 2 — each frame the bone turns `acos(d) * m_Speed * weight` degrees towards the target (a fixed fraction of the remaining angle per frame).
- Effect at 165 fps: heads/arms snap to look-at targets ~5x faster (ped looks at player, CJ looks at things, conversation look-ats).
- Impact: LOW-MED (visual)
- Confidence: med (pose persists between frames; blend is time-based elsewhere)
- Fix: fraction `f = m_Speed*w; f' = 1 - pow(1 - f, gTimeStep/(50/30))` (needs f < 1; use f directly when k == 1 to keep 30 fps bit-exact); `ang = acos(d)*57.2958*f'`.
- Status: FIXED 716448e2
- Patch: IkMgr.cpp:99, turn fraction 1-(1-f)^PortK() above 30 fps
- Evidence: 0x6357e4 call 0x854db0 (acos); fmul qword [0x8a3e88]=57.2958; fmul [edi+0x44] (m_Speed); fmul w (0x634970) -> RtQuatRotate pose.quat; no gTimeStep in 0x635630; pose.quat is set once at chain setup (0x6353c0) and kept between frames; caller: IKChain_c::Func_636250 0x636293 <- CIkMgr::Func_636460 0x6364c9 <- CWorld::Process 0x581d13 (gIkMgr.Func_636460(gTimeStep/50), the argument is not used for the step), per frame

### P11. src/Entity/Ped/PedIK.cpp:1077 CPedIK::Func_619950 (0x619950), arm aim MoveLimb
- Pattern: 1 — `cur[0] += lim[2]` / `cur[1] += lim[5]` fixed step per frame towards the aim yaw/pitch (used by PointGunInDirection when s < 0); r==2 sets "arm on target" flag 1.
- Effect at 165 fps: only the drive-by path calls it with s < 0 (CTaskSimpleGangDriveBy, 0x648fd0). The arm swings 3 deg/frame yaw, 5 deg/frame pitch: 90/150 deg/s at 30 fps, 495/825 deg/s at 165 fps; the "arm on target" flag is reached sooner.
- Impact: LOW (drive-by aiming only)
- Confidence: high (asm checked; single s < 0 caller found)
- Fix: steps `lim[2] * k`, `lim[5] * k` with k = gTimeStep/(50/30), and the same scaled values in the `lim[2] > d` / `lim[5] > d` arrival tests.
- Status: FIXED (batch 3)
- Patch: PedIK.cpp:1081, limb steps lim[2]/lim[5] *PortK() for moves and arrival tests
- Evidence: 0x61999a fadd [edx+0x8] / 0x6199ac fsub [edx+0x8] (lim[2], yaw step), 0x619a0e/0x619a22 fadd/fsub lim[5]; no gTimeStep; only caller with s < 0: 0x619c1c in PointGunInDirection <- 0x648fd0 (drive-by aim) <- CTaskSimpleGangDriveBy::ProcessPed 0x64eca0 (call 0x64f165), per frame

### P12. src/Entity/Ped/PlayerPedControl.cpp:1336 CPlayerPed::ProcessControl (0x62c1a0), group remark
- Pattern: 3 — `if (!(CTimer::m_FrameCounter & 0x7f) && !FindPlayerVehicle(...))` -> Say(0x9d/0x9e) to the group, followers answer with 50% each
- Effect at 165 fps: CJ calls his far-away gang every ~0.8 s instead of ~4.3 s (subject to speech cooldowns).
- Impact: LOW-MED (audio spam)
- Confidence: high
- Fix: port-only frame-equivalent counter (`fc += gTimeStep/(50/30)`), run when `(int)(fc/128)` changes. (`gTimeMs / 4267` is close but not exact at 30 fps.)
- Status: FIXED 716448e2
- Patch: PlayerPedControl.cpp:1342, group remark every 128 30 fps ticks
- Evidence: 0x62cfa0 test byte [0xc0fd40],0x7f; jne skip; FindPlayerVehicle; followers > 0; distance 20..100 m; 0x62d06e/0x62d075 push 0x9e/0x9d; call 0x60bd00 (Say); caller: CPlayerPed::ProcessControl 0x62c1a0, per frame

### P13. src/Entity/Object/Object.cpp:1370 CObject::ProcessControl (0x5b9320)
- Pattern: 4 — `if (causesExplosion && (objFlags & 0x40) && (m_flags & 0x80)) if ((rand() & 31) == 10) { ...; DeleteRwObject(); }`
- Effect at 165 fps: exploded/broken explosive objects (barrels etc.) vanish 5.5x sooner.
- Impact: LOW
- Confidence: high
- Fix: `rand() < 1024 * k` with k = gTimeStep/(50/30) (k=1: same probability 1/32 as `(rand() & 31) == 10`).
- Status: FIXED (batch 3)
- Patch: Object.cpp:1388, 1/32 delete chance PortChance(PortK()/32) above 30 fps
- Evidence: 0x5b97f0 cmp [ecx+0x1f],0 (causesExplosion); 0x5b9805 call rand; and eax,0x1f; cmp al,0xa -> DeleteRwObject; no gTimeStep; caller: CObject::ProcessControl 0x5b9320 (vtable), per frame for objects in the process lists

### P14. src/Entity/Ped/PedIntelligenceCore.cpp:603 CPedIntelligence::LookAtInterestingEntities (0x61e4c0)
- Pattern: 4 — `if (RandomRange(0, 100) != 0x32) return;` then gIkMgr.LookAt(... 3000-5000 ms)
- Effect at 165 fps: 1% per frame = 0.3 tries/s at 30 fps (mean wait 3.3 s), 1.65/s at 165 fps (0.6 s). Looks last 3-5 s and IsLooking blocks new ones, so peds look at things ~85% of the time instead of ~55%.
- Impact: LOW
- Confidence: med (per-frame caller assumed)
- Fix: `x = (rand() & 0xffff) * 3.0517578125e-05 * 100.0; hit when 50 <= x < 50 + k` with k = gTimeStep/(50/30) (k=1: same set as RandomRange(0,100) == 50).
- Status: FIXED (batch 3)
- Patch: PedIntelligenceCore.cpp:603, 1/100 look-at chance PortChance(PortK()*0.01) above 30 fps
- Evidence: 0x61e525 push 0x64; push 0; call 0x407320 (RandomRange = (rand()&0xffff)/32768*range, 0x407325 call rand); cmp eax,0x32; jne return; caller: CPedIntelligence::Process 0x624900 (PedIntelligenceProcess.cpp:417) <- CPed::ProcessControl, per frame

### P15. src/Entity/Ped/Conversations.cpp:614 (0x43d720) and src/Entity/Ped/Ped.cpp:2611 CPed::ProcessControl (0x605200)
- Pattern: 4/3 — `if ((rand() & 0xfff) == 3) ped->Say(0x58)`; `if (((m_randomSeed + CTimer::m_FrameCounter) & 0x3fff) == 0 && (flags4 & 0x400)) Say(0x51)`
- Effect at 165 fps: ambient ped-to-player lines and the 0x51 remark 5.5x more often.
- Impact: LOW (audio)
- Confidence: med
- Fix: `(rand() & 0xfff) == 3` -> `rand() < 8 * k` (k=1: 1/4096); 0x51 remark: frame-equivalent counter (`fc += k`, per ped seeded by m_randomSeed) crossing a multiple of 16384. k = gTimeStep/(50/30).
- Status: FIXED (batch 3)
- Patch: Conversations.cpp:614, Ped.cpp:2658, Say chance PortChance(PortK()/4096); remark on a 30 fps tick counter
- Evidence: 0x43dfe2 call rand; and eax,0xfff; cmp 3 -> 0x43e0ea push 0x58; call 0x60bd00 (Say); 0x60598f add ecx,[0xc0fd40]; test ecx,0x3fff -> 0x6059b7 push 0x51 (Say); callers: UpdatePedToPlayerConversations 0x43d720 from CGame::Process (GameStep.cpp:355) and CPed::ProcessControl 0x605200, both per frame

### P16. src/Weapon/WeaponEffects.cpp:300-318 (0x776040), lock-on target marker
- Pattern: 1 — `m_Rotation += 0.75` / `+= 0.05`, `m_Size *= 0.9f`, `gCrosshairExtra += 2.0 / -= 2.0` per frame
- Effect at 165 fps: the auto-aim triangle marker spins and pulses 5.5x faster; the deactivate shrink is 5.5x faster.
- Impact: LOW (visual, very visible when targeting)
- Confidence: high
- Fix: multiply the increments (0.75, 0.05, +-2.0, 2.0*size) by k = gTimeStep/(50/30); size by `pow(0.9f, k)`.
- Status: FIXED (batch 3)
- Patch: WeaponEffects.cpp:299, marker rotation/pulse steps *PortK(), shrink 0.9^PortK()
- Evidence: 0x7769b4 fadd qword [0x8a30c0]=0.75 to m_Rotation; 0x7769c7 fld [0x8a1f70]=2.0; fadd into [0xd162e0+4*i]; 0x7769db fmul [0x8a1e08]=0.9 m_Size; 0x7769e9 fadd [0x8a1e28]=0.05; 0x776a20/0x776a55 pulse add/sub 2.0; no gTimeStep; callers 0x54e1d4 and 0x54e580 (render path), per frame

### P17. src/Entity/Ped/PlayerInfo.cpp:748-760 CPlayerInfo::Process (0x5626e0), money counter
- Pattern: 1 — `m_nDisplayMoney += step` (1/42/123/1234/12345) per frame
- Effect at 165 fps: HUD money rolls 5.5x faster.
- Impact: LOW
- Confidence: high
- Fix: run the step once per frame-equivalent (`fc += gTimeStep/(50/30); while (fc >= 1) { step; fc -= 1; }`). Scaling the step itself could overshoot m_nMoney.
- Status: FIXED (batch 3)
- Patch: PlayerInfo.cpp:748, money roll steps on Port30Tick() only
- Evidence: 0x563031 cmp m_nDisplayMoney,m_nMoney; steps 0x3039/0x4d2/0x7b/0x2a(42)/1 by |diff| (0x56304a-0x563082); 0x563087 sub / 0x56308b add; mov [esi+0xbc],ecx; no gTimeStep; caller: CPlayerInfo::Process from CWorld::Process 0x581d9d, per frame

### P18. src/Entity/Ped/Ped.cpp:2471-2481 CPed::ProcessControl (0x605200) and src/Entity/Entity.cpp:1301 CEntity::PreRender (0x545dc0)
- Pattern: 1 — ped clump alpha `a += 16` / `a -= 8` per frame; model `m_nAlpha += 16` per frame
- Effect at 165 fps: ped fade-in 16 frames (0.53 s at 30 fps, 0.1 s at 165), ped fade-out 32 frames (1.07 s -> 0.19 s), model (LOD swap) fade-in 16 frames (0.53 s -> 0.1 s).
- Impact: LOW (visual pop)
- Confidence: high
- Fix: scale by k = gTimeStep/(50/30) with a port-only float accumulator (k=1: +16/-8 per frame).
- Status: FIXED (batch 3)
- Patch: Ped.cpp:2495, Entity.cpp:1300, alpha fade steps on Port30Tick() only
- Evidence: 0x605384 test [esi+0x470],8; sub eax,8 (fade out) / 0x60539d add eax,0x10 (fade in), clamp 0..0xff, 0x6053b1 call 0x767200 (set clump alpha); CEntity::PreRender 0x545e39 add al,0x10 on mi->m_nAlpha (once per model per frame, flag 1); no gTimeStep; callers: CPed::ProcessControl and the per-frame PreRender pass

### P19. src/Entity/Ped/Ped.cpp:2545-2551 CPed::ProcessControl (0x605200), wetness
- Pattern: 1 — `m_nWetness++` (cap 100) in water, `--` out of water, per frame
- Effect at 165 fps: CJ gets wet/dry in ~0.6 s instead of ~3.3 s.
- Impact: LOW
- Confidence: high (but m_nWetness readers not found in scope)
- Fix: float accumulator scaled by k = gTimeStep/(50/30).
- Status: FIXED (batch 3)
- Patch: Ped.cpp:2571, wetness steps on Port30Tick() only
- Evidence: 0x605602 cmp [eax+0x8e],0x32 (water cover > 50) -> 0x605614 inc byte [eax+0x8c] (cap 0x64), else 0x605625 dec byte [eax+0x8c]; no gTimeStep; caller: CPed::ProcessControl 0x605200, per frame

### P20. src/Entity/Ped/Ped.cpp:1177 CPed::UpdateHeadingAndLean (0x600f10) and src/Entity/Ped/PedIK.cpp:1260 CPedIK::PitchForSlope (0x61a140)
- Pattern: 2 — `lean518 = lean518 * 0.75 + asin(dF) * 0.25`; `k = m_fSlopePitchLimitMult * 0.9f + k * 0.1`; non-player heading `m_fCurrentRotation += d * 0.5`
- Effect at 165 fps: body lean / slope pitch follow the ground faster; NPC small heading corrections snap faster.
- Impact: LOW
- Confidence: high
- Fix: `a = pow(0.75f, k)`, `lean = lean*a + target*(1-a)` with k = gTimeStep/(50/30) (same for 0.9/0.1); heading `d * (1 - pow(0.5f, k))`, blend `* pow(0.5f, k)`.
- Status: FIXED (batch 3)
- Patch: Ped.cpp:1149/1193, PedIK.cpp:1275, heading/lean/slope blends pow(w, PortK())
- Evidence: 0x601465 call 0x8545b0 (asin); fmul [0x8a23f8]=0.25; fld [esi+0x518]; fmul [0x8a30c0]=0.75; faddp (lean518 EMA); 0x60115a fld [0x8a1dd0]=0.5; fmul d; fadd [esi+0x558] (heading); PitchForSlope 0x61a1e2 fld [esi+0x10]; fmul [0x8a1e08]=0.9; fld k (1.0, or [0x8b7538]=0.85 when moveState 4); fmul [0x8b7590]=0.1; no gTimeStep in these steps; callers: CPed::ProcessControl 0x6057ca call 0x600f10, CPed::DoPreRender 0x602a43 call 0x61a140, per frame

### P21. src/Entity/Object/Object.cpp:1336-1340 CObject::ProcessControl (0x5b9320), rest detection
- Pattern: 3/6 — `if (|avg speed|^2 < (0.003*gTimeStep)^2) m_restFrames++; if (m_restFrames > 10) go static`
- Effect at 165 fps: 10 frames = 60 ms instead of 333 ms, but the speed threshold is 5.5x lower; net: objects settle/go static at different times (tiny drift may never go static, others freeze early).
- Impact: LOW
- Confidence: med
- Fix: threshold `0.003f * gTimeStep / k` (= 0.003*(50/30) always; same as now at k=1), count frame-equivalents (`rest += k`, static when > 10), averaging weight `1 - pow(0.5f, k)`. k = gTimeStep/(50/30).
- Status: FIXED (batch 3)
- Patch: Object.cpp:1335, rest detection: average 0.5^PortK(), threshold per 30 fps frame, m_restFrames on ticks
- Evidence: 0x5b95e4 fld [0xc0fd50]; fmul qword [0x8a3600]=0.003; squared; two fcompp vs |avg force|^2 and |avg torque|^2; 0x5b9651 inc byte [esi+0xb8]; cmp 0xa; jbe -> else go static; caller: CObject::ProcessControl 0x5b9320, per frame

### P22. src/Entity/Ped/PedPopulation.cpp:2629 UpdatePopulation (0x6345c0)
- Pattern: 4 — AddToPopulation / GeneratePedsAtAttractors attempted every frame (each with random rejections)
- Effect at 165 fps: empty streets refill with peds ~5.5x faster (still capped by the ped budget).
- Impact: LOW
- Confidence: med
- Fix: run the generation part (AddToPopulation / GeneratePedsAtAttractors) once per frame-equivalent (`fc += gTimeStep/(50/30); if (fc >= 1) { fc -= 1; generate; }`).
- Status: FIXED (batch 3)
- Patch: PedPopulation.cpp:2656, AddToPopulation / GeneratePedsAtAttractors on Port30Tick() only
- Evidence: 0x6345c0: after ManagePopulation (0x634607 call 0x6340c0) and the early returns, 0x634719 call 0x632500 (AddToPopulation) and GeneratePedsAtAttractors with no time or frame gate; caller: CGame::Process (GameStep.cpp:314, UpdatePopulation(1) when the previous call took < 4 ms), per frame

## Notes for other groups
- The same truncation risk as #1 (int damage from `gTimeStep * k`) may exist in fire/burning damage (CFire, outside this scope): grep `(int)(` near `gTimeStep` in src/World and src/Tasks.
- CTimer::GetTimeElapsedInMilliseconds truncates (`(unsigned)(gTimeStep/50*1000)`): 6.06 -> 6 ms at 165 fps (about 1% slow), harmless.
