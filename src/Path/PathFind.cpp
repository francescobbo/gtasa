// Boundary: unproven: objmap low confidence; split by CPathFind functions by address (0x4507d0-0x458120), including the grid path search fragment from PathGridSearch.cpp. gta-reversed addresses and names were not used as proof.
#include "FileRecords32.h"
#include "Common.h"
#include "Maths.h"
#include "Pad.h"
#include "HandlingMgr.h"
#include "World.h"
#include "StaticObjects.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "StreamingInfo_407.h"
#include "PathNode.h"
#include "NodeAddress.h"
#include "PathIntersectionInfo.h"
#include "PhoneBooth.h"
#include "Garage.h"
#include "HandlingData.h"
#include "VehicleModelInfo.h"
#include "Weapon.h"
#include "AnimBlendAssoc.h"
#include "AnimManager.h"
#include "Vector2D.h"
#include "Pickup.h"
#include "Automobile.h"
#include "Bike.h"
#include "Bmx.h"
#include "Boat.h"
#include "Heli.h"
#include "Plane.h"
#include "MonsterTruck.h"
#include "QuadBike.h"
#include "Trailer.h"
#include "AudioEngine.h"
#include "Fx.h"
#include "FxManager.h"
#include "HudColours.h"
#include "TaskManager.h"
#include "Wanted.h"
#include "PathFind.h"
#include "PointRoute.h"
#include "AutoPilot.h"
#include "CarPathLink.h"
#include "StoredCar.h"
#include "PlayerInfo.h"
#include "Text.h"
#include "Camera.h"
#include "Ped.h"
#include "Vehicle.h"
#include "Object.h"
#include <stddef.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <stdio.h>
#include "HashSlotAccessors.h"
#include "RGBA.h"
#include "DamageMgr.h"
#include "Entity.h"
#include "BaseModelInfo.h"
#include "ColModel.h"
#include "ColData.h"
#include "PlayerPed.h"
#include "PedIntelligence.h"
#include "Timer.h"
#include "Sector.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "Pool.h"
#include "Building.h"
#include "Pools.h"
#include "OnscreenTimer.h"
#include "SearchGridCell.h"
#include "CIntList8.h"
#include "rw_api.h"
#include "CPathSearchLink.h"
#include "RunningScript.h"
#include "GameLogic.h"

// Ownership inferred from monotone .bss order between surrounding globals.
char gDontBuildPaths; // 0x9e6a6e don't build paths
extern int gScreenW;                                                                    // 0xca3db0
extern int gScreenH;                                                                    // 0xca3db4
extern CNodeAddress gS_9ef5bc[8];                                                       // 0x9ef5bc (defined below); also read as dwords
extern int gCarsCollected;                                                                // 0x9e3a94
extern int gBankVansCollected;                                                                // 0x9e3a90
extern int gPoliceCarsCollected;                                                                // 0x9e3a8c
extern int gCarTypesCollected[4];                                                             // 0x9e3a7c
extern CStoredCar gStoredCars[20][4];                                                   // 0x9e2668 (defined below)
extern unsigned gGarageMsgStart;                                                        // 0x9e3ab0
extern unsigned gGarageMsgEnd;                                                          // 0x9e3aac
extern CText gText;                                                                     // 0x949960
void FontSetScale(float w, float h);                                                    // 0x736c00
void FontSetCentreSize(float a);                                                              // 0x736d80
void FontSetColor(CRGBA c);                                                             // 0x736ca0
void FontSetDropColor(CRGBA c);                                                              // 0x736db0
void InsertNumbers(const char* s, int a, int b, int c, int d, int e, int f, char* out); // 0x6cb9c0
void PrintString(float x, float y, const char* s);                                      // 0x738180

extern char gMsg[8];             // 0x9e3aa4 key
extern unsigned gGarageMsgStart; // 0x9e3ab0
extern unsigned gGarageMsgEnd;   // 0x9e3aac
extern int gMsgNum1;             // 0x9e3aa0
extern int gMsgNum2;             // 0x9e3a9c

void WorldAdd(class CEntity* e);               // 0x57c410
void RequestModel_408b00(int id, int flags);   // 0x408b00
void RequestModel_408b00_b(int id, int flags); // 0x408b00 (second name: prevents MSVC merging equal calls)
void RequestVehicleUpgrade(int id, int flags); // 0x409010
bool HasVehicleUpgradeLoaded(int id);          // 0x407a30

extern char gNoResprays; // 0x9e3a75

extern float gTimeStep; // 0xc0fd50

extern unsigned char gPlayerIndex; // 0xc100bc

int FindGarageForObject_44d5a0(CEntity* obj); // 0x44d5a0 (alias against same-unit inlining)

// CGarage::Update (0x44dfa0) and what it uses. Garage fields by offset: door position +0x38, timer +0x3c,
// target vehicle +0x40, type +0x4c, state +0x4d, flags +0x4e
extern char gCamShouldBeOutside;                                                                  // 0x9e3a74
extern char gNoBombCharge;                                                             // 0x9e3a77 (bomb shops don't charge)
extern char gRespraysAreFree;                                                   // 0x9e3a76 (resprays don't charge)
extern char gNoResprays;                                                                  // 0x9e3a75
extern int gLastResprayGarage;                                                         // 0x9e3a6c
extern unsigned char gPlayerIndex;                                                     // 0xc100bc
extern unsigned gCarColours[128];                                                      // 0xbc5bc0 (RGBA)
CVector* FindPlayerCoors(CVector* out, int player);                             // 0x560ce0
void IncrementStat(unsigned short stat, float v);                               // 0x572cd0
float Func_56f540(unsigned short stat);                                                // 0x56f540
void SetStatValue(unsigned short stat, float v);                                       // 0x570900
void RequestModel_408b00(int id, int flags);                                           // 0x408b00
float RandomFloat(float lo, float hi);                                                 // 0x41cc40
void Func_57fcb0(float x0, float y0, float x1, float y1);                              // 0x57fcb0
void DraftFunc_70ad60_70c3a0(CVehicle* v);                                             // 0x70c3a0
bool CanBeResprayed_44a890(CVehicle* v);                                               // 0x44a890
void ShowGarageMessage_44aa80(const char* key, short a, unsigned short time, short b); // 0x44aa80
void GiveDetonator_44b530();                                                           // 0x44b530
int StoredCarsIndex_44b9c0(int type);                                                  // 0x44b9c0
int Func_44d460(char type);                                                            // 0x44d460

void FindObjectsIntersectingCube(CVector* mn, CVector* mx, short* count, short max, CEntity** out, bool buildings, bool vehicles,
                                 bool peds, bool objects, bool dummies); // 0x582110 (World.cpp)

extern char gCamShouldBeOutside;               // 0x9e3a74

extern float gTimeStep; // 0xc0fd50

extern char gPathAreaRequested_9e6a28[8][8]; // 0x9e6a28
void RequestModel_408b00(int id, int flags); // 0x408b00
static int ClampPathCoordinate_4511(float coordinate);

void StreamingRemoveModel(int id);                                                // 0x408cd0
extern char g_9e6a6f;                                                           // 0x9e6a6f: extra position pending
extern unsigned gPrevTimeInMs;                                                  // 0xc0fd6c
extern unsigned gTimeMs;                                                        // 0xc0fd74
CVector* FindPlayerCoors(CVector* out, int player);                      // 0x560ce0
void RequestModel_408b00(int id, int flags);                                    // 0x408b00
void StreamingRemoveModel(int id);                                                // 0x408cd0
float DistSqPointSegment(const CVector& a, const CVector& b, const CVector& p); // 0x411230
float GroundZ(float x, float y, float z, bool* found, CEntity** hit);           // 0x582a50 (World.cpp)

extern CNodeAddress g_9ea710[5000];                                        // 0x9ea710 (defined below) nodes whose distance (+0xe) to reset to 0x7ffe
void PrintMessageNow(const char* text, int time, short style, char brief); // 0x6ccaa0

extern unsigned int gGarageMsgEnd;   // 0x9e3aac
extern unsigned int gGarageMsgStart; // 0x9e3ab0

extern ObjectPool<CBuilding>* gBuildingPool; // 0xc018b0 (0x38-byte slots; include/Pools.h declares it with the other pools)
extern unsigned int g_9e69e4;                // 0x9e69e4
extern char gStatNameBuf[356];               // 0xbfe9b0
extern unsigned int g_9ef5f4;                // 0x9ef5f4

extern unsigned int _ftol2_sse();                               // 0x853e30
extern float __CIatan2();                                       // 0x8547ea
void SuspendCounter();                                          // 0x57a7e0
void ResumeCounter();                                           // 0x57a810
CAnimBlendAssociation* GetAssociation(RwObject* clump, int id); // 0x4e07c0
void PhoneAnimFinishCB(CAnimBlendAssociation* param_1, void* data);   // 0x458260
void Func_458160(CAnimBlendAssociation* param_1, void* data);   // 0x458160
extern float GetATanOfXY(float a0, float a1);                   // 0x54cbd0
// The 40 x 40 grid path search (0x457a40) and the passes that mark the cells entities block. Its own
// object: 0x457a40 calls the bucket insert 0x456e00 eight times where our build, with both in one unit,
// inlines it (its twin 0x456dc0 is inlined into the path-node code that ends at 0x456e00); the
// CAnimBlendAssociation / phone booth code after 0x458120 belongs to another object (.bss 0x9ef5e0-).

void ClearScanCodes();                                                 // 0x57c660
void LowerSearchGridIndex(SearchGridCell* n, short idx, SearchGridCell* table); // 0x456e00
int g_9e6518;                                                          // 0x9e6518
unsigned int gD44a_9e651c;                                             // 0x9e651c
unsigned int gD44a_9e69e0;                                             // 0x9e69e0
unsigned char gD44a_9e6a88;                                            // 0x9e6a88
// Unit 0x44a000-0x458e20 (split from unit_44ac20.cpp; start: low objmap boundary, behaviour agrees): garages
// (0x44a0c0..0x44bb60), then path nodes (0x451250..0x458de0); likely two or more objects, no boundary found between them.
// 0x44ac20: is the door state of garage i zero?
// Note: `return f == 0;` does NOT match (MSVC emits xor/cmp reg); if/return does.
int g_9e64f8[8];               // 0x9e64f8 per interior link: the a0 of AddInteriorLinkToExternalNode; 8 as gS_9ef5bc[8] (same index g_9e6518) and the gap to g_9e6518
char g_9e6a6f;                 // 0x9e6a6f
float gPathExtraPos_9ef5b0[3]; // 0x9ef5b0

int g_9e6a84_450; // 0x9e6a84

char gPathAreaRequested_9e6a28[8][8]; // 0x9e6a28
static int PathAreaD_4514(double v) {
    int a = (int)v;
    a = a > 0 ? a : 0;
    return a >= 7 ? 7 : a;
}
static int PathArea_451(float v) {
    int a = (int)v;
    return a < 0 ? 0 : a > 6 ? 7
                             : a;
}

// a traffic light (navi-link flags & 3) on the link from the `from` node to the `to` node
static __forceinline bool HasTrafficLightOnPathLink_450(CAutoPilotNodeAddress from, CAutoPilotNodeAddress to) {
    for (int i = 0; i < gPaths.m_pPathNodes[from.m_wAreaId][from.m_wNodeId].m_nNumLinks; ++i) {
        CAutoPilotNodeAddress* link =
            gPaths.m_pNodeLinks[from.m_wAreaId] + gPaths.m_pPathNodes[from.m_wAreaId][from.m_wNodeId].field_10 + i;
        if (link->m_wAreaId != to.m_wAreaId || link->m_wNodeId != to.m_wNodeId)
            continue;
        unsigned carLink = gPaths.m_pNaviLinks[from.m_wAreaId]
                           [gPaths.m_pPathNodes[from.m_wAreaId][from.m_wNodeId].field_10 + i];
        unsigned carArea = carLink >> 10;
        if (gPaths.m_pPathNodes[carArea] && (gPaths.m_pNaviNodes[carArea][carLink & 0x3ff].flags & 3))
            return true;
    }
    return false;
}

static int ClampPathCoordinate_4511(float coordinate) {
    int index = (int)((coordinate - (-3000.0)) / 750.0);
    index &= (index <= 0) - 1;
    return index < 7 ? index : 7;
}

// to unit length; (1, y) when zero
char gInteriorLinks_9e6520[64 * 6]; // 0x9e6520 (6 per interior id; 64 ids: the gap to gD44a_9e66a0[64], 0x180 bytes)

char gPathAreaPriority_9e69e8[8][8];                 // 0x9e69e8
static CNodeAddress AddrOf_44a(const CPathNode* n) { // the node's own address (+0x12 area, +0x14 index)
    CNodeAddress a;
    a.m_wAreaId = n->field_12;
    a.m_wNodeId = n->field_14;
    return a;
}

// static initializers: arrays whose element ctor (inline) sets a short to -1
// 0x899410 target: ??__Eg_9ea710@@YAXXZ
CNodeAddress g_9ea710[5000]; // 0x9ea710
// 0x899450 target: ??__EgS_9ef5bc@@YAXXZ
CNodeAddress gS_9ef5bc[8]; // 0x9ef5bc

unsigned int g_9e69e4; // 0x9e69e4

unsigned int gBranchDraft_9ef5dc; // 0x9ef5dc
float gD44a_9e68e0[64];           // 0x9e68e0
unsigned char gD44a_9e66a0[64];   // 0x9e66a0
float gD44a_9e67e0[64];           // 0x9e67e0
float gD44a_9e66e0[64];           // 0x9e66e0
short gD44a_9e6a68;               // 0x9e6a68

// 0x4507d0
void CPathNode::Func_4507d0(float a0, float a1, float a2) {
    field_8 = (int)(a0 * 8.0);
    field_a = (int)(a1 * 8.0);
    field_c = (int)(8.0 * a2);
}

// 0x450820
int CHashSlotAccessors::Func_450820(int a0) { return a0 & 511; }

// 0x450850
void CHashSlotAccessors::Func_450850(int a0) { field_4 = a0; }

// 0x450860
void CHashSlotAccessors::Func_450860(int a0) { field_0 = a0; }

// 0x450870
float Func_450870(float a0, float a1) { return (a0 / sqrt(a1)); }

// 0x4508a0
float CVector2D::Func_4508a0() { return (y * y + x * x); }

// 0x4508c0 target: ??XCVector2D@@QAEAAV0@M@Z
CVector2D& CVector2D::operator*=(float f) {
    x *= f;
    y *= f;
    return *this;
}

// 0x4508f0
bool CIntList8::Func_4508f0(CIntList8* p0) {
    if (field_0 < 8) {
        field_4[field_0] = p0->field_0;
        field_0++;
        return true;
    }
    return false;
}

// 0x450920
void RequestPathDataModel(int area, int flags) { RequestModel_408b00(area + 25511, flags); }
// clears the object at 0x9e6a90 (seven 0x48-int tables, eight ids -1); fields by offset
// 0x450940
void CPathFind::Func_450940() {
    g_9e6a84_450 = 0;
    this->m_nNumNodeSwitches = 0;
    m_loadAreaRequestPending = false;
    // the original clears 0x48 entries of each of the 7 tables, but m_pNaviLinks / m_aTempNodes hold 64 each:
    // the last two clears run on into the next table (m_aTempNodes, m_anNumNodes), sic
    for (int i = 0; i < 0x48; i++) {
        m_pPathNodes[i] = 0;
        m_pNaviNodes[i] = 0;
        m_pNodeLinks[i] = 0;
        m_pLinkLengths[i] = 0;
        m_pPathIntersections[i] = 0;
        m_pNaviLinks[i] = 0;
        m_aTempNodes[i] = 0;
    }
    for (int i = 0; i < 8; i++)
        m_interiorIDs[i] = -1;
}

// 0x4509d0
void CPathFind::Init() {}

// frees an area's node data (nodes +0x804, navi nodes +0x924, links +0xa44, navi links +0xda4, link lengths
// +0xb64, link flags +0xc84)
// 0x4509e0
void CPathFind::UnLoadNodes(int area) {
    if (m_pPathNodes[area]) RwFree(m_pPathNodes[area]);
    if (m_pNaviNodes[area]) RwFree(m_pNaviNodes[area]);
    if (m_pNodeLinks[area]) RwFree(m_pNodeLinks[area]);
    if (m_pNaviLinks[area]) RwFree(m_pNaviLinks[area]);
    if (m_pLinkLengths[area]) RwFree(m_pLinkLengths[area]);
    if (m_pPathIntersections[area]) RwFree(m_pPathIntersections[area]);
    m_pPathNodes[area] = 0;
    m_pNaviNodes[area] = 0;
    m_pNodeLinks[area] = 0;
    m_pNaviLinks[area] = 0;
    m_pLinkLengths[area] = 0;
    m_pPathIntersections[area] = 0;
}

