// Boundary: unproven: objmap low confidence (0x43cc30-0x43f700); scripted pedestrian conversations and path helpers (address run).

#include "Common.h"
#include <stddef.h>
#include "DataGlobals.h"
#include "Pool.h"
#include "Text.h"
#include "Vehicle.h"
#include "Plane.h"
#include "Ped.h"
#include "events/EventClasses.h"
#include "EventGroup.h"
#include "tasks/TaskSimpleClasses.h"
#include <string.h>
#include <stdlib.h>
#include "PedIntelligence.h"
#include "Clothes.h"
#include "PlayerPedData.h"
#include "Timer.h"
#include "PathFind.h"
#include "PlayerInfo.h"
#include "Pools.h"
#include "BaseModelInfo.h"
#include <math.h>
#include "Task.h"
#include "PedRelations.h"
#include "Pickups.h"
#include "Wanted.h"
#include "Maths.h"
#include "Darkel.h"
#include "World.h"
#include "TheScripts.h"
#include "Bmx.h"
#include "RGBAEmptyDtor.h"
#include "AudioEngine.h"
#include "Pad.h"
#include "VehicleModelInfo.h"
#include "IkMgr.h"
#include "Entity.h"
#include "PedGroup.h"
#include "tasks/TaskComplexClasses.h"
#include "Heli.h"
#include "FindPlayer.h"
#include "Stats.h"
#include "Streaming.h"
#include "TextFunctions.h"
#include "Font.h"
#include "CollisionTests.h"
#include "Weather.h"
#include "AEPedSpeechAudioEntity.h"
#include "Conversations.h"
// definitions of globals that the original unit defined in its preamble
CConversationForPed gConversations[14]; // 0x9e0ce0
CTempConversationNode gTempConversationNodes[12]; // 0x9e0e68
CConversationNode gConversationNodes[50]; // 0x9e1078
int gAwkwardSayStatus; // 0x9e0cd4 name: Android CConversations::m_AwkwardSayStatus

// externs and prototypes used by this unit (declared in headers where one exists)
extern CAudioEngine AudioEngine; // 0x93c998


char gSettingUpConversation; // 0x9e0cc2 (CConversations::m_SettingUpConversation)
int gPedToPlayerConversationState; // 0x9e1528 name: Android CPedToPlayerConversations::m_State
int gTimeOfLastPlayerConversation; // 0x9e0cc4 name: Android CPedToPlayerConversations::m_TimeOfLastPlayerConversation
CEntity* gConversationPartner; // 0x9e0cd0 (the conversation partner, a registered reference)
// ped-to-player conversations (state 0x9e1528, partner 0x9e0cd0, topic 0x9e0ccc, the ped's line was a
// question 0x9e0cc1, timers 0x9e0cc4 / 0x9e0cc8, the player's last vehicle 0x9e1534)
int gPedToPlayerTopic; // 0x9e0ccc
int gPedToPlayerStartTime; // 0x9e0cc8
char gPedToPlayerPositiveOpening; // 0x9e0cc1
CEntity* gPlayerLastVehicle; // 0x9e1534 (the player's last vehicle, a registered reference)
int gPedScanIndex; // 0x9e1530 ped pool scan index
extern const unsigned short gYesSuffixWord = 0x59;                       // 0x8a2a38 ("Y", NUL)
extern const unsigned short gNoSuffixWord = 0x4e;                       // 0x8a2a3c ("N", NUL)
int gSettingUpConversationNumNodes; // 0x9e0cd8 CConversations::m_SettingUpConversationNumNodes
CEntity* gSettingUpConversationPed; // 0x9e0cdc CConversations::m_SettingUpConversationPed (a registered reference)
// defined here, not in Darkel.cpp: a short defined there makes Update (0x440380) load it with another
// instruction sequence (see the note in Darkel.cpp)
short CDarkel::Status; // 0x9e21f4
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; the header is Android's handlingMgr.h: static const GAME_ACCELERATION_CONST).
float gGameAccelerationConst_Conversations = 0.0004f; // 0x9145c4
// 0x899290 target: ??__EgGameAccelerationConstX10_Conversations@@YAXXZ
float gGameAccelerationConstX10_Conversations = gGameAccelerationConst_Conversations * 10.0; // 0x9e0cbc

// 0x43cc30
int IsPedTypeFemale(int pedType) {
    if (pedType != 22 && pedType != 5) {
        return 0;
    }
    return 1;
}

// 0x43cc60
CEvent* CPedIntelligence::GetEventOfType(int type) {
    return GetEventGroup()->GetEventOfType(type);
}

// clears the node and (first) its yes / no subtrees
// 0x43cca0
void CConversationNode::ClearRecursively() {
    if (yes >= 0)
        gConversationNodes[yes].ClearRecursively();
    if (no >= 0)
        gConversationNodes[no].ClearRecursively();
    Clear();
}

// 0x43cd00
void CConversationForPed::Clear(bool dontClearNodes) {
    if (!dontClearNodes)
        gConversationNodes[firstNode].ClearRecursively();
    firstNode = -1;
    currentNode = -1;
    ped = 0;
    lastTimeClose = 0;
    lastChange = 0;
}

// clears two record tables (ids -1, the rest 0)
// 0x43cd50
void InitConversations() {
    int i;
    for (i = 0; i < 14; i++)
        gConversations[i].Clear(true);
    for (i = 0; i < 50; i++)
        gConversationNodes[i].Clear();
    gSettingUpConversation = 0;
    gAwkwardSayStatus = 0;
}

