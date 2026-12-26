// Scope arguments are 2 for global variables and 1 for locals. The dispatcher and its
// readers share a unit: MSVC keeps ECX across calls at 0x46b04a and 0x46b053.
#include "PlayerInfo.h"
#include "TextFunctions.h" // 0x6ccaa0 PrintMessageNow
#include "Common.h"
#include "Pad.h"
#include "ScriptParam.h"
#include "RunningScript.h"
#include "Matrix.h"
#include "UpsideDownCarCheck.h"
#include "StuckCarCheck.h"
#include "StaticObjects.h"
#include "PedGroupMembers.h"
#include "PedGroup.h"
#include "StreamedScripts.h"
#include "Camera.h"
#include "Vehicle.h"
#include "Automobile.h"
#include "Bike.h"
#include "Physical.h"
#include "Ped.h"
#include <math.h>
#include <string.h>
#include "tasks/TaskSimpleClasses.h"
#include "Vector.h"
#include "BaseModelInfo.h"
#include "ColModel.h"
#include "Object.h"
#include "Timer.h"
#include "TxdPool.h"
#include "MenuMgr.h"
#include "PathFind.h"
#include "DataGlobalsC.h"
#include "Pools.h"
#include "DecisionMakers.h"
#include "MissionCleanup.h"
#include "RGBA.h"
#include "Rect.h"
#include "Sprite2d.h"
#include "TheScriptsData.h"
#include "Pickups.h"
#include "Brains.h"
#include "DataGlobals.h"
#include "StreamingInfo_407.h"
#include "PedIntelligence.h"
#include "BuildingSwaps.h"
#include "PatrolRoute.h"
#include "ScrObj.h"
#include "Text.h"
#include "AudioEngine.h"
#include "EventGroup.h"
#include "FireMgr.h"
#include "AEAudioPlatform.h"
#include "Fx.h"
#include "CivilianPed.h"
#include "EmergencyPed.h"
#include "CopPed.h"
#include "events/EventClasses.h"
#include "Task.h"
#include "tasks/TaskComplexClasses.h"
#include <stdio.h>
#include <stdlib.h>
#include <new>
#include "PlayerPed.h"
#include "Wanted.h"
#include "Zone.h"
#include "PopulationCounts.h"
#include "AEAudioGameState.h"
#include "PedScriptedTaskRecord.h"
#include "ScriptModelList.h"
#include "PlacedSlotParams.h"
#include "CByteField_e.h"
#include "WaitingForBrain.h" // gWaitingEntities (0xabf020): entity, short brain index
#include "RoadBlocks.h"
#include "TheScripts.h"
#include "AnimBlendAggregate.h"
#include "CarCtrl.h"
#include "CarRoadLinks.h"
#include "Clock.h"
#include "ColStore.h"
#include "ControllerCameraDrafts.h"
#include "EntryExitManager.h"
#include "FileIO.h"
#include "Garages.h"
#include "HudDraw.h"
#include "IplStore.h"
#include "PathSteering.h"
#include "PedPopulation.h"
#include "PedTypes.h"
#include "Plane.h"
#include "PostEffects.h"
#include "SaveGame.h"
#include "ScriptBrainsAndTaskHelpers.h"
#include "ScriptEffects.h"
#include "Stats.h"
#include "Streaming.h"
#include "TheZones.h"
#include "Train.h"
#include "TxdStore.h"
#include "Weather.h"
#include "World.h"
#include "CEvent.h"
#include "Chain.h"
#include "ColourSet.h"
#include "Decision.h"
#include "GameLogic.h"
#include "GangWars.h"
#include "LoadingScreen.h"
#include "MarkerRecords.h"
#include "MenuPages.h"
#include "PedIK.h"
#include "PedIntelligenceProcess.h"
#include "PlayerPedControl.h"
#include "Restart.h"
#include "RunningScriptCommands1400.h"
#include "ScriptManager.h"
#include "ScriptSearchLightTests.h"
#include "ScriptSearchLights.h"
#include "TaskComplexSequenceSlots.h"
#include "TaskComplexUseMobilePhone.h"
#include "TaskSimpleSetCharIgnoreWeaponRangeFlag.h"
// 0x468550-0x46ad39: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.





// ---- decision makers singleton (0xc97e78, see 0x5dcab0)






// 0x46ad39-0x46f3a0: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.

#define B_(a) (*(char*)(a))

// script engine state is a large set of globals; they are addressed by original address here
// (each is an extern array starting at the given address)
extern int gMissionLocals[0x400];                              // 0xac02d0
extern int gMissionLocals[0x400];                              // 0xac02d0
extern CRunningScript* gActiveScripts;                         // 0xb02d98
extern CRunningScript* gIdleScripts;                           // 0xac02cc
typedef char CSequence_46ad_size_check[sizeof(CTaskComplexSequence) == 0x40 || sizeof(void*) != 4 ? 1 : -1];

typedef CVector CVec_46e2;
CVehicle* CreateCar(int model, CVec_46e2 pos, bool missionCleanup);                        // 0x434170
void HighlightImportantArea(intptr_t id, float x1, float y1, float x2, float y2, float z); // 0x48b370
// commands 100-199
class CBoat;

// mission cleanup (0x4b entries of type, handle): the game state a mission may have changed reset
// (fade back in, wanted / traffic / camera / hud / pad / player state), then every registered
// entity released by type, and the ped-type relationships 24..31 cleared
// ProcessCommandsNtoN+99 member functions, one per hundred opcodes (data at 0x914bb0)
typedef char (CRunningScript::*CommandFn_46e)(int command);

// commands 200-299
int gMissionLocals[0x400]; // 0xac02d0
short gCommandsExecuted; // 0xabc168
char gMissionActive; // 0xabbe2a

CommandFn_46e gCommandHandlers_914bb0[27] = {
    // 0x914bb0 27 handlers: index cmd / 100 (ProcessCommandsNtoN); peek: 27 entries, then a .rdata pointer at +0x6c
    &CRunningScript::ProcessCommands0To99,
    &CRunningScript::ProcessCommands100To199,
    &CRunningScript::ProcessCommands200To299,
    &CRunningScript::ProcessCommands300To399,
    &CRunningScript::ProcessCommands400To499,
    &CRunningScript::ProcessCommands500To599,
    &CRunningScript::ProcessCommands600To699,
    &CRunningScript::ProcessCommands700To799,
    &CRunningScript::ProcessCommands800To899,
    &CRunningScript::ProcessCommands900To999,
    &CRunningScript::ProcessCommands1000To1099,
    &CRunningScript::ProcessCommands1100To1199,
    &CRunningScript::ProcessCommands1200To1299,
    &CRunningScript::ProcessCommands1300To1399,
    &CRunningScript::ProcessCommands1400To1499,
    &CRunningScript::ProcessCommands1500To1599,
    &CRunningScript::ProcessCommands1600To1699,
    &CRunningScript::ProcessCommands1700To1799,
    &CRunningScript::ProcessCommands1800To1899,
    &CRunningScript::ProcessCommands1900To1999,
    &CRunningScript::ProcessCommands2000To2099,
    &CRunningScript::ProcessCommands2100To2199,
    &CRunningScript::ProcessCommands2200To2299,
    &CRunningScript::ProcessCommands2300To2399,
    &CRunningScript::ProcessCommands2400To2499,
    &CRunningScript::ProcessCommands2500To2599,
    &CRunningScript::ProcessCommands2600To2699,
};

static CPed* PedAt_46ad(int h) {
    return gPedPool->GetAtRef(h);
}

// Read through a cursor reference so the same helpers work on ip and on a lookahead copy.
static inline unsigned short ReadWord(char*& p) {
    unsigned short value = *(unsigned short*)p;
    p += sizeof(value);
    return value;
}

static inline char ReadByte(char*& p) {
    char value = *p;
    p++;
    return value;
}

static inline int ReadInt(char*& p) {
    int value = *(int*)p;
    p += sizeof(value);
    return value;
}

// 0x468b90
int* CRunningScript::GetLocalVariableOutOfLine(int index) { return isMission ? &gMissionLocals[index] : &locals[index]; }

// 0x468bc0
int* CRunningScript::GetLocalArrayElement(int base, int index, unsigned char size) {
    int i = (unsigned short)index;
    i *= size;
    i += base;
    return isMission ? &gMissionLocals[i] : &locals[i];
}

// 0x468bf0
void CRunningScript::ReadArrayInformation(int advanceIp, unsigned short* outOffset, int* outIndex) {
    char* p = ip;
    *outOffset = ReadWord(p);
    unsigned short idxVar = ReadWord(p);
    unsigned short flags = ReadWord(p);
    int value;
    if (flags & 0x8000)
        value = *(int*)(gScriptSpace + idxVar);
    else
        value = *GetLocalVariable(idxVar);
    *outIndex = value;
    if (advanceIp)
        ip = p;
}

