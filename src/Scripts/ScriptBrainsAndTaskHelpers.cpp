#define TASK_DTOR_EXTERN // ~CTaskComplexJump / ~CTaskComplexUseClosestFreeScriptedAttractor are called, not inlined, here
#include "Vector.h"
#include "Common.h"
#include "rw_min.h"
#include "Maths.h"
#include "Pad.h"
#include "ScriptParam.h"
#include "BaseModelInfo.h"
#include "VehicleModelInfo.h"
#include "PedScriptedTaskRecord.h"
#include "WaitingForBrain.h"
#include "RdataConsts.h"
#include <math.h>
#include "PlayerData.h"
#include "PlayerInfo.h"
#include "PlayerPedData.h"
#include "Clothes.h"
#include "Weapon.h"
#include "FireMgr.h"
#include "Sequence.h"
#include "PedGroup.h"
#include "Pools.h"
#include "StreamedScripts.h"
#include "TaskManager.h"
#include "AudioEngine.h"
#include "Object.h"
#include "Ped.h"
#include "Vehicle.h"
#include "Automobile.h"
#include "Heli.h"
#include <string.h>
#include "UnidentifiedObjects.h"
// Script brains (CBrains: start, attractor, waiting list), script-record helpers, the 1900-1999 command dispatcher,
// and the CTaskComplexSeekEntity<Standard> / CTaskSimpleCarDriveTimed members, in one address run 0x46f2b0-0x4708b0.
// Boundary: unproven: one object by address run; the classes are proven by RTTI, the split is not. It was tried
// split into files by class and failed: the deleting dtors and template members are emitted only in the TU that
// uses them, so each piece needs its users.
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "RunningScript.h"
#include "Brains.h"
#include "Task.h"
#include "EntitySeekPosCalculator.h"
#include "tasks/TaskComplexSeekEntity.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "PatrolRoute.h"
#include "Quaternion.h"
#include "PedIntelligence.h"
#include <new>
#include "BaseModelInfo.h"
#include "Timer.h"
#include "Zone.h"
#include "tasks/TaskComplexClasses.h"
#include "ZoneInfo.h"
#include "DataGlobalsC.h"
#include "StreamingInfo_407.h"
#include "TheScripts.h"
CWaitingForBrain gWaitingEntities[0x96]; // 0xabf020
int gSuppressedVehicleModels[0x28]; // 0xabc2b0
int gVehicleModelsBlockedByScript[0x14]; // 0xabc260
extern int g_b11b60[300]; // 0xb11b60
char gWaterFogScript = 1; // 0x94bd45 name: Android CWaterLevel::m_bWaterFogScript



// 0x46f3a0
CTaskSimpleSetCharDecisionMaker::CTaskSimpleSetCharDecisionMaker(int a0) { m_decisionMaker = a0; }

// 0x46f3c0
CTask* CTaskSimpleSetCharDecisionMaker::Clone() { return new CTaskSimpleSetCharDecisionMaker(m_decisionMaker); }

// 0x46f420
int CTaskSimpleSetCharDecisionMaker::GetTaskType() { return 271; }

// 0x46f430
bool CTaskSimpleSetCharDecisionMaker::MakeAbortable(CPed* a, int b, CEvent* c) { return false; }

// 0x46f460
void CTaskComplexUseSequence::SetProgress(int progress1, int progress2) {
    field_10 = progress1;
    nested_progress = progress2;
}

// 0x46f490
void CParamRecord_46f3a0::Func_46f490(char a0) { field_31 = a0; }

void RequestModel_408b00(int id, int flags); // 0x408b00
// streamed script index requested (model id index + 0x6676)
// 0x46f4b0
void RequestStreamedScript(int index, int flags) { RequestModel_408b00(index + 0x6676, flags); }

// 0x46f4d0
bool Func_46f4d0(int a0) { return gStreamingInfo[a0 + 0x6676].loadState == 1; }

// 0x46f500
int Func_46f500(int a0) { return g_b11b60[a0]; }

// 0x46f530
void CEntitySeekPosCalculator::Compute(CPed* ped, CEntity* e, CVector* out) {}

// 0x46f560 target: ??1CEntitySeekPosCalculator@@QAE@XZ

// 0x46f570
void CParamRecord_46f3a0::Func_46f570(char a0) { field_10 = a0; }

// 0x46f5b0
CTask* CTaskComplexClimb::Clone() { return new CTaskComplexClimb(); }

// 0x46f610
int CTaskComplexClimb::GetTaskType() { return 267; }

// 0x46f620 target: ??_GCTaskComplexClimb@@UAEPAXI@Z

// an object (type 4) whose atomic model is a glass model (part flags 0x2000 / 0x2800)
// 0x46f6c0
bool IsGlassModel(CEntity* e) {
    if ((e->m_typeStatus & 7) != 4)
        return false;
    CBaseModelInfo* a = (CBaseModelInfo*)gModelInfos[e->m_modelIndex]->AsAtomicModelInfoPtr();
    if (!a)
        return false;
    return ((short)a->m_nFlags & 0x7800) == 0x2000 || ((short)a->m_nFlags & 0x7800) == 0x2800;
}

// 0x46f720
void Func_46f720(char a0) { gWaterFogScript = a0; }

// 0x46f730
int ClearAllSuppressedCarModels() {
    gSuppressedVehicleModels[0] = -1;
    gSuppressedVehicleModels[1] = -1;
    gSuppressedVehicleModels[2] = -1;
    gSuppressedVehicleModels[3] = -1;
    gSuppressedVehicleModels[4] = -1;
    gSuppressedVehicleModels[5] = -1;
    gSuppressedVehicleModels[6] = -1;
    gSuppressedVehicleModels[7] = -1;
    gSuppressedVehicleModels[8] = -1;
    gSuppressedVehicleModels[9] = -1;
    gSuppressedVehicleModels[10] = -1;
    gSuppressedVehicleModels[11] = -1;
    gSuppressedVehicleModels[12] = -1;
    gSuppressedVehicleModels[13] = -1;
    gSuppressedVehicleModels[14] = -1;
    gSuppressedVehicleModels[15] = -1;
    gSuppressedVehicleModels[16] = -1;
    gSuppressedVehicleModels[17] = -1;
    gSuppressedVehicleModels[18] = -1;
    gSuppressedVehicleModels[19] = -1;
    gSuppressedVehicleModels[20] = -1;
    gSuppressedVehicleModels[21] = -1;
    gSuppressedVehicleModels[22] = -1;
    gSuppressedVehicleModels[23] = -1;
    gSuppressedVehicleModels[24] = -1;
    gSuppressedVehicleModels[25] = -1;
    gSuppressedVehicleModels[26] = -1;
    gSuppressedVehicleModels[27] = -1;
    gSuppressedVehicleModels[28] = -1;
    gSuppressedVehicleModels[29] = -1;
    gSuppressedVehicleModels[30] = -1;
    gSuppressedVehicleModels[31] = -1;
    gSuppressedVehicleModels[32] = -1;
    gSuppressedVehicleModels[33] = -1;
    gSuppressedVehicleModels[34] = -1;
    gSuppressedVehicleModels[35] = -1;
    gSuppressedVehicleModels[36] = -1;
    gSuppressedVehicleModels[37] = -1;
    gSuppressedVehicleModels[38] = -1;
    gSuppressedVehicleModels[39] = -1;
    return -1;
}

// 0x46f800
void RemoveFromSuppressedCarModelArray(int a0) {
    int* p = (&gSuppressedVehicleModels[0]);
    int i;
    for (i = 0; i < 40; i++, p++) {
        if (*p == a0) {
            *p = -1;
        }
    }
}

// 0x46f830
bool HasCarModelBeenSuppressed(int v) {
    for (unsigned char i = 0; i < 0x28; i++)
        if (gSuppressedVehicleModels[i] == v)
            return true;
    return false;
}

