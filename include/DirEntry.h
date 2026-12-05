#pragma once
// CDirEntry: shared class of the units' copies CDirEntry_541, CDirEntry_5d2 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
#include <stddef.h>
class CDirEntry {
public:
    unsigned offset;                  // +0x0 (sectors; the image number goes in the top byte)
    unsigned short streamingSize;     // +0x4
    unsigned short sizeInArchive;     // +0x6
    char name[24];                    // +0x8
    static void* operator new[](size_t size); // 0x8535ae the array allocation of CDirectory(int) (0x541bb0)
};
typedef char CDirEntry_size_check[sizeof(CDirEntry) == 0x20 || sizeof(void*) != 4 ? 1 : -1];
