// units.txt row 0x4fcb00-0x4fd1b1: CAEStaticChannel (RTTI).
#include "AEAudioChannel.h"
#define CB(o) (*(unsigned char*)((char*)this + (o)))

// 0x4fcb00
CAEStaticChannel::CAEStaticChannel(IDirectSound8* ds, short index, bool hw3d, int rate, unsigned short bits)
    : CAEAudioChannel(ds, index, rate, bits) {
    CB(0x60) = 0;
    CB(0x62) = 0;
    CB(0x8a) = hw3d;
}
