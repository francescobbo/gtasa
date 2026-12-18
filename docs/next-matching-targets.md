# Next matching targets

## Vehicle and player queue

These are follow-up targets, separate from the frozen scope below. Scores
come from the [large function inventory](large-nonmatching.tsv).

| Address | Function | Baseline |
|---|---|---:|
| 0x6d8e40 | CAutomobile::PreRender | 15.4% |
| 0x71be90 | CVehicle::DoVehicleLights | 16.9% |
| 0x436da0 | SteerAICarWithPhysicsFollowPath | 15.6% |
| 0x439140 | SteerAICarWithPhysics_OnlyMission | 20.2% |
| 0x44dfa0 | CGarage::Update | 23.6% |
| 0x5626e0 | CPlayerInfo::Process (player update) | 19.9% |

## Fixed completion scope

[matching-scope.tsv](matching-scope.tsv) lists the **3,415 unique function
addresses** that make up the completion target. It includes the ranked
packages, the world-logic ranges and their listed extensions, the additional
units and classes, and individually named targets. The address set comes
from `build/functions.tsv` and source annotations. Overlapping ranges
contribute each address once.

- `unit_start` points to the owning range in `units.txt` at the freeze.
  Use the current unit map if that range is later split or renamed.
- `original_status` records the main tree before the matching session.
- `freeze_status` records the verified scan for the tree at `26b553d`.
- `match` means `./match` reported an exact byte match with relocations
  masked. Verify relocation targets separately before accepting new matches.
  `started` means the address has a source annotation and remains unmatched.
  `unstarted` means it has no source annotation.

Run `python3 -I tools/matching_scope.py` to see the baselines. To measure
progress, capture a complete `./match` report and pass its path to
`python3 -I tools/matching_scope.py <report>`. The denominator is always
the checked-in address list.

## Worker worktrees

Give each worker its own Git worktree and branch from the same integration
commit. Assign source units by `unit_start` and coordinate ownership before
changing shared headers. Workers compile and verify inside their worktrees.
The integrator merges the verified changes and runs the combined checks.

Keep a real, local `build/` directory in each worktree. Share toolchain
inputs and read-only metadata such as `functions.tsv` and `classes.tsv`.
Keep object files, match reports, relocation outputs and scratch files local
to the worker. When the Wine prefix is shared, only the integrator runs the
game.

## Original ranking

Generated 2026-11-27 from: the original's runtime trace (`build/trace/coverage.tsv`: 4,587 functions the
game runs while booting, loading and playing), the call graph of game code (direct `call`/`jmp` edges),
`units.txt` ranges and a full `./match` of main plus the three agent branches (`match-entity`,
`match-physical`, `match-object`).

Ranking: functions the original **runs** that **don't match yet**, weighted by how many call sites in
**other units** reach them. A helper called from 50 units at boot outranks a large function nobody calls.
Not included: CEntity, CPhysical and CObject (agents are on them), library code (lib/crt/eh rows).

Overall, game code: 13,330 functions; 8,414 started; 5,487 matching (with the agent branches).

## Work packages, most leverage first

