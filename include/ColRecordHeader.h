#pragma once
// The header of one collision model record in a COL file (the first 0x20 bytes; body follows at +0x20).
// Layout as read by LoadCollFirstTime (unit_5cddb0.cpp): the fourcc (COLL, COL2, COL3, COL4 -> version 0..3),
// the record size after the first 8 bytes, the model name (22 bytes, copied with the id as 0x18 bytes),
// and the model id as a 16-bit value at +0x1e.
struct ColRecordHeader {
    int fourcc;              // +0x0 "COLL" / "COL2" / "COL3" / "COL4"
    int size;                // +0x4 record size without the 8 bytes of fourcc and size
    char name[0x16];        // +0x8 model name
    unsigned short modelId; // +0x1e model index
};
typedef char ColRecordHeader_size_check[sizeof(ColRecordHeader) == 0x20 || sizeof(void*) != 4 ? 1 : -1];
