#define CEVENT_VEHDMGWEAPON_INLINE // the original inlines the CEventVehicleDamageWeapon ctor (0x4b91f0 + vtable store)
#include "EffectId.h"
#include "Shadows.h"
#include "ShadowLights.h"
#include "VisibilityPlugins.h"
#include "AnimManager.h"
#include "PosWithFixedPoint.h"
#include "ColourSet_577.h"
#include "Maths.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "StreamingInfo_407.h"
#include "DamageMgr.h"
#include "Clothes.h"
#include "RpAtomic.h"
#include "PlayerPedData.h"
#include "RpMaterial.h"
#include "RwD3D9Raster.h"

#include "Automobile.h"
#include "Heli.h"
#include "Plane.h"
#include "Fire.h"
#include "PedIntelligence.h"
#include "Bike.h"
#include "IkMgr.h"
#include "Trailer.h"
#include "Boat.h"
#include "Train.h"
#include "Darkel.h"

#include "Ped.h"
#include "AnimBlendAssoc.h"
#include "Sample20.h"
#include "Vector.h"
#include <windows.h>
#include <mmsystem.h>
#include <math.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include "Pool.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "List_4b0300.h"
#include "WaterCreatureManager.h"
#include "FireMgr.h"
#include "Fx.h"
#include "VehicleAnimGroup.h"
#include "AnimStaticAssoc.h"
#include "ColTriangle.h"
#include "AnimBlendHierarchy.h"
#include "Camera.h"
#include "Chain.h"
#include "AESound.h"
#include "UpgradeLinks.h"
#include "ColModel.h"
#include "FxManager.h"
#include "rw_min.h"
#include "RideAnimData.h"
#include "FindUpgradeAtomicData.h"
#include "PlayerPed.h"
#include "PlayerInfo.h"
#include "VehicleModelInfo.h"
#include "Quaternion.h"
#include "Physical.h"
#include "EventGroup.h"
#include "BaseModelInfo.h"
#include "ColData.h"
#include "PS2Keyboard.h"
#include "SurfaceInfos.h"
#include "RwGlobals.h"
#include "Vehicle.h"
#include "Weapon.h"
#include "WeaponEffects.h"
#include "DamageCalc.h"
#include "TaskManager.h"
#include "tasks/TaskComplexClasses.h"
#include "Pad.h"
#include "AudioEngine.h"
#include "PedModelInfo.h"
#include <new>
#include "Vector2D.h"
#include "ColSphere.h"
#include "events/EventClasses.h"
#include "Timer.h"
#include "Sector.h"
#include "Zone.h"
#include "TimeInfo.h"
#include "TxdPool.h"
#include "Im3DVertex.h"
#include "Object.h"
#include "Buoyancy.h"
#include "HandlingMgr.h"
#include "World.h"
#include "DataGlobalsC.h"
#include "Pools.h"
#include "VehiclePoolSlot.h"
#include "KeyFrameTrans.h"
#include "Common.h"
#include "WeaponProjectiles.h"
#include "rw_api.h"
#include "CollisionTests.h"
#include "GameLogic.h"

// This unit inlines the dtor (0x63bb50 is its out-of-line copy, in TaskSimpleFightCombo.cpp): it saw an inline definition.
inline CEventVehicleDamageWeapon::~CEventVehicleDamageWeapon() {}
// Ownership inferred from monotone .bss order between surrounding globals.
float CVehicle::m_aSpecialHydraulicData[4][10]; // 0xcb9230 4 rows: GetSpecialColModel loop i < 4 (slot index 0..3); per hydraulics slot (vehicle +0x48b): heights up/low (normal, raised, name: Android CVehicle::m_aSpecialHydraulicData (160 bytes)
bool CVehicle::bDisableRemoteDetonation;              // 0xcb92d0 name: Android CVehicle::bDisableRemoteDetonation (Vehicle .bss order)
bool CVehicle::bDisableRemoteDetonationOnContact;              // 0xcb92d1 name: Android CVehicle::bDisableRemoteDetonationOnContact (Vehicle .bss order)
char gEnableMouseSteering; // 0xcb92d2
bool CVehicle::m_bEnableMouseFlying; // 0xcb92d3 name: Android CVehicle::m_bEnableMouseFlying (statics order)
int CVehicle::m_nLastControlInput; // 0xcb92d4 name: Android CVehicle::m_nLastControlInput (bss order after the two detonation flags and two mouse flags)
char gForceVehicleLightsOff; // 0xcb92e8 name: Android CVehicle::ms_forceVehicleLightsOff
extern int gCarCounts[7]; // 0x9e0bd4
unsigned short gModelId_93ffe4 = 65535; // 0x93ffe4
unsigned short gModel_93ffec = 65535; // 0x93ffec
float g_94ba14 = 0.006f; // 0x94ba14
float g_94ba18 = 0.25f; // 0x94ba18
float g_94ba20 = 4.5f; // 0x94ba20
float g_94ba24 = 0.75f; // 0x94ba24
float g_94ba28 = 0.25f; // 0x94ba28
float g_94ba2c = 0.05f; // 0x94ba2c
unsigned int g_94ba30 = 150; // 0x94ba30
unsigned int g_94ba34 = 250; // 0x94ba34
float g_94bbd0 = 0.5f; // 0x94bbd0
float g_94bbd4 = 0.85f; // 0x94bbd4
float g_94bbd8 = 0.25f; // 0x94bbd8
int gTimeCycleIndex; // 0xc0d064
extern unsigned short gNumTempObjects; // 0xc41b10
RpClump* g_cb9228; // 0xcb9228
CEntity* gSpecialColVehicles_cb92d8[4]; // 0xcb92d8
char g_cb92e9; // 0xcb92e9 a byte (cmp byte ptr at 0x70eea4)
unsigned int g_cb92ec; // 0xcb92ec

class CPad;
unsigned GetTimeElapsedInMilliseconds();              // 0x41cbe0
bool BloodOn();                     // 0x54d750
float gTimeStep; // 0xc0fd50
// CVector is an aggregate (C++03): the original's CVector(x, y, z) temporaries for the by-value arguments
static inline CVector MakeVector(float x, float y, float z) {
    CVector v = CVector(x, y, z);
    return v;
}

// |x| of a whole expression, as the original's ABS macro: each arm recomputes it (see the abs test in
// CVehicle::DoVehicleLights, where this reproduces the re-read of both positions and the kept 0.0f).
#define ABS_DVL(x) ((x) < 0.0f ? -(x) : (x))

// callees of this unit's code (definitions elsewhere; one declaration per line)
void RequestModel(int, int);                                                                            // 0x408b00
void ColDataGetTrianglePlanes_4149b0(class CColData*);                                                         // 0x4149b0
void ReportCrime(int, CEntity*, CPed*);                                                                        // 0x541920
float LimitAngle(float);                                                                                       // 0x54ca40
float GetRadianAngleBetweenPoints(float, float, float, float);                                          // 0x54cae0
float GetPercentageProgress();                                                                                           // 0x56f8c0
void IncrementStat(unsigned short, float);                                                              // 0x572cd0
void ClearScanCodes();                                                                                         // 0x57c660
void Func_5bc1d0(CPed*, char);                                                                                // 0x5bc1d0
CPed* AddPed(int, int, CVector*, bool);                                                                        // 0x6301e0
int ComputeTargetDoorToEnterAsPassenger(CVehicle*, int);                                                                               // 0x6758b0
bool Func_676970(CPed*, CVehicle*, int, bool);                                                                 // 0x676970
void MarkTarget(int, CVector, unsigned char, unsigned char, unsigned char, unsigned char, float, char);       // 0x775f30

// Ghidra-draft leftovers: pseudo-C idioms of the unreconstructed (non-matching) functions below. Their
// arguments live on the x87 stack (st0/st1) in the original; the drafts cannot pass them, so each CRT
// intrinsic is declared with (...) and called without arguments (names: tools/exe/build.py CRT_MANUAL).
extern double __CIsqrt(...); // 0x853d40
extern double __CIcos(...);   // 0x854350
extern double __CIasin(...);  // 0x8545b0
extern double __CIatan2(...); // 0x8547ea
extern double __CIpow(...);   // 0x854b20
extern double __CIacos(...);  // 0x854db0
extern int _ftol2_sse(...);   // 0x853e30
// the exception-frame handlers a draft stores by hand into its SEH record (the compiler generates these)
// Ghidra's bit-piece operators
static inline unsigned int CONCAT13(unsigned char a, unsigned int b) { return ((unsigned int)a << 24) | (b & 0x00ffffffu); }
static inline unsigned int CONCAT22(unsigned short a, unsigned short b) { return ((unsigned int)a << 16) | (unsigned int)b; }
static inline unsigned int CONCAT31(unsigned int a, unsigned char b) { return (a << 8) | (unsigned int)b; }
static inline unsigned long long CONCAT44(unsigned int a, unsigned int b) { return ((unsigned long long)a << 32) | (unsigned long long)b; }
static inline unsigned char SUB41(unsigned int a, int b) { return (unsigned char)(a >> (b * 8)); }
static inline unsigned short SUB42(unsigned int a, int b) { return (unsigned short)(a >> (b * 8)); }
static inline double RoundDraft(double x) { return (double)(int)(x >= 0.0 ? x + 0.5 : x - 0.5); }
// a float seen as a pointer-sized integer (and back) by the draft's register typing
static inline unsigned int* draft_f2uip(float f) {
    union {
        float f;
        unsigned int* p;
    } u;
    u.f = f;
    return u.p;
}
static inline int* draft_f2ip(float f) {
    union {
        float f;
        int* p;
    } u;
    u.f = f;
    return u.p;
}
static inline float draft_p2f(void* p) {
    union {
        float f;
        void* p;
    } u;
    u.p = p;
    return u.f;
}
// collision sub-steps for this frame from the distance moved (bike type 9 finer); *a0 when even the
// widest axis moves less than its size, *a1 when between 1 and 2 sizes
// 0x70ad60
unsigned char CVehicle::GetCollisionSubSteps(char* a0, char* a1) {
    unsigned char n = 1;
    if (!(m_physicalFlags & 4)) {
        float* sp = (&m_vecMoveSpeed.x);
        float s2 = (sp[1] * sp[1] + sp[0] * sp[0] + sp[2] * sp[2]) * gTimeStep * gTimeStep;
        if (0.16f <= s2) {
            float d = sqrt(s2);
            if ((m_typeStatus & 0xf8) == 0) {
                if (this->m_nVehicleType == 9)
                    n = (unsigned char)ceil(d / 0.15000000596046448);
                else
                    n = (unsigned char)ceil(d / 0.20000000298023224);
            } else if (s2 > 0.32000002f)
                n = (unsigned char)ceil(d / 0.30000001192092896);
            else
                n = (unsigned char)ceil(d / 0.4000000059604645);
            CColModel* box = ((CEntity*)this)->GetColModel();
            CMatrix* m = this->m_matrix;
            float f = gTimeStep * fabsf(m->up.x * sp[0] + m->up.y * sp[1] + m->up.z * sp[2]) / (box->m_vecMax.y - box->m_vecMin.y);
            float g = fabsf(m->right.y * sp[1] + sp[0] * m->right.x + m->right.z * sp[2]) * gTimeStep / (box->m_vecMax.x - box->m_vecMin.x);
            if (f <= g)
                f = g;
            g = fabsf(m->at.y * sp[1] + sp[0] * m->at.x + m->at.z * sp[2]) * gTimeStep / (box->m_vecMax.z - box->m_vecMin.z);
            if (f <= g)
                f = g;
            if (this->m_nVehicleType == 9)
                f = f * 1.5;
            if (1.0f <= f) {
                if (f < 2.0f)
                    *a1 = true;
            } else
                *a0 = true;
        }
    }
    return n;
}

// CVehicle placeholder views (this = vehicle); offsets from the code
// a handling flag nibble (+0xcc bits 24-27 of the handling at +0x384) as 1..5, else 0
// 0x70b040
int CVehicle::GetVehicleAppearance() {
    switch (this->m_pHandling->m_nModelFlags & 0xf000000) {
        case 0:
            return 1;
        case 0x1000000:
            return 2;
        case 0x2000000:
            return 3;
        case 0x8000000:
            return 4;
        case 0x4000000:
            return 5;
    }
    return 0;
}

extern float gTimeStep; // 0xc0fd50

RwTexture* CreatePlateTexture(const char* text, char type); // 0x732c10
// the vehicle's plate texture (+0x588): a new one from the model's plate text (then cleared), else the
// model's dictionary texture referenced; false without a model dictionary (+0x24)
// 0x70b0a0
bool CVehicle::CustomCarPlate_TextureCreate(CBaseModelInfo* mi) {
    CVehicleModelInfo* vmi = (CVehicleModelInfo*)mi;
    this->m_pCustomCarPlate = 0;
    if (vmi->m_pPlateMaterial != 0) {
        char* text = vmi->GetCustomCarPlateText();
        if (text) {
            char type = vmi->m_nPlateType;
            this->m_pCustomCarPlate = CreatePlateTexture(text, type);
            vmi->SetCustomCarPlateText(0);
            vmi->m_nPlateType = 0xff;
            return true;
        }
        RwTexture* t = ((RpMaterial*)vmi->m_pPlateMaterial)->texture;
        t->refCount++;
        this->m_pCustomCarPlate = t;
        return true;
    }
    return false;
}

// 0x70b120
void CVehicle::ClearVehicleTexture_70b120() {
    RwTexture*& texture = this->m_pCustomCarPlate;
    if (texture) {
        RwTextureDestroy(texture);
        texture = 0;
    }
}

// whether the vehicle takes a new occupant: not while +0x485 / +0x487, the driver and passengers (when
// any) not dead (+0x484 2) and of ped types 0x32 / 0x37, and +0x4a4 not 2 or 4
// 0x70b150
char CVehicle::CanBeDeleted() {
    if (m_nNumGettingIn)
        return false;
    if (m_nGettingOutFlags)
        return false;
    CPed* d = this->m_driver;
    if (d && (d->m_createdBy == 2 || (d->m_pedState != 0x32 && d->m_pedState != 0x37)))
        return false;
    for (unsigned int i = 0; i < 8; i++) {
        CPed* p = m_passengers[i];
        if (!p)
            continue;
        if (p->m_createdBy == 2)
            return false;
        if (p && p->m_pedState != 0x32 && p->m_pedState != 0x37)
            return false;
    }
    switch (m_nCreatedBy) {
        case 1:
        case 3:
            return true;
        case 2:
        case 4:
            return false;
    }
    return true;
}

// float by type: 1 -> -1.1, 3 -> 0, else -(a . b) / c
// 0x70b200
float CVehicle::ProcessWheelRotation(int type, CVector* a, CVector* b, float c) {
    float d;
    switch (type) {
        case 1:
            d = -1.1f;
            break;
        case 3:
            d = 0.0f;
            break;
        default:
            d = a->y * b->y + a->x * b->x + a->z * b->z;
            d = -d / c;
            break;
    }
    return d;
}

// counts the +0x4de timer down by the frame time (ms); at 0 calls vtable +0xa4 (+0x4e0, 0)
// 0x70b320
void CVehicle::ProcessDelayedExplosion() {
    CVehicle* v = this;
    unsigned short t = this->m_wBombTimer;
    if (t == 0)
        return;
    unsigned d = (unsigned)(gTimeStep * 16.66666603088379);
    if (t <= d)
        this->m_wBombTimer = 0;
    else
        this->m_wBombTimer = (unsigned short)(t - d);
    if (this->m_wBombTimer <= 0)
        v->BlowUpCar(this->m_pWhoDetonatedMe, 0); // vtable +0xa4
}

// puts ped into passenger seat `seat` (if free) with a push on the vehicle (bikes: along their axes);
// vehicles with flag 2 at +0x429 go through 0x70b3a0
// 0x70b4e0
bool CVehicle::Func_70b4e0(CPed* pedp, unsigned char seat) {
    CPed* ped = pedp;
    if (m_vehicleFlagBytes[1] & 2)
        return Func_70b3a0(pedp);
    if (this->m_nVehicleType == 9) {
        CMatrix* m = this->m_matrix;
        CVector p;
        p.x = m->up.x * -0.1f;
        p.y = m->up.y * -0.1f;
        p.z = -0.1f * m->up.z;
        float k = (float)(pedp->m_mass * -0.019999999552965164);
        CVector f;
        f.x = m->at.x * k;
        f.y = m->at.y * k;
        f.z = k * m->at.z;
        ((CPhysical*)this)->ApplyTurnForce(f, p);
    } else {
        CMatrix* m = this->m_matrix;
        CMatrix* pm = ped->m_matrix;
        CVector p;
        p.z = 0.0f;
        p.y = pm->pos.y - m->pos.y;
        p.x = pm->pos.x - m->pos.x;
        CVector f;
        f.z = (float)(pedp->m_mass * -0.20000000298023224);
        f.x = f.y = 0.0f;
        ((CPhysical*)this)->ApplyTurnForceAtPoint(f, p);
    }
    if (seat < m_nMaxPassengers && m_passengers[seat] == 0) {
        CPed** slot = &m_passengers[seat];
        *slot = ped;
        ((CEntity*)ped)->RegisterReference((CEntity**)slot);
        m_nNumPassengers++;
        return true;
    }
    return false;
}

// takes ped out of its passenger seat (trains: all 8 seats searched)
// 0x70b630
void CVehicle::RemovePassenger(CPed* ped) {
    if (!ped)
        return;
    if (this->m_nVehicleType == 6) {
        for (int i = 0; i < 8; i++) {
            CPed** slot = &m_passengers[i];
            if (*slot == ped) {
                if (*slot)
                    ((CEntity*)*slot)->CleanUpOldReference((CEntity**)slot);
                *slot = 0;
                m_nNumPassengers--;
                return;
            }
        }
        return;
    }
    if (!m_nMaxPassengers)
        return;
    for (int i = 0; i < m_nMaxPassengers; i++) {
        CPed** slot = &m_passengers[i];
        if (*slot == ped) {
            if (*slot)
                ((CEntity*)*slot)->CleanUpOldReference((CEntity**)slot);
            *slot = 0;
            m_nNumPassengers--;
            return;
        }
    }
}

// the driver (+0x460, referenced); with flag 0x80 at +0x428 and the player entering: the vehicle's
// one-time reward (health, money, armour, weapons by model); then the push of the ped getting in
// 0x70b6c0
void CVehicle::SetDriver(CPed* pedp) {
    CPed* ped = pedp;
    CPed** drv = &m_driver;
    if (*drv)
        ((CEntity*)*drv)->CleanUpOldReference((CEntity**)drv);
    *drv = ped;
    ((CEntity*)ped)->RegisterReference((CEntity**)drv);
    if ((m_vehicleFlagBytes[0] & 0x80) && ped == FindPlayerPed(-1)) {
        m_vehicleFlagBytes[0] &= 0x7f;
        switch (this->m_modelIndex) {
            case 0x254:
            case 0x255:
            case 0x256:
            case 0x257:
                RequestModel(0x15d, 2);
                m_vehicleFlagBytes[0] |= 0x80;
                break;
            case 0x1a4:
            case 0x1b6:
                gPlayerInfos[gPlayerIndex].m_nMoney += 12;
                break;
            case 0x1a0:
                gPlayerInfos[0].AddHealth(20);
                break;
            case 0x1ab: {
                unsigned char mx = gPlayerInfos[0].m_nMaxArmour;
                pedp->m_fArmour = (float)mx > pedp->m_fArmour ? (float)mx : pedp->m_fArmour;
                break;
            }
            case 0x1c9:
                if (!ped->IsPlayer() || ped->CanPickUpWeapon(2, 1))
                    RequestModel(0x14d, 2);
                break;
            case 0x24c:
                IncrementStat(0xf5, 40.0f);
                break;
        }
    }
    if (this->m_nVehicleType == 9) {
        CMatrix* m = this->m_matrix;
        float k = (float)(pedp->m_mass * -0.019999999552965164);
        CVector f;
        f.x = k * m->at.x;
        f.y = m->at.y * k;
        f.z = k * m->at.z;
        ((CPhysical*)this)->ApplyMoveForce(f);
        return;
    }
    CMatrix* pm = ped->m_matrix;
    CMatrix* vm = this->m_matrix;
    CVector p;
    p.x = pm->pos.x - vm->pos.x;
    p.y = pm->pos.y - vm->pos.y;
    p.z = 0.0f;
    CVector f;
    f.x = 0.0f;
    f.y = 0.0f;
    f.z = (float)(pedp->m_mass * -0.019999999552965164);
    ((CPhysical*)this)->ApplyTurnForce(f, p);
}

void SetModelIsDeletable(int id); // 0x40a060
// the driver (+0x460) gets out: status abandoned, the engine off unless keepEngine or the driver is a
// player; the player gets the golf club (caddy) or the police car's shotgun (when its flag 0x80 of
// +0x428 is set) when loaded; the reference is dropped
// 0x70b9a0
void CVehicle::RemoveDriver(int keepEngine) {
    m_typeStatus = m_typeStatus & 7 | 0x20;
    CPed** drv = &m_driver;
    if (!(char)keepEngine && !(*drv && (*drv)->IsPlayer()))
        m_vehicleFlagBytes[0] &= 0xef;
    CPed* p = *drv;
    if (p == FindPlayerPed(-1)) {
        int m = this->m_modelIndex;
        if (m == 0x1c9) {
            if (gStreamingInfo[0x14d].loadState == 1) {
                if (p->CanPickUpWeapon(2, 1))
                    (*drv)->GiveWeapon(2, 1, 1);
                SetModelIsDeletable(0x14d);
            }
        } else if ((unsigned)(m - 596) <= 3 && gStreamingInfo[0x15d].loadState == 1) {
            if (m_vehicleFlagBytes[0] & 0x80) {
                if (p->CanPickUpWeapon(0x19, 1)) {
                    (*drv)->GiveWeapon(0x19, 5, 1);
                    m_vehicleFlagBytes[0] &= 0x7f;
                } else {
                    (*drv)->AddWeaponAmmo(0x19, 5);
                    m_vehicleFlagBytes[0] &= 0x7f;
                }
            }
            SetModelIsDeletable(0x15d);
        }
    }
    if (*drv)
        (*drv)->CleanUpOldReference((CEntity**)drv);
    *drv = 0;
}

CPed* AddPedInCar(CVehicle* vehicle, bool driver, int pedType, int seat, bool cops, bool mission); // 0x631570 (creates a driver or passenger)
// the driver (+0x460); without one and with +0x4a4 == 1, one created first
// 0x70bab0
CPed* CVehicle::SetUpDriver(int a, bool b, bool c) {
    if (!m_driver) {
        if (m_nCreatedBy == 1) {
            AddPedInCar(this, 1, a, 0, b, c);
            return m_driver;
        }
        return 0;
    }
    return m_driver;
}

void RemovePedFromWorld(CEntity* e); // 0x62e8f0
// the passenger in `seat`, else a new one (0x631570); not for seat 0 of models 420 438 409 (removes
// passenger 0 instead), and a new ped of the driver's or an earlier passenger's model is removed again
// (unless of ped types 6-16, 18, 19, or 20 with a in 14..23)
// 0x70bb00
CPed* CVehicle::SetupPassenger(int seat, int a, int b, int c) {
    CPed* p = m_passengers[seat];
    if (p)
        return p;
    bool special = p != 0;
    unsigned short m = this->m_modelIndex;
    if (m == 0x1a4 || m == 0x1b6)
        special = true;
    if ((special || m == 0x199) && seat == 0) {
        RemovePassenger(this->m_passengers[0]);
        return 0;
    }
    CPed* ped;
    ped = AddPedInCar(this, 0, a, seat, b, c);
    int model = ped->m_modelIndex;
    int type = ped->m_pedType;
    if (type == 0x12 || type == 0x13 || type == 6 || (type >= 7 && type <= 0x10) || (type == 0x14 && a >= 0xe && a <= 0x17))
        return ped;
    CPed* drv = this->m_driver;
    if (drv && drv->m_modelIndex == model) {
        RemovePassenger(ped);
        RemovePedFromWorld(ped);
        return 0;
    }
    for (int i = 0; i < seat; i++) {
        CPed* q = m_passengers[i];
        if (q && ped && q != ped && q->m_modelIndex == model) {
            RemovePassenger(ped);
            RemovePedFromWorld(ped);
            ped = 0;
        }
    }
    return ped;
}

// whether ped is one of the 8 passengers (+0x464)
// 0x70bc60
bool CVehicle::IsPassenger(CPed* ped) {
    if (ped)
        for (int i = 0; i < 8; i++)
            if (m_passengers[i] == ped)
                return true;
    return false;
}

// 0x70bc90
bool CVehicle::PassengerMatchesModel_70bc90(int model) {
    int i = 0;
    CPed** passenger = m_passengers;
    for (; i < 8; ++i, ++passenger) {
        if (*passenger && (*passenger)->m_modelIndex == model)
            return true;
    }
    return false;
}

// ped (non-null) is the driver (+0x460)
// 0x70bcd0
bool CVehicle::IsDriver(CPed* ped) {
    if (!ped)
        return false;
    bool r = ped == this->m_driver;
    return r;
}

// whether the matrix's up vector (+0x20) points down (z <= -0.9)
// 0x70bcf0
bool CVehicle::DriverMatchesModel_70bcf0(int model) {
    CPed* driver = this->m_driver;
    if (driver && driver->m_modelIndex == model)
        return true;
    return false;
}

// 0x70be30
bool CVehicle::IsUpsideDown() {
    CVector up = this->m_matrix->at;
    if (up.z <= (double)-0.9f)
        return true;
    return false;
}

// whether the matrix's right vector is level enough: right.z >= 0.8 or <= -0.8 counts too (sic)
// 0x70be70
bool CVehicle::IsOnItsSide() {
    CVector r = *(CVector*)this->m_matrix;
    if (r.z >= 0.800000011920928955078125 || r.z <= -0.800000011920928955078125)
        return true;
    return false;
}

// whether the ped may open the vehicle's doors: not with door lock state (+0x4f8) 2, 4, 5 or 7, and not a
// player with state 3
// 0x70bec0
char CVehicle::CanPedOpenLocks(CPed* ped) {
    int lock = this->m_nDoorLock;
    if (lock == 2 || lock == 5 || lock == 4 || lock == 7)
        return false;
    if (ped->IsPlayer() && this->m_nDoorLock == 3)
        return false;
    return true;
}

// models 427 430 432 433 490 523 528 596-599 601 (0x70c4c0's jump table)
// counts the +0x45c timer (0xffff: none) down by the frame time; at 0 also clears +0x514
// 0x70c310
void CVehicle::ProcessCarAlarm() {
    unsigned short t = this->m_nAlarmState;
    if (t == 0 || t == 0xffff)
        return;
    double d = gTimeStep / 50.0 * 1000.0;
    if (t < (unsigned)d) {
        t = 0;
        this->m_nAlarmState = t;
        this->m_hornTimer = t;
        return;
    }
    this->m_nAlarmState = t - (short)d;
}

// +0x428 bit 0 set / cleared, counted in 0x9e0bd8
// 0x70c480
void CVehicle::ChangeLawEnforcerState(int on) {
    if ((char)on) {
        if (!(m_vehicleFlagBytes[0] & 1)) {
            m_vehicleFlagBytes[0] |= 1;
            gCarCounts[1]++;
        }
    } else if (m_vehicleFlagBytes[0] & 1) {
        m_vehicleFlagBytes[0] &= 0xfe;
        gCarCounts[1]--;
    }
}

// 0x70c4c0
bool CVehicle::IsLawEnforcementVehicle() {
    switch (this->m_modelIndex) {
        case 427:
        case 430:
        case 432:
        case 433:
        case 490:
        case 523:
        case 528:
        case 596:
        case 597:
        case 598:
        case 599:
        case 601:
            return true;
    }
    return false;
}

// 0x70c5a0
bool CVehicle::Func_70c5a0() {
    return true;
}

// 0x70c5b0
void CVehicle::ExtinguishCarFire() {
    CAutomobile* vehicle = (CAutomobile*)this;
    if ((m_typeStatus & 0xf8) != 0x28) {
        float& health = this->m_fHealth;
        health = health > 300.0f ? health : 300.0f;
    }
    CFire*& fire = this->m_pFire;
    if (fire) {
        fire->m_flags &= 0xfd;
        fire->Extinguish();
        fire = 0;
    }
    if (this->m_nVehicleType == 0) {
        CDamageManager* damage = &vehicle->m_damageManager;
        if ((unsigned)damage->GetEngineStatus() >= 225)
            damage->SetEngineStatus(215);
        vehicle->m_fBurnTimer = 0.0f;
    }
}

void ShowGarageMessage(const char* key, short num1, unsigned short time, short num2); // 0x44aa80
// the +0x4a8 low bits step: state 1 -> 4 (bits 0..1 cleared) with the +0x4de timer 7000 and +0x4e0 the
// player ped, state 2 -> 5; both show "GA_12" for 3 s
// 0x70c650
void CVehicle::ActivateBomb() {
    unsigned char st = m_bombFlags;
    if ((st & 7) == 1) {
        m_bombFlags = (st & 0xfc) | 4;
        this->m_wBombTimer = 7000;
        this->m_pWhoDetonatedMe = (CEntity*)FindPlayerPed(-1);
        ShowGarageMessage("GA_12", -1, 3000, -1);
    } else if ((st & 7) == 2) {
        m_bombFlags = (st & 0xfd) | 5;
        ShowGarageMessage("GA_12", -1, 3000, -1);
    }
}

// Unit 0x70ad60-0x71fe90 (split from Entity/Vehicle/VehicleRender.cpp; start: low objmap boundary): material / atomic alpha
// callbacks and more (mostly unwritten).
// 0x70cae0
RpMaterial* SetMaterialAlphaCB_70cae0(RpMaterial* mat, void* alpha) {
    mat->color.alpha = (unsigned char)(uintptr_t)alpha; // the data pointer carries the alpha value
    return mat;
}
// every material of the atomic to alpha (geometry flag 0x40: modulate material colour)
// 0x70caf0
void SetAtomicAlpha(void* atomic, int alpha) {
    RpGeometry* geo = ((RpAtomic*)atomic)->geometry;
    geo->flags |= 0x40;
    RpGeometryForAllMaterials(geo, SetMaterialAlphaCB_70cae0, (void*)(intptr_t)alpha);
}

int GetClumpPluginInt(void* clump);         // 0x767220
void SetClumpPluginInt(void* clump, int a); // 0x767200
// 0x70cc20
void CVehicle::AddDamagedVehicleParticles() {
    CVehicle* vehicle = this;
    if (this->m_nVehicleSubType == 4)
        return;
    CFxSystem*& effect = this->m_pOverheatParticle;
    if (this->m_fHealth >= 650.0f || this->m_fHealth < 250.0 || (vehicle->m_physicalFlags & 0x100)) {
        if (effect) {
            effect->Kill();
            effect = 0;
        }
        return;
    }
    RwObject* rwObject = vehicle->m_rwObject;
    RwMatrix_fx* parent = rwObject ? &rwObject->parent->modelling : 0;
    if (!effect && parent) {
        CVehicleStructure* modelData = ((CVehicleModelInfo*)gModelInfos[vehicle->m_modelIndex])->m_pVehicleStruct;
        CVector offset = modelData->m_avDummyPos[7];
        const char* name = this->m_pHandling->m_transmissionData.m_nEngineType == 'E' ? "overheat_car_electric" : "overheat_car";
        effect = gFxManager.CreateFxSystemByName(name, &offset, parent, false);
        if (effect)
            effect->Play();
    }
    if (effect) {
        float time = (float)(1.0 - (this->m_fHealth - 250.0) / 400.0);
        effect->SetConstTime(1, time);
        CVector velocity = CVector(vehicle->m_vecMoveSpeed.x * 50.0f, vehicle->m_vecMoveSpeed.y * 50.0f,
                            vehicle->m_vecMoveSpeed.z * 50.0f);
        effect->SetVelAdd(&velocity);
    }
}
// fades the clump out by 8 (flag 4 at +0x42a) or in by 16
// 0x70cb20
void CVehicle::UpdateClumpAlpha() {
    void* rw = this->m_rwObject; // the original reloads the member for the second call; the local keeps that load in eax
    int a = GetClumpPluginInt(rw);
    if (m_vehicleFlagBytes[2] & 4) {
        a -= 8;
        if (a < 0)
            a = 0;
    } else if (a < 255) {
        a += 16;
        if (a > 255)
            a = 255;
    }
    SetClumpPluginInt(this->m_rwObject, a);
}

// clears the +0x484 count once all 8 pointers at +0x464 are gone
// 0x70cb80
void CVehicle::UpdatePassengerList() {
    if (m_nNumPassengers > 0) {
        for (int i = 0; i < 8; i++)
            if (m_passengers[i])
                return;
    }
    m_nNumPassengers = 0;
}

// one of the 8 pointers at +0x464 (passengers), starting at a random one; null when all are empty
// 0x70cbb0
CPed* CVehicle::PickRandomPassenger() {
    float r = (float)((rand() & 0xffff) * 3.0517578125e-05);
    int start = (int)(r * 8.0);
    for (int i = 0; i < 8; i++) {
        int idx = (i + start) % 8;
        if (this->m_passengers[idx])
            return this->m_passengers[idx];
    }
    return 0;
}

// 0x70bf10
bool CVehicle::CanDoorsBeDamaged() {
    int state = this->m_nDoorLock;
    if (state == 0 || state == 1 || state == 7)
        return true;
    return false;
}

RwFrame* GetFrameById(void* clump, int id);                                        // 0x4cf420
RwObject* SetAtomicFlagCB(RwObject* obj, void* data);                                       // 0x4d1e90

// 0x70bff0
bool CVehicle::CanPedStepOutCar(int ignoreMoveSpeed) {
    const float* move = (&m_vecMoveSpeed.x);
    const float* turn = (&m_vecTurnSpeed.x);
    const CVector at = m_matrix->at;
    const float upZ = at.z;
    const bool onSide = !(upZ > (double)0.1f || upZ < (double)-0.1f);
    if (onSide) {
        if (fabs(move[2]) > (double)0.05f)
            return false;
        const float horizontalSpeed = sqrt(move[0] * move[0] + move[1] * move[1]);
        if (horizontalSpeed > 0.01f)
            return false;
        const float turnSpeedSquared = turn[0] * turn[0] + turn[1] * turn[1] + turn[2] * turn[2];
        return !(turnSpeedSquared > (double)0.0004f);
    }
    if (this->m_nVehicleType == 5)
        return true;
    if ((unsigned char)ignoreMoveSpeed == 0) {
        const float horizontalSpeed = sqrt(move[1] * move[1] + move[0] * move[0]);
        if (horizontalSpeed > 0.01f || fabs(move[2]) > (double)0.05f)
            return false;
    }
    const float turnSpeedSquared = turn[2] * turn[2] + turn[0] * turn[0] + turn[1] * turn[1];
    return !(turnSpeedSquared > (double)0.0004f);
}

extern float gTimeStep;      // 0xc0fd50

// true while the vehicle moves too fast (2d speed) to be got into / out of by ped (a bike, type 9:
// only its passenger or nobody, from 0.07); slow, overturned (or type 3 / 4) ones are braked to a stop
// 0x70c130
bool CVehicle::CanPedJumpOutCar(CPed* a0) {
    float* move = (&m_vecMoveSpeed.x);
    int type = this->m_nVehicleType;
    // the speed-squared lives in the a0 slot (the original reuses it)
    float& speedSquared = *(float*)&a0;
    if (type == 9) {
        CPed* passenger = this->m_passengers[0];
        if (passenger && (intptr_t)a0 != (intptr_t)passenger)
            return false;
        speedSquared = move[1] * move[1] + move[0] * move[0];
        if (speedSquared < 0.07f)
            return false;
        return true;
    }
    speedSquared = move[1] * move[1] + move[0] * move[0];
    int subType = this->m_nVehicleSubType;
    if (subType != 4 && subType != 3 &&
        !(type == 0 && m_matrix->at.z < 0.3f && m_lastCollisionTime > gTimeMs - 1000))
        return !(speedSquared < (double)0.1f) && !(speedSquared > 0.5f);
    if (!(speedSquared < (double)0.1f))
        return true;
    if (CanPedStepOutCar(0))
        return false;
    m_vecTurnSpeed.x = (float)(m_vecTurnSpeed.x * (double)0.9f);
    m_vecTurnSpeed.y = (float)(m_vecTurnSpeed.y * (double)0.9f);
    m_vecTurnSpeed.z = (float)(m_vecTurnSpeed.z * (double)0.9f);
    float speed3d = move[1] * move[1] + move[0] * move[0] + move[2] * move[2];
    float brake = (float)(gTimeStep * (double)0.008f);
    if (brake * brake < speed3d * (double)0.01f) {
        move[0] = (float)(move[0] * (double)0.9f);
        move[1] = (float)(move[1] * (double)0.9f);
        move[2] = (float)(move[2] * (double)0.9f);
        return false;
    }
    float scale = (float)(1.0 - gTimeStep * (double)0.016f / sqrt((double)speed3d));
    if (scale < 0.0)
        scale = 0.0f;
    move[0] = scale * move[0];
    move[1] = scale * move[1];
    move[2] = scale * move[2];
    return false;
}

// sets door bits in +0x486
// 0x70d1b0
void CVehicle::SetGettingInFlags(unsigned char mask) { m_nGettingInFlags |= mask; }

// 0x70d1c0
void CVehicle::SetGettingOutFlags(int mask) {
    m_nGettingOutFlags |= (unsigned char)mask;
}

// clears door bits in +0x486
// 0x70d1d0
void CVehicle::ClearGettingInFlags(unsigned char n) { m_nGettingInFlags &= ~n; }

// 0x70d1f0
void CVehicle::ClearGettingOutFlags(int mask) {
    m_nGettingOutFlags &= ~(unsigned char)mask;
}

// the callback 0x4d1e90 (data 0x1000) on the objects of the clump frame with that id
// 0x70d210
void CVehicle::SetWindowOpenFlag(int id) {
    RwFrame* f = GetFrameById(this->m_rwObject, (unsigned char)id);
    if (f)
        RwFrameForAllObjects(f, SetAtomicFlagCB, (void*)0x1000);
}

RwObject* ClearAtomicFlagCB(RwObject* object, void* data); // 0x4d1eb0
// 0x70d240
void CVehicle::ClearWindowOpenFlag(int window) {
    RwFrame* frame = GetFrameById(m_rwObject, (unsigned char)window);
    if (frame)
        RwFrameForAllObjects(frame, ClearAtomicFlagCB, (void*)0x1000);
}

CBaseModelInfo* GetAtomicModelInfo(RpAtomic* atomic); // 0x7668f0 the atomic's model info
int GetAtomicModel(void* atomic);       // 0x7668d0 (-1 none)
// atomic callback: the first upgrade atomic (flag 0x800) whose model's kind (+0x12 bits 10-14) is data's

// 0x70d270
bool CVehicle::SetVehicleUpgradeFlags(unsigned model, int slot, int* replaced) {
    unsigned& flags = this->m_nHandlingFlags;
    if (slot == 16) {
        if (flags & 0x20000)
            *replaced = model;
        flags |= 0x20000;
        this->m_vecMoveSpeed.z = 0.0f;
        m_restFrames = 0;
        return true;
    }
    if (slot == 17) {
        if (m_vehicleAudio.m_AuSettings.RadioType || (m_vehicleLowerFlagBytes[2] & 0x10)) {
            *replaced = model;
            return true;
        }
        unsigned char& setting = this->m_vehicleAudio.m_AuSettings.BassSetting;
        if (setting != 1) {
            if (setting == 0)
                setting = 1;
            else if (setting == 2)
                setting = 0;
            AudioEngine.SetRadioBassSetting(setting, this->m_vehicleAudio.m_AuSettings.BassFactor);
            m_vehicleLowerFlagBytes[2] |= 0x10;
        }
        return true;
    }
    if (slot == 15 && this->m_nVehicleType == 0) {
        int charge = 2;
        if (model == gModel_93fff0)
            charge = 5;
        else if (model == gModel_93fff4)
            charge = 10;
        if (flags & 0x80000)
            *replaced = gModel_93ffec;
        ((CAutomobile*)this)->NitrousControl(charge);
        CVehicleStructure* modelData = ((CVehicleModelInfo*)gModelInfos[this->m_modelIndex])->m_pVehicleStruct;
        if (modelData->upgrades[15].parent < 0)
            return true;
    }
    return false;
}

// 0x70d520
RpAtomic* Func_70d520(RpAtomic* atomic, void* data) {
    FindUpgradeAtomicData* f = (FindUpgradeAtomicData*)data;
    if ((GetAtomicFlags(atomic) & 0x800) && (unsigned)f->kind == (GetAtomicModelInfo(atomic)->m_nFlags >> 10 & 0x1f)) {
        f->found = atomic;
        return 0;
    }
    return atomic;
}

// 0x70d600
RwObject* CloneAtomicOntoFrame_70d600(RwObject* object, void* frame) {
    if (object->type == 1) {
        void* clone = RpAtomicClone((RpAtomic *)object);
        RpClumpAddAtomic(g_cb9228, (RpAtomic *)clone);
        RpAtomicSetFrame((RpAtomic *)clone, (RwFrame *)frame);
    }
    return object;
}

// frame-object callback: the first atomic (type 1) that is not an upgrade and has a model
// 0x70d640
RwObject* Func_70d640(RwObject* obj, void* data) {
    if (obj->type == 1 && !(GetAtomicFlags((RpAtomic*)obj) & 0x800) && GetAtomicModel(obj) != -1) {
        ((FindUpgradeAtomicData*)data)->found = obj;
        return 0;
    }
    return obj;
}

// atomic callback: removes and destroys atomics that have a model info (dropping its reference)
// 0x70d680
RpAtomic* Func_70d680(RpAtomic* atomic, void*) {
    CBaseModelInfo* mi = GetAtomicModelInfo(atomic);
    if (mi) {
        RpClumpRemoveAtomic(atomic->clump, atomic);
        RpAtomicDestroy(atomic);
        mi->RemoveRef();
    }
    return atomic;
}

void SetUpgradeAtomicFlags(RpAtomic* atomic, unsigned flags);                                // 0x766920
void AddUpgradeAtomicFlags(RpAtomic* atomic, unsigned short flags);                          // 0x766940
RpMaterial* HasAlphaMaterialCB_4d1a40(RpMaterial* mat, void* data);                                  // 0x4d1a40
void SetAtomicRenderCB(RpAtomic* atomic, RpAtomicCallBackRender cb);                                           // 0x766fb0
RpAtomic* RenderVehicleHiDetail_7679e0(RpAtomic* atomic);                                                     // 0x7679e0
RpAtomic* RenderVehicleHiDetailAlpha_7685e0(RpAtomic* atomic);                                                // 0x7685e0
RpAtomic* Func_4d2be0(RpAtomic* atomic, int);                                                        // 0x4d2be0 (second argument: callers push 0, never read)
bool ReplaceClumpPlates_732d20(RwObject* clump, void* material, unsigned char type);         // 0x732d20
char gCreatingDamaged; // 0xb12810

// 0x70c730
bool CVehicle::CarHasRoof() {
    CVehicle* vehicle = this;
    const unsigned modelFlags = vehicle->m_pHandling->m_nModelFlags;
    if ((modelFlags & 0x800) &&(char)vehicle->m_anExtras[0] && (char)vehicle->m_anExtras[1])
        return false;
    return true;
}

// 0x70c800
RwObject* SetUpgradeObjectVisibility_70c(RwObject* object, void* variant) {
    if (GetAtomicFlags((RpAtomic*)object) & 3) {
        bool visible = (GetAtomicFlags((RpAtomic*)object) & 3) == (uintptr_t)variant;
        object->flags = visible ? 4 : 0;
    }
    return object;
}

// 0x70c840
RwFrame* SetUpgradeFrameVisibility_70c(RwFrame* frame, void* variant) {
    RwFrameForAllObjects(frame, SetUpgradeObjectVisibility_70c, variant);
    RwFrameForAllChildren(frame, SetUpgradeFrameVisibility_70c, variant);
    return frame;
}

// 0x70c870
void CVehicle::SetComponentVisibility(void* frame, int variant) {
    if (frame) {
        if (variant == 2)
            m_vehicleFlagBytes[2] |= 1;
        RwFrameForAllObjects((RwFrame *)frame, SetUpgradeObjectVisibility_70c, (void*)(intptr_t)variant);
        RwFrameForAllChildren((RwFrame *)frame, SetUpgradeFrameVisibility_70c, (void*)(intptr_t)variant);
    }
}

// 0x70d4a0
RpAtomic* RemoveUpgradeAtSlot_70d(RpAtomic* object, void* slot) {
    if (GetAtomicFlags(object) & 0x800) {
        CBaseModelInfo* model = GetAtomicModelInfo(object);
        unsigned short flags = model->m_nFlags;
        if ((uintptr_t)slot == ((flags >> 10) & 0x1f) && !(flags & 0x100)) {
            CBaseModelInfo* reference = GetAtomicModelInfo(object);
            RwFrame* frame = object->parent;
            RpClumpRemoveAtomic(object->clump, object);
            RpAtomicDestroy(object);
            RwFrameDestroy(frame);
            if (reference)
                reference->RemoveRef();
        }
    }
    return object;
}

// 0x70d560
RwObject* RemoveUpgradeAtomic_70d(RwObject* object, void* data) {
    RpAtomic* atomic = (RpAtomic*)object;
    if (object->type == 1) {
        unsigned* flags = (unsigned*)data;
        *flags = GetAtomicFlags(atomic);
        if (!(*flags & 0x800)) {
            CBaseModelInfo* model = GetAtomicModelInfo(atomic);
            RwFrame* frame = atomic->parent;
            RpClumpRemoveAtomic(atomic->clump, atomic);
            RpAtomicDestroy(atomic);
            if (GetFrameHierarchyId(frame) == 0)
                RwFrameDestroy(frame);
            if (model)
                model->RemoveRef();
        }
    }
    return object;
}

// 0x70d5d0
RwFrame* RemoveUpgradeFrame_70d(RwFrame* frame, void* data) {
    RwFrameForAllObjects(frame, RemoveUpgradeAtomic_70d, data);
    RwFrameForAllChildren(frame, RemoveUpgradeFrame_70d, data);
    return frame;
}

static RwObject* CreateUpgradeAtomic_70d(CBaseModelInfo* model) {
    return model->CreateInstance(); // vtable slot 0x2c
}

static void SetUpgradeRender_70d(RpAtomic* atomic, bool alphaFlag) {
    char alpha = 0;
    RpGeometry* geometry = atomic->geometry;
    RpGeometryForAllMaterials(geometry, HasAlphaMaterialCB_4d1a40, &alpha);
    if (alpha) {
        SetAtomicRenderCB(atomic, RenderVehicleHiDetailAlpha_7685e0);
        if (alphaFlag)
            AddUpgradeAtomicFlags(atomic, 0x40);
    } else {
        SetAtomicRenderCB(atomic, RenderVehicleHiDetail_7679e0);
    }
    Func_4d2be0(atomic, 0);
}

// 0x70d6c0
RpAtomic* CVehicle::CreateUpgradeAtomic(CBaseModelInfo* model, CVehicleStructure::Upgrade* attachment, RwFrame* parent, bool damaged) {
    if (damaged)
        gCreatingDamaged = 1;
    RpAtomic* atomic = (RpAtomic*)CreateUpgradeAtomic_70d(model);
    RwFrame* frame = atomic->parent;
    RwMatrix* mat = &frame->modelling;
    attachment->rotation.Get(mat);
    *&mat->pos = attachment->position;
    RwMatrixUpdate(mat);
    RpClumpAddAtomic((RpClump *)this->m_rwObject, atomic);
    RwFrameAddChild(parent, frame);
    model->AddRef();
    if (!damaged)
        SetUpgradeAtomicFlags(atomic, 1);
    else
        SetUpgradeAtomicFlags(atomic, 2);
    AddUpgradeAtomicFlags(atomic, 0x800);
    AddUpgradeAtomicFlags(atomic, 0x400);
    SetUpgradeRender_70d(atomic, true);
    gCreatingDamaged = 0;
    return atomic;
}

// 0x70d7d0
void CVehicle::RemoveUpgrade(int slot) {
    RpClumpForAllAtomics((RpClump *)m_rwObject, RemoveUpgradeAtSlot_70d, (void*)(intptr_t)slot);
}

// 0x70d8a0
RpAtomic* CVehicle::CreateReplacementAtomic(CBaseModelInfo* model, RwFrame* parent, unsigned flags, bool damaged, bool keepFrame) {
    if (damaged)
        gCreatingDamaged = 1;
    RpAtomic* atomic = (RpAtomic*)CreateUpgradeAtomic_70d(model);
    model->AddRef();
    RwFrame* frame = atomic->parent;
    RpClumpAddAtomic((RpClump *)this->m_rwObject, atomic);
    if (keepFrame) {
        RwMatrix* matrix = &frame->modelling;
        matrix->flags |= 0x20003;
        matrix->right.x = matrix->up.y = matrix->at.z = 1.0f;
        matrix->up.z = matrix->at.x = matrix->at.y = matrix->right.y = matrix->right.z = matrix->up.x = 0.0f;
        matrix->pos.x = matrix->pos.y = matrix->pos.z = 0.0f;
        RwMatrixUpdate(matrix);
        SetFrameHierarchyId(frame, 0);
        RwFrameAddChild(parent, frame);
    } else {
        RpAtomicSetFrame(atomic, parent);
        RwFrameDestroy(frame);
    }
    SetUpgradeAtomicFlags(atomic, flags & ~3u);
    if (damaged)
        AddUpgradeAtomicFlags(atomic, 2);
    else
        AddUpgradeAtomicFlags(atomic, 1);
    SetUpgradeRender_70d(atomic, false);
    gCreatingDamaged = 0;
    return atomic;
}

// 0x70d9c0
void CVehicle::AddReplacementUpgrade(int model, int node) {
    CVehicle* vehicle = this;
    RwFrame* parent = GetFrameById(this->m_rwObject, node);
    unsigned flags = 0;
    RwFrameForAllObjects(parent, RemoveUpgradeAtomic_70d, &flags);
    RwFrameForAllChildren(parent, RemoveUpgradeFrame_70d, &flags);
    CBaseModelInfo* modelInfo = gModelInfos[model];
    unsigned copy = flags;
    RpAtomic* atomic = (RpAtomic*)modelInfo->CreateInstance();
    modelInfo->AddRef();
    RwFrame* oldFrame;
    oldFrame = atomic->parent;
    RpClumpAddAtomic((RpClump *)this->m_rwObject, atomic);
    RpAtomicSetFrame(atomic, parent);
    RwFrameDestroy(oldFrame);
    SetUpgradeAtomicFlags(atomic, copy & 0xfffffffc);
    AddUpgradeAtomicFlags(atomic, 1);
    unsigned char alpha = 0;
    RpGeometryForAllMaterials(atomic->geometry, HasAlphaMaterialCB_4d1a40, &alpha);
    SetAtomicRenderCB(atomic, alpha ? RenderVehicleHiDetailAlpha_7685e0 : RenderVehicleHiDetail_7679e0);
    Func_4d2be0(atomic, 0);
    gCreatingDamaged = 0;
    if (node == 19) {
        if (vehicle->m_pHandling->m_nModelFlags & 0x2000) {
            RpAtomic* atomic2 = CreateReplacementAtomic(modelInfo, parent, flags, false, true);
            RwFrame* frame = atomic2->parent;
            frame->modelling.pos.x = (float)(parent->modelling.pos.x * -2.0);
            RwMatrixUpdate(&frame->modelling);
        }
    } else if (node == 12 || node == 13) {
        CVehicleModelInfo* vehicleModel = (CVehicleModelInfo*)gModelInfos[this->m_modelIndex];
        ReplaceClumpPlates_732d20(this->m_rwObject, vehicleModel->m_pPlateMaterial, (unsigned char)(char)vehicleModel->m_nPlateType);
    }
    if (modelInfo->AsDamageAtomicModelInfoPtr()) {
        model = (int)flags;
        gCreatingDamaged = 1;
        atomic = (RpAtomic*)modelInfo->CreateInstance();
        modelInfo->AddRef();
        oldFrame = atomic->parent;
        RpClumpAddAtomic((RpClump *)this->m_rwObject, atomic);
        RpAtomicSetFrame(atomic, parent);
        RwFrameDestroy(oldFrame);
        SetUpgradeAtomicFlags(atomic, model & 0xfffffffc);
        AddUpgradeAtomicFlags(atomic, 2);
        alpha = 0;
        RpGeometryForAllMaterials(atomic->geometry, HasAlphaMaterialCB_4d1a40, &alpha);
        SetAtomicRenderCB(atomic, alpha ? RenderVehicleHiDetailAlpha_7685e0 : RenderVehicleHiDetail_7679e0);
        Func_4d2be0(atomic, 0);
        gCreatingDamaged = 0;
        if (parent) {
            RwFrameForAllObjects(parent, SetUpgradeObjectVisibility_70c, (void*)1);
            RwFrameForAllChildren(parent, SetUpgradeFrameVisibility_70c, (void*)1);
        }
    }
}

// 0x719c90
void CVehicle::AddUpgrade(int model, int node) {
    CBaseModelInfo* upgradeModel = gModelInfos[model];
    CVehicleModelInfo* vehicleModel = (CVehicleModelInfo*)gModelInfos[this->m_modelIndex];
    CVehicleStructure* modelData = vehicleModel->m_pVehicleStruct;
    CVehicleStructure::Upgrade* attachment = &modelData->upgrades[node];
    RwObject* clump = this->m_rwObject;
    RwFrame* parent = GetFrameById(((void*)clump), attachment->parent);
    RpClumpForAllAtomics((RpClump *)clump, RemoveUpgradeAtSlot_70d, (void*)(intptr_t)node);
    CreateUpgradeAtomic(upgradeModel, attachment, parent, false);
    if (attachment->parent != 1) {
        CVehicleStructure::Upgrade* alternate = 0;
        switch (node) {
            case 0: alternate = &modelData->upgrades[3]; break;  // +0x114
            case 1: alternate = &modelData->upgrades[4]; break;  // +0x134
            case 2: alternate = &modelData->upgrades[5]; break;  // +0x154
            case 6: alternate = &modelData->upgrades[7]; break;  // +0x194
            case 12: alternate = &modelData->upgrades[13]; break; // +0x254
        }
        if (alternate && alternate->parent != -1)
            attachment = alternate;
        CreateUpgradeAtomic(upgradeModel, attachment, parent, true);
        if (parent) {
            RwFrameForAllObjects(parent, SetUpgradeObjectVisibility_70c, (void*)1);
            RwFrameForAllChildren(parent, SetUpgradeFrameVisibility_70c, (void*)1);
        }
        vehicleModel = (CVehicleModelInfo*)gModelInfos[this->m_modelIndex];
        ReplaceClumpPlates_732d20(this->m_rwObject, vehicleModel->m_pPlateMaterial,
                                  (unsigned char)(char)vehicleModel->m_nPlateType);
    }
}

// the point 1 m beyond the col box's max y (front; 0x719e60: 1 m before min y, the rear) on the
// centre line, in the world, into the CVector at a0; only with a1 set
// 0x719df0
bool CVehicle::GetTowHitchPos(CVector* out, bool a1, CVehicle*) {
    if (a1) {
        CVector r;
        out->x = 0.0f;
        out->y = (float)(gModelInfos[m_modelIndex]->m_pColModel->m_vecMax.y + 1.0);
        out->z = 0.0f;
        auto matrix = m_matrix;
        *out = *MultiplyMatrixWithVector(&r, (CMatrix*)matrix, out);
        return true;
    }
    return false;
}

// 0x719e60
bool CVehicle::GetTowBarPos(CVector* out, bool a1, CVehicle*) {
    if (a1) {
        CVector r;
        out->x = 0.0f;
        out->y = (float)(gModelInfos[m_modelIndex]->m_pColModel->m_vecMin.y - 1.0);
        out->z = 0.0f;
        auto matrix = m_matrix;
        *out = *MultiplyMatrixWithVector(&r, (CMatrix*)matrix, out);
        return true;
    }
    return false;
}

// the model of the vehicle's upgrade of a kind (an upgrade atomic, else for kinds 15 / 16 / 17 a model
// fitted by handling / vehicle flags); -1 none
// 0x70d7f0
int CVehicle::GetUpgrade(int kind) {
    FindUpgradeAtomicData f = {kind, 0};
    RpClumpForAllAtomics((RpClump *)this->m_rwObject, Func_70d520, &f);
    if (f.found)
        return GetAtomicModel(f.found);
    switch (kind) {
        case 0xf:
            if (this->m_nHandlingFlags & 0x80000)
                return gModel_93ffec;
            break;
        case 0x10:
            if (this->m_nHandlingFlags & 0x20000)
                return gModel;
            break;
        case 0x11:
            if (m_vehicleLowerFlagBytes[2] & 0x10)
                return gModel_93fffc;
            break;
    }
    return -1;
}

// the model of the (non-upgrade) atomic on the vehicle's frame with id kind; -1 none
// 0x70dc60
int CVehicle::GetReplacementUpgrade(int kind) {
    RwFrame* frame = GetFrameById(this->m_rwObject, kind);
    FindUpgradeAtomicData f;
    f.kind = kind;
    f.found = 0;
    RwFrameForAllObjects(frame, Func_70d640, &f);
    if (f.found)
        return GetAtomicModel(f.found);
    return -1;
}

// such atomics removed from the clump; the 15 shorts at +0x43a set to -1
// 0x70dcb0
void CVehicle::RemoveAllUpgrades() {
    RpClumpForAllAtomics((RpClump *)this->m_rwObject, Func_70d680, 0);
    for (int i = 0; i < 15; i++)
        m_anUpgrades[i] = -1;
}

// 0x70dd10
int CVehicle::FindFreeSeat_70dd10() {
    int type = this->m_nVehicleSubType;
    int seats = 0;
    if (type == 0)
        seats = 6;
    else if (type == 9 || type == 10 || type == 2)
        seats = 2;
    for (int i = 0; i < seats; ++i)
        if (!(field_51b & (unsigned char)(1 << i)))
            return i;
    return -1;
}

// 0x70dd60
void CVehicle::Func_70dd60(int index, bool enable) {
    unsigned char& flags = field_51b;
    unsigned char mask = (unsigned char)(1 << index);
    if (enable)
        flags |= mask;
    else
        flags ^= mask;
}

// 0x70dd90
void CVehicle::SetRopeType(unsigned char value) {
    m_ropeType = value;
}

// 0x70e020
void CVehicle::PreRenderOccupants() {
    if (m_driver && m_driver->m_pedState == 0x32)
        m_driver->DoPreRender();
    CPed** occupant = &m_passengers[0];
    for (int count = 0; count < 8; ++count, ++occupant) {
        if (*occupant && (*occupant)->m_pedState == 0x32)
            (*occupant)->DoPreRender();
    }
}

// 0x70dfb0
float CVehicle::FindWheelWidth(int) { return 0.25f; }

// 0x70dfc0
void CVehicle::RenderDriverAndPassengers() {
    if (m_driver && m_driver->m_pedState == 50)
        m_driver->Render();
    for (int i = 0; i < 8; i++) {
        if (m_passengers[i] && m_passengers[i]->m_pedState == 50)
            m_passengers[i]->Render();
    }
}

// 0x70e070
float CVehicle::GetPlaneGunsAutoAimAngle() {
    switch (m_modelIndex) {
        case 425: return 25.0f;
        case 447: return 10.0f;
        case 476: return 15.0f;
        case 487: return 15.0f;
        case 497: return 15.0f;
        case 520: return 15.0f;
        case 548: return 15.0f;
        case 576: return 15.0f;
        case 564: return 20.0f;
        case 464: return 30.0f;
        default: return 0.0f;
    }
}

// name: Android CVehicle::GetPlaneNumGuns()
// 0x70e170 target: ?GetPlaneNumGuns@CVehicle@@QAEHXZ
__declspec(noinline) int CVehicle::GetPlaneNumGuns() {
    switch (m_modelIndex) {
        case 425: return 1;
        case 447: return 1;
        case 464: return 1;
        case 476: return 6;
        case 487: return 1;
        case 497: return 1;
        case 520: return 2;
        case 548: return 1;
        case 576: return 2;
        default: return 0;
    }
}

// whether the model has a non-zero dummy position (+0x5c record: boats at +0, others at +0x30); never
// for subclass 0xb, trains with +0x5c0, or flag 0x80 at +0x42c
// 0x70f710
bool CVehicle::Func_70f710() {
    int t = this->m_nVehicleSubType;
    if (t == 0xb)
        return false;
    if (t == 6 && ((CTrain*)this)->m_nTrackId)
        return false;
    if (m_vehicleLowerFlagBytes[0] & 0x80)
        return false;
    CVehicleModelInfo* mi = (CVehicleModelInfo*)gModelInfos[this->m_modelIndex];
    CVector* p = mi->m_pVehicleStruct->m_avDummyPos;
    if (mi->m_nVehicleType != 5)
        p += 4; // +0x30
    CVector d = *p;
    float l = d.y * d.y + d.x * d.x + d.z * d.z;
    return l > 0.0f;
}

// 0x70f9f0
float CVehicle::GetDooorAngleOpenRatio(int a0) { return 0.0f; }

extern unsigned char gClockHours;             // 0xbfd4c7
extern unsigned char gClockMinutes;           // 0xbfd4c6
extern float gWeatherA;                       // 0xd0d050
extern float gWetRoads; // 0xd0d058
extern char g_c98fcc;                         // 0xc98fcc
bool WheelEffectsInterior();                  // 0x7608d0

// 0x70f900
bool CVehicle::Func_70f900() {
    bool lights = false;
    if (gClockHours > 20 ||
        (gClockHours > 19 && gClockMinutes > (this->m_randomSeed & 63)) ||
        gClockHours < 6 ||
        (gClockHours < 7 && gClockMinutes < (this->m_randomSeed & 63)) ||
        this->m_randomSeed / 50000.0 < gWeatherA ||
        this->m_randomSeed / 50000.0 < gWetRoads)
        lights = true;
    if (this->m_fContactSurfaceBrightness < (double)0.05f && WheelEffectsInterior())
        lights = true;
    if (lights) {
        CPed* driver = this->m_driver;
        if (driver && driver->m_pedType >= 7 && driver->m_pedType <= 16 &&
            (driver->m_randomSeed & 1) && g_c98fcc)
            return false;
    }
    return lights;
}

// 0x70fa00
void CVehicle::ProcessOpenDoor(CPed* ped, int component, int group, int animation, float progress) {
    int door; // sic: only components 8-11 set it
    switch (component) {
        case 10: door = 2; break;
        case 11: door = 4; break;
        case 8: door = 3; break;
        case 9: door = 5; break;
    }
    if (IsDoorMissing(door))
        return;

    // sic: for groups the inner switches do not list, the original reads these uninitialised
    float start, end, closeStart, closeEnd, amount;
    switch (animation) {
        case 0x163:
        case 0x164:
        case 0x165:
        case 0x166:
            {
                CVehicleAnimGroup* g = &gVehicleAnimGroups[m_pHandling->m_nAnimGroup];
                start = g->m_processDoorStartTimes[0];
                end = g->m_processDoorStopTimes[0];
            }
            if (progress > start && progress < end) {
                float duration = end - start;
                amount = (progress - start) / duration;
                if (GetDooorAngleOpenRatio(door) < amount)
                    OpenDoor(ped, component, door, amount, true);
            } else if (progress > end) {
                OpenDoor(ped, component, door, 1.0f, true);
            } else if (progress < start) {
                OpenDoor(ped, component, door, 0.0f, false);
            }
            break;
        case 0x16f:
        case 0x170:
        case 0x171:
        case 0x172:
            {
                CVehicleAnimGroup* g = &gVehicleAnimGroups[m_pHandling->m_nAnimGroup];
                closeStart = g->m_processDoorStartTimes[1];
                closeEnd = g->m_processDoorStopTimes[1];
            }
            if (progress > closeStart && progress < closeEnd) {
                float duration = closeEnd - closeStart;
                amount = 1.0f - (progress - closeStart) / duration;
                if (GetDooorAngleOpenRatio(door) > amount)
                    OpenDoor(ped, component, door, amount, true);
            } else if (progress > closeEnd) {
                OpenDoor(ped, component, door, 0.0f, true);
            } else if (progress < closeStart) {
                OpenDoor(ped, component, door, 1.0f, true);
            }
            return; // not break: only so the shared "progress < closeStart" block is laid out in case 0x17c, as in the original
        case 0x175:
        case 0x176:
        case 0x177:
        case 0x178:
            {
                CVehicleAnimGroup* g = &gVehicleAnimGroups[m_pHandling->m_nAnimGroup];
                start = g->m_processDoorStartTimes[2];
                end = g->m_processDoorStopTimes[2];
            }
            if (progress > start && progress < end) {
                float duration = end - start;
                amount = (progress - start) / duration;
                if (GetDooorAngleOpenRatio(door) < amount)
                    OpenDoor(ped, component, door, amount, true);
            } else if (progress > end) {
                OpenDoor(ped, component, door, 1.0f, true);
            } else if (progress < start) {
                OpenDoor(ped, component, door, 0.0f, true);
            }
            break;
        case 0x17a:
        case 0x17b:
            if (progress > (double)0.1f && progress < (double)0.4f) {
                OpenDoor(ped, component, door, (float)((progress - (double)0.1f) / (double)0.3f), true);
            } else if (progress > (double)0.4f) {
                OpenDoor(ped, component, door, 1.0f, true);
            } else if (progress < (double)0.1f) {
                OpenDoor(ped, component, door, 0.0f, true);
            }
            break;
        case 0x17c:
        case 0x17d:
        case 0x17e:
        case 0x17f:
            {
                CVehicleAnimGroup* g = &gVehicleAnimGroups[m_pHandling->m_nAnimGroup];
                closeStart = g->m_processDoorStartTimes[3];
                closeEnd = g->m_processDoorStopTimes[3];
            }
            if (progress > closeStart && progress < closeEnd) {
                float duration = closeEnd - closeStart;
                amount = 1.0f - (progress - closeStart) / duration;
                OpenDoor(ped, component, door, amount, true);
            } else if (progress > closeEnd) {
                OpenDoor(ped, component, door, 0.0f, true);
            } else if (progress < closeStart) {
                OpenDoor(ped, component, door, 1.0f, true);
            }
            break;
        case 0x16c:
        case 0x16d:
        case 0x16e:
            switch (group) {
                case 0x58:
                case 0x59:
                case 0x5a:
                case 0x67:
                case 0x68:
                case 0x6b:
                case 0x6c:
                case 0x6e:
                case 0x71:
                    OpenDoor(ped, component, door, 1.0f, true);
                    break;
            }
            break;
        case 0x180:
        case 0x181:
            switch (group) {
                case 0x58:
                case 0x59:
                case 0x5a:
                case 0x66:
                case 0x67:
                case 0x6b:
                case 0x6c:
                case 0x6e:
                case 0x71:
                    start = 0.01f;
                    end = 0.1f;
                    break;
            }
            if (progress > start && progress < end) {
                float duration = end - start;
                amount = (progress - start) / duration;
                if (GetDooorAngleOpenRatio(door) < amount)
                    OpenDoor(ped, component, door, amount, true);
            } else if (progress > end) {
                OpenDoor(ped, component, door, 1.0f, true);
            } else if (progress < start) {
                OpenDoor(ped, component, door, 0.0f, true);
            }
            break;
        case 0x182:
            switch (group) {
                case 0x58:
                case 0x59:
                case 0x5a:
                case 0x66:
                case 0x67:
                case 0x6b:
                case 0x6c:
                case 0x6e:
                case 0x71:
                    start = 0.05f;
                    end = 0.2f;
                    closeStart = 0.3f;
                    closeEnd = 0.475f;
                    break;
            }
            if (progress < closeStart && start < progress) {
                float duration = end - start;
                amount = (progress - start) / duration;
                if (GetDooorAngleOpenRatio(door) < amount)
                    OpenDoor(ped, component, door, amount, true);
            } else if (closeStart < progress && progress < closeEnd) {
                float duration = closeEnd - closeStart;
                amount = 1.0f - (progress - closeStart) / duration;
                if (GetDooorAngleOpenRatio(door) > amount)
                    OpenDoor(ped, component, door, amount, true);
            } else if (progress > closeEnd) {
                OpenDoor(ped, component, door, 0.0f, true);
            }
            break;
        case 0x183:
        case 0x184:
            if (progress > (double)0.1f && progress < (double)0.4f) {
                OpenDoor(ped, component, door, (float)((progress - (double)0.1f) / (double)0.3f), true);
            } else if (progress > (double)0.4f) {
                OpenDoor(ped, component, door, 1.0f, true);
            } else if (progress < (double)0.1f) {
                OpenDoor(ped, component, door, 0.0f, true);
            }
            break;
    }
}

void UpdateCarCount(CVehicle* vehicle, char remove); // 0x4257d0

// 0x70ff60
bool CVehicle::CanPedLeanOut(CPed* ped) {
    CVehicle* vehicle = this;
    int animGroup = vehicle->m_pHandling->m_nAnimGroup + 88;
    if (animGroup == 101)
        return ped == this->m_passengers[0] || ped == this->m_driver;
    if (animGroup == 102 || animGroup == 103 || animGroup == 104 || animGroup == 105 || animGroup == 106)
        return false;
    int type = this->m_nVehicleSubType;
    if (type == 3 || type == 4 || type == 6 || type == 5)
        return false;
    return true;
}

// 0x70ffe0
void CVehicle::SetVehicleCreatedBy(int createdBy) {
    CVehicle* vehicle = this;
    unsigned char& current = this->m_nCreatedBy;
    if (current != createdBy) {
        UpdateCarCount(vehicle, 1);
        current = (unsigned char)createdBy;
        UpdateCarCount(vehicle, 0);
    }
}

// 0x710090
CAutoPilot::CAutoPilot() {
    m_currentAddress.m_wAreaId = -1;
    m_startingRouteNode.m_wAreaId = -1;
    m_endingRouteNode.m_wAreaId = -1;
    m_nCurrentPathNodeInfo = -1;
    m_nNextPathNodeInfo = -1;
    m_nPreviousPathNodeInfo = -1;
    for (int i = 0; i < 8; i++)
        m_aPathFindNodesInfo[i].m_wAreaId = -1;
    m_speed = 10.0f;
    bHonkAtCar = 0;
    bHonkAtPed = 0;
    field_c = 0;
    field_10 = 1000;
    field_25 = 1;
    field_26 = 1;
    m_nCurrentLane = 0;
    m_nNextLane = 0;
    m_nCarDrivingStyle = 0;
    m_nCarMission = 0;
    m_nTempAction = 0;
    m_nCruiseSpeed = 10;
    m_nPathFindNodesCount = 0;
    m_TargetEntity = 0;
    m_SpeedMult = 1.0f;
    bIsStopped = 0;
    bIsParked = 0;
    m_nTimeToStartMission = m_nTimeSwitchedToRealPhysics = gTimeMs;
    field_41 = 0;
    m_LastUpdateTimeMs = 0;
    m_ucTempActionMode = 0;
    m_ucCarMissionModeCounter = 0;
    m_ucHeliSpeedMult = 0;
    field_4a = 0;
    m_nStraightLineDistance = 20;
    m_ucCarFollowDist = 10;
    m_ucHeliTargetDist2 = 10;
    m_vehicleRecordingId = -1;
    m_bPlaneDogfightSomething = 0;
    bStayInFastLane = 0;
    bStayInSlowLane = 0;
    bDoTargetCatchupCheck = 0;
    bCantGoAgainstTraffic = 0;
    bHeliFollowTarget = 0;
    m_fMaxTrafficSpeed = 0.0f;
    field_50 = (rand() & 7) + 2;
    m_ObstructingEntity = 0;
}

// a lerp whose constant endpoints survive into the x87 code (see CVehicle::CVehicle)
static __forceinline float LerpUnfolded_710170(float a, float b, float t) { return (b - a) * t + a; }

// member objects m_vehicleAudio (+0x138, the implicit ctor 0x501e80) and +0x390 (0x710090), then the fields (layout by offset)
// 0x710170
CVehicle::CVehicle(unsigned char createdBy) : CPhysical() {
    CVehicle* v = this;
    // m_autoPilot at +0x390 is a member object: its constructor runs here implicitly
    // (the original calls 0x710090 once, right after the audio entity at 0x501e80)
    this->m_fRawSteerAngle = 0.0f;
    this->m_steerAngle = 0.0f;
    v->m_flags |= 0x200000;
    this->m_f2ndSteerAngle = 0.0f;
    m_vehicleLowerFlagBytes[0] &= 0xf8;
    this->m_gearChangeTime = 0.0f;
    this->m_fWheelSpinForAudio = 0.0f;
    m_currentGear = 1;
    v->m_typeStatus = ((char)v->m_typeStatus & 0xfa) | 2;
    m_nCreatedBy = createdBy;
    this->m_nForcedRandomRouteSeed = 0;
    v->m_nVehicleUpperFlags = 0x2000b0;
    // the original keeps (b - a) * t + a unfolded (fld1/fldz/fsub/fxch/fmul/faddp): the same arithmetic
    // written inline with literals is folded by the front end, so it comes from an inlined helper
    float r = (float)(rand() / 32767.0);
    r = LerpUnfolded_710170(0.0f, 1.0f, r);
    int b = r < 0.0f;
    m_vehicleLowerFlagBytes[3] &= 0xf0;
    m_vehicleLowerFlagBytes[0] = (unsigned char)((b & 1) << 3) | (m_vehicleLowerFlagBytes[0] & 7);
    this->m_vehicleLowerFlagBytes[1] = 0x50;
    this->m_vehicleLowerFlagBytes[2] = 0x64;
    UpdateCarCount(this, 0);
    this->m_fHealth = 1000.0f;
    this->m_nExtendedRemovalRange = 0;
    this->m_driver = 0;
    this->m_nNumPassengers = 0;
    this->m_nNumGettingIn = 0;
    this->m_nGettingInFlags = 0;
    this->m_nGettingOutFlags = 0;
    m_nMaxPassengers = 8;
    for (int i = 0; i < (unsigned char)(char)v->m_nMaxPassengers; i++)
        m_passengers[i] = 0;
    m_bombFlags &= 0xe0;
    field_4a9 &= 0xf0;
    this->m_fVehicleRearGroundZ = 0.0f;
    v->m_physicalFlags |= 0x10000000;
    this->m_fVehicleFrontGroundZ = 0.0f; // the float 0.0f (bits 0)
    (*(int*)&this->m_nCopsInCarTimer) = 0; // int store (sic): it also clears m_wBombTimer at +0x4de
    this->m_pWhoDetonatedMe = 0;
    field_4ac = 0;
    this->m_nTimeWhenBlowedUp = 0;
    this->m_pFire = 0;
    this->m_nGunFiringTime = 0;
    field_4aa = 0;
    this->m_hornTimer = 0;
    this->m_nHornPattern = 0;
    this->m_nCarHornTimer = 0;
    field_4ec = 0;
    this->m_pTowingVehicle = 0;
    this->m_pVehicleBeingTowed = 0;
    this->m_pWhoInstalledBombOnMe = 0;
    this->m_nTimeTillWeNeedThisCar = 0;
    this->m_nDoorLock = 1;
    this->m_nProjectileWeaponFiringTime = 0;
    this->m_nAdditionalProjectileWeaponFiringTime = 0;
    this->m_nTimeForMinigunFiring = 0;
    this->m_pLastDamageEntity = 0;
    this->m_pEntityWeAreOn = 0;
    this->field_511 = 0;
    this->field_512 = 0;
    v->m_comedyControlState = 0;
    m_FrontCollPoly.valid = 0;
    m_RearCollPoly.valid = 0;
    v->m_pHandling = 0;
    this->m_nHandlingFlags = 0;
    this->m_autoPilot.m_nCarMission = 0;
    this->m_autoPilot.m_nTempAction = 0;
    m_nLastWeaponDamageType = (char)0xff;
    m_vehicleSpecialColIndex = (char)0xff;
    this->m_nAlarmState = 0;
    m_vehicleLowerFlagBytes[0] &= 0x9f;
    m_autoPilot.m_nCarCtrlFlags &= 0xfb;
    this->m_autoPilot.m_nTimeToStartMission = gTimeMs;
    this->m_nRemapTxd = -1;
    this->m_nPreviousRemapTxd = -1;
    this->m_pRemapTexture = 0;
    this->m_pOverheatParticle = 0;
    this->m_pFireParticle = 0;
    this->m_pDustParticle = 0;
    this->m_pCustomCarPlate = 0;
    for (int i = 0; i < 15; i++)
        (&v->m_anUpgrades[0])[i] = -1;
    m_bombFlags &= 0x9f;
    this->m_fWheelScale = 1.0f;
    this->m_nWindowsOpenFlags = 0;
    this->m_nNitroBoosts = 0;
    field_51b = 0;
    m_nVehicleWeaponInUse = 0;
    this->m_fDirtLevel = (float)(rand() % 15);
    this->m_nCreationTime = gTimeMs;
    *(int*)this->m_anCollisionLighting = 0x48484848; // sic: the original stores the four lighting bytes as one dword
}

// 0x7104f0
void CVehicle::PreRender() {
    if (this->m_nVehicleType != 6)
        this->UpdateFromWheels();
    this->PreRenderOccupants();
    if ((char)gModelInfos[m_modelIndex]->m_n2dfxCount)
        ((CEntity*)this)->ProcessLightsForEntity();
    m_nRenderLightsFlags &= 0xf0;
    float light = (float)(GetLighting(false) * (double)0.4f);
    ((CVehicleModelInfo*)gModelInfos[m_modelIndex])->SetEnvMapCoeff(light);
}

extern RwTexture* g_bc5bb8;                                // 0xbc5bb8
void AddTxdRef(int slot);                           // 0x766060
void RemoveTxdRef_766090(int slot);                 // 0x766090
void* GetFirstTexture(void* dictionary);            // 0x7617b0
void SetupEditableMaterials_710(CVehicle* vehicle); // 0x4d2fe0
void SetupVehicleClumpMaterials_710(RwObject* clump);   // 0x4d2750

// 0x710560
void CVehicle::SetupRender() {
    CBaseModelInfo* model = gModelInfos[this->m_modelIndex];
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0x14, (void*)(intptr_t)1);
    if (this->m_nVehicleType == 0)
        ((CAutomobile*)this)->CustomCarPlate_BeforeRenderingStart((CVehicleModelInfo*)model);
    short& currentTxd = this->m_nPreviousRemapTxd;
    short& pendingTxd = this->m_nRemapTxd;
    void*& texture = this->m_pRemapTexture;
    if (pendingTxd >= 0) {
        if (gStreamingInfo[20000 + pendingTxd].loadState == 1) {
            if (texture) {
                texture = 0;
                RemoveTxdRef_766090(currentTxd);
            }
            currentTxd = pendingTxd;
            pendingTxd = -1;
            AddTxdRef(currentTxd);
            CTxdPool* pool = gTxdPool;
            // The original assumes that a loaded streaming entry has a live TXD slot.
            void** entry = pool->flags[currentTxd].free ? 0 : &pool->objects[currentTxd].txd;
            texture = GetFirstTexture(*entry);
            if (!(m_vehicleLowerFlagBytes[3] & 4))
                m_nPrimaryColor = 1;
        } else {
            RequestModel(pendingTxd + 20000, 8);
        }
    } else {
        m_vehicleLowerFlagBytes[3] &= 0xfb;
    }
    const unsigned char* colours = &m_nPrimaryColor;
    ((CVehicleModelInfo*)model)->SetColours(colours[0], colours[1], colours[2], colours[3]);
    SetupEditableMaterials_710(this);
    g_bc5bb8 = (RwTexture*)texture;
    SetupVehicleClumpMaterials_710(this->m_rwObject);
}

CMatrix* InvertMatrix(CMatrix* m, CMatrix* out);              // 0x5b1b70
CVector* MultiplyMatrixWithVector(CVector* out, CMatrix* m, CVector* v); // 0x5b3320
// which collision handling the pair (this, e) gets: *skip (a2), *skipOther (a3), *a4 (e's flag 4
// at +0x1c), *a5 (no response); a1: e counts as touchable
// 0x7106a0
void CVehicle::GetCollisionFlags(CEntity* a0, bool a1, char* a2, char* a3, char* a4, char* a5) {
    CVehicle* v = this;
    CEntity* e = a0;
    char* p4 = a2;
    char* p5 = a3;
    char* p6 = a4;
    char* p7 = a5;
    if (((char)e->m_typeStatus & 7) == 3 && (((CPed*)e)->m_nSecondPedFlags & 0x80000000) && ((CPed*)e)->m_pVehicle == v) {
        *p4 = 1;
        return;
    }
    if (((v->m_physicalFlags >> 24) & 1) && (unsigned char)(char)v->m_typeStatus >> 3 != 0 && (unsigned char)(char)v->m_typeStatus >> 3 != 8 &&
        e->DoesNotCollideWithFlyers()) {
        *p4 = 1;
        return;
    }
    if (this->m_ignoredCollisionEntity == e || ((CPhysical*)e)->m_ignoredCollisionEntity == v) {
        *p5 = 1;
        v->m_physicalFlags |= 0x1000;
        return;
    }
    if (this->m_attachedTo == e) {
        *p5 = 1;
        return;
    }
    if (((CPhysical*)e)->m_attachedTo == v) {
        *p4 = 1;
        v->m_physicalFlags |= 0x1000;
        return;
    }
    if ((v->m_physicalFlags & 4) && (((CPhysical*)e)->m_physicalFlags & 4)) {
        *p4 = 1;
        return;
    }
    bool mine = (v->m_flags >> 4) & 1;
    if (mine && ((char)e->m_typeStatus & 7) == 2 && (((CPhysical*)e)->m_physicalFlags & 4) && !(((CPhysical*)e)->m_physicalFlags & 8)) {
        *p5 = 1;
        v->m_physicalFlags |= 0x1000;
        return;
    }
    if (((CPhysical*)e)->m_physicalFlags & 0xe0) {
        if (a1) {
            *p5 = 1;
            return;
        }
        if (mine || ((e->m_flags >> 4) & 1))
            *p7 = 1;
        return;
    }
    unsigned char type = (char)e->m_typeStatus & 7;
    if (type == 4) {
        unsigned f = ((CObject*)e)->m_objectFlags;
        if ((f & 0x100) && 0.66f > e->m_matrix->at.z) {
            *p4 = 1;
            ((CObject*)e)->m_ignoredCollisionEntity = v;
        } else if ((unsigned short)e->m_modelIndex >= 0x176 && (unsigned short)e->m_modelIndex <= 0x17d) {
            *p4 = 1;
        } else if (((CObject*)e)->m_objectType == 3 || (f & 0x40) || !e->IsStaticOrWaitingForCollision()) {
            short m = this->m_modelIndex;
            if (m == 0x196 || m == 0x1e6 || m == 0x212) {
                if (mine || ((e->m_flags >> 4) & 1))
                    *p7 = 1;
            } else if (((CObject*)e)->m_damageEffect < 0x14 && this->m_nVehicleType != 9) {
                CColModel* box = e->GetColModel();
                if (1.0f > box->m_vecMax.x && 1.0f > box->m_vecMax.y && 1.0f > box->m_vecMax.z) {
                    CMatrix m;
                    m.m_attached = 0;
                    m.m_ownsAttached = 0;
                    CVector size;
                    size.x = box->m_vecMax.x - box->m_vecMin.x;
                    size.y = box->m_vecMax.y - box->m_vecMin.y;
                    size.z = box->m_vecMax.z - box->m_vecMin.z;
                    CVector t;
                    CVector w = *MultiplyMatrixWithVector(&t, ((CMatrix*)e->m_matrix), &size);
                    CVector* mp = this->m_matrix ? &this->m_matrix->pos : v->m_placement.GetPos();
                    if (w.z < mp->z)
                        *p5 = 1;
                    else {
                        m = *InvertMatrix(this->m_matrix, &m);
                        if (0.0f > MultiplyMatrixWithVector(&t, &m, &w)->z)
                            *p5 = 1;
                    }
                    m.~CMatrix();
                }
            }
        }
        if (*p5 || *p4 || *p7)
            return;
        if ((e->m_flags >> 4) & 1)
            *p6 = 1;
        return;
    }
    short em = e->m_modelIndex, vm = this->m_modelIndex;
    if (em == 0x1b9 || em == 0x234 || em == 0x252 ||
        ((vm == 0x1b9 || vm == 0x234 || vm == 0x252) && (type == 2 || type == 3))) {
        *p5 = 1;
        v->m_physicalFlags |= 0x1000;
        return;
    }
    if (e == this->m_pTowingVehicle || e == this->m_pVehicleBeingTowed) {
        v->m_physicalFlags |= 0x1000;
        *p7 = 1;
        return;
    }
    if ((e->m_flags >> 4) & 1)
        *p6 = 1;
}

extern unsigned char gChosenExtras[2]; // 0xbc5b34 the two chosen extras
int Func_4d2ca0(int id);        // 0x4d2ca0
// model, plate texture, colours from 0xbc5b34/5, +0x488 from the model; flag 0x80 at +0x42c for models
// 441 464 465 501 564; +0x513 1 / 2 / 3 for 476 513 / 511 / 520 576
// 0x710b50
void CVehicle::SetModelIndex(int id) {
    CEntity::SetModelIndex(id);
    this->CustomCarPlate_TextureCreate(gModelInfos[id]);
    m_anExtras[0] = gChosenExtras[0];
    m_anExtras[1] = gChosenExtras[1];
    m_nMaxPassengers = Func_4d2ca0(id);
    switch (m_modelIndex) {
        case 0x1b9:
        case 0x1d0:
        case 0x1d1:
        case 0x1f5:
        case 0x234:
            m_vehicleLowerFlagBytes[0] |= 0x80;
            break;
        default:
            m_vehicleLowerFlagBytes[0] &= 0x7f;
    }
    switch (m_modelIndex) {
        case 0x1dc:
        case 0x201:
            m_nVehicleWeaponInUse = 1;
            return;
        case 0x1ff:
            m_nVehicleWeaponInUse = 2;
            return;
        case 0x208:
        case 0x240:
            m_nVehicleWeaponInUse = 3;
    }
}

// ---- one wheel's friction / drive force (0x710d00); flags 0xcb9458 / 0xcb9459 / 0xcb945a are
// static bools of the original (0xcb9458 only ever set here)
char g_cb9458_710; // 0xcb9458
char g_cb9459_710; // 0xcb9459 (driving: no brake, some thrust)
char g_cb945a_710; // 0xcb945a (braking)
float gWheelSlipK_94ba04 = 0.2f; // 0x94ba04
float gWheelSkidK_94ba00 = 0.3f; // 0x94ba00
float gWheelRandA_94b9f4 = 0.13f; // 0x94b9f4
float gWheelRandMax_94b9f8 = 0.3f; // 0x94b9f8
// 0x710d00
void CVehicle::ProcessWheel(CVector* fwd, CVector* right, CVector* speed, CVector* point, int numWheels,
                                float thrust, float brake, float adhesion, unsigned char wheel, float*, int* state, short surface) {
    tHandlingData* handling = this->m_pHandling;
    float fwdF = 0.0f, side = 0.0f;
    float fs = fwd->x * speed->x + fwd->y * speed->y + fwd->z * speed->z;
    if (brake == 0.0f) {
        g_cb945a_710 = 0;
        g_cb9459_710 = 1;
        if (thrust == 0.0f)
            g_cb9459_710 = 0;
    } else {
        g_cb945a_710 = 1;
        g_cb9459_710 = 0;
    }
    adhesion = gTimeStep * adhesion;
    if (*state != 0) {
        g_cb9458_710 = 1;
        adhesion = handling->m_fTractionLoss * adhesion;
        if (*state == 1 && (m_typeStatus >> 3 == 0 || m_typeStatus >> 3 == 8)) {
            float a = fabsf(this->m_gasPedal);
            adhesion = (1.0f - a * gWheelSlipK_94ba04) * adhesion;
        }
    }
    *state = 0;
    float rs = right->y * speed->y + right->x * speed->x + right->z * speed->z;
    if (rs != 0.0f) {
        side = -rs / numWheels;
        if (surface == 1) {
            float m = gWheelRandMax_94b9f8 > fs ? fs : gWheelRandMax_94b9f8;
            float a = gWheelRandA_94b9f4;
            float na = (float)(-1.0 * gWheelRandA_94b9f4);
            float r = (float)(rand() / 32767.0);
            r = (a - na) * r + na;
            side = r * m + side;
        }
    }
    if (g_cb9459_710) {
        fwdF = thrust;
        if (side > 0.0f) {
            if (side > adhesion)
                side = adhesion;
        } else {
            float na = -adhesion;
            if (na > side)
                side = na;
        }
    } else if (fs != 0.0f) {
        fwdF = -fs / numWheels;
        if (!g_cb945a_710) {
            float st = fabsf(this->m_gasPedal);
            if (st < 0.01f) {
                if (this->m_nVehicleType == 9)
                    brake = (float)(gHandlingMgr.m_fWheelFriction * 0.6000000238418579 / (handling->m_fMass + 200.0));
                else if (this->m_nVehicleSubType == 4)
                    brake = 0.0f;
                else if (handling->m_fMass < 500.0)
                    brake = (float)(gHandlingMgr.m_fWheelFriction * 0.1f / handling->m_fMass);
                else {
                    double b = gHandlingMgr.m_fWheelFriction;
                    if (this->m_modelIndex == 0x1b9)
                        b = b * 0.20000000298023224;
                    brake = (float)(b / handling->m_fMass);
                }
            }
        }
        if (!(brake <= adhesion)) {
            float a = fabsf(fs);
            if (a > 0.005f)
                *state = 3;
        } else if (fwdF > 0.0f) {
            if (fwdF > brake)
                fwdF = brake;
        } else {
            float nb = -brake;
            if (nb > fwdF)
                fwdF = nb;
        }
    }
    float f2 = fwdF * fwdF;
    float s2 = side * side;
    float sum = f2 + s2;
    float a2 = adhesion * adhesion;
    if (a2 < sum) {
        if (*state != 3) {
            float lim = gWheelSkidK_94ba00;
            if (0.15f < fs && (wheel == 0 || wheel == 2))
                lim = lim + lim;
            if (g_cb9459_710) {
                float af = fabsf(fwdF);
                *state = lim * adhesion < af ? 1 : 2;
            } else
                *state = 2;
        }
        float h = handling->m_fTractionLoss;
        if (g_cb9458_710)
            h = 1.0f;
        else if (*state == 1 && (m_typeStatus >> 3 == 0 || m_typeStatus >> 3 == 8)) {
            float a = fabsf(this->m_gasPedal);
            h = (1.0f - a * gWheelSlipK_94ba04) * h;
        }
        double ad = adhesion;
        float len = sqrtf(sum);
        h = (float)(ad / len * h);
        fwdF = h * fwdF;
        side = h * side;
    }
    if (fwdF == 0.0f && side == 0.0f)
        return;
    CVector force;
    force.x = right->x * side + fwd->x * fwdF;
    force.y = right->y * side + fwdF * fwd->y;
    force.z = right->z * side + fwd->z * fwdF;
    CVector adj = force;
    bool adjusted = false;
    if (0.0f < handling->m_fSuspensionAntiDiveMultiplier) {
        float k;
        bool any = true;
        if (g_cb945a_710)
            k = handling->m_fSuspensionAntiDiveMultiplier;
        else if (g_cb9459_710)
            k = (float)(handling->m_fSuspensionAntiDiveMultiplier * 0.5);
        else
            any = false;
        if (any) {
            adjusted = true;
            adj.x = force.x - fwd->x * k * fwdF;
            adj.y = force.y - fwd->y * k * fwdF;
            adj.z = force.z - fwd->z * k * fwdF;
        }
    }
    float len1 = sqrtf(force.x * force.x + force.y * force.y + force.z * force.z);
    float len2 = len1;
    if (adjusted)
        len2 = sqrtf(adj.x * adj.x + adj.y * adj.y + adj.z * adj.z);
    CVector dir = force;
    if (0.0f < len1) {
        float r = 1.0f / len1;
        dir.x = r * force.x;
        dir.y = force.y * r;
        dir.z = r * force.z;
    } else
        dir.x = 1.0f;
    CVector adir;
    if (adjusted) {
        adir = adj;
        if (!(len2 <= 0.0f)) {
            float r = 1.0f / len2;
            adir.x = r * adj.x;
            adir.y = adj.y * r;
            adir.z = r * adj.z;
        } else
            adir.x = 1.0f;
    } else
        adir = dir;
    float mass = this->m_mass;
    CVector c;
    c = CrossProduct(*point, adir);
    float k = mass * len1;
    float c2 = c.x * c.x + c.y * c.y + c.z * c.z;
    float imp = (float)(1.0 / (c2 / this->m_turnMass + 1.0 / this->m_mass));
    imp = imp * len2;
    CVector mf;
    mf.x = k * dir.x;
    mf.y = dir.y * k;
    mf.z = k * dir.z;
    CVector tf;
    tf.x = imp * adir.x;
    tf.y = adir.y * imp;
    tf.z = imp * adir.z;
    ((CPhysical*)this)->ApplyMoveForce(mf);
    ((CPhysical*)this)->ApplyTurnForce(tf, *point);
}

char gBikeWheelSkidding_711; // 0xcb945b
char gBikeWheelReversing_711; // 0xcb945c
char gBikeWheelDriving_711; // 0xcb945d
char gBikeWheelBraking_711; // 0xcb945e
float gBikeWheelRand_711 = 0.05f; // 0x94ba08
float gBikeWheelRandMax_711 = 0.12f; // 0x94ba0c
float gBikeWheelTurnScale_711 = 2.0f; // 0x94ba10

// 0x711490
void CVehicle::ProcessBikeWheel(CVector* fwd, CVector* right, CVector* speed, CVector* point,
                                             int numWheels, float thrust, float brake, float adhesion,
                                             float sideGrip, char flag, float*, int* state, int wheelMode, short surface) {
    // side and forward are zeroed up front: the original folds both stores into one 0.0f it keeps in
    // the FPU from the prologue (0x711496 fldz, 0x71149c/0x71149f), and it re-reads m_pHandling at
    // every use instead of keeping a pointer local.
    float side = 0.0f;
    float forward = 0.0f;
    float forwardSpeed = fwd->x * speed->x + fwd->y * speed->y + fwd->z * speed->z;
    if (brake == 0.0f) {
        gBikeWheelBraking_711 = 0;
        gBikeWheelDriving_711 = thrust != 0.0f;
        gBikeWheelReversing_711 = thrust < 0.0f;
    } else {
        gBikeWheelBraking_711 = 1;
        gBikeWheelDriving_711 = 0;
        gBikeWheelReversing_711 = 0;
    }
    if (*state != 0)
        gBikeWheelSkidding_711 = 1;
    *state = 0;
    adhesion = gTimeStep * adhesion;
    if (gBikeWheelSkidding_711)
        adhesion *= this->m_pHandling->m_fTractionLoss;

    if (wheelMode != 2 && wheelMode != 3) {
        float sideSpeed = right->x * speed->x + right->y * speed->y + right->z * speed->z;
        if (sideSpeed != 0.0f) {
            side = -sideSpeed / numWheels;
            if (surface == 1) {
                float maxSpeed = gBikeWheelRandMax_711;
                if (forwardSpeed < maxSpeed)
                    maxSpeed = forwardSpeed;
                float high = gBikeWheelRand_711;
                float low = (float)(-1.0 * high);
                float random = (float)(rand() / 32767.0);
                side += ((high - low) * random + low) * maxSpeed;
            }
        }
    }

    if (gBikeWheelDriving_711) {
        forward = thrust;
        if (side > 0.0f) {
            if (side > adhesion)
                side = adhesion;
        } else if (side < -adhesion) {
            side = -adhesion;
        }
    } else if (forwardSpeed != 0.0f) {
        forward = -forwardSpeed / numWheels;
        // |gasPedal| is an ABS macro over the field (fcom against a kept 0.0f, then fchs), not fabsf
        if (!gBikeWheelBraking_711 && ABS_DVL(this->m_gasPedal) < 0.01f) {
            if (this->m_nVehicleSubType == 10) {
                if (-0.05000000074505806 < forward && forward < 0.05000000074505806)
                    brake = (float)(gHandlingMgr.m_fWheelFriction * 0.5 / (this->m_pHandling->m_fMass + 200.0));
            } else if (this->m_nVehicleType == 9) {
                brake = (float)(gHandlingMgr.m_fWheelFriction * 0.6000000238418579 /
                                (this->m_pHandling->m_fMass + 200.0));
            } else {
                double brakeScale = gHandlingMgr.m_fWheelFriction;
                if (this->m_pHandling->m_fMass < 500.0 || this->m_modelIndex == 0x1b9)
                    brakeScale *= 0.20000000298023224;
                brake = (float)(brakeScale / this->m_pHandling->m_fMass);
            }
        }
        if (!(brake <= adhesion)) {
            if (fabsf(forwardSpeed) > 0.005f)
                *state = 3;
        } else if (forward > 0.0f) {
            if (forward > brake)
                forward = brake;
        } else if (forward < -brake) {
            forward = -brake;
        }
    }

    float forwardSquared = forward * forward;
    float sideSquared = side * side;
    float forceSquared = forwardSquared + sideSquared;
    float adhesionSquared = adhesion * adhesion;
    if (!(forceSquared <= adhesionSquared)) {
        if (*state != 3) {
            if (gBikeWheelDriving_711 && forwardSpeed < 0.1f)
                *state = 1;
            else
                *state = 2;
        }
        float skidGrip = gBikeWheelSkidding_711 ? 1.0f : this->m_pHandling->m_fTractionLoss;
        float scale = (float)((double)adhesion / sqrtf(forceSquared) * skidGrip);
        forward *= scale;
        side *= scale;
        if (sideGrip < 1.0f)
            side *= sideGrip;
    } else if (sideGrip < 1.0f) {
        if (!gBikeWheelSkidding_711)
            sideGrip *= this->m_pHandling->m_fTractionLoss;
        if (sideGrip * sideGrip * adhesion * adhesion < forceSquared) {
            double limit = (double)sideGrip * adhesion;
            side *= (float)(limit / sqrtf(forceSquared));
        }
    }
    if (forward == 0.0f && side == 0.0f)
        return;

    CVector force = CVector(
        fwd->x * forward + right->x * side,
        fwd->y * forward + right->y * side,
        fwd->z * forward + right->z * side);
    CVector direction = force;
    direction.Normalise();
    float length = sqrtf(force.MagnitudeSqr());
    CVector cross;
    cross = CrossProduct(*point, direction);
    float crossSquared = cross.MagnitudeSqr();
    float moveScale = length * this->m_mass;
    float turnScale = (float)(length * (1.0 / (crossSquared / this->m_turnMass + 1.0 / this->m_mass)));
    CVector move = CVector(direction.x * moveScale, direction.y * moveScale, direction.z * moveScale);
    CVector turn = CVector(direction.x * turnScale, direction.y * turnScale, direction.z * turnScale);
    this->ApplyMoveForce(move);

    CMatrix* matrix = this->m_matrix;
    float turnRight = turn.x * matrix->right.x + turn.y * matrix->right.y + turn.z * matrix->right.z;
    float pointRight = point->x * matrix->right.x + point->y * matrix->right.y + point->z * matrix->right.z;
    float pointUp = point->x * matrix->up.x + point->y * matrix->up.y + point->z * matrix->up.z;
    if (flag != 1 || (!gBikeWheelBraking_711 && !gBikeWheelReversing_711)) {
        CVector turnPoint = CVector(
            point->x - matrix->right.x * pointRight,
            point->y - matrix->right.y * pointRight,
            point->z - matrix->right.z * pointRight);
        float scale = gBikeWheelTurnScale_711;
        CVector turnImpulse = CVector(
            scale * (turn.x - matrix->right.x * turnRight),
            scale * (turn.y - matrix->right.y * turnRight),
            scale * (turn.z - matrix->right.z * turnRight));
        this->ApplyTurnForce(turnImpulse, turnPoint);
    }
    matrix = this->m_matrix;
    CVector sidePoint = CVector(matrix->up.x * pointUp, matrix->up.y * pointUp, matrix->up.z * pointUp);
    CVector sideImpulse = CVector(matrix->right.x * turnRight, matrix->right.y * turnRight, matrix->right.z * turnRight);
    this->ApplyTurnForce(sideImpulse, sidePoint);
}

// models 407 416 423 and those of 0x70c4c0 (427 430 433 490 523 528 596-599 601; not 432)
// 0x7124a0
bool CVehicle::UsesSiren() {
    int m = this->m_modelIndex;
    switch (m) {
        case 407:
        case 416:
        case 423:
            return true;
        case 432:
            return false;
    }
    switch (m) {
        case 427:
        case 430:
        case 432:
        case 433:
        case 490:
        case 523:
        case 528:
        case 596:
        case 597:
        case 598:
        case 599:
        case 601:
            return true;
    }
    return false;
}

// 0x7125c0
char CVehicle::IsSphereTouchingVehicle(float x, float y, float z, float radius) {
    CVector delta;
    delta.x = x - (m_matrix ? &m_matrix->pos : (CVector*)&m_placement)->x;
    delta.y = y - (m_matrix ? &m_matrix->pos : (CVector*)&m_placement)->y;
    delta.z = z - (m_matrix ? &m_matrix->pos : (CVector*)&m_placement)->z;
    const CColModel* bounds = GetColModel();
    const CMatrix& matrix = *m_matrix;
    x = delta.y * matrix.right.y + delta.x * matrix.right.x + delta.z * matrix.right.z;
    x = delta.y * matrix.right.y + delta.x * matrix.right.x + delta.z * matrix.right.z;
    if (x < (float)(bounds->m_vecMin.x - radius))
        return 0;
    if ((float)(bounds->m_vecMax.x + radius) < x)
        return 0;
    x = delta.y * matrix.up.y + delta.x * matrix.up.x + delta.z * matrix.up.z;
    if (x < (float)(bounds->m_vecMin.y - radius))
        return 0;
    if ((float)(bounds->m_vecMax.y + radius) < x)
        return 0;
    x = delta.y * matrix.at.y + delta.x * matrix.at.x + delta.z * matrix.at.z;
    if (x < (float)(bounds->m_vecMin.z - radius))
        return 0;
    return !((float)(bounds->m_vecMax.z + radius) < x);
}

// 0x715cf0
void CVehicle::UpdateComponentTilt(RwFrame* frame, float heightA, float heightB, CVector anchor, bool flip) {
    if (!frame)
        return;

    CMatrix matrix;
    matrix.Attach(&frame->modelling, false);
    CVector position = matrix.pos;
    float middleHeight = (float)((heightA + heightB) * 0.5);
    float heightDifference = heightA - heightB;
    float y = position.y - anchor.y;
    float z = middleHeight - anchor.z;
    float xAngle = -atan2f(z, y);
    float yAngle = atan2f(heightDifference, fabsf(anchor.x) * 2.0f); // sic: the original doubles |anchor.x|
    if (flip)
        xAngle = (float)(xAngle + (double)PI);

    matrix.SetRotateX(xAngle);
    matrix.RotateY(yAngle);
    matrix.pos.x += position.x;
    matrix.pos.y += position.y;
    matrix.pos.z += position.z;
    matrix.UpdateRW();
}

extern CColModel gColModel[4];                         // 0xcb9338
void Func_417120(CColModel* c);                        // 0x417120
// a special col model slot for the vehicle (+0x48b; flag 0x4000000 of +0x40): kept if it has one, else the
// first free of 4 gets a copy of its model's col model; false when all are used
// 0x719630
bool CVehicle::GetSpecialColModel() {
    signed char k = m_vehicleSpecialColIndex;
    if (k > -1 && gSpecialColVehicles_cb92d8[k] == this)
        return true;
    for (int i = 0; i < 4; i++) {
        if (gSpecialColVehicles_cb92d8[i])
            continue;
        this->m_physicalFlags |= 0x4000000;
        m_vehicleSpecialColIndex = (char)i;
        gSpecialColVehicles_cb92d8[i] = this;
        ((CEntity*)this)->RegisterReference(&gSpecialColVehicles_cb92d8[i]);
        CColModel* c = &gColModel[i];
        Func_417120(c);
        if (!c->m_pColData)
            c->AllocateData_41a5a0();
        *c = *gModelInfos[this->m_modelIndex]->m_pColModel;
        CVehicle::m_aSpecialHydraulicData[i][2] = 100.0f;
        CVehicle::m_aSpecialHydraulicData[i][6] = 0.0f;
        CVehicle::m_aSpecialHydraulicData[i][7] = 0.0f;
        CVehicle::m_aSpecialHydraulicData[i][8] = 0.0f;
        CVehicle::m_aSpecialHydraulicData[i][9] = 0.0f;
        return true;
    }
    return false;
}

extern CSurfaceInfos gSurfaceInfos;                                                       // 0xc0c750
extern float gRain;                                                                    // 0xd0d074
extern float gWetRoads;                                                                    // 0xd0d058
bool GetWaterLevel(float x, float y, float z, float* level, bool waves, CVector* normal); // 0x725b30
float RandomFloat(float lo, float hi);                                                    // 0x41cc40
bool WheelEffectsInterior();                                                              // 0x7608d0
void RegisterWheelSkidmark_718(uintptr_t key, CVector* point, float dirX, float dirY, int state, char* flags,
                               float size); // 0x74cd20

float gExhaustIdleVelocity_718; // 0xcb9460
unsigned gExhaustIdleInit_718; // 0xcb9464
float gExhaustChanceThreshold_718 = 2.5f; // 0x94bbe0
float gExhaustThrottleThreshold_718 = 0.5f; // 0x94bbdc

// The exhaust emitter (a lambda in the first draft): the original has its body inline at each of its call sites
// (three calls to AddParticle, 0x4b1a90), so it is a forced-inline helper here.
static __forceinline void EmitExhaust_718(CVehicle* v, CFxPrtMult& mult, float alpha, CVector* point, CVector* velocity, bool underwater) {
    CFxSystem* effect = gFx.prt_smokeII_3_expand;
    if (underwater) {
        mult.m_mult[3] = alpha * 0.5f;
        mult.m_mult[4] = 0.6f;
        effect = gFx.prt_bubble;
    }
    effect->AddParticle(point, velocity, 0.0f, &mult, -1.0f, v->m_fContactSurfaceBrightness, 0.6f, false);
}

// name: Android CVehicle::AddExhaustParticles()
// 0x718490
void CVehicle::AddExhaustParticles() {
    CVehicle* vehicle = this;
    if (vehicle->m_flags & 0x20000)
        return;
    CMatrixLink* matrix = vehicle->m_matrix;
    const CVector& vehiclePosition = matrix ? matrix->pos : *vehicle->m_placement.GetPos();
    const CVector& camera = gCamera.m_matrix ? gCamera.m_matrix->pos : *gCamera.m_placement.GetPos();
    CVector toCamera; // camera - vehiclePosition, inline (the original has no call to operator-)
    toCamera.x = camera.x - vehiclePosition.x;
    toCamera.y = camera.y - vehiclePosition.y;
    toCamera.z = camera.z - vehiclePosition.z;
    float distanceSquared = toCamera.MagnitudeSqr();
    if (distanceSquared > 256.0f ||
        (distanceSquared > 64.0f && ((vehicle->m_modelIndex + CTimer::m_FrameCounter) & 1) == 0))
        return;

    CBaseModelInfo* model = gModelInfos[vehicle->m_modelIndex];
    CVehicleStructure* modelData = ((CVehicleModelInfo*)model)->m_pVehicleStruct;
    CVector primary = modelData->m_avDummyPos[6];
    CVector secondary = CVector(-primary.x, primary.y, primary.z);
    CMatrix exhaustMatrix(*matrix);
    const tHandlingData* handling = this->m_pHandling;
    bool dual = (handling->m_nModelFlags & 0x2000) != 0;
    if (this->m_nVehicleSubType == 9) {
        ((CBike*)this)->CalculateLeanMatrix();
        exhaustMatrix = *(CMatrix*)((CBike*)this)->m_mLeanMatrixStorage;
        unsigned char variant = m_anExtras[0];
        switch (vehicle->m_modelIndex) {
            case 0x209:
                if (variant == 1 || variant == 2)
                    dual = true;
                break;
            case 0x20a:
                if (variant == 0 || variant == 1)
                    secondary = modelData->m_avDummyPos[11];
                break;
            case 0x245:
                if (variant == 2)
                    dual = true;
                break;
        }
    }

    CVector point[2] = {CVector(0.0f, 0.0f, 0.0f), CVector(0.0f, 0.0f, 0.0f)};
    if (VectorsDiffer(&primary, &point[0])) {
        CVector& moveSpeed = *(CVector*)(&vehicle->m_vecMoveSpeed.x);
        float forwardSpeed = moveSpeed.y * vehicle->m_matrix->up.y + moveSpeed.x * vehicle->m_matrix->up.x + moveSpeed.z * vehicle->m_matrix->up.z; // DotProduct inline
        CVector velocity;
        if (forwardSpeed < (double)0.05f) {
            if (!(gExhaustIdleInit_718 & 1)) {
                gExhaustIdleInit_718 |= 1;
                gExhaustIdleVelocity_718 = RandomFloat(-1.8f, -0.9f);
            }
            velocity.x = gExhaustIdleVelocity_718 * vehicle->m_matrix->up.x;
            velocity.y = gExhaustIdleVelocity_718 * vehicle->m_matrix->up.y;
        } else {
            velocity.x = (float)(moveSpeed.x * 30.0);
            velocity.y = (float)(moveSpeed.y * 30.0);
        }
        velocity.z = 0.0f;
        MultiplyMatrixWithVector(&point[0], &exhaustMatrix, &primary);
        bool underwater[2] = {false, false};
        float water;
        if ((vehicle->m_physicalFlags & 0x8000000) &&
            GetWaterLevel(point[0].x, point[0].y, point[0].z, &water, true, 0) &&
            point[0].z <= water)
            underwater[0] = true;
        if (dual) {
            MultiplyMatrixWithVector(&point[1], &exhaustMatrix, &secondary);
            if ((vehicle->m_physicalFlags & 0x8000000) &&
                GetWaterLevel(point[1].x, point[1].y, point[1].z, &water, true, 0) &&
                point[1].z <= water)
                underwater[1] = true;
        }
        float throttle = this->m_gasPedal;
        float random = (float)(rand() / 32767.0);
        float chance = (float)(random + random + 1.0);
        if (gExhaustChanceThreshold_718 < (throttle + (double)1.1f) * chance) {
            float speed = moveSpeed.Magnitude();
            float alpha = (float)(0.25 - speed * 0.5);
            if (alpha < 0.0f)
                alpha = 0.0f;
            float life = (float)((double)0.2f - speed * 0.5);
            if (life < 0.0f)
                life = 0.0f;
            CFxPrtMult mult(0.9f, 0.9f, 1.0f, alpha, 0.2f, 1.0f, life);
            for (int i = 0; i < 2; ++i) {
                EmitExhaust_718(this, mult, alpha, &point[0], &velocity, underwater[0]);
                if (dual)
                    EmitExhaust_718(this, mult, alpha, &point[1], &velocity, underwater[1]);
                if (gExhaustThrottleThreshold_718 < this->m_gasPedal && m_currentGear < 3) {
                    if (rand() & 1)
                        EmitExhaust_718(this, mult, alpha, &point[0], &velocity, underwater[0]);
                    else if (dual)
                        EmitExhaust_718(this, mult, alpha, &point[1], &velocity, underwater[1]);
                }
            }
        }
    }
}

// 0x70cd90
void CVehicle::UpdateDirt(void* point) {
    float& dirt = this->m_fDirtLevel;
    if (gSurfaceInfos.IsWater(((unsigned char*)point)[0x23]) || gRain >= (double)0.2f) {
        if (dirt > 1.0f)
            dirt = (float)(dirt - gTimeStep * (double)0.01f);
        return;
    }
    CVector& speed = *(CVector*)(&this->m_vecMoveSpeed.x);
    if (gSurfaceInfos.MakesCarDirty(((unsigned char*)point)[0x23])) {
        // Magnitude2D inlined in the original (float sum, then sqrt rounded to float)
        float s2 = speed.x * speed.x + speed.y * speed.y;
        if (sqrt(s2) > (double)0.06f) {
            double increased = dirt + gTimeStep * (double)0.003f;
            dirt = (float)(increased > 15.0 ? 15.0 : increased);
        }
    } else if (gSurfaceInfos.MakesCarClean(((unsigned char*)point)[0x23]) && sqrt(speed.x * speed.x + speed.y * speed.y) > 0.04f && dirt > 4.0f) {
        double decreased = dirt - gTimeStep * (double)0.02f;
        dirt = (float)(decreased < 4.0 ? 4.0 : decreased);
    }
}

// 0x70cf00
int CVehicle::AddSurfaceParticles(void* point, int slow, int force, bool wet) {
    CVehicle* vehicle = this;
    if (!slow && !gSurfaceInfos.IsSand(((unsigned char*)point)[0x23]))
        return 0;
    CVector& position = *(CVector*)point;
    float brightness = this->m_fContactSurfaceBrightness;
    if (wet) {
        gFx.AddWater(vehicle, position, force, true, brightness);
        return 0;
    }
    if (gSurfaceInfos.CreatesWheelGrass(((unsigned char*)point)[0x23])) {
        gFx.Func_4a6600(vehicle, position, force, brightness);
        return 0;
    }
    if (gSurfaceInfos.CreatesWheelGravel(((unsigned char*)point)[0x23])) {
        gFx.Func_4a68a0(vehicle, position, force, brightness);
        return 1;
    }
    if (gSurfaceInfos.CreatesWheelMud(((unsigned char*)point)[0x23])) {
        gFx.Func_4a6b30(vehicle, position, force, brightness);
        return 0;
    }
    if (gSurfaceInfos.CreatesWheelDust(((unsigned char*)point)[0x23])) {
        if (!(gWetRoads > 0.0f && RandomFloat(0.0f, 1.01f) > 0.5f))
            gFx.AddWheelDust(vehicle, position, force, brightness);
        return 0;
    }
    if (gSurfaceInfos.CreatesWheelSand(((unsigned char*)point)[0x23])) {
        if (!(gWetRoads > 0.0f && RandomFloat(0.0f, 1.01f) > 0.5f))
            gFx.AddWheelSand(vehicle, position, force, brightness);
        return 0;
    }
    if (gSurfaceInfos.CreatesWheelSpray(((unsigned char*)point)[0x23]) && gWetRoads > (double)0.4f &&
        !WheelEffectsInterior()) {
        gFx.AddWater(vehicle, position, force, false, brightness);
        return 0;
    }
    return 1;
}

// 0x718b30
// name: Android CVehicle::AddSingleWheelParticles (11 arguments in the same order)
int CVehicle::AddSingleWheelParticles(int surface, int damage, float contact, float speed, void* point,
                          CVector* position, float, int wheel, int state, char* flags, int effects) {
    CVehicle* playerVehicle = FindPlayerVehicle(-1, false);
    CVehicle* vehicle = this;
    CVehicle* bytes = vehicle;
    if (vehicle->m_flags & 0x20000)
        return 0;
    const CVector& origin = vehicle->m_matrix ? vehicle->m_matrix->pos : *vehicle->m_placement.GetPos();
    const CVector& cam = gCamera.m_matrix ? gCamera.m_matrix->pos : *gCamera.m_placement.GetPos();
    CVector delta;
    delta.x = cam.x - origin.x;
    delta.y = cam.y - origin.y;
    delta.z = cam.z - origin.z;
    float distanceSquared = delta.MagnitudeSqr();
    bool forceMarks = ((char)bytes->m_vehicleLowerFlagBytes[1] & 1) != 0;
    if (distanceSquared > 625.0f && !forceMarks)
        return 0;
    unsigned phase = vehicle->m_modelIndex + CTimer::m_FrameCounter;
    bool emit = distanceSquared > 400.0 ? !(phase & 3) : (!(distanceSquared > 64.0f) && playerVehicle) || !(phase & 1);
    if (contact >= 1.0f)
        return 0;

    const unsigned char* collision = (unsigned char*)point;
    bool wet = gSurfaceInfos.IsWater(collision[0x23]);
    if (!wet && (vehicle->m_physicalFlags & 0x8000000)) {
        float waterZ;
        if (GetWaterLevel(position->x, position->y, position->z, &waterZ, true, 0) &&
            position->z < waterZ)
            wet = true;
    }
    bool slow = speed < 1.0f;
    CVector& velocity = bytes->m_vecMoveSpeed;
    float traction = vehicle->m_gasPedal;
    if (damage == 1 && (speed > (double)0.1f || surface == 1) &&
        gSurfaceInfos.GetFrictionEffect(collision[0x23]) == CSurfaceEntry::FRICTION_SPARKS) {
        CVector sparkDirection = CVector(-50.0f * velocity.x, -50.0f * velocity.y, -50.0f * velocity.z);
        float count = speed * 32.0f;
        if (surface == 1 && speed < (double)0.2f) {
            const CVector& up = vehicle->m_matrix->up;
            sparkDirection.x = -12.0f * (traction * up.x);
            sparkDirection.y = -12.0f * (traction * up.y);
            sparkDirection.z = -12.0f * (traction * up.z);
            sparkDirection.z += sparkDirection.z;
            count = 10.0f;
        } else {
            sparkDirection.z += 2.5f;
        }
        float magnitude = sparkDirection.NormaliseAndMag();
        gFx.AddSparks(position, &sparkDirection, magnitude, (int)count, velocity, 1, 0.1f, 0.3f);
        AudioEngine.ReportCollision(vehicle, (CPed*)FindPlayerPed(0), collision[0x20],
                                               collision[0x23], position, 0, 1.0f, 1.0f, false, true);
    }
    UpdateDirt(point);

    if (surface == 2 && (effects & 4))
        return 0;
    if (surface >= 1 && surface <= 3) {
        if ((surface == 1 || speed > (double)0.03f) && AddSurfaceParticles(point, slow, surface == 1, wet) &&
            emit) {
            float multStorage[7]; // constructed by the 0x4b2990 constructor in each branch below (the original calls it on an uninitialised object)
            CFxPrtMult& mult = *(CFxPrtMult*)multStorage;
            float brightness = vehicle->m_fContactSurfaceBrightness;
            int type = vehicle->m_nVehicleSubType;
            if (surface == 1) {
                new (&mult) CFxPrtMult(0.9f, 0.9f, 1.0f, 0.5f, 1.0f, 1.0f, 0.5f);
                if (velocity.Magnitude() > 0.15f) {
                    mult.m_mult[3] = 0.3f;
                    mult.m_mult[4] = 0.5f;
                }
            } else {
                new (&mult) CFxPrtMult(0.9f, 0.9f, 1.0f, 0.5f, 0.7f, 1.0f, 0.3f);
            }
            if (type == 9 || type == 2) {
                mult.m_mult[4] *= 0.5f;
            } else if (type == 10) {
                mult.m_mult[4] *= 0.2f;
                mult.m_life *= 0.3f;
            }
            if (surface == 1) {
                float tractionMagnitude = fabsf(traction);
                CVector dustVelocity;
                dustVelocity.x = RandomFloat(0.0f, velocity.x * tractionMagnitude * -30.0f);
                dustVelocity.y = RandomFloat(0.0f, velocity.y * tractionMagnitude * -30.0f);
                dustVelocity.z = (float)((rand() % 10000) * (double)0.0001f * (double)0.8f);
                mult.m_mult[0] = mult.m_mult[1] = (0.9f * RandomFloat(0.5f, 1.0f));
                gFx.prt_smokeII_3_expand->AddParticle(position, &dustVelocity, 0.0f, &mult, -1.0f, brightness, 0.6f, false);
            } else {
                float particlesPerSpeed = (type == 9 || type == 2 || type == 10) ? 3.0f : 2.0f;
                int count = (int)(velocity.Magnitude() * particlesPerSpeed);
                if (count < 1)
                    count = 1;
                CVector travel = CVector(gTimeStep * velocity.x, gTimeStep * velocity.y, gTimeStep * velocity.z);
                CVector dustVelocity = CVector(0.0f, 0.0f, 0.5f);
                for (int i = 0; i < count; ++i) {
                    mult.m_mult[0] = mult.m_mult[1] = (0.9f * RandomFloat(0.5f, 1.0f));
                    float f = 1.0f - (float)i / count;
                    CVector previous = CVector(position->x - f * travel.x, position->y - f * travel.y,
                                        position->z - f * travel.z);
                    gFx.prt_smokeII_3_expand->AddParticle(&previous, &dustVelocity, 0.3f, &mult, -1.0f,
                                              brightness, 0.6f, false);
                }
            }
        }
    } else {
        if (speed > (double)0.03f)
            AddSurfaceParticles(point, slow, false, wet);
        if (!(forceMarks && (wheel & 1) && velocity.Magnitude2D() > 0.04f) && !*flags && !(effects & 2))
            return 0;
    }
    if (damage == 1 || wet)
        return 0;
    CVector skid = *position;
    if (vehicle->m_modelIndex == 0x1d7)
        skid = skid + (wheel < 2 ? 0.15f : -0.15f) * vehicle->m_matrix->right;
    float size = vehicle->FindWheelWidth(wheel & 1);
    // sic: the skidmark's key is the vehicle's address plus the wheel index (the table compares keys for identity only)
    RegisterWheelSkidmark_718((uintptr_t)bytes + wheel, &skid, vehicle->m_matrix->up.x, vehicle->m_matrix->up.y, state, flags, size);
    return 0;
}

// ---- the driver's steering / idle anims (0x719710)
CAnimBlendAssociation* GetAssociation(RwObject* clump, int id);                         // 0x4e07c0
float GetStatValue(unsigned short a0);                              // 0x56f540
int gDriveAnimSets_94ba54[10][4] = {61, 68, 69, 78, 81, 82, 83, 84, 62, 70, 71, 79, 62, 87, 88, 79, 60, 66, 67, 78, 60, 85, 86, 78, 63, 72, 73, 80, 63, 89, 90, 80, 91, 92, 93, 94, 95, 96, 97, 98}; // 0x94ba54 (sets of 4 anim ids, 0x10 each): 10 sets, indices 0..9 used by ProcessDrivingAnims (0x719710), floats follow at +0xa0
// 0x719710
void CVehicle::ProcessDrivingAnims(CPed* a0, int a1) {
    CVehicle* v = this;
    CPed* ped = a0;
    if (v->m_flags & 0x20000)
        return;
    if (!ped->IsPlayer())
        return;
    RwObject* clump = ped->m_rwObject;
    CAnimBlendAssociation* a = GetAssociation(clump, 0xbd);
    if ((char)a1)
        a = CAnimManager::BlendAnimation(ped->m_rwObject, 0, 0xbd, 4.0f);
    if (a)
        return;
    float sp = sqrtf(m_vecMoveSpeed.y * m_vecMoveSpeed.y + m_vecMoveSpeed.x * m_vecMoveSpeed.x + m_vecMoveSpeed.z * m_vecMoveSpeed.z);
    tHandlingData* handling = v->m_pHandling;
    int* set;
    if ((char)v->m_vehicleFlagBytes[1] & 8)
        set = gDriveAnimSets_94ba54[0];
    else if (this->m_nVehicleType == 5 && !(handling->m_nModelFlags & 0x400))
        set = gDriveAnimSets_94ba54[1];
    else {
        unsigned f = gVehicleAnimGroups[handling->m_nAnimGroup].flags;
        if ((f >> 2) & 1)
            set = gDriveAnimSets_94ba54[9];
        else if ((f >> 3) & 1)
            set = gDriveAnimSets_94ba54[8];
        else if (!(GetStatValue(0xa0) < 100.0))
            set = sp > 0.4000000059604645 ? gDriveAnimSets_94ba54[6] : gDriveAnimSets_94ba54[7];
        else if (GetStatValue(0xa0) < 50.0)
            set = sp > 0.4000000059604645 ? gDriveAnimSets_94ba54[2] : gDriveAnimSets_94ba54[3];
        else
            set = sp > 0.4000000059604645 ? gDriveAnimSets_94ba54[4] : gDriveAnimSets_94ba54[5];
    }
    CAnimBlendAssociation* a0n = GetAssociation(ped->m_rwObject, set[0]);
    CAnimBlendAssociation* a1n = GetAssociation(ped->m_rwObject, set[1]);
    CAnimBlendAssociation* a2n = GetAssociation(ped->m_rwObject, set[2]);
    CAnimBlendAssociation* a3n = GetAssociation(ped->m_rwObject, set[3]);
    if (!a0n) {
        if (GetAssociation(ped->m_rwObject, 0x3c))
            CAnimManager::BlendAnimation(ped->m_rwObject, 0, set[0], 4.0f);
        return;
    }
    if (1.0f > a0n->blendAmount)
        return;
    CCam* cam = &gCamera.m_cams[gCamera.m_nActiveCam];
    if (a3n && cam->GetMode() == 0x10 && cam->m_nDirectionWasLooking == 1)
        a3n->blendDelta = -1000.0f;
    CAnimBlendAssociation* look = GetAssociation(ped->m_rwObject, 0x4a);
    if (!look) {
        look = GetAssociation(ped->m_rwObject, 0x4b);
        if (!look) {
            look = GetAssociation(ped->m_rwObject, 0x4c);
            if (!look)
                look = GetAssociation(ped->m_rwObject, 0x4d);
        }
    }
    if (!((char)v->m_vehicleFlagBytes[1] & 8) && 0.0f > this->m_gasPedal && !look &&
        this->GetVehicleAppearance() != 3 && this->GetVehicleAppearance() != 5) {
        if (cam->GetMode() == 0x10 && cam->m_nDirectionWasLooking == 1)
            return;
        if (a3n) {
            if (!(1.0f > a3n->blendAmount))
                return;
            if (0.0f < a3n->blendDelta)
                return;
        }
        CAnimManager::BlendAnimation(ped->m_rwObject, 0, set[3], 4.0f);
        return;
    }
    float s = this->m_steerAngle;
    if (s == 0.0f || look) {
        if (a1n)
            a1n->blendDelta = -4.0f;
        if (a2n)
            a2n->blendDelta = -4.0f;
        if (a3n)
            a3n->blendDelta = -4.0f;
        return;
    }
    if (0.0f < s) {
        float t = (float)(s / 0.6100000143051147);
        if (t < 0.0f)
            t = 0.0f;
        else if (1.0f < t)
            t = 1.0f;
        if (a2n) {
            a2n->blendAmount = 0.0f;
            a2n->blendDelta = 0.0f;
        }
        if (a1n) {
            a1n->blendAmount = t;
            a1n->blendDelta = 0.0f;
        } else
            CAnimManager::BlendAnimation(ped->m_rwObject, 0, set[1], 4.0f);
    } else {
        float t = (float)(s / -0.6100000143051147);
        if (t < 0.0f)
            t = 0.0f;
        else if (1.0f < t)
            t = 1.0f;
        if (a1n) {
            a1n->blendAmount = 0.0f;
            a1n->blendDelta = 0.0f;
        }
        if (a2n) {
            a2n->blendAmount = t;
            a2n->blendDelta = 0.0f;
        } else
            CAnimManager::BlendAnimation(ped->m_rwObject, 0, set[2], 4.0f);
    }
    if (a3n)
        a3n->blendDelta = -4.0f;
}

// 0x710020 target: ?GetId@?$ObjectPool@UCVehiclePoolSlot@@@@QAEHH@Z
template int ObjectPool<CVehiclePoolSlot>::GetId(int);

// 0x71cf80 target: ?Delete@?$ObjectPool@UCVehiclePoolSlot@@@@QAEXPAUCVehiclePoolSlot@@@Z
template void ObjectPool<CVehiclePoolSlot>::Delete(CVehiclePoolSlot*);

// Out-of-line ObjectPool<0xa18>::New (Pool.h) for the vehicle pool.
// 0x71cf20 target: ?New@?$ObjectPool@UCVehiclePoolSlot@@@@QAEPAUCVehiclePoolSlot@@XZ
template CVehiclePoolSlot* ObjectPool<CVehiclePoolSlot>::New();

// the slot of a handle becomes used with the handle's id; firstFree back to the first free slot (Pool.h)
// 0x710040 target: ?SetUsedAt@?$ObjectPool@UCVehiclePoolSlot@@@@QAEXH@Z
template void ObjectPool<CVehiclePoolSlot>::SetUsedAt(int);

// the same, returning the slot (Pool.h)
// 0x71cec0 target: ?NewAt@?$ObjectPool@UCVehiclePoolSlot@@@@QAEPAUCVehiclePoolSlot@@H@Z
template CVehiclePoolSlot* ObjectPool<CVehiclePoolSlot>::NewAt(int);

// 0x71d360
bool IsVehiclePoolPointerValid_71d360(CVehiclePoolSlot* vehicle) {
    return gVehiclePool->IsValidPointer(vehicle);
}

// ---- CVehicle dtor (callees by address, layout by offset)
void RecordVehicleDeleted(CVehicle* v);           // 0x4633e0
void RemoveTxdRef_766090(int slot);               // 0x766090
void ClearBlip(unsigned type, int entity);             // 0x5a52d0
int FindRecord(intptr_t key);                          // 0x56c110
extern CChain gChains[8];                        // 0xc09ae0
// 0x70deb0
void CVehicle::Func_70deb0() {
    int index = FindRecord(MakeEffectId(this, 0xa320));
    if (index >= 0)
        gChains[index].Func_56c930();
    m_bombFlags &= 0x9f;
}

// 0x70def0
void CVehicle::ReleasePickedUpEntityWithWinch() {
    gChains[FindRecord(MakeEffectId(this, 0x1d))].Func_56c140();
}

// 0x70df40
CEntity* CVehicle::QueryPickedUpEntityWithWinch() {
    return gChains[FindRecord(MakeEffectId(this, 0x1d))].held;
}

// 0x70df80
void CVehicle::SetRopeHeightForHeli(float value) {
    gChains[FindRecord(MakeEffectId(this, 0x1d))].m_fWinchHeight = value;
}

// 0x71cff0
CVehicle::~CVehicle() {
    CVehicle* v = this;
    RecordVehicleDeleted(this);
    this->m_nAlarmState = 0;
    if (this->m_nPreviousRemapTxd != -1) {
        this->m_pRemapTexture = 0;
        RemoveTxdRef_766090(this->m_nPreviousRemapTxd);
        this->m_nPreviousRemapTxd = -1;
        this->m_nRemapTxd = -1;
    }
    this->RemoveAllUpgrades();
    ((CEntity*)this)->CEntity::DeleteRwObject(); // 0x543910
    int idx = (char (*)[0xa18])v - (char (*)[0xa18])gVehiclePool->objects;
    ClearBlip(1, gVehiclePool->GetFlagsByte(idx) + (idx << 8));
    CPed* drv = this->m_driver;
    if (drv)
        drv->MarkForRemoval(); // vtable slot 0x54 (0x603fc0)
    for (unsigned short i = 0; i < (unsigned char)(char)v->m_nMaxPassengers; i++) {
        CPed* p = v->m_passengers[i];
        if (p)
            p->MarkForRemoval(); // vtable slot 0x54 (0x603fc0)
    }
    if (this->m_pFire) {
        this->m_pFire->Extinguish();
        this->m_pFire = 0;
    }
    UpdateCarCount(this, 1);
    if (v->m_vehicleFlagBytes[0] & 2) {
        gCarCounts[5] -= 1;
        v->m_vehicleFlagBytes[0] &= 0xfd;
    }
    if (v->m_vehicleFlagBytes[0] & 4) {
        gCarCounts[6] -= 1;
        v->m_vehicleFlagBytes[0] &= 0xfb;
    }
    if ((char)v->m_vehicleSpecialColIndex > -1) {
        gSpecialColVehicles_cb92d8[((char)v->m_vehicleSpecialColIndex)] = 0;
        v->m_vehicleSpecialColIndex = (char)0xff;
    }
    // +0x578, +0x57c, +0x580: three fx systems. Written out, not a loop: the original has three call sites.
    if (v->m_pOverheatParticle) {
        gFxManager.DestroyFxSystem(v->m_pOverheatParticle);
        v->m_pOverheatParticle = 0;
    }
    if (v->m_pFireParticle) {
        gFxManager.DestroyFxSystem(v->m_pFireParticle);
        v->m_pFireParticle = 0;
    }
    if (v->m_pDustParticle) {
        gFxManager.DestroyFxSystem(v->m_pDustParticle);
        v->m_pDustParticle = 0;
    }
    if (this->m_pCustomCarPlate) {
        RwTextureDestroy(this->m_pCustomCarPlate);
        this->m_pCustomCarPlate = 0;
    }
    int r = FindRecord(MakeEffectId(v, 0x1d));
    if (r >= 0)
        gChains[r].Func_56c930();
    if (!(v->m_physicalFlags & 0x20000000) && this->m_fHealth < 250.0)
        CDarkel::RegisterCarBlownUpByPlayer(this, 0);
}
// CVehicle's operator new: a vehicle pool slot
// 0x71d270 target: ??2CVehicle@@SAPAXI@Z
void* CVehicle::operator new(size_t size) { return gVehiclePool->New(); }


// whether p is a live vehicle of the pool that is a train (type 8) or has +0xb0 set
CUpgradeLinks gUpgradeLinks; // 0xbc5e00

// 0x71d320
void VehicleDelete_71d320(void* p) { gVehiclePool->Delete((CVehiclePoolSlot*)p); }

// name: Android CVehicle::AddVehicleUpgrade(int)
// 0x71d740
int CVehicle::AddVehicleUpgrade(int model) {
    CVehicle* vehicle = this;
    CBaseModelInfo* modelInfo = gModelInfos[model];
    int replaced = -1;
    if (!SetVehicleUpgradeFlags(model, (modelInfo->m_nFlags >> 10) & 0x1f, &replaced)) {
        int linked = gUpgradeLinks.FindOtherUpgrade(model);
        unsigned short flags = modelInfo->m_nFlags;
        unsigned char node = (flags >> 10) & 0x1f;
        if (!(flags & 0x100)) {
            replaced = this->GetUpgrade(node);
            AddUpgrade(model, node);
        } else {
            replaced = this->GetReplacementUpgrade(node);
            AddReplacementUpgrade(model, node);
            if (node == 2) {
                this->m_fWheelScale = ((CVehicleModelInfo*)gModelInfos[this->m_modelIndex])->m_fWheelSizeFront;
                AddReplacementUpgrade(model, 5);
                AddReplacementUpgrade(model, 4);
                AddReplacementUpgrade(model, 7);
                if (this->m_nVehicleSubType == 0) {
                    unsigned& vehicleFlags = this->m_nHandlingFlags;
                    if (model == gModelId_93ffe4)
                        vehicleFlags |= 0x100000;
                    else if (!(vehicle->m_pHandling->m_nHandlingFlags & 0x100000))
                        vehicleFlags &= ~0x100000;
                }
            }
        }
        if (linked != -1) {
            unsigned short linkedFlags = gModelInfos[linked]->m_nFlags;
            unsigned char linkedNode = (linkedFlags >> 10) & 0x1f;
            if (!(linkedFlags & 0x100))
                AddUpgrade(linked, linkedNode);
            else
                AddReplacementUpgrade(linked, linkedNode);
        }
    }
    short* entry = &vehicle->m_anUpgrades[0];
    for (int i = 0; i < 15; ++i, ++entry) {
        if (*entry == replaced)
            *entry = -1;
        if (*entry == -1) {
            *entry = (short)model;
            model = -1;
        }
    }
    return replaced; // sic: the original has no return value; the eax it leaves is `replaced` (the script 0x6e7 stores it)
}

// Shape of CPool::IsValidPtr inlined: the separate free-slot return gives the original's `test byte,0x80`
// and puts the shared `return false` block before the vehicle-type test.
static inline bool VehiclePoolIsValidPtr_71df70(ObjectPool<CVehiclePoolSlot>* pool, CVehiclePoolSlot* p) {
    int index = pool->GetIndex(p);
    if (index < 0 || index >= pool->size)
        return false;
    if (pool->flags[index].free)
        return false;
    return true;
}
// 0x71df70
bool IsVehiclePointerValid(CVehicle* p) {
    if (!VehiclePoolIsValidPtr_71df70(gVehiclePool, (CVehiclePoolSlot*)p))
        return false;
    return p->m_nVehicleType == 8 || p->m_pCollisionList.first != 0;
}

// CVehicle's operator delete: back into the vehicle pool
// 0x71d2e0
void VehicleDelete(void* p) { gVehiclePool->Delete((CVehiclePoolSlot*)p); }
// names from gta-reversed (WaterCreatureManager_c, WaterCreature_c): see include/WaterCreatureManager.h
// 0x71e570
WaterCreature_c::WaterCreature_c() { m_pObject = 0; }
// 0x71e590 target: ??1WaterCreature_c@@QAE@XZ
WaterCreature_c::~WaterCreature_c() {}

// every entry onto the free list
// 0x71e6d0
bool WaterCreatureManager_c::Init() {
    for (int i = 0; i < 128; i++)
        freeList.AddToFront((CListLink*)&entries[i]);
    count = 0;
    return true;
}

void WorldRemove(class CEntity* e); // 0x57c480
tWaterCreatureInfo gWaterCreatureInfos[7] = { // 0x94bbf8 (name: Android WaterCreatureManager_c::ms_waterCreatureInfos): by type, ids 0..6 from GetRandomWaterCreatureId
    {&gModelFish1Single, 1, 20, {0, 0}, {4.0f, 10.0f, 0.5f, 3.0f, 1.0f, 3.5f, 0.1f, 0.005f, 8.0f}},
    {&gModelFish2Single, 1, 20, {0, 0}, {4.0f, 10.0f, 0.5f, 3.0f, 1.0f, 3.5f, 0.1f, 0.005f, 8.0f}},
    {&gModelFish3Single, 1, 20, {0, 0}, {4.0f, 10.0f, 0.5f, 3.0f, 1.0f, 3.5f, 0.1f, 0.005f, 8.0f}},
    {&gModelJellyfish, 10, 25, {0, 0}, {0.0f, 20.0f, 0.5f, 5.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}},
    {&gModelJellyfish01, 10, 25, {0, 0}, {0.0f, 20.0f, 0.5f, 5.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}},
    {&gModelTurtle, 1, 2, {0, 0}, {6.0f, 20.0f, 3.0f, 6.0f, 2.0f, 5.0f, 0.07f, 0.005f, 12.0f}},
    {&gModelDolphin, 1, 1, {0, 0}, {8.0f, 30.0f, 8.0f, 10.0f, 4.0f, 7.0f, 0.05f, 0.005f, 20.0f}},
};
bool Func_724f70_71e(CVector* p, float* depth, float* waterZ, float* groundZ); // 0x724f70
int RandomRange(int lo, int hi);                                 // 0x407320
// every second (player stat +0x8e above 50, free entries left): a group placed 25..40 ahead in deep
// water out of view; every used entry updated, finished ones (+0xd) freed with their object
// 0x71f760
void WaterCreatureManager_c::Update(float t) {
    unsigned now;
    if (FindPlayerPed(0)->m_playerData->m_nWaterCoverPerc > 0x32 &&
        (int)((now = gTimeMs) - count) > 1000 && freeList.Func_4b03d0() > 0) {
        count = now;
        CVector p;
        float r = (float)(rand() / 32767.0);
        p.x = (float)(r + r - 1.0);
        r = (float)(rand() / 32767.0);
        p.y = (float)(r + r - 1.0);
        p.z = 0.0f;
        p.Normalise();
        float d = (float)(rand() / 32767.0);
        d = (float)(d * 15.0 + 25.0);
        p.x = d * p.x;
        p.y = d * p.y;
        p.z = d * p.z;
        CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
        p.x = c->x + p.x;
        p.y = c->y + p.y;
        p.z = c->z + p.z;
        float level, b;
        if (!gCamera.IsSphereVisible(&p, 3.0f) && Func_724f70_71e(&p, &level, &b, 0) && level > 4.5f) {
            int type = GetRandomWaterCreatureId();
            if (CanAddWaterCreatureAtPos(type, p)) {
                tWaterCreatureInfo info = gWaterCreatureInfos[type];
                int rnd = RandomRange(info.minCount, info.maxCount);
                int n = freeList.Func_4b03d0() < rnd ? freeList.Func_4b03d0() : rnd;
                CListLink* leader = 0;
                for (int i = 0; i < n; i++) {
                    CListLink* e = freeList.RemoveHead();
                    if (((WaterCreature_c*)e)->Init(type, &p, leader, b, level))
                        usedList.AddToFront(e);
                    else {
                        n = i;
                        freeList.AddToFront(e);
                    }
                    if (!leader)
                        leader = e;
                }
            }
        }
    }
    for (CListLink* e = usedList.head; e;) {
        CListLink* next = e->next;
        ((WaterCreature_c*)e)->Update(t);
        e = next;
    }
    for (CListLink* e = usedList.head; e;) {
        CListLink* next = e->next;
        WaterCreature_c* r = (WaterCreature_c*)e;
        if (r->m_bShouldBeDeleted) {
            g_waterCreatureMan.usedList.Remove(e);
            g_waterCreatureMan.freeList.AddToFront(e);
            WorldRemove(r->m_pObject);
            if (r->m_pObject)
                delete r->m_pObject;
            r->m_pObject = 0;
            gNumTempObjects -= 1;
        }
        e = next;
    }
}

float gHeadlampCoronaScale_71ad = 0.4f; // 0x94bbe4
float gTaillampCoronaScale_71ad = 0.2f; // 0x94bbe8
void RegisterCorona(uintptr_t id, void* entity, unsigned char r, unsigned char g, unsigned char b,
                    unsigned char alpha, CVector* pos, float size, float farClip, unsigned char texture, char flare, char reflection,
                    char checkObstacles, char unk, float angle, char longDistance, float nearClip,
                    char fadeState, float fadeSpeed, char onlyFromBelow, char reflectionDelay); // 0x7310c0

static CVector LampOffset_71ad(CVehicle* vehicle, int index, bool rear) {
    CBaseModelInfo* mi = gModelInfos[vehicle->m_modelIndex];
    return ((CVehicleModelInfo*)mi)->m_pVehicleStruct->m_avDummyPos[index * 2 + (rear ? 1 : 0)]; // index * 0x18 bytes, rear = +0xc
}

static __forceinline bool LampVisibleFromCamera_71ad(CVehicle* vehicle) {
    return gCamera.m_cams[gCamera.m_nActiveCam].GetMode() != 0x10 || FindPlayerVehicle(-1, false) != vehicle;
}

static __forceinline float LampCameraDirection_71ad(CVector* direction, CMatrix* matrix, CVector* offset) {
    CVector worldPosition;
    MultiplyMatrixWithVector(&worldPosition, matrix, offset);
    // the camera's position inline (matrix's once it has one, else the placement's): the original has no call to GetPosition here
    const CVector* camera = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    direction->x = camera->x - worldPosition.x;
    direction->y = camera->y - worldPosition.y;
    direction->z = camera->z - worldPosition.z;
    return direction->NormaliseAndMag();
}

// 0x71ada0
bool CVehicle::DoHeadLightEffect(int index, CMatrix* matrix, bool right, bool disabled) {
    CVehicle* vehicle = this;
    CVehicle* v = vehicle;
    CVector position = LampOffset_71ad(vehicle, index, false);
    if (index == 1 && position.x == 0.0f && position.y == 0.0f && position.z == 0.0f)
        return false;
    float x = position.x;
    CVector forward;
    if (vehicle->m_matrix)
        forward = vehicle->m_matrix->up;
    else {
        forward.x = -sin(vehicle->m_placement.heading);
        forward.y = cos(vehicle->m_placement.heading);
        forward.z = 0.0f;
    }
    position.x += forward.x * 0.05f;
    position.y += forward.y * 0.05f;
    position.z += forward.z * 0.05f;
    if (!right)
        position.x -= x + x;
    CVector direction;
    float distance = LampCameraDirection_71ad(&direction, matrix, &position);
    float facing = direction.y * matrix->up.y + direction.x * matrix->up.x + direction.z * matrix->up.z; // DotProduct inline
    if (!disabled && 0.0f < facing && LampVisibleFromCamera_71ad(vehicle)) {
        float angle = sqrtf(facing);
        bool train = vehicle->m_nVehicleSubType == 6 && vehicle->m_modelIndex != 0x1c1;
        bool cool = (v->m_pHandling->m_nHandlingFlags & 0x400000) != 0;
        uintptr_t id = (uintptr_t)vehicle + (unsigned)right + index * 2;
        float farClip = (float)(gCamera.LODDistMultiplier * 150.0);
        if ((train ? 0.85f : 0.9f) < angle && distance < 40.0f) {
            unsigned char yellow = cool ? 150 : 160;
            RegisterCorona(id + 4, vehicle, yellow, yellow, cool ? 195 : 140, 255, &position,
                           train ? 0.3f : 0.075f, farClip, 4, 0, 0, 0, 0, angle, 0, 0.3f, 0, 15.0f, 0, 0);
        }
        float brightness = (float)(angle * 0.5 + 0.30000001192092896);
        float size = (float)(angle * gHeadlampCoronaScale_71ad * (1.0 - distance / 150.0));
        if (train) {
            brightness *= 2.0f;
            if (1.0f < brightness)
                brightness = 1.0f;
            size *= 4.0f;
        }
        int rg = (int)(brightness * (cool ? 190.0 : 210.0));
        int blue = (int)(brightness * (cool ? 255.0 : 195.0));
        RegisterCorona(id, vehicle, (unsigned char)rg, (unsigned char)rg, (unsigned char)blue, 128, &position, size, farClip, 1, 0, 1, 0, 0,
                       angle, 0, 0.5f, 0, 15.0f, 0, 0);
    }
    return !disabled;
}

// 0x71bb90
bool CVehicle::DoTailLightEffect(int index, CMatrix* matrix, bool right, bool disabled,
                              unsigned mode, bool lights) {
    CVehicle* vehicle = this;
    CVehicle* v = vehicle;
    short model = vehicle->m_modelIndex;
    if ((model == 0x1b7 || model == 0x1db) && ((CAutomobile*)v)->m_damageManager.GetPanelStatus(6))
        return false;
    CVector position = LampOffset_71ad(vehicle, index, true);
    if (index == 1 && position.x == 0.0f && position.y == 0.0f && position.z == 0.0f)
        return false;
    if (!right)
        position.x = -position.x;
    CVector direction;
    float distance = LampCameraDirection_71ad(&direction, matrix, &position);
    float facing = -(direction.y * matrix->up.y + direction.x * matrix->up.x + direction.z * matrix->up.z); // DotProduct inline
    if (disabled || !(0.0f < facing) || !LampVisibleFromCamera_71ad(vehicle))
        return false;
    float brightness = (float)(facing * 0.5 + 0.20000000298023224);
    float size = (float)(facing * gTaillampCoronaScale_71ad * (1.0 - distance / 150.0));
    if (vehicle->m_nVehicleSubType == 6 && model != 0x1c1) {
        brightness *= 3.0f;
        if (1.0f < brightness)
            brightness = 1.0f;
        size *= 4.0f;
    }
    float angle = sqrtf(facing);
    bool braking = 0.0f < vehicle->m_brakePedal && !(v->m_vehicleFlagBytes[0] & 0x20) && vehicle->m_driver != 0;
    int red = 0;
    if (braking)
        red = (int)(brightness * 128.0);
    else if (lights)
        red = (int)(brightness * 96.0);
    uintptr_t id = MakeEffectId(vehicle, (unsigned)right + 8 + index * 2);
    float farClip = (float)(gCamera.LODDistMultiplier * 150.0);
    RegisterCorona(id, vehicle, (unsigned char)red, 0, 0, 128, &position, size, farClip, 1, 0, 1, 0, 0,
                   angle, 0, 0.5f, 0, 15.0f, 0, 0);
    return braking || lights;
}

extern int gNumTempVerts;                                                     // 0xced22c
extern int gNumTempIndices;                                                   // 0xced2a0

static unsigned VehicleBeamColour_71b(float dot) {
    double opacity = (1.0 - fabs(dot)) * 32.0;
    int quantized;
    __asm {
        fld opacity
        fistp quantized
    }
    return ((unsigned)quantized << 24) | 0xffffff;
}

static CVector VehicleBeamOffset_71b(const CVector& point, const CVector& direction, float amount) {
    CVector offset = CVector(
        point.x + direction.x * amount,
        point.y + direction.y * amount,
        point.z + direction.z * amount);
    return offset;
}

// 0x71b1b0
void CBike::RenderLights(int index, CMatrix* matrix, char side) {
    CVehicle* vehicle = (CVehicle*)this;
    CVector offset = LampOffset_71ad(vehicle, index, false);
    if (index == 1 && offset.x == 0.0f && offset.y == 0.0f && offset.z == 0.0f)
        return;
    CVector start;
    MultiplyMatrixWithVector(&start, matrix, &offset);
    if (!(unsigned char)side) {
        start.x -= (offset.x + offset.x) * matrix->right.x;
        start.y -= (offset.x + offset.x) * matrix->right.y;
        start.z -= (offset.x + offset.x) * matrix->right.z;
    }
    const CVector* camera = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    CVector view = CVector(camera->x - start.x, camera->y - start.y, camera->z - start.z);
    view.NormaliseAndMag();
    float facing = DotProduct(view, matrix->up);

    gRwEngineInstance->dOpenDevice.fpRenderStateSet(8, (void*)(intptr_t)0);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(6, (void*)(intptr_t)1);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xc, (void*)(intptr_t)1);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(10, (void*)(intptr_t)5);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xb, (void*)(intptr_t)2);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(7, (void*)(intptr_t)2);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(1, (void*)(intptr_t)0);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0x14, (void*)(intptr_t)1);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0x1d, (void*)(intptr_t)5);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0x1e, (void*)(intptr_t)0);

    float tilt = vehicle->m_modelIndex == 0x212 ? 0.5f : 0.15f;
    CVector direction = VehicleBeamOffset_71b(matrix->up, matrix->at, -tilt);
    direction.Normalise();
    CVector perpendicular;
    perpendicular = CrossProduct(direction, view);
    perpendicular.Normalise();
    start = VehicleBeamOffset_71b(start, matrix->up, -0.1f);

    // the beam's five vertices are CIm3DVertex records of the temp buffer (pos at +0, colour at +0x18)
    CIm3DVertex* vertices = gTempVerts;
    vertices[0].pos = VehicleBeamOffset_71b(start, perpendicular, -0.05f);
    vertices[1].pos = VehicleBeamOffset_71b(start, perpendicular, 0.05f);
    CVector end = VehicleBeamOffset_71b(start, direction, 3.0f);
    vertices[2].pos = VehicleBeamOffset_71b(end, perpendicular, -0.5f);
    vertices[3].pos = VehicleBeamOffset_71b(end, perpendicular, 0.5f);
    vertices[4].pos = VehicleBeamOffset_71b(start, direction, 0.2f);
    unsigned colour = VehicleBeamColour_71b(facing);
    vertices[0].color = colour;
    vertices[1].color = colour;
    vertices[2].color = 0xffffff;
    vertices[3].color = 0xffffff;
    vertices[4].color = colour;
    static const unsigned short indices[12] = {0, 1, 4, 1, 3, 4, 2, 3, 4, 0, 2, 4};
    memcpy(gTempIndices, indices, sizeof indices);
    gNumTempIndices = 12;
    gNumTempVerts = 5;
    if (RwIm3DTransform(vertices, 5, 0, 0x18)) {
        RwIm3DRenderIndexedPrimitive(3, gTempIndices, gNumTempIndices);
        RwIm3DEnd();
    }

    gRwEngineInstance->dOpenDevice.fpRenderStateSet(1, (void*)(intptr_t)0);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(8, (void*)(intptr_t)1);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(6, (void*)(intptr_t)1);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(10, (void*)(intptr_t)5);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xb, (void*)(intptr_t)6);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xc, (void*)(intptr_t)0);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0x14, (void*)(intptr_t)2);
}

void StoreVehicleLightShadow_74bdc0(CVehicle* vehicle, uintptr_t idOffset, void* texture, CVector* pos,
                                    float frontX, float frontY, float sideX, float sideY, unsigned char r, unsigned char g,
                                    unsigned char b, float rearRange); // 0x74bdc0

static CVector FlatLightAxis_71b(const CVector& axis) {
    float scale = axis.x * axis.x + axis.y * axis.y;
    if (scale != 0.0f)
        scale = 1.0f / sqrtf(scale);
    CVector flat = CVector(scale * axis.x, scale * axis.y, 0.0f);
    return flat;
}

// 0x71b7b0
void CVehicle::DoHeadLightReflectionSingle(CMatrix* matrix, bool right) {
    CVehicle* vehicle = this;
    CVector offset = LampOffset_71ad(vehicle, 0, false);
    if (!right)
        offset.x = -offset.x;
    CVector front = FlatLightAxis_71b(matrix->up);
    CVector side = FlatLightAxis_71b(matrix->right);
    float halfWidth = (float)(fabsf(offset.x) * 4.0);
    if (vehicle->m_nVehicleSubType == 9 || vehicle->m_modelIndex == 0x1d7)
        halfWidth = 1.25f;
    float length = halfWidth * 2.0f;
    float distance = offset.y + (1.0f + length);
    CVector point = *vehicle->GetPosition();
    point.x += front.x * distance;
    point.y += front.y * distance;
    point.z += 2.0f;
    point.x += side.x * offset.x;
    point.y += side.y * offset.x;
    StoreVehicleLightShadow_74bdc0(vehicle, MakeEffectId(vehicle, 0x16), gShadowTextures[7], &point,
                                   front.x * length, front.y * length, front.y * halfWidth, -front.x * halfWidth, 45, 45, 45, 7.0f);
}

// 0x71b9c0
void CVehicle::DoHeadLightReflectionTwin(CMatrix* matrix) {
    CVehicle* vehicle = this;
    CVector offset = LampOffset_71ad(vehicle, 0, false);
    CVector point = this->m_matrix ? this->m_matrix->pos : *this->m_placement.GetPos(); // GetPosition() inlined: matrix ? &matrix->pos : &coords
    CVector front = FlatLightAxis_71b(matrix->up);
    float halfWidth = (float)(offset.x * 4.0);
    float length = (float)(halfWidth * 2.0);
    float distance = offset.y + (float)(1.0 + length);
    point.x += front.x * distance;
    point.y += front.y * distance;
    point.z += 2.0f;
    StoreVehicleLightShadow_74bdc0(vehicle, MakeEffectId(vehicle, 0x16), gShadowTextures[6], &point,
                                   front.x * length, front.y * length, front.y * halfWidth, -front.x * halfWidth, 45, 45, 45, 7.0f);
}

// 0x71bb30
void CVehicle::DoHeadLightReflection(CMatrix* matrix, unsigned char mode, bool left, bool right) {
    if (mode & 1) {
        if (left && right)
            DoHeadLightReflectionTwin(matrix);
        else if (left)
            DoHeadLightReflectionSingle(matrix, false);
        else if (right)
            DoHeadLightReflectionSingle(matrix, true);
    } else if (this->m_modelIndex == 0x214)
        DoHeadLightReflectionTwin(matrix);
    else
        DoHeadLightReflectionSingle(matrix, true);
}

extern char gForceVehicleLightsOff;                  // 0xcb92e8
float gVehicleBrakeLightR_71b = 0.1f; // 0x94bbec
float gVehicleBrakeLightG_71b = 0.02f; // 0x94bbf0
float gVehicleBrakeLightB_71b = 0.02f; // 0x94bbf4

// 0x71be90
void CVehicle::DoVehicleLights(CMatrix* matrix, unsigned mode) {
    if (gForceVehicleLightsOff)
        return;
    CVehicle* vehicle = this;
    CAutomobile* v = (CAutomobile*)this;
    bool desired = this->Func_70f900();
    unsigned char& flags = this->m_vehicleFlagBytes[0];
    // the original re-reads m_typeStatus / m_nVehicleSubType at each test instead of keeping them
    // in locals ([esi+0x36] three times, [esi+0x594] six times)
    if (desired != ((flags & 0x40) != 0) && (vehicle->m_typeStatus & 0xf8) != 0x28) {
        if ((vehicle->m_typeStatus & 0xf8) == 0x20 && vehicle->m_nVehicleSubType != 6) {
            if (flags & 0x40) {
                // the original's |dx| + |dy| is an ABS macro over the whole difference: each arm
                // re-reads both positions and a 0.0f stays in the FPU (no fabs instruction, no temp).
                if (ABS_DVL(PLACEABLE_POS(&gCamera)->x - PLACEABLE_POS(vehicle)->x) +
                        ABS_DVL(PLACEABLE_POS(&gCamera)->y - PLACEABLE_POS(vehicle)->y) > 100.0)
                    flags &= 0xbf;
            }
        } else {
            flags = (flags & 0xbf) | ((unsigned)desired << 6);
        }
    }
    unsigned override = (unsigned char)(char)v->m_bombFlags >> 3 & 3;
    bool force = override == 2;
    bool flashOff = false;
    if (override == 1)
        flags &= 0xbf;
    unsigned short timed = this->m_nAlarmState;
    if (timed != 0 && timed != 0xffff && (vehicle->m_typeStatus & 0xf8) != 0x28) {
        if (gTimeMs & 0x100) {
            force = true;
        } else {
            flashOff = true;
            force = false;
        }
    }
    if (vehicle->m_modelIndex == 0x1dd && (vehicle->m_typeStatus & 0xf8) != 0x28 && (flags & 0x10)) {
        float& opening = v->m_fPropRotate; // model 0x1dd is a car (gta-reversed does the same in CVehicle::DoVehicleLights)
        if ((flags & 0x40) || force || this->HasActiveAlarm()) {
            float rotation = (float)(opening + gTimeStep * (double)0.01f);
            if (rotation > (double)(PI * 2.0f / 9.0f))
                rotation = (PI * 2.0f / 9.0f);
            opening = rotation;
            if (rotation < (PI * 2.0f / 9.0f))
                return;
        } else if (opening > 0.0f) {
            float rotation = (float)(opening - gTimeStep * (double)0.01f);
            if (rotation < 0.0f)
                rotation = 0.0f;
            opening = rotation;
        }
    }
    unsigned char& visible = this->m_nRenderLightsFlags;
    visible &= 0xf0;
    CDamageManager* damage = this->m_nVehicleType == 0 ? &v->m_damageManager : 0;
    bool bothSides = (mode & 1) != 0;
    bool ignoreDamage = (mode & 4) != 0;
    bool headRight = ignoreDamage || (damage && damage->GetLightStatus(1) == 0);
    bool headLeft = bothSides && (ignoreDamage || (damage && damage->GetLightStatus(0) == 0));
    bool rearRight = ignoreDamage || (damage && damage->GetLightStatus(3) == 0);
    bool rearLeft = bothSides && (ignoreDamage || (damage && damage->GetLightStatus(3) == 0));
    if (mode & 0x10)
        headRight = headLeft = false;
    if (mode & 0x20)
        rearRight = rearLeft = false;
    if (!(flags & 0x10))
        return;

    bool lampsOn = (flags & 0x40) || force;
    if (!lampsOn && !flashOff) {
        // Tail lights only. The original has this block a second time in the lit path (0x71caed), so the
        // `lights` argument is a constant here (0) and 1 there; it is not one shared call with a variable.
        visible = (visible & ~4) | (((unsigned char)DoTailLightEffect(0, matrix, true, !rearRight, mode, false) << 2) & 4);
        if (visible & 4)
            DoTailLightEffect(1, matrix, true, !rearRight, mode, false);
        if (bothSides) {
            visible = (visible & ~8) | (((unsigned char)DoTailLightEffect(0, matrix, false, !rearLeft, mode, false) << 3) & 8);
            if (visible & 8)
                DoTailLightEffect(1, matrix, false, !rearLeft, mode, false);
        }
        return;
    }
    // the original stores the returned bit like a one-bit field (xor/and/xor, not a plain or)
    visible = (visible & ~1) | ((unsigned char)DoHeadLightEffect(0, matrix, true, flashOff || !headRight) & 1);
    visible = (visible & ~2) | (((unsigned char)DoHeadLightEffect(0, matrix, false, flashOff || !headLeft) << 1) & 2);
    // The second head lamp is not a loop in the original: the nacelle block is written (and emitted)
    // twice, once per side, with `right` and the lamp id folded in (0x71c354.. and 0x71c706..).
    if (visible & 1) { // right
        CVector position = LampOffset_71ad(vehicle, 1, false);
        if (!(position.x == 0.0f && position.y == 0.0f && position.z == 0.0f)) {
            CVector direction;
            if (vehicle->m_matrix)
                direction = vehicle->m_matrix->up;
            else {
                direction.x = -sin(vehicle->m_placement.heading);
                direction.y = cos(vehicle->m_placement.heading);
                direction.z = 0.0f;
            }
            // the operators inline: the original keeps the scaled vector in its own 12-byte temporary
            position += direction * 0.05f;
            float distance = LampCameraDirection_71ad(&direction, matrix, &position);
            float facing = direction.y * matrix->up.y + direction.x * matrix->up.x + direction.z * matrix->up.z; // DotProduct inline
            if (!(flashOff || !headRight) && facing > 0.0f && LampVisibleFromCamera_71ad(vehicle)) {
                // the original re-reads the handling flags and the type at each use instead of keeping
                // `cool` / `train` locals (the [esi+0x384] / [esi+0x594] tests repeat per use)
                float angle = sqrtf(facing);
                if (angle > (vehicle->m_nVehicleSubType == 6 && vehicle->m_modelIndex != 0x1c1 ? 0.85f : 0.9f) && distance < 40.0f) {
                    RegisterCorona(MakeEffectId(vehicle, 7), vehicle,
                                   (v->m_pHandling->m_nHandlingFlags & 0x400000) ? 150 : 160,
                                   (v->m_pHandling->m_nHandlingFlags & 0x400000) ? 150 : 160,
                                   (v->m_pHandling->m_nHandlingFlags & 0x400000) ? 195 : 140, 255, &position,
                                   (vehicle->m_nVehicleSubType == 6 && vehicle->m_modelIndex != 0x1c1) ? 0.3f : 0.075f,
                                   (float)(gCamera.LODDistMultiplier * 150.0), 4, 0, 0, 0, 0, angle, 0, 0.3f, 0, 15.0f, 0, 0);
                }
                float brightness = (float)(angle * 0.5 + (double)0.3f);
                float size = (float)(angle * gHeadlampCoronaScale_71ad * (1.0 - distance / 150.0));
                if (vehicle->m_nVehicleSubType == 6 && vehicle->m_modelIndex != 0x1c1) {
                    brightness *= 2.0f;
                    if (brightness > 1.0f)
                        brightness = 1.0f;
                    size *= 4.0f;
                }
                int redGreen;
                if (v->m_pHandling->m_nHandlingFlags & 0x400000)
                    redGreen = (int)(190.0 * brightness);
                else
                    redGreen = (int)(210.0 * brightness);
                int blue = (int)(((v->m_pHandling->m_nHandlingFlags & 0x400000) ? 255.0 : 195.0) * brightness);
                RegisterCorona(MakeEffectId(vehicle, 3), vehicle, redGreen, redGreen, blue, 128, &position, size,
                               (float)(gCamera.LODDistMultiplier * 150.0), 1, 0, 1, 0, 0, angle, 0, 0.5f, 0, 15.0f, 0, 0);
            }
        }
    }
    if (visible & 2) { // left
        CVector position = LampOffset_71ad(vehicle, 1, false);
        if (!(position.x == 0.0f && position.y == 0.0f && position.z == 0.0f)) {
            CVector direction;
            if (vehicle->m_matrix)
                direction = vehicle->m_matrix->up;
            else {
                direction.x = -sin(vehicle->m_placement.heading);
                direction.y = cos(vehicle->m_placement.heading);
                direction.z = 0.0f;
            }
            float x = position.x;
            position += direction * 0.05f;
            position.x -= x + x;
            float distance = LampCameraDirection_71ad(&direction, matrix, &position);
            float facing = direction.y * matrix->up.y + direction.x * matrix->up.x + direction.z * matrix->up.z;
            if (!(flashOff || !headLeft) && facing > 0.0f && LampVisibleFromCamera_71ad(vehicle)) {
                // the original re-reads the handling flags and the type at each use instead of keeping
                // `cool` / `train` locals (the [esi+0x384] / [esi+0x594] tests repeat per use)
                float angle = sqrtf(facing);
                if (angle > (vehicle->m_nVehicleSubType == 6 && vehicle->m_modelIndex != 0x1c1 ? 0.85f : 0.9f) && distance < 40.0f) {
                    RegisterCorona(MakeEffectId(vehicle, 6), vehicle,
                                   (v->m_pHandling->m_nHandlingFlags & 0x400000) ? 150 : 160,
                                   (v->m_pHandling->m_nHandlingFlags & 0x400000) ? 150 : 160,
                                   (v->m_pHandling->m_nHandlingFlags & 0x400000) ? 195 : 140, 255, &position,
                                   (vehicle->m_nVehicleSubType == 6 && vehicle->m_modelIndex != 0x1c1) ? 0.3f : 0.075f,
                                   (float)(gCamera.LODDistMultiplier * 150.0), 4, 0, 0, 0, 0, angle, 0, 0.3f, 0, 15.0f, 0, 0);
                }
                float brightness = (float)(angle * 0.5 + (double)0.3f);
                float size = (float)(angle * gHeadlampCoronaScale_71ad * (1.0 - distance / 150.0));
                if (vehicle->m_nVehicleSubType == 6 && vehicle->m_modelIndex != 0x1c1) {
                    brightness *= 2.0f;
                    if (brightness > 1.0f)
                        brightness = 1.0f;
                    size *= 4.0f;
                }
                int redGreen;
                if (v->m_pHandling->m_nHandlingFlags & 0x400000)
                    redGreen = (int)(190.0 * brightness);
                else
                    redGreen = (int)(210.0 * brightness);
                int blue = (int)(((v->m_pHandling->m_nHandlingFlags & 0x400000) ? 255.0 : 195.0) * brightness);
                RegisterCorona(MakeEffectId(vehicle, 2), vehicle, redGreen, redGreen, blue, 128, &position, size,
                               (float)(gCamera.LODDistMultiplier * 150.0), 1, 0, 1, 0, 0, angle, 0, 0.5f, 0, 15.0f, 0, 0);
            }
        }
    }
    visible = (visible & ~4) | (((unsigned char)DoTailLightEffect(0, matrix, true, flashOff || !rearRight, mode, true) << 2) & 4);
    if (visible & 4)
        DoTailLightEffect(1, matrix, true, flashOff || !rearRight, mode, true);
    if (bothSides) {
        visible = (visible & ~8) | (((unsigned char)DoTailLightEffect(0, matrix, false, flashOff || !rearLeft, mode, true) << 3) & 8);
        if (visible & 8)
            DoTailLightEffect(1, matrix, false, flashOff || !rearLeft, mode, true);
    }
    if (flashOff)
        return;
    if (vehicle->m_nVehicleSubType != 6)
        DoHeadLightReflection(matrix, (unsigned char)mode, headLeft, headRight);
    const CVector& position = *PLACEABLE_POS(vehicle); // GetPosition inline
    const CVector& front = matrix->up;
    if (headLeft || headRight) {
        float* velocity = (&vehicle->m_vecMoveSpeed.x);
        bool stationary = velocity[0] * velocity[0] + velocity[1] * velocity[1] < 0.20249998569488525;
        AddLight(1, position, front, 20.0f, 1.0f, 1.0f, 1.0f, stationary, 0, 0);
    }
    if ((rearRight || rearLeft) && this->m_brakePedal > 0.0f && !(flags & 0x20) && this->m_driver) {
        CVector back = CVector(-front.x, -front.y, -front.z);
        CVector point; // position - 4 * front, inline
        point.x = position.x - 4.0f * front.x;
        point.y = position.y - 4.0f * front.y;
        point.z = position.z - 4.0f * front.z;
        AddLight(1, point, back, 10.0f,
                 gVehicleBrakeLightR_71b, gVehicleBrakeLightG_71b, gVehicleBrakeLightB_71b, 0, 0, vehicle);
    }
}

// 0x71ab90
void CVehicle::ProcessSirenAndHorn(bool enabled) {
    short model = this->m_modelIndex;
    int& horn = this->m_hornTimer;
    switch (model) {
        case 407:
        case 416:
        case 423:
        case 427:
        case 430:
        case 433:
        case 490:
        case 523:
        case 528:
        case 596:
        case 597:
        case 598:
        case 599:
        case 601: {
            int index = gPads[0].HornHistoryIndex;
            int previous = (index + 4) % 5;
            if (gPads[0].HornHistory[index]) {
                if (gPads[0].HornHistory[previous] && gPads[0].HornHistory[(index + 3) % 5]) {
                    horn = 1;
                    return;
                }
            } else if (gPads[0].HornHistory[previous] && !gPads[0].HornHistory[(index + 1) % 5]) {
                horn = 0;
                m_vehicleLowerFlagBytes[1] ^= 0x80;
                return;
            }
            horn = 0;
            return;
        }
    }
    if ((unsigned char)enabled) {
        unsigned short value = this->m_nAlarmState;
        if (value == 0 || value == 0xffff || (m_typeStatus & 0xf8) == 0x28)
            horn = gPads[0].GetHorn() ? 1 : 0;
    }
}

// 0x71e250
int CVehicleAnimGroup::Func_71e250(int animation) {
    switch (animation) {
        case 0x15f:
        case 0x160:
        case 0x161:
        case 0x162: animation = 0; break;
        case 0x163:
        case 0x164: animation = 1; break;
        case 0x165:
        case 0x166: animation = 2; break;
        case 0x167:
        case 0x168:
        case 0x16b: animation = 3; break;
        case 0x169:
        case 0x16a: animation = 4; break;
        case 0x16c:
        case 0x16d:
        case 0x16e: animation = 5; break;
        case 0x16f:
        case 0x170: animation = 6; break;
        case 0x171:
        case 0x172: animation = 7; break;
        case 0x173:
        case 0x174: animation = 8; break;
        case 0x175:
        case 0x176: animation = 9; break;
        case 0x177:
        case 0x178: animation = 10; break;
        case 0x17a:
        case 0x17b: animation = 11; break;
        case 0x17c:
        case 0x17d: animation = 12; break;
        case 0x17e:
        case 0x17f: animation = 13; break;
        case 0x180:
        case 0x181: animation = 14; break;
        case 0x182: animation = 15; break;
        case 0x183:
        case 0x184: animation = 16; break;
        case 0x185:
        case 0x186: animation = 17; break;
    }
    const float mask = (float)pow(2.0, (double)animation);
    if (groupMask & (int)mask)
        return group[1];
    return group[0];
}

// a per-anim time of the group (+0xc 0x15f..0x16b, +0x14 0x175..0x178, +0x18 0x17a / 0x17b, +0x10 0x180 /
// 0x181, +0x1c 0x183 / 0x184), else 0
// 0x71e3d0
float CVehicleAnimGroup::GetAnimTime_71e3d0(int animation) {
    switch (animation) {
        case 0x15f:
        case 0x160:
        case 0x161:
        case 0x162:
        case 0x163:
        case 0x164:
        case 0x165:
        case 0x166:
        case 0x167:
        case 0x168:
        case 0x169:
        case 0x16a:
        case 0x16b:
            return generalTiming[0]; // +0xc get in
        case 0x180:
        case 0x181:
            return generalTiming[1]; // +0x10 jump out
        case 0x175:
        case 0x176:
        case 0x177:
        case 0x178:
            return generalTiming[2]; // +0x14 get out
        case 0x17a:
        case 0x17b:
            return generalTiming[3]; // +0x18 car jack
        case 0x183:
        case 0x184:
            return generalTiming[4]; // +0x1c fall out
        case 0x185:
        case 0x186:
        default:
            return 0.0f;
    }
}

// the entry point offset (+0x40, 12 bytes each); a zero one is taken first from the end of the
// first sequence of its anim (index 0..6: 0x167, 0x169, 0x16b, 0x175, 0x177, 0x17a, 0x17b)
// 0x71e460
CVector CVehicleAnimGroup::GetEntryPoint_71e460(int index) {
    CVector* p = (CVector*)m_offsets + index;
    float sum = p->x * p->x + p->y * p->y + p->z * p->z;
    if (sum == 0.0f) {
        int anim;
        switch (index) {
            case 0: anim = 0x167; break;
            case 1: anim = 0x169; break;
            case 2: anim = 0x16b; break;
            case 3: anim = 0x175; break;
            case 4: anim = 0x177; break;
            case 5: anim = 0x17a; break;
            case 6: anim = 0x17b; break;
            default: anim = 0; break; // sic: the original reads its spilled sum (0.0f here) back
        }
        int group = Func_71e250(anim);
        CAnimBlendHierarchy* hier = CAnimManager::GetAnimAssociation(group, anim)->hier;
        CAnimBlendSequence* seq = hier->seqs;
        CAnimManager::UncompressAnimation(hier);
        short n = seq->numFrames;
        if (n > 0) {
            union {
                unsigned char byte;
                struct {
                    unsigned char b0 : 1;
                    unsigned char b1 : 1;
                } bits;
            } flags;
            flags.byte = (unsigned char)seq->flags;
            int last = n - 1;
            KeyFrameTrans* frame;
            if (flags.bits.b1) {
                frame = &((KeyFrameTrans*)seq->frames)[last];
            } else {
                frame = (KeyFrameTrans*)&((KeyFrame*)seq->frames)[last];
            }
            *p = frame->trans; // sic for 0x14-byte frames (past the frame)
        }
    }
    return *p;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
float g_94b9c8 = 0.0004f; // 0x94b9c8
// 0x89c830 target: ??__Eg_cb9220@@YAXXZ
float g_cb9220 = g_94b9c8 * 10.0; // 0xcb9220
float g_94bb2c = 0.0004f; // 0x94bb2c
// 0x89c850 target: ??__Eg_cb9320@@YAXXZ
float g_cb9320 = g_94bb2c * 10.0; // 0xcb9320

// global collision models (static initializers)
// 0x89c870 target: ??__EgColModel@@YAXXZ
// 0x89de80 target: ??__FgColModel@@YAXXZ
CColModel gColModel[4]; // 0xcb9338
// 0x89c8a0 target: ??__EgColModel_cb93f8@@YAXXZ
// 0x89dea0 target: ??__FgColModel_cb93f8@@YAXXZ
CColModel gColModel_cb93f8; // 0xcb93f8
// 0x89c8c0 target: ??__EgColData_cb9428@@YAXXZ
CColData gColData_cb9428; // 0xcb9428 its data: one sphere (the scratch sphere below)
// 0x89c920 target: ??__Eg_waterCreatureMan@@YAXXZ
// 0x89ded0 target: ??__Fg_waterCreatureMan@@YAXXZ
WaterCreatureManager_c g_waterCreatureMan; // 0xcba5c8
CColSphere gColSphere_cb9324; // 0xcb9324

// 0x70a970 target: ??0CRideAnimData@@QAE@XZ
CRideAnimData::CRideAnimData() {
    barSteerAngle = 0.0f;
    animGroup = 0;
    leanAngle = 0.0f;
    desiredLeanAngle = 0.0f;
    leanFwd = 0.0f;
    animLeanLeft = 0.0f;
    animLeanFwd = 0.0f;
}

// 0x70c6d0
void CVehicle::UpdatePreviousDriver() {
    if (this->m_driver) {
        if (!(this->m_vehicleLowerFlagBytes[0] & 0x20) && (this->m_bombFlags & 7) == 5) {
            this->m_wBombTimer = 1000;
            this->m_pWhoDetonatedMe = this->m_pWhoInstalledBombOnMe;
            if (this->m_pWhoDetonatedMe)
                this->m_pWhoDetonatedMe->RegisterReference(&this->m_pWhoDetonatedMe);
        }
        this->m_vehicleLowerFlagBytes[0] |= 0x20;
    } else {
        this->m_vehicleLowerFlagBytes[0] &= ~0x20;
    }
}


// 0x71fa90 target: ??0CPosWithFixedPoint@@QAE@MMMCC@Z
CPosWithFixedPoint::CPosWithFixedPoint(float x, float y, float z, signed char a, signed char b)
    : x(x), y(y), z(z), field_c(a), field_d(b) {}

// 0x71fba0
void CPosWithFixedPoint::Func_71fba0() {
    x = 0.0f;
    y = 1.0f;
    z = 0.0f;
    field_c = field_d = 0;
}

// 0x71fbc0
float CPosWithFixedPoint::GetY() { return y; }

// 0x71fbd0
float CPosWithFixedPoint::GetZ() { return z; }

// 0x71fbe0
float CPosWithFixedPoint::Func_71fbe0() {
    return (float)(field_c * 0.015625);
}

// 0x71fc00
float CPosWithFixedPoint::Func_71fc00() {
    return (float)(field_d * 0.015625);
}


// 0x70e300
long double CVehicle::GetFiringRateMultiplier() {
    CVehicle* param_1 = this;
    if (param_1->m_nVehicleSubType == 4) {
        float result = (float)*(&((CPlane*)param_1)->m_nFiringMultiplier) * (float)0.0625;
        return (long double)result;
    }
    if (param_1->m_nVehicleSubType == 3) {
        float result = (float)*(&((CHeli*)param_1)->m_nFiringMultiplier) * (float)0.0625;
        return (long double)result;
    }
    return (long double)1;
}

// 0x711c40
// shape from the asm: v+0x14 is a float* (0 = use this+4 as the base), the base is the
// per-axis offset; fVar3 / fVar4 are the two dot products, both tested against 0
unsigned char CVehicle::Func_711c40(float param_2, float param_3) {
    CMatrixLink* p = this->m_matrix;
    CVector* base = p ? &p->pos : m_placement.GetPos();
    float fX = param_2 - base->x;
    CVector* base2 = p ? &p->pos : m_placement.GetPos();
    float fY = param_3 - base2->y;
    CMatrix* q = p;
    float fVar3 = fY * q->up.y + fX * q->up.x + q->up.z * 0.0;
    float fVar4 = fY * q->right.y + fX * q->right.x + q->right.z * 0.0;
    if (this->m_nVehicleType == 9) {
        if (0.0 < fVar3)
            return 0;
        return 2;
    }
    if (0.0 < fVar3)
        return 0.0 < fVar4 ? 1 : 0;
    return 0.0 < fVar4 ? 3 : 2;
}

// 0x71fac0
void Func_71fac0(CPosWithFixedPoint* out, CPosWithFixedPoint from, CPosWithFixedPoint to, float t) {
    double fVar1;

    out->field_c = 0;
    out->field_d = 0;
    fVar1 = 1.0 - t;
    out->x = to.x * t + from.x * fVar1;
    out->y = to.y * t + from.y * fVar1;
    out->z = to.z * t + from.z * fVar1;
    return;
}

CPosWithFixedPoint* DraftFunc_70ad60_71fb10(CPosWithFixedPoint* out, CPosWithFixedPoint from, CPosWithFixedPoint to, float t); // 0x71fb10
CEntity* PickTargetForHeatSeekingMissile(CVector pos, CVector dir, float maxRatio, CEntity* exclude, int favourAir, CEntity* preferred); // 0x772c40

// 0x71fc50
void Func_71fc50(Sample20* param_1, Sample20* param_2, Sample20* param_3, float* param_4) {
    short sVar1;
    float fVar2;
    Sample20* psVar3;
    short sVar4;
    short sVar5;
    short sVar6;
    int iVar7;
    int iVar9;
    int iVar10;
    int iDelta;
    short sVar11;
    CPosWithFixedPoint local_24;
    float local_14;
    float local_10;
    int local_c;
    int local_8;

    psVar3 = param_1;
    sVar1 = param_2->field_0;
    local_10 = param_1->pos.y;
    sVar4 = param_3->field_0;
    local_14 = param_1->pos.z;
    if (sVar1 == sVar4) {
        if (param_1->field_0 != sVar1) goto LAB_0071fe53;
        sVar1 = param_2->field_2;
        sVar4 = param_3->field_2;
        sVar5 = sVar1;
        if (sVar4 <= sVar1) {
            sVar5 = sVar4;
        }
        if (sVar4 < sVar1) {
            sVar4 = sVar1;
        }
        iVar9 = (int)param_1->field_2;
        if ((iVar9 <= sVar5) || (sVar4 <= iVar9)) goto LAB_0071fe53;
        iDelta = iVar9 - sVar1;
        if (iDelta < 0) {
            iDelta = sVar1 - iVar9;
        }
        fVar2 = (float)iDelta / (float)((int)sVar4 - (int)sVar5);
    } else {
        sVar5 = param_2->field_2;
        sVar6 = param_3->field_2;
        if (sVar5 == sVar6) {
            if (param_1->field_2 != sVar5) goto LAB_0071fe53;
            sVar5 = sVar1;
            if (sVar4 <= sVar1) {
                sVar5 = sVar4;
            }
            sVar6 = sVar1;
            if (sVar1 <= sVar4) {
                sVar6 = sVar4;
            }
            iVar9 = (int)param_1->field_0;
            if ((iVar9 <= sVar5) || (sVar6 <= iVar9)) goto LAB_0071fe53;
            iDelta = iVar9 - sVar1;
            if (iDelta < 0) {
                iDelta = sVar1 - iVar9;
            }
            fVar2 = (float)iDelta / (float)((int)sVar6 - (int)sVar5);
        } else {
            sVar11 = sVar5;
            if (sVar6 <= sVar5) {
                sVar11 = sVar6;
            }
            if (sVar5 <= sVar6) {
                sVar5 = sVar6;
            }
            sVar6 = sVar1;
            if (sVar4 <= sVar1) {
                sVar6 = sVar4;
            }
            local_8 = (int)sVar6;
            sVar6 = sVar1;
            if (sVar1 <= sVar4) {
                sVar6 = sVar4;
            }
            iVar9 = (int)param_1->field_0;
            local_c = (int)sVar6;
            if ((((iVar9 <= local_8) || (local_c <= iVar9)) || (iVar7 = (int)param_1->field_2, iVar7 <= sVar11)) || (sVar5 <= iVar7)) goto LAB_0071fe53;
            iVar10 = (int)sVar1;
            iVar9 = iVar9 - iVar10;
            if ((sVar4 - iVar10) * (iVar7 - param_2->field_2) - ((int)param_3->field_2 - (int)param_2->field_2) * iVar9 != 0) goto LAB_0071fe53;
            if (iVar9 < 0) {
                iVar9 = iVar10 - param_1->field_0;
            }
            iDelta = iVar9;
            fVar2 = (float)iDelta / (float)(local_c - local_8);
        }
    }
    DraftFunc_70ad60_71fb10(&local_24, param_2->pos, param_3->pos, fVar2);
    psVar3->pos = local_24;
LAB_0071fe53:
    local_10 = local_10 - psVar3->pos.y;
    if (local_10 < 0.0) {
        local_10 = -local_10;
    }
    local_14 = local_14 - psVar3->pos.z;
    if (local_14 < 0.0) {
        local_14 = -local_14;
    }
    *param_4 = local_14 + local_10 + *param_4;
    return;
}


// 0x71ed30
void WaterCreatureManager_c::TryToExitGroup(WaterCreature_c* param_2) {
    int iVar7;
    int iVar6;
    double dVar3;
    CVector* pfVar4;
    CVector* pfVar5;
    WaterCreature_c* group[32];
    float local_10;
    float local_c;
    float local_8;

    iVar7 = 0;
    if (param_2->m_pFollowedCreature != 0) {
        param_2 = param_2->m_pFollowedCreature;
    }
    WaterCreature_c* cur;
    WaterCreature_c* it = (WaterCreature_c*)usedList.head;
    while (cur = it, cur != 0) {
        it = (WaterCreature_c*)cur->next;
        if ((cur == param_2) || (cur->m_pFollowedCreature == param_2)) {
            group[iVar7] = cur;
            iVar7 = iVar7 + 1;
        }
    }
    iVar6 = 0;
    if (0 < iVar7) {
        do {
            pfVar5 = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
            CObject* o = group[iVar6]->m_pObject;
            pfVar4 = o->m_matrix ? &o->m_matrix->pos : o->m_placement.GetPos();
            local_10 = pfVar4->x - pfVar5->x;
            local_c = pfVar4->y - pfVar5->y;
            local_8 = pfVar4->z - pfVar5->z;
            dVar3 = (double)(local_8 * local_8 + local_c * local_c + local_10 * local_10);
            if (dVar3 <= 3600.0) {
                return;
            }
            iVar6 = iVar6 + 1;
        } while (iVar6 < iVar7);
    }
    iVar6 = 0;
    if (0 < iVar7) {
        do {
            group[iVar6]->m_bShouldBeDeleted = 1;
            iVar6 = iVar6 + 1;
        } while (iVar6 < iVar7);
    }
    return;
}


// Field offsets follow the original object layout.
// name: Android CVehicle::KillPedsInVehicle()
// 0x70bd20
void CVehicle::KillPedsInVehicle() {
    CVehicle* param_1 = this;
    unsigned int uVar1;
    int iVar2 = 0;
    if (((intptr_t)this->m_driver) != 0) {
        uVar1 = CGameLogic::IsCoopGameGoingOn();
        if ((char)uVar1 == '\0') {
            CDarkel::RegisterKillByPlayer(this->m_driver, 0x33, '\0', 0);
        }
        CEventVehicleDied ev((CEntity*)param_1);
        CPed* ped = this->m_driver;
        CPedIntelligence* intel = ped->m_intelligence;
        CEventGroup* grp = intel->GetEventGroup();
        grp->Add(&ev, false);
    }
    if (this->m_nMaxPassengers > 0) {
        CPed** piVar3 = this->m_passengers;
        do {
            if (*piVar3 != 0) {
                uVar1 = CGameLogic::IsCoopGameGoingOn();
                if ((char)uVar1 == '\0') {
                    CDarkel::RegisterKillByPlayer(*piVar3, 0x33, '\0', 0);
                }
                CEventVehicleDied ev((CEntity*)param_1);
                CPed* ped = *piVar3;
                CEventGroup* grp = ped->m_intelligence->GetEventGroup();
                grp->Add(&ev, false);
            }
            iVar2 = iVar2 + 1;
            piVar3 = piVar3 + 1;
        } while (iVar2 < (int)(unsigned int)this->m_nMaxPassengers);
    }
}

void __fastcall DraftFunc_70ad60_70eff0(CVehicle* param_1); // 0x70eff0 (the call's ecx is the object; was a view class's Call())
float gNextDraft_94bb7c = 0.2f; // 0x94bb7c
float gNextDraft_94bb80; // 0x94bb80
float gNextDraft_94bb84; // 0x94bb84
CVector gNextDraft_94bb34 = CVector(0.0f, 4.41f, -1.27f); // 0x94bb34 (a vector: 94bb34, 94bb38, 94bb3c)
CVector gNextDraft_94bb40 = CVector(0.0f, 2.85f, -0.5f); // 0x94bb40 (a vector)
CVector gNextDraft_94bb4c = CVector(0.0f, 2.85f, -0.5f); // 0x94bb4c (a vector)
CVector gNextDraft_94bb58 = CVector(-0.5f, 2.4f, -0.785f); // 0x94bb58 (a vector)
CVector gNextDraft_94bb64 = CVector(0.0f, 6.87f, -1.65f); // 0x94bb64 (a vector)
CVector gNextDraft_94bb70 = CVector(2.19f, 1.5f, -0.58f); // 0x94bb70 (a vector)
CVector gNextDraft_94bb88 = CVector(1.48f, 0.44f, -0.52f); // 0x94bb88 (a vector)
CVector gNextDraft_94bb94 = CVector(0.0f, 0.45f, 0.0f); // 0x94bb94 (a vector)
CVector gNextDraft_94bba0 = CVector(2.17f, 1.0f, -0.8f);                                                      // 0x94bba0 (a vector)
CVector gNextDraft_94bbac = CVector(2.19f, 1.5f, -0.58f);                                                      // 0x94bbac (a vector)
CVector gNextDraft_94bbb8 = CVector(3.7f, 0.98f, -1.02f);                                                      // 0x94bbb8 (a vector)
CVector gNextDraft_94bbc4 = CVector(3.92f, 0.98f, -1.02f);                                                      // 0x94bbc4 (a vector)
CVector gNextDraft_cb92f0; // 0xcb92f0 (a vector)
CVector gNextDraft_cb92fc; // 0xcb92fc (a vector)
CVector gNextDraft_cb9308; // 0xcb9308 (a vector)
CVector gNextDraft_cb9314; // 0xcb9314 (a vector)
int FindPlayerByPedVehicle(CVehicle* vehicle);                                              // 0x57d200
unsigned char Func_775f00(int);                                                             // 0x775f00

// 0x70e4d0
float* CVehicle::Func_70e4d0(float* param_2, int param_3) {
    unsigned int uVar6;
    unsigned int uVar5;
    CVehicleStructure* iVar2;
    short sVar1;
    float fVar3;
    float afVar9[3];

    sVar1 = this->m_modelIndex;
    iVar2 = ((CVehicleModelInfo*)gModelInfos[sVar1])->m_pVehicleStruct;
    *(CVector*)param_2 = iVar2->m_avDummyPos[13];
    if (((param_2[0] != 0.0f) || (param_2[1] != 0.0f)) || (param_2[2] != 0.0f)) goto LAB_0070e56c;
    switch ((int)sVar1) {
        case 0x1a9:
            *(CVector*)param_2 = gNextDraft_94bb34;
            break;
        default:
            param_2[0] = 0.0f;
            param_2[1] = 0.0f;
            param_2[2] = 0.0f;
            goto LAB_0070e56c;
        case 0x1bf:
            *(CVector*)param_2 = gNextDraft_94bb58;
            break;
        case 0x1d0:
            *(CVector*)param_2 = gNextDraft_94bb94;
            break;
        case 0x1dc:
            *(CVector*)param_2 = gNextDraft_94bb70;
            goto LAB_0070e56c;
        case 0x1e7:
            *(CVector*)param_2 = gNextDraft_94bb40;
            goto LAB_0070e56c;
        case 0x1f1:
            *(CVector*)param_2 = gNextDraft_94bb4c;
            break;
        case 0x208:
            *(CVector*)param_2 = gNextDraft_94bb88;
            break;
        case 0x224:
            *(CVector*)param_2 = gNextDraft_94bb64;
            goto LAB_0070e56c;
        case 0x240:
            *(CVector*)param_2 = gNextDraft_cb92f0;
            goto LAB_0070e56c;
    }
LAB_0070e56c:
    if (sVar1 == 0x1dc) {
        fVar3 = (float)(param_3 + -1);
        afVar9[0] = gNextDraft_94bb7c * fVar3;
        afVar9[1] = gNextDraft_94bb80 * fVar3;
        afVar9[2] = gNextDraft_94bb84 * fVar3;
        param_2[0] = param_2[0] + afVar9[0];
        param_2[1] = param_2[1] + afVar9[1];
        param_2[2] = param_2[2] + afVar9[2];
    }
    return param_2;
}

// 0x70e8c0
float* CVehicle::Func_70e8c0(float* param_2, int param_3) {
    short sVar1;
    CVehicleStructure* iVar2;

    sVar1 = this->m_modelIndex;
    iVar2 = ((CVehicleModelInfo*)gModelInfos[sVar1])->m_pVehicleStruct;
    *(CVector*)param_2 = iVar2->m_avDummyPos[13];
    if (((param_2[0] == 0.0) && (param_2[1] == 0.0)) && (param_2[2] == 0.0)) {
        switch ((int)sVar1) {
            case 0x1a9:
                *(CVector*)param_2 = gNextDraft_94bba0;
                break;
            default:
                param_2[0] = 0.0;
                param_2[1] = 0.0;
                param_2[2] = 0.0;
                return param_2;
            case 0x1bf:
                *(CVector*)param_2 = gNextDraft_cb92fc;
                return param_2;
            case 0x1d0:
                *(CVector*)param_2 = gNextDraft_cb9314;
                return param_2;
            case 0x1dc:
                *(CVector*)param_2 = gNextDraft_94bbac;
                return param_2;
            case 0x208:
                if (param_3 == 1) {
                    *(CVector*)param_2 = gNextDraft_94bbb8;
                    return param_2;
                }
                if (param_3 == 2) {
                    *(CVector*)param_2 = gNextDraft_94bbc4;
                    return param_2;
                }
                break;
            case 0x240:
                *(CVector*)param_2 = gNextDraft_cb9308;
                return param_2;
        }
    }
    return param_2;
}

// 0x70eb20
void CVehicle::SelectPlaneWeapon(char param_2, int param_3) {
    unsigned int uVar1;

    switch (this->m_modelIndex) {
        case 0x1a9:
        case 0x240:
            uVar1 = 1;
            if (param_2 == '\0') {
                uVar1 = this->m_nVehicleWeaponInUse;
            }
            this->m_nVehicleWeaponInUse = uVar1;
            if (param_3 == 1) {
                uVar1 = 4;
                this->m_nVehicleWeaponInUse = uVar1;
                return;
            }
            goto LAB_0070eb72;
        case 0x1bf:
        case 0x1d0:
            uVar1 = 1;
            if (param_2 == '\0') {
                uVar1 = this->m_nVehicleWeaponInUse;
            }
            this->m_nVehicleWeaponInUse = uVar1;
            break;
        case 0x1dc:
            uVar1 = 1;
            if (param_2 == '\0') {
                uVar1 = this->m_nVehicleWeaponInUse;
            }
            this->m_nVehicleWeaponInUse = uVar1;
            if (param_3 == 1) {
                this->m_nVehicleWeaponInUse = 2;
                return;
            }
        LAB_0070eb72:
            this->m_nVehicleWeaponInUse = (unsigned char)uVar1;
            return;
        case 0x208:
            uVar1 = 1;
            if (param_2 == '\0') {
                uVar1 = this->m_nVehicleWeaponInUse;
            }
            this->m_nVehicleWeaponInUse = uVar1;
            if (param_3 == 1) {
                this->m_nVehicleWeaponInUse = 4;
                return;
            }
            if (param_3 == 2) {
                this->m_nVehicleWeaponInUse = 3;
                return;
            }
    }
    return;
}

// 0x71aa30
void CVehicle::Func_71aa30(int param_2, char param_3) {
    CVehicle* param_1 = this;
    unsigned char bVar1;
    bool bVar2;
    unsigned int uVar3;
    CPad* pvVar5;
    int iVar6;
    int iVar7;
    unsigned char bVar8;
    int iVar9;
    CVector pos;
    CVector delta;

    if (param_2 == 1) {
        iVar6 = this->m_nProjectileWeaponFiringTime;
    } else {
        iVar6 = this->m_nAdditionalProjectileWeaponFiringTime;
    }
    if ((param_3 == '\0') || (uVar3 = param_1->GetPlaneOrdnanceRateOfFire(param_2), gTimeMs > uVar3 + iVar6)) {
        CMatrix* mtx = this->m_matrix;
        pos = mtx ? mtx->pos : *param_1->m_placement.GetPos();
        param_1->Func_70e8c0(&delta.x, param_2);
        bVar8 = this->field_4a9;
        bVar1 = bVar8 >> 2 & 3;
        if (bVar1 != 0) {
            delta.x = -delta.x;
        }
        pos.x = pos.x + delta.x;
        pos.y = delta.y + pos.y;
        pos.z = delta.z + pos.z;
        this->field_4a9 = ((bVar1 == 0) * '\x04' ^ bVar8) & 0xc ^ bVar8;
        AddProjectile(param_1, 0x15, pos, 0.0f, &mtx->up, 0);
        if (((this->m_driver != 0) &&
             (bVar2 = this->m_driver->IsPlayer(), bVar2)) &&
            (iVar6 = this->m_driver->m_pedType, iVar6 == 0 || (iVar6 == 1))) {
            iVar9 = 0;
            bVar8 = 0xa0;
            iVar7 = 0xf0;
            pvVar5 = CPad::GetPad(iVar6);
            pvVar5->StartShake(iVar7, bVar8, iVar9);
        }
        if (param_2 == 1) {
            this->m_nProjectileWeaponFiringTime = gTimeMs;
            return;
        }
        this->m_nAdditionalProjectileWeaponFiringTime = gTimeMs;
    }
    return;
}

// 0x71daa0
CEntity* CVehicle::Func_71daa0(unsigned char* param_2, unsigned int* param_3) {
    CVehicle* param_1 = this;
    double fVar1;
    float fVar2;
    bool bVar3;
    short sVar4;
    unsigned short uVar5;
    int iVar6;
    CEntity* target; // the heat-seeking target (ScanAndMarkTargetForHeatSeekingMissile's result), split from the player index iVar6
    CPad* pvVar7;
    unsigned int uVar8;
    unsigned int uVar9;
    CVector* pfVar10;

    iVar6 = FindPlayerByPedVehicle((CVehicle*)(intptr_t)param_1);
    pvVar7 = CPad::GetPad(iVar6);
    switch (this->m_modelIndex) {
        case 0x1a9:
        case 0x240:
            uVar8 = ((CPad*)((intptr_t)(void*)pvVar7))->GetCarGunFired();
            if ((short)uVar8 == 2) {
                *param_2 = 1;
                return 0;
            }
            sVar4 = pvVar7->CarGunJustDown();
            if (sVar4 == 1) {
                *param_3 = 1;
                return 0;
            }
            *param_2 = 0;
            *param_3 = 0;
            return 0;
        default:
            *param_2 = 0;
            break;
        case 0x1bf:
        case 0x1d0:
        case 0x1e7:
        case 0x1f1:
        case 0x224:
            uVar8 = ((CPad*)((intptr_t)(void*)pvVar7))->GetCarGunFired();
            if ((short)uVar8 == 2) {
                *param_2 = 1;
            }
            if (((this->m_modelIndex == 0x1d0) && (CVehicle::bDisableRemoteDetonation != '\0')) &&
                (gUseMouse3rdPerson != '\0' &&(uVar8 = ((CPad*)((intptr_t)(void*)pvVar7))->GetCarGunFired(), (short)uVar8 == 1))) {
                *param_2 = (unsigned char)uVar8;
            }
            *param_3 = 0;
            return 0;
        case 0x1dc:
            uVar8 = ((CPad*)((intptr_t)(void*)pvVar7))->GetCarGunFired();
            if ((short)uVar8 == 2) {
                *param_2 = 1;
                *param_3 = 0;
                return 0;
            }
            break;
        case 0x208:
            *param_3 = 0;
            uVar8 = gTimeMs;
            sVar4 = pvVar7->CarGunJustDown();
            if ((sVar4 == 1) && (this->m_nGunFiringTime + 2000U < gTimeMs)) {
                CMatrix* mtx = this->m_matrix;
                pfVar10 = mtx ? &mtx->pos : param_1->m_placement.GetPos();
                fVar1 = (float)-2.5;
                fVar2 = (float)-1.0;
                CVector at;
                at.x = pfVar10->x + mtx->at.x * fVar2 + mtx->up.x * fVar1;
                at.y = pfVar10->y + mtx->up.y * fVar1 + mtx->at.y * fVar2;
                at.z = pfVar10->z + fVar1 * mtx->up.z + fVar2 * mtx->at.z;
                AddProjectile(param_1, 0x3a, at, 0.0f, &mtx->up, 0);
                this->m_nGunFiringTime = gTimeMs;
            }
            sVar4 = pvVar7->CarGunJustDown();
            if (sVar4 != 2) {
                uVar9 = ((CPad*)((intptr_t)(void*)pvVar7))->GetEnterTargeting();
                if ((char)uVar9 != '\0') {
                    ((CPlane*)param_1)->m_FireMissilePressedTime = uVar8;
                    ((CPlane*)param_1)->m_LastMissileTarget = 0;
                    return 0;
                }
                bVar3 = pvVar7->GetTarget();
                if (bVar3) {
                    if (*(int*)&((CPlane*)param_1)->m_FireMissilePressedTime == 0) {
                        ((CPlane*)param_1)->m_FireMissilePressedTime = uVar8;
                    }
                    target = param_1->ScanAndMarkTargetForHeatSeekingMissile(((CPlane*)param_1)->m_LastMissileTarget);
                    if ((target == 0) || (target != ((CPlane*)param_1)->m_LastMissileTarget)) {
                        ((CPlane*)param_1)->m_FireMissilePressedTime = uVar8;
                    }
                    gCrossHair[0].m_TimeWhenToDeactivate = 0;
                    if (0x5dc < uVar8 - *(int*)&((CPlane*)param_1)->m_FireMissilePressedTime) {
                        gCrossHair[0].m_Color.r = 0xff; // was a 16-bit store of 0xff (r, g) plus a byte store (b)
                        gCrossHair[0].m_Color.g = 0;
                        gCrossHair[0].m_IsLockedOn = 0x3f800000;
                        gCrossHair[0].m_Color.b = 0;
                        ((CPlane*)param_1)->m_LastMissileTarget = target;
                        return 0;
                    }
                    gCrossHair[0].m_IsLockedOn = 0;
                    gCrossHair[0].m_Color.r = 0xff; // was a 16-bit store of 0xffff (r, g) plus a byte store (b)
                    gCrossHair[0].m_Color.g = 0xff;
                    gCrossHair[0].m_Color.b = 0xff;
                    ((CPlane*)param_1)->m_LastMissileTarget = target;
                    return 0;
                }
                ((CPlane*)param_1)->m_FireMissilePressedTime = 0;
                ((CPlane*)param_1)->m_LastMissileTarget = 0;
                return 0;
            }
            uVar5 = Func_775f00(0);
            if (((char)uVar5 == '\0') || (*(int*)&((CPlane*)param_1)->m_FireMissilePressedTime == 0)) {
                *param_3 = 1;
                return 0;
            }
            target = param_1->ScanAndMarkTargetForHeatSeekingMissile(((CPlane*)param_1)->m_LastMissileTarget);
            if (((target != 0) && (target == ((CPlane*)param_1)->m_LastMissileTarget)) &&
                (0x5dc < uVar8 - *(int*)&((CPlane*)param_1)->m_FireMissilePressedTime)) {
                *param_3 = 2;
                gCrossHair[0].m_IsLockedOn = 0x3f800000;
                gCrossHair[0].m_Color.r = 0xff;
                gCrossHair[0].m_Color.g = 0;
                gCrossHair[0].m_Color.b = 0;
                gCrossHair[0].m_TimeWhenToDeactivate = 0;
                return target;
            }
            *param_3 = 1;
            return 0;
    }
    *param_3 = 0;
    return 0;
}

// name: Android CVehicle::ProcessWeapons()
// 0x71dfd0
void CVehicle::ProcessWeapons() {
    CHeli* param_1 = (CHeli*)((intptr_t)this);
    void* pvVar1;
    char cVar2;
    void* pvVar3;
    unsigned int uVar4;
    int iVar5;
    union {
        unsigned int u;
        CFxSystem** p;
    } U8; // slot -8 reused as array pointer
    union {
        unsigned char c;
        int n;
    } U4; // slot -4 reused as count

    pvVar3 = (void*)0x0;
    if (((this->m_nVehicleSubType == 4) &&
         (pvVar1 = FindPlayerVehicle((-1), false), this == pvVar1)) &&
        (((CPlane*)this)->m_FireMissilePressedTime == 0)) {
        ClearCrossHairImmediately(0);
    }
    if ((this->m_physicalFlags & 0x20000000) == 0) {
        uVar4 = 0;
        U4.c = 0;
        U8.u = 0;
        if ((this->m_status == 0) || (this->m_status == 8)) {
            pvVar3 = (void*)this->Func_71daa0((&U4.c), (&U8.u));
            uVar4 = U8.u;
            this->SelectPlaneWeapon((char)U4.c, (int)U8.u);
            cVar2 = U4.c;
        } else {
            cVar2 = '\0';
            if ((this->m_vehicleLowerFlagBytes[0] & 0x10) != 0) {
                cVar2 = '\x01';
                uVar4 = 1;
                if ((this->m_modelIndex == 0x208) && (this->m_nVehicleWeaponInUse == '\x03')) {
                    uVar4 = 2;
                }
            }
        }
        switch (this->m_nVehicleWeaponInUse) {
            case 1:
                if (cVar2 != '\0') {
                    DraftFunc_70ad60_70eff0(param_1);
                }
                break;
            case 2:
                if (uVar4 != 0) {
                    this->Func_71aa30((int)uVar4, '\x01');
                }
                break;
            case 3:
                if (uVar4 != 0) {
                    if ((this->m_status != 0) && (this->m_status != 8)) {
                        cVar2 = this->m_autoPilot.m_nCarMission;
                        if ((cVar2 == '#') || (cVar2 == ';' || (cVar2 == '?'))) {
                            pvVar3 = FindPlayerVehicle((-1), false);
                        } else {
                            pvVar3 = this->m_autoPilot.m_TargetEntity;
                        }
                    }
                    if (pvVar3 != (void*)0x0) {
                        this->Func_71a820((CEntity*)pvVar3, (int)uVar4, '\x01');
                    }
                }
                break;
            case 4:
                if (uVar4 != 0) {
                    this->Func_70f430((int)uVar4, '\x01');
                }
        }
        if (this->m_nVehicleSubType == 3) {
            U8.p = ((CHeli*)this)->m_ppGunflashFx;
        } else {
            if (this->m_nVehicleSubType != 4) {
                return;
            }
            U8.p = ((CPlane*)this)->m_pGunParticles;
        }
        iVar5 = 0;
        if (U8.u != 0) {
            switch (this->m_modelIndex) {
                case 0x1a9:
                case 0x1bf:
                case 0x1d0:
                case 0x1e7:
                case 0x1f1:
                case 0x224:
                    U4.n = 1;
                    break;
                default:
                    U4.n = 0;
                    break;
                case 0x1dc:
                    U4.n = 6;
                    break;
                case 0x208:
                case 0x240:
                    U4.n = 2;
            }
            if (U4.n > 0) {
                do {
                    pvVar3 = U8.p[iVar5];
                    if (pvVar3 != (void*)0x0) {
                        pvVar1 = ((CEntity*)this)->GetModellingMatrix();
                        ((CFxSystem*)pvVar3)->SetMatrix((RwMatrix*)pvVar1);
                    }
                    iVar5 = iVar5 + 1;
                } while (iVar5 < U4.n);
            }
        }
    }
    return;
}


// CVehicle::SetRemapTexDictionary (0x70aa10, VehicleRender.cpp), inlined here with index -1 in the original
static inline void SetRemapTexDictionary_inl(CVehicle* v, int index) {
    if (index != v->m_nPreviousRemapTxd) {
        if (index == -1) {
            v->m_pRemapTexture = 0;
            RemoveTxdRef_766090(v->m_nPreviousRemapTxd);
            v->m_nPreviousRemapTxd = -1;
        }
        v->m_nRemapTxd = index;
    }
}
// 0x7104a0
void CVehicle::DeleteRwObject() {
    SetRemapTexDictionary_inl(this, -1);
    RemoveAllUpgrades();
    CEntity::DeleteRwObject();
}

// Field offsets follow the original object layout.
// name: Android CVehicle::AddWaterSplashParticles()
// 0x7181a0 target: ?AddWaterSplashParticles@CVehicle@@QAEXXZ
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CVehicle::AddWaterSplashParticles() {
    double fVar1;
    float* pfVar2;
    CColData* pvVar3;
    CColModel* pvM;
    int iVar4;
    float* pfVar5;
    int iVar6;
    int splashCount;
    CVector local_b8;
    CVector local_ac;
    CVector local_a0;
    double local_94;
    CVector local_8c;
    CVector local_80;
    CVector local_74;
    CVector local_68;
    CVector local_5c;
    CVector local_50;
    CVector local_44;
    int local_38;
    CVector local_34;
    CVector local_28;
    float local_1c;
    CVector local_18;
    float local_c;
    float local_8;

    pfVar5 = this->m_matrix ? &this->m_matrix->pos.x : &this->m_placement.x;
    pfVar2 = gCamera.m_matrix ? &gCamera.m_matrix->pos.x : &gCamera.m_placement.x;
    local_18.x = *pfVar2 - *pfVar5;
    local_18.y = pfVar2[1] - pfVar5[1];
    local_18.z = pfVar2[2] - pfVar5[2];
    local_c = local_18.MagnitudeSqr();
    if (local_c <= (float)100.0) {
        pvM = ((CEntity*)this)->GetColModel();
        pvVar3 = pvM->m_pColData;
        local_38 = (int)(short)pvVar3->m_nNumTriangles;
        iVar6 = 0;
        if (0 < local_38) {
            do {
                pvVar3->GetVertex(&local_a0, (int)((unsigned int)pvVar3->m_pTriangles[iVar6].m_vertices[0]));
                MultiplyMatrixWithVector(&local_18, (CMatrix*)this->m_matrix, &local_a0);
                pvVar3->GetVertex(&local_b8, (int)((unsigned int)pvVar3->m_pTriangles[iVar6].m_vertices[1]));
                MultiplyMatrixWithVector(&local_68, (CMatrix*)this->m_matrix, &local_b8);
                pvVar3->GetVertex(&local_ac, (int)((unsigned int)pvVar3->m_pTriangles[iVar6].m_vertices[2]));
                MultiplyMatrixWithVector(&local_8c, (CMatrix*)this->m_matrix, &local_ac);
                CFxPrtMult local_d4((float)1.0,(float)1.0, (float)1.0, 0.35f, 0.02f, (float)0.0, 0.03f);
                local_34.x = local_68.x - local_18.x;
                local_34.y = local_68.y - local_18.y;
                local_34.z = local_68.z - local_18.z;
                local_50.x = local_8c.x - local_68.x;
                local_50.y = local_8c.y - local_68.y;
                local_50.z = local_8c.z - local_68.z;
                iVar4 = (int)(gRain * -2.0); // fld rain; fmul -2.0; _ftol2_sse (0x853e30); expression from the asm
                iVar4 = 1 - iVar4;
                if (0 < iVar4) {
                    local_94 = 1.0 - 0.0;
                    do {
                        splashCount = rand();
                        local_8 = (float)splashCount / (float)32767.0;
                        local_1c = local_8 * (float)local_94 + (float)0.0;
                        splashCount = rand();
                        local_8 = (float)splashCount / (float)32767.0;
                        fVar1 = (local_1c - 0.0) * local_8 + 0.0;
                        local_5c.x = fVar1 * local_50.x;
                        local_5c.y = local_50.y * fVar1;
                        local_5c.z = fVar1 * local_50.z;
                        local_44.x = local_34.x * local_1c;
                        local_44.y = local_34.y * local_1c;
                        local_44.z = local_1c * local_34.z;
                        local_28.x = local_44.x + local_18.x;
                        local_28.y = local_44.y + local_18.y;
                        local_28.z = local_44.z + local_18.z;
                        local_74.x = local_28.x + local_5c.x;
                        local_74.y = local_28.y + local_5c.y;
                        local_74.z = local_28.z + local_5c.z;
                        local_80.x = 0.0f;
                        local_80.y = 0.0f;
                        local_80.z = 0.0f;
                        local_1c = fVar1;
                        gFx.prt_splash->AddParticle(&local_74, &local_80, 0.0f, &local_d4, (-1.0f), 1.2f, 0.6f, false);
                    } while (--iVar4);
                }
                iVar6 = iVar6 + 1;
            } while (iVar6 < local_38);
        }
    }
    return;
}

// === Drafted unstarted functions (47) ===

// 0x70b260
bool CVehicle::CanVehicleBeDamaged(CEntity* by, int weapon, char* out) {
    CEntity* param_2 = by;
    unsigned int param_3 = weapon;
    char* param_4 = out;
    char cVar1;
    intptr_t iVar2;

    if ((this->m_vehicleFlagBytes[2] & 0x20) == 0) {
        return 0;
    }
    if (((((this->m_typeStatus & 0xf8) != 0) && ((this->m_physicalFlags & 0x400000) != 0)) && (iVar2 = (intptr_t)FindPlayerPed(0xffffffff), (intptr_t)param_2 != iVar2)) &&
        (iVar2 = (intptr_t)FindPlayerVehicle(0xffffffff, false), (intptr_t)param_2 != iVar2)) {
        return 0;
    }
    iVar2 = (intptr_t)FindPlayerPed(0xffffffff);
    if (((iVar2 != 0) && (iVar2 = (intptr_t)FindPlayerPed(0xffffffff), (intptr_t)param_2 == iVar2)) &&
        (FindPlayerPed(0xffffffff)->m_attachedTo == (CEntity*)this)) {
        return 0;
    }
    *param_4 = '\0';
    cVar1 = ((CPhysical*)this)->CanPhysicalBeDamaged(param_3, (bool*)param_4);
    if (cVar1 == '\0') {
        return 0;
    }
    if (((*param_4 != '\0') && ((this->m_typeStatus & 0xf8) == 0)) &&
        (this->m_fHealth < 250.0)) {
        return 0;
    }
    return 1;
}

// 0x70b3a0
bool CVehicle::Func_70b3a0(CPed* ped) {
    CVehicle* param_1 = this;
    CPed* param_2 = ped;
    int iVar1;
    float fVar2;
    CPed** piVar3;
    float fVar4;
    float fVar5;
    float fVar6;
    float fVar7;
    float fVar8;

    if (this->m_nVehicleType == 9) {
        CMatrix* mtx = this->m_matrix;
        fVar8 = (float)-0.1f;
        fVar6 = mtx->up.x * fVar8;
        fVar7 = mtx->up.y * fVar8;
        fVar8 = fVar8 * mtx->up.z;
        fVar4 = ped->m_mass * (float)-0.019999999552965164;
        fVar5 = fVar4 * mtx->at.x;
        fVar2 = mtx->at.y * fVar4;
        fVar4 = fVar4 * mtx->at.z;
    } else {
        fVar6 = ped->m_matrix->pos.x - this->m_matrix->pos.x;
        fVar7 = ped->m_matrix->pos.y - this->m_matrix->pos.y;
        fVar8 = 0.0;
        fVar4 = ped->m_mass * (float)-0.20000000298023224;
        fVar2 = 0.0;
        fVar5 = 0.0;
    }
    ((CPhysical*)((intptr_t)this))->ApplyTurnForce(MakeVector(fVar5, fVar2, fVar4), MakeVector(fVar6, fVar7, fVar8));
    iVar1 = 0;
    if (this->m_nMaxPassengers != 0) {
        piVar3 = param_1->m_passengers;
        do {
            if (*piVar3 == 0) {
                piVar3 = &param_1->m_passengers[iVar1];
                *piVar3 = param_2;
                ((CEntity*)param_2)->RegisterReference((CEntity**)piVar3);
                this->m_nNumPassengers = this->m_nNumPassengers + 1;
                return 1;
            }
            iVar1 = iVar1 + 1;
            piVar3 = piVar3 + 1;
        } while (iVar1 < (int)(unsigned int)this->m_nMaxPassengers);
    }
    return 0;
}

// Retail returns a boolean in AL. The stored FCOM status bits in the old draft were not a float result.
// name from behaviour: not on its side (bikes exempt) and move / turn speed below 0.2; the one caller ignores the result
// 0x70bf30
bool CVehicle::IsStillAndNotOnItsSide() {
    CVector at = m_matrix->at;
    if (m_nVehicleType != 9) {
        if (at.z <= (double)0.1f && at.z >= (double)-0.1f)
            return false;
    }

    float moveSpeedSquared = m_vecMoveSpeed.MagnitudeSqr();
    if (moveSpeedSquared > 0.040000003f)
        return false;

    float turnSpeedSquared = m_vecTurnSpeed.MagnitudeSqr();
    if (turnSpeedSquared > 0.040000003f)
        return false;
    return true;
}

// 0x70c3a0
void DraftFunc_70ad60_70c3a0(CVehicle* param_1) {
    char cVar1;
    int iVar2;
    CPed** piVar3;

    if (param_1->m_driver != 0) {
        cVar1 = CGameLogic::IsCoopGameGoingOn();
        if (cVar1 == '\0') {
            CDarkel::RegisterKillByPlayer(param_1->m_driver, 0x37, 0, 0);
        }
        param_1->m_driver->MarkForRemoval();
    }
    iVar2 = 0;
    if (param_1->m_nMaxPassengers > 0) {
        piVar3 = param_1->m_passengers;
        do {
            if (*piVar3 != 0) {
                cVar1 = CGameLogic::IsCoopGameGoingOn();
                if (cVar1 == '\0') {
                    CDarkel::RegisterKillByPlayer(*piVar3, 0x37, 0, 0);
                }
                (*piVar3)->MarkForRemoval();
            }
            iVar2 = iVar2 + 1;
            piVar3 = piVar3 + 1;
        } while (iVar2 < (int)(unsigned int)param_1->m_nMaxPassengers);
    }
    WorldRemove((CEntity*)param_1);
    delete param_1; // the scalar deleting destructor, vtable slot 0
    return;
}

// name: Android CVehicle::HeightAboveCeiling(float, eFlightModel)
// 0x70c760
float __stdcall HeightAboveCeiling(float param_1, int param_2) {
    // returns float (the -1.0f is fld DWORD 0x8a1dc8, 1500.0f is 0x8bd7d8); the double constants are 500, 950, 1000, 800
    if (param_2 == 1 || param_2 == 2) {
        if (param_1 < 500.0) {
            return -1.0f;
        }
        if (param_1 < 950.0) {
            param_1 = (float)(param_1 - 500.0);
            return param_1;
        }
        if (param_1 < 1500.0f) {
            return -1.0f;
        }
        param_1 = (float)((param_1 - 1000.0) + 500.0);
        return param_1;
    }
    if (!(param_1 < 800.0)) {
        param_1 = (float)(param_1 - 800.0);
        return param_1;
    }
    return -1.0f;
}

// 0x70c8b0
void __fastcall DraftFunc_70ad60_70c8b0(CPhysical* param_1, int /*edx*/, tBoatHandlingData* a, float b) { // ret 8: the draft below never reads a, b
    CVector* pfVar1;
    CMatrix* iVar2;
    float fVar3;
    float fVar4;
    CVector* pfVar5;
    double fVar6;
    CVector local_2c;
    float local_20;
    float local_1c;
    float local_18;
    float local_14;
    float local_10;
    float local_c;
    float local_8;

    pfVar1 = &param_1->m_vecMoveSpeed;
    // the drag of the boat's movement resistance: base = resistance / |1 + (v.up^2 + 0.05) * k|, exponent = dt / 2
    float drag = (float)((double)((CVehicle*)param_1)->m_pHandling->m_fSuspensionForceLevel * 0.001f * b * b * param_1->m_mass);
    if (param_1->m_modelIndex == 0x1cc)
        drag = (float)(drag * 30.0);
    float dotUp = param_1->m_vecMoveSpeed.y * param_1->m_matrix->up.y + param_1->m_vecMoveSpeed.x * param_1->m_matrix->up.x +
                  param_1->m_vecMoveSpeed.z * param_1->m_matrix->up.z;
    float dragK = (float)(((double)dotUp * dotUp + 0.05f) * drag);
    double kPlus1 = (double)dragK + 1.0;
    float invK = (float)(1.0 / (0.0 <= kPlus1 ? kPlus1 : -kPlus1));
    local_8 = (float)(gTimeStep * 0.5);
    local_14 = (float)pow((double)(a->m_vecMoveRes.x * invK), (double)local_8);
    local_10 = (float)pow((double)(a->m_vecMoveRes.y * invK), (double)local_8);
    local_c = (float)pow((double)(a->m_vecMoveRes.z * invK), (double)local_8);
    pfVar5 = (&(local_2c = Multiply3x3_VM(*pfVar1, *param_1->m_matrix)));
    pfVar1->x = pfVar5->x;
    param_1->m_vecMoveSpeed.y = pfVar5->y;
    param_1->m_vecMoveSpeed.z = pfVar5->z;
    pfVar1->x = local_14 * pfVar1->x;
    fVar3 = local_10 * param_1->m_vecMoveSpeed.y;
    param_1->m_vecMoveSpeed.y = fVar3;
    param_1->m_vecMoveSpeed.z = param_1->m_vecMoveSpeed.z * local_c;
    fVar4 = local_10 - (float)1.0;
    pfVar5 = Multiply3x3_MV(&local_2c, param_1->m_matrix, pfVar1);
    pfVar1->x = pfVar5->x;
    param_1->m_vecMoveSpeed.y = pfVar5->y;
    iVar2 = param_1->m_matrix;
    param_1->m_vecMoveSpeed.z = pfVar5->z;
    local_18 = (float)-1.0;
    local_20 = iVar2->at.x * local_18;
    local_1c = iVar2->at.y * local_18;
    local_18 = local_18 * iVar2->at.z;
    local_2c.z = param_1->m_mass * fVar4 * fVar3;
    local_2c.x = local_2c.z * iVar2->up.x;
    local_2c.y = iVar2->up.y * local_2c.z;
    local_2c.z = local_2c.z * iVar2->up.z;
    param_1->ApplyTurnForce(MakeVector(local_2c.x, local_2c.y, local_2c.z), MakeVector(local_20, local_1c, local_18));
    if (param_1->m_vecMoveSpeed.z > 0.0) {
        param_1->m_vecMoveSpeed.z = param_1->m_vecMoveSpeed.z * local_c;
        return;
    }
    param_1->m_vecMoveSpeed.z =
        ((1.0 - local_c) * (float)0.5 + local_c) * param_1->m_vecMoveSpeed.z;
    return;
}

// 0x70d3a0
bool CVehicle::Func_70d3a0(unsigned int param_2, int param_3) {
    if (param_3 == 0x10) {
        if (((m_nHandlingFlags & 0x20000U) != 0) && (-1 < m_vehicleSpecialColIndex)) {
            gSpecialColVehicles_cb92d8[m_vehicleSpecialColIndex] = 0;
            m_vehicleSpecialColIndex = (char)0xff;
            this->SetupSuspensionLines(); // slot 0xc0
            this->m_restFrames = 0;                    // sic: the original stores the byte at +0xb8
            m_vecMoveSpeed.z = 0.02f;
        }
        m_nHandlingFlags = m_nHandlingFlags & 0xfffdffff;
        return 1;
    }
    if (param_3 == 0x11) {
        if ((m_vehicleAudio.m_AuSettings.RadioType == 0) && ((m_vehicleLowerFlagBytes[2] & 0x10) != 0)) {
            if (m_vehicleAudio.m_AuSettings.BassSetting == 0) {
                m_vehicleAudio.m_AuSettings.BassSetting = 2;
            } else if (m_vehicleAudio.m_AuSettings.BassSetting == 1) {
                m_vehicleAudio.m_AuSettings.BassSetting = 0;
            }
            AudioEngine.SetRadioBassSetting(m_vehicleAudio.m_AuSettings.BassSetting, m_vehicleAudio.m_AuSettings.BassFactor);
            m_vehicleLowerFlagBytes[2] = m_vehicleLowerFlagBytes[2] & 0xef;
        }
        return 1;
    }
    if ((param_3 == 0xf) && (m_nVehicleType == 0)) {
        ((CAutomobile*)this)->NitrousControl(0xffffffff); // ecx is still this on this path
        if (((CVehicleModelInfo*)gModelInfos[m_modelIndex])->m_pVehicleStruct->upgrades[15].parent < 0)
            return 1;
    }
    return 0;
}

// 0x70dbf0
void CVehicle::RemoveReplacementUpgrade(unsigned int param_2) {
    RwFrame* uVar1 = GetFrameById((void*)this->m_rwObject, param_2);
    unsigned int arg = param_2;
    param_2 = 0;
    RwFrameForAllObjects(uVar1, RemoveUpgradeAtomic_70d, &param_2);
    RwFrameForAllChildren(uVar1, RemoveUpgradeFrame_70d, &param_2);
    RwFrame* uVar2 = GetFrameById((void*)((uintptr_t)gModelInfos[this->m_modelIndex]->m_pRwObject), arg);
    g_cb9228 = (RpClump*)this->m_rwObject;
    RwFrameForAllObjects(uVar2, CloneAtomicOntoFrame_70d600, (void*)uVar1);
}

int SetupChain(intptr_t id, int type, CVector pos, char timed, unsigned char count, unsigned char flag, CEntity* attached,
               int timeOffset); // 0x56d120 x, y, z passed as a 12-byte CVector by value
// name: Android CVehicle::UpdateWinch()
// 0x70ddb0
void __fastcall UpdateWinch(CVehicle* param_1) {
    unsigned char bVar1 = param_1->m_bombFlags >> 5 & 3;
    if (bVar1 != 0) {
        int iVar2;
        uintptr_t key = MakeEffectId(param_1, 0x1d);
        unsigned int uVar3 = 0;
        float local_c = bVar1 == 3 ? -0.2f : -0.6f;
        iVar2 = FindRecord(key);
        if (iVar2 >= 0) {
            double t = (double)gChains[iVar2].m_fWinchHeight * 32.0;
            double ba = (double)gChains[iVar2].m_RopeLength * (double)gChains[iVar2].m_fWinchHeight;
            int n = (int)t;
            local_c = (float)((ba - gChains[iVar2].segLength * n) + local_c);
            uVar3 = n;
        }
        CVector tmp;
        tmp.x = 0.0f;
        tmp.y = 0.0f;
        tmp.z = local_c;
        CVector out;
        MultiplyMatrixWithVector((&out), (CMatrix*)((uintptr_t)param_1->m_matrix), &tmp);
        SetupChain(MakeEffectId(param_1, 0x1d), param_1->m_bombFlags >> 5 & 3, out, 0, uVar3, 1, param_1, 20000); // matches only as a by-value triple; callee is SetupChain (0x56d120)
    }
    return;
}

// 0x70df10
void CVehicle::PickUpEntityWithWinch(CEntity* entity) {
    CVehicle* param_1 = this;
    int i = FindRecord(MakeEffectId(param_1, 0x1d));
    gChains[i].Func_56cc70(entity);
}

// 0x70e250
void CVehicle::SetFiringRateMultiplier(float param_2) {
    CVehicle* param_1 = this;
    unsigned char local_8;

    // 0x8bd804 is loaded as a float (the header's double view of it is wrong); 0x8bd808 is a double
    if (param_2 < 0.0f)
        param_2 = 0.0f;
    else if ((double)param_2 > 15.9375)
        param_2 = 15.9375f;
    if (this->m_nVehicleSubType == 4) {
        local_8 = (unsigned char)(int)(param_2 * 16.0);
        *(&((CPlane*)param_1)->m_nFiringMultiplier) = local_8;
        return;
    }
    if (this->m_nVehicleSubType == 3) {
        local_8 = (unsigned char)(int)(param_2 * 16.0);
        *(&((CHeli*)param_1)->m_nFiringMultiplier) = local_8;
    }
}

// 0x70e360
unsigned int __fastcall DraftFunc_70ad60_70e360(CVehicle* param_1) {
    float fVar1;
    unsigned int local_10;
    unsigned int uStack_c;
    int local_8;

    if (param_1->m_nVehicleSubType == 4) {
        uStack_c = (unsigned int)*(&((CPlane*)param_1)->m_nFiringMultiplier);
        fVar1 = (float)(uStack_c * 0.0625);
    } else if (param_1->m_nVehicleSubType == 3) {
        uStack_c = (unsigned int)*(&((CHeli*)param_1)->m_nFiringMultiplier);
        fVar1 = (float)(uStack_c * 0.0625);
    } else {
        fVar1 = 1.0;
    }
    switch (param_1->m_modelIndex) {
        case 0x1a9:
        case 0x1e7:
        case 0x1f1:
            local_8 = 0x3c;
            break;
        case 0x1bf:
        case 0x1d0:
            local_8 = 0x28;
            break;
        case 0x1dc:
            local_8 = 0x50;
            break;
        case 0x208:
            local_8 = 0x11;
            break;
        case 0x240:
            local_8 = 0x2d;
            break;
        case 0x224:
            local_8 = 100;
            break;
        default:
            local_8 = 0x3c;
    }
    local_10 = (unsigned int)(int)((float)local_8 / fVar1);
    return local_10;
}

// 0x70e790
unsigned int CVehicle::GetPlaneOrdnanceRateOfFire(int param_2) {
    CVehicle* param_1 = this;
    float fVar1;
    unsigned int local_c;
    unsigned int uStack_8;

    if (this->m_nVehicleSubType == 4) {
        uStack_8 = (unsigned int)*(&((CPlane*)param_1)->m_nFiringMultiplier);
        fVar1 = (float)(uStack_8 * 0.0625);
    } else if (this->m_nVehicleSubType == 3) {
        uStack_8 = (unsigned int)*(&((CHeli*)param_1)->m_nFiringMultiplier);
        fVar1 = (float)(uStack_8 * 0.0625);
    } else {
        fVar1 = 1.0;
    }
    switch (this->m_modelIndex) {
        case 0x1a9:
            param_2 = 500;
            break;
        default:
            param_2 = 0x15e;
            break;
        case 0x1bf:
        case 0x1dc:
            param_2 = 1000;
            break;
        case 0x208:
            param_2 = (param_2 - 1 != 0) ? 1000 : 500;
    }
    local_c = (unsigned int)((float)param_2 / fVar1);
    return local_c;
}

// 0x70ecb0
void CVehicle::DoPlaneGunFireFX(void* param_2, void* param_3, unsigned int* param_4, int param_5) {
    CVehicle* param_1 = this;
    int iVar1;
    RwMatrix_fx* fxParent;
    CFxSystem* uVar2;
    unsigned int uVar3;
    unsigned long long uVar4;
    CVector local_1c;
    unsigned int local_10;
    unsigned int local_c;
    unsigned int local_8;

    local_1c.x = local_1c.y = local_1c.z = 0.0f;
    if (this->m_nVehicleSubType == 4) {
        if (((CPlane*)param_1)->m_pGunParticles == 0) {
            switch (this->m_modelIndex) {
                case 0x1a9:
                case 0x1bf:
                case 0x1d0:
                case 0x1e7:
                case 0x1f1:
                case 0x224:
                    iVar1 = 1;
                    break;
                default:
                    iVar1 = 0;
                    break;
                case 0x1dc:
                    iVar1 = 6;
                    break;
                case 0x208:
                case 0x240:
                    iVar1 = 2;
            }
            ((CPlane*)param_1)->m_pGunParticles = new CFxSystem*[iVar1];
            iVar1 = 0;
            if (0 < this->GetPlaneNumGuns()) {
                do {
                    ((CPlane*)param_1)->m_pGunParticles[iVar1] = 0;
                    iVar1++;
                } while (iVar1 < this->GetPlaneNumGuns());
            }
        }
        if (((CPlane*)param_1)->m_pGunParticles == 0) goto LAB_0070eea4;
        if (((CPlane*)param_1)->m_pGunParticles[param_5] == 0) {
            if (this->m_rwObject == 0) {
                fxParent = 0;
            } else {
                fxParent = &this->m_rwObject->parent->modelling;
            }
            uVar2 = gFxManager.CreateFxSystemByName("gunflash", &local_1c, fxParent, false);
            ((CPlane*)param_1)->m_pGunParticles[param_5] = uVar2;
        }
        if (((CPlane*)param_1)->m_pGunParticles[param_5] == 0) goto LAB_0070eea4;
        ((CPlane*)param_1)->m_pGunParticles[param_5]->SetOffsetPos((CVector*)param_3);
    } else {
        if (this->m_nVehicleSubType != 3) {
            return;
        }
        if (((CHeli*)param_1)->m_ppGunflashFx == 0) {
            ((CHeli*)param_1)->m_ppGunflashFx = new CFxSystem*[this->GetPlaneNumGuns()];
            iVar1 = 0;
            if (0 < this->GetPlaneNumGuns()) {
                do {
                    ((CHeli*)param_1)->m_ppGunflashFx[iVar1] = 0;
                    iVar1++;
                } while (iVar1 < this->GetPlaneNumGuns());
            }
        }
        if (((CHeli*)param_1)->m_ppGunflashFx == 0) goto LAB_0070eea4;
        if (((CHeli*)param_1)->m_ppGunflashFx[param_5] == 0) {
            if (this->m_rwObject == 0) {
                fxParent = 0;
            } else {
                fxParent = &this->m_rwObject->parent->modelling;
            }
            uVar2 = gFxManager.CreateFxSystemByName("gunflash", &local_1c, fxParent, false);
            ((CHeli*)param_1)->m_ppGunflashFx[param_5] = uVar2;
        }
        if (((CHeli*)param_1)->m_ppGunflashFx[param_5] == 0) goto LAB_0070eea4;
        ((CHeli*)param_1)->m_ppGunflashFx[param_5]->SetOffsetPos((CVector*)param_3);
    }
    ((CHeli*)param_1)->m_ppGunflashFx[param_5]->Play();
LAB_0070eea4:
    if (g_cb92e9 != '\0') {
        local_c = 0;
        local_8 = 0.1f;
        ((CWeapon*)param_2)->FireAreaEffect(param_1, param_4, &local_c, 0.5f);
    }
    CVector dir = CVector(0.0f, 0.0f, 0.0f);
    AddLight(0, *(CVector*)param_4, dir, 3.0f, 0.5f, 0.4f, 0, 0, 0, (CVehicle*)0);
    return;
}

// 0x70eff0
void __fastcall DraftFunc_70ad60_70eff0(CVehicle* param_1) {
    int sVar1;
    int iVar2;
    bool bVar3;
    unsigned char bVar4;
    char cVar5;
    int iVar6;
    float* pfVar7;
    unsigned int uVar8;
    unsigned int uVar9;
    unsigned int uVar10;
    unsigned int uVar11;
    unsigned char local_6c[sizeof(CWeapon)]; // sizeof, not 28: CWeapon holds a pointer; the original runs no dtor, so no real object here
    CVector local_50;
    CVector local_44;
    float local_38;
    float local_34;
    float local_30;
    CVector local_2c;
    CVector local_20;
    float local_14;
    float local_10;
    CMatrix* local_c;
    unsigned int local_8;

    sVar1 = param_1->m_modelIndex;
    switch (sVar1) {
        case 0x1a9:
        case 0x1bf:
        case 0x1d0:
        case 0x1dc:
        case 0x1e7:
        case 0x1f1:
        case 0x208:
        case 0x224:
        case 0x240:
            iVar6 = (int)DraftFunc_70ad60_70e360(param_1);
            if (gTimeMs <= (unsigned int)(iVar6 + (int)param_1->m_nGunFiringTime)) {
                return;
            }
            break;
        default:
            return;
    }
    switch (sVar1) {
        case 0x1a9:
        case 0x224:
            bVar3 = false;
            local_8 = 0xa0;
            iVar6 = 0x26;
            break;
        case 0x1bf:
        case 0x1d0:
        case 0x1e7:
        case 0x1f1:
            iVar6 = 0x1f;
            bVar3 = false;
            local_8 = 0x5c;
            break;
        case 0x1dc:
            bVar4 = param_1->field_4a9;
            iVar6 = 0x1f;
            bVar3 = true;
            local_8 = 0xe0;
            bVar4 = (bVar4 + 1 ^ bVar4) & 3 ^ bVar4;
            param_1->field_4a9 = bVar4;
            if (2 < (bVar4 & 3)) {
                param_1->field_4a9 = bVar4 & 0xfc;
            }
            break;
        case 0x208:
        case 0x240:
            bVar3 = true;
            local_8 = 0x80;
            iVar6 = 0x26;
            break;
        default:
            return;
    }
    local_c = param_1->m_matrix;
    new (local_6c) CWeapon(iVar6, 5000); // the local CWeapon (ctor 0x76df20), built here only: placement new into its slot
    param_1->Func_70e4d0(&local_2c.x, param_1->field_4a9 & 3);
    local_38 = gTimeStep * param_1->m_vecMoveSpeed.x;
    local_34 = param_1->m_vecMoveSpeed.y * gTimeStep;
    local_30 = gTimeStep * param_1->m_vecMoveSpeed.z;
    CVector* pvM = MultiplyMatrixWithVector(&local_44, local_c, &local_2c);
    local_20.y = pvM->y + local_34;
    local_20.z = pvM->z + local_30;
    local_20.x = pvM->x + local_38;
    local_14 = local_20.z;
    local_10 = local_20.y;
    ((CWeapon*)local_6c)->FireInstantHit((CEntity*)param_1, &local_20, &local_20, 0, 0, 0, false, false);
    if (bVar3) {
        param_1->DoPlaneGunFireFX(local_6c, &local_2c.x, (unsigned int*)&local_20.x, (param_1->field_4a9 & 3) * '\x02');
        pfVar7 = param_1->Func_70e4d0(&local_44.x, param_1->field_4a9 & 3);
        local_2c.y = pfVar7[1];
        local_2c.x = -*pfVar7;
        local_2c.z = pfVar7[2];
        local_38 = gTimeStep * param_1->m_vecMoveSpeed.x;
        local_34 = param_1->m_vecMoveSpeed.y * gTimeStep;
        local_30 = gTimeStep * param_1->m_vecMoveSpeed.z;
        CVector* pvM2 = MultiplyMatrixWithVector(&local_50, local_c, &local_2c);
        local_44.x = local_38 + pvM2->x;
        local_44.y = pvM2->y + local_34;
        local_44.z = pvM2->z + local_30;
        local_20.x = local_44.x;
        local_20.y = local_44.y;
        local_20.z = local_44.z;
        ((CWeapon*)local_6c)->FireInstantHit((CEntity*)param_1, &local_20, &local_20, 0, 0, 0, false, false);
        bVar4 = (param_1->field_4a9 & 3) * '\x02' + 1;
    } else {
        bVar4 = param_1->field_4a9 & 3;
    }
    param_1->DoPlaneGunFireFX(local_6c, &local_2c.x, (unsigned int*)&local_20.x, bVar4);
    if ((param_1->m_typeStatus & 0xf8) == 0x40) {
        uVar8 = 0;
    LAB_0070f2a2:
        uVar11 = 0;
        uVar9 = 0xf0;
        uVar10 = local_8;
        CPad::GetPad(uVar8)->StartShake(uVar9, uVar10, uVar11);
    } else if ((param_1->m_driver != 0) && (cVar5 = param_1->m_driver->IsPlayer(), cVar5 != '\0')) {
        iVar2 = param_1->m_driver->m_pedType;
        if (iVar2 == 0) {
            uVar8 = 0;
        } else {
            if (iVar2 != 1) goto LAB_0070f2b1;
            uVar8 = 1;
        }
        goto LAB_0070f2a2;
    }
LAB_0070f2b1:
    if (iVar6 == 0x26) {
        iVar6 = 0x1f;
    }
    AudioEngine.ReportWeaponEvent(0x95, iVar6, (CEntity*)param_1); // 0x5130c0
    param_1->m_nGunFiringTime = gTimeMs;
}

// 0x70f430
void CVehicle::Func_70f430(int param_2, char param_3) {
    unsigned char tmp[0x1c];
    CVector o;
    float V[3];
    float A[3];
    CVector v;
    int iVar5 = param_2 == 1 ? this->m_nProjectileWeaponFiringTime : this->m_nAdditionalProjectileWeaponFiringTime;
    if (param_3 == 0 || gTimeMs > (this->GetPlaneOrdnanceRateOfFire(param_2) + iVar5)) {
        short w = this->m_modelIndex;
        if (w == 0x1a9 || w == 0x208 || w == 0x240) {
            CWeapon* weapon = new (tmp) CWeapon(0x23, 5000); // the original never runs its dtor
            (this)->Func_70e8c0(&v.x, param_2);
            CMatrix* m = this->m_matrix;
            float d = m->up.y * this->m_vecMoveSpeed.y + this->m_vecMoveSpeed.x * m->up.x + m->up.z * this->m_vecMoveSpeed.z;
            float s;
            if (0.0 <= (double)d) {
                s = m->up.y * this->m_vecMoveSpeed.y + this->m_vecMoveSpeed.x * m->up.x + m->up.z * this->m_vecMoveSpeed.z;
            } else {
                s = 0.0f;
            }
            A[0] = s * m->up.x;
            A[1] = m->up.y * s;
            A[2] = s * m->up.z;
            V[0] = A[0] * gTimeStep;
            V[1] = A[1] * gTimeStep;
            V[2] = A[2] * gTimeStep;
            CVector* p = MultiplyMatrixWithVector(&o, m, &v);
            v.x = V[0] + p->x;
            v.y = p->y + V[1];
            v.z = p->z + V[2];
            weapon->FireProjectile(this, &v, 0, 0, 0.0f);
            p = (CVector*)(this)->Func_70e8c0(&o.x, param_2);
            v.x = -p->x;
            v.y = p->y;
            v.z = p->z;
            m = this->m_matrix;
            d = m->up.y * this->m_vecMoveSpeed.y + this->m_vecMoveSpeed.x * m->up.x + m->up.z * this->m_vecMoveSpeed.z;
            s = (double)d >= 0.0 ? d : 0.0f;
            A[0] = s * m->up.x;
            A[1] = m->up.y * s;
            A[2] = s * m->up.z;
            V[0] = A[0] * gTimeStep;
            V[1] = A[1] * gTimeStep;
            V[2] = A[2] * gTimeStep;
            p = MultiplyMatrixWithVector(&o, m, &v);
            v.x = V[0] + p->x;
            v.y = p->y + V[1];
            v.z = p->z + V[2];
            weapon->FireProjectile(this, &v, 0, 0, 0.0f);
            if (this->m_driver != 0 && this->m_driver->IsPlayer()) {
                int type = this->m_driver->m_pedType;
                if (type == 0 || type == 1) {
                    CPad::GetPad(type)->StartShake(0xf0, 0xa0, 0);
                }
            }
            if (param_2 == 1) {
                this->m_nProjectileWeaponFiringTime = gTimeMs;
                return;
            }
            this->m_nAdditionalProjectileWeaponFiringTime = gTimeMs;
        }
    }
}

// 0x70f7b0
void CVehicle::ReactToVehicleDamage(CPed* p) {
    float f = (float)((rand() & 0xffff) * 0.000030517578125);
    int t = 2000 - (int)((double)f * -3000.0);
    if (m_driver != 0) {
        if (m_passengers[0] != 0) {
            if (rand() < 0x3fff)
                gIkMgr.LookAt("ReactToVhclDam", m_driver, m_passengers[0], t, 5, 0, 0, 0.25f, 500, 3, 0);
            else
                gIkMgr.LookAt("ReactToVhclDam", m_driver, p, t, 5, 0, 0, 0.25f, 500, 3, 0);
        } else
            gIkMgr.LookAt("ReactToVhclDam", m_driver, p, t, 5, 0, 0, 0.25f, 500, 3, 0);
    }
    f = (float)((rand() & 0xffff) * 0.000030517578125);
    t = 2000 - (int)((double)f * -3000.0);
    if (m_passengers[0] != 0) {
        if (rand() < 0x3fff)
            gIkMgr.LookAt("ReactToVhclDam", m_passengers[0], m_driver, t, 5, 0, 0, 0.25f, 500, 3, 0);
        else
            gIkMgr.LookAt("ReactToVhclDam", m_passengers[0], p, t, 5, 0, 0, 0.25f, 500, 3, 0);
    }
}

// 0x711d10
void CVehicle::InflictDamage(CEntity* damager, int param_3, float param_4, CVector at) {
    char local_11 = '\0';
    if (!CanVehicleBeDamaged(damager, param_3, &local_11)) {
        return;
    }
    if ((m_typeStatus & 0xf8) == 0 && 100.0 <= (double)GetPercentageProgress()) {
        param_4 = param_4 * 0.5;
    }
    if (param_4 > 10.0f) {
        CEntity* player = FindPlayerPed(-1);
        if ((damager == player || (player = FindPlayerVehicle(-1, false), damager == player)) &&
            (m_typeStatus & 0xf8) != 0x28) {
            gPlayerInfos[gPlayerIndex].m_nHavocCaused += 2;
            gPlayerInfos[gPlayerIndex].m_fCurrentChaseValue += 1.0;
            IncrementStat(0x7d, (float)(rand() % 0x14 + 5));
        }
    }
    if (damager && (damager->m_typeStatus & 7) == 3 && (m_nVehicleType == 0 || m_nVehicleType == 9)) {
        unsigned int uVar10 = 0;
        switch (param_3) {
            case 0x16:
            case 0x17:
            case 0x19:
            case 0x1c:
            case 0x1d:
            case 0x20:
            case 0x34:
                uVar10 = 5;
                break;
            case 0x18:
                uVar10 = 0x40;
                break;
            case 0x1e:
            case 0x1f:
                uVar10 = 10;
        }
        if (((CPed*)damager)->IsPlayer()) {
            uVar10 = 0;
        }
        bool skip = false;
        if (((CPed*)damager)->m_pVehicle == 0 || ((CPed*)damager)->m_pVehicle->m_nVehicleSubType != 9) {
            skip = m_modelIndex == 0x20b && m_driver != 0 && m_driver->m_pedType == 6;
        } else if (uVar10 > 1) {
            uVar10 = 1;
        }
        if (!skip && uVar10 != 0 && (m_vehicleFlagBytes[3] & 0x80) == 0 && (rand() & 0x7f) < (int)uVar10) {
            if (m_nVehicleType == 9) {
                BurstTyre((unsigned char)(Func_711c40(at.x, at.y) + '\r'), 0);
            } else {
                int iVar6 = GetVehicleAppearance();
                if (iVar6 == 1) {
                    BurstTyre((unsigned char)(Func_711c40(at.x, at.y) + '\r'), iVar6);
                }
            }
        }
    }
    if ((m_vehicleLowerFlagBytes[2] & 0x40) && local_11 != '\0' && damager &&
        (damager->m_typeStatus & 7) == 3 && ((CPed*)damager)->IsPlayer()) {
        CVector local_28;
        local_28.x = 0.0;
        local_28.y = 0.0;
        local_28.z = 0.0;
        CVehicleStructure* pVehStruct = ((CVehicleModelInfo*)gModelInfos[m_modelIndex])->m_pVehicleStruct;
        CVector local_34 = pVehStruct->m_avDummyPos[8]; // +0x60: dummy 8
        if (VectorsDiffer(&local_34, &local_28)) {
            CVector local_40;
            CVector* pvDummy = MultiplyMatrixWithVector(&local_40, m_matrix, &local_34);
            local_28 = *pvDummy; // struct copy through the same slot as the zero vector
            local_34.x = at.x - local_28.x;
            local_34.y = at.y - local_28.y;
            local_34.z = at.z - local_28.z;
            if (local_34.Magnitude() < 0.25f) {
                param_4 = m_fHealth;
                if (param_4 >= 1100.0f) {
                    param_4 = 1100.0f;
                }
            }
        }
    }
    if ((m_nVehicleSubType == 3 || m_nVehicleSubType == 4) && (m_vehicleLowerFlagBytes[0] & 0x80) == 0 &&
        param_3 != 0x33 && param_3 != 0x10 && param_3 != 0x13 && param_3 != 0x14) {
        param_4 = param_4 * 0.4000000059604645;
    }
    if (m_fHealth > 0.0f) {
        m_vehicleAudio.m_Sound.field_2_lo = (char)param_3;
        if (damager) {
            m_pLastDamageEntity = damager;
            damager->RegisterReference(&m_pLastDamageEntity);
        }
        CEntity** piVar9 = 0;
        if (m_fHealth <= param_4) {
            m_fHealth = 0.0f;
            CEntity* player = FindPlayerPed(-1);
            if (damager == player) {
                unsigned int uVar12;
                if (m_nVehicleSubType == 3 && (m_vehicleLowerFlagBytes[0] & 0x80) == 0) {
                    uVar12 = 0xc;
                } else if (m_nVehicleSubType == 4 && (m_vehicleLowerFlagBytes[0] & 0x80) == 0) {
                    uVar12 = 0x10;
                } else {
                    uVar12 = 0x14;
                }
                ReportCrime(uVar12, this, (CPed*)damager);
            }
            if (param_3 != 0x33) {
                BlowUpCar(damager, 0);
            } else {
                unsigned short uVar5 = rand();
                m_wBombTimer = (uVar5 & 0x7ff) + 1000;
                piVar9 = &m_pWhoDetonatedMe;
            }
        } else {
            float fVar1 = m_fHealth;
            unsigned int uVar10 = (unsigned int)(m_typeStatus >> 3);
            m_fHealth = m_fHealth - param_4;
            if ((uVar10 == 0 || uVar10 - 2 < 2) && damager && (damager->m_typeStatus & 7) == 3) {
                if (m_driver != 0) {
                    CEventVehicleDamageWeapon ev(this, damager, param_3);
                    m_driver->m_intelligence->GetEventGroup()->Add(&ev, false);
                }
                if (m_nMaxPassengers != 0) {
                    int iPass = 0;
                    CPed** ppPassenger = m_passengers;
                    do {
                        if (*ppPassenger != 0) {
                            CEventVehicleDamageWeapon ev(this, damager, param_3);
                            (*ppPassenger)->m_intelligence->GetEventGroup()->Add(&ev, false);
                        }
                        iPass++;
                        ppPassenger = ppPassenger + 1;
                    } while (iPass < (int)m_nMaxPassengers);
                }
            }
            if (fVar1 >= 250.0f && m_fHealth < 250.0f && m_nVehicleType == 0) {
                ((CAutomobile*)this)->m_damageManager.SetEngineStatus(0xe1);
                piVar9 = &((CAutomobile*)this)->field_928;
            }
        }
        if (piVar9) {
            *piVar9 = damager;
            if (damager) {
                damager->RegisterReference(piVar9);
            }
        }
    }
    if ((m_vehicleFlagBytes[0] & 1) && damager == FindPlayerPed(-1)) {
        FindPlayerPed(-1)->RaiseWantedLevel(1);
    }
}

// 0x712320
void CVehicle::KillPedsGettingInVehicle() {
    CVehicle* param_1 = this; // the draft's `this`
    char cVar1;
    CTask* iVar2;
    ObjectPool<CPed>* pool;
    int iVar4;
    CPed* iVar5;
    CVehicle* iVar6;
    unsigned char local_74[56];
    unsigned char local_3c[10];
    unsigned char local_32;
    CVehicle* local_1c;
    int local_14;

    iVar4 = gPedPool->size;
    if (iVar4 != 0) {
        local_14 = iVar4 * 0x7c4;
        pool = gPedPool;
        local_1c = (CVehicle*)(intptr_t)param_1;
        do {
            iVar4 = iVar4 + -1;
            local_14 = local_14 + -0x7c4;
            if (((((pool->flags[iVar4].free == 0) && (iVar5 = ((CPed*)(&pool->objects[iVar4])), iVar5 != 0)) && ((iVar5->m_nPedFlags & 0x100) == 0)) && ((iVar5->m_flags & 1) == 0))) {
                iVar6 = 0;
                iVar2 = iVar5->m_intelligence->GetTaskManager()->FindActiveTaskByType(0x2bd);
                if ((iVar2 != 0) || (iVar2 = iVar5->m_intelligence->GetTaskManager()->FindActiveTaskByType(700), iVar2 != 0)) {
                    iVar6 = ((CTaskComplexEnterCar*)iVar2)->m_Car; // +0xc of both task types (Entity/Ped/PedIntelligenceCore.cpp)
                }
                if (iVar6 == local_1c) {
                    CDamageCalc calc((CEntity*)iVar5, 1000.0f, 0x33, 3, false);                                                                                // the constructor at 4b4bf0 (dtor 0x4b4c20 at the end)
                    CEventDamage evd((CEntity*)iVar5, gTimeMs, 0x33, 3, 0, false, (unsigned char)(iVar5->m_nPedFlags >> 8) & 1); // the constructor at 4b5070
                    if (!evd.AffectsPed((void*)iVar5)) {
                        evd.response.field_a = 1;
                    } else {
                        calc.ComputeDamageResponse((CEntity*)iVar5, &evd.response, true);
                    }
                    iVar5->m_intelligence->GetEventGroup()->Add(&evd, false);
                }
            }
        } while (iVar4 != 0);
    }
}

// 0x712740
// name: Android CVehicle::FlyingControl(flightModel, yaw, pitch, roll, ...); callers pass modes 1/3/5/6 (plane, boat, heli)
void CVehicle::FlyingControl(int param_2, float param_3, float param_4, float param_5, float param_6) {
    CVehicle* param_1 = (CVehicle*)((intptr_t)this);
    float fVar1;
    float fVar2;
    float fVar3;
    double dVar4;
    float fVar5;
    char cVar6;
    unsigned char bVar7;
    short sVar8;
    short sVar9;
    CVector* uVar10;
    float* pfVar11;
    int iVar12;
    int iVar13;
    CVector* pVec2;
    CVector* pVec;
    CMatrix* pMat;
    tFlyingHandlingData* fh;
    CColModel* pCol;
    unsigned int extraout_EDX;
    unsigned int extraout_EDX_00;
    CMatrix* extraout_EDX_01;
    float fVar16;
    double fVar17;
    double fVar18;
    double fVar19;
    CVector local_b0;
    CVector local_a4;
    CVector local_98;
    CVector local_8c;
    CVector local_80;
    float* local_74;
    CVector local_70;
    CVector local_64;
    float local_58;
    float local_54;
    float local_50;
    float local_4c;
    CVector arm;       // the matrix's up row scaled, as the lever of the turn force (case 0)
    float upSpeedSq;   // the speed along up, squared (case 1)
    double clampLow;   // the lower clamp of a dot product
    CVector local_3c;
    float local_30;
    float local_2c;
    CVector local_28;
    float local_1c;
    float local_18;
    float local_14;
    float local_10;
    float local_c;
    float local_8;

    if (param_1->m_pFlyingHandlingData == 0) {
        return;
    }
    if (gTimeStep <= 0.0) {
        return;
    }
    CPad* pad = 0; // the driver's pad when the driver is the player
    local_2c = 0.0;
    if ((((param_1->m_typeStatus & 0xf8) == 0) && (param_1->m_driver != 0)) &&
        (cVar6 = param_1->m_driver->IsPlayer(), cVar6 != '\0')) {
        pad = param_1->m_driver->GetPad();
    }
    local_3c.x = 0.0;
    local_3c.y = 0.0;
    local_3c.z = 0.0;
    if (param_1->m_nCreatedBy != '\x02') {
        local_64.z = param_1->m_pFlyingHandlingData->m_fWindMult;
        local_64.x = local_64.z * gWindDir.x;
        local_64.y = local_64.z * gWindDir.y;
        local_64.z = local_64.z * gWindDir.z;
        local_3c.x = 0.0 - local_64.x;
        local_3c.y = 0.0 - local_64.y;
        local_3c.z = 0.0 - local_64.z;
    }
    local_3c.x = local_3c.x + param_1->m_vecMoveSpeed.x;
    local_74 = (&param_1->m_vecMoveSpeed.x);
    local_3c.y = local_3c.y + param_1->m_vecMoveSpeed.y;
    local_3c.z = local_3c.z + param_1->m_vecMoveSpeed.z;
    Multiply3x3_MV(&local_70, param_1->m_matrix, &param_1->m_vecCentreOfMass);
    switch (param_2) {
        case 0:
            pMat = param_1->m_matrix;
            fVar19 = (double)local_3c.Magnitude();
            fVar18 = (double)DotProduct(local_3c, pMat->right);
            arm.y = pMat->up.y;
            arm.x = pMat->up.x;
            arm.z = pMat->up.z;
            fVar16 = (float)((fVar18 * (-1.0)) / (double)(float)fVar19);
            fVar1 = arm.y * local_3c.y;
            fVar3 = arm.x * local_3c.x;
            fVar2 = arm.z * local_3c.z;
            fVar18 = (double)local_3c.MagnitudeSqr();
            fVar17 = (double)(fVar2 + fVar3 + fVar1);
            fVar1 = (float)(fVar17 * fVar17 * fVar18);
            local_28.z = (fVar16 * (float)0.003 + param_1->m_steerAngle * (float)0.001) * fVar1 * param_1->m_turnMass * gTimeStep;
            local_28.x = local_28.z * pMat->right.x;
            local_28.y = local_28.z * pMat->right.y;
            local_28.z = local_28.z * pMat->right.z;
            fVar2 = (float)-4.0;
            arm.x = arm.x * fVar2;
            arm.y = arm.y * fVar2;
            fVar2 = fVar2 * arm.z;
            arm.z = fVar2;
            ((CPhysical*)((intptr_t)this))->ApplyTurnForce(MakeVector(local_28.x, local_28.y, local_28.z), MakeVector(arm.x, arm.y, fVar2));
            pMat = param_1->m_matrix;
            local_28.z = fVar16 * (float)0.20000000298023224 * fVar1 * param_1->m_mass * gTimeStep;
            fVar2 = local_28.z * pMat->right.x;
            fVar16 = local_28.z * pMat->right.y;
            local_28.z = local_28.z * pMat->right.z;
            local_28.x = fVar2;
            local_28.y = fVar16;
            ((CPhysical*)((intptr_t)this))->ApplyMoveForce(MakeVector(fVar2, fVar16, local_28.z));
            pMat = param_1->m_matrix;
            local_64.z = (float)2.0;
            local_64.x = pMat->at.x * local_64.z;
            local_64.y = pMat->at.y * local_64.z;
            local_64.z = local_64.z * pMat->at.z;
            ((CPhysical*)((intptr_t)this))->ApplyTurnForce(MakeVector(fVar2, fVar16, local_28.z), MakeVector(local_64.x, local_64.y, local_64.z));
            fVar18 = (double)DotProduct(local_3c, param_1->m_matrix->at);
            fVar16 = (float)((fVar18 * (-1.0)) / (double)(float)fVar19);
            param_4 = 0.0;
            if (pad != 0) {
                sVar8 = pad->GetSteeringUpDown();
                param_4 = (float)(int)sVar8 * (float)-1.0 * (float)0.0078125;
            }
            pMat = param_1->m_matrix;
            local_28.z = (fVar16 * (float)0.0020000000949949026 + param_4 * (float)0.0010000000474974513) * fVar1 *
                       param_1->m_turnMass * gTimeStep;
            local_28.x = local_28.z * pMat->at.x;
            local_28.y = local_28.z * pMat->at.y;
            local_28.z = local_28.z * pMat->at.z;
            ((CPhysical*)((intptr_t)this))->ApplyTurnForce(MakeVector(local_28.x, local_28.y, local_28.z), MakeVector(arm.x, arm.y, arm.z));
            param_6 = gTimeStep *
                      (fVar16 * (float)3.5 + (float)0.5) * (float)0.05 * fVar1 * param_1->m_mass;
            if (((param_1->m_typeStatus >> 3 == 0) || (param_1->m_typeStatus >> 3 == 8)) &&
                (gTimeStep * (float)0.00800000037997961 * param_1->m_mass < param_6)) {
                fVar19 = (double)HeightAboveCeiling((param_1->m_matrix == 0 ? param_1->m_placement.z : param_1->m_matrix->pos.z), 0);
                if ((double)0.0f < fVar19) {
                    param_6 = gTimeStep * (float)0.007200000341981649 * param_1->m_mass;
                }
            }
            pMat = param_1->m_matrix;
            fVar16 = param_6 * pMat->at.x;
            fVar1 = pMat->at.y * param_6;
            local_64.z = param_6 * pMat->at.z;
            local_3c.z = (float)2.0;
            local_3c.x = pMat->at.x * local_3c.z;
            local_3c.y = pMat->at.y * local_3c.z;
            local_3c.z = local_3c.z * pMat->at.z;
            local_28.x = local_70.x + local_3c.x;
            local_28.y = local_70.y + local_3c.y;
            local_28.z = local_70.z + local_3c.z;
            local_64.x = fVar16;
            local_64.y = fVar1;
            ((CPhysical*)((intptr_t)this))->ApplyMoveForce(MakeVector(fVar16, fVar1, local_64.z));
            ((CPhysical*)((intptr_t)this))->ApplyTurnForce(MakeVector(fVar16, fVar1, local_64.z), MakeVector(local_28.x, local_28.y, local_28.z));
            fVar19 = pow((double)0.9f, (double)gTimeStep);
            param_1->m_vecTurnSpeed.y = (float)fVar19 * param_1->m_vecTurnSpeed.y;
            break;
        case 1:
        case 3:
        case 4:
        case 5:
            if ((-9999.99f == param_3) && (param_3 = 0.0, pad != 0)) {
                sVar8 = pad->GetSteeringLeftRight();
                param_3 = (float)(int)sVar8 * (float)0.0078125;
            }
            if ((-9999.99f == param_4) && (param_4 = 0.0, pad != 0)) {
                sVar8 = pad->GetSteeringUpDown();
                param_4 = (float)(int)sVar8 * (float)0.0078125;
                sVar8 = pad->GetCarGunUpDown();
                local_2c = fabs((float)(int)sVar8);
                if (1.0f < local_2c) {
                    sVar8 = pad->GetCarGunUpDown();
                    param_4 = (float)-(int)sVar8 * (float)0.0078125;
                }
            }
            fVar19 = atan2((double)param_4, (double)param_3);
            local_30 = (float)fVar19;
            local_2c = 1.0;
            if ((local_30 <= (float)-0.7853981852531433) || ((float)0.7853981852531433 < local_30)) {
                if ((local_30 <= (float)0.7853981852531433) || (2.3561945f < local_30)) {
                    if (local_30 <= 2.3561945f) {
                        if (-2.3561945f < local_30) {
                            if ((-2.3561945f < local_30) && (local_30 < (float)-0.7853981852531433)) {
                                local_2c = (float)1.5707963705062866 + local_30;
                                fVar19 = cos((double)local_2c);
                                local_2c = 1.0 / (float)fVar19;
                            }
                        } else {
                            local_2c = local_30 + (float)3.1415927410125732;
                            fVar19 = cos((double)local_2c);
                            local_2c = 1.0 / (float)fVar19;
                        }
                    } else {
                        local_2c = local_30 - (float)3.1415927410125732;
                        fVar19 = cos((double)local_2c);
                        local_2c = 1.0 / (float)fVar19;
                    }
                } else {
                    local_2c = local_30 - (float)1.5707963705062866;
                    fVar19 = cos((double)local_2c);
                    local_2c = 1.0 / (float)fVar19;
                }
            } else {
                fVar19 = cos((double)local_30);
                local_2c = 1.0 / (float)fVar19;
            }
            pMat = param_1->m_matrix;
            local_28.x = pMat->up.x;
            param_3 = local_2c * param_3;
            local_28.y = pMat->up.y;
            local_28.z = pMat->up.z;
            fVar1 = -local_2c;
            pCol = ((CEntity*)((intptr_t)this))->GetColModel();
            local_64.z = pCol->m_vecMin.y;
            local_64.x = local_64.z * local_28.x;
            local_64.y = local_28.y * local_64.z;
            local_64.z = local_28.z * local_64.z;
            local_2c = local_28.z * local_3c.z + local_28.y * local_3c.y + local_3c.x * local_28.x;
            upSpeedSq = local_2c * local_2c;
            if (param_2 == 1) {
                local_10 = (float)0.5 * 0.0;
                local_1c = local_10 * (float)0.00800000037997961;
                local_18 = (float)0.00800000037997961 * local_10;
                local_30 = param_1->m_mass;
                local_28.x = local_30 * local_1c;
                local_28.y = local_18 * local_30;
                local_28.z = local_30 * (float)0.004000000189989805;
                local_58 = gTimeStep * local_28.x;
                local_54 = local_28.y * gTimeStep;
                local_50 = gTimeStep * local_28.z;
                local_c = local_10;
                ((CPhysical*)((intptr_t)this))->ApplyMoveForce(MakeVector(local_58, local_54, local_50));
            }
            if ((-9999.99f == param_6) && (param_6 = 0.0, pad != 0)) {
                sVar8 = pad->GetAccelerate();
                sVar9 = pad->GetBrake();
                param_6 = (float)((int)sVar8 - (int)sVar9) / (float)255.0;
            }
            if ((param_1->m_nVehicleType != 0) ||
                (((((sVar8 = param_1->m_modelIndex, sVar8 != 0x21b &&
                                                                              (((CAutomobile*)param_1)->m_fWheelsSuspensionCompression[0] == 1.0)) &&
                     (((CAutomobile*)param_1)->m_fWheelsSuspensionCompression[1] == 1.0)) &&
                    (((CAutomobile*)param_1)->m_fWheelsSuspensionCompression[2] == 1.0 && (((CAutomobile*)param_1)->m_fWheelsSuspensionCompression[3] == 1.0))) &&
                   (sVar8 != 0x1cc ||
                     ((param_1->m_physicalFlags & 0x100) == 0 || ((float)0.20000000298023224 < local_2c)))) ||
                  (0.0 < param_6))) {
                sVar8 = param_1->m_modelIndex;
                tFlyingHandlingData* fly = param_1->m_pFlyingHandlingData;
                if (sVar8 == 0x21b) {
                    param_6 = fly->m_fThrust * param_6;
                } else {
                    param_6 = fly->m_fThrust * (float)0.5 * (param_6 + 1.0);
                }
                if ((0.0 < local_2c) && (fly->m_fThrustFallOff < 1.0)) {
                    if (0.0 < fly->m_fThrustFallOff == (fly->m_fThrustFallOff == 0.0)) {
                        fVar16 = local_2c + fly->m_fThrustFallOff;
                        if (0.0 <= 1.0 - fVar16 * (float)3.0 * fVar16) {
                            fVar16 = fly->m_fThrustFallOff + local_2c;
                            param_6 = (1.0 - (float)3.0 * fVar16 * fVar16) * param_6;
                        } else {
                            param_6 = param_6 * 0.0;
                        }
                    } else {
                        fVar16 = local_2c - fly->m_fThrustFallOff;
                        if (0.0 <= 1.0 - fVar16 * (float)0.6499999761581421 * fVar16) {
                            fVar16 = local_2c - fly->m_fThrustFallOff;
                            param_6 = (1.0 - (float)0.6499999761581421 * fVar16 * fVar16) * param_6;
                        } else {
                            param_6 = param_6 * 0.0;
                        }
                    }
                }
            } else if ((0.0 <= param_6) ||
                       (fVar19 = (double)DotProduct(param_1->m_matrix->up, param_1->m_vecMoveSpeed),
                        (double)0.02f <= fVar19)) {
                param_6 = 0.0;
            } else {
                param_6 = param_6 - local_2c * (float)7.760000228881836;
                if (param_6 <= 0.0) {
                    param_6 = param_6 * param_1->m_pFlyingHandlingData->m_fThrust;
                } else {
                    param_6 = param_1->m_pFlyingHandlingData->m_fThrust * 0.0;
                }
            }
            dVar4 = 0.30000001192092896;
            if ((param_2 == 4) || (dVar4 = 0.1f, param_2 == 5)) {
                param_6 = param_6 * (float)dVar4;
            }
            fVar16 = param_6;
            pMat = param_1->m_matrix;
            local_28.x = pMat->up.x;
            local_28.y = pMat->up.y;
            local_28.z = pMat->up.z;
            if (sVar8 == 0x208) {
                local_30 = ((float)((CAutomobile*)param_1)->m_wMiscComponentAngle * (float)1.5707963705062866) /
                           (float)(int)CPlane::HARRIER_NOZZLE_ROTATE_LIMIT;
                fVar19 = (double)sin(local_30);
                local_4c = (float)fVar19;
                local_1c = local_4c * pMat->at.x;
                local_18 = pMat->at.y * local_4c;
                local_14 = local_4c * pMat->at.z;
                fVar19 = cos((double)local_30);
                local_50 = (float)fVar19;
                local_58 = local_50 * pMat->up.x;
                local_54 = pMat->up.y * local_50;
                local_50 = local_50 * pMat->up.z;
                local_28.x = local_58 + local_1c;
                local_28.y = local_54 + local_18;
                local_28.z = local_50 + local_14;
            }
            fVar2 = (float)0.00800000037997961;
            local_4c = param_1->m_mass;
            local_10 = local_4c * param_6 * local_28.x * fVar2;
            local_c = local_28.y * fVar2 * param_6 * local_4c;
            local_8 = local_4c * param_6 * fVar2 * local_28.z;
            local_1c = gTimeStep * local_10;
            local_18 = local_c * gTimeStep;
            local_14 = gTimeStep * local_8;
            ((CPhysical*)((intptr_t)this))->ApplyMoveForce(MakeVector(local_1c, local_18, local_14));
            pMat = param_1->m_matrix;
            local_30 = (pMat->right.z * local_3c.z + local_3c.x * pMat->right.x + pMat->right.y * local_3c.y) *
                       (float)-1.0;
            local_28.z = param_1->m_pFlyingHandlingData->m_fSideSlip * local_30 * fabs(local_30);
            local_28.x = local_28.z * pMat->right.x;
            local_28.y = pMat->right.y * local_28.z;
            local_28.z = local_28.z * pMat->right.z;
            local_4c = param_1->m_mass;
            local_10 = local_4c * local_28.x;
            local_c = local_28.y * local_4c;
            local_8 = local_4c * local_28.z;
            local_1c = gTimeStep * local_10;
            local_18 = local_c * gTimeStep;
            local_14 = gTimeStep * local_8;
            ((CPhysical*)((intptr_t)this))->ApplyMoveForce(MakeVector(local_1c, local_18, local_14));
            fVar3 = local_64.y;
            fVar2 = local_64.x;
            pMat = param_1->m_matrix;
            local_28.x = pMat->right.x;
            local_28.y = pMat->right.y;
            local_28.z = pMat->right.z;
            uVar10 = ((CPhysical*)((intptr_t)this))->GetSpeedAtPoint(&local_a4,MakeVector(local_64.x, local_64.y, local_64.z));
            fVar19 = (double)DotProduct(*uVar10, pMat->right);
            local_30 = (float)(fVar19 * (-1.0));
            if (param_1->m_modelIndex == 0x21b) {
                if (param_6 < local_2c) {
                    param_6 = local_2c;
                }
                if ((local_2c <= 0.0) && (param_6 = fVar16, local_2c < fVar16)) {
                    param_6 = local_2c;
                }
                local_4c = fabs(local_30);
                fVar16 = param_1->m_pFlyingHandlingData->m_fYawStab * local_30 * local_4c;
                param_6 = param_1->m_pFlyingHandlingData->m_fYaw * param_3 * param_6;
            } else {
                fVar16 = param_1->m_pFlyingHandlingData->m_fYawStab * local_30 * fabs(local_30);
                param_6 = param_1->m_pFlyingHandlingData->m_fYaw * param_3 * local_2c;
            }
            fVar16 = (param_6 + fVar16) * param_1->m_turnMass * gTimeStep;
            local_28.x = fVar16 * local_28.x;
            local_28.y = local_28.y * fVar16;
            local_28.z = fVar16 * local_28.z;
            local_10 = local_64.x + local_70.x;
            local_c = local_64.y + local_70.y;
            local_8 = local_64.z + local_70.z;
            ((CPhysical*)((intptr_t)this))->ApplyTurnForce(MakeVector(local_28.x, local_28.y, local_28.z), MakeVector(local_10, local_c, local_8));
            pMat = param_1->m_matrix;
            if (-9999.99f == param_5) {
                param_5 = param_1->m_pFlyingHandlingData->m_fRoll * param_3;
            } else {
                param_5 = param_5 * param_1->m_pFlyingHandlingData->m_fRoll;
            }
            local_28.z = param_5 * local_2c * param_1->m_turnMass * gTimeStep;
            local_28.x = local_28.z * pMat->right.x;
            local_28.y = pMat->right.y * local_28.z;
            local_28.z = local_28.z * pMat->right.z;
            local_10 = pMat->at.x + local_70.x;
            local_c = pMat->at.y + local_70.y;
            local_8 = pMat->at.z + local_70.z;
            ((CPhysical*)((intptr_t)this))->ApplyTurnForce(MakeVector(local_28.x, local_28.y, local_28.z), MakeVector(local_10, local_c, local_8));
            local_8c.x = 0.0;
            local_8c.y = 0.0;
            local_8c.z = 1.0;
            pVec = (&(local_b0 = CrossProduct(param_1->m_matrix->up, local_8c)));
            local_28.x = pVec->x;
            param_6 = 1.0;
            local_28.y = pVec->y;
            local_28.z = pVec->z;
            pMat = param_1->m_matrix;
            if (pMat->at.z <= 0.0) {
                fVar16 = (float)-1.0;
                local_28.x = local_28.x * fVar16;
                local_28.y = local_28.y * fVar16;
                local_28.z = fVar16 * local_28.z;
            }
            if (0.0 < pMat->right.z) {
                param_6 = -1.0f;
            }
            local_10 = pMat->at.x + local_70.x;
            local_c = pMat->at.y + local_70.y;
            local_8 = pMat->at.z + local_70.z;
            local_14 = (1.0 - fabs(pMat->up.z)) *
                       (1.0 - (pMat->right.z * local_28.z + local_28.x * pMat->right.x + pMat->right.y * local_28.y)) *
                       param_6 * param_1->m_pFlyingHandlingData->m_fRollStab * param_1->m_turnMass *
                       (float)0.5 * gTimeStep;
            local_1c = local_14 * pMat->right.x;
            local_18 = pMat->right.y * local_14;
            local_14 = local_14 * pMat->right.z;
            ((CPhysical*)((intptr_t)this))->ApplyTurnForce(MakeVector(local_1c, local_18, local_14), MakeVector(local_10, local_c, local_8));
            pMat = param_1->m_matrix;
            local_28.x = pMat->at.x;
            local_28.y = pMat->at.y;
            local_28.z = pMat->at.z;
            uVar10 = ((CPhysical*)((intptr_t)this))->GetSpeedAtPoint(&local_98,MakeVector(fVar2, fVar3, local_64.z));
            fVar19 = (double)DotProduct(*uVar10, pMat->at);
            fVar16 = (param_1->m_pFlyingHandlingData->m_fPitch * fVar1 * param_4 * local_2c +
                      param_1->m_pFlyingHandlingData->m_fPitchStab * (float)(fVar19 * (-1.0)) * fabs((float)(fVar19 * (-1.0)))) *
                     param_1->m_turnMass *
                     gTimeStep;
            local_28.x = fVar16 * local_28.x;
            local_28.y = local_28.y * fVar16;
            local_28.z = fVar16 * local_28.z;
            local_10 = local_64.x + local_70.x;
            local_c = local_64.y + local_70.y;
            local_8 = local_64.z + local_70.z;
            ((CPhysical*)((intptr_t)this))->ApplyTurnForce(MakeVector(local_28.x, local_28.y, local_28.z), MakeVector(local_10, local_c, local_8));
            pMat = param_1->m_matrix;
            { // the angle of attack: asin of (the at row . the velocity direction) / its length, clamped to [-1, 1]
                float vecLen = local_3c.Magnitude();
                if (vecLen < 0.01f)
                    vecLen = 0.01f;
                float cosA = (pMat->at.y * local_3c.y + local_3c.x * pMat->at.x + pMat->at.z * local_3c.z);
                cosA = cosA / vecLen;
                if (cosA > 1.0)
                    cosA = 1.0f;
                if (cosA < -1.0)
                    cosA = -1.0f;
                fVar19 = (double)asin(cosA);
            }
            iVar12 = param_1->m_nVehicleSubType;
            fVar16 = (float)-1.0;
            if ((iVar12 == 4) && (0.34906587f < (float)fVar19 * fVar16)) {
                iVar13 = GetTimeElapsedInMilliseconds();
                ((CPlane*)param_1)->m_StallCounter = ((CPlane*)param_1)->m_StallCounter + iVar13;
            }
            fh = param_1->m_pFlyingHandlingData;
            param_3 = fh->m_fFormLift;
            if (param_2 == 1) {
                if (g_94bbd0 * (float)0.00800000037997961 < param_3 * upSpeedSq) {
                    param_3 = (g_94bbd0 * (float)0.00800000037997961) / upSpeedSq;
                }
            } else if ((iVar12 == 4) && (((CPlane*)param_1)->m_LandingGearAngle < 1.0)) {
                param_3 = fh->m_fGearDownL * param_3;
            }
            param_6 = gTimeStep *
                      (fh->m_fAttackLift * (float)fVar19 * fVar16 + param_3) * upSpeedSq *
                      param_1->m_mass;
            if (gTimeStep * (float)0.00800000037997961 * param_1->m_mass < param_6) {
                fVar19 = (double)HeightAboveCeiling((param_1->m_matrix == 0 ? param_1->m_placement.z : param_1->m_matrix->pos.z), param_2);
                if ((double)0.0f < fVar19) {
                    fVar18 = (double)HeightAboveCeiling((param_1->m_matrix == 0 ? param_1->m_placement.z : param_1->m_matrix->pos.z), extraout_EDX);
                    fVar19 = (double)0;
                    if (fVar19 <= (double)1 - fVar18 / 50.0) {
                        fVar19 = (double)HeightAboveCeiling((param_1->m_matrix == 0 ? param_1->m_placement.z : param_1->m_matrix->pos.z), extraout_EDX_00);
                        fVar19 = (double)1 - fVar19 / 50.0;
                    }
                    param_6 = (float)(fVar19 * 0.00800000037997961 * (double)gTimeStep *
                                      (double)param_1->m_mass);
                }
            }
            local_10 = pMat->at.x * param_6;
            local_c = pMat->at.y * param_6;
            local_8 = param_6 * pMat->at.z;
            ((CPhysical*)((intptr_t)this))->ApplyMoveForce(MakeVector(local_10, local_c, local_8));
            break;
        case 2:
        case 6:
        case 8:
            fVar19 = pow((double)param_1->m_pFlyingHandlingData->m_fMoveRes, (double)gTimeStep);
            fVar16 = (float)fVar19;
            *local_74 = fVar16 * *local_74;
            param_1->m_vecMoveSpeed.y = fVar16 * param_1->m_vecMoveSpeed.y;
            param_1->m_vecMoveSpeed.z = fVar16 * param_1->m_vecMoveSpeed.z;
            if (param_2 == 8) {
                fVar19 = (double)DotProduct(local_3c, param_1->m_matrix->up);
                fVar16 = local_2c;
                local_30 = (float)fVar19;
                if ((-9999.99f == param_6) && (param_6 = 0.0, pad != 0)) {
                    sVar8 = pad->GetAccelerate();
                    sVar9 = pad->GetBrake();
                    param_6 = (float)((int)sVar8 - (int)sVar9) / (float)255.0;
                }
                if ((0.0 < local_30) || (0.0 < param_6)) {
                    param_6 = (param_6 - local_30 * param_1->m_pFlyingHandlingData->m_fThrustFallOff) *
                              param_1->m_pFlyingHandlingData->m_fThrust;
                } else {
                    fh = param_1->m_pFlyingHandlingData;
                    param_6 = param_6 - fh->m_fThrustFallOff * (float)8.0 * local_30;
                    if (param_6 <= 0.0) {
                        param_6 = param_6 * fh->m_fThrust;
                    } else {
                        param_6 = fh->m_fThrust * 0.0;
                    }
                }
                pMat = param_1->m_matrix;
                local_14 = param_1->m_mass;
                local_1c = local_14 * param_6 * pMat->up.x;
                local_18 = local_14 * pMat->up.y * param_6;
                local_14 = local_14 * param_6 * pMat->up.z;
                local_10 = gTimeStep * local_1c;
                local_c = local_18 * gTimeStep;
                local_8 = gTimeStep * local_14;
                ((CPhysical*)((intptr_t)this))->ApplyMoveForce(MakeVector(local_10, local_c, local_8));
                pMat = param_1->m_matrix;
                local_10 = g_94ba28 * pMat->up.x;
                local_c = pMat->up.y * g_94ba28;
                local_8 = g_94ba28 * pMat->up.z;
                local_64.y = pMat->at.y - local_c;
                local_64.z = pMat->at.z - local_8;
                local_64.x = pMat->at.x - local_10;
                local_64.Normalise();
                local_30 = local_64.z * local_3c.z + local_64.y * local_3c.y + local_3c.x * local_64.x;
                param_6 = 0.22f;
                if (param_1->m_nVehicleType == 0) {
                    fVar1 = -g_94ba18;
                    param_6 = local_30;
                    if (local_30 < fVar1) {
                        param_6 = fVar1;
                    }
                    if (param_6 <= (float)0.0) {
                        if (local_30 < fVar1) {
                            local_30 = fVar1;
                        }
                    } else {
                        local_30 = 0.0;
                    }
                    fVar1 = ((CAutomobile*)param_1)->m_wheelSpeed[1] - gTimeStep * g_94ba14 * local_30;
                    ((CAutomobile*)param_1)->m_wheelSpeed[1] = fVar1;
                    fVar19 = pow((double)0.997f, (double)gTimeStep);
                    fVar1 = (float)fVar19 * fVar1;
                    ((CAutomobile*)param_1)->m_wheelSpeed[1] = fVar1;
                    if (fVar1 <= (float)0.4000000059604645) {
                        if (((CAutomobile*)param_1)->m_wheelSpeed[1] < 0.08f) {
                            ((CAutomobile*)param_1)->m_wheelSpeed[1] = 0.08f;
                        }
                    } else {
                        *(unsigned int*)&((CAutomobile*)param_1)->m_wheelSpeed[1] = 0.4f;
                    }
                    param_6 = ((CAutomobile*)param_1)->m_wheelSpeed[1];
                }
                fVar1 = param_6 * g_94ba20 - local_30 * g_94ba24;
                fVar2 = (float)0.00800000037997961;
                local_8 = param_1->m_mass;
                local_10 = local_8 * fVar1 * local_64.x * fVar2;
                local_c = fVar1 * local_64.y * fVar2 * local_8;
                local_8 = local_8 * fVar1 * fVar2 * local_64.z;
                local_1c = gTimeStep * local_10;
                local_18 = local_c * gTimeStep;
                local_14 = gTimeStep * local_8;
                ((CPhysical*)((intptr_t)this))->ApplyMoveForce(MakeVector(local_1c, local_18, local_14));
            } else {
                pMat = param_1->m_matrix;
                local_28.x = pMat->at.x;
                local_28.y = pMat->at.y;
                local_28.z = pMat->at.z;
                if ((param_1->m_vehicleFlagBytes[3] & 0x10) == 0) {
                    if (param_1->m_modelIndex == 0x208) {
                        fVar16 = (float)(int)((CAutomobile*)param_1)->m_wMiscComponentAngle;
                        local_30 = (fVar16 * (float)1.5707963705062866) / (float)(int)CPlane::HARRIER_NOZZLE_ROTATE_LIMIT;
                        fVar19 = (double)sin(local_30);
                        local_14 = (float)fVar19;
                        local_1c = local_14 * pMat->at.x;
                        local_18 = pMat->at.y * local_14;
                        local_14 = local_14 * pMat->at.z;
                        fVar19 = cos((double)local_30);
                        local_8 = (float)fVar19;
                        local_10 = local_8 * pMat->up.x;
                        local_c = pMat->up.y * local_8;
                        local_8 = local_8 * pMat->up.z;
                        local_58 = local_10 + local_1c;
                        local_54 = local_c + local_18;
                        local_50 = local_8 + local_14;
                        local_28.x = local_58;
                        local_28.y = local_54;
                        local_28.z = local_50;
                    }
                } else {
                    fVar19 = asin((double)pMat->at.x);
                    fVar19 = (double)sin((float)((float)fVar19 * 4.0));
                    local_28.x = (float)fVar19;
                    fVar19 = asin((double)pMat->at.y);
                    fVar19 = (double)sin((float)((float)fVar19 * 4.0));
                    local_28.y = (float)fVar19;
                    fVar19 = acos((double)pMat->at.z);
                    fVar19 = (double)cos((float)((float)fVar19 * 4.0));
                    local_28.z = (float)fVar19;
                }
                local_30 = local_28.z * local_3c.z + local_28.y * local_3c.y + local_3c.x * local_28.x;
                if (0.0 < local_30) {
                    local_30 = local_30 + local_30;
                }
                if ((-9999.99f == param_6) && (param_6 = 0.0, pad != 0)) {
                    sVar8 = pad->GetAccelerate();
                    sVar9 = pad->GetBrake();
                    param_6 = (float)((int)sVar8 - (int)sVar9) / (float)255.0;
                    sVar8 = pad->GetCarGunUpDown();
                    if (1.0f < fabs((float)(int)sVar8)) {
                        sVar8 = pad->GetCarGunUpDown();
                        param_6 = (float)(int)sVar8 * (float)0.0078125;
                    }
                }
                fVar16 = param_1->m_pFlyingHandlingData->m_fThrust;
                fVar1 = (float)0.44999998807907104;
                fVar2 = (float)0.5 - param_1->m_vecMoveSpeed.z;
                fVar3 = (float)0.0 * fVar2;
                fVar5 = (float)0.00800000037997961;
                local_8 = param_1->m_mass;
                local_10 = local_8 * fVar3 * fVar5;
                local_c = fVar3 * fVar5 * local_8;
                local_8 = local_8 * fVar5 * fVar2;
                local_1c = gTimeStep * local_10;
                local_18 = local_c * gTimeStep;
                local_14 = gTimeStep * local_8;
                ((CPhysical*)((intptr_t)this))->ApplyMoveForce(MakeVector(local_1c, local_18, local_14));
                param_6 = (fVar16 * param_6 + fVar1) - param_1->m_pFlyingHandlingData->m_fThrustFallOff * local_30;
                fVar19 = (double)HeightAboveCeiling((param_1->m_matrix == 0 ? param_1->m_placement.z : param_1->m_matrix->pos.z), param_2);
                if ((double)0.0f < fVar19) {
                    fVar19 = (double)HeightAboveCeiling((extraout_EDX_01 == 0 ? param_1->m_placement.z : extraout_EDX_01->pos.z), param_2);
                    param_6 = (float)((10.0 / (fVar19 + 10.0)) *
                                      (double)param_6);
                }
                fVar16 = (float)0.00800000037997961;
                local_8 = param_1->m_mass;
                local_10 = local_8 * param_6 * local_28.x * fVar16;
                local_c = param_6 * local_28.y * fVar16 * local_8;
                local_8 = local_8 * param_6 * fVar16 * local_28.z;
                local_1c = gTimeStep * local_10;
                local_18 = local_c * gTimeStep;
                local_14 = gTimeStep * local_8;
                ((CPhysical*)((intptr_t)this))->ApplyMoveForce(MakeVector(local_1c, local_18, local_14));
                fVar16 = local_2c;
            }
            pMat = param_1->m_matrix;
            if (pMat->at.z <= 0.0) {
                fVar1 = param_1->m_pFlyingHandlingData->m_fFormLift;
                if (0.0 <= pMat->right.z) {
                    fVar1 = -fVar1;
                }
                local_10 = pMat->right.x + local_70.x;
                local_c = pMat->right.y + local_70.y;
                local_8 = pMat->right.z + local_70.z;
                local_14 = param_1->m_pFlyingHandlingData->m_fAttackLift * fVar1 * param_1->m_turnMass *
                           gTimeStep;
                local_1c = local_14 * pMat->at.x;
                local_18 = pMat->at.y * local_14;
                local_14 = local_14 * pMat->at.z;
                ((CPhysical*)((intptr_t)this))->ApplyTurnForce(MakeVector(local_1c, local_18, local_14), MakeVector(local_10, local_c, local_8));
                pMat = param_1->m_matrix;
                fVar1 = param_1->m_pFlyingHandlingData->m_fFormLift;
                if (0.0 <= pMat->up.z) {
                    fVar1 = -fVar1;
                }
                local_10 = pMat->up.x + local_70.x;
                local_c = pMat->up.y + local_70.y;
                local_8 = pMat->up.z + local_70.z;
                local_14 = param_1->m_pFlyingHandlingData->m_fAttackLift * fVar1 * param_1->m_turnMass *
                           gTimeStep;
                local_1c = local_14 * pMat->at.x;
                local_18 = pMat->at.y * local_14;
                local_14 = local_14 * pMat->at.z;
                ((CPhysical*)((intptr_t)this))->ApplyTurnForce(MakeVector(local_1c, local_18, local_14), MakeVector(local_10, local_c, local_8));
            } else {
                local_8 = param_1->m_pFlyingHandlingData->m_fWindMult;
                local_10 = local_8 * gWindDir.x;
                local_c = local_8 * gWindDir.y;
                local_8 = local_8 * gWindDir.z;
                local_28.x = local_10 + 0.0;
                local_28.y = local_c + 0.0;
                local_28.z = local_8 + (float)1.0;
                local_28.Normalise();
                fh = param_1->m_pFlyingHandlingData;
                pMat = param_1->m_matrix;
                fVar16 = -fh->m_fFormLift;
                clampLow = (double)fVar16;
                fVar19 = (double)DotProduct(pMat->right, local_28);
                if (clampLow <= fVar19) {
                    fVar19 = (double)DotProduct(pMat->right, local_28);
                } else {
                    fVar19 = (double)fVar16;
                }
                local_30 = (float)fVar19;
                if (local_30 <= fh->m_fFormLift) {
                    clampLow = (double)fVar16;
                    fVar19 = (double)DotProduct(pMat->right, local_28);
                    if (clampLow <= fVar19) {
                        fVar19 = (double)DotProduct(pMat->right, local_28);
                    } else {
                        fVar19 = (double)fVar16;
                    }
                } else {
                    fVar19 = (double)fh->m_fFormLift;
                }
                local_10 = pMat->right.x + local_70.x;
                local_c = pMat->right.y + local_70.y;
                local_8 = pMat->right.z + local_70.z;
                local_14 = -(float)fVar19 * fh->m_fAttackLift * param_1->m_turnMass *
                           gTimeStep;
                local_1c = local_14 * pMat->at.x;
                local_18 = pMat->at.y * local_14;
                local_14 = local_14 * pMat->at.z;
                ((CPhysical*)((intptr_t)this))->ApplyTurnForce(MakeVector(local_1c, local_18, local_14), MakeVector(local_10, local_c, local_8));
                pMat = param_1->m_matrix;
                fVar16 = -param_1->m_pFlyingHandlingData->m_fFormLift;
                pVec = &pMat->up;

                clampLow = (double)fVar16;
                fVar19 = (double)DotProduct(*pVec, local_28);
                if (clampLow <= fVar19) {
                    fVar19 = (double)DotProduct(*pVec, local_28);
                } else {
                    fVar19 = (double)fVar16;
                }
                local_30 = (float)fVar19;
                if (local_30 <= param_1->m_pFlyingHandlingData->m_fFormLift) {
                    clampLow = (double)fVar16;
                    fVar19 = (double)DotProduct(*pVec, local_28);
                    if (clampLow <= fVar19) {
                        fVar19 = (double)DotProduct(*pVec, local_28);
                    } else {
                        fVar19 = (double)fVar16;
                    }
                } else {
                    fVar19 = (double)param_1->m_pFlyingHandlingData->m_fFormLift;
                }
                local_10 = pVec->x + local_70.x;
                local_c = pMat->up.y + local_70.y;
                local_8 = pMat->up.z + local_70.z;
                local_14 = -(float)fVar19 * param_1->m_pFlyingHandlingData->m_fAttackLift *
                           param_1->m_turnMass * gTimeStep;
                local_1c = local_14 * pMat->at.x;
                local_18 = pMat->at.y * local_14;
                local_14 = local_14 * pMat->at.z;
                ((CPhysical*)((intptr_t)this))->ApplyTurnForce(MakeVector(local_1c, local_18, local_14), MakeVector(local_10, local_c, local_8));
                fVar16 = local_2c;
            }
            if (CHeli::TestForNewRandomHelisTimer == '\0') {
                if ((-9999.99f == param_4) && (param_4 = 0.0, pad != 0)) {
                    sVar8 = pad->GetSteeringUpDown();
                    param_4 = (float)(int)sVar8 * (float)0.0078125;
                }
                if ((-9999.99f == param_5) && (param_5 = 0.0, pad != 0)) {
                    sVar8 = pad->GetSteeringLeftRight();
                    param_5 = (float)-(int)sVar8 * (float)0.0078125;
                }
                if ((-9999.99f == param_3) && (param_3 = 0.0, pad != 0)) {
                    bVar7 = pad->GetLookRight();
                    param_3 = (float)bVar7;
                    cVar6 = pad->GetLookLeft();
                    if (cVar6 != '\0') {
                        param_3 = -1.0f;
                    }
                    sVar8 = pad->GetCarGunLeftRight();
                    if (1.0f < fabs((float)(int)sVar8)) {
                        sVar8 = pad->GetCarGunLeftRight();
                        goto LAB_00714737;
                    }
                }
            } else {
                if ((-9999.99f == param_4) && (param_4 = 0.0, pad != 0)) {
                    sVar8 = pad->GetSteeringUpDown();
                    param_4 = (float)(int)sVar8 * (float)0.0078125;
                }
                if ((-9999.99f == param_5) && (param_5 = 0.0, pad != 0)) {
                    bVar7 = pad->GetLookLeft();
                    param_5 = (float)bVar7;
                }
                if ((-9999.99f == param_3) && (param_3 = 0.0, pad != 0)) {
                    cVar6 = pad->GetLookRight();
                    if (cVar6 != '\0') {
                        param_5 = -1.0f;
                    }
                    sVar8 = pad->GetSteeringLeftRight();
                LAB_00714737:
                    param_3 = (float)(int)sVar8 * (float)0.0078125;
                }
            }
            if ((param_1->m_vehicleFlagBytes[3] & 0x10) != 0) {
                fh = param_1->m_pFlyingHandlingData;
                fVar19 = asin((double)(fh->m_fPitch / fh->m_fAttackLift));
                fVar19 = (double)sin((float)((float)fVar19 * 0.25));
                fVar16 = ((float)fVar19 * fh->m_fAttackLift) / fh->m_fPitch;
                param_4 = fVar16 * param_4;
                param_5 = fVar16 * param_5;
            }
            pMat = param_1->m_matrix;
            local_58 = pMat->up.x + local_70.x;
            local_54 = pMat->up.y + local_70.y;
            local_50 = pMat->up.z + local_70.z;
            fVar16 = param_1->m_pFlyingHandlingData->m_fPitch;
            local_8 = param_1->m_turnMass;
            local_10 = local_8 * fVar16 * param_4 * pMat->at.x;
            local_c = pMat->at.y * param_4 * fVar16 * local_8;
            local_8 = local_8 * fVar16 * param_4 * pMat->at.z;
            local_1c = gTimeStep * local_10;
            local_18 = local_c * gTimeStep;
            local_14 = gTimeStep * local_8;
            ((CPhysical*)((intptr_t)this))->ApplyTurnForce(MakeVector(local_1c, local_18, local_14), MakeVector(local_58, local_54, local_50));
            pMat = param_1->m_matrix;
            local_58 = pMat->right.x + local_70.x;
            local_54 = pMat->right.y + local_70.y;
            local_50 = pMat->right.z + local_70.z;
            fVar16 = param_1->m_pFlyingHandlingData->m_fRoll;
            local_8 = param_1->m_turnMass;
            local_10 = local_8 * fVar16 * param_5 * pMat->at.x;
            local_c = local_8 * pMat->at.y * param_5 * fVar16;
            local_8 = local_8 * fVar16 * param_5 * pMat->at.z;
            local_1c = gTimeStep * local_10;
            local_18 = local_c * gTimeStep;
            local_14 = gTimeStep * local_8;
            ((CPhysical*)((intptr_t)this))->ApplyTurnForce(MakeVector(local_1c, local_18, local_14), MakeVector(local_58, local_54, local_50));
            pMat = param_1->m_matrix;
            fVar16 = (pMat->right.z * local_3c.z + local_3c.x * pMat->right.x + pMat->right.y * local_3c.y) *
                     (float)-1.0;
            local_3c.z = fVar16 * param_1->m_pFlyingHandlingData->m_fSideSlip * fabs(fVar16);
            local_3c.x = local_3c.z * pMat->right.x;
            local_3c.y = local_3c.z * pMat->right.y;
            local_3c.z = local_3c.z * pMat->right.z;
            local_8 = param_1->m_mass;
            local_10 = local_8 * local_3c.x;
            local_c = local_8 * local_3c.y;
            local_8 = local_8 * local_3c.z;
            local_1c = gTimeStep * local_10;
            local_18 = local_c * gTimeStep;
            local_14 = gTimeStep * local_8;
            ((CPhysical*)((intptr_t)this))->ApplyMoveForce(MakeVector(local_1c, local_18, local_14));
            pMat = param_1->m_matrix;
            local_3c.z = (param_1->m_pFlyingHandlingData->m_fYaw * param_3 +
                        param_1->m_pFlyingHandlingData->m_fYawStab * fVar16 * fabs(fVar16)) *
                       param_1->m_turnMass * gTimeStep;
            local_3c.x = local_3c.z * pMat->right.x;
            local_3c.y = local_3c.z * pMat->right.y;
            local_3c.z = local_3c.z * pMat->right.z;
            local_10 = -pMat->up.x;
            local_c = -pMat->up.y;
            local_8 = -pMat->up.z;
            local_1c = local_70.x + local_10;
            local_18 = local_c + local_70.y;
            local_14 = local_8 + local_70.z;
            ((CPhysical*)((intptr_t)this))->ApplyTurnForce(MakeVector(local_3c.x, local_3c.y, local_3c.z), MakeVector(local_1c, local_18, local_14));
            pMat = param_1->m_matrix;
            local_58 = pMat->right.x + local_70.x;
            local_54 = pMat->right.y + local_70.y;
            local_50 = pMat->right.z + local_70.z;
            fVar16 = param_1->m_pFlyingHandlingData->m_fYaw;
            local_8 = param_1->m_turnMass;
            local_10 = local_8 * fVar16 * param_3 * pMat->up.x;
            local_c = pMat->up.y * param_3 * fVar16 * local_8;
            local_8 = local_8 * fVar16 * param_3 * pMat->up.z;
            local_1c = gTimeStep * local_10;
            local_18 = local_c * gTimeStep;
            local_14 = gTimeStep * local_8;
            ((CPhysical*)((intptr_t)this))->ApplyTurnForce(MakeVector(local_1c, local_18, local_14), MakeVector(local_58, local_54, local_50));
    }
    local_3c.x = 0.0;
    local_3c.y = 0.0;
    local_3c.z = 0.0;
    fVar19 = pow((double)param_1->m_pFlyingHandlingData->m_vecTurnRes.x, (double)gTimeStep);
    local_64.x = (float)fVar19;
    fVar19 = pow((double)param_1->m_pFlyingHandlingData->m_vecTurnRes.y, (double)gTimeStep);
    local_64.y = (float)fVar19;
    fVar19 = pow((double)param_1->m_pFlyingHandlingData->m_vecTurnRes.z, (double)gTimeStep);
    local_64.z = (float)fVar19;
    
    local_80 = Multiply3x3_VM(param_1->m_vecTurnSpeed, *param_1->m_matrix);
    param_6 = 1.0;
    if (((param_2 == 3) || (param_2 == 4)) || (param_2 == 5)) {
        fVar19 = sqrt((double)((param_1->m_vecMoveSpeed.x * param_1->m_vecMoveSpeed.x + param_1->m_vecMoveSpeed.y * param_1->m_vecMoveSpeed.y) + param_1->m_vecMoveSpeed.z * param_1->m_vecMoveSpeed.z));
        fVar19 = (double)(float)fVar19 + (double)(float)fVar19;
    } else if (param_2 == 1) {
        fVar19 = (double)(&param_1->m_vecMoveSpeed)->Magnitude();
        fVar19 = fVar19 * 6.0;
    } else {
        if ((param_2 != 6) && (param_2 != 8)) goto LAB_00714c95;
        fVar19 = (double)(&param_1->m_vecMoveSpeed)->Magnitude();
        fVar19 = fVar19 + 1.0;
    }
    param_6 = (float)fVar19;
LAB_00714c95:
    fh = param_1->m_pFlyingHandlingData;
    if (fh->m_vecSpeedRes.x <= 0.0) {
        fVar19 = pow((double)param_6, (double)gTimeStep);
        local_80.x = (float)fVar19 * local_80.x;
    } else {
        fVar19 = pow((double)(float)(local_64.x / ((fh->m_vecSpeedRes.x * local_80.x) * local_80.x + 1.0)), (double)gTimeStep);
        local_3c.x = local_80.x * (float)fVar19 - local_80.x;
    }
    if (fh->m_vecSpeedRes.y <= 0.0) {
        fVar19 = pow((double)param_6, (double)gTimeStep);
        local_80.y = (float)fVar19 * local_80.y;
    } else {
        fVar19 = pow((double)(float)(local_64.y / ((fh->m_vecSpeedRes.y * local_80.y) * local_80.y + 1.0)), (double)gTimeStep);
        local_3c.y = local_80.y * (float)fVar19 - local_80.y;
    }
    if (fh->m_vecSpeedRes.z <= 0.0) {
        fVar19 = pow((double)param_6, (double)gTimeStep);
        local_80.z = (float)fVar19 * local_80.z;
    } else {
        fVar19 = pow((double)(float)(local_64.z / ((fh->m_vecSpeedRes.z * local_80.z) * local_80.z + 1.0)), (double)gTimeStep);
        local_3c.z = local_80.z * (float)fVar19 - local_80.z;
    }
    pVec2 = Multiply3x3_MV(&local_98,param_1->m_matrix, &local_80);
    param_1->m_vecTurnSpeed.x = pVec2->x;
    local_3c.x = param_6 * local_3c.x;
    param_1->m_vecTurnSpeed.y = pVec2->y;
    param_1->m_vecTurnSpeed.z = pVec2->z;
    local_3c.y = local_3c.y * param_6;
    local_3c.z = param_6 * local_3c.z;
    if (local_3c.x != 0.0) {
        pMat = param_1->m_matrix;
        fVar16 = (float)-1.0;
        local_1c = local_3c.x * pMat->up.x * fVar16;
        local_18 = pMat->up.y * fVar16 * local_3c.x;
        local_14 = local_3c.x * fVar16 * pMat->up.z;
        local_50 = param_1->m_turnMass;
        local_58 = local_50 * local_1c;
        local_54 = local_18 * local_50;
        local_50 = local_50 * local_14;
        local_10 = pMat->at.x + local_70.x;
        local_c = pMat->at.y + local_70.y;
        local_8 = pMat->at.z + local_70.z;
        ((CPhysical*)((intptr_t)this))->ApplyTurnForce(MakeVector(local_58, local_54, local_50), MakeVector(local_10, local_c, local_8));
    }
    if (local_3c.y != 0.0) {
        pMat = param_1->m_matrix;
        fVar16 = (float)-1.0;
        local_1c = local_3c.y * pMat->at.x * fVar16;
        local_18 = pMat->at.y * fVar16 * local_3c.y;
        local_14 = local_3c.y * fVar16 * pMat->at.z;
        local_50 = param_1->m_turnMass;
        local_58 = local_50 * local_1c;
        local_54 = local_18 * local_50;
        local_50 = local_50 * local_14;
        local_10 = pMat->right.x + local_70.x;
        local_c = pMat->right.y + local_70.y;
        local_8 = pMat->right.z + local_70.z;
        ((CPhysical*)((intptr_t)this))->ApplyTurnForce(MakeVector(local_58, local_54, local_50), MakeVector(local_10, local_c, local_8));
    }
    if (local_3c.z != 0.0) {
        pMat = param_1->m_matrix;
        fVar16 = (float)-1.0;
        local_1c = local_3c.z * pMat->right.x * fVar16;
        local_18 = pMat->right.y * fVar16 * local_3c.z;
        local_14 = local_3c.z * fVar16 * pMat->right.z;
        local_50 = param_1->m_turnMass;
        local_58 = local_50 * local_1c;
        local_54 = local_18 * local_50;
        local_50 = local_50 * local_14;
        local_10 = pMat->up.x + local_70.x;
        local_c = pMat->up.y + local_70.y;
        local_8 = pMat->up.z + local_70.z;
        ((CPhysical*)((intptr_t)this))->ApplyTurnForce(MakeVector(local_58, local_54, local_50), MakeVector(local_10, local_c, local_8));
    }
    
    if (2.25f < local_74[1] * local_74[1] + *local_74 * *local_74 + local_74[2] * local_74[2]) {
        local_8 = (float)1.5;
        local_10 = *local_74 * local_8;
        local_c = local_74[1] * local_8;
        local_8 = local_8 * local_74[2];
        fVar19 = sqrt((double)(local_74[1] * local_74[1] + *local_74 * *local_74 + local_74[2] * local_74[2]));
        local_14 = 1.0 / (float)fVar19;
        local_1c = local_14 * local_10;
        *local_74 = local_1c;
        local_18 = local_c * local_14;
        local_74[1] = local_18;
        local_14 = local_14 * local_8;
        local_74[2] = local_14;
    }
    if (param_1->m_vecTurnSpeed.z * param_1->m_vecTurnSpeed.z +
            param_1->m_vecTurnSpeed.x * param_1->m_vecTurnSpeed.x + param_1->m_vecTurnSpeed.y * param_1->m_vecTurnSpeed.y <=
        0.04f) {
        return;
    }
    local_8c.z = (float)0.20000000298023224;
    local_8c.x = param_1->m_vecTurnSpeed.x * local_8c.z;
    local_8c.y = param_1->m_vecTurnSpeed.y * local_8c.z;
    local_8c.z = local_8c.z * param_1->m_vecTurnSpeed.z;
    fVar19 = sqrt((double)(param_1->m_vecTurnSpeed.x * param_1->m_vecTurnSpeed.x + param_1->m_vecTurnSpeed.y * param_1->m_vecTurnSpeed.y + param_1->m_vecTurnSpeed.z * param_1->m_vecTurnSpeed.z));
    pVec2 = (&(local_98 = (local_8c /((float)fVar19))));
    param_1->m_vecTurnSpeed.x = pVec2->x;
    param_1->m_vecTurnSpeed.y = pVec2->y;
    param_1->m_vecTurnSpeed.z = pVec2->z;
    return;
}

// 0x715180
// sic: the original returns false whatever it hit (xor al, al before the epilogue); the callers test al
bool CVehicle::BladeColSectorList(CPtrList* sectorList, CColModel* bladeCol, CMatrix* mat, int axis, float damageScale) {
    CVector axisVec = CVector(0.0f, 0.0f, 0.0f); // the blade's axis in its own frame (the direction of the spin)
    CVector dir;                          // the matrix row along the blade, flipped for the negative axes
    CVector tmp;
    CVector center;
    CPtrNode* node = sectorList->head;
    switch ((short)axis) {
        case 1:
            axisVec.x = 0.2f;
            dir = mat->right;
            break;
        case 2:
            axisVec.y = 0.2f;
            dir = mat->up;
            break;
        case 3:
            axisVec.z = 0.2f;
            dir = mat->at;
            break;
        case -3:
            axisVec.z = -0.2f;
            dir.x = -mat->at.x;
            dir.y = -mat->at.y;
            dir.z = -mat->at.z;
            break;
        case -2:
            axisVec.y = -0.2f;
            dir.x = -mat->up.x;
            dir.y = -mat->up.y;
            dir.z = -mat->up.z;
            break;
        case -1:
            axisVec.x = -0.2f;
            dir.x = -mat->right.x;
            dir.y = -mat->right.y;
            dir.z = -mat->right.z;
            break;
    }
    axisVec = *Multiply3x3_MV(&tmp, mat, &axisVec);
    center = bladeCol->m_boundSphere.m_center;
    center = *MultiplyMatrixWithVector(&tmp, mat, &center);
    for (; node != 0; node = node->next) {
        CEntity* entity = (CEntity*)node->item;
        if (entity == this || (entity->m_flags & 1) == 0 || entity->m_ScanCode == gScanCode)
            continue;
        entity->m_ScanCode = gScanCode;
        CColModel* entityCol;
        if ((entity->m_typeStatus & 7) == 3) {
            entityCol = ((CPedModelInfo*)gModelInfos[entity->m_modelIndex])->AnimatePedColModelSkinned((RpClump*)entity->m_rwObject);
        } else {
            entityCol = entity->GetColModel();
        }
        if (((entity->m_typeStatus & 7) == 4 && ((CObject*)entity)->m_objectType == 3) || entityCol == 0)
            continue;
        if (entity->m_matrix == 0) {
            ((CPlaceable*)entity)->AllocateMatrix();
            entity->m_placement.UpdateMatrix(entity->m_matrix);
        }
        int numPoints = ProcessColModels(mat, bladeCol, entity->m_matrix, entityCol, gSharedTempColPoints, 0, (float*)0, 0);
        if (numPoints < 1)
            continue;
        if ((entity->m_typeStatus & 7) == 3) {
            CPed* ped = (CPed*)entity;
            CVector* pedPos = ped->m_matrix ? &ped->m_matrix->pos : ped->m_placement.GetPos();
            CVector* vehiclePos = ((CPlaceable*)this)->GetPosition();
            CVector2D away;
            away.x = vehiclePos->x - pedPos->x;
            away.y = vehiclePos->y - pedPos->y;
            away.Normalise();
            unsigned int quadrant = ped->GetDirectionQuadrant(&away.x);
            if (((CPhysical*)ped)->m_attachedTo == 0) {
                ped->m_nPedFlags = ped->m_nPedFlags & 0xfffffffe;
                float pushX = away.x * (float)-5.0;
                float pushY = (float)-5.0 * away.y;
                ((CPhysical*)ped)->ApplyMoveForce(MakeVector(pushX, pushY, 5.0f));
            }
            {
                CDamageCalc calc((CEntity*)this, 1000.0f, 0x32, 3, false);                         // the constructor at 4b4bf0
                CEventDamage evd((CEntity*)this, gTimeMs, 0x32, 3, quadrant, false, false); // the constructor at 4b5070
                if (!evd.AffectsPed(ped)) {
                    evd.response.field_a = 1;
                } else {
                    calc.ComputeDamageResponse(ped, &evd.response, true);
                }
                ped->m_intelligence->GetEventGroup()->Add(&evd, false);
            }
            if (BloodOn()) {
                CVector bloodVelocity = CVector(away.x * (float)0.009999999776482582, away.y * (float)0.009999999776482582, 0.01f);
                CVector* bloodBase = ped->m_matrix ? &ped->m_matrix->pos : ped->m_placement.GetPos();
                CVector bloodPos = CVector(bloodBase->x + away.x * (float)0.3499999940395355, away.y * (float)0.3499999940395355 + bloodBase->y,
                                    bloodBase->z + (float)0.6000000238418579);
                if (((CEntity*)ped)->IsOnScreen()) {
                    gFx.AddBlood(&bloodPos, &bloodVelocity, 0x10, ped->m_fContactSurfaceBrightness);
                }
            }
            continue;
        }
        if (entity->m_modelIndex == 0x159)
            continue;
        float softCollision = 0.0f;
        bool anyHit = false;
        CVector point;
        float savedElasticity = this->m_elasticity;
        this->m_elasticity = 1.0f;
        if (0 < numPoints) {
            for (short i = 0; i < numPoints; i++) {
                point = gSharedTempColPoints[i].point;
                CVector rel = CVector(point.x - center.x, point.y - center.y, point.z - center.z);
                float along = dir.z * rel.z + rel.x * dir.x + dir.y * rel.y;
                float absAlong = fabs(along);
                CColPoint& contact = gSharedTempColPoints[i];
                float tolerance;
                if ((absAlong <= g_94ba2c + g_94ba2c) ||
                    (tolerance = fabs(contact.normal.z * rel.z + rel.x * contact.normal.x + contact.normal.y * rel.y) *
                                 (float)0.30000001192092896,
                     absAlong <= tolerance)) {
                    anyHit = true;
                    CVector offAxis = CVector(dir.x * along, dir.y * along, dir.z * along);
                    point.x = point.x - offAxis.x;
                    point.y = point.y - offAxis.y;
                    point.z = point.z - offAxis.z;
                    CVector tangent = CVector(point.x - center.x, point.y - center.y, point.z - center.z);
                    CVector cross = (tmp = CrossProduct(axisVec, tangent));
                    CVector sparkDir = CVector(this->m_vecMoveSpeed.x + cross.x, this->m_vecMoveSpeed.y + cross.y,
                                        this->m_vecMoveSpeed.z + cross.z);
                    double magnitude = sparkDir.NormaliseAndMag();
                    float sparkSpeed = (float)(magnitude * 15.0);
                    gFx.AddSparks(&point, &sparkDir, sparkSpeed, 0x10, MakeVector(0, 0, 0), 1, 0.2f, 1.0f);
                    if (this->m_nVehicleType == 0) {
                        float& wheelSpeed = ((CAutomobile*)this)->m_wheelSpeed[1];
                        if (wheelSpeed <= 0.15f) {
                            if (!(0.075f <= wheelSpeed) && !(wheelSpeed <= 0.0))
                                wheelSpeed = wheelSpeed * (float)-1.0;
                        } else {
                            ((CPhysical*)this)->ApplySoftCollision(entity, &contact, &softCollision);
                            CVector arm = CVector(point.x - center.x, point.y - center.y, point.z - center.z);
                            float forceScale = this->m_turnMass * (float)-0.0005000000237487257;
                            ((CPhysical*)this)->ApplyTurnForce(MakeVector(forceScale * cross.x, cross.y * forceScale, forceScale * cross.z), MakeVector(arm.x, arm.y, arm.z));
                            wheelSpeed = 0.15f;
                        }
                    }
                    float massTerm = (this->m_mass * (float)100.0) / (float)3000.0;
                    float impulse = softCollision;
                    if (softCollision < massTerm)
                        impulse = massTerm;
                    float damage = impulse * damageScale;
                    ((CPhysical*)this)->RecordCollision(damage, entity, &contact, 1.0f);
                }
            }
            if (anyHit && (entity->m_typeStatus & 7) != 3 &&
                (g_cb92ec < gTimeMs || gTimeMs < (unsigned int)((int)g_cb92ec + -2000))) {
                bool report = false;
                if (this->m_typeStatus >> 3 == 0) {
                    CVector* cam = gCamera.GetGameCamPosition();
                    point.x = point.x - cam->x;
                    point.y = point.y - cam->y;
                    point.z = point.z - cam->z;
                    point.Normalise();
                    float scale = (float)4.0;
                    CVector offset = CVector(point.x * scale, point.y * scale, scale * point.z);
                    cam = gCamera.GetGameCamPosition();
                    point.x = offset.x + cam->x;
                    point.y = cam->y + offset.y;
                    point.z = cam->z + offset.z;
                    report = true;
                } else if (this->m_typeStatus >> 3 == 8) {
                    report = true;
                }
                if (report)
                    AudioEngine.ReportCollision((CEntity*)this, entity, 0x40, 0x3f, &point, 0, 0.15f, 1.0f, false, false);
                g_cb92ec = RandomRange(g_94ba30, g_94ba34) + (int)gTimeMs;
            }
        }
        this->m_elasticity = savedElasticity;
    }
    return false;
}

// thiscall (ecx is the vehicle, unused here), 4 stack arguments, ret 0x10: the callers load ecx
// 0x715b80
void CVehicle::SetComponentRotation(RwFrame* frame, int axis, float angle, bool keepPos) {
    if (frame != 0) {
        CVector old;
        CMatrix m;
        m.m_attached = 0;
        m.m_ownsAttached = 0;
        m.Attach(&frame->modelling, false);
        old = m.pos;
        if (keepPos) {
            if (axis == 2) m.SetRotateZ(angle);
            else if (axis == 1) m.SetRotateY(angle);
            else if (axis == 0) m.SetRotateX(angle);
        } else {
            float nx = -m.pos.x, ny = -m.pos.y, nz = -m.pos.z;
            m.pos.x += nx;
            m.pos.y += ny;
            m.pos.z += nz;
            if (axis == 2) m.RotateZ(angle);
            else if (axis == 1) m.RotateY(angle);
            else if (axis == 0) m.RotateX(angle);
        }
        m.pos.x += old.x;
        m.pos.y += old.y;
        m.pos.z += old.z;
        m.UpdateRW();
    }
}

// 0x715e30
void CVehicle::ProcessBoatControl(tBoatHandlingData* boat, float* param_3, bool param_4, bool param_5) {
    tBoatHandlingData* param_2 = boat;
    CVehicle* param_1 = this;
    unsigned int* puVar1;
    float fVar2;
    float fVar3;
    unsigned int uVar4;
    unsigned int uVar5;
    int iVar6;
    bool bVar7;
    double dVar8;
    char cVar9;
    short sVar10;
    unsigned int* puVar11;
    CColModel* pColModel;
    CMatrix* matx; // this->m_matrix (the matrix sites of this function)
    CVector* pvVar13;
    CVector* pvVar14;
    double fVar15;
    float fVar16;
    float fVar17;
    float fVar18;
    CVector local_e0;
    unsigned char local_d4[56];
    unsigned char local_9c[10];
    unsigned char local_92;
    CVector local_88;
    float local_7c;
    CPad* local_78;
    CVector local_74;
    float local_68;
    CVector local_64;
    CBoat* local_58;
    float local_54;
    CVector local_50;
    float local_44;
    float local_40;
    double local_3c;
    float steerCos; // cos of the steering angle (the draft kept it in the high dword of local_3c)
    float local_34;
    float local_30;
    unsigned char local_29;
    CVector local_28;
    CVector local_1c;

    local_74.x = 0.0;
    local_74.y = 0.0;
    local_74.z = 0.0;
    local_64.x = 0.0;
    local_64.y = 0.0;
    local_64.z = 0.0;
    local_58 = 0;
    if (this->m_nVehicleSubType == 5) {
        local_58 = (CBoat*)param_1;
    }
    cVar9 = gBuoyancy.ProcessBuoyancyBoat(param_1, this->m_buoyancyConstant, &local_74, &local_64, param_4);
    fVar2 = -0.6f;
    dVar8 = 0.05;
    if (cVar9 == '\0') {
        this->m_physicalFlags = this->m_physicalFlags & 0xfffffeff;
        local_29 = 0;
        goto LAB_007172e2;
    }
    if (local_64.z <=
        this->m_mass * (float)0.1f * (float)0.00800000037997961 * gTimeStep) {
        this->m_physicalFlags = this->m_physicalFlags & 0xfffffeff;
        local_29 = 0;
    LAB_00716032:
        this->m_vehicleFlagBytes[3] = this->m_vehicleFlagBytes[3] & 0xbf;
    } else {
        this->m_physicalFlags = this->m_physicalFlags | 0x100;
        local_29 = 1;
        if (((fVar2 <= this->m_matrix->at.z) ||
             (local_30 = fabs(this->m_vecMoveSpeed.x), dVar8 <= (double)local_30)) ||
            (local_30 = fabs(this->m_vecMoveSpeed.y), dVar8 <= (double)local_30)) goto LAB_00716032;
        this->m_vehicleFlagBytes[3] = this->m_vehicleFlagBytes[3] | 0x40;
        if (this->m_driver != 0) {
            this->m_driver->m_physicalFlags |= 0x8000000;
            cVar9 = this->m_driver->IsPlayer();
            if (cVar9 == '\0') {
                {
                    CDamageCalc calc((CEntity*)(intptr_t)param_1, gTimeStep, 0x35, 3, false);             // the constructor at 4b4bf0
                    CEventDamage evd((CEntity*)(intptr_t)param_1, gTimeMs, 0x35, 3, 0, false, true); // the constructor at 4b5070
                    if (!evd.AffectsPed(this->m_driver)) {
                        evd.response.field_a = 1;
                    } else {
                        calc.ComputeDamageResponse(this->m_driver, &evd.response, true);
                    }
                    this->m_driver->GetIntelligence()->GetEventGroup()->Add(&evd, false);
                }
            } else {
                ((CPlayerPed*)this->m_driver)->HandlePlayerBreath(1, 1.0f);
            }
        }
    }
    fVar3 = local_74.y;
    fVar2 = local_74.x;
    local_68 = gBuoyancy.m_fEntityWaterImmersion; // the boat's immersion, set by ProcessBuoyancyBoat above
    local_28.z = local_74.z;
    fVar16 = local_64.x;
    fVar17 = local_64.y;
    fVar18 = local_64.z;
    if (((this->m_modelIndex == 0x1cc) &&
         (this->m_matrix->at.z < -0.5f)) &&
        (local_30 = fabs(this->m_vecMoveSpeed.x), (double)local_30 < 0.20000000298023224 &&
                                                      (local_30 = fabs(this->m_vecMoveSpeed.y), (double)local_30 < 0.20000000298023224))) {
        local_1c.z = (float)0.029999999329447746;
        local_1c.x = local_64.x * local_1c.z;
        local_1c.y = local_64.y * local_1c.z;
        local_1c.z = local_1c.z * local_64.z;
        fVar16 = local_1c.x;
        fVar17 = local_1c.y;
        fVar18 = local_1c.z;
    }
    ((CPhysical*)((intptr_t)this))->ApplyMoveForce(MakeVector(fVar16, fVar17, fVar18));
    fVar16 = (float)0.4000000059604645;
    if ((char)param_4 != '\0') {
        local_1c.x = local_64.x * fVar16;
        local_1c.y = local_64.y * fVar16;
        local_1c.z = fVar16 * local_64.z;
        ((CPhysical*)((intptr_t)this))->ApplyTurnForce(local_1c, MakeVector(fVar2, fVar3, local_28.z));
        fVar16 = (float)0.4000000059604645;
    }
    if ((this->m_modelIndex == 0x1cc) &&
        (this->m_f2ndSteerAngle != 0.0 ||
          ((this->m_matrix->up.z < -0.5f &&
             (-0.5f < this->m_matrix->at.z)) &&
            (this->m_vecMoveSpeed.z < -0.15f &&
              (gTimeStep * this->m_mass * (float)0.009999999776482582 * (float)0.00800000037997961 <
                    local_64.z &&
                (local_30 = gTimeStep * (float)0.00800000037997961 * this->m_mass * fVar16,
                 local_64.z < local_30)))))) {
        matx = this->m_matrix;
        local_30 = matx->up.z * (float)-0.00016999999934341758 * local_64.z *
                   this->m_turnMass * gTimeStep;
        local_1c.x = local_30 * matx->up.x;
        local_1c.y = matx->up.y * local_30;
        local_1c.z = local_30 * matx->up.z;
        ((CPhysical*)((intptr_t)this))->ApplyTurnForce(local_1c, matx->at);
        matx = this->m_matrix;
        local_29 = 0;
        local_30 = (this->m_vecMoveSpeed.z * matx->up.z +
                    matx->up.x * this->m_vecMoveSpeed.x +
                    this->m_vecMoveSpeed.y * matx->up.y) *
                   (float)-0.5 *
                   this->m_mass;
        local_1c.x = local_30 * matx->up.x;
        local_1c.y = matx->up.y * local_30;
        local_1c.z = local_30 * matx->up.z;
        ((CPhysical*)((intptr_t)this))->ApplyMoveForce(local_1c);
        fVar2 = (float)gTimeMs;
        if (this->m_f2ndSteerAngle == 0.0) {
            if (gTimeMs < 0) {
                fVar2 = fVar2 + 4294967300.0f;
            }
            this->m_f2ndSteerAngle = fVar2 + (float)300.0;
        } else {
            if (gTimeMs < 0) {
                fVar2 = fVar2 + 4294967300.0f;
            }
            if (this->m_f2ndSteerAngle < fVar2) {
                this->m_f2ndSteerAngle = 0.0f;
            }
        }
    }
    if (((param_5 == '\0') && (local_29 != 0)) &&
        (matx = this->m_matrix, 0.0 < matx->at.z)) {
        local_30 = this->m_vecMoveSpeed.y * this->m_vecMoveSpeed.y +
                   this->m_vecMoveSpeed.x * this->m_vecMoveSpeed.x +
                   this->m_vecMoveSpeed.z * this->m_vecMoveSpeed.z;
        fVar2 = gTimeStep * boat->m_fAqPlaneForce * local_64.z * local_30 * (float)0.5;
        if (this->m_modelIndex == 0x1cc) {
            local_34 = (this->m_gasPedal + (float)1.0) * fVar2;
        } else {
            local_34 = 0.0;
            if ((float)0.05000000074505806 < this->m_gasPedal) {
                local_34 = this->m_gasPedal * fVar2;
            }
        }
        fVar2 = boat->m_fAqPlaneLimit * (float)0.00800000037997961 * this->m_mass *
                gTimeStep;
        if (fVar2 < local_34) {
            local_34 = fVar2;
        }
        fVar2 = matx->at.x * local_34;
        fVar3 = matx->at.y * local_34;
        local_1c.z = local_34 * matx->at.z;
        local_1c.x = fVar2;
        local_1c.y = fVar3;
        ((CPhysical*)((intptr_t)this))->ApplyMoveForce(MakeVector(fVar2, fVar3, local_1c.z));
        matx = this->m_matrix;
        local_30 = boat->m_fAqPlaneOffset;
        local_50.x = local_30 * matx->up.x;
        local_50.y = matx->up.y * local_30;
        local_50.z = local_30 * matx->up.z;
        local_40 = local_74.x - local_50.x;
        ((CPhysical*)((intptr_t)this))->ApplyTurnForce(MakeVector(fVar2, fVar3, local_1c.z), MakeVector(local_40, local_74.y - local_50.y, local_74.z - local_50.z));
    }
    local_78 = 0;
    if ((((this->m_typeStatus & 0xf8) == 0) && (this->m_driver != 0)) &&
        (cVar9 = this->m_driver->IsPlayer(), cVar9 != '\0')) {
        local_78 = this->m_driver->GetPad();
    }
    matx = this->m_matrix;
    local_34 = 1.0;
    if (-0.6f < matx->at.z) {
        local_30 = fabs(this->m_gasPedal);
        if (local_30 <= (float)0.05000000074505806) {
            local_30 = this->m_vecMoveSpeed.x * this->m_vecMoveSpeed.x +
                       this->m_vecMoveSpeed.y * this->m_vecMoveSpeed.y;
            fVar15 = sqrt((double)local_30);
            local_34 = (float)fVar15;
            local_30 = local_34;
            if (local_34 <= 0.01f) goto LAB_00716d69;
        }
        if (((local_58 != 0) && (local_29 != 0)) && ((float)0.05 < local_34)) {
            CVector* pos6f3640p = matx ? &matx->pos : m_placement.GetPos();
            CVector pos6f3640 = *pos6f3640p; // the original copies it before 0x545010 too
            (intptr_t)((CEntity*)((intptr_t)this))->GetColModel();
            local_58->AddWakePoint(pos6f3640.x, pos6f3640.y, pos6f3640.z); // on [ebp-0x54] (= local_58, the object itself when +0x594 == 5)
        }
        local_44 = 1.0;
        if ((this->m_typeStatus & 0xf8) == 0) {
            matx = this->m_matrix;
            local_44 = (this->m_vecMoveSpeed.z * matx->up.z +
                        matx->up.x * this->m_vecMoveSpeed.x +
                        this->m_vecMoveSpeed.y * matx->up.y) *
                       this->m_pHandling->m_fTractionBias;
            sVar10 = local_78->GetHandBrake();
            if (sVar10 != 0) {
                local_44 = local_44 * (float)0.5;
            }
            local_44 = 1.0 - local_44;
            if (0.0 <= local_44) {
                if (1.0 < local_44) {
                    local_44 = 1.0;
                }
            } else {
                local_44 = 0.0;
            }
        }
        pColModel = ((CEntity*)((intptr_t)this))->GetColModel();
        local_50.x = 0.0;
        local_50.y = boat->m_fThrustY * pColModel->m_vecMin.y;
        local_50.z = boat->m_fThrustZ * pColModel->m_vecMin.z;
        pvVar13 = Multiply3x3_MV(&local_28, this->m_matrix, &local_50);
        local_50.x = pvVar13->x;
        local_50.y = pvVar13->y;
        local_50.z = pvVar13->z;
        if (this->m_matrix == 0) {
            pvVar13 = param_1->m_placement.GetPos();
        } else {
            pvVar13 = &this->m_matrix->pos;
        }
        local_1c.x = local_50.x + pvVar13->x;
        local_1c.y = pvVar13->y + local_50.y;
        local_1c.z = pvVar13->z + local_50.z;
        fVar15 = (double)sin((-this->m_steerAngle * local_44));
        local_30 = (float)fVar15;
        fVar15 = cos((double)(-this->m_steerAngle * local_44));
        steerCos = (float)fVar15;
        GetWaterLevel(local_1c.x, local_1c.y, local_1c.z, (&local_34), 1, (CVector*)0);
        if (local_34 <= local_1c.z - (float)0.5) {
            if (local_58 != 0) {
                local_58->m_nBoatFlags = local_58->m_nBoatFlags & 0xfd;
            }
        } else {
            fVar2 = (local_34 - local_1c.z) + (float)0.5;
            local_34 = 1.0;
            if (fVar2 <= 1.0) {
                local_34 = fVar2 * fVar2;
            }
            if (local_58 != 0) {
                local_58->m_nBoatFlags = local_58->m_nBoatFlags | 2;
            }
            local_54 = fabs(this->m_gasPedal);
            if ((local_54 <= 0.01f) || (this->m_modelIndex == 0x1cc)) {
                bVar7 = true;
            } else {
                bVar7 = local_54 < 0.5f;
                local_7c = this->m_steerAngle;
                if (this->m_steerAngle < 0.0) {
                    local_7c = -local_7c;
                }
                local_54 = -local_30;
                local_28.y = steerCos;
                local_28.z = local_7c * (float)-1.0;
                local_28.x = local_54;
                pvVar13 = Multiply3x3_MV(&local_88, this->m_matrix, &local_28);
                fVar2 = this->m_gasPedal;
                fVar16 = (float)40.0;
                fVar3 = this->m_pHandling->m_transmissionData.m_EngineAcceleration;
                local_1c.z = this->m_mass;
                local_40 = local_1c.z * fVar3 * fVar2 * local_34 * pvVar13->x * fVar16;
                local_1c.y = local_1c.z * fVar3 * fVar2 * pvVar13->y * local_34 * fVar16;
                local_1c.z = local_1c.z * fVar3 * fVar16 * fVar2 * local_34 * pvVar13->z;
                if ((float)0.20000000298023224 < local_1c.z) {
                    local_1c.z = (float)0.20000000298023224 +
                               ((float)1.2000000476837158 - local_1c.z) * ((float)1.2000000476837158 - local_1c.z);
                }
                local_1c.x = local_40;
                if (param_5 == '\0') {
                    local_28.x = gTimeStep * local_40;
                    local_28.y = local_1c.y * gTimeStep;
                    local_28.z = gTimeStep * local_1c.z;
                    ((CPhysical*)((intptr_t)this))->ApplyMoveForce(local_28);
                    fVar2 = boat->m_fThrustAppZ;
                    matx = this->m_matrix;
                    local_40 = local_50.x - fVar2 * matx->at.x;
                    fVar3 = local_50.y - matx->at.y * fVar2;
                    fVar2 = local_50.z - fVar2 * matx->at.z;
                    local_28.x = gTimeStep * local_1c.x;
                    local_28.y = local_1c.y * gTimeStep;
                    local_28.z = gTimeStep * local_1c.z;
                    ((CPhysical*)((intptr_t)this))->ApplyTurnForce(local_28, MakeVector(local_40, fVar3, fVar2));
                    matx = this->m_matrix;
                    fVar15 = (double)DotProduct(matx->right, local_1c);
                    local_28.z = -(float)(fVar15 * (double)this->m_pHandling->m_fTractionMultiplier);
                    local_28.x = local_28.z * matx->right.x;
                    local_28.y = matx->right.y * local_28.z;
                    local_28.z = local_28.z * matx->right.z;
                    local_1c.x = gTimeStep * local_28.x;
                    local_1c.y = local_28.y * gTimeStep;
                    local_1c.z = gTimeStep * local_28.z;
                    ((CPhysical*)((intptr_t)this))->ApplyTurnForce(local_1c, matx->at);
                } else {
                    if (this->m_gasPedal < 0.0) {
                        local_1c.x = local_40 * (float)5.0;
                        local_1c.y = (float)5.0 * local_1c.y;
                    }
                    if (local_1c.z < 0.0) {
                        local_1c.z = 0.0;
                    }
                    local_28.x = gTimeStep * local_1c.x;
                    local_28.y = local_1c.y * gTimeStep;
                    local_28.z = gTimeStep * local_1c.z;
                    ((CPhysical*)((intptr_t)this))->ApplyMoveForce(local_28);
                }
                if ((0.0 < this->m_gasPedal) && ((this->m_typeStatus & 0xf8) == 0)) {
                    pColModel = ((CEntity*)((intptr_t)this))->GetColModel();
                    local_28.y = pColModel->m_vecMin.y;
                    local_28.x = 0.0;
                    local_28.z = 0.0;
                    Multiply3x3_MV(&local_88, this->m_matrix, &local_28);
                }
            }
            if ((param_5 == '\0') && bVar7) {
                matx = this->m_matrix;
                fVar15 = (double)DotProduct(this->m_vecMoveSpeed, matx->up);
                local_28.y = (float)(fVar15 * (double)this->m_pHandling->m_fTractionLoss);
                fVar2 = this->m_turnMass * (float)0.009999999776482582;
                if (fVar2 < local_28.y) {
                    local_28.y = fVar2;
                }
                if (0.01f < fabs(this->m_gasPedal)) {
                    fVar2 = (float)0.550000011920929 - fabs(this->m_gasPedal);
                    if ((this->m_typeStatus & 0xf8) == 0) {
                        local_28.y = fVar2 * (float)2.5999999046325684 * local_28.y;
                    } else {
                        local_28.y = fVar2 * (float)5.0 * local_28.y;
                    }
                }
                if ((0.0 <= this->m_gasPedal) || (local_28.y <= 0.0)) {
                    if ((0.0 < this->m_gasPedal) && (local_28.y < 0.0)) {
                        local_28.y = local_28.y * (float)-1.0;
                    }
                } else {
                    local_28.y = local_28.y * (float)-1.0;
                }
                local_54 = -local_30;
                local_28.x = local_54 * local_28.y;
                local_3c = (double)local_28.x;
                local_28.y = local_28.y * (float)0.0;
                local_28.z = local_28.y;
                pvVar13 = Multiply3x3_MV(&local_88, matx, &local_28);
                local_1c.x = local_34 * pvVar13->x;
                local_1c.y = pvVar13->y * local_34;
                local_1c.z = local_34 * pvVar13->z;
                local_28.x = gTimeStep * local_1c.x;
                local_28.y = local_1c.y * gTimeStep;
                local_28.z = gTimeStep * local_1c.z;
                ((CPhysical*)((intptr_t)this))->ApplyMoveForce(local_28);
                local_28.x = gTimeStep * local_1c.x;
                local_28.y = local_1c.y * gTimeStep;
                local_28.z = gTimeStep * local_1c.z;
                ((CPhysical*)((intptr_t)this))->ApplyTurnForce(local_28, local_50);
                fVar2 = gTimeStep;
                if (gTimeStep < (float)0.009999999776482582) {
                    fVar2 = 0.01f;
                }
                matx = this->m_matrix;
                local_34 = (float)((((double)local_3c * 0.75) / (double)local_44) *
                                   (double)fVar2);
                local_28.x = local_34 * matx->right.x;
                local_28.y = matx->right.y * local_34;
                local_28.z = local_34 * matx->right.z;
                ((CPhysical*)((intptr_t)this))->ApplyTurnForce(local_28, matx->at);
            }
        }
    }
LAB_00716d69:
    if (this->m_pHandling->m_fSuspensionBiasBetweenFrontAndRear != 0.0) {
        local_28.x = 0.0;
        local_28.y = 0.0;
        local_28.z = 1.0;
        local_1c = CrossProduct(this->m_matrix->up, local_28);
        fVar2 = local_1c.y * this->m_vecMoveSpeed.y;
        fVar16 = local_1c.x * this->m_vecMoveSpeed.x;
        fVar3 = local_1c.z * this->m_vecMoveSpeed.z;
        fVar18 = (float)0.30000001192092896;
        fVar17 = local_1c.x * fVar18;
        local_1c.x = local_1c.x + -local_1c.y * fVar18;
        local_1c.y = local_1c.y + fVar17;
        local_1c.z = local_1c.z + fVar18 * 0.0;
        local_28.z = -(this->m_pHandling->m_fSuspensionBiasBetweenFrontAndRear * (float)0.1f *
                     this->m_mass * local_68 * (fVar16 + fVar2 + fVar3) * gTimeStep);
        local_28.x = local_28.z * local_1c.x;
        local_28.y = local_28.z * local_1c.y;
        local_28.z = local_28.z * local_1c.z;
        ((CPhysical*)((intptr_t)this))->ApplyMoveForce(local_28);
    }
    if (((this->m_typeStatus & 0xf8) == 0) && (sVar10 = local_78->GetHandBrake(), sVar10 != 0)) {
        matx = this->m_matrix;
        fVar2 = this->m_vecMoveSpeed.z * matx->up.z +
                matx->up.x * this->m_vecMoveSpeed.x +
                this->m_vecMoveSpeed.y * matx->up.y;
        if (0.0 < fVar2) {
            local_28.z = -this->m_pHandling->m_fSuspensionLowerLimit * fVar2 * (float)0.1f *
                       this->m_mass * local_68 * gTimeStep;
            local_28.x = local_28.z * matx->up.x;
            local_28.y = matx->up.y * local_28.z;
            local_28.z = local_28.z * matx->up.z;
            ((CPhysical*)((intptr_t)this))->ApplyMoveForce(local_28);
        }
    }
    if (((local_29 != 0) && (param_5 == '\0')) && ((char)param_4 == '\0')) {
        DraftFunc_70ad60_70c8b0(this, 0, (tBoatHandlingData*)((intptr_t)param_2), local_68);
    }
    if (((this->m_modelIndex != 0x1cc) || (this->m_f2ndSteerAngle == 0.0)) &&
        ((char)param_4 == '\0')) {
        fVar15 = pow((double)param_2->m_vecTurnRes.x, (double)gTimeStep);
        local_1c.x = (float)fVar15;
        fVar15 = pow((double)param_2->m_vecTurnRes.y, (double)gTimeStep);
        local_1c.y = (float)fVar15;
        fVar15 = pow((double)param_2->m_vecTurnRes.z, (double)gTimeStep);
        local_1c.z = (float)fVar15;
        pvVar13 = &param_1->m_vecTurnSpeed;
        pvVar14 = (&(local_88 = Multiply3x3_VM(*pvVar13, *this->m_matrix)));
        pvVar13->x = pvVar14->x;
        this->m_vecTurnSpeed.y = pvVar14->y;
        this->m_vecTurnSpeed.z = pvVar14->z;
        local_1c.x = (1.0 / (pvVar13->x * (float)1000.0 * pvVar13->x + 1.0)) * local_1c.x;
        fVar3 = local_1c.x * pvVar13->x;
        fVar2 = pvVar13->x;
        this->m_vecTurnSpeed.y = local_1c.y * this->m_vecTurnSpeed.y;
        this->m_vecTurnSpeed.z = local_1c.z * this->m_vecTurnSpeed.z;
        pvVar14 = Multiply3x3_MV(&local_88, this->m_matrix, pvVar13);
        local_1c.z = this->m_turnMass * (fVar3 - fVar2);
        pvVar13->x = pvVar14->x;
        this->m_vecTurnSpeed.y = pvVar14->y;
        this->m_vecTurnSpeed.z = pvVar14->z;
        matx = this->m_matrix;
        local_1c.x = local_1c.z * matx->at.x;
        local_1c.y = matx->at.y * local_1c.z;
        local_1c.z = local_1c.z * matx->at.z;
        pvVar13 = Multiply3x3_MV(&local_e0, matx, &param_1->m_vecCentreOfMass);
        local_28.x = matx->up.x + pvVar13->x;
        local_28.y = matx->up.y + pvVar13->y;
        local_28.z = matx->up.z + pvVar13->z;
        ((CPhysical*)((intptr_t)this))->ApplyTurnForce(local_1c, local_28);
    }
    sVar10 = (short)((local_68 - *param_3) * 10000.0);
    if (((param_5 == '\0') && (local_29 != 0)) && (0.0 < this->m_matrix->at.z)) {
        local_3c = (double)(int)sVar10;
        fVar2 = (float)(int)sVar10 * boat->m_fWaveAudioMult;
        if ((float)200.0 < fVar2) {
            GetVehicleAudio().AddAudioEvent(99, fVar2);
        }
        if (200 < sVar10) {
            fVar15 = (double)param_1->m_vecMoveSpeed.MagnitudeSqr();
            tHandlingData* hd = this->m_pHandling;
            local_1c.z = (float)(0.0010000000474974513 * (double)local_3c * fVar15);
            if (hd->m_fBrakeDeceleration < local_1c.z + this->m_vecMoveSpeed.z) {
                local_1c.z = hd->m_fBrakeDeceleration - this->m_vecMoveSpeed.z;
            }
            if (local_1c.z < 0.0) {
                local_1c.z = 0.0;
            }
            matx = this->m_matrix;
            local_28.z = (float)((double)local_3c * (-0.009999999776482582) *
                               (double)hd->m_fBrakeBias);
            local_28.x = local_28.z * matx->up.x;
            local_28.y = matx->up.y * local_28.z;
            local_28.z = local_28.z * matx->up.z;
            fVar15 = (double)DotProduct(this->m_vecMoveSpeed, matx->up);
            local_50.z = (float)fVar15;
            local_50.x = local_50.z * local_28.x;
            local_50.y = local_28.y * local_50.z;
            local_50.z = local_50.z * local_28.z;
            fVar2 = this->m_mass;
            fVar16 = fVar2 * (local_50.x + 0.0);
            fVar3 = (local_50.y + 0.0) * fVar2;
            local_1c.z = fVar2 * (local_1c.z + local_50.z);
            local_1c.x = fVar16;
            local_1c.y = fVar3;
            ((CPhysical*)((intptr_t)this))->ApplyMoveForce(MakeVector(fVar16, fVar3, local_1c.z));
            ((CPhysical*)((intptr_t)this))->ApplyTurnForce(MakeVector(fVar16, fVar3, local_1c.z), local_74);
        }
    }
    if (local_58 == 0) {
        if (this->m_nVehicleType == 0) {
            fVar15 = (double)sqrt(local_64.x * local_64.x + local_64.y * local_64.y + local_64.z * local_64.z); // the length of the buoyancy vector
            ((CAutomobile*)this)->m_fDoomHorizontalRotation = (float)fVar15; // m_nVehicleType == 0
        }
        *param_3 = local_68;
    } else {
        local_58->field_630.x = local_64.x;
        local_58->field_630.y = local_64.y;
        local_58->field_630.z = local_64.z;
        *param_3 = local_68;
    }
LAB_007172e2:
    if (local_58 != 0) {
        local_58->m_nBoatFlags =
            local_58->m_nBoatFlags ^ (local_58->m_nBoatFlags ^ local_29) & 1;
    }
}

// 0x717310
void CVehicle::DoBoatSplashes(float param_2) {
    CVehicle* param_1 = this;
    float fVar1;
    char cVar2;
    CVector* pfVar3;
    CColModel* colModel;
    CColModel* pfVar5;
    CMatrix* matx; // this->m_matrix (the matrix sites of this function)
    unsigned char bVar6;
    double fVar7;
    unsigned char local_8c[12];
    float local_80;
    float local_7c;
    float local_74;
    double local_70;
    CVector local_68;
    CVector local_5c;
    CVector local_50;
    float local_44;
    float local_40;
    float local_3c;
    CVector local_38;
    CVector local_2c;
    float local_20;
    float local_1c;
    float local_18;
    float local_14;
    int rounded; // the int a fistp stores (asm: fistp dword [ebp-0x10], then the low byte)
    CVector local_10;

    local_18 = this->m_vecMoveSpeed.z * this->m_vecMoveSpeed.z +
               this->m_vecMoveSpeed.x * this->m_vecMoveSpeed.x +
               this->m_vecMoveSpeed.y * this->m_vecMoveSpeed.y;
    if (((((0.0025000002f < local_18) && (0.0 < this->m_matrix->at.z)) &&
          (cVar2 = gCamera.GetLookingForwardFirstPerson(), cVar2 == '\0')) &&
         (cVar2 = ((CEntity*)((intptr_t)this))->IsVisibleOnScreen(), cVar2 != '\0')) &&
        (cVar2 = this->m_autoPilot.m_nCarMission, cVar2 != '\x01' || (((unsigned char)CTimer::m_FrameCounter & 2) == 0))) {
        CVector* pCam = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
        if (this->m_matrix == 0) {
            pfVar3 = param_1->m_placement.GetPos();
        } else {
            pfVar3 = &this->m_matrix->pos;
        }
        local_50.x = pfVar3->x - pCam->x;
        local_50.y = pfVar3->y - pCam->y;
        local_50.z = 0;
        fVar7 = (double)local_50.Magnitude();
        local_1c = (float)fVar7;
        if (local_1c < 80.0f) {
            fVar7 = sqrt((double)local_18);
            param_2 = (float)fVar7 * (float)0.07500000298023224 * param_2;
            if (this->m_modelIndex == 0x1cc) {
                param_2 = param_2 * (float)3.0;
                fVar1 = 0.5f;
            } else {
                fVar1 = 1.0;
            }
            if ((fVar1 < param_2) || (fVar1 = param_2, 0.15f < param_2)) {
                param_2 = fVar1;
                local_18 = param_2 * (float)0.75;
                if ((cVar2 == '\x01') && (local_18 = local_18 + local_18, 1.0 <= local_18)) {
                    local_18 = 1.0;
                }
                rounded = (int)RoundDraft((float)128.0 * local_18 + (float)0.0); // fistp dword in the original
                bVar6 = (unsigned char)rounded;
                if (0x3f < (unsigned char)rounded) {
                    bVar6 = 0x40;
                }
                local_70 = (double)(local_18 * (float)10.0);
                local_20 = local_18 * (float)10.0 + (float)0.75;
                fVar7 = (double)RandomFloat(0.8f, 1.2f);
                local_18 = (float)(fVar7 * (double)(local_18 + local_18 + (float)0.30000001192092896));
                if ((float)50.0 < local_1c) {
                    rounded = (int)RoundDraft((float)bVar6 *
                                                 (((float)80.0 - local_1c) / (float)30.0));
                    bVar6 = (unsigned char)rounded;
                }
                CFxPrtMult mult(1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 1.0f); // the constructor at 4b2990, the local at ebp-0x88 (28 bytes); the draft's local_80 / local_7c / local_74 were its fields +0xc / +0x10 / +0x18
                mult.m_mult[3] = (float)bVar6 / (float)255.0;
                if (1.0 <= (float)bVar6 / (float)255.0) {
                    mult.m_mult[3] = 1.0f;
                }
                mult.m_mult[4] = local_20 * (float)0.1f;
                if (1.0 <= local_20 * (float)0.1f) {
                    mult.m_mult[4] = 1.0f;
                }
                if (local_18 * (float)0.20000000298023224 < 1.0) {
                    mult.m_life = local_18 * (float)0.20000000298023224;
                }
                pfVar5 = ((CEntity*)((intptr_t)this))->GetColModel();
                local_10.x = pfVar5->m_vecMin.x;
                local_10.y = pfVar5->m_vecMin.y;
                local_10.z = pfVar5->m_vecMin.z;
                colModel = ((CEntity*)((intptr_t)this))->GetColModel();
                local_50.x = colModel->m_vecMax.x;
                param_2 = 0.7f;
                local_50.y = colModel->m_vecMax.y;
                local_50.z = colModel->m_vecMax.z;
                local_1c = 0.0;
                if (this->m_modelIndex == 0x1cc) {
                    param_2 = g_94bbd8;
                    local_1c = g_94bbd4;
                }
                local_5c.x = local_10.x * param_2;
                local_5c.y = local_50.y * (float)0.5;
                local_5c.z = local_10.z * local_1c;
                local_1c = local_5c.z;
                local_18 = local_5c.y;
                CVector* pvMM = MultiplyMatrixWithVector(&local_10, this->m_matrix, &local_5c);
                local_5c.x = pvMM->x;
                local_5c.y = pvMM->y;
                local_5c.z = pvMM->z;
                matx = this->m_matrix;
                local_44 = -matx->up.x;
                local_40 = -matx->up.y;
                local_3c = -matx->up.z;
                fVar7 = (double)RandomFloat(0.8f, 1.2f);
                local_20 = (float)fVar7;
                matx = this->m_matrix;
                local_38.x = local_20 * local_44;
                local_38.y = local_40 * local_20;
                local_38.z = local_20 * local_3c;
                local_10.x = local_38.x;
                local_10.y = local_38.y;
                local_10.z = local_38.z;
                fVar7 = (double)RandomFloat(0.3f, 0.7f);
                local_20 = (float)fVar7;
                local_10.x = local_20 * matx->right.x;
                local_10.y = matx->right.y * local_20;
                local_10.z = local_20 * matx->right.z;
                local_38.x = local_38.x - local_10.x;
                local_38.y = local_38.y - local_10.y;
                local_38.z = local_38.z - local_10.z;
                fVar7 = (double)RandomFloat(0.8f, 1.2f);
                local_20 = (float)fVar7;
                local_10.x = local_20 * matx->at.x;
                local_10.y = matx->at.y * local_20;
                local_10.z = local_20 * matx->at.z;
                local_14 = (float)local_70;
                local_38.x = local_14 * (local_10.x + local_38.x);
                local_38.y = local_14 * (local_10.y + local_38.y);
                local_38.z = local_14 * (local_10.z + local_38.z);
                gFx.prt_boatsplash->AddParticle(&local_5c, &local_38, 0.0f, &mult, -1.0f, 1.2f, 0.6f, false); // gFx +4 = 0xb125e4
                local_68.x = local_50.x * param_2;
                local_68.y = local_18;
                local_68.z = local_1c;
                CVector* pvMM2 = MultiplyMatrixWithVector(&local_50, this->m_matrix, &local_68);
                local_68.x = pvMM2->x;
                local_68.y = pvMM2->y;
                local_68.z = pvMM2->z;
                matx = this->m_matrix;
                local_10.x = -matx->up.x;
                local_10.y = -matx->up.y;
                local_10.z = -matx->up.z;
                fVar7 = (double)RandomFloat(0.8f, 1.2f);
                local_3c = (float)fVar7;
                matx = this->m_matrix;
                local_44 = local_3c * local_10.x;
                local_40 = local_10.y * local_3c;
                local_3c = local_3c * local_10.z;
                local_2c.x = local_44;
                local_2c.y = local_40;
                local_2c.z = local_3c;
                fVar7 = (double)RandomFloat(0.3f, 0.7f);
                local_10.z = (float)fVar7;
                local_10.x = local_10.z * matx->right.x;
                local_10.y = matx->right.y * local_10.z;
                local_10.z = local_10.z * matx->right.z;
                local_2c.x = local_10.x + local_2c.x;
                local_2c.y = local_2c.y + local_10.y;
                local_2c.z = local_2c.z + local_10.z;
                fVar7 = (double)RandomFloat(0.8f, 1.2f);
                local_10.z = (float)fVar7;
                local_10.x = local_10.z * matx->at.x;
                local_10.y = matx->at.y * local_10.z;
                local_10.z = local_10.z * matx->at.z;
                local_2c.x = local_14 * (local_10.x + local_2c.x);
                local_2c.y = local_14 * (local_10.y + local_2c.y);
                local_2c.z = local_14 * (local_10.z + local_2c.z);
                gFx.prt_boatsplash->AddParticle(&local_68, &local_2c, 0.0f, &mult, -1.0f, 1.2f, 0.6f, false); // gFx +4 = 0xb125e4
            }
        }
    }
    return;
}

// 0x7179b0
// name: Android CVehicle::DoSunGlare (car appearance only, sun + camera vector glare triangles); this = ecx
void __fastcall DoSunGlare(CVehicle* param_1) {
    CColTriangle* pTri;
    short* psVar2;
    short* psVar3;
    float fVar4;
    float fVar5;
    float fVar6;
    float fVar7;
    float fVar8;
    CVehicle* iVar9;
    CVector* pfVar10;
    int iVar11;
    unsigned int uVar12;
    CVector* pfVar13;
    CMatrix* pMtx;
    CMatrix* pSunMtx;
    CColData* pCol;
    float dist; // the distance to the camera
    unsigned char colR;
    unsigned char colG;
    unsigned char colB;
    unsigned int uVar14;
    int iVar15;
    int iVar16;
    unsigned int uVar17;
    unsigned short in_FPUControlWord;
    double fVar18;
    unsigned long long uVar19;
    CVector local_130; // the callee's out vector (was unsigned char[48], only 12 bytes used)
    float local_100;
    float local_fc;
    float local_f8;
    unsigned int local_f4;
    CVector local_e4;
    float local_d8;
    float local_d4;
    float local_d0;
    float local_cc;
    float local_c8;
    float local_c4;
    float local_c0;
    float local_bc;
    float local_b8;
    CVehicle* local_b4;
    float local_b0;
    float local_ac;
    float local_a8;
    float local_a4;
    float local_a0;
    float local_9c;
    float local_98;
    float local_94;
    float local_90;
    float local_88;
    float local_84;
    float local_80;
    float local_7c;
    float local_78;
    float local_74;
    float local_70;
    float local_6c;
    float local_68;
    float local_64;
    float local_60;
    float local_5c;
    float local_58;
    float local_54;
    float local_50;
    CVector local_4c;
    CVector2D local_40;
    int local_38;
    CVector local_34;
    float local_28;
    float local_24;
    float local_20;
    float local_1c;
    CVector2D local_18;
    float local_10;
    int nExtra; // the draft kept this count in local_10 (as the float 1.4013e-45 == int 1)
    unsigned long long local_c;

    if (((param_1->m_physicalFlags & 0x20000000) != 0) ||
        (param_1->m_matrix->at.z < 0.0)) {
        return;
    }
    local_b4 = param_1;
    // the matrix the call below leaves in place (the original keeps it in edx, read before the call)
    pMtx = param_1->m_matrix;
    uVar19 = param_1->GetVehicleAppearance();
    if ((int)uVar19 != 1) {
        return;
    }
    if (0.0 < (double)gSunGlare) { // the original compares the 0.0 its first test left on the x87 stack
        iVar16 = 0;
        local_38 = 0;
        pfVar13 = &pMtx->pos;
        if (pMtx == 0) {
            pfVar13 = param_1->m_placement.GetPos();
        }
        if (gCamera.m_matrix == 0) {
            pfVar10 = gCamera.m_placement.GetPos();
        } else {
            pfVar10 = &gCamera.m_matrix->pos;
        }
        local_28 = pfVar10->x - pfVar13->x;
        local_24 = pfVar10->y - pfVar13->y;
        local_20 = pfVar10->z - pfVar13->z;
        local_c = (double)CONCAT44(local_20 * local_20 + local_28 * local_28 + local_24 * local_24,
                                   (unsigned int)local_c);
        local_1c = local_28;
        local_18.x = local_24;
        local_18.y = local_20;
        fVar18 = sqrt((double)(local_28 * local_28 + local_24 * local_24 + local_20 * local_20));
        iVar11 = gTimeCycleIndex * 0xc;
        local_10 = (float)2.0 / (float)fVar18;
        local_28 = local_10 * local_1c;
        local_24 = local_10 * local_24;
        local_20 = local_10 * local_20;
        pSunMtx = param_1->m_matrix;
        local_34.x = (gSunDirs[gTimeCycleIndex][1] + local_24) * pSunMtx->right.y +
                   (gSunDirs[gTimeCycleIndex][0] + local_28) * pSunMtx->right.x +
                   (gSunDirs[gTimeCycleIndex][2] + local_20) * pSunMtx->right.z;
        local_34.y = (gSunDirs[gTimeCycleIndex][2] + local_20) * pSunMtx->up.z +
                   pSunMtx->up.y * (gSunDirs[gTimeCycleIndex][1] + local_24) +
                   pSunMtx->up.x * (gSunDirs[gTimeCycleIndex][0] + local_28);
        local_34.z = 0.0;
        dist = (float)fVar18;
        local_34.Normalise();
        local_40.x = param_1->m_matrix->up.x;
        local_40.y = param_1->m_matrix->up.y;
        local_18.x = local_28;
        local_18.y = local_24;
        local_40.Normalise();
        local_18.Normalise();
        fVar4 = local_18.x * local_40.x + local_18.y * local_40.y;
        if (fVar4 < 0.0) {
            fVar4 = -fVar4;
        }
        if (fVar4 <= (float)0.9950000047683716) {
            if (fVar4 <= (float)0.9900000095367432) {
                return;
            }
            local_10 = (fVar4 - (float)0.9900000095367432) * (float)200.0;
        } else {
            local_10 = 1.0;
        }
        if (dist <= (float)30.0) {
            if (dist <= (float)13.0) {
                return;
            }
            local_10 = ((dist - (float)13.0) / (float)17.0) * local_10;
        }
        local_10 = local_10 * (float)0.800000011920929;
        fVar4 = gSunGlare * local_10;
        // the original narrows the double product straight to a byte (inline fistp, truncating)
        colR = (unsigned char)(signed char)(((double)(gCurColours.m_nSunCoreRed + 510) * fVar4) / 3.0);
        colG = (unsigned char)(signed char)(((double)(gCurColours.m_nSunCoreGreen + 510) * fVar4) / 3.0);
        colB = (unsigned char)(signed char)(((double)(gCurColours.m_nSunCoreBlue + 510) * fVar4) / 3.0);
        pCol = ((CEntity*)param_1)->GetColModel()->m_pColData;
        ColDataGetTrianglePlanes_4149b0(pCol);
        if ((short)pCol->m_nNumTriangles + -2 < 0) {
            return;
        }
        fVar4 = (float)0.0078125;
        fVar5 = (float)0.25;
        do {
            iVar9 = local_b4;
            local_f4 = (unsigned int)pCol->m_pTriangles[iVar16].m_vertices[0];
            pTri = pCol->m_pTriangles + iVar16;
            psVar2 = (short*)pCol->m_pVertices + local_f4 * 3;
            local_cc = (float)(int)*psVar2 * fVar4;
            local_c8 = (float)(int)psVar2[1] * fVar4;
            local_c4 = (float)(int)psVar2[2] * fVar4;
            if (0.0 < local_c4) {
                uVar14 = (unsigned int)pTri->m_vertices[1];
                psVar2 = (short*)pCol->m_pVertices + uVar14 * 3;
                local_a4 = (float)(int)*psVar2 * fVar4;
                uVar17 = (unsigned int)pTri->m_vertices[2];
                local_a0 = (float)(int)psVar2[1] * fVar4;
                psVar3 = (short*)pCol->m_pVertices + uVar17 * 3;
                local_9c = (float)(int)psVar2[2] * fVar4;
                nExtra = 0;
                local_64 = (float)(int)*psVar3 * fVar4;
                uVar12 = (unsigned int)(pTri + 1)->m_vertices[0];
                local_60 = (float)(int)psVar3[1] * fVar4;
                local_5c = (float)(int)psVar3[2] * fVar4;
                if (((uVar12 != local_f4) && (uVar12 != uVar14)) && (uVar12 != uVar17)) {
                    psVar2 = (short*)pCol->m_pVertices + uVar12 * 3;
                    local_100 = (float)(int)*psVar2 * fVar4;
                    nExtra = 1;
                    local_fc =(float)(int)psVar2[1] * fVar4;
                    local_f8 = (float)(int)psVar2[2] * fVar4;
                    local_7c = local_100;
                    local_78 = local_fc;
                    local_74 = local_f8;
                }
                uVar12 = (unsigned int)(pTri + 1)->m_vertices[1];
                iVar15 = nExtra;
                if (((uVar12 != local_f4) && (uVar12 != uVar14)) && (uVar12 != uVar17)) {
                    psVar2 = (short*)pCol->m_pVertices + uVar12 * 3;
                    local_100 = (float)(int)*psVar2 * fVar4;
                    local_fc = (float)(int)psVar2[1] * fVar4;
                    local_f8 = (float)(int)psVar2[2] * fVar4;
                    iVar15 = nExtra + 1;
                    local_d8 = local_100;
                    local_d4 = local_fc;
                    local_d0 = local_f8;
                }
                uVar12 = (unsigned int)(pTri + 1)->m_vertices[2];
                if (((uVar12 != local_f4) && (uVar12 != uVar14)) && (uVar12 != uVar17)) {
                    psVar2 = (short*)pCol->m_pVertices + uVar12 * 3;
                    iVar15 = iVar15 + 1;
                    local_100 = (float)(int)*psVar2 * fVar4;
                    local_fc = (float)(int)psVar2[1] * fVar4;
                    local_f8 = (float)(int)psVar2[2] * fVar4;
                    local_58 = local_100;
                    local_54 = local_fc;
                    local_50 = local_f8;
                }
                iVar16 = local_38;
                if (iVar15 == 1) {
                    local_c0 = local_cc + local_a4;
                    local_bc = local_c8 + local_a0;
                    local_b8 = local_9c + local_c4;
                    local_70 = local_c0 + local_64;
                    local_6c = local_bc + local_60;
                    local_68 = local_b8 + local_5c;
                    local_88 = local_100 + local_70;
                    local_84 = local_fc + local_6c;
                    local_80 = local_f8 + local_68;
                    local_b0 = local_88 * fVar5;
                    local_ac = local_84 * fVar5;
                    local_a8 = local_80 * fVar5;
                    fVar6 = local_b0 - local_cc;
                    fVar8 = fVar6;
                    if (fVar6 < 0.0) {
                        fVar8 = -fVar6;
                    }
                    local_c = (double)fVar8;
                    local_90 = local_ac - local_c8;
                    fVar7 = local_90;
                    if (local_90 < 0.0) {
                        fVar7 = -local_90;
                    }
                    if (fVar8 < fVar7) {
                        local_90 = fVar6;
                    }
                    if (local_90 < 0.0) {
                        local_90 = -local_90;
                    }
                    local_90 = local_90 * (float)1.399999976158142;
                    local_c = (double)CONCAT44(local_90, (unsigned int)local_c);
                    if (0.6f < local_90) {
                        local_98 = local_90 * local_34.x;
                        local_94 = local_90 * local_34.y;
                        local_90 = local_34.z * local_90;
                        local_e4.x = local_b0 + local_98;
                        local_e4.y = local_ac + local_94;
                        local_e4.z = local_90 + local_a8;
                        pfVar13 = MultiplyMatrixWithVector(&local_130, (CMatrix*)((uintptr_t)local_b4->m_matrix), &local_e4);
                        iVar16 = local_38;
                        local_4c.x = pfVar13->x + local_28;
                        local_4c.y = pfVar13->y + local_24;
                        local_4c.z = pfVar13->z + local_20;
                        local_c = (double)CONCAT44(gSunGlare * (float)0.8999999761581421, (unsigned int)local_c);
                        RegisterCorona(local_38 + 27 + (intptr_t)iVar9, (void*)0, colR, colG, colB, 0xff, &local_4c, gSunGlare * (float)0.8999999761581421, 90.0f, 0, 0, 0, 0, 0, 0, 0, 1.5f, 0, 15.0f, 0, 0);
                        fVar5 = (float)0.25;
                        fVar4 = (float)0.0078125;
                    }
                }
            }
            iVar16 = iVar16 + 2;
            local_38 = iVar16;
        } while (iVar16 <= (short)pCol->m_nNumTriangles + -2);
        return;
    }
    return;
}

// 0x719ba0
void CVehicle::Func_719ba0(int param_2) {
    CBaseModelInfo* rec = gModelInfos[param_2];
    char cVar1 = (char)this->Func_70d3a0(param_2, (rec->m_nFlags >> 10) & 0x1f);
    if (cVar1 == 0) {
        int sVar2 = gUpgradeLinks.FindOtherUpgrade(param_2);
        unsigned short uVar3 = rec->m_nFlags;
        unsigned int uVar6 = (uVar3 >> 10) & 0x1f;
        if (uVar3 & 0x100) {
            this->RemoveReplacementUpgrade(uVar6);
            if (uVar6 == 2) {
                this->m_fWheelScale = 1.0f;
                this->RemoveReplacementUpgrade(5);
                this->RemoveReplacementUpgrade(4);
                this->RemoveReplacementUpgrade(7);
            }
        } else {
            RpClumpForAllAtomics((RpClump *)this->m_rwObject, RemoveUpgradeAtSlot_70d, (void*)(intptr_t)uVar6);
        }
        if (sVar2 != -1) {
            rec = gModelInfos[sVar2];
            uVar3 = rec->m_nFlags;
            uVar6 = (uVar3 >> 10) & 0x1f;
            if (uVar3 & 0x100) {
                this->RemoveReplacementUpgrade(uVar6);
            } else {
                RpClumpForAllAtomics((RpClump *)this->m_rwObject, RemoveUpgradeAtSlot_70d, (void*)(intptr_t)uVar6);
            }
        }
        short* psVar4 = m_anUpgrades;
        int iVar5 = 0xf;
        do {
            if (*psVar4 == param_2) {
                *psVar4 = -1;
            }
            psVar4 = psVar4 + 1;
            iVar5 = iVar5 + -1;
        } while (iVar5 != 0);
    }
}

// 0x719ed0
void CVehicle::UpdateTrailerLink(char param_2, char param_3) {
    CVehicle* param_1 = this;
    CAutomobile* iVar1;
    CMatrix* iVar2;
    CMatrix* iVar3;
    float fVar4;
    unsigned char bVar5;
    char cVar6;
    float* pfVar7;
    double fVar8;
    CVector local_78;
    CVector local_6c;
    CVector local_60;
    CVector local_54;
    CVector local_48;
    CVector local_3c;
    CVector local_30;
    CVector local_24;
    CVector local_18;
    float local_c;
    float local_8;

    local_30.x = 0.0;
    local_30.y = 0.0;
    local_30.z = 0.0;
    local_18.x = 0.0;
    local_18.y = 0.0;
    local_18.z = 0.0;
    if ((param_1->m_pTowingVehicle != 0) &&
        (((bVar5 = param_1->m_typeStatus >> 3, bVar5 == 10 || (bVar5 == 0xb)) &&
           (cVar6 = param_1->GetTowHitchPos(&local_18, true, param_1->m_pTowingVehicle), cVar6 != '\0')) &&
          (cVar6 = param_1->m_pTowingVehicle->GetTowBarPos(&local_30, true, param_1), cVar6 != '\0'))) {
        local_3c.x = local_30.x - local_18.x;
        local_3c.y = local_30.y - local_18.y;
        local_3c.z = local_30.z - local_18.z;
        local_8 = local_3c.z * local_3c.z + local_3c.x * local_3c.x + local_3c.y * local_3c.y;
        fVar8 = sqrt((double)local_8);
        local_c = (float)fVar8;
        local_8 = 0.7f;
        if (0.7f < gTimeStep) {
            local_8 = gTimeStep;
        }
        if (local_c <= local_8) {
            iVar1 = (CAutomobile*)param_1->m_pTowingVehicle;
            iVar2 = iVar1->m_matrix;
            iVar3 = this->m_matrix;
            local_c = iVar2->up.z * iVar3->up.z +
                      iVar2->up.x * iVar3->up.x +
                      iVar2->up.y * iVar3->up.y;
            if ((-0.3f <= local_c) &&
                (fVar8 = (double)DotProduct(iVar2->at, iVar3->at), (double)0.0f <= fVar8)) {
                if (((iVar1->m_modelIndex == 0x20d) || (iVar1->m_modelIndex == 0x213)) &&
                    ((TOWTRUCK_HOIST_DOWN_LIMIT - 100) < (int)(unsigned int)iVar1->m_wMiscComponentAngle)) {
                    return;
                }
                pfVar7 = &iVar3->pos.x;
                if (iVar3 == 0) {
                    pfVar7 = &this->m_placement.x;
                }
                local_18.x = local_18.x - *pfVar7;
                local_18.y = local_18.y - pfVar7[1];
                local_18.z = local_18.z - pfVar7[2];
                if (iVar1->m_matrix == 0) {
                    pfVar7 = &iVar1->m_placement.x;
                } else {
                    pfVar7 = &iVar1->m_matrix->pos.x;
                }
                local_30.x = local_30.x - *pfVar7;
                local_30.y = local_30.y - pfVar7[1];
                local_30.z = local_30.z - pfVar7[2];
                ((CPhysical*)((intptr_t)this))->GetSpeedAtPoint(&local_60, MakeVector(local_18.x, local_18.y, local_18.z));
                ((CPhysical*)this->m_pTowingVehicle)->GetSpeedAtPoint(&local_54, MakeVector(local_30.x, local_30.y, local_30.z));
                local_24.x = local_54.x - local_60.x;
                local_24.y = local_54.y - local_60.y;
                local_24.z = local_54.z - local_60.z;
                if ((param_2 == '\0') && (param_3 != '\0')) {
                    fVar4 = gTimeStep;
                    if (gTimeStep < (float)1.0) {
                        fVar4 = 1.0;
                    }
                    local_6c.z = (float)0.30000001192092896;
                    local_6c.x = local_3c.x * local_6c.z;
                    local_6c.y = local_3c.y * local_6c.z;
                    local_6c.z = local_6c.z * local_3c.z;
                    CVector* pvD = (&(local_3c = (local_6c / fVar4)));
                    local_24.x = pvD->x;
                    local_24.y = pvD->y;
                    local_24.z = pvD->z;
                }
                if ((param_1->m_nVehicleSubType == 0xb) && (cVar6 = ((CTrailer*)param_1)->Func_70a950(), cVar6 != '\0')) {
                    iVar3 = this->m_matrix;
                    fVar8 = (double)DotProduct(local_24, iVar3->at);
                    local_3c.z = (float)fVar8;
                    local_3c.x = local_3c.z * iVar3->at.x;
                    local_3c.y = iVar3->at.y * local_3c.z;
                    local_3c.z = local_3c.z * iVar3->at.z;
                    local_24.x = local_24.x - local_3c.x;
                    local_24.y = local_24.y - local_3c.y;
                    local_24.z = local_24.z - local_3c.z;
                }
                Multiply3x3_MV(&local_78, (CMatrix*)param_1->m_matrix, &param_1->m_vecCentreOfMass);
                local_48.x = local_24.x;
                local_48.y = local_24.y;
                local_48.z = local_24.z;
                local_48.Normalise();
                local_6c.x = local_18.x - local_78.x;
                local_6c.y = local_18.y - local_78.y;
                local_6c.z = local_18.z - local_78.z;

                fVar8 = (double)(local_3c = CrossProduct(local_6c, local_48)).MagnitudeSqr();
                local_3c.z = (float)((double)1 /
                                   (fVar8 / (double)param_1->m_turnMass +
                                    (double)1 / (double)param_1->m_mass));
                local_3c.x = local_3c.z * local_24.x;
                local_3c.y = local_24.y * local_3c.z;
                local_3c.z = local_3c.z * local_24.z;
                ((CPhysical*)((intptr_t)this))->ApplyForce(MakeVector(local_3c.x, local_3c.y, local_3c.z), MakeVector(local_18.x, local_18.y, local_18.z), true);
                return;
            }
        }
    }
    param_1->BreakTowLink();
    return;
}

// 0x71a2c0
void CVehicle::UpdateTractorLink(char param_2, char param_3) {
    CVehicle* param_1 = this;
    CTrailer* iVar1;
    float fVar2;
    char cVar3;
    float* pfVar4;
    CVector* pvec;
    double fVar5;
    CVector local_70;
    CVector local_64;
    CVector local_58;
    CVector local_4c;
    CVector local_40;
    CVector local_34;
    CVector local_28;
    CVector local_1c;
    CVector local_10;

    if (param_1->m_pVehicleBeingTowed != 0) {
        local_1c.x = 0.0;
        local_1c.y = 0.0;
        local_1c.z = 0.0;
        local_28.x = 0.0;
        local_28.y = 0.0;
        local_28.z = 0.0;
        cVar3 = param_1->m_pVehicleBeingTowed->GetTowHitchPos(&local_28, true, param_1);
        if ((cVar3 != '\0') &&
            (cVar3 = param_1->GetTowBarPos(&local_1c, true, param_1->m_pVehicleBeingTowed), cVar3 != '\0')) {
            local_34.x = local_28.x - local_1c.x;
            local_34.y = local_28.y - local_1c.y;
            local_34.z = local_28.z - local_1c.z;
            if (((param_1->m_modelIndex != 0x20d) && (param_1->m_modelIndex != 0x213)) || ((int)(unsigned int)((CAutomobile*)this)->m_wMiscComponentAngle <=(TOWTRUCK_HOIST_DOWN_LIMIT - 100))) {
                iVar1 = (CTrailer*)this->m_pVehicleBeingTowed; // +0x4c8
                if (iVar1->m_matrix == 0) {
                    pfVar4 = &iVar1->m_placement.x;
                } else {
                    pfVar4 = &iVar1->m_matrix->pos.x;
                }
                local_28.x = local_28.x - *pfVar4;
                local_28.y = local_28.y - pfVar4[1];
                local_28.z = local_28.z - pfVar4[2];
                if (param_1->m_matrix == 0) {
                    pfVar4 = &this->m_placement.x;
                } else {
                    pfVar4 = &param_1->m_matrix->pos.x;
                }
                local_1c.x = local_1c.x - *pfVar4;
                local_1c.y = local_1c.y - pfVar4[1];
                local_1c.z = local_1c.z - pfVar4[2];
                ((CPhysical*)param_1->m_pVehicleBeingTowed)->GetSpeedAtPoint(&local_4c, MakeVector(local_28.x, local_28.y, local_28.z)); // ecx still holds the linked entity (+0x4c8)
                ((CPhysical*)((intptr_t)this))->GetSpeedAtPoint(&local_58, MakeVector(local_1c.x, local_1c.y, local_1c.z));
                local_10.x = local_4c.x - local_58.x;
                local_10.y = local_4c.y - local_58.y;
                local_10.z = local_4c.z - local_58.z;
                if (param_2 == '\0') {
                    fVar2 = (1.0 - param_1->m_mass /
                                       (param_1->m_pVehicleBeingTowed->m_mass + param_1->m_mass)) *
                            (float)0.5;
                    local_10.x = fVar2 * local_10.x;
                    local_10.y = local_10.y * fVar2;
                    local_10.z = fVar2 * local_10.z;
                    if (param_3 != '\0') {
                        fVar2 = gTimeStep;
                        if (gTimeStep < 1.0) {
                            fVar2 = 1.0;
                        }
                        local_64.z = (float)0.1f;
                        local_64.x = local_34.x * local_64.z;
                        local_64.y = local_34.y * local_64.z;
                        local_64.z = local_64.z * local_34.z;
                        pvec = (&(local_34 = (local_64 / fVar2)));
                        local_10.x = pvec->x;
                        local_10.y = pvec->y;
                        local_10.z = pvec->z;
                    }
                }
                iVar1 = (CTrailer*)param_1->m_pVehicleBeingTowed;
                if ((iVar1->m_nVehicleSubType == 0xb) && (cVar3 = iVar1->Func_70a950(), cVar3 != '\0')) {
                    CMatrix* tm = iVar1->m_matrix;
                    fVar5 = (double)DotProduct(local_10, tm->at);
                    local_34.z = (float)fVar5;
                    local_34.x = local_34.z * tm->at.x;
                    local_34.y = tm->at.y * local_34.z;
                    local_34.z = local_34.z * tm->at.z;
                    local_10.x = local_10.x - local_34.x;
                    local_10.y = local_10.y - local_34.y;
                    local_10.z = local_10.z - local_34.z;
                }
                Multiply3x3_MV(&local_70, param_1->m_matrix, &param_1->m_vecCentreOfMass);
                local_40.z = local_10.z;
                local_40.x = local_10.x;
                local_40.y = local_10.y;
                local_40.Normalise();
                local_64.x = local_1c.x - local_70.x;
                local_64.y = local_1c.y - local_70.y;
                local_64.z = local_1c.z - local_70.z;
                pvec = (&(local_34 = CrossProduct(local_64, local_40)));
                local_34.z = 1.0 / ((pvec->z * pvec->z + pvec->x * pvec->x + pvec->y * pvec->y) /
                                      param_1->m_turnMass +
                                  1.0 / param_1->m_mass);
                local_34.x = local_34.z * local_10.x;
                local_34.y = local_10.y * local_34.z;
                local_34.z = local_34.z * local_10.z;
                ((CPhysical*)((intptr_t)this))->ApplyForce(MakeVector(local_34.x, local_34.y, local_34.z), MakeVector(local_1c.x, local_1c.y, local_1c.z), true);
                this->m_IplIndex = 0;
                return;
            }
        }
    }
    return;
}

// 0x71a660
CEntity* CVehicle::ScanAndMarkTargetForHeatSeekingMissile(CEntity* param_2) {
    CVehicle* param_1 = this;
    unsigned char bVar1;
    unsigned char bVar2;
    unsigned char bVar3;
    CEntity* iVar4;
    unsigned int uVar5;
    CVector* pFrom;
    CVector* pTo;
    int iVar7;
    CVector* puVar8;
    CVehicle* local_8;

    CMatrix* mtx = this->m_matrix;
    CVector* pv = mtx ? &mtx->pos : param_1->m_placement.GetPos();
    iVar4 = PickTargetForHeatSeekingMissile(*pv, mtx->up, 1.2f,
                        param_1, 1, param_2);
    local_8 = 0;
    if (this->m_nVehicleSubType == 4) {
        uVar5 = (unsigned int)((*(&((CPlane*)param_1)->m_LastHSMissileStruct) & 0x7fffffff) == 0);
        local_8 = param_1;
    } else {
        uVar5 = 0;
    }
    if ((iVar4 == 0) || (gTimeMs - uVar5 < 0x3e9)) {
        if (local_8 != 0) {
            bVar3 = (unsigned char)((*(&((CPlane*)local_8)->m_LastHSMissileStruct)) >> 0x1f);
            goto LAB_0071a7a2;
        }
    } else {
        bVar1 = (unsigned char)iVar4->m_flags;
        bVar2 = (unsigned char)this->m_flags;
        this->m_flags = this->m_flags & 0xfffffffe;
        iVar4->m_flags = iVar4->m_flags & 0xfffffffe;
        pTo = &iVar4->m_matrix->pos;
        if (iVar4->m_matrix == 0) {
            pTo = iVar4->m_placement.GetPos();
        }
        if (this->m_matrix == 0) {
            pFrom = param_1->m_placement.GetPos();
        } else {
            pFrom = &this->m_matrix->pos;
        }
        iVar7 = IsLineOfSightClear(pFrom, pTo, 1, 1, 0, 1, 0, 1, 0);
        bVar3 = (unsigned char)iVar7;
        this->m_flags =
            this->m_flags ^ ((unsigned int)(bVar2 & 1) ^ this->m_flags) & 1;
        iVar4->m_flags = iVar4->m_flags ^ (bVar1 & 1 ^ iVar4->m_flags) & 1;
        if (local_8 != 0) {
            *(&((CPlane*)local_8)->m_LastHSMissileStruct) = (unsigned int)(1 < gTimeMs) | iVar7 << 0x1f;
        }
    LAB_0071a7a2:
        if (bVar3 == 0) {
            iVar4 = 0;
            goto LAB_0071a7a8;
        }
    }
    if ((iVar4 != 0) && ((this->m_typeStatus & 0xf8) == 0)) {
        puVar8 = &iVar4->m_matrix->pos;
        if (iVar4->m_matrix == 0) {
            puVar8 = iVar4->m_placement.GetPos();
        }
        MarkTarget(0, *puVar8, 0xff, 0xff, 0xff, 100, 1.3f, 1);
        return iVar4;
    }
LAB_0071a7a8:
    ClearCrossHairImmediately(0);
    return iVar4;
}

// 0x71a820
void CVehicle::Func_71a820(CEntity* param_2, int param_3, char param_4) {
    int iVar6 = param_3 == 1 ? this->m_nProjectileWeaponFiringTime : this->m_nAdditionalProjectileWeaponFiringTime;
    if (param_4 == 0 || gTimeMs > (this->GetPlaneOrdnanceRateOfFire(param_3) + iVar6)) {
        CMatrix* m = this->m_matrix;
        CVector* pv = m ? &m->pos : (CVector*)&this->m_placement;
        CVector base;
        float v[3];
        float A[3];
        CVector U;
        base.x = pv->x;
        base.y = pv->y;
        base.z = pv->z;
        this->Func_70e8c0(v, param_3);
        unsigned char b = this->field_4a9;
        unsigned char bv2 = (b >> 2) & 3;
        if (bv2 != 0)
            v[0] = -v[0];
        this->field_4a9 = ((((bv2 == 0) * 4) ^ b) & 0xc) ^ b;
        float s;
        if (0.0 <= (double)(m->up.y * this->m_vecMoveSpeed.y + this->m_vecMoveSpeed.x * m->up.x + m->up.z * this->m_vecMoveSpeed.z)) {
            s = m->up.y * this->m_vecMoveSpeed.y + this->m_vecMoveSpeed.x * m->up.x + m->up.z * this->m_vecMoveSpeed.z;
        } else {
            s = 0.0f;
        }
        A[0] = s * m->up.x;
        A[1] = m->up.y * s;
        A[2] = s * m->up.z;
        U.x = A[0] * gTimeStep;
        U.y = A[1] * gTimeStep;
        U.z = A[2] * gTimeStep;
        // the original reuses U's slots for the int copy of the matrix row (passed as dir)
        v[0] = U.x + v[0];
        U.x = m->up.x;
        v[1] = v[1] + U.y;
        U.y = m->up.y;
        v[2] = v[2] + U.z;
        U.z = m->up.z;
        base.x = base.x + v[0];
        base.y = base.y + v[1];
        base.z = base.z + v[2];
        AddProjectile(this, 0x14, base, gTimeStep, &U, param_2);
        if (this->m_driver != 0 && this->m_driver->IsPlayer()) {
            int type = this->m_driver->m_pedType;
            if (type == 0 || type == 1) {
                CPad::GetPad(type)->StartShake(0xf0, 0xa0, 0);
            }
        }
        if (param_3 == 1) {
            this->m_nProjectileWeaponFiringTime = gTimeMs;
            return;
        }
        this->m_nAdditionalProjectileWeaponFiringTime = gTimeMs;
    }
}

void SetStatValue(unsigned short stat, float v); // 0x570900
// 0x71cd90
void CVehicle::Func_71cd90(char param_2) {
    CVehicle* param_1 = this;
    CPed* puVar1;
    CPed* iVar2;
    CPed* uVar3;
    unsigned int uVar4;
    int iVar5;
    int iVar6;

    iVar2 = gPlayerInfos[0].m_ped; // the first dword of the array at 0xc100d0 (player 0's ped)
    if (param_2 != '\0') {
        param_2 = 0;
        SetStatValue(0x15, 1000.0f);
        iVar2->m_playerData->m_pPedClothesDesc->Func_5bb660("afro", 1);
        Func_5bc1d0(gPlayerInfos[0].m_ped, 0);
    } else {
        param_2 = 0x5f;
    }
    iVar5 = param_2;
    for (iVar6 = -1; iVar6 < (int)(unsigned int)this->m_nMaxPassengers; iVar6++) {
        if (((iVar6 != -1) || (this->m_driver == 0)) || (this->m_driver != iVar2)) {
            if (gStreamingInfo[iVar5].loadState == '\x01') {
                uVar3 = AddPed(5, iVar5, ((CPlaceable*)param_1)->GetPosition(), false);
                if (iVar6 == -1) {
                    if (this->m_driver != 0) {
                        delete this->m_driver;
                    }
                    Func_676970(uVar3, param_1, 0, 1);
                } else {
                    puVar1 = param_1->m_passengers[iVar6];
                    if (puVar1 != 0) {
                        delete puVar1;
                    }
                    uVar4 = ComputeTargetDoorToEnterAsPassenger(param_1, iVar6);
                    Func_676970(uVar3, param_1, uVar4, 0);
                }
            } else {
                RequestModel(iVar5, 8);
            }
        }
        iVar5 = param_2;
    }
    return;
}

// 0x71cfb0 target: ?IsValidPointer@?$ObjectPool@UCVehiclePoolSlot@@@@QAE_NPAUCVehiclePoolSlot@@@Z
template bool ObjectPool<CVehiclePoolSlot>::IsValidPointer(CVehiclePoolSlot*);

// the vehicle pool slot of a handle (loading a save)
// 0x71d280 target: ??2CVehicle@@SAPAXIH@Z
void* CVehicle::operator new(size_t param_1, int param_2) {
    return gVehiclePool->NewAt(param_2);
}

// name: Android CVehicle::DoBladeCollision(CVector, CMatrix&, short, float, float)
// 0x71d3a0
bool __fastcall DoBladeCollision(CHeli* self, int /*edx*/, CVector center, CMatrixLink* mat, int axis, float range, float damageScale) {
    CVector boxMin = CVector(-range, -range, -range);
    CVector boxMax = CVector(range, range, range);
    CVector local;
    int xMin, xMax, yMin, yMax, x, y;
    bool hit;
    float cell;

    switch ((short)axis) {
        case -1:
        case 1:
            boxMin.x = -g_94ba2c;
            boxMax.x = g_94ba2c;
            break;
        case -2:
        case 2:
            boxMin.y = -g_94ba2c;
            boxMax.y = g_94ba2c;
            break;
        case -3:
        case 3:
            boxMin.z = -g_94ba2c;
            boxMax.z = g_94ba2c;
    }
    boxMin.x = center.x + boxMin.x;
    boxMin.y = center.y + boxMin.y;
    boxMin.z = center.z + boxMin.z;
    boxMax.x = center.x + boxMax.x;
    boxMax.y = center.y + boxMax.y;
    boxMax.z = center.z + boxMax.z;
    gColModel_cb93f8.SetBox(&boxMin, &boxMax);
    gColModel_cb93f8.m_boundSphere.Set(range, center); // 0xcb9410
    gColModel_cb93f8.m_pColData = &gColData_cb9428; // 0xcb9424
    gColSphere_cb9324.Set(range, center, 0, 0, 0xff);
    gColData_cb9428.m_pSpheres = &gColSphere_cb9324; // 0xcb9430
    gColData_cb9428.m_nNumSpheres = 1;
    MultiplyMatrixWithVector(&local, mat, &center);
    hit = false;
    cell = (float)(((local.x - range) / 50.0) + 60.0);
    cell = (float)floor((double)cell);
    xMin = (int)cell;
    if (xMin < 0) {
        xMin = 0;
    }
    cell = (float)(((local.y - range) / 50.0) + 60.0);
    cell = (float)floor((double)cell);
    yMin = (int)cell;
    if (yMin < 0) {
        yMin = 0;
    }
    cell = (float)(((local.x + range) / 50.0) + 60.0);
    cell = (float)floor((double)cell);
    xMax = (int)cell;
    if (0x77 < xMax) {
        xMax = 0x78;
    }
    range = (float)(((local.y + range) / 50.0) + 60.0);
    range = (float)floor((double)range);
    yMax = (int)range;
    if (0x77 < yMax) {
        yMax = 0x78;
    }
    if (gScanCode < 0xffff) {
        gScanCode = gScanCode + 1;
    } else {
        ClearScanCodes();
        gScanCode = 1;
    }
    y = yMin;
    if (y <= yMax) {
        do {
            if (xMin <= xMax) {
                int rowOff = (y & 0xf) << 4;
                x = xMin;
                do {
                    unsigned int sectorX = (x < 1 ? 0 : x);
                    if (0x76 < (int)sectorX) {
                        sectorX = 0x77;
                    }
                    unsigned int sectorY = (y < 1 ? 0 : y);
                    if (0x76 < (int)sectorY) {
                        sectorY = 0x77;
                    }
                    int repeatSector = (x & 0xf) + rowOff;
                    if (self->BladeColSectorList(&gSectors[sectorX + sectorY * 0x78].buildings, &gColModel_cb93f8, mat, axis, damageScale)) {
                        hit = true;
                    }
                    if (self->BladeColSectorList(gRepeatSectors[repeatSector].lists[0].AsPtrList(), &gColModel_cb93f8, mat, axis, damageScale)) {
                        hit = true;
                    }
                    if (self->BladeColSectorList(gRepeatSectors[repeatSector].lists[1].AsPtrList(), &gColModel_cb93f8, mat, axis, 0.0f)) {
                        hit = true;
                    }
                    if (self->BladeColSectorList(gRepeatSectors[repeatSector].lists[2].AsPtrList(), &gColModel_cb93f8, mat, axis, damageScale)) {
                        hit = true;
                    }
                    x = x + 1;
                } while (x <= xMax);
                x = xMin;
            }
            y = y + 1;
        } while (y <= yMax);
    }
    gColData_cb9428.m_pSpheres = 0; // 0xcb9430
    gColModel_cb93f8.m_pColData = 0; // 0xcb9424
    gColData_cb9428.m_nNumSpheres = 0;
    return hit;
}

// 0x71d8c0
void CVehicle::Func_71d8c0() {
    CVehicle* param_1 = this; // the draft's `this`
    char cVar1;
    short sVar2;
    unsigned short uVar3;
    RwFrame* uVar4;
    short* psVar5;
    CBaseModelInfo* iVar6;
    unsigned int uVar7;
    unsigned int uVar8;
    FindUpgradeAtomicData fuad;
    int local_18;
    float local_14;
    int nLeft;
    int local_10;
    short* local_c;
    int local_8;

    local_c = &param_1->m_anUpgrades[0];
    local_10 = 0xf;
    do {
        if (*local_c != -1) {
            uVar7 = (unsigned int)*local_c;
            *local_c = -1;
            iVar6 = gModelInfos[uVar7];
            local_8 = -1;
            cVar1 = param_1->SetVehicleUpgradeFlags(uVar7, iVar6->m_nFlags >> 10 & 0x1f, &local_8);
            if (cVar1 == '\0') {
                sVar2 = gUpgradeLinks.FindOtherUpgrade(uVar7);
                local_18 = (int)sVar2;
                uVar3 = iVar6->m_nFlags;
                uVar8 = uVar3 >> 10 & 0x1f;
                if ((uVar3 & 0x100) == 0) {
                    local_8 = param_1->GetUpgrade(uVar8);
                    param_1->AddUpgrade(uVar7, uVar8);
                } else {
                    uVar4 = GetFrameById(((void*)param_1->m_rwObject), uVar8);
                    fuad.found = 0;
                    fuad.kind = uVar8;
                    RwFrameForAllObjects(uVar4, Func_70d640, &fuad);
                    if (fuad.found == 0) {
                        local_8 = -1;
                    } else {
                        local_8 = GetAtomicModel(fuad.found);
                    }
                    param_1->AddReplacementUpgrade(uVar7, uVar8);
                    if (uVar8 == 2) {
                        local_14 = ((CVehicleModelInfo*)gModelInfos[param_1->m_modelIndex])->m_fWheelSizeFront;
                        param_1->m_fWheelScale = local_14;
                        param_1->AddReplacementUpgrade(uVar7, 5);
                        param_1->AddReplacementUpgrade(uVar7, 4);
                        param_1->AddReplacementUpgrade(uVar7, 7);
                        if (param_1->m_nVehicleSubType == 0) {
                            if (uVar7 == gModelId_93ffe4) {
                                param_1->m_nHandlingFlags = param_1->m_nHandlingFlags | 0x100000;
                            } else if ((param_1->m_pHandling->m_nHandlingFlags & 0x100000) == 0) {
                                param_1->m_nHandlingFlags = param_1->m_nHandlingFlags & 0xffefffff;
                            }
                        }
                    }
                }
                if (local_18 != -1) {
                    uVar3 = gModelInfos[local_18]->m_nFlags >> 10 & 0x1f;
                    if ((gModelInfos[local_18]->m_nFlags & 0x100) == 0) {
                        param_1->AddUpgrade(local_18, uVar3);
                    } else {
                        param_1->AddReplacementUpgrade(local_18, uVar3);
                    }
                }
            }
            psVar5 = &param_1->m_anUpgrades[0];
            nLeft = 0xf;
            do {
                if (*psVar5 == local_8) {
                    *psVar5 = -1;
                LAB_0071da79:
                    *psVar5 = (short)uVar7;
                    uVar7 = 0xffffffff;
                } else if (*psVar5 == -1) goto LAB_0071da79;
                psVar5 = psVar5 + 1;
                nLeft = nLeft + -1;
            } while (nLeft != 0);
        }
        local_c = local_c + 1;
        local_10 = local_10 + -1;
        if (local_10 == 0) {
            return;
        }
    } while (true);
}

// 0x71df20
CVehicle* CVehicle::ScalarDeletingDestructor(unsigned char param_2) {
    CVehicle* param_1 = this;
    int iVar1;

    this->CVehicle::~CVehicle();
    if ((param_2 & 1) != 0) {
        ObjectPool<CVehiclePoolSlot>* pool = gVehiclePool;
        iVar1 = ((intptr_t)param_1 - (intptr_t)pool->objects) / (int)sizeof(CVehiclePoolSlot);
        pool->flags[iVar1].free = 1;
        if (iVar1 < pool->firstFree) {
            pool->firstFree = iVar1;
        }
        return param_1;
    }
    return param_1;
}

void WorldRemove(class CEntity* e); // 0x57c480
// takes the pool entry in ecx (edx unused): moves it from the used list to the free list, removes its
// world entity and clears the entry's slot count
// 0x71e5a0
void __fastcall DraftFunc_70ad60_71e5a0(CListLink* e, int unused) {
    g_waterCreatureMan.usedList.Remove(e);
    g_waterCreatureMan.freeList.AddToFront(e);
    // e is a WaterCreature_c (the manager's lists link them; the ctor 0x71e570 clears +0x8)
    WaterCreature_c* n = (WaterCreature_c*)e;
    WorldRemove((CEntity*)n->m_pObject);
    CObject* o = n->m_pObject;
    if (o)
        delete o;
    n->m_pObject = 0;
    unsigned short dec = 0xffff;
    gNumTempObjects += dec;
}

// 0x71e5f0 target: ??0WaterCreatureManager_c@@QAE@XZ
WaterCreatureManager_c::WaterCreatureManager_c() {}

// 0x71e660 target: ??1WaterCreatureManager_c@@QAE@XZ
WaterCreatureManager_c::~WaterCreatureManager_c() {}

// 0x71e710
void WaterCreatureManager_c::Exit() {
    CListLink* node = usedList.head;
    while (node != 0) {
        CListLink* next = node->next;
        g_waterCreatureMan.usedList.Remove(node);
        g_waterCreatureMan.freeList.AddToFront(node);
        WorldRemove((CEntity*)((WaterCreature_c*)node)->m_pObject);
        CObject* code = ((WaterCreature_c*)node)->m_pObject;
        if (code)
            delete code;
        ((WaterCreature_c*)node)->m_pObject = 0;
        gNumTempObjects += 0xffff;
        node = next;
    }
    freeList.RemoveAll();
}

// 0x71e790
int WaterCreatureManager_c::GetRandomWaterCreatureId() {
    int iVar2;

    // the 853e30 helper takes its double from st0 (no arguments pushed)
    int r = rand() & 0xffff;
    float f = (float)(r * 0.000030517578125);
    double d = f * 100.0;
    iVar2 = (int)d;
    if (iVar2 < 0x50) {
        r = rand() & 0xffff;
        f = (float)(r * 0.000030517578125);
        d = f * 3.0;
        return (int)d;
    }
    if (iVar2 < 0x5a) {
        r = rand() & 0xffff;
        f = (float)(r * 0.000030517578125);
        d = f * -2.0;
        return 3 - (int)d;
    }
    return (iVar2 >= 0x61) + 5;
}

// 0x71e840
int WaterCreatureManager_c::TryToFreeUpWaterCreatures(int numToFree) {
    int done = 0;
    CListLink* cur = this->usedList.head;
    CListLink* next;
    while (cur != 0) {
        next = cur->next;
        WaterCreature_c* n = (WaterCreature_c*)cur;
        if ((n->m_pObject->m_flags & 0x20000) != 0 &&
            n->m_pFollowedCreature != 0) {
            g_waterCreatureMan.usedList.Remove(cur);
            g_waterCreatureMan.freeList.AddToFront(cur);
            WorldRemove(n->m_pObject);
            if (n->m_pObject != 0)
                delete n->m_pObject;
            n->m_pObject = 0;
            gNumTempObjects += 0xffff;
            done++;
            if (done >= numToFree)
                break;
        }
        cur = next;
    }
    return done;
}

// 0x71e8c0
bool WaterCreature_c::Init(int param_2, CVector* p, CListLink* leader, float param_5, float param_6) {
    CVector* param_3 = p;
    CListLink* param_4 = leader;
    unsigned int* puVar1;
    float fVar2;
    float fVar3;
    CObject* uVar4;
    int iVar5;
    double fVar8;
    tWaterCreatureInfo info;
    float local_28;
    float local_24;
    float local_20;
    CVector local_1c;

    if (0x95 < gNumTempObjects) {
        return 0;
    }
    info = gWaterCreatureInfos[param_2];
    if (param_4 == 0) {
        fVar3 = (param_5 - param_6) + (float)2.0;
        fVar2 = param_5 - (float)50.0;
        if (fVar2 < fVar3) {
            fVar2 = fVar3;
        }
        if (param_5 - info.params[0] < fVar2) {
            return 0;
        }
        iVar5 = rand();
        param_3->z = fVar2 + ((float)iVar5 / (float)32767.0) * ((param_5 - info.params[0]) - fVar2);
    }
    gObjectPool->creating = true;
    uVar4 = new CObject(*info.modelId, false);
    this->m_pObject = uVar4;
    gObjectPool->creating = false;
    if (this->m_pObject == 0) {
        return 0;
    }
    this->m_pObject->m_areaCode = (unsigned char)gCurrArea;
    ((CEntity*)this->m_pObject)->SetIsStatic(1);
    this->m_pObject->m_flags = this->m_pObject->m_flags | 0x100000;
    this->m_pObject->m_physicalFlags = this->m_pObject->m_physicalFlags & 0xfffffffd;
    this->m_pObject->m_flags = this->m_pObject->m_flags & 0xfffffffe;
    this->m_pObject->m_objectType = 5;
    if ((param_2 == 3) || (param_2 == 4)) {
        this->m_pObject->m_flags = this->m_pObject->m_flags | 0x4000;
    }
    this->m_nCreatureType = (unsigned char)param_2;
    this->m_pFollowedCreature = (WaterCreature_c*)(intptr_t)param_4;
    this->m_bShouldBeDeleted = 0;
    if (param_4 == 0) {
        this->m_vecOffsetFromFollowed.z = 0;
        this->m_vecOffsetFromFollowed.y = 0;
        this->m_vecOffsetFromFollowed.x = 0;
        ((CPlaceable*)this->m_pObject)->SetPosnV(param_3);
        iVar5 = rand();
        this->m_fHeading =
            ((float)iVar5 / (float)32767.0) * (float)6.2831854820251465 - (float)3.1415927410125732;
    } else {
        iVar5 = rand();
        local_1c.x = ((float)iVar5 / (float)32767.0 + (float)iVar5 / (float)32767.0) -
                   (float)1.0;
        iVar5 = rand();
        local_1c.y = ((float)iVar5 / (float)32767.0 + (float)iVar5 / (float)32767.0) -
                   (float)1.0;
        iVar5 = rand();
        local_1c.z = (float)iVar5 / (float)32767.0 - (float)0.5;
        fVar8 = (double)RandomFloat(info.params[2], info.params[3]);
        fVar2 = (float)fVar8;
        local_1c.x = param_3->x + fVar2 * local_1c.x;
        local_1c.y = fVar2 * local_1c.y + param_3->y;
        local_1c.z = param_3->z + fVar2 * local_1c.z;
        local_28 = param_3->x - local_1c.x;
        local_24 = param_3->y - local_1c.y;
        local_20 = param_3->z;
        this->m_vecOffsetFromFollowed.x = local_28;
        local_20 = local_20 - local_1c.z;
        this->m_vecOffsetFromFollowed.y = local_24;
        this->m_vecOffsetFromFollowed.z = local_20;
        ((CPlaceable*)this->m_pObject)->SetPosnV(&local_1c);
        WaterCreature_c* pLeader = (WaterCreature_c*)param_4;
        if (pLeader->m_pObject->m_matrix == 0) {
            this->m_fHeading = pLeader->m_pObject->m_placement.heading;
            info.params[5] = pLeader->m_fDefaultSpeed;
        } else {
            fVar8 = atan2((double)-pLeader->m_pObject->m_matrix->up.x, (double)pLeader->m_pObject->m_matrix->up.y);
            this->m_fHeading = (float)fVar8;
            info.params[5] = pLeader->m_fDefaultSpeed;
        }
    }
    fVar8 = (double)RandomFloat(info.params[4], info.params[5]);
    this->m_fDefaultSpeed = (float)fVar8;
    this->m_ucTargetSwimSpeed = 0;
    this->m_bChangedDir = 1;
    if (this->m_pObject->m_matrix == 0) {
        this->m_pObject->m_placement.heading = this->m_fHeading;
    } else {
        this->m_pObject->m_matrix->SetRotateZOnly(this->m_fHeading);
    }
    if (this->m_pObject->m_rwObject != 0) {
        RwMatrix* rwm = &this->m_pObject->m_rwObject->parent->modelling;
        if (this->m_pObject->m_matrix == 0) {
            this->m_pObject->m_placement.UpdateRwMatrix(rwm);
        } else {
            this->m_pObject->m_matrix->UpdateRwMatrix(rwm);
        }
    }
    this->m_pObject->UpdateRwFrame();
    WorldAdd(this->m_pObject);
    gNumTempObjects = gNumTempObjects + 1;
    return 1;
}

// 0x71ec60
bool WaterCreatureManager_c::CanAddWaterCreatureAtPos(int type, CVector p) {
    unsigned int param_2 = type;
    CFxListItem* iVar1;
    int iVar2;
    float fVar3;
    float fVar4;
    WaterCreature_c* node;
    CVector* pv;
    tWaterCreatureInfo info;

    iVar1 = (CFxListItem*)this->usedList.head;
    info = gWaterCreatureInfos[param_2];
    do {
        do {
            node = (WaterCreature_c*)iVar1;
            if (node == 0) {
                return 1;
            }
            iVar1 = node->next;
        } while ((node->m_nCreatureType != param_2) || (node->m_pFollowedCreature != 0));
        if (node->m_pObject->m_matrix == 0) {
            pv = node->m_pObject->m_placement.GetPos();
        } else {
            pv = &node->m_pObject->m_matrix->pos;
        }
        fVar4 = (p.y - pv->y) * (p.y - pv->y) +
                (p.x - pv->x) * (p.x - pv->x) + 0.0;
        fVar3 = info.params[1] * info.params[1];
    } while (fVar4 >= fVar3);
    return 0; // inside the radius (the draft returned the x87 flags)
}

// 0x71ee20
void WaterCreature_c::Update(float param_2) {
    WaterCreature_c* param_1 = this;
    float fVar1;
    float fVar2;
    unsigned char uVar3;
    char cVar4;
    unsigned short uVar5;
    unsigned short uVar6;
    int iVar7;
    CVector* pos;
    CVector* pos2;
    CVector* fwd;
    WaterCreature_c* follow;
    CObject* fobj;
    CObject* obj;
    CPlayerPed* ped;
    RwObject* rwo;
    RwMatrix* rwm;
    unsigned short wStep;
    CColPoint colPoint;
    tWaterCreatureInfo info;
    CVector local_40;
    CVector local_34;
    CVector local_28;
    float local_10;
    float local_c;
    float local_8;
    CVector local_1c;
    bool turned; // a new heading was drawn this frame

    follow = this->m_pFollowedCreature;
    info = gWaterCreatureInfos[(unsigned int)this->m_nCreatureType];
    if (follow != 0) {
        fobj = follow->m_pObject;
        if (fobj->m_matrix != 0) {
            pos = &fobj->m_matrix->pos;
        } else {
            pos = fobj->m_placement.GetPos();
        }
        local_1c.x = this->m_vecOffsetFromFollowed.x + pos->x;
        local_1c.y = pos->y + this->m_vecOffsetFromFollowed.y;
        local_1c.z = pos->z + this->m_vecOffsetFromFollowed.z;
        obj = this->m_pObject;
        if (obj->m_matrix != 0) {
            pos = &obj->m_matrix->pos;
        } else {
            pos = obj->m_placement.GetPos();
        }
        local_10 = local_1c.y - pos->y;
        local_c = local_1c.z - pos->z;
        local_34.x = local_1c.x - pos->x;
        local_34.y = local_10;
        local_34.z = local_c;
        local_10 = local_34.NormaliseAndMag();
        if (0.0 < local_10) {
            local_c = GetRadianAngleBetweenPoints(local_34.x, local_34.y, 0, 0);
            local_c = LimitAngle(local_c);
            if (this->m_pObject->m_matrix == 0) {
                this->m_pObject->m_placement.heading = local_c;
            } else {
                this->m_pObject->m_matrix->SetRotateZOnly(local_c);
            }
        }
        uVar5 = rand();
        local_c = (float)uVar5 * (float)0.000030517578125;
        iVar7 = (int)((double)local_c * 100.0);
        if (iVar7 < 5) {
            local_8 = this->m_pFollowedCreature->m_fDefaultSpeed;
            iVar7 = rand();
            this->m_fDefaultSpeed =
                (local_8 - info.params[4]) * ((float)iVar7 / (float)32767.0) + info.params[4];
        }
        local_c = this->m_fDefaultSpeed;
        if ('\0' < this->m_pFollowedCreature->m_ucTargetSwimSpeed) {
            local_c = this->m_pFollowedCreature->m_fCurSpeed;
        }
        if (2.0f < local_10) {
            local_8 = local_10 - (float)2.0;
            local_c = local_8 * (float)1.100000023841858 * local_c;
        }
        obj = this->m_pObject;
        if (obj->m_matrix != 0) {
            pos = &obj->m_matrix->pos;
        } else {
            pos = obj->m_placement.GetPos();
        }
        local_8 = local_10 - (float)0.009999999776482582;
        local_1c.x = pos->x;
        local_1c.y = pos->y;
        local_1c.z = pos->z;
        fVar2 = 0.0;
        if (0.0 < local_8) {
            fVar2 = local_8;
        }
        param_2 = local_c * param_2;
        if ((fVar2 <= param_2) && (param_2 = 0.0, 0.0 < local_8)) {
            param_2 = local_8;
        }
        fwd = obj->GetForward(&local_40);
        local_28.x = param_2 * fwd->x;
        local_28.y = fwd->y * param_2;
        local_28.z = param_2 * fwd->z;
        local_1c.x = local_28.x + local_1c.x;
        local_1c.y = local_1c.y + local_28.y;
        local_1c.z = local_1c.z + local_28.z;
        if (obj->m_matrix == 0) {
            obj->m_placement.x = local_1c.x;
            obj->m_placement.y = local_1c.y;
            obj->m_placement.z = local_1c.z;
        } else {
            obj->m_matrix->pos.x = local_1c.x;
            obj->m_matrix->pos.y = local_1c.y;
            obj->m_matrix->pos.z = local_1c.z;
        }
        if (info.params[3] * (float)5.0 < local_10) {
            this->m_pFollowedCreature = 0;
        }
        goto LAB_0071f629;
    }
    turned = false;
    if ((this->m_bChangedDir == '\0') && (this->m_ucTargetSwimSpeed == '\0')) {
        iVar7 = rand();
        local_8 = ((float)iVar7 / (float)32767.0) * 1.0 + 0.0;
        if (local_8 < info.params[7]) {
            this->m_fHeading = RandomFloat(-3.1415927f, 3.1415927f);
            turned = true;
        }
    }
    obj = this->m_pObject;
    if (obj->m_matrix != 0) {
        pos = &obj->m_matrix->pos;
    } else {
        pos = obj->m_placement.GetPos();
    }
    local_1c.x = pos->x;
    local_1c.y = pos->y;
    local_1c.z = pos->z;
    uVar5 = rand();
    if ((0.0 < info.params[8]) &&
        ((((float)(int)((double)((float)uVar5 * (float)0.000030517578125) * 100.0) < 10.0f) || turned) ||
          (this->m_bChangedDir != '\0'))) {
        obj = this->m_pObject;
        fwd = obj->GetForward(&local_40);
        if (obj->m_matrix != 0) {
            pos2 = &obj->m_matrix->pos;
        } else {
            pos2 = obj->m_placement.GetPos();
        }
        local_8 = pos2->y + fwd->y * info.params[8];
        local_10 = pos2->z + info.params[8] * fwd->z;
        local_28.x = info.params[8] * fwd->x + pos2->x;
        local_28.y = local_8;
        local_28.z = local_10;
        CEntity* hitEntity; // the entity ProcessLineOfSight reports (never read here)
        cVar4 = ProcessLineOfSight(&local_1c, &local_28, &colPoint, &hitEntity, 1, 0, 0, 0, 0, 0, 0, 0);
        if (cVar4 == '\0') {
            this->m_bChangedDir = 0;
        } else {
            this->m_fHeading = LimitAngle(GetRadianAngleBetweenPoints(colPoint.normal.x, colPoint.normal.y, 0, 0));
            this->m_bChangedDir = 1;
        }
    }
    obj = this->m_pObject;
    if (obj->m_matrix == 0) {
        local_c = obj->m_placement.heading;
    } else {
        local_c = (float)atan2((double)-obj->m_matrix->up.x, (double)obj->m_matrix->up.y);
    }
    if (this->m_fHeading <= local_c + (float)3.1415927410125732) {
        if (this->m_fHeading < local_c - (float)3.1415927410125732) {
            fVar1 = this->m_fHeading + (float)6.2831854820251465;
            goto LAB_0071f2d4;
        }
    } else {
        fVar1 = this->m_fHeading - (float)6.2831854820251465;
    LAB_0071f2d4:
        this->m_fHeading = fVar1;
    }
    local_8 = this->m_fHeading - local_c;
    local_10 = local_8;
    if (local_8 < 0.0) {
        local_10 = -local_8;
    }
    if (info.params[6] < local_10) {
        if (local_8 < 0.0) {
            local_c = local_c - info.params[6];
        } else {
            local_c = info.params[6] + local_c;
        }
    }
    if (obj->m_matrix == 0) {
        obj->m_placement.heading = local_c;
    } else {
        obj->m_matrix->SetRotateZOnly(local_c);
    }
    if (this->m_bChangedDir == '\0') {
        ped = FindPlayerPed(0);
        if (ped->m_matrix != 0) {
            pos = &ped->m_matrix->pos;
        } else {
            pos = ped->m_placement.GetPos();
        }
        local_8 = local_1c.y - pos->y;
        local_10 = local_1c.z - pos->z;
        local_28.x = local_1c.x - pos->x;
        local_28.y = local_8;
        local_28.z = local_10;
        if (local_28.NormaliseAndMag() < 5.0f) {
            uVar5 = rand();
            local_8 = (float)uVar5 * (float)0.000030517578125;
            cVar4 = (char)((double)local_8 * -15.0);
            this->m_ucTargetSwimSpeed = '#' - cVar4;
            this->m_wSpeedChangeCurTime = 0;
            uVar5 = rand();
            int speedChangeTime = (int)RoundDraft((float)uVar5 * (float)0.000030517578125 * (float)2500.0);
            this->m_wSpeedChangeTotalTime = (unsigned short)speedChangeTime + 2000;
            local_10 = LimitAngle(GetRadianAngleBetweenPoints(local_28.x, local_28.y, 0, 0));
            cVar4 = (char)this->m_nCreatureType;
            this->m_fHeading = local_10;
            if (((cVar4 == '\0') || (cVar4 == '\x01')) || (cVar4 == '\x02')) {
                if (this->m_pObject->m_matrix == 0) {
                    this->m_pObject->m_placement.heading = local_10;
                } else {
                    this->m_pObject->m_matrix->SetRotateZOnly(local_10);
                }
            }
        }
    } else if (this->m_ucTargetSwimSpeed == '\0') {
        uVar5 = rand();
        local_8 = (float)uVar5 * (float)0.000030517578125;
        iVar7 = (int)((double)local_8 * 1000.0);
        if (iVar7 < 8) {
            uVar3 = RandomRange(5, 0xf);
            this->m_ucTargetSwimSpeed = uVar3;
            this->m_wSpeedChangeCurTime = 0;
            uVar6 = RandomRange(1000, 0x9c4);
            this->m_wSpeedChangeTotalTime = uVar6;
        }
    }
    local_10 = this->m_fDefaultSpeed;
    if ('\0' < this->m_ucTargetSwimSpeed) {
        wStep = (unsigned short)(short)(int)RoundDraft(param_2 * (float)1000.0);
        this->m_wSpeedChangeCurTime = this->m_wSpeedChangeCurTime + wStep;
        local_c = 1.0 - (float)this->m_wSpeedChangeCurTime / (float)this->m_wSpeedChangeTotalTime;
        if (local_c <= 0.0) {
            local_c = 0.0;
        }
        local_8 = (float)(int)this->m_ucTargetSwimSpeed;
        local_10 = local_10 + local_10 * (float)(int)local_8 * (float)0.1f * local_c;
        if (this->m_wSpeedChangeTotalTime <= this->m_wSpeedChangeCurTime) {
            this->m_ucTargetSwimSpeed = 0;
        }
        this->m_fCurSpeed = local_10;
    }
    obj = this->m_pObject;
    fwd = obj->GetForward(&local_40);
    local_28.x = param_2 * fwd->x;
    local_28.y = fwd->y * param_2;
    local_28.z = param_2 * fwd->z;
    local_34.x = local_10 * local_28.x;
    local_34.y = local_28.y * local_10;
    local_34.z = local_10 * local_28.z;
    local_1c.x = local_34.x + local_1c.x;
    param_2 = local_34.y + local_1c.y;
    local_1c.z = local_34.z + local_1c.z;
    local_1c.y = param_2;
    local_10 = local_1c.z;
    if (obj->m_matrix == 0) {
        obj->m_placement.x = local_1c.x;
        obj->m_placement.y = param_2;
        obj->m_placement.z = local_1c.z;
    } else {
        obj->m_matrix->pos.x = local_1c.x;
        obj->m_matrix->pos.y = param_2;
        obj->m_matrix->pos.z = local_1c.z;
    }
LAB_0071f629:
    if (((char)this->m_nCreatureType == '\x03') || ((char)this->m_nCreatureType == '\x04')) {
        obj = this->m_pObject;
        if (obj->m_matrix != 0) {
            pos = &obj->m_matrix->pos;
        } else {
            pos = obj->m_placement.GetPos();
        }
        local_1c.x = pos->x;
        local_1c.y = pos->y;
        local_1c.z = pos->z;
        cVar4 = GetWaterLevel(local_1c.x, local_1c.y, local_1c.z, (&param_2), 1, (CVector*)0);
        if (cVar4 != '\0') {
            local_1c.z = param_2 - (float)0.20000000298023224;
            this->m_pObject->SetPosnV(&local_1c);
        }
    }
    rwo = this->m_pObject->m_rwObject;
    if (rwo != 0) {
        rwm = &rwo->parent->modelling;
        if (this->m_pObject->m_matrix == 0) {
            this->m_pObject->m_placement.UpdateRwMatrix(rwm);
        } else {
            this->m_pObject->m_matrix->UpdateRwMatrix(rwm);
        }
    }
    this->m_pObject->UpdateRwFrame();
    WorldRemove(this->m_pObject);
    WorldAdd(this->m_pObject);
    if (gCamera.m_matrix != 0) {
        pos = &gCamera.m_matrix->pos;
    } else {
        pos = gCamera.m_placement.GetPos();
    }
    obj = this->m_pObject;
    if (obj->m_matrix != 0) {
        pos2 = &obj->m_matrix->pos;
    } else {
        pos2 = obj->m_placement.GetPos();
    }
    local_28.x = pos2->x - pos->x;
    local_28.y = pos2->y - pos->y;
    local_28.z = pos2->z - pos->z;
    param_2 = local_28.z * local_28.z + local_28.x * local_28.x + local_28.y * local_28.y;
    if ((float)3600.0 < param_2) {
        g_waterCreatureMan.TryToExitGroup(param_1);
    }
    return;
}


// 0x71fa50 target: ??0CPosWithFixedPoint@@QAE@MMMMM@Z
CPosWithFixedPoint::CPosWithFixedPoint(float x, float y, float z, float a, float b)
    : x(x), y(y), z(z) {
    field_c = (signed char)(a * 64.0);
    field_d = (signed char)(64.0 * b);
}

// 0x71fb10
CPosWithFixedPoint* DraftFunc_70ad60_71fb10(CPosWithFixedPoint* out, CPosWithFixedPoint from, CPosWithFixedPoint to, float t) {
    double inv = 1.0 - t;
    out->x = to.x * t + from.x * inv;
    out->y = to.y * t + from.y * inv;
    out->z = to.z * t + from.z * inv;
    out->field_c = (signed char)(to.field_c * t + from.field_c * inv);
    out->field_d = (signed char)(to.field_d * t + from.field_d * inv);
    return out;
}

// Separate retail leaf entries return incoming ECX without accessing storage.
// The fastcall adapters preserve observed ABI; original class ownership is unestablished.
// 0x71fc40
void* __fastcall Func_71fc40(void* self) { return self; }
