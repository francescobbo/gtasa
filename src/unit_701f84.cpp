// units.txt row 0x701f84-0x702b60 (between CPlane and CQuadBike): ambient plane / helicopter generation.
// Placeholder names; globals and layouts by offset.
#include <stdlib.h>
#include <math.h>
#include "Vector.h"

extern unsigned gFrameCounter_702; // 0xc0fd40
extern unsigned gTimeMs_702;       // 0xc0fd74
extern char g_94b3e8_702;          // 0x94b3e8 (generation enabled)
extern int gPlaneState_cb9188;     // 0xcb9188 (1: a model is chosen, create when loaded)
extern int gPlaneModel_cb9184;     // 0xcb9184
extern unsigned gLastPlaneTime_cb918c; // 0xcb918c
extern int gCurrArea_702;          // 0xbffbe4
extern char g_bd6f3e_702;          // 0xbd6f3e
extern char g_c98fcc_702;          // 0xc98fcc
extern short gWeatherRegion_702;   // 0xd0d064
extern short gOldWeather_702;      // 0xd0d070
extern short gNewWeather_702;      // 0xd0d06c
extern unsigned char gStreamInfos_702[][0x14]; // 0x95c8b0 (+0 == 1: loaded)
struct CVehPool_702 { char* GetAt(int i); int pad[2]; int size; }; // 0x41dae0, size +0x8
extern CVehPool_702* gVehiclePool_702;  // 0xc018ac
struct CPedW_702 { int GetWantedLevel(); }; // 0x41cd20
struct CVehT_702 { int Func_70b040(); };    // 0x70b040
CPedW_702* FindPlayerPed_702(int n);        // 0x560ee0
CVehT_702* FindPlayerVehicle_702(int n, bool b); // 0x560da0
int CountAircraft_7018c0();                 // 0x7018c0
bool Func_701910();                         // 0x701910
bool Func_701a30();                         // 0x701a30
bool Func_469de0_702();                     // 0x469de0
bool Func_4449a0_702();                     // 0x4449a0
void RequestModel_702(int id, int flags);   // 0x408b00

// creation callees
void FindPlaneCreationCoors_702(CVector* pos, CVector* dir, float* angle, float* speed, bool military); // 0x701f90
void* VehicleNew_702(unsigned size);                // 0x71d270
struct CAircraftCtor_702 { char* CtorHeli(int model, int createdBy); char* CtorPlane(int model, int createdBy); }; // 0x6f8a10, 0x6fdb00
struct CAircraft_702 {
    void SetPosn(CVector* p);                       // 0x4259e0
    void Func_6f8990(float angle);                  // 0x6f8990
    void SetMoveSpeed(float x, float y, float z);   // 0x443d90
    void Func_41cc90(int a);                        // 0x41cc90
    void Func_6ff9d0();                             // 0x6ff9d0
};
void Func_4314d0_702(char* v);                      // 0x4314d0
void WorldAdd_702(char* e);                         // 0x57c410
float* FindPlayerCoors_702(float* out, int n);      // 0x560ce0
char* Func_57ff10_702(CVector a, CVector b);        // 0x57ff10
char* Func_580060_702(CVector a, CVector b);        // 0x580060
struct CEntityRef_702 { void RegisterReference(char** ref); }; // 0x568e60
char* GetPedGroup_6139f0_702(char* ped);            // 0x6139f0
struct CEvent_702 { void Ctor(char* veh, float r); void Dtor(); char d[0x1c]; }; // 0x4ba010, 0x4ba0b0
struct CGroupEvents_702 { void Func_612ef0(CEvent_702* e); };  // 0x612ef0
struct CEventGroup_702 { void Func_4b2b30(CEvent_702* e, int a); }; // 0x4b2b30
struct CPedQ_702 { bool Func_5fb9a0(); };            // 0x5fb9a0
void SetModelIsDeletable_702(int id);               // 0x40a060
void SetModelTxdIsDeletable_702(int id);            // 0x40a0c0
static CVector EntPos_702(char* e) { return *(*(char**)(e + 0x14) ? (CVector*)(*(char**)(e + 0x14) + 0x30) : (CVector*)(e + 4)); }

