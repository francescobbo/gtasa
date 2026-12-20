#include <stddef.h>
// Boundary: unproven: objmap low confidence; split by CPhoneBoothList by address (0x458120-0x45f3e0), with CAnimBlendAssociation accessors and CPickup accessors inside the range. gta-reversed addresses and names were not used as proof.
#include "Common.h"
#include "Maths.h"
#include "Pad.h"
#include "HandlingMgr.h"
#include "World.h"
#include "StaticObjects.h"
#include "DataGlobals.h"
#include "StreamingInfo_407.h"
#include "PathNode.h"
#include "NodeAddress.h"
#include "PathIntersectionInfo.h"
#include "PhoneBooth.h"
#include "Garage.h"
#include "HandlingData.h"
#include "VehicleModelInfo.h"
#include "Weapon.h"
#include "AnimBlendAssoc.h"
#include "AnimManager.h"
#include "Vector2D.h"
#include "Pickup.h"
#include "Automobile.h"
#include "Bike.h"
#include "Bmx.h"
#include "Boat.h"
#include "Heli.h"
#include "Plane.h"
#include "MonsterTruck.h"
#include "QuadBike.h"
#include "Trailer.h"
#include "AudioEngine.h"
#include "Fx.h"
#include "FxManager.h"
#include "HudColours.h"
#include "TaskManager.h"
#include "Wanted.h"
#include "PathFind.h"
#include "PointRoute.h"
#include "AutoPilot.h"
#include "CarPathLink.h"
#include "StoredCar.h"
#include "PlayerInfo.h"
#include "Text.h"
#include "Camera.h"
#include "Ped.h"
#include "Vehicle.h"
#include "Object.h"
#include <stddef.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <stdio.h>
#include "HashSlotAccessors.h"
#include "RGBA.h"
#include "DamageMgr.h"
#include "Entity.h"
#include "BaseModelInfo.h"
#include "ColModel.h"
#include "ColData.h"
#include "PlayerPed.h"
#include "PedIntelligence.h"
#include "Timer.h"
#include "Sector.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "Pool.h"
#include "Building.h"
#include "Pools.h"
#include "OnscreenTimer.h"
#include "SearchGridCell.h"
#include "CIntList8.h"
#include "rw_api.h"
#include "CPathSearchLink.h"
#include "RunningScript.h"
#include "GameLogic.h"


extern int gScreenW; // 0xca3db0
extern int gScreenH; // 0xca3db4
extern CNodeAddress gS_9ef5bc[8]; // 0x9ef5bc (defined below); also read as dwords
extern int gCarsCollected;             // 0x9e3a94
extern int gBankVansCollected;             // 0x9e3a90
extern int gPoliceCarsCollected;             // 0x9e3a8c
extern int gCarTypesCollected[4];          // 0x9e3a7c
extern CStoredCar gStoredCars[20][4]; // 0x9e2668 (defined below)
extern unsigned gGarageMsgStart;                                                                             // 0x9e3ab0
extern unsigned gGarageMsgEnd;                                                                               // 0x9e3aac
extern CText gText;                                                                                  // 0x949960
void FontSetScale(float w, float h);                                                                        // 0x736c00
void FontSetCentreSize(float a);                                                                                  // 0x736d80
void FontSetColor(CRGBA c);                                                                          // 0x736ca0
void FontSetDropColor(CRGBA c);                                                                           // 0x736db0
void InsertNumbers(const char* s, int a, int b, int c, int d, int e, int f, char* out);                       // 0x6cb9c0
void PrintString(float x, float y, const char* s);                                                          // 0x738180

extern char gMsg[8];        // 0x9e3aa4 key
extern unsigned gGarageMsgStart; // 0x9e3ab0
extern unsigned gGarageMsgEnd;   // 0x9e3aac
extern int gMsgNum1;                    // 0x9e3aa0
extern int gMsgNum2;                    // 0x9e3a9c

void WorldAdd(class CEntity* e);                        // 0x57c410
void RequestModel(int id, int flags);     // 0x408b00
void RequestVehicleUpgrade(int id, int flags); // 0x409010
bool HasVehicleUpgradeLoaded(int id);          // 0x407a30

extern char gNoResprays;              // 0x9e3a75

