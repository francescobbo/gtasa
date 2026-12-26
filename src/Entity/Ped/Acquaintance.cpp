// Boundary: unproven: objmap low confidence (0x624f50-0x62d160 object per objmap); address run, named by dominant class
#include "PedRelations.h"
#include "tasks/TaskComplexClasses.h"
#define CEVENTESCALATOR_CTOR_INLINE // the original inlines the CEventEscalator ctor here
#define CEVENT_CTOR_OUT_OF_LINE // the original calls the CEvent ctor (0x4b3720) from these
#define CEVENT_DTOR_OUT_OF_LINE // the original calls the CEvent dtor (0x4b3770) from these
#include <new>
#include "DataGlobals.h"
#include "events/EventClasses.h"
#include <stdio.h>
#include <string.h>
#include "Ped.h"
#include "Weapon.h"
#include "Pool.h"
#include "PedGroup.h"
#include "Task.h"
#include "Event.h"
#include "Acquaintance.h"
#include "PedScriptedTaskRecord.h"
#include "EventGroup.h"
#include "PedIntelligence.h"
#include "DecisionMakers.h"
#include "TaskManager.h"
#include "PedSlots.h"
#include "CollisionTests.h"
#include "World.h"
#include "AEAudioPlatform.h"
#include "FileIO.h"
#include "PedObstacleRouting.h"
#include "PedTypes.h"
#include "WeaponProjectiles.h"
#include "PedIntelligenceProcess.h"
#include "PedScanners.h"
#include "TaskComplexUseMobilePhone.h"
// Declarations the other pieces of the old Entity/Ped/PedScriptedTaskRecordData.cpp had at file level.
CAcquaintance* gPedTypes; // 0xc98f80
// ---- CPedIntelligence (placeholder layout: raw offsets) per-frame processing
class CTask;
struct CIntelSub2_623;
__declspec(noinline) int GetPedTypeBit(int a0);                         // 0x6251d0
// ped relationships (0x14 per ped type at 0xc98f80): respect +0, like +4, neutral +8, dislike +0xc,
// hate +0x10, each a mask of ped types
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies).
float gGameAccelerationConst_Acquaintance1 = 0.0004f; // 0x945a30
// 0x89bc40 target: ??__EgGameAccelerationConstX10_Acquaintance1@@YAXXZ
float gGameAccelerationConstX10_Acquaintance1 = gGameAccelerationConst_Acquaintance1 * 10.0; // 0xc97fe8
float gGameAccelerationConst_Acquaintance2 = 0.0004f; // 0x945a44
// 0x89bc60 target: ??__EgGameAccelerationConstX10_Acquaintance2@@YAXXZ
float gGameAccelerationConstX10_Acquaintance2 = gGameAccelerationConst_Acquaintance2 * 10.0; // 0xc98570
float gGameAccelerationConst_Acquaintance3 = 0.0004f; // 0x945a58
// 0x89bc80 target: ??__EgGameAccelerationConstX10_Acquaintance3@@YAXXZ
float gGameAccelerationConstX10_Acquaintance3 = gGameAccelerationConst_Acquaintance3 * 10.0; // 0xc98578
int FindPedType(unsigned char*); // 0x6250f0

// 0x623985-0x625a00: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
// 0x6250e0
CAcquaintance::~CAcquaintance() {}

// 0x625400
bool PoliceDontCareAboutCrimesAgainstPedType(int a0) {
    return (a0 >= 7 && a0 <= 16) || a0 == 20 || a0 == 17;
}

static __forceinline unsigned ReadTypeMask_625(char* l) {
    unsigned m = 0;
    strtok(l, " ,\t");
    for (char* t = strtok(0, " ,\t"); t; t = strtok(0, " ,\t")) {
        int i = FindPedType(t);
        m |= i < 0x20 ? 1u << i : 0;
    }
    return m;
}
// DATA\PED.DAT: a ped type line, then its Hate / Dislike / Like / Respect lines

// 0x6254c0 target: ??0CAcquaintance@@QAE@XZ

// 0x625510 target: ?LoadPedRelations_625510@@YAXXZ
__declspec(noinline) void LoadPedRelations_625510() {
    int type = 0x20;
    FILE* f = FileOpen("DATA\\PED.DAT", "r");
    for (char* l = LoadLine(f); l; l = LoadLine(f)) {
        if (*l == '#' || !*l)
            continue;
        char w[32];
        sscanf(l, "%s", w);
        if (!strcmp(w, "Hate"))
            ((unsigned(*)[5])gPedTypes)[type][4] = ReadTypeMask_625(l);
        else if (!strcmp(w, "Dislike"))
            ((unsigned(*)[5])gPedTypes)[type][3] = ReadTypeMask_625(l);
        else if (!strcmp(w, "Like"))
            ((unsigned(*)[5])gPedTypes)[type][1] = ReadTypeMask_625(l);
        else if (!strcmp(w, "Respect"))
            ((unsigned(*)[5])gPedTypes)[type][0] = ReadTypeMask_625(l);
        else
            type = FindPedType(w);
    }
    FileClose(f);
}

// a ped type's acquaintances: 5 relationship masks (respect, like, -, dislike, hate)
// sets bits in m_bits[how] and clears them from the other relationships

// 0x625800
void CAcquaintance::SetAsAcquaintance(int how, unsigned bits) {
    if (bits & m_bits[how])
        return;
    m_bits[how] |= bits;
    for (int i = 0; i < 5; i++)
        if (how != i && (bits & m_bits[i]))
            m_bits[i] &= ~bits;
}

// 0x625890
void SetPedRelationship(int how, int pedType, unsigned bits) {
    gPedTypes[pedType].SetAsAcquaintance(how, bits);
}

// 32 relationship records, cleared, then PED.DAT

// 0x6258b0
void InitPedRelations() {
    gPedTypes = new CAcquaintance[0x20];
    for (int i = 0; i < 0x20; i++)
        for (int k = 0; k < 5; k++)
            gPedTypes[i].m_bits[k] = 0;
    LoadPedRelations_625510();
}


// 0x6259e0
void CPed::SetPedType(int a0) { m_pedType = a0; }


// 0x6259f0
void CPed::SetHeadingRate(float a0) { m_fHeadingChangeRate = a0; }


// 0x625970
float CWeaponInfo::GetAnimLoopStart(bool param_2) {
    return param_2 ? m_fAnimLoop2Start : m_fAnimLoopStart;
}


// 0x6259a0
float CWeaponInfo::GetAnimLoopEnd(bool param_2) {
    return param_2 ? m_fAnimLoop2End : m_fAnimLoopEnd;
}


// 0x625430
int Func_625430(const char* param_1) {
    int iVar1;

    iVar1 = FindPedType(param_1);
    if (iVar1 < 0x20) {
        return 1 << iVar1;
    }
    return 0;
}



// (delete[] ms_apPedTypes)
// 0x6254e0
void ShutdownPedType() {
    if (gPedTypes)
        delete[] gPedTypes;
}

// the vector deleting dtor of CAcquaintance: the original emits it in this TU (InitPedRelations uses new[])
// 0x625460 target: ??_ECAcquaintance@@QAEPAXI@Z
