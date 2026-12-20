# Handoff

## Small-function retry round 3 complete (2026-12-13)

Eight file-disjoint agents plus an integration pass worked the 201 `retry` rows of
`docs/small-nonmatching-skipped.tsv`. **186 of 201 matched, plus 28 other functions in the same files
(+214 MATCH, zero losses).** Live snapshot: **11,223 / 14,825 MATCH**. Relocations: 49,862 verified,
0 mismatch; declarations: 0 dangerous. Nothing is committed.

Left in the TSV: 15 retries (each with its instruction-level difference) and 86 skips.
- Same open difference in four: `cmp [this+K],0; je; mov eax,[this+K]` where ours loads once
  (0x421d10, 0x4259e0, 0x54ec70, 0x7685a0).
- 0x41dbf0 `CPlaceable::GetForward` matches as a by-value `CVector` return, but the by-value call leaves
  0x6b2610 (MATCH) at 99.9%, so it stays an out pointer (comment at the definition).
- 0x75cbf0 `ForecastWeather` 90.7%: the original keeps ecx live across the call to 0x75cb80, so that callee is
  probably in Weather.cpp and not inlined; the `units.txt` row of WeatherCycle.cpp carries the doubt.
- 0x4a6dd0 / 0x4a71a0 are about 950 bytes each, rewritten from the asm, about 60%.

Signature and type changes of this round (headers): by-value `CVector` for `CPickup::GetPosn`,
`CTrainNode::GetPosition`, `CAutoPilotNodeAddress::ToVector`, `GetLastWaypoint` / `GetNextWaypoint`,
`SetTrainPosition(CTrain*, CVector)`; `bool` for `IsTag`, `IsPedWithinSearchLight`,
`MakeRoomForPursuitCop`, `Interior_c::GetBoundingBox`, `tUserList::AddPedType`, `skipRead` of the two
`Load` methods in Text.h; `int` returns for the five `CList` methods; `CTaskTimer` gained inline
`IsOutOfTime()`; `Interior_c::field_3ec` and `CTaskSimpleRunTimedAnim::field_24` retyped.
`CPlayerInfo::GetPos` (0x560c80) matches with `__restrict` on its out pointer; the original returns by value.
Behaviour fixes: 0x664390 passed the ped where the original passes null; 0x746170 destroyed the two shadow
cameras in the wrong order; 0x4a6dd0 / 0x4a71a0 did not scale particle size and life.
`vtcheck.py`: 0 fatal. `abicheck.py`: FATAL 0. Not run this round: `sizecheck.py`, `aliascheck.py`, `clangdb.py --check`.
New patterns: "Small-function retry round 3" in `docs/matching-patterns.md`.

## P2-fill + P3 round complete (2026-12-12)

Eight file-disjoint agents worked the 12 new P2 fill-ins plus all 41 P3 quick wins.
**Our round: +33 MATCH, zero losses.** A concurrent script-core session added another
+11 matches (`RunningScript.cpp`: 0x468bf0, 0x468c50, 0x468fa0, 0x469150, 0x4692e0,
0x469450, 0x469600, 0x469630, 0x46abf0, 0x46ad60, 0x46ee20) and one new function
boundary, so the live snapshot is **10,692 / 14,823 MATCH**.
Relocations: 47,692 verified, 0 mismatch; declarations: 0 dangerous.

Our new matches: 0x4e05f0, 0x4e0670, 0x4e0da0, 0x5f5320, 0x5f67d0, 0x687150, 0x6beee0,
0x761900, 0x761960, 0x764d50 (G1); 0x48bbe0, 0x57afc0, 0x5fafd0, 0x61d280 (G2);
0x46fd70, 0x476180, 0x54e2b0, 0x586900, 0x6c2d40, 0x70a320, 0x732bd0 (G3);
0x41b120, 0x42ecb0, 0x62f140, 0x68a800, 0x70b200, 0x70cb20 (G4); 0x45db80, 0x561310
(G5); 0x554da0, 0x620380 (G7); 0x5de2f0, 0x6c7bc0 (G8).

Behaviour repairs include: SetIfCollisionIsRequired NaN rect test, CPed::GetCollisionFlags
NaN/float-constant/operand-order fixes, the underwater sense in 0x54e2b0, ScanForPedDanger
bit update, SetDriver armour max (previous round), and several bool/return-width fixes.

Near-matches left at phase 3/4: 0x4cd450 99.8%, 0x5430a0 99.7%, 0x65b640 99.2%,
0x60d670 99.1%, 0x5b0e10 98.5%, 0x68f230 96.0%, 0x60a8b0 94.7%, 0x5b0b80 92.6%,
0x607180 86.1%.

Header needs from this round are in `build/plan-2026-12-12/header-plan.md` (AnimBlend
flag signedness, CTaskSimpleCarWaitToSlowDown ctor order, CPed::AddFootstepEffects,
CAudioZones::Update, Wanted getters, ...).

Nothing was committed for this round: the tree contains our 33 matches plus the concurrent
script-core session's work. `scratchpad/` and `spec/` remain untracked.

## P2 batch complete (2026-12-12)

Ten file-disjoint agents worked the 270 P2 functions. Final tree: **10,648 / 14,822
MATCH, +12 and zero losses** from the 10,636 P1 baseline. New matches: `0x600cb0`,
`0x48b840`, `0x572370`, `0x7346d0`, `0x70b6c0`, `0x5cee20`, `0x54ecc0`, `0x422640`,
`0x5447d0`, `0x544450`, `0x456780`, `0x62eac0`. Relocations: 47,251 verified, 0 mismatch;
declarations: 0 dangerous.

Behaviour repairs: `CVehicle::SetDriver` took a minimum instead of max(m_fArmour,
m_nMaxArmour); `CVehicle::GetCollisionSubSteps` sent NaN/`>0.32f` to the wrong divisor;
`DisplayStatUpdate` skipped NaN where the original does not; `CEventHandler::HandleEvent`
was missing the original's 63rd dispatch entry (cases 14/60); `CObject::GetCollisionSubSteps`
stored the negated copy; several script/streaming/vehicle call-site fixes.

Near-matches for the next pass: `0x4cd450 HandleEvent` 99.8% (2 encodings), `0x5430a0`
99.7% (one commutative add), `0x65b640` 99.2% (3 scratch registers), `0x5b0e10` 98.5%,
`0x68f230` 96.0%, `0x60a8b0` 94.7%, `0x5b0b80` 92.6%.

Tool note: `score.py`/`stackmap.py` compile into shared `build/stackmap/<tag>` paths;
concurrent agents corrupt each other (StopIteration/FileNotFoundError). They need unique
tags or an env override before another parallel batch.

Queue regenerated from this tree: `docs/next-500.tsv` P0 32 / P1 157 / P2 270 / P3 41.
The P0/P1/P2 and header changes are uncommitted at the time of this note.

## P1 batch complete (2026-12-12)

Ten file-disjoint agents worked the 193 P1 functions. Final tree: **10,636 / 14,822
MATCH, +7 and zero losses** from the 10,629 P0 baseline. New matches: `0x5faa00`,
`0x5faab0` (CEventSoundQuiet dtors), `0x625510`, `0x625430` (ped relations), `0x636590`
(CIkMgr::CanAccept), `0x4d0a90` (model info), `0x4bd620` (event response type).
Relocations: 46,737 verified, 0 mismatch; declarations: 0 dangerous.

Behaviour repairs include: the CVehicle constructor built `m_autoPilot` twice (extra
rand), the `~CPedIntelligence` task-manager teardown was missing, the script dispatch
tables were replaced by explicit groups, traffic/steering call structure, collision and
streaming call sets, animation root updates, and the `UpdateGarments`/accessory unrolls.
The batch also produced a long list of header/unit-boundary needs: see
`build/plan-2026-12-12/header-plan.md` (TaskManager dtor, IK manager ctor, GetPosition,
GetAtRef, ReplayBlocks types, Acquaintance dtor, several unit splits).

The queue is regenerated from this tree: `docs/next-500.tsv` now has P0 32 / P1 157 /
P2 270 / P3 41, and `build/plan-2026-12-12/p1-groups-next.tsv` has the next 10 file-
disjoint groups. Note: another session committed `8a991506 Many constant fixes` during
the run; the P0/P1 and header changes are uncommitted, 60 paths dirty. Do not discard
them.

## Plan for 12-15 December (2026-12-12)

Next three days prioritise gameplay behaviour: script VM core, player control and
weapon processing, ped and car tasks, car physics, collision and line of sight, traffic
AI, plus a quick-win stream. Track table, day plan, gates and stop rules:
`docs/plan-2026-12-12.md`. Worklists: `build/plan-2026-12-12/`. Verified small
functions (do not re-audit unless the source changes): `docs/verified-functions.tsv`.
Ranked 500-function queue: `docs/next-500.tsv` (summary `docs/next-500.md`).
`CBike::ProcessControl` is behaviour-ok from user evidence (matched earlier, lost in
header movement); `0x4fffb0` is closed as a shared cleanup block, not a leak.
`tools/calldiff.py` fixed on 12-12: it counts self-recursive calls and stops the
Ghidra-size extension at a `ret` or a switch table; regenerated worklists say 752
functions with a call difference and 94 with a `MISSING` call (was 775/104).
Header pass: `CTaskSimpleCarSetPedOut` char and `TrainNode::Func_705640` float* retained;
full match 10,629, zero losses. `IsCarUpsideDown`, `GetSector`, `Vector.h`, `GetHeading`
and Bmx layouts are deferred pending dedicated A/B (see `build/plan-2026-12-12/header-plan.md`).
Baseline for the plan is 10,629/14,822 with 4,161 unmatched game functions (newest
12-12 14:15 full run); refresh it on Day 0 because the tree is moving. The
`CBike::ProcessControl` example in `docs/large-functions.md` was a MATCH earlier; the
current tree lost it in header movement. Behaviour is known, so it is behaviour-ok and
excluded from the queue. Restoring its byte match is separate cleanup. No source changes
were made by the planning pass.

## Audio tuning globals named (2026-12-11)

Renamed all 21 floats from the user's list, definitions/declarations/callers,
using tools/rename.py. Names/evidence comments are at the top of
AEPedSpeechAudioEntity.cpp; declarations in AEAudioData.h/AEPedSpeechState.h.
Jetpack sound 0/1 speed start/end; vehicle/on-foot wind-rush speed min/max and
normalized on-foot threshold; player speech volume boost; frontend/forced speech
default volume; speech roll-off with/without gVehicleAudioRadioDriver; Pedless
speech roll-off and volume. Four initializer-only endpoints are explicitly
gUnusedPedAudioRange1/2Start/End: intended sounds unknown, no guessed wind mode.
Two unidentified 0.0004 inputs are gGameAccelerationConst_AEPedSpeechAudioEntity1/2 (startup multiplies
each by 10.0); no physical meaning assigned. All storage/types/values preserved.
Evidence: original relocation references, UpdateJetPack, wind updater 4edce0,
speech playback; ../gta-reversed corroborates jetpack/speech behavior but has NOP
PlayWindRush. Artifact map/xrefs: build/audio-global-names/renames.txt and
native-refs.json (manual annotations included to avoid mislabelling initializers
as the preceding Ghidra function).

Checks in build/audio-global-names/: all 14822 function status/size/percentage
results identical to the immediately preceding full audit (10625 MATCH), delta
{}. Relocs 46555 verified, 0 mismatch, 349 unknown; declcheck 0 dangerous;
vtcheck 0 fatal, no compile failures (14 differing classes); ABI 0 fatal,
695 warnings; sizecheck --cached TOO SMALL/member/new 0; aliascheck WRITE 0.
Runtime audits rerun after full object refresh to close initial partial-cache
compile gaps. Source inputs remained stable, git diff --check clean. No commit.

## Five trivial Pedless overrides moved to header (2026-12-11)

