#include "Placeable.h"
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

// Unit 0x7650c0-0x765c20 (split from platform/unit_70a21d.cpp; start: high objmap boundary): txd reading from streams.
extern char* gRwEngineInstance; // 0xd23664: RenderWare engine instance (function table)
extern char* gRwEngineInstance; // 0xd23664
void* RwStreamRead(void* stream, void* buf, int len);       // 0x8211e0 (RenderWare): stream read
extern char* gRwEngineInstance; // 0xd23664: +0x120 strlen

// ---- Texture dictionary stream read. RenderWare calls (library code): 0x821ae0 find chunk,
// 0x8211e0 read, 0x827e40 / 0x827ee0 dictionary create / destroy, 0x827f70 for all textures,
// 0x8281c0 add texture, engine table +0xb0 native texture read (shapes from memory, unverified).
int   RwStreamFindChunk_821ae0(void* stream, int type, unsigned* size, unsigned* version); // 0x821ae0
void* RwTexDictionaryCreate();                                   // 0x827e40
void  RwTexDictionaryDestroy(void* txd);                          // 0x827ee0
void  RwTexDictionaryForAllTextures(void* txd, void* cb, void* data);    // 0x827f70
void  RwTexDictionaryAddTexture(void* txd, void* tex);               // 0x8281c0
void* Func_7650c0(void* tex, void* data);              // 0x7650c0: destroy callback
unsigned TimerRead();                                // 0x57a890: time counter
unsigned TimerFreq();                                // 0x57a840: its frequency
int   Func_77d740(void* tex);                          // 0x77d740 (RenderWare anisotropy)
int   Func_77d710();                                   // 0x77d710 (RenderWare anisotropy)
void  Func_77d720(void* tex, int a);                   // 0x77d720 (RenderWare anisotropy)
class CClass_b125e0 { public: int Func_4a4ff0(); };     // 0x4a4ff0
extern CClass_b125e0 gFx;  // 0xb125e0
extern int   gField_d19020;        // 0xd19020: WinMain state
extern int   gTexReadCount;        // 0xd14000
extern float gTexReadAvg;          // 0xd13ffc: average seconds per texture (state 8 only)
extern bool  gField_d1400c;        // 0xd1400c: anisotropic filtering wanted

void  RwTextureDestroy(void* tex);                     // 0x828060

// 0x7650c0
void* Func_7650c0(void* tex, void* data) {
    RwTextureDestroy(tex);
    return 0;
}

// Reads a texture dictionary chunk: textures one by one, filter modes 1 -> 2 and 3 -> 4, optional
// anisotropy; times the reads in state 8. NULL (dictionary destroyed) on error.
// 0x765230
void* ReadTxdFromStream(void* stream) {
    unsigned size, version, size2, version2;
    struct { unsigned short count, device; } hdr;
    if (!RwStreamFindChunk_821ae0(stream, 1, &size, &version))
        return 0;
    if ((unsigned)RwStreamRead(stream, &hdr, size) != size) // returns the bytes read
        return 0;
    void* txd = RwTexDictionaryCreate();
    if (!txd)
        return 0;
    while (hdr.count) {
        hdr.count--;
        if (!RwStreamFindChunk_821ae0(stream, 0x15, &size2, &version2))
            goto fail;
        {
            double t0 = (double)TimerRead();
            float start = (float)(t0 / (double)TimerFreq());
            unsigned char* tex;
            if (!(*(int (**)(void*, void*, unsigned))(gRwEngineInstance + 0xb0))(stream, &tex, size2))
                goto fail;
            if (gField_d19020 == 8) {
                double t1 = (double)TimerRead();
                double now = t1 / (double)TimerFreq();
                int n = gTexReadCount + 1;
                float dt = (float)(now - start);
                gTexReadAvg = (gTexReadCount * gTexReadAvg + dt) / n;
                gTexReadCount = n;
            }
            if (!tex)
                goto fail;
            if (tex[0x50] == 1)
                tex[0x50] = 2;
            else if (tex[0x50] == 3)
                tex[0x50] = 4;
            if (gField_d1400c && Func_77d740(tex) >= 1 && gFx.Func_4a4ff0() >= 2)
                Func_77d720(tex, (unsigned char)Func_77d710());
            RwTexDictionaryAddTexture(txd, tex);
        }
    }
    return txd;
fail:
    RwTexDictionaryForAllTextures(txd, Func_7650c0, 0);
    RwTexDictionaryDestroy(txd);
    return 0;
}

