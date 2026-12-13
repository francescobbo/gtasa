#pragma once
#include <stddef.h>
#include "Vector.h"

// Point-route pool record at 0xc018c8 (0x64 bytes per slot).
struct CPointRoute {
    CPointRoute& CopyFrom_67c6e0(const CPointRoute& source);
    CPointRoute& CopyFrom_661d10(const CPointRoute& source); // 0x661d10 (another copy)
    void CopyFrom_65d870(const CPointRoute& source);         // 0x65d870 (another copy, returns nothing)
    CVector* Func_60d0f0(int a0);                            // 0x60d0f0 &points[a0] (count +0, points +4, 12-byte CVector)
    static void* operator new(size_t size);                  // 0x4680e0 from the pool at 0xc018c8
    CPointRoute() { count = 0; }                             // inline in the task constructors
    bool Add_4939e0(const CVector* p);                       // 0x4939e0 appends a point; false when full
    void Remove_60d120(int i);                               // 0x60d120 removes point i, moving the later ones down
    bool Equals_690d20(const CPointRoute* o);                // 0x690d20 same count and points
    bool Func_690d90(const CPointRoute* o);                  // 0x690d90 not equal (Equals_690d20, negated)
    void Reverse_690db0();                                   // 0x690db0
    CPointRoute* Func_660870(char a0);                       // 0x660870 (deleting dtor shape, as CNodeRoute::Func_692d60: returns this; frees it to the pool at 0xc018c8 through 0x4680f0 when bit 0 of a0 is set; no caller)
    void Add(const CVector& p) { // the same append as Add_4939e0, inline (from CRoute, which was this record's second copy)
        if (count < 8)
            points[count++] = p;
    }
    int count;
    CVector points[8];
};
typedef char CPointRoute_size_check[sizeof(CPointRoute) == 0x64 || sizeof(void*) != 4 ? 1 : -1];

// Node-route pool record at 0xc018d0 (0x24 bytes): a count and 8 path node addresses (area, node shorts)
struct CNodeRoute {
    int Func_690f70(); // 0x690f70 returns count
    void SetSize(int size);          // 0x690f80 count = size when size <= 8 (name from the Android source: CNodeRoute::SetSize, Route.h; between 0x690f70 and Reverse)
    void Reverse_690fa0();           // 0x690fa0
    unsigned* Func_690f60(int a0);    // 0x690f60 address of nodes[a0]
    CNodeRoute* Func_692d60(char a0); // 0x692d60 (deleting dtor shape: returns this; frees to the pool when bit 0 of a0 is set)
    int count;                        // +0x0
    unsigned nodes[8];                // +0x4 (CNodeAddress: area id, node id shorts)
};
typedef char CNodeRoute_size_check[sizeof(CNodeRoute) == 0x24 || sizeof(void*) != 4 ? 1 : -1];
