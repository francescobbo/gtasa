#pragma once

// Two 24-byte strings, as copied by 0x46f270 and 0x46f2d0.
class CUnk_46f270 {
public:
    CUnk_46f270(const char* first, const char* second); // 0x46f270
    void CopyFrom(const CUnk_46f270* source);           // 0x46f2d0

    char field_0[0x18];  // +0x00
    char field_18[0x18]; // +0x18
};

typedef char CUnk_46f270_size_check[sizeof(CUnk_46f270) == 0x30 || sizeof(void*) != 4 ? 1 : -1];
