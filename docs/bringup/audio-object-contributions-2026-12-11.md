# Audio object-contribution audit (2026-12-11)

This pass addresses source/emission structure rather than recovering more function
matches. Scope: startup 5d4090–5d4d60, sound/manager 4fad00–4fcb00, two displaced
sound setters, selected Audio data, and the executable builder's initializer path.
It does not establish a complete original object map for Audio.

Evidence is in `build/audio-object-audit/`: original disassemblies, 131 direct calls
from the startup/sound ranges, candidate xrefs from all ordinary game code,
baseline objects, scratch combined objects, trial source and compilation results.

## Changes supported by emission tests

- CAESoundChannelSlot's empty constructor and destructor now live inline in its
  shared header. Startup and sound-manager sources annotate the emitted copies.
  Previously the startup object emitted an 86-byte vector deleting destructor,
  calling the external empty slot destructor; the manager emitted an 81-byte
  version with that call inlined. The manager's version matches native 4fb2e0.
  Different generated COMDAT bodies are not by themselves a C++ error: selection
  matters. Shared body visibility removes the extra empty-destructor call. The
  startup copy is now 81 bytes too, but its array deallocator relocation still
  differs from the manager's scalar deallocator; see the selection finding below.
- CAESound::SetSpeedVariance and SetRollOffFactor are inline header definitions.
  Fire's existing stores now call the former and global weapon's stores call the
  latter. Their copy annotations moved from AESound.cpp to those emitting units:
  4e7a40 and 4e9a60 respectively. No forced references, wrappers or new globals.
  Neither address has an incoming direct call/jump in ordinary game code
  (403d60–77d704); this bounded search does not cover indirect references or EH.

## Startup: preserve native calls, ownership still unresolved

Native engine startup calls LoadPedAudioBanks at 5d4cd6 and scanner initialization
at 5d4d1d. Combining their present definitions with startup in a scratch object
removes both calls and expands the engine body from 501 to 561 bytes. Retain the
separation. Comments now state this evidence without claiming an original filename.

Small startup routines are plausible header emissions: cutscene and ambience
initialization have no direct incoming calls/jumps in ordinary game code, and
AllocateChannels has only the dynamic-count call at 5d44f4. Engine startup contains
their operations inline. A scratch trial put their existing definitions in the
headers and replaced the hand-expanded engine code with calls. The standalone
copies kept their previous match status, but the engine body changed from 501
bytes / 78.4% to 496 / 53.8%. Trial rejected for now; source saved under
`startup-inline-trial/`. This is evidence that the present manual expansion does
not yet reconstruct the original inline source, not proof of another boundary.

Larger startup methods should not be redistributed by class name solely from this
audit. A retained call can coexist with a visible body when the compiler chooses
not to inline it.

## Sound and manager: merge is unproven

A scratch combined AESound.cpp + AESoundManager.cpp object loses or gains none of
their previously matched annotations. RequestNewSound and Service retain their
current sizes (160 and 2633 bytes) and direct-call target multisets. Thus these
calls do not establish an intervening object boundary. Conversely, successful
combination does not prove one original unit. Keep the current files until the
accessor emissions, symbol ordering, and native contribution boundaries provide
stronger evidence; do not add noinline to manufacture a split.

## Data and final-link obligations

Sampled static initializers in the compiled objects match original data exactly:
mission-bank table (1160 bytes), distance attenuation (5120 bytes), and collision
surface sounds (3120 bytes). This is not a complete Audio data audit. The executable
builder still obtains pinned static initial values from the original data blob,
so correct runtime values there do not validate every source initializer.

The current builder also leaves generated initializers in their objects' own
.CRT$XCU contributions and omits those addresses from the reconstructed original
table. Their execution/link ordering therefore remains a whole-binary blocker
outside these source changes. See docs/exe-build.md, Static initializers, and
tools/exe/build.py:our_initializers / xcu_names construction. Exact final linking
also needs contribution ordering and selected COMDAT/EH/string/RTTI data validated;
function MATCH alone does not cover those.

## Confirmed COMDAT ownership problem in the executable builder

Scanning current Audio objects found two annotated function symbols with differing
definitions in select-any COMDATs (`IMAGE_COMDAT_SELECT_ANY`, selection 2):

| Symbol | Annotated native copy | Other Audio copies | Last linked map's selection |
|---|---|---|---|
| CAEDataStream scalar deleting destructor | 4e6fc0, AEDataStream.cpp, 93 bytes MATCH | 33-byte wrappers in AEUserTracks, AEMP3TrackLoader, AEStreamingDecoder | Audio_AEUserTracks.obj |
| CAESoundChannelSlot vector deleting destructor | 4fb2e0, AESoundManager.cpp, 81 bytes MATCH | startup's 81-byte copy calls array delete (8533b5), manager calls scalar delete (8534bd) | Audio_AudioInitialise.obj |

Evidence: `different-comdats.json`, `channel-slot-emission.json`,
`channel-slot-selection.json`, and the existing `build/exe/gta-sa-decomp.map`
entries for `??_GCAEDataStream@@QAEPAXI@Z` and
`??_ECAESoundChannelSlot@@QAEPAXI@Z`. The map describes the last linked executable,
not a new executable linked or run by this audit.

The builder's localize_duplicates handles strong duplicate definitions, but
explicitly excludes names whose copies are all select-any COMDATs. Thus matching
an annotated owner does not ensure the final linker selects that owner's body.
This needs an annotation-aware selection/discard mechanism (including associated
EH contributions), followed by final map/relocation verification. Simply localizing
every extra inline copy would retain different private callees rather than force
references to the native selected copy. Reordering source files globally is also
insufficient where different symbols require conflicting owner orders.

The subsequent builder pass implemented selection for uniquely annotated owners
and reconstructed .CRT$XCU order. The isolated linked image in
`build/binary-order-fix/exe/` verifies 486 owners and all 456 initializer pointers;
the two Audio helpers' 9 linked relocations also verify. Three ambiguous annotation
cases remain unchanged and explicitly reported. See docs/exe-build.md for current
behavior. The source fixes above alone did not solve these linker obligations.

Final checks and observed emission sizes are recorded in the handoff and scratch
logs. No source merge or startup redistribution was inferred from filenames alone.

Final full-match snapshot: 10616/14822, no previous matches lost. Retained setter,
slot lifetime and canonical helper copies MATCH and pass relocation checks.
Declarations: 0 dangerous; vtables/ABI: 0 fatal; size: 0 too-small/member/new;
alias WRITE: 0. Relocations retain five unrelated pre-existing constant mismatches.
