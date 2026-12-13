#pragma once
#include "List_4b0300.h"
#include "RwCamera.h"
#include "C2dEffectInterior.h"
#include "NodeAddress.h"
#include "InteriorInfo.h"
class CEntity;
class CObject;
struct InteriorGroup_c;
struct Furniture_c;


// one 0x10-byte goto point of Interior_c's table at +0x410 (written by AddGotoPt 0x5a71b0; names ours)
struct CInteriorGotoPt {
    char m_x;      // +0x0 the tile x
    char m_y;      // +0x1 the tile y
    char pad_2[2];
    CVector m_pos; // +0x4 the tile's world position (transformed by the interior's matrix)
};
typedef char CInteriorGotoPt_size_check[sizeof(CInteriorGotoPt) == 0x10 || sizeof(void*) != 4 ? 1 : -1];

class CEntity;
struct FurnitureItem;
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
    void Furnish();                                                                                                                                              // 0x5a6a20 dispatches by the interior effect type
    void CalcMatrix(CVector* translation);                                                                                                                  // 0x5a6970 builds the matrix
    void AddGotoPt(int param_2, int param_3, float param_4, float param_5);                                                                                // 0x5a71b0 adds info on a tile
    void Init(C2dEffectInterior* p);                                                                                                                      // 0x5a93b0
    void Shop_FurnishCeiling();                                                                                                                                      // 0x5b0410
    unsigned int Office_PlaceEdgeDesks(int, int, int, int, int);                                                                                                       // 0x5af580
    CEntity* Func_5a82c0(Furniture_c* obj, int x, int y, float p4, int p5, float p6, float* o1, float* o2, char p9); // 0x5a82c0 places one furniture piece (thiscall, ret 0x24)
    void Exit();                                                                                                                                   // 0x5a77d0
    void FindBoundingBox(int param_2, int param_3, int* param_4, int* param_5, int* param_6, int* param_7, int* param_8);                                         // 0x5a7870
    CEntity* PlaceFurnitureOnWall(int p2, int p3, int p4, int p5, int p6, int p7, int p8, int p9, int* p10, int* p11, int* p12, int* p13, unsigned int* p14, unsigned int* p15); // 0x5a8890
    CEntity* PlaceFurnitureInCorner(int p2, int p3, int p4, float p5, int p6, int p7, int p8, int* o1, int* o2, int* o3, unsigned int* o4, unsigned int* o5);                // 0x5a8aa0
    void Lounge_AddChairInfo(int param_2, int param_3, CEntity* param_4);                                                                                        // 0x5ad370
    void Lounge_AddSofaInfo(int param_2, int param_3, CEntity* param_4);                                                                                        // 0x5ad470
    unsigned int Office_PlaceEdgeFillers(int, int, int, int, int);                                                                                                       // 0x5af210
    void Office_FurnishEdges();                                                                                                                                      // 0x5af740
    void Office_FurnishCenter();                                                                                                                                      // 0x5afc30
    void FurnishOffice();                                                                                                                                      // 0x5afdb0
    unsigned int Shop_Place3PieceUnit(int, int, int, int, int);                                                                                                       // 0x5afe70
    void CalcExitPts();                                                                                                                                      // 0x5a7a40
    // methods the units 0x5a6240 / 0x5a74b0 wrote as per-unit views (ecx = the interior at every call site)
    FurnitureItem* GetFurnitureEntity(CEntity* e);                                                                                                                      // 0x5a6830 the list node (m_list) whose +8 is e, or 0
    int GetTileStatus(int x, int y);                                                                                                                 // 0x5a6d90 the tile (1 outside the grid)
    int GetNumEmptyTiles(int x, int y, int dir, int run);                                                                                                         // 0x5a6de0 free steps in a direction
    void Func_5a6f00(int param_2, int param_3, int param_4);                                                                                                 // 0x5a6f00
    void SetTilesStatus(int x, int y, int w, int h, int v, char flag);                                                                                          // 0x5a6ba0 fills a rectangle of tiles
    bool CheckTilesEmpty(int x, int y, int w, int h, char skipTab);                                                                                              // 0x5a6b10 rectangle of tiles all free
    void SetCornerTiles(int param_2, int param_3, unsigned int param_4, unsigned int param_5);                                                                  // 0x5a6c70
    void GetRandomTile(unsigned int want, int* outX, int* outY);                                                                                               // 0x5a6fc0
    bool FindEmptyTiles(int param_1, int param_2, int* param_3, int* param_4);                                                                                  // 0x5a70f0
    unsigned int AddInteriorInfo(unsigned char, float, float, int, CEntity*);                                                                                // 0x5a7330
    int IsPtInside(CVector*, float, float, float);                                                                                                            // 0x5a6860 point inside the box
    bool GetBoundingBox(FurnitureItem* r, CVector* corners);                                                                                                                    // 0x5a95f0 the world corners of the cells a record covers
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
    CObject* PlaceObject(char, Furniture_c*, float, float, float, float);                                                                                              // 0x5a8c20 ret 0x18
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
    CNodeAddress field_3ec; // +0x3ec a path node address: its ctor stores 0xffff in the area before field_3f0's does (0x5a7770); InteriorGroup.cpp copies a whole address into it
    CNodeAddress field_3f0; // +0x3f0 a path node address: the ctor stores -1 in its area (word), 0x6a1cfa (CreateFirstSubTask) copies it whole
    CVector m_outsidePos; // +0x3f4 the outside node's position (SetupPaths pass 2: three floats)
    CVector m_position; // +0x400 (gta-reversed name; by use: the x / y compared with the camera in 0x5a74b0)
    char m_gotoPointCount; // +0x40c the count of the goto points (AddGotoPt, 0x10-byte records from +0x410)
    signed char m_interiorInfosCount; // +0x40d (gta-reversed name; by use: the count of the 0x20-byte infos at +0x590, AddInteriorInfo)
    char pad_40e[0x2]; // +0x40e
    CInteriorGotoPt m_gotoPts[16]; // +0x410 the goto points, field_40c of them (AddGotoPt 0x5a71b0)
    char pad_510[0x2]; // +0x510
    char field_512; // +0x512 0x20-byte record (records at 0x512, 0x532, 0x552, 0x572); a short at +0 in some uses
    unsigned char field_513; // +0x513 (stored as 0xff by Interior/InteriorManager.cpp)
    float field_514; // +0x514
    float field_518; // +0x518
    float field_51c; // +0x51c
    char pad_520[0x4]; // +0x520
    float field_524; // +0x524
    float field_528; // +0x528
    float field_52c; // +0x52c
    char pad_530[0x2]; // +0x530
    unsigned short field_532; // +0x532 record 1 (only written as a short)
    float field_534; // +0x534
    float field_538; // +0x538
    float field_53c; // +0x53c
    char pad_540[0x4]; // +0x540
    float field_544; // +0x544
    float field_548; // +0x548
    float field_54c; // +0x54c
    char pad_550[0x2]; // +0x550
    char field_552; // +0x552 record 2
    char field_553; // +0x553
    float field_554; // +0x554
    float field_558; // +0x558
    float field_55c; // +0x55c
    char pad_560[0x4]; // +0x560
    float field_564; // +0x564
    float field_568; // +0x568
    float field_56c; // +0x56c
    char pad_570[0x2]; // +0x570
    char field_572; // +0x572 record 3
    char field_573; // +0x573
    float field_574; // +0x574
    float field_578; // +0x578
    float field_57c; // +0x57c
    char pad_580[0x4]; // +0x580
    float field_584; // +0x584
    float field_588; // +0x588
    float field_58c; // +0x58c
    InteriorInfo_t m_aInteriorInfos[16]; // +0x590 the 16 x 0x20-byte infos (AddInteriorInfo)
    char m_furnitureGroupId; // +0x790 (gta-reversed name; by use: the group passed to GetFurniture in FurnishShop)
    char m_furnitureId; // +0x791 (gta-reversed name; by use: the id from GetRandomId(1, 0) in FurnishOffice)
    unsigned char field_792; // +0x792 (GetRandomId(1, 1) in FurnishOffice)
    char pad_793[0x1]; // +0x793
};
typedef char Interior_c_size_check[sizeof(Interior_c) == 0x794 || sizeof(void*) != 4 ? 1 : -1];

