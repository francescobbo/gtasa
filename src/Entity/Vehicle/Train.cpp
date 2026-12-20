// 0x7056e0-0x70a220: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Train.h"
#include "AEAudioGameState.h"
#include "BlendHelpers.h"
#include "Buoyancy.h"
#include "Camera.h"
#include "CarCtrl.h"
#include "CarEnterExit.h"
#include "CarRoadLinks.h"
#include "ColModel.h"
#include "Common.h"
#include "ControllerCameraDrafts.h"
#include "events/EventClasses.h"
#include "events/EventGlobalGroup.h"
#include "FileIO.h"
#include "GameLogic.h"
#include "HandlingMgr.h"
#include "Maths.h"
#include "ModelInfoClasses.h"
#include "Pad.h"
#include "PedIntelligence.h"
#include "PedPopulation.h"
#include "Pools.h"
#include "rw_api.h"
#include "rw_min.h"
#include "Sector.h"
#include "Stats.h"
#include "Streaming.h"
#ifdef GTA_PORT
#include "Timer.h" // PortK()
#endif
#include "StreamingInfo_407.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskComplexSeekEntityXYOffset.h"
#include "TheZones.h"
#include "TrainNode.h"
#include "VehicleModelInfo.h"
#include "Weather.h"
#include "World.h"


int gNumTrackNodes[4]; // 0xcb91c8
CTrainNode* gTrackNodes[4]; // 0xcb91d8
char gTrain; // 0xcb91b9
extern CVector gTrainStations[6] = {CVector(1741.0f, -1954.0f, 15.0f), CVector(1297.0f, -1898.0f, 3.0f), CVector(-1945.0f, 128.0f, 29.0f), CVector(1434.0f, 2632.0f, 13.0f), CVector(2783.0f, 1758.0f, 12.0f), CVector(2865.0f, 1281.0f, 12.0f)}; // 0x94b940 (initial values from the exe; filled from tracks.dat)
__declspec(noinline) void SetTrainSpeed(CTrain* p0, float a1); // 0x7060e0
float gFloatTable[6]; // 0xcb91e8
float gTrackLengths[4]; // 0xcb91a0
int CTrain::GenTrain_Status; // 0xcb91c0
// ---- train generation and removal (callees by address, layouts by offset)
int CTrain::GenTrain_Track; // 0xcb91b0
unsigned int CTrain::GenTrain_TrainConfig; // 0xcb91b4
bool CTrain::GenTrain_Direction; // 0xcb91b8
int CTrain::GenTrain_GenerationNode; // 0xcb91bc
int gTrainConfigs[16][16] = {537, 569, 569, 569, 569, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 538, 570, 570, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 538, 570, 570, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 537, 569, 569, 569, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 538, 570, 570, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 538, 570, 570, 570, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 537, 569, 569, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 538, 570, 570, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 449, 449, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 449, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 537, 569, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 538, 570, 570, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 537, 569, 569, 569, 537, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 537, 569, 569, 569, 569, 569, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 449, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 538}; // 0x94b528.cpp static TrainConfigs[16][16] (0-terminated model lists, one per config; 16 rows: row 16 (0x94b928) is float data)
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies).
float gGameAccelerationConst_Train1 = 0.0004f; // 0x94b508 (this unit's copy of a header constant, 0.0004 (header and original name unknown))
// 0x89c7f0 target: ??__EgGameAccelerationConstX10_Train1@@YAXXZ
float gGameAccelerationConstX10_Train1 = gGameAccelerationConst_Train1 * 10.0; // 0xcb919c (this unit's copy: base * 10, the trailer's traction scale)
float gGameAccelerationConst_Train2 = 0.0004f; // 0x94b934 (this unit's copy of a header constant, 0.0004 (header and original name unknown))
// 0x89c810 target: ??__EgGameAccelerationConstX10_Train2@@YAXXZ
float gGameAccelerationConstX10_Train2 = gGameAccelerationConst_Train2 * 10.0; // 0xcb9200 (this unit's copy: base * 10)
float gDerailSpeedScale = 1.0f; // 0x94b9a4 (1.0f; the speed limit scale of the derailment test)
float gDerailBendLimit = 0.996f; // 0x94b9a0 (0.996f; the bend limit of the derailment test)

// 0x705740
void CVehicle::ProcessControlInputs(int a0) {}

// 0x705750
void CVehicle::GetComponentWorldPosition(int component, CVector* out) {}

// 0x705760
bool CVehicle::IsComponentPresent(int a0) { return false; }

// 0x705770
void CVehicle::BlowUpCar(CEntity* damager, bool noEffect) {}

// 0x7057e0
void CTrain::PreRender() {
    CVehicle::PreRender();
    if ((field_5b8 & 8)) {
        if (m_modelIndex == 449) {
            DoVehicleLights(m_matrix, 5);
            return;
        }
        DoVehicleLights(m_matrix, 37);
        return;
    } else {
        if ((field_5b8 & 16)) {
            DoVehicleLights(m_matrix, 21);
            return;
        }
        return;
    }
}

// 0x705830
void CTrain::Render() { CVehicle::Render(); }

// 0x705bb0
float CTrain::GetDooorAngleOpenRatioU32(int a0) {
    float r = 0.0;
    switch (a0) {
        case 10: r = GetDooorAngleOpenRatio(2); break;
        case 8: r = GetDooorAngleOpenRatio(3); break;
        case 11: r = GetDooorAngleOpenRatio(4); break;
        case 9: r = GetDooorAngleOpenRatio(5); break;
        case 18: r = 0.0f; break;
    }
    return r;
}

// reads a track file ("processed" header optional, node count, then "x y z station" lines) once,
// then sets every node's distance along the track and the track length
// 0x705840
void ReadAndInterpretTrackFile(const char* file, CTrainNode** nodes, int* count, float* length, int track) {
    if (!*nodes) {
        char* buf = new char[0xb530];
        FileLoad(file, buf, 0xb530, "rb");
        int p = 0, i = 0;
        while (buf[p] != '\n')
            gStatNameBuf[i++] = buf[p++];
        gStatNameBuf[i] = 0;
        p++;
        if (!strcmp("processed", gStatNameBuf)) {
            i = 0;
            while (buf[p] != '\n')
                gStatNameBuf[i++] = buf[p++];
            gStatNameBuf[i] = 0;
            p++;
        }
        sscanf(gStatNameBuf, "%d", count);
        int n = *count;
        CTrainNode* a = (CTrainNode*)operator new[](n * sizeof(CTrainNode));
        if (a)
            for (int k = n - 1; k >= 0; k--)
                a[k].flags = 0;
        *nodes = a;
        CVector* st = gTrainStations;
        for (int k = 0; k < *count; k++) {
            char* o = gStatNameBuf;
            while (buf[p] != '\n')
                *o++ = buf[p++];
            p++;
            float x, y, z;
            int station;
            sscanf(gStatNameBuf, "%f %f %f %d", &x, &y, &z, &station);
            (*nodes)[k].x = (short)(x * 8.0);
            (*nodes)[k].y = (short)(y * 8.0);
            (*nodes)[k].z = (short)(z * 8.0);
            if (!track && station) {
                st->x = x;
                st->y = y;
                st->z = z;
                st++;
            }
        }
        operator delete[](buf);
    }
    float total = 0.0f;
    if (*count <= 0) {
        *length = 0.0f;
        return;
    }
    CTrainNode* a = *nodes;
    for (int k = 1; k <= *count; k++) {
        a[k - 1].dist = (unsigned short)(int)(total * 3.0);
        a = *nodes;
        CTrainNode* nx = &a[k % *count];
        float dy = a[k - 1].y * 0.125f - nx->y * 0.125f;
        float dx = a[k - 1].x * 0.125f - nx->x * 0.125f;
        total = sqrtf(dy * dy + dx * dx) + total;
    }
    *length = total;
}

// empty, called in the game step before UpdateHelis
// 0x705b80
void UpdateTrains() {}

// 0x706060
void DisableRandomTrains(char a0) { gTrain = a0; }

// 0x7060e0
void SetTrainSpeed(CTrain* p0, float a1) {
    p0->m_fTrainSpeed = (float)(a1 / 50.0);
    if (!(p0->field_5b8 & 64)) {
        p0->m_fTrainSpeed = -(float)(a1 / 50.0);
    }
}

// byte +0x3d0 of the train = v (truncated)
// 0x706070
void RemoveOneMissionTrain(CTrain* p) {
    while (p) {
        CTrain* next = p->m_pNextCarriage;
        WorldRemove(p);
        delete (CVehicle*)p;
        p = next;
    }
}

// 0x7061e0
// flag: 0 steps the index back, else forward; outVal = table[idx]. Table entries are the
// 6 ordered values; idx is the first entry above a (0 when none), then one step to a neighbour
// when |a - table[idx]| is below 100.
void FindNextStationPositionInDirection(char flag, float a, float* outVal, int* outIdx) {
    int idx = 0;
    for (; idx < 6; idx++) {
        if (gFloatTable[idx] > a)
            break;
    }
    if (idx >= 6)
        idx = 0;
    if (!flag) {
        if (--idx < 0)
            idx += 6;
    }
    float d = fabs(a - gFloatTable[idx]);
    if (d < 100.0) {
        if (flag)
            idx++;
        else
            idx--;
        if (idx < 0)
            idx += 6;
        if (idx >= 6)
            idx = 0;
    }
    *outIdx = idx;
    *outVal = gFloatTable[idx];
}

// 0x706120
void SetTrainCruiseSpeed(CVehicle* train, float v) { train->m_autoPilot.m_nCruiseSpeed = (char)(int)v; }

// 0x7061c0
bool CTrain::IsRoomForPedToLeaveCar(int a0, int a1) { return true; }