// 0x43cdb0
void AwkwardSay(int whatToSay, CPed* speakingPed) {
    AudioEngine.PreloadMissionAudio(0, whatToSay);
    AudioEngine.AttachMissionAudioToPed(0, speakingPed);
    gAwkwardSayStatus = 1;
}

// 0x43cde0
void StartSettingUpConversation(CPed* ped) {
    gSettingUpConversationPed = ped;
    ped->RegisterReference(&gSettingUpConversationPed);
    gSettingUpConversationNumNodes = 0;
    gSettingUpConversation = 1;
}

// 0x43ce10
void SetUpConversationNode(const char* key, const char* yes, const char* no,
                     int speech, int yesSpeech, int noSpeech) {
    strncpy(gTempConversationNodes[gSettingUpConversationNumNodes].name, key, 6);
    StrUpper(gTempConversationNodes[gSettingUpConversationNumNodes].name);
    gTempConversationNodes[gSettingUpConversationNumNodes].speech = speech;
    gTempConversationNodes[gSettingUpConversationNumNodes].yesSpeech = yesSpeech;
    gTempConversationNodes[gSettingUpConversationNumNodes].noSpeech = noSpeech;
    if (yes) {
        strncpy(gTempConversationNodes[gSettingUpConversationNumNodes].yesName, yes, 6);
    } else {
        gTempConversationNodes[gSettingUpConversationNumNodes].yesName[0] = 0;
        StrUpper(gTempConversationNodes[gSettingUpConversationNumNodes].yesName);
    }
    if (no) {
        strncpy(gTempConversationNodes[gSettingUpConversationNumNodes].noName, no, 6);
        StrUpper(gTempConversationNodes[gSettingUpConversationNumNodes].noName);
    } else {
        gTempConversationNodes[gSettingUpConversationNumNodes].noName[0] = 0;
    }
    ++gSettingUpConversationNumNodes;
}

static CConversationForPed* FindConversationForPed(CPed* ped) {
    for (int index = 0; index < 14; ++index) {
        if (gConversations[index].ped == ped)
            return &gConversations[index];
    }
    return 0;
}

// the conversations of a ped (records at 0x9e0ce0) are cleared with their node trees
// 0x43cef0
void ClearConversationsForPed(CPed* ped) {
    for (int i = 0; i < 14; i++) {
        CConversationForPed* r = &gConversations[i];
        if (r->ped != ped)
            continue;
        CConversationNode* n = &gConversationNodes[r->firstNode];
        if (n->yes >= 0)
            gConversationNodes[n->yes].ClearRecursively();
        if (n->no >= 0)
            gConversationNodes[n->no].ClearRecursively();
        n->name[0] = 0;
        n->no = -1;
        n->yes = -1;
        n->yesSpeech = 0;
        n->noSpeech = 0;
        n->speech = 0;
        r->firstNode = -1;
        r->currentNode = -1;
        r->ped = 0;
        r->lastTimeClose = 0;
        r->lastChange = 0;
    }
}

// 0x43cfb0
CConversationForPed* FindConversationRecord(CPed* handle) {
    CConversationForPed* entry = gConversations;
    for (int i = 0; (intptr_t)&entry->ped < (intptr_t)&gConversations[14].ped; ++entry, ++i)
        if ((intptr_t)entry->ped == (intptr_t)handle)
            return &gConversations[i];
    return 0;
}

// 0x43d030
void EnableConversation(CPed* ped, int enabled) {
    FindConversationForPed(ped)->enabled = (char)enabled; // sic: requires a registered ped
}

// 0x43d080
int GetConversationStatus(CPed* ped) {
    CConversationForPed* entry = FindConversationRecord((CPed*)((intptr_t)ped));
    return entry->status; // sic: dereferences null if not found
}

// some record (0x9e0ce0, 14 of 0x1c) is in use
// 0x43d0c0
bool IsConversationGoingOn() {
    for (int i = 0; i < 14; i++)
        if (gConversations[i].status)
            return true;
    return false;
}

// name: Android CPedToPlayerConversations::Clear (same body; follows CConversations::Clear in CGame::Init1)
// 0x43d0e0
void ClearPedToPlayerConversations() {
    if (gPedToPlayerConversationState) {
        ReleasePlayerConversation();
        gPedToPlayerConversationState = 0;
    }
    gConversationPartner = 0;
    gTimeOfLastPlayerConversation = 0;
}

// ends a ped-to-player conversation (state 0, the partner and the player released)
// 0x43d110
void EndPedToPlayerConversation() {
    CPed* player = ((CPed*)FindPlayerPed(-1));
    gPedToPlayerConversationState = 0;
    ReleasePlayerConversation();
    if (gConversationPartner)
        ((CPed*)gConversationPartner)->EnableSpeech();
    if (gIkMgr.IsLooking(player))
        gIkMgr.AbortLookAt(player, 0xfa);
    if (gConversationPartner && gIkMgr.IsLooking((CPed*)gConversationPartner))
        gIkMgr.AbortLookAt((CPed*)gConversationPartner, 0xfa);
}

