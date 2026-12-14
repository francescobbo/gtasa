// Boundary: unproven: objmap high at 0x54a290; CFire::ProcessFire and CFireMgr::Func_54ac90 (fire records and fire manager update) and their static helper
// floating range; this unit takes the low end). Evidence: 0x54b9e0 calls 0x54e240 (LoadingScreen, 0x54c4d0-
#include "Common.h"
#include "ShadowLights.h"
#include "ColourSet_577.h"
#include "RwFileFunctions.h"
#include "CColFileHeader.h"
#include "ColPoint.h"
#include "Maths.h"
#include "Rect.h"
#include "Pickups.h"
#include "Darkel.h"
#include "TheScriptsData.h"
#include "Sprite2d.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "AudioZones.h"
#include "RealTimeShadowManager.h"
#include "App.h"
#include "Text.h"
#include "Pad.h"
#include "AudioEngine.h"
#include "TaskManager.h"
#include "PedIntelligence.h"
#include "AudioEngine.h"
#include "Camera.h"
#include "Ped.h"
#include "Physical.h"
#include "Vehicle.h"
#include "PlayerPed.h"
#include "Automobile.h"
#include <new>
#include "Task.h"
#include "RGBA.h"
#include "PathFind.h"
#include "FxManager.h"
#include "BreakManager.h"
#include "InteriorMgr.h"
#include "ProcObjMan.h"
#include "WaterCreatureManager.h"
#include "Object.h"
#include "ColModel.h"
#include "ColData.h"
#include "Vector2D.h"
#include "Fire.h"
#include "VehicleModelInfo.h"
#include "EntryInfoNode.h"
#include "EntryInfoList.h"
#include "FireMgr.h"
#include "Vector.h"
#include "World.h"
#include "Fx.h"
#include "RpAtomic.h"
#include "ColData.h"
#include "DamageMgr.h"
#include "PedIntelligence.h"
#include "TaskManager.h"
#include "Pad.h"
#include "Cam.h"
#include "PtrVec.h"
#include "LoadMonitor.h"
#include <math.h>
#include <string.h>
#include <direct.h>
#include <stdio.h>
#include <ctype.h>
#include <windows.h>
#include <d3d9.h>
#include <dinput.h>
#include "RwGlobals.h"
#include "BaseModelInfo.h"
#include "StaticObjects.h"
#include "RwCamera.h"
#include "Timer.h"
#include "Zone.h"
#include "TimeInfo.h"
#include "IkMgr.h"
#include "MenuMgr.h"
#include "InterestingEvents.h"
#include "Im3DVertex.h"
#include "DataGlobalsC.h"
#include "OnscreenTimer.h"
#include "AEAudioGameState.h"
#include "List.h"
#include "Pools.h"
#include "PlayerInfo.h"
#include "PsGlobal.h"
#include "KeyboardState.h"
#include "MouseState.h"
#include "FileObjectInstance.h"
#include "ColPool.h"
#include "ControllerState.h"
#include "ControllerConfig.h"
#include "IKBone.h"
#include <vector>
#include "PtrListDouble.h"
#include "ControllerCameraDrafts.h"
#include "rw_api.h"
#include "FileIO.h"
#include "GameFlags.h"
#include "TextFunctions.h"
#include "RwHelpers.h"
void ProcessScripts();                                               // 0x46ef30
void Sprite2dInitPerFrame();   // 0x756aa0
void ProcessScripts();                          // 0x46ef30
extern char gCutsceneRunning;                           // 0xbd6f3d
extern float gTimeStep;                      // 0xc0fd50
class CEntity;
class CPed;
extern float gLODDistance;                                   // 0xccef24
float Func_734240();                                   // 0x734240
extern float gAspectRatio;                                 // 0xccef30
int RsCameraBeginUpdate(RwCamera* cam);                    // 0x6372a0
void Sprite2dInitPerFrame();                                           // 0x756aa0
void Func_541b70();                                                    // 0x541b70
void Func_761290();                                                    // 0x761290
void ShowFrame(RwCamera* cam);                                           // 0x637290
extern int gScreenH;                                                   // 0xca3db4
void Func_7612a0();         // 0x7612a0
float Func_734240();         // 0x734240
void Sprite2dInitPerFrame(); // 0x756aa0
extern CAudioEngine AudioEngine;               // 0x93c998
int RsCameraBeginUpdate(RwCamera* cam);                    // 0x6372a0: begin frame
void Func_7612a0();                                    // 0x7612a0
void FontRender();                                     // 0x737b80
void Func_541b70();                                    // 0x541b70
void Func_761290();                                    // 0x761290
void ShowFrame(RwCamera* cam);                           // 0x637290: show raster
extern float gAspectRatio;                                 // 0xccef30: aspect ratio
extern int gScreenH;                                             // 0xca3db4
extern CAudioEngine AudioEngine;                          // 0x93c998
extern int gScreenH;                         // 0xca3db4
void FontRender();                        // 0x737b80
extern char gCutsceneRunning;               // 0xbd6f3d
extern float gTimeStep; // 0xc0fd50
extern char gCutsceneRunning;            // 0xbd6f3d
extern int gScreenH;             // 0xca3db4
extern float gLODDistance;           // 0xccef24
extern void* gShadowTextures[12]; // 0xcdb2f0

