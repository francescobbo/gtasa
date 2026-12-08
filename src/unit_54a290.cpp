// 0x54a290-0x54c190: fire records' frame and fire manager update, game shutdown / new game / one game step.
// Its own object: objmap boundary 0x54a290 (high); the next object starts in 0x54c190..0x54c4d0 (objmap's
// floating range; this unit takes the low end). Evidence: 0x54b9e0 calls 0x54e240 (LoadingScreen, 0x54c4d0-
// object of unit_5483f0.cpp), which a caller in the same unit inlines. Unit name inferred.
#include "Common.h"
#include "unit_73eab0.h"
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
#include "unit_5483f0.h"
#include "unit_6cb669.h"
#include "unit_760c90.h"
void ClearSkidmarks();                     // 0x74c940
void Func_548680();                        // 0x548680
void Func_406c40(int channels); // 0x406c40 (unit_40418d.cpp): file/stream setup
void Func_407fb0(char a0);                                                                                                                                                   // 0x407fb0
void Func_4225b0();                        // 0x4225b0
void Func_43f6f0();                        // 0x43f6f0
void Func_446780();                        // 0x446780
void Func_45dbd0();                        // 0x45dbd0
void Func_464ef0();                        // 0x464ef0
char Func_53ae90(int a0);                                                                                                                                                    // 0x53ae90
void Func_552b60();             // 0x552b60
void Func_56bed0();                        // 0x56bed0
void Func_57a5b0();                        // 0x57a5b0
void Func_57abf0();                        // 0x57abf0
void Func_57add0();                        // 0x57add0
void Func_5948e0();                        // 0x5948e0
void Func_59f350();                        // 0x59f350
void Func_5d8f70(int);                                                                                                                                                       // 0x5d8f70
void Func_5d95f0();                        // 0x5d95f0
int Func_5fa680();                                                                                                                                                           // 0x5fa680
void Func_5fac50();                        // 0x5fac50
void Func_624350();                        // 0x624350
void Func_638000();                        // 0x638000
void Func_6cc7e0();                        // 0x6cc7e0
void Func_6f45e0();                        // 0x6f45e0
void Func_6f52c0();                        // 0x6f52c0
int Func_6f8e10();                                                                                                                                                           // 0x6f8e10
void Func_734230(float f);                                                                                                                                                   // 0x734230
void Func_740290();                        // 0x740290
void Func_75cad0();                        // 0x75cad0
void Func_76d610();                        // 0x76d610
void Func_7785f0();             // 0x7785f0 (empty)
void InitAtStartOfGame();                        // 0x443e60
void InitCheckpoints();                    // 0x752ff0
void InitGarages();                        // 0x44bb60
void InitLights();                         // 0x738350
void InitObjGroups();                      // 0x735310
void InitPopulation();                     // 0x62e7d0
void InitRadar();                          // 0x5a5800
void InitRoadBlocks();                     // 0x465b10
void InitScriptSounds();                   // 0x75b090
void InitScripts();                        // 0x46dbb0
void InitStats();                          // 0x572b60
void InitTrains();                         // 0x7077a0
void ReleasePedSlots();             // 0x40c220
extern void* gShadowTextures_cdb2f0[12]; // 0xcdb2f0
extern char g_bffc14;            // 0xbffc14
extern char g_bffc15;            // 0xbffc15
extern char g_c100bb; // 0xc100bb

