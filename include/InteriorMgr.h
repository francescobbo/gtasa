#pragma once
#include "List_4b0300.h"
#include "Rect.h"
#include "Vector.h"
#include "Interior.h"
class CEntity;
// The record types of the manager CInteriorMgr (built by 0x5ae470); formerly Unk_5a74b0.h.

// one point of an entity: an offset in its frame, +0x10 handed to the records, +0x11 an id
struct CPoint_5ae9d0 {
    CVector offset;         // +0x0
    unsigned char field_10; // +0x10
    char id;                // +0x11
};
// a candidate entity with up to 8 points, sorted and culled by 0x5ae9d0 (0x50 bytes, arrays of 0x20 on the stack)
struct CEntry_5ae9d0 {
    CEntity* entity;          // +0x0
    int count;                // +0x4
    CPoint_5ae9d0* points[8]; // +0x8
    int vals[8];              // +0x28
    float minDist;            // +0x48 nearest point's squared 2d distance to the camera
    bool skip;                // +0x4c
};
typedef char CEntry_5ae9d0_size_check[sizeof(CEntry_5ae9d0) == 0x50 || sizeof(void*) != 4 ? 1 : -1];

// nodes of m_list428c (free ones in m_list4298): +0x4 next, +0x36 count of the ids at +0x38
struct CNode_5ae1b0 {
    void Func_5aa1a0(CEntity* e, int id);                                                                              // 0x5aa1a0
    void Func_5aa200(Interior_c* r);                                                                                  // 0x5aa200
    bool Func_5aa230(Interior_c* a0);                                                                                 // 0x5aa230
    Interior_c* Func_5aa280();                                                                                        // 0x5aa280
    bool Func_5aa340(int id, int* outEntry, int* outObj);                                                              // 0x5aa340
    bool Func_5aa430(int kind, float x, float y, float z, float radius, char** outEntry, int* outObj, float* outDist); // 0x5aa430
    void Func_5a9860(int p1, int p2, int mode, int p4, int p5, int p6);                                                // 0x5a9860
    void Func_5ad2b0(int a0, int a1, int a2, int a3);                                                                  // 0x5ad2b0
    int Func_5aa7c0(int i);                                                                                            // 0x5aa7c0 ids[i]
    CEntity* Func_5aa800();                                                                                            // 0x5aa800 entity
    void Func_5aa7d0(int a0);                                                                                          // 0x5aa7d0
    void Func_5aae60();                                                                                                // 0x5aae60
    void Func_5aadd0();                                                                                                // 0x5aadd0
    void Func_5aaf50();                                                                                                // 0x5aaf50
    void Func_5ac5b0();                                                                                                // 0x5ac5b0
    CNode_5ae1b0();  // 0x5adf40 (builds m_pair; was CRec_5adf40)
    ~CNode_5ae1b0(); // 0x5adf50
    int Func_5aa2f0(int kind);        // 0x5aa2f0 counts the table entries of the given type over the node's records
    void Func_5aaa50(int id);         // 0x5aaa50 drops id from ids
    __declspec(noinline) void Func_5aacd0();               // 0x5aacd0 requests the anim block of the node's kind
    bool Func_5aae20(unsigned int a); // 0x5aae20 a record whose first byte of the box is a
    void Func_5aa820();               // 0x5aa820
    void Func_5aa840();               // 0x5aa840
    __declspec(noinline) void Func_5ac560();               // 0x5ac560
    __declspec(noinline) void Func_5ac500();               // 0x5ac500
    void Func_5aaab0();               // 0x5aaab0
    // +0x0..0xb: the list node {prev, next, entity} (the 0x4b02c0 pair): Next() / Entity() read it
    CNode_5ae1b0* Next() { return (CNode_5ae1b0*)m_pair.field_4; }
    CEntity* Entity() { return (CEntity*)(intptr_t)m_pair.field_8; }
    CPair_4b02c0 m_pair;
    char pad_c;
    char id;              // +0xd
    char field_e;         // +0xe flag byte
    char field_f;         // +0xf count of the records in recs
    Interior_c* recs[8]; // +0x10 the records of this node (0 = free slot); Func_5aa200 fills, Func_5aa230 clears
    int field_30;         // +0x30
    char pad_34[0x2];
    char numIds; // +0x36
    char pad_37;
    int ids[16];             // +0x38 (Func_5aa1a0 clears 16 words from +0x38 ...)
    int field_78[16];        // +0x78 (... and 16 from +0x78)
    unsigned char field_b8;  // +0xb8
    unsigned char field_b9;  // +0xb9
    unsigned char field_ba;  // +0xba
    char pad_bb;
};
typedef char CNode_5ae1b0_size_check[sizeof(CNode_5ae1b0) == 0xbc || sizeof(void*) != 4 ? 1 : -1]; // 0x5ae470 allocates 0xbc-byte nodes

