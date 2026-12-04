#include "Automobile.h"
#include "DraftArg.h"
#include "PathNode.h"
#include "PathFind.h"
#include "ModelInfo.h"
#include "AutoPilot.h"
#include "CarPathLink.h"
#include "MissionEntities.h"
#include "IdList.h"
#include "Bike.h"
#include "Bmx.h"
#include "Ped.h"
#include "Matrix.h"
#include "Pool.h"
#include "Unk_422467.h"
#include "Vector.h"
#include "Unk_unit_427520.h"
#include "Unk_515960.h"
#include "Unk_548b80.h"
#include <math.h>
#include <string.h>
#include <stdlib.h>
class CUnk_427520;
void Func_42b6c0(CUnk_427520*, float, float, int); // 0x42b6c0

// Unit 0x427520-0x439140 (start: low objmap boundary, cut by affinity): car generation (behaviour; names ours).

class CUnk_427520 { // placeholder: class unknown (row 0x427520)
public:
    char pad_0[0x9b4];
    float field_9b4; // +0x9b4
};

extern double gBranchDraft_8a2270; // 0x8a2270 (0.7f widened)
// 0x429a70
float Func_429a70_41e(char* v) {
    CVector* velocity = (CVector*)(v + 0x44);
    float speed = (float)sqrt(velocity->MagnitudeSqrInline());
    float angle = speed > 0.7f ? 0.2f : (float)((double)0.9f - speed);
    return angle > gBranchDraft_8a2270 ? 0.7f : angle;
}

extern char* gPathNodes_42d[];                                          // 0x9e7294 (ThePaths +0x804): 0x1c-byte nodes per area
extern unsigned* gPathLinks_42d[];                                      // 0x9e74d4 (+0xa44): link addresses per area
extern unsigned short* gPathCarLinks[];                                 // 0x9e7834 (+0xda4): car path link index per link
extern int gVehiclePathNodeCount_42d[];                                 // 0x9e7b54 (count per area, used by the directed car-link search)
float DistToLine(const CVector* a, const CVector* b, const CVector* p); // 0x415cd0
static short FirstLink_42d(unsigned a) { return *(short*)(gPathNodes_42d[a & 0xffff] + (a >> 16) * 0x1c + 0x10); }
static int NumLinks_42d(unsigned a) { return gPathNodes_42d[a & 0xffff][(a >> 16) * 0x1c + 0x18] & 0xf; }
extern CPathFind gPathTileCoords_42d; // 0x9e6a90

static CVector LinkNodePosition_42d(const char* node) {
    const short* xyz = (const short*)(node + 8);
    CVector position = {(float)(xyz[0] * 0.125), (float)(xyz[1] * 0.125), (float)(xyz[2] * 0.125)};
    return position;
}
// the vehicle's car path links from its old (+0x390) / new (+0x394) nodes: +0x3a6 the link between them,
// +0x3a4 the link onwards from the old node (the one passing nearest the vehicle, unless it is a dead
// end), +0x3b5 / +0x3b6 the directions; srand with +0x45e first when set
// 0x42c410
void Func_42c410(CUnk_427520* p0) { Func_42b6c0(p0, p0->field_9b4, 1000.0f, 0); }

// 0x42d290
void Func_42d290(char* v) {
    if (*(unsigned short*)(v + 0x45e))
        srand(*(unsigned short*)(v + 0x45e));
    unsigned cur = *(unsigned*)(v + 0x390);
    char* nodes = gPathNodes_42d[cur & 0xffff];
    short k = 0;
    do {
        unsigned short ni = (unsigned short)(cur >> 16);
        short first = *(short*)(nodes + ni * 0x1c + 0x10);
        short* l = (short*)&gPathLinks_42d[cur & 0xffff][first + k];
        if (l[0] == *(short*)(v + 0x394) && l[1] == *(short*)(v + 0x396))
            break;
        k++;
    } while (k < 0xc);
    *(unsigned short*)(v + 0x3a6) = gPathCarLinks[cur & 0xffff][FirstLink_42d(cur) + k];
    unsigned short ca = (unsigned short)cur, cn = *(unsigned short*)(v + 0x392);
    unsigned short na = *(unsigned short*)(v + 0x394), nn = *(unsigned short*)(v + 0x396);
    v[0x3b6] = ca < na || ca == na && cn < nn ? (char)-1 : 1;
    int best = 0;
    if (NumLinks_42d(cur) != 1) {
        float bestDist = 999999.875f;
        best = -1;
        for (int i = 0; i < NumLinks_42d(*(unsigned*)(v + 0x390)); i++) {
            unsigned c = *(unsigned*)(v + 0x390);
            unsigned o = gPathLinks_42d[c & 0xffff][FirstLink_42d(c) + i];
            if ((short)o == *(short*)(v + 0x394) && (short)(o >> 16) == *(short*)(v + 0x396))
                continue;
            if (!gPathNodes_42d[o & 0xffff])
                continue;
            short* p1 = (short*)(gPathNodes_42d[c & 0xffff] + (c >> 16) * 0x1c + 8);
            short* p2 = (short*)(gPathNodes_42d[o & 0xffff] + (o >> 16) * 0x1c + 8);
            CVector a, b;
            a.x = (float)(p1[0] * 0.125);
            a.y = (float)(p1[1] * 0.125);
            a.z = (float)(p1[2] * 0.125);
            b.x = (float)(p2[0] * 0.125);
            b.y = (float)(p2[1] * 0.125);
            b.z = (float)(p2[2] * 0.125);
            float d = DistToLine(&a, &b, ((CPlaceable*)v)->GetPosition());
            if (d < bestDist) {
                best = i;
                bestDist = d;
            }
        }
        if (best < 0)
            best = 0;
        cur = *(unsigned*)(v + 0x390);
    }
    int li = FirstLink_42d(cur) + best;
    *(unsigned short*)(v + 0x3a4) = gPathCarLinks[cur & 0xffff][li];
    unsigned short* to = (unsigned short*)&gPathLinks_42d[cur & 0xffff][li];
    unsigned short oa = *(unsigned short*)(v + 0x390), on = *(unsigned short*)(v + 0x392);
    v[0x3b5] = oa <= to[0] && (to[0] != oa || on <= to[1]) ? 1 : (char)-1;
}

extern char g_bd6f3d;                             // 0xbd6f3d
extern char g_9e0c00;                             // 0x9e0c00: frames until the initial burst of cars
extern float g_9e0bfc;                            // 0x9e0bfc: a countdown in seconds
extern int gCurrArea_436;                         // 0xbffbe4
extern int gNumRandomCars_9e0bd4;                 // 0x9e0bd4
extern float gTimeStep;                           // 0xc0fd50
extern unsigned gPrevTimeInMs_436, gTimeInMs_436; // 0xc0fd6c, 0xc0fd74
extern char gGeneratorsForced;                    // 0xca8970
char Func_446840();                               // 0x446840
bool IsPlayerInSpecialArea();                     // 0x4449a0
float RandomFloat(float lo, float hi);            // 0x41cc40
void GenerateOneRandomCar_431fb0();               // 0x431fb0
void TrainGeneration();                           // 0x707c20
void PlaneGeneration();                           // 0x702200
void Func_431910_436();                           // 0x431910
struct CPool_42e {
    char* objects;
    signed char* flags;
    int size;
};
extern CPool_42e* gVehiclePool;                   // 0xc018ac
void RemoveDistantCar(char* v);                   // 0x426990
CVector* FindPlayerCentreOfWorld_42e(int player); // 0x560f20
extern unsigned char gCurrentPlayer_42e;          // 0xc100bc
void Func_465b80_42e(char* v, int a, int b);      // 0x465b80
// every vehicle: distant ones removed; those with flag 0x10 of +0x42a within 54.5 m (2D) of the player get
// 0x465b80 (6 or 7 by 0x70c4c0) and lose the flag
// 0x42eb80
void RemoveDistantCars_42eb80() {
    CPool_42e* p = gVehiclePool;
    for (int i = p->size; i;) {
        i--;
        CVehicle* v = ((CVehicle*)(p->objects + i * 0xa18));
        if (p->flags[i] & 0x80 || !(char*)v)
            continue;
        RemoveDistantCar((char*)v);
        if (!(((char*)v)[0x42a] & 0x10))
            continue;
        CVector c = *FindPlayerCentreOfWorld_42e(gCurrentPlayer_42e);
        CVector* q = (*(char**)&v->m_matrix) ? (CVector*)((*(char**)&v->m_matrix) + 0x30) : (CVector*)((char*)v + 4);
        float d = (float)sqrt((q->y - c.y) * (q->y - c.y) + (q->x - c.x) * (q->x - c.x));
        if (d < 54.5) {
            Func_465b80_42e((char*)v, (unsigned char)((char*)v)[0x4ad], ((CVehicle*)(char*)v)->Func_70c4c0() ? 6 : 7);
            ((char*)v)[0x42a] &= 0xef;
        }
    }
}

char* FindPlayerVehicle_42e(int player, bool remote); // 0x560da0
extern unsigned short gScanCode;                      // 0xc100c0
void ClearScanCodes();                                // 0x57c660
extern char gRepeatSectorPeds_c2c5f4[];               // 0xc2c5f4 (+4 of the 16x16 repeat sectors, 0xc each)
void SlowCarDownForPeds(void* list, char* veh, float x1, float y1, float x2, float y2, float* speed,
                        float cruise); // 0x426e70
// the vehicle slows down for peds in the repeat sectors around it (11 m, the player's 44 m); bit 1 of
// +0x3db is kept
// name: gta-reversed CCarCtrl::ScanForPedDanger(CVehicle*) (called from the vehicles' ProcessControl, sets m_scannedForPeds)
// 0x42ecb0
void ScanForPedDanger(char* v) {
    float r = v == FindPlayerVehicle_42e(-1, false) ? 44.0f : 11.0f;
    unsigned char keep = (unsigned char)v[0x3db] >> 1 & 1;
#define FUNC_42ECB0_POS(v) (*(char**)(v + 0x14) ? (CVector*)(*(char**)(v + 0x14) + 0x30) : (CVector*)(v + 4))
    float x1 = FUNC_42ECB0_POS(v)->x - r;
    float x2 = FUNC_42ECB0_POS(v)->x + r;
    float y1 = FUNC_42ECB0_POS(v)->y - r;
    float y2 = FUNC_42ECB0_POS(v)->y + r;
#undef FUNC_42ECB0_POS
    int sx1 = (int)(float)floor((float)(x1 / 50.0 + 60.0));
    sx1 = sx1 <= 0 ? 0 : sx1;
    int sy1 = (int)(float)floor((float)(y1 / 50.0 + 60.0));
    sy1 = sy1 <= 0 ? 0 : sy1;
    int sx2 = (int)(float)floor((float)(x2 / 50.0 + 60.0));
    if (sx2 >= 0x77)
        sx2 = 0x77;
    int sy2 = (int)(float)floor((float)(y2 / 50.0 + 60.0));
    if (sy2 >= 0x77)
        sy2 = 0x77;
    if (gScanCode < 0xffff)
        gScanCode++;
    else {
        ClearScanCodes();
        gScanCode = 1;
    }
    float speed = (float)(unsigned char)v[0x3d0];
    for (int y = sy1; y <= sy2; y++)
        for (int x = sx1; x <= sx2; x++)
            SlowCarDownForPeds(gRepeatSectorPeds_c2c5f4 + ((x & 0xf) + (y & 0xf) * 16) * 0xc, v, x1, y1,
                               x2, y2, &speed, (float)(unsigned char)v[0x3d0]);
    v[0x429] |= 0x20;
    v[0x3db] ^= (keep * 2 ^ v[0x3db]) & 2;
}

static CVector* VehiclePos_42d(CVehicle* v) { return v->m_matrix ? (CVector*)((char*)v->m_matrix + 0x30) : (CVector*)&v->m_placement; }
// Find the nearest directed road link, favoring links aligned with the vehicle's forward axis.
// 0x42dbc0
void FindNearbyDirectedRoadLink_42dbc0(CVehicle* vehicle, unsigned* from, unsigned* to) {
    int column = gPathTileCoords_42d.ColumnFromCoordinate(VehiclePos_42d(vehicle)->x);
    int row = gPathTileCoords_42d.RowFromCoordinate(VehiclePos_42d(vehicle)->y);
    float offsetX = VehiclePos_42d(vehicle)->x - gPathTileCoords_42d.ColumnMin(column);
    float offsetY = VehiclePos_42d(vehicle)->y - gPathTileCoords_42d.RowMin(row);
    int firstColumn = column - (offsetX < 200.0);
    int firstRow = row - (offsetY < 200.0);
    int lastColumn = column + (550.0f < offsetX);
    int lastRow = row + (550.0f < offsetY);
    if (firstColumn < 0)
        firstColumn = 0;
    if (firstRow < 0)
        firstRow = 0;
    if (lastColumn > 7)
        lastColumn = 7;
    if (lastRow > 7)
        lastRow = 7;

    unsigned bestFrom = 0xffff;
    unsigned bestTo = 0xffff;
    float best = 99999.8984375f;
    CVector scaledPosition = {VehiclePos_42d(vehicle)->x, VehiclePos_42d(vehicle)->y, VehiclePos_42d(vehicle)->z * 3.0f};
    for (int x = firstColumn; x <= lastColumn; ++x) {
        for (int y = firstRow; y <= lastRow; ++y) {
            unsigned area = x + y * 8;
            char* nodes = gPathNodes_42d[area];
            if (!nodes)
                continue;
            for (int i = 0; i < gVehiclePathNodeCount_42d[area]; ++i) {
                char* node = nodes + i * 0x1c;
                CVector start = LinkNodePosition_42d(node);
                CVector difference = {start.x - VehiclePos_42d(vehicle)->x, start.y - VehiclePos_42d(vehicle)->y, start.z - VehiclePos_42d(vehicle)->z};
                if (!(sqrtf(difference.MagnitudeSqrInline()) < 150.0f))
                    continue;
                int linkStart = *(short*)(node + 0x10);
                int links = node[0x18] & 0xf;
                CVector scaledStart = {start.x, start.y, start.z * 3.0f};
                for (int j = 0; j < links; ++j) {
                    unsigned other = gPathLinks_42d[area][linkStart + j];
                    char* otherNodes = gPathNodes_42d[other & 0xffff];
                    if (!otherNodes)
                        continue;
                    CVector end = LinkNodePosition_42d(otherNodes + (other >> 16) * 0x1c);
                    CVector scaledEnd = {end.x, end.y, end.z * 3.0f};
                    float distance = DistToLine(&scaledStart, &scaledEnd, &scaledPosition);
                    CVector direction = {end.x - start.x, end.y - start.y, end.z - start.z};
                    direction.Normalise();
                    float facing = DotProduct(direction, vehicle->m_matrix->up);
                    float score = (float)((1.0 - facing) * 5.0 + distance);
                    if (score < best) {
                        best = score;
                        bestFrom = area | (unsigned)i << 16;
                        bestTo = other;
                    }
                }
            }
        }
    }
    *from = bestFrom;
    *to = bestTo;
}

extern char* gPathNodes_42f[];  // 0x9e7294 (ThePaths +0x804): 0x1c-byte nodes per area
extern char* gModelInfos_42f[]; // 0xb12818
// 0x42e090
bool Func_42e090_42f() {
    CPool_42e* pool = gVehiclePool;
    int index = pool->size;
    if (index) {
        const signed char* flags = pool->flags;
        int offset = index * 0xa18;
        do {
            --index;
            offset -= 0xa18;
            if (!(flags[index] & 0x80)) {
                const char* vehicle = pool->objects + offset;
                if (vehicle) {
                    const unsigned char mission = vehicle[0x3ba];
                    if (mission == 0x2d || mission == 0x2e || mission == 0x31 || mission == 0x32)
                        return true;
                }
            }
        } while (index);
    }
    return false;
}
float DotProduct_42f(const CVector* a, const CVector* b); // 0x410150
void FindObjectsInRange_42f(const CVector* pos, float range, bool b2d, short* count, short max, CEntity** out,
                            bool buildings, bool vehicles, bool peds, bool objects, bool dummies); // 0x581ea0
static char* Node_42f(unsigned a) { return gPathNodes_42f[a & 0xffff] + (a >> 16) * 0x1c; }
static CVector* Pos_42f(char* e) {
    return *(char**)(e + 0x14) ? (CVector*)(*(char**)(e + 0x14) + 0x30) : (CVector*)(e + 4);
}
struct CPtrNode_42f {
    char* item;
    CPtrNode_42f* next;
};
extern unsigned short g_93fe04; // 0x93fe04
extern unsigned short g_93fe08; // 0x93fe08
extern unsigned short g_93fe0c; // 0x93fe0c
struct CEntity_42f3 {
    void GetBoundCentre(CVector* out); // 0x543cd0
    CVector* GetPosition();            // 0x404b30
    CVector* GetForward(CVector* out); // 0x41dbf0
};
float DistAlongLine2D(float px, float py, float dx, float dy, float x, float y); // 0x4114d0
void Func_427bc0_42f(char* obj, char* veh, float* speed, float cruise);          // 0x427bc0
void Func_427d40(char* obstacle, char* vehicle, float* left, float* right);
void Func_428310(char* obstacle, char* vehicle, float* left, float* right);
void Func_428560(char* obstacle, char* vehicle, float* left, float* right);
struct CObstacleTransform_42f {
    void UpdateMatrix(CMatrix* matrix); // 0x5600f0
};

static bool HasTrafficScanFlag_42f(char* entity) {
    return *(unsigned short*)(entity + 0x2c) != gScanCode && (entity[0x1c] & 1);
}

static float TrafficObstacleHeight_42f(const CVector* position, char* vehicle) {
    CEntity_42f3* entity = (CEntity_42f3*)vehicle;
    float height = position->z - entity->GetPosition()->z;
    if (height >= 0.0)
        return position->z - entity->GetPosition()->z;
    return -(position->z - entity->GetPosition()->z);
}
static __forceinline double VehicleObstacleHeight_42f(char* entity, char* vehicle) {
    char* matrix = *(char**)(entity + 0x14);
    CEntity_42f3* veh = (CEntity_42f3*)vehicle;
#define POSZ_42f ((matrix ? (CVector*)(matrix + 0x30) : (CVector*)(entity + 4))->z)
    double z = POSZ_42f;
    if (z - veh->GetPosition()->z < 0.0)
        return -((double)POSZ_42f - veh->GetPosition()->z);
    return (double)POSZ_42f - veh->GetPosition()->z;
#undef POSZ_42f
}
// objects of the three barrier models (0x93fe04 / 08 / 0c) in the box, within 10 m in height and 3 m of
// the vehicle's forward slope, slow the vehicle down (0x427bc0)
// 0x42f300
void Func_42f300(CPtrNode_42f** list, char* v, float x1, float y1, float x2, float y2, float* speed, float cruise) {
    // the node pointer lives in the list parameter's slot (the original reuses it as the loop variable)
    for (list = (CPtrNode_42f**)*list; list;) {
        CPtrNode_42f* n = (CPtrNode_42f*)list;
        char* o = n->item;
        list = (CPtrNode_42f**)n->next;
        if (*(unsigned short*)(o + 0x2c) == gScanCode)
            continue;
        *(unsigned short*)(o + 0x2c) = gScanCode;
        int m = *(short*)(o + 0x22);
        if (m != g_93fe04 && m != g_93fe08 && m != g_93fe0c)
            continue;
        CVector c;
        ((CEntity_42f3*)o)->GetBoundCentre(&c);
        if (!(c.x > x1) || !(c.x < x2) || !(c.y > y1) || !(c.y < y2))
            continue;
        if (!((float)fabs(c.z - ((CEntity_42f3*)v)->GetPosition()->z) < 10.0f))
            continue;
        float* m14 = *(float**)(v + 0x14);
        CVector* vp = ((CEntity_42f3*)v)->GetPosition();
        float d = DistAlongLine2D(vp->x, ((CEntity_42f3*)v)->GetPosition()->y, m14[4], m14[5], c.x, c.y);
        CVector f;
        double dz = ((CEntity_42f3*)v)->GetForward(&f)->z * d;
        float z = (float)(((CEntity_42f3*)v)->GetPosition()->z + dz);
        float e = c.z - z;
        if (!(0.0f <= e))
            e = -e;
        if (!(e < 3.0))
            continue;
        Func_427bc0_42f(o, v, speed, cruise);
    }
}

// 0x42f4b0
void ScanSteeringVehicles_42f(CPtrNode_42f** list, char* vehicle, char* ignore,
                              float x1, float y1, float x2, float y2, float* left, float* right) {
    // the node pointer lives in the list parameter's slot (the original reuses it as the loop variable)
    for (list = (CPtrNode_42f**)*list; list;) {
        CPtrNode_42f* n = (CPtrNode_42f*)list;
        char* entity = n->item;
        list = (CPtrNode_42f**)n->next;
        if (!HasTrafficScanFlag_42f(entity) || entity == ignore)
            continue;
        *(unsigned short*)(entity + 0x2c) = gScanCode;
        CVector centre;
        ((CEntity_42f3*)entity)->GetBoundCentre(&centre);
        if (centre.x > x1 && centre.x < x2 && centre.y > y1 && centre.y < y2 && VehicleObstacleHeight_42f(entity, vehicle) < 8.0 && entity != vehicle && (!(vehicle[0x42b] & 8) || !(entity[0x42b] & 8)))
            Func_427d40(entity, vehicle, left, right);
    }
}

// 0x42f610
void ScanSteeringPeds_42f(CPtrNode_42f** list, char* vehicle, char* ignore,
                          float x1, float y1, float x2, float y2, float* left, float* right) {
    for (CPtrNode_42f* node = *list; node;) {
        char* entity = node->item;
        node = node->next;
        if (!HasTrafficScanFlag_42f(entity) || entity == ignore)
            continue;
        *(unsigned short*)(entity + 0x2c) = gScanCode;
        const CVector* position = Pos_42f(entity);
        if (position->x > x1 && position->x < x2 && position->y > y1 && position->y < y2 && TrafficObstacleHeight_42f(position, vehicle) < 4.0 && *(char**)(entity + 0x584) != vehicle && *(char**)(entity + 0xfc) != vehicle)
            Func_428310(entity, vehicle, left, right);
    }
}

// 0x42f780
void ScanSteeringObjects_42f(CPtrNode_42f** list, char* vehicle,
                             float x1, float y1, float x2, float y2, float* left, float* right) {
    for (CPtrNode_42f* node = *list; node;) {
        char* entity = node->item;
        node = node->next;
        if (!HasTrafficScanFlag_42f(entity))
            continue;
        *(unsigned short*)(entity + 0x2c) = gScanCode;
        const CVector* position = Pos_42f(entity);
        if (!(position->x > x1 && position->x < x2 && position->y > y1 && position->y < y2 && TrafficObstacleHeight_42f(position, vehicle) < 8.0))
            continue;
        CMatrix*& matrix = *(CMatrix**)(entity + 0x14);
        if (!matrix) {
            ((CPlaceable*)entity)->AllocateMatrix();
            ((CObstacleTransform_42f*)(entity + 4))->UpdateMatrix(matrix);
        }
        if (0.8999999761581421 < matrix->at.z)
            Func_428560(entity, vehicle, left, right);
    }
}

// a vehicle at cur (coming from prev) may take next: not back to prev, same water flag (0x80; or model
// 0x21b), the node's turn rule (type +0x1a >> 4: 1 / 2 turns on the right side and free of vehicles,
// 5 / 10 / 8 / 9 size limits) and the highway / 0x10 / 0x20 flags; blocked (bool 1) refuses most
// 0x42f900
bool Func_42f900(char* v, unsigned prev, unsigned cur, unsigned next, char blocked, char unused) {
    CVehicle* v_t = (CVehicle*)v;
    char* nb = gPathNodes_42f[next & 0xffff];
    if (!nb || ((unsigned short)prev == (unsigned short)next && prev >> 16 == next >> 16))
        return false;
    char* c = Node_42f(cur);
    char* n = nb + (next >> 16) * 0x1c;
    unsigned char fn = n[0x18], fc = c[0x18];
    if ((signed char)(fc ^ fn) < 0 && v_t->m_modelIndex != 0x21b)
        return false;
    char* mi = gModelInfos_42f[v_t->m_modelIndex];
    switch ((unsigned char)n[0x1a] >> 4) {
        case 1:
        case 2: {
            if (((char*)v_t)[0x4a4] == 2)
                return false;
            char* drv = (*(char**)&v_t->m_driver);
            if (drv && drv[0x484] == 2)
                return false;
            if ((unsigned char)n[0x1a] >> 4 == 1) {
                if (mi[0x4d] == 5)
                    return false;
                if (!blocked) {
                    CVector* vp = Pos_42f((char*)v_t);
                    CVector np = ((CPathNode*)n)->GetPos();
                    CVector d1 = {np.x - vp->x, np.y - vp->y, np.z - vp->z};
                    CVector cp = ((CPathNode*)c)->GetPos();
                    np = ((CPathNode*)n)->GetPos();
                    CVector d2 = {np.x - cp.x, np.y - cp.y, np.z - cp.z};
                    CVector x;
                    if (!(0.0f <= CrossProduct_5b3220(&x, &d2, &d1)->z))
                        return false;
                }
            } else if (!blocked) {
                CVector* vp = Pos_42f((char*)v_t);
                CVector np = ((CPathNode*)n)->GetPos();
                CVector d = {np.x - vp->x, np.y - vp->y, np.z - vp->z};
                CVector r;
                if (!(DotProduct_42f(((CVehicle*)(char*)v_t)->GetRight(&r), &d) >= 0.0f))
                    return false;
            }
            if (((CVehicle*)(char*)v_t)->Func_70c4c0())
                return false;
            if (gModelInfos_42f[v_t->m_modelIndex][0x4d] == 5)
                return false;
            drv = (*(char**)&v_t->m_driver);
            if (drv && *(int*)(drv + 0x598) == 0x14)
                return false;
            if (Func_42e090_42f())
                return false;
            short count;
            CVector np = ((CPathNode*)n)->GetPos();
            FindObjectsInRange_42f(&np, 5.0f, true, &count, 2, 0, false, true, false, false, false);
            return count == 0;
        }
        case 5:
        case 10:
            if (blocked)
                return false;
            if (*(float*)(*(char**)(mi + 0x14) + 0x14) < 2.0f)
                return false;
            break;
        case 8:
        case 9: {
            if (blocked)
                return false;
            char* cm = *(char**)(mi + 0x14);
            if (1.5f < *(float*)(cm + 0x14) || 2.0f < *(float*)(cm + 0xc) || 4.0f < *(float*)(cm + 0x10))
                return false;
            break;
        }
    }
    if (((char*)v_t)[0x4a4] == 2 && ((char*)v_t)[0x3ba] == 1 && (n[0x19] & 4) && !(c[0x19] & 4))
        return false;
    if ((fn & 0x10) && !(fc & 0x10))
        return false;
    if ((fn & 0x20) && !(fc & 0x20))
        return false;
    return blocked == 0;
}

extern char* gCarPathLinks_42f[];                                                                     // 0x9e73b4 (+0x924): 0xe-byte car path links
extern unsigned* gPathLinks_42f[];                                                                    // 0x9e74d4 (+0xa44): link addresses per area
extern unsigned short* gPathCarLinks[];                                                               // 0x9e7834 (+0xda4): car path link index per link
extern unsigned gTimeInMs_42f;                                                                        // 0xc0fd74
void InitRandomOrder(int n);                                                                          // 0x422900
int GetRandomOrderItem(int i);                                                                        // 0x422930
char FindPathDirection(unsigned a, unsigned b, unsigned c, bool* sharp);                              // 0x423410
float PathLengthEstimate_42f(const float* p, const float* q, float ax, float ay, float dx, float dy); // 0x43ef00
static char* CarLink_42f(unsigned short l) { return gCarPathLinks_42f[l >> 10] + (l & 0x3ff) * 0xe; }

