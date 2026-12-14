#include "TheZones.h"
#include "Placeable.h"
#include "RdataConsts.h"
#include <math.h>
#include <string.h>
#include <stdio.h>
#include "DataGlobals.h"

// Unit 0x464ef0-0x465600 (split from unit_44ac20.cpp; start: high objmap boundary).
// Ownership inferred from monotone .bss order between surrounding globals.
// names in this file: Android CRestart (bFadeInAfterNextArrest, NumberOfHospitalRestarts, OverrideHeading, ...);
// gRespawnBasePointOverridden = bOverrideRespawnBasePointForMission
char gFadeInAfterNextArrest; // 0xababf9
char gFadeInAfterNextDeath; // 0xababfa
float gExtraPoliceStationRestartHeading; // 0xababfc
float gExtraPoliceStationRestartRadius; // 0xabac00
float gExtraHospitalRestartHeading; // 0xabac04
float gFloat; // 0xabac08
int gListBValue[10]; // 0xabac18
int gListAValue[10]; // 0xabac68
char gOverrideRestart; // 0xababfb
char gRespawnBasePointOverridden; // 0xababf8
CVector g_abadcc; // 0xabadcc (a position: x 0xabadcc, y 0xabadd0, z 0xabadd4; the original copies it as dwords)

float gOverrideRestartHeading; // 0xabac0c
extern float gFloat;              // 0xabac08
extern float gExtraPoliceStationRestartRadius;       // 0xabac00
extern char gOverrideRestart;             // 0xababfb
CVector gOverrideRestartPosition; // 0xabada8 (a position: x 0xabada8, y 0xabadac, z 0xabadb0; the original copies it as dwords)
extern char gFadeInAfterNextDeath;             // 0xababfa
extern char gFadeInAfterNextArrest;             // 0xababf9
extern char gRespawnBasePointOverridden;             // 0xababf8

unsigned short gNumHospitalRestarts; // 0xabac14 (both counted and cleared as words: 0x464fdc, 0x464fe2)
unsigned short gNumPoliceRestarts; // 0xabac10 (both counted and cleared as words: 0x464fdc, 0x464fe2)
CVector gListAPos[10]; // 0xabacb8
float gListARadius[10]; // 0xabac90 (declcheck-ok: InitRestart zeroes the floats as ints)
extern int gListAValue[10];                          // 0xabac68
CVector gListBPos[10]; // 0xabad30
float gListBRadius[10]; // 0xabac40 (declcheck-ok: InitRestart zeroes the floats as ints)
extern int gListBValue[10];                          // 0xabac18

// name: Android CRestart::Initialise
// 0x464ef0
void InitRestart() {
    for (int i = 0; i < 10; i++)
        gListARadius[i] = 0;
    for (int i = 0; i < 10; i++) {
        gListAPos[i].x = 0.0f;
        gListAPos[i].y = 0.0f;
        gListAPos[i].z = 0.0f;
    }
    for (int i = 0; i < 10; i++)
        gListBRadius[i] = 0;
    for (int i = 0; i < 10; i++) {
        gListBPos[i].x = 0.0f;
        gListBPos[i].y = 0.0f;
        gListBPos[i].z = 0.0f;
    }
    gOverrideRestartHeading = 0;
    gNumHospitalRestarts = 0;
    gNumPoliceRestarts = 0;
    gFloat = 0;
    gExtraPoliceStationRestartRadius = 0;
    gOverrideRestart = 0;
    gOverrideRestartPosition.x = 0;
    gOverrideRestartPosition.y = 0;
    gOverrideRestartPosition.z = 0;
    gFadeInAfterNextDeath = 1;
    gFadeInAfterNextArrest = 1;
    gRespawnBasePointOverridden = 0;
}

// appends a position, a float and a value to list A (count 0xabac14)
// 0x465030
void AddToListA(const CVector* pos, float r, int v) {
    gListAPos[gNumHospitalRestarts] = *pos;
    gListARadius[gNumHospitalRestarts] = r;
    gListAValue[gNumHospitalRestarts] = v;
    ++gNumHospitalRestarts;
}

// the same for list B (count 0xabac10)
// 0x465080
void AddToListB(const CVector* pos, float r, int v) {
    gListBPos[gNumPoliceRestarts] = *pos;
    gListBRadius[gNumPoliceRestarts] = r;
    gListBValue[gNumPoliceRestarts] = v;
    ++gNumPoliceRestarts;
}

// 0x4650d0
void SetInfluencePosition(const CVector* pos, float radius) {
    gOverrideRestartPosition = *pos;
    gOverrideRestartHeading = radius;
    gOverrideRestart = 1;
}

