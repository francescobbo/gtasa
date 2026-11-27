#include "StaticObjects.h"
// units.txt row 0x5596f8-0x5601a0 (exe bring-up). Matrix link list and simple transforms.
// Placeholder names wherever no evidence names them; fields by offset.

#include "Placeable.h"
#include "BaseModelInfo.h"
#include "Rect.h"
#include "Matrix.h"
#include <math.h>
#include <stdlib.h>

extern unsigned short gScanCode; // 0xc100c0
void ClearScanCodes();           // 0x57c660
extern char* gModelInfos[20000];  // 0xb12818
extern float* gTmpMatrixA;       // 0xbffbf0
void RwMatrixUpdate_8260c0(float* m);      // 0x8260c0
void RwV3dTransformVector(CVector* out, CVector* in, float* rw); // 0x8225d0
void* RwV3dTransformPoint(CVector* out, CVector* in, float* rw); // 0x822570
struct CPedIntelligence_55e { char* Func_61d520(); }; // 0x61d520 (a task; +0xe its type byte)
struct CColPoint_55 { char data[0x2c]; CColPoint_55() {} }; // name ours; 0x2c bytes, empty ctor (guard 0xc015a8)
struct CSurfaceInfos_55 { float Func_5772f0(void* colPoint); }; // 0x5772f0
extern CSurfaceInfos_55 gSurfaceInfos; // 0xc0c750
class CUnk_422467;
CUnk_422467* SlowVehicleAtPathNode(CUnk_422467* p0); // 0x425790
extern float gTimeStep; // 0xc0fd50
extern float gF_940030;        // 0x940030 per-step damping base of 0x55e970
extern char g_c100b4;          // 0xc100b4
void IncrementScanCode();            // 0x4074a0 bumps the scan code (the same as 0x55e910's inline code)
extern float gF_94002c;        // 0x94002c (2.0: field_9c factor of 0x55ee80)
void Func_552fc0(float step);  // 0x552fc0 (time step back, at least 1e-5)
extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
extern char gSectors[];       // 0xc103f0 120 x 120 sectors of 8 bytes (buildings, dummies)
extern char gRepeatSectors[]; // 0xc2c5f0 16 x 16 sectors of 12 bytes (vehicles, peds, objects)
extern char g_c100ba;             // 0xc100ba
extern float gF_940050;           // 0x940050 (150.0)
extern float gF_940054;           // 0x940054 (1.0)
extern float gF_940058;           // 0x940058 (0.02, move speed squared)
extern float gF_94005c;           // 0x94005c (0.01, turn speed squared)
float DotProduct_55c(CVector* a, CVector* b);            // 0x410150
CVector* DivideVector(CVector* out, CVector* v, float f); // 0x4102e0 out = v / f
char* FindPlayerPed(int player);                           // 0x560ee0
struct CSurfaceInfos_55c { int Func_576d40(int surface); }; // 0x576d40
extern float gF_9400cc;           // 0x9400cc (4.0)
extern float gF_9400d0;           // 0x9400d0 (0.2)
extern unsigned short g_93fe1c, gModel_93fdd0, gModel_93fdd4; // 0x93fe1c 0x93fdd0 0x93fdd4 (model ids)
extern char g_9e0c8e;             // 0x9e0c8e
bool IsGlassModel(CEntity* e);     // 0x46f6c0
void Func_738a10(CEntity* e, float f); // 0x738a10
void Func_739910(CEntity* e, float f, CVector speed, CVector point, int a); // 0x739910
void Func_45d0c0(CVector pos, int a);  // 0x45d0c0
void IncrementStat(unsigned short stat, float v); // 0x572cd0
void* FindPlayerVehicle_560da0(int i, bool b); // 0x560da0
struct CFx_b125e0 { void Func_4a7570(CVector* pos); }; // 0x4a7570
extern CFx_b125e0 gFx;    // 0xb125e0
struct CAudioCollisions_559 {
    void Func_512fb0(CEntity* a, CEntity* b, unsigned char surfA, unsigned char surfB, void* colPoint,
                     CVector* normal, float impulse, float volume, bool x, bool y); // 0x512fb0
};
extern CAudioCollisions_559 gAudio; // 0x93c998
extern char gPlayers[];         // 0xc100d0 player infos (0x190 each)
extern unsigned char gPlayerIndex; // 0xc100bc current player
static inline int gScanIdx_559() { return gPlayerIndex; }


// bumps the scan code (0x57c660 clears every entity's when it wraps)
static inline void NextScanCode_55() {
    if (gScanCode < 0xffff)
        gScanCode++;
    else {
        ClearScanCodes();
        gScanCode = 1;
    }
}

// col point layout used here: +0 point, +0x10 normal, +0x18 normal.z, +0x20 / +0x23 surfaces (A / B)
static inline CVector* CpNormal_559(void* cp) { return (CVector*)((char*)cp + 0x10); }
static inline float DotN_559(const CVector& v, void* cp) {
    CVector* n = CpNormal_559(cp);
    return v.x * n->x + v.y * n->y + v.z * n->z;
}
static inline CVector Scale_559(void* cp, float k) {
    CVector* n = CpNormal_559(cp);
    CVector r = {n->x * k, n->y * k, n->z * k};
    return r;
}
// the speed of e at the offset r (plus the vehicle slot-49 extra on surface 0x41)
static inline CVector SpeedAt_559(CPhysical* e, CVector r, unsigned char surf) {
    CVector out, v;
    v = *e->GetSpeedAtPoint(&out, r);
    if ((e->m_physicalFlags & 0x4000000) && (e->m_typeStatus & 7) == 2 && surf == 0x41) {
        typedef CVector* (__thiscall * Slot49)(CPhysical*, CVector*, CVector*);
        CVector* w = ((Slot49)(*(void***)e)[49])(e, &out, &r);
        v.x += w->x;
        v.y += w->y;
        v.z += w->z;
    }
    return v;
}
// the effective mass of e at the offset d from its centre of mass
static inline float EffMass_559(CPhysical* e, CVector d, void* cp, float mf) {
    CVector c;
    float k = CrossProduct_5b3220(&c, &d, CpNormal_559(cp))->MagnitudeSqr();
    if (!(e->m_physicalFlags & 0x20))
        return 1.0f / (k / (mf * e->m_turnMass) + 1.0f / (e->m_mass * mf));
    return 1.0f / (k / (mf * e->m_turnMass));
}
static inline void StatHit_559() {
    *(int*)(gPlayers + gScanIdx_559() * 0x190 + 0x140) += 2;
    IncrementStat(0x7d, (float)(rand() % 30 + 30));
}