// the ped is free to talk: on foot, no 0x61d2d0 / task 0x4b4 / event 0x13, not of ped type 5..7 (and,
// with checkWanted, the player not wanted); ped +0x484 == 2 skips the task / event checks
// 0x43d1a0
bool CPed::CanTalkToPlayer(char checkWanted) {
    if (this->m_nPedFlags & 0x100)
        return false;
    if (this->m_intelligence->GetTaskFighting())
        return false;
    if (checkWanted) {
        CPlayerPedData* d = ((CPed*)FindPlayerPed(-1))->m_playerData;
        if ((d ? d->m_pWanted : 0)->m_WantedLevel)
            return false;
    }
    int t = this->m_nMoveState;
    if (t == 5 || t == 6 || t == 7)
        return false;
    if (m_createdBy != 2) {
        if (this->m_intelligence->FindTaskInAnySlot(0x4b4))
            return false;
        if (m_intelligence->m_eventGroup.GetEventOfType(0x13))
            return false;
    }
    return true;
}

static CVector* GetEntityPosOrPlacement(CPed* e) {
    // MSVC forms this address before testing m_matrix. Use the member offset
    // so the no-matrix path never accesses a member through a null pointer.
    uintptr_t address = (uintptr_t)e->m_matrix + offsetof(CMatrix, pos);
    CVector* p = (CVector*)address;
    if (!e->m_matrix)
        p = e->m_placement.GetPos();
    return p;
}

// 0x43d240
bool CConversationForPed::IsPlayerInPositionForConversation(int checkGroup) {
    CPed* partner = ped;
    CPed* partnerPed = partner;
    const CVector& partnerPos = partnerPed->m_matrix ? partnerPed->m_matrix->pos
                                                     : *partnerPed->m_placement.GetPos();
    CVector tmp;
    const CVector& playerPos = *FindPlayerCoors(&tmp, -1);
    float x = playerPos.x - partnerPos.x;
    float y = playerPos.y - partnerPos.y;
    float z = playerPos.z - partnerPos.z;
    float sum = y * y + x * x + z * z;
    float distance = (float)sqrt((double)sum);
    if (distance > 4.0f)
        return false;

    CPed* player = ((CPed*)FindPlayerPed(-1));
    const CVector& a = partnerPed->m_matrix->up;
    const CVector& p = player->m_matrix->up;
    if (p.y * a.y + p.x * a.x + p.z * a.z > 0.0f)
        return false;
    player = ((CPed*)FindPlayerPed(-1));
    float vx = player->m_vecMoveSpeed.x;
    float vy = player->m_vecMoveSpeed.y;
    if ((float)sqrt((double)(vx * vx + vy * vy)) > 0.01f)
        return false;

    if (partner->m_pLastEntityDamage == ((CPed*)FindPlayerPed(-1)) && gTimeMs < partner->m_nLastDamageTime + 6000)
        return false;
    if ((char)checkGroup) {
        int group = ((CPed*)FindPlayerPed(-1))->m_playerData->m_nPlayerGroup;
        if (gPedGroups[group].membership.CountFollowers() > 0)
            return false;
    }
    return ((CPed*)FindPlayerPed(-1))->CanTalkToPlayer((char)checkGroup) && partner->CanTalkToPlayer((char)checkGroup);
}

// 0x43d3e0
void DoneSettingUpConversation(int silent) {
    for (int i = 0; i < gSettingUpConversationNumNodes; ++i) {
        CTempConversationNode& line = gTempConversationNodes[i];
        line.yes = line.no = -1;
        for (int j = 0; j < gSettingUpConversationNumNodes; ++j) {
            if (strcmp(line.yesName, gTempConversationNodes[j].name) == 0)
                line.yes = (short)j;
            if (strcmp(line.noName, gTempConversationNodes[j].name) == 0)
                line.no = (short)j;
        }
    }

    CConversationForPed* conversation = FindConversationForPed(0);
    for (int i = 0; i < gSettingUpConversationNumNodes; ++i) {
        int index = 0;
        for (int j = 0; j < 50; ++j) {
            if (gConversationNodes[j].name[0] == 0) {
                gConversationNodes[j].name[0] = 'X';
                gConversationNodes[j].name[1] = 0;
                index = j;
                break;
            }
        }
        gTempConversationNodes[i].index = index;
    }
    for (int i = 0; i < gSettingUpConversationNumNodes; ++i) {
        const CTempConversationNode& line = gTempConversationNodes[i];
        CConversationNode& node = gConversationNodes[line.index];
        strcpy(node.name, line.name);
        node.yes = line.yes < 0 ? -1 : (short)gTempConversationNodes[line.yes].index;
        node.no = line.no < 0 ? -1 : (short)gTempConversationNodes[line.no].index;
        node.speech = line.speech;
        node.yesSpeech = line.yesSpeech;
        node.noSpeech = line.noSpeech;
    }

    conversation->firstNode = gTempConversationNodes[0].index;
    conversation->currentNode = gTempConversationNodes[0].index;
    CPed*& ped = conversation->ped;
    ped = (CPed*)gSettingUpConversationPed;
    ped->RegisterReference((CEntity**)(&ped));
    conversation->lastChange = gTimeMs;
    conversation->lastTimeClose = 0;
    conversation->enabled = 1;
    conversation->suppressSubtitles = (char)silent;
    conversation->status = 0;
    gSettingUpConversationNumNodes = 0;
    gSettingUpConversation = 0;
}

// 0x43d630
bool IsConversationAtNode(char* nodeName, CPed* ped) {
    CConversationForPed* entry = FindConversationRecord((CPed*)((intptr_t)ped));
    if (entry->currentNode < 0 || entry->status == 1)
        return false;
    StrUpper(nodeName);
    return strcmp(nodeName, gConversationNodes[entry->currentNode].name) == 0;
}

