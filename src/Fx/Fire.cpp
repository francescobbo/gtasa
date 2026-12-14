// Boundary: unproven: objmap medium/low; CFire and CFireMgr (names from the functions) in one address run 0x548a80-0x54a170
#include "Common.h"
#include "ShadowLights.h"
#include "ColourSet_577.h"
#include "RwFileFunctions.h"
#include "CColFileHeader.h"
#include "ColPoint.h"
#include "Maths.h"
#include "Rect.h"
#include "Pickups.h"
#include "Darkel.h"
#include "TheScriptsData.h"
#include "Sprite2d.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "AudioZones.h"
#include "RealTimeShadowManager.h"
#include "App.h"
#include "Text.h"
#include "Pad.h"
#include "AudioEngine.h"
#include "TaskManager.h"
#include "PedIntelligence.h"
#include "AudioEngine.h"
#include "Camera.h"
#include "Ped.h"
#include "Physical.h"
#include "Vehicle.h"
#include "PlayerPed.h"
#include "Automobile.h"
#include <new>
#include "Task.h"
#include "RGBA.h"
#include "PathFind.h"
#include "FxManager.h"
#include "BreakManager.h"
#include "InteriorMgr.h"
#include "ProcObjMan.h"
#include "WaterCreatureManager.h"
#include "Object.h"
#include "ColModel.h"
#include "ColData.h"
#include "Vector2D.h"
#include "Fire.h"
#include "VehicleModelInfo.h"
#include "EntryInfoNode.h"
#include "EntryInfoList.h"
#include "FireMgr.h"
#include "Vector.h"
#include "World.h"
#include "Fx.h"
#include "RpAtomic.h"
#include "ColData.h"
#include "DamageMgr.h"
#include "PedIntelligence.h"
#include "TaskManager.h"
#include "Pad.h"
#include "Cam.h"
#include "PtrVec.h"
#include "LoadMonitor.h"
#include <math.h>
#include <string.h>
#include <direct.h>
#include <stdio.h>
#include <ctype.h>
#include <windows.h>
#include <d3d9.h>
#include <dinput.h>
#include "RwGlobals.h"
#include "BaseModelInfo.h"
#include "StaticObjects.h"
#include "RwCamera.h"
#include "Timer.h"
#include "Zone.h"
#include "TimeInfo.h"
#include "IkMgr.h"
#include "MenuMgr.h"
#include "InterestingEvents.h"
#include "Im3DVertex.h"
#include "DataGlobalsC.h"
#include "OnscreenTimer.h"
#include "AEAudioGameState.h"
#include "List.h"
#include "Pools.h"
#include "PlayerInfo.h"
#include "PsGlobal.h"
#include "KeyboardState.h"
#include "MouseState.h"
#include "FileObjectInstance.h"
#include "ColPool.h"
#include "ControllerState.h"
#include "ControllerConfig.h"
#include "IKBone.h"
#include <vector>
#include "PtrListDouble.h"
#include "ControllerCameraDrafts.h"
#include "rw_api.h"
#include "TextFunctions.h"
#include "RwHelpers.h"
#include "Game.h"
class CEntity;
class CPed;
int RandomRange(int lo, int hi);                                                                                                                                             // 0x407320
int GetScriptThingHandle_488ad0(int index, unsigned char type);                                                                                                              // 0x488ad0
void ReportCrime(int type, CEntity* victim, CPed* by);                                                                                                                       // 0x541920
bool GetWaterLevelNoWaves_722bc0(float x, float y, float z, float* level, float* a, float* b);                                                                               // 0x722bc0
extern float gLODDistance;                                   // 0xccef24
float Func_734240();                                   // 0x734240
extern float gAspectRatio;                                 // 0xccef30
int RsCameraBeginUpdate(RwCamera* cam);                    // 0x6372a0
void Sprite2dInitPerFrame();                                           // 0x756aa0
void Func_541b70();                                                    // 0x541b70
void Func_761290();                                                    // 0x761290
void ShowFrame(RwCamera* cam);                                           // 0x637290
extern int gScreenH;                                                   // 0xca3db4
void Func_7612a0();         // 0x7612a0
float Func_734240();         // 0x734240
void Sprite2dInitPerFrame(); // 0x756aa0
extern CAudioEngine AudioEngine;               // 0x93c998
int RsCameraBeginUpdate(RwCamera* cam);                    // 0x6372a0: begin frame
void Func_7612a0();                                    // 0x7612a0
void FontRender();                                     // 0x737b80
void Func_541b70();                                    // 0x541b70
void Func_761290();                                    // 0x761290
void ShowFrame(RwCamera* cam);                           // 0x637290: show raster
extern float gAspectRatio;                                 // 0xccef30: aspect ratio
extern int gScreenH;                                             // 0xca3db4
extern CAudioEngine AudioEngine;                          // 0x93c998
extern int gScreenH;                         // 0xca3db4
void FontRender();                        // 0x737b80
extern char gCutsceneRunning;               // 0xbd6f3d
extern float gTimeStep; // 0xc0fd50
extern float gTimeStep;        // 0xc0fd50


