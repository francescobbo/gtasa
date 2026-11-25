

#include "Placeable.h"
#include "Vector.h"
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include "Pool.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "List_4b0300.h"
struct CEntityCol_70a { float* GetColModel(); }; // 0x545010 (bounding box min +0, max +0xc)
extern float gTimeStep_70a; // 0xc0fd50
// collision sub-steps for this frame from the distance moved (bike type 9 finer); *a0 when even the
// widest axis moves less than its size, *a1 when between 1 and 2 sizes
// 0x70ad60
unsigned char CVehicle::Vfunc16(int a0, int a1) {
    char* v = (char*)this;
    unsigned char n = 1;
    if (v[0x40] & 4)
        return 1;
    float* sp = m_moveSpeed;
    float s2 = gTimeStep_70a * gTimeStep_70a * (sp[2] * sp[2] + sp[0] * sp[0] + sp[1] * sp[1]);
    if (!(0.16f <= s2))
        return n;
    float d = sqrtf(s2);
    if ((v[0x36] & 0xf8) == 0) {
        if (*(int*)(v + 0x590) == 9)
            n = (unsigned char)ceil(d / 0.15000000596046448);
        else
            n = (unsigned char)ceil(d / 0.20000000298023224);
    } else if (s2 <= 0.32f)
        n = (unsigned char)ceil(d / 0.4000000059604645);
    else
        n = (unsigned char)ceil(d / 0.30000001192092896);
    float* box = ((CEntityCol_70a*)this)->GetColModel();
    float* m = *(float**)(v + 0x14);
    float f = gTimeStep_70a * fabsf(m[6] * sp[2] + m[4] * sp[0] + m[5] * sp[1]) / (box[4] - box[1]);
    float g = fabsf(m[2] * sp[2] + sp[0] * m[0] + m[1] * sp[1]) * gTimeStep_70a / (box[3] - box[0]);
    if (f <= g)
        f = g;
    g = fabsf(m[10] * sp[2] + sp[0] * m[8] + m[9] * sp[1]) * gTimeStep_70a / (box[5] - box[2]);
    if (f <= g)
        f = g;
    if (*(int*)(v + 0x590) == 9)
        f = f * 1.5;
    if (1.0f <= f) {
        if (f < 2.0f)
            *(bool*)a1 = true;
    } else
        *(bool*)a0 = true;
    return n;
}

