#pragma once
#include <stddef.h>
#include "DirEntry.h"
void* operator_new_8535ae(unsigned size); // 0x8535ae
// CDirectory: shared class of the units' copies CDirectory_40a, CDirectory_4e0, CDirectory_541, CDirectory_5bc, CDirectory_5bf, CDirectory_5cc (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
// cd image directory: entries (0x20: offset +0, size +4 (u16), name +8)
class CDirectory {
public:
    static void* operator new(size_t size) { return operator_new_8535ae((unsigned)size); } // (the 0x10-byte object of 0x765bc0, was CArray32's; calls the allocator operator_new_8535ae above)
    bool FindItem_541de0(unsigned key, int* offset, int* size);        // 0x541de0 by name key (the other one takes the name)
    void Add(const CDirEntry* e);                                      // 0x541c30 (from unit_5cddb0.cpp)
    CDirEntry* Find(const char* name);                                // 0x541d60
    bool FindItem(const char* name, unsigned* offset, unsigned* size); // 0x541db0
    CDirectory();                                                      // 0x541ba0
    CDirectory(int capacity);                                          // 0x541bb0 owns an array of capacity 0x20-byte entries (the cutscene directory 0xbd62b4 is built with 0x200)
    ~CDirectory();                                                     // 0x541bf0
    CDirEntry* entries;                                                 // +0x0
    int capacity;                                                      // +0x4
    int count;                                                         // +0x8
    bool owns;                                                         // +0xc the entries are ours (0x541bf0 frees them; Init clears it)
    void Init(int n, CDirEntry* entries);                                 // 0x541c10  (from unit_5bb5d7.cpp)
    void ReadDirFile(const char* name);                                // 0x541c70  (from unit_5bb5d7.cpp)
};
