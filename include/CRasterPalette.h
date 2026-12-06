#pragma once
// The palette block of a palettised (P8) D3D9 texture, CRasterExt::palette (RwD3D9Raster.h). The first 0x400 bytes are
// the 256 PALETTEENTRY values the device takes (SetPaletteEntries gets the block itself: 0x4d6a60, 0x4d4720); the palette
// id that FreePaletteId takes is the dword at +0x400 (written by 0x4d5800, read by 0x4d5b90 and 0x4d4720 / 0x4d6a60).
#include <windows.h>

struct CRasterPalette {
    PALETTEENTRY entries[0x100]; // +0x0 the 256 entries, 4 bytes each: peRed, peGreen, peBlue, peFlags
    unsigned id;                 // +0x400 palette id
};
typedef char CRasterPalette_size_check[sizeof(CRasterPalette) == 0x404 || sizeof(void*) != 4 ? 1 : -1];
