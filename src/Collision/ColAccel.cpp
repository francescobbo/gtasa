#include "ColDef.h"
#include "StreamingInfo_407.h"
#include "Placeable.h"
#include "Vector.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "Pool.h"
#include "ColAccel.h"
#include "IplDef.h"
#include "ColModel.h"
#include "Entity.h"
#include <new>
#include <stdlib.h>
#include "PedModelInfo.h"
#include "TimeInfo.h"
#include "BaseModelInfo.h"
#include "VehicleModelInfo.h"
#include "DataGlobalsC.h"
#include "Camera.h"
#include "ColStore.h"
#include "FileIO.h"
int* gColAccelSectionSize; // 0xc510c4

// Unit 0x5cd100-0x5cddb0 (split from Collision/BoxOwner.cpp; start: low objmap boundary, end of the CCutsceneObject
// object): collision accel cache (0x5cd100..0x5cd7d0), then trivial functions
int gColAccelCacheState; // 0xc510cc

int gColModelPoolSize; // 0xc510c8 col model pool size
CColAccelIplBounds* gColAccelIplBounds; // 0xc510c0 256 entries
CColAccelColBounds* gColAccelColBounds; // 0xc510bc 256 entries
CColAccelEntry* gColAccelColItems; // 0xc510d0
int gColAccelNumColItems; // 0xc510d4
// new col model: CColModel::operator new (0x41a9b0) and its ctor (thiscall at 0x41a8c0, returns this), defined in Collision/ColModel.cpp
CColAccelIpl* gColAccelIplItems; // 0xc510d8
int gColAccelNumIplItems; // 0xc510dc
int gColAccelNumSections; // 0xc510e0
int gColAccelNumColBounds; // 0xc510e4
const char* gColAccelCacheName = "MODELS\\CINFO.BIN"; // 0x943c08 "MODELS\CINFO.BIN"
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies).
float gGameAccelerationConst_ColAccel = 0.0004f; // 0x943c00
// 0x89b7c0 target: ??__EgGameAccelerationConstX10_ColAccel@@YAXXZ
float gGameAccelerationConstX10_ColAccel = gGameAccelerationConst_ColAccel * 10.0; // 0xc510b8

template <class P, class T>
static void InitPool(P* p, int n) {
    p->objects = (T*)operator new(n * sizeof(T));
    p->flags = (PoolFlags*)operator new(n);
    p->owns = true;
    p->size = n;
    p->firstFree = -1;
    for (int i = 0; i < n; i++) {
        p->flags[i].free = 1;
        p->flags[i].id = 0;
    }
}

// 0x5cd100
bool ColAccelIsCached() { return gColAccelCacheState == 2; }

// keeps a copy of the col model for the cache while it is being built (state 1)
// 0x5cd260
void ColAccelAdd_5cd260(int colSlot, CColModel* col) {
    if (gColAccelCacheState != 1)
        return;
    CColAccelEntry& e = gColAccelColItems[gColAccelNumColItems];
    e.colSlot = colSlot;
    e.vecMin = col->m_vecMin;
    e.vecMax = col->m_vecMax;
    e.boundSphereCenter = col->m_boundSphere.m_center;
    e.boundSphereRadius = col->m_boundSphere.m_radius;
    e.slot = col->m_colSlot;
    e.flag = col->m_flags & 1;
    gColAccelNumColItems++;
}

// draft: the original has a SEH frame (scope table 0x88a24b) around the loop, not reproduced here
// 0x5cd300
void ColAccelLoad_5cd300() {
    if (gColAccelCacheState != 2)
        return;
    for (int i = 0; i < gColAccelNumColItems; i++) {
        CColAccelEntry& e = gColAccelColItems[i];
        CColModel* col = new CColModel;
        col->m_vecMin = e.vecMin;
        col->m_vecMax = e.vecMax;
        col->m_boundSphere.m_center = e.boundSphereCenter;
        col->m_boundSphere.m_radius = e.boundSphereRadius;
        col->m_colSlot = e.slot;
        col->m_flags ^= (e.flag ^ col->m_flags) & 1;
        gModelInfos[e.colSlot]->SetColModel(col, true);
        IncludeModelIndex_41b5b0((unsigned char)e.slot, e.colSlot);
    }
}

// records the next col slot's bounds in the level cache
// 0x5cd400
void StoreColBounds(CColDef d) {
    CColAccelColBounds* r = &gColAccelColBounds[gColAccelNumColBounds];
    memcpy(r, &d, 4 * sizeof(float));
    gColAccelColBounds[gColAccelNumColBounds].minId = d.minId;
    gColAccelColBounds[gColAccelNumColBounds].maxId = d.maxId;
    gColAccelColBounds[gColAccelNumColBounds].procedural = d.procedural;
    gColAccelColBounds[gColAccelNumColBounds].interior = d.interior;
    gColAccelNumColBounds++;
}