extern float gTimeStep; // 0xc0fd50

extern unsigned char gPlayerIndex; // 0xc100bc

int FindGarageForObject_44d5a0(CEntity* obj); // 0x44d5a0 (alias against same-unit inlining)

// CGarage::Update (0x44dfa0) and what it uses. Garage fields by offset: door position +0x38, timer +0x3c,
// target vehicle +0x40, type +0x4c, state +0x4d, flags +0x4e
extern char gCamShouldBeOutside;                                                               // 0x9e3a74
extern char gNoBombCharge;                                                          // 0x9e3a77 (bomb shops don't charge)
extern char gRespraysAreFree;                                                // 0x9e3a76 (resprays don't charge)
extern char gNoResprays;                                                               // 0x9e3a75
extern int gLastResprayGarage;                                                      // 0x9e3a6c
extern unsigned char gPlayerIndex;                                            // 0xc100bc
extern unsigned gCarColours[128];                                                   // 0xbc5bc0 (RGBA)
CVector* FindPlayerCoors(CVector* out, int player);                             // 0x560ce0
void IncrementStat(unsigned short stat, float v);                                   // 0x572cd0
float GetStatValue(unsigned short stat);                                            // 0x56f540
void SetStatValue(unsigned short stat, float v);                                    // 0x570900
void RequestModel(int id, int flags);                                           // 0x408b00
float RandomFloat(float lo, float hi);                                              // 0x41cc40
void Func_57fcb0(float x0, float y0, float x1, float y1);                       // 0x57fcb0
void DestroyVehicleAndDriverAndPassengers(CVehicle* v);                                                      // 0x70c3a0
bool CanBeResprayed_44a890(CVehicle* v);                                                // 0x44a890
void ShowGarageMessage(const char* key, short a, unsigned short time, short b); // 0x44aa80
void GiveDetonator_44b530();                                                        // 0x44b530
int StoredCarsIndex_44b9c0(int type);                                               // 0x44b9c0
int Func_44d460(char type);                                                         // 0x44d460

void FindObjectsIntersectingCube(CVector* mn, CVector* mx, short* count, short max, CEntity** out, bool buildings, bool vehicles,
                                 bool peds, bool objects, bool dummies); // 0x582110 (World.cpp)

extern char gCamShouldBeOutside;                // 0x9e3a74

extern float gTimeStep;            // 0xc0fd50

extern char gPathAreaRequested_9e6a28[8][8]; // 0x9e6a28
void RequestModel(int id, int flags);    // 0x408b00
static int ClampPathCoordinate_4511(float coordinate);

void StreamingRemoveModel(int id); // 0x408cd0
extern char g_9e6a6f;                                         // 0x9e6a6f: extra position pending
extern unsigned gPrevTimeInMs; // 0xc0fd6c
extern unsigned gTimeMs; // 0xc0fd74
CVector* FindPlayerCoors(CVector* out, int player);                         // 0x560ce0
void RequestModel(int id, int flags);                                       // 0x408b00
void StreamingRemoveModel(int id);                                                       // 0x408cd0
float DistSqPointSegment(const CVector& a, const CVector& b, const CVector& p); // 0x411230
float GroundZ(float x, float y, float z, bool* found, CEntity** hit);           // 0x582a50 (World.cpp)

extern CNodeAddress g_9ea710[5000]; // 0x9ea710 (defined below) nodes whose distance (+0xe) to reset to 0x7ffe
void PrintMessageNow(const char* text, int time, short style, char brief); // 0x6ccaa0

extern unsigned int gGarageMsgEnd;    // 0x9e3aac
extern unsigned int gGarageMsgStart;    // 0x9e3ab0

extern ObjectPool<CBuilding>* gBuildingPool; // 0xc018b0 (0x38-byte slots; include/Pools.h declares it with the other pools)
extern unsigned int g_9e69e4;     // 0x9e69e4
extern char gStatNameBuf[356];           // 0xbfe9b0
extern unsigned int g_9ef5f4;     // 0x9ef5f4

