#pragma once
// The header of a collision chunk in a model file (COLL / COL2 / COL3 / COL4), as 0x419b70 reads it into
// the scratch buffer: the collision data follows. Field names from the layout of the COL file format.
struct CColFileHeader {
    int tag;                // +0x0 "COLL", "COL2", "COL3" or "COL4"
    int size;               // +0x4 the size of the rest of the chunk
    char name[22];          // +0x8 the model name
    unsigned short modelId; // +0x1e
    char body[1];           // +0x20 the collision data (variable length)
};
typedef char CColFileHeader_size_check[sizeof(CColFileHeader) == 0x24 || sizeof(void*) != 4 ? 1 : -1];
