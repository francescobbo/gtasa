#pragma once
class CStreamingRequestEntry { // name inferred: 0x20-byte table element whose first byte 0x407200 reads
public:
    char field_0; // +0x0
    char pad_1[0x1f];
};

class CStreamingRequestTable { // name inferred: 0x407200 returns the first byte of the 0x20-byte element index of the table at +4
public:
    char GetEntryFirstByte(int index);
    char pad_0[0x4];
    CStreamingRequestEntry field_4[1]; // +0x4
};
