// 0x882760: a lone function between CRT objects (no unit row of its own; units.txt puts it in the
// libcmt range). Reads the D3D9 raster extension like the raster code in unit_4d3c7e.
extern int gRasterExtOffset; // 0xbc60f0

// Raster has an automatic mipmap flag (extension +0xa, high nibble).
// 0x882760
int RasterHasAutoMipFlag(void* raster) { return (((unsigned char*)raster)[gRasterExtOffset + 0xa] & 0xf0) != 0; }
