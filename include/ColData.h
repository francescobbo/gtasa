#pragma once
struct CVector;
// CColData: shared class of the units' copies CColData_41a600, CColData_547, CColData_548, CColData_5f8, CColData_60d, CColData_747, CColData_749 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CColData {
public:
    int GetLineCount(); // 0x552e30
    void RemoveVolumes(); // 0x419dc0  (from unit_419b40.cpp)
    void GetVertex(CVector* out, int i); // 0x41a380  (from unit_5f1820.cpp)
    int Func_552e40(int i); // 0x552e40 &record i (+0x10 + i * 0x20), returned as an int
    int Func_552e30(); // 0x552e30 count of the 0x20-byte records at +0x10 (field_6), 0 when bit 0 of field_7 is set
    char field_0[6];          // +0x0
    signed char field_6;      // +0x6 record count (0x552e30)
    unsigned char field_7;    // +0x7 flags (0x552e30)
    int field_8;              // +0x8
    int field_c;              // +0xc
    union {
        char* field_10;       // +0x10 0x20-byte records (two points: +0, +0x10; 0x55ee80)
        class CColLine* m_pLines; // +0x10 gta-reversed (CCollisionData::m_pLines; the vehicles' suspension lines)
    };
};