// 0x450aa0
void CPathFind::RemoveNodeFromList(CPathNode* node) {
    CPathNode** previous = node->m_ppPrevNext;
    *previous = node->m_pNext;
    CPathNode* next = node->m_pNext;
    if (next)
        next->m_ppPrevNext = node->m_ppPrevNext;
    --this->m_totalNumNodesInPathFindHashTable;
}

// 0x450ad0
void CPathFind::AddNodeToList(CPathNode* param_2, unsigned short param_3) {
    short idx = (short)(param_3 & 0x1ff);
    CPathNode** piVar1 = &m_pathFindHashTable[idx];

    param_2->m_pNext = m_pathFindHashTable[idx];
    param_2->m_ppPrevNext = piVar1;
    if (*piVar1 != 0) {
        (*piVar1)->m_ppPrevNext = (CPathNode**)param_2;
    }
    *piVar1 = param_2;
    param_2->m_totalDistFromOrigin = param_3;
    this->m_totalNumNodesInPathFindHashTable = this->m_totalNumNodesInPathFindHashTable + 1;
    return;
}

// 0x450b10
bool __stdcall CPathFind::Func_450b10(unsigned int param_1, CNodeAddress param_2) {
    unsigned short idx = (unsigned short)param_1;
    CPathNode* iVar1 = gPaths.m_pPathNodes[idx] + (param_1 >> 16);
    int iVar4 = 0;
    int cnt = iVar1->m_nNumLinks;
    if (cnt > 0) {
        CAutoPilotNodeAddress* psVar3 = gPaths.m_pNodeLinks[idx] + iVar1->field_10;
        do {
            if (((short)psVar3->m_wAreaId == (short)param_2.m_wAreaId) && ((short)psVar3->m_wNodeId == (short)param_2.m_wNodeId)) {
                return true;
            }
            iVar4 = iVar4 + 1;
            psVar3 = psVar3 + 1;
        } while (iVar4 < cnt);
    }
    return false;
}

// 0x450b90
void CPathFind::AllocatePathFindInfoMem() {}

// 0x450ba0
void CPathFind::Func_450ba0(int a0, int a1, int a2, int a3, int a4, int a5, int a6, float a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15, int a16) {}

// 0x450bb0
void CPathFind::Func_450bb0(int a0, int a1, int a2, int a3, int a4, int a5, int a6, float a7, int a8, int a9, int a10, int a11) {}

// 0x450bc0
void CPathFind::Func_450bc0(int a0, int a1, int a2, float a3, float a4, float a5, float a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13) {}

// 0x450bd0
void CPathFind::Func_450bd0(int a0, int a1, int a2, float a3, float a4, float a5, float a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15, int a16) {}

// 0x450bf0
bool CPathFind::Func_450bf0(CPathNode* node, CPathNode* other) {
    CPathNode* param_2 = node;
    CPathNode* param_3 = other;
    CPathFind* param_1 = this;
    CPathNode* iVar1;
    unsigned int uVar2;
    int iVar3;
    CAutoPilotNodeAddress* puVar4;
    CPathNode* local_8;
    int n;

    do {
        iVar3 = 0;
        local_8 = 0;
        n = param_2->m_nNumLinks;
        if (iVar3 < n) {
            puVar4 = gPaths.m_pNodeLinks[(unsigned short)param_2->field_12] + param_2->field_10;
            do {
                uVar2 = puVar4->m_wAreaId;
                if (((((param_1->m_pPathNodes[uVar2] != 0) &&
                       (iVar1 = param_1->m_pPathNodes[uVar2] + puVar4->m_wNodeId, iVar1 != 0)) &&
                      (iVar1 != param_3)) &&
                     (iVar1->f1a_hi == 0 || (10 < iVar1->f1a_hi)))) {
                    if (local_8 != 0) {
                        return false;
                    }
                    local_8 = iVar1;
                }
                puVar4 = puVar4 + 1;
                iVar3++;
            } while (iVar3 < n);
        }
        if (local_8 == 0) {
            return true;
        }
        param_3 = param_2;
        param_2 = local_8;
    } while (true);
}

// 0x450cb0
void CPathFind::TidyUpNodeSwitchesAfterMission() { m_nNumNodeSwitches = m_nNumNodeSwitches >= 54 ? 54 : m_nNumNodeSwitches; }

// ecx unused: a static test on the node's behaviour type
// 0x450ce0
bool CPathFind::ThisNodeHasToBeSwitchedOff(CPathNode* p0) {
    if (p0->f1a_hi != 1 && p0->f1a_hi != 2) {
        return true;
    }
    return false;
}

// every loaded area's vehicle nodes (+0x804, count +0x10c4): node flag bit 2 (+0x19) cleared
// 0x450d00
void CPathFind::UnMarkAllRoadNodesAsDontWander() {
    for (int a = 0; a < 64; a++) {
        if (m_pPathNodes[a]) {
            for (int j = 0; j < m_anNumVehicleNodes[a]; j++) {
                CPathNode* node = &m_pPathNodes[a][j];
                node->f19_2 = false;
            }
        }
    }
}

// bit 1 of the link flags (+0xc84) of the link from node a to node b (false when either area is not loaded
// or there is no such link)
// 0x450d70
bool CPathFind::LinkFlag2_450d70(unsigned a, unsigned b) {
    CPathNode** nodes = m_pPathNodes;
    if (!nodes[a & 0xffff] || !nodes[b & 0xffff])
        return false;
    CPathNode* n = nodes[a & 0xffff] + (a >> 16);
    for (short k = 0; k < n->m_nNumLinks; k++) {
        CNodeAddress* l = (CNodeAddress*)m_pNodeLinks[a & 0xffff] + (k + n->field_10);
        if (l->m_wAreaId == (unsigned short)b && l->m_wNodeId == (unsigned short)(b >> 16))
            return ((CPathIntersectionInfo*)m_pPathIntersections[a & 0xffff] + n->field_10 + k)->m_bPedTrafficLight;
    }
    return false;
}

// 0x450e40
bool CVehicle::Func_450e40() {
    if (m_status != 2 && m_status != 3)
        return false;

    CAutoPilotNodeAddress current = this->m_autoPilot.m_currentAddress;
    if (!gPaths.m_pPathNodes[current.m_wAreaId])
        return false;
    if (!gPaths.m_pPathNodes[this->m_autoPilot.m_startingRouteNode.m_wAreaId])
        return false;
    if (HasTrafficLightOnPathLink_450(current, this->m_autoPilot.m_startingRouteNode))
        return true;

    if (this->m_autoPilot.m_endingRouteNode.m_wAreaId == 0xffff)
        return false;
    if (!gPaths.m_pPathNodes[this->m_autoPilot.m_endingRouteNode.m_wAreaId])
        return false;
    return HasTrafficLightOnPathLink_450(this->m_autoPilot.m_endingRouteNode, current);
}

// bit 0 of the link flags (+0xc84) of the link from node a to node b
// 0x4510d0
bool CPathFind::LinkFlag1_4510d0(unsigned a, unsigned b) {
    CPathNode** nodes = m_pPathNodes;
    if (!nodes[a & 0xffff] || !nodes[b & 0xffff])
        return false;
    CPathNode* n = nodes[a & 0xffff] + (a >> 16);
    for (short k = 0; k < n->m_nNumLinks; k++) {
        CNodeAddress* l = (CNodeAddress*)m_pNodeLinks[a & 0xffff] + (k + n->field_10);
        if (l->m_wAreaId == (unsigned short)b && l->m_wNodeId == (unsigned short)(b >> 16))
            return ((CPathIntersectionInfo*)m_pPathIntersections[a & 0xffff] + n->field_10 + k)->m_bRoadCross;
    }
    return false;
}

// 0x451190
int __stdcall GetPathAreaIndex(float x, float y) {
    int column = ClampPathCoordinate_4511(x);
    return column + ClampPathCoordinate_4511(y) * 8;
}

// 0x4511f0
int CPathFind::ColumnFromCoordinate(float x) {
    return ClampPathCoordinate_4511(x);
}

// 0x451220
int CPathFind::RowFromCoordinate(float y) {
    return ClampPathCoordinate_4511(y);
}

// 0x451250
float CPathFind::ColumnMin(int a0) { return a0 * 750.0 - 3000.0; }

// 0x451270
float CPathFind::RowMin(int a0) { return a0 * 750.0 - 3000.0; }

// 0x451290
void CPathFind::FindStartPointOfRegion(int xi, int yi, float* x, float* y) {
    *x = (float)(xi * 750.0 - 3000.0);
    *y = (float)(yi * 750.0 - 3000.0);
}

// 0x4512c0
void CPathFind::Func_4512c0(float param_2, float param_3, float param_4, float param_5, int a4) {
    char param_6 = (char)a4;
    float fVar1;
    float fVar2;
    int iVar5;
    int area = 0;
    int local_8;

    fVar2 = (float)0.125;
    local_8 = 0x40;
    do {
        if ((this->m_pPathNodes[area] != 0) && (iVar5 = 0, 0 < this->m_anNumCarPathLinks[area])) {
            CCarPathLink* link = this->m_pNaviNodes[area];
            do {
                fVar1 = (float)(int)link[iVar5].x * fVar2;
                if ((((param_2 < fVar1) && (fVar1 < param_3)) &&
                     (fVar1 = (float)(int)link[iVar5].y * fVar2, param_4 < fVar1)) &&
                    (fVar1 < param_5)) {
                    link[iVar5].flags = link[iVar5].flags ^ (param_6 * '\x04' ^ link[iVar5].flags) & 4;
                }
                iVar5 = iVar5 + 1;
            } while (iVar5 < this->m_anNumCarPathLinks[area]);
        }
        area = area + 1;
        local_8 = local_8 + -1;
    } while (local_8 != 0);
    return;
}
// moves (x, y) sideways by the lane offsets packed in `lanes` (low / high nibble - 7), scaled by the
// narrower width (+0x16) of the two nodes (addresses: area | node << 16)
// 0x451390
void CPathFind::AddLaneOffset(unsigned a, unsigned b, short lanes, float* x, float* y) {
    unsigned short ia = (unsigned short)a, ib = (unsigned short)b;
    if (ia == 0xffff)
        return;
    CPathNode** sa = m_pPathNodes + ia;
    if (!*sa)
        return;
    if (ib == 0xffff)
        return;
    CPathNode** sb = m_pPathNodes + ib;
    if (!*sb)
        return;
    CPathNode* na = *sa + (a >> 16);
    CPathNode* nb = *sb + (b >> 16);
    unsigned char w = na->field_16 < nb->field_16 ? na->field_16 : nb->field_16;
    *x = *x + (((lanes & 0xf) - 7) * w) * 0.00775f;
    w = na->field_16 < nb->field_16 ? na->field_16 : nb->field_16;
    *y = 0.00775f * ((((lanes >> 4) & 0xf) - 7) * w) + *y;
}

// a car path link's lane width from its lane counts (+0xb bits 0-2 / 3-5) or its width byte (+0xa)
// 0x451470
float CCarPathLink::OneWayLaneOffset() {
    unsigned char f = field_b;
    if (!(f & 7))
        return 0.5 - ((f >> 3) & 7) * 0.5;
    if (!(f & 0x38))
        return 0.5 - (f & 7) * 0.5;
    return field_a / 86.4000015258789 + 0.5;
}

// marks the path node areas (750 m squares from -3000) within r of (x, y)
// 0x4514f0
void __stdcall MarkRegionsForCoors_4514f0(float x, float y, float, float r) { // original: thiscall member (this unused), ret 0x10
    float t = x - r;
    int x0 = PathAreaD_4514((t - -3000.0) / 750.0);
    t = x + r;
    int x1 = PathAreaD_4514((t - -3000.0) / 750.0);
    t = y - r;
    int y0 = PathAreaD_4514((t - -3000.0) / 750.0);
    t = y + r;
    int y1 = PathAreaD_4514((t - -3000.0) / 750.0);
    for (int i = x0; i <= x1; i++)
        if (y0 <= y1)
            memset(&gPathAreaRequested_9e6a28[i][y0], 1, y1 - y0 + 1);
}

// 0x451650
void CPathFind::SetPathsNeededAtPosition(float* p0) {
    // the original copies the three words as integers
    memcpy(&gPathExtraPos_9ef5b0[0], &p0[0], 4);
    memcpy(&gPathExtraPos_9ef5b0[1], &p0[1], 4);
    memcpy(&gPathExtraPos_9ef5b0[2], &p0[2], 4);
    g_9e6a6f = 1;
}

// 0x451680
void CPathFind::ReleaseRequestedNodes() { m_loadAreaRequestPending = 0; }

// 0x451690
bool CPathFind::ArePathsLoaded(float minX, float maxX, float minY, float maxY) {
    int firstX = (int)((minX - (-3000.0)) / 750.0);
    firstX = firstX > 0 ? firstX : 0;
    if (firstX >= 7) firstX = 7;
    int firstY = (int)((minY - (-3000.0)) / 750.0);
    firstY = firstY > 0 ? firstY : 0;
    if (firstY >= 7) firstY = 7;
    int lastX = (int)((maxX - (-3000.0)) / 750.0);
    lastX = lastX > 0 ? lastX : 0;
    if (lastX >= 7) lastX = 7;
    int lastY = (int)((maxY - (-3000.0)) / 750.0);
    lastY = lastY > 0 ? lastY : 0;
    if (lastY >= 7) lastY = 7;
    for (int x = firstX; x <= lastX; ++x) {
        for (int y = firstY; y <= lastY; ++y) {
            if (!m_pPathNodes[x + y * 8])
                return false;
        }
    }
    return true;
}

// requests the path node areas (750 m squares) within 350 m of the position
// 0x451780
void CPathFind::LoadSceneForPathNodes(float x, float y, float) {
    memset(gPathAreaRequested_9e6a28, 0, 0x40);
    int x0 = PathArea_451((float)((x - 350.0 - -3000.0) / 750.0));
    int x1 = PathArea_451((float)((x + 350.0 - -3000.0) / 750.0));
    int y0 = PathArea_451((float)((y - 350.0 - -3000.0) / 750.0));
    int y1 = PathArea_451((float)((y + 350.0 - -3000.0) / 750.0));
    for (int i = x0; i <= x1; i++)
        if (y0 <= y1)
            memset(&gPathAreaRequested_9e6a28[i][y0], 1, y1 - y0 + 1);
    for (int i = 0; i < 8; i++)
        for (int j = 0; j < 8; j++)
            if (gPathAreaRequested_9e6a28[i][j])
                RequestModel_408b00(0x63a7 + i + j * 8, 0);
}

// 0x451930
void CPathFind::StartNewInterior(unsigned int param_2) {
    CPathFind* param_1 = this;
    int iVar1;

    g_9e69e4 = param_2;
    gD44a_9e6a88 = 1;
    gD44a_9e651c = 0;
    g_9e6518 = 0;
    gD44a_9e69e0 = 0;
    iVar1 = this->m_interiorIDs[0];
    while (iVar1 != -1) {
        gD44a_9e69e0 = gD44a_9e69e0 + 1;
        iVar1 = param_1->m_interiorIDs[gD44a_9e69e0];
    }
    return;
}

// 0x451980
void CPathFind::Func_451980(int param_1, int param_2) { // ecx = gPaths at every call site (0x5ab1a0), unused
    int iVar2 = 0;
    int iVar3 = param_1 * 6;
    char cVar1 = gInteriorLinks_9e6520[iVar3];
    while ((cVar1 >= 0) && (iVar2 < 6)) {
        iVar2 = iVar2 + 1;
        cVar1 = gInteriorLinks_9e6520[iVar2 + iVar3];
    }
    gInteriorLinks_9e6520[iVar2 + iVar3] = (char)param_2;
    iVar3 = 0;
    int idx2 = param_2 * 6;
    cVar1 = gInteriorLinks_9e6520[idx2];
    while ((cVar1 >= 0) && (iVar3 < 6)) {
        iVar3 = iVar3 + 1;
        cVar1 = gInteriorLinks_9e6520[iVar3 + idx2];
    }
    gInteriorLinks_9e6520[iVar3 + idx2] = (char)param_1;
}