// one texture chunk of a dictionary into txd (timed in state 8); false on error
static bool ReadTxdTexture_765(void* stream, void* txd) {
    unsigned size2, version2;
    if (!RwStreamFindChunk_821ae0(stream, 0x15, &size2, &version2))
        return false;
    double t0 = (double)TimerRead();
    float start = (float)(t0 / (double)TimerFreq());
    unsigned char* tex;
    if (!(*(int (**)(void*, void*, unsigned))(gRwEngineInstance + 0xb0))(stream, &tex, size2))
        return false;
    if (gField_d19020 == 8) {
        double t1 = (double)TimerRead();
        double now = t1 / (double)TimerFreq();
        int n = gTexReadCount + 1;
        float dt = (float)(now - start);
        gTexReadAvg = (gTexReadCount * gTexReadAvg + dt) / n;
        gTexReadCount = n;
    }
    if (!tex)
        return false;
    if (tex[0x50] == 1)
        tex[0x50] = 2;
    else if (tex[0x50] == 3)
        tex[0x50] = 4;
    if (gField_d1400c && Func_77d740(tex) >= 1 && gFx.Func_4a4ff0() >= 2)
        Func_77d720(tex, (unsigned char)Func_77d710());
    RwTexDictionaryAddTexture(txd, tex);
    return true;
}

extern int  gTxdTexturesLeft_94d870; // 0x94d870
extern int  gTxdStreamPos_d13ff8;    // 0xd13ff8
// first half of a big dictionary: textures down to half the count; the rest and the stream position
// are kept for 0x765620
// 0x765410
void* ReadTxdFirstHalf_765410(char* stream) {
    unsigned size, version;
    struct { unsigned short count, device; } hdr;
    gTxdTexturesLeft_94d870 = 0;
    if (!RwStreamFindChunk_821ae0(stream, 1, &size, &version) || (unsigned)RwStreamRead(stream, &hdr, size) != size)
        return 0;
    void* txd = RwTexDictionaryCreate();
    if (!txd)
        return 0;
    gTxdTexturesLeft_94d870 = hdr.count >> 1;
    while (gTxdTexturesLeft_94d870 < (int)hdr.count) {
        if (!ReadTxdTexture_765(stream, txd)) {
            RwTexDictionaryForAllTextures(txd, Func_7650c0, 0);
            RwTexDictionaryDestroy(txd);
            return 0;
        }
        hdr.count--;
    }
    gTxdTexturesLeft_94d870 = hdr.count;
    gTxdStreamPos_d13ff8 = *(int*)(stream + 0xc);
    return txd;
}

void RwStreamSkip(void* s, int n); // 0x821510
// the rest of a dictionary begun by 0x765410
// 0x765620
void* ReadTxdSecondHalf_765620(char* stream, void* txd) {
    RwStreamSkip(stream, gTxdStreamPos_d13ff8 - *(int*)(stream + 0xc));
    while (gTxdTexturesLeft_94d870) {
        gTxdTexturesLeft_94d870--;
        if (!ReadTxdTexture_765(stream, txd)) {
            RwTexDictionaryForAllTextures(txd, Func_7650c0, 0);
            RwTexDictionaryDestroy(txd);
            return 0;
        }
    }
    gTxdTexturesLeft_94d870 = -1;
    return txd;
}