Applied the successful small-inline trial: AddScriptSayEvent, GetAllocatedVoice,
WillPedChatAboutTopic, GetPedType and IsPedFemaleForAudio now have inline bodies
in AEPedlessSpeechAudioEntity.h. Kept their five native address annotations in
AEPedSpeechAudioEntity.cpp as explicit mangled targets, emitted with the unchanged
out-of-line Pedless constructor. No constructor/body visibility changes otherwise.
Logs: build/pedless-header-checks/. Full MATCH 10625/14822; all five still MATCH.
Versus earlier committed audit: nine gains, two pre-existing losses (4ee250 and
4f00a0, both already nonmatching in this task's frozen baseline); no losses from
this move. Relocs 46555 verified, 0 mismatch, 349 unknown. Declcheck 0 dangerous;
vtcheck 0 fatal (14 differing classes); ABI 0 fatal (695 warnings); sizecheck
--cached TOO SMALL/member/new 0; aliascheck WRITE 0. Sources stayed stable during
checks; git diff --check clean. No commit requested or made.

## Speech header trials (2026-12-11)

Checked ../gta-reversed: five trivial Pedless overrides and default ctor live in
its header; base ctors and shared templates stay in base cpp (explicit Pedless
instantiations; CPed include cycle documented there). Tested frozen current
src/include, no live inputs changed, 13 private compiler runs all succeeded.
Five trivial inline overrides preserve code AND symbolic relocations for all
283 checked annotations in Speech/AudioEngine/Ped, including all 242 matches.
Also inlining Pedless ctor loses ctor/engine-ctor/engine-initializer matches.
Base-header ctor plus separate Pedless cpp retains Pedless ctor match but loses
AddSayEvent; CPed ctor grows 1489->1585, inlining a native required base call
(CPed ctor already nonmatching, so not counted as lost MATCH). Some inline
definitions merely move objects, not actual byte losses. No production C++ or
headers changed by this experiment. Prior ownership conclusion was too strong:
failed declaration-only split proves no unique original ownership. Details in
docs/pedless-source-ownership.md; build/pedless-evidence/headers/report.json and
emissions-summary.json. Five trivial overrides are a safe candidate; constructor
header moves as tested are not a matching solution.

## Pedless source ownership evidence (2026-12-11)

Investigated whether Pedless methods should leave AEPedSpeechAudioEntity.cpp.
Full native speech-range disassembly and three private compiler probes support
keeping them together: combined constructor 101 bytes MATCH; separate with
current header 18 bytes, calls base; base-definition-visible probe 101 MATCH.
CPed ctor calls the base at 604530, while Pedless ctor inlines it; engine calls
Pedless at 513931. Interleaved method islands corroborate shared ownership.
Header-visible implementation remains a possible alternative, so this is strong
evidence rather than proof of original boundaries. No C++ sources moved.
Details: docs/pedless-source-ownership.md; artifacts: build/pedless-evidence/.

## EAX source GUID corrected (2026-12-11)

Corrected gEaxSourcePropertySet's final four bytes in AEAudioChannel.cpp to
ce 54 42 27, matching native 0x8a8b44. Focused contribcheck completed with a
stable snapshot, all four declared data objects MATCH, and exit 0. Report:
build/contribcheck/channel-guid-fix/summary.md. Other sessions' source edits
were preserved; no commit or whole-tree checks for this data-only correction.

## Audio source-data/contribution checker added (2026-12-11)

User requested a tool for progress beyond function MATCH. Added read-only
`tools/contribcheck.py` and 17 tests in `tools/tests/test_contribcheck.py`; guide:
`docs/audio-contributions.md`. Compiles private objects, uses actual i686 libclang
type extents/alignment, compares initialized and zero-storage bytes including
padding, checks pointer identities/relocation presence, inventories code/EH/RTTI/
vtables/strings/constants and tests atomic compiler-data candidates. It avoids
next-symbol size guesses, parent-function suffixes mistaken for EH addresses,
and initializer-code suffixes mistaken for variable storage. Unknown placement
and equivalent pointed contents are explicitly separate from data MATCH.

17 tests and py_compile pass. Current working-tree Audio runs correctly detected
concurrent source/header changes and returned incomplete snapshots; reports are
under `build/contribcheck/audio/`. Do not treat those aggregate counts as a frozen
current-tree audit. Other sessions are actively editing Audio; their files and
untracked micro*.obj artifacts were left untouched. No source fixes or commit.

Repeatable integration baseline: exported committed revision 87086e66 into
`build/contribcheck/committed/`, using existing compiler/SDK and native metadata;
copied the new checker there. This is a git archive, not a worktree or game run.
Report: `build/contribcheck/audio-committed/summary.md` / report.json; revision/tool
hash in `build/contribcheck/committed-baseline.json`. Snapshot stable, 46 units,
no compiler or type-parse failures and no annotation-selection issues.
633 project data rows: MATCH628, UNKNOWN3, EQUIVALENT1, MISMATCH1. Examined 149005
initialized bytes and 53402 zero-storage bytes; matching byte totals 148965/53399.
4164 contribution sections; 420 unannotated functions; 426 atomic compiler-data
checks: MATCH374, UNKNOWN48, EQUIVALENT4. Unmapped/unselected contributions are
investigation items, not automatically extra original code. Untyped SDK globals
and registration symbols remain listed separately (1186 emitted symbols).

Confirmed source-data bug: gEaxSourcePropertySet, AEAudioChannel.cpp, native8a8b44,
16 bytes; source offsets12..15 are 27 42 54 ce, original ce 54 42 27. The original
data blob masked this error. No correction made because this task was the checker
and that file is actively owned by another session. Three lifetime anchors lack
proven storage addresses; gPedVoiceTypes strings match contents but not identity.
The checker returns1 for this stable baseline's data difference,2 for incomplete
audits,0 only for no confirmed differences with some resolved data coverage.

## Whole-workspace pre-commit verification (2026-12-11)

User requested all current files committed after required checks. Logs:
`build/precommit-audio/`. Full comparison: 10618/14822 MATCH, zero prior losses.
Directory mode `./match src/Audio`: 939/1048, all statuses agree with full run;
includes the latest concurrent hardware changes. Source hashes stayed stable.
Relocs: 46502 verified, 0 mismatches, 349 unknown. Fixed the five old constant
mismatches from original bytes: widened 0.1f in garage travel, duck-camera blend,
and tank collision threshold; widened 0.3f/0.7f HUD scaling. Declcheck0 dangerous;
vtcheck0 fatal; ABI0 fatal (696 warnings); size0 too-small/member/new; alias WRITE0.
Four linker regression tests pass. Isolated final exe links and automatically
verifies 486 canonical owners and 456 original-order initializer pointers.
An initial alias run raced the compiler cache; rerun after compilation passed.
No game run or push. Commit includes Audio regrouping/emission, current vehicle
work, the directory matcher, builder selection/order fixes, and constant repairs.

## COMDAT selection and initializer order fixed (2026-12-11)

User authorized fixing both blockers found below. tools/exe/object_selection.py
now selects uniquely annotated select-any function owners, discards non-owner and
associated sections, and redirects references to the retained definitions. It also
exports 449 generated initializer functions and removes their per-object .CRT$XCU
entries. One original-order table contains all 456 entries (449 exported + 7
hand-written). Unmapped generated initializers fail with source/symbol details.
Build.py rescans live symbol usage after patching, including unreferenced pinned
UNDEF records; it verifies selected bodies/owners and all initializer pointers in
the actual linked image and writes layout-verification.json. Ambiguous annotations
are explicitly warned and left unchanged (3 current cases).

Removed two unwanted source initializers: redundant ={} on the audio box array;
gPcSave moved from SaveGame.cpp to SaveFiles.cpp beside its constructor, allowing
static initialization. No addressed function bodies changed for these fixes.

Isolated build linked successfully; no game run or commit. Output:
`build/binary-order-fix/exe/gta-sa-decomp.exe`. Integrated verification: 486 COMDAT
owners (1698 extra copies discarded), 456 pointers in native order. Map selects
AEDataStream's 93-byte deleting dtor and AESoundManager's 81-byte slot helper;
all 9 linked relocations in those two functions independently checked. Artifacts:
comdat-selection.json, initializer-order.tsv, layout-verification.json,
audio-helper-relocations.json. GTA_EXE_BUILD_DIR kept default build/exe untouched.

4 regression tests pass (real links, associated-section cleanup, original-order
table and rejected reversed order, unmapped initializer rejection, unreferenced
pinned-symbol handling). Full MATCH snapshot10618 vs prior10616: zero losses;
gains4e2280/4e2320 are concurrent work, not attributed here. Declcheck0 dangerous;
relocs same five unrelated constant mismatches. Logs: build/binary-order-fix/.
No need to resume the stopped matching campaign. Preserve all unrelated changes.

## Audio object-contribution audit (2026-12-11)

Completed focused audit of startup, sound/manager emission, displaced setters,
selected static data and builder selection. Report:
`docs/bringup/audio-object-contributions-2026-12-11.md`; evidence/trials:
`build/audio-object-audit/`. No game run, executable relink or commit.

Retained source changes: empty CAESoundChannelSlot ctor/dtor inline in the shared
header, target annotations in startup/manager; SetSpeedVariance and SetRollOffFactor
inline in AESound.h, with natural uses/emission annotations in Fire/GlobalWeapon.
Combining bank/scanner startup helpers removes native calls; keep separate and
state original ownership is unresolved. Putting three small startup methods in
headers and calling them from engine changed the existing engine body (501/78.4%
to 496/53.8%); rejected and saved trial. Sound/manager merge trial changes no prior
match status or key call multisets, so it proves neither separate nor shared ownership.

**Confirmed whole-binary blocker:** select-any COMDATs bypass build.py's strong
duplicate localization. Last linked map selects AEUserTracks's 33-byte DataStream
deleting dtor, while annotated/native 4e6fc0 is AEDataStream's 93-byte copy. It also
selects startup's channel-slot deleting dtor instead of manager's native 4fb2e0.
After the header fix both slot copies are 81 bytes, but startup calls array delete
8533b5 while manager/native call scalar delete 8534bd. See different-comdats.json
and channel-slot-emission.json. Need annotation-aware COMDAT selection/discard
(including associated EH), verified in final map. Do not solve this by simply
localizing all select-any copies. Original .CRT$XCU ordering is another remaining
builder obligation. Neither builder change was made during this audit.

Full-match snapshot 10616/14822 vs prior10614: no losses; gains 4e2110/50b990 are
not attributed to this source pass. Startup engine restored to 501 bytes /78.4%.
Setters/slot lifetime copies and canonical helper MATCH, relocations verified.
Declcheck 0 dangerous; vtcheck 0 fatal; sizecheck 0 too-small/member/new; alias WRITE0.
Relocs (later concurrent snapshot10617) has the same five unrelated constant
mismatches. Sampled bank/attenuation/collision tables match 9400 original data bytes.
ABI audit: 0 fatal, 696 global warnings (log in the evidence directory).
Preserve other sessions' changes; do not resume the stopped matching campaign.

## Audio regrouping pass verified (2026-12-11)

User authorized broad source moves, checks deferred until the end. Moved 27
unchanged bodies: five twin-loop methods out of AEStreamThread.cpp, two XOR
methods to Loaders/StreamXorTransform.cpp, speech-slot dtor to the speech unit,
base callback to Entities/AEAudioEntity.cpp, six environment functions to
AEAudioEnvironment.cpp and twelve utilities to AEAudioUtility.cpp. Related data
definitions moved with environment/utility functions. Their headers now sit
beside the units; utility includes the new environment header for existing callers.
Removed the hardware AudioLog10 noinline redeclaration: the definition is now in
another unit. Static initializers and uncertain startup/helper groups stayed put.

Final full match: 10614/14822, zero losses versus previous 10613 checkpoint;
the gain at 50da40 is separate vehicle work, not attributed to this move.
Moved bodies: 23/27 MATCH, four pre-existing environment mismatches unchanged
in percentage and size. Twin-loop 11/11, XOR 2/2, utility 12/12, base callback 1/1.
Declcheck 0 dangerous; vtcheck 0 fatal; ABI 0 fatal (695 global warnings);
sizecheck 0 too-small/member/new; aliascheck WRITE 0. Relocs: same five unrelated
constant mismatches (Garages, Camera, HudMessages, Automobile), no new mismatches.
Logs and body/address comparisons: `build/audio-unit-regroup/`.
Audit: `docs/bringup/audio-source-ownership-2026-12-11.md`. No commit or game run.
Other sessions' vehicle changes remain untouched. Do not resume stopped campaign.

## Collision unit regrouped (2026-12-11)

Moved InitialisePostLoading, ReportGlassCollisionEvent, ReportWaterSplashAtPosition,
Service and Reset from AEAudioHardware.cpp to AECollisionAudioEntity.cpp in address
order, bodies unchanged. Removed unused collision include and updated unit ranges.
Static initializer blocks stayed in their existing units; noinline left unchanged.
Collision: 24/24 MATCH, moved methods' 43 relocations verified. Full tree:
10613/14822 MATCH, no losses versus the previous 10612 snapshot (unrelated gain
at 5010f0). Declcheck: 0 dangerous. Relocs: same five unrelated constant mismatches.
Logs: `build/collision-unit-move/*-verified.log`, `collision.log`, `delta.json`.
Initial sandboxed runs were unsuccessful; verification rerun outside sandbox.
No commit or game run.

## Ped audio destructor emission verified (2026-12-11)

Targeted user-requested experiment, separate from the stopped campaign below:
removed `AEPedAudioDtors.cpp`. Empty inline destructors in the two audio headers
make `Ped.cpp` naturally emit both out-of-line EH copies; their target annotations
now live there. Both MATCH (5fa920: 91 bytes; 5fa9e0: 14 bytes), with all 14
relocations verified. CPed ctor/dtor unwind references agree with the original's
four EH jumps. This supports inline emission, not an original source filename.

Full before/after: 10612/14822 MATCH, zero lost or gained. Declcheck: 0 dangerous;
vtcheck: 0 fatal. Global relocs reports five constant mismatches in unrelated
Garages/Camera/HudMessages/Automobile code. Abicheck could not finish: missing
`build/match/src_audio_entities_aevehicleaudioentity.obj`. Evidence and logs:
`build/ped-audio-inline-dtors/`. No game run or commit. Preserve other dirty work.

## STOPPED: Audio Entities matching campaign (2026-12-11)

User stopped the campaign and requested verification and a vehicle-only commit.
All agents were interrupted. Do not resume the campaign automatically. Vehicle
work is committed as `76db9271` (132/155 MATCH, +41/-0); other campaign/header
changes remain uncommitted. No game run or push. Preserve unrelated dirty work.

Initial baseline: 247/398 entity annotations MATCH, global 10484/14807.
Recovered full checkpoint: **355/413 entities, global 10592/14822**, eliminating
**93 of the original 151 mismatches**, plus 15 separately counted recovered
entries. Exact address-set comparison finds **zero global prior MATCH losses**.
58 original mismatches remained at that checkpoint; workers have continued.
Final global relocation/declaration/vtable/ABI/size/alias checks are still due.

Durable brief, ownership and current task state:
`build/audio-entities-campaign/RECOVERY.md`. Initial source/objects:
`baseline/Entities`, `baseline/objects`; recovered source/header/object snapshot:
`recovery-before/`. Logs: `recovered-full-match.log`,
`recovered-full-match.delta.json`, `recovered-entity-match.log`.
Workers must save their reports and verified function-only patches in their
own scratch folders. Old full-unit candidates often predate later gains.

Root alone updates shared docs/unit map and runs the final frozen checks.
`scoped-relocs.py SOURCE.cpp [...]` is the safe focused audit: stock
`relocs.py ADDR` still prepares every unit before selecting one address.
Private c2 tracing is restored without modifying the external toolchain;
the recovery brief documents the wrapper and private-output requirements.

## Audio entity headers and readable speech tables (2026-12-11)

Split the 14 derived classes out of include/AEAudioEntity.h into their class
headers beside src/Audio/Entities units. The base-only header stays in include/
(its methods still span other units; no new object boundary was invented).
Expanded the existing AEPedSpeechAudioEntity.h (retaining SetCJMood), and gave
pedless speech its own header while keeping its methods in the speech unit.
Renamed include/AECollision.h to Entities/AECollisionAudioEntity.h. Moved all
existing size checks with their classes, deduplicated the twin-loop check, and
added Weapon 0xa0 / PoliceScanner 0x7c checks. All 18 entity headers compile alone.
Ped, Vehicle, Wanted, Garage, WaterCannon and AudioEngine now include their member
types explicitly. Placeable no longer includes the audio family. Camera, Garage,
ControllerCameraDrafts and AudioEngine have the forward declarations they used
to obtain accidentally from the combined header. Class and inline bodies unchanged.

User also requested readable AEPedSpeechAudioEntity.cpp: moved its remaining
large lookup/configuration tables into AEPedSpeechAudioEntityData.inc, at the same
position/order in the preprocessed unit, and reflowed the source/data at 120
columns. The expanded C++ token stream is identical; all 97 speech function
bodies and all 370 COFF code/data sections are identical. CPP 209168->61060 bytes;
maximum line length 49295->122 (the data include is at most 120). These tables
are speech sound-ID ranges, bank IDs, voice/model names and context timing;
they are not encoded audio samples.

Full match before/after: 10484/14807, exact MATCH set unchanged, no compile failures.
Speech focused check 64/97 (unchanged); declcheck 0 dangerous; vtcheck 0 fatal.
Global relocs 43812 OK, the same 2 unrelated HudMessages 596520 constants, 349
unknown. Diff check clean. Evidence: build/audio-header-split/ (delta.json,
header-check.log, final-match.log, declcheck.log, vtcheck.log, relocs.log,
speech-object-proof.json, speech-reflow-proof.json and before-src/).
No commit or game run. Preserve unrelated dirty work.

## Surface parser names and symbolic caller categories (2026-12-10)

Named the 29 surface attributes and nine audio columns parsed by the loaders,
plus their file/string/grip locals. Named packed-word masks/shifts and documented
why the loaders retain reverse-order packing rather than individual field stores.
Renamed GetFxKind to GetBulletFx. Replaced 36 numeric category references in
callers: adhesion comparisons/thresholds/switch cases, friction NONE/SPARKS,
and saved skidmark SANDY results. Kept nonzero friction as != FRICTION_NONE
(not == SPARKS), preserving other possible bit patterns. Grip/roughness scaling
constants remain numeric quantities.

Eight edited units: all 751 function instruction bodies byte-identical to their
fresh baseline, including both named-input loaders. All source string literals
unchanged. Full ./match 10484/14807, exact MATCH set unchanged; SurfaceInfos
52/52. Declcheck 0 dangerous. Global relocs 43812 OK, the same 2 unrelated
HudMessages.cpp 596520 constant mismatches, 349 unknown. Diff check clean.
Evidence: build/surface-polish/{baseline.json,after.json,focused.log,full-match.log,
delta.json,declcheck.log,relocs.log,task.diff,before-src/}. No commit/game run.

## Surface header relocation and enum-returning API (2026-12-10)

SurfaceInfos.h now sits beside src/Collision/SurfaceInfos.cpp; basename includes
still resolve. Replaced Automobile::ProcessControl's anonymous padded collision
point with CColPoint, required by the already-typed GetAdhesiveLimit argument.
The user's enum-typed category bitfields exposed MSVC signed-bitfield extraction:
3-bit adhesion 4/5 read as -4/-3 and five functions stopped matching. Fixed all
four enums with explicit unsigned int underlying types, then made GetAdhesionGroup,
GetSkidmarkType, GetFrictionEffect and GetFxKind return their respective enums.
CFx's nested BulletFx type/constants are qualified through CSurfaceEntry.

Surface unit now 52/52 MATCH (including the other session's two loader matches).
Full pass plus recompiled repaired caller units: 10484/14807, no exact matches
lost from 10482. Declcheck 0 dangerous. Scoped relocs across 37 header users:
1504 matched functions, 6218 OK, 0 mismatch, 44 unknown; three pre-existing
unextractable annotations recorded separately (4102b0, 410410, 60d090).
Global pre-fix relocation scan had the two unrelated HudMessages constant
mismatches described below. Evidence: build/surface-fields/enum-return-{match,
combined,declcheck-final,relocs}.log and header-move-* logs. No game run/commit.

## Surface grip field types and implicit padding (2026-12-10)

Both CSurfaceEntry grip bytes are signed (native MOVSX); wetGrip includes
negative data-file adjustments. Changed both to signed char, removed all getter
casts, and replaced double write casts with direct signed-char conversions.
The loader now calls _ftol2_sse twice as retail does, rather than inlining FISTP;
its overall unmatched similarity changes 13.1->11.3%, size 1092->1044. Both
getters remain byte-exact; full match set remains 10482/14807 with no gain/loss.
Declcheck 0 dangerous; surface relocs 198 OK, 0 mismatch/unknown. Removed explicit
pad_2: MSVC offset assertions prove grip +0, wetGrip +1, flags +4, flags2 +8,
sizeof 12 with implicit padding. Evidence: build/surface-grip/. No game run.

## SurfaceInfos naming and bool cleanup (2026-12-10)

Named all defined placeholders in SurfaceInfos.cpp: 32 surface methods renamed,
17 integer predicates changed to bool, caller result casts removed. Names follow
the shipped surfinfo.dat/surfaud.dat descriptions and native loader bit packing.
Corrected the old audio names at 577250/577270/577290 to wood/water/metal, updating
all callers without changing their targets. The two free leaves have behavioural
names only; their original owners remain unknown. Removed unused combined-unit
declarations/includes from SurfaceInfos.cpp. Existing dirty edits were retained.

Full before/after: 10482/14807 MATCH, exact address sets identical. Surface unit:
50/52 annotated MATCH; only the two loaders remain unmatched. Declcheck: 0
dangerous. Relocs in changed units: 4490 OK, 0 mismatch, 18 unknown. Global relocs:
43774 OK, 2 mismatches in untouched HudMessages.cpp 596520 (double 0.7/0.3 versus
float-rounded original values), 349 unknown. Unmatched caller scores: 4e5c00
28.9->28.4%, 62ee90 83.5->87.4%, 699d60 22.4->22.5%, 718b30 18.8->19.3%.
Evidence: build/surface-cleanup/{before.log,after.log,delta.json,relocs.log,
declcheck.log,surface-final.log,native-calls.tsv,before-src/}. No commit or game run.

## STOPPED 2026-12-10: matching round closed at 10,222

User requested the swarm stop safely, retain verified behavioral improvements even
where similarity decreased, then check, commit and push. All eleven workers stopped;
unfinished trials were reverted. Do not resume the old +1,000 campaign automatically.
The target was not reached: final full comparison is **10,222/14,726, +221/-0** from
10,001. All baseline MATCHes and annotations remain. Gains: 209 existing implementations,
8 newly recovered routines, 4 exact-prefix boundary confirmations. Matches are not bug counts.

Final frozen snapshot and logs: build/match1000-2026-12-10/final/. Relocations:
41,768 automatic OK, 0 mismatches, 348 automatic unknowns. Fourteen unknown sites in
eight gains have separate manual evidence: ten sites retained from checkpoint1 plus
four COFF WeakExternal deleting-destructor aliases (68a7a0/68a860/6c3df0/6c3e60).
Declcheck: 0 dangerous; vtcheck: 0 wrong/purecall; abicheck: 0 fatal, 729 warnings;
aliascheck: 0 write conflicts. Sizecheck: 0 too-small structures (843 sized; cached mode plus fresh changed-layout probes).
Final report: docs/bringup/match1000-final-2026-12-10.md.

Retained behavior repairs include the 70bf30 boolean ABI/body (4,956 native-vs-ours
executions, zero AL differences), signed camera countdown, single-add Ped method,
unsigned hour window, script cleanup/searchlight guards, FleePoint task flags, retail
float-rounded constants, image-write null result, animation/model initialization,
and collision output alias ordering. Real value APIs replace fake output parameters
for GetUp and AddMatrices. Drive-by 772010 remains unmatched; no gameplay fix is claimed.
The recovered 5a6a20 dispatcher was corrected during final review: unknown effect types
return without furnishing, as native 5a6a52 -> 5a6a30 proves.

Rejected trials include Clothes selector remapping, Radar flag zeroing, MirrorZone
unordered guards, IdleCam store removal, GetBoundCentre value API and RwV3d base changes.
Read the complete native extent: unordered x87 AH=0x45; equal AH=0x40. Tool evidence and
checkpoint1 report retain the audit history. No game run was requested or performed.

Unrelated concurrent library/assembler changes in tools/, AGENTS.md, other docs,
third_party/rw-asm, ml6/ml614, msvc-dx9sdk (d3dx9.lib linked), and the CRT/library unit-map hunks
are outside this commit. Do not discard them or stage them with the campaign changes.
The final snapshot uses HEAD match/relocs/exe tools and tracked third-party inputs;
all source/header bytes equal the live campaign tree. Compiler flags were unchanged.

## COMPLETED 2026-12-10: 10,001 MATCHes, partial-path cleanup, commit/push

- Full comparison reaches 10000/14718, +48/-0 from 9952; all starting matches
  retained. New gains are aligned three-byte ECX-to-EAX leaf entries with
  explicitly unresolved original class ownership. They are recovered entries,
  not 48 behavioral bugs. Ledger/report: docs/bringup/match10000-2026-12-10.tsv
  and .md. Evidence: build/match10000-2026-12-10/.
- The two remaining partial-path stops (Door 6f5ff0 and CarGenerator 6f4810)
  now follow retail's fallthrough. Both formerly stopped cases use uninitialized
  values in retail; this original undefined behavior is documented with sic.
  Runtime helper, unused declarations, obsolete lint/call-analysis machinery,
  and stale references are removed. General noreturn handling and generated
  whole-function stubs remain. Repository API-reference search is empty.
- Independent Door x86 differential: 1114 defined cases, old 54 mismatches,
  final 0. Threshold comparisons now reject unordered inputs as retail does.
  Negative directions still overwrite saved delta.x: an initial incorrect
  reading was caught/reverted by the differential check. Undefined direction
  reads are excluded, no gameplay-run claim. CarGenerator's default reads an
  unwritten stack value and has no deterministic fallback to reconstruct.
- Full private-object checks: 39254 relocations verified, 0 mismatch, 1872
  globally unknown (unchanged); declcheck 0 dangerous; vtables/ABI 0 fatal;
  alias WRITE 0; cached unchanged layouts 0 TOO SMALL/member/new. 137 tool tests
  pass; runtime compiles with the retired symbol absent; diff check clean.
- User requested commit/push immediately. Accumulated matching, call-audit,
  ownership and cleanup work is committed. Upstream gameplay commit 292c1cf3
  is integrated: keep our previously differential-tested 6b4150 fight controller,
  retain upstream 6b4900 weapon-control and other gameplay fixes. Post-merge full
  comparison and relocation set reach 10001/14718 (+6129f0, no losses from 10000),
  39255 relocations verified / 0 mismatch / 1872 unknown; declcheck 0 dangerous.
  Seven changed source units recompiled, unchanged private objects reused with
  source/header hash checks. Local Wine keeper/lock files are excluded. No game run.

## COMPLETED 2026-12-10: user's round of 200 additional MATCHes

- Requested +200 from 9712; fresh full pass and independent relocation address
  set confirm **9952/14670, +240/-0**. All 9712 starting matches are preserved.
  Breakdown: 225 newly annotated/recovered routines, 15 existing implementations
  brought to MATCH, no boundary-only confirmations. These are matches, not
  240 behavioral bugs; most gains are small accessors/helpers/allocator methods.
- Final evidence: build/match200-2026-12-10/. baseline.json holds the starting
  set; full-match-delta.json and relocation-match-delta.json hold exact gains
  and losses; final-summary.json records counts. Durable report and 240-row
  ledger: docs/bringup/match200-2026-12-10.md / .tsv.
- Relocations: 39254 verified, 0 mismatch, 1872 unknown globally. Three new
  unknowns (6586f0, 6d1140, 766560) are ___CxxFrameHandler3 -> 8536ff; independently
  verified against the compiler-library body's 54 bytes and its known internal
  call target 85e32b (crt-evidence.json). Manual and automatic results stay
  separate in the ledger. Declcheck 0 dangerous. Vtables 0 fatal, 14 nonfatal
  class differences; ABI 0 fatal, 746 warnings; alias WRITE 0; fresh sizecheck
  846 addressed structs, 842 sized, 0 TOO SMALL/member/new. Diff check clean.
- An unrelated external full-match process was using build/match concurrently.
  Final verification therefore uses private objects for all 662 annotated units
  via isolated_checks.py. Compiler flags and checker rules are unchanged.
  Source/header/input hashes agree through verification (1300 files); object
  and original artifact hashes are retained. The final units.txt/doc changes
  happen after the verification and do not change compiled source.
- Existing implementation gains include original bounds/signedness, direct
  towing cleanup access (704090), Automobile::Fix stores (6d1140), clone byte
  shift (6586f0), float comparator constant width (6c3760), and CTxdPool's
  0x14 layout (766560). TxdPool had a duplicate derived ownsMemory flag beyond
  ObjectPool; it now uses inherited ownsArrays. Its ctor 766130 is still
  nonmatching. No gameplay validation or game run is claimed.
- 35 new ECX-to-EAX leaf entries use fastcall adapters with explicitly unknown
  original class ownership. Placement follows the current unit map, with no
  new source-boundary claims. CValueHolder has 14/15 annotated MATCHes: direct
  dword reset 6a35a0 is faithful memory behavior but remains unmatched; 6a35b0
  (+270 clear) is unwritten/owner unknown. Do not mark the unit done.
- Larger FireUpdate target 54ac90 remains at 2968 bytes, frame c8, 879 exact
  aligned instructions, 98.8% slots. New double/float operand trials emitted
  identical code; no trial retained. Fight/drive-by work from earlier rounds
  remains unchanged by this campaign.
- All workers are frozen/completed. No commits, staging, game runs, or source
  moves. Preserve all earlier dirty changes. Before snapshots and scoped logs
  are in the evidence directory's root-before/ and per-agent subdirectories.

## COMPLETED 2026-12-10: user's target of 100 additional MATCHes

- Explicit goal: +100 from 9612, preserve all original matches, check relocations
  and declarations. All required work and final checks are complete.
- Full and final relocation passes confirm exactly +100/-0 = 9712/14444. Breakdown: 43 newly
  reconstructed functions, 31 existing byte-identical functions whose missing
  next-function boundaries are now established, and 26 existing implementations
  corrected. These are functions, not 100 behavioral bugs.
- Evidence: build/match100-2026-12-10/. baseline.json holds all 9612 starting
  matches; progress.json is the current per-file tally; tally.py recomputes it;
  check_units.py compiles independent units and writes src_*.cpp.log. pool.after.log
  is the additional pool-unit pass. Ledger: docs/bringup/match100-2026-12-10.tsv.
- Final logs: match-all.log, declcheck.log, relocs-final.log, sizecheck.log.
  Relocs: 39117 verified, 0 mismatch, 1869 unknown globally. Five new unknowns
  are CRT helpers independently verified against compiler-library bodies and
  their known call targets (crt-evidence.json). Automatic/manual evidence remains
  separate in the ledger. Declcheck 0 dangerous. Fresh sizecheck: 0 TOO SMALL,
  member or new findings (845 addressed structs, 841 sized). Diff check clean.
  One masked 0.7 double-vs-widened-float constant in 621a80 was caught/corrected;
  final per-file and relocation-set comparisons retain +100/-0.
- Major work: 15 GamePool::CountUsed instances plus their 15 preceding dtors;
  missing accessors/resetters/ctors (class/field ownership inferred where explicit);
  unsigned/signed return, byte and scan corrections; vector expressions;
  GangDriveBy removed unused trailing members (sizeof 58->44); FollowLeaderAnyMeans
  retained 4 bytes of storage proven by original Clone allocation (sizeof 20->24).
  Global pass must verify all allocation callers after these layout changes.
- Gang-war save fields +34/+50/+54 are floats, previously ints that converted on
  save/load. Construct and Extract now MATCH. Several NaN comparisons fixed to
  original strict/non-strict forms. Audio SetNextStream returns int zero (EAX),
  timestamp comparisons return boolean in AL. Timestamp 636b10 MATCH; 636b70 is
  behaviorally equivalent but remains unmatched (layout of returns).
- Before snapshots: build/match100-2026-12-10/before/ with original relative paths;
  PoolClasses.before.h / PoolInstances.before.cpp separately. Existing dirty
  changes from all earlier work must remain. No agents spawned, commits or game run.
- CValueHolder's eight annotated functions all MATCH; the range still has omitted
  getters at 6a3540 onward (valueholder-tail.asm). Do NOT mark the whole original
  unit done merely because all annotations match. Most neighboring tiny functions
  were missing from Ghidra's original boundary table; no matcher rules were relaxed.
- Durable report: docs/bringup/match100-2026-12-10.md; per-address ledger is
  docs/bringup/match100-2026-12-10.tsv. final-summary.json records final counts.

## 2026-12-10 Continued candidate matching: +21, no losses

- Continued autonomously at the user's request. Final match set is 9612/14401,
  +21/-0 from the preceding 9591 baseline. One full pass recorded 9609; final
  per-file passes restore two derived-ctor regressions and add the hydrant gate.
  final-match-delta.json lists the exact final addresses. No game run or commits.
- Gains: 40f870, 43ec60, 442170, 4633e0, 463450, 4a7570, 4a7890, 4a7920,
  4a79b0, 4bcc90, 4bf730, 4bf7b0, 4bf8b0, 4c3c00, 4c3d40, 5d3d30,
  61af20, 61b040, 6c0880, 70e360, 76e050.
- Concrete behavioral repairs: replay deletion rollover threshold 99984 (not
  100000), three splash thresholds 625 (not 624), WinMain clears DeclTypes /
  D3DDTCAPS_DEC3N at D3DCAPS9+ec rather than adapter count at +e8. WinMain still
  99.8%, only the known gSubsystemEventSent store scheduling difference remains.
- Collision-event ctor movement-state arguments are int, with byte/short storage.
  Propagate to derived forwarding ctors (61aec0/61afe0) as well as base ctors.
  Both derived five-function units now MATCH completely. Header change required
  checking all other callers; the full pass caught the initial partial change.
- Vector subtraction followed by MagnitudeSqr/Magnitude recovers original x87
  operand loads where scalar component assignments were two bytes off. Additional
  gains include AL-only tests, signed scan/animation ID, switch EH case order,
  strncmp argument order, and explicit vehicle-model cases sharing the default.
- 6b4150 operand-order trials made no progress; source remains the prior batch's
  tested version. WinMain constructor/staging trials did not fix store ordering.
  Failed trials were discarded. New sources preserve all earlier dirty changes.
- Evidence: build/matching-next-2026-12-10/. Durable details and verification:
  docs/bringup/matching-candidates-2026-12-10.md. The final relocation/declaration
  logs are relocs-final.log / declcheck-final.log in the evidence directory.
- Final checks completed: relocs 9612 matched functions, 38904 verified,
  0 mismatch, 1864 unknown. Relocation match-set delta independently confirms
  +21/-0 after recompiling all stale callers. Declcheck 0 dangerous;
  git diff --check clean. No second full match compile was needed.
- Larger candidate inspected: FireUpdate.cpp::Func_54ac90 (2968 bytes, frame c8,
  879 exact aligned, 98.8% slots). Remaining differences are x87 color scaling
  and dot-product order. Simple commutative operand/DotProduct trials emitted
  identical code; no source edit retained. Continue from FireUpdate.before.cpp
  and fire-manager.log / fire-score.log in this batch's evidence directory.

## 2026-12-10 Fight control, drive-by, and nine MATCH gains

- User redirected work from global ownership/call matching to unmatched functions
  and gameplay differences, specifically fight stance 0x6b4150 and drive-bys
  that animate without firing. Work autonomously in batches; full checks only
  at integration. No commits and no game run in this batch.
- Fight controller repaired: unlocked input was incorrectly zeroed, timer used
  the wrong field/type, last-command threshold and direction commands were wrong.
  Co-op projection, heading input, float staging, target checks and smoothing now
  follow retail. Still unmatched, 1963 vs 1965 bytes, exact 0x30 frame, 603 exact
  aligned instructions, 92.20% mnemonic and 91.6% slot agreement. Final source
  corresponds to fight-variants/final_round.cpp (formatting differs only).
- Drive-by readiness 0x648750 now MATCHes: blendDelta==0 is accepted. Shot
  builder 0x648900 uses valid bone slot 6 rather than out-of-range slot 24.
  ProcessPed 0x64eca0 uses retail's 0.2667f/0.4333f/0.3f animation windows.
  Driver shot 0x772010 restores vector float rounding for movement, dispersion
  and scaled muzzle offset. Bullet dispatcher 0x76fb50 now MATCHes, with by-value
  CVector arguments and original event-expression placement.
- Isolated x86 differential tests execute retail and compiled code against the
  same mocked dependencies: fight 2014 cases, readiness 30, passenger process
  501, passenger shot 301, driver controller 501, driver geometry 1000. All final
  cases agree (fight/driver geometry bit-exact; passenger shots tolerance 2e-5).
  These are not whole-game validation or proof that all drive-by bugs are fixed.
- Integrated preceding seven near-match gains: 405a00, 405f90 (IPL typed arrays /
  duplicate inherited field); 5197b0 (camera comparison and constants); 5731f0
  (unsigned-to-float staging); 613820 (AddEvent bool return); 635130 (signed
  pointer scan); 6cff90 (helicopter heading loop previously failed to progress).
- Full match: 9591/14401, +9/-0 against global-ownership/batch03 (9582).
  Final per-file checks retain that set after fight/camera refinements.
  Relocs: 38587 verified, 0 mismatch, 1856 unknown. Declcheck: 0 dangerous.
  Abicheck: 0 FATAL, 746 warnings. Sizecheck: 0 TOO SMALL/member/new.
  Four behavioral units: 270 annotations; six changed functions, two MATCH gains,
  no MATCH losses; 643b70 unextractable before and after.
- Evidence, scripts, before objects/source, variants and check logs:
  build/behavior-matching-2026-12-10/. Durable explanation:
  docs/bringup/fight-driveby-matching-2026-12-10.md. Earlier near-match snapshots:
  build/function-matching-2026-12-09/. Preserve all prior dirty changes.
- Next: continue 6b4150 from final_round.cpp, using stack/operand differences
  (shape 3 missing / 1 extra). C2 works with
  UV_PROJECT_ENVIRONMENT="$PWD/build/c2scope-venv" VS8_PREFIX="$PWD/prefix".
  Avoid concurrent ./match calls for one unit. For gameplay, the next boundary
  to audit is passenger CWeapon::Fire / FireInstantHit and its impact path;
  the isolated process test mocks that boundary. Actual in-game reproduction
  remains needed before claiming the reported drive-by symptom resolved.

## 2026-12-09 Global ownership batches 02 and 03

- Moved another 117 external global definitions using same-owner consensus
  brackets from globalowners.py. Batch02: 14 globals across 12 files, with no
  overlap in either owner's primary-code interval. Batch03: 103 zero-initialized
  primitive scalars/arrays across 54 files; at most 3 destination and 10 source
  code-interval overlaps. These overlap thresholds select trials and do not
  prove historical ownership. Dynamic initializer expressions were deferred.
- Every move remains INFERRED_ORDER, conditional on the unit map and existing
  surrounding owners. Permanent per-address source/destination, bracket addresses,
  original definition and final destination hash are recorded in
  docs/bringup/global-ownership-2026-12-09.tsv. The final ordering analysis has
  442 remaining proposals in build/global-ownership/after-batch03/.
- COFF verifies all 117 symbols have exactly one external definition in their
  selected owner across the affected objects. Batch02: 446 extracted functions,
  no byte changes, no lost matches. Batch03: 2,498 extracted functions, zero
  lost matches; only Weather::UpdateWeather changes two opcode bytes
  (mov di,[gOldWeather] becomes movzx edi,word ptr [gOldWeather]). Size stays
  3,920 bytes and equal-byte count stays 1,153; no new raw match. Four annotated
  functions were unextractable on both sides. Source snapshots, before/after
  objects, verification JSON and full-check logs are under
  build/global-ownership/batch02/ and batch03/.
- Combined full match is 9,582/14,401 with exactly the same MATCH address set
  (zero gains/losses). Relocs: 38,477 verified, zero mismatch, 1,851 unknown.
  Declcheck: zero dangerous. No game run or commits.

## 2026-12-09 Bulk global-owner ordering analysis

- `python3 -I tools/globalowners.py` analyzes current global definitions in
  `.data` and `.bss` separately. It excludes initializer/atexit function addresses
  from source code intervals. Dynamic programming finds every maximum-retention
  ordering solution, reports shared anchors and ambiguity, and proposes owners
  only for conflicts bracketed by the same owner in every optimal solution.
  These are conditional minimum-change hypotheses, not independent historical
  ownership proofs. Each current definition supplies one equal-weight vote.
- Initial scan: 4,070 definitions analyzed, 474 excluded, 566 proposals. Seven
  definitions moved from FileLoader.cpp to Streaming.cpp using Streaming-owned
  consensus brackets: 0x95c4c8, 0x95c4cf, 0x95c784, 0x95c788, 0x95c790,
  0x95c88c, 0x9dd094. External linkage, types and zero initialization preserved.
  This repairs inferred object ownership; final offsets within each object's
  data contribution remain a separate task.
- COFF verifies Streaming defines all seven and FileLoader imports them.
  Before/after private objects: 200 extractable functions unchanged, 119 prior
  raw matches preserved. 0x408600 was unextractable on both sides. Relocs:
  38,477 verified, zero mismatch, 1,851 unknown. Declcheck: zero dangerous.
  Full match: 9,582/14,401, unchanged.
  Two algorithm tests pass, including exhaustive comparison to all solutions
  for small sequences with overlapping code intervals and tied repairs.
- Frozen pre-move reports: build/global-ownership/bulk/. Post-move reports:
  build/global-ownership/bulk-after/ (559 proposals). Before-source snapshots,
  objects, verification JSON and full-check logs: build/global-ownership/bulk-trial/.

## 2026-12-09 Global ownership trial

- Moved definitions of `0x9141a4` (float 1.0) from Cutscene.cpp and
  `0x9141a8` (int 12) from CarRoadLinks.cpp into CarCtrl.cpp. External
  linkage is preserved. Ownership is inferred from bracketing CarCtrl data
  `0x91419c` and `0x9141ac`, conditional on those existing owners being correct.
  This establishes a provisional owner, not final ordering of all data within
  the object. COFF confirms both definitions are emitted in CarCtrl.
- Private before/after compiles: all 118 extractable functions in the three
  affected units have identical masked instruction bytes. Relocs: 38,477
  verified, zero mismatch. Declcheck: zero dangerous. Evidence and full match
  log in `build/global-ownership/trial01/`.
- Inventory in `build/global-ownership/`: 4,069 definitions, 179 adjacent
  owner-order reversals. These are candidates, not proven wrong owners.
  The first scan includes initializer/atexit function addresses in unit ranges,
  which can hide reversals; filter to primary game code in a subsequent scan.

## 2026-12-09 Call-operation tooling repair

- Run `python3 -I tools/callops.py`; usage and evidence scopes are in
  `docs/call-operations.md`. Both `/Ob0` invocation objects and normal proof
  objects now use isolated, content-keyed caches. Compiler DLLs/SDK headers,
  included `.inc` data, source and flags are covered; changing inputs or analyzer
  code during a run prevents publication of a new report.
- Generic improvements: bounded cross-unit helper expansion; archive-symbol
  identity with code/data relocation validation (unverified byte-only library
  aliases are rejected); CFG-derived nullable-pointer accessor recognition,
  checked against the actual source callee; numeric lowering recognition with
  saved-control-word provenance, overlap/alias guards and matching widths;
  bounded math-wrapper expansion with explicit multiplicity questions.
- Unknown source coverage and indirect dispatch remain uncertainty, rather
  than being called a missing/extra invocation. `worklist.tsv` contains the
  unreviewed action queue; `count-questions.tsv` holds static-count questions;
  `comparisons.tsv` retains every automatic result and separate review evidence.
- Of the 331 reviewed equivalent cases: **81 now have automatic operation
  evidence, 247 use dependency-checked human evidence, 3 are absent from the
  current raw input**. Human evidence never changes automatic classifications;
  an enabled/disabled full-run comparison verified identical automatic counts.
  The context is deliberately conservative: any source/header/toolchain/EXE
  change invalidates the review cache. It never refreshes itself.
- Current default report: 2,161 raw rows / 850 callers; no unreviewed unmatched
  caller/target pairs, **124 unresolved candidates** remain in 111 callers.
  Count/path questions remain separate. This does not establish global zero;
  `exact_semantic_total` stays unknown.
- Verification: **139 tests pass**. Recompiled saved pre-fix source snapshots
  for the nine independently confirmed omissions: all nine still produce
  the then-current partial-path omission classification with original call-site witnesses. Logs/replay script:
  `build/call-tool-fix/`. All 437 audit source hashes remain unchanged; this
  tooling pass made no game-source changes.

## 2026-12-09 Semantic call-operation swarm audit

- Audited the **437 candidate caller/target pairs** (251 original-side + 186
  source-side), using 11 `gpt-6-luna` workers with root integration and additional
  independent reviews. These were candidates, not 437 proven behavioral bugs.
- Final reviewed split: **106 corrected findings, 331 equivalent cases, zero
  unresolved findings within this batch**. Equivalent cases are false positives,
  never source fixes. No calls were forced merely to change compiler shape;
  unnecessary constructor/temporary edits were reverted.
- Persistent per-pair reasons, original-site evidence and current source hashes:
  `docs/bringup/call-operation-audit-2026-12-09.tsv`. Scope is the vanilla Steam
  executable. This review does not prove whole-program equivalence or settle the
  separate 1,478 target-present/static-count cases.
- Behavior repairs span 23 callers in 19 units: on-foot and swim task transitions,
  player targeting/vehicle reactions, police pursuit/events/autopilot, armed task
  movement/LOS/speech, kill/fall/climb tasks, monster/bike/train physics, collision,
  path lengths, water particles and sparks. The final conversion audit also fixed
  water-grid scale/rounding and aircraft damage's extra float-to-int conversion.
- Final full `./match`: **9,582/14,401**, unchanged. Scoped before/after objects:
  19 changed units, 446 prior raw-byte matches preserved, zero losses (this count
  includes some PREFIX cases; it is not the official MATCH count).
- Checks: 59 callops tests pass; relocs **38,477 verified, zero mismatch**
  (1,851 unknown); declcheck **zero dangerous**; abicheck **zero FATAL**
  (747 warnings); vtcheck zero fatal, sizecheck zero too-small/member/new,
  aliascheck zero WRITE. No game run and no commits.
- `build/call-swarm/` contains baseline objects, per-worker ledgers, integration
  checks and logs. `build/callops-after-swarm/` is the refreshed automatic report;
  it still emits **147 + 183 = 330 unmatched candidates**, including equivalents
  requiring review. Its exact semantic total remains unknown; this automatic
  count is not the number of remaining bugs. All normal proof objects are fresh.

## 2026-12-09 Compiler-backed inline-aware call-operation tool

- New entry point: `python3 -I tools/callops.py`. Uses an isolated, content-keyed
  `/Ob0` diagnostic build to retain source invocations, reachable x86 CFGs of
  the original, transparent helper expansion in both directions, and bounded
  Z3 integer-effect proofs against fresh normal-build objects. No source or
  normal-build object is modified. LLVM C disassembly and existing Z3 are used;
  GNU objdump fallback. All 250 diagnostic units build, zero failures.
- Components: tools/callops_cfg.py (guarded/byte-mapped switch tables, explicit
  unresolved dispatch, real return/tail boundaries); callops_objects.py (COFF
  relocations, /Ob0 cache, helper chains, stops at noreturn markers, adaptive
  addressed-helper expansion); callops_equiv.py (integer returns, reads/writes,
  saved registers, ABI cleanup, composed calls/tailcalls, fail-closed on
  unsupported branches/x87/SSE); callops.py integrates reports/worklist.
- Full cached run: 858 callers / 2,264 old raw rows in 18 seconds. Original
  direct-call CFGs complete for 857 callers; 0x60fd00 has a Ghidra false split
  at 0x610065 and stays explicitly incomplete. Source named-call inventory
  complete for 513 callers; unresolved virtual/indirect calls are exposed.
- Evidence categories: 416 static site counts align, 1,062 targets present on
  both sides but static counts differ, 251 unmatched original-side operations,
  186 unmatched source-side operations, 157 synthetic helpers expanded, 46 raw
  measurement errors, 10 whole-caller effect proofs, 10 void operations proved
  empty in BOTH implementations, 87 unresolved symbols, 39 other unresolved
  rows. Thus 1,478 target memberships agree; this does NOT settle branch/path
  counts, argument correctness or whole-function behavior. Unmatched operations
  are candidates, not confirmed bugs. Exact semantic total still unknown.
- The nine independently verified omissions all acquire automatic marked-path
  witnesses; all 33 reviewed rows are checked as a regression oracle, with zero
  contradictions. The manual ledger does not drive automatic classification.
  There are 32 caller-target marked-path witnesses in total; these assume the
  then-current source-authored partial-path marker address contract and are NOT 32 new confirmed
  global omissions (a target may also occur on implemented paths).
- Reports: build/callops/summary.json, comparisons.tsv (per-row evidence),
  callers.json (original/source inventories and helper chains), worklist.tsv
  (caller priorities), marked-omissions.json, run.log and tests.log. Effect
  proofs refuse stale normal objects; current run has none unavailable.
- Validation: 59 regression tests pass, including original boundary/table
  artifacts, real wrapper/dead-source probes, wrong field/value/width/ABI
  counterexamples, private stack assumptions, callee composition, source
  no-op validation and stale-object rejection. py_compile and diff check pass.
  Game source remains unchanged apart from the preceding two comment fixes.

## 2026-12-09 Call-operation audit: exclude inlining from the objective

- Owner clarified that emitted CALL/inlining differences in either direction are
  not findings. Count actual missing/added operations; do not treat calldiff's
  raw rows, source-reference presence, or unreviewed candidates as semantic bugs.
- Fresh raw tools/calldiff.py: COUNT 1112, MISSING 648, EXTRA 260, UNRESOLVED
  244; 2,264 rows in 858 callers. Two internal block comments at 0x64dc42 and
  0x64dd05 were falsely parsed as function starts, truncating 0x64da60. Rewording
  them removes 21 measurement artifacts; no code change. All non-debug COFF
  sections and symbols are identical. Trial EventHandler wrapper expansions
  were restored: they only improved the now-excluded emitted-call metric.
- New tools/semantic_calldiff.py inventories resolved source references with
  libclang, follows unaddressed static local helpers, flags non-executable
  original targets, and accepts an explicit manual evidence ledger. Reproduce:
  `python3 -I tools/semantic_calldiff.py --reviewed build/semantic-calls/reviewed.json`.
  All 154 affected source units parse. Source references are NOT automatic
  semantic exclusions: labels can re-enter code; references after a terminal
  partial-path stop can be dead. Final inventory: 278 source-reference rows,
  2 lexically unreachable references, 15 non-code targets, 1,969 other rows.
- Bounded evidence review: 9 CONFIRMED_MISSING caller-target pairs in 3 callers,
  0 CONFIRMED_EXTRA (none established, not proof of absence), 21 equivalent
  operations excluded, 18 measurement errors, 2,216 UNREVIEWED. Exact global
  semantic count remains UNKNOWN; nine is only a verified lower bound.
- Confirmed omissions: CFx::AddWater particle emission; armed kill-ped
  ControlSubTask speech, duck/gun movement, firing-line query and task transition;
  CPed::SwitchTarget candidate scoring and two event dispatches. All occur in
  explicitly unwritten paths. Original sites/source evidence, reviewed ledger,
  per-row verdicts and JSON summaries: build/semantic-calls/. No game run.
- Whole-tree match before the two comment corrections: 9,582/14,403 (includes
  two bogus internal annotations). Full relocation audit after correction:
  9,582 matched functions, 38,477 verified, zero mismatch, 1,851 unknown.
  Tool py_compile and git diff --check pass. No behavioural source changes.

## 2026-12-09 clang-tidy expression cleanup

- Removed 2,701 redundant casts across 221 files. Retained 138 casts in
  functions where removal regressed matching, chiefly x87 float expressions.
  Affected-unit verification preserved all 6,014 previous matches.
- Applied 2,966 readability-redundant-parentheses fixes across 244 files.
  Follow-up lint: zero findings/errors; 9,997 functions checked in affected
  units, all 6,106 previous matches preserved. No full match/check run.
- Reports and pre-cleanup snapshots: build/redundant-casts/ and
  build/redundant-parentheses/.

## 2026-12-09 CEmergencyPed unit complete

- ProcessControl 0x5fa3c0 now MATCHes all 120 bytes. Entity's inline bool
  GetWasPostponed accessor supplies the original dword-load/shift/test; direct
  bitfield/mask conditions selected a shorter byte test. Added CPed's inline
  GetActiveWeapon accessor and use it separately before each Update call.
- A single bound CWeapon reference does not match: it retains one pointer in
  edi, while the original reloads the slot after the first Update. The final
  redundant medic/fireman guard uses switch to retain the original sub/dec
  branch form; an equivalent && expression emits separate cmp instructions.
- All three unit functions now MATCH (ctor 95, deleting dtor 39, control 120
  bytes), and all 17 relocations verify. units.txt marks the unit done. Only
  targeted one-function variants/unit verification were run; no full gate.
  Trial sources, results and relocation report: build/emergency-process-trial/.

## 2026-12-09 CPed subclass/storage split completed

- CPed ends at field_798, sizeof 0x79c. CPlayerPed owns its mouse target/expiry
  (0x79c/0x7a0), sizeof 0x7a4. CCopPed owns pursuit flags, type/model, partner,
  criminal references and driver role, sizeof 0x7c4. Civilian/emergency remain
  0x79c. Cop ctor now clears the actual two flag bytes, as the original does.
- Moved four mouse-target/player methods to CPlayerPed and two cop accessors
  to CCopPed; corrected callers/downcasts under their existing type contracts.
- ObjectPoolStorage separates public CPed from pointer-aligned raw cop-sized
  storage. GamePool allocates storage-sized slots. Index/ref/New/Delete and raw
  scan conversions retain stride 0x7c4; local WeaponProjectiles array indexing
  also uses the storage type. Existing pool template names/API stay intact.
- 56 affected units compile, 2,801 functions checked; all 1,591 prior MATCHes
  survive. Scoped calldiff adds no findings (two old unresolved/missing vector
  mapping entries clear on refresh). Mixed-type pool allocation/handle tests
  pass ASan/UBSan. i686 and x86_64 layout/fit/alignment probes pass; x64 storage
  follows sizeof(CCopPed)=0x9c0, not a hardcoded x86 stride. No full match gate.
- tools/layout64.py understands the ped pool's separate storage type. Reports,
  baseline objects, layout and sanitizer harness: build/ped-layout-split/.

## 2026-12-09 CPed field investigation and rename pass (uncommitted)

- Compared every CPed field_* member with ../gta-reversed at commit
  7beed6d04dc4a113dcce06e096c1d432882896de, local uses, and focused original
  Steam disassembly. Renamed 47 members through tools/fieldrename.py's typed
  libclang engine: 41 placeholders plus four flag bits, m_member50c -> m_pedIK,
  and the misleading m_shockValue -> m_nMoneyCount. 1,072 typed edits in 110 cpp
  files plus Ped.h. field_* member count falls 53 -> 12.
- Names cover animation displacement components, gunflash alpha/progression,
  skill/style/attack masks, look/fire/weapon fields and timers. Behaviour-inferred
  names include bleeding frames (+72f), ceiling-hit Z (+588), heading-change
  blend (+564), last-damage time (+768), attachment pitch range (+780) and saved
  attachment ammo (+784). Header comments distinguish inferred names.
- Every existing type, width, scalar/vector representation and offset is kept.
  110 affected units compile, 5,246 annotated functions; all 3,083 prior MATCHes
  survive. All 110 objects have identical code AND data plus relocation targets;
  all 116 recorded fields/union members/bitfields have identical 32-bit layout.
  No full match/check script or game run. Current calldiff totals unchanged.
- Key structural discovery: Steam civilian allocations request 0x79c (0x63021b),
  cops 0x7c4 (0x6302ce). CPed base ends at 0x79c; ours wrongly includes subclass
  storage to the pool stride 0x7c4. PlayerPed mouse target overlaps cop pursuit
  flag bytes at +79c. Tail is deliberately not globally renamed or structurally
  changed in this pass; header now identifies it as a compatibility overlay.
- Six genuine base unknowns remain: 460,464,468,52c,594,798. Reference's
  m_roadRageWith at460 is not supported: Steam writes one byte; its upstream
  non-init use is actually a vehicle driver through a mistyped receiver. Our
  apparent464/594 uses are likewise vehicle passenger/subtype accesses.
  Reference's AntiSpazTimer52c lacks behavioural corroboration (init only).
- Type issues recorded for later:500 char* vs bool* goggles state;764 CPed* vs
  arbitrary CEntity* damager;78c void* vs CEntryExit*; unsigned money representation
  differs from reference and is retained because local uses read it unsigned.
- Evidence and complete mapping: build/ped-field-audit/fields.tsv,
  low-fields.json, high-fields.json, steam-ped-boundary.json, provenance.json,
  summary.json. Before snapshots, typed edit manifest, layout and full object
  identity reports/scripts are in the same directory. Separate unrelated
  concurrent BikeControl cast/include cleanup was preserved; its generated code
  is also unchanged. REA native provider unavailable; binary evidence came from
  the repository's original-exe tools, not REA analysis.

## 2026-12-09 Task header trials: two new exact matches

- Moved WaitUntilLeaderAreaCodesMatch ctor/dtor (0x611e80 / 0x611eb0),
  LeaveAnyCar dtor (0x4223b0), and GoToPointAiming dtor (0x692060) into their
  shared task headers. Unit annotations retain explicit mangled targets.
- New MATCHes: task allocator factory 0x615490 (266 bytes) and
  GoToPointShooting deleting destructor 0x697be0 (108 bytes). All four moved
  standalone bodies still MATCH (36 / 11 / 11 / 89 bytes respectively).
- Combined 18-unit verification: 1,082 functions, 628 MATCHes; all 626 prior
  MATCHes survive. Targeted relocation checks: 44 OK, zero unknown/mismatch.
  No full match/check scripts. Source-move diffs preserve destructor behavior.
- Scoped calldiff 232 -> 223: four EXTRA and five MISSING removed, none added,
  no changed existing counts. Base calls remain out of line and now align.
  Global report refreshed by replacing those 18 units: COUNT 1116, MISSING 648,
  EXTRA 277, UNRESOLVED 244; total 2285 (was 2294).
- Task-family audit initially found 23 ctor targets / 39 EXTRA and five dtor
  targets / six EXTRA. That is not a blanket header prescription: GoTo and
  LeaveBoat ctors already have header bodies but still generate extras. Base
  CTaskSimple / CTaskComplex ctors have 123 / 176 observed matched callers
  requiring direct calls; CTaskSimple dtor has 165. Avoid indiscriminate moves.
- Evidence supports header visibility for the tested leaf members; it does not
  prove most original task constructors/destructors were header-defined.
  Full audit: build/task-header-audit/. Trial baselines, reports and scripts:
  build/task-header-trials/.

## 2026-12-09 PlayerInfo block restoration and calldiff marker correction

- Internal comment // 0x5637ff in EnterExitButton_562 was accidentally parsed as
  a function annotation. _starts() then truncated the original 0x5626e0 at that
  block and counted subsequent internal jumps as external callees. Corrected
  the comment to an internal-block description. This changes no machine code:
  the unit's reported findings fall 55 -> 34 (measurement correction, NOT 21
  source-code wins). All 25 initially reported EXTRA targets were false.
- Restored the unaddressed EnterExitButton_562 helper's body to its original
  internal position in CPlayerInfo::Process. All 19 helper early returns map
  to enterExitDone, original rejoin 0x563a17; scoped ped argument stays local.
  Removed its unused declaration. Source-move check confirms body preserved
  apart from the explicit getter change and mapped exits.
- Full caller structure now retains calls to Func_5608f0 / GivePlayerParachute /
  Func_5622f0 without a unit split or noinline. Do not infer boundaries solely
  from missing calls before restoring the complete caller shape.
- Existing PLACEABLE_POS macro replaces the unwanted player getter in this
  block and two vehicle getters in Func_5622f0. Original helper calls getter
  six times on the ped; vehicle accesses inline. Its count now agrees.
- Real code improvement: corrected calldiff 34 -> 9 (25 net). Remaining nine
  are COUNT findings in 0x5626e0; no EXTRA/MISSING/UNRESOLVED in this unit.
  Focused compile checks 26 real annotated functions, all 14 prior MATCHes
  survive; only 0x5622f0 and 0x5626e0 change code. No full match/check scripts.
- Updated global report by replacing this unit: COUNT 1116, MISSING 653,
  EXTRA 281, UNRESOLVED 244; total 2294 (was 2340). Reduction comprises
  21 measurement corrections plus 25 real code fixes. Report snapshots,
  intermediate stages and source-move check: build/playerinfo-callee-trial/.

## 2026-12-09 Interior furniture boundary: 54 calldiff findings removed

- Moved Interior_c::Func_5a82c0 (0x5a82c0-0x5a8890) unchanged into
  src/Interior/InteriorFurniture.cpp (name inferred). The original retains calls
  from 0x5a8890, 0x5a8aa0, 0x5a9920; co-location had inlined the helper and
  exposed all its constructor/matrix/list/world calls in those callers.
- Two affected units compile, 29 functions checked, all 5 prior MATCHes survive.
  Only the three expected callers change code. Callee raw object bytes AND all
  52 relocation offsets/types/symbols are identical before/after.
- Scoped calldiff 61 -> 7: removed 46 EXTRA, 5 COUNT, 3 MISSING; no additions
  or worsening existing counts. Wall/corner placement now have zero calldiff
  findings. These callers still do not byte-match; this fixes call structure.
- Updated global report by replacing these two units in the prior report:
  COUNT 1114, MISSING 675, EXTRA 306, UNRESOLVED 245; total 2340 (was 2394).
  No full match/check scripts. Remaining Interior findings concern unrelated
  draft functions and one conversion-count difference in FurnishBedroom.
- units.txt records the inferred boundary. Baselines, reports and callee identity
  check: build/interior-boundary-trial/. No behavioural source changes.

## 2026-12-09 First constructor header batch (uncommitted)

- Moved CPatrolRoute::PointInfo(), CAcquaintance(), CEventLowAngerAtPlayer(),
  and CEventHighAngerAtPlayer() to their shared headers. Original unit annotations
  retain explicit mangled targets; removed cpp definitions.
- PointInfo removes 2 EXTRA findings; Acquaintance removes 1. Anger events remove
  2 EXTRA and restore EditableResponse base-constructor calls in 0x61cbc0 from
  6 to the original's 9, clearing 1 COUNT. No new findings/count regressions.
- Combined 7-unit check: all compile, 512 functions checked. All 333 previously
  matching functions other than PointInfo's standalone body remain MATCH.
  PointInfo's own 10-byte body is no longer emitted (owner accepts this);
  Acquaintance's 19-byte and both anger constructors' 18-byte bodies still MATCH.
  Targeted constructor relocation checks: 4 OK. No full match/check scripts.
- Updated build/calldiff.tsv by replacing exactly the seven checked units in the
  last full report: COUNT 1119, MISSING 678, EXTRA 352, UNRESOLVED 245;
  total 2394 (down 6 from 2400). This is a scoped refresh, not a new global run.
- Remaining first-audit candidates: LeaderQuitEnteringCarAsDriver (3 EXTRA),
  WaitUntilLeaderAreaCodesMatch (1), TaskAllocatorKillThreatsBasicRandomGroup
  (1), LeaveBoat (1), CarSetPedSlowDraggedOut (1). Preserve base calls and watch
  header dependencies, especially vehicle reference registration in the last.
- Baselines, per-trial and final match/call reports, scoped report runner, and
  global merged report: build/constructor-header-trials/.

## 2026-12-09 Constructor EXTRA audit (read-only)

- 35 mapped real constructor targets account for 60 EXTRA findings (67 extra
  call instructions) out of the current 357 global EXTRA findings. Cached latest
  match/relocs objects plus current calldiff; no new compiles or source edits.
- Nine constructors / 12 EXTRA findings have no observed required direct calls
  in the annotated code: CEventLeaderQuitEnteringCarAsDriver (3),
  CPatrolRoute::PointInfo default (2), and one each for LowAngerAtPlayer,
  HighAngerAtPlayer, CAcquaintance, WaitUntilLeaderAreaCodesMatch,
  TaskAllocatorKillThreatsBasicRandomGroup, LeaveBoat, CarSetPedSlowDraggedOut.
  These are trial candidates, not verified net wins. Preserve base calls:
  LeaderQuit requires CEvent 0x4b3720; anger events keep EditableResponse.
- Task base headers are mixed cases: CTaskSimple has 6 EXTRA findings but 123
  observed MATCHed callers require direct calls; CTaskComplex has 3 EXTRA but
  176 such callers. EditableResponse similarly has 13 matched direct callers.
- CBuilding and CMatrix(RwMatrix*,bool) each have 3 EXTRA findings, all from
  0x5a8890/0x5a8aa0/0x5a9920. Our compiler inlines Func_5a82c0 whereas the
  original calls it. These six findings are boundary symptoms, not evidence
  for moving those constructors to headers.
- Full machine-readable ranked report and evidence: build/constructor-extra-audit/
  summary.tsv, constructors.json, evidence.log, scripts. Caller counts are
  observed annotated-code direct-call counts, not a whole-binary xref census.

## 2026-12-09 Callee-difference marathon: refreshed global scoreboard

- Fresh tools/calldiff.py report after vector/matrix work: COUNT 1120,
  MISSING 678, EXTRA 357, UNRESOLVED 245; 2,400 findings in 864 callers.
  Initial: COUNT 1120, MISSING 643, EXTRA 394, UNRESOLVED 245;
  2,402 findings in 873 callers. Net improvement only TWO findings: 59 old
  (caller,kind,target) entries removed and 57 new entries appeared.
- Selected CVector/matrix target family: 115 -> 104 findings. EXTRA 45 -> 3,
  COUNT 46 -> 41, MISSING 24 -> 60. Header moves removed unwanted calls but
  also inlined many calls the original retained. Missing CALL findings are
  distinct from accepted absent emitted standalone bodies.
- Operator minus: 15 -> 1 (remaining MISSING), plus 10 -> 1, float*vector
  8 -> 1; vector*float 1 -> 0; *= 1 -> 0. MagnitudeSqr 10 -> 17,
  Magnitude 17 -> 20, DotProduct 13 -> 14, division 1 -> 6.
- Next useful focus is missing required vector calls (especially magnitudes,
  DotProduct, division), rather than moving more functions to headers blindly.
  Largest other game target families include CTask::operator new (58),
  CPlaceable::GetPosition (32), CMatrix destructor (29).
- 661 units, zero compile failures: 575 compiled, 86 valid objects reused;
  parallel warmup followed by calldiff. No full match/check scripts.
  build/calldiff.tsv is current; frozen before/current reports, comparison JSON,
  target list, log and reproducible runner: build/calldiff-progress/.

## 2026-12-09 Matrix/vector ABI consolidation (uncommitted)

- Tested direct value-return bodies for Multiply3x3_MV (0x5b3260, 84 bytes),
  Multiply3x3_VM (0x5b32c0, 84 bytes), and MultiplyMatrixWithVector
  (0x5b3320, 93 bytes): all three independently MATCH. This proves ABI/codegen
  compatibility, not the original source declarations or two original overloads.
- Migrating every explicit-buffer call to a value assignment lost 15 MATCHes.
  They belong to the MV / translated helpers, not VM. Several forward an output
  buffer directly; their own reconstructed interfaces need investigation before
  replacing that API. Rolled back that trial.
- Kept VM as one const-reference/value-return function and migrated its 23 calls.
  MV and translated helpers retain their explicit-buffer definitions. Their value
  convenience adapters now live inline in Matrix.h; removed the duplicate
  out-of-line wrapper bodies and unsupported original-declaration claim.
- Focused verification: 87 units compile, 4,721 functions checked, all 2,887
  baseline MATCHes preserved, no gains/losses. All three helper bodies MATCH;
  22 matched helper-call relocations OK. Native arithmetic/adapter checks pass
  ASan/UBSan. No full-tree gate. Reports and pre-task backups:
  build/matrix-vector-api/ (before, after = rejected all-value trial, final).

## 2026-12-09 Vector.h API cleanup (uncommitted)

- One const API for Magnitude/Magnitude2D/MagnitudeSqr; removed MagnitudeSqrInline
  and DotProductInline and migrated callers. Cross_OG / Func_60d090 are now the
  behaviour-named Cross / Scale. Sum, Difference, Cross and Scale take read-only
  references. Their original unit annotations use the new mangled signatures.
- CrossProductTo is the explicit-destination function at 0x5b3220. CrossProduct
  returns a value through one inline convenience wrapper; removed CrossProductV
  and the duplicate out-of-line value wrapper. Updated typed call sites, including
  Glass's macro. vecTURBAR is no longer declared by the vector header (only
  Automobile.cpp owns/uses it). Header order is now by operation, not address.
