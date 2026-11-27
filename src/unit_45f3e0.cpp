#include "VehPool.h"
#include "PedPool.h"
#include "Ped.h"
#include <math.h>
#include <string.h>
#include <stdio.h>
#include "Unk_4437ab.h"

// Unit 0x45f3e0-0x464ef0 (split from unit_44ac20.cpp; start: medium objmap boundary).
extern char g_abaa48; // 0xabaa48
extern int g_9f7210[]; // 0x9f7210
extern int g_9f7058[]; // 0x9f7058
extern int gAnimAssocGroups; // 0xbc612c
extern char g_914ac4; // 0x914ac4

class CUnk_45f3e0 { // placeholder: class unknown (row 0x45f3e0)
public:
    void Func_460120(CUnk_45f3e0*, float); // 0x460120
    void Func_460840(CUnk_45f3e0* p0, float a1);
    void Func_4607e0(CUnk_45f3e0* p0, float a1);
    char pad_0[0x34];
    float field_34; // +0x34
    float field_38; // +0x38
    char pad_3c[0x810];
    float field_84c; // +0x84c
    char pad_850[0x174];
    float field_9c4; // +0x9c4
    float field_9c8; // +0x9c8
};

// 0x45f570
void CUnk_4437ab::Func_45f570(float a0) { field_70 = a0; }

// 0x45f590
void CUnk_4437ab::Func_45f590(float a0) { field_74 = a0; }

// 0x45f5d0
void CUnk_4437ab::Func_45f5d0(float a0) { field_18 = a0; }

// 0x45f5e0
void CUnk_4437ab::Func_45f5e0(float a0) { field_24 = a0; }

// 0x45f640
int Func_45f640(int a0) { return gAnimAssocGroups + (a0 + a0 * 4) * 4; }

// 0x45f690
unsigned char GetAnimAssociationFlag(int index) {
    unsigned char* associations = *(unsigned char**)(gAnimAssocGroups + index * 0x14);
    if (!associations)
        return 0;
    return associations[0x10];
}


// 0x45f6b0
void Func_45f6b0() { g_914ac4 = 0; }

// 0x45f6c0
void Func_45f6c0() { g_914ac4 = 1; }

struct CReplayRec_462 {
    void StoreVehicle(char* v, int index);    // 0x45fdc0
    void StoreAutomobile(char* v, int index); // 0x4605c0
    void Func_4607b0(char* v, int index); // 0x4607b0
    void Func_460810(char* v, int index); // 0x460810
    void StoreTrain(char* v, int index);      // 0x461360
};
struct CCompressedMatrix_45f { void CompressFromFullMatrix(const void* m); }; // 0x5b1d30
extern char g_bfc060; // 0xbfc060
char* FindPlayerVehicle_560da0(int player, bool remote); // 0x560da0
static float Clamp4_45f(float v) {
    if (4.0 < v)
        return 4.0f;
    if (-4.0 > v)
        return -4.0f;
    return v;
}
struct CAnimBlendAssoc_45f; // fields used by offset: +0xe group, +0x18 blend delta, +0x20 time, +0x24 speed, +0x2c anim id
char* RpAnimBlendClumpGetMainAssociation(void* clump, char** second, float* blend); // 0x4e0820
char* RpAnimBlendClumpGetMainPartialAssociation(void* clump);                     // 0x4e08b0
static char PackClamped_45f(float v, float max, double scale) {
    float r = v <= max ? v : max;
    if (!(0.0 <= r))
        r = 0.0f;
    return (char)(int)(r * scale);
}
// the ped's main, second and partial animations (id, time, speed, group; blend of the second)
// 0x45f6d0
void StorePedAnimation_45f6d0(char* ped, char* out) {
    char* second;
    float blend;
    char* a = RpAnimBlendClumpGetMainAssociation(*(void**)(ped + 0x18), &second, &blend);
    if (!a) {
        *(int*)out = 0x55000003;
        out[4] = 0;
    } else {
        *(short*)out = *(short*)(a + 0x2c);
        out[2] = PackClamped_45f(*(float*)(a + 0x20), 4.0f, 63.75);
        out[3] = PackClamped_45f(*(float*)(a + 0x24), 3.0f, 85.0);
        out[4] = a[0xe];
    }
    if (!second) {
        *(int*)(out + 6) = 0;
        *(short*)(out + 10) = 0;
    } else {
        *(short*)(out + 6) = *(short*)(second + 0x2c);
        out[8] = PackClamped_45f(*(float*)(second + 0x20), 4.0f, 63.75);
        out[9] = PackClamped_45f(*(float*)(second + 0x24), 3.0f, 85.0);
        out[10] = PackClamped_45f(blend, 2.0f, 127.5);
        out[0xb] = second[0xe];
    }
    char* p = RpAnimBlendClumpGetMainPartialAssociation(*(void**)(ped + 0x18));
    if (p && *(short*)(p + 0x2c) >= 0) {
        *(short*)(out + 0xc) = *(short*)(p + 0x2c);
        out[0xe] = PackClamped_45f(*(float*)(p + 0x20), 4.0f, 63.75);
        out[0xf] = PackClamped_45f(*(float*)(p + 0x24), 3.0f, 85.0);
        out[0x10] = PackClamped_45f(*(float*)(p + 0x18), 2.0f, 127.5);
        out[0x11] = p[0xe];
        return;
    }
    *(short*)(out + 0x10) = 0;
    *(int*)(out + 0xc) = 0;
}

