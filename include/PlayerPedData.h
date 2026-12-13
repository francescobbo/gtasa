#pragma once
// CPlayerPedData: the player ped's data (CPed::m_playerData +0x480; lives at CPlayerInfo +4).
// Size 0xac: the reset 0x562070 writes up to +0xa8 and CPlayerInfo's next member starts at +0xb0.
// Names paired by offset from gta-reversed (PlayerPedData.h), offsets confirmed by the reset 0x562070
// and by the readers in this repo; unnamed ones are field_<offset>.
class CWanted;
class CPed;
class CEntity;
class CClothes;

class CPlayerPedData {
public:
    CPlayerPedData();   // 0x562610 clears wanted/clothes/atomic/missile fields, then the reset 0x562070 (CPlayerInfo's ctor inlines it)
    void Func_564830(); // 0x564830 the constructor (CPlayerInfo +4), called in place by the CPlayerPed ctor (from Entity/Ped/PlayerPedControl.cpp)
    ~CPlayerPedData();      // 0x5647f0 (was Func_5647f0: CPlayerInfo's destructor 0x45f670 jumps here with ecx = +4) frees the wanted object and the clothes description (a destroying twin of ClearIntelligence)
    void Func_460b10(const CPlayerPedData* src); // 0x460b10 member-wise copy of src (a CPlayerPedData) into this, field by field
    void ClearIntelligence();// 0x5626a0 frees its two allocations (same address as CPlayerData::ClearIntelligence in PlayerData.h: that class is this one under another name)
    CWanted* m_pWanted;                // +0x0
    CClothes* m_pPedClothesDesc;       // +0x4 (Clothes.h; gta-reversed calls the class CPedClothesDesc)
    CPed* m_pArrestingCop;             // +0x8
    float m_vecFightMovementX;         // +0xc
    float m_vecFightMovementY;         // +0x10
    float m_fMoveBlendRatio;           // +0x14
    float m_fTimeCanRun;               // +0x18
    float m_fMoveSpeed;                // +0x1c
    unsigned char m_nChosenWeapon;     // +0x20
    unsigned char m_nCarDangerCounter; // +0x21
    char pad_22[2];
    unsigned m_nStandStillTimer;                // +0x24
    unsigned m_nHitAnimDelayTimer;              // +0x28
    float m_fAttackButtonCounter;               // +0x2c
    void* m_pDangerCar;                         // +0x30
    union {                                     // +0x34
        unsigned m_nPlayerFlags;
        struct {
            unsigned : 2;
            unsigned hasTarget : 1;             // 0x6b3d29 stores whether m_pTargetedObject is set
        } m_playerFlags;
    };
    int m_nPlayerGroup;                         // +0x38
    unsigned m_nAdrenalineEndTime;              // +0x3c
    unsigned char m_nDrunkenness;               // +0x40
    unsigned char m_nFadeDrunkenness;           // +0x41
    unsigned char m_nDrugLevel;                 // +0x42
    unsigned char m_nScriptLimitToGangSize;     // +0x43
    float m_fBreath;                            // +0x44
    unsigned m_nMeleeWeaponAnimReferenced;      // +0x48
    unsigned m_nMeleeWeaponAnimReferencedExtra; // +0x4c
    float m_fFPSMoveHeading;                    // +0x50
    float m_fLookPitch;                         // +0x54
    float m_fSkateBoardSpeed;                   // +0x58
    float m_fSkateBoardLean;                    // +0x5c
    void* m_pSpecialAtomic;                     // +0x60
    float m_fGunSpinSpeed;                      // +0x64
    float m_fGunSpinAngle;                      // +0x68
    unsigned m_nLastTimeFiring;                 // +0x6c
    unsigned m_nTargetBone;                     // +0x70
    float m_vecTargetBoneOffset[3];             // +0x74
    unsigned m_nBusFaresCollected;              // +0x80
    bool m_bPlayerSprintDisabled;               // +0x84
    bool m_bDontAllowWeaponChange;              // +0x85
    bool m_bForceInteriorLighting;              // +0x86
    char pad_87;
    unsigned short m_nPadDownPressedInMilliseconds; // +0x88
    unsigned short m_nPadUpPressedInMilliseconds;   // +0x8a
    unsigned char m_nWetness;                       // +0x8c
    bool m_bPlayersGangActive;                      // +0x8d
    unsigned char m_nWaterCoverPerc;                // +0x8e
    char pad_8f;
    float m_fWaterHeight;                     // +0x90
    unsigned m_nFireHSMissilePressedTime;     // +0x94
    CEntity* m_LastHSMissileTarget;           // +0x98
    unsigned m_nModelIndexOfLastBuildingShot; // +0x9c
    unsigned m_nLastHSMissileLOSBits;         // +0xa0 (time:31, LOS:1)
    CPed* m_pCurrentProstitutePed;            // +0xa4
    CPed* m_pLastProstituteShagged;           // +0xa8
};
typedef char CPlayerPedData_size_check[sizeof(CPlayerPedData) == 0xac || sizeof(void*) != 4 ? 1 : -1];