// the collision response between this and other at colPoint; a / b get the two impulses
// 0x559700
bool CPhysical::ApplyCollision(CEntity* otherE, void* cp, float* a, float* b) {
    CPhysical* other = (CPhysical*)otherE;
    unsigned char* ucp = (unsigned char*)cp;
    float mfOther = 1.0f, mfThis;
    char lockOther = 0, f3d = 0, f2a = 0;
    unsigned of40 = other->m_physicalFlags;
    if ((of40 & 0x10) && !(m_physicalFlags & 0x20)) {
        mfThis = 10.0f;
        if ((other->m_typeStatus & 7) == 3 && *(CPhysical**)&((CPed*)other)->field_568 == this)
            f3d = 1;
    } else
        mfThis = (m_physicalFlags & 1) ? 2.0f : 1.0f;
    if (m_physicalFlags & 0x10) {
        if ((m_typeStatus & 7) == 3 && ((CPed*)this)->IsPlayer() && (other->m_typeStatus & 7) == 2
            && (other->m_status == 4 || other->m_status == 5 || (m_flags & 0x1000))) {
            float d = (float)(other->m_mass - 2000.0);
            if (!(0.0f <= d))
                d = 0.0f;
            mfOther = (float)(1.0 / (d * 0.0002 + 1.0));
        } else if (!(other->m_physicalFlags & 0x20))
            mfOther = 10.0f;
        if ((m_typeStatus & 7) == 3 && *(CPhysical**)&((CPed*)this)->field_568 == other) {
            lockOther = 1;
            mfOther = 10.0f;
        }
    } else {
        char* towed = *(char**)((char*)this + 0x4c8);
        if ((m_typeStatus & 7) == 2 && towed)
            mfOther = (*(float*)(towed + 0x8c) + m_mass) / m_mass;
        else if (of40 & 1)
            mfOther = 2.0f;
    }
    of40 = other->m_physicalFlags;
    if (((of40 & 4) && !(of40 & 8)) || (other->m_attachedTo && !(of40 & 0x40))) {
        f2a = 1;
        lockOther = 0;
    }
    CVector comThis, comOther;
    Func_5b3260(&comThis, m_matrix, (CVector*)&m_centreOfMass);
    Func_5b3260(&comOther, other->m_matrix, (CVector*)&other->m_centreOfMass);
    CVector zero = {0.0f, 0.0f, 0.0f};
    if (m_physicalFlags & 0x40)
        comThis = zero;
    if (other->m_physicalFlags & 0x40)
        comOther = zero;
    unsigned char tt = m_typeStatus & 7;
    if ((tt == 2 && (other->m_typeStatus & 7) == 4 && (*(unsigned*)((char*)other + 0x140) & 0x100))
        || ((other->m_typeStatus & 7) == 2 && tt == 4 && (*(unsigned*)((char*)this + 0x140) & 0x100)))
        CpNormal_559(cp)->z = 0.0f;

    if (((other->m_flags & 4) || (other->m_flags & 0x40000)) && !f2a) {
        // other is fixed
        char* info = *(char**)((char*)other + 0x160);
        if (m_physicalFlags & 0x10) {
            float vn = DotN_559(*(CVector*)m_moveSpeed, cp);
            if (vn < 0.0f) {
                if ((other->m_typeStatus & 7) != 4) {
                    if (other->m_physicalFlags & 4)
                        return ApplyStaticCollision(other, cp, a);
                    other->SetIsStatic(0);
                } else {
                    float imp = -vn * m_mass;
                    *a = imp;
                    *b = imp;
                    if ((other->m_physicalFlags & 4) || !(*(float*)(info + 0x14) < 9999.0f) || !(*(float*)(info + 0x14) < *a))
                        return ApplyStaticCollision(other, cp, a);
                    if (IsGlassModel(other))
                        Func_739910(other, *a, *(CVector*)m_moveSpeed, *(CVector*)cp, 0);
                    else if (!(other->m_physicalFlags & 4)) {
                        other->SetIsStatic(0);
                        StatHit_559();
                    }
                }
            }
        } else {
            CVector r = {((float*)cp)[0] - m_matrix->pos.x, ((float*)cp)[1] - m_matrix->pos.y, ((float*)cp)[2] - m_matrix->pos.z};
            CVector v = SpeedAt_559(this, r, ucp[0x20]);
            float vn = DotN_559(v, cp);
            if (vn < 0.0f) {
                if ((other->m_typeStatus & 7) != 4) {
                    if (other->m_physicalFlags & 4)
                        return ApplyStaticCollision(other, cp, a);
                    other->SetIsStatic(0);
                    StatHit_559();
                } else {
                    CVector d = {r.x - comThis.x, r.y - comThis.y, r.z - comThis.z};
                    CVector c;
                    float k = CrossProduct_5b3220(&c, &d, CpNormal_559(cp))->MagnitudeSqr() / m_turnMass;
                    float eff = 1.0f / (k + 1.0f / m_mass);
                    if ((m_flags >> 12) & 1)
                        *a = (float)(vn * -1.0) * eff;
                    else
                        *a = -((1.0f + m_elasticity) * vn * eff);
                    *b = *a;
                    float mult = 1.0f;
                    if ((m_typeStatus & 7) == 2 && *(int*)((char*)this + 0x594) == 9)
                        mult = 3.0f;
                    if (((char*)other)[0x144] && 20.0 < *a * mult) {
                        ((CObject*)other)->TakeDamage(*a * mult, cp, CpNormal_559(cp), this, 0x37);
                        if (!(other->m_flags & 1)) {
                            if (!(m_physicalFlags & 4)) {
                                CVector f = Scale_559(cp, *a), q;
                                ApplyForce(*DivideVector(&q, &f, *(float*)(info + 0x18) + *(float*)(info + 0x18)), r, true);
                            }
                            gAudio.Func_512fb0(this, other, ucp[0x20], ucp[0x23], cp, CpNormal_559(cp),
                                                    (*a / eff + *a / eff) * *(float*)(info + 0x18), 1.0f, false, false);
                            return false;
                        }
                    }
                    float i14 = *(float*)(info + 0x14);
                    if ((other->m_physicalFlags & 4) || !(i14 < 9999.0f)
                        || (!(i14 < *a) && !(((m_flags >> 4) & 1) && ((m_flags >> 12) & 1)))) {
                        if (IsGlassModel(other))
                            Func_738a10(other, *a);
                        return ApplyStaticCollision(other, cp, a);
                    }
                    if (IsGlassModel(other))
                        Func_739910(other, *a, *(CVector*)m_moveSpeed, *(CVector*)cp, 0);
                    else
                        other->SetIsStatic(0);
                    unsigned mi = (unsigned)other->m_modelIndex;
                    CVector* op = other->m_matrix ? &other->m_matrix->pos : (CVector*)&other->m_placement;
                    bool set40 = false;
                    if (mi == g_93fe1c && !(*(unsigned char*)((char*)other + 0x140) & 0x40)) {
                        gFx.Func_4a7570(op);
                        set40 = true;
                    } else if ((mi == gModel_93fdd0 || mi == gModel_93fdd4) && !(*(unsigned char*)((char*)other + 0x140) & 0x40)) {
                        int rr = rand();
                        Func_45d0c0(*op, rr % 100);
                        set40 = true;
                    } else if ((other->m_typeStatus & 7) == 4 && info[0x1f] == 0)
                        set40 = true;
                    if (set40)
                        *(unsigned*)((char*)other + 0x140) |= 0x40;
                    if (!(m_physicalFlags & 4) && 200.0 < *(float*)(info + 0x14)) {
                        CVector n2 = Scale_559(cp, gF_9400d0);
                        float imp = *a;
                        CVector f = {imp * n2.x, n2.y * imp, imp * n2.z};
                        ApplyForce(f, r, true);
                    }
                }
            }
        }
        if ((other->m_flags & 4) || (other->m_flags & 0x40000))
            return false;
        if (!(other->m_physicalFlags & 4))
            other->AddToMovingList();
    }

    unsigned tf40 = m_physicalFlags;
    CVector* n = CpNormal_559(cp);
    if ((tf40 >> 4) & 1) {
        of40 = other->m_physicalFlags;
        if (of40 & 0x10) {
            // neither turns
            bool both = false;
            float uA = DotN_559(*(CVector*)m_moveSpeed, cp), uB = DotN_559(*(CVector*)other->m_moveSpeed, cp);
            float mA = m_mass, mB = other->m_mass, v;
            if (!(tf40 & 4) && !(tf40 & 0x2000)) {
                v = uB;
                if (!(of40 & 4) && !(of40 & 0x2000)) {
                    if (((CPed*)this)->field_474 & 0x80000000) {
                        both = true;
                        v = (uA * mA * gF_9400cc + mB * uB) / (mB + mA * gF_9400cc);
                    } else if (!(uB < 0.0f))
                        v = 0.0f;
                }
            } else {
                both = true;
                v = uA;
            }
            if (!(uA - v < 0.0f))
                return false;
            float e = (float)((other->m_elasticity + m_elasticity) * 0.5);
            float vA = ((m_flags >> 12) & 1) ? v : v - e * (uA - v);
            *a = (vA - uA) * mA;
            CVector fA = Scale_559(cp, *a);
            if (!(m_physicalFlags & 4) && !(m_physicalFlags & 0x2000)) {
                ApplyMoveForce(fA);
                gAudio.Func_512fb0(this, other, ucp[0x20], ucp[0x23], cp, n, *a / mA, 1.0f, false, false);
            }
            if (both) {
                float vB = ((other->m_flags >> 12) & 1) ? v : v - (uB - v) * e;
                *b = -(mB * (vB - uB));
                CVector fB = Scale_559(cp, -*b);
                if (!(other->m_physicalFlags & 4) && !(other->m_physicalFlags & 0x2000)) {
                    if ((other->m_flags >> 5) & 1)
                        other->UnapplySpeed();
                    other->ApplyMoveForce(fB);
                    gAudio.Func_512fb0(other, this, ucp[0x23], ucp[0x20], cp, n, *b / mB, 1.0f, false, false);
                }
            }
            return true;
        }
        // this doesn't turn, other does
        CVector rB = {((float*)cp)[0] - other->m_matrix->pos.x, ((float*)cp)[1] - other->m_matrix->pos.y,
                      ((float*)cp)[2] - other->m_matrix->pos.z};
        CVector vB = SpeedAt_559(other, rB, ucp[0x23]);
        float uA = DotN_559(*(CVector*)m_moveSpeed, cp), uB = DotN_559(vB, cp);
        float mA = m_mass * mfThis;
        CVector dB = {rB.x - comOther.x, rB.y - comOther.y, rB.z - comOther.z};
        float mB = EffMass_559(other, dB, cp, mfOther);
        float v = f2a ? uB : (mA * uA + uB * mB) / (mA + mB);
        if (!(uA - v < 0.0f))
            return false;
        float e = (float)((other->m_elasticity + m_elasticity) * 0.5);
        float vA = ((m_flags >> 12) & 1) ? v : v - e * (uA - v);
        float vB2 = ((other->m_flags >> 12) & 1) ? v : v - (uB - v) * e;
        *a = mA * (vA - uA);
        *b = -(mB * (vB2 - uB));
        CVector fA = Scale_559(cp, *a / mfThis);
        CVector fB = Scale_559(cp, -(*b / mfOther));
        if (!(m_physicalFlags & 4)) {
            if (fA.z < 0.0f)
                fA.z = 0.0f;
            if (lockOther) {
                fA.x = (float)(fA.x * 2.0);
                fA.y = (float)(2.0 * fA.y);
            }
            ApplyMoveForce(fA);
        }
        if (!(other->m_physicalFlags & 4) && !lockOther) {
            if ((other->m_flags >> 5) & 1)
                other->UnapplySpeed();
            other->ApplyForce(fB, rB, true);
        }
        gAudio.Func_512fb0(this, other, ucp[0x20], ucp[0x23], cp, n, *a / mA, 1.0f, false, false);
        gAudio.Func_512fb0(other, this, ucp[0x23], ucp[0x20], cp, n, *b / mB, 1.0f, false, false);
        return true;
    }

    CVector rA = {((float*)cp)[0] - m_matrix->pos.x, ((float*)cp)[1] - m_matrix->pos.y, ((float*)cp)[2] - m_matrix->pos.z};
    if (!(other->m_physicalFlags & 0x10)) {
        // both turn
        CVector rB = {((float*)cp)[0] - other->m_matrix->pos.x, ((float*)cp)[1] - other->m_matrix->pos.y,
                      ((float*)cp)[2] - other->m_matrix->pos.z};
        CVector vA = SpeedAt_559(this, rA, ucp[0x20]);
        CVector vB = SpeedAt_559(other, rB, ucp[0x23]);
        float uA = DotN_559(vA, cp), uB = DotN_559(vB, cp);
        CVector dA = {rA.x - comThis.x, rA.y - comThis.y, rA.z - comThis.z};
        float mA = EffMass_559(this, dA, cp, mfThis);
        CVector dB = {rB.x - comOther.x, rB.y - comOther.y, rB.z - comOther.z};
        float mB = EffMass_559(other, dB, cp, mfOther);
        float v = (uB * mB + uA * mA) / (mB + mA);
        if (!(uA - v < 0.0f))
            return false;
        float e = (float)((other->m_elasticity + m_elasticity) * 0.5);
        float vA2 = ((m_flags >> 12) & 1) ? v : v - e * (uA - v);
        float vB2 = ((other->m_flags >> 12) & 1) ? v : v - (uB - v) * e;
        *a = mA * (vA2 - uA);
        *b = -((vB2 - uB) * mB);
        CVector fA = Scale_559(cp, *a / mfThis);
        CVector fB = Scale_559(cp, -*b / mfOther);
        CVector pA = rA, pB = rB;
        if ((m_typeStatus & 7) == 2 && !((m_flags >> 12) & 1) && !(m_physicalFlags & 4)) {
            if (n->z < 0.7f)
                fA.z = (float)(fA.z * 0.3);
            if (m_status == 0) {
                pA.x = (float)(pA.x * 0.8);
                pA.y = (float)(pA.y * 0.8);
                pA.z = (float)(pA.z * 0.8);
            }
            if (g_c100ba) {
                CVector t = {(float)(fA.x * -0.3), (float)(fA.y * -0.3), (float)(-0.3 * fA.z)};
                ApplyFrictionForce(t, pA);
            }
        }
        if ((other->m_typeStatus & 7) == 2 && !((other->m_flags >> 12) & 1) && !(other->m_physicalFlags & 4)) {
            if (n->z * -1.0 < 0.7)
                fB.z = (float)(fB.z * 0.3);
            if (other->m_status == 0) {
                pB.x = (float)(pB.x * 0.8);
                pB.y = (float)(pB.y * 0.8);
                pB.z = (float)(0.8 * pB.z);
            }
            if (g_c100ba) {
                CVector t = {(float)(fB.x * -0.3), (float)(fB.y * -0.3), (float)(-0.3 * fB.z)};
                other->ApplyFrictionForce(t, pB);
            }
        }
        if (g_9e0c8e) {
            if ((CPhysical*)FindPlayerVehicle_560da0(-1, false) == this && (other->m_typeStatus & 7) == 2 && ((char*)other)[0x4a4] != 2)
                other->m_physicalFlags &= ~2u;
            if ((CPhysical*)FindPlayerVehicle_560da0(-1, false) == other && (m_typeStatus & 7) == 2 && ((char*)this)[0x4a4] != 2)
                m_physicalFlags &= ~2u;
        }
        if (!(m_physicalFlags & 4))
            ApplyForce(fA, pA, true);
        if (!(other->m_physicalFlags & 4)) {
            if ((other->m_flags >> 5) & 1)
                other->UnapplySpeed();
            other->ApplyForce(fB, pB, true);
        }
        gAudio.Func_512fb0(this, other, ucp[0x20], ucp[0x23], cp, n, *a / mA, 1.0f, false, false);
        gAudio.Func_512fb0(other, this, ucp[0x23], ucp[0x20], cp, n, *b / mB, 1.0f, false, false);
        return true;
    }
    // this turns, other doesn't
    CVector vA = SpeedAt_559(this, rA, ucp[0x20]);
    float uA = DotN_559(vA, cp), uB = DotN_559(*(CVector*)other->m_moveSpeed, cp);
    CVector dA = {rA.x - comThis.x, rA.y - comThis.y, rA.z - comThis.z};
    float mA = EffMass_559(this, dA, cp, mfThis);
    float mB = other->m_mass * mfOther;
    float v = (uB * mB + uA * mA) / (mB + mA);
    if (!(uA - v < 0.0f))
        return false;
    float e = (float)((other->m_elasticity + m_elasticity) * 0.5);
    float vA2 = ((m_flags >> 12) & 1) ? v : v - e * (uA - v);
    float vB2 = ((other->m_flags >> 12) & 1) ? v : v - (uB - v) * e;
    *a = (vA2 - uA) * mA;
    *b = -((vB2 - uB) * mB);
    CVector fA = Scale_559(cp, *a / mfThis);
    CVector fB = Scale_559(cp, -*b / mfOther);
    if (!(m_physicalFlags & 4) && !f3d) {
        if (fA.z < 0.0f)
            fA.z = 0.0f;
        ApplyForce(fA, rA, true);
    }
    if (!(other->m_physicalFlags & 4)) {
        if (fB.z < 0.0f) {
            fB.z = 0.0f;
            if (fabs(uA) < 0.01) {
                fB.x = (float)(fB.x * 0.5);
                fB.y = (float)(fB.y * 0.5);
                fB.z = (float)(0.5 * 0.0);
            }
        }
        if (f3d) {
            fB.x = (float)(fB.x * 2.0);
            fB.y = (float)(2.0 * fB.y);
        }
        if ((other->m_flags >> 5) & 1)
            other->UnapplySpeed();
        other->ApplyMoveForce(fB);
    }
    gAudio.Func_512fb0(this, other, ucp[0x20], ucp[0x23], cp, n, *a / mA, 1.0f, false, false);
    gAudio.Func_512fb0(other, this, ucp[0x23], ucp[0x20], cp, n, *b / mB, 1.0f, false, false);
    return true;
}

