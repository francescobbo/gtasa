<div align="center">

# 🌴 gta-sa-decomp

**Ah shit, here we go again. This time in C++.**

A matching decompilation of *Grand Theft Auto: San Andreas*<br>
PC, Steam v3.0 (`gta-sa.exe`, built 2014-12-01)

![Functions matching](https://img.shields.io/badge/functions_matching-80.9%25-brightgreen)
![Compiler](https://img.shields.io/badge/compiler-MSVC_16.00.40219.01-blue)
![Runs on](https://img.shields.io/badge/toolchain-Wine-8a2be2)
[![License: CC0](https://img.shields.io/badge/license-CC0_1.0-lightgrey)](LICENSE)

[Progress](#progress) · [Quick start](#quick-start) · [Layout](#layout) · [Docs](#documentation) · [Legal](#important-legal-notice)

</div>

---

## What is this?

C++ source that gives back the **same machine code** as the original game when the
original compiler builds it (MSVC 16.00.40219.01, `/O2 /Oy- /Gy /EHsc /GS-`).
A function counts as done only when its bytes match.

You write this:

```cpp
// 0x542200
void CBaseModelInfo::SetBit5(int a0) {
    if (a0) {
        m_nFlags |= 32;
        return;
    }
    m_nFlags &= 65503;
}
```

The 2010 compiler gives you this, which is exactly what the game contains:

```asm
55              push ebp
8b ec           mov  ebp, esp
83 7d 08 00     cmp  dword ptr [ebp+0x8], 0x0
74 09           je   0x542212
66 83 49 12 20  or   word ptr [ecx+0x12], 0x20
5d              pop  ebp
c2 04 00        ret  0x4
b8 df ff 00 00  mov  eax, 0xffdf
66 21 41 12     and  word ptr [ecx+0x12], ax
5d              pop  ebp
c2 04 00        ret  0x4
```

And the tool gives its verdict:

```console
$ ./match 0x542200
0x542200  MATCH   ?SetBit5@CBaseModelInfo@@QAEXH@Z  31b
```

Now repeat about 14,800 times.

## Progress

```text
Functions matching   ████████████████████████████████░░░░░░░░   12,003 / 14,831   (80.9%)
```

<sub>From a full `./match` run on 2026-12-26. This counts functions, not bytes, and
includes third-party code. Many of the largest functions do not match yet.</sub>

**The missions:**

- 🎯 **Match everything.** Each `.cpp` maps to one original object file, so that the
  complete executable can be relinked one day.
- 🚲 **Run our own exe.** `./game run` builds the game from this source, runs it, and
  reports a crash or a freeze. The first goal was to get CJ on
  a BMX. That is long done: the game is playable and fairly stable, and a 100%
  playthrough is in progress.

## Requirements

- A legally owned Steam v3.0 `gta-sa.exe` (`GTA_EXE` points at it; default
  `~/Projects/gta-sa/gta-sa.exe`).
- Python 3.
- For byte matching and building: Wine, MSVC 16.00.40219.01, Windows SDK 7.1, and
  the additional toolchains described in [`docs/setup.md`](docs/setup.md).
- To regenerate the function list (`build/functions.tsv`): Ghidra at `/opt/ghidra`.

## Quick start

Start with [`docs/setup.md`](docs/setup.md) for toolchain setup.

```sh
export GTA_EXE=/path/to/gta-sa.exe

./match 0x542200                       # compile + byte-compare one function
./match --file src/Entity/Entity.cpp   # one source file
python3 -I tools/relocs.py 0x542200    # check calls, globals and constants
./match                                # whole repository (slow)
```

To build and run the reconstructed executable (requires game assets in `GTA_DIR`,
default `~/Projects/gta-sa`):

```sh
./game                                 # build
./game run                             # build and play
```

## Layout

| Path | Contents |
|---|---|
| `src/` | Reconstructed C++ units and their class headers |
| `include/` | Shared headers for classes and families not yet named by a unit |
| `third_party/` | Matching third-party library source and reconstructed library code |
| `tools/` | Matching, checking, analysis, and executable-build tools |
| `docs/` | Setup, techniques, binary facts, and tool documentation |
| `match` | Compile and byte-compare one function or all functions |
| `game` | Build our executable, and run it |

## Documentation

- [`docs/setup.md`](docs/setup.md) — toolchain and setup from scratch
- [`docs/binary-facts.md`](docs/binary-facts.md) — layout and facts about the original binary
- [`docs/matching-patterns.md`](docs/matching-patterns.md) — patterns known to produce matching code
- [`docs/large-functions.md`](docs/large-functions.md) — strategy for large functions
- [`docs/runtime-bugs.md`](docs/runtime-bugs.md) — checks for behaviour in non-matching code
- [`docs/c2.md`](docs/c2.md) — compiler-tracing diagnostics via c2scope
- [`docs/exe-build.md`](docs/exe-build.md) — building and running our executable
- [`docs/cleanup-acceptance.md`](docs/cleanup-acceptance.md) — class cleanup criteria

## Prior art

Two projects were extremely valuable to this one:

- [**gtasa-android-matching**](https://github.com/Almamu/gtasa-android-matching): a matching
  decompilation of the Android version (v2.10). It was the first reference for many
  functions, names and class layouts.
- [**gta-reversed**](https://github.com/gta-reversed/gta-reversed): a reimplementation of the
  PC version 1.0 US. It was a reference for names, structures and behaviour.

Thank you to everyone who worked on them.

## Important legal notice

This repository contains **no game executable, game assets, or other Rockstar
Games / Take-Two Interactive content**. You must supply your own legally owned copy
of the Steam v3.0 `gta-sa.exe` and game files to use the matching and executable
tools.

The reconstructed source describes and derives from the behaviour of the original
game binary. Grand Theft Auto, Rockstar Games, and related names and marks belong to
their respective owners. This project is unofficial and is not affiliated with or
endorsed by Rockstar Games or Take-Two Interactive.

## License

The project's own source code, documentation, and tools are dedicated to the public
domain under **CC0 1.0 Universal** (see [`LICENSE`](LICENSE)).

Third-party components in `third_party/` keep their own licenses; see
[`THIRD_PARTY_NOTICES.md`](THIRD_PARTY_NOTICES.md). This dedication does not grant
rights to the original game, its assets, its trademarks, or any extracted data.
