// units.txt row 0x5f9c50-0x5fa281: CCopPed (RTTI, vtable 0x8b6d04).
#include "CopPed.h"
#include "Camera.h"
#include "Common.h"
#include "PedIntelligence.h"
#include "Streaming.h"
#include "Vehicle.h"
#include "Wanted.h"
#include "World.h"

// a cop of copType (0 zone cop, 1 / 7 fixed models, 2 / 3 SWAT, 4 FBI, 5 army): model, weapons,
// sight (+0x548) and the cop state from +0x79c on
// 0x5f9c50
CCopPed::CCopPed(int copType) : CPed(6) {
    m_nCopTypeOrModelID = copType;
    // every plain case repeats the same statements; the compiler merges their tails
    switch (copType) {
    case 0:
        CPed::SetModelIndex(GetLoadedCopPed());
        GiveWeapon(3, 1000, 1);
        SetPendingWeapon(0x16, 1000);
        m_currentWeaponSlot = 0;
        m_fArmour = 0.0f;
        m_nWeaponShootingRate = 0x1e;
        m_nWeaponAccuracy = 0x3c;
        break;
    case 1:
        CPed::SetModelIndex(0x11c);
        GiveWeapon(3, 1000, 1);
        SetPendingWeapon(0x16, 1000);
        m_currentWeaponSlot = 0;
        m_fArmour = 0.0f;
        m_nWeaponShootingRate = 0x1e;
        m_nWeaponAccuracy = 0x3c;
        break;
    case 2:
    case 3:
        CPed::SetModelIndex(0x11d);
        SetPendingWeapon(0x1c, 1000);
        SetCurrentWeapon(0x1c);
        m_fArmour = 50.0f;
        m_nWeaponShootingRate = 0x46;
        m_nWeaponAccuracy = 0x44;
        break;
    case 4:
        CPed::SetModelIndex(0x11e);
        SetPendingWeapon(0x1d, 1000);
        SetCurrentWeapon(0x1d);
        m_fArmour = 100.0f;
        m_nWeaponShootingRate = 0x3c;
        m_nWeaponAccuracy = 0x4c;
        break;
    case 5:
        CPed::SetModelIndex(0x11f);
        SetPendingWeapon(0x1f, 1000);
        SetCurrentWeapon(0x1f);
        m_fArmour = 100.0f;
        m_nWeaponShootingRate = 0x50;
        m_nWeaponAccuracy = 0x54;
        break;
    case 7:
        CPed::SetModelIndex(0x11b);
        GiveWeapon(3, 1000, 1);
        SetPendingWeapon(0x16, 1000);
        m_currentWeaponSlot = 0;
        m_fArmour = 0.0f;
        m_nWeaponShootingRate = 0x1e;
        m_nWeaponAccuracy = 0x3c;
        break;
    default:
        CPed::SetModelIndex(copType);
        GiveWeapon(3, 1000, 1);
        SetPendingWeapon(0x16, 1000);
        m_currentWeaponSlot = 0;
        m_fArmour = 0.0f;
        m_nWeaponShootingRate = 0x1e;
        m_nWeaponAccuracy = 0x3c;
        break;
    }
    m_nAttackTimer = 0;
    m_bDontPursuit = 0;
    field_79d = 0;
    this->field_7a4 = 0;
    if (m_pTargetedObject)
        m_pTargetedObject->CleanUpOldReference(&m_pTargetedObject);
    m_pTargetedObject = 0;
    m_speechAudio.Initialise(this);
    CPedIntelligence* intel = m_intelligence;
    intel->m_fDmRadius = 60.0f;
    intel->m_nDmNumPedsToScan = 8;
    m_pCopPartner = 0;
    for (int i = 0; i < 5; i++)
        m_apCriminals[i] = 0;
    m_isTheDriver = 0;
}

// 0x5fa260 target: ??_GCCopPed@@UAEPAXI@Z

// the 5 criminals this cop deals with (+0x7ac..): each gets the time (+0x54c), loses flag 0x40 of
// +0x470 and +0x790 = 1, and the reference is dropped
// 0x5fa030
void CCopPed::ClearCriminalsToKill() {
    CEntity** r = (CEntity**)m_apCriminals; // CPed*[5] viewed as references
    for (int i = 5; i; i--, r++) {
        CEntity* c = *r;
        if (!c)
            continue;
        ((CPed*)c)->m_nTimeTillWeNeedThisPed = gTimeMs;
        ((CPed*)*r)->m_nSecondPedFlags &= ~0x40u;
        ((CPed*)*r)->m_fRemovalDistMultiplier = 1.0f;
        if (*r)
            (*r)->CleanUpOldReference(r);
        *r = 0;
    }
}