// the collision lighting byte of the ground below the node (0x48 when nothing is hit), cached in +8
// with +9 set
// 0x706260
unsigned char CTrainNode::GetLightingFromCollision() {
    if (flags)
        return light;
    CVector p;
    p.x = (float)(x * 0.125);
    p.y = (float)(y * 0.125);
    p.z = (float)(z * 0.125 + 1.0);
    CColPoint colPoint;
    CEntity* e;
    if (ProcessVerticalLine(&p, -1000.0f, &colPoint, &e, 1, 0, 0, 0, 0, 0, 0)) {
        light = colPoint.field_24[1];
        flags = 1;
        return light;
    }
    return 0x48;
}

// the train ctor: CVehicle, vehicle type 6, handling, model, colours, physics from the handling and
// the train state (+0x5b8..)
// 0x706300
CTrain::CTrain(int model, int createdBy) : CVehicle((unsigned char)createdBy) {
    CTrain* t = this;
    memset(this->m_aDoors, 0, 0x90);
    CBaseModelInfo* mi = gModelInfos[model];
    this->m_nVehicleSubType = 6;
    this->m_nVehicleType = 6;
    tHandlingData* h = &gHandlingMgr.m_aVehicleHandling[(unsigned char)((CVehicleModelInfo*)mi)->m_nHandlingId];
    t->m_pHandling = h;
    this->m_nHandlingFlags = h->m_nHandlingFlags;
    CVehicle::SetModelIndex(model);
    // 17 stores, not memset: the original unrolls the 0x44-byte clear inline (no call)
    for (int i = 0; i < 17; i++)
        this->m_aTrainNodes[i] = 0;
    BikeClumpNodes(this->m_rwObject, this->m_aTrainNodes);
    this->m_aDoors[2].m_axis = 2;
    this->m_aDoors[2].m_dirn = 0x14;
    if (this->m_modelIndex == 0x23a) {
        this->m_aDoors[2].m_openAngle = 1.25f;
        this->m_aDoors[2].m_closedAngle = 0.25f;
        this->m_aDoors[3].m_closedAngle = 1.25f;
    } else {
        this->m_aDoors[2].m_openAngle = -(PI * 2.0f / 5.0f);
        this->m_aDoors[2].m_closedAngle = 0.0f;
        this->m_aDoors[3].m_closedAngle = 0.0f;
    }
    this->m_aDoors[3].m_openAngle = (PI * 2.0f / 5.0f);
    this->m_aDoors[3].m_dirn = 0x14;
    this->m_aDoors[3].m_axis = 2;
    t->field_5b8 = t->field_5b8 & 0xd9 | 0x81;
    t->field_5b9 = t->field_5b9 & 0xfa | 2;
    t->m_nPassengersGenerationState = 0;
    t->m_nPassengerCounts = (char)(rand() & 3 | t->m_nPassengerCounts & 0xf0);
    t->m_nPassengerCounts = (char)(((rand() & 3) + 1) << 4 & 0xf0 | t->m_nPassengerCounts & 0xf);
    this->m_pTemporaryPassenger = 0;
    t->m_nMaxPassengers = 5;
    t->m_flags |= 1;
    t->m_physicalFlags |= 0x20000;
    this->m_fCurrentRailDistance = 0.0f;
    this->m_fTrainSpeed = 0.0f;
    this->m_nTimeWhenCreated = gTimeMs;
    this->field_5c8 = 0;
    t->m_nTrackId = 0;
    this->m_nTimeWhenStoppedAtStation = 0;
    ((CVehicleModelInfo*)mi)->ChooseVehicleColour((char*)&t->m_nPrimaryColor, (char*)&t->m_nSecondaryColor, (char*)&t->m_nTertiaryColor, (char*)&t->m_nQuaternaryColor, 1);
    h = t->m_pHandling;
    this->m_mass = h->m_fMass;
    this->m_turnMass = h->m_fTurnMass;
    this->m_vecCentreOfMass.x = h->m_vecCentreOfMass.x;
    this->m_vecCentreOfMass.y = h->m_vecCentreOfMass.y;
    this->m_vecCentreOfMass.z = h->m_vecCentreOfMass.z;
    this->m_elasticity = 0.05f;
    this->m_buoyancyConstant = h->m_fBuoyancyConstant;
    float drag = h->m_fDragMult;
    if (0.0099999998f < drag)
        drag = (float)(drag * 0.5 / 1000.0);
    this->m_airResistance = drag;
    t->m_flags |= 0x80000000;
    this->m_autoPilot.m_speed = 0.0f;
    t->m_physicalFlags = t->m_physicalFlags & ~8u | 4;
    this->m_pPrevCarriage = 0;
    this->m_pNextCarriage = 0;
    t->m_typeStatus = t->m_typeStatus & 7 | 0x30;
    t->m_autoPilot.m_nCruiseSpeed = 0;
    t->GetVehicleAudio().Initialise((CVehicle*)t);
}

// 0x7056e0
CTrain::~CTrain() {
    GetVehicleAudio().Terminate();
}

// 0x7065f0 target: ??_GCTrain@@UAEPAXI@Z

// 0x7066c0
void CTrain::OpenDoor(CPed* ped, int component, int slot, float dt, bool playSound) {
    CEntity* p2 = ped;
    // slot 2 or 3 selects the +0x668 object (index 1 or 2); other slots return
    if (slot != 2 && slot != 3) return;
    int idx = slot - 1;
    RwFrame* obj = m_aTrainNodes[idx];
    if (!obj) return;
    CMatrix m(&obj->modelling, false);
    float off[7] = {0, 0, 0, 0, 0, 0, 0};
    CDoor* door = &m_aDoors[slot];
    float sx = m.pos.x, sy = m.pos.y, sz = m.pos.z;
    off[6] = sx;
    bool lockedVeh = door->IsClosed();
    if (lockedVeh) RwFrameForAllObjects(m_aTrainNodes[idx], ClearAtomicFlagCB, (void*)0x400);
    door->Open(dt);
    if (!lockedVeh) {
        if (dt != 0.0f || p2 == 0) goto tail;
        off[3] = off[4] = off[5] = 0.0f;
        char ev[92];
        ::new ((void*)ev) CEventSoundQuiet(p2, 120.0f, -1, (CVector*)&off[3]);
        GetEventGlobalGroup()->Add((CEvent*)ev, false);
        ((CEventSoundQuiet*)ev)->~CEventSoundQuiet();
    } else {
        float cur = door->m_closedAngle;
        if (cur == door->m_angle) goto tail;
        RwFrameForAllObjects(m_aTrainNodes[idx], SetAtomicFlagCB, (void*)0x400);
        if (p2 == 0) goto tail;
        off[3] = off[4] = off[5] = 0.0f;
        char ev[92];
        ::new ((void*)ev) CEventSoundQuiet(p2, 60.0f, -1, (CVector*)&off[3]);
        GetEventGlobalGroup()->Add((CEvent*)ev, false);
        ((CEventSoundQuiet*)ev)->~CEventSoundQuiet();
    }
tail:
    if (this->m_modelIndex == 0x23a) {
        float z = (door->m_openAngle - door->m_closedAngle) * dt + door->m_closedAngle;
        m.SetTranslate(sx, z, sz);
    } else {
        off[door->m_axis] = door->m_angle;
        m.SetRotateXYZ(off[0], off[1], off[2]);
        m.pos.x += sx;
        m.pos.y += sy;
        m.pos.z += sz;
    }
    m.UpdateRW();
}

// 0x706b10
void __fastcall RemoveRandomPassenger(CTrain* train) {
    if (gReplayMode == 1) return;
    CPed* pl = (CPed*)FindPlayerPed(-1);
    if (pl->m_pVehicle == train) return;
    CTask* piVar2 = pl->m_intelligence->m_TaskMgr.primary[3];
    if (piVar2) {
        // vtable slot +0x10 of the player's task object
        int k = piVar2->GetTaskType();
        if (k == 0x2bd || (k = piVar2->GetTaskType(), k == 700)) {
            if (((CTaskComplexEnterCar*)piVar2)->m_Car == train) return;
        }
    }
    int dir = ((unsigned char)train->field_5b8 >> 6) & 1;
    pl = (CPed*)FindPlayerPed(-1);
    if ((pl->m_nPedFlags & 0x100) && pl->m_pVehicle == train) {
        if (dir == 1) {
            if (train->m_driver == pl) return;
        } else if (dir == 0 && train->m_driver != pl) {
            return;
        }
    }
    if ((train->m_nPassengerCounts & 0xf) != 0) {
        CPed** slot = &train->m_pTemporaryPassenger;
        if (*slot) {
            if ((*slot)->m_nPedFlags & 0x100) return;
            (*slot)->CleanUpOldReference((CEntity**)slot);
            *slot = 0;
        }
        int r = RandomRange(0, 0xc);
        if (r == 0xc) r = 0xb;
        CPed* veh = AddPedInCar(train, dir == 0, (rand() & 0xffff) < 100 ? 0x19 : r, 0, 0, 0);
        if (veh) {
            veh->m_nFourthPedFlags |= 0x40000;
            unsigned char b = train->m_nPassengerCounts;
            *slot = veh;
            train->m_nPassengerCounts = (unsigned char)((((unsigned char)(b - 1)) ^ b) & 0xf ^ b);
            veh->RegisterReference((CEntity**)slot);
            CTaskComplexLeaveCarAndWander* task = new CTaskComplexLeaveCarAndWander((CVehicle*)train, 0, 0, true);
            veh->m_intelligence->m_TaskMgr.SetTask(task, 3, 0);
        }
    }
}

// removes every train (+0x590 == 6) with +0x5b8 bit 5 set, except the player's vehicle
// 0x706ce0
void RemoveMissionTrains() {
    ObjectPool<CVehiclePoolSlot>* pool = gVehiclePool;
    for (int i = pool->size; i != 0;) {
        i--;
        CVehiclePoolSlot* v = pool->GetAt(i);
        if (!v || v->m_nVehicleType != 6)
            continue;
        if (v != FindPlayerVehicle(-1, false) && (((CTrain*)v)->field_5b8 & 0x20)) {
            WorldRemove((CEntity*)v);
            delete (CVehicle*)v;
        }
    }
}