// ---- one record's frame (0x54a290). Record (0x28): field_0 +0 (1 active, 2 script, 8, 0x10), position
// +4, entity on fire +0x10 (a reference), creator +0x14, end time +0x18, strength +0x1c (grows
// towards 3), generations +0x20 (signed byte), visibility radius +0x21, fx system +0x24
extern float gTimeStep;        // 0xc0fd50
char StartFireAt(CVector pos, int gen, int a, char script, float strength);                                              // 0x54a170
static CVector* EntityPos_54a2(CPlaceable* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }

static __forceinline void SetOnFireFromPlayerNear_54a2(CFire* f) { // the original inlines it at both uses
    ((CPed*)FindPlayerPed(-1))->Func_626c80();
    gFireManager.StartFire((CPhysical*)FindPlayerPed(-1), f->m_EntityStartedFire, 0.8f, 1, 7000, 100);
}
// burns on: follows its entity (and sets it alight), spreads to the player, vehicles and objects
// near it, now and then starts new fires around it or merges with a weak one, keeps its fx
// timed; goes out when its time is up and it is out of sight (script fires keep burning)
// 0x54a290
void CFire::ProcessFire() {
    float old = m_Strength;
    float nw = gTimeStep * 0.0020000000949949026 + m_Strength > 3.0 ? 3.0 : gTimeStep * 0.0020000000949949026 + m_Strength;
    m_Strength = nw;
    if ((int)old != (int)nw)
        m_Strength = old;
    CPed* e = (CPed*)m_pEntityOnFire;
    if (e) {
        pos = *EntityPos_54a2(e);
        unsigned char type = (char)e->m_typeStatus & 7;
        if (type == 3) {
            if (e->m_pFire != this) {
                Func_549220();
                return;
            }
            int st = e->m_pedState;
            if (st == 0x36 || st == 0x37)
                pos.z = (float)(pos.z - 1.0);
            CVehicle* v;
            if ((e->m_nPedFlags & 0x100) && (v = e->m_pVehicle) != 0) {
                if (v->m_modelIndex != 0x197 && !v->m_nVehicleType)
                    v->m_fHealth = 75.0f;
            } else if (!e->IsPlayer() && !e->IsAlive())
                e->m_physicalFlags |= 0x20000000;
        } else if (type == 2) {
            if (((CVehicle*)e)->m_pFire != this) {
                Func_549220();
                return;
            }
            if (!(m_flags & 2)) {
                CVector z = CVector(0.0f, 0.0f, 0.0f);
                ((CVehicle*)e)->InflictDamage(m_EntityStartedFire, 0x25, (float)(gTimeStep * 1.2000000476837158), z);
            }
            CVehicle* v = (CVehicle*)m_pEntityOnFire;
            if (!v->m_nVehicleType) {
                CVector* eng = ((CVehicleModelInfo*)gModelInfos[v->m_modelIndex])->m_pVehicleStruct->m_avDummyPos;
                CVector o = *eng;
                o.z = (float)(o.z + 0.15000000596046448);
                CVector out;
                pos = *MultiplyMatrixWithVector(&out, ((CPlaceable*)v)->GetMatrix(), &o);
            }
        }
        if (m_fxSysPtr) {
            CPhysical* v = (CPhysical*)m_pEntityOnFire;
            float t = gTimeStep + gTimeStep;
            CVector p = CVector(pos.x + t * v->m_vecMoveSpeed.x, pos.y + v->m_vecMoveSpeed.y * t, pos.z + t * v->m_vecMoveSpeed.z);
            m_fxSysPtr->Func_4b1ca0(&p);
        }
    }
    if ((!m_pEntityOnFire || ((char)m_pEntityOnFire->m_typeStatus & 7) != 2) && !FindPlayerVehicle(-1, false) && !FindPlayerPed(-1)->m_pFire && !(FindPlayerPed(-1)->m_physicalFlags & 0x80000) && !FindPlayerPed(-1)->m_attachedTo) {
        CVector* pp = EntityPos_54a2(FindPlayerPed(-1));
        float dx = pp->x - pos.x, dy = pp->y - pos.y, dz = pp->z - pos.z;
        if (dz * dz + dx * dx + dy * dy < 1.2f)
            SetOnFireFromPlayerNear_54a2(this);
    }
    if (!(rand() & 0x1f)) {
        ObjectPool<CVehiclePoolSlot>* pool = gVehiclePool;
        for (int i = pool->size; i != 0;) {
            i--;
            if (pool->GetFlagsByte(i) & 0x80)
                continue;
            CVehicle* v = &pool->objects[i];
            if (!v || v->m_pFire || v->m_modelIndex == 0x197)
                continue;
            CVector* vp = EntityPos_54a2(v);
            float dx = vp->x - pos.x, dy = vp->y - pos.y, dz = vp->z - pos.z;
            if (sqrtf(dz * dz + dy * dy + dx * dx) < 2.0f) {
                if (v->m_nVehicleSubType == 10) {
                    SetOnFireFromPlayerNear_54a2(this);
                    unsigned char w = v->Func_711c40(pos.x, pos.y);
                    v->BurstTyre((unsigned char)(w + 13), 0);
                } else
                    gFireManager.StartFire((CPhysical*)v, m_EntityStartedFire, 0.8f, 1, 7000, 0);
            }
        }
    }
    if (!(rand() & 3)) {
        ObjectPool<CCutsceneObject>* pool = gObjectPool;
        for (int i = pool->size; i != 0;) {
            i--;
            if (pool->GetFlagsByte(i) & 0x80)
                continue;
            CCutsceneObject* o = &pool->objects[i];
            if (!o)
                continue;
            CVector* op = EntityPos_54a2((CPlaceable*)o);
            float dx = op->x - pos.x, dy = op->y - pos.y, dz = op->z - pos.z;
            if (sqrtf(dz * dz + dy * dy + dx * dx) < 3.0f)
                ((CObject*)o)->ObjectFireDamage((float)(gTimeStep * 8.0), m_EntityStartedFire);
        }
    }
    if ((signed char)m_nNumGenerationsAllowed > 0 && !(rand() & 0x7f)) {
        int n = 0;
        for (int i = 0; i < 60; i++)
            if (gFireManager.records[i].m_flags & 1)
                n++;
        if (n < 25) {
            float r1 = (float)(rand() / 32767.0);
            float r2 = (float)(rand() / 32767.0);
            CVector d = CVector((float)(r2 * 2.0 - 1.0), (float)(2.0 * r1 - 1.0), 0.0f);
            d.Normalise();
            float dist = (float)((float)(rand() / 32767.0) + 2.0);
            CVector p = CVector(pos.x + d.x * dist, pos.y + d.y * dist, (float)(pos.z + dist * d.z + 2.0));
            StartFireAt(p, (unsigned char)(m_nNumGenerationsAllowed - 1), 0, m_flags >> 1 & 1, 10.0f);
        }
    }
    if (m_Strength <= 2.0f && m_nNumGenerationsAllowed && !(rand() & 0xf)) {
        float u = (float)((unsigned short)rand() * 3.0517578125e-05);
        CFire* o = &gFireManager.records[(int)(u * 60.0)];
        if (o != this && (o->m_flags & 1) && !(o->m_flags & 2) && o->m_Strength <= 1.0f) {
            CVector d = CVector(pos.x - o->pos.x, pos.y - o->pos.y, pos.z - o->pos.z);
            if (d.Magnitude() < 3.5) {
                CVector a = CVector((float)(o->pos.x * 0.30000001192092896), (float)(o->pos.y * 0.30000001192092896), (float)(0.30000001192092896 * o->pos.z));
                CVector c = CVector((float)(pos.x * 0.699999988079071), (float)(pos.y * 0.699999988079071), (float)(0.699999988079071 * pos.z));
                pos.x = c.x + a.x;
                pos.y = c.y + a.y;
                pos.z = c.z + a.z;
                m_Strength = (float)(m_Strength + 1.0);
                unsigned t = gTimeMs + 7000;
                if ((unsigned)m_nTimeToBurn > t)
                    t = m_nTimeToBurn;
                m_nTimeToBurn = t;
                this->Draft_5491a0(&pos, 0);
                signed char g = (signed char)m_nNumGenerationsAllowed;
                if (g >= (signed char)o->m_nNumGenerationsAllowed)
                    g = (signed char)o->m_nNumGenerationsAllowed;
                m_nNumGenerationsAllowed = g;
                o->Func_549220();
            }
        }
    }
    if (m_fxSysPtr) {
        float frac = m_Strength - (int)m_Strength;
        float t = (float)((double)(m_nTimeToBurn - gTimeMs) / 3500.0);
        m_fxSysPtr->SetConstTime(1, t <= frac ? t : frac);
    }
    bool light;
    if (gTimeMs < (unsigned)m_nTimeToBurn) {
        float* c = gCamera.m_matrix ? &gCamera.m_matrix->pos.x : (&gCamera.m_placement.x);
        float dx = c[0] - pos.x, dy = c[1] - pos.y;
        float dist = sqrtf(dx * dx + dy * dy);
        light = (float)m_RemovalDist > dist || (m_flags & 2);
    } else
        light = (m_flags & 2) != 0;
    if (!light) {
        if (1.0f < m_Strength) {
            m_Strength = (float)(m_Strength - 1.0);
            m_nTimeToBurn = gTimeMs + 7000;
            this->Draft_5491a0(&pos, 0);
            return;
        }
        Func_549220();
        return;
    }
    float f = (float)((short)(rand() & 0x7f) * 0.001953125);
    CVector z = CVector(0.0f, 0.0f, 0.0f);
    AddLight(0, pos, z, 8.0f, f, f, 0.0f, 0, 0, 0);
}