// 0x46f900
bool HasVehicleModelBeenBlockedByScript(int v) {
    for (unsigned char i = 0; i < 0x14; i++)
        if (gVehicleModelsBlockedByScript[i] == v)
            return true;
    return false;
}

// 0x46f860
int ClearAllVehicleModelsBlockedByScript() {
    gVehicleModelsBlockedByScript[0] = -1;
    gVehicleModelsBlockedByScript[1] = -1;
    gVehicleModelsBlockedByScript[2] = -1;
    gVehicleModelsBlockedByScript[3] = -1;
    gVehicleModelsBlockedByScript[4] = -1;
    gVehicleModelsBlockedByScript[5] = -1;
    gVehicleModelsBlockedByScript[6] = -1;
    gVehicleModelsBlockedByScript[7] = -1;
    gVehicleModelsBlockedByScript[8] = -1;
    gVehicleModelsBlockedByScript[9] = -1;
    gVehicleModelsBlockedByScript[10] = -1;
    gVehicleModelsBlockedByScript[11] = -1;
    gVehicleModelsBlockedByScript[12] = -1;
    gVehicleModelsBlockedByScript[13] = -1;
    gVehicleModelsBlockedByScript[14] = -1;
    gVehicleModelsBlockedByScript[15] = -1;
    gVehicleModelsBlockedByScript[16] = -1;
    gVehicleModelsBlockedByScript[17] = -1;
    gVehicleModelsBlockedByScript[18] = -1;
    gVehicleModelsBlockedByScript[19] = -1;
    return -1;
}

// 0x46f8d0
void RemoveFromVehicleModelsBlockedByScript(int a0) {
    int* p = (&gVehicleModelsBlockedByScript[0]);
    int i;
    for (i = 0; i < 20; i++, p++) {
        if (*p == a0) {
            *p = -1;
        }
    }
}

static const float g_8a3718 = 5.0f; // Separate constant at 0x8a3718.

// 0x46f930
void CBrains::ResetScriptBrains() {
    for (unsigned char i = 0; i < 0x46; ++i) {
        m_aScriptForBrains[i].m_StreamedScriptIndex = -1;
        m_aScriptForBrains[i].m_PedModelOrPedGeneratorIndex = 0;
        m_aScriptForBrains[i].m_PercentageChance = 0;
        m_aScriptForBrains[i].field_10 = 0;
        m_aScriptForBrains[i].m_TypeOfBrain = (char)0xff;
        m_aScriptForBrains[i].m_ObjectGroupingId = (char)0xff;
        m_aScriptForBrains[i].m_IsBrainActive = 1;
        m_aScriptForBrains[i].m_ObjectBrainActivationRadius = g_8a3718;
    }
}

// 0x46f970
void CBrains::SwitchAllObjectBrainsWithThisID(char a0, char a1) {
    if (a0 >= 0) {
        int i;
        for (i = 0; i < 70; i++) {
            if (m_aScriptForBrains[i].m_ObjectGroupingId == a0) {
                m_aScriptForBrains[i].m_IsBrainActive = a1;
            }
        }
        return;
    }
}

// 0x46 records of 0x14: id short +0 (-1 free), bytes +2/+3, active +4, float +8 (5 unless positive),
// shorts +0xc/+0xe; or a name at +0xc (0x46fa20): see include/Brains.h
// 0x46f9a0
void CBrains::AddNewScriptBrain(short id, short a, short b, char c, char d, float t) {
    bool found = false;
    unsigned char i = 0;
    do {
        if (found)
            break;
        if (m_aScriptForBrains[i].m_StreamedScriptIndex == -1)
            found = true;
        else
            i++;
    } while (i < 0x46);
    if (!found)
        return;
    tScriptForBrains* r = &m_aScriptForBrains[i];
    r->m_StreamedScriptIndex = id;
    r->m_PercentageChance = b;
    r->m_ObjectGroupingId = d;
    r->m_PedModelOrPedGeneratorIndex = a;
    r->m_TypeOfBrain = c;
    r->m_IsBrainActive = 1;
    r->m_ObjectBrainActivationRadius = t <= 0.0f ? 5.0f : t;
}

// 0x46fa20
void CBrains::AddNewStreamedScriptBrainForCodeUse(short id, const char* name, char c) {
    bool found = false;
    unsigned char i = 0;
    do {
        if (found)
            break;
        if (m_aScriptForBrains[i].m_StreamedScriptIndex == -1)
            found = true;
        else
            i++;
    } while (i < 0x46);
    if (!found)
        return;
    tScriptForBrains* r = &m_aScriptForBrains[i];
    r->m_StreamedScriptIndex = id;
    strcpy(r->m_ScriptName, name);
    r->m_TypeOfBrain = c;
    r->m_ObjectBrainActivationRadius = 5.0f;
    r->m_ObjectGroupingId = (char)0xff;
    r->m_IsBrainActive = 1;
}

// gWaitingEntities (0xabf020) is declared in include/WaitingForBrain.h
// queues the entity for its brain unless it is already queued (first free slot)
// 0x46fbc0
void AddToWaitingForBrain(CEntity* e, short brain) {
    short fr = -1;
    for (short i = 0; i < 0x96; i++) {
        if (!gWaitingEntities[i].entity)
            fr = i;
        else if (gWaitingEntities[i].entity == e)
            return;
    }
    if (fr >= 0) {
        gWaitingEntities[fr].entity = e;
        e->RegisterReference(&gWaitingEntities[fr].entity);
        gWaitingEntities[fr].brain = brain;
    }
}

// drops the entity from the brain waiting list (entries for that brain)
// 0x46fc20
void RemoveFromWaitingForBrain(CEntity* e, short brain) {
    CWaitingForBrain* p = gWaitingEntities;
    for (int n = 0x96; n != 0; n--, p++) {
        CEntity* ent = p->entity;
        if (ent == e && p->brain == brain) {
            if (ent)
                ent->CleanUpOldReference(&p->entity);
            p->entity = 0;
            p->brain = -1;
        }
    }
}

// CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard> (include/tasks/TaskComplexSeekEntity.h):
// this unit holds the ctor, 0x470000-0x4700d0 and CreateSubTask 0x472170 (explicitly instantiated
// below); Clone and slots 8-10 are in Tasks/TaskTypes/TaskComplexSeekEntityStandard.cpp
// 0x46fc70 target: ??0?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorStandard@@@@QAE@PAVCEntity@@HHMMM_N1@Z

// 0x46fd30
int Func_46fd30(const CVector* p0, const CVector* p1) { // the two vectors are equal
    if (p0->x == p1->x) {
        if (p0->y == p1->y) {
            if (p0->z == p1->z) {
                return 1;
            }
            return 0;
        }
    }
    return 0;
}

// the two vectors differ: the original inlines a bool equality helper (its `mov eax,1; xor ecx,ecx;
// test al,al; sete al` tail is the `!` of an inlined bool, not of an int)
static inline bool VectorsEqual_46fd70(const CVector* a, const CVector* b) {
    return a->x == b->x && a->y == b->y && a->z == b->z;
}

// 0x46fd70
bool VectorsDiffer(const CVector* a, const CVector* b) { return !VectorsEqual_46fd70(a, b); }

// the go-to target (+0x10), radius +0x1c / +0x20; flag 4 of +0x24 marks it new (unless unchanged and not forced)
// 0x46fdd0
void CTaskComplexGoToPointAndStandStill::SetTarget(CVector* p, float r, float r2, char force) {
    // the self-compare of +0x1c is in the original (a NaN-aware test); kept for the match
    if (!force && this->m_vecTargetPoint.x == p->x && this->m_vecTargetPoint.y == p->y && this->m_vecTargetPoint.z == p->z && this->m_fRadius == this->m_fRadius && this->m_fMoveStateRadius == r2)
        return;
    this->m_vecTargetPoint = *p;
    this->m_fRadius = r;
    m_bNewTarget = 1;
    this->m_fMoveStateRadius = r2;
}

