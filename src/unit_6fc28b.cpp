// units.txt row 0x6fc28b-0x6fc670 (between CHeli and CMonsterTruck): the two script-less helicopters
// (police model 497 / news model 488) that follow the player. Placeholder names; layouts by offset.
#include "Vector.h"
#include "Wanted.h"
#include "Entity.h"
#include <math.h>

extern char* gHelis[2];                                // 0xcb903c, 0xcb9040
extern int g_cb9044;                                   // 0xcb9044
extern unsigned gNextHeliTime_cb9038;                  // 0xcb9038
extern unsigned gTimeMs;                               // 0xc0fd74
extern int gCurrArea;                                  // 0xbffbe4
extern char g_94b360;                                  // 0x94b360
extern char g_c0fee4;                                  // 0xc0fee4
extern char g_95ef84_6fc;                              // 0x95ef84
extern char g_95eed0_6fc;                              // 0x95eed0
extern short gOldWeather;                              // 0xd0d070
extern short gNewWeather;                              // 0xd0d06c
CWanted* FindPlayerWanted(int player);                 // 0x560f00
char* FindPlayerPed(int player);                       // 0x560ee0
float* FindPlayerCoors_560ce0(float* out, int player); // 0x560ce0
char* Func_6fad60(char* ped, bool police);             // 0x6fad60 creates a helicopter
void WorldRemove(char* e);                             // 0x57c480
bool PlayerNoRain();                                   // 0x7608e0
struct CDeletable_6fc {
    virtual void Delete(int flags);
};

static inline bool HeliGone_6fc(char* h) {
    return (*(unsigned*)(h + 0x40) & 0x20000000) || (h[0x42b] & 0x40);
}

// spawns a helicopter every 15 s while fewer than the wanted level allows; drops wrecked ones and
// ones (state '*') more than 170 away; sends surplus ones away (state '*', speeds 100)
// 0x6fc2b0
void UpdateHelis_6fc2b0() {
    int count = 0;
    bool police = false;
    g_cb9044 = 0;
    int allowed = FindPlayerWanted(-1)->Func_57b100();
    if (gHelis[0]) {
        count = 1;
        if (*(short*)(gHelis[0] + 0x22) == 0x1f1 && !HeliGone_6fc(gHelis[0]))
            police = true;
    }
    if (gHelis[1]) {
        count++;
        if (*(short*)(gHelis[1] + 0x22) == 0x1f1 && !HeliGone_6fc(gHelis[1]))
            police = true;
    }
    if (PlayerNoRain() || gCurrArea != 0)
        allowed = 0;
    if (!g_94b360)
        allowed = 0;
    if (gOldWeather == 0x13 || gNewWeather == 0x13)
        allowed = 0;
    bool makePolice = police;
    if (gHelis[0] && *(short*)(gHelis[0] + 0x22) == 0x1e8)
        makePolice = false;
    if (gHelis[1] && *(short*)(gHelis[1] + 0x22) == 0x1e8)
        makePolice = false;
    char enabled;
    if (!g_c0fee4) {
        makePolice = false;
        enabled = g_95ef84_6fc;
    } else
        enabled = makePolice ? g_95eed0_6fc : g_95ef84_6fc;
    if (enabled == 1 && gTimeMs > gNextHeliTime_cb9038) {
        gNextHeliTime_cb9038 = gTimeMs + 15000;
        if (count < allowed) {
            char* h = Func_6fad60(FindPlayerPed(-1), makePolice);
            if (gHelis[0] == 0) {
                gHelis[0] = h;
                ((CEntity*)h)->RegisterReference((CEntity**)(&gHelis[0]));
            } else if (gHelis[1] == 0) {
                gHelis[1] = h;
                ((CEntity*)h)->RegisterReference((CEntity**)(&gHelis[1]));
            }
        }
    }
    for (int i = 0; i < 2; i++) {
        char* h = gHelis[i];
        if (h == 0)
            continue;
        if (HeliGone_6fc(h)) {
            h[0x3ba] = '*';
            gHelis[i] = 0;
        } else if (h[0x3ba] == '*') {
            CVector* p = *(char**)(h + 0x14) ? (CVector*)(*(char**)(h + 0x14) + 0x30) : (CVector*)(h + 4);
            CVector pp;
            FindPlayerCoors_560ce0(&pp.x, -1);
            float dx = pp.x - p->x;
            float dy = pp.y - p->y;
            float dz = pp.z - p->z;
            float d = fabsf(sqrtf(dx * dx + dy * dy + dz * dz));
            if (d > 170.0f) {
                WorldRemove(gHelis[i]);
                if (gHelis[i])
                    ((CDeletable_6fc*)gHelis[i])->Delete(1);
                gHelis[i] = 0;
            }
        }
    }
    if (gHelis[0] && gHelis[0][0x3ba] != '*') {
        if (allowed > 0)
            allowed--;
        else {
            gHelis[0][0x3ba] = '*';
            *(float*)(gHelis[0] + 0x9b0) = 100.0f;
            *(float*)(gHelis[0] + 0x9a8) = 100.0f;
        }
    }
    if (gHelis[1] && gHelis[1][0x3ba] != '*' && allowed <= 0) {
        gHelis[1][0x3ba] = '*';
        *(float*)(gHelis[1] + 0x9b0) = 100.0f;
        *(float*)(gHelis[1] + 0x9a8) = 100.0f;
    }
}

extern char g_cb9050_6fc[];                                                                                                                                  // 0xcb9050: 0x4c-byte entries, field offsets below
extern float g_8a3244_6fc;                                                                                                                                   // 0x8a3244
void Func_6fa220(unsigned int, CVector, CVector, float, float, unsigned char, unsigned char, char*, char*, char*, unsigned int, float, float, float, float); // 0x6fa220

// calls 0x6fa220 for each of the g_cb9044 entries (per-entry fields +0x00..+0x40)
// 0x6fc590
void Func_6fc590() {
    unsigned char i = 0;
    if ((unsigned int)g_cb9044 > 0) {
        do {
            unsigned int o = i * 0x4c;
            Func_6fa220(*(unsigned int*)(g_cb9050_6fc + o + 0x20),
                        *(CVector*)(g_cb9050_6fc + o + 0x00), *(CVector*)(g_cb9050_6fc + o + 0x0c),
                        *(float*)(g_cb9050_6fc + o + 0x18), *(float*)(g_cb9050_6fc + o + 0x1c),
                        *(unsigned char*)(g_cb9050_6fc + o + 0x24), *(unsigned char*)(g_cb9050_6fc + o + 0x25),
                        g_cb9050_6fc + o + 0x28, g_cb9050_6fc + o + 0x34, g_cb9050_6fc + o + 0x40,
                        0, g_8a3244_6fc, 0.0f, 0.0f, 1.0f);
            i = i + 1;
        } while ((unsigned int)i < (unsigned int)g_cb9044);
    }
}
