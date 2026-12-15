// Boundary: unproven: objmap low at 0x560fe0; CCrosshair functions at 0x561a10 and 0x561d40 (one file for the class)
#include "Vector.h"
#include "Darkel.h"
#include "Wanted.h"
#include "Object.h"
#include "Clothes.h"
#include "PlayerData.h"
#include "PlayerPedData.h"
#include "PathFind.h"
#include "FireMgr.h"
#include "Text.h"
#include "EventGroup.h"
#include "Camera.h"
#include "Pad.h"
#include <windows.h>
#include "PlayerPed.h"
#include "Vehicle.h"
#include "Automobile.h"
#include "Bike.h"
#include "PlayerInfo.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "PS2Keyboard.h"
#include "RunningScript.h"
#include "Task.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "events/EventClasses.h"
#include "PedIntelligence.h"
#include "Timer.h"
#include "RwGlobals.h"
#include "Sector.h"
#include "Crosshair.h"
#include "Zone.h"
#include "AEAudioGameState.h"
#include "Pools.h"
#include "PointRoute.h"
#include "PatrolRoute.h"
#include "TaskAllocator.h"
#include "PedAttractor.h"
#include "PoolClasses.h"
#include "StreamingInfo_407.h"
void DrawSpriteRotated(float x, float y, float z, float w, float h, unsigned char r, unsigned char g,
                       unsigned char b, short intensity, float recipz, float angle, unsigned char a); // 0x754260
void SetHelpMessage(const char* text, char quick, bool permanent, bool addToBrief); // 0x594cb0
void SetBigMessage(char* text, unsigned short slot);                               // 0x5950f0
int Func_56f630();                                            // 0x56f630
const char* Func_570ae0();                                    // 0x570ae0 the criminal rating text
void DisplayStatUpdate(int how, unsigned stat, float value); // 0x572370 the stat-change message
int g_9400d4 = 8;                 // 0x9400d4 (texture index)
unsigned gAimTrailTime[2][5]; // 0xc01804
float gAimTrailY[2][5];       // 0xc0182c
float gAimTrailX[2][5];       // 0xc01854
extern void* gCoronaTextures[10]; // 0xccdf98
extern int gScreenW;              // 0xca3db0
extern int gScreenH;              // 0xca3db4
extern float gTimeStep;                  // 0xc0fd50
extern char gInvertControls;                    // 0xc007a2
extern float gAspectRatio;                   // 0xccef30
void CamShakeNoPos(CCamera* cam, float f); // 0x517000
void RwTextureDestroy(void* tex); // 0x828060
void RwTextureDestroy(void* t);               // 0x828060
class CVehicle;
class CObject;


extern char g_9e0c01; // 0x9e0c01

static const CVector* MapEntityPosition(CPhysical* entity) {
    CMatrixLink* matrix = entity->m_matrix;
    return matrix ? &matrix->pos : entity->m_placement.GetPos();
}

extern CVector gMapFallbackPosition; // 0xc0187c


