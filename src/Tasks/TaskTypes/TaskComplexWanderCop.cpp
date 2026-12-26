#include "Common.h"
#include <stdio.h>
#include "DataGlobals.h"
#include "StreamingInfo_407.h"
#include <string.h>
#include "AEAudioPlatform.h"
#include "PathNode.h"
// 0x465600-0x466292: trivial virtual overrides
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "tasks/TaskComplexClasses.h"
#include "Vector.h"
#include "Entity.h"
#include "Vehicle.h"
#include "Ped.h"
#include "Object.h"
#include "Camera.h"
#include "EventGroup.h"
#include "TaskManager.h"
#include "Timer.h"
#include "BaseModelInfo.h"
#include "ZoneInfo.h"
#include "NodeAddress.h"
#include "QueuedRoadBlock.h"
#include "CarPathLink.h"
#include "CopPed.h"
#include "CivilianPed.h"
#include "events/EventClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "PedIntelligence.h"
#include "ColModel.h"
#include <new>
#include "GangInfo.h"
#include "Matrix.h"
#include "Placeable.h"
#include "PedRelations.h"
#include <stdlib.h>
#include "PathFind.h"
#include "RoadBlocks.h"
#include "Streaming.h"
#include "VisibilityPlugins.h"
#include "World.h"
#include "TaskComplexWanderCop.h"

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies).
float gGameAccelerationConst_TaskComplexWanderCop = 0.0004f; // 0x914b34
// 0x8995a0 target: ??__EgGameAccelerationConstX10_TaskComplexWanderCop@@YAXXZ
float gGameAccelerationConstX10_TaskComplexWanderCop = gGameAccelerationConst_TaskComplexWanderCop * 10.0; // 0xabaf28
// static initializer: 325 elements whose inline ctor sets a short to -1 (the road block nodes)
// 0x8995c0 target: ??__EgRoadBlockNodes@@YAXXZ
CNodeAddress gRoadBlockNodes[325]; // 0xabaf30
void SetCurrentWeapon(int);                                                                                        // 0x602660
void SetTask(void*, int, int);                                                                            // 0x6add10
void SetPendingWeapon(int, int);                                                                                   // 0x604eb0

// 0x465600
CTaskComplexWanderCop::CTaskComplexWanderCop(int moveState, unsigned char dir)
    : CTaskComplexWander(moveState, (char)dir, 1, 0.5f), m_pGoToPointAndStandStillTask(0), field_2c(), no_scan_before(0), field_3c(0), m_pLastCriminalPedLookedFor(0), m_pursuitWaitTimer() {}

// 0x465660 target: ??1CTaskComplexWanderCop@@UAE@XZ

// 0x4656c0
CTask* CTaskComplexWanderCop::Clone() { return new CTaskComplexWanderCop(m_nMoveState, m_nDir); }

// 0x465650
int CTaskComplexWander::GetTaskType() { return 912; }

// 0x465760
int CTaskComplexWanderCop::GetWanderType() { return 1; }

// 0x465770 target: ??_GCTaskComplexWanderCop@@UAEPAXI@Z

// every road block car record's first byte cleared
// 0x4658a0
void CRoadBlocks::ClearScriptRoadBlocks() {
    for (int i = 0; i < 16; i++)
        gScriptRoadBlocks[i].used = 0;
}


// 0x4658c0
bool GetRoadBlockNodeInfo(unsigned int nodeAddr, float* outWidth, CVector* outDir) {
    unsigned short area = (unsigned short)nodeAddr;
    int nodeIdx = nodeAddr >> 16;
    int linkIdx = gPaths.m_pPathNodes[area][nodeIdx].field_10;
    unsigned short link1 = gPaths.m_pNaviLinks[area][linkIdx];
    unsigned short link2 = gPaths.m_pNaviLinks[area][linkIdx + 1];
    unsigned short area1 = link1 >> 10;
    if (gPaths.m_pPathNodes[area1] != 0) {
        unsigned short area2 = link2 >> 10;
        if (gPaths.m_pPathNodes[area2] != 0) {
            CCarPathLink* p1 = &gPaths.m_pNaviNodes[area1][link1 & 0x3ff];
            CCarPathLink* p2 = &gPaths.m_pNaviNodes[area2][link2 & 0x3ff];
            unsigned char b1 = p1->field_b;
            unsigned char b2 = p2->field_b;
            unsigned char lanes1 = (unsigned char)(((b1 >> 3) & 7) + (b1 & 7));
            unsigned char lanes2 = (unsigned char)(((b2 >> 3) & 7) + (b2 & 7));
            unsigned char b = (lanes2 < lanes1) ? b1 : b2;
            *outWidth = (float)(5.0 + (double)(((b >> 3) & 7) + (b & 7)) * 5.0);
            double scale = 0.125;
            outDir->x = (float)((double)(float)((double)p2->y * scale) - (double)(float)((double)p1->y * scale));
            outDir->y = -(float)((double)(float)((double)p2->x * scale) - (double)(float)((double)p1->x * scale));
            outDir->z = 0.0f;
            outDir->Normalise();
            return true;
        }
    }
    return false;
}

