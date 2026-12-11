# Audio source ownership audit (2026-12-11)

Scope: inspected address annotations and method definitions in all 42 current
`src/Audio/**/*.cpp` files, the unit map, and selected shared headers. Also searched
for audio method definitions outside Audio. This is a source ownership audit;
proposed moves below have not been compilation-tested. Address adjacency and class
ownership suggest experiments, not proof of original translation-unit boundaries.
Matching status cited below comes from `build/collision-unit-move/after-verified.log`.

## First candidates

| Current location | Candidate destination | Evidence / qualification |
|---|---|---|
| AEStreamThread.cpp: 4fecb0, 4fed40, 4fed70, 4fedc0, 4fee60 | Entities/AETwinLoopSoundEntity.cpp | Five substantial twin-loop methods immediately precede the existing twin-loop run at 4fef00; all five currently MATCH. Trial as one move and compare callers too. |
| AEStreamThread.cpp: 4fec30, 4fec80 | New StreamXorTransform.cpp, with its header alongside | Both methods operate on the XOR key, unrelated to the thread. Its ctor/dtor copies and global initializer currently live in AEDataStream.cpp and should not automatically move with them. Both methods currently MATCH. Original filename unknown. |
| AEPedAudioEntity.cpp: 4ee160 | AEPedSpeechAudioEntity.cpp, or inline definition in AEPedSpeechSlot.h | Empty speech-slot dtor lies between its ctor at 4ee150 and reset at 4ee170; current host is misleading. Prefer testing natural inline emission, keeping the target annotation in the emitting unit. |

## Larger mixed groups needing boundary trials

AEAudioHardware.cpp contains these distinct runs:

- 4e2100: empty CAEAudioEntity::UpdateParameters; candidate base audio entity unit.
- 4e2110–4e26d0: doppler, attenuation, reverb, camera-relative position functions;
  candidate Audio environment unit. They are currently declared in AEAudioUtility.h.
- 4e27a0–4e3f40: main hardware methods, with preceding small helper emissions.
- 4e4240–4e4670: random, interpolation, log/time and byte/millisecond conversion
  helpers; candidate Audio utility unit. Includes duplicate conversion copies whose
  provenance needs checking before consolidating.
- 4e46e0–4e4770: CAESound accessors and CEntity::IsPhysical; likely header-emission
  candidates near the collision boundary, not automatically AESound/Entity.cpp code.

AudioInitialise.cpp (5d4090–5d4b60) groups channel allocation, manager/entity startup,
audio utility, speech and vehicle state initialization, and engine startup. Candidate
owners are the corresponding hardware/manager/entity units. This requires testing;
do not bulk redistribute by class name. PedAudioBanks.cpp (5d46e0) and
PoliceScannerState.cpp (5d4b30) are explicitly documented as split after inlining
trials. Their names are provisional, but their separation must be preserved unless
an alternative grouping retains the original calls.

## Keep pending evidence

- AESound.cpp and AESoundManager.cpp interleave in 4fad00–4fcb00. Check which
  accessors/destructors are inline emissions before combining or further splitting.
- Pedless speech methods interleave with ped speech methods. A separate class does
  not establish a separate original object file.
- Foreign tiny methods in loaders, frontend, radio and vehicle files can be inline
  copies: DataStream setters in MP3TrackLoader, CAESound setters, CEntity/CVehicle/
  CPad accessors, base loader methods and SDK constructors. Do not move by class alone.
- AudioEngine.cpp's member ctor/dtor copies are analogous to the verified CPed EH
  emissions. Preserve their host unless natural header emission establishes better source.
- AudioMemoryHooks.cpp has an unidentified host library. Leave separate pending evidence.
- Static initialization/shutdown functions occupy separate linked section groups;
  their distant addresses do not justify separate source files.
- Audio destructors/helpers in Garages, FxSystem, Weather and VehicleRender may be
  caller-unit emissions. Do not collect them into Audio based on their class names.

## Regrouping pass

After the audit, moved the five twin-loop methods to AETwinLoopSoundEntity.cpp,
the two XOR methods to Loaders/StreamXorTransform.cpp, and the speech-slot destructor
to AEPedSpeechAudioEntity.cpp. Extracted the base callback into Entities/AEAudioEntity.cpp,
the six environment functions into AEAudioEnvironment.cpp, and the twelve utility
functions into AEAudioUtility.cpp. Their related data definitions moved with them.
AEAudioEntity.h, AEAudioUtility.h and StreamXorTransform.h now sit beside their units;
AEAudioEnvironment.h owns the environment declarations (included by the utility
header for existing callers). Generated initializer blocks stayed in their old units.
The hardware-only AudioLog10 noinline redeclaration was removed: its definition is
now external to the hardware unit. Uncertain groups above remain unchanged.

Final verification logs: `build/audio-unit-regroup/`.

All 27 moved bodies are unchanged. Of these, 23 MATCH; four environment functions
retain the same previous match percentages and sizes. Full match address-set
comparison loses nothing (10613 -> 10614, separate vehicle gain at 50da40).
Utility 12/12, twin-loop 11/11, XOR 2/2, base callback 1/1, environment 2/6.
Declarations: 0 dangerous; vtables/ABI: 0 fatal; size: 0 too-small/member/new;
alias WRITE: 0. Relocations retain the same five unrelated constant mismatches.
