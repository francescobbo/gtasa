// Boundary: unproven: named by content (entry/exit functions 0x440c00-0x443080 plus the CEventLeaderEntryExit overrides 0x4b9d80-0x4b9d90); kept verbatim as one unit.
// 0x4b9d80-0x4b9dc0: trivial virtual overrides
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include <math.h>
#include "Maths.h"
#include <new>
#include "DataGlobals.h"
#include <string.h>
#include "Event.h"
#include "Object.h"
#include "EventEditableResponse.h"
#include "events/EventClasses.h"
#include "AEAudioPlatform.h"
#include "AudioZones.h"
#include "PedGroup.h"
#include "EntryExit.h"
#include "EventGroup.h"
#include "Vector.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "PathFind.h"
#include "Camera.h"
#include "Text.h"
#include "InteriorMgr.h"
#include "Zone.h"
#include "GangFollowerOffsets.h"
#include "RwCamera.h"
#include "Pad.h"
#include "ControllerCameraDrafts.h"
#include "World.h"
#include "Task.h"
#include "Shadows.h"
#include "EntryExitManager.h"
#include "Clock.h"
#include "ColStore.h"
#include "GameFlags.h"
#include "Garages.h"
#include "HudMessages.h"
#include "IplStore.h"
#include "PedPopulation.h"
#include "Shopping.h"
#include "Streaming.h"
#include "TheScripts.h"
#include "TimeCycle.h"
#include "WaterLevel.h"
#include "Clothes.h"
#include "ColourSet.h"
#include "ScriptManager.h"

float g_914680 = 1.0f; // 0x914680
float g_914684 = 1.0f; // 0x914684
float g_914688 = 3.0f; // 0x914688
char g_9e2211; // 0x9e2211
CEntity* g_9e2298; // 0x9e2298
CEntryExit* gCurrentEntryExit; // 0x9e229c (the owner's type: EntryExitManager.cpp)
int gEntryExitState; // 0x9e22a4
char g_9e22c0[8]; // 0x9e22c0
float g_9e22c8; // 0x9e22c8
float g_9e22cc; // 0x9e22cc
float g_9e22d0; // 0x9e22d0
float g_9e22d4; // 0x9e22d4
float g_9e22e0; // 0x9e22e0
float g_9e22e4; // 0x9e22e4
float g_9e22e8; // 0x9e22e8
unsigned short g_9e22f0; // 0x9e22f0
unsigned char g_9e22f2; // 0x9e22f2
unsigned char g_9e22f3; // 0x9e22f3
CEntryExit* g_9e22f8; // 0x9e22f8
unsigned int g_9e22fc; // 0x9e22fc
extern void SetCamPositionForFixedMode(void* pos, void* look);                                                                                                            // 0x518640
extern void TakeControlNoEntity(void* pos, int a, int b);                                                                                                          // 0x519060
extern void RwCameraSetFarClipPlane(RwCamera* a, float b);                                                                                                                 // 0x822ab0

// This unit inlines the ctor (0x440cc0 is its out-of-line copy, in CEventLeaderEntryExit.cpp): it saw an inline definition.
inline CTaskSimpleUninterruptable::CTaskSimpleUninterruptable() {}

// 0x440c00
CEvent* CEventLeaderEntryExit::Clone() {
    return new CEventLeaderEntryExit(field_c);
}

// 0x4413c0
// a member of CEntryExit in the original (ecx = the entry, never read)
void __stdcall Func_4413c0(CPed* ped) {
    CEntity* ent = ped->GetHeldEntity();
    if (!ent) return;
    if ((ent->m_typeStatus & 7) != 4) return;
    if ((((CObject*)ent)->m_objectFlags & 0x2000) == 0) return;
    char state = ((CObject*)ent)->m_objectType;
    if (state != 2 && state != 6) {
        int val;
        if (gCurrentEntryExit->field_32 == 0) {
            val = 1;
            g_interiorMan.SetStealableObjectStolen(ent, val);
        } else {
            if (g_interiorMan.FindStealableObjectId(ent) != -1) {
                val = 0;
                g_interiorMan.SetStealableObjectStolen(ent, val);
            }
        }
    }
    ent->m_areaCode = (unsigned char)gCurrentEntryExit->field_32;
}

// 0x4414e0
int Func_4414e0(CVector* p1, CVector* p2) {
    if (TestSphereAgainstWorld(*p2, 0.35f, 0, true, true, true, true, true, false) == 0) {
        if (IsLineOfSightClear(p1, p2, 1, 1, 0, 1, 1, 0, 0) != 0) {
            return 1;
        }
    }
    return 0;
}

