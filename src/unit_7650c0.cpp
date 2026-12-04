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
#include "DraftArg.h"
#include "RwGlobals.h"

// Unit 0x7650c0-0x765c20 (split from platform/unit_70a21d.cpp; start: high objmap boundary): txd reading from streams.
extern RwGlobals* gRwEngineInstance;                  // 0xd23664: RenderWare engine instance (function table)
extern RwGlobals* gRwEngineInstance;                  // 0xd23664
void* RwStreamRead(void* stream, void* buf, int len); // 0x8211e0 (RenderWare): stream read
extern RwGlobals* gRwEngineInstance;                  // 0xd23664: +0x120 strlen

// ---- Texture dictionary stream read. RenderWare calls (library code): 0x821ae0 find chunk,
// 0x8211e0 read, 0x827e40 / 0x827ee0 dictionary create / destroy, 0x827f70 for all textures,
// 0x8281c0 add texture, engine table +0xb0 native texture read (shapes from memory, unverified).
int RwStreamFindChunk_821ae0(void* stream, int type, unsigned* size, unsigned* version); // 0x821ae0
void* RwTexDictionaryCreate();                                                           // 0x827e40
void RwTexDictionaryDestroy(void* txd);                                                  // 0x827ee0
void RwTexDictionaryForAllTextures(void* txd, void* cb, void* data);                     // 0x827f70
void RwTexDictionaryAddTexture(void* txd, void* tex);                                    // 0x8281c0
void* Func_7650c0(void* tex, void* data);                                                // 0x7650c0: destroy callback
unsigned TimerRead();                                                                    // 0x57a890: time counter
unsigned TimerFreq();                                                                    // 0x57a840: its frequency
int Func_77d740(void* tex);                                                              // 0x77d740 (RenderWare anisotropy)
int Func_77d710();                                                                       // 0x77d710 (RenderWare anisotropy)
void Func_77d720(void* tex, int a);                                                      // 0x77d720 (RenderWare anisotropy)
class CClass_b125e0 {
public:
    int Func_4a4ff0();
}; // 0x4a4ff0
extern CClass_b125e0 gFx;  // 0xb125e0
extern int gField_d19020;  // 0xd19020: WinMain state
extern int gTexReadCount;  // 0xd14000
extern float gTexReadAvg;  // 0xd13ffc: average seconds per texture (state 8 only)
extern bool gField_d1400c; // 0xd1400c: anisotropic filtering wanted

void RwTextureDestroy(void* tex); // 0x828060

// 0x7650c0
void* Func_7650c0(void* tex, void* data) {
    RwTextureDestroy(tex);
    return 0;
}