// 0x465110
void Func_465110() { gOverrideRestart = 0; }

// 0x465120
void Func_465120(CVector v) {
    gRespawnBasePointOverridden = 1;
    g_abadcc = v;
}

// 0x465150
void Func_465150() { gRespawnBasePointOverridden = 0; }

CVector gPos; // 0xabadb4
extern float gExtraHospitalRestartHeading;               // 0xabac04
float Func_56f540(unsigned short stat); // 0x56f540

// 0x465160
void Func_465160(CVector pos, CVector* outPos, float* outHeading) {
    short bestIdx = -1;
    if (gOverrideRestart != 0) {
        *outPos = gOverrideRestartPosition;
        *outHeading = gOverrideRestartHeading;
        gOverrideRestart = 0;
        return;
    }
    if (gRespawnBasePointOverridden != 0) {
        pos = g_abadcc;
        gRespawnBasePointOverridden = 0;
    }
    float extraRadius = gFloat;
    if (extraRadius > 0.0f) {
        float dx = pos.x - gPos.x;
        float dy = pos.y - gPos.y;
        float dz = pos.z - gPos.z;
        if (sqrt(dx * dx + dy * dy + dz * dz) < extraRadius) {
            *outPos = gPos;
            *outHeading = gExtraHospitalRestartHeading;
            return;
        }
    }
    int posZone = GetLevelFromPosition(&pos.x);
    float bestDist = 1e+07f;
    for (unsigned short i = 0; i < gNumHospitalRestarts; i++) {
        if ((double)gListAValue[i] <= Func_56f540(0xb5)) {
            float dx = pos.x - gListAPos[i].x;
            float dy = pos.y - gListAPos[i].y;
            float dz = pos.z - gListAPos[i].z;
            float dist = sqrt(dx * dx + dy * dy + dz * dz);
            if (posZone != 0 && posZone != GetLevelFromPosition(&gListAPos[i].x)) {
                dist = dist * (float)6.0;
            }
            if (dist < bestDist) {
                bestDist = dist;
                bestIdx = (short)i;
            }
        }
    }
    if (bestIdx >= 0) {
        *outPos = gListAPos[bestIdx];
        *outHeading = gListARadius[bestIdx];
    }
}

CVector gExtraPoliceStationRestartCoors; // 0xabadc0
extern float gExtraPoliceStationRestartHeading;   // 0xababfc

// 0x465390
void Func_465390(CVector pos, CVector* outPos, float* outHeading) {
    short bestIdx = -1;
    if (gOverrideRestart != 0) {
        *outPos = gOverrideRestartPosition;
        *outHeading = gOverrideRestartHeading;
        gOverrideRestart = 0;
        return;
    }
    if (gRespawnBasePointOverridden != 0) {
        pos = g_abadcc;
        gRespawnBasePointOverridden = 0;
    }
    float extraRadius = gExtraPoliceStationRestartRadius;
    if (extraRadius > 0.0f) {
        float dx = pos.x - gExtraPoliceStationRestartCoors.x;
        float dy = pos.y - gExtraPoliceStationRestartCoors.y;
        float dz = pos.z - gExtraPoliceStationRestartCoors.z;
        if (sqrt(dx * dx + dy * dy + dz * dz) < extraRadius) {
            *outPos = gExtraPoliceStationRestartCoors;
            *outHeading = gExtraPoliceStationRestartHeading;
            return;
        }
    }
    int posZone = GetLevelFromPosition(&pos.x);
    float bestDist = 99999.9f;
    for (unsigned short i = 0; i < gNumPoliceRestarts; i++) {
        if ((float)gListBValue[i] <= Func_56f540(0xb5)) {
            float dx = pos.x - gListBPos[i].x;
            float dy = pos.y - gListBPos[i].y;
            float dz = pos.z - gListBPos[i].z;
            float dist = sqrt(dx * dx + dy * dy + dz * dz);
            if (posZone != 0 && posZone != GetLevelFromPosition(&gListBPos[i].x)) {
                dist = dist * (float)6.0;
            }
            if (dist < bestDist) {
                bestDist = dist;
                bestIdx = (short)i;
            }
        }
    }
    if (bestIdx >= 0) {
        *outPos = gListBPos[bestIdx];
        *outHeading = gListBRadius[bestIdx];
    }
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
float g_914ad4 = 0.0004f; // 0x914ad4
// 0x899560 target: ??__Eg_abaa58@@YAXXZ
float g_abaa58 = g_914ad4 * 10.0; // 0xabaa58

// 0x4655c0
void CMatrix::SetTranslationFromVector(const CVector* pos) {
    SetTranslateOnly(pos->x, pos->y, pos->z);
}
