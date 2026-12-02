#include "Placeable.h"
#include "AEAudioUtility.h"
#include "AERadioTrackManager.h"
#include "AEAudioHardware.h"
#include "Vector.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "Pool.h"
#include <new>
#include <stdlib.h>
#include <mmsystem.h>
#include <dsound.h>
#include "AEAudioChannel.h"
#include "Unk_5cd0de.h"

// Unit 0x5d4090-0x5d7270 (split from unit_5cd0de.cpp; start: high objmap boundary): audio channel slots and
// audio engine start-up (0x5d4b60). End: low, by behaviour (the audio part ends somewhere in 0x5d4d60-0x5d7270).
extern float g_bf1304; // 0xbf1304
extern char g_bf1309; // 0xbf1309
extern int g_bf131c; // 0xbf131c
extern int g_bf1354; // 0xbf1354
extern short g_bf1358; // 0xbf1358
extern int g_bf135c; // 0xbf135c
FILE* FileOpen(const char* name, const char* mode);  // 0x5488a0
int   FileRead(FILE* f, void* buf, int size);         // 0x5488f0
int   FileClose(FILE* f);                             // 0x548970

// ---- Audio engine start-up (0x5d4b60 and helpers). The sound manager object at 0xbd6f60 is
// CAEAudioHardware (AEAudioHardware); its channel allocator 0x5d40a0 is emitted here. Layouts by offset.
#define AB(p, o) (*(unsigned char*)((char*)(p) + (o)))
#define AW(p, o) (*(short*)((char*)(p) + (o)))
#define AD(p, o) (*(int*)((char*)(p) + (o)))
#define AF(p, o) (*(float*)((char*)(p) + (o)))
extern CAEAudioHardware gAudioHardware;            // 0xbd6f60
int RandomTrackIndex(int lo, int hi);               // 0x4e4240: random in [lo, hi]
char Func_4ff7b0();                            // 0x4ff7b0
int GetFullFavoriteRadioStationList();                             // 0x56f620
extern int gTimeMs;                           // 0xc0fd74


class CUnk_5d4090_2 { // placeholder: class unknown (row 0x5d4090)
public:
    bool Func_5d4460(int a0);
    char pad_0[0x4];
    int field_4; // +0x4
    int field_8; // +0x8
    char pad_c[0xc];
    float field_18; // +0x18
    float field_1c; // +0x1c
    int field_20; // +0x20
    int field_24; // +0x24
    char field_28; // +0x28
};

// 0x5d4090
CAEChannelSlot_5d4090::CAEChannelSlot_5d4090() {}

// 0x5d40a0
int CAEAudioHardware::AllocateChannels(unsigned short n) {
    char* self = (char*)this;
    if (n > (unsigned short)AW(self, 0x8c) || n < 1)
        return -1;
    for (int i = 0; i < 0x40;) {
        int used = (unsigned short)AW(self, 0x90 + i * 2);
        if (used <= 0) {
            AW(self, 0x90 + i * 2) = n;
            AW(self, 0x8c) -= n;
            return i;
        }
        i += used;
    }
    return -1;
}

extern int g_bf2138[14][5];  // 0xbf2138
extern int g_bf1f78[14][8];  // 0xbf1f78
extern int g_bf16b8[14][40]; // 0xbf16b8
extern int g_bf1370[14][15]; // 0xbf1370
extern unsigned char g_bf2250[0x1c]; // 0xbf2250
// 0x5d40f0
bool CAERadioTrackManager::Initialise_5d40f0(int channel) {
    char* self = (char*)this;
    AD(self, 0x64) = channel;
    AD(self, 0x68) = 7;
    AW(self, 0) = 0;
    memcpy(self + 0x18, (void*)GetFullFavoriteRadioStationList(), 0x38);
    for (int k = 0; k < 14; k++) {
        for (int j = 0; j < 5; j++) g_bf2138[k][j] = -1;
        for (int j = 0; j < 8; j++) g_bf1f78[k][j] = -1;
        for (int j = 0; j < 40; j++) g_bf16b8[k][j] = -1;
        for (int j = 0; j < 15; j++) g_bf1370[k][j] = -1;
        char* e = self + 0x110 + k * 0x2c;
        AD(e, -4) = -1;
        AD(e, 0) = -1;
        AD(e, 4) = -1;
        AW(e, 0x17) = -1;
        for (int j = 0; j < 3; j++) {
            AD(e, -0x10 + j * 4) = 0;
            AD(e, 8 + j * 4) = -1;
            AB(e, 0x14 + j) = 6;
        }
        AB(self, 8 + k) = 0;
    }
    AB(self, 0xad) = (unsigned char)RandomTrackIndex(1, 13);
    AB(self, 0xae) = 0;
    AB(self, 0xac) = 2;
    for (int j = 0; j < 5; j++) {
        AB(self, 0xbb + j) = 0xff;
        AD(self, 0x88 + j * 4) = -1;
        AB(self, 0xb4 + j) = 6;
    }
    AW(self, 0xb9) = 0x606;
    AW(self, 0xc0) = -1;
    AW(self, 0x16) = -1;
    AB(self, 7) = 1;
    AB(self, 4) = 1;
    AD(self, 0x9c) = -1;
    AD(self, 0xa0) = -1;
    AD(self, 0xa4) = 0;
    AD(self, 0xa8) = 0;
    AD(self, 0x6c) = 0;
    AD(self, 0x70) = 0;
    AD(self, 0x50) = 0;
    AD(self, 0x54) = 0;
    AD(self, 0x58) = 0;
    AD(self, 0x60) = 0;
    AD(self, 0x5c) = 0;
    AW(self, 2) = 0;
    memcpy(self + 0xc4, self + 0x88, 0x3c);
    AD(self, 0x74) = -1;
    AD(self, 0x78) = -1;
    AD(self, 0x7c) = -1;
    g_bf2250[0x1a] = 0xff;
    g_bf2250[0x1b] = 3;
    AW(self, 5) = 0;
    AF(self, 0x80) = 0.0f;
    AF(self, 0x84) = 0.0f;
    g_bf2250[2] = 0xff;
    g_bf2250[1] = 0xff;
    for (int j = 3; j <= 0x19; j++)
        g_bf2250[j] = 0;
    g_bf2250[0] = 0xff;
    AB(self, 0x368) = Func_4ff7b0();
    return true;
}