// one col point loop of 0x55de60
static inline void CollideAll_55(CPhysical* self, CEntity* e, CColPoint_55* pts, int n, bool apply,
                                 float* a, float* b) {
    for (int i = 0; i < n; i++) {
        CColPoint_55* cp = &pts[i];
        if (self->ApplyCollision(e, cp, a, b)) {
            self->RecordCollision(*a, e, cp, 1.0f);
            ((CPhysical*)e)->RecordCollision(*b, self, cp, -1.0f);
            if (apply) {
                float f = gSurfaceInfos.Func_5772f0(cp) / n;
                if (self->ApplyFrictionBetween(e, f, cp)) {
                    self->m_flags |= 8;
                    e->m_flags |= 8;
                }
            }
        }
    }
}

// the vehicles (+0) and objects (+8) lists of a repeat sector against this
static inline bool InRange13to16_55c(unsigned char v) { return v >= 0xd && v <= 0x10; }

// the col point loop shared by the three "not both static" cases of 0x55c9d0
static float ContactMass_55b(CPhysical* body, const CVector& offset, void* contact, float scale) {
    CVector cross;
    CrossProduct_5b3220(&cross, &offset, CpNormal_559(contact));
    return (float)(1.0 / (cross.MagnitudeSqrInline() / (scale * body->m_turnMass)
                       + 1.0 / (body->m_mass * scale)));
}

