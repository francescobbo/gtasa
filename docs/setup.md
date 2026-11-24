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
- **Ghidra project:** `/opt/ghidra/support/analyzeHeadless ghidra gta-sa -import ~/Projects/gta-sa/gta-sa.exe` (~2.5 min).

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