struct CClass_bf2278 {
    bool Initialise_5d44a0(); // 0xbf2278
};
// 0x5d4460
bool CUnk_5d4090_2::Func_5d4460(int a0) {
    field_18 = -100.0f;
    field_4 = a0;
    field_20 = -1;
    field_1c = 1.0f;
    field_24 = -1;
    field_8 = 8;
    field_28 = 3;
    return true;
}

// 0x5d44a0
bool CClass_bf2278::Initialise_5d44a0() {
    char* self = (char*)this;
    unsigned short n = (unsigned short)gAudioHardware.GetNumAvailableChannels();
    if (n <= 10)
        return false;
    if (n >= 300)
        n = 300;
    AW(self, 0) = n;
    AW(self, 2) = (short)gAudioHardware.AllocateChannels(n);
    if (AW(self, 2) == -1)
        return false;
    AD(self, 0x87f4) = (int)new CAEChannelSlot_5d4090[(unsigned short)AW(self, 0)];
    AD(self, 0x87f8) = (int)new short[(unsigned short)AW(self, 0)];
    AD(self, 0x87fc) = (int)new short[(unsigned short)AW(self, 0)];
    for (int i = 0; i < 300; i++) {
        AW(self, 0x5c + i * 0x74) = 0;
        AW(self, 0x62 + i * 0x74) = 0;
    }
    for (short i = 0; i < (unsigned short)AW(self, 0); i++)
        ((short*)AD(self, 0x87f4))[i] = -1;
    AD(self, 0x8cb0) = gTimeMs;
    AD(self, 0x8cb8) = 0;
    AW(self, 0x8cb4) = 0;
    printf("Initialised SoundManager\n");
    return true;
}

extern float g_bd87a8; // 0xbd87a8
extern float g_bd87ac; // 0xbd87ac
extern float g_bd87b0; // 0xbd87b0
extern float g_bd87b4; // 0xbd87b4
extern float g_bd87b8[48][2];                        // 0xbd87b8
extern LARGE_INTEGER gAudioPerformanceFrequency;                       // 0xbd8798: performance frequency
extern unsigned __int64 gAudioStartTimeMs;                    // 0xbd87a0: start time (ms)
// 0x5d4620
void StaticInitialise_5d4620() {
    g_bd87a8 = 0.0f;
    g_bd87ac = -100.0f;
    g_bd87b0 = 1e-05f;
    float* p = g_bd87b8[0];
    for (int i = 0x2f, n = 0x30; n; i--, n--, p += 2) {
        float v = (float)pow(1.2000000476837158, (double)i);
        v = (float)(10.0 / v);
        *p = v;
        g_bd87b4 = (float)log10(v); // the original stores to this one address on every pass
    }
    if (!QueryPerformanceFrequency(&gAudioPerformanceFrequency))
        GetLastError();
    gAudioStartTimeMs = 0;
    gAudioStartTimeMs = CAEAudioUtility::GetCurrentTimeInMS();
}

// 0x5d46e0
void StaticInitialise_5d46e0() {
    gAudioHardware.LoadSoundBank(0, 0x29);
    gAudioHardware.LoadSoundBank(0x80, 0x20);
}

extern unsigned char gSpeechSlots[6][0x1c]; // 0xbf1258
extern short g_bf0a50[0x96][2];         // 0xbf0a50
extern int g_bf0ca8[0x168];             // 0xbf0ca8
extern short gConversationLines[4][2];            // 0xbf0a28
extern unsigned char g_bf0a10[0x40];    // 0xbf0a10: misc fields, by offset from 0xbf0a10
// 0x5d4700
void StaticInitialise_5d4700() {
    for (int i = 0; i < 6; i++) {
        unsigned char* e = gSpeechSlots[i];
        AW(e, 0) = 0;
        AW(e, 0xc) = -1;
        AW(e, 0xe) = -1;
        AW(e, 0x14) = -1;
        AD(e, 4) = 0;
        AD(e, 8) = 0;
        AD(e, 0x10) = 0;
        AW(e, 0x16) = -1;
        AW(e, 0x19) = 0;
        AB(e, 0x18) = 0;
    }
    for (int i = 0; i < 0x96; i++)
        g_bf0a50[i][0] = g_bf0a50[i][1] = -1;
    AW(g_bf0a10, 0x3c) = 0;
    CAEPedSpeechAudioEntity::Reset();
    for (int i = 0; i < 0x168; i++)
        g_bf0ca8[i] = gTimeMs + RandomTrackIndex(3000, 7000);
    AW(g_bf0a10, 0x30) = -1;
    AD(g_bf0a10, 0x38) = 0;
    AD(g_bf0a10, 0x34) = 0;
    AW(g_bf0a10, 0x2c) = -1;
    AD(g_bf0a10, 0x28) = 0;
    AB(g_bf0a10, 0xa) = 0;
    AB(g_bf0a10, 7) = 0;
    for (int i = 0; i < 4; i++)
        gConversationLines[i][0] = gConversationLines[i][1] = -1;
    AW(g_bf0a10, 0x3c) = 0;
    AW(g_bf0a10, 0xc) = -1;
    AB(g_bf0a10, 6) = 0;
    AB(g_bf0a10, 3) = 0;
    AB(g_bf0a10, 2) = 0;
    AD(g_bf0a10, 0x10) = 0;
    AW(g_bf0a10, 8) = -1;
    AW(g_bf0a10, 4) = -1;
    AW(g_bf0a10, 0) = -1;
}