struct RwRect;



// 0x548a80
float Func_548a80(float f) { return ceil(f); }

// 0x548aa0
float Func_548aa0(float f) { return ceil(f); }

// 0x548b60
CFire::~CFire() {}

// 0x548b80
void CFireMgr::Init() {
    for (int i = 0; i < 60; i++) {
        CFire* r = &records[i];
        r->pos.x = 0.0f;
        r->pos.y = 0.0f;
        r->pos.z = 0.0f;
        r->m_nTimeToBurn = 0;
        r->m_pEntityOnFire = 0;
        r->m_EntityStartedFire = 0;
        r->m_fxSysPtr = 0;
        r->m_nNumGenerationsAllowed = 0x64; // two byte stores: the compiler merges them into the original's single imm16 store
        r->m_RemovalDist = 0x3c;
        r->ScriptReferenceIndex = 1;
        r->m_flags = (r->m_flags & 0xfc) | 0x14;
        r->m_Strength = 1.0f;
        r->m_flags &= 0xf7;
    }
    m_nMaxGenerationsAllowed = 999999;
}

unsigned char gFireGrid[1024]; // 0xbfee48 32 x 32 bytes
// steps down one cell (by the frame counter) of the 32 x 32 byte map: 4 -> 0, 5 / 6 -> 4 / 5
// the active record nearest pos in 2d, without flag 8 / flag 2 as asked, not on a ped (+0x10 type 3)
// 0x548eb0
CFire* CFireMgr::Func_548eb0(CVector* pos, bool skip8, bool skip2) {
    float best = 3.402823466e+38f;
    CFire* r = 0;
    for (int i = 0; i < 60; i++) {
        CFire* f = &records[i];
        if (!(f->m_flags & 1))
            continue;
        if (skip2 && (f->m_flags & 2))
            continue;
        if (skip8 && (f->m_flags & 8))
            continue;
        CEntity* e = f->m_pEntityOnFire;
        if (e && ((char)e->m_typeStatus & 7) == 3)
            continue;
        float dx = f->pos.x - pos->x;
        float dy = f->pos.y - pos->y;
        float d = dy * dy + dx * dx + 0.0f;
        if (d < best) {
            r = f;
            best = d;
        }
    }
    return r;
}

// 0x549220 target: ?Func_549220@CFire@@QAEXXZ
__declspec(noinline) void CFire::Func_549220() {
    if (!(m_flags & 1))
        return;
    m_nTimeToBurn = 0;
    m_flags = m_flags & 0xf6 | 0x10;
    if (m_fxSysPtr) {
        m_fxSysPtr->Kill();
        m_fxSysPtr = 0;
    }
    CEntity* e = m_pEntityOnFire;
    if (e) {
        unsigned char t = (char)e->m_typeStatus & 7;
        if (t == 3)
            ((CPed*)e)->m_pFire = 0;
        else if (t == 2)
            ((CVehicle*)e)->m_pFire = 0;
        if (m_pEntityOnFire)
            m_pEntityOnFire->CleanUpOldReference((CEntity**)&m_pEntityOnFire);
        m_pEntityOnFire = 0;
    }
}

// 0x548e90
int CFireMgr::CountActiveUnmarkedFires() {
    int count = 0;
    CFire* fire = records;
    int remaining = 60;
    do {
        if ((fire->m_flags & 1) && !(fire->m_flags & 2))
            ++count;
        ++fire;
    } while (--remaining);
    return count;
}

// 0x549280
void CFireMgr::ExtinguishPoint(float x, float y, float z, float r) {
    CFire* f = records;
    int n = 60;
    do {
        if (f->m_flags & 1) {
            float d = (y - f->pos.y) * (y - f->pos.y) + (x - f->pos.x) * (x - f->pos.x) + (z - f->pos.z) * (z - f->pos.z);
            if (d < r * r) {
                f->m_flags &= 0xfd;
                f->Func_549220();
            }
        }
        f++;
    } while (--n);
}

// 0x549540
void CFireMgr::ClearMarkedFire(short slot) {
    CFire* fire = &records[slot];
    if (fire->m_flags & 2) {
        fire->m_flags &= 0xfd;
        fire->Func_549220();
    }
}