// 0x4519e0
void CPathFind::AddInteriorLinkToExternalNode(int a0, int a1) {
    g_9e64f8[g_9e6518] = a0;
    gS_9ef5bc[g_9e6518] = *(CNodeAddress*)&a1;
    g_9e6518 = g_9e6518 + 1;
}

// 0x451a10
void CPathFind::Func_451a10(int param_1) { // ecx = gPaths at the call sites, unused
    int iVar1 = gD44a_9e651c;
    int iVar4 = 0;
    if (0 < iVar1) {
        do {
            int iVar2 = 0;
            do {
                if ((iVar4 == param_1) || ((int)gInteriorLinks_9e6520[iVar4 * 6 + iVar2] == param_1)) {
                    gInteriorLinks_9e6520[iVar4 * 6 + iVar2] = (char)0xff;
                }
                iVar2 = iVar2 + 1;
            } while (iVar2 < 6);
            iVar4 = iVar4 + 1;
        } while (iVar4 < iVar1);
    }
}
// 0x451a60
void AddPathInteriorLink(char a, char id) {
    int i;
    for (i = 0; i < 6; ++i)
        if (gInteriorLinks_9e6520[(signed char)id * 6 + i] == a)
            return;
    for (i = 0; i < 6; ++i)
        if (gInteriorLinks_9e6520[(signed char)id * 6 + i] < 0) {
            gInteriorLinks_9e6520[(signed char)id * 6 + i] = a;
            return;
        }
}

// 0x451aa0
void CPathFind::AddDynamicLinkBetween2Nodes_For1Node(unsigned int param_2, unsigned int param_3) {
    CPathFind* param_1 = this;
    short sVar3;
    unsigned int uVar4;
    CAutoPilotNodeAddress* links; // m_pNodeLinks[area]: 4-byte entries
    unsigned char* lengths;       // m_pLinkLengths[area]: one byte per link
    unsigned char* intersections; // m_pPathIntersections[area]: one byte per link
    int* piVar6;
    int iVar7;
    int iVar8;
    int iVar9;
    int iVar10;
    int local_10;
    int local_c;

    uVar4 = param_2 & 0xffff;
    links = param_1->m_pNodeLinks[uVar4];
    lengths = (unsigned char*)param_1->m_pLinkLengths[uVar4];
    intersections = (unsigned char*)param_1->m_pPathIntersections[uVar4];
    iVar8 = param_1->m_anNumAddresses[uVar4];
    CPathNode* iVar1 = param_1->m_pPathNodes[uVar4] + (param_2 >> 0x10);
    iVar9 = (int)iVar1->field_10;
    iVar7 = iVar9;
    if (iVar9 < iVar8) {
        iVar10 = iVar8; // sic: the low short of each dword; a 12-dword stride
        iVar7 = 0;
        sVar3 = (short)links[iVar10].m_wAreaId;
        while (sVar3 != -1) {
            iVar10 = iVar10 + 12;
            iVar7 = iVar7 + 1;
            sVar3 = (short)links[iVar10].m_wAreaId;
        }
        iVar7 = param_1->m_anNumAddresses[uVar4] + iVar7 * 0xc;
        iVar8 = 0;
        if (iVar1->m_nNumLinks != 0) {
            local_10 = iVar7;
            local_c = iVar9;
            do {
                links[local_10] = links[local_c];
                lengths[iVar8 + iVar7] = lengths[iVar8 + iVar9];
                intersections[iVar8 + iVar7] = intersections[iVar8 + iVar9];
                local_c = local_c + 1;
                local_10 = local_10 + 1;
                iVar8 = iVar8 + 1;
            } while (iVar8 < (int)iVar1->m_nNumLinks);
        }
        if (uVar4 < 0x40) {
            iVar8 = 0;
            piVar6 = &param_1->field_1544[uVar4 * 0x10];
            do {
                if (*piVar6 < 0) {
                    iVar8 = iVar8 + uVar4 * 0x10;
                    param_1->field_1544[iVar8] = (int)iVar1->field_10;
                    param_1->field_2544[iVar8] = iVar7;
                    break;
                }
                iVar8 = iVar8 + 1;
                piVar6 = piVar6 + 1;
            } while (iVar8 < 0x10);
        }
    }
    links[iVar1->m_nNumLinks + iVar7].SetRaw(param_3);
    lengths[iVar1->m_nNumLinks + iVar7] = 5;
    intersections[iVar1->m_nNumLinks + iVar7] = 0;
    iVar1->field_10 = (short)iVar7;
    iVar1->m_nNumLinks = iVar1->m_nNumLinks + 1;
    return;
}

// 0x451c30
void CPathFind::RemoveInterior(int param_2) {
    CPathFind* param_1 = this;
    int local_93f584 = 0;
    do {
        int area = 64 + local_93f584; // the interior's node area (its m_interiorIDs slot is local_93f584)
        if (param_1->m_interiorIDs[local_93f584] == param_2) {
            const int linksPerArea = 16;
            param_1->m_interiorIDs[local_93f584] = 0xffffffff;
            int scanArea = 0; // node area being scanned, 0..63 (was piVar10 + local_c)
            do {
                if ((param_1->m_pPathNodes[scanArea] != 0) && (param_1->m_anNumVehicleNodes[scanArea] < param_1->m_anNumNodes[scanArea])) {
                    int local_20 = param_1->m_anNumVehicleNodes[scanArea];
                    do {
                        CPathNode* node = param_1->m_pPathNodes[scanArea] + local_20;
                        if (param_1->m_anNumAddresses[scanArea] <= node->field_10) {
                            bool bVar3 = false;
                            bool bVar4 = false;
                            int local_93f578 = 0;
                            if (node->m_nNumLinks != 0) {
                                do {
                                    unsigned int uVar2 = param_1->m_pNodeLinks[scanArea][node->field_10 + local_93f578].Raw();
                                    if ((uVar2 & 0xffff) == (unsigned int)(local_93f584 + 64)) {
                                        int iVar6 = local_93f578;
                                        if (local_93f578 < (int)node->m_nNumLinks - 1) {
                                            do {
                                                int iVar8 = node->field_10 + iVar6;
                                                // sic: the asm (0x451d16) indexes the area table itself (this + 0xa44), not the area's links
                                                param_1->m_pNodeLinks[iVar8] = param_1->m_pNodeLinks[iVar8 + 1];
                                                iVar6 = iVar6 + 1;
                                            } while (iVar6 < (int)node->m_nNumLinks - 1);
                                        }
                                        unsigned int bVar1 = node->m_nNumLinks; // low nibble of the byte at +0x18 (the flags above it are kept)
                                        bVar3 = true;
                                        node->m_nNumLinks = ((bVar1 - 1) ^ bVar1) & 0xf ^ bVar1;
                                        local_93f578 = local_93f578 - 1;
                                    } else {
                                        unsigned short local_2c = (unsigned short)uVar2;
                                        if (0x3f < local_2c) {
                                            bVar4 = true;
                                        }
                                    }
                                    local_93f578 = local_93f578 + 1;
                                } while (local_93f578 < (int)node->m_nNumLinks);
                                if (bVar3 && !bVar4) {
                                    int iVar6 = 0;
                                    do {
                                        int base = node->field_10 + iVar6;
                                        param_1->m_pNodeLinks[scanArea][base].m_wAreaId = 0xffff;
                                        param_1->m_pNodeLinks[scanArea][base + 1].m_wAreaId = 0xffff;
                                        param_1->m_pNodeLinks[scanArea][base + 2].m_wAreaId = 0xffff;
                                        param_1->m_pNodeLinks[scanArea][base + 3].m_wAreaId = 0xffff;
                                        param_1->m_pNodeLinks[scanArea][base + 4].m_wAreaId = 0xffff;
                                        param_1->m_pNodeLinks[scanArea][base + 5].m_wAreaId = 0xffff;
                                        iVar6 = iVar6 + 6;
                                    } while (iVar6 < 0xc);
                                    iVar6 = 0;
                                    int* piVar9 = &param_1->field_2544[scanArea * linksPerArea];
                                    do {
                                        if (*piVar9 == node->field_10) {
                                            node->field_10 = (unsigned short)param_1->field_1544[scanArea * linksPerArea + iVar6];
                                            param_1->field_1544[scanArea * linksPerArea + iVar6] = 0xffffffff;
                                            param_1->field_2544[scanArea * linksPerArea + iVar6] = 0xffffffff;
                                            break;
                                        }
                                        iVar6 = iVar6 + 1;
                                        piVar9 = piVar9 + 1;
                                    } while (iVar6 < linksPerArea);
                                }
                            }
                        }
                        local_20 = local_20 + 1;
                    } while (local_20 < param_1->m_anNumNodes[scanArea]);
                }
                scanArea = scanArea + 1;
            } while (scanArea < 64);
            RwFree(param_1->m_pPathNodes[area]);
            param_1->m_pPathNodes[area] = 0;
            RwFree(param_1->m_pNodeLinks[area]);
            param_1->m_pNodeLinks[area] = 0;
            RwFree(param_1->m_pLinkLengths[area]);
            param_1->m_pLinkLengths[area] = 0;
            RwFree(param_1->m_pPathIntersections[area]);
            param_1->m_pPathIntersections[area] = 0;
            param_1->m_anNumNodes[area] = 0;
            param_1->m_anNumVehicleNodes[area] = 0;
            param_1->m_anNumPedNodes[area] = 0;
            param_1->m_anNumCarPathLinks[area] = 0;
            param_1->m_anNumAddresses[area] = 0;
        }
        local_93f584 = local_93f584 + 1;
    } while (local_93f584 <= 7);
}

// 0x451f00
float Func_451f00(float a0) { return (1.0f / sqrt(a0)); }

// 0x451f20
void CVector2D::Normalise() {
    float sq = x * x + y * y;
    if (sq <= 0.0f) {
        x = 1.0f;
        return;
    }
    float inv = 1.0f / sqrt(sq);
    x = x * inv;
    y = inv * y;
}

// 0x451f80
void RemovePathDataModel(int area) { StreamingRemoveModel(area + 25511); }

// name: Android CPathFind::ReInit (ReleaseRequestedNodes inlined)
// 0x451fa0
void CPathFind::ReInit() {
    m_loadAreaRequestPending = 0;
    m_nNumNodeSwitches = 0;
}

// 0x451fb0
void CPathFind::TrimRouteStart(CVector position, CAutoPilotNodeAddress* route, short* count) {
    if (*count < 2)
        return;
    CPathNode** areas = m_pPathNodes;
    if (!areas[route[0].m_wAreaId])
        return;
    if (!areas[route[1].m_wAreaId])
        return;
    CPathNode* first = areas[route[0].m_wAreaId] + route[0].m_wNodeId;
    CPathNode* second = areas[route[1].m_wAreaId] + route[1].m_wNodeId;
    float by = (float)(second->field_a * 0.125) - position.y;
    float ay = (float)(first->field_a * 0.125) - position.y;
    float bx = (float)(second->field_8 * 0.125) - position.x;
    float ax = (float)(first->field_8 * 0.125) - position.x;
    if (ax * bx + ay * by < 0.0f) {
        --*count;
        for (short i = 0; i < *count; ++i)
            route[i] = route[i + 1];
    }
}

// 0x4520f0
void CPathFind::Func_4520f0(char param_2) {
    int local_10 = 0x40;
    int area = 0;
    int iVar9 = 0x40;
    int iVar7 = 0;
    do {
        if (param_2 == '\0') {
            iVar9 = this->m_anNumVehicleNodes[area];
            iVar7 = 0;
        } else if (param_2 == '\x01') {
            iVar7 = this->m_anNumVehicleNodes[area];
            iVar9 = this->m_anNumNodes[area];
        }
        if (iVar7 < iVar9) {
            CPathNode* node = this->m_pPathNodes[area] + iVar7;
            int iVar8 = iVar9 - iVar7;
            do {
                node->field_17 = 0;
                node = node + 1;
                iVar8 = iVar8 - 1;
            } while (iVar8 != 0);
        }
        area = area + 1;
        local_10 = local_10 - 1;
    } while (local_10 != 0);

    char cVar2 = '\0';
    local_10 = iVar9;
    int local_c = iVar7;
    do {
        cVar2 = cVar2 + 1;
        int local_93f578 = 0;
        area = 0;
        CPathNode* puVar5 = 0;
        while (true) {
            if (param_2 == '\0') {
                iVar9 = this->m_anNumVehicleNodes[area];
                iVar7 = 0;
                local_10 = iVar9;
                local_c = iVar7;
            } else if (param_2 == '\x01') {
                iVar7 = this->m_anNumVehicleNodes[area];
                iVar9 = this->m_anNumNodes[area];
                local_10 = iVar9;
                local_c = iVar7;
            }
            if (iVar7 < iVar9) {
                puVar5 = this->m_pPathNodes[area] + iVar7;
                int iVar4 = iVar7;
                while (puVar5->field_17 != '\0') {
                    iVar4 = iVar4 + 1;
                    puVar5 = puVar5 + 1;
                    if (iVar9 <= iVar4) {
                        puVar5 = 0;
                        break;
                    }
                }
                if (puVar5 != 0) break;
            }
            local_93f578 = local_93f578 + 1;
            area = area + 1;
            if (0x3f < local_93f578) {
                return;
            }
        }
        puVar5->m_pNext = 0;
        puVar5->field_17 = cVar2;
        do {
            CPathNode* puVar12 = puVar5->m_pNext;
            short sVar10 = 0;
            if (puVar5->m_nNumLinks != 0) {
                int iVar4 = 0;
                do {
                    unsigned int uVar3 = this->m_pNodeLinks[(unsigned int)(unsigned short)puVar5->field_12][puVar5->field_10 + iVar4].Raw();
                    unsigned int uVar6 = uVar3 >> 16;
                    CPathNode* nodeBase = this->m_pPathNodes[(uVar3 & 0xffff)];
                    CPathNode* puVar1 = nodeBase + uVar6;
                    if (puVar1->field_17 == '\0') {
                        puVar1->field_17 = cVar2;
                        if (cVar2 == '\0') {
                            puVar1->field_17 = (char)0x80;
                        }
                        puVar1->m_pNext = puVar12;
                        puVar12 = puVar1;
                    }
                    sVar10 = sVar10 + 1;
                    iVar4 = (int)sVar10;
                    iVar7 = local_c;
                    iVar9 = local_10;
                } while (iVar4 < (int)puVar5->m_nNumLinks);
            }
            puVar5 = puVar12;
        } while (puVar5 != 0);
    } while (true);
}
// a ped spawn point on a random link of a random node of the area around (px, py): up to 300 nodes
// (spawn rate above a random density), 5 points on each link; a visible point lies between minR and maxR,
// an unseen one (half the time) between minOff and maxOff; then placed on the ground (within 3 m)
// 0x452280
bool CPathFind::GeneratePedCreationCoors(float px, float py, float minR, float maxR, float minOff,
                                         float maxOff, CVector* out, int* nodeA, int* nodeB, float* t,
                                         bool anyNodes, CMatrix* cam) {
    float r = (float)((rand() & 0xffff) * 3.0517578125e-05);
    int density = (int)(r * 15.0);
    float farDist = (float)(maxR + 30.0);
    float farSq = farDist * farDist;
    int ax = (int)((px - -3000.0) / 750.0);
    ax = ax <= 0 ? 0 : ax;
    if (ax >= 7)
        ax = 7;
    int ay = (int)((py - -3000.0) / 750.0);
    ay = ay <= 0 ? 0 : ay;
    if (ay >= 7)
        ay = 7;
    int area = ax + ay * 8;
    CPathNode** nodes = m_pPathNodes;
    int* numPed = m_anNumPedNodes;
    int* firstPed = m_anNumVehicleNodes;
    char** linkFlags = m_pPathIntersections;
    unsigned** links = (unsigned**)m_pNodeLinks;
    for (int tries = 0; tries < 300; tries++) {
        if (!nodes[area] || !numPed[area])
            continue;
        int idx = (rand() >> 6) % numPed[area] + firstPed[area];
        CPathNode* node = nodes[area] + idx;
        float dx = (float)(node->field_8 * 0.125) - px;
        float ny = (float)(node->field_a * 0.125);
        float dSq = (ny - py) * (ny - py) + dx * dx;
        if (!(dSq < farSq) || (int)node->f1a_lo <= density)
            continue;
        int numLinks = node->m_nNumLinks;
        for (int k = 0; k < numLinks; k++) {
            int li = node->field_10 + k;
            if (linkFlags[area][li] & 1)
                continue;
            unsigned la = links[area][li];
            if ((unsigned short)la >= 0x40 || !nodes[la & 0xffff])
                continue;
            CPathNode* other = nodes[la & 0xffff] + (la >> 16);
            if ((node->f18_5 || other->f18_5) && !anyNodes)
                continue;
            if ((int)other->f1a_lo <= density)
                continue;
            float d1 = sqrt(dSq);
            double oy = other->GetPos().y - py;
            double sy = (other->GetPos().y - py) * oy;
            double ox = other->GetPos().x - px;
            float d2Sq = (float)((other->GetPos().x - px) * ox + sy);
            if (!(maxR > d1) && !(sqrt(d2Sq) < maxR))
                continue;
            for (int n = 0; n < 5; n++) {
                float f = (float)((rand() & 0xff) * 0.00390625);
                *t = f;
                CVector a, b;
                a.x = (float)(other->field_8 * 0.125);
                a.y = (float)(other->field_a * 0.125);
                a.z = (float)(other->field_c * 0.125);
                b.x = (float)(node->field_8 * 0.125);
                b.y = (float)(node->field_a * 0.125);
                b.z = (float)(node->field_c * 0.125);
                float g = 1.0f - f;
                CVector p;
                p.x = g * b.x + f * a.x;
                p.y = g * b.y + f * a.y;
                p.z = g * b.z + f * a.z;
                float ex = p.x - px, ey = p.y - py;
                float d = sqrt(ex * ex + ey * ey);
                bool vis = cam ? gCamera.IsSphereVisibleM(&p, 2.0f, cam) : gCamera.IsSphereVisible(&p, 2.0f);
                if (vis) {
                    if (!(minR < d) || !(maxR > d))
                        continue;
                } else if (!(minOff < d) || !(maxOff > d) || !(rand() & 1))
                    continue;
                *nodeA = (unsigned short)node->field_12 | ((unsigned short)node->field_14 << 16);
                *nodeB = (unsigned short)other->field_12 | ((unsigned short)other->field_14 << 16); // (area, node) as one dword
                *out = p;
                bool found;
                float gz = GroundZ(p.x, p.y, (float)(p.z + 2.0), &found, 0);
                if (!found)
                    continue;
                if (!(fabs(gz - p.z) <= 3.0f))
                    return false;
                out->z = gz;
                return true;
            }
        }
    }
    return false;
}

