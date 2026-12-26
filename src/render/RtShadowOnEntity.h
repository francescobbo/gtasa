#pragma once

// declared for the units that call them (tools/declhome.py --move)
void CastRtShadowOnEntity(CEntity* e, CVector* pos, float fx, float fy, float sx, float sy, int alpha, int g, int b,
                                 int a, float zDist, float scale, CPolyBunch** polys, CRealTimeShadow* shadow, char* unk); // 0x749840