// 0x561d40
void CCrosshair::Func_561d40(int player) {
    if (on) {
        RwRenderStateSet(8, 0);
        RwRenderStateSet(6, 0);
        RwRenderStateSet(0xc, 1);
        RwRenderStateSet(10, 5);
        RwRenderStateSet(0xb, 8);
        RwRenderStateSet(1, *(void**)gCoronaTextures[g_9400d4]);
        unsigned r, g, b;
        if (player != 0) {
            r = 0x32;
            g = 0;
            b = 0xff;
        } else {
            r = 0;
            g = 0xff;
            b = 0x32;
        }
        for (int k = 3; k >= 0; k--) {
            gAimTrailTime[player][k + 1] = gAimTrailTime[2][k]; // sic: row 2 is past the end (the original reads gAimTrailY[0] there)
            gAimTrailX[player][k + 1] = gAimTrailX[player][k];
            gAimTrailY[player][k + 1] = gAimTrailY[player][k];
        }
        gAimTrailX[player][0] = x;
        gAimTrailY[player][0] = y;
        gAimTrailTime[player][0] = gTimeMs;
        for (int level = 0; level < 5; level++) {
            float phase = (float)(gAimTrailTime[player][0] & 0x3ff) * (float)(6.283185307179586 / 1024.0);
            float scale = (float)(sinf(phase) * 0.2f + 1.0);
            for (int ring = 0; ring < 3; ring++) {
                double radius = (ring * 10.0 + 20.0) * scale;
                for (int i = 0; i < 4; i++) {
                    float a = (float)(i * (double)1.5707964f + (double)0.78539819f); // float constants widened (0x3ff921fb60000000)
                    float sy = (float)(cosf(a) * radius + (gAimTrailY[player][level] + 1.0) * gScreenH * 0.5);
                    float sx = (float)(sinf(a) * radius + (gAimTrailX[player][level] + 1.0) * gScreenW * 0.5);
                    DrawSpriteRotated(sx, sy, 100.0f, 15.0f, 15.0f, r, g, b, 0xff, 0.01f, 0.0f, 0xff);
                }
            }
            r >>= 1;
            g >>= 1;
            b >>= 1;
        }
        RwRenderStateSet(8, 1);
        RwRenderStateSet(6, 1);
    }
}

// 0x561a10
void CCrosshair::Func_561a10(int player, CPad* pad) {
    if (!on)
        return;
    float step = gTimeStep;
    x = pad->GetSteeringLeftRight() * step / 3000.0 + x;
    step = gTimeStep;
    if (gInvertControls)
        y = pad->GetSteeringUpDown() * step / 3000.0 + y;
    else {
        double old = y;
        y = (float)(old - pad->GetSteeringUpDown() * step / 3000.0);
    }
    if (0.9f < x)
        x = 0.9f;
    if (x < -0.9f)
        x = -0.9f;
    if (0.9f < y)
        y = 0.9f;
    if (y < -0.9f)
        y = -0.9f;
    if (!pad->GetCarGunFired())
        return;
    CamShakeNoPos(&gCamera, 0.2f);
    float t = tanf((float)(gCamera.FindCamFOV() * 0.0174532924f * 0.5));
    float s = t * y / gAspectRatio;
    CVector up = CVector(s * gCamera.m_cameraMatrix.at.x, gCamera.m_cameraMatrix.at.y * s, s * gCamera.m_cameraMatrix.at.z);
    t = tanf((float)(gCamera.FindCamFOV() * 0.0174532924f * 0.5));
    float xx = x;
    CVector r = CVector(xx * gCamera.m_cameraMatrix.right.x, gCamera.m_cameraMatrix.right.y * xx, xx * gCamera.m_cameraMatrix.right.z);
    CVector r2 = CVector(r.x * t, r.y * t, t * r.z);
    CVector f = CVector(gCamera.m_cameraMatrix.up.x - r2.x, gCamera.m_cameraMatrix.up.y - r2.y, gCamera.m_cameraMatrix.up.z - r2.z);
    CVector dir = CVector(f.x - up.x, f.y - up.y, f.z - up.z);
    CVector target = CVector((float)(dir.x * 200.0) + gCamera.m_cameraMatrix.pos.x, (float)(dir.y * 200.0) + gCamera.m_cameraMatrix.pos.y,
                      gCamera.m_cameraMatrix.pos.z + (float)(dir.z * 200.0));
    CWeapon w(0x1f, 5000);
    CVector src = *(gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos());
    CPlayerPed* ped = gPlayerInfos[player].m_ped;
    unsigned saved = ped->m_nSecondPedFlags;
    ped->m_nSecondPedFlags = saved & 0xfdffffff;
    w.FireInstantHit((CEntity*)gPlayerInfos[player].m_ped, &src, &src, 0, &target, 0, 1, 1);
    ped = gPlayerInfos[player].m_ped;
    ped->m_nSecondPedFlags ^= ((((saved >> 25) & 1) << 25) ^ ped->m_nSecondPedFlags) & 0x2000000;
}

// resets the player ped data (CPed +0x480; a copy lives at CPlayerInfo +4; two values from the stat modifiers 7 and 8)
