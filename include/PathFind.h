#pragma once
#include <stdint.h>
#include "NodeAddress.h"
struct CVector;
struct CNodeRoute;
struct CAutoPilotNodeAddress;
class CMatrix;
struct CPathNode;
// CPathFind: shared class of the units' copies CPathFind_408, CPathFind_40d, CPathFind_40f, CPathFind_40f8, CPathFind_431d, CPathFind_451, CPathFind_456, CPathFind_46a7, CPathFind_562, CPathFind_57f, CPathFind_5d7, CPathFind_693, CPathFind_699, CPathFind_b3 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
// the 0x1c-byte switch records at +0x356c (CNodesSwitchedOnOrOff: box, then on/off, cars/peds)
struct CNodesSwitchedOnOrOff {
    float xMin, xMax, yMin, yMax, zMin, zMax; // +0x0..+0x14 (0x456a60 writes x0,x1,y0,y1,z0,z1)
    char isOff;                               // +0x18 (0x456a60: the 'off' argument)
    char isCars;                              // +0x19 (the 'vehicleNodes' argument)
    char pad_1a[2];
};
class CPathFind;
class CPathFind {
public:
    bool ArePathsLoaded(float minX, float maxX, float minY, float maxY); // 0x451690 (from Cheats.cpp)
    bool Func_450bf0(CPathNode* node, CPathNode* other);                        // 0x450bf0 (from CarCtrl.cpp)
    void AddDynamicLinkBetween2Nodes_For1Node(unsigned int node, unsigned int other);                                                                              // 0x451aa0 adds a link from node to other (address: area | index << 16)
    void ReturnInteriorNodeIndex(short* out, int interior, short node);                                                                               // 0x454f70 (area + 0x40, node) of an interior id, else (-1)
    void AddDynamicLinkBetween2Nodes(CAutoPilotNodeAddress a, CAutoPilotNodeAddress b);                                                                                     // 0x454f40 AddDynamicLinkBetween2Nodes_For1Node both ways
    void Func_4512c0(float x0, float x1, float y0, float y1, int a4);                                                                    // 0x4512c0 (from Object.cpp)
    void Func_456ce0(float a0, float a1, float a2, float a3, float a4, float a5, int a6, int a7);                                         // 0x456ce0  (from TheScripts.cpp)
    void UnLoadNodes(int area);                                                                                                           // 0x4509e0  (from Streaming.cpp)
    void LoadNodes(void* stream, int area);                                                                                               // 0x456780  (from Streaming.cpp)
    void LoadSceneForPathNodes(float x, float y, float z);                                                                                // 0x451780  (from Streaming.cpp)
    int ColumnFromCoordinate(float x);                                                                                                    // 0x4511f0  (from PathFind.cpp)
    int RowFromCoordinate(float y);                                                                                                       // 0x451220  (from PathFind.cpp)
    void Init();                                                                                                                          // 0x4509d0  (from GameStartup.cpp)
    static bool __stdcall These2NodesAreAdjacent(unsigned nodeA, CNodeAddress nodeB);                                                                           // 0x450b10 (stdcall, never reads ecx)  (from unit_6939c0.cpp)
    // (ComputeRoute 0x4564e0: declared below)                                                    // 0x4564e0 a node route  (from unit_6939c0.cpp)
    bool IsWaterNodeNearby(CVector pos, float radius);                                                                                          // 0x4549a0  (from Streaming.cpp; the definition returns bool)
    float ColumnMin(int column);                                                                                                          // 0x451250  (from Entity/Vehicle/CarRoadLinks.cpp)
    float RowMin(int row);                                                                                                                // 0x451270  (from Entity/Vehicle/CarRoadLinks.cpp)
    // By-value view of NodeCoors_454110 with the same hidden return slot on x86.
    CVector FindNodeCoorsForScript(int node, bool* ok); // 0x454110
    CVector* NodeCoors_454110(CVector* out, int node, bool* ok);                                                                          // 0x454110
    bool Func_5ef120();                                                                                                                   // 0x5ef120 save the +0x3568 records
    bool Load();                                                                                                                   // 0x5ef160 load them
    // from PathFind.cpp (the former CPathFind_456, CObj_9e6a90, CMoreBulkView_44a000, CGlobalBulkView_44a000 and a placeholder of PathFind.cpp)
    void Func_450940();                                                           // 0x450940 clear
    void AllocatePathFindInfoMem(); // 0x450b90 Both 0x5d14bd and CGame::Init1 pass gPaths.
    void AddNodeToList(CPathNode* record, unsigned short key);                   // 0x450ad0 insert into the hash table at +4
    void StartNewInterior(unsigned int param_2);                                       // 0x451930
    void MakeRequestForNodesToBeLoaded(float param_2, float param_3, float param_4, float param_5); // 0x454930
    void UnloadAll();
    void SwitchNodesInBox(float x0, float x1, float y0, float y1, float z0, float z1, int off, int vehicleNodes, int area, int c);                                           // 0x4565b0
    void Func_450ba0(int a0, int a1, int a2, int a3, int a4, int a5, int a6, float a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15, int a16);       // 0x450ba0 empty (ret 0x44): the original's debug node storers
    void Func_450bb0(int a0, int a1, int a2, int a3, int a4, int a5, int a6, float a7, int a8, int a9, int a10, int a11);                                                    // 0x450bb0 empty (ret 0x30)
    void Func_450bc0(int a0, int a1, int a2, float a3, float a4, float a5, float a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13);                            // 0x450bc0 empty (ret 0x38)
    void Func_450bd0(int a0, int a1, int a2, float a3, float a4, float a5, float a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15, int a16); // 0x450bd0 empty
    void AddInteriorLinkToExternalNode(int a0, int a1);                                                                                                                                        // 0x4519e0 appends (a0, a1) to two parallel lists (0x9e64f8 / 0x9ef5bc, count 0x9e6518)
    void TidyUpNodeSwitchesAfterMission();                                                                                                                                                      // 0x450cb0 clamp the switch count to 54
    void UnMarkAllRoadNodesAsDontWander();                                                                                                                                                      // 0x450d00 clear flag bit 2 of every loaded vehicle node
    void FindStartPointOfRegion(int xi, int yi, float* x, float* y);                                                                                                                    // 0x451290 tile corner
    void SetPathsNeededAtPosition(float* pos);                                                                                                                                            // 0x451650 (thiscall on gPaths, ecx unused)
    CVector* Func_455060(CVector* out, float x0, float x1, float y0, float y1, float z0, float z1); // 0x455060 (sorted box) (from Scripts/StreamedScripts.cpp)
    void ReleaseRequestedNodes();                                                                                                                                                    // 0x451680
    void ReInit();                                                                                                                                                      // 0x451fa0
    uintptr_t MarkRoadNodeAsDontWander(unsigned int x, unsigned int y, unsigned int z);                                                                                                // 0x454080 set flag bit 2 on the node closest to the point (x, y, z as float bits)
    void LoadPathFindData(int area);                                                                                                                                              // 0x456d30
    void UpdateStreaming(char force);                                                                                                                                                                                                                   // 0x454630
    void AddLaneOffset(unsigned a, unsigned b, short lanes, float* x, float* y);                                                                                                                                                                        // 0x451390
    CVector* TakeWidthIntoAccountForWandering(CVector* out, unsigned addr, short lanes);                                                                                                                                                                         // 0x454540
    float DistToNodeLinks(const CPathNode* node, CVector pos);                                                                                                                                                                                               // 0x452d50
    void FindNodeClosestInArea(unsigned short* out, unsigned short area, CVector pos, unsigned char type, float* best, char a, char b, unsigned char c, int unused);                                                                                    // 0x452e80
    CNodeAddress FindNodeClosestToCoors(CVector pos, unsigned char type, float maxDist, bool a, bool unused, bool b, bool c, bool noInteriors);                                                                                                     // 0x453020
    void FindNthNodesClosestToCoors(CVector pos, unsigned char type, int n, unsigned* out, float maxDist, char a, int unused, unsigned char c, char noInteriors);                                                                                       // 0x453540
    void SwitchRoadsInArea(float x0, float x1, float y0, float y1, float z0, float z1, int off, int vehicleNodes, int c);                                                                                                                               // 0x456a60
    bool ThisNodeHasToBeSwitchedOff(CPathNode* node);                                                                                                                                                                                                                  // 0x450ce0
    void FindNodePairClosestToCoors(CVector pos, CNodeAddress* first, CNodeAddress* second, char a);                                                                                                                                            // 0x455dc0
    float CalcRoadDensity(float x, float y);                                                                                                                                                                                                            // 0x452b10
    void DoPathSearch(int type, CVector a, unsigned aNode, CVector b, CAutoPilotNodeAddress* outNodes, short* outCount, int maxNodes, float* outDist, float maxDist, unsigned* bNode, float maxSteps, char checkLanes, unsigned forbidden, char anyDir, char water); // 0x455230
    void ComputeRoute(int type, CVector* a, CVector* b, CNodeAddress* aNode, CNodeRoute* route);                                                                                                                                                                // 0x4564e0
    void TrimRouteStart(CVector position, CAutoPilotNodeAddress* route, short* count); // 0x451fb0
    void RemoveNodeFromList(CPathNode* node);                                                                                                                                                                                                                                       // 0x450aa0
    bool LinkFlag2_450d70(unsigned a, unsigned b);                                                                                                                                                                                                                      // 0x450d70
    bool LinkFlag1_4510d0(unsigned a, unsigned b);                                                                                                                                                                                                                      // 0x4510d0
    void FindNextNodeWandering(unsigned type, CVector pos, unsigned* cur, unsigned* next, unsigned char heading, char* dir); // 0x4557c0 (the position by value: the caller copies it as three dwords)
    bool GeneratePedCreationCoors(float px, float py, float minR, float maxR, float minOff, float maxOff, CVector* out, int* nodeA, int* nodeB, float* t, bool anyNodes, CMatrix* cam);                                                                                      // 0x452280
    void SwitchOffNodeAndNeighbours(CPathNode* node, CPathNode** next1, CPathNode** next2, int off, int restore);                                                                                                                                                                                     // 0x455ef0
    int CountNeighboursToBeSwitchedOff(CPathNode* node);                                                                                                                                                                                                                                        // 0x454000
    float NodeHeading(int node); // 0x453e30
    CNodeAddress FindNodeClosestToCoorsFavourDirection(CVector pos, int type, float dirX, float dirY);                                                                                                                                                              // 0x4537e0
    void RemoveInterior(int param_2);                                                                                                                                                                                                                                      // 0x451c30
    void Func_4520f0(char param_2);                                                                                                                                                                                                                                     // 0x4520f0
    char Func_4527c0(float param_2, float param_3, CVector* param_4, short* param_5, short* param_6, float* param_7);                                                                                                                                 // 0x4527c0
    unsigned int* Func_4533f0(unsigned int* param_2, CVector pos, unsigned int param_6, float param_7, unsigned int param_8, unsigned int param_9, int param_10, unsigned int param_11, unsigned int param_12, unsigned int* param_13); // 0x4533f0
    int Func_453650(float* param_2, float param_3, char param_4, int param_5, CNodeAddress* param_6, char param_7, unsigned int param_8, char param_9, unsigned int param_10, int);                                                                                               // 0x453650 ret 0x28: last arg never read
    void Func_453a60(CVector pos, char param_5, CNodeAddress* first, CNodeAddress* second, float* param_8, float param_9, float param_10, char param_11, unsigned int param_12, unsigned char param_13);                             // 0x453a60
    CVector* Func_4542d0(CVector* param_2, unsigned int param_3, unsigned int param_4, float* param_5, unsigned char* param_6);                                                                                                                                             // 0x4542d0 param_4: a node address (area | index << 16)
    void FindLinkBetweenNodes(unsigned short* param_2, unsigned int param_3, unsigned int param_4);                                                                                                                                                                              // 0x454fc0
    void Func_451980(int a, int b);                                                                                                       // 0x451980 links two interior nodes (each takes the other into its first free slot of 6)
    void Func_451a10(int node);                                                                                                           // 0x451a10 clears every link to the interior node
    short* Func_454a80(short* out, float x, float y, float z, unsigned char p5, unsigned char p6, unsigned char p7, unsigned char p8, unsigned char p9, unsigned char p10, unsigned char p11); // 0x454a80 adds an interior node, returns out (ret 0x2c)
    CNodeAddress Func_454b10(int node);                                                                                                   // 0x454b10 the outside node closest to the interior node
    void Func_455ff0(unsigned short* param_2);                                                                                                                                                                                                                          // 0x455ff0 (pedestrian node loader)
    bool IsAreaNodesAvailable(CNodeAddress node);          // 0x421c10 the area's node table is loaded (same behaviour)
    CPathNode* GetPathNode(CNodeAddress address);          // 0x421c30 m_pPathNodes[area] + nodeId * 0x1c (same behaviour)
    bool Func_41c750(unsigned short link);                 // 0x41c750 the node table of a car path link address's area (bits 10..15) is loaded
    class CCarPathLink* Func_41c770(unsigned short link);  // 0x41c770 m_pNaviNodes[link >> 10] + (link & 0x3ff) * 0xe (a car path link address: 6 bit area, 10 bit index)
    CPathNode* NodesOf(int area) { return m_pPathNodes[area]; }