// 0x441550
void __stdcall Func_441550(CVector* outPos) {
    CVector pos;
    pos.x = gCurrentEntryExit->m_ExitPos[0];
    pos.y = gCurrentEntryExit->m_ExitPos[1];
    pos.z = gCurrentEntryExit->m_ExitPos[2];
    *outPos = pos;
    if (TestSphereAgainstWorld(pos, 0.35f, 0, true, true, true, true, true, false) == 0) {
        return;
    }
    for (int i = 0; i < 8; ++i) {
        float angle = i * PI * 2.0f * 0.125f;
        CVector p = *outPos;
        p.x = p.x + cosf(angle) * 1.25f;
        p.y = p.y + sinf(angle) * 1.25f;
        if (TestSphereAgainstWorld(p, 0.35f, 0, true, true, true, true, true, false) == 0 &&
            IsLineOfSightClear(outPos, &p, 1, 1, 0, 1, 1, 0, 0) != 0) {
            *outPos = p;
            return;
        }
    }
    for (int i = 0; i < 8; ++i) {
        float angle = i * PI * 2.0f * 0.125f;
        CVector p = *outPos;
        p.x = p.x + cosf(angle) * 2.0f;
        p.y = p.y + sinf(angle) * 2.0f;
        if (TestSphereAgainstWorld(p, 0.35f, 0, true, true, true, true, true, false) == 0 &&
            IsLineOfSightClear(outPos, &p, 1, 1, 0, 1, 1, 0, 0) != 0) {
            *outPos = p;
            return;
        }
    }
}

// 0x441b00
void Func_441b00(CEntryExit* entryExit) {
    int idx = FindEntryExit(entryExit->m_Name, 0, 4);
    if (idx != -1) {
        CEntryExit* slot;
        if (gEntryExits->flags[idx].free) {
            slot = 0;
        } else {
            slot = &gEntryExits->objects[idx];
        }
        entryExit->m_link = slot;
        if (slot->m_link == 0) {
            slot->m_link = entryExit;
        }  // sic: typed slot->m_link scores 81.9% vs 85.0%
        slot->m_TimeOn = 0;
        slot->m_TimeOff = 0x18;
    }
}

// (flag 0x1000)
// 0x441cc0
void EnableBurglaryHouses(bool flag) {
    gBurglaryHousesEnabled = flag;
    int i = gEntryExits->GetSize();
    while (i--) {
        CEntryExit* slot = gEntryExits->GetAt(i);
        if (slot && (slot->m_Flags & 0x1000)) {
            if (flag) {
                slot->m_Flags |= 0x4000;
            } else {
                slot->m_Flags &= ~0x4000;
            }
        }
    }
}

// 0x441d30
void __stdcall Func_441d30(CPed* ped) {
    int groupIdx = ped->m_playerData->m_nPlayerGroup;
    CPedGroupMembership* rec = &gPedGroups[groupIdx].membership; // membership of the group (+8 in CPedGroup, stride 0x2d4)
    if (gPedGroupActive[groupIdx] == 0 || rec->IsLeader(ped) == 0) {
        return;
    }
    int posIdx = 0;
    for (int i = 0; i < 7; ++i) {
        CPed* member = rec->GetMember(i);
        if (member != 0 && member != ped && posIdx < 8) {
            CVector target;
            bool found = false;
            for (int attempt = 0; attempt < 3; ++attempt) {
                const int slot = posIdx + attempt;
                if (slot >= 8) {
                    return;
                }
                float ox = gGangFollowerOffsets.xy[slot * 2];
                float oy = gGangFollowerOffsets.xy[slot * 2 + 1];
                CVector* basePos = ped->GetPosition();
                target.x = basePos->x + ox;
                target.y = basePos->y + oy;
                target.z = basePos->z + 0.0;
                CVector* p = ped->GetPosition();
                if (Func_4414e0(p, &target) != 0) {
                    posIdx += attempt + 1;
                    found = true;
                    break;
                }
            }
            if (!found) {
                return;
            }
            CVector* memberPos = (member->m_matrix == 0) ? member->m_placement.GetPos() : &member->m_matrix->pos;
            CVector* leaderPos = ped->GetPosition();
            float dx = leaderPos->x - memberPos->x;
            float dy = leaderPos->y - memberPos->y;
            CVector diffv = CVector(dx, dy, 0.0f);
            diffv.Normalise();
            float heading = GetRadianAngleBetweenPoints(diffv.x, diffv.y, 0.0f, 0.0f);
            heading = LimitAngle(heading);
            member->Teleport(target, 0); // vtable slot 14 (0x38) is CPed::Teleport
            member->m_intelligence->FlushImmediately(false);
            member->m_fCurrentRotation = heading;
            member->m_fAimingRotation = heading;
            if (member->m_matrix == 0) {
                member->m_placement.heading = heading;
            } else {
                member->m_matrix->SetRotateZOnly(heading);
            }
            member->m_areaCode = ped->m_areaCode;
            member->m_pEnex = ped->m_pEnex;
        }
    }
}