bool IsPlayerInSpecialArea();                                         // 0x4449a0
float RandomFloat(float lo, float hi);                                // 0x41cc40
float GroundZ(float x, float y, float z, bool* found, CEntity** hit); // 0x582a50
bool StoreStaticShadow(uintptr_t id, unsigned char type, void* tex, CVector* pos, float fx, float fy, float sx, float sy,
                       short intensity, unsigned char r, unsigned char g, unsigned char b, float zDist, float scale,
                       float drawDist, char temporary, float upDist); // 0x74b1d0
void RegisterCorona(uintptr_t id, void* entity, unsigned char r, unsigned char g, unsigned char b, unsigned char a,
                    CVector* pos, float size, float farClip, unsigned char texture, char flare, char reflection,
                    char checkObstacles, char unk, float angle, char longDistance, float nearClip, char fadeState,
                    float fadeSpeed, char onlyFromBelow, char reflectionDelay); // 0x7310c0
unsigned char g_93f814_54a = 64; // 0x93f814
unsigned char g_93f815_54a = 50; // 0x93f815
unsigned char g_93f816_54a = 32; // 0x93f816
static inline float RandRange_54a(float lo, float hi) {
    float r = (float)(rand() / 32767.0);
    return (hi - lo) * r + lo;
}
static inline CVector Sub_54a(const CVector& a, const CVector& b) {
    CVector r = CVector(a.x - b.x, a.y - b.y, a.z - b.z);
    return r;
}
// updates every active record (0x54a290); then, while the player is in the special area (0x4449a0), every
// 500 ms a spawn at a random point 35..60 away from the camera (a fire, or "riot_smoke" when the ground
// there is lit...); then the lights / coronas of the active records: records within 6 of the strongest
// remaining one are grouped (a strength above 4 in total draws a shadow, above 6 also four coronas)
// 0x54ac90 target: ?Func_54ac90@CFireMgr@@QAEXXZ
__declspec(noinline) void CFireMgr::Func_54ac90() {
    if (gReplayMode == 1)
        return;
    for (int i = 0; i < 60; i++)
        if (records[i].m_flags & 1)
            records[i].ProcessFire();
    if (IsPlayerInSpecialArea() && gTimeMs / 500 != gPrevTimeInMs / 500) {
        bool found;
        CVector p;
        CEntity* hit;
        float dist;
        float angle;
        CVector fwd;
        CVector d;
        angle = RandRange_54a(0.0f, TWO_PI);
        float r2 = (float)(rand() / 32767.0);
        dist = (float)(r2 * 25.0 + 35.0);
        p.x = sinf(angle) * dist;
        p.y = cosf(angle) * dist;
        p.z = 10.0f;
        float* c = gCamera.m_matrix ? &gCamera.m_matrix->pos.x : (&gCamera.m_placement.x);
        p.x = c[0] + p.x;
        p.y = c[1] + p.y;
        p.z = (float)(c[2] + 10.0);
        p.z = GroundZ(p.x, p.y, p.z, &found, &hit);
        c = gCamera.m_matrix ? &gCamera.m_matrix->pos.x : (&gCamera.m_placement.x);
        float ty = p.y - c[1];
        float tz = p.z - c[2];
        d.x = p.x - c[0];
        d.y = ty;
        d.z = tz;
        d.Normalise();
        if (gCamera.m_matrix) {
            fwd = gCamera.m_matrix->up;
        } else {
            fwd.x = -sinf(gCamera.m_placement.heading);
            fwd.y = cosf(gCamera.m_placement.heading);
            fwd.z = 0.0f;
        }
        if (hit && hit->m_flagBits.bit16 && found && p.z > 0.5f) {
            float dot = fwd.x * d.x + fwd.y * d.y + fwd.z * d.z;
            if (!(dot > 0.2) && rand() >= 0x3fff)
                this->StartFireAt(p, RandomFloat(0.5f, 2.5f), 1, 0, 30000, 5, 1);
            else {
                CFxSystem* fx = gFxManager.CreateFxSystemByName("riot_smoke", &p, 0, 1);
                if (fx)
                    fx->PlayAndKill();
            }
        }
    }
    char used[60];
    int remaining = 0;
    CFire* r = records;
    memset(used, 0, 60);
    {
        int k = 60;
        do {
            if (r->m_flags & 1)
                remaining++;
            r++;
        } while (--k);
    }
    if (remaining <= 0)
        return;
    do {
        float best = -1.0f;
        int bi = -1;
        for (int i = 0; i < 60; i += 6) {
            if (!used[i] && (records[i].m_flags & 1) && records[i].m_Strength > best) {
                best = records[i].m_Strength;
                bi = i;
            }
            if (!used[i + 1] && (records[i + 1].m_flags & 1) && records[i + 1].m_Strength > best) {
                best = records[i + 1].m_Strength;
                bi = i + 1;
            }
            if (!used[i + 2] && (records[i + 2].m_flags & 1) && records[i + 2].m_Strength > best) {
                best = records[i + 2].m_Strength;
                bi = i + 2;
            }
            if (!used[i + 3] && (records[i + 3].m_flags & 1) && records[i + 3].m_Strength > best) {
                bi = i + 3;
                best = records[i + 3].m_Strength;
            }
            if (!used[i + 4] && (records[i + 4].m_flags & 1) && records[i + 4].m_Strength > best) {
                bi = i + 4;
                best = records[i + 4].m_Strength;
            }
            if (!used[i + 5] && (records[i + 5].m_flags & 1) && records[i + 5].m_Strength > best) {
                bi = i + 5;
                best = records[i + 5].m_Strength;
            }
        }
        float sum = 0.0f;
        int cnt = 0;
        for (int i = 0; i < 60; i++) {
            if (!used[i] && (records[i].m_flags & 1)) {
                CVector* bp = &records[bi].pos;
                CVector diff; // z not set (only x, y are used)
                diff.x = records[i].pos.x - bp->x;
                diff.y = records[i].pos.y - bp->y;
                float len = sqrtf(diff.x * diff.x + diff.y * diff.y);
                if (len < 6.0f) {
                    sum = records[i].m_Strength + sum;
                    float cl = ceil(records[i].m_Strength);
                    cnt += (int)cl;
                    remaining--;
                    used[i] = 1;
                }
            }
        }
        if (sum > 4.0f && cnt != 0) {
            float size = 7.0 < sum - 6.0 + 3.0 ? 7.0 : sum - 6.0 + 3.0;
            float f = (float)(rand() / 32767.0);
            CFire* rec = &records[bi];
            CVector sp = rec->pos;
            f = (float)(f * 0.3999999761581421 + 0.6000000238418579);
            sp.z = (float)(sp.z + 5.0);
            StoreStaticShadow((uintptr_t)rec, 2, gShadowTextures[5], &sp, (float)(size * 1.2000000476837158), 0.0f, 0.0f, (float)(-size * 1.2000000476837158), 0,
                              (unsigned char)(g_93f814_54a * f), (unsigned char)(g_93f815_54a * f),
                              (unsigned char)(g_93f816_54a * f), 10.0f, 1.0f, 40.0f, 0, 0.0f);
            if (sum > 6.0f) {
                f = (float)(f * 0.800000011920929);
                CVector cp = rec->pos;
                cp.z = (float)(cp.z + 2.5999999046325684);
                float* c = gCamera.m_matrix ? &gCamera.m_matrix->pos.x : (&gCamera.m_placement.x);
                float ty2 = c[1] - cp.y;
                float tz2 = c[2] - cp.z;
                CVector d;
                d.x = c[0] - cp.x;
                d.y = ty2;
                d.z = tz2;
                d.Normalise();
                CVector t = CVector((float)(d.x * 3.5), (float)(d.y * 3.5), (float)(d.z * 3.5));
                cp.x = t.x + cp.x;
                cp.y = t.y + cp.y;
                cp.z = t.z + cp.z;
                float csz = (float)(size * 0.5);
                RegisterCorona((uintptr_t)rec, 0, (unsigned char)(g_93f814_54a * f), (unsigned char)(g_93f815_54a * f),
                               (unsigned char)(g_93f816_54a * f), 0xff, &cp, csz, 70.0f, 1, 2, 0, 0, 0, 0.0f, 0, 1.5f, 0,
                               15.0f, 0, 0);
                cp.z = (float)(cp.z + 2.0);
                RegisterCorona((uintptr_t)rec + 1, 0, (unsigned char)(g_93f814_54a * f), (unsigned char)(g_93f815_54a * f),
                               (unsigned char)(g_93f816_54a * f), 0xff, &cp, csz, 70.0f, 1, 0, 0, 0, 0, 0.0f, 0, 1.5f, 0,
                               15.0f, 0, 0);
                CVector rt = gCamera.m_cameraMatrix.right;
                cp.z = (float)(cp.z - 2.0);
                rt.z = 0.0f;
                rt.Normalise();
                CVector t2 = CVector((float)(rt.x * 2.0), (float)(rt.y * 2.0), (float)(rt.z * 2.0));
                cp.x = t2.x + cp.x;
                cp.y = t2.y + cp.y;
                cp.z = t2.z + cp.z;
                RegisterCorona((uintptr_t)rec + 2, 0, (unsigned char)(g_93f814_54a * f), (unsigned char)(g_93f815_54a * f),
                               (unsigned char)(g_93f816_54a * f), 0xff, &cp, csz, 70.0f, 1, 0, 0, 0, 0, 0.0f, 0, 1.5f, 0,
                               15.0f, 0, 0);
                CVector t3 = CVector((float)(rt.x * 4.0), (float)(rt.y * 4.0), (float)(rt.z * 4.0));
                cp.x = cp.x - t3.x;
                cp.y = cp.y - t3.y;
                cp.z = cp.z - t3.z;
                RegisterCorona((uintptr_t)rec + 3, 0, (unsigned char)(g_93f814_54a * f), (unsigned char)(g_93f815_54a * f),
                               (unsigned char)(g_93f816_54a * f), 0xff, &cp, csz, 70.0f, 1, 0, 0, 0, 0, 0.0f, 0, 1.5f, 0,
                               15.0f, 0, 0);
            }
        }
    } while (remaining > 0);
}

float gLODDistance; // 0xccef24 name: Android CDraw::ms_fLODDistance (CGame init sets 500)
