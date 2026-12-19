#pragma once
// CPickup: one entry of the pickup array gPickups (620 of 0x20 bytes at 0x9f02d8).
// Names from gta-reversed (Pickup.h), checked against the behaviour of unit_458e20.cpp (no RTTI: no vtable).
class CObject;
class CEntity;
struct CVector;
// the pickup types (names from gta-reversed); the field m_nPickupType stays an unsigned char (C++03 enum)
enum ePickupType {
    PICKUP_NONE = 0,
    PICKUP_IN_SHOP = 1,
    PICKUP_ON_STREET = 2,
    PICKUP_ONCE = 3,
    PICKUP_ONCE_TIMEOUT = 4,
    PICKUP_ONCE_TIMEOUT_SLOW = 5,
    PICKUP_COLLECTABLE1 = 6,
    PICKUP_IN_SHOP_OUT_OF_STOCK = 7,
    PICKUP_MONEY = 8,
    PICKUP_MINE_INACTIVE = 9,
    PICKUP_MINE_ARMED = 10,
    PICKUP_NAUTICAL_MINE_INACTIVE = 11,
    PICKUP_NAUTICAL_MINE_ARMED = 12,
    PICKUP_FLOATINGPACKAGE = 13,
    PICKUP_FLOATINGPACKAGE_FLOATING = 14,
    PICKUP_ON_STREET_SLOW = 15,
    PICKUP_ASSET_REVENUE = 16,
    PICKUP_PROPERTY_LOCKED = 17,
    PICKUP_PROPERTY_FORSALE = 18,
    PICKUP_MONEY_DOESNTDISAPPEAR = 19,
    PICKUP_SNAPSHOT = 20,
    PICKUP_2P = 21,
    PICKUP_ONCE_FOR_MISSION = 22
};
// m_nFlags bits (from gta-reversed's bitfield, kept as a byte so every MATCH stays): bit 0 bDisabled
// (waiting for regeneration), bit 1 bEmpty (no ammo), bit 2 bHelpMessageDisplayed, bit 3 bVisible,
// bits 4..6 nPropertyTextIndex
// a position as 3 shorts in 1/8 units (gta-reversed: CompressedLargeVector)
struct CompressedLargeVector {
    short x, y, z;
};
class CPlayerPed;
class CVehicle;
class CPickup {
public:
    CVector GetPosn();                                 // 0x458d50 position (shorts of 1/8 unit)
    void SetPosn(float x, float y, float z);           // 0x458d10 sets the shorts at +0x10 (1/8 unit)
    float GetXCoord();                                      // 0x458da0 short +0x10 * 0.125
    float GetYCoord();                                      // 0x458dc0 short +0x12 * 0.125
    float GetZCoord();                                      // 0x458de0 short +0x14 * 0.125
    void ExtractAmmoFromPickup(CEntity* ped);                    // 0x459000
    void GetRidOfObjects();                                // 0x459090
    bool PickUpShouldBeInvisible();                                   // 0x4590c0
    void Remove();                                     // 0x459b20
    bool IsVisible();                                  // 0x459b80
    void GiveUsAPickUpObject(CObject** obj, int slot); // 0x45af10
    void ProcessGunShot(const CVector& origin, const CVector& target); // 0x45d000
    bool Update(CPlayerPed* ped, CVehicle* vehicle, int player); // 0x45baa0

    float m_fRevenueValue;         // +0x0 (a float: 0x45baa0 adds money per day * time / 1440000 to it)
    CObject* m_pObject;       // +0x4 the CObject shown for the pickup (+0x14 m_matrix, +0x4 m_placement as CPlaceable, unit_458e20.cpp)
    int m_nAmmo;              // +0x8
    int m_nRegenerationTime;             // +0xc
    CompressedLargeVector m_vecPos; // +0x10 position (1/8 units)
    unsigned short m_nMoneyPerDay;  // +0x16 unsigned: the original loads it with movzx (0x45baa0)
    short m_nModelIndex;   // +0x18
    unsigned short m_nReferenceIndex;    // +0x1a reference (a handle is ref << 16 | index)
    unsigned char m_nPickupType;    // +0x1c
    unsigned char m_nFlags;   // +0x1d
    short pad_1e;
};
typedef char CPickup_size_check[sizeof(CPickup) == 0x20 || sizeof(void*) != 4 ? 1 : -1];
extern CPickup gPickups[620]; // 0x9f02d8