static void ContactSound_55b(CPhysical* first, CPhysical* second, void* contact, bool reverse, float speed) {
    unsigned char* surface = static_cast<unsigned char*>(contact);
    gAudio.Func_512fb0(first, second, surface[reverse ? 0x23 : 0x20], surface[reverse ? 0x20 : 0x23],
                           contact, CpNormal_559(contact), speed, 1.0f, false, false);
}

static void ScaleVehicleContact_55b(CPhysical* body, CVector& force, CVector& offset,
                                   float normalZ, double threshold) {
    if ((body->m_typeStatus & 7) == 2 && !(body->m_flags & 0x1000)) {
        if (normalZ < threshold)
            force.z *= 0.3f;
        if (!body->m_status)
            offset = 0.8f * offset;
        if (g_c100ba)
            body->ApplyFrictionForce(-0.3f * force, offset);
    }
}

// 0x55b230
bool CPhysical::Func_55b230(CEntity* entity, void* contact, float* a, float* b) {
    CPhysical* other = static_cast<CPhysical*>(entity);
    unsigned char* surfaces = static_cast<unsigned char*>(contact);
    bool linearA = (m_physicalFlags & 0x10) != 0;
    bool linearB = (other->m_physicalFlags & 0x10) != 0;
    bool fixedB = (other->m_physicalFlags & 4) && !(other->m_physicalFlags & 8);
    float factorA = (m_physicalFlags & 1) ? 2.0f : 1.0f;
    float factorB = (other->m_physicalFlags & 1) ? 2.0f : 1.0f;
    bool onA = false, onB = false;
    if (linearB && !(m_physicalFlags & 0x60)) {
        factorA = 10.0f;
        onA = reinterpret_cast<CPed*>(other)->field_568 == (int)this;
    }
    if (linearA && !(other->m_physicalFlags & 0x60)) {
        factorB = 10.0f;
        if ((m_typeStatus & 7) == 3) {
            CPed* ped = reinterpret_cast<CPed*>(this);
            onB = ped->field_568 == (int)other;
            if (ped->IsPlayer() && (other->m_typeStatus & 7) == 2 &&
                (other->m_status == 4 || other->m_status == 5 || (m_flags & 0x1000))) {
                double excess = other->m_mass - 2000.0;
                factorB = (float)(1.0 / ((excess > 0.0 ? excess : 0.0) * (double)0.0002f + 1.0));
            }
        }
    }
    if (fixedB)
        onB = false;

    CVector offsetA = *static_cast<CVector*>(contact) - m_matrix->pos;
    CVector centreA = {0.0f, 0.0f, 0.0f}, centreB = centreA;
    if (!(m_physicalFlags & 0x40))
        Func_5b3260(&centreA, m_matrix, reinterpret_cast<CVector*>(&m_centreOfMass));
    if (!(other->m_physicalFlags & 0x40))
        Func_5b3260(&centreB, other->m_matrix, reinterpret_cast<CVector*>(&other->m_centreOfMass));
    if ((other->m_flags & 0x40004) && !fixedB) {
        if (linearA)
            return ApplySoftCollision(other, contact, a);
        CVector speed = *GetSpeedAtPoint(&speed, offsetA);
        float normalSpeed = DotN_559(speed, contact);
        if (normalSpeed < 0.0f) {
            if ((other->m_typeStatus & 7) == 4) {
                float mass = ContactMass_55b(this, offsetA - centreA, contact, 1.0f);
                *a = (m_flags & 0x1000) ? -normalSpeed * mass : -(1.0f + m_elasticity) * normalSpeed * mass;
                *b = *a;
                if (reinterpret_cast<char*>(other)[0x144] && *a > 20.0f) {
                    reinterpret_cast<CObject*>(other)->TakeDamage(*a, contact, CpNormal_559(contact), this, 0x37);
                    if (!(other->m_flags & 1)) {
                        if (!(m_physicalFlags & 4))
                            ApplyForce(Scale_559(contact, *a * 0.2f), offsetA, true);
                        ContactSound_55b(this, other, contact, false, 0.2f * *a / mass);
                        return false;
                    }
                }
                char* info = *reinterpret_cast<char**>(reinterpret_cast<char*>(other) + 0x160);
                if ((*a <= *reinterpret_cast<float*>(info + 0x14) && !(m_flags & 0x10)) ||
                    (other->m_physicalFlags & 4)) {
                    if (IsGlassModel(other))
                        Func_738a10(other, *a);
                    CVector force = Scale_559(contact, *a);
                    bool vehicle = (m_typeStatus & 7) == 2;
                    if (vehicle && CpNormal_559(contact)->z < 0.7f)
                        force.z *= 0.3f;
                    if (!(m_physicalFlags & 4))
                        ApplyForce(force, offsetA, !(vehicle && g_c100ba));
                    ContactSound_55b(this, other, contact, false, *a / mass);
                    return true;
                }
                if (IsGlassModel(other))
                    Func_739910(other, *a, *reinterpret_cast<CVector*>(m_moveSpeed),
                                 *static_cast<CVector*>(contact), 0);
                else if (!(other->m_physicalFlags & 4))
                    other->SetIsStatic(0);
                unsigned model = other->m_modelIndex;
                unsigned& objFlags = *reinterpret_cast<unsigned*>(reinterpret_cast<char*>(other) + 0x140);
                if (model == g_93fe1c && !(objFlags & 0x40)) {
                    gFx.Func_4a7570(other->GetPosition());
                    objFlags |= 0x40;
                } else if ((model == gModel_93fdd0 || model == gModel_93fdd4) && !(objFlags & 0x40)) {
                    int count = rand() % 100;
                    Func_45d0c0(*other->GetPosition(), count);
                    objFlags |= 0x40;
                } else if (!reinterpret_cast<CBaseModelInfo*>(gModelInfos[model])->Vfunc1()) {
                    objFlags |= 0x40;
                }
            } else if (!(other->m_physicalFlags & 4)) {
                other->SetIsStatic(0);
                StatHit_559();
            }
        }
        if (other->m_flags & 0x40004)
            return false;
        if (!(other->m_physicalFlags & 4))
            other->AddToMovingList();
    }

    CVector speedA = linearA ? *reinterpret_cast<CVector*>(m_moveSpeed)
                            : SpeedAt_559(this, offsetA, surfaces[0x20]);
    float uA = DotN_559(speedA, contact);
    float restitution = (float)((m_elasticity + other->m_elasticity) * 0.5);
    if (linearA && linearB) {
        float uB = DotN_559(*reinterpret_cast<CVector*>(other->m_moveSpeed), contact);
        bool both = reinterpret_cast<CPed*>(this)->m_pedState == 0xb;
        float massA = m_mass, massB = other->m_mass;
        float shared = both ? (uA * (massA + massA) + massB * uB) / (massB + massA + massA)
                            : (uB < 0.0f ? uB : 0.0f);
        if (!(uA - shared < 0.0f))
            return false;
        float vA = (m_flags & 0x1000) ? shared : shared - restitution * (uA - shared);
        *a = (vA - uA) * massA;
        if (!(m_physicalFlags & 4))
            ApplyMoveForce(Scale_559(contact, *a));
        ContactSound_55b(this, other, contact, false, *a / massA);
        if (both && uB - shared < 0.0f) {
            float vB = (other->m_flags & 0x1000) ? shared : shared - restitution * (uB - shared);
            *b = -((vB - uB) * massB);
            if (!(other->m_physicalFlags & 4))
                other->ApplyMoveForce(Scale_559(contact, -*b));
            ContactSound_55b(other, this, contact, true, *b / massB);
        }
        return true;
    }

    CVector offsetB = *static_cast<CVector*>(contact) - other->m_matrix->pos;
    CVector speedB = linearB ? *reinterpret_cast<CVector*>(other->m_moveSpeed)
                            : SpeedAt_559(other, offsetB, surfaces[0x23]);
    float uB = DotN_559(speedB, contact);
    float massA = linearA ? m_mass * factorA : ContactMass_55b(this, offsetA - centreA, contact, factorA);
    float massB = linearB ? other->m_mass * factorB : ContactMass_55b(other, offsetB - centreB, contact, factorB);
    float shared = linearA && fixedB ? uB : (uA * massA + uB * massB) / (massA + massB);
    if (!(uA - shared < 0.0f))
        return false;
    float vA = (m_flags & 0x1000) ? shared : shared - restitution * (uA - shared);
    float vB = (other->m_flags & 0x1000) ? shared : shared - restitution * (uB - shared);
    *a = (vA - uA) * massA;
    *b = -((vB - uB) * massB);
    CVector forceA = Scale_559(contact, *a / factorA);
    CVector forceB = Scale_559(contact, -*b / factorB);
    if (linearA) {
        if (!(m_physicalFlags & 4)) {
            if (forceA.z < 0.0f) forceA.z = 0.0f;
            if (onB) {
                forceA.x *= 2.0f;
                forceA.y *= 2.0f;
            }
            ApplyMoveForce(forceA);
        }
        if (!(other->m_physicalFlags & 4) && !onB)
            other->ApplyForce(forceB, offsetB, true);
    } else if (linearB) {
        if (!(m_physicalFlags & 4) && !onA) {
            if (forceA.z < 0.0f) forceA.z = 0.0f;
            ApplyForce(forceA, offsetA, true);
        }
        if (!(other->m_physicalFlags & 4)) {
            if (forceB.z < 0.0f) {
                forceB.z = 0.0f;
                if (fabs(uA) < 0.01) {
                    forceB.x *= 0.5f;
                    forceB.y *= 0.5f;
                }
            }
            if (onA) {
                forceB.x *= 2.0f;
                forceB.y *= 2.0f;
            }
            other->ApplyMoveForce(forceB);
        }
    } else {
        float normalZ = CpNormal_559(contact)->z;
        ScaleVehicleContact_55b(this, forceA, offsetA, normalZ, (double)0.7f);
        ScaleVehicleContact_55b(other, forceB, offsetB, -normalZ, (double)0.7f);
        if (!(m_physicalFlags & 4))
            ApplyForce(forceA, offsetA, true);
        if (!(other->m_physicalFlags & 4)) {
            if (other->m_flags & 0x20)
                other->UnapplySpeed();
            other->ApplyForce(forceB, offsetB, true);
        }
    }
    ContactSound_55b(this, other, contact, false, *a / massA);
    ContactSound_55b(other, this, contact, true, *b / massB);
    return true;
}