// a text label parameter (8 / 16 byte, literal, variable or array element, or a counted string)
// into out (size bytes at most 16)
// 0x468c50
void CRunningScript::ReadTextLabel(char* out, unsigned char size) {
    char t = ReadByte(ip);
    switch (t) {
        case 9: { // 8-byte literal
            int n = 8;
            do {
                *out++ = ReadByte(ip);
            } while (--n);
            return;
        }
        case 0xa: { // global 8-byte
            unsigned short o = ReadWord(ip);
            strncpy(out, gScriptSpace + o, 8);
            return;
        }
        case 0xb: { // local 8-byte (the original calls 0x468b90)
            unsigned short i = ReadWord(ip);
            strncpy(out, (char*)GetLocalVariableOutOfLine(i), 8);
            return;
        }
        case 0xc:
        case 0x12: { // global arrays (8 / 16 byte); the index variable is read inline here, as the original does
            unsigned short offset;
            int idx;
            ReadArrayInformation(1, &offset, &idx);
            if (t == 0xc)
                strncpy(out, gScriptSpace + idx * 8 + offset, 8);
            else if (size < 0x10)
                strncpy(out, gScriptSpace + idx * 0x10 + offset, size);
            else
                strncpy(out, gScriptSpace + idx * 0x10 + offset, 0x10);
            return;
        }
        case 0xd:
        case 0x13: { // local arrays
            unsigned short offset;
            int idx;
            ReadArrayInformation(1, &offset, &idx);
            if (t == 0xd)
                strncpy(out, (char*)GetLocalArrayElement(offset, idx, 2), 8);
            else {
                char* src = (char*)GetLocalArrayElement(offset, idx, 4);
                if (size < 0x10)
                    strncpy(out, src, size);
                else
                    strncpy(out, src, 0x10);
            }
            return;
        }
        case 0xe: { // counted string
            short len = ReadByte(ip);
            unsigned char k;
            for (k = 0; k < len; k++)
                out[k] = ReadByte(ip);
            unsigned char length = (unsigned char)len;
            for (; length < size; length++)
                out[length] = 0;
            return;
        }
        case 0xf: // 16-byte literal
            if (size < 0x10) {
                unsigned char k;
                for (k = 0; k < size; k++)
                    out[k] = ReadByte(ip);
                for (; k < 16; k++)
                    ip++;
            } else {
                int n = 16;
                do {
                    *out++ = ReadByte(ip);
                } while (--n);
            }
            return;
        case 0x10: { // global 16-byte (the original has both strncpy lengths as separate calls)
            unsigned short o = ReadWord(ip);
            if (size < 0x10)
                strncpy(out, gScriptSpace + o, size);
            else
                strncpy(out, gScriptSpace + o, 0x10);
            return;
        }
        case 0x11: { // local 16-byte (the original calls 0x468b90)
            unsigned short i = ReadWord(ip);
            char* src = (char*)GetLocalVariableOutOfLine(i);
            if (size < 0x10)
                strncpy(out, src, size);
            else
                strncpy(out, src, 0x10);
            return;
        }
    }
}

// Both parameter loops contain the whole switch in the original. Unknown tags leave the slot intact.
static __forceinline void ReadScriptValue(CRunningScript* script, char t, int* out) {
    switch (t) {
        case 1:
        case 6:
            *out = ReadInt(script->ip);
            break;
        case 2: {
            unsigned short a = ReadWord(script->ip);
            *out = *(int*)(gScriptSpace + a);
            break;
        }
        case 3: {
            unsigned short a = ReadWord(script->ip);
            *out = *script->GetLocalVariable(a);
            break;
        }
        case 4:
            *out = ReadByte(script->ip);
            break;
        case 5: {
            unsigned short a = ReadWord(script->ip);
            *out = (short)a;
            break;
        }
        case 7: {
            unsigned short a;
            int idx;
            script->ReadArrayInformation(1, &a, &idx);
            *out = *(int*)(gScriptSpace + idx * 4 + a);
            break;
        }
        case 8: {
            unsigned short a;
            int idx;
            script->ReadArrayInformation(1, &a, &idx);
            *out = *script->GetLocalArrayElement(a, idx, 1);
            break;
        }
    }
}

// the next count parameters into gScriptParams
// 0x468fa0
void CRunningScript::CollectParameters(short count) {
    int* out = &gScriptParams[0].iParam;
    while (count) {
        count--;
        char t = ReadByte(ip);
        ReadScriptValue(this, t, out);
        out++;
    }
}

// the next parameter's integer value without moving the instruction pointer (-1 for other types)
// 0x469150
int CRunningScript::PeekIntParam() {
    int v = -1;
    char* p = ip;
    char type = ReadByte(ip);
    switch (type) {
        case 1:
        case 6:
            v = ReadInt(ip);
            break;
        case 2: {
            unsigned short a = ReadWord(ip);
            v = *(int*)(gScriptSpace + a);
            break;
        }
        case 3: {
            unsigned short a = ReadWord(ip);
            v = *GetLocalVariable(a);
            break;
        }
        case 4:
            v = ReadByte(ip);
            break;
        case 5: {
            unsigned short a = ReadWord(ip);
            v = (short)a;
            break;
        }
        case 7: {
            unsigned short a;
            int idx;
            ReadArrayInformation(0, &a, &idx);
            v = *(int*)(gScriptSpace + idx * 4 + a);
            break;
        }
        case 8: {
            unsigned short a;
            int idx;
            ReadArrayInformation(0, &a, &idx);
            v = *GetLocalArrayElement(a, idx, 1);
            break;
        }
    }
    ip = p;
    return v;
}

// gScriptParams out to the next count variable parameters
// 0x4692e0
void CRunningScript::StoreParameters(short count) {
    for (short k = 0; k < count; k++) {
        char t = ReadByte(ip);
        switch (t) {
            case 2: {
                unsigned short o = ReadWord(ip);
                *(int*)(gScriptSpace + o) = gScriptParams[k].iParam;
                break;
            }
            case 3: {
                unsigned short i = ReadWord(ip);
                *GetLocalVariable(i) = gScriptParams[k].iParam;
                break;
            }
            case 7: {
                unsigned short offset;
                int idx;
                ReadArrayInformation(1, &offset, &idx);
                *(int*)(gScriptSpace + idx * 4 + offset) = gScriptParams[k].iParam;
                break;
            }
            case 8: {
                unsigned short offset;
                int idx;
                ReadArrayInformation(1, &offset, &idx);
                *GetLocalArrayElement(offset, idx, 1) = gScriptParams[k].iParam;
                break;
            }
        }
    }
}

// the parameters of start_new_script (until the end marker) into the new script's locals
// 0x469450
void CRunningScript::ReadParametersForNewScript(CRunningScript* s) {
    int* out = s->locals;
    for (char t = ReadByte(ip); t; t = ReadByte(ip)) {
        ReadScriptValue(this, t, out);
        out++;
    }
}

// Both lists are traversed without any observable work in this build.
// 0x469600
void WalkScriptLists_469600() {
    for (CRunningScript* s = gActiveScripts; s; s = s->next) {}
    for (CRunningScript* s = gIdleScripts; s; s = s->next) {}
}

// the script-space offset of a global variable operand (type 2) or global array element (type 7,
// index from a global or local variable); other types are not expected (the original returns garbage)
// 0x469630
unsigned short CRunningScript::GetIndexOfGlobalVariable() {
    unsigned short r; // uninitialised: other types return the stale stack slot
    char t = ReadByte(ip);
    switch (t) {
        case 2:
            r = ReadWord(ip);
            break;
        case 7: {
            unsigned short offset;
            int idx;
            ReadArrayInformation(1, &offset, &idx);
            r = (unsigned short)(offset + idx * 4);
            break;
        }
    }
    return r;
}

// the variable a parameter names (global, local, or array element; types 10+ / 16+ are the string
// variants with 8 / 16 byte elements)
// 0x4696d0
int* CRunningScript::GetPointerToScriptVariable(int) {
    char t = ReadByte(ip);
    switch (t) {
        case 2:
        case 0xa:
        case 0x10: {
            unsigned short o = ReadWord(ip);
            return (int*)(gScriptSpace + o);
        }
        case 3:
        case 0xb:
        case 0x11: {
            unsigned short i = ReadWord(ip);
            return GetLocalVariable(i);
        }
        case 7:
        case 0xc:
        case 0x12: {
            unsigned short offset;
            int idx;
            ReadArrayInformation(1, &offset, &idx);
            if (t == 0x12)
                return (int*)(gScriptSpace + idx * 16 + offset);
            if (t == 0xc)
                return (int*)(gScriptSpace + idx * 8 + offset);
            return (int*)(gScriptSpace + idx * 4 + offset);
        }
        case 8:
        case 0xd:
        case 0x13: {
            unsigned short offset;
            int idx;
            ReadArrayInformation(1, &offset, &idx);
            // A shared result keeps the base offset in esi across the three calls.
            int* result;
            if (t == 0x13)
                result = GetLocalArrayElement(offset, idx, 4);
            else if (t == 0xd)
                result = GetLocalArrayElement(offset, idx, 2);
            else
                result = GetLocalArrayElement(offset, idx, 1);
            return result;
        }
    }
    return 0;
}

// 0x469c60
void CRunningScript::RemoveFromList(CRunningScript** head) {
    if (prev)
        prev->next = next;
    else
        *head = next;
    if (next)
        next->prev = prev;
}
// 0x469c90
void CRunningScript::AddToList(CRunningScript** head) {
    next = *head;
    prev = 0;
    if (*head)
        (*head)->prev = this;
    *head = this;
}

// 0x469e00
bool CRunningScript::Func_469e00(CPed* p0) {
    if (p0->m_pedState != 55 && p0->m_pedState != 54 && p0->m_pedState != 56) {
        return false;
    }
    return true;
}