// ---- one record's frame (0x54a290). Record (0x28): field_0 +0 (1 active, 2 script, 8, 0x10), position
// +4, entity on fire +0x10 (a reference), creator +0x14, end time +0x18, strength +0x1c (grows
// towards 3), generations +0x20 (signed byte), visibility radius +0x21, fx system +0x24
extern float gTimeStep;        // 0xc0fd50
char StartFireAt(CVector pos, int gen, int a, char script, float strength);                                              // 0x54a170
static CVector* EntityPos_54a2(CPlaceable* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }
static void SetOnFireFromPlayerNear_54a2(CFire* f) {
    ((CPed*)FindPlayerPed(-1))->Func_626c80();
    gFireManager.StartFire((CPhysical*)FindPlayerPed(-1), f->m_EntityStartedFire, 0.8f, 1, 7000, 100);
}
// burns on: follows its entity (and sets it alight), spreads to the player, vehicles and objects
// near it, now and then starts new fires around it or merges with a weak one, keeps its fx
// timed; goes out when its time is up and it is out of sight (script fires keep burning)
// 0x54a290
void CFire::ProcessFire() {
    float old = field_1c;
    float nw = gTimeStep * 0.0020000000949949026 + field_1c > 3.0 ? 3.0 : gTimeStep * 0.0020000000949949026 + field_1c;
    field_1c = nw;
    if ((int)old != (int)nw)
        field_1c = old;
    CPed* e = (CPed*)field_10;
    if (e) {
        pos = *EntityPos_54a2(e);
        unsigned char type = (char)e->m_typeStatus & 7;
        if (type == 3) {
            if (e->field_730 != this) {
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
            if (!(field_0 & 2)) {
                CVector z = {0.0f, 0.0f, 0.0f};
                ((CVehicle*)e)->InflictDamage(m_EntityStartedFire, 0x25, (float)(gTimeStep * 1.2000000476837158), z);
            }
            CVehicle* v = (CVehicle*)field_10;
            if (!v->m_nVehicleType) {
                CVector* eng = ((CVehicleModelInfo*)gModelInfos[v->m_modelIndex])->m_pVehicleStruct->m_avDummyPos;
                CVector o = *eng;
                o.z = (float)(o.z + 0.15000000596046448);
                CVector out;
                pos = *MultiplyMatrixWithVector(&out, ((CPlaceable*)v)->GetMatrix(), &o);
            }
        }
        if (field_24) {
            CPhysical* v = (CPhysical*)field_10;
            float t = gTimeStep + gTimeStep;
            CVector p = {pos.x + t * v->m_moveSpeed[0], pos.y + v->m_moveSpeed[1] * t, pos.z + t * v->m_moveSpeed[2]};
            field_24->Func_4b1ca0(&p);
        }
    }
    if ((!field_10 || ((char)field_10->m_typeStatus & 7) != 2) && !FindPlayerVehicle(-1, false) && !FindPlayerPed(-1)->field_730 && !((FindPlayerPed(-1))->m_physicalFlags & 0x80000) && !FindPlayerPed(-1)->m_attachedTo) {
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
    if ((signed char)field_20 > 0 && !(rand() & 0x7f)) {
        int n = 0;
        for (int i = 0; i < 60; i++)
            if (gFireManager.records[i].field_0 & 1)
                n++;
        if (n < 25) {
            float r1 = (float)(rand() / 32767.0);
            float r2 = (float)(rand() / 32767.0);
            CVector d = {(float)(r2 * 2.0 - 1.0), (float)(2.0 * r1 - 1.0), 0.0f};
            d.Normalise();
            float dist = (float)((float)(rand() / 32767.0) + 2.0);
            CVector p = {pos.x + d.x * dist, pos.y + d.y * dist, (float)(pos.z + dist * d.z + 2.0)};
            StartFireAt(p, (unsigned char)(field_20 - 1), 0, field_0 >> 1 & 1, 10.0f);
        }
    }
    if (field_1c <= 2.0f && field_20 && !(rand() & 0xf)) {
        float u = (float)((unsigned short)rand() * 3.0517578125e-05);
        CFire* o = &gFireManager.records[(int)(u * 60.0)];
        if (o != this && (o->field_0 & 1) && !(o->field_0 & 2) && o->field_1c <= 1.0f) {
            CVector d = {pos.x - o->pos.x, pos.y - o->pos.y, pos.z - o->pos.z};
            if (d.Magnitude() < 3.5) {
                CVector a = {(float)(o->pos.x * 0.30000001192092896), (float)(o->pos.y * 0.30000001192092896), (float)(0.30000001192092896 * o->pos.z)};
                CVector c = {(float)(pos.x * 0.699999988079071), (float)(pos.y * 0.699999988079071), (float)(0.699999988079071 * pos.z)};
                pos.x = c.x + a.x;
                pos.y = c.y + a.y;
                pos.z = c.z + a.z;
                field_1c = (float)(field_1c + 1.0);
                unsigned t = gTimeMs + 7000;
                if ((unsigned)field_18 > t)
                    t = field_18;
                field_18 = t;
                this->Draft_5491a0(&pos, 0);
                signed char g = (signed char)field_20;
                if (g >= (signed char)o->field_20)
                    g = (signed char)o->field_20;
                field_20 = g;
                o->Func_549220();
            }
        }
    }
    if (field_24) {
        float frac = field_1c - (int)field_1c;
        float t = (float)((double)(unsigned)(field_18 - gTimeMs) / 3500.0);
        field_24->SetConstTime(1, t <= frac ? t : frac);
    }
    bool light;
    if (gTimeMs < (unsigned)field_18) {
        float* c = gCamera.m_matrix ? &gCamera.m_matrix->pos.x : (&gCamera.m_placement.x);
        float dx = c[0] - pos.x, dy = c[1] - pos.y;
        float dist = sqrtf(dx * dx + dy * dy);
        light = (float)field_21 > dist || (field_0 & 2);
    } else
        light = (field_0 & 2) != 0;
    if (!light) {
        if (1.0f < field_1c) {
            field_1c = (float)(field_1c - 1.0);
            field_18 = gTimeMs + 7000;
            this->Draft_5491a0(&pos, 0);
            return;
        }
        Func_549220();
        return;
    }
    float f = (float)((short)(rand() & 0x7f) * 0.001953125);
    CVector z = {0.0f, 0.0f, 0.0f};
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
    CVector r = {a.x - b.x, a.y - b.y, a.z - b.z};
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
        if (records[i].field_0 & 1)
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
            if (r->field_0 & 1)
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
            if (!used[i] && (records[i].field_0 & 1) && records[i].field_1c > best) {
                best = records[i].field_1c;
                bi = i;
            }
            if (!used[i + 1] && (records[i + 1].field_0 & 1) && records[i + 1].field_1c > best) {
                best = records[i + 1].field_1c;
                bi = i + 1;
            }
            if (!used[i + 2] && (records[i + 2].field_0 & 1) && records[i + 2].field_1c > best) {
                best = records[i + 2].field_1c;
                bi = i + 2;
            }
            if (!used[i + 3] && (records[i + 3].field_0 & 1) && records[i + 3].field_1c > best) {
                bi = i + 3;
                best = records[i + 3].field_1c;
            }
            if (!used[i + 4] && (records[i + 4].field_0 & 1) && records[i + 4].field_1c > best) {
                bi = i + 4;
                best = records[i + 4].field_1c;
            }
            if (!used[i + 5] && (records[i + 5].field_0 & 1) && records[i + 5].field_1c > best) {
                bi = i + 5;
                best = records[i + 5].field_1c;
            }
        }
        float sum = 0.0f;
        int cnt = 0;
        for (int i = 0; i < 60; i++) {
            if (!used[i] && (records[i].field_0 & 1)) {
                CVector* bp = &records[bi].pos;
                CVector diff; // z not set (only x, y are used)
                diff.x = records[i].pos.x - bp->x;
                diff.y = records[i].pos.y - bp->y;
                float len = sqrtf(diff.x * diff.x + diff.y * diff.y);
                if (len < 6.0f) {
                    sum = records[i].field_1c + sum;
                    float cl = (float)ceil(records[i].field_1c);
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
            StoreStaticShadow((uintptr_t)rec, 2, gShadowTextures_cdb2f0[5], &sp, (float)(size * 1.2000000476837158), 0.0f, 0.0f, (float)(-size * 1.2000000476837158), 0,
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
                CVector t = {(float)(d.x * 3.5), (float)(d.y * 3.5), (float)(d.z * 3.5)};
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
                CVector rt = gCamera.field_974.right;
                cp.z = (float)(cp.z - 2.0);
                rt.z = 0.0f;
                rt.Normalise();
                CVector t2 = {(float)(rt.x * 2.0), (float)(rt.y * 2.0), (float)(rt.z * 2.0)};
                cp.x = t2.x + cp.x;
                cp.y = t2.y + cp.y;
                cp.z = t2.z + cp.z;
                RegisterCorona((uintptr_t)rec + 2, 0, (unsigned char)(g_93f814_54a * f), (unsigned char)(g_93f815_54a * f),
                               (unsigned char)(g_93f816_54a * f), 0xff, &cp, csz, 70.0f, 1, 0, 0, 0, 0, 0.0f, 0, 1.5f, 0,
                               15.0f, 0, 0);
                CVector t3 = {(float)(rt.x * 4.0), (float)(rt.y * 4.0), (float)(rt.z * 4.0)};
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

float g_ccef24; // 0xccef24
// 0x54b850
void Func_54b850(float value) { g_ccef24 = value; }

// 0x54b8c0
bool Func_54b8c0() {
    Func_7785f0();
    Func_548680();
    Func_406c40(5);
    Func_552b60();
    return true;
}

void FreeLoadingSprites_54b(int unused);                // 0x59c820
void FreeHudSprites_54b();                              // 0x5948b0
void FreeFontSprites_54b(bool buttonsOnly);             // 0x7360e0
void Func_73e840();                                     // 0x73e840
void Func_761270();                                     // 0x761270
RpWorld* RemoveWorldLights_54b(RpWorld* world);               // 0x7625a0
void FreeRenderBuffers_54b();                           // 0x767620
void Func_763e50(RwCamera* camera);                         // 0x763e50
void FreeD3dPools_54b();                                // 0x764b60
void Func_740260();                                     // 0x740260
extern RwMatrix* gTmpMatrixA;                              // 0xbffbf0
extern RwMatrix* gTmpMatrixB;                              // 0xbffbf4

// 0x54b8e0
void Func_54b8e0() {
    RwMatrixDestroy(gTmpMatrixA);
    RwMatrixDestroy(gTmpMatrixB);
    FreeLoadingSprites_54b(0);
    FreeHudSprites_54b();
    FreeFontSprites_54b(false);
    for (int i = 0; i < 2; ++i)
        gPlayerInfos[i].DestroyTexture();
    Func_73e840();
    Func_761270();
    RemoveWorldLights_54b(gWorld);
    FreeRenderBuffers_54b();
    RpWorldRemoveCamera(gWorld, gRwCamera);
    RpWorldDestroy(gWorld);
    Func_763e50(gRwCamera);
    gWorld = 0;
    gRwCamera = 0;
    FreeD3dPools_54b();
    Func_740260();
}

void FreeSharedCollision();                 // 0x41c650
void FreeTextureDictionaryPool();           // 0x766640
void FreePedStats();                        // 0x6251f0
extern CText gText;                         // 0x949960
void CloseStreamChannels();                 // 0x4063f0

// 0x54b990
void Func_54b990() {
    gPaths.UnloadAll();
    FreeSharedCollision();
    FreeTextureDictionaryPool();
    FreePedStats();
    gText.Unload(false);
    CloseStreamChannels();
}



// Sets 0xc3396b unless 0xc33a1d or 0xc33994 (called from the window procedure).
// 0x54b9c0
void Func_54b9c0() {
    if (!gMenu.field_e5 && !gMenu.field_5c)
        gMenu.m_bActivateMenuNextFrame = 1;
}

void Func_7646e0(int n);                                             // 0x7646e0
void Func_764920(int n);                                             // 0x764920
bool Func_5dd000(const char* dat);                                   // 0x5dd000
void Func_5cd7d0();                                                  // 0x5cd7d0
void LoadLevel_5d3d30(const char* dat);                              // 0x5d3d30: IDE / IPL / ... list file
void EndColAccelCache();                                             // 0x5cd110
bool Func_5d75c0(const char* dat);                                   // 0x5d75c0
bool Func_7587d0();                                                  // 0x7587d0
void LoadingScreen(const char* title, const char* text, const char*); // 0x54e240
void Func_469dd0();                                                  // 0x469dd0
void ProcessScripts();                                               // 0x46ef30
bool Func_5d7830(const char* dat);                                   // 0x5d7830
// new game: loads the level list (DEFAULT.DAT, then dat) and starts the scripts
// 0x54b9e0
bool Func_54b9e0(const char* dat) {
    Func_5dd000(dat);
    Func_5cd7d0();
    LoadLevel_5d3d30("DATA\\DEFAULT.DAT");
    LoadLevel_5d3d30(dat);
    EndColAccelCache();
    Func_5d75c0(dat);
    Func_7587d0();
    LoadingScreen("Loading the Game", "Start script", 0);
    Func_469dd0();
    ProcessScripts();
    gCamera.Func_5397c0();
    Func_5d7830(dat);
    return true;
}

// ---- game process (placeholders for the subsystems it updates, by address)
DWORD TimerRead();      // 0x57a890
unsigned TimerFreq(); // 0x57a840
void Func_552d70();            // 0x552d70
void Func_7569a0();            // 0x7569a0
void Sprite2dInitPerFrame();   // 0x756aa0
void Func_737110();            // 0x737110
void Update();                 // 0x40f870
void Func_4dfe90();            // 0x4dfe90
extern char g_bd6f3e;          // 0xbd6f3e
void Func_586900();            // 0x586900
void Func_6391f0();            // 0x6391f0
extern int g_d0d108;                            // 0xd0d108
void DoCheats();                                // 0x43bf50
void Func_53b020();                             // 0x53b020
void UpdateWeather_75df20();                      // 0x75df20
void ProcessScripts();                          // 0x46ef30
void Func_410780();                             // 0x410780
void Func_705b80();                             // 0x705b80
void UpdateHelis();                             // 0x6fc2b0
void UpdateSkidmarks();                             // 0x74c970
void UpdatePieces();                             // 0x738ba0
void Func_57b460();                             // 0x57b460
void Func_549960();                             // 0x549960
void Func_4a0890();                             // 0x4a0890
void Func_6345c0(char generate);                // 0x6345c0
void Func_76d670();                             // 0x76d670
extern char g_bd6f3d;                           // 0xbd6f3d
void Process_6f5240();                          // 0x6f5240
void Func_6f52e0();                             // 0x6f52e0
void Func_72b400();                             // 0x72b400
void Func_735bc0();                             // 0x735bc0
void Func_75c8c0();                             // 0x75c8c0
void Func_57adb0();                             // 0x57adb0
void UpdateReplay();                             // 0x464da0
void Func_581770();                             // 0x581770
char gFlag_c0fd7d; // 0xc0fd7d
void Update_4256d0();                           // 0x4256d0
void UpdateGarages_450010();                      // 0x450010
void UpdateEntryExits();                             // 0x443960
void Func_4a2820();                             // 0x4a2820
void UpdateBirds();                             // 0x72a630
void Func_753180();                             // 0x753180
void ProcessRecords_56f490();                      // 0x56f490
void Func_743ac0();                             // 0x743ac0
void Func_57a530();                             // 0x57a530
void Func_62e5a0();                             // 0x62e5a0
extern unsigned char g_c97fb4;                  // 0xc97fb4
char Func_460aa0();                          // 0x460aa0
void Func_7609e0();                          // 0x7609e0
void UpdateGameLogic();                          // 0x445920
void UpdateGangWars();                          // 0x449510
void UpdateRecords();                          // 0x43ec60
void UpdatePedToPlayerConversations();                          // 0x43d720
void Func_41cad0();                          // 0x41cad0
void Func_731140();                          // 0x731140
void UpdateCoronas();                          // 0x72f7f0
void UpdatePermanentShadows();                          // 0x74c2a0
bool Func_5f8f00(CVector* pos);              // 0x5f8f00
void Func_5f3b40();                          // 0x5f3b40
extern float gTc[16];                          // 0xc0d1a8
extern float gTc_c0d168[16];                   // 0xc0d168
bool SetNormalisedDir(CVector* v);           // 0x759800
bool UpdateStencilShadows(CVector* pos);     // 0x75ad60
void GenerateRandomCars();                   // 0x4366a0
void GenerateRoadBlocks();                          // 0x467280
void RemoveDistantCars();                          // 0x42eb80
void RemoveCarsIfThePoolGetsFull();                          // 0x4344a0
extern float gTimeStep;                      // 0xc0fd50
void UpdateWater();                          // 0x725bc0
static CVector* CameraPos_54b() {
    return gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
}
static unsigned Ms_54b() { return TimerRead() / TimerFreq(); }
// One game step: input, the front end, then (unless paused) every world system in a fixed order;
// the streaming update gets 1 when the earlier work took under 4 ms
// 0x54bc50
void Func_54bc50() {
    Func_552d70();
    g_bffc28.BeginFrame();
    unsigned t0 = Ms_54b();
    Update();
    unsigned dt = Ms_54b() - t0;
    Func_4dfe90();
    if (!g_bd6f3e && !gCodePause)
        gMenu.ProcessMenu();
    Func_586900();
    Func_6391f0();
    CVector* cp = CameraPos_54b();
    CAudioZones::Update(false, cp->x, cp->y, cp->z);
    g_d0d108 = 0;
    if (!gUserPause && !gCodePause) {
        Func_7569a0();
        Sprite2dInitPerFrame();
        Func_737110();
        DoCheats();
        Func_53b020();
        UpdateWeather_75df20();
        ProcessScripts();
        Func_410780();
        gPaths.UpdateStreaming(0);
        Func_705b80();
        UpdateHelis();
        CDarkel::Update();
        UpdateSkidmarks();
        UpdatePieces();
        Func_57b460();
        Func_549960();
        Func_4a0890();
        gFireManager.Func_54ac90();
        if (dt < 4) {
            unsigned t1 = Ms_54b();
            Func_6345c0(1);
            dt = Ms_54b() - t1;
        } else
            Func_6345c0(0);
        Func_76d670();
        if (!g_bd6f3d)
            Process_6f5240();
        if (gReplayMode != 1)
            Func_6f52e0();
        Func_72b400();
        Func_735bc0();
        Func_75c8c0();
        Func_57adb0();
        UpdateReplay();
        Func_581770();
        g_bffc28.EndFrame();
        if (!gFlag_c0fd7d) {
            CPickups::Update();
            Update_4256d0();
            UpdateGarages_450010();
            UpdateEntryExits();
            Func_4a2820();
            UpdateBirds();
            Func_753180();
            ProcessRecords_56f490();
        }
        Func_743ac0();
        Func_57a530();
        Func_62e5a0();
        if (g_c97fb4 & 1)
            g_c97e88.ScanForNearbyEntities();
        if (Func_460aa0())
            gCamera.Func_5397c0();
        else
            gCamera.ProcessFade();
        Func_7609e0();
        if (gReplayMode != 1) {
            UpdateGameLogic();
            UpdateGangWars();
        }
        UpdateRecords();
        UpdatePedToPlayerConversations();
        Func_41cad0();
        Func_731140();
        UpdateCoronas();
        UpdatePermanentShadows();
        Func_5f8f00(CameraPos_54b());
        Func_5f3b40();
        CVector v;
        v.x = (float)(gTc[gTimeCycleIndex] * 2.0);
        v.y = (float)(2.0 * gTc_c0d168[gTimeCycleIndex]);
        v.z = -1.5f;
        SetNormalisedDir(&v);
        UpdateStencilShadows(CameraPos_54b());
        if (gReplayMode != 1) {
            if (dt < 4)
                GenerateRandomCars();
            GenerateRoadBlocks();
            RemoveDistantCars();
            RemoveCarsIfThePoolGetsFull();
        }
        gFx.Func_4a4be0((RwCamera_fx*)gCamera.m_pRwCamera, (float)(gTimeStep / 50.0));
        gBreakMgr_5b5110.Update(gTimeStep);
        g_interiorMan.Update();
        g_c44d20.Func_5ba320();
        g_waterCreatureMan.Update((float)(gTimeStep / 50.0));
    }
    UpdateWater();
}

unsigned int gDraft_bffbb4; // 0xbffbb4
void* RwMemoryMove(void* a0); // 0x778760

// 0x54bfe0
bool Func_54bfe0(CColTriangle** param_1) {
    void* iVar1;
    CColTriangle* v = *param_1;

    if (v != 0) {
        gDraft_bffbb4 = gDraft_bffbb4 + 1;
        iVar1 = RwMemoryMove(v);
        if (iVar1 != *param_1) {
            *param_1 = (CColTriangle*)iVar1;
            return true;
        }
    }
    return false;
}

// 0x54ba50
void Draft_54ba50() {
    gCamera.Func_5d99d0();
    InitAtStartOfGame();
    Func_446780();
    Func_57add0();
    gCamera.Func_5d99d0();
    gCamera.SetRwCamera(gRwCamera);
    ClearSkidmarks();
    Func_75cad0();
    Func_638000();
    Func_57abf0();
    Func_6cc7e0();
    Func_464ef0();
    Func_740290();
    g_c100bb = 0;
    Func_5948e0();
    InitRadar();
    Func_4225b0();
    gPaths.Func_451fa0();
    Func_5d8f70(0);
    Func_5d95f0();
    Func_734230(120.0f);
    g_ccef24 = 500.0f;
    gCurrArea = 0;
    Func_5fac50();
    Func_76d610();
    InitPopulation();
    CPlayerInfo* p = gPlayerInfos;
    for (int n = 2; n != 0; n--) {
        p->Clear();
        p++;
    }
    gPlayerIndex = 0;
    InitLights();
    g_bffc15 = 0;
    g_bffc14 = 0;
    InitScripts();
    Func_59f350();
    Func_5fa680();
    Func_57a5b0();
    Func_53ae90(1000);
    Func_6f45e0();
    Func_6f8e10();
    InitObjGroups();
    Func_43f6f0();
    InitStats();
    InitGarages();
    InitRoadBlocks();
    Func_407fb0(0);
    InitCheckpoints();
    Func_56bed0();
    InitScriptSounds();
    Func_624350();
    Func_45dbd0();
    gFireManager.Init();
    g_interiorMan.Init();
    g_c44d20.Init();
    g_waterCreatureMan.Init();
    gRealTimeShadows.Init();
    ReleasePedSlots();
    AudioEngine.ResetStatistics();
    if (gMenu.field_60 == 0) {
        Func_6f52c0();
        Func_469dd0();
        ProcessScripts();
        gCamera.Func_5397c0();
        InitTrains();
    }
    CPad::GetPad(0)->Clear(1, 1);
    CPad::GetPad(1)->Clear(1, 1);
}

// 0x54c010
bool Draft_54c010(CColModel* param_1, char param_2) {
    CColData* p = param_1->m_pColData;
    if (p == 0)
        return 0;
    if ((param_1->m_flags & 2) == 0) {
        if (p->m_pSpheres != 0) {
            gDraft_bffbb4++;
            void* n = RwMemoryMove(p->m_pSpheres);
            if (n != p->m_pSpheres) {
                p->m_pSpheres = (CColSphere*)n;
                if (param_2)
                    return 1;
            }
        }
        if (p->field_10 != 0) {
            gDraft_bffbb4++;
            void* n = RwMemoryMove(p->field_10);
            if (n != p->field_10) {
                p->field_10 = (char*)n;
                if (param_2)
                    return 1;
            }
        }
        if (p->m_pBoxes != 0) {
            gDraft_bffbb4++;
            void* n = RwMemoryMove(p->m_pBoxes);
            if (n != p->m_pBoxes) {
                p->m_pBoxes = (CColBox*)n;
                if (param_2)
                    return 1;
            }
        }
        if (p->m_pVertices != 0) {
            gDraft_bffbb4++;
            void* n = RwMemoryMove(p->m_pVertices);
            if (n != p->m_pVertices) {
                p->m_pVertices = n;
                if (param_2)
                    return 1;
            }
        }
        if (Func_54bfe0(&p->m_pTriangles) && param_2)
            return 1;
    } else {
        CColData* n = (CColData*)RwMemoryMove(p);
        if (n != p) {
            param_1->m_pColData = n;
            intptr_t diff = (intptr_t)n - (intptr_t)p;
            if (n->m_pSpheres != 0) n->m_pSpheres = (CColSphere*)((intptr_t)n->m_pSpheres + diff);
            if (n->m_pBoxes != 0) n->m_pBoxes = (CColBox*)((intptr_t)n->m_pBoxes + diff);
            if (n->field_10 != 0) n->field_10 += diff; // char*: byte offsets, as the int add was
            if (n->m_pVertices != 0) n->m_pVertices = (char*)n->m_pVertices + diff;
            if (n->m_pTriangles != 0) n->m_pTriangles = (CColTriangle*)((intptr_t)n->m_pTriangles + diff);
            if (n->m_pTrianglePlanes != 0) {
                CLinkNode<CColData*>* link = n->GetLinkPtr();
                link->data = n;
            }
            p = n;
            if (param_2)
                return 1;
        }
    }
    if (p->m_pTrianglePlanes != 0) {
        gDraft_bffbb4++;
        void* n = RwMemoryMove(p->m_pTrianglePlanes);
        if (n != p->m_pTrianglePlanes) {
            p->m_pTrianglePlanes = n;
            if (param_2)
                return 1;
        }
    }
    return 0;
}