// the vehicle's autopilot (+0x390) moves on to a random next node: first one the vehicle may take in the
// lane's turn direction, then any not back and not into a 0x20 area, then any with lanes our way, else
// back; node types 1 / 2 / 10 / 9 set temp actions, then lanes, directions and the time to the node
// 0x42fcf0
void Func_42fcf0(char* v) {
    char oneWay = 0;
    if (*(unsigned short*)(v + 0x45e))
        srand(*(unsigned short*)(v + 0x45e));
    if (!gPathNodes_42f[(unsigned short)*(unsigned*)(v + 0x390)])
        return;
    unsigned nxt = *(unsigned*)(v + 0x394);
    if (!gPathNodes_42f[(unsigned short)nxt])
        return;
    unsigned short nl = *(unsigned short*)(v + 0x3a6);
    if (!gPathNodes_42f[nl >> 10])
        return;
    char* nNode = Node_42f(nxt);
    int numLinks = nNode[0x18] & 0xf;
    unsigned area = nxt & 0xffff;
    char* lk = CarLink_42f(nl);
    unsigned char lanes, other;
    if (*(unsigned short*)(lk + 4) == (unsigned short)nxt && *(unsigned short*)(lk + 6) == (unsigned short)(nxt >> 16)) {
        lanes = lk[0xb];
        other = lk[0xb] & 0x38;
    } else {
        lanes = (unsigned char)lk[0xb] >> 3;
        other = lk[0xb] & 7;
    }
    if (!other)
        oneWay = 1;
    unsigned char mask = 0;
    if (v[0x3b8] == 0)
        mask = 4;
    if (v[0x3b8] == (lanes & 7) - 1)
        mask |= 2;
    if ((lanes & 7) < 3 || mask == 0)
        mask |= 1;
    unsigned cur = *(unsigned*)(v + 0x390);
    *(unsigned*)(v + 0x398) = cur;
    *(unsigned*)(v + 0x390) = *(unsigned*)(v + 0x394);
    switch (*(short*)(v + 0x22)) {
        case 0x193:
        case 0x196:
        case 0x1af:
        case 0x1b5:
        case 0x1bb:
        case 0x1c7:
        case 0x202:
        case 0x203:
        case 0x20c:
            mask = 1;
            break;
    }
    InitRandomOrder(numLinks);
    unsigned short newLink;
    int i;
    for (i = 0; i < numLinks; i++) {
        int li = *(short*)(nNode + 0x10) + GetRandomOrderItem(i);
        unsigned cand = gPathLinks_42f[area][li];
        *(unsigned*)(v + 0x394) = cand;
        if (!gPathNodes_42f[cand & 0xffff])
            continue;
        bool sharp;
        char dir = FindPathDirection(cur, *(unsigned*)(v + 0x390), cand, &sharp);
        newLink = gPathCarLinks[area][li];
        char b1 = 0, b2 = 0;
        if (!gPathNodes_42f[newLink >> 10] || ((v[0x36] & 0xf8) == 0x10 && sharp))
            continue;
        char* l = CarLink_42f(newLink);
        unsigned char there;
        if (*(unsigned short*)(l + 4) == (unsigned short)nxt && *(unsigned short*)(l + 6) == (unsigned short)(nxt >> 16)) {
            if (!(l[0xb] & 0x38))
                b1 = 1;
            there = l[0xb] & 7;
        } else {
            if (!(l[0xb] & 7))
                b1 = 1;
            there = l[0xb] & 0x38;
        }
        if (!there)
            b2 = 1;
        if (Func_42f900(v, cur, nxt, cand, b1, b2) && (dir & mask) && (!oneWay || !b2))
            goto found;
    }
    for (int pass = 0; pass < 2; pass++)
        for (i = 0; i < numLinks; i++) {
            int li = *(short*)(nNode + 0x10) + GetRandomOrderItem(i);
            unsigned cand = gPathLinks_42f[area][li];
            *(unsigned*)(v + 0x394) = cand;
            if (!gPathNodes_42f[cand & 0xffff])
                continue;
            newLink = gPathCarLinks[area][li];
            if (!gPathNodes_42f[newLink >> 10])
                continue;
            char* l = CarLink_42f(newLink);
            unsigned char there;
            if (*(unsigned short*)(l + 4) == (unsigned short)nxt && *(unsigned short*)(l + 6) == (unsigned short)(nxt >> 16))
                there = l[0xb] & 0x38;
            else
                there = l[0xb] & 7;
            if (cand == cur)
                continue;
            if (pass == 0) {
                if (there && (!(Node_42f(cand)[0x18] & 0x20) || (Node_42f(cur)[0x18] & 0x20)))
                    goto found;
            } else if (there)
                goto found;
        }
    *(unsigned*)(v + 0x394) = cur;
    newLink = *(unsigned short*)(v + 0x3a6);
found:
    if (*(unsigned*)(v + 0x394) == cur && (v[0x36] & 0xf8) != 0x18) {
        v[0x36] = (v[0x36] & 7) | 0x18;
        v[0x3bb] = 0;
        *(unsigned*)(v + 0x3ac) = gTimeInMs_42f + 2000;
        *(unsigned*)(v + 0x3b0) = gTimeInMs_42f;
        v[0xb8] = 0;
    }
    unsigned char type = (unsigned char)Node_42f(*(unsigned*)(v + 0x394))[0x1a] >> 4;
    if (type == 1 || type == 2) {
        v[0x36] = (v[0x36] & 7) | 0x18;
        v[0x3bb] = 0;
        *(unsigned*)(v + 0x3ac) = gTimeInMs_42f + 2000;
        *(unsigned short*)(v + 0x3b9) = type == 1 ? 0x2e00 : 0x2d00;
        v[0xb8] = 0;
        *(unsigned*)(v + 0x3b0) = gTimeInMs_42f;
    } else if (type == 10) {
        v[0x3bb] = 1;
        *(unsigned*)(v + 0x3bc) = gTimeInMs_42f + 10000;
        if ((v[0x36] & 0xf8) == 0x10)
            ((CAutoPilot*)(v + 0x390))->ModifySpeed(0.0f);
    }
    if ((Node_42f(*(unsigned*)(v + 0x390))[0x1a] & 0xf0) == 0x90 && v[0x4a4] != 2) {
        v[0x3bb] = 1;
        *(unsigned*)(v + 0x3bc) = gTimeInMs_42f + 4500;
        if ((v[0x36] & 0xf8) == 0x10)
            ((CAutoPilot*)(v + 0x390))->ModifySpeed(0.0f);
    }
    *(int*)(v + 0x39c) += *(int*)(v + 0x3a0);
    char oldDir = v[0x3b5];
    *(unsigned short*)(v + 0x3a8) = *(unsigned short*)(v + 0x3a4);
    *(unsigned short*)(v + 0x3a4) = *(unsigned short*)(v + 0x3a6);
    v[0x3b5] = v[0x3b6];
    v[0x3b7] = v[0x3b8];
    v[0x3b4] = oldDir;
    *(unsigned short*)(v + 0x3a6) = newLink;
    unsigned nn = *(unsigned*)(v + 0x394);
    int numLanes;
    if ((unsigned short)nxt < (unsigned short)nn || ((unsigned short)nxt == (unsigned short)nn && (unsigned short)(nxt >> 16) < (unsigned short)(nn >> 16))) {
        v[0x3b6] = -1;
        numLanes = gPathNodes_42f[newLink >> 10] ? (unsigned char)CarLink_42f(newLink)[0xb] >> 3 & 7 : 1;
    } else {
        v[0x3b6] = 1;
        numLanes = gPathNodes_42f[newLink >> 10] ? CarLink_42f(newLink)[0xb] & 7 : 1;
    }
    char* la = CarLink_42f(*(unsigned short*)(v + 0x3a4));
    char* lb = CarLink_42f(newLink);
    float k = (float)0.009999999776482582;
    float dxA = la[8] * k * v[0x3b5], dyA = la[9] * k * v[0x3b5];
    float dxB = lb[8] * k * v[0x3b6], dyB = v[0x3b6] * lb[9] * k;
    char* pc = Node_42f(*(unsigned*)(v + 0x390));
    char* pn = Node_42f(*(unsigned*)(v + 0x394));
    float ex = *(short*)(pn + 8) * 0.125f - *(short*)(pc + 8) * 0.125f;
    float ey = *(short*)(pn + 10) * 0.125f - *(short*)(pc + 10) * 0.125f;
    if (256.0f < ex * ex + ey * ey && --v[0x3e0] == 0) {
        v[0x3e0] = (rand() & 3) + 4;
        if (rand() < 0x3fff)
            v[0x3b8]++;
        else
            v[0x3b8]--;
    }
    int lane = v[0x3b8];
    if (numLanes - 1 <= lane)
        lane = numLanes - 1;
    v[0x3b8] = (char)lane < 1 ? 0 : (char)lane;
    if (v[0x3db] & 8)
        v[0x3b8] = 0;
    else if (v[0x3db] & 0x10)
        v[0x3b8] = numLanes - 1 < 0 ? 0 : (char)(numLanes - 1);
    if ((v[0x36] & 0xf8) != 0x10)
        return;
    float offA = (float)((v[0x3b7] + ((CCarPathLink*)la)->OneWayLaneOffset()) * 5.400000095367432);
    float offB = (float)((v[0x3b8] + ((CCarPathLink*)lb)->OneWayLaneOffset()) * 5.400000095367432);
    float p2[3] = {offB * dyB + *(short*)lb * 0.125f, *(short*)(lb + 2) * 0.125f - dxB * offB, 0.0f};
    float p1[3] = {offA * dyA + *(short*)la * 0.125f, *(short*)(la + 2) * 0.125f - dxA * offA, 0.0f};
    float len = PathLengthEstimate_42f(p1, p2, v[0x3b5] * la[8] * k, la[9] * k * v[0x3b5], lb[8] * k * v[0x3b6],
                                       lb[9] * k * v[0x3b6]);
    int t = (int)(1000.0 / *(float*)(v + 0x3c8) * len);
    *(int*)(v + 0x3a0) = t <= 10 ? 10 : t;
}

bool ProcessLineSphere(const float* line, const float* sphere, char* cp, float* minT); // 0x411500
bool ProcessVerticalLineStoredTri(const float* pos, float z, char* cp, void* tri);     // 0x4165f0
bool ProcessVerticalLine_430(CVector* pos, float zMin, char* cp, char** hit, bool b, bool v, bool p, bool o,
                             bool d, bool a9, void* tri); // 0x5807f0
// the ground height under (x, y) from z: the vehicle's stored triangle, else a vertical line from 1.5 above
// to 2 below, else from +margin to -margin; a hit records the ground entity (+0x48c, flags 0x40000000 /
// 0x80000000 of +0x1c) and resets +0x3e1; no hit keeps the previous height
static float GroundHeight_430(char* v, float x, float y, float z, float margin, void* tri, float prev) {
    char cp[0x2c];
    CVector p = {x, y, z + margin};
    if (ProcessVerticalLineStoredTri(&p.x, z - margin, cp, tri))
        return *(float*)(cp + 8);
    char* ent;
    p.z = (float)(z + 1.5);
    if (!ProcessVerticalLine_430(&p, (float)(z - 2.0), cp, &ent, true, false, false, false, false, false, tri)) {
        p.z = z + margin;
        if (!ProcessVerticalLine_430(&p, z - margin, cp, &ent, true, false, false, false, false, false, tri))
            return prev;
    }
    *(char**)(v + 0x48c) = ent;
    *(unsigned*)(v + 0x1c) ^= (*(unsigned*)(v + 0x1c) ^ *(unsigned*)(ent + 0x1c)) & 0x40000000;
    v[0x3e1] = 0;
    *(unsigned*)(v + 0x1c) = ((*(unsigned*)(ent + 0x1c) ^ *(unsigned*)(v + 0x1c)) & 0x7fffffff) ^ *(unsigned*)(ent + 0x1c);
    return *(float*)(cp + 8);
}

// drags a vehicle on rails to target (x, y): its rear point slides on to the circle of the vehicle's
// length (0.95 of its bounding box) around the target, both ends on the ground, the matrix rebuilt from
// them, the position above the road, the turn speed from the heading change (clamped to +-0.5)
// 0x430be0
void Func_430be0(char* v, CVector* target) {
    CVehicle* v_t = (CVehicle*)v;
    char* cm = *(char**)(gModelInfos_42f[v_t->m_modelIndex] + 0x14);
    float len = (float)((*(float*)(cm + 0x10) - *(float*)(cm + 4)) * 0.949999988079071);
    float margin = ((char*)v_t)[0x3e1] > 0x10 ? 100.0f : 3.0f;
    float* m = (*(float**)&v_t->m_matrix);
    CVector oldFwd = {m[4], m[5], m[6]};
    CVector fwd = {m[4], m[5], m[6]};
    CVector* pos = Pos_42f((char*)v_t);
    float rx = pos->x - len * fwd.x * 0.5;
    float ry = Pos_42f((char*)v_t)->y - fwd.y * len * 0.5;
    float tx = target->x, ty = target->y;
    float line[8] = {rx, ry, 0.0f, 0.0f, (float)(fwd.x * 1.5 + rx), (float)(ry + fwd.y * 1.5), (float)(0.0 * 1.5 + 0.0), 0.0f};
    float sphere[4] = {tx, ty, 0.0f, len};
    float minT = 1.0f;
    char cp[0x2c];
    float bx, by;
    if (ProcessLineSphere(line, sphere, cp, &minT)) {
        bx = *(float*)cp;
        by = *(float*)(cp + 4);
    } else {
        float d = (float)sqrt((ty - ry) * (ty - ry) + (tx - rx) * (tx - rx));
        float k = len / d;
        bx = tx + (rx - tx) * k;
        by = ty + (ry - ty) * k;
    }
    double dz = fwd.z * len * 0.5;
    ((char*)v_t)[0x3e1]++;
    float zf = GroundHeight_430((char*)v_t, tx, ty, (float)(dz + Pos_42f((char*)v_t)->z), margin, (char*)v_t + 0x51c, (*(float*)&v_t->pad_4e4[0]));
    (*(float*)&v_t->pad_4e4[0]) = zf;
    float zr = GroundHeight_430((char*)v_t, bx, by, (float)(Pos_42f((char*)v_t)->z - dz), margin, (char*)v_t + 0x548, (*(float*)&v_t->pad_4e4[4]));
    (*(float*)&v_t->pad_4e4[4]) = zr;
    float a = (float)atan((zf - zr) / len);
    float c = (float)cos(a);
    m = (*(float**)&v_t->m_matrix);
    m[0] = (ty - by) / len;
    m[1] = -((tx - bx) / len);
    m[2] = 0.0f;
    m[4] = -c * m[1];
    m[5] = c * m[0];
    m[6] = (float)sin(a);
    CVector up;
    CrossProduct_5b3220(&up, (CVector*)m, (CVector*)(m + 4));
    m[8] = up.x;
    m[9] = up.y;
    m[10] = up.z;
    CVector p;
    p.x = (tx + bx) * 0.5f;
    p.y = (ty + by) * 0.5f;
    float mz = (zr + zf) * 0.5f;
    p.z = ((float(__thiscall*)(char*))(*(void***)(char*)v_t)[0xd4 / 4])((char*)v_t) + mz;
    ((CVehicle*)(char*)v_t)->Func_70ab20();
    if ((*(float**)&v_t->m_matrix))
        *(CVector*)((*(char**)&v_t->m_matrix) + 0x30) = p;
    else
        (*(CVector*)&v_t->m_placement.x) = p;
    CVector t;
    CrossProduct_5b3220(&t, (CVector*)((*(char**)&v_t->m_matrix) + 0x10), &oldFwd);
    float turn = (float)(t.z * -10.0);
    if (!(turn < 0.5f))
        turn = 0.5f;
    else if (!(-0.5f < turn))
        turn = -0.5f;
    v_t->m_steerAngle = turn;
}

struct CNodeAddress_431d {
    CNodeAddress_431d() {}
    unsigned short area, node;
};
struct CPathFind_431d {
    CNodeAddress_431d FindNodeClosestToCoorsFavourDirection(CVector pos, int type, float dirX, float dirY); // 0x4537e0
};
extern CPathFind_431d gPaths_431d; // 0x9e6a90
// (name from behaviour) puts the vehicle on the road network: the car node nearest it along its heading
// (+0x14 matrix up), then of that node's links the one nearest it; old / new node +0x390 / +0x394
// (swapped when the vehicle faces the other way), then 0x42d290
// 0x4314d0
void JoinCarWithRoadSystem_4314d0(char* v) {
    unsigned best = 0xffff;
    *(unsigned short*)(v + 0x398) = 0xffff;
    *(unsigned short*)(v + 0x3a4) = 0xffff;
    *(unsigned short*)(v + 0x394) = (unsigned short)best;
    *(unsigned short*)(v + 0x418) = 0;
    *(unsigned short*)(v + 0x390) = 0xffff;
    *(int*)(v + 0x3a6) = -1;
    char* m = *(char**)(v + 0x14);
    CNodeAddress_431d r = gPaths_431d.FindNodeClosestToCoorsFavourDirection(m ? *(CVector*)(m + 0x30) : *(CVector*)(v + 4), 0, *(float*)(m + 0x10), *(float*)(m + 0x14));
    unsigned near = *(unsigned*)&r;
    if ((short)near == -1 || !gPathNodes_42d[near & 0xffff])
        return;
    char* nn = gPathNodes_42d[near & 0xffff] + (near >> 16) * 0x1c;
    int links = nn[0x18] & 0xf;
    float bestDist = 999999.875f;
    best = 0xffff;
    for (int i = 0; i < links; i++) {
        unsigned o = gPathLinks_42d[near & 0xffff][*(short*)(nn + 0x10) + i];
        char* on = gPathNodes_42d[o & 0xffff];
        if (!on)
            continue;
        short* q = (short*)(on + (o >> 16) * 0x1c + 8);
        float dx = (float)(q[0] * 0.125) - (float)(*(short*)(nn + 8) * 0.125);
        float dy = (float)(q[1] * 0.125) - (float)(*(short*)(nn + 0xa) * 0.125);
        float d = (float)sqrt(dx * dx + dy * dy);
        if (d < bestDist) {
            bestDist = d;
            best = o;
        }
    }
    if ((unsigned short)best == 0xffff)
        return;
    float fx = *(float*)(m + 0x10), fy = *(float*)(m + 0x14);
    if (fx == 0.0f && fy == 0.0f)
        fx = 1.0f;
    short* q = (short*)(gPathNodes_42d[best & 0xffff] + (best >> 16) * 0x1c + 8);
    float bx = (float)(q[0] * 0.125), by = (float)(q[1] * 0.125);
    unsigned oldN = best, newN = near;
    if (((float)(*(short*)(nn + 0xa) * 0.125) - by) * fy + fx * ((float)(*(short*)(nn + 8) * 0.125) - bx) < 0.0) {
        oldN = near;
        newN = best;
    }
    *(unsigned*)(v + 0x390) = oldN;
    *(unsigned short*)(v + 0x398) = 0xffff;
    *(unsigned*)(v + 0x394) = newN;
    Func_42d290(v);
    *(unsigned short*)(v + 0x3b7) = 0;
}

// the per-frame car generation: (outside, not blocked by 0x446840) two cars a frame below 45 random cars,
// 100 at once when the start countdown (0x9e0c00) runs out; then 0x707c20, 0x702200 and every 4096 ms
struct CPathRoute_4317 {
    void DoPathSearch(int type, CVector a, unsigned aNode, CVector b, unsigned* outNodes,
                      short* outCount, int maxNodes, float* outDist, float maxDist, unsigned* bNode,
                      float maxSteps, char checkLanes, unsigned forbidden, char anyDir, char water); // 0x455230
    void TrimRouteStart(CVector position, unsigned* route, short* count);                            // 0x451fb0
};
extern CPathRoute_4317 gPathRoute_4317; // 0x9e6a90
extern unsigned gForbiddenNode;         // 0x914840
struct CAutoPilotRoute_4317 {
    void AdvanceRoute(); // 0x41c7a0
};

// 0x4317b0
char Func_4317b0_41e(char* v, CVector* destination, int, int water) {
    CEntity* vehicle = (CEntity*)v;
    *(CVector*)(v + 0x3ec) = *destination;
    short* count = (short*)(v + 0x418);
    unsigned* route = (unsigned*)(v + 0x3f8);
    gPathRoute_4317.DoPathSearch(0, *(CVector*)(*(char**)(v + 0x14) ? *(char**)(v + 0x14) + 0x30 : v + 4),
                                 gForbiddenNode, *destination,
                                 route, count, 8, 0, 999999.875f, 0, 999999.875f,
                                 (v[0x3db] >> 6) & 1, gForbiddenNode,
                                 vehicle->m_modelIndex == 0x21b, (char)water);
    gPathRoute_4317.TrimRouteStart(*vehicle->GetPosition(), route, count);
    if (*count <= 1) {
        JoinCarWithRoadSystem_4314d0(v);
        *count = 0;
        return 1;
    }
    CAutoPilotRoute_4317* pilot = (CAutoPilotRoute_4317*)(v + 0x390);
    *(unsigned short*)(v + 0x398) = 0xffff;
    *(unsigned*)(v + 0x390) = route[0];
    pilot->AdvanceRoute();
    *(unsigned*)(v + 0x394) = route[0];
    pilot->AdvanceRoute();
    Func_42d290(v);
    *(unsigned short*)(v + 0x3b7) = 0;
    return 0;
}

// --- 0x431fb0 and what it calls (declarations by address; conventions from the call sites)
struct CNodeAddr_431 {
    unsigned short area, node;
};
struct CShortPair_431 {
    int IsEqual(const void* o);      // 0x421a90
    int IsLess(const void* o);       // 0x421af0
    CVector* ToVector(CVector* out); // 0x421bd0
};
extern char* gPathNodes_9e7294[];        // 0x9e7294 (ThePaths +0x804): 0x1c-byte nodes per area
extern unsigned* gPathLinks_9e74d4[];    // 0x9e74d4 (+0xa44): link addresses per area
extern unsigned short* gPathCarLinks[];  // 0x9e7834 (+0xda4): car path link index per link
extern char* gCarPathLinks_9e73b4[];     // 0x9e73b4 (+0x924): 0xe-byte car path links (x, y +0, node +4, dir +8/+9, width +0xa, lanes +0xb)
extern unsigned char gCurrentPlayer_431; // 0xc100bc
extern float g_9141a4;                   // 0x9141a4
extern int g_9141a8;                     // 0x9141a8
extern int gCarCounts_431[5];            // 0x9e0bd4, 0x9e0bd8, 0x9e0bdc, 0x9e0be0, 0x9e0be4 (summed below as 5 values)
extern int g_9e0be8, g_9e0bec;           // 0x9e0be8, 0x9e0bec
extern float g_c98fa0[4];                // 0xc98fa0..0xc98fac
extern unsigned gTimeInMs_431;           // 0xc0fd74
extern unsigned gPreviousTimeMs_431b;    // 0xc0fd6c
void gta_missing_at(unsigned addr, const char* what);
CVector* FindPlayerCoors_560ce0(CVector* out, int player);     // 0x560ce0
extern char gFlag_9141ac;                                      // 0x9141ac
extern int g_c3099c;                                           // 0xc3099c
extern unsigned g_9e0bf0;                                      // 0x9e0bf0
extern unsigned g_9e0bf4;                                      // 0x9e0bf4
char Func_446950();                                            // 0x446950
char* FindPlayerPed(int player);                               // 0x560ee0
bool StreamCopModels_40a780(char load);                        // 0x40a780
bool StreamCopModels2_40ac30(char load);                       // 0x40ac30
int Func_407fd0();                                             // 0x407fd0
int Func_408070();                                             // 0x408070
void* Draft_42d630(int modelIndex, float x, float y, float z); // 0x42d630

// 0x431910
void Func_431910() {
    if (!gFlag_9141ac || Func_446950())
        return;

    CPed* playerPed = (CPed*)(FindPlayerPed(-1));
    int* wantedPtr = (*(int**)&playerPed->m_playerData);
    int wanted = wantedPtr ? *wantedPtr : 0;
    if (*(int*)(wanted + 0x2c) > 3 || gCurrArea_436 != 0 || g_c3099c == 0)
        return;
    if (g_9e0bec + g_9e0be8 + gCarCounts_431[3] + gCarCounts_431[2] + gCarCounts_431[1] + gCarCounts_431[0] > g_9141a8)
        return;

    if (g_9e0be8 == 0) {
        if (Func_515ab0()->Func_515a70() < 2) {
            StreamCopModels_40a780(0);
        } else {
            CVector playerPos;
            CVector* pos = FindPlayerCoors_560ce0(&playerPos, -1);
            CUnk_515960* entry = Func_515ab0()->Func_515c20(pos, false);
            if (entry) {
                if (StreamCopModels_40a780(1) && g_9e0bf0 + 30000 < gTimeInMs_431) {
                    CPlaceable* ped = (CPlaceable*)entry->field_0;
                    CVector* pedPos = ped->GetPosition();
                    if (Draft_42d630(Func_407fd0(), pedPos->x, pedPos->y, pedPos->z))
                        g_9e0bf0 = gTimeInMs_431;
                }
            }
        }
    }

    if (g_9e0bec == 0) {
        if ((unsigned short)g_bff250.CountActiveUnmarkedFires() < 3) {
            StreamCopModels2_40ac30(0);
        } else {
            CVector playerPos;
            CVector* pos = FindPlayerCoors_560ce0(&playerPos, -1);
            CUnk_549a70* fire = g_bff250.Func_548eb0(pos, true, true);
            if (fire) {
                if (StreamCopModels2_40ac30(1) && g_9e0bf4 + 35000 < gTimeInMs_431) {
                    if (Draft_42d630(Func_408070(), fire->pos.x, fire->pos.y, fire->pos.z))
                        g_9e0bf4 = gTimeInMs_431;
                }
            }
        }
    }
}

// 0x431b80
void Func_431b80(CVehicle* vehicle) {
    char* v = (char*)vehicle;
    unsigned seed = (*(unsigned short*)&vehicle->m_randomSeed);
    if ((seed + gTimeInMs_431) / 2000 == (seed + gPreviousTimeMs_431b) / 2000)
        return;
    unsigned char mission = v[0x3ba];
    switch (mission) {
        case 2:
        case 4:
        case 8:
        case 0xf:
        case 0x11:
        case 0x2b:
        case 0x34:
        case 0x36:
        case 0x3d:
            break;
        default:
            v[0x3c5] = 0;
            return;
    }

    unsigned from, to;
    FindNearbyDirectedRoadLink_42dbc0(vehicle, &from, &to);
    if ((unsigned short)from == 0xffff)
        return;
    unsigned& current = (*(unsigned int*)&vehicle->m_autoPilot.m_currentAddress);
    unsigned& next = (*(unsigned int*)&vehicle->m_autoPilot.m_startingRouteNode);
    unsigned previous = (*(unsigned int*)&vehicle->m_autoPilot.m_endingRouteNode);
    // sic-free: the original's chain of IsEqual tests reduces to these three (its 0x421a90 calls)
    if (from == current || to == current || to == previous) {
        v[0x3c5] = 0;
        return;
    }
    unsigned char& misses = vehicle->m_autoPilot.m_ucCarMissionModeCounter;
    if (++misses < 5)
        return;

    CVector destination;
    if (mission == 2 || mission == 4 || mission == 0x2b) {
        CVector playerPosition;
        destination = *FindPlayerCoors_560ce0(&playerPosition, -1);
    } else if (mission == 8) {
        destination = vehicle->m_autoPilot.m_vecDestinationCoors;
    } else {
        destination = *Pos_42f((*(char**)&vehicle->m_autoPilot.m_TargetEntity));
    }
    short count;
    float distance;
    gPathRoute_4317.DoPathSearch(0, *vehicle->GetPosition(), to, destination, 0, &count, 0, &distance,
                                 999999.875f, 0, 999999.875f, (v[0x3db] >> 6) & 1, current,
                                 vehicle->m_modelIndex == 0x21b, 0);
    // A probe without a node buffer leaves count zero in the original, sic.
    if (count > 1 && distance < 90000.0f) {
        current = from;
        next = to;
        Func_42d290(v);
        unsigned* route = (unsigned*)(v + 0x3f8);
        short* routeCount = (short*)(v + 0x418);
        gPathRoute_4317.DoPathSearch(0, *vehicle->GetPosition(), to, destination, route, routeCount, 8, 0,
                                     999999.875f, 0, 999999.875f, (v[0x3db] >> 6) & 1, current,
                                     vehicle->m_modelIndex == 0x21b, 0);
        ((CAutoPilotRoute_4317*)(v + 0x390))->AdvanceRoute();
    }
    v[0x3c5] = 0;
}
extern unsigned gLastCopCar_9e0bf8;                   // 0x9e0bf8
extern int gCurrArea_431;                             // 0xbffbe4
extern char g_bffc15_431, g_bffc14;                   // 0xbffc15, 0xbffc14
extern float g_bfcdd4;                                // 0xbfcdd4
extern float gCamFrontX, gCamFrontY_bfc528;           // 0xbfc524, 0xbfc528
extern float g_bfc53c;                                // 0xbfc53c
extern unsigned gFrameCounter_431;                    // 0xc0fd40
extern char gStreamingLoaded[][0x14];                 // 0x95c8b0
extern int g_c98fd4, g_c98fdc;                        // 0xc98fd4, 0xc98fdc
extern char g_9e0c77_431, g_9e0c9e, g_9e0c02;         // 0x9e0c77, 0x9e0c9e, 0x9e0c02
extern unsigned short gModel;                         // 0x93fff8
extern CPlaceable gCamera_431;                        // 0xbfc448
extern char* gModelInfos_431[20000];                  // 0xb12818
CVector* FindPlayerCentreOfWorld_431(int player);     // 0x560f20
CVector* FindPlayerSpeed(int player);                 // 0x560d60
char Func_7608a0();                                   // 0x7608a0
float Func_62f560();                                  // 0x62f560
char* FindPlayerWanted(int player);                   // 0x560f00
char* FindPlayerPed(int player);                      // 0x560ee0
char* FindPlayerVehicle_431(int player, bool remote); // 0x560da0
char Func_446950();                                   // 0x446950
int ChoosePoliceCarModel(int noFifth);                // 0x422b70
int ChooseModel(int* type);                           // 0x4266d0
bool IsPlayerInSpecialArea();                         // 0x4449a0
char FindSpawnPoint_425a60(CVector pos, float dx, float dy, float angle, int flag, float dist, float range,
                           CVector* out, CNodeAddr_431* a, CNodeAddr_431* b, float* t, bool c, int d); // 0x425a60
void RequestModel(int id, int flags);                                                                  // 0x408b00
extern CIdList gSpecialCars;                                                                           // 0xc9bcf0
void FindObjectsInRange_431(const CVector* pos, float range, bool b2d, short* count, short max, CEntity** out,
                            bool buildings, bool vehicles, bool peds, bool objects, bool dummies); // 0x581ea0
char* GetZoneInfo(const CVector* pos, int a);                                                      // 0x585e90
char* CreateCar_422640(int model, int a);                                                          // 0x422640
float RandomFloat(float lo, float hi);                                                             // 0x41cc40
unsigned char Func_41d940(char* veh);                                                              // 0x41d940
unsigned char Func_41d8f0_431();                                                                   // 0x41d8f0
unsigned char Func_41d880();                                                                       // 0x41d880
unsigned char Func_41d900();                                                                       // 0x41d900
int RandomRange(int lo, int hi);                                                                   // 0x407320
float GetFactor(char v);                                                                           // 0x425920
float Func_43ef00_431(const CVector* a, const CVector* b, float c, float d, float e, float f);     // 0x43ef00
void Func_43f0b0_431(const CVector* a, const CVector* b, const CVector* c, const CVector* d, float t, int time,
                     CVector* pos, CVector* speed);                          // 0x43f0b0
char GetWaterLevel(float x, float y, float z, float* waterZ, bool a, int b); // 0x725b30
char ProcessVerticalLine_431(const CVector* pos, float z, char* cp, CEntity** ent, bool b1, bool b2, bool b3,
                             bool b4, bool b5, bool b6, int b7);         // 0x5807f0
char Func_4cfad0_431(int model);                                         // 0x4cfad0
CVector* DivideVector(CVector* out, const CVector* v, float f);          // 0x4102e0
void SetClumpPluginInt(void* rw, int a);                                 // 0x767200
void WorldAdd_431(void* e);                                              // 0x57c410
char Func_42e0f0_431(char* veh, int type, unsigned nodeA);               // 0x42e0f0
char Func_42e580_431(char* veh, int type);                               // 0x42e580
void SetUpCarOccupants(char* veh, int type, int a, int b, int c, int d); // 0x422980
void Func_41cf20(char* veh, bool a);                                     // 0x41cf20
void MaybeSetModelDeletable(int id);                                     // 0x40ca50
struct CVehicleV_431 {
    virtual void DeletingDtor(int flags);
};
// the vehicle's virtual at vtable +0xd4 (a height above its base)
static float VehHeight_431(char* v) { return ((float(__thiscall*)(char*))(*(void***)v)[0xd4 / 4])(v); }
static char* NodeOf_431(const CNodeAddr_431& a) { return gPathNodes_9e7294[a.area] + a.node * 0x1c; }
static char* CarLink_431(unsigned short l) { return gCarPathLinks_9e73b4[l >> 10] + (l & 0x3ff) * 0xe; }
static void Delete_431(char* v) { ((CVehicleV_431*)v)->DeletingDtor(1); }
static CVector* PosOf_431(CPlaceable* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }

