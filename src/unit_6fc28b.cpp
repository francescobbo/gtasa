// units.txt row 0x6fc28b-0x6fc670 (between CHeli and CMonsterTruck): the two script-less helicopters
// (police model 497 / news model 488) that follow the player. Placeholder names; layouts by offset.
#include "Vector.h"
#include <math.h>

extern char* gHelis_cb903c[2];       // 0xcb903c, 0xcb9040
extern int g_cb9044_6fc;             // 0xcb9044
extern unsigned gNextHeliTime_cb9038; // 0xcb9038
extern unsigned gTimeMs_6fc;         // 0xc0fd74
extern int gCurrArea_6fc;            // 0xbffbe4
extern char g_94b360_6fc;            // 0x94b360
extern char g_c0fee4_6fc;            // 0xc0fee4
extern char g_95ef84_6fc;            // 0x95ef84
extern char g_95eed0_6fc;            // 0x95eed0
extern short gOldWeather_6fc;        // 0xd0d070
extern short gNewWeather_6fc;        // 0xd0d06c
struct CWanted_6fc { int Func_57b100(); }; // 0x57b100 (helicopters the wanted level allows)
CWanted_6fc* FindPlayerWanted_6fc(int player); // 0x560f00
char* FindPlayerPed_6fc(int player);           // 0x560ee0
float* FindPlayerCoors_6fc(float* out, int player); // 0x560ce0
char* Func_6fad60(char* ped, bool police);     // 0x6fad60 creates a helicopter
struct CEntityRef_6fc { void RegisterReference(char** ref); }; // 0x568e60
void WorldRemove_6fc(char* e);                 // 0x57c480
bool Func_7608e0();                            // 0x7608e0
struct CDeletable_6fc { virtual void Delete(int flags); };

static inline bool HeliGone_6fc(char* h) {
    return (*(unsigned*)(h + 0x40) & 0x20000000) || (h[0x42b] & 0x40);
}

// spawns a helicopter every 15 s while fewer than the wanted level allows; drops wrecked ones and
// ones (state '*') more than 170 away; sends surplus ones away (state '*', speeds 100)
// 0x6fc2b0
void UpdateHelis_6fc2b0() {
    int count = 0;
    bool police = false;
    g_cb9044_6fc = 0;
    int allowed = FindPlayerWanted_6fc(-1)->Func_57b100();
    if (gHelis_cb903c[0]) {
        count = 1;
        if (*(short*)(gHelis_cb903c[0] + 0x22) == 0x1f1 && !HeliGone_6fc(gHelis_cb903c[0]))
            police = true;
    }
    if (gHelis_cb903c[1]) {
        count++;
        if (*(short*)(gHelis_cb903c[1] + 0x22) == 0x1f1 && !HeliGone_6fc(gHelis_cb903c[1]))
            police = true;
    }
    if (Func_7608e0() || gCurrArea_6fc != 0)
        allowed = 0;
    if (!g_94b360_6fc)
        allowed = 0;
    if (gOldWeather_6fc == 0x13 || gNewWeather_6fc == 0x13)
        allowed = 0;
    bool makePolice = police;
    if (gHelis_cb903c[0] && *(short*)(gHelis_cb903c[0] + 0x22) == 0x1e8)
        makePolice = false;
    if (gHelis_cb903c[1] && *(short*)(gHelis_cb903c[1] + 0x22) == 0x1e8)
        makePolice = false;
    char enabled;
    if (!g_c0fee4_6fc) {
        makePolice = false;
        enabled = g_95ef84_6fc;
    } else
        enabled = makePolice ? g_95eed0_6fc : g_95ef84_6fc;
    if (enabled == 1 && gTimeMs_6fc > gNextHeliTime_cb9038) {
        gNextHeliTime_cb9038 = gTimeMs_6fc + 15000;
        if (count < allowed) {
            char* h = Func_6fad60(FindPlayerPed_6fc(-1), makePolice);
            if (gHelis_cb903c[0] == 0) {
                gHelis_cb903c[0] = h;
                ((CEntityRef_6fc*)h)->RegisterReference(&gHelis_cb903c[0]);
            } else if (gHelis_cb903c[1] == 0) {
                gHelis_cb903c[1] = h;
                ((CEntityRef_6fc*)h)->RegisterReference(&gHelis_cb903c[1]);
            }
        }
    }
    for (int i = 0; i < 2; i++) {
        char* h = gHelis_cb903c[i];
        if (h == 0)
            continue;
        if (HeliGone_6fc(h)) {
            h[0x3ba] = '*';
            gHelis_cb903c[i] = 0;
        } else if (h[0x3ba] == '*') {
            CVector* p = *(char**)(h + 0x14) ? (CVector*)(*(char**)(h + 0x14) + 0x30) : (CVector*)(h + 4);
            CVector pp;
            FindPlayerCoors_6fc(&pp.x, -1);
            float dx = pp.x - p->x;
            float dy = pp.y - p->y;
            float dz = pp.z - p->z;
            float d = fabsf(sqrtf(dx * dx + dy * dy + dz * dz));
            if (d > 170.0f) {
                WorldRemove_6fc(gHelis_cb903c[i]);
                if (gHelis_cb903c[i])
                    ((CDeletable_6fc*)gHelis_cb903c[i])->Delete(1);
                gHelis_cb903c[i] = 0;
            }
        }
    }
    if (gHelis_cb903c[0] && gHelis_cb903c[0][0x3ba] != '*') {
        if (allowed > 0)
            allowed--;
        else {
            gHelis_cb903c[0][0x3ba] = '*';
            *(float*)(gHelis_cb903c[0] + 0x9b0) = 100.0f;
            *(float*)(gHelis_cb903c[0] + 0x9a8) = 100.0f;
        }
    }
    if (gHelis_cb903c[1] && gHelis_cb903c[1][0x3ba] != '*' && allowed <= 0) {
        gHelis_cb903c[1][0x3ba] = '*';
        *(float*)(gHelis_cb903c[1] + 0x9b0) = 100.0f;
        *(float*)(gHelis_cb903c[1] + 0x9a8) = 100.0f;
    }
}
