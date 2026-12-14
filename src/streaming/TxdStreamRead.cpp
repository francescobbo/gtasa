// Boundary: unproven (objmap high confidence): the texture dictionary stream readers 0x7650c0-0x765620 (own
// globals: gTexReadCount, gTexReadAvg, gTxdTexturesLeft_94d870, gTxdStreamPos_d13ff8). The second run
// 0x7657e0-0x765bc0 (progress screen, CAPS.DAT, wait loop) has no global in common with it: LoadingProgress.cpp.

#include "Common.h"
#include <new>
#include "RGBA.h"
#include "Pad.h"
#include "Sprite2d.h"

#include "Placeable.h"
#include "AEAudioPlatform.h"
#include "RdataConsts.h"
#include "Text.h"
#include "Vector.h"
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include "Pool.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "FxManager.h"
#include "Array32.h"
#include "Directory.h"
#include "RwGlobals.h"
#include "AEAudioGameState.h"
#include "rw_api.h"
#include "RwTexture.h"
#include "RwStream.h"


// ---- Texture dictionary stream read. RenderWare calls (library code): 0x821ae0 find chunk,
// 0x8211e0 read, 0x827e40 / 0x827ee0 dictionary create / destroy, 0x827f70 for all textures,
// 0x8281c0 add texture, engine table +0xb0 native texture read (shapes from memory, unverified).
RwTexture* Func_7650c0(RwTexture* tex, void* data);                                         // 0x7650c0: destroy callback
DWORD TimerRead();                                                                       // 0x57a890: time counter
unsigned TimerFreq();                                                                    // 0x57a840: its frequency
extern int gWinMainState;  // 0xd19020: WinMain state
int gTexReadCount; // 0xd14000
float gTexReadAvg; // 0xd13ffc average seconds per texture (state 8 only)
bool gAnisotropySupported; // 0xd1400c anisotropic filtering wanted (name: set from D3DPRASTERCAPS_ANISOTROPY in WinMain)


// 0x7650c0
RwTexture* Func_7650c0(RwTexture* tex, void* data) {
    RwTextureDestroy(tex);
    return 0;
}

// 0x7650e0
// One texture chunk (0x15) from the stream, returned instead of added to a dictionary; the same
// steps as ReadTxdTexture_765. NULL on error.
void* Func_7650e0(void* stream) {
    unsigned size2, version2;
    if (!RwStreamFindChunk((RwStream *)stream, 0x15, &size2, &version2))
        return 0;
    double t0 = (double)TimerRead();
    float start = (float)(t0 / (double)TimerFreq());
    RwTexture* tex;
    if (!gRwEngineInstance->stdFunc[26](stream, &tex, size2))
        return 0;
    if (gWinMainState == 8) {
        double t1 = (double)TimerRead();
        double now = t1 / (double)TimerFreq();
        int n = gTexReadCount + 1;
        float dt = (float)(now - start);
        gTexReadAvg = (gTexReadCount * gTexReadAvg + dt) / n;
        gTexReadCount = n;
    }
    if (!tex)
        return 0;
    if (tex->filter == 1)
        tex->filter = 2;
    else if (tex->filter == 3)
        tex->filter = 4;
    if (gAnisotropySupported && RpAnisotTextureGetMaxAnisotropy(tex) >= 1 && gFx.GetFxQuality() >= 2)
        RpAnisotTextureSetMaxAnisotropy(tex, (unsigned char)RpAnisotGetMaxSupportedMaxAnisotropy());
    return tex;
}