static inline void CollideMoving_55c(CPhysical* self, CEntity* e, char* cp, int n, char ignoreE, bool test24,
                                     float* a, float* b, float* maxA, float* maxB, int* count) {
    for (int i = 0; i < n; i++, cp += 0x2c) {
        if (!ignoreE && !InRange13to16_55c(cp[0x21])
            && !(test24 ? InRange13to16_55c(cp[0x24]) : InRange13to16_55c(cp[0x21]))) { // sic: 2nd test of +0x21 in one case
            if (self->ApplyCollision(e, cp, a, b)) {
                if (*maxA < *a)
                    *maxA = *a;
                if (*maxB < *b)
                    *maxB = *b;
                self->RecordCollision(*a, e, cp, 1.0f);
                ((CPhysical*)e)->RecordCollision(*b, self, cp, -1.0f);
                float f = ((CSurfaceInfos_55*)&gSurfaceInfos)->Func_5772f0(cp) / n;
                if ((self->m_typeStatus & 7) == 2 && (e->m_typeStatus & 7) == 2
                    && (gF_940058 < ((CVector*)self->m_moveSpeed)->MagnitudeSqr()
                        || gF_94005c < ((CVector*)self->m_turnSpeed)->MagnitudeSqr()))
                    f = gF_940054 * *a * f;
                if (e->IsStaticOrWaitingForCollision()) {
                    if (self->ApplyFriction(f, cp))
                        self->m_flags |= 8;
                } else if (self->ApplyFrictionBetween(e, f, cp)) {
                    self->m_flags |= 8;
                    e->m_flags |= 8;
                }
            }
        } else {
            (*count)++;
            self->Func_55b230(e, cp, a, b);
            if (InRange13to16_55c(cp[0x24]))
                ((CPhysical*)e)->RecordCollision(*b, self, cp, -1.0f);
        }
    }
}

// an object hit by a vehicle: crushed (0x5b7ee0, 50) when the vehicle is above the object's box top
static inline void HitObjectFromAbove_55c(CEntity* obj, CEntity* veh, char* cp) {
    CMatrix inv;
    inv.m_attached = 0;
    inv.m_ownsAttached = 0;
    float* box = *(float**)(gModelInfos[obj->m_modelIndex] + 0x14);
    CVector d = {box[3] - box[0], box[4] - box[1], box[5] - box[2]};
    CVector t;
    d = *Func_5b3320(&t, obj->m_matrix, &d);
    if (veh->GetPosition()->z <= d.z) {
        inv.Func_5b1e10(Func_5b1b70(veh->m_matrix, &inv));
        if (!(Func_5b3320(&t, &inv, &d)->z < 0.0f)) {
            inv.Func_5b1130();
            return;
        }
    }
    ((CObject*)obj)->TakeDamage(50.0f, cp, cp + 0x10, veh, 0x32);
    inv.Func_5b1130();
}