// a jump: negative targets are relative to a streamed script's base
// 0x469e30
void CRunningScript::UpdatePC(int target) {
    if (target < 0)
        ip = base - target;
    else
        ip = gScriptSpace + target;
}
// ped (or the vehicle it is in) placed at pos (z <= -100: on the ground); b: the ped's base offset added;
// a: a group led by the ped is moved along
// 0x469e60
void CRunningScript::SetCharCoordinates(CPed* ped, float x, float y, float z, bool a, bool b) {
    CVehicle* veh = (ped->m_nPedFlags & 0x100) ? ped->m_pVehicle : 0;
    if (z <= -100.0)
        z = FindGroundZFor2DCoord(x, y);
    // Limit the address-taken vector to this scope so MSVC can move the virtual call loads.
    {
        CVector dest;
        if (veh) {
            z += ((CEntity*)veh)->GetDistanceFromCentreOfMassToBase();
            // Preserve the otherwise unused read of +0x590 before the virtual call.
            const volatile int& type = veh->m_nVehicleType;
            (void)type;
            dest.Set(x, y, z);
            veh->Teleport(dest, 0);
            dest.Set(x, y, z);
            ClearSpaceForMissionEntity(&dest, veh);
            return;
        }
        if (b)
            z += ((CEntity*)ped)->GetDistanceFromCentreOfMassToBase();
        dest.Set(x, y, z);
        ClearSpaceForMissionEntity(&dest, ped);
        CPedGroup* g = FindPedGroupOf(ped);
        if (g && (char)g->membership.IsLeader(ped) && a) {
            dest.Set(x, y, z);
            g->Teleport_613630(&dest);
            return;
        }
        dest.Set(x, y, z);
        ped->Teleport(dest, 0);
    }
}

// a ped type 6 (cop) model 280..287 turned into its cop kind (0, 2, 4, 5, 7)
// 0x469fd0
void CRunningScript::GetCorrectPedModelIndexForEmergencyServiceType(int pedType, int* model) {
    switch (*model) {
        case 280:
        case 281:
        case 282:
        case 284:
            if (pedType == 6)
                *model = 0;
            break;
        case 285:
            if (pedType == 6)
                *model = 2;
            break;
        case 286:
            if (pedType == 6)
                *model = 4;
            break;
        case 287:
            if (pedType == 6)
                *model = 5;
            break;
        case 283:
            if (pedType == 6)
                *model = 7;
            break;
    }
}
// stops the script: streamed-script use count, then its brain entity (ped brains: flag 0x800000 at
// +0x474 cleared, type 5 gets a finish-brain task; object brains: 0x200000 -> 0x100000 at +0x140)
// This unit inlines the ctor (0x468550 is its out-of-line copy, in another unit): it saw an inline definition.
inline CTaskSimpleFinishBrain::CTaskSimpleFinishBrain() {}

// 0x46abf0
void CRunningScript::Shutdown() {
    active = 0;
    if (external) {
        int index = gStreamedScripts.FindByBase(base);
        // Keep the load and store separate to match the byte decrement.
        char users = gStreamedScripts.entries[index].m_NumberOfUsers;
        gStreamedScripts.entries[index].m_NumberOfUsers = users - 1;
    }
    switch ((char)brainType) {
        case 0:
        case 2:
        case 3:
        case 5: {
            CPed* p = gPedPool->GetAtRef(*GetLocalVariable(0));
            if (!p)
                break;
            p->m_nThirdPedFlags &= 0xff7fffff;
            if (brainType == 5) {
                SetScriptedBrainTask(p, new CTaskSimpleFinishBrain());
            }
            break;
        }
        case 1:
        case 4: {
            CObject* o = gObjectPool->GetAtRef(*GetLocalVariable(0));
            if (o)
                o->m_objectFlags = (o->m_objectFlags & 0xffdfffff) | 0x100000;
            break;
        }
    }
}

// 0x46ad60
void CRunningScript::GivePedScriptedTask(int pedHandle, void* task, int command) {
    if (pedHandle != -1) {
        CPed* ped = PedAt_46ad(pedHandle);
        CPedGroup* group = FindPedGroupOf(ped);
        CPed* brainPed = 0;
        unsigned char bt = brainType;
        if (bt == 5 || bt == 2 || !bt || bt == 3)
            brainPed = gPedPool->GetAtRef(*GetLocalVariable(0));
        if ((ped->m_nThirdPedFlags & 0x800000) && brainPed != ped) {
            if (task)
                delete (CTask*)task;
            return;
        }
        if (brainPed && bt == 5) {
            if (SetScriptedBrainTask(ped, task)) {
                int slot = GetScriptedTaskSlot();
                ms_scriptedTasks[slot].SetAsAttractorScriptTask((CEntity*)ped, command, (CTask*)task);
            }
            return;
        }
        if (group && !ped->IsPlayer()) {
            group->intel.SetScriptCommandTask(ped, (CTask*)task);
            CTask* t = group->intel.GetTaskScriptCommand(ped);
            {
                int slot = GetScriptedTaskSlot();
                ms_scriptedTasks[slot].SetAsGroupTask((CEntity*)ped, command, t);
            }
            if (task)
                delete (CTask*)task;
            return;
        }
        CEventScriptCommand ev(3, (CTask*)task, false);
        CPedIntelligence* evGroup = ped->m_intelligence;
        CEvent* e = evGroup->GetEventGroup()->Add((CEvent*)(&ev), 0);
        if (e) {
            int slot = GetScriptedTaskSlot();
            ms_scriptedTasks[slot].SetEvent((CEntity*)ped, command, e);
        }
    } else {
        gSequences[gOpenSequence].AddTask((CTask*)task);
    }
}

// a script parameter read or written as a float (the parameters are untyped 4-byte values)
static inline float& ScriptParamF(int i) { return gScriptParams[i].fParam; }
static __forceinline bool PedInVehicle_46e2(CPed* ped) { return (ped->m_nPedFlags & 0x100) && ped->m_pVehicle; }
static __forceinline int PedHandle_46e2(CPed* ped) {
    int i = gPedPool->GetIndex(ped);
    return (i << 8) + gPedPool->GetFlagsByte(i);
}

