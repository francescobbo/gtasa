#pragma once
#include "Vector.h"
// The object data records at 0xc41b18 (0x50 bytes each, index from the model info's +0x10; record 0 is
// the default): mass, turn mass, three more physics floats, then bytes +0x1c (into CObject +0x144) and
// +0x1d (the kind: 6 swinging, 7 swinging with flag 0x4000, 8 flag 0x40, 9 flag 0x80).
// The fields are the columns of OBJECT.DAT (read by 0x5cfa50); names from gta-reversed's CObjectInfo.
struct CObjectInfo {
    float mass;                   // +0x0
    float turnMass;               // +0x4
    float airResistance;          // +0x8 -> CPhysical +0x98
    float elasticity;             // +0xc -> +0x9c
    float buoyancy;               // +0x10 -> +0xa0
    float uprootLimit;            // +0x14
    float colDamageMultiplier;    // +0x18
    unsigned char colDamageEffect;      // +0x1c
    unsigned char specialColResponse;   // +0x1d the kind: 6 swinging, 7 swinging with flag 0x4000, 8 flag 0x40, 9 flag 0x80
    unsigned char cameraAvoid;          // +0x1e
    unsigned char causesExplosion;      // +0x1f
    unsigned char fxType;               // +0x20
    char pad_21[3];
    CVector fxOffset;              // +0x24 object effect offset
    void* fxSystem;               // +0x30
    float smashMultiplier;        // +0x34
    float breakVelocity[3];       // +0x38
    float breakVelocityRand;      // +0x44
    int gunBreakMode;             // +0x48 read by the %d of 0x5cfa50 (0x5cddb0 compares it as a float, sic)
    int sparksOnImpact;           // +0x4c (compared as a byte by 0x5cfa50, sic)
};
typedef char CObjectInfo_size_check[sizeof(CObjectInfo) == 0x50 || sizeof(void*) != 4 ? 1 : -1];