// Builds the interior path nodes (SetupPaths, 0x5ab1a0) (gta-reversed InteriorGroup_c::SetupPaths, layout from the asm). Pass 1: one chain of
// nodes per goto point of every interior. Pass 2: per interior up to four door records (+0x512, +0x532, +0x552,
// +0x572, 0x20 apart; used when the interior effect's byte +5, +6, +0xa, +8 is not -1): two nodes each, linked to
// the goto-point nodes; the second node is tied to the closest outside node (0x454b10). Pass 3: the second nodes
// that found no outside node are paired by distance (0x451980) or unlinked (0x451a10). Then 0x455ff0.
// One door record of an Interior_c: two ends (the goto-point index each links to) and two positions.
#pragma pack(push, 2)
struct InteriorDoorRec {
    signed char m_a;    // +0x0 goto-point index to link the first node to (-1 = none)
    signed char m_b;    // +0x1 the same, second link
    float m_pos1[3];    // +0x2 first node position
    float pad_e;        // +0xe
    float m_pos2[3];    // +0x12 second node position
};
#pragma pack(pop)

// state of pass 2 of SetupPaths (ebx / edi and the stack arrays of the original)
struct SetupPathsPass2State {
    int m_nodeId;       // edi: id of the next interior node
    int m_prevId;       // ebx: m_nodeId - 1
    int m_numPts;       // [ebp-0x18] second nodes without an outside node
    CVector m_pts[16];  // their positions
    int m_ids[16];      // their node ids
    char m_used[16];    // paired / handled in pass 3
};
