#include "Placeable.h"
#include "Matrix.h"
#include "Pool.h"
#include "Unk_422467.h"
#include "Vector.h"
#include <math.h>
#include <string.h>
#include <stdlib.h>
class CUnk_427520;
int Func_42b6c0(CUnk_427520*, float, float, int); // 0x42b6c0

// Unit 0x427520-0x439140 (start: low objmap boundary, cut by affinity): car generation (behaviour; names ours).

class CUnk_427520 { // placeholder: class unknown (row 0x427520)
public:
    char pad_0[0x9b4];
    float field_9b4; // +0x9b4
};

// 0x429a70
float Func_429a70_41e(char* v) {
    CVector* velocity = (CVector*)(v + 0x44);
    float speed = (float)sqrt(velocity->MagnitudeSqrInline());
    float angle = speed > 0.7f ? 0.2f : (float)((double)0.9f - speed);
    return angle > 0.7f ? 0.7f : angle;
}

extern char* gPathNodes_42d[];            // 0x9e7294 (ThePaths +0x804): 0x1c-byte nodes per area
extern unsigned* gPathLinks_42d[];        // 0x9e74d4 (+0xa44): link addresses per area
extern unsigned short* gPathCarLinks_42d[]; // 0x9e7834 (+0xda4): car path link index per link
extern int gVehiclePathNodeCount_42d[]; // 0x9e7b54 (count per area, used by the directed car-link search)
float DistToLine_42d(const CVector* a, const CVector* b, const CVector* p); // 0x415cd0
static short FirstLink_42d(unsigned a) { return *(short*)(gPathNodes_42d[a & 0xffff] + (a >> 16) * 0x1c + 0x10); }
static int NumLinks_42d(unsigned a) { return gPathNodes_42d[a & 0xffff][(a >> 16) * 0x1c + 0x18] & 0xf; }
struct CPathTileCoords_42d {
    int Column(float x); // 0x4511f0
    int Row(float y); // 0x451220
    float ColumnMin(int column); // 0x451250
    float RowMin(int row); // 0x451270
};
extern CPathTileCoords_42d gPathTileCoords_42d; // 0x9e6a90

static CVector LinkNodePosition_42d(const char* node) {
    const short* xyz = (const short*)(node + 8);
    CVector position = {(float)(xyz[0] * 0.125), (float)(xyz[1] * 0.125), (float)(xyz[2] * 0.125)};
    return position;
}
// the vehicle's car path links from its old (+0x390) / new (+0x394) nodes: +0x3a6 the link between them,
// +0x3a4 the link onwards from the old node (the one passing nearest the vehicle, unless it is a dead
// end), +0x3b5 / +0x3b6 the directions; srand with +0x45e first when set
// 0x42c410
int Func_42c410(CUnk_427520* p0) { return Func_42b6c0(p0, p0->field_9b4, 1000.0f, 0); }

// 0x42d290
void Func_42d290(char* v) {
    if (*(unsigned short*)(v + 0x45e))
        srand(*(unsigned short*)(v + 0x45e));
    unsigned cur = *(unsigned*)(v + 0x390);
    short k = 0;
    do {
        short* l = (short*)&gPathLinks_42d[cur & 0xffff][FirstLink_42d(cur) + k];
        if (l[0] == *(short*)(v + 0x394) && l[1] == *(short*)(v + 0x396))
            break;
        k++;
    } while (k < 0xc);
    *(unsigned short*)(v + 0x3a6) = gPathCarLinks_42d[cur & 0xffff][FirstLink_42d(cur) + k];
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
            float d = DistToLine_42d(&a, &b, ((CPlaceable*)v)->GetPosition());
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
    *(unsigned short*)(v + 0x3a4) = gPathCarLinks_42d[cur & 0xffff][li];
    unsigned short* to = (unsigned short*)&gPathLinks_42d[cur & 0xffff][li];
    unsigned short oa = *(unsigned short*)(v + 0x390), on = *(unsigned short*)(v + 0x392);
    v[0x3b5] = oa <= to[0] && (to[0] != oa || on <= to[1]) ? 1 : (char)-1;
}

extern char  g_bd6f3d_436;          // 0xbd6f3d
extern char  g_9e0c00_436;          // 0x9e0c00: frames until the initial burst of cars
extern float g_9e0bfc_436;          // 0x9e0bfc: a countdown in seconds
extern int   gCurrArea_436;         // 0xbffbe4
extern int   gNumRandomCars_9e0bd4; // 0x9e0bd4
extern float gTimeStep_436;         // 0xc0fd50
extern unsigned gPrevTimeInMs_436, gTimeInMs_436; // 0xc0fd6c, 0xc0fd74
extern char  g_ca8970_436;          // 0xca8970
char  Func_446840_436();            // 0x446840
bool  IsPlayerInSpecialArea_436();  // 0x4449a0
float GetRandomNumberInRange_436(float lo, float hi); // 0x41cc40
void  GenerateOneRandomCar_431fb0(); // 0x431fb0
void  Func_707c20_436();            // 0x707c20
void  Func_702200_436();            // 0x702200
void  Func_431910_436();            // 0x431910
struct CPool_42e { char* objects; signed char* flags; int size; };
extern CPool_42e* gVehiclePool_42e;        // 0xc018ac
void RemoveDistantCar_42e(char* v);        // 0x426990
CVector* FindPlayerCentreOfWorld_42e(int player); // 0x560f20
extern unsigned char gCurrentPlayer_42e;   // 0xc100bc
struct CVehicle_42e { char Func_70c4c0(); }; // 0x70c4c0
void Func_465b80_42e(char* v, char a, int b); // 0x465b80
// every vehicle: distant ones removed; those with flag 0x10 of +0x42a within 54.5 m (2D) of the player get
// 0x465b80 (6 or 7 by 0x70c4c0) and lose the flag
// 0x42eb80
void RemoveDistantCars_42eb80() {
    CPool_42e* p = gVehiclePool_42e;
    for (int i = p->size; i;) {
        i--;
        char* v = p->objects + i * 0xa18;
        if (p->flags[i] & 0x80 || !v)
            continue;
        RemoveDistantCar_42e(v);
        if (!(v[0x42a] & 0x10))
            continue;
        CVector c = *FindPlayerCentreOfWorld_42e(gCurrentPlayer_42e);
        CVector* q = *(char**)(v + 0x14) ? (CVector*)(*(char**)(v + 0x14) + 0x30) : (CVector*)(v + 4);
        float d = (float)sqrt((q->y - c.y) * (q->y - c.y) + (q->x - c.x) * (q->x - c.x));
        if (d < 54.5) {
            Func_465b80_42e(v, v[0x4ad], ((CVehicle_42e*)v)->Func_70c4c0() ? 6 : 7);
            v[0x42a] &= 0xef;
        }
    }
}

char* FindPlayerVehicle_42e(int player, bool remote); // 0x560da0
extern unsigned short gScanCode_c100c0;   // 0xc100c0
void ClearScanCodes_42e();                // 0x57c660
extern char gRepeatSectorPeds_c2c5f4[];   // 0xc2c5f4 (+4 of the 16x16 repeat sectors, 0xc each)
void Func_426e70_42e(void* list, char* veh, float x1, float y1, float x2, float y2, float* speed,
                                      float cruise); // 0x426e70
// the vehicle slows down for peds in the repeat sectors around it (11 m, the player's 44 m); bit 1 of
// +0x3db is kept
// 0x42ecb0
void Func_42ecb0(char* v) {
    float r = v == FindPlayerVehicle_42e(-1, false) ? 44.0f : 11.0f;
    unsigned char keep = v[0x3db] >> 1 & 1;
    CVector* p = *(char**)(v + 0x14) ? (CVector*)(*(char**)(v + 0x14) + 0x30) : (CVector*)(v + 4);
    float x1 = p->x - r, x2 = p->x + r, y1 = p->y - r, y2 = p->y + r;
    int sx1 = (int)(float)floor(x1 / 50.0 + 60.0);
    sx1 = sx1 < 1 ? 0 : sx1;
    int sy1 = (int)(float)floor(y1 / 50.0 + 60.0);
    sy1 = sy1 < 1 ? 0 : sy1;
    int sx2 = (int)(float)floor(x2 / 50.0 + 60.0);
    if (sx2 >= 0x77)
        sx2 = 0x77;
    int sy2 = (int)(float)floor(y2 / 50.0 + 60.0);
    if (sy2 >= 0x77)
        sy2 = 0x77;
    if (gScanCode_c100c0 < 0xffff)
        gScanCode_c100c0++;
    else {
        ClearScanCodes_42e();
        gScanCode_c100c0 = 1;
    }
    float speed = (float)(unsigned char)v[0x3d0];
    for (int y = sy1; y <= sy2; y++)
        for (int x = sx1; x <= sx2; x++)
            Func_426e70_42e(gRepeatSectorPeds_c2c5f4 + ((x & 0xf) + (y & 0xf) * 16) * 0xc, v, x1, y1,
                                             x2, y2, &speed, (float)(unsigned char)v[0x3d0]);
    v[0x429] |= 0x20;
    v[0x3db] ^= (keep * 2 ^ v[0x3db]) & 2;
}

