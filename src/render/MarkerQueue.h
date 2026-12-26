#pragma once
// Declarations of MarkerQueue.cpp's functions that other units call.
struct CVector;

// a marker of type at pos with a third of the alpha (rotateRate is not read: every caller passes it, ret leaves 11 args)
void PlaceMarkerSet(intptr_t id, unsigned short type, CVector* pos, float size, unsigned char r, unsigned char g,
                    unsigned char b, unsigned char a, unsigned short pulse, float pulseFrac, short rotateRate); // 0x752240

// declared for the units that call them (tools/declhome.py --move)
class CIm3DVertex;
struct C3dMarker;
void AddBulletLine(CVector* start, CVector* end, float width, unsigned duration, unsigned char alpha);                 // 0x74fb10
void DrawMirror();                                                                                                                        // 0x7527d0
void Func_750390();
void Func_750400();
void Func_752dd0(CMatrix* m);                            // 0x752dd0 the mirror matrix
void Func_753180();                             // 0x753180
void Func_7531a0();            // 0x7531a0
void Func_7531f0(CVector* from, CVector* to, int unused, CEntity* shooter); // 0x7531f0
void InitCheckpoints();                    // 0x752ff0
void InitMarkers3d_751540();
void Render3dMarkers();
void RenderFrameRecs();
void RenderQueuedMarkers();
void RenderQueuedQuads();
void RenderTimedLines();
extern short gArrowIdx_94d40c[12];
extern float gArrowU_94d3f4[6];
extern float gArrowV_94d3dc[6];
extern float gDiscRadius_94d4a8;
extern unsigned char gLastMarkerAlpha_94d4a4;
extern unsigned char gMarkerConeAlpha;
extern short gStreakIndexList[12];
extern CIm3DVertex gStreakVertices[4];

// declared for the units that call them (tools/declhome.py --move)
C3dMarker* PlaceMarker(intptr_t id, unsigned short type, CVector* pos, float size, unsigned char r, unsigned char g, unsigned char b, unsigned char a, unsigned short pulse, float pulseFrac, short rotRate, float nx, float ny, float nz, bool zCheck);
