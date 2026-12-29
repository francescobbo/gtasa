<div align="center">

<img src="docs/banner.jpg" alt="Grove Street sunset with a BMX and a CRT monitor showing MATCH" width="800" />

# 🌴 gta-sa-decomp

**Ah shit, here we go again. This time in C++.**

A matching decompilation of *Grand Theft Auto: San Andreas*<br>
PC, Steam v3.0 (`gta-sa.exe`, built 2014-12-01)

![Functions matching](https://img.shields.io/badge/functions_matching-80.9%25-brightgreen)
![Compiler](https://img.shields.io/badge/compiler-MSVC_16.00.40219.01-blue)
![Runs on](https://img.shields.io/badge/toolchain-Wine-8a2be2)
[![License: CC0](https://img.shields.io/badge/license-CC0_1.0-lightgrey)](LICENSE)

[Progress](#progress) · [How to run it](#how-to-run-it) · [How matching works](#how-matching-works) · [Layout](#layout) · [Docs](#documentation) · [Legal](#important-legal-notice)

</div>

---

We are rewriting *GTA: San Andreas* in C++ so that the **exact 2010 Microsoft compiler**
(`MSVC 16.00.40219.01`, `/O2 /Oy- /Gy /EHsc /GS-`) spits out the **exact same machine code**,
byte for byte, as the original `gta-sa.exe`. If a single register is swapped, the compiler
gets a 1-star wanted level and the function does not count.

## Progress

```text
Functions matching   ████████████████████████████████░░░░░░░░   12,003 / 14,831   (80.9%)
```

<sub>From a full `./match` run on 2026-12-26. Counts functions, not bytes, and includes
third-party code. Many of the largest boss-fight functions do not match yet.</sub>

- 🎯 **Match everything.** One `.cpp` per original object file, so the entire exe can be
  relinked from scratch.
- 🚲 **Run our own exe.** `./game run` builds `gta-sa-decomp.exe` from this source and
  launches it. The original goal was getting CJ onto a BMX — that's long done, the game
  is playable, and a 100% playthrough is underway.

## How to run it

**Requirements:** Linux with Wine, Python 3.11+, ~3 GB disk space, and a **Steam v3.0**
copy of *GTA: San Andreas* (the *Definitive Edition* won't work).

> [!IMPORTANT]
> **On macOS?** You can run `./match`, but the Windows exe won't run in Wine.
> Use the native port on branch `unix-port`: [`port/posix/README.md`](https://github.com/francescobbo/gtasa/blob/unix-port/port/posix/README.md).

**1. Install dependencies** *(optional: add `clang` for faster incremental rebuilds)*:

| Distro | Command |
|---|---|
| Arch | `sudo pacman -S wine 7zip msitools binutils` |
| Fedora | `sudo dnf install wine 7zip msitools binutils` |
| Debian / Ubuntu | `sudo dpkg --add-architecture i386 && sudo apt update && sudo apt install wine wine32:i386 7zip msitools binutils` |

**2. Copy your Steam v3.0 game files** *(delisted, but still in your library if owned; enable Steam Play compatibility on Linux to install)*:

```sh
mkdir -p ~/Projects
cp -r ~/.local/share/Steam/steamapps/common/"Grand Theft Auto San Andreas" ~/Projects/gta-sa
# Somewhere else? Set: export GTA_DIR=/path/to/your/gta-sa
```

**3. Clone, fetch the compilers, and play:**

```sh
git clone https://github.com/francescobbo/gtasa && cd gtasa
./setup      # downloads & unpacks ~250 MB of Microsoft compilers locally (safe to re-run)
./game run   # builds gta-sa-decomp.exe and launches it
```

First build takes 5–10 minutes on a fast machine (go grab two number 9s, a number 9 large,
and a number 6 with extra dip). Incremental builds take seconds. Use `./game` to build
without launching; see [`docs/exe-build.md`](docs/exe-build.md) for crash logs and flags.

## How matching works

You write C++:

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

A 16-year-old compiler under Wine gives you the exact bytes from the shipped binary:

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

And `./match` delivers the sweet sound of Mission Passed:

```console
$ ./match 0x542200
0x542200  MATCH   ?SetBit5@CBaseModelInfo@@QAEXH@Z  31b
```

All we had to do was follow the damn assembly, CJ. About 14,800 times.

```sh
./match 0x542200                       # compile + byte-compare one function
./match --file src/Entity/Entity.cpp   # one source file
python3 -I tools/relocs.py 0x542200    # check calls, globals and constants
./match                                # whole repository (slow)
```

Some analysis tools also need Ghidra: [`docs/setup.md`](docs/setup.md).

## Layout

| Path | Contents |
|---|---|
| `src/` | Reconstructed C++ units and their class headers |
| `include/` | Shared headers for classes and families not yet named by a unit |
| `third_party/` | Matching third-party library source and reconstructed library code |
| `tools/` | Matching, checking, analysis, and executable-build tools |
| `docs/` | Setup, techniques, binary facts, and tool documentation |
| `setup` | Get the compilers and libraries |
| `match` | Compile and byte-compare one function or all functions |
| `game` | Build our executable, and run it |

## Documentation

- [`docs/setup.md`](docs/setup.md) — what `./setup` installs and why, and the analysis tools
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
