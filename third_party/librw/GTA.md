# librw as the macOS port's RenderWare

[librw](https://github.com/aap/librw) (MIT, `LICENSE`), commit `18532c2e13efbc1aa43f0b00b4459831f9414de0`
(2026-08-26): `src/`, `rw.h`, `args.h`. Not copied: `skeleton/`, `tools/`, premake and Docker files, upstream's
`src/CMakeLists.txt` (`port/posix/CMakeLists.txt` builds the `librw` target itself).

Used by branch `macos-port` only (phase 4 in `port/posix/README.md`). The Windows build links the original
RenderWare 3.6 in the exe and never sees this folder.

## What it is and is not

- Same file formats and versions as the game: DFF/TXD of RW 3.x, writes `0x36003` (3.6.0.3) by default.
  Checked: `models/generic/*.dff`, `wheels.txd`, `vehicle.txd`, `hud.txd`, `fonts.txd`, `particle.txd`,
  `misc.txd` load on the NULL backend (GTA's own plugin chunks are skipped).
- Same concepts (frames, atomics, clumps, plugins with offsets, pipelines, rasters), its own C++ API
  (`rw::Atomic::setGeometry`, not `RpAtomicSetGeometry`) and its own struct layouts. The port bridges both:
  shadow headers for the RW types `src/` reads fields of, and a C API shim for the RW functions it calls.

## Backends

- `NULL` (default): no rendering; loading, hierarchy, plugins.
- `GL3` (`-DGTA_LIBRW_GL3=ON`): OpenGL 3 on SDL3.

## Local changes

List every edit here (file, why), so that an update from upstream can reapply them.

- `src/texture.cpp`, `src/rwobjects.h`: `Texture::convertNativeOnRead` (default off). When set,
  `Texture::streamReadNative` converts the raster it read to the current platform
  (`Raster::convertTexToCurrentPlatform`). The game's TXDs hold D3D9 rasters; RW 3.6 gives the running driver's
  raster from a native read, and the game reads TXDs through several paths. The port sets it on GL3.
- `src/gl/gl3device.cpp`, `src/gl/rwgl3.h`: `gl3::invalidateGlState()`. The port's D3D9 device
  (`port/posix/d3d/`) draws with GL in librw's context and calls it afterwards: librw's cached GL state
  (blend, depth, cull, stencil, bound textures, framebuffer, program) is then re-applied on the next librw draw.
- `src/gl/glad/glad.c`, `find_coreGL`: a context newer than the requested version is clamped to the requested
  major *and* minor version. Upstream keeps the context's minor: macOS's 4.1 became 3.1, so the GL 3.2 and 3.3
  functions (samplers, `glDrawElementsBaseVertex`) stayed null. librw does not use them; the port's D3D9 device does.
