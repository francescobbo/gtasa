# libpng 1.0.12 as linked into gta-sa.exe

libpng 1.0.12 (libpng-1.0.12.tar.gz, sourceforge libpng10/older-releases), library sources only
(`LICENSE`). Built with zlib 1.1.3 (`../zlib-1.1.3`) by the same compiler: **MSVC 6.0 SP5 + Processor
Pack c2 13.00.9044** (`./cl6`, setup and evidence in `../zlib-1.1.3/GTA.md`), flags **`/O2 /Ob2`**.
`zlib.h` here is ours: a one-line forwarder to `../zlib-1.1.3/zlib.h`, so no extra `/I` is needed.

## Config (`pngconf.h` top, all proven by byte matches)

- `PNG_NO_STDIO`: `png_error`/`png_warning` call only the user callback, then `longjmp`
  (`__declspec(noreturn)` in our `setjmp.h`); no `png_init_io`, no default read/write/flush.
- `PNG_NO_PROGRESSIVE_READ` (+34 matches), `PNG_NO_WRITE_tIME`, `PNG_USER_MEM_SUPPORTED`
  (`png_create_struct_2`, `malloc_fn` at `png_struct+0x1ec`; `sizeof(png_struct)` = 0x1f4).
  Found by a greedy flip search over every `PNG_NO_*` switch; nothing else improved.
- `#pragma function(pow)`: `pow` is a plain cdecl call (`0x854ae0`), not the `/Oi` intrinsic `__CIpow`.

## Source edits

- Every float->integer cast (45 of them, in `pngrtran.c`, `pngset.c`, `pngwrite.c`, `pngwutil.c`) is
  `PNG_FTOI(x)`: a `__forceinline` helper taking a `float` and doing `fnstcw / fld / or ah,0xc /
  fldcw / fistp / fldcw` in `__asm` (defined in `pngconf.h`; its name is ours). The original has no
  `_ftol` calls at all; its 46 inlined sequences (`0x80572d`–`0x81090c`) all start from a `float`
  temporary. The argument must convert to `float` implicitly: an explicit `(float)` cast schedules the
  store differently (`png_set_cHRM`, `png_build_gamma_table`).

## In the exe

`0x804610–0x816200` and `0x816200–0x81bfa0` (`pngrutil`), interleaved with zlib (objects in link
order: `pngwrite`, `pngtrans`, `pngset`, `pngwio`, `png`, `pngerror` `0x807d00`, `pngread`, `pngget`,
`pngrtran`, `pngrio`, `pngwutil`, `pngmem` `0x813290`, `pngwtran`, zlib `deflate`/`crc32`/`inflate`
`0x813c90–0x816200`, `pngrutil` `0x816200–0x81bfa0`, then the rest of zlib up to `0x81fdd0`). Before
`0x804610` and after `0x81fdd0` is RenderWare.

**282 of 283 functions match** (`tools/libfind.py`; the whole range is covered, no unmatched bytes).
19 tiny functions match in several places (`png_get_copyright`-style `mov eax,imm; ret`, `png_set_expand`
& co., `png_create_read_struct`/`png_create_write_struct`, `png_get_uint_32`/`png_get_int_32`,
`png_write_oFFs`/`png_write_pHYs`); their addresses follow from the per-object order.
The one miss: `png_mmx_support` (`return -1`, end of `png.c`) isn't in the exe (`png_access_version_number`
at `0x807cf0` is followed directly by `png_error`); its source was probably removed. `pngvcrd.c` compiles to
nothing (no `PNG_USE_PNGVCRD`).
