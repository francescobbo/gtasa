#pragma once
#include "List_4b0300.h"
#include "Rect.h"
#include "Vector.h"
// The record types of the manager CInteriorMgr (InteriorMgr.h, built by 0x5ae470).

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
    void Func_5aa1a0(CEntity* e, int id);                                                                              // 0x5aa1a0
    void Func_5aa200(CRec_5a7770* r);                                                                                  // 0x5aa200
    bool Func_5aa230(CRec_5a7770* a0);                                                                                 // 0x5aa230
    CRec_5a7770* Func_5aa280();                                                                                        // 0x5aa280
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
    char pad_0[0x4];
    CNode_5ae1b0* next; // +0x4
    CEntity* entity;    // +0x8
    char pad_c;
    char id;              // +0xd
    char pad_e;           // +0xe (flag byte, read as the first byte of a node by the code)
    char field_f;         // +0xf count of the records in recs
    CRec_5a7770* recs[8]; // +0x10 the records of this node (0 = free slot); Func_5aa200 fills, Func_5aa230 clears
    int field_30;         // +0x30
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