// 0x4527c0
char CPathFind::Func_4527c0(float param_2, float param_3, CVector* param_4, short* param_5, short* param_6, float* param_7) {
    CPathFind* param_1 = this;
    (void)param_5;
    (void)param_6;
    unsigned int local_93f584 = 0;
    int uVar16 = (int)((param_2 + 3000.0) / 750.0);
    if (uVar16 < 0) uVar16 = 0;
    if (6 < uVar16) uVar16 = 7;
    int uVar17 = (int)((param_3 + 3000.0) / 750.0);
    if (uVar17 < 0) uVar17 = 0;
    if (6 < uVar17) uVar17 = 7;
    int iVar1 = uVar16 + uVar17 * 8;
    CVector* pfVar14 = param_4;
    do {
        if ((param_1->m_pPathNodes[iVar1] != 0) &&
            (param_1->m_anNumPedNodes[iVar1] != 0)) {
            int rnd = rand();
            CPathNode* iVar7 = param_1->m_pPathNodes[iVar1];
            int iVar19 = ((rnd >> 6) % param_1->m_anNumPedNodes[iVar1]) +
                         param_1->m_anNumVehicleNodes[iVar1];
            CPathNode* iVar18 = iVar7 + iVar19;
            float fVar13 = (float)0.125;
            float fVar11 = (float)(int)iVar18->field_8 * fVar13 - param_2;
            float fVar12 = (float)(int)iVar18->field_a * fVar13 - param_3;
            if ((fVar12 * fVar12 + fVar11 * fVar11 < 2500.0f) &&
                ((float)900.0 < (float)(int)iVar18->field_c * fVar13)) {
                if (iVar18->m_nNumLinks != 0) {
                    int local_c = 0;
                    do {
                        unsigned int link = param_1->m_pNodeLinks[iVar1][iVar18->field_10 + local_c].Raw();
                        if (((unsigned short)link < 0x40) && (param_1->m_pPathNodes[(link & 0xffff)] != 0)) {
                            iVar7 = param_1->m_pPathNodes[(link & 0xffff)] + (link >> 16);
                            int local_8 = 0;
                            do {
                                unsigned char bVar15 = (unsigned char)rand();
                                fVar12 = (float)bVar15 * (float)0.00390625;
                                *param_7 = fVar12;
                                short sVar3 = iVar7->field_a;
                                short sVar4 = iVar7->field_c;
                                fVar13 = (float)0.125;
                                short sVar5 = iVar18->field_a;
                                short sVar6 = iVar18->field_c;
                                fVar11 = 1.0f - fVar12;
                                pfVar14->x = fVar11 * (float)(int)iVar18->field_8 * fVar13 +
                                             fVar12 * (float)(int)iVar7->field_8 * fVar13;
                                pfVar14->y = (float)(int)sVar5 * fVar13 * fVar11 +
                                             (float)(int)sVar3 * fVar13 * fVar12;
                                pfVar14->z = fVar11 * (float)(int)sVar6 * fVar13 +
                                             fVar12 * (float)(int)sVar4 * fVar13;
                                char found = 0;
                                float fVar20 = GroundZ(pfVar14->x, pfVar14->y, pfVar14->z + (float)2.0, (bool*)&found, 0);
                                if (found != '\0') {
                                    fVar11 = fabsf(fVar20 - pfVar14->z);
                                    if (fVar11 < 3.0f) {
                                        pfVar14->z = fVar20;
                                        return 1;
                                    }
                                }
                                local_8 = local_8 + 1;
                            } while (local_8 < 5);
                        }
                        local_c = local_c + 1;
                    } while (local_c < (int)iVar18->m_nNumLinks);
                }
            }
        }
        local_93f584 = local_93f584 + 1;
    } while ((int)local_93f584 < 200);
    return 0;
}

// road density around (x, y): over the vehicle nodes within 80 m (per axis), each loaded link's 2D length
// times its lanes (both directions, navi node +0xb), / 2500
// 0x452b10
float CPathFind::CalcRoadDensity(float x, float y) {
    float sum = 0.0f;
    int a = 0;
    int areas = 0x40;
    do {
        if (m_pPathNodes[a] != 0 && m_anNumVehicleNodes[a] > 0) {
            int count = m_anNumVehicleNodes[a];
            CPathNode* psVar7 = m_pPathNodes[a];
            do {
                float nx = (float)(psVar7->field_8 * 0.125), ny = (float)(psVar7->field_a * 0.125);
                if (fabs(nx - x) < 80.0f && fabs(ny - y) < 80.0f && psVar7->m_nNumLinks != 0) {
                    unsigned links = psVar7->m_nNumLinks;
                    unsigned short* navi = m_pNaviLinks[a];
                    int idx = psVar7->field_10; // the link word index (was a byte offset, 2 per word)
                    unsigned* puVar4 = ((unsigned**)m_pNodeLinks)[a] + psVar7->field_10;
                    do {
                        if (m_pPathNodes[*puVar4 & 0xffff] != 0) {
                            CPathNode* o = &m_pPathNodes[*puVar4 & 0xffff][*puVar4 >> 16];
                            float dx = (float)(psVar7->field_8 * 0.125) - (float)(o->field_8 * 0.125);
                            float dy = (float)(psVar7->field_a * 0.125) - (float)(o->field_a * 0.125);
                            float d = sqrt(dx * dx + dy * dy);
                            unsigned uVar5 = navi[idx] >> 10;
                            if (m_pPathNodes[uVar5] != 0) {
                                unsigned char bVar1 = m_pNaviNodes[uVar5][navi[idx] & 0x3ff].field_b;
                                sum = sum + d * (float)(bVar1 & 7) + (float)(bVar1 >> 3 & 7) * d;
                            }
                        }
                        puVar4 = puVar4 + 1;
                        idx = idx + 1;
                        links--;
                    } while (links != 0);
                }
                psVar7 = psVar7 + 1;
                count--;
            } while (count != 0);
        }
        a++;
        areas--;
    } while (areas != 0);
    return sum / 2500.0f;
}

// distance of pos from the nearest of the node's links (segments to the linked nodes, link addresses at
// +0xa44[area] from index +0x10, count +0x18 bits 0-3); links into unloaded areas are skipped
// 0x452d50
float CPathFind::DistToNodeLinks(const CPathNode* node, CVector pos) {
    float best = 999999.875f;
    for (int i = 0; i < node->m_nNumLinks; i++) {
        unsigned l = ((unsigned**)m_pNodeLinks)[(unsigned short)node->field_12][node->field_10 + i];
        CPathNode* nodes = NodesOf((unsigned short)l);
        if (!nodes)
            continue;
        const CPathNode* n2 = nodes + (l >> 16);
        CVector a, b;
        a.x = (float)(node->field_8 * 0.125);
        a.y = (float)(node->field_a * 0.125);
        a.z = (float)(node->field_c * 0.125);
        b.y = (float)(n2->field_a * 0.125);
        b.z = (float)(n2->field_c * 0.125);
        b.x = (float)(n2->field_8 * 0.125);
        float d = DistSqPointSegment(a, b, pos);
        if (d <= best)
            best = d;
    }
    return sqrt(best);
}

// the area's nodes of the type (0 vehicle, 1 ped) are scored by distance (z counts 3 times; scaled 0.3) plus
// 0.2 * their distance to their links; the best under *best goes to out. a skips switched-off nodes
// (+0x18 bit 5), b nodes marked by 0x453540 (+0x19 bit 1), c must equal +0x18 bit 7
// 0x452e80
void CPathFind::FindNodeClosestInArea(unsigned short* out, unsigned short area, CVector pos, unsigned char type, float* best, char a, char b, unsigned char c, int) {
    if (!NodesOf(area))
        return;
    int i, end;
    if (type == 0) {
        end = m_anNumVehicleNodes[area];
        i = 0;
    } else if (type == 1) {
        i = m_anNumVehicleNodes[area];
        end = m_anNumNodes[area];
    } else
        i = end = type;
    for (; i < end; i++) {
        CPathNode* n = NodesOf(area) + i;
        if (a && n->f18_5)
            continue;
        if (b && n->f19_1)
            continue;
        if (c != n->f18_7)
            continue;
        float dy = fabs((float)(n->field_a * 0.125) - pos.y);
        float dx = fabs((float)(n->field_8 * 0.125) - pos.x);
        float dz = fabs((float)(n->field_c * 0.125) - pos.z);
        float s = (float)((dy + dx + dz * 3.0) * 0.3f);
        if (!(*best > s))
            continue;
        float t = (float)(DistToNodeLinks(n, pos) * 0.2f + s);
        if (*best > t) {
            *best = t;
            out[0] = area;
            out[1] = (unsigned short)i;
        }
    }
}

// the nearest node of the type to pos within maxDist: its own area, then rings of areas around it while
// they could be nearer (up to 4 rings), then (unless noInteriors) the interior areas 0x40..0x47
// 0x453020
CNodeAddress CPathFind::FindNodeClosestToCoors(CVector pos, unsigned char type, float maxDist, bool a, bool, bool b, bool c, bool noInteriors) {
    CNodeAddress r;
    unsigned short* out = &r.m_wAreaId;
    float best = maxDist;
    out[0] = 0xffff;
    int ax = PathAreaD_4514((pos.x - -3000.0) / 750.0);
    int ay = PathAreaD_4514((pos.y - -3000.0) / 750.0);
    float x0 = (float)(ax * 750.0 - 3000.0);
    float x1 = (float)((ax + 1) * 750.0 - 3000.0);
    float y0 = (float)(ay * 750.0 - 3000.0);
    float y1 = (float)((ay + 1) * 750.0 - 3000.0);
    float edge = x1 - pos.x;
    if (pos.x - x0 < edge)
        edge = pos.x - x0;
    if (pos.y - y0 < edge)
        edge = pos.y - y0;
    if (y1 - pos.y < edge)
        edge = y1 - pos.y;
    FindNodeClosestInArea(out, (unsigned short)(ax + ay * 8), pos, type, &best, a, b, c, noInteriors);
    if (edge < best) {
        int x = ax, y = ay, xe = ax + 1, top = ay + 1;
        for (int ring = 1; ring < 5; ring++) {
            y--;
            if ((unsigned)(x - 1) < 8)
                for (int r = y; r <= top; r++)
                    if ((unsigned)r < 8)
                        FindNodeClosestInArea(out, (unsigned short)(x - 1 + r * 8), pos, type, &best, a, b, c, noInteriors);
            if ((unsigned)xe < 8)
                for (int r = y; r <= top; r++)
                    if ((unsigned)r < 8)
                        FindNodeClosestInArea(out, (unsigned short)(xe + r * 8), pos, type, &best, a, b, c, noInteriors);
            if ((unsigned)y < 8)
                for (int k = x; k < xe; k++)
                    if ((unsigned)k < 8)
                        FindNodeClosestInArea(out, (unsigned short)(k + y * 8), pos, type, &best, a, b, c, noInteriors);
            if ((unsigned)top < 8)
                for (int k = x; k < xe; k++)
                    if ((unsigned)k < 8)
                        FindNodeClosestInArea(out, (unsigned short)(k + top * 8), pos, type, &best, a, b, c, noInteriors);
            edge += 750.0f;
            if (best < edge)
                break;
            x--;
            xe++;
            top++;
        }
    }
    if (!noInteriors)
        for (unsigned short ar = 0x40; ar < 0x48; ar++)
            FindNodeClosestInArea(out, ar, pos, type, &best, a, b, c, 0);
    return r;
}

// 0x4533f0
unsigned int* CPathFind::Func_4533f0(unsigned int* param_2, CVector pos, unsigned int param_6, float param_7, unsigned int param_8, unsigned int param_9, int param_10, unsigned int param_11, unsigned int param_12, unsigned int* param_13) {
    CPathFind* param_1 = this;
    int a = 0; // the area: m_pPathNodes[a], m_anNumVehicleNodes[a], m_anNumNodes[a]
    int local_c = 0x48;
    unsigned int uVar5 = param_6;
    unsigned int uVar6 = param_6;
    int iVar3 = param_10;
    do {
        if (m_pPathNodes[a] != 0) {
            if ((param_6 & 0xff) == 0) {
                uVar5 = m_anNumVehicleNodes[a];
                uVar6 = 0;
            } else if ((param_6 & 0xff) == 1) {
                uVar6 = m_anNumVehicleNodes[a];
                uVar5 = m_anNumNodes[a];
            }
            if ((int)uVar6 < (int)uVar5) {
                CPathNode* pn = m_pPathNodes[a] + uVar6;
                int iVar4 = uVar5 - uVar6;
                do {
                    pn->f19_1 = 0; // *(byte at +0x19) &= 0xfd
                    pn++;
                    iVar4 = iVar4 - 1;
                } while (iVar4 != 0);
            }
        }
        a++;
        local_c = local_c - 1;
    } while (local_c != 0);
    unsigned int* puVar2;
    while (true) {
        if (iVar3 < 1) {
            *(CNodeAddress*)param_2 = this->FindNodeClosestToCoors(pos, (unsigned char)param_6, param_7, param_8 != 0, param_9 != 0, true, param_11 != 0, false);
            return param_2;
        }
        uVar6 = this->FindNodeClosestToCoors(pos, (unsigned char)param_6, param_7, param_8 != 0, param_9 != 0, true, param_11 != 0, param_12 != 0).Raw();
        if (param_13 != 0) {
            *param_13 = uVar6;
        }
        if ((short)uVar6 == -1) break;
        param_1->m_pPathNodes[(uVar6 & 0xffff)][uVar6 >> 16].f19_1 = 1;
        iVar3 = iVar3 - 1;
    }
    *param_2 = uVar6;
    return param_2;
}

