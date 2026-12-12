# Auditing Audio data and object contributions

Run the read-only checker before trusting executable-builder pinning:

```sh
python3 -I tools/contribcheck.py src/Audio
python3 -I tools/contribcheck.py src/Audio/Hardware/AEAudioChannel.cpp --out build/contribcheck/channel
python3 -I tools/tests/test_contribcheck.py -v
```

The checker uses the project's MSVC flags and `GTA_EXE` convention. It requires the
same toolchain as `match`, plus libclang (discovered through the existing fieldify
loader). `--jobs N` controls compilation/parsing parallelism. It compiles into its
own uniquely named object directory, avoiding the shared `build/match` cache and
the executable builder's data blob. It never rewrites sources or runs the game.

Reports default to `build/contribcheck/audio/`:

| File | Contents |
|---|---|
| `summary.md` | Data counts, differences, annotation-selection issues and changed inputs |
| `data.tsv` | Emitted source globals: storage, exact type size, native address, result |
| `contributions.tsv` | COFF sections: size, alignment, COMDAT selection, association, anchors, unaccounted bytes and candidate content results |
| `report.json` | Detailed differences, pointer evidence, compiler artifacts, unmapped data, input/object/tool/image hashes and private object paths |

The unit of data comparison is the actual i686 source type, including array bounds
and record padding. Sizes are never guessed from the next symbol. Conflicting
extents remain unresolved. COFF BSS and the PE image's virtual tail are read as
zero storage, not as bytes from the object/file header or a neighboring section.
Code-address suffixes on lifetime-anchor placeholders are not storage addresses.
An EH helper's embedded parent-function suffix is not the helper's address either.

Pointer fields are checked against known targets and native relocation presence.
Local labels inside a bounded metadata object can use that object's offsets; two
separate globals sharing one COFF section are not assumed adjacent in the original.
Anonymous strings and compiler data can be compared through observed pointers,
but matching contents alone do not prove their original identity or final folding.

Results mean:

- **MATCH:** declared static bytes, padding and checked relocations agree. For BSS
  this checks only pre-constructor zero storage, not later dynamic initialization.
- **EQUIVALENT:** target contents/constraints agree, but exact identity or placement
  still needs evidence. This does not certify the final linked pointer.
- **UNKNOWN:** missing address/type/target evidence, conflicting extents, or incomplete
  type parsing. No byte-matching claim is made.
- **MISMATCH:** a concrete source-data difference, such as literal bytes, pointer
  identity, relocation presence or required alignment.

Compiler-contribution inventory covers emitted constructors/destructors, deleting
helpers, EH funclets/data, vtables, RTTI, strings and numeric constants. Matching
annotated code provides relocation anchors; matching observed helper code can
extend the graph. Atomic compiler-data contributions get bounded content checks.
These include unselected copies, so candidate differences are not automatically
proof that the final linked executable uses the wrong copy. Unmapped helpers and
unaccounted padding are investigation items, not automatically extra original code.
Section sizes and alignments are facts about our objects, not a recovered native
object map. Source global byte totals count emitted copies, not unique native coverage.

Exit **1** means confirmed source-data differences; **2** means compilation failed,
inputs changed during the audit, or all source-data coverage remains unresolved.
Exit **0** means no confirmed source-data differences, not that every contribution
is mapped or byte-matching. Added/deleted inputs are detected too. If another
editor changes inputs during the run, the report is marked unstable and should be
rerun before relying on aggregate counts. A clean checkout/export is useful for a
repeatable baseline while another session edits the working tree. Compiler/SDK
constants without a project type declaration, and generated registration symbols,
are listed separately in `untyped_data`; their sizes are not guessed.

Function matching, global relocation audits, COMDAT-owner selection, and final
linked layout remain separate checks. This tool exposes source bytes that pinning
previously replaced with original data; it does not remove that build mechanism.
