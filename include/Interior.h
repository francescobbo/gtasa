#pragma once
#include "List_4b0300.h"
#include "RwCamera.h"
struct CNode_5ae1b0;
struct CPoint_5ae9d0;

// gta-reversed Interior_c (size 0x794, 8 of them at the start of CInteriorMgr, see InteriorMgr.h); name and size from
// gta-reversed, the layout from the accesses of the units 0x5a6240 and 0x5a74b0. The merged copy of the former
// CRec_5a7770 (InteriorMgr.h) and of the per-unit views. +0xc group node, +0x14 box info (bytes +2/+3/+4 = width/depth/height,
// +0x1f the kind), +0x18 matrix, +0x68 the 30 x 30 byte tile grid (index x * 30 + y), +0x40c record count, +0x414 + n * 0x10
// records.
class Interior_c {
public:
    Interior_c();                                                                                                                                            // 0x5a7770
    ~Interior_c();                                                                                                                                           // 0x5a67e0
    void Func_5a7080(float param_2, float param_3, float* param_4);                                                                                          // 0x5a7080 tile -> world position
    void Func_5a6970(unsigned int param_2);                                                                                                                  // 0x5a6970 builds the matrix
    void Func_5a71b0(int param_2, int param_3, float param_4, float param_5);                                                                                // 0x5a71b0 adds info on a tile
    void Func_5a93b0(CPoint_5ae9d0* p);                                                                                                                      // 0x5a93b0
    void Func_5b0410();                                                                                                                                      // 0x5b0410
    unsigned int Func_5af580(int, int, int, int, int);                                                                                                       // 0x5af580
    void Func_5a77d0();                                                                                                                                      // 0x5a77d0
    void Func_5a7870(int param_2, int param_3, int* param_4, int* param_5, int* param_6, int* param_7, int param_8);                                         // 0x5a7870
    int Func_5a8890(int p2, int p3, int p4, int p5, int p6, int p7, int p8, int p9, int* p10, int* p11, int* p12, int* p13, unsigned int* p14, unsigned int* p15); // 0x5a8890
    int Func_5a8aa0(int p2, int p3, int p4, float p5, int p6, int p7, int p8, int* o1, int* o2, int* o3, unsigned int* o4, unsigned int* o5);                // 0x5a8aa0
    void Func_5ad370(int param_2, int param_3, unsigned int param_4);                                                                                        // 0x5ad370
    void Func_5ad470(int param_2, int param_3, unsigned int param_4);                                                                                        // 0x5ad470
    unsigned int Func_5af210(int, int, int, int, int);                                                                                                       // 0x5af210
    void Func_5af740();                                                                                                                                      // 0x5af740
    void Func_5afc30();                                                                                                                                      // 0x5afc30
    void Func_5afdb0();                                                                                                                                      // 0x5afdb0
    unsigned int Func_5afe70(int, int, int, int, int);                                                                                                       // 0x5afe70
    void Func_5a7a40();                                                                                                                                      // 0x5a7a40
    // methods the units 0x5a6240 / 0x5a74b0 wrote as per-unit views (ecx = the interior at every call site)
    int Func_5a6830(int e);                                                                                                                      // 0x5a6830 the list node (m_list) whose +8 is e, or 0
    unsigned char Func_5a6d90(int x, int y);                                                                                                                 // 0x5a6d90 the tile (1 outside the grid)
    int Func_5a6de0(int x, int y, int dir, int run);                                                                                                         // 0x5a6de0 free steps in a direction
    void Func_5a6f00(int param_2, int param_3, int param_4);                                                                                                 // 0x5a6f00
    void Func_5a6ba0(int x, int y, int w, int h, int v, char flag);                                                                                          // 0x5a6ba0 fills a rectangle of tiles
    bool Func_5a6b10(int x, int y, int w, int h, char skipTab);                                                                                              // 0x5a6b10 rectangle of tiles all free
    void Func_5a6c70(int param_2, int param_3, unsigned int param_4, unsigned int param_5);                                                                  // 0x5a6c70
    void Func_5a6fc0(unsigned int want, int* outX, int* outY);                                                                                               // 0x5a6fc0
    bool Func_5a70f0(int param_1, int param_2, int* param_3, int* param_4);                                                                                  // 0x5a70f0
    unsigned int Func_5a7330(unsigned char, float, float, int, unsigned int);                                                                                // 0x5a7330
    int Func_5a6860(float*, float, float, float);                                                                                                            // 0x5a6860 point inside the box
    unsigned char Func_5a95f0(int r, int corners);                                                                                                           // 0x5a95f0 the world corners of the cells a record covers
    unsigned int Func_5af3d0(int, float, float, unsigned int, unsigned int, int);                                                                            // 0x5af3d0
    unsigned int Func_5a8200();                                                                                                                              // 0x5a8200
    unsigned int Func_5afb50(unsigned int param_2, int param_3, float param_4, int param_5);                                                                 // 0x5afb50
    int Func_5b0190(int param_2);                                                                                                                             // 0x5b0190
    void Func_5b02f0();                                                                                                                                       // 0x5b02f0
    void Func_5b04a0();                                                                                                                                       // 0x5b04a0
    void Func_5b08a0();                                                                                                                                       // 0x5b08a0
    void Func_5b0420(int param_2, int param_3, int param_4);                                                                                                  // 0x5b0420
    void Func_5b0ad0(unsigned char param_2);                                                                                                                  // 0x5b0ad0
    void Func_5a6a60();                                                                                                                      // 0x5a6a60
    unsigned int Func_5a8c20(char, int, float, float, float, float);                                                                                         // 0x5a8c20 ret 0x18
    int Func_5b0050(int, int, int, int);                                                                                                                     // 0x5b0050 ret 0x10

    CPair_4b02c0 m_pair;     // +0x0 list node {prev, next}; field_8 a sort key (see 0x5aef60)
    CNode_5ae1b0* m_pGroup;  // +0xc (named m_node in the former CRec_5a7770 copy)
    int field_10;            // +0x10
    unsigned char* m_box;    // +0x14 (named field_14 in the former copy)
    RwMatrix m_matrix;       // +0x18 identity plus the position from 0x5a6970; flags 0x20003
    char pad_58[0x4];
    CList_4b0300 m_list; // +0x5c
    char m_tiles[0x384]; // +0x68 30 x 30 tile grid, index x * 30 + y
    short field_3ec;     // +0x3ec -1 in the ctor
    char pad_3ee[0x2];
    short field_3f0; // +0x3f0 -1 in the ctor
    char pad_3f2[0x3a2]; // pad_3f2[26] = +0x40c: the count of the records at +0x414 (max 16, 0x10 bytes each)
};
typedef char Interior_c_size_check[sizeof(Interior_c) == 0x794 || sizeof(void*) != 4 ? 1 : -1];