// deletes each train (+0x590 == 6) that is in use and whose +0x5d0 / +0x5d4 link chains do not
// reach the player's vehicle (behavioural reading; the original's loop structure is kept)
// 0x706d60
void RemoveAllTrains() {
    ObjectPool<CVehiclePoolSlot>* piVar3 = gVehiclePool;
    int iVar4 = piVar3->size;
    if (iVar4 != 0) {
        do {
            iVar4--;
            CVehicle* puVar8;
            if (!PoolIsFree(piVar3, iVar4) && (puVar8 = &piVar3->objects[iVar4]) != 0 && puVar8->m_nVehicleType == 6) {
                bool bVar2 = false;
                CTrain* puVar6 = (CTrain*)puVar8;
                CTrain* puVar5;
                do {
                    puVar5 = (CTrain*)FindPlayerVehicle(-1, false);
                    if (puVar6 == puVar5)
                        bVar2 = true;
                    puVar6 = puVar6->m_pPrevCarriage;
                    puVar5 = (CTrain*)puVar8;
                } while (puVar6 != 0);
                CTrain** piVar1;
                do {
                    puVar6 = (CTrain*)FindPlayerVehicle(-1, false);
                    if (puVar5 == puVar6)
                        bVar2 = true;
                    piVar1 = &puVar5->m_pNextCarriage;
                    puVar5 = *piVar1;
                } while (*piVar1 != 0);
                if (!bVar2) {
                    WorldRemove((CEntity*)puVar8);
                    delete puVar8;
                }
            }
        } while (iVar4 != 0);
    }
}

// every train other than the player's vehicle loses +0x5b8 bit 5
// 0x706e20
void ReleaseMissionTrains() {
    ObjectPool<CVehiclePoolSlot>* pool = gVehiclePool;
    for (int i = pool->size; i != 0;) {
        i--;
        CVehiclePoolSlot* v = pool->GetAt(i);
        if (!v || v->m_nVehicleType != 6)
            continue;
        if (v != FindPlayerVehicle(-1, false))
            ((CTrain*)v)->field_5b8 &= 0xdf;
    }
}

// nearest node over the four tracks (its track in *track)
// (seed 99999.9)
// 0x706e90
int FindClosestTrackNode(CVector p, int* track) {
    float best = 99999.898f;
    int node;
    for (int t = 0; t < 4; t++)
        for (int i = 0; i < gNumTrackNodes[t]; i++) {
            CTrainNode* n = &gTrackNodes[t][i];
            float dx = p.x - n->x * 0.125f, dy = p.y - n->y * 0.125f, dz = p.z - n->z * 0.125f;
            float d = sqrtf(dy * dy + dx * dx + dz * dz);
            if (d < best) {
                best = d;
                node = i;
                *track = t;
            }
        }
    return node;
}

// (behavioural) the train placed on its track (+0x5c0) from its position: on the first segment whose
// projection falls inside it, within 3 of the line: the distance along the track (+0x5a8, less half the
// col model length) and the signed speed (+0x5a4, negative against the travel direction bit 6 of
// +0x5b8); a segment farther away only sets the lighting (+0x12c) from its nodes
// 0x706f90
void CTrain::FindPositionOnTrackFromCoors() {
    int track = (unsigned char)this->m_nTrackId;
    for (int i = 0; i < gNumTrackNodes[(unsigned char)m_nTrackId];) {
        int next = i + 1;
        track = (unsigned char)this->m_nTrackId;
        int j = next % gNumTrackNodes[track];
        CTrainNode* n1 = &gTrackNodes[track][i];
        CTrainNode* n2 = &gTrackNodes[track][j];
        float x1 = (float)(n1->x * 0.125), y1 = (float)(n1->y * 0.125);
        float x2 = (float)(n2->x * 0.125), y2 = (float)(n2->y * 0.125);
        CVector pos = *((CPlaceable*)this)->GetPosition();
        float dx = x2 - x1, dy = y2 - y1;
        float len = sqrt(dx * dx + dy * dy + 0.0f * 0.0f);
        float f = ((pos.x - x1) * dx + (pos.y - y1) * dy + 0.0f * 0.0f) / (len * len);
        if (0.001f < f && f < 1.001f) {
            float cx = dx * f + x1 - pos.x, cy = dy * f + y1 - pos.y, cz = 0.0f * f + 0.0f - 0.0f;
            float dist = sqrt(cx * cx + cy * cy + cz * cz);
            if (dist < 3.0f) {
                float d1 = (float)(n1->dist / 3.0), d2 = (float)(n2->dist / 3.0);
                float d = (d2 - d1) * f + d1;
                this->m_fCurrentRailDistance = d;
                CColModel* cm = gModelInfos[this->m_modelIndex]->m_pColModel;
                d = (float)(d - (cm->m_vecMax.y - cm->m_vecMin.y) * 0.5);
                this->m_fCurrentRailDistance = d;
                if (0.0f > d)
                    this->m_fCurrentRailDistance = d + gTrackLengths[track];
                float* ms = &m_vecMoveSpeed.x;
                float sp = sqrt(ms[1] * ms[1] + ms[0] * ms[0] + ms[2] * ms[2]);
                this->m_fTrainSpeed = sp;
                bool fwd = dx * ms[0] + ms[1] * dy + ms[2] * 0.0f > 0.0f;
                if (((unsigned char)field_5b8 >> 6 & 1) == fwd)
                    this->m_fTrainSpeed = -sp;
                return;
            }
            float l1 = BlendLightingNibbles(n1->GetLightingFromCollision(), 0.5f);
            float l2 = BlendLightingNibbles(n2->GetLightingFromCollision(), 0.5f);
            this->m_fContactSurfaceBrightness = (l2 - l1) * f + l1;
        }
        i = next;
    }
}

// 0x707630
void SkipToNextAllowedStation(CTrain* v) {
    CTrain* t = v;
    while (t->m_pPrevCarriage) t = t->m_pPrevCarriage;
    float outVal = t->m_fCurrentRailDistance;
    int idx;
    float fd;
    do {
        FindNextStationPositionInDirection((((unsigned char)t->field_5b8) >> 6) & 1, outVal, &outVal, &idx);
        fd = (float)GetLevelFromPosition(&gTrainStations[idx].x);
    } while (fd > GetStatValue(0xb5) + 1.0); // asm 707670-7076cd
    if (t->field_5b8 & 0x40) {
        t->m_fCurrentRailDistance = (float)(outVal - 20.0);
        t->m_fTrainSpeed = 0.1f;
    } else {
        t->m_fCurrentRailDistance = (float)(outVal + 20.0);
        t->m_fTrainSpeed = -0.1f;
    }
    StreamingLoadScene(&gTrainStations[idx].x);
    LoadAllRequestedModels(0);
    float* tp = t->m_matrix ? &t->m_matrix->pos.x : &t->m_placement.x;
    float dx = gTrainStations[idx].x - tp[0];
    float dy = gTrainStations[idx].y - tp[1];
    float dist = sqrtf(dx * dx + dy * dy);
    CGameLogic_PassTime((int)(dist / 20.0 + 23.0));
}

// the four track files, and the distance along track 0 of every station
// 0x7077a0
void InitTrains() {
    gTrain = 0;
    CTrain::GenTrain_Status = 0;
    if (!gTrackNodes[0])
        ReadAndInterpretTrackFile("data\\paths\\tracks.dat", &gTrackNodes[0], &gNumTrackNodes[0], &gTrackLengths[0], 0);
    if (!gTrackNodes[1])
        ReadAndInterpretTrackFile("data\\paths\\tracks3.dat", &gTrackNodes[1], &gNumTrackNodes[1], &gTrackLengths[1], 1);
    if (!gTrackNodes[2])
        ReadAndInterpretTrackFile("data\\paths\\tracks2.dat", &gTrackNodes[2], &gNumTrackNodes[2], &gTrackLengths[2], 2);
    if (!gTrackNodes[3])
        ReadAndInterpretTrackFile("data\\paths\\tracks4.dat", &gTrackNodes[3], &gNumTrackNodes[3], &gTrackLengths[3], 3);
    for (int i = 0; i < 6; i++) {
        int t;
        int n = FindClosestTrackNode(gTrainStations[i], &t);
        unsigned d = gTrackNodes[0][n].dist;
        gFloatTable[i] = d / 3.0;
    }
}

// The usable speed decreases as the train approaches a station on track 0.
// 0x705e30
bool CTrain::FindMaximumSpeedToStopAtStations(float* maxSpeed) {
    *maxSpeed = 50.0f;
    if (m_nTrackId != 0)
        return false;
    bool forward = (field_5b8 & 0x40) != 0;
    float length = gTrackLengths[0];
    float nearest = 10000.0f;
    float position = this->m_fCurrentRailDistance;
    for (int i = 0; i < 6; ++i) {
        float distance = gFloatTable[i] - position;
        distance = (float)(forward ? distance + 40.0 : distance - 40.0);
        while (length * 0.5 < distance)
            distance -= length;
        while (distance < -length * 0.5)
            distance += length;
        if (!forward)
            distance = -distance;
        if (distance > 0.0f && distance < nearest)
            nearest = distance;
    }
    *maxSpeed = nearest < 500.0f ? (float)((1.0 - (500.0f - nearest) / 500.0f) * 50.0) : 100000.0f;
    return nearest < 5.0f;
}