// the common part of a vehicle record: index, compressed matrix, health, two control values, move speed,
// model, colours, flags, steering / wheel values, doors (type 0 only), vehicle type
// 0x45fdc0
void CReplayRec_462::StoreVehicle(char* v, int index) {
    char* b = (char*)this;
    b[1] = (char)index;
    ((CCompressedMatrix_45f*)(b + 4))->CompressFromFullMatrix(*(void**)(v + 0x14));
    float h = *(float*)(v + 0x4c0);
    if (h > 1000.0)
        h = 1000.0f;
    b[2] = (char)(int)(h * 0.25);
    b[3] = (char)(int)(*(float*)(v + 0x49c) * 100.0);
    *(int*)(b + 0x1c) = *(int*)(v + 0x590) == 0 ? *(int*)(v + 0x5b4) : 0;
    b[0x20] = (char)(int)(Clamp4_45f(*(float*)(v + 0x44)) * 8000.0);
    b[0x21] = (char)(int)(Clamp4_45f(*(float*)(v + 0x48)) * 8000.0);
    b[0x22] = (char)(int)(Clamp4_45f(*(float*)(v + 0x4c)) * 8000.0);
    *(short*)(b + 0x1a) = *(short*)(v + 0x22);
    b[0x2d] = v[0x434];
    b[0x2e] = v[0x435];
    unsigned f = *(unsigned*)(v + 0x1c);
    b[0x2f] ^= ((char)(f >> 7) * 2 ^ b[0x2f]) & 2;
    b[0x2f] ^= ((char)(f >> 30) * 4 ^ b[0x2f]) & 4;
    b[0x2f] ^= ((char)(f >> 31) * 8 ^ b[0x2f]) & 8;
    if (v == FindPlayerVehicle_560da0(-1, false) && g_bfc060)
        b[0x2f] &= 0xfd;
    if (*(short*)(v + 0x22) == 0x1b0)
        b[0x23] = (char)(int)(*(float*)(v + 0x94c) * 40.764328002929688);
    else
        b[0x23] = (char)(int)(*(float*)(v + 0x494) * 50.0);
    if (*(int*)(v + 0x590) == 0) {
        for (int k = 0; k < 4; k++) {
            b[0x24 + k] = (char)(int)(*(float*)(v + 0x7d4 + k * 4) * 50.0);
            b[0x28 + k] = (char)(int)(*(float*)(v + 0x828 + k * 4) * 40.764328002929688);
        }
        b[0x18] = (char)(int)(*(float*)(v + 0x5f4) * 20.222929000854492);
        b[0x19] = (char)(int)(20.222929000854492 * *(float*)(v + 0x60c));
        b[0x2c] = 0;
        if (v[0x5a9] == 4) b[0x2c] = 1;
        if (v[0x5aa] == 4) b[0x2c] |= 2;
        if (v[0x5ab] == 4) b[0x2c] |= 4;
        if (v[0x5ac] == 4) b[0x2c] |= 8;
        if (v[0x5ad] == 4) b[0x2c] |= 0x10;
        if (v[0x5ae] == 4) b[0x2c] |= 0x20;
    }
    b[0x2f] ^= ((char)(*(unsigned*)(v + 0x40) >> 29) ^ b[0x2f]) & 1;
    b[0x30] = v[0x594];
}