// one random car: under the density / budget limits a model (cop car with a wanted level) is chosen and a
// spawn point on a car path found ahead of the player (0x425a60); the car is placed on the link between
// the two nodes, oriented along it, given cruise speed, lane, colours and its route, and kept only if it
// is out of sight (or far enough), on the ground and coming towards the player
// 0x431fb0
void GenerateOneRandomCar_431fb0() {
    CNodeAddr_431 nodeA, nodeB;
    *(unsigned short*)&nodeA = 0xffff;
    *(unsigned short*)&nodeB = 0xffff;
    char lookingDown = 0, startMoving = 0, gangZone = 0;
    CVector pc = *FindPlayerCentreOfWorld_431(gCurrentPlayer_431);
    CVector ps = *FindPlayerSpeed(-1);
    float density = g_9141a4;
    int total = g_9e0bec + g_9e0be8 + gCarCounts_431[2] + gCarCounts_431[1] + gCarCounts_431[0];
    if (Func_7608a0())
        density = (float)(density * 0.6000000238418579);
    float ftotal = (float)total;
    if (Func_62f560() * (g_9141a8 * density) <= ftotal)
        return;
    if ((g_c98fa0[2] + g_c98fa0[3] + g_c98fa0[1] + g_c98fa0[0]) * (Func_62f560() * density) <= ftotal)
        return;
    int model, type;
    char* w = FindPlayerWanted(-1);
    if (*(int*)(w + 0x2c) > 1 && gCarCounts_431[1] < (unsigned char)FindPlayerWanted(-1)[0x1a] && (unsigned char)FindPlayerWanted(-1)[0x18] < (unsigned char)FindPlayerWanted(-1)[0x19] && !gCurrArea_431 && !Func_446950() && (*(int*)(FindPlayerWanted(-1) + 0x2c) > 3 || (*(int*)(FindPlayerWanted(-1) + 0x2c) > 2 && gTimeInMs_431 > gLastCopCar_9e0bf8 + 5000) || gTimeInMs_431 > gLastCopCar_9e0bf8 + 8000)) {
        model = ChoosePoliceCarModel(0);
        type = 0xd;
    } else {
        model = ChooseModel(&type);
        if (model == -1)
            return;
        if ((type == 0xd || type == 0x18) && *(int*)(FindPlayerWanted(-1) + 0x2c) >= 1)
            return;
    }
    if (IsPlayerInSpecialArea() && !g_bffc15_431 && (char)(rand() & 0x7f) < 0x37) {
        model = ChoosePoliceCarModel(0);
        type = 0xd;
    }
    // spawn direction (dx, dy), the cone (angle) and whether behind counts (flag)
    float dx, dy, angle;
    int flag = 0;
    if (g_bfcdd4 < -0.9) {
        lookingDown = 1;
        dx = dy = 0.707f;
        angle = -1.0f;
        flag = 1;
    } else {
        char* v = FindPlayerVehicle_431(-1, false);
        float sx = 0.0f, sy = 0.0f, len = 0.0f;
        if (v) {
            sx = *(float*)(v + 0x44);
            sy = *(float*)(v + 0x48);
            len = sqrt(sy * sy + sx * sx);
        }
        if (v && len > 0.4) {
            dx = sx / len;
            dy = sy / len;
            switch (gFrameCounter_431 & 3) {
                case 0:
                case 1:
                    angle = 0.85f;
                    flag = 1;
                    break;
                case 2:
                    angle = 0.707f;
                    flag = 1;
                    break;
                default:
                    angle = 0.707f;
                    flag = 0;
                    break;
            }
        } else if (v && len > 0.1) {
            dx = sx / len;
            dy = sy / len;
            switch (gFrameCounter_431 & 3) {
                case 0:
                    angle = 0.85f;
                    flag = 1;
                    break;
                case 1:
                    angle = 0.707f;
                    flag = 1;
                    break;
                default:
                    angle = 0.707f;
                    flag = 0;
                    break;
            }
        } else {
            dx = gCamFrontX;
            dy = gCamFrontY_bfc528;
            angle = 0.707f;
            flag = (gFrameCounter_431 & 1) ? 0 : 1;
        }
    }
    bool notCopWanted = !(type == 0xd && *(int*)(FindPlayerWanted(-1) + 0x2c) >= 1);
    CVector pos;
    float t = dy;
    if (!FindSpawnPoint_425a60(pc, dx, dy, angle, flag, (float)(g_bfc53c * 160.0), 38.0f, &pos, &nodeA, &nodeB, &t,
                               notCopWanted, 0))
        return;
    CPathNode* na = ((CPathNode*)(NodeOf_431(nodeA)));
    char* nb = NodeOf_431(nodeB);
    unsigned char dens = ((char*)na)[0x1a] & 0xf;
    if ((nb[0x1a] & 0xf) <= dens)
        dens = nb[0x1a] & 0xf;
    char boat = 0;
    if ((unsigned)(rand() & 0xf) > dens)
        return;
    float clearRange = 8.0f;
    if ((unsigned char)((char*)na)[0x18] & 0x80) {
        boat = 1;
        if (type == 0xd) {
            model = 0x1ae;
            type = 0x18;
            if (gStreamingLoaded[0x1ae][0] != 1) {
                RequestModel(0x1ae, 8);
                return;
            }
        } else {
            model = gSpecialCars.Func_62f910(1);
            if (model == -1 || gStreamingLoaded[model][0] != 1)
                return;
        }
        clearRange = 40.0f;
    }
    short cnt;
    FindObjectsInRange_431(&pos, clearRange, true, &cnt, 2, 0, false, true, true, false, false);
    if (cnt)
        return;
    // the car path link from A towards B and its lanes in that direction
    int nlinks = ((char*)na)[0x18] & 0xf;
    short k = 0;
    for (; k < nlinks; k++) {
        unsigned short* l = (unsigned short*)&gPathLinks_9e74d4[nodeA.area][(*(short*)&na->pad_e[2]) + k];
        if (l[0] == nodeB.area && l[1] == nodeB.node)
            break;
    }
    unsigned short link = gPathCarLinks[nodeA.area][(*(short*)&na->pad_e[2]) + k];
    char* cl = CarLink_431(link);
    int lanes = ((CShortPair_431*)(cl + 4))->IsEqual(&nodeB) ? cl[0xb] & 7 : ((unsigned char)cl[0xb] >> 3) & 7;
    if ((short)lanes > 1) {
        if (*(int*)(gModelInfos_431[model] + 0x3c) == 10)
            return;
    } else if (model == 0x1b5 || model == 0x1af)
        return;
    if (!(short)lanes)
        return;
    if (g_c98fd4) {
        int zt = GetZoneInfo(&pos, 0)[0xf] & 0x1f;
        if (zt >= 0x11 && zt <= 0x13) {
            if (zt != g_c98fdc)
                return;
            gangZone = 1;
        }
    }
    CVehicle* v = ((CVehicle*)(CreateCar_422640(model, 1)));
    (*(unsigned short*)&v->m_autoPilot.m_endingRouteNode) = 0xffff;
    (*(CNodeAddr_431*)&v->m_autoPilot.m_currentAddress) = nodeA;
    (*(CNodeAddr_431*)&v->m_autoPilot.m_startingRouteNode) = nodeB;
    unsigned char& cruise = v->m_autoPilot.m_nCruiseSpeed;
    if (type == 0xd) {
        ((char*)v)[0x3bb] = 0;
        if (*(int*)(FindPlayerWanted(-1) + 0x2c) == 0) {
            float r = RandomFloat(18.0f, 24.0f);
            (*(unsigned short*)&v->m_autoPilot.m_nCarDrivingStyle) = 0x100;
            cruise = (unsigned char)(int)r;
        } else {
            cruise = Func_41d940((char*)v);
            ((char*)v)[0x3ba] = ((CVehicle*)(char*)v)->Func_70b040() == 2 ? Func_41d8f0_431() : Func_41d880();
            ((char*)v)[0x3b9] = 2;
        }
        if (model == 0x1ea)
            (*(unsigned short*)&v->m_nPrimaryColor) = 0;
        ((char*)v)[0x42c] |= 1;
    } else if (type == 0x18) {
        ((char*)v)[0x3bb] = 0;
        float r = RandomFloat(14.0f, 18.0f);
        ((char*)v)[0x3b9] = 2;
        cruise = (unsigned char)(int)r;
        ((char*)v)[0x3ba] = Func_41d900();
        ((char*)v)[0x42c] |= 1;
    } else {
        cruise = (unsigned char)(int)RandomFloat(13.0f, 21.0f);
        if (type == 3)
            cruise = (unsigned char)(int)RandomFloat(18.0f, 27.0f);
        else if (type == 1)
            cruise = (unsigned char)(int)RandomFloat(10.0f, 15.0f);
        char* cm = *(char**)(gModelInfos_431[v->m_modelIndex] + 0x14);
        if (*(float*)(cm + 0x10) - *(float*)(cm + 4) > 10.0 || type == 5)
            cruise = (unsigned char)((int)(cruise * 3) / 4);
        if (boat) {
            short m = v->m_modelIndex;
            if (m == 0x1be || m == 0x1c4 || m == 0x1ed)
                cruise = (unsigned char)(int)RandomFloat(25.0f, 35.0f);
            else
                cruise = (unsigned char)(int)RandomFloat(15.0f, 24.0f);
        }
        (*(unsigned short*)&v->m_autoPilot.m_nCarMission) = 1;
        ((char*)v)[0x3b9] = 0;
    }
    if (v->m_modelIndex == 0x1a7)
        ((char*)v)[0x42d] |= 0x80;
    v->m_autoPilot.m_nNextPathNodeInfo = link;
    char lane = (char)(rand() % (short)lanes);
    ((char*)v)[0x3b7] = lane;
    ((char*)v)[0x3b8] = lane;
    int chance;
    if (IsPlayerInSpecialArea())
        chance = 0x50;
    else {
        int vt = ((CVehicle*)(char*)v)->Func_70b040();
        chance = vt == 2 ? 0x32 : vt == 4 ? 10
                                          : 200;
    }
    if (!boat && type != 0xd && !gangZone && (RandomRange(0, chance) == 0 || g_9e0c77_431)) {
        startMoving = 1;
        t = 1.0f;
    }
    // keep the car at least half its length from both nodes
    char* cm = *(char**)(gModelInfos_431[v->m_modelIndex] + 0x14);
    float half = (float)(*(float*)(cm + 0x10) - *(float*)(cm + 4));
    half = (float)(half * 0.5 + 1.0);
    {
        CVector a = ((CPathNode*)na)->GetPos(), b = ((CPathNode*)nb)->GetPos();
        double ddy = (double)a.y - b.y;
        double ddx = (double)a.x - b.x;
        float d = sqrt((float)(ddx * ddx + ddy * ddy));
        if (half > d * 0.5)
            t = 0.5f;
        else {
            float q = half / d;
            float m = t <= q ? q : t;
            t = 1.0f - q;
            if (m < t)
                t = m;
        }
    }
    ((char*)v)[0x3b6] = ((CShortPair_431*)&nodeA)->IsLess(&nodeB) ? (char)0xff : 1;
    if ((((char*)na)[0x18] & 0xf) == 1) {
        Delete_431((char*)v);
        return;
    }
    unsigned short next;
    short kk;
    do {
        kk = (short)(rand() % (((char*)na)[0x18] & 0xf));
        next = gPathCarLinks[nodeA.area][(*(short*)&na->pad_e[2]) + kk];
    } while (next == v->m_autoPilot.m_nNextPathNodeInfo);
    v->m_autoPilot.m_nCurrentPathNodeInfo = next;
    if (!gPathNodes_9e7294[next >> 10]) {
        Delete_431((char*)v);
        return;
    }
    ((char*)v)[0x3b5] = ((CShortPair_431*)&gPathLinks_9e74d4[nodeA.area][(*(short*)&na->pad_e[2]) + kk])->IsLess(&nodeA) ? (char)0xff : 1;
    // orientation along A -> B
    {
        CVector a = ((CPathNode*)na)->GetPos(), b = ((CPathNode*)nb)->GetPos();
        CVector d;
        d.x = b.x - a.x;
        d.y = b.y - a.y;
        d.z = b.z - a.z;
        float rx = d.x, ry = d.y;
        float l2 = sqrt(d.y * d.y + d.x * d.x);
        if (l2 == 0.0f)
            rx = 1.0f;
        else {
            rx = d.x / l2;
            ry = d.y / l2;
        }
        d.Normalise();
        CMatrixLink* m = ((CPlaceable*)(char*)v)->m_matrix;
        m->up = d;
        m->right.x = ry;
        m->right.y = -rx;
        m->right.z = 0.0f;
        m->at.x = 0.0f;
        m->at.y = 0.0f;
        m->at.z = 1.0f;
    }
    // progress p along the curve between the old and the new car path link
    float p;
    {
        CNodeAddr_431 n0 = (*(CNodeAddr_431*)&v->m_autoPilot.m_currentAddress), n1 = (*(CNodeAddr_431*)&v->m_autoPilot.m_startingRouteNode);
        CVector lo, t1;
        ((CShortPair_431*)CarLink_431(v->m_autoPilot.m_nNextPathNodeInfo))->ToVector(&lo);
        CVector p0 = ((CPathNode*)NodeOf_431(n0))->GetPos();
        CVector u;
        u.x = lo.x - p0.x;
        u.y = lo.y - p0.y;
        u.z = lo.z - p0.z;
        float d1 = u.Magnitude2D();
        CVector p1 = ((CPathNode*)NodeOf_431(n1))->GetPos();
        CVector u2;
        u2.x = lo.x - p1.x;
        u2.y = lo.y - p1.y;
        u2.z = lo.z - p1.z;
        float f = (float)(d1 / (u2.Magnitude2D() + d1));
        CVector ln;
        if (f > t) {
            ((CShortPair_431*)CarLink_431(v->m_autoPilot.m_nCurrentPathNodeInfo))->ToVector(&ln);
            p0 = ((CPathNode*)NodeOf_431(n0))->GetPos();
            CVector e;
            e.x = ln.x - p0.x;
            e.y = ln.y - p0.y;
            e.z = ln.z - p0.z;
            float el = e.Magnitude2D();
            CVector g;
            p0 = ((CPathNode*)NodeOf_431(n0))->GetPos();
            g.x = pos.x - p0.x;
            g.y = pos.y - p0.y;
            g.z = pos.z - p0.z;
            p = (float)((g.Magnitude2D() + el) / (el + d1));
        } else {
            Func_42fcf0((char*)v);
            n0 = (*(CNodeAddr_431*)&v->m_autoPilot.m_currentAddress);
            p0 = ((CPathNode*)NodeOf_431(n0))->GetPos();
            ((CShortPair_431*)CarLink_431(v->m_autoPilot.m_nNextPathNodeInfo))->ToVector(&lo);
            CVector uu;
            uu.x = lo.x - p0.x;
            uu.y = lo.y - p0.y;
            uu.z = lo.z - p0.z;
            ((CShortPair_431*)CarLink_431(v->m_autoPilot.m_nCurrentPathNodeInfo))->ToVector(&ln);
            CVector e;
            e.x = ln.x - p0.x;
            e.y = ln.y - p0.y;
            e.z = ln.z - p0.z;
            float el = e.Magnitude2D();
            p0 = ((CPathNode*)NodeOf_431(n0))->GetPos();
            CVector g;
            g.x = pos.x - p0.x;
            g.y = pos.y - p0.y;
            g.z = pos.z - p0.z;
            double num = el - (double)g.Magnitude2D();
            p = (float)(num / (uu.Magnitude2D() + el));
        }
        if (p > 1.0)
            p = 1.0f;
        else if (0.0f > p)
            p = 0.0f;
    }
    // link directions, lane offsets and the two lane end points
    char* cOld = CarLink_431(v->m_autoPilot.m_nNextPathNodeInfo);
    char* cNew = CarLink_431(v->m_autoPilot.m_nCurrentPathNodeInfo);
    float nxNew = (float)(cNew[8] * 0.009999999776482582 * ((char*)v)[0x3b5]);
    float nyNew = (float)(cNew[9] * 0.009999999776482582 * ((char*)v)[0x3b5]);
    float nxOld = (float)(cOld[8] * 0.009999999776482582 * ((char*)v)[0x3b6]);
    float nyOld = (float)(cOld[9] * 0.009999999776482582 * ((char*)v)[0x3b6]);
    float laneNew = (float)((((CCarPathLink*)cNew)->OneWayLaneOffset() + ((char*)v)[0x3b7]) * 5.400000095367432);
    float laneOld = (float)((((CCarPathLink*)cOld)->OneWayLaneOffset() + ((char*)v)[0x3b8]) * 5.400000095367432);
    if (v->m_nVehicleSubType == 10) {
        laneNew = (float)(laneNew + 1.4580000638961792);
        laneOld = (float)(1.4580000638961792 + laneOld);
    }
    ((char*)v)[0x3d1] = ((unsigned char)NodeOf_431((*(CNodeAddr_431*)&v->m_autoPilot.m_startingRouteNode))[0x19] >> 4) & 3;
    float fac = GetFactor(((char*)v)[0x3d1]);
    v->m_autoPilot.m_SpeedMult = fac;
    v->m_autoPilot.m_speed = fac * cruise;
    CVector A, B;
    A.x = (float)(*(short*)cOld * 0.125) + laneOld * nyOld;
    A.y = (float)(*(short*)(cOld + 2) * 0.125) - laneOld * nxOld;
    A.z = 0.0f;
    B.x = (float)(*(short*)cNew * 0.125) + laneNew * nyNew;
    B.y = (float)(*(short*)(cNew + 2) * 0.125) - laneNew * nxNew;
    B.z = 0.0f;
    float curve = Func_43ef00_431(&B, &A, (float)(cNew[8] * 0.01 * ((char*)v)[0x3b5]), (float)(cNew[9] * 0.01 * ((char*)v)[0x3b5]),
                                  (float)(cOld[8] * 0.01 * ((char*)v)[0x3b6]), (float)(cOld[9] * 0.01 * ((char*)v)[0x3b6]));
    int time = (int)(1000.0 / v->m_autoPilot.m_speed * curve);
    v->m_autoPilot.field_10 = time;
    int start = (int)((float)gTimeInMs_431 - p * (float)time);
    v->m_autoPilot.field_c = start;
    CVector dOld, dNew;
    dOld.x = nxOld;
    dOld.y = nyOld;
    dOld.z = 0.0f;
    dNew.x = nxNew;
    dNew.y = nyNew;
    dNew.z = 0.0f;
    CVector speed;
    Func_43f0b0_431(&B, &A, &dNew, &dOld, (float)((float)(unsigned)(gTimeInMs_431 - start) / (float)time), time, &pos, &speed);
    // a probe 2 m towards A, on the ground (or the water) at the node heights
    CVector pr;
    {
        CVector pb = ((CPathNode*)nb)->GetPos(), pa = ((CPathNode*)na)->GetPos();
        CVector d;
        d.x = pa.x - pb.x;
        d.y = pa.y - pb.y;
        d.z = pa.z - pb.z;
        float s = (float)(2.0 / d.Magnitude());
        pr.x = pos.x + d.x * s;
        pr.y = s * d.y + pos.y;
        pr.z = d.z * s + pos.z;
        double za = (1.0 - t) * ((CPathNode*)na)->GetPos().z;
        pr.z = (float)(((CPathNode*)nb)->GetPos().z * t + za);
    }
    float ground = 1000000000.0f;
    if (boat) {
        float wz;
        if (!GetWaterLevel(pr.x, pr.y, pr.z, &wz, true, 0)) {
            Delete_431((char*)v);
            return;
        }
        ground = wz;
    } else {
        char cp[0x2c];
        CEntity* ent;
        if (ProcessVerticalLine_431(&pr, 1000.0f, cp, &ent, true, false, false, false, true, false, 0))
            ground = *(float*)(cp + 8);
        if (ProcessVerticalLine_431(&pr, -1000.0f, cp, &ent, true, false, false, false, true, false, 0)) {
            float z2 = *(float*)(cp + 8);
            if (fabs(z2 - pr.z) < fabs(ground - pr.z))
                ground = z2;
        }
    }
    if (ground == 1000000000.0 || fabs(ground - pr.z) > 7.0) {
        Delete_431((char*)v);
        return;
    }
    if (Func_4cfad0_431(v->m_modelIndex)) {
        pr.z = ground;
        v->m_nExtendedRemovalRange = 0xff;
    } else
        pr.z = VehHeight_431((char*)v) + ground;
    ((CPlaceable*)(char*)v)->SetPosnV(&pr);
    v->m_moveSpeed[0] = 0.0f;
    v->m_moveSpeed[1] = 0.0f;
    v->m_moveSpeed[2] = 0.0f;
    CVector sp;
    DivideVector(&sp, &speed, 60.0f);
    float rvx = sp.x - ps.x, rvy = sp.y - ps.y;
    float rpx = pos.x - pc.x, rpy = pos.y - pc.y;
    unsigned char& st = v->m_typeStatus;
    if (type == 0xd)
        st = (st & 7) | (((char*)v)[0x3ba] == 1 ? 0x10 : 0x18);
    else if (type == 0x18 || boat)
        st = (st & 7) | 0x18;
    else if ((st & 0xf8) != 0x18)
        st = (st & 7) | 0x10;
    SetClumpPluginInt(v->m_rwObject, 0);
    if (g_9e0c9e && v->m_nVehicleType == 0)
        ((CVehicle*)(char*)v)->Func_71d740(gModel);
    // visibility: seen cars between 150 and the limit (scaled), unseen ones not too far
    CMatrixLink* m = ((CPlaceable*)(char*)v)->m_matrix;
    CVector* vp = m ? &m->pos : (CVector*)((char*)v + 4);
    if (((CEntity*)(char*)v)->IsOnScreen()) {
        CVector d;
        d.x = pc.x - vp->x;
        d.y = pc.y - vp->y;
        d.z = pc.z - vp->z;
        float dist = d.Magnitude2D();
        float lim = (float)v->m_nExtendedRemovalRange;
        if (!(lim < 170.0))
            lim = 170.0f;
        if (g_bfc53c * lim < dist || g_bfc53c * 150.0 > dist) {
            Delete_431((char*)v);
            return;
        }
        CVector* cp = PosOf_431(&gCamera_431);
        CVector c;
        c.x = cp->x - vp->x;
        c.y = cp->y - vp->y;
        c.z = cp->z - vp->z;
        if (g_bfc53c * 120.0 > c.Magnitude2D() || lookingDown || v->m_modelIndex == 0x1e4) {
            Delete_431((char*)v);
            return;
        }
    } else {
        CVector d;
        d.x = pc.x - vp->x;
        d.y = pc.y - vp->y;
        d.z = pc.z - vp->z;
        float lim = (float)v->m_nExtendedRemovalRange;
        float r = lim > 170.0f ? lim : 170.0f;
        if (r / 170.0 * 45.0 < d.Magnitude2D() && !lookingDown) {
            Delete_431((char*)v);
            return;
        }
    }
    float rad = *(float*)(*(char**)(gModelInfos_431[v->m_modelIndex] + 0x14) + 0x24);
    FindObjectsInRange_431(m ? &m->pos : (CVector*)((char*)v + 4), rad, true, &cnt, 2, 0, false, true, true, false, false);
    if (cnt || !(rvy * rpy + rvx * rpx < 0.0)) {
        Delete_431((char*)v);
        return;
    }
    ((CModelInfo*)gModelInfos_431[v->m_modelIndex])->ChooseVehicleColour((char*)v + 0x434, (char*)v + 0x435, (char*)v + 0x436, (char*)v + 0x437, 1);
    WorldAdd_431((char*)v);
    if ((*(unsigned short*)&v->m_modelIndex) == 0x213 || (*(unsigned short*)&v->m_modelIndex) == 0x214 || v->m_nVehicleSubType == 10)
        cruise = cruise / 3;
    if (IsPlayerInSpecialArea())
        v->m_fHealth = (float)(rand() % 1000);
    if (type == 0xd)
        gLastCopCar_9e0bf8 = gTimeInMs_431;
    if (v->m_modelIndex == 0x1c9) {
        st = (st & 7) | 0x18;
        ((char*)v)[0x3b9] = 2;
    }
    if (v->m_nVehicleType == 0 && (unsigned)type <= 0x17) {
        static const unsigned char kind[24] = {0, 1, 2, 2, 0, 0, 0, 2, 2, 2, 2, 2, 2, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};
        if (kind[type] == 0) {
            if (RandomRange(0, 20) == 0)
                ((CVehicle*)(char*)v)->Func_6d0130(0);
        } else if (kind[type] == 1) {
            if (RandomRange(0, 8) == 0)
                ((CVehicle*)(char*)v)->Func_6d0130(1);
        }
    }
    if (v->m_nVehicleSubType == 9 && ((char*)v)[0x3b9] == 0) {
        st = (st & 7) | 0x18;
        ((char*)v)[0x3b9] = 6;
    }
    if (!boat && type != 0xd && !((CPed*)FindPlayerPed(-1))->GetWantedLevel() && (g_9e0c77_431 || !(0.0f < g_9e0bfc)) && !gangZone && Func_42e0f0_431((char*)v, type, *(unsigned*)&nodeA)) {
        if (IsPlayerInSpecialArea())
            g_9e0bfc = RandomFloat(240.0f, 480.0f);
        else
            g_9e0bfc = RandomFloat(600.0f, 1200.0f);
    } else if (startMoving) {
        short mm = v->m_modelIndex;
        if ((mm == 0x1cf || mm == 0x1cd || mm == 0x209 || mm == 0x20a || mm == 0x245 || mm == 0x24a) && !g_bffc14 && RandomRange(0, 7) == 0 && Func_42e580_431((char*)v, type))
            SetUpCarOccupants((char*)v, type, 1, 1, 0, 0x63);
        else {
            SetUpCarOccupants((char*)v, type, 1, 1, 0, 0x63);
            unsigned char c2 = (unsigned char)(int)(cruise + 10.0f);
            st = (st & 7) | 0x18;
            ((char*)v)[0x3b9] = 2;
            cruise = c2;
            float cs = (float)c2;
            CVector f;
            CVector* fw = ((CVehicle*)(char*)v)->GetForward(&f);
            CVector s;
            s.x = fw->x * cs;
            s.y = fw->y * cs;
            s.z = cs * fw->z;
            v->m_moveSpeed[0] = (float)(s.x * 0.019999999552965164);
            v->m_moveSpeed[1] = (float)(s.y * 0.019999999552965164);
            v->m_moveSpeed[2] = (float)(0.019999999552965164 * s.z);
            if ((IsPlayerInSpecialArea() || g_9e0c77_431) && (*(char**)&v->m_driver))
                *(unsigned*)((*(char**)&v->m_driver) + 0x478) |= 0x800;
            ((char*)v)[0x42e] |= 8;
        }
    } else if (type != 0xd && type != 0x18) {
        g_9e0c02 = 1;
        SetUpCarOccupants((char*)v, type, 0, 0, 0, 0x63);
        g_9e0c02 = 0;
    } else
        Func_41cf20((char*)v, 0);
    if (type == 0xd || type == 0x18)
        ((CVehicle*)(char*)v)->Func_70c480(1);
    MaybeSetModelDeletable(v->m_modelIndex);
    ((CModelInfo*)gModelInfos_431[v->m_modelIndex])->Func_422310();
}

float FindGroundZFor2DCoord(float x, float y); // 0x5829f0
bool IsBoatModel_434(int id);                  // 0x4cfad0
void* VehicleNew(unsigned size);               // 0x71d270
struct CBoatCtor_434 {
    char d_0[0x7e8];                         // the boat's size (placeholder layout)
    static void* operator new(size_t size);  // 0x71d270 (vehicle pool operator new)
    CBoatCtor_434(int model, int createdBy); // 0x6f3a90 target: ??0CBoat@@QAE@HH@Z
};
char* CreateVehicleForModel_434(int model, int createdBy);       // 0x422640
void ClearSpaceForMissionEntity(const CVector* pos, CEntity* e); // 0x48bfe0
void Func_4314d0_434(char* v);                                   // 0x4314d0
void WorldAdd_434(CEntity* e);                                   // 0x57c410
extern CMissionEntities gMissionEntities;                        // 0xb081a8
// a script vehicle of model at pos (z <= -100: on the ground), added to the world; mission cleanup
// registers it when missionCleanup
// CPlaceable::SetPosn (0x421d10) inlined: the matrix's position when there is one (+0x14), else the placement's (+4)
static void SetPosnInline_434(char* v, float x, float y, float z) {
    if (*(char**)(v + 0x14)) {
        *(float*)(*(char**)(v + 0x14) + 0x30) = x;
        *(float*)(*(char**)(v + 0x14) + 0x34) = y;
        *(float*)(*(char**)(v + 0x14) + 0x38) = z;
    } else {
        *(float*)(v + 0x4) = x;
        *(float*)(v + 0x8) = y;
        *(float*)(v + 0xc) = z;
    }
}
// 0x434170
char* CreateCar(int model, CVector pos, bool missionCleanup) {
    char* v;
    if (IsBoatModel_434(model)) {
        v = (char*)new CBoatCtor_434(model, 2);
        if (pos.z <= -100.0)
            pos.z = FindGroundZFor2DCoord(pos.x, pos.y);
        pos.z += ((CEntity*)v)->GetDistanceFromCentreOfMassToBase();
        SetPosnInline_434(v, pos.x, pos.y, pos.z);
        ClearSpaceForMissionEntity(&pos, (CEntity*)v);
        v[0x36] = v[0x36] & 7 | 0x20;
        v[0x428] = v[0x428] & 0xef | 8;
        Func_4314d0_434(v);
        *(float*)(v + 0x3c8) = 20.0f;
        *(short*)(v + 0x3ba) = 0;
        v[0x3d0] = 0x14;
        if (missionCleanup)
            *(unsigned*)(v + 0x1c) |= 0x40000;
        v[0x3dc] |= 1;
        WorldAdd_434((CEntity*)v);
        if (missionCleanup) {
            int i = (v - gVehiclePool->objects) / 0xa18;
            gMissionEntities.Add((unsigned char)gVehiclePool->flags[i] + (i << 8), 1);
        }
        return v;
    }
    v = CreateVehicleForModel_434(model, 2);
    if (pos.z <= -100.0)
        pos.z = FindGroundZFor2DCoord(pos.x, pos.y);
    pos.z += ((CEntity*)v)->GetDistanceFromCentreOfMassToBase();
    SetPosnInline_434(v, pos.x, pos.y, pos.z);
    if (!missionCleanup) {
        int t = *(int*)(v + 0x590);
        if (t != 0) {
            if (t == 9)
                ((CBike*)v)->PlaceOnRoadProperly();
        } else
            ((CAutomobile*)v)->AutomobileSetup();
    }
    if (*(int*)(v + 0x590) == 6)
        v[0x5b9] |= 1;
    ClearSpaceForMissionEntity(&pos, (CEntity*)v);
    v[0x428] |= 8;
    v[0x36] = v[0x36] & 7 | 0x20;
    Func_4314d0_434(v);
    v[0x428] &= 0xef;
    *(float*)(v + 0x3c8) = 13.0f;
    v[0x42a] |= 2;
    *(short*)(v + 0x3ba) = 0;
    v[0x3b9] = 0;
    v[0x3d0] = 0xd;
    *(short*)(v + 0x3b7) = 0;
    if (missionCleanup)
        *(unsigned*)(v + 0x1c) |= 0x40000;
    WorldAdd_434((CEntity*)v);
    if (missionCleanup) {
        int i = (v - gVehiclePool->objects) / 0xa18;
        gMissionEntities.Add((unsigned char)gVehiclePool->flags[i] + (i << 8), 1);
    }
    int st = *(int*)(v + 0x594);
    if (st != 3 && st != 4 && st != 6)
        v[0x3dc] |= 1;
    return v;
}

extern unsigned gFrameCounter_434; // 0xc0fd40
extern char* g_9e0bc4[2];          // 0x9e0bc4
char Func_6f5300(char* v);         // 0x6f5300
struct CCamera_434 : CPlaceable {};
extern CCamera_434 gCamera_434; // 0xbfc448
void WorldRemove(void* e);      // 0x57c480
struct CEntityV_434 {
    virtual void DeletingDtor(int flags);
};
// every 8 frames, when fewer than 8 vehicle slots are free, the deletable random car nearest the camera
// (not one of the two kept ones) is removed
// 0x4344a0
void RemoveCarsIfThePoolGetsFull_4344a0() {
    if ((gFrameCounter_434 & 7) != 3)
        return;
    CPool_42e* p = gVehiclePool;
    int used = 0;
    for (int i = 0; i < p->size; i++)
        if (!(p->flags[i] & 0x80))
            used++;
    if (p->size - used >= 8)
        return;
    float best = 10000000.0f;
    char* found = 0;
    for (int i = p->size; i;) {
        i--;
        if (p->flags[i] & 0x80)
            continue;
        CVehicle* v = ((CVehicle*)(p->objects + i * 0xa18));
        if (!(char*)v)
            continue;
        short k = 0;
        for (;;) {
            if (g_9e0bc4[k] == (char*)v)
                break;
            if (++k >= 2)
                break;
        }
        if (k < 2 || (((char*)v)[0x428] & 8) || !((CVehicle*)(char*)v)->CanBeDeleted() || Func_6f5300((char*)v))
            continue;
        CVector* q = (*(char**)&v->m_matrix) ? (CVector*)((*(char**)&v->m_matrix) + 0x30) : (CVector*)((char*)v + 4);
        CVector* c = gCamera_434.m_matrix ? &gCamera_434.m_matrix->pos : (CVector*)&gCamera_434.m_placement;
        CVector_427520 diff;
        diff.x = c->x - q->x;
        diff.y = c->y - q->y;
        diff.z = c->z - q->z;
        float d = (float)sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
        if (d < best) {
            best = d;
            found = (char*)v;
        }
    }
    if (found) {
        WorldRemove(found);
        ((CEntityV_434*)found)->DeletingDtor(1);
    }
}

CVector* FindPlayerCoors_560ce0(CVector* out, int player); // 0x560ce0
char* FindPlayerVehicle_434(int player, bool remote);      // 0x560da0
bool Func_4288a0_434(char* v, CVector target, char* e);    // 0x4288a0 (route to a target)
CEntity* SlowVehicleAtPathNode(CEntity* vehicle);          // 0x425790

