#pragma once

// declared for the units that call them (tools/declhome.py --move)
extern float gEvictBigScale; // 0x940134
extern char gRenderTunnels; // 0xc07780
extern char gRenderOutsideTunnels; // 0xc07781
extern int gNumLodList;                      // 0xc07798
extern float gStreamRange;                          // 0xc077a4
extern float gCamHeading;                                           // 0xc077a8 (the camera heading)
extern char gInTheSky; // 0xc09aa0
extern CVector gStreamPos;                   // 0xc09aac
int GetObjectsInFrustum(CEntity** outEntities, float dist, RwMatrix* matrix); // 0x56ae40
void InitRopes();                        // 0x56bed0
bool IsEntityInRange(CEntity* e, float* pos, float range); // 0x56b070
void Renderer_RequestObjectsInFrustum(RwMatrix* m, int flags); // 0x56bb20
void RequestObjectsInDirection(CVector* pos, float heading, int a2); // 0x56be00 (every caller pushes a third int, 0x20)
void ScanBigBuildingList(int x, int y);                                               // 0x56acc0
void ScanSectorList(int x, int y);                                               // 0x56a9b0
void ScanWorld();                                                 // 0x56b1d0
extern char gCameraBarelyMoved;
extern float gLowLodDistScaleMax;
extern float gLowLodDistScaleMaxHeight;
extern float gLowLodDistScaleMinHeight;
extern CVector gPrevCameraFwd;
extern CVector gPrevCameraPos;
extern int gStreamingFlags;

// declared for the units that call them (tools/declhome.py --move)
void ConstructRenderList();                      // 0x56b890 (the game-world update)