// 0x4605c0
void CReplayRec_462::StoreAutomobile(char* v, int index) {
    ((char*)this)[0] = 1;
    StoreVehicle(v, index);
}


// 0x4605d0
int CUnk_4437ab::Func_4605d0(int a0, float a1) { return Func_460120(a0, a1); }

extern unsigned short g_ababf0_460; // 0xababf0 blink counter
extern int gScreenW, gScreenH; // 0xca3db0, 0xca3db4
void FontSetScale(float w, float h); // 0x736c00
void Font_736ef0(int a);             // 0x736ef0
void Font_736e90(int a, int b);      // 0x736e90
void Font_736d80(float a);           // 0x736d80
void Font_736e80(int a);             // 0x736e80
struct CRGBA_72f340 { unsigned char r, g, b, a; CRGBA_72f340(unsigned char r, unsigned char g, unsigned char b, unsigned char a); }; // 0x72f340
void FontSetColor(CRGBA_72f340 c);   // 0x736ca0
void Font_736d30(int a);             // 0x736d30
void PrintString(float x, float y, const unsigned short* s); // 0x738180
struct CText_460 { const unsigned short* Get(const char* key); }; // 0x6cda20
extern CText_460 gText; // 0x949960
// the blinking "REPLAY" text while a replay plays
// 0x4607e0
void CUnk_45f3e0::Func_4607e0(CUnk_45f3e0* p0, float a1) { Func_460120(p0, a1); p0->field_9c8 = field_38; p0->field_9c4 = field_34; }

// 0x4607b0
void CReplayRec_462::Func_4607b0(char* v, int index) {
    ((char*)this)[0] = 0x11;
    StoreVehicle(v, index);
    *(float*)((char*)this + 0x38) = *(float*)(v + 0x9c8);
    *(float*)((char*)this + 0x34) = *(float*)(v + 0x9c4);
}


// 0x460810
void CReplayRec_462::Func_460810(char* v, int index) {
    ((char*)this)[0] = 0x10;
    StoreVehicle(v, index);
    *(float*)((char*)this + 0x34) = *(float*)(v + 0x84c);
}


// 0x460840
void CUnk_45f3e0::Func_460840(CUnk_45f3e0* p0, float a1) { Func_460120(p0, a1); p0->field_84c = field_34; }

// 0x460870
void DisplayReplayText() {
    if (!g_abaa48)
        return;
    g_ababf0_460 = g_ababf0_460 + 1;
    if (!(g_ababf0_460 & 0x20))
        return;
    FontSetScale((float)((float)gScreenW / 640.0 * 1.5), (float)((float)gScreenH / 448.0 * 1.5));
    Font_736ef0(1);
    Font_736e90(0, 0);
    Font_736d80((float)(gScreenW - 20));
    Font_736e80(1);
    FontSetColor(CRGBA_72f340(0xff, 0xff, 200, 200));
    Font_736d30(1);
    if (g_abaa48 == 1)
        PrintString((float)(gScreenW / 10), (float)(gScreenH / 15), gText.Get("REPLAY"));
}

// 0x460aa0
char Func_460aa0() { return g_abaa48 != 1; }

// 0x460ab0
int Func_460ab0(int a0) { return g_9f7210[a0]; }

// 0x460ac0
int Func_460ac0(int a0) { return g_9f7058[a0]; }

// 0x460ad0
bool Func_460ad0(int a0) { return g_9f7210[a0] >= 0; }