// 0x442170
CEntity* CEntryExitManager::FindNearestDoor(CEntryExit* ee, float radius) {
    float bestDist = radius;
    CVector center;
    center.x = (ee->m_entranceRect.right + ee->m_entranceRect.left) * 0.5;
    center.y = (ee->m_entranceRect.top + ee->m_entranceRect.bottom) * 0.5;
    center.z = ee->m_entranceZ;
    CEntity* entities[100];
    CEntity* best = 0;
    short count;
    FindObjectsByPositionInRange(&center, radius, false, &count, 100, entities, false, false, false, true, false);
    while (count != 0) {
        --count;
        CEntity* ce = entities[count];
        // the original reads the byte at +0x40, m_physicalFlags' low byte (bit 5)
        if ((((CPhysical*)ce)->m_physicalFlags & 0x20) != 0) {
            CVector* pos = ce->m_matrix ? &ce->m_matrix->pos : ce->m_placement.GetPos();
            CVector d = center - *pos;
            float dist = d.Magnitude();
            if (dist < bestDist) {
                bestDist = dist;
                best = ce;
            }
        }
    }
    return best;
}

// 0x442280
ObjectPool<CEntryExit>* __fastcall Func_442280(ObjectPool<CEntryExit>* self, int /*edx*/, unsigned int count, int /*never read (ret 8)*/) {
    unsigned long long bytes = (unsigned long long)count * sizeof(CEntryExit);
    unsigned int allocSize = (bytes >> 32) ? 0xffffffffu : (unsigned int)bytes;
    self->objects = (CEntryExit*)operator new[](allocSize);
    self->flags = (PoolFlags*)operator new[](count);
    self->ownsArrays = true;
    self->size = count;
    self->firstFree = -1;
    for (int i = 0; i < (int)count; ++i) {
        // |= 0x80 then &= 0x80 on the flag byte: free bit set, id bits cleared
        self->flags[i].free = 1;
        self->flags[i].id = 0;
    }
    return self;
}

// 0x442910
void Func_442910(CEntryExit* entryExit) {
    if ((g_9e22fc & 1) == 0) {
        g_9e22fc |= 1;
        g_9e22c8 = 1000000.0f;
        g_9e22d4 = 1000000.0f;
        g_9e22d0 = -1000000.0f;
        g_9e22cc = -1000000.0f;
    }
    if (gEntryExitActive == 0) {
        gEntryExitStackPosn = 0;
        CVector pos;
        FindPlayerCoors(&pos, 0);
        g_9e22e0 = pos.x;
        g_9e22e4 = pos.y;
        g_9e22e8 = pos.z;
        gCurrentEntryExit = entryExit;
        g_9e2298 = 0;
        g_9e2211 = 1;
        g_9e22f2 = (unsigned char)gCurrArea;
        g_9e22f3 = 0;
        strncpy(g_9e22c0, entryExit->m_Name, 7);
        g_9e22f0 = 0x4002;
        if ((entryExit->m_Flags & 8) != 0) {
            g_9e22f0 = 0x4012;
        }
        entryExit->m_link = (CEntryExit*)g_9e22c0; // sic: the link holds the text buffer's address (not an entry)
        g_9e22f8 = entryExit;
        gEntryExitActive = (CEntryExit*)g_9e22c0;
    }
}

// 0x442a00
void Func_442a00(void* arg) {
    int idx = FindEntryExit((const char*)arg, 0, 4);
    if (idx != -1) {
        CEntryExit* slot;
        if (gEntryExits->flags[idx].free) {
            slot = 0;
        } else {
            slot = &gEntryExits->objects[idx];
        }
        Func_442910(slot);
    }
}