// a train of config's carriages (models 0x94b528) at track node (nearest to p when node < 0); the first
// carriage in *out, the last in *last; mission trains (b) keep the given position for the first one
// 0x7078c0
void CreateMissionTrain(CVector p, bool dir, int config, CTrain** out, CTrain** last, int node, int track, bool b) {
    if (node < 0)
        node = FindClosestTrackNode(p, &track);
    float dist = (float)(gTrackNodes[track][node].dist / 3.0);
    CTrain* cars[22];
    int n = 0;
    CTrain* prev = 0;
    for (int* m = gTrainConfigs[config]; *m; m++) {
        void* mem = CVehicle::operator new(sizeof(CTrain)); // `new CTrain` (the original's EH form) scores lower here for now
        CTrain* t = mem ? ::new (mem) CTrain(*m, 4) : 0;
        t->m_matrix->SetTranslate(0.0f, 0.0f, 0.0f);
        t->m_fCurrentRailDistance = dist;
        t->m_vehicleFlagBytes[0] |= 8;
        t->m_nNodeIndex = (short)node;
        t->m_typeStatus = t->m_typeStatus & 7 | 0x20;
        t->field_5b8 = (t->field_5b8 & ~0x20 | (b & 1) << 5) & ~0x40 | (dir & 1) << 6;
        t->m_nTrackId = (char)track;
        if (b)
            t->field_5b8 &= 0x7f;
        if (!prev) {
            if (b) {
                // the original calls FindPositionOnTrackFromCoors on both arms of the matrix test (two call sites)
                if (t->m_matrix) {
                    t->m_matrix->pos = p;
                    t->FindPositionOnTrackFromCoors();
                } else {
                    *t->m_placement.GetPos() = p;
                    t->FindPositionOnTrackFromCoors();
                }
            }
            t->m_fLength = 0.0f;
        } else {
            CColModel* col = gModelInfos[(dir ? t : prev)->m_modelIndex]->m_pColModel;
            float len = col->m_vecMax.y - col->m_vecMin.y;
            if (dir) {
                t->m_fLength = -len;
                dist -= len;
            } else {
                t->m_fLength = len;
                dist += len;
            }
        }
        cars[n++] = t;
        if (!prev) {
            t->field_5b8 |= 8;
            if (out)
                *out = t;
        } else {
            t->field_5b8 &= ~8;
            t->m_vehicleFlagBytes[2] |= 2;
            prev->field_5b8 &= ~0x10;
        }
        t->field_5b8 |= 0x10;
        if (last)
            *last = t;
        t->m_pPrevCarriage = prev;
        if (prev)
            ((CEntity*)prev)->RegisterReference((CEntity**)&t->m_pPrevCarriage);
        t->m_pNextCarriage = 0;
        if (prev) {
            prev->m_pNextCarriage = t;
            ((CEntity*)t)->RegisterReference((CEntity**)&prev->m_pNextCarriage);
        }
        t->ProcessControl();
        prev = t;
    }
    for (int i = n - 1; i >= 0; i--) {
        WorldRemove((CEntity*)cars[i]);
        WorldAdd((CEntity*)cars[i]);
    }
    CTrain* first = *out;
    if (first->m_modelIndex != 0x1c1) {
        AddPedInCar(first, 1, -1, 0, 0, 0);
        CPed* driver;
        if (*out && (driver = (*out)->m_driver) != 0)
            driver->m_intelligence->SetPedDecisionMakerType(6);
    }
    bool has = false;
    for (CTrain* c = *out; c; c = c->m_pNextCarriage)
        if (c->m_modelIndex == 0x21a) {
            has = true;
            break;
        }
    for (CTrain* c = *out; c; c = c->m_pNextCarriage)
        c->field_5b9 = c->field_5b9 & ~4 | has << 2;
}
static __forceinline CVector* CamPos_707() { return gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos(); }
static __forceinline CTrainNode* TrainNode_707(int t, int i) { return &gTrackNodes[t][i]; }
static __forceinline float NodeDist2D_707(int t, int i, const CVector& p) {
    float nx = TrainNode_707(t, i)->x * 0.125;
    float ny = TrainNode_707(t, i)->y * 0.125;
    float dx = nx - p.x;
    float dy = ny - p.y;
    return sqrtf(dx * dx + dy * dy);
}
// walks the chosen node (in the chosen direction) until it is at least 170 from p; the last distance
static __forceinline float WalkTrainNode_707(int t, const CVector& p, int* prev) {
    float d;
    do {
        *prev = CTrain::GenTrain_GenerationNode;
        if (CTrain::GenTrain_Direction) {
            if (--CTrain::GenTrain_GenerationNode < 0)
                CTrain::GenTrain_GenerationNode += gNumTrackNodes[t];
        } else
            CTrain::GenTrain_GenerationNode = (CTrain::GenTrain_GenerationNode + 1) % gNumTrackNodes[t];
        d = NodeDist2D_707(t, CTrain::GenTrain_GenerationNode, p);
    } while (d < 170.0f);
    return d;
}
// every 950 ms (every frame near a station): removes ambient trains far from the camera (and not
// the player's); when none is left, creates the chosen one once its models are loaded, or chooses a
// track node (track 0, or track 1 in region 2) near enough to the player but at least 170 away
// 0x707c20
void TrainGeneration() {
    static bool bPlayerNearStation; // 0xcb9208 (type from the b prefix)
    static int DeterministicTrainConfig; // 0xcb9204
    if (gTimeMs / 3000 != gPrevTimeInMs / 3000) {
        bPlayerNearStation = 0;
        for (int i = 0; i < 6; i++) {
            CVector pp;
            CVector* q = FindPlayerCoors(&pp, -1);
            float dx = gTrainStations[i].x - q->x;
            float dy = gTrainStations[i].y - q->y;
            float d = sqrtf(dx * dx + dy * dy);
            if (d < 60.0)
                bPlayerNearStation = 1;
        }
    }
    unsigned every;
    float range;
    if (bPlayerNearStation) {
        range = 100.0f;
        every = 1;
    } else {
        range = 70.0f;
        every = 950;
    }
    if (gTimeMs / every == gPrevTimeInMs / every)
        return;
    bool haveTrain = false;
    for (int i = gVehiclePool->size; i != 0;) {
        i--;
        CVehiclePoolSlot* v = gVehiclePool->GetAt(i);
        if (!v || v->m_nVehicleSubType != 6 || !(((CTrain*)v)->field_5b8 & 8) || (((CTrain*)v)->field_5b8 & 0x20))
            continue;
        haveTrain = true;
        bool isFar = true;
        for (CTrain* c = (CTrain*)v; c; c = c->m_pNextCarriage) {
            CVector* p = c->m_matrix ? &c->m_matrix->pos : (CVector*)&c->m_placement;
            CVector* cam = CamPos_707();
            float dx = cam->x - p->x;
            float dy = cam->y - p->y;
            if (c == FindPlayerVehicle(-1, false) || !(sqrtf(dx * dx + dy * dy) >= 220.0))
                isFar = false;
        }
        if (isFar)
            for (CTrain* c = (CTrain*)v; c;) {
                CTrain* next = c->m_pNextCarriage;
                WorldRemove((CEntity*)c);
                delete (CVehicle*)c;
                c = next;
            }
    }
    if (gTrain)
        return;
    if (CTrain::GenTrain_Status != 0) {
        if (CTrain::GenTrain_Status != 1)
            return;
        bool loaded = true;
        for (int* m = gTrainConfigs[CTrain::GenTrain_TrainConfig]; *m; m++)
            if (gStreamingInfo[*m].loadState != 1) {
                RequestModel(*m, 8);
                loaded = false;
            }
        if (!loaded)
            return;
        CVector cam = *CamPos_707();
        int node = CTrain::GenTrain_GenerationNode, track = CTrain::GenTrain_Track;
        if (NodeDist2D_707(track, node, cam) > 60.0) {
            CVector zero;
            zero.x = zero.y = zero.z = 0.0f;
            CTrain* train;
            CreateMissionTrain(zero, CTrain::GenTrain_Direction, CTrain::GenTrain_TrainConfig, &train, 0, node, track, false);
            int n;
            if (CTrain::GenTrain_Track == 0) {
                n = rand() % 30 + 15;
                CTrainNode* t = TrainNode_707(CTrain::GenTrain_Track, CTrain::GenTrain_GenerationNode);
                float dx = (float)(t->x * 0.125) - 2222.0;
                float dy = (float)(t->y * 0.125) - -1750.0;
                if (sqrtf(dx * dx + dy * dy) < 300.0f)
                    n /= 2;
            } else
                n = rand() % 7 + 7;
            float speed;
            train->FindMaximumSpeedToStopAtStations(&speed);
            float cap = (float)n;
            if (speed > cap)
                speed = cap;
            SetTrainSpeed(train, speed);
            train->m_autoPilot.m_nCruiseSpeed = (char)n;
        }
        for (int* m = gTrainConfigs[CTrain::GenTrain_TrainConfig]; *m; m++) {
            SetModelIsDeletable(*m);
            SetModelTxdIsDeletable(*m);
        }
        CTrain::GenTrain_Status = 0;
        return;
    }
    if (haveTrain)
        return;
    CVector pl = *CamPos_707();
    CTrain::GenTrain_Track = 0;
    CTrain::GenTrain_GenerationNode = rand() % gNumTrackNodes[CTrain::GenTrain_Track];
    CTrainNode* t = TrainNode_707(CTrain::GenTrain_Track, CTrain::GenTrain_GenerationNode);
    CVector np;
    np.x = t->x * 0.125;
    np.y = t->y * 0.125;
    np.z = t->z * 0.125;
    float d = NodeDist2D_707(CTrain::GenTrain_Track, CTrain::GenTrain_GenerationNode, pl);
    bool walk = range > d;
    if (walk) {
        CVector pp;
        if (!(np.z + 6.0 > FindPlayerCoors(&pp, -1)->z)) {
            CVector qq;
            CVector* q = FindPlayerCoors(&qq, -1);
            CVector qv;
            qv.x = q->x;
            qv.y = q->y;
            qv.z = q->z;
            if (!(CullZoneAttribs(qv) & 0x880) && (CullZoneAttribs(np) & 0x800))
                walk = false;
        }
    }
    if (walk) {
        CTrain::GenTrain_Direction = rand() & 1;
        int prev;
        if (d < 170.0f)
            d = WalkTrainNode_707(CTrain::GenTrain_Track, pl, &prev);
        CTrain::GenTrain_TrainConfig = DeterministicTrainConfig = (DeterministicTrainConfig + 1) % 8;
        CTrain::GenTrain_Status = 1;
        if (d > 220.0)
            CTrain::GenTrain_GenerationNode = prev; // sic: one node back
        return;
    }
    if (CTrain::GenTrain_Status != 0 || gWeatherRegion != 2)
        return;
    CTrain::GenTrain_Track = 1;
    CTrain::GenTrain_GenerationNode = rand() % gNumTrackNodes[CTrain::GenTrain_Track];
    d = NodeDist2D_707(CTrain::GenTrain_Track, CTrain::GenTrain_GenerationNode, pl);
    if (!(range > d))
        return;
    CTrain::GenTrain_Direction = rand() & 1;
    if (d < 170.0f) {
        int prev;
        d = WalkTrainNode_707(CTrain::GenTrain_Track, pl, &prev);
    }
    if (d < 220.0) {
        CTrain::GenTrain_Status = 1;
        CTrain::GenTrain_TrainConfig = rand() % 2 + 8;
    }
}