// 0x7650e0
// One texture chunk (0x15) from the stream, returned instead of added to a dictionary; the same
// steps as ReadTxdTexture_765. NULL on error.
void* Func_7650e0(void* stream) {
    unsigned size2, version2;
    if (!RwStreamFindChunk_821ae0(stream, 0x15, &size2, &version2))
        return 0;
    double t0 = (double)TimerRead();
    float start = (float)(t0 / (double)TimerFreq());
    unsigned char* tex;
    if (!(*(int (**)(void*, void*, unsigned))&gRwEngineInstance->stdFunc[26])(stream, &tex, size2))
        return 0;
    if (gField_d19020 == 8) {
        double t1 = (double)TimerRead();
        double now = t1 / (double)TimerFreq();
        int n = gTexReadCount + 1;
        float dt = (float)(now - start);
        gTexReadAvg = (gTexReadCount * gTexReadAvg + dt) / n;
        gTexReadCount = n;
    }
    if (!tex)
        return 0;
    if (tex[0x50] == 1)
        tex[0x50] = 2;
    else if (tex[0x50] == 3)
        tex[0x50] = 4;
    if (gField_d1400c && Func_77d740(tex) >= 1 && gFx.Func_4a4ff0() >= 2)
        Func_77d720(tex, (unsigned char)Func_77d710());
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
    if (!RwStreamFindChunk_821ae0(stream, 1, &size, &version))
        return 0;
    if ((uintptr_t)RwStreamRead(stream, &hdr, size) != size) // returns the bytes read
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
            if (!(*(int (**)(void*, void*, unsigned))&gRwEngineInstance->stdFunc[26])(stream, &tex, size2))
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
    if (!(*(int (**)(void*, void*, unsigned))&gRwEngineInstance->stdFunc[26])(stream, &tex, size2))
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

extern int gTxdTexturesLeft_94d870; // 0x94d870
extern int gTxdStreamPos_d13ff8;    // 0xd13ff8
// first half of a big dictionary: textures down to half the count; the rest and the stream position
// are kept for 0x765620
// 0x765410
void* ReadTxdFirstHalf_765410(char* stream) {
    unsigned size, version;
    struct {
        unsigned short count, device;
    } hdr;
    gTxdTexturesLeft_94d870 = 0;
    if (!RwStreamFindChunk_821ae0(stream, 1, &size, &version) || (uintptr_t)RwStreamRead(stream, &hdr, size) != size)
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

// ---- First-draft pair (Haiku bring-up): CAPS.DAT header read, and a wait loop on the stream flag.
void Func_552d70();                                 // 0x552d70
void Func_765890(int a, int b, int c);              // 0x765890
void Func_54e240(int a, int b, int c);              // 0x54e240
void Func_550530(int i);                            // 0x550530
extern int g_ca3dbc;                                // 0xca3dbc: wait-loop done flag
extern short g_c00748;                              // 0xc00748
extern short g_c004d8;                              // 0xc004d8
FILE* FileOpen(const char* name, const char* mode); // 0x5488a0
int FileRead(FILE* f, void* buf, int size);         // 0x5488f0
int FileClose(FILE* f);                             // 0x548970

// Callees and data of Func_765890 (draft; placeholders, addresses in comments).
bool Func_54da10(int a, int b, int c, int d, int e, int f, int g);             // 0x54da10
void Func_77aa40();                                                            // 0x77aa40
void Func_737110();                                                            // 0x737110
void Func_7615a0();                                                            // 0x7615a0
void Func_59c870();                                                            // 0x59c870
unsigned* __fastcall Func_72f340(void* self, int, int r, int g, int b, int a); // 0x72f340 CRGBA::CRGBA (self = the colour temporary, returned; ret 0x10)
void Func_757690(float* f, void* obj);                                         // 0x757690
void Func_736e90(int a, int b);                                                // 0x736e90
void Func_736e80(int a);                                                       // 0x736e80
void Func_736c00(float x, float y);                                            // 0x736c00
void Func_736d70(float x);                                                     // 0x736d70
void Func_736ef0(int a);                                                       // 0x736ef0
void Func_736ca0(unsigned c);                                                  // 0x736ca0
void Func_736d30(int a);                                                       // 0x736d30
void Func_738180(float x, float y, unsigned c);                                // 0x738180
void Func_737b80();                                                            // 0x737b80
void Func_54dbc0();                                                            // 0x54dbc0
class CClass_6cda20 {
public:
    unsigned Func_6cda20(unsigned c);
}; // 0x6cda20
extern CClass_6cda20 gObj_949960; // 0x949960
extern const double d_8a1c20;     // 0x8a1c20
extern const double d_8a2a88;     // 0x8a2a88
extern const double d_8a2a90;     // 0x8a2a90
extern const double d_8a3e80;     // 0x8a3e80
extern const double d_8be320;     // 0x8be320
extern const double d_8be318;     // 0x8be318
extern const double d_8be310;     // 0x8be310
extern const double d_8b5560;     // 0x8b5560
extern const double d_8a2370;     // 0x8a2370
extern const double d_8a1b18;     // 0x8a1b18
extern const double d_8a24e8;     // 0x8a24e8
extern const double d_8ae550;     // 0x8ae550
extern const double d_8a1e70;     // 0x8a1e70
extern int g_ca3db0;              // 0xca3db0: timer tick (int)
extern int g_ca3db4;              // 0xca3db4: timer tick (int)

// 0x765890
void Func_765890(int a, int b, int c) {
    float f8, fc, f10, f14, f18, fx;
    unsigned tmpc; // the original builds each colour in one stack slot
    Func_77aa40();
    if (!Func_54da10(0, 0, 0, 0, 0, 0, 0xff))
        return;
    Func_737110();
    Func_7615a0();
    Func_59c870();
    f18 = (float)d_8a1c20 * ((float)g_ca3db0 / (float)d_8a2a88);
    fc = (float)d_8a3e80 * ((float)g_ca3db4 / (float)d_8a2a90);
    f10 = ((float)g_ca3db0 / (float)d_8a2a88) * (float)d_8be320;
    f14 = ((float)g_ca3db4 / (float)d_8a2a90) * (float)d_8be318;
    Func_757690(&f18, Func_72f340(&tmpc, 0, 0x40, 0x40, 0x40, 0xff));
    f18 = ((float)g_ca3db0 / (float)d_8a2a88) * (float)d_8a1c20;
    fc = ((float)g_ca3db4 / (float)d_8a2a90) * (float)d_8a3e80;
    f8 = (float)(unsigned)a;
    fx = (float)(unsigned)b;
    f8 = f8 / fx;
    f10 = ((float)d_8a3e80 * f8 + (float)d_8a1c20) * ((float)g_ca3db0 / (float)d_8a2a88);
    f14 = ((float)g_ca3db4 / (float)d_8a2a90) * (float)d_8be318;
    Func_757690(&f18, Func_72f340(&tmpc, 0, 0xff, 0xd9, 0x6a, 0xff));
    f18 = ((float)g_ca3db0 / (float)d_8a2a88) * (float)d_8a1e70;
    f8 = (float)g_ca3db4;
    fc = (float)d_8a24e8 * (f8 / (float)d_8a2a90);
    f10 = (float)g_ca3db0 - f18;
    f14 = f8 - (f8 / (float)d_8a2a90) * (float)d_8ae550;
    Func_757690(&f18, Func_72f340(&tmpc, 0, 0x32, 0x32, 0x32, 0xd2));
    Func_736e90(0, 0);
    Func_736e80(1);
    f8 = ((float)g_ca3db0 / (float)d_8a2a88) * (float)d_8be310;
    Func_736c00(f8, ((float)g_ca3db4 / (float)d_8a2a90) * (float)d_8b5560);
    f8 = (float)g_ca3db0 - ((float)g_ca3db0 / (float)d_8a2a88) * (float)d_8a2370;
    Func_736d70(f8);
    Func_736ef0(1);
    Func_736ca0(*Func_72f340(&tmpc, 0, 0xff, 0xd9, 0x6a, 0xff));
    Func_736d30(1);
    unsigned u = gObj_949960.Func_6cda20(c);
    f8 = ((float)g_ca3db0 / (float)d_8a2a88) * (float)d_8a2370;
    Func_738180(f8, ((float)g_ca3db4 / (float)d_8a2a90) * (float)d_8a1b18, u);
    Func_737b80();
    Func_54dbc0();
}

// 0x7657e0
void Func_7657e0(int* a, int* b, int* c, int* d) {
    *a = -1;
    *b = -1;
    *c = -1;
    *d = -1;
    FILE* f = FileOpen("DATA\\CAPS.DAT", "rb");
    if (f) {
        FileRead(f, a, 4);
        FileRead(f, b, 4);
        FileRead(f, c, 4);
        FileRead(f, d, 4);
        FileClose(f);
    }
}

// 0x765b40
void Func_765b40(int a, int b, int c) {
    while (g_ca3dbc == 0) {
        Func_765890(a, b, c);
        Func_552d70();
        Func_550530(0);
        if (g_c00748 != 0 && g_c004d8 == 0) break;
    }
    g_ca3dbc = 0;
    Func_54e240(0, 0, 0);
    g_ca3dbc = 1;
}

// ---- Haiku first draft: 0x765bc0 allocates 0x800 bytes (result unused, EH frame), then a 0x10-byte
// object built with capacity 5000 (CArray32 ctor 0x541bb0, layout in unit_4d9422.cpp).
void* operator_new_8535ae(unsigned size); // 0x8535ae
struct CArray32_7650c0 {
    static void* operator new(size_t size) { return operator_new_8535ae(size); }
    CArray32_7650c0(int capacity); // 0x541bb0
    char b[0x10];
};

// 0x765bc0
bool Func_765bc0() {
    operator_new_8535ae(0x800);
    new CArray32_7650c0(5000);
    return true;
}
