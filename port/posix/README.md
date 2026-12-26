# Native macOS port (branch `macos-port`)

Goal: the decompiled game code (`src/`) built natively for arm64 macOS, using the original game's
data files. Not Wine, not Rosetta: macOS cannot run 32-bit x86 code at all, so every byte comes from
source.

## Build

```
python3 -I port/posix/check.py [--errors]          # syntax check of every unit, build/macos/check.tsv
cmake -S port/posix -B build/macos/cmake -G Ninja
ninja -C build/macos/cmake                          # -> build/macos/cmake/libgta_game.a (arm64)
ninja -C build/macos/cmake gta_sa                   # the executable: lists what is still undefined
```

Run from anywhere: `--game-dir` (or `GTA_GAME_DIR`) names the game folder; without it, the current directory is
the game folder. The path must be at most 96 bytes (the game's root buffer is 128): use a symlink otherwise.

```
build/macos/cmake/gta_sa --game-dir ~/Projects/gta-sa
```

Test runs without playing up to a scene: environment variables, listed at the top of `game/debugstart.cpp`
(`GTA_LOAD_SLOT`, `GTA_TELEPORT`, `GTA_SKIPSCENES`, `GTA_POSLOG`, `GTA_MISSION_TP`, `GTA_NOPAUSE`, ...) and
`GTA_AUTOKEYS` for timed keys (`platform/input.cpp`). Example: Sweet's next mission from save slot 1, its scenes
skipped, the game still running while another window has the focus:

```
GTA_NOPAUSE=1 GTA_SKIPSCENES=1 GTA_POSLOG=1 GTA_LOAD_SLOT=1 GTA_TELEPORT='$1848' \
  GTA_AUTOKEYS="wait:3000,enter,wait:2000,enter" build/macos/cmake/gta_sa --game-dir ~/Projects/gta-sa
```

Configure with `-DGTA_LIBRW_GL3=ON` to draw (the default backend is librw's null one).

Needs `brew install sdl3 libvorbis`. libjpeg is built from `third_party/jpeg-6b` (the system one is another
version and rejects 6b's struct layout).

### Linux

The same tree builds on Linux (tested: Debian trixie, arm64, clang 19, in Docker with Xvfb and Mesa llvmpipe):

```
apt install clang cmake ninja-build python3 libsdl3-dev libvorbis-dev libgl-dev
cmake -S port/posix -B build/linux -G Ninja -DGTA_LIBRW_GL3=ON && ninja -C build/linux gta_sa
```

What differs (`#ifdef __APPLE__` in `platform/`, `CMakeLists.txt`):
- file names: Linux's are case-sensitive, the game's paths are not: `port::Path` looks a missing name up in its
  folder ignoring case (`runtime.cpp`)
- `--whole-archive` for `-all_load`; `-fsigned-char` (arm64 Linux's char is unsigned, MSVC's is signed)
- `fopencookie` for `funopen`, `malloc_usable_size`, `/proc/self/exe`, `sysinfo`, `CLOCK_MONOTONIC`, `gettid`
- symbol names in `__asm__` labels: `PORT_ASM_NAME` (Mach-O prefixes `_`)
- `game/event_dtor.cpp`: the out-of-line CEvent dtor that Mach-O resolved to a weak inline copy

## Rules for source changes (the MSVC build must not change)

- `./match` cannot run on a Mac without the exe and MSVC. Every edit in `src/` or `include/` for the
  port must leave the MSVC 2010 output unchanged. Run `./match`, `relocs.py` and `declcheck.py` on the
  decomp machine before merging into `main`.
- Edits that produce the same type for MSVC go in directly: `size_t` for `unsigned int`, `DWORD` for
  `unsigned long`, `|| sizeof(void*) != 4` in the size checks (they check the 32-bit layout only).
- Code that cannot be the same goes behind `#ifdef GTA_PORT` (defined by `compat/msvc.h`, which only the
  port force-includes). Inline asm, `naked` thunks and register-passed arguments are handled this way.
  Keep each `// 0x…` annotation directly above the MSVC signature: the tools read the next line.
- When the port cannot know a value (a register the caller sets up outside our source), the port code
  calls `GTA_PORT_TODO("why")`, which stops at run time. List: `grep -rn GTA_PORT_TODO src`.

## Compat headers (`compat/`)

Minimal `windows.h`, `d3d9.h`, `dsound.h`, `dinput.h`, `Xinput.h`, `ddraw.h`, `wmsdk.h`, `shlobj.h`,
DirectShow (`strmif.h`, `control.h`): only what `src/` uses. Windows types keep their widths on LP64
(`DWORD`/`LONG` = 32 bits, handles = pointers). COM interfaces list only the methods that are called, in
our own order: the port's platform layer implements them, so the vtable does not need the SDK order.

Dialect: the sources are MSVC 2010 C++. `-fms-compatibility` accepts three things that standard C++
rejects: `goto` past an initialised local (18), `false` as a null pointer (26 calls), `&` of a
returned temporary (8). It also defines `_MSC_VER`, which the macOS SDK must not see (`-U_MSC_VER`,
`-fgnuc-version`). Fixing those 52 places in the source would let the flag go.

## Phases

| # | Phase | State |
|---|---|---|
| 1 | Every `src/` unit compiles for arm64 | **done**: 416/416, `libgta_game.a` |
| 2 | 64-bit correctness | casts done (wave 1); raw-offset field accesses: `tools/fieldify.py` (below); 403 `operator new(0x..)`, 222 `long` |
| 3 | Link: one definition per symbol | 613 undefined in `gta_sa` (from 15,573): 606 are main's (game functions and globals without a definition, declarations whose signature differs from the definition); 7 port names wait for main's prototypes (CRT `0x8533d0`, `0x8534c8`, `0x8551a0`, `0x854480`, `0x854700`, `0x857060`; `RwMatrixDestroy` declared `extern "C"`) |
| 4 | RenderWare: librw (GL3 backend first) instead of the original's RW bytes | steps 1–3a, 4.1, 4.2a, 4.2b, 4.3 done (the game's RW API draws textured models in a GL3 window; a D3D9 device on GL draws beside librw; RW's D3D9 driver functions run on it; the game's pipelines draw atomics through RW's D3D9 all-in-one node; the game's vehicle, building and vertex colour pipelines draw in `gta_rw_test`). Next: the same in `gta_sa` once it links (see "Rendering") |
| 5 | Platform layer: SDL3 window/input, OpenAL or SDL audio, file paths, threads | kernel32/registry/COM/QuickTime/WinSock done (`platform/`); window messages, keyboard and DirectInput mouse on SDL3 (`input.cpp`, `GTA_AUTOKEYS` for scripted keys); DirectSound 8 as a software mixer on SDL3 audio (`dsound.cpp`, no EAX/DSFX); IDirect3D9 adapter modes and DirectDraw video memory (`d3d9.cpp`). Left: dialogs (only with several RW sub-systems), joysticks |
| 6 | First frame, then Metal (SDL3 GPU) | first frame, menu, new game, intro cutscene (skinned peds) and gameplay: CJ rides the BMX at Grove Street, gets off and runs; menu, HUD and help text draw; mouse camera, Cmd/Alt+Enter fullscreen, video mode changes; 175 s runs without a crash and with no AddressSanitizer write errors (this branch: main's 64-bit fixes merged, 32-bit file records converted under `GTA_PORT`; duplicate definitions across units still weakened at link time by the trial script). Left: Metal not started |

### Phase 2 notes

- Pointer truncation: `-Wpointer-to-int-cast` / `-Wvoid-pointer-to-int-cast` list them. Most are
  `(int)ptr` address arithmetic in drafts; use `uintptr_t` or real pointer arithmetic.
- `operator new(0x20)` etc.: replace with `sizeof(T)` (same bytes for MSVC when the size check holds).
- Structs read straight from game files (IPL/COL/IFP/DFF streams, save games) must keep their 32-bit
  layout: no pointers in them, or a load step that converts.
- Pools index objects by fixed strides (`0x7c4` per ped, ...): those become `sizeof(T)`.

### Raw-offset field accesses (`tools/fieldify.py`)

`*(T*)((char*)p + K)` (and the ~100 per-file accessor macros such as `AF(T, off)`) is right for the 32-bit
layout only. The tool reads clang's 32-bit MSVC layout and rewrites each site to the field at K. Run it on
the machine with the exe (`./match` decides); see its docstring for the baseline/verify steps.
Dry run on this tree (29,530 sites): 6,146 rewritable (2,088 exact, 3,683 retype, 375 retype of a pointer
read from an int field: that field must become a pointer); a trial `--apply` rewrote 6,143 and all 416
units still passed both gates. Left: 6,598 no-field (header work, `--why`), 10,876 + 3,390 through char*/int
variables with no class (give them their type first), vtable-slot calls by offset, file buffers (keep).

### Platform layer (`platform/`)

The Win32 / DirectX / QuickTime functions `src/` calls, implemented once on POSIX instead of `#ifdef`s at each
call site: `src/` keeps calling `CreateFileA`, the port answers.

- `kernel32.cpp`: files (backslash paths, drive letters dropped; overlapped reads complete at once), threads
  (`CREATE_SUSPENDED`, priorities as hints), events, semaphores, mutexes, critical sections, time (QPC at 10 MHz),
  memory status (capped at 2 GB, as a 32-bit process sees it), no DLLs (`LoadLibraryA` fails), no drive letters.
- `advapi32.cpp`: the registry as `~/Library/Application Support/GTA San Andreas/registry.txt`, seeded with
  `HKCU\Software` and `Shell Folders\Personal` = `~/Documents`.
- `com_media.cpp`: COM (no classes registered: `CoCreateInstance` fails, the callers skip the intro movies and
  shortcut resolving), WinSock, QuickTime (`InitializeQTML` fails as when it is not installed; Memory Manager real).
- `user32_dx.cpp`: message boxes through SDL3, XInput reports no pads, the GUIDs (checked against the exe's data).
  Window, messages, input, D3D9, DirectDraw, DirectSound: `PORT_UNIMPLEMENTED` until phases 4/5.
- `runtime.cpp`: `gta_port_todo`, `gta_missing_at`, MSVC CRT names, `GetCommandLineA`; `main.cpp` calls `WinMain`.

Answers that differ from a Windows box are the ones a Windows box without the component gives (no QuickTime, no
DirectShow filter, no CD drive), so the game's own fallbacks run.

### RenderWare types (`rw/`)

The RW objects `src/` reads fields of (`RpAtomic`, `RwFrame`, `RpGeometry`, `RpMaterial`, `RwTexture`, `RwRaster`,
`RwCamera`, `RpLight`, `RpClump`, `RpHAnimHierarchy`, `RtAnimInterpolator`, `RtAnimAnimation`, `RwImage`,
`RwTexDictionary`, `RwStream`) are, under `GTA_PORT`, structs derived from the librw class with no data of their own.
Their headers in `include/` swap in `rw/port_<header>.h` (`#ifdef GTA_PORT`): a rebase conflict there means main
changed the struct, and the port header needs the same field.

- Field names stay the game's: `__declspec(property)` members over librw's fields (`RWP_FIELD`, `RWP_ARRAY` in
  `rw/rwport_base.h`); get, put, `|=`, `&p->field` and `p->field.x = ...` all work.
- Fields librw does not have live in port plugins: `PortAtomicExt` (interpolator flags at +0x4c, `field_12`),
  `PortMaterialExt` (the +0x8 pipeline slot the game's pipelines use as data). The shim registers them.
- Value types the game declares itself (`RwMatrix`, `RwV2d`, `RwRGBA`, `RwLLLink`, `RpMesh`, `RpMorphTarget`,
  `RpTriangle`, `RtQuat`, ...) keep their structs; `static_assert`s check librw's layout (`rw/layout_check.cpp`).
- `rw/rwapi.cpp`: the RW 3.6 C API of `include/rw_api.h` on librw, the engine instance (`RwGlobals`: render-state
  Set/Get, Im2D/Im3D, string, memory and free-list functions, `stdFunc[26]` native texture read), RW streams (file
  name, memory, `FILE*`, custom) over librw streams, `RwEngineInit/Open/Start`, the plugin attaches.
  `rw/rwapi_aliases.cpp`: the same functions under the other parameter lists units declare them with.
- Not on librw yet: RW internals main has no SDK name for (`Func_7805c0`, `SetAlpha`, ...; list them with
  `ninja -C build/macos/cmake gta_sa` and the RW address range), the D3D9 driver calls (step 4).
- `tests/rw_test.cpp` (`gta_rw_test`, run from the game folder): the RW API through the game's declarations; on
  GL3 (`-DGTA_LIBRW_GL3=ON`) it opens the game's window and draws `wheels.DFF` with `wheels.txd`.
- Checked on real data: `wheels.DFF` and `vehicle.txd` loaded by librw, read through the game's types, match field
  for field.

### Rendering (phase 4 step 4): D3D9 on GL

The game's own render pipelines (`src/render/CustomPipelines.cpp`: buildings, vehicles, env maps, vertex colours)
instance geometry into RW's D3D9 layout (`RxD3D9ResEntryHeader`) and draw with D3D9 calls; the raster code
(`render/RasterTracking.cpp`) and `D3DResourceSystem` use D3D9 textures, surfaces and buffers. librw's GL3 backend
cannot serve them, so the port runs them as written on three layers, `src/` unchanged:

1. `d3d/`: an `IDirect3DDevice9` (and textures, surfaces, buffers, vertex declarations) on OpenGL 3, in librw's
   GL context. Fixed-function T&L, texture stages, fog and alpha test are one GL3 shader.
2. `rw/rw_internals.cpp`: RW's D3D9 driver functions the game calls (state caches `0x830b20`/`0x830b90`,
   samplers, `RwD3D9SetTexture`, vertex buffers, declarations, lights, draw calls) on that device. Each one's
   asm evidence is in its comment; `tools/rwasm.py` decodes device calls by vtable slot (Windows SDK 7.1 order).
3. RW D3D9 pipelines: a game `RxPipeline` is an `rw::ObjPipeline` whose render step is RW's D3D9 all-in-one
   node (instance into `RxD3D9ResEntryHeader`, then the game's instance and render callbacks). librw keeps
   rendering atomics; the game's pipelines plug into it. librw's own pipelines (default, skin) stay librw's.

Shaders: none to translate. `src/` creates no D3D9 shaders; its pipelines are fixed-function. The only shader
blobs in the exe are six ps_1_1 of RW's MatFX plugin (`0x8d10d8`–`0x8d1300`, created at `0x84a800` when the caps
report ps >= 1.1), and MatFX atomics render through librw on the port. A shader the port does need is decompiled
by hand and rewritten in GLSL (no bytecode translator).

Status of layer 1 (`d3d/`, GL3 builds only; step 4.2a):
- The full `IDirect3DDevice9` vtable (the compat `d3d9.h` has all 17 SDK interfaces in slot order). RW's
  `RwEngineStart` creates the device into `gDevice` (`0xd23768`); `RwCameraBeginUpdate` sets its view,
  projection and viewport, as RW's D3D9 driver does.
- Resources: vertex/index buffers, vertex declarations and FVFs, 2D/cube textures (A8R8G8B8, X8R8G8B8, 565,
  1555, 4444, A8, L8, A8L8, P8/A8P8 through palettes, DXT1–5), render-target textures, render-target and
  depth-stencil surfaces, system-memory surfaces; `UpdateSurface`/`UpdateTexture`/`StretchRect`/`ColorFill`/
  `GetRenderTargetData`. A librw raster can be a stage's texture (`Device::SetRasterTexture`).
- Fixed function (`d3d/ffshader.cpp`, the SDK documentation's formulas): transforms, pre-transformed vertices
  with D3D's pixel centres, 8 lights (directional/point/spot, material sources), texture coordinate generation
  and transforms, 4 texture stages with every blend op but bump mapping, alpha test, vertex/table/specular fog.
- Not emulated, logged once when used: vertex blending, user clip planes, two-sided stencil, gamma ramps,
  volume textures. Shaders, state blocks, patches stop with `GTA_PORT_TODO`. The caps report no shaders.
- GL state: the device sets what it needs before each draw, then gives librw back its VAO and frame buffer and
  calls `gl3::invalidateGlState()` (a local librw change, `third_party/librw/GTA.md`).
- Tested by `gta_rw_test` on GL3: 14 pixel checks (lighting, culling, depth against librw's wheels, point
  sampling, a render target and its orientation, `GetRenderTargetData`).

Status of layer 2 (`rw/rw_internals.cpp`, both builds; step 4.2b; on `RW_NULL` there is no device and the
caches alone run):
- 46 driver functions from `0x829d40`–`0x832c70`: render and texture-stage states, RW render states (the
  port's `RwRenderStateSet` sends librw its state and the device RW's D3D9 mapping, `0x832c70`; `Get` reads
  RW's caches, `0x832060`), the defaults RW sets at open (`0x831310`), `RwD3D9SetTexture` and texture samplers,
  shared static vertex buffers per stride, vertex declarations by element list, streams, indices, transforms,
  lights, the material from RW surface properties (`0x830d20`), Im2D primitives through a dynamic vertex buffer
  (`0x830350`), render targets, scene begin/end, multisample level (1), raster plugin registration/destroy.
- RW's driver sends render states from dirty lists before each draw (`0x830a50`); the port sends each at once
  (the device keeps the value a `Get` returns).
- Stops with `GTA_PORT_TODO`: a librw raster as render target (`0x82e6e0`), video mode change (`0x82ce90`).
- The driver's raster helpers for the game's raster code: size rounding `0x8335c0`, RGBA to pixel `0x833670`,
  pixel to RGBA `0x8338c0`, image/raster standard functions `0x833ac0`/`0x834a30` (librw's image calls).
- The RW plugin API (`rw/rwapi_plugins.cpp`): anisotropy (its byte drives the sampler in `RwD3D9SetTexture`),
  MatFX, UV animation, skin, HAnim key frames, RtAnim schemes (through stream thunks), RtQuatRotate.
- Open: librw's own render-state defaults are librw's, not RW's driver ones (`0x831310`: cull back, alpha test
  GREATER, blend SRCALPHA/INVSRCALPHA) until the game sets them.

Status of layer 3 (`rw/rw_pipeline.cpp`, both builds; step 4.3):
- `RxPipeline` is an `rw::ObjPipeline` (`rw/port_RxPipeline.h`, the `GTA_PORT` side of `include/RxPipeline.h`);
  the API the game's creators use (`0x83a000` create, `0x83b1e0` lock, `0x83b430` add the node, `0x83a790`
  unlock, `0x83b380` find by name, `0x83a070` destroy) builds one with RW's all-in-one node (`0x78cad0`) and its
  callback accessors (`0x78bb70`–`0x78bbd0`). librw calls `impl.render`, which runs the node's body (`0x78bde0`).
- The node: instancing (`0x78b150`: index buffers, strips to lists, per-mesh ranges), RW's default instance
  (`0x78c0b0`: declarations, static or dynamic streams, vertex data), reinstance (`0x78ca60`), lighting
  (`0x78bbf0`: ambient sum, directional and local lights as D3D lights, `0x78aa50`/`0x78ab80`/`0x78adf0`) and
  render (`0x78b5e0`: unlit black, lit/modulated texture stages) callbacks; the world transform (`0x82ed70`),
  `NORMALIZENORMALS`, clipping from the frustum test (`0x78b580`); dynamic vertex buffers (`0x82a240`/`0x82a320`).
- Port plugins hold what librw lacks: the resource entries of geometries and atomics (`repEntry`), the D3D9
  usage flags (`0x78d0b0`), the light index and attenuation (RW's plugin `0x505`). Entries live until their
  owner goes or the mesh serial changes; RW's resource-cache budget and LRU are not kept.
- Local lights come from librw's world list (RW walks the atomic's world sectors); `gRwEngineInstance->curWorld`
  is the camera's world from `RwCameraBeginUpdate`.
- Stops with `GTA_PORT_TODO`: morph-target interpolation (`0x788350`), tangents (`0x789610`), world sectors
  (instancing and frustum test), declaration types other than FLOAT3/DEC3N/FLOAT2.
- Tested by `gta_rw_test` on GL3: the wheels render through such a pipeline; a pixel check counts wheel pixels.
  `RW_TEST_PIPELINE` picks it: `rw` (default: RW's node with its default callbacks), `vehicle` (the game's own:
  its plugins, `Func_5f3990`/`Func_5f1840` create the pipelines, `SetVehicleAtomicRender` sets them, the render
  callback `0x5f5490` draws), `building` (`sw_trailer03.dff` from `gta3.img` on `SetBuildingPipeline_5f3910`),
  `vcol` (the same model through `SetupBuildingAtomic`: its night colours pick the vertex colour pipeline,
  `0x5f2dc0` blends night and day into the prelit colours) or `librw`. The building's textures are not loaded. The test must run with the display on (`caffeinate -u`): with the
  display asleep the vsync present blocks.
- The test links the game units it runs (`src/render/CustomPipelines.cpp`, `RenderWare/D3DResourceSystem.cpp`,
  `Core/Matrix.cpp`, `render/VisibilityPlugins.cpp`); every other game symbol they reference is a stand-in
  (`tests/game_standins.cpp`, regenerate with `python3 -I port/posix/tests/standins.py <build> gta_rw_test`):
  a function aborts with its name, a variable is zero bytes. `rw_test.cpp` defines the few the path needs
  (`CRGBA::CRGBA`, `CFx::GetFxQuality`: one-liners of units too large to link).
- 64-bit: librw rounds each plugin slot to `sizeof(void*)`; the game's plugin data is typed (no pointer in a
  4-byte field).

### Phase 3 notes

The Windows exe links by name (`tools/exe/build.py`; second names of a function: `tools/exe/second_names.txt`). The port
needs: (a) aliases of one address collapsed to one definition (`tools/dealias.py` helps); (b) globals
defined with their initial values from the original's `.data`/`.rdata` (a generator, like `data.obj`,
but emitting C++ definitions, with pointers in data turned into symbol references); (c) functions not yet
written: none may remain.
