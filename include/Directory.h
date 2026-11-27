#pragma once
// CDirectory: shared class of the units' copies CDirectory_40a, CDirectory_4e0, CDirectory_541, CDirectory_5bc, CDirectory_5bf, CDirectory_5cc (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CDirectory {
public:
    bool FindItem(const char* name, unsigned* offset, unsigned* size); // 0x541db0  (from unit_4071e0.cpp)
    void Init(int n, void* entries); // 0x541c10  (from unit_5bb5d7.cpp)
    void ReadDirFile(const char* name); // 0x541c70  (from unit_5bb5d7.cpp)
};
