// Audio utility run 0x4e4240-0x4e46e0; original object boundary inferred.
#include "Common.h"
#include "AEAudioUtility.h"
#include "AEAudioGameState.h"
#include "AEAudioData.h"
#include "PlayerPed.h"
#include <math.h>
#include <stdlib.h>

LARGE_INTEGER gAudioPerformanceFrequency; // 0xbd8798
// 0x4e432c addresses 0x91d988 + (event - 1800) * 4. Android's gScriptBanksLookup
// confirms the first 30 entries. Steam accepts the entire 1800..1999 range.
static const int scriptBanks[200] = {
    352, 310, 296, 291, 242, 291, 222, 209, 291, 167,
    163, 160, 265, 304, 158, 291, 291, 292, 171, 198,
    226, 293, 319, 345, 351, 266, 183, 153, 298, 339,
    // sic: for unassigned events Steam reads the following static data. Keep those
    // values here so invalid IDs never index beyond the table on native builds.
    967038730, 1017370378, 1105082596, 970045207, 1001786218, 0, 34, 34, 70, 100,
    34, 34, 70, 100, 34, 34, 70, 100, 34, 34,
    70, 100, 34, 34, 70, 100, 34, 34, 70, 100,
    34, 34, 70, 100, 34, 34, 70, 100, 34, 34,
    70, 100, 31, 31, 0, 20, 31, 31, 0, 20,
    31, 31, 0, 20, 31, 31, 0, 20, 31, 31,
    0, 20, 31, 31, 0, 20, 31, 31, 0, 20,
    31, 31, 0, 20, 31, 31, 0, 20, 34, 34,
    70, 100, 31, 31, 0, 20, 31, 31, 0, 20,
    34, 34, 70, 100, 31, 31, 0, 20, 31, 31,
    0, 20, 31, 31, 0, 20, 31, 31, 0, 20,
    34, 34, 70, 100, 34, 34, 70, 100, 31, 31,
    0, 20, 31, 31, 0, 20, 31, 31, 0, 20,
    31, 31, 0, 20, 31, 31, 0, 20, 31, 31,
    0, 20, 34, 34, 70, 100, 34, 34, 70, 100,
    34, 34, 70, 100, 34, 34, 70, 100, -1, -1,
    0, 20, -1, -1, 0, 20, 31, 31, 0, 20,
};

#define RAND_SCALE (1.0f / 32768.0f)

// 0x4e4240
int RandomTrackIndex(int lo, int hi) {
    float r = ((rand() & 0xffff) * RAND_SCALE);
    return (int)(r * (hi - lo + 1)) + lo;
}

// 0x4e4280
float RandomFloatInRange(float lo, float hi) {
    float r = (float)((double)rand() / 32767.0);
    return (hi - lo) * r + lo;
}

// 0x4e42c0
bool RandomBool(float p) {
    if (p >= 1.0) return true;
    int n = rand();
    float r = (float)((double)n / 32767.0);
    float lo = 0.0f, hi = 1.0f;
    r = (hi - lo) * r + lo;
    return r < p ? true : false;
}

// a mission audio id: below 1800 none; 1800..1999 the bank by table (no single sound); 0xffff bank 0x123
// (sound 0 or 2 by the slot); else bank 0x93 + (id - 2000) / 200, sound (id - 2000) % 200
// 0x4e4310
bool GetBankAndSoundFromScriptSlotAudioEvent(int* id, int* bank, int* sfx, int slot) {
    if (*id < 1800)
        return false;
    if (*id < 2000) {
        *bank = scriptBanks[*id - 1800];
        *sfx = -1;
        return true;
    }
    if (*id == 0xffff) {
        *bank = 0x123;
        if ((unsigned)slot <= 3)
            *sfx = slot % 2 * 2;
        else
            *sfx = 0;
        return true;
    }
    float f = (float)((*id - 2000) / 200.0);
    *bank = (int)floor(f) + 147;
    *sfx = (*id - 2000) % 200;
    return true;
}

// piecewise linear lookup of x in n (x, y) pairs
// 0x4e43e0
float GetPiecewiseLinear(float x, short n, float* t) {
    if (x > t[n * 2 - 2])
        return t[n * 2 - 1];
    if (x <= t[0])
        return t[1];
    short k = 0;
    while (k < n && !(x <= t[k * 2]))
        k++;
    float* p = t + k * 2;
    float r = (x - t[k * 2 - 2]) / (p[0] - p[-2]);
    float v = (p[1] - p[-1]) * r + p[-1];
    return v;
}

// the player's vehicle, else the vehicle the player ped stands on
// 0x4e4470
void* FindVehicleOfPlayer() {
    CVehicle* v = FindPlayerVehicle(gPlayerIndex, true);
    CPlayerPed* p = FindPlayerPed(-1);
    CEntity* s;
    if (v || !p || !(s = p->m_attachedTo) || (s->m_typeStatus & 7) != 2)
        return (void*)v;
    return s;
}

// 0x4e44b0
float AudioLog10(float x) {
    if (x >= 0.00001f)
        return log10f(x);
    return -5.0f;
}

// 0x4e44e0
unsigned __int64 CAEAudioUtility::GetCurrentTimeInMS() {
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    return (unsigned __int64)((double)now.QuadPart / (double)gAudioPerformanceFrequency.QuadPart * 1000.0 - (double)gAudioStartTimeMs);
}

// bytes to ms for a rate and a channel count
// 0x4e4540
int ConvertFromBytesToMS(int bytes, int rate, unsigned short channels) {
    float b = (float)(unsigned)bytes;
    float n = (float)(unsigned)(channels * rate);
    return (int)floor(b / (n * 0.002f));
}

// ms to bytes (block aligned) for a rate and a channel count
// 0x4e45a0
int ConvertFromMSToBytes(int ms, int rate, unsigned short channels) {
    float n = (float)(unsigned)(channels * rate);
    float m = (float)(unsigned)ms;
    float p = (float)(n * (double)0.002f * m);
    int v = (int)floor(p);
    return v + v % (channels * 2);
}

// 0x4e4610
int ConvertFromBytesToMSCopy(int bytes, int rate, unsigned short channels) {
    float b = (float)(unsigned)bytes;
    float n = (float)(unsigned)(channels * rate);
    return (int)floor(b / (n * 0.002f));
}

// an unreferenced second copy of 0x4e45a0
// 0x4e4670
int ConvertFromMSToBytesCopy(int ms, int rate, unsigned short channels) {
    float n = (float)(unsigned)(channels * rate);
    float m = (float)(unsigned)ms;
    float p = (float)(n * (double)0.002f * m);
    int v = (int)floor(p);
    return v + v % (channels * 2);
}