// CVehicle placeholder views (this = vehicle); offsets from the code
struct CVehicle_70b {
    int Func_70b040();
    bool Func_70b0a0(char* modelInfo);
};
// a handling flag nibble (+0xcc bits 24-27 of the handling at +0x384) as 1..5, else 0
// 0x70b040
int CVehicle_70b::Func_70b040() {
    switch (*(unsigned*)(*(char**)((char*)this + 0x384) + 0xcc) & 0xf000000) {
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

extern float gTimeStep_70b; // 0xc0fd50

struct CVehicleModelInfo_70b { char* Func_4d2c60(); void Func_4d2c70(const char* name); }; // 0x4d2c60, 0x4d2c70
char* CreatePlateTexture_70b(const char* text, char type); // 0x732c10
// the vehicle's plate texture (+0x588): a new one from the model's plate text (then cleared), else the
// model's dictionary texture referenced; false without a model dictionary (+0x24)
// 0x70b0a0
bool CVehicle_70b::Func_70b0a0(char* mi) {
    char* v = (char*)this;
    *(void**)(v + 0x588) = 0;
    if (*(void**)(mi + 0x24) == 0)
        return false;
    char* text = ((CVehicleModelInfo_70b*)mi)->Func_4d2c60();
    if (text) {
        *(char**)(v + 0x588) = CreatePlateTexture_70b(text, mi[0x31]);
        ((CVehicleModelInfo_70b*)mi)->Func_4d2c70(0);
        mi[0x31] = (char)0xff;
        return true;
    }
    char* t = **(char***)(mi + 0x24);
    (*(int*)(t + 0x54))++;
    *(char**)(v + 0x588) = t;
    return true;
}

struct CVehicle_70b1 { bool Func_70b150(); };
// whether the vehicle takes a new occupant: not while +0x485 / +0x487, the driver and passengers (when
// any) not dead (+0x484 2) and of ped types 0x32 / 0x37, and +0x4a4 not 2 or 4
// 0x70b150
bool CVehicle_70b1::Func_70b150() {
    char* v = (char*)this;
    if (v[0x485] || v[0x487])
        return false;
    char* d = *(char**)(v + 0x460);
    if (d && (d[0x484] == 2 || (*(int*)(d + 0x530) != 0x32 && *(int*)(d + 0x530) != 0x37)))
        return false;
    for (unsigned short i = 0; i < 8; i++) {
        char* p = ((char**)(v + 0x464))[i];
        if (!p)
            continue;
        if (p[0x484] == 2 || (*(int*)(p + 0x530) != 0x32 && *(int*)(p + 0x530) != 0x37))
            return false;
    }
    switch (v[0x4a4]) {
    case 2: case 4:
        return false;
    }
    return true;
}


char* Func_631570_70b(char* veh, int a, int b, int c, int d, int e); // 0x631570 (creates a driver)
struct CVehicle_70bb {
    char* Func_70bab0(int a, int b, int c);
    bool Func_70bc60(char* ped);
    bool Func_70be30();
    float Func_70b200(int type, CVector* a, CVector* b, float c);
    void Func_70d210(unsigned char id);
};
// float by type: 1 -> -1.1, 3 -> 0, else -(a . b) / c
// 0x70b200
float CVehicle_70bb::Func_70b200(int type, CVector* a, CVector* b, float c) {
    switch (type) {
    case 1:
        return -1.1f;
    case 3:
        return 0.0f;
    }
    float d = a->y * b->y + a->x * b->x + a->z * b->z;
    return -d / c;
}

struct CVehicle_70b3 { void Func_70b320(); void Func_70c310(); void Func_70dcb0(); };
// counts the +0x4de timer down by the frame time (ms); at 0 calls vtable +0xa4 (+0x4e0, 0)
// 0x70b320
void CVehicle_70b3::Func_70b320() {
    char* v = (char*)this;
    unsigned short t = *(unsigned short*)(v + 0x4de);
    if (t == 0)
        return;
    unsigned d = (unsigned)(gTimeStep_70b * 16.66666603088379);
    if (t > d)
        *(unsigned short*)(v + 0x4de) = (unsigned short)(t - d);
    else
        *(unsigned short*)(v + 0x4de) = 0;
    if (*(unsigned short*)(v + 0x4de) == 0)
        (*(void (__thiscall**)(void*, int, int))(*(char**)v + 0xa4))(v, *(int*)(v + 0x4e0), 0);
}

struct CPhysForce_70b { void Func_553a40(CVector f, CVector p); void Func_685fd0(CVector f, CVector p); }; // 0x553a40, 0x685fd0
struct CEntityRef_70b { void RegisterReference(char** ref); };                                    // 0x568e60
struct CVehicle_70b4 { bool Func_70b3a0(char* ped); bool Func_70b4e0(char* ped, unsigned char seat); }; // 0x70b3a0
// puts ped into passenger seat `seat` (if free) with a push on the vehicle (bikes: along their axes);
// vehicles with flag 2 at +0x429 go through 0x70b3a0
// 0x70b4e0
bool CVehicle_70b4::Func_70b4e0(char* ped, unsigned char seat) {
    char* v = (char*)this;
    if (v[0x429] & 2)
        return Func_70b3a0(ped);
    float* m = *(float**)(v + 0x14);
    if (*(int*)(v + 0x590) == 9) {
        CVector p;
        p.x = m[4] * -0.1;
        p.y = m[5] * -0.1;
        p.z = -0.1 * m[6];
        float k = (float)(*(float*)(ped + 0x8c) * -0.019999999552965164);
        CVector f;
        f.x = m[8] * k;
        f.y = m[9] * k;
        f.z = k * m[10];
        ((CPhysForce_70b*)v)->Func_553a40(f, p);
    } else {
        float* pm = *(float**)(ped + 0x14);
        CVector p;
        p.z = 0.0f;
        p.y = pm[13] - m[13];
        p.x = pm[12] - m[12];
        CVector f;
        f.z = (float)(*(float*)(ped + 0x8c) * -0.20000000298023224);
        f.x = f.y = 0.0f;
        ((CPhysForce_70b*)v)->Func_685fd0(f, p);
    }
    if (seat < (unsigned char)v[0x488] && ((char**)(v + 0x464))[seat] == 0) {
        char** slot = &((char**)(v + 0x464))[seat];
        *slot = ped;
        ((CEntityRef_70b*)ped)->RegisterReference(slot);
        v[0x484]++;
        return true;
    }
    return false;
}


struct CEntityRefC_70b6 { void CleanUpOldReference(char** ref); }; // 0x568cf0
struct CVehicle_70b63 { void Func_70b630(char* ped); };
// takes ped out of its passenger seat (trains: all 8 seats searched)
// 0x70b630
void CVehicle_70b63::Func_70b630(char* ped) {
    char* v = (char*)this;
    if (!ped)
        return;
    int n = *(int*)(v + 0x590) == 6 ? 8 : (unsigned char)v[0x488];
    for (int i = 0; i < n; i++) {
        char** slot = &((char**)(v + 0x464))[i];
        if (*slot == ped) {
            if (*slot)
                ((CEntityRefC_70b6*)*slot)->CleanUpOldReference(slot);
            *slot = 0;
            v[0x484]--;
            return;
        }
    }
}


struct CEntityRefC_70b { void CleanUpOldReference(char** ref); }; // 0x568cf0
struct CPlayerInfo_70b { void Func_561860(int a); char pad[0x190]; }; // 0x561860
extern CPlayerInfo_70b gPlayers_c100d0[2];  // 0xc100d0 (+0xb8 money, +0x150 max armour)
extern unsigned char gCurPlayer_70b;        // 0xc100bc
char* FindPlayerPed_70b(int n);             // 0x560ee0
void RequestModel_70b(int id, int flags);   // 0x408b00
void Func_572cd0_70b(int a, float b);       // 0x572cd0
struct CPedQ_70b { bool Func_5fb9a0(); bool Func_6262a0(int a, int b); }; // 0x5fb9a0, 0x6262a0
struct CPhysMove_70b { void Func_5539e0(CVector f); };                   // 0x5539e0
struct CVehicle_70b6 { void SetDriver_70b6c0(char* ped); };
// the driver (+0x460, referenced); with flag 0x80 at +0x428 and the player entering: the vehicle's
// one-time reward (health, money, armour, weapons by model); then the push of the ped getting in
// 0x70b6c0
void CVehicle_70b6::SetDriver_70b6c0(char* ped) {
    char* v = (char*)this;
    char** drv = (char**)(v + 0x460);
    if (*drv)
        ((CEntityRefC_70b*)*drv)->CleanUpOldReference(drv);
    *drv = ped;
    ((CEntityRef_70b*)ped)->RegisterReference(drv);
    if ((v[0x428] & 0x80) && ped == FindPlayerPed_70b(-1)) {
        v[0x428] &= 0x7f;
        switch (*(short*)(v + 0x22)) {
        case 0x1a0:
            gPlayers_c100d0[0].Func_561860(20);
            break;
        case 0x1a4: case 0x1b6:
            *(int*)(gPlayers_c100d0[gCurPlayer_70b].pad + 0xb8) += 12;
            break;
        case 0x1ab: {
            unsigned char mx = *(unsigned char*)(gPlayers_c100d0[0].pad + 0x150);
            float a = *(float*)(ped + 0x548);
            *(float*)(ped + 0x548) = a < (float)mx ? (float)mx : a;
            break;
        }
        case 0x1c9:
            if (!((CPedQ_70b*)ped)->Func_5fb9a0() || ((CPedQ_70b*)ped)->Func_6262a0(2, 1))
                RequestModel_70b(0x14d, 2);
            break;
        case 0x24c:
            Func_572cd0_70b(0xf5, 40.0f);
            break;
        case 0x254: case 0x255: case 0x256: case 0x257:
            RequestModel_70b(0x15d, 2);
            v[0x428] |= 0x80;
            break;
        }
    }
    float* m = *(float**)(v + 0x14);
    if (*(int*)(v + 0x590) == 9) {
        float k = (float)(*(float*)(ped + 0x8c) * -0.019999999552965164);
        CVector f;
        f.x = k * m[8];
        f.y = m[9] * k;
        f.z = k * m[10];
        ((CPhysMove_70b*)v)->Func_5539e0(f);
        return;
    }
    float* pm = *(float**)(ped + 0x14);
    CVector p;
    p.z = 0.0f;
    p.y = pm[13] - m[13];
    p.x = pm[12] - m[12];
    CVector f;
    f.z = (float)(*(float*)(ped + 0x8c) * -0.019999999552965164);
    f.x = f.y = 0.0f;
    ((CPhysForce_70b*)v)->Func_553a40(f, p);
}

struct CPed_70b9 {
    bool IsPlayer();                         // 0x5fb9a0
    char CanPickUpWeapon(int wt, int b);     // 0x6262a0
    int GiveWeapon(int type, int ammo, int unused); // 0x602450
    void Func_5fb2f0(int type, int ammo);    // 0x5fb2f0
    void CleanUpOldReference(CPed_70b9** ref); // 0x568cf0
};
char* FindPlayerPed_70b9(int player);        // 0x560ee0
void SetModelIsDeletable_70b9(int id);       // 0x40a060
extern char gStreamingLoaded_70b9[][0x14];   // 0x95c8b0: load state per model id
struct CVehicle_70b9 { void Func_70b9a0(int keepEngine); };
// the driver (+0x460) gets out: status abandoned, the engine off unless keepEngine or the driver is a
// player; the player gets the golf club (caddy) or the police car's shotgun (when its flag 0x80 of
// +0x428 is set) when loaded; the reference is dropped
// 0x70b9a0
void CVehicle_70b9::Func_70b9a0(int keepEngine) {
    char* v = (char*)this;
    v[0x36] = v[0x36] & 7 | 0x20;
    CPed_70b9** drv = (CPed_70b9**)(v + 0x460);
    if (!(char)keepEngine && !(*drv && (*drv)->IsPlayer()))
        v[0x428] &= 0xef;
    CPed_70b9* p = *drv;
    if ((char*)p == FindPlayerPed_70b9(-1)) {
        int m = *(short*)(v + 0x22);
        if (m == 0x1c9) {
            if (gStreamingLoaded_70b9[0x14d][0] == 1) {
                if (p->CanPickUpWeapon(2, 1))
                    (*drv)->GiveWeapon(2, 1, 1);
                SetModelIsDeletable_70b9(0x14d);
            }
        } else if ((unsigned)(m - 0x254) <= 3 && gStreamingLoaded_70b9[0x15d][0] == 1) {
            if (v[0x428] & 0x80) {
                if (p->CanPickUpWeapon(0x19, 1)) {
                    (*drv)->GiveWeapon(0x19, 5, 1);
                    v[0x428] &= 0x7f;
                } else {
                    (*drv)->Func_5fb2f0(0x19, 5);
                    v[0x428] &= 0x7f;
                }
            }
            SetModelIsDeletable_70b9(0x15d);
        }
    }
    if (*drv)
        (*drv)->CleanUpOldReference(drv);
    *drv = 0;
}


// the driver (+0x460); without one and with +0x4a4 == 1, one created first
// 0x70bab0
char* CVehicle_70bb::Func_70bab0(int a, int b, int c) {
    char* v = (char*)this;
    if (*(char**)(v + 0x460))
        return *(char**)(v + 0x460);
    if (v[0x4a4] != 1)
        return 0;
    Func_631570_70b(v, 1, a, 0, b, c);
    return *(char**)(v + 0x460);
}

char* Func_631570_70bb(char* veh, int a, int b, int seat, int c, int d); // 0x631570
struct CVehicle_70bb2 { void Func_70b630(char* ped); char* Func_70bb00(int seat, int a, int b, int c); }; // 0x70b630
void Func_62e8f0_70b(char* ped); // 0x62e8f0
// the passenger in `seat`, else a new one (0x631570); not for seat 0 of models 420 438 409 (removes
// passenger 0 instead), and a new ped of the driver's or an earlier passenger's model is removed again
// (unless of ped types 6-16, 18, 19, or 20 with a in 14..23)
// 0x70bb00
char* CVehicle_70bb2::Func_70bb00(int seat, int a, int b, int c) {
    char* v = (char*)this;
    char* p = ((char**)(v + 0x464))[seat];
    if (p)
        return p;
    bool special = false;
    short m = *(short*)(v + 0x22);
    if (m == 0x1a4 || m == 0x1b6)
        special = true;
    if ((special || m == 0x199) && seat == 0) {
        Func_70b630(*(char**)(v + 0x464));
        return 0;
    }
    char* ped;
    ped = Func_631570_70bb(v, 0, a, seat, b, c);
    int model = *(short*)(ped + 0x22);
    int type = *(int*)(ped + 0x598);
    if (type == 0x12 || type == 0x13 || type == 6 || (type >= 7 && type <= 0x10) || (type == 0x14 && a >= 0xe && a <= 0x17))
        return ped;
    char* drv = *(char**)(v + 0x460);
    if (drv && *(short*)(drv + 0x22) == model) {
        Func_70b630(ped);
        Func_62e8f0_70b(ped);
        return 0;
    }
    for (int i = 0; i < seat; i++) {
        char* q = ((char**)(v + 0x464))[i];
        if (q && ped && q != ped && *(short*)(q + 0x22) == model) {
            Func_70b630(ped);
            Func_62e8f0_70b(ped);
            ped = 0;
        }
    }
    return ped;
}


// whether ped is one of the 8 passengers (+0x464)
// 0x70bc60
bool CVehicle_70bb::Func_70bc60(char* ped) {
    if (ped)
        for (int i = 0; i < 8; i++)
            if (((char**)((char*)this + 0x464))[i] == ped)
                return true;
    return false;
}

// whether the matrix's up vector (+0x20) points down (z <= -0.9)
// 0x70be30
bool CVehicle_70bb::Func_70be30() {
    CVector up = *(CVector*)(*(char**)((char*)this + 0x14) + 0x20);
    return up.z <= -0.9;
}


struct CVehicle_70be7 { bool Func_70be70(); };
// whether the matrix's right vector is level enough: right.z >= 0.8 or <= -0.8 counts too (sic)
// 0x70be70
bool CVehicle_70be7::Func_70be70() {
    CVector r = *(CVector*)*(char**)((char*)this + 0x14);
    if (!(r.z < 0.8))
        return true;
    return r.z <= -0.8;
}


// models 427 430 432 433 490 523 528 596-599 601 (0x70c4c0's jump table)
// counts the +0x45c timer (0xffff: none) down by the frame time; at 0 also clears +0x514
// 0x70c310
void CVehicle_70b3::Func_70c310() {
    char* v = (char*)this;
    unsigned short t = *(unsigned short*)(v + 0x45c);
    if (t == 0 || t == 0xffff)
        return;
    float d = (float)(gTimeStep_70b / 50.0 * 1000.0);
    if (t < (unsigned)d) {
        *(int*)(v + 0x514) = 0;
        *(unsigned short*)(v + 0x45c) = 0;
        return;
    }
    *(unsigned short*)(v + 0x45c) = t - (short)d;
}

extern int gCount_9e0bd8_70c; // 0x9e0bd8 vehicles with +0x428 bit 0
struct CVehicleF_70c { void Func_70c480(int on); };
// +0x428 bit 0 set / cleared, counted in 0x9e0bd8
// 0x70c480
void CVehicleF_70c::Func_70c480(int on) {
    char* v = (char*)this;
    if ((char)on) {
        if (!(v[0x428] & 1)) {
            v[0x428] |= 1;
            gCount_9e0bd8_70c++;
        }
    } else if (v[0x428] & 1) {
        v[0x428] &= 0xfe;
        gCount_9e0bd8_70c--;
    }
}

struct CVehicleModel_70c { bool Func_70c4c0(); }; // placeholder view of CVehicle
// 0x70c4c0
bool CVehicleModel_70c::Func_70c4c0() {
    switch (*(short*)((char*)this + 0x22)) {
    case 427: case 430: case 432: case 433: case 490: case 523: case 528:
    case 596: case 597: case 598: case 599: case 601:
        return true;
    }
    return false;
}


// Unit 0x70ad60-0x71fe90 (split from platform/unit_70a21d.cpp; start: low objmap boundary): material / atomic alpha
// callbacks and more (mostly unwritten).
// 0x70cae0
char* SetMaterialAlphaCB_70cae0(char* mat, void* alpha) {
    mat[7] = (char)(int)alpha;
    return mat;
}
void RpGeometryForAllMaterials_70c(void* geo, char* (*cb)(char*, void*), void* data); // 0x780f80
// every material of the atomic to alpha (geometry flag 0x40: modulate material colour)
// 0x70caf0
void SetAtomicAlpha_70caf0(char* atomic, int alpha) {
    char* geo = *(char**)(atomic + 0x18);
    *(unsigned*)(geo + 8) |= 0x40;
    RpGeometryForAllMaterials_70c(geo, SetMaterialAlphaCB_70cae0, (void*)alpha);
}


int GetClumpAlpha_70c(void* clump);           // 0x767220
void SetClumpAlpha_70c(void* clump, int a);    // 0x767200
struct CVehicle_70cb { void Func_70cb20(); void Func_70cb80(); char* Func_70cbb0(); };
// fades the clump out by 8 (flag 4 at +0x42a) or in by 16
// 0x70cb20
void CVehicle_70cb::Func_70cb20() {
    char* v = (char*)this;
    int a = GetClumpAlpha_70c(*(void**)(v + 0x18));
    if (v[0x42a] & 4) {
        a -= 8;
        if (a < 0)
            a = 0;
    } else if (a < 255) {
        a += 16;
        if (a > 255)
            a = 255;
    }
    SetClumpAlpha_70c(*(void**)(v + 0x18), a);
}

// clears the +0x484 count once all 8 pointers at +0x464 are gone
// 0x70cb80
void CVehicle_70cb::Func_70cb80() {
    char* v = (char*)this;
    if (!(unsigned char)v[0x484])
        return;
    for (int i = 0; i < 8; i++)
        if (((void**)(v + 0x464))[i])
            return;
    v[0x484] = 0;
}

// one of the 8 pointers at +0x464 (passengers), starting at a random one; null when all are empty
// 0x70cbb0
char* CVehicle_70cb::Func_70cbb0() {
    float r = (float)((rand() & 0xffff) * 3.0517578125e-05);
    int start = (int)(r * 8.0);
    for (int i = 0; i < 8; i++) {
        char* p = ((char**)((char*)this + 0x464))[(start + i) % 8];
        if (p)
            return p;
    }
    return 0;
}

void* GetFrameById_70d(void* clump, int id);                             // 0x4cf420
void* RwFrameForAllObjects_70d(void* frame, void* (*cb)(void*, void*), void* data); // 0x825a10
void* Func_4d1e90_70d(void* obj, void* data);                            // 0x4d1e90
// the callback 0x4d1e90 (data 0x1000) on the objects of the clump frame with that id
// 0x70d210
void CVehicle_70bb::Func_70d210(unsigned char id) {
    void* f = GetFrameById_70d(*(void**)((char*)this + 0x18), id);
    if (f)
        RwFrameForAllObjects_70d(f, Func_4d1e90_70d, (void*)0x1000);
}

void* Func_7668f0_70d(void* atomic);           // 0x7668f0 the atomic's model info
unsigned GetAtomicFlags_70d(char* atomic);     // 0x766a00
int GetAtomicModel_70d(void* atomic);          // 0x7668d0 (-1 none)
struct CFindNode_70d { int kind; void* found; };
// atomic callback: the first upgrade atomic (flag 0x800) whose model's kind (+0x12 bits 10-14) is data's
// 0x70d520
void* Func_70d520(void* atomic, void* data) {
    CFindNode_70d* f = (CFindNode_70d*)data;
    if ((GetAtomicFlags_70d((char*)atomic) & 0x800)
        && (*(unsigned short*)((char*)Func_7668f0_70d(atomic) + 0x12) >> 10 & 0x1f) == (unsigned)f->kind) {
        f->found = atomic;
        return 0;
    }
    return atomic;
}

// frame-object callback: the first atomic (type 1) that is not an upgrade and has a model
// 0x70d640
void* Func_70d640(void* obj, void* data) {
    if (*(char*)obj == 1 && !(GetAtomicFlags_70d((char*)obj) & 0x800) && GetAtomicModel_70d(obj) != -1) {
        ((CFindNode_70d*)data)->found = obj;
        return 0;
    }
    return obj;
}

void* RpClumpRemoveAtomic_70d(void* clump, void* atomic); // 0x77ecb0
int RpAtomicDestroy_70d(void* atomic);          // 0x77e5b0
struct CModelRef_70d { void RemoveRef(); };     // 0x4ceba0
void RpClumpForAllAtomics_70d(void* clump, void* (*cb)(void*, void*), void* data); // 0x77e360
// atomic callback: removes and destroys atomics that have a model info (dropping its reference)
// 0x70d680
void* Func_70d680(void* atomic, void*) {
    CModelRef_70d* mi = (CModelRef_70d*)Func_7668f0_70d(atomic);
    if (mi) {
        RpClumpRemoveAtomic_70d(*(void**)((char*)atomic + 0x3c), atomic);
        RpAtomicDestroy_70d(atomic);
        mi->RemoveRef();
    }
    return atomic;
}

extern unsigned short gModel_93ffec_70d; // 0x93ffec
extern unsigned short gModel_93fff8_70d; // 0x93fff8
extern unsigned short gModel_93fffc_70d; // 0x93fffc
struct CVehUpg_70d {
    int Func_70d7f0(int kind);
    int Func_70dc60(int kind);
};
// the model of the vehicle's upgrade of a kind (an upgrade atomic, else for kinds 15 / 16 / 17 a model
// fitted by handling / vehicle flags); -1 none
// 0x70d7f0
int CVehUpg_70d::Func_70d7f0(int kind) {
    char* v = (char*)this;
    CFindNode_70d f = {kind, 0};
    RpClumpForAllAtomics_70d(*(void**)(v + 0x18), Func_70d520, &f);
    if (f.found)
        return GetAtomicModel_70d(f.found);
    if (kind == 0xf) {
        if (*(unsigned*)(v + 0x38c) & 0x80000)
            return gModel_93ffec_70d;
    } else if (kind == 0x10) {
        if (*(unsigned*)(v + 0x38c) & 0x20000)
            return gModel_93fff8_70d;
    } else if (kind == 0x11) {
        if (v[0x42e] & 0x10)
            return gModel_93fffc_70d;
    }
    return -1;
}

// the model of the (non-upgrade) atomic on the vehicle's frame with id kind; -1 none
// 0x70dc60
int CVehUpg_70d::Func_70dc60(int kind) {
    CFindNode_70d f = {kind, 0};
    RwFrameForAllObjects_70d(GetFrameById_70d(*(void**)((char*)this + 0x18), kind), Func_70d640, &f);
    if (f.found)
        return GetAtomicModel_70d(f.found);
    return -1;
}

// such atomics removed from the clump; the 15 shorts at +0x43a set to -1
// 0x70dcb0
void CVehicle_70b3::Func_70dcb0() {
    char* v = (char*)this;
    RpClumpForAllAtomics_70d(*(void**)(v + 0x18), Func_70d680, 0);
    for (int i = 0; i < 15; i++)
        ((short*)(v + 0x43a))[i] = -1;
}

struct CVehicle_70f7 { bool Func_70f710(); };
extern char* gModelInfos_70f[];  // 0xb12818
// whether the model has a non-zero dummy position (+0x5c record: boats at +0, others at +0x30); never
// for subclass 0xb, trains with +0x5c0, or flag 0x80 at +0x42c
// 0x70f710
bool CVehicle_70f7::Func_70f710() {
    char* v = (char*)this;
    int t = *(int*)(v + 0x594);
    if (t == 0xb || (t == 6 && v[0x5c0]) || (v[0x42c] & 0x80))
        return false;
    char* mi = gModelInfos_70f[*(short*)(v + 0x22)];
    float* p = *(float**)(mi + 0x5c);
    if (*(int*)(mi + 0x3c) != 5)
        p += 12;
    CVector d = *(CVector*)p;
    float l = d.y * d.y + d.x * d.x + d.z * d.z;
    return l > 0.0f;
}


// 0x98-byte vehicle sub-object (from its ctor; placeholder, layout by offset)
struct CVehicleSub_710090 { char d[0x98]; CVehicleSub_710090(); };
extern unsigned gTimeMs_710; // 0xc0fd74
#define AB(o) (*(unsigned char*)(d + (o)))
#define AS(o) (*(short*)(d + (o)))
#define AI(o) (*(int*)(d + (o)))
#define AF(o) (*(float*)(d + (o)))
// 0x710090
CVehicleSub_710090::CVehicleSub_710090() {
    AS(0) = -1;
    AS(4) = -1;
    AS(8) = -1;
    AI(0x14) = -1;
    AS(0x18) = -1;
    for (int i = 0; i < 8; i++)
        AS(0x68 + i * 4) = -1;
    AF(0x38) = 10.0f;
    AB(0x4b) &= 0xfc;
    AI(0xc) = 0;
    AI(0x10) = 1000;
    AI(0x25) = 0x101;
    AS(0x29) = 0;
    AB(0x2b) = 0;
    AB(0x40) = 10;
    AS(0x88) = 0;
    AI(0x8c) = 0;
    AF(0x44) = 1.0f;
    AB(0x4c) &= 0xfc;
    AI(0x1c) = gTimeMs_710;
    AI(0x20) = gTimeMs_710;
    AB(0x41) = 0;
    AI(0x30) = 0;
    AS(0x34) = 0;
    AS(0x49) = 0;
    AS(0x4d) = 0xa14;
    AB(0x4f) = 10;
    AS(0x94) = 0xff;
    AB(0x4b) &= 7;
    AF(0x3c) = 0.0f;
    AB(0x50) = (rand() & 7) + 2;
    AI(0x90) = 0;
}
#undef AB
#undef AS
#undef AI
#undef AF

#include <new>
struct CAEVehicleAudio_710 { CAEVehicleAudio_710(); char d[0x258]; }; // 0x501e80 (the vehicle's audio entity at +0x138)
void Func_4257d0_710(CVehicle* v, int a); // 0x4257d0
// member objects at +0x138 (audio) and +0x390 (0x710090), then the fields (layout by offset)
// 0x710170
CVehicle::CVehicle(unsigned char createdBy) {
    char* v = (char*)this;
    new (v + 0x138) CAEVehicleAudio_710;
    new (v + 0x390) CVehicleSub_710090;
    *(float*)(v + 0x58c) = 0.0f;
    *(float*)(v + 0x494) = 0.0f;
    *(unsigned*)(v + 0x1c) |= 0x200000;
    *(float*)(v + 0x498) = 0.0f;
    v[0x42c] &= 0xf8;
    *(float*)(v + 0x4b8) = 0.0f;
    *(float*)(v + 0x4bc) = 0.0f;
    v[0x4b4] = 1;
    v[0x36] = (v[0x36] & 0xfa) | 2;
    v[0x4a4] = createdBy;
    *(short*)(v + 0x45e) = 0;
    *(int*)(v + 0x428) = 0x2000b0;
    float r = (float)(rand() / 32767.0);
    r = (float)((1.0 - 0.0) * r + 0.0);
    bool b = r < 0.0f;
    v[0x42f] &= 0xf0;
    v[0x42c] = (unsigned char)(b << 3) | (v[0x42c] & 7);
    *(short*)(v + 0x42d) = 0x6450;
    Func_4257d0_710(this, 0);
    *(float*)(v + 0x4c0) = 1000.0f;
    *(short*)(v + 0x4a6) = 0;
    *(int*)(v + 0x460) = 0;
    *(int*)(v + 0x484) = 0;
    v[0x488] = 8;
    for (int i = 0; i < (unsigned char)v[0x488]; i++)
        ((int*)(v + 0x464))[i] = 0;
    v[0x4a8] &= 0xe0;
    v[0x4a9] &= 0xf0;
    *(int*)(v + 0x4e8) = 0;
    *(unsigned*)(v + 0x40) |= 0x10000000;
    *(int*)(v + 0x4e4) = 0;
    *(int*)(v + 0x4dc) = 0;
    *(int*)(v + 0x4e0) = 0;
    v[0x4ac] = 0;
    *(int*)(v + 0x4d8) = 0;
    *(int*)(v + 0x490) = 0;
    *(int*)(v + 0x4d4) = 0;
    v[0x4aa] = 0;
    *(int*)(v + 0x514) = 0;
    *(short*)(v + 0x518) = 0;
    v[0x4ec] = 0;
    *(int*)(v + 0x4c4) = 0;
    *(int*)(v + 0x4c8) = 0;
    *(int*)(v + 0x4cc) = 0;
    *(int*)(v + 0x4d0) = 0;
    *(int*)(v + 0x4f8) = 1;
    *(int*)(v + 0x4fc) = 0;
    *(int*)(v + 0x500) = 0;
    *(int*)(v + 0x504) = 0;
    *(int*)(v + 0x50c) = 0;
    *(int*)(v + 0x48c) = 0;
    *(short*)(v + 0x511) = 0;
    v[0x51a] = 0;
    v[0x540] = 0;
    v[0x56c] = 0;
    *(int*)(v + 0x384) = 0;
    *(int*)(v + 0x38c) = 0;
    *(short*)(v + 0x3ba) = 0;
    v[0x508] = (char)0xff;
    v[0x48b] = (char)0xff;
    *(short*)(v + 0x45c) = 0;
    v[0x42c] &= 0x9f;
    v[0x3db] &= 0xfb;
    *(int*)(v + 0x3ac) = gTimeMs_710;
    *(short*)(v + 0x59a) = -1;
    *(short*)(v + 0x598) = -1;
    *(int*)(v + 0x59c) = 0;
    *(int*)(v + 0x578) = 0;
    *(int*)(v + 0x57c) = 0;
    *(int*)(v + 0x580) = 0;
    *(int*)(v + 0x588) = 0;
    for (int i = 0; i < 15; i++)
        ((short*)(v + 0x43a))[i] = -1;
    v[0x4a8] &= 0x9f;
    *(float*)(v + 0x458) = 1.0f;
    *(short*)(v + 0x489) = 0;
    v[0x51b] = 0;
    v[0x513] = 0;
    *(float*)(v + 0x4b0) = (float)(rand() % 15);
    *(unsigned*)(v + 0x430) = gTimeMs_710;
    *(int*)(v + 0x574) = 0x48484848;
}

CMatrix* InvertMatrix_710(CMatrix* m, CMatrix* out);                 // 0x5b1b70
CVector* MulMatVec_710(CVector* out, CMatrix* m, CVector* v);        // 0x5b3320
struct CEntityQ_710 { bool Func_5426b0(); bool Func_468240(); float* GetColModel(); }; // 0x5426b0, 0x468240, 0x545010
// which collision handling the pair (this, e) gets: *skip (a2), *skipOther (a3), *a4 (e's flag 4
// at +0x1c), *a5 (no response); a1: e counts as touchable
// 0x7106a0
void CVehicle::Vfunc15(int a0, int a1, int a2, int a3, int a4, int a5) {
    char* v = (char*)this;
    char* e = (char*)a0;
    char* p4 = (char*)a2;
    char* p5 = (char*)a3;
    char* p6 = (char*)a4;
    char* p7 = (char*)a5;
    if ((e[0x36] & 7) == 3 && (*(unsigned*)(e + 0x470) & 0x80000000) && *(char**)(e + 0x58c) == v) {
        *p4 = 1;
        return;
    }
    if ((v[0x43] & 1) && (unsigned char)v[0x36] >> 3 != 0 && (unsigned char)v[0x36] >> 3 != 8 &&
        ((CEntityQ_710*)e)->Func_5426b0()) {
        *p4 = 1;
        return;
    }
    if (*(char**)(v + 0x128) == e || *(char**)(e + 0x128) == v) {
        *p5 = 1;
        *(unsigned*)(v + 0x40) |= 0x1000;
        return;
    }
    if (*(char**)(v + 0xfc) == e) {
        *p5 = 1;
        return;
    }
    if (*(char**)(e + 0xfc) == v) {
        *p4 = 1;
        *(unsigned*)(v + 0x40) |= 0x1000;
        return;
    }
    if ((*(unsigned*)(v + 0x40) & 4) && (e[0x40] & 4)) {
        *p4 = 1;
        return;
    }
    bool mine = (*(unsigned*)(v + 0x1c) >> 4) & 1;
    if (mine && (e[0x36] & 7) == 2 && (*(unsigned*)(e + 0x40) & 4) && !(*(unsigned*)(e + 0x40) & 8)) {
        *p5 = 1;
        *(unsigned*)(v + 0x40) |= 0x1000;
        return;
    }
    if (e[0x40] & 0xe0) {
        if ((char)a1) {
            *p5 = 1;
            return;
        }
        if (mine || ((*(unsigned*)(e + 0x1c) >> 4) & 1))
            *p7 = 1;
        return;
    }
    unsigned char type = e[0x36] & 7;
    if (type == 4) {
        unsigned f = *(unsigned*)(e + 0x140);
        if ((f & 0x100) && 0.66f > *(float*)(*(char**)(e + 0x14) + 0x28)) {
            *p4 = 1;
            *(char**)(e + 0x128) = v;
        } else if (*(unsigned short*)(e + 0x22) >= 0x176 && *(unsigned short*)(e + 0x22) <= 0x17d) {
            *p4 = 1;
        } else if (e[0x13c] == 3 || (f & 0x40) || !((CEntityQ_710*)e)->Func_468240()) {
            short m = *(short*)(v + 0x22);
            if (m == 0x196 || m == 0x1e6 || m == 0x212) {
                if (mine || ((*(unsigned*)(e + 0x1c) >> 4) & 1))
                    *p7 = 1;
            } else if ((unsigned char)e[0x144] < 0x14 && *(int*)(v + 0x590) != 9) {
                float* box = ((CEntityQ_710*)e)->GetColModel();
                if (1.0f > box[3] && 1.0f > box[4] && 1.0f > box[5]) {
                    CMatrix m;
                    m.m_attached = 0;
                    m.m_ownsAttached = 0;
                    CVector size;
                    size.x = box[3] - box[0];
                    size.y = box[4] - box[1];
                    size.z = box[5] - box[2];
                    CVector t;
                    CVector w = *MulMatVec_710(&t, *(CMatrix**)(e + 0x14), &size);
                    CVector* mp = *(char**)(v + 0x14) ? (CVector*)(*(char**)(v + 0x14) + 0x30) : (CVector*)(v + 4);
                    if (w.z < mp->z)
                        *p5 = 1;
                    else {
                        m.Func_5b1e10(InvertMatrix_710(*(CMatrix**)(v + 0x14), &m));
                        if (0.0f > MulMatVec_710(&t, &m, &w)->z)
                            *p5 = 1;
                    }
                    m.Func_5b1130();
                }
            }
        }
        if (*p5 || *p4 || *p7)
            return;
        if ((*(unsigned*)(e + 0x1c) >> 4) & 1)
            *p6 = 1;
        return;
    }
    short em = *(short*)(e + 0x22), vm = *(short*)(v + 0x22);
    if (em == 0x1b9 || em == 0x234 || em == 0x252 ||
        ((vm == 0x1b9 || vm == 0x234 || vm == 0x252) && (type == 2 || type == 3))) {
        *p5 = 1;
        *(unsigned*)(v + 0x40) |= 0x1000;
        return;
    }
    if (e == *(char**)(v + 0x4c4) || e == *(char**)(v + 0x4c8)) {
        *(unsigned*)(v + 0x40) |= 0x1000;
        *p7 = 1;
        return;
    }
    if ((*(unsigned*)(e + 0x1c) >> 4) & 1)
        *p6 = 1;
}


extern void* gModelInfos_710[];   // 0xb12818
extern char g_bc5b34_710;         // 0xbc5b34
extern char g_bc5b35_710;         // 0xbc5b35
char Func_4d2ca0_710(int id);     // 0x4d2ca0
// model, plate texture, colours from 0xbc5b34/5, +0x488 from the model; flag 0x80 at +0x42c for models
// 441 464 465 501 564; +0x513 1 / 2 / 3 for 476 513 / 511 / 520 576
// 0x710b50
void CVehicle::SetModelIndex(int id) {
    CEntity::SetModelIndex(id);
    char* v = (char*)this;
    ((CVehicle_70b*)this)->Func_70b0a0((char*)gModelInfos_710[id]);
    v[0x438] = g_bc5b34_710;
    v[0x439] = g_bc5b35_710;
    v[0x488] = Func_4d2ca0_710(id);
    switch (m_modelIndex) {
    case 0x1b9: case 0x1d0: case 0x1d1: case 0x1f5: case 0x234:
        v[0x42c] |= 0x80;
        break;
    default:
        v[0x42c] &= 0x7f;
    }
    switch (m_modelIndex) {
    case 0x1dc: case 0x201:
        v[0x513] = 1;
        return;
    case 0x1ff:
        v[0x513] = 2;
        return;
    case 0x208: case 0x240:
        v[0x513] = 3;
    }
}


// ---- one wheel's friction / drive force (0x710d00); flags 0xcb9458 / 0xcb9459 / 0xcb945a are
// static bools of the original (0xcb9458 only ever set here)
extern char g_cb9458_710;          // 0xcb9458
extern char g_cb9459_710;          // 0xcb9459 (driving: no brake, some thrust)
extern char g_cb945a_710;          // 0xcb945a (braking)
extern float gWheelSlipK_94ba04;   // 0x94ba04
extern float gWheelSkidK_94ba00;   // 0x94ba00
extern float gWheelRandA_94b9f4;   // 0x94b9f4
extern float gWheelRandMax_94b9f8; // 0x94b9f8
extern float gBrakeBase_caca14;    // 0xcaca14
CVector* CrossProduct_710(CVector* out, CVector* a, CVector* b); // 0x5b3220
struct CPhysF_710 { void ApplyMoveForce(CVector f); void ApplyTurnForce(CVector f, CVector p); }; // 0x5539e0, 0x553a40
struct CVehicle_710d {
    void Func_710d00(CVector* fwd, CVector* right, CVector* speed, CVector* point, int numWheels, float thrust,
                     float brake, float adhesion, char wheel, int unused, int* state, short surface);
};
// 0x710d00
void CVehicle_710d::Func_710d00(CVector* fwd, CVector* right, CVector* speed, CVector* point, int numWheels,
                                float thrust, float brake, float adhesion, char wheel, int, int* state, short surface) {
    char* v = (char*)this;
    char* handling = *(char**)(v + 0x384);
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
    adhesion = gTimeStep_70b * adhesion;
    if (*state != 0) {
        g_cb9458_710 = 1;
        adhesion = *(float*)(handling + 0xa4) * adhesion;
        if (*state == 1 && ((unsigned char)v[0x36] >> 3 == 0 || (unsigned char)v[0x36] >> 3 == 8)) {
            float a = fabsf(*(float*)(v + 0x49c));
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
            float st = fabsf(*(float*)(v + 0x49c));
            if (st < 0.01f) {
                if (*(int*)(v + 0x590) == 9)
                    brake = (float)(gBrakeBase_caca14 * 0.6000000238418579 / (*(float*)(handling + 4) + 200.0));
                else if (*(int*)(v + 0x594) == 4)
                    brake = 0.0f;
                else if (*(float*)(handling + 4) < 500.0)
                    brake = (float)(gBrakeBase_caca14 * 0.10000000149011612 / *(float*)(handling + 4));
                else {
                    double b = gBrakeBase_caca14;
                    if (*(short*)(v + 0x22) == 0x1b9)
                        b = b * 0.20000000298023224;
                    brake = (float)(b / *(float*)(handling + 4));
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
        float h = *(float*)(handling + 0xa4);
        if (g_cb9458_710)
            h = 1.0f;
        else if (*state == 1 && ((unsigned char)v[0x36] >> 3 == 0 || (unsigned char)v[0x36] >> 3 == 8)) {
            float a = fabsf(*(float*)(v + 0x49c));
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
    if (0.0f < *(float*)(handling + 0xc4)) {
        float k;
        bool any = true;
        if (g_cb945a_710)
            k = *(float*)(handling + 0xc4);
        else if (g_cb9459_710)
            k = (float)(*(float*)(handling + 0xc4) * 0.5);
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
    float mass = *(float*)(v + 0x8c);
    CVector c;
    CrossProduct_710(&c, point, &adir);
    float k = mass * len1;
    float c2 = c.x * c.x + c.y * c.y + c.z * c.z;
    float imp = (float)(1.0 / (c2 / *(float*)(v + 0x90) + 1.0 / *(float*)(v + 0x8c)));
    imp = imp * len2;
    CVector mf;
    mf.x = k * dir.x;
    mf.y = dir.y * k;
    mf.z = k * dir.z;
    CVector tf;
    tf.x = imp * adir.x;
    tf.y = adir.y * imp;
    tf.z = imp * adir.z;
    ((CPhysF_710*)this)->ApplyMoveForce(mf);
    ((CPhysF_710*)this)->ApplyTurnForce(tf, *point);
}


struct CVehicleModel_712 { bool Func_7124a0(); }; // placeholder view of CVehicle
// models 407 416 423 and those of 0x70c4c0 (427 430 433 490 523 528 596-599 601; not 432)
// 0x7124a0
bool CVehicleModel_712::Func_7124a0() {
    switch (*(short*)((char*)this + 0x22)) {
    case 407: case 416: case 423:
        return true;
    case 432:
        return false;
    case 427: case 430: case 433: case 490: case 523: case 528:
    case 596: case 597: case 598: case 599: case 601:
        return true;
    }
    return false;
}

#include "ColModel_41a.h"
struct CVehicleSC_7196 { bool Func_719630(); };
extern CVehicleSC_7196* gSpecialColVehicles_cb92d8[4]; // 0xcb92d8 (vehicles with their own col model copy)
extern CColModel_41a gColModel_cb9338[4];        // 0xcb9338
extern float gSpecialColVals_cb9238[4][10];      // 0xcb9238 (+0 100, +0x10..+0x1c zeroed)
void Func_417120_7196(CColModel_41a* c);         // 0x417120
struct CColModelOps_7196 {
    void Func_41a5a0();                          // 0x41a5a0
    void Func_41a540(void* src);                 // 0x41a540 copied from src
};
struct CEntityRef_7196 { void RegisterReference(CVehicleSC_7196** ref); }; // 0x568e60
extern char* gModelInfos_7196[];                 // 0xb12818
// a special col model slot for the vehicle (+0x48b; flag 0x4000000 of +0x40): kept if it has one, else the
// first free of 4 gets a copy of its model's col model; false when all are used
// 0x719630
bool CVehicleSC_7196::Func_719630() {
    char* v = (char*)this;
    signed char k = v[0x48b];
    if (k > -1 && gSpecialColVehicles_cb92d8[k] == this)
        return true;
    int i;
    for (i = 0; i < 4; i++)
        if (!gSpecialColVehicles_cb92d8[i])
            break;
    if (i == 4)
        return false;
    *(unsigned*)(v + 0x40) |= 0x4000000;
    v[0x48b] = (char)i;
    gSpecialColVehicles_cb92d8[i] = this;
    ((CEntityRef_7196*)this)->RegisterReference(&gSpecialColVehicles_cb92d8[i]);
    CColModel_41a* c = &gColModel_cb9338[i];
    Func_417120_7196(c);
    if (!c->data)
        ((CColModelOps_7196*)c)->Func_41a5a0();
    ((CColModelOps_7196*)c)->Func_41a540(*(void**)(gModelInfos_7196[*(short*)(v + 0x22)] + 0x14));
    gSpecialColVals_cb9238[i][0] = 100.0f;
    gSpecialColVals_cb9238[i][4] = 0.0f;
    gSpecialColVals_cb9238[i][5] = 0.0f;
    gSpecialColVals_cb9238[i][6] = 0.0f;
    gSpecialColVals_cb9238[i][7] = 0.0f;
    return true;
}

// ---- the driver's steering / idle anims (0x719710)
char* RpAnimBlendClumpGetAssociation_719(void* clump, int id);            // 0x4e07c0
char* BlendAnimation_719(void* clump, int group, int id, float delta);     // 0x4de870
float GetStatValue_719(int stat);                                         // 0x56f540
struct CPedD_719 { bool Func_5fb9a0(); };                                 // 0x5fb9a0
extern int gDriveAnimSets_94ba54[][4];  // 0x94ba54 (sets of 4 anim ids, 0x10 each)
extern char gHandlingFlags_cb9470[][0x94]; // 0xcb9470 (+0 flags; indexed by handling +0xde)
extern unsigned char gActiveCam_719;    // 0xbfc4a1
extern char gCams_719[][0x238];         // 0xbfc5bc (+0xc mode, +0x28 int)
// 0x719710
void CVehicle::Vfunc46(int a0, int a1) {
    char* v = (char*)this;
    char* ped = (char*)a0;
    if (*(unsigned*)(v + 0x1c) & 0x20000)
        return;
    if (!((CPedD_719*)ped)->Func_5fb9a0())
        return;
    void* clump = *(void**)(ped + 0x18);
    char* a = RpAnimBlendClumpGetAssociation_719(clump, 0xbd);
    if ((char)a1)
        a = BlendAnimation_719(*(void**)(ped + 0x18), 0, 0xbd, 4.0f);
    if (a)
        return;
    float sp = sqrtf(m_moveSpeed[1] * m_moveSpeed[1] + m_moveSpeed[0] * m_moveSpeed[0] + m_moveSpeed[2] * m_moveSpeed[2]);
    char* handling = *(char**)(v + 0x384);
    int* set;
    if (v[0x429] & 8)
        set = gDriveAnimSets_94ba54[0];
    else if (*(int*)(v + 0x590) == 5 && !(*(unsigned*)(handling + 0xcc) & 0x400))
        set = gDriveAnimSets_94ba54[1];
    else {
        unsigned f = *(unsigned*)gHandlingFlags_cb9470[*(unsigned char*)(handling + 0xde)];
        if ((f >> 2) & 1)
            set = gDriveAnimSets_94ba54[9];
        else if ((f >> 3) & 1)
            set = gDriveAnimSets_94ba54[8];
        else if (!(GetStatValue_719(0xa0) < 100.0))
            set = sp > 0.4000000059604645 ? gDriveAnimSets_94ba54[6] : gDriveAnimSets_94ba54[7];
        else if (GetStatValue_719(0xa0) < 50.0)
            set = sp > 0.4000000059604645 ? gDriveAnimSets_94ba54[2] : gDriveAnimSets_94ba54[3];
        else
            set = sp > 0.4000000059604645 ? gDriveAnimSets_94ba54[4] : gDriveAnimSets_94ba54[5];
    }
    char* a0n = RpAnimBlendClumpGetAssociation_719(*(void**)(ped + 0x18), set[0]);
    char* a1n = RpAnimBlendClumpGetAssociation_719(*(void**)(ped + 0x18), set[1]);
    char* a2n = RpAnimBlendClumpGetAssociation_719(*(void**)(ped + 0x18), set[2]);
    char* a3n = RpAnimBlendClumpGetAssociation_719(*(void**)(ped + 0x18), set[3]);
    if (!a0n) {
        if (RpAnimBlendClumpGetAssociation_719(*(void**)(ped + 0x18), 0x3c))
            BlendAnimation_719(*(void**)(ped + 0x18), 0, set[0], 4.0f);
        return;
    }
    if (1.0f > *(float*)(a0n + 0x18))
        return;
    char* cam = gCams_719[gActiveCam_719];
    if (a3n && *(short*)(cam + 0xc) == 0x10 && *(int*)(cam + 0x28) == 1)
        *(float*)(a3n + 0x1c) = -1000.0f;
    char* look = RpAnimBlendClumpGetAssociation_719(*(void**)(ped + 0x18), 0x4a);
    if (!look) {
        look = RpAnimBlendClumpGetAssociation_719(*(void**)(ped + 0x18), 0x4b);
        if (!look) {
            look = RpAnimBlendClumpGetAssociation_719(*(void**)(ped + 0x18), 0x4c);
            if (!look)
                look = RpAnimBlendClumpGetAssociation_719(*(void**)(ped + 0x18), 0x4d);
        }
    }
    if (!(v[0x429] & 8) && 0.0f > *(float*)(v + 0x49c) && !look &&
        ((CVehicle_70b*)this)->Func_70b040() != 3 && ((CVehicle_70b*)this)->Func_70b040() != 5) {
        if (*(short*)(cam + 0xc) == 0x10 && *(int*)(cam + 0x28) == 1)
            return;
        if (a3n) {
            if (!(1.0f > *(float*)(a3n + 0x18)))
                return;
            if (0.0f < *(float*)(a3n + 0x1c))
                return;
        }
        BlendAnimation_719(*(void**)(ped + 0x18), 0, set[3], 4.0f);
        return;
    }
    float s = *(float*)(v + 0x494);
    if (s == 0.0f || look) {
        if (a1n)
            *(float*)(a1n + 0x1c) = -4.0f;
        if (a2n)
            *(float*)(a2n + 0x1c) = -4.0f;
        if (a3n)
            *(float*)(a3n + 0x1c) = -4.0f;
        return;
    }
    if (0.0f < s) {
        float t = (float)(s / 0.6100000143051147);
        if (t < 0.0f)
            t = 0.0f;
        else if (1.0f < t)
            t = 1.0f;
        if (a2n) {
            *(float*)(a2n + 0x18) = 0.0f;
            *(float*)(a2n + 0x1c) = 0.0f;
        }
        if (a1n) {
            *(float*)(a1n + 0x18) = t;
            *(float*)(a1n + 0x1c) = 0.0f;
        } else
            BlendAnimation_719(*(void**)(ped + 0x18), 0, set[1], 4.0f);
    } else {
        float t = (float)(s / -0.6100000143051147);
        if (t < 0.0f)
            t = 0.0f;
        else if (1.0f < t)
            t = 1.0f;
        if (a1n) {
            *(float*)(a1n + 0x18) = 0.0f;
            *(float*)(a1n + 0x1c) = 0.0f;
        }
        if (a2n) {
            *(float*)(a2n + 0x18) = t;
            *(float*)(a2n + 0x1c) = 0.0f;
        } else
            BlendAnimation_719(*(void**)(ped + 0x18), 0, set[2], 4.0f);
    }
    if (a3n)
        *(float*)(a3n + 0x1c) = -4.0f;
}


struct CVehicleSlot_71c { char d[0xa18]; };
// Out-of-line ObjectPool<0xa18>::New (Pool.h) for the vehicle pool.
// 0x71cf20 target: ?New@?$ObjectPool@UCVehicleSlot_71c@@@@QAEPAUCVehicleSlot_71c@@XZ
template CVehicleSlot_71c* ObjectPool<CVehicleSlot_71c>::New();
extern ObjectPool<CVehicleSlot_71c>* gVehiclePool_71d; // 0xc018ac

// ---- CVehicle dtor (callees by address, layout by offset)
void Func_4633e0_71c(CVehicle* v);             // 0x4633e0
void Func_766090_71c(int slot);                // 0x766090
struct CEntityDel_71c { void Func_543910(); }; // 0x543910
void Func_5a52d0_71c(int type, int handle);    // 0x5a52d0
struct CFire_71c { void Func_549220(); };      // 0x549220
struct CFxManager_71c { void DestroyFx(void* fx); }; // 0x4b0db0
extern CFxManager_71c gFxManager_71c;          // 0xb12650
void RwTextureDestroy_71c(void* t);            // 0x828060
int Func_56c110_71c(void* p);                  // 0x56c110
struct CRec_c09ae0_71c { void Func_56c930(); char pad[0x328]; }; // 0x56c930
extern CRec_c09ae0_71c gRecs_c09ae0_71c[];     // 0xc09ae0
void Func_4408d0_71c(CVehicle* v, int a);      // 0x4408d0
extern int g_9e0be8_71c;                       // 0x9e0be8
extern int g_9e0bec_71c;                       // 0x9e0bec
extern int g_cb92d8_71c[];                     // 0xcb92d8
extern char gVtbl_CAEVehicleAudioEntity_8ad618[]; // 0x8ad618
extern char gVtbl_CAEAudioEntity_8a3170[];        // 0x8a3170
struct CAEVehAudio_71c { void Func_507550(); };   // 0x507550
struct CAESound_71c { void Func_4fefa0(); };      // 0x4fefa0 (dtor of the member at +0x184)
struct CAEBase_71c { void Func_4fb500(); };       // 0x4fb500 (dtor of the member at +0x8)
// 0x71cff0
CVehicle::~CVehicle() {
    char* v = (char*)this;
    Func_4633e0_71c(this);
    *(short*)(v + 0x45c) = 0;
    if (*(short*)(v + 0x598) != -1) {
        *(int*)(v + 0x59c) = 0;
        Func_766090_71c(*(short*)(v + 0x598));
        *(short*)(v + 0x598) = -1;
        *(short*)(v + 0x59a) = -1;
    }
    ((CVehicle_70b3*)this)->Func_70dcb0();
    ((CEntityDel_71c*)this)->Func_543910();
    int idx = (char(*)[0xa18])v - (char(*)[0xa18])gVehiclePool_71d->objects;
    Func_5a52d0_71c(1, *(unsigned char*)&gVehiclePool_71d->flags[idx] + (idx << 8));
    typedef void (__thiscall* VF)(void*);
    char* drv = *(char**)(v + 0x460);
    if (drv)
        (*(VF*)(*(char**)drv + 0x54))(drv);
    for (unsigned short i = 0; i < (unsigned char)v[0x488]; i++) {
        char* p = ((char**)(v + 0x464))[i];
        if (p)
            (*(VF*)(*(char**)p + 0x54))(p);
    }
    if (*(char**)(v + 0x490)) {
        ((CFire_71c*)*(char**)(v + 0x490))->Func_549220();
        *(char**)(v + 0x490) = 0;
    }
    Func_4257d0_710(this, 1);
    if (v[0x428] & 2) {
        g_9e0be8_71c -= 1;
        v[0x428] &= 0xfd;
    }
    if (v[0x428] & 4) {
        g_9e0bec_71c -= 1;
        v[0x428] &= 0xfb;
    }
    if (v[0x48b] > -1) {
        g_cb92d8_71c[v[0x48b]] = 0;
        v[0x48b] = (char)0xff;
    }
    for (int k = 0; k < 3; k++)
        if (((void**)(v + 0x578))[k]) {
            gFxManager_71c.DestroyFx(((void**)(v + 0x578))[k]);
            ((void**)(v + 0x578))[k] = 0;
        }
    if (*(void**)(v + 0x588)) {
        RwTextureDestroy_71c(*(void**)(v + 0x588));
        *(void**)(v + 0x588) = 0;
    }
    int r = Func_56c110_71c(v + 0x1d);
    if (r >= 0)
        gRecs_c09ae0_71c[r].Func_56c930();
    if (!(*(unsigned*)(v + 0x40) & 0x20000000) && *(float*)(v + 0x4c0) < 250.0)
        Func_4408d0_71c(this, 0);
    // the audio entity member (+0x138): its inline dtor
    char* a = v + 0x138;
    *(char**)a = gVtbl_CAEVehicleAudioEntity_8ad618;
    if (a[0xa4])
        ((CAEVehAudio_71c*)a)->Func_507550();
    ((CAESound_71c*)(a + 0x184))->Func_4fefa0();
    *(char**)a = gVtbl_CAEAudioEntity_8a3170;
    ((CAEBase_71c*)(a + 8))->Func_4fb500();
}
// CVehicle's operator new: a vehicle pool slot
// 0x71d270
void* VehicleNew_71d270(unsigned size) { return gVehiclePool_71d->New(); }


// a list node (the {0, 0} pair 0x4b02c0) with a cleared +0x8; placeholder
struct CNode_71e570 : CPair_4b02c0 {
    CNode_71e570();
};

// whether p is a live vehicle of the pool that is a train (type 8) or has +0xb0 set
// 0x71df70
bool IsValidVehicle_71df70(char* p) {
    int i = (char(*)[0xa18])p - (char(*)[0xa18])gVehiclePool_71d->objects;
    if (i < 0 || i >= gVehiclePool_71d->size || gVehiclePool_71d->flags[i].free)
        return false;
    if (*(int*)(p + 0x590) == 8 || *(int*)(p + 0xb0) != 0)
        return true;
    return false;
}


// CVehicle's operator delete: back into the vehicle pool
// 0x71d2e0
void VehicleDelete_71d2e0(void* p) { gVehiclePool_71d->Delete((CVehicleSlot_71c*)p); }
// 0x71e570
CNode_71e570::CNode_71e570() { field_8 = 0; }

// 128 entries of 0x34 (nodes first), a free list and a second list after them, and a count
// (object 0xcba5c8, initialised by the game init paths 0x54bbb8 / 0x5d789d)
struct CEntryPool_71e {
    bool Init();
    int Func_71e790();                           // 0x71e790 picks a type
    bool Func_71ec60(int type, CVector p);       // 0x71ec60
    void Update(float t);
    char entries[128][0x34];   // +0x0
    CList_4b0300 freeList;     // +0x1a00
    CList_4b0300 usedList;     // +0x1a0c
    int count;                 // +0x1a18
};
// every entry onto the free list
// 0x71e6d0
bool CEntryPool_71e::Init() {
    for (int i = 0; i < 128; i++)
        freeList.AddToFront((CListNode_4b0300*)entries[i]);
    count = 0;
    return true;
}

struct CPoolEntry_71e { bool Func_71e8c0(int type, CVector* p, void* leader, float a, float b); void Func_71ee20(float t); }; // 0x71e8c0, 0x71ee20
struct CListCount_71e { int GetCount(); };  // 0x4b03d0
void WorldRemove_707_71e(char* e);          // 0x57c480
struct CDeletable_71e { virtual void Delete(int flags); };
struct CCamVis_71e { bool IsSphereVisible(CVector* c, float r); }; // 0x421f00
extern CCamVis_71e gCameraVis_71e;          // 0xbfc448
extern CPlaceable gCamera_71e;              // 0xbfc448
extern char gEntryTypes_94bbf8[][0x2c];     // 0x94bbf8 (+4: count range, low / high byte)
extern short g_c41b10_71e;                  // 0xc41b10
extern CList_4b0300 gEntryFree_cbbfc8;      // 0xcbbfc8 (this pool's free list)
extern CList_4b0300 gEntryUsed_cbbfd4;      // 0xcbbfd4 (this pool's used list)
bool Func_724f70_71e(CVector* p, float* level, float* b, int c); // 0x724f70
int RandomRange_71e(int lo, int hi);        // 0x407320
// every second (player stat +0x8e above 50, free entries left): a group placed 25..40 ahead in deep
// water out of view; every used entry updated, finished ones (+0xd) freed with their object
// 0x71f760
void CEntryPool_71e::Update(float t) {
    if (*(unsigned char*)(*(char**)((char*)FindPlayerPed_70b(0) + 0x480) + 0x8e) > 0x32 &&
        (int)(gTimeMs_710 - count) > 1000 && ((CListCount_71e*)&freeList)->GetCount() > 0) {
        count = gTimeMs_710;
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
        CVector* c = gCamera_71e.m_matrix ? &gCamera_71e.m_matrix->pos : (CVector*)&gCamera_71e.m_placement;
        p.x = c->x + p.x;
        p.y = c->y + p.y;
        p.z = c->z + p.z;
        float level, b;
        if (!gCameraVis_71e.IsSphereVisible(&p, 3.0f) && Func_724f70_71e(&p, &level, &b, 0) && 4.5f < level) {
            int type = Func_71e790();
            if (Func_71ec60(type, p)) {
                char info[0x2c];
                memcpy(info, gEntryTypes_94bbf8[type], 0x2c);
                unsigned range = *(unsigned*)(info + 4);
                int n = RandomRange_71e(range & 0xff, (range >> 8) & 0xff);
                if (((CListCount_71e*)&freeList)->GetCount() < n)
                    n = ((CListCount_71e*)&freeList)->GetCount();
                void* leader = 0;
                for (int i = 0; i < n; i++) {
                    CListNode_4b0300* e = freeList.RemoveHead();
                    if (((CPoolEntry_71e*)e)->Func_71e8c0(type, &p, leader, b, level))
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
    for (CListNode_4b0300* e = usedList.head; e;) {
        CListNode_4b0300* next = *(CListNode_4b0300**)((char*)e + 4);
        ((CPoolEntry_71e*)e)->Func_71ee20(t);
        e = next;
    }
    for (CListNode_4b0300* e = usedList.head; e;) {
        CListNode_4b0300* next = *(CListNode_4b0300**)((char*)e + 4);
        char* r = (char*)e;
        if (r[0xd]) {
            gEntryUsed_cbbfd4.Remove(e);
            gEntryFree_cbbfc8.AddToFront(e);
            WorldRemove_707_71e(*(char**)(r + 8));
            if (*(char**)(r + 8))
                ((CDeletable_71e*)*(char**)(r + 8))->Delete(1);
            *(char**)(r + 8) = 0;
            g_c41b10_71e -= 1;
        }
        e = next;
    }
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_94b9c8; // 0x94b9c8
// 0x89c830 target: ??__Eg_cb9220@@YAXXZ
float g_cb9220 = g_94b9c8 * 10.0; // 0xcb9220
extern float g_94bb2c; // 0x94bb2c
// 0x89c850 target: ??__Eg_cb9320@@YAXXZ
float g_cb9320 = g_94bb2c * 10.0; // 0xcb9320

// global collision models (static initializers)
#include "ColModel_41a.h"
// 0x89c870 target: ??__EgColModel_cb9338@@YAXXZ
// 0x89de80 target: ??__FgColModel_cb9338@@YAXXZ
CColModel_41a gColModel_cb9338[4]; // 0xcb9338
// 0x89c8a0 target: ??__EgColModel_cb93f8@@YAXXZ
// 0x89dea0 target: ??__FgColModel_cb93f8@@YAXXZ
CColModel_41a gColModel_cb93f8; // 0xcb93f8
