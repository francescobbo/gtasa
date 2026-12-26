// Boundary: unproven: objmap low confidence (0x624f50-0x62d160 object per objmap); address run, named by dominant class
#include "PedRelations.h"
#include "tasks/TaskComplexClasses.h"
#define CEVENTESCALATOR_CTOR_INLINE // the original inlines the CEventEscalator ctor here
#define CEVENT_CTOR_OUT_OF_LINE // the original calls the CEvent ctor (0x4b3720) from these
#define CEVENT_DTOR_OUT_OF_LINE // the original calls the CEvent dtor (0x4b3770) from these
#include "Common.h"
#include <new>
#include "DataGlobals.h"
#include "EventHandler.h"
#include "events/EventClasses.h"
#include <stdio.h>
#include <string.h>
#include "Ped.h"
#include "ColModel.h"
#include "ColPoint.h"
#include "Weapon.h"
#include "Vehicle.h"
#include "Bike.h"
#include "PlayerPed.h"
#include "Pool.h"
#include "StaticObjects.h"
#include "PedGroup.h"
#include "Task.h"
#include "Event.h"
#include "BaseModelInfo.h"
#include "Acquaintance.h"
#include "PedScriptedTaskRecord.h"
#include "LoadMonitor.h"
#include "EventGroup.h"
#include "PedIntelligence.h"
#include "DecisionMakers.h"
#include "TaskManager.h"
#include "Timer.h"
#include "DataGlobalsC.h"
#include "PedSlots.h"
#include "Fire.h"
#include "CollisionTests.h"
#include "World.h"
#include "AEAudioPlatform.h"
#include "PedObstacleRouting.h"
#include "WeaponProjectiles.h"
#include "PedIntelligenceProcess.h"
#include "PedScanners.h"
#include "PedScriptedTaskRecordData.h"
#include "TaskComplexUseMobilePhone.h"
// Declarations the other pieces of the old Entity/Ped/PedScriptedTaskRecordData.cpp had at file level.
// ---- CPedIntelligence (placeholder layout: raw offsets) per-frame processing
class CTask;
struct CIntelSub2_623;
__declspec(noinline) int GetPedTypeBit(int a0);                         // 0x6251d0
// 0x623985-0x625a00: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
// 0x624f50
void ProcessScriptedTaskRecords() {
    for (int i = 0; i < 128; i++) {
        CPedScriptedTaskRecordData* r = &ms_scriptedTasks[i];
        if (!r->m_event && !r->m_task && !r->m_ped)
            continue;
        CPed* ped = (CPed*)r->m_ped;
        if (ped) {
            if (r->m_event) {
                r->m_status = 0;
                if (ped->m_intelligence->GetEventGroup()->HasEvent(r->m_event))
                    continue;
                if (r->m_ped)
                    r->m_ped->CleanUpOldReference(&r->m_ped);
            } else {
                if (!r->m_task)
                    continue;
                if (r->m_status == 5) {
                    if (GetScriptedBrainTask(ped) == r->m_task)
                        continue;
                } else if (r->m_status == 4) {
                    CPedGroup* g = FindPedGroupOf(ped);
                    if (g && g->intel.GetTaskScriptCommand((CPed*)r->m_ped) == r->m_task)
                        continue;
                } else {
                    CTaskManager* tm = ped->m_intelligence->GetTaskManager();
                    if (tm->GetActiveTask() == r->m_task) {
                        r->m_status = 1;
                        continue;
                    }
                    CTask* t = tm->primary[0];
                    if (!t && !(t = tm->primary[1]))
                        t = tm->primary[2];
                    if (t == r->m_task || tm->primary[3] == r->m_task || tm->primary[4] == r->m_task) {
                        r->m_status = 2;
                        continue;
                    }
                    if (tm->HasTaskSecondary(r->m_task)) {
                        r->m_status = 6;
                        continue;
                    }
                }
                r->Flush();
                continue;
            }
        }
        r->m_ped = 0;
        r->m_event = 0;
        r->m_task = 0;
        r->m_status = 3;
        r->m_opcode = -1;
    }
}

// the state (+0x10) of ped's record with id a1 (-1: any id), -1 if none

// 0x625070
int GetScriptedTaskStatus(CPed* ped, int a1) {
    int status = -1;
    for (int i = 0; i < 128; ++i) {
        CPedScriptedTaskRecordData* r = &ms_scriptedTasks[i];
        if ((a1 == -1 || r->m_opcode == a1) && r->m_ped == ped) {
            status = r->m_status;
            break;
        }
    }
    return status;
}


