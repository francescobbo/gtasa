// units.txt row 0x5f9c50-0x5fa281: CCopPed (RTTI, vtable 0x8b6d04).
#include "Ped.h"
#include "Vehicle.h"
#include "PedIntel.h"
#include "Camera.h"
#include "Weapon.h"
#include "Pool.h"
#include "PS2Keyboard.h"
#include "Wanted.h"

class CCopPed : public CPed { // vtable 0x8b6d04
public:
    CCopPed(int copType);
    virtual ~CCopPed();
    virtual void ProcessControl();
    void Func_5fa030();                       // 0x5fa030
    void Func_5f9e50(CCopPed* partner);       // 0x5f9e50
    int Func_5f9e80(CPed* ped);               // 0x5f9e80
    void Func_5fa000(CPed* unused, int slot); // 0x5fa000
};

int GetLoadedCopPed(); // 0x407ea0 (model of a cop for the current zone)

// a cop of copType (0 zone cop, 1 / 7 fixed models, 2 / 3 SWAT, 4 FBI, 5 army): model, weapons,
// sight (+0x548) and the cop state from +0x79c on
// 0x5f9c50
CCopPed::CCopPed(int copType) : CPed(6) {
    char* p = (char*)this;
    this->field_7a0 = copType;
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
            SetPendingWeapon(0x1c, 1000);
            SetCurrentWeapon(0x1c);
            sight = 50.0f;
            (*(short*)&this->field_719) = 0x4446;
            break;
        case 4:
            CPed::SetModelIndex(0x11e);
            SetPendingWeapon(0x1d, 1000);
            SetCurrentWeapon(0x1d);
            sight = 100.0f;
            (*(short*)&this->field_719) = 0x4c3c;
            break;
        case 5:
            CPed::SetModelIndex(0x11f);
            SetPendingWeapon(0x1f, 1000);
            SetCurrentWeapon(0x1f);
            sight = 100.0f;
            (*(short*)&this->field_719) = 0x5450;
            break;
        case 0:
            CPed::SetModelIndex(GetLoadedCopPed());
            goto plain;
        default:
            CPed::SetModelIndex(copType);
        plain:
            GiveWeapon(3, 1000, 1);
            SetPendingWeapon(0x16, 1000);
            sight = 0.0f;
            p[0x71a] = 0x3c;
            (*(short*)&this->m_currentWeaponSlot) = 0x1e00;
            break;
    }
    field_548 = sight;
    field_74c = 0;
    (*(short*)&this->field_79c) = 0;
    (*(int*)&this->pad_7a4[0]) = 0;
    CEntity** ref = (CEntity**)(p + 0x71c);
    if (*ref)
        (*ref)->CleanUpOldReference((CEntity**)(ref));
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

extern unsigned gTimeMs; // 0xc0fd74
// the 5 criminals this cop deals with (+0x7ac..): each gets the time (+0x54c), loses flag 0x40 of
// +0x470 and +0x790 = 1, and the reference is dropped
// 0x5fa030
void CCopPed::Func_5fa030() {
    CEntity** r = (CEntity**)((char*)this + 0x7ac);
    for (int i = 5; i; i--, r++) {
        char* c = (char*)*r;
        if (!c)
            continue;
        *(unsigned*)(c + 0x54c) = gTimeMs;
        ((CPed*)*r)->field_470 &= ~0x40u;
        ((CPed*)*r)->field_790 = 1.0f;
        if (*r)
            (*r)->CleanUpOldReference((CEntity**)(r));
        *r = 0;
    }
}

char* FindPlayerPed(int player);       // 0x560ee0
CWanted* FindPlayerWanted(int player); // 0x560f00
// 0x5fa080
CCopPed::~CCopPed() {
    if (FindPlayerPed(-1))
        FindPlayerWanted(-1)->Func_57be20((intptr_t)this);
    CEntity** r = (CEntity**)((char*)this + 0x7a8);
    if (*r)
        (*r)->CleanUpOldReference((CEntity**)(r));
    Func_5fa030();
}

extern CCamera gCamera;        // 0xbfc448
extern unsigned gFrameCounter; // 0xc0fd40
bool ProcessLineOfSight(CVector* s, CVector* e, void* colPoint, CEntity** hit, bool b, bool v, bool p, bool o, bool d,
                        bool a11, bool a12, bool a13); // 0x584a90 line of sight