// 0x465a30
bool IsAreaClearForRoadBlock(CVector mn, CVector mx) {
    CEntity* out[2];
    short count;
    FindObjectsIntersectingCube(&mn, &mx, &count, 2, out, false, true, true, true, false);
    if (count > 2)
        return false;
    // explicit count guard: the original tests count > 0 before its loop (a plain for-loop lacks it)
    if (count > 0)
        for (short i = 0; i < count; i++) {
            CEntity* ent = out[i];
            // the type byte is re-read at each test (the original does not keep it in a register)
            if ((ent->m_typeStatus & 7) == 2 && ((CVehicle*)ent)->CanBeDeleted()) {
                if ((((CVehicle*)ent)->m_vehicleFlagBytes[2] & 0x10) != 0)
                    continue;
            } else if ((ent->m_typeStatus & 7) == 3 && ((CPed*)ent)->CanBeRemoved()) {
            } else if ((ent->m_typeStatus & 7) == 4 && ((CObject*)ent)->m_objectType != 1 && ((CObject*)ent)->CanBeDeleted()) {
            } else {
                return false;
            }
            // the three cases share one removal (the original jumps to a common block)
            WorldRemove(ent);
            delete ent;
        }
    return true;
}
// road blocks: node list from data\paths\roadblox.dat, no active blocks
// 0x465b10
void InitRoadBlocks() {
    gRoadBlocksActive = 0;
    memset(gRoadBlockDone, 1, 0x145);
    FILE* f = FileOpen("data\\paths\\roadblox.dat", "rb");
    FileRead(f, &gNumRoadBlocks, 4);
    FileRead(f, gRoadBlockNodes, 0x514);
    FileClose(f);
    for (int i = 0; i < 16; i++)
        gScriptRoadBlocks[i].used = 0;
}

// the first free queued road block gets the six words and the flags
// 0x4657f0
void CRoadBlocks::RegisterScriptRoadBlock(CVector a, CVector b, unsigned char flag) {
    int i = 0;
    while (i < 16 && gScriptRoadBlocks[i].used)
        i++;
    if (i < 16) {
        gScriptRoadBlocks[i].used = 1;
        gScriptRoadBlocks[i].armed = 1;
        gScriptRoadBlocks[i].a = a;
        gScriptRoadBlocks[i].b = b;
        gScriptRoadBlocks[i].flag = flag;
    }
}