// 0x429140
bool Func_429140_434(char* vehicle) {
    unsigned short seed = *(unsigned short*)(vehicle + 0x45e);
    if (seed)
        srand(seed);
    unsigned& previousNode = *(unsigned*)(vehicle + 0x398);
    unsigned& currentNode = *(unsigned*)(vehicle + 0x390);
    unsigned& nextNode = *(unsigned*)(vehicle + 0x394);
    unsigned previousNextNode = nextNode;
    unsigned* route = (unsigned*)(vehicle + 0x3f8);
    short& count = *(short*)(vehicle + 0x418);
    CAutoPilotRoute_4317* pilot = (CAutoPilotRoute_4317*)(vehicle + 0x390);
    if (count <= 0) {
        CEntity* entity = (CEntity*)vehicle;
        gPathRoute_4317.DoPathSearch(0, *entity->GetPosition(), nextNode, *(CVector*)(vehicle + 0x3ec),
                                     route, &count, 8, 0, 999999.875f, 0, 999999.875f, (vehicle[0x3db] >> 6) & 1,
                                     gForbiddenNode, entity->m_modelIndex == 0x21b, 0);
        if (count <= 1)
            return true;
        if (*route == nextNode)
            pilot->AdvanceRoute();
        if (*route == nextNode)
            pilot->AdvanceRoute();
        if (count <= 0)
            return true;
    }
    previousNode = currentNode;
    currentNode = nextNode;
    nextNode = *route;
    pilot->AdvanceRoute();
    int& segmentTime = *(int*)(vehicle + 0x3a0);
    *(int*)(vehicle + 0x39c) += segmentTime;
    unsigned short& currentLink = *(unsigned short*)(vehicle + 0x3a4);
    unsigned short& nextLink = *(unsigned short*)(vehicle + 0x3a6);
    *(unsigned short*)(vehicle + 0x3a8) = currentLink;
    currentLink = nextLink;
    vehicle[0x3b7] = vehicle[0x3b8];
    vehicle[0x3b4] = vehicle[0x3b5];
    vehicle[0x3b5] = vehicle[0x3b6];

    unsigned area = currentNode & 0xffff;
    short linkIndex = *(short*)(Node_42f(currentNode) + 0x10);
    for (short i = 0;; ++i) {
        if (gPathLinks_42f[area][linkIndex + i] == nextNode) {
            nextLink = gPathCarLinks[area][linkIndex + i];
            break;
        }
    }
    char* current = CarLink_42f(currentLink);
    char* next = CarLink_42f(nextLink);
    unsigned char laneCount = (unsigned char)next[0xb];
    if ((unsigned short)previousNextNode < (unsigned short)nextNode ||
        ((unsigned short)previousNextNode == (unsigned short)nextNode && (previousNextNode >> 16) < (nextNode >> 16))) {
        vehicle[0x3b6] = -1;
        laneCount >>= 3;
    } else
        vehicle[0x3b6] = 1;
    const float directionScale = 0.01f;
    const float nodeScale = 0.125f;
    float currentDx = current[8] * directionScale * vehicle[0x3b5];
    float currentDy = current[9] * directionScale * vehicle[0x3b5];
    float nextDx = next[8] * directionScale * vehicle[0x3b6];
    float nextDy = vehicle[0x3b6] * next[9] * directionScale;
    float currentX = *(short*)current * nodeScale;
    float currentY = *(short*)(current + 2) * nodeScale;
    float nextX = *(short*)next * nodeScale;
    float nextY = *(short*)(next + 2) * nodeScale;
    float dx = nextX - currentX;
    float dy = nextY - currentY;
    if (dx * dx + dy * dy > 256.0 && (rand() & 0x600) == 0) {
        if (rand() < 0x3fff)
            ++vehicle[0x3b8];
        else
            --vehicle[0x3b8];
    }
    int maxLane = (laneCount & 7) - 1;
    if (vehicle[0x3b8] > maxLane)
        vehicle[0x3b8] = (char)maxLane;
    if (vehicle[0x3b8] < 1 || (vehicle[0x3db] & 8))
        vehicle[0x3b8] = 0;
    if (!(vehicle[0x3db] & 8) && (vehicle[0x3db] & 0x10))
        vehicle[0x3b8] = maxLane < 0 ? 0 : (char)maxLane;

    float offsetA = (float)((vehicle[0x3b7] + ((CCarPathLink*)current)->OneWayLaneOffset()) * (double)5.4f);
    float offsetB = (float)((vehicle[0x3b8] + ((CCarPathLink*)next)->OneWayLaneOffset()) * (double)5.4f);
    const float pointA[3] = {offsetA * currentDy + currentX, currentY - offsetA * currentDx, 0.0f};
    const float pointB[3] = {offsetB * nextDy + nextX, nextY - offsetB * nextDx, 0.0f};
    float length = PathLengthEstimate_42f(pointA, pointB, currentDx, currentDy, nextDx, nextDy);
    segmentTime = (int)(1000.0 / *(float*)(vehicle + 0x3c8) * length);
    if (segmentTime < 11)
        segmentTime = 10;
    if (gPathNodes_42f[nextNode & 0xffff] && (Node_42f(nextNode)[0x1a] & 0xf0) == 0x20) {
        SlowVehicleAtPathNode((CEntity*)vehicle);
        vehicle[0x3ba] = 0x2d;
    }
    return false;
}

void Func_42ef00_434(char* other, char* veh, float* speed, float cruise);
// other vehicles (using collision, flag 1 of +0x1c) in the box, within 10 m in height and 3 m of the
// vehicle's forward slope, slow the vehicle down (0x42ef00)
// 0x434630
void Func_434630(CPtrNode_42f** list, char* v, float x1, float y1, float x2, float y2, float* speed, float cruise) {
    // the node pointer lives in the list parameter's slot (the original reuses it as the loop variable)
    for (list = (CPtrNode_42f**)*list; list;) {
        CPtrNode_42f* n = (CPtrNode_42f*)list;
        char* o = n->item;
        list = (CPtrNode_42f**)n->next;
        if (o == v || *(unsigned short*)(o + 0x2c) == gScanCode || !(o[0x1c] & 1))
            continue;
        *(unsigned short*)(o + 0x2c) = gScanCode;
        CVector c;
        ((CEntity_42f3*)o)->GetBoundCentre(&c);
        if (!(c.x > x1) || !(c.x < x2) || !(c.y > y1) || !(c.y < y2))
            continue;
        double cz = c.z;
        double h = cz - ((CEntity_42f3*)v)->GetPosition()->z;
        if (!(0.0 <= h))
            h = -(cz - ((CEntity_42f3*)v)->GetPosition()->z);
        if (!(h < 10.0))
            continue;
        float* m14 = *(float**)(v + 0x14);
        CVector* vp = ((CEntity_42f3*)v)->GetPosition();
        float d = DistAlongLine2D(vp->x, ((CEntity_42f3*)v)->GetPosition()->y, m14[4], m14[5], c.x, c.y);
        CVector f;
        double dz = ((CEntity_42f3*)v)->GetForward(&f)->z * d;
        float z = (float)(((CEntity_42f3*)v)->GetPosition()->z + dz);
        float e = c.z - z;
        if (!(0.0f <= e))
            e = -e;
        if (!(e < 3.0))
            continue;
        Func_42ef00_434(o, v, speed, cruise);
    }
}

// the autopilot reaches its next node: the node's speed limit (+0x3d1; 0xff on node types 8 / 9), then by
// mission (+0x3ba) a route to the player (2 / 4 / 0x2b), to the target entity (+0x41c), 0x429140 (8 / 12)
// or a random next node
// 0x434cd0
bool Func_434cd0(char* v) {
    unsigned nodeRef = *(unsigned*)(v + 0x394);
    unsigned short lo = (unsigned short)nodeRef;
    unsigned hi = nodeRef >> 16;
    char* n = gPathNodes_42f[lo] + hi * 0x1c;
    v[0x3d1] = (unsigned char)n[0x19] >> 4 & 3;
    if ((unsigned char)(((unsigned char)n[0x1a] >> 4) - 8) < 2)
        v[0x3d1] = (char)0xff;
    switch (v[0x3ba]) {
        case 2:
        case 4:
        case 0x2b: {
            CVector p;
            CVector t1;
            CVector* a = FindPlayerCoors_560ce0(&t1, -1);
            char* e = FindPlayerVehicle_434(-1, false);
            CVector t2;
            p.z = FindPlayerCoors_560ce0(&t2, -1)->z;
            CVector t3;
            p.y = FindPlayerCoors_560ce0(&t3, -1)->y;
            p.x = a->x;
            return Func_4288a0_434(v, p, e);
        }
        case 8:
        case 12:
            return Func_429140_434(v);
        case 0xf:
        case 0x11:
        case 0x34:
        case 0x36:
        case 0x3d:
        case 0x41:
        case 0x42:
        case 0x43:
        case 0x44: {
            char* e = *(char**)(v + 0x41c);
            CVector p = *Pos_42f(e);
            return Func_4288a0_434(v, p, e);
        }
    }
    Func_42fcf0(v);
    return false;
}

// 0x434e70
void Func_434e70_4367(char* v) {
    CVector position;
    CVector* destination;
    switch ((signed char)v[0x3ba]) {
        case 0:
        case 1:
        case 7:
        case 10:
        case 0xb:
        case 0x22:
        case 0x2d:
        case 0x2e:
        case 0x31:
        case 0x32:
            JoinCarWithRoadSystem_4314d0(v);
            return;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 0x15:
        case 0x18:
        case 0x19:
        case 0x1a:
        case 0x2b:
        case 0x2c:
        case 0x40:
            destination = FindPlayerCoors_560ce0(&position, -1);
            break;
        case 8:
        case 9:
        case 0xc:
        case 0xd:
        case 0xe:
        case 0x21:
            destination = (CVector*)(v + 0x3ec);
            break;
        case 0xf:
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
        case 0x1b:
        case 0x1c:
        case 0x1d:
        case 0x1e:
        case 0x1f:
        case 0x20:
        case 0x34:
        case 0x35:
        case 0x36:
        case 0x37:
        case 0x3c:
        case 0x3d:
        case 0x41:
        case 0x42:
        case 0x43:
        case 0x44: {
            CEntity* target = *(CEntity**)(v + 0x41c);
            if (!target)
                return;
            destination = target->GetPosition();
            break;
        }
        default:
            return;
    }
    Func_4317b0_41e(v, destination, 1, *(int*)(v + 0x594) == 5);
}

// 0x4366a0
void GenerateRandomCars() {
    if (g_bd6f3d) {
        g_9e0c00 = 2;
        return;
    }
    if (Func_446840() || gCurrArea_436)
        return;
    if (IsPlayerInSpecialArea() && g_9e0bfc > 480.0)
        g_9e0bfc = RandomFloat(240.0f, 480.0f);
    g_9e0bfc = g_9e0bfc - (float)(gTimeStep / 50.0);
    if (gNumRandomCars_9e0bd4 < 0x2d) {
        if (!g_9e0c00) {
            GenerateOneRandomCar_431fb0();
            GenerateOneRandomCar_431fb0();
        } else if (!--g_9e0c00) {
            for (int i = 100; i; i--)
                GenerateOneRandomCar_431fb0();
            gGeneratorsForced = 0x14;
        }
    }
    TrainGeneration();
    PlaneGeneration();
    if ((gPrevTimeInMs_436 ^ gTimeInMs_436) & ~0xfffu)
        Func_431910_436();
}

struct CUpsideDownCars_4367 {
    void Remove(int handle); // 0x468b30
};
extern CUpsideDownCars_4367 gList_b08408; // 0xb08408
void Func_434e70_4367(char* v);           // 0x434e70
// a vehicle teleported to (x, y, z) (ground when z <= -100; with addHeight raised by its centre of mass
// height): its upside-down check dropped, the space cleared, cars / bikes set on their wheels
// 0x4367a0
void SetCarCoordinates(char* veh, float x, float y, float z, int b, char addHeight) {
    CPool_42e* pool = gVehiclePool;
    int i = (int)(veh - pool->objects) / 0xa18;
    int handle = (i << 8) + (unsigned char)pool->flags[i];
    if (z <= -100.0)
        z = FindGroundZFor2DCoord(x, y);
    if (addHeight)
        z = ((CEntity*)veh)->GetDistanceFromCentreOfMassToBase() + z;
    typedef void(__thiscall * V4)(char*, int);
    (*(V4*)(*(char**)veh + 0x10))(veh, 0);
    gList_b08408.Remove(handle);
    typedef void(__thiscall * V14)(char*, CVector, int);
    {
        CVector p = {x, y, z};
        if (*(int*)(veh + 0x590) == 5) {
            (*(V14*)(*(char**)veh + 0x38))(veh, p, b);
            CVector q = {x, y, z};
            ClearSpaceForMissionEntity(&q, (CEntity*)veh);
            veh[0x3bb] = 0;
            return;
        }
        (*(V14*)(*(char**)veh + 0x38))(veh, p, b);
    }
    int type = *(int*)(veh + 0x590);
    switch (type) {
        case 0:
        case 0xb:
            ((CAutomobile*)veh)->AutomobileSetup();
            break;
        case 9:
            ((CBike*)veh)->PlaceOnRoadProperly();
            break;
    }
    {
        CVector q = {x, y, z};
        ClearSpaceForMissionEntity(&q, (CEntity*)veh);
    }
    Func_434e70_4367(veh);
    veh[0x3bb] = 0;
}

char CheckRouteNodesLoaded(char* v);         // 0x4239c0
void Func_436c40_438(char* v);               // 0x436c40
bool Func_434cd0_438(char* v);               // 0x434cd0
void Func_430be0_438(char* v, CVector* pos); // 0x430be0
void PathPositionAndSpeed_438(const CVector* a, const CVector* b, const CVector* da, const CVector* db, float t,
                              int time, CVector* pos, CVector* speed); // 0x43f0b0
void Func_434630_436(void* list, char* veh, float x1, float y1, float x2, float y2, float* speed,
                     float cruise); // 0x434630
void Func_42f300_436(void* list, char* veh, float x1, float y1, float x2, float y2,
                     float* speed, float cruise); // 0x42f300
extern char gRepeatSectors[];                     // 0xc2c5f0 (16x16 repeat sectors: vehicles, peds, objects lists)

float GetATanOfXY(float x, float y);
float SteeringAngleSpeedFactor_4238e0(float angle, float start, float end, float minimum); // 0x4238e0

static float WrapSteeringAngle_434(float angle) {
    const double halfTurn = 3.1415927410125732;
    const double fullTurn = 6.2831854820251465;
    while (angle < -halfTurn)
        angle = (float)(angle + fullTurn);
    while (angle > halfTurn)
        angle = (float)(angle - fullTurn);
    return angle;
}

static const float* SteeringBounds_428(char* entity) {
    return *(float**)(gModelInfos_42f[*(short*)(entity + 0x22)] + 0x14);
}

// The time interval in [0, 1] when a moving coordinate is inside one side of the footprint.
static void SweepTrafficSlab(float position, float velocity, float low, float high,
                             float& entry, float& exit) {
    entry = 0.0f;
    exit = 1.0f;
    if (position < low) {
        if (velocity > 0.0f) {
            entry = (low - position) / velocity;
            if (entry < 1.0f) {
                float farSide = entry + (high - low) / velocity;
                if (farSide < 1.0f)
                    exit = farSide;
                return;
            }
        }
        entry = 1.0f;
    } else if (position > high) {
        if (velocity < 0.0f) {
            entry = (high - position) / velocity;
            if (entry < 1.0f) {
                float farSide = entry - (high - low) / velocity;
                if (farSide < 1.0f)
                    exit = farSide;
                return;
            }
        }
        entry = 1.0f;
    } else if (velocity < 0.0f) {
        exit = (low - position) / velocity;
    } else if (velocity > 0.0f) {
        exit = (high - position) / velocity;
    }
}

// 0x427520
float TrafficCornerEntry_427520(char* moving, char* target, float dx, float dy,
                                const CVector* targetForward, const CVector* movingForward) {
    const CVector& a = *Pos_42f(moving);
    const CVector& b = *Pos_42f(target);
    const float* bounds = SteeringBounds_428(target);
    const float* movingBounds = SteeringBounds_428(moving);
    const float vx = dx * targetForward->y - dy * targetForward->x;
    const float vy = dx * targetForward->x + dy * targetForward->y;
    float earliest = 1.0f;
    const float relX = a.x - b.x;
    const float relY = a.y - b.y;
    for (int corner = 0; corner < 2; ++corner) {
        float width = corner == 0 ? movingBounds[3] : -movingBounds[3];
        float x = movingForward->x * movingBounds[4] + relX + movingForward->y * width;
        float y = relY + movingForward->y * movingBounds[4] - movingForward->x * width;
        float entryX, exitX, entryY, exitY;
        SweepTrafficSlab(targetForward->y * x - targetForward->x * y, vx, -bounds[3], bounds[3],
                         entryX, exitX);
        SweepTrafficSlab(targetForward->x * x + targetForward->y * y, vy, bounds[1], bounds[4],
                         entryY, exitY);
        float entry = entryY < entryX ? entryX : entryY;
        if (entry < exitX && entry < exitY && entry <= earliest)
            earliest = entry;
    }
    return earliest;
}

// 0x4278e0
float TrafficFrontEdgeCrossing_4278e0(char* moving, char* target, float dx, float dy,
                                      const CVector* targetForward, const CVector* movingForward) {
    const CVector& a = *Pos_42f(moving);
    const CVector& b = *Pos_42f(target);
    const float* bounds = SteeringBounds_428(target);
    const float* movingBounds = SteeringBounds_428(moving);
    const float edgeX = b.x + bounds[4] * targetForward->x;
    const float edgeY = b.y + bounds[4] * targetForward->y;
    const float edgeWidthX = bounds[3] * targetForward->y;
    const float edgeWidthY = bounds[3] * targetForward->x;
    const float rightX = edgeX + edgeWidthX;
    const float rightY = edgeY - edgeWidthY;
    const float leftX = edgeX - edgeWidthX;
    const float leftY = edgeY + edgeWidthY;
    float earliest = 1.0f;
    for (int corner = 0; corner < 4; ++corner) {
        // corner order and expression grouping as in the original's switch (case 0..3)
        float x, y;
        float fz = -movingBounds[1];
        switch (corner) {
            case 0:
                x = movingForward->y * movingBounds[3] + a.x + movingForward->x * movingBounds[4];
                y = movingForward->y * movingBounds[4] + a.y - movingForward->x * movingBounds[3];
                break;
            case 1:
                x = a.x + movingForward->x * movingBounds[4] - movingForward->y * movingBounds[3];
                y = movingForward->x * movingBounds[3] + movingForward->y * movingBounds[4] + a.y;
                break;
            case 2:
                x = movingForward->y * movingBounds[3] + (a.x - movingForward->x * fz);
                y = (a.y - movingForward->y * fz) - movingForward->x * movingBounds[3];
                break;
            default:
                x = (a.x - movingForward->x * fz) - movingForward->y * movingBounds[3];
                y = movingForward->x * movingBounds[3] + (a.y - movingForward->y * fz);
                break;
        }
        float before = (x - rightX) * targetForward->x + (y - rightY) * targetForward->y;
        float after = (x + dx - rightX) * targetForward->x + (y + dy - rightY) * targetForward->y;
        if (before > 0.0f && after < 0.0f) {
            float left = (leftX - x) * dy - dx * (leftY - y);
            float right = (rightX - x) * dy - dx * (rightY - y);
            if (left * right < 0.0f) {
                float time = before / (before - after);
                if (time <= earliest)
                    earliest = time;
            }
        }
    }
    return earliest;
}

static CVector TrafficForward2D(const CMatrix* matrix) {
    CVector forward = {matrix->up.x, matrix->up.y, 0.0f};
    volatile float lengthSquared = forward.x * forward.x + forward.y * forward.y;
    float length = (float)sqrt((double)lengthSquared);
    if (length == 0.0f) {
        forward.x = 1.0f;
    } else {
        forward.x /= length;
        forward.y /= length;
    }
    return forward;
}

// 0x42ef00
void Func_42ef00_434(char* other, char* vehicle, float* speed, float cruise) {
    CEntity* obstacle = (CEntity*)other;
    CEntity* car = (CEntity*)vehicle;
    CVector forward = TrafficForward2D(car->m_matrix);
    const CVector& a = *Pos_42f(other);
    const CVector& b = *Pos_42f(vehicle);
    if ((a.y - b.y) * forward.y + (a.x - b.x) * forward.x < 0.0)
        return;

    volatile float vx = (float)(60.0 * *(float*)(other + 0x44));
    volatile float vy = (float)(60.0 * *(float*)(other + 0x48));
    float cruiseX = cruise * forward.x;
    float cruiseY = cruise * forward.y;
    if (!obstacle->m_matrix) {
        obstacle->AllocateMatrix();
        obstacle->m_placement.UpdateMatrix(obstacle->m_matrix);
    }
    CVector obstacleForward = TrafficForward2D(obstacle->m_matrix);
    float dx = vx - cruiseX;
    float dy = vy - cruiseY;
    float time = TrafficFrontEdgeCrossing_4278e0(other, vehicle, dx, dy, &forward, &obstacleForward);
    float reverse = TrafficCornerEntry_427520(vehicle, other, -dx, -dy, &obstacleForward, &forward);
    if (reverse <= time)
        time = reverse;
    if (!(time > 0.0f))
        return;

    if (time < 1.5f) {
        vehicle[0x3db] |= 1;
        void** avoided = (void**)(vehicle + 0x420);
        *avoided = obstacle;
        obstacle->RegisterReference(avoided);
        if (time < 1.0 / cruise) {
            *speed = 0.0f;
        } else if (time < 3.0 / cruise) {
            *speed = *speed < 1.0f ? *speed : 1.0f;
        } else {
            time = (float)((time - 0.20000000298023224) * 0.7692307829856873);
            if (time < 0.0f)
                time = 0.0f;
            *speed = *speed < time * cruise ? *speed : time * cruise;
        }
    }

    if (!(time > 0.0f && time < 0.5f) || (other[0x36] & 7) != 2 || gTimeInMs_42f - *(unsigned*)(vehicle + 0x3b0) <= 15000 || gTimeInMs_42f - *(unsigned*)(other + 0x3b0) <= 15000)
        return;

    float dot = car->m_matrix->up.y * obstacle->GetMatrix()->up.y + car->m_matrix->up.x * obstacle->GetMatrix()->up.x;
    if (other != FindPlayerVehicle_42e(-1, false) && dot < -0.5f && (uintptr_t)vehicle < (uintptr_t)other) {
        float minimum = (float)(cruise * 0.20000000298023224);
        if (minimum < *speed)
            minimum = *speed;
        *speed = minimum;
        if ((vehicle[0x36] & 0xf8) == 0x10)
            SlowVehicleAtPathNode(car);
        vehicle[0x3b9] = 2;
        *(unsigned*)(vehicle + 0x3bc) = gTimeInMs_42f + 1000;
    }
}

struct SteeringFootprint_428 {
    CVector horizontalOrigin;
    CVector horizontalAxis;
    CVector verticalOrigin;
    CVector verticalAxis;
};

static SteeringFootprint_428 BuildSteeringFootprint_428(char* entity, float dx, float dy, bool obstacle) {
    SteeringFootprint_428 footprint;
    CMatrix* matrix = *(CMatrix**)(entity + 0x14);
    const float* bounds = SteeringBounds_428(entity);
    const double margin = 0.20000000298023224;
    float dotUp = dx * matrix->up.x + dy * matrix->up.y;
    float dotRight = dx * matrix->right.x + dy * matrix->right.y;
    bool minY = obstacle ? 0.0f <= dotUp : dotUp <= 0.0f;
    bool minX = obstacle ? 0.0f <= dotRight : dotRight <= 0.0f;
    CVector horizontalOrigin = {(float)(bounds[0] - margin),
                                (float)(minY ? bounds[1] - margin : bounds[4] + margin), 0.0f};
    CVector horizontalAxis = {(float)((bounds[3] + margin) - bounds[0] - margin), 0.0f, 0.0f};
    CVector verticalOrigin = {(float)(minX ? bounds[0] - margin : bounds[3] + margin),
                              (float)(bounds[1] - margin), 0.0f};
    CVector verticalAxis = {0.0f, (float)((bounds[4] + margin) - bounds[1] - margin), 0.0f};
    MultiplyMatrixWithVector(&footprint.horizontalOrigin, matrix, &horizontalOrigin);
    Multiply3x3_MV(&footprint.horizontalAxis, matrix, &horizontalAxis);
    MultiplyMatrixWithVector(&footprint.verticalOrigin, matrix, &verticalOrigin);
    Multiply3x3_MV(&footprint.verticalAxis, matrix, &verticalAxis);
    return footprint;
}

bool SteeringFootprintsIntersect_422c80(float heading, const CVector* originX, const CVector* axisX,
                                        const CVector* originY, const CVector* axisY, const CVector* obstacleOriginX, const CVector* obstacleAxisX,
                                        const CVector* obstacleOriginY, const CVector* obstacleAxisY, float vx, float vy, float speed,
                                        bool obstacleWider); // 0x422c80

// 0x427d40
void Func_427d40(char* obstacle, char* vehicle, float* left, float* right) {
    if (vehicle[0x3ba] == 3 && obstacle == FindPlayerVehicle_42e(-1, false))
        return;
    char mission = vehicle[0x3ba];
    char* target = *(char**)(vehicle + 0x41c);
    unsigned type = obstacle[0x36] & 7;
    if ((mission == 0x10 && obstacle == target) || (mission == 0x35 && (obstacle == target || (type == 2 && (obstacle[0x42b] & 8)))) || (mission == 0x37 && type == 3 && (*(unsigned*)(obstacle + 0x46c) & 0x100) && *(char**)(obstacle + 0x58c) == target))
        return;
    unsigned otherMission = (unsigned char)obstacle[0x3ba];
    if (0x1b <= otherMission && otherMission <= 0x20 && *(char**)(obstacle + 0x41c) == vehicle)
        return;
    float dx = Pos_42f(obstacle)->x - Pos_42f(vehicle)->x;
    float dy = Pos_42f(obstacle)->y - Pos_42f(vehicle)->y;
    CMatrix* matrix = *(CMatrix**)(vehicle + 0x14);
    if (!(0.0 <= dx * matrix->up.x + dy * matrix->up.y))
        return;
    SteeringFootprint_428 own = BuildSteeringFootprint_428(vehicle, dx, dy, false);
    SteeringFootprint_428 other = BuildSteeringFootprint_428(obstacle, dx, dy, true);
    bool obstacleWider = SteeringBounds_428(vehicle)[3] < SteeringBounds_428(obstacle)[3];
    float vx = *(float*)(vehicle + 0x44);
    float vy = *(float*)(vehicle + 0x48);
    float speed = sqrtf(vx * vx + vy * vy);
    vx = *(float*)(obstacle + 0x44);
    vy = *(float*)(obstacle + 0x48);
    const double fullTurn = 6.2831854820251465;
    const double step = 0.10471975803375244;
    for (int i = 0; i < 8; ++i) {
        if (!SteeringFootprintsIntersect_422c80(*left, &own.horizontalOrigin, &own.horizontalAxis,
                                                &own.verticalOrigin, &own.verticalAxis, &other.horizontalOrigin, &other.horizontalAxis,
                                                &other.verticalOrigin, &other.verticalAxis, vx, vy, speed, obstacleWider))
            break;
        *left = (float)(*left - step);
        if (*left < 0.0f)
            *left = (float)(*left + fullTurn);
    }
    for (int i = 0; i < 8; ++i) {
        if (!SteeringFootprintsIntersect_422c80(*right, &own.horizontalOrigin, &own.horizontalAxis,
                                                &own.verticalOrigin, &own.verticalAxis, &other.horizontalOrigin, &other.horizontalAxis,
                                                &other.verticalOrigin, &other.verticalAxis, vx, vy, speed, obstacleWider))
            break;
        *right = (float)(*right + step);
        if (fullTurn < *right)
            *right = (float)(*right - fullTurn);
    }
}

static void WidenObstacleAngles_428(float heading, float halfArc, float* left, float* right) {
    const double halfTurn = 3.1415927410125732;
    const double fullTurn = 6.2831854820251465;
    if (fabsf(WrapSteeringAngle_434(heading - *left)) < halfArc) {
        *left = heading - halfArc;
        while (*left < -halfTurn)
            *left = (float)(*left + fullTurn);
    }
    if (fabsf(WrapSteeringAngle_434(heading - *right)) < halfArc) {
        *right = heading + halfArc;
        while (*right > halfTurn)
            *right = (float)(*right - fullTurn);
    }
}

// 0x428310
void Func_428310(char* obstacle, char* vehicle, float* left, float* right) {
    if ((vehicle[0x3ba] == 3 && obstacle == FindPlayerPed(-1)) || (vehicle[0x3ba] == 0x37 && obstacle == *(char**)(vehicle + 0x41c)))
        return;
    const CVector* origin = Pos_42f(vehicle);
    const CVector* position = Pos_42f(obstacle);
    float dx = position->x - origin->x;
    float dy = position->y - origin->y;
    float heading = GetATanOfXY(dx, dy);
    float distance = sqrtf(dx * dx + dy * dy);
    if (distance >= 1.0f) {
        float width = (float)(SteeringBounds_428(vehicle)[3] * 2.4000000953674316 + 0.800000011920929);
        WidenObstacleAngles_428(heading, (float)(width / distance * 0.5), left, right);
    }
}

extern unsigned short g_93fd7c; // 0x93fd7c
extern unsigned short g_93fda0; // 0x93fda0
extern unsigned short g_93fda4; // 0x93fda4
extern unsigned short g_93fda8; // 0x93fda8
extern unsigned short g_93fdac; // 0x93fdac

// the obstacle's matrix, allocated on first use (the original re-reads it at every access)
static CMatrix* ObstacleMatrix_428(char* obstacle) {
    CMatrix*& matrix = *(CMatrix**)(obstacle + 0x14);
    if (!matrix) {
        ((CPlaceable*)obstacle)->AllocateMatrix();
        ((CObstacleTransform_42f*)(obstacle + 4))->UpdateMatrix(matrix);
    }
    return matrix;
}

// 0x428560
void Func_428560(char* obstacle, char* vehicle, float* left, float* right) {
    int model = *(short*)(obstacle + 0x22);
    float rightOffset;
    float forwardOffset;
    if (model == g_93fd7c) {
        rightOffset = 2.957f;
        forwardOffset = 0.147f;
    } else if (model == g_93fda0) {
        rightOffset = 0.744f;
        forwardOffset = 0.0f;
    } else if (model == g_93fda4) {
        rightOffset = 0.043f;
        forwardOffset = 0.0f;
    } else if (model == g_93fda8) {
        rightOffset = 1.143f;
        forwardOffset = 0.145f;
    } else if (model == g_93fdac) {
        rightOffset = 0.0f;
        forwardOffset = -0.048f;
    } else {
        if (!((CUnk_422467*)gModelInfos_42f[model])->Func_4224b0())
            return;
        rightOffset = 0.0f;
        forwardOffset = 0.0f;
    }
    CVector position = *Pos_42f(obstacle);
    position.x += ObstacleMatrix_428(obstacle)->right.x * rightOffset + ObstacleMatrix_428(obstacle)->up.x * forwardOffset;
    position.y += ObstacleMatrix_428(obstacle)->right.y * rightOffset + ObstacleMatrix_428(obstacle)->up.y * forwardOffset;
    const CVector* origin = Pos_42f(vehicle);
    float dx = position.x - origin->x;
    float dy = position.y - origin->y;
    float heading = GetATanOfXY(dx, dy);
    float width = (float)(SteeringBounds_428(vehicle)[3] * 2.4000000953674316 + 0.30000001192092896);
    float distance = sqrtf(dx * dx + dy * dy);
    WidenObstacleAngles_428(heading, (float)(width / distance * 0.5), left, right);
}

// Find the boundaries of the clear heading interval around the preferred heading.
// 0x4347f0
float AvoidSteeringObstacles_4347f0(char* vehicleParam, char* ignore, float heading, float currentHeading, float scale) {
    // the vehicle parameter's slot is reused for the radius (vehicle is kept in a register)
    char* vehicle = vehicleParam;
    float& radius = *(float*)&vehicleParam;
    radius = *(float*)(vehicle + 0x44) * *(float*)(vehicle + 0x44) + *(float*)(vehicle + 0x48) * *(float*)(vehicle + 0x48);
    radius = (float)sqrt(radius);
    radius = radius / 0.4000000059604645f + 1.0f;
    if (!(radius < 2.0f))
        radius = 2.0f;
    radius = (float)(radius * 12.0 * scale);

    const CVector* position = Pos_42f(vehicle);
    float x1 = position->x - radius;
    float y1 = position->y - radius;
    float x2 = position->x + radius;
    float y2 = position->y + radius;
    int minX = (int)floor((float)(x1 / 50.0 + 60.0));
    int minY = (int)floor((float)(y1 / 50.0 + 60.0));
    int maxX = (int)floor((float)(x2 / 50.0 + 60.0));
    int maxY = (int)floor((float)(y2 / 50.0 + 60.0));
    if (minX < 0)
        minX = 0;
    if (minY < 0)
        minY = 0;
    if (maxX > 119)
        maxX = 119;
    if (maxY > 119)
        maxY = 119;

    if (gScanCode < 0xffff)
        ++gScanCode;
    else {
        ClearScanCodes();
        gScanCode = 1;
    }

    float left = heading;
    float right = heading;
    float prevLeft = -9999.9f;
    float prevRight = -9999.9f;
    while (left != prevLeft || right != prevRight) {
        prevLeft = left;
        prevRight = right;
        for (int y = minY; y <= maxY; ++y) {
            for (int x = minX; x <= maxX; ++x) {
                CPtrNode_42f** sector = (CPtrNode_42f**)(gRepeatSectors + ((x & 15) + (y & 15) * 16) * 12);
                ScanSteeringVehicles_42f(sector, vehicle, ignore, x1, y1, x2, y2, &left, &right);
                if (vehicle[0x3b9] != 6)
                    ScanSteeringPeds_42f(sector + 1, vehicle, ignore, x1, y1, x2, y2, &left, &right);
                ScanSteeringObjects_42f(sector + 2, vehicle, x1, y1, x2, y2, &left, &right);
                ScanSteeringVehicles_42f(sector, vehicle, ignore, x1, y1, x2, y2, &left, &right);
            }
        }
    }

    float middle = WrapSteeringAngle_434((float)(WrapSteeringAngle_434(currentHeading - heading) * 0.5 + heading));
    float leftError = fabsf(WrapSteeringAngle_434(left - middle));
    float rightError = fabsf(WrapSteeringAngle_434(right - middle));
    if (1.5707963705062866 < leftError && 1.5707963705062866 < rightError)
        return middle;
    if (0.07999999821186066 <= fabsf(leftError - rightError) && leftError < rightError)
        return left;
    return right;
}