// the n nearest nodes of the type into out (marking each found node so the next search skips it)
// 0x453540
void CPathFind::FindNthNodesClosestToCoors(CVector pos, unsigned char type, int n, unsigned* out, float maxDist, char a, int unused, unsigned char c, char noInteriors) {
    for (int ar = 0; ar < 0x48; ar++) {
        if (!NodesOf(ar))
            continue;
        int i = 0, end = type;
        if (type == 0)
            end = m_anNumVehicleNodes[ar];
        else if (type == 1) {
            i = m_anNumVehicleNodes[ar];
            end = m_anNumNodes[ar];
        }
        for (; i < end; i++)
            NodesOf(ar)[i].f19_1 = 0;
    }
    for (; n > 0; n--) {
        CNodeAddress r = FindNodeClosestToCoors(pos, type, maxDist, a != 0, unused != 0, true, c != 0, noInteriors != 0);
        unsigned short addr[2] = {r.m_wAreaId, r.m_wNodeId};
        if (addr[0] == 0xffff)
            return;
        unsigned v = addr[0] | addr[1] << 16;
        NodesOf(addr[0])[addr[1]].f19_1 = 1;
        *out++ = v;
    }
}

// 0x453650
int CPathFind::Func_453650(float* param_2, float param_3, char param_4, int param_5, CNodeAddress* param_6, char param_7, unsigned int param_8, char param_9, unsigned int param_10, int) {
    CPathFind* param_1 = this;
    (void)param_8;
    float fVar5 = param_3;
    unsigned char bVar6 = (unsigned char)(param_10 & 0xff);
    float fVar4 = (float)0.125;
    int iVar9 = 0;
    int local_8 = 0; // the area index (the original walked m_anNumVehicleNodes with a pointer)
    int startIdx = 0;
    int endIdx = 0;
    do {
        CPathNode* base = param_1->m_pPathNodes[local_8];
        if (base != 0) {
            if (param_4 == '\0') {
                endIdx = param_1->m_anNumVehicleNodes[local_8];
                startIdx = 0;
            } else if (param_4 == '\x01') {
                startIdx = param_1->m_anNumVehicleNodes[local_8];
                endIdx = param_1->m_anNumNodes[local_8];
            }
            if (startIdx < endIdx) {
                int idx = startIdx;
                do {
                    CPathNode* iVar7 = base + idx;
                    if (((param_7 == '\0') || (iVar7->f18_5 == 0)) &&
                        ((param_9 == '\0') || (iVar7->f19_1 == 0)) &&
                        (bVar6 == iVar7->f18_7)) {
                        float fVar1 = *param_2 - (float)(int)iVar7->field_8 * fVar4;
                        float fVar2 = param_2[1] - (float)(int)iVar7->field_a * fVar4;
                        float fVar3 = param_2[2] - (float)(int)iVar7->field_c * fVar4;
                        if (fVar3 * fVar3 + fVar2 * fVar2 + fVar1 * fVar1 < fVar5 * fVar5) {
                            param_6[iVar9].m_wAreaId = (unsigned short)local_8;
                            param_6[iVar9].m_wNodeId = (unsigned short)idx;
                            iVar9 = iVar9 + 1;
                        }
                        if (iVar9 == param_5) {
                            return iVar9;
                        }
                    }
                    idx = idx + 1;
                } while (idx < endIdx);
            }
        }
        local_8 = local_8 + 1;
    } while (local_8 <= 0x47);
    return iVar9;
}

// (name from behaviour) the node of the type nearest pos by |dx| + |dy| + 3 |dz|, less 20 * (1 - cos)
// of the angle between (dirX, dirY) and the way to the node
// 0x4537e0
CNodeAddress CPathFind::FindNodeClosestToCoorsFavourDirection(CVector pos, int type, float dirX, float dirY) {
    CNodeAddress r;
    r.m_wAreaId = 0xffff;
    float len = sqrt(dirX * dirX + dirY * dirY);
    if (len == 0.0f) {
        dirX = 1.0f;
    } else {
        dirX /= len;
        dirY /= len;
    }
    float best = 10000.0f;
    r.m_wAreaId = 0xffff;
    int start = 0, end = type;
    for (int ar = 0; ar < 0x48; ar++) {
        if (!NodesOf(ar))
            continue;
        if ((unsigned char)type == 0) {
            end = m_anNumVehicleNodes[ar];
            start = 0;
        } else if ((unsigned char)type == 1) {
            start = m_anNumVehicleNodes[ar];
            end = m_anNumNodes[ar];
        }
        for (int i = start; i < end; i++) {
            CPathNode* n = NodesOf(ar) + i;
            float t0 = (float)fabs(n->field_8 * 0.125 - pos.x);
            float t1 = (float)fabs(n->field_a * 0.125 - pos.y);
            float d = (t0 + t1 + (float)(fabs(n->field_c * 0.125 - pos.z) * 3.0));
            if (!(d < best))
                continue;
            float dx = (float)(n->field_8 * 0.125 - pos.x), dy = (float)(n->field_a * 0.125 - pos.y);
            float l = sqrt(dx * dx + dy * dy);
            if (l == 0.0f) {
                dx = 1.0f;
            } else {
                dx /= l;
                dy /= l;
            }
            d = (float)(d - (dx * dirX + dy * dirY - 1.0) * 20.0);
            if (d < best) {
                best = d;
                r.m_wAreaId = (unsigned short)ar;
                r.m_wNodeId = (unsigned short)i;
            }
        }
    }
    return r;
}

// 0x453a60
void CPathFind::Func_453a60(float param_2, float param_3, float param_4, char param_5, unsigned int* param_6, unsigned int* param_7, float* param_8, float param_9, float param_10, char param_11, unsigned int param_12, unsigned char param_13) {
    CPathFind* param_1 = this;
    (void)param_12;
    float local_20 = 1e+04f;
    double fVar4 = 0.125;
    int* piVar7 = &param_1->m_anNumVehicleNodes[0];
    unsigned int local_8 = 0xffff;
    unsigned int local_24 = 0xffff;
    int local_93f578 = 0;
    int local_93f584 = 0;
    int local_10 = 0;
    do {
        if (param_1->m_pPathNodes[local_93f578] != 0) {
            if (param_5 == '\0') {
                local_93f584 = *piVar7;
                local_10 = 0;
            } else if (param_5 == '\x01') {
                local_10 = *piVar7;
                local_93f584 = piVar7[-0x48];
            }
            if (local_10 < local_93f584) {
                CPathNode* node = param_1->m_pPathNodes[local_93f578] + local_10;
                int iVar8 = local_10;
                do {
                    if (((param_11 == '\0') || (node->f18_5 == 0)) && (param_13 == node->f18_7)) {
                        float fA = (float)(int)node->field_a * fVar4;
                        float fB = (float)(int)node->field_8 * fVar4;
                        float fC = (float)(int)node->field_c * fVar4;
                        float fVar5 = (fabsf(fB - param_2) + fabsf(fA - param_3)) + fabsf(fC - param_4) * 3.0;
                        unsigned int local_38 = node->m_nNumLinks;
                        if ((fVar5 < local_20) && (local_38 != 0)) {
                            CAutoPilotNodeAddress* puVar9 = param_1->m_pNodeLinks[local_93f578] + node->field_10;
                            do {
                                unsigned int uVar3 = puVar9->Raw();
                                if (param_1->m_pPathNodes[(uVar3 & 0xffff)] != 0) {
                                    CPathNode* other = param_1->m_pPathNodes[(uVar3 & 0xffff)] + (uVar3 >> 16);
                                    if (((param_11 == '\0') || (other->f18_5 == 0)) &&
                                        (param_13 == other->f18_7)) {
                                        float dx = fB - (float)(int)other->field_8 * fVar4;
                                        float dy = fA - (float)(int)other->field_a * fVar4;
                                        float dz = fC - (float)(int)other->field_c * fVar4;
                                        float s = (dx * dx + dy * dy) + dz * dz;
                                        float fVar10 = sqrt(s);
                                        if (param_9 < fVar10) {
                                            local_8 = ((unsigned int)(unsigned short)iVar8 << 16) | (unsigned short)local_93f578;
                                            local_24 = uVar3;
                                            local_20 = fVar5;
                                        }
                                        fVar4 = 0.125;
                                    }
                                }
                                puVar9 = puVar9 + 1;
                                local_38 = local_38 - 1;
                            } while (local_38 != 0);
                        }
                    }
                    iVar8 = iVar8 + 1;
                    node = node + 1;
                } while (iVar8 < local_93f584);
            }
        }
        local_93f578 = local_93f578 + 1;
        piVar7 = piVar7 + 1;
    } while (local_93f578 < 0x48);
    if (param_10 <= local_20) {
        *(unsigned short*)param_6 = 0xffff;
        *(unsigned short*)param_7 = 0xffff;
        *param_8 = 0.0f;
        return;
    }
    *param_6 = local_8;
    *param_7 = local_24;
    // the heading from the second picked node to the first (nodes: x, y, z as shorts at +8, 1/8 m)
    CPathNode* n8 = param_1->m_pPathNodes[(local_8 & 0xffff)] + (local_8 >> 16);
    CPathNode* n24 = param_1->m_pPathNodes[(local_24 & 0xffff)] + (local_24 >> 16);
    float p24x = (float)(n24->field_8 * fVar4);
    float p24y = (float)(n24->field_a * fVar4);
    float p24z = (float)(n24->field_c * fVar4);
    float p8x = (float)(n8->field_8 * fVar4);
    float p8y = (float)(n8->field_a * fVar4);
    float p8z = (float)(n8->field_c * fVar4);
    CVector hv = CVector(p8x - p24x, p8y - p24y, p8z - p24z);
    hv.z = 0.0f;
    hv.Normalise();
    float ang = atan2(-hv.x, hv.y);
    *param_8 = (float)(ang * 180.0 / 3.1415927410125732);
}

// 0x453e30
// Partial reconstruction. Unwritten call paths stop at their original addresses.
float CPathFind::NodeHeading(int node) {
    unsigned int param_2 = (unsigned int)node;
    CPathFind* param_1 = this;
    CCarPathLink* iVar1;
    CCarPathLink* iVar2;
    unsigned char bVar3;
    float fVar4;
    unsigned int uVar5;
    unsigned int uVar6;
    unsigned int uVar7;
    int iVar8;
    CPathNode* nodeB; // the second node (was iVar8 after its first use as a count)
    unsigned short* puVar9;
    long double fVar10;
    CVector local_1c;
    int local_10;
    int local_c;
    CPathNode* local_8;

    uVar6 = param_2 & 0xffff;
    if ((intptr_t)param_1->m_pPathNodes[uVar6] == 0) {
        return (long double)0;
    }
    local_8 = param_1->m_pPathNodes[uVar6] + (param_2 >> 0x10);
    if (local_8->m_nNumLinks != 0) {
        iVar8 = local_8->m_nNumLinks - 1;
        local_c = 0;
        if (0 < iVar8) {
            puVar9 = param_1->m_pNaviLinks[uVar6] + local_8->field_10;
            do {
                uVar7 = (unsigned int)(*puVar9 >> 10);
                if ((intptr_t)param_1->m_pPathNodes[uVar7] != 0) {
                    uVar5 = *puVar9 & 0x3ff;
                    iVar2 = param_1->m_pNaviNodes[uVar7];
                    iVar1 = iVar2 + uVar5;
                    if (((short)iVar1->node.m_wAreaId == (short)param_2) &&
                        ((short)iVar1->node.m_wNodeId == (unsigned short)(param_2 >> 0x10))) {
                        bVar3 = iVar1->field_b & 0x38;
                    } else {
                        bVar3 = iVar1->field_b & 7;
                    }
                    if (bVar3 != 0) break;
                }
                local_c = local_c + 1;
                puVar9 = puVar9 + 1;
            } while (local_c < iVar8);
        }
        uVar6 = param_1->m_pNodeLinks[uVar6][local_8->field_10 + local_c].Raw();
        nodeB = param_1->m_pPathNodes[(uVar6 & 0xffff)];
        if (nodeB != 0) {
            nodeB = nodeB + (uVar6 >> 0x10);
            fVar4 = (float)0.125;
            local_10 = (int)nodeB->field_c;
            local_1c.x = (float)(int)nodeB->field_8 * fVar4 -
                         (float)(int)local_8->field_8 * fVar4;
            local_1c.y = (float)(int)nodeB->field_a * fVar4 -
                         (float)(int)local_8->field_a * fVar4;
            local_1c.z = 0;
            local_1c.Normalise();
            fVar10 = (long double)atan2(-local_1c.x, local_1c.y); // 0x8547ea is _CIatan2
            return (long double)(((float)fVar10 * (float)180.0) / (float)3.1415927410125732);
        }
    }
    return (long double)0;
}

// the node's loaded links to nodes whose +0x1a type (high nibble) is not 1 or 2
// 0x454000
int CPathFind::CountNeighboursToBeSwitchedOff(CPathNode* node) {
    int n = 0;
    int cnt = node->m_nNumLinks;
    if (cnt > 0) {
        unsigned* l = &((unsigned**)m_pNodeLinks)[(unsigned short)node->field_12][node->field_10];
        do {
            unsigned v = *l;
            CPathNode** tab = m_pPathNodes;
            if (!tab[(unsigned short)v])
                continue;
            unsigned char t = tab[(unsigned short)v][v >> 16].f1a_hi;
            if (t != 1 && t != 2)
                n++;
            l++;
        } while (--cnt != 0);
    }
    return n;
}

// 0x454080
uintptr_t CPathFind::MarkRoadNodeAsDontWander(unsigned int x, unsigned int y, unsigned int z) {
    // the three arguments are float bits; the result is written over the first one (the out pointer)
    CVector pos = CVector(*(float*)&x, *(float*)&y, *(float*)&z);
    CNodeAddress na = FindNodeClosestToCoors(pos, 0, 999999.9f, false, false, false, false, false);
    // eax: the flag byte's address, or the raw node address when there is none (no caller reads it)
    unsigned node = na.Raw();
    if ((unsigned short)node != 0xffff) {
        CPathNode* iVar2 = m_pPathNodes[(unsigned short)node] + (node >> 16);
        iVar2->f19_2 = 1;
        return (uintptr_t)&iVar2->m_flags19;
    }
    return node;
}

// 0x454110
// The point beside a path node on the carriageway edge: the node's position moved sideways (width byte +0x16,
// 0.0625 m per unit plus 2.7) along the normal of the link to its first neighbour; *flag tells whether the node exists.
CVector* CPathFind::NodeCoors_454110(CVector* out, int address, bool* ok) {
    CPathFind* pf = this; // raw arrays (m_pPathNodes +0x804, m_pNodeLinks +0xa44): the member form compiles worse (14.3% vs 15.0%)
    unsigned area = address & 0xffff;
    if ((unsigned short)address == 0xffff || (intptr_t)pf->m_pPathNodes[area] == 0) {
        if (ok != 0)
            *ok = false;
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
        return out;
    }
    if (ok != 0)
        *ok = true;
    unsigned idx = (unsigned)address >> 16;
    CPathNode* node = pf->m_pPathNodes[area] + idx;
    unsigned char width = node->field_16;
    if (width != 0 && node->m_nNumLinks != 0) {
        int sh = gPaths.m_pPathNodes[area][idx].field_10;
        unsigned link = ((CNodeAddress*)pf->m_pNodeLinks[area])[sh].Raw();
        if ((intptr_t)pf->m_pPathNodes[(link & 0xffff)] != 0) {
            CPathNode* node2 = pf->m_pPathNodes[(link & 0xffff)] + (link >> 16);
            CVector2D d;
            d.x = node2->GetPos().x - node->GetPos().x;
            d.y = node2->GetPos().y - node->GetPos().y;
            d.Normalise();
            if (d.x < 0.0f) {
                d.x = -d.x;
                d.y = -d.y;
            }
            float ox = -d.y;
            float scale = (float)(width * 0.0625 + 2.700000047683716);
            ox = ox * scale;
            float oy = d.x * scale;
            float oz = (float)(scale * 0.0);
            CVector p = node->GetPos();
            out->x = p.x + ox;
            out->y = p.y + oy;
            out->z = p.z + oz;
            return out;
        }
    }
    *out = node->GetPos();
    return out;
}

