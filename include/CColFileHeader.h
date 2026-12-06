#pragma once
// The header of one collision record in a COL buffer (the 0x20 bytes before its body), read by
// LoadColFromBuffer_5483f0 (src/unit_5483f0.cpp). Offsets from that code: the tag dword ('COLL' and
// the version digits), the length dword, the model name (0x16 bytes, zero padded), then the model id
// (a short), and the body from +0x20.
struct CColFileHeader {
    int tag;           // +0x0 'COLL' (0x4c4c4f43), 'COL2', 'COL3', 'COL4' as a dword
    int len;           // +0x4
    char name[0x16];   // +0x8 model name
    unsigned short id; // +0x1e model id
};
typedef char CColFileHeader_size_check[sizeof(CColFileHeader) == 0x20 || sizeof(void*) != 4 ? 1 : -1];
