// AEStaticChannel.cpp (name inferred from class), units.txt row 0x4fcb00-0x4fd1b1: CAEStaticChannel (RTTI).
#include "AEAudioChannel.h"

// 0x4fcb00
CAEStaticChannel::CAEStaticChannel(IDirectSound8* ds, short index, bool hw3d, int rate, unsigned short bits)
    : CAEAudioChannel(ds, index, rate, bits) {
    field_60 = 0;
    field_62 = 0;
    m_bHw3d = hw3d;
}
