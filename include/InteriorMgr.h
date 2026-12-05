#pragma once
#include "Unk_5a74b0.h"
struct CVector;
class CEntity;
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
    CRec_5a7770* Func_5ae380(CVector* p);     // 0x5ae380
    void Func_5ae460(CListNode_4b0300* node); // 0x5ae460
    // 0x5ae5d0 ret 4: the argument is an object (ped) with 0x404b30 (its position) called on it; compared against the node's ids
    CRec_5a7770* Func_5ae5d0(void* ped);                              // 0x5ae5d0
    void Func_5ae9d0(CEntry_5ae9d0* e, int n, int max, float radius); // 0x5ae9d0
    int Func_5aedc0(CEntry_5ae9d0* e, int max);                       // 0x5aedc0
    bool Func_5aef60();                                               // 0x5aef60
    // layout from the accesses of its methods and the constructor 0x5ae470 (size 0x4758)
    CRec_5a7770 m_recs[8];   // +0x0
    CList_4b0300 m_list3ca0; // +0x3ca0
    CRec_5adf40 m_recs2[8];  // +0x3cac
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