- All 124 affected units compile; all 3,420 prior MATCHes in 5,864 checked
  functions survive, zero new MATCHes. Changed-API relocation checks: 12 OK,
  zero mismatches. Native const/reference/output-form API harness passes ASan/
  UBSan. No full-tree gate or game run. Reports: build/vector-cleanup/.

## 2026-12-09 CVector header trials (uncommitted)

- CVector arithmetic, Sum/Difference, ctor views, setters, scaling, Cross_OG,
  magnitudes and NormaliseAndMag are now header-defined. FromMultiply3x3's inline
  definition is in Matrix.h after CMatrix is complete. Only Normalise and
  FromMultiply remain member bodies in src/: their trials regressed matched
  callers (0x7597b0 / 0x5f4440 and 0x605c10), recovered on restoring them.
- Owner accepts missing emitted bodies, but preserve previously matching callers.
  No new full MATCH was gained. Call findings are mixed; do not describe the
  header moves as uniform matching improvements. Focused snapshots and logs:
  build/vector-header-audit/ (no full-match gate run, per owner's speed constraint).
- The three identical-looking setter APIs became one behaviour-named Set.
  0x421c80 / 0x4681d0 are identical 24-byte bodies; 0x674cf0 uses extra temporaries.
  Original unit annotations retain all three addresses. Consolidation changes no
  code in those units. Sum/Difference's two-input member ABI was confirmed with
  a 37-byte exact MSVC probe; the earlier operator-copy comments were wrong.
- Real CVector() / CVector(float,float,float) now replace Set_406ea0 / Func_404370.
  Migrated 939 aggregate vector initializers and removed constructor-incompatible
  overlays in CPhysical, CAESound, CColModel and CCam. Named vector fields replace
  the old scalar-array aliases. The default ctor intentionally leaves components
  uninitialized; old explicit zero initializations (including the partial local
  array) remain explicit. Three-float ctor and setter remain separate APIs.
- Constructor migration checks: 298 affected/control-flow units compile; all
  6,886 prior MATCHes in the 11,102 checked functions survive, two gained
  (0x413fc0, 0x66a500). No full-tree gate or game run. 32-bit sizes/offsets pass;
  37 pinned vector globals and idle-camera data retain original bytes. Focused
  relocation check: 82 OK, zero mismatches/unknown. ASan/UBSan constructor harness
  passes. Matching recoveries keep component evaluation order in five callers;
  IdleCamVector uses a three-float memcpy temporary to retain 0x89a900's MATCH.
  Baseline copies, reports and scripts: build/vector-header-audit/constructors/.

## 2026-12-08 No `unit_*` file is left (lint rule `no-address-file-names`: 295 -> 0)

Every unit file got a real name: 222 `unit_<addr>.cpp` (+ headers) were renamed, merged into neighbours or split by class
(~380 files now). `./match`: 0 matched function lost, 34 non-matching ones better, 13 slightly worse (0x4bdb30 45.6 -> 33.5,
0x5a9920 21.5 -> 16.1, the rest < 1 point); relocs 0 mismatch; declcheck / vtcheck / lint exit 0. Earlier the same day:
180 function, 191 global and 178 field names from evidence (names only where code / strings / RTTI prove them).
- Boundaries are mostly UNPROVEN: each new file starts with `// Boundary: ...`. Where a split by class lost matches the
  block stays whole under a content name (see docs/binary-facts.md "Splitting a unit"). Next: prove or fix boundaries
  with link-order evidence (tools/objmap.py), then rename content names to the original's.
- gta-reversed's ADDRESSES do not fit this exe (docs/binary-facts.md); `tools/grmap.py` is a naming hint only.
- `Func_*` / `g_<addr>` / `field_*` names remain (lint counters in tools/lint-baseline.txt).
- Merge `origin/main` (commit 9b04d62b: save/load stack fixes) when committing: its `unit_5ead60.cpp` hunk is applied by hand
  in `src/save/SaveGame.cpp`; the file conflict resolves as deleted.

## 2026-12-07 Globals: our source defines its data (commits `47afdaaf`..`d02a09cc`)

The exe build lifted `.rdata` / `.data` / `.bss` from the original; the source only had `extern` lines.
Lint counters (`python3 -I tools/lint.py --rule <name>`): `global-defined` 5700 -> 259, `no-address-global-names`
3935 -> 2764, new `global-overlap` 444. `./match`: 9226/14212, no match lost. **`./next` was NOT run with these
definitions**: run it before more data work (a definition is pinned to its original address, see
`docs/exe-build.md`; a wrong size or type shows there first).

`tools/globals.py` (all steps report by default, `--apply` writes):
- `literals [--strings]`: `.rdata` float / double / text constants become literals in the code.
- `sizes`: `extern T g[];` gets its count where the original's relocations show the end of the array.
- `defs [--objects]`: definition in the unit that uses the global most, initial value from the exe. Refuses storage
  that holds addresses under a non-pointer type. After a build, `revert-objects` puts class objects with a
  constructor back to `extern`.
- `peek ADDR`: what the original holds there.
- Order used: clangdb --check, `literals --strings --apply`, `sizes --apply`, `defs --objects --apply`, `./match`,
  `revert-objects`, `./match`, gate.

What is left (`global-defined` 259), marked in the source with `keep extern: <reason>` or
`kept as a named constant`:
- class objects whose class has a constructor: the original's dynamic initializer must be written;
- vtable addresses used as data: need a real constructor;
- arrays without proof of their count; storage that holds addresses under an int / float type;
- float constants kept by name in 7 matched functions (a literal changes the code);
- a definition that changes a matched function in its own unit (`gScanCode`, 0x57c580).

`global-overlap` (444): a global that lies inside another global's storage (`gCodeplrR_944165` inside
`gGangColR[12]`). Pinned to the original's addresses both work; in any other build they are two storages. Fix: one
object, the other name becomes an element / field of it.