// 0x46fe50
void CTaskComplexGoToPointAndStandStill::SetTrackingEntity(bool b) { m_bTrackingEntity = b; }

// 0x46fe80
CTaskSimpleCarDriveTimed::CTaskSimpleCarDriveTimed(CVehicle* veh, int time)
    : CTaskSimpleCarDrive(veh, 0, 0), duration(time) {}

// 0x46fec0
CTaskSimpleCarDriveTimed::~CTaskSimpleCarDriveTimed() {}

// 0x46fed0
CTask* CTaskSimpleCarDriveTimed::Clone() {
    return new CTaskSimpleCarDriveTimed(m_pVehicle, duration);
}

// 0x46ff60
int CTaskSimpleCarDriveTimed::GetTaskType() { return 719; }


// 0x46ff70
bool CTaskSimpleCarDriveTimed::ProcessPed(CPed* ped) {
    if (!timer.set)
        timer.Set(gTimeMs, duration);
    bool out = false;
    if (timer.set) {
        if (timer.reset) {
            timer.start = gTimeMs;
            timer.reset = false;
        }
        out = timer.start + timer.length <= gTimeMs;
    }
    if (out)
        return true;
    return CTaskSimpleCarDrive::ProcessPed(ped);
}

// 0x46ffd0 target: ??_GCTaskSimpleCarDriveTimed@@UAEPAXI@Z

// 0x470000 target: ?GetTaskType@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorStandard@@@@UAEHXZ
template <class T>
int CTaskComplexSeekEntity<T>::GetTaskType() { return 0x38b; }

// 0x470010 target: ??1?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorStandard@@@@UAE@XZ

// abort: a non-urgent one drops the time limit; when the subtask gives in, retarget at once
// 0x470070 target: ?MakeAbortable@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorStandard@@@@UAE_NPAVCPed@@HPAVCEvent@@@Z
template <class T>
bool CTaskComplexSeekEntity<T>::MakeAbortable(CPed* ped, int b, CEvent* c) {
    if (!b) {
        time = -1;
        limitTimer.start = gTimeMs;
        limitTimer.length = (unsigned)-1;
        limitTimer.set = true;
    }
    bool aborted = m_pSubTask->MakeAbortable(ped, b, c);
    if (aborted) {
        retargetTimer.start = gTimeMs;
        retargetTimer.length = 0;
        retargetTimer.set = true;
    }
    return aborted;
}

// 0x4700d0 target: ??_G?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorStandard@@@@UAEPAXI@Z

// 0x470160 target: ?SetTrackingEntity@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorStandard@@@@QAEXD@Z
template <class T>
void CTaskComplexSeekEntity<T>::SetTrackingEntity(char a0) { bit3 = a0; }

// 0x470180 target: ?SetMoveState@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorStandard@@@@QAEXH@Z
template <class T>
void CTaskComplexSeekEntity<T>::SetMoveState(int a0) { moveState = a0; }

// 0x470190 target: ?SetGoToPointDistance@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorStandard@@@@QAEXM@Z
template <class T>
void CTaskComplexSeekEntity<T>::SetGoToPointDistance(float a0) { radius3 = a0; }

// 0x4701a0 target: ?GetSeekPos@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorStandard@@@@QAE?AUCVector@@PAVCPed@@@Z

// 0x4701d0
CVector* CPlaceable::Func_4701d0() { return m_matrix ? &m_matrix->pos : (CVector*)&m_placement; }

// 0x4701e0
CParamRecord_46f3a0* CParamRecord_46f3a0::Func_4701e0(float a0, float a1, float a2, float a3) {
    field_0 = a0;
    field_4 = a1;
    field_8 = a2;
    field_c = a3;
    return this;
}

// 0x46f2b0
CPatrolRoute::PointInfo::~PointInfo() {}

// 0x470200
void CMatrix::AddTranslation(const CVector& v) {
    float y = v.y;
    float z = v.z;
    float x = v.x;
    pos.x = pos.x + x;
    pos.y = y + pos.y;
    pos.z = pos.z + z;
}

// 0x470240 target: ??0PointInfo@CPatrolRoute@@QAE@XZ

// 0x470290
bool CPatrolRoute::Add(const CVector* pos, const PointInfo* namesIn) {
    if (count < 8) {
        points[count] = *pos;
        char c;
        PointInfo* e = &pairs[count];
        char* s = (char*)namesIn->name;
        int off = e->name - s;
        do {
            c = *s;
            s[off] = c;
            s++;
        } while (c != 0);
        s = (char*)namesIn->name2;
        off = e->name2 - s;
        do {
            c = *s;
            s[off] = c;
            s++;
        } while (c != 0);
        count++;
        return true;
    }
    return false;
}

extern int gOpenSequence;       // 0x946bb8
// the hold / pick-up object task commands (0x70a, 0x9a0): ped (-1: the open sequence), object, offset, bone,
// flags, anim / block ("NULL" either: a plain hold), animated pick-up when param 0 of the last read; 0x70a
// as a secondary task (slot 4)
// 0x470330
void CEntitySeekPosCalculatorStandard::Compute(CPed* ped, CEntity* e, CVector* out) {
    *out = e->m_matrix ? e->m_matrix->pos : *e->m_placement.GetPos();
}

// 0x470300 target: ??_GCTaskSimpleSetCharDecisionMaker@@UAEPAXI@Z

// 0x470360
void CRunningScript::Func_470360(int command) {
    CollectParameters(7);
    int pedHandle = gScriptParams[0].iParam;
    CCutsceneObject* obj = gObjectPool->GetAtRef(gScriptParams[1].iParam);
    CVector off = CVector(gScriptParams[2].fParam, gScriptParams[3].fParam, gScriptParams[4].fParam);
    char bone = (char)gScriptParams[5].iParam;
    char flags = (char)gScriptParams[6].iParam;
    char anim[0x18];
    ReadTextLabel(anim, 0x18);
    char block[0x10];
    ReadTextLabel(block, 0x10);
    bool hold = !strcmp(anim, "NULL") || !strcmp(block, "NULL");
    CollectParameters(1);
    int animFlags = gScriptParams[0].iParam ? 0x10 : 0x18;
    CTaskSimpleHoldEntity* t;
    if (hold)
        t = new CTaskSimpleHoldEntity((CEntity*)obj, &off, bone, flags, 0xbf, 0, 0);
    else
        t = new CTaskSimpleHoldEntity((CEntity*)obj, &off, bone, flags, anim, block, animFlags);
    if (pedHandle != -1) {
        CPed* ped = gPedPool->GetAtRef(pedHandle);
        ped->m_intelligence->GetTaskManager()->SetTaskSecondary((CTask*)t, command == 0x70a ? 4 : 0);
        ms_scriptedTasks[GetScriptedTaskSlot()].SetTask((CEntity*)ped, command, (CTask*)t);
        return;
    }
    if (command != 0x70a)
        return;
    gSequences[gOpenSequence].AddTask(new CTaskSimpleAffectSecondaryBehaviour(1, 4, (CTask*)t));
}

// 0x4705e0
void AddToSuppressedCarModelArray(int value) {
    for (unsigned char i = 0; i < 0x28; ++i)
        if (gSuppressedVehicleModels[i] == value)
            return;
    unsigned char i = 0;
    bool found = false;
    do {
        if (found)
            break;
        if (gSuppressedVehicleModels[i] == -1)
            found = true;
        else
            ++i;
    } while (i < 0x28);
    gSuppressedVehicleModels[i] = value; // sic: the original also writes when the list is full.
}

