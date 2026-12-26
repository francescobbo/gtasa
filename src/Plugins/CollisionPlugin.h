#pragma once

// declared for the units that call them (tools/declhome.py --move)
void* ColPluginCopy(void* dst, const void* src, RwInt32, RwInt32);                   // 0x419b50
void* ColPluginDestructCB(void* obj, RwInt32, RwInt32);                              // 0x419b60
RwInt32 Func_419cf0(const void* obj, RwInt32 offset, RwInt32 size);                  // 0x419cf0 (the stream size callback)
bool Func_419d00(); // 0x419d00
void SetColModelInfo(CClumpModelInfo* mi);                                                   // 0x419d40
