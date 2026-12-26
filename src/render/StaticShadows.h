#pragma once

// declared for the units that call them (tools/declhome.py --move)
class CIm3DVertex;
class CPtrList;
extern short ShadowIndexList[24];    // 0xcdb2b8
extern CPolyBunch* gShadowPolyFree;        // 0xcdb2e8
void AffectColourWithLighting(char type, unsigned char light, unsigned char r, unsigned char g, unsigned char b, unsigned char* ro, unsigned char* go, unsigned char* bo);
void CalcPedShadowValues(float x, float y, float a, float* o0, float* o1, float* o2, float* o3, float* o4, float* o5); // 0x746e20
void CastPlayerShadowSectorList(CPtrList* list, float minX, float minY, float maxX, float maxY, CVector* pos,
                                            float fx, float fy, float sx, float sy, int intensity, int r, int g, int b,
                                            float zDist, float scale, CPolyBunch** polys, char* flag, int type);
void CastShadowEntityXY(CEntity* e, float minX, float minY, float maxX, float maxY, CVector* pos, float fx, float fy,
                               float sx, float sy, int intensity, int r, int g, int b, float zDist, float scale,
                               CPolyBunch** polys, char* light, int type);
void CommitShadowBatch();
void GeneratePolysForStaticShadow(short i);
extern int IndicesToBeStored;
void InitShadows();                             // 0x746420
extern float MAX_DISTANCE_PED_SHADOWS;
void RemoveOilInArea(float x0, float x1, float y0, float y1);
void RenderIndicatorShadow(intptr_t id, int type, int a, CVector* pos, float f0, float f1, float f2, float f3, int b); // 0x74c740
void RenderStaticShadows();                         // 0x747b60
void RenderStoredShadows();                         // 0x74a120
void SetRenderModeForShadowType(unsigned char type);
extern unsigned short ShadowsStoredToBeRendered;
void ShutdownShadows();                        // 0x7465f0
void StoreCarLightShadows();                   // 0x747730
void StoreRealTimeShadow(CPhysical* e, float a2, float a3, float a4, float a5, float a6, float a7); // 0x747400
void StoreShadowForPole(CEntity* e, float x, float y, float z, float height, float width, int id); // 0x74c090
void StoreShadowToBeRenderedKind(unsigned char kind, CVector* pos, float fx, float fy, float sx, float sy, short intensity,
                 unsigned char r, unsigned char g, unsigned char b); // 0x7470c0 shadow
void TidyUpShadows();                                        // 0x746ee0
void UpdatePermanentShadows();                          // 0x74c2a0
void UpdateStaticShadows();                         // 0x7476d0
extern int VerticesToBeStored;
extern CPermanentShadow aPermanentShadows[48];
extern CPolyBunch aPolyBunches[360];
extern CRegisteredShadow asShadowsStored[48];
extern CVector gClipPtsA[10];
extern CVector gClipPtsB[10];
extern CVector gClipTexA[10];
extern CVector gClipTexB[10];
extern float gFogSizes[8];
extern float gGameAccelerationConst_RealTimeShadow;
extern CVector gShadowQuad[4];

// declared for the units that call them (tools/declhome.py --move)
class CIm3DVertex;
class CPtrList;
void ReserveShadowBatch(int nIdx, int nVerts, unsigned short** idx, CIm3DVertex** verts);
