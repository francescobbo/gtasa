#include "GameLogic.h"
#include "TheScripts.h"
#include <stddef.h>
#include "ScriptParam.h"
#include "Checkpoint.h"
#include "ColModel.h"
#include "Maths.h"
#include "Pad.h"
#include "Darkel.h"
#include "Object.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "Vehicle.h"
#include "Automobile.h"
#include "Plane.h"
#include "Physical.h"
#include "RunningScript.h"
#include "Pools.h"
#include "Clothes.h"
#include "PlayerInfo.h"
#include "TheScriptsData.h"
#include "DecisionMakers.h"
#include "StreamedScripts.h"
#include "MissionCleanup.h"
#include "AnimAssoc.h"
#include "Fx.h"
#include "Ped.h"
#include "PlayerPed.h"
#include "Vector.h"
#include "PedGroup.h"
#include "RGBA.h"
#include "Box.h"
#include "EventGroup.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "PatrolRoute.h"
#include "Vector2D.h"
#include "EntryExit.h"
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "BaseModelInfo.h"
#include "Brains.h"
#include "Camera.h"
#include "CameraFieldAccessors.h"
#include "InteriorMgr.h"
#include "events/EventClasses.h"
#include "TaskManager.h"
#include "Text.h"
#include "PedIntelligence.h"
#include <new>
#include "PathFind.h"
#include "OnscreenTimer.h"
#include "ScriptModelList.h"
#include "DataGlobalsC.h"
#include "ZoneInfo.h"
#include "ScriptConnectLodsObject.h"
#include "Task.h"
#include "World.h"
#include "events/EventGlobalGroup.h"
#include "TheZones.h"
extern int gOpenSequence; // 0x946bb8 (the sequence being built, -1 none)
// MSVC hoists the switch count out of the loop in commands 2161/2162 only
// when it can see that AddPair_475b80 leaves the count unchanged.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
tScriptConnectLodsObject ScriptConnectLodsObjects[10]; // 0xabc170
unsigned short gModel = 65535;                         // 0x93fff8
unsigned short g_abb8e8;                               // 0xabb8e8
unsigned short g_abb8f4;                              // 0xabb8f4

char gSwitchFlag;   // 0xabb8ea
int gSwitchDefault; // 0xabb8ec
int gSwitchValue;   // 0xabb8f0

// the first record (type byte +2, model +0xc, chance in percent +0xe) of the entity's type and model wins a
// percent roll and starts (0x4724f0); peds with flags 0x800000 / 0x1000000 of +0x474 (objects with 0x300000
// of +0x140) are skipped
// 0x475930
void CRunningScript::PlayAnimScriptCommand(int command) {
    char b5 = 0;
    char b1off = 1;
    CollectParameters(1);
    int ped = gScriptParams[0].iParam;
    char anim[0x18];
    ReadTextLabel(anim, 0x18);
    char block[0x10];
    ReadTextLabel(block, 0x10);
    switch (command) {
        case 0x88a:
            CollectParameters(8);
            b1off = gScriptParams[6].iParam != 0;
            b5 = gScriptParams[7].iParam != 0;
            break;
        case 0x605:
        case 0xa1a:
            CollectParameters(6);
            break;
        case 0x812:
            b1off = 0;
            CollectParameters(6);
            break;
    }
    float blend = gScriptParams[0].fParam;
    int time = gScriptParams[5].iParam;
    int lockF = gScriptParams[4].iParam;
    int flags = 0x10;
    if (gScriptParams[1].iParam || (time > 0 && !lockF))
        flags = 0x12;
    if (gScriptParams[2].iParam)
        flags |= 0x40;
    if (gScriptParams[3].iParam)
        flags |= 0x80;
    if (!lockF)
        flags |= 8;
    if (command == 0xa1a)
        flags |= 0x400;
    char seq = gOpenSequence >= 0;
    // the original writes the new-expression in both arms (two EH states, 0x475a52 and 0x475aa3)
    CTask* t = time > 0 ? new CTaskSimpleRunNamedAnim(anim, block, flags, blend, time, !b1off, seq, b5 != 0, 0)
                        : new CTaskSimpleRunNamedAnim(anim, block, flags, blend, -1, !b1off, seq, b5 != 0, 0);
    if (command == 0xa1a)
        t = new CTaskSimpleAffectSecondaryBehaviour(1, 4, t);
    GivePedScriptedTask(ped, t, command);
}

// 0x475b50
void ResetCommandState() {
    g_abb8f4 = 0;
    gSwitchValue = 0;
    gSwitchFlag = 0;
    gSwitchDefault = 0;
    g_abb8e8 = 0;
}

int gPairs_abb690[75][2]; // 0xabb690 75 rows: gap to g_abb8e8 (0xabb8e8) = 600 bytes / 8
// 0x475b80
void AddPair_475b80(int a, int b) {
    gPairs_abb690[g_abb8e8][0] = a;
    gPairs_abb690[g_abb8e8][1] = b;
    g_abb8e8++;
}

extern int gSwitchValue;   // 0xabb8f0
extern int gSwitchDefault; // 0xabb8ec
extern char gSwitchFlag;   // 0xabb8ea
// the script switch: the target of the value among the sorted (key, target) pairs (binary search), else
// the default; the switch state is reset
// 0x475bb0
void GetSwitchTarget_475bb0(int* out) {
    *out = 0;
    unsigned char hi = g_abb8e8;
    int v = gSwitchValue;
    unsigned char lo = 0;
    hi--;
    while (hi - lo > 1) {
        unsigned char mid = (unsigned char)((hi + lo) / 2);
        int key = gPairs_abb690[mid][0];
        if (v == key) {
            *out = gPairs_abb690[mid][1];
            goto done;
        }
        if (v > key)
            lo = mid;
        else
            hi = mid;
    }
    if (v == gPairs_abb690[hi][0])
        *out = gPairs_abb690[hi][1];
    else if (v == gPairs_abb690[lo][0])
        *out = gPairs_abb690[lo][1];
    else
        *out = gSwitchDefault;
done:
    g_abb8f4 = 0;
    gSwitchValue = 0;
    gSwitchFlag = 0;
    gSwitchDefault = 0;
    g_abb8e8 = 0;
}

