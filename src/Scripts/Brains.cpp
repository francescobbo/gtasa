#include "ScriptParam.h"
#include "Maths.h"
#include "StuckCarCheck.h"
#include <new>
#include "RdataConsts.h"
#include "tasks/TaskSimpleClasses.h"
#include "RunningScript.h"
#include "DecisionMakers.h"
#include "Pools.h"
#include "PS2Keyboard.h"
#include "TaskManager.h"
#include "tasks/TaskComplexClasses.h"
#include "Vector.h"
#include "AnimManager.h"
#include "RGBA.h"
#include "Vehicle.h"
#include "PlayerInfo.h"
#include "PlayerPed.h"
#include "PedGroup.h"
#include "TheScriptsData.h"
#include "Task.h"
#include "Glass.h"
#include "PedRelations.h"
#include "Cheats.h"
#include "Conversations.h"
#include "MissionCleanup.h"
#include "PatrolRoute.h"
#include "BreakManager.h"
#include "PedIntelligence.h"
#include "Automobile.h"
#include "Heli.h"
#include "Plane.h"
#include "Ped.h"
#include <string.h>
#include "Brains.h"
#include "PopulationCounts.h"
#include "ZoneInfo.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "DataGlobals.h"
#include "AnimManager.h"
#include "WaitingForBrain.h"                 // gWaitingEntities (0xabf020): entity, short brain index
#include "StreamingInfo_407.h"
#include "Task.h"
extern char g_abbe21[6]; // 0xabbe21
extern int gPedTypeCounts_c9bf78[21]; // 0xc9bf78
extern int gScreenW; // 0xca3db0
extern int gScreenH; // 0xca3db4
// CBrains: start / request of script brains, and the waiting-for-brain list, at 0x4724f0-0x472670 (class proven by the names).
// Boundary: unproven: the object boundary is not known; this is the address run before the
// commands 1800-1899 dispatcher (src/Scripts/RunningScriptCommands1800.cpp). Placeholder names; fields by offset.

// script brains (0xb08648, 0x14 per brain: model / streamed script index +0, type +2, ...)
extern CPlayerInfo gPlayerInfos[2];               // 0xc100d0
extern unsigned char gPlayerIndex;            // 0xc100bc
CVector* FindPlayerCoors_560f20(int player);  // 0x560f20
void RequestModel_408b00(int id, int flags);  // 0x408b00

// starts the brain script of an entity once its streamed script is in (else requests it); flag
// 0x100000 -> 0x200000 at +0x140 for type-1 brains
static __forceinline void StartBrain_472(char type, CEntity* e, unsigned char brain, unsigned flags) {
    if (type == 1)
        ((CObject*)e)->m_objectFlags = (flags & 0xffefffff) | 0x200000; // type 1 brains belong to objects
    int script = gBrains.m_aScriptForBrains[brain].m_StreamedScriptIndex;
    if (gStreamingInfo[script + 0x6676].loadState == 1)
        gBrains.StartNewStreamedScriptBrain(brain, e, false);
    else
        RequestModel_408b00(script + 0x6676, 4);
}
void AddToWaitingForBrain(CEntity* e, short brain); // 0x46fbc0
// starts (or, when its script is not loaded yet, requests and queues) brain `brain` for the entity; with
// check, only active brains and entities without a running / pending brain (peds +0x474 bits 23-24,
// objects +0x140 bits 20-21)
// 0x4724f0
void CBrains::StartOrRequestNewStreamedScriptBrain(unsigned char brain, CEntity* e, char type, char check) {
    if (check) {
        if (!m_aScriptForBrains[brain].m_IsBrainActive)
            return;
        switch (type) {
            case 0:
            case 3: {
                if (((CPed*)e)->m_nThirdPedFlags & 0x800000) // types 0 and 3: a ped
                    return;
                if (((CPed*)e)->m_nThirdPedFlags & 0x1000000)
                    return;
                break;
            }
            case 1:
            case 4:
                if (((CObject*)e)->m_objectFlags & 0x300000) // types 1 and 4: an object
                    return;
                break;
        }
    }
    if (type == 1) {
        CObject* obj = (CObject*)e;
        if (check) {
            obj->m_brainIndex = brain;
            obj->m_objectFlags = (obj->m_objectFlags & 0xffdfffff) | 0x100000;
            AddToWaitingForBrain(e, brain);
        } else
            obj->m_objectFlags = (obj->m_objectFlags & 0xffefffff) | 0x200000;
    }
    int script = m_aScriptForBrains[brain].m_StreamedScriptIndex;
    if (gStreamingInfo[script + 0x6676].loadState != 1) {
        RequestModel_408b00(script + 0x6676, 4);
        if ((type == 0 || (type > 2 && type < 5)) && check) {
            ((CPed*)e)->m_nThirdPedFlags |= 0x1000000;
            ((CPed*)e)->m_StreamedScriptBrainToLoad = brain;
            AddToWaitingForBrain(e, brain);
        }
        return;
    }
    StartNewStreamedScriptBrain(brain, e, false);
}

// entities waiting for their script brain (peds: brain +0x794; objects: brain +0x168, mode in bits
// 20-21 of +0x140: 1 = when the player is in range, 2 = always)
// 0x472630
void CBrains::StartOrRequestNewStreamedScriptBrainWithThisName(const char* name, CEntity* entity, char type) {
    short index = GetIndexOfScriptBrainWithThisName(name, type);
    if (index >= 0)
        StartOrRequestNewStreamedScriptBrain(index, entity, type, 1);
}

// 0x472670
void ProcessWaitingForScriptBrain() {
    if (!gPlayerInfos[gPlayerIndex].m_ped)
        return;
    CVector player = *FindPlayerCoors_560f20(gPlayerIndex);
    CWaitingForBrain* w = gWaitingEntities;
    int n = 0x96;
    do {
        CEntity* e = w->entity;
        if (e) {
            char type = gBrains.m_aScriptForBrains[w->brain].m_TypeOfBrain;
            switch (type) {
                case 0:
                case 3:
                    StartBrain_472(type, e, (unsigned char)((CPed*)e)->m_StreamedScriptBrainToLoad, ((CObject*)e)->m_objectFlags); // sic: reads +0x140 of a ped too (unused by type 0 / 3)
                    break;
                case 1:
                case 4: {
                    unsigned flags = ((CObject*)e)->m_objectFlags;
                    unsigned mode = flags >> 20 & 3;
                    switch (mode) {
                        case 2:
                            StartBrain_472(type, e, (unsigned char)((CObject*)e)->m_brainIndex, flags);
                            break;
                        case 1:
                            if (gBrains.IsObjectWithinBrainActivationRange((CObject*)e, &player))
                                StartBrain_472(type, e, (unsigned char)((CObject*)e)->m_brainIndex, flags);
                            break;
                    }
                    break;
                }
            }
        }
        w++;
    } while (--n);
}
