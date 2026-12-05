#pragma once
#include "LinkList.h"
// Collision placeholders shared by the units split from unit_40418d.cpp. What is left is CColData_414, a view of the
// CColData block (ColData.h; the real class has the same 0x30 layout; its methods 0x41a460.. would move there once the
// link-list owner is done with gColDataPlanesList). CColModel_41a / CColData_41a / CColLine_410 are gone (ColModel.h, ColBox.h).
// Collision data helpers. The triangle planes (+0x1c) live
// in a link list (gColDataPlanesList, 0x9dd494: used head/tail, free head 0x9dd4ac, free tail; node: +4 prev, +8 next).
struct CColData_414;
extern CLinkList<CColData_414*> gColDataPlanesList; // 0x9dd494
struct CColData_414 {
    CLinkNode<CColData_414*>* GetPlanesLink();            // 0x41a460
    void RemoveTrianglePlanes();               // 0x41a420
    void RemoveVolumes();                      // 0x419dc0
    int Func_410340();                         // 0x410340
    void CalculateTrianglePlanes();            // 0x41a320
    void SetLinkPtr(CLinkNode<CColData_414*>* n); // 0x41a440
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