extern unsigned int _ftol2_sse();                                      // 0x853e30
extern float __CIatan2();                                     // 0x8547ea
void SuspendCounter();                                                // 0x57a7e0
void ResumeCounter();                                                // 0x57a810
CAnimBlendAssociation* GetAssociation(RwObject* clump, int id);            // 0x4e07c0
void PhoneAnimFinishCB(CAnimBlendAssociation* param_1, void* data);        // 0x458260
void Func_458160(CAnimBlendAssociation* param_1, void* data); // 0x458160
extern float GetATanOfXY(float a0, float a1);                      // 0x54cbd0
CPlayerPed* gD44a_9ef5e8; // 0x9ef5e8
unsigned char gD44a_9ef5ec; // 0x9ef5ec
char g_9ef5ed; // 0x9ef5ed
CPhoneBooth* g_9ef5f0; // 0x9ef5f0

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; the header is Android's handlingMgr.h: static const GAME_ACCELERATION_CONST).
float gGameAccelerationConst_PhoneBooth1 = 0.0004f; // 0x9147b8
// 0x899360 target: ??__EgGameAccelerationConstX10_PhoneBooth1@@YAXXZ
float gGameAccelerationConstX10_PhoneBooth1 = gGameAccelerationConst_PhoneBooth1 * 10.0; // 0x9e2644
float gGameAccelerationConst_PhoneBooth2 = 0.0004f; // 0x914810
// 0x899380 target: ??__EgGameAccelerationConstX10_PhoneBooth2@@YAXXZ
float gGameAccelerationConstX10_PhoneBooth2 = gGameAccelerationConst_PhoneBooth2 * 10.0; // 0x9e3abc
float gGameAccelerationConst_PhoneBooth3 = 0.0004f; // 0x914824
// 0x8993d0 target: ??__EgGameAccelerationConstX10_PhoneBooth3@@YAXXZ
float gGameAccelerationConstX10_PhoneBooth3 = gGameAccelerationConst_PhoneBooth3 * 10.0; // 0x9e64f4
float gGameAccelerationConst_PhoneBooth4 = 0.0004f; // 0x914838
// 0x8993f0 target: ??__EgGameAccelerationConstX10_PhoneBooth4@@YAXXZ
float gGameAccelerationConstX10_PhoneBooth4 = gGameAccelerationConst_PhoneBooth4 * 10.0; // 0x9e6a8c
float gGameAccelerationConst_PhoneBooth5 = 0.0004f; // 0x914850
// 0x899490 target: ??__EgGameAccelerationConstX10_PhoneBooth5@@YAXXZ
float gGameAccelerationConstX10_PhoneBooth5 = gGameAccelerationConst_PhoneBooth5 * 10.0; // 0x9ef5e0
// 0x899430 target: ??__Eg_9ef530@@YAXXZ
CNodeAddress g_9ef530[32]; // 0x9ef530
unsigned int g_9ef5f4; // 0x9ef5f4

// 0x458120
unsigned short CAnimBlendAssociation::Func_458120(unsigned short a0) {
    flags |= a0;
    return a0;
}

// 0x458130
void CAnimBlendAssociation::Func_458130(unsigned short a0) { flags &= ~a0; }

// 0x458140
float CAnimBlendAssociation::Func_458140() { return blendAmount; }

// 0x458150
void CAnimBlendAssociation::Func_458150(float a0) { blendDelta = a0; }

// 0x458160
void Func_458160(CAnimBlendAssociation* param_1, void* data) {
    CPhoneBooth* param_2 = (CPhoneBooth*)data;
    const char** puVar4;
    CPlayerPed* iVar3;
    unsigned int uVar5;
    int counter;

    uVar5 = 0;
    puVar4 = &param_2->field_c;
    counter = 6;
    do {
        if (*puVar4 != 0) {
            PrintMessageNow(*puVar4, 3000, (short)0, '\x01');
            uVar5 = uVar5 + 3000;
        }
        puVar4 = puVar4 + 1;
        counter = counter + -1;
    } while (counter != 0);
    if (param_2->state == 4) {
        g_9ef5f4 = (uVar5 & 0xffff) + gTimeMs;
        g_9ef5ed = 1;
        g_9ef5f0 = param_2;
        gD44a_9ef5ec = 0;
        param_2->state = 7;
    } else {
        g_9ef5f4 = (uVar5 & 0xffff) + gTimeMs;
        g_9ef5ed = 1;
        g_9ef5f0 = param_2;
        gD44a_9ef5ec = 0;
        param_2->state = 8;
        param_2->field_24 = gTimeMs;
    }
    iVar3 = gD44a_9ef5e8;
    gD44a_9ef5e8->m_nMoveState = 1;
    CAnimManager::BlendAnimation((void*)((intptr_t)iVar3->m_rwObject),iVar3->m_animGroup, 3, 8.0f);
    if (0.5f < param_1->blendAmount) {
        if (gD44a_9ef5e8 != 0) {
            CAnimManager::BlendAnimation((void*)gD44a_9ef5e8->m_rwObject,0, 0x93, 8.0f);
        }
        gD44a_9ef5e8 = 0;
        return;
    }
    gD44a_9ef5e8 = 0;
    return;
}

