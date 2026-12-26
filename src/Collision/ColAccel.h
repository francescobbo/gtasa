#pragma once
// Records of the col accel cache (MODELS\CINFO.BIN, src/Collision/ColAccel.cpp): written while the level loads, read back later.
#include "Rect.h"
#include "Vector.h"
// both start as empty rects (in the original probably CRect's default ctor; CRect has none here, see Rect.h)
struct CColAccelIplBounds {
    CRect r;
    char rest[0x24];
    CColAccelIplBounds() {
        r.top = r.left = 1000000.0f;
        r.bottom = r.right = -1000000.0f;
    }
}; // 0x34 bytes
// the level cache's col bounds record (the StoreColBounds / LoadColBounds accesses; 0x18 bytes)
struct CColAccelColBounds {
    CRect r;
    short minId, maxId; // +0x10
    char procedural, interior; // +0x14
    short pad;          // +0x16
    CColAccelColBounds() {
        r.top = r.left = 1000000.0f;
        r.bottom = r.right = -1000000.0f;
    }
}; // 0x18 bytes
struct CColAccelEntry {
    CVector vecMin;           // +0x0 the col model's box (CColModel::m_vecMin / m_vecMax) and bound sphere
    CVector vecMax;           // +0xc
    CVector boundSphereCenter; // +0x18
    float boundSphereRadius;  // +0x24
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

// declared for the units that call them (tools/declhome.py --move)
class CColModel;
class CIplDef;
struct CColDef;
extern int gColAccelCacheState; // 0xc510cc
void ColAccelAddIplEntities_5cd680(void** ents, int n, int i); // 0x5cd680
void ColAccelAdd_5cd260(int colSlot, CColModel* col); // 0x5cd260
void ColAccelFinish_5cd550(void** ents, int n);                // 0x5cd550
bool ColAccelIsCached(); // 0x5cd100
void ColAccelLoad_5cd300();                  // 0x5cd300
void EndColAccelCache();                                             // 0x5cd110
void StoreIplBounds_5cd500(int slot, CColAccelIplBounds def);       // 0x5cd500
void startCache();                                                  // 0x5cd7d0

// declared for the units that call them (tools/declhome.py --move)
CIplDef* GetCachedIplDef(CIplDef* out, int slot); // 0x5cd520
void LoadColBounds(CColDef* d);         // 0x5cd490
void StoreColBounds(CColDef d);         // 0x5cd400
