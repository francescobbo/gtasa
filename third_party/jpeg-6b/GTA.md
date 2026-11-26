# libjpeg 6b as linked into gta-sa.exe

IJG jpeg-6b (jpegsrc.v6b.tar.gz, 1998), library sources only (`README` holds the IJG license).
In the exe at `0x5de8c0–0x5ec2c7` (from `jpeg_CreateCompress` to `jzero_far`), compiled by the same
VS2010 SP1 `cl` as the game.

Every function is annotated (`// 0xADDR target: _name`), so `./match` checks all 242 (all MATCH) and
`tools/exe/build.py` links them into our exe. `match.py` adds `/J` for this folder (`THIRD_PARTY_FLAGS`).
The game's own JPEG code linked in the middle (0x5ebb90-0x5ec1f3) is `src/unit_5ebb90.cpp`.

## Build settings (all proven by byte matches)

- Flags: the game's `/O2 /Oy- /Gy /GS-`, plus `/J` (unsigned `char`: `movzx` on `ehufsi[]`).
- `jconfig.h` = stock `jconfig.vc` (`boolean` = `unsigned char`: struct sizes 0x1b0 match).
- `jmorecfg.h`, edited vs stock:
  - `MAX_COMPONENTS 4` (`jpeg_set_colorspace` range check).
  - `RGB_PIXELSIZE 4` (RGBA input, `rgb_ycc_convert`).
  - Off: `DCT_ISLOW`, `DCT_IFAST`, `C_MULTISCAN_FILES`, `C_PROGRESSIVE`, `INPUT_SMOOTHING`,
    `D_MULTISCAN_FILES`, `D_PROGRESSIVE`, `SAVE_MARKERS`, `IDCT_SCALING`, `UPSAMPLE_MERGING`,
    `QUANT_1PASS`, `QUANT_2PASS`. Found by a greedy flip search; `DCT_ISLOW`, `SAVE_MARKERS` and
    `QUANT_1PASS` only removed unmatched functions, so they're weaker evidence.

## Rockstar's source edits

- `jmemnobs.c`: `jpeg_get_small/large` call the game allocator `0x778660(size, 0)`, `jpeg_free_*` call `0x778680`.
- `jerror.c`: message table is `{ "No errors", NULL }`, `last_jpeg_message = 1`, `error_exit` doesn't `exit()`.
- `jdmarker.c` `get_sof`: `return FALSE` after `ERREXIT(JERR_SOF_DUPLICATE)` (error_exit returns).

`tools/libfind.py` (search an exe range for every function of some .objs) found the matches; reuse it for the next library.