// 0x43d6d0
char PedIsInPositionForConversation(CPed* ped, int checkGroup) {
    return FindConversationForPed(ped)->IsPlayerInPositionForConversation(checkGroup);
}

// 0x43d720
void UpdatePedToPlayerConversations() {
    // Function scope keeps the three output buffers separate from the reply events.
    CVector f, forward, p;
    CPed* player = ((CPed*)FindPlayerPed(-1));
    if (FindPlayerVehicle(-1, false)) {
        gPlayerLastVehicle = (CEntity*)FindPlayerVehicle(-1, false);
        gPlayerLastVehicle->RegisterReference(&gPlayerLastVehicle);
    }
    switch (gPedToPlayerConversationState) {
        case 0: {
            if (gTimeMs <= (unsigned)gTimeOfLastPlayerConversation + 30000 || FindPlayerVehicle(-1, false))
                return;
            if (((CPed*)FindPlayerPed(-1))->GetWantedLevel() || IsConversationGoingOn() || !player->CanTalkToPlayer(1))
                return;
            ObjectPool<CPed>* pool = gPedPool;
            for (int n = 0; n < 8; n++) {
                if (++gPedScanIndex >= pool->size)
                    gPedScanIndex = 0;
                CPed* ped = pool->GetAt(gPedScanIndex);
                if (!ped || ped->m_createdBy != 1)
                    continue;
                if (!ped->CanTalkToPlayer(1) || (ped->m_nThirdPedFlags & 0x800000) || !ped->IsOnScreen())
                    continue;
                if (!(DotProduct(*ped->GetForward(&f), *player->GetPosition() - *GetEntityPosOrPlacement(ped)) > 0.0f))
                    continue;
                if (!(DotProduct(*player->GetForward(&forward), *GetEntityPosOrPlacement(ped) - *player->GetPosition()) > 0.0f))
                    continue;
                if (!((*GetEntityPosOrPlacement(ped) - *FindPlayerCoors(&p, -1)).Magnitude() < 7.0))
                    continue;
                int type = ped->GetPedType();
                if (type == 7 || (type >= 9 && type <= 0x10))
                    gPedToPlayerTopic = RandomRange(8, 10);
                else
                    gPedToPlayerTopic = RandomRange(0, 7);
                if (!ped->m_speechAudio.WillPedChatAboutTopic((unsigned short)gPedToPlayerTopic))
                    continue;
                bool started = false;
                switch (gPedToPlayerTopic) {
                    case 0: {
                        CVehicle* veh = (CVehicle*)gPlayerLastVehicle;
                        if (!veh || !((*veh->GetPosition() - *GetEntityPosOrPlacement(ped)).Magnitude2D() < 20.0f))
                            break;
                        switch (((CVehicleModelInfo*)gModelInfos[veh->m_modelIndex])->m_nVehicleClass) {
                            case 2:
                            case 3:
                            case 9:
                                if (veh->m_fHealth > 800.0) {
                                    if (RequestPlayerConversation(ped)) {
                                        gPedToPlayerPositiveOpening = 1;
                                        ped->Say(0x39, 0, 1.0f, 1, 0, 0);
                                        started = true;
                                    }
                                }
                                break;
                            case 1:
                            case 4:
                            case 5:
                            case 6:
                                if (RequestPlayerConversation(ped)) {
                                    gPedToPlayerPositiveOpening = 0;
                                    ped->Say(0x30, 0, 1.0f, 1, 0, 0);
                                    started = true;
                                }
                                break;
                        }
                        break;
                    }
                    case 1: {
                        int clothes = (int)(GetStatValue(0x42) + (ped->m_randomSeed & 0x1ff) - 256.0);
                        if (clothes > 500) {
                            if (RequestPlayerConversation(ped)) {
                                gPedToPlayerPositiveOpening = 1;
                                ped->Say(0x3a, 0, 1.0f, 1, 0, 0);
                                started = true;
                            }
                        } else if (clothes < 150) {
                            if (RequestPlayerConversation(ped)) {
                                gPedToPlayerPositiveOpening = 0;
                                ped->Say(0x31, 0, 1.0f, 1, 0, 0);
                                started = true;
                            }
                        }
                        break;
                    }
                    case 2: {
                        int hair = (int)(GetStatValue(0x42) + (ped->m_randomSeed & 0x1ff) - 256.0);
                        if (!((CPed*)FindPlayerPed(-1))->GetPlayerData()->m_pPedClothesDesc->HasVisibleNewHairCut(0))
                            break;
                        if (hair > 500) {
                            if (RequestPlayerConversation(ped)) {
                                gPedToPlayerPositiveOpening = 1;
                                ped->Say(0x3b, 0, 1.0f, 1, 0, 0);
                                started = true;
                            }
                        } else if (hair < 150 || GetStatValue(0x1f) < 5.0f) {
                            if (RequestPlayerConversation(ped)) {
                                gPedToPlayerPositiveOpening = 0;
                                ped->Say(0x32, 0, 1.0f, 1, 0, 0);
                                started = true;
                            }
                        }
                        break;
                    }
                    case 3: {
                        int muscle = (int)(GetStatValue(0x17) + (ped->m_randomSeed & 0xff) - 128.0);
                        int weight = (int)(GetStatValue(0x15) + (ped->m_randomSeed & 0xff) - 128.0);
                        if (muscle > 400 && weight < 250) {
                            if (RequestPlayerConversation(ped)) {
                                gPedToPlayerPositiveOpening = 1;
                                ped->Say(0x3c, 0, 1.0f, 1, 0, 0);
                                started = true;
                            }
                        } else if (muscle - weight < 200 && weight > 500) {
                            if (RequestPlayerConversation(ped)) {
                                gPedToPlayerPositiveOpening = 0;
                                ped->Say(0x33, 0, 1.0f, 1, 0, 0);
                                started = true;
                            }
                        }
                        break;
                    }
                    case 4: {
                        int shoes = (int)(GetStatValue(0x42) + (ped->m_randomSeed & 0x3ff) - 512.0);
                        if (shoes > 700) {
                            if (RequestPlayerConversation(ped)) {
                                gPedToPlayerPositiveOpening = 1;
                                ped->Say(0x3d, 0, 1.0f, 1, 0, 0);
                                started = true;
                            }
                        } else if (shoes < 300) {
                            if (RequestPlayerConversation(ped)) {
                                gPedToPlayerPositiveOpening = 0;
                                ped->Say(0x34, 0, 1.0f, 1, 0, 0);
                                started = true;
                            }
                        }
                        break;
                    }
                    case 5: {
                        int smell = (int)(GetStatValue(0x19) + (ped->m_randomSeed & 0x1ff) - 256.0);
                        if (smell > 700) {
                            if (RequestPlayerConversation(ped)) {
                                gPedToPlayerPositiveOpening = 1;
                                ped->Say(0x3e, 0, 1.0f, 1, 0, 0);
                                started = true;
                            }
                        } else if (smell < 300) {
                            if (RequestPlayerConversation(ped)) {
                                gPedToPlayerPositiveOpening = 0;
                                ped->Say(0x35, 0, 1.0f, 1, 0, 0);
                                started = true;
                            }
                        }
                        break;
                    }
                    case 6: {
                        if (!((CPed*)FindPlayerPed(-1))->GetPlayerData()->m_pPedClothesDesc->HasVisibleTattoo())
                            break;
                        int tattoo = RandomRange(0, 1000);
                        if (tattoo > 700) {
                            if (RequestPlayerConversation(ped)) {
                                gPedToPlayerPositiveOpening = 1;
                                ped->Say(0x3f, 0, 1.0f, 1, 0, 0);
                                started = true;
                            }
                        } else if (tattoo < 300) {
                            if (RequestPlayerConversation(ped)) {
                                gPedToPlayerPositiveOpening = 0;
                                ped->Say(0x36, 0, 1.0f, 1, 0, 0);
                                started = true;
                            }
                        }
                        break;
                    }
                    case 7: {
                        if (gWind < 0.1f) {
                            if (gClockHours < 7 || gClockHours > 19)
                                break;
                            if (RequestPlayerConversation(ped)) {
                                gPedToPlayerPositiveOpening = 1;
                                ped->Say(0x40, 0, 1.0f, 1, 0, 0);
                                started = true;
                            }
                        } else if (gWind > 0.5f) {
                            if (RequestPlayerConversation(ped)) {
                                gPedToPlayerPositiveOpening = 0;
                                ped->Say(0x37, 0, 1.0f, 1, 0, 0);
                                started = true;
                            }
                        }
                        break;
                    }
                    case 8:
                        if (RequestPlayerConversation(ped)) {
                            ped->Say(0xfb, 0, 1.0f, 1, 0, 0);
                            gPedToPlayerPositiveOpening = 1;
                            started = true;
                        }
                        break;
                    case 9:
                        if (RequestPlayerConversation(ped)) {
                            ped->Say(0xfc, 0, 1.0f, 1, 0, 0);
                            gPedToPlayerPositiveOpening = 1;
                            started = true;
                        }
                        break;
                }
                if (started) {
                    gPedToPlayerConversationState = 1;
                    gConversationPartner = ped;
                    ped->RegisterReference(&gConversationPartner);
                    gTimeOfLastPlayerConversation = gTimeMs;
                    gPedToPlayerStartTime = gTimeMs;
                    ped->DisableSpeech(0);
                    gIkMgr.LookAt("Ped2Pl_Conversation", ped, player, 100000, 5, 0, 0, 0.25f, 500, 8, 0);
                    gIkMgr.LookAt("Ped2Pl_ConversationP", player, ped, 100000, 5, 0, 0, 0.25f, 500, 8, 0);
                    return;
                }
                if ((rand() & 0xfff) == 3) {
                    ped->Say(0x58, 0, 1.0f, 0, 0, 0);
                    return;
                }
            }
            return;
        }
        case 1: {
            if (!gConversationPartner) {
                gPedToPlayerConversationState = 0;
                ReleasePlayerConversation();
                if (gIkMgr.IsLooking(player))
                    gIkMgr.AbortLookAt(player, 0xfa);
                return;
            }
            if (gTimeMs > (unsigned)gPedToPlayerStartTime + 4000) {
                gPedToPlayerConversationState = 0;
                ReleasePlayerConversation();
                ((CPed*)gConversationPartner)->EnableSpeech();
                if (gIkMgr.IsLooking(player))
                    gIkMgr.AbortLookAt(player, 0xfa);
                if (!gIkMgr.IsLooking((CPed*)gConversationPartner))
                    return;
                gIkMgr.AbortLookAt((CPed*)gConversationPartner, 0xfa);
                if (gPedToPlayerPositiveOpening)
                    ((CPed*)gConversationPartner)->Say(0x38, 0, 1.0f, 0, 0, 0);
                return;
            }
            if (CPad::GetPad(0)->ConversationYesJustDown()) { // the player answers yes
                if (gPedToPlayerPositiveOpening) {
                    switch (gPedToPlayerTopic) {
                        case 0:
                            player->Say(0x81, 0, 1.0f, 1, 0, 0);
                            break;
                        case 1:
                            player->Say(0x82, 0, 1.0f, 1, 0, 0);
                            break;
                        case 2:
                            player->Say(0x86, 0, 1.0f, 1, 0, 0);
                            break;
                        case 3:
                            player->Say(0x89, 0, 1.0f, 1, 0, 0);
                            break;
                        case 4:
                            player->Say(0x8a, 0, 1.0f, 1, 0, 0);
                            break;
                        case 5:
                            player->Say(0x8b, 0, 1.0f, 1, 0, 0);
                            break;
                        case 6:
                            player->Say(0x8c, 0, 1.0f, 1, 0, 0);
                            break;
                        case 7:
                            player->Say(0xea, 0, 1.0f, 1, 0, 0);
                            break;
                        case 8:
                            player->Say(0xec, 0, 1.0f, 1, 0, 0);
                            if (RandomRange(0, 100) < 75) {
                                CTaskComplexSequence* seq = new CTaskComplexSequence();
                                seq->AddTask(new CTaskSimpleStandStill(2000, false, false, 8.0f));
                                seq->AddTask(new CTaskComplexKillPedOnFoot(player, -1, 0, 0, 0, 0));
                                CEventScriptCommand ev(3, seq, false);
                                ((CPed*)gConversationPartner)->GetIntelligence()->GetEventGroup()->Add(&ev, 0);
                            }
                            EndPedToPlayerConversation();
                            return;
                        case 9:
                            player->Say(0x6b, 0, 1.0f, 1, 0, 0);
                            if (RandomRange(0, 100) < 75) {
                                CTaskComplexSequence* seq = new CTaskComplexSequence();
                                seq->AddTask(new CTaskSimpleStandStill(2000, false, false, 8.0f));
                                seq->AddTask(new CTaskComplexKillPedOnFoot(player, -1, 0, 0, 0, 0));
                                CEventScriptCommand ev(3, seq, false);
                                ((CPed*)gConversationPartner)->GetIntelligence()->GetEventGroup()->Add(&ev, 0);
                            }
                            EndPedToPlayerConversation();
                            return;
                    }
                } else {
                    if ((unsigned char)IsPedTypeFemale(((CPed*)gConversationPartner)->GetPedType()))
                        player->Say(0x83, 0, 1.0f, 1, 0, 0);
                    else
                        player->Say(0x84, 0, 1.0f, 1, 0, 0);
                }
                gPedToPlayerConversationState = 3;
                gPedToPlayerStartTime = gTimeMs;
                return;
            }
            if (!CPad::GetPad(0)->ConversationNoJustDown()) // nor no
                return;
            if (gPedToPlayerPositiveOpening) {
                switch (gPedToPlayerTopic) {
                    case 8:
                        player->Say(0xeb, 0, 1.0f, 1, 0, 0);
                        EndPedToPlayerConversation();
                        return;
                    case 9:
                        player->Say(0x6a, 0, 1.0f, 1, 0, 0);
                        EndPedToPlayerConversation();
                        return;
                }
                if ((unsigned char)IsPedTypeFemale(((CPed*)gConversationPartner)->GetPedType()))
                    player->Say(0x83, 0, 1.0f, 1, 0, 0);
                else
                    player->Say(0x84, 0, 1.0f, 1, 0, 0);
                gPedToPlayerConversationState = 2;
                gPedToPlayerStartTime = gTimeMs;
                return;
            }
            if ((unsigned char)IsPedTypeFemale(((CPed*)gConversationPartner)->GetPedType()))
                player->Say(0x87, 0, 1.0f, 1, 0, 0);
            else
                player->Say(0x88, 0, 1.0f, 1, 0, 0);
            if (((CPed*)gConversationPartner)->GetPedType() != 8 && RandomRange(0, 100) < 40) {
                CTaskComplexSequence* seq = new CTaskComplexSequence();
                seq->AddTask(new CTaskSimpleStandStill(2000, false, false, 8.0f));
                seq->AddTask(new CTaskComplexKillPedOnFoot(player, -1, 0, 0, 0, 0));
                CEventScriptCommand ev(3, seq, false);
                ((CPed*)gConversationPartner)->GetIntelligence()->GetEventGroup()->Add(&ev, 0);
            }
            gPedToPlayerConversationState = 3;
            gPedToPlayerStartTime = gTimeMs;
            return;
        }
        case 2:
            if (!gConversationPartner) {
                gPedToPlayerConversationState = 0;
                ReleasePlayerConversation();
                if (gIkMgr.IsLooking(player))
                    gIkMgr.AbortLookAt(player, 0xfa);
                return;
            }
            if (gTimeMs <= (unsigned)gPedToPlayerStartTime + 3000 || ((CPed*)gConversationPartner)->IsSpeaking())
                return;
            ((CPed*)gConversationPartner)->Say(0x85, 0, 1.0f, 1, 0, 0);
            gPedToPlayerConversationState = 3;
            gPedToPlayerStartTime = gTimeMs;
            return;
        case 3:
            if (gTimeMs <= (unsigned)gPedToPlayerStartTime + 2500 && gConversationPartner)
                return;
            EndPedToPlayerConversation();
            return;
        default:
            return;
    }
}