// the next col slot's bounds from the level cache
// 0x5cd490
void LoadColBounds(CColDef* d) {
    CColAccelColBounds r = gColAccelColBounds[gColAccelNumColBounds];
    memcpy(d, &r, 4 * sizeof(float)); // the rect is copied with integer moves, as in StoreColBounds
    d->minId = r.minId;
    d->maxId = r.maxId;
    d->procedural = r.procedural;
    d->interior = r.interior;
    ++gColAccelNumColBounds;
}

// end of the level-load cache: written out when it was being built (state 1), then freed
// 0x5cd110
void EndColAccelCache() {
    if (gColAccelCacheState == 1) {
        FILE* f = FileOpenWrite(gColAccelCacheName);
        FileWrite(f, &gColAccelNumColItems, 4);
        FileWrite(f, gColAccelColItems, gColAccelNumColItems * 0x30);
        FileWrite(f, &gColAccelNumSections, 4);
        FileWrite(f, gColAccelSectionSize, gColAccelNumSections * 4);
        FileWrite(f, gColAccelIplBounds, 0x3400);
        FileWrite(f, &gColAccelNumColBounds, 4);
        FileWrite(f, gColAccelColBounds, gColAccelNumColBounds * 0x18);
        FileWrite(f, &gColAccelNumIplItems, 4);
        FileWrite(f, gColAccelIplItems, gColAccelNumIplItems * 0x14);
        FileClose(f);
    }
    if (gColAccelIplItems) {
        operator delete[](gColAccelIplItems);
        gColAccelIplItems = 0;
    }
    if (gColAccelColItems) {
        operator delete[](gColAccelColItems);
        gColAccelColItems = 0;
    }
    operator delete[](gColAccelSectionSize);
    gColAccelSectionSize = 0;
    operator delete[](gColAccelIplBounds);
    gColAccelIplBounds = 0;
    operator delete[](gColAccelColBounds);
    gColAccelColBounds = 0;
    gColAccelCacheState = 0;
}

// 0x5cd500
void StoreIplBounds_5cd500(int slot, CColAccelIplBounds def) { gColAccelIplBounds[slot] = def; }

// end of an IPL file for the col accel cache: replays its records (cached) or records where they end
// 0x5cd550
void ColAccelFinish_5cd550(void** ents, int) {
    if (gColAccelCacheState == 2) {
        if (gColAccelNumIplItems < gColAccelSectionSize[gColAccelNumSections]) {
            do {
                CColAccelIpl& r = gColAccelIplItems[gColAccelNumIplItems];
                if (r.what & 1)
                    ((CEntity*)ents[r.lod])->m_flags |= 0x100000;
                if (r.what & 8)
                    gModelInfos[r.model]->m_nFlags |= 0x20;
                if (r.what & 4)
                    gModelInfos[r.model]->m_fDrawDistance = 400.0f;
                if (r.what & 2) {
                    CBaseModelInfo* m = gModelInfos[r.model];
                    gModelInfos[r.lodModel]->DeleteCollision();
                    gModelInfos[r.lodModel]->SetColModel(m->m_pColModel, false);
                }
                gColAccelNumIplItems++;
            } while (gColAccelNumIplItems < gColAccelSectionSize[gColAccelNumSections]);
            gColAccelNumSections++;
            return;
        }
    } else {
        if (gColAccelCacheState != 1)
            return;
        gColAccelSectionSize[gColAccelNumSections] = gColAccelNumIplItems;
    }
    gColAccelNumSections++;
}

// records what 0x5cf8a0 did for entity i (big building, shared col, lod flags) while building the cache
// 0x5cd680
void ColAccelAddIplEntities_5cd680(void** ents, int n, int i) {
    if (gColAccelCacheState != 1)
        return;
    CEntity* e = (CEntity*)ents[i];
    CEntity* l = e->m_lod;
    short lodModel = l->m_modelIndex;
    unsigned what = 0;
    int model = e->m_modelIndex;
    if (e->m_numLodChildren || gModelInfos[model]->m_fDrawDistance * gCamera.LODDistMultiplier > 300.0f)
        what = 8;
    int lod = -1;
    for (int k = 0; k < n; k++)
        if (ents[k] == l) {
            lod = k;
            break;
        }
    if (l->m_numLodChildren == 1) {
        if (e->m_flags & 0x100000)
            what |= 1;
        CColModel* col = gModelInfos[model]->m_pColModel;
        if (gModelInfos[lodModel]->m_pColModel != col && col)
            what |= 2;
    } else if (gModelInfos[model]->m_nFlags & 0x20)
        what |= 4;
    if (what) {
        CColAccelIpl& r = gColAccelIplItems[gColAccelNumIplItems];
        r.entity = i;
        r.lod = lod;
        r.model = model;
        r.lodModel = lodModel;
        r.what = what;
        gColAccelNumIplItems++;
    }
}

