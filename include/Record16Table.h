#pragma once
// CRecord16Table: name from behaviour (a table of 16-byte records at this; Clear_778dd0 clears the fields of
// record idx: dword +0, word +4, byte +6). The owner is unknown; no caller in the tree.
class CRecord16Table {
public:
    void Clear_778dd0(int idx); // 0x778dd0
};