// 0x458260
void PhoneAnimFinishCB(CAnimBlendAssociation* param_1, void* data) {
    CPed* param_2 = (CPed*)data;
    param_1->blendDelta = -1e+03f;
    param_1->flags = param_1->flags | 4;
    CPad* pad = CPad::GetPad(0);
    pad->DisablePlayerControls = pad->DisablePlayerControls & 0xffbf;
    if (param_1->blendAmount > 0.5f) {
        param_2->m_nPedFlags = param_2->m_nPedFlags | 0x4000;
    }
    if (param_2->m_pedState == 0x13) {
        param_2->SetPedState(1);
    }
    return;
}

// 0x4582d0
CPhoneBooth::~CPhoneBooth() {}

// 0x4582f0
bool CPhoneBoothList::Func_4582f0(float param_2, float param_3, float) {
    int iVar3 = 0;
    if (0 < count) {
        // Keep the cursor on y for the original x86 addressing mode.
        uintptr_t yAddress = (uintptr_t)&booths[0].pos.y;
        do {
            CPhoneBooth* booth = (CPhoneBooth*)(yAddress - offsetof(CPhoneBooth, pos.y));
            if (param_2 == booth->pos.x && param_3 == *(float*)yAddress)
                return true;
            ++iVar3;
            yAddress += sizeof(CPhoneBooth);
        } while (iVar3 < count);
    }
    return 0;
}

// 0x458340
int CPhoneBoothList::Func_458340(float param_2, float param_3) {
    float local_c = 100.0f;
    int iVar2 = firstFree;
    int iVar4 = -1;
    if (iVar2 < count) {
        CPhoneBooth* local_8 = &booths[iVar2];
        do {
            float dx = local_8->pos.x - param_2;
            float dy = local_8->pos.y - param_3;
            float dist = sqrtf(dx * dx + dy * dy);
            if (dist < local_c) {
                local_c = dist;
                iVar4 = iVar2;
            }
            local_8 = local_8 + 1;
            iVar2 = iVar2 + 1;
        } while (iVar2 < count);
    }
    booths[iVar4].state = 3;
    iVar2 = firstFree;
    CPhoneBooth tmp = booths[iVar2];
    booths[iVar2] = booths[iVar4];
    booths[iVar4] = tmp;
    firstFree = firstFree + 1;
    return firstFree - 1;
}

// 0x458420
void CPhoneBoothList::Func_458420(int a0, const char* a1, const char* a2, const char* a3, const char* a4, const char* a5, const char* a6) {
    if (a1) {
        booths[a0].field_c = a1;
        booths[a0].field_10 = a2;
        booths[a0].field_14 = a3;
        booths[a0].field_18 = a4;
        booths[a0].field_1c = a5;
        booths[a0].field_20 = a6;
        booths[a0].state = 5;
    } else {
        booths[a0].state = 3;
    }
}

// 0x458470
void CPhoneBoothList::Func_458470(int a0, const char* a1, const char* a2, const char* a3, const char* a4, const char* a5, const char* a6) {
    if (a1) {
        booths[a0].field_c = a1;
        booths[a0].field_10 = a2;
        booths[a0].field_14 = a3;
        booths[a0].field_18 = a4;
        booths[a0].field_1c = a5;
        booths[a0].field_20 = a6;
        booths[a0].state = 4;
    } else {
        booths[a0].state = 3;
    }
}

