#include "unk/CUnk_71fa50.h"
#include "unk/CVehicleFlags4a8_70d.h"


#include "Automobile.h"
#include "Fire.h"
#include "EntityDel.h"
#include "Bike.h"


#include "Ped.h"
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
    if (v[0x40] & 4)
        return 1;
    float* sp = m_moveSpeed;
    float s2 = gTimeStep * gTimeStep * (sp[2] * sp[2] + sp[0] * sp[0] + sp[1] * sp[1]);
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
    float* box = (float *)(((CEntity*)this)->GetColModel());
    float* m = *(float**)(v + 0x14);
    float f = gTimeStep * fabsf(m[6] * sp[2] + m[4] * sp[0] + m[5] * sp[1]) / (box[4] - box[1]);
    float g = fabsf(m[2] * sp[2] + sp[0] * m[0] + m[1] * sp[1]) * gTimeStep / (box[3] - box[0]);
    if (f <= g)
        f = g;
    g = fabsf(m[10] * sp[2] + sp[0] * m[8] + m[9] * sp[1]) * gTimeStep / (box[5] - box[2]);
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
// a handling flag nibble (+0xcc bits 24-27 of the handling at +0x384) as 1..5, else 0
// 0x70b040
int CVehicle::Func_70b040() {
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

extern float gTimeStep; // 0xc0fd50

struct CVehicleModelInfo_70b { char* Func_4d2c60(); void Func_4d2c70(const char* name); }; // 0x4d2c60, 0x4d2c70
char* CreatePlateTexture(const char* text, char type); // 0x732c10
// the vehicle's plate texture (+0x588): a new one from the model's plate text (then cleared), else the
// model's dictionary texture referenced; false without a model dictionary (+0x24)
// 0x70b0a0
bool CVehicle::Func_70b0a0(char* mi) {
    char* v = (char*)this;
    *(void**)(v + 0x588) = 0;
    if (*(void**)(mi + 0x24) == 0)
        return false;
    char* text = ((CVehicleModelInfo_70b*)mi)->Func_4d2c60();
    if (text) {
        *(char**)(v + 0x588) = CreatePlateTexture(text, mi[0x31]);
        ((CVehicleModelInfo_70b*)mi)->Func_4d2c70(0);
        mi[0x31] = (char)0xff;
        return true;
    }
    char* t = **(char***)(mi + 0x24);
    (*(int*)(t + 0x54))++;
    *(char**)(v + 0x588) = t;
    return true;
}

void RwTextureDestroy(void* texture); // 0x828060
// 0x70b120
void CVehicle::ClearVehicleTexture_70b120() {
    void*& texture = *(void**)((char*)this + 0x588);
    if (texture) {
        RwTextureDestroy(texture);
        texture = 0;
    }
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
    bool Func_70bcd0(char* ped); // 0x70bcd0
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
    unsigned d = (unsigned)(gTimeStep * 16.66666603088379);
    if (t <= d)
        *(unsigned short*)(v + 0x4de) = 0;
    else
        *(unsigned short*)(v + 0x4de) = (unsigned short)(t - d);
    if (*(unsigned short*)(v + 0x4de) <= 0)
        (*(void (__thiscall**)(void*, int, int))(*(char**)v + 0xa4))(v, *(int*)(v + 0x4e0), 0);
}

struct CPhysForce_70b { void ApplyTurnForce(CVector f, CVector p); void Func_685fd0(CVector f, CVector p); }; // 0x553a40, 0x685fd0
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
        ((CPhysForce_70b*)v)->ApplyTurnForce(f, p);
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
        ((CEntity*)ped)->RegisterReference((void **)(slot));
        v[0x484]++;
        return true;
    }
    return false;
}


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
                ((CEntity*)*slot)->CleanUpOldReference((void **)(slot));
            *slot = 0;
            v[0x484]--;
            return;
        }
    }
}