// level-load caches: 256 IPL-file (0x34) and 256 col-file (0x18) bound records (empty rects) and 64 ints (one count per IPL file)
// (the same three new[]; then also reads the cache file)
// 0x5cd7d0
void startCache() {
    gColModelPoolSize = gColModelPool->size;
    gColAccelSectionSize = new int[64];
    gColAccelIplBounds = new CColAccelIplBounds[256];
    gColAccelColBounds = new CColAccelColBounds[256];
}

// 0x5cd890
const char* Func_5cd890(const char* s, int c) { return strchr(s, c); } // a jump to strchr (0x8533d0)

// 0x5cd8a0
void CBaseModelInfo::Func_5cd8a0(int a0) {
    if (a0) {
        m_nFlags |= 2;
        return;
    }
    m_nFlags &= 65533;
}

// 0x5cd8c0
void CBaseModelInfo::Func_5cd8c0(int a0) {
    if (a0) {
        m_nFlags |= 4;
        return;
    }
    m_nFlags &= 65531;
}

// 0x5cd8e0
void CBaseModelInfo::Func_5cd8e0(int a0) {
    if (a0) {
        m_nFlags |= 8;
        return;
    }
    m_nFlags &= 65527;
}

// 0x5cd900
void CBaseModelInfo::Func_5cd900(int a0) {
    if (a0) {
        m_nFlags |= 16;
        return;
    }
    m_nFlags &= 65519;
}

// 0x5cd920
void CBaseModelInfo::Func_5cd920(int a0) {
    if (a0) {
        m_nFlags |= 64;
        return;
    }
    m_nFlags &= 65471;
}

// 0x5cd940
void CBaseModelInfo::Func_5cd940(short a0) { m_nObjectInfoIndex = a0; }

// 0x5cd950
void CBaseModelInfo::Func_5cd950(int a0) {
    if (a0) {
        m_nFlags |= 256;
        return;
    }
    m_nFlags &= 65279;
}

// 0x5cdaa0
void CBaseModelInfo::Func_5cdaa0(int a0) {
    if (a0) {
        m_nFlags |= 1024;
        return;
    }
    m_nFlags &= 64511;
}

// 0x5cdb30
void CTimeInfo::Func_5cdb30(char a0, char a1) {
    on = a0;
    off = a1;
}

// 0x5cdb50
void CTimeInfo::Func_5cdb50(short a0) { otherModel = a0; }

// 0x5cdb60
void CBaseModelInfo::Func_5cdb60(int a0) {
    if (a0) {
        m_nFlags |= 256;
        return;
    }
    m_nFlags &= 65279;
}

// 0x5cdb90
void CBaseModelInfo::Func_5cdb90(int a0) {
    if (a0) {
        m_nFlags |= 1024;
        return;
    }
    m_nFlags &= 64511;
}

// 0x5cdbe0
void CVehicleModelInfo::Func_5cdbe0(int a0) { m_nVehicleType = a0; }

// 0x5cdbf0
void CVehicleModelInfo::Func_5cdbf0(short a0, float a1, float a2) {
    m_fWheelSizeFront = a1;
    m_nWheelModelIndex = a0;
    m_fWheelSizeRear = a2;
}

// 0x5cdc30
void CVehicleModelInfo::Func_5cdc30(short a0) { m_nHandlingId = a0; }

// 0x5cdc40
void CVehicleModelInfo::Func_5cdc40(char a0) { m_nVehicleClass = a0; }

// 0x5cdc50
void CVehicleModelInfo::Func_5cdc50(short a0) { field_52 = a0; }

// 0x5cdc60
void CVehicleModelInfo::Func_5cdc60(char a0) { field_4e = a0; }

// 0x5cdc70
void CVehicleModelInfo::Func_5cdc70(int a0) { field_54 = a0; }

// 0x5cdc80
void CVehicleModelInfo::Func_5cdc80(int a0, short a1) { m_anUpgrades[a0] = a1; }

// 0x5cdca0
void CVehicleModelInfo::Func_5cdca0(char a0) { field_4f = a0; }

