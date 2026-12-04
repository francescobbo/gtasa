// units.txt row 0x701f84-0x702b60 (between CPlane and CQuadBike): ambient plane / helicopter generation.
// Placeholder names; globals and layouts by offset.
#include <stdlib.h>
#include "DraftArg.h"
#include "EventGroup.h"
#include <math.h>
#include "Vector.h"
#include "Ped.h"
#include "Vehicle.h"

extern unsigned gFrameCounter;                 // 0xc0fd40
extern unsigned gTimeMs;                       // 0xc0fd74
extern char g_94b3e8;                          // 0x94b3e8 (generation enabled)
extern int gPlaneState;                        // 0xcb9188 (1: a model is chosen, create when loaded)
extern int gPlaneModel_cb9184;                 // 0xcb9184
extern unsigned gLastPlaneTime;                // 0xcb918c
extern int gCurrArea;                          // 0xbffbe4
extern char g_bd6f3e;                          // 0xbd6f3e
extern char g_c98fcc;                          // 0xc98fcc
extern short gWeatherRegion;                   // 0xd0d064
extern short gOldWeather;                      // 0xd0d070
extern short gNewWeather;                      // 0xd0d06c
extern unsigned char gStreamingLoaded[][0x14]; // 0x95c8b0 (+0 == 1: loaded)
struct CVehPool_702 {
    char* GetAt(int i); // 0x41dae0, size +0x8
    int pad[2];
    int size;
};
extern CVehPool_702* gVehiclePool; // 0xc018ac
struct CVehT_702 {
    int Func_70b040(); // 0x70b040
};
CPed* FindPlayerPed(int n);                         // 0x560ee0
CVehT_702* FindPlayerVehicle_560da0(int n, bool b); // 0x560da0
int CountAircraft_7018c0();                         // 0x7018c0
bool Func_701910();                                 // 0x701910
bool Func_701a30();                                 // 0x701a30
bool Func_469de0();                                 // 0x469de0
bool IsPlayerInSpecialArea();                       // 0x4449a0
void RequestModel(int id, int flags);               // 0x408b00

// creation callees
void FindPlaneCreationCoors_702(CVector* pos, CVector* dir, float* angle, float* speed, bool military); // 0x701f90
void* VehicleNew(unsigned size);                                                                        // 0x71d270
struct CAircraftCtor_702 {
    char* CtorHeli(int model, int createdBy);  // 0x6f8a10
    char* CtorPlane(int model, int createdBy); // 0x6fdb00
};
struct CAircraft_702 {
    void SetPosn(CVector* p);                     // 0x4259e0
    void Func_6f8990(float angle);                // 0x6f8990
    void SetMoveSpeed(float x, float y, float z); // 0x443d90
    void Func_41cc90(int a);                      // 0x41cc90
    void Func_6ff9d0();                           // 0x6ff9d0
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x14];
    float* field_14; // +0x14
};
void JoinCarWithRoadSystem(char* v);              // 0x4314d0
void WorldAdd(char* e);                           // 0x57c410
float* FindPlayerCoors_560ce0(float* out, int n); // 0x560ce0
char* Func_57ff10_702(CVector a, CVector b);      // 0x57ff10
char* Func_580060_702(CVector a, CVector b);      // 0x580060
char* FindPedGroupOf(char* ped);                  // 0x6139f0
struct CEvent_702 {
    void Ctor(char* veh, float r); // 0x4ba010
    void Dtor();                   // 0x4ba0b0
    char d[0x1c];
};
struct CGroupEvents_702 {
    void Func_612ef0(CEvent_702* e); // 0x612ef0
};
void SetModelIsDeletable(int id);    // 0x40a060
void SetModelTxdIsDeletable(int id); // 0x40a0c0
static CVector EntPos_702(char* e) { return *(*(char**)(e + 0x14) ? (CVector*)(*(char**)(e + 0x14) + 0x30) : (CVector*)(e + 4)); }