struct CPlayerInfo_70b { void Func_561860(int a); char pad[0x190]; }; // 0x561860
extern CPlayerInfo_70b gPlayers[2];  // 0xc100d0 (+0xb8 money, +0x150 max armour)
extern unsigned char gPlayerIndex;        // 0xc100bc
char* FindPlayerPed_70b(int n);             // 0x560ee0
void RequestModel_70b(int id, int flags);   // 0x408b00
void IncrementStat(int a, float b);       // 0x572cd0
struct CPhysMove_70b { void ApplyMoveForce(CVector f); };                   // 0x5539e0
struct CVehicle_70b6 { void SetDriver_70b6c0(char* ped); };
// the driver (+0x460, referenced); with flag 0x80 at +0x428 and the player entering: the vehicle's
// one-time reward (health, money, armour, weapons by model); then the push of the ped getting in
// 0x70b6c0
void CVehicle_70b6::SetDriver_70b6c0(char* ped) {
    char* v = (char*)this;
    char** drv = (char**)(v + 0x460);
    if (*drv)
        ((CEntity*)*drv)->CleanUpOldReference((void **)(drv));
    *drv = ped;
    ((CEntity*)ped)->RegisterReference((void **)(drv));
    if ((v[0x428] & 0x80) && ped == FindPlayerPed_70b(-1)) {
        v[0x428] &= 0x7f;
        switch (*(short*)(v + 0x22)) {
        case 0x1a0:
            gPlayers[0].Func_561860(20);
            break;
        case 0x1a4: case 0x1b6:
            *(int*)(gPlayers[gPlayerIndex].pad + 0xb8) += 12;
            break;
        case 0x1ab: {
            unsigned char mx = *(unsigned char*)(gPlayers[0].pad + 0x150);
            float a = *(float*)(ped + 0x548);
            *(float*)(ped + 0x548) = a < (float)mx ? (float)mx : a;
            break;
        }
        case 0x1c9:
            if (!((CPed*)ped)->IsPlayer() || ((CPed*)ped)->CanPickUpWeapon(2, 1))
                RequestModel_70b(0x14d, 2);
            break;
        case 0x24c:
            IncrementStat(0xf5, 40.0f);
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
        ((CPhysMove_70b*)v)->ApplyMoveForce(f);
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
    ((CPhysForce_70b*)v)->ApplyTurnForce(f, p);
}

struct CPed_70b9 {
    bool IsPlayer();                         // 0x5fb9a0
    char CanPickUpWeapon(int wt, int b);     // 0x6262a0
    int GiveWeapon(int type, int ammo, int unused); // 0x602450
    void AddWeaponAmmo(int type, int ammo);    // 0x5fb2f0
    void CleanUpOldReference(CPed_70b9** ref); // 0x568cf0
};
char* FindPlayerPed_70b9(int player);        // 0x560ee0
void SetModelIsDeletable(int id);       // 0x40a060
extern char gStreamingLoaded[][0x14];   // 0x95c8b0: load state per model id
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
    return *(char**)((char*)this + 0x460) == ped;
}

// whether the matrix's up vector (+0x20) points down (z <= -0.9)
// 0x70bcf0
bool CVehicle::DriverMatchesModel_70bcf0(int model) {
    CPed* driver = *(CPed**)((char*)this + 0x460);
    if (driver && driver->m_modelIndex == model)
        return true;
    return false;
}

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

// whether the ped may open the vehicle's doors: not with door lock state (+0x4f8) 2, 4, 5 or 7, and not a
// player with state 3
struct CVehicle_70bec { bool Func_70bec0(CPed* ped); };
// 0x70bec0
bool CVehicle_70bec::Func_70bec0(CPed* ped) {
    int lock = *(int*)((char*)this + 0x4f8);
    if (lock == 2 || lock == 5 || lock == 4 || lock == 7)
        return false;
    if (ped->IsPlayer() && *(int*)((char*)this + 0x4f8) == 3)
        return false;
    return true;
}


// models 427 430 432 433 490 523 528 596-599 601 (0x70c4c0's jump table)
// counts the +0x45c timer (0xffff: none) down by the frame time; at 0 also clears +0x514
// 0x70c310
void CVehicle_70b3::Func_70c310() {
    char* v = (char*)this;
    unsigned short t = *(unsigned short*)(v + 0x45c);
    if (t == 0 || t == 0xffff)
        return;
    float d = (float)(gTimeStep / 50.0 * 1000.0);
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

struct CVehicle_57f { void Func_70c5b0(); };
struct CVehicleEngineDamage_70c {
    int Func_6f55c0(); // 0x6f55c0
    void Func_6f55a0(int state); // 0x6f55a0
};

// 0x70c5b0
void CVehicle_57f::Func_70c5b0() {
    char* vehicle = (char*)this;
    if (((unsigned char)vehicle[0x36] & 0xf8) != 0x28) {
        float& health = *(float*)(vehicle + 0x4c0);
        health = health > 300.0f ? health : 300.0f;
    }
    CUnk_549a70*& fire = *(CUnk_549a70**)(vehicle + 0x490);
    if (fire) {
        fire->flags &= 0xfd;
        fire->Func_549220();
        fire = 0;
    }
    if (*(int*)(vehicle + 0x590) == 0) {
        CVehicleEngineDamage_70c* damage = (CVehicleEngineDamage_70c*)(vehicle + 0x5a0);
        if ((unsigned)damage->Func_6f55c0() >= 225)
            damage->Func_6f55a0(215);
        *(float*)(vehicle + 0x8e4) = 0.0f;
    }
}


void ShowGarageMessage(const char* key, short num1, unsigned short time, short num2); // 0x44aa80
char* FindPlayerPed_70c6(int player); // 0x560ee0
// the +0x4a8 low bits step: state 1 -> 4 (bits 0..1 cleared) with the +0x4de timer 7000 and +0x4e0 the
// player ped, state 2 -> 5; both show "GA_12" for 3 s
// 0x70c650
void CVehicle::Func_70c650() {
    char* v = (char*)this;
    unsigned char st = v[0x4a8];
    if ((st & 7) == 1) {
        v[0x4a8] = (st & 0xfc) | 4;
        *(unsigned short*)(v + 0x4de) = 7000;
        *(char**)(v + 0x4e0) = FindPlayerPed_70c6(-1);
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
    mat[7] = (char)(int)alpha;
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


int GetClumpPluginInt(void* clump);           // 0x767220
void SetClumpPluginInt(void* clump, int a);    // 0x767200
struct CVehicle_70cb { void Func_70cb20(); void Func_70cb80(); char* Func_70cbb0(); void Func_70cc20(); };
extern char* gModelInfos_70f[]; // 0xb12818
struct CVehicleOverheatFx_70c {
    void SetVelocity(CVector* velocity); // 0x4b1dc0
};

// 0x70cc20
void CVehicle_70cb::Func_70cc20() {
    CVehicle* vehicle = (CVehicle*)this;
    char* v = (char*)this;
    if (*(int*)(v + 0x594) == 4)
        return;
    CFxSystem*& effect = *(CFxSystem**)(v + 0x578);
    float health = *(float*)(v + 0x4c0);
    if (health >= 650.0f || health < 250.0 || (vehicle->m_physicalFlags & 0x100)) {
        if (effect) {
            effect->Func_4b1a10();
            effect = 0;
        }
        return;
    }
    char* rwObject = (char*)vehicle->m_rwObject;
    RwMatrix_fx* parent = rwObject ? (RwMatrix_fx*)(*(char**)(rwObject + 4) + 0x10) : 0;
    if (!effect && parent) {
        const char* modelData = *(char**)(gModelInfos_70f[vehicle->m_modelIndex] + 0x5c);
        CVector offset = *(const CVector*)(modelData + 0x54);
        const char* name = (*(char**)(v + 0x384))[0x75] == 'E' ? "overheat_car_electric" : "overheat_car";
        effect = gFxManager.CreateFxSystemByName(name, &offset, parent, false);
        if (effect)
            effect->Play();
    }
    if (effect) {
        float time = (float)(1.0 - (*(float*)(v + 0x4c0) - 250.0) / 400.0);
        effect->SetConstTime(1, time);
        CVector velocity = {vehicle->m_moveSpeed[0] * 50.0f, vehicle->m_moveSpeed[1] * 50.0f,
                            vehicle->m_moveSpeed[2] * 50.0f};
        ((CVehicleOverheatFx_70c*)effect)->SetVelocity(&velocity);
    }
}
// fades the clump out by 8 (flag 4 at +0x42a) or in by 16
// 0x70cb20
void CVehicle_70cb::Func_70cb20() {
    char* v = (char*)this;
    int a = GetClumpPluginInt(*(void**)(v + 0x18));
    if (v[0x42a] & 4) {
        a -= 8;
        if (a < 0)
            a = 0;
    } else if (a < 255) {
        a += 16;
        if (a > 255)
            a = 255;
    }
    SetClumpPluginInt(*(void**)(v + 0x18), a);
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
        char* p = ((char**)((char*)this + 0x464))[(start + i) % 8];
        if (p)
            return p;
    }
    return 0;
}

// 0x70bf10
bool CVehicle::Func_70bf10() {
    int state = *(int*)((char*)this + 0x4f8);
    if (state == 0 || state == 1 || state == 7)
        return true;
    return false;
}

void* GetFrameById(void* clump, int id);                             // 0x4cf420
void* RwFrameForAllObjects(void* frame, void* (*cb)(void*, void*), void* data); // 0x825a10
void* Func_4d1e90(void* obj, void* data);                            // 0x4d1e90

// 0x70bff0
bool CVehicle::Vfunc57(int ignoreMoveSpeed) {
    const float* move = m_moveSpeed;
    const float* turn = (const float*)((char*)this + 0x50);
    const float upZ = m_matrix->at.z;
    const bool onSide = upZ <= (double)0.1f && !(upZ < (double)-0.1f);
    if (onSide) {
        if ((float)fabs(move[2]) > (double)0.05f)
            return false;
        const float horizontalSpeed = sqrtf(move[0] * move[0] + move[1] * move[1]);
        if (horizontalSpeed > 0.01f)
            return false;
        const float turnSpeedSquared = turn[0] * turn[0] + turn[1] * turn[1] + turn[2] * turn[2];
        return !(turnSpeedSquared > (double)0.0004f);
    }
    if (*(int*)((char*)this + 0x590) == 5)
        return true;
    if ((unsigned char)ignoreMoveSpeed == 0) {
        const float horizontalSpeed = sqrtf(move[1] * move[1] + move[0] * move[0]);
        if (horizontalSpeed > 0.01f || (float)fabs(move[2]) > (double)0.05f)
            return false;
    }
    const float turnSpeedSquared = turn[2] * turn[2] + turn[0] * turn[0] + turn[1] * turn[1];
    return !(turnSpeedSquared > (double)0.0004f);
}

extern float gTimeStep; // 0xc0fd50
extern unsigned gTimeMs_70c; // 0xc0fd74

// true while the vehicle moves too fast (2d speed) to be got into / out of by ped (a bike, type 9:
// only its passenger or nobody, from 0.07); slow, overturned (or type 3 / 4) ones are braked to a stop
// 0x70c130
bool CVehicle::Vfunc58(int a0) {
    char* v = (char*)this;
    float* move = m_moveSpeed;
    int type = *(int*)(v + 0x590);
    if (type == 9) {
        int passenger = *(int*)(v + 0x464);
        if (passenger && a0 != passenger)
            return false;
        float speedSquared = move[1] * move[1] + move[0] * move[0];
        return !(speedSquared < 0.07f);
    }
    float speedSquared = move[1] * move[1] + move[0] * move[0];
    int subType = *(int*)(v + 0x594);
    if (subType != 4 && subType != 3 &&
        !(type == 0 && m_matrix->at.z < 0.3f && (unsigned)m_lastCollisionTime > gTimeMs_70c - 1000))
        return !(speedSquared < (double)0.1f) && !(speedSquared > 0.5f);
    if (!(speedSquared < (double)0.1f))
        return true;
    if (Vfunc57(0))
        return false;
    for (int i = 0; i < 3; ++i)
        m_turnSpeed[i] = (float)(m_turnSpeed[i] * (double)0.9f);
    float speed3d = move[1] * move[1] + move[0] * move[0] + move[2] * move[2];
    float brake = (float)(gTimeStep * (double)0.008f);
    if (brake * brake < speed3d * (double)0.01f) {
        for (int i = 0; i < 3; ++i)
            move[i] = (float)(move[i] * (double)0.9f);
        return false;
    }
    float scale = (float)(1.0 - gTimeStep * (double)0.016f / sqrtf(speed3d));
    if (scale < 0.0)
        scale = 0.0f;
    for (int i = 0; i < 3; ++i)
        move[i] = scale * move[i];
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
    void* f = GetFrameById(*(void**)((char*)this + 0x18), id);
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

void* GetAtomicModelInfo(void* atomic);           // 0x7668f0 the atomic's model info
unsigned GetAtomicFlags(char* atomic);     // 0x766a00
int GetAtomicModel(void* atomic);          // 0x7668d0 (-1 none)
struct CFindNode_70d { int kind; void* found; };
// atomic callback: the first upgrade atomic (flag 0x800) whose model's kind (+0x12 bits 10-14) is data's
struct CVehicleUpgradeAudio_70d { void Func_513120(int setting, float value); }; // 0x513120
extern CVehicleUpgradeAudio_70d gVehicleUpgradeAudio_70d; // 0x93c998
extern unsigned short gModel_93fff0; // 0x93fff0
extern unsigned short gModel_93fff4; // 0x93fff4
extern unsigned short gModel_93ffec; // 0x93ffec

// 0x70d270
bool CVehicle::Func_70d270(unsigned model, int slot, int* replaced) {
    char* vehicle = (char*)this;
    unsigned& flags = *(unsigned*)(vehicle + 0x38c);
    if (slot == 16) {
        if (flags & 0x20000)
            *replaced = model;
        flags |= 0x20000;
        *(float*)(vehicle + 0x4c) = 0.0f;
        vehicle[0xb8] = 0;
        return true;
    }
    if (slot == 17) {
        if (vehicle[0x1d3] || (vehicle[0x42e] & 0x10)) {
            *replaced = model;
            return true;
        }
        unsigned char& setting = *(unsigned char*)(vehicle + 0x1be);
        if (setting != 1) {
            if (setting == 0)
                setting = 1;
            else if (setting == 2)
                setting = 0;
            gVehicleUpgradeAudio_70d.Func_513120(setting, *(float*)(vehicle + 0x1c0));
            vehicle[0x42e] |= 0x10;
        }
        return true;
    }
    if (slot == 15 && *(int*)(vehicle + 0x590) == 0) {
        int charge = 2;
        if (model == gModel_93fff0)
            charge = 5;
        else if (model == gModel_93fff4)
            charge = 10;
        if (flags & 0x80000)
            *replaced = gModel_93ffec;
        ((CAutomobile*)this)->Func_6d1c20(charge);
        const char* modelData = *(char**)(gModelInfos_70f[*(short*)(vehicle + 0x22)] + 0x5c);
        if (*(const int*)(modelData + 0x2b0) < 0)
            return true;
    }
    return false;
}

// 0x70d520
void* Func_70d520(void* atomic, void* data) {
    CFindNode_70d* f = (CFindNode_70d*)data;
    if ((GetAtomicFlags((char*)atomic) & 0x800)
        && (unsigned)f->kind == (*(unsigned short*)((char*)GetAtomicModelInfo(atomic) + 0x12) >> 10 & 0x1f)) {
        f->found = atomic;
        return 0;
    }
    return atomic;
}

void* RpAtomicClone(void* atomic); // 0x77e650
extern void* gClump_cb9228_70d; // 0xcb9228
void RpClumpAddAtomic(void* clump, void* atomic); // 0x77ec80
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
int RpAtomicDestroy(void* atomic);          // 0x77e5b0
struct CModelRef_70d {
    void AddRef(); // 0x4ceb90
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

void RwFrameDestroy(void* frame); // 0x824db0
void RwFrameForAllChildren(void* frame, void* (*cb)(void*, void*), void* data); // 0x8255d0
void RpClumpAddAtomic(void* clump, void* atomic); // 0x77ec80
void RpAtomicSetFrame_780710(void* atomic, void* frame); // 0x780710
void RwFrameAddChild(void* parent, void* child); // 0x825310
void RwMatrixUpdate_8260c0(void* matrix); // 0x8260c0
void SetFrameHierarchyId(char* frame, int id); // 0x7670f0
int GetFrameHierarchyId(char* frame); // 0x767110
void SetUpgradeAtomicFlags(void* atomic, unsigned short flags); // 0x766920
void AddUpgradeAtomicFlags(char* atomic, unsigned short flags); // 0x766940
void* HasAlphaMaterialCB_4d1a40(char* mat, void* data); // 0x4d1a40
void ForEachUpgradeMaterial_70d(void* geo, void* (*callback)(char*, void*), void* data); // 0x780f80
void SetAtomicRenderCB(void* a, void (*cb)()); // 0x766fb0
void RenderVehicleHiDetail_7679e0(); // 0x7679e0
void RenderVehicleHiDetailAlpha_7685e0(); // 0x7685e0
int Func_4d2be0(int atomic); // 0x4d2be0
bool ReplaceClumpPlates_732d20(void* clump, void* material, unsigned char type); // 0x732d20
extern char gCreatingDamaged; // 0xb12810
struct CUpgradeQuaternion_70d { void Get(float* matrix); }; // 0x5b27a0

// 0x70c730
bool CVehicle::Func_70c730() {
    char* vehicle = (char*)this;
    const unsigned* modelFlags = (const unsigned*)(*(char**)(vehicle + 0x384) + 0xcc);
    if ((*modelFlags & 0x800) && vehicle[0x438] && vehicle[0x439])
        return false;
    return true;
}

// 0x70c800
void* SetUpgradeObjectVisibility_70c(void* object, void* variant) {
    if (GetAtomicFlags((char*)object) & 3) {
        bool visible = (GetAtomicFlags((char*)object) & 3) == (unsigned)variant;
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
        if ((unsigned)slot == ((flags >> 10) & 0x1f) && !(flags & 0x100)) {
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
    typedef char* (__thiscall* Create)(void*);
    return (*(Create*)(*(char**)model + 0x2c))(model);
}

static void SetUpgradeRender_70d(char* atomic, bool alphaFlag) {
    char alpha = 0;
    void* geometry = *(void**)(atomic + 0x18);
    ForEachUpgradeMaterial_70d(geometry, HasAlphaMaterialCB_4d1a40, &alpha);
    SetAtomicRenderCB(atomic, alpha ? RenderVehicleHiDetailAlpha_7685e0 : RenderVehicleHiDetail_7679e0);
    if (alpha && alphaFlag)
        AddUpgradeAtomicFlags(atomic, 0x40);
    Func_4d2be0((int)atomic);
}

// 0x70d6c0
void* CVehicle::Func_70d6c0(char* model, char* attachment, void* parent, bool damaged) {
    if (damaged)
        gCreatingDamaged = 1;
    char* atomic = CreateUpgradeAtomic_70d(model);
    char* frame = *(char**)(atomic + 4);
    ((CUpgradeQuaternion_70d*)(attachment + 0xc))->Get((float*)(frame + 0x10));
    *(CVector*)(frame + 0x40) = *(CVector*)attachment;
    RwMatrixUpdate_8260c0(frame + 0x10);
    RpClumpAddAtomic(*(void**)((char*)this + 0x18), atomic);
    RwFrameAddChild(parent, frame);
    ((CModelRef_70d*)model)->AddRef();
    SetUpgradeAtomicFlags(atomic, damaged ? 2 : 1);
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
    RpClumpAddAtomic(*(void**)((char*)this + 0x18), atomic);
    if (keepFrame) {
        float* matrix = (float*)(frame + 0x10);
        *(unsigned*)(frame + 0x1c) |= 0x20003;
        matrix[0] = matrix[5] = matrix[10] = 1.0f;
        matrix[1] = matrix[2] = matrix[4] = matrix[6] = matrix[8] = matrix[9] = 0.0f;
        matrix[12] = matrix[13] = matrix[14] = 0.0f;
        RwMatrixUpdate_8260c0(matrix);
        SetFrameHierarchyId(frame, 0);
        RwFrameAddChild(parent, frame);
    } else {
        RpAtomicSetFrame_780710(atomic, parent);
        RwFrameDestroy(frame);
    }
    SetUpgradeAtomicFlags(atomic, (unsigned short)(flags & ~3u));
    AddUpgradeAtomicFlags(atomic, damaged ? 2 : 1);
    SetUpgradeRender_70d(atomic, false);
    gCreatingDamaged = 0;
    return atomic;
}

// 0x70d9c0
void CVehicle::Func_70d9c0(int model, int node) {
    char* vehicle = (char*)this;
    void* clump = *(void**)(vehicle + 0x18);
    char* parent = (char*)GetFrameById(clump, node);
    unsigned flags = 0;
    RwFrameForAllObjects(parent, RemoveUpgradeAtomic_70d, &flags);
    RwFrameForAllChildren(parent, RemoveUpgradeFrame_70d, &flags);
    char* modelInfo = gModelInfos_70f[model];
    Func_70d8a0(modelInfo, parent, flags, false, false);
    if (node == 19) {
        if (*(unsigned*)(*(char**)(vehicle + 0x384) + 0xcc) & 0x2000) {
            char* atomic = (char*)Func_70d8a0(modelInfo, parent, flags, false, true);
            char* frame = *(char**)(atomic + 4);
            *(float*)(frame + 0x40) = -*(float*)(parent + 0x40) * 2.0f;
            RwMatrixUpdate_8260c0(frame + 0x10);
        }
    } else if (node == 12 || node == 13) {
        char* vehicleModel = gModelInfos_70f[*(short*)(vehicle + 0x22)];
        ReplaceClumpPlates_732d20(clump, *(void**)(vehicleModel + 0x24), (unsigned char)vehicleModel[0x31]);
    }
    typedef void* (__thiscall* GetDamaged)(void*);
    if ((*(GetDamaged*)(*(char**)modelInfo + 8))(modelInfo)) {
        Func_70d8a0(modelInfo, parent, flags, true, false);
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
    char* vehicleModel = gModelInfos_70f[*(short*)(vehicle + 0x22)];
    char* modelData = *(char**)(vehicleModel + 0x5c);
    char* attachment = modelData + 0xb4 + node * 0x20;
    void* clump = *(void**)(vehicle + 0x18);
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
        vehicleModel = gModelInfos_70f[*(short*)(vehicle + 0x22)];
        ReplaceClumpPlates_732d20(*(void**)(vehicle + 0x18), *(void**)(vehicleModel + 0x24),
                                 (unsigned char)vehicleModel[0x31]);
    }
}

// the point 1 m beyond the col box's max y (front; 0x719e60: 1 m before min y, the rear) on the
// centre line, in the world, into the CVector at a0; only with a1 set
// 0x719df0
bool CVehicle::Vfunc59(int a0, int a1, int a2) {
    if (!(char)a1)
        return false;
    CVector* out = (CVector*)a0;
    out->x = 0.0f;
    out->y = (float)(*(float*)(*(char**)(gModelInfos_70f[m_modelIndex] + 0x14) + 0x10) + 1.0);
    out->z = 0.0f;
    CVector r;
    *out = *Func_5b3320(&r, (CMatrix*)m_matrix, out);
    return true;
}

// 0x719e60
bool CVehicle::Vfunc60(int a0, int a1, int a2) {
    if (!(char)a1)
        return false;
    CVector* out = (CVector*)a0;
    out->x = 0.0f;
    out->y = (float)(*(float*)(*(char**)(gModelInfos_70f[m_modelIndex] + 0x14) + 4) - 1.0);
    out->z = 0.0f;
    CVector r;
    *out = *Func_5b3320(&r, (CMatrix*)m_matrix, out);
    return true;
}

extern unsigned short gModel_93ffec; // 0x93ffec
extern unsigned short gModel; // 0x93fff8
extern unsigned short gModel_93fffc; // 0x93fffc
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
    RpClumpForAllAtomics_77e360(*(void**)(v + 0x18), Func_70d520, &f);
    if (f.found)
        return GetAtomicModel(f.found);
    if (kind == 0xf) {
        if (*(unsigned*)(v + 0x38c) & 0x80000)
            return gModel_93ffec;
    } else if (kind == 0x10) {
        if (*(unsigned*)(v + 0x38c) & 0x20000)
            return gModel;
    } else if (kind == 0x11) {
        if (v[0x42e] & 0x10)
            return gModel_93fffc;
    }
    return -1;
}

// the model of the (non-upgrade) atomic on the vehicle's frame with id kind; -1 none
// 0x70dc60
int CVehUpg_70d::Func_70dc60(int kind) {
    CFindNode_70d f = {kind, 0};
    RwFrameForAllObjects(GetFrameById(*(void**)((char*)this + 0x18), kind), Func_70d640, &f);
    if (f.found)
        return GetAtomicModel(f.found);
    return -1;
}

// such atomics removed from the clump; the 15 shorts at +0x43a set to -1
// 0x70dcb0
void CVehicle_70b3::Func_70dcb0() {
    char* v = (char*)this;
    RpClumpForAllAtomics_77e360(*(void**)(v + 0x18), Func_70d680, 0);
    for (int i = 0; i < 15; i++)
        ((short*)(v + 0x43a))[i] = -1;
}

// 0x70dd10
int CVehicle::FindFreeSeat_70dd10() {
    int type = *(int*)((char*)this + 0x594);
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
float CVehicle::Vfunc63(int) { return gQuarter_8a1f3c; }

struct CVehicle_70df { void Func_70dfc0(); };

// 0x70dfc0
void CVehicle_70df::Func_70dfc0() {
    char* vehicle = (char*)this;
    CPed* driver = *(CPed**)(vehicle + 0x460);
    if (driver && driver->m_pedState == 50)
        driver->Render();
    CPed** passenger = (CPed**)(vehicle + 0x464);
    for (int i = 8; i != 0; --i, ++passenger) {
        CPed* ped = *passenger;
        if (ped && ped->m_pedState == 50)
            ped->Render();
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

// 0x70e170
int CVehicle::Func_70e170() {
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

struct CVehicle_70f7 { bool Func_70f710(); bool Func_70f900(); };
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

// 0x70f9f0
float CVehicle::Vfunc30(int a0) { return 0.0f; }


// 0x98-byte vehicle sub-object (from its ctor; placeholder, layout by offset)
struct CVehicleSub_710090 { char d[0x98]; CVehicleSub_710090(); };
extern unsigned gTimeMs_710; // 0xc0fd74
#define AB(o) (*(unsigned char*)(d + (o)))
#define AS(o) (*(short*)(d + (o)))
#define AI(o) (*(int*)(d + (o)))
#define AF(o) (*(float*)(d + (o)))
extern unsigned char gClockHours; // 0xbfd4c7
extern unsigned char gClockMinutes; // 0xbfd4c6
extern double gVehicleLightsWeatherScale_70f; // 0x8bb368
extern float gWeatherA; // 0xd0d050
extern float g_d0d058; // 0xd0d058
extern char g_c98fcc; // 0xc98fcc
bool WheelEffectsInterior(); // 0x7608d0

// 0x70f900
bool CVehicle_70f7::Func_70f900() {
    char* vehicle = (char*)this;
    const unsigned short seed = *(unsigned short*)(vehicle + 0x20);
    bool lights = false;
    if (gClockHours > 20 ||
        (gClockHours > 19 && (seed & 63) < gClockMinutes) ||
        gClockHours < 6 ||
        (gClockHours < 7 && gClockMinutes < (seed & 63)) ||
        seed / gVehicleLightsWeatherScale_70f < gWeatherA ||
        seed / gVehicleLightsWeatherScale_70f < g_d0d058)
        lights = true;
    if (*(float*)(vehicle + 0x12c) < (double)0.05f && WheelEffectsInterior())
        lights = true;
    if (!lights)
        return false;
    CPed* driver = *(CPed**)(vehicle + 0x460);
    if (driver && driver->m_pedType > 6 && driver->m_pedType < 17 &&
        (*(unsigned char*)((char*)driver + 0x20) & 1) && g_c98fcc)
        return false;
    return lights;
}

extern char gVehicleAnimGroups[]; // 0xcb9468, 0x94 bytes per handling animation group

// 0x70fa00
void CVehicle::Vfunc28(int ped, int component, int group, int animation, int progressBits) {
    int door = ped;
    switch (component) {
    case 8: door = 3; break;
    case 9: door = 5; break;
    case 10: door = 2; break;
    case 11: door = 4; break;
    }
    if (Vfunc38(door))
        return;

    const float progress = *(float*)&progressBits;
    float amount;
    int sound = 1;
    int timingIndex;
    bool closing;
    switch (animation) {
    case 0x163: case 0x164: case 0x165: case 0x166:
        timingIndex = 0;
        closing = false;
        break;
    case 0x16f: case 0x170: case 0x171: case 0x172:
        timingIndex = 1;
        closing = true;
        break;
    case 0x175: case 0x176: case 0x177: case 0x178:
        timingIndex = 2;
        closing = false;
        break;
    case 0x17c: case 0x17d: case 0x17e: case 0x17f:
        timingIndex = 3;
        closing = true;
        break;
    default:
        timingIndex = -1;
        closing = false;
        break;
    }

    if (timingIndex >= 0) {
        const int handlingGroup = (*(unsigned char**)((char*)this + 0x384))[0xde];
        const float* timing = (const float*)(gVehicleAnimGroups + handlingGroup * 0x94 + 0x20);
        const float begin = timing[timingIndex];
        const float end = timing[4 + timingIndex];
        if (begin < progress && progress < end) {
            const float duration = end - begin;
            if (closing) {
                amount = 1.0f - (progress - begin) / duration;
                if (timingIndex == 1 && !(amount < Vfunc30(door)))
                    return;
            } else {
                amount = (progress - begin) / duration;
                if (!(amount > Vfunc30(door)))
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
        case 88: case 89: case 90: case 103: case 104:
        case 107: case 108: case 110: case 113:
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
        int vehicleBits = (int)this;
        float begin = *(float*)&group;
        float end = *(float*)&component;
        float closeBegin = *(float*)&animation;
        float closeEnd = *(float*)&vehicleBits; // the prologue pushes incoming ECX
        switch (group) {
        case 88: case 89: case 90: case 102: case 103:
        case 107: case 108: case 110: case 113:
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
                if (!(amount > Vfunc30(door)))
                    return;
            } else if (closeBegin < progress && progress < closeEnd) {
                const float duration = closeEnd - closeBegin;
                amount = 1.0f - (progress - closeBegin) / duration;
                if (!(amount < Vfunc30(door)))
                    return;
            } else if (progress > closeEnd) {
                amount = 0.0f;
            } else {
                return;
            }
        } else if (begin < progress && progress < end) {
            const float duration = end - begin;
            amount = (progress - begin) / duration;
            if (!(amount > Vfunc30(door)))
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
    Vfunc27(ped, component, door, *(int*)&amount, sound);
}


void UpdateCarCount(CVehicle* v, int a); // 0x4257d0

// 0x70ff60
bool CVehicle::Func_70ff60(CPed* ped) {
    char* vehicle = (char*)this;
    int animGroup = (*(unsigned char**)(vehicle + 0x384))[0xde] + 88;
    if (animGroup == 101)
        return ped == *(CPed**)(vehicle + 0x464) || ped == *(CPed**)(vehicle + 0x460);
    if (animGroup == 102 || animGroup == 103 || animGroup == 104 || animGroup == 105 || animGroup == 106)
        return false;
    int type = *(int*)(vehicle + 0x594);
    if (type == 3 || type == 4 || type == 6 || type == 5)
        return false;
    return true;
}

// 0x70ffe0
void CVehicle::Func_70ffe0(int createdBy) {
    CVehicle* vehicle = (CVehicle*)this;
    unsigned char& current = *(unsigned char*)((char*)this + 0x4a4);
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
struct CAEVehicleAudio_710 { CAEVehicleAudio_710(); char d[0x258]; }; // 0x501e80 (the vehicle's audio entity at +0x138)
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
    UpdateCarCount(this, 0);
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

struct CVehicleLighting_70a { void UpdateFromWheels(); }; // 0x70ab50
struct CVehicleModelLighting_4d3 { void UpdatePreRenderLighting(float light); }; // 0x4d3b80
struct CVehicleLights_710 { void Func_731390(); }; // 0x731390

// 0x7104f0
void CVehicle::PreRender() {
    char* vehicle = (char*)this;
    if (*(int*)(vehicle + 0x590) != 6)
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
};
struct CVehicleRenderModel_710 {
    void SetColours(unsigned char a, unsigned char b, unsigned char c, unsigned char d); // 0x4d27b0
};
struct CVehicleTexturePool_710 {
    char* entries;
    unsigned char* flags;
};
extern CVehicleTexturePool_710* gTxdPool; // 0xd14018
extern char gVehicleTxdStreamingStatus_710[][0x14]; // 0x9be330
extern char* gRwEngineInstance; // 0xd23664
extern void* g_bc5bb8; // 0xbc5bb8
void AddTxdRef(int slot); // 0x766060
void RemoveTxdRef_766090(int slot); // 0x766090
void* GetFirstTexture(void* dictionary); // 0x7617b0
void RequestVehicleModel_710(int model, int flags); // 0x408b00
void SetupEditableMaterials_710(CVehicle* vehicle); // 0x4d2fe0
void SetupVehicleClumpMaterials_710(void* clump); // 0x4d2750

// 0x710560
void CVehicleRenderSetup_710::Func_710560() {
    char* vehicle = (char*)this;
    char* model = gModelInfos_70f[*(short*)(vehicle + 0x22)];
    typedef int (__cdecl* RenderStateSet)(int, int);
    (*(RenderStateSet*)(gRwEngineInstance + 0x20))(0x14, 1);
    if (*(int*)(vehicle + 0x590) == 0)
        Func_6d0b50(model);
    short& currentTxd = *(short*)(vehicle + 0x598);
    short& pendingTxd = *(short*)(vehicle + 0x59a);
    void*& texture = *(void**)(vehicle + 0x59c);
    if (pendingTxd < 0) {
        vehicle[0x42f] &= 0xfb;
    } else if (gVehicleTxdStreamingStatus_710[pendingTxd][0] == 1) {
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
    const unsigned char* colours = (const unsigned char*)(vehicle + 0x434);
    ((CVehicleRenderModel_710*)model)->SetColours(colours[0], colours[1], colours[2], colours[3]);
    SetupEditableMaterials_710((CVehicle*)this);
    g_bc5bb8 = texture;
    SetupVehicleClumpMaterials_710(*(void**)(vehicle + 0x18));
}

CMatrix* InvertMatrix_710(CMatrix* m, CMatrix* out);                 // 0x5b1b70
CVector* MulMatVec_710(CVector* out, CMatrix* m, CVector* v);        // 0x5b3320
// which collision handling the pair (this, e) gets: *skip (a2), *skipOther (a3), *a4 (e's flag 4
// at +0x1c), *a5 (no response); a1: e counts as touchable
// 0x7106a0
void CVehicle::GetCollisionFlags(int a0, int a1, int a2, int a3, int a4, int a5) {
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
        ((CEntity*)e)->Func_5426b0()) {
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
        } else if (e[0x13c] == 3 || (f & 0x40) || !((CEntity*)e)->IsStaticOrWaitingForCollision()) {
            short m = *(short*)(v + 0x22);
            if (m == 0x196 || m == 0x1e6 || m == 0x212) {
                if (mine || ((*(unsigned*)(e + 0x1c) >> 4) & 1))
                    *p7 = 1;
            } else if ((unsigned char)e[0x144] < 0x14 && *(int*)(v + 0x590) != 9) {
                float* box = (float *)(((CEntity*)e)->GetColModel());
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
extern char gChosenExtras;         // 0xbc5b34
extern char g_bc5b35_710;         // 0xbc5b35
char Func_4d2ca0(int id);     // 0x4d2ca0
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
    adhesion = gTimeStep * adhesion;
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


extern char gBikeWheelSkidding_711;  // 0xcb945b
extern char gBikeWheelReversing_711; // 0xcb945c
extern char gBikeWheelDriving_711;   // 0xcb945d
extern char gBikeWheelBraking_711;   // 0xcb945e
extern float gBikeWheelRand_711;     // 0x94ba08
extern float gBikeWheelRandMax_711;  // 0x94ba0c
extern float gBikeWheelTurnScale_711; // 0x94ba10

struct CVehicleBikeWheel_711 {
    void Func_711490(CVector* fwd, CVector* right, CVector* speed, CVector* point, int numWheels,
                     float thrust, float brake, float adhesion, float sideGrip, char flag, float* rotationSpeed,
                     int* state, int wheelMode, short surface);
};

// 0x711490
void CVehicleBikeWheel_711::Func_711490(CVector* fwd, CVector* right, CVector* speed, CVector* point,
                                     int numWheels, float thrust, float brake, float adhesion,
                                     float sideGrip, char flag, float*, int* state, int wheelMode, short surface) {
    CVehicle* vehicle = (CVehicle*)this;
    char* v = (char*)this;
    const char* handling = *(char**)(v + 0x384);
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
        if (!gBikeWheelBraking_711 && fabsf(*(float*)(v + 0x49c)) < 0.01f) {
            float handlingMass = *(const float*)(handling + 4);
            if (*(int*)(v + 0x594) == 10) {
                if (-0.05000000074505806 < forward && forward < 0.05000000074505806)
                    brake = (float)(gBrakeBase_caca14 * 0.5 / (handlingMass + 200.0));
            } else if (*(int*)(v + 0x590) == 9) {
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
        fwd->z * forward + right->z * side
    };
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
            point->z - matrix->right.z * pointRight
        };
        float scale = gBikeWheelTurnScale_711;
        CVector turnImpulse = {
            scale * (turn.x - matrix->right.x * turnRight),
            scale * (turn.y - matrix->right.y * turnRight),
            scale * (turn.z - matrix->right.z * turnRight)
        };
        vehicle->ApplyTurnForce(turnImpulse, turnPoint);
    }
    matrix = vehicle->m_matrix;
    CVector sidePoint = {matrix->up.x * pointUp, matrix->up.y * pointUp, matrix->up.z * pointUp};
    CVector sideImpulse = {matrix->right.x * turnRight, matrix->right.y * turnRight, matrix->right.z * turnRight};
    vehicle->ApplyTurnForce(sideImpulse, sidePoint);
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

// 0x7125c0
char CVehicle::IsSphereTouchingVehicle(float x, float y, float z, float radius) {
    const CVector delta = {
        x - (m_matrix ? m_matrix->pos.x : m_placement.x),
        y - (m_matrix ? m_matrix->pos.y : m_placement.y),
        z - (m_matrix ? m_matrix->pos.z : m_placement.z)
    };
    const float* bounds = (const float*)GetColModel();
    const CMatrix& matrix = *m_matrix;
    const float localX = delta.y * matrix.right.y + delta.x * matrix.right.x + delta.z * matrix.right.z;
    if ((float)(bounds[0] - radius) > localX || !((float)(bounds[3] + radius) >= localX))
        return 0;
    const float localY = delta.y * matrix.up.y + delta.x * matrix.up.x + delta.z * matrix.up.z;
    if ((float)(bounds[1] - radius) > localY || !((float)(bounds[4] + radius) >= localY))
        return 0;
    const float localZ = delta.y * matrix.at.y + delta.x * matrix.at.x + delta.z * matrix.at.z;
    return !((float)(bounds[2] - radius) > localZ) && (float)(bounds[5] + radius) >= localZ;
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
    float yAngle = atan2f(heightDifference, fabsf(anchor.x) + heightDifference);
    if (flip)
        xAngle = (float)(xAngle + (double)3.1415927410125732f);

    matrix.SetRotateX(xAngle);
    matrix.Func_5b14e0(yAngle);
    matrix.pos.x += position.x;
    matrix.pos.y += position.y;
    matrix.pos.z += position.z;
    matrix.UpdateRW();
    matrix.Func_5b1130();
}

#include "ColModel_41a.h"
struct CVehicleSC_7196 { bool Func_719630(); };
extern CVehicleSC_7196* gSpecialColVehicles_cb92d8[4]; // 0xcb92d8 (vehicles with their own col model copy)
extern CColModel_41a gColModel[4];        // 0xcb9338
extern float gSpecialColVals_cb9238[4][10];      // 0xcb9238 (+0 100, +0x10..+0x1c zeroed)
void Func_417120(CColModel_41a* c);         // 0x417120
struct CColModelOps_7196 {
    void Func_41a5a0();                          // 0x41a5a0
    void Func_41a540(void* src);                 // 0x41a540 copied from src
};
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
    ((CEntity*)this)->RegisterReference((void **)(&gSpecialColVehicles_cb92d8[i]));
    CColModel_41a* c = &gColModel[i];
    Func_417120(c);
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

extern CUnk_56061a gSurfaceInfos; // 0xc0c750
extern float g_d0d074; // 0xd0d074
extern float g_d0d058; // 0xd0d058
extern unsigned gFrameCounter; // 0xc0fd40
extern CPlaceable gWheelEffectsCamera_718; // 0xbfc448
CVehicle* FindWheelEffectsPlayerVehicle_718(int player, bool remote); // 0x560da0
CPed* FindWheelEffectsPlayer_718(int player); // 0x560ee0
bool GetWaterLevel(float x, float y, float z, float* level, bool waves, CVector* normal); // 0x725b30
float RandomFloat(float lo, float hi); // 0x41cc40
bool WheelEffectsInterior(); // 0x7608d0
void RegisterWheelSkidmark_718(void* key, CVector* point, float dirX, float dirY, int state, char* flags,
                               float size); // 0x74cd20

struct CVehicleWheelEffects_718 {
    void UpdateDirt(void* point); // 0x70cd90
    int AddSurfaceParticles(void* point, bool slow, bool force, bool wet); // 0x70cf00
    int Update(int surface, int damage, float contact, float speed, void* point, CVector* position,
               float side, int wheel, int state, char* flags, int effects); // 0x718b30
};

struct CFxWheelEffects_718 {
    void AddSparks(CVector* point, CVector* dir, float magnitude, int count, CVector across,
                   int type, float size, float life); // 0x4a5630
    void AddWater(CVehicle* vehicle, CVector point, bool force, bool submerged, float brightness); // 0x4a6200
    void Func_4a6600(CVehicle* vehicle, CVector point, bool slow, float brightness); // 0x4a6600
    void Func_4a68a0(CVehicle* vehicle, CVector point, bool slow, float brightness); // 0x4a68a0
    void Func_4a6b30(CVehicle* vehicle, CVector point, bool slow, float brightness); // 0x4a6b30
    void Func_4a6dd0(CVehicle* vehicle, CVector point, bool slow, float brightness); // 0x4a6dd0
    void Func_4a71a0(CVehicle* vehicle, CVector point, bool slow, float brightness); // 0x4a71a0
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
extern CWheelDustFx_718* gWheelDustFx; // 0xb12604
extern CWheelDustFx_718* gUnderwaterExhaustFx_718; // 0xb125e8
extern float gExhaustIdleVelocity_718; // 0xcb9460
extern unsigned gExhaustIdleInit_718; // 0xcb9464
extern float gExhaustChanceThreshold_718; // 0x94bbe0
extern float gExhaustThrottleThreshold_718; // 0x94bbdc
bool VectorsDiffer(const CVector* a, const CVector* b); // 0x46fd70
struct CVehicleExhaust_718 { void Func_718490(); };

// 0x718490
void CVehicleExhaust_718::Func_718490() {
    CVehicle* vehicle = (CVehicle*)this;
    char* data = (char*)this;
    if (vehicle->m_flags & 0x20000)
        return;
    CMatrixLink* matrix = vehicle->m_matrix;
    const CVector& vehiclePosition = matrix ? matrix->pos : *(CVector*)&vehicle->m_placement;
    const CVector& camera = gWheelEffectsCamera_718.m_matrix ? gWheelEffectsCamera_718.m_matrix->pos :
                                                               *(CVector*)&gWheelEffectsCamera_718.m_placement;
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
    const char* handling = *(char**)(data + 0x384);
    bool dual = (*(const unsigned*)(handling + 0xcc) & 0x2000) != 0;
    if (*(int*)(data + 0x594) == 9) {
        ((CBike*)this)->UpdateLeanMatrix();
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
        Func_5b3320(&point[0], &exhaustMatrix, &primary);
        bool underwater[2] = {false, false};
        float water;
        if ((vehicle->m_physicalFlags & 0x8000000) &&
            GetWaterLevel(point[0].x, point[0].y, point[0].z, &water, true, 0) &&
            point[0].z <= water)
            underwater[0] = true;
        if (dual) {
            Func_5b3320(&point[1], &exhaustMatrix, &secondary);
            if ((vehicle->m_physicalFlags & 0x8000000) &&
                GetWaterLevel(point[1].x, point[1].y, point[1].z, &water, true, 0) &&
                point[1].z <= water)
                underwater[1] = true;
        }
        float throttle = *(float*)(data + 0x49c);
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
                                    *(float*)(data + 0x12c), 0.6f, false);
            };
            for (int i = 0; i < 2; ++i) {
                emit(0);
                if (dual)
                    emit(1);
                if (gExhaustThrottleThreshold_718 < *(float*)(data + 0x49c) && (unsigned char)data[0x4b4] < 3) {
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
    float& dirt = *(float*)(vehicle + 0x4b0);
    unsigned char surface = ((unsigned char*)point)[0x23];
    if (gSurfaceInfos.Func_576eb0(surface) || g_d0d074 >= (double)0.2f) {
        if (dirt > 1.0f)
            dirt = (float)(dirt - gTimeStep * (double)0.01f);
        return;
    }
    CVector& speed = *(CVector*)(vehicle + 0x44);
    if (gSurfaceInfos.Func_577070(surface)) {
        if (speed.Magnitude2D() > (double)0.06f) {
            double increased = dirt + gTimeStep * (double)0.003f;
            dirt = (float)(increased > 15.0 ? 15.0 : increased);
        }
    } else if (gSurfaceInfos.Func_577090(surface) && speed.Magnitude2D() > 0.04f && dirt > 4.0f) {
        double decreased = dirt - gTimeStep * (double)0.02f;
        dirt = (float)(decreased < 4.0 ? 4.0 : decreased);
    }
}

// 0x70cf00
int CVehicleWheelEffects_718::AddSurfaceParticles(void* point, bool slow, bool force, bool wet) {
    CVehicle* vehicle = (CVehicle*)this;
    int surface = ((unsigned char*)point)[0x23];
    if (!slow && !gSurfaceInfos.Func_576e90(surface))
        return 0;
    CVector& position = *(CVector*)point;
    float brightness = *(float*)((char*)this + 0x12c);
    if (wet) {
        gFx.AddWater(vehicle, position, force, true, brightness);
        return 0;
    }
    if (gSurfaceInfos.Func_5770b0(surface)) {
        gFx.Func_4a6600(vehicle, position, force, brightness);
        return 0;
    }
    if (gSurfaceInfos.Func_5770d0(surface)) {
        gFx.Func_4a68a0(vehicle, position, force, brightness);
        return 1;
    }
    if (gSurfaceInfos.Func_5770f0(surface)) {
        gFx.Func_4a6b30(vehicle, position, force, brightness);
        return 0;
    }
    if (gSurfaceInfos.Func_577110(surface)) {
        if (!(g_d0d058 > 0.0f && RandomFloat(0.0f, 1.01f) > 0.5f))
            gFx.Func_4a71a0(vehicle, position, force, brightness);
        return 0;
    }
    if (gSurfaceInfos.Func_577130(surface)) {
        if (!(g_d0d058 > 0.0f && RandomFloat(0.0f, 1.01f) > 0.5f))
            gFx.Func_4a6dd0(vehicle, position, force, brightness);
        return 0;
    }
    if (gSurfaceInfos.Func_577150(surface) && g_d0d058 > (double)0.4f &&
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
    char* bytes = (char*)vehicle;
    if (vehicle->m_flags & 0x20000)
        return 0;
    const CVector& cam = gWheelEffectsCamera_718.m_matrix ? gWheelEffectsCamera_718.m_matrix->pos :
                                                          *(CVector*)&gWheelEffectsCamera_718.m_placement;
    const CVector& origin = vehicle->m_matrix ? vehicle->m_matrix->pos : *(CVector*)&vehicle->m_placement;
    CVector delta = cam - origin;
    float distanceSquared = delta.MagnitudeSqrInline();
    bool forceMarks = (bytes[0x42d] & 1) != 0;
    if (distanceSquared > 625.0f && !forceMarks)
        return 0;
    unsigned phase = vehicle->m_modelIndex + gFrameCounter;
    bool emit = distanceSquared > 400.0 ? !(phase & 3) :
                (!(distanceSquared > 64.0f) && playerVehicle) || !(phase & 1);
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
    CVector& velocity = *(CVector*)(bytes + 0x44);
    float traction = *(float*)(bytes + 0x49c);
    if (damage == 1 && (speed > (double)0.1f || surface == 1) &&
        gSurfaceInfos.Func_576df0(collision[0x23]) == 1) {
        CVector sparkDirection = -50.0f * velocity;
        float count = speed * 32.0f;
        if (surface == 1 && speed < (double)0.2f) {
            sparkDirection = -12.0f * (traction * vehicle->m_matrix->up);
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
            float brightness = *(float*)(bytes + 0x12c);
            int type = *(int*)(bytes + 0x594);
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
                CVector travel = gTimeStep * velocity;
                CVector dustVelocity = {0.0f, 0.0f, 0.5f};
                for (int i = 0; i < count; ++i) {
                    mult.red = mult.green = (float)(0.9f * RandomFloat(0.5f, 1.0f));
                    CVector previous = *position - (1.0f - (float)i / count) * travel;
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
    float size = vehicle->Vfunc63(wheel & 1);
    RegisterWheelSkidmark_718(bytes + wheel, &skid, vehicle->m_matrix->up.x, vehicle->m_matrix->up.y, state, flags, size);
    return 0;
}

// ---- the driver's steering / idle anims (0x719710)
char* GetAssociation(void* clump, int id);            // 0x4e07c0
char* BlendAnimation(void* clump, int group, int id, float delta);     // 0x4de870
float GetStatValue(int stat);                                         // 0x56f540
extern int gDriveAnimSets_94ba54[][4];  // 0x94ba54 (sets of 4 anim ids, 0x10 each)
extern char g_cb9470[][0x94]; // 0xcb9470 (+0 flags; indexed by handling +0xde)
extern unsigned char gActiveCam;    // 0xbfc4a1
extern char gCams_bfc5bc[][0x238];         // 0xbfc5bc (+0xc mode, +0x28 int)
// 0x719710
void CVehicle::Vfunc46(int a0, int a1) {
    char* v = (char*)this;
    char* ped = (char*)a0;
    if (*(unsigned*)(v + 0x1c) & 0x20000)
        return;
    if (!((CPed*)ped)->IsPlayer())
        return;
    void* clump = *(void**)(ped + 0x18);
    char* a = GetAssociation(clump, 0xbd);
    if ((char)a1)
        a = BlendAnimation(*(void**)(ped + 0x18), 0, 0xbd, 4.0f);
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
    char* a0n = GetAssociation(*(void**)(ped + 0x18), set[0]);
    char* a1n = GetAssociation(*(void**)(ped + 0x18), set[1]);
    char* a2n = GetAssociation(*(void**)(ped + 0x18), set[2]);
    char* a3n = GetAssociation(*(void**)(ped + 0x18), set[3]);
    if (!a0n) {
        if (GetAssociation(*(void**)(ped + 0x18), 0x3c))
            BlendAnimation(*(void**)(ped + 0x18), 0, set[0], 4.0f);
        return;
    }
    if (1.0f > *(float*)(a0n + 0x18))
        return;
    char* cam = gCams_bfc5bc[gActiveCam];
    if (a3n && *(short*)(cam + 0xc) == 0x10 && *(int*)(cam + 0x28) == 1)
        *(float*)(a3n + 0x1c) = -1000.0f;
    char* look = GetAssociation(*(void**)(ped + 0x18), 0x4a);
    if (!look) {
        look = GetAssociation(*(void**)(ped + 0x18), 0x4b);
        if (!look) {
            look = GetAssociation(*(void**)(ped + 0x18), 0x4c);
            if (!look)
                look = GetAssociation(*(void**)(ped + 0x18), 0x4d);
        }
    }
    if (!(v[0x429] & 8) && 0.0f > *(float*)(v + 0x49c) && !look &&
        ((CVehicle*)this)->Func_70b040() != 3 && ((CVehicle*)this)->Func_70b040() != 5) {
        if (*(short*)(cam + 0xc) == 0x10 && *(int*)(cam + 0x28) == 1)
            return;
        if (a3n) {
            if (!(1.0f > *(float*)(a3n + 0x18)))
                return;
            if (0.0f < *(float*)(a3n + 0x1c))
                return;
        }
        BlendAnimation(*(void**)(ped + 0x18), 0, set[3], 4.0f);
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
            BlendAnimation(*(void**)(ped + 0x18), 0, set[1], 4.0f);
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
            BlendAnimation(*(void**)(ped + 0x18), 0, set[2], 4.0f);
    }
    if (a3n)
        *(float*)(a3n + 0x1c) = -4.0f;
}


struct CVehicleSlot_71c { char d[0xa18]; };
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
void RecordVehicleDeleted(CVehicle* v);             // 0x4633e0
void RemoveTxdRef_766090(int slot);                // 0x766090
void ClearBlip(int type, int handle);    // 0x5a52d0
extern CFxManager gFxManager_71c;          // 0xb12650
int FindRecord(int key); // 0x56c110
struct CRec_c09ae0_71c {
    void Func_56c930(); // 0x56c930
    void Func_56c140(); // 0x56c140
    char pad_0[0x318];
    CEntity* held; // +0x318
    float field_31c; // +0x31c
    char pad_320[8];
};
typedef char CRec_c09ae0_71c_size_check[sizeof(CRec_c09ae0_71c) == 0x328 ? 1 : -1];
extern CRec_c09ae0_71c gRecords[];     // 0xc09ae0
void Func_4408d0_71c(CVehicle* v, int a);      // 0x4408d0
extern int g_9e0be8;                       // 0x9e0be8
extern int g_9e0bec;                       // 0x9e0bec
extern int g_cb92d8_71c[];                     // 0xcb92d8
extern char gVtbl_CAEVehicleAudioEntity_8ad618[]; // 0x8ad618
extern char gVtbl_CAEAudioEntity[];        // 0x8a3170
struct CAEVehAudio_71c { void Func_507550(); };   // 0x507550
struct CAESound_71c { void Func_4fefa0(); };      // 0x4fefa0 (dtor of the member at +0x184)
struct CAEBase_71c { void Func_4fb500(); };       // 0x4fb500 (dtor of the member at +0x8)
// 0x70deb0
void CVehicle::Func_70deb0() {
    int index = FindRecord((int)this + 0xa320);
    if (index >= 0)
        gRecords[index].Func_56c930();
    ((unsigned char*)this)[0x4a8] &= 0x9f;
}

// 0x70def0
void CVehicle::Func_70def0() {
    gRecords[FindRecord((int)this + 0x1d)].Func_56c140();
}

// 0x70df40
CEntity* CVehicle::Func_70df40() {
    return gRecords[FindRecord((int)this + 0x1d)].held;
}

// 0x70df80
void CVehicle::Func_70df80(float value) {
    gRecords[FindRecord((int)this + 0x1d)].field_31c = value;
}

// 0x71cff0
CVehicle::~CVehicle() {
    char* v = (char*)this;
    RecordVehicleDeleted(this);
    *(short*)(v + 0x45c) = 0;
    if (*(short*)(v + 0x598) != -1) {
        *(int*)(v + 0x59c) = 0;
        RemoveTxdRef_766090(*(short*)(v + 0x598));
        *(short*)(v + 0x598) = -1;
        *(short*)(v + 0x59a) = -1;
    }
    ((CVehicle_70b3*)this)->Func_70dcb0();
    ((CEntityDel*)this)->Func_543910();
    int idx = (char(*)[0xa18])v - (char(*)[0xa18])gVehiclePool->objects;
    ClearBlip(1, *(unsigned char*)&gVehiclePool->flags[idx] + (idx << 8));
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
        ((CFire*)*(char**)(v + 0x490))->Func_549220();
        *(char**)(v + 0x490) = 0;
    }
    UpdateCarCount(this, 1);
    if (v[0x428] & 2) {
        g_9e0be8 -= 1;
        v[0x428] &= 0xfd;
    }
    if (v[0x428] & 4) {
        g_9e0bec -= 1;
        v[0x428] &= 0xfb;
    }
    if (v[0x48b] > -1) {
        g_cb92d8_71c[v[0x48b]] = 0;
        v[0x48b] = (char)0xff;
    }
    for (int k = 0; k < 3; k++)
        if (((void**)(v + 0x578))[k]) {
            gFxManager_71c.DestroyFxSystem((CFxSystem *)(((void**)(v + 0x578))[k]));
            ((void**)(v + 0x578))[k] = 0;
        }
    if (*(void**)(v + 0x588)) {
        RwTextureDestroy(*(void**)(v + 0x588));
        *(void**)(v + 0x588) = 0;
    }
    int r = FindRecord((int)v + 0x1d);
    if (r >= 0)
        gRecords[r].Func_56c930();
    if (!(*(unsigned*)(v + 0x40) & 0x20000000) && *(float*)(v + 0x4c0) < 250.0)
        Func_4408d0_71c(this, 0);
    // the audio entity member (+0x138): its inline dtor
    char* a = v + 0x138;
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
};

// whether p is a live vehicle of the pool that is a train (type 8) or has +0xb0 set
struct CVehicleLinkedUpgrades_71d { short Func_4d1700(int model); }; // 0x4d1700
extern CVehicleLinkedUpgrades_71d gUpgradeLinks; // 0xbc5e00
extern unsigned short gModelId_93ffe4; // 0x93ffe4

// 0x71d320
void VehicleDelete_71d320(void* p) { gVehiclePool->Delete((CVehicleSlot_71c*)p); }

// 0x71d740
void CVehicle::Func_71d740(int model) {
    char* vehicle = (char*)this;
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
                *(float*)(vehicle + 0x458) = *(float*)(gModelInfos_70f[*(short*)(vehicle + 0x22)] + 0x40);
                Func_70d9c0(model, 5);
                Func_70d9c0(model, 4);
                Func_70d9c0(model, 7);
                if (*(int*)(vehicle + 0x594) == 0) {
                    unsigned& vehicleFlags = *(unsigned*)(vehicle + 0x38c);
                    if (model == gModelId_93ffe4)
                        vehicleFlags |= 0x100000;
                    else if (!(*(unsigned*)(*(char**)(vehicle + 0x384) + 0xd0) & 0x100000))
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
    short* entry = (short*)(vehicle + 0x43a);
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
    int i = (char(*)[0xa18])p - (char(*)[0xa18])gVehiclePool->objects;
    if (i < 0 || i >= gVehiclePool->size || gVehiclePool->flags[i].free)
        return false;
    if (*(int*)(p + 0x590) == 8 || *(int*)(p + 0xb0) != 0)
        return true;
    return false;
}


// CVehicle's operator delete: back into the vehicle pool
// 0x71d2e0
void VehicleDelete_71d2e0(void* p) { gVehiclePool->Delete((CVehicleSlot_71c*)p); }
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
void WorldRemove(char* e);          // 0x57c480
struct CDeletable_71e { virtual void Delete(int flags); };
struct CCamVis_71e { bool IsSphereVisible(CVector* c, float r); }; // 0x421f00
extern CCamVis_71e gCameraVis_71e;          // 0xbfc448
extern CPlaceable gCamera_71e;              // 0xbfc448
extern char gEntryTypes_94bbf8[][0x2c];     // 0x94bbf8 (+4: count range, low / high byte)
extern short g_c41b10;                  // 0xc41b10
extern CList_4b0300 gEntryFree_cbbfc8;      // 0xcbbfc8 (this pool's free list)
extern CList_4b0300 gEntryUsed_cbbfd4;      // 0xcbbfd4 (this pool's used list)
bool Func_724f70_71e(CVector* p, float* level, float* b, int c); // 0x724f70
int RandomRange(int lo, int hi);        // 0x407320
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
                int n = RandomRange(range & 0xff, (range >> 8) & 0xff);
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
            WorldRemove(*(char**)(r + 8));
            if (*(char**)(r + 8))
                ((CDeletable_71e*)*(char**)(r + 8))->Delete(1);
            *(char**)(r + 8) = 0;
            g_c41b10 -= 1;
        }
        e = next;
    }
}


extern char* gLampModelInfo_71ad[]; // 0xb12818
extern CPlaceable gLampCamera_71ad; // 0xbfc448
extern unsigned char gActiveCam; // 0xbfc4a1
extern char gCams[][0x238]; // 0xbfc5c8
extern float g_bfc538; // 0xbfc538
extern float gHeadlampCoronaScale_71ad; // 0x94bbe4
extern float gTaillampCoronaScale_71ad; // 0x94bbe8
CVehicle* FindLampPlayerVehicle_71ad(int player, bool remote); // 0x560da0
void RegisterCorona(unsigned id, void* entity, unsigned char r, unsigned char g, unsigned char b,
    unsigned char alpha, CVector* pos, float size, float farClip, unsigned char texture, char flare, char reflection,
    char checkObstacles, char unk, float angle, char longDistance, float nearClip,
    char fadeState, float fadeSpeed, char onlyFromBelow, char reflectionDelay); // 0x7310c0
struct CLampDamage_71ad { unsigned PanelState(int part); }; // 0x6f5470

static CVector LampOffset_71ad(CVehicle* vehicle, int index, bool rear) {
    char* mi = gLampModelInfo_71ad[vehicle->m_modelIndex];
    return *(CVector*)(*(char**)(mi + 0x5c) + index * 0x18 + (rear ? 0xc : 0));
}

static bool LampVisibleFromCamera_71ad(CVehicle* vehicle) {
    return *(short*)gCams[gActiveCam] != 0x10
        || FindLampPlayerVehicle_71ad(-1, false) != vehicle;
}

static float LampCameraDirection_71ad(CVector* direction, CMatrix* matrix, CVector* offset) {
    CVector worldPosition;
    Func_5b3320(&worldPosition, matrix, offset);
    const CVector* camera = gLampCamera_71ad.GetPosition();
    direction->x = camera->x - worldPosition.x;
    direction->y = camera->y - worldPosition.y;
    direction->z = camera->z - worldPosition.z;
    return direction->NormaliseAndMag();
}

// 0x71ada0
bool CBike::Func_71ada0(int index, CMatrix* matrix, bool right, bool disabled) {
    CVehicle* vehicle = (CVehicle*)this;
    char* v = (char*)vehicle;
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
        bool train = *(int*)(v + 0x594) == 6 && vehicle->m_modelIndex != 0x1c1;
        bool cool = (*(unsigned*)(*(char**)(v + 0x384) + 0xd0) & 0x400000) != 0;
        unsigned id = (unsigned)vehicle + (unsigned)right + index * 2;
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
bool CBike::Func_71bb90(int index, CMatrix* matrix, bool right, bool disabled,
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
    if (*(int*)(v + 0x594) == 6 && model != 0x1c1) {
        brightness *= 3.0f;
        if (1.0f < brightness)
            brightness = 1.0f;
        size *= 4.0f;
    }
    float angle = sqrtf(facing);
    bool braking = 0.0f < *(float*)(v + 0x4a0) && !(v[0x428] & 0x20) && *(void**)(v + 0x460) != 0;
    unsigned char red = 0;
    if (braking)
        red = (unsigned char)(int)(brightness * 128.0);
    else if (lights)
        red = (unsigned char)(int)(brightness * 96.0);
    unsigned id = (unsigned)vehicle + (unsigned)right + 8 + index * 2;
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
typedef char CVehicleBeamVertex_size_check[sizeof(CVehicleBeamVertex_71b) == 0x24 ? 1 : -1];
extern CVehicleBeamVertex_71b gTempVerts[]; // 0xcef2a8
extern unsigned short gTempIndices[]; // 0xced2a8
extern int gNumTempVerts; // 0xced22c
extern int gNumTempIndices; // 0xced2a0
void* RwIm3DTransform(void* vertices, int count, void* transform, int flags); // 0x823c60
int RwIm3DRenderIndexedPrimitive(int primitive, void* indices, int count); // 0x823d60
int RwIm3DEnd(); // 0x823d30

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
        point.z + direction.z * amount
    };
    return offset;
}

// 0x71b1b0
void CBike::RenderLights(int index, CMatrix* matrix, char side) {
    CVehicle* vehicle = (CVehicle*)this;
    CVector offset = LampOffset_71ad(vehicle, index, false);
    if (index == 1 && offset.x == 0.0f && offset.y == 0.0f && offset.z == 0.0f)
        return;
    CVector start;
    Func_5b3320(&start, matrix, &offset);
    if (!(unsigned char)side) {
        start.x -= (offset.x + offset.x) * matrix->right.x;
        start.y -= (offset.x + offset.x) * matrix->right.y;
        start.z -= (offset.x + offset.x) * matrix->right.z;
    }
    const CVector* camera = gLampCamera_71ad.GetPosition();
    CVector view = {camera->x - start.x, camera->y - start.y, camera->z - start.z};
    view.NormaliseAndMag();
    float facing = DotProduct(view, matrix->up);

    typedef int (__cdecl* SetState)(int, int);
    SetState renderState = *(SetState*)(gRwEngineInstance + 0x20);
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

extern void* gTex_cdb308; // 0xcdb308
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
void CBike::Func_71b7b0(CMatrix* matrix, bool right) {
    CVehicle* vehicle = (CVehicle*)this;
    CVector offset = LampOffset_71ad(vehicle, 0, false);
    if (!right)
        offset.x = -offset.x;
    CVector front = FlatLightAxis_71b(matrix->up);
    CVector side = FlatLightAxis_71b(matrix->right);
    float halfWidth = (float)(fabsf(offset.x) * 4.0);
    if (*(int*)((char*)vehicle + 0x594) == 9 || vehicle->m_modelIndex == 0x1d7)
        halfWidth = 1.25f;
    float length = halfWidth * 2.0f;
    float distance = offset.y + (1.0f + length);
    CVector point = *vehicle->GetPosition();
    point.x += front.x * distance;
    point.y += front.y * distance;
    point.z += 2.0f;
    point.x += side.x * offset.x;
    point.y += side.y * offset.x;
    StoreVehicleLightShadow_74bdc0(vehicle, (int)vehicle + 0x16, gSingleHeadlightShadow_71b, &point,
        front.x * length, front.y * length, front.y * halfWidth, -front.x * halfWidth, 45, 45, 45, 7.0f);
}

// 0x71b9c0
void CBike::Func_71b9c0(CMatrix* matrix) {
    CVehicle* vehicle = (CVehicle*)this;
    CVector offset = LampOffset_71ad(vehicle, 0, false);
    CVector front = FlatLightAxis_71b(matrix->up);
    float halfWidth = (float)(offset.x * 4.0);
    float length = halfWidth * 2.0f;
    float distance = offset.y + (1.0f + length);
    CVector point = *vehicle->GetPosition();
    point.x += front.x * distance;
    point.y += front.y * distance;
    point.z += 2.0f;
    StoreVehicleLightShadow_74bdc0(vehicle, (int)vehicle + 0x16, gTex_cdb308, &point,
        front.x * length, front.y * length, front.y * halfWidth, -front.x * halfWidth, 45, 45, 45, 7.0f);
}

// 0x71bb30
void CBike::Func_71bb30(CMatrix* matrix, unsigned char mode, bool left, bool right) {
    if (!(mode & 1)) {
        if (((CVehicle*)this)->m_modelIndex != 0x214) {
            Func_71b7b0(matrix, true);
            return;
        }
    } else if (!left) {
        if (right)
            Func_71b7b0(matrix, true);
        return;
    } else if (!right) {
        Func_71b7b0(matrix, false);
        return;
    }
    Func_71b9c0(matrix);
}

extern char g_cb92e8; // 0xcb92e8
extern unsigned gVehicleLightTime_71b; // 0xc0fd74
extern float gVehicleBrakeLightR_71b; // 0x94bbec
extern float gVehicleBrakeLightG_71b; // 0x94bbf0
extern float gVehicleBrakeLightB_71b; // 0x94bbf4
struct CVehicleLightDamage_71b { int Func_6f5420(int lamp); }; // 0x6f5420
struct CVehicleLightPopup_71b { int Func_5005e0(); }; // 0x5005e0
void AddLight(char type, float x, float y, float z, float dx, float dy, float dz,
    float distance, float r, float g, float b, char fog, char shadows, void* entity); // 0x73f180

// 0x71be90
void CBike::Func_71be90(CMatrix* matrix, unsigned mode) {
    if (g_cb92e8)
        return;
    CVehicle* vehicle = (CVehicle*)this;
    char* v = (char*)this;
    unsigned char& flags = *(unsigned char*)(v + 0x428);
    unsigned status = vehicle->m_typeStatus >> 3;
    int type = *(int*)(v + 0x594);
    bool desired = ((CVehicle_70f7*)this)->Func_70f900();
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
    unsigned override = (unsigned char)v[0x4a8] >> 3 & 3;
    bool force = override == 2;
    bool flashOff = false;
    if (override == 1)
        flags &= 0xbf;
    unsigned short timed = *(unsigned short*)(v + 0x45c);
    if (timed != 0 && timed != 0xffff && status != 5) {
        flashOff = (gVehicleLightTime_71b & 0x100) == 0;
        force = !flashOff;
    }
    if (vehicle->m_modelIndex == 0x1dd && status != 5 && (flags & 0x10)) {
        float& opening = *(float*)(v + 0x958);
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
    unsigned char& visible = *(unsigned char*)(v + 0x584);
    visible &= 0xf0;
    CVehicleLightDamage_71b* damage = *(int*)(v + 0x590) == 0 ? (CVehicleLightDamage_71b*)(v + 0x5a0) : 0;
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
        if (Func_71ada0(0, matrix, true, flashOff || !headRight))
            visible |= 1;
        if (Func_71ada0(0, matrix, false, flashOff || !headLeft))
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
            bool cool = (*(unsigned*)(*(char**)(v + 0x384) + 0xd0) & 0x400000) != 0;
            unsigned id = (unsigned)vehicle + (right ? 3 : 2);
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
    if (Func_71bb90(0, matrix, true, flashOff || !rearRight, mode, lampsOn || flashOff)) {
        visible |= 4;
        Func_71bb90(1, matrix, true, flashOff || !rearRight, mode, lampsOn || flashOff);
    }
    if (bothSides && Func_71bb90(0, matrix, false, flashOff || !rearLeft, mode, lampsOn || flashOff)) {
        visible |= 8;
        Func_71bb90(1, matrix, false, flashOff || !rearLeft, mode, lampsOn || flashOff);
    }
    if (!lampsOn || flashOff)
        return;
    if (type != 6)
        Func_71bb30(matrix, (unsigned char)mode, headLeft, headRight);
    const CVector& position = *vehicle->GetPosition();
    const CVector& front = matrix->up;
    if (headLeft || headRight) {
        float* velocity = vehicle->m_moveSpeed;
        bool stationary = velocity[0] * velocity[0] + velocity[1] * velocity[1] < 0.20249998569488525;
        AddLight(1, position.x, position.y, position.z, front.x, front.y, front.z,
                                 20.0f, 1.0f, 1.0f, 1.0f, stationary, 0, 0);
    }
    if ((rearRight || rearLeft) && *(float*)(v + 0x4a0) > 0.0f && !(flags & 0x20) && *(void**)(v + 0x460)) {
        CVector point = position - (4.0f * front);
        AddLight(1, point.x, point.y, point.z, -front.x, -front.y, -front.z, 10.0f,
                                 gVehicleBrakeLightR_71b, gVehicleBrakeLightG_71b, gVehicleBrakeLightB_71b, 0, 0, vehicle);
    }
}

struct CVehicleHorn_71a { void Func_71ab90(int enabled); };
struct CVehicleHornPad_71a { bool Func_5508c0(); }; // 0x5508c0
extern CVehicleHornPad_71a gPad0Stick; // 0xc007e8
extern unsigned char gSirenInputHistory_71a[5]; // 0xc008f9
extern unsigned char gSirenInputIndex_71a; // 0xc008fe

// 0x71ab90
void CVehicleHorn_71a::Func_71ab90(int enabled) {
    char* vehicle = (char*)this;
    short model = *(short*)(vehicle + 0x22);
    int& horn = *(int*)(vehicle + 0x514);
    switch (model) {
    case 407: case 416: case 423:
    case 427: case 430: case 433: case 490: case 523: case 528:
    case 596: case 597: case 598: case 599: case 601: {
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
        unsigned short value = *(unsigned short*)(vehicle + 0x45c);
        if (value == 0 || value == 0xffff || (vehicle[0x36] & 0xf8) == 0x28)
            horn = gPad0Stick.Func_5508c0() ? 1 : 0;
    }
}

struct CVehicleAnimGroup_71e {
    int Func_71e250(int animation);
    CVector GetEntryPoint_71e460(int index); // 0x71e460
    float GetAnimTime_71e3d0(int animation); // 0x71e3d0

    signed char group[2]; // +0x0
    int groupMask; // +0x4
};

// 0x71e250
int CVehicleAnimGroup_71e::Func_71e250(int animation) {
    switch (animation) {
    case 0x15f: case 0x160: case 0x161: case 0x162: animation = 0; break;
    case 0x163: case 0x164: animation = 1; break;
    case 0x165: case 0x166: animation = 2; break;
    case 0x167: case 0x168: case 0x16b: animation = 3; break;
    case 0x169: case 0x16a: animation = 4; break;
    case 0x16c: case 0x16d: case 0x16e: animation = 5; break;
    case 0x16f: case 0x170: animation = 6; break;
    case 0x171: case 0x172: animation = 7; break;
    case 0x173: case 0x174: animation = 8; break;
    case 0x175: case 0x176: animation = 9; break;
    case 0x177: case 0x178: animation = 10; break;
    case 0x17a: case 0x17b: animation = 11; break;
    case 0x17c: case 0x17d: animation = 12; break;
    case 0x17e: case 0x17f: animation = 13; break;
    case 0x180: case 0x181: animation = 14; break;
    case 0x182: animation = 15; break;
    case 0x183: case 0x184: animation = 16; break;
    case 0x185: case 0x186: animation = 17; break;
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
    char* g = (char*)this;
    if (animation >= 0x15f && animation <= 0x16b)
        return *(float*)(g + 0xc);
    if (animation >= 0x175 && animation <= 0x178)
        return *(float*)(g + 0x14);
    if (animation == 0x17a || animation == 0x17b)
        return *(float*)(g + 0x18);
    if (animation == 0x180 || animation == 0x181)
        return *(float*)(g + 0x10);
    if (animation == 0x183 || animation == 0x184)
        return *(float*)(g + 0x1c);
    return 0.0f;
}

char* GetAnimAssociation(int group, int id); // 0x4ddbd0
void UncompressAnimation(void* hier);         // 0x4de380
// the entry point offset (+0x40, 12 bytes each); a zero one is taken first from the end of the
// first sequence of its anim (index 0..6: 0x167, 0x169, 0x16b, 0x175, 0x177, 0x17a, 0x17b)
// 0x71e460
CVector CVehicleAnimGroup_71e::GetEntryPoint_71e460(int index) {
    CVector* p = (CVector*)((char*)this + 0x40) + index;
    if (p->x * p->x + p->y * p->y + p->z * p->z == 0.0f) {
        int anim;
        switch (index) {
        case 0: anim = 0x167; break;
        case 1: anim = 0x169; break;
        case 2: anim = 0x16b; break;
        case 3: anim = 0x175; break;
        case 4: anim = 0x177; break;
        case 5: anim = 0x17a; break;
        case 6: anim = 0x17b; break;
        default: anim = index; break;
        }
        char* hier = *(char**)(GetAnimAssociation(Func_71e250(anim), anim) + 0x10);
        char* seq = *(char**)(hier + 4);
        UncompressAnimation(hier);
        short n = *(short*)(seq + 6);
        if (n > 0) {
            char* frame = (seq[4] >> 1) & 1 ? *(char**)(seq + 8) + (n - 1) * 0x20
                                            : *(char**)(seq + 8) + (n - 1) * 0x14;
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
extern float g_94bb2c; // 0x94bb2c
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

struct BikeAnimation_70a970 { BikeAnimation_70a970* Reset(); int group; float blend[6]; };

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
};

// 0x70c6d0
void CVehicleDriverState_70c::UpdatePreviousDriver() {
    char* vehicle = (char*)this;
    unsigned char& flags = *(unsigned char*)(vehicle + 0x42c);
    if (!*(void**)(vehicle + 0x460)) {
        flags &= ~0x20;
        return;
    }
    if (!(flags & 0x20) && (vehicle[0x4a8] & 7) == 5) {
        *(short*)(vehicle + 0x4de) = 1000;
        char** reference = (char**)(vehicle + 0x4e0);
        *reference = *(char**)(vehicle + 0x4cc);
        if (*reference)
            ((CEntity*)*reference)->RegisterReference((void **)(reference));
    }
    flags |= 0x20;
}


extern double gOffsetInvScale_8a4170; // 0x8a4170 (1.0 / 64.0)

// 0x71fa90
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
