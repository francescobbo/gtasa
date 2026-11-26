#include "StaticObjects.h"
// units.txt row 0x5596f8-0x5601a0 (exe bring-up). Matrix link list and simple transforms.
// Placeholder names wherever no evidence names them; fields by offset.

#include "Placeable.h"
#include "BaseModelInfo.h"
#include "Rect.h"
#include "Matrix.h"
#include <math.h>
#include <stdlib.h>

extern unsigned short gScanCode_c100c0; // 0xc100c0
void ClearScanCodes_57c660();           // 0x57c660
extern char* gModelInfos_55[20000];  // 0xb12818
extern float* gTmpMatrixA_bffbf0;       // 0xbffbf0
void RwMatrixUpdate_560(float* m);      // 0x8260c0
void Func_8225d0(CVector* out, CVector* in, float* rw); // 0x8225d0
void* Func_822570(CVector* out, CVector* in, float* rw); // 0x822570
struct CPedIntelligence_55e { char* Func_61d520(); }; // 0x61d520 (a task; +0xe its type byte)
struct CColPoint_55 { char data[0x2c]; CColPoint_55() {} }; // name ours; 0x2c bytes, empty ctor (guard 0xc015a8)
struct CSurfaceInfos_55 { float Func_5772f0(void* colPoint); }; // 0x5772f0
extern CSurfaceInfos_55 gSurfaceInfos_c0c750; // 0xc0c750
class CUnk_422467;
CUnk_422467* Func_425790(CUnk_422467* p0); // 0x425790
extern float gTimeStep_c0fd50; // 0xc0fd50
extern float gF_940030;        // 0x940030 per-step damping base of 0x55e970
extern char g_c100b4;          // 0xc100b4
void Func_4074a0();            // 0x4074a0 bumps the scan code (the same as 0x55e910's inline code)
extern float gF_94002c;        // 0x94002c (2.0: field_9c factor of 0x55ee80)
void Func_552fc0(float step);  // 0x552fc0 (time step back, at least 1e-5)
extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
extern char gSectors_55c[];       // 0xc103f0 120 x 120 sectors of 8 bytes (buildings, dummies)
extern char gRepeatSectors_55c[]; // 0xc2c5f0 16 x 16 sectors of 12 bytes (vehicles, peds, objects)
extern char g_c100ba;             // 0xc100ba
extern float gF_940050;           // 0x940050 (150.0)
extern float gF_940054;           // 0x940054 (1.0)
extern float gF_940058;           // 0x940058 (0.02, move speed squared)
extern float gF_94005c;           // 0x94005c (0.01, turn speed squared)
float DotProduct_55c(CVector* a, CVector* b);            // 0x410150
CVector* Func_4102e0(CVector* out, CVector* v, float f); // 0x4102e0 out = v / f
char* Func_560ee0(int player);                           // 0x560ee0
struct CSurfaceInfos_55c { int Func_576d40(int surface); }; // 0x576d40
extern float gF_9400cc;           // 0x9400cc (4.0)
extern float gF_9400d0;           // 0x9400d0 (0.2)
extern unsigned short gModel_93fe1c, gModel_93fdd0, gModel_93fdd4; // 0x93fe1c 0x93fdd0 0x93fdd4 (model ids)
extern char g_9e0c8e;             // 0x9e0c8e
bool Func_46f6c0(CEntity* e);     // 0x46f6c0
void Func_738a10(CEntity* e, float f); // 0x738a10
void Func_739910(CEntity* e, float f, CVector speed, CVector point, int a); // 0x739910
void Func_45d0c0(CVector pos, int a);  // 0x45d0c0
void Func_572cd0(unsigned short stat, float v); // 0x572cd0
void* Func_560da0(int i, bool b); // 0x560da0
struct CFx_b125e0 { void Func_4a7570(CVector* pos); }; // 0x4a7570
extern CFx_b125e0 gObj_b125e0;    // 0xb125e0
struct CAudioCollisions_559 {
    void Func_512fb0(CEntity* a, CEntity* b, unsigned char surfA, unsigned char surfB, void* colPoint,
                     CVector* normal, float impulse, float volume, bool x, bool y); // 0x512fb0
};
extern CAudioCollisions_559 gObj_93c998; // 0x93c998
extern char gArr_c100d0_559[];         // 0xc100d0 player infos (0x190 each)
extern unsigned char gField_c100bc_559; // 0xc100bc current player
static inline int gScanIdx_559() { return gField_c100bc_559; }