// a conversation (ped +8, node +4, timers +0xc / +0x10, status +0x14, active +0x18, silent +0x19): the
// node's line, then after 400 ms the player's yes / no picks the next node
// 0x43e860
void CConversationForPed::Update() {
    int& node = currentNode;
    CPed* ped = this->ped;
    unsigned& t = lastChange;
    unsigned& last = lastTimeClose;
    int& status = this->status;
    if (!ped || !enabled || !IsPlayerInPositionForConversation(0)) {
        status = 0;
        return;
    }
    if (gTimeMs > last + 10000 || (status == 1 && (gTimeMs > t + 4000 || CPad::GetPad(0)->ConversationNoJustDown() || CPad::GetPad(0)->ConversationYesJustDown()))) {
        // say the node
        if (!suppressSubtitles) {
            ClearScriptTimers();
            PrintMessage(gText.Get(gConversationNodes[node].name), 4000, 1, 1);
        }
        int sp = gConversationNodes[node].speech;
        if (sp > 0)
            this->ped->Say((short)sp, 0, 1.0f, 0, 0, 0);
        if (gConversationNodes[node].speech < 0)
            AwkwardSay(-gConversationNodes[node].speech, this->ped);
        status = 2;
        t = gTimeMs;
    } else if (t + 400 < gTimeMs && (status == 2 || status == 3 || status == 0)) {
        bool no = CPad::GetPad(0)->ConversationNoJustDown() && gConversationNodes[node].no >= 0;
        if (!no && !(CPad::GetPad(0)->ConversationYesJustDown() && gConversationNodes[node].yes >= 0))
            goto end;
        if (!suppressSubtitles) {
            ClearScriptTimers();
            const char* s = gConversationNodes[node].name;
            char* d = gStatNameBuf;
            char c;
            do {
                c = *s;
                *d = c;
                ++s;
                ++d;
            } while (c != 0);
            d = gStatNameBuf;
            while (*d) ++d;
            *(unsigned short*)d = no ? gNoSuffixWord : gYesSuffixWord; // sic: "N" / "Y" word, NUL included
            PrintMessage(gText.Get(gStatNameBuf), 4000, 3, 1);
        }
        int sp = no ? gConversationNodes[node].noSpeech : gConversationNodes[node].yesSpeech;
        if (sp > 0)
            ((CPed*)FindPlayerPed(-1))->Say((short)sp, 0, 1.0f, 0, 0, 0);
        sp = no ? gConversationNodes[node].noSpeech : gConversationNodes[node].yesSpeech;
        if (sp < 0)
            AwkwardSay(-sp, (CPed*)FindPlayerPed(-1));
        char silent = suppressSubtitles;
        node = no ? gConversationNodes[node].no : gConversationNodes[node].yes;
        t = gTimeMs;
        if (!silent)
            PrintMessageNow(gText.Get(gConversationNodes[node].name), 4000, 1, 1);
        status = 1;
    }
end:
    last = gTimeMs;
    if (status == 2 && t + 4000 < gTimeMs)
        status = 3;
}