## 2026-12-04 Collision audio cleanup (uncommitted)

- Named the surface-sound table and initializer copies; removed the overlapping
  0x91da20 table alias. Collision slot, sound, physical-velocity and entity accesses
  use shared fields. The continuing-sound callback now takes entity pointers, not
  an integer carrying one. Collision-model data, sphere, box, triangle and surface
  layouts replace the raw pointer chain in object destruction.
- Collision unit: 10/19 matching before and after; no prior MATCH lost. Existing
  nonmatches changed shape, notably 0x4e4ae0 84.8% -> 79.7% and 0x4e5250
  9.8% -> 12.3%. The 32-bit data layouts have size/offset checks. 64-bit sanitizer
  harnesses passed slot insertion/lookup/removal, scrape-speed calculations, and
  sphere/box/triangle destruction selection with stubbed sound services.
- Whole-tree match: 8941/14206, no prior MATCH lost. Focused relocations: 307
  verified, 0 mismatches, 6 unknown; focused collision ABI/vtables: 0 fatal, alias
  writes: 0. Global relocation scan retains 18 prior mismatches. Initial global
  declaration/vtable scans encountered a transient compile failure in concurrent
  src/unit_5a74b0.cpp work; retries and remaining global scans were started.
  Logs, original source and harnesses: build/collision-cleanup/ and /tmp/collision-*.

## 2026-12-04 Audio pointer storage (uncommitted)

- User-track entry vectors and their allocator/copy helpers now carry typed pointers and
  allocate by pointer width. The on-disk entry keeps its 12-byte layout on 64-bit hosts.
  Ped audio's saved ped and the MP3 bank-slot buffer result are pointer-typed as well.
- User-track unit retains all 41 prior matches; the already nonmatching directory scan
  changes from 63.5% / 798 bytes to 61.2% / 810 bytes because typed entry locals replace
  pointer-to-pointer aliasing. Focused 64-bit vector and scan-thread harnesses pass;
  the latter stubs directory scanning. The original zero-length memmove with null source
  in Reserve triggers UBSan; it is retained because guarding it loses a MATCH.
- Whole-tree match: 8935/14206, no prior MATCH lost. Relocs: 18 existing mismatches;
  no mismatch in the changed matching vector helpers or the ped/bank accessors. Existing
  user-track loader allocator and scan-thread unwind-handler findings remain. Focused
  ABI: 0 fatal / 1 existing ped callback frame warning; focused alias: 0 WRITE.
  Global declcheck stopped on missing DraftCall declarations in concurrent camera work
  (src/unit_516ff4.cpp). Further global audits were started in /tmp/audio-storage-final-*.
- Harnesses, focused audit logs and before snapshots: build/track-pointer-cleanup/.

## 2026-12-04 Reviewer Audio operand fixes

- Corrected ped audio field_90 initialization/downward floor to g_91e7e8;
  removed the duplicate local multi-declarator extern (shared declarations exist).
- Script fades explicitly widen 0.1f / 0.001f to double; binary values at
  0x8a1d10 and 0x8a1fe8 confirm the rounding. Train brake input is intentionally
  uninitialized for nonzero vehicle status, preserving the original bug.
- Removed unused Func_4ff62c body/annotation: 0x4ff626 jumps into that block,
  sharing GetUserTrackDecoder's EBP frame. GetUserTrackDecoder remains MATCH.
- Executable rebuild passed. Logs:
  `build/audio-ownership-review/reviewer-{build,match,relocs,declcheck}.log`.
- Final rerun logs use `reviewer-*-final.log` after concurrent workspace updates
  overwrote the first source edits. Requested corrections were reapplied and
  verified in source and compiled operands. Snapshot: 8905/14205 matches,
  GetUserTrackDecoder still MATCH, five unrelated declaration findings, 15
  unrelated relocation operand mismatches. Concurrent edits changed matches at
  0x4f60e0, 0x4ff470 and 0x4ffa40; those bodies were not edited for this review.

## 2026-12-04 Bike input handling-pointer crash

- Replaced the remaining scaled `CBike*` offset accesses in ProcessControlInputs
  (0x6ecef0) and ProcessAI (0x6eb3b0) with shared fields: move speed +0x44,
  handling +0x384, type/status +0x36, wheel rotations +0x750. The input crash
  was the steering read at handling +0xa0 through a wrongly addressed pointer.
  Constructor offset accesses use a char pointer and were left unchanged.
- Build passed. Standard autokeys runtime passed the crash, presenting 610
  frames by 30971 ms before a name-only missing constructor:
  `??0CTaskSimpleDie@@QAE@HHMM@Z`, called from CTaskComplexDie::CreateFirstSubTask.
  CJ/object visibility remains unverified. Logs:
  `build/audio-ownership-review/bike-input-{build,runtime,match,relocs,declcheck}.log`.
- Full match: 8906/14206, no prior matches lost (concurrent Audio work changes
  totals). Declaration audit retains five findings. Relocations report 13 Audio
  operand mismatches in the concurrent tree; none concern the two bike functions.

## 2026-12-04 Bike suspension frame crash

- Fixed `CBike::SetupSuspensionLines` (0x6e7210): `BIKE_AT` added byte offsets
  to a `CBike*`, scaling every offset by sizeof(CBike). Replaced all uses with
  the shared fields: handling +0x384, wheel nodes +0x5b0/+0x5b4, original heights
  +0x768, spring/line lengths +0x770/+0x780, suspension heights +0x760.
- Build passed. Standard autokeys runtime passed construction/suspension and
  rendered 105 frames before a separate null read in `CBike::ProcessControlInputs`
  at original 0x6ed3fd, called by CBmx::ProcessAI. Logs are
  `build/audio-ownership-review/bike-{build,runtime,match,relocs,declcheck}.log`.
- User observed CJ and several objects absent in the rendered frames. Frame
  presentation is progress only; scene correctness remains unverified.
- Full match: 8802/14204, no previous matches lost. Declaration audit retains
  five findings; relocation audit reports the same two unrelated hardware
  conversion-constant mismatches. The next bike crash has the same `BIKE_AT`
  typed-pointer arithmetic pattern in `src/Entity/Vehicle/Bike.cpp`.

## 2026-12-04 Stencil-shadow null matrix crash

- Fixed `BuildShadowVolume_758` in `src/unit_7587d0.cpp`: its matrix test was an
  assignment to zero, clearing existing matrices and skipping allocation before
  `InvertMatrix`. Both original callers check +0x14 for null and allocate/update
  the matrix (0x75895f and 0x7590c5). The shared helper now tests `m_matrix == 0`.
- Executable rebuild passed. Runtime attempt with the standard autokeys stopped
  earlier in `GetBikeFramePosition` / `CBike::SetupSuspensionLines` on a null frame
  (read at 0x10), before reaching the shadow path. Runtime confirmation of the
  shadow fix is therefore blocked by that separate crash. Logs:
  `build/audio-ownership-review/crash-{build,runtime,match,relocs,declcheck}.log`.
- Full match: 8800/14204, no previously matching address lost (two hardware
  functions gained matches from concurrent changes). Declaration audit retains
  five unrelated findings. Relocations report two unrelated hardware conversion
  constant mismatches at 0x4e45a0 / 0x4e4670 (double 0.002 versus the original's
  float-rounded value); no shadow-related finding.

## 2026-12-04 Audio storage, declarations and MP3-loader reconstruction (uncommitted)

- Defined AudioEngine, AESoundManager, the radio manager/history/statistics/tables, scanner
  state/tables, vehicle configuration/state, zones, the channel-use counter, user tracks,
  engine-owned volume pointer, and additional speech/global-weapon/weather state. Large
  data includes stay inside their owner .cpp's original object, rather than new units.
  445 registered data objects compare byte-for-byte against the initial PE image; the
  verifier correctly zero-fills PE virtual tails and COFF .bss. No duplicate storage for
  sound-manager sounds, the radio's previous-stream-state word, or packed vehicle flags.
- Replaced the overlapping CStatic_449ec0 array with the real manager-owned CAESound array.
  Real compiler-generated engine/radio/manager initializers and destructors preserve all
  prior matches; InitAudioEngine at 0x89a800 gains MATCH. Replaced the two placeholder
  weapon twin-loop globals with their actual class. Corrected biased curve/horn bases
  without duplicating overlapping data. Definitions, exact extents and recovered initial
  values are documented in docs/binary-facts.md and build/audio-ownership-review/.
- Consolidated 379 data declarations at 211 addresses and 126 free-function declarations
  into shared interfaces. Audio .cpp files went from 882 extern-prefix lines to seven:
  six genuine declarations (CRT/EAX imports, two compiler vtable aliases, window state,
  HUD colours) plus an externally linked const table definition. Shared binary-data views
  whose extents/owners are not yet proved remain declarations in AEAudioData.h and the
  speech interface; this does not claim that every imported binary table is reconstructed.
  Preserved signed timer views explicitly. Removed hardware/surface/camera stand-ins in
  Audio; the weather callback uses CPlaceable's real by-value GetRight interface.
- Both MP3 loaders now use checked lookup, name, sample, bank-header, bank-slot and request
  records, named counts/storage fields, real ctors/dtors and new expressions. Removed their
  QD/QW/QB and all remaining this-offset access macros elsewhere in Audio. Mission slots
  use their named records; temporary sounds use m_Sound. The untouched SEMITONES_3 and
  other expression/helper macros are separate from raw this-offset access.
- Differential 32-bit test compares the actual old/new bank-loader bodies: full-bank load,
  each of three single-sound loads, busy channel, duplicate requests, byte data, metadata,
  getters and all 300 virtual-channel timing outputs agree. Original inclusive bounds and
  other behavior remain, including branches that are already imperfect in the binary.
- 1024 valid Audio annotations / 658 MATCH, retaining all 657 prior matches. Removed three
  false function annotations: bad_alloc's vtable and two imported CRT declarations now
  carry ordinary declaration addresses. Whole-tree match: 8798/14204; no MATCH lost.
  Fourteen formerly nonmatching bodies change masked code; their scope is in after.json.
- Audio vtables: 0 differences / 0 fatal. ABI: 0 fatal, 33 warnings. Alias scan: 0 WRITE,
  9 read views. Global declcheck retains five unrelated dangerous findings. Fresh global
  relocs retains the three existing CRT consistency conflicts (acos/__CIsin/__CIsqrt),
  with no per-function operand mismatch. Executable links successfully; no game run.
  Final data-table split and layout assertions were recompiled and rechecked separately.
- Scratch/backups, ownership registry, differential harness, compile objects, masked-code
  snapshots and audit logs: build/audio-ownership-review/. Changes are not committed;
  earlier Audio work and concurrent edits are preserved. An untracked .clangd appeared
  outside this pass and was left untouched.

## 2026-12-04 Audio legacy-header consolidation (uncommitted)

- Removed FrontEndAudio.h, PedAudio.h and AudioEntity.h. They were method-only stand-ins,
  not alternative valid layouts: frontend event reporting belongs to CAudioEngine; ped
  and ped-weapon calls have distinct embedded receivers; water-cannon and weather calls
  belong to distinct classes. Migrated every user to AudioEngine.h / AEAudioEntity.h.
- Removed all eleven unused empty generated audio headers: AudioFront, AudioCollisions,
  Audio2, AEVehicleAudio, AETwinLoop, AEHw, AEHardware, AEFrontend, AEDoorAudio, VehAudio,
  PedWeaponAudio. No remaining source/tool references to their headers or class names.
  Also removed the task unit's two ped-audio stand-ins and CUnk458_Audio from its helper
  header. The four migrated engine users now use the shared AudioEngine global directly.
- Ped callers use m_audio / m_weaponAudio. CSndTable_75b now embeds the actual 0xa0
  CAEWaterCannonAudioEntity at +0x32c; its total stride remains 0x3cc. Weather's global
  uses CAEWeatherAudioEntity. Added shared engine/water/weather size checks and the
  enclosing record's offset check. Independent 32-bit layout probes pass, including
  ped +0x138/+0x394 and engine frontend +0xb4. No new object construction sites.
- All 804 addressed bodies across eight changed source files retain identical masked
  bytes; all 411 prior MATCHes retained. Whole-tree match: 8797/14207, identical MATCH set.
  Final focused relocations: 1577 verified, zero mismatches, 87 unknown (SDK/CRT etc.).
  Fresh global relocation audit retains the three existing CRT consistency conflicts
  documented in the behavior pass, with no per-function operand mismatch.
- Focused vtables: zero fatal. ABI: nine existing fatal findings / 114 warnings; all
  nine fatal functions retain their exact prior bytes and signatures. Alias scan: six
  existing WRITE findings (garage globals and 0x4a1b80), also present in the prior global
  report; none from the audio receiver changes. Global declcheck retains five unrelated
  dangerous findings. These broad checks are not globally clean.
- Logs, deleted-header backups, before/after code snapshots and layout probes:
  build/audio-header-review/. Other uncommitted Audio work, including concurrent pitch
  constant edits, is preserved. No commit or game run in this pass.

## 2026-12-04 Audio behavior/signature review (uncommitted)

- Restored 0x5002f0's binary sequence: scan paths into sa-ufiles.dat, close it, open
  sa-utrax.dat, write/free each 12-byte entry, and free the vector storage through its
  destructor (also on EH unwind). Directory allocation and Win32 string calls now follow
  the original. Preserved the single-track duplicate write, ignored I/O/COM results,
  early-open-failure behavior and normal state/COM ordering; see docs/binary-facts.md.
- 0x4f21f0 is CAEPoliceScannerAudioEntity::PlayNextDialogueSound, passing this to the
  sound initializer. Its static Service calls through the saved scanner at 0xbf1354;
  UpdateParameters chains through this. Typed that global consistently in the scanner
  and initialisation units. Service remains static, as the binary shows.
- Restored explosion's exact double multiplier (0x8a8d30); verified the emitted constant's
  eight bytes against the original. Made UpdateGasPedalAudio a vehicle-audio instance
  method and both engine StopCutsceneTrack/StopBeatTrack returns void. Conversion helper
  declarations now live in AEAudioUtility.h and agree with their unsigned-short channel
  definitions, including the two copies; channel and bank-loader callers share the header.
- Focused baseline/final: 477 annotated bodies / 321 MATCH, no matches lost. Seven already
  nonmatching bodies change masked code; explosion changes its relocated constant.
  Whole-tree match: 8797/14207, identical MATCH set. Scan call-target counts agree with the
  original after resolving array delete to its established CRT address 0x8533b5.
- Executed 32-bit C++ harnesses using the actual updated function bodies: scan 0/1/3 tracks,
  file routing/order and record contents, entry/vector cleanup, open failure, ignored
  COM/write errors, EH vector cleanup; scanner service-owner routing, near-end/end callback
  chaining and abort fade. Both pass. No game run in this pass.
- Focused runtime checks: vtables 0 fatal, ABI 0 fatal (13 existing warnings outside changed
  bodies), aliases 0 WRITE. No class fields/sizes changed; existing compile-time size checks
  pass. Global declcheck retains 5 unrelated dangerous findings, none at changed addresses.
  Fresh-directory global relocs processes 8801 functions: 33027 verified, 2127 unknown,
  zero per-function operand mismatches but 3 global consistency conflicts for acos,
  __CIsin and __CIsqrt in untouched units. Earlier global runs silently skipped some units
  with old case variants in object names. Changed audio scope: 321 functions, 922 verified,
  57 unknown SDK/CRT operands, zero mismatches.
- Scratch, before/after masked code, harnesses and focused runtime runner:
  build/audio-behavior-review/. Earlier decoder-review changes remain uncommitted too.
  Concurrent frontend/weapon SEMITONES_3 edits appeared during this pass; they are outside
  this change and were left untouched.

## 2026-12-04 Completed decoder relocation review (uncommitted)

- Audited the six done stream/decoder units: AEDataStream, AEQTDecoder, AEStreamingDecoder,
  AEVorbisDecoder, AEWaveDecoder and AEWMADecoder. All 93 annotated emissions MATCH.
  Relocations: 214 automatically verified, zero mismatches; 42 UNKNOWN operands checked
  separately against the established CRT map (40) and full SDK GUID bytes (2).
  Evidence and exact addresses are recorded in docs/binary-facts.md; units.txt records the audit.
- Moved the three CAEDataStream setter copies at 0x4eb6a0..0x4eb6c0 into AEMP3TrackLoader.cpp,
  preserving their class membership, signatures and bytes. AEDataStream now has 33 emissions;
  the track loader has 11, of which 7 MATCH. The loader remains WIP.
- Whole-tree before/after: 8797/14207, identical MATCH sets. Focused ABI: 4 nonmatches checked,
  100 MATCH skipped, no findings. Global relocs: zero mismatches, 1958 unknown (7976 matched
  functions processed; focused audit uses a fresh object directory to cover all seven sources).
  Existing case variants in generated object names can make relocs silently skip compilation;
  fresh focused output is authoritative for these six units, including QT.
- Broad checks still have unrelated findings: declcheck 5 dangerous, vtcheck 14 fatal,
  sizecheck 3 TOO SMALL / 5 member / 13 new, aliascheck 9 WRITE; none in these seven sources.
  Broad ABI scan hit a generated-object file race; the isolated focused ABI scan passes.
  Logs, original disassembly and rerunnable focused relocation audit:
  build/audio-decoder-review/. No runtime run, layout changes or commit in this pass.

## 2026-12-03 Vehicle audio external views / transmission cleanup (uncommitted)

- Named base-vehicle, physical, car and bike fields replace the corresponding byte-offset reads
  throughout vehicle audio: alarm, horn pattern, pedals, health, flags, surface, movement vectors,
  contact counts, wheel states/contacts, lean angle, moving components, audio revs and speed history.
  Primary vehicle locals are typed pointers. Matrix calculations use the shared rows/vectors with
  their original expression order and zero terms retained.
- Populated shared CTransmission/tTransmissionGear from the existing v3.0 gear implementation and
  reference names: six 0xc gear records, control bytes +0x48..+0x4a, flags +0x4c, floats +0x50..+0x64,
  total 0x68. tHandlingData embeds it at +0x2c; tVehicleAudioParams carries a typed pointer at +0x14.
  Both record sizes stay unchanged (0xe0 / 0x4c). Audio uses named maximum/reverse speeds, gear
  return, drive type and gear thresholds instead of transmission offsets.
- Added the proved 0x18 CDamageManager layout to DamageMgr.h; its leading four bytes remain
  unnamed. Automobile embeds it and audio calls GetWheelStatus. Save/load and the quad-bike view
  now take the record's address, preserving their previous pointer values and copy sizes.
- Expanded existing padding with observed fields: vehicle's embedded-autopilot speed +0x3c8 and
  horn pattern +0x518; car revs +0x964, wheel states +0x968, previous speed +0x8b0; bike revs +0x808
  and previous speed +0x7b8. Vehicle/car/bike remain 0x5a0/0x988/0x814. All new records are trivial;
  no automatic constructor/initialisation behaviour is introduced.
- GetHornState's timer clamp is unsigned in the binary. Retained an explicit unsigned view of the
  legacy signed shared timer rather than changing signedness for all existing vehicle callers.
  This restores its exact prior MATCH. Bit-preserving speed-history copies also remain explicit.
- **571 addressed bodies / 319 prior MATCHes**, all retained. Only already nonmatching player-car
  engine processing, player-jet processing and CAutomobile::ProcessControl change masked code.
  The latter's two former transmission-byte accesses now use the shared drive-type field.
  All other affected bodies retain their previous bytes/statuses. Final spelling cleanup changes
  no code/status records.
- Fresh layout probes and all eight units' vtables pass. ABI has no findings. Matching relocations:
  1340 OK, 36 unknown CRT/library targets, zero mismatches. Callee-target counts are unchanged.
  Whole-tree match: **8783/14206**, identical MATCH set to the preceding playback run; no compile
  errors. No slow global size/alias/declaration scans repeated.
- Scratch, complete source/header snapshots, checks and explicit task paths:
  `build/audio-vehicle-views/`. Remaining byte views mainly need aircraft/train-specific layouts
  and some autopilot flags. Address-named audio configuration globals/tables also remain. This is
  still WIP; original object ownership remains provisional. Other dirty work is outside this pass.


## 2026-12-03 Vehicle audio playback, event and service cleanup (uncommitted)

- Removed **all** VA/VP/VS, SND/S1, event-construction, position/status and other access macros
  from AEVehicleAudioEntity.cpp. No raw `(char*)this` access or helper taking the audio entity as
  a byte pointer remains. Looped-sound helpers take named slot/sound references; engine entries
  use the shared array. Callback slot lookup uses pointers to named data members, not offset ints.
- Added the shared POD `tVehicleAudioParams` (0x4c) and converted playback signatures/call sites.
  ProcessVehicle retains the old partial initialisation coverage, including uncleared fields/padding;
  it does not default-clear the whole record. Named fields cover every offset through WheelState
  at +0x48. Transmission remains an explicit opaque byte view pending its own layout recovery.
- Renamed 0x50de40 to Service and updated its callers. It now uses shared vehicle/driver fields
  rather than raw offsets. Identified every remaining CAEVehicleAudioEntity::Func_* method:
  AddAudioEvent, AddFlyingComponentEvent (distinct name for the component overload),
  PlayTrainBrakeSound, UpdateVehicleEngineSound, GetHornState, GetFreqForIdle,
  JustFinishedAccelerationLoop, RequestNewPlayerCarEngineSound, player/AI/dummy prop/heli methods,
  and player/dummy seaplane methods. Names follow behaviour and the reference implementation;
  original return/argument widths are retained, including the void engine-sound updater.
- Named the unaddressed helpers, removed the counterfeit CAESound_503 declaration and used the
  shared sound fields. Flying-component volume takes CPhysical*, matching its producer and the
  sound's registered physical entity, and reads the shared angular-velocity vector.
  Engine-state labels follow the reference; state 10's restart-after-exit label is behavioural.
- Original object ownership is still **not proven**. The cached objmap proposals here are all low
  confidence, including cuts at 0x5009e0 and 0x50d6d0 inside coherent vehicle methods. The reference
  vehicle-audio file is itself about 5,000 lines. Keep the core together rather than splitting by
  line return or vehicle kind; helper/static-initialiser ownership remains explicitly provisional.
- Focused baseline: **339 bodies / 211 MATCHes**, all retained (vehicle file still 87/158).
  Eight already nonmatching bodies change masked code: GetAccelAndBrake, AddAudioEvent,
  PlayAircraftSound, ProcessDummyRCPlane, ProcessDummyRCHeli, ProcessPlayerJet, ProcessVehicle,
  Service. Fresh field/size probes and all five units' vtables pass. Relocations: 763 OK,
  20 unknown CRT/library targets, zero mismatches. Full-body ABI checks have no findings.
  Callee sets agree after helper renames/signature changes; event construction emits one extra
  static Initialise call site through code duplication (the same 15 source event-construction paths).
- Scratch, complete source/header snapshots, scripts, checks and explicit task paths:
  `build/audio-vehicle-playback/`. Remaining work includes address-named configuration floats/tables,
  byte views of external vehicle/transmission objects, and genuine byte matching of WIP bodies.
  Other dirty work remains outside this pass. No slow global size/alias/declaration scans repeated.
- Whole-tree match: **8783/14206**, identical MATCH set to the preceding lifecycle run; no compile
  errors. The seven callback data-member displacements were checked directly in before/after COFF
  and are identical. The file remains WIP, not fully byte matched or fully named.


## 2026-12-03 Vehicle audio lifecycle/settings cleanup (uncommitted)

- First vehicle-audio pass: initialisation, termination, bank-slot state, settings, driver/radio
  integration and small lifecycle accessors. Playback/event/state-machine bodies are for the next
  pass; their existing VA/VP offset macros are intentionally still present.
- Replaced the shared class's anonymous padding with observed fields, 12 eight-byte engine-sound
  entries, the existing twin-loop member, and named surface/horn/siren/Nitro state. Field names are
  corroborated against the reference project; v3.0 widths/stores determine the declarations. Engine
  entry IDs are initialised with WORD stores; do not silently widen that store to match a reference
  uint32 declaration. Initialisation still leaves the same uninitialised fields/padding untouched.
- Corrected the old standalone size from **0x258 to 0x24c**: its last float is at +0x248, and the
  embedded audio occupies vehicle +0x138..+0x384, immediately followed by handling data. The old
  twelve-byte tail padding overlapped vehicle handling members. All named offsets remain unchanged;
  the correction changes no addressed body. Vehicle.h's stale overlap comment is corrected.
- Expanded shared tVehicleAudioSettings (0x24) and added AEVehicleAudioState.h for the ten bank-slot
  records (bank/refcount, four bytes), round-robin index, driver/settings pointers and helicopter
  switch. The actual settings getter and radio/engine callers now share a pointer-returning prototype.
  Initialisation uses typed settings/table copies; the bank allocator's original first-less-used
  eviction rule is retained, not replaced with the reference implementation's minimum search.
- Named the real 0x507550 routine Terminate, and 0x504060 PlaySkidSound. The plane's typed call is
  updated; address-tagged destructor aliases elsewhere remain outside this pass. Corrected four
  misleading names: 0x500960 IsAccInhibited, 0x5009e0 IsAccInhibitedForLowSpeed, 0x5016e0
  GetVolForPlayerEngineSound, 0x503c20 GetFreqForPlayerEngineSound. Signatures/argument widths remain
  unchanged. Removed leftover user-track/decoder includes from the vehicle source.
- Focused baseline: **339 bodies / 211 MATCHes**, all retained (vehicle file itself 87/158).
  Only already nonmatching Initialise and Terminate change masked code. Fresh layout probes and
  vtables pass; relocations: 763 OK, 20 unknown CRT/library targets, zero mismatches. ABI has no
  fatal findings; Terminate loses one scalar stack slot. Callee sets agree; Terminate's three explicit
  horn/siren cleanup blocks emit three StopSoundAndForget sites in place of the old one-site loop.
- Scratch, complete source/header snapshots, scripts, logs and explicit task paths:
  `build/audio-vehicle-cleanup/`. Other dirty script/tool changes are not part of this work.
- Whole-tree match: **8783/14206**, identical MATCH set to the preceding radio run; no compile errors.
  The final 0x24c size correction was rechecked with fresh layouts/vtables and all 339 focused bodies;
  it changes neither their code nor statuses. No slow global size/alias/declaration scans were repeated.


## 2026-12-03 Radio manager cleanup (uncommitted)

- Replaced the radio manager's raw `this`/saved-state byte walks with shared settings and station
  records. Queue construction now takes `tRadioSettings&`; its tracks/types/indices use named arrays.
  Vehicle radio settings use a shared 0x24 layout with only the observed fields declared. The stride
  and copy size are proved by vehicle settings copies at 0x5015e0 and vehicle initialisation.
- Named the news/statistics bytes and all four history tables. Music history really is 20 byte
  indices per station, not five ints. Existing reset/initialise code still clears all 20 bytes.
  Named track kinds/playback states, radio selection helpers, retuning helpers and behaviour-backed
  lookup tables. Table names describe their use; they are not claims of original symbol recovery.
- Corrected 0x4f3260 to `CPad::RadioTrackSkipJustDown`: its caller passes GetPad(0), and its +0x2e /
  +0x5e halfwords are the new/old controller button states. It remains emitted in this source.
  The dead +0x5c halfword setter at 0x4f7890 is now inferred `CAESound::SetPlayTime`; its layout fits,
  but there are no surviving direct callers, so this owner/name remains explicitly provisional.
  Removed both artificial radio unions introduced to accommodate these misplaced methods.