// 0x4584c0
bool CPhoneBoothList::Func_4584c0(int a0) {
    if (!g_9ef5ed) {
        if (booths[a0].state != 6 && booths[a0].state != 7 && booths[a0].state != 8) {
            return false;
        }
        return true;
    }
    return false;
}

// 0x458500
char CPhoneBoothList::Func_458500(int a0) { return g_9ef5f0 == &booths[a0]; }
// fills the table from the building pool: every building with the phone booth model
// 0x458560
void CPhoneBoothList::Func_458560() {
    ObjectPool<CBuilding>* pool = gBuildingPool;
    int iVar6;

    count = 0;
    firstFree = 0;
    iVar6 = pool->size;
    g_9ef5ed = 0;
    g_9ef5f0 = 0;
    gD44a_9ef5ec = 0;
    gD44a_9ef5e8 = 0;
    if (iVar6 != 0) {
        do {
            iVar6 = iVar6 + -1;
            CBuilding* b = &pool->objects[iVar6];
            if (!pool->flags[iVar6].free && b != 0 && (int)b->m_modelIndex == (unsigned int)g_93fde8) {
                booths[count].state = 0;
                CVector* p = b->m_matrix ? &b->m_matrix->pos : (CVector*)&b->m_placement;
                booths[count].pos = *p;
                booths[count].object = b;
                count = count + 1;
            }
        } while (iVar6 != 0);
    }
    return;
}

// 0x458620
int CPhoneBoothList::Func_458620(const float* pos) {
    int iVar1 = count;
    float local_8 = 60.0f;
    int iVar4 = 0;
    int local_c = -1;
    if (0 < iVar1) {
        CPhoneBooth* booth = booths;
        CPhoneBooth* g = g_9ef608;
        do {
            if (g->state == 0) { // the global records' state, not this->booths' (the original reads 0x9ef628 - this + &booths[i].pos.y)
                float d[3];
                d[0] = booth->pos.x - pos[0];
                d[1] = booth->pos.y - pos[1];
                d[2] = 0.0f;
                float fVar5 = sqrt(d[1] * d[1] + d[0] * d[0] + d[2] * d[2]);
                if (fVar5 < local_8) {
                    local_c = iVar4;
                    local_8 = fVar5;
                }
            }
            iVar4 = iVar4 + 1;
            booth++;
            g++;
        } while (iVar4 < iVar1);
    }
    return local_c;
}