// Find the nearest directed road link, favoring links aligned with the vehicle's forward axis.
// 0x42dbc0
void FindNearbyDirectedRoadLink_42dbc0(CVehicle* vehicle, unsigned* from, unsigned* to) {
    const CVector position = *vehicle->GetPosition();
    int column = gPathTileCoords_42d.Column(position.x);
    int row = gPathTileCoords_42d.Row(position.y);
    float offsetX = position.x - gPathTileCoords_42d.ColumnMin(column);
    float offsetY = position.y - gPathTileCoords_42d.RowMin(row);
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
    CVector scaledPosition = {position.x, position.y, position.z * 3.0f};
    for (int x = firstColumn; x <= lastColumn; ++x) {
        for (int y = firstRow; y <= lastRow; ++y) {
            unsigned area = x + y * 8;
            char* nodes = gPathNodes_42d[area];
            if (!nodes)
                continue;
            for (int i = 0; i < gVehiclePathNodeCount_42d[area]; ++i) {
                char* node = nodes + i * 0x1c;
                CVector start = LinkNodePosition_42d(node);
                CVector difference = {start.x - position.x, start.y - position.y, start.z - position.z};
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
                    float distance = DistToLine_42d(&scaledStart, &scaledEnd, &scaledPosition);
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

extern char* gPathNodes_42f[];        // 0x9e7294 (ThePaths +0x804): 0x1c-byte nodes per area
extern char* gModelInfos_42f[];       // 0xb12818
struct CPathNode_42f { CVector GetPos(); }; // 0x421b80
bool  Func_42e090_42f();              // 0x42e090
float DotProduct_42f(const CVector* a, const CVector* b); // 0x410150
void  FindObjectsInRange_42f(const CVector* pos, float range, bool b2d, short* count, short max, CEntity** out,
                             bool buildings, bool vehicles, bool peds, bool objects, bool dummies); // 0x581ea0
struct CVehicle_42f { bool Func_70c4c0(); CVector* GetRight(CVector* out); }; // 0x70c4c0, 0x41db90
static char* Node_42f(unsigned a) { return gPathNodes_42f[a & 0xffff] + (a >> 16) * 0x1c; }
static CVector* Pos_42f(char* e) {
    return *(char**)(e + 0x14) ? (CVector*)(*(char**)(e + 0x14) + 0x30) : (CVector*)(e + 4);
}
struct CPtrNode_42f { char* item; CPtrNode_42f* next; };
extern unsigned short gModelBarrier1_93fe04; // 0x93fe04
extern unsigned short gModelBarrier2_93fe08; // 0x93fe08
extern unsigned short gModelBarrier3_93fe0c; // 0x93fe0c
struct CEntity_42f3 { void GetBoundCentre(CVector* out); CVector* GetPosition(); CVector* GetForward(CVector* out); }; // 0x543cd0, 0x404b30, 0x41dbf0
float DistAlongLine2D_42f(float px, float py, float dx, float dy, float x, float y); // 0x4114d0
void  Func_427bc0_42f(char* obj, char* veh, float* speed, float cruise); // 0x427bc0
void Func_427d40(char* obstacle, char* vehicle, float* left, float* right);
void Func_428310(char* obstacle, char* vehicle, float* left, float* right);
void Func_428560(char* obstacle, char* vehicle, float* left, float* right);
struct CObstacleTransform_42f { void UpdateMatrix(CMatrix* matrix); }; // 0x5600f0

static bool HasTrafficScanFlag_42f(char* entity) {
    return *(unsigned short*)(entity + 0x2c) != gScanCode_c100c0 && (entity[0x1c] & 1);
}

static float TrafficObstacleHeight_42f(const CVector* position, char* vehicle) {
    CEntity_42f3* entity = (CEntity_42f3*)vehicle;
    float height = position->z - entity->GetPosition()->z;
    if (height >= 0.0)
        return position->z - entity->GetPosition()->z;
    return -(position->z - entity->GetPosition()->z);
}
// objects of the three barrier models (0x93fe04 / 08 / 0c) in the box, within 10 m in height and 3 m of
// the vehicle's forward slope, slow the vehicle down (0x427bc0)
// 0x42f300
void Func_42f300(CPtrNode_42f** list, char* v, float x1, float y1, float x2, float y2, float* speed, float cruise) {
    for (CPtrNode_42f* n = *list; n;) {
        char* o = n->item;
        n = n->next;
        if (*(unsigned short*)(o + 0x2c) == gScanCode_c100c0)
            continue;
        *(unsigned short*)(o + 0x2c) = gScanCode_c100c0;
        int m = *(short*)(o + 0x22);
        if (m != gModelBarrier1_93fe04 && m != gModelBarrier2_93fe08 && m != gModelBarrier3_93fe0c)
            continue;
        CVector c;
        ((CEntity_42f3*)o)->GetBoundCentre(&c);
        if (!(x1 < c.x) || !(x2 > c.x) || !(y1 < c.y) || !(y2 > c.y))
            continue;
        if (!((float)fabs(c.z - ((CEntity_42f3*)v)->GetPosition()->z) < 10.0f))
            continue;
        float* m14 = *(float**)(v + 0x14);
        CVector* vp = ((CEntity_42f3*)v)->GetPosition();
        float d = DistAlongLine2D_42f(vp->x, ((CEntity_42f3*)v)->GetPosition()->y, m14[4], m14[5], c.x, c.y);
        CVector f;
        double dz = ((CEntity_42f3*)v)->GetForward(&f)->z * d;
        float z = (float)(((CEntity_42f3*)v)->GetPosition()->z + dz);
        float e = c.z - z;
        if (!(0.0f < e))
            e = -e;
        if (!(e < 3.0))
            continue;
        Func_427bc0_42f(o, v, speed, cruise);
    }
}

// 0x42f4b0
void ScanSteeringVehicles_42f(CPtrNode_42f** list, char* vehicle, char* ignore,
                              float x1, float y1, float x2, float y2, float* left, float* right) {
    for (CPtrNode_42f* node = *list; node;) {
        char* entity = node->item;
        node = node->next;
        if (!HasTrafficScanFlag_42f(entity) || entity == ignore)
            continue;
        *(unsigned short*)(entity + 0x2c) = gScanCode_c100c0;
        CVector centre;
        ((CEntity_42f3*)entity)->GetBoundCentre(&centre);
        if (x1 < centre.x && centre.x < x2 && y1 < centre.y && centre.y < y2
            && TrafficObstacleHeight_42f(Pos_42f(entity), vehicle) < 8.0 && entity != vehicle
            && (!(vehicle[0x42b] & 8) || !(entity[0x42b] & 8)))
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
        *(unsigned short*)(entity + 0x2c) = gScanCode_c100c0;
        const CVector* position = Pos_42f(entity);
        if (x1 < position->x && position->x < x2 && y1 < position->y && position->y < y2
            && TrafficObstacleHeight_42f(position, vehicle) < 4.0
            && *(char**)(entity + 0x584) != vehicle && *(char**)(entity + 0xfc) != vehicle)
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
        *(unsigned short*)(entity + 0x2c) = gScanCode_c100c0;
        const CVector* position = Pos_42f(entity);
        if (!(x1 < position->x && position->x < x2 && y1 < position->y && position->y < y2
            && TrafficObstacleHeight_42f(position, vehicle) < 8.0))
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
    char* nb = gPathNodes_42f[next & 0xffff];
    if (!nb || ((unsigned short)prev == (unsigned short)next && prev >> 16 == next >> 16))
        return false;
    char* c = Node_42f(cur);
    char* n = nb + (next >> 16) * 0x1c;
    unsigned char fn = n[0x18], fc = c[0x18];
    if ((signed char)(fc ^ fn) < 0 && *(short*)(v + 0x22) != 0x21b)
        return false;
    char* mi = gModelInfos_42f[*(short*)(v + 0x22)];
    switch ((unsigned char)n[0x1a] >> 4) {
    case 1:
    case 2: {
        if (v[0x4a4] == 2)
            return false;
        char* drv = *(char**)(v + 0x460);
        if (drv && drv[0x484] == 2)
            return false;
        if ((unsigned char)n[0x1a] >> 4 == 1) {
            if (mi[0x4d] == 5)
                return false;
            if (!blocked) {
                CVector* vp = Pos_42f(v);
                CVector np = ((CPathNode_42f*)n)->GetPos();
                CVector d1 = { np.x - vp->x, np.y - vp->y, np.z - vp->z };
                CVector cp = ((CPathNode_42f*)c)->GetPos();
                np = ((CPathNode_42f*)n)->GetPos();
                CVector d2 = { np.x - cp.x, np.y - cp.y, np.z - cp.z };
                CVector x;
                if (!(0.0f <= CrossProduct_5b3220(&x, &d2, &d1)->z))
                    return false;
            }
        } else if (!blocked) {
            CVector* vp = Pos_42f(v);
            CVector np = ((CPathNode_42f*)n)->GetPos();
            CVector d = { np.x - vp->x, np.y - vp->y, np.z - vp->z };
            CVector r;
            if (!(DotProduct_42f(((CVehicle_42f*)v)->GetRight(&r), &d) >= 0.0f))
                return false;
        }
        if (((CVehicle_42f*)v)->Func_70c4c0())
            return false;
        if (gModelInfos_42f[*(short*)(v + 0x22)][0x4d] == 5)
            return false;
        drv = *(char**)(v + 0x460);
        if (drv && *(int*)(drv + 0x598) == 0x14)
            return false;
        if (Func_42e090_42f())
            return false;
        short count;
        CVector np = ((CPathNode_42f*)n)->GetPos();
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
    if (v[0x4a4] == 2 && v[0x3ba] == 1 && (n[0x19] & 4) && !(c[0x19] & 4))
        return false;
    if ((fn & 0x10) && !(fc & 0x10))
        return false;
    if ((fn & 0x20) && !(fc & 0x20))
        return false;
    return blocked == 0;
}

extern char* gCarPathLinks_42f[];             // 0x9e73b4 (+0x924): 0xe-byte car path links
extern unsigned* gPathLinks_42f[];            // 0x9e74d4 (+0xa44): link addresses per area
extern unsigned short* gPathCarLinks_42f[];   // 0x9e7834 (+0xda4): car path link index per link
extern unsigned gTimeInMs_42f;                // 0xc0fd74
void InitRandomOrder_42f(int n);              // 0x422900
int  GetRandomOrderItem_42f(int i);           // 0x422930
char FindPathDirection_42f(unsigned a, unsigned b, unsigned c, bool* sharp); // 0x423410
struct CAutoPilot_42f { void ModifySpeed(float s); };   // 0x41c7d0
struct CCarPathLink_42f { float OneWayLaneOffset(); };   // 0x451470
float PathLengthEstimate_42f(const float* p, const float* q, float ax, float ay, float dx, float dy); // 0x43ef00
static char* CarLink_42f(unsigned short l) { return gCarPathLinks_42f[l >> 10] + (l & 0x3ff) * 0xe; }

// the vehicle's autopilot (+0x390) moves on to a random next node: first one the vehicle may take in the
// lane's turn direction, then any not back and not into a 0x20 area, then any with lanes our way, else
// back; node types 1 / 2 / 10 / 9 set temp actions, then lanes, directions and the time to the node
// 0x42fcf0
void Func_42fcf0(char* v) {
    char oneWay = 0;
    if (*(short*)(v + 0x45e))
        srand(*(short*)(v + 0x45e));
    unsigned cur = *(unsigned*)(v + 0x390);
    if (!gPathNodes_42f[cur & 0xffff])
        return;
    unsigned nxt = *(unsigned*)(v + 0x394);
    if (!gPathNodes_42f[nxt & 0xffff])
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
    *(unsigned*)(v + 0x398) = *(unsigned*)(v + 0x390);
    *(unsigned*)(v + 0x390) = *(unsigned*)(v + 0x394);
    switch (*(short*)(v + 0x22)) {
    case 0x193: case 0x196: case 0x1af: case 0x1b5: case 0x1bb: case 0x1c7: case 0x202: case 0x203: case 0x20c:
        mask = 1;
        break;
    }
    InitRandomOrder_42f(numLinks);
    unsigned short newLink;
    int i;
    for (i = 0; i < numLinks; i++) {
        int li = *(short*)(nNode + 0x10) + GetRandomOrderItem_42f(i);
        unsigned cand = gPathLinks_42f[area][li];
        *(unsigned*)(v + 0x394) = cand;
        if (!gPathNodes_42f[cand & 0xffff])
            continue;
        bool sharp;
        char dir = FindPathDirection_42f(cur, *(unsigned*)(v + 0x390), cand, &sharp);
        newLink = gPathCarLinks_42f[area][li];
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
            int li = *(short*)(nNode + 0x10) + GetRandomOrderItem_42f(i);
            unsigned cand = gPathLinks_42f[area][li];
            *(unsigned*)(v + 0x394) = cand;
            if (!gPathNodes_42f[cand & 0xffff])
                continue;
            newLink = gPathCarLinks_42f[area][li];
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
            ((CAutoPilot_42f*)(v + 0x390))->ModifySpeed(0.0f);
    }
    if ((Node_42f(*(unsigned*)(v + 0x390))[0x1a] & 0xf0) == 0x90 && v[0x4a4] != 2) {
        v[0x3bb] = 1;
        *(unsigned*)(v + 0x3bc) = gTimeInMs_42f + 4500;
        if ((v[0x36] & 0xf8) == 0x10)
            ((CAutoPilot_42f*)(v + 0x390))->ModifySpeed(0.0f);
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
    if ((unsigned short)nxt < (unsigned short)nn
        || ((unsigned short)nxt == (unsigned short)nn && (unsigned short)(nxt >> 16) < (unsigned short)(nn >> 16))) {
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
    float offA = (float)((v[0x3b7] + ((CCarPathLink_42f*)la)->OneWayLaneOffset()) * 5.400000095367432);
    float offB = (float)((v[0x3b8] + ((CCarPathLink_42f*)lb)->OneWayLaneOffset()) * 5.400000095367432);
    float p2[3] = { offB * dyB + *(short*)lb * 0.125f, *(short*)(lb + 2) * 0.125f - dxB * offB, 0.0f };
    float p1[3] = { offA * dyA + *(short*)la * 0.125f, *(short*)(la + 2) * 0.125f - dxA * offA, 0.0f };
    float len = PathLengthEstimate_42f(p1, p2, v[0x3b5] * la[8] * k, la[9] * k * v[0x3b5], lb[8] * k * v[0x3b6],
                                       lb[9] * k * v[0x3b6]);
    int t = (int)(1000.0 / *(float*)(v + 0x3c8) * len);
    *(int*)(v + 0x3a0) = t <= 10 ? 10 : t;
}

bool ProcessLineSphere_430(const float* line, const float* sphere, char* cp, float* minT); // 0x411500
bool ProcessVerticalLineStoredTri_430(const float* pos, float z, char* cp, void* tri);    // 0x4165f0
bool ProcessVerticalLine_430(CVector* pos, float zMin, char* cp, char** hit, bool b, bool v, bool p, bool o,
                             bool d, bool a9, void* tri); // 0x5807f0
struct CVehicle_430 { void Func_70ab20(); }; // 0x70ab20
// the ground height under (x, y) from z: the vehicle's stored triangle, else a vertical line from 1.5 above
// to 2 below, else from +margin to -margin; a hit records the ground entity (+0x48c, flags 0x40000000 /
// 0x80000000 of +0x1c) and resets +0x3e1; no hit keeps the previous height
static float GroundHeight_430(char* v, float x, float y, float z, float margin, void* tri, float prev) {
    char cp[0x2c];
    CVector p = { x, y, z + margin };
    if (ProcessVerticalLineStoredTri_430(&p.x, z - margin, cp, tri))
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
    char* cm = *(char**)(gModelInfos_42f[*(short*)(v + 0x22)] + 0x14);
    float len = (float)((*(float*)(cm + 0x10) - *(float*)(cm + 4)) * 0.949999988079071);
    float margin = v[0x3e1] > 0x10 ? 100.0f : 3.0f;
    float* m = *(float**)(v + 0x14);
    CVector oldFwd = { m[4], m[5], m[6] };
    CVector fwd = { m[4], m[5], m[6] };
    CVector* pos = Pos_42f(v);
    float rx = pos->x - len * fwd.x * 0.5;
    float ry = Pos_42f(v)->y - fwd.y * len * 0.5;
    float tx = target->x, ty = target->y;
    float line[8] = { rx, ry, 0.0f, 0.0f, (float)(fwd.x * 1.5 + rx), (float)(ry + fwd.y * 1.5), (float)(0.0 * 1.5 + 0.0), 0.0f };
    float sphere[4] = { tx, ty, 0.0f, len };
    float minT = 1.0f;
    char cp[0x2c];
    float bx, by;
    if (ProcessLineSphere_430(line, sphere, cp, &minT)) {
        bx = *(float*)cp;
        by = *(float*)(cp + 4);
    } else {
        float d = (float)sqrt((ty - ry) * (ty - ry) + (tx - rx) * (tx - rx));
        float k = len / d;
        bx = tx + (rx - tx) * k;
        by = ty + (ry - ty) * k;
    }
    double dz = fwd.z * len * 0.5;
    v[0x3e1]++;
    float zf = GroundHeight_430(v, tx, ty, (float)(dz + Pos_42f(v)->z), margin, v + 0x51c, *(float*)(v + 0x4e4));
    *(float*)(v + 0x4e4) = zf;
    float zr = GroundHeight_430(v, bx, by, (float)(Pos_42f(v)->z - dz), margin, v + 0x548, *(float*)(v + 0x4e8));
    *(float*)(v + 0x4e8) = zr;
    float a = (float)atan((zf - zr) / len);
    float c = (float)cos(a);
    m = *(float**)(v + 0x14);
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
    p.z = ((float (__thiscall*)(char*))(*(void***)v)[0xd4 / 4])(v) + mz;
    ((CVehicle_430*)v)->Func_70ab20();
    if (*(float**)(v + 0x14))
        *(CVector*)(*(char**)(v + 0x14) + 0x30) = p;
    else
        *(CVector*)(v + 4) = p;
    CVector t;
    CrossProduct_5b3220(&t, (CVector*)(*(char**)(v + 0x14) + 0x10), &oldFwd);
    float turn = (float)(t.z * -10.0);
    if (!(turn < 0.5f))
        turn = 0.5f;
    else if (!(-0.5f < turn))
        turn = -0.5f;
    *(float*)(v + 0x494) = turn;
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
    *(unsigned short*)(v + 0x398) = 0xffff;
    *(unsigned short*)(v + 0x3a4) = 0xffff;
    unsigned best = 0xffff;
    *(unsigned short*)(v + 0x394) = 0xffff;
    *(unsigned short*)(v + 0x418) = 0;
    *(unsigned short*)(v + 0x390) = 0xffff;
    *(int*)(v + 0x3a6) = -1;
    char* m = *(char**)(v + 0x14);
    CVector pos = *(m ? (CVector*)(m + 0x30) : (CVector*)(v + 4));
    CNodeAddress_431d r = gPaths_431d.FindNodeClosestToCoorsFavourDirection(pos, 0, *(float*)(m + 0x10), *(float*)(m + 0x14));
    unsigned near = r.area | r.node << 16;
    if ((unsigned short)near == 0xffff || !gPathNodes_42d[near & 0xffff])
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
    void TrimRouteStart(CVector position, unsigned* route, short* count); // 0x451fb0
};
extern CPathRoute_4317 gPathRoute_4317; // 0x9e6a90
extern unsigned gForbiddenNode_914840; // 0x914840
struct CAutoPilotRoute_4317 { void AdvanceRoute(); }; // 0x41c7a0

// 0x4317b0
char Func_4317b0_41e(char* v, CVector* destination, int, int water) {
    CEntity* vehicle = (CEntity*)v;
    *(CVector*)(v + 0x3ec) = *destination;
    short* count = (short*)(v + 0x418);
    unsigned* route = (unsigned*)(v + 0x3f8);
    gPathRoute_4317.DoPathSearch(0, *vehicle->GetPosition(), gForbiddenNode_914840, *destination,
                               route, count, 8, 0, 999999.875f, 0, 999999.875f,
                               (v[0x3db] >> 6) & 1, gForbiddenNode_914840,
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

// 0x431910
// --- 0x431fb0 and what it calls (declarations by address; conventions from the call sites)
struct CNodeAddr_431 { unsigned short area, node; };
struct CPathNode_431 { CVector GetPos(); };                              // 0x421b80 (1/8 units)
struct CShortPair_431 {
    int IsEqual(const void* o);                                          // 0x421a90
    int IsLess(const void* o);                                           // 0x421af0
    CVector* ToVector(CVector* out);                                     // 0x421bd0
};
struct CCarPathLink_431 { float GetLaneOffset(); };                      // 0x451470
extern char* gPathNodes_9e7294[];          // 0x9e7294 (ThePaths +0x804): 0x1c-byte nodes per area
extern unsigned* gPathLinks_9e74d4[];      // 0x9e74d4 (+0xa44): link addresses per area
extern unsigned short* gPathCarLinks_9e7834[]; // 0x9e7834 (+0xda4): car path link index per link
extern char* gCarPathLinks_9e73b4[];       // 0x9e73b4 (+0x924): 0xe-byte car path links (x, y +0, node +4, dir +8/+9, width +0xa, lanes +0xb)
extern unsigned char gCurrentPlayer_431;   // 0xc100bc
extern float gCarDensity_9141a4;           // 0x9141a4
extern int   gMaxCars_9141a8;              // 0x9141a8
extern int   gCarCounts_431[5];            // 0x9e0bd4, 0x9e0bd8, 0x9e0bdc, 0x9e0be0, 0x9e0be4 (summed below as 5 values)
extern int   g_9e0be8_431, g_9e0bec_431;   // 0x9e0be8, 0x9e0bec
extern float g_c98fa0_431[4];              // 0xc98fa0..0xc98fac
extern unsigned gTimeInMs_431;             // 0xc0fd74
extern unsigned gPreviousTimeMs_431b; // 0xc0fd6c
void gta_missing_at(unsigned addr, const char* what);
CVector* FindPlayerCoors_434(CVector* out, int player); // 0x560ce0

// 0x431b80
void Func_431b80(CVehicle* vehicle) {
    char* v = (char*)vehicle;
    unsigned seed = *(unsigned short*)(v + 0x20);
    if ((seed + gTimeInMs_431) / 2000 == (seed + gPreviousTimeMs_431b) / 2000)
        return;
    unsigned char mission = v[0x3ba];
    switch (mission) {
    case 2: case 4: case 8: case 0xf: case 0x11:
    case 0x2b: case 0x34: case 0x36: case 0x3d:
        break;
    default:
        v[0x3c5] = 0;
        return;
    }

    unsigned from, to;
    FindNearbyDirectedRoadLink_42dbc0(vehicle, &from, &to);
    if ((unsigned short)from == 0xffff)
        return;
    unsigned& current = *(unsigned*)(v + 0x390);
    unsigned& next = *(unsigned*)(v + 0x394);
    unsigned previous = *(unsigned*)(v + 0x398);
    if ((from == current && to == next) || to == current || to == previous) {
        v[0x3c5] = 0;
        return;
    }
    unsigned char& misses = *(unsigned char*)(v + 0x3c5);
    if (++misses < 5)
        return;

    CVector destination;
    if (mission == 2 || mission == 4 || mission == 0x2b) {
        CVector playerPosition;
        destination = *FindPlayerCoors_434(&playerPosition, -1);
    } else if (mission == 8) {
        destination = *(CVector*)(v + 0x3ec);
    } else {
        destination = *Pos_42f(*(char**)(v + 0x41c));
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
extern unsigned gLastCopCar_9e0bf8;        // 0x9e0bf8
extern int   gCurrArea_431;                // 0xbffbe4
extern char  g_bffc15_431, g_bffc14_431;   // 0xbffc15, 0xbffc14
extern float gCamFrontZ_bfcdd4;            // 0xbfcdd4
extern float gCamFrontX_bfc524, gCamFrontY_bfc528; // 0xbfc524, 0xbfc528
extern float gGenDistScale_bfc53c;         // 0xbfc53c
extern unsigned gFrameCounter_431;         // 0xc0fd40
extern char  gStreamingLoaded_431[][0x14]; // 0x95c8b0
extern int   g_c98fd4_431, g_c98fdc_431;   // 0xc98fd4, 0xc98fdc
extern char  g_9e0c77_431, g_9e0c9e_431, g_9e0c02_431; // 0x9e0c77, 0x9e0c9e, 0x9e0c02
extern unsigned short gModel_93fff8_431;   // 0x93fff8
extern CPlaceable gCamera_431;             // 0xbfc448
extern char* gModelInfos_431[20000];       // 0xb12818
CVector* FindPlayerCentreOfWorld_431(int player); // 0x560f20
CVector* FindPlayerSpeed_431(int player);  // 0x560d60
char  Func_7608a0_431();                   // 0x7608a0
float Func_62f560_431();                   // 0x62f560
char* FindPlayerWanted_431(int player);    // 0x560f00
char* FindPlayerPed_431(int player);       // 0x560ee0
char* FindPlayerVehicle_431(int player, bool remote); // 0x560da0
char  Func_446950_431();                   // 0x446950
int   ChoosePoliceCarModel_431(int noFifth); // 0x422b70
int   ChooseModel_4266d0(int* type);       // 0x4266d0
bool  IsPlayerInSpecialArea_431();         // 0x4449a0
char  FindSpawnPoint_425a60(CVector pos, float dx, float dy, float angle, int flag, float dist, float range,
                            CVector* out, CNodeAddr_431* a, CNodeAddr_431* b, float* t, bool c, int d); // 0x425a60
void  RequestModel_431(int id, int flags); // 0x408b00
struct CIdList_431 { int Func_62f910(int a); }; // 0x62f910
extern CIdList_431 gSpecialCars_431;       // 0xc9bcf0
void  FindObjectsInRange_431(const CVector* pos, float range, bool b2d, short* count, short max, CEntity** out,
                             bool buildings, bool vehicles, bool peds, bool objects, bool dummies); // 0x581ea0
char* GetZoneInfo_431(const CVector* pos, int a); // 0x585e90
char* CreateCar_422640(int model, int a); // 0x422640
float GetRandomNumberInRange_431(float lo, float hi); // 0x41cc40
unsigned char Func_41d940_431(char* veh); // 0x41d940
unsigned char Func_41d8f0_431();          // 0x41d8f0
unsigned char Func_41d880_431();          // 0x41d880
unsigned char Func_41d900_431();          // 0x41d900
int   RandomRange_431(int lo, int hi);    // 0x407320
float GetFactor_431(char v);              // 0x425920
float Func_43ef00_431(const CVector* a, const CVector* b, float c, float d, float e, float f); // 0x43ef00
void  Func_43f0b0_431(const CVector* a, const CVector* b, const CVector* c, const CVector* d, float t, int time,
                      CVector* pos, CVector* speed); // 0x43f0b0
char  Func_725b30_431(float x, float y, float z, float* waterZ, bool a, int b); // 0x725b30
char  ProcessVerticalLine_431(const CVector* pos, float z, char* cp, CEntity** ent, bool b1, bool b2, bool b3,
                              bool b4, bool b5, bool b6, int b7); // 0x5807f0
char  Func_4cfad0_431(int model);         // 0x4cfad0
CVector* DivideVector_431(CVector* out, const CVector* v, float f); // 0x4102e0
void  Func_767200_431(void* rw, int a);   // 0x767200
void  WorldAdd_431(void* e);              // 0x57c410
char  Func_42e0f0_431(char* veh, int type, unsigned nodeA); // 0x42e0f0
char  Func_42e580_431(char* veh, int type); // 0x42e580
void  Func_422980_431(char* veh, int type, int a, int b, int c, int d); // 0x422980
void  Func_41cf20_431(char* veh, bool a); // 0x41cf20
void  MaybeSetModelDeletable_431(int id); // 0x40ca50
struct CVehicle_431 {
    int   Func_70b040();                  // 0x70b040
    void  Func_71d740(int a);             // 0x71d740
    void  Func_6d0130(int a);             // 0x6d0130
    CVector* GetForward(CVector* out);    // 0x41dbf0
    void  Func_70c480(int a);             // 0x70c480
};
struct CPed_431 { int Func_41cd20(); };   // 0x41cd20
struct CVehicleModelInfo_431 {
    void ChooseVehicleColour(char* c1, char* c2, char* c3, char* c4, int a); // 0x4d2800
    void Func_422310();                   // 0x422310
};
struct CVehicleV_431 { virtual void DeletingDtor(int flags); };
// the vehicle's virtual at vtable +0xd4 (a height above its base)
static float VehHeight_431(char* v) { return ((float (__thiscall*)(char*))(*(void***)v)[0xd4 / 4])(v); }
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
    CVector ps = *FindPlayerSpeed_431(-1);
    float density = gCarDensity_9141a4;
    int total = g_9e0bec_431 + g_9e0be8_431 + gCarCounts_431[2] + gCarCounts_431[1] + gCarCounts_431[0];
    if (Func_7608a0_431())
        density = (float)(density * 0.6000000238418579);
    float ftotal = (float)total;
    if (Func_62f560_431() * (gMaxCars_9141a8 * density) <= ftotal)
        return;
    if ((g_c98fa0_431[2] + g_c98fa0_431[3] + g_c98fa0_431[1] + g_c98fa0_431[0]) * (Func_62f560_431() * density) <= ftotal)
        return;
    int model, type;
    char* w = FindPlayerWanted_431(-1);
    if (*(int*)(w + 0x2c) > 1 && gCarCounts_431[1] < (unsigned char)FindPlayerWanted_431(-1)[0x1a]
        && (unsigned char)FindPlayerWanted_431(-1)[0x18] < (unsigned char)FindPlayerWanted_431(-1)[0x19] && !gCurrArea_431
        && !Func_446950_431()
        && (*(int*)(FindPlayerWanted_431(-1) + 0x2c) > 3
            || (*(int*)(FindPlayerWanted_431(-1) + 0x2c) > 2 && gTimeInMs_431 > gLastCopCar_9e0bf8 + 5000)
            || gTimeInMs_431 > gLastCopCar_9e0bf8 + 8000)) {
        model = ChoosePoliceCarModel_431(0);
        type = 0xd;
    } else {
        model = ChooseModel_4266d0(&type);
        if (model == -1)
            return;
        if ((type == 0xd || type == 0x18) && *(int*)(FindPlayerWanted_431(-1) + 0x2c) >= 1)
            return;
    }
    if (IsPlayerInSpecialArea_431() && !g_bffc15_431 && (char)(rand() & 0x7f) < 0x37) {
        model = ChoosePoliceCarModel_431(0);
        type = 0xd;
    }
    // spawn direction (dx, dy), the cone (angle) and whether behind counts (flag)
    float dx, dy, angle;
    int flag = 0;
    if (gCamFrontZ_bfcdd4 < -0.9) {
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
            case 0: case 1: angle = 0.85f; flag = 1; break;
            case 2: angle = 0.707f; flag = 1; break;
            default: angle = 0.707f; flag = 0; break;
            }
        } else if (v && len > 0.1) {
            dx = sx / len;
            dy = sy / len;
            switch (gFrameCounter_431 & 3) {
            case 0: angle = 0.85f; flag = 1; break;
            case 1: angle = 0.707f; flag = 1; break;
            default: angle = 0.707f; flag = 0; break;
            }
        } else {
            dx = gCamFrontX_bfc524;
            dy = gCamFrontY_bfc528;
            angle = 0.707f;
            flag = (gFrameCounter_431 & 1) ? 0 : 1;
        }
    }
    bool notCopWanted = !(type == 0xd && *(int*)(FindPlayerWanted_431(-1) + 0x2c) >= 1);
    CVector pos;
    float t = dy;
    if (!FindSpawnPoint_425a60(pc, dx, dy, angle, flag, (float)(gGenDistScale_bfc53c * 160.0), 38.0f, &pos, &nodeA, &nodeB, &t,
                               notCopWanted, 0))
        return;
    char* na = NodeOf_431(nodeA);
    char* nb = NodeOf_431(nodeB);
    unsigned char dens = na[0x1a] & 0xf;
    if ((nb[0x1a] & 0xf) <= dens)
        dens = nb[0x1a] & 0xf;
    char boat = 0;
    if ((unsigned)(rand() & 0xf) > dens)
        return;
    float clearRange = 8.0f;
    if ((unsigned char)na[0x18] & 0x80) {
        boat = 1;
        if (type == 0xd) {
            model = 0x1ae;
            type = 0x18;
            if (gStreamingLoaded_431[0x1ae][0] != 1) {
                RequestModel_431(0x1ae, 8);
                return;
            }
        } else {
            model = gSpecialCars_431.Func_62f910(1);
            if (model == -1 || gStreamingLoaded_431[model][0] != 1)
                return;
        }
        clearRange = 40.0f;
    }
    short cnt;
    FindObjectsInRange_431(&pos, clearRange, true, &cnt, 2, 0, false, true, true, false, false);
    if (cnt)
        return;
    // the car path link from A towards B and its lanes in that direction
    int nlinks = na[0x18] & 0xf;
    short k = 0;
    for (; k < nlinks; k++) {
        unsigned short* l = (unsigned short*)&gPathLinks_9e74d4[nodeA.area][*(short*)(na + 0x10) + k];
        if (l[0] == nodeB.area && l[1] == nodeB.node)
            break;
    }
    unsigned short link = gPathCarLinks_9e7834[nodeA.area][*(short*)(na + 0x10) + k];
    char* cl = CarLink_431(link);
    int lanes = ((CShortPair_431*)(cl + 4))->IsEqual(&nodeB) ? cl[0xb] & 7 : ((unsigned char)cl[0xb] >> 3) & 7;
    if ((short)lanes > 1) {
        if (*(int*)(gModelInfos_431[model] + 0x3c) == 10)
            return;
    } else if (model == 0x1b5 || model == 0x1af)
        return;
    if (!(short)lanes)
        return;
    if (g_c98fd4_431) {
        int zt = GetZoneInfo_431(&pos, 0)[0xf] & 0x1f;
        if (zt >= 0x11 && zt <= 0x13) {
            if (zt != g_c98fdc_431)
                return;
            gangZone = 1;
        }
    }
    char* v = CreateCar_422640(model, 1);
    *(unsigned short*)(v + 0x398) = 0xffff;
    *(CNodeAddr_431*)(v + 0x390) = nodeA;
    *(CNodeAddr_431*)(v + 0x394) = nodeB;
    unsigned char& cruise = *(unsigned char*)(v + 0x3d0);
    if (type == 0xd) {
        v[0x3bb] = 0;
        if (*(int*)(FindPlayerWanted_431(-1) + 0x2c) == 0) {
            float r = GetRandomNumberInRange_431(18.0f, 24.0f);
            *(unsigned short*)(v + 0x3b9) = 0x100;
            cruise = (unsigned char)(int)r;
        } else {
            cruise = Func_41d940_431(v);
            v[0x3ba] = ((CVehicle_431*)v)->Func_70b040() == 2 ? Func_41d8f0_431() : Func_41d880_431();
            v[0x3b9] = 2;
        }
        if (model == 0x1ea)
            *(unsigned short*)(v + 0x434) = 0;
        v[0x42c] |= 1;
    } else if (type == 0x18) {
        v[0x3bb] = 0;
        float r = GetRandomNumberInRange_431(14.0f, 18.0f);
        v[0x3b9] = 2;
        cruise = (unsigned char)(int)r;
        v[0x3ba] = Func_41d900_431();
        v[0x42c] |= 1;
    } else {
        cruise = (unsigned char)(int)GetRandomNumberInRange_431(13.0f, 21.0f);
        if (type == 3)
            cruise = (unsigned char)(int)GetRandomNumberInRange_431(18.0f, 27.0f);
        else if (type == 1)
            cruise = (unsigned char)(int)GetRandomNumberInRange_431(10.0f, 15.0f);
        char* cm = *(char**)(gModelInfos_431[*(short*)(v + 0x22)] + 0x14);
        if (*(float*)(cm + 0x10) - *(float*)(cm + 4) > 10.0 || type == 5)
            cruise = (unsigned char)((int)(cruise * 3) / 4);
        if (boat) {
            short m = *(short*)(v + 0x22);
            if (m == 0x1be || m == 0x1c4 || m == 0x1ed)
                cruise = (unsigned char)(int)GetRandomNumberInRange_431(25.0f, 35.0f);
            else
                cruise = (unsigned char)(int)GetRandomNumberInRange_431(15.0f, 24.0f);
        }
        *(unsigned short*)(v + 0x3ba) = 1;
        v[0x3b9] = 0;
    }
    if (*(short*)(v + 0x22) == 0x1a7)
        v[0x42d] |= 0x80;
    *(unsigned short*)(v + 0x3a6) = link;
    char lane = (char)(rand() % (short)lanes);
    v[0x3b7] = lane;
    v[0x3b8] = lane;
    int chance;
    if (IsPlayerInSpecialArea_431())
        chance = 0x50;
    else {
        int vt = ((CVehicle_431*)v)->Func_70b040();
        chance = vt == 2 ? 0x32 : vt == 4 ? 10 : 200;
    }
    if (!boat && type != 0xd && !gangZone && (RandomRange_431(0, chance) == 0 || g_9e0c77_431)) {
        startMoving = 1;
        t = 1.0f;
    }
    // keep the car at least half its length from both nodes
    char* cm = *(char**)(gModelInfos_431[*(short*)(v + 0x22)] + 0x14);
    float half = (float)(*(float*)(cm + 0x10) - *(float*)(cm + 4));
    half = (float)(half * 0.5 + 1.0);
    {
        CVector a = ((CPathNode_431*)na)->GetPos(), b = ((CPathNode_431*)nb)->GetPos();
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
    v[0x3b6] = ((CShortPair_431*)&nodeA)->IsLess(&nodeB) ? (char)0xff : 1;
    if ((na[0x18] & 0xf) == 1) {
        Delete_431(v);
        return;
    }
    unsigned short next;
    short kk;
    do {
        kk = (short)(rand() % (na[0x18] & 0xf));
        next = gPathCarLinks_9e7834[nodeA.area][*(short*)(na + 0x10) + kk];
    } while (next == *(unsigned short*)(v + 0x3a6));
    *(unsigned short*)(v + 0x3a4) = next;
    if (!gPathNodes_9e7294[next >> 10]) {
        Delete_431(v);
        return;
    }
    v[0x3b5] = ((CShortPair_431*)&gPathLinks_9e74d4[nodeA.area][*(short*)(na + 0x10) + kk])->IsLess(&nodeA) ? (char)0xff : 1;
    // orientation along A -> B
    {
        CVector a = ((CPathNode_431*)na)->GetPos(), b = ((CPathNode_431*)nb)->GetPos();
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
        CMatrixLink* m = ((CPlaceable*)v)->m_matrix;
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
        CNodeAddr_431 n0 = *(CNodeAddr_431*)(v + 0x390), n1 = *(CNodeAddr_431*)(v + 0x394);
        CVector lo, t1;
        ((CShortPair_431*)CarLink_431(*(unsigned short*)(v + 0x3a6)))->ToVector(&lo);
        CVector p0 = ((CPathNode_431*)NodeOf_431(n0))->GetPos();
        CVector u;
        u.x = lo.x - p0.x;
        u.y = lo.y - p0.y;
        u.z = lo.z - p0.z;
        float d1 = u.Magnitude2D();
        CVector p1 = ((CPathNode_431*)NodeOf_431(n1))->GetPos();
        CVector u2;
        u2.x = lo.x - p1.x;
        u2.y = lo.y - p1.y;
        u2.z = lo.z - p1.z;
        float f = (float)(d1 / (u2.Magnitude2D() + d1));
        CVector ln;
        if (f > t) {
            ((CShortPair_431*)CarLink_431(*(unsigned short*)(v + 0x3a4)))->ToVector(&ln);
            p0 = ((CPathNode_431*)NodeOf_431(n0))->GetPos();
            CVector e;
            e.x = ln.x - p0.x;
            e.y = ln.y - p0.y;
            e.z = ln.z - p0.z;
            float el = e.Magnitude2D();
            CVector g;
            p0 = ((CPathNode_431*)NodeOf_431(n0))->GetPos();
            g.x = pos.x - p0.x;
            g.y = pos.y - p0.y;
            g.z = pos.z - p0.z;
            p = (float)((g.Magnitude2D() + el) / (el + d1));
        } else {
            Func_42fcf0(v);
            n0 = *(CNodeAddr_431*)(v + 0x390);
            p0 = ((CPathNode_431*)NodeOf_431(n0))->GetPos();
            ((CShortPair_431*)CarLink_431(*(unsigned short*)(v + 0x3a6)))->ToVector(&lo);
            CVector uu;
            uu.x = lo.x - p0.x;
            uu.y = lo.y - p0.y;
            uu.z = lo.z - p0.z;
            ((CShortPair_431*)CarLink_431(*(unsigned short*)(v + 0x3a4)))->ToVector(&ln);
            CVector e;
            e.x = ln.x - p0.x;
            e.y = ln.y - p0.y;
            e.z = ln.z - p0.z;
            float el = e.Magnitude2D();
            p0 = ((CPathNode_431*)NodeOf_431(n0))->GetPos();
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
    char* cOld = CarLink_431(*(unsigned short*)(v + 0x3a6));
    char* cNew = CarLink_431(*(unsigned short*)(v + 0x3a4));
    float nxNew = (float)(cNew[8] * 0.009999999776482582 * v[0x3b5]);
    float nyNew = (float)(cNew[9] * 0.009999999776482582 * v[0x3b5]);
    float nxOld = (float)(cOld[8] * 0.009999999776482582 * v[0x3b6]);
    float nyOld = (float)(cOld[9] * 0.009999999776482582 * v[0x3b6]);
    float laneNew = (float)((((CCarPathLink_431*)cNew)->GetLaneOffset() + v[0x3b7]) * 5.400000095367432);
    float laneOld = (float)((((CCarPathLink_431*)cOld)->GetLaneOffset() + v[0x3b8]) * 5.400000095367432);
    if (*(int*)(v + 0x594) == 10) {
        laneNew = (float)(laneNew + 1.4580000638961792);
        laneOld = (float)(1.4580000638961792 + laneOld);
    }
    v[0x3d1] = ((unsigned char)NodeOf_431(*(CNodeAddr_431*)(v + 0x394))[0x19] >> 4) & 3;
    float fac = GetFactor_431(v[0x3d1]);
    *(float*)(v + 0x3d4) = fac;
    *(float*)(v + 0x3c8) = fac * cruise;
    CVector A, B;
    A.x = (float)(*(short*)cOld * 0.125) + laneOld * nyOld;
    A.y = (float)(*(short*)(cOld + 2) * 0.125) - laneOld * nxOld;
    A.z = 0.0f;
    B.x = (float)(*(short*)cNew * 0.125) + laneNew * nyNew;
    B.y = (float)(*(short*)(cNew + 2) * 0.125) - laneNew * nxNew;
    B.z = 0.0f;
    float curve = Func_43ef00_431(&B, &A, (float)(cNew[8] * 0.01 * v[0x3b5]), (float)(cNew[9] * 0.01 * v[0x3b5]),
                                  (float)(cOld[8] * 0.01 * v[0x3b6]), (float)(cOld[9] * 0.01 * v[0x3b6]));
    int time = (int)(1000.0 / *(float*)(v + 0x3c8) * curve);
    *(int*)(v + 0x3a0) = time;
    int start = (int)((float)gTimeInMs_431 - p * (float)time);
    *(int*)(v + 0x39c) = start;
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
        CVector pb = ((CPathNode_431*)nb)->GetPos(), pa = ((CPathNode_431*)na)->GetPos();
        CVector d;
        d.x = pa.x - pb.x;
        d.y = pa.y - pb.y;
        d.z = pa.z - pb.z;
        float s = (float)(2.0 / d.Magnitude());
        pr.x = pos.x + d.x * s;
        pr.y = s * d.y + pos.y;
        pr.z = d.z * s + pos.z;
        double za = (1.0 - t) * ((CPathNode_431*)na)->GetPos().z;
        pr.z = (float)(((CPathNode_431*)nb)->GetPos().z * t + za);
    }
    float ground = 1000000000.0f;
    if (boat) {
        float wz;
        if (!Func_725b30_431(pr.x, pr.y, pr.z, &wz, true, 0)) {
            Delete_431(v);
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
        Delete_431(v);
        return;
    }
    if (Func_4cfad0_431(*(short*)(v + 0x22))) {
        pr.z = ground;
        *(short*)(v + 0x4a6) = 0xff;
    } else
        pr.z = VehHeight_431(v) + ground;
    ((CPlaceable*)v)->SetPosnV(&pr);
    *(float*)(v + 0x44) = 0.0f;
    *(float*)(v + 0x48) = 0.0f;
    *(float*)(v + 0x4c) = 0.0f;
    CVector sp;
    DivideVector_431(&sp, &speed, 60.0f);
    float rvx = sp.x - ps.x, rvy = sp.y - ps.y;
    float rpx = pos.x - pc.x, rpy = pos.y - pc.y;
    unsigned char& st = *(unsigned char*)(v + 0x36);
    if (type == 0xd)
        st = (st & 7) | (v[0x3ba] == 1 ? 0x10 : 0x18);
    else if (type == 0x18 || boat)
        st = (st & 7) | 0x18;
    else if ((st & 0xf8) != 0x18)
        st = (st & 7) | 0x10;
    Func_767200_431(*(void**)(v + 0x18), 0);
    if (g_9e0c9e_431 && *(int*)(v + 0x590) == 0)
        ((CVehicle_431*)v)->Func_71d740(gModel_93fff8_431);
    // visibility: seen cars between 150 and the limit (scaled), unseen ones not too far
    CMatrixLink* m = ((CPlaceable*)v)->m_matrix;
    CVector* vp = m ? &m->pos : (CVector*)(v + 4);
    if (((CEntity*)v)->Func_544140()) {
        CVector d;
        d.x = pc.x - vp->x;
        d.y = pc.y - vp->y;
        d.z = pc.z - vp->z;
        float dist = d.Magnitude2D();
        float lim = (float)*(short*)(v + 0x4a6);
        if (!(lim < 170.0))
            lim = 170.0f;
        if (gGenDistScale_bfc53c * lim < dist || gGenDistScale_bfc53c * 150.0 > dist) {
            Delete_431(v);
            return;
        }
        CVector* cp = PosOf_431(&gCamera_431);
        CVector c;
        c.x = cp->x - vp->x;
        c.y = cp->y - vp->y;
        c.z = cp->z - vp->z;
        if (gGenDistScale_bfc53c * 120.0 > c.Magnitude2D() || lookingDown || *(short*)(v + 0x22) == 0x1e4) {
            Delete_431(v);
            return;
        }
    } else {
        CVector d;
        d.x = pc.x - vp->x;
        d.y = pc.y - vp->y;
        d.z = pc.z - vp->z;
        float lim = (float)*(short*)(v + 0x4a6);
        float r = lim > 170.0f ? lim : 170.0f;
        if (r / 170.0 * 45.0 < d.Magnitude2D() && !lookingDown) {
            Delete_431(v);
            return;
        }
    }
    float rad = *(float*)(*(char**)(gModelInfos_431[*(short*)(v + 0x22)] + 0x14) + 0x24);
    FindObjectsInRange_431(m ? &m->pos : (CVector*)(v + 4), rad, true, &cnt, 2, 0, false, true, true, false, false);
    if (cnt || !(rvy * rpy + rvx * rpx < 0.0)) {
        Delete_431(v);
        return;
    }
    ((CVehicleModelInfo_431*)gModelInfos_431[*(short*)(v + 0x22)])->ChooseVehicleColour(v + 0x434, v + 0x435, v + 0x436, v + 0x437, 1);
    WorldAdd_431(v);
    if (*(unsigned short*)(v + 0x22) == 0x213 || *(unsigned short*)(v + 0x22) == 0x214 || *(int*)(v + 0x594) == 10)
        cruise = cruise / 3;
    if (IsPlayerInSpecialArea_431())
        *(float*)(v + 0x4c0) = (float)(rand() % 1000);
    if (type == 0xd)
        gLastCopCar_9e0bf8 = gTimeInMs_431;
    if (*(short*)(v + 0x22) == 0x1c9) {
        st = (st & 7) | 0x18;
        v[0x3b9] = 2;
    }
    if (*(int*)(v + 0x590) == 0 && (unsigned)type <= 0x17) {
        static const unsigned char kind[24] = {0, 1, 2, 2, 0, 0, 0, 2, 2, 2, 2, 2, 2, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};
        if (kind[type] == 0) {
            if (RandomRange_431(0, 20) == 0)
                ((CVehicle_431*)v)->Func_6d0130(0);
        } else if (kind[type] == 1) {
            if (RandomRange_431(0, 8) == 0)
                ((CVehicle_431*)v)->Func_6d0130(1);
        }
    }
    if (*(int*)(v + 0x594) == 9 && v[0x3b9] == 0) {
        st = (st & 7) | 0x18;
        v[0x3b9] = 6;
    }
    if (!boat && type != 0xd && !((CPed_431*)FindPlayerPed_431(-1))->Func_41cd20()
        && (g_9e0c77_431 || !(0.0f < g_9e0bfc_436)) && !gangZone && Func_42e0f0_431(v, type, *(unsigned*)&nodeA)) {
        if (IsPlayerInSpecialArea_431())
            g_9e0bfc_436 = GetRandomNumberInRange_431(240.0f, 480.0f);
        else
            g_9e0bfc_436 = GetRandomNumberInRange_431(600.0f, 1200.0f);
    } else if (startMoving) {
        short mm = *(short*)(v + 0x22);
        if ((mm == 0x1cf || mm == 0x1cd || mm == 0x209 || mm == 0x20a || mm == 0x245 || mm == 0x24a) && !g_bffc14_431
            && RandomRange_431(0, 7) == 0 && Func_42e580_431(v, type))
            Func_422980_431(v, type, 1, 1, 0, 0x63);
        else {
            Func_422980_431(v, type, 1, 1, 0, 0x63);
            unsigned char c2 = (unsigned char)(int)(cruise + 10.0f);
            st = (st & 7) | 0x18;
            v[0x3b9] = 2;
            cruise = c2;
            float cs = (float)c2;
            CVector f;
            CVector* fw = ((CVehicle_431*)v)->GetForward(&f);
            CVector s;
            s.x = fw->x * cs;
            s.y = fw->y * cs;
            s.z = cs * fw->z;
            *(float*)(v + 0x44) = (float)(s.x * 0.019999999552965164);
            *(float*)(v + 0x48) = (float)(s.y * 0.019999999552965164);
            *(float*)(v + 0x4c) = (float)(0.019999999552965164 * s.z);
            if ((IsPlayerInSpecialArea_431() || g_9e0c77_431) && *(char**)(v + 0x460))
                *(unsigned*)(*(char**)(v + 0x460) + 0x478) |= 0x800;
            v[0x42e] |= 8;
        }
    } else if (type != 0xd && type != 0x18) {
        g_9e0c02_431 = 1;
        Func_422980_431(v, type, 0, 0, 0, 0x63);
        g_9e0c02_431 = 0;
    } else
        Func_41cf20_431(v, 0);
    if (type == 0xd || type == 0x18)
        ((CVehicle_431*)v)->Func_70c480(1);
    MaybeSetModelDeletable_431(*(short*)(v + 0x22));
    ((CVehicleModelInfo_431*)gModelInfos_431[*(short*)(v + 0x22)])->Func_422310();
}

float FindGroundZFor2DCoord_434(float x, float y);  // 0x5829f0
bool  IsBoatModel_434(int id);                       // 0x4cfad0
void* VehicleNew_434(unsigned size);                 // 0x71d270
struct CBoatCtor_434 { char* Ctor_6f3a90(int model, int createdBy); }; // 0x6f3a90
char* CreateVehicleForModel_434(int model, int createdBy); // 0x422640
struct CEntityB_434 { float GetDistanceFromCentreOfMassToBase(); }; // 0x546c30
void  ClearSpaceForMissionEntity_434(const CVector* pos, CEntity* e); // 0x48bfe0
void  Func_4314d0_434(char* v);                      // 0x4314d0
void  WorldAdd_434(CEntity* e);                      // 0x57c410
struct CBike_434 { void BikeSetup(); };             // 0x6edb00
struct CAutomobile_434 { void AutomobileSetup(); }; // 0x6ddb50
struct CMissionEntities_434 { void Add(int handle, char type); }; // 0x468700
extern CMissionEntities_434 gMissionEntities_434;    // 0xb081a8
// a script vehicle of model at pos (z <= -100: on the ground), added to the world; mission cleanup
// registers it when missionCleanup
// 0x434170
char* CreateCar_434170(int model, CVector pos, bool missionCleanup) {
    char* v;
    if (IsBoatModel_434(model)) {
        void* m = VehicleNew_434(0x7e8);
        v = m ? ((CBoatCtor_434*)m)->Ctor_6f3a90(model, 2) : 0;
        if (pos.z <= -100.0)
            pos.z = FindGroundZFor2DCoord_434(pos.x, pos.y);
        pos.z += ((CEntityB_434*)v)->GetDistanceFromCentreOfMassToBase();
        ((CPlaceable*)v)->SetPosn(pos.x, pos.y, pos.z);
        ClearSpaceForMissionEntity_434(&pos, (CEntity*)v);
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
            int i = (v - gVehiclePool_42e->objects) / 0xa18;
            gMissionEntities_434.Add((i << 8) + (unsigned char)gVehiclePool_42e->flags[i], 1);
        }
        return v;
    }
    v = CreateVehicleForModel_434(model, 2);
    if (pos.z <= -100.0)
        pos.z = FindGroundZFor2DCoord_434(pos.x, pos.y);
    pos.z += ((CEntityB_434*)v)->GetDistanceFromCentreOfMassToBase();
    ((CPlaceable*)v)->SetPosn(pos.x, pos.y, pos.z);
    if (!missionCleanup) {
        int t = *(int*)(v + 0x590);
        if (t == 0)
            ((CAutomobile_434*)v)->AutomobileSetup();
        else if (t == 9)
            ((CBike_434*)v)->BikeSetup();
    }
    if (*(int*)(v + 0x590) == 6)
        v[0x5b9] |= 1;
    ClearSpaceForMissionEntity_434(&pos, (CEntity*)v);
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
        int i = (v - gVehiclePool_42e->objects) / 0xa18;
        gMissionEntities_434.Add((i << 8) + (unsigned char)gVehiclePool_42e->flags[i], 1);
    }
    int st = *(int*)(v + 0x594);
    if (st != 3 && st != 4 && st != 6)
        v[0x3dc] |= 1;
    return v;
}

extern unsigned gFrameCounter_434;          // 0xc0fd40
extern char* gKeptCars_9e0bc4[2];           // 0x9e0bc4
struct CVehicle_434 { char CanBeDeleted(); }; // 0x70b150
char Func_6f5300_434(char* v);              // 0x6f5300
struct CCamera_434 : CPlaceable {};
extern CCamera_434 gCamera_434;             // 0xbfc448
void WorldRemove_434(void* e);              // 0x57c480
struct CEntityV_434 { virtual void DeletingDtor(int flags); };
// every 8 frames, when fewer than 8 vehicle slots are free, the deletable random car nearest the camera
// (not one of the two kept ones) is removed
// 0x4344a0
void RemoveCarsIfThePoolGetsFull_4344a0() {
    if ((gFrameCounter_434 & 7) != 3)
        return;
    CPool_42e* p = gVehiclePool_42e;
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
        char* v = p->objects + i * 0xa18;
        if (p->flags[i] & 0x80 || !v)
            continue;
        short k;
        for (k = 0; k < 2; k++)
            if (gKeptCars_9e0bc4[k] == v)
                break;
        if (k < 2)
            continue;
        if ((v[0x428] & 8) || !((CVehicle_434*)v)->CanBeDeleted() || Func_6f5300_434(v))
            continue;
        CVector* q = *(char**)(v + 0x14) ? (CVector*)(*(char**)(v + 0x14) + 0x30) : (CVector*)(v + 4);
        CVector* c = gCamera_434.m_matrix ? &gCamera_434.m_matrix->pos : (CVector*)&gCamera_434.m_placement;
        float dx = c->x - q->x, dy = c->y - q->y, dz = c->z - q->z;
        float d = (float)sqrt(dx * dx + dy * dy + dz * dz);
        if (best > d) {
            best = d;
            found = v;
        }
    }
    if (found) {
        WorldRemove_434(found);
        ((CEntityV_434*)found)->DeletingDtor(1);
    }
}

CVector* FindPlayerCoors_434(CVector* out, int player);   // 0x560ce0
char*    FindPlayerVehicle_434(int player, bool remote);  // 0x560da0
bool     Func_4288a0_434(char* v, CVector target, char* e); // 0x4288a0 (route to a target)
CEntity* SlowVehicleAtPathNode_429140(CEntity* vehicle); // 0x425790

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
            gForbiddenNode_914840, entity->m_modelIndex == 0x21b, 0);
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
            nextLink = gPathCarLinks_42f[area][linkIndex + i];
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

    float offsetA = (float)((vehicle[0x3b7] + ((CCarPathLink_42f*)current)->OneWayLaneOffset()) * (double)5.4f);
    float offsetB = (float)((vehicle[0x3b8] + ((CCarPathLink_42f*)next)->OneWayLaneOffset()) * (double)5.4f);
    const float pointA[3] = {offsetA * currentDy + currentX, currentY - offsetA * currentDx, 0.0f};
    const float pointB[3] = {offsetB * nextDy + nextX, nextY - offsetB * nextDx, 0.0f};
    float length = PathLengthEstimate_42f(pointA, pointB, currentDx, currentDy, nextDx, nextDy);
    segmentTime = (int)(1000.0 / *(float*)(vehicle + 0x3c8) * length);
    if (segmentTime < 11)
        segmentTime = 10;
    if (gPathNodes_42f[nextNode & 0xffff] && (Node_42f(nextNode)[0x1a] & 0xf0) == 0x20) {
        SlowVehicleAtPathNode_429140((CEntity*)vehicle);
        vehicle[0x3ba] = 0x2d;
    }
    return false;
}

void Func_42ef00_434(char* other, char* veh, float* speed, float cruise);
// other vehicles (using collision, flag 1 of +0x1c) in the box, within 10 m in height and 3 m of the
// vehicle's forward slope, slow the vehicle down (0x42ef00)
// 0x434630
void Func_434630(CPtrNode_42f** list, char* v, float x1, float y1, float x2, float y2, float* speed, float cruise) {
    for (CPtrNode_42f* n = *list; n;) {
        char* o = n->item;
        n = n->next;
        if (o == v || *(unsigned short*)(o + 0x2c) == gScanCode_c100c0 || !(o[0x1c] & 1))
            continue;
        *(unsigned short*)(o + 0x2c) = gScanCode_c100c0;
        CVector c;
        ((CEntity_42f3*)o)->GetBoundCentre(&c);
        if (!(x1 < c.x) || !(x2 > c.x) || !(y1 < c.y) || !(y2 > c.y))
            continue;
        double cz = c.z;
        float h = (float)(cz - ((CEntity_42f3*)v)->GetPosition()->z);
        if (!(0.0f <= h))
            h = -(float)(cz - ((CEntity_42f3*)v)->GetPosition()->z);
        else
            h = (float)(cz - ((CEntity_42f3*)v)->GetPosition()->z);
        if (!(h < 10.0))
            continue;
        float* m14 = *(float**)(v + 0x14);
        CVector* vp = ((CEntity_42f3*)v)->GetPosition();
        float d = DistAlongLine2D_42f(vp->x, ((CEntity_42f3*)v)->GetPosition()->y, m14[4], m14[5], c.x, c.y);
        CVector f;
        double dz = ((CEntity_42f3*)v)->GetForward(&f)->z * d;
        float z = (float)(((CEntity_42f3*)v)->GetPosition()->z + dz);
        float e = c.z - z;
        if (!(0.0f < e))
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
    char* n = Node_42f(*(unsigned*)(v + 0x394));
    v[0x3d1] = (unsigned char)n[0x19] >> 4 & 3;
    if ((unsigned char)(((unsigned char)n[0x1a] >> 4) - 8) < 2)
        v[0x3d1] = (char)0xff;
    switch (v[0x3ba]) {
    case 2: case 4: case 0x2b: {
        CVector t1, t2, t3;
        CVector* a = FindPlayerCoors_434(&t1, -1);
        char* e = FindPlayerVehicle_434(-1, false);
        CVector p;
        p.z = FindPlayerCoors_434(&t2, -1)->z;
        p.y = FindPlayerCoors_434(&t3, -1)->y;
        p.x = a->x;
        return Func_4288a0_434(v, p, e);
    }
    case 8: case 12:
        return Func_429140_434(v);
    case 0xf: case 0x11: case 0x34: case 0x36: case 0x3d: case 0x41: case 0x42: case 0x43: case 0x44: {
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
    switch ((unsigned char)v[0x3ba]) {
    case 0: case 1: case 7: case 10: case 0xb: case 0x22:
    case 0x2d: case 0x2e: case 0x31: case 0x32:
        JoinCarWithRoadSystem_4314d0(v);
        return;
    case 2: case 3: case 4: case 5: case 6: case 0x15:
    case 0x18: case 0x19: case 0x1a: case 0x2b: case 0x2c: case 0x40:
        destination = FindPlayerCoors_434(&position, -1);
        break;
    case 8: case 9: case 0xc: case 0xd: case 0xe: case 0x21:
        destination = (CVector*)(v + 0x3ec);
        break;
    case 0xf: case 0x10: case 0x11: case 0x12: case 0x13: case 0x1b: case 0x1c:
    case 0x1d: case 0x1e: case 0x1f: case 0x20: case 0x34: case 0x35: case 0x36:
    case 0x37: case 0x3c: case 0x3d: case 0x41: case 0x42: case 0x43: case 0x44: {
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
void GenerateRandomCars_4366a0() {
    if (g_bd6f3d_436) {
        g_9e0c00_436 = 2;
        return;
    }
    if (Func_446840_436() || gCurrArea_436)
        return;
    if (IsPlayerInSpecialArea_436() && g_9e0bfc_436 > 480.0)
        g_9e0bfc_436 = GetRandomNumberInRange_436(240.0f, 480.0f);
    g_9e0bfc_436 = g_9e0bfc_436 - (float)(gTimeStep_436 / 50.0);
    if (gNumRandomCars_9e0bd4 < 0x2d) {
        if (!g_9e0c00_436) {
            GenerateOneRandomCar_431fb0();
            GenerateOneRandomCar_431fb0();
        } else if (!--g_9e0c00_436) {
            for (int i = 100; i; i--)
                GenerateOneRandomCar_431fb0();
            g_ca8970_436 = 0x14;
        }
    }
    Func_707c20_436();
    Func_702200_436();
    if ((gPrevTimeInMs_436 ^ gTimeInMs_436) & ~0xfffu)
        Func_431910_436();
}

struct CUpsideDownCars_4367 { void Remove(int handle); }; // 0x468b30
extern CUpsideDownCars_4367 gUpsideDownCars_4367;       // 0xb08408
void Func_434e70_4367(char* v);                          // 0x434e70
// a vehicle teleported to (x, y, z) (ground when z <= -100; with addHeight raised by its centre of mass
// height): its upside-down check dropped, the space cleared, cars / bikes set on their wheels
// 0x4367a0
void SetCarCoordinates_4367a0(char* veh, float x, float y, float z, int b, char addHeight) {
    CPool_42e* pool = gVehiclePool_42e;
    int i = (int)(veh - pool->objects) / 0xa18;
    int handle = (i << 8) + (unsigned char)pool->flags[i];
    if (z <= -100.0)
        z = FindGroundZFor2DCoord_434(x, y);
    if (addHeight)
        z = ((CEntityB_434*)veh)->GetDistanceFromCentreOfMassToBase() + z;
    typedef void(__thiscall * V4)(char*, int);
    (*(V4*)(*(char**)veh + 0x10))(veh, 0);
    gUpsideDownCars_4367.Remove(handle);
    CVector p = {x, y, z};
    typedef void(__thiscall * V14)(char*, CVector, int);
    (*(V14*)(*(char**)veh + 0x38))(veh, p, b);
    int type = *(int*)(veh + 0x590);
    if (type == 5) {
        CVector q = {x, y, z};
        ClearSpaceForMissionEntity_434(&q, (CEntity*)veh);
        veh[0x3bb] = 0;
        return;
    }
    if (type == 0 || type == 0xb)
        ((CAutomobile_434*)veh)->AutomobileSetup();
    else if (type == 9)
        ((CBike_434*)veh)->BikeSetup();
    CVector q = {x, y, z};
    ClearSpaceForMissionEntity_434(&q, (CEntity*)veh);
    Func_434e70_4367(veh);
    veh[0x3bb] = 0;
}

int   CheckRouteNodesLoaded_438(char* v);    // 0x4239c0
void  Func_436c40_438(char* v);              // 0x436c40
bool  Func_434cd0_438(char* v);              // 0x434cd0
void  Func_430be0_438(char* v, CVector* pos); // 0x430be0
void  PathPositionAndSpeed_438(const CVector* a, const CVector* b, const CVector* da, const CVector* db, float t,
                               int time, CVector* pos, CVector* speed); // 0x43f0b0
void Func_434630_436(void* list, char* veh, float x1, float y1, float x2, float y2, float* speed,
                                      float cruise); // 0x434630
void Func_42f300_436(void* list, char* veh, float x1, float y1, float x2, float y2,
                                         float* speed, float cruise); // 0x42f300
extern char gRepeatSectors_c2c5f0[];  // 0xc2c5f0 (16x16 repeat sectors: vehicles, peds, objects lists)

float GetATanOfXY_54cbd0(float x, float y);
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
    for (int corner = 0; corner < 2; ++corner) {
        float width = corner == 0 ? movingBounds[3] : -movingBounds[3];
        float x = movingForward->x * movingBounds[4] + (a.x - b.x) + movingForward->y * width;
        float y = (a.y - b.y) + movingForward->y * movingBounds[4] - movingForward->x * width;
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
        float width = corner & 1 ? -movingBounds[3] : movingBounds[3];
        float length = movingBounds[corner < 2 ? 4 : 1];
        float x = (a.x + movingForward->x * length) + movingForward->y * width;
        float y = (a.y + movingForward->y * length) - movingForward->x * width;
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
        obstacle->Func_568e60(avoided);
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

    if (!(time > 0.0f && time < 0.5f) || (other[0x36] & 7) != 2
        || gTimeInMs_42f - *(unsigned*)(vehicle + 0x3b0) <= 15000
        || gTimeInMs_42f - *(unsigned*)(other + 0x3b0) <= 15000)
        return;

    float dot = car->m_matrix->up.y * obstacle->GetMatrix()->up.y
        + car->m_matrix->up.x * obstacle->GetMatrix()->up.x;
    if (other != FindPlayerVehicle_42e(-1, false) && dot < -0.5f
        && (unsigned)vehicle < (unsigned)other) {
        float minimum = (float)(cruise * 0.20000000298023224);
        if (minimum < *speed)
            minimum = *speed;
        *speed = minimum;
        if ((vehicle[0x36] & 0xf8) == 0x10)
            SlowVehicleAtPathNode_429140(car);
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
    Func_5b3320(&footprint.horizontalOrigin, matrix, &horizontalOrigin);
    Func_5b3260(&footprint.horizontalAxis, matrix, &horizontalAxis);
    Func_5b3320(&footprint.verticalOrigin, matrix, &verticalOrigin);
    Func_5b3260(&footprint.verticalAxis, matrix, &verticalAxis);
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
    if ((mission == 0x10 && obstacle == target)
        || (mission == 0x35 && (obstacle == target || (type == 2 && (obstacle[0x42b] & 8))))
        || (mission == 0x37 && type == 3 && (*(unsigned*)(obstacle + 0x46c) & 0x100)
            && *(char**)(obstacle + 0x58c) == target))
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
    if ((vehicle[0x3ba] == 3 && obstacle == FindPlayerPed_431(-1))
        || (vehicle[0x3ba] == 0x37 && obstacle == *(char**)(vehicle + 0x41c)))
        return;
    const CVector* origin = Pos_42f(vehicle);
    const CVector* position = Pos_42f(obstacle);
    float dx = position->x - origin->x;
    float dy = position->y - origin->y;
    float heading = GetATanOfXY_54cbd0(dx, dy);
    float distance = sqrtf(dx * dx + dy * dy);
    if (distance >= 1.0f) {
        float width = (float)(SteeringBounds_428(vehicle)[3] * 2.4000000953674316 + 0.800000011920929);
        WidenObstacleAngles_428(heading, (float)(width / distance * 0.5), left, right);
    }
}

extern unsigned short gObstacleModel_93fd7c; // 0x93fd7c
extern unsigned short gObstacleModel_93fda0; // 0x93fda0
extern unsigned short gObstacleModel_93fda4; // 0x93fda4
extern unsigned short gObstacleModel_93fda8; // 0x93fda8
extern unsigned short gObstacleModel_93fdac; // 0x93fdac

// 0x428560
void Func_428560(char* obstacle, char* vehicle, float* left, float* right) {
    int model = *(short*)(obstacle + 0x22);
    float rightOffset = 0.0f;
    float forwardOffset = 0.0f;
    if (model == gObstacleModel_93fd7c) {
        rightOffset = 2.957f;
        forwardOffset = 0.147f;
    } else if (model == gObstacleModel_93fda0) {
        rightOffset = 0.744f;
    } else if (model == gObstacleModel_93fda4) {
        rightOffset = 0.043f;
    } else if (model == gObstacleModel_93fda8) {
        rightOffset = 1.143f;
        forwardOffset = 0.145f;
    } else if (model == gObstacleModel_93fdac) {
        forwardOffset = -0.048f;
    } else if (!((CUnk_422467*)gModelInfos_42f[model])->Func_4224b0()) {
        return;
    }
    CVector position = *Pos_42f(obstacle);
    CMatrix*& matrix = *(CMatrix**)(obstacle + 0x14);
    if (!matrix) {
        ((CPlaceable*)obstacle)->AllocateMatrix();
        ((CObstacleTransform_42f*)(obstacle + 4))->UpdateMatrix(matrix);
    }
    position.x += matrix->right.x * rightOffset + matrix->up.x * forwardOffset;
    position.y += matrix->right.y * rightOffset + matrix->up.y * forwardOffset;
    const CVector* origin = Pos_42f(vehicle);
    float dx = position.x - origin->x;
    float dy = position.y - origin->y;
    float heading = GetATanOfXY_54cbd0(dx, dy);
    float width = (float)(SteeringBounds_428(vehicle)[3] * 2.4000000953674316 + 0.30000001192092896);
    float distance = sqrtf(dx * dx + dy * dy);
    WidenObstacleAngles_428(heading, (float)(width / distance * 0.5), left, right);
}

// Find the boundaries of the clear heading interval around the preferred heading.
// 0x4347f0
float AvoidSteeringObstacles_4347f0(char* vehicle, char* ignore, float heading, float currentHeading, float scale) {
    float vx = *(float*)(vehicle + 0x44);
    float vy = *(float*)(vehicle + 0x48);
    float speed = sqrtf(vx * vx + vy * vy);
    float radius = (float)(speed / 0.4000000059604645 + 1.0);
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

    if (gScanCode_c100c0 < 0xffff)
        ++gScanCode_c100c0;
    else {
        ClearScanCodes_42e();
        gScanCode_c100c0 = 1;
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
                CPtrNode_42f** sector = (CPtrNode_42f**)(gRepeatSectors_c2c5f0 + ((x & 15) + (y & 15) * 16) * 12);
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
    float forwardMagnitude = sqrtf(forwardX * forwardX + forwardY * forwardY);
    if (forwardMagnitude == 0.0f) {
        forwardX = 1.0f;
    } else {
        forwardX /= forwardMagnitude;
        forwardY /= forwardMagnitude;
    }
    const CVector* position = Pos_42f(vehicle);
    float wantedHeading = GetATanOfXY_54cbd0(x - position->x, y - position->y);
    float heading = GetATanOfXY_54cbd0(forwardX, forwardY);
    char mode = vehicle[0x3b9];
    if (mode == 2 || mode == 5 || mode == 6)
        wantedHeading = AvoidSteeringObstacles_4347f0(vehicle, ignore, wantedHeading, heading, 1.0f);
    float steering = WrapSteeringAngle_434(wantedHeading - heading);
    CVector& velocity = *(CVector*)(vehicle + 0x44);
    if (0.3f < sqrtf(velocity.MagnitudeSqrInline()) && 0.7f < fabsf(steering))
        *handbrake = 1;
    float limit = Func_429a70_41e(vehicle);
    if (steering < -limit)
        steering = -limit;
    if (limit < steering)
        steering = limit;

    position = Pos_42f(vehicle);
    wantedHeading = GetATanOfXY_54cbd0(x - position->x, y - position->y);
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
        if (*(int*)(vehicle + 0x594) == 10 && 3.0f < speedError && *(float*)(vehicle + 0x818) <= 0.0f)
            *(float*)(vehicle + 0x818) = 10.0f;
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
    int sx1 = (int)(float)floor(x1 / 50.0 + 60.0);
    sx1 = sx1 < 1 ? 0 : sx1;
    int sy1 = (int)(float)floor(y1 / 50.0 + 60.0);
    sy1 = sy1 < 1 ? 0 : sy1;
    int sx2 = (int)(float)floor(x2 / 50.0 + 60.0);
    if (sx2 >= 0x77)
        sx2 = 0x77;
    int sy2 = (int)(float)floor(y2 / 50.0 + 60.0);
    if (sy2 >= 0x77)
        sy2 = 0x77;
    if (gScanCode_c100c0 < 0xffff)
        gScanCode_c100c0++;
    else {
        ClearScanCodes_42e();
        gScanCode_c100c0 = 1;
    }
    float speed = (unsigned char)v[0x3d0] * *(float*)(v + 0x3d4);
    for (int y = sy1; y <= sy2; y++)
        for (int x = sx1; x <= sx2; x++) {
            char* s = gRepeatSectors_c2c5f0 + ((x & 0xf) + (y & 0xf) * 16) * 0xc;
            if (v[0x3b9] != 6)
                Func_434630_436(s, v, x1, y1, x2, y2, &speed,
                                                 (unsigned char)v[0x3d0] * *(float*)(v + 0x3d4));
            Func_426e70_42e(s + 4, v, x1, y1, x2, y2, &speed,
                                             (unsigned char)v[0x3d0] * *(float*)(v + 0x3d4));
            Func_42f300_436(s + 8, v, x1, y1, x2, y2, &speed,
                                                (unsigned char)v[0x3d0] * *(float*)(v + 0x3d4));
        }
    v[0x429] |= 0x20;
    if (v[0x3b9] != 0 && v[0x3b9] != 4)
        return ((unsigned char)v[0x3d0] * *(float*)(v + 0x3d4) + speed) * 0.5f;
    return speed;
}

char Func_4a3b60_436(char* v, char force); // 0x4a3b60
char Func_4a38e0_436(char* v);             // 0x4a38e0
void Func_41cf00_436(char* v);             // 0x41cf00
extern unsigned gFrameCounter_436;         // 0xc0fd40
extern float gTimeStep_4368;               // 0xc0fd50
// every 4 frames the wanted speed (+0x3cc: 0 at lights / 0x4a38e0), then the cruise speed (+0x3c8) eases to
// it (up 0.05, down 0.7 per time step; below 0.1 straight to 0)
// 0x436c40
void Func_436c40(char* v) {
    if (((*(unsigned short*)(v + 0x20) + gFrameCounter_436) & 3) == 0) {
        if (Func_4a3b60_436(v, 0) || Func_4a38e0_436(v)) {
            Func_41cf00_436(v);
            *(float*)(v + 0x3cc) = 0.0f;
        } else
            *(float*)(v + 0x3cc) = Func_4368f0(v);
    }
    float want = *(float*)(v + 0x3cc), cur = *(float*)(v + 0x3c8);
    if (cur <= want) {
        if (cur < want) {
            float s = (float)(gTimeStep_4368 * 0.05000000074505806 + cur);
            ((CAutoPilot_42f*)(v + 0x390))->ModifySpeed(s < want ? s : want);
        }
    } else if (cur != 0.0f) {
        if (0.10000000149011612 <= cur) {
            float s = (float)(cur - gTimeStep_4368 * 0.699999988079071);
            ((CAutoPilot_42f*)(v + 0x390))->ModifySpeed(want < s ? s : want);
        } else if (*(float*)(v + 0x3c8) != 0.0f)
            ((CAutoPilot_42f*)(v + 0x390))->ModifySpeed(0.0f);
    }
}

static CVector RouteLinkDirection_436(char* link, signed char direction) {
    CVector result = {
        (float)((signed char)link[8] * 0.009999999776482582 * direction),
        (float)((signed char)link[9] * 0.009999999776482582 * direction), 0.0f
    };
    return result;
}

static float RouteLaneOffset_436(char* link, signed char lane) {
    return (float)((lane + ((CCarPathLink_42f*)link)->OneWayLaneOffset()) * 5.400000095367432);
}

static CVector RouteLanePosition_436(char* link, const CVector& direction, float offset) {
    CVector result = {
        (float)(*(short*)link * 0.125 + direction.y * offset),
        (float)(*(short*)(link + 2) * 0.125 - direction.x * offset), 0.0f
    };
    return result;
}

// 0x436da0
void SteerAlongPath_436da0(CVehicle* vehicle, float* steer, float* gas, float* brake, char* handbrake) {
    char* v = (char*)vehicle;
    if (CheckRouteNodesLoaded_438(v))
        return;

    CMatrix* matrix = *(CMatrix**)(v + 0x14);
    float forwardX = matrix->up.x;
    float forwardY = matrix->up.y;
    float forwardMagnitude = sqrtf(forwardX * forwardX + forwardY * forwardY);
    if (forwardMagnitude == 0.0f) {
        forwardX = 1.0f;
    } else {
        forwardX /= forwardMagnitude;
        forwardY /= forwardMagnitude;
    }

    unsigned short& currentLink = *(unsigned short*)(v + 0x3a4);
    unsigned short& nextLink = *(unsigned short*)(v + 0x3a6);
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
    if (*(int*)(v + 0x594) == 10) {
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
    if (!(5.0f <= distance && (dot <= 0.0f || 8.0f <= distance)
          && dot / (linkDistance * distance) <= 0.699999988079071 && currentLink != nextLink)) {
        if (Func_434cd0(v)) {
            CVector destination;
            bool direct = true;
            switch (v[0x3ba]) {
            case 2: case 4: case 0x2b:
                ++v[0x3ba];
                FindPlayerCoors_434(&destination, -1);
                break;
            case 8: case 0xc:
                ++v[0x3ba];
                destination = *(CVector*)(v + 0x3ec);
                break;
            case 0xf: case 0x11:
                ++v[0x3ba];
                destination = *Pos_42f(*(char**)(v + 0x41c));
                break;
            case 0x41: case 0x42: case 0x43: case 0x44:
                v[0x3ba] -= 0x24;
                destination = *Pos_42f(*(char**)(v + 0x41c));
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
    float wantedHeading = GetATanOfXY_54cbd0(target.x - Pos_42f(v)->x, target.y - Pos_42f(v)->y);
    float heading = GetATanOfXY_54cbd0(forwardX, forwardY);
    char mode = v[0x3b9];
    if (mode == 2 || mode == 5 || mode == 6)
        wantedHeading = AvoidSteeringObstacles_4347f0(v, 0, wantedHeading, heading, 1.0f);
    float steering = WrapSteeringAngle_434(wantedHeading - heading);
    float steeringLimit = Func_429a70_41e(v);
    if (steering < -steeringLimit)
        steering = -steeringLimit;
    if (steeringLimit < steering)
        steering = steeringLimit;
    matrix = *(CMatrix**)(v + 0x14);
    float speed = (float)(DotProduct_42f((CVector*)(v + 0x44), &matrix->up) * 60.0);
    float cruise = (unsigned char)v[0x3d0];
    float trafficSpeed = 1.0f;
    mode = v[0x3b9];
    if (mode == 0 || mode == 1 || mode == 4 || mode == 6)
        trafficSpeed = Func_4368f0(v) / cruise;
    if (((mode == 0 || mode == 1 || mode == 5 || mode == 6) && Func_4a3b60_436(v, 0))) {
        Func_41cf00_436(v);
        trafficSpeed = 0.0f;
    }
    if (Func_4a38e0_436(v)) {
        Func_41cf00_436(v);
        trafficSpeed = 0.0f;
    }

    laneOffset = RouteLaneOffset_436(CarLink_42f(currentLink), v[0x3b7]);
    target = RouteLanePosition_436(CarLink_42f(currentLink), currentDirection, laneOffset);
    wantedHeading = GetATanOfXY_54cbd0(target.x - Pos_42f(v)->x, target.y - Pos_42f(v)->y);
    float headingSpeed = SteeringAngleSpeedFactor_4238e0(wantedHeading - heading, 0.4f, 1.2f, 0.4f);
    float currentDirectionHeading = GetATanOfXY_54cbd0(currentDirection.x, currentDirection.y);
    float nextDirectionHeading = GetATanOfXY_54cbd0(nextDirection.x, nextDirection.y);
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
        if (*(int*)(v + 0x594) == 10 && 3.0f < speedError && *(float*)(v + 0x818) <= 0.0f)
            *(float*)(v + 0x818) = 10.0f;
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
            *(unsigned*)(v + 0x3bc) = gTimeInMs_42f + 2000;
        }
    }
}

// a vehicle on rails along its autopilot route: stops for temp actions 1 / 0x18 (until +0x3bc) and 12,
// else moves on at the node time, places itself on the curve between the two car path links (lane
// offsets, a per-vehicle wobble in the directions) and takes its speed
// 0x438c50
void Func_438c50(char* v) {
    CheckRouteNodesLoaded_438(v);
    if (v[0x3dc] & 1)
        return;
    char ta = v[0x3bb];
    if (ta == 1 || ta == 0x18 || ta == 12) {
        *(float*)(v + 0x44) = 0.0f;
        *(float*)(v + 0x48) = 0.0f;
        *(float*)(v + 0x4c) = 0.0f;
        ((CAutoPilot_42f*)(v + 0x390))->ModifySpeed(0.0f);
        if (ta != 12 && *(unsigned*)(v + 0x3bc) < gTimeInMs_42f) {
            v[0x3bb] = 0;
            *(unsigned*)(v + 0x3ac) = gTimeInMs_42f;
            *(unsigned*)(v + 0x3b0) = gTimeInMs_42f;
        }
        return;
    }
    Func_436c40_438(v);
    if ((__int64)(*(int*)(v + 0x39c) + *(int*)(v + 0x3a0)) <= (__int64)gTimeInMs_42f)
        Func_434cd0_438(v);
    if ((v[0x36] & 0xf8) == 0x18)
        return;
    float t = (float)(gTimeInMs_42f - *(unsigned*)(v + 0x39c)) / (float)*(int*)(v + 0x3a0);
    char* la = CarLink_42f(*(unsigned short*)(v + 0x3a4));
    char* lb = CarLink_42f(*(unsigned short*)(v + 0x3a6));
    float k = (float)0.009999999776482582;
    float dxA = la[8] * k * v[0x3b5], dyA = la[9] * k * v[0x3b5];
    float dxB = lb[8] * k * v[0x3b6], dyB = v[0x3b6] * lb[9] * k;
    float offA = (float)((v[0x3b7] + ((CCarPathLink_42f*)la)->OneWayLaneOffset()) * 5.400000095367432);
    float offB = (float)((v[0x3b8] + ((CCarPathLink_42f*)lb)->OneWayLaneOffset()) * 5.400000095367432);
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