// 0x435500
void SteerTowardDestination_435500(char* vehicle, char* ignore, float x, float y,
                                   float* steer, float* gas, float* brake, char* handbrake) {
    *handbrake = 0;
    CMatrix* matrix = *(CMatrix**)(vehicle + 0x14);
    float forwardX = matrix->up.x;
    float forwardY = matrix->up.y;
    float forwardSq = forwardX * forwardX + forwardY * forwardY;
    float forwardMagnitude = (float)sqrt(forwardSq);
    if (forwardMagnitude == 0.0f) {
        forwardX = 1.0f;
    } else {
        forwardX /= forwardMagnitude;
        forwardY /= forwardMagnitude;
    }
    const CVector* position = Pos_42f(vehicle);
    float wantedHeading = GetATanOfXY(x - position->x, y - position->y);
    float heading = GetATanOfXY(forwardX, forwardY);
    char mode = vehicle[0x3b9];
    if (mode == 2 || mode == 5 || mode == 6)
        wantedHeading = AvoidSteeringObstacles_4347f0(vehicle, ignore, wantedHeading, heading, 1.0f);
    float steering = WrapSteeringAngle_434(wantedHeading - heading);
    CVector& velocity = *(CVector*)(vehicle + 0x44);
    if (0.3f < (float)sqrt(velocity.MagnitudeSqrInline()) && 0.7f < fabsf(steering))
        *handbrake = 1;
    float limit = Func_429a70_41e(vehicle);
    if (steering < -limit)
        steering = -limit;
    if (limit < steering)
        steering = limit;

    position = Pos_42f(vehicle);
    wantedHeading = GetATanOfXY(x - position->x, y - position->y);
    float headingSpeed = SteeringAngleSpeedFactor_4238e0(wantedHeading - heading, 0.4f, 1.2f, 0.4f);
    float speed = (float)(sqrtf(velocity.MagnitudeSqrInline()) * 60.0);
    float speedError = (unsigned char)vehicle[0x3d0] * headingSpeed - speed;
    *brake = 0.0f;
    if (speedError <= 0.0f) {
        *gas = 0.0f;
        float force = (float)(-speedError / 20.0);
        *brake = force < 0.5f ? force : 0.5f;
    } else {
        float force = (float)(speedError / 10.0);
        *gas = 25.0 <= speed || 1.0f < force ? 1.0f : force;
        if (*(int*)(vehicle + 0x594) == 10 && 3.0f < speedError && ((CBmx*)vehicle)->m_fControlPedaling <= 0.0f)
            ((CBmx*)vehicle)->m_fControlPedaling = 10.0f;
    }
    *steer = steering;
}
// the speed the vehicle wants: its cruise speed (+0x3d0 x +0x3d4) slowed for the vehicles (not mission 6),
// peds and objects within 14 m; missions 2 / 3 / 5 skip that, others than 0 / 4 average it with the cruise
// 0x4368f0
float Func_4368f0(char* v) {
    char m = v[0x3b9];
    if (m == 2 || m == 3 || m == 5)
        return (unsigned char)v[0x3d0] * *(float*)(v + 0x3d4);
    float r = 14.0f;
    float x1 = Pos_42f(v)->x - r, x2 = Pos_42f(v)->x + r, y1 = Pos_42f(v)->y - r, y2 = r + Pos_42f(v)->y;
    int sx1 = (int)(float)floor((float)(x1 / 50.0 + 60.0));
    int sy1 = (int)(float)floor((float)(y1 / 50.0 + 60.0));
    sx1 = sx1 <= 0 ? 0 : sx1;
    sy1 = sy1 <= 0 ? 0 : sy1;
    int sx2 = (int)(float)floor((float)(x2 / 50.0 + 60.0));
    if (sx2 >= 0x77)
        sx2 = 0x77;
    int sy2 = (int)(float)floor((float)(y2 / 50.0 + 60.0));
    if (sy2 >= 0x77)
        sy2 = 0x77;
    if (gScanCode < 0xffff)
        gScanCode++;
    else {
        ClearScanCodes();
        gScanCode = 1;
    }
    float speed = (unsigned char)v[0x3d0] * *(float*)(v + 0x3d4);
    for (int y = sy1; y <= sy2; y++)
        for (int x = sx1; x <= sx2; x++) {
            char* s = gRepeatSectors + ((x & 0xf) + (y & 0xf) * 16) * 0xc;
            if (v[0x3b9] != 6)
                Func_434630_436(s, v, x1, y1, x2, y2, &speed,
                                (unsigned char)v[0x3d0] * *(float*)(v + 0x3d4));
            SlowCarDownForPeds(s + 4, v, x1, y1, x2, y2, &speed,
                               (unsigned char)v[0x3d0] * *(float*)(v + 0x3d4));
            Func_42f300_436(s + 8, v, x1, y1, x2, y2, &speed,
                            (unsigned char)v[0x3d0] * *(float*)(v + 0x3d4));
        }
    v[0x429] |= 0x20;
    if (v[0x3b9] != 0 && v[0x3b9] != 4)
        return ((unsigned char)v[0x3d0] * *(float*)(v + 0x3d4) + speed) * 0.5f;
    return speed;
}

char Func_4a3b60(char* v, char force); // 0x4a3b60
char Func_4a38e0(char* v);             // 0x4a38e0
void Func_41cf00_436(char* v);         // 0x41cf00
extern unsigned gFrameCounter_436;     // 0xc0fd40
extern float gTimeStep;                // 0xc0fd50
// every 4 frames the wanted speed (+0x3cc: 0 at lights / 0x4a38e0), then the cruise speed (+0x3c8) eases to
// it (up 0.05, down 0.7 per time step; below 0.1 straight to 0)
// 0x436c40
void Func_436c40(char* v) {
    if (((*(unsigned short*)(v + 0x20) + gFrameCounter_436) & 3) == 0) {
        if (Func_4a3b60(v, 0) || Func_4a38e0(v)) {
            Func_41cf00_436(v);
            *(float*)(v + 0x3cc) = 0.0f;
        } else
            *(float*)(v + 0x3cc) = Func_4368f0(v);
    }
    float want = *(float*)(v + 0x3cc);
    if (want >= *(float*)(v + 0x3c8)) {
        if (want > *(float*)(v + 0x3c8)) {
            float s = (float)(gTimeStep * 0.05000000074505806 + *(float*)(v + 0x3c8));
            ((CAutoPilot*)(v + 0x390))->ModifySpeed(s < want ? s : want);
        }
    } else if (*(float*)(v + 0x3c8) != 0.0f) {
        if (0.10000000149011612 <= *(float*)(v + 0x3c8)) {
            float s = (float)(*(float*)(v + 0x3c8) - gTimeStep * 0.699999988079071);
            ((CAutoPilot*)(v + 0x390))->ModifySpeed(want < s ? s : want);
        } else if (*(float*)(v + 0x3c8) != 0.0f)
            ((CAutoPilot*)(v + 0x390))->ModifySpeed(0.0f);
    }
}

static CVector RouteLinkDirection_436(char* link, signed char direction) {
    CVector result = {
        (float)((signed char)link[8] * 0.009999999776482582 * direction),
        (float)((signed char)link[9] * 0.009999999776482582 * direction), 0.0f};
    return result;
}

static float RouteLaneOffset_436(char* link, signed char lane) {
    return (float)((lane + ((CCarPathLink*)link)->OneWayLaneOffset()) * 5.400000095367432);
}

static CVector RouteLanePosition_436(char* link, const CVector& direction, float offset) {
    CVector result = {
        (float)(*(short*)link * 0.125 + direction.y * offset),
        (float)(*(short*)(link + 2) * 0.125 - direction.x * offset), 0.0f};
    return result;
}

// 0x436da0
void SteerAlongPath_436da0(CVehicle* vehicle, float* steer, float* gas, float* brake, char* handbrake) {
    char* v = (char*)vehicle;
    if (CheckRouteNodesLoaded(v))
        return;

    CMatrix* matrix = (*(CMatrix**)&vehicle->m_matrix);
    float forwardX = matrix->up.x;
    float forwardY = matrix->up.y;
    float forwardMagnitude = sqrtf(forwardX * forwardX + forwardY * forwardY);
    if (forwardMagnitude == 0.0f) {
        forwardX = 1.0f;
    } else {
        forwardX /= forwardMagnitude;
        forwardY /= forwardMagnitude;
    }

    unsigned short& currentLink = vehicle->m_autoPilot.m_nCurrentPathNodeInfo;
    unsigned short& nextLink = vehicle->m_autoPilot.m_nNextPathNodeInfo;
    if (!gPathNodes_42f[currentLink >> 10] || !gPathNodes_42f[nextLink >> 10]) {
        *brake = 1.0f;
        *gas = *steer = 0.0f;
        *handbrake = 0;
        return;
    }
    char* current = CarLink_42f(currentLink);
    char* next = CarLink_42f(nextLink);
    CVector currentDirection = RouteLinkDirection_436(current, v[0x3b5]);
    CVector nextDirection = RouteLinkDirection_436(next, v[0x3b6]);
    float laneOffset = RouteLaneOffset_436(current, v[0x3b7]);
    float nextOffset = RouteLaneOffset_436(next, v[0x3b8]);
    if (vehicle->m_nVehicleSubType == 10) {
        laneOffset = (float)(laneOffset + 1.4580000638961792);
        nextOffset = (float)(nextOffset + 1.4580000638961792);
    }

    CVector target = RouteLanePosition_436(current, currentDirection, laneOffset);
    CVector nextTarget = RouteLanePosition_436(next, nextDirection, nextOffset);
    float x = Pos_42f(v)->x - target.x;
    float y = Pos_42f(v)->y - target.y;
    float distance = sqrtf(x * x + y * y);
    float nextX = nextTarget.x - target.x;
    float nextY = nextTarget.y - target.y;
    float linkDistance = sqrtf(nextX * nextX + nextY * nextY);
    float dot = nextX * x + nextY * y;
    if (!(5.0f <= distance && (dot <= 0.0f || 8.0f <= distance) && dot / (linkDistance * distance) <= 0.699999988079071 && currentLink != nextLink)) {
        if (Func_434cd0(v)) {
            CVector destination;
            bool direct = true;
            switch (v[0x3ba]) {
                case 2:
                case 4:
                case 0x2b:
                    ++v[0x3ba];
                    FindPlayerCoors_560ce0(&destination, -1);
                    break;
                case 8:
                case 0xc:
                    ++v[0x3ba];
                    destination = vehicle->m_autoPilot.m_vecDestinationCoors;
                    break;
                case 0xf:
                case 0x11:
                    ++v[0x3ba];
                    destination = *Pos_42f((*(char**)&vehicle->m_autoPilot.m_TargetEntity));
                    break;
                case 0x41:
                case 0x42:
                case 0x43:
                case 0x44:
                    v[0x3ba] -= 0x24;
                    destination = *Pos_42f((*(char**)&vehicle->m_autoPilot.m_TargetEntity));
                    break;
                default:
                    direct = false;
                    break;
            }
            if (direct) {
                SteerTowardDestination_435500(v, 0, destination.x, destination.y, steer, gas, brake, handbrake);
                return;
            }
        }
        if (!gPathNodes_42f[currentLink >> 10] || !gPathNodes_42f[nextLink >> 10]) {
            *brake = 1.0f;
            *gas = *steer = 0.0f;
            *handbrake = 0;
            return;
        }
        current = CarLink_42f(currentLink);
        next = CarLink_42f(nextLink);
        laneOffset = RouteLaneOffset_436(current, v[0x3b7]);
        target = RouteLanePosition_436(current, currentDirection, laneOffset);
        x = target.x - Pos_42f(v)->x;
        y = target.y - Pos_42f(v)->y;
        distance = sqrtf(x * x + y * y);
        currentDirection = RouteLinkDirection_436(current, v[0x3b5]);
        nextDirection = RouteLinkDirection_436(next, v[0x3b6]);
    }

    target = RouteLanePosition_436(current, currentDirection, laneOffset);
    if (distance <= 40.0f) {
        target.x = (float)(target.x - distance * currentDirection.x * 0.3499999940395355);
        target.y = (float)(target.y - distance * currentDirection.y * 0.3499999940395355);
    }
    float wantedHeading = GetATanOfXY(target.x - Pos_42f(v)->x, target.y - Pos_42f(v)->y);
    float heading = GetATanOfXY(forwardX, forwardY);
    char mode = v[0x3b9];
    if (mode == 2 || mode == 5 || mode == 6)
        wantedHeading = AvoidSteeringObstacles_4347f0(v, 0, wantedHeading, heading, 1.0f);
    float steering = WrapSteeringAngle_434(wantedHeading - heading);
    float steeringLimit = Func_429a70_41e(v);
    if (steering < -steeringLimit)
        steering = -steeringLimit;
    if (steeringLimit < steering)
        steering = steeringLimit;
    matrix = (*(CMatrix**)&vehicle->m_matrix);
    float speed = (float)(DotProduct_42f((CVector*)(v + 0x44), &matrix->up) * 60.0);
    float cruise = (unsigned char)v[0x3d0];
    float trafficSpeed = 1.0f;
    mode = v[0x3b9];
    if (mode == 0 || mode == 1 || mode == 4 || mode == 6)
        trafficSpeed = Func_4368f0(v) / cruise;
    if (((mode == 0 || mode == 1 || mode == 5 || mode == 6) && Func_4a3b60(v, 0))) {
        Func_41cf00_436(v);
        trafficSpeed = 0.0f;
    }
    if (Func_4a38e0(v)) {
        Func_41cf00_436(v);
        trafficSpeed = 0.0f;
    }

    laneOffset = RouteLaneOffset_436(CarLink_42f(currentLink), v[0x3b7]);
    target = RouteLanePosition_436(CarLink_42f(currentLink), currentDirection, laneOffset);
    wantedHeading = GetATanOfXY(target.x - Pos_42f(v)->x, target.y - Pos_42f(v)->y);
    float headingSpeed = SteeringAngleSpeedFactor_4238e0(wantedHeading - heading, 0.4f, 1.2f, 0.4f);
    float currentDirectionHeading = GetATanOfXY(currentDirection.x, currentDirection.y);
    float nextDirectionHeading = GetATanOfXY(nextDirection.x, nextDirection.y);
    float turnSpeed = SteeringAngleSpeedFactor_4238e0(currentDirectionHeading - nextDirectionHeading, 0.1f, 1.2f, 0.4f);
    if (40.0f < distance || (unsigned char)v[0x3d0] < 12)
        turnSpeed = 1.0f;
    else
        turnSpeed = (float)(1.0 - (1.0 - turnSpeed) * (1.0 - distance / 40.0));
    if (turnSpeed < headingSpeed)
        headingSpeed = turnSpeed;
    if (trafficSpeed <= headingSpeed)
        headingSpeed = trafficSpeed;

    float wantedSpeed = (unsigned char)v[0x3d0] * headingSpeed;
    float speedError = wantedSpeed - speed;
    *brake = 0.0f;
    if (wantedSpeed < 0.05000000074505806 && speedError < 0.029999999329447746) {
        *gas = 0.0f;
        *brake = 1.0f;
    } else if (speedError <= 0.0f) {
        *gas = 0.0f;
        float force = (float)(-speedError / 12.0);
        *brake = force < 0.5f ? force : 0.5f;
    } else {
        float force = (float)(speedError * (2.0f <= speed ? 0.125 : 0.25));
        *gas = force < 1.0f ? force : 1.0f;
        if (vehicle->m_nVehicleSubType == 10 && 3.0f < speedError && ((CBmx*)v)->m_fControlPedaling <= 0.0f)
            ((CBmx*)v)->m_fControlPedaling = 10.0f;
    }
    *steer = steering;
    *handbrake = 0;
    if ((v[0x3ba] == 8 || v[0x3ba] == 0xc) && v[0x3bb] == 0) {
        const CVector* position = Pos_42f(v);
        const CVector* destination = (CVector*)(v + 0x3ec);
        CVector difference = {position->x - destination->x, position->y - destination->y, position->z - destination->z};
        float remaining = difference.Magnitude();
        if (remaining < 8.0f && fabsf(DotProduct_42f(position, &matrix->up)) / remaining < 0.20000000298023224) {
            v[0x3bb] = 3;
            (*(unsigned int*)&vehicle->m_autoPilot.m_nTempActionTime) = gTimeInMs_42f + 2000;
        }
    }
}

// a vehicle on rails along its autopilot route: stops for temp actions 1 / 0x18 (until +0x3bc) and 12,
// else moves on at the node time, places itself on the curve between the two car path links (lane
// offsets, a per-vehicle wobble in the directions) and takes its speed
// 0x438c50
void MoveSimpleBike(char* v) {
    CheckRouteNodesLoaded(v);
    if (v[0x3dc] & 1)
        return;
    char ta = v[0x3bb];
    switch (ta) {
        case 1:
        case 0x18: {
            CVector zero = {0.0f, 0.0f, 0.0f};
            *(CVector*)(v + 0x44) = zero;
            ((CAutoPilot*)(v + 0x390))->ModifySpeed(0.0f);
            if (*(unsigned*)(v + 0x3bc) < gTimeInMs_42f) {
                v[0x3bb] = 0;
                *(unsigned*)(v + 0x3ac) = gTimeInMs_42f;
                *(unsigned*)(v + 0x3b0) = gTimeInMs_42f;
            }
            return;
        }
        case 12: {
            CVector zero = {0.0f, 0.0f, 0.0f};
            *(CVector*)(v + 0x44) = zero;
            ((CAutoPilot*)(v + 0x390))->ModifySpeed(0.0f);
            return;
        }
    }
    Func_436c40_438(v);
    int end = *(int*)(v + 0x39c);
    end += *(int*)(v + 0x3a0);
    if ((__int64)gTimeInMs_42f >= (__int64)end)
        Func_434cd0_438(v);
    if ((v[0x36] & 0xf8) == 0x18)
        return;
    float t = (float)(gTimeInMs_42f - *(unsigned*)(v + 0x39c)) / (float)*(int*)(v + 0x3a0);
    char* la = CarLink_42f(*(unsigned short*)(v + 0x3a4));
    char* lb = CarLink_42f(*(unsigned short*)(v + 0x3a6));
    float k = (float)0.009999999776482582;
    float dxA = la[8] * k * v[0x3b5], dyA = la[9] * k * v[0x3b5];
    float dxB = lb[8] * k * v[0x3b6], dyB = v[0x3b6] * lb[9] * k;
    float offA = (float)((v[0x3b7] + ((CCarPathLink*)la)->OneWayLaneOffset()) * 5.400000095367432);
    float offB = (float)((v[0x3b8] + ((CCarPathLink*)lb)->OneWayLaneOffset()) * 5.400000095367432);
    if (*(int*)(v + 0x594) == 10) {
        offA += 1.4580000638961792f;
        offB += 1.4580000638961792f;
    }
    unsigned seed = *(unsigned short*)(v + 0x20);
    float w = (float)0.008999999612569809;
    unsigned short a4 = *(unsigned short*)(v + 0x3a4), a6 = *(unsigned short*)(v + 0x3a6);
    CVector da, db;
    da.x = (int)((seed + a4 & 7) - 3) * w + dxA;
    da.y = (int)(((a4 + seed) >> 3 & 7) - 3) * w + dyA;
    da.z = 0.0f;
    db.x = (int)((a6 + seed & 7) - 3) * w + dxB;
    db.y = w * (int)(((a6 + seed) >> 3 & 7) - 3) + dyB;
    db.z = 0.0f;
    da.Normalise();
    db.Normalise();
    CVector pb, pa;
    pb.x = offB * dyB + *(short*)lb * 0.125f;
    pb.y = *(short*)(lb + 2) * 0.125f - dxB * offB;
    pb.z = 0.0f;
    pa.x = offA * dyA + *(short*)la * 0.125f;
    pa.y = *(short*)(la + 2) * 0.125f - dxA * offA;
    pa.z = 0.0f;
    CVector pos, speed;
    PathPositionAndSpeed_438(&pa, &pb, &da, &db, t, *(int*)(v + 0x3a0), &pos, &speed);
    pos.z = 15.0f;
    Func_430be0_438(v, &pos);
    float s = (float)0.01666666753590107;
    speed.x *= s;
    speed.y *= s;
    speed.z *= s;
    if (*(short*)(v + 0x3a4) == *(short*)(v + 0x3a6))
        return;
    *(CVector*)(v + 0x44) = speed;
}

int BulkCall_560da0(unsigned int, char);    // 0x560da0
unsigned int BulkCall_560ee0(unsigned int); // 0x560ee0
void BulkCall_42b4a0(int);                  // 0x42b4a0

// 0x431280
void Func_431280(int param_1) {
    unsigned int v;
    if (BulkCall_560da0(0xffffffff, 0) != 0)
        v = BulkCall_560da0(0xffffffff, 0);
    else
        v = BulkCall_560ee0(0xffffffff);
    *(unsigned int*)(param_1 + 0x41c) = v;
    BulkCall_42b4a0(param_1);
}

class CCastBulkCall_70b040 {
public:
    int Call(); // 0x70b040
};
extern double gCastDraft_8a1d38;                   // 0x8a1d38
extern double gCastDraft_8a1fa8;                   // 0x8a1fa8
extern float gCastDraft_8a2444;                    // 0x8a2444
float CastBulkCall_54cbd0(float, float);           // 0x54cbd0
void* CastBulkCall_560ce0(unsigned int*, int);     // 0x560ce0
void* CastBulkCall_560d60(int);                    // 0x560d60
void* CastBulkCall_560da0(int, bool);              // 0x560da0
void CastBulkCall_424610(int);                     // 0x424610
void CastBulkCall_42aeb0(int, int);                // 0x42aeb0
void CastBulkCall_42b0f0(int, int);                // 0x42b0f0
void CastBulkCall_42b1d0(int, int);                // 0x42b1d0
void CastBulkCall_42b6c0(int, float, float, char); // 0x42b6c0

// 0x42b390
void Func_42b390(int param_1) {
    CVector* speed = FindPlayerSpeed(-1);
    CVector d;
    d.x = speed->x * gCastDraft_8a1d38;
    d.y = speed->y * gCastDraft_8a1d38;
    d.z = gCastDraft_8a1d38 * speed->z;
    CVector tmp;
    CVector* pc = FindPlayerCoors_560ce0(&tmp, -1);
    CVector p;
    p.x = pc->x + d.x;
    p.y = pc->y + d.y;
    p.z = pc->z + d.z;
    int mat = *(int*)(param_1 + 0x14);
    CVector* pos = mat ? (CVector*)(mat + 0x30) : (CVector*)(param_1 + 4);
    *(float*)(param_1 + 0x9b4) = CastBulkCall_54cbd0(p.x - pos->x, p.y - pos->y);
    *(float*)(param_1 + 0x9a8) = p.z;
    CastBulkCall_424610(param_1);
    void* pvVar3 = CastBulkCall_560da0(-1, false);
    if (pvVar3 != 0) {
        pvVar3 = CastBulkCall_560da0(-1, false);
        if (((CCastBulkCall_70b040*)(pvVar3))->Call() == 5) {
            pvVar3 = CastBulkCall_560da0(-1, false);
            CastBulkCall_42aeb0(param_1, (intptr_t)pvVar3);
        }
    }
    pvVar3 = CastBulkCall_560da0(-1, false);
    CastBulkCall_42b0f0(param_1, (intptr_t)pvVar3);
    pvVar3 = CastBulkCall_560da0(-1, false);
    CastBulkCall_42b1d0(param_1, (intptr_t)pvVar3);
}

// 0x42ca30
void Func_42ca30(int param_1) {
    int iVar1;
    int iVar2;
    float* pfVar3;
    void* pvVar4;
    float* pfVar5;
    long double fVar6;
    unsigned char local_c[12];
    unsigned char local_18[12];

    iVar2 = param_1;
    iVar1 = *(int*)(param_1 + 0x14);
    pfVar5 = (float*)(iVar1 + 0x30);
    if (iVar1 == 0) {
        pfVar5 = (float*)(iVar2 + 4);
    }
    if (iVar1 == 0) {
        param_1 = iVar2 + 4;
    } else {
        param_1 = iVar1 + 0x30;
    }
    pfVar3 = reinterpret_cast<float*>(CastBulkCall_560ce0((unsigned int*)(local_c), (int)(-1)));
    pvVar4 = CastBulkCall_560ce0((unsigned int*)(local_18), (int)(-1));
    fVar6 = (long double)CastBulkCall_54cbd0((float)(*pfVar3 - *pfVar5), (float)(*(float*)((intptr_t)pvVar4 + 4) - *(float*)(param_1 + 4)));
    CastBulkCall_42b6c0(iVar2, (float)(fVar6 + (long double)gCastDraft_8a1fa8), (float)(gCastDraft_8a2444), (char)('\0'));
    return;
}

// --- Rough first drafts for 30 unstarted functions in unit_427520 ---

extern CPathFind_427520 gPathFind_427520;      // 0x9e6a90
extern char* gPathNodes_427520[];              // 0x9e7294
extern char* gCarPathLinks_427520[];           // 0x9e73b4
extern unsigned* gPathLinks_427520[];          // 0x9e74d4
extern unsigned short* gPathCarLinks_427520[]; // 0x9e7834
extern char* gModelInfos_427520[];             // 0xb12818
extern unsigned gTimeInMs_427520;              // 0xc0fd74
extern unsigned gPrevTimeInMs_427520;          // 0xc0fd6c
extern float gTimeStep_427520;                 // 0xc0fd50
extern unsigned char gCurrentPlayer_427520;    // 0xc100bc
extern short gMissionFlag_d0d064;              // 0xd0d064
extern unsigned gForbiddenNode_914840;         // 0x914840
extern char gStreamingInfo_95c8b0[];           // 0x95c8b0
extern int gNumAmbulances_9e0be8;              // 0x9e0be8
extern int gNumFiretrucks_9e0bec;              // 0x9e0bec
extern float g_c98fa8;                         // 0xc98fa8
extern char gPlaybackPaused_9f50d0[];          // 0x9f50d0
extern float gPlaybackSpeed_9f5100[];          // 0x9f5100
extern unsigned gPlaybackSize_9f5180[];        // 0x9f5180
extern unsigned gPlaybackOffset_9f51c0[];      // 0x9f51c0
extern int gPlaybackBuf_9f5200[];              // 0x9f5200
extern void* gVtbl_CEventAcquaintancePedHate;  // 0x8a2194 the CEventAcquaintancePedHate vtable
extern void* gVtbl_CTaskComplexLeaveAnyCar;    // 0x8b6c00

// .rdata float/double constants
extern double gDbl_8a17c8; // 0x8a17c8
extern float gFlt_8a1bc4;  // 0x8a1bc4
extern float gFlt_8a1bf8;  // 0x8a1bf8
extern double gDbl_8a1cf0; // 0x8a1cf0
extern double gDbl_8a1cf8; // 0x8a1cf8
extern double gDbl_8a1d08; // 0x8a1d08
extern double gDbl_8a1d10; // 0x8a1d10
extern double gDbl_8a1d30; // 0x8a1d30
extern double gDbl_8a1d38; // 0x8a1d38
extern float gFlt_8a1d40;  // 0x8a1d40
extern float gFlt_8a1d44;  // 0x8a1d44
extern double gDbl_8a1d48; // 0x8a1d48
extern double gDbl_8a1d50; // 0x8a1d50
extern double gDbl_8a1d60; // 0x8a1d60
extern double gDbl_8a1dc0; // 0x8a1dc0
extern float gFlt_8a1dc8;  // 0x8a1dc8
extern double gDbl_8a1dd0; // 0x8a1dd0
extern double gDbl_8a1dd8; // 0x8a1dd8
extern double gDbl_8a1de8; // 0x8a1de8
extern double gDbl_8a1df8; // 0x8a1df8
extern double gDbl_8a1e08; // 0x8a1e08
extern float gFlt_8a1e10;  // 0x8a1e10
extern float gFlt_8a1e20;  // 0x8a1e20
extern double gDbl_8a1e28; // 0x8a1e28
extern double gDbl_8a1ed8; // 0x8a1ed8
extern double gDbl_8a1ee8; // 0x8a1ee8
extern double gDbl_8a1ef0; // 0x8a1ef0
extern float gFlt_8a1efc;  // 0x8a1efc
extern double gDbl_8a1f20; // 0x8a1f20
extern double gDbl_8a1f28; // 0x8a1f28
extern float gFlt_8a1f30;  // 0x8a1f30
extern float gFlt_8a1f38;  // 0x8a1f38
extern float gFlt_8a1f3c;  // 0x8a1f3c
extern float gFlt_8a1f58;  // 0x8a1f58
extern double gDbl_8a1f60; // 0x8a1f60
extern double gDbl_8a1f68; // 0x8a1f68
extern double gDbl_8a1f70; // 0x8a1f70
extern float gFlt_8a1f7c;  // 0x8a1f7c
extern float gFlt_8a1f80;  // 0x8a1f80
extern float gFlt_8a1f90;  // 0x8a1f90
extern double gDbl_8a1fa8; // 0x8a1fa8
extern double gDbl_8a1fb0; // 0x8a1fb0
extern double gDbl_8a1fb8; // 0x8a1fb8
extern double gDbl_8a1fc0; // 0x8a1fc0
extern double gDbl_8a1fe8; // 0x8a1fe8
extern float gFlt_8a1ff0;  // 0x8a1ff0
extern double gDbl_8a1ff8; // 0x8a1ff8
extern double gDbl_8a2008; // 0x8a2008
extern double gDbl_8a2210; // 0x8a2210
extern double gDbl_8a2220; // 0x8a2220
extern double gDbl_8a2228; // 0x8a2228
extern float gFlt_8a2230;  // 0x8a2230
extern float gFlt_8a2240;  // 0x8a2240
extern double gDbl_8a2248; // 0x8a2248
extern double gDbl_8a2270; // 0x8a2270
extern double gDbl_8a22b0; // 0x8a22b0
extern float gFlt_8a22b8;  // 0x8a22b8
extern float gFlt_8a22c0;  // 0x8a22c0
extern double gDbl_8a22f8; // 0x8a22f8
extern double gDbl_8a2300; // 0x8a2300
extern double gDbl_8a2308; // 0x8a2308
extern double gDbl_8a2348; // 0x8a2348
extern double gDbl_8a2378; // 0x8a2378
extern double gDbl_8a23b8; // 0x8a23b8
extern float gFlt_8a23c0;  // 0x8a23c0
extern float gFlt_8a23c4;  // 0x8a23c4
extern double gDbl_8a23c8; // 0x8a23c8
extern double gDbl_8a23d0; // 0x8a23d0
extern float gFlt_8a23d8;  // 0x8a23d8
extern float gFlt_8a23dc;  // 0x8a23dc
extern float gFlt_8a23e0;  // 0x8a23e0
extern float gFlt_8a23e4;  // 0x8a23e4
extern double gDbl_8a23e8; // 0x8a23e8
extern double gDbl_8a23f0; // 0x8a23f0
extern double gDbl_8a23f8; // 0x8a23f8
extern float gFlt_8a2400;  // 0x8a2400
extern float gFlt_8a2404;  // 0x8a2404
extern float gFlt_8a2408;  // 0x8a2408
extern float gFlt_8a240c;  // 0x8a240c
extern double gDbl_8a2410; // 0x8a2410
extern double gDbl_8a2418; // 0x8a2418
extern float gFlt_8a2420;  // 0x8a2420
extern double gDbl_8a2428; // 0x8a2428
extern double gDbl_8a2430; // 0x8a2430
extern double gDbl_8a2438; // 0x8a2438
extern float gFlt_8a2440;  // 0x8a2440
extern float gFlt_8a2444;  // 0x8a2444
extern double gDbl_8a2448; // 0x8a2448
extern float gFlt_8a2450;  // 0x8a2450
extern float gFlt_8a2454;  // 0x8a2454
extern double gDbl_8a2458; // 0x8a2458
extern float gFlt_8a2460;  // 0x8a2460
extern double gDbl_8a2468; // 0x8a2468
extern double gDbl_8a2470; // 0x8a2470
extern float gFlt_8a2478;  // 0x8a2478
extern float gFlt_8a247c;  // 0x8a247c
extern float gFlt_8a2480;  // 0x8a2480
extern double gDbl_8a2490; // 0x8a2490
extern float gFlt_8a24b8;  // 0x8a24b8
extern float gFlt_8a24cc;  // 0x8a24cc
extern float gFlt_8a250c;  // 0x8a250c
extern float gFlt_8a251c;  // 0x8a251c
extern double gDbl_8a2558; // 0x8a2558
extern float gFlt_8a2560;  // 0x8a2560
extern float gFlt_8a2564;  // 0x8a2564
extern float gFlt_8a2568;  // 0x8a2568
extern double gDbl_8a2570; // 0x8a2570