| # | Piece | Range (units.txt row) | Funcs | Matched | Key unmatched functions (call sites / calling units) |
|---|---|---|---|---|---|
| 1 | **Script VM core** (`CRunningScript`) | 0x468550–0x46ad39 (row is misnamed `CTaskSimpleFinishBrain`), 0x46ad39–0x46f3a0, dispatchers 0x47a1b1–0x4936b0 | 54 + 19 + 79 | 32% / ? / 25% | `CollectParameters` 0x468fa0 (1316/8, 27%), `GetPointerToScriptVariable` 0x4696d0 (198, 21%), `StoreParameters` 0x4692e0 (161, 31%), `ReadTextLabel` 0x468c50 (147, 18%), `UpdateCompareFlag` 0x48af00 (63, 70%), 0x46ad60 (65, 26%) |
| 2 | **Text** (GXT lookup) | 0x6cb669–0x6cdfd0 | 57 | 22% | text Get 0x6cda20 (1005/28, boot, 39%), `GxtStrncpy` 0x6cb690 (68, boot) |
| 3 | **Vector/matrix math** | 0x5b0b80–0x5b3620 (`Core/unit_5b0b80.cpp`) | 65 | 53% | `CVector::Normalise` 0x5b3380 (467/77, boot, 54%); also `GetATanOfXY` 0x54cbd0 (110/15, in `unit_5483f0.cpp`) |
| 4 | **CPlaceable + player lookups** | 0x5601a0–0x56061a (`Placeable.cpp`), 0x56061a–0x560fe0 (`unit_56061a.cpp`) | 9 + 17 | ? | `AllocateMatrix` 0x560570 (399/45, 55%), `FindPlayerVehicle` 0x560da0 (515/51, boot, 45%), `FindPlayerCoors` 0x560ce0 (299/37), `SetPosn` 0x4259e0 (62/32, 7%, sits in `CarCtrl.cpp`) |
| 5 | **World queries + entity references** | 0x57c2e0–0x585a10 (`World.cpp`, world add/remove), 0x568ca0–0x578960 (`unit_568ca0.cpp`) | 81 + 181 | 19% / 47% | `CEntity::RegisterReference` 0x568e60 (602/120, 24%), `WorldRemove` 0x57c480 (107/40), `IsLineOfSightClear` 0x583820 (110/27, 3.5 KB), `ProcessLineOfSight` 0x584a90 (68, 3.9 KB), `ProcessVerticalLine` 0x5807f0 (67) |
| 6 | **Task manager + events** | 0x6ac4b8–0x6ae120 (`unit_6ac4b8`), CEventGroup 0x4b2a30–0x4b31b9 | 26 + 17 | 34% / ? | `FindTaskByType` 0x6ad8f0 (154/32, **2.7%**), `SetTask` 0x6add10 (87/25), `GetSimplestActiveTask` 0x6adb90 (73, 81%), `CEventGroup::Add` 0x4b2b30 (213/63, 51%) |
| 7 | **Animation blending** | 0x4d9422–0x4e1ae0 (`unit_4d9422.cpp`, likely several objects) | 210 | 39% | `BlendAnimation` 0x4de870 (191/45, 13%) |
| 8 | **Streaming** | 0x4071e0–0x40ff50 (`Streaming.cpp`) | 145 | 42% | `RequestModel` 0x408b00 (149/46, 29%) |
| 9 | **Audio sound manager** | 0x4f86c5–0x4fcb00 (`Audio/Managers/AESoundManager.cpp`) | 54 | 38% | 0x4fbd90 (173/15, boot, 20%), 0x4fba20 (145/15, boot, 17%) |
| 10 | **Weapon info** | 0x775da0–0x7773a0 (`unit_775da0.cpp`) | 14 | ? | `GetWeaponInfo` 0x7771e0 (189/37, 22%) |

### The 0x42aeb0–0x493610 stretch: world logic left to itself

