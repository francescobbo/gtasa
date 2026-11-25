// Unit around 0x4b1fc0..0x4b2380. Class unknown yet; flag byte at +0x62.
int Func_761890(int); // 0x761890
int Func_7f99a0(int, int); // 0x7f99a0
int Func_7f9920(int); // 0x7f9920
int Func_778660(int, int); // 0x778660
class CUnk_4b02b2;
extern CUnk_4b02b2 g_b126fc; // 0xb126fc
int Func_8260c0(int*); // 0x8260c0
struct CThing {
    char pad[0x62];
    unsigned char bit0 : 1, bit1 : 1, bit2 : 1, bit3 : 1,
                  bit4 : 1, bit5 : 1, bit6 : 1, bit7 : 1;
    void SetBit1(bool v);
    void SetBit5(bool v);
};

class CUnk_4b155f { // placeholder: class unknown (row 0x4b155f)
public:
    int Func_4b1fb0();
    void Func_4b1560(char a0);
    void Func_4b1dc0(CUnk_4b155f* p0);
    CUnk_4b155f* Func_4b1580();
    void Func_4b2360(char a0);
    int field_0; // +0x0
    int field_4; // +0x4
    int field_8; // +0x8
    char field_c; // +0xc
    char pad_d[0x3];
    int field_10; // +0x10
    char pad_14[0x3c];
    char field_50; // +0x50
    char pad_51[0x11];
    unsigned char : 2;
    unsigned char field_62_b2 : 1; // +0x62
    unsigned char : 5;
    char pad_63[0x5];
    int field_68; // +0x68
    int field_6c; // +0x6c
    int field_70; // +0x70
};

class CUnk_4b02b2 { // placeholder: class unknown
public:
    int Func_4b12e0(int, int); // 0x4b12e0
};

class CUnk_4b155f_2 { // placeholder: class unknown (row 0x4b155f)
public:
    int Func_4b1ca0(CUnk_4b155f_2* p0);
    int Func_4b1cd0(CUnk_4b155f_2* p0);
    float Func_4b1640(CUnk_4b155f_2* p0);
    float field_0; // +0x0
    float field_4; // +0x4
    float field_8; // +0x8
    float field_c; // +0xc
    int field_10; // +0x10
    char pad_14[0x2c];
    float field_40; // +0x40
    float field_44; // +0x44
    float field_48; // +0x48
};

class CUnk_4b155f_3 { // placeholder: class unknown (row 0x4b155f)
public:
    void Func_4b1a50(CUnk_4b155f_3* p0, int a1);
    char pad_0[0xc];
    int field_c; // +0xc
    char pad_10[0x8];
    int field_18; // +0x18
};

// 0x4b1560
void CUnk_4b155f::Func_4b1560(char a0) { field_c = a0; }

// 0x4b1580
CUnk_4b155f* CUnk_4b155f::Func_4b1580() { field_10 = 0; return this; }

// 0x4b1590
int Func_4b1590(int a0, int a1) {
    if (!a1) {
        return g_b126fc.Func_4b12e0(a0, 4);
    }
    return Func_778660(a0, 0);
}

// 0x4b1640
float CUnk_4b155f_2::Func_4b1640(CUnk_4b155f_2* p0) {
    return p0->field_4 * field_4 + p0->field_0 * field_0 + p0->field_8 * field_8 - p0->field_c;
}

// 0x4b1720
int Func_4b1720(int a0) { return g_b126fc.Func_4b12e0(a0, 4); }

// 0x4b1a50
void CUnk_4b155f_3::Func_4b1a50(CUnk_4b155f_3* p0, int a1) {
    int r0 = Func_761890(p0->field_18);
    int r1 = Func_7f99a0(r0, a1);
    field_c = Func_7f9920(r0) + (r1 << 6);
}

// 0x4b1ca0
int CUnk_4b155f_2::Func_4b1ca0(CUnk_4b155f_2* p0) {
    field_40 = p0->field_0;
    field_44 = p0->field_4;
    field_48 = p0->field_8;
    return Func_8260c0(&field_10);
}

// 0x4b1cd0
int CUnk_4b155f_2::Func_4b1cd0(CUnk_4b155f_2* p0) {
    field_40 = p0->field_0 + field_40;
    field_44 = p0->field_4 + field_44;
    field_48 = p0->field_8 + field_48;
    return Func_8260c0(&field_10);
}

// 0x4b1dc0
void CUnk_4b155f::Func_4b1dc0(CUnk_4b155f* p0) { field_68 = p0->field_0; field_6c = p0->field_4; field_70 = p0->field_8; }

// 0x4b1fb0
int CUnk_4b155f::Func_4b1fb0() { return field_50; }

// 0x4b1fc0
void CThing::SetBit1(bool v) { bit1 = v; }

// 0x4b2360
void CUnk_4b155f::Func_4b2360(char a0) { field_62_b2 = a0; }

// 0x4b2380
void CThing::SetBit5(bool v) { bit5 = v; }
