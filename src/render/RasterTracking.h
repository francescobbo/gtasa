#pragma once

// declared for the units that call them (tools/declhome.py --move)
extern int gRasterExtOffset;                  // 0xbc60f0
extern IDirect3DDevice9* gDevice;   // 0xd23768
RwRaster* Func_4d71b0(int w, int h, D3DFORMAT fmt, unsigned flags);                       // 0x4d71b0: raster for a D3D format
