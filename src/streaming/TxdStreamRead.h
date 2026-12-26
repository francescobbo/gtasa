#pragma once

// declared for the units that call them (tools/declhome.py --move)
extern bool gAnisotropySupported; // 0xd1400c (TxdStreamRead.cpp)
RwTexture* Func_7650c0(RwTexture* tex, void* data);                                         // 0x7650c0: destroy callback
void* ReadTxdFirstHalf_765410(char* stream);                                             // (TxdStreamRead.cpp)
void* ReadTxdFromStream(void* stream);                                 // 0x765230
void* ReadTxdSecondHalf_765620(char* stream, void* txd);                                 // (TxdStreamRead.cpp)
