// units.txt row 0x6fc28b-0x6fc670 (between CHeli and CMonsterTruck): the two script-less helicopters
// (police model 497 / news model 488) that follow the player. Placeholder names; layouts by offset.
#include "Common.h"
#include "Vector.h"
#include "Wanted.h"
#include "Entity.h"
#include <math.h>
#include "Timer.h"
#include "Zone.h"
#include "DataGlobalsC.h"
#include "Heli.h"
#include "World.h"

extern unsigned gNextHeliTime_cb9038;                  // 0xcb9038
extern char g_94b360;                                  // 0x94b360
extern char g_c0fee4;                                  // 0xc0fee4
extern char g_95ef84_6fc;                              // 0x95ef84
extern char g_95eed0_6fc;                              // 0x95eed0
float* FindPlayerCoors_560ce0(float* out, int player); // 0x560ce0
char* Func_6fad60(char* ped, bool police);             // 0x6fad60 creates a helicopter
bool PlayerNoRain();                                   // 0x7608e0
static inline bool HeliGone_6fc(CHeli* h) {
    return (h->m_physicalFlags & 0x20000000) || (h->m_vehicleFlagBytes[3] & 0x40);
}

// spawns a helicopter every 15 s while fewer than the wanted level allows; drops wrecked ones and
// ones (state '*') more than 170 away; sends surplus ones away (state '*', speeds 100)
// 0x6fc2b0
void UpdateHelis() {
    int count = 0;
    bool police = false;
    g_cb9044 = 0;
    int allowed = FindPlayerWanted(-1)->NumOfHelisRequired();
    if (gHelis[0]) {
        count = 1;
        if (gHelis[0]->m_modelIndex == 0x1f1 && !HeliGone_6fc(gHelis[0]))
            police = true;
    }
    if (gHelis[1]) {
        count++;
        if (gHelis[1]->m_modelIndex == 0x1f1 && !HeliGone_6fc(gHelis[1]))
            police = true;
    }
    if (PlayerNoRain() || gCurrArea != 0)
        allowed = 0;
    if (!g_94b360)
        allowed = 0;
    if (g_d0d070 == 0x13 || g_d0d06c == 0x13)
        allowed = 0;
    bool makePolice = police;
    if (gHelis[0] && gHelis[0]->m_modelIndex == 0x1e8)
        makePolice = false;
    if (gHelis[1] && gHelis[1]->m_modelIndex == 0x1e8)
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
            CHeli* h = (CHeli*)Func_6fad60((char*)FindPlayerPed(-1), makePolice);
            if (gHelis[0] == 0) {
                gHelis[0] = h;
                h->RegisterReference(&gHelis[0]);
            } else if (gHelis[1] == 0) {
                gHelis[1] = h;
                h->RegisterReference(&gHelis[1]);
            }
        }
    }
    for (int i = 0; i < 2; i++) {
        CHeli* h = gHelis[i];
        if (h == 0)
            continue;
        if (HeliGone_6fc(h)) {
            h->m_autoPilot.m_nCarMission = '*';
            gHelis[i] = 0;
        } else if (h->m_autoPilot.m_nCarMission == '*') {
            CVector* p = h->m_matrix ? &h->m_matrix->pos : h->m_placement.GetPos();
            CVector pp;
            FindPlayerCoors_560ce0(&pp.x, -1);
            float dx = pp.x - p->x;
            float dy = pp.y - p->y;
            float dz = pp.z - p->z;
            float d = fabsf(sqrtf(dx * dx + dy * dy + dz * dz));
            if (d > 170.0f) {
                WorldRemove(gHelis[i]);
                if (gHelis[i])
                    delete gHelis[i];
                gHelis[i] = 0;
            }
        }
    }
    if (gHelis[0] && gHelis[0]->m_autoPilot.m_nCarMission != '*') {
        if (allowed > 0)
            allowed--;
        else {
            gHelis[0]->m_autoPilot.m_nCarMission = '*';
            gHelis[0]->m_fMinAltitude = 100.0f;
            gHelis[0]->m_fMaxAltitude = 100.0f;
        }
    }
    if (gHelis[1] && gHelis[1]->m_autoPilot.m_nCarMission != '*' && allowed <= 0) {
        gHelis[1]->m_autoPilot.m_nCarMission = '*';
        gHelis[1]->m_fMinAltitude = 100.0f;
        gHelis[1]->m_fMaxAltitude = 100.0f;
    }
}

extern float g_8a3244_6fc;                                                                                                                                   // 0x8a3244
void Func_6fa220(unsigned int, CVector, CVector, float, float, unsigned char, unsigned char, CVector*, CVector*, CVector*, unsigned int, float, float, float, float); // 0x6fa220 (cdecl; the vectors by value)

// calls 0x6fa220 for each of the g_cb9044 entries (per-entry fields +0x00..+0x40)
// 0x6fc590
void Func_6fc590() {
    unsigned char i = 0;
    if ((unsigned int)g_cb9044 > 0) {
        do {
            Func_6fa220(gHeliSearchLights[i].m_nCoronaIndex, gHeliSearchLights[i].m_vecOrigin, gHeliSearchLights[i].m_vecTarget,
                        gHeliSearchLights[i].m_fTargetRadius, gHeliSearchLights[i].m_fPower,
                        gHeliSearchLights[i].field_24, gHeliSearchLights[i].m_bDrawShadow,
                        &gHeliSearchLights[i].m_vecUseless[0], &gHeliSearchLights[i].m_vecUseless[1], &gHeliSearchLights[i].m_vecUseless[2],
                        0, g_8a3244_6fc, 0.0f, 0.0f, 1.0f);
            i = i + 1;
        } while ((unsigned int)i < (unsigned int)g_cb9044);
    }
}