// collision of this against the entity lists of sector (x, y) and its repeat sector
// 0x55c9d0
bool CPhysical::ProcessCollisionSector(int x, int y) {
    static CColPoint_55 colPoints[32]; // 0xc00aa0
    char* cps = (char*)colPoints;
    float a = -1.0f, b = -1.0f;
    char D = 0, f19 = 0, f2a = 0, E = 0;
    float radius = *(float*)(*(char**)(gModelInfos[m_modelIndex] + 0x14) + 0x24);
    int list = 4;
    bool result = false;
    CVector centre;
    GetBoundCentreNoReturn(&centre);
    int cx = x > 0 ? x : 0;
    if (cx >= 0x77)
        cx = 0x77;
    int cy = y > 0 ? y : 0;
    if (cy >= 0x77)
        cy = 0x77;
    char* sector = gSectors + (cx + cy * 120) * 8;
    char* rsector = gRepeatSectors + ((y & 15) * 16 + (x & 15)) * 12;
    void** head;
    do {
        list--;
        switch (list) {
        case 0: head = (void**)(rsector + 4); break;
        case 1: head = (void**)(rsector + 8); break;
        case 2: head = (void**)rsector; break;
        case 3: head = (void**)sector; break;
        }
        for (void** node = (void**)*head; node;) {
            CEntity* e = (CEntity*)node[0];
            node = (void**)node[1];
            if (!(e->m_flags & 1) || e == this || *(unsigned short*)&e->field_2c == gScanCode)
                continue;
            CPhysical* pe = (CPhysical*)e;
            if (!e->IsPointInBoundSphere(&centre, radius)) {
                if (*(CEntity**)&m_ignoredCollisionEntity == e && *(CEntity**)&m_attachedTo != e)
                    m_ignoredCollisionEntity = 0;
                unsigned char t = e->m_typeStatus & 7;
                if (t > 1 && t < 5 && *(CPhysical**)&pe->m_ignoredCollisionEntity == this && *(CPhysical**)&pe->m_attachedTo != this)
                    pe->m_ignoredCollisionEntity = 0;
                continue;
            }
            m_physicalFlags &= ~0x1000u;
            unsigned f40 = m_physicalFlags;
            D = 0;
            f19 = 0;
            f2a = 0;
            E = 0;
            if ((e->m_typeStatus & 7) == 1) {
                f19 = 0;
                if ((f40 & 0x40) && ((m_flags >> 4) & 1))
                    E = 1;
                char* v;
                if ((f40 & 4) && ((m_typeStatus & 7) != 2 || *(int*)((char*)this + 0x594) == 6))
                    D = 1;
                else if ((v = *(char**)&m_attachedTo) != 0 && (v[0x36] & 7) > 1 && (v[0x36] & 7) < 5
                         && (*(unsigned char*)(v + 0x40) & 4))
                    D = 1;
                else if (*(CEntity**)&m_ignoredCollisionEntity == e)
                    D = 1;
                else if ((f40 & 0x80) && !(f40 & 2))
                    D = 1;
                else if ((f40 & 0x1000000) && m_status != 0 && m_status != 8 && e->Func_5426b0())
                    D = 1;
            } else
                GetCollisionFlags((int)e, 0, (int)&D, (int)&f19, (int)&f2a, (int)&E);

            if (!(m_flags & 1) || f19 || D) {
                *(unsigned short*)&e->field_2c = gScanCode;
                if (!D) {
                    int n = ProcessEntityCollision((int)e, (int)cps);
                    if ((m_physicalFlags & 0x10000) && !f19 && n > 0)
                        return true;
                    if (n == 0 && *(CEntity**)&m_ignoredCollisionEntity == e && (CPhysical*)FindPlayerPed(-1) == this)
                        m_ignoredCollisionEntity = 0;
                }
                continue;
            }

            if ((e->m_typeStatus & 7) == 1 || (pe->m_physicalFlags & 8) || f2a) {
                // against a building / fixed entity: only this moves
                *(unsigned short*)&e->field_2c = gScanCode;
                int n = ProcessEntityCollision((int)e, (int)cps);
                if (n <= 0)
                    continue;
                float maxA = 0.0f;
                CVector move = {0.0f, 0.0f, 0.0f}, turn = {0.0f, 0.0f, 0.0f};
                unsigned char hits = 0;
                char* cp = cps;
                if ((m_flags >> 3) & 1) {
                    for (int i = n; i; i--, cp += 0x2c) {
                        if (!E && !InRange13to16_55c(cp[0x21])) {
                            if (ApplyBuildingCollision(e, cp, &a, &move, &turn)) {
                                hits++;
                                if (maxA < a)
                                    maxA = a;
                                if (!((m_typeStatus & 7) == 2 && *(int*)((char*)this + 0x590) == 5 && cp[0x23] == 0x2b))
                                    RecordCollision(a, e, cp, 1.0f);
                            }
                        } else
                            ApplySoftCollision(e, cp, &a);
                    }
                } else {
                    for (int i = n; i; i--, cp += 0x2c) {
                        float f;
                        if (!E && !InRange13to16_55c(cp[0x21])) {
                            if (!ApplyBuildingCollision(e, cp, &a, &move, &turn))
                                continue;
                            hits++;
                            if (maxA < a)
                                maxA = a;
                            f = gSurfaceInfos.Func_5772f0(cp) / n;
                            if ((m_typeStatus & 7) == 2) {
                                if (*(int*)((char*)this + 0x590) == 5 && cp[0x23] == 0x2b)
                                    f = 0.0f;
                                else
                                    RecordCollision(a, e, cp, 1.0f);
                                if (m_modelIndex == 0x1b9)
                                    f = f * 0.2f;
                                else if (*(int*)((char*)this + 0x590) == 5) {
                                    if (!(0.6f < *(float*)(cp + 0x18)))
                                        f = 0.0f;
                                    else if (((CSurfaceInfos_55c*)&gSurfaceInfos)->Func_576d40((unsigned char)cp[0x23]) == 3
                                             || ((CSurfaceInfos_55c*)&gSurfaceInfos)->Func_576d40((unsigned char)cp[0x23]) == 4)
                                        f = f * 3.0f;
                                } else if (*(int*)((char*)this + 0x594) != 6) {
                                    unsigned char st = m_status;
                                    if (st == 5)
                                        f = f * 3.0f;
                                    else if (0.3f < m_matrix->at.z && !(gF_940058 <= ((CVector*)m_moveSpeed)->MagnitudeSqr())
                                             && !(gF_94005c <= ((CVector*)m_turnSpeed)->MagnitudeSqr()))
                                        f = 0.0f;
                                    else if (st == 4 || DotProduct_55c((CVector*)(cp + 0x10), &m_matrix->at) < 0.707f)
                                        f = gF_940050 * a / m_mass * f;
                                }
                                if ((m_typeStatus & 7) == 2 && *(int*)((char*)this + 0x594) == 6)
                                    f = f + f;
                            } else {
                                f = gF_940050 * a * f;
                                RecordCollision(a, e, cp, 1.0f);
                            }
                        } else {
                            if (!ApplySoftCollision(e, cp, &a) || (cp[0x20] == 0x3c && cp[0x23] == 0x3c))
                                continue;
                            f = gSurfaceInfos.Func_5772f0(cp);
                        }
                        if (ApplyFriction(f, cp))
                            m_flags |= 8;
                    }
                }
                if (hits == 0)
                    continue;
                float inv = 1.0f / hits;
                m_moveSpeed[0] += move.x * inv;
                m_moveSpeed[1] += move.y * inv;
                m_moveSpeed[2] += move.z * inv;
                m_turnSpeed[0] += turn.x * inv;
                m_turnSpeed[1] += turn.y * inv;
                m_turnSpeed[2] += turn.z * inv;
                if (!g_c100ba && m_status == 0 && (m_typeStatus & 7) == 2 && 0.2f < fabsf(m_moveSpeed[0])
                    && 0.2f < fabsf(m_moveSpeed[1]) && !(m_physicalFlags & 0x100)) {
                    float fn = (float)n;
                    m_turnSpeed[3] -= move.x * 0.3f / fn;
                    m_turnSpeed[4] -= move.y * 0.3f / fn;
                    CVector tt = {turn.x * -0.3f, turn.y * -0.3f, turn.z * -0.3f};
                    CVector q;
                    CVector* p = DivideVector(&q, &tt, fn);
                    m_turnSpeed[6] += p->x;
                    m_turnSpeed[7] += p->y;
                    m_turnSpeed[8] += p->z;
                }
                if ((e->m_typeStatus & 7) == 4 && ((char*)e)[0x144] && 20.0f < maxA)
                    ((CObject*)e)->TakeDamage(maxA, cps, cps + 0x10, this, 0x37);
                if (!g_c100b4)
                    return true;
                result = true;
                continue;
            }

            // both move
            *(unsigned short*)&e->field_2c = gScanCode;
            int n = ProcessEntityCollision((int)e, (int)cps);
            int count = 0;
            if (n <= 0)
                continue;
            float maxA = 0.0f, maxB = 0.0f;
            bool mine = (m_flags >> 3) & 1;
            if (mine && ((e->m_flags >> 3) & 1)) {
                char* cp = cps;
                for (int i = n; i; i--, cp += 0x2c) {
                    if (!E && !InRange13to16_55c(cp[0x21]) && !InRange13to16_55c(cp[0x24])) {
                        if (!ApplyCollision(e, cp, &a, &b))
                            continue;
                        if (maxA < a)
                            maxA = a;
                        if (maxB < b)
                            maxB = b;
                        RecordCollision(a, e, cp, 1.0f);
                    } else {
                        count++;
                        Func_55b230(e, cp, &a, &b);
                        if (!InRange13to16_55c(cp[0x24]))
                            continue;
                    }
                    pe->RecordCollision(b, this, cp, -1.0f);
                }
            } else if (mine) {
                CVector v5c = *(CVector*)&m_turnSpeed[3], v68 = *(CVector*)&m_turnSpeed[6];
                m_flags &= ~8u;
                CVector zero = {0.0f, 0.0f, 0.0f};
                *(CVector*)&m_turnSpeed[3] = zero;
                *(CVector*)&m_turnSpeed[6] = zero;
                CollideMoving_55c(this, e, cps, n, E, true, &a, &b, &maxA, &maxB, &count);
                if (!(m_flags & 8)) {
                    m_flags |= 8;
                    *(CVector*)&m_turnSpeed[3] = v5c;
                    *(CVector*)&m_turnSpeed[6] = v68;
                }
            } else if ((e->m_flags >> 3) & 1) {
                CVector v5c = *(CVector*)&pe->m_turnSpeed[3], v68 = *(CVector*)&pe->m_turnSpeed[6];
                e->m_flags &= ~8u;
                CVector zero = {0.0f, 0.0f, 0.0f};
                *(CVector*)&pe->m_turnSpeed[3] = zero;
                *(CVector*)&pe->m_turnSpeed[6] = zero;
                CollideMoving_55c(this, e, cps, n, E, true, &a, &b, &maxA, &maxB, &count);
                if (!(e->m_flags & 8)) {
                    e->m_flags |= 8;
                    *(CVector*)&pe->m_turnSpeed[3] = v5c;
                    *(CVector*)&pe->m_turnSpeed[6] = v68;
                }
            } else
                CollideMoving_55c(this, e, cps, n, E, false, &a, &b, &maxA, &maxB, &count);

            unsigned char te = e->m_typeStatus & 7, tt = m_typeStatus & 7;
            if (te == 3 && tt == 2
                && (!((CPed*)e)->IsPlayer()
                    || ((e->m_flags & 0x1000) && 0.0025f < ((CVector*)m_moveSpeed)->MagnitudeSqr())))
                ((CPed*)e)->HandleHitByVehicle(this, maxB, 0);
            else if (tt == 3 && te == 2 && *(int*)((char*)e + 0x594) == 6
                     && (0.2f < DotProduct_55c((CVector*)pe->m_moveSpeed, (CVector*)&m_collisionNormal[0])
                         || ((((CPed*)this)->field_474 & 0x100000)
                             && 0.0005f < ((CVector*)pe->m_moveSpeed)->MagnitudeSqr())))
                ((CPed*)this)->HandleHitByVehicle(e, maxA + maxA, 0);
            else if (te == 4 && (e->m_flags & 1) && tt == 2) {
                unsigned char c = ((unsigned char*)e)[0x144];
                if (c && 20.0f < maxB)
                    ((CObject*)e)->TakeDamage(maxB, cps, cps + 0x10, this, 0x32);
                else if (c >= 0x14)
                    HitObjectFromAbove_55c(e, this, cps);
            } else if (tt == 4 && (m_flags & 1) && te == 2) {
                if (((unsigned char*)this)[0x144] && 20.0f < maxB)
                    ((CObject*)this)->TakeDamage(maxB, cps, cps + 0x10, e, 0x32);
                else if (((unsigned char*)e)[0x144] >= 0x14) // sic: the vehicle's byte +0x144
                    HitObjectFromAbove_55c(this, e, cps);
            }
            if (e->m_status == 2) {
                e->m_status = 3;
                if (e->m_type == 2)
                    SlowVehicleAtPathNode((CUnk_422467*)e);
            }
            if (g_c100b4)
                result = true;
            else if (count < n)
                return true;
        }
    } while (list);
    return result;
}