// same 6 position tables, van models, cop/gang ped type
// 0x465b80
bool GenerateRoadBlockPedsForCar(CVehicle* param_1, int param_2, int param_3) {
    CVector local_124;
    CVector local_118;
    float local_f4[18];
    float local_ac[18];
    float local_64[3];
    float local_58[3];
    int local_28;
    int local_24 = 0;
    char local_11 = '\0';
    CVehicle* veh = (CVehicle*)(intptr_t)param_1; // the caller passes a vehicle (0x427520: the law enforcement test)
    CMatrix cam; // sic: unused local (its dtor runs)

    local_ac[0] = -1.5f;
    local_ac[1] = 1.9f;
    local_ac[2] = 0.0f;
    local_ac[3] = -1.5f;
    local_ac[4] = -2.6f;
    local_ac[5] = 0.0f;
    local_ac[6] = 1.5f;
    local_ac[7] = 1.9f;
    local_ac[8] = 0.0f;
    local_ac[9] = 1.5f;
    local_ac[10] = -2.6f;
    local_ac[11] = 0.0f;
    local_ac[12] = -1.5f;
    local_ac[13] = 0.0f;
    local_ac[14] = 0.0f;
    local_ac[15] = 1.5f;
    local_ac[16] = 0.0f;
    local_ac[17] = 0.0f;

    local_f4[0] = 0.0f;
    local_f4[1] = 3.2f;
    local_f4[2] = 0.0f;
    local_f4[3] = 1.5f;
    local_f4[4] = -1.8f;
    local_f4[5] = 0.0f;
    local_f4[6] = 0.0f;
    local_f4[7] = 3.2f;
    local_f4[8] = 0.0f;
    local_f4[9] = -1.5f;
    local_f4[10] = -1.8f;
    local_f4[11] = 0.0f;
    local_f4[12] = -1.5f;
    local_f4[13] = 0.0f;
    local_f4[14] = 0.0f;
    local_f4[15] = 1.5f;
    local_f4[16] = 0.0f;
    local_f4[17] = 0.0f;

    if (FindPlayerVehicle(-1, false) != 0) {
        FindPlayerVehicle(-1, false);
    }
    if (param_3 == 6) {
        switch (veh->m_modelIndex) {
            case 0x1ab:
                local_28 = 2;
                local_24 = 0x11d;
                local_11 = '\x01';
                break;
            default:
                local_28 = 0;
                local_11 = '\0';
                break;
            case 0x1b1:
                local_28 = 5;
                local_24 = 0x11f;
                local_11 = '\x01';
                break;
            case 0x1ea:
                local_28 = 4;
                local_24 = 0x11e;
                local_11 = '\x01';
                break;
            case 599:
                local_28 = 0;
                local_11 = '\x01';
                break;
        }
    } else if ((unsigned int)(param_3 - 7) <= 9) {
        int k = 0;
        do {
            if (gCurrentZoneInfo->GangStrength[k] != '\0') {
                local_24 = ChooseGangPedModel(k);
                if (local_24 != -1) {
                    goto LAB_00465da0;
                }
            }
            k = k + 1;
        } while (k < 10);
        if (local_24 == -1) {
            return false;
        }
    }
LAB_00465da0:
    {
        float local_2c = veh->GetColModel()->m_boundSphere.m_radius;
        int iVar3 = GetLoadedCopCar(0);
        float denom = gModelInfos[iVar3]->m_pColModel->m_boundSphere.m_radius;
        int local_2c_i = 0;
        float local_40 = local_2c / denom;
        if (veh->m_nNumPedsForRoadBlock != '\0') {
            int local_30 = param_2 * 6;
            do {
                float* pfVar15;
                CVector* puVar12;
                CMatrixLink* uVar5;
                if (local_11 == '\0') {
                    pfVar15 = local_58;
                    local_58[0] = local_ac[local_30] * local_40;
                    local_58[1] = local_ac[local_30 + 1] * local_40;
                    local_58[2] = local_40 * local_ac[local_30 + 2];
                    uVar5 = veh->m_matrix;
                    puVar12 = &local_124;
                } else {
                    pfVar15 = local_64;
                    local_64[0] = local_f4[local_30] * local_40;
                    local_64[1] = local_f4[local_30 + 1] * local_40;
                    local_64[2] = local_40 * local_f4[local_30 + 2];
                    uVar5 = veh->m_matrix;
                    puVar12 = &local_118;
                }
                CVector pos = *MultiplyMatrixWithVector(puVar12, uVar5, (CVector*)pfVar15);
                CPed* obj;
                if (param_3 == 6) {
                    if (local_28 != 0 && gStreamingInfo[local_24].loadState != '\x01') {
                        obj = new CCopPed(0); // CPed::operator new (0x600990)
                        obj->SetCurrentWeapon(0x16);
                    } else {
                        obj = new CCopPed(local_28); // CPed::operator new (0x600990)
                        if (local_28 == 0) {
                            obj->SetCurrentWeapon(0x16);
                        }
                    }
                } else {
                    obj = new CCivilianPed(param_3, local_24); // CPed::operator new (0x600990)
                    obj->SetCurrentWeapon(0x16);
                }
                CPedPlacement::FindZCoorForPed(&pos);
                float py = pos.y;
                float pz = pos.z;
                if (obj->m_matrix != 0) {
                    obj->m_matrix->pos.x = pos.x;
                    obj->m_matrix->pos.y = py;
                    obj->m_matrix->pos.z = pz;
                } else {
                    obj->m_placement.x = pos.x;
                    obj->m_placement.y = py;
                    obj->m_placement.z = pz;
                }
                CMatrix* iVar8 = obj->m_matrix;
                if (iVar8 != 0) {
                    CVector saved = iVar8->pos;
                    iVar8->SetRotateXYZ(0.0f, 0.0f, -1.5707964f);
                    iVar8 = obj->m_matrix;
                    iVar8->pos.x = saved.x + iVar8->pos.x;
                    iVar8->pos.y = saved.y + iVar8->pos.y;
                    iVar8->pos.z = iVar8->pos.z + saved.z;
                } else {
                    obj->m_placement.heading = -1.5707964f;
                }
                if (param_3 == 6) {
                    ((CCopPed*)obj)->m_bDontPursuit = 1; // the original stores the low byte only
                    // rand() sits inside the new-expression: operator new runs first in the original
                    CTaskComplexWanderCop* task = new CTaskComplexWanderCop(1, (unsigned char)(int)((float)((float)(rand() & 0xffff) * 0.000030517578125) * 8.0));
                    obj->m_intelligence->m_TaskMgr.SetTask((CTask*)task, 3, 0);
                }
                CTaskSimpleStandStill* pvVar5 = new CTaskSimpleStandStill(0, true, false, 8.0f);
                obj->m_intelligence->m_TaskMgr.SetTask((CTask*)pvVar5, 4, 0);
                obj->m_nPedFlags = obj->m_nPedFlags | 0x1200000;
                obj->m_nTimeTillWeNeedThisPed = gTimeMs + 10000;
                unsigned int uVar6;
                if (local_11 == '\0' || param_2 != 2) {
                    uVar6 = obj->m_nPedFlags | 0x2000000;
                } else {
                    uVar6 = obj->m_nPedFlags & 0xfdffffff;
                }
                obj->m_nPedFlags = uVar6;
                obj->m_pVehicle = veh;
                veh->RegisterReference((CEntity**)&obj->m_pVehicle);
                obj->m_nSecondPedFlags = obj->m_nSecondPedFlags | 0x40;
                SetClumpPluginInt(obj->m_rwObject, 0);
                if (param_3 != 6) {
                    unsigned short uVar2 = rand() & 0xffff;
                    float fa = (float)uVar2 * 0.000030517578125;
                    int iVar7 = (int)(fa * 100.0);
                    int iVar8b = gGangs[param_3 - 7].m_nGangWeapons[2];
                    if (iVar8b == 0) {
                        iVar8b = gGangs[param_3 - 7].m_nGangWeapons[1];
                        if (iVar8b == 0 || iVar7 < 0x32) {
                            iVar8b = gGangs[param_3 - 7].m_nGangWeapons[0];
                        }
                    } else if (iVar7 < 0x21) {
                        iVar8b = gGangs[param_3 - 7].m_nGangWeapons[0];
                    } else if (iVar7 < 0x42) {
                        iVar8b = gGangs[param_3 - 7].m_nGangWeapons[1];
                    }
                    if (iVar8b != 0) {
                        obj->SetPendingWeapon(iVar8b, 0x61a9);
                        CWeaponInfo* info = GetWeaponInfo(iVar8b, 1);
                        obj->SetCurrentWeaponSlot(((unsigned int)info->slot));
                    }
                }
                WorldAdd(obj);
                CTaskComplexKillPedOnFoot* uVar5b = new CTaskComplexKillPedOnFoot((CPed*)FindPlayerPed(-1), -1, 0, 0, 0, 1);
                CEventScriptCommand ev(3, (CTask*)(intptr_t)uVar5b, false);
                obj->m_intelligence->GetEventGroup()->Add((CEvent*)&ev, false);
                local_30 = local_30 + 3;
                local_2c_i = local_2c_i + 1;
            } while (local_2c_i < (int)veh->m_nNumPedsForRoadBlock);
        }
    }
    return true;
}

// Retail leaf entries return incoming ECX without accessing storage. The owning
// types are unestablished; fastcall adapters preserve the observed x86 ABI.
// 0x4657e0
void* __fastcall DeadCode_4657e0(void* self) { return self; }
