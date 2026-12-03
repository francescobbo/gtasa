#pragma once
// CPickup: shared class of the units' copies CPickup_459, CPickup_lb6 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CObject;
class CPickup {
public:
    int field_0;            // +0x0
    CObject* m_object;      // +0x4 (names from CPickup_459)
    int m_ammo;             // +0x8
    int m_timer;            // +0xc
    short m_x, m_y, m_z;    // +0x10 position (1/8 units)
    short m_money;          // +0x16
    short m_model;          // +0x18
    unsigned short m_ref;   // +0x1a
    unsigned char m_type;   // +0x1c
    unsigned char m_flags;  // +0x1d
    short pad_1e;
};
typedef char CPickup_size_check[sizeof(CPickup) == 0x20 || sizeof(void*) != 4 ? 1 : -1];
