# Ped and Pedless speech source ownership

Investigation: 2026-12-11. Recommendation: retain the current nontrivial
implementations in `src/Audio/Entities/AEPedSpeechAudioEntity.cpp` for now.
The five trivial Pedless overrides can be header-defined without changing the
checked code. Constructor visibility constrains a split, but neither a failed
split nor interleaving proves the original object ownership.

## Native observations

The original executable has SHA-256
`15e3cfedba9a841df67d8194e7249afb493b0e10d6138fb8ebab2c136e543efb`.
The complete `0x4ee150–0x4f1c70` range was disassembled, not just the functions
present in Ghidra's function list. Pedless methods occupy two islands inside
the Ped speech methods:

| Addresses | Definitions |
| --- | --- |
| `0x4efc30`, `0x4efd50` | Pedless `UpdateParameters`, `Initialise` |
| `0x4efe20–0x4f0fb0` (entry points) | Ped speech methods, including its constructor at `0x4efed0` |
| `0x4f1230–0x4f1570` (entry points) | Pedless constructor, five small overrides, `AddSayEvent`, `Terminate`, `PlayLoadedSound` |
| `0x4f1760`, `0x4f1af0`, `0x4f1c60` | Ped speech `AddSayEvent`, `Initialise`, `CanPedHoldConversation` |

Thus a simple boundary between two contiguous, class-specific objects does not
explain the method order. Inline/COMDAT emissions could explain exceptions, so
interleaving alone is not proof of one object.

The Pedless constructor at `0x4f1230` is **101 bytes**, has no calls, and contains
the Ped speech constructor's initialization stores. Its two absolute relocation
operands are the `-100.0f` constant at `0x8a36b8` and the Pedless vtable at
`0x8a8fc4`. The base vtable store is eliminated.

By contrast, `CPed::CPed` at `0x6044a0` constructs its speech member at `+0x294`
with a direct call at **`0x604530 → 0x4efed0`**. `CAudioEngine::CAudioEngine` at
`0x513890` constructs its Pedless member at `+0x1e38` with a direct call at
**`0x513931 → 0x4f1230`**. A scan of direct-call encodings across game code found
these as the only candidates for calls to those two constructors; both were
verified in disassembly. This does not inventory indirect calls.

This visibility pattern supports an out-of-line base constructor available to
the Pedless definition in its own compilation unit, rather than a constructor
generally supplied inline in the public header. Inlining remains a compiler
decision, so the outside call alone cannot exclude a header definition.

## Controlled compiler probes

Private source copies were compiled with the repository's normal MSVC flags
(`/O2 /Oy- /Gy /EHsc /GS-`), without changing project sources or shared objects.
The captured speech source remained unchanged during the probes.

| Probe | Pedless constructor size | Matches native constructor |
| --- | ---: | --- |
| Current combined speech unit | 101 | Yes |
| Separate file including the current public header, defining only the empty Pedless constructor | 18 | No: calls the base constructor |
| Separate probe with the base constructor definition also visible | 101 | Yes |

The match comparison masks relocation operands in the usual way; their symbolic
targets were also inspected. The matching probes reference `__real@c2c80000`
and `??_7CAEPedlessSpeechAudioEntity@@6B@` at offsets `+0x2` and `+0x60`,
consistent with the native operands above. The separate probe instead has a
REL32 relocation to `??0CAEPedSpeechAudioEntity@@QAE@XZ` at `+0x4` and a vtable
relocation at `+0xa`.

These probes establish that a straightforward move breaks an existing match.
They also demonstrate the remaining alternative: a split can match if the base
constructor's implementation is exposed to the Pedless unit. The experiment
does not prove where the original implementation was written.

## Corroboration and limits

The existing object-boundary heuristic proposes no boundary inside this speech
cluster. For example, references to the speech slots at `0xbf1258` bridge
`0x4ee340–0x4f1570`, and slot member `0xbf126c` bridges
`0x4ee7d0–0x4f1760`. These are shared globals and can legitimately be referenced
from different objects; the heuristic is corroboration, not independent proof.
Adjacent base/derived vtables at `0x8a8fa0` and `0x8a8fc4` likewise do not prove
object ownership.

`../gta-reversed` separates the classes, but it reconstructs another executable
version and its file organization is not evidence of Steam's original objects.

The constructor-only experiment tests our current declaration-only headers;
its failure should not be treated as evidence against every header-based split.
The broader header experiments below test that alternative and its callers.

## Header arrangements tested

The reference project's actual layout is more specific than simply splitting
each class into its own file:

- `AEPedlessSpeechAudioEntity.h` defines the defaulted Pedless constructor and
  destructor, plus five trivial overrides: `AddScriptSayEvent`,
  `GetAllocatedVoice`, `WillPedChatAboutTopic`, `GetPedType`, and
  `IsPedFemaleForAudio`.
- `AEPedSpeechAudioEntity.h` only declares its two constructors; their bodies
  remain in the `.cpp`.
- Shared `I_AddSayEvent`, `I_UpdateParameters`, and `I_PlayLoadedSound` templates
  also remain in the base `.cpp`, with explicit Pedless instantiations. A comment
  at line 1224 explains that a cyclic dependency with `CPed` prevents putting
  their definitions in the header.

Private copies of all current `src/` and `include/` inputs were frozen for the
following trials. Speech, AudioEngine and Ped were compiled in each arrangement;
the split variant additionally compiled a separate Pedless source. All 13
compiles succeeded. No live input changed during the experiment. No production
headers or C++ files were changed.

| Arrangement | Result |
| --- | --- |
| Current code | 242 native matches among 283 annotated functions checked |
| Five trivial overrides defined in the Pedless header; constructors unchanged | All 283 functions retain identical code and symbolic relocations; all 242 matches retained |
| Additionally define the empty Pedless constructor in its header, as the reference does | Three actual native-match losses: Pedless constructor, AudioEngine constructor, AudioEngine initializer |
| Instead expose the base constructor in its header and split the nontrivial Pedless definitions into their own `.cpp` | Pedless constructor matches; `AddSayEvent` loses its match; `CPed` constructor also changes and inlines a base-constructor call the native code makes |

The header-defined Pedless constructor emits an 18-byte wrapper in the engine
object instead of the native 101-byte body. The engine constructor grows from
220 to 232 bytes, and its initializer from 103 to 113 bytes. The base destructor
and five small overrides also change emitting object, but matching copies still
exist; these emission moves are not additional byte mismatches.

With the base constructor header-defined, matching copies of that constructor
are emitted by Ped and Pedless instead of the speech unit. The Pedless
`AddSayEvent` remains 511 bytes but its reused argument slots and instruction
scheduling differ. More significantly, `CPed::CPed` grows from 1489 to 1585
bytes: its original base-constructor call at native `0x604530` becomes inline
initialization. `CPed::CPed` was already non-matching in the baseline, so this
does not appear in the count of lost matches; the missing native call remains
evidence against this particular public-header arrangement.

The safe header candidate is therefore the five trivial overrides. Moving
either constructor into a generally visible header is not a matching solution
as tested. The reference's shared templates are another source organization
choice, not proof of Steam's original unit boundaries. A different source shape
or implementation-header visibility could still permit a split; the trials do
not establish a unique original arrangement.

The five trivial overrides were subsequently moved into the production Pedless
header. Their native-address annotations remain in the speech `.cpp` as
explicit mangled-symbol targets, recording the out-of-line copies emitted with
the unchanged Pedless constructor. Constructor visibility remains unchanged.
The subsequent full audit retained all five matches: 10625/14822 functions
match overall, with no move-attributable losses. Relocation checks found zero
mismatches, declaration checks zero dangerous differences, and vtable/ABI/size/
alias checks no fatal, undersized-layout or write-alias findings. Logs are in
`build/pedless-header-checks/`. The source inputs remained stable during checks.

## Reproducible local evidence

Generated artifacts are under `build/pedless-evidence/`:

- `native.asm`: entire native speech range.
- `ped-ctor-native.asm`, `engine-ctor-native.asm`: outside constructor callers.
- `probe.py`, `probe.json`: compiler experiment and source fingerprint.
- `combined.cpp`, `separate.cpp`, `base-visible.cpp` and corresponding objects.
- `combined-coff.asm`, `separate-coff.asm`: disassembly with symbolic relocations.
- `native-methods.json`, `heuristic-bridges.json`: annotation inventory and heuristic spans.
- `header-probes.py`, `headers/report.json`: frozen-input header trials and all
  per-function results (an absent expected-owner emission requires checking the
  other objects, rather than counting it as a byte mismatch).
- `headers/emissions-summary.json`: cross-object emission lookup and code plus
  symbolic-relocation comparisons, distinguishing moved definitions from losses.

Run `python3 -I build/pedless-evidence/probe.py` to compile the probes again;
`--reuse` analyzes the saved objects. The script captures the current speech
source on each run, so retain `probe.json` when recording a particular result.