extern short gVehBankSlots[10][2];       // 0xbfaf64
extern unsigned char g_bfaf50[0x14]; // 0xbfaf50
// 0x5d4840
void StaticInitialise_5d4840() {
    for (int i = 0; i < 10; i++) {
        gVehBankSlots[i][0] = -1;
        gVehBankSlots[i][1] = 0;
    }
    gAudioHardware.LoadSoundBank(0x8a, 0x13);
    gAudioHardware.LoadSoundBank(0xd, 0x12);
    gAudioHardware.LoadSoundBank(0x4a, 0x11);
    AD(g_bfaf50, 0x10) = 0;
    AD(g_bfaf50, 0) = 0;
    AD(g_bfaf50, 4) = 0;
    AW(g_bfaf50, 0xc) = 0;
    AB(g_bfaf50, 8) = 0;
}

struct CClass_5d4900 { void Initialise_5d4900(); };
// 0x5d4900
void CClass_5d4900::Initialise_5d4900() {
    char* self = (char*)this;
    AD(self, 0x84) = 0;
    AD(self, 0x88) = 0;
    AD(self, 0x8c) = 0;
    AD(self, 0x80) = 0x1c0000;
    AW(self, 0x7e) = -1;
    AD(self, 0x90) = 0;
    AD(self, 0x94) = 0;
    AB(self, 0x7c) = 0;
    AD(self, 0x98) = 0;
    gAudioHardware.LoadSoundBank(0x3c, 1);
    gAudioHardware.LoadSoundBank(0x3b, 0);
    gAudioHardware.LoadSoundBank(0x1c, 0x2a);
    AB(self, 0x7d) = (unsigned char)RandomTrackIndex(0, 3);
    gAudioHardware.LoadSound(0x52, (unsigned short)((signed char)AB(self, 0x7d) * 2), 2);
    gAudioHardware.LoadSound(0x52, (unsigned short)((signed char)AB(self, 0x7d) * 2 + 1), 5);
}

struct CClass_5d49b0 { void StaticInitialise_5d49b0(); };
// 0x5d49b0
void CClass_5d49b0::StaticInitialise_5d49b0() {
    char* self = (char*)this;
    for (int k = 0; k < 4; k++) {
        char* e = self + 0x90 + k * 0x20;
        AF(e, 0) = AF(e, 4) = AF(e, 8) = -1000.0f;
        AD(e, 0xc) = AD(e, 0x10) = 0;
        AD(e, 0x14) = AD(e, 0x18) = AD(e, 0x1c) = -1;
    }
}

struct CClass_5d4ad0 { void StaticInitialise_5d4ad0(); };
// 0x5d4ad0
void CClass_5d4ad0::StaticInitialise_5d4ad0() {
    char* self = (char*)this;
    AD(self, 0x204) = 0;
    // Start four bytes into each record to reproduce the target's addressing.
    char* e = self + 0x20c;
    for (int i = 0; i < 300; ++i, e += 0x14) {
        AD(e, -0x4) = 0;
        AD(e, 0x0) = 0;
        AB(e, 0xd) = 0xc3;
        AB(e, 0xe) = 0xc3;
        AD(e, 0x4) = 0;
        AB(e, 0xc) = 0;
        AD(e, 0x8) = 0;
    }
    for (int i = 0; i < 195; i++)
        AW(self, 0x7c + i * 2) = -1;
    AW(self, 0x202) = -1;
}

