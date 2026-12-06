#pragma once
// CRecord16Table: name from behaviour (a table of 16-byte records at this; Clear_778dd0 clears the fields of
// record idx: dword +0, word +4, byte +6). The owner is unknown; no caller in the tree.
struct Record16 { // the 16-byte record: only these three fields are touched (names unknown)
    int field_0;
    short field_4;
    char field_6;
    char pad_7[9];
};
class CRecord16Table {
public:
    Record16 m_records[1]; // +0x0 the table (its length is unknown)
    void Clear_778dd0(int idx); // 0x778dd0
};
