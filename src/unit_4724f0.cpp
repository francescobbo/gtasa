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
#include "TheScriptsData.h"
#include "Task.h"
#include "MissionCleanup.h"
#include "PatrolRoute.h"
#include "BreakManager.h"
#include "PedIntelligence.h"
#include "Automobile.h"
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
extern int gScreenW, gScreenH;                             // 0xca3db0, 0xca3db4
// units.txt row 0x4724f0-0x4747b0 (exe bring-up). Placeholder names; fields by offset.

// script brains (0xb08648, 0x14 per brain: model / streamed script index +0, type +2, ...)
extern char gStreamedScriptLoaded[][0x14];    // 0x9dc9e8: streaming info of the script models
extern CPlayerInfo gPlayers[2];               // 0xc100d0
extern unsigned char gPlayerIndex;            // 0xc100bc
CVector* FindPlayerCoors_560f20(int player);  // 0x560f20
void RequestModel_408b00(int id, int flags);  // 0x408b00

// starts the brain script of an entity once its streamed script is in (else requests it); flag
// 0x100000 -> 0x200000 at +0x140 for type-1 brains
static __forceinline void StartBrain_472(char type, char* e, unsigned char brain, unsigned flags) {
    if (type == 1)
        ((CObject*)e)->m_objectFlags = (flags & 0xffefffff) | 0x200000; // type 1 brains belong to objects
    int script = gBrains.m_aScriptForBrains[brain].m_StreamedScriptIndex;
    if (gStreamedScriptLoaded[script][0] == 1)
        gBrains.StartNewStreamedScriptBrain(brain, e, false);
    else
        RequestModel_408b00(script + 0x6676, 4);
}
void AddToWaitingForBrain(char* e, short brain); // 0x46fbc0
// starts (or, when its script is not loaded yet, requests and queues) brain `brain` for the entity; with
// check, only active brains and entities without a running / pending brain (peds +0x474 bits 23-24,
// objects +0x140 bits 20-21)
// 0x4724f0
void CBrains::StartOrRequestNewStreamedScriptBrain(unsigned char brain, char* e, char type, char check) {
    if (check) {
        if (!m_aScriptForBrains[brain].m_IsBrainActive)
            return;
        switch (type) {
            case 0:
            case 3: {
                if (((CPed*)e)->field_474 & 0x800000) // types 0 and 3: a ped
                    return;
                if (((CPed*)e)->field_474 & 0x1000000)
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
    if (gStreamedScriptLoaded[script][0] != 1) {
        RequestModel_408b00(script + 0x6676, 4);
        if ((type == 0 || (type > 2 && type < 5)) && check) {
            ((CPed*)e)->field_474 |= 0x1000000;
            ((CPed*)e)->field_794 = brain;
            AddToWaitingForBrain(e, brain);
        }
        return;
    }
    StartNewStreamedScriptBrain(brain, e, false);
}

// entities waiting for their script brain (peds: brain +0x794; objects: brain +0x168, mode in bits
// 20-21 of +0x140: 1 = when the player is in range, 2 = always)
// 0x472630
void CBrains::StartOrRequestNewStreamedScriptBrainWithThisName(const char* name, char* entity, char type) {
    short index = GetIndexOfScriptBrainWithThisName(name, type);
    if (index >= 0)
        StartOrRequestNewStreamedScriptBrain(index, entity, type, 1);
}

// 0x472670
void ProcessWaitingForScriptBrain() {
    if (!gPlayers[gPlayerIndex].m_ped)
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
                    StartBrain_472(type, ((char*)e), (unsigned char)((CPed*)e)->field_794, *(unsigned*)((char*)e + 0x140)); // sic: reads +0x140 of a ped too (unused by type 0 / 3)
                    break;
                case 1:
                case 4: {
                    unsigned flags = ((CObject*)e)->m_objectFlags;
                    unsigned mode = flags >> 20 & 3;
                    switch (mode) {
                        case 2:
                            StartBrain_472(type, ((char*)e), (unsigned char)((CObject*)e)->m_brainIndex, flags);
                            break;
                        case 1:
                            if (gBrains.IsObjectWithinBrainActivationRange(((char*)e), &player))
                                StartBrain_472(type, ((char*)e), (unsigned char)((CObject*)e)->m_brainIndex, flags);
                            break;
                    }
                    break;
                }
            }
        }
        w++;
    } while (--n);
}

int GetPedTypeBit(int pedType);                              // 0x6251d0
void SetPedRelationship(int how, int pedType, int otherBit); // 0x625890
void Func_5bc1d0(int ped, char keepFatMuscle);               // 0x5bc1d0 rebuilds the player clump from its clothes
void Func_462c70();                                          // 0x462c70
int Func_586840(const char* name, int type);                 // 0x586840 navigation zone index by name (type 2), -1
int GetActualBlipArrayIndex(int handle);                                 // 0x59f940 blip index of a handle, -1 when stale
int GetActualScriptThingIndex(int handle, unsigned char type);     // 0x488d00
CDecisionMakers* GetDecisionMakers();                        // 0x46d320
void* TaskNew(unsigned size);                                // 0x639c00
extern CPS2Keyboard g_c019a8_lb8;                  // 0xc019a8 (script commands 0x735 / 0x736; 0x567bf0 / 0x567c00 always false)
extern const char gUsedInScript_8a3808_lb8[];      // 0x8a3808 "Used in script..."
void Func_43cde0_lb8(char* ped);                   // 0x43cde0
void Func_43d3e0(int a);                           // 0x43d3e0
bool IsConversationAtNode(const char* name, char* ped); // 0x43d630
void Func_4a1850_lb8(const char* name); // 0x4a1850
void Func_4a1b80(char* name);           // 0x4a1b80
extern int g_b12038_lb8;                // 0xb12038
extern int g_b11b60[];                  // 0xb11b60
int Func_4a0cd0(int key);               // 0x4a0cd0
void Func_45f2b0(void* vehicle);               // 0x45f2b0
float FindGroundZFor2DCoord(float x, float y); // 0x5829f0
char* Func_582770(int model, CVector* pos, float radius, bool flat, bool buildings, bool vehicles, bool peds,
                  bool objects, bool dummies);                              // 0x582770
