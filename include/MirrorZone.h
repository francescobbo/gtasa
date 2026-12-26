#pragma once
// CMirrorZone: shared class of the units' copies CMirrorZone_753, CMirrorZone_760 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CMirrorZone {
public:
    short x, y, ax, ay, bx, by, zBottom, zTop; // +0x0 (from Weather.cpp's copy)
    float dist;                                // +0x10 plane distance (the mirror plane's constant)
    signed char nx, ny, nz;                    // +0x14 normal * 100
    signed char flags;                         // +0x17 (bit 1: only when a mirror quad is in view)
};
typedef char CMirrorZone_size_check[sizeof(CMirrorZone) == 0x18 || sizeof(void*) != 4 ? 1 : -1];

// Defined in MirrorZone.cpp
extern int gMirrorsOn; // 0xce9500

// declared for the units that call them (tools/declhome.py --move)
struct CIm2DVertex;
extern int gMirrorFlags;                                                                  // 0xce9400
extern RwRaster* gMirrorRaster;                                                               // 0xce94f8
extern RwRaster* gMirrorZRaster;                                                              // 0xce94fc
void DrawQuad_752(const CVector* q);
void PlaceMarkerCone(intptr_t id, CVector* pos, float size, unsigned char r, unsigned char g, unsigned char b,
                     unsigned char a, unsigned short pulse, float pulseFrac, short rot, char e); // 0x753480
void RenderMirror();
void SetQuadIndices(short* idx, short base);
void SetupMirrors();                                                // 0x753560
extern float gGameAccelerationConst_C3dMarker;
extern float gGameAccelerationConst_C3dMarkerB;
extern float gMirrorDist_ce9404;
extern char gMirrorMatrix_ce9506;
extern CVector gMirrorNormal_ced1a0;
extern CVector gMirrorQuads_94d430[2][4];
extern short gQuadIndices_94d424[6];

// declared for the units that call them (tools/declhome.py --move)
struct CIm2DVertex;
extern CIm2DVertex gMirrorScreenQuad_ce9390[4];
