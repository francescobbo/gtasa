#include "unk/CUnk_71fa50.h"
#include "unk/CVehicleFlags4a8_70d.h"

#include "Automobile.h"
#include "Heli.h"
#include "Plane.h"
#include "Fire.h"
#include "EntityDel.h"
#include "Bike.h"

#include "Ped.h"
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
#include "Unk_548b80.h"
#include "Fx.h"
#include "Unk_56061a.h"
extern float gTimeStep; // 0xc0fd50
// collision sub-steps for this frame from the distance moved (bike type 9 finer); *a0 when even the
// widest axis moves less than its size, *a1 when between 1 and 2 sizes
// 0x70ad60
unsigned char CVehicle::GetCollisionSubSteps(int a0, int a1) {
    char* v = (char*)this;
    unsigned char n = 1;
    if (!(v[0x40] & 4)) {
        float* sp = m_moveSpeed;
        float s2 = (sp[1] * sp[1] + sp[0] * sp[0] + sp[2] * sp[2]) * gTimeStep * gTimeStep;
        if (0.16f <= s2) {
            float d = sqrt(s2);
            if ((v[0x36] & 0xf8) == 0) {
                if (this->m_nVehicleType == 9)
                    n = (unsigned char)ceil(d / 0.15000000596046448);
                else
                    n = (unsigned char)ceil(d / 0.20000000298023224);
            } else if (s2 <= 0.32f)
                n = (unsigned char)ceil(d / 0.4000000059604645);
            else
                n = (unsigned char)ceil(d / 0.30000001192092896);
            float* box = (float*)(((CEntity*)this)->GetColModel());
            float* m = (*(float**)&this->m_matrix);
            float f = gTimeStep * fabsf(m[4] * sp[0] + m[5] * sp[1] + m[6] * sp[2]) / (box[4] - box[1]);
            float g = fabsf(m[1] * sp[1] + sp[0] * m[0] + m[2] * sp[2]) * gTimeStep / (box[3] - box[0]);
            if (f <= g)
                f = g;
            g = fabsf(m[9] * sp[1] + sp[0] * m[8] + m[10] * sp[2]) * gTimeStep / (box[5] - box[2]);
            if (f <= g)
                f = g;
            if (this->m_nVehicleType == 9)
                f = f * 1.5;
            if (1.0f <= f) {
                if (f < 2.0f)
                    *(bool*)a1 = true;
            } else
                *(bool*)a0 = true;
        }
    }
    return n;
}

// CVehicle placeholder views (this = vehicle); offsets from the code
// a handling flag nibble (+0xcc bits 24-27 of the handling at +0x384) as 1..5, else 0
// 0x70b040
int CVehicle::Func_70b040() {
    switch (*(unsigned*)((*(char**)&this->m_pHandlingData) + 0xcc) & 0xf000000) {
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

struct CVehicleModelInfo_70b {
    char* Func_4d2c60();                // 0x4d2c60
    void Func_4d2c70(const char* name); // 0x4d2c70
};
char* CreatePlateTexture(const char* text, char type); // 0x732c10
// the vehicle's plate texture (+0x588): a new one from the model's plate text (then cleared), else the
// model's dictionary texture referenced; false without a model dictionary (+0x24)
// 0x70b0a0
bool CVehicle::Func_70b0a0(char* mi) {
    char* v = (char*)this;
    this->field_588 = 0;
    if (*(void**)(mi + 0x24) != 0) {
        char* text = ((CVehicleModelInfo_70b*)mi)->Func_4d2c60();
        if (text) {
            char type = mi[0x31];
            this->field_588 = CreatePlateTexture(text, type);
            ((CVehicleModelInfo_70b*)mi)->Func_4d2c70(0);
            mi[0x31] = (char)0xff;
            return true;
        }
        char* t = **(char***)(mi + 0x24);
        (*(int*)(t + 0x54))++;
        this->field_588 = t;
        return true;
    }
    return false;
}

void RwTextureDestroy(void* texture); // 0x828060
// 0x70b120
void CVehicle::ClearVehicleTexture_70b120() {
    void*& texture = this->field_588;
    if (texture) {
        RwTextureDestroy(texture);
        texture = 0;
    }
}

struct CVehicle_70b1 {
    bool Func_70b150();
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x460];
    char* field_460; // +0x460
};
// whether the vehicle takes a new occupant: not while +0x485 / +0x487, the driver and passengers (when
// any) not dead (+0x484 2) and of ped types 0x32 / 0x37, and +0x4a4 not 2 or 4
// 0x70b150
bool CVehicle_70b1::Func_70b150() {
    char* v = (char*)this;
    if (v[0x485])
        return false;
    if (v[0x487])
        return false;
    char* d = this->field_460;
    if (d && (d[0x484] == 2 || (*(int*)(d + 0x530) != 0x32 && *(int*)(d + 0x530) != 0x37)))
        return false;
    for (unsigned int i = 0; i < 8; i++) {
        char* p = ((char**)(v + 0x464))[i];
        if (!p)
            continue;
        if (p[0x484] == 2)
            return false;
        if (p && *(int*)(p + 0x530) != 0x32 && *(int*)(p + 0x530) != 0x37)
            return false;
    }
    switch ((unsigned char)v[0x4a4]) {
        case 1:
        case 3:
            return true;
        case 2:
        case 4:
            return false;
    }
    return true;
}

char* Func_631570_70b(char* veh, int a, int b, int c, int d, int e); // 0x631570 (creates a driver)
struct CVehicle_70bb {
    char* Func_70bab0(int a, int b, int c);
    bool Func_70bc60(char* ped);
    bool Func_70bcd0(char* ped); // 0x70bcd0
    bool Func_70be30();
    float Func_70b200(int type, CVector* a, CVector* b, float c);
    void Func_70d210(unsigned char id);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x14];
    char* field_14; // +0x14
    void* field_18; // +0x18
    char pad_1c[0x444];
    char* field_460; // +0x460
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

struct CVehicle_70b3 {
    void ProcessDelayedExplosion();
    void ProcessCarAlarm();
    void Func_70dcb0();
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x18];
    void* field_18; // +0x18
    char pad_1c[0x440];
    unsigned short field_45c; // +0x45c
    char pad_45e[0x80];
    unsigned short field_4de; // +0x4de
    int field_4e0;            // +0x4e0
    char pad_4e4[0x30];
    int field_514; // +0x514
};
// counts the +0x4de timer down by the frame time (ms); at 0 calls vtable +0xa4 (+0x4e0, 0)
// 0x70b320
void CVehicle_70b3::ProcessDelayedExplosion() {
    char* v = (char*)this;
    unsigned short t = this->field_4de;
    if (t == 0)
        return;
    unsigned d = (unsigned)(gTimeStep * 16.66666603088379);
    if (t <= d)
        this->field_4de = 0;
    else
        this->field_4de = (unsigned short)(t - d);
    if (this->field_4de <= 0)
        (*(void(__thiscall**)(void*, int, int))(*(char**)v + 0xa4))(v, this->field_4e0, 0);
}

struct CPhysForce_70b {
    void ApplyTurnForce(CVector f, CVector p); // 0x553a40
    void Func_685fd0(CVector f, CVector p);    // 0x685fd0
};
struct CVehicle_70b4 {
    bool Func_70b3a0(char* ped);
    bool Func_70b4e0(char* ped, unsigned char seat);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x14];
    float* field_14; // +0x14
    char pad_18[0x578];
    int field_590; // +0x590
}; // 0x70b3a0
// puts ped into passenger seat `seat` (if free) with a push on the vehicle (bikes: along their axes);
// vehicles with flag 2 at +0x429 go through 0x70b3a0
// 0x70b4e0
bool CVehicle_70b4::Func_70b4e0(char* ped, unsigned char seat) {
    char* v = (char*)this;
    if (v[0x429] & 2)
        return Func_70b3a0(ped);
    if (this->field_590 == 9) {
        float* m = this->field_14;
        CVector p;
        p.x = m[4] * -0.1;
        p.y = m[5] * -0.1;
        p.z = -0.1 * m[6];
        float k = (float)(*(float*)(ped + 0x8c) * -0.019999999552965164);
        CVector f;
        f.x = m[8] * k;
        f.y = m[9] * k;
        f.z = k * m[10];
        ((CPhysForce_70b*)v)->ApplyTurnForce(f, p);
    } else {
        float* m = this->field_14;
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
        ((CEntity*)ped)->RegisterReference((void**)(slot));
        v[0x484]++;
        return true;
    }
    return false;
}

struct CVehicle_70b63 {
    void Func_70b630(char* ped);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x590];
    int field_590; // +0x590
};
// takes ped out of its passenger seat (trains: all 8 seats searched)
// 0x70b630
void CVehicle_70b63::Func_70b630(char* ped) {
    char* v = (char*)this;
    if (!ped)
        return;
    if (this->field_590 == 6) {
        for (int i = 0; i < 8; i++) {
            char** slot = &((char**)(v + 0x464))[i];
            if (*slot == ped) {
                if (*slot)
                    ((CEntity*)*slot)->CleanUpOldReference((void**)(slot));
                *slot = 0;
                v[0x484]--;
                return;
            }
        }
        return;
    }
    if (!v[0x488])
        return;
    for (int i = 0; i < (unsigned char)v[0x488]; i++) {
        char** slot = &((char**)(v + 0x464))[i];
        if (*slot == ped) {
            if (*slot)
                ((CEntity*)*slot)->CleanUpOldReference((void**)(slot));
            *slot = 0;
            v[0x484]--;
            return;
        }
    }
}

struct CPlayerInfo_70b {
    void Func_561860(int a); // 0x561860
    char pad[0x190];
};
extern CPlayerInfo_70b gPlayers[2];       // 0xc100d0 (+0xb8 money, +0x150 max armour)
extern unsigned char gPlayerIndex;        // 0xc100bc
char* FindPlayerPed_70b(int n);           // 0x560ee0
void RequestModel_70b(int id, int flags); // 0x408b00
void IncrementStat(int a, float b);       // 0x572cd0
struct CPhysMove_70b {
    void ApplyMoveForce(CVector f); // 0x5539e0
};
struct CVehicle_70b6 {
    void SetDriver_70b6c0(char* ped);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x14];
    float* field_14; // +0x14
    char pad_18[0xa];
    short field_22; // +0x22
    char pad_24[0x56c];
    int field_590; // +0x590
};
// the driver (+0x460, referenced); with flag 0x80 at +0x428 and the player entering: the vehicle's
// one-time reward (health, money, armour, weapons by model); then the push of the ped getting in
// 0x70b6c0
void CVehicle_70b6::SetDriver_70b6c0(char* ped) {
    char* v = (char*)this;
    char** drv = (char**)(v + 0x460);
    if (*drv)
        ((CEntity*)*drv)->CleanUpOldReference((void**)(drv));
    *drv = ped;
    ((CEntity*)ped)->RegisterReference((void**)(drv));
    if ((v[0x428] & 0x80) && ped == FindPlayerPed_70b(-1)) {
        v[0x428] &= 0x7f;
        switch (this->field_22) {
            case 0x254:
            case 0x255:
            case 0x256:
            case 0x257:
                RequestModel_70b(0x15d, 2);
                v[0x428] |= 0x80;
                break;
            case 0x1a4:
            case 0x1b6:
                *(int*)(gPlayers[gPlayerIndex].pad + 0xb8) += 12;
                break;
            case 0x1a0:
                gPlayers[0].Func_561860(20);
                break;
            case 0x1ab: {
                unsigned char mx = *(unsigned char*)(gPlayers[0].pad + 0x150);
                *(float*)(ped + 0x548) = !((float)mx > *(float*)(ped + 0x548)) ? (float)mx : *(float*)(ped + 0x548);
                break;
            }
            case 0x1c9:
                if (!((CPed*)ped)->IsPlayer() || ((CPed*)ped)->CanPickUpWeapon(2, 1))
                    RequestModel_70b(0x14d, 2);
                break;
            case 0x24c:
                IncrementStat(0xf5, 40.0f);
                break;
        }
    }
    if (this->field_590 == 9) {
        float* m = this->field_14;
        float k = (float)(*(float*)(ped + 0x8c) * -0.019999999552965164);
        CVector f;
        f.x = k * m[8];
        f.y = m[9] * k;
        f.z = k * m[10];
        ((CPhysMove_70b*)v)->ApplyMoveForce(f);
        return;
    }
    float* vm = this->field_14;
    float* pm = *(float**)(ped + 0x14);
    CVector p;
    p.x = pm[12] - vm[12];
    p.y = pm[13] - vm[13];
    p.z = 0.0f;
    CVector f;
    f.x = f.y = 0.0f;
    f.z = (float)(*(float*)(ped + 0x8c) * -0.019999999552965164);
    ((CPhysForce_70b*)v)->ApplyTurnForce(f, p);
}

struct CPed_70b9 {
    bool IsPlayer();                                // 0x5fb9a0
    char CanPickUpWeapon(int wt, int b);            // 0x6262a0
    int GiveWeapon(int type, int ammo, int unused); // 0x602450
    void AddWeaponAmmo(int type, int ammo);         // 0x5fb2f0
    void CleanUpOldReference(CPed_70b9** ref);      // 0x568cf0
};
char* FindPlayerPed_70b9(int player); // 0x560ee0
void SetModelIsDeletable(int id);     // 0x40a060
extern char gStreamingLoaded[][0x14]; // 0x95c8b0: load state per model id
struct CVehicle_70b9 {
    void Func_70b9a0(int keepEngine);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x22];
    short field_22; // +0x22
};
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
        int m = this->field_22;
        if (m == 0x1c9) {
            if (gStreamingLoaded[0x14d][0] == 1) {
                if (p->CanPickUpWeapon(2, 1))
                    (*drv)->GiveWeapon(2, 1, 1);
                SetModelIsDeletable(0x14d);
            }
        } else if ((unsigned)(m - 0x254) <= 3 && gStreamingLoaded[0x15d][0] == 1) {
            if (v[0x428] & 0x80) {
                if (p->CanPickUpWeapon(0x19, 1)) {
                    (*drv)->GiveWeapon(0x19, 5, 1);
                    v[0x428] &= 0x7f;
                } else {
                    (*drv)->AddWeaponAmmo(0x19, 5);
                    v[0x428] &= 0x7f;
                }
            }
            SetModelIsDeletable(0x15d);
        }
    }
    if (*drv)
        (*drv)->CleanUpOldReference(drv);
    *drv = 0;
}

char* Func_631570_70bb(char* veh, int a, int b, int seat, int c, int d); // 0x631570
// the driver (+0x460); without one and with +0x4a4 == 1, one created first
// 0x70bab0
char* CVehicle_70bb::Func_70bab0(int a, int b, int c) {
    char* v = (char*)this;
    if (this->field_460)
        return this->field_460;
    char* r = 0;
    if (v[0x4a4] == 1) {
        Func_631570_70bb(v, 1, a, 0, b, c);
        r = this->field_460;
    }
    return r;
}

char* Func_631570_70bb(char* veh, int a, int b, int seat, int c, int d); // 0x631570
struct CVehicle_70bb2 {
    void Func_70b630(char* ped);
    char* Func_70bb00(int seat, int a, int b, int c);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x22];
    unsigned short field_22; // +0x22
    char pad_24[0x43c];
    char* field_460; // +0x460
    char* field_464; // +0x464
}; // 0x70b630
void RemovePed_62e8f0(char* ped); // 0x62e8f0
// the passenger in `seat`, else a new one (0x631570); not for seat 0 of models 420 438 409 (removes
// passenger 0 instead), and a new ped of the driver's or an earlier passenger's model is removed again
// (unless of ped types 6-16, 18, 19, or 20 with a in 14..23)
// 0x70bb00
char* CVehicle_70bb2::Func_70bb00(int seat, int a, int b, int c) {
    char* v = (char*)this;
    char* p = ((char**)(v + 0x464))[seat];
    if (p)
        return p;
    bool special = p != 0;
    unsigned short m = this->field_22;
    if (m == 0x1a4 || m == 0x1b6)
        special = true;
    if ((special || m == 0x199) && seat == 0) {
        Func_70b630(this->field_464);
        return 0;
    }
    char* ped;
    ped = Func_631570_70bb(v, 0, a, seat, b, c);
    int model = *(short*)(ped + 0x22);
    int type = *(int*)(ped + 0x598);
    if (type == 0x12 || type == 0x13 || type == 6 || (type >= 7 && type <= 0x10) || (type == 0x14 && a >= 0xe && a <= 0x17))
        return ped;
    char* drv = this->field_460;
    if (drv && *(short*)(drv + 0x22) == model) {
        Func_70b630(ped);
        RemovePed_62e8f0(ped);
        return 0;
    }
    for (int i = 0; i < seat; i++) {
        char* q = ((char**)(v + 0x464))[i];
        if (q && ped && q != ped && *(short*)(q + 0x22) == model) {
            Func_70b630(ped);
            RemovePed_62e8f0(ped);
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

// 0x70bc90
bool CVehicle::PassengerMatchesModel_70bc90(int model) {
    int i = 0;
    CPed** passenger = (CPed**)((char*)this + 0x464);
    for (; i < 8; ++i, ++passenger) {
        if (*passenger && (*passenger)->m_modelIndex == model)
            return true;
    }
    return false;
}

// ped (non-null) is the driver (+0x460)
// 0x70bcd0
bool CVehicle_70bb::Func_70bcd0(char* ped) {
    if (!ped)
        return false;
    bool r = ped == this->field_460;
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
bool CVehicle_70bb::Func_70be30() {
    CVector up = *(CVector*)(this->field_14 + 0x20);
    if (up.z <= (double)-0.9f)
        return true;
    return false;
}

struct CVehicle_70be7 {
    bool Func_70be70();
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x14];
    char* field_14; // +0x14
};
// whether the matrix's right vector is level enough: right.z >= 0.8 or <= -0.8 counts too (sic)
// 0x70be70
bool CVehicle_70be7::Func_70be70() {
    CVector r = *(CVector*)this->field_14;
    if (!(r.z < 0.8) || r.z <= -0.8)
        return true;
    return false;
}

// whether the ped may open the vehicle's doors: not with door lock state (+0x4f8) 2, 4, 5 or 7, and not a
// player with state 3
struct CVehicle_70bec {
    bool Func_70bec0(CPed* ped);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x4f8];
    int field_4f8; // +0x4f8
};
// 0x70bec0
bool CVehicle_70bec::Func_70bec0(CPed* ped) {
    int lock = this->field_4f8;
    if (lock == 2 || lock == 5 || lock == 4 || lock == 7)
        return false;
    if (ped->IsPlayer() && this->field_4f8 == 3)
        return false;
    return true;
}

// models 427 430 432 433 490 523 528 596-599 601 (0x70c4c0's jump table)
// counts the +0x45c timer (0xffff: none) down by the frame time; at 0 also clears +0x514
// 0x70c310
void CVehicle_70b3::ProcessCarAlarm() {
    char* v = (char*)this;
    unsigned short t = this->field_45c;
    if (t == 0 || t == 0xffff)
        return;
    double d = gTimeStep / 50.0 * 1000.0;
    if (t < (unsigned)d) {
        t = 0;
        this->field_45c = t;
        this->field_514 = t;
        return;
    }
    this->field_45c = t - (short)d;
}

extern int gCount_9e0bd8_70c; // 0x9e0bd8 vehicles with +0x428 bit 0
struct CVehicleF_70c {
    void Func_70c480(int on);
};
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

struct CVehicleModel_70c {
    bool Func_70c4c0();
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x22];
    short field_22; // +0x22
}; // placeholder view of CVehicle
// 0x70c4c0
bool CVehicleModel_70c::Func_70c4c0() {
    switch (this->field_22) {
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

struct CVehicle_57f {
    void Func_70c5b0();
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x490];
    CUnk_549a70* field_490; // +0x490
    char pad_494[0x2c];
    float field_4c0; // +0x4c0
    char pad_4c4[0xcc];
    int field_590; // +0x590
    char pad_594[0x350];
    float field_8e4; // +0x8e4
};
struct CVehicleEngineDamage_70c {
    int Func_6f55c0();           // 0x6f55c0
    void Func_6f55a0(int state); // 0x6f55a0
};

// 0x70c5b0
void CVehicle_57f::Func_70c5b0() {
    char* vehicle = (char*)this;
    if (((unsigned char)vehicle[0x36] & 0xf8) != 0x28) {
        float& health = this->field_4c0;
        health = health > 300.0f ? health : 300.0f;
    }
    CUnk_549a70*& fire = this->field_490;
    if (fire) {
        fire->flags &= 0xfd;
        fire->Func_549220();
        fire = 0;
    }
    if (this->field_590 == 0) {
        CVehicleEngineDamage_70c* damage = (CVehicleEngineDamage_70c*)(vehicle + 0x5a0);
        if ((unsigned)damage->Func_6f55c0() >= 225)
            damage->Func_6f55a0(215);
        this->field_8e4 = 0.0f;
    }
}

void ShowGarageMessage(const char* key, short num1, unsigned short time, short num2); // 0x44aa80
char* FindPlayerPed_70c6(int player);                                                 // 0x560ee0
// the +0x4a8 low bits step: state 1 -> 4 (bits 0..1 cleared) with the +0x4de timer 7000 and +0x4e0 the
// player ped, state 2 -> 5; both show "GA_12" for 3 s
// 0x70c650
void CVehicle::Func_70c650() {
    char* v = (char*)this;
    unsigned char st = v[0x4a8];
    if ((st & 7) == 1) {
        v[0x4a8] = (st & 0xfc) | 4;
        (*(unsigned short*)&this->m_wBombTimer) = 7000;
        (*(char**)&this->m_pWhoDetonatedMe) = FindPlayerPed_70c6(-1);
        ShowGarageMessage("GA_12", -1, 3000, -1);
    } else if ((st & 7) == 2) {
        v[0x4a8] = (st & 0xfd) | 5;
        ShowGarageMessage("GA_12", -1, 3000, -1);
    }
}

// Unit 0x70ad60-0x71fe90 (split from platform/unit_70a21d.cpp; start: low objmap boundary): material / atomic alpha
// callbacks and more (mostly unwritten).
// 0x70cae0
char* SetMaterialAlphaCB_70cae0(char* mat, void* alpha) {
    mat[7] = (char)(intptr_t)alpha;
    return mat;
}
void RpGeometryForAllMaterials_70c(void* geo, char* (*cb)(char*, void*), void* data); // 0x780f80
// every material of the atomic to alpha (geometry flag 0x40: modulate material colour)
// 0x70caf0
void SetAtomicAlpha(char* atomic, int alpha) {
    char* geo = *(char**)(atomic + 0x18);
    *(unsigned*)(geo + 8) |= 0x40;
    RpGeometryForAllMaterials_70c(geo, SetMaterialAlphaCB_70cae0, (void*)alpha);
}

int GetClumpPluginInt(void* clump);         // 0x767220
void SetClumpPluginInt(void* clump, int a); // 0x767200
struct CVehicle_70cb {
    void UpdateClumpAlpha();
    void Func_70cb80();
    char* Func_70cbb0();
    void Func_70cc20();
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x18];
    void* field_18; // +0x18
    char pad_1c[0x368];
    char* field_384; // +0x384
    char pad_388[0x138];
    float field_4c0; // +0x4c0
    char pad_4c4[0xb4];
    CFxSystem* field_578; // +0x578
    char pad_57c[0x18];
    int field_594; // +0x594
};
extern char* gModelInfos_70f[]; // 0xb12818
struct CVehicleOverheatFx_70c {
    void SetVelocity(CVector* velocity); // 0x4b1dc0
};

// 0x70cc20
void CVehicle_70cb::Func_70cc20() {
    CVehicle* vehicle = (CVehicle*)this;
    char* v = (char*)this;
    if (this->field_594 == 4)
        return;
    CFxSystem*& effect = this->field_578;
    if (this->field_4c0 >= 650.0f || this->field_4c0 < 250.0 || (vehicle->m_physicalFlags & 0x100)) {
        if (effect) {
            effect->Kill();
            effect = 0;
        }
        return;
    }
    char* rwObject = (char*)vehicle->m_rwObject;
    RwMatrix_fx* parent = rwObject ? (RwMatrix_fx*)(*(char**)(rwObject + 4) + 0x10) : 0;
    if (!effect && parent) {
        const char* modelData = *(char**)(gModelInfos_70f[vehicle->m_modelIndex] + 0x5c);
        CVector offset = *(const CVector*)(modelData + 0x54);
        const char* name = (this->field_384)[0x75] == 'E' ? "overheat_car_electric" : "overheat_car";
        effect = gFxManager.CreateFxSystemByName(name, &offset, parent, false);
        if (effect)
            effect->Play();
    }
    if (effect) {
        float time = (float)(1.0 - (this->field_4c0 - 250.0) / 400.0);
        effect->SetConstTime(1, time);
        CVector velocity = {vehicle->m_moveSpeed[0] * 50.0f, vehicle->m_moveSpeed[1] * 50.0f,
                            vehicle->m_moveSpeed[2] * 50.0f};
        ((CVehicleOverheatFx_70c*)effect)->SetVelocity(&velocity);
    }
}
// fades the clump out by 8 (flag 4 at +0x42a) or in by 16
// 0x70cb20
void CVehicle_70cb::UpdateClumpAlpha() {
    char* v = (char*)this;
    int a = GetClumpPluginInt(this->field_18);
    if (v[0x42a] & 4) {
        a -= 8;
        if (a < 0)
            a = 0;
    } else if (a < 255) {
        a += 16;
        if (a > 255)
            a = 255;
    }
    SetClumpPluginInt(this->field_18, a);
}

// clears the +0x484 count once all 8 pointers at +0x464 are gone
// 0x70cb80
void CVehicle_70cb::Func_70cb80() {
    char* v = (char*)this;
    if ((unsigned char)v[0x484] > 0) {
        for (int i = 0; i < 8; i++)
            if (((void**)(v + 0x464))[i])
                return;
    }
    v[0x484] = 0;
}

// one of the 8 pointers at +0x464 (passengers), starting at a random one; null when all are empty
// 0x70cbb0
char* CVehicle_70cb::Func_70cbb0() {
    float r = (float)((rand() & 0xffff) * 3.0517578125e-05);
    int start = (int)(r * 8.0);
    for (int i = 0; i < 8; i++) {
        int idx = (i + start) % 8;
        if (((char**)((char*)this + 0x464))[idx])
            return ((char**)((char*)this + 0x464))[idx];
    }
    return 0;
}

// 0x70bf10
bool CVehicle::Func_70bf10() {
    int state = (*(int*)&this->pad_4e4[20]);
    if (state == 0 || state == 1 || state == 7)
        return true;
    return false;
}

void* GetFrameById(void* clump, int id);                                        // 0x4cf420
void* RwFrameForAllObjects(void* frame, void* (*cb)(void*, void*), void* data); // 0x825a10
void* Func_4d1e90(void* obj, void* data);                                       // 0x4d1e90

// 0x70bff0
bool CVehicle::CanPedStepOutCar(int ignoreMoveSpeed) {
    const float* move = m_moveSpeed;
    const float* turn = (const float*)((char*)this + 0x50);
    const CVector at = m_matrix->at;
    const float upZ = at.z;
    const bool onSide = !(upZ > (double)0.1f || upZ < (double)-0.1f);
    if (onSide) {
        if ((float)fabs(move[2]) > (double)0.05f)
            return false;
        const float horizontalSpeed = (float)sqrt(move[0] * move[0] + move[1] * move[1]);
        if (horizontalSpeed > 0.01f)
            return false;
        const float turnSpeedSquared = turn[0] * turn[0] + turn[1] * turn[1] + turn[2] * turn[2];
        return !(turnSpeedSquared > (double)0.0004f);
    }
    if (this->m_nVehicleType == 5)
        return true;
    if ((unsigned char)ignoreMoveSpeed == 0) {
        const float horizontalSpeed = (float)sqrt(move[1] * move[1] + move[0] * move[0]);
        if (horizontalSpeed > 0.01f || (float)fabs(move[2]) > (double)0.05f)
            return false;
    }
    const float turnSpeedSquared = turn[2] * turn[2] + turn[0] * turn[0] + turn[1] * turn[1];
    return !(turnSpeedSquared > (double)0.0004f);
}

extern float gTimeStep;      // 0xc0fd50
extern unsigned gTimeMs_70c; // 0xc0fd74

// true while the vehicle moves too fast (2d speed) to be got into / out of by ped (a bike, type 9:
// only its passenger or nobody, from 0.07); slow, overturned (or type 3 / 4) ones are braked to a stop
// 0x70c130
bool CVehicle::CanPedJumpOutCar(int a0) {
    char* v = (char*)this;
    float* move = m_moveSpeed;
    int type = this->m_nVehicleType;
    // the speed-squared lives in the a0 slot (the original reuses it)
    float& speedSquared = *(float*)&a0;
    if (type == 9) {
        int passenger = (*(int*)&this->m_passengers[0]);
        if (passenger && a0 != passenger)
            return false;
        speedSquared = move[1] * move[1] + move[0] * move[0];
        if (speedSquared < 0.07f)
            return false;
        return true;
    }
    speedSquared = move[1] * move[1] + move[0] * move[0];
    int subType = this->m_nVehicleSubType;
    if (subType != 4 && subType != 3 &&
        !(type == 0 && m_matrix->at.z < 0.3f && (unsigned)m_lastCollisionTime > gTimeMs_70c - 1000))
        return !(speedSquared < (double)0.1f) && !(speedSquared > 0.5f);
    if (!(speedSquared < (double)0.1f))
        return true;
    if (CanPedStepOutCar(0))
        return false;
    m_turnSpeed[0] = (float)(m_turnSpeed[0] * (double)0.9f);
    m_turnSpeed[1] = (float)(m_turnSpeed[1] * (double)0.9f);
    m_turnSpeed[2] = (float)(m_turnSpeed[2] * (double)0.9f);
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
void CVehicle::Func_70d1b0(unsigned char mask) { ((unsigned char*)this)[0x486] |= mask; }

// 0x70d1c0
void CVehicle::Func_70d1c0(int mask) {
    ((unsigned char*)this)[0x487] |= (unsigned char)mask;
}

// clears door bits in +0x486
// 0x70d1d0
void CVehicle::Func_70d1d0(unsigned char n) { ((unsigned char*)this)[0x486] &= ~n; }

// 0x70d1f0
void CVehicle::Func_70d1f0(int mask) {
    ((unsigned char*)this)[0x487] &= ~(unsigned char)mask;
}

// the callback 0x4d1e90 (data 0x1000) on the objects of the clump frame with that id
// 0x70d210
void CVehicle_70bb::Func_70d210(unsigned char id) {
    void* f = GetFrameById(this->field_18, id);
    if (f)
        RwFrameForAllObjects(f, Func_4d1e90, (void*)0x1000);
}

void* Func_4d1eb0(void* object, void* data); // 0x4d1eb0
// 0x70d240
void CVehicle::Func_70d240(int window) {
    void* frame = GetFrameById(m_rwObject, (unsigned char)window);
    if (frame)
        RwFrameForAllObjects(frame, Func_4d1eb0, (void*)0x1000);
}

void* GetAtomicModelInfo(void* atomic); // 0x7668f0 the atomic's model info
unsigned GetAtomicFlags(char* atomic);  // 0x766a00
int GetAtomicModel(void* atomic);       // 0x7668d0 (-1 none)
struct CFindNode_70d {
    int kind;
    void* found;
};
// atomic callback: the first upgrade atomic (flag 0x800) whose model's kind (+0x12 bits 10-14) is data's
struct CVehicleUpgradeAudio_70d {
    void SetRadioBassSetting(int setting, float value); // 0x513120
};
extern CVehicleUpgradeAudio_70d gVehicleUpgradeAudio_70d; // 0x93c998
extern unsigned short gModel_93fff0;                      // 0x93fff0
extern unsigned short gModel_93fff4;                      // 0x93fff4
extern unsigned short gModel_93ffec;                      // 0x93ffec

// 0x70d270
bool CVehicle::Func_70d270(unsigned model, int slot, int* replaced) {
    char* vehicle = (char*)this;
    unsigned& flags = this->m_nHandlingFlags;
    if (slot == 16) {
        if (flags & 0x20000)
            *replaced = model;
        flags |= 0x20000;
        this->m_moveSpeed[2] = 0.0f;
        vehicle[0xb8] = 0;
        return true;
    }
    if (slot == 17) {
        if (vehicle[0x1d3] || (vehicle[0x42e] & 0x10)) {
            *replaced = model;
            return true;
        }
        unsigned char& setting = (*(unsigned char*)&this->pad_138[134]);
        if (setting != 1) {
            if (setting == 0)
                setting = 1;
            else if (setting == 2)
                setting = 0;
            gVehicleUpgradeAudio_70d.SetRadioBassSetting(setting, (*(float*)&this->pad_138[136]));
            vehicle[0x42e] |= 0x10;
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
        ((CAutomobile*)this)->Func_6d1c20(charge);
        const char* modelData = *(char**)(gModelInfos_70f[this->m_modelIndex] + 0x5c);
        if (*(const int*)(modelData + 0x2b0) < 0)
            return true;
    }
    return false;
}

// 0x70d520
void* Func_70d520(void* atomic, void* data) {
    CFindNode_70d* f = (CFindNode_70d*)data;
    if ((GetAtomicFlags((char*)atomic) & 0x800) && (unsigned)f->kind == (*(unsigned short*)((char*)GetAtomicModelInfo(atomic) + 0x12) >> 10 & 0x1f)) {
        f->found = atomic;
        return 0;
    }
    return atomic;
}

void* RpAtomicClone(void* atomic);                       // 0x77e650
extern void* gClump_cb9228_70d;                          // 0xcb9228
void RpClumpAddAtomic(void* clump, void* atomic);        // 0x77ec80
void RpAtomicSetFrame_780710(void* atomic, void* frame); // 0x780710
// 0x70d600
void* CloneAtomicOntoFrame_70d600(void* object, void* frame) {
    if (*(char*)object == 1) {
        void* clone = RpAtomicClone(object);
        RpClumpAddAtomic(gClump_cb9228_70d, clone);
        RpAtomicSetFrame_780710(clone, frame);
    }
    return object;
}

// frame-object callback: the first atomic (type 1) that is not an upgrade and has a model
// 0x70d640
void* Func_70d640(void* obj, void* data) {
    if (*(char*)obj == 1 && !(GetAtomicFlags((char*)obj) & 0x800) && GetAtomicModel(obj) != -1) {
        ((CFindNode_70d*)data)->found = obj;
        return 0;
    }
    return obj;
}

void* RpClumpRemoveAtomic(void* clump, void* atomic); // 0x77ecb0
int RpAtomicDestroy(void* atomic);                    // 0x77e5b0
struct CModelRef_70d {
    void AddRef();    // 0x4ceb90
    void RemoveRef(); // 0x4ceba0
};
void RpClumpForAllAtomics_77e360(void* clump, void* (*cb)(void*, void*), void* data); // 0x77e360
// atomic callback: removes and destroys atomics that have a model info (dropping its reference)
// 0x70d680
void* Func_70d680(void* atomic, void*) {
    CModelRef_70d* mi = (CModelRef_70d*)GetAtomicModelInfo(atomic);
    if (mi) {
        RpClumpRemoveAtomic(*(void**)((char*)atomic + 0x3c), atomic);
        RpAtomicDestroy(atomic);
        mi->RemoveRef();
    }
    return atomic;
}

void RwFrameDestroy(void* frame);                                                        // 0x824db0
void RwFrameForAllChildren(void* frame, void* (*cb)(void*, void*), void* data);          // 0x8255d0
void RpClumpAddAtomic(void* clump, void* atomic);                                        // 0x77ec80
void RpAtomicSetFrame_780710(void* atomic, void* frame);                                 // 0x780710
void RwFrameAddChild(void* parent, void* child);                                         // 0x825310
void RwMatrixUpdate_8260c0(void* matrix);                                                // 0x8260c0
void SetFrameHierarchyId(char* frame, int id);                                           // 0x7670f0
int GetFrameHierarchyId(char* frame);                                                    // 0x767110
void SetUpgradeAtomicFlags(void* atomic, unsigned flags);                                // 0x766920
void AddUpgradeAtomicFlags(char* atomic, unsigned short flags);                          // 0x766940
void* HasAlphaMaterialCB_4d1a40(char* mat, void* data);                                  // 0x4d1a40
void ForEachUpgradeMaterial_70d(void* geo, void* (*callback)(char*, void*), void* data); // 0x780f80
void SetAtomicRenderCB(void* a, void (*cb)());                                           // 0x766fb0
void RenderVehicleHiDetail_7679e0();                                                     // 0x7679e0
void RenderVehicleHiDetailAlpha_7685e0();                                                // 0x7685e0
int Func_4d2be0(int atomic, int);                                                        // 0x4d2be0 (second argument: callers push 0, never read)
bool ReplaceClumpPlates_732d20(void* clump, void* material, unsigned char type);         // 0x732d20
extern char gCreatingDamaged;                                                            // 0xb12810
struct CUpgradeQuaternion_70d {
    void Get(float* matrix); // 0x5b27a0
};

// 0x70c730
bool CVehicle::Func_70c730() {
    CVehicle* vehicle = this;
    const unsigned* modelFlags = (const unsigned*)((*(char**)&vehicle->m_pHandlingData) + 0xcc);
    if ((*modelFlags & 0x800) && ((char*)vehicle)[0x438] && ((char*)vehicle)[0x439])
        return false;
    return true;
}

// 0x70c800
void* SetUpgradeObjectVisibility_70c(void* object, void* variant) {
    if (GetAtomicFlags((char*)object) & 3) {
        bool visible = (GetAtomicFlags((char*)object) & 3) == (uintptr_t)variant;
        ((char*)object)[2] = visible ? 4 : 0;
    }
    return object;
}

// 0x70c840
void* SetUpgradeFrameVisibility_70c(void* frame, void* variant) {
    RwFrameForAllObjects(frame, SetUpgradeObjectVisibility_70c, variant);
    RwFrameForAllChildren(frame, SetUpgradeFrameVisibility_70c, variant);
    return frame;
}

// 0x70c870
void CVehicle::Func_70c870(void* frame, int variant) {
    if (frame) {
        if (variant == 2)
            ((unsigned char*)this)[0x42a] |= 1;
        RwFrameForAllObjects(frame, SetUpgradeObjectVisibility_70c, (void*)variant);
        RwFrameForAllChildren(frame, SetUpgradeFrameVisibility_70c, (void*)variant);
    }
}

// 0x70d4a0
void* RemoveUpgradeAtSlot_70d(void* object, void* slot) {
    if (GetAtomicFlags((char*)object) & 0x800) {
        char* model = (char*)GetAtomicModelInfo(object);
        unsigned short flags = *(unsigned short*)(model + 0x12);
        if ((uintptr_t)slot == ((flags >> 10) & 0x1f) && !(flags & 0x100)) {
            CModelRef_70d* reference = (CModelRef_70d*)GetAtomicModelInfo(object);
            void* frame = *(void**)((char*)object + 4);
            RpClumpRemoveAtomic(*(void**)((char*)object + 0x3c), object);
            RpAtomicDestroy(object);
            RwFrameDestroy(frame);
            if (reference)
                reference->RemoveRef();
        }
    }
    return object;
}

// 0x70d560
void* RemoveUpgradeAtomic_70d(void* object, void* data) {
    char* atomic = (char*)object;
    if (atomic[0] == 1) {
        unsigned* flags = (unsigned*)data;
        *flags = GetAtomicFlags(atomic);
        if (!(*flags & 0x800)) {
            CModelRef_70d* model = (CModelRef_70d*)GetAtomicModelInfo(atomic);
            char* frame = *(char**)(atomic + 4);
            RpClumpRemoveAtomic(*(void**)(atomic + 0x3c), atomic);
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
void* RemoveUpgradeFrame_70d(void* frame, void* data) {
    RwFrameForAllObjects(frame, RemoveUpgradeAtomic_70d, data);
    RwFrameForAllChildren(frame, RemoveUpgradeFrame_70d, data);
    return frame;
}

static char* CreateUpgradeAtomic_70d(char* model) {
    typedef char*(__thiscall * Create)(void*);
    return (*(Create*)(*(char**)model + 0x2c))(model);
}

static void SetUpgradeRender_70d(char* atomic, bool alphaFlag) {
    char alpha = 0;
    void* geometry = *(void**)(atomic + 0x18);
    ForEachUpgradeMaterial_70d(geometry, HasAlphaMaterialCB_4d1a40, &alpha);
    if (alpha) {
        SetAtomicRenderCB(atomic, RenderVehicleHiDetailAlpha_7685e0);
        if (alphaFlag)
            AddUpgradeAtomicFlags(atomic, 0x40);
    } else {
        SetAtomicRenderCB(atomic, RenderVehicleHiDetail_7679e0);
    }
    Func_4d2be0((intptr_t)atomic, 0);
}

// 0x70d6c0
void* CVehicle::Func_70d6c0(char* model, char* attachment, void* parent, bool damaged) {
    if (damaged)
        gCreatingDamaged = 1;
    char* atomic = CreateUpgradeAtomic_70d(model);
    char* frame = *(char**)(atomic + 4);
    char* mat = frame + 0x10;
    ((CUpgradeQuaternion_70d*)(attachment + 0xc))->Get((float*)mat);
    *(CVector*)(mat + 0x30) = *(CVector*)attachment;
    RwMatrixUpdate_8260c0(mat);
    RpClumpAddAtomic(this->m_rwObject, atomic);
    RwFrameAddChild(parent, frame);
    ((CModelRef_70d*)model)->AddRef();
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
void CVehicle::RemoveUpgradesAtSlot_70d7d0(int slot) {
    RpClumpForAllAtomics_77e360(m_rwObject, RemoveUpgradeAtSlot_70d, (void*)slot);
}

// 0x70d8a0
void* CVehicle::Func_70d8a0(char* model, void* parent, unsigned flags, bool damaged, bool keepFrame) {
    if (damaged)
        gCreatingDamaged = 1;
    char* atomic = CreateUpgradeAtomic_70d(model);
    ((CModelRef_70d*)model)->AddRef();
    char* frame = *(char**)(atomic + 4);
    RpClumpAddAtomic(this->m_rwObject, atomic);
    if (keepFrame) {
        float* matrix = (float*)(frame + 0x10);
        *(unsigned*)(frame + 0x1c) |= 0x20003;
        matrix[0] = matrix[5] = matrix[10] = 1.0f;
        matrix[6] = matrix[8] = matrix[9] = matrix[1] = matrix[2] = matrix[4] = 0.0f;
        matrix[12] = matrix[13] = matrix[14] = 0.0f;
        RwMatrixUpdate_8260c0(matrix);
        SetFrameHierarchyId(frame, 0);
        RwFrameAddChild(parent, frame);
    } else {
        RpAtomicSetFrame_780710(atomic, parent);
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

class CNextBulkCall_4ceb90 {
public:
    void Call(); // 0x4ceb90
};
// 0x70d9c0
void CVehicle::Func_70d9c0(int model, int node) {
    CVehicle* vehicle = this;
    char* parent = (char*)GetFrameById(this->m_rwObject, node);
    unsigned flags = 0;
    RwFrameForAllObjects(parent, RemoveUpgradeAtomic_70d, &flags);
    RwFrameForAllChildren(parent, RemoveUpgradeFrame_70d, &flags);
    char* modelInfo = gModelInfos_70f[model];
    unsigned copy = flags;
    typedef void*(__thiscall * CreateAtomic)(void*);
    char* atomic = (char*)(*(CreateAtomic*)(*(char**)modelInfo + 0x2c))(modelInfo);
    ((CNextBulkCall_4ceb90*)modelInfo)->Call();
    char* oldFrame;
    oldFrame = *(char**)(atomic + 4);
    RpClumpAddAtomic(this->m_rwObject, atomic);
    RpAtomicSetFrame_780710(atomic, parent);
    RwFrameDestroy(oldFrame);
    SetUpgradeAtomicFlags(atomic, copy & 0xfffffffc);
    AddUpgradeAtomicFlags(atomic, 1);
    unsigned char alpha = 0;
    ForEachUpgradeMaterial_70d(*(void**)(atomic + 0x18), HasAlphaMaterialCB_4d1a40, &alpha);
    SetAtomicRenderCB(atomic, alpha ? RenderVehicleHiDetailAlpha_7685e0 : RenderVehicleHiDetail_7679e0);
    Func_4d2be0((intptr_t)atomic, 0);
    gCreatingDamaged = 0;
    if (node == 19) {
        if (*(unsigned*)((*(char**)&vehicle->m_pHandlingData) + 0xcc) & 0x2000) {
            char* atomic2 = (char*)Func_70d8a0(modelInfo, parent, flags, false, true);
            char* frame = *(char**)(atomic2 + 4);
            *(float*)(frame + 0x40) = (float)(*(float*)(parent + 0x40) * -2.0);
            RwMatrixUpdate_8260c0(frame + 0x10);
        }
    } else if (node == 12 || node == 13) {
        char* vehicleModel = gModelInfos_70f[this->m_modelIndex];
        ReplaceClumpPlates_732d20(this->m_rwObject, *(void**)(vehicleModel + 0x24), (unsigned char)vehicleModel[0x31]);
    }
    typedef void*(__thiscall * GetDamaged)(void*);
    if ((*(GetDamaged*)(*(char**)modelInfo + 8))(modelInfo)) {
        model = (int)flags;
        gCreatingDamaged = 1;
        atomic = (char*)(*(CreateAtomic*)(*(char**)modelInfo + 0x2c))(modelInfo);
        ((CNextBulkCall_4ceb90*)modelInfo)->Call();
        oldFrame = *(char**)(atomic + 4);
        RpClumpAddAtomic(this->m_rwObject, atomic);
        RpAtomicSetFrame_780710(atomic, parent);
        RwFrameDestroy(oldFrame);
        SetUpgradeAtomicFlags(atomic, model & 0xfffffffc);
        AddUpgradeAtomicFlags(atomic, 2);
        alpha = 0;
        ForEachUpgradeMaterial_70d(*(void**)(atomic + 0x18), HasAlphaMaterialCB_4d1a40, &alpha);
        SetAtomicRenderCB(atomic, alpha ? RenderVehicleHiDetailAlpha_7685e0 : RenderVehicleHiDetail_7679e0);
        Func_4d2be0((intptr_t)atomic, 0);
        gCreatingDamaged = 0;
        if (parent) {
            RwFrameForAllObjects(parent, SetUpgradeObjectVisibility_70c, (void*)1);
            RwFrameForAllChildren(parent, SetUpgradeFrameVisibility_70c, (void*)1);
        }
    }
}

// 0x719c90
void CVehicle::Func_719c90(int model, int node) {
    char* vehicle = (char*)this;
    char* upgradeModel = gModelInfos_70f[model];
    char* vehicleModel = gModelInfos_70f[this->m_modelIndex];
    char* modelData = *(char**)(vehicleModel + 0x5c);
    char* attachment = modelData + 0xb4 + node * 0x20;
    void* clump = this->m_rwObject;
    void* parent = GetFrameById(clump, *(int*)(attachment + 0x1c));
    RpClumpForAllAtomics_77e360(clump, RemoveUpgradeAtSlot_70d, (void*)node);
    Func_70d6c0(upgradeModel, attachment, parent, false);
    if (*(int*)(attachment + 0x1c) != 1) {
        char* alternate = 0;
        switch (node) {
            case 0: alternate = modelData + 0x114; break;
            case 1: alternate = modelData + 0x134; break;
            case 2: alternate = modelData + 0x154; break;
            case 6: alternate = modelData + 0x194; break;
            case 12: alternate = modelData + 0x254; break;
        }
        if (alternate && *(int*)(alternate + 0x1c) != -1)
            attachment = alternate;
        Func_70d6c0(upgradeModel, attachment, parent, true);
        if (parent) {
            RwFrameForAllObjects(parent, SetUpgradeObjectVisibility_70c, (void*)1);
            RwFrameForAllChildren(parent, SetUpgradeFrameVisibility_70c, (void*)1);
        }
        vehicleModel = gModelInfos_70f[this->m_modelIndex];
        ReplaceClumpPlates_732d20(this->m_rwObject, *(void**)(vehicleModel + 0x24),
                                  (unsigned char)vehicleModel[0x31]);
    }
}

// the point 1 m beyond the col box's max y (front; 0x719e60: 1 m before min y, the rear) on the
// centre line, in the world, into the CVector at a0; only with a1 set
// 0x719df0
bool CVehicle::GetTowHitchPos(int a0, int a1, int a2) {
    if ((char)a1) {
        CVector r;
        CVector* out = (CVector*)a0;
        out->x = 0.0f;
        out->y = (float)(*(float*)(*(char**)(gModelInfos_70f[m_modelIndex] + 0x14) + 0x10) + 1.0);
        out->z = 0.0f;
        *out = *MultiplyMatrixWithVector(&r, (CMatrix*)m_matrix, out);
        return true;
    }
    return false;
}

// 0x719e60
bool CVehicle::GetTowBarPos(int a0, int a1, int a2) {
    if ((char)a1) {
        CVector r;
        CVector* out = (CVector*)a0;
        out->x = 0.0f;
        out->y = (float)(*(float*)(*(char**)(gModelInfos_70f[m_modelIndex] + 0x14) + 4) - 1.0);
        out->z = 0.0f;
        *out = *MultiplyMatrixWithVector(&r, (CMatrix*)m_matrix, out);
        return true;
    }
    return false;
}

extern unsigned short gModel_93ffec; // 0x93ffec
extern unsigned short gModel;        // 0x93fff8
extern unsigned short gModel_93fffc; // 0x93fffc
struct CVehUpg_70d {
    int Func_70d7f0(int kind);
    int Func_70dc60(int kind);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x18];
    void* field_18; // +0x18
    char pad_1c[0x370];
    unsigned int field_38c; // +0x38c
};
// the model of the vehicle's upgrade of a kind (an upgrade atomic, else for kinds 15 / 16 / 17 a model
// fitted by handling / vehicle flags); -1 none
// 0x70d7f0
int CVehUpg_70d::Func_70d7f0(int kind) {
    char* v = (char*)this;
    CFindNode_70d f = {kind, 0};
    RpClumpForAllAtomics_77e360(this->field_18, Func_70d520, &f);
    if (f.found)
        return GetAtomicModel(f.found);
    switch (kind) {
        case 0xf:
            if (this->field_38c & 0x80000)
                return gModel_93ffec;
            break;
        case 0x10:
            if (this->field_38c & 0x20000)
                return gModel;
            break;
        case 0x11:
            if (v[0x42e] & 0x10)
                return gModel_93fffc;
            break;
    }
    return -1;
}

// the model of the (non-upgrade) atomic on the vehicle's frame with id kind; -1 none
// 0x70dc60
int CVehUpg_70d::Func_70dc60(int kind) {
    void* frame = GetFrameById(this->field_18, kind);
    CFindNode_70d f;
    f.kind = kind;
    f.found = 0;
    RwFrameForAllObjects(frame, Func_70d640, &f);
    if (f.found)
        return GetAtomicModel(f.found);
    return -1;
}

// such atomics removed from the clump; the 15 shorts at +0x43a set to -1
// 0x70dcb0
void CVehicle_70b3::Func_70dcb0() {
    char* v = (char*)this;
    RpClumpForAllAtomics_77e360(this->field_18, Func_70d680, 0);
    for (int i = 0; i < 15; i++)
        ((short*)(v + 0x43a))[i] = -1;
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
        if (!(((unsigned char*)this)[0x51b] & (unsigned char)(1 << i)))
            return i;
    return -1;
}

// 0x70dd60
void CVehicle::Func_70dd60(int index, bool enable) {
    unsigned char& flags = ((unsigned char*)this)[0x51b];
    unsigned char mask = (unsigned char)(1 << index);
    if (enable)
        flags |= mask;
    else
        flags ^= mask;
}

// 0x70dd90
void CVehicle::Func_70dd90(unsigned char value) {
    ((CVehicleFlags4a8_70d*)((char*)this + 0x4a8))->field_5 = value;
}

struct CVehicleOccupants_70e {
    void PreRenderOccupants();
    char pad_0[0x460];
    CPed* driver;        // +0x460
    CPed* passengers[8]; // +0x464
};

// 0x70e020
void CVehicleOccupants_70e::PreRenderOccupants() {
    if (driver && driver->m_pedState == 0x32)
        driver->DoPreRender();
    CPed** occupant = passengers;
    for (int count = 8; count; --count, ++occupant) {
        if (*occupant && (*occupant)->m_pedState == 0x32)
            (*occupant)->DoPreRender();
    }
}

extern float gQuarter_8a1f3c; // 0x8a1f3c (0.25)
// 0x70dfb0
float CVehicle::FindWheelWidth(int) { return gQuarter_8a1f3c; }

struct CVehicle_70df {
    char pad[0x460];
    CPed* m_driver;
    CPed* m_passengers[8];
    void Func_70dfc0();
};

// 0x70dfc0
void CVehicle_70df::Func_70dfc0() {
    if (m_driver && m_driver->m_pedState == 50)
        m_driver->Render();
    for (int i = 0; i < 8; i++) {
        if (m_passengers[i] && m_passengers[i]->m_pedState == 50)
            m_passengers[i]->Render();
    }
}

extern float g_8bd794_70e; // 0x8bd794
extern float g_8bd798_70e; // 0x8bd798
extern float g_8bd79c_70e; // 0x8bd79c
extern float g_8bd7b4_70e; // 0x8bd7b4
extern float g_8bd770_70e; // 0x8bd770
// 0x70e070
float CVehicle::Func_70e070() {
    switch (m_modelIndex) {
        case 425: return g_8bd794_70e;
        case 447: return g_8bd798_70e;
        case 476: return g_8bd79c_70e;
        case 487: return g_8bd79c_70e;
        case 497: return g_8bd79c_70e;
        case 520: return g_8bd79c_70e;
        case 548: return g_8bd79c_70e;
        case 576: return g_8bd79c_70e;
        case 564: return g_8bd7b4_70e;
        case 464: return g_8bd770_70e;
        default: return 0.0f;
    }
}

// 0x70e170 target: ?Func_70e170@CVehicle@@QAEHXZ
__declspec(noinline) int CVehicle::Func_70e170() {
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

struct CVehicle_70f7 {
    bool Func_70f710();
    bool Func_70f900();
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x20];
    unsigned short field_20; // +0x20
    short field_22;          // +0x22
    char pad_24[0x108];
    float field_12c; // +0x12c
    char pad_130[0x330];
    CPed* field_460; // +0x460
    char pad_464[0x130];
    int field_594; // +0x594
};
extern char* gModelInfos_70f[]; // 0xb12818
// whether the model has a non-zero dummy position (+0x5c record: boats at +0, others at +0x30); never
// for subclass 0xb, trains with +0x5c0, or flag 0x80 at +0x42c
// 0x70f710
bool CVehicle_70f7::Func_70f710() {
    char* v = (char*)this;
    int t = this->field_594;
    if (t == 0xb)
        return false;
    if (t == 6 && v[0x5c0])
        return false;
    if (v[0x42c] & 0x80)
        return false;
    char* mi = gModelInfos_70f[this->field_22];
    float* p = *(float**)(mi + 0x5c);
    if (*(int*)(mi + 0x3c) != 5)
        p += 12;
    CVector d = *(CVector*)p;
    float l = d.y * d.y + d.x * d.x + d.z * d.z;
    return l > 0.0f;
}

// 0x70f9f0
float CVehicle::GetDooorAngleOpenRatio(int a0) { return 0.0f; }

// 0x98-byte vehicle sub-object (from its ctor; placeholder, layout by offset)
struct CVehicleSub_710090 {
    char d[0x98];
    CVehicleSub_710090();
};
extern unsigned gTimeMs_710; // 0xc0fd74
#define AB(o) (*(unsigned char*)(d + (o)))
#define AS(o) (*(short*)(d + (o)))
#define AI(o) (*(int*)(d + (o)))
#define AF(o) (*(float*)(d + (o)))
extern unsigned char gClockHours;             // 0xbfd4c7
extern unsigned char gClockMinutes;           // 0xbfd4c6
extern double gVehicleLightsWeatherScale_70f; // 0x8bb368
extern float gWeatherA;                       // 0xd0d050
extern float g_d0d058;                        // 0xd0d058
extern char g_c98fcc;                         // 0xc98fcc
bool WheelEffectsInterior();                  // 0x7608d0

// 0x70f900
bool CVehicle_70f7::Func_70f900() {
    char* vehicle = (char*)this;
    bool lights = false;
    if (gClockHours > 20 ||
        (gClockHours > 19 && gClockMinutes > (this->field_20 & 63)) ||
        gClockHours < 6 ||
        (gClockHours < 7 && gClockMinutes < (this->field_20 & 63)) ||
        this->field_20 / gVehicleLightsWeatherScale_70f < gWeatherA ||
        this->field_20 / gVehicleLightsWeatherScale_70f < g_d0d058)
        lights = true;
    if (this->field_12c < (double)0.05f && WheelEffectsInterior())
        lights = true;
    if (lights) {
        CPed* driver = this->field_460;
        if (driver && driver->m_pedType >= 7 && driver->m_pedType <= 16 &&
            ((*(unsigned char*)&driver->m_randomSeed) & 1) && g_c98fcc)
            return false;
    }
    return lights;
}

extern char gVehicleAnimGroups[]; // 0xcb9468, 0x94 bytes per handling animation group

// 0x70fa00
void CVehicle::ProcessOpenDoor(int ped, int component, int group, int animation, int progressBits) {
    int door = ped;
    switch (component) {
        case 8: door = 3; break;
        case 9: door = 5; break;
        case 10: door = 2; break;
        case 11: door = 4; break;
    }
    if (IsDoorMissing(door))
        return;

    const float progress = *(float*)&progressBits;
    float amount;
    int sound = 1;
    int timingIndex;
    bool closing;
    switch (animation) {
        case 0x163:
        case 0x164:
        case 0x165:
        case 0x166:
            timingIndex = 0;
            closing = false;
            break;
        case 0x16f:
        case 0x170:
        case 0x171:
        case 0x172:
            timingIndex = 1;
            closing = true;
            break;
        case 0x175:
        case 0x176:
        case 0x177:
        case 0x178:
            timingIndex = 2;
            closing = false;
            break;
        case 0x17c:
        case 0x17d:
        case 0x17e:
        case 0x17f:
            timingIndex = 3;
            closing = true;
            break;
        default:
            timingIndex = -1;
            closing = false;
            break;
    }

    if (timingIndex >= 0) {
        const int handlingGroup = (this->m_pHandlingData)[0xde];
        const float* timing = (const float*)(gVehicleAnimGroups + handlingGroup * 0x94 + 0x20);
        const float begin = timing[timingIndex];
        const float end = timing[4 + timingIndex];
        if (begin < progress && progress < end) {
            const float duration = end - begin;
            if (closing) {
                amount = 1.0f - (progress - begin) / duration;
                if (timingIndex == 1 && !(amount < GetDooorAngleOpenRatio(door)))
                    return;
            } else {
                amount = (progress - begin) / duration;
                if (!(amount > GetDooorAngleOpenRatio(door)))
                    return;
            }
        } else if (progress > end) {
            amount = closing ? 0.0f : 1.0f;
        } else if (progress < begin) {
            amount = closing ? 1.0f : 0.0f;
            if (timingIndex == 0)
                sound = 0;
        } else {
            return;
        }
    } else if (animation >= 0x16c && animation <= 0x16e) {
        switch (group) {
            case 88:
            case 89:
            case 90:
            case 103:
            case 104:
            case 107:
            case 108:
            case 110:
            case 113:
                amount = 1.0f;
                break;
            default:
                return;
        }
    } else if (animation == 0x17a || animation == 0x17b ||
               animation == 0x183 || animation == 0x184) {
        if ((double)0.1f < progress && progress < (double)0.4f)
            amount = (float)((progress - (double)0.1f) / (double)0.3f);
        else if (progress > 0.4f)
            amount = 1.0f;
        else if (progress < 0.1f)
            amount = 0.0f;
        else
            return;
    } else if (animation >= 0x180 && animation <= 0x182) {
        // Unrecognized groups reuse incoming stack words for the original thresholds.
        int vehicleBits = (intptr_t)this;
        float begin = *(float*)&group;
        float end = *(float*)&component;
        float closeBegin = *(float*)&animation;
        float closeEnd = *(float*)&vehicleBits; // the prologue pushes incoming ECX
        switch (group) {
            case 88:
            case 89:
            case 90:
            case 102:
            case 103:
            case 107:
            case 108:
            case 110:
            case 113:
                begin = animation == 0x182 ? 0.05f : 0.01f;
                end = animation == 0x182 ? 0.2f : 0.1f;
                closeBegin = 0.3f;
                closeEnd = 0.475f;
                break;
        }
        if (animation == 0x182) {
            if (begin < progress && progress < closeBegin) {
                const float duration = end - begin;
                amount = (progress - begin) / duration;
                if (!(amount > GetDooorAngleOpenRatio(door)))
                    return;
            } else if (closeBegin < progress && progress < closeEnd) {
                const float duration = closeEnd - closeBegin;
                amount = 1.0f - (progress - closeBegin) / duration;
                if (!(amount < GetDooorAngleOpenRatio(door)))
                    return;
            } else if (progress > closeEnd) {
                amount = 0.0f;
            } else {
                return;
            }
        } else if (begin < progress && progress < end) {
            const float duration = end - begin;
            amount = (progress - begin) / duration;
            if (!(amount > GetDooorAngleOpenRatio(door)))
                return;
        } else if (progress > end) {
            amount = 1.0f;
        } else if (progress < begin) {
            amount = 0.0f;
        } else {
            return;
        }
    } else {
        return;
    }
    OpenDoor(ped, component, door, amount, sound);
}

void UpdateCarCount(CVehicle* v, int a); // 0x4257d0

// 0x70ff60
bool CVehicle::Func_70ff60(CPed* ped) {
    CVehicle* vehicle = this;
    int animGroup = (vehicle->m_pHandlingData)[0xde] + 88;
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
void CVehicle::Func_70ffe0(int createdBy) {
    CVehicle* vehicle = (CVehicle*)this;
    unsigned char& current = this->m_nCreatedBy;
    if (current != createdBy) {
        UpdateCarCount(vehicle, 1);
        current = (unsigned char)createdBy;
        UpdateCarCount(vehicle, 0);
    }
}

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
#include "RwGlobals.h"
struct CAEVehicleAudio_710 {
    CAEVehicleAudio_710(); // 0x501e80 (the vehicle's audio entity at +0x138)
    char d[0x258];
};
// member objects at +0x138 (audio) and +0x390 (0x710090), then the fields (layout by offset)
// 0x710170
CVehicle::CVehicle(unsigned char createdBy) : CPhysical() {
    CVehicle* v = this;
    new ((char*)this + 0x138) CAEVehicleAudio_710;
    new ((char*)this + 0x390) CVehicleSub_710090;
    (*(float*)&this->pad_580[12]) = 0.0f;
    this->m_steerAngle = 0.0f;
    v->m_flags |= 0x200000;
    this->m_f2ndSteerAngle = 0.0f;
    ((char*)v)[0x42c] &= 0xf8;
    this->m_gearChangeTime = 0.0f;
    this->m_fWheelSpinForAudio = 0.0f;
    ((char*)v)[0x4b4] = 1;
    ((char*)v)[0x36] = (((char*)v)[0x36] & 0xfa) | 2;
    ((char*)v)[0x4a4] = createdBy;
    (*(short*)&this->pad_45e) = 0;
    v->m_nVehicleUpperFlags = 0x2000b0;
    float r = (float)(rand() / 32767.0);
    r = (float)((1.0 - 0.0) * r + 0.0);
    bool b = r < 0.0f;
    ((char*)v)[0x42f] &= 0xf0;
    ((char*)v)[0x42c] = (unsigned char)(b << 3) | (((char*)v)[0x42c] & 7);
    (*(short*)&this->m_vehicleLowerFlagBytes[1]) = 0x6450;
    UpdateCarCount(this, 0);
    this->m_fHealth = 1000.0f;
    this->m_nExtendedRemovalRange = 0;
    (*(int*)&this->m_driver) = 0;
    (*(int*)&this->m_nNumPassengers) = 0;
    ((char*)v)[0x488] = 8;
    for (int i = 0; i < (unsigned char)((char*)v)[0x488]; i++)
        ((int*)((char*)v + 0x464))[i] = 0;
    ((char*)v)[0x4a8] &= 0xe0;
    ((char*)v)[0x4a9] &= 0xf0;
    (*(int*)&this->pad_4e4[4]) = 0;
    v->m_physicalFlags |= 0x10000000;
    (*(int*)&this->pad_4e4[0]) = 0;
    (*(int*)&this->pad_4d4[8]) = 0;
    (*(int*)&this->m_pWhoDetonatedMe) = 0;
    ((char*)v)[0x4ac] = 0;
    (*(int*)&this->pad_4d4[4]) = 0;
    this->field_490 = 0;
    (*(int*)&this->pad_4d4[0]) = 0;
    ((char*)v)[0x4aa] = 0;
    this->m_hornTimer = (0);
    (*(short*)&this->m_nHornPattern) = 0;
    ((char*)v)[0x4ec] = 0;
    (*(int*)&this->m_pTowingVehicle) = 0;
    (*(int*)&this->m_pVehicleBeingTowed) = 0;
    (*(int*)&this->m_pWhoInstalledBombOnMe) = 0;
    this->m_nTimeTillWeNeedThisCar = 0;
    (*(int*)&this->pad_4e4[20]) = 1;
    (*(int*)&this->pad_4e4[24]) = 0;
    (*(int*)&this->pad_4e4[28]) = 0;
    (*(int*)&this->pad_4e4[32]) = 0;
    (*(int*)&this->pad_4e4[40]) = 0;
    this->field_48c = 0;
    (*(short*)&this->pad_4e4[45]) = 0;
    ((char*)v)[0x51a] = 0;
    ((char*)v)[0x540] = 0;
    ((char*)v)[0x56c] = 0;
    (*(int*)&v->m_pHandlingData) = 0;
    (*(int*)&this->m_nHandlingFlags) = 0;
    (*(short*)&this->m_autoPilot.m_nCarMission) = 0;
    ((char*)v)[0x508] = (char)0xff;
    ((char*)v)[0x48b] = (char)0xff;
    this->m_nAlarmState = 0;
    ((char*)v)[0x42c] &= 0x9f;
    ((char*)v)[0x3db] &= 0xfb;
    (*(int*)&this->m_autoPilot.m_nTimeToStartMission) = gTimeMs_710;
    (*(short*)&this->pad_598[2]) = -1;
    (*(short*)&this->pad_598[0]) = -1;
    (*(int*)&this->pad_598[4]) = 0;
    (*(int*)&this->pad_519[95]) = 0;
    (*(int*)&this->m_pFireParticle) = 0;
    this->field_580 = 0;
    this->field_588 = 0;
    for (int i = 0; i < 15; i++)
        ((short*)((char*)v + 0x43a))[i] = -1;
    ((char*)v)[0x4a8] &= 0x9f;
    (*(float*)&this->pad_438[32]) = 1.0f;
    (*(short*)&this->pad_489) = 0;
    ((char*)v)[0x51b] = 0;
    ((char*)v)[0x513] = 0;
    (*(float*)&this->pad_4a9[7]) = (float)(rand() % 15);
    (*(unsigned int*)&this->pad_430) = gTimeMs_710;
    (*(int*)&this->pad_519[91]) = 0x48484848;
}

struct CVehicleLighting_70a {
    void UpdateFromWheels(); // 0x70ab50
};
struct CVehicleModelLighting_4d3 {
    void UpdatePreRenderLighting(float light);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x1c];
    int field_1c; // +0x1c
}; // 0x4d3b80
struct CVehicleLights_710 {
    void Func_731390(); // 0x731390
};

// 0x7104f0
void CVehicle::PreRender() {
    char* vehicle = (char*)this;
    if (this->m_nVehicleType != 6)
        ((CVehicleLighting_70a*)this)->UpdateFromWheels();
    ((CVehicleOccupants_70e*)this)->PreRenderOccupants();
    if (gModelInfos_70f[m_modelIndex][0xd])
        ((CVehicleLights_710*)this)->Func_731390();
    ((unsigned char*)vehicle)[0x584] &= 0xf0;
    float light = (float)(GetLighting(false) * (double)0.4f);
    ((CVehicleModelLighting_4d3*)gModelInfos_70f[m_modelIndex])->UpdatePreRenderLighting(light);
}

struct CVehicleRenderSetup_710 {
    void Func_710560();
    void Func_6d0b50(char* model); // 0x6d0b50
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x18];
    void* field_18; // +0x18
    char pad_1c[0x6];
    short field_22; // +0x22
    char pad_24[0x56c];
    int field_590; // +0x590
    char pad_594[0x4];
    short field_598; // +0x598
    short field_59a; // +0x59a
    void* field_59c; // +0x59c
};
struct CVehicleRenderModel_710 {
    void SetColours(unsigned char a, unsigned char b, unsigned char c, unsigned char d); // 0x4d27b0
};
struct CVehicleTexturePool_710 {
    char* entries;
    unsigned char* flags;
};
extern CVehicleTexturePool_710* gTxdPool;           // 0xd14018
extern char gVehicleTxdStreamingStatus_710[][0x14]; // 0x9be330
extern RwGlobals* gRwEngineInstance;                // 0xd23664
extern void* g_bc5bb8;                              // 0xbc5bb8
void AddTxdRef(int slot);                           // 0x766060
void RemoveTxdRef_766090(int slot);                 // 0x766090
void* GetFirstTexture(void* dictionary);            // 0x7617b0
void RequestVehicleModel_710(int model, int flags); // 0x408b00
void SetupEditableMaterials_710(CVehicle* vehicle); // 0x4d2fe0
void SetupVehicleClumpMaterials_710(void* clump);   // 0x4d2750

// 0x710560
void CVehicleRenderSetup_710::Func_710560() {
    char* vehicle = (char*)this;
    char* model = gModelInfos_70f[this->field_22];
    typedef int(__cdecl * RenderStateSet)(int, int);
    ((*(RenderStateSet*)&gRwEngineInstance->dOpenDevice.fpRenderStateSet))(0x14, 1);
    if (this->field_590 == 0)
        Func_6d0b50(model);
    short& currentTxd = this->field_598;
    short& pendingTxd = this->field_59a;
    void*& texture = this->field_59c;
    if (pendingTxd >= 0) {
        if (gVehicleTxdStreamingStatus_710[pendingTxd][0] == 1) {
            if (texture) {
                texture = 0;
                RemoveTxdRef_766090(currentTxd);
            }
            currentTxd = pendingTxd;
            pendingTxd = -1;
            AddTxdRef(currentTxd);
            CVehicleTexturePool_710* pool = gTxdPool;
            // The original assumes that a loaded streaming entry has a live TXD slot.
            void** entry = pool->flags[currentTxd] & 0x80 ? 0 : (void**)(pool->entries + 12 * currentTxd);
            texture = GetFirstTexture(*entry);
            if (!(vehicle[0x42f] & 4))
                vehicle[0x434] = 1;
        } else {
            RequestVehicleModel_710(pendingTxd + 20000, 8);
        }
    } else {
        vehicle[0x42f] &= 0xfb;
    }
    const unsigned char* colours = (const unsigned char*)(vehicle + 0x434);
    ((CVehicleRenderModel_710*)model)->SetColours(colours[0], colours[1], colours[2], colours[3]);
    SetupEditableMaterials_710((CVehicle*)this);
    g_bc5bb8 = texture;
    SetupVehicleClumpMaterials_710(this->field_18);
}

CMatrix* InvertMatrix_710(CMatrix* m, CMatrix* out);          // 0x5b1b70
CVector* MulMatVec_710(CVector* out, CMatrix* m, CVector* v); // 0x5b3320
// which collision handling the pair (this, e) gets: *skip (a2), *skipOther (a3), *a4 (e's flag 4
// at +0x1c), *a5 (no response); a1: e counts as touchable
// 0x7106a0
void CVehicle::GetCollisionFlags(int a0, int a1, int a2, int a3, int a4, int a5) {
    CVehicle* v = this;
    char* e = (char*)a0;
    char* p4 = (char*)a2;
    char* p5 = (char*)a3;
    char* p6 = (char*)a4;
    char* p7 = (char*)a5;
    if ((e[0x36] & 7) == 3 && (*(unsigned*)(e + 0x470) & 0x80000000) && *(char**)(e + 0x58c) == (char*)v) {
        *p4 = 1;
        return;
    }
    if ((((char*)v)[0x43] & 1) && (unsigned char)((char*)v)[0x36] >> 3 != 0 && (unsigned char)((char*)v)[0x36] >> 3 != 8 &&
        ((CEntity*)e)->Func_5426b0()) {
        *p4 = 1;
        return;
    }
    if ((((char*)this->m_ignoredCollisionEntity)) == e || *(char**)(e + 0x128) == (char*)v) {
        *p5 = 1;
        v->m_physicalFlags |= 0x1000;
        return;
    }
    if ((((char*)this->m_attachedTo)) == e) {
        *p5 = 1;
        return;
    }
    if (*(char**)(e + 0xfc) == (char*)v) {
        *p4 = 1;
        v->m_physicalFlags |= 0x1000;
        return;
    }
    if ((v->m_physicalFlags & 4) && (e[0x40] & 4)) {
        *p4 = 1;
        return;
    }
    bool mine = (v->m_flags >> 4) & 1;
    if (mine && (e[0x36] & 7) == 2 && (*(unsigned*)(e + 0x40) & 4) && !(*(unsigned*)(e + 0x40) & 8)) {
        *p5 = 1;
        v->m_physicalFlags |= 0x1000;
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
            *(char**)(e + 0x128) = (char*)v;
        } else if (*(unsigned short*)(e + 0x22) >= 0x176 && *(unsigned short*)(e + 0x22) <= 0x17d) {
            *p4 = 1;
        } else if (e[0x13c] == 3 || (f & 0x40) || !((CEntity*)e)->IsStaticOrWaitingForCollision()) {
            short m = this->m_modelIndex;
            if (m == 0x196 || m == 0x1e6 || m == 0x212) {
                if (mine || ((*(unsigned*)(e + 0x1c) >> 4) & 1))
                    *p7 = 1;
            } else if ((unsigned char)e[0x144] < 0x14 && this->m_nVehicleType != 9) {
                float* box = (float*)(((CEntity*)e)->GetColModel());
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
                    CVector* mp = (*(char**)&this->m_matrix) ? (CVector*)((*(char**)&this->m_matrix) + 0x30) : (CVector*)((char*)v + 4);
                    if (w.z < mp->z)
                        *p5 = 1;
                    else {
                        m.Func_5b1e10(InvertMatrix_710((*(CMatrix**)&this->m_matrix), &m));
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
    short em = *(short*)(e + 0x22), vm = this->m_modelIndex;
    if (em == 0x1b9 || em == 0x234 || em == 0x252 ||
        ((vm == 0x1b9 || vm == 0x234 || vm == 0x252) && (type == 2 || type == 3))) {
        *p5 = 1;
        v->m_physicalFlags |= 0x1000;
        return;
    }
    if (e == (*(char**)&this->m_pTowingVehicle) || e == (*(char**)&this->m_pVehicleBeingTowed)) {
        v->m_physicalFlags |= 0x1000;
        *p7 = 1;
        return;
    }
    if ((*(unsigned*)(e + 0x1c) >> 4) & 1)
        *p6 = 1;
}

extern void* gModelInfos_710[]; // 0xb12818
extern char gChosenExtras;      // 0xbc5b34
extern char g_bc5b35_710;       // 0xbc5b35
char Func_4d2ca0(int id);       // 0x4d2ca0
// model, plate texture, colours from 0xbc5b34/5, +0x488 from the model; flag 0x80 at +0x42c for models
// 441 464 465 501 564; +0x513 1 / 2 / 3 for 476 513 / 511 / 520 576
// 0x710b50
void CVehicle::SetModelIndex(int id) {
    CEntity::SetModelIndex(id);
    char* v = (char*)this;
    ((CVehicle*)this)->Func_70b0a0((char*)gModelInfos_710[id]);
    v[0x438] = gChosenExtras;
    v[0x439] = g_bc5b35_710;
    v[0x488] = Func_4d2ca0(id);
    switch (m_modelIndex) {
        case 0x1b9:
        case 0x1d0:
        case 0x1d1:
        case 0x1f5:
        case 0x234:
            v[0x42c] |= 0x80;
            break;
        default:
            v[0x42c] &= 0x7f;
    }
    switch (m_modelIndex) {
        case 0x1dc:
        case 0x201:
            v[0x513] = 1;
            return;
        case 0x1ff:
            v[0x513] = 2;
            return;
        case 0x208:
        case 0x240:
            v[0x513] = 3;
    }
}

// ---- one wheel's friction / drive force (0x710d00); flags 0xcb9458 / 0xcb9459 / 0xcb945a are
// static bools of the original (0xcb9458 only ever set here)
extern char g_cb9458_710;                                        // 0xcb9458
extern char g_cb9459_710;                                        // 0xcb9459 (driving: no brake, some thrust)
extern char g_cb945a_710;                                        // 0xcb945a (braking)
extern float gWheelSlipK_94ba04;                                 // 0x94ba04
extern float gWheelSkidK_94ba00;                                 // 0x94ba00
extern float gWheelRandA_94b9f4;                                 // 0x94b9f4
extern float gWheelRandMax_94b9f8;                               // 0x94b9f8
extern float gBrakeBase_caca14;                                  // 0xcaca14
CVector* CrossProduct_710(CVector* out, CVector* a, CVector* b); // 0x5b3220
struct CPhysF_710 {
    void ApplyMoveForce(CVector f);            // 0x5539e0
    void ApplyTurnForce(CVector f, CVector p); // 0x553a40
};
struct CVehicle_710d {
    void Func_710d00(CVector* fwd, CVector* right, CVector* speed, CVector* point, int numWheels, float thrust,
                     float brake, float adhesion, char wheel, int unused, int* state, short surface);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x22];
    short field_22; // +0x22
    char pad_24[0x68];
    float field_8c; // +0x8c
    float field_90; // +0x90
    char pad_94[0x2f0];
    char* field_384; // +0x384
    char pad_388[0x114];
    float field_49c; // +0x49c
    char pad_4a0[0xf0];
    int field_590; // +0x590
    int field_594; // +0x594
};
// 0x710d00
void CVehicle_710d::Func_710d00(CVector* fwd, CVector* right, CVector* speed, CVector* point, int numWheels,
                                float thrust, float brake, float adhesion, char wheel, int, int* state, short surface) {
    char* v = (char*)this;
    char* handling = this->field_384;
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
        adhesion = *(float*)(handling + 0xa4) * adhesion;
        if (*state == 1 && ((unsigned char)v[0x36] >> 3 == 0 || (unsigned char)v[0x36] >> 3 == 8)) {
            float a = fabsf(this->field_49c);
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
            float st = fabsf(this->field_49c);
            if (st < 0.01f) {
                if (this->field_590 == 9)
                    brake = (float)(gBrakeBase_caca14 * 0.6000000238418579 / (*(float*)(handling + 4) + 200.0));
                else if (this->field_594 == 4)
                    brake = 0.0f;
                else if (*(float*)(handling + 4) < 500.0)
                    brake = (float)(gBrakeBase_caca14 * 0.10000000149011612 / *(float*)(handling + 4));
                else {
                    double b = gBrakeBase_caca14;
                    if (this->field_22 == 0x1b9)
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
            float a = fabsf(this->field_49c);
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
    float mass = this->field_8c;
    CVector c;
    CrossProduct_710(&c, point, &adir);
    float k = mass * len1;
    float c2 = c.x * c.x + c.y * c.y + c.z * c.z;
    float imp = (float)(1.0 / (c2 / this->field_90 + 1.0 / this->field_8c));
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

extern char gBikeWheelSkidding_711;   // 0xcb945b
extern char gBikeWheelReversing_711;  // 0xcb945c
extern char gBikeWheelDriving_711;    // 0xcb945d
extern char gBikeWheelBraking_711;    // 0xcb945e
extern float gBikeWheelRand_711;      // 0x94ba08
extern float gBikeWheelRandMax_711;   // 0x94ba0c
extern float gBikeWheelTurnScale_711; // 0x94ba10

struct CVehicleBikeWheel_711 {
    void ProcessBikeWheel(CVector* fwd, CVector* right, CVector* speed, CVector* point, int numWheels,
                          float thrust, float brake, float adhesion, float sideGrip, char flag, float* rotationSpeed,
                          int* state, int wheelMode, short surface);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x384];
    char* field_384; // +0x384
    char pad_388[0x114];
    float field_49c; // +0x49c
    char pad_4a0[0xf0];
    int field_590; // +0x590
    int field_594; // +0x594
};

// 0x711490
void CVehicleBikeWheel_711::ProcessBikeWheel(CVector* fwd, CVector* right, CVector* speed, CVector* point,
                                             int numWheels, float thrust, float brake, float adhesion,
                                             float sideGrip, char flag, float*, int* state, int wheelMode, short surface) {
    CVehicle* vehicle = (CVehicle*)this;
    char* v = (char*)this;
    const char* handling = this->field_384;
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
        adhesion *= *(const float*)(handling + 0xa4);

    float side = 0.0f;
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

    float forward = 0.0f;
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
        if (!gBikeWheelBraking_711 && fabsf(this->field_49c) < 0.01f) {
            float handlingMass = *(const float*)(handling + 4);
            if (this->field_594 == 10) {
                if (-0.05000000074505806 < forward && forward < 0.05000000074505806)
                    brake = (float)(gBrakeBase_caca14 * 0.5 / (handlingMass + 200.0));
            } else if (this->field_590 == 9) {
                brake = (float)(gBrakeBase_caca14 * 0.6000000238418579 / (handlingMass + 200.0));
            } else {
                double brakeScale = gBrakeBase_caca14;
                if (handlingMass < 500.0 || vehicle->m_modelIndex == 0x1b9)
                    brakeScale *= 0.20000000298023224;
                brake = (float)(brakeScale / handlingMass);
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
        if (*state != 3)
            *state = gBikeWheelDriving_711 && forwardSpeed < 0.10000000149011612 ? 1 : 2;
        float skidGrip = gBikeWheelSkidding_711 ? 1.0f : *(const float*)(handling + 0xa4);
        float scale = (float)((double)adhesion / sqrtf(forceSquared) * skidGrip);
        forward *= scale;
        side *= scale;
        if (sideGrip < 1.0f)
            side *= sideGrip;
    } else if (sideGrip < 1.0f) {
        if (!gBikeWheelSkidding_711)
            sideGrip *= *(const float*)(handling + 0xa4);
        if (sideGrip * sideGrip * adhesion * adhesion < forceSquared) {
            double limit = (double)sideGrip * adhesion;
            side *= (float)(limit / sqrtf(forceSquared));
        }
    }
    if (forward == 0.0f && side == 0.0f)
        return;

    CVector force = {
        fwd->x * forward + right->x * side,
        fwd->y * forward + right->y * side,
        fwd->z * forward + right->z * side};
    CVector direction = force;
    direction.Normalise();
    float length = sqrtf(force.MagnitudeSqrInline());
    float mass = vehicle->m_mass;
    CVector cross;
    CrossProduct_5b3220(&cross, point, &direction);
    float crossSquared = cross.MagnitudeSqrInline();
    float moveScale = length * mass;
    float turnScale = (float)(length * (1.0 / (crossSquared / vehicle->m_turnMass + 1.0 / vehicle->m_mass)));
    CVector move = {direction.x * moveScale, direction.y * moveScale, direction.z * moveScale};
    CVector turn = {direction.x * turnScale, direction.y * turnScale, direction.z * turnScale};
    vehicle->ApplyMoveForce(move);

    CMatrix* matrix = vehicle->m_matrix;
    float turnRight = turn.x * matrix->right.x + turn.y * matrix->right.y + turn.z * matrix->right.z;
    float pointRight = point->x * matrix->right.x + point->y * matrix->right.y + point->z * matrix->right.z;
    float pointUp = point->x * matrix->up.x + point->y * matrix->up.y + point->z * matrix->up.z;
    if (flag != 1 || (!gBikeWheelBraking_711 && !gBikeWheelReversing_711)) {
        CVector turnPoint = {
            point->x - matrix->right.x * pointRight,
            point->y - matrix->right.y * pointRight,
            point->z - matrix->right.z * pointRight};
        float scale = gBikeWheelTurnScale_711;
        CVector turnImpulse = {
            scale * (turn.x - matrix->right.x * turnRight),
            scale * (turn.y - matrix->right.y * turnRight),
            scale * (turn.z - matrix->right.z * turnRight)};
        vehicle->ApplyTurnForce(turnImpulse, turnPoint);
    }
    matrix = vehicle->m_matrix;
    CVector sidePoint = {matrix->up.x * pointUp, matrix->up.y * pointUp, matrix->up.z * pointUp};
    CVector sideImpulse = {matrix->right.x * turnRight, matrix->right.y * turnRight, matrix->right.z * turnRight};
    vehicle->ApplyTurnForce(sideImpulse, sidePoint);
}

struct CVehicleModel_712 {
    bool UsesSiren();
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x22];
    short field_22; // +0x22
}; // placeholder view of CVehicle
// models 407 416 423 and those of 0x70c4c0 (427 430 433 490 523 528 596-599 601; not 432)
// 0x7124a0
bool CVehicleModel_712::UsesSiren() {
    int m = this->field_22;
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
    const CVector delta = {
        x - (m_matrix ? &m_matrix->pos : (CVector*)&m_placement)->x,
        y - (m_matrix ? &m_matrix->pos : (CVector*)&m_placement)->y,
        z - (m_matrix ? &m_matrix->pos : (CVector*)&m_placement)->z};
    const float* bounds = (const float*)GetColModel();
    const CMatrix& matrix = *m_matrix;
    x = delta.y * matrix.right.y + delta.x * matrix.right.x + delta.z * matrix.right.z;
    x = delta.y * matrix.right.y + delta.x * matrix.right.x + delta.z * matrix.right.z;
    if (x < (float)(bounds[0] - radius))
        return 0;
    if ((float)(bounds[3] + radius) < x)
        return 0;
    x = delta.y * matrix.up.y + delta.x * matrix.up.x + delta.z * matrix.up.z;
    if (x < (float)(bounds[1] - radius))
        return 0;
    if ((float)(bounds[4] + radius) < x)
        return 0;
    x = delta.y * matrix.at.y + delta.x * matrix.at.x + delta.z * matrix.at.z;
    if (x < (float)(bounds[2] - radius))
        return 0;
    return !((float)(bounds[5] + radius) < x);
}

// 0x715cf0
void CVehicle::UpdateComponentTilt(void* frame, float heightA, float heightB, CVector anchor, bool flip) {
    if (!frame)
        return;

    CMatrix matrix;
    matrix.m_attached = 0;
    matrix.m_ownsAttached = 0;
    matrix.Attach((float*)((char*)frame + 0x10), false);
    CVector position = matrix.pos;
    float middleHeight = (float)((heightA + heightB) * 0.5);
    float heightDifference = heightA - heightB;
    float y = position.y - anchor.y;
    float z = middleHeight - anchor.z;
    float xAngle = -atan2f(z, y);
    float yAngle = atan2f(heightDifference, fabsf(anchor.x) * 2.0f); // sic: the original doubles |anchor.x|
    if (flip)
        xAngle = (float)(xAngle + (double)3.1415927410125732f);

    matrix.SetRotateX(xAngle);
    matrix.Func_5b14e0(yAngle);
    matrix.pos.x += position.x;
    matrix.pos.y += position.y;
    matrix.pos.z += position.z;
    matrix.UpdateRW();
}

#include "ColModel_41a.h"
struct CVehicleSC_7196 {
    bool Func_719630();
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x22];
    short field_22; // +0x22
    char pad_24[0x1c];
    unsigned int field_40; // +0x40
};
extern CVehicleSC_7196* gSpecialColVehicles_cb92d8[4]; // 0xcb92d8 (vehicles with their own col model copy)
extern CColModel_41a gColModel[4];                     // 0xcb9338
extern float gSpecialColVals_cb9238[4][10];            // 0xcb9238 (+0 100, +0x10..+0x1c zeroed)
void Func_417120(CColModel_41a* c);                    // 0x417120
struct CColModelOps_7196 {
    void Func_41a5a0();          // 0x41a5a0
    void Func_41a540(void* src); // 0x41a540 copied from src
};
extern char* gModelInfos_7196[]; // 0xb12818
// a special col model slot for the vehicle (+0x48b; flag 0x4000000 of +0x40): kept if it has one, else the
// first free of 4 gets a copy of its model's col model; false when all are used
// 0x719630
bool CVehicleSC_7196::Func_719630() {
    signed char k = ((char*)this)[0x48b];
    if (k > -1 && gSpecialColVehicles_cb92d8[k] == this)
        return true;
    for (int i = 0; i < 4; i++) {
        if (gSpecialColVehicles_cb92d8[i])
            continue;
        this->field_40 |= 0x4000000;
        ((char*)this)[0x48b] = (char)i;
        gSpecialColVehicles_cb92d8[i] = this;
        ((CEntity*)this)->RegisterReference((void**)(&gSpecialColVehicles_cb92d8[i]));
        CColModel_41a* c = &gColModel[i];
        Func_417120(c);
        if (!c->data)
            ((CColModelOps_7196*)c)->Func_41a5a0();
        ((CColModelOps_7196*)c)->Func_41a540(*(void**)(gModelInfos_7196[this->field_22] + 0x14));
        gSpecialColVals_cb9238[i][0] = 100.0f;
        gSpecialColVals_cb9238[i][4] = 0.0f;
        gSpecialColVals_cb9238[i][5] = 0.0f;
        gSpecialColVals_cb9238[i][6] = 0.0f;
        gSpecialColVals_cb9238[i][7] = 0.0f;
        return true;
    }
    return false;
}

extern CUnk_56061a gSurfaceInfos;                                                         // 0xc0c750
extern float g_d0d074;                                                                    // 0xd0d074
extern float g_d0d058;                                                                    // 0xd0d058
extern unsigned gFrameCounter;                                                            // 0xc0fd40
extern CPlaceable gWheelEffectsCamera_718;                                                // 0xbfc448
CVehicle* FindWheelEffectsPlayerVehicle_718(int player, bool remote);                     // 0x560da0
CPed* FindWheelEffectsPlayer_718(int player);                                             // 0x560ee0
bool GetWaterLevel(float x, float y, float z, float* level, bool waves, CVector* normal); // 0x725b30
float RandomFloat(float lo, float hi);                                                    // 0x41cc40
bool WheelEffectsInterior();                                                              // 0x7608d0
void RegisterWheelSkidmark_718(void* key, CVector* point, float dirX, float dirY, int state, char* flags,
                               float size); // 0x74cd20

struct CVehicleWheelEffects_718 {
    void UpdateDirt(void* point);                                        // 0x70cd90
    int AddSurfaceParticles(void* point, int slow, int force, bool wet); // 0x70cf00
    int Update(int surface, int damage, float contact, float speed, void* point, CVector* position,
               float side, int wheel, int state, char* flags, int effects); // 0x718b30
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x12c];
    float field_12c; // +0x12c
    char pad_130[0x380];
    float field_4b0; // +0x4b0
};

struct CFxWheelEffects_718 {
    void AddSparks(CVector* point, CVector* dir, float magnitude, int count, CVector across,
                   int type, float size, float life);                                             // 0x4a5630
    void AddWater(CVehicle* vehicle, CVector point, int force, bool submerged, float brightness); // 0x4a6200
    void Func_4a6600(CVehicle* vehicle, CVector point, int slow, float brightness);               // 0x4a6600
    void Func_4a68a0(CVehicle* vehicle, CVector point, int slow, float brightness);               // 0x4a68a0
    void Func_4a6b30(CVehicle* vehicle, CVector point, bool slow, float brightness);              // 0x4a6b30
    void Func_4a6dd0(CVehicle* vehicle, CVector point, bool slow, float brightness);              // 0x4a6dd0
    void Func_4a71a0(CVehicle* vehicle, CVector point, bool slow, float brightness);              // 0x4a71a0
};
struct CPlayerPed_627_70d {
    void Func_627620(char, float); // 0x627620 (defined in unit_625f30.cpp)
};
struct CUnk_6f53d0_70d {
    void Func_6f55a0(int state); // 0x6f55a0 (defined in unit_6f3e47.cpp)
};
extern CFxWheelEffects_718 gFx; // 0xb125e0

struct CAudioWheelEffects_718 {
    void ReportCollision(CEntity* a, CEntity* b, unsigned char surfaceA, unsigned char surfaceB,
                         void* point, CVector* normal, float impulse, float volume,
                         bool misc, bool oneShot); // 0x512fb0
};
extern CAudioWheelEffects_718 gAudioWheelEffects_718; // 0x93c998

struct CWheelParticleMultipliers_718 {
    CWheelParticleMultipliers_718* Set(float r, float g, float b, float a, float size,
                                       float rotation, float life); // 0x4b2990
    float red, green, blue, alpha, size, rotation, life;
};
struct CWheelDustFx_718 {
    void AddParticle(CVector* pos, CVector* velocity, float time, CWheelParticleMultipliers_718* mult,
                     float rotation, float brightness, float maxBrightness, bool local); // 0x4b1a90
};
extern CWheelDustFx_718* gWheelDustFx;                  // 0xb12604
extern CWheelDustFx_718* gUnderwaterExhaustFx_718;      // 0xb125e8
extern float gExhaustIdleVelocity_718;                  // 0xcb9460
extern unsigned gExhaustIdleInit_718;                   // 0xcb9464
extern float gExhaustChanceThreshold_718;               // 0x94bbe0
extern float gExhaustThrottleThreshold_718;             // 0x94bbdc
bool VectorsDiffer(const CVector* a, const CVector* b); // 0x46fd70
struct CVehicleExhaust_718 {
    void Func_718490();
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x12c];
    float field_12c; // +0x12c
    char pad_130[0x254];
    char* field_384; // +0x384
    char pad_388[0x114];
    float field_49c; // +0x49c
    char pad_4a0[0xf4];
    int field_594; // +0x594
};

// 0x718490
void CVehicleExhaust_718::Func_718490() {
    CVehicle* vehicle = (CVehicle*)this;
    char* data = (char*)this;
    if (vehicle->m_flags & 0x20000)
        return;
    CMatrixLink* matrix = vehicle->m_matrix;
    const CVector& vehiclePosition = matrix ? matrix->pos : *(CVector*)&vehicle->m_placement;
    const CVector& camera = gWheelEffectsCamera_718.m_matrix ? gWheelEffectsCamera_718.m_matrix->pos : *(CVector*)&gWheelEffectsCamera_718.m_placement;
    CVector toCamera = camera - vehiclePosition;
    float distanceSquared = toCamera.MagnitudeSqrInline();
    if (distanceSquared > 256.0f ||
        (distanceSquared > 64.0f && ((vehicle->m_modelIndex + gFrameCounter) & 1) == 0))
        return;

    char* model = gModelInfos_70f[vehicle->m_modelIndex];
    char* modelData = *(char**)(model + 0x5c);
    CVector primary = *(CVector*)(modelData + 0x48);
    CVector secondary = {-primary.x, primary.y, primary.z};
    CMatrix exhaustMatrix;
    exhaustMatrix.Func_5b2440(matrix);
    const char* handling = this->field_384;
    bool dual = (*(const unsigned*)(handling + 0xcc) & 0x2000) != 0;
    if (this->field_594 == 9) {
        ((CBike*)this)->CalculateLeanMatrix();
        exhaustMatrix.Func_5b1e10((CMatrix*)(data + 0x5cc));
        unsigned char variant = (unsigned char)data[0x438];
        switch (vehicle->m_modelIndex) {
            case 0x209:
                if (variant == 1 || variant == 2)
                    dual = true;
                break;
            case 0x20a:
                if (variant == 0 || variant == 1)
                    secondary = *(CVector*)(modelData + 0x84);
                break;
            case 0x245:
                if (variant == 2)
                    dual = true;
                break;
        }
    }

    CVector point[2] = {{0.0f, 0.0f, 0.0f}};
    if (VectorsDiffer(&primary, &point[0])) {
        CVector& moveSpeed = *(CVector*)vehicle->m_moveSpeed;
        float forwardSpeed = DotProduct(moveSpeed, vehicle->m_matrix->up);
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
        float throttle = this->field_49c;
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
            CWheelParticleMultipliers_718 mult;
            mult.Set(0.9f, 0.9f, 1.0f, alpha, 0.2f, 1.0f, life);
            const auto emit = [&](int pipe) {
                CWheelDustFx_718* effect = gWheelDustFx;
                if (underwater[pipe]) {
                    mult.alpha = alpha * 0.5f;
                    mult.size = 0.6f;
                    effect = gUnderwaterExhaustFx_718;
                }
                effect->AddParticle(&point[pipe], &velocity, 0.0f, &mult, -1.0f,
                                    this->field_12c, 0.6f, false);
            };
            for (int i = 0; i < 2; ++i) {
                emit(0);
                if (dual)
                    emit(1);
                if (gExhaustThrottleThreshold_718 < this->field_49c && (unsigned char)data[0x4b4] < 3) {
                    if (rand() & 1)
                        emit(0);
                    else if (dual)
                        emit(1);
                }
            }
        }
    }
    exhaustMatrix.Func_5b1130();
}

// 0x70cd90
void CVehicleWheelEffects_718::UpdateDirt(void* point) {
    char* vehicle = (char*)this;
    float& dirt = this->field_4b0;
    if ((unsigned char)gSurfaceInfos.Func_576eb0(((unsigned char*)point)[0x23]) || g_d0d074 >= (double)0.2f) {
        if (dirt > 1.0f)
            dirt = (float)(dirt - gTimeStep * (double)0.01f);
        return;
    }
    CVector& speed = (*(CVector*)&this->pad_0[68]);
    if ((unsigned char)gSurfaceInfos.Func_577070(((unsigned char*)point)[0x23])) {
        // Magnitude2D inlined in the original (float sum, then sqrt rounded to float)
        float s2 = speed.x * speed.x + speed.y * speed.y;
        if ((float)sqrt(s2) > (double)0.06f) {
            double increased = dirt + gTimeStep * (double)0.003f;
            dirt = (float)(increased > 15.0 ? 15.0 : increased);
        }
    } else if ((unsigned char)gSurfaceInfos.Func_577090(((unsigned char*)point)[0x23]) && (float)sqrt(speed.x * speed.x + speed.y * speed.y) > 0.04f && dirt > 4.0f) {
        double decreased = dirt - gTimeStep * (double)0.02f;
        dirt = (float)(decreased < 4.0 ? 4.0 : decreased);
    }
}

// 0x70cf00
int CVehicleWheelEffects_718::AddSurfaceParticles(void* point, int slow, int force, bool wet) {
    CVehicle* vehicle = (CVehicle*)this;
    if (!slow && !gSurfaceInfos.Func_576e90(((unsigned char*)point)[0x23]))
        return 0;
    CVector& position = *(CVector*)point;
    float brightness = this->field_12c;
    if (wet) {
        gFx.AddWater(vehicle, position, force, true, brightness);
        return 0;
    }
    if (gSurfaceInfos.Func_5770b0(((unsigned char*)point)[0x23])) {
        gFx.Func_4a6600(vehicle, position, force, brightness);
        return 0;
    }
    if (gSurfaceInfos.Func_5770d0(((unsigned char*)point)[0x23])) {
        gFx.Func_4a68a0(vehicle, position, force, brightness);
        return 1;
    }
    if (gSurfaceInfos.Func_5770f0(((unsigned char*)point)[0x23])) {
        gFx.Func_4a6b30(vehicle, position, force, brightness);
        return 0;
    }
    if (gSurfaceInfos.Func_577110(((unsigned char*)point)[0x23])) {
        if (!(g_d0d058 > 0.0f && RandomFloat(0.0f, 1.01f) > 0.5f))
            gFx.Func_4a71a0(vehicle, position, force, brightness);
        return 0;
    }
    if (gSurfaceInfos.Func_577130(((unsigned char*)point)[0x23])) {
        if (!(g_d0d058 > 0.0f && RandomFloat(0.0f, 1.01f) > 0.5f))
            gFx.Func_4a6dd0(vehicle, position, force, brightness);
        return 0;
    }
    if (gSurfaceInfos.Func_577150(((unsigned char*)point)[0x23]) && g_d0d058 > (double)0.4f &&
        !WheelEffectsInterior()) {
        gFx.AddWater(vehicle, position, force, false, brightness);
        return 0;
    }
    return 1;
}

// 0x718b30
int CVehicleWheelEffects_718::Update(int surface, int damage, float contact, float speed, void* point,
                                     CVector* position, float, int wheel, int state, char* flags, int effects) {
    CVehicle* playerVehicle = FindWheelEffectsPlayerVehicle_718(-1, false);
    CVehicle* vehicle = (CVehicle*)this;
    CVehicle* bytes = (CVehicle*)((char*)vehicle);
    if (vehicle->m_flags & 0x20000)
        return 0;
    const CVector& origin = vehicle->m_matrix ? vehicle->m_matrix->pos : *(CVector*)&vehicle->m_placement;
    const CVector& cam = gWheelEffectsCamera_718.m_matrix ? gWheelEffectsCamera_718.m_matrix->pos : *(CVector*)&gWheelEffectsCamera_718.m_placement;
    CVector delta;
    delta.x = cam.x - origin.x;
    delta.y = cam.y - origin.y;
    delta.z = cam.z - origin.z;
    float distanceSquared = delta.MagnitudeSqrInline();
    bool forceMarks = (((char*)bytes)[0x42d] & 1) != 0;
    if (distanceSquared > 625.0f && !forceMarks)
        return 0;
    unsigned phase = vehicle->m_modelIndex + gFrameCounter;
    bool emit = distanceSquared > 400.0 ? !(phase & 3) : (!(distanceSquared > 64.0f) && playerVehicle) || !(phase & 1);
    if (contact >= 1.0f)
        return 0;

    const unsigned char* collision = (unsigned char*)point;
    bool wet = gSurfaceInfos.Func_576eb0(collision[0x23]) != 0;
    if (!wet && (vehicle->m_physicalFlags & 0x8000000)) {
        float waterZ;
        if (GetWaterLevel(position->x, position->y, position->z, &waterZ, true, 0) &&
            position->z < waterZ)
            wet = true;
    }
    bool slow = speed < 1.0f;
    CVector& velocity = (*(CVector*)&bytes->m_moveSpeed);
    float traction = vehicle->m_gasPedal;
    if (damage == 1 && (speed > (double)0.1f || surface == 1) &&
        gSurfaceInfos.Func_576df0(collision[0x23]) == 1) {
        CVector sparkDirection = {-50.0f * velocity.x, -50.0f * velocity.y, -50.0f * velocity.z};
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
        gAudioWheelEffects_718.ReportCollision(vehicle, FindWheelEffectsPlayer_718(0), collision[0x20],
                                               collision[0x23], position, 0, 1.0f, 1.0f, false, true);
    }
    UpdateDirt(point);

    if (surface == 2 && (effects & 4))
        return 0;
    if (surface >= 1 && surface <= 3) {
        if ((surface == 1 || speed > (double)0.03f) && AddSurfaceParticles(point, slow, surface == 1, wet) &&
            emit) {
            CWheelParticleMultipliers_718 mult;
            float brightness = vehicle->m_fContactSurfaceBrightness;
            int type = vehicle->m_nVehicleSubType;
            if (surface == 1) {
                mult.Set(0.9f, 0.9f, 1.0f, 0.5f, 1.0f, 1.0f, 0.5f);
                if (velocity.Magnitude() > 0.15f) {
                    mult.alpha = 0.3f;
                    mult.size = 0.5f;
                }
            } else {
                mult.Set(0.9f, 0.9f, 1.0f, 0.5f, 0.7f, 1.0f, 0.3f);
            }
            if (type == 9 || type == 2) {
                mult.size *= 0.5f;
            } else if (type == 10) {
                mult.size *= 0.2f;
                mult.life *= 0.3f;
            }
            if (surface == 1) {
                float tractionMagnitude = fabsf(traction);
                CVector dustVelocity;
                dustVelocity.x = RandomFloat(0.0f, velocity.x * tractionMagnitude * -30.0f);
                dustVelocity.y = RandomFloat(0.0f, velocity.y * tractionMagnitude * -30.0f);
                dustVelocity.z = (float)((rand() % 10000) * (double)0.0001f * (double)0.8f);
                mult.red = mult.green = (float)(0.9f * RandomFloat(0.5f, 1.0f));
                gWheelDustFx->AddParticle(position, &dustVelocity, 0.0f, &mult, -1.0f, brightness, 0.6f, false);
            } else {
                float particlesPerSpeed = (type == 9 || type == 2 || type == 10) ? 3.0f : 2.0f;
                int count = (int)(velocity.Magnitude() * particlesPerSpeed);
                if (count < 1)
                    count = 1;
                CVector travel = {gTimeStep * velocity.x, gTimeStep * velocity.y, gTimeStep * velocity.z};
                CVector dustVelocity = {0.0f, 0.0f, 0.5f};
                for (int i = 0; i < count; ++i) {
                    mult.red = mult.green = (float)(0.9f * RandomFloat(0.5f, 1.0f));
                    float f = 1.0f - (float)i / count;
                    CVector previous = {position->x - f * travel.x, position->y - f * travel.y,
                                        position->z - f * travel.z};
                    gWheelDustFx->AddParticle(&previous, &dustVelocity, 0.3f, &mult, -1.0f,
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
    RegisterWheelSkidmark_718(((char*)bytes) + wheel, &skid, vehicle->m_matrix->up.x, vehicle->m_matrix->up.y, state, flags, size);
    return 0;
}

// ---- the driver's steering / idle anims (0x719710)
char* GetAssociation(void* clump, int id);                         // 0x4e07c0
char* BlendAnimation(void* clump, int group, int id, float delta); // 0x4de870
float GetStatValue(int stat);                                      // 0x56f540
extern int gDriveAnimSets_94ba54[][4];                             // 0x94ba54 (sets of 4 anim ids, 0x10 each)
extern char g_cb9470[][0x94];                                      // 0xcb9470 (+0 flags; indexed by handling +0xde)
extern unsigned char gActiveCam;                                   // 0xbfc4a1
extern char gCams_bfc5bc[][0x238];                                 // 0xbfc5bc (+0xc mode, +0x28 int)
// 0x719710
void CVehicle::ProcessDrivingAnims(int a0, int a1) {
    CVehicle* v = this;
    CPed* ped = (CPed*)((char*)a0);
    if (v->m_flags & 0x20000)
        return;
    if (!((CPed*)((char*)ped))->IsPlayer())
        return;
    void* clump = ped->m_rwObject;
    char* a = GetAssociation(clump, 0xbd);
    if ((char)a1)
        a = BlendAnimation(ped->m_rwObject, 0, 0xbd, 4.0f);
    if (a)
        return;
    float sp = sqrtf(m_moveSpeed[1] * m_moveSpeed[1] + m_moveSpeed[0] * m_moveSpeed[0] + m_moveSpeed[2] * m_moveSpeed[2]);
    char* handling = (*(char**)&v->m_pHandlingData);
    int* set;
    if (((char*)v)[0x429] & 8)
        set = gDriveAnimSets_94ba54[0];
    else if (this->m_nVehicleType == 5 && !(*(unsigned*)(handling + 0xcc) & 0x400))
        set = gDriveAnimSets_94ba54[1];
    else {
        unsigned f = *(unsigned*)g_cb9470[*(unsigned char*)(handling + 0xde)];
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
    char* a0n = GetAssociation(ped->m_rwObject, set[0]);
    char* a1n = GetAssociation(ped->m_rwObject, set[1]);
    char* a2n = GetAssociation(ped->m_rwObject, set[2]);
    char* a3n = GetAssociation(ped->m_rwObject, set[3]);
    if (!a0n) {
        if (GetAssociation(ped->m_rwObject, 0x3c))
            BlendAnimation(ped->m_rwObject, 0, set[0], 4.0f);
        return;
    }
    if (1.0f > *(float*)(a0n + 0x18))
        return;
    char* cam = gCams_bfc5bc[gActiveCam];
    if (a3n && *(short*)(cam + 0xc) == 0x10 && *(int*)(cam + 0x28) == 1)
        *(float*)(a3n + 0x1c) = -1000.0f;
    char* look = GetAssociation(ped->m_rwObject, 0x4a);
    if (!look) {
        look = GetAssociation(ped->m_rwObject, 0x4b);
        if (!look) {
            look = GetAssociation(ped->m_rwObject, 0x4c);
            if (!look)
                look = GetAssociation(ped->m_rwObject, 0x4d);
        }
    }
    if (!(((char*)v)[0x429] & 8) && 0.0f > this->m_gasPedal && !look &&
        ((CVehicle*)this)->Func_70b040() != 3 && ((CVehicle*)this)->Func_70b040() != 5) {
        if (*(short*)(cam + 0xc) == 0x10 && *(int*)(cam + 0x28) == 1)
            return;
        if (a3n) {
            if (!(1.0f > *(float*)(a3n + 0x18)))
                return;
            if (0.0f < *(float*)(a3n + 0x1c))
                return;
        }
        BlendAnimation(ped->m_rwObject, 0, set[3], 4.0f);
        return;
    }
    float s = this->m_steerAngle;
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
            BlendAnimation(ped->m_rwObject, 0, set[1], 4.0f);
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
            BlendAnimation(ped->m_rwObject, 0, set[2], 4.0f);
    }
    if (a3n)
        *(float*)(a3n + 0x1c) = -4.0f;
}

struct CVehicleSlot_71c {
    char d[0xa18];
};
// 0x710020 target: ?GetId@?$ObjectPool@UCVehicleSlot_71c@@@@QAEHH@Z
template int ObjectPool<CVehicleSlot_71c>::GetId(int);

// 0x71cf80 target: ?Delete@?$ObjectPool@UCVehicleSlot_71c@@@@QAEXPAUCVehicleSlot_71c@@@Z
template void ObjectPool<CVehicleSlot_71c>::Delete(CVehicleSlot_71c*);

// Out-of-line ObjectPool<0xa18>::New (Pool.h) for the vehicle pool.
// 0x71cf20 target: ?New@?$ObjectPool@UCVehicleSlot_71c@@@@QAEPAUCVehicleSlot_71c@@XZ
template CVehicleSlot_71c* ObjectPool<CVehicleSlot_71c>::New();
extern ObjectPool<CVehicleSlot_71c>* gVehiclePool; // 0xc018ac

// 0x71d360
bool IsVehiclePoolPointerValid_71d360(CVehicleSlot_71c* vehicle) {
    return gVehiclePool->IsValidPointer(vehicle);
}

// ---- CVehicle dtor (callees by address, layout by offset)
void RecordVehicleDeleted(CVehicle* v); // 0x4633e0
void RemoveTxdRef_766090(int slot);     // 0x766090
void ClearBlip(int type, int handle);   // 0x5a52d0
extern CFxManager gFxManager_71c;       // 0xb12650
int FindRecord(int key);                // 0x56c110
struct CRec_c09ae0_71c {
    void Func_56c930(); // 0x56c930
    void Func_56c140(); // 0x56c140
    char pad_0[0x318];
    CEntity* held;   // +0x318
    float field_31c; // +0x31c
    char pad_320[8];
};
typedef char CRec_c09ae0_71c_size_check[sizeof(CRec_c09ae0_71c) == 0x328 || sizeof(void*) != 4 ? 1 : -1];
extern CRec_c09ae0_71c gRecords[];                // 0xc09ae0
void Func_4408d0_71c(CVehicle* v, int a);         // 0x4408d0
extern int g_9e0be8;                              // 0x9e0be8
extern int g_9e0bec;                              // 0x9e0bec
extern int g_cb92d8_71c[];                        // 0xcb92d8
extern char gVtbl_CAEVehicleAudioEntity_8ad618[]; // 0x8ad618
extern char gVtbl_CAEAudioEntity[];               // 0x8a3170
struct CAEVehAudio_71c {
    void Func_507550(); // 0x507550
};
struct CAESound_71c {
    void Func_4fefa0(); // 0x4fefa0 (dtor of the member at +0x184)
};
struct CAEBase_71c {
    void Func_4fb500(); // 0x4fb500 (dtor of the member at +0x8)
};
// 0x70deb0
void CVehicle::Func_70deb0() {
    int index = FindRecord((intptr_t)this + 0xa320);
    if (index >= 0)
        gRecords[index].Func_56c930();
    ((unsigned char*)this)[0x4a8] &= 0x9f;
}

// 0x70def0
void CVehicle::Func_70def0() {
    gRecords[FindRecord((intptr_t)this + 0x1d)].Func_56c140();
}

// 0x70df40
CEntity* CVehicle::Func_70df40() {
    return gRecords[FindRecord((intptr_t)this + 0x1d)].held;
}

// 0x70df80
void CVehicle::Func_70df80(float value) {
    gRecords[FindRecord((intptr_t)this + 0x1d)].field_31c = value;
}

// 0x71cff0
CVehicle::~CVehicle() {
    CVehicle* v = this;
    RecordVehicleDeleted(this);
    this->m_nAlarmState = 0;
    if ((*(short*)&this->pad_598[0]) != -1) {
        (*(int*)&this->pad_598[4]) = 0;
        RemoveTxdRef_766090((*(short*)&this->pad_598[0]));
        (*(short*)&this->pad_598[0]) = -1;
        (*(short*)&this->pad_598[2]) = -1;
    }
    ((CVehicle_70b3*)this)->Func_70dcb0();
    ((CEntityDel*)this)->Func_543910();
    int idx = (char (*)[0xa18])(char*)v - (char (*)[0xa18])gVehiclePool->objects;
    ClearBlip(1, *(unsigned char*)&gVehiclePool->flags[idx] + (idx << 8));
    typedef void(__thiscall * VF)(void*);
    char* drv = (*(char**)&this->m_driver);
    if (drv)
        (*(VF*)(*(char**)drv + 0x54))(drv);
    for (unsigned short i = 0; i < (unsigned char)((char*)v)[0x488]; i++) {
        char* p = ((char**)((char*)v + 0x464))[i];
        if (p)
            (*(VF*)(*(char**)p + 0x54))(p);
    }
    if (this->field_490) {
        ((CFire*)this->field_490)->Func_549220();
        this->field_490 = 0;
    }
    UpdateCarCount(this, 1);
    if (((char*)v)[0x428] & 2) {
        g_9e0be8 -= 1;
        ((char*)v)[0x428] &= 0xfd;
    }
    if (((char*)v)[0x428] & 4) {
        g_9e0bec -= 1;
        ((char*)v)[0x428] &= 0xfb;
    }
    if (((char*)v)[0x48b] > -1) {
        g_cb92d8_71c[((char*)v)[0x48b]] = 0;
        ((char*)v)[0x48b] = (char)0xff;
    }
    for (int k = 0; k < 3; k++)
        if (((void**)((char*)v + 0x578))[k]) {
            gFxManager_71c.DestroyFxSystem((CFxSystem*)(((void**)((char*)v + 0x578))[k]));
            ((void**)((char*)v + 0x578))[k] = 0;
        }
    if (this->field_588) {
        RwTextureDestroy(this->field_588);
        this->field_588 = 0;
    }
    int r = FindRecord((intptr_t)(char*)v + 0x1d);
    if (r >= 0)
        gRecords[r].Func_56c930();
    if (!(v->m_physicalFlags & 0x20000000) && this->m_fHealth < 250.0)
        Func_4408d0_71c(this, 0);
    // the audio entity member (+0x138): its inline dtor
    char* a = (char*)v + 0x138;
    *(char**)a = gVtbl_CAEVehicleAudioEntity_8ad618;
    if (a[0xa4])
        ((CAEVehAudio_71c*)a)->Func_507550();
    ((CAESound_71c*)(a + 0x184))->Func_4fefa0();
    *(char**)a = gVtbl_CAEAudioEntity;
    ((CAEBase_71c*)(a + 8))->Func_4fb500();
}
// CVehicle's operator new: a vehicle pool slot
// 0x71d270
void* VehicleNew(unsigned size) { return gVehiclePool->New(); }

// a list node (the {0, 0} pair 0x4b02c0) with a cleared +0x8; placeholder
struct CNode_71e570 : CPair_4b02c0 {
    CNode_71e570();
    ~CNode_71e570();                                                        // 0x71e590 (jmp to ~CPair_4b02c0)
    char pad_c[0x10];                                                       // +0xc, rest of the 0x34 entry (the ctor leaves it alone)
    int field_1c;                                                           // +0x1c (0x71e840 tests it)
    char pad_20[0x14];                                                      // +0x20
    bool Func_71e8c0(int type, CVector* p, void* leader, float a, float b); // 0x71e8c0
    void Func_71ee20(float param_2);                                        // 0x71ee20
};

// whether p is a live vehicle of the pool that is a train (type 8) or has +0xb0 set
struct CVehicleLinkedUpgrades_71d {
    short Func_4d1700(int model); // 0x4d1700
};
extern CVehicleLinkedUpgrades_71d gUpgradeLinks; // 0xbc5e00
extern unsigned short gModelId_93ffe4;           // 0x93ffe4

// 0x71d320
void VehicleDelete_71d320(void* p) { gVehiclePool->Delete((CVehicleSlot_71c*)p); }

// 0x71d740
void CVehicle::Func_71d740(int model) {
    CVehicle* vehicle = this;
    char* modelInfo = gModelInfos_70f[model];
    int replaced = -1;
    if (!Func_70d270(model, (*(unsigned short*)(modelInfo + 0x12) >> 10) & 0x1f, &replaced)) {
        int linked = gUpgradeLinks.Func_4d1700(model);
        unsigned short flags = *(unsigned short*)(modelInfo + 0x12);
        unsigned char node = (flags >> 10) & 0x1f;
        if (!(flags & 0x100)) {
            replaced = ((CVehUpg_70d*)this)->Func_70d7f0(node);
            Func_719c90(model, node);
        } else {
            replaced = ((CVehUpg_70d*)this)->Func_70dc60(node);
            Func_70d9c0(model, node);
            if (node == 2) {
                (*(float*)&this->pad_438[32]) = *(float*)(gModelInfos_70f[this->m_modelIndex] + 0x40);
                Func_70d9c0(model, 5);
                Func_70d9c0(model, 4);
                Func_70d9c0(model, 7);
                if (this->m_nVehicleSubType == 0) {
                    unsigned& vehicleFlags = this->m_nHandlingFlags;
                    if (model == gModelId_93ffe4)
                        vehicleFlags |= 0x100000;
                    else if (!(*(unsigned*)((*(char**)&vehicle->m_pHandlingData) + 0xd0) & 0x100000))
                        vehicleFlags &= ~0x100000;
                }
            }
        }
        if (linked != -1) {
            unsigned short linkedFlags = *(unsigned short*)(gModelInfos_70f[linked] + 0x12);
            unsigned char linkedNode = (linkedFlags >> 10) & 0x1f;
            if (!(linkedFlags & 0x100))
                Func_719c90(linked, linkedNode);
            else
                Func_70d9c0(linked, linkedNode);
        }
    }
    short* entry = (short*)((char*)vehicle + 0x43a);
    for (int i = 0; i < 15; ++i, ++entry) {
        if (*entry == replaced)
            *entry = -1;
        if (*entry == -1) {
            *entry = (short)model;
            model = -1;
        }
    }
}

// 0x71df70
bool IsVehiclePointerValid(char* p) {
    int i = (char (*)[0xa18])p - (char (*)[0xa18])gVehiclePool->objects;
    if (i >= 0 && i < gVehiclePool->size && !gVehiclePool->flags[i].free) {
        if (*(int*)(p + 0x590) == 8 || *(int*)(p + 0xb0) != 0)
            return true;
        return false;
    }
    return false;
}

// CVehicle's operator delete: back into the vehicle pool
// 0x71d2e0
void VehicleDelete_71d2e0(void* p) { gVehiclePool->Delete((CVehicleSlot_71c*)p); }
// 0x71e570
CNode_71e570::CNode_71e570() { field_8 = 0; }
// 0x71e590 target: ??1CNode_71e570@@QAE@XZ
CNode_71e570::~CNode_71e570() {}

// 128 entries of 0x34 (nodes first), a free list and a second list after them, and a count
// (object 0xcba5c8, initialised by the game init paths 0x54bbb8 / 0x5d789d)
struct CEntryPool_71e {
    CEntryPool_71e();  // 0x71e5f0 (members only)
    ~CEntryPool_71e(); // 0x71e660 (members only)
    bool Init();
    int Func_71e790();                     // 0x71e790 picks a type
    bool Func_71ec60(int type, CVector p); // 0x71ec60
    int Func_71e840(int count);            // 0x71e840
    void Update(float t);
    CNode_71e570 entries[128]; // +0x0
    CList_4b0300 freeList;     // +0x1a00
    CList_4b0300 usedList;     // +0x1a0c
    int count;                 // +0x1a18
};
// every entry onto the free list
// 0x71e6d0
bool CEntryPool_71e::Init() {
    for (int i = 0; i < 128; i++)
        freeList.AddToFront((CListNode_4b0300*)&entries[i]);
    count = 0;
    return true;
}

// the real member is CNode_71e570::Func_71ee20; calling it through CNode_71e570 lets the compiler see its body
// (defined below) and reorder the `next` load in Update (92% -> 78%), so this call stays opaque
struct CPoolEntry_71e {
    void Func_71ee20(float t); // 0x71ee20
};
struct CListCount_71e {
    int GetCount(); // 0x4b03d0
};
void WorldRemove(char* e); // 0x57c480
struct CDeletable_71e {
    virtual void Delete(int flags);
};
struct CCamVis_71e {
    bool IsSphereVisible(CVector* c, float r); // 0x421f00
};
extern CCamVis_71e gCameraVis_71e;                               // 0xbfc448
extern CPlaceable gCamera_71e;                                   // 0xbfc448
extern char gEntryTypes_94bbf8[][0x2c];                          // 0x94bbf8 (+4: count range, low / high byte)
extern short g_c41b10;                                           // 0xc41b10
extern CList_4b0300 gEntryFree_cbbfc8;                           // 0xcbbfc8 (this pool's free list)
extern CList_4b0300 gEntryUsed_cbbfd4;                           // 0xcbbfd4 (this pool's used list)
bool Func_724f70_71e(CVector* p, float* level, float* b, int c); // 0x724f70
int RandomRange(int lo, int hi);                                 // 0x407320
// every second (player stat +0x8e above 50, free entries left): a group placed 25..40 ahead in deep
// water out of view; every used entry updated, finished ones (+0xd) freed with their object
// 0x71f760
void CEntryPool_71e::Update(float t) {
    unsigned now;
    if (*(unsigned char*)(*(char**)((char*)FindPlayerPed_70b(0) + 0x480) + 0x8e) > 0x32 &&
        (int)((now = gTimeMs_710) - count) > 1000 && ((CListCount_71e*)&freeList)->GetCount() > 0) {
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
        CVector* c = gCamera_71e.m_matrix ? &gCamera_71e.m_matrix->pos : (CVector*)&gCamera_71e.m_placement;
        p.x = c->x + p.x;
        p.y = c->y + p.y;
        p.z = c->z + p.z;
        float level, b;
        if (!gCameraVis_71e.IsSphereVisible(&p, 3.0f) && Func_724f70_71e(&p, &level, &b, 0) && level > 4.5f) {
            int type = Func_71e790();
            if (Func_71ec60(type, p)) {
                char info[0x2c];
                memcpy(info, gEntryTypes_94bbf8[type], 0x2c);
                int n = RandomRange((unsigned char)info[4], (unsigned char)info[5]);
                if (((CListCount_71e*)&freeList)->GetCount() < n)
                    n = ((CListCount_71e*)&freeList)->GetCount();
                void* leader = 0;
                for (int i = 0; i < n; i++) {
                    CListNode_4b0300* e = freeList.RemoveHead();
                    if (((CNode_71e570*)e)->Func_71e8c0(type, &p, leader, b, level))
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
        CListNode_4b0300* next = e->next;
        ((CPoolEntry_71e*)e)->Func_71ee20(t);
        e = next;
    }
    for (CListNode_4b0300* e = usedList.head; e;) {
        CListNode_4b0300* next = e->next;
        char* r = (char*)e;
        if (r[0xd]) {
            gEntryUsed_cbbfd4.Remove(e);
            gEntryFree_cbbfc8.AddToFront(e);
            WorldRemove(*(char**)(r + 8));
            if (*(char**)(r + 8))
                ((CDeletable_71e*)*(char**)(r + 8))->Delete(1);
            *(char**)(r + 8) = 0;
            g_c41b10 -= 1;
        }
        e = next;
    }
}

extern char* gLampModelInfo_71ad[];                            // 0xb12818
extern CPlaceable gLampCamera_71ad;                            // 0xbfc448
extern unsigned char gActiveCam;                               // 0xbfc4a1
extern char gCams[][0x238];                                    // 0xbfc5c8
extern float g_bfc538;                                         // 0xbfc538
extern float gHeadlampCoronaScale_71ad;                        // 0x94bbe4
extern float gTaillampCoronaScale_71ad;                        // 0x94bbe8
CVehicle* FindLampPlayerVehicle_71ad(int player, bool remote); // 0x560da0
void RegisterCorona(unsigned id, void* entity, unsigned char r, unsigned char g, unsigned char b,
                    unsigned char alpha, CVector* pos, float size, float farClip, unsigned char texture, char flare, char reflection,
                    char checkObstacles, char unk, float angle, char longDistance, float nearClip,
                    char fadeState, float fadeSpeed, char onlyFromBelow, char reflectionDelay); // 0x7310c0
struct CLampDamage_71ad {
    unsigned PanelState(int part); // 0x6f5470
};

static CVector LampOffset_71ad(CVehicle* vehicle, int index, bool rear) {
    char* mi = gLampModelInfo_71ad[vehicle->m_modelIndex];
    return *(CVector*)(*(char**)(mi + 0x5c) + index * 0x18 + (rear ? 0xc : 0));
}

static bool LampVisibleFromCamera_71ad(CVehicle* vehicle) {
    return *(short*)gCams[gActiveCam] != 0x10 || FindLampPlayerVehicle_71ad(-1, false) != vehicle;
}

static float LampCameraDirection_71ad(CVector* direction, CMatrix* matrix, CVector* offset) {
    CVector worldPosition;
    MultiplyMatrixWithVector(&worldPosition, matrix, offset);
    const CVector* camera = gLampCamera_71ad.GetPosition();
    direction->x = camera->x - worldPosition.x;
    direction->y = camera->y - worldPosition.y;
    direction->z = camera->z - worldPosition.z;
    return direction->NormaliseAndMag();
}

// 0x71ada0
bool CBike::DoHeadLightEffect(int index, CMatrix* matrix, bool right, bool disabled) {
    CVehicle* vehicle = (CVehicle*)this;
    CVehicle* v = vehicle;
    CVector position = LampOffset_71ad(vehicle, index, false);
    if (index == 1 && position.x == 0.0f && position.y == 0.0f && position.z == 0.0f)
        return false;
    float x = position.x;
    CVector forward;
    if (vehicle->m_matrix)
        forward = vehicle->m_matrix->up;
    else {
        forward.x = -(float)sin(vehicle->m_placement.heading);
        forward.y = (float)cos(vehicle->m_placement.heading);
        forward.z = 0.0f;
    }
    position.x += forward.x * 0.05f;
    position.y += forward.y * 0.05f;
    position.z += forward.z * 0.05f;
    if (!right)
        position.x -= x + x;
    CVector direction;
    float distance = LampCameraDirection_71ad(&direction, matrix, &position);
    float facing = DotProduct(matrix->up, direction);
    if (!disabled && 0.0f < facing && LampVisibleFromCamera_71ad(vehicle)) {
        float angle = sqrtf(facing);
        bool train = vehicle->m_nVehicleSubType == 6 && vehicle->m_modelIndex != 0x1c1;
        bool cool = (*(unsigned*)((*(char**)&v->m_pHandlingData) + 0xd0) & 0x400000) != 0;
        unsigned id = (uintptr_t)vehicle + (unsigned)right + index * 2;
        float farClip = (float)(g_bfc538 * 150.0);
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
        unsigned char rg = (unsigned char)(int)(brightness * (cool ? 190.0 : 210.0));
        unsigned char blue = (unsigned char)(int)(brightness * (cool ? 255.0 : 195.0));
        RegisterCorona(id, vehicle, rg, rg, blue, 128, &position, size, farClip, 1, 0, 1, 0, 0,
                       angle, 0, 0.5f, 0, 15.0f, 0, 0);
    }
    return !disabled;
}

// 0x71bb90
bool CBike::DoTailLightEffect(int index, CMatrix* matrix, bool right, bool disabled,
                              unsigned mode, bool lights) {
    CVehicle* vehicle = (CVehicle*)this;
    char* v = (char*)vehicle;
    short model = vehicle->m_modelIndex;
    if ((model == 0x1b7 || model == 0x1db) && ((CLampDamage_71ad*)(v + 0x5a0))->PanelState(6))
        return false;
    CVector position = LampOffset_71ad(vehicle, index, true);
    if (index == 1 && position.x == 0.0f && position.y == 0.0f && position.z == 0.0f)
        return false;
    if (!right)
        position.x = -position.x;
    CVector direction;
    float distance = LampCameraDirection_71ad(&direction, matrix, &position);
    float facing = -DotProduct(matrix->up, direction);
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
    bool braking = 0.0f < vehicle->m_brakePedal && !(v[0x428] & 0x20) && (*(void**)&vehicle->m_driver) != 0;
    unsigned char red = 0;
    if (braking)
        red = (unsigned char)(int)(brightness * 128.0);
    else if (lights)
        red = (unsigned char)(int)(brightness * 96.0);
    unsigned id = (uintptr_t)vehicle + (unsigned)right + 8 + index * 2;
    float farClip = (float)(g_bfc538 * 150.0);
    RegisterCorona(id, vehicle, red, 0, 0, 128, &position, size, farClip, 1, 0, 1, 0, 0,
                   angle, 0, 0.5f, 0, 15.0f, 0, 0);
    return braking || lights;
}

struct CVehicleBeamVertex_71b {
    CVector position;
    char pad_c[0xc];
    unsigned colour;
    char pad_1c[8];
};
typedef char CVehicleBeamVertex_size_check[sizeof(CVehicleBeamVertex_71b) == 0x24 || sizeof(void*) != 4 ? 1 : -1];
extern CVehicleBeamVertex_71b gTempVerts[];                                   // 0xcef2a8
extern unsigned short gTempIndices[];                                         // 0xced2a8
extern int gNumTempVerts;                                                     // 0xced22c
extern int gNumTempIndices;                                                   // 0xced2a0
void* RwIm3DTransform(void* vertices, int count, void* transform, int flags); // 0x823c60
int RwIm3DRenderIndexedPrimitive(int primitive, void* indices, int count);    // 0x823d60
int RwIm3DEnd();                                                              // 0x823d30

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
    CVector offset = {
        point.x + direction.x * amount,
        point.y + direction.y * amount,
        point.z + direction.z * amount};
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
    const CVector* camera = gLampCamera_71ad.GetPosition();
    CVector view = {camera->x - start.x, camera->y - start.y, camera->z - start.z};
    view.NormaliseAndMag();
    float facing = DotProduct(view, matrix->up);

    typedef int(__cdecl * SetState)(int, int);
    SetState renderState = (*(SetState*)&gRwEngineInstance->dOpenDevice.fpRenderStateSet);
    renderState(8, 0);
    renderState(6, 1);
    renderState(0xc, 1);
    renderState(10, 5);
    renderState(0xb, 2);
    renderState(7, 2);
    renderState(1, 0);
    renderState(0x14, 1);
    renderState(0x1d, 5);
    renderState(0x1e, 0);

    float tilt = vehicle->m_modelIndex == 0x212 ? 0.5f : 0.15f;
    CVector direction = VehicleBeamOffset_71b(matrix->up, matrix->at, -tilt);
    direction.Normalise();
    CVector perpendicular;
    CrossProduct_5b3220(&perpendicular, &direction, &view);
    perpendicular.Normalise();
    start = VehicleBeamOffset_71b(start, matrix->up, -0.1f);

    CVehicleBeamVertex_71b* vertices = gTempVerts;
    vertices[0].position = VehicleBeamOffset_71b(start, perpendicular, -0.05f);
    vertices[1].position = VehicleBeamOffset_71b(start, perpendicular, 0.05f);
    CVector end = VehicleBeamOffset_71b(start, direction, 3.0f);
    vertices[2].position = VehicleBeamOffset_71b(end, perpendicular, -0.5f);
    vertices[3].position = VehicleBeamOffset_71b(end, perpendicular, 0.5f);
    vertices[4].position = VehicleBeamOffset_71b(start, direction, 0.2f);
    unsigned colour = VehicleBeamColour_71b(facing);
    vertices[0].colour = colour;
    vertices[1].colour = colour;
    vertices[2].colour = 0xffffff;
    vertices[3].colour = 0xffffff;
    vertices[4].colour = colour;
    static const unsigned short indices[12] = {0, 1, 4, 1, 3, 4, 2, 3, 4, 0, 2, 4};
    memcpy(gTempIndices, indices, sizeof indices);
    gNumTempIndices = 12;
    gNumTempVerts = 5;
    if (RwIm3DTransform(vertices, 5, 0, 0x18)) {
        RwIm3DRenderIndexedPrimitive(3, gTempIndices, gNumTempIndices);
        RwIm3DEnd();
    }

    renderState(1, 0);
    renderState(8, 1);
    renderState(6, 1);
    renderState(10, 5);
    renderState(0xb, 6);
    renderState(0xc, 0);
    renderState(0x14, 2);
}

extern void* gTex_cdb308;                // 0xcdb308
extern void* gSingleHeadlightShadow_71b; // 0xcdb30c
void StoreVehicleLightShadow_74bdc0(CVehicle* vehicle, int idOffset, void* texture, CVector* pos,
                                    float frontX, float frontY, float sideX, float sideY, unsigned char r, unsigned char g,
                                    unsigned char b, float rearRange); // 0x74bdc0

static CVector FlatLightAxis_71b(const CVector& axis) {
    float scale = axis.x * axis.x + axis.y * axis.y;
    if (scale != 0.0f)
        scale = 1.0f / sqrtf(scale);
    CVector flat = {scale * axis.x, scale * axis.y, 0.0f};
    return flat;
}

// 0x71b7b0
void CBike::DoHeadLightReflectionSingle(CMatrix* matrix, bool right) {
    CVehicle* vehicle = (CVehicle*)this;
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
    StoreVehicleLightShadow_74bdc0(vehicle, (intptr_t)vehicle + 0x16, gSingleHeadlightShadow_71b, &point,
                                   front.x * length, front.y * length, front.y * halfWidth, -front.x * halfWidth, 45, 45, 45, 7.0f);
}

// 0x71b9c0
void CBike::DoHeadLightReflectionTwin(CMatrix* matrix) {
    CVehicle* vehicle = (CVehicle*)this;
    CVector offset = LampOffset_71ad(vehicle, 0, false);
    char* posMatrix = (*(char**)&this->m_matrix); // GetPosition() inlined: matrix ? &matrix->pos : &coords
    CVector point = *(CVector*)(posMatrix ? posMatrix + 0x30 : (char*)this + 4);
    CVector front = FlatLightAxis_71b(matrix->up);
    float halfWidth = (float)(offset.x * 4.0);
    float length = (float)(halfWidth * 2.0);
    float distance = offset.y + (float)(1.0 + length);
    point.x += front.x * distance;
    point.y += front.y * distance;
    point.z += 2.0f;
    StoreVehicleLightShadow_74bdc0(vehicle, (intptr_t)vehicle + 0x16, gTex_cdb308, &point,
                                   front.x * length, front.y * length, front.y * halfWidth, -front.x * halfWidth, 45, 45, 45, 7.0f);
}

// 0x71bb30
void CBike::DoHeadLightReflection(CMatrix* matrix, unsigned char mode, bool left, bool right) {
    if (mode & 1) {
        if (!left) {
            if (right)
                DoHeadLightReflectionSingle(matrix, true);
            return;
        }
        if (right)
            DoHeadLightReflectionTwin(matrix);
        else
            DoHeadLightReflectionSingle(matrix, false);
        return;
    }
    if (((CVehicle*)this)->m_modelIndex != 0x214) {
        DoHeadLightReflectionSingle(matrix, true);
        return;
    }
    DoHeadLightReflectionTwin(matrix);
}

extern char g_cb92e8;                  // 0xcb92e8
extern unsigned gVehicleLightTime_71b; // 0xc0fd74
extern float gVehicleBrakeLightR_71b;  // 0x94bbec
extern float gVehicleBrakeLightG_71b;  // 0x94bbf0
extern float gVehicleBrakeLightB_71b;  // 0x94bbf4
struct CVehicleLightDamage_71b {
    int Func_6f5420(int lamp); // 0x6f5420
};
struct CVehicleLightPopup_71b {
    int Func_5005e0(); // 0x5005e0
};
void AddLight(char type, float x, float y, float z, float dx, float dy, float dz,
              float distance, float r, float g, float b, char fog, char shadows, void* entity); // 0x73f180

// 0x71be90
void CBike::DoVehicleLights(CMatrix* matrix, unsigned mode) {
    if (g_cb92e8)
        return;
    CVehicle* vehicle = (CVehicle*)this;
    CAutomobile* v = (CAutomobile*)((char*)this);
    bool desired = ((CVehicle_70f7*)this)->Func_70f900();
    unsigned char& flags = (*(unsigned char*)&this->m_nVehicleUpperFlags);
    unsigned status = vehicle->m_typeStatus >> 3;
    int type = this->m_nVehicleSubType;
    if (desired != ((flags & 0x40) != 0) && status != 5) {
        if (status == 4 && type != 6) {
            if (flags & 0x40) {
                const CVector& camera = *gLampCamera_71ad.GetPosition();
                const CVector& position = *vehicle->GetPosition();
                if (fabsf(camera.x - position.x) + fabsf(camera.y - position.y) > 100.0)
                    flags &= 0xbf;
            }
        } else {
            flags = (flags & 0xbf) | ((unsigned)desired << 6);
        }
    }
    unsigned override = (unsigned char)((char*)v)[0x4a8] >> 3 & 3;
    bool force = override == 2;
    bool flashOff = false;
    if (override == 1)
        flags &= 0xbf;
    unsigned short timed = (*(unsigned short*)&this->m_nAlarmState);
    if (timed != 0 && timed != 0xffff && status != 5) {
        flashOff = (gVehicleLightTime_71b & 0x100) == 0;
        force = !flashOff;
    }
    if (vehicle->m_modelIndex == 0x1dd && status != 5 && (flags & 0x10)) {
        float& opening = ((CAutomobile*)((char*)v))->m_fPropRotate; // model 0x1dd is a car (gta-reversed does the same in CVehicle::DoVehicleLights)
        if ((flags & 0x40) || force || ((CVehicleLightPopup_71b*)this)->Func_5005e0()) {
            opening = (float)(opening + gTimeStep * (double)0.01f);
            if (opening > (double)0.69813174f)
                opening = 0.69813174f;
            if (opening < 0.69813174f)
                return;
        } else if (opening > 0.0f) {
            opening = (float)(opening - gTimeStep * (double)0.01f);
            if (opening < 0.0f)
                opening = 0.0f;
        }
    }
    unsigned char& visible = (*(unsigned char*)&this->pad_580[4]);
    visible &= 0xf0;
    CVehicleLightDamage_71b* damage = this->m_nVehicleType == 0 ? (CVehicleLightDamage_71b*)(((char*)v) + 0x5a0) : 0;
    bool bothSides = (mode & 1) != 0;
    bool ignoreDamage = (mode & 4) != 0;
    bool headRight = ignoreDamage || (damage && damage->Func_6f5420(1) == 0);
    bool headLeft = bothSides && (ignoreDamage || (damage && damage->Func_6f5420(0) == 0));
    bool rearRight = ignoreDamage || (damage && damage->Func_6f5420(3) == 0);
    bool rearLeft = bothSides && (ignoreDamage || (damage && damage->Func_6f5420(3) == 0));
    if (mode & 0x10)
        headRight = headLeft = false;
    if (mode & 0x20)
        rearRight = rearLeft = false;
    if (!(flags & 0x10))
        return;

    bool lampsOn = (flags & 0x40) || force;
    if (lampsOn || flashOff) {
        if (DoHeadLightEffect(0, matrix, true, flashOff || !headRight))
            visible |= 1;
        if (DoHeadLightEffect(0, matrix, false, flashOff || !headLeft))
            visible |= 2;
        for (int side = 0; side != 2; ++side) {
            bool right = side == 0;
            if (!(visible & (1 << side)))
                continue;
            CVector position = LampOffset_71ad(vehicle, 1, false);
            if (position.x == 0.0f && position.y == 0.0f && position.z == 0.0f)
                continue;
            CVector direction;
            if (vehicle->m_matrix)
                direction = vehicle->m_matrix->up;
            else {
                direction.x = -(float)sin(vehicle->m_placement.heading);
                direction.y = (float)cos(vehicle->m_placement.heading);
                direction.z = 0.0f;
            }
            float x = position.x;
            position = position + (0.05f * direction);
            if (!right)
                position.x -= x + x;
            float distance = LampCameraDirection_71ad(&direction, matrix, &position);
            float facing = DotProduct(matrix->up, direction);
            bool damaged = right ? !headRight : !headLeft;
            if (flashOff || damaged || !(facing > 0.0f) || !LampVisibleFromCamera_71ad(vehicle))
                continue;
            float angle = sqrtf(facing);
            bool train = type == 6 && vehicle->m_modelIndex != 0x1c1;
            bool cool = (*(unsigned*)((*(char**)&v->m_pHandlingData) + 0xd0) & 0x400000) != 0;
            unsigned id = (uintptr_t)vehicle + (right ? 3 : 2);
            float farClip = (float)(g_bfc538 * 150.0);
            if (angle > (train ? 0.85f : 0.9f) && distance < 40.0f) {
                unsigned char yellow = cool ? 150 : 160;
                RegisterCorona(id + 4, vehicle, yellow, yellow, cool ? 195 : 140, 255, &position,
                               train ? 0.3f : 0.075f, farClip, 4, 0, 0, 0, 0, angle, 0, 0.3f, 0, 15.0f, 0, 0);
            }
            float brightness = (float)(angle * 0.5 + (double)0.3f);
            float size = (float)(angle * gHeadlampCoronaScale_71ad * (1.0 - distance / 150.0));
            if (train) {
                brightness *= 2.0f;
                if (brightness > 1.0f)
                    brightness = 1.0f;
                size *= 4.0f;
            }
            unsigned char redGreen = (unsigned char)(int)(brightness * (cool ? 190.0 : 210.0));
            unsigned char blue = (unsigned char)(int)(brightness * (cool ? 255.0 : 195.0));
            RegisterCorona(id, vehicle, redGreen, redGreen, blue, 128, &position,
                           size, farClip, 1, 0, 1, 0, 0, angle, 0, 0.5f, 0, 15.0f, 0, 0);
        }
    }
    if (DoTailLightEffect(0, matrix, true, flashOff || !rearRight, mode, lampsOn || flashOff)) {
        visible |= 4;
        DoTailLightEffect(1, matrix, true, flashOff || !rearRight, mode, lampsOn || flashOff);
    }
    if (bothSides && DoTailLightEffect(0, matrix, false, flashOff || !rearLeft, mode, lampsOn || flashOff)) {
        visible |= 8;
        DoTailLightEffect(1, matrix, false, flashOff || !rearLeft, mode, lampsOn || flashOff);
    }
    if (!lampsOn || flashOff)
        return;
    if (type != 6)
        DoHeadLightReflection(matrix, (unsigned char)mode, headLeft, headRight);
    const CVector& position = *vehicle->GetPosition();
    const CVector& front = matrix->up;
    if (headLeft || headRight) {
        float* velocity = vehicle->m_moveSpeed;
        bool stationary = velocity[0] * velocity[0] + velocity[1] * velocity[1] < 0.20249998569488525;
        AddLight(1, position.x, position.y, position.z, front.x, front.y, front.z,
                 20.0f, 1.0f, 1.0f, 1.0f, stationary, 0, 0);
    }
    if ((rearRight || rearLeft) && this->m_brakePedal > 0.0f && !(flags & 0x20) && (*(void**)&this->m_driver)) {
        CVector point = position - (4.0f * front);
        AddLight(1, point.x, point.y, point.z, -front.x, -front.y, -front.z, 10.0f,
                 gVehicleBrakeLightR_71b, gVehicleBrakeLightG_71b, gVehicleBrakeLightB_71b, 0, 0, vehicle);
    }
}

struct CVehicleHorn_71a {
    void ProcessSirenAndHorn(bool enabled);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x22];
    short field_22; // +0x22
    char pad_24[0x438];
    unsigned short field_45c; // +0x45c
    char pad_45e[0xb6];
    int field_514; // +0x514
};
struct CVehicleHornPad_71a {
    bool Func_5508c0(); // 0x5508c0
};
extern CVehicleHornPad_71a gPad0Stick;          // 0xc007e8
extern unsigned char gSirenInputHistory_71a[5]; // 0xc008f9
extern unsigned char gSirenInputIndex_71a;      // 0xc008fe

// 0x71ab90
void CVehicleHorn_71a::ProcessSirenAndHorn(bool enabled) {
    char* vehicle = (char*)this;
    short model = this->field_22;
    int& horn = this->field_514;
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
            int index = gSirenInputIndex_71a;
            int previous = (index + 4) % 5;
            if (gSirenInputHistory_71a[index]) {
                if (gSirenInputHistory_71a[previous] && gSirenInputHistory_71a[(index + 3) % 5]) {
                    horn = 1;
                    return;
                }
            } else if (gSirenInputHistory_71a[previous] && !gSirenInputHistory_71a[(index + 1) % 5]) {
                horn = 0;
                vehicle[0x42d] ^= 0x80;
                return;
            }
            horn = 0;
            return;
        }
    }
    if ((unsigned char)enabled) {
        unsigned short value = this->field_45c;
        if (value == 0 || value == 0xffff || (vehicle[0x36] & 0xf8) == 0x28)
            horn = gPad0Stick.Func_5508c0() ? 1 : 0;
    }
}

struct CVehicleAnimGroup_71e {
    int Func_71e250(int animation);
    CVector GetEntryPoint_71e460(int index); // 0x71e460
    float GetAnimTime_71e3d0(int animation); // 0x71e3d0

    signed char group[2]; // +0x0
    int groupMask;        // +0x4
    int field_8;          // +0x8
    // +0xc general timing (gta-reversed sVehAnimGroupGeneralTiming, paired by offset; the switch in 0x71e3d0 agrees)
    float m_fGetInTime;   // +0xc
    float m_fJumpOutTime; // +0x10
    float m_fGetOutTime;  // +0x14
    float m_fCarJackTime; // +0x18
    float m_fFallOutTime; // +0x1c
};

// 0x71e250
int CVehicleAnimGroup_71e::Func_71e250(int animation) {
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
float CVehicleAnimGroup_71e::GetAnimTime_71e3d0(int animation) {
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
            return m_fGetInTime;
        case 0x180:
        case 0x181:
            return m_fJumpOutTime;
        case 0x175:
        case 0x176:
        case 0x177:
        case 0x178:
            return m_fGetOutTime;
        case 0x17a:
        case 0x17b:
            return m_fCarJackTime;
        case 0x183:
        case 0x184:
            return m_fFallOutTime;
        case 0x185:
        case 0x186:
        default:
            return 0.0f;
    }
}

char* GetAnimAssociation(int group, int id); // 0x4ddbd0
void UncompressAnimation(void* hier);        // 0x4de380
// the entry point offset (+0x40, 12 bytes each); a zero one is taken first from the end of the
// first sequence of its anim (index 0..6: 0x167, 0x169, 0x16b, 0x175, 0x177, 0x17a, 0x17b)
// 0x71e460
CVector CVehicleAnimGroup_71e::GetEntryPoint_71e460(int index) {
    CVector* p = (CVector*)((char*)this + 0x40) + index;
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
        char* hier = *(char**)(GetAnimAssociation(group, anim) + 0x10);
        char* seq = *(char**)(hier + 4);
        UncompressAnimation(hier);
        short n = *(short*)(seq + 6);
        if (n > 0) {
            union {
                unsigned char byte;
                struct {
                    unsigned char b0 : 1;
                    unsigned char b1 : 1;
                } bits;
            } flags;
            flags.byte = *(unsigned char*)(seq + 4);
            int last = n - 1;
            char* frame;
            if (flags.bits.b1) {
                frame = *(char**)(seq + 8) + last * 0x20;
            } else {
                frame = *(char**)(seq + 8) + last * 0x14;
            }
            *p = *(CVector*)(frame + 0x14); // sic for 0x14-byte frames (past the frame)
        }
    }
    return *p;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_94b9c8; // 0x94b9c8
// 0x89c830 target: ??__Eg_cb9220@@YAXXZ
float g_cb9220 = g_94b9c8 * 10.0; // 0xcb9220
extern float g_94bb2c;            // 0x94bb2c
// 0x89c850 target: ??__Eg_cb9320@@YAXXZ
float g_cb9320 = g_94bb2c * 10.0; // 0xcb9320

// global collision models (static initializers)
#include "ColModel_41a.h"
// 0x89c870 target: ??__EgColModel@@YAXXZ
// 0x89de80 target: ??__FgColModel@@YAXXZ
CColModel_41a gColModel[4]; // 0xcb9338
// 0x89c8a0 target: ??__EgColModel_cb93f8@@YAXXZ
// 0x89dea0 target: ??__FgColModel_cb93f8@@YAXXZ
CColModel_41a gColModel_cb93f8; // 0xcb93f8

struct BikeAnimation_70a970 {
    BikeAnimation_70a970* Reset();
    int group;
    float blend[6];
};

// 0x70a970
BikeAnimation_70a970* BikeAnimation_70a970::Reset() {
    blend[0] = 0.0f;
    group = 0;
    blend[1] = 0.0f;
    blend[2] = 0.0f;
    blend[3] = 0.0f;
    blend[4] = 0.0f;
    blend[5] = 0.0f;
    return this;
}

struct CVehicleDriverState_70c {
    void UpdatePreviousDriver();
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x42c];
    unsigned char field_42c; // +0x42c
    char pad_42d[0x33];
    void* field_460; // +0x460
    char pad_464[0x68];
    char* field_4cc; // +0x4cc
    char pad_4d0[0xe];
    short field_4de; // +0x4de
};

// 0x70c6d0
void CVehicleDriverState_70c::UpdatePreviousDriver() {
    char* vehicle = (char*)this;
    unsigned char& flags = this->field_42c;
    if (this->field_460) {
        if (!(flags & 0x20) && (vehicle[0x4a8] & 7) == 5) {
            this->field_4de = 1000;
            char** reference = (char**)(vehicle + 0x4e0);
            *reference = this->field_4cc;
            if (*reference)
                ((CEntity*)*reference)->RegisterReference((void**)(reference));
        }
        flags |= 0x20;
    } else {
        flags &= ~0x20;
    }
}

extern double gOffsetInvScale_8a4170; // 0x8a4170 (1.0 / 64.0)

// 0x71fa90 target: ??0CUnk_71fa50@@QAE@MMMCC@Z
CUnk_71fa50::CUnk_71fa50(float x, float y, float z, signed char a, signed char b)
    : x(x), y(y), z(z), field_c(a), field_d(b) {}

// 0x71fbe0
float CUnk_71fa50::Func_71fbe0() {
    return (float)(field_c * gOffsetInvScale_8a4170);
}

// 0x71fc00
float CUnk_71fa50::Func_71fc00() {
    return (float)(field_d * gOffsetInvScale_8a4170);
}

extern double gDraft_8a32d0; // 0x8a32d0

// Field offsets follow the original object layout.
struct BulkByte_70ad60 {
    unsigned char low : 7;
    unsigned char hi : 1;
};

class CBulkView_70ad60 {
public:
    int field_0;
    BulkByte_70ad60* buf; // +0x4
    int field_8;
    int cur; // +0xc
    void Func_710040(int param_2);
    long double Func_70e300();
    int Func_71cec0(int param_2);
    int Func_711c40(float param_2, float param_3);
};

// 0x70e300
long double CBulkView_70ad60::Func_70e300() {
    int param_1 = (intptr_t)this;
    if (((CVehicle*)param_1)->m_nVehicleSubType == 4) {
        return (long double)((float)*(unsigned char*)&((CPlane*)param_1)->m_nFiringMultiplier * (float)gDraft_8a32d0);
    }
    if (((CVehicle*)param_1)->m_nVehicleSubType == 3) {
        return (long double)((float)*(unsigned char*)&((CHeli*)param_1)->m_nFiringMultiplier * (float)gDraft_8a32d0);
    }
    return (long double)1;
}

// 0x710040
void CBulkView_70ad60::Func_710040(int param_2) {
    int idx = param_2 >> 8;

    buf[idx].hi = 0;
    buf[idx].low = param_2;
    int i = 0;
    cur = 0;
    while (!(i[(unsigned char*)buf] & 0x80))
        cur = ++i;
}

// 0x711c40
// shape from the asm: v+0x14 is a float* (0 = use this+4 as the base), the base is the
// per-axis offset; fVar3 / fVar4 are the two dot products, both tested against 0
int CBulkView_70ad60::Func_711c40(float param_2, float param_3) {
    char* v = (char*)this;
    char* p = (char*)((CVehicle*)this)->m_matrix;
    float* base = (float*)(p ? p + 0x30 : v + 4);
    float fX = param_2 - base[0];
    float* base2 = (float*)(p ? p + 0x30 : v + 4);
    float fY = param_3 - base2[1];
    float* q = (float*)p;
    float fVar3 = fY * q[5] + fX * q[4] + q[6] * 0.0;
    float fVar4 = fY * q[1] + fX * q[0] + q[2] * 0.0;
    if (((CVehicle*)this)->m_nVehicleType == 9) {
        if (0.0 < fVar3)
            return 0;
        return 2;
    }
    if (0.0 < fVar3)
        return 0.0 < fVar4 ? 1 : 0;
    return 0.0 < fVar4 ? 3 : 2;
}

// 0x71cec0
int CBulkView_70ad60::Func_71cec0(int param_2) {
    int* param_1 = (int*)this;
    unsigned char bVar1;
    int iVar2;
    int iVar3;
    int iVar4;
    unsigned char* pbVar5;

    iVar4 = param_2 >> 8;
    iVar2 = iVar4 * 0xa18;
    int result = iVar2 + *param_1;
    *(unsigned char*)(param_1[1] + iVar4) = *(unsigned char*)(param_1[1] + iVar4) & 0x7f;
    pbVar5 = (unsigned char*)(param_1[1] + iVar4);
    bVar1 = *pbVar5;
    bVar1 = (bVar1 ^ (unsigned char)param_2) & 0x7f;
    *pbVar5 ^= bVar1;
    iVar3 = 0;
    param_1[3] = 0;
    bVar1 = *(unsigned char*)param_1[1];
    while ((bVar1 & 0x80) == 0) {
        iVar3 = iVar3 + 1;
        param_1[3] = iVar3;
        bVar1 = *(unsigned char*)(param_1[1] + iVar3);
    }
    return result;
}

// 0x71fac0
void Func_71fac0(float* param_1, float param_2, float param_3, float param_4, unsigned int param_5, float param_6, float param_7, float param_8, unsigned int param_9, float param_10) {
    double fVar1;

    *(unsigned short*)(param_1 + 3) = 0;
    fVar1 = 1.0 - param_10;
    *param_1 = param_6 * param_10 + param_2 * fVar1;
    param_1[1] = param_7 * param_10 + param_3 * fVar1;
    param_1[2] = param_8 * param_10 + param_4 * fVar1;
    return;
}

extern float gDraft_8a2550;                                                                                                                                   // 0x8a2550
extern float gDraft_8a30e0;                                                                                                                                   // 0x8a30e0
extern unsigned int gDraft_c0fd74;                                                                                                                            // 0xc0fd74
float* BulkCall_71fb10(float*, float, float, float, unsigned int, float, float, float, unsigned int, float);                                                  // 0x71fb10
int BulkCall_772c40(float, float, float, float, float, float, unsigned int, int, unsigned int, unsigned int);                                                 // 0x772c40
void BulkCall_775f30(int, unsigned int, unsigned int, unsigned int, unsigned char, unsigned char, unsigned char, unsigned char, unsigned int, unsigned char); // 0x775f30
void BulkCall_775fd0(int);                                                                                                                                    // 0x775fd0

// Field offsets follow the original object layout.
class CBulkCallView_70ad60 {
public:
};

// 0x71fc50
void Func_71fc50(short* param_1, short* param_2, short* param_3, float* param_4) {
    short sVar1;
    float fVar2;
    short* psVar3;
    short sVar4;
    short sVar5;
    short sVar6;
    int iVar7;
    unsigned int* puVar8;
    int iVar9;
    int iVar10;
    short sVar11;
    unsigned char local_24[16];
    float local_14;
    float local_10;
    int local_c;
    int local_8;

    psVar3 = param_1;
    sVar1 = *param_2;
    local_10 = *(float*)(param_1 + 4);
    sVar4 = *param_3;
    local_14 = *(float*)(param_1 + 6);
    if (sVar1 == sVar4) {
        if (*param_1 != sVar1) goto LAB_0071fe53;
        sVar1 = param_2[1];
        sVar4 = param_3[1];
        sVar5 = sVar1;
        if (sVar4 <= sVar1) {
            sVar5 = sVar4;
        }
        if (sVar4 < sVar1) {
            sVar4 = sVar1;
        }
        iVar9 = (int)param_1[1];
        if ((iVar9 <= sVar5) || (sVar4 <= iVar9)) goto LAB_0071fe53;
        param_1 = (short*)(iVar9 - sVar1);
        if ((intptr_t)param_1 < 0) {
            param_1 = (short*)(sVar1 - iVar9);
        }
        fVar2 = (float)(intptr_t)param_1 / (float)((int)sVar4 - (int)sVar5);
    } else {
        sVar5 = param_2[1];
        sVar6 = param_3[1];
        if (sVar5 == sVar6) {
            if (param_1[1] != sVar5) goto LAB_0071fe53;
            sVar5 = sVar1;
            if (sVar4 <= sVar1) {
                sVar5 = sVar4;
            }
            sVar6 = sVar1;
            if (sVar1 <= sVar4) {
                sVar6 = sVar4;
            }
            iVar9 = (int)*param_1;
            if ((iVar9 <= sVar5) || (sVar6 <= iVar9)) goto LAB_0071fe53;
            param_1 = (short*)(iVar9 - sVar1);
            if ((intptr_t)param_1 < 0) {
                param_1 = (short*)(sVar1 - iVar9);
            }
            fVar2 = (float)(intptr_t)param_1 / (float)((int)sVar6 - (int)sVar5);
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
            iVar9 = (int)*param_1;
            local_c = (int)sVar6;
            if ((((iVar9 <= local_8) || (local_c <= iVar9)) || (iVar7 = (int)param_1[1], iVar7 <= sVar11)) || (sVar5 <= iVar7)) goto LAB_0071fe53;
            iVar10 = (int)sVar1;
            iVar9 = iVar9 - iVar10;
            if ((sVar4 - iVar10) * (iVar7 - param_2[1]) - ((int)param_3[1] - (int)param_2[1]) * iVar9 != 0) goto LAB_0071fe53;
            if (iVar9 < 0) {
                iVar9 = iVar10 - *param_1;
            }
            param_1 = (short*)iVar9;
            fVar2 = (float)(intptr_t)param_1 / (float)(local_c - local_8);
        }
    }
    puVar8 = (unsigned int*)
        BulkCall_71fb10((float*)(local_24), (float)(*(unsigned int*)(param_2 + 2)), (float)(*(unsigned int*)(param_2 + 4)), (float)(*(unsigned int*)(param_2 + 6)), (unsigned int)(*(unsigned int*)(param_2 + 8)), (float)(*(unsigned int*)(param_3 + 2)), (float)(*(unsigned int*)(param_3 + 4)), (float)(*(unsigned int*)(param_3 + 6)), (unsigned int)(*(unsigned int*)(param_3 + 8)), (float)(fVar2));
    *(unsigned int*)(psVar3 + 2) = *puVar8;
    *(unsigned int*)(psVar3 + 4) = puVar8[1];
    *(unsigned int*)(psVar3 + 6) = puVar8[2];
    *(unsigned int*)(psVar3 + 8) = puVar8[3];
LAB_0071fe53:
    local_10 = local_10 - *(float*)(psVar3 + 4);
    if (local_10 < 0.0) {
        local_10 = -local_10;
    }
    local_14 = local_14 - *(float*)(psVar3 + 6);
    if (local_14 < 0.0) {
        local_14 = -local_14;
    }
    *param_4 = local_14 + local_10 + *param_4;
    return;
}

extern double gIndexedDraft_8a31b8;       // 0x8a31b8
extern unsigned int gIndexedDraft_bfc44c; // 0xbfc44c
extern unsigned int gIndexedDraft_bfc45c; // 0xbfc45c

// Field offsets follow the original object layout.
class CBulkIndexedView_70ad60 {
public:
    void Func_71ed30(int param_2);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x1a0c];
    int field_1a0c; // +0x1a0c
};

// 0x71ed30
void CBulkIndexedView_70ad60::Func_71ed30(int param_2) {
    int param_1 = (intptr_t)this;
    int* piVar1;
    int iVar2;
    double dVar3;
    float* pfVar4;
    float* pfVar5;
    int iVar7;
    int iVar6;
    int aiStack_90[32];
    float local_10;
    float local_c;
    float local_8;

    iVar7 = 0;
    if (*(int*)(param_2 + 0x1c) != 0) {
        param_2 = *(int*)(param_2 + 0x1c);
    }
    iVar6 = this->field_1a0c;
    while (iVar2 = iVar6, iVar2 != 0) {
        iVar6 = *(int*)(iVar2 + 4);
        if ((iVar2 == param_2) || (*(int*)(iVar2 + 0x1c) == param_2)) {
            aiStack_90[iVar7] = iVar2;
            iVar7 = iVar7 + 1;
        }
    }
    iVar6 = 0;
    if (0 < iVar7) {
        do {
            pfVar5 = (float*)(gIndexedDraft_bfc45c + 0x30);
            if (gIndexedDraft_bfc45c == 0) {
                pfVar5 = (float*)&gIndexedDraft_bfc44c;
            }
            iVar2 = *(int*)(*(int*)(aiStack_90[iVar6] + 8) + 0x14);
            if (iVar2 != 0) {
                pfVar4 = (float*)(iVar2 + 0x30);
            } else {
                pfVar4 = (float*)(*(int*)(aiStack_90[iVar6] + 8) + 4);
            }
            local_10 = *pfVar4 - *pfVar5;
            local_c = pfVar4[1] - pfVar5[1];
            local_8 = pfVar4[2] - pfVar5[2];
            dVar3 = (double)(float)(local_8 * local_8 + local_c * local_c + local_10 * local_10);
            if (dVar3 <= gIndexedDraft_8a31b8) {
                return;
            }
            iVar6 = iVar6 + 1;
        } while (iVar6 < iVar7);
    }
    iVar6 = 0;
    if (0 < iVar7) {
        do {
            *(unsigned char*)(aiStack_90[iVar6] + 0xd) = 1;
            iVar6 = iVar6 + 1;
        } while (iVar6 < iVar7);
    }
    return;
}

class CMoreBulkCall_550480 {
public:
    void Call(short, unsigned char, int); // 0x550480
};
class CMoreBulkCall_70e790 {
public:
    unsigned int Call(int); // 0x70e790
};
class CMoreBulkCall_70e8c0 {
public:
    float* Call(float*, int); // 0x70e8c0
};
extern unsigned int gMoreDraft_c0fd74;                                                      // 0xc0fd74
unsigned int MoreBulkCall_76aeb0(int, int, float, float, float, float, unsigned int*, int); // 0x76aeb0
unsigned short* MoreBulkCall_550530(int);                                                   // 0x550530

// Field offsets follow the original object layout.

class CEhBulkCall_4b2b30 {
public:
    int* Call(int*, unsigned char); // 0x4b2b30
};
// CEventVehicleDied (0x14 bytes, vtable 0x8a4ef4): the ctor takes the vehicle, the dtor releases it
class CEhBulkEvent_4b8600 {
public:
    CEhBulkEvent_4b8600(void* veh); // 0x4b8600
    ~CEhBulkEvent_4b8600();         // 0x4b8690
    char b[0x14];
};
extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
unsigned int EhBulkCall_444000();            // 0x444000
void EhBulkCall_4405a0(int, int, char, int); // 0x4405a0

// Field offsets follow the original object layout.
class CEhBulkView_70ad60 {
public:
    void Func_70bd20();
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x460];
    char* field_460; // +0x460
    char pad_464[0x24];
    unsigned char field_488; // +0x488
};

// 0x70bd20
void CEhBulkView_70ad60::Func_70bd20() {
    int param_1 = (intptr_t)this;
    unsigned int uVar1;
    int iVar2 = 0;
    if (((intptr_t)this->field_460) != 0) {
        uVar1 = EhBulkCall_444000();
        if ((char)uVar1 == '\0') {
            EhBulkCall_4405a0(((intptr_t)this->field_460), 0x33, '\0', 0);
        }
        CEhBulkEvent_4b8600 ev((void*)param_1);
        char* ped = (this->field_460);
        char* intel = *(char**)(ped + 0x47c);
        CEhBulkCall_4b2b30* grp = (CEhBulkCall_4b2b30*)(intel + 0x68);
        grp->Call((int*)&ev, 0);
    }
    if (this->field_488 > 0) {
        int* piVar3 = (int*)(param_1 + 0x464);
        do {
            if (*piVar3 != 0) {
                uVar1 = EhBulkCall_444000();
                if ((char)uVar1 == '\0') {
                    EhBulkCall_4405a0(*piVar3, 0x33, '\0', 0);
                }
                CEhBulkEvent_4b8600 ev((void*)param_1);
                char* ped = *(char**)piVar3;
                CEhBulkCall_4b2b30* grp = (CEhBulkCall_4b2b30*)(*(char**)(ped + 0x47c) + 0x68);
                grp->Call((int*)&ev, 0);
            }
            iVar2 = iVar2 + 1;
            piVar3 = piVar3 + 1;
        } while (iVar2 < (int)(unsigned int)this->field_488);
    }
}

class CNextBulkCall_46f200 {
public:
    int Call(); // 0x46f200
};
class CNextBulkCall_4b1c70 {
public:
    void Call(unsigned int*); // 0x4b1c70
};
class CNextBulkCall_550480 {
public:
    void Call(int, unsigned char, int); // 0x550480
};
class CNextBulkCall_5509a0 {
public:
    short Call(); // 0x5509a0
};
class CNextBulkCall_5509f0 {
public:
    short Call(); // 0x5509f0
};
class CNextBulkCall_5510a0 {
public:
    bool Call(); // 0x5510a0
};
class CNextBulkCall_5510e0 {
public:
    bool Call(); // 0x5510e0
};
class CNextBulkCall_5fb9a0 {
public:
    bool Call(); // 0x5fb9a0
};
class CNextBulkCall_70e790 {
public:
    unsigned int Call(int); // 0x70e790
};
class CNextBulkCall_70e8c0 {
public:
    float* Call(float*, int); // 0x70e8c0
};
class CNextBulkCall_70eb20 {
public:
    void Call(char, int); // 0x70eb20
};
class CNextBulkCall_70eff0 {
public:
    void Call(); // 0x70eff0
};
class CNextBulkCall_70f430 {
public:
    void Call(int, char); // 0x70f430
};
class CNextBulkCall_71a660 {
public:
    int Call(unsigned int); // 0x71a660
};
class CNextBulkCall_71a820 {
public:
    void Call(unsigned int, int, char); // 0x71a820
};
class CNextBulkCall_71aa30 {
public:
    void Call(int, char); // 0x71aa30
};
class CNextBulkCall_71daa0 {
public:
    int Call(unsigned char*, unsigned int*); // 0x71daa0
};
extern double gNextDraft_8a1df8;                                                            // 0x8a1df8
extern double gNextDraft_8bd990;                                                            // 0x8bd990
extern float gNextDraft_94bb7c;                                                             // 0x94bb7c
extern float gNextDraft_94bb80;                                                             // 0x94bb80
extern float gNextDraft_94bb84;                                                             // 0x94bb84
extern float gNextDraft_d1629c;                                                             // 0xd1629c
extern unsigned char gNextDraft_bfc063;                                                     // 0xbfc063
extern unsigned char gNextDraft_cb92d0;                                                     // 0xcb92d0
extern unsigned char gNextDraft_d1628e;                                                     // 0xd1628e
extern unsigned int gNextDraft_94bb34;                                                      // 0x94bb34
extern unsigned int gNextDraft_94bb38;                                                      // 0x94bb38
extern unsigned int gNextDraft_94bb3c;                                                      // 0x94bb3c
extern unsigned int gNextDraft_94bb40;                                                      // 0x94bb40
extern unsigned int gNextDraft_94bb44;                                                      // 0x94bb44
extern unsigned int gNextDraft_94bb48;                                                      // 0x94bb48
extern unsigned int gNextDraft_94bb4c;                                                      // 0x94bb4c
extern unsigned int gNextDraft_94bb50;                                                      // 0x94bb50
extern unsigned int gNextDraft_94bb54;                                                      // 0x94bb54
extern unsigned int gNextDraft_94bb58;                                                      // 0x94bb58
extern unsigned int gNextDraft_94bb5c;                                                      // 0x94bb5c
extern unsigned int gNextDraft_94bb60;                                                      // 0x94bb60
extern unsigned int gNextDraft_94bb64;                                                      // 0x94bb64
extern unsigned int gNextDraft_94bb68;                                                      // 0x94bb68
extern unsigned int gNextDraft_94bb6c;                                                      // 0x94bb6c
extern unsigned int gNextDraft_94bb70;                                                      // 0x94bb70
extern unsigned int gNextDraft_94bb74;                                                      // 0x94bb74
extern unsigned int gNextDraft_94bb78;                                                      // 0x94bb78
extern unsigned int gNextDraft_94bb88;                                                      // 0x94bb88
extern unsigned int gNextDraft_94bb8c;                                                      // 0x94bb8c
extern unsigned int gNextDraft_94bb90;                                                      // 0x94bb90
extern unsigned int gNextDraft_94bb94;                                                      // 0x94bb94
extern unsigned int gNextDraft_94bb98;                                                      // 0x94bb98
extern unsigned int gNextDraft_94bb9c;                                                      // 0x94bb9c
extern unsigned int gNextDraft_94bba0;                                                      // 0x94bba0
extern unsigned int gNextDraft_94bba4;                                                      // 0x94bba4
extern unsigned int gNextDraft_94bba8;                                                      // 0x94bba8
extern unsigned int gNextDraft_94bbac;                                                      // 0x94bbac
extern unsigned int gNextDraft_94bbb0;                                                      // 0x94bbb0
extern unsigned int gNextDraft_94bbb4;                                                      // 0x94bbb4
extern unsigned int gNextDraft_94bbb8;                                                      // 0x94bbb8
extern unsigned int gNextDraft_94bbbc;                                                      // 0x94bbbc
extern unsigned int gNextDraft_94bbc0;                                                      // 0x94bbc0
extern unsigned int gNextDraft_94bbc4;                                                      // 0x94bbc4
extern unsigned int gNextDraft_94bbc8;                                                      // 0x94bbc8
extern unsigned int gNextDraft_94bbcc;                                                      // 0x94bbcc
extern unsigned int gNextDraft_b12818;                                                      // 0xb12818
extern unsigned int gNextDraft_c0fd74;                                                      // 0xc0fd74
extern unsigned int gNextDraft_cb92f0;                                                      // 0xcb92f0
extern unsigned int gNextDraft_cb92f4;                                                      // 0xcb92f4
extern unsigned int gNextDraft_cb92f8;                                                      // 0xcb92f8
extern unsigned int gNextDraft_cb92fc;                                                      // 0xcb92fc
extern unsigned int gNextDraft_cb9300;                                                      // 0xcb9300
extern unsigned int gNextDraft_cb9304;                                                      // 0xcb9304
extern unsigned int gNextDraft_cb9308;                                                      // 0xcb9308
extern unsigned int gNextDraft_cb930c;                                                      // 0xcb930c
extern unsigned int gNextDraft_cb9310;                                                      // 0xcb9310
extern unsigned int gNextDraft_cb9314;                                                      // 0xcb9314
extern unsigned int gNextDraft_cb9318;                                                      // 0xcb9318
extern unsigned int gNextDraft_cb931c;                                                      // 0xcb931c
extern unsigned int gNextDraft_d1627c;                                                      // 0xd1627c
extern unsigned short gNextDraft_d1628c;                                                    // 0xd1628c
int NextBulkCall_57d200(void*);                                                             // 0x57d200
unsigned int NextBulkCall_76aeb0(int, int, float, float, float, float, unsigned int*, int); // 0x76aeb0
unsigned short* NextBulkCall_550530(int);                                                   // 0x550530
unsigned char NextBulkCall_775f00(int);                                                     // 0x775f00
void* NextBulkCall_560da0(int, bool);                                                       // 0x560da0
void NextBulkCall_775fd0(int);                                                              // 0x775fd0

struct V3_70e4d0 {
    float x, y, z;
};
// 0x70e4d0
float* CVehicle::Func_70e4d0(float* param_2, int param_3) {
    unsigned int uVar6;
    unsigned int uVar5;
    int iVar2;
    short sVar1;
    float fVar3;
    float afVar9[3];

    sVar1 = this->m_modelIndex;
    iVar2 = *(int*)((&gNextDraft_b12818)[sVar1] + 0x5c);
    *(V3_70e4d0*)param_2 = *(V3_70e4d0*)(iVar2 + 0x9c);
    if (((param_2[0] != 0.0f) || (param_2[1] != 0.0f)) || (param_2[2] != 0.0f)) goto LAB_0070e56c;
    switch ((int)sVar1) {
        case 0x1a9:
            *(V3_70e4d0*)param_2 = *(V3_70e4d0*)&gNextDraft_94bb34;
            break;
        default:
            param_2[0] = 0.0f;
            param_2[1] = 0.0f;
            param_2[2] = 0.0f;
            goto LAB_0070e56c;
        case 0x1bf:
            *(V3_70e4d0*)param_2 = *(V3_70e4d0*)&gNextDraft_94bb58;
            break;
        case 0x1d0:
            *(V3_70e4d0*)param_2 = *(V3_70e4d0*)&gNextDraft_94bb94;
            break;
        case 0x1dc:
            *(V3_70e4d0*)param_2 = *(V3_70e4d0*)&gNextDraft_94bb70;
            goto LAB_0070e56c;
        case 0x1e7:
            *(V3_70e4d0*)param_2 = *(V3_70e4d0*)&gNextDraft_94bb40;
            goto LAB_0070e56c;
        case 0x1f1:
            *(V3_70e4d0*)param_2 = *(V3_70e4d0*)&gNextDraft_94bb4c;
            break;
        case 0x208:
            *(V3_70e4d0*)param_2 = *(V3_70e4d0*)&gNextDraft_94bb88;
            break;
        case 0x224:
            *(V3_70e4d0*)param_2 = *(V3_70e4d0*)&gNextDraft_94bb64;
            goto LAB_0070e56c;
        case 0x240:
            *(V3_70e4d0*)param_2 = *(V3_70e4d0*)&gNextDraft_cb92f0;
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
    int param_1 = (intptr_t)this;
    short sVar1;
    int iVar2;
    unsigned int* pOut;
    unsigned int uVar3;
    unsigned int uVar4;
    unsigned int uVar5;

    sVar1 = this->m_modelIndex;
    iVar2 = *(int*)((&gNextDraft_b12818)[sVar1] + 0x5c);
    pOut = (unsigned int*)param_2;
    uVar3 = *(unsigned int*)(iVar2 + 0x9c);
    pOut[0] = uVar3;
    uVar3 = *(unsigned int*)(iVar2 + 0xa0);
    uVar4 = *(unsigned int*)(iVar2 + 0xa4);
    pOut[1] = uVar3;
    pOut[2] = uVar4;
    if (((param_2[0] == 0.0) && (param_2[1] == 0.0)) && (param_2[2] == 0.0)) {
        switch ((int)sVar1) {
            case 0x1a9:
                uVar3 = gNextDraft_94bba0;
                uVar4 = gNextDraft_94bba4;
                pOut[0] = uVar3;
                uVar5 = gNextDraft_94bba8;
                pOut[1] = uVar4;
                pOut[2] = uVar5;
                break;
            default:
                param_2[0] = 0.0;
                param_2[1] = 0.0;
                param_2[2] = 0.0;
                return param_2;
            case 0x1bf:
                uVar3 = gNextDraft_cb92fc;
                uVar4 = gNextDraft_cb9300;
                pOut[0] = uVar3;
                uVar5 = gNextDraft_cb9304;
                pOut[1] = uVar4;
                pOut[2] = uVar5;
                return param_2;
            case 0x1d0:
                uVar3 = gNextDraft_cb9314;
                uVar4 = gNextDraft_cb9318;
                pOut[0] = uVar3;
                uVar5 = gNextDraft_cb931c;
                pOut[1] = uVar4;
                pOut[2] = uVar5;
                return param_2;
            case 0x1dc:
                uVar3 = gNextDraft_94bbac;
                uVar4 = gNextDraft_94bbb0;
                pOut[0] = uVar3;
                uVar5 = gNextDraft_94bbb4;
                pOut[1] = uVar4;
                pOut[2] = uVar5;
                return param_2;
            case 0x208:
                if (param_3 == 1) {
                    uVar3 = gNextDraft_94bbb8;
                    uVar4 = gNextDraft_94bbbc;
                    pOut[0] = uVar3;
                    uVar5 = gNextDraft_94bbc0;
                    pOut[1] = uVar4;
                    pOut[2] = uVar5;
                    return param_2;
                }
                if (param_3 == 2) {
                    uVar3 = gNextDraft_94bbc4;
                    uVar4 = gNextDraft_94bbc8;
                    pOut[0] = uVar3;
                    uVar5 = gNextDraft_94bbcc;
                    pOut[1] = uVar4;
                    pOut[2] = uVar5;
                    return param_2;
                }
                break;
            case 0x240:
                uVar3 = gNextDraft_cb9308;
                uVar4 = gNextDraft_cb930c;
                pOut[0] = uVar3;
                uVar5 = gNextDraft_cb9310;
                pOut[1] = uVar4;
                pOut[2] = uVar5;
                return param_2;
        }
    }
    return param_2;
}

// 0x70eb20
void CVehicle::Func_70eb20(char param_2, int param_3) {
    int param_1 = (intptr_t)this;
    unsigned int uVar1;

    switch (this->m_modelIndex) {
        case 0x1a9:
        case 0x240:
            uVar1 = 1;
            if (param_2 == '\0') {
                uVar1 = (*(unsigned char*)&this->pad_4e4[47]);
            }
            (*(unsigned char*)&this->pad_4e4[47]) = uVar1;
            if (param_3 == 1) {
                uVar1 = 4;
                (*(unsigned char*)&this->pad_4e4[47]) = uVar1;
                return;
            }
            goto LAB_0070eb72;
        case 0x1bf:
        case 0x1d0:
            uVar1 = 1;
            if (param_2 == '\0') {
                uVar1 = (*(unsigned char*)&this->pad_4e4[47]);
            }
            (*(unsigned char*)&this->pad_4e4[47]) = uVar1;
            break;
        case 0x1dc:
            uVar1 = 1;
            if (param_2 == '\0') {
                uVar1 = (*(unsigned char*)&this->pad_4e4[47]);
            }
            (*(unsigned char*)&this->pad_4e4[47]) = uVar1;
            if (param_3 == 1) {
                (*(unsigned char*)&this->pad_4e4[47]) = 2;
                return;
            }
        LAB_0070eb72:
            (*(unsigned char*)&this->pad_4e4[47]) = (unsigned char)uVar1;
            return;
        case 0x208:
            uVar1 = 1;
            if (param_2 == '\0') {
                uVar1 = (*(unsigned char*)&this->pad_4e4[47]);
            }
            (*(unsigned char*)&this->pad_4e4[47]) = uVar1;
            if (param_3 == 1) {
                (*(unsigned char*)&this->pad_4e4[47]) = 4;
                return;
            }
            if (param_3 == 2) {
                (*(unsigned char*)&this->pad_4e4[47]) = 3;
                return;
            }
    }
    return;
}

// 0x71aa30
void CVehicle::Func_71aa30(int param_2, char param_3) {
    int param_1 = (intptr_t)this;
    unsigned char bVar1;
    bool bVar2;
    unsigned int uVar3;
    float* pfVar4;
    void* pvVar5;
    int iVar6;
    int iVar7;
    unsigned char bVar8;
    int iVar9;
    CVector pos;
    CVector delta;

    if (param_2 == 1) {
        iVar6 = (*(int*)&this->pad_4e4[24]);
    } else {
        iVar6 = (*(int*)&this->pad_4e4[28]);
    }
    if ((param_3 == '\0') || (uVar3 = ((CNextBulkCall_70e790*)(param_1))->Call((int)(param_2)), gNextDraft_c0fd74 > uVar3 + iVar6)) {
        iVar6 = (*(int*)&this->m_matrix);
        pfVar4 = (float*)(iVar6 + 0x30);
        if (iVar6 == 0) {
            pfVar4 = (float*)(param_1 + 4);
        }
        pos = *(CVector*)pfVar4;
        ((CNextBulkCall_70e8c0*)(param_1))->Call((float*)(&delta), (int)(param_2));
        bVar8 = (*(unsigned char*)&this->pad_4a9[0]);
        bVar1 = bVar8 >> 2 & 3;
        if (bVar1 != 0) {
            delta.x = -delta.x;
        }
        pos.x = pos.x + delta.x;
        pos.y = delta.y + pos.y;
        pos.z = delta.z + pos.z;
        (*(unsigned char*)&this->pad_4a9[0]) = ((bVar1 == 0) * '\x04' ^ bVar8) & 0xc ^ bVar8;
        NextBulkCall_76aeb0((int)(param_1), (int)(0x15), (float)(pos.x), (float)(pos.y), (float)(pos.z), (float)(0.0), (unsigned int*)((unsigned int*)(iVar6 + 0x10)), (int)(0));
        if ((((*(void**)&this->m_driver) != (void*)0x0) &&
             (bVar2 = ((CNextBulkCall_5fb9a0*)((*(void**)&this->m_driver)))->Call(), bVar2)) &&
            ((iVar6 = *(int*)((*(int*)&this->m_driver) + 0x598), iVar6 == 0 || (iVar6 == 1)))) {
            iVar9 = 0;
            bVar8 = 0xa0;
            iVar7 = 0xf0;
            pvVar5 = NextBulkCall_550530((int)(iVar6));
            ((CNextBulkCall_550480*)(pvVar5))->Call((int)(iVar7), (unsigned char)(bVar8), (int)(iVar9));
        }
        if (param_2 == 1) {
            (*(unsigned int*)&this->pad_4e4[24]) = gNextDraft_c0fd74;
            return;
        }
        (*(unsigned int*)&this->pad_4e4[28]) = gNextDraft_c0fd74;
    }
    return;
}

// 0x71daa0
int CVehicle::Func_71daa0(unsigned char* param_2, unsigned int* param_3) {
    int param_1 = (intptr_t)this;
    double fVar1;
    float fVar2;
    bool bVar3;
    short sVar4;
    unsigned short uVar5;
    int iVar6;
    void* pvVar7;
    unsigned int uVar8;
    unsigned int uVar9;
    float* pfVar10;

    iVar6 = NextBulkCall_57d200((void*)((void*)param_1));
    pvVar7 = NextBulkCall_550530((int)(iVar6));
    switch (this->m_modelIndex) {
        case 0x1a9:
        case 0x240:
            uVar8 = ((CNextBulkCall_5509a0*)((intptr_t)pvVar7))->Call();
            if ((short)uVar8 == 2) {
                *param_2 = 1;
                return 0;
            }
            sVar4 = ((CNextBulkCall_5509f0*)(pvVar7))->Call();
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
            uVar8 = ((CNextBulkCall_5509a0*)((intptr_t)pvVar7))->Call();
            if ((short)uVar8 == 2) {
                *param_2 = 1;
            }
            if (((this->m_modelIndex == 0x1d0) && (gNextDraft_cb92d0 != '\0')) &&
                ((gNextDraft_bfc063 != '\0' && (uVar8 = ((CNextBulkCall_5509a0*)((intptr_t)pvVar7))->Call(), (short)uVar8 == 1)))) {
                *param_2 = (unsigned char)uVar8;
            }
            *param_3 = 0;
            return 0;
        case 0x1dc:
            uVar8 = ((CNextBulkCall_5509a0*)((intptr_t)pvVar7))->Call();
            if ((short)uVar8 == 2) {
                *param_2 = 1;
                *param_3 = 0;
                return 0;
            }
            break;
        case 0x208:
            *param_3 = 0;
            uVar8 = gNextDraft_c0fd74;
            sVar4 = ((CNextBulkCall_5509f0*)(pvVar7))->Call();
            if ((sVar4 == 1) && ((*(int*)&this->pad_4d4[0]) + 2000U < gNextDraft_c0fd74)) {
                iVar6 = (*(int*)&this->m_matrix);
                pfVar10 = (float*)(iVar6 + 0x30);
                if (iVar6 == 0) {
                    pfVar10 = (float*)(param_1 + 4);
                }
                fVar1 = (float)gNextDraft_8bd990;
                fVar2 = (float)gNextDraft_8a1df8;
                NextBulkCall_76aeb0((int)(param_1), (int)(0x3a), (float)(*pfVar10 + *(float*)(iVar6 + 0x20) * fVar2 + *(float*)(iVar6 + 0x10) * fVar1), (float)(pfVar10[1] + *(float*)(iVar6 + 0x14) * fVar1 + *(float*)(iVar6 + 0x24) * fVar2), (float)(pfVar10[2] + fVar1 * *(float*)(iVar6 + 0x18) + fVar2 * *(float*)(iVar6 + 0x28)), (float)(0.0), (unsigned int*)((unsigned int*)(iVar6 + 0x10)), (int)(0));
                (*(unsigned int*)&this->pad_4d4[0]) = gNextDraft_c0fd74;
            }
            sVar4 = ((CNextBulkCall_5509f0*)(pvVar7))->Call();
            if (sVar4 != 2) {
                uVar9 = ((CNextBulkCall_5510e0*)((intptr_t)pvVar7))->Call();
                if ((char)uVar9 != '\0') {
                    *(unsigned int*)&((CPlane*)param_1)->m_FireMissilePressedTime = uVar8;
                    *(unsigned int*)&((CPlane*)param_1)->m_LastMissileTarget = 0;
                    return 0;
                }
                bVar3 = ((CNextBulkCall_5510a0*)(pvVar7))->Call();
                if (bVar3) {
                    if (*(int*)&((CPlane*)param_1)->m_FireMissilePressedTime == 0) {
                        *(unsigned int*)&((CPlane*)param_1)->m_FireMissilePressedTime = uVar8;
                    }
                    iVar6 = ((CNextBulkCall_71a660*)(param_1))->Call((unsigned int)(*(unsigned int*)&((CPlane*)param_1)->m_LastMissileTarget));
                    if ((iVar6 == 0) || (iVar6 != *(int*)&((CPlane*)param_1)->m_LastMissileTarget)) {
                        *(unsigned int*)&((CPlane*)param_1)->m_FireMissilePressedTime = uVar8;
                    }
                    gNextDraft_d1627c = 0;
                    if (0x5dc < uVar8 - *(int*)&((CPlane*)param_1)->m_FireMissilePressedTime) {
                        gNextDraft_d1628c = 0xff;
                        gNextDraft_d1629c = 0x3f800000;
                        gNextDraft_d1628e = 0;
                        *(int*)&((CPlane*)param_1)->m_LastMissileTarget = iVar6;
                        return 0;
                    }
                    gNextDraft_d1629c = 0;
                    gNextDraft_d1628c = 0xffff;
                    gNextDraft_d1628e = 0xff;
                    *(int*)&((CPlane*)param_1)->m_LastMissileTarget = iVar6;
                    return 0;
                }
                *(unsigned int*)&((CPlane*)param_1)->m_FireMissilePressedTime = 0;
                *(unsigned int*)&((CPlane*)param_1)->m_LastMissileTarget = 0;
                return 0;
            }
            uVar5 = NextBulkCall_775f00((int)(0));
            if (((char)uVar5 == '\0') || (*(int*)&((CPlane*)param_1)->m_FireMissilePressedTime == 0)) {
                *param_3 = 1;
                return 0;
            }
            iVar6 = ((CNextBulkCall_71a660*)(param_1))->Call((unsigned int)(*(unsigned int*)&((CPlane*)param_1)->m_LastMissileTarget));
            if (((iVar6 != 0) && (iVar6 == *(int*)&((CPlane*)param_1)->m_LastMissileTarget)) &&
                (0x5dc < uVar8 - *(int*)&((CPlane*)param_1)->m_FireMissilePressedTime)) {
                *param_3 = 2;
                gNextDraft_d1629c = 0x3f800000;
                gNextDraft_d1628c = 0xff;
                gNextDraft_d1628e = 0;
                gNextDraft_d1627c = 0;
                return iVar6;
            }
            *param_3 = 1;
            return 0;
    }
    *param_3 = 0;
    return 0;
}

// 0x71dfd0
void CVehicle::Func_71dfd0() {
    CHeli* param_1 = (CHeli*)(intptr_t)((intptr_t)this);
    void* pvVar1;
    char cVar2;
    void* pvVar3;
    unsigned int uVar4;
    int iVar5;
    union {
        unsigned int u;
        unsigned int* p;
    } U8; // slot -8 reused as array pointer
    union {
        unsigned char c;
        int n;
    } U4; // slot -4 reused as count

    pvVar3 = (void*)0x0;
    if (((this->m_nVehicleSubType == 4) &&
         (pvVar1 = NextBulkCall_560da0((int)(-1), (bool)(false)), (void*)((int)(intptr_t)param_1) == pvVar1)) &&
        (*(int*)&((CPlane*)((int)(intptr_t)param_1))->m_FireMissilePressedTime == 0)) {
        NextBulkCall_775fd0((int)(0));
    }
    if ((*(unsigned int*)(((int)(intptr_t)param_1) + 0x40) & 0x20000000) == 0) {
        uVar4 = 0;
        U4.c = 0;
        U8.u = 0;
        if ((*(unsigned char*)(((int)(intptr_t)param_1) + 0x36) >> 3 == 0) || (*(unsigned char*)(((int)(intptr_t)param_1) + 0x36) >> 3 == 8)) {
            pvVar3 = (void*)((CNextBulkCall_71daa0*)(((int)(intptr_t)param_1)))->Call((unsigned char*)((unsigned char*)&U4.c), (unsigned int*)(&U8.u));
            uVar4 = U8.u;
            ((CNextBulkCall_70eb20*)(((int)(intptr_t)param_1)))->Call((char)(U4.c), (int)(U8.u));
            cVar2 = U4.c;
        } else {
            cVar2 = '\0';
            if (((*(unsigned char*)&this->m_nVehicleLowerFlags) & 0x10) != 0) {
                cVar2 = '\x01';
                uVar4 = 1;
                if ((this->m_modelIndex == 0x208) && (this->pad_4e4[47] == '\x03')) {
                    uVar4 = 2;
                }
            }
        }
        switch ((*(unsigned char*)&this->pad_4e4[47])) {
            case 1:
                if (cVar2 != '\0') {
                    ((CNextBulkCall_70eff0*)(((int)(intptr_t)param_1)))->Call();
                }
                break;
            case 2:
                if (uVar4 != 0) {
                    ((CNextBulkCall_71aa30*)(((int)(intptr_t)param_1)))->Call((int)(uVar4), (char)('\x01'));
                }
                break;
            case 3:
                if (uVar4 != 0) {
                    if ((*(unsigned char*)(((int)(intptr_t)param_1) + 0x36) >> 3 != 0) && (*(unsigned char*)(((int)(intptr_t)param_1) + 0x36) >> 3 != 8)) {
                        cVar2 = (*(char*)&this->m_autoPilot.m_nCarMission);
                        if ((cVar2 == '#') || ((cVar2 == ';' || (cVar2 == '?')))) {
                            pvVar3 = NextBulkCall_560da0((int)(-1), (bool)(false));
                        } else {
                            pvVar3 = (*(void**)&this->m_autoPilot.m_TargetEntity);
                        }
                    }
                    if (pvVar3 != (void*)0x0) {
                        ((CNextBulkCall_71a820*)(((int)(intptr_t)param_1)))->Call((unsigned int)((uintptr_t)pvVar3), (int)(uVar4), (char)('\x01'));
                    }
                }
                break;
            case 4:
                if (uVar4 != 0) {
                    ((CNextBulkCall_70f430*)(((int)(intptr_t)param_1)))->Call((int)(uVar4), (char)('\x01'));
                }
        }
        if (this->m_nVehicleSubType == 3) {
            U8.u = *(unsigned int*)&((CHeli*)((int)(intptr_t)param_1))->m_ppGunflashFx;
        } else {
            if (this->m_nVehicleSubType != 4) {
                return;
            }
            U8.u = *(unsigned int*)&((CPlane*)((int)(intptr_t)param_1))->m_pGunParticles;
        }
        iVar5 = 0;
        if (U8.u != 0) {
            switch ((*(unsigned short*)&this->m_modelIndex)) {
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
                    pvVar3 = (void*)U8.p[iVar5];
                    if (pvVar3 != (void*)0x0) {
                        pvVar1 = (void*)((CNextBulkCall_46f200*)((void*)((int)(intptr_t)param_1)))->Call();
                        ((CNextBulkCall_4b1c70*)(pvVar3))->Call((unsigned int*)(pvVar1));
                    }
                    iVar5 = iVar5 + 1;
                } while (iVar5 < U4.n);
            }
        }
    }
    return;
}

class CLayoutBulkCall_543910 {
public:
    void Call(); // 0x543910
};
class CLayoutBulkCall_70dcb0 {
public:
    void Call(); // 0x70dcb0
};
void LayoutBulkCall_766090(int); // 0x766090 RemoveTxdRef

// Field offsets follow the original object layout.
class CLayoutBulkView_70ad60 {
public:
    void Func_7104a0();
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x59c];
    unsigned int field_59c; // +0x59c
};

// 0x7104a0
void CLayoutBulkView_70ad60::Func_7104a0() {
    unsigned short* idx = (unsigned short*)((char*)this + 0x598);
    unsigned short id = idx[0];
    short m1 = -1;
    if (m1 != (short)id) {
        this->field_59c = 0;
        LayoutBulkCall_766090((short)id);
        int r = -1; // sic: the original ORs the (void) result with -1
        idx[0] = (unsigned short)r;
        idx[1] = (unsigned short)(m1 | r);
    }
    ((CLayoutBulkCall_70dcb0*)this)->Call();
    ((CLayoutBulkCall_543910*)this)->Call();
}

class CBranchBulkCall_41a380 {
public:
    void Call(float*, int); // 0x41a380
};
class CBranchBulkCall_4b1a90 {
public:
    void Call(void*, void*, float, void*, float, float, float, bool); // 0x4b1a90
};
class CBranchBulkCall_4b2990 {
public:
    void* Call(float, float, float, float, float, float, float); // 0x4b2990
};
class CBranchBulkCall_545010 {
public:
    unsigned char* Call(); // 0x545010
};
extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
extern double gBranchDraft_8a1dd8;                   // 0x8a1dd8
extern double gBranchDraft_8a1f20;                   // 0x8a1f20
extern double gBranchDraft_8a2228;                   // 0x8a2228
extern float gBranchDraft_8a1dc8;                    // 0x8a1dc8
extern float gBranchDraft_8a1fc8;                    // 0x8a1fc8
extern float gBranchDraft_8a2550;                    // 0x8a2550
extern float gBranchDraft_8a2b70;                    // 0x8a2b70
extern float gBranchDraft_8a5624;                    // 0x8a5624
extern float gBranchDraft_8bd750;                    // 0x8bd750
extern unsigned int gBranchDraft_bfc44c;             // 0xbfc44c
extern unsigned int gBranchDraft_b12610;             // 0xb12610
extern unsigned int gBranchDraft_bfc45c;             // 0xbfc45c
unsigned int BranchBulkCall_853e0c();                // 0x853e0c
void* BranchBulkCall_5b3320(float*, float*, float*); // 0x5b3320

// Field offsets follow the original object layout.
class CBranchBulkView_70ad60 {
public:
    void Func_7181a0();
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x14];
    void* field_14; // +0x14
};

// 0x7181a0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CBranchBulkView_70ad60::Func_7181a0() {
    int param_1 = (intptr_t)this;
    double fVar1;
    float* pfVar2;
    void* pvVar3;
    int iVar4;
    float* pfVar5;
    int iVar6;
    unsigned char local_d4[28];
    unsigned char local_b8[12];
    unsigned char local_ac[12];
    unsigned char local_a0[12];
    double local_94;
    float local_8c;
    float local_88;
    float local_84;
    unsigned int local_80;
    unsigned int local_7c;
    unsigned int local_78;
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
    float local_4c;
    float local_48;
    float local_44;
    float local_40;
    float local_3c;
    int local_38;
    float local_34;
    float local_30;
    float local_2c;
    float local_28;
    float local_24;
    float local_20;
    float local_1c;
    float local_18;
    float local_14;
    float local_10;
    float local_c;
    float local_8;

    pfVar5 = (float*)((*(int*)&this->field_14) + 0x30);
    if ((*(int*)&this->field_14) == 0) {
        pfVar5 = (float*)(param_1 + 4);
    }
    if (gBranchDraft_bfc45c == 0) {
        pfVar2 = (float*)&gBranchDraft_bfc44c;
    } else {
        pfVar2 = (float*)(gBranchDraft_bfc45c + 0x30);
    }
    local_18 = *pfVar2 - *pfVar5;
    local_14 = pfVar2[1] - pfVar5[1];
    local_10 = pfVar2[2] - pfVar5[2];
    local_c = local_10 * local_10 + local_14 * local_14 + local_18 * local_18;
    if (local_c <= (float)gBranchDraft_8a2228) {
        pvVar3 = ((CBranchBulkCall_545010*)((void*)param_1))->Call();
        pvVar3 = *(void**)((intptr_t)pvVar3 + 0x2c);
        local_38 = (int)*(short*)((intptr_t)pvVar3 + 4);
        iVar6 = 0;
        if (0 < local_38) {
            do {
                ((CBranchBulkCall_41a380*)(pvVar3))->Call((float*)(local_a0), (int)((unsigned int)*(unsigned short*)(*(int*)((intptr_t)pvVar3 + 0x18) + iVar6 * 8)));
                BranchBulkCall_5b3320((float*)(&local_18), (float*)(this->field_14), (float*)(local_a0));
                ((CBranchBulkCall_41a380*)(pvVar3))->Call((float*)(local_b8), (int)((unsigned int)*(unsigned short*)(*(int*)((intptr_t)pvVar3 + 0x18) + 2 + iVar6 * 8)));
                BranchBulkCall_5b3320((float*)(&local_68), (float*)(this->field_14), (float*)(local_b8));
                ((CBranchBulkCall_41a380*)(pvVar3))->Call((float*)(local_ac), (int)((unsigned int)*(unsigned short*)(*(int*)((intptr_t)pvVar3 + 0x18) + 4 + iVar6 * 8)));
                BranchBulkCall_5b3320((float*)(&local_8c), (float*)(this->field_14), (float*)(local_ac));
                ((CBranchBulkCall_4b2990*)(local_d4))->Call((float)(1.0), (float)(1.0), (float)(1.0), (float)(gBranchDraft_8a2b70), (float)(gBranchDraft_8a5624), (float)(0.0), (float)(gBranchDraft_8bd750));
                local_34 = local_68 - local_18;
                local_30 = local_64 - local_14;
                local_2c = local_60 - local_10;
                local_50 = local_8c - local_68;
                local_4c = local_88 - local_64;
                local_48 = local_84 - local_60;
                iVar4 = (gta_missing_at(0x718343, "unwritten call in bulk reconstruction"), (int)0);
                if (0 < 1 - iVar4) {
                    local_94 = 1.0 - gBranchDraft_8a1dd8;
                    local_c = (float)(1 - iVar4);
                    do {
                        iVar4 = BranchBulkCall_853e0c();
                        local_8 = (float)iVar4 / (float)gBranchDraft_8a1f20;
                        local_1c = local_8 * (float)local_94 + (float)gBranchDraft_8a1dd8;
                        iVar4 = BranchBulkCall_853e0c();
                        local_8 = (float)iVar4 / (float)gBranchDraft_8a1f20;
                        fVar1 = (local_1c - 0.0) * local_8 + 0.0;
                        local_5c = fVar1 * local_50;
                        local_58 = local_4c * fVar1;
                        local_54 = fVar1 * local_48;
                        local_44 = local_34 * local_1c;
                        local_40 = local_30 * local_1c;
                        local_3c = local_1c * local_2c;
                        local_28 = local_44 + local_18;
                        local_24 = local_40 + local_14;
                        local_20 = local_3c + local_10;
                        local_74 = local_28 + local_5c;
                        local_70 = local_24 + local_58;
                        local_6c = local_20 + local_54;
                        local_80 = 0;
                        local_7c = 0;
                        local_78 = 0;
                        local_1c = fVar1;
                        ((CBranchBulkCall_4b1a90*)(gBranchDraft_b12610))->Call((void*)(&local_74), (void*)(&local_80), (float)(0.0), (void*)(local_d4), (float)(gBranchDraft_8a1dc8), (float)(gBranchDraft_8a2550), (float)(gBranchDraft_8a1fc8), (bool)(false));
                        local_c = (float)((int)local_c + -1);
                    } while (local_c != 0.0);
                }
                iVar6 = iVar6 + 1;
            } while (iVar6 < local_38);
        }
    }
    return;
}

// === Drafted unstarted functions (47) ===
#include "Unk_unit_70ad60.h"
#include "Vehicle.h"
#include "Weapon.h"
#include "events/EventClasses.h"
#include "DamageCalc.h"
#include "TaskManager.h"
#include "Pad.h"
#include "AudioEngine.h"
#include "PedModelInfo.h"

// 0x70b260
bool CVehicle::Func_70b260(CEntity* by, int weapon, char* out) {
    int param_2 = (intptr_t)by;
    unsigned int param_3 = weapon;
    char* param_4 = out;
    char cVar1;
    int iVar2;

    if ((this->m_vehicleFlagBytes[2] & 0x20) == 0) {
        return 0;
    }
    if (((((this->m_typeStatus & 0xf8) != 0) && ((this->m_physicalFlags & 0x400000) != 0)) && (iVar2 = (intptr_t)FindPlayerPed(0xffffffff), param_2 != iVar2)) &&
        (iVar2 = (intptr_t)FindPlayerVehicle_560da0(0xffffffff, 0), param_2 != iVar2)) {
        return 0;
    }
    iVar2 = (intptr_t)FindPlayerPed(0xffffffff);
    if (((iVar2 != 0) && (iVar2 = (intptr_t)FindPlayerPed(0xffffffff), param_2 == iVar2)) &&
        (iVar2 = (intptr_t)FindPlayerPed(0xffffffff), *(int*)(iVar2 + 0xfc) == (intptr_t)this)) {
        return 0;
    }
    *param_4 = '\0';
    cVar1 = ((CPhysical*)this)->Func_5557b0(param_3, (bool*)param_4);
    if (cVar1 == '\0') {
        return 0;
    }
    if (((*param_4 != '\0') && ((this->m_typeStatus & 0xf8) == 0)) &&
        (this->m_fHealth < gDraft_70ad60__DAT_008a3940)) {
        return 0;
    }
    return 1;
}

// 0x70b3a0
bool CVehicle::Func_70b3a0(CPed* ped) {
    int param_1 = (intptr_t)this;
    int param_2 = (intptr_t)ped;
    int iVar1;
    float fVar2;
    int* piVar3;
    float fVar4;
    float fVar5;
    float fVar6;
    float fVar7;
    float fVar8;

    if (this->m_nVehicleType == 9) {
        iVar1 = (*(int*)&this->m_matrix);
        fVar8 = (float)gDraft_70ad60__DAT_008a8cc8;
        fVar6 = *(float*)(iVar1 + 0x10) * fVar8;
        fVar7 = *(float*)(iVar1 + 0x14) * fVar8;
        fVar8 = fVar8 * *(float*)(iVar1 + 0x18);
        fVar4 = ped->m_mass * (float)gDraft_70ad60__DAT_008ade08;
        fVar5 = fVar4 * *(float*)(iVar1 + 0x20);
        fVar2 = *(float*)(iVar1 + 0x24) * fVar4;
        fVar4 = fVar4 * *(float*)(iVar1 + 0x28);
    } else {
        fVar6 = *(float*)((*(int*)&ped->m_matrix) + 0x30) -
                *(float*)((*(int*)&this->m_matrix) + 0x30);
        fVar7 = *(float*)((*(int*)&ped->m_matrix) + 0x34) -
                *(float*)((*(int*)&this->m_matrix) + 0x34);
        fVar8 = 0.0;
        fVar4 = ped->m_mass * (float)gDraft_70ad60__DAT_008a2430;
        fVar2 = 0.0;
        fVar5 = 0.0;
    }
    ((CPhysical*)((intptr_t)this))->ApplyTurnForce(DraftVec_70ad60(fVar5, fVar2, fVar4), DraftVec_70ad60(fVar6, fVar7, fVar8));
    iVar1 = 0;
    if ((*(char*)&this->m_nMaxPassengers) != '\0') {
        piVar3 = (int*)(param_1 + 0x464);
        do {
            if (*piVar3 == 0) {
                piVar3 = (int*)(param_1 + 0x464 + iVar1 * 4);
                *piVar3 = param_2;
                ((CEntity*)param_2)->RegisterReference((void**)piVar3);
                (*(char*)&this->m_nNumPassengers) = (*(char*)&this->m_nNumPassengers) + '\x01';
                return 1;
            }
            iVar1 = iVar1 + 1;
            piVar3 = piVar3 + 1;
        } while (iVar1 < (int)(unsigned int)this->m_nMaxPassengers);
    }
    return 0;
}

// 0x70bf30
float __fastcall DraftFunc_70ad60_70bf30(int param_1) {
    float fVar1;
    float fVar2;
    float fVar3;
    unsigned short uVar5;
    unsigned short uVar4;

    fVar1 = *(float*)(*(int*)(param_1 + 0x14) + 0x28);
    fVar3 = fVar1;
    if (*(int*)(param_1 + 0x590) != 9) {
        uVar4 = (unsigned short)((unsigned int)fVar1 >> 0x10);
        fVar3 = (float)((unsigned int)uVar4 << 0x10);
        if (fVar1 < (float)gDraft_70ad60__DAT_008a1d10 != (fVar1 == (float)gDraft_70ad60__DAT_008a1d10)) {
            fVar2 = (float)gDraft_70ad60__DAT_008a8cc8;
            fVar3 = (float)CONCAT22(uVar4, (unsigned short)(fVar1 < fVar2) << 8 |
                                               (unsigned short)(NAN(fVar1) || NAN(fVar2)) << 10 |
                                               (unsigned short)(fVar1 == fVar2) << 0xe);
            if (fVar1 >= fVar2) {
                return fVar3;
            }
        }
    }
    fVar1 = *(float*)(param_1 + 0x4c) * *(float*)(param_1 + 0x4c) +
            *(float*)(param_1 + 0x44) * *(float*)(param_1 + 0x44) +
            *(float*)(param_1 + 0x48) * *(float*)(param_1 + 0x48);
    uVar5 = (unsigned short)((unsigned int)fVar3 >> 0x10);
    if (gDraft_70ad60__DAT_008add80 >= fVar1) {
        fVar1 = *(float*)(param_1 + 0x58) * *(float*)(param_1 + 0x58) +
                *(float*)(param_1 + 0x50) * *(float*)(param_1 + 0x50) +
                *(float*)(param_1 + 0x54) * *(float*)(param_1 + 0x54);
        fVar3 = (float)CONCAT22(uVar5, (unsigned short)(gDraft_70ad60__DAT_008add80 < fVar1) << 8 |
                                           (unsigned short)(NAN(gDraft_70ad60__DAT_008add80) || NAN(fVar1)) << 10 |
                                           (unsigned short)(gDraft_70ad60__DAT_008add80 == fVar1) << 0xe);
        if (gDraft_70ad60__DAT_008add80 < fVar1) {
            return fVar3;
        }
        return (float)CONCAT31((int)((unsigned int)fVar3 >> 8), 1);
    }
    return (float)CONCAT22(uVar5, (unsigned short)(gDraft_70ad60__DAT_008add80 < fVar1) << 8 |
                                      (unsigned short)(NAN(gDraft_70ad60__DAT_008add80) || NAN(fVar1)) << 10 |
                                      (unsigned short)(gDraft_70ad60__DAT_008add80 == fVar1) << 0xe);
}

// 0x70c3a0
void DraftFunc_70ad60_70c3a0(unsigned int* param_1) {
    char cVar1;
    int iVar2;
    int* piVar3;

    if (param_1[0x118] != 0) {
        cVar1 = DraftCall_70ad60_444000();
        if (cVar1 == '\0') {
            Func_4405a0((CPed*)(param_1[0x118]), 0x37, 0, 0);
        }
        DRAFT_VCALL(DraftVfn0_70ad60, param_1[0x118], 0x54)((void*)param_1[0x118]);
    }
    iVar2 = 0;
    if (*(char*)(param_1 + 0x122) != '\0') {
        piVar3 = (int*)(param_1 + 0x119);
        do {
            if (*piVar3 != 0) {
                cVar1 = DraftCall_70ad60_444000();
                if (cVar1 == '\0') {
                    Func_4405a0((CPed*)(*piVar3), 0x37, 0, 0);
                }
                DRAFT_VCALL(DraftVfn0_70ad60, *piVar3, 0x54)((void*)*piVar3);
            }
            iVar2 = iVar2 + 1;
            piVar3 = piVar3 + 1;
        } while (iVar2 < (int)(unsigned int)*(unsigned char*)(param_1 + 0x122));
    }
    WorldRemove((CEntity*)(param_1));
    DRAFT_VCALL(DraftVfn1_70ad60, param_1, 0)((void*)param_1, 1);
    return;
}

// 0x70c760
double __stdcall DraftFunc_70ad60_70c760(float param_1, int param_2) {
    // 0x8bd7d8 and 0x8a1dc8 are read as floats (fld DWORD), the others as doubles
    if (param_2 == 1 || param_2 == 2) {
        if (param_1 < gDraft_70ad60__DAT_008a1d70) {
            return *(float*)&gDraft_70ad60__DAT_008a1dc8;
        }
        if (param_1 < gDraft_70ad60__DAT_008a2310) {
            param_1 = (float)(param_1 - gDraft_70ad60__DAT_008a1d70);
            return param_1;
        }
        if (*(float*)&gDraft_70ad60__DAT_008bd7d8 > param_1) {
            return *(float*)&gDraft_70ad60__DAT_008a1dc8;
        }
        param_1 = (float)((param_1 - gDraft_70ad60__DAT_008a1ee0) + gDraft_70ad60__DAT_008a1d70);
        return param_1;
    }
    if (!(param_1 < gDraft_70ad60__DAT_008a2a30)) {
        param_1 = (float)(param_1 - gDraft_70ad60__DAT_008a2a30);
        return param_1;
    }
    return *(float*)&gDraft_70ad60__DAT_008a1dc8;
}

// 0x70c8b0
void __fastcall DraftFunc_70ad60_70c8b0(int param_1, int /*edx*/, int a, float b) { // ret 8: the draft below never reads a, b
    float* pfVar1;
    int iVar2;
    float fVar3;
    float fVar4;
    float* pfVar5;
    double fVar6;
    float local_2c;
    float local_28;
    float local_24;
    float local_20;
    float local_1c;
    float local_18;
    float local_14;
    float local_10;
    float local_c;
    float local_8;

    pfVar1 = (float*)(param_1 + 0x44);
    local_8 = gDraft_70ad60__DAT_00c0fd50 * (float)gDraft_70ad60__DAT_008a1dd0;
    fVar6 = (double)DraftCall_70ad60_854b20();
    local_14 = (float)fVar6;
    fVar6 = (double)DraftCall_70ad60_854b20();
    local_10 = (float)fVar6;
    fVar6 = (double)DraftCall_70ad60_854b20();
    local_c = (float)fVar6;
    pfVar5 = (float*)Multiply3x3_VM((CVector*)(&local_2c), (CVector*)(pfVar1), (CMatrix*)(*(unsigned int*)(param_1 + 0x14)));
    *pfVar1 = *pfVar5;
    *(float*)(param_1 + 0x48) = pfVar5[1];
    *(float*)(param_1 + 0x4c) = pfVar5[2];
    *pfVar1 = local_14 * *pfVar1;
    fVar3 = local_10 * *(float*)(param_1 + 0x48);
    *(float*)(param_1 + 0x48) = fVar3;
    *(float*)(param_1 + 0x4c) = *(float*)(param_1 + 0x4c) * local_c;
    fVar4 = local_10 - (float)gDraft_70ad60__DAT_008a1dc0;
    pfVar5 = (float*)Multiply3x3_MV((CVector*)(&local_2c), (CMatrix*)(*(unsigned int*)(param_1 + 0x14)), (CVector*)(pfVar1));
    *pfVar1 = *pfVar5;
    *(float*)(param_1 + 0x48) = pfVar5[1];
    iVar2 = *(int*)(param_1 + 0x14);
    *(float*)(param_1 + 0x4c) = pfVar5[2];
    local_18 = (float)gDraft_70ad60__DAT_008a1df8;
    local_20 = *(float*)(iVar2 + 0x20) * local_18;
    local_1c = *(float*)(iVar2 + 0x24) * local_18;
    local_18 = local_18 * *(float*)(iVar2 + 0x28);
    local_24 = *(float*)(param_1 + 0x8c) * fVar4 * fVar3;
    local_2c = local_24 * *(float*)(iVar2 + 0x10);
    local_28 = *(float*)(iVar2 + 0x14) * local_24;
    local_24 = local_24 * *(float*)(iVar2 + 0x18);
    ((CPhysical*)((int)param_1))->ApplyTurnForce(DraftVec_70ad60(local_2c, local_28, local_24), DraftVec_70ad60(local_20, local_1c, local_18));
    if (0.0 < *(float*)(param_1 + 0x4c)) {
        *(float*)(param_1 + 0x4c) = *(float*)(param_1 + 0x4c) * local_c;
        return;
    }
    *(float*)(param_1 + 0x4c) =
        ((1.0 - local_c) * (float)gDraft_70ad60__DAT_008a1dd0 + local_c) * *(float*)(param_1 + 0x4c);
    return;
}

// 0x70d3a0
bool CVehicle::Func_70d3a0(unsigned int param_2, int param_3) {
    int* param_1 = (int*)this;

    if (param_3 == 0x10) {
        if (((param_1[0xe3] & 0x20000U) != 0) && (-1 < *(char*)((intptr_t)param_1 + 0x48b))) {
            (&gDraft_70ad60_DAT_00cb92d8)[*(char*)((intptr_t)param_1 + 0x48b)] = 0;
            *(unsigned char*)((intptr_t)param_1 + 0x48b) = 0xff;
            ((CVehicle*)this)->SetupSuspensionLines(); // slot 0xc0
            this->m_restFrames = 0;                    // sic: param_1 is an int*, so this is byte +0xb8
            *(float*)&param_1[0x13] = *(float*)&gDraft_70ad60__DAT_008a5624;
        }
        param_1[0xe3] = param_1[0xe3] & 0xfffdffff;
        return 1;
    }
    if (param_3 == 0x11) {
        if ((*(char*)((intptr_t)param_1 + 0x1d3) == '\0') && ((*(unsigned char*)((intptr_t)param_1 + 0x42e) & 0x10) != 0)) {
            if (*(char*)((intptr_t)param_1 + 0x1be) == '\0') {
                *(unsigned char*)((intptr_t)param_1 + 0x1be) = 2;
            } else if (*(char*)((intptr_t)param_1 + 0x1be) == '\x01') {
                *(unsigned char*)((intptr_t)param_1 + 0x1be) = 0;
            }
            gVehicleUpgradeAudio_70d.SetRadioBassSetting(*(unsigned char*)((intptr_t)param_1 + 0x1be), *(float*)((char*)param_1 + 0x1c0));
            *(unsigned char*)((intptr_t)param_1 + 0x42e) = *(unsigned char*)((intptr_t)param_1 + 0x42e) & 0xef;
        }
        return 1;
    }
    if ((param_3 == 0xf) && (param_1[0x164] == 0)) {
        ((CAutomobile*)this)->Func_6d1c20(0xffffffff); // ecx is still this on this path
        if (*(int*)(*(int*)((&gDraft_70ad60_DAT_00b12818)[*(short*)((intptr_t)param_1 + 0x22)] + 0x5c) + 0x2b0) < 0)
            return 1;
    }
    return 0;
}

// 0x70dbf0
void CVehicle::Func_70dbf0(unsigned int param_2) {
    unsigned int uVar1 = (uintptr_t)GetFrameById((void*)((*(unsigned int*)&this->m_rwObject)), param_2);
    unsigned int arg = param_2;
    param_2 = 0;
    DraftCall_70ad60_825a10(uVar1, DraftCall_70ad60_70d560, &param_2);
    DraftCall_70ad60_8255d0(uVar1, DraftCall_70ad60_70d5d0, &param_2);
    unsigned int uVar2 = (uintptr_t)GetFrameById((void*)(*(unsigned int*)((&gDraft_70ad60_DAT_00b12818)[this->m_modelIndex] + 0x1c)), arg);
    gDraft_70ad60_DAT_00cb9228 = (*(unsigned int*)&this->m_rwObject);
    DraftCall_70ad60_825a10(uVar2, DraftCall_70ad60_70d600, uVar1);
}

extern double gDraft_70ad60_DAT_008a2a68; // 0x8a2a68
struct Triple_70ddb0 {
    unsigned int v[3];
}; // a 12-byte vector passed by value
typedef char Triple_70ddb0_size_check[sizeof(Triple_70ddb0) == 12 || sizeof(void*) != 4 ? 1 : -1];
extern int __cdecl DraftCall_70ad60_56d120(int, int, Triple_70ddb0, int, int, int, CEntity*, int); // 0x56d120 SetupChain: x, y, z passed as a 12-byte triple (kept for the 0x70ddb0 match)
// 0x70ddb0
void __fastcall DraftFunc_70ad60_70ddb0(int param_1) {
    unsigned char bVar1 = *(unsigned char*)(param_1 + 0x4a8) >> 5 & 3;
    if (bVar1 != 0) {
        int iVar2;
        int key = param_1 + 0x1d;
        unsigned int uVar3 = 0;
        float local_c = bVar1 == 3 ? *(float*)&gDraft_70ad60__DAT_008a2400 : *(float*)&gDraft_70ad60__DAT_008b58b4;
        iVar2 = FindRecord(key);
        if (iVar2 >= 0) {
            int rec = iVar2 * 0x328;
            double t = (double)*(float*)((char*)&gDraft_70ad60_DAT_00c09dfc + rec) * gDraft_70ad60_DAT_008a2a68;
            double ba = (double)*(float*)((char*)&gDraft_70ad60_DAT_00c09de8 + rec) * (double)*(float*)((char*)&gDraft_70ad60_DAT_00c09dfc + rec);
            iVar2 = (int)t;
            local_c = (float)((ba - *(float*)((char*)&gDraft_70ad60_DAT_00c09de8 + rec + 4) * iVar2) + local_c);
            uVar3 = (unsigned int)t;
        }
        float tmp[3] = {0.0f, 0.0f, local_c};
        Triple_70ddb0 out;
        MultiplyMatrixWithVector((CVector*)(&out), (CMatrix*)(*(unsigned int*)(param_1 + 0x14)), (CVector*)(tmp));
        DraftCall_70ad60_56d120(param_1 + 0x1d, *(unsigned char*)(param_1 + 0x4a8) >> 5 & 3, out, 0, uVar3, 1, (CEntity*)param_1, 20000); // matches only as a by-value triple; callee is SetupChain (0x56d120)
    }
    return;
}

struct CChain_70df10 {
    void Func_56cc70(CEntity* entity);
};
extern char gRecords_c09ae0[8][0x328];
struct CDraft_70df10 {
    // the record for key (this)+0x1d, handed to its member; entity is passed through on the stack
    void Func_70df10(CEntity* entity);
};
// 0x70df10 target: ?Func_70df10@CDraft_70df10@@QAEXPAVCEntity@@@Z
void CDraft_70df10::Func_70df10(CEntity* entity) {
    int param_1 = (intptr_t)this;
    int i = FindRecord(param_1 + 0x1d);
    ((CChain_70df10*)gRecords_c09ae0[i])->Func_56cc70(entity);
}

// 0x70e250
void CVehicle::Func_70e250(float param_2) {
    int param_1 = (intptr_t)this;
    unsigned char local_8;

    // 0x8bd804 is loaded as a float (the header's double view of it is wrong); 0x8bd808 is a double
    if (!(param_2 >= 0.0f))
        param_2 = 0.0f;
    else if ((double)param_2 > gDraft_70ad60__DAT_008bd808)
        param_2 = *(float*)&gDraft_70ad60__DAT_008bd804;
    if (this->m_nVehicleSubType == 4) {
        local_8 = (unsigned char)(int)(param_2 * gDraft_70ad60__DAT_008add38);
        *(unsigned char*)&((CPlane*)param_1)->m_nFiringMultiplier = local_8;
        return;
    }
    if (this->m_nVehicleSubType == 3) {
        local_8 = (unsigned char)(int)(param_2 * gDraft_70ad60__DAT_008add38);
        *(unsigned char*)&((CHeli*)param_1)->m_nFiringMultiplier = local_8;
    }
}

// 0x70e360
unsigned int __fastcall DraftFunc_70ad60_70e360(int param_1) {
    float fVar1;
    unsigned int local_10;
    unsigned int uStack_c;
    int local_8;

    if (((CVehicle*)param_1)->m_nVehicleSubType == 4) {
        uStack_c = (unsigned int)*(unsigned char*)&((CPlane*)param_1)->m_nFiringMultiplier;
        fVar1 = (float)(uStack_c * gDraft_70ad60__DAT_008a32d0);
    } else if (((CVehicle*)param_1)->m_nVehicleSubType == 3) {
        uStack_c = (unsigned int)*(unsigned char*)&((CHeli*)param_1)->m_nFiringMultiplier;
        fVar1 = (float)(uStack_c * gDraft_70ad60__DAT_008a32d0);
    } else {
        fVar1 = 1.0;
    }
    switch (*(short*)(param_1 + 0x22)) {
        case 0x1a9:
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
unsigned int CVehicle::Func_70e790(int param_2) {
    int param_1 = (intptr_t)this;
    float fVar1;
    unsigned int local_c;
    unsigned int uStack_8;

    if (this->m_nVehicleSubType == 4) {
        uStack_8 = (unsigned int)*(unsigned char*)&((CPlane*)param_1)->m_nFiringMultiplier;
        fVar1 = (float)(uStack_8 * gDraft_70ad60__DAT_008a32d0);
    } else if (this->m_nVehicleSubType == 3) {
        uStack_8 = (unsigned int)*(unsigned char*)&((CHeli*)param_1)->m_nFiringMultiplier;
        fVar1 = (float)(uStack_8 * gDraft_70ad60__DAT_008a32d0);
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

struct CFxSystem_70e {
    void SetOffsetPos_4b1ca0(void* pos); // 0x4b1ca0
    void Play_4b1910();                  // 0x4b1910
};
struct CWeapon_70e {
    void FireAreaEffect_76e050(void* owner, void* origin, void* dir, float a); // 0x76e050
};
// 0x70ecb0
void CVehicle::Func_70ecb0(void* param_2, void* param_3, unsigned int* param_4, int param_5) {
    int param_1 = (intptr_t)this;
    int iVar1;
    unsigned int uVar2;
    unsigned int uVar3;
    unsigned long long uVar4;
    CVector local_1c;
    unsigned int local_10;
    unsigned int local_c;
    unsigned int local_8;

    local_1c.x = local_1c.y = local_1c.z = 0.0f;
    if (this->m_nVehicleSubType == 4) {
        if (*(int*)&((CPlane*)param_1)->m_pGunParticles == 0) {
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
            *(unsigned int**)&((CPlane*)param_1)->m_pGunParticles = new unsigned int[iVar1];
            iVar1 = 0;
            if (0 < ((CVehicle*)this)->Func_70e170()) {
                do {
                    (*(unsigned int**)&((CPlane*)param_1)->m_pGunParticles)[iVar1] = 0;
                    iVar1++;
                } while (iVar1 < ((CVehicle*)this)->Func_70e170());
            }
        }
        if (*(int*)&((CPlane*)param_1)->m_pGunParticles == 0) goto LAB_0070eea4;
        if (*(int*)(*(int*)&((CPlane*)param_1)->m_pGunParticles + param_5 * 4) == 0) {
            if ((*(int*)&this->m_rwObject) == 0) {
                iVar1 = 0;
            } else {
                iVar1 = *(int*)((*(int*)&this->m_rwObject) + 4) + 0x10;
            }
            uVar2 = (uintptr_t)gFxManager_71c.CreateFxSystemByName("gunflash", &local_1c, (RwMatrix_fx*)iVar1, false);
            *(unsigned int*)(*(int*)&((CPlane*)param_1)->m_pGunParticles + param_5 * 4) = uVar2;
        }
        if (*(int*)(*(int*)&((CPlane*)param_1)->m_pGunParticles + param_5 * 4) == 0) goto LAB_0070eea4;
        ((CFxSystem_70e*)*(int*)(*(int*)&((CPlane*)param_1)->m_pGunParticles + param_5 * 4))->SetOffsetPos_4b1ca0((void*)param_3);
    } else {
        if (this->m_nVehicleSubType != 3) {
            return;
        }
        if (*(int*)&((CHeli*)param_1)->m_ppGunflashFx == 0) {
            *(unsigned int**)&((CHeli*)param_1)->m_ppGunflashFx = new unsigned int[((CVehicle*)this)->Func_70e170()];
            iVar1 = 0;
            if (0 < ((CVehicle*)this)->Func_70e170()) {
                do {
                    (*(unsigned int**)&((CHeli*)param_1)->m_ppGunflashFx)[iVar1] = 0;
                    iVar1++;
                } while (iVar1 < ((CVehicle*)this)->Func_70e170());
            }
        }
        if (*(int*)&((CHeli*)param_1)->m_ppGunflashFx == 0) goto LAB_0070eea4;
        if (*(int*)(*(int*)&((CHeli*)param_1)->m_ppGunflashFx + param_5 * 4) == 0) {
            if ((*(int*)&this->m_rwObject) == 0) {
                iVar1 = 0;
            } else {
                iVar1 = *(int*)((*(int*)&this->m_rwObject) + 4) + 0x10;
            }
            uVar2 = ((CDraftObj_70ad60*)((intptr_t)&gFxManager_71c))->DraftCall_70ad60_4b1200("gunflash", &local_1c, (void*)(iVar1), 0);
            *(unsigned int*)(*(int*)&((CHeli*)param_1)->m_ppGunflashFx + param_5 * 4) = uVar2;
        }
        if (*(int*)(*(int*)&((CHeli*)param_1)->m_ppGunflashFx + param_5 * 4) == 0) goto LAB_0070eea4;
        ((CFxSystem_70e*)*(int*)(*(int*)&((CHeli*)param_1)->m_ppGunflashFx + param_5 * 4))->SetOffsetPos_4b1ca0((void*)(param_3));
    }
    ((CFxSystem_70e*)*(int*)(*(int*)&((CHeli*)param_1)->m_ppGunflashFx + param_5 * 4))->Play_4b1910();
LAB_0070eea4:
    if (gDraft_70ad60_DAT_00cb92e9 != '\0') {
        local_c = 0;
        local_8 = gDraft_70ad60__DAT_008a2564;
        ((CWeapon_70e*)param_2)->FireAreaEffect_76e050((void*)param_1, param_4, &local_c, gDraft_70ad60__DAT_008a1e20);
    }
    local_10 = 0;
    local_c = 0;
    local_8 = 0;
    AddLight(0, ((float*)param_4)[0], ((float*)param_4)[1], ((float*)param_4)[2], 0, 0, 0, gDraft_70ad60__DAT_008a1d44, gDraft_70ad60__DAT_008a1e20, gDraft_70ad60__DAT_008a2290, 0, 0, 0, (void*)0);
    return;
}

// 0x70eff0
void __fastcall DraftFunc_70ad60_70eff0(int param_1) {
    short sVar1;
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
    unsigned char local_6c[28];
    unsigned char local_50[12];
    float local_44;
    float local_40;
    float local_3c;
    float local_38;
    float local_34;
    float local_30;
    float local_2c;
    float local_28;
    float local_24;
    float local_20;
    float local_1c;
    float local_18;
    float local_14;
    float local_10;
    unsigned int local_c;
    unsigned int local_8;

    sVar1 = *(short*)(param_1 + 0x22);
    switch ((int)sVar1) {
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
            if (gDraft_70ad60_DAT_00c0fd74 <= (unsigned int)(iVar6 + *(int*)(param_1 + 0x4d4))) {
                return;
            }
            break;
        default:
            goto switchD_0070f017_caseD_1aa;
    }
    /* WARNING (jumptable): Sanity check requires truncation of jumptable */
    /* WARNING: Could not find normalized switch variable to match jumptable */
    switch (*(unsigned char*)(sVar1 + 0x70f1eb)) {
        case 0:
            bVar3 = false;
            local_8 = 0xa0;
            goto LAB_0070f09f;
        case 1:
            iVar6 = 0x1f;
            bVar3 = false;
            local_8 = 0x5c;
            break;
        case 2:
            bVar4 = *(unsigned char*)(param_1 + 0x4a9);
            iVar6 = 0x1f;
            bVar3 = true;
            local_8 = 0xe0;
            bVar4 = (bVar4 + 1 ^ bVar4) & 3 ^ bVar4;
            *(unsigned char*)(param_1 + 0x4a9) = bVar4;
            if (2 < (bVar4 & 3)) {
                *(unsigned char*)(param_1 + 0x4a9) = bVar4 & 0xfc;
            }
            break;
        case 3:
            bVar3 = true;
            local_8 = 0x80;
        LAB_0070f09f:
            iVar6 = 0x26;
            break;
        case 4:
            goto switchD_0070f03d_caseD_4;
    }
    local_c = *(unsigned int*)(param_1 + 0x14);
    new (local_6c) CWeapon(iVar6, 5000); // the local CWeapon (ctor 0x76df20), built here only: placement new into its slot
    ((CVehicle*)param_1)->Func_70e4d0(&local_2c, *(unsigned char*)(param_1 + 0x4a9) & 3);
    local_38 = gDraft_70ad60__DAT_00c0fd50 * *(float*)(param_1 + 0x44);
    local_34 = *(float*)(param_1 + 0x48) * gDraft_70ad60__DAT_00c0fd50;
    local_30 = gDraft_70ad60__DAT_00c0fd50 * *(float*)(param_1 + 0x4c);
    pfVar7 = (float*)MultiplyMatrixWithVector((CVector*)(&local_44), (CMatrix*)(local_c), (CVector*)(&local_2c));
    local_1c = pfVar7[1] + local_34;
    local_18 = pfVar7[2] + local_30;
    local_20 = *pfVar7 + local_38;
    local_14 = local_18;
    local_10 = local_1c;
    ((CWeapon*)local_6c)->Func_772e30((CEntity*)param_1, (CVector*)&local_20, (CVector*)&local_20, 0, 0, 0, false, false);
    if (bVar3) {
        ((CVehicle*)param_1)->Func_70ecb0(local_6c, &local_2c, (unsigned int*)&local_20, (*(unsigned char*)(param_1 + 0x4a9) & 3) * '\x02');
        pfVar7 = (float*)((CVehicle*)param_1)->Func_70e4d0(&local_44, *(unsigned char*)(param_1 + 0x4a9) & 3);
        local_28 = pfVar7[1];
        local_2c = -*pfVar7;
        local_24 = pfVar7[2];
        local_38 = gDraft_70ad60__DAT_00c0fd50 * *(float*)(param_1 + 0x44);
        local_34 = *(float*)(param_1 + 0x48) * gDraft_70ad60__DAT_00c0fd50;
        local_30 = gDraft_70ad60__DAT_00c0fd50 * *(float*)(param_1 + 0x4c);
        pfVar7 = (float*)MultiplyMatrixWithVector((CVector*)(local_50), (CMatrix*)(local_c), (CVector*)(&local_2c));
        local_44 = local_38 + *pfVar7;
        local_40 = pfVar7[1] + local_34;
        local_3c = pfVar7[2] + local_30;
        local_20 = local_44;
        local_1c = local_40;
        local_18 = local_3c;
        ((CWeapon*)local_6c)->Func_772e30((CEntity*)param_1, (CVector*)&local_20, (CVector*)&local_20, 0, 0, 0, false, false);
        bVar4 = (*(unsigned char*)(param_1 + 0x4a9) & 3) * '\x02' + 1;
    } else {
        bVar4 = *(unsigned char*)(param_1 + 0x4a9) & 3;
    }
    ((CVehicle*)param_1)->Func_70ecb0(local_6c, &local_2c, (unsigned int*)&local_20, bVar4);
    if ((*(unsigned char*)(param_1 + 0x36) & 0xf8) == 0x40) {
        uVar8 = 0;
    LAB_0070f2a2:
        uVar11 = 0;
        uVar9 = 0xf0;
        uVar10 = local_8;
        ((CNextBulkCall_550480*)GetPad(uVar8))->Call(uVar9, uVar10, uVar11);
    } else if ((*(int*)(param_1 + 0x460) != 0) && (cVar5 = ((CPed*)*(int*)(param_1 + 0x460))->IsPlayer(), cVar5 != '\0')) {
        iVar2 = *(int*)(*(int*)(param_1 + 0x460) + 0x598);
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
    AudioEngine.ReportWeaponEvent(0x95, iVar6, param_1); // 0x5130c0
    *(unsigned int*)(param_1 + 0x4d4) = gDraft_70ad60_DAT_00c0fd74;
switchD_0070f03d_caseD_4:
switchD_0070f017_caseD_1aa:
    return;
}

class CNextBulkCall_76df20 {
public:
    void Call(int, int); // 0x76df20
};
CPad* GetPad(int i); // 0x550530
class CNextBulkCall_774610 {
public:
    unsigned char Call(int, CVector*, int, int, float); // 0x774610
};
// 0x70f430
void CVehicle::Func_70f430(int param_2, char param_3) {
    char* self = (char*)this;
    unsigned char tmp[0x1c];
    CVector o;
    float V[3];
    float A[3];
    CVector v;
    int iVar5 = param_2 == 1 ? (*(int*)&this->pad_4e4[24]) : (*(int*)&this->pad_4e4[28]);
    if (param_3 == 0 || gDraft_70ad60_DAT_00c0fd74 > (unsigned int)(((CNextBulkCall_70e790*)this)->Call(param_2) + iVar5)) {
        short w = this->m_modelIndex;
        if (w == 0x1a9 || w == 0x208 || w == 0x240) {
            ((CNextBulkCall_76df20*)tmp)->Call(0x23, 5000);
            ((CNextBulkCall_70e8c0*)this)->Call((float*)&v, param_2);
            char* m = (*(char**)&this->m_matrix);
            float d = *(float*)(m + 0x14) * this->m_moveSpeed[1] + this->m_moveSpeed[0] * *(float*)(m + 0x10) + *(float*)(m + 0x18) * this->m_moveSpeed[2];
            float s;
            if (gDraft_70ad60__DAT_008a1dd8 <= (double)d) {
                s = *(float*)(m + 0x14) * this->m_moveSpeed[1] + this->m_moveSpeed[0] * *(float*)(m + 0x10) + *(float*)(m + 0x18) * this->m_moveSpeed[2];
            } else {
                s = 0.0f;
            }
            A[0] = s * *(float*)(m + 0x10);
            A[1] = *(float*)(m + 0x14) * s;
            A[2] = s * *(float*)(m + 0x18);
            V[0] = A[0] * gTimeStep;
            V[1] = A[1] * gTimeStep;
            V[2] = A[2] * gTimeStep;
            CVector* p = MultiplyMatrixWithVector(&o, (CMatrix*)m, &v);
            v.x = V[0] + p->x;
            v.y = p->y + V[1];
            v.z = p->z + V[2];
            ((CNextBulkCall_774610*)tmp)->Call((intptr_t)this, &v, 0, 0, 0.0f);
            p = (CVector*)((CNextBulkCall_70e8c0*)this)->Call((float*)&o, param_2);
            v.x = -p->x;
            v.y = p->y;
            v.z = p->z;
            m = (*(char**)&this->m_matrix);
            d = *(float*)(m + 0x14) * this->m_moveSpeed[1] + this->m_moveSpeed[0] * *(float*)(m + 0x10) + *(float*)(m + 0x18) * this->m_moveSpeed[2];
            s = (double)d >= gDraft_70ad60__DAT_008a1dd8 ? d : 0.0f;
            A[0] = s * *(float*)(m + 0x10);
            A[1] = *(float*)(m + 0x14) * s;
            A[2] = s * *(float*)(m + 0x18);
            V[0] = A[0] * gTimeStep;
            V[1] = A[1] * gTimeStep;
            V[2] = A[2] * gTimeStep;
            p = MultiplyMatrixWithVector(&o, (CMatrix*)m, &v);
            v.x = V[0] + p->x;
            v.y = p->y + V[1];
            v.z = p->z + V[2];
            ((CNextBulkCall_774610*)tmp)->Call((intptr_t)this, &v, 0, 0, 0.0f);
            if ((*(char**)&this->m_driver) != 0 && ((CNextBulkCall_5fb9a0*)(*(char**)&this->m_driver))->Call()) {
                int type = *(int*)((*(char**)&this->m_driver) + 0x598);
                if (type == 0 || type == 1) {
                    ((CNextBulkCall_550480*)GetPad(type))->Call(0xf0, 0xa0, 0);
                }
            }
            if (param_2 == 1) {
                (*(unsigned int*)&this->pad_4e4[24]) = gDraft_70ad60_DAT_00c0fd74;
                return;
            }
            (*(unsigned int*)&this->pad_4e4[28]) = gDraft_70ad60_DAT_00c0fd74;
        }
    }
}

extern double gDraft_70ad60__DAT_008a32a8; // 0x8a32a8
// the object at 0xca21e0 (gDraftObj_ca21e0); its Func_636750 is the event-adding call (unit_4b3370.cpp)
struct CDraftObj_ca21e0_70f7 {
    void Func_636750(const char* name, void* ped, int a, int time, int b, void* pos, int c, float r, int d, int e, int f); // 0x636750
};
// 0x70f7b0
void CVehicle::Func_70f7b0(CPed* p) {
    unsigned int param_2 = (unsigned int)p; // the draft treats the ped as an integer
    int* self = (int*)this;
    CDraftObj_ca21e0_70f7* obj = (CDraftObj_ca21e0_70f7*)&gDraftObj_ca21e0;
    float f = (float)((DraftCall_70ad60_853e0c() & 0xffff) * gDraft_70ad60__DAT_008a1cf8);
    int t = 2000 - (int)((double)f * -3000.0);
    if (self[0x460 / 4] != 0) {
        if (self[0x464 / 4] != 0) {
            if (DraftCall_70ad60_853e0c() < 0x3fff)
                obj->Func_636750("ReactToVhclDam", (void*)self[0x460 / 4], self[0x464 / 4], t, 5, 0, 0, 0.25f, 500, 3, 0);
            else
                obj->Func_636750("ReactToVhclDam", (void*)self[0x460 / 4], param_2, t, 5, 0, 0, 0.25f, 500, 3, 0);
        } else
            obj->Func_636750("ReactToVhclDam", (void*)self[0x460 / 4], param_2, t, 5, 0, 0, 0.25f, 500, 3, 0);
    }
    f = (float)((DraftCall_70ad60_853e0c() & 0xffff) * gDraft_70ad60__DAT_008a1cf8);
    t = 2000 - (int)((double)f * -3000.0);
    if (self[0x464 / 4] != 0) {
        if (DraftCall_70ad60_853e0c() < 0x3fff)
            obj->Func_636750("ReactToVhclDam", (void*)self[0x464 / 4], self[0x460 / 4], t, 5, 0, 0, 0.25f, 500, 3, 0);
        else
            obj->Func_636750("ReactToVhclDam", (void*)self[0x464 / 4], param_2, t, 5, 0, 0, 0.25f, 500, 3, 0);
    }
}

// 0x711d10
void CVehicle::Func_711d10(int param_2, int param_3, float param_4, float param_5, float param_6, float param_7) {
    int* param_1 = (int*)this;
    void* ExceptionList = 0;
    float fVar1;
    int iVar2;
    float fVar3;
    char cVar4;
    unsigned short uVar5;
    int iVar6;
    unsigned int uVar7;
    float* pfVar8;
    int* piVar9;
    unsigned int uVar10;
    double fVar11;
    unsigned int uVar12;
    unsigned char** local_80[8];
    unsigned char** local_60[8];
    unsigned char local_40[12];
    float local_34;
    float local_30;
    float local_2c;
    float local_28;
    float local_24;
    float local_20;
    float local_1c;
    float local_18;
    char local_11;
    void* local_10;
    unsigned char* puStack_c;
    unsigned int local_8;

    local_8 = 0xffffffff;
    puStack_c = &gDraft_70ad60_LAB_008989e0;
    local_10 = ExceptionList;
    local_11 = '\0';
    ExceptionList = &local_10;
    cVar4 = ((CDraftObj_70ad60*)this)->DraftCall_70ad60_70b260((void*)(param_2), param_3, &local_11);
    if (cVar4 == '\0') {
        ExceptionList = local_10;
        return;
    }
    if (((*(unsigned char*)((intptr_t)param_1 + 0x36) & 0xf8) == 0) &&
        (fVar11 = (double)Func_56f8c0(), (double)gDraft_70ad60__DAT_008a2228 <= fVar11)) {
        param_4 = param_4 * (float)gDraft_70ad60__DAT_008a1dd0;
    }
    if ((gDraft_70ad60__DAT_008bd798 < param_4) &&
        (((iVar6 = (intptr_t)FindPlayerPed(0xffffffff), param_2 == iVar6 ||
                                                            (iVar6 = (intptr_t)FindPlayerVehicle_560da0(0xffffffff, 0), param_2 == iVar6)) &&
          ((*(unsigned char*)((intptr_t)param_1 + 0x36) & 0xf8) != 0x28)))) {
        iVar6 = (unsigned int)gDraft_70ad60_DAT_00c100bc * 400;
        *(int*)(&gDraft_70ad60_DAT_00c10210 + iVar6) = *(int*)(&gDraft_70ad60_DAT_00c10210 + iVar6) + 2;
        *(float*)(&gDraft_70ad60_DAT_00c10218 + iVar6) = *(float*)(&gDraft_70ad60_DAT_00c10218 + iVar6) + (float)gDraft_70ad60__DAT_008a1dc0;
        iVar6 = DraftCall_70ad60_853e0c();
        IncrementStat_572cd0(0x7d, (float)(iVar6 % 0x14 + 5));
    }
    if (((param_2 != 0) && ((*(unsigned char*)(param_2 + 0x36) & 7) == 3)) &&
        ((param_1[0x164] == 0 || (param_1[0x164] == 9)))) {
        uVar10 = 0;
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
        cVar4 = ((CPed*)param_2)->IsPlayer();
        if (cVar4 != '\0') {
            uVar10 = 0;
        }
        if ((*(int*)(param_2 + 0x58c) == 0) || (*(int*)(*(int*)(param_2 + 0x58c) + 0x594) != 9)) {
            if ((*(short*)((intptr_t)param_1 + 0x22) != 0x20b) ||
                ((param_1[0x118] == 0 || (*(int*)(param_1[0x118] + 0x598) != 6)))) goto LAB_00711e96;
        } else {
            if (uVar10 < 2) {
            LAB_00711e96:
                if (uVar10 == 0) goto LAB_00711f18;
            } else {
                uVar10 = 1;
            }
            if (((*(unsigned char*)((intptr_t)param_1 + 0x42b) & 0x80) == 0) &&
                (uVar7 = DraftCall_70ad60_853e0c(), (uVar7 & 0x7f) < uVar10)) {
                if (param_1[0x164] == 9) {
                    iVar6 = *param_1;
                    uVar12 = 0;
                    cVar4 = ((CDraftObj_70ad60*)((intptr_t)this))->DraftCall_70ad60_711c40(param_5, param_6);
                    ((DraftVfn1_70ad60) * (int*)(iVar6 + 0xb0))((void*)param_1, (unsigned char)(cVar4 + '\r'));
                } else {
                    iVar6 = ((CVehicle*)((intptr_t)this))->Func_70b040();
                    if (iVar6 == 1) {
                        iVar2 = *param_1;
                        cVar4 = ((CDraftObj_70ad60*)this)->DraftCall_70ad60_711c40(param_5, param_6);
                        ((DraftVfn1_70ad60) * (int*)(iVar2 + 0xb0))((void*)param_1, (unsigned char)(cVar4 + '\r'));
                    }
                }
            }
        }
    }
LAB_00711f18:
    if (((((*(unsigned char*)((intptr_t)param_1 + 0x42e) & 0x40) != 0) && (local_11 != '\0')) && (param_2 != 0)) &&
        (((*(unsigned char*)(param_2 + 0x36) & 7) == 3 && (cVar4 = ((CPed*)param_2)->IsPlayer(), cVar4 != '\0')))) {
        local_28 = 0.0;
        iVar6 = *(int*)((&gDraft_70ad60_DAT_00b12818)[*(short*)((intptr_t)param_1 + 0x22)] + 0x5c);
        local_24 = 0.0;
        local_34 = *(float*)(iVar6 + 0x60);
        local_20 = 0.0;
        local_30 = *(float*)(iVar6 + 100);
        local_2c = *(float*)(iVar6 + 0x68);
        cVar4 = VectorsDiffer((CVector*)(&local_34), (CVector*)(&local_28));
        if (cVar4 != '\0') {
            pfVar8 = (float*)MultiplyMatrixWithVector((CVector*)(local_40), (CMatrix*)(param_1[5]), (CVector*)(&local_34));
            local_34 = param_5 - *pfVar8;
            local_30 = param_6 - pfVar8[1];
            local_2c = param_7 - pfVar8[2];
            local_28 = local_34;
            local_24 = local_30;
            local_20 = local_2c;
            local_1c = local_2c;
            local_18 = local_30;
            fVar11 = (double)((CVector*)&local_34)->Magnitude();
            if ((fVar11 < (double)gDraft_70ad60__DAT_008a1f3c) &&
                (param_4 = gDraft_70ad60__DAT_008aff1c, (float)param_1[0x130] < gDraft_70ad60__DAT_008aff1c)) {
                param_4 = (float)param_1[0x130];
            }
        }
    }
    if ((((param_1[0x165] == 3) || (param_1[0x165] == 4)) &&
         (((*(unsigned char*)&this->m_nVehicleLowerFlags) & 0x80) == 0)) &&
        (((param_3 != 0x33 && (param_3 != 0x10)) && ((param_3 != 0x13 && (param_3 != 0x14)))))) {
        param_4 = param_4 * (float)gDraft_70ad60__DAT_008a2238;
    }
    if (0.0 < (float)param_1[0x130]) {
        this->pad_138[10] = (char)param_3;
        if (param_2 != 0) {
            param_1[0x143] = param_2;
            ((CEntity*)param_2)->RegisterReference((void**)(param_1 + 0x143));
        }
        if ((float)param_1[0x130] <= param_4) {
            param_1[0x130] = 0;
            iVar6 = (intptr_t)FindPlayerPed(0xffffffff);
            if (param_2 == iVar6) {
                if ((param_1[0x165] == 3) && (((*(unsigned char*)&this->m_nVehicleLowerFlags) & 0x80) == 0)) {
                    uVar12 = 0xc;
                } else if ((param_1[0x165] == 4) && (((*(unsigned char*)&this->m_nVehicleLowerFlags) & 0x80) == 0)) {
                    uVar12 = 0x10;
                } else {
                    uVar12 = 0x14;
                }
                ReportCrime(uVar12, (CEntity*)(param_1), (CPed*)(param_2));
            }
            if (param_3 != 0x33) {
                DRAFT_VCALL(DraftVfn2_70ad60, param_1, 0xa4)((void*)param_1, param_2, 0);
                goto LAB_007122a8;
            }
            uVar5 = DraftCall_70ad60_853e0c();
            *(unsigned short*)((intptr_t)param_1 + 0x4de) = (uVar5 & 0x7ff) + 1000;
            piVar9 = param_1 + 0x138;
        } else {
            fVar1 = (float)param_1[0x130];
            uVar10 = (unsigned int)(*(unsigned char*)((intptr_t)param_1 + 0x36) >> 3);
            param_1[0x130] = (int)((float)param_1[0x130] - param_4);
            if ((((uVar10 == 0) || (uVar10 - 2 < 2)) && (param_2 != 0)) &&
                ((*(unsigned char*)(param_2 + 0x36) & 7) == 3)) {
                if (param_1[0x118] != 0) {
                    {
                        CEventVehicleDamageWeapon ev((CReferenced*)(intptr_t)param_1, (CReferenced*)(intptr_t)param_2, param_3); // 0x4b91f0 + the derived vtable 0x8b8444
                        ((CEventGroup*)(*(int*)(param_1[0x118] + 0x47c) + 0x68))->Add(&ev, false);
                    }
                }
                param_4 = 0.0;
                if ((char)param_1[0x122] != '\0') {
                    piVar9 = param_1 + 0x119;
                    do {
                        if (*piVar9 != 0) {
                            {
                                CEventVehicleDamageWeapon ev((CReferenced*)(intptr_t)param_1, (CReferenced*)(intptr_t)param_2, param_3);
                                ((CEventGroup*)(*(int*)(*piVar9 + 0x47c) + 0x68))->Add(&ev, false);
                            }
                        }
                        param_4 = (float)((int)param_4 + 1);
                        piVar9 = piVar9 + 1;
                    } while ((int)param_4 < (int)(unsigned int)this->m_nMaxPassengers);
                }
            }
            fVar3 = (float)gDraft_70ad60__DAT_008a3940;
            if (((fVar3 < fVar1 == (fVar3 == fVar1)) || (fVar3 <= (float)param_1[0x130])) ||
                (param_1[0x164] != 0)) goto LAB_007122a8;
            ((CUnk_6f53d0_70d*)((intptr_t)this + 0x5a0))->Func_6f55a0(0xe1);
            piVar9 = param_1 + 0x24a;
        }
        *piVar9 = param_2;
        if (param_2 != 0) {
            ((CEntity*)param_2)->RegisterReference((void**)piVar9);
        }
    }
LAB_007122a8:
    if ((((*(unsigned char*)&this->m_nVehicleUpperFlags) & 1) != 0) &&
        (iVar6 = (intptr_t)FindPlayerPed(0xffffffff), param_2 == iVar6)) {
        uVar12 = 1;
        ((CLayoutBulkView_625f30*)FindPlayerPed(-1))->Func_626b60(1);
    }
    ExceptionList = local_10;
    return;
}

// 0x712320
void __fastcall DraftFunc_70ad60_712320(int param_1) {
    void* ExceptionList = 0;
    char cVar1;
    int iVar2;
    int* piVar3;
    int iVar4;
    int iVar5;
    int iVar6;
    unsigned char local_74[56];
    unsigned char local_3c[10];
    unsigned char local_32;
    int local_1c;
    int* local_18;
    int local_14;
    void* local_10;
    unsigned char* puStack_c;
    unsigned int local_8;

    local_8 = 0xffffffff;
    puStack_c = &gDraft_70ad60_LAB_00898a00;
    local_10 = ExceptionList;
    iVar4 = gDraft_70ad60_DAT_00c018a8[2];
    local_18 = gDraft_70ad60_DAT_00c018a8;
    if (iVar4 != 0) {
        local_14 = iVar4 * 0x7c4;
        piVar3 = gDraft_70ad60_DAT_00c018a8;
        ExceptionList = &local_10;
        local_1c = param_1;
        do {
            iVar4 = iVar4 + -1;
            local_14 = local_14 + -0x7c4;
            if (((((*(unsigned char*)(iVar4 + piVar3[1]) & 0x80) == 0) && (iVar5 = *piVar3 + local_14, iVar5 != 0)) && ((*(unsigned int*)(iVar5 + 0x46c) & 0x100) == 0)) && ((*(unsigned char*)(iVar5 + 0x1c) & 1) == 0)) {
                iVar6 = 0;
                iVar2 = (intptr_t)((CTaskManager*)(*(int*)(iVar5 + 0x47c) + 4))->FindActiveTaskByType(0x2bd);
                if ((iVar2 != 0) || (iVar2 = (intptr_t)((CTaskManager*)(*(int*)(iVar5 + 0x47c) + 4))->FindActiveTaskByType(700), iVar2 != 0)) {
                    iVar6 = *(int*)(iVar2 + 0xc);
                }
                piVar3 = local_18;
                if (iVar6 == local_1c) {
                    CDamageCalc calc((CEntity*)(intptr_t)iVar5, gDraft_70ad60__DAT_008a2444, 0x33, 3, false);                                                                                // 0x4b4bf0 (dtor 0x4b4c20 at the end)
                    CEventDamage evd((CReferenced*)(intptr_t)iVar5, gDraft_70ad60_DAT_00c0fd74, 0x33, 3, 0, false, (unsigned char)((unsigned int)*(unsigned int*)(iVar5 + 0x46c) >> 8) & 1); // 0x4b5070
                    if (!evd.AffectsPed((void*)(intptr_t)iVar5)) {
                        ((CDamageResponse*)evd.response)->field_a = 1;
                    } else {
                        calc.Func_4bdb30((CEntity*)(intptr_t)iVar5, evd.response, true);
                    }
                    ((CEventGroup*)(*(int*)(iVar5 + 0x47c) + 0x68))->Add(&evd, false);
                    piVar3 = local_18;
                }
            }
        } while (iVar4 != 0);
    }
    ExceptionList = local_10;
    return;
}

// 0x712740
void CVehicle::Func_712740(int param_2, float param_3, float param_4, float param_5, float param_6) {
    CVehicle* param_1 = (CVehicle*)(intptr_t)((intptr_t)this);
    float fVar1;
    float fVar2;
    float fVar3;
    double dVar4;
    float fVar5;
    char cVar6;
    unsigned char bVar7;
    short sVar8;
    short sVar9;
    unsigned int uVar10;
    float* pfVar11;
    int iVar12;
    int iVar13;
    float* pfVar14;
    unsigned int extraout_EDX;
    unsigned int extraout_EDX_00;
    int extraout_EDX_01;
    int iVar15;
    float fVar16;
    double fVar17;
    double fVar18;
    double fVar19;
    unsigned char local_b0[12];
    unsigned char local_a4[12];
    unsigned char local_98[12];
    float local_8c;
    float local_88;
    float local_84;
    float local_80;
    float local_7c;
    float local_78;
    float* local_74;
    float local_70;
    float local_6c;
    float local_68;
    float local_64;
    float local_60;
    float local_5c;
    float local_58;
    float local_54;
    float local_50;
    float local_4c;
    float local_48;
    unsigned long long local_44;
    float local_3c;
    float local_38;
    float local_34;
    float local_30;
    float local_2c;
    float local_28;
    float local_24;
    float local_20;
    float local_1c;
    float local_18;
    float local_14;
    float local_10;
    float local_c;
    float local_8;

    if (*(int*)(((int)(intptr_t)param_1) + 0x388) == 0) {
        return;
    }
    if (gDraft_70ad60__DAT_00c0fd50 <= 0.0) {
        return;
    }
    CPad* pad = 0; // the driver's pad when the driver is the player (the draft kept it in local_2c as a float)
    local_2c = 0.0;
    if ((((*(unsigned char*)(((int)(intptr_t)param_1) + 0x36) & 0xf8) == 0) && (*(int*)(((int)(intptr_t)param_1) + 0x460) != 0)) &&
        (cVar6 = ((CPed*)*(int*)(((int)(intptr_t)param_1) + 0x460))->IsPlayer(), cVar6 != '\0')) {
        pad = ((CPed*)*(int*)(((int)(intptr_t)param_1) + 0x460))->GetPad();
        *(int*)&local_2c = (intptr_t)pad;
    }
    local_3c = 0.0;
    local_38 = 0.0;
    local_34 = 0.0;
    if (*(char*)(((int)(intptr_t)param_1) + 0x4a4) != '\x02') {
        local_5c = *(float*)(*(int*)(((int)(intptr_t)param_1) + 0x388) + 0x38);
        local_64 = local_5c * gDraft_70ad60_DAT_00d0d098;
        local_60 = local_5c * gDraft_70ad60_DAT_00d0d09c;
        local_5c = local_5c * gDraft_70ad60_DAT_00d0d0a0;
        local_3c = 0.0 - local_64;
        local_38 = 0.0 - local_60;
        local_34 = 0.0 - local_5c;
    }
    local_3c = local_3c + *(float*)(((int)(intptr_t)param_1) + 0x44);
    local_74 = (float*)(((int)(intptr_t)param_1) + 0x44);
    local_38 = local_38 + *(float*)(((int)(intptr_t)param_1) + 0x48);
    local_34 = local_34 + *(float*)(((int)(intptr_t)param_1) + 0x4c);
    Multiply3x3_MV((CVector*)(&local_70), (CMatrix*)(*(unsigned int*)(((int)(intptr_t)param_1) + 0x14)), (CVector*)(((int)(intptr_t)param_1) + 0xa4));
    fVar16 = local_2c;
    switch (param_2) {
        case 0:
            pfVar11 = *(float**)(((int)(intptr_t)param_1) + 0x14);
            fVar19 = (double)((CVector*)&local_3c)->Magnitude();
            fVar18 = (double)DotProduct(*(CVector*)(&local_3c), *(CVector*)(pfVar11));
            (*(unsigned int*)((char*)&(local_44) + 0)) = pfVar11[5];
            local_48 = pfVar11[4];
            (*(unsigned int*)((char*)&(local_44) + 4)) = pfVar11[6];
            fVar16 = (float)((fVar18 * (double)gDraft_70ad60__DAT_008a1df8) / (double)(float)fVar19);
            fVar1 = (float)local_44 * local_38;
            fVar3 = local_48 * local_3c;
            fVar2 = (*(unsigned int*)((char*)&(local_44) + 4)) * local_34;
            fVar18 = (double)((CVector*)&local_3c)->MagnitudeSqr();
            fVar17 = (double)(fVar2 + fVar3 + fVar1);
            fVar1 = (float)(fVar17 * fVar17 * fVar18);
            local_20 = (fVar16 * (float)gDraft_70ad60__DAT_008bd948 + *(float*)(((int)(intptr_t)param_1) + 0x494) * (float)gDraft_70ad60__DAT_008bd950) * fVar1 * *(float*)(((int)(intptr_t)param_1) + 0x90) * gDraft_70ad60__DAT_00c0fd50;
            local_28 = local_20 * *pfVar11;
            local_24 = local_20 * pfVar11[1];
            local_20 = local_20 * pfVar11[2];
            fVar2 = (float)gDraft_70ad60__DAT_008a3520;
            local_48 = local_48 * fVar2;
            (*(unsigned int*)((char*)&(local_44) + 0)) = (float)local_44 * fVar2;
            fVar2 = fVar2 * (*(unsigned int*)((char*)&(local_44) + 4));
            local_44 = (double)CONCAT44(fVar2, (float)local_44);
            ((CPhysical*)((intptr_t)this))->ApplyTurnForce(DraftVec_70ad60(local_28, local_24, local_20), DraftVec_70ad60(local_48, (float)local_44, fVar2));
            pfVar11 = *(float**)(((int)(intptr_t)param_1) + 0x14);
            local_20 = fVar16 * (float)gDraft_70ad60__DAT_008a1fc0 * fVar1 * *(float*)(((int)(intptr_t)param_1) + 0x8c) * gDraft_70ad60__DAT_00c0fd50;
            fVar2 = local_20 * *pfVar11;
            fVar16 = local_20 * pfVar11[1];
            local_20 = local_20 * pfVar11[2];
            local_28 = fVar2;
            local_24 = fVar16;
            ((CPhysical*)((intptr_t)this))->ApplyMoveForce(DraftVec_70ad60(fVar2, fVar16, local_20));
            iVar15 = *(int*)(((int)(intptr_t)param_1) + 0x14);
            local_5c = (float)gDraft_70ad60__DAT_008a1f70;
            local_64 = *(float*)(iVar15 + 0x20) * local_5c;
            local_60 = *(float*)(iVar15 + 0x24) * local_5c;
            local_5c = local_5c * *(float*)(iVar15 + 0x28);
            ((CPhysical*)((intptr_t)this))->ApplyTurnForce(DraftVec_70ad60(fVar2, fVar16, local_20), DraftVec_70ad60(local_64, local_60, local_5c));
            fVar18 = (double)DotProduct(*(CVector*)(&local_3c), *(CVector*)(*(int*)(((int)(intptr_t)param_1) + 0x14) + 0x20));
            fVar16 = (float)((fVar18 * (double)gDraft_70ad60__DAT_008a1df8) / (double)(float)fVar19);
            param_4 = 0.0;
            if (local_2c != 0.0) {
                sVar8 = pad->Func_550590();
                param_4 = (float)(int)sVar8 * (float)gDraft_70ad60__DAT_008a1df8 * (float)gDraft_70ad60__DAT_008a1db0;
            }
            iVar15 = *(int*)(((int)(intptr_t)param_1) + 0x14);
            local_20 = (fVar16 * (float)gDraft_70ad60__DAT_008a2300 + param_4 * (float)gDraft_70ad60__DAT_008a1fe8) * fVar1 *
                       *(float*)(((int)(intptr_t)param_1) + 0x90) * gDraft_70ad60__DAT_00c0fd50;
            local_28 = local_20 * *(float*)(iVar15 + 0x20);
            local_24 = local_20 * *(float*)(iVar15 + 0x24);
            local_20 = local_20 * *(float*)(iVar15 + 0x28);
            ((CPhysical*)((intptr_t)this))->ApplyTurnForce(DraftVec_70ad60(local_28, local_24, local_20), DraftVec_70ad60(local_48, (float)local_44, *(float*)((char*)&(local_44) + 4)));
            param_6 = gDraft_70ad60__DAT_00c0fd50 *
                      (fVar16 * (float)gDraft_70ad60__DAT_008a2570 + (float)gDraft_70ad60__DAT_008a1dd0) * (float)gDraft_70ad60__DAT_008a25a8 * fVar1 * *(float*)(((int)(intptr_t)param_1) + 0x8c);
            if (((*(unsigned char*)(((int)(intptr_t)param_1) + 0x36) >> 3 == 0) || (*(unsigned char*)(((int)(intptr_t)param_1) + 0x36) >> 3 == 8)) &&
                (gDraft_70ad60__DAT_00c0fd50 * (float)gDraft_70ad60__DAT_008ae520 * *(float*)(((int)(intptr_t)param_1) + 0x8c) < param_6)) {
                if (*(int*)(((int)(intptr_t)param_1) + 0x14) == 0) {
                    iVar15 = ((int)(intptr_t)param_1) + 4;
                } else {
                    iVar15 = *(int*)(((int)(intptr_t)param_1) + 0x14) + 0x30;
                }
                fVar19 = (double)DraftFunc_70ad60_70c760(*(float*)(iVar15 + 8), 0);
                if ((double)gDraft_70ad60_DAT_008a1d68 < fVar19) {
                    param_6 = gDraft_70ad60__DAT_00c0fd50 * (float)gDraft_70ad60__DAT_008bd940 * *(float*)(((int)(intptr_t)param_1) + 0x8c);
                }
            }
            iVar15 = *(int*)(((int)(intptr_t)param_1) + 0x14);
            fVar16 = param_6 * *(float*)(iVar15 + 0x20);
            fVar1 = *(float*)(iVar15 + 0x24) * param_6;
            local_5c = param_6 * *(float*)(iVar15 + 0x28);
            local_34 = (float)gDraft_70ad60__DAT_008a1f70;
            local_3c = *(float*)(iVar15 + 0x20) * local_34;
            local_38 = *(float*)(iVar15 + 0x24) * local_34;
            local_34 = local_34 * *(float*)(iVar15 + 0x28);
            local_28 = local_70 + local_3c;
            local_24 = local_6c + local_38;
            local_20 = local_68 + local_34;
            local_64 = fVar16;
            local_60 = fVar1;
            ((CPhysical*)((intptr_t)this))->ApplyMoveForce(DraftVec_70ad60(fVar16, fVar1, local_5c));
            ((CPhysical*)((intptr_t)this))->ApplyTurnForce(DraftVec_70ad60(fVar16, fVar1, local_5c), DraftVec_70ad60(local_28, local_24, local_20));
            fVar19 = (double)DraftCall_70ad60_854b20();
            *(float*)(((int)(intptr_t)param_1) + 0x54) = (float)fVar19 * *(float*)(((int)(intptr_t)param_1) + 0x54);
            break;
        case 1:
        case 3:
        case 4:
        case 5:
            if ((gDraft_70ad60__DAT_008bc5bc == param_3) && (param_3 = 0.0, local_2c != 0.0)) {
                sVar8 = pad->Func_550550();
                param_3 = (float)(int)sVar8 * (float)gDraft_70ad60__DAT_008a1db0;
            }
            if ((gDraft_70ad60__DAT_008bc5bc == param_4) && (param_4 = 0.0, fVar16 != 0.0)) {
                sVar8 = pad->Func_550590();
                param_4 = (float)(int)sVar8 * (float)gDraft_70ad60__DAT_008a1db0;
                sVar8 = pad->Func_5505d0();
                local_2c = ABS((float)(int)sVar8);
                if (gDraft_70ad60__DAT_008a1dcc < local_2c) {
                    sVar8 = pad->Func_5505d0();
                    param_4 = (float)-(int)sVar8 * (float)gDraft_70ad60__DAT_008a1db0;
                }
            }
            fVar19 = (double)DraftCall_70ad60_8547ea();
            local_30 = (float)fVar19;
            local_2c = 1.0;
            if ((local_30 <= (float)gDraft_70ad60__DAT_008b7578) || ((float)gDraft_70ad60__DAT_008a32e8 < local_30)) {
                if ((local_30 <= (float)gDraft_70ad60__DAT_008a32e8) || (gDraft_70ad60__DAT_008b8974 < local_30)) {
                    if (local_30 <= gDraft_70ad60__DAT_008b8974) {
                        if (gDraft_70ad60__DAT_008b8970 < local_30) {
                            if ((gDraft_70ad60__DAT_008b8970 < local_30) && (local_30 < (float)gDraft_70ad60__DAT_008b7578)) {
                                local_2c = (float)gDraft_70ad60__DAT_008a2448 + local_30;
                                fVar19 = (double)DraftCall_70ad60_854350();
                                local_2c = 1.0 / (float)fVar19;
                            }
                        } else {
                            local_2c = local_30 + (float)gDraft_70ad60__DAT_008a1fa8;
                            fVar19 = (double)DraftCall_70ad60_854350();
                            local_2c = 1.0 / (float)fVar19;
                        }
                    } else {
                        local_2c = local_30 - (float)gDraft_70ad60__DAT_008a1fa8;
                        fVar19 = (double)DraftCall_70ad60_854350();
                        local_2c = 1.0 / (float)fVar19;
                    }
                } else {
                    local_2c = local_30 - (float)gDraft_70ad60__DAT_008a2448;
                    fVar19 = (double)DraftCall_70ad60_854350();
                    local_2c = 1.0 / (float)fVar19;
                }
            } else {
                fVar19 = (double)DraftCall_70ad60_854350();
                local_2c = 1.0 / (float)fVar19;
            }
            iVar15 = *(int*)(((int)(intptr_t)param_1) + 0x14);
            local_28 = *(float*)(iVar15 + 0x10);
            param_3 = local_2c * param_3;
            local_24 = *(float*)(iVar15 + 0x14);
            local_20 = *(float*)(iVar15 + 0x18);
            fVar1 = -local_2c;
            iVar15 = (intptr_t)((CEntity*)((intptr_t)this))->GetColModel();
            local_5c = *(float*)(iVar15 + 4);
            local_64 = local_5c * local_28;
            local_60 = local_24 * local_5c;
            local_5c = local_20 * local_5c;
            local_2c = local_20 * local_34 + local_24 * local_38 + local_3c * local_28;
            local_44 = (double)CONCAT44(local_2c * local_2c, (float)local_44);
            if (param_2 == 1) {
                local_10 = (float)gDraft_70ad60__DAT_008a1dd0 * 0.0;
                local_1c = local_10 * (float)gDraft_70ad60__DAT_008ae520;
                local_18 = (float)gDraft_70ad60__DAT_008ae520 * local_10;
                local_30 = *(float*)(((int)(intptr_t)param_1) + 0x8c);
                local_28 = local_30 * local_1c;
                local_24 = local_18 * local_30;
                local_20 = local_30 * (float)gDraft_70ad60__DAT_008a3618;
                local_58 = gDraft_70ad60__DAT_00c0fd50 * local_28;
                local_54 = local_24 * gDraft_70ad60__DAT_00c0fd50;
                local_50 = gDraft_70ad60__DAT_00c0fd50 * local_20;
                local_c = local_10;
                ((CPhysical*)((intptr_t)this))->ApplyMoveForce(DraftVec_70ad60(local_58, local_54, local_50));
            }
            if ((gDraft_70ad60__DAT_008bc5bc == param_6) && (param_6 = 0.0, fVar16 != 0.0)) {
                sVar8 = pad->GetAccelerate();
                sVar9 = pad->GetBrake();
                param_6 = (float)((int)sVar8 - (int)sVar9) / (float)gDraft_70ad60__DAT_008a3248;
            }
            if ((*(int*)(((int)(intptr_t)param_1) + 0x590) != 0) ||
                ((((((sVar8 = *(short*)(((int)(intptr_t)param_1) + 0x22), sVar8 != 0x21b &&
                                                                              (*(float*)&((CAutomobile*)((int)(intptr_t)param_1))->m_fWheelsSuspensionCompression[0] == 1.0)) &&
                     (*(float*)&((CAutomobile*)((int)(intptr_t)param_1))->m_fWheelsSuspensionCompression[1] == 1.0)) &&
                    ((*(float*)&((CAutomobile*)((int)(intptr_t)param_1))->m_fWheelsSuspensionCompression[2] == 1.0 && (*(float*)&((CAutomobile*)((int)(intptr_t)param_1))->m_fWheelsSuspensionCompression[3] == 1.0)))) &&
                   ((sVar8 != 0x1cc ||
                     (((*(unsigned int*)(((int)(intptr_t)param_1) + 0x40) & 0x100) == 0 || ((float)gDraft_70ad60__DAT_008a1fc0 < local_2c)))))) ||
                  (0.0 < param_6)))) {
                sVar8 = *(short*)(((int)(intptr_t)param_1) + 0x22);
                iVar15 = *(int*)(((int)(intptr_t)param_1) + 0x388);
                if (sVar8 == 0x21b) {
                    param_6 = *(float*)(iVar15 + 4) * param_6;
                } else {
                    param_6 = *(float*)(iVar15 + 4) * (float)gDraft_70ad60__DAT_008a1dd0 * (param_6 + 1.0);
                }
                if ((0.0 < local_2c) && (*(float*)(iVar15 + 8) < 1.0)) {
                    if (0.0 < *(float*)(iVar15 + 8) == (*(float*)(iVar15 + 8) == 0.0)) {
                        fVar16 = local_2c + *(float*)(iVar15 + 8);
                        if (0.0 <= 1.0 - fVar16 * (float)gDraft_70ad60__DAT_008a2220 * fVar16) {
                            fVar16 = *(float*)(iVar15 + 8) + local_2c;
                            param_6 = (1.0 - (float)gDraft_70ad60__DAT_008a2220 * fVar16 * fVar16) * param_6;
                        } else {
                            param_6 = param_6 * 0.0;
                        }
                    } else {
                        fVar16 = local_2c - *(float*)(iVar15 + 8);
                        if (0.0 <= 1.0 - fVar16 * (float)gDraft_70ad60__DAT_008add88 * fVar16) {
                            fVar16 = local_2c - *(float*)(iVar15 + 8);
                            param_6 = (1.0 - (float)gDraft_70ad60__DAT_008add88 * fVar16 * fVar16) * param_6;
                        } else {
                            param_6 = param_6 * 0.0;
                        }
                    }
                }
            } else if ((0.0 <= param_6) ||
                       (fVar19 = (double)DotProduct(*(CVector*)(*(int*)(((int)(intptr_t)param_1) + 0x14) + 0x10), *(CVector*)(local_74)),
                        (double)gDraft_70ad60__DAT_008a5624 <= fVar19)) {
                param_6 = 0.0;
            } else {
                param_6 = param_6 - local_2c * (float)gDraft_70ad60__DAT_008bd938;
                if (param_6 <= 0.0) {
                    param_6 = param_6 * *(float*)(*(int*)(((int)(intptr_t)param_1) + 0x388) + 4);
                } else {
                    param_6 = *(float*)(*(int*)(((int)(intptr_t)param_1) + 0x388) + 4) * 0.0;
                }
            }
            dVar4 = gDraft_70ad60__DAT_008a2248;
            if ((param_2 == 4) || (dVar4 = gDraft_70ad60__DAT_008a1d10, param_2 == 5)) {
                param_6 = param_6 * (float)dVar4;
            }
            fVar16 = param_6;
            iVar15 = *(int*)(((int)(intptr_t)param_1) + 0x14);
            local_28 = *(float*)(iVar15 + 0x10);
            local_24 = *(float*)(iVar15 + 0x14);
            local_20 = *(float*)(iVar15 + 0x18);
            if (sVar8 == 0x208) {
                local_30 = ((float)*(unsigned short*)&((CAutomobile*)((int)(intptr_t)param_1))->m_wMiscComponentAngle * (float)gDraft_70ad60__DAT_008a2448) /
                           (float)(int)gDraft_70ad60_DAT_0094b3f0;
                fVar19 = (double)sin(local_30);
                local_4c = (float)fVar19;
                local_1c = local_4c * *(float*)(iVar15 + 0x20);
                local_18 = *(float*)(iVar15 + 0x24) * local_4c;
                local_14 = local_4c * *(float*)(iVar15 + 0x28);
                fVar19 = (double)DraftCall_70ad60_854350();
                local_50 = (float)fVar19;
                local_58 = local_50 * *(float*)(iVar15 + 0x10);
                local_54 = *(float*)(iVar15 + 0x14) * local_50;
                local_50 = local_50 * *(float*)(iVar15 + 0x18);
                local_28 = local_58 + local_1c;
                local_24 = local_54 + local_18;
                local_20 = local_50 + local_14;
            }
            fVar2 = (float)gDraft_70ad60__DAT_008ae520;
            local_4c = *(float*)(((int)(intptr_t)param_1) + 0x8c);
            local_10 = local_4c * param_6 * local_28 * fVar2;
            local_c = local_24 * fVar2 * param_6 * local_4c;
            local_8 = local_4c * param_6 * fVar2 * local_20;
            local_1c = gDraft_70ad60__DAT_00c0fd50 * local_10;
            local_18 = local_c * gDraft_70ad60__DAT_00c0fd50;
            local_14 = gDraft_70ad60__DAT_00c0fd50 * local_8;
            ((CPhysical*)((intptr_t)this))->ApplyMoveForce(DraftVec_70ad60(local_1c, local_18, local_14));
            pfVar11 = *(float**)(((int)(intptr_t)param_1) + 0x14);
            local_30 = (pfVar11[2] * local_34 + local_3c * *pfVar11 + pfVar11[1] * local_38) *
                       (float)gDraft_70ad60__DAT_008a1df8;
            local_20 = *(float*)(*(int*)(((int)(intptr_t)param_1) + 0x388) + 0x14) * local_30 * ABS(local_30);
            local_28 = local_20 * *pfVar11;
            local_24 = pfVar11[1] * local_20;
            local_20 = local_20 * pfVar11[2];
            local_4c = *(float*)(((int)(intptr_t)param_1) + 0x8c);
            local_10 = local_4c * local_28;
            local_c = local_24 * local_4c;
            local_8 = local_4c * local_20;
            local_1c = gDraft_70ad60__DAT_00c0fd50 * local_10;
            local_18 = local_c * gDraft_70ad60__DAT_00c0fd50;
            local_14 = gDraft_70ad60__DAT_00c0fd50 * local_8;
            ((CPhysical*)((intptr_t)this))->ApplyMoveForce(DraftVec_70ad60(local_1c, local_18, local_14));
            fVar3 = local_60;
            fVar2 = local_64;
            pfVar11 = *(float**)(((int)(intptr_t)param_1) + 0x14);
            local_28 = *pfVar11;
            local_24 = pfVar11[1];
            local_20 = pfVar11[2];
            uVar10 = ((CDraftObj_70ad60*)((intptr_t)this))->DraftCall_70ad60_553ca0(local_a4, local_64, local_60, local_5c);
            fVar19 = (double)DotProduct(*(CVector*)(uVar10), *(CVector*)(pfVar11));
            local_30 = (float)(fVar19 * (double)gDraft_70ad60__DAT_008a1df8);
            if (*(short*)(((int)(intptr_t)param_1) + 0x22) == 0x21b) {
                if (param_6 < local_2c) {
                    param_6 = local_2c;
                }
                if ((local_2c <= 0.0) && (param_6 = fVar16, local_2c < fVar16)) {
                    param_6 = local_2c;
                }
                local_4c = ABS(local_30);
                fVar16 = *(float*)(*(int*)(((int)(intptr_t)param_1) + 0x388) + 0x10) * local_30 * local_4c;
                param_6 = *(float*)(*(int*)(((int)(intptr_t)param_1) + 0x388) + 0xc) * param_3 * param_6;
            } else {
                fVar16 = *(float*)(*(int*)(((int)(intptr_t)param_1) + 0x388) + 0x10) * local_30 * ABS(local_30);
                param_6 = *(float*)(*(int*)(((int)(intptr_t)param_1) + 0x388) + 0xc) * param_3 * local_2c;
            }
            fVar16 = (param_6 + fVar16) * *(float*)(((int)(intptr_t)param_1) + 0x90) * gDraft_70ad60__DAT_00c0fd50;
            local_28 = fVar16 * local_28;
            local_24 = local_24 * fVar16;
            local_20 = fVar16 * local_20;
            local_10 = local_64 + local_70;
            local_c = local_60 + local_6c;
            local_8 = local_5c + local_68;
            ((CPhysical*)((intptr_t)this))->ApplyTurnForce(DraftVec_70ad60(local_28, local_24, local_20), DraftVec_70ad60(local_10, local_c, local_8));
            pfVar11 = *(float**)(((int)(intptr_t)param_1) + 0x14);
            if (gDraft_70ad60__DAT_008bc5bc == param_5) {
                param_5 = *(float*)(*(int*)(((int)(intptr_t)param_1) + 0x388) + 0x18) * param_3;
            } else {
                param_5 = param_5 * *(float*)(*(int*)(((int)(intptr_t)param_1) + 0x388) + 0x18);
            }
            local_20 = param_5 * local_2c * *(float*)(((int)(intptr_t)param_1) + 0x90) * gDraft_70ad60__DAT_00c0fd50;
            local_28 = local_20 * *pfVar11;
            local_24 = pfVar11[1] * local_20;
            local_20 = local_20 * pfVar11[2];
            local_10 = pfVar11[8] + local_70;
            local_c = pfVar11[9] + local_6c;
            local_8 = pfVar11[10] + local_68;
            ((CPhysical*)((intptr_t)this))->ApplyTurnForce(DraftVec_70ad60(local_28, local_24, local_20), DraftVec_70ad60(local_10, local_c, local_8));
            local_8c = 0.0;
            local_88 = 0.0;
            local_84 = 1.0;
            pfVar11 = (float*)CrossProduct((CVector*)(local_b0), (CVector*)(*(int*)(((int)(intptr_t)param_1) + 0x14) + 0x10), (CVector*)(&local_8c));
            local_28 = *pfVar11;
            param_6 = 1.0;
            local_24 = pfVar11[1];
            local_20 = pfVar11[2];
            pfVar11 = *(float**)(((int)(intptr_t)param_1) + 0x14);
            if (pfVar11[10] <= 0.0) {
                fVar16 = (float)gDraft_70ad60__DAT_008a1df8;
                local_28 = local_28 * fVar16;
                local_24 = local_24 * fVar16;
                local_20 = fVar16 * local_20;
            }
            if (0.0 < pfVar11[2]) {
                param_6 = gDraft_70ad60__DAT_008a1dc8;
            }
            local_10 = pfVar11[8] + local_70;
            local_c = pfVar11[9] + local_6c;
            local_8 = pfVar11[10] + local_68;
            local_14 = (1.0 - ABS(pfVar11[6])) *
                       (1.0 - (pfVar11[2] * local_20 + local_28 * *pfVar11 + pfVar11[1] * local_24)) *
                       param_6 * *(float*)(*(int*)(((int)(intptr_t)param_1) + 0x388) + 0x1c) * *(float*)(((int)(intptr_t)param_1) + 0x90) *
                       (float)gDraft_70ad60__DAT_008a1dd0 * gDraft_70ad60__DAT_00c0fd50;
            local_1c = local_14 * *pfVar11;
            local_18 = pfVar11[1] * local_14;
            local_14 = local_14 * pfVar11[2];
            ((CPhysical*)((intptr_t)this))->ApplyTurnForce(DraftVec_70ad60(local_1c, local_18, local_14), DraftVec_70ad60(local_10, local_c, local_8));
            iVar15 = *(int*)(((int)(intptr_t)param_1) + 0x14);
            local_28 = *(float*)(iVar15 + 0x20);
            local_24 = *(float*)(iVar15 + 0x24);
            iVar12 = iVar15 + 0x20;
            local_20 = *(float*)(iVar15 + 0x28);
            uVar10 = ((CDraftObj_70ad60*)((intptr_t)this))->DraftCall_70ad60_553ca0(local_98, fVar2, fVar3, local_5c);
            fVar19 = (double)DotProduct(*(CVector*)(uVar10), *(CVector*)(iVar12));
            fVar16 = (*(float*)(*(int*)(((int)(intptr_t)param_1) + 0x388) + 0x20) * fVar1 * param_4 * local_2c +
                      *(float*)(*(int*)(((int)(intptr_t)param_1) + 0x388) + 0x24) * (float)(fVar19 * (double)gDraft_70ad60__DAT_008a1df8) * ABS((float)(fVar19 * (double)gDraft_70ad60__DAT_008a1df8))) *
                     *(float*)(((int)(intptr_t)param_1) + 0x90) *
                     gDraft_70ad60__DAT_00c0fd50;
            local_28 = fVar16 * local_28;
            local_24 = local_24 * fVar16;
            local_20 = fVar16 * local_20;
            local_10 = local_64 + local_70;
            local_c = local_60 + local_6c;
            local_8 = local_5c + local_68;
            ((CPhysical*)((intptr_t)this))->ApplyTurnForce(DraftVec_70ad60(local_28, local_24, local_20), DraftVec_70ad60(local_10, local_c, local_8));
            iVar15 = *(int*)(((int)(intptr_t)param_1) + 0x14);
            ((CVector*)&local_3c)->Magnitude();
            fVar19 = (double)DraftCall_70ad60_8545b0();
            iVar12 = *(int*)(((int)(intptr_t)param_1) + 0x594);
            fVar16 = (float)gDraft_70ad60__DAT_008a1df8;
            if ((iVar12 == 4) && (gDraft_70ad60__DAT_008bd72c < (float)fVar19 * fVar16)) {
                iVar13 = DraftCall_70ad60_41cbe0();
                *(int*)&((CPlane*)((int)(intptr_t)param_1))->m_StallCounter = *(int*)&((CPlane*)((int)(intptr_t)param_1))->m_StallCounter + iVar13;
            }
            iVar13 = *(int*)(((int)(intptr_t)param_1) + 0x388);
            param_3 = *(float*)(iVar13 + 0x28);
            if (param_2 == 1) {
                if (gDraft_70ad60__DAT_0094bbd0 * (float)gDraft_70ad60__DAT_008ae520 < param_3 * (*(unsigned int*)((char*)&(local_44) + 4))) {
                    param_3 = (gDraft_70ad60__DAT_0094bbd0 * (float)gDraft_70ad60__DAT_008ae520) / (*(unsigned int*)((char*)&(local_44) + 4));
                }
            } else if ((iVar12 == 4) && (*(float*)&((CPlane*)((int)(intptr_t)param_1))->m_LandingGearAngle < 1.0)) {
                param_3 = *(float*)(iVar13 + 0x34) * param_3;
            }
            param_6 = gDraft_70ad60__DAT_00c0fd50 *
                      (*(float*)(iVar13 + 0x2c) * (float)fVar19 * fVar16 + param_3) * (*(unsigned int*)((char*)&(local_44) + 4)) *
                      *(float*)(((int)(intptr_t)param_1) + 0x8c);
            if (gDraft_70ad60__DAT_00c0fd50 * (float)gDraft_70ad60__DAT_008ae520 * *(float*)(((int)(intptr_t)param_1) + 0x8c) < param_6) {
                iVar12 = iVar15 + 0x30;
                if (iVar15 == 0) {
                    iVar12 = ((int)(intptr_t)param_1) + 4;
                }
                fVar19 = (double)DraftFunc_70ad60_70c760(*(float*)(iVar12 + 8), param_2);
                if ((double)gDraft_70ad60_DAT_008a1d68 < fVar19) {
                    iVar12 = iVar15 + 0x30;
                    if (iVar15 == 0) {
                        iVar12 = ((int)(intptr_t)param_1) + 4;
                    }
                    fVar18 = (double)DraftFunc_70ad60_70c760(*(float*)(iVar12 + 8), extraout_EDX);
                    fVar19 = (double)0;
                    if (fVar19 <= (double)1 - fVar18 / (double)gDraft_70ad60__DAT_008a1d38) {
                        iVar12 = iVar15 + 0x30;
                        if (iVar15 == 0) {
                            iVar12 = ((int)(intptr_t)param_1) + 4;
                        }
                        fVar19 = (double)DraftFunc_70ad60_70c760(*(float*)(iVar12 + 8), extraout_EDX_00);
                        fVar19 = (double)1 - fVar19 / (double)gDraft_70ad60__DAT_008a1d38;
                    }
                    param_6 = (float)(fVar19 * (double)gDraft_70ad60__DAT_008ae520 * (double)gDraft_70ad60__DAT_00c0fd50 *
                                      (double)*(float*)(((int)(intptr_t)param_1) + 0x8c));
                }
            }
            local_10 = *(float*)(iVar15 + 0x20) * param_6;
            local_c = *(float*)(iVar15 + 0x24) * param_6;
            local_8 = param_6 * *(float*)(iVar15 + 0x28);
            ((CPhysical*)((intptr_t)this))->ApplyMoveForce(DraftVec_70ad60(local_10, local_c, local_8));
            break;
        case 2:
        case 6:
        case 8:
            fVar19 = (double)DraftCall_70ad60_854b20();
            fVar16 = (float)fVar19;
            local_44 = (double)CONCAT44(fVar16, (float)local_44);
            *local_74 = fVar16 * *local_74;
            *(float*)(((int)(intptr_t)param_1) + 0x48) = fVar16 * *(float*)(((int)(intptr_t)param_1) + 0x48);
            *(float*)(((int)(intptr_t)param_1) + 0x4c) = fVar16 * *(float*)(((int)(intptr_t)param_1) + 0x4c);
            if (param_2 == 8) {
                fVar19 = (double)DotProduct(*(CVector*)(&local_3c), *(CVector*)(*(int*)(((int)(intptr_t)param_1) + 0x14) + 0x10));
                fVar16 = local_2c;
                local_30 = (float)fVar19;
                if ((gDraft_70ad60__DAT_008bc5bc == param_6) && (param_6 = 0.0, local_2c != 0.0)) {
                    sVar8 = pad->GetAccelerate();
                    sVar9 = pad->GetBrake();
                    param_6 = (float)((int)sVar8 - (int)sVar9) / (float)gDraft_70ad60__DAT_008a3248;
                }
                if ((0.0 < local_30) || (0.0 < param_6)) {
                    param_6 = (param_6 - local_30 * *(float*)(*(int*)(((int)(intptr_t)param_1) + 0x388) + 8)) *
                              *(float*)(*(int*)(((int)(intptr_t)param_1) + 0x388) + 4);
                } else {
                    iVar15 = *(int*)(((int)(intptr_t)param_1) + 0x388);
                    param_6 = param_6 - *(float*)(iVar15 + 8) * (float)gDraft_70ad60__DAT_008a24b0 * local_30;
                    if (param_6 <= 0.0) {
                        param_6 = param_6 * *(float*)(iVar15 + 4);
                    } else {
                        param_6 = *(float*)(iVar15 + 4) * 0.0;
                    }
                }
                iVar15 = *(int*)(((int)(intptr_t)param_1) + 0x14);
                local_14 = *(float*)(((int)(intptr_t)param_1) + 0x8c);
                local_1c = local_14 * param_6 * *(float*)(iVar15 + 0x10);
                local_18 = local_14 * *(float*)(iVar15 + 0x14) * param_6;
                local_14 = local_14 * param_6 * *(float*)(iVar15 + 0x18);
                local_10 = gDraft_70ad60__DAT_00c0fd50 * local_1c;
                local_c = local_18 * gDraft_70ad60__DAT_00c0fd50;
                local_8 = gDraft_70ad60__DAT_00c0fd50 * local_14;
                ((CPhysical*)((intptr_t)this))->ApplyMoveForce(DraftVec_70ad60(local_10, local_c, local_8));
                iVar15 = *(int*)(((int)(intptr_t)param_1) + 0x14);
                local_10 = gDraft_70ad60__DAT_0094ba28 * *(float*)(iVar15 + 0x10);
                local_c = *(float*)(iVar15 + 0x14) * gDraft_70ad60__DAT_0094ba28;
                local_8 = gDraft_70ad60__DAT_0094ba28 * *(float*)(iVar15 + 0x18);
                local_60 = *(float*)(iVar15 + 0x24) - local_c;
                local_5c = *(float*)(iVar15 + 0x28) - local_8;
                local_44 = (double)CONCAT44(local_5c, (float)local_44);
                local_64 = *(float*)(iVar15 + 0x20) - local_10;
                ((CVector*)&local_64)->Normalise();
                local_30 = local_5c * local_34 + local_60 * local_38 + local_3c * local_64;
                param_6 = gDraft_70ad60__DAT_008a3834;
                if (*(int*)(((int)(intptr_t)param_1) + 0x590) == 0) {
                    fVar1 = -gDraft_70ad60__DAT_0094ba18;
                    param_6 = local_30;
                    if (local_30 < fVar1) {
                        param_6 = fVar1;
                    }
                    if (param_6 <= (float)gDraft_70ad60__DAT_008a1dd8) {
                        if (local_30 < fVar1) {
                            local_30 = fVar1;
                        }
                    } else {
                        local_30 = 0.0;
                    }
                    fVar1 = *(float*)&((CAutomobile*)((int)(intptr_t)param_1))->m_wheelSpeed[1] - gDraft_70ad60__DAT_00c0fd50 * gDraft_70ad60__DAT_0094ba14 * local_30;
                    *(float*)&((CAutomobile*)((int)(intptr_t)param_1))->m_wheelSpeed[1] = fVar1;
                    fVar19 = (double)DraftCall_70ad60_854b20();
                    local_44 = (double)CONCAT44((float)fVar19, (float)local_44);
                    fVar1 = (float)fVar19 * fVar1;
                    *(float*)&((CAutomobile*)((int)(intptr_t)param_1))->m_wheelSpeed[1] = fVar1;
                    if (fVar1 <= (float)gDraft_70ad60__DAT_008a2238) {
                        if (*(float*)&((CAutomobile*)((int)(intptr_t)param_1))->m_wheelSpeed[1] < gDraft_70ad60__DAT_008a4050) {
                            *(float*)&((CAutomobile*)((int)(intptr_t)param_1))->m_wheelSpeed[1] = gDraft_70ad60__DAT_008a4050;
                        }
                    } else {
                        *(unsigned int*)&((CAutomobile*)((int)(intptr_t)param_1))->m_wheelSpeed[1] = gDraft_70ad60__DAT_008a2290;
                    }
                    param_6 = *(float*)&((CAutomobile*)((int)(intptr_t)param_1))->m_wheelSpeed[1];
                }
                fVar1 = param_6 * gDraft_70ad60__DAT_0094ba20 - local_30 * gDraft_70ad60__DAT_0094ba24;
                fVar2 = (float)gDraft_70ad60__DAT_008ae520;
                local_8 = *(float*)(((int)(intptr_t)param_1) + 0x8c);
                local_10 = local_8 * fVar1 * local_64 * fVar2;
                local_c = fVar1 * local_60 * fVar2 * local_8;
                local_8 = local_8 * fVar1 * fVar2 * local_5c;
                local_1c = gDraft_70ad60__DAT_00c0fd50 * local_10;
                local_18 = local_c * gDraft_70ad60__DAT_00c0fd50;
                local_14 = gDraft_70ad60__DAT_00c0fd50 * local_8;
                ((CPhysical*)((intptr_t)this))->ApplyMoveForce(DraftVec_70ad60(local_1c, local_18, local_14));
            } else {
                iVar15 = *(int*)(((int)(intptr_t)param_1) + 0x14);
                local_28 = *(float*)(iVar15 + 0x20);
                local_24 = *(float*)(iVar15 + 0x24);
                local_20 = *(float*)(iVar15 + 0x28);
                if ((*(unsigned char*)(((int)(intptr_t)param_1) + 0x42b) & 0x10) == 0) {
                    if (*(short*)(((int)(intptr_t)param_1) + 0x22) == 0x208) {
                        (*(unsigned int*)((char*)&(local_44) + 4)) = (float)(unsigned int)*(unsigned short*)&((CAutomobile*)((int)(intptr_t)param_1))->m_wMiscComponentAngle;
                        fVar16 = (float)(int)(*(unsigned int*)((char*)&(local_44) + 4));
                        local_44 = (double)CONCAT44((int)gDraft_70ad60_DAT_0094b3f0, (float)local_44);
                        local_30 = (fVar16 * (float)gDraft_70ad60__DAT_008a2448) / (float)(int)gDraft_70ad60_DAT_0094b3f0;
                        fVar19 = (double)sin(local_30);
                        local_14 = (float)fVar19;
                        local_44 = (double)CONCAT44(local_14, (float)local_44);
                        local_1c = local_14 * *(float*)(iVar15 + 0x20);
                        local_18 = *(float*)(iVar15 + 0x24) * local_14;
                        local_14 = local_14 * *(float*)(iVar15 + 0x28);
                        fVar19 = (double)DraftCall_70ad60_854350();
                        local_8 = (float)fVar19;
                        local_44 = (double)CONCAT44(local_8, (float)local_44);
                        local_10 = local_8 * *(float*)(iVar15 + 0x10);
                        local_c = *(float*)(iVar15 + 0x14) * local_8;
                        local_8 = local_8 * *(float*)(iVar15 + 0x18);
                        local_58 = local_10 + local_1c;
                        local_54 = local_c + local_18;
                        local_50 = local_8 + local_14;
                        local_28 = local_58;
                        local_24 = local_54;
                        local_20 = local_50;
                    }
                } else {
                    fVar19 = (double)DraftCall_70ad60_8545b0();
                    local_44 = (double)CONCAT44((float)fVar19 * (float)gDraft_70ad60__DAT_008a1de8, (float)local_44);
                    fVar19 = (double)sin((float)((float)fVar19 * gDraft_70ad60__DAT_008a1de8)); // asin's argument (st0) is not recovered
                    local_28 = (float)fVar19;
                    local_44 = (double)CONCAT44(local_28, (float)local_44);
                    fVar19 = (double)DraftCall_70ad60_8545b0();
                    local_44 = (double)CONCAT44((float)fVar19 * (float)gDraft_70ad60__DAT_008a1de8, (float)local_44);
                    fVar19 = (double)sin((float)((float)fVar19 * gDraft_70ad60__DAT_008a1de8));
                    local_24 = (float)fVar19;
                    local_44 = (double)CONCAT44(local_24, (float)local_44);
                    fVar19 = (double)DraftCall_70ad60_854db0();
                    local_44 = (double)CONCAT44((float)fVar19 * (float)gDraft_70ad60__DAT_008a1de8, (float)local_44);
                    fVar19 = (double)DraftCall_70ad60_854350();
                    local_20 = (float)fVar19;
                    local_44 = (double)CONCAT44(local_20, (float)local_44);
                }
                local_30 = local_20 * local_34 + local_24 * local_38 + local_3c * local_28;
                if (0.0 < local_30) {
                    local_30 = local_30 + local_30;
                }
                if ((gDraft_70ad60__DAT_008bc5bc == param_6) && (param_6 = 0.0, local_2c != 0.0)) {
                    sVar8 = pad->GetAccelerate();
                    sVar9 = pad->GetBrake();
                    param_6 = (float)((int)sVar8 - (int)sVar9) / (float)gDraft_70ad60__DAT_008a3248;
                    sVar8 = pad->Func_5505d0();
                    local_44 = (double)CONCAT44(ABS((float)(int)sVar8), (float)local_44);
                    if (gDraft_70ad60__DAT_008a1dcc < ABS((float)(int)sVar8)) {
                        sVar8 = pad->Func_5505d0();
                        param_6 = (float)(int)sVar8 * (float)gDraft_70ad60__DAT_008a1db0;
                    }
                }
                fVar16 = *(float*)(*(int*)(((int)(intptr_t)param_1) + 0x388) + 4);
                fVar1 = (float)gDraft_70ad60__DAT_008b1420;
                fVar2 = (float)gDraft_70ad60__DAT_008a1dd0 - *(float*)(((int)(intptr_t)param_1) + 0x4c);
                fVar3 = (float)gDraft_70ad60__DAT_008a1dd8 * fVar2;
                fVar5 = (float)gDraft_70ad60__DAT_008ae520;
                local_8 = *(float*)(((int)(intptr_t)param_1) + 0x8c);
                local_44 = (double)CONCAT44(local_8, (float)local_44);
                local_10 = local_8 * fVar3 * fVar5;
                local_c = fVar3 * fVar5 * local_8;
                local_8 = local_8 * fVar5 * fVar2;
                local_1c = gDraft_70ad60__DAT_00c0fd50 * local_10;
                local_18 = local_c * gDraft_70ad60__DAT_00c0fd50;
                local_14 = gDraft_70ad60__DAT_00c0fd50 * local_8;
                ((CPhysical*)((intptr_t)this))->ApplyMoveForce(DraftVec_70ad60(local_1c, local_18, local_14));
                iVar15 = *(int*)(((int)(intptr_t)param_1) + 0x14) + 0x30;
                param_6 = (fVar16 * param_6 + fVar1) - *(float*)(*(int*)(((int)(intptr_t)param_1) + 0x388) + 8) * local_30;
                if (*(int*)(((int)(intptr_t)param_1) + 0x14) == 0) {
                    iVar15 = ((int)(intptr_t)param_1) + 4;
                }
                fVar19 = (double)DraftFunc_70ad60_70c760(*(float*)(iVar15 + 8), param_2);
                if ((double)gDraft_70ad60_DAT_008a1d68 < fVar19) {
                    if (extraout_EDX_01 == 0) {
                        iVar15 = ((int)(intptr_t)param_1) + 4;
                    } else {
                        iVar15 = extraout_EDX_01 + 0x30;
                    }
                    fVar19 = (double)DraftFunc_70ad60_70c760(*(float*)(iVar15 + 8), param_2);
                    param_6 = (float)(((double)gDraft_70ad60__DAT_008a17c8 / (fVar19 + (double)gDraft_70ad60__DAT_008a17c8)) *
                                      (double)param_6);
                }
                fVar16 = (float)gDraft_70ad60__DAT_008ae520;
                local_8 = *(float*)(((int)(intptr_t)param_1) + 0x8c);
                local_10 = local_8 * param_6 * local_28 * fVar16;
                local_c = param_6 * local_24 * fVar16 * local_8;
                local_8 = local_8 * param_6 * fVar16 * local_20;
                local_1c = gDraft_70ad60__DAT_00c0fd50 * local_10;
                local_18 = local_c * gDraft_70ad60__DAT_00c0fd50;
                local_14 = gDraft_70ad60__DAT_00c0fd50 * local_8;
                ((CPhysical*)((intptr_t)this))->ApplyMoveForce(DraftVec_70ad60(local_1c, local_18, local_14));
                fVar16 = local_2c;
            }
            pfVar11 = *(float**)(((int)(intptr_t)param_1) + 0x14);
            if (pfVar11[10] <= 0.0) {
                fVar1 = *(float*)(*(int*)(((int)(intptr_t)param_1) + 0x388) + 0x28);
                if (0.0 <= pfVar11[2]) {
                    fVar1 = -fVar1;
                }
                local_10 = *pfVar11 + local_70;
                local_c = pfVar11[1] + local_6c;
                local_8 = pfVar11[2] + local_68;
                local_14 = *(float*)(*(int*)(((int)(intptr_t)param_1) + 0x388) + 0x2c) * fVar1 * *(float*)(((int)(intptr_t)param_1) + 0x90) *
                           gDraft_70ad60__DAT_00c0fd50;
                local_1c = local_14 * pfVar11[8];
                local_18 = pfVar11[9] * local_14;
                local_14 = local_14 * pfVar11[10];
                ((CPhysical*)((intptr_t)this))->ApplyTurnForce(DraftVec_70ad60(local_1c, local_18, local_14), DraftVec_70ad60(local_10, local_c, local_8));
                iVar15 = *(int*)(((int)(intptr_t)param_1) + 0x14);
                fVar1 = *(float*)(*(int*)(((int)(intptr_t)param_1) + 0x388) + 0x28);
                if (0.0 <= *(float*)(iVar15 + 0x18)) {
                    fVar1 = -fVar1;
                }
                local_10 = *(float*)(iVar15 + 0x10) + local_70;
                local_c = *(float*)(iVar15 + 0x14) + local_6c;
                local_8 = *(float*)(iVar15 + 0x18) + local_68;
                local_14 = *(float*)(*(int*)(((int)(intptr_t)param_1) + 0x388) + 0x2c) * fVar1 * *(float*)(((int)(intptr_t)param_1) + 0x90) *
                           gDraft_70ad60__DAT_00c0fd50;
                local_1c = local_14 * *(float*)(iVar15 + 0x20);
                local_18 = *(float*)(iVar15 + 0x24) * local_14;
                local_14 = local_14 * *(float*)(iVar15 + 0x28);
                ((CPhysical*)((intptr_t)this))->ApplyTurnForce(DraftVec_70ad60(local_1c, local_18, local_14), DraftVec_70ad60(local_10, local_c, local_8));
            } else {
                local_8 = *(float*)(*(int*)(((int)(intptr_t)param_1) + 0x388) + 0x38);
                local_10 = local_8 * gDraft_70ad60_DAT_00d0d098;
                local_c = local_8 * gDraft_70ad60_DAT_00d0d09c;
                local_8 = local_8 * gDraft_70ad60_DAT_00d0d0a0;
                local_28 = local_10 + 0.0;
                local_24 = local_c + 0.0;
                local_20 = local_8 + (float)gDraft_70ad60__DAT_008a1dc0;
                ((CVector*)&local_28)->Normalise();
                iVar15 = *(int*)(((int)(intptr_t)param_1) + 0x388);
                pfVar11 = *(float**)(((int)(intptr_t)param_1) + 0x14);
                fVar16 = -*(float*)(iVar15 + 0x28);
                local_44 = (double)fVar16;
                fVar19 = (double)DotProduct(*(CVector*)(pfVar11), *(CVector*)(&local_28));
                if ((double)local_44 <= fVar19) {
                    fVar19 = (double)DotProduct(*(CVector*)(pfVar11), *(CVector*)(&local_28));
                } else {
                    fVar19 = (double)fVar16;
                }
                local_30 = (float)fVar19;
                if (local_30 <= *(float*)(iVar15 + 0x28)) {
                    local_44 = (double)fVar16;
                    fVar19 = (double)DotProduct(*(CVector*)(pfVar11), *(CVector*)(&local_28));
                    if ((double)local_44 <= fVar19) {
                        fVar19 = (double)DotProduct(*(CVector*)(pfVar11), *(CVector*)(&local_28));
                    } else {
                        fVar19 = (double)fVar16;
                    }
                } else {
                    fVar19 = (double)*(float*)(iVar15 + 0x28);
                }
                local_10 = *pfVar11 + local_70;
                local_c = pfVar11[1] + local_6c;
                local_8 = pfVar11[2] + local_68;
                local_14 = -(float)fVar19 * *(float*)(iVar15 + 0x2c) * *(float*)(((int)(intptr_t)param_1) + 0x90) *
                           gDraft_70ad60__DAT_00c0fd50;
                local_1c = local_14 * pfVar11[8];
                local_18 = pfVar11[9] * local_14;
                local_14 = local_14 * pfVar11[10];
                ((CPhysical*)((intptr_t)this))->ApplyTurnForce(DraftVec_70ad60(local_1c, local_18, local_14), DraftVec_70ad60(local_10, local_c, local_8));
                iVar15 = *(int*)(((int)(intptr_t)param_1) + 0x14);
                fVar16 = -*(float*)(*(int*)(((int)(intptr_t)param_1) + 0x388) + 0x28);
                pfVar11 = (float*)(iVar15 + 0x10);
                local_44 = (double)fVar16;
                fVar19 = (double)DotProduct(*(CVector*)(pfVar11), *(CVector*)(&local_28));
                if ((double)local_44 <= fVar19) {
                    fVar19 = (double)DotProduct(*(CVector*)(pfVar11), *(CVector*)(&local_28));
                } else {
                    fVar19 = (double)fVar16;
                }
                local_30 = (float)fVar19;
                if (local_30 <= *(float*)(*(int*)(((int)(intptr_t)param_1) + 0x388) + 0x28)) {
                    local_44 = (double)fVar16;
                    fVar19 = (double)DotProduct(*(CVector*)(pfVar11), *(CVector*)(&local_28));
                    if ((double)local_44 <= fVar19) {
                        fVar19 = (double)DotProduct(*(CVector*)(pfVar11), *(CVector*)(&local_28));
                    } else {
                        fVar19 = (double)fVar16;
                    }
                } else {
                    fVar19 = (double)*(float*)(*(int*)(((int)(intptr_t)param_1) + 0x388) + 0x28);
                }
                local_10 = *pfVar11 + local_70;
                local_c = *(float*)(iVar15 + 0x14) + local_6c;
                local_8 = *(float*)(iVar15 + 0x18) + local_68;
                local_14 = -(float)fVar19 * *(float*)(*(int*)(((int)(intptr_t)param_1) + 0x388) + 0x2c) *
                           *(float*)(((int)(intptr_t)param_1) + 0x90) * gDraft_70ad60__DAT_00c0fd50;
                local_1c = local_14 * *(float*)(iVar15 + 0x20);
                local_18 = *(float*)(iVar15 + 0x24) * local_14;
                local_14 = local_14 * *(float*)(iVar15 + 0x28);
                ((CPhysical*)((intptr_t)this))->ApplyTurnForce(DraftVec_70ad60(local_1c, local_18, local_14), DraftVec_70ad60(local_10, local_c, local_8));
                fVar16 = local_2c;
            }
            if (gDraft_70ad60_DAT_00cb9048 == '\0') {
                if ((gDraft_70ad60__DAT_008bc5bc == param_4) && (param_4 = 0.0, fVar16 != 0.0)) {
                    sVar8 = pad->Func_550590();
                    param_4 = (float)(int)sVar8 * (float)gDraft_70ad60__DAT_008a1db0;
                }
                if ((gDraft_70ad60__DAT_008bc5bc == param_5) && (param_5 = 0.0, fVar16 != 0.0)) {
                    sVar8 = pad->Func_550550();
                    param_5 = (float)-(int)sVar8 * (float)gDraft_70ad60__DAT_008a1db0;
                }
                if ((gDraft_70ad60__DAT_008bc5bc == param_3) && (param_3 = 0.0, fVar16 != 0.0)) {
                    bVar7 = pad->Func_5507f0();
                    param_3 = (float)bVar7;
                    cVar6 = pad->Func_5507b0();
                    if (cVar6 != '\0') {
                        param_3 = gDraft_70ad60__DAT_008a1dc8;
                    }
                    sVar8 = pad->Func_550610();
                    if (gDraft_70ad60__DAT_008a1dcc < ABS((float)(int)sVar8)) {
                        sVar8 = pad->Func_550610();
                        goto LAB_00714737;
                    }
                }
            } else {
                if ((gDraft_70ad60__DAT_008bc5bc == param_4) && (param_4 = 0.0, fVar16 != 0.0)) {
                    sVar8 = pad->Func_550590();
                    param_4 = (float)(int)sVar8 * (float)gDraft_70ad60__DAT_008a1db0;
                }
                if ((gDraft_70ad60__DAT_008bc5bc == param_5) && (param_5 = 0.0, fVar16 != 0.0)) {
                    bVar7 = pad->Func_5507b0();
                    param_5 = (float)bVar7;
                }
                if ((gDraft_70ad60__DAT_008bc5bc == param_3) && (param_3 = 0.0, fVar16 != 0.0)) {
                    cVar6 = pad->Func_5507f0();
                    if (cVar6 != '\0') {
                        param_5 = gDraft_70ad60__DAT_008a1dc8;
                    }
                    sVar8 = pad->Func_550550();
                LAB_00714737:
                    param_3 = (float)(int)sVar8 * (float)gDraft_70ad60__DAT_008a1db0;
                }
            }
            if ((*(unsigned char*)(((int)(intptr_t)param_1) + 0x42b) & 0x10) != 0) {
                iVar15 = *(int*)(((int)(intptr_t)param_1) + 0x388);
                fVar19 = (double)DraftCall_70ad60_8545b0(); // asin(*(float *)(iVar15 + 0x20) / *(float *)(iVar15 + 0x2c)), argument (st0) not recovered
                fVar19 = (double)sin((float)((float)fVar19 * gDraft_70ad60__DAT_008a23f8));
                fVar16 = ((float)fVar19 * *(float*)(iVar15 + 0x2c)) / *(float*)(iVar15 + 0x20);
                param_4 = fVar16 * param_4;
                param_5 = fVar16 * param_5;
            }
            iVar15 = *(int*)(((int)(intptr_t)param_1) + 0x14);
            local_58 = *(float*)(iVar15 + 0x10) + local_70;
            local_54 = *(float*)(iVar15 + 0x14) + local_6c;
            local_50 = *(float*)(iVar15 + 0x18) + local_68;
            fVar16 = *(float*)(*(int*)(((int)(intptr_t)param_1) + 0x388) + 0x20);
            local_8 = *(float*)(((int)(intptr_t)param_1) + 0x90);
            local_10 = local_8 * fVar16 * param_4 * *(float*)(iVar15 + 0x20);
            local_c = *(float*)(iVar15 + 0x24) * param_4 * fVar16 * local_8;
            local_8 = local_8 * fVar16 * param_4 * *(float*)(iVar15 + 0x28);
            local_1c = gDraft_70ad60__DAT_00c0fd50 * local_10;
            local_18 = local_c * gDraft_70ad60__DAT_00c0fd50;
            local_14 = gDraft_70ad60__DAT_00c0fd50 * local_8;
            ((CPhysical*)((intptr_t)this))->ApplyTurnForce(DraftVec_70ad60(local_1c, local_18, local_14), DraftVec_70ad60(local_58, local_54, local_50));
            pfVar11 = *(float**)(((int)(intptr_t)param_1) + 0x14);
            local_58 = *pfVar11 + local_70;
            local_54 = pfVar11[1] + local_6c;
            local_50 = pfVar11[2] + local_68;
            fVar16 = *(float*)(*(int*)(((int)(intptr_t)param_1) + 0x388) + 0x18);
            local_8 = *(float*)(((int)(intptr_t)param_1) + 0x90);
            local_10 = local_8 * fVar16 * param_5 * pfVar11[8];
            local_c = local_8 * pfVar11[9] * param_5 * fVar16;
            local_8 = local_8 * fVar16 * param_5 * pfVar11[10];
            local_1c = gDraft_70ad60__DAT_00c0fd50 * local_10;
            local_18 = local_c * gDraft_70ad60__DAT_00c0fd50;
            local_14 = gDraft_70ad60__DAT_00c0fd50 * local_8;
            ((CPhysical*)((intptr_t)this))->ApplyTurnForce(DraftVec_70ad60(local_1c, local_18, local_14), DraftVec_70ad60(local_58, local_54, local_50));
            pfVar11 = *(float**)(((int)(intptr_t)param_1) + 0x14);
            fVar16 = (pfVar11[2] * local_34 + local_3c * *pfVar11 + pfVar11[1] * local_38) *
                     (float)gDraft_70ad60__DAT_008a1df8;
            local_34 = fVar16 * *(float*)(*(int*)(((int)(intptr_t)param_1) + 0x388) + 0x14) * ABS(fVar16);
            local_3c = local_34 * *pfVar11;
            local_38 = local_34 * pfVar11[1];
            local_34 = local_34 * pfVar11[2];
            local_8 = *(float*)(((int)(intptr_t)param_1) + 0x8c);
            local_10 = local_8 * local_3c;
            local_c = local_8 * local_38;
            local_8 = local_8 * local_34;
            local_1c = gDraft_70ad60__DAT_00c0fd50 * local_10;
            local_18 = local_c * gDraft_70ad60__DAT_00c0fd50;
            local_14 = gDraft_70ad60__DAT_00c0fd50 * local_8;
            ((CPhysical*)((intptr_t)this))->ApplyMoveForce(DraftVec_70ad60(local_1c, local_18, local_14));
            pfVar11 = *(float**)(((int)(intptr_t)param_1) + 0x14);
            local_34 = (*(float*)(*(int*)(((int)(intptr_t)param_1) + 0x388) + 0xc) * param_3 +
                        *(float*)(*(int*)(((int)(intptr_t)param_1) + 0x388) + 0x10) * fVar16 * ABS(fVar16)) *
                       *(float*)(((int)(intptr_t)param_1) + 0x90) * gDraft_70ad60__DAT_00c0fd50;
            local_3c = local_34 * *pfVar11;
            local_38 = local_34 * pfVar11[1];
            local_34 = local_34 * pfVar11[2];
            local_10 = -pfVar11[4];
            local_c = -pfVar11[5];
            local_8 = -pfVar11[6];
            local_1c = local_70 + local_10;
            local_18 = local_c + local_6c;
            local_14 = local_8 + local_68;
            ((CPhysical*)((intptr_t)this))->ApplyTurnForce(DraftVec_70ad60(local_3c, local_38, local_34), DraftVec_70ad60(local_1c, local_18, local_14));
            pfVar11 = *(float**)(((int)(intptr_t)param_1) + 0x14);
            local_58 = *pfVar11 + local_70;
            local_54 = pfVar11[1] + local_6c;
            local_50 = pfVar11[2] + local_68;
            fVar16 = *(float*)(*(int*)(((int)(intptr_t)param_1) + 0x388) + 0xc);
            local_8 = *(float*)(((int)(intptr_t)param_1) + 0x90);
            local_10 = local_8 * fVar16 * param_3 * pfVar11[4];
            local_c = pfVar11[5] * param_3 * fVar16 * local_8;
            local_8 = local_8 * fVar16 * param_3 * pfVar11[6];
            local_1c = gDraft_70ad60__DAT_00c0fd50 * local_10;
            local_18 = local_c * gDraft_70ad60__DAT_00c0fd50;
            local_14 = gDraft_70ad60__DAT_00c0fd50 * local_8;
            ((CPhysical*)((intptr_t)this))->ApplyTurnForce(DraftVec_70ad60(local_1c, local_18, local_14), DraftVec_70ad60(local_58, local_54, local_50));
    }
    local_3c = 0.0;
    local_38 = 0.0;
    local_34 = 0.0;
    fVar19 = (double)DraftCall_70ad60_854b20();
    local_64 = (float)fVar19;
    fVar19 = (double)DraftCall_70ad60_854b20();
    local_60 = (float)fVar19;
    fVar19 = (double)DraftCall_70ad60_854b20();
    local_5c = (float)fVar19;
    pfVar11 = (float*)(((int)(intptr_t)param_1) + 0x50);
    Multiply3x3_VM((CVector*)(&local_80), (CVector*)(pfVar11), (CMatrix*)(*(unsigned int*)(((int)(intptr_t)param_1) + 0x14)));
    param_6 = 1.0;
    if (((param_2 == 3) || (param_2 == 4)) || (param_2 == 5)) {
        fVar19 = (double)__CIsqrt();
        fVar19 = (double)(float)fVar19 + (double)(float)fVar19;
    } else if (param_2 == 1) {
        fVar19 = (double)((CVector*)local_74)->Magnitude();
        fVar19 = fVar19 * (double)gDraft_70ad60__DAT_008a1d58;
    } else {
        if ((param_2 != 6) && (param_2 != 8)) goto LAB_00714c95;
        fVar19 = (double)((CVector*)local_74)->Magnitude();
        fVar19 = fVar19 + (double)gDraft_70ad60__DAT_008a1dc0;
    }
    param_6 = (float)fVar19;
LAB_00714c95:
    iVar15 = *(int*)(((int)(intptr_t)param_1) + 0x388);
    if (*(float*)(iVar15 + 0x4c) <= 0.0) {
        fVar19 = (double)DraftCall_70ad60_854b20();
        local_80 = (float)fVar19 * local_80;
    } else {
        fVar19 = (double)DraftCall_70ad60_854b20();
        local_3c = local_80 * (float)fVar19 - local_80;
    }
    if (*(float*)(iVar15 + 0x50) <= 0.0) {
        fVar19 = (double)DraftCall_70ad60_854b20();
        local_7c = (float)fVar19 * local_7c;
    } else {
        fVar19 = (double)DraftCall_70ad60_854b20();
        local_38 = local_7c * (float)fVar19 - local_7c;
    }
    if (*(float*)(iVar15 + 0x54) <= 0.0) {
        fVar19 = (double)DraftCall_70ad60_854b20();
        local_78 = (float)fVar19 * local_78;
    } else {
        fVar19 = (double)DraftCall_70ad60_854b20();
        local_34 = local_78 * (float)fVar19 - local_78;
    }
    pfVar14 = (float*)Multiply3x3_MV((CVector*)(local_98), (CMatrix*)(*(unsigned int*)(((int)(intptr_t)param_1) + 0x14)), (CVector*)(&local_80));
    *pfVar11 = *pfVar14;
    local_3c = param_6 * local_3c;
    *(float*)(((int)(intptr_t)param_1) + 0x54) = pfVar14[1];
    *(float*)(((int)(intptr_t)param_1) + 0x58) = pfVar14[2];
    local_38 = local_38 * param_6;
    local_34 = param_6 * local_34;
    if (local_3c != 0.0) {
        iVar15 = *(int*)(((int)(intptr_t)param_1) + 0x14);
        fVar16 = (float)gDraft_70ad60__DAT_008a1df8;
        local_1c = local_3c * *(float*)(iVar15 + 0x10) * fVar16;
        local_18 = *(float*)(iVar15 + 0x14) * fVar16 * local_3c;
        local_14 = local_3c * fVar16 * *(float*)(iVar15 + 0x18);
        local_50 = *(float*)(((int)(intptr_t)param_1) + 0x90);
        local_58 = local_50 * local_1c;
        local_54 = local_18 * local_50;
        local_50 = local_50 * local_14;
        local_10 = *(float*)(iVar15 + 0x20) + local_70;
        local_c = *(float*)(iVar15 + 0x24) + local_6c;
        local_8 = *(float*)(iVar15 + 0x28) + local_68;
        ((CPhysical*)((intptr_t)this))->ApplyTurnForce(DraftVec_70ad60(local_58, local_54, local_50), DraftVec_70ad60(local_10, local_c, local_8));
    }
    if (local_38 != 0.0) {
        pfVar14 = *(float**)(((int)(intptr_t)param_1) + 0x14);
        fVar16 = (float)gDraft_70ad60__DAT_008a1df8;
        local_1c = local_38 * pfVar14[8] * fVar16;
        local_18 = pfVar14[9] * fVar16 * local_38;
        local_14 = local_38 * fVar16 * pfVar14[10];
        local_50 = *(float*)(((int)(intptr_t)param_1) + 0x90);
        local_58 = local_50 * local_1c;
        local_54 = local_18 * local_50;
        local_50 = local_50 * local_14;
        local_10 = *pfVar14 + local_70;
        local_c = pfVar14[1] + local_6c;
        local_8 = pfVar14[2] + local_68;
        ((CPhysical*)((intptr_t)this))->ApplyTurnForce(DraftVec_70ad60(local_58, local_54, local_50), DraftVec_70ad60(local_10, local_c, local_8));
    }
    if (local_34 != 0.0) {
        pfVar14 = *(float**)(((int)(intptr_t)param_1) + 0x14);
        fVar16 = (float)gDraft_70ad60__DAT_008a1df8;
        local_1c = local_34 * *pfVar14 * fVar16;
        local_18 = pfVar14[1] * fVar16 * local_34;
        local_14 = local_34 * fVar16 * pfVar14[2];
        local_50 = *(float*)(((int)(intptr_t)param_1) + 0x90);
        local_58 = local_50 * local_1c;
        local_54 = local_18 * local_50;
        local_50 = local_50 * local_14;
        local_10 = pfVar14[4] + local_70;
        local_c = pfVar14[5] + local_6c;
        local_8 = pfVar14[6] + local_68;
        ((CPhysical*)((intptr_t)this))->ApplyTurnForce(DraftVec_70ad60(local_58, local_54, local_50), DraftVec_70ad60(local_10, local_c, local_8));
    }
    pfVar14 = local_74;
    if (gDraft_70ad60__DAT_008b9044 < local_74[1] * local_74[1] + *local_74 * *local_74 + local_74[2] * local_74[2]) {
        local_8 = (float)gDraft_70ad60__DAT_008a22b0;
        local_10 = *local_74 * local_8;
        local_c = local_74[1] * local_8;
        local_8 = local_8 * local_74[2];
        fVar19 = (double)__CIsqrt();
        local_14 = 1.0 / (float)fVar19;
        local_1c = local_14 * local_10;
        *pfVar14 = local_1c;
        local_18 = local_c * local_14;
        pfVar14[1] = local_18;
        local_14 = local_14 * local_8;
        pfVar14[2] = local_14;
    }
    if (*(float*)(((int)(intptr_t)param_1) + 0x58) * *(float*)(((int)(intptr_t)param_1) + 0x58) +
            *pfVar11 * *pfVar11 + *(float*)(((int)(intptr_t)param_1) + 0x54) * *(float*)(((int)(intptr_t)param_1) + 0x54) <=
        gDraft_70ad60__DAT_008a2004) {
        return;
    }
    local_84 = (float)gDraft_70ad60__DAT_008a1fc0;
    local_8c = *pfVar11 * local_84;
    local_88 = *(float*)(((int)(intptr_t)param_1) + 0x54) * local_84;
    local_84 = local_84 * *(float*)(((int)(intptr_t)param_1) + 0x58);
    fVar19 = (double)__CIsqrt();
    pfVar14 = (float*)DivideVector((CVector*)(local_98), (CVector*)(&local_8c), (float)fVar19);
    *pfVar11 = *pfVar14;
    *(float*)(((int)(intptr_t)param_1) + 0x54) = pfVar14[1];
    *(float*)(((int)(intptr_t)param_1) + 0x58) = pfVar14[2];
    return;
}

// 0x715180
unsigned int CDraft_70ad60::Func_715180(unsigned int* param_2, int param_3, float* param_4, float param_5, float param_6) {
    int param_1 = (intptr_t)this;
    void* ExceptionList = 0;
    int* piVar1;
    float fVar2;
    float fVar3;
    float fVar4;
    unsigned int* puVar5;
    char cVar6;
    unsigned int* puVar7;
    float* pfVar8;
    int iVar9;
    float fVar10;
    float* pfVar11;
    unsigned int uVar12;
    float fVar13;
    int iVar14;
    double fVar15;
    unsigned char local_174[12];
    unsigned char local_168[56];
    unsigned char local_130[10];
    unsigned char local_126;
    float local_110;
    float local_10c;
    float local_108;
    float local_104;
    float local_100;
    unsigned int local_fc;
    float local_f8;
    float local_f4;
    float local_f0;
    float local_ec;
    float local_e8;
    float local_e4;
    float local_e0;
    float local_dc;
    unsigned int local_d8;
    float local_d4;
    float local_d0;
    float local_cc;
    unsigned int local_c8;
    unsigned int local_c4;
    unsigned int local_c0;
    float local_bc;
    float local_b8;
    float local_b4;
    float local_b0;
    float local_ac;
    float local_a8;
    float local_a4;
    float local_a0;
    float local_9c;
    unsigned int local_98;
    float local_94;
    float local_90;
    float local_8c;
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
    unsigned int local_58;
    unsigned int local_54;
    unsigned int local_50;
    float local_4c;
    float local_48;
    float local_44;
    float local_40;
    float local_3c;
    float local_38;
    float local_34;
    int* local_30;
    float local_2c;
    unsigned int* local_28;
    float local_24;
    float local_20;
    float local_1c;
    float local_18;
    float local_14;
    void* local_10;
    unsigned char* puStack_c;
    unsigned int local_8;

    pfVar8 = param_4;
    local_8 = 0xffffffff;
    puStack_c = &gDraft_70ad60_LAB_00898a26;
    local_10 = ExceptionList;
    local_58 = 0;
    piVar1 = (int*)*param_2;
    local_54 = 0;
    local_50 = 0;
    switch ((*(unsigned short*)((char*)&(param_5) + 0))) {
        case 1:
            local_3c = *param_4;
            local_58 = gDraft_70ad60__DAT_008a23c4;
            local_38 = (float)param_4[1];
            local_34 = param_4[2];
            break;
        case 2:
            local_3c = param_4[4];
            local_54 = gDraft_70ad60__DAT_008a23c4;
            local_38 = (float)param_4[5];
            local_34 = param_4[6];
            break;
        case 3:
            local_3c = param_4[8];
            local_50 = gDraft_70ad60__DAT_008a23c4;
            local_38 = (float)param_4[9];
            local_34 = param_4[10];
            break;
        case 0xfffd:
            local_50 = gDraft_70ad60__DAT_008a2400;
            param_5 = -param_4[8];
            param_2 = draft_f2uip(-param_4[9]);
            local_34 = param_4[10];
            goto LAB_00715271;
        case 0xfffe:
            local_54 = gDraft_70ad60__DAT_008a2400;
            param_5 = -param_4[4];
            param_2 = draft_f2uip(-param_4[5]);
            local_34 = param_4[6];
            goto LAB_00715271;
        case 0xffff:
            local_58 = gDraft_70ad60__DAT_008a2400;
            param_5 = -*param_4;
            param_2 = draft_f2uip(-param_4[1]);
            local_34 = param_4[2];
        LAB_00715271:
            local_34 = -local_34;
            local_2c = param_5;
            local_28 = param_2;
            local_3c = param_5;
            local_38 = draft_p2f(param_2);
            local_30 = draft_f2ip(local_34);
            local_24 = local_34;
    }
    ExceptionList = &local_10;
    puVar7 = (unsigned int*)Multiply3x3_MV((CVector*)(&local_e0), (CMatrix*)(param_4), (CVector*)(&local_58));
    local_58 = *puVar7;
    local_54 = puVar7[1];
    local_50 = puVar7[2];
    local_4c = *(float*)(param_3 + 0x18);
    local_48 = *(float*)(param_3 + 0x1c);
    local_44 = *(float*)(param_3 + 0x20);
    pfVar8 = (float*)MultiplyMatrixWithVector((CVector*)(&local_e0), (CMatrix*)(pfVar8), (CVector*)(&local_4c));
    local_4c = *pfVar8;
    local_48 = pfVar8[1];
    local_44 = pfVar8[2];
    local_30 = piVar1;
    fVar13 = local_44;
    do {
        do {
            while (true) {
                do {
                    do {
                        do {
                            if (local_30 == (int*)0x0) {
                                ExceptionList = local_10;
                                return (unsigned int)fVar13 & 0xffffff00;
                            }
                            iVar14 = *local_30;
                            local_30 = (int*)local_30[1];
                        } while (((iVar14 == param_1) || ((*(unsigned char*)(iVar14 + 0x1c) & 1) == 0)) ||
                                 (fVar13 = (float)(unsigned int)*(unsigned short*)(iVar14 + 0x2c),
                                  *(unsigned short*)(iVar14 + 0x2c) == gDraft_70ad60_DAT_00c100c0));
                        *(unsigned short*)(iVar14 + 0x2c) = gDraft_70ad60_DAT_00c100c0;
                        if ((*(unsigned char*)(iVar14 + 0x36) & 7) == 3) {
                            iVar9 = (intptr_t)((CPedModelInfo*)gModelInfos_70f[*(short*)(iVar14 + 0x22)])->Func_4d11f0((void*)(intptr_t)(*(unsigned int*)(iVar14 + 0x18)));
                        } else {
                            iVar9 = (intptr_t)((CEntity*)iVar14)->GetColModel();
                        }
                        fVar13 = (float)(CONCAT31((int)((unsigned int)iVar9 >> 8), *(unsigned char*)(iVar14 + 0x36)) &
                                         0xffffff07);
                    } while (((SUB41(fVar13, 0) == '\x04') && (*(char*)(iVar14 + 0x13c) == '\x03')) ||
                             (iVar9 == 0));
                    if (*(int*)(iVar14 + 0x14) == 0) {
                        ((CPlaceable*)iVar14)->AllocateMatrix();
                        ((CSimpleTransform*)((int)(iVar14) + 4))->UpdateMatrix((CMatrix*)(*(unsigned int*)(iVar14 + 0x14)));
                    }
                    fVar10 = (float)ProcessColModels_417140((CMatrix*)(param_4), (char*)(param_3), (CMatrix*)(*(unsigned int*)(iVar14 + 0x14)), (char*)(iVar9), (char*)(&gDraft_70ad60_DAT_00c2e008), (char*)(0), (float*)(0), 0);
                    fVar13 = fVar10;
                    local_88 = fVar10;
                } while ((int)fVar10 < 1);
                if ((*(unsigned char*)(iVar14 + 0x36) & 7) != 3) break;
                pfVar8 = (float*)(*(int*)(iVar14 + 0x14) + 0x30);
                if (*(int*)(iVar14 + 0x14) == 0) {
                    pfVar8 = (float*)(iVar14 + 4);
                }
                pfVar11 = (float*)((CPlaceable*)((intptr_t)this))->GetPosition();
                param_5 = *pfVar11 - *pfVar8;
                local_68 = pfVar11[1] - pfVar8[1];
                local_6c = param_5;
                local_40 = local_68;
                ((CVector2D*)&local_6c)->Normalise();
                uVar12 = ((CPed*)iVar14)->GetDirectionQuadrant((float*)&local_6c);
                if (*(int*)(iVar14 + 0xfc) == 0) {
                    *(unsigned int*)(iVar14 + 0x46c) = *(unsigned int*)(iVar14 + 0x46c) & 0xfffffffe;
                    param_5 = local_6c * (float)gDraft_70ad60__PTR_008a53b8;
                    local_100 = (float)gDraft_70ad60__PTR_008a53b8 * local_68;
                    local_fc = gDraft_70ad60__DAT_008a2240;
                    local_104 = param_5;
                    local_40 = local_100;
                    ((CPhysical*)iVar14)->ApplyMoveForce(DraftVec_70ad60(param_5, local_100, gDraft_70ad60__DAT_008a2240));
                }
                {
                    CDamageCalc calc((CEntity*)(intptr_t)param_1, gDraft_70ad60__DAT_008a2444, 0x32, 3, false);                   // 0x4b4bf0
                    CEventDamage evd((CReferenced*)(intptr_t)param_1, gDraft_70ad60_DAT_00c0fd74, 0x32, 3, uVar12, false, false); // 0x4b5070
                    if (!evd.AffectsPed((void*)(intptr_t)iVar14)) {
                        ((CDamageResponse*)evd.response)->field_a = 1;
                    } else {
                        calc.Func_4bdb30((CEntity*)(intptr_t)iVar14, evd.response, true);
                    }
                    ((CEventGroup*)(*(int*)(iVar14 + 0x47c) + 0x68))->Add(&evd, false);
                }
                cVar6 = DraftCall_70ad60_54d750();
                if (cVar6 != '\0') {
                    local_e0 = local_6c * (float)gDraft_70ad60__DAT_008a1ef0;
                    local_dc = local_68 * (float)gDraft_70ad60__DAT_008a1ef0;
                    local_d8 = gDraft_70ad60__DAT_008a1efc;
                    if (*(int*)(iVar14 + 0x14) == 0) {
                        pfVar8 = (float*)(iVar14 + 4);
                    } else {
                        pfVar8 = (float*)(*(int*)(iVar14 + 0x14) + 0x30);
                    }
                    local_2c = *pfVar8 + local_6c * (float)gDraft_70ad60__DAT_008a1e18;
                    local_28 = draft_f2uip(local_68 * (float)gDraft_70ad60__DAT_008a1e18 + pfVar8[1]);
                    local_24 = pfVar8[2] + (float)gDraft_70ad60__DAT_008a23c8;
                    cVar6 = ((CEntity*)iVar14)->IsOnScreen();
                    if (cVar6 != '\0') {
                        ((CBranchBulkView_49f47b*)((intptr_t)&gFx))->Func_4a50a0((float*)(&local_2c), (float*)(&local_e0), 0x10, *(float*)(iVar14 + 300));
                    }
                }
                local_8 = local_8 & 0xffffff00;
                // the CEventDamage destructor (0x4b5190) already ran at the end of the evd scope
                local_8 = 0xffffffff;
                DraftCall_70ad60_4b4c20(); // empty EH funclet
            }
            fVar13 = 4.83448e-43;
        } while (*(short*)(iVar14 + 0x22) == 0x159);
        iVar9 = 0;
        param_2 = (unsigned int*)0x0;
        param_5 = (float)((unsigned int)param_5 & 0xffffff);
        local_98 = this->field_9c;
        local_40 = 0.0;
        this->field_9c = 0x3f800000;
        fVar2 = local_44;
        fVar3 = local_48;
        if (0 < (int)fVar10) {
            do {
                local_20 = (float)(&gDraft_70ad60_DAT_00c2e008)[iVar9 * 0xb];
                local_1c = (float)(&gDraft_70ad60_DAT_00c2e00c)[iVar9 * 0xb];
                local_f8 = local_20 - local_4c;
                local_18 = (float)(&gDraft_70ad60_DAT_00c2e010)[iVar9 * 0xb];
                local_f4 = local_1c - fVar3;
                local_f0 = local_18 - fVar2;
                fVar13 = local_34 * local_f0 + local_f8 * local_3c + (float)local_38 * local_f4;
                fVar4 = ABS(fVar13);
                local_14 = fVar4;
                local_78 = local_f8;
                local_74 = local_f4;
                local_70 = local_f0;
                if ((fVar4 <= gDraft_70ad60__DAT_0094ba2c + gDraft_70ad60__DAT_0094ba2c) ||
                    (local_14 = ABS((float)(&gDraft_70ad60_DAT_00c2e020)[iVar9 * 0xb] * local_f0 +
                                    local_f8 * (float)(&gDraft_70ad60_DAT_00c2e018)[iVar9 * 0xb] +
                                    (float)(&gDraft_70ad60_DAT_00c2e01c)[iVar9 * 0xb] * local_f4) *
                                (float)gDraft_70ad60__DAT_008a2248,
                     fVar4 <= local_14)) {
                    param_5 = (float)CONCAT13(1, (*(unsigned int*)((char*)&(param_5) + 0)));
                    local_b0 = local_3c * fVar13;
                    local_ac = (float)local_38 * fVar13;
                    local_a8 = fVar13 * local_34;
                    local_20 = local_20 - local_b0;
                    local_1c = local_1c - local_ac;
                    local_18 = local_18 - local_a8;
                    local_d4 = local_20 - local_4c;
                    local_d0 = local_1c - fVar3;
                    local_cc = local_18 - fVar2;
                    local_64 = local_d4;
                    local_60 = local_d0;
                    local_5c = local_cc;
                    pfVar8 = (float*)CrossProduct((CVector*)(local_174), (CVector*)(&local_58), (CVector*)(&local_64));
                    local_64 = *pfVar8;
                    local_110 = this->field_44 + local_64;
                    local_60 = pfVar8[1];
                    local_5c = pfVar8[2];
                    local_10c = this->field_48 + local_60;
                    local_108 = this->field_4c + local_5c;
                    fVar15 = (double)((CVector*)&local_110)->NormaliseAndMag();
                    local_14 = (float)(fVar15 * (double)gDraft_70ad60__DAT_008a1d60);
                    local_c8 = 0;
                    local_c4 = 0;
                    local_c0 = 0;
                    gFx.AddSparks((CVector*)&local_20, (CVector*)&local_110, local_14, 0x10, DraftVec_70ad60(0, 0, 0), 1, gDraft_70ad60__DAT_008a23c4, 1.0f);
                    if (this->field_590 == 0) {
                        if (*(float*)&((CAutomobile*)param_1)->m_wheelSpeed[1] <= gDraft_70ad60__DAT_008a240c) {
                            if ((gDraft_70ad60__DAT_008a3c44 <= *(float*)&((CAutomobile*)param_1)->m_wheelSpeed[1]) ||
                                (*(float*)&((CAutomobile*)param_1)->m_wheelSpeed[1] <= 0.0)) goto LAB_00715a8a;
                            fVar13 = *(float*)&((CAutomobile*)param_1)->m_wheelSpeed[1] * (float)gDraft_70ad60__DAT_008a1df8;
                        } else {
                            ((CDraftObj_70ad60*)((intptr_t)this))->DraftCall_70ad60_5547c0((void*)(iVar14), &gDraft_70ad60_DAT_00c2e008 + iVar9 * 0xb, &param_2);
                            local_ec = local_20 - local_4c;
                            local_e8 = local_1c - local_48;
                            local_e4 = local_18 - local_44;
                            local_14 = this->field_90 * (float)gDraft_70ad60__DAT_008bd958;
                            local_84 = local_14 * local_64;
                            local_80 = local_60 * local_14;
                            local_7c = local_14 * local_5c;
                            ((CPhysical*)((intptr_t)this))->ApplyTurnForce(DraftVec_70ad60(local_84, local_80, local_7c), DraftVec_70ad60(local_ec, local_e8, local_e4));
                            fVar13 = gDraft_70ad60__DAT_008a240c;
                        }
                        *(float*)&((CAutomobile*)param_1)->m_wheelSpeed[1] = fVar13;
                    }
                LAB_00715a8a:
                    puVar7 = draft_f2uip(
                        ((this->field_8c * (float)gDraft_70ad60__DAT_008a2228) / (float)gDraft_70ad60__DAT_008a32b0));
                    puVar5 = param_2;
                    if (draft_p2f(param_2) < draft_p2f(puVar7)) {
                        puVar5 = puVar7;
                    }
                    local_14 = draft_p2f(puVar5) * param_6;
                    ((CPhysical*)((intptr_t)this))->RecordCollision(local_14, (CEntity*)(iVar14), &gDraft_70ad60_DAT_00c2e008 + iVar9 * 0xb, 1.0f);
                    fVar10 = local_88;
                    fVar2 = local_44;
                    fVar3 = local_48;
                }
                local_40 = (float)((int)local_40 + 1);
                iVar9 = (int)SUB42(local_40, 0);
            } while (iVar9 < (int)fVar10);
            fVar13 = local_40;
            if ((((*(unsigned char*)((char*)&(param_5) + 3)) != '\0') && ((*(unsigned char*)(iVar14 + 0x36) & 7) != 3)) &&
                (((unsigned int)gDraft_70ad60_DAT_00cb92ec < (unsigned int)gDraft_70ad60_DAT_00c0fd74 ||
                  (fVar13 = (float)((int)gDraft_70ad60_DAT_00cb92ec + -2000), (unsigned int)gDraft_70ad60_DAT_00c0fd74 < (unsigned int)fVar13)))) {
                if (this->field_36 >> 3 == 0) {
                    pfVar8 = (float*)((CCamera*)&gWheelEffectsCamera_718)->Func_517570();
                    local_94 = local_20 - *pfVar8;
                    local_90 = local_1c - pfVar8[1];
                    local_8c = local_18 - pfVar8[2];
                    local_20 = local_94;
                    local_1c = local_90;
                    local_18 = local_8c;
                    ((CVector*)&local_20)->Normalise();
                    local_9c = (float)gDraft_70ad60__DAT_008a1de8;
                    local_a4 = local_20 * local_9c;
                    local_a0 = local_1c * local_9c;
                    local_9c = local_9c * local_18;
                    pfVar8 = (float*)((CCamera*)&gWheelEffectsCamera_718)->Func_517570();
                    local_bc = local_a4 + *pfVar8;
                    local_b8 = pfVar8[1] + local_a0;
                    local_b4 = pfVar8[2] + local_9c;
                    local_20 = local_bc;
                    local_1c = local_b8;
                    local_18 = local_b4;
                LAB_00715afb:
                    gAudioWheelEffects_718.ReportCollision((CEntity*)param_1, (CEntity*)iVar14, 0x40, 0x3f, &local_20, 0, gDraft_70ad60__DAT_008a240c, 1.0f, false, false);
                } else if (this->field_36 >> 3 == 8) goto LAB_00715afb;
                fVar13 = gDraft_70ad60_DAT_00c0fd74;
                iVar14 = RandomRange(gDraft_70ad60_DAT_0094ba30, gDraft_70ad60_DAT_0094ba34);
                fVar13 = (float)(iVar14 + (int)fVar13);
                gDraft_70ad60_DAT_00cb92ec = fVar13;
            }
        }
        this->field_9c = local_98;
    } while (true);
}

struct CMatrixZeroed_715b : CMatrix {
    CMatrixZeroed_715b() {
        m_attached = 0;
        m_ownsAttached = 0;
    }
};

// thiscall (ecx is the vehicle, unused here), 4 stack arguments, ret 0x10: the callers load ecx
struct CVehFrameRot_715b {
    void DraftFunc_70ad60_715b80(int frame, int axis, float angle, char keepPos);
};

// 0x715b80
void CVehFrameRot_715b::DraftFunc_70ad60_715b80(int frame, int axis, float angle, char keepPos) {
    if (frame != 0) {
        CVector old;
        CMatrixZeroed_715b m;
        m.Attach((float*)(frame + 0x10), false);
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
            else if (axis == 1) m.Func_5b14e0(angle);
            else if (axis == 0) m.Func_5b13f0(angle);
        }
        m.pos.x += old.x;
        m.pos.y += old.y;
        m.pos.z += old.z;
        m.UpdateRW();
    }
}

// 0x715e30
void CVehicle::ProcessBoatControl(void* flyingHandling, float* param_3, bool param_4, bool param_5) {
    int param_2 = (intptr_t)flyingHandling;
    int param_1 = (intptr_t)this;
    void* ExceptionList = 0;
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
    int iVar12;
    float* pfVar13;
    float* pfVar14;
    double fVar15;
    float fVar16;
    float fVar17;
    float fVar18;
    unsigned char local_e0[12];
    unsigned char local_d4[56];
    unsigned char local_9c[10];
    unsigned char local_92;
    unsigned char local_88[12];
    float local_7c;
    unsigned int local_78;
    float local_74;
    float local_70;
    float local_6c;
    float local_68;
    float local_64;
    float local_60;
    float local_5c;
    int local_58;
    float local_54;
    float local_50;
    float local_4c;
    float local_48;
    float local_44;
    float local_40;
    unsigned long long local_3c;
    float local_34;
    float local_30;
    unsigned char local_29;
    float local_28;
    float local_24;
    float local_20;
    float local_1c;
    float local_18;
    float local_14;
    void* local_10;
    unsigned char* puStack_c;
    unsigned int local_8;

    local_8 = 0xffffffff;
    puStack_c = &gDraft_70ad60_LAB_00898a86;
    local_10 = ExceptionList;
    local_74 = 0.0;
    local_70 = 0.0;
    local_6c = 0.0;
    local_64 = 0.0;
    local_60 = 0.0;
    local_5c = 0.0;
    CPad* pad = 0; // [ebp-0x74]: the driver's pad when the driver is the player (the draft dropped it)
    local_58 = 0;
    if (this->m_nVehicleSubType == 5) {
        local_58 = param_1;
    }
    ExceptionList = &local_10;
    cVar9 = ((CDraftObj_70ad60*)((intptr_t)&gDraftObj_cac938))->DraftCall_70ad60_6f7440((void*)param_1, (*(float*)&this->m_buoyancyConstant), (CVector*)&local_74, (CVector*)&local_64, param_4);
    fVar2 = gDraft_70ad60__DAT_008b58b4;
    dVar8 = gDraft_70ad60__DAT_008a25a8;
    if (cVar9 == '\0') {
        this->m_physicalFlags = this->m_physicalFlags & 0xfffffeff;
        local_29 = 0;
        goto LAB_007172e2;
    }
    if (local_5c <=
        this->m_mass * (float)gDraft_70ad60__DAT_008a1d10 * (float)gDraft_70ad60__DAT_008ae520 * gDraft_70ad60__DAT_00c0fd50) {
        this->m_physicalFlags = this->m_physicalFlags & 0xfffffeff;
        local_29 = 0;
    LAB_00716032:
        this->m_vehicleFlagBytes[3] = this->m_vehicleFlagBytes[3] & 0xbf;
    } else {
        this->m_physicalFlags = this->m_physicalFlags | 0x100;
        local_29 = 1;
        if (((fVar2 <= *(float*)((*(int*)&this->m_matrix) + 0x28)) ||
             (local_30 = ABS(this->m_vecMoveSpeed.x), dVar8 <= (double)local_30)) ||
            (local_30 = ABS(this->m_vecMoveSpeed.y), dVar8 <= (double)local_30)) goto LAB_00716032;
        this->m_vehicleFlagBytes[3] = this->m_vehicleFlagBytes[3] | 0x40;
        if ((*(int*)&this->m_driver) != 0) {
            puVar1 = (unsigned int*)((*(int*)&this->m_driver) + 0x40);
            *puVar1 = *puVar1 | 0x8000000;
            cVar9 = ((CPed*)(*(int*)&this->m_driver))->IsPlayer();
            if (cVar9 == '\0') {
                {
                    CDamageCalc calc((CEntity*)(intptr_t)param_1, gDraft_70ad60__DAT_00c0fd50, 0x35, 3, false);             // 0x4b4bf0
                    CEventDamage evd((CReferenced*)(intptr_t)param_1, gDraft_70ad60_DAT_00c0fd74, 0x35, 3, 0, false, true); // 0x4b5070
                    if (!evd.AffectsPed((void*)(intptr_t)(*(unsigned int*)&this->m_driver))) {
                        ((CDamageResponse*)evd.response)->field_a = 1;
                    } else {
                        calc.Func_4bdb30((CEntity*)(intptr_t)(*(unsigned int*)&this->m_driver), evd.response, true);
                    }
                    ((CEventGroup*)(*(int*)((*(int*)&this->m_driver) + 0x47c) + 0x68))->Add(&evd, false);
                }
            } else {
                ((CPlayerPed_627_70d*)((*(int*)&this->m_driver)))->Func_627620(1, 1.0f);
            }
        }
    }
    fVar3 = local_70;
    fVar2 = local_74;
    local_68 = gDraft_70ad60__DAT_00cac9f4;
    local_20 = local_6c;
    fVar16 = local_64;
    fVar17 = local_60;
    fVar18 = local_5c;
    if (((this->m_modelIndex == 0x1cc) &&
         (*(float*)((*(int*)&this->m_matrix) + 0x28) < gDraft_70ad60__DAT_008bd758)) &&
        ((local_30 = ABS(this->m_vecMoveSpeed.x), (double)local_30 < gDraft_70ad60__DAT_008a1fc0 &&
                                                      (local_30 = ABS(this->m_vecMoveSpeed.y), (double)local_30 < gDraft_70ad60__DAT_008a1fc0)))) {
        local_14 = (float)gDraft_70ad60__DAT_008a1cf0;
        local_1c = local_64 * local_14;
        local_18 = local_60 * local_14;
        local_14 = local_14 * local_5c;
        fVar16 = local_1c;
        fVar17 = local_18;
        fVar18 = local_14;
    }
    ((CPhysical*)((intptr_t)this))->ApplyMoveForce(DraftVec_70ad60(fVar16, fVar17, fVar18));
    fVar16 = (float)gDraft_70ad60__DAT_008a2238;
    if ((char)param_4 != '\0') {
        local_1c = local_64 * fVar16;
        local_18 = local_60 * fVar16;
        local_14 = fVar16 * local_5c;
        ((CPhysical*)((intptr_t)this))->ApplyTurnForce(DraftVec_70ad60(local_1c, local_18, local_14), DraftVec_70ad60(fVar2, fVar3, local_20));
        fVar16 = (float)gDraft_70ad60__DAT_008a2238;
    }
    if ((this->m_modelIndex == 0x1cc) &&
        ((this->m_f2ndSteerAngle != 0.0 ||
          (((*(float*)((*(int*)&this->m_matrix) + 0x18) < gDraft_70ad60__DAT_008bd758 &&
             (gDraft_70ad60__DAT_008bd758 < *(float*)((*(int*)&this->m_matrix) + 0x28))) &&
            ((this->m_moveSpeed[2] < gDraft_70ad60__DAT_008bd75c &&
              ((gDraft_70ad60__DAT_00c0fd50 * this->m_mass * (float)gDraft_70ad60__DAT_008a1ef0 * (float)gDraft_70ad60__DAT_008ae520 <
                    local_5c &&
                (local_30 = gDraft_70ad60__DAT_00c0fd50 * (float)gDraft_70ad60__DAT_008ae520 * this->m_mass * fVar16,
                 local_5c < local_30)))))))))) {
        iVar12 = (*(int*)&this->m_matrix);
        local_30 = *(float*)(iVar12 + 0x18) * (float)gDraft_70ad60__DAT_008bd960 * local_5c *
                   this->m_turnMass * gDraft_70ad60__DAT_00c0fd50;
        local_1c = local_30 * *(float*)(iVar12 + 0x10);
        local_18 = *(float*)(iVar12 + 0x14) * local_30;
        local_14 = local_30 * *(float*)(iVar12 + 0x18);
        ((CPhysical*)((intptr_t)this))->ApplyTurnForce(DraftVec_70ad60(local_1c, local_18, local_14), DraftVec_70ad60(*(float*)(iVar12 + 0x20), *(float*)(iVar12 + 0x24), *(float*)(iVar12 + 0x28)));
        iVar12 = (*(int*)&this->m_matrix);
        local_29 = 0;
        local_30 = (this->m_moveSpeed[2] * *(float*)(iVar12 + 0x18) +
                    *(float*)(iVar12 + 0x10) * this->m_moveSpeed[0] +
                    this->m_moveSpeed[1] * *(float*)(iVar12 + 0x14)) *
                   (float)gDraft_70ad60__DAT_008a22f0 *
                   this->m_mass;
        local_1c = local_30 * *(float*)(iVar12 + 0x10);
        local_18 = *(float*)(iVar12 + 0x14) * local_30;
        local_14 = local_30 * *(float*)(iVar12 + 0x18);
        ((CPhysical*)((intptr_t)this))->ApplyMoveForce(DraftVec_70ad60(local_1c, local_18, local_14));
        fVar2 = (float)gDraft_70ad60_DAT_00c0fd74;
        if (this->m_f2ndSteerAngle == 0.0) {
            if (gDraft_70ad60_DAT_00c0fd74 < 0) {
                fVar2 = fVar2 + gDraft_70ad60__DAT_008a1ef8;
            }
            this->m_f2ndSteerAngle = fVar2 + (float)gDraft_70ad60__DAT_008a2428;
        } else {
            if (gDraft_70ad60_DAT_00c0fd74 < 0) {
                fVar2 = fVar2 + gDraft_70ad60__DAT_008a1ef8;
            }
            if (this->m_f2ndSteerAngle < fVar2) {
                (*(unsigned int*)&this->m_f2ndSteerAngle) = 0;
            }
        }
    }
    if (((param_5 == '\0') && (local_29 != 0)) &&
        (iVar12 = (*(int*)&this->m_matrix), 0.0 < *(float*)(iVar12 + 0x28))) {
        local_30 = this->m_moveSpeed[1] * this->m_moveSpeed[1] +
                   this->m_moveSpeed[0] * this->m_moveSpeed[0] +
                   this->m_moveSpeed[2] * this->m_moveSpeed[2];
        fVar2 = gDraft_70ad60__DAT_00c0fd50 * *(float*)(param_2 + 0x10) * local_5c * local_30 * (float)gDraft_70ad60__DAT_008a1dd0;
        if (this->m_modelIndex == 0x1cc) {
            local_34 = (this->m_gasPedal + (float)gDraft_70ad60__DAT_008a1dc0) * fVar2;
        } else {
            local_34 = 0.0;
            if ((float)gDraft_70ad60__DAT_008a1e28 < this->m_gasPedal) {
                local_34 = this->m_gasPedal * fVar2;
            }
        }
        fVar2 = *(float*)(param_2 + 0x14) * (float)gDraft_70ad60__DAT_008ae520 * this->m_mass *
                gDraft_70ad60__DAT_00c0fd50;
        if (fVar2 < local_34) {
            local_34 = fVar2;
        }
        fVar2 = *(float*)(iVar12 + 0x20) * local_34;
        fVar3 = *(float*)(iVar12 + 0x24) * local_34;
        local_14 = local_34 * *(float*)(iVar12 + 0x28);
        local_1c = fVar2;
        local_18 = fVar3;
        ((CPhysical*)((intptr_t)this))->ApplyMoveForce(DraftVec_70ad60(fVar2, fVar3, local_14));
        iVar12 = (*(int*)&this->m_matrix);
        local_30 = *(float*)(param_2 + 0x18);
        local_50 = local_30 * *(float*)(iVar12 + 0x10);
        local_4c = *(float*)(iVar12 + 0x14) * local_30;
        local_48 = local_30 * *(float*)(iVar12 + 0x18);
        local_40 = local_74 - local_50;
        local_3c = (double)CONCAT44(local_6c - local_48, local_70 - local_4c);
        ((CPhysical*)((intptr_t)this))->ApplyTurnForce(DraftVec_70ad60(fVar2, fVar3, local_14), DraftVec_70ad60(local_40, local_70 - local_4c, local_6c - local_48));
    }
    local_78 = 0;
    if ((((this->m_typeStatus & 0xf8) == 0) && ((*(int*)&this->m_driver) != 0)) &&
        (cVar9 = ((CPed*)(*(int*)&this->m_driver))->IsPlayer(), cVar9 != '\0')) {
        local_78 = (intptr_t)((CPed*)(*(int*)&this->m_driver))->GetPad();
    }
    iVar12 = (*(int*)&this->m_matrix);
    local_34 = 1.0;
    if (gDraft_70ad60__DAT_008b58b4 < *(float*)(iVar12 + 0x28)) {
        local_30 = ABS(this->m_gasPedal);
        if (local_30 <= (float)gDraft_70ad60__DAT_008a1e28) {
            local_30 = this->m_moveSpeed[0] * this->m_moveSpeed[0] +
                       this->m_moveSpeed[1] * this->m_moveSpeed[1];
            fVar15 = (double)__CIsqrt();
            local_34 = (float)fVar15;
            local_30 = local_34;
            if (local_34 <= gDraft_70ad60__DAT_008a1efc) goto LAB_00716d69;
        }
        if (((local_58 != 0) && (local_29 != 0)) && ((float)gDraft_70ad60__DAT_008a25a8 < local_34)) {
            puVar11 = (unsigned int*)(iVar12 + 0x30);
            if (iVar12 == 0) {
                puVar11 = (unsigned int*)(param_1 + 4);
            }
            CVector pos6f3640 = *(CVector*)puVar11; // the original copies it before 0x545010 too
            (intptr_t)((CEntity*)((intptr_t)this))->GetColModel();
            ((CDraftObj_70ad60*)local_58)->DraftCall_70ad60_6f3640(pos6f3640); // on [ebp-0x54] (= local_58, the object itself when +0x594 == 5)
        }
        if ((this->m_typeStatus & 0xf8) == 0 && this->m_driver != 0 && this->m_driver->IsPlayer())
            pad = this->m_driver->GetPad();
        local_44 = 1.0;
        if ((this->m_typeStatus & 0xf8) == 0) {
            iVar12 = (*(int*)&this->m_matrix);
            local_44 = (this->m_moveSpeed[2] * *(float*)(iVar12 + 0x18) +
                        *(float*)(iVar12 + 0x10) * this->m_moveSpeed[0] +
                        this->m_moveSpeed[1] * *(float*)(iVar12 + 0x14)) *
                       *(float*)((*(int*)&this->m_pHandlingData) + 0xa8);
            sVar10 = pad->Func_550a50();
            if (sVar10 != 0) {
                local_44 = local_44 * (float)gDraft_70ad60__DAT_008a1dd0;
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
        iVar12 = (intptr_t)((CEntity*)((intptr_t)this))->GetColModel();
        local_50 = 0.0;
        local_4c = *(float*)(param_2 + 4) * *(float*)(iVar12 + 4);
        local_48 = *(float*)(param_2 + 8) * *(float*)(iVar12 + 8);
        pfVar13 = (float*)Multiply3x3_MV((CVector*)(&local_28), (CMatrix*)((*(unsigned int*)&this->m_matrix)), (CVector*)(&local_50));
        local_50 = *pfVar13;
        local_4c = pfVar13[1];
        local_48 = pfVar13[2];
        if ((*(int*)&this->m_matrix) == 0) {
            pfVar13 = (float*)(param_1 + 4);
        } else {
            pfVar13 = (float*)((*(int*)&this->m_matrix) + 0x30);
        }
        local_1c = local_50 + *pfVar13;
        local_18 = pfVar13[1] + local_4c;
        local_14 = pfVar13[2] + local_48;
        fVar15 = (double)sin((float)(-this->m_steerAngle * local_44));
        local_30 = (float)fVar15;
        fVar15 = (double)DraftCall_70ad60_854350();
        local_3c = (double)CONCAT44((float)fVar15, (unsigned int)local_3c);
        GetWaterLevel(local_1c, local_18, local_14, (float*)(&local_34), 1, (CVector*)0);
        if (local_34 <= local_14 - (float)gDraft_70ad60__DAT_008a1dd0) {
            if (local_58 != 0) {
                *(unsigned char*)(local_58 + 0x5ac) = *(unsigned char*)(local_58 + 0x5ac) & 0xfd;
            }
        } else {
            fVar2 = (local_34 - local_14) + (float)gDraft_70ad60__DAT_008a1dd0;
            local_34 = 1.0;
            if (fVar2 <= 1.0) {
                local_34 = fVar2 * fVar2;
            }
            if (local_58 != 0) {
                *(unsigned char*)(local_58 + 0x5ac) = *(unsigned char*)(local_58 + 0x5ac) | 2;
            }
            local_54 = ABS(this->m_gasPedal);
            if ((local_54 <= gDraft_70ad60__DAT_008a1efc) || (this->m_modelIndex == 0x1cc)) {
                bVar7 = true;
            } else {
                bVar7 = local_54 < gDraft_70ad60__DAT_008a1e20;
                local_7c = this->m_steerAngle;
                if (this->m_steerAngle < 0.0) {
                    local_7c = -local_7c;
                }
                local_54 = -local_30;
                local_24 = (float)(*(unsigned int*)((char*)&(local_3c) + 4));
                local_20 = local_7c * (float)gDraft_70ad60__DAT_008a1df8;
                local_28 = local_54;
                pfVar13 = (float*)Multiply3x3_MV((CVector*)(local_88), (CMatrix*)((*(unsigned int*)&this->m_matrix)), (CVector*)(&local_28));
                fVar2 = this->m_gasPedal;
                fVar16 = (float)gDraft_70ad60__DAT_008a1bc8;
                fVar3 = *(float*)((*(int*)&this->m_pHandlingData) + 0x7c);
                local_14 = this->m_mass;
                local_40 = local_14 * fVar3 * fVar2 * local_34 * *pfVar13 * fVar16;
                local_18 = local_14 * fVar3 * fVar2 * pfVar13[1] * local_34 * fVar16;
                local_14 = local_14 * fVar3 * fVar16 * fVar2 * local_34 * pfVar13[2];
                local_3c = (double)CONCAT44(local_14, local_18);
                if ((float)gDraft_70ad60__DAT_008a1fc0 < local_14) {
                    local_14 = (float)gDraft_70ad60__DAT_008a1fc0 +
                               ((float)gDraft_70ad60__DAT_008a1f50 - local_14) * ((float)gDraft_70ad60__DAT_008a1f50 - local_14);
                }
                local_1c = local_40;
                if (param_5 == '\0') {
                    local_28 = gDraft_70ad60__DAT_00c0fd50 * local_40;
                    local_24 = local_18 * gDraft_70ad60__DAT_00c0fd50;
                    local_20 = gDraft_70ad60__DAT_00c0fd50 * local_14;
                    ((CPhysical*)((intptr_t)this))->ApplyMoveForce(DraftVec_70ad60(local_28, local_24, local_20));
                    fVar2 = *(float*)(param_2 + 0xc);
                    iVar12 = (*(int*)&this->m_matrix);
                    local_40 = local_50 - fVar2 * *(float*)(iVar12 + 0x20);
                    fVar3 = local_4c - *(float*)(iVar12 + 0x24) * fVar2;
                    fVar2 = local_48 - fVar2 * *(float*)(iVar12 + 0x28);
                    local_3c = (double)CONCAT44(fVar2, fVar3);
                    local_28 = gDraft_70ad60__DAT_00c0fd50 * local_1c;
                    local_24 = local_18 * gDraft_70ad60__DAT_00c0fd50;
                    local_20 = gDraft_70ad60__DAT_00c0fd50 * local_14;
                    ((CPhysical*)((intptr_t)this))->ApplyTurnForce(DraftVec_70ad60(local_28, local_24, local_20), DraftVec_70ad60(local_40, fVar3, fVar2));
                    pfVar13 = (*(float**)&this->m_matrix);
                    fVar15 = (double)DotProduct(*(CVector*)(pfVar13), *(CVector*)(&local_1c));
                    local_20 = -(float)(fVar15 * (double)*(float*)((*(int*)&this->m_pHandlingData) + 0x28));
                    local_3c = (double)CONCAT44(local_20, (unsigned int)local_3c);
                    local_28 = local_20 * *pfVar13;
                    local_24 = pfVar13[1] * local_20;
                    local_20 = local_20 * pfVar13[2];
                    local_1c = gDraft_70ad60__DAT_00c0fd50 * local_28;
                    local_18 = local_24 * gDraft_70ad60__DAT_00c0fd50;
                    local_14 = gDraft_70ad60__DAT_00c0fd50 * local_20;
                    ((CPhysical*)((intptr_t)this))->ApplyTurnForce(DraftVec_70ad60(local_1c, local_18, local_14), DraftVec_70ad60(pfVar13[8], pfVar13[9], pfVar13[10]));
                } else {
                    if (this->m_gasPedal < 0.0) {
                        local_1c = local_40 * (float)gDraft_70ad60__DAT_008a1f28;
                        local_18 = (float)gDraft_70ad60__DAT_008a1f28 * local_18;
                    }
                    if (local_14 < 0.0) {
                        local_14 = 0.0;
                    }
                    local_28 = gDraft_70ad60__DAT_00c0fd50 * local_1c;
                    local_24 = local_18 * gDraft_70ad60__DAT_00c0fd50;
                    local_20 = gDraft_70ad60__DAT_00c0fd50 * local_14;
                    ((CPhysical*)((intptr_t)this))->ApplyMoveForce(DraftVec_70ad60(local_28, local_24, local_20));
                }
                if ((0.0 < this->m_gasPedal) && ((this->m_typeStatus & 0xf8) == 0)) {
                    iVar12 = (intptr_t)((CEntity*)((intptr_t)this))->GetColModel();
                    local_24 = *(float*)(iVar12 + 4);
                    local_28 = 0.0;
                    local_20 = 0.0;
                    Multiply3x3_MV((CVector*)(local_88), (CMatrix*)((*(unsigned int*)&this->m_matrix)), (CVector*)(&local_28));
                }
            }
            if ((param_5 == '\0') && (bVar7)) {
                iVar12 = (*(int*)&this->m_matrix);
                fVar15 = (double)DotProduct((*(CVector*)&this->m_moveSpeed), *(CVector*)(iVar12 + 0x10));
                local_24 = (float)(fVar15 * (double)*(float*)((*(int*)&this->m_pHandlingData) + 0xa4));
                fVar2 = this->m_turnMass * (float)gDraft_70ad60__DAT_008a1ef0;
                if (fVar2 < local_24) {
                    local_24 = fVar2;
                }
                if (gDraft_70ad60__DAT_008a1efc < ABS(this->m_gasPedal)) {
                    fVar2 = (float)gDraft_70ad60__DAT_008b1508 - ABS(this->m_gasPedal);
                    if ((this->m_typeStatus & 0xf8) == 0) {
                        local_24 = fVar2 * (float)gDraft_70ad60__DAT_008ae628 * local_24;
                    } else {
                        local_24 = fVar2 * (float)gDraft_70ad60__DAT_008a1f28 * local_24;
                    }
                }
                if ((0.0 <= this->m_gasPedal) || (local_24 <= 0.0)) {
                    if ((0.0 < this->m_gasPedal) && (local_24 < 0.0)) {
                        local_24 = local_24 * (float)gDraft_70ad60__DAT_008a1df8;
                    }
                } else {
                    local_24 = local_24 * (float)gDraft_70ad60__DAT_008a1df8;
                }
                local_54 = -local_30;
                local_28 = local_54 * local_24;
                local_3c = (double)local_28;
                local_24 = local_24 * (float)gDraft_70ad60__DAT_008a1dd8;
                local_20 = local_24;
                pfVar13 = (float*)Multiply3x3_MV((CVector*)(local_88), (CMatrix*)(iVar12), (CVector*)(&local_28));
                local_1c = local_34 * *pfVar13;
                local_18 = pfVar13[1] * local_34;
                local_14 = local_34 * pfVar13[2];
                local_28 = gDraft_70ad60__DAT_00c0fd50 * local_1c;
                local_24 = local_18 * gDraft_70ad60__DAT_00c0fd50;
                local_20 = gDraft_70ad60__DAT_00c0fd50 * local_14;
                ((CPhysical*)((intptr_t)this))->ApplyMoveForce(DraftVec_70ad60(local_28, local_24, local_20));
                local_28 = gDraft_70ad60__DAT_00c0fd50 * local_1c;
                local_24 = local_18 * gDraft_70ad60__DAT_00c0fd50;
                local_20 = gDraft_70ad60__DAT_00c0fd50 * local_14;
                ((CPhysical*)((intptr_t)this))->ApplyTurnForce(DraftVec_70ad60(local_28, local_24, local_20), DraftVec_70ad60(local_50, local_4c, local_48));
                fVar2 = gDraft_70ad60__DAT_00c0fd50;
                if (gDraft_70ad60__DAT_00c0fd50 < (float)gDraft_70ad60__DAT_008a1ef0) {
                    fVar2 = gDraft_70ad60__DAT_008a1efc;
                }
                pfVar13 = (*(float**)&this->m_matrix);
                local_34 = (float)((((double)local_3c * (double)gDraft_70ad60__DAT_008a30c0) / (double)local_44) *
                                   (double)fVar2);
                local_28 = local_34 * *pfVar13;
                local_24 = pfVar13[1] * local_34;
                local_20 = local_34 * pfVar13[2];
                ((CPhysical*)((intptr_t)this))->ApplyTurnForce(DraftVec_70ad60(local_28, local_24, local_20), DraftVec_70ad60(pfVar13[8], pfVar13[9], pfVar13[10]));
            }
        }
    }
LAB_00716d69:
    if (*(float*)((*(int*)&this->m_pHandlingData) + 0xc0) != 0.0) {
        local_28 = 0.0;
        local_24 = 0.0;
        local_20 = 1.0;
        CrossProduct((CVector*)(&local_1c), (CVector*)((*(int*)&this->m_matrix) + 0x10), (CVector*)(&local_28));
        fVar2 = local_18 * this->m_moveSpeed[1];
        fVar16 = local_1c * this->m_moveSpeed[0];
        fVar3 = local_14 * this->m_moveSpeed[2];
        fVar18 = (float)gDraft_70ad60__DAT_008a2248;
        fVar17 = local_1c * fVar18;
        local_1c = local_1c + -local_18 * fVar18;
        local_18 = local_18 + fVar17;
        local_14 = local_14 + fVar18 * 0.0;
        local_20 = -(*(float*)((*(int*)&this->m_pHandlingData) + 0xc0) * (float)gDraft_70ad60__DAT_008a1d10 *
                     this->m_mass * local_68 * (fVar16 + fVar2 + fVar3) * gDraft_70ad60__DAT_00c0fd50);
        local_28 = local_20 * local_1c;
        local_24 = local_20 * local_18;
        local_20 = local_20 * local_14;
        ((CPhysical*)((intptr_t)this))->ApplyMoveForce(DraftVec_70ad60(local_28, local_24, local_20));
    }
    if (((this->m_typeStatus & 0xf8) == 0) && (sVar10 = pad->Func_550a50(), sVar10 != 0)) {
        iVar12 = (*(int*)&this->m_matrix);
        fVar2 = this->m_moveSpeed[2] * *(float*)(iVar12 + 0x18) +
                *(float*)(iVar12 + 0x10) * this->m_moveSpeed[0] +
                this->m_moveSpeed[1] * *(float*)(iVar12 + 0x14);
        if (0.0 < fVar2) {
            local_20 = -*(float*)((*(int*)&this->m_pHandlingData) + 0xbc) * fVar2 * (float)gDraft_70ad60__DAT_008a1d10 *
                       this->m_mass * local_68 * gDraft_70ad60__DAT_00c0fd50;
            local_28 = local_20 * *(float*)(iVar12 + 0x10);
            local_24 = *(float*)(iVar12 + 0x14) * local_20;
            local_20 = local_20 * *(float*)(iVar12 + 0x18);
            ((CPhysical*)((intptr_t)this))->ApplyMoveForce(DraftVec_70ad60(local_28, local_24, local_20));
        }
    }
    if (((local_29 != 0) && (param_5 == '\0')) && ((char)param_4 == '\0')) {
        DraftFunc_70ad60_70c8b0((intptr_t)this, 0, param_2, local_68);
    }
    if (((this->m_modelIndex != 0x1cc) || (this->m_f2ndSteerAngle == 0.0)) &&
        ((char)param_4 == '\0')) {
        fVar15 = (double)DraftCall_70ad60_854b20();
        local_1c = (float)fVar15;
        fVar15 = (double)DraftCall_70ad60_854b20();
        local_18 = (float)fVar15;
        fVar15 = (double)DraftCall_70ad60_854b20();
        local_14 = (float)fVar15;
        pfVar13 = (float*)(param_1 + 0x50);
        pfVar14 = (float*)Multiply3x3_VM((CVector*)(local_88), (CVector*)(pfVar13), (CMatrix*)((*(unsigned int*)&this->m_matrix)));
        *pfVar13 = *pfVar14;
        this->m_turnSpeed[1] = pfVar14[1];
        this->m_turnSpeed[2] = pfVar14[2];
        local_1c = (1.0 / (*pfVar13 * (float)gDraft_70ad60__DAT_008a1ee0 * *pfVar13 + 1.0)) * local_1c;
        fVar3 = local_1c * *pfVar13;
        fVar2 = *pfVar13;
        this->m_turnSpeed[1] = local_18 * this->m_turnSpeed[1];
        this->m_turnSpeed[2] = local_14 * this->m_turnSpeed[2];
        pfVar14 = (float*)Multiply3x3_MV((CVector*)(local_88), (CMatrix*)((*(unsigned int*)&this->m_matrix)), (CVector*)(pfVar13));
        local_14 = this->m_turnMass * (fVar3 - fVar2);
        *pfVar13 = *pfVar14;
        this->m_turnSpeed[1] = pfVar14[1];
        this->m_turnSpeed[2] = pfVar14[2];
        iVar12 = (*(int*)&this->m_matrix);
        local_1c = local_14 * *(float*)(iVar12 + 0x20);
        local_18 = *(float*)(iVar12 + 0x24) * local_14;
        local_14 = local_14 * *(float*)(iVar12 + 0x28);
        pfVar13 = (float*)Multiply3x3_MV((CVector*)(local_e0), (CMatrix*)(iVar12), (CVector*)(param_1 + 0xa4));
        local_28 = *(float*)(iVar12 + 0x10) + *pfVar13;
        local_24 = *(float*)(iVar12 + 0x14) + pfVar13[1];
        local_20 = *(float*)(iVar12 + 0x18) + pfVar13[2];
        ((CPhysical*)((intptr_t)this))->ApplyTurnForce(DraftVec_70ad60(local_1c, local_18, local_14), DraftVec_70ad60(local_28, local_24, local_20));
    }
    sVar10 = DraftCall_70ad60_853e30();
    if (((param_5 == '\0') && (local_29 != 0)) && (0.0 < *(float*)((*(int*)&this->m_matrix) + 0x28))) {
        local_3c = (double)(int)sVar10;
        fVar2 = (float)(int)sVar10 * *(float*)(param_2 + 0x1c);
        if ((float)gDraft_70ad60__DAT_008a1c20 < fVar2) {
            ((CAEVehicleAudioEntity*)((intptr_t)this + 0x138))->AddAudioEvent(99, fVar2);
        }
        if (200 < sVar10) {
            fVar15 = (double)((CVector*)(param_1 + 0x44))->MagnitudeSqr();
            iVar12 = (*(int*)&this->m_pHandlingData);
            local_14 = (float)((double)gDraft_70ad60__DAT_008a1fe8 * (double)local_3c * fVar15);
            if (*(float*)(iVar12 + 0x94) < local_14 + this->m_moveSpeed[2]) {
                local_14 = *(float*)(iVar12 + 0x94) - this->m_moveSpeed[2];
            }
            if (local_14 < 0.0) {
                local_14 = 0.0;
            }
            iVar6 = (*(int*)&this->m_matrix);
            local_20 = (float)((double)local_3c * (double)gDraft_70ad60__DAT_008adcd0 *
                               (double)*(float*)(iVar12 + 0x98));
            local_28 = local_20 * *(float*)(iVar6 + 0x10);
            local_24 = *(float*)(iVar6 + 0x14) * local_20;
            local_20 = local_20 * *(float*)(iVar6 + 0x18);
            fVar15 = (double)DotProduct((*(CVector*)&this->m_moveSpeed), *(CVector*)((float*)(iVar6 + 0x10)));
            local_48 = (float)fVar15;
            local_50 = local_48 * local_28;
            local_4c = local_24 * local_48;
            local_48 = local_48 * local_20;
            fVar2 = this->m_mass;
            fVar16 = fVar2 * (local_50 + 0.0);
            fVar3 = (local_4c + 0.0) * fVar2;
            local_14 = fVar2 * (local_14 + local_48);
            local_1c = fVar16;
            local_18 = fVar3;
            ((CPhysical*)((intptr_t)this))->ApplyMoveForce(DraftVec_70ad60(fVar16, fVar3, local_14));
            ((CPhysical*)((intptr_t)this))->ApplyTurnForce(DraftVec_70ad60(fVar16, fVar3, local_14), DraftVec_70ad60(local_74, local_70, local_6c));
        }
    }
    iVar12 = local_58;
    if (local_58 == 0) {
        if (this->m_nVehicleType == 0) {
            fVar15 = (double)__CIsqrt();
            ((CAutomobile*)this)->m_fDoomHorizontalRotation = (float)fVar15; // m_nVehicleType == 0
        }
        *param_3 = local_68;
        local_58 = iVar12;
    } else {
        *(float*)(local_58 + 0x630) = local_64;
        *(float*)(local_58 + 0x634) = local_60;
        *(float*)(local_58 + 0x638) = local_5c;
        *param_3 = local_68;
        local_58 = iVar12;
    }
LAB_007172e2:
    if (local_58 != 0) {
        *(unsigned char*)(local_58 + 0x5ac) =
            *(unsigned char*)(local_58 + 0x5ac) ^ (*(unsigned char*)(local_58 + 0x5ac) ^ local_29) & 1;
    }
    ExceptionList = local_10;
    return;
}

// 0x717310
void CVehicle::Func_717310(float param_2) {
    int param_1 = (intptr_t)this;
    float fVar1;
    char cVar2;
    float* pfVar3;
    int iVar4;
    float* pfVar5;
    unsigned char bVar6;
    double fVar7;
    unsigned char local_8c[12];
    float local_80;
    float local_7c;
    float local_74;
    double local_70;
    float local_68;
    float local_64;
    float local_60;
    float local_5c;
    float local_58;
    float local_54;
    float local_50;
    float local_4c;
    unsigned int local_48;
    float local_44;
    float local_40;
    float local_3c;
    float local_38;
    float local_34;
    float local_30;
    float local_2c;
    float local_28;
    float local_24;
    float local_20;
    float local_1c;
    float local_18;
    float local_14;
    float local_10;
    float local_c;
    float local_8;

    local_18 = this->m_moveSpeed[2] * this->m_moveSpeed[2] +
               this->m_moveSpeed[0] * this->m_moveSpeed[0] +
               this->m_moveSpeed[1] * this->m_moveSpeed[1];
    if (((((gDraft_70ad60__DAT_008a1fd4 < local_18) && (0.0 < *(float*)((*(int*)&this->m_matrix) + 0x28))) &&
          (cVar2 = ((CCamera*)&gWheelEffectsCamera_718)->Func_5175f0(), cVar2 == '\0')) &&
         (cVar2 = ((CEntity*)((intptr_t)this))->IsVisibleOnScreen(), cVar2 != '\0')) &&
        ((cVar2 = (*(char*)&this->m_autoPilot.m_nCarMission), cVar2 != '\x01' || (((unsigned char)gDraft_70ad60_DAT_00c0fd40 & 2) == 0)))) {
        pfVar5 = (float*)(gDraft_70ad60_DAT_00bfc45c + 0x30);
        if (gDraft_70ad60_DAT_00bfc45c == 0) {
            pfVar5 = (float*)&gDraft_70ad60_DAT_00bfc44c;
        }
        if ((*(int*)&this->m_matrix) == 0) {
            pfVar3 = (float*)(param_1 + 4);
        } else {
            pfVar3 = (float*)((*(int*)&this->m_matrix) + 0x30);
        }
        local_50 = *pfVar3 - *pfVar5;
        local_4c = pfVar3[1] - pfVar5[1];
        local_48 = 0;
        fVar7 = (double)((CVector*)&local_50)->Magnitude();
        local_1c = (float)fVar7;
        if (local_1c < gDraft_70ad60__DAT_008a1d40) {
            fVar7 = (double)__CIsqrt();
            param_2 = (float)fVar7 * (float)gDraft_70ad60__DAT_008bc8e8 * param_2;
            if (this->m_modelIndex == 0x1cc) {
                param_2 = param_2 * (float)gDraft_70ad60__DAT_008a2220;
                fVar1 = gDraft_70ad60__DAT_008a1e20;
            } else {
                fVar1 = 1.0;
            }
            if ((fVar1 < param_2) || (fVar1 = param_2, gDraft_70ad60__DAT_008a240c < param_2)) {
                param_2 = fVar1;
                local_18 = param_2 * (float)gDraft_70ad60__DAT_008a30c0;
                if ((cVar2 == '\x01') && (local_18 = local_18 + local_18, 1.0 <= local_18)) {
                    local_18 = 1.0;
                }
                local_14 = (float)(int)ROUND((float)gDraft_70ad60__DAT_008a1eb8 * local_18 + (float)gDraft_70ad60__DAT_008a1dd8);
                bVar6 = (*(unsigned char*)((char*)&(local_14) + 0));
                if (0x3f < (*(unsigned char*)((char*)&(local_14) + 0))) {
                    bVar6 = 0x40;
                }
                local_70 = (double)(local_18 * (float)gDraft_70ad60__DAT_008a17c8);
                local_20 = local_18 * (float)gDraft_70ad60__DAT_008a17c8 + (float)gDraft_70ad60__DAT_008a30c0;
                fVar7 = (double)RandomFloat(gDraft_70ad60__DAT_008a38d4, gDraft_70ad60__DAT_008a2550);
                local_18 = (float)(fVar7 * (double)(local_18 + local_18 + (float)gDraft_70ad60__DAT_008a2248));
                if ((float)gDraft_70ad60__DAT_008a1d38 < local_1c) {
                    local_14 = (float)(int)ROUND((float)bVar6 *
                                                 (((float)gDraft_70ad60__DAT_008a1bd0 - local_1c) / (float)gDraft_70ad60__DAT_008a1d48));
                    bVar6 = (*(unsigned char*)((char*)&(local_14) + 0));
                }
                CFxPrtMult mult(1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 1.0f); // 0x4b2990, the local at ebp-0x88 (28 bytes); the draft's local_80 / local_7c / local_74 were its fields +0xc / +0x10 / +0x18
                mult.m_mult[3] = (float)bVar6 / (float)gDraft_70ad60__DAT_008a3248;
                if (1.0 <= (float)bVar6 / (float)gDraft_70ad60__DAT_008a3248) {
                    mult.m_mult[3] = 1.0f;
                }
                mult.m_mult[4] = local_20 * (float)gDraft_70ad60__DAT_008a1d10;
                if (1.0 <= local_20 * (float)gDraft_70ad60__DAT_008a1d10) {
                    mult.m_mult[4] = 1.0f;
                }
                if (local_18 * (float)gDraft_70ad60__DAT_008a1fc0 < 1.0) {
                    mult.m_life = local_18 * (float)gDraft_70ad60__DAT_008a1fc0;
                }
                pfVar5 = (float*)((CEntity*)((intptr_t)this))->GetColModel();
                local_10 = *pfVar5;
                local_c = pfVar5[1];
                local_8 = pfVar5[2];
                iVar4 = (intptr_t)((CEntity*)((intptr_t)this))->GetColModel();
                local_50 = *(float*)(iVar4 + 0xc);
                param_2 = gDraft_70ad60__DAT_008a1f90;
                local_4c = *(float*)(iVar4 + 0x10);
                local_48 = *(unsigned int*)(iVar4 + 0x14);
                local_1c = 0.0;
                if (this->m_modelIndex == 0x1cc) {
                    param_2 = gDraft_70ad60__DAT_0094bbd8;
                    local_1c = gDraft_70ad60__DAT_0094bbd4;
                }
                local_5c = local_10 * param_2;
                local_58 = local_4c * (float)gDraft_70ad60__DAT_008a1dd0;
                local_54 = local_8 * local_1c;
                local_1c = local_54;
                local_18 = local_58;
                pfVar5 = (float*)MultiplyMatrixWithVector((CVector*)(&local_10), (CMatrix*)((*(unsigned int*)&this->m_matrix)), (CVector*)(&local_5c));
                local_5c = *pfVar5;
                local_58 = pfVar5[1];
                local_54 = pfVar5[2];
                iVar4 = (*(int*)&this->m_matrix);
                local_44 = -*(float*)(iVar4 + 0x10);
                local_40 = -*(float*)(iVar4 + 0x14);
                local_3c = -*(float*)(iVar4 + 0x18);
                fVar7 = (double)RandomFloat(gDraft_70ad60__DAT_008a38d4, gDraft_70ad60__DAT_008a2550);
                local_20 = (float)fVar7;
                pfVar5 = (*(float**)&this->m_matrix);
                local_38 = local_20 * local_44;
                local_34 = local_40 * local_20;
                local_30 = local_20 * local_3c;
                local_10 = local_38;
                local_c = local_34;
                local_8 = local_30;
                fVar7 = (double)RandomFloat(gDraft_70ad60__DAT_008a1e10, gDraft_70ad60__DAT_008a1f90);
                local_20 = (float)fVar7;
                local_10 = local_20 * *pfVar5;
                local_c = pfVar5[1] * local_20;
                local_8 = local_20 * pfVar5[2];
                local_38 = local_38 - local_10;
                local_34 = local_34 - local_c;
                iVar4 = (*(int*)&this->m_matrix);
                local_30 = local_30 - local_8;
                fVar7 = (double)RandomFloat(gDraft_70ad60__DAT_008a38d4, gDraft_70ad60__DAT_008a2550);
                local_20 = (float)fVar7;
                local_10 = local_20 * *(float*)(iVar4 + 0x20);
                local_c = *(float*)(iVar4 + 0x24) * local_20;
                local_8 = local_20 * *(float*)(iVar4 + 0x28);
                local_14 = (float)local_70;
                local_38 = local_14 * (local_10 + local_38);
                local_34 = local_14 * (local_c + local_34);
                local_30 = local_14 * (local_8 + local_30);
                ((CDraftObj_70ad60*)(*(int*)&gDraftObj_b125e4))->DraftCall_70ad60_4b1a90(&local_5c, &local_38, 0, &mult, gDraft_70ad60__DAT_008a1dc8, gDraft_70ad60__DAT_008a2550, gDraft_70ad60__DAT_008a1fc8, 0);
                local_68 = local_50 * param_2;
                local_64 = local_18;
                local_60 = local_1c;
                pfVar5 = (float*)MultiplyMatrixWithVector((CVector*)(&local_50), (CMatrix*)((*(unsigned int*)&this->m_matrix)), (CVector*)(&local_68));
                local_68 = *pfVar5;
                local_64 = pfVar5[1];
                local_60 = pfVar5[2];
                iVar4 = (*(int*)&this->m_matrix);
                local_10 = -*(float*)(iVar4 + 0x10);
                local_c = -*(float*)(iVar4 + 0x14);
                local_8 = -*(float*)(iVar4 + 0x18);
                fVar7 = (double)RandomFloat(gDraft_70ad60__DAT_008a38d4, gDraft_70ad60__DAT_008a2550);
                local_3c = (float)fVar7;
                pfVar5 = (*(float**)&this->m_matrix);
                local_44 = local_3c * local_10;
                local_40 = local_c * local_3c;
                local_3c = local_3c * local_8;
                local_2c = local_44;
                local_28 = local_40;
                local_24 = local_3c;
                fVar7 = (double)RandomFloat(gDraft_70ad60__DAT_008a1e10, gDraft_70ad60__DAT_008a1f90);
                local_8 = (float)fVar7;
                iVar4 = (*(int*)&this->m_matrix);
                local_10 = local_8 * *pfVar5;
                local_c = pfVar5[1] * local_8;
                local_8 = local_8 * pfVar5[2];
                local_2c = local_10 + local_2c;
                local_28 = local_28 + local_c;
                local_24 = local_24 + local_8;
                fVar7 = (double)RandomFloat(gDraft_70ad60__DAT_008a38d4, gDraft_70ad60__DAT_008a2550);
                local_8 = (float)fVar7;
                local_10 = local_8 * *(float*)(iVar4 + 0x20);
                local_c = *(float*)(iVar4 + 0x24) * local_8;
                local_8 = local_8 * *(float*)(iVar4 + 0x28);
                local_2c = local_14 * (local_10 + local_2c);
                local_28 = local_14 * (local_c + local_28);
                local_24 = local_14 * (local_8 + local_24);
                ((CDraftObj_70ad60*)(*(int*)&gDraftObj_b125e4))->DraftCall_70ad60_4b1a90(&local_68, &local_2c, 0, &mult, gDraft_70ad60__DAT_008a1dc8, gDraft_70ad60__DAT_008a2550, gDraft_70ad60__DAT_008a1fc8, 0);
            }
        }
    }
    return;
}

// 0x7179b0
void __fastcall DraftFunc_70ad60_7179b0(int param_1) {
    int iVar1;
    short* psVar2;
    short* psVar3;
    float fVar4;
    float fVar5;
    float fVar6;
    float fVar7;
    float fVar8;
    int iVar9;
    float* pfVar10;
    int iVar11;
    unsigned int uVar12;
    float* pfVar13;
    unsigned int uVar14;
    int iVar15;
    int iVar16;
    unsigned int uVar17;
    unsigned short in_FPUControlWord;
    double extraout_ST0;
    double fVar18;
    unsigned long long uVar19;
    unsigned char local_130[48];
    float local_100;
    float local_fc;
    float local_f8;
    unsigned int local_f4;
    float local_e4;
    float local_e0;
    float local_dc;
    float local_d8;
    float local_d4;
    float local_d0;
    float local_cc;
    float local_c8;
    float local_c4;
    float local_c0;
    float local_bc;
    float local_b8;
    int local_b4;
    float local_b0;
    float local_ac;
    float local_a8;
    float local_a4;
    float local_a0;
    float local_9c;
    float local_98;
    float local_94;
    float local_90;
    unsigned int local_8c;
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
    float local_4c;
    float local_48;
    float local_44;
    float local_40;
    float local_3c;
    int local_38;
    float local_34;
    float local_30;
    float local_2c;
    float local_28;
    float local_24;
    float local_20;
    float local_1c;
    float local_18;
    float local_14;
    unsigned int local_10;
    unsigned long long local_c;

    if (((*(unsigned int*)(param_1 + 0x40) & 0x20000000) != 0) ||
        (*(float*)(*(int*)(param_1 + 0x14) + 0x28) < 0.0)) {
        return;
    }
    local_b4 = param_1;
    uVar19 = ((CVehicle*)param_1)->Func_70b040();
    iVar11 = (int)((unsigned long long)uVar19 >> 0x20);
    if ((int)uVar19 != 1) {
        return;
    }
    if (extraout_ST0 < (double)gDraft_70ad60__DAT_00d0d030) {
        iVar16 = 0;
        local_38 = 0;
        pfVar13 = (float*)(iVar11 + 0x30);
        if (iVar11 == 0) {
            pfVar13 = (float*)(param_1 + 4);
        }
        if (gDraft_70ad60_DAT_00bfc45c == 0) {
            pfVar10 = (float*)&gDraft_70ad60_DAT_00bfc44c;
        } else {
            pfVar10 = (float*)(gDraft_70ad60_DAT_00bfc45c + 0x30);
        }
        local_28 = *pfVar10 - *pfVar13;
        local_24 = pfVar10[1] - pfVar13[1];
        local_20 = pfVar10[2] - pfVar13[2];
        local_c = (double)CONCAT44(local_20 * local_20 + local_28 * local_28 + local_24 * local_24,
                                   (unsigned int)local_c);
        local_1c = local_28;
        local_18 = local_24;
        local_14 = local_20;
        fVar18 = (double)__CIsqrt();
        iVar11 = gDraft_70ad60_DAT_00c0d064 * 0xc;
        local_10 = (float)gDraft_70ad60__DAT_008a1f70 / (float)fVar18;
        local_28 = local_10 * local_1c;
        local_24 = local_10 * local_24;
        local_20 = local_10 * local_20;
        pfVar13 = *(float**)(param_1 + 0x14);
        local_34 = (*(float*)(&gDraft_70ad60_DAT_00c0fc5c + iVar11) + local_24) * pfVar13[1] +
                   (*(float*)(&gDraft_70ad60_DAT_00c0fc58 + iVar11) + local_28) * *pfVar13 +
                   (*(float*)(&gDraft_70ad60_DAT_00c0fc60 + iVar11) + local_20) * pfVar13[2];
        local_30 = (*(float*)(&gDraft_70ad60_DAT_00c0fc60 + iVar11) + local_20) * pfVar13[6] +
                   pfVar13[5] * (*(float*)(&gDraft_70ad60_DAT_00c0fc5c + iVar11) + local_24) +
                   pfVar13[4] * (*(float*)(&gDraft_70ad60_DAT_00c0fc58 + iVar11) + local_28);
        local_2c = 0.0;
        (*(unsigned int*)((char*)&(local_c) + 4)) = (float)fVar18;
        ((CVector*)&local_34)->Normalise();
        local_40 = *(float*)(*(int*)(param_1 + 0x14) + 0x10);
        local_3c = *(float*)(*(int*)(param_1 + 0x14) + 0x14);
        local_18 = local_28;
        local_14 = local_24;
        ((CVector2D*)&local_40)->Normalise();
        ((CVector2D*)&local_18)->Normalise();
        fVar4 = local_18 * local_40 + local_14 * local_3c;
        if (fVar4 < 0.0) {
            fVar4 = -fVar4;
        }
        if (fVar4 <= (float)gDraft_70ad60__DAT_008bd968) {
            if (fVar4 <= (float)gDraft_70ad60__DAT_008ad5f0) {
                return;
            }
            local_10 = (fVar4 - (float)gDraft_70ad60__DAT_008ad5f0) * (float)gDraft_70ad60__DAT_008a1c20;
        } else {
            local_10 = 1.0;
        }
        if ((*(unsigned int*)((char*)&(local_c) + 4)) <= (float)gDraft_70ad60__DAT_008a1d48) {
            if ((*(unsigned int*)((char*)&(local_c) + 4)) <= (float)gDraft_70ad60__DAT_008a1ff8) {
                return;
            }
            local_10 = (((*(unsigned int*)((char*)&(local_c) + 4)) - (float)gDraft_70ad60__DAT_008a1ff8) / (float)gDraft_70ad60__DAT_008b1b28) * local_10;
        }
        local_10 = local_10 * (float)gDraft_70ad60__DAT_008a1f60;
        fVar4 = gDraft_70ad60__DAT_00d0d030 * local_10;
        fVar5 = (float)gDraft_70ad60__DAT_008a2220;
        (*(unsigned char*)((char*)&(local_c) + 4)) = (unsigned char)(int)ROUND(((float)(gDraft_70ad60_DAT_00c0f6d0 + 0x1fe) * fVar4) / fVar5);
        local_14 = (float)CONCAT31((*(unsigned int*)((char*)&(local_14) + 1)), (*(unsigned char*)((char*)&(local_c) + 4)));
        (*(unsigned char*)((char*)&(local_c) + 4)) = (unsigned char)(int)ROUND(((float)(gDraft_70ad60_DAT_00c0f6d2 + 0x1fe) * fVar4) / fVar5);
        local_3c = (float)CONCAT31((*(unsigned int*)((char*)&(local_3c) + 1)), (*(unsigned char*)((char*)&(local_c) + 4)));
        local_10 = (float)CONCAT22(in_FPUControlWord, SUB42(local_10, 0));
        iVar11 = (int)ROUND(((float)(gDraft_70ad60_DAT_00c0f6d4 + 0x1fe) * fVar4) / fVar5);
        local_c = (double)CONCAT44(iVar11, (unsigned int)local_c);
        uVar19 = local_c;
        (*(unsigned char*)((char*)&(local_c) + 4)) = (unsigned char)iVar11;
        local_8c = CONCAT31((*(unsigned int*)((char*)&(local_8c) + 1)), (*(unsigned char*)((char*)&(local_c) + 4)));
        local_c = (double)uVar19;
        iVar11 = (intptr_t)((CEntity*)param_1)->GetColModel();
        iVar11 = *(int*)(iVar11 + 0x2c);
        ColDataGetTrianglePlanes_4149b0((struct CColData_414*)(iVar11));
        if (*(short*)(iVar11 + 4) + -2 < 0) {
            return;
        }
        fVar4 = (float)gDraft_70ad60__DAT_008a1db0;
        fVar5 = (float)gDraft_70ad60__DAT_008a23f8;
        do {
            iVar9 = local_b4;
            local_f4 = (unsigned int)*(unsigned short*)(*(int*)(iVar11 + 0x18) + iVar16 * 8);
            iVar1 = *(int*)(iVar11 + 0x18) + iVar16 * 8;
            psVar2 = (short*)(*(int*)(iVar11 + 0x14) + local_f4 * 6);
            local_cc = (float)(int)*psVar2 * fVar4;
            local_c8 = (float)(int)psVar2[1] * fVar4;
            local_c4 = (float)(int)psVar2[2] * fVar4;
            if (0.0 < local_c4) {
                uVar14 = (unsigned int)*(unsigned short*)(iVar1 + 2);
                psVar2 = (short*)(*(int*)(iVar11 + 0x14) + uVar14 * 6);
                local_a4 = (float)(int)*psVar2 * fVar4;
                uVar17 = (unsigned int)*(unsigned short*)(iVar1 + 4);
                local_a0 = (float)(int)psVar2[1] * fVar4;
                psVar3 = (short*)(*(int*)(iVar11 + 0x14) + uVar17 * 6);
                local_9c = (float)(int)psVar2[2] * fVar4;
                local_10 = 0.0;
                local_64 = (float)(int)*psVar3 * fVar4;
                uVar12 = (unsigned int)*(unsigned short*)(iVar1 + 8);
                local_60 = (float)(int)psVar3[1] * fVar4;
                local_5c = (float)(int)psVar3[2] * fVar4;
                if (((uVar12 != local_f4) && (uVar12 != uVar14)) && (uVar12 != uVar17)) {
                    psVar2 = (short*)(*(int*)(iVar11 + 0x14) + uVar12 * 6);
                    local_100 = (float)(int)*psVar2 * fVar4;
                    local_10 = 1.4013e-45;
                    local_fc = (float)(int)psVar2[1] * fVar4;
                    local_f8 = (float)(int)psVar2[2] * fVar4;
                    local_7c = local_100;
                    local_78 = local_fc;
                    local_74 = local_f8;
                }
                uVar12 = (unsigned int)*(unsigned short*)(iVar1 + 10);
                iVar15 = (int)local_10;
                if (((uVar12 != local_f4) && (uVar12 != uVar14)) && (uVar12 != uVar17)) {
                    psVar2 = (short*)(*(int*)(iVar11 + 0x14) + uVar12 * 6);
                    local_100 = (float)(int)*psVar2 * fVar4;
                    local_fc = (float)(int)psVar2[1] * fVar4;
                    local_f8 = (float)(int)psVar2[2] * fVar4;
                    iVar15 = (int)local_10 + 1;
                    local_d8 = local_100;
                    local_d4 = local_fc;
                    local_d0 = local_f8;
                }
                uVar12 = (unsigned int)*(unsigned short*)(iVar1 + 0xc);
                if (((uVar12 != local_f4) && (uVar12 != uVar14)) && (uVar12 != uVar17)) {
                    psVar2 = (short*)(*(int*)(iVar11 + 0x14) + uVar12 * 6);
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
                    local_90 = local_90 * (float)gDraft_70ad60__DAT_008a3188;
                    local_c = (double)CONCAT44(local_90, (unsigned int)local_c);
                    if (gDraft_70ad60__DAT_008a1fc8 < local_90) {
                        local_98 = local_90 * local_34;
                        local_94 = local_90 * local_30;
                        local_90 = local_2c * local_90;
                        local_e4 = local_b0 + local_98;
                        local_e0 = local_ac + local_94;
                        local_dc = local_90 + local_a8;
                        pfVar13 = (float*)MultiplyMatrixWithVector((CVector*)(local_130), (CMatrix*)(*(unsigned int*)(local_b4 + 0x14)), (CVector*)(&local_e4));
                        iVar16 = local_38;
                        local_4c = *pfVar13 + local_28;
                        local_48 = pfVar13[1] + local_24;
                        local_44 = pfVar13[2] + local_20;
                        local_c = (double)CONCAT44(gDraft_70ad60__DAT_00d0d030 * (float)gDraft_70ad60__DAT_008a1e08, (unsigned int)local_c);
                        RegisterCorona(local_38 + 0x1b + iVar9, (void*)(0), (unsigned char)*(int*)&local_14, (unsigned char)*(int*)&local_3c, (unsigned char)local_8c, 0xff, (CVector*)(&local_4c), gDraft_70ad60__DAT_00d0d030 * (float)gDraft_70ad60__DAT_008a1e08, gDraft_70ad60__DAT_008a3628, 0, 0, 0, 0, 0, 0, 0, gDraft_70ad60__DAT_008a2000, 0, gDraft_70ad60__DAT_008bd79c, 0, 0);
                        fVar5 = (float)gDraft_70ad60__DAT_008a23f8;
                        fVar4 = (float)gDraft_70ad60__DAT_008a1db0;
                    }
                }
            }
            iVar16 = iVar16 + 2;
            local_38 = iVar16;
        } while (iVar16 <= *(short*)(iVar11 + 4) + -2);
        return;
    }
    return;
}

// 0x719ba0
void CVehicle::Func_719ba0(int param_2) {
    char* self = (char*)this;
    char* rec = (char*)(&gDraft_70ad60_DAT_00b12818)[param_2];
    char cVar1 = (char)this->Func_70d3a0(param_2, (*(unsigned short*)(rec + 0x12) >> 10) & 0x1f);
    if (cVar1 == 0) {
        int sVar2 = gUpgradeLinks.Func_4d1700(param_2);
        unsigned short uVar3 = *(unsigned short*)(rec + 0x12);
        unsigned int uVar6 = (uVar3 >> 10) & 0x1f;
        if (uVar3 & 0x100) {
            this->Func_70dbf0(uVar6);
            if (uVar6 == 2) {
                (*(float*)&this->pad_438[32]) = 1.0f;
                this->Func_70dbf0(5);
                this->Func_70dbf0(4);
                this->Func_70dbf0(7);
            }
        } else {
            RpClumpForAllAtomics_77e360(this->m_rwObject, RemoveUpgradeAtSlot_70d, (void*)uVar6);
        }
        if (sVar2 != -1) {
            rec = (char*)(&gDraft_70ad60_DAT_00b12818)[sVar2];
            uVar3 = *(unsigned short*)(rec + 0x12);
            uVar6 = (uVar3 >> 10) & 0x1f;
            if (uVar3 & 0x100) {
                this->Func_70dbf0(uVar6);
            } else {
                RpClumpForAllAtomics_77e360(this->m_rwObject, RemoveUpgradeAtSlot_70d, (void*)uVar6);
            }
        }
        short* psVar4 = (short*)(self + 0x43a);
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
    int* param_1 = (int*)this;
    int iVar1;
    int iVar2;
    int iVar3;
    float fVar4;
    unsigned char bVar5;
    char cVar6;
    float* pfVar7;
    double fVar8;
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
    float local_4c;
    float local_48;
    float local_44;
    float local_40;
    float local_3c;
    float local_38;
    float local_34;
    float local_30;
    float local_2c;
    float local_28;
    float local_24;
    float local_20;
    float local_1c;
    float local_18;
    float local_14;
    float local_10;
    float local_c;
    float local_8;

    local_30 = 0.0;
    local_2c = 0.0;
    local_28 = 0.0;
    local_18 = 0.0;
    local_14 = 0.0;
    local_10 = 0.0;
    if ((param_1[0x131] != 0) &&
        ((((bVar5 = *(unsigned char*)((intptr_t)param_1 + 0x36) >> 3, bVar5 == 10 || (bVar5 == 0xb)) &&
           (cVar6 = DRAFT_VCALL(DraftVfn3_70ad60, param_1, 0xec)((void*)param_1, &local_18, 1, (void*)param_1[0x131]), cVar6 != '\0')) &&
          (cVar6 = DRAFT_VCALL(DraftVfn3_70ad60, param_1[0x131], 0xf0)((void*)param_1[0x131], &local_30, 1, (void*)param_1), cVar6 != '\0')))) {
        local_3c = local_30 - local_18;
        local_38 = local_2c - local_14;
        local_34 = local_28 - local_10;
        local_8 = local_34 * local_34 + local_3c * local_3c + local_38 * local_38;
        fVar8 = (double)__CIsqrt();
        local_c = (float)fVar8;
        local_8 = gDraft_70ad60__DAT_008a1f90;
        if (gDraft_70ad60__DAT_008a1f90 < gDraft_70ad60__DAT_00c0fd50) {
            local_8 = gDraft_70ad60__DAT_00c0fd50;
        }
        if (local_c <= local_8) {
            iVar1 = param_1[0x131];
            iVar2 = *(int*)(iVar1 + 0x14);
            iVar3 = param_1[5];
            local_c = *(float*)(iVar2 + 0x18) * *(float*)(iVar3 + 0x18) +
                      *(float*)(iVar2 + 0x10) * *(float*)(iVar3 + 0x10) +
                      *(float*)(iVar2 + 0x14) * *(float*)(iVar3 + 0x14);
            if ((gDraft_70ad60__DAT_008a2230 <= local_c) &&
                (fVar8 = (double)DotProduct(*(CVector*)(iVar2 + 0x20), *(CVector*)(iVar3 + 0x20)), (double)gDraft_70ad60_DAT_008a1d68 <= fVar8)) {
                if (((*(short*)(iVar1 + 0x22) == 0x20d) || (*(short*)(iVar1 + 0x22) == 0x213)) &&
                    ((int)(gDraft_70ad60_DAT_0094a3f4 - 100) < (int)(unsigned int)*(unsigned short*)&((CAutomobile*)iVar1)->m_wMiscComponentAngle)) {
                    return;
                }
                pfVar7 = (float*)(iVar3 + 0x30);
                if (iVar3 == 0) {
                    pfVar7 = (float*)(param_1 + 1);
                }
                local_18 = local_18 - *pfVar7;
                local_14 = local_14 - pfVar7[1];
                local_10 = local_10 - pfVar7[2];
                if (*(int*)(iVar1 + 0x14) == 0) {
                    pfVar7 = (float*)(iVar1 + 4);
                } else {
                    pfVar7 = (float*)(*(int*)(iVar1 + 0x14) + 0x30);
                }
                local_30 = local_30 - *pfVar7;
                local_2c = local_2c - pfVar7[1];
                local_28 = local_28 - pfVar7[2];
                ((CDraftObj_70ad60*)((intptr_t)this))->DraftCall_70ad60_553ca0(&local_60, local_18, local_14, local_10);
                ((CDraftObj_70ad60*)((*(int*)&this->m_pTowingVehicle)))->DraftCall_70ad60_553ca0(&local_54, local_30, local_2c, local_28);
                local_24 = local_54 - local_60;
                local_20 = local_50 - local_5c;
                local_1c = local_4c - local_58;
                if ((param_2 == '\0') && (param_3 != '\0')) {
                    fVar4 = gDraft_70ad60__DAT_00c0fd50;
                    if (gDraft_70ad60__DAT_00c0fd50 < (float)gDraft_70ad60__DAT_008a1dc0) {
                        fVar4 = 1.0;
                    }
                    local_64 = (float)gDraft_70ad60__DAT_008a2248;
                    local_6c = local_3c * local_64;
                    local_68 = local_38 * local_64;
                    local_64 = local_64 * local_34;
                    pfVar7 = (float*)DivideVector((CVector*)(&local_3c), (CVector*)(&local_6c), fVar4);
                    local_24 = *pfVar7;
                    local_20 = pfVar7[1];
                    local_1c = pfVar7[2];
                }
                if ((param_1[0x165] == 0xb) && (cVar6 = ((CUnk_70a21d*)param_1)->Func_70a950(), cVar6 != '\0')) {
                    iVar1 = param_1[5];
                    fVar8 = (double)DotProduct(*(CVector*)(&local_24), *(CVector*)((float*)(iVar1 + 0x20)));
                    local_34 = (float)fVar8;
                    local_3c = local_34 * *(float*)(iVar1 + 0x20);
                    local_38 = *(float*)(iVar1 + 0x24) * local_34;
                    local_34 = local_34 * *(float*)(iVar1 + 0x28);
                    local_24 = local_24 - local_3c;
                    local_20 = local_20 - local_38;
                    local_1c = local_1c - local_34;
                }
                Multiply3x3_MV((CVector*)(&local_78), (CMatrix*)(param_1[5]), (CVector*)(param_1 + 0x29));
                local_48 = local_24;
                local_44 = local_20;
                local_40 = local_1c;
                ((CVector*)&local_48)->Normalise();
                local_6c = local_18 - local_78;
                local_68 = local_14 - local_74;
                local_64 = local_10 - local_70;

                fVar8 = (double)CrossProduct((CVector*)(&local_3c), (CVector*)(&local_6c), (CVector*)(&local_48))->MagnitudeSqr();
                local_34 = (float)((double)1 /
                                   (fVar8 / (double)(float)param_1[0x24] +
                                    (double)1 / (double)(float)param_1[0x23]));
                local_3c = local_34 * local_24;
                local_38 = local_20 * local_34;
                local_34 = local_34 * local_1c;
                ((CPhysical*)((intptr_t)this))->ApplyForce(DraftVec_70ad60(local_3c, local_38, local_34), DraftVec_70ad60(local_18, local_14, local_10), true);
                return;
            }
        }
    }
    DRAFT_VCALL(DraftVfn0_70ad60, param_1, 0xf8)((void*)param_1);
    return;
}

// 0x71a2c0
void CVehicle::UpdateTractorLink(char param_2, char param_3) {
    int* param_1 = (int*)this;
    int iVar1;
    float fVar2;
    char cVar3;
    float* pfVar4;
    double fVar5;
    float local_70;
    float local_6c;
    float local_68;
    float local_64;
    float local_60;
    float local_5c;
    float local_58;
    float local_54;
    float local_50;
    float local_4c;
    float local_48;
    float local_44;
    float local_40;
    float local_3c;
    float local_38;
    float local_34;
    float local_30;
    float local_2c;
    float local_28;
    float local_24;
    float local_20;
    float local_1c;
    float local_18;
    float local_14;
    float local_10;
    float local_c;
    float local_8;

    if ((int*)param_1[0x132] != (int*)0x0) {
        local_1c = 0.0;
        local_18 = 0.0;
        local_14 = 0.0;
        local_28 = 0.0;
        local_24 = 0.0;
        local_20 = 0.0;
        cVar3 = DRAFT_VCALL(DraftVfn3_70ad60, param_1[0x132], 0xec)((void*)param_1[0x132], &local_28, 1, (void*)param_1);
        if ((cVar3 != '\0') &&
            (cVar3 = DRAFT_VCALL(DraftVfn3_70ad60, param_1, 0xf0)((void*)param_1, &local_1c, 1, (void*)param_1[0x132]), cVar3 != '\0')) {
            local_34 = local_28 - local_1c;
            local_30 = local_24 - local_18;
            local_2c = local_20 - local_14;
            if (((*(short*)((intptr_t)param_1 + 0x22) != 0x20d) && (*(short*)((intptr_t)param_1 + 0x22) != 0x213)) || ((int)(unsigned int)(*(unsigned short*)&this->pad_138[227]) <= (int)(gDraft_70ad60_DAT_0094a3f4 - 100))) {
                iVar1 = *(int*)(param_1[0x132] + 0x14);
                if (iVar1 == 0) {
                    pfVar4 = (float*)(param_1[0x132] + 4);
                } else {
                    pfVar4 = (float*)(iVar1 + 0x30);
                }
                local_28 = local_28 - *pfVar4;
                local_24 = local_24 - pfVar4[1];
                local_20 = local_20 - pfVar4[2];
                if (param_1[5] == 0) {
                    pfVar4 = (float*)(param_1 + 1);
                } else {
                    pfVar4 = (float*)(param_1[5] + 0x30);
                }
                local_1c = local_1c - *pfVar4;
                local_18 = local_18 - pfVar4[1];
                local_14 = local_14 - pfVar4[2];
                ((CPhysical*)(intptr_t)param_1[0x132])->GetSpeedAtPoint((CVector*)&local_4c, DraftVec_70ad60(local_28, local_24, local_20)); // ecx still holds the linked entity (+0x4c8)
                ((CDraftObj_70ad60*)((intptr_t)this))->DraftCall_70ad60_553ca0(&local_58, local_1c, local_18, local_14);
                local_10 = local_4c - local_58;
                local_c = local_48 - local_54;
                local_8 = local_44 - local_50;
                if (param_2 == '\0') {
                    fVar2 = (1.0 - *(float*)&param_1[0x23] /
                                       (*(float*)(param_1[0x132] + 0x8c) + *(float*)&param_1[0x23])) *
                            (float)gDraft_70ad60__DAT_008a1dd0;
                    local_10 = fVar2 * local_10;
                    local_c = local_c * fVar2;
                    local_8 = fVar2 * local_8;
                    if (param_3 != '\0') {
                        fVar2 = gDraft_70ad60__DAT_00c0fd50;
                        if (gDraft_70ad60__DAT_00c0fd50 < 1.0) {
                            fVar2 = 1.0;
                        }
                        local_5c = (float)gDraft_70ad60__DAT_008a1d10;
                        local_64 = local_34 * local_5c;
                        local_60 = local_30 * local_5c;
                        local_5c = local_5c * local_2c;
                        pfVar4 = (float*)DivideVector((CVector*)(&local_34), (CVector*)(&local_64), fVar2);
                        local_10 = *pfVar4;
                        local_c = pfVar4[1];
                        local_8 = pfVar4[2];
                    }
                }
                iVar1 = param_1[0x132];
                if ((*(int*)(iVar1 + 0x594) == 0xb) && (cVar3 = ((CUnk_70a21d*)iVar1)->Func_70a950(), cVar3 != '\0')) {
                    iVar1 = *(int*)(iVar1 + 0x14);
                    fVar5 = (double)DotProduct(*(CVector*)(&local_10), *(CVector*)((float*)(iVar1 + 0x20)));
                    local_2c = (float)fVar5;
                    local_34 = local_2c * *(float*)(iVar1 + 0x20);
                    local_30 = *(float*)(iVar1 + 0x24) * local_2c;
                    local_2c = local_2c * *(float*)(iVar1 + 0x28);
                    local_10 = local_10 - local_34;
                    local_c = local_c - local_30;
                    local_8 = local_8 - local_2c;
                }
                Multiply3x3_MV((CVector*)(&local_70), (CMatrix*)(param_1[5]), (CVector*)(param_1 + 0x29));
                local_38 = local_8;
                local_40 = local_10;
                local_3c = local_c;
                ((CVector*)&local_40)->Normalise();
                local_64 = local_1c - local_70;
                local_60 = local_18 - local_6c;
                local_5c = local_14 - local_68;
                pfVar4 = (float*)CrossProduct((CVector*)(&local_34), (CVector*)(&local_64), (CVector*)(&local_40));
                local_2c = 1.0 / ((pfVar4[2] * pfVar4[2] + *pfVar4 * *pfVar4 + pfVar4[1] * pfVar4[1]) /
                                      *(float*)&param_1[0x24] +
                                  1.0 / *(float*)&param_1[0x23]);
                local_34 = local_2c * local_10;
                local_30 = local_c * local_2c;
                local_2c = local_2c * local_8;
                ((CPhysical*)((intptr_t)this))->ApplyForce(DraftVec_70ad60(local_34, local_30, local_2c), DraftVec_70ad60(local_1c, local_18, local_14), true);
                (*(unsigned char*)&this->field_2e) = 0;
                return;
            }
        }
    }
    return;
}

// 0x71a660
int CVehicle::Func_71a660(unsigned int param_2) {
    int param_1 = (intptr_t)this;
    unsigned char bVar1;
    unsigned char bVar2;
    unsigned char bVar3;
    int iVar4;
    unsigned int uVar5;
    int iVar6;
    int iVar7;
    unsigned int* puVar8;
    int local_8;

    iVar4 = (*(int*)&this->m_matrix);
    puVar8 = (unsigned int*)(iVar4 + 0x30);
    if (iVar4 == 0) {
        puVar8 = (unsigned int*)(param_1 + 4);
    }
    iVar4 = DraftCall_70ad60_772c40(*puVar8, puVar8[1], puVar8[2], *(unsigned int*)(iVar4 + 0x10),
                                    *(unsigned int*)(iVar4 + 0x14), *(unsigned int*)(iVar4 + 0x18), *(float*)&gDraft_70ad60__DAT_008a2550,
                                    (char*)param_1, 1, (char*)param_2);
    local_8 = 0;
    if (this->m_nVehicleSubType == 4) {
        uVar5 = (unsigned int)((*(unsigned int*)&((CPlane*)param_1)->m_LastHSMissileStruct & 0x7fffffff) == 0);
        local_8 = param_1;
    } else {
        uVar5 = 0;
    }
    if ((iVar4 == 0) || (gDraft_70ad60_DAT_00c0fd74 - uVar5 < 0x3e9)) {
        if (local_8 != 0) {
            bVar3 = (unsigned char)((unsigned int)*(unsigned int*)&((CPlane*)local_8)->m_LastHSMissileStruct >> 0x1f);
            goto LAB_0071a7a2;
        }
    } else {
        bVar1 = *(unsigned char*)(iVar4 + 0x1c);
        bVar2 = (*(unsigned char*)&this->m_flags);
        this->m_flags = this->m_flags & 0xfffffffe;
        *(unsigned int*)(iVar4 + 0x1c) = *(unsigned int*)(iVar4 + 0x1c) & 0xfffffffe;
        iVar7 = *(int*)(iVar4 + 0x14) + 0x30;
        if (*(int*)(iVar4 + 0x14) == 0) {
            iVar7 = iVar4 + 4;
        }
        if ((*(int*)&this->m_matrix) == 0) {
            iVar6 = param_1 + 4;
        } else {
            iVar6 = (*(int*)&this->m_matrix) + 0x30;
        }
        iVar7 = IsLineOfSightClear((CVector*)(iVar6), (CVector*)(iVar7), 1, 1, 0, 1, 0, 1, 0);
        bVar3 = (unsigned char)iVar7;
        this->m_flags =
            this->m_flags ^ ((unsigned int)(bVar2 & 1) ^ this->m_flags) & 1;
        *(unsigned int*)(iVar4 + 0x1c) = *(unsigned int*)(iVar4 + 0x1c) ^ (bVar1 & 1 ^ *(unsigned int*)(iVar4 + 0x1c)) & 1;
        if (local_8 != 0) {
            *(unsigned int*)&((CPlane*)local_8)->m_LastHSMissileStruct = (unsigned int)(1 < gDraft_70ad60_DAT_00c0fd74) | iVar7 << 0x1f;
        }
    LAB_0071a7a2:
        if (bVar3 == 0) {
            iVar4 = 0;
            goto LAB_0071a7a8;
        }
    }
    if ((iVar4 != 0) && ((this->m_typeStatus & 0xf8) == 0)) {
        puVar8 = (unsigned int*)(*(int*)(iVar4 + 0x14) + 0x30);
        if (*(int*)(iVar4 + 0x14) == 0) {
            puVar8 = (unsigned int*)(iVar4 + 4);
        }
        Func_775f30(0, *(CVector*)puVar8, 0xff, 0xff, 0xff, 100, gDraft_70ad60__DAT_008a30e0, 1);
        return iVar4;
    }
LAB_0071a7a8:
    Func_775fd0_534(0);
    return iVar4;
}

// 0x71a820
void CVehicle::Func_71a820(unsigned int param_2, int param_3, char param_4) {
    char* self = (char*)this;
    int iVar6 = param_3 == 1 ? (*(int*)&this->pad_4e4[24]) : (*(int*)&this->pad_4e4[28]);
    if (param_4 == 0 || gDraft_70ad60_DAT_00c0fd74 > (unsigned int)(((CNextBulkCall_70e790*)this)->Call(param_3) + iVar6)) {
        char* m = (*(char**)&this->m_matrix);
        float* pv = m ? (float*)(m + 0x30) : (float*)(self + 4);
        float base[3];
        float v[3];
        float A[3];
        float U[3];
        base[0] = pv[0];
        base[1] = pv[1];
        base[2] = pv[2];
        ((CNextBulkCall_70e8c0*)this)->Call(v, param_3);
        unsigned char b = (*(unsigned char*)&this->pad_4a9[0]);
        unsigned char bv2 = (b >> 2) & 3;
        if (bv2 != 0)
            v[0] = -v[0];
        (*(unsigned char*)&this->pad_4a9[0]) = ((((bv2 == 0) * 4) ^ b) & 0xc) ^ b;
        float s;
        if (gDraft_70ad60__DAT_008a1dd8 <= (double)(*(float*)(m + 0x14) * this->m_moveSpeed[1] + this->m_moveSpeed[0] * *(float*)(m + 0x10) + *(float*)(m + 0x18) * this->m_moveSpeed[2])) {
            s = *(float*)(m + 0x14) * this->m_moveSpeed[1] + this->m_moveSpeed[0] * *(float*)(m + 0x10) + *(float*)(m + 0x18) * this->m_moveSpeed[2];
        } else {
            s = 0.0f;
        }
        A[0] = s * *(float*)(m + 0x10);
        A[1] = *(float*)(m + 0x14) * s;
        A[2] = s * *(float*)(m + 0x18);
        U[0] = A[0] * gTimeStep;
        U[1] = A[1] * gTimeStep;
        U[2] = A[2] * gTimeStep;
        // the original reuses U's slots for the int copy of the matrix row (passed as dir)
        v[0] = U[0] + v[0];
        *(unsigned int*)&U[0] = *(unsigned int*)(m + 0x10);
        v[1] = v[1] + U[1];
        *(unsigned int*)&U[1] = *(unsigned int*)(m + 0x14);
        v[2] = v[2] + U[2];
        *(unsigned int*)&U[2] = *(unsigned int*)(m + 0x18);
        base[0] = base[0] + v[0];
        base[1] = base[1] + v[1];
        base[2] = base[2] + v[2];
        MoreBulkCall_76aeb0((intptr_t)this, 0x14, base[0], base[1], base[2], gTimeStep, (unsigned int*)U, (int)param_2);
        if ((*(int*)&this->m_driver) != 0 && ((CNextBulkCall_5fb9a0*)(*(char**)&this->m_driver))->Call()) {
            int type = *(int*)((*(char**)&this->m_driver) + 0x598);
            if (type == 0 || type == 1) {
                ((CNextBulkCall_550480*)GetPad(type))->Call(0xf0, 0xa0, 0);
            }
        }
        if (param_3 == 1) {
            (*(unsigned int*)&this->pad_4e4[24]) = gDraft_70ad60_DAT_00c0fd74;
            return;
        }
        (*(unsigned int*)&this->pad_4e4[28]) = gDraft_70ad60_DAT_00c0fd74;
    }
}

void SetStatValue(int stat, float v); // 0x570900
class CUnk_70ad60_5bb660 {
public:
    void Func_5bb660(const char* name, int i); // 0x5bb660
};

// 0x71cd90
void CVehicle::Func_71cd90(char param_2) {
    int param_1 = (intptr_t)this;
    unsigned int* puVar1;
    int iVar2;
    unsigned int uVar3;
    unsigned int uVar4;
    int iVar5;
    int iVar6;

    iVar2 = gDraft_70ad60_DAT_00c100d0;
    if (param_2 != '\0') {
        param_2 = 0;
        SetStatValue(0x15, *(float*)&gDraft_70ad60__DAT_008a2444);
        ((CUnk_70ad60_5bb660*)(*(char**)(*(char**)(iVar2 + 0x480) + 4)))->Func_5bb660((const char*)&gDraft_70ad60_DAT_008b1f44, 1);
        Func_5bc1d0(iVar2, 0);
    } else {
        param_2 = 0x5f;
    }
    iVar5 = param_2;
    for (iVar6 = -1; iVar6 < (int)(unsigned int)this->m_nMaxPassengers; iVar6++) {
        if (((iVar6 != -1) || ((*(int*)&this->m_driver) == 0)) || ((*(int*)&this->m_driver) != iVar2)) {
            if ((&gDraft_70ad60_DAT_0095c8b0)[iVar5 * 0x14] == '\x01') {
                uVar3 = (uintptr_t)AddPed(5, iVar5, ((CPlaceable*)param_1)->GetPosition(), false);
                if (iVar6 == -1) {
                    if ((*(unsigned int**)&this->m_driver) != (unsigned int*)0x0) {
                        DRAFT_VCALL(DraftVfn1_70ad60, (int)(intptr_t)this->m_driver, 0)((void*)(int)(intptr_t)this->m_driver, 1);
                    }
                    Func_676970((CPed*)(uVar3), (CVehicle*)(param_1), 0, 1);
                } else {
                    puVar1 = *(unsigned int**)(param_1 + 0x464 + iVar6 * 4);
                    if (puVar1 != (unsigned int*)0x0) {
                        DRAFT_VCALL(DraftVfn1_70ad60, puVar1, 0)((void*)puVar1, 1);
                    }
                    uVar4 = Func_6758b0((CVehicle*)(param_1), iVar6);
                    Func_676970((CPed*)(uVar3), (CVehicle*)(param_1), uVar4, 0);
                }
            } else {
                RequestModel_408b00(iVar5, 8);
            }
        }
        iVar5 = param_2;
    }
    return;
}

// 0x71cfb0
unsigned int CDraft_70ad60::Func_71cfb0(int param_2) {
    int* param_1 = (int*)this;
    int iVar1;
    unsigned int uVar2;

    iVar1 = (param_2 - *param_1) / 0xa18;
    uVar2 = (unsigned int)((unsigned int)iVar1 >> 8);
    if ((-1 < iVar1) && (iVar1 < param_1[2])) {
        return CONCAT31(uVar2, ~(*(unsigned char*)(iVar1 + param_1[1]) >> 7)) & 0xffffff01;
    }
    return (unsigned int)uVar2 << 8;
}

// 0x71d280
int DraftFunc_70ad60_71d280(unsigned int param_1, int param_2) {
    unsigned char bVar1;
    int iVar2;
    int* piVar3;
    int iVar4;
    int iVar5;
    unsigned char* pbVar6;

    piVar3 = gDraft_70ad60_DAT_00c018ac;
    iVar4 = param_2 >> 8;
    iVar2 = *piVar3;
    int result = iVar4 * 0xa18 + iVar2;
    *(unsigned char*)(piVar3[1] + iVar4) = *(unsigned char*)(piVar3[1] + iVar4) & 0x7f;
    pbVar6 = (unsigned char*)(piVar3[1] + iVar4);
    *pbVar6 = *pbVar6 ^ (*pbVar6 ^ (unsigned char)param_2) & 0x7f;
    iVar5 = 0;
    piVar3[3] = 0;
    bVar1 = *(unsigned char*)piVar3[1];
    while ((bVar1 & 0x80) == 0) {
        iVar5 = iVar5 + 1;
        piVar3[3] = iVar5;
        bVar1 = *(unsigned char*)(piVar3[1] + iVar5);
    }
    return result;
}

// 0x71d3a0
unsigned int __fastcall DraftFunc_70ad60_71d3a0(int self, int /*edx*/, float param_1, float param_2, float param_3, unsigned int param_4, int param_5, float param_6, float param_7) {
    int selfSpill = self;
    float local_10;
    int yMax;
    int xMax;
    int rowOff;
    int xMin;
    float o[3];
    float v[6];
    unsigned int uVar1;
    unsigned int uVar4;
    unsigned int uVar6;
    int iVar5;
    int yMin;
    int x;
    int y;
    char cVar2;

    local_10 = -param_6;
    v[0] = local_10;
    v[1] = local_10;
    v[2] = local_10;
    v[3] = param_6;
    v[4] = param_6;
    v[5] = param_6;
    switch ((short)param_5) {
        case -1:
        case 1:
            v[0] = -*(float*)&gDraft_70ad60__DAT_0094ba2c;
            v[3] = *(float*)&gDraft_70ad60__DAT_0094ba2c;
            break;
        case -2:
        case 2:
            v[1] = -*(float*)&gDraft_70ad60__DAT_0094ba2c;
            v[4] = *(float*)&gDraft_70ad60__DAT_0094ba2c;
            break;
        case -3:
        case 3:
            v[2] = -*(float*)&gDraft_70ad60__DAT_0094ba2c;
            v[5] = *(float*)&gDraft_70ad60__DAT_0094ba2c;
    }
    v[0] = param_1 + v[0];
    v[1] = param_2 + v[1];
    v[2] = param_3 + v[2];
    v[3] = param_1 + v[3];
    v[4] = param_2 + v[4];
    v[5] = param_3 + v[5];
    ((CBox_40ffa0*)((intptr_t)&gDraft_70ad60_DAT_00cb93f8))->Set(*(CVector*)&v[0], *(CVector*)&v[3]);
    ((CColSphere*)((intptr_t)&gDraftObj_cb9410))->Set(param_6, *(CVector*)&param_1);
    gDraft_70ad60__DAT_00cb9424 = &gDraft_70ad60_DAT_00cb9428;
    ((CColSphere*)((intptr_t)&gDraft_70ad60_DAT_00cb9324))->Set_41aa80(param_6, *(CVector*)&param_1, 0, 0, 0xff);
    uVar1 = param_4;
    gDraft_70ad60__DAT_00cb9430 = &gDraft_70ad60_DAT_00cb9324;
    *(unsigned short*)&gDraft_70ad60_DAT_00cb9428 = 1;
    MultiplyMatrixWithVector((CVector*)(o), (CMatrix*)(param_4), (CVector*)(&param_1));
    *((unsigned char*)&param_4 + 3) = 0;
    local_10 = (float)(((o[0] - param_6) / gDraft_70ad60__DAT_008a1d38) + gDraft_70ad60__DAT_008a1d30);
    local_10 = (float)floor((double)local_10);
    xMin = (int)local_10;
    if (xMin < 0) {
        xMin = 0;
    }
    local_10 = (float)(((o[1] - param_6) / gDraft_70ad60__DAT_008a1d38) + gDraft_70ad60__DAT_008a1d30);
    local_10 = (float)floor((double)local_10);
    yMin = (int)local_10;
    if (yMin < 0) {
        yMin = 0;
    }
    local_10 = (float)(((o[0] + param_6) / gDraft_70ad60__DAT_008a1d38) + gDraft_70ad60__DAT_008a1d30);
    local_10 = (float)floor((double)local_10);
    xMax = (int)local_10;
    if (0x77 < xMax) {
        xMax = 0x78;
    }
    param_6 = (float)(((o[1] + param_6) / gDraft_70ad60__DAT_008a1d38) + gDraft_70ad60__DAT_008a1d30);
    param_6 = (float)floor((double)param_6);
    yMax = (int)param_6;
    if (0x77 < yMax) {
        yMax = 0x78;
    }
    if (gDraft_70ad60_DAT_00c100c0 < 0xffff) {
        gDraft_70ad60_DAT_00c100c0 = gDraft_70ad60_DAT_00c100c0 + 1;
    } else {
        ClearScanCodes();
        gDraft_70ad60_DAT_00c100c0 = 1;
    }
    y = yMin;
    if (y <= yMax) {
        do {
            if (xMin <= xMax) {
                rowOff = (y & 0xf) << 4;
                x = xMin;
                do {
                    uVar4 = (x < 1 ? 0 : x);
                    if (0x76 < (int)uVar4) {
                        uVar4 = 0x77;
                    }
                    uVar6 = (y < 1 ? 0 : y);
                    if (0x76 < (int)uVar6) {
                        uVar6 = 0x77;
                    }
                    iVar5 = (x & 0xf) + rowOff;
                    cVar2 = (char)((CDraft_70ad60*)selfSpill)->Func_715180((unsigned int*)(&gDraft_70ad60_DAT_00c103f0 + (uVar4 + uVar6 * 0x78) * 2), (intptr_t)&gDraft_70ad60_DAT_00cb93f8, (float*)uVar1, draft_p2f((void*)param_5), param_7);
                    if (cVar2 != '\0') {
                        *((unsigned char*)&param_4 + 3) = 1;
                    }
                    cVar2 = (char)((CDraft_70ad60*)selfSpill)->Func_715180((unsigned int*)(&gDraft_70ad60_DAT_00c2c5f0 + iVar5 * 3), (intptr_t)&gDraft_70ad60_DAT_00cb93f8, (float*)uVar1, draft_p2f((void*)param_5), param_7);
                    if (cVar2 != '\0') {
                        *((unsigned char*)&param_4 + 3) = 1;
                    }
                    cVar2 = (char)((CDraft_70ad60*)selfSpill)->Func_715180((unsigned int*)(&gDraft_70ad60_DAT_00c2c5f4 + iVar5 * 3), (intptr_t)&gDraft_70ad60_DAT_00cb93f8, (float*)uVar1, draft_p2f((void*)param_5), 0.0f);
                    if (cVar2 != '\0') {
                        *((unsigned char*)&param_4 + 3) = 1;
                    }
                    cVar2 = (char)((CDraft_70ad60*)selfSpill)->Func_715180((unsigned int*)(&gDraft_70ad60_DAT_00c2c5f8 + iVar5 * 3), (intptr_t)&gDraft_70ad60_DAT_00cb93f8, (float*)uVar1, draft_p2f((void*)param_5), param_7);
                    if (cVar2 != '\0') {
                        *((unsigned char*)&param_4 + 3) = 1;
                    }
                    x = x + 1;
                } while (x <= xMax);
                x = xMin;
            }
            y = y + 1;
        } while (y <= yMax);
    }
    gDraft_70ad60__DAT_00cb9430 = (unsigned char*)0x0;
    gDraft_70ad60__DAT_00cb9424 = (unsigned char*)0x0;
    *(unsigned short*)&gDraft_70ad60_DAT_00cb9428 = 0;
    return *((unsigned char*)&param_4 + 3);
}

// 0x71d8c0
void __fastcall DraftFunc_70ad60_71d8c0(int param_1) {
    char cVar1;
    short sVar2;
    unsigned short uVar3;
    unsigned int uVar4;
    short* psVar5;
    int iVar6;
    unsigned int uVar7;
    unsigned int uVar8;
    unsigned int local_20;
    int local_1c;
    int local_18;
    unsigned int local_14;
    int local_10;
    short* local_c;
    int local_8;

    local_c = (short*)(param_1 + 0x43a);
    local_10 = 0xf;
    do {
        if (*local_c != -1) {
            uVar7 = (unsigned int)*local_c;
            *local_c = -1;
            iVar6 = (&gDraft_70ad60_DAT_00b12818)[uVar7];
            local_8 = -1;
            cVar1 = ((CDraftObj_70ad60*)((int)param_1))->DraftCall_70ad60_70d270(uVar7, *(unsigned short*)(iVar6 + 0x12) >> 10 & 0x1f, &local_8);
            if (cVar1 == '\0') {
                sVar2 = ((CDraftObj_70ad60*)((intptr_t)&gUpgradeLinks))->DraftCall_70ad60_4d1700(uVar7);
                local_18 = (int)sVar2;
                uVar3 = *(unsigned short*)(iVar6 + 0x12);
                uVar8 = uVar3 >> 10 & 0x1f;
                if ((uVar3 & 0x100) == 0) {
                    local_8 = ((CVehUpg_70d*)param_1)->Func_70d7f0(uVar8);
                    ((CVehicle*)((int)param_1))->Func_719c90(uVar7, uVar8);
                } else {
                    uVar4 = (uintptr_t)DraftCall_70ad60_4cf420(*(void**)(param_1 + 0x18), uVar8);
                    local_1c = 0;
                    local_20 = uVar8;
                    DraftCall_70ad60_825a10(uVar4, DraftCall_70ad60_70d640, &local_20);
                    if (local_1c == 0) {
                        local_8 = -1;
                    } else {
                        local_8 = DraftCall_70ad60_7668d0(local_1c);
                    }
                    ((CVehicle*)((int)param_1))->Func_70d9c0(uVar7, uVar8);
                    if (uVar8 == 2) {
                        local_14 = *(unsigned int*)((&gDraft_70ad60_DAT_00b12818)[*(short*)(param_1 + 0x22)] + 0x40);
                        *(unsigned int*)(param_1 + 0x458) = local_14;
                        ((CVehicle*)((int)param_1))->Func_70d9c0(uVar7, 5);
                        ((CVehicle*)((int)param_1))->Func_70d9c0(uVar7, 4);
                        ((CVehicle*)((int)param_1))->Func_70d9c0(uVar7, 7);
                        if (*(int*)(param_1 + 0x594) == 0) {
                            if (uVar7 == gDraft_70ad60_DAT_0093ffe4) {
                                *(unsigned int*)(param_1 + 0x38c) = *(unsigned int*)(param_1 + 0x38c) | 0x100000;
                            } else if ((*(unsigned int*)(*(int*)(param_1 + 900) + 0xd0) & 0x100000) == 0) {
                                *(unsigned int*)(param_1 + 0x38c) = *(unsigned int*)(param_1 + 0x38c) & 0xffefffff;
                            }
                        }
                    }
                }
                if (local_18 != -1) {
                    uVar3 = *(unsigned short*)((&gDraft_70ad60_DAT_00b12818)[local_18] + 0x12) >> 10 & 0x1f;
                    if ((*(unsigned short*)((&gDraft_70ad60_DAT_00b12818)[local_18] + 0x12) & 0x100) == 0) {
                        ((CVehicle*)((int)param_1))->Func_719c90(local_18, uVar3);
                    } else {
                        ((CVehicle*)((int)param_1))->Func_70d9c0(local_18, uVar3);
                    }
                }
            }
            psVar5 = (short*)(param_1 + 0x43a);
            iVar6 = 0xf;
            do {
                if (*psVar5 == local_8) {
                    *psVar5 = -1;
                LAB_0071da79:
                    *psVar5 = (short)uVar7;
                    uVar7 = 0xffffffff;
                } else if (*psVar5 == -1) goto LAB_0071da79;
                psVar5 = psVar5 + 1;
                iVar6 = iVar6 + -1;
            } while (iVar6 != 0);
        }
        local_c = local_c + 1;
        local_10 = local_10 + -1;
        if (local_10 == 0) {
            return;
        }
    } while (true);
}

// 0x71df20
int CVehicle::Func_71df20(unsigned char param_2) {
    int param_1 = (intptr_t)this;
    int iVar1;
    int* piVar2;

    ((CVehicle*)this)->CVehicle::~CVehicle();
    if ((param_2 & 1) != 0) {
        piVar2 = gDraft_70ad60_DAT_00c018ac;
        iVar1 = (param_1 - *gDraft_70ad60_DAT_00c018ac) / 0xa18;
        *(unsigned char*)(gDraft_70ad60_DAT_00c018ac[1] + iVar1) = *(unsigned char*)(gDraft_70ad60_DAT_00c018ac[1] + iVar1) | 0x80;
        if (iVar1 < piVar2[3]) {
            piVar2[3] = iVar1;
        }
        return param_1;
    }
    return param_1;
}

void WorldRemove(char* e); // 0x57c480
// takes the pool entry in ecx (edx unused): moves it from the used list to the free list, removes its
// world entity and clears the entry's slot count
// 0x71e5a0
void __fastcall DraftFunc_70ad60_71e5a0(CListNode_4b0300* e, int unused) {
    gEntryUsed_cbbfd4.Remove(e);
    gEntryFree_cbbfc8.AddToFront(e);
    // e is a CEntryPool_71e entry (the pool's lists link them; the ctor 0x71e570 clears +0x8)
    CNode_71e570* n = (CNode_71e570*)e;
    WorldRemove((char*)n->field_8);
    char* o = (char*)n->field_8;
    if (o) {
        char* vt = *(char**)o;
        ((void(__fastcall*)(char*, char*, int))(*(void**)vt))(o, vt, 1);
    }
    n->field_8 = 0;
    unsigned short dec = 0xffff;
    *(unsigned short*)&g_c41b10 += dec;
}

// 0x71e5f0 target: ??0CEntryPool_71e@@QAE@XZ
CEntryPool_71e::CEntryPool_71e() {}

// 0x71e660 target: ??1CEntryPool_71e@@QAE@XZ
CEntryPool_71e::~CEntryPool_71e() {}

// 0x71e710
void __fastcall DraftFunc_70ad60_71e710(int param_1) {
    CListNode_4b0300* node = *(CListNode_4b0300**)(param_1 + 0x1a0c);
    while (node != 0) {
        CListNode_4b0300* next = node->next;
        gEntryUsed_cbbfd4.Remove(node);
        gEntryFree_cbbfc8.AddToFront(node);
        WorldRemove((CEntity*)((CNode_71e570*)node)->field_8);
        unsigned int* code = (unsigned int*)((CNode_71e570*)node)->field_8;
        if (code) {
            (*(void(__stdcall**)(int)) * code)(1); // slot 0 is stdcall (callee pops)
        }
        ((CNode_71e570*)node)->field_8 = 0;
        *(unsigned short*)&gDraft_70ad60_DAT_00c41b10 += 0xffff;
        node = next;
    }
    ((CUnk_4b02b2*)(param_1 + 0x1a00))->Func_4b03c0();
}

extern double gDraft_70ad60__DAT_008a1d08; // 0x8a1d08
// 0x71e790
int __fastcall DraftFunc_70ad60_71e790(unsigned int param_1) {
    int iVar2;

    // the 853e30 helper takes its double from st0 (no arguments pushed)
    int r = DraftCall_70ad60_853e0c() & 0xffff;
    float f = (float)(r * gDraft_70ad60__DAT_008a1cf8);
    double d = f * gDraft_70ad60__DAT_008a2228;
    iVar2 = (int)d;
    if (iVar2 < 0x50) {
        r = DraftCall_70ad60_853e0c() & 0xffff;
        f = (float)(r * gDraft_70ad60__DAT_008a1cf8);
        d = f * gDraft_70ad60__DAT_008a2220;
        return (int)d;
    }
    if (iVar2 < 0x5a) {
        r = DraftCall_70ad60_853e0c() & 0xffff;
        f = (float)(r * gDraft_70ad60__DAT_008a1cf8);
        d = f * gDraft_70ad60__DAT_008a1d08;
        return 3 - (int)d;
    }
    return (iVar2 >= 0x61) + 5;
}

// 0x71e840
int CEntryPool_71e::Func_71e840(int count) {
    int done = 0;
    CListNode_4b0300* cur = this->usedList.head;
    CListNode_4b0300* next;
    while (cur != 0) {
        next = cur->next;
        CNode_71e570* n = (CNode_71e570*)cur;
        if ((*(unsigned int*)((char*)n->field_8 + 0x1c) & 0x20000) != 0 &&
            n->field_1c != 0) {
            gEntryUsed_cbbfd4.Remove(cur);
            gEntryFree_cbbfc8.AddToFront(cur);
            WorldRemove((char*)n->field_8);
            if (n->field_8 != 0)
                ((CDeletable_71e*)n->field_8)->Delete(1);
            n->field_8 = 0;
            *(unsigned short*)&gDraft_70ad60_DAT_00c41b10 += 0xffff;
            done++;
            if (done >= count)
                break;
        }
        cur = next;
    }
    return done;
}

// 0x71e8c0
bool CNode_71e570::Func_71e8c0(int param_2, CVector* p, void* leader, float param_5, float param_6) {
    float* param_3 = (float*)p;
    int param_4 = (intptr_t)leader;
    int param_1 = (intptr_t)this;
    void* ExceptionList = 0;
    unsigned int* puVar1;
    float fVar2;
    float fVar3;
    unsigned int uVar4;
    int iVar5;
    unsigned char** ppuVar6;
    unsigned short** ppuVar7;
    double fVar8;
    unsigned short* local_54[2];
    float local_4c;
    unsigned int local_44;
    unsigned int local_40;
    unsigned int local_3c;
    unsigned int local_38;
    float local_28;
    float local_24;
    float local_20;
    float local_1c;
    float local_18;
    float local_14;
    void* local_10;
    unsigned char* puStack_c;
    unsigned int local_8;

    local_8 = 0xffffffff;
    puStack_c = &gDraft_70ad60_LAB_00898b5b;
    local_10 = ExceptionList;
    if (0x95 < gDraft_70ad60_DAT_00c41b10) {
        return 0;
    }
    ppuVar6 = &gDraft_70ad60_PTR_DAT_0094bbf8 + param_2 * 0xb;
    ppuVar7 = local_54;
    for (iVar5 = 0xb; iVar5 != 0; iVar5 = iVar5 + -1) {
        *ppuVar7 = (unsigned short*)*ppuVar6;
        ppuVar6 = ppuVar6 + 1;
        ppuVar7 = ppuVar7 + 1;
    }
    ExceptionList = &local_10;
    if (param_4 == 0) {
        fVar3 = (param_5 - param_6) + (float)gDraft_70ad60__DAT_008a1f70;
        fVar2 = param_5 - (float)gDraft_70ad60__DAT_008a1d38;
        if (fVar2 < fVar3) {
            fVar2 = fVar3;
        }
        if (param_5 - local_4c < fVar2) {
            ExceptionList = local_10;
            return 0;
        }
        ExceptionList = &local_10;
        iVar5 = DraftCall_70ad60_853e0c();
        param_3[2] = fVar2 + ((float)iVar5 / (float)gDraft_70ad60__DAT_008a1f20) * ((param_5 - local_4c) - fVar2);
    }
    *(unsigned char*)(gDraft_70ad60_DAT_00c018b4 + 0x11) = 1;
    local_8 = 0;
    uVar4 = (uintptr_t)new CObject(*local_54[0], false);
    (*(unsigned int*)&this->field_8) = uVar4;
    *(unsigned char*)(gDraft_70ad60_DAT_00c018b4 + 0x11) = 0;
    local_8 = 0xffffffff;
    if (this->field_8 == 0) {
        ExceptionList = local_10;
        return 0;
    }
    *(unsigned char*)(this->field_8 + 0x2f) = (unsigned char)gDraft_70ad60_DAT_00bffbe4;
    DRAFT_VCALL(DraftVfn1_70ad60, this->field_8, 0x10)((void*)this->field_8, 1);
    puVar1 = (unsigned int*)(this->field_8 + 0x1c);
    *puVar1 = *puVar1 | 0x100000;
    puVar1 = (unsigned int*)(this->field_8 + 0x40);
    *puVar1 = *puVar1 & 0xfffffffd;
    puVar1 = (unsigned int*)(this->field_8 + 0x1c);
    *puVar1 = *puVar1 & 0xfffffffe;
    *(unsigned char*)(this->field_8 + 0x13c) = 5;
    if ((param_2 == 3) || (param_2 == 4)) {
        puVar1 = (unsigned int*)(this->field_8 + 0x1c);
        *puVar1 = *puVar1 | 0x4000;
    }
    this->pad_c[0] = (char)param_2;
    (*(int*)&this->pad_c[16]) = param_4;
    (*(unsigned char*)&this->pad_c[1]) = 0;
    if (param_4 == 0) {
        (*(unsigned int*)&this->pad_c[28]) = 0;
        (*(unsigned int*)&this->pad_c[24]) = 0;
        (*(unsigned int*)&this->pad_c[20]) = 0;
        ((CPlaceable*)(this->field_8))->SetPosnV((CVector*)(param_3));
        iVar5 = DraftCall_70ad60_853e0c();
        (*(float*)&this->pad_c[32]) =
            ((float)iVar5 / (float)gDraft_70ad60__DAT_008a1f20) * (float)gDraft_70ad60__DAT_008a1fb0 - (float)gDraft_70ad60__DAT_008a1fa8;
    } else {
        iVar5 = DraftCall_70ad60_853e0c();
        local_1c = ((float)iVar5 / (float)gDraft_70ad60__DAT_008a1f20 + (float)iVar5 / (float)gDraft_70ad60__DAT_008a1f20) -
                   (float)gDraft_70ad60__DAT_008a1dc0;
        iVar5 = DraftCall_70ad60_853e0c();
        local_18 = ((float)iVar5 / (float)gDraft_70ad60__DAT_008a1f20 + (float)iVar5 / (float)gDraft_70ad60__DAT_008a1f20) -
                   (float)gDraft_70ad60__DAT_008a1dc0;
        iVar5 = DraftCall_70ad60_853e0c();
        local_14 = (float)iVar5 / (float)gDraft_70ad60__DAT_008a1f20 - (float)gDraft_70ad60__DAT_008a1dd0;
        fVar8 = (double)RandomFloat(*(float*)&local_44, *(float*)&local_40);
        fVar2 = (float)fVar8;
        local_1c = *param_3 + fVar2 * local_1c;
        local_18 = fVar2 * local_18 + param_3[1];
        local_14 = param_3[2] + fVar2 * local_14;
        local_28 = *param_3 - local_1c;
        local_24 = param_3[1] - local_18;
        local_20 = param_3[2];
        (*(float*)&this->pad_c[20]) = local_28;
        local_20 = local_20 - local_14;
        (*(float*)&this->pad_c[24]) = local_24;
        (*(float*)&this->pad_c[28]) = local_20;
        ((CPlaceable*)(this->field_8))->SetPosnV((CVector*)(&local_1c));
        if (*(int*)(*(int*)(param_4 + 8) + 0x14) == 0) {
            (*(unsigned int*)&this->pad_c[32]) = *(unsigned int*)(*(int*)(param_4 + 8) + 0x10);
            local_38 = *(unsigned int*)(param_4 + 0x14);
        } else {
            fVar8 = (double)DraftCall_70ad60_8547ea();
            (*(float*)&this->pad_c[32]) = (float)fVar8;
            local_38 = *(unsigned int*)(param_4 + 0x14);
        }
    }
    fVar8 = (double)RandomFloat(*(float*)&local_3c, *(float*)&local_38);
    (*(float*)&this->pad_c[8]) = (float)fVar8;
    (*(unsigned char*)&this->pad_c[2]) = 0;
    (*(unsigned char*)&this->pad_c[36]) = 1;
    if (*(int*)(this->field_8 + 0x14) == 0) {
        *(unsigned int*)(this->field_8 + 0x10) = (*(unsigned int*)&this->pad_c[32]);
    } else {
        ((CMatrix*)*(int*)(this->field_8 + 0x14))->SetRotateZOnly((*(float*)&this->pad_c[32]));
    }
    iVar5 = *(int*)(this->field_8 + 0x18);
    if (iVar5 != 0) {
        iVar5 = *(int*)(iVar5 + 4) + 0x10;
        if (*(int*)(this->field_8 + 0x14) == 0) {
            ((CSimpleTransform*)(this->field_8 + 4))->UpdateRwMatrix((float*)(iVar5));
        } else {
            ((CMatrix*)*(int*)(this->field_8 + 0x14))->UpdateRwMatrix((float*)(iVar5));
        }
    }
    ((CEntity*)(this->field_8))->UpdateRwFrame();
    WorldAdd((CEntity*)((*(unsigned int*)&this->field_8)));
    gDraft_70ad60_DAT_00c41b10 = gDraft_70ad60_DAT_00c41b10 + 1;
    ExceptionList = local_10;
    return 1;
}

// 0x71ec60
bool CEntryPool_71e::Func_71ec60(int type, CVector p) {
    int param_1 = (intptr_t)this;
    unsigned int param_2 = type;
    int iVar1;
    int iVar2;
    float fVar3;
    float fVar4;
    float* pfVar5;
    int iVar6;
    unsigned char** ppuVar7;
    float local_3c[14];

    iVar1 = (*(int*)&this->usedList.head);
    ppuVar7 = &gDraft_70ad60_PTR_DAT_0094bbf8 + param_2 * 0xb;
    pfVar5 = local_3c;
    for (iVar6 = 0xb; iVar6 != 0; iVar6 = iVar6 + -1) {
        *pfVar5 = draft_p2f(*ppuVar7);
        ppuVar7 = ppuVar7 + 1;
        pfVar5 = pfVar5 + 1;
    }
    do {
        do {
            iVar6 = iVar1;
            if (iVar6 == 0) {
                return 1;
            }
            iVar1 = *(int*)(iVar6 + 4);
        } while ((*(unsigned char*)(iVar6 + 0xc) != param_2) || (*(int*)(iVar6 + 0x1c) != 0));
        iVar2 = *(int*)(*(int*)(iVar6 + 8) + 0x14);
        if (iVar2 == 0) {
            pfVar5 = (float*)(*(int*)(iVar6 + 8) + 4);
        } else {
            pfVar5 = (float*)(iVar2 + 0x30);
        }
        fVar4 = (p.y - pfVar5[1]) * (p.y - pfVar5[1]) +
                (p.x - *pfVar5) * (p.x - *pfVar5) + 0.0;
        fVar3 = local_3c[3] * local_3c[3];
    } while (fVar4 >= fVar3);
    return 0; // inside the radius (the draft returned the x87 flags)
}

// 0x71ee20
void CNode_71e570::Func_71ee20(float param_2) {
    int param_1 = (intptr_t)this;
    float fVar1;
    float fVar2;
    unsigned char uVar3;
    char cVar4;
    unsigned short uVar5;
    unsigned short uVar6;
    int iVar7;
    float* pfVar8;
    float* pfVar9;
    int iVar10;
    unsigned char** ppuVar11;
    unsigned int* puVar12;
    unsigned short in_FPUControlWord;
    double fVar13;
    unsigned char local_98[16];
    unsigned int local_88;
    unsigned int local_84;
    unsigned int local_6c[11];
    float local_58;
    float local_54;
    float local_4c;
    float local_48;
    float local_44;
    unsigned char local_40[12];
    float local_34;
    float local_30;
    float local_2c;
    float local_28;
    float local_24;
    float local_20;
    float local_1c;
    float local_18;
    float local_14;
    float local_10;
    float local_c;
    float local_8;

    iVar7 = (*(int*)&this->pad_c[16]);
    ppuVar11 = &gDraft_70ad60_PTR_DAT_0094bbf8 + (unsigned int)(*(unsigned char*)&this->pad_c[0]) * 0xb;
    puVar12 = local_6c;
    for (iVar10 = 0xb; iVar10 != 0; iVar10 = iVar10 + -1) {
        *puVar12 = (uintptr_t)*ppuVar11;
        ppuVar11 = ppuVar11 + 1;
        puVar12 = puVar12 + 1;
    }
    if (iVar7 != 0) {
        iVar7 = *(int*)(iVar7 + 8);
        iVar10 = *(int*)(iVar7 + 0x14);
        if (iVar10 == 0) {
            pfVar8 = (float*)(iVar7 + 4);
        } else {
            pfVar8 = (float*)(iVar10 + 0x30);
        }
        local_1c = (*(float*)&this->pad_c[20]) + *pfVar8;
        local_18 = (*(float*)&this->pad_c[24]) + pfVar8[1];
        local_14 = (*(float*)&this->pad_c[28]) + pfVar8[2];
        iVar7 = *(int*)(this->field_8 + 0x14);
        if (iVar7 == 0) {
            pfVar8 = (float*)(this->field_8 + 4);
        } else {
            pfVar8 = (float*)(iVar7 + 0x30);
        }
        local_30 = local_18 - pfVar8[1];
        local_2c = local_14 - pfVar8[2];
        local_34 = local_1c - *pfVar8;
        local_10 = local_30;
        local_c = local_2c;
        fVar13 = (double)((CVector*)&local_34)->NormaliseAndMag();
        local_10 = (float)fVar13;
        if (0.0 < local_10) {
            fVar13 = (double)GetRadianAngleBetweenPoints_54cae0(local_34, local_30, 0, 0);
            local_c = (float)fVar13;
            fVar13 = (double)LimitAngle(local_c);
            local_c = (float)fVar13;
            if (*(int*)(this->field_8 + 0x14) == 0) {
                *(float*)(this->field_8 + 0x10) = local_c;
            } else {
                ((CMatrix*)*(int*)(this->field_8 + 0x14))->SetRotateZOnly(local_c);
            }
        }
        uVar5 = DraftCall_70ad60_853e0c();
        local_c = (float)uVar5 * (float)gDraft_70ad60__DAT_008a1cf8;
        iVar7 = DraftCall_70ad60_853e30();
        if (iVar7 < 5) {
            local_8 = *(float*)((*(int*)&this->pad_c[16]) + 0x14);
            iVar7 = DraftCall_70ad60_853e0c();
            (*(float*)&this->pad_c[8]) =
                (local_8 - local_54) * ((float)iVar7 / (float)gDraft_70ad60__DAT_008a1f20) + local_54;
        }
        local_c = (*(float*)&this->pad_c[8]);
        if ('\0' < *(char*)((*(int*)&this->pad_c[16]) + 0xe)) {
            local_c = *(float*)((*(int*)&this->pad_c[16]) + 0x18);
        }
        if (gDraft_70ad60__DAT_008a1f38 < local_10) {
            local_8 = local_10 - (float)gDraft_70ad60__DAT_008a1f70;
            local_c = local_8 * (float)gDraft_70ad60__DAT_008a2298 * local_c;
        }
        iVar7 = this->field_8;
        if (*(int*)(iVar7 + 0x14) == 0) {
            pfVar8 = (float*)(iVar7 + 4);
        } else {
            pfVar8 = (float*)(*(int*)(iVar7 + 0x14) + 0x30);
        }
        fVar1 = local_10 - (float)gDraft_70ad60__DAT_008a1ef0;
        local_1c = *pfVar8;
        local_18 = pfVar8[1];
        local_14 = pfVar8[2];
        fVar2 = 0.0;
        if (0.0 < fVar1) {
            fVar2 = fVar1;
        }
        param_2 = local_c * param_2;
        if ((fVar2 <= param_2) && (param_2 = 0.0, 0.0 < fVar1)) {
            param_2 = fVar1;
        }
        pfVar8 = (float*)((CPlaceable*)(intptr_t)this->field_8)->GetForward((CVector*)local_40);
        local_28 = param_2 * *pfVar8;
        local_24 = pfVar8[1] * param_2;
        local_20 = param_2 * pfVar8[2];
        local_1c = local_28 + local_1c;
        local_18 = local_18 + local_24;
        local_14 = local_14 + local_20;
        if (*(int*)(iVar7 + 0x14) == 0) {
            *(float*)(iVar7 + 4) = local_1c;
            *(float*)(iVar7 + 8) = local_18;
            *(float*)(iVar7 + 0xc) = local_14;
        } else {
            *(float*)(*(int*)(iVar7 + 0x14) + 0x30) = local_1c;
            *(float*)(*(int*)(iVar7 + 0x14) + 0x34) = local_18;
            *(float*)(*(int*)(iVar7 + 0x14) + 0x38) = local_14;
        }
        if (local_58 * (float)gDraft_70ad60__DAT_008a1f28 < local_10) {
            (*(unsigned int*)&this->pad_c[16]) = 0;
        }
        goto LAB_0071f629;
    }
    local_c = (float)((unsigned int)local_c & 0xffffff);
    if ((this->pad_c[36] == '\0') && (this->pad_c[2] == '\0')) {
        iVar7 = DraftCall_70ad60_853e0c();
        local_8 = ((float)iVar7 / (float)gDraft_70ad60__DAT_008a1f20) * 1.0 + 0.0;
        if (local_8 < local_48) {
            fVar13 = (double)RandomFloat(gDraft_70ad60__DAT_008bd9a4, gDraft_70ad60__DAT_008a3610);
            (*(float*)&this->pad_c[32]) = (float)fVar13;
            local_c = (float)CONCAT13(1, (unsigned int)local_c);
        }
    }
    iVar7 = *(int*)(this->field_8 + 0x14);
    if (iVar7 == 0) {
        pfVar8 = (float*)(this->field_8 + 4);
    } else {
        pfVar8 = (float*)(iVar7 + 0x30);
    }
    local_1c = *pfVar8;
    local_18 = pfVar8[1];
    local_14 = pfVar8[2];
    uVar5 = DraftCall_70ad60_853e0c();
    local_8 = (float)uVar5 * (float)gDraft_70ad60__DAT_008a1cf8;
    if ((0.0 < local_44) &&
        (((local_8 = (float)DraftCall_70ad60_853e30(), (float)(int)local_8 < gDraft_70ad60__DAT_008a1f80 ||
                                                           ((*(unsigned char*)((char*)&(local_c) + 3)) != '\0')) ||
          (this->pad_c[36] != '\0')))) {
        iVar7 = this->field_8;
        pfVar8 = (float*)((CPlaceable*)(intptr_t)this->field_8)->GetForward((CVector*)local_40);
        iVar10 = *(int*)(iVar7 + 0x14);
        if (iVar10 == 0) {
            pfVar9 = (float*)(iVar7 + 4);
        } else {
            pfVar9 = (float*)(iVar10 + 0x30);
        }
        local_24 = pfVar9[1] + pfVar8[1] * local_44;
        local_20 = pfVar9[2] + local_44 * pfVar8[2];
        local_28 = local_44 * *pfVar8 + *pfVar9;
        local_10 = local_20;
        local_8 = local_24;
        cVar4 = ProcessLineOfSight((CVector*)(&local_1c), (CVector*)(&local_28), local_98, (CEntity**)(&local_10), 1, 0, 0, 0, 0, 0, 0, 0);
        if (cVar4 == '\0') {
            (*(unsigned char*)&this->pad_c[36]) = 0;
        } else {
            fVar13 = (double)GetRadianAngleBetweenPoints_54cae0(*(float*)&local_88, *(float*)&local_84, 0, 0);
            local_8 = (float)fVar13;
            fVar13 = (double)LimitAngle(local_8);
            (*(float*)&this->pad_c[32]) = (float)fVar13;
            (*(unsigned char*)&this->pad_c[36]) = 1;
        }
    }
    iVar7 = this->field_8;
    if (*(int*)(iVar7 + 0x14) == 0) {
        local_c = *(float*)(iVar7 + 0x10);
    } else {
        fVar13 = (double)DraftCall_70ad60_8547ea();
        local_c = (float)fVar13;
    }
    if ((*(float*)&this->pad_c[32]) <= local_c + (float)gDraft_70ad60__DAT_008a1fa8) {
        if ((*(float*)&this->pad_c[32]) < local_c - (float)gDraft_70ad60__DAT_008a1fa8) {
            fVar1 = (*(float*)&this->pad_c[32]) + (float)gDraft_70ad60__DAT_008a1fb0;
            goto LAB_0071f2d4;
        }
    } else {
        fVar1 = (*(float*)&this->pad_c[32]) - (float)gDraft_70ad60__DAT_008a1fb0;
    LAB_0071f2d4:
        (*(float*)&this->pad_c[32]) = fVar1;
    }
    local_8 = (*(float*)&this->pad_c[32]) - local_c;
    local_10 = local_8;
    if (local_8 < 0.0) {
        local_10 = -local_8;
    }
    if (local_4c < local_10) {
        if (local_8 < 0.0) {
            local_c = local_c - local_4c;
        } else {
            local_c = local_4c + local_c;
        }
    }
    if (*(int*)(iVar7 + 0x14) == 0) {
        *(float*)(iVar7 + 0x10) = local_c;
    } else {
        ((CMatrix*)*(int*)(iVar7 + 0x14))->SetRotateZOnly(local_c);
    }
    if (this->pad_c[36] == '\0') {
        iVar7 = (intptr_t)FindPlayerPed(0);
        if (*(int*)(iVar7 + 0x14) == 0) {
            pfVar8 = (float*)(iVar7 + 4);
        } else {
            pfVar8 = (float*)(*(int*)(iVar7 + 0x14) + 0x30);
        }
        local_24 = local_18 - pfVar8[1];
        local_20 = local_14 - pfVar8[2];
        local_28 = local_1c - *pfVar8;
        local_10 = local_20;
        local_8 = local_24;
        fVar13 = (double)((CVector*)&local_28)->NormaliseAndMag();
        if (fVar13 < (double)gDraft_70ad60__DAT_008a2240) {
            uVar5 = DraftCall_70ad60_853e0c();
            local_8 = (float)uVar5 * (float)gDraft_70ad60__DAT_008a1cf8;
            cVar4 = DraftCall_70ad60_853e30();
            this->pad_c[2] = '#' - cVar4;
            (*(unsigned short*)&this->pad_c[4]) = 0;
            uVar5 = DraftCall_70ad60_853e0c();
            local_c = (float)CONCAT22(in_FPUControlWord, (unsigned short)local_c);
            local_8 = (float)(int)ROUND((float)uVar5 * (float)gDraft_70ad60__DAT_008a1cf8 * (float)gDraft_70ad60__DAT_008a3050);
            (*(short*)&this->pad_c[6]) = (*(unsigned short*)((char*)&(local_8) + 0)) + 2000;
            fVar13 = (double)GetRadianAngleBetweenPoints_54cae0(local_28, local_24, 0, 0);
            local_8 = (float)fVar13;
            fVar13 = (double)LimitAngle(local_8);
            local_10 = (float)fVar13;
            cVar4 = this->pad_c[0];
            (*(float*)&this->pad_c[32]) = local_10;
            local_8 = local_10;
            if (((cVar4 == '\0') || (cVar4 == '\x01')) || (cVar4 == '\x02')) {
                if (*(int*)(this->field_8 + 0x14) == 0) {
                    *(float*)(this->field_8 + 0x10) = local_10;
                } else {
                    ((CMatrix*)*(int*)(this->field_8 + 0x14))->SetRotateZOnly(local_10);
                }
            }
        }
    } else if (this->pad_c[2] == '\0') {
        uVar5 = DraftCall_70ad60_853e0c();
        local_8 = (float)uVar5 * (float)gDraft_70ad60__DAT_008a1cf8;
        iVar7 = DraftCall_70ad60_853e30();
        if (iVar7 < 8) {
            uVar3 = RandomRange(5, 0xf);
            (*(unsigned char*)&this->pad_c[2]) = uVar3;
            (*(unsigned short*)&this->pad_c[4]) = 0;
            uVar6 = RandomRange(1000, 0x9c4);
            (*(unsigned short*)&this->pad_c[6]) = uVar6;
        }
    }
    local_10 = (*(float*)&this->pad_c[8]);
    if ('\0' < this->pad_c[2]) {
        (*(unsigned short*)((char*)&(local_8) + 0)) = (short)(int)ROUND(param_2 * (float)gDraft_70ad60__DAT_008a1ee0);
        (*(short*)&this->pad_c[4]) = (*(short*)&this->pad_c[4]) + (*(unsigned short*)((char*)&(local_8) + 0));
        local_c = 1.0 - (float)(*(unsigned short*)&this->pad_c[4]) / (float)(*(unsigned short*)&this->pad_c[6]);
        if (local_c <= 0.0) {
            local_c = 0.0;
        }
        local_8 = (float)(int)this->pad_c[2];
        local_10 = local_10 + local_10 * (float)(int)local_8 * (float)gDraft_70ad60__DAT_008a1d10 * local_c;
        if ((*(unsigned short*)&this->pad_c[6]) <= (*(unsigned short*)&this->pad_c[4])) {
            (*(unsigned char*)&this->pad_c[2]) = 0;
        }
        (*(float*)&this->pad_c[12]) = local_10;
    }
    iVar7 = this->field_8;
    pfVar8 = (float*)((CPlaceable*)(intptr_t)this->field_8)->GetForward((CVector*)local_40);
    local_28 = param_2 * *pfVar8;
    local_24 = pfVar8[1] * param_2;
    local_20 = param_2 * pfVar8[2];
    local_34 = local_10 * local_28;
    local_30 = local_24 * local_10;
    local_2c = local_10 * local_20;
    local_1c = local_34 + local_1c;
    param_2 = local_30 + local_18;
    local_14 = local_2c + local_14;
    local_18 = param_2;
    local_10 = local_14;
    if (*(int*)(iVar7 + 0x14) == 0) {
        *(float*)(iVar7 + 4) = local_1c;
        *(float*)(iVar7 + 8) = param_2;
        *(float*)(iVar7 + 0xc) = local_14;
    } else {
        *(float*)(*(int*)(iVar7 + 0x14) + 0x30) = local_1c;
        *(float*)(*(int*)(iVar7 + 0x14) + 0x34) = param_2;
        *(float*)(*(int*)(iVar7 + 0x14) + 0x38) = local_14;
    }
LAB_0071f629:
    if ((this->pad_c[0] == '\x03') || (this->pad_c[0] == '\x04')) {
        iVar7 = *(int*)(this->field_8 + 0x14);
        if (iVar7 == 0) {
            pfVar8 = (float*)(this->field_8 + 4);
        } else {
            pfVar8 = (float*)(iVar7 + 0x30);
        }
        local_1c = *pfVar8;
        local_18 = pfVar8[1];
        local_14 = pfVar8[2];
        cVar4 = GetWaterLevel(local_1c, local_18, local_14, (float*)(&param_2), 1, (CVector*)0);
        if (cVar4 != '\0') {
            local_14 = param_2 - (float)gDraft_70ad60__DAT_008a1fc0;
            ((CPlaceable*)(this->field_8))->SetPosnV((CVector*)(&local_1c));
        }
    }
    iVar7 = *(int*)(this->field_8 + 0x18);
    if (iVar7 != 0) {
        iVar7 = *(int*)(iVar7 + 4) + 0x10;
        if (*(int*)(this->field_8 + 0x14) == 0) {
            ((CSimpleTransform*)(this->field_8 + 4))->UpdateRwMatrix((float*)(iVar7));
        } else {
            ((CMatrix*)*(int*)(this->field_8 + 0x14))->UpdateRwMatrix((float*)(iVar7));
        }
    }
    ((CEntity*)(this->field_8))->UpdateRwFrame();
    WorldRemove((CEntity*)((*(unsigned int*)&this->field_8)));
    WorldAdd((CEntity*)((*(unsigned int*)&this->field_8)));
    pfVar8 = (float*)(gDraft_70ad60_DAT_00bfc45c + 0x30);
    if (gDraft_70ad60_DAT_00bfc45c == 0) {
        pfVar8 = (float*)&gDraft_70ad60_DAT_00bfc44c;
    }
    iVar7 = *(int*)(this->field_8 + 0x14);
    if (iVar7 == 0) {
        pfVar9 = (float*)(this->field_8 + 4);
    } else {
        pfVar9 = (float*)(iVar7 + 0x30);
    }
    local_28 = *pfVar9 - *pfVar8;
    local_24 = pfVar9[1] - pfVar8[1];
    local_20 = pfVar9[2] - pfVar8[2];
    param_2 = local_20 * local_20 + local_28 * local_28 + local_24 * local_24;
    if ((float)gDraft_70ad60__DAT_008a31b8 < param_2) {
        ((CDraftObj_70ad60*)((intptr_t)&gDraftObj_cba5c8))->DraftCall_70ad60_71ed30((void*)param_1);
    }
    return;
}

extern double gScale_8a3400; // 0x8a3400

// 0x71fa50 target: ??0CUnk_71fa50@@QAE@MMMMM@Z
CUnk_71fa50::CUnk_71fa50(float x, float y, float z, float a, float b)
    : x(x), y(y), z(z) {
    field_c = (signed char)(a * 64.0);
    field_d = (signed char)(64.0 * b);
}

// 0x71fb10
float* DraftFunc_70ad60_71fb10(float* param_1, float param_2, float param_3, float param_4, unsigned int param_5, float param_6, float param_7, float param_8, unsigned int param_9, float param_10) {
    float fVar1;
    unsigned char uVar2;

    fVar1 = 1.0 - param_10;
    *param_1 = param_2 * fVar1 + param_6 * param_10;
    param_1[1] = param_3 * fVar1 + param_7 * param_10;
    param_1[2] = param_4 * fVar1 + param_8 * param_10;
    uVar2 = DraftCall_70ad60_853e30();
    *(unsigned char*)(param_1 + 3) = uVar2;
    uVar2 = DraftCall_70ad60_853e30();
    *(unsigned char*)((intptr_t)param_1 + 0xd) = uVar2;
    return param_1;
}
