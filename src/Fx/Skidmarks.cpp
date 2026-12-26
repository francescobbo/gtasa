#include "Common.h"
#include "ColourSet_577.h"
#include "ColPoint.h"
#include "Maths.h"
#include "Entity.h"
#include "Sprite2d.h"
#include "Camera.h"
#include "RGBA.h"
#include "Matrix.h"
#include "Vector.h"
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include "Pool.h"
#include "FxQuality.h"
#include "AudioEngine.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "RwGlobals.h"
#include "RwCamera.h"
#include "RwRaster.h"
#include "BaseModelInfo.h"
#include "StaticObjects.h"
#include "Timer.h"
#include "FxManager.h"
#include "Im3DVertex.h"
#include "HudColours.h"
#include "AEAudioGameState.h"
#include "DataGlobalsC.h"
#include "List.h"
#include "RGBA.h"
#include "MirrorZone.h"
#include "ModelInfoClasses.h"
#include "Font.h"
#include "MarkerQueue.h"
#include "C3dMarker.h"
#include "Skidmark.h"
#include "RpAtomic.h"
#include "PlayerPed.h"
#include "Vehicle.h"
#include <stdint.h>
#include "Im2DVertex.h"
#include "Checkpoint.h"
#include "BulletTrace.h"
#include "MotionBlurStreak.h"
#include "QueuedMarker.h"
#include "C3dMarker.h"
#include "rw_api.h"
#include "World.h"
#include "SpriteDraw.h"
#include "RwTexture.h"
#include "ColStore.h"
#include "CustomPipelines.h"
#include "FileIO.h"
#include "FindPlayer.h"
#include "LoadingScreen.h"
#include "RwHelpers.h"
#include "ShadowLights.h"
#include "Stats.h"
#include "Streaming.h"
#include "TxdStore.h"
#include "VisibilityPlugins.h"
#include "WaterLevel.h"
#include "app_light.h"
#include "MarkerRecords.h"
#include "Skidmarks.h"
// Boundary: unproven: objmap low confidence (run 0x74c880-0x753ae0: skidmarks, 3d markers, checkpoints, mirrors).
// Split by address run. The data and prototypes of the other files are declared here.
__declspec(noinline) bool CalcScreenCoors(CVector* in, CVector* out, float* w, float* h, bool checkFar, bool checkNear);
struct CCullZoneReflection* FindMirrorAttributesForCoors(CVector p);
void ScanLines_74d(unsigned char c, unsigned char g, unsigned char lineA, unsigned char barA);


CSkidmark gSkidmarks[32]; // 0xce6890
void* gSkidTexture; // 0xce6888
short gSkidIndices_ce67c8[96]; // 0xce67c8 (to 0xce6888): 16 quads of 6 indices (loop at line 81); gap to 0xce6888 = 0xc0 bytes = 96 shorts
float gTimeScale; // 0xc0fd58
unsigned gSkidColours_94d3b4[4] = {0xff000000, 0xff3d4545, 0xff041f2d, 0xff000020}; // 0x94d3b4 types 0, 2, 1, 3 at +0, +4, +8, +0xc


// skidmark texture, no skids, the strip index list
// 0x74c880
void InitSkidmarks() {
    PushCurrentTxd();
    SetCurrentTxd(FindTxdSlot("particle"));
    gSkidTexture = RwTextureRead("particleskid", 0);
    PopCurrentTxd();
    for (int i = 0; i < 32; i++) { // 32 skidmarks (gSkidmarks, Skidmark.h)
        gSkidmarks[i].state = 0;
        gSkidmarks[i].updated = false;
    }
    for (short k = 0; k < 16; k++) { // 16 quads of 6 indices in gSkidIndices_ce67c8 (0xc0 bytes / 0xc per quad)
        short* p = gSkidIndices_ce67c8 + k * 6;
        short b = k * 2;
        p[0] = b;
        p[1] = b + 2;
        p[2] = b + 1;
        p[3] = b + 1;
        p[4] = b + 2;
        p[5] = b + 3;
    }
}

// 0x74c920
void ShutdownSkidmarks() {
    RwTextureDestroy((RwTexture *)gSkidTexture);
    gSkidTexture = 0;
}

