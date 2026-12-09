# Setup from scratch

- Packages: Wine (`pacman -S wine`), `7zip`, `msitools`, `ghidra`.
- **Compiler** (VS2010 SP1, MSVC 16.00.40219.01): download `VC-Compiler-KB2519277.exe`
  (https://download.microsoft.com/download/7/5/0/75040801-126C-4591-BCE4-4CD1FD1499AA/VC-Compiler-KB2519277.exe),
  `7z x` it, `msiextract vc_stdx86.msi`, copy `VC/bin`, `VC/include`, `VC/lib` into `msvc/`
  and the DLLs from `Common7/IDE` into `msvc/bin/`. Check: `./cl` → `Version 16.00.40219.01 for 80x86`.
- **Windows SDK 7.1** headers/libs (windows.h, objidl.h, wmsdk.h, kernel32.lib…): download
  `GRMSDK_EN_DVD.iso`
  (https://download.microsoft.com/download/F/1/0/F10113F5-B750-4969-A255-274341AC6BCE/GRMSDK_EN_DVD.iso),
  `7z x` it, `msiextract Setup/WinSDKBuild/WinSDKBuild_x86.msi`, copy
  `Microsoft SDKs/Windows/v7.1/Include` to `msvc/winsdk/Include` and the top-level `Lib/*.lib` (x86)
  to `msvc/winsdk/Lib`. `./cl` adds both paths.
- **Second compiler for zlib/libpng** (MSVC 6.0 SP5 + Processor Pack back end, `c2.dll` 13.00.9044;
  why: `third_party/zlib-1.1.3/GTA.md`). Into `msvc-6.0sp5pp/` (ignored), used by `./cl6`:
  1. VS6 SP5 is gone from Microsoft's server; Wayback's raw copy is cut off at 104,857,312 of
     136,410,832 bytes, but the cab we need is complete in it:
     `curl -o vs6sp5.exe 'http://web.archive.org/web/20070630184954id_/http://download.microsoft.com/download/vstudio60ent/SP5/Wideband-Full/WIN98Me/EN-US/vs6sp5.exe'`
  2. Cut out the embedded cabinet (`MSCF` at `0xec7c`) and unpack it (7z reports one error for the
     truncated end; ignore it), then the inner `VS6sp55.cab` (10,010,624 bytes):
     ```
     python3 -I -c "import sys; d=open(sys.argv[1],'rb').read(); open('outer.cab','wb').write(d[0xec7c:])" vs6sp5.exe
     7z x -y -oout outer.cab
     7z x -y -ocab5 out/VS6sp55.cab
     ```
  3. `mkdir -p msvc-6.0sp5pp/bin`, copy `cab5/vc98/bin/{cl.exe,c1.dll,c1xx.dll}` there and
     `cab5/os/system/vcpp.dll` as `c2.dll`: that is the Processor Pack back end (the same file is `c2.dll`
     in `vcpp5.exe`, https://download.microsoft.com/download/vb60ent/update/6/w9x2kxp/en-us/vcpp5.exe).
     Not `msvcep.dll`: that is SP5's own, older back end (12.00.8966).
  4. `mspdb60.dll` (imported by `cl`/`c1`/`c2`, only ever shipped with VC6 itself): build our stub with
     the VS2010 compiler from `tools/vc6/stub/`:
     ```
     cd tools/vc6/stub && ../../../cl /nologo /O1 /LD /GS- mspdb60.c /link /DEF:mspdb60.def /NODEFAULTLIB /NOENTRY /OUT:mspdb60.dll
     mv mspdb60.dll ../../../msvc-6.0sp5pp/bin/ && rm -f mspdb60.lib mspdb60.exp mspdb60.obj
     ```
  No installer, no registry. Headers are our own minimal C89 set in `tools/vc6/include` (VS2010's don't
  parse under VC6). Check: `./match 81db10` → `MATCH _adler32`. SHA-256 prefixes: `cl.exe`
  `1bf99f206271ecdb`, `c1.dll` `0792033fc3d2fec2`, `c1xx.dll` `f014b3bee650224a`, `c2.dll` `6c8e3988a5ccd69a`.
- **Ghidra project:** `/opt/ghidra/support/analyzeHeadless ghidra gta-sa -import ~/Projects/gta-sa/gta-sa.exe` (~2.5 min).

## clang-tidy

Install LLVM (`brew install llvm` on macOS) and put its `bin` directory on PATH.
For Homebrew, use `export PATH="$(brew --prefix llvm)/bin:$PATH"`, or set
`CLANG_TIDY=/opt/homebrew/opt/llvm/bin/clang-tidy` for the runner below.

From the repository root:

```sh
python3 -I tools/tidy.py src/Core/Vector.cpp
python3 -I tools/tidy.py src/Core/Vector.cpp src/Core/Matrix.cpp
```

The runner refreshes `build/clang/compile_commands.json` and the Windows-header
shim via `tools/clangdb.py`, then analyzes the requested game units with the
32-bit MSVC target. The MSVC and SDK headers above must be installed. It never
applies fixes. `.clang-tidy` enables a small set of bug checks; findings need
comparison against the original assembly, since matching code can be unusual.
Warnings are advisory; tool/parse failures return nonzero.

For additional clang-tidy options, invoke it directly after generating the database:

```sh
python3 -I tools/clangdb.py
clang-tidy -p build/clang src/Core/Vector.cpp
clang-tidy -p build/clang --verify-config src/Core/Vector.cpp
```

Editors should use `build/clang` as their compilation database directory (already
configured for clangd in `.clangd`). Avoid automatic fixes on save: even valid
rewrites can break byte matching. After intentional source changes, run the usual
matching and relocation checks.

## Regenerating the maps

Only needed after re-analysis:
```
/opt/ghidra/support/analyzeHeadless ghidra gta-sa -process gta-sa.exe -noanalysis -readOnly \
  -scriptPath tools/ghidra -postScript ExportFunctions.java "$PWD/build/functions.tsv"
python3 -I tools/libscan.py msvc/lib/libcmt.lib > build/libcmt_hits.txt
python3 -I tools/classmap.py > build/classes.tsv
python3 -I tools/unitmap.py > units.txt   # overwrites curation – diff first
```

## Checking relocation targets

`./match` masks relocated bytes, so a wrong callee/global still matches.
`python3 -I tools/relocs.py [<addr>] [-v]` checks every relocation of the matched functions against the
exe (annotations, `// 0x...` decl comments, imports, strings/constants, vtables, libcmt); exit 1 on a mismatch.