// External helper functions
float Ext_411380(const float* a, const float* b, const float* p); // 0x411380
void Ext_41cf00(char* v);                                         // 0x41cf00
void Ext_41cf20(void* v, int a2);                                 // 0x41cf20
void Ext_41d350(void* v);                                         // 0x41d350
void Ext_41d4b0(void* v);                                         // 0x41d4b0
void Ext_41d610(char* v);                                         // 0x41d610
float __fastcall Ext_4219e0(float* v, int);                       // 0x4219e0 CVector2D::Magnitude
struct CNodeAddress_427520 {
    char Func_421a90(void* other); // 0x421a90 compares two (area, node) shorts
};
struct CCameraSphere_427520 {
    char Func_421f00(const float* centre, float radius); // 0x421f00 (the camera, 0xbfc448)
};
extern CCameraSphere_427520 gCamera_427520;                                                                                                                                                 // 0xbfc448
void* Ext_422640(int modelIndex, int a2);                                                                                                                                                   // 0x422640
void Ext_422980(void* v, int a2, int a3, int a4, int a5, int a6);                                                                                                                           // 0x422980
int Ext_422b70(int a1);                                                                                                                                                                     // 0x422b70
char Ext_4239c0(char* v);                                                                                                                                                                   // 0x4239c0
float Ext_423a40(char* v, unsigned short link);                                                                                                                                             // 0x423a40
void Ext_423b60(float x1, float y1, float dx1, float dy1, float x2, float y2, float dx2, float dy2, float* ox, float* oy);                                                                  // 0x423b60
void Ext_423bf0(char* v, unsigned short link, char dir, float* angle, float x, float y);                                                                                                    // 0x423bf0
void Ext_424610(char* v);                                                                                                                                                                   // 0x424610
void Ext_425080(char* v, float a2, float x, float y, DArg z, int a6);                                                                                                                       // 0x425080
char Ext_425a60(float x, float y, float z, float a4, float a5, float a6, int a7, float a8, float a9, float* outPos, unsigned* outNode1, unsigned* outNode2, float* outT, int a14, int a15); // 0x425a60
char Ext_4317b0(void* v, float* target, int a3, int a4);                                                                                                                                    // 0x4317b0
float Ext_4347f0(char* v, int a2, float targetAngle, float curAngle, float weight);                                                                                                         // 0x4347f0
void Ext_435500(char* v, int a2, float x, float y, float* steer, float* gas, float* brake, char* handbrake);                                                                                // 0x435500
void Ext_45dd00(int idx);                                                                                                                                                                   // 0x45dd00
char Ext_4a38e0(char* v);                                                                                                                                                                   // 0x4a38e0
float Ext_54cbd0(float x, float y);                                                                                                                                                         // 0x54cbd0
float* Ext_560ce0(float* out, int player);                                                                                                                                                  // 0x560ce0
float* Ext_560d60(int player);                                                                                                                                                              // 0x560d60
char* Ext_560da0(int player, char remote);                                                                                                                                                  // 0x560da0
char* Ext_560df0(int player);                                                                                                                                                               // 0x560df0
float* Ext_560f20(int player);                                                                                                                                                              // 0x560f20
void Ext_57c410(void* ent);                                                                                                                                                                 // 0x57c410
char Ext_5807f0(const float* pos, float zMin, void* cp, void* hit, char b, char v, char p, char o, char d, char a9, void* tri);                                                             // 0x5807f0
void Ext_581ea0(const float* pos, float range, char b2d, short* count, short max, void* out, char b, char v, char p, char o, char d);                                                       // 0x581ea0
char Ext_584a90(const float* p1, const float* p2, void* cp, void** ent, char b, char v, char p, char o, char d, char a10, char a11, char a12);                                              // 0x584a90
float* Ext_5b3320(float* out, void* mat, const float* vec);                                                                                                                                 // 0x5b3320
void* Ext_639c00(unsigned size);                                                                                                                                                            // 0x639c00
void* Ext_71d270(unsigned size);                                                                                                                                                            // 0x71d270
unsigned Ext_76aeb0(char* v, int type, float x, float y, float z, float force, float* dir, char* target);                                                                                   // 0x76aeb0
void Ext_853dfa(unsigned seed);                                                                                                                                                             // 0x853dfa
int Ext_853e0c();                                                                                                                                                                           // 0x853e0c

static float* EntityPos_427520(char* e) {
    char* m = *(char**)(e + 0x14);
    return m ? (float*)(m + 0x30) : (float*)(e + 4);
}

static float WrapAngle_427520(float a) {
    while (a > (float)gDbl_8a1fa8) a -= (float)gDbl_8a1fb0;
    while (a < (float)gDbl_8a1fb8) a += (float)gDbl_8a1fb0;
    return a;
}

// Forward declarations for mutual calls among the 30 drafted functions
void Draft_42b0f0(char* veh, char* target);                             // 0x42b0f0
void Draft_42b1d0(char* veh, char* target);                             // 0x42b1d0
void Draft_42b6c0(char* veh, float targetAngle, float dist, char flag); // 0x42b6c0
void Draft_42c440(char* veh);                                           // 0x42c440
void Draft_42d070(char* veh, char* target);                             // 0x42d070
void* Draft_42d630(int modelIndex, float x, float y, float z);          // 0x42d630
unsigned short Draft_429af0(char* veh, unsigned short link1, unsigned short link2, unsigned short link3,
                            unsigned short link4, char dir1, char dir2, char dir3, char dir4,
                            float speed, float* outAngle, float* outSpeedFactor, float* outTurnAngle,
                            float* outDist, float* outCorner); // 0x429af0

// 0x427bc0
void Draft_427bc0(char* obj, char* veh, float* speed, float cruise) {
    float* m = *(float**)(veh + 0x14);
    float* vp = m ? (m + 12) : (float*)(veh + 4);
    float* op = EntityPos_427520(obj);
    float dx = op[0] - vp[0];
    float dy = op[1] - vp[1];
    float dz = op[2] - vp[2];
    float fwd = dy * m[5] + dx * m[4] + dz * m[6];
    if (fwd <= 0.0f || 2e+01f <= fwd)
        return;
    float side = (float)fabs(dy * m[1] + dx * m[0] + dz * m[2]);
    float vehW = *(float*)(*(char**)(gModelInfos_427520[*(short*)(veh + 0x22)] + 0x14) + 0xc);
    float objR = *(float*)(*(char**)(gModelInfos_427520[*(short*)(obj + 0x22)] + 0x14) + 0x24);
    if (vehW + objR <= side)
        return;
    if (fwd < (float)7.0) {
        *speed = 0.0f;
        return;
    }
    float s = (1.0f - (fwd - (float)7.0) / (float)13.0) * cruise;
    if (s < *speed)
        *speed = s;
}

// 0x4288a0
int Draft_4288a0(char* veh, float tx, float ty, float tz) {
    float maxDist = 999999.9f;
    unsigned nextNode = 0xffff;
    unsigned nodes[2] = {0xffff, 0xffff};
    if (*(short*)(veh + 0x45e) != 0)
        Ext_853dfa(*(short*)(veh + 0x45e));
    unsigned oldNode = *(unsigned*)(veh + 0x390);
    unsigned curNode = *(unsigned*)(veh + 0x394);
    if (gMissionFlag_d0d064 == 0 || gMissionFlag_d0d064 == 4)
        maxDist = 5e+01f;
    unsigned area = curNode & 0xffff;
    int nodeOff = (curNode >> 16) * 0x1c;
    char* curPtr = gPathNodes_427520[area] + nodeOff;
    float scale = (float)0.125;
    short count = 0;
    float pathDist = 0.0f;
    gPathFind_427520.DoPathSearch(
        0,
        *(short*)(curPtr + 8) * scale,
        *(short*)(curPtr + 10) * scale,
        *(short*)(curPtr + 12) * scale,
        curNode, tx, ty, tz,
        nodes, &count, 2, &pathDist, maxDist, 0, 999999.9f,
        false, gForbiddenNode_914840, *(short*)(veh + 0x22) == 0x21b, false);
    if (gMissionFlag_d0d064 == 0 || gMissionFlag_d0d064 == 4) {
        if (count == 0)
            return 1;
        float* vp = EntityPos_427520(veh);
        float d2 = (tx - vp[0]) * (tx - vp[0]) + (ty - vp[1]) * (ty - vp[1]);
        if ((float)sqrt(d2) * (float)3.0 < pathDist)
            return 1;
    }
    short linkIdx = 0;
    bool found = false;
    if (count == 1 || count == 2) {
        if (nodes[0] != curNode) {
            nextNode = nodes[0];
            int base = *(short*)(curPtr + 0x10);
            linkIdx = 0;
            while (gPathLinks_427520[area][base + linkIdx] != nodes[0])
                linkIdx++;
            found = true;
        } else if (count == 2 && nodes[1] != curNode) {
            nextNode = nodes[1];
            int base = *(short*)(curPtr + 0x10);
            linkIdx = 0;
            while (gPathLinks_427520[area][base + linkIdx] != nodes[1])
                linkIdx++;
            found = true;
        }
    }
    if (!found) {
        float* vp = EntityPos_427520(veh);
        float targetHeading = Ext_54cbd0(tx - vp[0], ty - vp[1]);
        int numLinks = curPtr[0x18] & 0xf;
        float bestDiff = 1e+01f;
        nextNode = 0xffff;
        linkIdx = 0;
        for (int i = 0; i < numLinks; ++i) {
            unsigned cand = gPathLinks_427520[area][*(short*)(curPtr + 0x10) + i];
            if ((cand != oldNode || numLinks < 2) && gPathNodes_427520[cand & 0xffff]) {
                char* np = gPathNodes_427520[cand & 0xffff] + (cand >> 16) * 0x1c;
                float dx = *(short*)(np + 8) * scale - *(short*)(curPtr + 8) * scale;
                float dy = *(short*)(np + 10) * scale - *(short*)(curPtr + 10) * scale;
                float diff = WrapAngle_427520(Ext_54cbd0(dx, dy) - targetHeading);
                if (diff < 0.0f) diff = -diff;
                if (diff <= bestDiff) {
                    linkIdx = (short)i;
                    bestDiff = diff;
                    nextNode = cand;
                }
            }
        }
    }
    *(unsigned*)(veh + 0x398) = *(unsigned*)(veh + 0x390);
    *(unsigned*)(veh + 0x390) = *(unsigned*)(veh + 0x394);
    *(unsigned*)(veh + 0x394) = nextNode;
    *(int*)(veh + 0x39c) += *(int*)(veh + 0x3a0);
    *(unsigned short*)(veh + 0x3a8) = *(unsigned short*)(veh + 0x3a4);
    veh[0x3b4] = veh[0x3b5];
    *(unsigned short*)(veh + 0x3a4) = *(unsigned short*)(veh + 0x3a6);
    veh[0x3b5] = veh[0x3b6];
    veh[0x3b7] = veh[0x3b8];
    *(unsigned short*)(veh + 0x3a6) = gPathCarLinks_427520[area][*(short*)(curPtr + 0x10) + linkIdx];
    if (Ext_4239c0(veh))
        return 1;
    unsigned short newLink = *(unsigned short*)(veh + 0x3a6);
    unsigned char lanes;
    if ((unsigned short)curNode < *(unsigned short*)(veh + 0x394) ||
        ((unsigned short)curNode == *(unsigned short*)(veh + 0x394) &&
         (unsigned short)(curNode >> 16) < *(unsigned short*)(veh + 0x396))) {
        veh[0x3b6] = -1;
        lanes = (unsigned char)gCarPathLinks_427520[newLink >> 10][(newLink & 0x3ff) * 0xe + 0xb] & 7;
    } else {
        veh[0x3b6] = 1;
        lanes = ((unsigned char)gCarPathLinks_427520[newLink >> 10][(newLink & 0x3ff) * 0xe + 0xb] >> 3) & 7;
    }
    unsigned short prevLink = *(unsigned short*)(veh + 0x3a4);
    short* la = (short*)(gCarPathLinks_427520[prevLink >> 10] + (prevLink & 0x3ff) * 0xe);
    short* lb = (short*)(gCarPathLinks_427520[newLink >> 10] + (newLink & 0x3ff) * 0xe);
    float lx = lb[0] * scale - la[0] * scale;
    float ly = lb[1] * scale - la[1] * scale;
    char mission = veh[0x3ba];
    if (lx * lx + ly * ly > (float)256.0 &&
        mission != 2 && mission != 4 && mission != 0xf && mission != 0x34 &&
        mission != 0x11 && mission != 0x36 && mission != 0x2b && mission != 0x3d) {
        if (--veh[0x3e0] == 0) {
            veh[0x3e0] = (char)((Ext_853e0c() & 3) + 4);
            if (Ext_853e0c() < 0x3fff)
                veh[0x3b8]++;
            else
                veh[0x3b8]--;
        }
    }
    int lane = veh[0x3b8];
    if (lane > (int)lanes - 1) lane = (int)lanes - 1;
    if (lane < 0) lane = 0;
    veh[0x3b8] = (char)lane;
    if (veh[0x3db] & 8) {
        veh[0x3b8] = 0;
    } else if ((veh[0x3db] & 0x10) || *(int*)(veh + 0x594) == 10) {
        int last = (int)lanes - 1;
        veh[0x3b8] = last < 0 ? 0 : (char)last;
    }
    ((CCarPathLink_427520*)la)->OneWayLaneOffset();
    ((CCarPathLink_427520*)lb)->OneWayLaneOffset();
    return 0;
}

// 0x429af0
unsigned short Draft_429af0(char* veh, unsigned short link1, unsigned short link2, unsigned short link3,
                            unsigned short link4, char dir1, char dir2, char dir3, char dir4,
                            float speed, float* outAngle, float* outSpeedFactor, float* outTurnAngle,
                            float* outDist, float* outCorner) {
    if (link1 == 0xffff || link2 == 0xffff)
        return 0;
    float minAngle, slowDist, wideAngle;
    if (*(int*)(veh + 0x594) == 10) {
        minAngle = 0.34906584f;
        slowDist = 5e+01f;
        wideAngle = 0.6981317f;
    } else {
        minAngle = 0.5235988f;
        slowDist = 4e+01f;
        wideAngle = 1.0471976f;
    }
    *outSpeedFactor = 1.0f;
    if (!gPathNodes_427520[link1 >> 10] || !gPathNodes_427520[link2 >> 10])
        return 0;
    char* l1 = gCarPathLinks_427520[link1 >> 10] + (link1 & 0x3ff) * 0xe;
    short* l2 = (short*)(gCarPathLinks_427520[link2 >> 10] + (link2 & 0x3ff) * 0xe);
    float scale = (float)0.125;
    float x1 = *(short*)l1 * scale;
    float y1 = *(short*)(l1 + 2) * scale;
    float* vp = EntityPos_427520(veh);
    float dist = (float)sqrt((x1 - vp[0]) * (x1 - vp[0]) + (y1 - vp[1]) * (y1 - vp[1]));
    *outDist = dist;
    if (dist > (float)60.0)
        return 0;
    if (link3 != 0xffff) {
        short* l3 = (short*)(gCarPathLinks_427520[link3 >> 10] + (link3 & 0x3ff) * 0xe);
        float dx = l2[0] * scale - l3[0] * scale;
        float dy = l2[1] * scale - l3[1] * scale;
        if (dx * dx + dy * dy < (float)100.0) {
            l2 = l3;
            dir2 = dir3;
        }
        if (link4 != 0xffff) {
            short* l4 = (short*)(gCarPathLinks_427520[link4 >> 10] + (link4 & 0x3ff) * 0xe);
            dx = l2[0] * scale - l4[0] * scale;
            dy = l2[1] * scale - l4[1] * scale;
            if (dx * dx + dy * dy < (float)100.0) {
                l2 = l4;
                dir2 = dir4;
            }
        }
    }
    float x2 = l2[0] * scale;
    float y2 = l2[1] * scale;
    float dscale = (float)0.009999999776482582;
    float dx1 = l1[8] * dscale * dir1;
    float dy1 = l1[9] * dscale * dir1;
    float dx2 = ((char*)l2)[8] * dscale * dir2;
    float dy2 = ((char*)l2)[9] * dscale * dir2;
    float* m = *(float**)(veh + 0x14);
    float turn = WrapAngle_427520(Ext_54cbd0(m[4], m[5]) - Ext_54cbd0(dx2, dy2));
    float absTurn = turn < 0.0f ? -turn : turn;
    if (absTurn < minAngle)
        return 0;
    unsigned char l2b = ((unsigned char*)l2)[0xb];
    unsigned char l1b = (unsigned char)l1[0xb];
    if (((l2b >> 3 & 7) + (l2b & 7)) > 3 && ((l1b >> 3 & 7) + (l1b & 7)) > 3) {
        if (absTurn < wideAngle)
            return 0;
    }
    *outTurnAngle = turn;
    float off1a = (float)(((l1b & 7) - 1.0) + ((CCarPathLink_427520*)l1)->OneWayLaneOffset());
    float off1b = (float)(((l1b >> 3 & 7) - 1.0) + ((CCarPathLink_427520*)l1)->OneWayLaneOffset());
    float ax = (float)(off1a * dy1 * 5.400000095367432 + x1);
    float ay = (float)(y1 - off1a * dx1 * 5.400000095367432);
    float bx = (float)(x1 - off1b * dy1 * 5.400000095367432);
    float by = (float)(off1b * dx1 * 5.400000095367432 + y1);
    float innerX = bx, innerY = by, outerX = ax, outerY = ay;
    if ((ax - x2) * (ax - x2) + (ay - y2) * (ay - y2) < (bx - x2) * (bx - x2) + (by - y2) * (by - y2)) {
        innerX = ax;
        innerY = ay;
        outerX = bx;
        outerY = by;
    }
    float d2[2] = {outerX - innerX, outerY - innerY};
    float w = Ext_4219e0(d2, 0);
    if (w > 11.0f) {
        float k = (float)11.0 / w;
        outerX = (outerX - innerX) * k + innerX;
        outerY = (outerY - innerY) * k + innerY;
    }
    float off2a = (float)(((l2b & 7) - 1.0) + ((CCarPathLink_427520*)l2)->OneWayLaneOffset());
    float off2b = (float)(((l2b >> 3 & 7) - 1.0) + ((CCarPathLink_427520*)l2)->OneWayLaneOffset());
    float cx = (float)(off2a * dy2 * 5.400000095367432 + x2);
    float cy = (float)(y2 - off2a * dx2 * 5.400000095367432);
    float ex = (float)(x2 - off2b * dy2 * 5.400000095367432);
    float ey = (float)(off2b * dx2 * 5.400000095367432 + y2);
    if ((cx - x1) * (cx - x1) + (cy - y1) * (cy - y1) < (ex - x1) * (ex - x1) + (ey - y1) * (ey - y1)) {
        ex = cx;
        ey = cy;
    }
    if (fabs(dx1 - dx2) < 0.10000000149011612 && fabs(dy1 - dy2) != 0.0) {
        outCorner[0] = innerX;
        outCorner[1] = innerY;
    } else {
        Ext_423b60(innerX, innerY, dx1, dy1, ex, ey, dx2, dy2, &outCorner[0], &outCorner[1]);
    }
    float kTurn = (float)fabs(turn * (float)2.0 / (float)3.1415927410125732);
    if (kTurn > 1.0f) kTurn = 1.0f;
    if (*outDist < slowDist) {
        *outSpeedFactor = 1.0f - (kTurn * (float)0.6000000238418579 * (slowDist - *outDist)) / slowDist;
    }
    float sp = speed / (float)30.0;
    if (sp > 1.0f) sp = 1.0f;
    else if (sp < (float)0.20000000298023224) sp = (float)0.20000000298023224;
    vp = EntityPos_427520(veh);
    if (*outDist < kTurn * (float)20.0 * sp) {
        *outAngle = Ext_54cbd0(outCorner[0] - vp[0], outCorner[1] - vp[1]);
        return 1;
    }
    *outAngle = Ext_54cbd0(outerX - vp[0], outerY - vp[1]);
    return 1;
}

// 0x42a420
void Draft_42a420(char* veh, float tx, float ty, float vx, float vy,
                  float* steer, float* gas, float* brake, char* handbrake) {
    *steer = 0.0f;
    *gas = 0.0f;
    *brake = 1.0f;
    *handbrake = 1;
    float d2 = (EntityPos_427520(veh)[0] - tx) * (EntityPos_427520(veh)[0] - tx) + (EntityPos_427520(veh)[1] - ty) * (EntityPos_427520(veh)[1] - ty);
    if (d2 > 100.0) {
        veh[0x3ba] = (veh[0x3ba] == 0x13) ? 0x12 : 5;
        return;
    }
    if (veh[0x3ba] == 0x13) {
        char* driver = *(char**)(veh + 0x460);
        if (driver) {
            int* task = ((CTaskManager_427520*)(*(char**)(driver + 0x47c) + 4))->GetActiveTask();
            if (task && ((int(__thiscall*)(int*))(*(void***)task)[4])(task) == 0x451)
                return;
        }
        float v2 = *(float*)(veh + 0x44) * *(float*)(veh + 0x44) + *(float*)(veh + 0x48) * *(float*)(veh + 0x48);
        if (v2 >= 9.999999747378752e-05)
            return;
        if (vx * vx + vy * vy >= 0.00039999998989515007)
            return;
        if (!(veh[0x428] & 1))
            return;
        Ext_41d610(veh);
        veh[0x3ba] = 0;
        veh[0x3d0] = 0;
        return;
    }
    char* pv = Ext_560da0(-1, 0);
    if (!pv) {
        *(unsigned short*)(veh + 0x4dc) = 0;
    } else {
        float pvSpd = (float)sqrt(*(float*)(pv + 0x44) * *(float*)(pv + 0x44) +
                                  *(float*)(pv + 0x48) * *(float*)(pv + 0x48) +
                                  *(float*)(pv + 0x4c) * *(float*)(pv + 0x4c));
        if (pvSpd >= (float)0.05000000074505806) {
            *(unsigned short*)(veh + 0x4dc) = 0;
        } else {
            *(unsigned short*)(veh + 0x4dc) = (unsigned short)(int)((float)*(unsigned short*)(veh + 0x4dc) + gTimeStep_427520 * (float)16.66666603088379);
        }
    }
    pv = Ext_560da0(-1, 0);
    if (pv) {
        if (!((CVehicle_427520*)pv)->IsDriverOrSomething()) {
            if (((CVehicle_427520*)pv)->GetSpeed() >= (float)0.05000000074505806)
                return;
            if (*(unsigned short*)(veh + 0x4dc) < 0x9c5)
                return;
        }
    }
    if (!(veh[0x428] & 1) || d2 >= (float)100.0)
        return;
    Ext_41d610(veh);
    veh[0x3ba] = 0;
    veh[0x3d0] = 0;
}

// 0x42a680
void Draft_42a680(char* veh, float tx, float ty, float* steer, float* gas, float* brake) {
    float fx = *(float*)(*(char**)(veh + 0x14) + 0x10), fy = *(float*)(*(char**)(veh + 0x14) + 0x14);
    float len = (float)sqrt(fx * fx + fy * fy);
    if (len != 0.0f) {
        fx /= len;
        fy /= len;
    } else {
        fx = 1.0f;
    }
    float* vp = EntityPos_427520(veh);
    float a1 = Ext_54cbd0(tx - vp[0], ty - vp[1]);
    double d1 = a1;
    float diff = (float)(d1 - Ext_54cbd0(fx, fy));
    while (diff < (float)gDbl_8a1fb8) diff += (float)gDbl_8a1fb0;
    while (diff > (float)gDbl_8a1fa8) diff -= (float)gDbl_8a1fb0;
    if (diff < gFlt_8a22c0) diff = gFlt_8a22c0;
    else if (diff > gFlt_8a1e20) diff = gFlt_8a1e20;
    double cruise = (unsigned char)veh[0x3d0];
    float spd = (float)sqrt(*(float*)(veh + 0x44) * *(float*)(veh + 0x44) +
                            *(float*)(veh + 0x48) * *(float*)(veh + 0x48));
    float sc = (float)(spd * gDbl_8a1d30);
    float delta = (float)(cruise - sc);
    if (delta <= 0.0f) {
        *gas = gFlt_8a2408;
        if (delta < gFlt_8a2404) *gas = gFlt_8a2400;
        *brake = 0.0f;
        float s = diff * gDbl_8a1df8;
        *steer = s;
        return;
    }
    float ratio = (float)(delta / cruise);
    if (ratio > gFlt_8a1f3c) {
        *gas = 1.0f;
        *brake = 0.0f;
        *steer = diff;
        return;
    }
    *gas = 1.0f - (gDbl_8a23f8 - ratio) * gDbl_8a1de8;
    *brake = 0.0f;
    *steer = diff;
}

// 0x42a8e0
void Draft_42a8e0(char* veh, float* steer, float* gas, float* brake, char* handbrake) {
    float* vp = EntityPos_427520(veh);
    float ppos[3];
    float* pp = Ext_560ce0(ppos, -1);
    float dx = pp[0] - vp[0], dy = pp[1] - vp[1], dz = pp[2] - vp[2];
    float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
    float lead = (float)2.0;
    if (dist / 20.0 < lead)
        lead = dist / 20.0;
    float* m = *(float**)(veh + 0x14);
    float fx = m[4], fy = m[5];
    float flen = (float)sqrt(fx * fx + fy * fy);
    if (flen == 0.0f) {
        fx = 1.0f;
    } else {
        fx /= flen;
        fy /= flen;
    }
    float tx = Ext_560ce0(ppos, -1)[0] + Ext_560d60(-1)[0] * lead * 60.0;
    float ty = Ext_560ce0(ppos, -1)[1] + Ext_560d60(-1)[1] * lead * 60.0;
    vp = EntityPos_427520(veh);
    float angle = WrapAngle_427520(Ext_54cbd0(tx - vp[0], ty - vp[1]) - Ext_54cbd0(fx, fy));
    float cruise = (float)(unsigned char)veh[0x3d0];
    float spd = (float)sqrt(*(float*)(veh + 0x44) * *(float*)(veh + 0x44) +
                            *(float*)(veh + 0x48) * *(float*)(veh + 0x48));
    float delta = cruise - spd * (float)60.0;
    if (delta > 0.0f) {
        float ratio = delta / cruise;
        if (ratio <= 0.25f)
            *gas = 1.0f - ((float)0.25 - ratio) * (float)4.0;
        else
            *gas = 1.0f;
    } else {
        *gas = delta < -5.0f ? -0.2f : -0.1f;
    }
    *brake = 0.0f;
    *steer = angle;
    *handbrake = 0;
    if (*(short*)(veh + 0x22) == 0x1ae && dist < 4e+01f && angle < 0.15f) {
        ((CVehicle_427520*)veh)->FireWeapon();
    }
}

// 0x42ac00
void Draft_42ac00(char* veh, float* steer, float* gas, float* brake, char* handbrake) {
    float* vp = EntityPos_427520(veh);
    float ppos[3];
    float* pp = Ext_560ce0(ppos, -1);
    float dyv = pp[1] - vp[1];
    CVector_427520 dir;
    dir.x = pp[0] - vp[0];
    dir.y = dyv;
    dir.z = 0.0f;
    dir.Normalise();
    float rx = dir.x; // rotate 90 degrees in place: (x, y) -> (y, -x)
    dir.x = dir.y;
    dir.y = -rx;
    double side = (veh[0x20] & 1) ? -12.0 : 26.0;
    dir.x = (float)(dir.x * side);
    dir.y = (float)(dir.y * side);
    dir.z = (float)(dir.z * side);
    float* pp2 = Ext_560ce0(ppos, -1);
    float tx = pp2[0] + dir.x;
    float ty = pp2[1] + dir.y;
    float fx = *(float*)(*(char**)(veh + 0x14) + 0x10), fy = *(float*)(*(char**)(veh + 0x14) + 0x14);
    float flen = (float)sqrt(fx * fx + fy * fy);
    if (flen != 0.0f) {
        fx /= flen;
        fy /= flen;
    } else {
        fx = 1.0f;
    }
    vp = EntityPos_427520(veh);
    float a1 = Ext_54cbd0(tx - vp[0], ty - vp[1]);
    float a2 = Ext_54cbd0(fx, fy);
    float angle = WrapAngle_427520((float)((double)a1 - a2));
    double cruise = (unsigned char)veh[0x3d0];
    float spd = (float)sqrt(*(float*)(veh + 0x44) * *(float*)(veh + 0x44) +
                            *(float*)(veh + 0x48) * *(float*)(veh + 0x48));
    float sc = (float)(spd * 60.0);
    float delta = (float)(cruise - sc);
    if (delta > 0.0f) {
        float ratio = (float)(delta / cruise);
        if (ratio > 0.25f)
            *gas = 1.0f;
        else
            *gas = 1.0f - (0.25 - ratio) * 4.0;
    } else {
        *gas = delta < -5.0f ? -0.2f : -0.1f;
    }
    *brake = 0.0f;
    *steer = angle;
    *handbrake = 0;
}

// 0x42aeb0
void Draft_42aeb0(char* veh, char* other) {
    if (veh[0x3bb] != 0)
        return;
    float* op = EntityPos_427520(other);
    float* vp = EntityPos_427520(veh);
    CVector_427520 d;
    d.y = vp[1] - op[1];
    d.z = vp[2] - op[2];
    d.x = vp[0] - op[0];
    float dist = (float)sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
    if (dist >= gFlt_8a1ff0)
        return;
    d.Normalise();
    float* om = *(float**)(other + 0x14);
    float dot = om[5] * d.y + om[4] * d.x + om[6] * d.z;
    double dz = vp[2] - op[2];
    if (!(0.0 <= dz))
        dz = -(vp[2] - op[2]);
    if (dz >= gDbl_8a1d60)
        return;
    switch ((unsigned char)Ext_853e0c()) {
        case 0xc:
            if (dot > 0.0f) {
                veh[0x3bb] = 0x10;
                *(unsigned*)(veh + 0x3bc) = (Ext_853e0c() & 0x3ff) + 0x5dc + gTimeInMs_427520;
            }
            break;
        case 0xd:
            if (dot > 0.0f) {
                veh[0x3bb] = 0x11;
                *(unsigned*)(veh + 0x3bc) = (Ext_853e0c() & 0x1ff) + 700 + gTimeInMs_427520;
            }
            break;
        case 0xe:
            if (dot > 0.0f) {
                veh[0x3bb] = 0x12;
                *(unsigned*)(veh + 0x3bc) = (Ext_853e0c() & 0x1ff) + 700 + gTimeInMs_427520;
            }
            break;
        case 0xf:
            if (dot > gFlt_8a1f90) {
                veh[0x3bb] = 0xf;
                *(unsigned*)(veh + 0x3bc) = (Ext_853e0c() & 0x7ff) + 3000 + gTimeInMs_427520;
            }
            break;
    }
}

// 0x42b0f0
void Draft_42b0f0(char* veh, char* target) {
    veh[0x42c] &= 0xef;
    if ((veh[0x513] != 0 && veh[0x513] != 1) || !target)
        return;
    float* vp = EntityPos_427520(veh);
    float* tp = EntityPos_427520(target);
    float dy = tp[1] - vp[1];
    float dz = tp[2] - vp[2];
    float dx = tp[0] - vp[0];
    CVector_427520 d;
    d.x = dx;
    d.y = dy;
    d.z = dz;
    float dist = (float)sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
    if (!(dist < 150.0f))
        return;
    d.Normalise();
    float* m = *(float**)(veh + 0x14);
    float dot = m[5] * d.y + m[4] * d.x + m[6] * d.z;
    if (dot > gDbl_8a1f60)
        veh[0x42c] |= 0x10;
}