    // Layout of the object at 0x9e6a90, size 0x3c80 (the next global, 0x9ea710, starts there). Names paired by
    // offset with CPathFind; the ranges nothing in our code reads are placeholders.
    char field_0[4];                           // +0x0
    CPathNode* m_pathFindHashTable[512];    // +0x4 buckets by key & 0x1ff, doubly linked (0x450ad0)
    CPathNode* m_pPathNodes[72];               // +0x804 per area (64 map + 8 interior), 0x1c-byte nodes (PathNode.h)
    CCarPathLink* m_pNaviNodes[72];            // +0x924 (the car path links of each area, 0xe bytes each)
    CAutoPilotNodeAddress* m_pNodeLinks[72];   // +0xa44 (the link records of each area: (area, node) pairs, 4 bytes each)
    char* m_pLinkLengths[72];                  // +0xb64
    char* m_pPathIntersections[72];            // +0xc84
    unsigned short* m_pNaviLinks[64];          // +0xda4 (one table of unsigned short link words per area)
    char* m_aTempNodes[64];                    // +0xea4
    int m_anNumNodes[72];                      // +0xfa4
    int m_anNumVehicleNodes[72];               // +0x10c4
    int m_anNumPedNodes[72];                   // +0x11e4
    int m_anNumCarPathLinks[72];               // +0x1304
    int m_anNumAddresses[72];                  // +0x1424
    int field_1544[0x400];                     // +0x1544 
    int field_2544[0x400];                     // +0x2544 (m_aDynamicLinksIds[64][16])
    int m_totalNumNodesInPathFindHashTable;    // +0x3544
    int m_interiorIDs[8];                      // +0x3548 reset to -1
    int m_nNumNodeSwitches;                    // +0x3568 count of the 0x1c-byte records at +0x356c
    CNodesSwitchedOnOrOff m_aNodeSwitches[64]; // +0x356c
    bool m_loadAreaRequestPending;             // +0x3c6c
    char pad_3c6d[3];
    float m_loadAreaRequestMinX; // +0x3c70
    float m_loadAreaRequestMaxX; // +0x3c74
    float m_loadAreaRequestMinY; // +0x3c78
    float m_loadAreaRequestMaxY; // +0x3c7c
};
typedef char CPathFind_size_check[sizeof(CPathFind) == 0x3c80 || sizeof(void*) != 4 ? 1 : -1];
extern CPathFind gPaths; // 0x9e6a90

// declared for the units that call them (tools/declhome.py --move)
struct SearchGridCell;
extern unsigned int g_9e69e4;                // 0x9e69e4
extern char gPathAreaRequested_9e6a28[8][8]; // 0x9e6a28
extern CNodeAddress g_9ea710[5000];                                        // 0x9ea710 (defined below) nodes whose distance (+0xe) to reset to 0x7ffe
extern CNodeAddress gS_9ef5bc[8];                                                       // 0x9ef5bc (defined below); also read as dwords
extern char gDontBuildPaths; // 0x9e6a6e don't build paths
extern char g_9e6a6f;                                                           // 0x9e6a6f: extra position pending

// declared for the units that call them (tools/declhome.py --move)
struct SearchGridCell;
void LowerSearchGridIndex(SearchGridCell* n, short idx, SearchGridCell* table); // 0x456e00
