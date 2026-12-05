#pragma once
// Records of the col accel cache (MODELS\CINFO.BIN, src/Collision/ColAccel.cpp): written while the level loads, read back later.
#include "Rect.h"
// both start as empty rects (in the original probably CRect's default ctor; CRect has none here, see Rect.h)
struct CColAccelIplBounds {
    CRect r;
    char rest[0x24];
    CColAccelIplBounds() {
        r.top = r.left = 1000000.0f;
        r.bottom = r.right = -1000000.0f;
    }
}; // 0x34 bytes
struct CColAccelColBounds {
    CRect r;
    char rest[0x8];
    CColAccelColBounds() {
        r.top = r.left = 1000000.0f;
        r.bottom = r.right = -1000000.0f;
    }
}; // 0x18 bytes
struct CColAccelEntry {
    int data[10];
    int colSlot;
    char slot;
    char flag;
    char pad[2];
}; // 0x30
// col accel IPL records (0x14): entity index, lod index, model, lod model, what to redo
struct CColAccelIpl {
    int entity, lod, model, lodModel;
    unsigned what;
};
// col def as copied into the level cache (0x2c by value; rect, model id range, flags)
struct CColBoundsRec {
    float left, bottom, right, top;
    short minId, maxId;
    char procedural, interior;
    short pad;
};