// every fire's +0 bit 1 cleared
// 0x5495e0
void CFireMgr::ClearAllScriptFireFlags() {
    for (int i = 0; i < 0x3c; i++)
        records[i].m_flags &= 0xfd;
}

// 0x5495f0
CFire* CFireMgr::SetFireFlagBit2(short slot, unsigned char enabled) {
    if (enabled) {
        records[slot].m_flags |= 4;
        return &records[slot];
    }
    records[slot].m_flags &= 0xfb;
    return &records[slot];
}

// 0x549620
CVector* CFireMgr::GetFirePosition(short slot) { return &records[slot].pos; }

// 0x549960
void UpdateFireGridCell() {
    unsigned x = gFrameCounter & 31;
    unsigned y = (gFrameCounter >> 5) & 31;
    unsigned char (*grid)[32] = (unsigned char (*)[32])gFireGrid; // the 32 x 32 view: a switch on grid[x][y] gives the original's registers
    switch (grid[x][y]) {
    case 5:
    case 6:
        grid[x][y]--;
        break;
    case 4:
        grid[x][y] = 0;
        break;
    }
}

// 0x549a70
CFire::CFire() {
    CVector zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    this->ScriptReferenceIndex = 1;
    this->pos = zero;
    this->m_Strength = 1.0f;
    unsigned char f = this->m_flags & 0xf4 | 0x14;
    this->m_nTimeToBurn = 0;
    this->m_pEntityOnFire = 0;
    this->m_EntityStartedFire = 0;
    this->m_flags = f;
    this->m_fxSysPtr = 0;
    this->m_nNumGenerationsAllowed = 0x64; // two byte stores: the compiler merges them into the original's single imm16 store
    this->m_RemovalDist = 0x3c;
}

// 0x89abe0 target: ??__EgStatic_89abe0@@YAXXZ
// 0x89d6b0 target: ??__FgStatic_89abe0@@YAXXZ
CStaticLifetimeAnchor gStatic_89abe0;
// the object is not identifiable: its dtor is empty
// 0x89abf0 target: ??__EgStatic_89abf0@@YAXXZ
// 0x89d6c0 target: ??__FgStatic_89abf0@@YAXXZ
CStaticLifetimeAnchor gStatic_89abf0;
// 0x89ab30 target: ??__EgFireManager@@YAXXZ
// 0x89d680 target: ??__FgFireManager@@YAXXZ
CFireMgr gFireManager; // 0xbff250

// 0x548ac0
CVector2D CopyXY(const CVector& src) {
    return CVector2D(src.x, src.y);
}

// 0x548ae0
CVector* CVehicleModelInfo::GetDummyPos(int param_2) {
    return &this->m_pVehicleStruct->m_avDummyPos[param_2];
}

// 0x548b00
void CFire::Func_548b00() {
    CVector zero = CVector(0.0f, 0.0f, 0.0f);
    this->ScriptReferenceIndex = 1;
    this->pos = zero;
    this->m_Strength = 1.0f;
    unsigned char flags = this->m_flags & 0xf4 | 0x14; // the ctor's flags store (+0x0)
    this->m_nTimeToBurn = 0;
    this->m_pEntityOnFire = 0;
    this->m_EntityStartedFire = 0;
    this->m_flags = flags;
    this->m_fxSysPtr = 0;
    // two byte stores: matches the original's single imm16 store
    this->m_nNumGenerationsAllowed = 0x64;
    this->m_RemovalDist = 0x3c;
}