// the chosen aircraft created (heli 497: towards a ped or a vehicle's driver, with an event to them)
static void CreateAircraft_702() {
    CVector pos, dir;
    float angle, speed;
    if (gPlaneModel_cb9184 == 0x1f1) {
        FindPlaneCreationCoors_702(&pos, &dir, &angle, &speed, false);
        char* mem = (char*)VehicleNew_702(0xa18);
        char* h = mem ? ((CAircraftCtor_702*)mem)->CtorHeli(gPlaneModel_cb9184, 1) : 0;
        ((CAircraft_702*)h)->SetPosn(&pos);
        ((CAircraft_702*)h)->Func_6f8990(angle);
        Func_4314d0_702(h);
        *(float*)(h + 0x84c) = 0.22f;
        h[0x36] = (h[0x36] & 7) | 0x18;
        WorldAdd_702(h);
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
            float* q = FindPlayerCoors_702(pp, -1);
            CVector qv;
            qv.x = q[0];
            qv.y = q[1];
            qv.z = q[2];
            char* t = Func_57ff10_702(EntPos_702(h), qv);
            if (t) {
                *(char**)(h + 0x41c) = t;
                h[0x3ba] = 0x27;
                ((CEntityRef_702*)t)->RegisterReference((char**)(h + 0x41c));
                h[0x988] |= 2;
                h[0x3db] |= 0xa0;
            }
        } else if (r == 1) {
            float pp[3];
            float* q = FindPlayerCoors_702(pp, -1);
            CVector qv;
            qv.x = q[0];
            qv.y = q[1];
            qv.z = q[2];
            char* t = Func_580060_702(EntPos_702(h), qv);
            if (t) {
                h[0x3ba] = 0x27;
                *(char**)(h + 0x41c) = t;
                ((CEntityRef_702*)t)->RegisterReference((char**)(h + 0x41c));
                h[0x988] |= 2;
                h[0x3db] |= 0xa0;
                char* g = GetPedGroup_6139f0_702(t);
                if (g && g[0x2d0] != 1) {
                    CEvent_702 ev;
                    ev.Ctor(h, 200.0f);
                    *(short*)(ev.d + 0xe) = 0x5e1;
                    ((CGroupEvents_702*)(g + 0x30))->Func_612ef0(&ev);
                    ev.Dtor();
                } else if (!((CPedQ_702*)t)->Func_5fb9a0() && t[0x484] != 2 && *(int*)(t + 0x598) != 6) {
                    CEvent_702 ev;
                    ev.Ctor(h, 200.0f);
                    *(short*)(ev.d + 0xe) = 0x38f;
                    ((CEventGroup_702*)(*(char**)(t + 0x47c) + 0x68))->Func_4b2b30(&ev, 0);
                    ev.Dtor();
                }
            }
        }
    } else {
        bool mil = gPlaneModel_cb9184 == 0x241 || gPlaneModel_cb9184 == 0x250;
        FindPlaneCreationCoors_702(&pos, &dir, &angle, &speed, mil);
        char* mem = (char*)VehicleNew_702(0xa04);
        char* pl = mem ? ((CAircraftCtor_702*)mem)->CtorPlane(gPlaneModel_cb9184, 1) : 0;
        ((CAircraft_702*)pl)->SetPosn(&pos);
        *(float*)(pl + 0x9a4) = angle;
        ((CAircraft_702*)pl)->Func_6f8990(angle);
        Func_4314d0_702(pl);
        pl[0x36] = (pl[0x36] & 7) | 0x18;
        WorldAdd_702(pl);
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
        SetModelIsDeletable_702(gPlaneModel_cb9184);
        SetModelTxdIsDeletable_702(gPlaneModel_cb9184);
    }
    gLastPlaneTime_cb918c = gTimeMs_702;
    gPlaneState_cb9188 = 0;
}

// player vehicle kind (0x70b040) 3 or 5
static inline bool PlayerVehicleKind35_702() {
    if (!FindPlayerVehicle_702(-1, false))
        return false;
    if (FindPlayerVehicle_702(-1, false)->Func_70b040() == 3)
        return true;
    return FindPlayerVehicle_702(-1, false)->Func_70b040() == 5;
}