// every skidmark free
// 0x74c940
void ClearSkidmarks() {
    for (int i = 0; i < 32; i++) { // 32 skidmarks (gSkidmarks, Skidmark.h)
        gSkidmarks[i].state = 0;
        gSkidmarks[i].updated = false;
    }
}

// marks not continued this frame start fading (longer ones fade later); faded ones are freed
// 0x74c970
void UpdateSkidmarks() {
    unsigned t = gTimeMs;
    for (int i = 0; i < 32; i++) {
        CSkidmark* m = &gSkidmarks[i];
        switch (m->state) {
            case 1:
                if (!m->updated) {
                    m->state = 2;
                    if (m->count < 4) {
                        m->fadeStart = t + 2500;
                        m->fadeEnd = t + 5000;
                    } else if (m->count < 9) {
                        m->fadeStart = t + 5000;
                        m->fadeEnd = t + 10000;
                    } else {
                        m->fadeStart = t + 10000;
                        m->fadeEnd = t + 20000;
                    }
                }
                break;
            case 2:
                if (t > m->fadeEnd)
                    m->state = 0;
                break;
        }
        m->updated = false;
    }
}
// each skidmark as a strip 0.1 above its points, darker by 0x943ff0, alpha 128 inside (0 at the ends
// of a fading one), the whole fading out between fadeStart and fadeEnd
// 0x74c9f0
void RenderSkidmarks() {
        RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 1);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, ((RwTexture*)gSkidTexture)->raster);
    for (int m = 0; m < 32; m++) {
        CSkidmark* k = &gSkidmarks[m];
        unsigned char st = k->state;
        if (!st || k->count < 1)
            continue;
        unsigned c = 0;
        switch (k->type) {
            case 0: c = gSkidColours_94d3b4[0]; break;
            case 1: c = gSkidColours_94d3b4[2]; break;
            case 2: c = gSkidColours_94d3b4[1]; break;
            case 3: c = gSkidColours_94d3b4[3]; break;
        }
        float f = (float)((1.0f - gfLaRiotsLightMult) * 0.6f + 0.4f);
        unsigned char r = (unsigned char)(int)((c & 0xff) * f);
        unsigned char g = (unsigned char)(int)((c >> 8 & 0xff) * f);
        unsigned char b = (unsigned char)(int)((c >> 16 & 0xff) * f);
        short alpha;
        if (st == 1 || gTimeMs < k->fadeStart)
            alpha = 0xff;
        else
            alpha = (short)((k->fadeEnd - gTimeMs) * 0xff / (k->fadeEnd - k->fadeStart));
        CIm3DVertex* v = gTempVerts;
        for (int i = 0; i <= k->count; i++, v += 2) {
            short a = 0x80;
            if (i == 0 || (i == k->count && st == 2))
                a = 0;
            unsigned col = (((unsigned)(short)((a * alpha) >> 8) << 8 | r) << 8 | g) << 8 | b;
            float z = (float)(k->pos[i].z + 0.1f);
            float t = (float)(i * 5.01f);
            v[0].pos.x = k->sideX[i] + k->pos[i].x;
            v[0].pos.y = k->pos[i].y + k->sideY[i];
            v[0].pos.z = z;
            v[0].u = 0.0f;
            v[0].color = col;
            v[0].v = t;
            v[1].color = col;
            v[1].pos.x = k->pos[i].x - k->sideX[i];
            v[1].pos.y = k->pos[i].y - k->sideY[i];
            v[1].pos.z = z;
            v[1].u = 1.0f;
            v[1].v = t;
        }
        LittleTest();
        if (RwIm3DTransform(gTempVerts, k->count * 2 + 2, 0, 1)) {
            RwIm3DRenderIndexedPrimitive(3, gSkidIndices_ce67c8, k->count * 6);
            RwIm3DEnd();
        }
    }
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
}