// 0x8a8c68 / 0x8a36c8 (military) or 0x8b0050 / 0x8a2454 (civil) are the scale / base floats
extern float g_8a8c68;                                                                                   // 0x8a8c68
extern float g_8a36c8;                                                                                   // 0x8a36c8
extern float g_8b0050;                                                                                   // 0x8b0050
extern float g_8a2454;                                                                                   // 0x8a2454
extern double g_8a1fa8;                                                                                  // 0x8a1fa8
extern double g_8a2b68;                                                                                  // 0x8a2b68
extern double g_8a1d50;                                                                                  // 0x8a1d50
extern float g_bfcdcc;                                                                                   // 0xbfcdcc
extern float g_bfcdd0;                                                                                   // 0xbfcdd0
extern float g_bfcdd4;                                                                                   // 0xbfcdd4
extern float g_8a250c;                                                                                   // 0x8a250c
extern unsigned short gScanCode;                                                                         // 0xc100c0
void ClearScanCodes();                                                                                   // 0x57c660
float GetATanOfXY(float x, float y);                                                                     // 0x54cbd0
bool IsLineOfSightClear(CVector* a, CVector* b, char c, char d, char e, char f, char g, char h, char i); // 0x583820
char Func_419230(int x, int y, void* buf, void* a, void* b, void* c);                                    // 0x419230 cdecl (the asm pushes the sphere three times)
struct CColSphere_701 {
    float c[3];
    float r;
    char pad[4];
    void Set(float r, CVector* c, char a, char b, unsigned char l); // 0x41aa80
};

// 0x701f90
void FindPlaneCreationCoors_702(CVector* pos, CVector* dir, float* angle, float* speed, bool military) {
    float* p = (float*)pos;
    float* q = (float*)dir;
    float scale = military ? g_8a8c68 : g_8b0050;
    float base = military ? g_8a36c8 : g_8a2454;
    for (int i = 0; i < 500; i += 10) {
        float t = (float)((double)(rand() % 360) * g_8a1fa8 / g_8a2b68);
        float buf1[3];
        float* src = FindPlayerCoors_560ce0(buf1, -1);
        p[0] = src[0];
        p[1] = src[1];
        p[2] = src[2];
        *speed = (float)(rand() & 0xf) + base + (float)i;
        p[0] += (float)cos(t) * scale; // _CIcos
        float t2 = (float)sin(t);      // _CIsin
        p[1] += t2 * scale;
        p[2] += *speed;
        float buf2[3];
        src = FindPlayerCoors_560ce0(buf2, -1);
        q[0] = src[0];
        q[1] = src[1];
        q[2] = src[2];
        float t3 = (float)((double)(rand() & 0x1f) + g_8a1d50);
        float o0 = t3 * g_bfcdcc;
        float o1 = g_bfcdd0 * t3;
        float o2 = t3 * g_bfcdd4;
        q[0] = q[0] + o0;
        q[1] = q[1] + o1;
        q[2] = q[2] + o2 + *speed;
        *angle = GetATanOfXY(q[0] - p[0], q[1] - p[1]);
        float d[3], far[3];
        for (int k = 0; k < 3; k++) {
            d[k] = q[k] - p[k];
            far[k] = q[k] + d[k];
        }
        if (gScanCode < 0xffff) {
            gScanCode++;
        } else {
            ClearScanCodes();
            gScanCode = 1;
        }
        CColSphere_701 sphere;
        sphere.Set(g_8a250c, pos, 0, 0, 0xff);
        if (IsLineOfSightClear(pos, (CVector*)far, 1, 0, 0, 0, 0, 0, 0)) {
            char b1[28];
            if (!Func_419230((int)pos->x, (int)pos->y, b1, &sphere, &sphere, &sphere)) // 0x853e30 = _ftol
                break;
        }
    }
    *speed = (float)((double)*speed + g_8a1d50);
    q[2] = (float)((double)q[2] + g_8a1d50);
}