// 0x705fa0
void MarkEntitiesForPlayback(CPtrNodeDouble** list, CPhysical* vehicle) {
    for (CPtrNodeDouble* node = *list; node;) {
        CPhysical* entity = (CPhysical*)node->item;
        node = node->next;
        if (entity == vehicle)
            continue;
        entity->m_physicalFlags |= 0x800;
        if ((entity->m_typeStatus & 7) == 4 && ((entity->m_flags & 4) || (entity->m_flags & 0x40000))) {
            int model = entity->m_modelIndex;
            if (model == MI_OBJECTFORMAGNOCRANE1 || model == MI_OBJECTFORMAGNOCRANE2 ||
                model == MI_OBJECTFORMAGNOCRANE3) {
                entity->SetIsStatic(0);
                entity->AddToMovingList();
                entity->m_restFrames = 0;
            }
        }
    }
}

// 0x706960
void MarkPlaybackArea(CVector pos, float radius, CPhysical* vehicle, bool onlyVehicles) {
    int x0 = (int)floor((float)((pos.x - radius) / 50.0 + 60.0));
    int y0 = (int)floor((float)((pos.y - radius) / 50.0 + 60.0));
    int x1 = (int)floor((float)((pos.x + radius) / 50.0 + 60.0));
    int y1 = (int)floor((float)((pos.y + radius) / 50.0 + 60.0));
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 > 119) x1 = 119;
    if (y1 > 119) y1 = 119;
    if (gScanCode == 0xffff) {
        ClearScanCodes();
        gScanCode = 1;
    } else
        ++gScanCode;
    for (int y = y0; y <= y1; ++y)
        for (int x = x0; x <= x1; ++x) {
            CRepeatSector& sector = gRepeatSectors[(y & 15) * 16 + (x & 15)];
            MarkEntitiesForPlayback(&sector.lists[0].first, vehicle);
            if (!onlyVehicles) {
                MarkEntitiesForPlayback(&sector.lists[1].first, vehicle);
                MarkEntitiesForPlayback(&sector.lists[2].first, vehicle);
            }
        }
}

static __forceinline void UpdateTrainStationStop_708(CTrain* engine, unsigned char preserve, unsigned char set, char passengerStep) {
    for (CTrain* car = engine; car; car = car->m_pNextCarriage) {
        car->field_5b8 = (car->field_5b8 & preserve) | set;
        car->m_nPassengersGenerationState = passengerStep;
    }
}

static inline const CVector& TrainPos(CTrain* train) { return *PLACEABLE_POS(train); }
static inline float TrainSquare(float a) { return a * a; }
static inline float TrainMin(float a, float b) { return a < b ? a : b; }
static inline float TrainMax(float a, float b) { return a > b ? a : b; }

// 0x708ad0..0x709216 of CTrain::ProcessControl, the engine car (flags bit 3). One copy of the pad lookup,
// the proximity check, the speed integration and the derailment test serves both the player's train
// (0x708b41: throttle and brake from the pad) and the AI engine (0x708bfb: station stops and the cruise
// speed). The original looks the pad up before the two paths split, and shares everything after 0x708d8e.
static __forceinline void EngineTrainControl_708(CTrain* train, CTrainNode* nodes, short count) {
    CPad* pad = CPad::GetPad(0);
    if (train->m_driver && train->m_driver->IsPlayer())
        pad = train->m_driver->GetPad();
    int cars = 0;
    for (CTrain* car = train->m_pNextCarriage; car; car = car->m_pNextCarriage)
        ++cars;
    unsigned char engineFlags = train->field_5b8;
    if (!(engineFlags & 0x40))
        train->m_fTrainSpeed = -train->m_fTrainSpeed;
    if ((train->m_typeStatus & 0xf8) == 0) {
        // the player's train: pad -> gas and brake
        float absSpeed = train->m_fTrainSpeed < 0.0f ? -train->m_fTrainSpeed : train->m_fTrainSpeed;
        if (absSpeed < 0.001f) {
            train->m_fTrainBrake = 0.0f;
            train->m_fTrainGas = (float)(pad->GetAccelerate() - pad->GetBrake());
        } else if (train->m_fTrainSpeed > 0.0f) {
            train->m_fTrainBrake = (float)pad->GetBrake();
            train->m_fTrainGas = (float)pad->GetAccelerate();
        } else {
            train->m_fTrainGas = (float)-pad->GetBrake();
            train->m_fTrainBrake = (float)pad->GetAccelerate();
        }
    } else {
        // the AI engine: stop at a station, then drive to cruise speed
        float wanted = train->m_autoPilot.m_nCruiseSpeed;
        unsigned& stopTime = train->m_nTimeWhenStoppedAtStation;
        unsigned delay = ((unsigned char)train->field_5b9 & 4) ? 20000 : 10000;
        unsigned elapsed = gTimeMs - stopTime;
        if (elapsed < delay) {
            wanted = 0.0f;
            if (!(engineFlags & 2))
                UpdateTrainStationStop_708(train, 0xff, 6, 0);
        } else if (elapsed < delay + 8000) {
            wanted = 0.0f;
            if (engineFlags & 2)
                UpdateTrainStationStop_708(train, 0xfb, 0, 4);
        } else if (elapsed < delay + 8000 + 4000) {
            if (engineFlags & 2)
                UpdateTrainStationStop_708(train, 0xfd, 0, 4);
        } else if (engineFlags & 0x80) {
            float stationSpeed;
            if (train->FindMaximumSpeedToStopAtStations(&stationSpeed)) {
                stopTime = gTimeMs;
                wanted = 0.0f;
            } else {
                wanted = wanted < stationSpeed ? wanted : stationSpeed;
            }
        }

        float error = wanted / 50.0f - train->m_fTrainSpeed;
        if (error > 0.0f) {
            train->m_fTrainGas = error * 30.0f < 1.0f ? error * 30.0f : 1.0f;
            train->m_fTrainGas *= 255.0f;
            train->m_fTrainBrake = 0.0f;
        } else {
            train->m_fTrainGas = 0.0f;
            train->m_fTrainBrake = -error * 30.0f < 1.0f ? -error * 30.0f : 1.0f;
            train->m_fTrainBrake *= 255.0f;
        }
    }
    CPlaceable* place = (CPlaceable*)train;
    CVector& velocity = train->m_vecMoveSpeed;
    if (train->field_5b9 & 2) {
        CVector offset;
        if (TrainScriptProximity(*PLACEABLE_POS(train), velocity, 1, &offset) < 230.0) {
            CVector forward;
            CVector* direction = place->GetForward(&forward);
            train->m_fTrainGas = DotProduct(offset, *direction) > 0.0f
                ? TrainMin(0.0f, train->m_fTrainGas)
                : TrainMax(0.0f, train->m_fTrainGas);
            if (TrainScriptProximity(*PLACEABLE_POS(train), velocity, 0, &offset) < 230.0)
                train->m_fTrainBrake = 512.0f;
        }
    }
    int weight = cars + 3; // the engine counts as three carriages (the original adds the 3 here, at the use)
    train->m_fTrainSpeed += train->m_fTrainGas * 0.00390625f * gTimeStep * 0.002f / weight;
    if (train->m_fTrainBrake != 0.0f) {
        float absSpeed = train->m_fTrainSpeed < 0.0f ? -train->m_fTrainSpeed : train->m_fTrainSpeed;
        float amount = train->m_fTrainBrake * 0.00390625f * gTimeStep * 0.006f / weight;
        if (absSpeed < amount)
            train->m_fTrainSpeed = 0.0f;
        else
            train->m_fTrainSpeed = train->m_fTrainSpeed < 0.0f ? train->m_fTrainSpeed + amount : train->m_fTrainSpeed - amount;
    }
    train->m_fTrainSpeed *= (float)pow(0.99975f, gTimeStep);
    if (!train->trainFlags.bClockwiseDirection)
        train->m_fTrainSpeed = -train->m_fTrainSpeed;
    train->m_fCurrentRailDistance += train->m_fTrainSpeed * gTimeStep;
    if ((train->m_typeStatus & 0xf8) != 0)
        return; // the derailment tests are the player's train only (0x708fd5)
    if ((train->m_fTrainSpeed < 0.0f ? -train->m_fTrainSpeed : train->m_fTrainSpeed) > gDerailSpeedScale * 0.95f) {
        CPad::GetPad(0)->StartShake(300, 70, 0);
        // the original evaluates the placeable's position once per argument (three inline copies)
        gCamera.CamShake(0.1f, PLACEABLE_POS(train)->x, PLACEABLE_POS(train)->y, PLACEABLE_POS(train)->z);
    }
    if ((train->m_fTrainSpeed < 0.0f ? -train->m_fTrainSpeed : train->m_fTrainSpeed) > gDerailSpeedScale) {
        int nodeIndex = train->m_nNodeIndex;
        int prev = nodeIndex - 1;
        // sic: both wrap to count, not count - 1.
        if (prev < 0)
            prev = (short)count;
        int prev2 = prev - 1;
        if (prev2 < 0)
            prev2 = (short)count;
        CVector ahead = nodes[train->m_nNodeIndex].GetPosition() - nodes[prev].GetPosition();
        CVector behind = nodes[prev].GetPosition() - nodes[prev2].GetPosition();
        ahead.Normalise();
        behind.Normalise();
        float dot = DotProduct(ahead, behind);
        if (dot < gDerailBendLimit) {
            CTrain* current = train;
            bool tunnel = false;
            while (current && !tunnel) {
                tunnel = current->IsInTunnel();
                current = current->m_pNextCarriage;
            }
            if (!tunnel) {
                for (CTrain* car = train; car; car = car->m_pNextCarriage) {
                    car->field_5b9 |= 1;
                    car->m_physicalFlags &= 0xfffdfffb;
                    car->SetIsStatic(0);
                }
                train->CPhysical::ProcessControl();
            }
        }
    }
}