// 0x4542d0
// The same for the link from node param_3 to node param_4: *param_5 gets the link's heading in degrees; the point is
// beside the first node (just its position when that has no width).
CVector* CPathFind::Func_4542d0(CVector* param_2, unsigned int param_3, unsigned int param_4, float* param_5, unsigned char* param_6) {
    CPathFind* pf = this;
    if ((unsigned short)param_3 == 0xffff || (unsigned short)param_4 == 0xffff ||
        (intptr_t)pf->m_pPathNodes[(param_3 & 0xffff)] == 0 || (intptr_t)pf->m_pPathNodes[(param_4 & 0xffff)] == 0) {
        if (param_6 != 0)
            *param_6 = 0;
        param_2->x = 0.0f;
        param_2->y = 0.0f;
        param_2->z = 0.0f;
        return param_2;
    }
    if (param_6 != 0)
        *param_6 = 1;
    CPathNode* node1 = (CPathNode*)((char*)(intptr_t)pf->m_pPathNodes[(param_3 & 0xffff)] + (param_3 >> 16) * sizeof(CPathNode));
    char* node2 = (char*)(intptr_t)pf->m_pPathNodes[(param_4 & 0xffff)] + (param_4 >> 16) * sizeof(CPathNode);
    float dx = -(((CPathNode*)node2)->GetPos().x - node1->GetPos().x);
    float dy = ((CPathNode*)node2)->GetPos().y - node1->GetPos().y;
    float ang = atan2(dx, dy);
    *param_5 = (float)(ang * 180.0 / 3.1415927410125732);
    unsigned char width = node1->field_16;
    if (width == 0) {
        *param_2 = node1->GetPos();
        return param_2;
    }
    CVector n; // sic: the original normalises with an uninitialised z
    n.x = ((CPathNode*)node2)->GetPos().x - node1->GetPos().x;
    n.y = ((CPathNode*)node2)->GetPos().y - node1->GetPos().y;
    n.Normalise();
    float nx = -n.x;
    float scale = (float)(width * 0.0625 + 2.700000047683716);
    float ox = scale * n.y;
    float oy = nx * scale;
    float oz = (float)(scale * 0.0);
    CVector p = node1->GetPos();
    param_2->x = ox + p.x;
    param_2->y = p.y + oy;
    param_2->z = p.z + oz;
    return param_2;
}

// (forced, on an extra position, or every 512 ms) the path node areas around the player (350 m), the extra
// position and AI-driven vehicles (300 m) are requested; the forced box (+0x3c6c, rect +0x3c70) gets
// priority; areas no longer needed are removed
// 0x4544d0
void CPathFind::UnloadAll() {
    for (int x = 0; x < 8; ++x) {
        for (int y = 0; y < 8; ++y) {
            int area = y * 8 + x;
            if (m_pPathNodes[area])
                StreamingRemoveModel(0x63a7 + area);
        }
    }
}

// the node's position (1/8 units) moved sideways by the lane offsets packed in `lanes`, scaled by its
// width (+0x16); 0 for no node
// 0x454540
CVector* CPathFind::TakeWidthIntoAccountForWandering(CVector* out, unsigned addr, short lanes) { // name: gta-reversed CPathFind::TakeWidthIntoAccountForWandering (same body: node position + width * (nibble - 7) * 0.00775)
    if ((short)addr != -1 && NodesOf(addr & 0xffff)) {
        CPathNode* n = NodesOf(addr & 0xffff) + (addr >> 16);
        unsigned char w = n->field_16;
        out->x = n->field_8 * 0.125f + (int)(((lanes & 0xfu) - 7) * w) * 0.00775f;
        out->y = 0.00775f * (int)((((lanes >> 4) & 0xfu) - 7) * w) + n->field_a * 0.125f;
        out->z = n->field_c * 0.125f;
        return out;
    }
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    return out;
}

// 0x454630
void CPathFind::UpdateStreaming(char force) {
    if (!force && !g_9e6a6f && !((gPrevTimeInMs ^ gTimeMs) & ~0x1ffu))
        return;
    memset(gPathAreaRequested_9e6a28, 0, 0x40);
    memset(gPathAreaPriority_9e69e8, 0, 0x40);
    if (FindPlayerPed(-1)) {
        CVector t;
        CVector* p = FindPlayerCoors(&t, -1);
        MarkRegionsForCoors_4514f0(p->x, p->y, p->z, 350.0f);
    }
    if (g_9e6a6f) {
        MarkRegionsForCoors_4514f0(gPathExtraPos_9ef5b0[0], gPathExtraPos_9ef5b0[1], gPathExtraPos_9ef5b0[2], 300.0f);
        g_9e6a6f = 0;
    }
    ObjectPool<CVehiclePoolSlot>* vp = gVehiclePool;
    for (int i = vp->size; i;) {
        i--;
        CVehicle* v = &vp->objects[i];
        if (vp->flags[i].free || !v)
            continue;
        int t = v->m_nVehicleSubType;
        if (t == 3 || t == 4 || t == 5 || t == 6 || t == 8 || v->m_nCreatedBy != 2)
            continue;
        CVector* p = v->m_matrix ? &v->m_matrix->pos : v->m_placement.GetPos();
        MarkRegionsForCoors_4514f0(p->x, p->y, p->z, 300.0f);
    }
    if (m_loadAreaRequestPending) {
        float* r = &m_loadAreaRequestMinX;
        int x0 = PathAreaD_4514((r[0] - -3000.0) / 750.0);
        int x1 = PathAreaD_4514((r[1] - -3000.0) / 750.0);
        int y0 = PathAreaD_4514((r[2] - -3000.0) / 750.0);
        int y1 = PathAreaD_4514((r[3] - -3000.0) / 750.0);
        for (int x = x0; x <= x1; x++)
            if (y0 <= y1) {
                memset(&gPathAreaPriority_9e69e8[x][y0], 1, y1 - y0 + 1);
                memset(&gPathAreaRequested_9e6a28[x][y0], 1, y1 - y0 + 1);
            }
    }
    for (int x = 0; x < 8; x++)
        for (int y = 0; y < 8; y++) {
            int id = 0x63a7 + x + y * 8;
            if (!gPathAreaRequested_9e6a28[x][y]) {
                if (NodesOf(x + y * 8))
                    StreamingRemoveModel(id);
            } else if (!NodesOf(x + y * 8))
                if (gPathAreaPriority_9e69e8[x][y])
                    RequestModel_408b00(id, 4);
                else
                    RequestModel_408b00_b(id, 8); // second name: the original keeps two calls (MSVC merges equal calls)
        }
}

// 0x454930
void CPathFind::MakeRequestForNodesToBeLoaded(float param_2, float param_3, float param_4, float param_5) {
    this->m_loadAreaRequestMinX = param_2;
    this->m_loadAreaRequestPending = 1;
    this->m_loadAreaRequestMaxX = param_3;
    this->m_loadAreaRequestMinY = param_4;
    this->m_loadAreaRequestMaxY = param_5;
    this->UpdateStreaming(1);
}

// a vehicle node with flag 0x80 (+0x18) within radius (2D) of pos
// 0x4549a0
bool CPathFind::IsWaterNodeNearby(CVector pos, float radius) {
    for (int area = 0; area < 0x40; area++) {
        CPathNode* nodes = m_pPathNodes[area];
        if (!nodes)
            continue;
        int count = m_anNumVehicleNodes[area];
        for (int i = 0; i < count; i++) {
            CPathNode* n = nodes + i;
            if (!n->f18_7)
                continue;
            float sx = (float)(n->field_8 * 0.125);
            float sy = (float)(n->field_a * 0.125);
            float dx = pos.x - sx;
            float dy = pos.y - sy;
            if (radius > sqrt(dx * dx + dy * dy))
                return true;
        }
    }
    return false;
}

// 0x454a80
short* CPathFind::Func_454a80(short* param_1, float param_2, float param_3, float param_4,
                           unsigned char param_5, unsigned char param_6, unsigned char param_7, unsigned char param_8,
                           unsigned char param_9, unsigned char param_10, unsigned char param_11) {
    gD44a_9e68e0[gD44a_9e651c] = param_2;
    gD44a_9e66a0[gD44a_9e651c] = param_5;
    gD44a_9e67e0[gD44a_9e651c] = param_3;
    gInteriorLinks_9e6520[gD44a_9e651c * 6] = (char)param_6;
    gD44a_9e66e0[gD44a_9e651c] = param_4;
    gInteriorLinks_9e6520[gD44a_9e651c * 6 + 1] = (char)param_7;
    gInteriorLinks_9e6520[gD44a_9e651c * 6 + 2] = (char)param_8;
    gInteriorLinks_9e6520[gD44a_9e651c * 6 + 3] = (char)param_9;
    gInteriorLinks_9e6520[gD44a_9e651c * 6 + 4] = (char)param_10;
    gInteriorLinks_9e6520[gD44a_9e651c * 6 + 5] = (char)param_11;
    unsigned n = gD44a_9e651c;
    unsigned a = gD44a_9e69e0 + 64;
    param_1[1] = (short)n;
    n = n + 1;
    *param_1 = (short)a;
    gD44a_9e651c = n;
    return param_1;
}

// 0x454b10
CNodeAddress CPathFind::Func_454b10(int param_2) { // ecx = gPaths at the call sites, unused
    CVector pos;
    pos.x = gD44a_9e68e0[param_2];
    pos.y = gD44a_9e67e0[param_2];
    pos.z = gD44a_9e66e0[param_2];
    return gPaths.FindNodeClosestToCoors(pos, 1, 3.0f, 0, 0, 0, 0, 1);
}

// 0x454b80
void Func_454b80(unsigned int param_1, char param_2, unsigned short param_3, unsigned short param_4, int param_5, int* param_6) {
    // param_5: an interior area (0..7), stored from area 64 on
    CAutoPilotNodeAddress* puVar1 = gPaths.m_pNodeLinks[param_5 + 64] + *param_6;
    puVar1->m_wAreaId = param_3;
    puVar1->m_wNodeId = param_4;
    CPathNode* from = gPaths.m_pPathNodes[param_1] + param_2;
    CPathNode* to = gPaths.m_pPathNodes[param_3] + param_4;
    float dx = (float)(to->field_8 - from->field_8) * 0.125f;
    float dy = (float)(to->field_a - from->field_a) * 0.125f;
    float dz = (float)(to->field_c - from->field_c) * 0.125f;
    double distance = sqrt((double)(dx * dx + dy * dy + dz * dz));
    if (distance > 255.0)
        distance = 255.0;
    // The original temporarily selects truncation for its float-to-int conversion.
    char len = (char)(int)distance;
    if (len == '\0') {
        len = 1;
    }
    gPaths.m_pLinkLengths[param_5 + 64][*param_6] = len;
    gPaths.m_pPathIntersections[param_5 + 64][*param_6] = 0;
    CPathNode* pbVar2 = gPaths.m_pPathNodes[param_5 + 64] + param_2;
    pbVar2->m_nNumLinks++;
    *param_6 = *param_6 + 1;
}

// 0x454f40
void CPathFind::AddDynamicLinkBetween2Nodes(CAutoPilotNodeAddress a, CAutoPilotNodeAddress b) {
    AddDynamicLinkBetween2Nodes_For1Node(a.Raw(), b.Raw());
    AddDynamicLinkBetween2Nodes_For1Node(b.Raw(), a.Raw());
}

// 0x454f70
void CPathFind::ReturnInteriorNodeIndex(short* param_2, int param_3, short param_4) {
    CPathFind* param_1 = this;
    int* piVar1;
    int iVar2;

    *param_2 = -1;
    iVar2 = 0;
    piVar1 = &param_1->m_interiorIDs[0];
    do {
        if (*piVar1 == param_3) {
            param_2[1] = param_4;
            *param_2 = (short)iVar2 + 64;
            return;
        }
        iVar2 = iVar2 + 1;
        piVar1 = piVar1 + 1;
    } while (iVar2 < 8);
    *param_2 = 0xffff;
    return;
}

// 0x454fc0
void CPathFind::FindLinkBetweenNodes(unsigned short* param_2, unsigned int param_3, unsigned int param_4) {
    CPathFind* param_1 = this;
    *param_2 = 0xffff;
    unsigned int uVar2 = param_3 & 0xffff;
    // param_4 is read as two words in memory (the original does the same)
    unsigned short* w4 = (unsigned short*)&param_4;
    if (((intptr_t)param_1->m_pPathNodes[uVar2] != 0) &&
        ((intptr_t)param_1->m_pPathNodes[w4[0]] != 0)) {
        int iVar3 = 0;
        while (true) {
            CAutoPilotNodeAddress* psVar1 = gPaths.m_pNodeLinks[uVar2] +
                                            (gPaths.m_pPathNodes[uVar2][param_3 >> 16].field_10 + iVar3);
            if ((psVar1->m_wAreaId == w4[0]) && (psVar1->m_wNodeId == w4[1])) break;
            iVar3 = iVar3 + 1;
        }
        *param_2 = *(gPaths.m_pNaviLinks[uVar2] +
                     (gPaths.m_pPathNodes[uVar2][param_3 >> 16].field_10 + iVar3));
    }
}

// 0x455060
// Partial reconstruction. Unwritten call paths stop at their original addresses.
CVector* CPathFind::Func_455060(CVector* out, float param_3, float param_4, float param_5, float param_6, float param_7, float param_8) {
    CPathFind* param_1 = this;
    float fVar1;
    float fVar2;
    bool bVar3;
    CVector* puVar4;
    int iVar5;
    CPathNode* iVar6;
    int iVar7;
    unsigned char local_48[12];
    unsigned char local_3c[12];
    float local_30; // the three components of the out vector (x, y, z)
    float local_2c;
    float local_28;
    float local_24;
    float local_20;
    float local_1c;
    float local_93f578;
    int local_93f584;
    int k;
    int local_c;
    char local_5;

    fVar2 = (float)0.125;
    iVar5 = 0;
    bVar3 = false;
    k = 0;
    local_c = 0;
    local_5 = '\0';
    local_93f584 = 0x40;
    do {
        iVar6 = param_1->m_pPathNodes[k];
        if ((iVar6 != 0) && (iVar7 = param_1->m_anNumVehicleNodes[k], 0 < iVar7)) {
            do {
                fVar1 = (float)(int)iVar6->field_8 * fVar2;
                if (((param_3 < fVar1) &&
                     ((fVar1 < param_4 &&
                        (fVar1 = (float)(int)iVar6->field_a * fVar2, param_5 < fVar1)) &&
                       (fVar1 < param_6))) &&
                    ((local_93f578 = (float)(int)iVar6->field_c * fVar2, param_7 < local_93f578 &&
                                                                              (local_93f578 < param_8)) &&
                      (iVar6->f1a_hi == 2))) {
                    if (iVar5 == 0) {
                        CVector nodePos = iVar6->GetPos(); // 0x421b80, the sret copy (the original's buffer)
                        puVar4 = &nodePos;
                        fVar2 = (float)0.125;
                        local_2c = puVar4->y;
                        local_30 = puVar4->x;
                        local_28 = puVar4->z;
                        bVar3 = true;
                        iVar5 = local_c;
                    }
                    if (iVar5 == gBranchDraft_9ef5dc) {
                        CVector nodePos = iVar6->GetPos(); // 0x421b80
                        puVar4 = &nodePos;
                        fVar2 = (float)0.125;
                        local_24 = puVar4->x;
                        local_20 = puVar4->y;
                        local_1c = puVar4->z;
                        local_5 = '\x01';
                        iVar5 = local_c;
                    }
                    iVar5 = iVar5 + 1;
                    local_c = iVar5;
                }
                iVar6 = iVar6 + 1;
                iVar7 = iVar7 + -1;
            } while (iVar7 != 0);
        }
        k = k + 1;
        local_93f584 = local_93f584 + -1;
    } while (local_93f584 != 0);
    gBranchDraft_9ef5dc = gBranchDraft_9ef5dc + 1;
    if (iVar5 <= gBranchDraft_9ef5dc) {
        gBranchDraft_9ef5dc = 0;
    }
    if (bVar3) {
        if (local_5 == '\0') {
            out->x = local_30;
            out->y = local_2c;
            out->z = local_28;
            return out;
        }
        out->x = local_24;
        out->y = local_20;
        out->z = local_1c;
        return out;
    }
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    return out;
}
// the path between the nodes of a and b (closest ones when not given or not loaded; same group +0x17):
// a bucket search (0x200 distance buckets at +4, count +0x3544) out from b's node until a's node is
// reached, then a's node and the chain back towards b into outNodes (at most maxNodes); outDist the
// distance (100000 when there is no path); checkLanes skips links without lanes that way, forbidden
// a node, anyDir allows links whose +0x18 bit 7 differs