// 0x5d4b30
void StaticInitialise_5d4b30() { g_bf1304 = 0.0f; g_bf135c = 0; g_bf1309 = 0; g_bf1358 = 0; g_bf1354 = 0; g_bf131c = 0; }
extern CAERadioTrackManager gAERadio;   // 0x93b9e0
extern CClass_bf2278 gSoundManager;   // 0xbf2278
extern char* gFrontendVolumes;              // 0xc5d0fc: AUDIO\CONFIG\EVENTVOL.DAT contents
extern int gAECutscene[8];             // 0x91e68c..0x91e6a8 (word/int/byte fields by offset)
extern int g_91c220[10];            // 0x91c220..0x91c244
void Func_59cbe0();                 // 0x59cbe0
void CdStreamRead();                 // 0x59cbf0
struct CClass_4efd50 {
    void StaticInitialise(); // 0x4efd50
};
// 0x5d4b60
bool CClass_93c998_5d4b60::Initialise_5d4b60() {
    char* self = (char*)this;
    Func_59cbe0();
    if (!gAudioHardware.Initialise())
        return false;
    AD(self, 4) = (short)gAudioHardware.AllocateChannels(1);
    if (!gAERadio.Initialise_5d40f0(AD(self, 4)))
        return false;
    char* a = (char*)gAECutscene;
    AD(a, 4) = AD(self, 4);
    AD(a, 8) = 8;
    AW(a, 0) = 0;
    AB(a, 0x1c) = 0;
    AD(a, 0xc) = -1;
    AD(a, 0x10) = -1;
    AD(a, 0x14) = 0;
    AD(a, 0x18) = 0;
    char* b = (char*)g_91c220;
    AF(b, 0x14) = -100.0f;
    AD(b, 0) = AD(self, 4);
    AF(b, 0x18) = 1.0f;
    AD(b, 4) = 8;
    AB(b, 0x24) = 3;
    AD(b, 0x1c) = -1;
    AD(b, 0x20) = -1;
    if (!gSoundManager.Initialise_5d44a0())
        return false;
    gFrontendVolumes = new char[0xb159];
    FILE* f = FileOpen("AUDIO\\CONFIG\\EVENTVOL.DAT", "r");
    if (!f)
        return false;
    if (FileRead(f, gFrontendVolumes, 0xb159) != 0xb159) {
        FileClose(f);
        return false;
    }
    FileClose(f);
    ((CClass_5d4900*)(self + 0xb4))->Initialise_5d4900();
    SetEffectsFaderScalingFactor(0.0f);
    StaticInitialise_5d4620();
    StaticInitialise_5d46e0();
    StaticInitialise_5d4700();
    StaticInitialise_5d4840();
    gAudioHardware.LoadSoundBank(0x34, 4);
    gAudioHardware.LoadSoundBank(0x69, 6);
    gAudioHardware.LoadSoundBank(0x33, 0x1f);
    gAudioHardware.LoadSoundBank(0x34, 4);
    StaticInitialise_5d4b30();
    ((CClass_5d49b0*)(self + 0x2a0))->StaticInitialise_5d49b0();
    ((CClass_4efd50*)(self + 0x1e38))->StaticInitialise();
    ((CClass_5d4ad0*)(self + 0x4bc))->StaticInitialise_5d4ad0();
    AB(self, 2) = 0xff;
    AW(self, 0) = 0;
    CdStreamRead();
    return true;
}

// ---- Effects project loading (0x5d4d60-0x5d7250): the effects .fxp text file read into the
// FxSystemBP / FxEmitterBP_c / FxInfo_c / FxInterpInfo*_c objects (class names from RTTI where the
// vtables give them; the rest placeholders, fields by offset). Keywords from the file's own strings.
FILE* Func_4b2940(const char* name, const char* mode); // 0x4b2940 (FileOpen)
bool  Func_4b2950(FILE* f, char* buf, int size);       // 0x4b2950 (FileReadLine)
void  Func_4b2960(FILE* f);                            // 0x4b2960 (FileClose)
int   AddTxdSlot(const char* name);                    // 0x7662c0
bool  LoadTxd(int slot, const char* path);             // 0x7666f0
void  AddTxdRef(int slot);                             // 0x766060
void  PushCurrentTxd();                                // 0x765cd0
void  SetCurrentTxd(int slot);                         // 0x766020
void  PopCurrentTxd();                                 // 0x765ce0
void* RwTextureRead(const char* name, const char* mask); // 0x828300
unsigned HashKeyUpper(const char* s);              // 0x54d090
class CUnk_4b02b2_5d4 { // the effects memory pool at 0xb126fc
public:
    int Func_4b12e0(int size, int align); // 0x4b12e0
};
extern CUnk_4b02b2_5d4 g_b126fc; // 0xb126fc

class FxInfo_c_5d4 { // FxInfo_c (vtable 0x8a4180)
public:
    virtual void Vfunc0(int a0) = 0;
    virtual void Load(FILE* f, int version) = 0; // slot 1
    unsigned short m_type; // +0x4
    unsigned char field_6; // +0x6
};
// the info list of an emitter (+0x2c in FxPrimBP_c)
struct CFxInfoList_5d5 {
    FxInfo_c_5d4* AddFxInfo(int type); // 0x4af040 creates the info of that type
    void Load(FILE* f, int version);     // 0x5d5350
    int m_num;               // +0x0
    FxInfo_c_5d4** m_infos;  // +0x4
    signed char field_8;     // +0x8 first 0x2000 info
    signed char field_9;     // +0x9 first 0x4000/0x8000 info
};
class FxPrimBP_c_5d4 { // FxPrimBP_c (vtable 0x8a4404)
public:
    virtual ~FxPrimBP_c_5d4();
    virtual bool Load(FILE* f, int version, char* textures);
    virtual bool LoadTextures(char* textures, int version);
    bool Func_5d6ba0(FILE* f, int version, char* textures); // 0x5d6ba0 FxPrimBP_c::Load
    char Func_4a8db0(int type); // 0x4a8db0 has an info of that type
    char pad_4[0x1];
    unsigned char field_5; // +0x5
    unsigned char field_6; // +0x6
    unsigned char field_7; // +0x7
    short* field_8;        // +0x8 the 3x4 matrix in 1/32767, 0 when identity
    void* field_c[4];      // +0xc textures
    char pad_1c[0x10];
    CFxInfoList_5d5 field_2c; // +0x2c
    short field_38;        // +0x38
    short field_3a;        // +0x3a
    char field_3c;         // +0x3c
    char field_3d;         // +0x3d
};
class FxEmitterBP_c_5d4 : public FxPrimBP_c_5d4 { // FxEmitterBP_c (vtable 0x8a411c)
public:
    FxEmitterBP_c_5d4(); // 0x4a81e0
    static void* operator new(unsigned int size); // 0x4a8210 from the effects pool
    bool Func_5d7180(FILE* f, int version, char* textures); // 0x5d7180 (slot 1)
    bool Func_5d51c0(char* textures, int version);          // 0x5d51c0 (slot 2)
};
// effect system blueprint (0x24 bytes, built by 0x5d6f00)
struct CFxSystemBP_5d4 {
    CFxSystemBP_5d4(); // 0x4b16f0
    static void* operator new(unsigned int size); // 0x4b1720 from the effects pool
    void SetBoundingSphere_4b1820(float* centre, float radius); // 0x4b1820 bounding sphere
    bool Load(char* name, FILE* f, int version);   // 0x5d4d60
    int field_0;              // +0x0
    int field_4;              // +0x4
    unsigned field_8;         // +0x8 name hash
    float field_c;            // +0xc
    float field_10;           // +0x10
    float field_14;           // +0x14
    short field_18;           // +0x18 (x 256)
    char field_1a;            // +0x1a
    signed char field_1b;     // +0x1b number of prims
    FxPrimBP_c_5d4** field_1c; // +0x1c
    int field_20;             // +0x20
};

