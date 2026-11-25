// units.txt row 0x5f9c50-0x5fa281: CCopPed (RTTI, vtable 0x8b6d04).
#include "Placeable.h"
#include "Weapon.h"
#include "Pool.h"
#include "Unk_56061a.h"

class CCopPed : public CPed { // vtable 0x8b6d04
public:
    CCopPed(int copType);
    virtual ~CCopPed();
    virtual void Vfunc10();
    void Func_5fa030(); // 0x5fa030
};

int Func_407ea0_5f9(); // 0x407ea0 (model of a cop for the current zone)
struct CEntityRef_5f9 {
    void CleanUpOldReference(CEntityRef_5f9** ref); // 0x568cf0
};

// a cop of copType (0 zone cop, 1 / 7 fixed models, 2 / 3 SWAT, 4 FBI, 5 army): model, weapons,
// sight (+0x548) and the cop state from +0x79c on
// 0x5f9c50
CCopPed::CCopPed(int copType) : CPed(6) {
    char* p = (char*)this;
    *(int*)(p + 0x7a0) = copType;
    float sight;
    switch (copType) {
    case 1:
        CPed::SetModelIndex(0x11c);
        goto plain;
    case 7:
        CPed::SetModelIndex(0x11b);
        goto plain;
    case 2:
    case 3:
        CPed::SetModelIndex(0x11d);
        Func_604eb0(0x1c, 1000);
        Func_602660(0x1c);
        sight = 50.0f;
        *(short*)(p + 0x719) = 0x4446;
        break;
    case 4:
        CPed::SetModelIndex(0x11e);
        Func_604eb0(0x1d, 1000);
        Func_602660(0x1d);
        sight = 100.0f;
        *(short*)(p + 0x719) = 0x4c3c;
        break;
    case 5:
        CPed::SetModelIndex(0x11f);
        Func_604eb0(0x1f, 1000);
        Func_602660(0x1f);
        sight = 100.0f;
        *(short*)(p + 0x719) = 0x5450;
        break;
    case 0:
        CPed::SetModelIndex(Func_407ea0_5f9());
        goto plain;
    default:
        CPed::SetModelIndex(copType);
    plain:
        GiveWeapon(3, 1000, 1);
        Func_604eb0(0x16, 1000);
        sight = 0.0f;
        p[0x71a] = 0x3c;
        *(short*)(p + 0x718) = 0x1e00;
        break;
    }
    field_548 = sight;
    field_74c = 0;
    *(short*)(p + 0x79c) = 0;
    *(int*)(p + 0x7a4) = 0;
    CEntityRef_5f9** ref = (CEntityRef_5f9**)(p + 0x71c);
    if (*ref)
        (*ref)->CleanUpOldReference(ref);
    *ref = 0;
    m_speechAudio.Initialise(this);
    char* intel = (char*)m_intelligence;
    *(float*)(intel + 0xc8) = 60.0f;
    *(int*)(intel + 0xc4) = 8;
    for (int i = 0; i < 6; i++)
        *(int*)(p + 0x7a8 + i * 4) = 0;
    p[0x7c0] = 0;
}

// 0x5fa260 target: ??_GCCopPed@@UAEPAXI@Z

extern unsigned gTimeMs_5fa; // 0xc0fd74
// the 5 criminals this cop deals with (+0x7ac..): each gets the time (+0x54c), loses flag 0x40 of
// +0x470 and +0x790 = 1, and the reference is dropped
// 0x5fa030
void CCopPed::Func_5fa030() {
    CEntityRef_5f9** r = (CEntityRef_5f9**)((char*)this + 0x7ac);
    for (int i = 5; i; i--, r++) {
        char* c = (char*)*r;
        if (!c)
            continue;
        *(unsigned*)(c + 0x54c) = gTimeMs_5fa;
        *(unsigned*)((char*)*r + 0x470) &= ~0x40u;
        *(float*)((char*)*r + 0x790) = 1.0f;
        if (*r)
            (*r)->CleanUpOldReference(r);
        *r = 0;
    }
}

char* FindPlayerPed_5fa(int player);          // 0x560ee0
CUnk_56061a* FindPlayerWanted_5fa(int player); // 0x560f00
// 0x5fa080
CCopPed::~CCopPed() {
    if (FindPlayerPed_5fa(-1))
        FindPlayerWanted_5fa(-1)->Func_57be20((int)this);
    CEntityRef_5f9** r = (CEntityRef_5f9**)((char*)this + 0x7a8);
    if (*r)
        (*r)->CleanUpOldReference(r);
    Func_5fa030();
}

struct CPedIntel_5fa {
    void Func_61ce70(int a); // 0x61ce70
};
struct CCamera_5fa {
    CVector* Func_517570(); // 0x517570 (camera position)
};
extern CCamera_5fa gCamera_5fa;    // 0xbfc448
extern unsigned gFrameCounter_5fa; // 0xc0fd40
bool Func_584a90(CVector* s, CVector* e, void* colPoint, CEntity** hit, bool b, bool v, bool p, bool o, bool d,
                 bool a11, bool a12, bool a13); // 0x584a90 line of sight
// slot 10: with a wanted level and intelligence +0xb4 == 7, 0x61ce70(1); CPed's; the current weapon's
// update; speech 0xdc when +0x71c is set; with +0x79d set, slot 21 when off screen or (every 32nd
// frame) when the line from the camera to 0.7 above the cop is blocked
// 0x5fa110
void CCopPed::Vfunc10() {
    if (*(int*)((char*)FindPlayerWanted_5fa(-1) + 0x2c) && *(int*)((char*)m_intelligence + 0xb4) == 7)
        ((CPedIntel_5fa*)m_intelligence)->Func_61ce70(1);
    CPed::Vfunc10();
    if (m_flags >> 6 & 1)
        return;
    if (m_pedState == 0x37)
        return;
    m_weapons[m_currentWeaponSlot].Update(this);
    if (m_pedState == 0x36)
        return;
    if (field_71c)
        Func_60bd00(0xdc, 0, 1.0f, 0, 0, 0);
    if (!((char*)this)[0x79d])
        return;
    if (Func_544140()) {
        if (((unsigned)m_randomSeed + gFrameCounter_5fa & 0x1f) != 0x11)
            return;
        CEntity* hit = 0;
        CVector* p = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
        CVector top;
        top.x = p->x + 0.0f;
        top.y = p->y + 0.0f;
        top.z = (float)(p->z + 0.699999988079071);
        char colPoint[0x2c];
        Func_584a90(gCamera_5fa.Func_517570(), &top, colPoint, &hit, 1, 0, 0, 0, 0, 0, 0, 0);
        if (!hit)
            return;
    }
    Vfunc21();
}
