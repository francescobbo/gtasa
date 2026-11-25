// units.txt row 0x701f84-0x702b60 (between CPlane and CQuadBike): ambient plane / helicopter generation.
// Placeholder names; globals and layouts by offset.
#include <stdlib.h>

extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what); // runtime.c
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
        gta_missing_at(0x702288, "ambient plane / police helicopter creation");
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