- v3.0 compares `m_TracksInARow` signed (`jge` at 0x4f6380). Correcting the shared field from unsigned
  char to char retains the original byte-identical concatenation body. Do not copy reference uint8
  signedness blindly. Saved-clock sentinel reads retain explicit signed-byte interpretation.
- The radio ResetStatistics call remains an instance call: the v3.0 engine wrapper loads ecx with
  the radio object. Making it static, as in the reference, loses that wrapper's MATCH.
- Focused baseline: 157 addressed bodies / 114 MATCHes across radio, engine and initialisation;
  all retained. Radio itself remains 18/46 annotated bodies and WIP. Seven already nonmatching bodies
  changed: Reset, mission-statistics update, StopRadio, station-name display, saved-station tracking,
  Service and Initialise. IsVehicleRadioActive now has its actual declared instance-method owner,
  including its two internal calls; the engine's existing instance-call wrappers remain MATCHes.
  No addressed function was lost. Fresh layouts and vtables pass. Matching relocations: 463 OK,
  18 unknown CRT/library targets, zero mismatches. ABI: no fatal changes; scalar-frame warnings only.
  Before/after COFF call-target counts also agree for every addressed body, including nonmatches.
- Scratch, true source/header snapshots, scripts, logs and explicit task paths:
  `build/audio-radio-cleanup/`. Other dirty vehicle/tool changes are not part of this cleanup.
- Whole-tree run: **8783/14206**. Against the older pre-pass full log, gains/losses are all outside
  the touched units: gains 0x4412c0, 0x4d1740, 0x54c9d0, 0x6e7b10, 0x706150; losses 0x5afdb0,
  0x7054c0, 0x772d40. This is a shared tree with other work; the current pass's own captured audio
  baseline loses nothing. A final focused check after the IsVehicleRadioActive ownership correction
  also retains every match. No slow global size/alias/declaration scans were repeated.


## 2026-12-03 CBike::ProcessControl (`0x6e7b10`): MATCH, 14,484 bytes, 0 reloc diffs

- The last instruction (`0x6e8f04`): the damping loop walks a source-level `float* force = springForce` (incremented
  in the `for` header) and tests `ratio[i]`. The IL shows why: a source assignment stays first in the preheader and
  the optimiser's own induction pointers are appended after it, in creation order. Two source pointers of the same
  stride get merged into one, so exactly one of the two may be source-level, and the preheader order says which.
- The ground-normal parentheses were re-tuned after it (z sum gets one).
- `src/unit_6e3ee0.cpp` is at 28 of 47 matches; the unit stays `wip`. Not run: full `./match`, `relocs.py` (full),
  `declcheck.py`.

## 2026-12-03 (later) CBike::ProcessControl: `4,296/4,297` exact, 99.94% bytes, 1 instruction left

Six of the seven fell to three levers read off `symkeys.py sites --line L --pass 1|2` (it prints both operands'
weights `SU / n / hash`; the larger weight is evaluated first):

- **Redundant float parentheses shift later optimiser-temp keys.** Each `(a + b)` in a float expression is an
  OPPAREN tuple; it moves the keys of the `$o` hash temporaries made after it by one, without changing code. A
  memory operand through such a temp hashes as `(key & 3) << 14 | 0x25`, so one to three parentheses before a site
  flip it, and parentheses adding up to four leave everything after unchanged. Fixed `0x6e91e8/ea`; also what makes
  the consistent compare form (`x != 1.0f` four times, `0x6e815a`) free: it shifted those keys by two, two
  parentheses on the next lines put them back (+1 / -0 instead of -32).
- **Subtree weights.** `h(a + c) = h(a) + 0x51`, `h(1.0 - w) = 2 * h(w) + 0x52`, leaf `h = 32 * key + 0x1d`. The
  rest-tilt blend (`0x6e85c3/5`) therefore needs `weight`'s key below ~392 (or in 1024..1416): a first reference
  at the top of the function (`restWeight`). An inline helper holding the two locals also works (inliner keys start
  at 5124, masked 1028) but moves whole key blocks.
- **Early key for a named index.** `field_74e[wheel]` (`0x6e8b19`): `wheel` vs the `this + 0x74e` hash temp needs
  `wheel`'s key below 86, again a first reference at the top.
- The two early references shift keys 8..551 by one; only `[axis + 0]` minded (`(key & 7) << 13`, wanted 0 mod 8,
  `0x6e7fea`). `axisp` declared third at the top takes key 8 and gives it that base again. `inverseCount` moved to
  the old `kq6` slot (key 778), `kq9` holds `wheel`'s old slot.
- **Left: `0x6e8f04`**, `mov [ebp-0x18],ecx` (spill store of `compression` in the damping loop's preheader) one
  instruction early. `schedwant.py`: equal priority, lexical order decides, i.e. where the allocator inserts the
  store relative to `lea ebx,[springForce]`; `ns:2+1` (one more use of the `lea` result in the region) would give
  the order. Source-level pointers for `springForce`, loop-header variants and an indexed `ratio[i]` do not.
- Scratch copies of each step: `build/bike-candidates/unit_4296.cpp` (not in git).

## 2026-12-03 (03:00) CBike::ProcessControl: still `4,290/4,297` (`b41c492`); what the last 7 need

- **`0x6e815a` needs the four compression tests written consistently** (all `x != 1.0f` or all `1.0f != x`; both
  clear it). No pad arrangement on the committed base can therefore pass 4,296. Either form costs ~25 elsewhere;
  a 1,100-round search on the `x != 1.0f` form recovers to 4,276 only (`build/bike-candidates/
  consistent_compare_4276.cpp`, not in git; its misses: `0x6e7fea` rightForce scale, `0x6e83ad`, `0x6ea02a`,
  `0x6eb2dc` plus the common ones). Next step on that line: `symkeys.py sites` on that file and the centre /
  position-swap techniques per site, then `c2solve.py sorts --n 1..8`.
- `0x6e91e8/ea` (ground-normal sum, x only): a hash tie between two `$o` address temporaries, lower key first. A
  `CVector& ground = m_groundNormal` in a pad's slot clears it but the scheduler then orders `mov eax,[esi+0x14]`
  differently at `0x6e9296` (reference = alias), so the original did not use one.
- Dead statements of any kind (arithmetic, loads, compares) only add a frame symbol; none shifts `$o` keys.
- `nonexact`-style listings: an instruction whose relocation placeholder has fewer than five hex digits shows as
  different (`0x6ea6ba`, `0x6eaa0b` in some variants). Check with `score.py --relocs` before believing it.

## 2026-12-03 (01:45) CBike::ProcessControl: `4,290/4,297` exact, exact size, 99.82% bytes, 7 left

- Helper pad counts from the compiled search (`AddBikeVector` 0, `NegateBikeVector` 3, `NotSameInt` 3) fix the lean
  dot product `0x6ea4db/de` and stack with the manual fixes (+2 / -0).
- Left (7): `0x6e815a` (1), `0x6e85c3/5` (2), `0x6e8b19` (1), `0x6e8f04` (1), `0x6e91e8/ea` (2).

## 2026-12-03 (01:30) CBike::ProcessControl: `4,288/4,297` exact, exact size, 9 instructions left

- **Position swap of two matching-only symbols = a key change with zero side effects.** `inverseCount`'s dead
  store and the `kq6` pad traded places (inverseCount now first referenced at the top of the function, the pad
  where the dead store was): only inverseCount's key changes, nothing shifts. Fixed `0x6e9261/67` (+2 / -0).
  Use this whenever a named leaf needs another key: any existing pad position is a free slot.
- Left (9): `0x6e815a`, `0x6e85c3/5`, `0x6e8b19`, `0x6e8f04`, `0x6e91e8/ea`, `0x6ea4db/de`.
- `0x6ea4db` (lean dot product): touching `diff`'s fields after it is built (`(void)diff.y;`) clears the window but
  moves three symbols from the inliner phase to the reader phase; with pad removal the best trade is +2 / -3.
- `0x6e85c3/5`: order of two `$o` value-number temporaries; no spelling of the blend changes it, and the solver's
  key shift for it does not hold in a real compile.

## 2026-12-03 (00:30) CBike::ProcessControl: `4,286/4,297` exact, exact size `14,484` B, 99.72% bytes in place

- Applied: the rest-tilt clamp without the `upper` local (nested ternaries) plus an 8th `kpe` pad. This is the
  solver's "shift keys 786..4434 by -1" (its `swap:_angle,_X` + `swap:_right,_kpeN` pairs, which ask for a local
  to be allocated LATER and cannot be written literally): drop one frame symbol at the start of the range, add
  one pad at its end. Fixes `0x6ead29`; flips the lean dot product at `0x6ea4db` (2).
- **Reading c2solve swaps:** `swap:V,W` with V's key above W's = declare V early and dead-store it (worked for
  `grip`, `inverseCount`, `push`). With V's key below W's it means "shift everything between by -1": remove a
  frame symbol near V, add a dead reference near W.
- Tried and backed out: all four compression tests as `x != 1.0f` (clears `0x6e815a`, the original reuses one
  loaded 1.0 for all four, so a consistent form is right) costs 25 instructions in everything that uses 1.0
  (rest tilt, ground-normal scale, lean blends). A `float& leanTarget` base fixed those windows but shifted the
  rest. Worth retrying once the other sites are settled.
- Left (11): `0x6e815a`, `0x6e85c3/5`, `0x6e8b19`, `0x6e8f04`, `0x6e91e8/ea`, `0x6e9261/67`, `0x6ea4db/de`.

## 2026-12-02 (23:30) CBike::ProcessControl: `4,285/4,297` exact, 12 instructions left

- **Wheelie push (`0x6eb083`, 8)**: `float push; push = 0.0f;` right after `CVector centre;`. An early first
  reference gives `push` a high hash without moving `right` (shifting both together fixed the site but broke others).
- **Turn-force add (`0x6e8054`, 5)**: `BikeRotAdd::L(matrix, com)` binds `const CVector& b = m->up` AFTER the
  rotation call. Both y and z sorts there were hash ties between two `$o` address temporaries; where the axis
  reference is taken decides which temporary is made first. Binding it before the call, or passing it in, does not.
- Left (12): `0x6ead29` alignment scale (3, flipped by the push fix), `0x6e85c3/5`, `0x6e9261`, `0x6e91e8`,
  `0x6e815a`, `0x6e8b19`, `0x6e8f04`.
- Lead for `0x6e9261` (ground-normal scale, y): `inverseCount`'s dead store must come before `CMatrix* matrix`
  in the damping block (L946); that fixes the window but shifts the turn-force symbols by one (-5). Dropping the
  `axis` reference with it fixes this site AND `0x6ead29` and lands on the original's exact 14,484 bytes, but flips
  the rightForce scale at `0x6e7fea` (needs `axis` as the memory base). Same 4,285; not applied.

## 2026-12-02 (night) CBike::ProcessControl: `4,277/4,297` exact, 94.8% positional bytes, shape 0 / 1

**Method that worked for operand orders (use it first next time):**
1. `symkeys.py sites --asm-vs` lists each swapped sort with both operands' keys. The higher hash is evaluated
   first; a named frame leaf hashes `((k & 0x7ff) << 5) ^ (k >> 11)`, a memory operand through a pointer symbol
   about `((kbase & 7) << 13) + d`. So for each site you can compute which key must move and by how much.
2. Several sites sharing one operand is one fix: four `centre + axis` sums shared centre's field view, created
   late inside the inline add (key 6301, low hash). Touching `centre.x/y/z` in the body right after it is filled
   creates the views in the reader phase (high hash): three clusters matched at once.
3. Run `c2solve.py sorts` with `--classes frame,tmp,glob --kinds add,return,swap --n 1,2,3,4,5,6,7,8`. The default
   `--n` stops at 4 and two sites needed shifts of 5-6: with 8 it went 189 -> 197 of 200, and its five source-
   expressible edits compiled exactly as predicted (+28 / -1): seven dead references before the stoppie `error`,
   three more pads in `BikeMagSqr::Get`, `grip` and `inverseCount` dead-stored early (a "swap" edit = declare
   earlier and dead-store), two fewer pads in `NotSameInt`.
- Source fact: the first front-wheel projection reads the wheel normal through one `CVector&` for x, y and z
  (`0x6e97e2`).
- 20 left: `0x6e8054` turn-force add (5), `0x6eb083` wheelie push (8; needs `right`/`push` keys shifted by 4-5,
  which costs elsewhere), `0x6e85c3/5`, `0x6e9261`, `0x6e91e8`, `0x6e815a`, `0x6e8b19`, `0x6e8f04`.

## 2026-12-02 (end) CBike::ProcessControl: `4,254/4,297` exact, `14,483` B (original `14,484`), shape 2 / 3

First full-strength search on the spring-loop base: both lost merges are back. Only helper pad counts changed
(`IdBike` 4 -> 0, `BikePosition` 3, `ScaleBikeVector<>` 3, `SubtractBikeVector` 1, `NotSameInt` 4).
**Harness bug to avoid:** pad toggles must replace a helper's existing pads; adding `int hp0` on top of committed
pads redeclares it, and two earlier searches lost 50-80% of their compiles that way (not to the tree rename).
43 instructions left: operand orders (5 sites and what follows from them), `0x6e85c3/5`, `0x6e815a`, `0x6e8f04`.

## 2026-12-02 (end) CBike::ProcessControl: spring loops applied, `4,250/4,297` exact (was 4,263 without them)

**The exact return went down on purpose.** The three counted loops are now `for (unsigned short i = 0; i < 4; ++i)`
(contact loop with a `CEntity** contacts` pointer and `m_contactOffsets[i]`; compression loop keeps
`float* compression`; last loop fully indexed). Their code matches the original (`mov eax,4` in the latch, the
compiler-made down-counter stored as an immediate after `xor edi,edi`); one spill-store order remains at `0x6e8f04`.
Shape is 0 missing / 17 extra, 0 reloc diffs, slots 100%, 27 unit matches.

- What is left is no longer structure: operand orders and the merges that depend on them (the alignment
  `ApplyTurnForce` head merge at `0x6eac67`, `0x6e9c1b`, the dot products), plus `0x6e815a` and `0x6e85c3/5`.
- The key pads in the inline helpers (`/* matching only: key pad */`), `kpaq8` and the two dereferenced locals came
  from the compiled search on this base; expect the next search to replace them. Search this base, not 4,263.
- The last search lost about half its compiles to a concurrent tree-wide rename; rerun it on a quiet tree.

## 2026-12-02 (late) CBike::ProcessControl: `4,263/4,297` exact, 0 reloc diffs

- `averagedSpeed.x + m_moveSpeed[0]` in the rest average (`0x6e81c2`, +2).
- `BikeMagSqr::Get` (the squared length with one dead local) at the stoppie speed only (`0x6eb2b9`, +2): the one
  edit of `c2solve.py sorts` that compiles to its prediction. Run the solver with `--classes frame,tmp,glob --kinds
  add,return,swap` (no `--reader-only`): 195 of 200 paired sorts reachable, against 193 with the restricted set.
- Not realisable so far: its edit for `0x6e85c3` (`fld1` / `fsubrp` order; "allocate the rest-branch `weight` later").
  19 source forms leave the site unchanged: the order is between two `$o` optimiser temporaries.
- Left: 5 operand orders without a solver edit (`0x6e8054` x2, `0x6e92ae`, `0x6ea010`, `0x6ead29`), `0x6e85c3/5`,
  `0x6e815a`, and the 9 spring-loop instructions (rewrite known, see below; costs more elsewhere than it gains).

## 2026-12-02 (night) CBike::ProcessControl: `4,259/4,297` exact, `14,493` B, 0 reloc diffs

- **Rest-tilt clamp (`0x6e8497`) and contact-time loop constants (`0x6e913e`) match**: the clamp's 1.0 is a named
  `static const float kBikeOne` used in the ternaries (`kBikeOne < z ? kBikeOne : z`). An lvalue arm makes the
  constant its own symbol, so `AvoidAirlocks` (c2scope `regalloc.md` 3.7) hoists its load; a literal `1.0f` shares
  the candidate with every earlier `1.0f` and is not hoisted. Using it only as the last arm's value is enough.
  The loop's four preheader constants fell into the original's order as a side effect (piece numbers).
  Declaring the constant without using it, or replacing other literals by named constants, changes nothing.
- No ordinary compiler flag explains any remaining difference (about forty tried); LTCG is ruled out by
  `docs/binary-facts.md`.
- **38 instructions left**: operand orders (`0x6e8054`, `0x6e81c2`, `0x6e91e8`, `0x6e92ae`, `0x6ea010`, `0x6ead29`,
  `0x6eb2b9` and neighbours), the spring loops (9; rewrite parked, see below), `0x6e815a`, `0x6e85c3/5`.

## 2026-12-02 (later) CBike::ProcessControl: what the remaining 54 instructions depend on

Base is still `b9b3fa6` (4,243 / 4,297, 14,488 B, shape 2 / 2, 0 reloc diffs). Nothing below is applied.

- **Spring loops (`0x6e8b19..0x6e8f77`) are solved at source level, parked.** The three counted loops after the
  suspension loop are `for (unsigned short i = 0; i < 4; ++i)` (the compiler makes the down-counter itself: `mov
  eax,4` in the latch, `mov [ebp-0x18],4` after `xor edi,edi`). Forms that zero their windows: contact loop with
  `CEntity** contacts` pointer + `m_contactOffsets[i]`; compression loop keeps `float* compression`; last loop
  fully indexed. Applied, the function drops to 4,186 from disturbed operand orders; two 900-round searches
  recover 4,224 (shape 3 / 3) and 4,228 (shape 1 / 17). Saved: `build/bike-candidates/loops_*.cpp` (not in git).
- **Rest-tilt clamp (`0x6e8497`) is not a local spelling.** ~900 spellings fail; standalone, the clamp compiles to
  the original's code. c2scope `regalloc.md` 3.7 (new, 16.00): `AvoidAirlocks` hoists one load per constant SYM
  at Globregs time only when no other reference of the same float constant reaches the site. Our earlier float
  `1.0f` references (e.g. `dampingScale = 1.0f`) reach it; the original hoists anyway, so its earlier references
  are a different candidate (double?) or something unread decides. Replacing every other `1.0f` by an extern
  hoists it (4 of the 6 site addresses), which is not a usable source.
- **Contact-time loop constants (`0x6e913e`)**: Color-time reloads in piece-number order; not explained by 3.7.
- **Operand orders**: `c2solve.py sorts` 192 of 200, best reachable 193.
- c2scope has uncommitted 16.00 work from four agents: `lift.py` (self-check 89% here), `c2force.py` (all four
  kinds), `tools/x87vals.py` (x87 value lifetimes over an address range), `regalloc.md` 3.7. Only tested on 16.00.

## 2026-12-02 CBike::ProcessControl: `4,243/4,297` exact, `14,488` B (original `14,484`), shape 2 / 2, 0 reloc diffs

On top of the 4,235 checkpoint. Slots 100%, 27 unit matches.

- **Lean-axis cluster (`0x6ea3c6`, 7 insns) matches**: one `CMatrix* lm` assigned in both lean branches
  (`lm = m_matrix; asin(lm->right.z)` / `lm = m_matrix; Cross(&tmp, &lm->up, …)`). Found with `c2.py regmap` +
  `rasim scratch --want`: the original has one rotating scratch pick fewer before the cross product. This also
  restored the lean-displacement tail merge (`0x6ea4a6`).