// 0x455230
void CPathFind::DoPathSearch(int type, CVector a, unsigned aNode, CVector b, CAutoPilotNodeAddress* outNodes,
                             short* outCount, int maxNodes, float* outDist, float maxDist, unsigned* bNode,
                             float maxSteps, char checkLanes, unsigned forbidden, char anyDir, char water) {
    CPathNode** nodes = m_pPathNodes;
    CPathNode** buckets = m_pathFindHashTable;
    int& count = this->m_totalNumNodesInPathFindHashTable;
    count = 0;
    unsigned sAddr;
    if (!bNode || (short)*bNode == -1 || !nodes[(sAddr = *bNode) & 0xffff]) {
        CNodeAddress r = FindNodeClosestToCoors(b, (unsigned char)type, maxDist, false, false, false, water != 0, false);
        sAddr = r.Raw();
    }
    if ((short)sAddr == -1) {
        *outCount = 0;
    } else {
        if ((short)aNode == -1 || !nodes[aNode & 0xffff]) {
            CNodeAddress r = FindNodeClosestToCoors(a, (unsigned char)type, maxDist, false, false, false, water != 0, false);
            aNode = r.Raw();
        }
        if ((short)aNode == -1) {
            *outCount = 0;
        } else {
            if ((short)aNode == (short)sAddr && (short)(aNode >> 16) == (short)(sAddr >> 16)) {
                *outCount = 0;
                if (outDist)
                    *outDist = 0.0f;
                return;
            }
            CPathNode* start = nodes[sAddr & 0xffff] + (sAddr >> 16);
            CPathNode* target = nodes[aNode & 0xffff] + (aNode >> 16);
            if (start->field_17 == target->field_17) {
                for (int i = 0; i < (int)(sizeof(m_pathFindHashTable) / sizeof(m_pathFindHashTable[0])); i++)
                    m_pathFindHashTable[i] = 0;
                start->m_pNext = buckets[0];
                start->m_ppPrevNext = &buckets[0];
                if (buckets[0])
                    buckets[0]->m_ppPrevNext = &start->m_pNext;
                buckets[0] = start;
                start->m_totalDistFromOrigin = 0;
                count++;
                g_9ea710[0] = AddrOf_44a(start);
                int nVisited = 1;
                int step = 0;
                bool found = false;
                unsigned bucket = 0;
                for (;;) {
                    for (CPathNode* n = buckets[bucket]; n; n = n->m_pNext) {
                        if (n == target)
                            found = true;
                        for (int k = 0; k < n->m_nNumLinks; k++) {
                            unsigned short area = (unsigned short)n->field_12;
                            int li = n->field_10 + k;
                            unsigned la = ((unsigned**)m_pNodeLinks)[area][li];
                            if (!nodes[la & 0xffff])
                                continue;
                            CPathNode* o = nodes[la & 0xffff] + (la >> 16);
                            bool blocked = false;
                            short hi = (short)(la >> 16);
                            if (checkLanes) {
                                unsigned short navi = ((unsigned short**)m_pNaviLinks)[area][li];
                                unsigned na = navi >> 10;
                                if (nodes[na]) {
                                    CCarPathLink* nn = m_pNaviNodes[na] + (navi & 0x3ff);
                                    unsigned char lanes;
                                    if (nn->node.m_wAreaId == (unsigned short)la && nn->node.m_wNodeId == (unsigned short)hi)
                                        lanes = nn->field_b >> 3;
                                    else
                                        lanes = nn->field_b;
                                    if (!(lanes & 7))
                                        blocked = true;
                                }
                            }
                            if ((short)forbidden == (short)la && (short)(forbidden >> 16) == hi)
                                blocked = true;
                            if ((o->f18_7 == n->f18_7 || anyDir) && !blocked) {
                                int d = ((unsigned char*)m_pLinkLengths[area])[li] + n->m_totalDistFromOrigin;
                                if (d < o->m_totalDistFromOrigin) {
                                    if (o->m_totalDistFromOrigin != 0x7ffe) {
                                        *o->m_ppPrevNext = o->m_pNext;
                                        if (o->m_pNext)
                                            o->m_pNext->m_ppPrevNext = o->m_ppPrevNext;
                                        count--;
                                    }
                                    if (o->m_totalDistFromOrigin == 0x7ffe && nVisited < 5000)
                                        g_9ea710[nVisited++] = AddrOf_44a(o);
                                    CPathNode** bk = &buckets[(short)((unsigned short)d & 0x1ff)];
                                    o->m_pNext = *bk;
                                    o->m_ppPrevNext = bk;
                                    if (*bk)
                                        (*bk)->m_ppPrevNext = &o->m_pNext;
                                    *bk = o;
                                    o->m_totalDistFromOrigin = (short)d;
                                    count++;
                                }
                            }
                        }
                        *n->m_ppPrevNext = n->m_pNext;
                        if (n->m_pNext)
                            n->m_pNext->m_ppPrevNext = n->m_ppPrevNext;
                        count--;
                    }
                    step++;
                    bucket = step & 0x1ff;
                    if (!count || maxSteps < (float)step || nVisited > 0x1355)
                        break;
                    if (found) {
                        *outCount = 0;
                        if (outDist)
                            *outDist = (float)target->m_totalDistFromOrigin;
                        if (outNodes)
                            outNodes[(*outCount)++].SetRaw((unsigned short)target->field_12 | ((unsigned short)target->field_14 << 16));
                        CPathNode* t = target;
                        while (*outCount < maxNodes && t != start) {
                            for (int k = 0; k < t->m_nNumLinks; k++) {
                                unsigned short area = (unsigned short)t->field_12;
                                int li = t->field_10 + k;
                                unsigned la = ((unsigned**)m_pNodeLinks)[area][li];
                                if (!nodes[la & 0xffff])
                                    continue;
                                CPathNode* o = nodes[la & 0xffff] + (la >> 16);
                                if (t->m_totalDistFromOrigin - ((unsigned char*)m_pLinkLengths[area])[li] == o->m_totalDistFromOrigin) {
                                    outNodes[(*outCount)++].SetRaw((unsigned short)o->field_12 | ((unsigned short)o->field_14 << 16));
                                    t = o;
                                    break;
                                }
                            }
                        }
                        for (int i = 0; i < nVisited; i++) {
                            CNodeAddress v = g_9ea710[i];
                            nodes[v.m_wAreaId][v.m_wNodeId].m_totalDistFromOrigin = 0x7ffe;
                        }
                        return;
                    }
                }
                *outCount = 0;
                for (int i = 0; i < nVisited; i++) {
                    CNodeAddress v = g_9ea710[i];
                    nodes[v.m_wAreaId][v.m_wNodeId].m_totalDistFromOrigin = 0x7ffe;
                }
                return;
            }
            *outCount = 0;
        }
    }
    if (outDist)
        *outDist = 100000.0f;
}

// the next node when wandering: the current node (or the closest one when more than max(width, 7) m away)
// and its allowed link most in line with the heading octant; dir is that link's compass octant; a dead end turns
// back to the node's first loaded link
// 0x4557c0
void CPathFind::FindNextNodeWandering(unsigned type, CVector pos, unsigned* cur, unsigned* next, unsigned char heading,
                                      char* dir) {
    float x = pos.x, y = pos.y, z = pos.z;
    CPathNode** nodes = m_pPathNodes;
    unsigned** links = (unsigned**)m_pNodeLinks;
    unsigned orig = 0xffff;
    unsigned addr;
    if (!cur || (unsigned short)(orig = addr = *cur) == 0xffff) {
    closest:
        CVector p;
        p.x = x;
        p.y = y;
        p.z = z;
        CNodeAddress r = FindNodeClosestToCoors(p, (unsigned char)type, 999999.875f, false, false, false, false, false);
        addr = r.Raw();
    } else {
        if (!nodes[addr & 0xffff]) {
            *(short*)next = -1;
            *dir = 0;
            return;
        }
        CPathNode* n = nodes[addr & 0xffff] + (addr >> 16);
        float dx = x - (float)(n->field_8 * 0.125), dy = y - (float)(n->field_a * 0.125),
              dz = z - (float)(n->field_c * 0.125);
        float d = sqrt(dz * dz + dy * dy + dx * dx);
        float w = (float)(n->field_16 * 0.125);
        if (w < 7.0)
            w = 7.0f;
        if (w < d)
            goto closest;
    }
    unsigned res;
    if ((short)addr == -1 || !nodes[addr & 0xffff]) {
        *(short*)next = -1;
        res = (addr & 0xffff0000) | 0xffff;
    } else {
        CPathNode* n = nodes[addr & 0xffff] + (addr >> 16);
        float angle = (heading * QUARTER_PI); // octant -> radians
        float s = sin(angle);
        float c = cos(angle);
        float best = -999999.0f;
        *(short*)next = -1;
        for (int k = 0; k < n->m_nNumLinks; k++) {
            unsigned la = links[(unsigned short)n->field_12][n->field_10 + k];
            if (!nodes[la & 0xffff])
                continue;
            CPathNode* o = nodes[la & 0xffff] + (la >> 16);
            if (!n->f18_5 && o->f18_5)
                continue;
            if (!n->f19_2 && o->f19_2)
                continue;
            float ex = (float)(o->field_8 * 0.125) - (float)(n->field_8 * 0.125);
            float ey = (float)(o->field_a * 0.125) - (float)(n->field_a * 0.125);
            float len = sqrt(ex * ex + ey * ey);
            ex = ex / len;
            ey = ey / len;
            float dot = ex * s + ey * c;
            if (!(best < dot))
                continue;
            *next = la;
            best = dot;
            if (ex < 0.0f) {
                if (-ex <= fabs(ey) * 2.0f) {
                    if (-ex * 2.0f < ey)
                        *dir = 0;
                    else if (2.0f * ex <= ey)
                        *dir = ey <= 0.0f ? 5 : 7;
                    else
                        *dir = 4;
                } else
                    *dir = 6;
            } else if (ex <= fabs(ey) * 2.0f) {
                if (ey <= 2.0f * ex) {
                    if (ex * -2.0f <= ey)
                        *dir = ey <= 0.0f ? 3 : 1;
                    else
                        *dir = 4;
                } else
                    *dir = 0;
            } else
                *dir = 2;
        }
        *cur = addr;
        res = addr;
        if ((short)*next != -1)
            goto dead;
    }
    *dir = 0;
    *next = res;
dead:
    if ((short)*next == (short)orig && *((short*)next + 1) == (short)(orig >> 16) && (short)orig != -1 && nodes[orig & 0xffff]) {
        CPathNode* n = nodes[orig & 0xffff] + (orig >> 16);
        unsigned* l = &links[(unsigned short)n->field_12][n->field_10];
        for (int k = 0; k < n->m_nNumLinks; k++, l++)
            if (nodes[*l & 0xffff]) {
                *next = *l;
                return;
            }
    }
}

// 0x455d20
// thiscall on the path finder (this goes straight on to 0x455230): whether the path from a to b is shorter than
// g_8a2228; the type slot (+0x14) receives the distance (a union here)
int __fastcall Func_455d20(CPathFind* self, int, float ax, float ay, float az, int type, float bx, float by, float bz) {
    union {
        int i;
        float f;
    } td;
    td.i = type;
    CVector a = CVector(ax, ay, az);
    CVector b = CVector(bx, by, bz);
    self->DoPathSearch(td.i, a, 0xffff, b, 0, &gD44a_9e6a68, 0, &td.f, 50.0f, 0, 100.0f, 0, gForbiddenNode, 0, 0);
    return td.f < 100.0;
}

// the vehicle node nearest pos and a second one of the 3 next nearest that is not linked to it
// (0xffff for none)
// 0x455dc0
void CPathFind::FindNodePairClosestToCoors(CVector pos, CNodeAddress* first, CNodeAddress* second, char a) {
    unsigned n[4];
    *(unsigned short*)&n[0] = 0xffff;
    *(unsigned short*)&n[2] = 0xffff;
    *(unsigned short*)&n[1] = 0xffff;
    *(unsigned short*)&n[3] = 0xffff;
    FindNthNodesClosestToCoors(pos, 0, 4, n, 999999.875f, a, 0, 0, 1);
    if ((short)n[0] == -1) {
        first->m_wAreaId = 0xffff;
        second->m_wAreaId = 0xffff;
        return;
    }
    first->SetRaw(n[0]);
    for (int k = 1; k < 4; k++) {
        if ((short)n[k] == -1)
            continue;
        CPathNode* n0 = NodesOf(n[0] & 0xffff) + (n[0] >> 16);
        int cnt = n0->m_nNumLinks;
        CNodeAddress* l = (CNodeAddress*)m_pNodeLinks[n[0] & 0xffff] + n0->field_10;
        int i;
        for (i = 0; i < cnt; i++, l++)
            if (l->m_wAreaId == (unsigned short)n[k] && l->m_wNodeId == (unsigned short)(n[k] >> 16))
                break;
        if (i >= cnt) {
            second->SetRaw(n[k]);
            return;
        }
    }
}

// switches the node (bit 5 of +0x18: off, or with restore its original +0x19 bit 0) and returns up to two
// neighbours along a road (fewer than 3 such links) still to switch
// 0x455ef0
void CPathFind::SwitchOffNodeAndNeighbours(CPathNode* node, CPathNode** next1, CPathNode** next2, int off, int restore) {
    if ((char)restore)
        node->f18_5 = node->f19_0;
    else
        node->f18_5 = (char)off;
    *next1 = 0;
    if (next2)
        *next2 = 0;
    if (CountNeighboursToBeSwitchedOff(node) >= 3)
        return;
    for (int k = 0; k < node->m_nNumLinks; k++) {
        unsigned la = ((unsigned**)m_pNodeLinks)[(unsigned short)node->field_12][node->field_10 + k];
        CPathNode* a = m_pPathNodes[la & 0xffff];
        if (!a)
            continue;
        CPathNode* o = a + (la >> 16);
        unsigned char t = o->f1a_hi;
        if (t == 1 || t == 2)
            continue;
        if ((char)restore) {
            if (!(o->f18_5 ^ o->f19_0))
                continue;
        } else if (o->f18_5 == (char)off)
            continue;
        if (CountNeighboursToBeSwitchedOff(o) >= 3)
            continue;
        if (!*next1)
            *next1 = o;
        else
            *next2 = o;
    }
}