// 0x470640
void AddToVehicleModelsBlockedByScript(int value) {
    for (unsigned char i = 0; i < 0x14; ++i)
        if (gVehicleModelsBlockedByScript[i] == value)
            return;
    unsigned char i = 0;
    bool found = false;
    do {
        if (found)
            break;
        if (gVehicleModelsBlockedByScript[i] == -1)
            found = true;
        else
            ++i;
    } while (i < 0x14);
    gVehicleModelsBlockedByScript[i] = value; // sic: the original also writes when the list is full.
}

// 0x4706a0
CBrains::CBrains() { ResetScriptBrains(); }

// the script brains (CBrains, Brains.h)

// 0x46fa90
short CBrains::GetIndexOfScriptBrainWithThisName(const char* name, char type) {
    for (unsigned short i = 0; i < 0x46; ++i) {
        tScriptForBrains* brain = &m_aScriptForBrains[i];
        if (brain->m_TypeOfBrain == type && !_stricmp(brain->m_ScriptName, name))
            return i;
    }
    return -1;
}

extern CStreamedScripts gStreamedScripts; // 0xabf4d0

// 0x46fae0
void CBrains::RequestAttractorScriptBrainWithThisName(const char* name) {
    short index = GetIndexOfScriptBrainWithThisName(name, 5);
    if (index < 0)
        return;

    tScriptForBrains* brain = &m_aScriptForBrains[index];
    int script = brain->m_StreamedScriptIndex;
    if (gStreamingInfo[script + 0x6676].loadState != 1)
        RequestModel_408b00(script + 0x6676, 0x10);
    ++gStreamedScripts.entries[brain->m_StreamedScriptIndex].m_NumberOfUsers;
}

// 0x46fb80
char CBrains::HasAttractorScriptBrainWithThisNameLoaded(const char* name) {
    short index = GetIndexOfScriptBrainWithThisName(name, 5);
    if (index >= 0) {
        short script = m_aScriptForBrains[index].m_StreamedScriptIndex;
        if (gStreamingInfo[script + 0x6676].loadState == 1)
            return 1;
    }
    return 0;
}

extern CStreamedScripts gStreamedScripts; // 0xabf4d0
void RemoveFromWaitingForBrain(CEntity* e, short brain); // 0x46fc20
// starts the brain's streamed script for the entity: the script gets the brain type (+0xc9) and the entity
// handle (+0x3c; type 5 also b at +0x40); peds lose their pending brain, objects get mode 3 at +0x140
// 0x4706b0
void CBrains::StartNewStreamedScriptBrain(unsigned char brain, CEntity* e, bool b) {
    tScriptForBrains* r = &m_aScriptForBrains[brain];
    CRunningScript* s = gStreamedScripts.StartNewStreamedScript(r->m_StreamedScriptIndex);
    s->brainType = r->m_TypeOfBrain;
    switch (r->m_TypeOfBrain) {
        case 0:
        case 3:
        case 5: {
            CPed* ped = (CPed*)e;
            int i = gPedPool->GetIndex(ped);
            s->locals[0] = gPedPool->GetFlagsByte(i) + i * 0x100;
            ped->m_nThirdPedFlags |= 0x800000;
            if (r->m_TypeOfBrain == 5)
                s->locals[1] = (unsigned char)b;
            ped->m_nThirdPedFlags &= 0xfeffffff;
            RemoveFromWaitingForBrain(e, ped->m_StreamedScriptBrainToLoad);
            ped->m_StreamedScriptBrainToLoad = -1;
            return;
        }
        case 1:
        case 4: {
            int i = (CCutsceneObject*)e - gObjectPool->objects;
            s->locals[0] = gObjectPool->GetFlagsByte(i) + i * 0x100;
            ((CObject*)e)->m_objectFlags |= 0x300000;
            return;
        }
    }
}

// 0x4707c0
void CBrains::StartAttractorScriptBrainWithThisName(const char* name, CPed* ped, bool b) {
    if ((ped->m_nThirdPedFlags & 0x1800000) == 0) {
        short index = GetIndexOfScriptBrainWithThisName(name, 5);
        if (index >= 0)
            StartNewStreamedScriptBrain(index, ped, b);
    }
}

// the object's brain (+0x168) is of type 1 and the player is within its radius (+8 of the brain record)
// 0x470800
bool CBrains::IsObjectWithinBrainActivationRange(CObject* e, CVector* player) {
    int idx = e->m_brainIndex;
    tScriptForBrains* r = &m_aScriptForBrains[idx];
    if (r->m_TypeOfBrain != 1)
        return false;
    CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
    CVector pv = *p;
    float dx = player->x - pv.x, dy = player->y - pv.y, dz = player->z - pv.z;
    float sum = dx * dx + dy * dy + dz * dz;
    float d = sqrt(sum);
    if (r->m_ObjectBrainActivationRadius > d)
        return true;
    return false;
}