// 0x460af0
bool Func_460af0(int a0) { return g_9f7058[a0] >= 0; }
struct CPool_462 {
    char* objects;
    signed char* flags;
    int size;
};
extern CPool_462* gPedPool;     // 0xc018a8
extern CPool_462* gVehiclePool; // 0xc018ac
extern int  g_9f7534_462;   // 0x9f7534
extern int  g_9f7528_462;   // 0x9f7528
extern int  g_9f752c_462;   // 0x9f752c
extern char g_9f7530_462;   // 0x9f7530
extern char g_abaa48;   // 0xabaa48
extern int  g_9f74c0_462[7]; // 0x9f74c0 (+0, +4, +0xc .. +0x18)
extern int  g_9f7544_462;   // 0x9f7544
extern char g_9f753c_462;   // 0x9f753c
extern char* g_9f7538_462;  // 0x9f7538
extern char g_9f7540_462;   // 0x9f7540
extern char g_9f7548_462[]; // 0x9f7548
extern char g_9f74ad_462;   // 0x9f74ad
extern char g_9f7047_462;   // 0x9f7047
extern int  g_9f749c_462;   // 0x9f749c
extern char g_914ac4;   // 0x914ac4
// a record of type 0x13: 0x70 bytes of the source copied to +4, then two floats (+0x70, +0x74) as shorts
// 0x460db0
void MakeRecord13_460db0(const int* src, char* out) {
    out[0] = 0x13;
    for (int i = 0; i < 10; i++)
        ((int*)(out + 4))[i] = src[i];
    for (int i = 0; i < 0x12; i++)
        ((int*)(out + 0x2c))[i] = src[10 + i];
    *(short*)(out + 0x74) = (short)*(const float*)(src + 0x1c);
    *(short*)(out + 0x76) = (short)*(const float*)(src + 0x1d);
}

char* FindPlayerPed(int player); // 0x560ee0
void StorePedAnimation_45f6d0(char* ped, char* out); // 0x45f6d0
// a ped record (4): index, heading, its vehicle's pool index + 1 (when in one), animation (0x45f6d0 at
// +4), compressed matrix +0x18, two shorts, health and flags
// 0x460f70
int CVehPool::GetIndex(const char* vehicle) { return (vehicle - objects) / 0xa18; }

// 0x460f90
int CPedPool::GetIndex(const char* ped) { return (ped - objects) / 0x7c4; }


// 0x460fb0
void RecordPed_460fb0(char* p, int index) {
    char* b = g_9f7538_462 + g_9f7534_462;
    b[1] = (char)index;
    b[0] = 4;
    b[2] = (char)(int)(*(float*)(p + 0x558) * 40.764328002929688);
    ((CCompressedMatrix_45f*)(b + 0x18))->CompressFromFullMatrix(*(void**)(p + 0x14));
    *(short*)(b + 0x2e) = *(short*)(p + 0x4d4);
    b[0x30] = (char)(int)(*(float*)(p + 0x12c) * 100.0);
    unsigned f = *(unsigned*)(p + 0x1c);
    b[0x31] ^= ((char)(f >> 7) ^ b[0x31]) & 1;
    b[0x31] ^= ((char)(f >> 30) * 2 ^ b[0x31]) & 2;
    b[0x31] ^= ((char)(f >> 31) * 4 ^ b[0x31]) & 4;
    if (p == FindPlayerPed(-1) && g_bfc060)
        b[0x31] &= 0xfe;
    char* v = *(char**)(p + 0x58c);
    if ((*(unsigned*)(p + 0x46c) & 0x100) && v) {
        int i = (int)(v - gVehiclePool->objects) / 0xa18;
        b[3] = (char)(((unsigned char)gVehiclePool->flags[i] + (i << 8)) >> 8) + 1;
    } else
        b[3] = 0;
    *(short*)(b + 0x2c) = *(short*)(p + 0x740);
    StorePedAnimation_45f6d0(p, b + 4);
    g_9f7534_462 += 0x34;
}