// 0x455ff0
void CPathFind::Func_455ff0(unsigned short* param_2) {
    CPathFind* param_1 = this;
    if (param_2 != 0) {
        *param_2 = 0xffff;
    }
    if (gD44a_9e651c != 0) {
        char cVar7 = (char)gD44a_9e69e0 + 'd';
        if (0 < g_9e6518) {
            cVar7 = param_1->m_pPathNodes[gS_9ef5bc[0].m_wAreaId][gS_9ef5bc[0].m_wNodeId].field_17;
        }
        param_1->m_interiorIDs[gD44a_9e69e0] = g_9e69e4;
        CPathNode* nodes = (CPathNode*)RwMalloc(gD44a_9e651c * sizeof(CPathNode), 0);
        param_1->m_pPathNodes[gD44a_9e69e0 + 64] = nodes;
        int iVar8 = 0;
        if (0 < gD44a_9e651c) {
            do {
                float fVar1 = gD44a_9e67e0[iVar8];
                float fVar2 = gD44a_9e66e0[iVar8];
                CPathNode* ent = param_1->m_pPathNodes[gD44a_9e69e0 + 64] + iVar8;
                ent->field_8 = (unsigned short)(int)(gD44a_9e68e0[iVar8] * 8.0);
                ent->field_a = (unsigned short)(int)(fVar1 * 8.0);
                ent->field_c = (unsigned short)(int)(fVar2 * 8.0);
                int iVar2 = gD44a_9e69e0;
                param_1->m_pPathNodes[gD44a_9e69e0 + 64][iVar8].field_14 = (short)iVar8;
                param_1->m_pPathNodes[gD44a_9e69e0 + 64][iVar8].field_12 = (short)iVar2 + 64;
                param_1->m_pPathNodes[gD44a_9e69e0 + 64][iVar8].field_16 = 0;
                param_1->m_pPathNodes[gD44a_9e69e0 + 64][iVar8].field_17 = cVar7;
                param_1->m_pPathNodes[gD44a_9e69e0 + 64][iVar8].f18_4 = 0;
                param_1->m_pPathNodes[gD44a_9e69e0 + 64][iVar8].f18_5 = 1;
                param_1->m_pPathNodes[gD44a_9e69e0 + 64][iVar8].f19_0 = 1;
                param_1->m_pPathNodes[gD44a_9e69e0 + 64][iVar8].f18_6 = 0;
                param_1->m_pPathNodes[gD44a_9e69e0 + 64][iVar8].f18_7 = 0;
                param_1->m_pPathNodes[gD44a_9e69e0 + 64][iVar8].f19_1 = 0;
                param_1->m_pPathNodes[gD44a_9e69e0 + 64][iVar8].f19_2 = gD44a_9e66a0[iVar8];
                param_1->m_pPathNodes[gD44a_9e69e0 + 64][iVar8].f19_3 = 1;
                param_1->m_pPathNodes[gD44a_9e69e0 + 64][iVar8].f19_45 = 0;
                param_1->m_pPathNodes[gD44a_9e69e0 + 64][iVar8].f1a_lo = 0xf;
                param_1->m_pPathNodes[gD44a_9e69e0 + 64][iVar8].f1a_hi = 0;
                param_1->m_pPathNodes[gD44a_9e69e0 + 64][iVar8].m_totalDistFromOrigin = 0x7ffe; // +0xe
                iVar8 = iVar8 + 1;
            } while (iVar8 < gD44a_9e651c);
        }
        iVar8 = gD44a_9e651c;
        int iVar9 = 0;
        if (0 < iVar8) {
            char* linkPtr = gInteriorLinks_9e6520; // the dead parameter slot held this pointer in the original
            do {
                int iVar10 = 0;
                do {
                    if (-1 < linkPtr[iVar10]) {
                        int iVar5 = 0;
                        int iVar2 = linkPtr[iVar10] * 6;
                        bool found = false;
                        do {
                            if (gInteriorLinks_9e6520[iVar5 + iVar2] == (char)iVar9) {
                                found = true;
                                break;
                            }
                            iVar5 = iVar5 + 1;
                        } while (iVar5 < 6);
                        if (!found) {
                            iVar5 = 0;
                            do {
                                if (gInteriorLinks_9e6520[iVar5 + iVar2] < '\0') {
                                    gInteriorLinks_9e6520[iVar5 + iVar2] = (char)iVar9;
                                    break;
                                }
                                iVar5 = iVar5 + 1;
                            } while (iVar5 < 6);
                        }
                    }
                    iVar10 = iVar10 + 1;
                } while (iVar10 < 6);
                linkPtr = linkPtr + 6;
                iVar9 = iVar9 + 1;
            } while (iVar9 < iVar8);
        }
        iVar9 = 0;
        int local_93f584 = 0;
        if (0 < iVar8) {
            char* pcVar6 = gInteriorLinks_9e6520 + 1;
            do {
                if (-1 < pcVar6[-1]) iVar9++;
                if (-1 < pcVar6[0]) iVar9++;
                if (-1 < pcVar6[1]) iVar9++;
                if (-1 < pcVar6[2]) iVar9++;
                if (-1 < pcVar6[3]) iVar9++;
                if (-1 < pcVar6[4]) iVar9++;
                pcVar6 = pcVar6 + 6;
                iVar8 = iVar8 - 1;
                local_93f584 = iVar9;
            } while (iVar8 != 0);
        }
        iVar8 = local_93f584 + 192;
        param_1->m_pNodeLinks[gD44a_9e69e0 + 64] = (CAutoPilotNodeAddress*)RwMalloc(iVar8 * sizeof(CNodeAddress), 0);
        param_1->m_pLinkLengths[gD44a_9e69e0 + 64] = (char*)RwMalloc(iVar8, 0);
        param_1->m_pPathIntersections[gD44a_9e69e0 + 64] = (char*)RwMalloc(iVar8, 0);
        int local_8 = 0;
        int local_c = 0;
        if (0 < gD44a_9e651c) {
            char* linkPtr = gInteriorLinks_9e6520; // the dead parameter slot held this pointer in the original
            do {
                CPathNode* base = param_1->m_pPathNodes[gD44a_9e69e0 + 64];
                base[local_c].field_10 = (unsigned short)local_8;
                base[local_c].m_nNumLinks = 0; // the low nibble of +0x18 (the flags above it are kept)
                iVar8 = 0;
                do {
                    if (-1 < linkPtr[iVar8]) {
                        Func_454b80((gD44a_9e69e0 + 64), (char)local_c,
                                    (unsigned short)(gD44a_9e69e0 + 64), (unsigned short)linkPtr[iVar8],
                                    gD44a_9e69e0, &local_8);
                    }
                    iVar8 = iVar8 + 1;
                } while (iVar8 < 6);
                linkPtr = linkPtr + 6;
                local_c = local_c + 1;
            } while (local_c < gD44a_9e651c);
        }
        for (iVar8 = local_93f584; iVar8 < local_93f584 + 192; iVar8 = iVar8 + 1) {
            param_1->m_pNodeLinks[gD44a_9e69e0 + 64][iVar8].m_wAreaId = 0xffff;
        }
        param_1->m_anNumNodes[gD44a_9e69e0 + 64] = gD44a_9e651c;
        param_1->m_anNumVehicleNodes[gD44a_9e69e0 + 64] = 0;
        param_1->m_anNumPedNodes[gD44a_9e69e0 + 64] = gD44a_9e651c;
        param_1->m_anNumCarPathLinks[gD44a_9e69e0 + 64] = 0;
        param_1->m_anNumAddresses[gD44a_9e69e0 + 64] = local_93f584;
        iVar8 = 0;
        if (0 < g_9e6518) {
            do {
                CNodeAddress node = gS_9ef5bc[iVar8];
                unsigned int uVarA = node.Raw();
                unsigned int uVarB = ((unsigned int)(unsigned short)g_9e64f8[iVar8] << 16) | (unsigned short)(gD44a_9e69e0 + 64);
                this->AddDynamicLinkBetween2Nodes_For1Node(uVarB, uVarA);
                this->AddDynamicLinkBetween2Nodes_For1Node(uVarA, uVarB);
                iVar8 = iVar8 + 1;
            } while (iVar8 < g_9e6518);
        }
    }
    gD44a_9e6a88 = 0;
}

// a route (count, then up to 8 nodes) from a to b over nodes of the type
// 0x4564e0
void CPathFind::ComputeRoute(int type, CVector* a, CVector* b, CNodeAddress* aNode, CNodeRoute* route) {
    CAutoPilotNodeAddress n[8];
    for (int i = 0; i < 8; i++)
        n[i].m_wAreaId = 0xffff;
    short cnt = 0;
    DoPathSearch(type, *a, aNode->Raw(), *b, n, &cnt, 8, 0, 999999.875f, 0, 999999.875f, 0, gForbiddenNode, 0, 0);
    route->count = 0;
    for (int i = 0; i < cnt; i++)
        if (route->count < 8)
            route->nodes[route->count++] = n[i].Raw();
}

// the nodes of the area (vehicle nodes or the rest) inside the box are switched on / off (bit 5 of +0x18
// against off; with c, against bit 0 of +0x19), with the nodes 0x455ef0 links them to
// 0x4565b0
void CPathFind::SwitchNodesInBox(float x0, float x1, float y0, float y1, float z0, float z1, int off, int vehicleNodes, int area, int c) {
    if (!NodesOf(area))
        return;
    char offv = (char)off; // off and vehicleNodes: offv is read here; the out slots of 0x455ef0 are the two locals below
    CPathNode* slotVeh;    // the int vehicleNodes (read above) is reused as this slot
    CPathNode* slotOff;    // the int off (read above) is reused as this slot
    int start, end;
    if (!(char)vehicleNodes) {
        start = m_anNumVehicleNodes[area];
        end = m_anNumNodes[area];
    } else {
        end = m_anNumVehicleNodes[area];
        start = 0;
    }
    if (start < end) {
        int n = end - start;
        int idx = start;
        do {
            CPathNode* nd = NodesOf(area) + idx;
            float x = (float)(nd->field_8 * 0.125);
            if (x0 <= x && x <= x1) {
                float y = (float)(nd->field_a * 0.125);
                if (y0 <= y && y <= y1) {
                    float z = (float)(nd->field_c * 0.125);
                    if (z0 <= z && nd->GetPos().z <= z1 && ThisNodeHasToBeSwitchedOff(nd)) {
                        bool same;
                        if ((char)c)
                            same = !(nd->f18_5 ^ nd->f19_0);
                        else
                            same = nd->f18_5 == offv;
                        if (!same) {
                            SwitchOffNodeAndNeighbours(nd, &slotVeh, &slotOff, offv, c);
                            while (slotVeh)
                                SwitchOffNodeAndNeighbours(slotVeh, &slotVeh, 0, offv, c);
                            while (slotOff)
                                SwitchOffNodeAndNeighbours(slotOff, &slotOff, 0, offv, c);
                        }
                    }
                }
            }
            idx++;
            n--;
        } while (n != 0);
    }
}

// reads the node area file (counts, nodes, navi nodes, links and link data), resets the per-node flag, and
// applies the stored switch boxes (+0x356c, 0x1c each, count +0x3568) to the area
// 0x456780
void CPathFind::LoadNodes(void* stream, int area) {
    RwStreamRead((RwStream*)stream, &m_anNumNodes[area], 4);
    RwStreamRead((RwStream*)stream, &m_anNumVehicleNodes[area], 4);
    RwStreamRead((RwStream*)stream, &m_anNumPedNodes[area], 4);
    RwStreamRead((RwStream*)stream, &m_anNumCarPathLinks[area], 4);
    RwStreamRead((RwStream*)stream, &m_anNumAddresses[area], 4);
    if (m_anNumNodes[area]) {
        m_pPathNodes[area] = (CPathNode*)RwMalloc(m_anNumNodes[area] * sizeof(CPathNode), 0);
        // file32: CPathNode_File32
#ifdef GTA_PORT
        // the file's 0x1c-byte records, converted: the two list pointers (+0x0, +0x4) are never read before the
        // path search sets them; the rest is the same bytes from +0x8
        CPathNode_File32 rec;
        for (int k = 0; k < m_anNumNodes[area]; k++) {
            RwStreamRead((RwStream*)stream, &rec, 0x1c);
            CPathNode* n = &m_pPathNodes[area][k];
            n->m_pNext = 0;
            n->m_ppPrevNext = 0;
            memcpy(&n->field_8, (char*)&rec + 8, 0x1c - 8);
        }
#else
        RwStreamRead((RwStream*)stream, m_pPathNodes[area], m_anNumNodes[area] * 0x1c); // the file's 0x1c-byte (32-bit) node records
#endif
    } else
        m_pPathNodes[area] = (CPathNode*)RwMalloc(sizeof(CPathNode), 0);
    if (m_anNumCarPathLinks[area]) {
        m_pNaviNodes[area] = (CCarPathLink*)RwMalloc(m_anNumCarPathLinks[area] * sizeof(CCarPathLink), 0);
        RwStreamRead((RwStream*)stream, m_pNaviNodes[area], m_anNumCarPathLinks[area] * 0xe);
    } else
        m_pNaviNodes[area] = 0;
    int nl = m_anNumAddresses[area];
    if (nl) {
        const int extraLinks = 192; // 16 extra groups of 12 links for interior connections
        m_pNodeLinks[area] = (CAutoPilotNodeAddress*)RwMalloc(nl * sizeof(CAutoPilotNodeAddress) + extraLinks * sizeof(CAutoPilotNodeAddress), 0);
        m_pNaviLinks[area] = (unsigned short*)RwMalloc(m_anNumAddresses[area] * sizeof(unsigned short), 0);
        m_pLinkLengths[area] = (char*)RwMalloc(m_anNumAddresses[area] + extraLinks, 0);
        m_pPathIntersections[area] = (char*)RwMalloc(m_anNumAddresses[area] + extraLinks, 0);
        RwStreamRead((RwStream*)stream, m_pNodeLinks[area], m_anNumAddresses[area] * sizeof(CAutoPilotNodeAddress) + extraLinks * sizeof(CAutoPilotNodeAddress));
        RwStreamRead((RwStream*)stream, m_pNaviLinks[area], m_anNumAddresses[area] * 2);
        RwStreamRead((RwStream*)stream, m_pLinkLengths[area], m_anNumAddresses[area] + extraLinks);
        RwStreamRead((RwStream*)stream, m_pPathIntersections[area], m_anNumAddresses[area] + extraLinks);
    } else {
        m_pNodeLinks[area] = 0;
        m_pNaviLinks[area] = 0;
        m_pLinkLengths[area] = 0;
        m_pPathIntersections[area] = 0;
    }
    for (int i = 0; i < m_anNumNodes[area]; i++)
        NodesOf(area)[i].f19_0 = NodesOf(area)[i].f18_5;

    for (int i = 0; i < this->m_nNumNodeSwitches; i++) {
        CNodesSwitchedOnOrOff& sw = m_aNodeSwitches[i];
        SwitchNodesInBox(sw.xMin, sw.xMax, sw.yMin, sw.yMax, sw.zMin, sw.zMax, (unsigned char)sw.isOff, (unsigned char)sw.isCars, area, 0);
    }

    int* p = &field_1544[area * 16];
    for (int i = 0; i < 16; i++, p++) {
        p[0x400] = -1;
        *p = -1;
    }
}

// switches nodes in the box in all 64 areas; stored boxes inside it are dropped (sic: only the next
// record moves down, the original's copy loop does not advance), and unless c the box is stored (64 max)
// for areas loaded later (0x456780)
// 0x456a60
void CPathFind::SwitchRoadsInArea(float x0, float x1, float y0, float y1, float z0, float z1, int off, int vehicleNodes, int c) {
    for (int a = 0; a < 0x40; a++)
        SwitchNodesInBox(x0, x1, y0, y1, z0, z1, off, vehicleNodes, a, c);
    int& n = this->m_nNumNodeSwitches;
    float (*r)[7] = (float (*)[7])m_aNodeSwitches;
    for (int i = 0; i < n; i++)
        if (x0 <= r[i][0] && y0 <= r[i][2] && z0 <= r[i][4] && r[i][1] <= x1 && r[i][3] <= y1 && r[i][5] <= z1) {
            for (int k = i; k < n - 1; k++)
                memcpy(r[i], r[i + 1], 0x1c); // sic
            n--;
            i--;
        }
    if ((char)c || n >= 0x40)
        return;
    r[n][0] = x0;
    r[n][1] = x1;
    r[n][2] = y0;
    r[n][3] = y1;
    r[n][4] = z0;
    r[n][5] = z1;
    ((char*)r[n])[0x18] = (char)off;
    ((char*)r[n])[0x19] = (char)vehicleNodes;
    n++;
}

// 0x456ce0
void CPathFind::Func_456ce0(float a0, float a1, float a2, float a3, float a4, float a5, int a6, int a7) { SwitchRoadsInArea(a0, a1, a2, a3, a4, a5, a6, 0, a7); }

// 0x456d30
void CPathFind::LoadPathFindData(int area) {
    SuspendCounter();
    sprintf(gStatNameBuf, "data\\paths\\nodes%d.dat", area);
    RwStream* uVar1 = RwStreamOpen((RwStreamType)2, (RwStreamAccessType)1, gStatNameBuf);
    LoadNodes(uVar1, area);
    RwStreamClose(uVar1, 0);
    ResumeCounter();
}

// 0x456da0
void UnlinkPathRecord(CPathSearchLink* node) {
    CPathSearchLink* previous = node->m_pPrev;
    previous->m_pNext = node->m_pNext;
    CPathSearchLink* next = node->m_pNext;
    if (next)
        next->m_pPrev = node->m_pPrev;
}

// 0x456dc0
void Func_456dc0(CPathSearchLink* param_1, short param_2, CPathSearchLink* param_3) {
    CPathSearchLink* iVar1;

    iVar1 = param_3 + param_2;
    param_1->m_pNext = param_3[param_2].m_pNext;
    param_1->m_pPrev = iVar1;
    if (iVar1->m_pNext != 0) {
        iVar1->m_pNext->m_pPrev = param_1;
    }
    iVar1->m_pNext = param_1;
    param_1->field_4 = param_2;
    return;
}

// inline helpers as in the Android source (CPedPath::RemoveNodeFromList / AddNodeToList / PossiblyAddThisNode)
static inline void RemoveCellFromList(SearchGridCell* n) {
    n->prev->next = n->next;
    if (n->next)
        n->next->prev = n->prev;
}
static inline void AddCellToList(SearchGridCell* n, short dist, SearchGridCell* list) {
    n->next = list[dist].next;
    n->prev = &list[dist];
    if (list[dist].next)
        list[dist].next->prev = n;
    list[dist].next = n;
    n->index = dist;
}
// 0x456e00
void LowerSearchGridIndex(SearchGridCell* n, short idx, SearchGridCell* table) {
    if (!n->kind && idx < n->index) {
        if (n->index != 0x7fff)
            RemoveCellFromList(n);
        AddCellToList(n, idx, table);
    }
}

// Retail leaf entries return incoming ECX without accessing storage. The owning
// types are unestablished; fastcall adapters preserve the observed x86 ABI.
// 0x450810
void* __fastcall Func_450810(void* self) { return self; }