// the chosen aircraft created (heli 497: towards a ped or a vehicle's driver, with an event to them)
static void CreateAircraft_702() {
    CVector pos, dir;
    float angle, speed;
    if (gPlaneModel_cb9184 == 0x1f1) {
        FindPlaneCreationCoors_702(&pos, &dir, &angle, &speed, false);
        char* mem = (char*)VehicleNew(0xa18);
        char* h = mem ? ((CAircraftCtor_702*)mem)->CtorHeli(gPlaneModel_cb9184, 1) : 0;
        ((CAircraft_702*)h)->SetPosn(&pos);
        ((CAircraft_702*)h)->Func_6f8990(angle);
        JoinCarWithRoadSystem(h);
        *(float*)(h + 0x84c) = 0.22f;
        h[0x36] = (h[0x36] & 7) | 0x18;
        WorldAdd(h);
        *(float*)(h + 0x9b4) = angle;
        h[0x3ba] = 0x26;
        *(float*)(h + 0x9a8) = speed;
        *(float*)(h + 0x9b0) = speed;
        float sy = (float)(sinf(angle) * 0.6666666865348816);
        float sx = (float)(cosf(angle) * 0.6666666865348816);
        ((CAircraft_702*)h)->SetMoveSpeed(sx, sy, 0.0f);
        h[0x42c] |= 0x40;
        *(short*)(h + 0x4a6) = 0xff;
        h[0x3d0] = 0x32;
        ((CAircraft_702*)h)->Func_41cc90(1);
        int r = rand() % 2;
        if (r == 0) {
            float pp[3];
            float* q = FindPlayerCoors_560ce0(pp, -1);
            CVector qv;
            qv.x = q[0];
            qv.y = q[1];
            qv.z = q[2];
            char* t = Func_57ff10_702(EntPos_702(h), qv);
            if (t) {
                *(char**)(h + 0x41c) = t;
                h[0x3ba] = 0x27;
                ((CEntity*)t)->RegisterReference((void**)((char**)(h + 0x41c)));
                h[0x988] |= 2;
                h[0x3db] |= 0xa0;
            }
        } else if (r == 1) {
            float pp[3];
            float* q = FindPlayerCoors_560ce0(pp, -1);
            CVector qv;
            qv.x = q[0];
            qv.y = q[1];
            qv.z = q[2];
            CEntity* t = (CEntity*)(Func_580060_702(EntPos_702(h), qv));
            if (((char*)t)) {
                h[0x3ba] = 0x27;
                *(char**)(h + 0x41c) = ((char*)t);
                ((CEntity*)((char*)t))->RegisterReference((void**)((char**)(h + 0x41c)));
                h[0x988] |= 2;
                h[0x3db] |= 0xa0;
                char* g = FindPedGroupOf(((char*)t));
                if (g && g[0x2d0] != 1) {
                    CEvent_702 ev;
                    ev.Ctor(h, 200.0f);
                    *(short*)(ev.d + 0xe) = 0x5e1;
                    ((CGroupEvents_702*)(g + 0x30))->Func_612ef0(&ev);
                    ev.Dtor();
                } else if (!((CPed*)((char*)t))->IsPlayer() && ((char*)t)[0x484] != 2 && *(int*)(((char*)t) + 0x598) != 6) {
                    CEvent_702 ev;
                    ev.Ctor(h, 200.0f);
                    *(short*)(ev.d + 0xe) = 0x38f;
                    ((CEventGroup*)(*(char**)(((char*)t) + 0x47c) + 0x68))->Add((CEvent*)(&ev), 0);
                    ev.Dtor();
                }
            }
        }
    } else {
        bool mil = gPlaneModel_cb9184 == 0x241 || gPlaneModel_cb9184 == 0x250;
        FindPlaneCreationCoors_702(&pos, &dir, &angle, &speed, mil);
        char* mem = (char*)VehicleNew(0xa04);
        char* pl = mem ? ((CAircraftCtor_702*)mem)->CtorPlane(gPlaneModel_cb9184, 1) : 0;
        ((CAircraft_702*)pl)->SetPosn(&pos);
        *(float*)(pl + 0x9a4) = angle;
        ((CAircraft_702*)pl)->Func_6f8990(angle);
        JoinCarWithRoadSystem(pl);
        pl[0x36] = (pl[0x36] & 7) | 0x18;
        WorldAdd(pl);
        *(float*)(pl + 0x9b4) = angle;
        *(float*)(pl + 0x9b8) = angle;
        pl[0x3ba] = 0x24;
        *(float*)(pl + 0x9a8) = speed;
        *(float*)(pl + 0x9b0) = speed;
        float sy = (float)(sinf(angle) * 0.6666666865348816);
        float sx = (float)(cosf(angle) * 0.6666666865348816);
        ((CAircraft_702*)pl)->SetMoveSpeed(sx, sy, 0.0f);
        pl[0x42c] |= 0x40;
        if (!mil && gPlaneModel_cb9184 != 0x208)
            *(short*)(pl + 0x4a6) = 0x96;
        else {
            *(short*)(pl + 0x4a6) = 0x168;
            if (mil)
                *(unsigned*)(pl + 0x1c) &= ~1u;
        }
        if (gPlaneModel_cb9184 == 0x208) {
            pl[0x3ba] = 0x3b;
            *(short*)(pl + 0x86c) = 0;
        }
        ((CAircraft_702*)pl)->Func_6ff9d0();
        ((CAircraft_702*)pl)->Func_41cc90(1);
        SetModelIsDeletable(gPlaneModel_cb9184);
        SetModelTxdIsDeletable(gPlaneModel_cb9184);
    }
    gLastPlaneTime = gTimeMs;
    gPlaneState = 0;
}

