// Unit around 0x4b1fc0..0x4b2380. Class unknown yet; flag byte at +0x62.
struct CThing {
    char pad[0x62];
    unsigned char bit0 : 1, bit1 : 1, bit2 : 1, bit3 : 1,
                  bit4 : 1, bit5 : 1, bit6 : 1, bit7 : 1;
    void SetBit1(bool v);
    void SetBit5(bool v);
};

// 0x4b1fc0
void CThing::SetBit1(bool v) { bit1 = v; }

// 0x4b2380
void CThing::SetBit5(bool v) { bit5 = v; }
