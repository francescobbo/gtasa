// Boundary: unproven: objmap low confidence (between CHeli and CMonsterTruck); the two script-less helicopters
// (police model 497 / news model 488) that follow the player, and the search lights they carry.
// Placeholder names; layouts by offset.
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
#include "StreamingInfo_407.h"
// Ownership inferred from monotone .bss order between surrounding globals.
unsigned int CHeli::TestForNewRandomHelisTimer; // 0xcb9048 name: Android CHeli::TestForNewRandomHelisTimer (data layout order)
HeliSearchLight CHeli::HeliSearchLights[4]; // 0xcb9050 name: Android CHeli::HeliSearchLights (data layout order)
CHeli* gHelis[2]; // 0xcb903c
unsigned int CHeli::NumberOfSearchLights; // 0xcb9044 name: Android CHeli::NumberOfSearchLights

unsigned gNextHeliTime_cb9038; // 0xcb9038
CVector* FindPlayerCoors(CVector* out, int player); // 0x560ce0
CHeli* GenerateHeli(CPlayerPed* ped, bool police);           // 0x6fad60 creates a helicopter
bool PlayerNoRain();                                   // 0x7608e0
void SearchLightCone(uintptr_t, CVector, CVector, float, float, unsigned char, unsigned char, CVector*, CVector*, CVector*, unsigned int, float, float, float, float); // 0x6fa220 (cdecl; the vectors by value)

static inline bool HeliGone_6fc(CHeli* h) {
    return (h->m_physicalFlags & 0x20000000) || (h->m_vehicleFlagBytes[3] & 0x40);
}

// spawns a helicopter every 15 s while fewer than the wanted level allows; drops wrecked ones and
// ones (state '*') more than 170 away; sends surplus ones away (state '*', speeds 100)
// 0x6fc2b0
void UpdateHelis() {
    int count = 0;
    bool police = false;
    CHeli::NumberOfSearchLights = 0;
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
    if (!CHeli::bPoliceHelisAllowed)
        allowed = 0;
    if (gOldWeather == 0x13 || gNewWeather == 0x13)
        allowed = 0;
    bool makePolice = police;
    if (gHelis[0] && gHelis[0]->m_modelIndex == 0x1e8)
        makePolice = false;
    if (gHelis[1] && gHelis[1]->m_modelIndex == 0x1e8)
        makePolice = false;
    char enabled;
    if (!CWanted::bUseNewsHeliInAdditionToPolice) {
        makePolice = false;
        enabled = gStreamingInfo[497].loadState;
    } else
        enabled = makePolice ? gStreamingInfo[488].loadState : gStreamingInfo[497].loadState;
    if (enabled == 1 && gTimeMs > gNextHeliTime_cb9038) {
        gNextHeliTime_cb9038 = gTimeMs + 15000;
        if (count < allowed) {
            CHeli* h = GenerateHeli(FindPlayerPed(-1), makePolice);
            // one RegisterReference call site for both free slots (the original shares it)
            int slot = gHelis[0] == 0 ? 0 : gHelis[1] == 0 ? 1 : -1;
            if (slot >= 0) {
                gHelis[slot] = h;
                h->RegisterReference(&gHelis[slot]);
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
            FindPlayerCoors(&pp, -1);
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

// calls 0x6fa220 for each of the CHeli::NumberOfSearchLights entries (per-entry fields +0x00..+0x40)
// 0x6fc590
void Func_6fc590() {
    unsigned char i = 0;
    if ((unsigned int)CHeli::NumberOfSearchLights > 0) {
        do {
            SearchLightCone(CHeli::HeliSearchLights[i].m_nCoronaIndex, CHeli::HeliSearchLights[i].m_vecOrigin, CHeli::HeliSearchLights[i].m_vecTarget,
                        CHeli::HeliSearchLights[i].m_fTargetRadius, CHeli::HeliSearchLights[i].m_fPower,
                        CHeli::HeliSearchLights[i].field_24, CHeli::HeliSearchLights[i].m_bDrawShadow,
                        &CHeli::HeliSearchLights[i].m_vecUseless[0], &CHeli::HeliSearchLights[i].m_vecUseless[1], &CHeli::HeliSearchLights[i].m_vecUseless[2],
                        0, 0.05f, 0.0f, 0.0f, 1.0f);
            i = i + 1;
        } while ((unsigned int)i < (unsigned int)CHeli::NumberOfSearchLights);
    }
}
