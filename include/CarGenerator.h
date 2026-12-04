#pragma once
// CCarGenerator: shared class of the units' copies CCarGenerator_547, CCarGenerator_6f4, CCarGenerator_b3 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CCarGenerator {
public:
    void Func_6f40a0();                           // 0x6f40a0 sets count to zero
    void SwitchOn();                              // 0x6f4630
    void SwitchOnWithCount(unsigned short count); // 0x481870
    union {
        char pad_0[0x1a]; // other units still index it
        struct {
            char pad_0a[0xd];
            unsigned char m_nFlags; // +0xd gta-reversed (paired by offset and size: bit 3 bPlayerHasAlreadyOwnedCar; scripts 0xa17)
        };
    };
    unsigned short count;   // +0x1a
    unsigned char field_1c; // +0x1c (saved only when 0 with +0x1d set, 0x5ef520)
    unsigned char field_1d; // +0x1d
    char pad_1e[2];
};
typedef char CCarGenerator_size_check[sizeof(CCarGenerator) == 0x20 || sizeof(void*) != 4 ? 1 : -1];
