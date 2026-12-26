#pragma once
class CPlayerInfo;
// A player's saved state (0x28 bytes; CPlayerInfo save / load 0x5ef730 / 0x5ef770). Name from CPlayerInfoSaveStructure (same size, same Construct/Extract pair by behaviour).
class CPlayerInfoSaveStructure {
public:
    void Construct(CPlayerInfo* info); // 0x5edf70 from the player info
    void Extract(CPlayerInfo* info);   // 0x5ee030 into the player info
    int m_nMoney;                       // +0x0 CPlayerInfo +0xb8
    unsigned short m_nCarDensityForCurrentZone;            // +0x4 CPlayerInfo +0x130
    unsigned char m_nPlayerState;             // +0x6 CPlayerInfo +0xdc (player state)
    char pad_7;
    float m_fRoadDensityAroundPlayer;          // +0x8 CPlayerInfo +0x134
    int m_nDisplayMoney;            // +0xc CPlayerInfo +0xbc
    unsigned char m_nNumHoursDidntEat; // +0x10 CPlayerInfo +0x144
    char pad_11[3];
    int m_nCollectablesPickedUp;           // +0x14 CPlayerInfo +0xc0
    int m_nTotalNumCollectables;           // +0x18 CPlayerInfo +0xc4
    bool m_bDoesNotGetTired;          // +0x1c CPlayerInfo +0x14c
    bool m_bFastReload;          // +0x1d CPlayerInfo +0x14d
    unsigned char m_bFireProof; // +0x1e CPlayerInfo +0x14e
    unsigned char m_nMaxHealth; // +0x1f CPlayerInfo +0x14f
    unsigned char m_nMaxArmour; // +0x20 CPlayerInfo +0x150
    bool m_bGetOutOfJailFree;          // +0x21 CPlayerInfo +0x151
    bool m_bFreeHealthCare;          // +0x22 CPlayerInfo +0x152
    bool m_bCanDoDriveBy;          // +0x23 CPlayerInfo +0x153
    unsigned char m_nBustedAudioStatus; // +0x24 CPlayerInfo +0x154
    char pad_25;
    short m_nLastBustMessageNumber; // +0x26 CPlayerInfo +0x156
};
typedef char CPlayerInfoSaveStructure_size_check[sizeof(CPlayerInfoSaveStructure) == 0x28 || sizeof(void*) != 4 ? 1 : -1];