int GetNavZoneIndexByName(const char* name, int type); // 0x586840 zone index by name
int FindIplSlot(const char* name);           // 0x404ba0
void RequestIplAndIgnore(int slot);          // 0x405950
int GetPedTypeBit(int a0); // 0x6251d0
void Func_4a1190();                         // 0x4a1190
extern char gString[24];           // 0xb12020
void StrUpper(char* s);                     // 0x735d70 (a-z upper-cased in place)
void RequestCarRecording(int number);       // 0x45e650 car recording requested
bool HasCarRecordingBeenLoaded(int number); // 0x45e690 car recording loaded
extern CAudioEngine AudioEngine;                  // 0x93c998
int GetNavZoneIndexByName(const char* name, int type); // 0x586840 navigation zone index by name
unsigned int Func_4a0d60(int a, int b);                   // 0x4a0d60
unsigned char* Func_4a0d20(int key);                      // 0x4a0d20
void Func_4a1fe0(int id, int unused);                     // 0x4a1fe0 (Fx/CFx.cpp)
void Func_4a11d0();                                       // 0x4a11d0
extern int gChainControl;         // 0xc09ad8
extern char gWaterFogScript;             // 0x94bd45
extern int g_945740;              // 0x945740
// commands 1900-1999; written lazily: a command not written yet stops at its original case label
// declarations for commands 0x770-0x7a6 (part 1)
void RemoveIplAndIgnore(int slot);   // 0x405990
void IgnoreIplWhenDeleted_4059d0(int slot); // 0x4059d0
class CTrain* Func_706190(class CTrain* veh, unsigned char b); // 0x706190
int GetActualScriptThingIndex(int handle, unsigned char type); // 0x488d00
int GetScriptedTaskStatus(CPed* ped, int a1);                        // 0x625070
class CEntity* Func_4a35e0(float* pos);                  // 0x4a35e0
// declarations for commands 0x7a7-0x7cd (part 2)
char IsEntityWithinAnySearchLight(CPlaceable* ped, int* out);                                                     // 0x499420
void Func_706070(class CTrain* p);                                                               // 0x706070
void Func_7060b0(class CTrain* param_1);                                                         // 0x7060b0
void SetTrainPosition(class CTrain* param_1, CVector pos);                                         // 0x707480
void Func_5a0f90(unsigned handle, char v);                                                       // 0x5a0f90
// 0x7c4 / 0x7c6: the entity (object / vehicle) turned to the quaternion in params 1..4, position kept
static __forceinline void SetEntityQuat_p2(CPhysical* e, int* p) { // the original inlines it at both commands
    CQuaternion q;
    for (int i = 0; i < 4; i++)
        (&q.x)[i] = *(float*)&p[i + 1];
    RwMatrix rw;
    q.Get(&rw);
    CPlaceable* pl = (CPlaceable*)e;
    float* src = pl->m_matrix ? &pl->m_matrix->pos.x : &pl->m_placement.x;
    float pos[3] = {src[0], src[1], src[2]};
    {
        CMatrix m(&rw, false);
        pl->SetMatrix(&m);
    }
    pl->SetPosnV((CVector*)pos);
}
// 0x7c3: the quaternion of the entity's frame matrix into params 0..3
static __forceinline void GetEntityQuat_p2(CCutsceneObject* e, tScriptParam* p) {
    CQuaternion q;
    RwObject* rwobj = e->m_rwObject;
    q.Func_5b2b10(rwobj ? &rwobj->parent->modelling.right.x : 0);
    p[0].fParam = q.x;
    p[1].fParam = q.y;
    p[2].fParam = q.z;
    p[3].fParam = q.w;
}
// 0x4708b0
char CRunningScript::ProcessCommands1900To1999(int command) {
    static const unsigned kCases_4708b0[100] = {
        // original case label of commands 1900.. (default 0x471fbb)
        0x4708fa,
        0x47095e,
        0x470949,
        0x4709c7,
        0x4709f6,
        0x470a56,
        0x470a9e,
        0x470949,
        0x470949,
        0x470949,
        0x470b4b,
        0x470b7d,
        0x470baf,
        0x470949,
        0x470be3,
        0x470c34,
        0x470c86,
        0x470cc5,
        0x470d3e,
        0x470949,
        0x470d4f,
        0x470e18,
        0x470e3d,
        0x470e62,
        0x470e88,
        0x470949,
        0x470ebf,
        0x470949,
        0x470f99,
        0x470fc4,
        0x470fe9,
        0x471057,
        0x471146,
        0x470949,
        0x470949,
        0x471177,
        0x4711db,
        0x470949,
        0x4711f8,
        0x471222,
        0x47122c,
        0x470949,
        0x471236,
        0x471261,
        0x471290,
        0x4712c9,
        0x470949,
        0x470949,
        0x470949,
        0x4712ed,
        0x471303,
        0x471319,
        0x47132f,
        0x4713b2,
        0x470949,
        0x4713ca,
        0x471449,
        0x4714c1,
        0x471533,
        0x4715b6,
        0x47160c,
        0x471628,
        0x470949,
        0x471685,
        0x471711,
        0x470949,
        0x470949,
        0x471783,
        0x4717ba,
        0x4717f3,
        0x470949,
        0x471915,
        0x471955,
        0x470949,
        0x470949,
        0x470949,
        0x470949,
        0x471fbb,
        0x470949,
        0x47199d,
        0x4719c7,
        0x471a4f,
        0x471a7d,
        0x471aac,
        0x471ace,
        0x471ae9,
        0x470949,
        0x471b1b,
        0x471b78,
        0x471c30,
        0x471c8c,
        0x471d45,
        0x470949,
        0x471d9d,
        0x470949,
        0x471df9,
        0x471e33,
        0x471e78,
        0x470949,
        0x470949,
    };
    switch (command) {
        case 0x7a7: { // task jetpack (ped)
            CollectParameters(1);
            int ped = gScriptParams[0].iParam;
            CTask* t = new CTaskSimpleJetPack((int*)0, 10.0f, 0, 0);
            GivePedScriptedTask(ped, t, command);
            return 0;
        }
        case 0x7a8: // 0xc41b12 = (param == 0)
            CollectParameters(1);
            g_c41b12_p2 = gScriptParams[0].iParam == 0;
            return 0;
        case 0x7a9: { // ped (handle): 0x499420 -> value (-1 and false when none)
            CollectParameters(1);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            char ok = 0;
            gScriptParams[0].iParam = -1;
            int out;
            if (IsEntityWithinAnySearchLight(ped, &out)) {
                gScriptParams[0].iParam = out;
                ok = 1;
            }
            StoreParameters(1);
            UpdateCompareFlag(ok);
            return 0;
        }
        case 0x7ab: { // vehicle (handle, -1: none) +0x4c4 equals vehicle 2 (or is set when 2 is none; vehicle 1 none: 2 +0x4c8 set)
            CollectParameters(2);
            CVehicle* a = gScriptParams[0].iParam == -1 ? 0 : gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            CVehicle* b = gScriptParams[1].iParam == -1 ? 0 : gVehiclePool->GetAtRef(gScriptParams[1].iParam);
            char f = 0;
            if (a) {
                if (b)
                    f = a->m_pTowingVehicle == b;
                else
                    f = a->m_pTowingVehicle != 0;
            } else
                f = b->m_pVehicleBeingTowed != 0; // sic: no null check
            UpdateCompareFlag(f);
            return 0;
        }
        case 0x7ac: { // vehicle (handle, -1: none): virtual +0xf8, else that of vehicle 2's +0x4c8
            CollectParameters(2);
            CVehicle* a = gScriptParams[0].iParam == -1 ? 0 : gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            CVehicle* b = gScriptParams[1].iParam == -1 ? 0 : gVehiclePool->GetAtRef(gScriptParams[1].iParam);
            if (a) {
                a->BreakTowLink(); // vtable slot 62 (0xf8)
            } else {
                CVehicle* t = b->m_pVehicleBeingTowed; // sic: no null check
                if (t)
                    t->BreakTowLink(); // vtable slot 62 (0xf8)
            }
            return 0;
        }
        case 0x7b3: { // ped group (handle): default task allocator type (param 2)
            CollectParameters(2);
            int i = GetActualScriptThingIndex(gScriptParams[0].iParam, 8);
            if ((unsigned)i > 7)
                return 0;
            gPedGroups[i].intel.SetDefaultTaskAllocatorType(gScriptParams[1].iParam);
            return 0;
        }
        case 0x7bb: // vehicle (handle) byte +0x3d9 = param
            CollectParameters(2);
            gVehiclePool->GetAtRef(gScriptParams[0].iParam)->m_autoPilot.m_ucHeliSpeedMult = (char)gScriptParams[1].iParam; // +0x3d9 = autopilot +0x49
            return 0;
        case 0x7bc: { // ped (handle, -1: the open sequence) decision maker (decision maker handle, -1: none)
            CollectParameters(2);
            int ped = gScriptParams[0].iParam;
            int dm = -1;
            if (gScriptParams[1].iParam != -1)
                dm = GetActualScriptThingIndex(gScriptParams[1].iParam, 7);
            if (ped != -1) {
                CPed* p = gPedPool->GetAtRef(ped);
                p->m_intelligence->SetPedDecisionMakerType(dm);
            } else {
                CTask* t = new CTaskSimpleSetCharDecisionMaker(dm);
                GivePedScriptedTask(-1, t, command);
            }
            return 0;
        }
        case 0x7bd: { // vehicle (handle): 0x706070
            CollectParameters(1);
            CVehicle* v = gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if (v)
                Func_706070((CTrain*)v);
            return 0;
        }
        case 0x7be: { // vehicle (handle): 0x7060b0
            CollectParameters(1);
            CVehicle* v = gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if (v)
                Func_7060b0((CTrain*)v);
            return 0;
        }
        case 0x7bf: // 0x5a0f90 (handle, byte)
            CollectParameters(2);
            Func_5a0f90(gScriptParams[0].iParam, (char)(unsigned char)gScriptParams[1].iParam);
            return 0;
        case 0x7c3: // object (handle) -> quaternion (4)
            CollectParameters(1);
            GetEntityQuat_p2(gObjectPool->GetAtRef(gScriptParams[0].iParam), &gScriptParams[0]);
            StoreParameters(4);
            return 0;
        case 0x7c5: // vehicle (handle) -> quaternion (4)
            CollectParameters(1);
            GetEntityQuat_p2((CCutsceneObject*)gVehiclePool->GetAtRef(gScriptParams[0].iParam), &gScriptParams[0]);
            StoreParameters(4);
            return 0;
        case 0x7c4: // object (handle) turned to quaternion (4)
            CollectParameters(5);
            SetEntityQuat_p2((CPhysical*)gObjectPool->GetAtRef(gScriptParams[0].iParam), &gScriptParams[0].iParam);
            return 0;
        case 0x7c6: // vehicle (handle) turned to quaternion (4)
            CollectParameters(5);
            SetEntityQuat_p2((CPhysical*)gVehiclePool->GetAtRef(gScriptParams[0].iParam), &gScriptParams[0].iParam);
            return 0;
        case 0x7c7: { // vehicle (handle) 0x707480 (x, y, z)
            CollectParameters(4);
            CTrain* v = (CTrain*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            SetTrainPosition(v, *(CVector*)&gScriptParams[1]);
            return 0;
        }
        case 0x7c9: { // task go pick up object (ped, object)
            CollectParameters(2);
            CCutsceneObject* o = gObjectPool->GetAtRef(gScriptParams[1].iParam);
            CTask* t = new CTaskComplexGoPickUpEntity((CEntity*)o, 0x51);
            GivePedScriptedTask(gScriptParams[0].iParam, t, command);
            return 0;
        }
        case 0x7cd: { // task sequence (ped, x, y, z, heading in degrees, speed): go to the point and stand, then slide to it
            CollectParameters(6);
            int ped = gScriptParams[0].iParam;
            float pos[3];
            pos[0] = gScriptParams[1].fParam;
            pos[1] = gScriptParams[2].fParam;
            pos[2] = gScriptParams[3].fParam;
            float heading = (float)(gScriptParams[4].fParam * 3.1415927410125732 / 180.0);
            float speed = gScriptParams[5].fParam;
            if (!(speed >= 0.0f))
                speed = 0.1f;
            CTaskComplexSequence* seq = new CTaskComplexSequence();
            seq->AddTask(new CTaskComplexGoToPointAndStandStill(4, (CVector*)pos, 0.5f, 2.0f, 0, 0));
            seq->AddTask(new CTaskSimpleSlideToCoord((CVector*)pos, heading, speed));
            GivePedScriptedTask(ped, seq, command);
            return 0;
        }
        case 0x770: // ped (handle) +0x470 bit 29 = param
            CollectParameters(2);
            if (gScriptParams[1].iParam)
                gPedPool->GetAtRef(gScriptParams[0].iParam)->m_nSecondPedFlags |= 0x20000000;
            else
                gPedPool->GetAtRef(gScriptParams[0].iParam)->m_nSecondPedFlags &= ~0x20000000u;
            return 0;
        case 0x771: { // model info (index), when its virtual +0x10 is 6 and +0x24 is set: byte +0x31 = param
            CollectParameters(2);
            CBaseModelInfo* mi = gModelInfos[gScriptParams[0].iParam];
            if (mi && mi->GetModelType() == 6 && ((CVehicleModelInfo*)mi)->m_pPlateMaterial) // type 6: a vehicle
                ((CVehicleModelInfo*)mi)->m_nPlateType = (char)gScriptParams[1].iParam;
            return 0;
        }
        case 0x772: { // task seek entity 0x46fc70 (ped, vehicle, time, radius; time < 0: 50 s)
            CollectParameters(4);
            int ped = gScriptParams[0].iParam;
            float r = gScriptParams[3].fParam;
            CVehiclePoolSlot* veh = gVehiclePool->GetAtRef(gScriptParams[1].iParam);
            int time = gScriptParams[2].iParam;
            if (time < 0)
                time = 50000;
            CTask* t = new CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard>((CEntity*)veh, time, 1000, r, 2.0f, 2.0f, true, true);
            GivePedScriptedTask(ped, t, command);
            return 0;
        }
        case 0x777: { // ipl (name) removed and ignored
            char name[0x12];
            ReadTextLabel(name, 0x12);
            RemoveIplAndIgnore(FindIplSlot(name));
            return 0;
        }
        case 0x778: { // ipl (name): ignored when deleted
            char name[0x12];
            ReadTextLabel(name, 0x12);
            IgnoreIplWhenDeleted_4059d0(FindIplSlot(name));
            return 0;
        }
        case 0x77b: { // ped (handle) acquaintance (how) with ped type (param 3) cleared
            CollectParameters(3);
            int how = gScriptParams[1].iParam, type = gScriptParams[2].iParam;
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            (&ped->m_acquaintance)->ClearAsAcquaintance(how, GetPedTypeBit(type));
            return 0;
        }
        case 0x77c: // ped (handle) acquaintance (how) reset
            CollectParameters(2);
            (&gPedPool->GetAtRef(gScriptParams[0].iParam)->m_acquaintance)->ClearAcquaintances(gScriptParams[1].iParam);
            return 0;
        case 0x77d: { // vehicle (handle) pitch in degrees (0..360)
            CollectParameters(1);
            float v = ((CAutomobile*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->GetCarPitch();
            v = (float)(v * 180.0 / PI);
            if (v < 0.0f)
                v = (float)(v + 360.0);
            if (360.0f < v)
                v = (float)(v - 360.0);
            gScriptParams[0].fParam = v;
            StoreParameters(1);
            return 0;
        }
        case 0x780: { // vehicle (handle) follows ped (handle, if >= 0) or vehicle (handle, if >= 0) (float a, float b)
            CollectParameters(5);
            CVehiclePoolSlot* veh = gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            CEntity* target = 0;
            if (gScriptParams[1].iParam >= 0)
                target = (CEntity*)gPedPool->GetAtRef(gScriptParams[1].iParam);
            if (gScriptParams[2].iParam >= 0)
                target = (CEntity*)gVehiclePool->GetAtRef(gScriptParams[2].iParam);
            float a = gScriptParams[3].fParam, b = gScriptParams[4].fParam;
            if (veh->m_autoPilot.m_nCarMission != 0x39 && veh->m_autoPilot.m_nCarMission != 0x3a)
                veh->m_autoPilot.m_nCarMission = 0x33;
            CEntity** ref = (CEntity**)&veh->m_autoPilot.m_TargetEntity;
            if (*ref)
                (*ref)->CleanUpOldReference(ref);
            *ref = target;
            target->RegisterReference(ref); // sic: no null check
            ((CHeli*)veh)->m_fMinAltitude = b; // sic: no type check; CPlane::m_minAltitude has the same offset (Heli.h)
            veh->m_autoPilot.m_nCruiseSpeed = 0x64;
            veh->m_autoPilot.m_ucHeliTargetDist = (char)(int)a;
            return 0;
        }
        case 0x786: { // box (x0 y0 z0 x1 y1 z1, ordered per axis) 0x5496e0 -> value
            CollectParameters(6);
            float v[6];
            for (int i = 0; i < 6; i++)
                v[i] = gScriptParams[i].fParam;
            for (int i = 0; i < 3; i++) {
                if (v[i + 3] < v[i]) {
                    float t = v[i];
                    v[i] = v[i + 3];
                    v[i + 3] = t;
                }
            }
            gScriptParams[0].iParam = gFireManager.GetNumFiresInArea(v[0], v[1], v[2], v[3], v[4], v[5]);
            StoreParameters(1);
            return 0;
        }
        case 0x788: // vehicle (handle) 0x70dd90 (param 2)
            CollectParameters(2);
            ((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->SetRopeType((unsigned char)gScriptParams[1].iParam);
            return 0;
        case 0x789: // vehicle (handle) 0x70def0
            CollectParameters(1);
            ((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->ReleasePickedUpEntityWithWinch();
            return 0;
        case 0x78a: { // vehicle (handle) 0x706190 (vehicle, byte) -> vehicle handle or -1
            CollectParameters(2);
            CVehicle* veh = gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            CTrain* r = Func_706190((CTrain*)veh, (unsigned char)gScriptParams[1].iParam);
            if (r) {
                int i = (CVehiclePoolSlot*)r - gVehiclePool->objects;
                gScriptParams[0].iParam = (i << 8) + (unsigned char)((gVehiclePool->flags[i].free << 7) | gVehiclePool->flags[i].id);
            } else
                gScriptParams[0].iParam = -1;
            StoreParameters(1);
            return 0;
        }
        case 0x78b: { // vehicle (handle) 0x70df40 -> its handle as vehicle, ped or object (others -1)
            CollectParameters(1);
            CEntity* e = ((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->QueryPickedUpEntityWithWinch();
            gScriptParams[0].iParam = gScriptParams[1].iParam = gScriptParams[2].iParam = -1;
            if (e) {
                switch ((char)e->m_typeStatus & 7) {
                    case 2: {
                        int i = (CVehiclePoolSlot*)e - gVehiclePool->objects;
                        gScriptParams[0].iParam = (i << 8) + (unsigned char)((gVehiclePool->flags[i].free << 7) | gVehiclePool->flags[i].id);
                        break;
                    }
                    case 3: {
                        int i = gPedPool->GetIndex((CPed*)e);
                        gScriptParams[1].iParam = (i << 8) + (unsigned char)((gPedPool->flags[i].free << 7) | gPedPool->flags[i].id);
                        break;
                    }
                    case 4: {
                        int i = (CCutsceneObject*)e - gObjectPool->objects;
                        gScriptParams[2].iParam = (i << 8) + (unsigned char)((gObjectPool->flags[i].free << 7) | gObjectPool->flags[i].id);
                        break;
                    }
                }
            }
            StoreParameters(3);
            return 0;
        }
        case 0x78f: { // task climb (ped, flag)
            CollectParameters(2);
            int ped = gScriptParams[0].iParam;
            bool flag = gScriptParams[1].iParam != 0;
            CTaskComplexClimb* t = new CTaskComplexClimb();
            t->m_UsePlayerLaunchForce = flag;
            GivePedScriptedTask(ped, t, command);
            return 0;
        }
        case 0x7a0: { // task use sequence (ped, sequence handle, a, b)
            CollectParameters(4);
            int ped = gScriptParams[0].iParam;
            int seq = GetActualScriptThingIndex(gScriptParams[1].iParam, 4);
            int a = gScriptParams[2].iParam, b = gScriptParams[3].iParam;
            if ((unsigned)seq > 0x3f)
                return 0;
            CTaskComplexUseSequence* t = new CTaskComplexUseSequence(seq);
            t->field_10 = a;
            t->nested_progress = b;
            GivePedScriptedTask(ped, t, command);
            return 0;
        }
        case 0x7a4: { // ped (handle): intelligence +0x10 -> (+0x10 value, +0x10 of its task 0x113 or -1)
            CollectParameters(1);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            int a = -1, b = -1;
            if (GetScriptedTaskStatus(ped, 0x618)) {
                CTask* o = ped->m_intelligence->GetTaskManager()->primary[3]; // intelligence +0x10
                a = ((CTaskComplexUseSequence*)o)->field_10; // slot 3 holds the 0x618 task, a CTaskComplexUseSequence (see Scripts/ScriptSearchLights.cpp 0x646)
                CTask* t = o->GetSubTask();
                if (t && t->GetTaskType() == 0x113)
                    b = ((CTaskComplexUseSequence*)t)->field_10;
            }
            gScriptParams[0].iParam = a;
            gScriptParams[1].iParam = b;
            StoreParameters(2);
            return 0;
        }
        case 0x7a6: { // nearest 0x4a35e0 (x, y, z) -> its position, or -4000 x3
            CollectParameters(3);
            float pos[3];
            pos[0] = gScriptParams[0].fParam;
            pos[1] = gScriptParams[1].fParam;
            pos[2] = gScriptParams[2].fParam;
            CEntity* e = Func_4a35e0(pos);
            if (e) {
                CVector* m = e->m_matrix ? &e->m_matrix->pos : e->m_placement.GetPos();
                gScriptParams[0].fParam = m->x;
                gScriptParams[1].fParam = m->y;
                gScriptParams[2].fParam = m->z;
            } else {
                gScriptParams[0].fParam = gScriptParams[1].fParam = gScriptParams[2].fParam = -4000.0f;
            }
            StoreParameters(3);
            return 0;
        }
        case 0x76d: { // zone (label) info byte (param) -> value
            char name[8];
            ReadTextLabel(name, 8);
            CollectParameters(1);
            short z = (short)GetNavZoneIndexByName(name, 2);
            unsigned short zi = gNavigationZoneArray[z].m_ZoneInfoIndex;
            gScriptParams[0].iParam = gZoneInfos[zi].GangStrength[gScriptParams[0].iParam];
            StoreParameters(1);
            return 0;
        }
        case 0x781:
        case 0x782: { // weapon info (type) +0xc / slot (+0x14)
            CollectParameters(1);
            CWeaponInfo* w = GetWeaponInfo(gScriptParams[0].iParam, 1);
            gScriptParams[0].iParam = command == 0x781 ? w->model : w->slot;
            StoreParameters(1);
            return 0;
        }
        case 0x783: // 0x4a0d60 (a, b) -> value
            CollectParameters(2);
            gScriptParams[0].iParam = Func_4a0d60(gScriptParams[0].iParam, gScriptParams[1].iParam);
            StoreParameters(1);
            return 0;
        case 0x784: // player (index) data +8: 0x5bbec0 (texture, model, slot)
            CollectParameters(4);
            gPlayerInfos[gScriptParams[0].iParam].m_PlayerData.m_pPedClothesDesc->Func_5bbec0(gScriptParams[1].iParam, gScriptParams[2].iParam, gScriptParams[3].iParam);
            return 0;
        case 0x78c: { // string var = 0x4a0d20 (param) (8 chars)
            CollectParameters(1);
            char* s = (char*)Func_4a0d20(gScriptParams[0].iParam);
            int* v = GetPointerToScriptVariable(2);
            strncpy((char*)v, s, 8);
            return 0;
        }
        case 0x790: // 0x4a1fe0 (param, 0)
            CollectParameters(1);
            Func_4a1fe0(gScriptParams[0].iParam, 0);
            return 0;
        case 0x794: // 0x4a11d0
            Func_4a11d0();
            return 0;
        case 0x796: // object (handle) 0x5b6260 -> float
            CollectParameters(1);
            gScriptParams[0].fParam = ((CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam))->GetRopeHeight();
            StoreParameters(1);
            return 0;
        case 0x79d:
        case 0x79e:
        case 0x79f: // 0xc09ad8 = 1 / 2 / 0, 0x94bd45 = 0 / 0 / 1
            gChainControl = command == 0x79d ? 1 : command == 0x79e ? 2
                                                                    : 0;
            gWaterFogScript = command == 0x79f;
            return 0;
        case 0x7a3: { // task 0x6c32b0 (ped, target ped, a, b)
            CollectParameters(4);
            int ped = gScriptParams[0].iParam;
            float a = gScriptParams[2].fParam, b = gScriptParams[3].fParam;
            CPed* other = gPedPool->GetAtRef(gScriptParams[1].iParam);
            CTaskComplexSeekEntityAiming* t = new CTaskComplexSeekEntityAiming((CEntity*)other, a, b);
            GivePedScriptedTask(ped, ((void*)t), command);
            return 0;
        }
        case 0x7a5: { // task kill char on foot (ped, target, time)
            CollectParameters(3);
            int ped = gScriptParams[0].iParam;
            CPed* other = gPedPool->GetAtRef(gScriptParams[1].iParam);
            CTaskComplexKillPedOnFoot* t = new CTaskComplexKillPedOnFoot(other, gScriptParams[2].iParam, 0, 0, 0, 1);
            GivePedScriptedTask(ped, ((void*)t), command);
            return 0;
        }
        case 0x7cb: { // ped (handle) +0x474 bit 5 = !param
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                ped->m_nThirdPedFlags &= ~0x20u;
            else
                ped->m_nThirdPedFlags |= 0x20;
            return 0;
        }
        case 0x797: // object (handle) 0x5b6280 (float)
            CollectParameters(2);
            ((CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam))->SetChainLength(gScriptParams[1].fParam);
            return 0;
        case 0x798: { // object (handle): the entity 0x5b62a0 -> its handle as vehicle, ped or object (others -1)
            CollectParameters(1);
            CEntity* e = ((CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam))->GetChainHeldEntity();
            gScriptParams[0].iParam = gScriptParams[1].iParam = gScriptParams[2].iParam = -1;
            if (e) {
                switch ((char)e->m_typeStatus & 7) {
                    case 2: {
                        int i = (CVehiclePoolSlot*)e - gVehiclePool->objects;
                        gScriptParams[0].iParam = (i << 8) + (unsigned char)((gVehiclePool->flags[i].free << 7) | gVehiclePool->flags[i].id);
                        break;
                    }
                    case 3: {
                        int i = gPedPool->GetIndex((CPed*)e);
                        gScriptParams[1].iParam = (i << 8) + (unsigned char)((gPedPool->flags[i].free << 7) | gPedPool->flags[i].id);
                        break;
                    }
                    case 4: {
                        int i = (CCutsceneObject*)e - gObjectPool->objects;
                        gScriptParams[2].iParam = (i << 8) + (unsigned char)((gObjectPool->flags[i].free << 7) | gObjectPool->flags[i].id);
                        break;
                    }
                }
            }
            StoreParameters(3);
            return 0;
        }
        case 0x799: // object (handle) 0x5b62c0
            CollectParameters(1);
            ((CObject*)gObjectPool->GetAtRef(gScriptParams[0].iParam))->ReleaseChainHeldEntity();
            return 0;
        case 0x7b1: { // audio 0x513350 record (param <0, >0 or 0) -> 3 values (-1 when none)
            CollectParameters(1);
            int p = gScriptParams[0].iParam;
            tBeatInfo* c = AudioEngine.GetBeatInfo();
            if (!c->bBeatInfoPresent) {
                gScriptParams[0].iParam = gScriptParams[1].iParam = gScriptParams[2].iParam = -1;
            } else if (p != 0) {
                int k = p < 0 ? p + 10 : p + 9;
                gScriptParams[0].iParam = c->BeatWindow[k].Time;
                gScriptParams[1].iParam = c->BeatWindow[k].Type;
                gScriptParams[2].iParam = c->BeatNumber;
            } else {
                int e = c->BeatWindow[10].Time, a = c->BeatWindow[9].Time;
                if (e && c->BeatNumber && !((e < 0 ? -e : e) > (a < 0 ? -a : a))) {
                    gScriptParams[0].iParam = e;
                    gScriptParams[1].iParam = c->BeatWindow[10].Type;
                    gScriptParams[2].iParam = c->BeatNumber;
                } else {
                    gScriptParams[0].iParam = a;
                    gScriptParams[1].iParam = c->BeatWindow[9].Type;
                    gScriptParams[2].iParam = c->BeatNumber - 1;
                }
            }
            StoreParameters(3);
            return 0;
        }
        case 0x7cc: // pad (index) +0x119 = !param
            CollectParameters(2);
            CPad::GetPad(gScriptParams[0].iParam)->bDisablePlayerEnterCar = gScriptParams[1].iParam ? 0 : 1;
            return 0;
        case 0x7af: // get player group (player) -> group handle
            CollectParameters(1);
            gScriptParams[0].iParam = GetScriptHandle(((CPed*)gPlayerInfos[gScriptParams[0].iParam].m_ped)->m_playerData->m_nPlayerGroup, 8);
            StoreParameters(1);
            return 0;
        case 0x76c: { // zone (name) info byte (param 1) = param 2
            char name[8];
            ReadTextLabel(name, 8);
            CollectParameters(2);
            short i = (short)GetNavZoneIndexByName(name, 2);
            if (i >= 0)
                gZoneInfos[(unsigned short)gNavigationZoneArray[i].m_ZoneInfoIndex].GangStrength[gScriptParams[0].iParam] = (char)gScriptParams[1].iParam;
            return 0;
        }
        case 0x76f: // is 0xca7340 set
            UpdateCompareFlag(gOnscreenTimers[0].Text != 0);
            return 0;
        case 0x776: { // ipl (name) requested
            char name[0x12];
            ReadTextLabel(name, 0x12);
            RequestIplAndIgnore(FindIplSlot(name));
            return 0;
        }
        case 0x77a: { // ped (handle) acquaintance (how) with ped type (param 3)
            CollectParameters(3);
            int how = gScriptParams[1].iParam, type = gScriptParams[2].iParam;
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            (&ped->m_acquaintance)->SetAsAcquaintance(how, GetPedTypeBit(type));
            return 0;
        }
        case 0x77e: // -> current area
            gScriptParams[0].iParam = gCurrArea;
            StoreParameters(1);
            return 0;
        case 0x792: // ped (handle) intelligence reset (0x61da30 with true)
            CollectParameters(1);
            gPedPool->GetAtRef(gScriptParams[0].iParam)->m_intelligence->FlushImmediately(true);
            return 0;
        case 0x793: // 0x4a1190
            Func_4a1190();
            return 0;
        case 0x7b0: { // text label variable = the upper-cased string at 0xb12020
            char s[8];
            strncpy(s, gString, 8);
            StrUpper(s);
            strncpy((char*)GetPointerToScriptVariable(2), s, 8);
            return 0;
        }
        case 0x7b4: { // player (index) group flag 0x100 at +0x34 cleared (param 2 on) / set
            CollectParameters(2);
            unsigned* f = &((CPed*)gPlayerInfos[gScriptParams[0].iParam].m_ped)->m_playerData->m_nPlayerFlags;
            if (gScriptParams[1].iParam)
                *f &= 0xfffffeff;
            else
                *f |= 0x100;
            return 0;
        }
        case 0x7c0: // request car recording (number)
            CollectParameters(1);
            RequestCarRecording(gScriptParams[0].iParam);
            return 0;
        case 0x7a1: // 0x945740 = param (read by later task commands, e.g. 0x5cb)
            CollectParameters(1);
            g_945740 = gScriptParams[0].iParam;
            return 0;
        case 0x7c1: // has car recording (number) loaded
            CollectParameters(1);
            UpdateCompareFlag(HasCarRecordingBeenLoaded(gScriptParams[0].iParam));
            return 0;
    }
    unsigned label = kCases_4708b0[command - 1900];
    if (label == 0x470949) // commands that do nothing
        return 0;
    return -1; // the original's default label (0x471fbb): not an opcode of this dispatcher
}

// CreateSubTask is in include/tasks/TaskComplexSeekEntity.h (the original inlines it into 0x474850-0x474f90)
// 0x472170 target: ?CreateSubTask@?$CTaskComplexSeekEntity@VCEntitySeekPosCalculatorStandard@@@@QAEPAVCTask@@HPAVCPed@@@Z

template class CTaskComplexSeekEntity<CEntitySeekPosCalculatorStandard>;

// Field offsets follow the original object layout.

// 0x470250
CPatrolRoute::PointInfo::PointInfo(const PointInfo& source) {
    strcpy(name, source.name);
    strcpy(name2, source.name2);
}

// 0x46fb40
void CBrains::MarkAttractorScriptBrainWithThisNameAsNoLongerNeeded(const char* param_2) {
    short index = GetIndexOfScriptBrainWithThisName(param_2, 5);
    if (index >= 0) {
        unsigned char users = gStreamedScripts.entries[m_aScriptForBrains[index].m_StreamedScriptIndex].m_NumberOfUsers;
        if (users > 0)
            gStreamedScripts.entries[m_aScriptForBrains[index].m_StreamedScriptIndex].m_NumberOfUsers = users - 1;
    }
}

// 0x899640 target: ??__EgBrains@@YAXXZ
CBrains gBrains; // 0xb08648

// Retail leaf entries return incoming ECX without accessing storage. The owning
// types are unestablished; fastcall adapters preserve the observed x86 ABI.
// 0x46f550
void* __fastcall Func_46f550(void* self) { return self; }