// 0x42b1d0
void Draft_42b1d0(char* veh, char* target) {
    if (!target)
        return;
    float* vp = EntityPos_427520(veh);
    float* tp = EntityPos_427520(target);
    float dy = tp[1] - vp[1];
    float dz = tp[2] - vp[2];
    CVector_427520 d;
    d.x = tp[0] - vp[0];
    d.y = dy;
    d.z = dz;
    float dist = (float)sqrt(d.y * d.y + d.x * d.x + d.z * d.z);
    if (gTimeInMs_427520 / 2000 != gPrevTimeInMs_427520 / 2000 &&
        gFlt_8a2420 > dist && dist > gDbl_8a1d48) {
        d.Normalise();
        float* m = *(float**)(veh + 0x14);
        float dot = m[5] * d.y + m[4] * d.x + m[6] * d.z;
        if (dot > gDbl_8a1f60) {
            float f1 = (float)gDbl_8a2220;
            float f2 = (float)gDbl_8a1de8;
            float* p = m ? (m + 12) : (float*)(veh + 4);
            Ext_76aeb0(veh, 0x14,
                       p[0] + m[4] * f2 - m[8] * f1,
                       p[1] + m[5] * f2 - m[9] * f1,
                       p[2] + m[6] * f2 - m[10] * f1,
                       1.0f, m + 4, target);
        }
    }
}

// 0x42b4a0
void Draft_42b4a0(char* veh) {
    char* target = *(char**)(veh + 0x41c);
    double lead = gDbl_8a1d38;
    float ax = *(float*)(target + 0x44) * lead;
    float ay = *(float*)(target + 0x48) * lead;
    float az = *(float*)(target + 0x4c) * lead;
    float* tp = EntityPos_427520(target);
    float tx = tp[0] + ax;
    float ty = tp[1] + ay;
    float tz = tp[2] + az;
    float* vp = EntityPos_427520(veh);
    if (veh[0x425] == 1) {
        *(float*)(veh + 0x9b4) = Ext_54cbd0(*(float*)(veh + 0x3ec) - vp[0], *(float*)(veh + 0x3f0) - vp[1]);
        *(float*)(veh + 0x9a8) = *(float*)(veh + 0x3f4);
        float dx = *(float*)(veh + 0x3ec) - vp[0];
        float dy = *(float*)(veh + 0x3f0) - vp[1];
        if ((float)sqrt(dx * dx + dy * dy) < (float)gDbl_8a1d38)
            veh[0x425] = 0;
    } else {
        *(float*)(veh + 0x9b4) = Ext_54cbd0(tx - vp[0], ty - vp[1]);
        *(float*)(veh + 0x9a8) = tz;
        if ((Ext_853e0c() & 0x3ff) == 500) {
            veh[0x425] = 1;
            *(float*)(veh + 0x3ec) = ((float)Ext_853e0c() / (float)gDbl_8a1f20) * (float)gDbl_8a2210 - (float)gDbl_8a2428 + tx;
            *(float*)(veh + 0x3f0) = ((float)Ext_853e0c() / (float)gDbl_8a1f20) * (float)gDbl_8a2210 - (float)gDbl_8a2428 + ty;
            *(float*)(veh + 0x3f4) = tz + (float)gDbl_8a1d38;
        }
    }
    Ext_424610(veh);
    Draft_42b0f0(veh, target);
    Draft_42b1d0(veh, target);
}

// 0x42b6c0
void Draft_42b6c0(char* veh, float targetAngle, float dist, char flag) {
    bool slowNear = false;
    if (veh[0x3ba] == 0x29 && dist < (float)(unsigned char)veh[0x3df]) {
        float spd = (float)sqrt(*(float*)(veh + 0x44) * *(float*)(veh + 0x44) +
                                *(float*)(veh + 0x48) * *(float*)(veh + 0x48));
        if (spd < gFlt_8a1efc) {
            slowNear = true;
            targetAngle += (float)gDbl_8a2448;
        }
    }
    unsigned id = *(unsigned short*)(veh + 0x20);
    if ((gTimeInMs_427520 + id) % 500 < (gPrevTimeInMs_427520 + id) % 500) {
        *(float*)(veh + 0x9ac) = *(float*)(veh + 0x9a8);
        float lead = (float)gDbl_8a1d38;
        float* vp = EntityPos_427520(veh);
        float p0[3] = {
            vp[0] + *(float*)(veh + 0x44) * lead,
            vp[1] + *(float*)(veh + 0x48) * lead,
            vp[2] + *(float*)(veh + 0x4c) * lead};
        float sx = (float)cos(targetAngle) /* _CIcos */;
        float sy = (float)sin(targetAngle);
        CVector_427520 dir = {sx, sy, gFlt_8a1dc8};
        dir.Normalise();
        float probe = (float)gDbl_8a1d30;
        float p1[3] = {p0[0] + dir.x * probe, p0[1] + dir.y * probe, p0[2] + dir.z * probe};
        float hitPos[12];
        void* hitEnt = 0;
        if (Ext_584a90(p0, p1, hitPos, &hitEnt, 1, 0, 0, 0, 0, 0, 0, 1)) {
            float clearance = *(float*)(veh + 0x9b0);
            if (slowNear) clearance *= (float)gDbl_8a1dd0;
            float newZ = clearance + hitPos[2];
            if (newZ > *(float*)(veh + 0x9ac))
                *(float*)(veh + 0x9ac) = newZ;
        }
        float spd = (float)sqrt(*(float*)(veh + 0x44) * *(float*)(veh + 0x44) +
                                *(float*)(veh + 0x48) * *(float*)(veh + 0x48));
        float lookAhead = spd * (float)gDbl_8a2228 + (float)((veh[0x42c] & 0x80) ? gDbl_8a1f28 : gDbl_8a1d48);
        veh[0x9b8] = 1;
        p1[0] = p0[0] + sx * lookAhead;
        p1[1] = p0[1] + sy * lookAhead;
        p1[2] = p0[2] + (float)gDbl_8a1dd8 * lookAhead;
        if (!Ext_584a90(p0, p1, hitPos, &hitEnt, 1, 0, 0, 0, 0, 0, 0, 1)) {
            veh[0x9b8] = 0;
            *(float*)(veh + 0x994) = 0.0f;
        } else {
            float* m = *(float**)(veh + 0x14);
            CVector_427520 right = {m[0], m[1], 0.0f};
            right.Normalise();
            float sideDist = (float)gDbl_8a17c8;
            float leftClear = gFlt_8a2444, rightClear = gFlt_8a2444;
            vp = EntityPos_427520(veh);
            float sp[3] = {vp[0] + right.x * sideDist, vp[1] + right.y * sideDist, vp[2] + right.z * sideDist};
            float ep[3] = {sp[0] + sx * lookAhead, sp[1] + sy * lookAhead, sp[2]};
            if (Ext_584a90(vp, sp, hitPos, &hitEnt, 1, 0, 0, 0, 0, 0, 0, 1)) {
                rightClear = 0.0f;
            } else if (Ext_584a90(sp, ep, hitPos, &hitEnt, 1, 0, 0, 0, 0, 0, 0, 1)) {
                float dx = hitPos[0] - sp[0], dy = hitPos[1] - sp[1], dz = hitPos[2] - sp[2];
                rightClear = (float)sqrt(dx * dx + dy * dy + dz * dz);
            }
            sp[0] = vp[0] - right.x * sideDist;
            sp[1] = vp[1] - right.y * sideDist;
            sp[2] = vp[2] - right.z * sideDist;
            ep[0] = sp[0] + sx * lookAhead;
            ep[1] = sp[1] + sy * lookAhead;
            ep[2] = sp[2];
            if (Ext_584a90(vp, sp, hitPos, &hitEnt, 1, 0, 0, 0, 0, 0, 0, 1)) {
                leftClear = 0.0f;
            } else if (Ext_584a90(sp, ep, hitPos, &hitEnt, 1, 0, 0, 0, 0, 0, 0, 1)) {
                float dx = hitPos[0] - sp[0], dy = hitPos[1] - sp[1], dz = hitPos[2] - sp[2];
                leftClear = (float)sqrt(dx * dx + dy * dy + dz * dz);
            }
            *(float*)(veh + 0x994) = (leftClear <= rightClear) ? gFlt_8a22c0 : gFlt_8a1e20;
        }
    }
    if (veh[0x3ba] == 0x30) {
        veh[0x9b8] = 0;
        *(float*)(veh + 0x994) = 0.0f;
    }
    float* m = *(float**)(veh + 0x14);
    float curAngle = Ext_54cbd0(m[4], m[5]);
    float* vp = EntityPos_427520(veh);
    float zDiff = *(float*)(veh + 0x9ac) - (*(float*)(veh + 0x4c) * (float)gDbl_8a2228 + vp[2]);
    float zScale = (float)(zDiff > 0.0f ? gDbl_8a17c8 : gDbl_8a1f28);
    float thrust = zDiff / zScale + (float)gDbl_8a1dd8;
    thrust += ((float)(Ext_853e0c() & 0xf) - (float)gDbl_8a2308) * (float)gDbl_8a2300;
    float climbExcess = thrust - (float)gDbl_8a1dd0;
    if (thrust > 1.0f) thrust = 1.0f;
    if (thrust < (float)gDbl_8a22f8) thrust = gFlt_8a2230;
    *(float*)(veh + 0x998) = thrust;
    float yaw = WrapAngle_427520(targetAngle - curAngle) * (float)gDbl_8a1d08;
    if (yaw > 1.0f) yaw = 1.0f;
    if (yaw < (float)gDbl_8a1df8) yaw = gFlt_8a1dc8;
    *(float*)(veh + 0x98c) = yaw;
    if (dist > (float)gDbl_8a1d30 || !flag) {
        *(float*)(veh + 0x990) = gFlt_8a2440;
    } else {
        float px = vp[0] + *(float*)(veh + 0x44) * (float)gDbl_8a1d38 - *(float*)(veh + 0x3ec);
        float py = vp[1] + *(float*)(veh + 0x48) * (float)gDbl_8a1d38 - *(float*)(veh + 0x3f0);
        float d = (float)sqrt(px * px + py * py) - (float)(unsigned char)veh[0x3df];
        if (d >= 0.0f) {
            *(float*)(veh + 0x990) = (float)((d * gDbl_8a1f68) / (gDbl_8a1d48 - (float)(unsigned char)veh[0x3df]));
        }
    }
    if (*(float*)(veh + 0x990) < 0.0f) {
        float ad = (float)fabs(WrapAngle_427520(curAngle - targetAngle));
        float k = 1.0f - ad / (float)gDbl_8a2438;
        if (k < 0.0f) k = 0.0f;
        *(float*)(veh + 0x990) *= k;
        if (ad > (float)gDbl_8a2448) {
            float fwdSpd = *(float*)(veh + 0x44) * m[4] + *(float*)(veh + 0x48) * m[5] + *(float*)(veh + 0x4c) * m[6];
            if (fwdSpd > 0.0f)
                *(float*)(veh + 0x990) = gFlt_8a1e10;
        }
    }
    if (climbExcess > 0.0f) {
        float c = climbExcess > 1.0f ? 1.0f : climbExcess;
        *(float*)(veh + 0x990) *= (1.0f - c);
    }
    if (*(float*)(veh + 0x990) < 0.0f) {
        float fwdSpd = *(float*)(veh + 0x44) * m[4] + *(float*)(veh + 0x48) * m[5] + *(float*)(veh + 0x4c) * m[6];
        float f = ((float)(unsigned char)veh[0x3d0] - fwdSpd * (float)gDbl_8a1d30) / (float)gDbl_8a17c8;
        if (f < 0.0f) f = 0.0f;
        else if (f > 1.0f) f = 1.0f;
        if (-f > *(float*)(veh + 0x990))
            *(float*)(veh + 0x990) = -f;
        if (veh[0x3d9] != 0 && *(float*)(veh + 0x990) < (float)gDbl_8a2430 && veh[0x9b8] == 0) {
            float boost = (float)veh[0x3d9] * (float)gDbl_8a1fe8 * gTimeStep_427520;
            *(float*)(veh + 0x44) += boost * m[4];
            *(float*)(veh + 0x48) += boost * m[5];
        }
    }
    if (veh[0x9b8] != 0) {
        CVector_427520 f = {m[4], m[5], 0.0f};
        f.Normalise();
        float dot = *(float*)(veh + 0x44) * f.x + *(float*)(veh + 0x48) * f.y + *(float*)(veh + 0x4c) * f.z;
        *(float*)(veh + 0x990) = dot + dot;
    }
    float pitch = *(float*)(veh + 0x990);
    if (pitch > 1.0f) pitch = 1.0f;
    if (pitch < (float)gDbl_8a1df8) pitch = gFlt_8a1dc8;
    *(float*)(veh + 0x990) = pitch;
}

// 0x42c2f0
void Draft_42c2f0(char* veh) {
    float f = *(float*)(veh + 0x954);
    if (f >= 0.0f) {
        CVector pos = *(CVector*)(veh + 0x3ec);
        Ext_425080(veh, f, pos.x, pos.y, pos.z, 1);
        return;
    }
    float* vp = EntityPos_427520(veh);
    float dx = *(float*)(veh + 0x3ec) - vp[0];
    float dy = *(float*)(veh + 0x3f0) - vp[1];
    Draft_42b6c0(veh, Ext_54cbd0(dx, dy), (float)sqrt(dx * dx + dy * dy), 1);
}

// 0x42c440
void Draft_42c440(char* veh) {
    char* target = *(char**)(veh + 0x41c);
    float* tp = EntityPos_427520(target);
    *(CVector*)(veh + 0x3ec) = *(CVector*)tp;
    if (veh[0x3da] != 0) {
        if (!*(void**)(target + 0x14)) {
            ((CPlaceable_427520*)target)->AllocateMatrix();
            ((CPlaceable_427520*)(target + 4))->UpdateMatrix(*(void**)(target + 0x14));
        }
        float* tm = *(float**)(target + 0x14);
        float off = (float)veh[0x3da];
        *(float*)(veh + 0x3ec) += off * tm[4];
        *(float*)(veh + 0x3f0) += off * tm[5];
        *(float*)(veh + 0x3f4) += off * (float)gDbl_8a1dd8;
    }
    float* vp = EntityPos_427520(veh);
    float dx = *(float*)(veh + 0x3ec) - vp[0];
    float dy = *(float*)(veh + 0x3f0) - vp[1];
    float angle = Ext_54cbd0(dx, dy);
    float dist = (float)sqrt(dx * dx + dy * dy);
    target = *(char**)(veh + 0x41c);
    tp = EntityPos_427520(target);
    float z = tp[2] > gFlt_8a2460 ? tp[2] : gFlt_8a2460;
    *(float*)(veh + 0x9a8) = z;
    if (dist > (float)gDbl_8a1d38) {
        if (z <= (float)gDbl_8a2458) z = gFlt_8a2454;
        *(float*)(veh + 0x9a8) = z;
    }
    if (*(float*)(veh + 0x954) > 0.0f) {
        Ext_425080(veh, *(float*)(veh + 0x954), tp[0], tp[1], tp[2], 1);
    } else {
        Draft_42b6c0(veh, angle, dist, 1);
    }
    if (veh[0x3db] & 0x20) {
        target = *(char**)(veh + 0x41c);
        tp = EntityPos_427520(target);
        float d2 = (tp[0] - vp[0]) * (tp[0] - vp[0]) + (tp[1] - vp[1]) * (tp[1] - vp[1]);
        if ((float)sqrt(d2) < (float)gDbl_8a2458) {
            unsigned char type = target[0x36] & 7;
            if (type == 2) {
                unsigned char status = (unsigned char)target[0x36] >> 3;
                if (status == 2 || status == 3) {
                    target[0x3d0] = 100;
                    *(unsigned short*)(target + 0x3b9) = 0x102;
                    target[0x36] = (target[0x36] & 7) | 0x18;
                }
            } else if (type == 3) {
                int* task = ((CTaskManager_427520*)(*(char**)(target + 0x47c) + 4))->GetActiveTask();
                if (task && ((int(__thiscall*)(int*))(*(void***)task)[4])(task) == 0x390)
                    task[3] = 7;
            }
            veh[0x3db] &= 0xdf;
        }
    }
    if ((signed char)veh[0x3db] < 0 && *(unsigned*)(veh + 0x430) + 50000u < gTimeInMs_427520) {
        veh[0x3db] &= 0x7f;
        veh[0x3ba] = 0x2a;
    }
    if (veh[0x3ba] == 0x29 && *(float*)(veh + 0x4c0) < gFlt_8a2450) {
        veh[0x3ba] = 0x2a;
    }
}

// 0x42c820
void Draft_42c820(char* veh) {
    float angle = Ext_54cbd0(EntityPos_427520(*(char**)(veh + 0x41c))[0] - EntityPos_427520(veh)[0],
                             EntityPos_427520(*(char**)(veh + 0x41c))[1] - EntityPos_427520(veh)[1]);
    float dist = (float)sqrt((EntityPos_427520(*(char**)(veh + 0x41c))[1] - EntityPos_427520(veh)[1]) *
                                 (EntityPos_427520(*(char**)(veh + 0x41c))[1] - EntityPos_427520(veh)[1]) +
                             (EntityPos_427520(*(char**)(veh + 0x41c))[0] - EntityPos_427520(veh)[0]) *
                                 (EntityPos_427520(*(char**)(veh + 0x41c))[0] - EntityPos_427520(veh)[0]));
    float* tp = EntityPos_427520(*(char**)(veh + 0x41c));
    float z = tp[2] > 6.0f ? tp[2] : 6.0f;
    *(float*)(veh + 0x9a8) = z;
    if (dist > (float)50.0) {
        if (z <= (float)25.0) z = 25.0f;
        *(float*)(veh + 0x9a8) = z;
    }
    *(float*)(veh + 0x3ec) = tp[0];
    *(float*)(veh + 0x3f0) = tp[1];
    *(float*)(veh + 0x3f4) = tp[2];
    Draft_42b6c0(veh, angle, dist, 1);
    if (*(float*)(veh + 0x4c0) < (float)230.0)
        veh[0x3ba] = 0x2a;
}

// 0x42cad0
void Draft_42cad0(char* veh) {
    float angle = Ext_54cbd0(*(float*)(veh + 0x3ec) - EntityPos_427520(veh)[0],
                             *(float*)(veh + 0x3f0) - EntityPos_427520(veh)[1]);
    float dist = (float)sqrt((*(float*)(veh + 0x3f0) - EntityPos_427520(veh)[1]) *
                                 (*(float*)(veh + 0x3f0) - EntityPos_427520(veh)[1]) +
                             (*(float*)(veh + 0x3ec) - EntityPos_427520(veh)[0]) *
                                 (*(float*)(veh + 0x3ec) - EntityPos_427520(veh)[0]));
    Draft_42b6c0(veh, angle, dist, 1);
    float spd = (float)sqrt(*(float*)(veh + 0x44) * *(float*)(veh + 0x44) +
                            *(float*)(veh + 0x48) * *(float*)(veh + 0x48));
    if (1e+01f > dist && spd < 0.05000000074505806) {
        *(float*)(veh + 0x9b0) = 0.0f;
        *(float*)(veh + 0x9a8) = 0.0f;
        if (*(float*)(veh + 0x7d4) < 1.0f || *(float*)(veh + 0x7d8) < 1.0f ||
            *(float*)(veh + 0x7dc) < 1.0f || *(float*)(veh + 0x7e0) < 1.0f) {
            *(float*)(veh + 0x998) = 0.0f;
            *(float*)(veh + 0x98c) = 0.0f;
            *(float*)(veh + 0x990) = 0.0f;
            *(float*)(veh + 0x994) = 0.0f;
        }
    }
}

// 0x42cc60
void Draft_42cc60(char* veh) {
    char* target = *(char**)(veh + 0x41c);
    float* tp = EntityPos_427520(target);
    float* vp = EntityPos_427520(veh);
    float dx = tp[0] - vp[0], dy = tp[1] - vp[1];
    float angle = Ext_54cbd0(dx, dy);
    float dist = (float)sqrt(dx * dx + dy * dy);
    float radius = (float)(unsigned char)veh[0x3d8];
    if (dist > radius + radius) {
        Draft_42c440(veh);
        return;
    }
    float* m = *(float**)(veh + 0x14);
    float curAngle = Ext_54cbd0(m[4], m[5]);
    float yaw = WrapAngle_427520((angle + (float)1.5707963705062866) - curAngle) * (float)-1.0;
    if (yaw > 1.0f) yaw = 1.0f;
    if (yaw < (float)-1.0) yaw = -1.0f;
    *(float*)(veh + 0x98c) = yaw;
    *(float*)(veh + 0x9a8) = tp[2] + (float)15.0;
    *(float*)(veh + 0x9ac) = *(float*)(veh + 0x9a8);
    *(float*)(veh + 0x3ec) = tp[0];
    *(float*)(veh + 0x3f0) = tp[1];
    *(float*)(veh + 0x3f4) = tp[2];
    float zDiff = *(float*)(veh + 0x9a8) - (*(float*)(veh + 0x4c) * (float)100.0 + vp[2]);
    float zScale = (float)(zDiff > 0.0f ? 10.0 : 5.0);
    float thrust = zDiff / zScale + (float)0.30000001192092896;
    thrust += ((float)(Ext_853e0c() & 0xf) - (float)7.0) * (float)0.0020000000949949026;
    if (thrust > 1.0f) thrust = 1.0f;
    if (thrust < (float)0.0) thrust = 0.0f;
    *(float*)(veh + 0x998) = thrust;
    float roll = 0.5f;
    if (dist >= radius * (float)0.5) {
        if (dist <= radius)
            roll = *(float*)(veh + 0x44) * m[0] + *(float*)(veh + 0x48) * m[1] + *(float*)(veh + 0x4c) * m[2];
        else
            roll = -0.5f;
    }
    *(float*)(veh + 0x994) = roll;
    *(float*)(veh + 0x990) = 0.0f;
    if (dist < radius * (float)1.5) {
        *(float*)(veh + 0x990) = *(float*)(veh + 0x44) * m[4] + *(float*)(veh + 0x48) * m[5] + *(float*)(veh + 0x4c) * m[6];
    }
}

// 0x42d070
void Draft_42d070(char* veh, char* target) {
    unsigned char b = (unsigned char)veh[0x513];
    if ((b != 4 && b != 0) || gPrevTimeInMs_427520 / 250 == gTimeInMs_427520 / 250)
        return;
    float* tp = EntityPos_427520(target);
    float* vp = EntityPos_427520(veh);
    float dx = vp[0] - tp[0], dy = vp[1] - tp[1], dz = vp[2] - tp[2];
    if ((float)sqrt(dx * dx + dy * dy + dz * dz) >= 8e+01f)
        return;
    float* m = *(float**)(veh + 0x14);
    float p2[3] = {vp[0] + m[4], vp[1] + m[5], vp[2] + m[6]};
    if (Ext_411380(vp, p2, tp) < (float)7.0) {
        float side = (float)1.5;
        float ox = m[0] * side, oy = m[1] * side, oz = m[2] * side;
        if ((gTimeInMs_427520 / 250) & 1) {
            ox = -ox;
            oy = -oy;
            oz = -oz;
        }
        float fwd = (float)4.0;
        Ext_76aeb0(veh, 0x13,
                   vp[0] + ox + m[4] * fwd,
                   vp[1] + oy + m[5] * fwd,
                   vp[2] + oz + m[6] * fwd,
                   1.0f, m + 4, 0);
    }
}

// 0x42d630
void* Draft_42d630(int modelIndex, float tx, float ty, float tz) {
    unsigned node1 = 0xffff, node2 = 0xffff;
    float* pc = Ext_560f20(gCurrentPlayer_427520);
    float spawnPos[3];
    float t = 0.0f;
    short tries = 0;
    bool ok = false;
    while (!ok) {
        if (tries > 4)
            return 0;
        if (Ext_425a60(pc[0], pc[1], pc[2], gFlt_8a2480, gFlt_8a2480, gFlt_8a1dc8, 1,
                       gFlt_8a2420, gFlt_8a2420, spawnPos, &node1, &node2, &t, 0, 0)) {
            if (!(gPathNodes_427520[node1 & 0xffff][(node1 >> 16) * 0x1c + 0x18] & 0x80)) {
                short count = 0;
                Ext_581ea0(spawnPos, gFlt_8a1f80, 1, &count, 2, 0, 0, 1, 1, 0, 0);
                if (count == 0)
                    ok = true;
            }
        }
        tries++;
    }
    if (tries > 4)
        return 0;
    void* mem = Ext_71d270(0x988);
    char* veh = mem ? (char*)((CVehicle_427520*)mem)->CtorAutomobile(modelIndex, 1, true) : 0;
    float* vp = EntityPos_427520(veh);
    vp[0] = spawnPos[0];
    vp[1] = spawnPos[1];
    vp[2] = spawnPos[2];
    float dx = tx - spawnPos[0], dy = ty - spawnPos[1];
    float len = (float)sqrt(dx * dx + dy * dy);
    if (len == 0.0f) {
        dx = 1.0f;
    } else {
        dx /= len;
        dy /= len;
    }
    float* m = *(float**)(veh + 0x14);
    m[4] = dx;
    m[5] = dy;
    m[6] = 0.0f;
    m[0] = dy;
    m[1] = -dx;
    m[2] = 0.0f;
    m[8] = 0.0f;
    m[9] = 0.0f;
    m[10] = 1.0f;
    float scale = (float)gDbl_8a1ed8;
    float z1 = *(short*)(gPathNodes_427520[node1 & 0xffff] + (node1 >> 16) * 0x1c + 12) * scale;
    float z2 = *(short*)(gPathNodes_427520[node2 & 0xffff] + (node2 >> 16) * 0x1c + 12) * scale;
    spawnPos[2] = (1.0f - t) * z1 + t * z2;
    float bestZ = gFlt_8a247c;
    char cp[0x2c];
    void* hit = 0;
    if (Ext_5807f0(spawnPos, gFlt_8a2444, cp, &hit, 1, 0, 0, 0, 1, 0, 0))
        bestZ = *(float*)(cp + 8);
    if (Ext_5807f0(spawnPos, gFlt_8a2478, cp, &hit, 1, 0, 0, 0, 1, 0, 0)) {
        float cz = *(float*)(cp + 8);
        if (fabs(cz - spawnPos[2]) < fabs(bestZ - spawnPos[2]))
            bestZ = cz;
    }
    if (bestZ != (float)gDbl_8a2470) {
        spawnPos[2] = ((CVehicle_427520*)veh)->GetHeightAboveRoad() + bestZ;
        ((CPlaceable_427520*)veh)->SetPosn(spawnPos);
        float v0 = (float)(gDbl_8a2468 * gDbl_8a1dd8);
        *(float*)(veh + 0x44) = v0;
        *(float*)(veh + 0x48) = v0;
        *(float*)(veh + 0x4c) = v0;
        ((CVehicle_427520*)veh)->SetupSuspensionLines();
        Ext_57c410(veh);
        switch (modelIndex) {
            case 0x197:
                veh[0x428] |= 4;
                gNumFiretrucks_9e0bec++;
                Ext_41d4b0(veh);
                veh[0x42d] |= 0x80;
                return veh;
            case 0x1a0:
                veh[0x428] |= 2;
                gNumAmbulances_9e0be8++;
                Ext_41d350(veh);
                veh[0x42d] |= 0x80;
                return veh;
            case 0x1ab:
            case 0x20b:
            case 0x254:
            case 0x255:
            case 0x256:
            case 599:
                Ext_41cf20(veh, 0);
                veh[0x42d] |= 0x80;
                break;
        }
        return veh;
    }
    ((void(__thiscall*)(void*, int))(*(void***)veh)[0])(veh, 1);
    return 0;
}

// 0x42e0f0
int Draft_42e0f0(char* veh, int a2) {
    if (g_c98fa8 != 0.0f && (a2 < 0xe || a2 > 0x17)) {
        float rr = (float)((unsigned short)Ext_853e0c() * gDbl_8a1cf8);
        if ((int)(rr * gDbl_8a1de8) != 0) // 0x853e30 = _ftol
            return 0;
    }
    int model = Ext_422b70(1);
    if (model < 0 || gStreamingInfo_95c8b0[model * 0x14] != 1)
        return 0;
    char* police = (char*)Ext_422640(model, 1);
    if (!police)
        return 0;
    float tmpPos[3];
    float* sp = ((CVehicle_427520*)veh)->GetSpawnPos(tmpPos);
    float pos[3] = {sp[0], sp[1], sp[2]};
    float bestZ = gFlt_8a247c;
    char cp[0x2c];
    void* hit = 0;
    if (Ext_5807f0(pos, gFlt_8a2444, cp, &hit, 1, 0, 0, 0, 1, 0, 0))
        bestZ = *(float*)(cp + 8);
    if (Ext_5807f0(pos, gFlt_8a2478, cp, &hit, 1, 0, 0, 0, 1, 0, 0)) {
        float cz = *(float*)(cp + 8);
        if (fabs(cz - pos[2]) < fabs(bestZ - pos[2]))
            bestZ = cz;
    }
    if (bestZ <= (float)gDbl_8a2470) {
        pos[2] = ((float(__thiscall*)(char*))(*(void***)police)[0x35])(police) + bestZ;
        float rad = *(float*)(*(char**)(gModelInfos_427520[*(short*)(police + 0x22)] + 0x14) + 0x24);
        short count = 1;
        if (((CVehicle_427520*)police)->IsOnScreen() || !gCamera_427520.Func_421f00(pos, rad)) {
            Ext_581ea0(pos, rad, 1, &count, 2, 0, 0, 1, 1, 0, 0);
        }
        if (count == 0) {
            veh[0x36] = (veh[0x36] & 7) | 0x18;
            veh[0x3b9] = 2;
            veh[0x42e] |= 8;
            unsigned char spd = (unsigned char)(int)((float)(unsigned char)veh[0x3d0] + gFlt_8a1f80);
            veh[0x3d0] = (char)spd;
            float fwd[3];
            ((CPlaceable_427520*)veh)->GetForward(fwd);
            float k = (float)spd * (float)gDbl_8a2490;
            *(float*)(veh + 0x44) = fwd[0] * k;
            *(float*)(veh + 0x48) = fwd[1] * k;
            *(float*)(veh + 0x4c) = fwd[2] * k;
            Ext_422980(veh, a2, 2, 1, 1, 99);
            ((CPlaceable_427520*)police)->CopyMatrix(*(void**)(veh + 0x14));
            ((CPlaceable_427520*)police)->SetPosn(pos);
            *(float*)(police + 0x44) = *(float*)(veh + 0x44);
            *(float*)(police + 0x48) = *(float*)(veh + 0x48);
            *(float*)(police + 0x4c) = *(float*)(veh + 0x4c);
            police[0x42c] |= 1;
            police[0x36] = (police[0x36] & 7) | 0x18;
            ((CVehicle_427520*)police)->SetSirenOrAlarm(1);
            Ext_57c410(police);
            if (*(int*)(police + 0x590) == 9)
                ((CVehicle_427520*)police)->SetupBikeSuspension();
            else
                ((CVehicle_427520*)police)->SetupSuspensionLines();
            Ext_41cf20(police, 1);
            *(unsigned*)(*(char**)(veh + 0x460) + 0x478) |= 0x800;
            for (int i = 0; i < (unsigned char)veh[0x488]; ++i) {
                char* pass = *(char**)(veh + 0x464 + i * 4);
                if (pass)
                    *(unsigned*)(pass + 0x478) |= 0x800;
            }
            void* tmem = Ext_639c00(0x24);
            void* task = tmem ? ((CTask_427520*)tmem)->CtorKillPedOnFoot(police, 0, gFlt_8a1f80) : 0;
            char* pdrv = *(char**)(police + 0x460);
            ((CTaskManager_427520*)(*(char**)(pdrv + 0x47c) + 4))->SetTask(task, 4, false);
            void* evBuf[12];
            ((CEvent_427520*)evBuf)->CtorAcquaintance(*(void**)(veh + 0x460));
            evBuf[0] = &gVtbl_CEventAcquaintancePedHate;
            *(short*)((char*)evBuf + 0xe) = 0x451;
            ((CEvent_427520*)(*(char**)(pdrv + 0x47c) + 0x20))->AddEvent(evBuf, false);
            police[0x42c] |= 0x40;
            *(unsigned short*)(police + 0x4a6) = 0xff;
            evBuf[0] = &gVtbl_CEventAcquaintancePedHate;
            ((CEvent_427520*)evBuf)->DtorAcquaintance();
            return 1;
        }
    }
    ((void(__thiscall*)(void*, int))(*(void***)police)[0])(police, 1);
    return 0;
}