// 0x5d4d60
bool CFxSystemBP_5d4::Load(char* name, FILE* f, int version) {
    char textures[8][128];
    char unused[128];
    char hashName[32];
    char line[256];
    float sphere[3];
    char word[32];
    float t;
    int n;
    float radius;
    Func_4b2950(f, line, 256);
    if (version > 100) {
        Func_4b2950(f, line, 256);
        sscanf(line, "%s %s", word, unused);
    }
    Func_4b2950(f, line, 256);
    sscanf(line, "%s %s", word, hashName);
    field_8 = HashKeyUpper(hashName);
    Func_4b2950(f, line, 256);
    sscanf(line, "%s %f", word, &field_c);
    if (version >= 106) {
        Func_4b2950(f, line, 256);
        sscanf(line, "%s %f", word, &field_10);
        Func_4b2950(f, line, 256);
        sscanf(line, "%s %f", word, &field_14);
    } else {
        field_10 = field_14 = 0.0f;
    }
    Func_4b2950(f, line, 256);
    sscanf(line, "%s %d", word, &n);
    field_1a = (char)n;
    Func_4b2950(f, line, 256);
    sscanf(line, "%s %f", word, &t);
    field_18 = (short)(t * 256.0);
    if (version > 103) {
        Func_4b2950(f, line, 256);
        sscanf(line, "%s %f %f %f %f", word, &sphere[0], &sphere[1], &sphere[2], &radius);
        field_20 = 0;
        SetBoundingSphere_4b1820(sphere, radius);
    }
    Func_4b2950(f, line, 256);
    sscanf(line, "%s %d", word, &n);
    field_1b = (signed char)n;
    field_1c = (FxPrimBP_c_5d4**)g_b126fc.Func_4b12e0(field_1b * 4, 4);
    for (int i = 0; i < field_1b; i++) {
        Func_4b2950(f, line, 256);
        sscanf(line, "%s", word);
        if (strcmp(word, "FX_PRIM_EMITTER_DATA:") == 0) {
            field_1c[i] = new FxEmitterBP_c_5d4;
            field_1c[i]->field_3c = 0;
            field_1c[i]->field_3d = 0;
            Func_4b2950(f, line, 256);
            field_1c[i]->Load(f, version, textures[i]);
            field_1c[i]->field_3c = field_1c[i]->Func_4a8db0(0x4020);
            field_1c[i]->field_3d = field_1c[i]->Func_4a8db0(0x4008);
        }
    }
    if (version >= 108) {
        Func_4b2950(f, line, 256);
        sscanf(line, "%s %d", word, &n);
    }
    if (version >= 109) {
        Func_4b2950(f, line, 256);
        sscanf(line, "%s %s", word, unused);
    }
    for (int i = 0; i < field_1b; i++)
        field_1c[i]->LoadTextures(textures[i], version);
    return false; // sic: always false
}

// 0x5d51c0
bool FxEmitterBP_c_5d4::Func_5d51c0(char* textures, int version) {
    char mask[64];
    sprintf(mask, "%sm", textures);
    field_c[0] = RwTextureRead(textures, mask);
    if (!field_c[0])
        field_c[0] = RwTextureRead(textures, 0);
    if (version > 101) {
        for (int i = 1; i < 4; i++) {
            char* name = textures + i * 0x20;
            if (strcmp(name, "NULL") != 0) {
                sprintf(mask, "%sm", name);
                field_c[i] = RwTextureRead(name, mask);
                if (!field_c[i])
                    field_c[i] = RwTextureRead(name, 0);
            }
        }
    }
    return true;
}