// player vehicle kind (0x70b040) 3 or 5
static inline bool PlayerVehicleKind35_702() {
    if (!FindPlayerVehicle_560da0(-1, false))
        return false;
    if (FindPlayerVehicle_560da0(-1, false)->Func_70b040() == 3)
        return true;
    return FindPlayerVehicle_560da0(-1, false)->Func_70b040() == 5;
}

// every 32 frames: creates the chosen aircraft once its model is loaded, or chooses one: a police
// helicopter (497) / 520 for wanted levels, an ambient plane (476 512 511) in regions 0 / 4, 593 / 577
// in other regions (not when flying one, not in bad weather 0x13)
// 0x702200
void PlaneGeneration() {
    if ((gFrameCounter & 0x1f) != 0x1e || !g_94b3e8)
        return;
    int n = CountAircraft_7018c0();
    if (gPlaneState != 0) {
        if (gPlaneState != 1)
            return;
        if (gStreamingLoaded[gPlaneModel_cb9184][0] != 1) {
            RequestModel(gPlaneModel_cb9184, 8);
            return;
        }
        CreateAircraft_702();
        return;
    }
    if (gCurrArea != 0 || n >= 5 || Func_701910() || g_bd6f3e) {
        gLastPlaneTime = gTimeMs;
        return;
    }
    if (FindPlayerPed(-1)->GetWantedLevel() > 3 && FindPlayerVehicle_560da0(-1, false)) {
        int t = ((CVehicle*)FindPlayerVehicle_560da0(-1, false))->m_nVehicleSubType;
        if ((t == 4 || ((CVehicle*)FindPlayerVehicle_560da0(-1, false))->m_nVehicleSubType == 3) &&
            ((CVehicle*)FindPlayerVehicle_560da0(-1, false))->m_modelIndex != 0x241 &&
            ((CVehicle*)FindPlayerVehicle_560da0(-1, false))->m_modelIndex != 0x250 &&
            gTimeMs > gLastPlaneTime + 60000) {
            int k = 0;
            for (int i = gVehiclePool->size; i != 0;) {
                i--;
                char* v = gVehiclePool->GetAt(i);
                if (v && v[0x3ba] == 0x3b)
                    k++;
            }
            if (k < 1 || (k < 2 && FindPlayerPed(-1)->GetWantedLevel() > 4)) {
                gPlaneModel_cb9184 = 0x208;
                gPlaneState = 1;
            }
        }
    }
    if (n >= 1 || gPlaneState != 0)
        return;
    if ((gWeatherRegion == 0 || gWeatherRegion == 4) && gOldWeather != 0x13 && gNewWeather != 0x13) {
        if (!PlayerVehicleKind35_702() && gTimeMs > gLastPlaneTime + 120000) {
            switch (rand() & 7) {
                case 0:
                case 1:
                case 2:
                case 7:
                    gPlaneModel_cb9184 = 0x1dc;
                    gPlaneState = 1;
                    return;
                case 3:
                case 4:
                    gPlaneModel_cb9184 = 0x200;
                    gPlaneState = 1;
                    return;
                case 5:
                case 6:
                    gPlaneModel_cb9184 = 0x1ff;
            }
            gPlaneState = 1;
            return;
        }
        if (gPlaneState != 0)
            return;
    }
    if (g_c98fcc) {
        if (!Func_469de0() && gTimeMs > gLastPlaneTime + 350000) {
            gPlaneState = 1;
            gPlaneModel_cb9184 = 0x1f1;
            return;
        }
        if (gPlaneState != 0)
            return;
    }
    if (IsPlayerInSpecialArea()) {
        gPlaneState = 1;
        gPlaneModel_cb9184 = 0x1f1;
        return;
    }
    if (gPlaneState != 0 || gWeatherRegion == 0 || gWeatherRegion == 4 || g_c98fcc ||
        gOldWeather == 0x13 || gNewWeather == 0x13 || gTimeMs <= gLastPlaneTime + 200000 ||
        Func_701a30() || PlayerVehicleKind35_702())
        return;
    if ((rand() & 1) == 0)
        gPlaneModel_cb9184 = 0x241;
    else {
        gPlaneModel_cb9184 = 0x250;
        gPlaneState = 1;
        return;
    }
    gPlaneState = 1;
}