// 0x42e580
char Draft_42e580(char* veh, int a2) {
    char spawnedAny = 0;
    float rr = (float)((unsigned short)Ext_853e0c() * gDbl_8a1cf8);
    int r = (int)(rr * gDbl_8a2228); // 0x853e30 = _ftol
    float rad = *(float*)(*(char**)(gModelInfos_427520[*(short*)(veh + 0x22)] + 0x14) + 0x24);
    *(short*)(veh + 0x45e) = *(short*)(veh + 0x20);
    int num = (r > 0x32 ? 1 : 0) + 2;
    char* prev = veh;
    for (int i = 0; i < num; ++i) {
        char* car = (char*)Ext_422640(*(short*)(veh + 0x22), 1);
        if (!car)
            continue;
        float* m = *(float**)(veh + 0x14);
        float spacing = (rad + rad + (float)gDbl_8a2378) * (float)(i + 1);
        float* vp = ((CPlaceable_427520*)veh)->GetPosition();
        float pos[3] = {
            vp[0] - spacing * m[4],
            vp[1] - spacing * m[5],
            vp[2] - spacing * m[6]};
        float bestZ = gFlt_8a247c;
        char cp[0x2c];
        void* hit = 0;
        if (Ext_5807f0(pos, gFlt_8a2444, cp, &hit, 1, 0, 0, 0, 1, 0, 0))
            bestZ = *(float*)(cp + 8);
        if (Ext_5807f0(pos, gFlt_8a2478, cp, &hit, 1, 0, 0, 0, 1, 0, 0)) {
            float cz = *(float*)(cp + 8);
            if (fabs(cz - pos[2]) < fabs(bestZ - pos[2]))
                bestZ = cz;
        }
        if (bestZ <= (float)gDbl_8a2470) {
            pos[2] = ((float(__thiscall*)(char*))(*(void***)car)[0x35])(car) + bestZ;
            short count = 0;
            Ext_581ea0(pos, rad, 1, &count, 2, 0, 0, 1, 1, 0, 0);
            if (count == 0) {
                if (!spawnedAny) {
                    float spd = (float)(unsigned char)veh[0x3d0];
                    veh[0x36] = (veh[0x36] & 7) | 0x18;
                    veh[0x3b9] = 2;
                    float fwd[3];
                    ((CPlaceable_427520*)veh)->GetForward(fwd);
                    float k = spd * (float)gDbl_8a2490;
                    *(float*)(veh + 0x44) = fwd[0] * k;
                    *(float*)(veh + 0x48) = fwd[1] * k;
                    *(float*)(veh + 0x4c) = fwd[2] * k;
                }
                ((CPlaceable_427520*)car)->CopyMatrix(*(void**)(veh + 0x14));
                float* cp2 = EntityPos_427520(car);
                cp2[0] = pos[0];
                cp2[1] = pos[1];
                cp2[2] = pos[2];
                *(float*)(car + 0x44) = *(float*)(veh + 0x44);
                *(float*)(car + 0x48) = *(float*)(veh + 0x48);
                *(float*)(car + 0x4c) = *(float*)(veh + 0x4c);
                car[0x42b] |= 8;
                car[0x36] = (veh[0x36] & 0xf8) | (car[0x36] & 7);
                Ext_57c410(car);
                if (*(int*)(car + 0x590) == 9)
                    ((CVehicle_427520*)car)->SetupBikeSuspension();
                else if (*(int*)(car + 0x590) == 0)
                    ((CVehicle_427520*)car)->SetupSuspensionLines();
                Ext_422980(car, a2, 0, 1, 0, 99);
                void* tmem = Ext_639c00(0x24);
                void* task = tmem ? ((CTask_427520*)tmem)->CtorKillPedOnFoot(car, 0, gFlt_8a1f80) : 0;
                char* cdrv = *(char**)(car + 0x460);
                ((CTaskManager_427520*)(*(char**)(cdrv + 0x47c) + 4))->SetTask(task, 4, false);
                car[0x3d0] = veh[0x3d0];
                float f = *(float*)(veh + 0x3c8) - (float)i;
                *(float*)(car + 0x3c8) = f < 0.0f ? 0.0f : f;
                car[0x3b9] = veh[0x3b9];
                car[0x3ba] = veh[0x3ba];
                *(short*)(car + 0x20) = *(short*)(veh + 0x20);
                *(unsigned short*)(car + 0x45e) = *(unsigned short*)(veh + 0x45e);
                *(char**)(car + 0x41c) = prev;
                ((CPlaceable_427520*)prev)->RegisterReference(car + 0x41c);
                spawnedAny = 1;
                prev = car;
                continue;
            }
        }
        ((void(__thiscall*)(void*, int))(*(void***)car)[0])(car, 1);
    }
    return spawnedAny;
}

// 0x42ea20
bool Draft_42ea20(float maxDist) {
    CPool_42e* pool = gVehiclePool;
    for (int i = pool->size; i > 0;) {
        --i;
        if (pool->flags[i] & 0x80)
            continue;
        char* v = pool->objects + i * 0xa18;
        if (!v || !(v[0x428] & 1))
            continue;
        switch (v[0x3ba]) {
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 0x15:
            case 0x17:
            case 0x1a:
            case 0x23:
            case 0x28:
            case 0x2b:
            case 0x2c:
            case 0x3b:
            case 0x40: {
                float* vp = EntityPos_427520(v);
                float ppos[3];
                float* pp = Ext_560ce0(ppos, -1);
                float dx = pp[0] - vp[0], dy = pp[1] - vp[1], dz = pp[2] - vp[2];
                if ((float)sqrt(dx * dx + dy * dy + dz * dz) <= maxDist)
                    return true;
                break;
            }
        }
    }
    return false;
}

// 0x4312e0
void Draft_4312e0(char* veh) {
    float* vp = EntityPos_427520(veh);
    float ppos[3];
    float* pp = Ext_560ce0(ppos, -1);
    float dx = pp[0] - vp[0], dy = pp[1] - vp[1];
    float angle = Ext_54cbd0(dx, dy);
    float dist = (float)sqrt(dx * dx + dy * dy);
    *(float*)(veh + 0x9a8) = pp[2];
    *(float*)(veh + 0x3ec) = pp[0];
    *(float*)(veh + 0x3f0) = pp[1];
    *(float*)(veh + 0x3f4) = pp[2];
    if (veh[0x3ba] == 0x17) {
        if (dist < (float)15.0)
            veh[0x3ba] = 0x38;
        dist += (float)50.0;
    } else if (veh[0x3ba] == 0x38) {
        if (dist > 18.0f)
            veh[0x3ba] = 0x17;
        angle += (float)3.1415927410125732;
    }
    Draft_42b6c0(veh, angle, dist, 0);
    char* pv = Ext_560df0(-1);
    Draft_42b0f0(veh, pv);
    Draft_42d070(veh, pv);
}

// 0x431b00
int Draft_431b00(int modelIndex, float x, float y, float z) {
    if (gStreamingInfo_95c8b0[modelIndex * 0x14] != 1)
        return 0;
    char* veh = (char*)Draft_42d630(modelIndex, x, y, z);
    if (!veh)
        return 0;
    *(float*)(veh + 0x3ec) = x;
    *(float*)(veh + 0x3f0) = y;
    *(float*)(veh + 0x3f4) = z;
    char r = Ext_4317b0(veh, &x, 0, 0);
    veh[0x3ba] = (r != 0) ? 9 : 8;
    return 1;
}

// 0x434f80
void Draft_434f80(char* veh, float* steer, float* gas, float* brake, char* handbrake) {
    int idx = veh[0x424];
    if (idx < 0 || gPlaybackBuf_9f5200[idx] == 0) {
        *brake = 0.0f;
        *gas = 0.0f;
        *steer = 0.0f;
        *handbrake = 0;
        veh[0x3ba] = 0xb;
        return;
    }
    if (gPlaybackPaused_9f50d0[idx] != 0) {
        *gas = 0.0f;
        *steer = 0.0f;
        *brake = 0.5f;
        *handbrake = 0;
        return;
    }
    unsigned& off = gPlaybackOffset_9f51c0[idx];
    char* rec = (char*)(gPlaybackBuf_9f5200[idx] + off);
    float* vp = EntityPos_427520(veh);
    for (;;) {
        float dx1 = *(float*)(rec + 0x14) - vp[0], dy1 = *(float*)(rec + 0x18) - vp[1];
        float d1 = (float)sqrt(dx1 * dx1 + dy1 * dy1);
        float dx2 = *(float*)(rec + 0x34) - vp[0], dy2 = *(float*)(rec + 0x38) - vp[1];
        float d2 = (float)sqrt(dx2 * dx2 + dy2 * dy2);
        if (d1 >= 1e+01f && d1 <= d2)
            break;
        off += 0x20;
        if (off >= gPlaybackSize_9f5180[idx] - 0x20) {
            Ext_45dd00(idx);
            veh[0x424] = -1;
            *brake = 0.0f;
            *gas = 0.0f;
            *steer = 0.0f;
            *handbrake = 0;
            veh[0x3ba] = 0xb;
            return;
        }
        rec = (char*)(gPlaybackBuf_9f5200[idx] + off);
        vp = ((CPlaceable_427520*)veh)->GetPosition();
    }
    float* m = *(float**)(veh + 0x14);
    float curAngle = Ext_54cbd0(m[4], m[5]);
    float targetAngle = Ext_54cbd0(*(float*)(rec + 0x14) - vp[0], *(float*)(rec + 0x18) - vp[1]);
    float desired = Ext_4347f0(veh, 0, targetAngle, curAngle, 2.0f);
    float st = WrapAngle_427520(desired - curAngle);
    float maxSt = Func_429a70_41e(veh);
    if (st < -maxSt) st = -maxSt;
    if (st > maxSt) st = maxSt;
    float recSpd = (float)sqrt(*(float*)(rec + 0x04) * *(float*)(rec + 0x04) +
                               *(float*)(rec + 0x08) * *(float*)(rec + 0x08));
    float wantSpd = gPlaybackSpeed_9f5100[idx] * (float)60.0 * recSpd;
    if (off < 0x321 && wantSpd <= 5.0f)
        wantSpd = 5.0f;
    float curSpd = (float)sqrt(*(float*)(veh + 0x44) * *(float*)(veh + 0x44) +
                               *(float*)(veh + 0x48) * *(float*)(veh + 0x48)) *
                   (float)60.0;
    float diff = wantSpd - curSpd;
    *brake = 0.0f;
    if (diff <= 0.0f) {
        *gas = 0.0f;
        float br = -diff / (float)20.0;
        if (br > (float)0.5) br = (float)0.5;
        *brake = br;
    } else if (curSpd < 2.0f) {
        float g = diff * (float)0.25;
        *gas = g > 1.0f ? 1.0f : g;
    } else {
        float g = diff * (float)0.125;
        *gas = g > 1.0f ? 1.0f : g;
    }
    *steer = st;
    *handbrake = 0;
}

// 0x4358d0
void Draft_4358d0(char* veh, int a2, float tx, float ty, float vx, float vy,
                  float* steer, float* gas, float* brake, char* handbrake) {
    float vlen = (float)sqrt(vx * vx + vy * vy);
    if (gFlt_8a2560 < vlen) {
        double k = gDbl_8a2558 / vlen;
        vx = (float)(vx * k);
        vy = (float)(vy * k);
    }
    tx = (float)(tx + vx * gDbl_8a1d30);
    float ny = (float)(ty + vy * gDbl_8a1d30);
    veh[0x3b9] = 2;
    Ext_435500(veh, 0, tx, ny, steer, gas, brake, handbrake);
#define POS_4358D0(v) (*(char**)(v + 0x14) ? (float*)(*(char**)(v + 0x14) + 0x30) : (float*)(v + 4))
    float dist = (ny - POS_4358D0(veh)[1]) * (ny - POS_4358D0(veh)[1]) + (tx - POS_4358D0(veh)[0]) * (tx - POS_4358D0(veh)[0]);
#undef POS_4358D0
    if (dist < gDbl_8a2458) {
        veh[0x3ba] = (veh[0x3ba] == 0x12) ? 0x13 : 6;
    }
}

// 0x4359f0
void Draft_4359f0(char* veh, char* target, float offX, float offY,
                  float* steer, float* gas, float* brake, char* handbrake) {
    float localOff[3] = {offX, offY, 0.0f};
    float worldOff[3];
    Ext_5b3320(worldOff, *(void**)(target + 0x14), localOff);
    float tx = worldOff[0] + *(float*)(target + 0x44);
    float ty = worldOff[1] + *(float*)(target + 0x48);
    *handbrake = 0;
    float* m = *(float**)(veh + 0x14);
    float fx = m[4], fy = m[5];
    float flen = (float)sqrt(fx * fx + fy * fy);
    if (flen == 0.0f) {
        fx = 1.0f;
    } else {
        fx /= flen;
        fy /= flen;
    }
    float* tm = *(float**)(target + 0x14);
    float aimX = tx + tm[4] * (float)3.0;
    float aimY = ty + tm[5] * (float)3.0;
    float* vp = EntityPos_427520(veh);
    float curAngle = Ext_54cbd0(fx, fy);
    float targetAngle = Ext_54cbd0(aimX - vp[0], aimY - vp[1]);
    float desired = Ext_4347f0(veh, 0, targetAngle, curAngle, 1.0f);
    float st = WrapAngle_427520(desired - curAngle);
    float maxSt = Func_429a70_41e(veh);
    if (st < -maxSt) st = -maxSt;
    if (st > maxSt) st = maxSt;
    Ext_54cbd0(tx - vp[0], ty - vp[1]);
    float fwdDist = (tx - vp[0]) * fx + (ty - vp[1]) * fy;
    float dist = (float)sqrt((tx - vp[0]) * (tx - vp[0]) + (ty - vp[1]) * (ty - vp[1]));
    float wantSpd;
    if (fwdDist <= 0.5f) {
        if (dist < (float)15.0) {
            *steer = 0.0f;
            *gas = 0.0f;
            *brake = (fwdDist >= -3.0f) ? 0.1f : 1.0f;
            return;
        }
        wantSpd = 8.0f;
    } else {
        float tSpd = (float)sqrt(*(float*)(target + 0x44) * *(float*)(target + 0x44) +
                                 *(float*)(target + 0x48) * *(float*)(target + 0x48)) *
                     (float)60.0;
        if (dist >= (float)15.0) {
            wantSpd = 3e+02f;
        } else {
            float extra = (fwdDist - (float)0.5) - (float)0.10000000149011612;
            if (extra > (float)4.0) extra = (float)4.0;
            wantSpd = dist * (float)3.5;
            if (wantSpd < tSpd + extra)
                wantSpd = tSpd + extra;
        }
        if (wantSpd > tSpd + (float)10.0)
            wantSpd = tSpd + (float)10.0;
    }
    float curSpd = (float)sqrt(*(float*)(veh + 0x44) * *(float*)(veh + 0x44) +
                               *(float*)(veh + 0x48) * *(float*)(veh + 0x48)) *
                   (float)60.0;
    float diff = wantSpd - curSpd;
    *brake = 0.0f;
    if (diff <= 0.0f) {
        *gas = 0.0f;
        float br = -diff / (float)20.0;
        *brake = br > (float)0.5 ? (float)0.5 : br;
        *steer = st;
        return;
    }
    if (curSpd >= (float)25.0) {
        *gas = 1.0f;
    } else {
        float g = diff / (float)10.0;
        *gas = g > 1.0f ? 1.0f : g;
    }
    *steer = st;
}

// 0x435f40
void Draft_435f40(char* veh, float* steer, float* gas, float* brake, char* handbrake) {
    unsigned n1 = *(unsigned*)(veh + 0x394);
    unsigned n0 = *(unsigned*)(veh + 0x390);
    if (!gPathNodes_427520[n1 & 0xffff] || !gPathNodes_427520[n0 & 0xffff]) {
        veh[0x3ba] = 0xb;
        *brake = 0.0f;
        *gas = 0.0f;
        *steer = 0.0f;
        return;
    }
    char* p1 = gPathNodes_427520[n1 & 0xffff] + (n1 >> 16) * 0x1c;
    char* p0 = gPathNodes_427520[n0 & 0xffff] + (n0 >> 16) * 0x1c;
    float scale = (float)0.125;
    float tx, ty;
    if (veh[0x3ba] == 0x2e) {
        CVector_427520 d = {
            *(short*)(p1 + 8) * scale - *(short*)(p0 + 8) * scale,
            *(short*)(p1 + 10) * scale - *(short*)(p0 + 10) * scale,
            0.0f};
        d.Normalise();
        tx = *(short*)(p1 + 8) * scale + d.x;
        ty = *(short*)(p1 + 10) * scale + d.y;
    } else {
        tx = *(short*)(p1 + 8) * scale;
        ty = *(short*)(p1 + 10) * scale;
    }
    Ext_435500(veh, 0, tx, ty, steer, gas, brake, handbrake);
    if ((unsigned char)veh[0x3d0] > 7)
        veh[0x3d0] = 8;
    float* vp = EntityPos_427520(veh);
    float dist = (float)sqrt((tx - vp[0]) * (tx - vp[0]) + (ty - vp[1]) * (ty - vp[1]));
    if (veh[0x3ba] == 0x2e) {
        if (dist < 4.0f)
            veh[0x3ba] = 0x32;
    } else if (dist < 2.0f) {
        veh[0x428] &= 0xaf;
        veh[0x3ba] = 0xb;
        char* drv = *(char**)(veh + 0x460);
        if (drv) {
            void* tm = Ext_639c00(0x14);
            void* t = tm ? ((CTask_427520*)tm)->CtorLeaveAnyCar(0, true, false) : 0;
            ((CTaskManager_427520*)(*(char**)(drv + 0x47c) + 4))->SetTask(t, 3, false);
        }
        for (int i = 0; i < 8; ++i) {
            char* pass = *(char**)(veh + 0x464 + i * 4);
            if (pass) {
                void** tm = (void**)Ext_639c00(0x14);
                if (tm) {
                    ((CTask_427520*)tm)->CtorComplexBase();
                    tm[0] = &gVtbl_CTaskComplexLeaveAnyCar;
                    tm[3] = 0;
                    *(unsigned short*)(tm + 4) = 1;
                }
                ((CTaskManager_427520*)(*(char**)(pass + 0x47c) + 4))->SetTask(tm, 3, false);
            }
        }
    }
}

// 0x4362e0
void Draft_4362e0(char* veh, float* steer, float* gas, float* brake, char* handbrake) {
    unsigned n1 = *(unsigned*)(veh + 0x394);
    unsigned n0 = *(unsigned*)(veh + 0x390);
    if (!gPathNodes_427520[n1 & 0xffff] || !gPathNodes_427520[n0 & 0xffff]) {
        veh[0x3ba] = 0xb;
        *brake = 0.0f;
        *gas = 0.0f;
        *steer = 0.0f;
        return;
    }
    float scale = (float)0.125;
    char* p1 = gPathNodes_427520[n1 & 0xffff] + (n1 >> 16) * 0x1c;
    char* p0 = gPathNodes_427520[n0 & 0xffff] + (n0 >> 16) * 0x1c;
    if (veh[0x3ba] == 0x2d) {
        float a[3] = {*(short*)(p1 + 8) * scale, *(short*)(p1 + 10) * scale, 0.0f};
        float b[3] = {*(short*)(p0 + 8) * scale, *(short*)(p0 + 10) * scale, 0.0f};
        float* vp = EntityPos_427520(veh);
        float c[3] = {vp[0], vp[1], 0.0f};
        if (Ext_411380(a, b, c) < 6.0f)
            veh[0x3ba] = 0x31;
    }
    char* tgt = (veh[0x3ba] == 0x2d) ? p0 : p1;
    float tx = *(short*)(tgt + 8) * scale;
    float ty = *(short*)(tgt + 10) * scale;
    Ext_435500(veh, 0, tx, ty, steer, gas, brake, handbrake);
    if ((unsigned char)veh[0x3d0] > 7)
        veh[0x3d0] = 8;
    float* vp = EntityPos_427520(veh);
    float dx = *(short*)(p1 + 8) * scale - vp[0];
    float dy = *(short*)(p1 + 10) * scale - vp[1];
    if ((float)sqrt(dx * dx + dy * dy) < 2.0f) {
        veh[0x3dc] |= 2;
        veh[0x428] &= 0xaf;
        veh[0x3ba] = 0xb;
        char* drv = *(char**)(veh + 0x460);
        if (drv) {
            void** tm = (void**)Ext_639c00(0x14);
            if (tm) {
                ((CTask_427520*)tm)->CtorComplexBase();
                tm[0] = &gVtbl_CTaskComplexLeaveAnyCar;
                tm[3] = 0;
                *(unsigned short*)(tm + 4) = 1;
            }
            ((CTaskManager_427520*)(*(char**)(drv + 0x47c) + 4))->SetTask(tm, 3, false);
        }
        for (int i = 0; i < 8; ++i) {
            char* pass = *(char**)(veh + 0x464 + i * 4);
            if (pass) {
                void** tm = (void**)Ext_639c00(0x14);
                if (tm) {
                    ((CTask_427520*)tm)->CtorComplexBase();
                    tm[0] = &gVtbl_CTaskComplexLeaveAnyCar;
                    tm[3] = 0;
                    *(unsigned short*)(tm + 4) = 1;
                }
                ((CTaskManager_427520*)(*(char**)(pass + 0x47c) + 4))->SetTask(tm, 3, false);
            }
        }
    }
}

// 0x437e00
void Draft_437e00(char* veh, float* steer, float* gas, float* brake, char* handbrake) {
    char clamped = 0;
    if (Ext_4239c0(veh))
        return;
    float* m = *(float**)(veh + 0x14);
    float fwdSpd = (m[5] * *(float*)(veh + 0x48) + m[4] * *(float*)(veh + 0x44) + m[6] * *(float*)(veh + 0x4c)) * (float)60.0;
    float fx = m[4], fy = m[5];
    float flen = (float)sqrt(fx * fx + fy * fy);
    if (flen == 0.0f) {
        fx = 1.0f;
    } else {
        fx /= flen;
        fy /= flen;
    }
    unsigned short linkA = *(unsigned short*)(veh + 0x3a4);
    unsigned short linkB = *(unsigned short*)(veh + 0x3a6);
    if (!gPathNodes_427520[linkA >> 10] || !gPathNodes_427520[linkB >> 10]) {
        *brake = 1.0f;
        *gas = 0.0f;
        *steer = 0.0f;
        *handbrake = 0;
        return;
    }
    float scale = (float)0.125;
    short* la = (short*)(gCarPathLinks_427520[linkA >> 10] + (linkA & 0x3ff) * 0xe);
    short* lb = (short*)(gCarPathLinks_427520[linkB >> 10] + (linkB & 0x3ff) * 0xe);
    float ax = la[0] * scale, ay = la[1] * scale;
    float bx = lb[0] * scale, by = lb[1] * scale;
    float* vp = EntityPos_427520(veh);
    float dx = vp[0] - ax, dy = vp[1] - ay;
    float distA = (float)sqrt(dx * dx + dy * dy);
    float sx = bx - ax, sy = by - ay;
    float segLen = (float)sqrt(sx * sx + sy * sy);
    float dot = sx * dx + sy * dy;
    if (distA < 8.0f || (dot > 0.0f && distA < 12.0f) ||
        dot / (segLen * distA) > (float)0.699999988079071 || linkB == linkA) {
        short* pathCount = (short*)(veh + 0x418);
        if (*pathCount < 4) {
            gPathFind_427520.DoPathSearch(
                0, vp[0], vp[1], vp[2], *(unsigned*)(veh + 0x394),
                *(float*)(veh + 0x3ec), *(float*)(veh + 0x3f0), *(float*)(veh + 0x3f4),
                (unsigned*)(veh + 0x3f8), pathCount, 8, 0, 999999.9f, 0, 999999.9f,
                ((unsigned char)veh[0x3db] >> 6) & 1, gForbiddenNode_914840,
                *(short*)(veh + 0x22) == 0x21b, false);
            if (*pathCount > 0) {
                ((CAutoPilot_427520*)(veh + 0x390))->PopPathNode();
                if (*pathCount > 0 && ((CNodeAddress_427520*)(veh + 0x394))->Func_421a90(veh + 0x3f8))
                    ((CAutoPilot_427520*)(veh + 0x390))->PopPathNode();
            }
            if (*pathCount < 1) {
                veh[0x3ba] = 9;
                Ext_435500(veh, 0, *(float*)(veh + 0x3ec), *(float*)(veh + 0x3f0), steer, gas, brake, handbrake);
                return;
            }
        }
        *(unsigned*)(veh + 0x398) = *(unsigned*)(veh + 0x390);
        *(unsigned*)(veh + 0x390) = *(unsigned*)(veh + 0x394);
        *(unsigned*)(veh + 0x394) = *(unsigned*)(veh + 0x3f8);
        ((CAutoPilot_427520*)(veh + 0x390))->PopPathNode();
        *(unsigned short*)(veh + 0x3a8) = *(unsigned short*)(veh + 0x3a4);
        veh[0x3b4] = veh[0x3b5];
        veh[0x3b5] = veh[0x3b6];
        *(unsigned short*)(veh + 0x3a4) = *(unsigned short*)(veh + 0x3a6);
        veh[0x3b7] = veh[0x3b8];
        unsigned cur = *(unsigned*)(veh + 0x390);
        unsigned area = cur & 0xffff;
        int base = *(short*)(gPathNodes_427520[area] + (cur >> 16) * 0x1c + 0x10);
        int k = 0;
        while (gPathLinks_427520[area][base + k] != *(unsigned*)(veh + 0x394))
            k++;
        *(unsigned short*)(veh + 0x3a6) = gPathCarLinks_427520[area][base + k];
        if (*(unsigned short*)(veh + 0x390) < *(unsigned short*)(veh + 0x394) ||
            (*(unsigned short*)(veh + 0x390) == *(unsigned short*)(veh + 0x394) &&
             *(unsigned short*)(veh + 0x392) < *(unsigned short*)(veh + 0x396))) {
            veh[0x3b6] = -1;
        } else {
            veh[0x3b6] = 1;
        }
    }
    unsigned short links[8];
    char dirs[8];
    unsigned nodes[5];
    for (int i = 0; i < 8; ++i) {
        links[i] = 0xffff;
        dirs[i] = 1;
    }
    links[0] = *(unsigned short*)(veh + 0x3a4);
    dirs[0] = veh[0x3b5];
    links[1] = *(unsigned short*)(veh + 0x3a6);
    dirs[1] = veh[0x3b6];
    nodes[0] = *(unsigned*)(veh + 0x394);
    for (int i = 0; i < 4; ++i) {
        unsigned cand = *(unsigned*)(veh + 0x3f8 + i * 4);
        if (i < *(short*)(veh + 0x418) && (short)cand != -1) {
            nodes[i + 1] = cand;
            unsigned short outL = 0xffff;
            gPathFind_427520.FindCarPathLink(&outL, nodes[i], cand);
            links[i + 2] = outL;
            unsigned a0 = nodes[i], a1 = cand;
            if ((unsigned short)a0 < (unsigned short)a1 ||
                ((unsigned short)a0 == (unsigned short)a1 && (unsigned short)(a0 >> 16) < (unsigned short)(a1 >> 16)))
                dirs[i + 2] = -1;
            else
                dirs[i + 2] = 1;
        } else {
            nodes[i + 1] = 0xffff;
            links[i + 2] = 0xffff;
        }
    }
    float speedFactor = 1.0f;
    float desiredAngle = 0.0f;
    float turnAngle = 0.0f, turnDist = 0.0f;
    float corner[3] = {0.0f, 0.0f, 0.0f};
    short turnLink = -1;
    for (int i = 0; i < 4; ++i) {
        if (Draft_429af0(veh, links[i], links[i + 1], links[i + 2], links[i + 3],
                         dirs[i], dirs[i + 1], dirs[i + 2], dirs[i + 3],
                         fwdSpd, &desiredAngle, &speedFactor, &turnAngle, &turnDist, corner)) {
            turnLink = (short)links[i];
            break;
        }
    }
    float curAngle = Ext_54cbd0(fx, fy);
    float px, py;
    if (turnLink == -1) {
        desiredAngle = curAngle;
        for (int i = 5; i >= 2; --i) {
            if (links[i] != 0xffff) {
                short* li = (short*)(gCarPathLinks_427520[links[i] >> 10] + (links[i] & 0x3ff) * 0xe);
                Ext_423bf0(veh, links[i], dirs[i], &desiredAngle, li[0] * scale, li[1] * scale);
            }
        }
        unsigned short lb2 = *(unsigned short*)(veh + 0x3a6);
        short* plb = (short*)(gCarPathLinks_427520[lb2 >> 10] + (lb2 & 0x3ff) * 0xe);
        Ext_423bf0(veh, lb2, veh[0x3b6], &desiredAngle, plb[0] * scale, plb[1] * scale);
        float t = Ext_423a40(veh, *(unsigned short*)(veh + 0x3a4));
        unsigned short la2 = *(unsigned short*)(veh + 0x3a4);
        short* pla = (short*)(gCarPathLinks_427520[la2 >> 10] + (la2 & 0x3ff) * 0xe);
        px = plb[0] * scale * (1.0f - t) + pla[0] * scale * t;
        py = plb[1] * scale * (1.0f - t) + pla[1] * scale * t;
    } else {
        if (*(short*)(veh + 0x3a4) != turnLink) {
            unsigned short lb2 = *(unsigned short*)(veh + 0x3a6);
            short* plb = (short*)(gCarPathLinks_427520[lb2 >> 10] + (lb2 & 0x3ff) * 0xe);
            Ext_423bf0(veh, lb2, veh[0x3b6], &desiredAngle, plb[0] * scale, plb[1] * scale);
        }
        float t = (float)((Ext_423a40(veh, *(unsigned short*)(veh + 0x3a4)) + 2.0) / 3.0);
        unsigned short la2 = *(unsigned short*)(veh + 0x3a4);
        unsigned short lb2 = *(unsigned short*)(veh + 0x3a6);
        short* pla = (short*)(gCarPathLinks_427520[la2 >> 10] + (la2 & 0x3ff) * 0xe);
        short* plb = (short*)(gCarPathLinks_427520[lb2 >> 10] + (lb2 & 0x3ff) * 0xe);
        px = plb[0] * scale * (1.0f - t) + pla[0] * scale * t;
        py = plb[1] * scale * (1.0f - t) + pla[1] * scale * t;
    }
    Ext_423bf0(veh, *(unsigned short*)(veh + 0x3a4), veh[0x3b5], &desiredAngle, px, py);
    desiredAngle = Ext_4347f0(veh, 0, desiredAngle, curAngle, 2.0f);
    float st = WrapAngle_427520(desiredAngle - curAngle);
    float vmag = (float)sqrt(*(float*)(veh + 0x44) * *(float*)(veh + 0x44) +
                             *(float*)(veh + 0x48) * *(float*)(veh + 0x48) +
                             *(float*)(veh + 0x4c) * *(float*)(veh + 0x4c));
    float maxSt = 0.2f;
    if (vmag <= 0.7f)
        maxSt = (float)0.8999999761581421 - vmag;
    if (maxSt > (float)0.699999988079071)
        maxSt = 0.7f;
    if (st < -maxSt) {
        clamped = 1;
        st = -maxSt;
    }
    if (st > maxSt) {
        clamped = 1;
        st = maxSt;
    }
    float stopFactor = 1.0f;
    if (Ext_4a38e0(veh)) {
        Ext_41cf00(veh);
        stopFactor = 0.0f;
    }
    if (stopFactor < speedFactor) speedFactor = stopFactor;
    float targetSpd = (float)(unsigned char)veh[0x3d0] * speedFactor;
    float diff = targetSpd - fwdSpd;
    *brake = 0.0f;
    if (targetSpd < (float)0.05000000074505806 && diff < (float)0.029999999329447746) {
        *brake = 1.0f;
        *gas = 0.0f;
        *steer = st;
        *handbrake = 0;
        return;
    }
    if (diff > 0.0f) {
        if (clamped && fwdSpd > (float)7.0) {
            *gas = 0.0f;
            *steer = st;
            *handbrake = 0;
            return;
        }
        if (fwdSpd >= 2.0f) {
            float g = diff * (float)0.125;
            *gas = g > 1.0f ? 1.0f : g;
        } else {
            float g = diff * (float)0.25;
            *gas = g > 1.0f ? 1.0f : g;
        }
        if (*(int*)(veh + 0x594) == 10 && diff > 3.0f && ((CBmx*)veh)->m_fControlPedaling <= 0.0f) {
            ((CBmx*)veh)->m_fControlPedaling = 15.0f;
        }
        *steer = st;
        *handbrake = 0;
        return;
    }
    *gas = 0.0f;
    float br;
    if (*(int*)(veh + 0x594) == 10) {
        br = -diff / (float)15.0;
        if (br > 1.0f) br = 1.0f;
    } else {
        br = -diff / (float)20.0;
        if (br > (float)0.5) br = (float)0.5;
    }
    *brake = br;
    *steer = st;
    *handbrake = 0;
}
