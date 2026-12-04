#pragma once
// Collision placeholders (line, link node, col data, col model) shared by the units split from unit_40418d.cpp.
// CColData_414 and CColData_41a are two partial views of the same data block (to be unified).
// collision line / disk copy (0x1b bytes used of 0x1c)
struct CColLine_410 {
    CColLine_410* Assign(const CColLine_410* o);
    void Set(const CVector& mn, const CVector& mx, unsigned char m, unsigned char p, unsigned char l); // 0x410040
    int d[6];
    short s;
    char c;
};

// Collision data helpers (layout in unit_546ce4.cpp, CColData_547). The triangle planes (+0x1c) live
// in a link list (0x9dd4ac free head, node: +4 prev, +8 next).
struct CLinkNode_414 {
    void* item;
    CLinkNode_414* prev;
    CLinkNode_414* next;
};
struct CColData_414 {
    CLinkNode_414* GetPlanesLink();            // 0x41a460
    void RemoveTrianglePlanes();               // 0x41a420
    void RemoveVolumes();                      // 0x419dc0
    int Func_410340();                         // 0x410340
    void CalculateTrianglePlanes();            // 0x41a320
    void SetLinkPtr(CLinkNode_414* n);         // 0x41a440
    void GetVertex(CVector* out, int i);       // 0x41a380
    void GetShadowVertex(CVector* out, int i); // 0x41a3d0
    union {
        char b[0x30];
        struct { // the pointer slots as real pointers (+0x8.. read as char* by the units); b stays for the other offsets
            char pad_0[8];
            char* field_8;
            char* field_c;
            char* field_10;
            char* field_14;
            char* field_18;
            char* field_1c; // the triangle planes
            char pad_20[0x10];
        };
    };
};
// Collision model (0x30): bounding box +0 (min, max), sphere +0x18 (centre, radius), +0x28 col slot,
// flags +0x29 (2: data in one block, 4: owns its data), data +0x2c.
struct CColData_41a {
    void RemoveVolumes(); // 0x419dc0
};
struct CColModel_41a {
    CColModel_41a();
    ~CColModel_41a();
    void RemoveCollisionVolumes(); // 0x41a750
    float boxMin[3], boxMax[3];
    float sphere[4];
    char slot;           // +0x28
    unsigned char flags; // +0x29
    short pad_2a;
    CColData_41a* data; // +0x2c
};