// 0x5fa080
CCopPed::~CCopPed() {
    if (FindPlayerPed(-1))
        FindPlayerWanted(-1)->RemovePursuitCop(this);
    CEntity** r = (CEntity**)&m_pCopPartner;
    if (*r)
        (*r)->CleanUpOldReference(r);
    ClearCriminalsToKill();
}

// slot 10: with a wanted level and intelligence +0xb4 == 7, 0x61ce70(1); CPed's; the current weapon's
// update; speech 0xdc when +0x71c is set; with +0x79d set, slot 21 when off screen or (every 32nd
// frame) when the line from the camera to 0.7 above the cop is blocked
// 0x5fa110
void CCopPed::ProcessControl() {
    if (FindPlayerWanted(-1)->m_WantedLevel && m_intelligence->m_nDecisionMakerType == 7)
        m_intelligence->SetPedDecisionMakerType(1);
    CPed::ProcessControl();
    if (GetWasPostponed())
        return;
    if (m_pedState == 0x37)
        return;
    m_weapons[m_currentWeaponSlot].Update(this);
    if (m_pedState == 0x36)
        return;
    if (m_pTargetedObject)
        Say(0xdc, 0, 1.0f, 0, 0, 0);
    if (field_79d) {
        bool remove = false;
        if (!IsOnScreen())
            MarkForRemoval();
        else {
            if (((unsigned)m_randomSeed + CTimer::m_FrameCounter) % 32 == 17) {
                CColPoint colPoint;
                CEntity* hit = 0;
                CVector top = *PLACEABLE_POS(this) + CVector(0.0f, 0.0f, 0.7f);
                ProcessLineOfSight(gCamera.GetGameCamPosition(), &top, &colPoint, &hit, 1, 0, 0, 0, 0, 0, 0, 0);
                if (hit)
                    remove = true;
            }
            if (remove)
                MarkForRemoval();
        }
    }
}

// The cop's partner (+0x7a8) and up to five criminal references (+0x7ac).
static CCopPed*& Partner_5f9(CCopPed* c) { return c->m_pCopPartner; }
static CPed** Criminals_5f9(CCopPed* c) { return c->m_apCriminals; }

// 0x5f9e50
void CCopPed::SetPartner(CCopPed* partner) {
    CCopPed*& slot = Partner_5f9(this);
    if (slot)
        slot->CleanUpOldReference((CEntity**)&slot);
    slot = partner;
    if (partner)
        partner->RegisterReference((CEntity**)&slot);
}

// adds ped to the criminals (dead ones dropped first); its slot, or -1
// 0x5f9e80
int CCopPed::AddCriminalToKill(CPed* ped) {
    int freeSlot = -1;
    int i;
    if (!ped || ped->IsPlayer() || ped->m_pedType == 6 || ped->m_pedType == 0x12 || ped->m_pedType == 0x13 || ped->m_pedType >= 0x18 || ped->m_createdBy == 2)
        return -1;
    for (i = 0; i < 5; i++) {
        if (m_apCriminals[i] && m_apCriminals[i]->m_fHealth <= 0.0f) {
            m_apCriminals[i]->CleanUpOldReference((CEntity**)&m_apCriminals[i]);
            m_apCriminals[i] = 0;
        }
    }
    if (!(ped->m_fHealth <= 0.0f)) {
        for (i = 0; i < 5; i++) {
            if (!m_apCriminals[i] && freeSlot == -1)
                freeSlot = i;
            else if (m_apCriminals[i] == ped)
                return i;
        }
    } else {
        return -1;
    }
    if (freeSlot != -1) {
        m_apCriminals[freeSlot] = ped;
        ped->RegisterReference((CEntity**)&m_apCriminals[freeSlot]);
        ped->m_nFourthPedFlags |= 0x800;
        ped->m_nTimeTillWeNeedThisPed = gTimeMs + 300000;
        ped->m_nSecondPedFlags |= 0x40;
        ped->m_fRemovalDistMultiplier = 0.3f;
        if (ped->m_pVehicle) {
            ped->m_pVehicle->m_nExtendedRemovalRange = 0xff;
            *(unsigned char*)&ped->m_pVehicle->m_nVehicleLowerFlags |= 0x40;
        }
        if (m_pCopPartner)
            m_pCopPartner->AddCriminalToKill(ped);
    }
    return freeSlot;
}

// 0x5fa000
void CCopPed::RemoveCriminalToKill(CPed* unused, int slot) {
    CPed** c = &Criminals_5f9(this)[slot];
    if (*c) {
        (*c)->CleanUpOldReference((CEntity**)c);
        *c = 0;
    }
}
