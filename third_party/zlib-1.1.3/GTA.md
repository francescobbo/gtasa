# zlib 1.1.3 as linked into gta-sa.exe

Stock zlib 1.1.3 (zlib-1.1.3.tar.gz from zlib.net/fossils), library sources only (`README` and
`zlib.h` hold the license). **No source or config edits.** Linked as part of RenderWare's PNG support
together with libpng 1.0.12 (`../libpng-1.0.12/GTA.md`), from the same compiler.

## Compiler

Not the game's VS2010: **MSVC 6.0 SP5 `cl`/`c1` (12.00.8804/8867) + Processor Pack `c2.dll` 13.00.9044**.
Its objects carry `@comp.id` prodid 48 (`Utc12_2_C`, "VS6 SP5 PP") build 9044, the Rich header entry with
121 objects (zlib + libpng are ~25 of them; the rest is presumably RenderWare's C code, unchecked). Tell-tale: bytes zero-extended with
`xor edx,edx; mov dl,[mem]` instead of `movzx` (`adler32`).

Set up as `msvc-6.0sp5pp/` + `./cl6` (not in git): `cl.exe`, `c1.dll`, `c1xx.dll` from Microsoft's
`vs6sp5.exe` (VS 6.0 SP5, inner cab `VS6sp55.cab`), `c2.dll` from Microsoft's `vcpp5.exe` (Processor
Pack 5; SP5 ships the same file as `vcpp.dll`). `mspdb60.dll` (only shipped with VC6 itself, used for
`/Zi`/`/Gm` only) is a stub built from `tools/vc6/stub/` (recipe in `docs/setup.md`). CRT headers are our own minimal C89 set in
`tools/vc6/include/` (VS2010's don't parse under VC6; `longjmp`/`exit`/`abort` are
`__declspec(noreturn)`, which libpng's `png_error` needs).

## Flags

`/O2 /Ob2` (no `/Oy-`, no `/GS-`: VC6 has no `/GS`). `/Ob2` is required (`deflateReset` inlined into
`deflateInit2_` etc.). Don't add an explicit `/Gy` (`/O2` already implies it): with it VC6 also emits
the inlined empty `tr_static_init`, which the original doesn't have.

## In the exe

Link order (by object): `deflate` `0x813c90–0x8158a0`, `crc32` `–0x8159f0`, `inflate` `–0x816200`,
then libpng's `pngrutil` (`0x816200–0x81bfa0`), then `zutil` `0x81bfa0`, `trees`, `adler32`, `infblock`,
`infcodes`, `inftrees`, `infutil`, `inffast` `–0x81fdd0`.

All 54 functions of the linked objects match (`tools/libfind.py`; `get_crc_table` = `0x8158a0` and
`zlibVersion` = `0x81bfa0`, by position, since a `mov eax,imm; ret` matches anywhere). Not linked: `gzio.c`,
`compress.c`, `uncompr.c` (nothing references them). Static helpers that `/Ob2` inlines (`read_buf`,
`lm_init`, `putShortMSB`, `flush_pending`, `init_block`, `gen_bitlen`, ...) have no code of their own.