static float TrainNodeDistance_708(const CTrainNode& node) {
    return (float)(node.dist / 3.0);
}

// 0x708510 draft: nearest track-side ped/vehicle lookup that hands the train a seek task.
// Control flow follows the asm; the x87 float chains and many callees are placeholders.

// 0x708510
void CTrain::AddNearbyPedAsRandomPassenger() {
    CTrain* train = this; // the raw address: compared with the pointers in the other entities
    CPed* player = (CPed*)FindPlayerPed(-1);
    if (player->m_pVehicle == train)
        return;
    CTask* ped = player->m_intelligence->m_TaskMgr.primary[3];
    if (ped) {
        int id = ped->GetTaskType();
        if ((id == 0x2bd || (id = ped->GetTaskType(), id == 0x2bc)) && ((CTaskComplexEnterCar*)ped)->m_Car == train)
            return;
    }
    int mode = ((unsigned char)this->field_5b8 >> 6) & 1;
    unsigned char b5cb = this->m_nPassengerCounts;
    if ((b5cb & 0xf) == (b5cb >> 4))
        return;
    CPed** slot = &train->m_pTemporaryPassenger;
    if (*slot) {
        CPed* cur = *slot;
        unsigned bit12 = (cur->m_nFourthPedFlags >> 0x12) & 1;
        if (bit12 == 0 && !(cur->m_nPedFlags & 0x100))
            return;
        if (bit12 != 0 && (cur->m_nPedFlags & 0x100))
            return;
        if (cur->m_intelligence->FindTaskInAnySlot(0x2c3) != 0)
            return;
        if (*slot)
            ((CEntity*)*slot)->CleanUpOldReference((CEntity**)slot);
        cur = *slot;
        if (!(cur->m_nFourthPedFlags & 0x40000) && (cur->m_nPedFlags & 0x100) && cur->m_pVehicle == train)
            RemovePedFromWorld(cur);
        *slot = 0;
    }

    // train position (+0x14 points at a matrix, else the +4 vector) and distance terms
    CMatrix* pA = this->m_matrix;
    CVector* pB = pA ? &pA->pos : (CVector*)&train->m_placement;
    float dotNeg = -(pB->z * pA->right.z + pB->x * pA->right.x + pB->y * pA->right.y);
    float bestDist = 999999.0f;
    CPed* best = 0;
    float bestVec[3] = {0.0f, 0.0f, 0.0f};
    ObjectPool<CPed>* mgr = gPedPool;
    int count = mgr->size;
    if (count == 0)
        return;
    int idx = count;
    do {
        idx--;
        if (PoolIsFree(mgr, idx))
            continue;
        CPed* e = ((CPed*)(&mgr->objects[idx]));
        if (!e || e->m_createdBy != 1)
            continue;
        if (FindPedGroupOf(e) != 0 || e->m_playerData != 0)
            continue;
        if (e->m_pedType == 6)
            continue;
        if (e->m_nPedFlags & 0x100)
            continue;
        if (e->m_nFourthPedFlags & 0x40000)
            continue;
        int type = e->m_pedState;
        if (type == 0x36 || type == 0x37 || type == 0x38)
            continue;
        if (e->m_intelligence->FindTaskInAnySlot(700) != 0)
            continue;
        CMatrixLink* sub = e->m_matrix;
        CVector* pC = sub ? &sub->pos : (CVector*)&e->m_placement;
        CVector* pT = ((CPlaceable*)train)->GetPosition();
        float vec[3] = {pC->x - pT->x, pC->y - pT->y, pC->z - pT->z};
        float dist = ((CVector*)vec)->MagnitudeSqr();
        if (dist > 625.0f)
            continue;
        float s = DotProduct(*pC, pA->right) + dotNeg;
        bool take = mode == 0 ? s <= 0.0f : (mode != 1 || s >= 0.0f);
        if (take && dist < bestDist) {
            bestDist = dist;
            best = e;
            for (int k = 0; k < 3; k++)
                bestVec[k] = vec[k];
        }
    } while (idx != 0);
    if (!best)
        return;

    CVector pos(bestVec[0], bestVec[1], bestVec[2]);
    int door = 0;
    GetNearestCarDoor(best, train, &pos, &door);
    // EBX holds the train from 0x708842 through both boarding constructors.
    CMatrix inverse;
    InvertMatrix(train->m_matrix, &inverse);
    CVector rel = inverse * pos;
    CVector np = mode == 0 ? rel - train->m_matrix->right : train->m_matrix->right + rel;

    // seek task (0x58) carrying the target position at +0x44
    // placement form kept: the original's `new` expressions here (EH states 1-5, with a temporary
    // CEntitySeekPosCalculatorXYOffset that has a dtor) score lower (28.8% -> 27.3%) until that temporary is modelled
    void* seekMem = CTask::operator new(0x58);
    CTaskComplexSeekEntityXYOffset* seek = 0;
    if (seekMem) {
        ::new (seekMem) CTaskComplexSeekEntityXYOffset(train, 50000, 1000, 1.0f, 2.0f, 2.0f, true, true);
        seek = (CTaskComplexSeekEntityXYOffset*)seekMem;
        seek->calc.offset = np;
        seek->moveState = 7;
    }
    CTaskComplexSequence* seq = 0;
    void* seqMem = CTask::operator new(0x40);
    if (seqMem) {
        ::new (seqMem) CTaskComplexSequence();
        seq = (CTaskComplexSequence*)seqMem;
    }
    seq->AddTask((CTask*)seek);
    void* altMem = CTask::operator new(0x50);
    void* alt = 0;
    if (altMem) {
        if (mode == 0)
            ::new (altMem) CTaskComplexEnterCarAsDriver(train);
        else
            ::new (altMem) CTaskComplexEnterCarAsPassenger(train, 0, false);
        alt = altMem;
    }
    seq->AddTask((CTask*)alt);
    best->m_intelligence->m_TaskMgr.SetTask(seq, 3, 0);
    unsigned char b = this->m_nPassengerCounts;
    this->m_nPassengerCounts = (((b + 1) ^ b) & 0xf) ^ b;
    *slot = best;
    ((CEntity*)best)->RegisterReference((CEntity**)slot);
}

// CPlaceable::GetHeading (0x444b40) inlined exactly as the original does in CTrain::ProcessControl:
// atan2(-matrix.up.x, up.y), or the placement's heading without a matrix. Kept local because the shared
// header declares GetHeading __declspec(noinline).
static inline float TrainHeading_708(CTrain* train) {
    CMatrix* m = train->m_matrix;
    return m ? atan2(-m->up.x, m->up.y) : train->m_placement.heading;
}