// 0x475c80
void CScriptModelList::Init() {
    int i;
    for (i = 0; i < 75; i++) {
        entries[i].model = -1;
        entries[i].id = 0;
        entries[i].a = 0;
    }
}

// adds the entry unless already there (the last free slot)
// 0x475cb0
void CScriptModelList::Add(int model, int id, CRunningScript* a) {
    int fr;
    int i = 0;
    fr = -1;
    for (; i < 0x4b; i++) {
        Entry* e = &entries[i];
        if (e->model == model && (unsigned short)e->id == id && e->a == a)
            return;
        if (!(unsigned short)e->id)
            fr = i;
    }
    if (fr != -1) {
        Entry* e = &entries[fr];
        e->model = model;
        e->id = id;
        e->a = a;
    }
}

// clears the (last) entry of (model, id, a); true when no other entry has (model, id) with another a
// 0x475d10
bool CScriptModelList::Remove(int model, int id, CRunningScript* a) {
    int found = -1, others = 0;
    Entry* e = entries;
    int i = 0;
    for (int n = 0xf; n != 0; n--) {
        for (int j = 0; j < 5; j++, i++, e++) {
            if (e->model == model && (unsigned short)e->id == id) {
                if (e->a == a)
                    found = i;
                else
                    others++;
            }
        }
    }
    if (found != -1) {
        Entry* e = &entries[found];
        e->model = -1;
        e->id = 0;
        e->a = 0;
    }
    return others == 0;
}

// 0x475e10
bool CScriptModelList::Has(int model, int id) {
    unsigned i = 0;
    Entry* p = entries;
    do {
        if (p->model == model && (unsigned short)p->id == id)
            return true;
        i++;
        p++;
    } while (i < 0x4b);
    return false;
}

// 0x475e50
int CStreamedScripts::Init() {
    for (int i = 0; i < 82; i++) {
        entries[i].m_StreamedScriptMemory = 0;
        entries[i].m_NumberOfUsers = 0;
        entries[i].m_IndexUsedByScriptFile = -1;
        entries[i].name[0] = 0;
        entries[i].m_SizeInBytes = 0;
    }
    m_nLargestExternalSize = 0;
    m_count = 0;
    return 0;
}

// Script streaming info at 0xabf4d0: 0x52 entries of 0x20 (+8 name), +0xa40, count +0xa44.

// clears the byte +4 of each entry
// 0x475e90
void CStreamedScripts::ReInitialise() {
    int i;
    for (i = 0; i < 82; i++) {
        entries[i].m_NumberOfUsers = 0;
    }
}

// next script slot gets the name; returns its index
// 0x475eb0
int CStreamedScripts::RegisterScript(const char* name) {
    unsigned short& n = this->m_count;
    char* d = entries[n].name;
    strcpy(d, name);
    n++;
    return n - 1;
}

// the index of the script named name (case-insensitive), -1 when none
// 0x475ef0
int CStreamedScripts::FindByName(const char* name) {
    for (int i = 0; i < this->m_count; i++)
        if (!_stricmp(entries[i].name, name))
            return i;
    return -1;
}

// a tail jump to FindByName: same this and argument
// 0x475f40
int CStreamedScripts::Func_475f40(const char* name) { return FindByName(name); }

// streamed scripts (0xabf4d0): 0x20 per script (index +6, name +8, offset +0x1c), largest +0xa40,
// count +0xa44
// the streamed-script segment (third jump): each listed script's offset by name
// 0x475f50
void CStreamedScripts::ReadStreamedScriptData() {
    int j1 = ScmJumpTarget(0);
    int j2 = ScmJumpTarget(j1);
    int j3 = ScmJumpTarget(j2);
    CStreamedScriptSegment* seg = (CStreamedScriptSegment*)(gScriptSpace + 8 + j3);
    m_nLargestExternalSize = seg->largest;
    const CStreamedScriptSegmentRecord* r = seg->records;
    for (unsigned short k = 0; k < m_count; k++, r++) {
        char name[0x14];
        char* d = name;
        const char* p = r->name;
        int c = 0x14;
        do {
            *d++ = *p++;
        } while (--c);
        int i;
        for (i = 0; i < m_count; i++) {
            if (!_stricmp(entries[i].name, name))
                goto found;
        }
        i = -1;
    found:
        entries[i].m_SizeInBytes = r->size;
        entries[i].m_IndexUsedByScriptFile = (short)k;
    }
}

// 0x52 entries of 0x20 bytes with an id short at +6 (streamed scripts?); placeholder
// index of the entry with this id, -1 if none
// 0x476010
short CStreamedScripts::Find(short id) {
    for (short i = 0; i < 0x52; i++)
        if (entries[i].m_IndexUsedByScriptFile == id)
            return i;
    return -1;
}

// the streamed scripts (0xabf4d0, 0x20 each: code +0, users +4, size +0x1c)
bool FindChunk(void* stream, const char* name);      // 0x46a070
void* operator_new_852ef2(unsigned size);            // 0x852ef2
int RwStreamRead(void* stream, void* buf, int size); // 0x8211e0
CRunningScript* StartNewScript_469cb0(char* ip);     // 0x469cb0
void ClearModelFlag4(int model);                     // 0x40a130
// 0x476040
bool CStreamedScripts::LoadStreamedScript(void* stream, int index) {
    if (!FindChunk(stream, "UnKown"))
        return false;
    void* code = operator_new_852ef2(entries[index].m_SizeInBytes);
    entries[index].m_StreamedScriptMemory = (char*)code;
    RwStreamRead(stream, code, entries[index].m_SizeInBytes);
    return true;
}

