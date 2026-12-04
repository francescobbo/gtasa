#pragma once
#include "List_4b0300.h"
#include "Rect.h"
#include "Vector.h"
// The manager built by 0x5ae470 (placeholder names, class unknown) and its two record types.

struct CRec_5a7770 {                                                                                                                                               // 0x794 bytes
    void Func_5a93b0(struct CPoint_5ae9d0* p);                                                                                                                     // 0x5a93b0
    CRec_5a7770();                                                                                                                                                 // 0x5a7770
    void Func_5b0410();                                                                                                                                            // 0x5b0410
    unsigned int Func_5af580(int, int, int, int, int);                                                                                                             // 0x5af580
    void Func_5a77d0();                                                                                                                                            // 0x5a77d0
    void Func_5a7870(int param_2, int param_3, int* param_4, int* param_5, int* param_6, int* param_7, int param_8);                                               // 0x5a7870
    int Func_5a8890(int p2, int p3, int p4, int p5, int p6, int p7, int p8, int p9, int* p10, int* p11, int* p12, int* p13, unsigned int* p14, unsigned int* p15); // 0x5a8890
    int Func_5a8aa0(int p2, int p3, int p4, float p5, int p6, int p7, int p8, int* o1, int* o2, int* o3, unsigned int* o4, unsigned int* o5);                      // 0x5a8aa0
    void Func_5ad370(int param_2, int param_3, unsigned int param_4);                                                                                              // 0x5ad370
    void Func_5ad470(int param_2, int param_3, unsigned int param_4);                                                                                              // 0x5ad470
    unsigned int Func_5af210(int, int, int, int, int);                                                                                                             // 0x5af210
    void Func_5af740();                                                                                                                                            // 0x5af740
    void Func_5afc30();                                                                                                                                            // 0x5afc30
    void Func_5afdb0();                                                                                                                                            // 0x5afdb0
    unsigned int Func_5afe70(int, int, int, int, int);                                                                                                             // 0x5afe70
    void Func_5a7a40();                                                                                                                                            // 0x5a7a40
    ~CRec_5a7770();                                                                                                                                                // 0x5a67e0
    CPair_4b02c0 m_pair;                                                                                                                                           // +0x0 list node {prev, next}; field_8 a sort key (see 0x5aef60)
    struct CNode_5ae1b0* m_node;                                                                                                                                   // +0xc
    int field_10;                                                                                                                                                  // +0x10
    void* field_14;                                                                                                                                                // +0x14
    char pad_18[0x44];
    CList_4b0300 m_list; // +0x5c
    char pad_68[0x384];
    short field_3ec; // +0x3ec -1 in the ctor
    char pad_3ee[0x2];
    short field_3f0; // +0x3f0 -1 in the ctor
    char pad_3f2[0x3a2];
};
typedef char CRec_5a7770_size_check[sizeof(CRec_5a7770) == 0x794 || sizeof(void*) != 4 ? 1 : -1];

struct CRec_5adf40 {     // 0xbc bytes
    CRec_5adf40();       // 0x5adf40
    ~CRec_5adf40();      // 0x5adf50
    CPair_4b02c0 m_pair; // +0x0
    char pad_c[0xb0];
};
typedef char CRec_5adf40_size_check[sizeof(CRec_5adf40) == 0xbc || sizeof(void*) != 4 ? 1 : -1];

// one point of an entity: an offset in its frame, +0x10 handed to the records, +0x11 an id
struct CPoint_5ae9d0 {
    CVector offset;         // +0x0
    unsigned char field_10; // +0x10
    char id;                // +0x11
};
class CEntity;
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
    void Func_5aa1a0(CEntity* e, int id); // 0x5aa1a0
    void Func_5aa200(CRec_5a7770* r);     // 0x5aa200
    void Func_5aae60();                   // 0x5aae60
    void Func_5aadd0();                   // 0x5aadd0
    void Func_5aaf50();                   // 0x5aaf50
    void Func_5ac5b0();                   // 0x5ac5b0
    char pad_0[0x4];
    CNode_5ae1b0* next; // +0x4
    CEntity* entity;    // +0x8
    char pad_c;
    char id; // +0xd
    char pad_e[0x22];
    int field_30; // +0x30
    char pad_34[0x2];
    char numIds; // +0x36
    char pad_37;
    int ids[16];             // +0x38 (Func_5aa1a0 clears 16 words from +0x38 ...)
    int field_78[16];        // +0x78 (... and 16 from +0x78)
    unsigned short field_b8; // +0xb8
    unsigned char field_ba;  // +0xba
    char pad_bb;
};
typedef char CNode_5ae1b0_size_check[sizeof(CNode_5ae1b0) == 0xbc || sizeof(void*) != 4 ? 1 : -1]; // 0x5ae470 allocates 0xbc-byte nodes

class CUnk_5ae470 {
public:
    CUnk_5ae470();                                                                          // 0x5ae470
    unsigned int Func_5ae380(unsigned int param_2);                                         // 0x5ae380
    unsigned int Func_5ae5d0(int param_2);                                                  // 0x5ae5d0
    void Func_5ae0e0(int param_2);                                                          // 0x5ae0e0
    int Func_5ae260(int param_2, int param_3, float param_4, float param_5, float param_6); // 0x5ae260
    int Func_5ae2f0(int param_2);                                                           // 0x5ae2f0
    void Func_5ae330(int param_2, unsigned char param_3);                                   // 0x5ae330
    ~CUnk_5ae470();                                                                         // 0x5ae530
    void Func_5adf70();                                                                     // 0x5adf70
    CNode_5ae1b0* Func_5ae1b0(int id);                                                      // 0x5ae1b0
    void Func_5ae9d0(CEntry_5ae9d0* e, int n, int max, float radius);                       // 0x5ae9d0
    int Func_5aedc0(CEntry_5ae9d0* e, int max);                                             // 0x5aedc0
    bool Func_5aef60();                                                                     // 0x5aef60
    bool Func_5ae1f0(int id);                                                               // 0x5ae1f0
    bool Func_5ae220(void* p);                                                              // 0x5ae220
    void Func_5ae460(CListNode_4b0300* node);                                               // 0x5ae460
    CRec_5a7770 m_recs[8];                                                                  // +0x0
    CList_4b0300 m_list3ca0;                                                                // +0x3ca0
    CRec_5adf40 m_recs2[8];                                                                 // +0x3cac
    CList_4b0300 m_list428c;                                                                // +0x428c
    CList_4b0300 m_list4298;                                                                // +0x4298
    char pad_42a4[0x498];
    int field_473c;  // +0x473c
    CRect m_rect;    // +0x4740 starts empty (1e6, -1e6, -1e6, 1e6)
    char field_4750; // +0x4750
    char field_4751; // +0x4751
    char pad_4752[0x2];
    int field_4754; // +0x4754 time of the last update (0xc0fd74)
};
