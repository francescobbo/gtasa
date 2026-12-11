# Vehicle audio matching campaign

Stopped at the user's request; no game run or push.

`AEVehicleAudioEntity.cpp` now has **132/155 annotated MATCHes**, up from
**91/155 at the campaign baseline: +41/-0**. All 155 annotations are retained.
The unit remains WIP, with 23 non-MATCH functions and provisional original
object boundaries.

The gains recover native bank-slot narrowing, sound lifetime/cleanup branches,
dummy volume/frequency curves, repeated min/max expressions and float rounding,
world-up dot products, callbacks, radio reloads, horn/siren paths, aircraft and
train playback, damage sounds and engine cancellation. No new inlining barrier
or compiler-flag change was introduced.

Two additional native-behavior repairs remain explicitly non-MATCH:

- `50c2b0 ProcessDummyTrainEngine`: native dot product, clamps, byte flags,
  rounding and NaN selectors. Its 927-byte body differs only in a dead x87 pop
  operand; all 29 relocated operands were independently verified.
- `50da40 ProcessVehicle`: native parameter initialization (including the
  intentionally unwritten ZOverSpeed field), driver predicate and callback
  ordering. The review covers 24 branch sites, ten switch entries and all 43
  native calls. Remaining scheduling/dead-store/alignment differences prevent
  a MATCH claim.

The user's removal of four explicit padding members from
`tVehicleAudioSettings` is retained. The corresponding zero initializer entries
were removed from all 231 records. The emitted table is still 8,316 bytes and
exactly equals the executable's table at `8ab410`.

Verification also caught ten vehicle data values changed to `0.12` by a
concurrent literal cleanup. They are restored to the native `0.1f`. A direct
COFF-versus-PE comparison now verifies all 321 addressed initialized definitions
examined, including the complete settings table. Earlier relocated-constant
cleanup uses short exact float casts and float-rounded subtraction expressions.

The siren's `0.25f` variable is file-static. Its two direct native relocated
references occur in the horn function; no outside users were observed. This
matches the native alias scheduling. The shared configuration header loses only
that variable's obsolete extern declaration.

## Commit isolation and verification

The earlier audio-header split and SurfaceInfos API cleanup remain uncommitted.
The vehicle-only commit was therefore compiled against an isolated copy of
HEAD's headers. It retains the existing shared audio header include, narrows
the legacy integer surface predicates to the native AL tests, and uses the
existing `Func_577270` water-query declaration. This avoids including unrelated
header moves/API renames. All **155 emitted function bodies are identical** to
the frozen working-tree vehicle object, including both retained non-MATCH
repairs. The isolated commit image also reaches **132/155 MATCH** and has
**1,101 verified relocations, zero mismatch or unknown**.

Frozen working-tree checks: **10612/14822 MATCH**, no previous global MATCH
lost; declcheck zero dangerous differences; vtable/ABI checks zero fatal;
aliascheck zero write conflicts; cached sizecheck zero too-small/member/new
findings. The global relocation scan has five constant mismatches outside this
commit (Garages, Camera, Automobile and two HudMessages operands); none is in
the vehicle audio unit. No unrelated source is included in this commit.

Evidence: `build/audio-entities-campaign/vehicle-commit/` contains the isolated
HEAD tree, frozen inputs, per-address results, function-body comparison,
COFF/PE data audit, scoped relocations and broad verification logs. Earlier
function-specific proofs and the remaining work are in `vehicle/`,
`vehicle_resume/`, `vehicle_dispatch/` and the support folders under the same
campaign directory.
