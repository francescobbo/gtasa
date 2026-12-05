#pragma once
// CPickup: one entry of the pickup array gPickups (620 of 0x20 bytes at 0x9f02d8).
// Field names come from the behaviour of the code in unit_458e20.cpp (no RTTI: the class has no vtable).
class CObject;
class CEntity;
struct CVector;
class CPickup {
public:
    CVector* GetPosn(CVector* out);                    // 0x458d50 position (shorts of 1/8 unit)
    void SetPosn(float x, float y, float z);           // 0x458d10 sets the shorts at +0x10 (1/8 unit)
    float GetX();                                      // 0x458da0 short +0x10 * 0.125
    float GetY();                                      // 0x458dc0 short +0x12 * 0.125
    float GetZ();                                      // 0x458de0 short +0x14 * 0.125
    void Func_459000(CEntity* ped);                    // 0x459000
    void Func_459090();                                // 0x459090
    bool IsHidden();                                   // 0x4590c0
    void Remove();                                     // 0x459b20
    bool IsVisible();                                  // 0x459b80
    void GiveUsAPickUpObject(void** obj, int slot);    // 0x45af10
    bool Update(char* ped, char* vehicle, int player); // 0x45baa0

    int field_0;           // +0x0
    void* object;          // +0x4 the CObject shown for the pickup
    int ammo;              // +0x8
    int timer;             // +0xc
    short x, y, z;         // +0x10 position (1/8 units)
    short money;           // +0x16
    short model;           // +0x18
    unsigned short ref;    // +0x1a reference (a handle is ref << 16 | index)
    unsigned char type;    // +0x1c
    unsigned char flags;   // +0x1d
    short pad_1e;
};
typedef char CPickup_size_check[sizeof(CPickup) == 0x20 || sizeof(void*) != 4 ? 1 : -1];
extern CPickup gPickups[620]; // 0x9f02d8