// keyword -> info type; the 0x2000+ ones read an extra "%s %d" line from version 0.7 on
static const struct { const char* name; int type; } kFxInfoTypes_5d5[] = {
    {"FX_INFO_EMRATE_DATA:", 0x1001}, {"FX_INFO_EMSIZE_DATA:", 0x1004},
    {"FX_INFO_EMSPEED_DATA:", 0x1008}, {"FX_INFO_EMDIR_DATA:", 0x1010},
    {"FX_INFO_EMANGLE_DATA:", 0x1020}, {"FX_INFO_EMLIFE_DATA:", 0x1040},
    {"FX_INFO_EMPOS_DATA:", 0x1080}, {"FX_INFO_EMWEATHER_DATA:", 0x1100},
    {"FX_INFO_EMROTATION_DATA:", 0x1200}, {"FX_INFO_NOISE_DATA:", 0x2001},
    {"FX_INFO_FORCE_DATA:", 0x2002}, {"FX_INFO_FRICTION_DATA:", 0x2004},
    {"FX_INFO_ATTRACTPT_DATA:", 0x2008}, {"FX_INFO_ATTRACTLINE_DATA:", 0x2010},
    {"FX_INFO_GROUNDCOLLIDE_DATA:", 0x2020}, {"FX_INFO_WIND_DATA:", 0x2040},
    {"FX_INFO_JITTER_DATA:", 0x2080}, {"FX_INFO_ROTSPEED_DATA:", 0x2100},
    {"FX_INFO_FLOAT_DATA:", 0x2200}, {"FX_INFO_UNDERWATER_DATA:", 0x2400},
    {"FX_INFO_COLOUR_DATA:", 0x4001}, {"FX_INFO_SIZE_DATA:", 0x4002},
    {"FX_INFO_SPRITERECT_DATA:", 0x4004}, {"FX_INFO_HEATHAZE_DATA:", 0x4008},
    {"FX_INFO_TRAIL_DATA:", 0x4010}, {"FX_INFO_FLAT_DATA:", 0x4020},
    {"FX_INFO_DIR_DATA:", 0x4040}, {"FX_INFO_ANIMTEX_DATA:", 0x4080},
    {"FX_INFO_COLOURRANGE_DATA:", 0x4100}, {"FX_INFO_SELFLIT_DATA:", 0x4200},
    {"FX_INFO_COLOURBRIGHT_DATA:", 0x4400}, {"FX_INFO_SMOKE_DATA:", 0x8001},
};

// behavioural: the original is an unrolled strcmp chain over the same keywords in this order
// 0x5d5350
void CFxInfoList_5d5::Load(FILE* f, int version) {
    char line[256];
    char word[128];
    Func_4b2950(f, line, 256);
    Func_4b2950(f, line, 256);
    sscanf(line, "%s %d", word, &m_num);
    *(short*)&field_8 = -1;
    m_infos = (FxInfo_c_5d4**)g_b126fc.Func_4b12e0(m_num * 4, 4);
    for (int i = 0; i < m_num; i++) {
        int flag = 1;
        Func_4b2950(f, line, 256);
        sscanf(line, "%s", word);
        for (int k = 0; k < sizeof(kFxInfoTypes_5d5) / sizeof(kFxInfoTypes_5d5[0]); k++) {
            if (strcmp(word, kFxInfoTypes_5d5[k].name) != 0)
                continue;
            int type = kFxInfoTypes_5d5[k].type;
            if (type >= 0x2001 && version >= 0.7) {
                Func_4b2950(f, line, 256);
                sscanf(line, "%s %d", word, &flag);
            }
            m_infos[i] = AddFxInfo(type);
            m_infos[i]->Load(f, version);
            Func_4b2950(f, line, 256);
            break;
        }
        m_infos[i]->field_6 = (unsigned char)flag; // sic: also when no keyword matched
        unsigned short t = m_infos[i]->m_type;
        if (t & 0x1000) {
        } else if (t & 0x2000) {
            if (field_8 == -1)
                field_8 = (signed char)i;
        } else if ((t & 0xc000) && field_9 == -1) {
            field_9 = (signed char)i;
        }
    }
    if (field_9 == -1)
        field_9 = (signed char)m_num;
    if (field_8 == -1)
        field_8 = field_9;
}

// FxInterpInfo*_c (RTTI): key times (x 256) and per-curve values
class FxInterpInfo_c_5d4 {
public:
    virtual void Vfunc0();
    void Func_5d6260(FILE* f); // 0x5d6260 FxInterpInfoFloat_c (slot 1): float values
    void Func_5d6480(FILE* f); // 0x5d6480 FxInterpInfoU255_c (slot 1): values x 256
    void Func_5d66c0(FILE* f); // 0x5d66c0 FxInterpInfo32_c (slot 1): values x 1000
    void Func_5d68e0(FILE* f); // 0x5d68e0 FxInterpInfo255_c (slot 1): values x 128
    signed char field_4;   // +0x4
    signed char m_numKeys; // +0x5
    signed char m_numCurves; // +0x6
    short* m_times;        // +0x8
    void** m_values;       // +0xc
};

// 0x5d6260
void FxInterpInfo_c_5d4::Func_5d6260(FILE* f) {
    char line[256];
    char word[128];
    float v;
    int n;
    for (int c = 0; c < m_numCurves; c++) {
        Func_4b2950(f, line, 256);
        sscanf(line, "%s", word);
        Func_4b2950(f, line, 256);
        sscanf(line, "%s", word);
        Func_4b2950(f, line, 256);
        sscanf(line, "%s %d", word, &n);
        field_4 = (signed char)n;
        Func_4b2950(f, line, 256);
        sscanf(line, "%s %d", word, &n);
        m_numKeys = (signed char)n;
        if (c == 0)
            m_times = (short*)g_b126fc.Func_4b12e0((signed char)n * 2, 2);
        m_values[c] = (void*)g_b126fc.Func_4b12e0(m_numKeys * 4, 4);
        for (int k = 0; k < m_numKeys; k++) {
            Func_4b2950(f, line, 256);
            sscanf(line, "%s", word);
            Func_4b2950(f, line, 256);
            sscanf(line, "%s %f", word, &v);
            m_times[k] = (short)(v * 256.0);
            Func_4b2950(f, line, 256);
            sscanf(line, "%s %f", word, (float*)m_values[c] + k);
        }
    }
}