// 0x442b40
bool CEntryExit::TransitionStarted(CPed* pd) {
    if ((this->m_Flags & 0x4000) == 0 || gEntryExitState != 0 ||
        GetIsTimeInRange(this->m_TimeOn, this->m_TimeOff) == 0) {
        return false;
    }
    if ((pd->m_nPedFlags & 0x100) == 0) {
        if ((this->m_Flags & 0x800) != 0) {
            return false;
        }
    } else {
        CVehicle* veh = pd->m_pVehicle;
        int vehType = veh->m_nVehicleType;
        if (vehType != 0 && vehType != 9) {
            return false;
        }
        if ((veh->m_pHandlingData[0xcc] & 8) != 0) {
            return false;
        }
        if ((this->m_Flags & 0x20) == 0 && vehType == 0) {
            return false;
        }
        if ((this->m_Flags & 0x40) == 0 && vehType == 9) {
            return false;
        }
    }
    gCurrentEntryExit = this->m_link;
    CEntryExit* target = this;
    if (gCurrentEntryExit != 0) {
        gCurrentEntryExit->m_link = this;
        target = gCurrentEntryExit;
    }
    gCurrentEntryExit = target;
    float center[3];
    center[0] = (this->m_entranceRect.right + this->m_entranceRect.left) * 0.5;
    center[1] = (this->m_entranceRect.top + this->m_entranceRect.bottom) * 0.5;
    center[2] = this->m_entranceZ;
    float diff[3];
    diff[0] = gCurrentEntryExit->m_ExitPos[0] - center[0];
    diff[1] = gCurrentEntryExit->m_ExitPos[1] - center[1];
    diff[2] = gCurrentEntryExit->m_ExitPos[2] - center[2];
    if (pd->CanPlayerStartMission() == 0) {
        return false;
    }
    this->m_Flags |= 0x2000;
    g_9e2298 = 0;
    pd->m_nThirdPedFlags &= 0xfbffffffu;
    if ((this->m_Flags & 0x202) == 0 && (pd->m_nPedFlags & 0x100) == 0) {
        g_9e2211 = (10.0f < ((CVector*)diff)->Magnitude()) ? 1 : 0;
        ((CVector*)diff)->Normalise();
        CEntity* ent = CEntryExitManager::FindNearestDoor(this, 10.0f);
        if (ent != 0) {
            CTask* task = new CTaskComplexGotoDoorAndOpen((CEntity*)(intptr_t)ent);
            CEventScriptCommand ev(3, task, false);
            pd->GetIntelligence()->GetEventGroup()->Add(&ev, false);
            float* entPos = (ent->m_matrix == 0) ? &ent->m_placement.x : &ent->m_matrix->pos.x;
            diff[0] = entPos[0] - center[0];
            diff[1] = entPos[1] - center[1];
            diff[2] = 0.0f;
            g_9e2298 = ent;
            ((CVector*)diff)->Normalise();
        } else {
            if (g_9e2211 != 0) {
                this->m_Flags |= 2;
                return true;
            }
            float dest[3];
            dest[0] = diff[0] * 4.0 + center[0];
            dest[1] = center[1] + diff[1] * 4.0;
            dest[2] = center[2] + 4.0 * diff[2];
            CTask* task = new CTaskComplexGotoDoorAndOpen((CVector*)center, (CVector*)dest);
            CEventScriptCommand ev(3, task, false);
            pd->GetIntelligence()->GetEventGroup()->Add(&ev, false);
        }
        float camPos[3];
        camPos[0] = center[0] - g_914688 * diff[0];
        camPos[1] = center[1] - diff[1] * g_914688;
        camPos[2] = (center[2] - diff[2] * g_914688) + g_914684;
        float lookAt[3];
        lookAt[0] = g_914680 * diff[0] + center[0];
        lookAt[1] = g_914680 * diff[1] + center[1];
        lookAt[2] = center[2] + g_914680 * diff[2];
        float zero[3] = {0.0f, 0.0f, 0.0f};
        gCamera.SetCamPositionForFixedMode(camPos, zero);
        gCamera.TakeControlNoEntity((CVector*)lookAt, 2, 1);
    } else {
        if (10.0f < ((CVector*)diff)->Magnitude()) {
            g_9e2211 = 1;
        }
    }
    CPad* playerInfo = CPad::GetPad(0);
    playerInfo->DisablePlayerControls |= 8;
    if ((pd->m_nPedFlags & 0x100) == 0) {
        CTask* task = new CTaskSimpleUninterruptable();
        CEventScriptCommand ev2(3, task, false);
        pd->GetIntelligence()->GetEventGroup()->Add(&ev2, false);
    }
    return true;
}