// every 32 frames: creates the chosen aircraft once its model is loaded, or chooses one: a police
// helicopter (497) / 520 for wanted levels, an ambient plane (476 512 511) in regions 0 / 4, 593 / 577
// in other regions (not when flying one, not in bad weather 0x13)
// 0x702200
void PlaneGeneration_702200() {
    if ((gFrameCounter_702 & 0x1f) != 0x1e || !g_94b3e8_702)
        return;
    int n = CountAircraft_7018c0();
    if (gPlaneState_cb9188 != 0) {
        if (gPlaneState_cb9188 != 1)
            return;
        if (gStreamInfos_702[gPlaneModel_cb9184][0] != 1) {
            RequestModel_702(gPlaneModel_cb9184, 8);
            return;
        }
        CreateAircraft_702();
        return;
    }
    if (gCurrArea_702 != 0 || n >= 5 || Func_701910() || g_bd6f3e_702) {
        gLastPlaneTime_cb918c = gTimeMs_702;
        return;
    }
    if (FindPlayerPed_702(-1)->GetWantedLevel() > 3 && FindPlayerVehicle_702(-1, false)) {
        int t = *(int*)((char*)FindPlayerVehicle_702(-1, false) + 0x594);
        if ((t == 4 || *(int*)((char*)FindPlayerVehicle_702(-1, false) + 0x594) == 3) &&
            *(short*)((char*)FindPlayerVehicle_702(-1, false) + 0x22) != 0x241 &&
            *(short*)((char*)FindPlayerVehicle_702(-1, false) + 0x22) != 0x250 &&
            gTimeMs_702 > gLastPlaneTime_cb918c + 60000) {
            int k = 0;
            for (int i = gVehiclePool_702->size; i != 0;) {
                i--;
                char* v = gVehiclePool_702->GetAt(i);
                if (v && v[0x3ba] == 0x3b)
                    k++;
            }
            if (k < 1 || (k < 2 && FindPlayerPed_702(-1)->GetWantedLevel() > 4)) {
                gPlaneModel_cb9184 = 0x208;
                gPlaneState_cb9188 = 1;
            }
        }
    }
    if (n >= 1 || gPlaneState_cb9188 != 0)
        return;
    if ((gWeatherRegion_702 == 0 || gWeatherRegion_702 == 4) && gOldWeather_702 != 0x13 && gNewWeather_702 != 0x13) {
        if (!PlayerVehicleKind35_702() && gTimeMs_702 > gLastPlaneTime_cb918c + 120000) {
            switch (rand() & 7) {
            case 0: case 1: case 2: case 7:
                gPlaneModel_cb9184 = 0x1dc;
                gPlaneState_cb9188 = 1;
                return;
            case 3: case 4:
                gPlaneModel_cb9184 = 0x200;
                gPlaneState_cb9188 = 1;
                return;
            case 5: case 6:
                gPlaneModel_cb9184 = 0x1ff;
            }
            gPlaneState_cb9188 = 1;
            return;
        }
        if (gPlaneState_cb9188 != 0)
            return;
    }
    if (g_c98fcc_702) {
        if (!Func_469de0_702() && gTimeMs_702 > gLastPlaneTime_cb918c + 350000) {
            gPlaneState_cb9188 = 1;
            gPlaneModel_cb9184 = 0x1f1;
            return;
        }
        if (gPlaneState_cb9188 != 0)
            return;
    }
    if (Func_4449a0_702()) {
        gPlaneState_cb9188 = 1;
        gPlaneModel_cb9184 = 0x1f1;
        return;
    }
    if (gPlaneState_cb9188 != 0 || gWeatherRegion_702 == 0 || gWeatherRegion_702 == 4 || g_c98fcc_702 ||
        gOldWeather_702 == 0x13 || gNewWeather_702 == 0x13 || gTimeMs_702 <= gLastPlaneTime_cb918c + 200000 ||
        Func_701a30() || PlayerVehicleKind35_702())
        return;
    if ((rand() & 1) == 0)
        gPlaneModel_cb9184 = 0x241;
    else {
        gPlaneModel_cb9184 = 0x250;
        gPlaneState_cb9188 = 1;
        return;
    }
    gPlaneState_cb9188 = 1;
}