// a train's replay record: the vehicle record (type 0x12), its +0x5a4..+0x5ac floats, +0x5c0 byte, and
// the pool index + 1 (0 = none) of the carriages at +0x5d0 / +0x5d4 (0xa18 per vehicle)
// 0x461360
void CReplayRec_462::StoreTrain(char* v, int index) {
    char* rec = (char*)this;
    rec[0] = 0x12;
    StoreVehicle(v, index);
    *(float*)(rec + 0x34) = *(float*)(v + 0x5a4);
    *(float*)(rec + 0x38) = *(float*)(v + 0x5a8);
    *(float*)(rec + 0x3c) = *(float*)(v + 0x5ac);
    rec[0x48] = v[0x5c0];
    *(int*)(rec + 0x40) = 0;
    *(int*)(rec + 0x44) = 0;
    if (*(char**)(v + 0x5d0))
        *(int*)(rec + 0x40) = (*(char**)(v + 0x5d0) - (char*)gVehiclePool->objects) / 0xa18 + 1;
    if (*(char**)(v + 0x5d4))
        *(int*)(rec + 0x44) = (*(char**)(v + 0x5d4) - (char*)gVehiclePool->objects) / 0xa18 + 1;
}

// a replay buffer was started: every ped's flag 0x2000 (+0x470) and every vehicle's flag 4 (+0x42b) cleared
// 0x4619f0
void Func_4619f0() {
    CPool_462* peds = gPedPool;
    for (int i = peds->size; i;) {
        i--;
        if (!(peds->flags[i] & 0x80)) {
            char* p = peds->objects + i * 0x7c4;
            if (p)
                *(unsigned*)(p + 0x470) &= ~0x2000u;
        }
    }
    CPool_462* vehicles = gVehiclePool;
    for (int i = vehicles->size; i;) {
        i--;
        if (!(vehicles->flags[i] & 0x80)) {
            char* v = vehicles->objects + i * 0xa18;
            if (v)
                v[0x42b] &= ~4;
        }
    }
}