// 0x46af70
char CRunningScript::ProcessCommands0To99(int command) {
    int *global, *global2;
    int *local, *local2;
    bool result;
    switch (command) {
        case 0x00: // nop
            return 0;
        case 0x01: // wait
            CollectParameters(1);
            wakeTime = gScriptParams[0].iParam + gTimeMs;
            return 1;
        case 0x02: // goto
            CollectParameters(1);
            UpdatePC(gScriptParams[0].iParam);
            return 0;
        case 0x03: // shake cam (ms * 0.001)
            CollectParameters(1);
            CamShakeNoPos(&gCamera, gScriptParams[0].iParam * 0.001f);
            return 0;
        case 0x04:
            global = GetPointerToScriptVariable(2);
            CollectParameters(1);
            *global = gScriptParams[0].iParam;
            return 0;
        case 0x05:
            global = GetPointerToScriptVariable(2);
            CollectParameters(1);
            *(float*)global = gScriptParams[0].fParam;
            return 0;
        case 0x06:
            local = GetPointerToScriptVariable(1);
            CollectParameters(1);
            *local = gScriptParams[0].iParam;
            return 0;
        case 0x07:
            local = GetPointerToScriptVariable(1);
            CollectParameters(1);
            *(float*)local = gScriptParams[0].fParam;
            return 0;
        case 0x08:
            global = GetPointerToScriptVariable(2);
            CollectParameters(1);
            *global += gScriptParams[0].iParam;
            return 0;
        case 0x09:
            global = GetPointerToScriptVariable(2);
            CollectParameters(1);
            *(float*)global += gScriptParams[0].fParam;
            return 0;
        case 0x0a:
            local = GetPointerToScriptVariable(1);
            CollectParameters(1);
            *local += gScriptParams[0].iParam;
            return 0;
        case 0x0b:
            local = GetPointerToScriptVariable(1);
            CollectParameters(1);
            *(float*)local += gScriptParams[0].fParam;
            return 0;
        case 0x0c:
            global = GetPointerToScriptVariable(2);
            CollectParameters(1);
            *global -= gScriptParams[0].iParam;
            return 0;
        case 0x0d:
            global = GetPointerToScriptVariable(2);
            CollectParameters(1);
            *(float*)global -= gScriptParams[0].fParam;
            return 0;
        case 0x0e:
            local = GetPointerToScriptVariable(1);
            CollectParameters(1);
            *local -= gScriptParams[0].iParam;
            return 0;
        case 0x0f:
            local = GetPointerToScriptVariable(1);
            CollectParameters(1);
            *(float*)local -= gScriptParams[0].fParam;
            return 0;
        case 0x10:
            global = GetPointerToScriptVariable(2);
            CollectParameters(1);
            *global *= gScriptParams[0].iParam;
            return 0;
        case 0x11:
            global = GetPointerToScriptVariable(2);
            CollectParameters(1);
            *(float*)global *= gScriptParams[0].fParam;
            return 0;
        case 0x12:
            local = GetPointerToScriptVariable(1);
            CollectParameters(1);
            *local *= gScriptParams[0].iParam;
            return 0;
        case 0x13:
            local = GetPointerToScriptVariable(1);
            CollectParameters(1);
            *(float*)local *= gScriptParams[0].fParam;
            return 0;
        case 0x14:
            global = GetPointerToScriptVariable(2);
            CollectParameters(1);
            *global /= gScriptParams[0].iParam;
            return 0;
        case 0x15:
            global = GetPointerToScriptVariable(2);
            CollectParameters(1);
            *(float*)global /= gScriptParams[0].fParam;
            return 0;
        case 0x16:
            local = GetPointerToScriptVariable(1);
            CollectParameters(1);
            *local /= gScriptParams[0].iParam;
            return 0;
        case 0x17:
            local = GetPointerToScriptVariable(1);
            CollectParameters(1);
            *(float*)local /= gScriptParams[0].fParam;
            return 0;
        case 0x18:
            global = GetPointerToScriptVariable(2);
            CollectParameters(1);
            UpdateCompareFlag(*global > gScriptParams[0].iParam);
            return 0;
        case 0x19:
            local = GetPointerToScriptVariable(1);
            CollectParameters(1);
            UpdateCompareFlag(*local > gScriptParams[0].iParam);
            return 0;
        case 0x1a:
            CollectParameters(1);
            global = GetPointerToScriptVariable(2);
            UpdateCompareFlag(gScriptParams[0].iParam > *global);
            return 0;
        case 0x1b:
            CollectParameters(1);
            local = GetPointerToScriptVariable(1);
            UpdateCompareFlag(gScriptParams[0].iParam > *local);
            return 0;
        case 0x1c:
            global = GetPointerToScriptVariable(2);
            global2 = GetPointerToScriptVariable(2);
            UpdateCompareFlag(*global > *global2);
            return 0;
        case 0x1d:
            local = GetPointerToScriptVariable(1);
            local2 = GetPointerToScriptVariable(1);
            UpdateCompareFlag(*local > *local2);
            return 0;
        case 0x1e:
            global = GetPointerToScriptVariable(2);
            local = GetPointerToScriptVariable(1);
            UpdateCompareFlag(*global > *local);
            return 0;
        case 0x1f:
            local = GetPointerToScriptVariable(1);
            global = GetPointerToScriptVariable(2);
            UpdateCompareFlag(*local > *global);
            return 0;
        case 0x20:
            global = GetPointerToScriptVariable(2);
            CollectParameters(1);
            result = *(float*)global > gScriptParams[0].fParam;
            UpdateCompareFlag(result);
            return 0;
        case 0x21:
            local = GetPointerToScriptVariable(1);
            CollectParameters(1);
            result = *(float*)local > gScriptParams[0].fParam;
            UpdateCompareFlag(result);
            return 0;
        case 0x22:
            CollectParameters(1);
            global = GetPointerToScriptVariable(2);
            result = gScriptParams[0].fParam > *(float*)global;
            UpdateCompareFlag(result);
            return 0;
        case 0x23:
            CollectParameters(1);
            local = GetPointerToScriptVariable(1);
            result = gScriptParams[0].fParam > *(float*)local;
            UpdateCompareFlag(result);
            return 0;
        case 0x24:
            global = GetPointerToScriptVariable(2);
            global2 = GetPointerToScriptVariable(2);
            result = *(float*)global > *(float*)global2;
            UpdateCompareFlag(result);
            return 0;
        case 0x25:
            local = GetPointerToScriptVariable(1);
            local2 = GetPointerToScriptVariable(1);
            result = *(float*)local > *(float*)local2;
            UpdateCompareFlag(result);
            return 0;
        case 0x26:
            global = GetPointerToScriptVariable(2);
            local = GetPointerToScriptVariable(1);
            result = *(float*)global > *(float*)local;
            UpdateCompareFlag(result);
            return 0;
        case 0x27:
            local = GetPointerToScriptVariable(1);
            global = GetPointerToScriptVariable(2);
            result = *(float*)local > *(float*)global;
            UpdateCompareFlag(result);
            return 0;
        case 0x28:
            global = GetPointerToScriptVariable(2);
            CollectParameters(1);
            UpdateCompareFlag(*global >= gScriptParams[0].iParam);
            return 0;
        case 0x29:
            local = GetPointerToScriptVariable(1);
            CollectParameters(1);
            UpdateCompareFlag(*local >= gScriptParams[0].iParam);
            return 0;
        case 0x2a:
            CollectParameters(1);
            global = GetPointerToScriptVariable(2);
            UpdateCompareFlag(gScriptParams[0].iParam >= *global);
            return 0;
        case 0x2b:
            CollectParameters(1);
            local = GetPointerToScriptVariable(1);
            UpdateCompareFlag(gScriptParams[0].iParam >= *local);
            return 0;
        case 0x2c:
            global = GetPointerToScriptVariable(2);
            global2 = GetPointerToScriptVariable(2);
            UpdateCompareFlag(*global >= *global2);
            return 0;
        case 0x2d:
            local = GetPointerToScriptVariable(1);
            local2 = GetPointerToScriptVariable(1);
            UpdateCompareFlag(*local >= *local2);
            return 0;
        case 0x2e:
            global = GetPointerToScriptVariable(2);
            local = GetPointerToScriptVariable(1);
            UpdateCompareFlag(*global >= *local);
            return 0;
        case 0x2f:
            local = GetPointerToScriptVariable(1);
            global = GetPointerToScriptVariable(2);
            UpdateCompareFlag(*local >= *global);
            return 0;
        case 0x30:
            global = GetPointerToScriptVariable(2);
            CollectParameters(1);
            result = *(float*)global >= gScriptParams[0].fParam;
            UpdateCompareFlag(result);
            return 0;
        case 0x31:
            local = GetPointerToScriptVariable(1);
            CollectParameters(1);
            result = *(float*)local >= gScriptParams[0].fParam;
            UpdateCompareFlag(result);
            return 0;
        case 0x32:
            CollectParameters(1);
            global = GetPointerToScriptVariable(2);
            result = gScriptParams[0].fParam >= *(float*)global;
            UpdateCompareFlag(result);
            return 0;
        case 0x33:
            CollectParameters(1);
            local = GetPointerToScriptVariable(1);
            result = gScriptParams[0].fParam >= *(float*)local;
            UpdateCompareFlag(result);
            return 0;
        case 0x34:
            global = GetPointerToScriptVariable(2);
            global2 = GetPointerToScriptVariable(2);
            result = *(float*)global >= *(float*)global2;
            UpdateCompareFlag(result);
            return 0;
        case 0x35:
            local = GetPointerToScriptVariable(1);
            local2 = GetPointerToScriptVariable(1);
            result = *(float*)local >= *(float*)local2;
            UpdateCompareFlag(result);
            return 0;
        case 0x36:
            global = GetPointerToScriptVariable(2);
            local = GetPointerToScriptVariable(1);
            result = *(float*)global >= *(float*)local;
            UpdateCompareFlag(result);
            return 0;
        case 0x37:
            local = GetPointerToScriptVariable(1);
            global = GetPointerToScriptVariable(2);
            result = *(float*)local >= *(float*)global;
            UpdateCompareFlag(result);
            return 0;
        case 0x38:
            global = GetPointerToScriptVariable(2);
            CollectParameters(1);
            UpdateCompareFlag(*global == gScriptParams[0].iParam);
            return 0;
        case 0x39:
            local = GetPointerToScriptVariable(1);
            CollectParameters(1);
            UpdateCompareFlag(*local == gScriptParams[0].iParam);
            return 0;
        case 0x3a:
            global = GetPointerToScriptVariable(2);
            global2 = GetPointerToScriptVariable(2);
            UpdateCompareFlag(*global == *global2);
            return 0;
        case 0x3b:
            local = GetPointerToScriptVariable(1);
            local2 = GetPointerToScriptVariable(1);
            UpdateCompareFlag(*local == *local2);
            return 0;
        case 0x3c:
            global = GetPointerToScriptVariable(2);
            local = GetPointerToScriptVariable(1);
            UpdateCompareFlag(*global == *local);
            return 0;
        case 0x42:
            global = GetPointerToScriptVariable(2);
            CollectParameters(1);
            result = *(float*)global == gScriptParams[0].fParam;
            UpdateCompareFlag(result);
            return 0;
        case 0x43:
            local = GetPointerToScriptVariable(1);
            CollectParameters(1);
            result = *(float*)local == gScriptParams[0].fParam;
            UpdateCompareFlag(result);
            return 0;
        case 0x44:
            global = GetPointerToScriptVariable(2);
            global2 = GetPointerToScriptVariable(2);
            result = *(float*)global == *(float*)global2;
            UpdateCompareFlag(result);
            return 0;
        case 0x45:
            local = GetPointerToScriptVariable(1);
            local2 = GetPointerToScriptVariable(1);
            result = *(float*)local == *(float*)local2;
            UpdateCompareFlag(result);
            return 0;
        case 0x46:
            global = GetPointerToScriptVariable(2);
            local = GetPointerToScriptVariable(1);
            result = *(float*)global == *(float*)local;
            UpdateCompareFlag(result);
            return 0;
        case 0x4d: // goto if false
            CollectParameters(1);
            if (!condResult)
                UpdatePC(gScriptParams[0].iParam);
            return 0;
        case 0x4e: // terminate this script
            if (isMission)
                gMissionActive = 0;
            RemoveFromList(&gActiveScripts);
            AddToList(&gIdleScripts);
            Shutdown();
            return 1;
        case 0x4f: { // start new script
            CollectParameters(1);
            // sic: a negative offset reloads the argument slot at 0x46b7bc.
            const volatile int& fallback = command;
            int start = gScriptParams[0].iParam >= 0 ? gScriptParams[0].iParam : fallback;
            CRunningScript* s = StartNewScript_469cb0(gScriptSpace + start);
            ReadParametersForNewScript(s);
            return 0;
        }
        case 0x50: // gosub
            CollectParameters(1);
            stack[sp++] = ip;
            UpdatePC(gScriptParams[0].iParam);
            return 0;
        case 0x51: // return
            sp--;
            ip = stack[sp];
            return 0;
        case 0x52: // (debug, ignored)
            CollectParameters(6);
            return 0;
        case 0x53: { // create player (index, x, y, z) -> handle
            CollectParameters(4);
            int idx = gScriptParams[0].iParam;
            if (gStreamingInfo[0].loadState != 1) {
                RequestSpecialModel(0, "player", 0x1a);
                LoadAllRequestedModels(true);
            }
            SetupPlayerPed(idx);
            gPlayerInfos[idx].m_ped->SetCharCreatedBy(2);
            DeactivatePlayerPed(idx);
            float x = ScriptParamF(1), y = ScriptParamF(2), z = ScriptParamF(3);
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(x, y);
            z += gPlayerInfos[idx].m_ped->GetDistanceFromCentreOfMassToBase();
            gPlayerInfos[idx].m_ped->SetPosn(x, y, z);
            CVector pos(x, y, z);
            ClearSpaceForMissionEntity(&pos, gPlayerInfos[idx].m_ped);
            ReactivatePlayerPed(idx);
            gScriptParams[0].iParam = idx;
            StoreParameters(1);
            CTask* t = new CTaskSimplePlayerOnFoot;
            gPlayerInfos[idx].m_ped->m_intelligence->GetTaskManager()->SetTask(t, 4, 0);
            return 0;
        }
        case 0x58:
            global = GetPointerToScriptVariable(2);
            global2 = GetPointerToScriptVariable(2);
            *global += *global2;
            return 0;
        case 0x59:
            global = GetPointerToScriptVariable(2);
            global2 = GetPointerToScriptVariable(2);
            *(float*)global += *(float*)global2;
            return 0;
        case 0x5a:
            local = GetPointerToScriptVariable(1);
            local2 = GetPointerToScriptVariable(1);
            *local += *local2;
            return 0;
        case 0x5b:
            // Reversed pointer names preserve the x87 operand order.
            local2 = GetPointerToScriptVariable(1);
            local = GetPointerToScriptVariable(1);
            *(float*)local2 += *(float*)local;
            return 0;
        case 0x5c:
            local = GetPointerToScriptVariable(1);
            global = GetPointerToScriptVariable(2);
            *local += *global;
            return 0;
        case 0x5d:
            local = GetPointerToScriptVariable(1);
            global = GetPointerToScriptVariable(2);
            *(float*)local += *(float*)global;
            return 0;
        case 0x5e:
            global = GetPointerToScriptVariable(2);
            local = GetPointerToScriptVariable(1);
            *global += *local;
            return 0;
        case 0x5f:
            global = GetPointerToScriptVariable(2);
            local = GetPointerToScriptVariable(1);
            *(float*)global += *(float*)local;
            return 0;
        case 0x60:
            global = GetPointerToScriptVariable(2);
            global2 = GetPointerToScriptVariable(2);
            *global -= *global2;
            return 0;
        case 0x61:
            global = GetPointerToScriptVariable(2);
            global2 = GetPointerToScriptVariable(2);
            *(float*)global -= *(float*)global2;
            return 0;
        case 0x62:
            local = GetPointerToScriptVariable(1);
            local2 = GetPointerToScriptVariable(1);
            *local -= *local2;
            return 0;
        case 0x63:
            local = GetPointerToScriptVariable(1);
            local2 = GetPointerToScriptVariable(1);
            *(float*)local -= *(float*)local2;
            return 0;
    }
    return -1; // 0x46bb42 (the table's other label) is the default (-1) one: checked against the asm
}