// CInteriorMgr: shared class of the units' copies CInteriorMgr_5d7, CInteriorMgr_60d, CInteriorMgr_699 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CInteriorMgr {
public:
    bool Func_5de7d0();                                                                     // 0x5de7d0  (from unit_5d7270.cpp)
    bool Func_5adff0(CEntity* e, CVector* corners);                                         // 0x5adff0  (from unit_60ba50.cpp)
    bool Func_5ae050(int a);                                                                // 0x5ae050
    CInteriorMgr();                                                                         // 0x5ae470
    ~CInteriorMgr();                                                                        // 0x5ae530
    void Func_5adfc0(char v);                                                               // 0x5adfc0 sets +0x4750
    void Func_5adfd0(char v);                                                               // 0x5adfd0 sets +0x4751
    void Func_5adfe0(char v);                                                               // 0x5adfe0 sets +0x4752
    void Func_5adf70();                                                                     // 0x5adf70
    void Func_5ae0e0(int param_2);                                                          // 0x5ae0e0
    CNode_5ae1b0* Func_5ae1b0(int id);                                                      // 0x5ae1b0
    bool Func_5ae1f0(int id);                                                               // 0x5ae1f0
    bool Func_5ae220(void* p);                                                              // 0x5ae220
    int Func_5ae260(int param_2, int param_3, float param_4, float param_5, float param_6); // 0x5ae260
    int Func_5ae2f0(int param_2);                                                           // 0x5ae2f0
    void Func_5ae330(int param_2, unsigned char param_3);                                   // 0x5ae330
    // 0x5ae380 ret 4: the argument is a pointer (passed on to 0x5a6860 as the point), the result an entry pointer (pointer-sized: eax from [node+0x10+i*4])
    Interior_c* Func_5ae380(CVector* p);      // 0x5ae380
    void Func_5ae460(CListNode_4b0300* node); // 0x5ae460
    // 0x5ae5d0 ret 4: the argument is an object (ped) with 0x404b30 (its position) called on it; compared against the node's ids
    Interior_c* Func_5ae5d0(void* ped);                            // 0x5ae5d0
    void Func_5ae9d0(CEntry_5ae9d0* e, int n, int max, float radius); // 0x5ae9d0
    int Func_5aedc0(CEntry_5ae9d0* e, int max);                       // 0x5aedc0
    bool Func_5aef60();                                               // 0x5aef60
    // layout from the accesses of its methods and the constructor 0x5ae470 (size 0x4758)
    Interior_c m_recs[8];    // +0x0
    CList_4b0300 m_list3ca0; // +0x3ca0
    CNode_5ae1b0 m_recs2[8]; // +0x3cac (the pool of the nodes; was CRec_5adf40, the same 0xbc-byte record)
    CList_4b0300 m_list428c; // +0x428c
    CList_4b0300 m_list4298; // +0x4298
    int field_42a4;          // +0x42a4
    char pad_42a8[0x100];
    int field_43a8; // +0x43a8
    char pad_43ac[0x380];
    int field_472c; // +0x472c
    int field_4730; // +0x4730
    int field_4734; // +0x4734
    int field_4738; // +0x4738
    int field_473c; // +0x473c
    CRect m_rect;   // +0x4740 starts empty (1e6, 1e6, -1e6, -1e6)
    // +0x4750: two flag bytes (0x5adfc0, 0x5adfd0 store chars); 0x5de7d0 stores both at once as 0x100
    union {
        short field_4750; // +0x4750
        struct {
            char flag_4750; // +0x4750
            char flag_4751; // +0x4751
        };
    };
    char field_4752; // +0x4752 (0x5adfe0)
    char pad_4753[0x1];
    int field_4754; // +0x4754 time of the last update (0xc0fd74)
};
typedef char CInteriorMgr_size_check[sizeof(CInteriorMgr) == 0x4758 || sizeof(void*) != 4 ? 1 : -1];
extern CInteriorMgr gInteriorMgr; // 0xc3c788