// Reads a texture dictionary chunk: textures one by one, filter modes 1 -> 2 and 3 -> 4, optional
// anisotropy; times the reads in state 8. NULL (dictionary destroyed) on error.
// 0x765230
void* ReadTxdFromStream(void* stream) {
    unsigned size, version, size2, version2;
    struct {
        unsigned short count, device;
    } hdr;
    if (!RwStreamFindChunk((RwStream *)stream, 1, &size, &version))
        return 0;
    if ((uintptr_t)RwStreamRead((RwStream *)stream, &hdr, size) != size) // returns the bytes read
        return 0;
    void* txd = RwTexDictionaryCreate();
    if (!txd)
        return 0;
    while (hdr.count) {
        hdr.count--;
        if (!RwStreamFindChunk((RwStream *)stream, 0x15, &size2, &version2))
            goto fail;
        {
            double t0 = (double)TimerRead();
            float start = (float)(t0 / (double)TimerFreq());
            RwTexture* tex;
            if (!gRwEngineInstance->stdFunc[26](stream, &tex, size2))
                goto fail;
            if (gWinMainState == 8) {
                double t1 = (double)TimerRead();
                double now = t1 / (double)TimerFreq();
                int n = gTexReadCount + 1;
                float dt = (float)(now - start);
                gTexReadAvg = (gTexReadCount * gTexReadAvg + dt) / n;
                gTexReadCount = n;
            }
            if (!tex)
                goto fail;
            if (tex->filter == 1)
                tex->filter = 2;
            else if (tex->filter == 3)
                tex->filter = 4;
            if (gAnisotropySupported && RpAnisotTextureGetMaxAnisotropy(tex) >= 1 && gFx.GetFxQuality() >= 2)
                RpAnisotTextureSetMaxAnisotropy(tex, (unsigned char)RpAnisotGetMaxSupportedMaxAnisotropy());
            RwTexDictionaryAddTexture((RwTexDictionary *)txd, tex);
        }
    }
    return txd;
fail:
    RwTexDictionaryForAllTextures((const RwTexDictionary *)txd, Func_7650c0, 0);
    RwTexDictionaryDestroy((RwTexDictionary *)txd);
    return 0;
}

// one texture chunk of a dictionary into txd (timed in state 8); false on error
static bool ReadTxdTexture_765(void* stream, void* txd) {
    unsigned size2, version2;
    if (!RwStreamFindChunk((RwStream *)stream, 0x15, &size2, &version2))
        return false;
    double t0 = (double)TimerRead();
    float start = (float)(t0 / (double)TimerFreq());
    RwTexture* tex;
    if (!gRwEngineInstance->stdFunc[26](stream, &tex, size2))
        return false;
    if (gWinMainState == 8) {
        double t1 = (double)TimerRead();
        double now = t1 / (double)TimerFreq();
        int n = gTexReadCount + 1;
        float dt = (float)(now - start);
        gTexReadAvg = (gTexReadCount * gTexReadAvg + dt) / n;
        gTexReadCount = n;
    }
    if (!tex)
        return false;
    if (tex->filter == 1)
        tex->filter = 2;
    else if (tex->filter == 3)
        tex->filter = 4;
    if (gAnisotropySupported && RpAnisotTextureGetMaxAnisotropy(tex) >= 1 && gFx.GetFxQuality() >= 2)
        RpAnisotTextureSetMaxAnisotropy(tex, (unsigned char)RpAnisotGetMaxSupportedMaxAnisotropy());
    RwTexDictionaryAddTexture((RwTexDictionary *)txd, tex);
    return true;
}

int gTxdTexturesLeft_94d870 = -1; // 0x94d870
int gTxdStreamPos_d13ff8; // 0xd13ff8
// first half of a big dictionary: textures down to half the count; the rest and the stream position
// are kept for 0x765620
// 0x765410
void* ReadTxdFirstHalf_765410(char* stream) {
    unsigned size, version;
    struct {
        unsigned short count, device;
    } hdr;
    gTxdTexturesLeft_94d870 = 0;
    if (!RwStreamFindChunk((RwStream *)stream, 1, &size, &version) || (uintptr_t)RwStreamRead((RwStream *)stream, &hdr, size) != size)
        return 0;
    void* txd = RwTexDictionaryCreate();
    if (!txd)
        return 0;
    gTxdTexturesLeft_94d870 = hdr.count >> 1;
    while (gTxdTexturesLeft_94d870 < (int)hdr.count) {
        if (!ReadTxdTexture_765(stream, txd)) {
            RwTexDictionaryForAllTextures((const RwTexDictionary *)txd, Func_7650c0, 0);
            RwTexDictionaryDestroy((RwTexDictionary *)txd);
            return 0;
        }
        hdr.count--;
    }
    gTxdTexturesLeft_94d870 = hdr.count;
    gTxdStreamPos_d13ff8 = ((RwStream*)stream)->memoryPosition;
    return txd;
}

// the rest of a dictionary begun by 0x765410
// 0x765620
void* ReadTxdSecondHalf_765620(char* stream, void* txd) {
    RwStreamSkip((RwStream *)stream, gTxdStreamPos_d13ff8 - ((RwStream*)stream)->memoryPosition);
    while (gTxdTexturesLeft_94d870) {
        gTxdTexturesLeft_94d870--;
        if (!ReadTxdTexture_765(stream, txd)) {
            RwTexDictionaryForAllTextures((const RwTexDictionary *)txd, Func_7650c0, 0);
            RwTexDictionaryDestroy((RwTexDictionary *)txd);
            return 0;
        }
    }
    gTxdTexturesLeft_94d870 = -1;
    return txd;
}
