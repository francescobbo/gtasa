#include "Placeable.h"
#include "Vector.h"
#include <math.h>
#include <string.h>
#include <stdlib.h>

// Unit 0x427520-0x439140 (start: low objmap boundary, cut by affinity): car generation (behaviour; names ours).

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
// the per-frame car generation: (outside, not blocked by 0x446840) two cars a frame below 45 random cars,
// 100 at once when the start countdown (0x9e0c00) runs out; then 0x707c20, 0x702200 and every 4096 ms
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
void  Func_42fcf0_431(char* veh);         // 0x42fcf0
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
void  Func_41cf20_431(char* veh, int a);  // 0x41cf20
void  MaybeSetModelDeletable_431(int id); // 0x40ca50
struct CVehicle_431 {
    int   Func_70b040();                  // 0x70b040
    void  Func_71d740(unsigned short a);  // 0x71d740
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
            Func_42fcf0_431(v);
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