// 0x74cd20
void RegisterWheelSkidmark(uintptr_t key, CVector* point, float dirX, float dirY, int type, char* flags,
                               float size) {
    if (gReplayMode == 1)
        return;
    for (int i = 0; i < 32; ++i) {
        CSkidmark& mark = gSkidmarks[i];
        if (mark.state != 1 || mark.key != key)
            continue;
        unsigned now = gTimeMs;
        if ((mark.type == 3) != (unsigned char)*flags) {
            mark.state = 2;
            mark.fadeStart = now + 10000;
            mark.fadeEnd = now + 20000;
            return;
        }
        mark.updated = true;
        if (now - mark.lastSample <= 100) {
            mark.pos[mark.count] = *point;
            return;
        }
        mark.lastSample = now;
        if (mark.count >= 15) {
            mark.state = 2;
            mark.fadeStart = now + 10000;
            mark.fadeEnd = now + 20000;
            *flags = 0;
            return;
        }
        int index = ++mark.count;
        mark.pos[index] = *point;
        float sideX = mark.pos[index].y - mark.pos[index - 1].y;
        float sideY = mark.pos[index - 1].x - mark.pos[index].x;
        float sideLength = sqrtf(sideX * sideX + sideY * sideY);
        if (sideLength > 0.0f) {
            sideX /= sideLength;
            sideY /= sideLength;
        } else {
            sideX = 1.0f;
        }
        float directionLength = sqrtf(dirX * dirX + dirY * dirY);
        if (directionLength > 0.0f) {
            dirX /= directionLength;
            dirY /= directionLength;
        } else {
            dirX = 1.0f;
        }
        float width = (float)(fabsf(sideY * dirY + sideX * dirX) + 1.0);
        mark.sideX[index] = (float)(size * sideX * width * 0.5);
        mark.sideY[index] = (float)(0.5 * sideY * width * size);
        if (index == 1) {
            mark.sideX[0] = mark.sideX[1];
            mark.sideY[0] = mark.sideY[1];
        }
        if (index >= 9)
            *flags = 0;
        return;
    }

    int slot = 0;
    while (slot < 32 && gSkidmarks[slot].state)
        ++slot;
    if (slot == 32) {
        // Reclaim the oldest off-screen mark that was not just continued.
        unsigned oldest = ~0u;
        for (int i = 0; i < 32; ++i) {
            CSkidmark& mark = gSkidmarks[i];
            if (mark.updated || mark.lastSample >= oldest)
                continue;
            CVector center = 0.5f * (mark.pos[0] + mark.pos[mark.count]);
            CVector delta = mark.pos[0] - center;
            float radius = sqrtf(delta.MagnitudeSqr());
            if (!gCamera.IsSphereVisible(&center, radius)) {
                oldest = mark.lastSample;
                slot = i;
            }
        }
        if (slot == 32) {
            *flags = 0;
            return;
        }
    }

    CSkidmark& mark = gSkidmarks[slot];
    mark.key = key;
    mark.state = 1;
    mark.pos[0] = *point;
    mark.sideX[0] = 0.0f;
    mark.sideY[0] = 0.0f;
    mark.count = 0;
    mark.updated = true;
    mark.lastSample = gTimeMs - 1000;
    mark.type = *flags ? 3 : type;
}

// the skid type from the two flags: bloody 3, else muddy 1, else 0
// 0x74d220
void Func_74d220(uintptr_t key, CVector* point, float dirX, float dirY, char* muddy, char* bloody, float size) {
    int type = 0;
    if (*bloody)
        type = 3;
    else if (*muddy)
        type = 1;
    RegisterWheelSkidmark(key, point, dirX, dirY, type, bloody, size);
}

// 0x74d270
float Func_74d270(float x) { return cos(x); }

// 0x74d290
float Func_74d290(float x) { return sin(x); }

// 0x74d2b0
bool CCamera::Func_74d2b0(CVector* c, float r) {
    if (IsSphereVisibleM(c, r, &m_matInverse) != 0) return true;
    return false;
}

// Separate retail leaf entries return incoming ECX without accessing storage.
// The fastcall adapters preserve observed ABI; original class ownership is unestablished.
// 0x74d2e0
void* __fastcall Func_74d2e0(void* self) { return self; }

// 0x74d2f0
void* __fastcall Func_74d2f0(void* self) { return self; }

// 0x74d300
void* __fastcall Func_74d300(void* self) { return self; }

// 0x74d310
void* __fastcall Func_74d310(void* self) { return self; }
