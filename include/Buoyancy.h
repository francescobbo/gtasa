#pragma once
// CBuoyancy: shared class of the units' copies CBuoyancy_5fd, CBuoyancy_6d6 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
// The global at 0xcac938 is this object (its methods get it as ecx).
class CEntity;
struct CVector;
class CBuoyancy {
public:
    bool Func_6f8240(CEntity* e, float f, CVector* point, CVector* force); // 0x6f8240 (from Object.cpp)
    // 0x6f7440: the boat path (ProcessBuoyancyBoat in gta-reversed's cBuoyancy, same arguments; the body's
    // accesses to this object agree with it). Ret 0x14.
    bool ProcessBuoyancyBoat(void* vehicle, float fBuoyancy, void* point, float* force, char underwater); // 0x6f7440

    // the object's fields as the functions above access them, kept under their placeholder names
    // (gta-reversed cBuoyancy agrees on +0x64 m_fWaterLevel, +0x6c m_fBuoyancy, +0x98 m_bInWater, +0xba m_bProcessingBoat)
    char pad_0[0x64];
    float field_64; // +0x64 water level (GetWaterLevel writes it)
    char pad_68[0x4];
    float field_6c; // +0x6c m_fBuoyancy
    char pad_70[0x8];
    float field_78; // +0x78
    float field_7c; // +0x7c
    float field_80; // +0x80
    float field_84; // +0x84
    char pad_88[0x10];
    unsigned char field_98; // +0x98 m_bInWater
    char pad_99[0x3];
    float field_9c; // +0x9c
    float field_a0; // +0xa0
    char pad_a4[0x16];
    char field_ba; // +0xba m_bProcessingBoat
    char pad_bb[0x1];
    float field_bc; // +0xbc
};
