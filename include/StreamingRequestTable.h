#pragma once
class CStreamingRequestEntry { // name inferred: 0x20-byte table element whose first byte 0x407200 reads
public:
    char field_0; // +0x0
    char pad_1[0x1f];
};

class CStreamingRequestTable { // name inferred: 0x407200 returns the first byte of the 0x20-byte element a0 of the table at +4
public:
    char Func_407200(int a0);
    char pad_0[0x4];
    CStreamingRequestEntry field_4[1]; // +0x4
};