// starts the loaded script (external) and counts a user; 0 when not loaded
// 0x476090
CRunningScript* CStreamedScripts::StartNewStreamedScript(int index) { // the header declares char* (Scripts/ScriptBrainsAndTaskHelpers.cpp); the value is a CRunningScript*
    CStreamedScriptInfo* e = &entries[index];
    char* code = e->m_StreamedScriptMemory;
    CRunningScript* s = 0;
    if (code) {
        s = StartNewScript_469cb0(code);
        s->external = 1;
        s->base = code;
        e->m_NumberOfUsers++;
        ClearModelFlag4(index + 26230);
    }
    return s;
}

// 0x4760e0
void CStreamedScripts::Remove(int index) {
    char*& buffer = entries[index].m_StreamedScriptMemory;
    delete[] buffer;
    buffer = 0;
}

// 0x476110
char* CStreamedScripts::GetName(unsigned short a0) { return entries[a0].name; }

// index of the streamed script whose code starts at base (0x52 = none)
// 0x476130
int CStreamedScripts::FindByBase(char* base) {
    unsigned short i = 0;
    bool found = false;
    while (!found && i < 0x52) {
        if (entries[i].m_StreamedScriptMemory == base)
            found = true;
        else
            i++;
    }
    return i;
}

// 0x476160
int Func_476160(unsigned short a0) {
    ScriptConnectLodsObjects[a0].a = -1;
    ScriptConnectLodsObjects[a0].b = -1;
    return a0 + a0 + (a0 + a0) + (a0 + a0 + (a0 + a0));
}

// 0x476180
void InitScriptPairs() {
    // Match the cursor on the second handle. Only form a record pointer inside the loop.
    uintptr_t cursor = (uintptr_t)&ScriptConnectLodsObjects[0].b;
    for (int i = 10; i; --i, cursor += sizeof(tScriptConnectLodsObject)) {
        tScriptConnectLodsObject* pair = (tScriptConnectLodsObject*)(cursor - offsetof(tScriptConnectLodsObject, b));
        pair->a = -1;
        *(int*)cursor = -1;
    }
}

// remembers the pair of objects (as handles) unless already there
// 0x4761a0
void AddObjectPair_4761a0(CObject* a, CObject* b) {
    int ha = gObjectPool->GetRef((CCutsceneObject*)a);
    int hb = gObjectPool->GetRef((CCutsceneObject*)b);
    int fr = -1;
    for (int k = 0; k < 10; k++) {
        if (ScriptConnectLodsObjects[k].a == ha && ScriptConnectLodsObjects[k].b == hb)
            return;
        if (ScriptConnectLodsObjects[k].a == -1)
            fr = k;
    }
    if (fr != -1) {
        ScriptConnectLodsObjects[fr].a = ha;
        ScriptConnectLodsObjects[fr].b = hb;
    }
}

void WorldRemove(class CEntity* e); // 0x57c480
void WorldAdd(class CEntity* e);    // 0x57c410
// object b becomes the lod (+0x30) of object a (by handles; stale handles read through NULL, sic), b
// counts it (+0x34) and is re-added to the world
// 0x476250
void SetObjectLod(int a, int b) {
    CCutsceneObject* ea = gObjectPool->GetAtRef(a);
    CCutsceneObject* eb = gObjectPool->GetAtRef(b);
    ea->m_lod = eb;
    eb->m_numLodChildren++;
    WorldRemove(eb);
    eb->MarkAsLodEntity();
    WorldAdd(eb);
}

void Func_578940(char a0); // 0x578940

extern CStreamedScripts gStreamedScripts;                           // 0xabf4d0
extern int gZonesCurrLevel;                                                // 0xc3099c
int GetNavZoneIndexByName(const char* name, int type);              // 0x586840 zone index by name
unsigned HashKeyUpper(const char* s);                               // 0x54d090
void SetShopItemBought(int id);                                           // 0x4a15a0
void RemoveLoadedShopPrices();                                                 // 0x4a0db0
void Func_53b1c0(int param_1);                                      // 0x53b1c0
void Func_45e6d0(int param_1);                                      // 0x45e6d0 (unit_458e20.cpp)
extern unsigned char gClockMonth;                                   // 0xbfd4c9
extern unsigned char gClockDay;                                     // 0xbfd4c8
int GetActualScriptThingIndex(int handle, unsigned char type);      // 0x488d00
void* GetAnimAssociation_4e0780(RwObject* clump, const char* name); // 0x4e0780 the clump's anim association of that name
bool Func_4e0670(RwObject* clump);                                  // 0x4e0670
struct CZone* FindSmallestZone(float* pos, char skipFlagged);                                                  // 0x585d70
bool ScriptGenerateOneEmergencyServicesCar(int modelIndex, CVector pos);                                                                // 0x431b00
void StartPlaybackRecordedCar(CVehicle* veh, int path, int a, int b);                                          // 0x45ef80
int FindNearestEntryExit(const float* pos, float r, int area);                                                 // 0x441ff0
CEntryExit* Func_4419a0(int a0);                                                                               // 0x4419a0
void FindObjectsByPositionInRange(CVector*, float, bool, short*, short, CEntity**, bool, bool, bool, bool, bool); // 0x57dc80
void CreateBirds_72a1f0(CVector p, CVector target, int n, int type, bool checkLine);                           // 0x72a1f0
void Func_449450(unsigned char param_1);                                                                       // 0x449450
int Func_446930();                                                                                             // 0x446930
int SetEntityBlip(int type, int entity, int unused, int display, const char* unusedName);                      // 0x5a0b70
void ChangeBlipScale(int handle, int scale);                                                                   // 0x5a0ea0
int GetActualBlipArrayIndex(int handle);                                                                       // 0x59f940 blip index of a handle, -1 when stale
void SetCarCoordinates(CVehicle* veh, float x, float y, float z, int a5, char a6);                             // 0x4367a0
float FindGroundZFor2DCoord(float x, float y);                                                                 // 0x5829f0