// state 1 waits for 0x513440 (then 0x513450, state 2), state 2 for 0x513460; otherwise every record updates
// 0x43ec60
void UpdateRecords() {
    switch (gAwkwardSayStatus) {
        case 1:
            if (AudioEngine.GetMissionAudioLoadingStatus(0) == 1) {
                AudioEngine.PlayLoadedMissionAudio(0);
                gAwkwardSayStatus = 2;
            }
            return;
        case 2:
            if (!AudioEngine.IsMissionAudioSampleFinished(0))
                return;
            gAwkwardSayStatus = 0;
    }
    // Signed address comparison reproduces retail's JL at the end of the scan.
    for (CConversationForPed* r = gConversations; (intptr_t)r < (intptr_t)(gConversations + 14); r++)
        r->Update();
}

// 0x43ece0
float RayIntersectionParameter(float px, float py, float dx, float dy, float qx, float qy, float ex, float ey) {
    if ((float)(dx * ey - dy * ex) == 0.0f) {
        return -1.0f;
    }
    return (float)(-(float)(ey * (px - qx) - ex * (py - qy)) / (float)(dx * ey - dy * ex));
}

// an eased progress along a period: out = (1 - cos(pi t / T)) / 2; returns the position mixing a linear
// ramp and a sine (weight w); T below 1e-5 gives out 0.5 and 0
// 0x43ed50
float EasedProgress(float t, float T, float w, float* out) {
    if (T < 1.0e-5f) {
        *out = 0.5f;
        return 0.0f;
    }
    float c = cos((t / T * PI));
    *out = 0.5 - c * 0.5;
    float s = sin((t * TWO_PI / T));
    double k = T / TWO_PI * w * s;
    T = (float)(((1.0f - (w + w)) + 1.0f) * 0.5); // sic: the parameter is reused for the linear weight
    return k + T * t;
}


