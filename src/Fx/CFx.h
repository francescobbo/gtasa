#pragma once

// declared for the units that call them (tools/declhome.py --move)
class CBox;
class CPlaceable;
struct RpAtomic;
void AddTag(CEntity* e);       // 0x4a30d0
void FxRenderAddTri(float x0, float y0, float z0, float x1, float y1, float z1, float x2, float y2, float z2,
                    float u0, float v0, float u1, float v1, float u2, float v2,
                    int r0, int g0, int b0, int a0, int r1, int g1, int b1, int a1,
                    int r2, int g2, int b2, int a2); // 0x4a7d10 (colours read as dwords)
void FxRenderBegin(void* tex, int a1, int a2);                                 // 0x4a7cb0
void FxRenderEnd();                                                            // 0x4a7ec0
class CEntity* GetNearestTag(float* pos);                  // 0x4a35e0
int GetPercentageTagged();                            // 0x4a3220
int GetPercentageTaggedInArea(float* rect);                                     // 0x4a3530
unsigned char GetTagAlpha(CEntity* e);                     // 0x4a3410 the glass's alpha
void InitSetPieces();                        // 0x49f480
void InitStuntJumps(); // 0x4a2d80
void InitTags(); // 0x4a3090
bool IsMITrafficLight(int model);                // 0x4a3ae0
bool IsTag(CEntity* e);                                                   // 0x4a3130
char LightForPeds();    // 0x4a38c0
void RenderTagForPC(RwObject* atomic); // 0x4a32c0
void ResetTagAlpha(CEntity* e);                                                    // 0x4a31c0
void RotateIntoFrame(CVector* out, CVector* in, CVector* dir);                          // 0x4a7f20 in into the frame around dir
void SetTagAlpha(CEntity* e, unsigned char a);                                                                                                      // 0x4a3340 sets it
void SetTagAlphaInArea(float* rect, unsigned char flag);                // 0x4a3460
void SetupTagAtomic(RpAtomic* atomic); // 0x4a3290
void ShutdownStuntJumps();                        // 0x4a3000
void ShutdownStuntJumpsForRestart();                        // 0x4a2f00
void ShutdownTagsForRestart();                        // 0x4a30a0
void UpdateNumTagged();                             // 0x4a3260
void UpdateSetPieces();                             // 0x4a0890
void UpdateStuntJumps();                             // 0x4a2820

// declared for the units that call them (tools/declhome.py --move)
class CBox;
class CPlaceable;
struct RpAtomic;
int AddStuntJump(CBox* a, CBox* b, CVector* c, int d); // 0x4a2f50