// The two searches consume the position during the call. A temporary keeps
// their stack slots separate from the vectors used to measure distances.
static inline CVector* VectorArg(CVector&& v) { return &v; }

// 0x4762c0
char CRunningScript::ProcessCommands2100To2199(int command) {
    char* text;
    bool result;
    char anim[24];
    CVector point;
    float x, y, z;
    char zoneName[10], brainName[10];
    char tex[16], model[16];
    CVector bone;
    CVector2D pos2;
    float f;
    switch (command) {
        case 0x834: // the active cam: DoCamBump(param 0, param 1) (floats)
            CollectParameters(2);
            gCamera.m_cams[gCamera.m_nActiveCam].DoCamBump(gScriptParams[0].fParam, gScriptParams[1].fParam);
            return 0;
        case 0x835: // -> clock day, month
            gScriptParams[0].iParam = gClockDay;
            gScriptParams[1].iParam = gClockMonth;
            StoreParameters(2);
            return 0;
        case 0x836: { // object (handle) clump anim (24-char anim) speed (+0x24) = param
            CollectParameters(1);
            CCutsceneObject* o = gObjectPool->GetAtRef(gScriptParams[0].iParam);
            ReadTextLabel(anim, 0x18);
            CAnimBlendAssociation* a = (CAnimBlendAssociation*)GetAnimAssociation_4e0780(o->m_rwObject, anim);
            CollectParameters(1);
            if (a)
                a->speed = gScriptParams[0].fParam;
            return 0;
        }
        case 0x837: { // condition: object (handle) clump (rw type 2, 0x4e0670) plays anim (anim)
            CollectParameters(1);
            CCutsceneObject* o = gObjectPool->GetAtRef(gScriptParams[0].iParam);
            ReadTextLabel(anim, 0x18);
            RwObject* c = o->m_rwObject;
            result = false;
            if (c && (char)c->type == 2 && Func_4e0670(c) && GetAnimAssociation_4e0780(o->m_rwObject, anim))
                result = true;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x838:
            return 0;
        case 0x839: { // object (handle) clump animation progress: current time / total (0 without it)
            CollectParameters(1);
            CCutsceneObject* o = gObjectPool->GetAtRef(gScriptParams[0].iParam);
            ReadTextLabel(anim, 0x18);
            CAnimBlendAssociation* a = (CAnimBlendAssociation*)GetAnimAssociation_4e0780(o->m_rwObject, anim);
            f = 0.0f;
            if (a)
                f = a->currentTime / a->hier->totalTime;
            memcpy(gScriptParams, &f, sizeof(f));
            StoreParameters(1);
            return 0;
        }
        case 0x83a: { // object (handle) clump animation set to progress (param) of its total time
            CollectParameters(1);
            CCutsceneObject* o = gObjectPool->GetAtRef(gScriptParams[0].iParam);
            ReadTextLabel(anim, 0x18);
            CAnimBlendAssociation* a = (CAnimBlendAssociation*)((char*)GetAnimAssociation_4e0780(o->m_rwObject, anim));
            CollectParameters(1);
            if (a)
                a->SetCurrentTime(a->hier->totalTime * gScriptParams[0].fParam);
            return 0;
        }
        case 0x83b:
            return 0;
        case 0x83c: // ped (handle) move speed = (x, y, z) / 50
            CollectParameters(4);
            ((CPhysical*)gPedPool->GetAtRef(gScriptParams[0].iParam))
                ->SetMoveSpeed((float)(gScriptParams[1].fParam / 50.0), (float)(gScriptParams[2].fParam / 50.0),
                               (float)(gScriptParams[3].fParam / 50.0));
            return 0;
        case 0x83d: { // ped (handle) move speed * 50 -> x, y, z
            CollectParameters(1);
            float* s = &gPedPool->GetAtRef(gScriptParams[0].iParam)->m_vecMoveSpeed.x;
            gScriptParams[0].fParam = (float)(s[0] * 50.0);
            gScriptParams[1].fParam = (float)(s[1] * 50.0);
            gScriptParams[2].fParam = (float)(s[2] * 50.0);
            StoreParameters(3);
            return 0;
        }
        case 0x83e: { // ped (handle) orientation (degrees x, y, z), re-added to the world
            CollectParameters(4);
            CPed* p = gPedPool->GetAtRef(gScriptParams[0].iParam);
            WorldRemove(p);
            float z = (float)(gScriptParams[3].fParam * PI / 180.0);
            float y = (float)(gScriptParams[2].fParam * PI / 180.0);
            float x = (float)(gScriptParams[1].fParam * PI / 180.0);
            ((CEntity*)p)->SetOrientation(x, y, z);
            WorldAdd(p);
            return 0;
        }
        case 0x83f: { // vehicle (handle) matrix word +0x28 -> param
            CollectParameters(1);
            CMatrixLink* m = gVehiclePool->GetAtRef(gScriptParams[0].iParam)->m_matrix;
            CVector up = m->at;
            memcpy(gScriptParams, &up.z, sizeof(up.z));
            StoreParameters(1);
            return 0;
        }
        case 0x840: // vehicle (handle) byte +0x2f = param 1
            CollectParameters(2);
            gVehiclePool->GetAtRef(gScriptParams[0].iParam)->m_areaCode = (unsigned char)gScriptParams[1].iParam;
            return 0;
        case 0x841: // vehicle (handle) byte +0x513 = param 1
            CollectParameters(2);
            gVehiclePool->GetAtRef(gScriptParams[0].iParam)->m_nVehicleWeaponInUse = (unsigned char)gScriptParams[1].iParam;
            return 0;
        case 0x842: // (1 ignored) -> the current level
            CollectParameters(1);
            gScriptParams[0].iParam = gZonesCurrLevel;
            StoreParameters(1);
            return 0;
        case 0x843: { // the 8-char label of the smallest zone at (x, y, z) -> text label variable
            CollectParameters(3);
            point = CVector(gScriptParams[0].fParam, gScriptParams[1].fParam, gScriptParams[2].fParam);
            CZone* z = FindSmallestZone(&point.x, 1);
            text = (char*)GetPointerToScriptVariable(2);
            strncpy(text, z->label, 8); // 0x854880 is strncpy (libcmt_hits)
            return 0;
        }
        case 0x844: // condition: text label variable is empty
            text = (char*)GetPointerToScriptVariable(2);
            result = false;
            if (strcmp(text, "") == 0)
                result = true;
            UpdateCompareFlag(result);
            return 0;
        case 0x845: // condition: local text label (kind 1) == "" (strcmp), asm 0x476869
            text = (char*)GetPointerToScriptVariable(1);
            result = false;
            if (strcmp(text, "") == 0)
                result = true;
            UpdateCompareFlag(result);
            return 0;
        case 0x846: // is text label variable empty
            text = (char*)GetPointerToScriptVariable(2);
            result = false;
            if (strcmp(text, "") == 0)
                result = true;
            UpdateCompareFlag(result);
            return 0;
        case 0x847: // same compare, asm 0x4768fc
            text = (char*)GetPointerToScriptVariable(1);
            result = false;
            if (strcmp(text, "") == 0)
                result = true;
            UpdateCompareFlag(result);
            return 0;
        case 0x848:
        case 0x849:
        case 0x84a:
        case 0x84b:
        case 0x84c:
            return 0;
        case 0x84d: // interior manager byte +0x4752 = param != 0
            CollectParameters(1);
            if (gScriptParams[0].iParam)
                g_interiorMan.ActivatePeds(1);
            else
                g_interiorMan.ActivatePeds(0);
            return 0;
        case 0x84e: { // vehicle (handle) flag +0x42d bit 2 = param 1
            CollectParameters(2);
            CVehicle* obj = gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                obj->m_vehicleLowerFlagBytes[1] |= 4;
            else
                obj->m_vehicleLowerFlagBytes[1] &= 0xfb;
            return 0;
        }
        case 0x84f:
            return 0;
        case 0x850: { // ped (param 0) task: follow the footsteps of ped (param 1)
            CollectParameters(2);
            CPed* other = gPedPool->GetAtRef(gScriptParams[1].iParam);
            GivePedScriptedTask(gScriptParams[0].iParam, new CTaskComplexFollowPedFootsteps(other), command);
            return 0;
        }
        case 0x851: { // ped (handle) takes damage (param 1), armour first when param 2; dead at 0 health (die task as a script command event)
            CollectParameters(3);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            f = (float)gScriptParams[1].iParam;
            if (gScriptParams[2].iParam) {
                if (f <= ped->m_fArmour) {
                    ped->m_fArmour = ped->m_fArmour - f;
                    f = 0.0f;
                } else {
                    f = f - ped->m_fArmour;
                    ped->m_fArmour = 0.0f;
                }
            }
            float h = ped->m_fHealth - f;
            ped->m_fHealth = h;
            if (h <= 0.0f) {
                ped->m_fHealth = 0.0f;
                CTaskComplexDie* t = new CTaskComplexDie(0, 0, 0xf, 4.0f, 0.0f, 0, 0, 0, 0);
                CEventScriptCommand ev(3, (CTask*)t, false);
                ped->GetIntelligence()->GetEventGroup()->Add((CEvent*)&ev, false);
            }
            return 0;
        }
        case 0x852: { // vehicle (handle) CAutomobile::m_autoFlags (+0x868) bit 4 = param 1; sic: no type check, on a bike or boat
                    // this writes another byte at +0x868
            CollectParameters(2);
            CAutomobile* obj = ((CAutomobile*)gVehiclePool->GetAtRef(gScriptParams[0].iParam));
            if (gScriptParams[1].iParam)
                obj->m_autoFlags |= 0x10;
            else
                obj->m_autoFlags &= 0xef;
            return 0;
        }
        case 0x853: // vehicle (handle) byte +0x3df = param 1
            CollectParameters(2);
            gVehiclePool->GetAtRef(gScriptParams[0].iParam)->m_autoPilot.m_ucHeliTargetDist2 = (unsigned char)gScriptParams[1].iParam;
            return 0;
        case 0x855: { // the global event group's response level for ped (handle, -1: any) at (x, y, z) -> param
            CollectParameters(4);
            CPed* ped = gScriptParams[0].iParam == -1 ? 0 : gPedPool->GetAtRef(gScriptParams[0].iParam);
            point = CVector(gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam);
            gScriptParams[0].fParam = GetEventGlobalGroup()->Func_4b3030(ped, &point);
            StoreParameters(1);
            return 0;
        }
        case 0x856: { // ped (handle) flag +0x46c bit 24 = !param 1
            CollectParameters(2);
            CPed* obj = gPedPool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                obj->m_nPedFlags &= 0xfeffffff;
            else
                obj->m_nPedFlags |= 0x1000000;
            return 0;
        }
        case 0x857:
            return 0;
        case 0x858: // 0xabbe1c, 0xabbe18 = param 1, param 2 in radians
            CollectParameters(3);
            CTheScripts::fCameraHeadingWhenPlayerIsAttached = (float)(gScriptParams[1].fParam * PI / 180.0);
            CTheScripts::fCameraHeadingStepWhenPlayerIsAttached = (float)(PI * gScriptParams[2].fParam / 180.0);
            return 0;
        case 0x859: { // ped (param 0) task: walk alongside ped (param 1)
            CollectParameters(2);
            CPed* other = gPedPool->GetAtRef(gScriptParams[1].iParam);
            GivePedScriptedTask(gScriptParams[0].iParam, new CTaskComplexWalkAlongsidePed(other, 10.0f), command);
            return 0;
        }
        case 0x85a: { // condition: 0x431b00(param 0, x, y, z)
            CollectParameters(4);
            point = CVector(gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam);
            result = false;
            if (ScriptGenerateOneEmergencyServicesCar(gScriptParams[0].iParam, point))
                result = true;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x85b: { // task "set kinda stay in same place" (param 1) for ped (handle; -1: added to the open sequence)
            CollectParameters(2);
            if (gScriptParams[0].iParam != -1) {
                CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
                CTaskSimpleSetKindaStayInSamePlace t(gScriptParams[1].iParam != 0);
                t.ProcessPed(ped);
            } else {
                CTaskSimpleSetKindaStayInSamePlace* t = new CTaskSimpleSetKindaStayInSamePlace(gScriptParams[1].iParam != 0);
                gSequences[gOpenSequence].AddTask(t);
            }
            return 0;
        }
        case 0x85c:
        case 0x85d:
            return 0;
        case 0x85e: // vehicle (handle): start the recorded path param 1 (0x45ef80)
            CollectParameters(2);
            StartPlaybackRecordedCar(gVehiclePool->GetAtRef(gScriptParams[0].iParam), gScriptParams[1].iParam, 0, 1);
            return 0;
        case 0x85f:
            return 0;
        case 0x860: { // ped (handle) byte +0x2f = param 1; 0 also clears +0x78c and, for the player, 0x9e22a0 + 0x578940(0)
            CollectParameters(2);
            CPed* p = gPedPool->GetAtRef(gScriptParams[0].iParam);
            p->m_areaCode = (unsigned char)gScriptParams[1].iParam;
            if (!gScriptParams[1].iParam) {
                p->m_pEnex = 0;
                if (p->IsPlayer()) {
                    gEntryExitStackPosn = 0;
                    Func_578940(0);
                }
            }
            return 0;
        }
        case 0x861: // condition: 0xabbe18 == 0
            CollectParameters(1);
            result = false;
            if (CTheScripts::fCameraHeadingStepWhenPlayerIsAttached == 0.0f)
                result = true;
            UpdateCompareFlag(result);
            return 0;
        case 0x862:
        case 0x863:
            return 0;
        case 0x864: { // the nearest entry/exit within radius of (x, y): its flag 0x100 (+0x30) and its pair's = param 3
            CollectParameters(4);
            float radius = gScriptParams[2].fParam;
            pos2.x = gScriptParams[0].fParam;
            pos2.y = gScriptParams[1].fParam;
            CEntryExit* e = Func_4419a0(FindNearestEntryExit(&pos2.x, radius, -1));
            CEntryExit* o;
            if (gScriptParams[3].iParam) {
                e->m_Flags |= 0x100;
                o = e->m_link;
                if (o)
                    o->m_Flags |= 0x100;
            } else {
                e->m_Flags &= 0xfeff;
                o = e->m_link;
                if (o)
                    o->m_Flags &= 0xfeff;
            }
            return 0;
        }
        case 0x866: { // the handle of the nearest object (type 4, flag 0x2000 at +0x140) within radius of (x, y, z), else -1
            CollectParameters(4);
            x = gScriptParams[0].fParam;
            y = gScriptParams[1].fParam;
            z = gScriptParams[2].fParam;
            float r = gScriptParams[3].fParam;
            float best = 2.0f * r;
            CEntity* found = 0;
            short count;
            CEntity* buf[16];
            FindObjectsByPositionInRange(VectorArg(CVector(x, y, z)), r, true, &count, 0x10, buf, false, false, false, true, false);
            for (unsigned i = 0; i < (unsigned)count; i++) {
                CEntity* o = buf[i];
                if (((char)o->m_typeStatus & 7) != 4 || !(((CObject*)o)->m_objectFlags & 0x2000))
                    continue;
                CVector* p = o->m_matrix ? &o->m_matrix->pos : (CVector*)&o->m_placement;
                CVector pos = *p;
                CVector d;
                d = pos - CVector(x, y, z);
                float m = d.Magnitude();
                if (m < best) {
                    best = m;
                    found = o;
                }
            }
            if (found) {
                int idx = (int)((CCutsceneObject*)found - gObjectPool->objects);
                gScriptParams[0].iParam = gObjectPool->GetFlagsByte(idx) + idx * 0x100;
            } else {
                gScriptParams[0].iParam = -1;
            }
            StoreParameters(1);
            return 0;
        }
        case 0x867: // condition: interior manager 0x5ae1f0(param 0)
            CollectParameters(1);
            result = false;
            if (g_interiorMan.IsGroupActive(gScriptParams[0].iParam))
                result = true;
            UpdateCompareFlag(result);
            return 0;
        case 0x86a:
            return 0;
        case 0x868: // no effect: consumes one global variable operand (0x469630), asm 0x47709a
        case 0x869:
        case 0x86b:
        case 0x86c:
            GetIndexOfGlobalVariable();
            return 0;
        case 0x86d:
        case 0x86e:
        case 0x86f:
        case 0x870:
            return 0;
        case 0x871:
        case 0x872: { // switch start (value, cases, has default, default label, 7 pairs) / continued (9 pairs)
            unsigned char n;
            if (command == 0x871) {
                CollectParameters(4);
                gSwitchValue = gScriptParams[0].iParam;
                g_abb8f4 = (unsigned short)(gScriptParams[1].iParam * 2);
                gSwitchFlag = gScriptParams[2].iParam != 0;
                gSwitchDefault = gScriptParams[3].iParam;
                n = 0xe;
            } else if (command == 0x872) {
                n = 0x12;
            }
            CollectParameters(n);
            if (g_abb8f4 > n) {
                for (unsigned i = 0; i < n; i += 2)
                    AddPair_475b80(gScriptParams[i].iParam, gScriptParams[i + 1].iParam);
                g_abb8f4 -= n;
            } else {
                for (unsigned i = 0; i < g_abb8f4; i += 2)
                    AddPair_475b80(gScriptParams[i].iParam, gScriptParams[i + 1].iParam);
                g_abb8f4 = 0;
            }
            if (g_abb8f4 == 0) {
                int target;
                GetSwitchTarget_475bb0(&target);
                UpdatePC(target);
            }
            return 0;
        }
        case 0x873: // 0x45e6d0 (param)
            CollectParameters(1);
            Func_45e6d0(gScriptParams[0].iParam);
            return 0;
        case 0x874: { // zone info: low nibble of its first byte = param
            ReadTextLabel(zoneName, 8);
            CollectParameters(1);
            short i = (short)GetNavZoneIndexByName(zoneName, 2);
            if (i >= 0) {
                unsigned char* z = &gZoneInfos[(unsigned short)gNavigationZoneArray[i].m_ZoneInfoIndex].PopRaces;
                *z = (*z & 0xf0) | (gScriptParams[0].iParam & 0xf);
            }
            return 0;
        }
        case 0x875: { // object (handle) flag +0x40 bit 22 = param 1
            CollectParameters(2);
            CCutsceneObject* obj = gObjectPool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                obj->m_physicalFlags |= 0x400000;
            else
                obj->m_physicalFlags &= 0xffbfffff;
            return 0;
        }
        case 0x876: // birds from (params 0..2) to (params 3..5), count param 6, type param 7 (ints as floats)
            CollectParameters(8);
            {
                point = CVector((float)gScriptParams[0].iParam, (float)gScriptParams[1].iParam, (float)gScriptParams[2].iParam);
                CreateBirds_72a1f0(point, CVector((float)gScriptParams[3].iParam, (float)gScriptParams[4].iParam, (float)gScriptParams[5].iParam),
                                   gScriptParams[6].iParam, gScriptParams[7].iParam, false);
            }
            return 0;
        case 0x877:
            return 0;
        case 0x878: // vehicle (handle) +0x4b0 = param 1 (float)
            CollectParameters(2);
            ((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->m_fDirtLevel = gScriptParams[1].fParam;
            return 0;
        case 0x879: // 0x449450(param 0 != 0)
            CollectParameters(1);
            if (gScriptParams[0].iParam)
                Func_449450(1);
            else
                Func_449450(0);
            return 0;
        case 0x87a: // condition: 0x446930() != 0
            result = false;
            if ((char)Func_446930() != 0)
                result = true;
            UpdateCompareFlag(result);
            return 0;
        case 0x87b: { // player (index) clothes: texture, model, body part; the item marked as owned
            CollectParameters(1);
            CPlayerInfo* player = &gPlayerInfos[gScriptParams[0].iParam];
            ReadTextLabel(tex, 0x10);
            ReadTextLabel(model, 0x10);
            CollectParameters(1);
            player->m_PlayerData.m_pPedClothesDesc->Func_5bbef0(tex, model, gScriptParams[0].iParam);
            SetShopItemBought(HashKeyUpper(tex));
            return 0;
        }
        case 0x87c: // 0x4a0db0
            RemoveLoadedShopPrices();
            return 0;
        case 0x87d: { // ped group (handle): intel.field_29c (group +0x2cc, the original's row +0x2c4) = ped group index of param 1 (-1: none)
            CollectParameters(2);
            unsigned g = GetActualScriptThingIndex(gScriptParams[0].iParam, 8);
            if (g <= 7) {
                int v = -1;
                if (gScriptParams[1].iParam != -1)
                    v = GetActualScriptThingIndex(gScriptParams[1].iParam, 4);
                gPedGroups[g].intel.m_iSequenceTaskID = v;
            }
            return 0;
        }
        case 0x87e: { // ped (handle) flag +0x474 bit 9 = !param 1
            CollectParameters(2);
            CPed* obj = gPedPool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                obj->m_nThirdPedFlags &= 0xfffffdff;
            else
                obj->m_nThirdPedFlags |= 0x200;
            return 0;
        }
        case 0x87f: { // ped (handle) flag +0x474 bit 14 = param 1
            CollectParameters(2);
            CPed* obj = gPedPool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                obj->m_nThirdPedFlags |= 0x4000;
            else
                obj->m_nThirdPedFlags &= 0xffffbfff;
            return 0;
        }
        case 0x880:
            return 0;
        case 0x881: // pad (param 0) +0x11b = param 1 ? 0 : 1
            CollectParameters(2);
            if (gScriptParams[1].iParam)
                CPad::GetPad(gScriptParams[0].iParam)->bDisablePlayerFireWeapon = false;
            else
                CPad::GetPad(gScriptParams[0].iParam)->bDisablePlayerFireWeapon = true;
            return 0;
        case 0x882:
            return 0;
        case 0x883: { // script fx (param 0) attached to ped (param 1) bone (param 2)
            CollectParameters(3);
            int h = gScriptParams[0].iParam;
            CPed* p = gPedPool->GetAtRef(gScriptParams[1].iParam);
            int i = GetActualScriptThingIndex(h, 1);
            if (i >= 0 && gScriptFx[i].m_pFxSystem)
                ((CFxSystem*)gScriptFx[i].m_pFxSystem)->Func_4b1a50(p, gScriptParams[2].iParam);
            return 0;
        }
        case 0x884: { // streamed script (id) registered by brainName for brain type 5
            CollectParameters(1);
            gScriptParams[0].iParam = gStreamedScripts.Find((short)gScriptParams[0].iParam);
            ReadTextLabel(brainName, 8);
            gBrains.AddNewStreamedScriptBrainForCodeUse((short)gScriptParams[0].iParam, brainName, 5);
            return 0;
        }
        case 0x885:
        case 0x886:
            return 0;
        case 0x887: { // ped (handle): short +0x778 = param 1, float +0x77c = param 2 in radians
            CollectParameters(3);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            f = gScriptParams[2].fParam;
            ped->m_attachType = (short)gScriptParams[1].iParam;
            ped->m_attachHeadingRange = (float)(f * 3.1415927410125732 / 180.0);
            return 0;
        }
        case 0x888: { // add a blip (type 2, named like the script) to param 0; its index -> param
            CollectParameters(1);
            GetActualBlipArrayIndex(PeekIntParam());
            int blip = SetEntityBlip(2, gScriptParams[0].iParam, 1, 3, name);
            ChangeBlipScale(blip, 3);
            gScriptParams[0].iParam = blip;
            StoreParameters(1);
            return 0;
        }
        case 0x889: { // ped (handle) position: its vehicle's when in one, else bone 1 (updated)
            CollectParameters(1);
            CPed* p = gPedPool->GetAtRef(gScriptParams[0].iParam);
            if ((p->m_nPedFlags & 0x100) && p->m_pVehicle) {
                CVehicle* v = p->m_pVehicle;
                bone = *(v->m_matrix ? &v->m_matrix->pos : v->m_placement.GetPos());
            }
            else
                p->GetBonePosition(&bone, 1, false);
            memcpy(gScriptParams, &bone, sizeof(bone));
            StoreParameters(3);
            return 0;
        }
        case 0x88a:
            PlayAnimScriptCommand(command);
            return 0;
        case 0x88b: { // scale vehicle air resistance from handling drag
            CollectParameters(2);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            f = gScriptParams[1].fParam;
            tHandlingData* h = veh->m_pHandling;
            if (h) {
                if (h->m_fDragMult > 0.01f)
                    veh->m_airResistance = (float)(h->m_fDragMult * 0.5 / 1000.0);
                else
                    veh->m_airResistance = h->m_fDragMult;
                veh->m_airResistance = f * veh->m_airResistance;
            }
            return 0;
        }
        case 0x88c: { // vehicle (handle) to (x, y, z) via 0x4367a0
            CollectParameters(4);
            SetCarCoordinates((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam), gScriptParams[1].fParam, gScriptParams[2].fParam,
                              gScriptParams[3].fParam, 0, 0);
            return 0;
        }
        case 0x88d: { // the nearest (buildings/objects/dummies of model param 4, within radius param 3 of (x, y, z)): flag +0x1c bit 0 = param 5
            CollectParameters(6);
            x = gScriptParams[0].fParam;
            y = gScriptParams[1].fParam;
            z = gScriptParams[2].fParam;
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(x, y);
            float r = gScriptParams[3].fParam;
            CEntity* nearest = 0;
            float best = 2.0f * r;
            int model = gScriptParams[4].iParam;
            if (model < 0)
                model = gUsedObjects[-model].nModelIndex;
            short count;
            CEntity* list[0x10];
            Func_57def0(model, VectorArg(CVector(x, y, z)), r, true, &count, 0x10, list, true, false, false, true, true);
            for (unsigned short i = 0; i < count; i++) {
                CEntity* e = list[i];
                CVector* p = e->m_matrix ? &e->m_matrix->pos : e->m_placement.GetPos();
                CVector pos = *p;
                CVector d;
                d = pos - CVector(x, y, z);
                float dist = d.Magnitude();
                if (dist < best) {
                    best = dist;
                    nearest = e;
                }
            }
            if (nearest) {
                if (gScriptParams[5].iParam)
                    nearest->m_flags |= 1;
                else
                    nearest->m_flags &= 0xfffffffe;
            }
            return 0;
        }
        case 0x88e: // 0x53b1c0(1)
            Func_53b1c0(1);
            return 0;
        case 0x88f:
            return 0;
        case 0x890: { // 0xc0fd80 .Func_450770(the next global variable's offset, param 0)
            unsigned short var = GetIndexOfGlobalVariable();
            CollectParameters(1);
            gOnscreenTimer.SetClockBeepCountdownSecs(var, gScriptParams[0].iParam);
            return 0;
        }
        case 0x891:
        case 0x892:
            return 0;
        case 0x893: { // vehicle a, b (handles): virtual +0xf4 of a (b, 1), when both exist
            CollectParameters(2);
            CVehicle* a = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            CVehicle* b = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[1].iParam);
            if (a && b)
                a->SetTowLink((CAutomobile*)b, 1); // the virtual at slot 61 (0xf4), CVehicle::SetTowLink (as in Conversations.cpp)
            return 0;
        }
        case 0x894:
        case 0x895:
        case 0x896:
            return 0;
        case 0x897: { // condition: vehicle (handle) 0x554450(object (handle))
            CollectParameters(2);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            CCutsceneObject* o = gObjectPool->GetAtRef(gScriptParams[1].iParam);
            result = false;
            if (v && v->HasCollidedWith((CEntity*)o))
                result = true;
            UpdateCompareFlag(result);
            return 0;
        }
    }
    return -1;
}