// 0x6250b0
int GetScriptedTaskStatusOfPed(CPed* ped) {
    bool found = false;
    for (int i = 0; i < 128; ++i) {
        if (ms_scriptedTasks[i].m_ped == ped) {
            found = true;
            break;
        }
    }
    return found;
}

// ped type from its name (0x20 if unknown)

// 0x6250f0
int FindPedType(const char* name) {
    for (int i = 0; i < 0x20; i++)
        if (!strcmp(name, gPedTypeNames_945a60[i]))
            return i;
    if (!strcmp(name, "PLAYER_NETWORK"))
        return 2;
    if (!strcmp(name, "PLAYER_UNUSED"))
        return 3;
    return 0x20;
}


// 0x6251d0
int GetPedTypeBit(int a0) {
    if (a0 < 32) {
        return 1 << a0;
    }
    return 0;
}

// ped stat index from its name (0x10 if unknown)

// 0x6251f0
void FreePedStats() {
    delete[] gPedStats;
}


// 0x625270
unsigned short FindPedStat_625270(const char* name) {
    unsigned short i = 0;
    for (;;) {
        if (!strcmp(gPedStats[i].m_acName, name))
            return i;
        if (++i > 0x2a)
            return 0x10;
    }
}


// 0x625310
void CAcquaintance::SetAcquaintances(int how, unsigned bits) { m_bits[how] = bits; }


// 0x625320
unsigned CAcquaintance::GetAcquaintances(int how) { return m_bits[how]; }


// 0x625330
void CAcquaintance::ClearAsAcquaintance(int a0, int a1) {
    if ((a1 & m_bits[a0])) {
        m_bits[a0] = ~a1 & m_bits[a0];
        return;
    }
}


// 0x625350
int CAcquaintance::ClearAcquaintances(int a0) {
    m_bits[a0] = 0;
    return a0;
}


// 0x625370
CAcquaintance* GetPedDecisionMaker(int a0) { return &gPedTypes[a0]; }

// the ped type's relationship `how` loses the bits (when it has any of them)

// 0x6253b0
void Func_6253b0(int how, int pedType, unsigned bits) {
    unsigned* r = ((unsigned(*)[5])gPedTypes)[pedType];
    if (bits & r[how])
        r[how] &= ~bits;
}

// the ped type's relationship `how` cleared

// 0x6253e0
void Func_6253e0(int how, int pedType) { ((unsigned(*)[5])gPedTypes)[pedType][how] = 0; }




// 0x625200
CPedStat* Func_625200(unsigned char* param_1) {
    unsigned char bVar1;
    unsigned char* pbVar2;
    int iVar3;
    unsigned char* pbVar4;
    unsigned short uVar5;
    bool bVar6;

    uVar5 = 0;
    do {
        pbVar2 = (unsigned char*)gPedStats[uVar5].m_acName;
        pbVar4 = param_1;
        do {
            bVar1 = *pbVar2;
            bVar6 = bVar1 < *pbVar4;
            if (bVar1 != *pbVar4) {
            LAB_00625240:
                iVar3 = (1 - (unsigned int)bVar6) - (unsigned int)(bVar6 != 0);
                goto LAB_00625245;
            }
            if (bVar1 == 0) break;
            bVar1 = pbVar2[1];
            bVar6 = bVar1 < pbVar4[1];
            if (bVar1 != pbVar4[1]) goto LAB_00625240;
            pbVar2 = pbVar2 + 2;
            pbVar4 = pbVar4 + 2;
        } while (bVar1 != 0);
        iVar3 = 0;
    LAB_00625245:
        if (iVar3 == 0) {
            return &gPedStats[uVar5];
        }
        uVar5 = uVar5 + 1;
        if (0x2a < uVar5) {
            return 0;
        }
    } while (true);
}


// 0x6252e0
int Func_6252e0(CPedStat* param_1) {
    int iVar1;
    CPedStat* pStat;

    iVar1 = 0;
    pStat = gPedStats;
    do {
        if (param_1 == pStat) {
            return iVar1;
        }
        iVar1 = iVar1 + 1;
        pStat = pStat + 1; // 0x34 bytes: sizeof(CPedStat)
    } while (iVar1 < 0x2b);
    return 0;
}


// 0x625390
unsigned int Func_625390(int param_1, int param_2) {
    return gPedTypes[param_2].m_bits[param_1];
}

// Field offsets follow the original object layout. CPedIntelligence (PedIntelligence.h): +4 task manager, +0x68 event group.