// 0x708a20
void CTrain::ProcessControl() {
    CTrain* train = this;
    train->m_vehicleFlagBytes[1] &= ~0x20;
    CAEVehicleAudioEntity* audio = &train->GetVehicleAudio();
    audio->Service();
    if (gbModelViewer)
        return;
    CVector vertical, forward, right, previousPosition;
    previousPosition = *PLACEABLE_POS(train);
    // Bind before the heading calculation for the x87 load order in the collision probe.
    const CVector& velocity = m_vecMoveSpeed;
    float previousHeading = TrainHeading_708(train);
    unsigned char track = (unsigned char)train->m_nTrackId;
    float length = gTrackLengths[track];
    CTrainNode* nodes = gTrackNodes[track];
    short count = (short)gNumTrackNodes[track];
    // The derailed path (field_5b9 bit 0) is the original's else block: it sits after the whole
    // normal path (0x709ead) and is reached by the branch at the top of the function.
    if (!(train->field_5b9 & 1)) {
        unsigned char flags = field_5b8;
        float& distance = this->m_fCurrentRailDistance;
        if (flags & 8) {
            EngineTrainControl_708(train, nodes, count);
        } else {
            if (CTrain* previous = m_pPrevCarriage) {
                m_fTrainSpeed = previous->m_fTrainSpeed;
                distance = previous->m_fCurrentRailDistance + this->m_fLength;
            } else {
                m_fTrainSpeed *= (float)pow((double)0.99f, (double)gTimeStep);
                distance += m_fTrainSpeed * gTimeStep;
            }
            if ((flags & 1) && (flags & 2) && m_modelIndex == 570 && !(flags & 0x20)) {
                // station stop: passengers to leave (low nibble), then to enter (high nibble), then the seek tasks
                if (this->m_nPassengersGenerationState == 0) {
                    if (((CPed*)FindPlayerPed(-1))->m_pVehicle == (CVehicle*)this) {
                        this->m_nPassengerCounts &= 0xf0;
                    } else {
                        m_nPassengerCounts ^= (((rand() & 3) + 1) ^ m_nPassengerCounts) & 0xf;
                    }
                    this->m_nPassengersGenerationState = 1;
                }
                if (this->m_nPassengersGenerationState == 1) {
                    RemoveRandomPassenger(this);
                    if (!(this->m_nPassengerCounts & 0xf))
                        this->m_nPassengersGenerationState = 2;
                }
                if (this->m_nPassengersGenerationState == 2) {
                    if (((CPed*)FindPlayerPed(-1))->m_pVehicle == (CVehicle*)this) {
                        this->m_nPassengerCounts &= 0xf;
                    } else {
                        this->m_nPassengerCounts = (unsigned char)((((rand() & 3) + 1) << 4 & 0xf0) | (this->m_nPassengerCounts & 0xf));
                    }
                    this->m_nPassengersGenerationState = 3;
                }
                if (this->m_nPassengersGenerationState == 3 && (this->field_5b8 & 4)) {
                    this->AddNearbyPedAsRandomPassenger();
                    if ((this->m_nPassengerCounts & 0xf) == (this->m_nPassengerCounts >> 4))
                        this->m_nPassengersGenerationState = 4;
                }
            }
        }

        while (distance < 0.0f)
            distance += length;
        while (length <= distance)
            distance -= length;
        // Keep the wrapped index and the distance at the end of the segment separate.
        unsigned short& nodeIndex = m_nNodeIndex;
        unsigned short nextNode, frontNode;
        float start, end, segment, t;
        start = TrainNodeDistance_708(nodes[nodeIndex]);
        nextNode = nodeIndex + 1;
        if (nextNode >= count) {
            nextNode = 0;
            end = length;
        } else {
            end = TrainNodeDistance_708(nodes[nextNode]);
        }
        while (distance < start || distance > end) {
            if (distance < start) {
                nodeIndex = (nodeIndex - 1) % count;
                audio->AddAudioEvent(100, 0.0f);
            } else {
                nodeIndex = (nodeIndex + 1) % count;
                audio->AddAudioEvent(100, 0.0f);
            }
            start = TrainNodeDistance_708(nodes[nodeIndex]);
            nextNode = nodeIndex + 1;
            if (nextNode >= count) {
                nextNode = 0;
                end = length;
            } else {
                end = TrainNodeDistance_708(nodes[nextNode]);
            }
        }
        segment = TrainNodeDistance_708(nodes[nextNode]) - TrainNodeDistance_708(nodes[nodeIndex]);
        if (segment < 0.0f)
            segment += length;
        t = (distance - TrainNodeDistance_708(nodes[nodeIndex])) / segment;
        float rearX = (float)(nodes[nextNode].x * 0.125) * t + (float)(nodes[nodeIndex].x * 0.125) * (1.0f - t);
        float rearY = (float)(nodes[nextNode].y * 0.125) * t + (float)(nodes[nodeIndex].y * 0.125) * (1.0f - t);
        float rearZ = (float)(nodes[nextNode].z * 0.125) * t + (float)(nodes[nodeIndex].z * 0.125) * (1.0f - t);

        CColModel* collision = gModelInfos[m_modelIndex]->m_pColModel;
        float wagonLength = collision->m_vecMax.y - collision->m_vecMin.y;
        float frontDistance = distance + wagonLength;
        if (frontDistance > length)
            frontDistance -= length;
        frontNode = nodeIndex;
        start = TrainNodeDistance_708(nodes[frontNode]);
        nextNode = frontNode + 1;
        if (nextNode >= count) {
            nextNode = 0;
            end = length;
        } else {
            end = TrainNodeDistance_708(nodes[nextNode]);
        }
        while (frontDistance < start || frontDistance > end) {
            frontNode = (frontNode + 1) % count;
            start = TrainNodeDistance_708(nodes[frontNode]);
            nextNode = frontNode + 1;
            if (nextNode >= count) {
                nextNode = 0;
                end = length;
            } else {
                end = TrainNodeDistance_708(nodes[nextNode]);
            }
        }
        segment = TrainNodeDistance_708(nodes[nextNode]) - TrainNodeDistance_708(nodes[frontNode]);
        if (segment < 0.0f)
            segment += length;
        t = (frontDistance - TrainNodeDistance_708(nodes[frontNode])) / segment;
        float frontX = (float)(nodes[nextNode].x * 0.125) * t + (float)(nodes[frontNode].x * 0.125) * (1.0f - t);
        float frontY = (float)(nodes[nextNode].y * 0.125) * t + (float)(nodes[frontNode].y * 0.125) * (1.0f - t);
        float frontZ = (float)(nodes[nextNode].z * 0.125) * t + (float)(nodes[frontNode].z * 0.125) * (1.0f - t);
        GetMatrixRef().pos.x = (rearX + frontX) * 0.5f;
        GetMatrixRef().pos.y = (rearY + frontY) * 0.5f;
        GetMatrixRef().pos.z = (rearZ + frontZ) * 0.5f;
        float height = -gModelInfos[m_modelIndex]->m_pColModel->m_vecMin.z;
        height += m_pHandling->m_fSuspensionLowerLimit;
        GetMatrixRef().pos.z += height;
        forward = CVector(frontX - rearX, frontY - rearY, frontZ - rearZ);
        forward.Normalise();
        if (!train->trainFlags.bClockwiseDirection)
            forward = -forward;
        vertical = CVector(0.0f, 0.0f, 1.0f);
        right = CrossProduct(forward, vertical);
        right.Normalise();
        vertical = CrossProduct(right, forward);
        GetMatrixRef().right.x = right.x;
        GetMatrixRef().right.y = right.y;
        GetMatrixRef().right.z = right.z;
        GetMatrixRef().at.x = vertical.x;
        GetMatrixRef().at.y = vertical.y;
        GetMatrixRef().at.z = vertical.z;
        GetMatrixRef().up.x = forward.x;
        GetMatrixRef().up.y = forward.y;
        GetMatrixRef().up.z = forward.z;
        float light1 = BlendLightingNibbles(nodes[frontNode].GetLightingFromCollision(), 0.5f);
        float light2 = BlendLightingNibbles(nodes[nextNode].GetLightingFromCollision(), 0.5f);
        this->m_fContactSurfaceBrightness = light1 + (light2 - light1) * t;

        CMatrix* m = m_matrix;
        m_vecMoveSpeed = ((m ? m->pos : *m_placement.GetPos()) - previousPosition) * (1.0f / gTimeStep);
        float headingChange = (m ? (float)atan2(-m->up.x, m->up.y) : m_placement.heading) - previousHeading;
        if (headingChange > PI)
            headingChange = (headingChange - TWO_PI);
        else if (headingChange < -PI)
            headingChange = (headingChange + TWO_PI);
        m_vecTurnSpeed = CVector(0.0f, 0.0f, headingChange / gTimeStep);
        if (train->trainFlags.bNotOnARailRoad) {
            // Derailment can have been triggered by the bend test above.
            m_vecMoveSpeed = -1.0f * m_vecMoveSpeed;
            m_vecTurnSpeed = -1.0f * m_vecTurnSpeed;
            ApplyMoveSpeed();
            m_vecMoveSpeed = -1.0f * m_vecMoveSpeed;
            m_vecTurnSpeed = -1.0f * m_vecTurnSpeed;
            CPhysical::ProcessControl();
        } else {
            // The lower bound rounds through a float argument. The upper bound compares the stored component.
            m_vecMoveSpeed.x = TrainMax(m_vecMoveSpeed.x, -2.0f);
            m_vecMoveSpeed.x = (m_vecMoveSpeed.x < 2.0f ? m_vecMoveSpeed.x : 2.0f);
            m_vecMoveSpeed.y = TrainMax(m_vecMoveSpeed.y, -2.0f);
            m_vecMoveSpeed.y = (m_vecMoveSpeed.y < 2.0f ? m_vecMoveSpeed.y : 2.0f);
            m_vecMoveSpeed.z = TrainMax(m_vecMoveSpeed.z, -2.0f);
            m_vecMoveSpeed.z = (m_vecMoveSpeed.z < 2.0f ? m_vecMoveSpeed.z : 2.0f);
            m_vecTurnSpeed.x = TrainMax(m_vecTurnSpeed.x, -0.1f);
            m_vecTurnSpeed.x = (m_vecTurnSpeed.x < 0.1f ? m_vecTurnSpeed.x : 0.1f);
            m_vecTurnSpeed.y = TrainMax(m_vecTurnSpeed.y, -0.1f);
            m_vecTurnSpeed.y = (m_vecTurnSpeed.y < 0.1f ? m_vecTurnSpeed.y : 0.1f);
            m_vecTurnSpeed.z = TrainMax(m_vecTurnSpeed.z, -0.1f);
            m_vecTurnSpeed.z = (m_vecTurnSpeed.z < 0.1f ? m_vecTurnSpeed.z : 0.1f);
        }

        // CEntity::UpdateRW inlined (the original has no call to it here)
        if (m_rwObject) {
            RwMatrix* rw = &m_rwObject->parent->modelling;
            if (m_matrix)
                m_matrix->UpdateRwMatrix(rw);
            else
                m_placement.UpdateRwMatrix(rw);
        }
        UpdateRwFrame();
        UpdateSectorEntries();
        m_flags = (m_flags & ~0x50u) | 0x20u;
        m_movedDistance = (previousPosition - TrainPos(train)).Magnitude();
        if (train->field_5b8 & 0x18) {
            CVector probe = TrainPos(train) + GetMatrixRef().up * gModelInfos[m_modelIndex]->m_pColModel->m_vecMax.y;
            probe += velocity * gTimeStep;
            MarkPlaybackArea(probe, 3.0f, (CPhysical*)train, false);
        }
        if (!(train->m_vehicleFlagBytes[1] & 0x20))
            ScanForPedDanger(train);
        return;
    }

    // Already derailed on entry (0x709ead).
    {
        if (!GetIsStuck()) {
            float moveLimit, turnLimit, distanceLimit;
            if (train->m_typeStatus & 0xf8) {
                moveLimit = 0.006f;
                turnLimit = 0.0015f;
                distanceLimit = 0.015f;
            } else {
                moveLimit = 0.003f;
                // 0x3a6bedfb: one ulp above 0.0009f (which the compiler rounds to 0x3a6bedfa); the
                // original's constant, from the torque threshold at 0x709ee5.
                turnLimit = 0.003f * 0.3f;
                distanceLimit = 0.005f;
            }
            m_vecForce = (m_vecForce + m_vecMoveSpeed) * 0.5f;
            m_vecTorque = (m_vecTorque + m_vecTurnSpeed) * 0.5f;
            if (m_vecForce.MagnitudeSqr() <= TrainSquare(moveLimit * gTimeStep) &&
                m_vecTorque.MagnitudeSqr() <= TrainSquare(turnLimit * gTimeStep) &&
                m_movedDistance < distanceLimit &&
                !(m_collisionImpulse > 0.0f && m_collisionEntity && (m_collisionEntity->m_typeStatus & 7) == 3)) {
#ifdef GTA_PORT
                // Port: the 10-frame wait before a train is put to rest counted frames (docs/fps V18): 30 fps ticks
                // until it is reached; at rest (10, clamped back each frame) it still counts every frame.
                if ((Port30Tick() || m_restFrames >= 10 ? ++m_restFrames : m_restFrames) > 10 &&
                    !MapCouldMoveInThisArea(PLACEABLE_POS(this)->x, PLACEABLE_POS(this)->y)) {
#else
                if (++m_restFrames > 10 && !MapCouldMoveInThisArea(PLACEABLE_POS(this)->x, PLACEABLE_POS(this)->y)) {
#endif
                    if (m_restFrames > 10)
                        m_restFrames = 10;
                    m_vecMoveSpeed = CVector(0.0f, 0.0f, 0.0f);
                    m_vecTurnSpeed = CVector(0.0f, 0.0f, 0.0f);
                    SkipPhysics();
                    return;
                }
            } else {
                m_restFrames = 0;
            }
        }
        CPhysical::ProcessControl();
        {
            CVector point, force;
            if (gBuoyancy.ProcessBuoyancy(this, m_buoyancyConstant, &point, &force)) {
                m_physicalFlags |= 0x8000000;
                float fraction = force.z / (m_mass * 0.008f * (0.01f > gTimeStep ? 0.01f : gTimeStep));
                float k = (float)pow(1.0f - 0.05f * fraction, gTimeStep);
                m_vecMoveSpeed *= k;
                m_vecTurnSpeed *= k;
                ApplyMoveForce(force);
                ApplyTurnForce(force, point);
            }
        }
    }
}

// 0x7060b0
void ReleaseOneMissionTrain(CTrain* param_1) {
    for (; param_1 != 0; param_1 = param_1->m_pNextCarriage) {
        param_1->field_5b8 = param_1->field_5b8 & 0xdf;
    }
    return;
}

// 0x706150
// the last carriage of the chain linked through +0x5d4 (the argument itself when it has no next link)
CTrain* FindCaboose(CTrain* param_1) {
    CTrain* last = param_1;
    while (last->m_pNextCarriage != 0)
        last = last->m_pNextCarriage;
    return last;
}

// 0x706170
CTrain* FindEngine(CTrain* param_1) {
    while (param_1->m_pPrevCarriage != 0) {
        param_1 = param_1->m_pPrevCarriage;
    }
    return param_1;
}

// 0x706190
CTrain* FindCarriage(CTrain* param_1, unsigned char param_2) {
    unsigned char bVar1 = 0;
    if (param_2 == 0) return param_1;
    do {
        param_1 = param_1->m_pNextCarriage;
        if (param_1 == 0) return 0;
        bVar1++;
    } while (bVar1 < param_2);
    return param_1;
}

// 0x705c80
void FindCoorsFromPositionOnTrack(float param_1, unsigned short* param_2, float* param_3) {
    short* psVar1;
    short sVar2;
    short sVar3;
    short sVar4;
    short sVar5;
    int iVar6;
    CTrainNode* iVar7;
    float fVar8;
    float fVar9;
    float fVar10;
    float fVar11;
    int iVar12;
    int iVar13;

    iVar6 = gNumTrackNodes[(intptr_t)param_2];
    iVar12 = 0;
    if (0 < iVar6) {
        iVar7 = gTrackNodes[(intptr_t)param_2];
        param_2 = &iVar7->dist;
        while (true) {
            iVar13 = (iVar12 + 1) % iVar6;
            fVar9 = param_1 - (float)*param_2 / (float)3.0;
            fVar8 = (float)iVar7[iVar13].dist / (float)3.0 - param_1;
            if ((0.0 <= fVar9) && (0.0 <= fVar8)) break;
            param_2 = param_2 + 5;
            iVar12 = iVar12 + 1;
            if (iVar6 <= iVar12) {
                return;
            }
        }
        psVar1 = &iVar7[iVar13].x;
        sVar2 = psVar1[1];
        fVar11 = (float)0.125;
        sVar3 = psVar1[2];
        sVar4 = iVar7[iVar12].y;
        sVar5 = iVar7[iVar12].z;
        fVar10 = 1.0 / (fVar9 + fVar8);
        *param_3 = fVar10 * ((float)(int)iVar7[iVar12].x * fVar11 * fVar8 +
                             (float)(int)*psVar1 * fVar11 * fVar9);
        param_3[1] = ((float)(int)sVar4 * fVar11 * fVar8 + (float)(int)sVar2 * fVar11 * fVar9) * fVar10;
        param_3[2] = fVar10 * ((float)(int)sVar5 * fVar11 * fVar8 + (float)(int)sVar3 * fVar11 * fVar9);
    }
    return;
}

// 0x705780
void CTrain::SetModelIndex(int param_2) {
    CTrain* param_1 = this;
    CVehicle::SetModelIndex(param_2);
    this->m_aTrainNodes[0] = 0;
    this->m_aTrainNodes[1] = 0;
    this->m_aTrainNodes[2] = 0;
    this->m_aTrainNodes[3] = 0;
    this->m_aTrainNodes[4] = 0;
    this->m_aTrainNodes[5] = 0;
    this->m_aTrainNodes[6] = 0;
    this->m_aTrainNodes[7] = 0;
    this->m_aTrainNodes[8] = 0;
    this->m_aTrainNodes[9] = 0;
    this->m_aTrainNodes[10] = 0;
    this->m_aTrainNodes[11] = 0;
    this->m_aTrainNodes[12] = 0;
    this->m_aTrainNodes[13] = 0;
    this->m_aTrainNodes[14] = 0;
    this->m_aTrainNodes[15] = 0;
    this->m_aTrainNodes[16] = 0;
    BikeClumpNodes(this->m_rwObject, this->m_aTrainNodes);
    return;
}

static inline void SetPosnInline(CPlaceable* e, float x, float y, float z) {
    if (e->m_matrix) {
        e->m_matrix->pos.x = x;
        e->m_matrix->pos.y = y;
        e->m_matrix->pos.z = z;
    } else {
        e->m_placement.x = x;
        e->m_placement.y = y;
        e->m_placement.z = z;
    }
}
static inline void SetPositionInline(CPlaceable* e, const CVector& v) { SetPosnInline(e, v.x, v.y, v.z); }
// 0x707480
// CVector by value (the caller 0x471d61 fills the slots with integer moves)
void SetTrainPosition(CTrain* param_1, CVector pos) {
    SetPositionInline(param_1, pos);
    param_1->FindPositionOnTrackFromCoors();
}

// CPlaceable::SetPosn(x, y, z) and SetPosition(const CVector&) of the original, inline (0x421d10 is the
// out-of-line SetPosn). The reference form reads y and z into temporaries before the first store.
static inline void SetVectorInline(CVector& dst, float x, float y, float z) { dst = CVector(x, y, z); }
// 0x7074e0
void CTrain::Teleport(CVector pos, char param_5) {
    WorldRemove((CEntity*)this);
    SetPositionInline(this, pos);
    if (param_5 != '\0') {
        ((CPlaceable*)this)->SetOrientation(0.0f, 0.0f, 0.0f);
    }
    m_vecMoveSpeed = CVector(0.0f, 0.0f, 0.0f);
    m_vecTurnSpeed = CVector(0.0f, 0.0f, 0.0f);
    WorldAdd((CEntity*)this);
}


// 0x706660
bool CTrain::IsInTunnel() {
    CColPoint colPoint;
    CEntity* hit;
    if (ProcessVerticalLine(m_matrix ? &m_matrix->pos : m_placement.GetPos(),
                            (float)((m_matrix ? &m_matrix->pos : m_placement.GetPos())->z + 100.0),
                            &colPoint, &hit, true, false, false, false, false, false, 0))
        return true;
    return false;
}

// 0x705b50
void ShutdownTrains() {
    for (int i = 0; i < 4; i++) {
        if (gTrackNodes[i])
            delete[] gTrackNodes[i];
        gTrackNodes[i] = 0;
    }
}

// 0x705c60
float CTrain::GetDooorAngleOpenRatio(int idx) { return m_aDoors[idx].GetAngleOpenRatio(); }

// 0x7073a0
// the nearest in-use train (+0x590 == 6) to pos; with a1 set only trains with +0x5b8 bit 3 count
CEntity* FindNearestTrain(CVector pos, int a1) {
    CEntity* best = 0;
    float bestDist = 10000000.0f;
    int i = gVehiclePool->size;
    if (i != 0) {
        do {
            i--;
            if (!PoolIsFree(gVehiclePool, i)) {
                CTrain* t = (CTrain*)&gVehiclePool->objects[i];
                if (t && t->m_nVehicleType == 6) {
                    float* tp = t->m_matrix ? &t->m_matrix->pos.x : &t->m_placement.x;
                    float dx = tp[0] - pos.x;
                    float dy = tp[1] - pos.y;
                    float dist = (float)sqrt((double)(dx * dx + dy * dy));
                    if (dist < bestDist && ((char)a1 == 0 || (t->field_5b8 & 8))) {
                        best = (CEntity*)t;
                        bestDist = dist;
                    }
                }
            }
        } while (i != 0);
    }
    return best;
}

// 0x7075a0
char IsNextStationAllowed(CTrain* v) {
    CTrain* t = v;
    while (t->m_pPrevCarriage)
        t = t->m_pPrevCarriage;
    float a = t->m_fCurrentRailDistance;
    float outVal;
    int idx;
    FindNextStationPositionInDirection(((unsigned char)t->field_5b8 >> 6) & 1, a, &outVal, &idx);
    int d = GetLevelFromPosition(&gTrainStations[idx].x);
    double lim = (double)d;
    if ((double)GetStatValue(0xb5) + 1.0 < lim)
        return 0;
    return 1;
}
