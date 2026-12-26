# What we know about gta-sa.exe (and how we know it)

## Contents

- [Build, compiler and symbols](#build-compiler-and-symbols)
- [Address space](#address-space)
- [Entry point](#entry-point)
- [Libraries and imports](#libraries-and-imports)
- [Hand-written assembly](#hand-written-assembly)
- [RenderWare](#renderware)
- [CRT](#crt)
- [Object boundaries](#object-boundaries)
- [Startup, save and replay](#startup-save-and-replay)
- [Input, menus and HUD](#input-menus-and-hud)
- [Camera](#camera)
- [Audio](#audio)
- [Peds, tasks and fighting](#peds-tasks-and-fighting)
- [Vehicles](#vehicles)
- [Scripts](#scripts)
- [World, streaming, pools and effects](#world-streaming-pools-and-effects)
- [Vectors, matrices and collision](#vectors-matrices-and-collision)
- [Matching notes (to move to matching-patterns.md)](#matching-notes-to-move-to-matching-patternsmd)

## Build, compiler and symbols

- **Compiler:** MSVC 16.00.40219.01 (VS2010 SP1). Our `.obj` carries `@comp.id` `0x00ab9d1b`
  (prodid 171 = C++, build 40219), the same as 503 objects in the exe's Rich header
  (171 C objects: prodid 170).
- **Flags:** `/O2 /Oy- /Gy /EHsc /GS-`.
  - `/Oy-`: 80–99% of game functions start with `push ebp; mov ebp,esp`.
  - `/EHsc`: dtors set up `fs:0` EH frames. `/GS-`: with `/GS` those frames get a
    `__security_cookie` xor; the original has none (`0x50e040`).
- **No LTCG:** a `/GL` build shows Rich prodid 174/175; the exe has none.
- **Linker:** no identical-function folding (`0x451250` = `0x451270`, both present); no `/OPT:REF`
  (unreferenced functions are linked in).
- **Symbols:** none shipped. PDB path only: `F:\GTASA_PC\sa\sa_pc\sa_PC_fin_d3d9.pdb`.
  ~557 RTTI class names: vtable[-1] → Complete Object Locator → +0xc type descriptor → name at +8.
  Only classes with vtables have RTTI.
- **File names:** there are no `__FILE__` strings. Unit names are inferred from classes.
- Ghidra finds 20,797 functions but misses some reached only by `jmp`/untyped vtables
  (e.g. `0x50e7f0`). Disassemble whole ranges.

### gta-reversed is for another game version

The hook addresses of `../gta-reversed` (`RH_ScopedInstall(Name, 0x...)`) do not belong to this exe
(Steam v3.0). At the same address the hooked name equals our function's name in 12 of 594 cases.
Its source files and folders are a naming hint only when our own class names (RTTI, `Class::` in the
mangled names) agree. Never use its address runs as proof of an object boundary (`tools/grmap.py`
prints them with that warning).

### Float constants that are widened floats

- The double at `0x8a1d10` is widened 0.1f (0.10000000149011612, bytes `000000a09999b93f`).
  Garage-door travel, camera duck blending, tank collision speed checks and script audio
  UpdateParameters use it. It is not 0.12 and not the double literal 0.1.
- The double at `0x8a1fe8` is widened 0.001f (bytes `000000e04d62503f`), used by script audio
  UpdateParameters.
- HUD scaling reads widened 0.3f at `0x8a2248` and 0.7f at `0x8a2270`, not exact double literals.

### EH metadata

`0x6690c0` only enters EH state 0, but its original FuncInfo at `0x902650` retains four states.
The three trailing unwind entries at `0x902638` are all `{-1, NULL}`. `relocs.py` accepts that
unused no-action tail. It still checks the emitted state entries and cleanup targets recursively.
A changed action or other FuncInfo field fails.

## Address space

Link order: game objects → static libraries → CRT → `.text$x`.

| Range | Funcs | What |
|---|---|---|
| `0x401000–0x403d60` | 79 | Aladdin HASP dongle API, unused (`third_party/hasp`); its data is the section `_TEXT_HA`. |
| `0x403d60–0x77d704` | ~15k | Game code (`/Oy-`). Ends with the `WinMain` object (`WinMain` = `0x77ce70`; its start is in [Object boundaries](#object-boundaries)). |
| `0x77d704–0x7986b0` | | **RenderWare 3.6** (static, no frame pointers, calls no imports). |
| `0x799830–0x7f8dd8` | | D3DX (static, `d3dx9.lib`). Its last part, `0x7ef140–0x7f8dd8`, is the SSE/3DNow! maths. |
| `0x7f8dd8–0x804610` | | RenderWare plugins and toolkits. |
| `0x804610–0x81fdd0` | 336 | libpng 1.0.12 and zlib 1.1.3, interleaved: libpng `0x804610–0x813c90` and `0x816200–0x81bfa0`, zlib `0x813c90–0x816200` and `0x81bfa0–0x81fdd0`. Built from `third_party/`. |
| `0x81fdd0–0x840ca0` | | RenderWare toolkits, core and D3D9 driver (engine init `0x8279b0`, raster create `0x82fa80`). |
| `0x840ca0–0x84bd20` | | More RenderWare (see [RenderWare](#renderware)). |
| `0x84bd20–0x84c8a2` | | Import thunks and the DirectInput data-format tables. |
| `0x84c8a2–0x852efd` | | QuickTime static glue (QTMLClient: selector stubs, dispatcher `0x95a34c`). |
| `0x852efd–0x85324b` | | libcpmt (std exception classes). |
| `0x85325f–0x883308` | 1,038 | CRT (`libcmt.lib`), see [CRT](#crt). |
| `0x883308–0x89df32` | 4,471 | `.text$x` EH funclets, generated from game functions. |
| `_rwcseg` `0x89f000` | 9 | RenderWare hand-written x87 assembly (V3d transforms, matrix multiply, FPU control word); `third_party/rw-asm`. |

- **Frame-pointer test:** the share of functions starting with `55 8b ec` per region separates `/Oy-`
  game code from libraries.
- **RTTI clusters:** a class's own vfuncs and ctors cluster in its unit. 1–3 function "class units" are
  usually inline virtuals emitted elsewhere. `CEvent*` = one ~361-function block `0x4b3370–0x4b9905`.
- Data follows the same per-object grouping: unit-local constants sit next to the unit's vtable
  (`44.0` at `0x8ad708`). `__real@` constants are merged across objects.

## Entry point

- PE entry `0x858ea8` = CRT `WinMainCRTStartup` → `__security_init_cookie` (`0x86d940`) → CRT startup
  `0x858d3b`, which calls `WinMain(0x400000, NULL, cmdline, nShow)` at `0x858e50`.
- `WinMain` `0x77ce70` is 2,196 bytes, through `0x77d704` exclusive. Its `ret 0x10` ends at
  `0x77d6da`, followed by two alignment bytes and ten switch entries at `0x77d6dc`. The 2,148 in the
  Ghidra export is short of the full extent. The function contains 106 calls.
- It sets up the window and system settings and loads `gta_sa.set`. Then it runs the message loop
  with a state machine on the global at `0xd19020`:
  0 start → 1 `movies\Logo.mpg` → 2/4 play until key/pad pressed → 3 `GTAtitles(GER).mpg`
  (GER when language is 7 or 12) → 5 game init / front end → 6–9 front end and game loop.
- At `0x77d1c2` it reads and clears bit 0x80 at D3DCAPS9+0xec. In the shipped SDK layout this is
  DeclTypes / D3DDTCAPS_DEC3N, not NumberOfAdaptersInGroup at +0xe8.

## Libraries and imports

- C++ standard library (`libcpmt.lib`): effectively unused (3 functions, also in libcmt).
- Vorbis/Ogg: DLLs next to the exe (`vorbis.dll` = libVorbis I 20030909, likely 1.0.1).
- Windows Media: `wmvcore.dll` loaded dynamically (`0x512720`, handle `0xbfb098`, `WMCreateSyncReader`).
- QuickTime glue `0x84c8a2–0x852efd`: the 697 selector stubs `0x84c8b0–0x8522ba` are byte-equal to
  `QTMLClient.lib` of the QuickTime 7.3 SDK (`ClientToolboxAPI.obj`). The loader (`0x84dc90–0x84dedf` and
  `0x8522c0–0x852efd`: QuickTime.qts, registry) is not in that release, so an older SDK was used.
- QuickTime: loaded via the static glue. `CAEQTDecoder` is Apple's "ConvertMovieSndTrack" sample.
- User Tracks feature (`\User Tracks\`, `sa-utrax.dat`, `.mp3 .wma .ogg .wav .m4a .aac`) is what the
  WMA/QT decoders are for.
- EAX: `CAEAudioHardware::Initialise` calls through IAT slot `0x8a0034` at `0x4e400b`. The PE import
  table identifies eax.dll ordinal 6. The thunk at `0x852be0` jumps through the same slot.
- Other old objects (VC6 / VS2003 / VS2008 builds) are prebuilt third-party libraries.

### D3DX and dinput8

- **D3DX is `d3dx9.lib` of the DirectX 9.0 SDK (December 2002), `0x799830–0x7f8dd8`**, including the
  HLSL compiler/assembler (no shader sources anywhere). `tools/libscan.py` finds 388,477 of its
  395,048 bytes there (60 objects, first `d3dx9shader.obj` at `0x799830`), nothing outside. Setup:
  `docs/setup.md`.
- The SIMD part `0x7ef140–0x7f8dd8` is 14 objects of `d3dx9.lib`:
  - 6 MASM 6.14 objects: `d3dxplane`, `d3dxvec4`, `d3dxvec2`, `d3dxvec3` (`AMDSSE_D3DX…Array@24`),
    `d3dxfloat16` and `amdmath`;
  - C++ objects (Rich product 29, build 9178) with inline assembly: `x3d_quat`, `x3d_matx`,
    `x3d_vec3`, `x3d_vec2`, `x3d_vec4`, `x3d_plane` (`x3d_D3DX…`, `…_K7` for the Athlon variants),
    `d3dxtrigsse`, `d3dxtrigsse2`. That is why they use instructions MASM 6.14 lacks and share
    constants in `.rdata`.
- `g_D3DXFastTable` is the table at `0x94ede0`.
- `dinput8.lib` of the same SDK holds the `c_dfDIMouse2` / `c_dfDIJoystick2` tables in `.text`,
  byte-equal to `0x84bd40` / `0x84bdf0`.

## Hand-written assembly

- 67 VS2010 MASM objects: all appear to be CRT (71 asm functions found from libcmt).
- 9 objects from old MASM (Rich header; tool names from memory, builds are facts): 3 of product id 42
  build 8803 (MASM 6.15, VC6 Processor Pack) and 6 of product id 18 build 8444 (MASM 6.14).

### The MASM 6.14 objects (D3DX)

- The 6 objects of build 8444 are in the D3DX SIMD maths `0x7ef140–0x7f8dd8`
  (see [D3DX and dinput8](#d3dx-and-dinput8)).
- The range has pieces with `int3` linker pads between them, starting `0x7ef140`, `0x7ef200`,
  `0x7ef2c0`, `0x7ef940`, `0x7f6580`, `0x7f8180` (SSE in the first three, 3DNow!/MMX in the last
  three). These pieces are not single objects: the range holds 14.
- Evidence for the MASM objects, tested with both assemblers (`./ml614`, `./ml6`):
  - they start on a 64-byte boundary. A `PAGE` segment gets COFF alignment 64 from MASM 6.14.8444
    and 4096 from 6.15.8803; no other segment alignment of either version exceeds 16;
  - the fill inside is MASM's `ALIGN` fill (`8d a4 24 00 00 00 00`, `8d 9b 00 00 00 00`, `8b ff`,
    `90`), with fills up to 30 bytes: `ALIGN 32`/`64`, which needs a segment aligned that much.
- MASM 6.14 rejects `pswapd`/`pfnacc`/`pfpnacc` and SSE2. Those instructions are in the C++ objects.

### The MASM 6.15 objects and other assembly

- `_rwcseg` (`0x89f000–0x89f451`) is the 3 objects of build 8803, by elimination: it is hand-written
  assembly in 3 to 5 pieces (two `int3` pads; two more routine starts are 4-aligned with no pad), and
  nothing else in the exe is. Both MASM versions assemble it to the same bytes. Reconstructed in
  `third_party/rw-asm` (`./ml6`), all 9 routines MATCH.
- Not MASM: the RenderWare SSE routines `0x841640–0x841eaa` (every function 16-aligned with `nop`
  pads: VC6 compiler output), and `0x7e9000–0x7ef113` (SSE without pads between x87 compiler code;
  not examined further).
- D3DX ends at `0x7f8dd8`; the `nop`-padded RenderWare code starts at `0x7f8de0`.

### Aladdin HASP

- `0x401000–0x403d5f` + the section `_TEXT_HA` is the Aladdin HASP dongle API.
- The objects have no tool id (the Rich header counts 2 such). They are hand-written assembly with
  compiler output inside that came in as `cl /Fa` listings: RSA's MD5 built by Visual C++ 2.0 `/Od`
  (proven: `third_party/hasp/md5.c` MATCHes) and an RC5-shaped cipher built by VC5/VC6 `/O2`.
- Entry `hasp()` = `0x403d07`; nothing in the exe calls it.
- Reconstructed in `third_party/hasp` (`./ml6`, `./cl2`), all 79 routines MATCH. The 66 KB core in
  `_TEXT_HA` (`0xd2a9cf–`) is bytes, not examined.
- Game code starts at `0x403d60`.

## RenderWare

- RW 3.6 is statically linked. 90 `$Id: //RenderWare/RW36Active/rwsdk/<dir>/<file>.c#1 $` strings in
  `.rdata` (`0x8c06cf–0x8e3f67`, e.g. at file offset `0x4be2c8`) give real RW source file names.
- `.rdata` keeps the link order of the objects, like `.text`. So the code that uses the data next to
  an id string belongs to that file or a neighbour. Only some files have data that code refers to, so
  most borders between two files are not known; the order of the files is.
- **RenderWare is in six places** (source files in link order, from the id strings; an address is where a
  file's code is known to start; `tools/units.py` has the ranges):
  1. `0x77d704–0x799830`: rpanisot.c, then the world library: baclump, bageomet, bamateri, bamatlst,
     wrldpipe, baworld, baworobj, balight, d3d9vertexdeclaration (`0x786ad7`), D3D9lights, D3D9pipe
     (`0x78b2ee`), nodeD3D9AtomicAllInOne, d3d9usage, bamesh, bameshop, bapipew,
     nodeD3D9WorldSectorAllInOne, d3d9vertexshader (`0x793e08`), basector, babinwor, native,
     d3d9vertexshaderutils.
  2. `0x7f8dd8–0x804610`: rphanim, hanim/stdkey (`0x7fa5b7`), rpskin, skind3d9plain, bsplit (`0x7fd646`),
     ssematbl (`0x7ff48f`), skind3d9pipesshared, x86matbl, rpuvanim (`0x800ae7`), three stdkey, rtanim,
     rtbmp, uvanim/dict, rtpng (calls libpng).
  3. `0x81fdd0–0x840ca0`: rtquat (`0x820038`), rtslerp, bastream, babinary, bavector, bacamera, baim3d,
     baframe, bamatrix (`0x8267f9`), badevice (engine init `0x8279b0`), batextur, d3d9vertexbuffer,
     d3d9device (`0x82ac0b`), baraster, d3d92drend (`0x830531`), d3d9rendst (`0x831ac6`), d3d9convrt,
     bamemory … im3dpipe, rwstring (`0x83eca9`), bacolor, palquant (`0x83f667`).
     Then `0x840ca0–0x841eb0`: baresamp.c (x87 resampling; `0x840e70–0x8414b4` use its constants) and
     driver/common/ssematml.c (to `0x841eaa`).
  4. `0x841eb0–0x84bd20`: driver/common/cpuext.c (cpuid, `0x841eb0`), nodeD3D9SubmitNoLight (`0x842c15`),
     os/win/osintf, p2renderstate, p2dep, resmem, p2resort, rpmatfx, matfx/effectPipesD3D9 (`0x848c0f`).
  5. `0x8801f0–0x882780`: driver/d3d9/d3d9dxttex.c, among the CRT objects. Its id string `0x8e3f67` is the
     only RenderWare one after the CRT data in `.rdata`, as its code is after the CRT code.
  6. `_rwcseg`, called from the D3D9 driver at `0x82b138`, `0x82b97e` and `0x82d777`.
- The engine global `0xd23664` has 764 uses in `0x81fdd0–0x840ca0`. The last use before the QuickTime
  glue is at `0x84bac7`. It is also used in `0x8801f0–0x882780`.
- `0x84bd20–0x84c8a2` is neither RenderWare nor QuickTime: import thunks and the DirectInput
  data-format tables (`c_dfDI…` records with `GUID_XAxis` …) that dinput8.lib keeps in `.text`.
- Rockstar patched some RW functions into jumps into game code (`0x82a7a0` = `jmp 0x4d3e60`), and
  RW calls game functions back (`0x82fa80` → `0x4d6fd0`).
- Not decompiled: the exe build copies its machine code (`docs/exe-build.md`).

## CRT

- CRT is `libcmt.lib`, same compiler. The table range is `0x85325f–0x883308` (1,038 functions). The
  block really runs `0x85324b` (`type_info::name`) to `0x883317` (`__SEH_epilog4_GS` at `0x883308`,
  before the import thunks). Link, don't decompile.
- `tools/libscan.py` locates 1,012 of the 1,038 (whole member sections, relocation targets as
  evidence): `build/libcmt_hits.txt` (names), `build/libcmt_sections.txt` (byte ranges, 94% of the
  range).

### CRT callees of game code

All rows below are in `build/libcmt_hits.txt` with the same names, except `operator delete[]` and
`__CIatan2`. Those two, and `operator new[]` `0x852ef2` and `__CIfmod` `0x85b71a`,
stay ambiguous from the lib alone: e.g. 40 Concurrency-runtime COMDATs are the same
`jmp operator delete` as `operator delete[]`.

The narrow/wide twins are told apart by their callee chain: `0x856e69` = `fopen`, `0x87df70` =
`_strnicmp`, `0x87e07d` = `_itoa_s`, `0x857cea` = `_strdate` (calls `_strdate_s` `0x857c32`).
`0x856ba5` = `fgetc`, `0x856c99` = `getc` (same bytes; section order in `fgetc.obj`).
`0x4ff310` is a copy of `std::bad_alloc::~bad_alloc` (COMDAT) inside game code.

The rows are identified by masked bytes against `msvc/lib/libcmt.lib` plus what the ambiguous
candidates call, or by the callers inside located libcmt functions:

| Address | Function | Evidence |
|---|---|---|
| `0x8533b5` | `operator delete[]` (`??_V`) | `mov edi,edi; push ebp; mov ebp,esp; pop ebp; jmp ??3` |
| `0x855f40` / `0x856580` | `memcpy` / `memmove` | identical bytes; libcmt functions calling `_memcpy` (6 sites) reach 0x855f40, `_memmove` (3) 0x856580 |
| `0x8533d0` | `strchr` | `_strchr` callers in libcmt reach it |
| `0x8559f4` | `_stricmp` | same bytes as `_wcscoll`; its callee 0x8558fb matches only `___ascii_stricmp` |
| `0x853aab` | `printf` | passes its format at `[ebp+8]` to the formatter at `0x85ebf1`, which reads one byte per format character |
| `0x856e69` | `fopen` | forwards the path, mode and share flag `0x40` to `0x856dad`, which tests the path and mode as byte strings |
| `0x853d40` | `__CIsqrt` | 20-byte `_default` stub shape shared by 6 `_CI*`; the game calls it 842 times and has no `fsqrt`; MSVC 10 compiles `sqrt` to `call __CIsqrt` |
| `0x854700` | `__CIatan` | SSE2 dispatcher jumps to 0x861570 = `__CIatan_pentium4` (unique) |
| `0x858970` | `__CIlog` | dispatcher; the x87 fallback uses `fldln2; fyl2x` (log10 is 0x855090) |
| `0x8547ea` | `__CIatan2` | `mov edx,<descriptor "atan2">; jmp 0x861910` = `__cintrindisp2` (unique) |

Other CRT references, from the established map in `tools/exe/build.py`, `tools/objmap.py` and
`tools/calldiff.py`: scalar delete `0x8534bd`, CxxFrameHandler3 `0x8536ff`, ftol2_sse `0x853e30`,
memcpy `0x855f40`.

## Object boundaries

`python3 -I tools/objmap.py [--eval] [--alpha]` (3 s) → `build/objmap.tsv` (one row per proposed
object: start, end, nfuncs, confidence of its start, evidence, RTTI classes inside). nfuncs
counts Ghidra's functions plus starts after int3 padding. `--eval` checks the known units, `--alpha` the file-name order. Tunables at
the top (`SPAN`, `YSPAN`).

Evidence for a boundary, strongest first: classes.tsv / mangled names, private globals and strings
shared by a stretch of code, `build/objmap.tsv`, address contiguity.

Every section group is laid out in object (link) order, each object's part contiguous. What follows
from it:

- **Works – bridges:** an item referenced only from code within `SPAN` (0x6000) bytes belongs to one
  object, so no boundary lies inside that stretch. Items: `.data`/`.bss`/`.rdata` targets of the
  relocations in each function, callees (+ the callee itself), and each vtable's slots + ctors (main
  cluster only). String literals are merged COMDATs that two objects can share (`MODELS\GTA3.IMG` at
  `0x406c40` and `0x408720`): they count half. Gaps no bridge covers are candidate boundaries; a run of
  them is one boundary, placed by which side the floating functions share items with, else at an RTTI
  class row start, else at the run end (low).
  SPAN sweep: 0x1000 → ~440 runs, 0x6000 → ~250, 0x10000 → ~120; 0x6000 keeps apart all class rows that
  look like different files and merges only same-file families (`CTaskComplexEnterCar*`,
  `CTaskSimpleHitByGun*`).
- **Works – data order:** `.data` and `.bss` are each monotone in link order. Shown by the `.CRT$XCU`
  initializers (table `0x8a03b0–0x8a0ad0`, 456 entries, bodies in `.text$yc` `0x898fa0–`, atexit dtors
  `.text$yd` `0x89d1xx–`): in table order the `.bss` global each writes rises
  `0x95bb00 → 0x9dd0b4 → … → 0xcca0b4`, and the `.data` it reads too. `.data` ends at `0x95bacb`;
  `.bss` follows. Two private items of one lane within `YSPAN` of each other whose address order is
  the reverse of their code order are in the same object (an "inversion" bridge).
- **Works – EH init funclets:** `.text$x` funclets are one COMDAT per function (2,611 int3-padded
  groups, mostly one `__ehhandler` each), so their order equals code order. But the funclets of the 8
  initializers/atexit dtors with EH sit between the funclets of two game functions, i.e. at their
  object's place, after its last function: `0x5a6770|0x5a67e0`, `0x5bb170|0x5bb500` are exact
  uncovered gaps; 7 of 8 agree with the bridges.
- **Doesn't work – padding:** every function is 16-aligned with int3 fill, the same between objects
  (padding-length histogram at high-confidence boundaries = inside objects). `.text$x` padding
  separates functions, not objects.
- **Doesn't work (yet) – `.rdata` first-use order:** merged `__real@`/string COMDATs sit in the first
  object that uses them, but few items are new per object; init→object mapping through "most users of
  the global" is noisy (17 of 130 go backwards, mostly globals like `0xbd6f60` used by many audio
  objects).
- **Known units (`--eval`):** CBuilding, AEDataStream, AEQTDecoder, AEStreamingDecoder,
  AEVorbis/Wave/WMADecoder starts are all proposed boundaries (QT, StreamingDecoder, WMA exact and
  high from data alone; WMA's end exact too); the CEvent block `0x4b3370–0x4b9905` has no uncovered
  inner gap. Ends are usually inside a run of data-less functions (the real end is uncertain there).
- **The WinMain object does not start at `0x77c230`:** 41 bridges (`.bss` `0xd1dcxx`, shared with
  `0x779xxx–0x77b5d0`) cross it. `0x778f60` (EnsureDirectoryExists) is inlined into `0x778fa0`, so both
  are one object. objmap's boundary at `0x778fa0` (low) is wrong: the object starts at or before
  `0x778f60`.
- **Alphabetical file order:** holds within a directory, not across. Audio: CAEAudioChannel …
  CAEWeatherAudioEntity is 20 RTTI rows in case-insensitive order (dropping the leading `C`), also
  CHeli < CMonsterTruck < CPlane < CQuadBike < CTrailer < CTrain, CDummyObject < CHandObject <
  CObject, CCopPed < CEmergencyPed < … < CPed. Overall 55/80 adjacent class rows in order; breaks are
  directory changes and rows named after inline virtuals. A class row in the middle of a floating run
  is cut as its own object on that basis (low).
- objmap proposes 262 objects in game code, start confidence 39 high / 49 medium / 173 low. Example:
  `0x40418d–0x422040` → `0x40418d|0x4045f0 (low)|0x4063e0 (high)|0x4071e0 (low)|0x40ff50 (low)|0x419b40
  (medium)|0x41b0f0 (low)|0x422040`. Expect ~450+ objects: low rows and long floating runs (data-less
  trivial functions) likely hold several objects each.

## Startup, save and replay

- InitPopulation (`0x62e7d0`) clears ped type counters 1–5 and 7–20. There is no store to counter 6
  at `0xc9bf90`.
- InitScripts (`0x46dbb0`) resets the working directory twice on a successful mission pack load. The
  branch at `0x46dd70` rejoins the common reset.

### Game startup at 0x5d7360–0x5dd340

- The range holds 59 function bodies covering 24,013 bytes. The remaining 531 bytes are all `int3`
  padding. Three bodies absent from the Ghidra export have counterparts in the Android tree.
- At `0x5d7480`, `CCredits::Init` clears the credits flag, also inlined before the replay
  initialisation.
- At `0x5dca50`, `GameInit` inlines `Initialise3D(NULL)` and seeds the CRT random generator from
  `RsTimer()`.
- At `0x5dced0`, `CAnimManager::Initialise` sets up the animation cache and registers the ped block.
  The same code occurs inline in `CGame::Init1`.
- The seven vector stores in the initialisation of the melee hit offsets reach `0xca5058`. (The count
  of five is the attacks per combo.)

### GXT loading at 0x6cd370 and 0x6cdba0

Both functions inline the eight-byte chunk header reader at `0x6cd310`. The mission pack loader
checks for short reads and returns with the loaded flag clear. It leaves the file open even on
success. The main loader ignores the header reader's result, closes the file after rebasing the keys
and looks up "CDERROR" on the global text object at `0x949960`.

### Save name helper at 0x5ec870

CloseSaveFile returns at `0x5ec86f` after 48 bytes. The next 27 bytes take a string in eax and
replace question marks with spaces up to a newline or the terminating null. Ghidra omitted this
entry. The static helper MakeSaveNameSave matches both here and inlined in the slot name builder at
`0x5ec890`.

### Replay and saves

- Replay deletion records at `0x4633e0`/`0x463450` compare cursor+4 with `0x18690` (99,984),
  retaining 16 bytes within each 100,000-byte buffer.
- Gang-war save Construct/Extract `0x5ee100`/`0x5ee220` transfer floats at structure
  +0x34/+0x50/+0x54 to globals `0x9e25e8`/`0x9e263c`/`0x9e2620`.

## Input, menus and HUD

- At `0x77bf30` both triggers set their bits when the byte divided by 255.0 exceeds 0.75. The x87
  comparisons have opposite operand orders and use different status tests. The event at `0x77c192`
  runs after bit 0x800 is written and before the four directional bits are added.
- DrawControllerBound uses 22 on-foot rows for control method 0 and 28 otherwise (`0x5927f9` adds
  either 0 or 6 to 0x16). The vehicle page uses 25. The two action switches at `0x5928ad` and
  `0x5929a3` index jump tables with the row labels from `0x8b0388` and `0x8b0318` respectively.
- The HUD palette at `0xc3633c` contains 15 colours. The initializer at `0x89b1a0` constructs the
  array before storing the packed colours and registers the matching destructor loop at `0x89d850`.

## Camera

- Android's unit map groups the camera helpers, CCam, CIdleCam and CCamera in `Camera.o`. On Steam
  the out-of-line call to CIdleCam::Reset (`0x516700`, 161 bytes) from Init (`0x51b090`) is compatible
  with a single unit. The original Reset copies two zero vectors through a 12-byte stack temporary.
- On the vehicle path, CamControl sets DI to 0x10 at `0x536af8` or reloads it from `0xbfd4b8` at
  `0x536b43`. The call to `0x516050` at `0x536d61` preserves the requested mode into the common path at
  `0x538025`. Android defines the corresponding WellBufferMe in Camera.cpp. Making its definition
  visible there reproduces this register use.
- At `0x537c95` and `0x537ff9` CamControl calls `0x516350`. The first call leaves the requested mode in
  DI for the tests at `0x537ca2` and `0x537fe2`. Android defines the corresponding
  CCam::GetWeaponFirstPersonOn in Camera.cpp. Giving MSVC the body there reproduces both calls and
  the use of DI. A shared inline definition could also give MSVC that visibility.
- The door pointer outputs of `0x44d210` differ between the three calls. The vehicle path uses -0x44
  and -0x90 at `0x5363f4`. The pedestrian path uses -0x8 and -0x2c at `0x53728f`, then the same two
  slots in reverse order at `0x537983`.
- Both garage tests in `CCamera::CamControl` (`0x53636f` and `0x537232`) copy three words from the
  followed entity's position onto the stack. Android's `CGarages::IsPointInAGarageCameraZone(CVector)`
  confirms the by-value argument to `0x44cc60`.
- When neither garage door is found, the vehicle and ped paths fill the first door's X and Y but
  zero the **second** door's Z. The stores at `0x536485`/`0x536498` and `0x53731d`/`0x537330` target
  [ebp-0xc]. The first door's Z is [ebp-0x34] (`0x536426`/`0x536439`). Android has the same
  `CenterOfDoorTwo.z` assignment in both paths.
- At `0x538d87` Steam normalises the camera-to-player offset, then overwrites X and Y with 0.001f and
  1.0f unconditionally before the angle call. Android tests the components first.
- The heading wrap tests at `0x53887f` and `0x538b70` compare directly on the x87 stack. The double at
  `0x8a1fa8` is 3.1415927410125732 (float π widened to double). Neither path stores the angle plus π
  to a float before comparing. The subtraction paths do the same.
- The scripted jump cut stores the selected mode in the active camera at `0x539419`, `0x53943a` or
  `0x539455`. The two scripted interpolations instead write the requested mode at `0xbfd4b8`
  (`0x539393` and `0x5393ca`).

## Audio

### Source grouping and object ownership

No original object boundaries are recovered here. Source files are class/behaviour clusters.

- Range `0x4f86c5–0x4fcb00` is not a proven original object. Script audio methods continue through
  `0x4fa510`; the smooth fade thread occupies `0x4fa550–0x4fad00`; sound accessors begin at
  `0x4fad00`. Sound and sound-manager methods subsequently interleave. `build/objmap.tsv` gives
  low-confidence boundaries here and is insufficient to settle inline/COMDAT ownership.
- Object-map proposals throughout `0x5004c0–0x50dfa0` (vehicle audio) have low confidence. Cuts at
  `0x5009e0` and `0x50d6d0` run through coherent vehicle-audio methods, so they do not justify
  car/bike/aircraft source splits. The reference counterpart of the core has roughly 5,000 lines.
  That supports the scale, but does not prove v3.0 object boundaries or ownership of every inline
  helper/static initialiser.
- `CAudioVectorArray` is a deliberately provisional view name: its accessors prove 12-byte vector
  stride and X/Y/Z components, but not the original owning type. The RenderWare-backed zeroing
  allocation callbacks have no established host library. Emitted template helpers have distinct
  bodies/addresses; their operational names do not claim recovered STL template spellings.

### Audio objects and method owners

- `0x512f80` belongs to CAudioEngine at `0x93c998`, not a separate CFrontEndAudio object. AudioEngine's
  generated initializer `??__EAudioEngine` is at `0x89a800`.
- Ped methods `0x4ed9e0` and `0x4edce0` act on CPed's CAEPedAudioEntity at +0x138, while `0x4f1c70`
  acts on its CAEPedWeaponAudioEntity at +0x394.
- Water-cannon methods `0x50e410`, `0x50e570` and `0x50e5f0` act on the 0xa0
  CAEWaterCannonAudioEntity embedded at +0x32c in the 0x3cc records at `0xd0c498`.
- Weather methods `0x510a00` / `0x511fc0` use the CAEWeatherAudioEntity at `0x94d6c8`.
- AESoundManager owns its 300 CAESound objects at +4. Its initializer/destructor are `0x89a1a0` /
  `0x89d5b0`, and `0x449ec0` is the emitted CAESound default constructor.
- The radio manager owns the empty destructor at `0x89d5a0`. Its previous stream state is the word at
  +0x36c (`0x93bd4c`).
- The frontend audio entity's twin-loop in-use bytes are at +0x124/+0x1cc.

### Sizes, records and tables

- Collision initialization at `0x5d4ad0` writes 300 records of 0x14 bytes from +0x208, ending at
  +0x1978. The next audio-engine member is at +0x1e34 after collision starts at +0x4bc, independently
  confirming that size.
- Collision records at entity +0x208 have entity pointers +0/+4, sound +8, loop stop time +0xc,
  state byte +0x10, and surface bytes +0x11/+0x12 (unused=0xc3). Service, Reset and Initialise
  corroborate all these fields.
- Pedless speech initialization at `0x4efd50` clears +0x114. Its engine member spans +0x1e38 to the
  door entity at +0x1f50, confirming size 0x118.
- The CAEPedSpeechSlot record is 0x1c.
- The audio engine is 0x1fd8 bytes. `0x5d4b60` writes its hardware handle at +4 as a **dword**, not a
  halfword.
- `0x5d40f0` initialises radio settings at +0x88/+0xc4 (0x3c each) and fourteen 0x2c station-state
  records at +0x100. Their field stores agree with the reference project's
  tRadioSettings/tRadioState layouts. The user-track play-mode byte is stored at +0x368 in this
  executable; do not copy the reference tail offsets blindly.
- The user-track play-mode getter returns a byte that can be 2 (not a `bool`).
- Zone storage fits 158 boxes (`0xbfb110..0xbfbfe0`) and three spheres (`0xbfbfe0..0xbfc034`).
- The vehicle settings image contains 231 records of 0x24 bytes, including its default/reserved
  tail. Horn patterns are eight rows of 44 bytes starting at `0x8ad490`; `0x8ad4bc` is one row past
  the start, used with a negative timer displacement.
- The bicycle-tyre and dummy-prop curves start at `0x93c50c` / `0x93c4e4`.
- The vehicle configuration at `0x93bfb4` is read both as a DWORD and as two byte flags.

### Track and bank loaders, streams and hardware

- MP3 loader formats: track lookup entries are 12 bytes and stream-pack names 16 bytes. Bank lookup
  entries are 12 bytes; sound metadata is 400 twelve-byte records, preceded by four header bytes on
  disk (0x12c4 total) or 0x14 slot bytes in memory (0x12d4 total).
- CAEBankLoader occupies 0x24 bytes. Its derived loader adds fifty 0x20 requests at +0x24, three
  request indices/counts at +0x664, channel at +0x66a, and sixty single-sound IDs at +0x66c, ending at
  0x6e4.
- CAETrackLoader is 0x20 and CAEMP3TrackLoader is 0x1fa4. The request transitions have inclusive
  boundary checks.
- The three stream setter copies at `0x4eb6a0..0x4eb6c0` belong to the MP3 track-loader unit, where
  GetDataStream inlines their behaviour; they remain CAEDataStream methods.
- Steam `CAEDataStream` is 0x2c bytes. Its extra pointer at +0x24 owns the cached 0x1f84-byte track
  header allocated/read by `CAETrackLoader::GetDataStream` (`0x4eb9c0`). The stream destructor frees
  it. `0x4f2a60` returns that pointer; the extra streaming-decoder virtual at `0x4f2a70` forwards it,
  and audio hardware uses it as beat data. The names `m_pTrackHeader` / `GetTrackHeader` are ours;
  these additions are absent from gta-reversed's v1.0 layout.
- CAEDataStream setters use +0x24 (track header), +0x10/+0x14 (current/start position) and +0x18
  (length). Stream length clamps current position.
- The audio-hardware unit contains emitted helpers of other classes. `0x4e2710` sets
  `CAEAudioChannel` flags at +0x28; `0x4e2790` sets the volume-fader buffer count at +0x818.
  `0x4e46e0..0x4e4760` are `CAESound` getters/setters, and `0x4e4770` tests `CEntity` types 2..4.
  These do not describe fields of `CAEAudioHardware`. Its actual 0x1014 layout agrees with
  gta-reversed's hardware arrays and mixer fields.
- Additional hardware-unit emissions: track-loader DVD getters `0x4e2720`/`0x4e2730`,
  streaming-channel track-header getter `0x4e2740`, hardware destructor `0x4e2760`, scan-state reset
  `0x4e2770`, and hardware `IsUserTrack` wrapper `0x4e3420`. The unit also emits both loader deleting
  destructors (`0x4e2a30`/`0x4e2a60`).
- The native CAEDataStream deleting destructor `0x4e6fc0` is 93 bytes; other Audio objects emit a
  33-byte wrapper with the same symbol. The native CAESoundChannelSlot vector deleting destructor
  `0x4fb2e0` is 81 bytes and calls scalar delete at `0x8534bd`, not array delete at `0x8533b5`. Both
  symbols are select-any COMDATs (see "Function COMDAT selection" in `docs/exe-build.md`).

### SDK GUIDs and channels

- Verified from the original GUID bytes and Windows SDK 7.1: `0x8a27ac` is `IID_IDirectSound3DBuffer`
  (not Buffer8), and the channel's +0xc owns that interface reference. `0x8a278c` is
  `GUID_All_Objects`, `0x8a286c` is `IID_IDirectSoundFXParamEq`, and `0x8a295c` is
  `GUID_DSFX_STANDARD_PARAMEQ`. The EQ parameter triples at `0x93bd98` have the SDK `DSFXParamEq`
  layout.
- Checked as complete 16-byte values: IID_IUnknown at `0x8d3b0c` is
  `00000000-0000-0000-c000-000000000046`; IID_IStream at `0x8d36ac` is
  `0000000c-0000-0000-c000-000000000046`.
- `CAEAudioChannel` stores current buffer frequency at +0x3c and original frequency at +0x40:
  `0x4e1cc0` changes only the former; `0x4e1cf0` changes both. Steam's vtable retains `SetVolume` at
  slot 8 and frequency scaling at slot 9. Streaming state -7 is paused; -2 is provisionally named
  READY (prepared, awaiting Play).

### Radio

- `0x4f3260` receives GetPad(0) in radio Service. It tests halfwords at +0x2e and +0x5e (new/old
  controller state), not radio listen-time or retune fields. It is `CPad::RadioTrackSkipJustDown`,
  emitted alongside the radio code.
- The uncalled halfword setter `0x4f7890` agrees with `CAESound::m_PlayTime` at +0x5c. Its
  `SetPlayTime` name/owner is an inference, not an independently proven symbol.
- The radio's 14 histories at `0xbf2138` contain 20 signed byte indices apiece. The following global
  begins at `0xbf2250`, exactly 14*20 bytes later. The other history tables contain 8 ident, 40 advert
  and 15 DJ-banter ints per station.
- News state occupies 0x1c bytes at `0xbf2250`: timeout/hour/day, 22 cached mission statistics, cities
  passed, special-banter index and pending mode. Reset and the mission-statistics update corroborate
  those offsets.
- `m_TracksInARow` at radio +8 uses a signed comparison in this version: `0x4f637b` compares the byte
  with 2 and `0x4f6380` branches with `jge`. The reference project's unsigned declaration must not be
  copied here.

### Vehicle audio

- The vehicle audio at CVehicle +0x138 ends at +0x384, where the independent handling-data pointer
  begins. Its named final float is Nitro ratio at audio +0x248, so
  sizeof(CAEVehicleAudioEntity) is **0x24c**. A 0x258 size includes an unproved twelve-byte tail that
  overlaps handling members. The twin-loop entity is at audio +0x184.
- Initialise (`0x503200`) proves twelve engine records at +0xe4, stride eight: a WORD index at record
  +0 and sound pointer at +4. It does not initialise the two bytes between them.
- The 0x24-byte settings record is copied from the model table at `0x8ab410` into audio +0x80;
  `0x5015e0` independently proves that stride. Names from the reference project are used with the
  observed v3.0 access widths.
- The ten shared dummy-bank slots at `0xbfaf64` are pairs of signed shorts (bank ID/reference count).
  `0x500610`, `0x500700`, `0x500740` and `0x500770` allocate/release/test/demand them. Demand retains
  this binary's first slot whose count is below slot zero's, rather than choosing a global minimum.
- The radio settings pointer at `0xbfaf60` points directly to an entity's +0x80 settings; its getter
  `0x5008c0` returns that pointer. Driver pointers are at `0xbfaf50`/`0xbfaf54`, helicopter disable
  byte at `0xbfaf58`, next slot at `0xbfaf5c`.
- Two methods once read as boolean "GetVol/GetFreq" are inhibition checks: `0x500960` checks
  bank/brake/handbrake/wheel-spin/wheels-on-ground, while `0x5009e0` checks single-gear state and low
  speed. The actual float volume and frequency functions are `0x5016e0` and `0x503c20`.
- `0x504060` controls skid twin loops. The entity's full termination routine is `0x507550`.
- `0x501890` is an instance call with two stack arguments (ret 8), even though the body does not use
  `this`.
- `0x50da40` constructs a **0x4c-byte** per-frame block (`tVehicleAudioParams`): vehicle/transmission
  pointers +0x10/+0x14, signed pedal shorts +0x20/+0x22, gear/handbrake bytes +0x38/+0x39, wheel spin
  +0x40, gear count +0x44, current/previous drive-wheel counts +0x46/+0x47 and wheel-state pointer
  +0x48. It is only partially initialised.
- `0x50de40` is `CAEVehicleAudioEntity::Service`: it tracks driver/passenger/wreck state and calls the
  vehicle sound dispatcher. The propeller/helicopter/seaplane processing names agree with the
  reference implementation and their player-bank/dummy-bank paths. The engine-state-10
  restart-after-exit label is behavioural, not a recovered enum symbol.
- The callback's seven slot entries are the named surface, road, flat-tyre, reverse, horn, siren and
  fast-siren fields. The table holds the four-byte displacement values
  `0x158,0x160,0x168,0x170,0x178,0x17c,0x180`.

### Collision audio

- `ReportObjectDestruction` at `0x4e545c` follows model-info +0x14 to the collision model, then +0x2c
  to its data. It tests signed 16-bit counts at data +0/+2/+4 in order and reads the first sphere, box
  or triangle material through data pointers +0x8/+0xc/+0x18 at offsets +0x10/+0x18/+0x6.
- The collision sound table at `0x91da18` has 16-byte entries: sound range endpoints at +0/+4,
  playback limit at +8, and hardness at +0xc. `0x91da20` is the same data biased by eight bytes.
- `CColSphere::Set` at `0x41aa60` stores its centre at +0 and radius at +0xc; its surface starts at
  +0x10. The corresponding records are 0x14-byte spheres, 0x1c-byte boxes and 8-byte triangles, with
  their materials at those offsets.

### Ped, script and other audio behaviour

- Ped audio +0x90 starts at and eases down to the float at `0x91e7e8` (0.4000000059604645), not
  `0x91e7c0` (-100): loads at `0x4ed701` and `0x4ebd46` prove this. The other loop's +0x88 floor
  remains `0x91e7c0`.
- Making CAEPedAudioEntity and CAEPedWeaponAudioEntity destructors empty inline class definitions
  makes Ped.cpp emit exact copies at `0x5fa920` (91 bytes) and `0x5fa9e0` (14 bytes), without
  wrappers or emission-forcing attributes. Its EH funclets for both CPed::CPed and ~CPed reference
  these symbols. The corresponding native EH jumps are `0x88a811` and `0x88a891` -> `0x5fa920`, and
  `0x88a82d` and `0x88a8ad` -> `0x5fa9e0`. Native normal CPed teardown calls the sound/twin-loop
  member destructors directly (`0x604c67`/`0x604c80`/`0x604cb0` -> `0x4fb500`, `0x604c9e` ->
  `0x4fefa0`), consistent with inline audio-member destruction and separate EH copies. This is not
  proof of an original source filename or of ownership of every neighbouring unannotated leaf.
- Police scanner `0x4f21f0` is an instance method: its incoming ecx is the sound's audio entity
  argument at `0x4f2355`. Static Service loads the saved scanner pointer from `0xbf1354` into ecx at
  `0x4f29d5`; UpdateParameters chains using its own this pointer. Passing NULL suppresses the sound's
  owner callback and breaks dialogue chaining.
- Train brake processing at `0x50c650` branches at `0x50c741` straight to `0x50c7be` for nonzero
  vehicle status, bypassing initialization of the local brake input. The uninitialized local is an
  original bug.
- User-track scan thread `0x5002f0` writes paths to sa-ufiles.dat during recursion, closes that file,
  then opens sa-utrax.dat and writes each pointed-to 12-byte entry before deleting it. The pointer
  vector's storage is freed on normal exit and EH unwind. If the recursive scan returns 1, the first
  entry is also written before the loop (a duplicate, sic). Only failure to open sa-ufiles.dat sets
  state 3; that early return does not restore the working directory or uninitialise COM. The normal
  path ignores file write/close results and CoInitialize's HRESULT, restores the working directory,
  clears the current-track index, sets state 2 and calls CoUninitialize.
- Ghidra falsely splits GetUserTrackDecoder: `0x4ff626` jumps to `0x4ff62c`, which shares the existing
  EBP frame and returns through `0x4ff674`. The function occupies `0x4ff610..0x4ff676`; `0x4ff62c` is
  not a separate function.
- Explosion `0x4e76c0` multiplies by the double at `0x8a8d30`, bytes `00 00 00 20 01 07 f3 3f`
  (`1.18921005725860596`), rather than 1.189.
- Engine `0x513220` / `0x513340` return void. Both conversion helpers `0x4e4540` / `0x4e45a0` load
  their channel count with movzx from a WORD (unsigned short), as do the copies at `0x4e4610` /
  `0x4e4670`.

## Peds, tasks and fighting

### CPed layout and subclasses

- CPed is 0x79c, CPlayerPed 0x7a4, CCopPed 0x7c4. The ped pool uses cop-sized slots (stride 0x7c4),
  independently of its public CPed type.
- Evidence: Steam AddPed pushes 0x79c at `0x63021b` before allocating/constructing a civilian, but
  pushes 0x7c4 at `0x6302ce` for a cop. PlayerPed initializes its own +0x79c/+0x7a0 at `0x62ac3b` /
  `0x62ac41` after calling the base. Cop initialization writes its flag word at +0x79c (`0x5f9cec`)
  and driver-role byte at +0x7c0 (`0x5f9d53`). Raw instruction addresses are also in
  `build/ped-field-audit/steam-ped-boundary.json`.
- So at +0x79c the player mouse target and the cop flag bytes overlap, and at +0x7a0 the cop
  type/model and a player unknown overlap. These belong to the subclasses, not to CPed.

### CPed fields

Member names come from comparison with `../gta-reversed` (commit
`7beed6d04dc4a113dcce06e096c1d432882896de`) plus our Steam code uses. The offset/name/evidence ledger
is `build/ped-field-audit/fields.tsv`; behaviour-inferred names are marked in Ped.h.

- +0x756 is carried money (`m_nMoneyCount`), not shock. ATM tasks add money, other attractors spend
  it, and model initialization supplies random cash.
- +0x72f counts blood-effect processing frames; +0x768 timestamps damage by the recorded entity. Both
  are unnamed upstream but have clear local uses.
- +0x588 stores the minimum world Z hit by the upward/head collision line, reset to 99999.992; it caps
  the ped's height.
- +0x564 is the signed turning-rate blend/ramp.
- +0x780 limits attached-camera pitch and +0x784 saves/restores active-weapon ammo across attachment,
  despite upstream's turret terminology.
- Do not copy upstream's `m_roadRageWith` at +0x460: the Steam constructor writes a byte there, while
  the reference's apparent pointer use is a vehicle receiver accessing its driver. Our +0x464/+0x594
  apparent ped uses are also mistyped vehicles. Those fields remain unknown.
- +0x468 is initialized with float zero; +0x52c and +0x798 have no corroborated meaning beyond
  initialization in a bounded search.
- The arbitrary-entity damager at +0x764 and the entry-exit pointer at +0x78c need separate
  investigation.

### Acquaintance scanning

- The Steam equivalent of Android's `CanJoinLARiot` at `0x620010` also rejects a ped in the player's
  group. Its call to `PedsInSameGroup` precedes the test for the other ped being a player. Both call
  targets for this extra check (`FindPlayerPed` and `PedsInSameGroup`) were verified by relocation.
- At `0x624219` the scanner skips the decision check for ped type 6. Otherwise it writes 0x24, 0x25,
  0x27 and 0x28 to the four slots at EBP-0x48 through EBP-0x3c. The call to HasResponse passes the
  array at EBP-0x48 and a count of five. The fifth slot at EBP-0x38 is uninitialized, as in Android's
  FindClosestAcquaintance. The Steam code matches with a five-element array.

### Tasks

- `0x6b4150` accumulates an unsigned millisecond timer at task+0x10, not the float at +0x14, while no
  target is selected, stick Y is nonpositive, and the fight task's last command is below 0x0b.
  Direction commands are 3/5 for negative/positive Y and 6/4 for positive/negative X.
- `0x648750` accepts blendDelta==0; a settled drive-by animation must still be allowed to fire.
- The shot routine `0x648900` loads the bone pointer at ped+0x4a0 (slot 6), within the 19-slot array.
- `0x64eca0` uses 0.2667f and 0.4333f from `0x946750`/`0x946754`, not rounded fractions.
- GangDriveBy Clone `0x643800` allocates 0x44 bytes, and its reconstructed methods access through
  +0x40. No fields from +0x44 are supported.
- The follow-leader-any-means Clone `0x6c3fc0` allocates 0x24, proving four bytes after its known
  fields ending at +0x20; those bytes remain unnamed padding.

### Animation

`0x4d85e2–0x4d85ea` indexes the hierarchy array at `0xbc6130` with a 0x18-byte stride. The 32-bit
field at +0x14 points to the hierarchy's link in the uncompressed animation cache. `0x4de380` sets it
and `0x4de4a0` clears it.

## Vehicles

### Input

- The six vehicle overrides of `ProcessControlInputs` read the shared mouse state at `0xc007b8`
  through pad lookups. The calls to `CPad::GetPad` (`0x550530`) remain even when the following
  instruction reads a global mouse delta.
- In the mouse steering path the decay base is 0.975f for cars (`0x6dbd20`), 0.985f for boats
  (`0x6f1a00`) and 0.98f for bikes (`0x6ecef0`) and quad lean (`0x702f70`). Mouse flying uses 0.98f
  for helicopters (`0x6f9160`) and 0.99f for planes (`0x6ffb80`). The exponent is the time step at
  `0xc0fd50`.

### Recorded vehicles and path following

- `0x45ef00` loads car recordings into the table at `0x9f5280`. Each frame is 0x20 bytes. The
  timestamp is at +0x00, three signed velocity components are at +0x04, the signed-byte right and
  forward vectors are at +0x0a and +0x0d, and the float position is at +0x14. `0x45e000` reconstructs
  the third basis vector with a cross product.
- The follow-path destination check at `0x437c6f` reloads the vehicle matrix after the traffic calls.
  It measures the difference between position and destination, then passes the world position itself
  and the matrix forward vector to the dot product at `0x410150`. The matrix used for speed at
  `0x437869` need not be kept live across the traffic calls.

### Upside-down vehicle checks

The method at `0x468750` ignores its receiver. Its callers establish the calling convention. At
`0x46a89b` and `0x66933c` they load the global checker at `0xac029c` into ECX. At `0x66a029`,
`0x66c406` and `0x677704` they pass a stack object. The handle lookup at `0x46a650` preserves the
incoming ECX through both calls, including the null vehicle case.

### Transmission, damage and other fields

- The v3.0 gear code (`0x70a230`/`0x70a320`) and audio readers agree with a 0x68 transmission: six
  0xc-byte gear records; drive/engine/gear-count bytes at +0x48/+0x49/+0x4a; handling flags +0x4c;
  acceleration/inertia +0x50/+0x54; maximum/flat/reverse/current velocities
  +0x58/+0x5c/+0x60/+0x64. Gear members are maximum, change-up and change-down velocity at +0/+4/+8.
  It occupies the handling record's +0x2c..+0x94 (CTransmission).
- `0x6f54b0` zero-extends the wheel-status byte at damage-manager +5+index. Reset and the other
  accessors corroborate engine status +4, four wheels +5, six doors +9, light flags +0x10 and panel
  flags +0x14. Save/load copies 0x18 bytes. The leading four bytes remain unnamed (CDamageManager).
  Automobile's embedded record is at +0x5a0.
- Vehicle +0x518 is the byte horn-pattern index, not the timer/counter at +0x514. The clamp compares
  at `0x501cd3` and branches with `jbe` at `0x501cd5` (unsigned), on a timer that is otherwise signed
  and shared.
- The audio rev/speed/wheel-state fields fit existing padding: car revs +0x964, wheel states +0x968,
  previous speed +0x8b0; bike revs +0x808, previous speed +0x7b8. Vehicle/car/bike sizes are
  0x5a0/0x988/0x814.
- `CQuadBike`'s deleting destructor (`0x7033b0`) frees through the vehicle pool at `0x71d2e0`.

## Scripts

### Script lists and helpers

- The eight dispatch entries after ReadParametersForNewScript occupy `0x4695e0–0x4695ff`. The next 39
  bytes (`0x469600`) walk gActiveScripts (`0xb02d98`) and gIdleScripts (`0xac02cc`) through the next
  pointer at offset zero until each reaches null, then return. Both functions match independently.
  Ghidra missed the second entry point.
- FindByBase (`0x476130`) zero-extends its 16-bit loop counter into EAX at `0x476154`. Shutdown
  (`0x46abf0`) shifts the entire result left by five to index the streamed script table. Declaring the
  return as int reproduces that use without an extra zero extension in the caller.
- SetCharCoordinates (`0x469e60`): the calls at `0x46c6b2`, `0x47acde`, `0x47dde6` and `0x47ee44` push
  two flags, reserve 12 bytes and store z, y and x individually from the script parameter array with
  fld/fstp. The callee matches with three float parameters and one local vector reused for the
  teleport and clearance calls. It reads the vehicle type at +0x590 before virtual dispatch without
  using the result.

### Script dispatch

The 27 command tables have 1,971 non-default entries across opcodes 0–2699. The remaining 729 take
their dispatcher's default. The cases include commands that return success without doing anything. In
particular 540, 561 and 592 jump to the zero return at `0x483803`. See `tools/scm/dispatch.py` for
the comparison against compiled objects.

- At `0x46b7bc` the negative-offset path of command 79 reloads the argument slot holding the command
  number. This differs from the Android path.
- In command 175 both tests for a protected mission (0x39, 0x3a) jump to `0x46cced`. The mission byte
  stays unchanged but the timestamp and engine update still run.
- The two adjacent commands 2520 and 2521 have different arities. Command 2520 reads one parameter.
  Command 2521 starts at `0x4804a8` and calls FindPlayerPed(-1) and ClearVehicleTarget without reading
  any parameters.
- Command 2602 zero-extends AX at `0x47f5a5` after GxtStrlen, consistent with the Android unsigned
  16-bit return. Command 1012 passes a position vector by value to `0x57fba0`, copying its three words
  from the result of FindPlayerCoors. Command 1070 passes the whole stat ID to `0x570940`, which uses
  the low 16 bits for GetStatValue and SetStatValue.
- Commands 1164 and 1173 use strict less-than tests for pickup distance (0.5) and vehicle health
  (250). Command 1174 writes a remapped wheel number to parameter 1 only for bike wheel indices 2 and
  3. Command 1190 passes the daily revenue as a full word before GenerateNewOne narrows it to the
  pickup's 16-bit field.
- At `0x484e7c` the dispatcher initializes water height to zero, including when command 723 skips the
  water query. Commands 733 and 1855 load the script pointer into ECX for `0x48edb0`. Command 762
  passes a third, unused zero to SetGarageType and pops all three arguments.
- The prologue at `0x490ef0` sets the area words of two node addresses to 0xffff. Command 1209 passes
  both to `0x453a60`. At `0x4911d7` it starts clearing seven result words on failure, with word 5
  stored last after merging the success and failure branches.
- In command 1283 the rope and ped creation calls use [ebp-0x20]. ClearSpaceForMissionEntity instead
  gets [ebp-0x6c], which this path never initializes. Command 1220 writes that slot, but the commands
  are separate invocations of the dispatcher.
- Command 1569 has a second jump table at `0x4985d4`, indexed through the byte map at `0x4985e8`. Task
  0x5de and the default each have a separate standard wander allocation. Task 0x5df skips assignment.
- Command 2137 passes 10.0f from `0x8a1f80` to the walk-alongside task. In commands 2161 and 2162 the
  unsigned word at `0xabb8f4` counts remaining parameter words, two per switch entry.

### Scripted driving

The jump table at `0x66a498` dispatches drive modes 0 through 3 to `0x66a414`, `0x66a456`, `0x66a435`
and `0x66a477` respectively. Mode 1 calls `0x41e040` (road routing), mode 2 calls `0x41df00` (straight
line). CESAR1 uses mode 1 in both 0x05d1 commands after recording 172.

## World, streaming, pools and effects

### Matrices

At `0x55322e`, the `CPhysical` constructor calls `CPlaceable::AllocateStaticMatrix` (`0x5604d0`). It
puts the transform on the retained list when a free link is available. Allocation through `0x560570`
instead leaves it eligible for eviction when streaming fills the matrix pool.

### Pools and allocation sizes

- The original `0x405f90` allocates 0x14 bytes for CIplPool. Its constructor at `0x405a00` writes the
  ownership flag at +0x10, already occupied by the inherited ObjectPool::ownsArrays member. There is
  no additional derived ownership flag. The constructor's first array allocation uses an unsigned
  multiply with an overflow guard.
- The TXD-pool allocation in `0x766560` requests 0x14 bytes. CTxdPool shares the ObjectPool ownership
  byte at +0x10.
- The pool-instance range continues through `0x566000`. Fifteen occupied-slot count functions at
  `0x565420..0x565fe0` follow destructors without int3 padding; each counts flags whose bit 7 is
  clear.
- The constructor-failure cleanup in `0x69ec70` frees through the task pool at `0x639c10`.
- The `0x6a347c–0x6a35d0` block contains 16 disassembled entry points, including getters that Ghidra
  omitted. The +0x270 clear at `0x6a35b0` has no established owner. The three-byte ECX-to-EAX leaf
  pattern elsewhere establishes observed ABI behavior; class ownership still needs independent
  evidence.

### Models

The model switch at `0x70e360` has explicit entries for 0x1e7 and 0x1f1 returning 60, alongside
0x1a9. Although the default also returns 60, retail's byte index table selects entry 0 for these
models and entry 6 for the default.

### Garages and escalators

- At `0x44d3c0`, both an excluded garage type and a zero door state jump to `0x44d443`, past the store
  to door position at `0x44d440`. Clearing that field for all garages saves open respray shops with a
  closed door transform.
- ShutdownEscalators (`0x734c30`) inlines CEscalator::SwitchOff (`0x734b00`) and clears the active
  flag even if the steps were never created. The calls at `0x73531b` and `0x735327` go to both
  functions out of line. Placing the unit boundary at `0x734cb0` reproduces the inline and both calls.
  The exact boundary is inferred.

### Globals that are fields of a neighbour

- `0xd19c28` (`gColPluginBuf`, 0x4000-byte scratch buffer): the renderer's sector scan keeps its five
  list pointers in pointers 0..4, the lod (entity, distance) pairs start at pointer 6 (`0xd19c40`), the
  second pair list at `0xd1bc28` (pointer 0x800). Other units' names inside it (`0xd19d28`,
  `0xd1a028`) are more views of the same buffer.
- `0xcb9230` hydraulics table: `float[4][10]`, rows indexed by the vehicle's special col index
  (+0x48b). The code reads +0x0..+0x24, so `0xcb9238` and `0xcb9248` (script 0x7f5's four values) are
  columns 2 and 6 of it. `0xcb9364` is `gColModel[i].m_pColData` (`0xcb9338`, 0x30 each).
- `0xca4908` melee combos (`CMeleeCombo[13]`, 0x88 each): `0xca4944` radius[3], `0xca4964`/`0xca4978`
  `animA`/`animB` (the fight passes them to the audio as sound ids), `0xca498c` flags. `0xca5024` is
  `gFightHitOffsets[2][1]`.
- `0xca5108` `gSequences[64]` (0x40 each): `0xca5114` / `0xca5118` are sequence 0's index / first task.
- `0xcd1a10` is `gPlaneTrails_cd1950[0].time` (3 trails of 0x100; `0x734540` clears the time points).
- `0xcd2038..0xcd2078` font settings: one object (`CFontDetails`). Two adjacent bytes are stored with
  one word store (`0x736d30`) yet loaded one by one (`0x737050`).
- `0xcb903c` `gHelis[2]` (indexed `[4*edx + 0xcb903c]`), `0xd137b0` bone records `[64]` (gap to
  `0xd13bb0`).

## Vectors, matrices and collision

### CVector

- CrossProductTo, the explicit-result cross product, is at `0x5b3220`. The value-returning
  CrossProduct in our headers is an inline wrapper, not a second addressed body.
- `0x421c80` and `0x4681d0` are identical 24-byte thiscall setters: stack floats at +8/+0xc/+0x10 go
  to ECX+0/+4/+8; `ret 12`, no returned this pointer. `0x674cf0` has the same
  inputs/stores/return convention but spills each float through a stack temporary (47 bytes). Its
  exact source shape is unresolved. We model all three as `CVector::Set`, a behaviour-based name.
- CVector has real default / three-float constructors at `0x404370` / `0x406ea0`. The empty default
  constructor leaves existing bytes untouched.
- `0x41ab10` and `0x41ab40` write the component-wise sum/difference of two input vectors into the
  incoming ECX destination. Inputs are at [ebp+8] and [ebp+0xc]; both end in `ret 8`. EAX remains the
  first input pointer, not the destination. This supports a void two-input member (names Sum/Difference
  are behaviour-based), not a returning operator+/- or a one-input operator+=/-=. A minimal MSVC 16
  experiment with `void V::Sum(const V&, const V&)` reproduces all 37 bytes of `0x41ab10`; member
  operator+, member operator+=, free operator+ and a fastcall returning sum have different
  code/argument layouts. Pointer versus reference parameters and const qualification are not resolved
  by these bytes.
- A direct call/jump scan of game code (`0x401000..0x77d704`) finds no sites targeting either member.
  Evidence: `build/vector-member-investigation/results.log`.
- Normalise is 111 bytes and FromMultiply 92 bytes.
- `0x515ef0` is the bit setter of CCam's position-delta Z/bit union (24 bytes).

### Sizes and data

- Explicit 32-bit probes verify CVector (12), CPhysical (0x138), CAESound (0x74), CColModel (0x30),
  CCam (0x238) and CCamera (0xd78).
- The 37 pinned CVector globals include a 303-entry bone table with a zero tail. PE virtual zero-fill
  must be treated as zeros, not read from file bytes beyond a section's raw extent.

## Matching notes (to move to matching-patterns.md)

These are about making the compiler match, not about the binary.

- CIdleCam::Reset (`0x516700`): assigning both vectors as in Android and reading the timer before
  GetPad reproduces all 161 bytes and preserves the matches of Init, InitAndReturnSelf and Process.
  Setting the components individually caused MSVC to inline Reset.
- Normalise's header-inline trial regressed matched callers at `0x7597b0` and `0x5f4440`.
  FromMultiply's trial regressed the matched wrapper at `0x605c10`. Both stay out of line.
  FromMultiply3x3's inline body lives after the CMatrix definition in Matrix.h (complete type needed).
- MSVC 16 rejects aggregate vector lists (C2552) and unions with constructor-bearing vectors or
  containing records (C2620). So CPhysical, CAESound and CColModel use named fields instead of
  overlays. CCam's position delta has a scalar-only Z/bit union; inside a vector union it would be
  rejected.
- A typed `new CIplDef[n]` reproduces the guarded unsigned multiply in the CIplPool constructor.
- Splitting a unit: a function that inlines or devirtualises across class members (a base ctor into a
  derived ctor, a virtual `CreateSubTask`, `Clone`), deleting dtors, dynamic-initializer thunks and
  `ForAll` over a store are emitted only in the translation unit that holds the global / vtable /
  callee. Splitting a class family over files loses those matches. Where a split by class lost any,
  the block stays one file named by content (`Models/ModelInfoClasses.cpp`, `Fx/CFx.cpp`,
  `render/CustomPipelines.cpp`, ...) with a `// Boundary: unproven ...` first line.
- A `const float` of 4.0f in the same TU as a literal 4.0f is pooled with it
  (`TaskInAirAndJump.cpp`: `g_948dec` is not const for that reason).
- Our compiler loads a 2-byte array or struct as one word (see the `CFontDetails` bytes at
  `0x736d30` / `0x737050`).
- Ped/Pedless speech: a plain Pedless split changes its matching constructor from 101 to 18 bytes.
  Five trivial overrides can move into the header without changing the checked code. Moving either
  constructor into a public header changes native calls/emissions in the tested arrangements. This
  constrains a split but does not prove original unit ownership.
- The CVector constructor migration needed explicit zero initialization kept, including the omitted
  second element of CVehicle's local two-vector array and two former `CVector()` value-init uses.
- A C++ data-member-pointer table gives the four-byte displacement values of the vehicle-audio
  callback slot table in MSVC COFF.