// 0x4586d0
void CPhoneBoothList::Func_4586d0() {
    CPlayerPed* iVar8 = FindPlayerPed(-1);
    CPlayerInfo* curPlayer = &gPlayerInfos[gPlayerIndex];
    if ((g_9ef5ed != '\0') && (g_9ef5f4 < gTimeMs)) {
        curPlayer->MakePlayerSafe(0, 1e+04f);
        gCamera.SetWideScreenOff();
        g_9ef5ed = '\0';
        g_9ef5f0 = 0;
        CAnimBlendAssociation* iVar9 = GetAssociation(iVar8->m_rwObject, 0x93);
        if ((iVar9 == 0) || (iVar9->blendAmount <= 0.5f)) {
            CPad* pad0 = CPad::GetPad(0);
            pad0->DisablePlayerControls = pad0->DisablePlayerControls & 0xffbf;
            if (iVar8->m_pedState == 0x13) {
                iVar8->SetPedState(1);
            }
        } else {
            CAnimBlendAssociation* assoc = CAnimManager::BlendAnimation((void*)(intptr_t) (uintptr_t)iVar8->m_rwObject, 0, 0x92, 8.0f);
            assoc->flags = assoc->flags & 0xfffb;
            assoc->SetFinishCallback(PhoneAnimFinishCB, (CTaskSimple*)(intptr_t)iVar8);
        }
    }
    CVehicle* iVar9 = FindPlayerVehicle(-1, false);
    bool bVar6;
    float local_10;
    float fVar1;
    if (iVar9 == 0) {
        bVar6 = true;
        CMatrixLink* mat = iVar8->m_matrix;
        float* pos = (mat == 0) ? &iVar8->m_placement.x : &mat->pos.x;
        local_10 = pos[0];
        fVar1 = pos[1];
    } else {
        bVar6 = false;
        CMatrixLink* mat = iVar9->m_matrix;
        float* pos = (mat == 0) ? &iVar9->m_placement.x : &mat->pos.x;
        local_10 = pos[0];
        fVar1 = pos[1];
    }
    int local_1c = 0;
    if (0 < this->firstFree) {
        CPhoneBooth* booth = &booths[0];
        do {
            if ((char)booth->field_30 == '\0') {
                if (((unsigned int)booth->object->m_randomSeed + CTimer::m_FrameCounter & 0xf) == 0) {
                    float* pfVar11 = (gCamera.m_matrix == 0) ? (&gCamera.m_placement.x) : (&gCamera.m_matrix->pos.x);
                    float dx = pfVar11[0] - booth->pos.x;
                    float dy = pfVar11[1] - booth->pos.y;
                    if (dx * dx + dy * dy < (float)6400.0) {
                        booth->field_30 = 1;
                    }
                }
            } else {
                switch (booth->state) {
                    case 4:
                    case 5:
                    case 6: {
                        if ((gD44a_9ef5ec == '\0') && (((gTimeMs / 0x758) & 1) != 0)) {
                            unsigned int uStack_14 = (unsigned int)rand() & 0x3ff;
                            CPlaceable* obj = booth->object;
                            if ((intptr_t)obj->m_matrix == 0) {
                                ((CPlaceable*)(intptr_t)obj)->AllocateMatrix();
                                ((CPlaceable*)(intptr_t)obj)->m_placement.UpdateMatrix(((CPlaceable*)(intptr_t)obj)->m_matrix);
                            }
                            obj->m_matrix->at.z =
                                (float)uStack_14 / (float)16000.0 + (float)1.0;
                        } else {
                            CPlaceable* obj = booth->object;
                            if ((intptr_t)obj->m_matrix == 0) {
                                ((CPlaceable*)(intptr_t)obj)->AllocateMatrix();
                                ((CPlaceable*)(intptr_t)obj)->m_placement.UpdateMatrix(((CPlaceable*)(intptr_t)obj)->m_matrix);
                            }
                            obj->m_matrix->at.z = 1.0f;
                        }
                        RwObject* rwObj = booth->object->m_rwObject;
                        if (rwObj != 0) {
                            RwMatrix* frame = &rwObj->parent->modelling;
                            CPlaceable* po = booth->object;
                            if (po->m_matrix == 0) {
                                po->m_placement.UpdateRwMatrix(frame);
                            } else {
                                po->m_matrix->UpdateRwMatrix(frame);
                            }
                        }
                        booth->object->UpdateRwFrame();
                        if (bVar6 && (gD44a_9ef5ec == '\0') && (((CPed*)(intptr_t)iVar8)->IsPedInControl() != '\0')) {
                            float fVar4 = local_10 - booth->pos.x;
                            if (fabsf(fVar4) < 1.0f) {
                                float fVar5 = fVar1 - booth->pos.y;
                                if (fabsf(fVar5) < 1.0f) {
                                    CMatrixLink* c1 = booth->object->GetMatrix();
                                    CMatrixLink* c2 = booth->object->GetMatrix();
                                    float fVar2 = c2->up.y;
                                    float fVar3 = c1->up.x;
                                    CVector2D mv;
                                    mv.x = fVar4;
                                    mv.y = fVar5;
                                    float fVar13 = mv.Magnitude();
                                    if ((fVar3 * fVar4 + fVar2 * fVar5) / fVar13 < (float)-0.8500000238418579) {
                                        CEntity* obj = booth->object;
                                        float* pos = (obj->m_matrix == 0) ? &obj->m_placement.x : &obj->m_matrix->pos.x;
                                        float ang = GetATanOfXY(local_10 - pos[0], fVar1 - pos[1]) + (float)HALF_PI;
                                        if ((float)TWO_PI < ang) {
                                            ang = ang - (float)TWO_PI;
                                        }
                                        iVar8->m_fCurrentRotation = ang;
                                        iVar8->m_fAimingRotation = ang;
                                        ((CPlaceable*)(intptr_t)iVar8)->SetHeading(ang);
                                        ((CPed*)(intptr_t)iVar8)->SetPedState(0x13);
                                        CPad* pad = CPad::GetPad(0);
                                        pad->DisablePlayerControls = pad->DisablePlayerControls | 0x40;
                                        gCamera.SetWideScreenOn();
                                        curPlayer->MakePlayerSafe(1, 1e+04f);
                                        CAnimBlendAssociation* assoc = CAnimManager::BlendAnimation((void*)(intptr_t) (uintptr_t)iVar8->m_rwObject, 0, 0x91, 4.0f);
                                        assoc->SetFinishCallback(Func_458160, (CTaskSimple*)booth); // sic: SetFinishCallback takes a CTaskSimple* (AnimBlendAssoc.h); Func_458160 reads a CPhoneBooth record
                                        gD44a_9ef5ec = '\x01';
                                        gD44a_9ef5e8 = iVar8;
                                    }
                                }
                            }
                        }
                        break;
                    }
                    case 8:
                        if (60000 < gTimeMs - booth->field_24) {
                            booth->state = 6;
                        }
                        break;
                    case 9: {
                        if (((gTimeMs / 0x758) & 1) == 0) {
                            CPlaceable* obj = booth->object;
                            if ((intptr_t)obj->m_matrix == 0) {
                                ((CPlaceable*)(intptr_t)obj)->AllocateMatrix();
                                ((CPlaceable*)(intptr_t)obj)->m_placement.UpdateMatrix(((CPlaceable*)(intptr_t)obj)->m_matrix);
                            }
                            obj->m_matrix->at.z = 1.0f;
                        } else {
                            unsigned int uStack_14 = (unsigned int)rand() & 0x3ff;
                            CPlaceable* obj = booth->object;
                            if ((intptr_t)obj->m_matrix == 0) {
                                ((CPlaceable*)(intptr_t)obj)->AllocateMatrix();
                                ((CPlaceable*)(intptr_t)obj)->m_placement.UpdateMatrix(((CPlaceable*)(intptr_t)obj)->m_matrix);
                            }
                            obj->m_matrix->at.z =
                                (float)uStack_14 / (float)16000.0 + (float)1.0;
                        }
                        RwObject* rwObj = booth->object->m_rwObject;
                        if (rwObj != 0) {
                            RwMatrix* frame = &rwObj->parent->modelling;
                            CPlaceable* po = booth->object;
                            if (po->m_matrix != 0) {
                                po->m_matrix->UpdateRwMatrix(frame);
                                booth->object->UpdateRwFrame();
                                break;
                            }
                            po->m_placement.UpdateRwMatrix(frame);
                        }
                        booth->object->UpdateRwFrame();
                        break;
                    }
                }
                float* pfVar11 = (gCamera.m_matrix == 0) ? (&gCamera.m_placement.x) : (&gCamera.m_matrix->pos.x);
                float dx = pfVar11[0] - booth->pos.x;
                float dy = pfVar11[1] - booth->pos.y;
                if (1e+04f < dx * dx + dy * dy) {
                    booth->field_30 = 0;
                }
            }
            local_1c = local_1c + 1;
            booth = booth + 1;
        } while (local_1c < this->firstFree);
    }
}

// 0x458cc0
char CPackedFieldView::Func_458cc0(int a0) { return (field_18 & a0) != 0; }

// 0x458cd0
int Func_458cd0(int a0) {
    if (a0 != 3 && a0 != 4 && a0 != 5) {
        return 0;
    }
    return 1;
}

// 0x458cf0
void CPackedFieldView::Func_458cf0(unsigned char a0) { field_40_b23 = a0; }

// a pickup's position (shorts, 1/8 units)
// 0x458d10
void CPickup::SetPosn(float a0, float a1, float a2) {
    m_vecPos.x = (int)(a0 * 8.0);
    m_vecPos.y = (int)(a1 * 8.0);
    m_vecPos.z = (int)(8.0 * a2);
}

// 0x458d50
CVector CPickup::GetPosn() {
    return CVector(m_vecPos.x * 0.125, m_vecPos.y * 0.125, m_vecPos.z * 0.125);
}

// 0x458da0
float CPickup::GetXCoord() { return m_vecPos.x * 0.125; }

// 0x458dc0
float CPickup::GetYCoord() { return m_vecPos.y * 0.125; }

// 0x458de0
float CPickup::GetZCoord() { return m_vecPos.z * 0.125; }