- Kept by the compiled search on that base: `*(CVector*)m_moveSpeed = Zero` (`0x6eabd5`, the scheduler's verdict),
  `forwardVector` and `uvec` references removed, and **four dead ints in `IdBike`** (matching only: a helper-body
  pad shifts keys in all eight expansions; `c2solve.py sorts` proposed it). Both burnout / alignment merges are back.
- c2scope gained 16.00 support this session (uncommitted there): `lift.py` self-check 27% -> 89% on this function
  (16.00 calls Lower twice; it read the first dump) and now reports no IL difference except rule gaps; `c2force.py`
  works for reg / slot / scratch / order but forcing the derived choices does not bring this function closer.
- **54 instructions left**: 7 operand-order sites (`0x6e8054`, `0x6e81c2`, `0x6e91e8`, `0x6e92ae`, `0x6ea010`,
  `0x6ead29`, `0x6eb2b9`; solver: 192 of 200 paired sorts right), rest-tilt clamp (`0x6e8497`), contact-time loop
  constants (`0x6e913e`), spring-loop constant register (`0x6e8b19..0x6e8f77`), `0x6e815a`.

## 2026-12-02 CBike::ProcessControl working tree (uncommitted): `4,235/4,297` exact, `100.0%` slots, `14,536` B

On top of `39067a1` (`4,214`). Not committed. `src/unit_6e3ee0.cpp` keeps its 26 other matches.

- **Scheduling differences were aliasing facts** (c2scope `schedwant.py`, see "Instruction order = aliasing" in
  `docs/matching-patterns.md`): `gBikeWheelDrive_6e` is a file-static (`0x6e9d03`); the fire branch reads
  `field_57c` directly (`0x6ea7a9`); `CMatrix* am = m_matrix` before the first ground-normal cross product
  (`0x6ea2c6`); the wheel-state copy is `do { … } while (i < 2)` (`0x6ea5ed`); the pitch clamp is a `min`-style
  ternary (`0x6e7e62`, removes the extra `fstp/fld`).
- **Damping copy (`0x6e7ca8`) and `0x6e7f82` match**: the damping vector is the function-scope `wheelSpeed`
  (`#define damping wheelSpeed`), copied z/x/y by `BikeDampCopy`. Address-taken storage keeps the dead z store.
- **Six reference locals became direct member access** (`bikeHandling`, `leanAxis`, `leanTarget`, `motionFlags`,
  `restFrames`), and **seven dead `const float& k… = m_turnMass` references** were added.
  Both sets came out of a compiled search over combinations; the dead references only shift symbol keys and are
  commented as such. Removing any one of them loses instructions.
- `wheelieLeanScale` stays a reference declared at the top (it replaced one dead pad): **0 relocation differences**
  in the function (`score.py --relocs`), down from 3.
- **De-hack sweep, negative result:** every other reference local (31 scoped removals), each pad removal and the
  unapplied window fixes were searched as toggles from this base (~10k compiles): nothing beats 4,235. Single
  removals cost 4 (`axis`) to 90 (`handling`) instructions; only `uvec` is neutral. Combination search is exhausted.
- The helper structs `BikeDampCopy` / `BikeRotAdd` are at file scope so the tracer's `--func` selects the function.

**Why a search:** every edit that changes symbol or temporary counts flips 20-100 unrelated operand orders and
scratch registers, so correct local fixes score negative alone. Candidates were scored on their own address
window, then combined by simulated annealing on real compiles (~10k compiles).

**What decides the open clusters (checked 2026-12-02 after `99a4900`):**
- Contact-time loop constants (`0x6e913e`): not source shape. The four loads are `OPENTERLOAD`s that `Color` puts in
  the preheader in ascending GLOBREG piece number (c2scope `regalloc.md` 3.6.9). Ours: 4.0 (GF5), 0.0 (GF2), 0.0f
  (GF1), 1.0f (GF4); the original: 1.0f, 4.0, 0.0f, 0.0. Piece numbers come off a LIFO free list across every split
  round of the function, so the order depends on the whole allocation history, not on how the loop is written.
- Operand orders: `c2solve.py sorts` pairs 197 sorts, 189 are in the original's order, and 76k annealing
  evaluations reach 190 at best (`swap:_angle,_kq22`). So only ~8 of the ~62 remaining instructions are key-sorted
  operand orders; the rest are register / piece-number / fold consequences.
- `tools/shape.py` on this state: 1 missing / 17 extra (it was 2 / 2 at `39067a1`): the higher exact return was
  bought with the burnout tail merge (`0x6e9c19`) and the lean-displacement dot product merge (`0x6ea4a6`).

**Open, with what was tried** (none of these moved under any spelling):
- `0x6e8497..0x6e85c5` rest-tilt clamp: the original keeps the first `min` result in memory (`fst [ebp-0x18]`) and
  hoists a second `fld1` above the branch. Nested ternaries, an `upper` local, by-value / by-reference inline `Min`
  helpers all leave it.
- `0x6e913e..0x6e9237` contact-time loop: the four hoisted constants enter as 1.0, 4.0, 0.0f, 0.0 in the original,
  4.0, 0.0, 0.0f, 1.0 in ours. `1.0f > x` moves `fld1` first but flips the `fcom`.
- `0x6e8b19`, `0x6e8b68..0x6e8b99`, `0x6e8f04..0x6e8f77` spring loops: `[esi+edx]` base/index order and the
  register holding the constant 4 (eax in the original, ecx in ours, which then feeds `mov [ebp-0x18],ecx`
  instead of the immediate). Index type, declaration order and loop form are inert.
- `0x6e815a` (`fld st(1)` vs `fld1` in the third of four compression tests): all 16 operand orientations tried.
- Not applied, each clears its own window: direct `m_bikeHandling` in the centre-of-mass block (`0x6e7c94`),
  `*(CVector*)m_moveSpeed = Zero` (`0x6eabd5`), `CMatrix* bm = m_matrix` before the lean-axis cross product
  (`0x6ea3c6`, 7 -> 2). The search did not find a combination where they pay.

## 2026-12-02 CBike::ProcessControl checkpoint `39067a1` (**`100.00%` stack-slot agreement**: `1,191/1,191`, `bad=0`, `3` relocs)

Landed `39067a1` on top of `4b112de`, closing all **5** remaining stack-slot mismatches (`99.58%` → **`100.00%`**, `bad=0/1,191`, every stack slot `-0x10..-0x1a4` `same` in `c2.py slotdiff`, `-0x38` `132/132` and `-0x44` `114/114` exact, `0x198` frame, `14,459` B, `4,220/4,297` true exact, `99.36%` mnemonics, `2 missing / 2 extra` canonical shape, `3` relocs down from `4`, `27/46` unit matches preserved):
- **Fixed `_forwardCentre` (`0x6e7f82`) & `_rightCentre` (`0x6e7ff9`) (`-0x44` → `-0x38`):** Removed the inner `{ ... }` around the damping block (`L866..L905`) so `_angular` (`24@-68`, `-0x44`) stays live in `pas` at `L911`/`L918` (blocking `-0x44`), and wrapped `Multiply3x3_MV` + vector addition in a local `struct BikeRotAdd` (`R`/`L`) so `tmp`'s scope closes before `ApplyTurnForce` (eliminating `23:conf $T17242` at `-0x38`), balanced with `const CVector& rvec = matrix->right` and `const CVector& uvec = matrix->up` (`ΔSYM = 0` in `RdrReadProc`).
- **Fixed `_damping` (`0x6e7cc0/cc6/ccd`) (`-0x80/-0x7c/-0x78` → `-0x78/-0x80/-0x7c`):** Initialized `damping` via local `struct BikeDampCopy` (copying `x`, `z`, `y` as `int`s and storing `z`, `x`, `y`). Note: `c2` dead-store-eliminates the unused `damping.z` store (`0x6e7cc0`), so `1,191/1,191` aligned stack operands match (`bad=0`) and reloc diffs drop from `4` to `3`, at a small `-16` true-exact tradeoff (`4,236` → `4,220`: 7 insns in `0x6e7cb7..0x6e7cd4`, 8 insns in `BikeRotAdd::R`/`L` x87 operand order, 2 loop-align NOPs; zero regressions anywhere after `0x6e8063`).

## 2026-12-02 CBike::ProcessControl checkpoint `4b112de` (`4,236/4,297` true exact, `98.58%`, `2 missing / 2 extra`)

Landed `4b112de` on top of `ff9bfc9` (**`+2/-0` true exact**, **`99.44%` mnemonics** all-time high, **`99.6%` stack operands**, **`2 missing / 2 extra`** canonical shape, `4` relocs unchanged, `27/46` unit matches intact):
- Bound `const float& tm = m_turnMass` in the burnout `if` branch (`L1408`, balanced by removing `const float& stoppieDamping` at `L1755`), triggering the original `0x6e9be7 -> 0x6e9c3a` (`fmul [esi+0x90]`) tail-merge and eliminating the `extra: fld [R+0x90]` and `extra: fmul` instructions from `shape.py`.
- Note on `score.py` `RAW` regex: `score.py`'s `RAW` only masks `0x[0-9a-f]{5,}`, so when a size-changing edit shifts unlinked `.obj` reloc placeholders to `< 5` hex digits (e.g. `0x683`, `0x7ac`, `0x81`, `0x90`), `score.py` falsely flags identical relocated instructions as regressions. Verified all 10 `score.py` diffs on `4b112de` are `RAW` false positives (`--relocs` confirms exact targets).
- **61 true non-exact instructions and 4 relocations remain** (`shape.py` is down to literally **2** structural diffs in the entire 4,297-instruction function: `0x6e84a2` rest-tilt `fst [ebp-0x18]`/`fld1` and `0x6e8b99` spring-loop `mov [ebp-0x18], 4`/`mov [ebp-0x18], ecx`).

## 2026-12-02 CBike::ProcessControl checkpoint `4,232/4,297` (`4,234` true exact, `98.53%`, `99.41%` mnem, `98.73%` full)

Dropped `unsigned char& activePlayer = field_7b6` (`L836`) and restored `float& lean = m_leanInput` (`L1011`), shifting the pre-L916 SYM window by `-1` while keeping `wheelieLeanScale` at `L857` (preserving the `0x6eb0d0` wheelie relocation):
- Matches all 4 `rightForce` x87/push instructions (`0x6e7fea`, `0x6e7ff3`, `0x6e7ff5`, `0x6e8000`: **`+4/-0` true exact**, eliminating the 4 extra `fmulp`/`push`/`fxch` bytes from `rightForce`).
- `score.py` reports `4,232 / 4,297` (`+4/-2`), `99.41%` mnemonics, `98.73%` full, `99.6%` stack operands, `4` relocs unchanged, and `27/46` unit matches intact. The two `score.py` "worse" hits (`0x6ea6ba` and `0x6eaa0b`) are `RAW`-regex false positives where unlinked `.obj` reloc placeholders happen to be `< 5` hex digits (`0x81`, `0x90`) — `--relocs` confirms both match the original targets. Body size is `14,473` B (`-4` B real from `rightForce`, `-7` B from the `0x6ea609` `align 16` loop NOP).
- **63 true non-exact instructions and 4 relocations remain** (`0x6e913e..0x6e9237` `m_contactTime` loop `13`, `0x6e9be7..0x6e9c58` burnout `7`, `0x6ea3c6..0x6ea3da` `leanAxis` `7`, `0x6e8497..0x6e85c5` rest-tilt `6`, `0x6e8b19..0x6e8f77` spring loops `8`, `0x6eb2b9..0x6eb2e2` stoppie `4`, `0x6e7cc0..0x6e7ccd` angular damping `3`, plus scattered 1–2 insn diffs).

## 2026-12-02 CBike::ProcessControl checkpoint `4,230/4,297` (`98.44%` exact, `99.6%` slots, `14,484` B)

Landed `for (int remaining = 4; remaining != 0; --remaining)` in the first `contactSpeed` loop (`L1139`, matching the second loop at `L1189`): **`4,230 / 4,297` exact (`98.44%`, `+4/-2` over `60c6763`)**, exact **`14,484` B** and **`0x198` frame**, **`66.60%` positional bytes**, **`99.33%` mnemonics**, **`98.63%` full**, **`99.6%` stack operands**, **`2 missing / 4 extra`** shape, `4` relocs unchanged, and all `27/46` matches in `src/unit_6e3ee0.cpp` intact:
- Fixed `0x6e9261`/`0x6e9267` (`m_groundNormal.y * inverseCount`) and `0x6e9c1b`/`0x6e9c21` (`rearAxleGrip *= m_burnout`); lost `0x6e91e8`/`0x6e91ea`.
- **67 non-exact instructions and 4 relocations remain** (`shape.py` confirms only 3 canonical instruction-shape diffs in the entire 14,484-byte function: `0x6e84a2` rest-tilt `upper` clamp, `0x6e8b99` spring-loop `mov [ebp-0x18], 4`, and `0x6e9be5` burnout `steer * m_turnMass` tail-merge; all other diffs are register/x87-stack/operand-order/reloc).

## 2026-12-02 CBike::ProcessControl checkpoint `60c6763` (`4,228/4,297`, `98.39%` exact, `99.6%` slots, `14,484` B)

Landed `60c6763` on top of `924ff63` via bulk SYM-balanced pair sweeps (**`+8/-0`**, zero regressions, exact **14,484-byte body** and **`0x198` frame**, **`66.60%` positional bytes**, **`99.33%` mnemonics**, **`98.58%` full**, **`99.6%` stack operands**, **`2 missing / 4 extra`** shape, `4` relocs unchanged, all `27/46` matches in `src/unit_6e3ee0.cpp` intact):
- Bound `void* rw = m_driver->m_rwObject` before `FindPedBikeAnim_6e(rw, 0xc7)` (`L1047`) balanced by removing `float& lean = m_leanInput` (`L1011`), matching all 6 `gp_only` instructions in Cluster 4 (`0x6e8686`, `0x6e868e`, `0x6e8732`, `0x6e8735`, `0x6e8736`, `0x6e8739`: `+6/-0`).
- Bound `const float& stoppieDamping = gBikeStoppieDamping_94a5d4` (`L1755`) balanced by removing `float& fireTimer = m_fireTimer` (`L1611`), matching `0x6e91e8`/`0x6e91ea` (`+2/-0`).
- **69 non-exact instructions and 4 relocations remain:**
  - `0x6e913e..0x6e9237` (`13` insns): `m_contactTime` loop hoisted `fld1` order.
  - `0x6e9be7..0x6e9c58` (`9` insns): burnout force tail-merge & vector-first scale.
  - `0x6ea3c6..0x6ea3da` (`7` `gp_only`: `leanAxis` `CrossProduct_5b3220`), `0x6e7fea..0x6e8000` (`5`: `rightForce` / `rightCentre`), `0x6e8b19..0x6e8b73` (`4` `gp_only`), `0x6e856d..0x6e85c5` (`4`: rest-tilt `asin` + `leanTarget`), `0x6eb2b9..0x6eb2e2` (`4` + `1` reloc), `0x6e7cc0..0x6e7ccd` (`3` + `3` relocs), plus scattered 1–2 insn diffs.

## 2026-12-01 CBike::ProcessControl checkpoint `924ff63` (`4,220/4,297`, `98.21%` exact, `99.6%` slots, `14,484` B)

Landed `924ff63` on top of `9cbd4bf` (**`+8` net**, exact **14,484-byte body** and **`0x198` frame**, **`66.60%` positional bytes**, **`99.33%` mnemonics**, **`98.42%` full**, **`99.6%` stack operands**, **`2 missing / 4 extra`** shape, all `27/46` matches in `src/unit_6e3ee0.cpp` intact):
- Stoppie `damping` (`0x6eb2af..0x6eb2d4`): switched `DotProductInline(m_matrix->right, moveSpeed)` to `DotProductInline(*(CVector*)m_moveSpeed, m_matrix->right)` (`+10` exact instructions in `0x6eb2af..0x6eb2cd`; only the two commutative `fmul` pairs `0x6eb2b9/c2` and `0x6eb2dc/e2` remain).
- Burnout force (`L1409`/`L1414`): reused `const float& steer` instead of `m_steerAngle`, recovering `0x6e9205`/`0x6e920b` (`+2/-0`).
- **77 non-exact instructions and 4 relocations remain:**
  - `0x6e913e..0x6e9237` (~`15` insns): `m_contactTime` loop hoisted `fld1` order (`1.0f > m_suspensionCompression[i]` moves `fld1` first without disturbing `99.6%` slots, but flips `fcom` operand order at `0x6e916f..0x6e9179`).
  - `0x6e9be7..0x6e9c58` (`9` insns): burnout force (`m_steerAngle * m_turnMass` tail-merge, `rearAxleGrip * m_burnout`, vector-first `ScaleBikeVector`).
  - `0x6ea3c6..0x6ea3da` (`7` `gp_only`: `leanAxis` `CrossProduct_5b3220`), `0x6e7fea..0x6e8000` (`5`: `rightForce` / `rightCentre`), `0x6e8732..0x6e8739` (`4` `gp_only`), `0x6e8b19..0x6e8b73` (`4` `gp_only`), `0x6e856d..0x6e85c5` (`4`: rest-tilt `asin` + `leanTarget`), `0x6eb2b9..0x6eb2e2` (`4` + `1` reloc), `0x6e7cc0..0x6e7ccd` (`3` + `3` relocs: `gBikeAngularDamping_94a578` Z/X/Y copy), plus scattered 1–2 insn diffs.
  - Note: hoisting `CVector wheelSpeed;` to L854 + `CVector& damping = wheelSpeed;` + Z/X/Y `int` copy fixes all 4 relocations (`0x6e7cc0/cc6/ccd` + `0x6eb2dc/e2`) and `0x6e9261/67` + `0x6e9c1b/21/46`, but makes `damping` address-taken and regresses `0x6e7eec..` (`-51`).

## 2026-12-01 CBike::ProcessControl checkpoint `9cbd4bf` (`4,212/4,297`, `98.02%` exact, `14,484` B)

Landed `9cbd4bf` on top of `df07df5` (**`+14/-0`**, zero regressions, exact **14,484-byte body** and **`0x198` frame**, **`66.44%` positional bytes**, **`99.19%` mnemonics**, **`98.37%` full**, **`99.5%` stack operands**, **`2 missing / 4 extra`** shape, all `27/46` matches in `src/unit_6e3ee0.cpp` intact):
- Reused `CMatrix* suspMatrix` across both suspension rotation loops (`0x6e8960..0x6e8979`: `+4/-0`) and `CMatrix* matrix` across `axles[0]`, `axles[1]` (`0x6e93e8..0x6e9418`: `+6/-0`), and pass-3 `MulRotation_5b3260` (`0x6e9fb7..0x6e9fd3`: `+4/-0`) without adding new locals (preserving the exact `c1xx` `SYM`-ID return so zero downstream commutative ties flip).
- **85 non-exact instructions and 4 relocations remain:**
  - `0x6eb2af..0x6eb2e2` (`14` insns + `1` reloc): stoppie `damping` (`DotProductInline` operand order + `gBikeStoppieDamping_94a5d4 * m_turnMass`).
  - `0x6e913e..0x6e9237` (`13` insns): `m_contactTime` loop hoisted `fld1` order (`plain ? 1.0f : (float)(2.0 - frontGrip)` reproduces all 11 loop instructions but lifts `rearGrip` from 2 to 3 uses).
  - `0x6e9be7..0x6e9c58` (`9` insns): burnout force (`m_steerAngle * m_turnMass`, `rearAxleGrip * m_burnout`, vector-first scale).
  - `0x6ea3c6..0x6ea3da` (`7` `gp_only`), `0x6e7fea..0x6e8000` (`5`), `0x6e8732..0x6e8739` (`4` `gp_only`), `0x6e8b19..0x6e8b73` (`4` `gp_only`), `0x6e856d..0x6e85c5` (`4`), `0x6e7cc0..0x6e7ccd` (`3` + `3` relocs: `gBikeAngularDamping_94a578` Z/X/Y copy), plus scattered 1–2 insn diffs.

## 2026-12-01 CBike::ProcessControl checkpoint `df07df5`

`0x6e7b10` now has **4,198/4,297 exact aligned instructions** and the original **14,484-byte body** and **`0x198` frame**. Both the working file and the source extracted from the commit score 66.42% positional bytes, 99.02% mnemonics, 98.07% full instructions and 99.5% stack operands. The working unit retains its 27/46 matches, including the separately maintained `Func_6e46d0` hunk. The variant COFF comparison found changes only in `ProcessControl`.

- A shared scalar for the two airborne front-wheel updates reproduces the original spills at `0x6e9528` and `0x6e9f61`, both at `[ebp-0x50]`. The colour trace places 214/215 visible elements at their original offsets.
- Binding the matrix before the suspension rotation gives the original three component-copy registers at `0x6e8b3e`. Binding the alignment axis and passing the scalar by value in the `-0.1f` arm fixes `0x6ead29..0x6ead31` and removes four bytes.
- There are 99 non-exact aligned instructions, two missing and four extra canonical instructions, and four aligned relocation differences. The contact-time loop still enters with the x87 constants in a different order. Explicit rear-grip branches reproduced its backedge and x87 indices in scratch but disturbed the stack layout. The angular-damping Z/X/Y copy and the stoppie relocation were verified together with zero relocation differences in `build/bike-wrap/reuse/d2021.cpp`, which scores lower overall.

## 2026-12-01 CBike::ProcessControl at 4,157/4,297 exact aligned instructions

The working source for `0x6e7b10` gains 120 aligned instructions and loses 21 against `bb5a060`. Positional bytes rise from 41.76% to 57.26%, mnemonic agreement to 98.88%, full agreement to 97.35%, and aligned stack operands to 99.2%. The body is 14,492 bytes against 14,484 original, with a `0x198` frame and one missing / three extra canonical instructions. The unit keeps all 27/46 matches.

- Both sides of the optional `Vfunc23` call now test the steering-exit flag. The compiler counts 11 uses of `flags` and emits 10 references at `-0x88`. The colour shared with `drive` has 10 counted uses and nine references at `-0x8c`. This restores the last two colour offsets. Of the 216 individually visible elements, the three remaining differences are `tv9277` and `tv9646` (original `-0x50`) and the fall-through subtraction's `_z` before tail merging (original `-0x68`).
- Putting the attached-bike case first merges the velocity-difference spill and dot product at `0x6ea4cf`. All 138 bytes from `0x6ea46a` through `0x6ea4f3` match at their original offsets. Both `-0x68` and `-0x6c` still have 20 counted uses. The old listing already placed all three speed stores before the dot product.
- All three wheel calls now multiply adhesion in the argument list. The outer wheelie scale and the timestep/lean global order match. The steering clamp compares the quotient before rounding, as in the original x87 sequence.
- Of the 140 remaining non-exact instructions, two clusters to inspect are the suspension copy at `0x6e8b35` (caller-saved register selection) and the contact-time loop at `0x6e913e` (the hoisted `fld1` and dependent x87 indices). The aligned relocation check reports the three angular-damping component loads near `0x6e7ca8` and the stoppie damping multiply at `0x6eb2e2`.

## 2026-12-01 CBike::ProcessControl at `4,058/4,297`, `41.76%` bytes, `1 missing / 15 extra` (`57c8476`..`bb5a060`)

Six commits landed on `main` since `16c4a51`, taking `CBike::ProcessControl` (`0x6e7b10`, `src/unit_6e3ee0.cpp`) from `4018` to **`4,058/4,297` exact aligned instructions (`94.44%`)**, **`bytes 41.76%` (`+5.96%`)**, **`mnem 98.14%`**, **`full 95.93%`**, **`slots 96.8%`** (**207/212** visible elements at exact original offsets, **31/33** colours exact, **0** callee-saved GP mismatches), **`1 missing / 15 extra`** canonical shape, `0x198` frame, with all `27/46` matches in `src/unit_6e3ee0.cpp` intact:

1. **`57c8476`** — Vector-first `ScaleBikeVector(ScaleBikeVector(push, right), speed)` for wheelie `ApplyMoveForce` (`4018 -> 4028`, `+10/-0`, `mnem 97.90%`, `full 95.50%`).
2. **`e00ae6b`** — Use `m_suspensionCompression[i]` directly in the spring loop instead of a `float& compression` alias (`4028 -> 4039`, `bytes 35.75% -> 37.68%`, `slots 96.4% -> 96.6%`).
3. **`5fe42ba`** — Swap `DotProductInline(groundNormal, m_matrix->at)` operand order (`+2/-0`) and compute `CVector diff = SubtractBikeVector(preWheelSpeed, lastSpeed)` before `lastSpeed = preWheelSpeed` (`4039 -> 4044`, `mnem 97.99%`, `full 95.71%`).
4. **`777ed44`** — Call `CalcDriveAcceleration` directly through `m_handlingData` instead of a pre-evaluated `transmission` local (`4044 -> 4054`, `mnem 98.13%`, `full 95.94%`, clears the `0x6e9039..0x6e907e` unaligned cluster).
5. **`84d61e5`** — Use by-value `CrossProductV_5b3220(right, m_matrix->up)` for horizontal `groundNormal` (`4054 -> 4057`, `full 96.01%`, `14500` B).
6. **`bb5a060`** — Index suspension line via `BikeSuspensionLine_6e72* linePtr = lines + i;` in pass 1 (`4057 -> 4058`, **`bytes 37.79% -> 41.76%`**, **`slots 96.6% -> 96.8%`**, **`mnem 98.14%`**, **`1 missing / 15 extra`**).

### Remaining 239 non-exact instructions on `bb5a060`
- **`slot_only` (~35):** Driven by the single equal-key (`2500` vs `2500`) unstable-qsort tie between `-0x88` (`_flags`, `made 4`, `10` uses) and `-0x8c` (`tv12235 + _drive`, `made 7`, `10` uses) (`18` insns).
  - Exact `_qsort` trace: Call 1 `[0..32]` pivots on `made 16` (`5000`); `i=23` (`made 23 _right`) swaps `made 7` to `index 23` and `i=24` (`made 24 $T17562`) swaps `made 4` to `index 24`; Call 2 `[15..32]` picks `mid=23` (`made 7`) as pivot, leaving `made 4` to its right. Flipping only that tie is a pure `+18/-0` win (`4058 -> 4076`, `slots 96.8% -> 98.5%`, `33/33` colours exact; verified via `v132/flags_11_diag.cpp`).
  - Decoded `EhStateNumbering` (`50fab850..50fab8d6`) in `msvc/bin/c2.dll`: `g50fc9da4` is `?EhOutOfScopeCalls@@3PAUtagTUPLIST@@A`; `TupGetCallFeSym` (`50dc9f80`) + `test DWORD PTR [eax+0x20], 0x800` skips `EhOutOfScopeCalls` for `__declspec(nothrow)` / `throw()` / `extern "C"` callees (verified live: `DivideVector` `nothrow` drops EH call PAS from `116 -> 114` calls). Splitting `sharedVecA`/`sharedVecB` (`v134/div_nothrow.cpp`) confirms the `qsort` prediction (`pos 0..25` = `26/26` colours exact including `_flags` at `-0x88` and `tv12270+_drive` at `-0x8c`), but `point`/`worldUp` remain live across `L844` (`Vfunc66`, virtual call) through `L1736` (`ApplyTurnForce`), so separate `sum`/`out` locals still cannot merge into `-0xcc`/`-0xd8`. Thus `-0xcc`/`-0xd8` must be reused locals in `g50fc5d14`.
- **Lean-displacement `DotProductInline` (`11` of the `15` extra shape insns):** `c2` counts `-0x68` and `-0x6c` at `20` because both branches call `SubtractBikeVector`, while the original tail-merges `fstp [ebp-0x68]; DotProductInline(...)` at `0x6ea4cf`. In our build, the scheduler interleaves `mov [esi+0x630/634/638]` into `DotProductInline`, preventing `FgTryTailMerge`.
- **Top remaining local clusters:** `0x6ea2b5..0x6ea315` (`CrossProduct` GP `eax/ecx/edx` rotation), `0x6e8b19..0x6e8b68` (`Multiply3x3_MV` copy GP rotation), `0x6e913e..0x6e9237` (`m_contactTime` loop hoisted `fld1` order), `0x6e9992`/`0x6e9e37`/`0x6ea1c7` (wheel adhesion inline args: `slots 97.1%` in `v131/adh_all.cpp`, `mnem 98.27%` in `v132/adh3.cpp`), `0x6eb09b..0x6eb0c6` (wheelie outer `ScaleBikeVector` operand order), and `5` real `--relocs` order diffs (`0x6e7ca8` `gBikeAngularDamping_94a578` Z,X,Y; `0x6eb0d0` `gTimeStep * gBikeWheelieLean_94a5d8`).

## 2026-12-01 CBike::ProcessControl breaks 4,000 (`f3d2346`..`16c4a51`: `4018/4297`, `35.80%` bytes, `96.4%` slots)

Four commits landed on `main`, taking `CBike::ProcessControl` (`0x6e7b10`, `src/unit_6e3ee0.cpp`) from `3823` to **`4018/4297` exact aligned instructions (`93.5%`)**, **`full 95.36%`**, **`slots 96.4%`** (**31/33** stack colours exact—literally only the `key = 2500` tie between `-0x88` `_flags` and `-0x8c` `tv12297` remains in the entire frame!), **`bytes 35.80%`** (`+12.98%`), `14508/14484` bytes, `0x198` frame, with all `27/46` matches in `src/unit_6e3ee0.cpp` intact:

1. **`f3d2346`** — Indexed suspension loop (`m_suspensionCompression[i]`, `m_wheelColPoints[i]`), pass-1 `projectedX`, per-branch rumble `frequency`/`duration`: `3823 -> 3889` exact, `slots 83.3% -> 86.1%`, `full 94.28% -> 94.95%`.
2. **`323489d`** — Split the two burnout `ApplyTurnForce(points[2], ...)` branches (removing `goto burn;`), restored clean per-pass `normalProjection`/`projectedX`/`Y`/`Z` in all three wheel passes, and inlined `SubtractBikeVector` in lean displacement:
   - `FgTryTailMerge` merges the duplicated burnout calls after packing, giving `points` 21 counted / 18 final uses (sorting above `speed` at 19), `_model` 56 counted / 52 final, and `-0x68` (`_projectedZ`) & `-0x6c` (`_rearGrip`) both `20` counted (`key = 5000`), snapping ALL 22 top colours (`-0x10` .. `-0x8c`) to their exact original offsets.
   - `3889 -> 3962` exact (`+73`), `slots 86.1% -> 93.7%` (`29/33` colours exact), `14490` bytes.
3. **`96d9811`** — Inlined the alignment `ApplyTurnForce` arguments (`AddBikeVector(centre, m_matrix->right)` and `ScaleBikeVector<const float&>(...)`) into both `if (flags & 2)` / `else` branches:
   - Right-to-left argument evaluation lets `FgTryHeadMerge` merge `AddBikeVector(centre, m_matrix->right)` and `fld alignment` after packing, lifting `_centre` from `25` to `28` counted uses (`key = 2333 > 2250`) and snapping `-0x98` (`_centre`) and `-0x9c` (`_forwardSpeed`) to exact (`31/33` colours).
   - `3962 -> 3989` exact (`+27`), `slots 93.7% -> 96.4%`, `14486` bytes (`+2`).
4. **`16c4a51`** — Reused two function-scope scratch vectors (`sharedVecA`, `sharedVecB`) for both the rest-average `DivideVector` calls (`L941–960`) and the stoppie `CrossProduct_5b3220` (`L1732–1737`):
   - Resolves the `pas1757` EH-call conflict cleanly and snaps `-0xcc` (`13/13`), `-0xd8` (`6/6`), `-0x108` (`_points`), and `-0x138` (`_speed`) to their exact original offsets.
   - `3989 -> 4018` exact (`+29`, `+90/-61`), **`full 94.62% -> 95.36%`**, **`bytes 22.89% -> 35.80%`**.

### Remaining 279 non-exact instructions on `16c4a51`

- **Stack frame:** Only the `key = 2500` unstable-qsort tie between `-0x88` (`_flags`) and `-0x8c` (`tv12297`) (`~19` instructions).
- **Lean-displacement `DotProductInline` tail merge (`0x6ea47c..0x6ea4f1`):** The two `SubtractBikeVector` branches currently emit 2 copies of `DotProductInline` (`+11` extra instructions, `+24` bytes vs `14484`); merging them without losing `-0x68`/`-0x6c` `c2_uses == 20` will drop size right to `~14484` and lift `mnem` above `98.2%`.
- **Tail cleanup:** `~67` `gp_only` scratch rotations, `~13` `x87_only`, `5` real `--relocs` order diffs (`0x6e7ca8` damping Z,X,Y; `0x6eb0d0` `gTimeStep * gBikeWheelieLean_94a5d8`).

## 2026-12-01 CBike::ProcessControl at 3889/4297

The working source at `0x6e7b10` gains 85 exact aligned instructions and loses 19 against
`7a81e55`. The suspension loop indexes compression and contact data by wheel, the first front
pass stages its projected X component, the rear and second front passes share a projected Y
local, and each pad-rumble branch declares its own frequency and duration. In the suspension
interval `0x6e89db..0x6e8b88`, exact instructions rise from 68 to 91 of 118. MSVC now emits
the spring-force pointer reload into EDX at `0x6e8a73`, with displacement `-0x84` (original
`-0x8c`).

| Metric | Before | Working source |
|---|---:|---:|
| Exact aligned instructions | 3823 | 3889 |
| Mnemonic / full operand alignment | 97.98% / 94.28% | 98.09% / 94.95% |
| Aligned stack operands at original offset | 83.3% | 86.1% |
| Positional bytes | 22.77% | 22.82% |
| Body size (original 14484) | 14460 | 14449 |
| Frame | 0x198 | 0x198 |

The score and before/after COFF comparison are in `build/codex-bike-continuation/final-score.log`
and `object-check.log` in the same directory. The other 98 emitted functions retained their
code and relocation records. All 346 named relocations in ProcessControl retained their targets,
addends, and multiplicities. The canonical shape return went from 1 missing / 1 extra to 1
missing / 2 extra. The remaining missing operation is an immediate store of 4 to a stack
counter, which our compiler writes from a register.

The full comparison retained the same 8725/14160 matching addresses. Only the
`0x6e7b10` row changed. The repository-wide relocation report was identical, including its
21 existing mismatches. Declaration, vtable, ABI, size and alias checks reported the same
findings on both runs.

### Scratch results for the two frame questions

- **Array order.** `set4/shrM_00_dup.cpp` writes the two burnout forces in separate branches.
  At packing time each branch loads all three components of `points[2]` for its by-value
  argument. MSVC merges the tails after packing. The trace in `array-audit.log` counts
  **21 uses / 18 listing references** for `points` at `-0x108` and **19 / 19** for `speed`
  at `-0x138`, with 363/363 elements verified. This is a compiling explanation for the
  original ordering. The duplicated arithmetic changes the packing of several scalar
  temporaries and the full-function score falls to 3647. In particular, two Y temporaries
  from the first burnout call each contribute two uses and zero final references to the
  `model` colour. It ends up at `-0x1c` with 58 counted uses / 54 references, instead of
  `-0x28`. See `dup-midframe.log` for the individual operands. This gives a concrete target
  for retaining the duplicate point loads while changing how the force products are shared.
- **Rest averages and stoppie.** In that same variant two reusable CVector locals hold the
  sum and division output during the rest test, then the cross-product output and world-up
  input during the stoppie. This reproduces `-0xcc` and `-0xd8` along with both array bases.
  It establishes that shared storage can produce all four offsets. The original source
  lifetimes remain open. On the improved suspension code, sharing just the two vectors gave
  3867 exact, 28.25% positional bytes, and 14489 bytes (`set14/wheel10_base73_shared.cpp`).
  Giving MSVC the division helper's arithmetic body with `__declspec(noinline) inline`
  produced the baseline ProcessControl score again.

Scratch paths above are relative to `build/codex-bike-continuation/`. For a repeatable comparison,
run `python3 -I tools/score.py 6e7b10 --try src/unit_6e3ee0.cpp build/codex-bike-continuation/set4/shrM_00_dup.cpp`.
The original scratch series was recovered from agy's `scratch/bike/`, through `v104`.

## 2026-12-01 CBike::ProcessControl, rest-guard layout, wheel/burnout cluster, and GP/return-pointer cleanup (`d665ee6`..`7a81e55`)

Five verified improvements landed on top of `bc476ca`, taking `CBike::ProcessControl` (`0x6e7b10`, `src/unit_6e3ee0.cpp`) from `3730` to **`3823/4297` exact aligned instructions (`89.0%`)**, **`slots 83.3%`** (`21/33` colours exact), **`mnem 97.98%`**, **`full 94.28%`**, **`bytes 22.77%`**, **`14460/14484` bytes (`-24`)**, **`0x198` frame**, with **zero** remaining global-register (`esi`/`edi`/`ebx`) mismatches and all `27/46` existing matches in `src/unit_6e3ee0.cpp` intact:

1. **`d665ee6`** — Keep `fld1` local in rest guard (`L931–934`): snapped the entire 49-instruction `0x4258f0` block between `pow` and `asin` (`3730 -> 3787`, `mnem 96.52% -> 97.86%`).
2. **`cac444c`** — Local projection floats in passes 2–3 and `ScaleBikeVector` in burnout (`L1365–1470`): eliminated the bogus 4-byte slot at `-0xc0` and snapped `-0x9c` (`_centre`), `-0xb4` (`_axles`), and `-0xc0` (`$T16887`) (`3787 -> 3802`, `slots 80.2% -> 82.8%`, `bytes 13.94% -> 22.82%`).
3. **`6c02544`** — Make `wasFlag` `unsigned int` (`L1054`): `bool` forced `and bl, 1` in `ebx` because `edi` has no 8-bit subregister; `unsigned int` emits `mov edi, [esi+0x40]; shr edi, 8; and edi, 1`, eliminating the last global-register mismatch (`3802 -> 3805`, `+3/-0`, `full 93.93% -> 94.00%`).
4. **`3c96efc`** — Copy rotated axles through `Multiply3x3_MV` return pointer (`L1254–1261`), matching `axis[i]` and `points[i]` (`3805 -> 3814`, `full 94.00% -> 94.09%`, `slots 82.8% -> 83.2%`, `bytes 22.94%`).
5. **`7a81e55`** — Copy `groundNormal` and `leanAxis` through `CrossProduct_5b3220` return pointer (`L1524`, `L1539`) (`3814 -> 3823`, **`mnem 97.88% -> 97.98%`**, **`full 94.09% -> 94.28%`**, **`slots 83.2% -> 83.3%`**, `1 missing / 1 extra` shape).

### `_point`/`_worldUp` vs the EH call PAS (after `pas-why`, 2026-12-01)

- Every address-taken local on the scope chain of the **last** address-taken scope in IL order joins the EH call PAS
  (source of all 115 calls), so it conflicts with `_sum`/`_quotient`. Ours: that scope is the stoppie block.
- In the original, `_point` opens `-0xcc` (12B visit order: `_point` 5, `_sum` 4+4, `_worldUp` 4, `_quotient` 2;
  each joins the newest compatible colour), so `_point`/`_worldUp` must (a) be out of the EH PAS and (b) still be
  blocked from `-0x38`/`-0x44`. (b) holds only while the final `ApplyTurnForce` call is in `_point`'s scope: calls
  read their scope's container, keeping `_point` live over the `-0x44` negate temp and `-0x38` scale temp.
  `v102/neg_block_ref` broke (b), hence `_point`/`_worldUp` fell into `-0x38`/`-0x44` and the frame shrank to 0x180.
- Ruled out (scored, all ≤ 3823): `DivideVector` `throw()`/`__declspec(nothrow)`/`extern "C"`; empty trailing scopes
  (`{ const float& r = damping; }`, `{ CVector p; (void)&p; }`: optimised away, no container); `worldUp` as a temp
  (temps get a container too); passing by reference (still address-taken); `CrossProductV_5b3220` by value (+115 B).
  The EH state covers only the `CEventVehicleOnFire` calls (`0x6ea712..0x6ea72b`) in both exes, so that is not it.
- Open: what later scope in the original's IL is the last address-taken one without enclosing `_point`.

### Remaining 474 non-exact instructions on `7a81e55`

- **`slot_only` (`224`) + `slot+gp` (`7`) = `231`:** Nearly half of all remaining diffs.
  - **Pass 1 `projectedX/Y/Z` + `freq_split` (`v86/cluster_scale.cpp`):** reaches **`mnem 98.14%`, `full 94.41%`, `bytes 22.68%`**, with all 26 members of `tv8907` (`-0x2c`) and 25/26 members of `_model` (`-0x28`) matching 1-for-1, but blocked by 1 use (`_model` `52` vs `tv8907` `53`) because `$T17508` (`0x6e9692`, `asin(target < 1.0f ? target : 1.0f)`, `u=3`) packs into `-0x50` (`_rearAxleBrake`) before `_model` (`u=2`) opens (`slotwant` confirms `uses:_model=3^` resolves both `$T17508` and `tv9049` at once).
  - **`-0x68` / `-0x6c` vs `-0x6d` (`_rest`):** In `gta-sa.exe`, `-0x68` (`12` asm refs, 4B) and `-0x6c` (`18` asm refs, 4B) both sit above `-0x6d` (`_rest`, `5` asm refs, 1B, `key = 5000`), and below `-0x64` (`key = 5083`), proving both had `c2_uses == 20` (`key = 5000`, with FPP-elided float temps). Lean displacement (`0x6ea47c..0x6ea4ec`) uses three separate floats `dx, dy, dz` (removing `CVector displacement` drops `-0x38` to exact `132/132` refs), but `dx`/`dz` (`u=3`) currently pack into earlier colours because `_rearGrip` and `_projectedZ` have `opener.uses = 2`.
  - **`_point`/`_sum` (`-0xcc`) and `_worldUp`/`_quotient` (`-0xd8`):** `c2.py lod-why` traced both conflicts to `pas1719` (a source of 115 call tuples containing only `_flags`, `_centre`, `_worldUp`, `_point`). Why those 3 tail locals enter `pas1719` while `_right` (L1516, same `CrossProduct_5b3220` + `Normalise` calls) stays in `pas105` (3 tuples) is still open.
  - **`_points` (`-0x108`, `18` asm refs) vs `_speed` (`-0x138`, `19` asm refs):** Both are 48B; `_points` sits above `_speed` in the original.
- **`gp_only` (`88`):** `c2.py regmap` confirms all major global registers (`esi`, `edi`, `ebx`) match; virtually all 88 diffs are 2-instruction `eax/ecx/edx` scratch rotations.
- **`unaligned` (`88`) / `other` (`75`) / `x87_only` (`13`):** 8 of the 13 `x87_only` diffs are in the `m_contactTime` loop (`0x6e917b..0x6e9237`); `0.0f < m_contactTime[i]` fixes 7 of them. `score.py --relocs` shows only 5 real relocation diffs (`gBikeAngularDamping_94a578` Z,X,Y order at `0x6e7ca8`; `gTimeStep * gBikeWheelieLean_94a5d8` swap at `0x6eb0d0`).

## 2026-11-30 CBike::ProcessControl, horizontalForce split and axle compression reads (`b3bd7bb`, `bc476ca`)

Two verified improvements landed on top of `d733d64`:

1. **`b3bd7bb` — Split `horizontalForce` `groundNormal` init from `right`:**
   - Replacing `CVector right = {0.0f, 0.0f, 1.0f}; groundNormal = right;` with `groundNormal = MakeBikeVector(0.0f, 0.0f, 1.0f); CVector right;` dropped `right` from 6 uses to 3 uses so it is visited after the `-0x44` (`-68`) colour opens (newest-first) and joins `-68`, matching `0x6ea2a6..0x6ea315`.
   - Score: `3710 -> 3720/4297` exact (`+10/-0`), `slots 79.3% -> 80.2%` (`180/208` at orig), `0 missing, 0 extra` shape, `0x198` frame.
2. **`bc476ca` — Read `m_suspensionCompression` directly in axle setup (`0x6e934c..0x6e93f7`):**
   - `float* ratio = m_suspensionCompression;` (`t7690`) stayed live across axle setup and took `edi`, leaving `collisionData` in `ebx` and forcing `model` to reload twice into `edx` (keeping `_model` live past `wheelDiameter`, pushing `_wheelDiameter` into `#58` at `-0x2c`).
   - Reading `m_suspensionCompression[...]` directly and setting `axles[0].x` before `axles[0].y` freed `edi` for `collisionData` (`0x6e93dd`), put `model` in `ebx` (`0x6e935b`), and moved `_wheelDiameter` into `[ebp-0x28]` (`0x6e9370`).
   - Score: `3720 -> 3730/4297` exact (`+29/-19`), `mnem 96.39% -> 96.52%`, `full 92.35% -> 92.55%`, `slots 80.2%`, `14450/14484` bytes (`-34`), `0x198` frame, `1 missing, 0 extra` shape (`mov R, DWORD PTR [S]: 1`—removing the redundant `model` reload uncovered a missing `mov edx, [ebp-0x8c]` at `0x6e8a73`). All `27/46` matched functions in `src/unit_6e3ee0.cpp` remain intact.

### Verified findings for the next pass

* **Mid-frame cluster (`normproj + pxyz + imp_id + freq_split`):**
  - Splitting `float normalProjection` per wheel pass (`0x6e97df`, `0x6e9b46`), storing `projectedX/Y/Z` in all three wheel passes, scalarizing burnout `imp` into `impX/Y/Z` + `IdBike(imp*gTimeStep)` (`0x6e9c4c..0x6e9c99`), and scoping `unsigned char frequency` inside each rumble branch (`0x6ea9b1`, `0x6eaa59`) reaches **`mnem 96.72%`, `full 92.88%`, `bytes 21.02%`** with `0x198` frame, `_rearBrake` at `-36` (`167` vs orig `166`), `#56` at exact `53`, `_model` at `52` (all 26 members match `orig -0x28` 1-for-1), `_collisionData` above `_wheelSpeed`/`_damping`, and `_axles`/`_event` at `-180`.
  - **1-use blocker:** `#56` (`53`) still beats `_model` (`52`) by 1 use because `asin(target < 1.0f ? target : 1.0f)` (`$T17508`, `0x6e9692`) has `u=3` and joins `-0x50` (`_rearAxleBrake`) instead of `-0x28` (`_model`). Getting `$T17508` into `_model` (lifting `_model` to `55 > 53`) unblocks the whole cluster.
  - **Lean-displacement (`0x6ea47c..0x6ea4ec`):** splitting `dx/dy/dz` per branch (`u=2` each) lands all three in their exact original slots (`_rearGrip` hits `20` uses and snaps to `-108`, `_rearBrake` stays at `-36`, `_projectedZ` rises to `12`, `slots` jumps to `83.6%`, `exact` to `3740`), but adds 11 extra instructions because `c2` does not tail-merge `DotProductInline` across distinct local symbols.
* **Rest-average slots (`_sum` `-68 -> -204`, `_quotient` `-56 -> -216`, `_worldUp` `-312 -> -216` = `-30` of the `-34` byte deficit):**
  - `slotwant` + `what-if` proved `_sum` (`visit 314`) and `_quotient` (`visit 322`) try `_point` (`-204`) and `_worldUp` (`-216`) first and only reject them because `_point` and `_worldUp` (at lines 1741–1742) are live-in from entry (`in_lod_of = 197`) and appear in all 43 address-taken 12B `lod` sets.

## 2026-11-30 CBike::ProcessControl, first improvement after the zero-shape merge

Merge `c2f9b1a` made zero shape the baseline on main. The two rest-speed
averages now call the existing `DivideVector` declaration with one shared
output vector. After both calls to `0x4102e0`, the original copies X, Y and Z
from the pointer returned in EAX, alternating loads and stores. The sequences
at `0x6e8214` and `0x6e8286` now match. The full-function score rose from
3676 to **3710/4297 exact aligned instructions** (41 gained, 7 lost), with
**0 missing, 0 extra** canonical operations and the original `0x198` frame.
The body is 14446/14484 bytes. Positional byte agreement fell from 13.36% to
13.25%.

The full comparison still reports 8425/13269 matches. The other 97 functions
emitted by the bike unit retain their bytes and relocation targets. The
relocation, vtable, ABI, size and alias reports agree with the merge baseline.
The declaration checker reports three fewer harmless differences and the same
18 dangerous ones.

The 587 remaining original instructions fall into these groups on the
`score.py` mnemonic alignment. The comparison normalizes direct branch
targets and relocated addresses.

| First difference | Original instructions |
|---|---:|
| Stack offset alone | 225 |
| x87 stack position, allowing for stack-offset differences | 14 |
| General-purpose register, allowing for the two differences above | 85 |
| Same mnemonic, other operand differences | 115 |
| Outside a matching mnemonic run | 148 |

* **Block order.** Anchor the rest-frame path at its call to `0x4258f0`.
  The original span `0x6e84aa–0x6e854c` is at offset `+0x7eb` in our object.
  All 49 mnemonics agree in order and all eight jumps lead to the corresponding
  instructions. The only normalized operand difference is the store of
  `rest = true` at `0x6e8509`, at `[ebp-0x6d]` originally and `[ebp-0x65]`
  here. The original places this path between `pow` and `asin`.
* **Calls and data.** Comparing direct external call/jump relocations with the
  full original body gives the same 133 targets, counting repetitions.
  Moving the `0x4258f0` call accounts for the entire linear-order difference.
  All four indirect calls use the corresponding vtable offsets. The 96
  absolute references to named data agree by address and return. The 115
  references to pooled floating-point literals agree by bit pattern and return
  across 72 distinct literals. Checking addresses at aligned instructions
  reveals differences hidden by the score. At `0x6e7ca8` the original reads
  the damping vector in Z, X, Y order, while our copy reads X, Y, Z. At
  `0x6eb0d0` the original loads the time step and multiplies by the wheelie
  lean factor. Our code loads the factor and multiplies by the time step.
* **Frame placement.** Of the 225 stack-only differences, `wheelSpeed` accounts
  for 30, the damping vector for 22, and `axles` for 22. For the first two
  vectors the compiler already shares storage. Their base is `[ebp-0x74]`
  here and `[ebp-0x80]` in the original. Another clue for that part of the frame
  is the lean displacement at `0x6ea47c`, `0x6ea48b`, and `0x6ea4cf`. The
  original stores its three components at separate offsets. Inspect the
  compiler's slot assignments for those components before changing the wheel
  calculations.

## 2026-11-30 CBike::ProcessControl, both extra `fld1` loads

Main now includes `cbike/process-control-zero-shape` (`40dca06`). Its baseline
is **0 missing, 0 extra** over the full original function, with the original
`0x198` frame.

| Build | Missing / extra shape operations | Exact aligned instructions | Body bytes |
|---|---:|---:|---:|
| Before merge (`2bd32b7`) | 0 / 2 | 3737 / 4297 | 14470 |
| Merged source (`40dca06`) | 0 / 0 | 3676 / 4297 | 14448 |
| Original | 0 / 0 | 4297 / 4297 | 14484 |

In isolated builds of both commits, `./match` reported 8425/13269 matches.
Only the `0x6e7b10` row differed. The other 97 functions emitted by the bike
unit had identical bytes and relocation targets. The relocation, declaration,
vtable, ABI, size and alias checks had the same findings in both builds.

* **Rest-lean clamp.** In `2bd32b7` the two upper-bound comparisons share
  a double `1.0` in GF0. The two arms that select the float `1.0f` have a
  separate allocation candidate (`_real@3f800000`). At the second entry to
  `Spillcosts`, the block containing `pow` and the first comparison has a
  load for the double. Each successor has its own `OPENTERLOAD` for the float.
  Two uses earn 4 and two entry loads cost 4. The allocator defers this candidate
  at benefit 0 (priority 2, pop 153 on `2bd32b7`). Naming the first upper-clamped
  result and reusing it on the capped arm of the second test gets the original
  `fcomp st(2)` at `0x6e8589` and two `fld1` instructions between `pow` and
  `asin`. The original executes both loads before the first branch. The candidate
  still executes the second load only on the capped arm.
* **Suspension test and block order.** Putting all four `!= 1.0f` literals on
  the right shares a single float constant across the comparisons. It also
  carries an extra x87 value along the three edges that skip the outer rest
  test. At entry to `FgCodeMotion`, these edges target an `fstp st(1)` before
  the wheel-contact loop. The `restFrames = 0` path jumps over that cleanup.
  In the mixed-operand build it falls through into the loop. Both builds enter
  this pass with the `0x4258f0` call before the rest-lean `pow`. Only the
  mixed-operand build leaves it between `pow` and `asin`, as in the original.
  For the next source experiment, check whether the suspension constant first
  loads at `0x6e8134` after all three speed tests, and whether the guard can
  reach the loop without that cleanup.

Reproduce from main, using a temporary copy to compare the two commits:

```sh
previous=$(mktemp --suffix=.cpp)
git show 2bd32b7:src/unit_6e3ee0.cpp > "$previous"
python3 -I tools/shape.py 6e7b10 "$previous" src/unit_6e3ee0.cpp --vs
python3 -I tools/score.py 6e7b10 --try "$previous" src/unit_6e3ee0.cpp
python3 -I tools/c2.py 6e7b10 regs --src "$previous" --all-classes --why _real@3f800000
python3 -I tools/c2.py 6e7b10 il --at '@FgCodeMotion@4,@Encode@4' --grep 's0=(\?MapCouldMoveInThisArea|__CIpow|asin)'
```

## 2026-11-30 CBike::ProcessControl, matrix force at 0x6e8774

The full-function shape is **0 missing, 2 extra**, down from 1 missing and
3 extra in `ba03be4`. Both extras are `fld1`. The return of exact aligned
instructions rose from 3733 to **3737/4297**. The body is still 14470/14484
bytes with the original `0x198` frame. Slot operands agree in 915/1148 cases.

At `0x6e873a` the original calls the vector dot product. With only its
declaration visible, reading the cached matrix after the call makes c2 reuse
`&matrix->up` across it. Reading the bike's matrix field again makes c2
reload the field. Using the existing `DotProductInline` body lets c2 see
that the call only reads its arguments. MSVC still emits the call here.
Its 37-byte body matches `0x410150` through the return. Passing the force
scalar by reference to `ScaleBikeVector` then gives `fmul [edi+0x10]` at
`0x6e8774`, with the original Y and Z multiplies and no extra matrix load.

The remaining loads are in the four comparisons of the last suspension
line near `0x6e815a` and in the rest-lean clamp near `0x6e8592`. Putting
all four comparison literals on the right gets to one extra load, but moves
the `0x4258f0` call ahead of the rest-lean `pow` and costs about 40 exact
instructions. For the next allocation experiment, inspect the displacement
at `0x6ea47c–0x6ea4ec`: the original stores X, Y and Z at `-0x6c`, `-0x1c`
and `-0x68`. Building the difference separately in each arm put 952 stack
operands at the original offset in a scratch compile, but duplicated the dot
product. Look for a spelling that keeps one dot product after the join.

## 2026-11-30 CBike::ProcessControl, full-extent shape pass

The pad-shake tail merge in `f964ba8` brought the return to 3727 exact instructions.
With the suspension changes below it is **3733/4297 exact**, 14470/14484 bytes,
frame `0x198`, 97.39% mnemonic alignment and 914/1148 stack operands at the
original offset. The c2 replay finds 179/205 elements at their original offset.
All 26 previously matching functions in the bike unit still match.

- Counting through the original return at `0x6eb3a3` gives a baseline shape
  difference of 12 at `f964ba8`. Using each variant's own size to read the
  original had counted part of its last call as instructions. `shape.py` now
  gets the original extent from the same helper as `score.py`.
- Both suspension passes copy from the pointer returned by the rotation helper.
  An explicit output vector removes the spill/reload around `0x6e8994` and
  recovers the immediate loop return at `0x6e8b99`. Naming the current
  suspension line gives the two address additions at `0x6e8b2e`. The
  transmission's forward speed uses the existing inline dot product.
- **Four net shape items remain.** Two are extra `fld1` instructions in the
  repeated suspension comparison (around `0x6e815a`) and the rest-lean clamp
  (around `0x6e8592`). The other two come from one matrix access at
  `0x6e8774`. The original multiplies by `[edi+0x10]`. Our build uses the
  address of the same component held across the preceding dot-product call.
  Writing all four suspension comparisons with the literal on the right
  gives three net items, but moves the rest-detection block and drops to
  3693 exact instructions.
- The register trace assigns `&matrix->up` to EBX across the call at
  `0x6e873a`. Its temporary `t8271` has priority 22, with contributions of
  12 before the call and 10 in the force block. The next experiment is to
  inspect where c2 first reuses that address for the X component. Changing
  the pointer spelling or dot-product prototype retained the address or
  introduced a matrix reload. For allocation, the slot replay ranks
  the suspension index and the temporary at its loop header first. The best
  single simulated edit places three more elements at the original offset.
  `c2.py colours --elem` now reports the colours actually visited and only
  the members present at that visit.

## 2026-11-30 CBike::ProcessControl (0x6e7b10): staged matching

Method and patterns: `docs/matching-patterns.md`, "Big functions: fix shape before allocation".
State at `b2fdd10`+: size 14461 (orig 14484), frame 0x198 (exact, 33 colours T=413),
slots 79.3% (171/198 at orig), exact 3625 of 4297, full 90.83%, mnem 96.94%.
The order-free shape diff is ~14 (body items).
Completed in this pass:
- **Slots (rear-axle `right`):** splitting `right` between the first front pass and the rear pass
  *while keeping* the original `CVector right = m_matrix->right;` in the rear pass dropped each
  vector below `rearLocal`'s 11 packer uses without changing shape: size 14562 -> 14534, slots
  41.8% -> 63.3% (134/196 -> 145/198 at orig), exact 3221 -> 3426 (`e47ad17`).
- **Shape 0x6e8467:** `unsigned char tilt = bikeFlags >> 4;` before `motionFlags &= 0xde;` with
  `(tilt & 1)` in both `if`s stops `dop2_PreLowerGlobalOpts` from threading the second test while
  CSE still shares the masked bit in `cl`: shape diff 25 -> 23, exact 3426 -> 3432 (+6/-0) (`e114e64`).
- **Shape 0x6e9167:** binding `CVector& groundNormal = m_groundNormal;` after the contact loop
  (using `m_groundNormal` directly inside the loop) recovers `0x6e9140` / `0x6e9167` (`mov edi, eax`):
  shape diff 23 -> 22 (4 missing, 18 extra), exact 3432 -> 3435 (+9/-6), full 90.70 -> 90.75 (`77f5676`).
- **Slots (-76/-80 swap, 0x6ea924):** reusing one `float speed` local for both `MagnitudeSqrInline()`
  and `sqrtf()` in the pad-rumble block matches `[ebp-0x4c]` at `0x6ea924..0x6eaa11`, swapping the
  -76/-80 colours: slots 63.3% -> 67.7% (145/198 -> 157/198 at orig), exact 3435 -> 3485 (+50/-0) (`40cf5e3`).
- **Slots (-84/-88 tie, 0x6ea35e):** sharing one `float weight` local across the three post-wheel
  `pow()` branches matches `[ebp-0x54]` at `0x6ea35e`/`0x6ea3b5`/`0x6ea5ba`, raising that colour
  from 23 to 29 uses and breaking the key-5750 tie: slots 67.7% -> 71.1% (157/198 -> 166/196 at orig),
  exact 3485 -> 3539 (+75/-21), full 90.75 -> 90.94 (`4235437`).
- **Shape 0x6e8264 (`averagedTurn`):** passing `CBikeVectorC(x, y, z)` directly to `DivideVectorV_4102e0`
  instead of staging through `point` removes 6 extra `mov`s: shape diff 22 -> 16 (4 missing, 12 extra),
  size 14534 -> 14502 (-32 bytes), bytes 22.05% -> 27.35%, exact 3539 -> 3545 (+14/-8), slots 71.2% (`dc8f902`).
- **Slots + shape (`axles[2]` + address-taken `forwardSpeed` + inline `surfaceAdhesion`, `d5c73ab`):**
  `CVector axles[2]` puts `_event` (24B) with `axles[2]` and `_springForce` (16B) alone at `-376`,
  matching `-360`/`-376`/`-420` and eliminating the `+36`-byte disp32 drift at `0x6e7f72..0x6e809b`;
  address-taken `float forwardSpeed` (`0x6e9061: lea ecx,[ebp-0x9c]`) creates the 16th 4-byte colour;
  inlining `GetAdhesiveLimit(&trialPoint)` (`0x6e9611..0x6e9643`) drops `_model` to 56 uses and removes
  the extra `fst`/`fld` pair: size 14502 -> 14468, slots 71.2% -> 74.8% (167/197), exact 3545 -> 3572.
- **Slots (per-pass `forward` + scoped `turnCentre` + late `point`, `b2fdd10`):**
  putting `_forward` at `-100` (`[ebp-0x64]`), `_centre` at `-152`, `_point` at `-204`, and
  `_wheelSpeed`/`_damping` below `_forward`: slots 74.8% -> 79.1% (172/199), exact 3572 -> 3619,
  mnem 96.70% -> 96.98%.
- **Slots (reuse `steeringScale` for steering `adhesion`, `0x6e9645`):** matches `[ebp-0x14]` at
  `0x6e9645..0x6e967e` and drops `_collisionData`'s colour from 20 to 16 uses: slots 79.1% -> 79.3%,
  exact 3619 -> 3625 (+21/-15), size 14449 -> 14461.

Open:
- **Slots (~27 of 198 remaining):** `-16`..`-100`, `_centre` (`-152`), `_point` (`-204`), `_axis`
  (`-360`), `_springForce` (`-376`), `_trialPoint` (`-420`), and `_forwardSpeed`/`_maxDistance`/`_rightDelta`
  now match. Remaining slot diffs: `[ebp-0x68]` (2 vs 12 refs) and `[ebp-0x6c]` (`_rearGrip`, 10 vs 18 refs)
  still sit below `_rest` (`-105` vs `-109`), shifting `_damping`/`_i`/`_grip`/`_flags`/`_drive`/`_axles`
  by +4/+8 bytes; plus `_points` (18) vs `_speed` (19).
- **Registers / x87 / layout:** `regmap` shows `_collisionData` in `ebx` (wants `edi`), `t7328` in
  `eax` (wants `esi`), `0x6e872f` (`&matrix->up`), and 20 paired operand-order swaps (`150/170` match).

## 2026-11-27 unskipped intro control handoff

A New Game replay with `./next --timeout 240` used Enter only in the menus.
It reached train control at 119 s, completed the scripted police ride, and
passed the player-control handoff at `INTRO +0x1a1e` around 206 s. The pad
mask was zero and CJ was on foot. A second W press moved him from rest at
`(2252.30, -1261.93, 23.96)` to `(2259.49, -1261.58, 23.97)`.
The next stop was the unwritten script command `0x89e` at `0x47a2f5`, at
224 s. See `/tmp/gta-unskipped-baseline.log` and
`/tmp/gta-unskipped-baseline-control-repeat.log`.

Earlier runs could stop during the intro at the missing vehicle-seat lookup
`0x70dd10`. Its reconstruction matches all 72 bytes. The successful replay
used the preceding executable and did not hit that missing path.

## 2026-11-27 matching work packages

The [fixed matching scope](docs/matching-scope.tsv) contains 3,415 addresses
and starts at 1,164 exact matches. See the
[worker worktree rules and progress command](docs/next-matching-targets.md#fixed-completion-scope).

The first batch using separate worktrees matched 39 previously unstarted
addresses in the fixed scope, raising it to **1,203 / 3,415**. The additions
were 15 animation, 11 streaming, nine Script VM, and four weapon effects.
The adjacent FinishBrain destructor and EAX support getter also match
outside the fixed scope. The integrated scan retained all previous matches.
See `build/matching-scope-batch1.txt`.

The next worktree batch added **107** exact matches in the fixed scope,
raising the return to **1,310 / 3,415**. Front-end, controller, menu and
audio added 38. Script VM and nearby tasks added 25. Animation and math
added 27. Streaming and world queries added 17. The scan retained every
prior match and verified one adjacent function outside the scope. The
remaining scope is 1,030 started but unmatched and 1,075 unstarted.
See `build/matching-scope-batch2.txt`.

After fast-forwarding the prior batch into main at `8283ae6`, the next
worktree batch added **107** in-scope matches, bringing the total to
**1,417 / 3,415**. Rendering added 36, traffic and world logic 27,
pedestrian and vehicle gameplay 25, and references, stats, and pedestrian
decisions 19. Two adjacent function boundaries also matched outside the
scope. The full scan retained every earlier match. The remaining scope is
1,029 started but unmatched and 969 unstarted.
See `build/matching-scope-batch3.txt`.

The fourth worktree batch added **114** in-scope matches, bringing the
total to **1,531 / 3,415**. Camera and controller work added 41,
traffic and Script VM added 30, pedestrian and vehicle gameplay added 28,
and audio, stats, references and text added 15. Four adjacent function
boundaries also matched. The full byte comparison retained every earlier
match. The remaining scope is 1,012 started but unmatched and 872 unstarted.
Both older callers of `0x6040f0` now use the shared declaration with its
original pointer return type.
See `build/matching-scope-batch4.txt`.

The second parallel batch matched five world functions including
`WorldRemove`, four task and event functions including `SetTask` and
`CEventGroup::Add`, six animation helpers, and five streaming functions.
`UpdateCompareFlag` also matches. `RequestModel` and `BlendAnimation`
remain open. The full isolated scan rose from 6,180 to 6,201 matches with
none lost, and the relocation checker verified all 21 additions.

The first parallel batch took separate source packages from
`docs/next-matching-targets.md`. Script VM matched `0x468700`, `0x468bc0` and
`0x469fd0`. Text matched `0x6cd580`, `0x6cd9d0` and `0x6cda20`.
Math matched `0x54cbd0`, `0x5b3380` and `0x5b33f0`. Player lookups matched
`0x560da0` and added the previously unwritten `0x560df0`.

The full scan rose from 6,169 to 6,180 matches with all previous matches
retained. The relocation checker reported no mismatches in the new matches.
The CRT calls it marked unknown use the `memcpy`, `__CIatan` and `__CIsqrt`
targets documented in `docs/binary-facts.md`.

Remaining packages can be assigned by source ownership:

| Package | First targets |
|---|---|
| Script VM | Parameter, variable and text-label helpers |
| Math and player lookups | Remaining math functions, `FindPlayerCoors` and `AllocateMatrix`. Coordinate CMatrix layout edits with the existing branches. |
| World queries and references | Main line-of-sight and vertical-line queries. Keep `RegisterReference` with the CEntity owner. |
| Tasks and events | `ManageTasks` and remaining event group functions |
| Animation and streaming | Separate owners for `BlendAnimation` and `RequestModel` |
| Audio and weapon info | Separate owners for the sound manager and `GetWeaponInfo` |
| Traffic, paths and garages | Separate traffic and path/garage owners. Split original objects before matching mixed units. |
| Large gameplay classes | Separate CPed, CAutomobile and vehicle physics owners. Coordinate edits to shared layouts. |

## 2026-11-26: Boot menu settings and quit

Quit Game now reaches the end of WinMain and the CRT shutdown without a
MISSING or CRASH report. The confirmed run returned 0xd, the final key
message's wParam. The quit confirmation, settings writer, several
shutdown functions, and their static destructors match the original.

With Wine's built-in D3D9, the display replay changed brightness from
0 to 24, turned subtitles on and applied 1024×576. Separate runs
persisted French and rebound an on-foot action to Z. These runs used the
isolated prefix and Documents directory under build/menu-test. The native
DXVK backend repeatedly stalled during or after the fullscreen reset on
this machine. WINEDLLOVERRIDES=d3d9=b selects the tested alternative.

The audio replay changed both volume settings and enabled automatic user
track scanning. A manual scan indexed a test WAV in a nested User Tracks
directory in the isolated profile. The progress dialog, scanner, and
decoder creation are behavioral reconstructions.

## 2026-11-26: Police recording through the train crossing

Run 60 replayed recording 706 to the stop near `(2300.96, -1380.95, 23.57)`
with CJ still inside and the pad mask at `0x20`. It stopped at script case
`0x48fd92` (opcode `0x457`, checks whether the player is targeting a specified
ped). The case now follows the original target comparison and alternate pad
check. The next build also includes exact matches for the event history type
check at `0x4c1bc0` and regional pedestrian model lookup at `0x408000`, both
seen shortly afterward in the original trace. Run 60's watcher and runtime
logs are in `build/exe/cutscene-captures/`.

Run 61 stopped in vehicle mission steering after the same section of the
drive. The dispatcher now handles the branches for steering toward stored
coordinates, a target entity, or the player, and logs the original case
address for any remaining branch. Run 62 stopped earlier at `0x715cf0` in
automobile pre-render. The component tilt routine is now reconstructed.

Run 63 finished recording 706 and advanced to stage 4 of `INTRO` at
`+0xa7e`, replaying recording 707. The car reached
`(2207.02, -1382.62, 23.55)` before a cop ped's go-to task stopped at
`0x636020`. The IK chain blend-out call and its timer update at
`0x656060` are now reconstructed. See `state63-detail.log` and
`gta-intro-run63.log`. CJ was still in the car with the pad mask at
`0x20`.

Run 64 encountered a hand animation during the wait between recordings.
It stopped in texture lookup `0x761cc0`, also used for HUD weapon textures.
That lookup is now reconstructed. The next build also includes train
destruction, bicycle contact cleanup and swept-sphere collision checks,
which the original calls after the leave-car task.

Run 67 passed the IK stop and continued recording 707 to
`(2194.16, -1382.66, 23.55)`, where a script command tried to clone a
standard wander task. The original clone and wander update slots now
resolve to reconstructed code.

Run 68 got to approximately `(2169.74, -1323.20, 23.55)` at 162.6 seconds
of game time while replaying 707. It stopped at the scripted event
validity check `0x4b8390` during civilian processing. CJ was still inside
the car and the pad mask was `0x20`. The check is now reconstructed.
The HUD work adds the radar map tiles, clipping, masking and coordinate
blips called at the first on-foot frame in the original trace.

Run 69 stopped earlier during `PROLOG3` on the in-air task's event-driven
abort slot (`0x6a4530`), which is now reconstructed. The standing and
ordinary movement animation paths and their running stat updates are ready
for the next build.

Run 70 passed the in-air stop and drove recording 707 to
`(2207.76, -1258.91, 23.59)` at 171.3 seconds of game time. It stopped at
the soft collision response `0x55b230`. CJ was still inside with the pad
mask at `0x20`. That response is now reconstructed.

## 2026-11-26: Vehicle repair stop after the arrest

Run 41 passed the ambient conversation stop and reached the vehicle repair
call from the intro script at 122444 ms. It stopped at `0x70c5b0`.
That function now matches the original, along with the engine damage setter
it calls. The run log is `gta-intro-run41.log` in
`build/exe/cutscene-captures/`.

Run 42 stopped earlier in a civilian object's collision event at
`0x4b4500`. The constructor, applicability check and clone now match.
The preceding parallel batch added eight exact matches with all 4971
previous matches retained. Its match report is `intro-parallel-match.log`.
Run 43 passed that event and observed CJ in the police car at `INTRO +0x999`
again. It stopped at `0x5b5a60` while streaming out an object. The render
and LOD transfer is now reconstructed from the original. Run 44 passed
that stop and reached scripted mission-train creation, which calls the
missing train control function `0x708a20`. The SCM places train creation
at `INTRO +0x9ec`, after the command that starts recording 706 at `+0x9cb`.
The watcher missed that script advance between samples.
Its logs are `gta-intro-run44.log` and `state44.log`. The full
`intro-post-parallel-match.log` recorded 4986 matches with none lost from
the earlier 4971. The recorded drive, ejection and control handoff remain
unverified.

Run 45 linked train control and its restriction helper. It observed CJ
in the police car and stopped at `0x63ac00` in a civilian hand-signal task.
Run 46 logged its first train-control call at 125237 ms. The runtime
watcher advanced to `INTRO +0xa7e` and observed the police car move from
`(2431.61, -1254.06, 23.55)` to `(2431.40, -1254.06, 23.55)` with CJ
inside. It stopped at `0x718490` in automobile pre-render. The run and
watcher logs are `gta-intro-run46.log` and `state46.log`. The full match
scan at that checkpoint preserved all 4986 previous matches and found
5001 total.

Run 47 passed the exhaust pre-render routine and reached the vehicle
lights at `0x71be90`. Its full match scan found 5015 exact functions with
all 5001 prior matches retained. The lights and their immediate helpers
are now reconstructed for run 48.

Run 48 passed the lights and stopped at `0x71d740` during automobile
creation. Run 49 passed the upgrade installation and stopped at matrix
rotation `0x5b16b0`. Run 50 passed the rotation and stopped at door
motion `0x6f5ab0`; run 51 includes the reconstructed door routines.
The run 50 full scan found 5040 exact functions and retained all 5037
from run 49.

Run 51 replayed the first few seconds of recording 706 with CJ still
inside. The car moved from `(2431.61, -1254.06, 23.55)` to
`(2370.23, -1261.24, 23.56)`. It then stopped at `0x42ef00` in
nearby traffic AI. Run 52 includes that routine and its road geometry
helpers. The ejection and control handoff remain unverified.

Runs 52 and 54 exited with status 1 during the intro without recording a
game exception. Run 53 instead reached an unimplemented script-event
priority check, now exact at `0x4b8490`. Run 55, with Wine exception
output captured, reached `(2367.72, -1286.45, 23.56)` with CJ in the
car. It then faulted in `CleanUpOldReference` from script task registration.
The crash came from indexing the task records at stride 1 instead of
0x14. The same caller used stride 1 for the 0x40-byte sequence records.
Run 56 includes both stride fixes. See `intro-police-drive.jpg`,
`gta-intro-run55.log`, and `state55.log` for the run 55 checkpoint.

Run 56 passed that crash and reached `(2350.23, -1382.40, 23.55)` with
CJ inside the car. It stopped at `0x615940`, a pedestrian-group
stare response. The original trace reaches dispatcher `0x6177b0` but
does not record this response. The original disassembly dispatches
response `0x5e0` to the same handler as our source. The cause of the
different decision input remains unverified. Run 57 includes the
handler and the pointer validators it needs.

## 2026-11-26: CJ enters the police car after the arrest

The rebuilt game finishes `PROLOG3`, loads both car recordings, and streams
the next scene. A read-only runtime trace saw `INTRO +0x999`, with CJ in
the police car at the start of the route. That run stopped at vehicle AI
`0x43a050`, before the script starts recording 706 at `INTRO +0x9cb`.
The run and controller trace are `gta-intro-run33.log` and
`state33-detail.log` in `build/exe/cutscene-captures/`.

The crash at the arrest fade-out came from interpreting the checker's
`this` as the car in `0x468750`. The original takes the car as the stack
argument and returns a bool. Subsequent stops exposed missing car statistics,
collision and IPL availability checks, and ambient conversation cleanup.

## 2026-11-26: Taxi stop and arrest play through

New Game renders the airport, the taxi stop, and the arrest in `PROLOG3`. The
rebuild then ends `PROLOG3`, loads car recordings 706 and 707, and reaches the
following scene load in the `INTRO` script. See `intro-police-stop.png`,
`intro-arrest.png`, and `intro-through-prolog3.log` in
`build/exe/cutscene-captures/`.

The `CPhysical` constructor now allocates a retained matrix, as verified at
`0x55322e` in the original. The recyclable allocation had let the arrest scene
evict CJ's transform before `CPed::UpdateHeadingAndLean` used it. This pass also
reconstructed car-recording decoding, streaming eviction, and the model and
animation teardown needed during the scene change.

The normal intro control handoff is `SET_PLAYER_CONTROL true` at `main.scm`
file offset `0x44c01` (mission `INTRO` +`0x1a1e`). The game briefly clears
the pad mask when `PROLOG3` ends, before the scripted police ride. Verify the
later handoff and movement after CJ is out of the car. The BMX is spawned
during the intro, before the handoff. Its constructor and suspension setup
are present, and `CBike::ProcessControl` still reports missing wheel-force code at
`0x6e7c15` on the full physics branch.

The match baseline is `prolog1-match.log` (4,933 exact matches).
`intro-verified-match.log` preserved all of them and added 20 exact matches.

## 2026-11-26: Airport prologue plays through

New Game shows the Francis Intl. Airport title, then plays `PROLOG1` with CJ, the
attendant, the suitcase and the taxi animated in the 3D airport scenes. The verified
run entered `FIRST_CUTSCENE_CLEANUP` at 39.680 s and presented 669 frames before
stopping at missing 2D-effects helper `0x729df0` during the following scene.
Screenshots and the run log are in `build/exe/cutscene-captures/`.

The cutscene problems were a forced HUD shim, a missing sorted-entity render callback
at `0x767260`, and incorrect indexing of animation hierarchies. The association builder
at `0x4d8520` stepped through `0xbc6130` using a 0x14-byte view. The actual 0x18-byte
records include a cache link at +0x14. All six `PROLOG1` objects had their intended
models before the fix, but lacked animation associations and shared the scene origin.
The attractor-ped and speech shims listed below still exist.

## 2026-11-25 notes

Read `AGENTS.md` first (map + how to operate), then this file, then `docs/runtime-bugs.md` before
touching the exe. Everything below is committed (last commit: see `git log -1`).

## Where things stand

**Goal:** our own `gta-sa.exe` (src/ + stubs + original data), built by `tools/exe/build.py` and run by
`./next`, follows the original from boot to "CJ rides a BMX". Next visible target: the black airport
title screen ("Francis Intl. Airport", intro text), then the intro cutscene inside the airport.

**Numbers:** `./match` 4924 of 7480 annotated functions MATCH (byte-identical); the rest are
behavioural (written faithfully from the asm, not matched). 20,797 functions in the exe, ~13,200 in game
code. Of the 1,936 game functions the original runs up to 40 s into New Game (`build/trace/coverage.tsv`),
1,931 are written.

**Runs:**
- Boot → menu → New Game → loading → game init → level/scene load → player created → mission script
  running: all work (scripted Enter presses via `GTA_AUTOKEYS`).
- Best run so far (before the last fixes): `FIRST_FRAME` at ~17 s, `FIRST_PRESENT` then **684 frames**
  presented up to 43.6 s. The screen showed only a black top bar and a **grey sky gradient**, no world,
  no text (screenshot `build/exe/first_frames_25s.png`, may be gone: build/ isn't in git).
- After the resolver/settings fixes (109 mislinked globals fixed, settings now load), the run **stops
  earlier, ~14.7–15 s, before FIRST_FRAME**, in population-ped code (latest stops: `0x4b6630`
  CEventChatPartner, then `0x4f0fb0` ped speech, now shimmed). Correct globals opened code paths the
  run never took before.

## Next steps, in priority order

1. **Population peds at game start.** Our run creates ambient peds at attractors around the player at
   game start (`0x633af0 → 0x6337f0 → 0x631fc0`); the original creates none before ~118 s. Each such ped
   pulls in post-118 s code (events, speech, collisions). `0x6337f0` is currently a FORCED shim as a
   workaround. Find the real difference: compare the inputs of `0x6337f0`/`0x630b50` (objects/2dfx found,
   a game-state flag, the clock/time-of-day, population density) with the original. Notes:
   `docs/bringup/integrator.md`.
2. **Drop the HUD shims.** All HUD draws needed for the intro are written now (script texts `0x5985a0`,
   subtitles `0x598790`, help box `0x597b40`, `0x5998d0`, big messages `0x5992a0` and the return-draws of
   `0x59c440`). The non-forced ones are already dropped; remove the FORCED `0x59c440` entry from
   `FORCED_SHIMS`/`SHIMS` in `tools/exe/build.py` too, then run. Expect the title text.
3. **Sky vs airport interior.** The original shows black + title text, then the airport *interior*; we
   drew an outdoor sky. Check area/interior state, the cutscene's area and camera position. Re-check
   after the resolver fix (the time-cycle index and render-list return were among the mislinked globals,
   so the grey sky / missing geometry may already be different).
4. **The fade.** The world only renders when the screen isn't fully faded (`0x517530` reads the fade at
   `CCamera+0xbfc`; see `docs/bringup/cammode.md`). The intro script fades out first; the fade-in comes
   later from the intro (mission cleanup `0x46d390` and `0x46a080` are written now).
5. Missing bottom widescreen border; remaining whole-function stubs and SHIMS list in build.py.

## How to work (what worked)

- **One integrator** runs `./next` in a loop and fixes crashes; everyone else writes code without
  running the game (one window, one Wine prefix, one `build/exe`). The integrator pauses for
  screenshots (`grim` of the game window, only while it is the active window).
- **Work lists from the trace:** `python3 -I tools/trace/run.py` traces the unmodified original (one-shot
  breakpoints) → `build/trace/coverage.tsv` (every function, first-hit ms, ours or not). Write in
  first-hit order. Script opcodes: decode with `tools/scm/` instead of one run per opcode.
- **Before reporting, every agent runs:** full `./match` (no MATCH lost, no LITERAL), `relocs.py`,
  `declcheck.py` (0 dangerous), `vtcheck.py` (0 fatal), `abicheck.py` (0 FATAL),
  `sizecheck.py --cached`, `aliascheck.py`. These caught every runtime bug class we hit
  (`docs/runtime-bugs.md`).
- Parallel agents: ownership by address range, a shared brief (`docs/bringup/brief.md`), Edit tool only
  in shared files, at most 2 return-forks each. Cost note: a full day with 6–10 agents is expensive;
  most value came from the trace-ordered work lists and the static checks.

## Files worth knowing

| Path | What |
|---|---|
| `docs/exe-build.md` | build.py, SHIMS/FORCED_SHIMS, MARKS milestones, GTA_AUTOKEYS/GTA_DUMP/GTA_WATCH/GTA_POLL, tracer |
| `docs/runtime-bugs.md` | bug classes in behavioural code, which check catches each, debugging recipe |
| `docs/bringup/` | integrator notes, camera/fade analysis, review findings, brief, slices, progress log (steps 1–99) |
| `tools/exe/build.py` | SHIMS (line ~70), CRT_MANUAL, MARKS |
| `tools/scm/` | main.scm decoders and opcode lists (scratch-grade; fix hard-coded paths) |
| `build/trace/coverage.tsv` | regenerate with `tools/trace/run.py` if build/ was wiped (~5 min, needs the game window focused) |

## Known risks

- ~2,500 behavioural functions have never run; expect more crashes as the run gets further.
- `src/Scripts/TheScripts.cpp` and `src/menu/unit_586ad0.cpp` were edited by several agents at once; all
  checks pass, but a lost concurrent edit can't be fully ruled out.
- Static initializers: 66 of 455 still skipped (`SKIPPED_INITS` in the run log).

## 2026-12-02 Audio sound/manager cleanup and provisional split

The former `src/Audio/Managers/AESoundManager.cpp` aggregate is split by class ownership:
`Entities/AEScriptAudioEntity.cpp`, `AESmoothFadeThread.cpp`, `AESound.cpp`, and
`Managers/AESoundManager.cpp` (now ~470 lines). These are **provisional source boundaries**;
`units.txt` and `docs/binary-facts.md` record the uncertainty. Script methods continue the
preceding script-entity block; sound and manager methods interleave in the original.

- Removed the aggregate's duplicate placeholder class layouts; sound and manager use the shared
  headers, with named manager arrays/state and a checked 0x8cbc layout. Sound size remains 0x74.
- Named manager queries/cancellation, sound lifetime/position/frequency methods, script event dispatch,
  and the special ambience track method, updating callers. The two manager queries historically
  returning `short` retain that width: widening them regresses matching callers at 0x4e74a0/0x4ed9e0.
- Renamed CVolumeFader/AEVolumeFader.h to CAESmoothFadeThread/AESmoothFadeThread.h using the reference
  project plus matching behaviour/layout. Preserved the thread callback's original cdecl convention.
- Added 30 sound getters/flag tests/update helper found in the original; 17 new MATCHes. The
  0x4fb230 function updates frequency when variance is zero; it is not a variance getter.
- Existing 33 aggregate MATCHes all retained; 50/84 annotated functions now match across the four
  files. Full run plus focused corrections: 8779/14206, no prior MATCH lost. Full relocation audit:
  0 mismatches (1906 unknown globally). Declaration audit: 1971 dangerous findings globally,
  none at changed sound/fade addresses. Logs/scripts/backups: build/audio-manager-cleanup/.
- Superseded by the later this-offset cleanup: matching cancellation loops now use typed array
  walks. Integer bit copies in sound methods are intentional for code generation.
- Still unfinished: script dispatcher fields/helpers and event constants, the remaining legacy
  aliases in AESound.h and other units, and original object ownership (particularly sound/manager
  inline emissions). Missing original methods/constructors remain to inventory fully. Do not mark
  these units done. Changes have not been committed.

## 2026-12-02 Audio file/class ownership cleanup (after commit 6663974)

**Current changes are uncommitted.** Commit `6663974` contains the preceding sound-manager cleanup.
This pass removes all eight `src/Audio/**/unit_*.cpp` files and nine root-level audio continuation
files (17 removed source files total). No addressed functions disappeared from the removed files.

- Named/folded explosion, fire, frontend, global weapon, ped, speech, ped weapon, police scanner,
  script, vehicle, weather, water-cannon and door code into their class sources. Extracted
  `Loaders/AEMP3BankLoader.cpp`, `Loaders/AEMP3TrackLoader.cpp`, `Managers/AEAmbienceTrackManager.cpp`,
  `Managers/AECutsceneTrackManager.cpp`, `AEUserTracks.cpp`, `AudioInitialise.cpp`, and
  `AudioMemoryHooks.cpp`. The FX project-loading tail of old `unit_5d4090.cpp` is now
  `src/Fx/FxProjectLoading.cpp`. Root `unit_4d9422.cpp` retains its animation code.
- These are provisional class/behaviour groupings, **not proven original object boundaries**.
  `units.txt` and `docs/binary-facts.md` describe the evidence and exceptions for inline emissions.
- Removed audio-owned `CUnk` definitions by separating their actual owners. Shared headers now
  cover fire (0x88), speech slots (0x1c), frontend state, mission slots (0x20), ambience (0x2c),
  cutscene playback (0x30), streams, user-track/vector state and the actual sound/engine classes.
  Remaining `CUnk` references in Audio are imported task/intelligence types outside this pass.
- The user-track play-mode getter is a byte (including 2), not bool. Scan/filename/shutdown
  methods are on CUserTracks; removed the duplicate scan-object class. Removed a remaining
  `int` bank-slot-query declaration and an ambience free-function declaration of an engine method.
- Corrected two underestimated layouts: collision audio is 0x1978 (300*0x14 records from +0x208),
  pedless speech is 0x118 (+0x114 is cleared). Removed equivalent engine padding; engine remains
  0x1fd8 and all subsequent member offsets are unchanged. Fresh compiler size probes confirmed
  every changed layout. The full cached sizecheck was stopped after several minutes; do not
  treat its incomplete report as a successful global size audit. Probe results: runtime.log.
- CAudioVectorArray is explicitly a provisional view name: packed vectors and X/Y/Z accessors
  are proved, original owner type is not. Allocation callbacks are RenderWare-backed and zero
  memory; the host library remains unidentified. Template helper names describe behaviour.
- Full ./match: **8779/14206**, no prior MATCH lost. Focused checks after the final declaration
  corrections also lose no matches. Full relocs: **0 mismatches**, 1916 unknown globally.
  declcheck: **1970 dangerous** globally (was 1971 before this pass). Vtables: **15 fatal**, down
  from 18: frontend, global weapon and collision now emit their correct callback slots.
  ABI: **44 fatal**, unchanged globally; none in Audio or the extracted FX loader. Alias audit:
  **11 WRITE**, all outside Audio (including two D3D pool findings compared with the earlier
  9-WRITE report); no Audio WRITE finding. These global audits still exit nonzero.
- Scratch/backups/scripts/logs and explicit task-path list: `build/audio-units-cleanup/`.
  `baseline.json` + `after-final.json`/`after-corrections.json` retain masked code by address;
  `focused-final.log`, `corrections.log`, `match-all.log`, `relocs.log`, `declcheck-final.log`,
  `vtcheck.log`, `abicheck.log`, `aliascheck.log`, `runtime.log` contain verification.
- Remaining cleanup: address-named globals/functions/fields in the newly separated bodies;
  transitional aliases and scalar pointer views in older headers; provisional FX class views;
  original object boundaries. Do not mark the behavioural/WIP units done. Avoid repeating the
  slow global size/alias scans during each naming iteration: bulk first, focused verification,
  one final broad check. Non-audio dirty declaration repairs belong to the other work in this tree.


### Finished audio files: remove raw this-offset access (2026-12-02, uncommitted)

- Scoped sweep of the previously cleaned engine, decoders, stream thread, channels, hardware,
  sound, fader and sound manager. AudioEngine cutscene/beat preload methods use named members;
  collision Service/Reset use the shared 0x14 collision record and named pool/return fields.
- Sound-manager cancellation now uses indexed CAESound references, including both previously
  matching functions. Matching requires forming the physical-entity reference-slot address before
  testing the predicate and retaining the unsigned-short flags view. Removed the unaddressed
  SoundFromEntitySlot helper. No annotated function or vtable slot was removed.
- User extended scope to AudioInitialise.cpp. Removed its AB/AW/AD/AF offset macros and raw
  this casts. Hardware allocation, radio/ambience/cutscene/frontend/sound-manager/mission-slot
  initialisation and the engine startup sequence now use shared members. Speech slots use the
  existing shared type; scalar globals have individual addressed declarations, reusing existing
  declarations where available. Fresh renamed entity bodies remain outside this pass.
- Completed the radio settings (0x3c), saved station state (0x2c), and manager (0x370) layout from
  the reference project, corroborated against v3.0 stores. Preserved existing halfword views in
  older radio methods; those behavioural oddities have not been reinterpreted. The engine handle
  at +4 is a full int (initialisation writes a dword); its pre-existing halfword getter use remains
  explicitly narrowed. Engine size and following offsets are unchanged.
- Remaining matching accommodation: 0x5d4ad0's collision-pool initialiser still has a byte cursor
  **inside the records**, starting at the named EntityB member. Typed-record variants change the
  induction base and/or combine the two byte stores. Retained the prior MATCH with an explicit
  comment; this is not a claim that every byte cursor in Audio has been eliminated.
- Focused verification covers 278 addressed functions / 198 MATCHes, no prior MATCH lost.
  Fresh field-offset/size probes pass; vtables and addressed function symbols are unchanged.
  Matching-function relocations have no mismatches; changed nonmatching methods have no ABI
  fatal findings. Frame warnings in radio/speech/mission initialisers concern scalar locals only.
  Full-match results and detailed counts are in build/audio-this-cleanup/; no slow global
  size/alias/declaration scans were repeated for this pass. Unrelated dirty work is untouched.
- Final whole-tree run: **8781/14206**, no prior MATCH lost versus the pre-pass log
  (sound-manager and frontend initialisation now match). Focused results are unchanged after
  moving the cutscene initialiser into address order. Relocations: 571 OK, 29 unknown CRT/library
  operands across the 198 matching functions; zero mismatches.

## Matches given up for typed source (to win back)

Rule (owner, 2026-12-06): a matched function may lose its match when the only cause is a strict source
improvement: a raw offset, a byte-pointer walk or a cast became a named field or a real type, with the same
behaviour. Raw offset forms are not plausible retail source. Each function below matched with the old form
(see `git log -S` on its address for the form that matched); the typed form is the one to make match.

| Address | Now | File |
|---|---|---|
| `0x41e2d0` | 98.4% | `src/Collision/unit_41b0e0.cpp` |
| `0x43ec60` | 99.1% | `src/unit_43c620.cpp` |
| `0x44c100` | 20.6% | `src/unit_44a000.cpp` |
| `0x44c1b0` | 36.4% | `src/unit_44a000.cpp` |
| `0x450740` | 80.6% | `src/unit_44a000.cpp` |
| `0x4507a0` | 33.3% | `src/unit_44a000.cpp` |
| `0x45d000` | 83.3% | `src/unit_458e20.cpp` |
| `0x45dd00` | 48.0% | `src/unit_458e20.cpp` |
| `0x46ad60` | 34.4% | `src/unit_46ad39.cpp` |
| `0x46f930` | 79.7% | `src/Tasks/TaskTypes/unit_46f3a0.cpp` |
| `0x476180` | 85.7% | `src/unit_4756df.cpp` |
| `0x479fe0` | 69.1% | `src/Tasks/TaskTypes/TaskSimpleSetCharIgnoreWeaponRangeFlag.cpp` |
| `0x486570` | 27.5% | `src/Scripts/TheScripts.cpp` |
| `0x488ea0` | 30.8% | `src/Scripts/TheScripts.cpp` |
| `0x4d04f0` | 75.2% | `src/unit_4ce300.cpp` |
| `0x4e0670` | 25.0% | `src/unit_4d9422.cpp` |
| `0x4e07c0` | 22.2% | `src/unit_4d9422.cpp` |
| `0x4e08b0` | 63.3% | `src/unit_4d9422.cpp` |
| `0x4ef8c0` | 81.0% | `src/Audio/Entities/AEPedSpeechAudioEntity.cpp` |
| `0x549b00` | 92.7% | `src/unit_5483f0.cpp` |
| `0x5b8490` | 94.4% | `src/Entity/Object/Object.cpp` |
| `0x5bb430` | 23.9% | `src/Plant/ProcObjectMan.cpp` |
| `0x5d4ad0` | 60.6% | `src/Audio/AudioInitialise.cpp` |
| `0x603fc0` | 45.3% | `src/Entity/Ped/Ped.cpp` |
| `0x6cb810` | 91.6% | `src/unit_6cb669.cpp` |
| `0x6cb870` | 85.7% | `src/unit_6cb669.cpp` |
| `0x6cc7a0` | 92.7% | `src/unit_6cb669.cpp` |
| `0x6cc7e0` | 85.2% | `src/unit_6cb669.cpp` |
| `0x6e7b10` | 30.4% | `src/unit_6e3ee0.cpp` |
| `0x763530` | 12.4% | `src/app/app_light.cpp` |
| `0x76cc60` | 57.7% | `src/unit_768cb0.cpp` |
| `0x5f2880` | 23.1% | `src/render/unit_5f1820.cpp` |
| `0x5f29f0` | 37.9% | `src/render/unit_5f1820.cpp` |
| `0x5f3670` | 37.9% | `src/render/unit_5f1820.cpp` |
| `0x5f45a0` | 37.9% | `src/render/unit_5f1820.cpp` |
| `0x5f4700` | 34.5% | `src/render/unit_5f1820.cpp` |