// bumps the scan code (0x57c660 clears every entity's when it wraps)
static inline void NextScanCode_55() {
    if (gScanCode_c100c0 < 0xffff)
        gScanCode_c100c0++;
    else {
        ClearScanCodes_57c660();
        gScanCode_c100c0 = 1;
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
    v = *e->Func_553ca0(&out, r);
    if ((e->field_40 & 0x4000000) && (e->m_typeStatus & 7) == 2 && surf == 0x41) {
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
    if (!(e->field_40 & 0x20))
        return 1.0f / (k / (mf * e->field_90) + 1.0f / (e->field_8c * mf));
    return 1.0f / (k / (mf * e->field_90));
}
static inline void StatHit_559() {
    *(int*)(gArr_c100d0_559 + gScanIdx_559() * 0x190 + 0x140) += 2;
    Func_572cd0(0x7d, (float)(rand() % 30 + 30));
}

// the collision response between this and other at colPoint; a / b get the two impulses
// 0x559700
bool CPhysical::Func_559700(CEntity* otherE, void* cp, float* a, float* b) {
    CPhysical* other = (CPhysical*)otherE;
    unsigned char* ucp = (unsigned char*)cp;
    float mfOther = 1.0f, mfThis;
    char lockOther = 0, f3d = 0, f2a = 0;
    unsigned of40 = other->field_40;
    if ((of40 & 0x10) && !(field_40 & 0x20)) {
        mfThis = 10.0f;
        if ((other->m_typeStatus & 7) == 3 && *(CPhysical**)&((CPed*)other)->field_568 == this)
            f3d = 1;
    } else
        mfThis = (field_40 & 1) ? 2.0f : 1.0f;
    if (field_40 & 0x10) {
        if ((m_typeStatus & 7) == 3 && ((CPed*)this)->Func_5fb9a0() && (other->m_typeStatus & 7) == 2
            && (other->m_status == 4 || other->m_status == 5 || (m_flags & 0x1000))) {
            float d = (float)(other->field_8c - 2000.0);
            if (!(0.0f <= d))
                d = 0.0f;
            mfOther = (float)(1.0 / (d * 0.0002 + 1.0));
        } else if (!(other->field_40 & 0x20))
            mfOther = 10.0f;
        if ((m_typeStatus & 7) == 3 && *(CPhysical**)&((CPed*)this)->field_568 == other) {
            lockOther = 1;
            mfOther = 10.0f;
        }
    } else {
        char* towed = *(char**)((char*)this + 0x4c8);
        if ((m_typeStatus & 7) == 2 && towed)
            mfOther = (*(float*)(towed + 0x8c) + field_8c) / field_8c;
        else if (of40 & 1)
            mfOther = 2.0f;
    }
    of40 = other->field_40;
    if (((of40 & 4) && !(of40 & 8)) || (other->field_fc && !(of40 & 0x40))) {
        f2a = 1;
        lockOther = 0;
    }
    CVector comThis, comOther;
    Func_5b3260(&comThis, m_matrix, (CVector*)&field_a4);
    Func_5b3260(&comOther, other->m_matrix, (CVector*)&other->field_a4);
    CVector zero = {0.0f, 0.0f, 0.0f};
    if (field_40 & 0x40)
        comThis = zero;
    if (other->field_40 & 0x40)
        comOther = zero;
    unsigned char tt = m_typeStatus & 7;
    if ((tt == 2 && (other->m_typeStatus & 7) == 4 && (*(unsigned*)((char*)other + 0x140) & 0x100))
        || ((other->m_typeStatus & 7) == 2 && tt == 4 && (*(unsigned*)((char*)this + 0x140) & 0x100)))
        CpNormal_559(cp)->z = 0.0f;

    if (((other->m_flags & 4) || (other->m_flags & 0x40000)) && !f2a) {
        // other is fixed
        char* info = *(char**)((char*)other + 0x160);
        if (field_40 & 0x10) {
            float vn = DotN_559(*(CVector*)m_moveSpeed, cp);
            if (vn < 0.0f) {
                if ((other->m_typeStatus & 7) != 4) {
                    if (other->field_40 & 4)
                        return Func_5544e0(other, cp, a);
                    other->Vfunc4(0);
                } else {
                    float imp = -vn * field_8c;
                    *a = imp;
                    *b = imp;
                    if ((other->field_40 & 4) || !(*(float*)(info + 0x14) < 9999.0f) || !(*(float*)(info + 0x14) < *a))
                        return Func_5544e0(other, cp, a);
                    if (Func_46f6c0(other))
                        Func_739910(other, *a, *(CVector*)m_moveSpeed, *(CVector*)cp, 0);
                    else if (!(other->field_40 & 4)) {
                        other->Vfunc4(0);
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
                    if (other->field_40 & 4)
                        return Func_5544e0(other, cp, a);
                    other->Vfunc4(0);
                    StatHit_559();
                } else {
                    CVector d = {r.x - comThis.x, r.y - comThis.y, r.z - comThis.z};
                    CVector c;
                    float k = CrossProduct_5b3220(&c, &d, CpNormal_559(cp))->MagnitudeSqr() / field_90;
                    float eff = 1.0f / (k + 1.0f / field_8c);
                    if ((m_flags >> 12) & 1)
                        *a = (float)(vn * -1.0) * eff;
                    else
                        *a = -((1.0f + field_9c) * vn * eff);
                    *b = *a;
                    float mult = 1.0f;
                    if ((m_typeStatus & 7) == 2 && *(int*)((char*)this + 0x594) == 9)
                        mult = 3.0f;
                    if (((char*)other)[0x144] && 20.0 < *a * mult) {
                        ((CObject*)other)->Func_5b7ee0(*a * mult, cp, CpNormal_559(cp), this, 0x37);
                        if (!(other->m_flags & 1)) {
                            if (!(field_40 & 4)) {
                                CVector f = Scale_559(cp, *a), q;
                                Func_553b20(*Func_4102e0(&q, &f, *(float*)(info + 0x18) + *(float*)(info + 0x18)), r, true);
                            }
                            gObj_93c998.Func_512fb0(this, other, ucp[0x20], ucp[0x23], cp, CpNormal_559(cp),
                                                    (*a / eff + *a / eff) * *(float*)(info + 0x18), 1.0f, false, false);
                            return false;
                        }
                    }
                    float i14 = *(float*)(info + 0x14);
                    if ((other->field_40 & 4) || !(i14 < 9999.0f)
                        || (!(i14 < *a) && !(((m_flags >> 4) & 1) && ((m_flags >> 12) & 1)))) {
                        if (Func_46f6c0(other))
                            Func_738a10(other, *a);
                        return Func_5544e0(other, cp, a);
                    }
                    if (Func_46f6c0(other))
                        Func_739910(other, *a, *(CVector*)m_moveSpeed, *(CVector*)cp, 0);
                    else
                        other->Vfunc4(0);
                    unsigned mi = (unsigned)other->m_modelIndex;
                    CVector* op = other->m_matrix ? &other->m_matrix->pos : (CVector*)&other->m_placement;
                    bool set40 = false;
                    if (mi == gModel_93fe1c && !(*(unsigned char*)((char*)other + 0x140) & 0x40)) {
                        gObj_b125e0.Func_4a7570(op);
                        set40 = true;
                    } else if ((mi == gModel_93fdd0 || mi == gModel_93fdd4) && !(*(unsigned char*)((char*)other + 0x140) & 0x40)) {
                        int rr = rand();
                        Func_45d0c0(*op, rr % 100);
                        set40 = true;
                    } else if ((other->m_typeStatus & 7) == 4 && info[0x1f] == 0)
                        set40 = true;
                    if (set40)
                        *(unsigned*)((char*)other + 0x140) |= 0x40;
                    if (!(field_40 & 4) && 200.0 < *(float*)(info + 0x14)) {
                        CVector n2 = Scale_559(cp, gF_9400d0);
                        float imp = *a;
                        CVector f = {imp * n2.x, n2.y * imp, imp * n2.z};
                        Func_553b20(f, r, true);
                    }
                }
            }
        }
        if ((other->m_flags & 4) || (other->m_flags & 0x40000))
            return false;
        if (!(other->field_40 & 4))
            other->AddToMovingList();
    }

    unsigned tf40 = field_40;
    CVector* n = CpNormal_559(cp);
    if ((tf40 >> 4) & 1) {
        of40 = other->field_40;
        if (of40 & 0x10) {
            // neither turns
            bool both = false;
            float uA = DotN_559(*(CVector*)m_moveSpeed, cp), uB = DotN_559(*(CVector*)other->m_moveSpeed, cp);
            float mA = field_8c, mB = other->field_8c, v;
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
            float e = (float)((other->field_9c + field_9c) * 0.5);
            float vA = ((m_flags >> 12) & 1) ? v : v - e * (uA - v);
            *a = (vA - uA) * mA;
            CVector fA = Scale_559(cp, *a);
            if (!(field_40 & 4) && !(field_40 & 0x2000)) {
                Func_5539e0(fA);
                gObj_93c998.Func_512fb0(this, other, ucp[0x20], ucp[0x23], cp, n, *a / mA, 1.0f, false, false);
            }
            if (both) {
                float vB = ((other->m_flags >> 12) & 1) ? v : v - (uB - v) * e;
                *b = -(mB * (vB - uB));
                CVector fB = Scale_559(cp, -*b);
                if (!(other->field_40 & 4) && !(other->field_40 & 0x2000)) {
                    if ((other->m_flags >> 5) & 1)
                        other->Func_5593d0();
                    other->Func_5539e0(fB);
                    gObj_93c998.Func_512fb0(other, this, ucp[0x23], ucp[0x20], cp, n, *b / mB, 1.0f, false, false);
                }
            }
            return true;
        }
        // this doesn't turn, other does
        CVector rB = {((float*)cp)[0] - other->m_matrix->pos.x, ((float*)cp)[1] - other->m_matrix->pos.y,
                      ((float*)cp)[2] - other->m_matrix->pos.z};
        CVector vB = SpeedAt_559(other, rB, ucp[0x23]);
        float uA = DotN_559(*(CVector*)m_moveSpeed, cp), uB = DotN_559(vB, cp);
        float mA = field_8c * mfThis;
        CVector dB = {rB.x - comOther.x, rB.y - comOther.y, rB.z - comOther.z};
        float mB = EffMass_559(other, dB, cp, mfOther);
        float v = f2a ? uB : (mA * uA + uB * mB) / (mA + mB);
        if (!(uA - v < 0.0f))
            return false;
        float e = (float)((other->field_9c + field_9c) * 0.5);
        float vA = ((m_flags >> 12) & 1) ? v : v - e * (uA - v);
        float vB2 = ((other->m_flags >> 12) & 1) ? v : v - (uB - v) * e;
        *a = mA * (vA - uA);
        *b = -(mB * (vB2 - uB));
        CVector fA = Scale_559(cp, *a / mfThis);
        CVector fB = Scale_559(cp, -(*b / mfOther));
        if (!(field_40 & 4)) {
            if (fA.z < 0.0f)
                fA.z = 0.0f;
            if (lockOther) {
                fA.x = (float)(fA.x * 2.0);
                fA.y = (float)(2.0 * fA.y);
            }
            Func_5539e0(fA);
        }
        if (!(other->field_40 & 4) && !lockOther) {
            if ((other->m_flags >> 5) & 1)
                other->Func_5593d0();
            other->Func_553b20(fB, rB, true);
        }
        gObj_93c998.Func_512fb0(this, other, ucp[0x20], ucp[0x23], cp, n, *a / mA, 1.0f, false, false);
        gObj_93c998.Func_512fb0(other, this, ucp[0x23], ucp[0x20], cp, n, *b / mB, 1.0f, false, false);
        return true;
    }

    CVector rA = {((float*)cp)[0] - m_matrix->pos.x, ((float*)cp)[1] - m_matrix->pos.y, ((float*)cp)[2] - m_matrix->pos.z};
    if (!(other->field_40 & 0x10)) {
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
        float e = (float)((other->field_9c + field_9c) * 0.5);
        float vA2 = ((m_flags >> 12) & 1) ? v : v - e * (uA - v);
        float vB2 = ((other->m_flags >> 12) & 1) ? v : v - (uB - v) * e;
        *a = mA * (vA2 - uA);
        *b = -((vB2 - uB) * mB);
        CVector fA = Scale_559(cp, *a / mfThis);
        CVector fB = Scale_559(cp, -*b / mfOther);
        CVector pA = rA, pB = rB;
        if ((m_typeStatus & 7) == 2 && !((m_flags >> 12) & 1) && !(field_40 & 4)) {
            if (n->z < 0.7f)
                fA.z = (float)(fA.z * 0.3);
            if (m_status == 0) {
                pA.x = (float)(pA.x * 0.8);
                pA.y = (float)(pA.y * 0.8);
                pA.z = (float)(pA.z * 0.8);
            }
            if (g_c100ba) {
                CVector t = {(float)(fA.x * -0.3), (float)(fA.y * -0.3), (float)(-0.3 * fA.z)};
                Func_554180(t, pA);
            }
        }
        if ((other->m_typeStatus & 7) == 2 && !((other->m_flags >> 12) & 1) && !(other->field_40 & 4)) {
            if (n->z * -1.0 < 0.7)
                fB.z = (float)(fB.z * 0.3);
            if (other->m_status == 0) {
                pB.x = (float)(pB.x * 0.8);
                pB.y = (float)(pB.y * 0.8);
                pB.z = (float)(0.8 * pB.z);
            }
            if (g_c100ba) {
                CVector t = {(float)(fB.x * -0.3), (float)(fB.y * -0.3), (float)(-0.3 * fB.z)};
                other->Func_554180(t, pB);
            }
        }
        if (g_9e0c8e) {
            if ((CPhysical*)Func_560da0(-1, false) == this && (other->m_typeStatus & 7) == 2 && ((char*)other)[0x4a4] != 2)
                other->field_40 &= ~2u;
            if ((CPhysical*)Func_560da0(-1, false) == other && (m_typeStatus & 7) == 2 && ((char*)this)[0x4a4] != 2)
                field_40 &= ~2u;
        }
        if (!(field_40 & 4))
            Func_553b20(fA, pA, true);
        if (!(other->field_40 & 4)) {
            if ((other->m_flags >> 5) & 1)
                other->Func_5593d0();
            other->Func_553b20(fB, pB, true);
        }
        gObj_93c998.Func_512fb0(this, other, ucp[0x20], ucp[0x23], cp, n, *a / mA, 1.0f, false, false);
        gObj_93c998.Func_512fb0(other, this, ucp[0x23], ucp[0x20], cp, n, *b / mB, 1.0f, false, false);
        return true;
    }
    // this turns, other doesn't
    CVector vA = SpeedAt_559(this, rA, ucp[0x20]);
    float uA = DotN_559(vA, cp), uB = DotN_559(*(CVector*)other->m_moveSpeed, cp);
    CVector dA = {rA.x - comThis.x, rA.y - comThis.y, rA.z - comThis.z};
    float mA = EffMass_559(this, dA, cp, mfThis);
    float mB = other->field_8c * mfOther;
    float v = (uB * mB + uA * mA) / (mB + mA);
    if (!(uA - v < 0.0f))
        return false;
    float e = (float)((other->field_9c + field_9c) * 0.5);
    float vA2 = ((m_flags >> 12) & 1) ? v : v - e * (uA - v);
    float vB2 = ((other->m_flags >> 12) & 1) ? v : v - (uB - v) * e;
    *a = (vA2 - uA) * mA;
    *b = -((vB2 - uB) * mB);
    CVector fA = Scale_559(cp, *a / mfThis);
    CVector fB = Scale_559(cp, -*b / mfOther);
    if (!(field_40 & 4) && !f3d) {
        if (fA.z < 0.0f)
            fA.z = 0.0f;
        Func_553b20(fA, rA, true);
    }
    if (!(other->field_40 & 4)) {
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
            other->Func_5593d0();
        other->Func_5539e0(fB);
    }
    gObj_93c998.Func_512fb0(this, other, ucp[0x20], ucp[0x23], cp, n, *a / mA, 1.0f, false, false);
    gObj_93c998.Func_512fb0(other, this, ucp[0x23], ucp[0x20], cp, n, *b / mB, 1.0f, false, false);
    return true;
}

// one col point loop of 0x55de60
static inline void CollideAll_55(CPhysical* self, CEntity* e, CColPoint_55* pts, int n, bool apply,
                                 float* a, float* b) {
    for (int i = 0; i < n; i++) {
        CColPoint_55* cp = &pts[i];
        if (self->Func_559700(e, cp, a, b)) {
            self->Func_5538b0(*a, e, cp, 1.0f);
            ((CPhysical*)e)->Func_5538b0(*b, self, cp, -1.0f);
            if (apply) {
                float f = gSurfaceInfos_c0c750.Func_5772f0(cp) / n;
                if (self->Func_5568e0(e, f, cp)) {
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
    return (float)(1.0 / (cross.MagnitudeSqrInline() / (scale * body->field_90)
                       + 1.0 / (body->field_8c * scale)));
}

static void ContactSound_55b(CPhysical* first, CPhysical* second, void* contact, bool reverse, float speed) {
    unsigned char* surface = static_cast<unsigned char*>(contact);
    gObj_93c998.Func_512fb0(first, second, surface[reverse ? 0x23 : 0x20], surface[reverse ? 0x20 : 0x23],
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
            body->Func_554180(-0.3f * force, offset);
    }
}

// 0x55b230
bool CPhysical::Func_55b230(CEntity* entity, void* contact, float* a, float* b) {
    CPhysical* other = static_cast<CPhysical*>(entity);
    unsigned char* surfaces = static_cast<unsigned char*>(contact);
    bool linearA = (field_40 & 0x10) != 0;
    bool linearB = (other->field_40 & 0x10) != 0;
    bool fixedB = (other->field_40 & 4) && !(other->field_40 & 8);
    float factorA = (field_40 & 1) ? 2.0f : 1.0f;
    float factorB = (other->field_40 & 1) ? 2.0f : 1.0f;
    bool onA = false, onB = false;
    if (linearB && !(field_40 & 0x60)) {
        factorA = 10.0f;
        onA = reinterpret_cast<CPed*>(other)->field_568 == (int)this;
    }
    if (linearA && !(other->field_40 & 0x60)) {
        factorB = 10.0f;
        if ((m_typeStatus & 7) == 3) {
            CPed* ped = reinterpret_cast<CPed*>(this);
            onB = ped->field_568 == (int)other;
            if (ped->Func_5fb9a0() && (other->m_typeStatus & 7) == 2 &&
                (other->m_status == 4 || other->m_status == 5 || (m_flags & 0x1000))) {
                double excess = other->field_8c - 2000.0;
                factorB = (float)(1.0 / ((excess > 0.0 ? excess : 0.0) * (double)0.0002f + 1.0));
            }
        }
    }
    if (fixedB)
        onB = false;

    CVector offsetA = *static_cast<CVector*>(contact) - m_matrix->pos;
    CVector centreA = {0.0f, 0.0f, 0.0f}, centreB = centreA;
    if (!(field_40 & 0x40))
        Func_5b3260(&centreA, m_matrix, reinterpret_cast<CVector*>(&field_a4));
    if (!(other->field_40 & 0x40))
        Func_5b3260(&centreB, other->m_matrix, reinterpret_cast<CVector*>(&other->field_a4));
    if ((other->m_flags & 0x40004) && !fixedB) {
        if (linearA)
            return Func_5547c0(other, contact, a);
        CVector speed = *Func_553ca0(&speed, offsetA);
        float normalSpeed = DotN_559(speed, contact);
        if (normalSpeed < 0.0f) {
            if ((other->m_typeStatus & 7) == 4) {
                float mass = ContactMass_55b(this, offsetA - centreA, contact, 1.0f);
                *a = (m_flags & 0x1000) ? -normalSpeed * mass : -(1.0f + field_9c) * normalSpeed * mass;
                *b = *a;
                if (reinterpret_cast<char*>(other)[0x144] && *a > 20.0f) {
                    reinterpret_cast<CObject*>(other)->Func_5b7ee0(*a, contact, CpNormal_559(contact), this, 0x37);
                    if (!(other->m_flags & 1)) {
                        if (!(field_40 & 4))
                            Func_553b20(Scale_559(contact, *a * 0.2f), offsetA, true);
                        ContactSound_55b(this, other, contact, false, 0.2f * *a / mass);
                        return false;
                    }
                }
                char* info = *reinterpret_cast<char**>(reinterpret_cast<char*>(other) + 0x160);
                if ((*a <= *reinterpret_cast<float*>(info + 0x14) && !(m_flags & 0x10)) ||
                    (other->field_40 & 4)) {
                    if (Func_46f6c0(other))
                        Func_738a10(other, *a);
                    CVector force = Scale_559(contact, *a);
                    bool vehicle = (m_typeStatus & 7) == 2;
                    if (vehicle && CpNormal_559(contact)->z < 0.7f)
                        force.z *= 0.3f;
                    if (!(field_40 & 4))
                        Func_553b20(force, offsetA, !(vehicle && g_c100ba));
                    ContactSound_55b(this, other, contact, false, *a / mass);
                    return true;
                }
                if (Func_46f6c0(other))
                    Func_739910(other, *a, *reinterpret_cast<CVector*>(m_moveSpeed),
                                 *static_cast<CVector*>(contact), 0);
                else if (!(other->field_40 & 4))
                    other->Vfunc4(0);
                unsigned model = other->m_modelIndex;
                unsigned& objFlags = *reinterpret_cast<unsigned*>(reinterpret_cast<char*>(other) + 0x140);
                if (model == gModel_93fe1c && !(objFlags & 0x40)) {
                    gObj_b125e0.Func_4a7570(other->GetPosition());
                    objFlags |= 0x40;
                } else if ((model == gModel_93fdd0 || model == gModel_93fdd4) && !(objFlags & 0x40)) {
                    int count = rand() % 100;
                    Func_45d0c0(*other->GetPosition(), count);
                    objFlags |= 0x40;
                } else if (!reinterpret_cast<CBaseModelInfo*>(gModelInfos_55[model])->Vfunc1()) {
                    objFlags |= 0x40;
                }
            } else if (!(other->field_40 & 4)) {
                other->Vfunc4(0);
                StatHit_559();
            }
        }
        if (other->m_flags & 0x40004)
            return false;
        if (!(other->field_40 & 4))
            other->AddToMovingList();
    }

    CVector speedA = linearA ? *reinterpret_cast<CVector*>(m_moveSpeed)
                            : SpeedAt_559(this, offsetA, surfaces[0x20]);
    float uA = DotN_559(speedA, contact);
    float restitution = (float)((field_9c + other->field_9c) * 0.5);
    if (linearA && linearB) {
        float uB = DotN_559(*reinterpret_cast<CVector*>(other->m_moveSpeed), contact);
        bool both = reinterpret_cast<CPed*>(this)->m_pedState == 0xb;
        float massA = field_8c, massB = other->field_8c;
        float shared = both ? (uA * (massA + massA) + massB * uB) / (massB + massA + massA)
                            : (uB < 0.0f ? uB : 0.0f);
        if (!(uA - shared < 0.0f))
            return false;
        float vA = (m_flags & 0x1000) ? shared : shared - restitution * (uA - shared);
        *a = (vA - uA) * massA;
        if (!(field_40 & 4))
            Func_5539e0(Scale_559(contact, *a));
        ContactSound_55b(this, other, contact, false, *a / massA);
        if (both && uB - shared < 0.0f) {
            float vB = (other->m_flags & 0x1000) ? shared : shared - restitution * (uB - shared);
            *b = -((vB - uB) * massB);
            if (!(other->field_40 & 4))
                other->Func_5539e0(Scale_559(contact, -*b));
            ContactSound_55b(other, this, contact, true, *b / massB);
        }
        return true;
    }

    CVector offsetB = *static_cast<CVector*>(contact) - other->m_matrix->pos;
    CVector speedB = linearB ? *reinterpret_cast<CVector*>(other->m_moveSpeed)
                            : SpeedAt_559(other, offsetB, surfaces[0x23]);
    float uB = DotN_559(speedB, contact);
    float massA = linearA ? field_8c * factorA : ContactMass_55b(this, offsetA - centreA, contact, factorA);
    float massB = linearB ? other->field_8c * factorB : ContactMass_55b(other, offsetB - centreB, contact, factorB);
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
        if (!(field_40 & 4)) {
            if (forceA.z < 0.0f) forceA.z = 0.0f;
            if (onB) {
                forceA.x *= 2.0f;
                forceA.y *= 2.0f;
            }
            Func_5539e0(forceA);
        }
        if (!(other->field_40 & 4) && !onB)
            other->Func_553b20(forceB, offsetB, true);
    } else if (linearB) {
        if (!(field_40 & 4) && !onA) {
            if (forceA.z < 0.0f) forceA.z = 0.0f;
            Func_553b20(forceA, offsetA, true);
        }
        if (!(other->field_40 & 4)) {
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
            other->Func_5539e0(forceB);
        }
    } else {
        float normalZ = CpNormal_559(contact)->z;
        ScaleVehicleContact_55b(this, forceA, offsetA, normalZ, (double)0.7f);
        ScaleVehicleContact_55b(other, forceB, offsetB, -normalZ, (double)0.7f);
        if (!(field_40 & 4))
            Func_553b20(forceA, offsetA, true);
        if (!(other->field_40 & 4)) {
            if (other->m_flags & 0x20)
                other->Func_5593d0();
            other->Func_553b20(forceB, offsetB, true);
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
            if (self->Func_559700(e, cp, a, b)) {
                if (*maxA < *a)
                    *maxA = *a;
                if (*maxB < *b)
                    *maxB = *b;
                self->Func_5538b0(*a, e, cp, 1.0f);
                ((CPhysical*)e)->Func_5538b0(*b, self, cp, -1.0f);
                float f = ((CSurfaceInfos_55*)&gSurfaceInfos_c0c750)->Func_5772f0(cp) / n;
                if ((self->m_typeStatus & 7) == 2 && (e->m_typeStatus & 7) == 2
                    && (gF_940058 < ((CVector*)self->m_moveSpeed)->MagnitudeSqr()
                        || gF_94005c < ((CVector*)self->field_50)->MagnitudeSqr()))
                    f = gF_940054 * *a * f;
                if (e->Func_468240()) {
                    if (self->Func_5563b0(f, cp))
                        self->m_flags |= 8;
                } else if (self->Func_5568e0(e, f, cp)) {
                    self->m_flags |= 8;
                    e->m_flags |= 8;
                }
            }
        } else {
            (*count)++;
            self->Func_55b230(e, cp, a, b);
            if (InRange13to16_55c(cp[0x24]))
                ((CPhysical*)e)->Func_5538b0(*b, self, cp, -1.0f);
        }
    }
}

// an object hit by a vehicle: crushed (0x5b7ee0, 50) when the vehicle is above the object's box top
static inline void HitObjectFromAbove_55c(CEntity* obj, CEntity* veh, char* cp) {
    CMatrix inv;
    inv.m_attached = 0;
    inv.m_ownsAttached = 0;
    float* box = *(float**)(gModelInfos_55[obj->m_modelIndex] + 0x14);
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
    ((CObject*)obj)->Func_5b7ee0(50.0f, cp, cp + 0x10, veh, 0x32);
    inv.Func_5b1130();
}

// collision of this against the entity lists of sector (x, y) and its repeat sector
// 0x55c9d0
bool CPhysical::Func_55c9d0(int x, int y) {
    static CColPoint_55 colPoints[32]; // 0xc00aa0
    char* cps = (char*)colPoints;
    float a = -1.0f, b = -1.0f;
    char D = 0, f19 = 0, f2a = 0, E = 0;
    float radius = *(float*)(*(char**)(gModelInfos_55[m_modelIndex] + 0x14) + 0x24);
    int list = 4;
    bool result = false;
    CVector centre;
    Func_543d50(&centre);
    int cx = x > 0 ? x : 0;
    if (cx >= 0x77)
        cx = 0x77;
    int cy = y > 0 ? y : 0;
    if (cy >= 0x77)
        cy = 0x77;
    char* sector = gSectors_55c + (cx + cy * 120) * 8;
    char* rsector = gRepeatSectors_55c + ((y & 15) * 16 + (x & 15)) * 12;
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
            if (!(e->m_flags & 1) || e == this || *(unsigned short*)&e->field_2c == gScanCode_c100c0)
                continue;
            CPhysical* pe = (CPhysical*)e;
            if (!e->Func_544060(&centre, radius)) {
                if (*(CEntity**)&field_128 == e && *(CEntity**)&field_fc != e)
                    field_128 = 0;
                unsigned char t = e->m_typeStatus & 7;
                if (t > 1 && t < 5 && *(CPhysical**)&pe->field_128 == this && *(CPhysical**)&pe->field_fc != this)
                    pe->field_128 = 0;
                continue;
            }
            field_40 &= ~0x1000u;
            unsigned f40 = field_40;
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
                else if ((v = *(char**)&field_fc) != 0 && (v[0x36] & 7) > 1 && (v[0x36] & 7) < 5
                         && (*(unsigned char*)(v + 0x40) & 4))
                    D = 1;
                else if (*(CEntity**)&field_128 == e)
                    D = 1;
                else if ((f40 & 0x80) && !(f40 & 2))
                    D = 1;
                else if ((f40 & 0x1000000) && m_status != 0 && m_status != 8 && e->Func_5426b0())
                    D = 1;
            } else
                Vfunc15((int)e, 0, (int)&D, (int)&f19, (int)&f2a, (int)&E);

            if (!(m_flags & 1) || f19 || D) {
                *(unsigned short*)&e->field_2c = gScanCode_c100c0;
                if (!D) {
                    int n = Vfunc22((int)e, (int)cps);
                    if ((field_40 & 0x10000) && !f19 && n > 0)
                        return true;
                    if (n == 0 && *(CEntity**)&field_128 == e && (CPhysical*)Func_560ee0(-1) == this)
                        field_128 = 0;
                }
                continue;
            }

            if ((e->m_typeStatus & 7) == 1 || (pe->field_40 & 8) || f2a) {
                // against a building / fixed entity: only this moves
                *(unsigned short*)&e->field_2c = gScanCode_c100c0;
                int n = Vfunc22((int)e, (int)cps);
                if (n <= 0)
                    continue;
                float maxA = 0.0f;
                CVector move = {0.0f, 0.0f, 0.0f}, turn = {0.0f, 0.0f, 0.0f};
                unsigned char hits = 0;
                char* cp = cps;
                if ((m_flags >> 3) & 1) {
                    for (int i = n; i; i--, cp += 0x2c) {
                        if (!E && !InRange13to16_55c(cp[0x21])) {
                            if (Func_555cd0(e, cp, &a, &move, &turn)) {
                                hits++;
                                if (maxA < a)
                                    maxA = a;
                                if (!((m_typeStatus & 7) == 2 && *(int*)((char*)this + 0x590) == 5 && cp[0x23] == 0x2b))
                                    Func_5538b0(a, e, cp, 1.0f);
                            }
                        } else
                            Func_5547c0(e, cp, &a);
                    }
                } else {
                    for (int i = n; i; i--, cp += 0x2c) {
                        float f;
                        if (!E && !InRange13to16_55c(cp[0x21])) {
                            if (!Func_555cd0(e, cp, &a, &move, &turn))
                                continue;
                            hits++;
                            if (maxA < a)
                                maxA = a;
                            f = gSurfaceInfos_c0c750.Func_5772f0(cp) / n;
                            if ((m_typeStatus & 7) == 2) {
                                if (*(int*)((char*)this + 0x590) == 5 && cp[0x23] == 0x2b)
                                    f = 0.0f;
                                else
                                    Func_5538b0(a, e, cp, 1.0f);
                                if (m_modelIndex == 0x1b9)
                                    f = f * 0.2f;
                                else if (*(int*)((char*)this + 0x590) == 5) {
                                    if (!(0.6f < *(float*)(cp + 0x18)))
                                        f = 0.0f;
                                    else if (((CSurfaceInfos_55c*)&gSurfaceInfos_c0c750)->Func_576d40((unsigned char)cp[0x23]) == 3
                                             || ((CSurfaceInfos_55c*)&gSurfaceInfos_c0c750)->Func_576d40((unsigned char)cp[0x23]) == 4)
                                        f = f * 3.0f;
                                } else if (*(int*)((char*)this + 0x594) != 6) {
                                    unsigned char st = m_status;
                                    if (st == 5)
                                        f = f * 3.0f;
                                    else if (0.3f < m_matrix->at.z && !(gF_940058 <= ((CVector*)m_moveSpeed)->MagnitudeSqr())
                                             && !(gF_94005c <= ((CVector*)field_50)->MagnitudeSqr()))
                                        f = 0.0f;
                                    else if (st == 4 || DotProduct_55c((CVector*)(cp + 0x10), &m_matrix->at) < 0.707f)
                                        f = gF_940050 * a / field_8c * f;
                                }
                                if ((m_typeStatus & 7) == 2 && *(int*)((char*)this + 0x594) == 6)
                                    f = f + f;
                            } else {
                                f = gF_940050 * a * f;
                                Func_5538b0(a, e, cp, 1.0f);
                            }
                        } else {
                            if (!Func_5547c0(e, cp, &a) || (cp[0x20] == 0x3c && cp[0x23] == 0x3c))
                                continue;
                            f = gSurfaceInfos_c0c750.Func_5772f0(cp);
                        }
                        if (Func_5563b0(f, cp))
                            m_flags |= 8;
                    }
                }
                if (hits == 0)
                    continue;
                float inv = 1.0f / hits;
                m_moveSpeed[0] += move.x * inv;
                m_moveSpeed[1] += move.y * inv;
                m_moveSpeed[2] += move.z * inv;
                field_50[0] += turn.x * inv;
                field_50[1] += turn.y * inv;
                field_50[2] += turn.z * inv;
                if (!g_c100ba && m_status == 0 && (m_typeStatus & 7) == 2 && 0.2f < fabsf(m_moveSpeed[0])
                    && 0.2f < fabsf(m_moveSpeed[1]) && !(field_40 & 0x100)) {
                    float fn = (float)n;
                    field_50[3] -= move.x * 0.3f / fn;
                    field_50[4] -= move.y * 0.3f / fn;
                    CVector tt = {turn.x * -0.3f, turn.y * -0.3f, turn.z * -0.3f};
                    CVector q;
                    CVector* p = Func_4102e0(&q, &tt, fn);
                    field_50[6] += p->x;
                    field_50[7] += p->y;
                    field_50[8] += p->z;
                }
                if ((e->m_typeStatus & 7) == 4 && ((char*)e)[0x144] && 20.0f < maxA)
                    ((CObject*)e)->Func_5b7ee0(maxA, cps, cps + 0x10, this, 0x37);
                if (!g_c100b4)
                    return true;
                result = true;
                continue;
            }

            // both move
            *(unsigned short*)&e->field_2c = gScanCode_c100c0;
            int n = Vfunc22((int)e, (int)cps);
            int count = 0;
            if (n <= 0)
                continue;
            float maxA = 0.0f, maxB = 0.0f;
            bool mine = (m_flags >> 3) & 1;
            if (mine && ((e->m_flags >> 3) & 1)) {
                char* cp = cps;
                for (int i = n; i; i--, cp += 0x2c) {
                    if (!E && !InRange13to16_55c(cp[0x21]) && !InRange13to16_55c(cp[0x24])) {
                        if (!Func_559700(e, cp, &a, &b))
                            continue;
                        if (maxA < a)
                            maxA = a;
                        if (maxB < b)
                            maxB = b;
                        Func_5538b0(a, e, cp, 1.0f);
                    } else {
                        count++;
                        Func_55b230(e, cp, &a, &b);
                        if (!InRange13to16_55c(cp[0x24]))
                            continue;
                    }
                    pe->Func_5538b0(b, this, cp, -1.0f);
                }
            } else if (mine) {
                CVector v5c = *(CVector*)&field_50[3], v68 = *(CVector*)&field_50[6];
                m_flags &= ~8u;
                CVector zero = {0.0f, 0.0f, 0.0f};
                *(CVector*)&field_50[3] = zero;
                *(CVector*)&field_50[6] = zero;
                CollideMoving_55c(this, e, cps, n, E, true, &a, &b, &maxA, &maxB, &count);
                if (!(m_flags & 8)) {
                    m_flags |= 8;
                    *(CVector*)&field_50[3] = v5c;
                    *(CVector*)&field_50[6] = v68;
                }
            } else if ((e->m_flags >> 3) & 1) {
                CVector v5c = *(CVector*)&pe->field_50[3], v68 = *(CVector*)&pe->field_50[6];
                e->m_flags &= ~8u;
                CVector zero = {0.0f, 0.0f, 0.0f};
                *(CVector*)&pe->field_50[3] = zero;
                *(CVector*)&pe->field_50[6] = zero;
                CollideMoving_55c(this, e, cps, n, E, true, &a, &b, &maxA, &maxB, &count);
                if (!(e->m_flags & 8)) {
                    e->m_flags |= 8;
                    *(CVector*)&pe->field_50[3] = v5c;
                    *(CVector*)&pe->field_50[6] = v68;
                }
            } else
                CollideMoving_55c(this, e, cps, n, E, false, &a, &b, &maxA, &maxB, &count);

            unsigned char te = e->m_typeStatus & 7, tt = m_typeStatus & 7;
            if (te == 3 && tt == 2
                && (!((CPed*)e)->Func_5fb9a0()
                    || ((e->m_flags & 0x1000) && 0.0025f < ((CVector*)m_moveSpeed)->MagnitudeSqr())))
                ((CPed*)e)->Func_60c060(this, maxB, 0);
            else if (tt == 3 && te == 2 && *(int*)((char*)e + 0x594) == 6
                     && (0.2f < DotProduct_55c((CVector*)pe->m_moveSpeed, (CVector*)&field_e0[0])
                         || ((((CPed*)this)->field_474 & 0x100000)
                             && 0.0005f < ((CVector*)pe->m_moveSpeed)->MagnitudeSqr())))
                ((CPed*)this)->Func_60c060(e, maxA + maxA, 0);
            else if (te == 4 && (e->m_flags & 1) && tt == 2) {
                unsigned char c = ((unsigned char*)e)[0x144];
                if (c && 20.0f < maxB)
                    ((CObject*)e)->Func_5b7ee0(maxB, cps, cps + 0x10, this, 0x32);
                else if (c >= 0x14)
                    HitObjectFromAbove_55c(e, this, cps);
            } else if (tt == 4 && (m_flags & 1) && te == 2) {
                if (((unsigned char*)this)[0x144] && 20.0f < maxB)
                    ((CObject*)this)->Func_5b7ee0(maxB, cps, cps + 0x10, e, 0x32);
                else if (((unsigned char*)e)[0x144] >= 0x14) // sic: the vehicle's byte +0x144
                    HitObjectFromAbove_55c(this, e, cps);
            }
            if (e->m_status == 2) {
                e->m_status = 3;
                if (e->m_type == 2)
                    Func_425790((CUnk_422467*)e);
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
bool CPhysical::Func_55de60(void* lists) {
    static CColPoint_55 colPoints[32]; // 0xc01028
    float a = -1.0f, b = -1.0f;
    if (!(m_flags & 1))
        return false;
    float radius = *(float*)(*(char**)(gModelInfos_55[m_modelIndex] + 0x14) + 0x24);
    CVector centre;
    Func_543d50(&centre);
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
            if (e == this || skip || *(short*)&e->field_2c == (short)gScanCode_c100c0 || !(e->m_flags & 1)
                || !e->Func_544060(&centre, radius))
                continue;
            *(short*)&e->field_2c = gScanCode_c100c0;
            int n = Vfunc22((int)e, (int)colPoints);
            if (n <= 0)
                continue;
            CPhysical* p = (CPhysical*)e;
            bool mine = (m_flags >> 3) & 1;
            if (mine && ((e->m_flags >> 3) & 1))
                CollideAll_55(this, e, colPoints, n, false, &a, &b);
            else if (mine) {
                CVector v5c = *(CVector*)&field_50[3], v68 = *(CVector*)&field_50[6];
                m_flags &= ~8u;
                CVector zero = {0.0f, 0.0f, 0.0f};
                *(CVector*)&field_50[3] = zero;
                *(CVector*)&field_50[6] = zero;
                CollideAll_55(this, e, colPoints, n, true, &a, &b);
                if (!(m_flags & 8)) {
                    m_flags |= 8;
                    *(CVector*)&field_50[3] = v5c;
                    *(CVector*)&field_50[6] = v68;
                }
            } else if ((e->m_flags >> 3) & 1) {
                CVector v5c = *(CVector*)&p->field_50[3], v68 = *(CVector*)&p->field_50[6];
                e->m_flags &= ~8u;
                CVector zero = {0.0f, 0.0f, 0.0f};
                *(CVector*)&p->field_50[3] = zero;
                *(CVector*)&p->field_50[6] = zero;
                CollideAll_55(this, e, colPoints, n, true, &a, &b);
                if (!(e->m_flags & 8)) {
                    e->m_flags |= 8;
                    *(CVector*)&p->field_50[3] = v5c;
                    *(CVector*)&p->field_50[6] = v68;
                }
            } else
                CollideAll_55(this, e, colPoints, n, true, &a, &b);
            if (e->m_status == 2) {
                e->m_status = 3;
                if (e->m_type == 2)
                    Func_425790((CUnk_422467*)e);
            }
            return true;
        }
    } while (i);
    return false;
}

// 0x55e750
bool CPhysical::Func_55e750() {
    m_flags &= ~2u;
    if ((m_typeStatus & 7) == 3) {
        CPed* ped = (CPed*)this;
        if (field_fc == 0 && !(field_40 & 0x19000)) {
            ped->field_568 = 0;
            if (ped->field_46c & 1)
                ped->field_46c = ped->field_46c & ~1u | 2;
        }
    }
    if ((m_typeStatus & 7) == 3 && ((CPed*)this)->Func_5fb9a0()
        && ((CPedIntelligence_55e*)((CPed*)this)->m_intelligence)->Func_61d520()) {
        char t = ((CPedIntelligence_55e*)((CPed*)this)->m_intelligence)->Func_61d520()[0xe];
        if (t == 1 || t == 2 || t == 3 || t == 5)
            field_40 |= 0x1000;
    }
    NextScanCode_55();
    CRect r;
    GetBoundRect(&r);
    int x0 = (int)floor((float)(r.left / 50.0 + 60.0)), x1 = (int)floor((float)(r.right / 50.0 + 60.0));
    int y1 = (int)floor((float)(r.bottom / 50.0 + 60.0)), y0 = (int)floor((float)(r.top / 50.0 + 60.0));
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++)
            if (Func_55c9d0(x, y))
                return true;
    return false;
}

// 0x55e910
bool CPhysical::Func_55e910() {
    m_flags &= ~2u;
    NextScanCode_55();
    for (char* n = (char*)field_b0; n; n = *(char**)(n + 0x10))
        if (Func_55de60(*(void**)(n + 8)))
            return true;
    return false;
}

static inline int Sector_55(float f) { return (int)floor((float)(f / 50.0 + 60.0)); }

// 0x55e970
void CPhysical::Vfunc12() {
    CRect r;
    GetBoundRect(&r);
    field_d4 = 0.0f;
    if (m_status == 2 || (field_40 & 0xe0)) {
        if (field_40 & 0xe0) {
            CVector zero = {0.0f, 0.0f, 0.0f};
            *(CVector*)&field_50[0] = zero;
        }
        m_flags = m_flags & ~0x10u | 0x20;
        Func_553530();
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
            float f = pow(gF_940030, gTimeStep_c0fd50);
            m_moveSpeed[0] *= f;
            m_moveSpeed[1] *= f;
            m_moveSpeed[2] *= f;
            f = pow(gF_940030, gTimeStep_c0fd50);
            field_50[0] *= f;
            field_50[1] *= f;
            field_50[2] *= f;
        }
    }
    CMatrix saved;
    saved.Func_5b2440(m_matrix);
    Func_558b70();
    m_matrix->Func_5b1920();
    Func_4074a0();
    bool hit = false;
    if ((m_typeStatus & 7) == 2)
        field_40 |= 0x8000;
    int x0 = Sector_55(r.left), y0 = Sector_55(r.top), x1 = Sector_55(r.right), y1 = Sector_55(r.bottom);
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++)
            if (Func_5575f0(x, y))
                hit = true;
    field_40 &= ~0x8000u;
    if (hit || (m_typeStatus & 7) == 2) {
        NextScanCode_55();
        hit = false;
        x0 = Sector_55(r.left), y0 = Sector_55(r.top), x1 = Sector_55(r.right), y1 = Sector_55(r.bottom);
        for (int y = y0; y <= y1; y++)
            for (int x = x0; x <= x1; x++)
                if (Func_55c9d0(x, y)) {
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
        field_d4 = sqrtf(dx * dx + dy * dy + dz * dz);
    }
    Func_553530();
    saved.Func_5b1130();
}

// slot 13: a trial collision test (optionally after a move, 0x558b70) with flag 1 of +0x1c off and
// +0x40 0x11000 on (a ped's +0x474 bit 15 off), the matrix restored afterwards; the 0x55e750 result
// 0x55eda0
bool CPhysical::Vfunc13(int moveFirst) {
    CMatrix saved;
    saved.Func_5b2440(m_matrix);
    unsigned keep = m_flags & 1;
    m_flags &= ~1u;
    field_40 |= 0x11000;
    bool flagged = false;
    unsigned* f474 = (unsigned*)((char*)this + 0x474);
    if ((((unsigned char*)this)[0x36] & 7) == 3 && (*f474 & 0x8000)) {
        *f474 &= ~0x8000u;
        flagged = true;
    }
    if ((char)moveFirst)
        Func_558b70();
    bool r = Func_55e750();
    field_40 &= ~0x11000u;
    m_flags ^= (keep ^ m_flags) & 1;
    m_matrix->Func_5b1e10(&saved);
    if (flagged)
        *f474 |= 0x8000;
    saved.Func_5b1130();
    return r;
}

// 0x55ee80
void CPhysical::Vfunc11() {
    field_40 &= ~0x9000u;
    field_d4 = 0.0f;
    if (!(m_flags & 1) || (field_40 & 0x20000)) {
        m_flags = m_flags & ~0x10u | 0x20;
        Func_553530();
        return;
    }
    if (m_status == 2) {
        if (Func_55e910() && m_status == 2) {
            m_status = 3;
            if (m_type == 2)
                Func_425790((CUnk_422467*)this);
        }
        m_flags = m_flags & ~0x10u | 0x20;
        Func_553530();
        return;
    }
    if (m_status == 12)
        gta_missing_at(0x55ef19, "CPhysical::Vfunc11 status 12 (wheel col points) branch");
    char* self = (char*)this;
    float saved9c = field_9c;
    float step = gTimeStep_c0fd50;
    CVector savedSpeed = *(CVector*)m_moveSpeed;
    char flagA = 0, flagB = 0;
    CMatrix saved;
    saved.Func_5b2440(m_matrix);
    unsigned char steps = (unsigned char)Vfunc16((int)&flagA, (int)&flagB);
    float subStep = step / steps;
    if (flagA) {
        Func_558b70();
        m_matrix->Func_5b1920();
        unsigned usesCol = m_flags & 1;
        m_flags &= ~1u;
        field_40 = field_40 & ~0x9000u | 0x10000;
        bool hit = Func_55e750();
        field_40 &= ~0x10000u;
        m_flags ^= (usesCol ^ m_flags) & 1;
        if (!hit) {
            if (m_type == 2)
                self[0x42b] |= 1;
            goto done;
        }
        m_matrix->Func_5b1e10(&saved);
        *(CVector*)m_moveSpeed = savedSpeed;
        if (m_type == 2 && (self[0x428] & 1))
            field_9c *= gF_94002c;
    }
    for (unsigned short i = 1; i < steps; i++) {
        float t = i * subStep;
        if (!(0.00001f < t))
            t = 0.00001f;
        gTimeStep_c0fd50 = t;
        Func_558b70();
        bool hit = Func_55e750();
        if (m_type == 3 && m_moveSpeed[2] == 0.0f && !((((CPed*)this)->field_46c >> 1) & 1)
            && (((CPed*)this)->field_46c & 1))
            saved.pos.z = m_matrix->pos.z;
        m_matrix->Func_5b1e10(&saved);
        Func_552fc0(step);
        if (hit) {
            field_9c = saved9c;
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
    Func_558b70();
    m_matrix->Func_5b1920();
    field_40 &= ~0x9000u;
    if (m_moveSpeed[0] == 0.0f && m_moveSpeed[1] == 0.0f && m_moveSpeed[2] == 0.0f && field_50[0] == 0.0f
        && field_50[1] == 0.0f && field_50[2] == 0.0f && !(field_40 & 0x800) && m_status != 0
        && !(m_type == 2 && (self[0x42c] & 2))
        && !(m_type == 3 && (((CPed*)this)->Func_5fb9a0() || (((CPed*)this)->field_474 & 0x8000)
                             || !(((CPed*)this)->field_46c & 1)))) {
        if (m_type == 3)
            ((CPed*)this)->field_46c |= 1;
        goto done;
    }
    if (m_type == 2)
        self[0x42b] |= 1;
    if (Func_55e750()) {
        m_matrix->Func_5b1e10(&saved);
        field_9c = saved9c;
        saved.Func_5b1130();
        return;
    }
done:
    m_flags = m_flags & ~0x10u | 0x20;
    field_40 &= ~0x800u;
    {
        float dx = m_matrix->pos.x - saved.pos.x, dy = m_matrix->pos.y - saved.pos.y, dz = m_matrix->pos.z - saved.pos.z;
        field_d4 = sqrtf(dx * dx + dy * dy + dz * dz);
    }
    field_40 &= ~0x1000u;
    field_9c = saved9c;
    Func_553530();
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
    m->Func_5b23e0(gTmpMatrixA_bffbf0);
    RwMatrixUpdate_560(gTmpMatrixA_bffbf0);
    for (; n; n--, in++)
        Func_8225d0(out++, in, gTmpMatrixA_bffbf0);
}

// the same through 0x822570
// 0x55fb20
void Func_55fb20(CVector* out, int n, CMatrix* m, CVector* in) {
    m->Func_5b23e0(gTmpMatrixA_bffbf0);
    RwMatrixUpdate_560(gTmpMatrixA_bffbf0);
    for (; n; n--, in++)
        Func_822570(out++, in, gTmpMatrixA_bffbf0);
}

// 0x55fe30
void TransformSimple_55fe30(float* out, const float* t, const float* v) {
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
    RwMatrixUpdate_560(rw);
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