// 0x5d6480
void FxInterpInfo_c_5d4::Func_5d6480(FILE* f) {
    char line[256];
    char word[128];
    float v;
    int n;
    for (int c = 0; c < m_numCurves; c++) {
        Func_4b2950(f, line, 256);
        sscanf(line, "%s", word);
        Func_4b2950(f, line, 256);
        sscanf(line, "%s", word);
        Func_4b2950(f, line, 256);
        sscanf(line, "%s %d", word, &n);
        field_4 = (signed char)n;
        Func_4b2950(f, line, 256);
        sscanf(line, "%s %d", word, &n);
        m_numKeys = (signed char)n;
        if (c == 0)
            m_times = (short*)g_b126fc.Func_4b12e0((signed char)n * 2, 2);
        m_values[c] = (void*)g_b126fc.Func_4b12e0(m_numKeys * 2, 2);
        for (int k = 0; k < m_numKeys; k++) {
            Func_4b2950(f, line, 256);
            sscanf(line, "%s", word);
            Func_4b2950(f, line, 256);
            sscanf(line, "%s %f", word, &v);
            m_times[k] = (short)(v * 256.0);
            Func_4b2950(f, line, 256);
            sscanf(line, "%s %f", word, &v);
            ((short*)m_values[c])[k] = (short)(v * 256.0);
        }
    }
}

// 0x5d66c0
void FxInterpInfo_c_5d4::Func_5d66c0(FILE* f) {
    char line[256];
    char word[128];
    float v;
    int n;
    for (int c = 0; c < m_numCurves; c++) {
        Func_4b2950(f, line, 256);
        sscanf(line, "%s", word);
        Func_4b2950(f, line, 256);
        sscanf(line, "%s", word);
        Func_4b2950(f, line, 256);
        sscanf(line, "%s %d", word, &n);
        field_4 = (signed char)n;
        Func_4b2950(f, line, 256);
        sscanf(line, "%s %d", word, &n);
        m_numKeys = (signed char)n;
        if (c == 0)
            m_times = (short*)g_b126fc.Func_4b12e0((signed char)n * 2, 2);
        m_values[c] = (void*)g_b126fc.Func_4b12e0(m_numKeys * 2, 2);
        for (int k = 0; k < m_numKeys; k++) {
            Func_4b2950(f, line, 256);
            sscanf(line, "%s", word);
            Func_4b2950(f, line, 256);
            sscanf(line, "%s %f", word, &v);
            m_times[k] = (short)(v * 256.0);
            Func_4b2950(f, line, 256);
            sscanf(line, "%s %f", word, &v);
            ((unsigned short*)m_values[c])[k] = (unsigned short)(v * 1000.0);
        }
    }
}

// 0x5d68e0
void FxInterpInfo_c_5d4::Func_5d68e0(FILE* f) {
    char line[256];
    char word[128];
    float v;
    int n;
    for (int c = 0; c < m_numCurves; c++) {
        Func_4b2950(f, line, 256);
        sscanf(line, "%s", word);
        Func_4b2950(f, line, 256);
        sscanf(line, "%s", word);
        Func_4b2950(f, line, 256);
        sscanf(line, "%s %d", word, &n);
        field_4 = (signed char)n;
        Func_4b2950(f, line, 256);
        sscanf(line, "%s %d", word, &n);
        m_numKeys = (signed char)n;
        if (c == 0)
            m_times = (short*)g_b126fc.Func_4b12e0((signed char)n * 2, 2);
        m_values[c] = (void*)g_b126fc.Func_4b12e0(m_numKeys * 2, 2);
        for (int k = 0; k < m_numKeys; k++) {
            Func_4b2950(f, line, 256);
            sscanf(line, "%s", word);
            Func_4b2950(f, line, 256);
            sscanf(line, "%s %f", word, &v);
            m_times[k] = (short)(v * 256.0);
            Func_4b2950(f, line, 256);
            sscanf(line, "%s %f", word, &v);
            ((unsigned short*)m_values[c])[k] = (unsigned short)(v * 128.0);
        }
    }
}