// 0x55de60
bool CPhysical::ProcessCollisionRepeatSector(void* lists) {
    static CColPoint_55 colPoints[32]; // 0xc01028
    float a = -1.0f, b = -1.0f;
    if (!(m_flags & 1))
        return false;
    float radius = *(float*)(*(char**)(gModelInfos[m_modelIndex] + 0x14) + 0x24);
    CVector centre;
    GetBoundCentreNoReturn(&centre);
    int i = 2;
    void** list;
    do {
        i--;
        switch (i) {
        case 0: list = (void**)lists; break;
        case 1: list = (void**)((char*)lists + 8); break;
        }
        for (void** node = (void**)*list; node;) {
            CEntity* e = (CEntity*)node[0];
            node = (void**)node[1];
            bool skip = false;
            if ((e->m_typeStatus & 7) == 4 && (*(unsigned*)((char*)e + 0x140) & 0x100)) {
                if (!e->m_matrix) {
                    e->AllocateMatrix();
                    e->m_placement.UpdateMatrix(e->m_matrix);
                }
                if (e->m_matrix->at.z < 0.66f)
                    skip = true;
            }
            if (e == this || skip || *(short*)&e->field_2c == (short)gScanCode || !(e->m_flags & 1)
                || !e->IsPointInBoundSphere(&centre, radius))
                continue;
            *(short*)&e->field_2c = gScanCode;
            int n = ProcessEntityCollision((int)e, (int)colPoints);
            if (n <= 0)
                continue;
            CPhysical* p = (CPhysical*)e;
            bool mine = (m_flags >> 3) & 1;
            if (mine && ((e->m_flags >> 3) & 1))
                CollideAll_55(this, e, colPoints, n, false, &a, &b);
            else if (mine) {
                CVector v5c = *(CVector*)&m_turnSpeed[3], v68 = *(CVector*)&m_turnSpeed[6];
                m_flags &= ~8u;
                CVector zero = {0.0f, 0.0f, 0.0f};
                *(CVector*)&m_turnSpeed[3] = zero;
                *(CVector*)&m_turnSpeed[6] = zero;
                CollideAll_55(this, e, colPoints, n, true, &a, &b);
                if (!(m_flags & 8)) {
                    m_flags |= 8;
                    *(CVector*)&m_turnSpeed[3] = v5c;
                    *(CVector*)&m_turnSpeed[6] = v68;
                }
            } else if ((e->m_flags >> 3) & 1) {
                CVector v5c = *(CVector*)&p->m_turnSpeed[3], v68 = *(CVector*)&p->m_turnSpeed[6];
                e->m_flags &= ~8u;
                CVector zero = {0.0f, 0.0f, 0.0f};
                *(CVector*)&p->m_turnSpeed[3] = zero;
                *(CVector*)&p->m_turnSpeed[6] = zero;
                CollideAll_55(this, e, colPoints, n, true, &a, &b);
                if (!(e->m_flags & 8)) {
                    e->m_flags |= 8;
                    *(CVector*)&p->m_turnSpeed[3] = v5c;
                    *(CVector*)&p->m_turnSpeed[6] = v68;
                }
            } else
                CollideAll_55(this, e, colPoints, n, true, &a, &b);
            if (e->m_status == 2) {
                e->m_status = 3;
                if (e->m_type == 2)
                    SlowVehicleAtPathNode((CUnk_422467*)e);
            }
            return true;
        }
    } while (i);
    return false;
}

// 0x55e750
bool CPhysical::ProcessCollisionSectors() {
    m_flags &= ~2u;
    if ((m_typeStatus & 7) == 3) {
        CPed* ped = (CPed*)this;
        if (m_attachedTo == 0 && !(m_physicalFlags & 0x19000)) {
            ped->field_568 = 0;
            if (ped->field_46c & 1)
                ped->field_46c = ped->field_46c & ~1u | 2;
        }
    }
    if ((m_typeStatus & 7) == 3 && ((CPed*)this)->IsPlayer()
        && ((CPedIntelligence_55e*)((CPed*)this)->m_intelligence)->Func_61d520()) {
        char t = ((CPedIntelligence_55e*)((CPed*)this)->m_intelligence)->Func_61d520()[0xe];
        if (t == 1 || t == 2 || t == 3 || t == 5)
            m_physicalFlags |= 0x1000;
    }
    NextScanCode_55();
    CRect r;
    GetBoundRect(&r);
    int x0 = (int)floor((float)(r.left / 50.0 + 60.0)), x1 = (int)floor((float)(r.right / 50.0 + 60.0));
    int y1 = (int)floor((float)(r.bottom / 50.0 + 60.0)), y0 = (int)floor((float)(r.top / 50.0 + 60.0));
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++)
            if (ProcessCollisionSector(x, y))
                return true;
    return false;
}

// 0x55e910
bool CPhysical::ProcessCollisionEntrySectors() {
    m_flags &= ~2u;
    NextScanCode_55();
    for (char* n = (char*)field_b0; n; n = *(char**)(n + 0x10))
        if (ProcessCollisionRepeatSector(*(void**)(n + 8)))
            return true;
    return false;
}

static inline int Sector_55(float f) { return (int)floor((float)(f / 50.0 + 60.0)); }

// 0x55e970
void CPhysical::ProcessShift() {
    CRect r;
    GetBoundRect(&r);
    m_movedDistance = 0.0f;
    if (m_status == 2 || (m_physicalFlags & 0xe0)) {
        if (m_physicalFlags & 0xe0) {
            CVector zero = {0.0f, 0.0f, 0.0f};
            *(CVector*)&m_turnSpeed[0] = zero;
        }
        m_flags = m_flags & ~0x10u | 0x20;
        UpdateSectorEntries();
        return;
    }
    if ((m_flags >> 12) & 1) {
        bool damp;
        if ((m_typeStatus & 7) == 3) {
            char* v = (char*)((CPed*)this)->field_568;
            damp = !v || !(*(unsigned*)(v + 0x40) & 4) || (*(unsigned*)(v + 0x40) & 8) || g_c100b4;
        } else
            damp = g_c100b4 != 0;
        if (damp) {
            float f = pow(gF_940030, gTimeStep);
            m_moveSpeed[0] *= f;
            m_moveSpeed[1] *= f;
            m_moveSpeed[2] *= f;
            f = pow(gF_940030, gTimeStep);
            m_turnSpeed[0] *= f;
            m_turnSpeed[1] *= f;
            m_turnSpeed[2] *= f;
        }
    }
    CMatrix saved;
    saved.Func_5b2440(m_matrix);
    ApplySpeed();
    m_matrix->Func_5b1920();
    IncrementScanCode();
    bool hit = false;
    if ((m_typeStatus & 7) == 2)
        m_physicalFlags |= 0x8000;
    int x0 = Sector_55(r.left), y0 = Sector_55(r.top), x1 = Sector_55(r.right), y1 = Sector_55(r.bottom);
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++)
            if (ProcessShiftSector(x, y))
                hit = true;
    m_physicalFlags &= ~0x8000u;
    if (hit || (m_typeStatus & 7) == 2) {
        NextScanCode_55();
        hit = false;
        x0 = Sector_55(r.left), y0 = Sector_55(r.top), x1 = Sector_55(r.right), y1 = Sector_55(r.bottom);
        for (int y = y0; y <= y1; y++)
            for (int x = x0; x <= x1; x++)
                if (ProcessCollisionSector(x, y)) {
                    if (!g_c100b4)
                        goto restore;
                    hit = true;
                }
        if (hit) {
        restore:
            m_matrix->Func_5b1e10(&saved);
            saved.Func_5b1130();
            return;
        }
    }
    m_flags = m_flags & ~0x10u | 0x20;
    {
        float dx = m_matrix->pos.x - saved.pos.x, dy = m_matrix->pos.y - saved.pos.y, dz = m_matrix->pos.z - saved.pos.z;
        m_movedDistance = sqrtf(dx * dx + dy * dy + dz * dz);
    }
    UpdateSectorEntries();
    saved.Func_5b1130();
}

