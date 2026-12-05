// units.txt row 0x6fc28b-0x6fc670 (between CHeli and CMonsterTruck): the two script-less helicopters
// (police model 497 / news model 488) that follow the player. Placeholder names; layouts by offset.
#include "Vector.h"
#include "Wanted.h"
#include "Entity.h"
#include <math.h>
#include "Timer.h"
#include "Zone.h"
#include "DataGlobalsC.h"

extern unsigned gNextHeliTime_cb9038;                  // 0xcb9038
extern char g_94b360;                                  // 0x94b360
extern char g_c0fee4;                                  // 0xc0fee4
extern char g_95ef84_6fc;                              // 0x95ef84
extern char g_95eed0_6fc;                              // 0x95eed0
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
    if (((char**)&gHelis)[0]) {
        count = 1;
        if (*(short*)(((char**)&gHelis)[0] + 0x22) == 0x1f1 && !HeliGone_6fc(((char**)&gHelis)[0]))
            police = true;
    }
    if (((char**)&gHelis)[1]) {
        count++;
        if (*(short*)(((char**)&gHelis)[1] + 0x22) == 0x1f1 && !HeliGone_6fc(((char**)&gHelis)[1]))
            police = true;
    }
    if (PlayerNoRain() || gCurrArea != 0)
        allowed = 0;
    if (!g_94b360)
        allowed = 0;
    if (g_d0d070 == 0x13 || g_d0d06c == 0x13)
        allowed = 0;
    bool makePolice = police;
    if (((char**)&gHelis)[0] && *(short*)(((char**)&gHelis)[0] + 0x22) == 0x1e8)
        makePolice = false;
    if (((char**)&gHelis)[1] && *(short*)(((char**)&gHelis)[1] + 0x22) == 0x1e8)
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
            if (((char**)&gHelis)[0] == 0) {
                ((char**)&gHelis)[0] = h;
                ((CEntity*)h)->RegisterReference((CEntity**)(&((char**)&gHelis)[0]));
            } else if (((char**)&gHelis)[1] == 0) {
                ((char**)&gHelis)[1] = h;
                ((CEntity*)h)->RegisterReference((CEntity**)(&((char**)&gHelis)[1]));
            }
        }
    }
    for (int i = 0; i < 2; i++) {
        char* h = ((char**)&gHelis)[i];
        if (h == 0)
            continue;
        if (HeliGone_6fc(h)) {
            h[0x3ba] = '*';
            ((char**)&gHelis)[i] = 0;
        } else if (h[0x3ba] == '*') {
            CVector* p = *(char**)(h + 0x14) ? (CVector*)(*(char**)(h + 0x14) + 0x30) : (CVector*)(h + 4);
            CVector pp;
            FindPlayerCoors_560ce0(&pp.x, -1);
            float dx = pp.x - p->x;
            float dy = pp.y - p->y;
            float dz = pp.z - p->z;
            float d = fabsf(sqrtf(dx * dx + dy * dy + dz * dz));
            if (d > 170.0f) {
                WorldRemove(((char**)&gHelis)[i]);
                if (((char**)&gHelis)[i])
                    ((CDeletable_6fc*)((char**)&gHelis)[i])->Delete(1);
                ((char**)&gHelis)[i] = 0;
            }
        }
    }
    if (((char**)&gHelis)[0] && ((char**)&gHelis)[0][0x3ba] != '*') {
        if (allowed > 0)
            allowed--;
        else {
            ((char**)&gHelis)[0][0x3ba] = '*';
            *(float*)(((char**)&gHelis)[0] + 0x9b0) = 100.0f;
            *(float*)(((char**)&gHelis)[0] + 0x9a8) = 100.0f;
        }
    }
    if (((char**)&gHelis)[1] && ((char**)&gHelis)[1][0x3ba] != '*' && allowed <= 0) {
        ((char**)&gHelis)[1][0x3ba] = '*';
        *(float*)(((char**)&gHelis)[1] + 0x9b0) = 100.0f;
        *(float*)(((char**)&gHelis)[1] + 0x9a8) = 100.0f;
    }
}

extern float g_8a3244_6fc;                                                                                                                                   // 0x8a3244
void Func_6fa220(unsigned int, CVector, CVector, float, float, unsigned char, unsigned char, char*, char*, char*, unsigned int, float, float, float, float); // 0x6fa220

// calls 0x6fa220 for each of the g_cb9044 entries (per-entry fields +0x00..+0x40)
// 0x6fc590
void Func_6fc590() {
    unsigned char i = 0;
    if ((unsigned int)g_cb9044 > 0) {
        do {
            unsigned int o = i * 0x4c;
            Func_6fa220(*(unsigned int*)(((char*)&g_cb9050) + o + 0x20),
                        *(CVector*)(((char*)&g_cb9050) + o + 0x00), *(CVector*)(((char*)&g_cb9050) + o + 0x0c),
                        *(float*)(((char*)&g_cb9050) + o + 0x18), *(float*)(((char*)&g_cb9050) + o + 0x1c),
                        *(unsigned char*)(((char*)&g_cb9050) + o + 0x24), *(unsigned char*)(((char*)&g_cb9050) + o + 0x25),
                        ((char*)&g_cb9050) + o + 0x28, ((char*)&g_cb9050) + o + 0x34, ((char*)&g_cb9050) + o + 0x40,
                        0, g_8a3244_6fc, 0.0f, 0.0f, 1.0f);
            i = i + 1;
        } while ((unsigned int)i < (unsigned int)g_cb9044);
    }
}