// 0x5d6ba0
bool FxPrimBP_c_5d4::Func_5d6ba0(FILE* f, int version, char* textures) {
    char line[256];
    char word[128];
    float m[12];
    int n;
    Func_4b2950(f, line, 256);
    sscanf(line, "%s", word);
    Func_4b2950(f, line, 256);
    sscanf(line, "%s %s", word, word);
    Func_4b2950(f, line, 256);
    sscanf(line, "%s %f %f %f %f %f %f %f %f %f %f %f %f", word, &m[0], &m[1], &m[2], &m[3], &m[4],
           &m[5], &m[6], &m[7], &m[8], &m[9], &m[10], &m[11]);
    if (m[0] == 1.0 && m[1] == 0.0 && m[2] == 0.0 && m[3] == 0.0 && m[4] == 1.0 && m[5] == 0.0 &&
        m[6] == 0.0 && m[7] == 0.0 && m[8] == 1.0 && m[9] == 0.0 && m[10] == 0.0 && m[11] == 0.0) {
        field_8 = 0;
    } else {
        field_8 = (short*)g_b126fc.Func_4b12e0(0x18, 2);
        float* p = m;
        for (int i = 0; i < 12; i++)
            field_8[i] = (short)(int)(*p++ * 32767.0);
    }
    Func_4b2950(f, line, 256);
    sscanf(line, "%s %s", word, textures);
    if (version > 101) {
        Func_4b2950(f, line, 256);
        sscanf(line, "%s %s", word, textures + 0x20);
        Func_4b2950(f, line, 256);
        sscanf(line, "%s %s", word, textures + 0x40);
        Func_4b2950(f, line, 256);
        sscanf(line, "%s %s", word, textures + 0x60);
    }
    Func_4b2950(f, line, 256);
    sscanf(line, "%s %d", word, &n);
    field_7 = (unsigned char)n;
    Func_4b2950(f, line, 256);
    sscanf(line, "%s %d", word, &n);
    field_5 = (unsigned char)n;
    Func_4b2950(f, line, 256);
    sscanf(line, "%s %d", word, &n);
    field_6 = (unsigned char)n;
    field_2c.Load(f, version);
    return true;
}

// the effects manager (0x5d6f00's this: +0 the system blueprint list, +0x28 the txd slot, +0xac)
struct CFxListNode_5d4;
struct CFxSysList_5d4 {
    void AddToFront(CFxSystemBP_5d4* node); // 0x4b0300
};
struct CFxMemPool_5d4 {
    void Optimise_4b1310(); // 0x4b1310
};
struct CFxManager_5d6 {
    bool LoadFxProject_5d6f00(char* name); // 0x5d6f00 loads an .fxp effects project and its txd
    CFxSystemBP_5d4* Func_5d6b00(char* name, FILE* f); // 0x5d6b00 reads one system blueprint, adds it to m_systems
    CFxSysList_5d4 m_systems; // +0x0
    char pad_1[0x27];
    int m_txdSlot;            // +0x28
    char pad_2c[0x80];
    CFxMemPool_5d4 field_ac;  // +0xac
};

// 0x5d6b00
CFxSystemBP_5d4* CFxManager_5d6::Func_5d6b00(char* name, FILE* f) {
    char line[256];
    int version;
    Func_4b2950(f, line, 256);
    sscanf(line, "%d", &version);
    CFxSystemBP_5d4* bp = new CFxSystemBP_5d4;
    bp->Load(name, f, version);
    m_systems.AddToFront(bp);
    return bp;
}

// 0x5d6f00
bool CFxManager_5d6::LoadFxProject_5d6f00(char* name) {
    char line2[256];
    char line[256];
    char word[128];
    char txd[128];
    int version;
    strcpy(txd, name);
    strcpy(&txd[strlen(txd) - 4], "PC.txd");
    m_txdSlot = AddTxdSlot("fx");
    LoadTxd(m_txdSlot, txd);
    AddTxdRef(m_txdSlot);
    PushCurrentTxd();
    SetCurrentTxd(m_txdSlot);
    FILE* f = Func_4b2940(name, "r");
    if ((int)f <= 0)
        return false;
    Func_4b2950(f, line, 256);
    sscanf(line, "%s", word);
    Func_4b2950(f, line, 256);
    Func_4b2950(f, line, 256);
    sscanf(line, "%s", word);
    while (strcmp(word, "FX_SYSTEM_DATA:") == 0) {
        Func_4b2950(f, line2, 256);
        sscanf(line2, "%d", &version);
        CFxSystemBP_5d4* bp = new CFxSystemBP_5d4;
        bp->Load(name, f, version);
        m_systems.AddToFront(bp);
        Func_4b2950(f, line, 256);
        Func_4b2950(f, line, 256);
        sscanf(line, "%s", word);
    }
    Func_4b2960(f);
    PopCurrentTxd();
    field_ac.Optimise_4b1310();
    return true;
}

// 0x5d7180
bool FxEmitterBP_c_5d4::Func_5d7180(FILE* f, int version, char* textures) {
    char line[256];
    char word[128];
    float v;
    Func_5d6ba0(f, version, textures);
    Func_4b2950(f, line, 256);
    sscanf(line, "%s %f", word, &v);
    field_38 = (short)(v * 64.0);
    Func_4b2950(f, line, 256);
    sscanf(line, "%s %f", word, &v);
    field_3a = (short)(v * 64.0);
    return true;
}



// Field offsets follow the original object layout.
class CBulkView_5d4090 {
public:
    unsigned int Func_5d4430(unsigned int param_2);
};

// 0x5d4430
unsigned int CBulkView_5d4090::Func_5d4430(unsigned int param_2) {
    unsigned short *param_1 = (unsigned short *)this;
    *(unsigned int *)(param_1 + 2) = param_2;
    *param_1 = 0;
    *(unsigned char *)(param_1 + 0xe) = 0;
    *(unsigned int *)(param_1 + 10) = 0;
    *(unsigned int *)(param_1 + 0xc) = 0;
    *(unsigned int *)(param_1 + 4) = 8;
    *(unsigned int *)(param_1 + 6) = 0xffffffff;
    *(unsigned int *)(param_1 + 8) = 0xffffffff;
    return 1;
}