bool IsGlassModel(char* e);                                          // 0x46f6c0
void Func_739910(CEntity* e, float f, CVector speed, CVector point, int a); // 0x739910
extern float g_8bcd04_472;                                                  // 0x8bcd04
int Func_6758b0(CVehicle* veh, int i);                                      // 0x6758b0
void Func_407fb0(char a0); // 0x407fb0
void AddToListA_4705e0(int value); // 0x4705e0
void Func_46f800(int a0);          // 0x46f800
int Func_46f730();                 // 0x46f730
// commands 1800-1899; written lazily: a command not written yet stops at its original case label
// part 2 of commands 1800-1899 (0x734 .. 0x76b)
bool __stdcall Func_48edb0(int type, int a, int b, int c); // 0x48edb0
char* FindPedGroupOf(char* ped);                           // 0x6139f0 the ped's group (0 when none)
extern float g_8a3804_b2;                                  // 0x8a3804 start of the nearest-distance search
void Func_6253b0(int a, int b, int c);                     // 0x6253b0
extern int g_8ba7a8;             // 0x8ba7a8
extern float g_9484d4;           // 0x9484d4
extern const char g_8a37fc_b2[]; // 0x8a37fc
void* GetAnimation(const char* name, void* block);                        // 0x4de4f0
bool Func_4e0670(void* clump);                                                // 0x4e0670
void InitClumpAnimData(void* clump);                                          // 0x4e0da0
extern unsigned short gNumScriptRects_b2;                                     // 0xabc4cc
// 0x472860
char CRunningScript::ProcessCommands1800To1899(int command) {
    static const unsigned kCases_472860[100] = {
        // original case label of commands 1800.. (default 0x474606)
        0x47289c,
        0x4728e1,
        0x47296c,
        0x472987,
        0x4729f2,
        0x472a37,
        0x472a75,
        0x472acb,
        0x472b58,
        0x4728cc,
        0x4728cc,
        0x472c06,
        0x472d4d,
        0x472da6,
        0x472ddd,
        0x472ee8,
        0x4728cc,
        0x472f1f,
        0x472f3e,
        0x4728cc,
        0x4728cc,
        0x4728cc,
        0x472f9f,
        0x472fe5,
        0x4728cc,
        0x4728cc,
        0x4728cc,
        0x473025,
        0x473169,
        0x4728cc,
        0x4731c7,
        0x473273,
        0x4728cc,
        0x4732e6,
        0x473388,
        0x4733ec,
        0x47346d,
        0x47349b,
        0x47349b,
        0x4734a6,
        0x47351c,
        0x473562,
        0x4735ea,
        0x473605,
        0x47361f,
        0x473629,
        0x473652,
        0x473687,
        0x4728cc,
        0x4728cc,
        0x4728cc,
        0x4737d0,
        0x47380a,
        0x4728cc,
        0x47384f,
        0x4739cf,
        0x4728cc,
        0x473ba9,
        0x473bdf,
        0x473c09,
        0x4728cc,
        0x473c80,
        0x473cbf,
        0x473ced,
        0x4728cc,
        0x473d1b,
        0x473d30,
        0x473daf,
        0x473f15,
        0x473f86,
        0x473ff8,
        0x474034,
        0x474072,
        0x4740ac,
        0x474174,
        0x474606,
        0x474180,
        0x47418f,
        0x474606,
        0x474606,
        0x4728cc,
        0x4728cc,
        0x474264,
        0x47434b,
        0x474363,
        0x474391,
        0x4743ad,
        0x4743c9,
        0x4743e3,
        0x47440a,
        0x474432,
        0x474498,
        0x4728cc,
        0x4728cc,
        0x4728cc,
        0x47450f,
        0x474606,
        0x474606,
        0x47456c,
        0x4745bd,
    };
    switch (command) {
        case 0x734: // (0x46f730)
            Func_46f730();
            return 0;
        case 0x737: { // condition: ped (handle or <0: any ped) is doing the script task whose target is the object (handle or <0: any)
            CollectParameters(2);
            char* ped = 0;
            if (gScriptParams[0].iParam >= 0)
                ped = (char*)gPedPool->GetAtRef(gScriptParams[0].iParam);
            char* obj = 0;
            if (gScriptParams[1].iParam >= 0)
                obj = (char*)gObjectPool->GetAtRef(gScriptParams[1].iParam);
            char r = 0;
            if (ped) {
                intptr_t target = 0;
                if (((CPed*)ped)->GetIntelligence()->GetTaskHold(0)) {
                    CTaskSimpleHoldEntity* t = (CTaskSimpleHoldEntity*)((CPed*)ped)->GetIntelligence()->GetTaskHold(0);
                    if (t->SetPedPosition(ped))
                        target = (intptr_t)((CTaskSimpleHoldEntity*)((CPed*)ped)->GetIntelligence()->GetTaskHold(0))->m_pEntityToHold;
                }
                if (obj) {
                    if ((intptr_t)obj == target)
                        r = 1;
                } else if (target)
                    r = 1;
            } else {
                for (int n = gPedPool->size; n && !r;) {
                    n--;
                    CPed* p = gPedPool->GetAt(n);
                    if (!p)
                        continue;
                    intptr_t target = 0;
                    if (((CPed*)p)->GetIntelligence()->GetTaskHold(0)) {
                        CTaskSimpleHoldEntity* t = (CTaskSimpleHoldEntity*)((CPed*)p)->GetIntelligence()->GetTaskHold(0);
                        if (t->SetPedPosition(((char*)p)))
                            target = (intptr_t)((CTaskSimpleHoldEntity*)((CPed*)p)->GetIntelligence()->GetTaskHold(0))->m_pEntityToHold;
                    }
                    if (obj) {
                        if ((intptr_t)obj == target)
                            r = 1;
                    } else if (target)
                        r = 1;
                }
            }
            UpdateCompareFlag(r);
            return 0;
        }
        case 0x73c: { // vehicle (handle, component): 0x6f57d0 on its +0x5a0 (component + 5, constant, 1.0)
            CollectParameters(2);
            CVehiclePoolSlot* v = gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            ((CAutomobile*)v)->m_damageManager.ApplyDamage(((char*)v), gScriptParams[1].iParam + 5, g_8bcd04_472, 1.0f);
            return 0;
        }
        case 0x73f: { // random free ped in sphere (x, y, z, radius, 3 flags for 0x48edb0) -> nearest handle or -1; marks it as created by the script
            CollectParameters(7);
            float px = gScriptParams[0].fParam, py = gScriptParams[1].fParam, pz = gScriptParams[2].fParam;
            float r = gScriptParams[3].fParam;
            int found = -1;
            float best = g_8a3804_b2;
            for (int n = gPedPool->size; n;) {
                n--;
                CPed* p = gPedPool->GetAt(n);
                if (!p || (unsigned char)((char*)p)[0x484] != 1 || (p->m_flags & 0x800) || (((char*)p)[0x470] & 8))
                    continue;
                if (((CRunningScript*)this)->Func_469e00((CPed*)p))
                    continue;
                if (!Func_48edb0(p->m_pedType, gScriptParams[4].iParam, gScriptParams[5].iParam, gScriptParams[6].iParam))
                    continue;
                if (FindPedGroupOf(((char*)p)))
                    continue;
                float* q = p->m_matrix ? &p->m_matrix->pos.x : &p->m_placement.x;
                CVector d = {q[0] - px, q[1] - py, q[2] - pz};
                float dist = d.Magnitude();
                if (r > dist && best > dist) {
                    best = dist;
                    found = (((char*)p - ((char*)gPedPool->objects)) / 0x7c4 << 8) + ((unsigned char*)gPedPool->flags)[((char*)p - ((char*)gPedPool->objects)) / 0x7c4];
                }
            }
            if (found >= 0) {
                ((CPed*)(char*)gPedPool->GetAtRef(found))->SetCharCreatedBy(2);
                gPopulationCounts[0]++;
                if (missionCleanup)
                    MissionCleanUp.Add(found, 2);
            }
            gScriptParams[0].iParam = found;
            StoreParameters(1);
            return 0;
        }
        case 0x741: // condition: ped (handle) +0x530 == 0x3f
            CollectParameters(1);
            UpdateCompareFlag((gPedPool->GetAtRef(gScriptParams[0].iParam))->m_pedState == 0x3f);
            return 0;
        case 0x742: { // vehicle (handle) +0x998 = float
            CollectParameters(2);
            ((CPlane*)gVehiclePool->GetAtRef(gScriptParams[0].iParam))->field_998 = gScriptParams[1].fParam; // a plane (+0x998: CPlane::field_998)
            return 0;
        }
        case 0x743: { // vehicle (handle, 5 floats): 0x6cff90, then status 0x2f (unless 0x39 / 0x3a)
            CollectParameters(6);
            CVehiclePoolSlot* v = gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            ((CAutomobile*)v)->TellHeliToGoToCoors(gScriptParams[1].fParam, gScriptParams[2].fParam, gScriptParams[3].fParam, gScriptParams[4].fParam, gScriptParams[5].fParam);
            if (v->m_autoPilot.m_nCarMission != 0x39 && v->m_autoPilot.m_nCarMission != 0x3a)
                v->m_autoPilot.m_nCarMission = 0x2f;
            return 0;
        }
        case 0x745: { // vehicle (handle): 0x6ff930; model 0x208 -> +0x86c = 0
            CollectParameters(1);
            CVehiclePoolSlot* v = gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            ((CPlane*)v)->IsAlreadyFlying();
            if (v->m_modelIndex == 0x208)
                ((CAutomobile*)v)->m_wMiscComponentAngle = 0;
            return 0;
        }
        case 0x747: // as 0x746, 0x6253b0
            CollectParameters(3);
            Func_6253b0(gScriptParams[0].iParam, gScriptParams[1].iParam, GetPedTypeBit(gScriptParams[2].iParam));
            return 0;
        case 0x74a: { // as 0x709 (decision maker event response), unsigned range check
            CollectParameters(9);
            unsigned i = GetActualScriptThingIndex(gScriptParams[0].iParam, 7);
            float* f = &gScriptParams[0].fParam;
            float chances[4] = {f[6], f[5], f[3], f[4]};
            int tasks[2] = {gScriptParams[8].iParam, gScriptParams[7].iParam};
            if (i <= 0x13)
                GetDecisionMakers()->Func_620a10(i, gScriptParams[1].iParam, gScriptParams[2].iParam, chances, tasks);
            return 0;
        }
        case 0x74b: { // add a screen rectangle (type 5) to the script list at 0xb0a6c0: handle - 1, centre / half size scaled by the screen, 0x18 float, colour
            CollectParameters(10);
            float a = gScriptParams[1].fParam;
            float b = gScriptParams[2].fParam;
            unsigned short n = gNumScriptRects_b2;
            tScriptRectangle* e = &IntroRectangles[n];
            float ca = (float)(gScriptParams[3].fParam * g_8a1dd0);
            float da = (float)(g_8a1dd0 * gScriptParams[4].fParam);
            e->m_nType = 5;
            e->m_nTextureId = (short)(gScriptParams[0].iParam - 1);
            double t0 = gScreenW / g_8a2a88;
            float lx = a - ca;
            e->cornerA[0] = (float)(lx * t0);
            double t1 = gScreenH / g_8a2a90;
            float ly = b - da;
            e->cornerA[1] = (float)(ly * t1);
            float rx = a + ca;
            e->cornerB[0] = (float)(t0 * rx);
            float ry = b + da;
            e->cornerB[1] = (float)(t1 * ry);
            e->m_nAngle = (float)(gScriptParams[5].fParam * g_8a1fa8 / g_8a2b68);
            CRGBA c((unsigned char)gScriptParams[6].iParam, (unsigned char)gScriptParams[7].iParam,
                    (unsigned char)gScriptParams[8].iParam, (unsigned char)gScriptParams[9].iParam);
            unsigned short k = gNumScriptRects_b2;
            tScriptRectangle* e2 = &IntroRectangles[k];
            e2->m_nTransparentColor[0] = c.r;
            e2->m_nTransparentColor[1] = c.g;
            e2->m_nTransparentColor[2] = c.b;
            e2->m_nTransparentColor[3] = c.a;
            e2->gxt1[0] = 0;
            gNumScriptRects_b2 = k + 1;
            return 0;
        }
        case 0x74c: { // task use effect (ped or -1, effect index)
            CollectParameters(2);
            int h = gScriptParams[0].iParam;
            unsigned i = GetActualScriptThingIndex(gScriptParams[1].iParam, 6);
            if (i > 0x3f)
                return 0;
            void* t = new CTaskComplexUseEffect(((char(*)[0x40])&gScriptAttractors)[i], 0);
            GivePedScriptedTask(h, t, command);
            return 0;
        }
        case 0x74d: { // task 0x63eff0 (ped or -1, target ped, time)
            CollectParameters(3);
            int h = gScriptParams[0].iParam;
            CPed* target = gPedPool->GetAtRef(gScriptParams[1].iParam);
            int time = gScriptParams[2].iParam;
            void* t = TaskNew(0x3c);
            if (t)
                ::new (t) CTaskSimpleGunControl((CEntity*)target, 0, 0, 3, 1, time);
            GivePedScriptedTask(h, t, command);
            return 0;
        }
        case 0x74e: { // ped (handle, float, int): intelligence +0xc8 = float, +0xc4 = int
            CollectParameters(3);
            int v = gScriptParams[2].iParam;
            CPedIntelligence* intel = gPedPool->GetAtRef(gScriptParams[0].iParam)->m_intelligence;
            intel->m_fDmRadius = gScriptParams[1].fParam;
            intel->m_nDmNumPedsToScan = v;
            return 0;
        }
        case 0x751: { // task 0x684b40 (ped or -1, target ped, float, int, bool, int, int, float)
            CollectParameters(8);
            float f2 = gScriptParams[2].fParam;
            float f7 = gScriptParams[7].fParam;
            int h = gScriptParams[0].iParam;
            int p6 = gScriptParams[6].iParam;
            int p3 = gScriptParams[3].iParam;
            int p4 = gScriptParams[4].iParam;
            int p5 = gScriptParams[5].iParam;
            char* target = (char*)gPedPool->GetAtRef(gScriptParams[1].iParam);
            void* t = new CTaskComplexFleeAnyMeans(target, p4 != 0, f2, p3, p5, p6, f7, g_8ba7a8, g_9484d4);
            GivePedScriptedTask(h, t, command);
            return 0;
        }
        case 0x752: // one parameter, ignored
            CollectParameters(1);
            return 0;
        case 0x754: // patrol route 0xca6508: count = 0
            gScriptPatrolRoute.count = 0;
            return 0;
        case 0x755: { // add a patrol point (x, y, z, anim, anim block) to 0xca6508 (an empty anim name clears both names)
            CollectParameters(3);
            CVector pos = {gScriptParams[0].fParam, gScriptParams[1].fParam, gScriptParams[2].fParam};
            char name[0x18];
            char block[0x10];
            ReadTextLabel(name, 0x18);
            ReadTextLabel(block, 0x10);
            if (strcmp(name, g_8a37fc_b2) != 0) {
                CPatrolRoute::PointInfo names(name, block);
                gScriptPatrolRoute.Add(&pos, &names);
            } else {
                CPatrolRoute::PointInfo names;
                gScriptPatrolRoute.Add(&pos, &names);
            }
            return 0;
        }
        case 0x75a: { // condition: play anim (anim name, anim block name) on an object (handle; float speed, flag, flag)
            CollectParameters(1);
            CCutsceneObject* o = gObjectPool->GetAtRef(gScriptParams[0].iParam);
            char name[0x18];
            char block[0x10];
            ReadTextLabel(name, 0x18);
            ReadTextLabel(block, 0x10);
            CollectParameters(3);
            float speed = gScriptParams[0].fParam;
            void* hier = GetAnimation(name, CAnimManager::GetAnimationBlock(block));
            int flags = 0;
            if (gScriptParams[1].iParam)
                flags = 2;
            if (!gScriptParams[2].iParam)
                flags |= 8;
            if (o->m_rwObject) {
                if (!Func_4e0670((char*)o->m_rwObject))
                    InitClumpAnimData((char*)o->m_rwObject);
                CAnimManager::BlendAnimation((char*)o->m_rwObject, (CAnimBlendHierarchy*)hier, flags, speed);
                UpdateCompareFlag(1);
            } else
                UpdateCompareFlag(0);
            return 0;
        }
        case 0x75b: // 0xabbe23 = (byte)param
            CollectParameters(1);
            g_abbe23 = (char)gScriptParams[0].iParam;
            return 0;
        case 0x763: { // vehicle (handle): created by script (+0x4a4 1 or 3) -> 0x70ffe0(2) and added to the mission entities
            CollectParameters(1);
            CVehiclePoolSlot* v = gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            ObjectPool<CVehiclePoolSlot>* pool = gVehiclePool;
            int idx = ((char*)v - ((char*)pool->objects)) / 0xa18;
            int handle = ((unsigned char)((unsigned char*)pool->flags)[idx]) + (idx << 8);
            if (missionCleanup) {
                unsigned char c = (unsigned char)((char*)v)[0x4a4];
                if (c == 1 || c == 3) {
                    ((CVehicle*)v)->SetVehicleCreatedBy(2);
                    MissionCleanUp.Add(handle, 1);
                }
            }
            return 0;
        }
        case 0x76b: { // zone info byte +0xa of a navigation zone (name) -> value
            char name[8];
            ReadTextLabel(name, 8);
            short z = (short)Func_586840(name, 2);
            char* info = ((char(*)[0x11])&gZoneInfos)[(unsigned short)gNavigZones_c309a0[z].m_ZoneInfoIndex];
            gScriptParams[0].iParam = (unsigned char)info[0xa];
            StoreParameters(1);
            return 0;
        }
        case 0x70c: { // vehicle (handle): +0x42a bit 5, virtual slot 41 (0, 1)
            CollectParameters(1);
            CVehiclePoolSlot* v = gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            v->m_vehicleFlagBytes[2] |= 0x20;
            ((void(__thiscall*)(char*, int, int))(*(void***)v)[0xa4 / 4])(((char*)v), 0, 1);
            return 0;
        }
        case 0x70e: { // vehicle (handle): status 0x23 (unless 0x39 / 0x3a), +0x9b0 = param 2
            CollectParameters(3);
            CVehiclePoolSlot* v = gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            float f = gScriptParams[2].fParam;
            if (v->m_autoPilot.m_nCarMission != 0x39 && v->m_autoPilot.m_nCarMission != 0x3a)
                v->m_autoPilot.m_nCarMission = 0x23;
            ((CPlane*)v)->m_minAltitude = f;
            return 0;
        }
        case 0x70f: { // vehicle (handle): status 0x24, +0x9b4 / +0x9b8 = param 1 (degrees -> radians), +0x9b0 = p2, +0x9a8 = p3
            CollectParameters(4);
            CVehiclePoolSlot* v = gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            float a = (float)(gScriptParams[1].fParam * PI / 180.0);
            float b = gScriptParams[2].fParam;
            float c = gScriptParams[3].fParam;
            if (v->m_autoPilot.m_nCarMission != 0x39 && v->m_autoPilot.m_nCarMission != 0x3a)
                v->m_autoPilot.m_nCarMission = 0x24;
            ((CPlane*)v)->field_9b4 = a;
            ((CPlane*)v)->field_9b8 = a;
            ((CPlane*)v)->m_minAltitude = b;
            ((CPlane*)v)->m_maxAltitude = c;
            return 0;
        }
        case 0x710:
        case 0x726:
        case 0x727: { // vehicle (handle), ped (handle or -1), vehicle (handle or -1; wins), float:
            // status (0x25 / 0x27 / 0x28 unless 0x39 / 0x3a), reference +0x41c to the target, +0x9b0 = float
            CollectParameters(4);
            CVehiclePoolSlot* v = gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            char* ent = 0;
            if (gScriptParams[1].iParam >= 0)
                ent = (char*)gPedPool->GetAtRef(gScriptParams[1].iParam);
            if (gScriptParams[2].iParam >= 0)
                ent = (char*)gVehiclePool->GetAtRef(gScriptParams[2].iParam);
            float f = gScriptParams[3].fParam;
            if (v->m_autoPilot.m_nCarMission != 0x39 && v->m_autoPilot.m_nCarMission != 0x3a)
                v->m_autoPilot.m_nCarMission = command == 0x710 ? 0x25 : command == 0x726 ? 0x27
                                                                      : 0x28;
            CVehicle** slot = &v->m_autoPilot.m_TargetEntity;
            if (*slot)
                ((CEntity*)*slot)->CleanUpOldReference((CEntity**)slot);
            *slot = (CVehicle*)ent; // sic: a ped here is stored in the vehicle-typed target slot
            ((CEntity*)ent)->RegisterReference((CEntity**)slot);
            if (command == 0x710)
                ((CVehicle*)v)->Func_41cc90(1);
            ((CPlane*)v)->m_minAltitude = f;
            if (command != 0x710)
                v->m_autoPilot.m_nCruiseSpeed = 0x64;
            return 0;
        }
        case 0x713: { // task 0x3fe (ped or -1, target ped or -1, target vehicle or -1, x, y, z, float, char, bool, int)
            CollectParameters(10);
            CVector pos = {gScriptParams[3].fParam, gScriptParams[4].fParam, gScriptParams[5].fParam};
            float rad = gScriptParams[6].fParam;
            char c7 = (char)gScriptParams[7].iParam;
            bool c8 = gScriptParams[8].iParam != 0;
            int p9 = gScriptParams[9].iParam;
            int h = gScriptParams[0].iParam;
            char* ped = 0;
            char* ent = 0;
            if (gScriptParams[1].iParam >= 0)
                ent = ped = (char*)gPedPool->GetAtRef(gScriptParams[1].iParam);
            if (gScriptParams[2].iParam >= 0)
                ent = (char*)gVehiclePool->GetAtRef(gScriptParams[2].iParam);
            if (h != -1) {
                CPed* me = gPedPool->GetAtRef(h);
                CTask* cur = *(CTask**)(*(char**)((char*)me + 0x47c) + 0x10);
                if (cur && cur->GetTaskType() == 0x3fe && (char*)((CTaskSimpleGangDriveBy*)cur)->m_pTargetEntity == ped)
                    return 0; // already doing it
            }
            CTaskSimpleGangDriveBy* t = new CTaskSimpleGangDriveBy((CEntity*)ent, &pos, rad, (char)p9, c7, c8);
            *((char*)t + 0xe) = 1;
            GivePedScriptedTask(h, ((void*)t), command);
            return 0;
        }
        case 0x714: // vehicle (handle) +0x3db bit 4 = param
            CollectParameters(2);
            {
                CVehiclePoolSlot* v = gVehiclePool->GetAtRef(gScriptParams[0].iParam);
                if (gScriptParams[1].iParam)
                    ((char*)v)[0x3db] |= 0x10;
                else
                    ((char*)v)[0x3db] &= 0xef;
            }
            return 0;
        case 0x715: // 0x45f2b0 (vehicle handle = param 1)
            CollectParameters(2);
            Func_45f2b0((char*)gVehiclePool->GetAtRef(gScriptParams[1].iParam));
            return 0;
        case 0x716: { // condition: object (model, or a used-object index < 0) within radius of (x, y, z; z == -100 -> ground): flags
            CollectParameters(7);
            CVector pos = {gScriptParams[0].fParam, gScriptParams[1].fParam, gScriptParams[2].fParam};
            if (pos.z == -100.0)
                pos.z = FindGroundZFor2DCoord(pos.x, pos.y);
            float rad = gScriptParams[3].fParam;
            int model = gScriptParams[4].iParam;
            if (model < 0)
                model = gUsedObjects[-model].nModelIndex;
            char* e = Func_582770(model, &pos, rad, false, false, false, false, true, true);
            char r = 0;
            if (e && (e[0x36] & 7) == 4) {
                if ((*(unsigned*)(e + 0x140) & 0x400) && gScriptParams[5].iParam)
                    r = 1;
                if (((CEntity*)e)->Func_46f220() && gScriptParams[6].iParam)
                    r = 1;
            }
            UpdateCompareFlag(r);
            return 0;
        }
        case 0x71e: // object (handle) +0x154 (float) -> int
            CollectParameters(1);
            gScriptParams[0].iParam = (int)(gObjectPool->GetAtRef(gScriptParams[0].iParam))->m_health;
            StoreParameters(1);
            return 0;
        case 0x71f: { // object (handle) +0x154 = (float)param 1
            CollectParameters(2);
            float f = (float)gScriptParams[1].iParam;
            (gObjectPool->GetAtRef(gScriptParams[0].iParam))->m_health = f;
            return 0;
        }
        case 0x723: { // object (handle, flag): glass -> impulse; else 0x5b58a0 break + stop it
            CollectParameters(2);
            CCutsceneObject* e = gObjectPool->GetAtRef(gScriptParams[0].iParam);
            if (IsGlassModel(((char*)e))) {
                float* p = e->m_matrix ? &e->m_matrix->pos.x : &e->m_placement.x;
                CVector zero = {0.0f, 0.0f, 0.0f};
                CVector pos = {p[0], p[1], p[2]};
                Func_739910((CEntity*)e, g_8a2488, zero, pos, 0);
                e->m_objectFlags |= 0x400;
                return 0;
            }
            char* m = *(char**)((char*)e + 0x160);
            CVector v = {*(float*)(m + 0x38), *(float*)(m + 0x3c), *(float*)(m + 0x40)};
            float f = *(float*)(m + 0x44);
            gBreakMgr_5b5110.Func_5b58a0((CObject*)e, &v, f, gScriptParams[1].iParam != 0 ? 1 : 0);
            e->m_flags &= 0xffffff7e;
            if (!((CEntity*)e)->IsStaticOrWaitingForCollision())
                ((CPhysical*)e)->RemoveFromMovingList();
            e->m_moveSpeed[0] = 0.0f;
            e->m_flags |= 4;
            e->m_moveSpeed[1] = 0.0f;
            e->m_physicalFlags |= 0x800000;
            e->m_moveSpeed[2] = 0.0f;
            e->m_objectFlags |= 0x400;
            e->m_turnSpeed[0] = 0.0f;
            e->m_turnSpeed[1] = 0.0f;
            e->m_turnSpeed[2] = 0.0f;
            ((void(__thiscall*)(char*))(*(void***)e)[0x20 / 4])(((char*)e));
            return 0;
        }
        case 0x724: { // vehicle (handle): status 0x17 (unless 0x39 / 0x3a), +0x3d0 = 100, +0x9b0 = param 2
            CollectParameters(3);
            CVehiclePoolSlot* v = gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            float f = gScriptParams[2].fParam;
            if ((unsigned char)((char*)v)[0x3ba] != 0x39 && (unsigned char)((char*)v)[0x3ba] != 0x3a)
                ((char*)v)[0x3ba] = 0x17;
            ((char*)v)[0x3d0] = 0x64;
            *(float*)((char*)v + 0x9b0) = f;
            return 0;
        }
        case 0x72a: { // task 0x66c1a0 (ped or -1, vehicle handle), flag +0x18
            CollectParameters(2);
            int h = gScriptParams[0].iParam;
            CVehiclePoolSlot* v = gVehiclePool->GetAtRef(gScriptParams[1].iParam);
            CTaskSimpleCarSetPedInAsDriver* t = new CTaskSimpleCarSetPedInAsDriver((CVehicle*)v, 0);
            *((char*)t + 0x18) = 1;
            GivePedScriptedTask(h, ((void*)t), command);
            return 0;
        }
        case 0x72b: { // task 0x66c0b0 (ped or -1, vehicle handle, seat or -1), flag +0x1c
            CollectParameters(3);
            int h = gScriptParams[0].iParam;
            CVehiclePoolSlot* v = gVehiclePool->GetAtRef(gScriptParams[1].iParam);
            int door = 0;
            if (gScriptParams[2].iParam >= 0)
                door = Func_6758b0((CVehicle*)v, gScriptParams[2].iParam);
            CTaskSimpleCarSetPedInAsPassenger* t = new CTaskSimpleCarSetPedInAsPassenger((CVehicle*)v, door, 0);
            *((char*)t + 0x1c) = 1;
            GivePedScriptedTask(h, ((void*)t), command);
            return 0;
        }
        case 0x72c: // 0x407fb0 (param == 0)
            CollectParameters(1);
            Func_407fb0(gScriptParams[0].iParam == 0);
            return 0;
        case 0x72f: { // 0xb08408 0x46aad0 (handle, float, int, 1, 3 flags, byte)
            CollectParameters(7);
            char c3 = gScriptParams[3].iParam != 0;
            char c4 = gScriptParams[4].iParam != 0;
            char c5 = gScriptParams[5].iParam != 0;
            gStuckCars.AddCarToCheck(gScriptParams[0].iParam, gScriptParams[1].fParam, gScriptParams[2].iParam, 1, c3, c4, c5,
                                     (unsigned char)gScriptParams[6].iParam);
            return 0;
        }
        case 0x730: { // vehicle (handle, component): 0x6f57d0 on its +0x5a0 (component + 11, constant, 1.0)
            CollectParameters(2);
            CVehiclePoolSlot* v = gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            ((CAutomobile*)v)->m_damageManager.ApplyDamage(((char*)v), gScriptParams[1].iParam + 0xb, g_8bcd04_472, 1.0f);
            return 0;
        }
        case 0x731: { // vehicle (handle, heading degrees): rebuild its matrix rotation about Z, keep the position
            CollectParameters(2);
            CVehicle* v = (CVehicle*)(char*)gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            float deg = gScriptParams[1].fParam;
            CVector* p = v->m_matrix ? &v->m_matrix->pos : v->m_placement.GetPos();
            CVector pos = {p->x, p->y, p->z};
            CMatrix* m = v->m_matrix;
            m->SetRotateZ(v->GetHeading());
            m->RotateY((float)(deg * PI / 180.0));
            m->Func_470200(pos);
            return 0;
        }
        case 0x732: // 0x4705e0 (param 0)
            CollectParameters(1);
            AddToListA_4705e0(gScriptParams[0].iParam);
            return 0;
        case 0x733: // 0x46f800 (param 0)
            CollectParameters(1);
            Func_46f800(gScriptParams[0].iParam);
            return 0;
        case 0x736: // IS_PS2_KEYBOARD_KEY_JUST_PRESSED (name: gta-reversed); condition: 0x567bf0 (key, 1, "Used in script") -- always false
            CollectParameters(1);
            UpdateCompareFlag(g_c019a8_lb8.Func_567bf0((unsigned short)gScriptParams[0].iParam, 1, (intptr_t)gUsedInScript_8a3808_lb8));
            return 0;
        case 0x73e: { // random car in sphere, no save (x, y, z, radius, model; <0 any deletable) -> nearest handle or -1
            CollectParameters(5);
            float px = gScriptParams[0].fParam, py = gScriptParams[1].fParam, pz = gScriptParams[2].fParam;
            float r = gScriptParams[3].fParam;
            float best = 9999.9f;
            int found = -1;
            ObjectPool<CVehiclePoolSlot>* pool = gVehiclePool;
            for (int i = pool->size; i;) {
                i--;
                CVehicle* v = (CVehicle*)(char*)pool->GetAt(i);
                if (!v)
                    continue;
                int k = v->Func_70b040();
                if (k != 1 && k != 2)
                    continue;
                if (v->m_vehicleFlagBytes[0] & 1)
                    continue;
                if (v->m_modelIndex != gScriptParams[4].iParam && (gScriptParams[4].iParam >= 0 || !v->CanBeDeleted()))
                    continue;
                CVector* p = v->m_matrix ? &v->m_matrix->pos : v->m_placement.GetPos();
                CVector d = {p->x - px, p->y - py, p->z - pz};
                float dist = d.Magnitude();
                if (r > dist && best > dist) {
                    best = dist;
                    found = (((char*)v - ((char*)pool->objects)) / 0xa18 << 8) + (unsigned char)((unsigned char*)pool->flags)[((char*)v - ((char*)pool->objects)) / 0xa18];
                }
            }
            gScriptParams[0].iParam = found;
            StoreParameters(1);
            return 0;
        }
        case 0x70a: // (0x470360)
            Func_470360(command);
            return 0;
        case 0x70b: { // ped (handle): its 0x61d390(0) task gets 0x6c16e0(ped, param 1 != 0)
            CollectParameters(2);
            CPed* ped = gPedPool->GetAtRef(gScriptParams[0].iParam);
            char f = gScriptParams[1].iParam != 0;
            if (((CPed*)ped)->GetIntelligence()->GetTaskHold(0))
                ((CTaskSimpleHoldEntity*)((CPed*)ped)->GetIntelligence()->GetTaskHold(0))->DropEntity((CPed*)ped, f);
            return 0;
        }
        case 0x717: // 0x43cde0 (ped handle)
            CollectParameters(1);
            Func_43cde0_lb8((char*)gPedPool->GetAtRef(gScriptParams[0].iParam));
            return 0;
        case 0x719: // 0x43d3e0 (0)
            Func_43d3e0(0);
            return 0;
        case 0x71a: { // condition: 0x43d630 (label, ped handle)
            CollectParameters(1);
            char* ped = (char*)gPedPool->GetAtRef(gScriptParams[0].iParam);
            char s[8];
            ReadTextLabel(s, 8);
            UpdateCompareFlag(IsConversationAtNode(s, ped));
            return 0;
        }
        case 0x72d: // (0x48df60)
            Func_48df60(command);
            return 0;
        case 0x735: // IS_PS2_KEYBOARD_KEY_PRESSED (name: gta-reversed); condition: 0x567c00 (key, 1, "Used in script") -- always false
            CollectParameters(1);
            UpdateCompareFlag(g_c019a8_lb8.Func_567c00((unsigned short)gScriptParams[0].iParam, 1, (intptr_t)gUsedInScript_8a3808_lb8));
            return 0;
        case 0x73b: { // vehicle (handle) +0x3db bit 6 = !param
            CollectParameters(2);
            CVehiclePoolSlot* v = gVehiclePool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                ((char*)v)[0x3db] &= 0xbf;
            else
                ((char*)v)[0x3db] |= 0x40;
            return 0;
        }
        case 0x75d:
        case 0x75e: { // 0x4a1850 / 0x4a1b80 (16-char label)
            char s[0x10];
            ReadTextLabel(s, 0x10);
            if (command == 0x75d)
                Func_4a1850_lb8(s);
            else
                Func_4a1b80(s);
            return 0;
        }
        case 0x75f: // -> 0xb12038
            gScriptParams[0].iParam = g_b12038_lb8;
            StoreParameters(1);
            return 0;
        case 0x760: // 0xb11b60[param]
            CollectParameters(1);
            gScriptParams[0].iParam = g_b11b60[gScriptParams[0].iParam];
            StoreParameters(1);
            return 0;
        case 0x761: // 0x4a0cd0 (param) -> value
            CollectParameters(1);
            gScriptParams[0].iParam = Func_4a0cd0(gScriptParams[0].iParam);
            StoreParameters(1);
            return 0;
        case 0x749:   // as 0x708
        case 0x708: { // (decision maker, a): 0x6209c0
            CollectParameters(2);
            int i = GetActualScriptThingIndex(gScriptParams[0].iParam, 7);
            if (i <= 0x13)
                GetDecisionMakers()->Func_6209c0(i, gScriptParams[1].iParam);
            return 0;
        }
        case 0x709: { // add decision maker event response (decision maker, event, task, 4 chances, 2 flags)
            CollectParameters(9);
            int i = GetActualScriptThingIndex(gScriptParams[0].iParam, 7);
            float* f = &gScriptParams[0].fParam;
            float chances[4] = {f[6], f[5], f[3], f[4]}; // the original's stack order
            int tasks[2] = {gScriptParams[8].iParam, gScriptParams[7].iParam};
            if (i <= 0x13)
                GetDecisionMakers()->Func_620a10(i, gScriptParams[1].iParam, gScriptParams[2].iParam, chances, tasks);
            return 0;
        }
        case 0x729: { // (ped, on): on gives task 0x640, off ends a running one (0x656ee0)
            CollectParameters(2);
            int h = gScriptParams[0].iParam;
            if (gScriptParams[1].iParam > 0) {
                GivePedScriptedTask(h, new CTaskComplexUseMobilePhone(-1), command);
            } else {
                CPed* ped = gPedPool->GetAtRef(h);
                CTask* t = ((CTaskManager*)(*(char**)((char*)ped + 0x47c) + 4))->FindTaskByTypeInSlot(3, 0x640);
                if (t && t->GetTaskType() == 0x640)
                    ((CTaskComplexUseMobilePhone*)t)->Func_656ee0(((char*)ped));
            }
            return 0;
        }
        case 0x74f: // (ped, type): intelligence 0x61d150
            CollectParameters(2);
            UpdateCompareFlag(((gPedPool->GetAtRef(gScriptParams[0].iParam))->m_intelligence)->IsRespondingToEvent(gScriptParams[1].iParam));
            return 0;
        case 0x750: { // (object flag 0x80 at +0x1c) (object, on)
            CollectParameters(2);
            CCutsceneObject* o = gObjectPool->GetAtRef(gScriptParams[0].iParam);
            if (gScriptParams[1].iParam)
                o->m_flags |= 0x80;
            else
                o->m_flags &= ~0x80u;
            return 0;
        }
        case 0x75c: // does blip exist (handle)
            CollectParameters(1);
            UpdateCompareFlag(GetActualBlipArrayIndex(gScriptParams[0].iParam) != -1);
            return 0;
        case 0x762: { // task die (ped)
            CollectParameters(1);
            void* t = TaskNew(0x28);
            if (t)
                t = ::new (t) CTaskComplexDie(0, 0, 0xf, 4.0f, 0.0f, 0, 0, 0, 0);
            GivePedScriptedTask(gScriptParams[0].iParam, t, command);
            return 0;
        }
        case 0x70d: // rebuild player (player): clump from its clothes description
            CollectParameters(1);
            Func_5bc1d0((intptr_t)gPlayers[gScriptParams[0].iParam].m_ped, 0);
            Func_462c70();
            return 0;
        case 0x767:
        case 0x76a: { // zone info of a navigation zone (name, value): 0x767 flags +0xf low 5 bits, 0x76a byte +0xa
            char name[8];
            ReadTextLabel(name, 8);
            CollectParameters(1);
            short z = (short)Func_586840(name, 2);
            if (z < 0)
                return 0;
            char* info = ((char(*)[0x11])&gZoneInfos)[(unsigned short)gNavigZones_c309a0[z].m_ZoneInfoIndex];
            if (command == 0x767)
                info[0xf] ^= (info[0xf] ^ (char)gScriptParams[0].iParam) & 0x1f;
            else
                info[0xa] = (char)gScriptParams[0].iParam;
            return 0;
        }
        case 0x746: // set relationship (how, of ped type, to ped type)
            CollectParameters(3);
            SetPedRelationship(gScriptParams[0].iParam, gScriptParams[1].iParam, GetPedTypeBit(gScriptParams[2].iParam));
            return 0;
    }
    unsigned label = kCases_472860[command - 1800];
    if (label == 0x4728cc) // commands that do nothing
        return 0;
    if (label != 0x474606)
        gta_missing_at(label, "ProcessCommands1800To1899 case");
    return -1;
}