// a closeness score of q to the ray from p along d (2D): 1/3 behind, by the off-line distance relative
// to |q - p| above 0.7 alignment, else from the alignment
// 0x43ee00
float PathAlignmentScore(const float* q, const float* p, float ax, float ay, float dx, float dy) {
    float dot = dx * ax + dy * ay;
    if (dot <= 0.0f)
        return 0.33333331f;
    if (dot > 0.7f) {
        float off = DistToLine2D(p[0], p[1], dx, dy, q[0], q[1]);
        CVector delta(q[0] - p[0], q[1] - p[1], 0.0f);
        float len = sqrt(delta.y * delta.y + delta.x * delta.x);
        float r = off / len;
        return r * 0.3333333134651184;
    }
    return (1.0 - dot / 0.699999988079071) * 0.3333333134651184;
}

// the length of a path from p (direction a) to q (direction d): with both ray crossing parameters positive
// the two legs plus twice their shorter part (at most 5); else the straight distance stretched by the
// closeness score of 0x43ee00
// 0x43ef00
float PathLengthEstimate(const float* p, const float* q, float ax, float ay, float dx, float dy) {
    float score = PathAlignmentScore(p, q, ax, ay, dx, dy);
    float den = dy * ax - dx * ay;
    float t1 = den == 0.0f ? -1.0f : -((p[0] - q[0]) * dy - (p[1] - q[1]) * dx) / den;
    den = -dx * ay - -dy * ax;
    float t2 = den == 0.0f ? -1.0f : -((q[0] - p[0]) * ay - (q[1] - p[1]) * ax) / den;
    float a, b, c;
    if (t1 <= 0.0f || t2 <= 0.0f) {
        a = 0.0f;
        b = 0.0f;
        float ex = q[0] - p[0], ey = q[1] - p[1];
        float len = sqrt(ey * ey + ex * ex);
        c = len / (1.0f - score);
    } else {
        float m = t2;
        if (t1 < t2)
            m = t1;
        c = m;
        if (5.0 < m)
            c = 5.0f;
        b = t1 - c;
        a = t2 - c;
        c = c + c;
    }
    return a + b + c;
}

