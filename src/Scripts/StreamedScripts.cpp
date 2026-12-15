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
// CStreamedScripts, CScriptModelList and the script pair / object LOD helpers at 0x475930-0x476260, with the
// head globals (defined here, extern in the RunningScriptCommands files). Boundary: unproven: one address run; the
// script-command helper functions in it (PlayAnimScriptCommand, ResetCommandState, GetSwitchTarget) may belong to another object.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
tScriptConnectLodsObject ScriptConnectLodsObjects[10]; // 0xabc170
unsigned short gModel = 65535;                         // 0x93fff8
unsigned short g_abb8e8;                               // 0xabb8e8
short g_abb8f4;                                        // 0xabb8f4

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
        ClearModelFlag4(index + 0x6676);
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
    // the original walks from 4 bytes into the array (base 0xabc174) and writes [p-4] then [p]
    int* p = (int*)ScriptConnectLodsObjects + 1;
    for (int i = 10; i; --i, p += 2) {
        p[-1] = -1;
        p[0] = -1;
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
// commands 2100-2199; written lazily: a command not written yet stops at its original case label
struct CZone* FindSmallestZone(float* pos, char skipFlagged);                                                  // 0x585d70
bool Draft_431b00(int modelIndex, CVector pos);                                                                // 0x431b00
void StartPlaybackRecordedCar(CVehicle* veh, int path, int a, int b);                                          // 0x45ef80
int FindNearestEntryExit(const float* pos, float r, int area);                                                 // 0x441ff0
CEntryExit* Func_4419a0(int a0);                                                                               // 0x4419a0
void FindObjectsByPositionInRange(CVector*, float, bool, short*, short, CEntity**, bool, bool, bool, bool, bool); // 0x57dc80
extern float gCameraHeadingWhenPlayerIsAttached;                                                                                         // 0xabbe1c
extern float gCameraHeadingStepWhenPlayerIsAttached;                                                                                         // 0xabbe18
void CreateBirds_72a1f0(CVector p, CVector target, int n, int type, bool checkLine);                           // 0x72a1f0
void Func_449450(unsigned char param_1);                                                                       // 0x449450
int Func_446930();                                                                                             // 0x446930
int SetEntityBlip(int type, int entity, int unused, int display, const char* unusedName);                      // 0x5a0b70
void ChangeBlipScale(int handle, int scale);                                                                   // 0x5a0ea0
int GetActualBlipArrayIndex(int handle);                                                                       // 0x59f940 blip index of a handle, -1 when stale
void SetCarCoordinates(CVehicle* veh, float x, float y, float z, int a5, char a6);                             // 0x4367a0
float FindGroundZFor2DCoord(float x, float y);                                                                 // 0x5829f0
