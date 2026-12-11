#include "AEPoliceScannerAudioEntity.h"
// Boundary: unproven: objmap low; CPlayerPedData and CWanted::Func_562650 at 0x562610-0x5647f0 and 0x564830
#include "Vector.h"
#include "Darkel.h"
#include "Wanted.h"
#include "Object.h"
#include "Clothes.h"
#include "PlayerData.h"
#include "PlayerPedData.h"
#include "PathFind.h"
#include "FireMgr.h"
#include "Text.h"
#include "EventGroup.h"
#include "Camera.h"
#include "Pad.h"
#include <windows.h>
#include "PlayerPed.h"
#include "Vehicle.h"
#include "Automobile.h"
#include "Bike.h"
#include "PlayerInfo.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "PS2Keyboard.h"
#include "RunningScript.h"
#include "Task.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "events/EventClasses.h"
#include "PedIntelligence.h"
#include "Timer.h"
#include "RwGlobals.h"
#include "Sector.h"
#include "Crosshair.h"
#include "Zone.h"
#include "AEAudioGameState.h"
#include "Pools.h"
#include "PointRoute.h"
#include "PatrolRoute.h"
#include "TaskAllocator.h"
#include "PedAttractor.h"
#include "PoolClasses.h"
#include "StreamingInfo_407.h"
void SetHelpMessage(const char* text, char quick, bool permanent, bool addToBrief); // 0x594cb0
void SetBigMessage(char* text, unsigned short slot);                               // 0x5950f0
int Func_56f630();                                            // 0x56f630
const char* Func_570ae0();                                    // 0x570ae0 the criminal rating text
void DisplayStatUpdate(int how, unsigned stat, float value); // 0x572370 the stat-change message
void RwTextureDestroy(void* tex); // 0x828060
void RwTextureDestroy(void* t);               // 0x828060
class CVehicle;
class CObject;


extern char g_9e0c01; // 0x9e0c01

static const CVector* MapEntityPosition(CPhysical* entity) {
    CMatrixLink* matrix = entity->m_matrix;
    return matrix ? &matrix->pos : entity->m_placement.GetPos();
}

extern CVector gMapFallbackPosition; // 0xc0187c


// 0x564830
void CPlayerPedData::Func_564830() {
    if (!m_pWanted) {
        m_pWanted = new CWanted; // the inlined constructor only builds the police scanner member (vtable, m_Sound)
    }
    m_pWanted->Func_57b490();
    if (!m_pPedClothesDesc) {
        m_pPedClothesDesc = new CClothes();
    }
    m_pPedClothesDesc->Init();
}

// the player info ctor: its ped data (+4, the CPlayerPedData ctor 0x562610, inlined in the original) then a few own fields
// 0x562610
CPlayerPedData::CPlayerPedData() {
    m_pWanted = 0;
    m_pPedClothesDesc = 0;
    m_nMeleeWeaponAnimReferenced = 0;
    m_nMeleeWeaponAnimReferencedExtra = 0;
    ((CPlayerData*)this)->Func_562070();
    m_pSpecialAtomic = 0;
    m_nFireHSMissilePressedTime = 0;
    m_LastHSMissileTarget = 0;
    m_nLastHSMissileLOSBits = 0x80000000;
}


// 0x562650
// Partial reconstruction. Unwritten call paths stop at their original addresses.
CWanted* CWanted::Func_562650(unsigned char flags) {
    m_policeScanner.CAEPoliceScannerAudioEntity::~CAEPoliceScannerAudioEntity();
    if ((flags & 1) != 0) {
        operator delete(this); // 0x8534bd (scalar ??3; the dtor above already ran)
    }
    return this;
}

// 0x5626a0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CPlayerPedData::ClearIntelligence() {
    if (m_pWanted != 0) {
        m_pWanted->m_policeScanner.CAEPoliceScannerAudioEntity::~CAEPoliceScannerAudioEntity();
        operator delete(m_pWanted); // 0x8534bd
    }
    m_pWanted = 0;
    if (m_pPedClothesDesc != 0) {
        operator delete(m_pPedClothesDesc); // 0x8534bd
    }
    m_pPedClothesDesc = 0;
}

// 0x5647f0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
CPlayerPedData::~CPlayerPedData() {
    if (m_pWanted != 0) {
        m_pWanted->m_policeScanner.CAEPoliceScannerAudioEntity::~CAEPoliceScannerAudioEntity();
        operator delete(m_pWanted); // 0x8534bd
        m_pWanted = 0;
    }
    if (m_pPedClothesDesc != 0) {
        operator delete(m_pPedClothesDesc); // 0x8534bd
        m_pPedClothesDesc = 0;
    }
}

// The pool destructors (~GamePool: Flush), each after its pool's constructor (the vehicle and object pool
// ones are above): out-of-line template instances, called by the scalar deleting destructors 0x566ef0-0x5674f0

// 0x5648d0
CPlayerInfo::CPlayerInfo() {
    m_pSkinTexture = 0;
    m_bParachuteReferenced = 0;
    m_nRequireParachuteTimer = 0;
}