// cutscene / replay-ish state reset; clears a ped flag (0x2000 at +0x470) and a vehicle flag (4 at +0x42b)
// 0x462c70
void Func_462c70() {
    CPool_462* peds = gPedPool;
    g_9f7534_462 = 0;
    g_9f7528_462 = 0;
    g_9f752c_462 = 0;
    g_9f7530_462 = 0;
    g_abaa48 = 0;
    g_9f74c0_462[6] = g_9f74c0_462[5] = g_9f74c0_462[4] = g_9f74c0_462[3] = 0;
    g_9f74c0_462[1] = g_9f74c0_462[0] = 0;
    g_9f7544_462 = 0;
    g_9f753c_462 = 0;
    g_9f7538_462 = g_9f7548_462;
    g_9f7540_462 = 2;
    g_9f7548_462[0] = 0;
    g_9f74ad_462 = 0;
    g_9f7047_462 = 0;
    g_9f749c_462 = 0;
    g_914ac4 = 1;
    for (int i = peds->size; i;) {
        i--;
        if (!(peds->flags[i] & 0x80) && peds->objects + i * 0x7c4)
            *(unsigned*)(peds->objects + i * 0x7c4 + 0x470) &= ~0x2000u;
    }
    CPool_462* vehs = gVehiclePool;
    for (int i = vehs->size; i;) {
        i--;
        if (!(vehs->flags[i] & 0x80) && vehs->objects + i * 0xa18)
            *(vehs->objects + i * 0xa18 + 0x42b) &= ~4;
    }
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_914abc; // 0x914abc
extern char g_bd6f3e, g_c33994, g_c0fd39, g_c0fd3a; // 0xbd6f3e, 0xc33994, 0xc0fd39, 0xc0fd3a
extern int  g_9e22a4;            // 0x9e22a4
extern char g_abaa48;       // 0xabaa48: 0 recording, 1 playback
extern unsigned gTimeInMs_464d;       // 0xc0fd74
extern unsigned gLastRecord_9f7504;   // 0x9f7504
extern char g_ccef37, g_914ac4; // 0xccef37, 0x914ac4 (debug replay keys)
char* GetPad(int i);             // 0x550530
struct CControllerConfig_464d { char GetIsKeyboardKeyJustDown(int key); }; // 0x53c6a0 (name ours)
extern CControllerConfig_464d gControls; // 0xbfd4e0
void Func_464d40();     // 0x464d40 playback step
void RecordThisFrame_462de0(); // 0x462de0
void Func_464970(int a, float b, float c, float d, int e); // 0x464970
void Func_4609b0();     // 0x4609b0
void Func_464c20();     // 0x464c20 (loads replay.rep)
void Func_463900();     // 0x463900 finish playback
void Func_462c70();     // 0x462c70
CVector* FindPlayerCoors_560ce0(CVector* out, int player); // 0x560ce0
extern char gReplayBufferState_9f7540[8]; // 0x9f7540: 1 full, 2 current
struct CMatrixCopy_462 { void CopyFrom(const void* m); };  // 0x5b1230 (rows of a CMatrix)
extern char gCamMatrix_bfcdbc[];       // 0xbfcdbc
extern float g_d0d07c, gInterp;  // 0xd0d07c, 0xd0d05c
extern char gPlayers[][0x190]; // 0xc100d0 (+0xb0 checked)
extern unsigned char gPlayerIndex; // 0xc100bc
extern char gClockHours, gClockMinutes;   // 0xbfd4c7, 0xbfd4c6
extern short gOldWeather, gNewWeather;  // 0xd0d070, 0xd0d06c (the record keeps the low bytes)
extern unsigned gTimeInMs_462;            // 0xc0fd74
extern char gRecords16[16][0x2c];  // 0xce9510 (+0x18: active)
extern int  g_bfc4a4_462;                 // 0xbfc4a4
extern float g_bfc574;                // 0xbfc574
extern char g_ce94e9, g_ce94ea;   // 0xce94e9, 0xce94ea
extern int gCurrArea;                 // 0xbffbe4 (the record keeps the low byte)
void Func_4619f0();                       // 0x4619f0 (below)
// the vehicle's virtual at vtable +0xbc (returns a vector; class layout of the slot not declared yet)
static CVector* CallVfunc_bc_462(char* v) { return ((CVector* (__thiscall*)(char*))(*(void***)v)[0xbc / 4])(v); }
void RecordPed_460fb0(char* ped, int index); // 0x460fb0
// one replay frame: switches to the next 100000-byte buffer when this frame would not fit, then writes
// the camera / player (5), two state records (6, 7), the time (9), every vehicle by type, every ped (3
// once, 0x13 for its weapon data, then 0x460fb0), the active 0xce9510 records (10), the clock (0xc) and
// the end (8, 0)
// 0x462de0
void RecordThisFrame_462de0() {
    CPool_462* vehs = gVehiclePool;
    CPool_462* peds = gPedPool;
    int size = 0x78;
    for (int i = 0; i < vehs->size; i++) {
        char* v = vehs->objects + i * 0xa18;
        if ((vehs->flags[i] & 0x80) || !v || !*(int*)(v + 0x18))
            continue;
        switch (*(int*)(v + 0x594)) {
        case 0: case 1: case 2: case 5: case 0xb: size += 0x34; break;
        case 3: case 9: case 10: size += 0x38; break;
        case 4: size += 0x3c; break;
        case 6: size += 0x4c; break;
        }
    }
    for (int i = 0; i < peds->size; i++) {
        char* p = peds->objects + i * 0x7c4;
        if ((peds->flags[i] & 0x80) || !p || !*(int*)(p + 0x18))
            continue;
        if (!(*(unsigned*)(p + 0x470) & 0x2000)) {
            size += 8;
            if (((CPed*)p)->IsPlayer())
                size += 0x78;
        }
        size += 0x34;
    }
    for (int i = 0; i < 16; i++)
        if (gRecords16[i][0x18])
            size += 0x1c;
    if ((unsigned)(g_9f7534_462 + 0x14 + size) > 100000) {
        g_9f7538_462[g_9f7534_462] = 0;
        gReplayBufferState_9f7540[(unsigned char)g_9f753c_462] = 1;
        g_9f753c_462 = (char)(((unsigned char)g_9f753c_462 + 1) % 8);
        gReplayBufferState_9f7540[(unsigned char)g_9f753c_462] = 2;
        g_9f7538_462 = g_9f7548_462 + (unsigned char)g_9f753c_462 * 100000;
        g_9f7534_462 = 0;
        g_9f7538_462[0] = 0;
        Func_4619f0();
    }
    char* r = g_9f7538_462 + g_9f7534_462;
    r[0] = 5;
    ((CMatrixCopy_462*)(r + 4))->CopyFrom(gCamMatrix_bfcdbc);
    CVector t;
    *(float*)(r + 0x4c) = FindPlayerCoors_560ce0(&t, -1)->x;
    *(float*)(r + 0x50) = FindPlayerCoors_560ce0(&t, -1)->y;
    *(float*)(r + 0x54) = FindPlayerCoors_560ce0(&t, -1)->z;
    *(float*)(r + 0x58) = g_d0d07c;
    r[1] = *(int*)(gPlayers[gPlayerIndex] + 0xb0) != 0;
    g_9f7534_462 += 0x5c;
    r = g_9f7538_462 + g_9f7534_462;
    r[0] = 6;
    r[1] = gClockHours;
    r[2] = gClockMinutes;
    g_9f7534_462 += 4;
    r = g_9f7538_462 + g_9f7534_462;
    r[0] = 7;
    r[1] = (char)gOldWeather;
    r[2] = (char)gNewWeather;
    *(float*)(r + 4) = gInterp;
    g_9f7534_462 += 8;
    g_9f7538_462[g_9f7534_462] = 9;
    *(unsigned*)(g_9f7538_462 + g_9f7534_462 + 4) = gTimeInMs_462;
    g_9f7534_462 += 8;
    for (int i = 0; i < vehs->size; i++) {
        char* v = vehs->objects + i * 0xa18;
        if ((vehs->flags[i] & 0x80) || !v || !*(int*)(v + 0x18))
            continue;
        CReplayRec_462* rec = (CReplayRec_462*)(g_9f7538_462 + g_9f7534_462);
        char* b = (char*)rec;
        switch (*(int*)(v + 0x594)) {
        case 0: case 1: case 2: case 5: case 0xb:
            b[0] = 1;
            rec->StoreVehicle(v, i);
            g_9f7534_462 += 0x34;
            break;
        case 3:
            b[0] = 0x10;
            rec->StoreVehicle(v, i);
            *(float*)(b + 0x34) = *(float*)(v + 0x84c);
            g_9f7534_462 += 0x38;
            break;
        case 4:
            b[0] = 0x11;
            rec->StoreVehicle(v, i);
            *(float*)(b + 0x38) = *(float*)(v + 0x9c8);
            *(float*)(b + 0x34) = *(float*)(v + 0x9c4);
            g_9f7534_462 += 0x3c;
            break;
        case 6:
            rec->StoreTrain(v, i);
            g_9f7534_462 += 0x4c;
            break;
        case 9:
        case 10:
            b[0] = *(int*)(v + 0x594) == 9 ? 2 : 0xf;
            rec->StoreVehicle(v, i);
            b[0x34] = (char)(int)(CallVfunc_bc_462(v)->z * 50.0);
            b[0x35] = (char)(int)(CallVfunc_bc_462(v)->y * 50.0);
            g_9f7534_462 += 0x38;
            break;
        }
    }
    for (int i = 0; i < peds->size; i++) {
        char* p = peds->objects + i * 0x7c4;
        if ((peds->flags[i] & 0x80) || !p || !*(int*)(p + 0x18))
            continue;
        if (!(*(unsigned*)(p + 0x470) & 0x2000)) {
            char* b = g_9f7538_462 + g_9f7534_462;
            b[0] = 3;
            b[1] = (char)i;
            *(short*)(b + 2) = *(short*)(p + 0x22);
            if ((unsigned short)(*(short*)(p + 0x22) - 0x122) <= 10)
                *(short*)(b + 2) = 7;
            b[4] = p[0x598];
            g_9f7534_462 += 8;
            if (((CPed*)p)->IsPlayer()) {
                MakeRecord13_460db0(*(const int**)(*(char**)(p + 0x480) + 4), g_9f7538_462 + g_9f7534_462);
                g_9f7534_462 += 0x78;
            }
            *(unsigned*)(p + 0x470) |= 0x2000;
        }
        RecordPed_460fb0(p, i);
    }
    for (int i = 0; i < 16; i++) {
        char* s = gRecords16[i];
        if (!s[0x18])
            continue;
        char* b = g_9f7538_462 + g_9f7534_462;
        b[0] = 10;
        b[3] = (char)i;
        for (int k = 0; k < 6; k++)
            ((float*)(b + 4))[k] = ((float*)s)[k];
        g_9f7534_462 += 0x1c;
    }
    char* b = g_9f7538_462 + g_9f7534_462;
    b[0] = 0xc;
    *(int*)(b + 4) = g_bfc4a4_462;
    *(float*)(b + 8) = g_bfc574;
    b[0xd] ^= (b[0xd] ^ g_ce94e9) & 1;
    b[0xd] ^= (g_ce94ea * 2 ^ b[0xd]) & 2;
    b[0xc] = (char)gCurrArea;
    g_9f7534_462 += 0x10;
    g_9f7538_462[g_9f7534_462] = 8;
    g_9f7534_462 += 4;
    g_9f7538_462[g_9f7534_462] = 0;
}

void Func_462d80();     // 0x462d80 (the buffer is full)
// while recording, a record 0xd with the vehicle's pool index
// 0x4633e0
void RecordVehicleDeleted(char* v) {
    if (g_abaa48 != 0)
        return;
    if ((unsigned)(g_9f7534_462 + 4) > 100000)
        Func_462d80();
    char* b = g_9f7538_462 + g_9f7534_462;
    b[0] = 0xd;
    *(short*)(b + 2) = (short)((int)(v - gVehiclePool->objects) / 0xa18);
    g_9f7534_462 += 4;
    g_9f7538_462[g_9f7534_462] = 0;
}

// while recording, a record 0xe with the ped's pool index
// 0x463450
void RecordPedDeleted(char* p) {
    if (g_abaa48 != 0)
        return;
    if ((unsigned)(g_9f7534_462 + 4) > 100000)
        Func_462d80();
    char* b = g_9f7538_462 + g_9f7534_462;
    b[0] = 0xe;
    *(short*)(b + 2) = (short)((int)(p - gPedPool->objects) / 0x7c4);
    g_9f7534_462 += 4;
    g_9f7538_462[g_9f7534_462] = 0;
}

// the replay: records a frame every 27 ms (or plays one back); debug keys 0x3e9..0x3eb start / load /
// stop a replay; in cutscenes, menus and the like playback ends and 0x462c70 runs
// 0x464da0
void UpdateReplay_464da0() {
    if (g_bd6f3e || *(short*)(GetPad(0) + 0x10e) || g_c33994 || g_9e22a4) {
        if (g_abaa48 == 1)
            Func_463900();
        Func_462c70();
        return;
    }
    if (g_c0fd39 || g_c0fd3a)
        return;
    if (g_abaa48 == 0) {
        if (gTimeInMs_464d - gLastRecord_9f7504 > 0x1a) {
            gLastRecord_9f7504 = gTimeInMs_464d;
            RecordThisFrame_462de0();
        }
    } else if (g_abaa48 == 1)
        Func_464d40();
    if (g_ccef37 || !g_914ac4)
        return;
    if (g_abaa48 == 0) {
        if (gControls.GetIsKeyboardKeyJustDown(0x3e9))
            Func_464970(0, 0.0f, 0.0f, 0.0f, 0);
        else if (gControls.GetIsKeyboardKeyJustDown(0x3ea))
            Func_4609b0();
        else if (gControls.GetIsKeyboardKeyJustDown(0x3eb))
            Func_464c20();
    } else if (g_abaa48 == 1
               && (gControls.GetIsKeyboardKeyJustDown(0x3e9) || gControls.GetIsKeyboardKeyJustDown(0x3eb)))
        Func_463900();
}

// 0x899540 target: ??__Eg_9f7038@@YAXXZ
float g_9f7038 = g_914abc * 10.0; // 0x9f7038
