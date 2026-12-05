#pragma once
#include "List_4b0300.h"
#include "RwCamera.h"
#include "C2dEffectInterior.h"
struct InteriorGroup_c;

// Interior_c (size 0x794, 8 of them at the start of InteriorManager_c, see InteriorMgr.h); names from gta-reversed
// (Interior/Interior_c.h) wherever the behaviour agrees, the layout from the accesses of the units 0x5a6240 and 0x5a74b0.
// +0xc the group, +0x14 the interior effect's tEffectInterior (width / depth / height at +2/+3/+4), +0x18 matrix,
// +0x68 the 30 x 30 byte tile grid (index x * 30 + y), +0x40c the count of the goto points at +0x414 (0x10 bytes each),
// +0x40d the count of the 0x20-byte interior infos at +0x590, +0x790 / +0x791 the furniture group and sub id.
class Interior_c {
public:
    Interior_c();                                                                                                                                            // 0x5a7770
    ~Interior_c();                                                                                                                                           // 0x5a67e0
    void GetTileCentre(float param_2, float param_3, float* param_4);                                                                                          // 0x5a7080 tile -> world position
    void CalcMatrix(CVector* translation);                                                                                                                  // 0x5a6970 builds the matrix
    void AddGotoPt(int param_2, int param_3, float param_4, float param_5);                                                                                // 0x5a71b0 adds info on a tile
    void Init(C2dEffectInterior* p);                                                                                                                      // 0x5a93b0
    void Shop_FurnishCeiling();                                                                                                                                      // 0x5b0410
    unsigned int Office_PlaceEdgeDesks(int, int, int, int, int);                                                                                                       // 0x5af580
    void Exit();                                                                                                                                      // 0x5a77d0
    void FindBoundingBox(int param_2, int param_3, int* param_4, int* param_5, int* param_6, int* param_7, int param_8);                                         // 0x5a7870
    int PlaceFurnitureOnWall(int p2, int p3, int p4, int p5, int p6, int p7, int p8, int p9, int* p10, int* p11, int* p12, int* p13, unsigned int* p14, unsigned int* p15); // 0x5a8890
    int PlaceFurnitureInCorner(int p2, int p3, int p4, float p5, int p6, int p7, int p8, int* o1, int* o2, int* o3, unsigned int* o4, unsigned int* o5);                // 0x5a8aa0
    void Lounge_AddChairInfo(int param_2, int param_3, unsigned int param_4);                                                                                        // 0x5ad370
    void Lounge_AddSofaInfo(int param_2, int param_3, unsigned int param_4);                                                                                        // 0x5ad470
    unsigned int Office_PlaceEdgeFillers(int, int, int, int, int);                                                                                                       // 0x5af210
    void Office_FurnishEdges();                                                                                                                                      // 0x5af740
    void Office_FurnishCenter();                                                                                                                                      // 0x5afc30
    void FurnishOffice();                                                                                                                                      // 0x5afdb0
    unsigned int Shop_Place3PieceUnit(int, int, int, int, int);                                                                                                       // 0x5afe70
    void CalcExitPts();                                                                                                                                      // 0x5a7a40
    // methods the units 0x5a6240 / 0x5a74b0 wrote as per-unit views (ecx = the interior at every call site)
    int GetFurnitureEntity(int e);                                                                                                                      // 0x5a6830 the list node (m_list) whose +8 is e, or 0
    unsigned char GetTileStatus(int x, int y);                                                                                                                 // 0x5a6d90 the tile (1 outside the grid)
    int GetNumEmptyTiles(int x, int y, int dir, int run);                                                                                                         // 0x5a6de0 free steps in a direction
    void Func_5a6f00(int param_2, int param_3, int param_4);                                                                                                 // 0x5a6f00
    void SetTilesStatus(int x, int y, int w, int h, int v, char flag);                                                                                          // 0x5a6ba0 fills a rectangle of tiles
    bool CheckTilesEmpty(int x, int y, int w, int h, char skipTab);                                                                                              // 0x5a6b10 rectangle of tiles all free
    void SetCornerTiles(int param_2, int param_3, unsigned int param_4, unsigned int param_5);                                                                  // 0x5a6c70
    void GetRandomTile(unsigned int want, int* outX, int* outY);                                                                                               // 0x5a6fc0
    bool FindEmptyTiles(int param_1, int param_2, int* param_3, int* param_4);                                                                                  // 0x5a70f0
    unsigned int AddInteriorInfo(unsigned char, float, float, int, unsigned int);                                                                                // 0x5a7330
    int IsPtInside(float*, float, float, float);                                                                                                            // 0x5a6860 point inside the box
    unsigned char GetBoundingBox(int r, int corners);                                                                                                           // 0x5a95f0 the world corners of the cells a record covers
    unsigned int Office_PlaceDesk(int, float, float, unsigned int, unsigned int, int);                                                                            // 0x5af3d0
    unsigned int IsVisible();                                                                                                                              // 0x5a8200
    unsigned int Office_PlaceDeskQuad(unsigned int param_2, int param_3, float param_4, int param_5);                                                                 // 0x5afb50
    int Shop_PlaceCounter(int param_2);                                                                                                                             // 0x5b0190
    void Shop_PlaceFixedUnits();                                                                                                                                       // 0x5b02f0
    void Shop_FurnishEdges();                                                                                                                                       // 0x5b04a0
    void Shop_FurnishAisles();                                                                                                                                       // 0x5b08a0
    void Shop_AddShelfInfo(int param_2, int param_3, int param_4);                                                                                                  // 0x5b0420
    void FurnishShop(unsigned char param_2);                                                                                                                  // 0x5b0ad0
    void AddPickups();                                                                                                                       // 0x5a74b0 (was the free Func_5a74b0)
    void ResetTiles();                                                                                                                       // 0x5a9040
    void FurnishBedroom();                                                                                                                   // 0x5a9920
    void Kitchen_FurnishEdges();                                                                                                             // 0x5ac600
    void FurnishKitchen();                                                                                                                   // 0x5aceb0
    void Lounge_AddTV(int mode, int a3, int a4, int a5);                                                                                     // 0x5ad080 ret 0x10; only the first (mode, 0..3) is used so far
    void FurnishLounge();                                                                                                                    // 0x5ad620
    void Unfurnish();                                                                                                                    // 0x5a6a60
    void Bedroom_AddTableItem(int p1, int p2, int mode, int p4, int p5, int p6);                                                                                      // 0x5a9860 (declared on the group before: it reads m_box)
    void Lounge_AddHifi(int a0, int a1, int a2, int a3);                                                                                                        // 0x5ad2b0 (same)
    unsigned int PlaceObject(char, int, float, float, float, float);                                                                                         // 0x5a8c20 ret 0x18
    int Shop_PlaceEdgeUnits(int, int, int, int);                                                                                                                     // 0x5b0050 ret 0x10

    CFxListItem m_pair;      // +0x0 list node {prev, next}
    int field_8;             // +0x8 a sort key (see 0x5aef60)
    InteriorGroup_c* m_pGroup;  // +0xc (named m_node in the former CRec_5a7770 copy)
    int m_areaCode;            // +0x10
    tEffectInterior* m_box;  // +0x14 the interior effect's data (C2dEffectInterior + 0x10)
    RwMatrix m_matrix;       // +0x18 identity plus the position from 0x5a6970; flags 0x20003
    char pad_58[0x4];
    CList m_list; // +0x5c
    char m_tiles[0x384]; // +0x68 30 x 30 tile grid, index x * 30 + y
    short field_3ec;     // +0x3ec -1 in the ctor
    char pad_3ee[0x2];
    short field_3f0; // +0x3f0 -1 in the ctor
    char pad_3f2[0x3a2]; // pad_3f2[26] = +0x40c: the count of the records at +0x414 (max 16, 0x10 bytes each)
};
typedef char Interior_c_size_check[sizeof(Interior_c) == 0x794 || sizeof(void*) != 4 ? 1 : -1];