// slot 13: a trial collision test (optionally after a move, 0x558b70) with flag 1 of +0x1c off and
// +0x40 0x11000 on (a ped's +0x474 bit 15 off), the matrix restored afterwards; the 0x55e750 result
// 0x55eda0
bool CPhysical::TestCollision(int moveFirst) {
    CMatrix saved;
    saved.Func_5b2440(m_matrix);
    unsigned keep = m_flags & 1;
    m_flags &= ~1u;
    m_physicalFlags |= 0x11000;
    bool flagged = false;
    unsigned* f474 = (unsigned*)((char*)this + 0x474);
    if ((((unsigned char*)this)[0x36] & 7) == 3 && (*f474 & 0x8000)) {
        *f474 &= ~0x8000u;
        flagged = true;
    }
    if ((char)moveFirst)
        ApplySpeed();
    bool r = ProcessCollisionSectors();
    m_physicalFlags &= ~0x11000u;
    m_flags ^= (keep ^ m_flags) & 1;
    m_matrix->Func_5b1e10(&saved);
    if (flagged)
        *f474 |= 0x8000;
    saved.Func_5b1130();
    return r;
}

// 0x55ee80
void CPhysical::ProcessCollision() {
    m_physicalFlags &= ~0x9000u;
    m_movedDistance = 0.0f;
    if (!(m_flags & 1) || (m_physicalFlags & 0x20000)) {
        m_flags = m_flags & ~0x10u | 0x20;
        UpdateSectorEntries();
        return;
    }
    if (m_status == 2) {
        if (ProcessCollisionEntrySectors() && m_status == 2) {
            m_status = 3;
            if (m_type == 2)
                SlowVehicleAtPathNode((CUnk_422467*)this);
        }
        m_flags = m_flags & ~0x10u | 0x20;
        UpdateSectorEntries();
        return;
    }
    if (m_status == 12)
        gta_missing_at(0x55ef19, "CPhysical::ProcessCollision status 12 (wheel col points) branch");
    char* self = (char*)this;
    float saved9c = m_elasticity;
    float step = gTimeStep;
    CVector savedSpeed = *(CVector*)m_moveSpeed;
    char flagA = 0, flagB = 0;
    CMatrix saved;
    saved.Func_5b2440(m_matrix);
    unsigned char steps = (unsigned char)GetCollisionSubSteps((int)&flagA, (int)&flagB);
    float subStep = step / steps;
    if (flagA) {
        ApplySpeed();
        m_matrix->Func_5b1920();
        unsigned usesCol = m_flags & 1;
        m_flags &= ~1u;
        m_physicalFlags = m_physicalFlags & ~0x9000u | 0x10000;
        bool hit = ProcessCollisionSectors();
        m_physicalFlags &= ~0x10000u;
        m_flags ^= (usesCol ^ m_flags) & 1;
        if (!hit) {
            if (m_type == 2)
                self[0x42b] |= 1;
            goto done;
        }
        m_matrix->Func_5b1e10(&saved);
        *(CVector*)m_moveSpeed = savedSpeed;
        if (m_type == 2 && (self[0x428] & 1))
            m_elasticity *= gF_94002c;
    }
    for (unsigned short i = 1; i < steps; i++) {
        float t = i * subStep;
        if (!(0.00001f < t))
            t = 0.00001f;
        gTimeStep = t;
        ApplySpeed();
        bool hit = ProcessCollisionSectors();
        if (m_type == 3 && m_moveSpeed[2] == 0.0f && !((((CPed*)this)->field_46c >> 1) & 1)
            && (((CPed*)this)->field_46c & 1))
            saved.pos.z = m_matrix->pos.z;
        m_matrix->Func_5b1e10(&saved);
        Func_552fc0(step);
        if (hit) {
            m_elasticity = saved9c;
            saved.Func_5b1130();
            return;
        }
        if (m_type == 2) {
            int vt = *(int*)(self + 0x590);
            if (vt == 0) {
                *(float*)(self + 0x7d4) = 1.0f;
                *(float*)(self + 0x7d8) = 1.0f;
                *(float*)(self + 0x7dc) = 1.0f;
                *(float*)(self + 0x7e0) = 1.0f;
            } else if (vt == 9) {
                *(float*)(self + 0x710) = 1.0f;
                *(float*)(self + 0x714) = 1.0f;
                *(float*)(self + 0x718) = 1.0f;
                *(float*)(self + 0x71c) = 1.0f;
            } else if (vt == 11) {
                *(float*)(self + 0x7d4) = 1.0f;
                *(float*)(self + 0x7d8) = 1.0f;
                *(float*)(self + 0x7dc) = 1.0f;
            }
        }
    }
    ApplySpeed();
    m_matrix->Func_5b1920();
    m_physicalFlags &= ~0x9000u;
    if (m_moveSpeed[0] == 0.0f && m_moveSpeed[1] == 0.0f && m_moveSpeed[2] == 0.0f && m_turnSpeed[0] == 0.0f
        && m_turnSpeed[1] == 0.0f && m_turnSpeed[2] == 0.0f && !(m_physicalFlags & 0x800) && m_status != 0
        && !(m_type == 2 && (self[0x42c] & 2))
        && !(m_type == 3 && (((CPed*)this)->IsPlayer() || (((CPed*)this)->field_474 & 0x8000)
                             || !(((CPed*)this)->field_46c & 1)))) {
        if (m_type == 3)
            ((CPed*)this)->field_46c |= 1;
        goto done;
    }
    if (m_type == 2)
        self[0x42b] |= 1;
    if (ProcessCollisionSectors()) {
        m_matrix->Func_5b1e10(&saved);
        m_elasticity = saved9c;
        saved.Func_5b1130();
        return;
    }
done:
    m_flags = m_flags & ~0x10u | 0x20;
    m_physicalFlags &= ~0x800u;
    {
        float dx = m_matrix->pos.x - saved.pos.x, dy = m_matrix->pos.y - saved.pos.y, dz = m_matrix->pos.z - saved.pos.z;
        m_movedDistance = sqrtf(dx * dx + dy * dy + dz * dz);
    }
    m_physicalFlags &= ~0x1000u;
    m_elasticity = saved9c;
    UpdateSectorEntries();
    saved.Func_5b1130();
}

// moves the first free link to the front of the keep list (0 when none is free)
// 0x55f850
CMatrixLink* CMatrixLinkList::AddToList() {
    CMatrixLink* l = freeHead.next;
    if (l == &freeTail)
        return 0;
    l->next->prev = l->prev;
    l->prev->next = l->next;
    l->next = keepHead.next;
    keepHead.next->prev = l;
    l->prev = &keepHead;
    keepHead.next = l;
    return l;
}


// n points through the matrix's rw copy (0x8225d0), out[i] from in[i]
// 0x55fac0
void Func_55fac0(CVector* out, int n, CMatrix* m, CVector* in) {
    m->Func_5b23e0(gTmpMatrixA);
    RwMatrixUpdate_8260c0(gTmpMatrixA);
    for (; n; n--, in++)
        RwV3dTransformVector(out++, in, gTmpMatrixA);
}

// the same through 0x822570
// 0x55fb20
void TransformPoints(CVector* out, int n, CMatrix* m, CVector* in) {
    m->Func_5b23e0(gTmpMatrixA);
    RwMatrixUpdate_8260c0(gTmpMatrixA);
    for (; n; n--, in++)
        RwV3dTransformPoint(out++, in, gTmpMatrixA);
}

// 0x55fe30
void TransformSimple(float* out, const float* t, const float* v) {
    float c = cosf(t[3]), s = sinf(t[3]);
    out[0] = t[0] + (c * v[0] - s * v[1]);
    out[1] = c * v[1] + v[0] * s + t[1];
    out[2] = t[2] + v[2];
}

// rotation about z by heading plus the position, into the rw matrix
// 0x560070
void CSimpleTransform::UpdateRwMatrix(float* rw) {
    float c = cosf(heading);
    float s = sinf(heading);
    rw[0] = c;
    rw[1] = s;
    rw[2] = 0.0f;
    rw[4] = -s;
    rw[5] = c;
    rw[6] = 0.0f;
    rw[8] = 0.0f;
    rw[9] = 0.0f;
    rw[10] = 1.0f;
    rw[12] = x;
    rw[13] = y;
    rw[14] = z;
    RwMatrixUpdate_8260c0(rw);
}
// 0x5600f0
void CSimpleTransform::UpdateMatrix(CMatrix* m) {
    m->SetTranslate(x, y, z);
    m->SetRotateZOnly(heading);
}

// 0x55f9b0
CStatic_d55f9b0::~CStatic_d55f9b0() {
    char* matrices = (char*)this;
    for (int offset = 0x1a4; offset >= 0; offset -= 0x54)
        ((CMatrix*)(matrices + offset))->Func_5b1130();
}