// 0x46bcf0
char CRunningScript::ProcessCommands100To199(int command) {
    int *global, *global2;
    int *local, *local2;
    CVector pos;
    float x, y, z;
    bool result;
    char label[10];
    switch (command) {
        case 0x64:
            local = GetPointerToScriptVariable(1);
            global = GetPointerToScriptVariable(2);
            *local -= *global;
            return 0;
        case 0x65:
            local = GetPointerToScriptVariable(1);
            global = GetPointerToScriptVariable(2);
            *(float*)local -= *(float*)global;
            return 0;
        case 0x66:
            global = GetPointerToScriptVariable(2);
            local = GetPointerToScriptVariable(1);
            *global -= *local;
            return 0;
        case 0x67:
            global = GetPointerToScriptVariable(2);
            local = GetPointerToScriptVariable(1);
            *(float*)global -= *(float*)local;
            return 0;
        case 0x68:
            global = GetPointerToScriptVariable(2);
            global2 = GetPointerToScriptVariable(2);
            *global *= *global2;
            return 0;
        case 0x69:
            global = GetPointerToScriptVariable(2);
            global2 = GetPointerToScriptVariable(2);
            *(float*)global *= *(float*)global2;
            return 0;
        case 0x6a:
            local = GetPointerToScriptVariable(1);
            local2 = GetPointerToScriptVariable(1);
            *local *= *local2;
            return 0;
        case 0x6b:
            local = GetPointerToScriptVariable(1);
            local2 = GetPointerToScriptVariable(1);
            *(float*)local *= *(float*)local2;
            return 0;
        case 0x6c:
            global = GetPointerToScriptVariable(2);
            local = GetPointerToScriptVariable(1);
            *global *= *local;
            return 0;
        case 0x6d:
            global = GetPointerToScriptVariable(2);
            local = GetPointerToScriptVariable(1);
            *(float*)global *= *(float*)local;
            return 0;
        case 0x6e:
            local = GetPointerToScriptVariable(1);
            global = GetPointerToScriptVariable(2);
            *local *= *global;
            return 0;
        case 0x6f:
            local = GetPointerToScriptVariable(1);
            global = GetPointerToScriptVariable(2);
            *(float*)local *= *(float*)global;
            return 0;
        case 0x70:
            global = GetPointerToScriptVariable(2);
            global2 = GetPointerToScriptVariable(2);
            *global /= *global2;
            return 0;
        case 0x71:
            global = GetPointerToScriptVariable(2);
            global2 = GetPointerToScriptVariable(2);
            *(float*)global /= *(float*)global2;
            return 0;
        case 0x72:
            local = GetPointerToScriptVariable(1);
            local2 = GetPointerToScriptVariable(1);
            *local /= *local2;
            return 0;
        case 0x73:
            local = GetPointerToScriptVariable(1);
            local2 = GetPointerToScriptVariable(1);
            *(float*)local /= *(float*)local2;
            return 0;
        case 0x74:
            global = GetPointerToScriptVariable(2);
            local = GetPointerToScriptVariable(1);
            *global /= *local;
            return 0;
        case 0x75:
            global = GetPointerToScriptVariable(2);
            local = GetPointerToScriptVariable(1);
            *(float*)global /= *(float*)local;
            return 0;
        case 0x76:
            local = GetPointerToScriptVariable(1);
            global = GetPointerToScriptVariable(2);
            *local /= *global;
            return 0;
        case 0x77:
            local = GetPointerToScriptVariable(1);
            global = GetPointerToScriptVariable(2);
            *(float*)local /= *(float*)global;
            return 0;
        case 0x78:
            global = GetPointerToScriptVariable(2);
            CollectParameters(1);
            *(float*)global += gScriptParams[0].fParam * gTimeStep;
            return 0;
        case 0x79:
            local = GetPointerToScriptVariable(1);
            CollectParameters(1);
            *(float*)local += gScriptParams[0].fParam * gTimeStep;
            return 0;
        case 0x7a:
            global = GetPointerToScriptVariable(2);
            global2 = GetPointerToScriptVariable(2);
            *(float*)global += *(float*)global2 * gTimeStep;
            return 0;
        case 0x7b:
            local = GetPointerToScriptVariable(1);
            local2 = GetPointerToScriptVariable(1);
            *(float*)local += *(float*)local2 * gTimeStep;
            return 0;
        case 0x7c:
            local = GetPointerToScriptVariable(1);
            global = GetPointerToScriptVariable(2);
            *(float*)local += *(float*)global * gTimeStep;
            return 0;
        case 0x7d:
            global = GetPointerToScriptVariable(2);
            local = GetPointerToScriptVariable(1);
            *(float*)global += *(float*)local * gTimeStep;
            return 0;
        case 0x7e:
            global = GetPointerToScriptVariable(2);
            CollectParameters(1);
            *(float*)global -= gScriptParams[0].fParam * gTimeStep;
            return 0;
        case 0x7f:
            local = GetPointerToScriptVariable(1);
            CollectParameters(1);
            *(float*)local -= gScriptParams[0].fParam * gTimeStep;
            return 0;
        case 0x80:
            global = GetPointerToScriptVariable(2);
            global2 = GetPointerToScriptVariable(2);
            *(float*)global -= *(float*)global2 * gTimeStep;
            return 0;
        case 0x81:
            local = GetPointerToScriptVariable(1);
            local2 = GetPointerToScriptVariable(1);
            *(float*)local -= *(float*)local2 * gTimeStep;
            return 0;
        case 0x82:
            local = GetPointerToScriptVariable(1);
            global = GetPointerToScriptVariable(2);
            *(float*)local -= *(float*)global * gTimeStep;
            return 0;
        case 0x83:
            global = GetPointerToScriptVariable(2);
            local = GetPointerToScriptVariable(1);
            *(float*)global -= *(float*)local * gTimeStep;
            return 0;
        case 0x84:
            global = GetPointerToScriptVariable(2);
            global2 = GetPointerToScriptVariable(2);
            *global = *global2;
            return 0;
        case 0x85:
            local = GetPointerToScriptVariable(1);
            local2 = GetPointerToScriptVariable(1);
            *local = *local2;
            return 0;
        case 0x86:
            global = GetPointerToScriptVariable(2);
            global2 = GetPointerToScriptVariable(2);
            *global = *global2;
            return 0;
        case 0x87:
            local = GetPointerToScriptVariable(1);
            local2 = GetPointerToScriptVariable(1);
            *local = *local2;
            return 0;
        case 0x88:
            global = GetPointerToScriptVariable(2);
            local = GetPointerToScriptVariable(1);
            *global = *local;
            return 0;
        case 0x89:
            local = GetPointerToScriptVariable(1);
            global = GetPointerToScriptVariable(2);
            *local = *global;
            return 0;
        case 0x8a:
            global = GetPointerToScriptVariable(2);
            local = GetPointerToScriptVariable(1);
            *global = *local;
            return 0;
        case 0x8b:
            local = GetPointerToScriptVariable(1);
            global = GetPointerToScriptVariable(2);
            *local = *global;
            return 0;
        case 0x8c:
            global = GetPointerToScriptVariable(2);
            global2 = GetPointerToScriptVariable(2);
            *global = (int)*(float*)global2;
            return 0;
        case 0x8d:
            global = GetPointerToScriptVariable(2);
            global2 = GetPointerToScriptVariable(2);
            *(float*)global = (float)*global2;
            return 0;
        case 0x8e:
            local = GetPointerToScriptVariable(1);
            global = GetPointerToScriptVariable(2);
            *local = (int)*(float*)global;
            return 0;
        case 0x8f:
            local = GetPointerToScriptVariable(1);
            global = GetPointerToScriptVariable(2);
            *(float*)local = (float)*global;
            return 0;
        case 0x90:
            global = GetPointerToScriptVariable(2);
            local = GetPointerToScriptVariable(1);
            *global = (int)*(float*)local;
            return 0;
        case 0x91:
            global = GetPointerToScriptVariable(2);
            local = GetPointerToScriptVariable(1);
            *(float*)global = (float)*local;
            return 0;
        case 0x92:
            local = GetPointerToScriptVariable(1);
            local2 = GetPointerToScriptVariable(1);
            *local = (int)*(float*)local2;
            return 0;
        case 0x93:
            local = GetPointerToScriptVariable(1);
            local2 = GetPointerToScriptVariable(1);
            *(float*)local = (float)*local2;
            return 0;
        case 0x94:
            global = GetPointerToScriptVariable(2);
            *global = *global < 0 ? -*global : *global;
            return 0;
        case 0x95:
            local = GetPointerToScriptVariable(1);
            *local = *local < 0 ? -*local : *local;
            return 0;
        case 0x96:
            global = GetPointerToScriptVariable(2);
            *(float*)global = *(float*)global < 0.0f ? -*(float*)global : *(float*)global;
            return 0;
        case 0x97:
            local = GetPointerToScriptVariable(1);
            *(float*)local = *(float*)local < 0.0f ? -*(float*)local : *(float*)local;
            return 0;
        case 0x98:
            global = GetPointerToScriptVariable(2);
            rand();
            rand();
            rand();
            *(float*)global = rand() * (1.0f / 65536.0f);
            return 0;
        case 0x99:
            global = GetPointerToScriptVariable(2);
            *global = rand();
            return 0;
        case 0x9a: { // create char (ped type, model, x, y, z) -> handle, standing still
            CollectParameters(5);
            GetCorrectPedModelIndexForEmergencyServiceType(gScriptParams[0].iParam, &gScriptParams[1].iParam);
            CPed* ped;
            if (gScriptParams[0].iParam == 6)
                ped = new CCopPed(gScriptParams[1].iParam);
            else if (gScriptParams[0].iParam == 0x12 || gScriptParams[0].iParam == 0x13)
                ped = new CEmergencyPed(gScriptParams[0].iParam, gScriptParams[1].iParam);
            else
                ped = new CCivilianPed(gScriptParams[0].iParam, gScriptParams[1].iParam);
            CTask* t = new CTaskSimpleStandStill(999999, true, false, 8.0f);
            ped->m_intelligence->GetTaskManager()->SetTask(t, 4, 0);
            ped->SetCharCreatedBy(2);
            ped->m_nPedFlags &= 0x7fffffff;
            x = ScriptParamF(2);
            y = ScriptParamF(3);
            z = ScriptParamF(4);
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(x, y);
            pos = CVector(x, y, (float)(z + 1.0));
            ped->SetPosnV(&pos);
            ((CEntity*)ped)->SetOrientation(0.0f, 0.0f, 0.0f);
            ClearSpaceForMissionEntity(&pos, ped);
            if (missionCleanup)
                ped->m_flags |= 0x40000;
            WorldAdd((CEntity*)ped);
            gPedTypeCounts[0]++;
            gScriptParams[0].iParam = PedHandle_46e2(ped);
            StoreParameters(1);
            if (missionCleanup)
                MissionCleanUp.Add(gScriptParams[0].iParam, 2);
            return 0;
        }
        case 0x9b: // delete char
            CollectParameters(1);
            RemoveThisPed(gPedPool->GetAtRef(gScriptParams[0].iParam));
            if (missionCleanup)
                MissionCleanUp.Remove(gScriptParams[0].iParam, 2);
            return 0;
        case 0xa0: { // get char coordinates (its vehicle's when in one)
            CollectParameters(1);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            if (PedInVehicle_46e2(ped))
                pos = *PLACEABLE_POS(ped->m_pVehicle);
            else
                pos = *PLACEABLE_POS(ped);
            memcpy(gScriptParams, &pos, sizeof(pos));
            StoreParameters(3);
            return 0;
        }
        case 0xa1: { // set char coordinates (char, x, y, z)
            CollectParameters(4);
            SetCharCoordinates(gPedPool->GetAtRef(gScriptParams[0].iParam),
                               ScriptParamF(1), ScriptParamF(2), ScriptParamF(3), true, true);
            return 0;
        }
        case 0xa3: { // is char in area 2d (char, x1, y1, x2, y2, highlight)
            CollectParameters(6);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            if (PedInVehicle_46e2(ped))
                result = ped->m_pVehicle->IsWithinArea(ScriptParamF(1), ScriptParamF(2), ScriptParamF(3), ScriptParamF(4)) != 0;
            else
                result = ped->IsWithinArea(ScriptParamF(1), ScriptParamF(2), ScriptParamF(3), ScriptParamF(4)) != 0;
            UpdateCompareFlag(result);
            if (gScriptParams[5].iParam)
                HighlightImportantArea((intptr_t)this + (intptr_t)ip, ScriptParamF(1), ScriptParamF(2), ScriptParamF(3), ScriptParamF(4), -100.0f);
            return 0;
        }
        case 0xa4: { // is char in area 3d (char, x1, y1, z1, x2, y2, z2, highlight)
            CollectParameters(8);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            if (PedInVehicle_46e2(ped))
                result = ped->m_pVehicle->IsWithinArea_560290(ScriptParamF(1), ScriptParamF(2), ScriptParamF(3), ScriptParamF(4), ScriptParamF(5), ScriptParamF(6)) != 0;
            else
                result = ped->IsWithinArea_560290(ScriptParamF(1), ScriptParamF(2), ScriptParamF(3), ScriptParamF(4), ScriptParamF(5), ScriptParamF(6)) != 0;
            UpdateCompareFlag(result);
            if (gScriptParams[7].iParam)
                HighlightImportantArea((intptr_t)this + (intptr_t)ip, ScriptParamF(1), ScriptParamF(2), ScriptParamF(4), ScriptParamF(5), (float)((ScriptParamF(6) + ScriptParamF(3)) * 0.5));
            return 0;
        }
        case 0xa5: { // create car (model, x, y, z) -> handle
            CollectParameters(4);
            CVehiclePoolSlot* veh = (CVehiclePoolSlot*)CreateCar(gScriptParams[0].iParam, CVector(ScriptParamF(1), ScriptParamF(2), ScriptParamF(3)), missionCleanup);
            ObjectPool<CVehiclePoolSlot>* vp = gVehiclePool;
            int i = vp->GetIndex(veh);
            gScriptParams[0].iParam = (i << 8) + vp->GetFlagsByte(i);
            StoreParameters(1);
            return 0;
        }
        case 0xa6: { // delete car
            CollectParameters(1);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if (veh) {
                WorldRemove((CEntity*)veh);
                RemoveReferencesToDeletedObject(veh);
                delete veh;
            }
            if (missionCleanup)
                MissionCleanUp.Remove(gScriptParams[0].iParam, 1);
            return 0;
        }
        case 0xa7: // drive to coordinates
            break; // Keep dest after centre in source order for MSVC stack allocation.
        case 0xa8: { // vehicle (handle): join the road system, status 1 (unless 0x39 / 0x3a), as 0xaf
            CollectParameters(1);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            JoinCarWithRoadSystem(v);
            if ((char)v->m_autoPilot.m_nCarMission != 0x39 && (char)v->m_autoPilot.m_nCarMission != 0x3a)
                v->m_autoPilot.m_nCarMission = 1;
            v->SetEngineOn(1);
            unsigned char t = (unsigned char)(char)v->m_autoPilot.m_nCruiseSpeed;
            v->m_autoPilot.m_nCruiseSpeed = t > 1 ? t : 1;
            v->m_autoPilot.m_nTimeToStartMission = gTimeMs;
            return 0;
        }
        case 0xa9: { // vehicle (handle): status +0x3ba = 0 unless it is 0x39 / 0x3a
            CollectParameters(1);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            CAutoPilot& pilot = v->m_autoPilot;
            if ((char)pilot.m_nCarMission != 0x39 && (char)pilot.m_nCarMission != 0x3a)
                pilot.m_nCarMission = 0;
            return 0;
        }
        case 0xaa: { // get car coordinates
            CollectParameters(1);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            pos = *PLACEABLE_POS(veh);
            memcpy(gScriptParams, &pos, sizeof(pos));
            StoreParameters(3);
            return 0;
        }
        case 0xab: // vehicle (handle) to (x, y, z) via 0x4367a0
            CollectParameters(4);
            SetCarCoordinates((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam), ScriptParamF(1),
                              ScriptParamF(2), ScriptParamF(3), 0, 1);
            return 0;
        case 0xad: { // vehicle (handle) +0x3d0 = param 1, then at most (float at +0x384's +0x88) * 60
            CollectParameters(2);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            v->m_autoPilot.m_nCruiseSpeed = (char)(int)ScriptParamF(1);
            double a = (unsigned char)v->m_autoPilot.m_nCruiseSpeed;
            double b = v->m_handlingData[0x88 / 4] * 60.0;
            v->m_autoPilot.m_nCruiseSpeed = (char)(int)(b > a ? a : b);
            return 0;
        }
        case 0xae: // vehicle (handle) +0x3b9 = param 1
            CollectParameters(2);
            ((CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->m_autoPilot.m_nCarDrivingStyle = (char)gScriptParams[1].iParam;
            return 0;
        case 0xaf: { // vehicle (handle): status +0x3ba = param 1 (unless 0x39 / 0x3a), its time, 0x41cc90 (1)
            CollectParameters(2);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if (v->m_autoPilot.m_nCarMission != 0x39 && v->m_autoPilot.m_nCarMission != 0x3a)
                v->m_autoPilot.m_nCarMission = (char)gScriptParams[1].iParam;
            v->m_autoPilot.m_nTimeToStartMission = gTimeMs;
            v->SetEngineOn(1);
            return 0;
        }
        case 0xb0: { // is vehicle in area 2d (vehicle, x1, y1, x2, y2, highlight)
            CollectParameters(6);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            result = v->IsWithinArea(ScriptParamF(1), ScriptParamF(2), ScriptParamF(3), ScriptParamF(4)) != 0;
            UpdateCompareFlag(result);
            if (gScriptParams[5].iParam)
                HighlightImportantArea((intptr_t)this + (intptr_t)ip, ScriptParamF(1), ScriptParamF(2), ScriptParamF(3), ScriptParamF(4), -100.0f);
            return 0;
        }
        case 0xb1: { // is vehicle in area 3d (vehicle, x1, y1, z1, x2, y2, z2, highlight)
            CollectParameters(8);
            CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            result = v->IsWithinArea_560290(ScriptParamF(1), ScriptParamF(2), ScriptParamF(3), ScriptParamF(4), ScriptParamF(5), ScriptParamF(6)) != 0;
            UpdateCompareFlag(result);
            if (gScriptParams[7].iParam)
                HighlightImportantArea((intptr_t)this + (intptr_t)ip, ScriptParamF(1), ScriptParamF(2), ScriptParamF(4), ScriptParamF(5), (float)((ScriptParamF(6) + ScriptParamF(3)) * 0.5));
            return 0;
        }
        case 0xba: { // print big (label, time, style)
            ReadTextLabel(label, 8);
            char* text = gText.Get(label);
            CollectParameters(2);
            PrintBig(text, gScriptParams[0].iParam, gScriptParams[1].iParam - 1);
            return 0;
        }
        case 0xbb: { // print now (text, time, flag); "~z~" (subtitle) texts only with subtitles on
            ReadTextLabel(label, 8);
            char* t = gText.Get(label);
            CollectParameters(2);
            if (!(t && t[0] == '~' && t[1] == 'z' && t[2] == '~' && !gMenu.m_bShowSubtitles))
                PrintMessageNow(t, gScriptParams[0].iParam, (unsigned short)gScriptParams[1].iParam, gHelpFlag != 0);
            gHelpFlag = 1;
            return 0;
        }
        case 0xbc: { // print now (label, time, flag); a "~z~" subtitle only with subtitles on
            ReadTextLabel(label, 8);
            char* text = gText.Get(label);
            CollectParameters(2);
            if (!(text && text[0] == '~' && text[1] == 'z' && text[2] == '~' && !gMenu.m_bShowSubtitles))
                PrintMessage(text, gScriptParams[0].iParam, (short)gScriptParams[1].iParam, gHelpFlag != 0);
            gHelpFlag = 1;
            return 0;
        }
        case 0xbe: // clear prints
            ClearPrints(false);
            return 0;
        case 0xbf: // get time of day -> hours, minutes
            gScriptParams[0].iParam = gClockHours;
            gScriptParams[1].iParam = gClockMinutes;
            StoreParameters(2);
            return 0;
        case 0xc0: // set time of day
            CollectParameters(2);
            SetTimeOfDay((unsigned char)gScriptParams[0].iParam, (unsigned char)gScriptParams[1].iParam, 0);
            return 0;
        case 0xc1: // get minutes to time of day (hours, minutes)
            CollectParameters(2);
            gScriptParams[0].iParam = GetMinutesToTimeOfDay((unsigned char)gScriptParams[0].iParam, (unsigned char)gScriptParams[1].iParam);
            StoreParameters(1);
            return 0;
        case 0xc2: { // condition: sphere (x, y, z (ground when <= -100), r) visible to the camera
            CollectParameters(4);
            x = ScriptParamF(0);
            y = ScriptParamF(1);
            z = ScriptParamF(2);
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(x, y);
            result = false;
            CVector centre(x, y, z);
            if (gCamera.IsSphereVisible(&centre, ScriptParamF(3)))
                result = true;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0xc3:
        case 0xc4:
            return 0;
        default:
            return -1;
    }

    { // 0xa7: vehicle (handle) drives to (x, y, z) (z <= -100: the ground there, plus the height above the road)
        CollectParameters(4);
        CVehicle* v = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
        x = ScriptParamF(1);
        y = ScriptParamF(2);
        z = ScriptParamF(3);
        if (z <= -100.0)
            z = FindGroundZFor2DCoord(x, y);
        z += v->GetDistanceFromCentreOfMassToBase();
        CVector dest(x, y, z);
        char r = JoinCarWithRoadSystemGotoCoors((CEntity*)v, &dest, 0, 0);
        if (r) {
            if (v->m_autoPilot.m_nCarMission != 0x39 && v->m_autoPilot.m_nCarMission != 0x3a)
                v->m_autoPilot.m_nCarMission = 9;
        } else if (v->m_autoPilot.m_nCarMission != 0x39 && v->m_autoPilot.m_nCarMission != 0x3a)
            v->m_autoPilot.m_nCarMission = 8;
        v->m_typeStatus = ((char)v->m_typeStatus & 7) | 0x18;
        v->SetEngineOn(1);
        unsigned char t = (unsigned char)(char)v->m_autoPilot.m_nCruiseSpeed;
        v->m_autoPilot.m_nCruiseSpeed = t > 1 ? t : 1;
        v->m_autoPilot.m_nTimeToStartMission = gTimeMs;
        return 0;
    }
}

// 0x46e2f0
char CRunningScript::ProcessCommands200To299(int command) {
    bool result;
    switch (command) {
        case 0xd6: { // andor: 0 none, 1..8 the next n+1 conditions ANDed, 21..28 ORed; other values ignored
            CollectParameters(1);
            andOrState = (unsigned short)gScriptParams[0].iParam;
            if (andOrState == 0) {
                condResult = 0;
            } else if (andOrState >= 1 && andOrState <= 8) {
                ++andOrState;
                condResult = 1;
            } else if (andOrState >= 21 && andOrState <= 28) {
                ++andOrState;
                condResult = 0;
            }
            return 0;
        }
        case 0xd7: // launch mission (a new script at the offset)
            CollectParameters(1);
            StartNewScript_469cb0(gScriptSpace + gScriptParams[0].iParam);
            return 0;
        case 0xd8: // mission has finished: the mission cleanup runs
            if (missionCleanup)
                MissionCleanUp.Process();
            return 0;
        case 0xd9: { // kept car (ped): the ped's vehicle becomes the kept one; the previous one is released
            CollectParameters(1);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            CVehicle* veh = (ped->m_nPedFlags & 0x100) ? ped->m_pVehicle : 0;
            int idx = gVehiclePool->GetIndex((CVehiclePoolSlot*)veh);
            int handle = gVehiclePool->GetFlagsByte(idx) + (idx << 8);
            if (handle != gStoreVehicleIndex && missionCleanup) {
                CVehicle* old = (CVehicle*)gVehiclePool->GetAtRef(gStoreVehicleIndex);
                if (old) {
                    RemoveKeptCar((CEntity*)old);
                    if ((char)old->m_nCreatedBy == 2 && gStoreVehicleWasRandom) {
                        old->SetVehicleCreatedBy(1);
                        old->m_vehicleFlagBytes[0] &= 0xf7;
                        MissionCleanUp.Remove(gStoreVehicleIndex, 1);
                    }
                }
                gStoreVehicleIndex = handle;
                switch ((unsigned char)veh->m_nCreatedBy) {
                    case 1:
                        veh->SetVehicleCreatedBy(2);
                        gStoreVehicleWasRandom = 1;
                        MissionCleanUp.Add(gStoreVehicleIndex, 1);
                        break;
                    case 3:
                        veh->SetVehicleCreatedBy(2);
                        gStoreVehicleWasRandom = 1;
                        MissionCleanUp.Add(gStoreVehicleIndex, 1);
                        break;
                    case 2:
                    case 4:
                        gStoreVehicleWasRandom = 0;
                        break;
                }
            }
            gScriptParams[0].iParam = gStoreVehicleIndex;
            StoreParameters(1);
            return 0;
        }
        case 0xdb: { // is char in car (ped, vehicle)
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[1].iParam);
            if (PedInVehicle_46e2(ped) && ped->m_pVehicle == veh)
                result = true;
            else
                result = false;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0xdd: { // is char in model (ped, vehicle model)
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            if (PedInVehicle_46e2(ped) && ped->m_pVehicle->m_modelIndex == gScriptParams[1].iParam)
                result = true;
            else
                result = false;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0xdf: { // is char in any car
            CollectParameters(1);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            if (PedInVehicle_46e2(ped))
                result = true;
            else
                result = false;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0xe1: // is button pressed (pad, button), not while pad 0 is disabled (+0x117)
            CollectParameters(2);
            if (this->GetPadState((unsigned short)gScriptParams[0].iParam, (unsigned short)gScriptParams[1].iParam) != 0 && !CPad::GetPad(0)->JustOutOfFrontEnd)
                result = true;
            else
                result = false;
            UpdateCompareFlag(result);
            return 0;
        case 0xe2: // pad (index) button (n): the button's state becomes param 0
            CollectParameters(2);
            gScriptParams[0].iParam = this->GetPadState((unsigned short)gScriptParams[0].iParam, (unsigned short)gScriptParams[1].iParam);
            StoreParameters(1);
            return 0;
        case 0xec:
        case 0xed:
        case 0xee:
        case 0xef:
        case 0xf0:
        case 0xf1:
            LocateCharCommand(command);
            return 0;
        case 0xf2:
        case 0xf3:
        case 0xf4:
            LocateCharCharCommand(command);
            return 0;
        case 0xfe:
        case 0xff:
        case 0x100:
        case 0x101:
        case 0x102:
        case 0x103:
            LocateCharCommand(command);
            return 0;
        case 0x104:
        case 0x105:
        case 0x106:
            LocateCharCharCommand(command);
            return 0;
        case 0x107: { // create object (model, x, y, z) -> handle; a negative model is a used object
            CollectParameters(4);
            int model = gScriptParams[0].iParam;
            if (model < 0)
                model = gUsedObjects[-model].nModelIndex;
            CBaseModelInfo* mi = gModelInfos[model];
            mi->m_nAlpha = 0xff;
            CObject* obj = CreateObject(model, false);
            if (!external && brainType == 0xff)
                obj->m_objectType = 2;
            else
                obj->m_objectType = 6;
            float x = ScriptParamF(1), y = ScriptParamF(2), z = ScriptParamF(3);
            if (z <= -100.0)
                z = FindGroundZFor2DCoord(x, y);
            CEntity* e = obj;
            z = e->GetDistanceFromCentreOfMassToBase() + z;
            e->SetPosn(x, y, z);
            e->SetOrientation(0.0f, 0.0f, 0.0f);
            e->UpdateRW();
            e->UpdateRwFrame();
            if (mi->AsLodAtomicModelInfoPtr())
                e->MarkAsLodEntity();
            float pos[3] = {x, y, z};
            ClearSpaceForMissionEntity((const CVector*)pos, obj);
            WorldAdd(obj);
            int i = gObjectPool->GetIndex((CCutsceneObject*)obj);
            gScriptParams[0].iParam = (i << 8) + gObjectPool->GetFlagsByte(i);
            StoreParameters(1);
            if (missionCleanup)
                MissionCleanUp.Add(gScriptParams[0].iParam, 3);
            return 0;
        }
        case 0x108: { // delete object (handle): out of the world, references dropped, deleted; and out of the cleanup
            CollectParameters(1);
            CCutsceneObject* o = gObjectPool->GetAtRef(gScriptParams[0].iParam);
            if (o) {
                WorldRemove((CEntity*)o);
                RemoveReferencesToDeletedObject(o);
                delete (CObject*)o;
            }
            if (missionCleanup)
                MissionCleanUp.Remove(gScriptParams[0].iParam, 3);
            return 0;
        }
        case 0x109: { // add score (player, money)
            CollectParameters(2);
            CPlayerInfo& player = gPlayerInfos[gScriptParams[0].iParam];
            player.m_nMoney += gScriptParams[1].iParam;
            return 0;
        }
        case 0x10a: // is score greater (player, money)
            CollectParameters(2);
            if (gPlayerInfos[gScriptParams[0].iParam].m_nMoney > gScriptParams[1].iParam)
                result = true;
            else
                result = false;
            UpdateCompareFlag(result);
            return 0;
        case 0x10b: // player (index) money (+0xb8)
            CollectParameters(1);
            gScriptParams[0].iParam = gPlayerInfos[gScriptParams[0].iParam].m_nMoney;
            StoreParameters(1);
            return 0;
        case 0x10c:
            return 0;
        case 0x10d: // set player (index) wanted level (n)
            CollectParameters(2);
            gPlayerInfos[gScriptParams[0].iParam].m_ped->SetWantedLevel(gScriptParams[1].iParam);
            return 0;
        case 0x10e: // set player wanted level... (player, n): 0x626b60 on the player's ped
            CollectParameters(2);
            gPlayerInfos[gScriptParams[0].iParam].m_ped->RaiseWantedLevel(gScriptParams[1].iParam);
            return 0;
        case 0x10f: // is wanted level greater (player, n)
            CollectParameters(2);
            if (FindPlayerWanted(gScriptParams[0].iParam)->m_WantedLevel > gScriptParams[1].iParam)
                result = true;
            else
                result = false;
            UpdateCompareFlag(result);
            return 0;
        case 0x110: // player (index) ped 0x626b30 (0)
            CollectParameters(1);
            gPlayerInfos[gScriptParams[0].iParam].m_ped->SetWantedLevel(0);
            return 0;
        case 0x111: // set wasted / busted check
            CollectParameters(1);
            deathArrestCheck = gScriptParams[0].iParam == 1;
            return 0;
        case 0x112: // has deatharrest been executed (wasted or busted)
            if (wastedOrBusted != 0)
                result = true;
            else
                result = false;
            UpdateCompareFlag(result);
            return 0;
        case 0x114: // char (handle) 0x5fb2f0 (params 1, 2)
            CollectParameters(3);
            gPedPool->GetAtRef(gScriptParams[0].iParam)->AddWeaponAmmo(gScriptParams[1].iParam, gScriptParams[2].iParam);
            return 0;
        case 0x117: // player (index) flag +0xdc == 1
            CollectParameters(1);
            if (gPlayerInfos[gScriptParams[0].iParam].m_nPlayerState == 1)
                result = true;
            else
                result = false;
            UpdateCompareFlag(result);
            return 0;
        case 0x118: { // is char dead (no ped, or ped state 54..56)
            CollectParameters(1);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            // the original calls the state test 0x469e00 (ped's m_pedState 54..56) when there is a ped
            if (ped)
                result = Func_469e00(ped) != 0;
            else
                result = true;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x119: { // is car dead (vehicle): no vehicle, status wrecked (0x28 in +0x36 & 0xf8), or flag +0x42b bit 6
            CollectParameters(1);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if (!veh || (veh->m_typeStatus & 0xf8) == 0x28)
                result = true;
            else
                result = (veh->m_vehicleFlagBytes[3] >> 6) & 1;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x122: { // player (index): ped state 0x32 and the pad's 0x5508c0
            CollectParameters(1);
            int p = gScriptParams[0].iParam;
            if (gPlayerInfos[p].m_ped->m_pedState == 0x32)
                result = CPad::GetPad(p)->GetHorn() != 0;
            else
                result = false;
            UpdateCompareFlag(result);
            return 0;
        }
        case 0x129: { // create char inside car (vehicle, ped type, model) -> handle, as its driver
            CollectParameters(3);
            CVehicle* veh = (CVehicle*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            GetCorrectPedModelIndexForEmergencyServiceType(gScriptParams[1].iParam, &gScriptParams[2].iParam);
            CPed* ped;
            if (gScriptParams[1].iParam == 6)
                ped = new CCopPed(gScriptParams[2].iParam);
            else if (gScriptParams[1].iParam == 0x12 || gScriptParams[1].iParam == 0x13)
                ped = new CEmergencyPed(gScriptParams[1].iParam, gScriptParams[2].iParam);
            else
                ped = new CCivilianPed(gScriptParams[1].iParam, gScriptParams[2].iParam);
            ped->SetCharCreatedBy(2);
            ped->m_nPedFlags &= 0x7fffffff;
            {
                CTaskSimpleCarSetPedInAsDriver task(veh, 0);
                task.m_bWarpingInToCar = 1;
                task.ProcessPed(ped);
            }
            WorldAdd((CEntity*)ped);
            gPedTypeCounts[0]++;
            gScriptParams[0].iParam = PedHandle_46e2(ped);
            StoreParameters(1);
            if (missionCleanup)
                MissionCleanUp.Add(gScriptParams[0].iParam, 2);
            return 0;
        }
    }
    return -1;
}

// one script's frame: scene skip (+0xd8 target), wasted / busted check, then commands until one
// returns true (wait / end of the frame's work)
// 0x46ee20
char CRunningScript::Process() {
    if (skipTarget && IsSkipPressed()) {
        gBigMessage[1][0] = 0;
        int t = skipTarget;
        if (t < 0)
            ip = base - t;
        else
            ip = gScriptSpace + t;
        skipTarget = 0;
        wakeTime = 0;
    }
    if (missionCleanup)
        DoDeathArrestCheck();
    if (isMission && gFailCurrentMission == 1) {
        while (sp > 1)
            sp--;
        if (sp == 1) {
            ip = stack[--sp];
        }
    }
    ResetCommandState();
    if (gTimeMs < wakeTime)
        return 0;
    char done;
    do {
        gCommandsExecuted++;
        unsigned short op = *(unsigned short*)ip;
        ip += 2;
        notFlag = (char)(op >> 15) & 1; // high bit: NOT the condition result
        short cmd = op & 0x7fff;
        CommandFn_46e handler = gCommandHandlers_914bb0[cmd / 100];
        done = (this->*handler)(cmd);
    } while (!done);
    return 0;
}