// slot 10: with a wanted level and intelligence +0xb4 == 7, 0x61ce70(1); CPed's; the current weapon's
// update; speech 0xdc when +0x71c is set; with +0x79d set, slot 21 when off screen or (every 32nd
// frame) when the line from the camera to 0.7 above the cop is blocked
// 0x5fa110
void CCopPed::ProcessControl() {
    if ((FindPlayerWanted(-1))->field_2c && *(int*)((char*)m_intelligence + 0xb4) == 7)
        ((CPedIntel*)m_intelligence)->SetDecisionMaker(1);
    CPed::ProcessControl();
    if (m_flags >> 6 & 1)
        return;
    if (m_pedState == 0x37)
        return;
    m_weapons[m_currentWeaponSlot].Update(this);
    if (m_pedState == 0x36)
        return;
    if (field_71c)
        Say(0xdc, 0, 1.0f, 0, 0, 0);
    if (!((char*)this)[0x79d])
        return;
    if (IsOnScreen()) {
        if (((unsigned)m_randomSeed + gFrameCounter & 0x1f) != 0x11)
            return;
        CEntity* hit = 0;
        CVector* p = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
        CVector top;
        top.x = p->x + 0.0f;
        top.y = p->y + 0.0f;
        top.z = (float)(p->z + 0.699999988079071);
        char colPoint[0x2c];
        ProcessLineOfSight(gCamera.Func_517570(), &top, colPoint, &hit, 1, 0, 0, 0, 0, 0, 0, 0);
        if (!hit)
            return;
    }
    MarkForRemoval();
}

// the cop's partner (+0x7a8) and up to 5 criminals (+0x7ac): CPed's declared size (0x7c4, the pool slot)
// already covers these subclass fields, so they are reached by offset as in the ctor above
static CCopPed*& Partner_5f9(CCopPed* c) { return (CCopPed*&)c->field_7a8; } // a CPed* slot of the base, read as CCopPed*
static CPed** Criminals_5f9(CCopPed* c) { return (CPed**)((char*)c + 0x7ac); }

// 0x5f9e50
void CCopPed::Func_5f9e50(CCopPed* partner) {
    CCopPed*& slot = Partner_5f9(this);
    if (slot)
        slot->CleanUpOldReference((CEntity**)&slot);
    slot = partner;
    if (partner)
        partner->RegisterReference((CEntity**)&slot);
}

extern float g_8a1e10_68f; // 0x8a1e10 0.3
extern unsigned g_c0fd74;  // 0xc0fd74 game time (ms)
// adds ped to the criminals (dead ones dropped first); its slot, or -1
// 0x5f9e80
int CCopPed::Func_5f9e80(CPed* ped) {
    int freeSlot = -1;
    if (!ped || ped->IsPlayer() || ped->m_pedType == 6 || ped->m_pedType == 0x12 || ped->m_pedType == 0x13 || ped->m_pedType >= 0x18 || ped->m_createdBy == 2)
        return -1;
    CPed** c = Criminals_5f9(this);
    for (int i = 5; i != 0; i--, c++) {
        if (*c && (*c)->field_540 <= 0.0f) {
            (*c)->CleanUpOldReference((CEntity**)c);
            *c = 0;
        }
    }
    if (!(ped->field_540 > 0.0f))
        return -1;
    c = Criminals_5f9(this);
    for (int i = 0; i < 5; i++) {
        if (!c[i] && freeSlot == -1)
            freeSlot = i;
        else if (c[i] == ped)
            return i;
    }
    if (freeSlot != -1) {
        CPed** s = &Criminals_5f9(this)[freeSlot];
        *s = ped;
        ped->RegisterReference((CEntity**)s);
        ped->field_478 |= 0x800;
        ped->field_790 = g_8a1e10_68f;
        ped->field_54c = g_c0fd74 + 300000;
        ped->field_470 |= 0x40;
        if (ped->field_58c) {
            CVehicle* v = (CVehicle*)ped->field_58c;
            v->m_nExtendedRemovalRange = 0xff;
            v->m_nVehicleLowerFlags |= 0x40;
        }
        if (Partner_5f9(this))
            Partner_5f9(this)->Func_5f9e80(ped);
    }
    return freeSlot;
}

// 0x5fa000
void CCopPed::Func_5fa000(CPed* unused, int slot) {
    CPed** c = &Criminals_5f9(this)[slot];
    if (*c) {
        (*c)->CleanUpOldReference((CEntity**)c);
        *c = 0;
    }
}