// 0x5496e0
int CFireMgr::GetNumFiresInArea(float param_2, float param_3, float param_4, float param_5, float param_6, float param_7) {
    float* pfVar1;
    int iVar2;
    int iVar3;

    iVar2 = 0;
    // the original walks one float pointer at the first record's y (+0x8) over six records (10 floats each) per pass;
    // the CFire* form (records[k].pos) scheduled the loop setup differently (99%)
    pfVar1 = &records[0].pos.y;
    iVar3 = 10;
    do {
        if (((*(unsigned char*)&pfVar1[-2] & 1) != 0) && ((*(unsigned char*)&pfVar1[-2] & 2) == 0) &&
            (param_2 <= pfVar1[-1]) && (pfVar1[-1] <= param_5) &&
            (param_3 <= pfVar1[0]) && (pfVar1[0] <= param_6) &&
            (param_4 <= pfVar1[1]) && (pfVar1[1] <= param_7)) {
            iVar2 = iVar2 + 1;
        }
        if (((*(unsigned char*)&pfVar1[8] & 1) != 0) && ((*(unsigned char*)&pfVar1[8] & 2) == 0) &&
            (param_2 <= pfVar1[9]) && (pfVar1[9] <= param_5) &&
            (param_3 <= pfVar1[10]) && (pfVar1[10] <= param_6) &&
            (param_4 <= pfVar1[11]) && (pfVar1[11] <= param_7)) {
            iVar2 = iVar2 + 1;
        }
        if (((*(unsigned char*)&pfVar1[0x12] & 1) != 0) && ((*(unsigned char*)&pfVar1[0x12] & 2) == 0) &&
            (param_2 <= pfVar1[0x13]) && (pfVar1[0x13] <= param_5) &&
            (param_3 <= pfVar1[0x14]) && (pfVar1[0x14] <= param_6) &&
            (param_4 <= pfVar1[0x15]) && (pfVar1[0x15] <= param_7)) {
            iVar2 = iVar2 + 1;
        }
        if (((*(unsigned char*)&pfVar1[0x1c] & 1) != 0) && ((*(unsigned char*)&pfVar1[0x1c] & 2) == 0) &&
            (param_2 <= pfVar1[0x1d]) && (pfVar1[0x1d] <= param_5) &&
            (param_3 <= pfVar1[0x1e]) && (pfVar1[0x1e] <= param_6) &&
            (param_4 <= pfVar1[0x1f]) && (pfVar1[0x1f] <= param_7)) {
            iVar2 = iVar2 + 1;
        }
        if (((*(unsigned char*)&pfVar1[0x26] & 1) != 0) && ((*(unsigned char*)&pfVar1[0x26] & 2) == 0) &&
            (param_2 <= pfVar1[0x27]) && (pfVar1[0x27] <= param_5) &&
            (param_3 <= pfVar1[0x28]) && (pfVar1[0x28] <= param_6) &&
            (param_4 <= pfVar1[0x29]) && (pfVar1[0x29] <= param_7)) {
            iVar2 = iVar2 + 1;
        }
        if (((*(unsigned char*)&pfVar1[0x30] & 1) != 0) && ((*(unsigned char*)&pfVar1[0x30] & 2) == 0) &&
            (param_2 <= pfVar1[0x31]) && (pfVar1[0x31] <= param_5) &&
            (param_3 <= pfVar1[0x32]) && (pfVar1[0x32] <= param_6) &&
            (param_4 <= pfVar1[0x33]) && (pfVar1[0x33] <= param_7)) {
            iVar2 = iVar2 + 1;
        }
        pfVar1 = pfVar1 + 0x3c;
        iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
    return iVar2;
}

// 0x549300
// Partial reconstruction. Unwritten call paths stop at their original addresses.
bool CFireMgr::Extinguish(CVector p, float r, float a) {
    CFireMgr* param_1 = this;
    float param_2 = p.x, param_3 = p.y, param_4 = p.z, param_5 = r, param_6 = a;
    float* pfVar1;
    unsigned char bVar2;
    unsigned int uVar3;
    int iVar4;
    int iVar5;
    CFire* rec;
    CVector local_34;
    CVector local_28;
    CVector local_1c;
    float local_10;
    float local_c;
    int local_8;

    bVar2 = 0;
    rec = &param_1->records[0];
    local_8 = 0x3c;
    do {
        if ((rec->m_flags & 1) != 0) {
            pfVar1 = &rec->pos.x;
            local_c = param_5 * param_5;
            if ((param_4 - rec->pos.z) * (param_4 - rec->pos.z) +
                    (param_2 - *pfVar1) * (param_2 - *pfVar1) +
                    (param_3 - rec->pos.y) * (param_3 - rec->pos.y) <
                local_c) {
                local_10 = rec->m_Strength;
                local_1c.x = *pfVar1;
                local_1c.y = rec->pos.y;
                local_1c.z = rec->pos.z;
                rec->m_Strength = rec->m_Strength - (param_6 / (float)50.0) * gTimeStep;
                uVar3 = rand();
                local_c = (float)((uVar3 & 0xff) - 0x80);
                local_1c.x = (float)(int)local_c * (float)0.009999999776482582 + local_1c.x;
                uVar3 = rand();
                local_c = (float)((uVar3 & 0xff) - 0x80);
                local_1c.y = (float)(int)local_c * (float)0.009999999776482582 + local_1c.y;
                uVar3 = rand();
                local_c = (float)(uVar3 & 0xff);
                local_1c.z = (float)(int)local_c * (float)0.004999999888241291 + local_1c.z;
                local_28.x = 0;
                local_28.y = 0;
                local_28.z = 0.8f;
                local_34.x = 0;
                local_34.y = 0;
                local_34.z = 1.4f;
                CFxPrtMult prt((float)1.0, (float)1.0, (float)1.0, 0.6f, 0.75f, (float)0.0, 0.4f);
                gFx.prt_smokeII_3_expand->AddParticle(&local_1c, &local_28, (float)0.0, &prt, (-1.0f), 1.2f, 0.6f, false);
                gFx.prt_smokeII_3_expand->AddParticle(&local_1c, &local_34, (float)0.0, &prt, (-1.0f), 1.2f, 0.6f, false);
                rec->m_flags = rec->m_flags | 8;
                if (rec->m_Strength >= 0.0) {
                    iVar4 = (int)local_c; // _ftol of the float at [ebp-0xc]
                    iVar5 = (int)rec->m_Strength; // _ftol of [esi]
                    if (iVar4 != iVar5) {
                        rec->Draft_5491a0((void*)pfVar1, 0);
                    }
                } else {
                    rec->Func_549220();
                }
                bVar2 = 1;
            }
        }
        rec = rec + 1;
        local_8 = local_8 + -1;
    } while (local_8 != 0);
    return bVar2;
}

// ---- Rough first drafts for 41 unstarted functions in Pad.cpp ----

short NumberOfScriptSearchLights; // 0xb02d9c
extern char gCutsceneRunning;            // 0xbd6f3d
extern unsigned char gFireGrid[1024]; // 0xbfee48
char gDoingCarCollisions; // 0xc100bb name: Android CWorld::bDoingCarCollisions (cleared in ReInitGameObjectVariables)
extern int gScreenH;             // 0xca3db4
extern float gLODDistance;           // 0xccef24

// Thiscall targets of CGame::ReInitGameObjectVariables / CGame::Shutdown: the object each one takes in ecx is cast from the global.

// 0x5491a0
void CFire::Draft_5491a0(void* pos, RwMatrix* mat) {
    if (this->m_fxSysPtr != 0) {
        this->m_fxSysPtr->Kill();
        this->m_fxSysPtr = 0;
    }
    CFxSystem* fx;
    if (this->m_Strength <= 1.0f) {
        fx = gFxManager.CreateFxSystemByName("fire", (CVector*)pos, mat, 1);
    } else {
        if (2.0f < this->m_Strength)
            fx = gFxManager.CreateFxSystemByName("fire_large", (CVector*)pos, mat, 1);
        else
            fx = gFxManager.CreateFxSystemByName("fire_med", (CVector*)pos, mat, 1);
    }
    this->m_fxSysPtr = fx;
    if (fx != 0) {
        fx->Play();
    }
}

// 0x549520
bool CFireMgr::IsScriptFireExtinguished(short slot) {
    return (records[slot].m_flags & 1) ? false : true;
}

// 0x549560
void CFireMgr::RemoveAllScriptFires() {
    CFire* p = records;
    for (int i = 0; i < 0x3c; i++, p++) {
        unsigned char flags = p->m_flags;
        if (flags & 2) {
            flags &= 0xfd;
            p->m_flags = flags;
            if (flags & 1) {
                p->m_nTimeToBurn = 0;
                p->m_flags = (flags & 0xf6) | 0x10;
                if (p->m_fxSysPtr != 0) {
                    p->m_fxSysPtr->Kill();
                    p->m_fxSysPtr = 0;
                }
                CEntity* ent = p->m_pEntityOnFire;
                if (ent != 0) {
                    unsigned char t = ent->m_typeStatus & 7;
                    if (t == 3)
                        ((CPed*)ent)->m_pFire = 0;
                    else if (t == 2)
                        ((CVehicle*)ent)->m_pFire = 0;
                    if (p->m_pEntityOnFire != 0)
                        p->m_pEntityOnFire->CleanUpOldReference(&p->m_pEntityOnFire);
                    p->m_pEntityOnFire = 0;
                }
            }
        }
    }
}

// 0x549640
int CFireMgr::GetNumFiresInRange(CVector* pos, float radius) {
    CFire* p = records;
    int count = 0;
    int i = 0x3c;
    do {
        if ((p->m_flags & 1) && !(p->m_flags & 2)) {
            volatile float px = pos->x;
            volatile float py = pos->y;
            volatile float ex = p->pos.x;
            volatile float ey = p->pos.y;
            float dx = ex - px;
            float dy = ey - py;
            if (sqrtf(dx * dx + dy * dy) <= radius)
                count++;
        }
        p++;
    } while (--i != 0);
    return count;
}

// 0x5499a0
void CFireMgr::DestroyAllFxSystems() {
    CFire* p = records;
    for (int i = 0; i < 0x3c; i++, p++) {
        if ((p->m_flags & 1) && p->m_fxSysPtr != 0) {
            gFxManager.DestroyFxSystem(p->m_fxSysPtr);
            p->m_fxSysPtr = 0;
        }
    }
}

// the inlined start of CFire::Draft_5491a0 (CreateFxSysForStrength)
static __forceinline void StartFx_5499e0(CFire* f, CVector* pos) {
    if (f->m_fxSysPtr != 0) {
        f->m_fxSysPtr->Kill();
        f->m_fxSysPtr = 0;
    }
    CFxSystem* fx;
    if (1.0f < f->m_Strength) {
        if (2.0f < f->m_Strength)
            fx = gFxManager.CreateFxSystemByName("fire_large", pos, (RwMatrix_fx*)0, 1);
        else
            fx = gFxManager.CreateFxSystemByName("fire_med", pos, (RwMatrix_fx*)0, 1);
    } else {
        fx = gFxManager.CreateFxSystemByName("fire", pos, (RwMatrix_fx*)0, 1);
    }
    f->m_fxSysPtr = fx;
    if (fx != 0)
        fx->Play();
}
// 0x5499e0
void CFireMgr::CreateAllFxSystems() {
    CFire* p = records;
    int i = 0x3c;
    do {
        if ((p->m_flags & 1) && p->m_fxSysPtr == 0)
            StartFx_5499e0(p, &p->pos);
        p++;
    } while (--i);
}

// 0x549b00
void CFireMgr::Shutdown() { // clears the script flag and extinguishes every active fire
    CFire* r = records;
    int n = 0x3c;
    do {
        r->m_flags &= 0xfd;
        unsigned char b = r->m_flags;
        if (b & 1) {
            CFxSystem* fx = r->m_fxSysPtr;
            r->m_nTimeToBurn = 0;
            r->m_flags = b & 0xf6 | 0x10;
            if (fx != 0) {
                fx->Kill();
                r->m_fxSysPtr = 0;
            }
            CEntity* ent = r->m_pEntityOnFire;
            if (ent != 0) {
                unsigned char t = ent->m_typeStatus & 7;
                if (t == 3)
                    ((CPed*)ent)->m_pFire = 0;
                else if (t == 2)
                    ((CVehicle*)ent)->m_pFire = 0;
                if (r->m_pEntityOnFire != 0)
                    r->m_pEntityOnFire->CleanUpOldReference(&r->m_pEntityOnFire);
                r->m_pEntityOnFire = 0;
            }
        }
        r++;
    } while (--n != 0);
}

// 0x549b70
CFire* CFireMgr::GetNextFreeFire(bool force) {
    for (int i = 0; i < 0x3c; i++) {
        if ((records[i].m_flags & 3) == 0)
            return &records[i];
    }
    if (force) {
        for (int i = 0; i < 0x3c; i++) {
            CFire* p = &records[i];
            if (((p->m_flags & 2) == 0) || ((p->m_flags & 0x10) == 0)) {
                p->m_flags &= 0xfd;
                if (p->m_flags & 1) {
                    p->m_nTimeToBurn = 0;
                    p->m_flags = (p->m_flags & 0xf6) | 0x10;
                    if (p->m_fxSysPtr != 0) {
                        p->m_fxSysPtr->Kill();
                        p->m_fxSysPtr = 0;
                    }
                    CEntity* ent = p->m_pEntityOnFire;
                    if (ent != 0) {
                        unsigned char t = ent->m_typeStatus & 7;
                        if (t == 3)
                            ((CPed*)ent)->m_pFire = 0;
                        else if (t == 2)
                            ((CVehicle*)ent)->m_pFire = 0;
                        if (p->m_pEntityOnFire != 0)
                            p->m_pEntityOnFire->CleanUpOldReference(&p->m_pEntityOnFire);
                        p->m_pEntityOnFire = 0;
                    }
                }
                return p;
            }
        }
    }
    return 0;
}

// 0x549c30
CFire* CFireMgr::StartFireAt(CVector pos, float size, int a5, CEntity* creatorRef, int time, int genArg, int) { // last arg never read (ret 0x24)
    float x = pos.x, y = pos.y, z = pos.z;
    CEntity* creator = creatorRef;
    char gen = (char)genArg;
    float waterZ = 0.0f;
    if (GetWaterLevelNoWaves_722bc0(x, y, z, &waterZ, 0, 0) && z < waterZ)
        return 0;
    for (int i = 0; i < 0x3c; i++) {
        if ((records[i].m_flags & 3) == 0) {
            CFire* p = &records[i];
            p->m_flags = (p->m_flags & 0xfd) | 0x15;
            p->pos.x = x;
            p->pos.y = y;
            p->pos.z = z;
            int now = gTimeMs;
            int rnd = rand();
            float fTime = (float)time;
            if (time < 0)
                fTime += 4.2949673e+09f;
            float fNow = (float)now;
            if (now < 0)
                fNow += 4.2949673e+09f;
            p->m_nTimeToBurn = (int)(fNow + fTime * (((float)rnd / (float)32767.0) * (float)0.2999999523162842 + (float)1.0));
            if (p->m_pEntityOnFire != 0)
                p->m_pEntityOnFire->CleanUpOldReference(&p->m_pEntityOnFire);
            p->m_flags &= 0xf7;
            p->m_pEntityOnFire = 0;
            if (p->m_EntityStartedFire != 0)
                p->m_EntityStartedFire->CleanUpOldReference(&p->m_EntityStartedFire);
            p->m_EntityStartedFire = (CEntity*)(intptr_t)(void*)creator;
            int g = (int)gen;
            if (gFireManager.m_nMaxGenerationsAllowed <= gen)
                g = gFireManager.m_nMaxGenerationsAllowed;
            p->m_nNumGenerationsAllowed = (unsigned char)g;
            p->m_Strength = 1.0f;
            if (creator != 0)
                creator->RegisterReference(&p->m_EntityStartedFire);
            p->Draft_5491a0(&p->pos, 0);
            return p;
        }
    }
    return 0;
}

// 0x549da0
CFire* CFireMgr::StartFire(CPhysical* entityP, CEntity* creatorP, float size, int a4, int time, int genArg) {
    CEntity* entity = (CEntity*)entityP;
    CEntity* creator = creatorP;
    unsigned char gen = (unsigned char)genArg;
    unsigned char t = entity->m_typeStatus & 7;
    if (t == 3) {
        if (((CPed*)entity)->m_pFire != 0)
            return 0;
        if (!((CPed*)entity)->IsPedInControl())
            return 0;
        if (((CPhysical*)entity)->m_physicalFlags & 0x80000)
            return 0;
    } else if (t == 2) {
        if (((CVehicle*)entity)->m_pFire != 0)
            return 0;
        if (((CVehicle*)entity)->m_nVehicleType == 0 && (unsigned int)((CAutomobile*)entity)->m_damageManager.GetEngineStatus() > 0xe0)
            return 0;
        if (((CPhysical*)entity)->m_physicalFlags & 0x80000)
            return 0;
    } else if (t == 4 && ((CObject*)entity)->m_fire != 0) {
        return 0;
    }
    int i = 0;
    while ((records[i].m_flags & 3) != 0) {
        i++;
        if (i >= 0x3c)
            return 0;
    }
    CFire* p = &records[i];
    t = entity->m_typeStatus & 7;
    if (t == 3) {
        ((CPed*)entity)->m_pFire = p;
        FindPlayerPed(-1);
        if (creator != 0) {
            if (((CPed*)entity)->m_pedType == 6)
                ReportCrime(0xe, entity, (CPed*)creator);
            else
                ReportCrime(0xd, entity, (CPed*)creator);
        }
    } else if (t == 2) {
        ((CVehicle*)entity)->m_pFire = p;
        if (creator != 0)
            ReportCrime(0xf, entity, (CPed*)creator);
    } else if (t == 4) {
        ((CObject*)entity)->m_fire = p;
    }
    float* pos = entity->m_matrix ? &entity->m_matrix->pos.x : &entity->m_placement.x;
    p->m_Strength = 1.0f;
    p->pos.x = pos[0];
    p->pos.y = pos[1];
    p->m_flags = (p->m_flags & 0xf5) | 0x11;
    p->pos.z = pos[2];
    if (((entity->m_typeStatus & 7) == 3) && ((CPed*)entity)->IsPlayer()) {
        p->m_nTimeToBurn = gTimeMs + 0x91d;
    } else if ((entity->m_typeStatus & 7) == 2) {
        p->m_nTimeToBurn = RandomRange(0, 1000) + 3000 + gTimeMs;
    } else {
        p->m_nTimeToBurn = RandomRange(0, 1000) + gTimeMs + time;
    }
    if (p->m_pEntityOnFire != 0)
        p->m_pEntityOnFire->CleanUpOldReference(&p->m_pEntityOnFire);
    p->m_pEntityOnFire = entity;
    entity->RegisterReference(&p->m_pEntityOnFire);
    if (p->m_EntityStartedFire != 0)
        p->m_EntityStartedFire->CleanUpOldReference(&p->m_EntityStartedFire);
    p->m_EntityStartedFire = (CEntity*)(intptr_t)creator;
    if (creator != 0)
        creator->RegisterReference(&p->m_EntityStartedFire);
    p->m_flags |= 4;
    if (gFireManager.m_nMaxGenerationsAllowed <= (char)gen)
        gen = (unsigned char)gFireManager.m_nMaxGenerationsAllowed;
    p->m_nNumGenerationsAllowed = gen;
    p->Draft_5491a0(&p->pos, 0);
    return p;
}

// 0x549fb0
int CFireMgr::StartScriptFire(CVector* posV, CPhysical* entityP, float a3, int a4, unsigned char genU, int size) {
    CVector* pos = posV;
    CEntity* entity = (CEntity*)entityP;
    char gen = (char)genU;
    if (entity != 0) {
        unsigned char t = entity->m_typeStatus & 7;
        if (t == 3) {
            CFire* f = ((CPed*)entity)->m_pFire;
            if (f != 0) {
                f->m_flags &= 0xfd;
                f->Func_549220();
            }
        } else if (t == 2) {
            CFire* f = ((CVehicle*)entity)->m_pFire;
            if (f != 0) {
                f->m_flags &= 0xfd;
                f->Func_549220();
            }
            if (((CVehicle*)entity)->m_nVehicleType == 0 && (unsigned int)((CAutomobile*)entity)->m_damageManager.GetEngineStatus() > 0xe0)
                ((CAutomobile*)entity)->m_damageManager.SetEngineStatus(0xd7);
        }
    }
    CFire* p = GetNextFreeFire(true);
    if (p == 0)
        return -1;
    p->m_flags |= 7;
    p->pos.x = pos->x;
    p->pos.y = pos->y;
    p->m_flags = (p->m_flags & 0xf7) | 0x10;
    p->pos.z = pos->z;
    int g = (int)gen;
    if (gFireManager.m_nMaxGenerationsAllowed <= gen)
        g = gFireManager.m_nMaxGenerationsAllowed;
    p->m_nNumGenerationsAllowed = (unsigned char)g;
    if (p->m_pEntityOnFire != 0)
        p->m_pEntityOnFire->CleanUpOldReference(&p->m_pEntityOnFire);
    p->m_pEntityOnFire = entity;
    if (entity != 0)
        entity->RegisterReference(&p->m_pEntityOnFire);
    if (p->m_EntityStartedFire != 0)
        p->m_EntityStartedFire->CleanUpOldReference(&p->m_EntityStartedFire);
    p->m_EntityStartedFire = 0;
    p->m_Strength = (float)size;
    float localPos[3] = {0.0f, 0.0f, 0.0f};
    float* fxPos = &pos->x;
    bool createFx = true;
    if (entity != 0) {
        unsigned char t = entity->m_typeStatus & 7;
        if (t == 3) {
            ((CPed*)entity)->m_pFire = p;
            float* ep = entity->m_matrix ? &entity->m_matrix->pos.x : &entity->m_placement.x;
            localPos[0] = ep[0];
            localPos[1] = ep[1];
            localPos[2] = ep[2];
            fxPos = localPos;
        } else if (t == 2) {
            ((CVehicle*)entity)->m_pFire = p;
            float* ep = entity->m_matrix ? &entity->m_matrix->pos.x : &entity->m_placement.x;
            localPos[0] = ep[0];
            localPos[1] = ep[1];
            localPos[2] = ep[2];
            fxPos = localPos;
        } else {
            createFx = false;
        }
    }
    if (createFx)
        p->Draft_5491a0(fxPos, 0);
    return GetScriptThingHandle_488ad0(((intptr_t)p - (intptr_t)this) / (int)sizeof(CFire), 5);
}

// 0x54a170
char StartFireAt(CVector pos, int gen, int a5, char script, float dist) {
    char ret = 0;
    unsigned char* cell = gFireGrid + (((int)pos.x & 0x1f) << 5) + ((int)pos.y & 0x1f);
    if (*cell != 0)
        return ret;
    int freeCount = 0;
    for (CFire* p = gFireManager.records; (intptr_t)p < (intptr_t)(gFireManager.records + 0x3c); p++) {
        if ((p->m_flags & 1) == 0 && ++freeCount >= 6)
            goto found;
    }
    return 0;
found:
    CColPoint colBuf;
    float hitZ = pos.z - dist;
    CVector startPos = pos;
    if (!ProcessVerticalLine(&startPos, hitZ, &colBuf, (CEntity**)&hitZ, 1, 0, 0, 0, 0, 0, 0))
        return 0;
    ret = script;
    startPos.z = colBuf.point.z;
    *cell = 6;
    CFire* f = gFireManager.StartFireAt(startPos, 0.8f, 1, 0, 20000, gen, ret == 0);
    if (!f)
        return 0;
    f->m_flags = ((ret & 1) << 1) | (f->m_flags & 0xed);
    return 1;
}
