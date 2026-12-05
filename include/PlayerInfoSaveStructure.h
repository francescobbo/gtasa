#pragma once
class CPlayerInfo;
// A player's saved state (0x28 bytes; CPlayerInfo save / load 0x5ef730 / 0x5ef770). Name from gta-reversed CPlayerInfoSaveStructure (same size, same Construct/Extract pair by behaviour).
class CPlayerInfoSaveStructure {
public:
    void Construct(CPlayerInfo* info); // 0x5edf70 from the player info
    void Extract(CPlayerInfo* info);   // 0x5ee030 into the player info
    int m_nMoney;                       // +0x0 CPlayerInfo +0xb8 (gta-reversed, by use)
    unsigned short m_nCarDensityForCurrentZone;            // +0x4 CPlayerInfo +0x130 (gta-reversed, by use)
    unsigned char m_nPlayerState;             // +0x6 CPlayerInfo +0xdc (player state) (gta-reversed, by use)
    char pad_7;
    float m_fRoadDensityAroundPlayer;          // +0x8 CPlayerInfo +0x134 (gta-reversed, by use)
    int m_nDisplayMoney;            // +0xc CPlayerInfo +0xbc (gta-reversed, by use)
    unsigned char m_nNumHoursDidntEat; // +0x10 CPlayerInfo +0x144 (gta-reversed, by use)
    char pad_11[3];
    int m_nCollectablesPickedUp;           // +0x14 CPlayerInfo +0xc0 (gta-reversed, by use)
    int m_nTotalNumCollectables;           // +0x18 CPlayerInfo +0xc4 (gta-reversed, by use)
    bool m_bDoesNotGetTired;          // +0x1c CPlayerInfo +0x14c (gta-reversed, by use)
    bool m_bFastReload;          // +0x1d CPlayerInfo +0x14d (gta-reversed, by use)
    unsigned char m_bFireProof; // +0x1e CPlayerInfo +0x14e (gta-reversed, by use)
    unsigned char m_nMaxHealth; // +0x1f CPlayerInfo +0x14f (gta-reversed, by use)
    unsigned char m_nMaxArmour; // +0x20 CPlayerInfo +0x150 (gta-reversed, by use)
    bool m_bGetOutOfJailFree;          // +0x21 CPlayerInfo +0x151 (gta-reversed, by use)
    bool m_bFreeHealthCare;          // +0x22 CPlayerInfo +0x152 (gta-reversed, by use)
    bool m_bCanDoDriveBy;          // +0x23 CPlayerInfo +0x153 (gta-reversed, by use)
    unsigned char m_nBustedAudioStatus; // +0x24 CPlayerInfo +0x154 (gta-reversed, by use)
    char pad_25;
    short m_nLastBustMessageNumber; // +0x26 CPlayerInfo +0x156 (gta-reversed, by use)
};
typedef char CPlayerInfoSaveStructure_size_check[sizeof(CPlayerInfoSaveStructure) == 0x28 || sizeof(void*) != 4 ? 1 : -1];