1,018 functions (390 KB), 63% started, 33% matched; 352 of them run while booting and playing. Three big
gray/orange blocks, each central to the running game (descriptions are units.txt's, from behaviour):

| Range | Funcs | Code | Matched | Run by game | What |
|---|---|---|---|---|---|
| 0x427520–0x439140 | 58 | 55 KB | **1%** | 29 | car generation, path steering, road-link search, obstacle avoidance |
| 0x439140–0x43c620 | 29 | 10 KB | 13% | 5 | vehicle AI inputs, mission steering |
| 0x43c620–0x43f700 | 32 | 11 KB | 31% | 20 | scripted pedestrian conversations |
| 0x443e60–0x44a000 | 74 | 23 KB | 29% | 22 | game-logic state and restriction checks |
| 0x44a000–0x458e20 | 208 | 56 KB | 28% | 67 | garages, then path nodes and traffic-light links (likely 2+ objects: split first) |
| 0x458e20–0x45f3e0 | 82 | 24 KB | 19% | 31 | pickups, car recordings |
| 0x45f3e0–0x464ef0 | 70 | 20 KB | 25% | 15 | (undescribed) |
| 0x468550–0x46ad39 | 59 | 8 KB | 32% | 30 | script VM core (package 1) |
| 0x46ad39–0x46f3a0 | 20 | 16 KB | 35% | 9 | more script engine |
| 0x47a1b1–0x4936b0 | 76 | 94 KB | 22% | 33 | script command dispatchers (the big opcode switches) |

The task/event classes in between (0x440b90–0x4437ab, 0x465600–0x47a1b1, ~250 functions) are the best
covered part (25–66%). Packages, in this order:
- **Script engine**: VM core + the 94 KB of dispatchers (with package 1 above).
- **Traffic AI / car generation**: 0x427520–0x43c620, 65 KB at 1–13%; runs as soon as there is traffic.
- **Paths and garages**: 0x44a000–0x458e20; peds and cars navigate on the path nodes. Split the row into its
  original objects first (`tools/objmap.py`), then match.

Big gameplay classes still far behind (lots of code, runs every frame): **CPed** 69 funcs, 15% matched
(no agent on it); **CAutomobile** 108 funcs, 19%; **vehicle physics** 0x70ad60–0x71fe90 (188 funcs, 17%).

## Units by score (runtime-weighted unmatched work)

| Unit | Funcs | Started | Matched | Run by game (todo/all) | Calls in | KB todo | What |
|---|---|---|---|---|---|---|---|
| unit_5483f0.cpp | 258 | 56% | 33% | 49/110 | 658 | 33 | keyboard capture, front-end render shutdown (mixed) |
| unit_4d9422.cpp | 212 | 76% | 39% | 72/120 | 416 | 27 | clump hierarchy, animation blend |
| unit_516ff4.cpp | 256 | 60% | 33% | 68/112 | 213 | 155 | controller binding labels (mixed) |
| Entity/Vehicle/Vehicle.cpp | 188 | 52% | 17% | 47/68 | 360 | 76 | vehicle physics |
| unit_44a000.cpp | 208 | 66% | 28% | 52/67 | 185 | 53 | garages, path nodes (2+ objects) |
| Streaming.cpp | 145 | 70% | 42% | 41/82 | 400 | 30 | model streaming |
| Audio/Entities/AEVehicleAudioEntity.cpp | 120 | 72% | 31% | 33/38 | 301 | 28 | user tracks, audio |
| unit_568ca0.cpp | 181 | 72% | 47% | 40/103 | 846 | 53 | entity references, stats |
| unit_61bb76 | 109 | 66% | 32% | 35/63 | 215 | 22 | |
| render/unit_5f1820.cpp | 235 | 64% | 37% | 59/98 | 22 | 26 | custom render pipelines |
| unit_6cb669.cpp | 57 | 71% | 22% | 23/27 | 1203 | 8 | text |
| CPed | 69 | 65% | 15% | 29/37 | 328 | 28 | CPed |
| menu/unit_586ad0.cpp | 155 | 67% | 25% | 50/79 | 56 | 89 | front-end menu |
| World.cpp | 82 | 50% | 19% | 24/36 | 504 | 34 | world add/remove, line of sight |
| CTaskSimpleFinishBrain (=CRunningScript) | 59 | 67% | 32% | 18/30 | 1977 | 8 | script VM core |

Several big rows are "likely 2+ objects" (units.txt notes): before matching one, split it with
`tools/objmap.py`'s boundaries, otherwise same-object inlining won't match.

## How to work (same setup as the CEntity/CPhysical/CObject agents)

- One git worktree + branch per package, with its **own** `build/`: symlinks to the shared inputs, local
  `.obj` files (see how `.claude/worktrees/match-*` are set up), so parallel `./match` runs don't collide.
  `build/drafts/<addr>.c` has Ghidra drafts; `./decomp` shares one Ghidra project (may hit its lock).
- Order inside a package: unstarted functions first, then the near-misses, then the big ones.
- **No class clones**: never define a class/struct in a `.cpp`; before using anything run
  `python3 -I tools/findclass.py <0xaddr|Name>` and grep `0x<addr>` in include/ and src/, reuse the existing
  class, declaration and name; add missing members to the class in its header; a class that exists
  nowhere gets one `include/unk/CUnk_<addr>.h`.
- **Names need evidence** (RTTI, strings, real APIs, behaviour with a comment), never from memory of other
  projects.
- Checks before each commit: `./match <addr>`; `python3 -I tools/rename.py --baseline` once, `--verify`
  after (nothing else may change; yours may only improve); `python3 -I tools/clangdb.py --check`;
  `python3 -I tools/relocs.py`; `python3 -I tools/declcheck.py`.
- Known project-wide facts from today: `CMatrix` has a real out-of-line destructor (0x5b1130, on
  match-entity / match-object); inlining `CVector` operators globally makes 14 functions worse (callers use
  them out of line). Patterns: `docs/matching-patterns.md`.