// 0x5cdcb0
void CPedModelInfo::Func_5cdcb0(int a0) { m_nAnimType = a0; }

// 0x5cdcc0
void CPedModelInfo::Func_5cdcc0(int a0) { m_nPedType = a0; }

// 0x5cdcd0
void CPedModelInfo::Func_5cdcd0(int a0) { m_nStatType = a0; }

// 0x5cdce0
void CPedModelInfo::Func_5cdce0(short a0) { m_nCarsCanDriveMask = a0; }

// 0x5cdcf0
void CPedModelInfo::Func_5cdcf0(char a0) { field_3a = a0; }

// 0x5cdd00
void CPedModelInfo::Func_5cdd00(short a0) { m_nPedFlags = a0; }

// 0x5cdd10
void CPedModelInfo::Func_5cdd10(char a0, char a1) {
    m_nRadio1 = a0;
    m_nRadio2 = a1;
}

// 0x5cdd30
void CPedModelInfo::Func_5cdd30(short a0) { m_nAudioPedType = a0; }

// 0x5cdd40
void CPedModelInfo::Func_5cdd40(short a0) { m_nFirstVoice = a0; }

// 0x5cdd60
void CPedModelInfo::Func_5cdd60(short a0) { m_nLastVoice = a0; }

// 0x5cdd70
void CPedModelInfo::Func_5cdd70(short a0) { m_nNextVoice = a0; }

// 0x5cdd80
void Func_5cdd80(CStreamingInfo* a0) { gStreamingInfoBase = (CStreamingInfo*)(intptr_t)a0; }


// 0x5cd980
void CBaseModelInfo::Func_5cd980(int param_2) {
    if (param_2 != 0) {
        this->m_nFlags = this->m_nFlags & 0xa7ff | 0x2000;
    }
    return;
}

// 0x5cd9b0
void CBaseModelInfo::Func_5cd9b0(int param_2) {
    if (param_2 != 0) {
        this->m_nFlags = this->m_nFlags & 0xafff | 0x2800;
    }
    return;
}

// 0x5cd9e0
void CBaseModelInfo::Func_5cd9e0(int param_2) {
    if (param_2 != 0) {
        this->m_nFlags = this->m_nFlags & 0xb7ff | 0x3000;
    }
    return;
}

// 0x5cda10
void CBaseModelInfo::Func_5cda10(int param_2) {
    if (param_2 != 0) {
        this->m_nFlags = this->m_nFlags & 0xbfff | 0x3800;
    }
    return;
}

// 0x5cda40
void CBaseModelInfo::Func_5cda40(int param_2) {
    if (param_2 != 0) {
        this->m_nFlags = this->m_nFlags & 0x8fff | 0x800;
    }
    return;
}

// 0x5cda70
void CBaseModelInfo::Func_5cda70(int param_2) {
    if (param_2 != 0) {
        this->m_nFlags = this->m_nFlags & 0x97ff | 0x1000;
    }
    return;
}

// 0x5cdad0
void CBaseModelInfo::Func_5cdad0(int param_2) {
    if (param_2 != 0) {
        this->m_nFlags = this->m_nFlags & 0xd7ff | 0x5000;
    }
    return;
}

// 0x5cdb00
void CBaseModelInfo::Func_5cdb00(int param_2) {
    if (param_2 != 0) {
        this->m_nFlags = this->m_nFlags & 0xdfff | 0x5800;
    }
    return;
}

// 0x5cdc10
void CVehicleModelInfo::Func_5cdc10(int param_2, float param_3, float param_4) {
    this->m_fBikeSteerAngle = (float)param_2;
    this->m_fWheelSizeFront = param_3;
    this->m_fWheelSizeRear = param_4;
    return;
}

// 0x5cdbc0
// (+0x32 is the vehicle's game-name area, see VehicleModelInfo.h)
void CVehicleModelInfo::Func_5cdbc0(char* param_2) {
    strncpy(this->m_szGameName, (const char*)param_2, (size_t)8);
    return;
}

// 0x5cd520
CIplDef* GetCachedIplDef(CIplDef* param_1, int param_2) {
    CIplDef* out = param_1; // hidden result pointer, returned in eax
    CColAccelIplBounds* src = gColAccelIplBounds + param_2;
    *param_1 = *(CIplDef*)src; // the original copies the 0x34-byte record as 13 dwords
    return out;
}

// 0x5cdd90
// Returns the part after the last '\\' of a path, or the path itself if there is none.
char* Func_5cdd90(char* path) {
    char* p = strrchr(path, '\\');
    if (p != 0)
        return p + 1;
    return path;
}