// position and speed at progress t (clamped to 0..1) along the path from a (direction da) to b (direction
// db) taking time ms: when both rays cross ahead, straight legs and a blended corner of at most 2 x 5 m;
// else the eased blend of the two rays over the straight distance
// 0x43f0b0
void PathPositionAndSpeed(const CVector* a, const CVector* b, const CVector* da, const CVector* db, float t,
                          int time, CVector* pos, CVector* speed) {
    if (!(t > 0.0f))
        t = 0.0f;
    else if (!(t < 1.0f))
        t = 1.0f;
    float score = PathAlignmentScore(&a->x, &b->x, da->x, da->y, db->x, db->y);
    float den = db->y * da->x - db->x * da->y;
    float t1 = den == 0.0f ? -1.0f : -((a->x - b->x) * db->y - (a->y - b->y) * db->x) / den;
    den = da->y * -db->x - da->x * -db->y;
    float t2 = -1.0f;
    if (den != 0.0f)
        t2 = -((b->x - a->x) * da->y - (b->y - a->y) * da->x) / den;
    float legA, legB, mid;
    if (t1 <= 0.0f || t2 <= 0.0f) {
        float dist = sqrt((a->y - b->y) * (a->y - b->y) + (a->x - b->x) * (a->x - b->x));
        float len = dist / (1.0f - score);
        float w;
        float s = EasedProgress(len * t, len, score, &w);
        float k = s - dist;
        float g = 1.0f - w;
        pos->x = (b->x + k * db->x) * w + g * (s * da->x + a->x);
        pos->y = (db->y * k + b->y) * w + (da->y * s + a->y) * g;
        pos->z = w * (b->z + k * db->z) + g * (a->z + da->z * s);
        legA = 0.0f;
        legB = 0.0f;
        mid = dist;
    } else {
        float m = t1 < t2 ? t1 : t2;
        if (5.0 < m)
            m = 5.0f;
        legA = t1 - m;
        legB = t2 - m;
        mid = m + m;
        float total = legB + legA + mid;
        float s = t * total;
        if (!(legA <= s)) {
            pos->x = s * da->x + a->x;
            pos->y = a->y + da->y * s;
            pos->z = a->z + s * da->z;
        } else if (legA + mid <= s) {
            s -= total;
            pos->x = b->x + s * db->x;
            pos->y = b->y + db->y * s;
            pos->z = b->z + s * db->z;
        } else {
            float u = (s - legA) / mid;
            float g = 1.0f - u;
            pos->x = ((b->x - db->x * legB) - db->x * g * m) * u + g * (u * da->x * m + da->x * legA + a->x);
            pos->y = ((b->y - db->y * legB) - db->y * g * m) * u + (da->y * u * m + a->y + da->y * legA) * g;
            pos->z = ((b->z - db->z * legB) - db->z * g * m) * u + g * (da->z * u * m + a->z + da->z * legA);
        }
    }
    float total = legB + mid + legA;
    float k = (float)0.0010000000474974513;
    speed->x = ((da->x * (1.0f - t) + db->x * t) * total) / ((float)time * k);
    speed->y = (total * (db->y * t + da->y * (1.0f - t))) / ((float)time * k);
    speed->z = 0.0f;
}

// 0x43f6b0
CRGBAOutOfLine::~CRGBAOutOfLine() {}

// name: Android CDarkel::Init (same body)
// 0x43f6f0
void InitDarkel() { CDarkel::Status = 0; } // CDarkel::Init (name from gta-reversed)