// 0x443080
bool CEntryExit::TransitionFinished(CPed* ped) {
    float destPos[3];
    destPos[0] = gCurrentEntryExit->m_ExitPos[0];
    destPos[1] = gCurrentEntryExit->m_ExitPos[1];
    destPos[2] = gCurrentEntryExit->m_ExitPos[2];
    CEntity* playerVeh = ped->GetHeldEntity();
    if (playerVeh != 0) {
        playerVeh->m_areaCode = (unsigned char)gCurrentEntryExit->field_32;
    }
    char* textKey = m_Name; // 0x441080 returns the object itself as the text key
    if ((this->m_Flags & 0x202) == 0 && (ped->m_nPedFlags & 0x100u) == 0) {
        AddCollisionNeededAtPosn((CVector*)destPos);
        SetIplExtraPos((CVector*)destPos);
        if (g_9e2211 != 0) {
            gLoadingPriority = 0;
            AddModelsToRequestList(destPos, 0x20);
            gCurrentEntryExit->RequestObjectsInFrustum();
            gPaths.SetPathsNeededAtPosition(destPos);
        }
        if (gEntryExitState == 0) {
            Func_441770();
            gEntryExitState = 1;
            gCurrArea = (unsigned char)gCurrentEntryExit->field_32;
            CPedGroup* h = FindPedGroupOf(ped);
            if (h == 0) {
                return false;
            }
            // `new CEventLeaderEntryExit(ped)` is the original's form (EH state around the ctor) but scores lower here for now
            void* ev = CEvent::operator new(sizeof(CEventLeaderEntryExit));
            if (ev) {
                ::new (ev) CEventLeaderEntryExit(ped);
            }
            CEventGroupEvent evg(ped, (CEvent*)ev);
            h->intel.AddEvent(&evg);
            return false;
        }
        if (gEntryExitState != 1) {
            if (gEntryExitState == 2) {
                if (gCamera.GetFading() != 0) {
                    return false;
                }
                gEntryExitState = 3;
            }
            goto finish_transition;
        }
        CTask* task = ped->m_intelligence->m_TaskMgr.primary[3];
        if (task == 0 || task->GetTaskType() != 0x3a4) {
            gCamera.SetFadeColour(0, 0, 0);
            gCamera.Fade(1.0f, 0);
            gEntryExitState = 2;
        }
        textKey = this->GetEntryExitToDisplayNameOf();
    } else {
        if (gEntryExitState != 0) {
            if (gEntryExitState == 2) {
                if (gCamera.GetFading() != 0) {
                    return false;
                }
                gEntryExitState = 3;
                return false;
            }
            gCurrArea = (unsigned char)gCurrentEntryExit->field_32;
            gNumVisibleEntryExitEntities = 0;
            goto finish_transition;
        }
        gCamera.SetFadeColour(0, 0, 0);
        gCamera.Fade(0.5f, 0);
        gEntryExitState = 2;
        CPedGroup* h = FindPedGroupOf(ped);
        if (h != 0) {
            // `new CEventLeaderEntryExit(ped)` is the original's form (EH state around the ctor) but scores lower here for now
            void* ev = CEvent::operator new(sizeof(CEventLeaderEntryExit));
            if (ev) {
                ::new (ev) CEventLeaderEntryExit(ped);
            }
            CEventGroupEvent evg(ped, (CEvent*)ev);
            h->intel.AddEvent(&evg);
        }
        if (gCurrentEntryExit->field_32 == 0 || this->m_Name[0] == 0) {
            return false;
        }
        // the original indexes the entry/exit stack at 0x9e2200 as [n + 0x9e21fc] / [n + 0x9e21f8] (= [n-1] / [n-2])
        if (this->field_32 != 0 && gEntryExitStackPosn > 1 && gEntryExitStack[gEntryExitStackPosn - 1] == gCurrentEntryExit) {
            textKey = gEntryExitStack[gEntryExitStackPosn - 2]->m_Name; // the text key is the entry's name (+0)
        }
    }
    if (textKey != 0) {
        const char* txt = gText.Get(textKey);
        SetZoneName(txt, 1);
    }
    return false;

finish_transition:
    ped->m_areaCode = (unsigned char)gCurrArea;
    if (ped->m_pVehicle != 0 && (ped->m_nPedFlags & 0x100u) != 0) {
        ped->m_pVehicle->m_areaCode = (unsigned char)gCurrArea;
    }
    ped->m_pEnex = (gCurrArea != 0) ? this : 0;
    Func_440e00(this);
    ped->m_nThirdPedFlags |= 0x4000000;
    CPad* playerInfo = CPad::GetPad(0);
    playerInfo->DisablePlayerControls &= 0xfff7;
    Func_5bc2b0(ped);
    if ((this->m_Flags & 0x200) != 0) {
        gCurrentEntryExit->m_Flags &= 0xdfff;
        return true;
    }
    gCamera.SetPosnV((CVector*)destPos);
    gCamera.RestoreWithJumpCut();
    CAudioZones::Update(true, CVector(destPos[0], destPos[1], destPos[2]));
    FindNearestWaterAndItsFlow();
    Func_44d3c0();
    ResetAreaCodeForVisibleObjects();
    g_interiorMan.SetEntryExitPtr(this);
    RemoveAllRandomPeds();
    this->RequestAmbientPeds();
    LoadAllRequestedModels(0);
    SuspendCounter();
    if (gCurrArea == 0) {
        RwCameraSetFarClipPlane(gCamera.m_pRwCamera, Func_57a4c0(*(CVector*)destPos));
    }
    gCurrentEntryExit->RequestObjectsInFrustum();
    StreamingLoadScene(destPos);
    LoadAllRequestedModels(0);
    this->Func_4412c0(destPos);
    if (g_interiorMan.Update()) {
        SetPopulationEnabled(0);
        StreamingLoadScene(destPos);
        SetPopulationEnabled(1);
    }
    ResumeCounter();
    ClearStreamingFlags(0x20);
    if (gCurrentEntryExit->m_SkyColor == 0) {
        Func_578940(0);
    } else {
        Func_5788f0(gCurrentEntryExit->m_SkyColor - 1, 0);
    }
    Func_746350(gCurrentEntryExit->m_Flags & 1);
    if ((ped->m_nPedFlags & 0x100u) == 0) {
        Func_441550((CVector*)destPos);
        CVector pedAt = CVector(destPos[0], destPos[1], destPos[2]);
        ped->Teleport(pedAt, 0);
        float heading = gCurrentEntryExit->m_ExitAngle * 3.1415927410125732 / 180.0;
        ped->m_fCurrentRotation = heading;
        ped->m_fAimingRotation = heading;
        if (ped->m_matrix == 0) {
            ped->m_placement.heading = heading;
        } else {
            ped->m_matrix->SetRotateZOnly(heading);
        }
    } else {
        CVehicle* veh = ped->m_pVehicle;
        float z = veh->GetHeightAboveRoad() + (destPos[2] - 1.0); // vtable slot 53 (0xd4)
        CVector vehAt = CVector(destPos[0], destPos[1], z);
        veh->Teleport(vehAt, 0);
        float heading = gCurrentEntryExit->m_ExitAngle * 3.1415927410125732 / 180.0;
        if (veh->m_matrix == 0) {
            veh->m_placement.heading = heading;
        } else {
            veh->m_matrix->SetRotateZOnly(heading);
        }
    }
    gCamera.Fade(1.0f, 1);
    void* pedPos = (ped->m_matrix == 0) ? (void*)&ped->m_placement : (void*)&ped->m_matrix->pos;
    ClearSpaceForMissionEntity((const CVector*)pedPos, ped);
    if ((gCurrentEntryExit->m_Flags & 0x10) == 0) {
        if ((gCurrentEntryExit->m_Flags & 8) != 0) {
            LoadShop(m_Name);
            if (this->m_link != 0) {
                this->m_Flags |= 0x10;
            }
        }
    } else {
        RemoveLoadedShopPrices();
    }
    CreatePopulationAround();
    ProcessScripts();
    if ((gCurrentEntryExit->m_Flags & 0x100) != 0) {
        Func_441d30(ped);
    }
    Func_4413c0(ped);
    gCurrentEntryExit->m_Flags &= 0xdfff;
    if ((gCurrentEntryExit->m_Flags & 0x8000) != 0) {
        RemoveEntryExit(((intptr_t)gCurrentEntryExit - (intptr_t)gEntryExits->objects) / (int)sizeof(CEntryExit));
    }
    ((CTaskComplexFacial*)ped->m_intelligence->m_TaskMgr.GetTaskSecondary(3))->StopAll();
    Func_54c2f0(1, true);

    return true;
}

// 0x4b9d80
bool CEventLeaderEntryExit::TakesPriorityOver(CEvent* other) { return true; }

// 0x4b9d90
bool CEventLeaderEntryExit::AffectsPedGroup(CPedGroup* group) {
    return field_c && group->membership.GetLeader() == field_c;
}
