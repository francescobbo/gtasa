#pragma once
// Name inferred from behaviour: 0x541d20 writes `count` records of 0x20 bytes (the buffer at +0) to a file.
// Layout from that method only: the size is unknown.
class CRecordBuffer {
public:
    bool SaveToFile(const char* fileName); // 0x541d20 (callers set ecx = this); true when every record was written
    char* records;                         // +0x0 count * 0x20 bytes
    char pad_4[0x4];
    unsigned int count;                    // +0x8 number of 0x20-byte records
};
