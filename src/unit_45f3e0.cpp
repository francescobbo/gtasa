#include "VehPool.h"
#include "PedPool.h"
#include "Ped.h"
#include <math.h>
#include <string.h>
#include <stdio.h>
#include "Unk_4437ab.h"
#include "unk/CUnk_745190.h"
#include "MissionEntities.h"
extern CMissionEntities gMissionEntities_497; // 0xb081a8
#include "Unk_unit_45f3e0.h"

// Unit 0x45f3e0-0x464ef0 (split from unit_44ac20.cpp; start: medium objmap boundary).
extern char g_abaa48;        // 0xabaa48
extern int g_9f7210[];       // 0x9f7210
extern int g_9f7058[];       // 0x9f7058
extern int gAnimAssocGroups; // 0xbc612c
extern char g_914ac4;        // 0x914ac4

class CUnk_45f3e0 { // placeholder: class unknown (row 0x45f3e0)
public:
    void Func_460120(CUnk_45f3e0*, float); // 0x460120
    void Func_460840(CUnk_45f3e0* p0, float a1);
    void Func_4607e0(CUnk_45f3e0* p0, float a1);
    char pad_0[0x14];
    void* field_14; // +0x14 a matrix pointer (CopyFrom / CopyToMatrix)
    char pad_18[0x34 - 0x18];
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

// A vehicle replay record (0x34 bytes; type byte 0 = 1 automobile, 0x10 heli, 0x11 plane, 0x12 train). Layout proven by
// StoreVehicle below; names from gta-reversed's tReplayVehicleBlock, paired by offset. The heli / plane / train
// records extend it (tReplayHeliBlock / tReplayPlaneBlock / tReplayTrainBlock).
struct CReplayRec_462 {
    void StoreVehicle(char* v, int index);      // 0x45fdc0
    void StoreAutomobile(char* v, int index);   // 0x4605c0
    unsigned char type;                         // +0x0
    unsigned char poolRef;                      // +0x1
    unsigned char health;                       // +0x2
    unsigned char gasPedal;                     // +0x3
    char matrix[0x14];                          // +0x4 compressed matrix
    unsigned char angleDoorLF;                  // +0x18
    unsigned char angleDoorRF;                  // +0x19
    unsigned short modelId;                     // +0x1a
    unsigned panels;                            // +0x1c
    signed char vecMoveSpeed[3];                // +0x20
    signed char steerAngle;                     // +0x23
    signed char wheelsSuspensionCompression[4]; // +0x24
    signed char wheelRotation[4];               // +0x28
    unsigned char doorStatus;                   // +0x2c
    unsigned char primaryColor;                 // +0x2d
    unsigned char secondaryColor;               // +0x2e
    unsigned char physicalFlags;                // +0x2f
    unsigned char vehicleSubType;               // +0x30
    unsigned char vehicleType;                  // +0x31
    char pad_32[2];
};
typedef char CReplayRec_462_size_check[sizeof(CReplayRec_462) == 0x34 || sizeof(void*) != 4 ? 1 : -1];
struct CReplayHeliRec_462 : CReplayRec_462 {
    void Func_460810(char* v, int index); // 0x460810 (heli)
    float rotorSpeed;                     // +0x34
};
struct CReplayPlaneRec_462 : CReplayRec_462 {
    void Func_4607b0(char* v, int index); // 0x4607b0 (plane)
    float propSpeed;                      // +0x34
    float field_38;                       // +0x38
};
struct CReplayTrainRec_462 : CReplayRec_462 {
    void StoreTrain(char* v, int index);          // 0x461360
    void Func_461410(int param_2, float param_3); // 0x461410 (replays the record onto the vehicle)
    float trainSpeed;                             // +0x34
    float currentRailDistance;                    // +0x38
    float length;                                 // +0x3c
    unsigned prevCarriageRef;                     // +0x40
    unsigned nextCarriageRef;                     // +0x44
    unsigned char trackId;                        // +0x48
    char pad_49[3];
};
typedef char CReplayTrainRec_462_size_check[sizeof(CReplayTrainRec_462) == 0x4c || sizeof(void*) != 4 ? 1 : -1];
struct CCompressedMatrix_45f {
    void CompressFromFullMatrix(const void* m); // 0x5b1d30
};
extern char g_bfc060;                                    // 0xbfc060
char* FindPlayerVehicle_560da0(int player, bool remote); // 0x560da0
static float Clamp4_45f(float v) {
    if (4.0 < v)
        return 4.0f;
    if (-4.0 > v)
        return -4.0f;
    return v;
}
struct CAnimBlendAssoc_45f;                                                         // fields used by offset: +0xe group, +0x18 blend delta, +0x20 time, +0x24 speed, +0x2c anim id
char* RpAnimBlendClumpGetMainAssociation(void* clump, char** second, float* blend); // 0x4e0820
char* RpAnimBlendClumpGetMainPartialAssociation(void* clump);                       // 0x4e08b0
static unsigned char PackClamped_45f(float v, float max, double scale) {
    float r = v <= max ? v : max;
    if (!(0.0 <= r))
        r = 0.0f;
    return (unsigned char)(r * scale);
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
    b[2] = (unsigned char)(h * 0.25);
    b[3] = (unsigned char)(*(float*)(v + 0x49c) * 100.0);
    (*(int*)&this->panels) = *(int*)(v + 0x590) == 0 ? *(int*)(v + 0x5b4) : 0;
    b[0x20] = (unsigned char)(Clamp4_45f(*(float*)(v + 0x44)) * 8000.0);
    b[0x21] = (unsigned char)(Clamp4_45f(*(float*)(v + 0x48)) * 8000.0);
    b[0x22] = (unsigned char)(Clamp4_45f(*(float*)(v + 0x4c)) * 8000.0);
    (*(short*)&this->modelId) = *(short*)(v + 0x22);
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
void CUnk_4437ab::Func_4605d0(int a0, float a1) { Func_460120(a0, a1); }

extern unsigned int g_ababf0_460;    // 0xababf0 blink counter (32-bit slot, masked to 16 bits)
extern int gScreenW, gScreenH;       // 0xca3db0, 0xca3db4
void FontSetScale(float w, float h); // 0x736c00
void Font_736ef0(int a);             // 0x736ef0
void Font_736e90(int a, int b);      // 0x736e90
void Font_736d80(float a);           // 0x736d80
void Font_736e80(int a);             // 0x736e80
struct CRGBA_72f340 {
    unsigned char r, g, b, a;
    CRGBA_72f340(unsigned char r, unsigned char g, unsigned char b, unsigned char a); // 0x72f340
};
void FontSetColor(CRGBA_72f340 c);                           // 0x736ca0
void Font_736d30(int a);                                     // 0x736d30
void PrintString(float x, float y, const unsigned short* s); // 0x738180
struct CText_460 {
    const unsigned short* Get(const char* key); // 0x6cda20
};
extern CText_460 gText; // 0x949960
// the blinking "REPLAY" text while a replay plays
// 0x4607e0
void CUnk_45f3e0::Func_4607e0(CUnk_45f3e0* p0, float a1) {
    Func_460120(p0, a1);
    p0->field_9c8 = field_38;
    p0->field_9c4 = field_34;
}

// 0x4607b0
void CReplayPlaneRec_462::Func_4607b0(char* v, int index) {
    ((char*)this)[0] = 0x11;
    StoreVehicle(v, index);
    this->field_38 = *(float*)(v + 0x9c8);
    this->propSpeed = *(float*)(v + 0x9c4);
}

// 0x460810
void CReplayHeliRec_462::Func_460810(char* v, int index) {
    ((char*)this)[0] = 0x10;
    StoreVehicle(v, index);
    this->rotorSpeed = *(float*)(v + 0x84c);
}

// 0x460840
void CUnk_45f3e0::Func_460840(CUnk_45f3e0* p0, float a1) {
    Func_460120(p0, a1);
    p0->field_84c = field_34;
}

// 0x460870
void DisplayReplayText() {
    if (!g_abaa48)
        return;
    g_ababf0_460 = (g_ababf0_460 + 1) & 0xffff;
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
extern int g_9f7534_462;        // 0x9f7534
extern int g_9f7528_462;        // 0x9f7528
extern int g_9f752c_462;        // 0x9f752c
extern char g_9f7530_462;       // 0x9f7530
extern char g_abaa48;           // 0xabaa48
extern int g_9f74c0_462[7];     // 0x9f74c0 (+0, +4, +0xc .. +0x18)
extern int g_9f7544_462;        // 0x9f7544
extern char g_9f753c_462;       // 0x9f753c
extern char* g_9f7538_462;      // 0x9f7538
extern char g_9f7540_462[8];    // 0x9f7540
extern char g_9f7548_462[];     // 0x9f7548
extern char g_9f74ad_462;       // 0x9f74ad
extern char g_9f7047_462;       // 0x9f7047
extern int g_9f749c_462;        // 0x9f749c
extern char g_914ac4;           // 0x914ac4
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

char* FindPlayerPed(int player);                     // 0x560ee0
void StorePedAnimation_45f6d0(char* ped, char* out); // 0x45f6d0
// a ped record (4): index, heading, its vehicle's pool index + 1 (when in one), animation (0x45f6d0 at
// +4), compressed matrix +0x18, two shorts, health and flags
// 0x460f70
int CVehPool::GetIndex(const char* vehicle) { return (vehicle - objects) / 0xa18; }

// 0x460f90
int CPedPool::GetIndex(const char* ped) { return (ped - objects) / 0x7c4; }

struct PedRecFlags_460 {
    unsigned char a : 1, b : 1, c : 1;
}; // bit-field stores give the original's xor/and/xor
// 0x460fb0
void RecordPed_460fb0(char* p, int index) {
    char* b = g_9f7538_462 + g_9f7534_462;
    unsigned char* u = (unsigned char*)b;
    b[1] = (char)index;
    b[0] = 4;
    b[2] = (char)(int)(*(float*)(p + 0x558) * 40.764328002929688);
    ((CCompressedMatrix_45f*)(b + 0x18))->CompressFromFullMatrix(*(void**)(p + 0x14));
    *(short*)(b + 0x2e) = *(short*)(p + 0x4d4);
    u[0x30] = (unsigned char)(*(float*)(p + 0x12c) * 100.0);
    PedRecFlags_460* fl = (PedRecFlags_460*)(b + 0x31);
    fl->a = *(unsigned*)(p + 0x1c) >> 7;
    fl->b = *(unsigned*)(p + 0x1c) >> 30;
    fl->c = *(unsigned*)(p + 0x1c) >> 31;
    if (p == FindPlayerPed(-1) && g_bfc060)
        b[0x31] &= 0xfe;
    if ((*(unsigned*)(p + 0x46c) & 0x100) && *(char**)(p + 0x58c)) {
        char* v = *(char**)(p + 0x58c);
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
void CReplayTrainRec_462::StoreTrain(char* v, int index) {
    char* rec = (char*)this;
    rec[0] = 0x12;
    StoreVehicle(v, index);
    this->trainSpeed = *(float*)(v + 0x5a4);
    this->currentRailDistance = *(float*)(v + 0x5a8);
    this->length = *(float*)(v + 0x5ac);
    rec[0x48] = v[0x5c0];
    (*(int*)&this->prevCarriageRef) = 0;
    (*(int*)&this->nextCarriageRef) = 0;
    if (*(char**)(v + 0x5d0))
        (*(int*)&this->prevCarriageRef) = (*(char**)(v + 0x5d0) - (char*)gVehiclePool->objects) / 0xa18 + 1;
    if (*(char**)(v + 0x5d4))
        (*(int*)&this->nextCarriageRef) = (*(char**)(v + 0x5d4) - (char*)gVehiclePool->objects) / 0xa18 + 1;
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
    memset(g_9f7540_462, 0, 8);
    g_9f7534_462 = 0;
    g_9f7528_462 = 0;
    g_9f752c_462 = 0;
    g_9f7530_462 = 0;
    g_abaa48 = 0;
    g_9f74c0_462[6] = 0;
    g_9f74c0_462[5] = 0;
    g_9f74c0_462[4] = 0;
    g_9f74c0_462[3] = 0;
    g_9f74c0_462[1] = 0;
    g_9f74c0_462[0] = 0;
    g_9f753c_462 = 0;
    g_9f7538_462 = g_9f7548_462;
    g_9f7540_462[0] = 2;
    g_9f7548_462[0] = 0;
    g_9f74ad_462 = 0;
    g_9f7047_462 = 0;
    g_9f749c_462 = 0;
    g_914ac4 = 1;
    for (int i = peds->size; i;) {
        i--;
        if (!(peds->flags[i] & 0x80)) {
            char* p = peds->objects + i * 0x7c4;
            if (p)
                *(unsigned*)(p + 0x470) &= ~0x2000u;
        }
    }
    CPool_462* vehs = gVehiclePool;
    for (int i = vehs->size; i;) {
        i--;
        if (!(vehs->flags[i] & 0x80)) {
            char* v = vehs->objects + i * 0xa18;
            if (v)
                v[0x42b] &= ~4;
        }
    }
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_914abc;                                  // 0x914abc
extern char g_bd6f3e, g_c33994, gCodePause, gUserPause; // 0xbd6f3e, 0xc33994, 0xc0fd39, 0xc0fd3a
extern int g_9e22a4;                                    // 0x9e22a4
extern char g_abaa48;                                   // 0xabaa48: 0 recording, 1 playback
extern unsigned gTimeInMs_464d;                         // 0xc0fd74
extern unsigned gLastRecord_9f7504;                     // 0x9f7504
extern char g_ccef37, g_914ac4;                         // 0xccef37, 0x914ac4 (debug replay keys)
char* GetPad(int i);                                    // 0x550530
struct CControllerConfig_464d {
    char GetIsKeyboardKeyJustDown(int key); // 0x53c6a0 (name ours)
};
extern CControllerConfig_464d gControls;                   // 0xbfd4e0
void Func_464d40();                                        // 0x464d40 playback step
void RecordThisFrame_462de0();                             // 0x462de0
void Func_464970(int a, float b, float c, float d, int e); // 0x464970
void Func_4609b0();                                        // 0x4609b0
void Func_464c20();                                        // 0x464c20 (loads replay.rep)
void Func_463900();                                        // 0x463900 finish playback
void Func_462c70();                                        // 0x462c70
CVector* FindPlayerCoors_560ce0(CVector* out, int player); // 0x560ce0
extern char gReplayBufferState_9f7540[8];                  // 0x9f7540: 1 full, 2 current
struct CMatrixCopy_462 {
    void CopyFrom(const void* m); // 0x5b1230 (rows of a CMatrix)
};
extern char gCamMatrix_bfcdbc[];        // 0xbfcdbc
extern float gUnderWaterness, gInterp;  // 0xd0d07c, 0xd0d05c
extern char gPlayers[][0x190];          // 0xc100d0 (+0xb0 checked)
extern unsigned char gPlayerIndex;      // 0xc100bc
extern char gClockHours, gClockMinutes; // 0xbfd4c7, 0xbfd4c6
extern short gOldWeather, gNewWeather;  // 0xd0d070, 0xd0d06c (the record keeps the low bytes)
extern unsigned gTimeInMs_462;          // 0xc0fd74
extern char gRecords16[16][0x2c];       // 0xce9510 (+0x18: active)
extern int g_bfc4a4_462;                // 0xbfc4a4
extern float g_bfc574;                  // 0xbfc574
extern char g_ce94e9, g_ce94ea;         // 0xce94e9, 0xce94ea
extern int gCurrArea;                   // 0xbffbe4 (the record keeps the low byte)
void Func_4619f0();                     // 0x4619f0 (below)
// the vehicle's virtual at vtable +0xbc (returns a vector; class layout of the slot not declared yet)
static CVector* CallVfunc_bc_462(char* v) { return ((CVector * (__thiscall*)(char*))(*(void***)v)[0xbc / 4])(v); }
void RecordPed_460fb0(char* ped, int index); // 0x460fb0
// one replay frame: switches to the next 100000-byte buffer when this frame would not fit, then writes
// the camera / player (5), two state records (6, 7), the time (9), every vehicle by type, every ped (3
// once, 0x13 for its weapon data, then 0x460fb0), the active 0xce9510 records (10), the clock (0xc) and
// the end (8, 0)
// 0x462de0
void RecordThisFrame_462de0() {
    CPool_462* peds = gPedPool;
    CPool_462* vehs = gVehiclePool;
    int size = 0x78;
    if (0 < vehs->size) {
        int off = 0;
        int i = 0;
        do {
            if (!(vehs->flags[i] & 0x80)) {
                char* v = vehs->objects + off;
                if (v && *(int*)(v + 0x18)) {
                    switch (*(int*)(v + 0x594)) {
                        case 0:
                        case 1:
                        case 2:
                        case 5:
                        case 0xb: size += 0x34; break;
                        case 3:
                        case 9:
                        case 10: size += 0x38; break;
                        case 4: size += 0x3c; break;
                        case 6: size += 0x4c; break;
                    }
                }
            }
            i++;
            off += 0xa18;
        } while (i < vehs->size);
    }
    for (int i = 0; i < peds->size; i++) {
        CPed* p = (CPed*)(peds->objects + i * 0x7c4);
        if ((peds->flags[i] & 0x80) || !p || !(*(int*)&p->m_rwObject))
            continue;
        if (!(p->field_470 & 0x2000)) {
            size += 8;
            if (p->IsPlayer())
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
    *(float*)(r + 0x58) = gUnderWaterness;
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
            case 0:
            case 1:
            case 2:
            case 5:
            case 0xb:
                b[0] = 1;
                rec->StoreVehicle(v, i);
                g_9f7534_462 += 0x34;
                break;
            case 3:
                b[0] = 0x10;
                rec->StoreVehicle(v, i);
                ((CReplayHeliRec_462*)rec)->rotorSpeed = *(float*)(v + 0x84c);
                g_9f7534_462 += 0x38;
                break;
            case 4:
                b[0] = 0x11;
                rec->StoreVehicle(v, i);
                ((CReplayPlaneRec_462*)rec)->field_38 = *(float*)(v + 0x9c8);
                ((CReplayPlaneRec_462*)rec)->propSpeed = *(float*)(v + 0x9c4);
                g_9f7534_462 += 0x3c;
                break;
            case 6:
                ((CReplayTrainRec_462*)rec)->StoreTrain(v, i);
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
        CPed* p = (CPed*)(peds->objects + i * 0x7c4);
        if ((peds->flags[i] & 0x80) || !p || !(*(int*)&p->m_rwObject))
            continue;
        if (!(p->field_470 & 0x2000)) {
            char* b = g_9f7538_462 + g_9f7534_462;
            b[0] = 3;
            b[1] = (char)i;
            *(short*)(b + 2) = p->m_modelIndex;
            if ((unsigned short)(p->m_modelIndex - 0x122) <= 10)
                *(short*)(b + 2) = 7;
            b[4] = ((char*)p)[0x598];
            g_9f7534_462 += 8;
            if (p->IsPlayer()) {
                MakeRecord13_460db0((*(const int**)&p->m_playerData->m_pPedClothesDesc), g_9f7538_462 + g_9f7534_462);
                g_9f7534_462 += 0x78;
            }
            p->field_470 |= 0x2000;
        }
        RecordPed_460fb0((char*)p, i);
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

void Func_462d80(); // 0x462d80 (the buffer is full)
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
    if (gCodePause || gUserPause)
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
    } else if (g_abaa48 == 1 && (gControls.GetIsKeyboardKeyJustDown(0x3e9) || gControls.GetIsKeyboardKeyJustDown(0x3eb)))
        Func_463900();
}

// 0x899540 target: ??__Eg_9f7038@@YAXXZ
float g_9f7038 = g_914abc * 10.0; // 0x9f7038

// Field offsets follow the original object layout.
class CBulkView_45f3e0 {
public:
    void Func_45f4a0(float param_2);
    void Func_45f520(float param_2, float param_3, float param_4);
    void Func_460b10(unsigned int* param_2);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x20];
    unsigned char field_20; // +0x20
    char pad_21[0x1f];
    unsigned char field_40; // +0x40
    char pad_41[0x43];
    unsigned char field_84; // +0x84
    char pad_85[0x3];
    unsigned short field_88; // +0x88
    char pad_8a[0x2];
    unsigned char field_8c; // +0x8c
};

// 0x45f4a0
void CBulkView_45f3e0::Func_45f4a0(float param_2) {
    float* pfVar1 = (float*)((intptr_t)this + 8);
    int iVar2 = 4;
    do {
        pfVar1[-2] = pfVar1[-2] * param_2;
        pfVar1[-1] = param_2 * pfVar1[-1];
        *pfVar1 = param_2 * *pfVar1;
        pfVar1 = pfVar1 + 4;
        iVar2 = iVar2 - 1;
    } while (iVar2 != 0);
    return;
}

// 0x45f520
void CBulkView_45f3e0::Func_45f520(float param_2, float param_3, float param_4) {
    struct V {
        float x, y, z;
    } v = {param_2, param_3, param_4};
    (*(V*)&this->pad_41[15]) = v;
}

// 0x460b10
void CBulkView_45f3e0::Func_460b10(unsigned int* param_2) {
    unsigned int* param_1 = (unsigned int*)this;
    unsigned int uVar1;

    *param_1 = *param_2;
    param_1[1] = param_2[1];
    param_1[2] = param_2[2];
    param_1[3] = param_2[3];
    param_1[4] = param_2[4];
    param_1[5] = param_2[5];
    param_1[6] = param_2[6];
    param_1[7] = param_2[7];
    this->field_20 = *(unsigned char*)(param_2 + 8);
    *(unsigned char*)((intptr_t)param_1 + 0x21) = *(unsigned char*)((intptr_t)param_2 + 0x21);
    param_1[9] = param_2[9];
    param_1[10] = param_2[10];
    param_1[0xb] = param_2[0xb];
    param_1[0xc] = param_2[0xc];
    param_1[0xd] = param_1[0xd] ^ (param_1[0xd] ^ param_2[0xd]) & 1;
    uVar1 = (param_2[0xd] ^ param_1[0xd]) & 2 ^ param_1[0xd];
    param_1[0xd] = uVar1;
    uVar1 = (param_2[0xd] ^ uVar1) & 4 ^ uVar1;
    param_1[0xd] = uVar1;
    uVar1 = (param_2[0xd] ^ uVar1) & 8 ^ uVar1;
    param_1[0xd] = uVar1;
    uVar1 = (param_2[0xd] ^ uVar1) & 0x10 ^ uVar1;
    param_1[0xd] = uVar1;
    uVar1 = (param_2[0xd] ^ uVar1) & 0x20 ^ uVar1;
    param_1[0xd] = uVar1;
    uVar1 = (param_2[0xd] ^ uVar1) & 0x40 ^ uVar1;
    param_1[0xd] = uVar1;
    uVar1 = (param_2[0xd] ^ uVar1) & 0x80 ^ uVar1;
    param_1[0xd] = uVar1;
    uVar1 = (param_2[0xd] ^ uVar1) & 0x100 ^ uVar1;
    param_1[0xd] = uVar1;
    uVar1 = (param_2[0xd] ^ uVar1) & 0x200 ^ uVar1;
    param_1[0xd] = uVar1;
    uVar1 = (param_2[0xd] ^ uVar1) & 0x400 ^ uVar1;
    param_1[0xd] = uVar1;
    uVar1 = (param_2[0xd] ^ uVar1) & 0x800 ^ uVar1;
    param_1[0xd] = uVar1;
    param_1[0xd] = (param_2[0xd] ^ uVar1) & 0x1000 ^ uVar1;
    param_1[0xe] = param_2[0xe];
    param_1[0xf] = param_2[0xf];
    this->field_40 = *(unsigned char*)(param_2 + 0x10);
    *(unsigned char*)((intptr_t)param_1 + 0x41) = *(unsigned char*)((intptr_t)param_2 + 0x41);
    *(unsigned char*)((intptr_t)param_1 + 0x42) = *(unsigned char*)((intptr_t)param_2 + 0x42);
    *(unsigned char*)((intptr_t)param_1 + 0x43) = *(unsigned char*)((intptr_t)param_2 + 0x43);
    param_1[0x11] = param_2[0x11];
    param_1[0x12] = param_2[0x12];
    param_1[0x13] = param_2[0x13];
    param_1[0x14] = param_2[0x14];
    param_1[0x15] = param_2[0x15];
    param_1[0x16] = param_2[0x16];
    param_1[0x17] = param_2[0x17];
    param_1[0x18] = param_2[0x18];
    param_1[0x19] = param_2[0x19];
    param_1[0x1a] = param_2[0x1a];
    param_1[0x1b] = param_2[0x1b];
    param_1[0x1c] = param_2[0x1c];
    param_1[0x1d] = param_2[0x1d];
    param_1[0x1e] = param_2[0x1e];
    param_1[0x1f] = param_2[0x1f];
    param_1[0x20] = param_2[0x20];
    this->field_84 = *(unsigned char*)(param_2 + 0x21);
    *(unsigned char*)((intptr_t)param_1 + 0x85) = *(unsigned char*)((intptr_t)param_2 + 0x85);
    *(unsigned char*)((intptr_t)param_1 + 0x86) = *(unsigned char*)((intptr_t)param_2 + 0x86);
    this->field_88 = *(unsigned short*)(param_2 + 0x22);
    *(unsigned short*)((intptr_t)param_1 + 0x8a) = *(unsigned short*)((intptr_t)param_2 + 0x8a);
    this->field_8c = *(unsigned char*)(param_2 + 0x23);
    *(unsigned char*)((intptr_t)param_1 + 0x8d) = *(unsigned char*)((intptr_t)param_2 + 0x8d);
    *(unsigned char*)((intptr_t)param_1 + 0x8e) = *(unsigned char*)((intptr_t)param_2 + 0x8e);
    param_1[0x24] = param_2[0x24];
    param_1[0x25] = param_2[0x25];
    param_1[0x26] = param_2[0x26];
    param_1[0x27] = param_2[0x27];
    param_1[0x28] = param_1[0x28] ^ (param_1[0x28] ^ param_2[0x28]) & 0x7fffffff;
    param_1[0x28] = (param_2[0x28] ^ param_1[0x28]) & 0x7fffffff ^ param_2[0x28];
    param_1[0x29] = param_2[0x29];
    param_1[0x2a] = param_2[0x2a];
    return;
}

// 0x460e30
void Func_460e30(unsigned int* param_1, int param_2) {
    unsigned int* src = (unsigned int*)param_2;
    unsigned int* dst = param_1;
    int iVar3;

    *dst = src[1];
    dst[1] = src[2];
    dst[2] = src[3];
    dst[3] = src[4];
    dst[4] = src[5];
    dst[5] = src[6];
    dst[6] = src[7];
    dst[7] = src[8];
    dst[8] = src[9];
    dst[9] = src[10];
    iVar3 = 0x12;
    do {
        *(unsigned int*)((char*)dst + 0x28 + (0x12 - iVar3) * 4) = *(unsigned int*)((char*)src + 0x2c + (0x12 - iVar3) * 4);
        iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
    param_2 = *(short*)((char*)src + 0x74);
    ((float*)dst)[0x1c] = (float)param_2;
    param_2 = *(short*)((char*)src + 0x76);
    ((float*)dst)[0x1d] = (float)param_2;
    return;
}

class CTypedBulkCall_460b10 {
public:
    void Call(unsigned int*); // 0x460b10
};
class CTypedBulkCall_4d8c70 {
public:
    void Call(float); // 0x4d8c70
};
class CTypedBulkCall_4d8dd0 {
public:
    void Call(float, float); // 0x4d8dd0
};
extern double gTypedDraft_8a34f0;                // 0x8a34f0
extern double gTypedDraft_8a34f8;                // 0x8a34f8
extern double gTypedDraft_8a3500;                // 0x8a3500
extern float gTypedDraft_8a2444;                 // 0x8a2444
extern float gTypedDraft_8a24c8;                 // 0x8a24c8
extern unsigned int gTypedDraft_bc612c;          // 0xbc612c
int* TypedBulkCall_4de870(int, int, int, float); // 0x4de870
void TypedBulkCall_4e0730(int, unsigned int);    // 0x4e0730

// Field offsets follow the original object layout.
class CTypedBulkView_45f3e0 {
public:
    unsigned int* Func_462910(unsigned int* param_2);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0xd4];
    char field_d4; // +0xd4
    char pad_d5[0x7];
    char field_dc; // +0xdc
    char pad_dd[0x53];
    short field_130; // +0x130
    char pad_132[0x12];
    short field_144; // +0x144
    char pad_146[0x6];
    char field_14c; // +0x14c
    char pad_14d[0x3];
    char field_150; // +0x150
    char pad_151[0x3];
    char field_154; // +0x154
    char pad_155[0x33];
    char field_188; // +0x188
};

// 0x45fb50
void Func_45fb50(int param_1, unsigned short* param_2) {
    unsigned char* b = (unsigned char*)param_2;
    unsigned int uVar10 = param_2[0];
    unsigned int uVar8;
    int iVar11;
    int* piVar9;

    if (uVar10 <= 3) {
        iVar11 = *(int*)(param_1 + 0x18);
        uVar8 = *(unsigned int*)(param_1 + 0x4d4);
    } else {
        uVar8 = b[4];
        iVar11 = *(int*)(param_1 + 0x18);
        if ((*(int*)(gTypedDraft_bc612c + uVar8 * 0x14) == 0) || (*(char*)(*(int*)(gTypedDraft_bc612c + uVar8 * 0x14) + 0x10) == 0)) {
            uVar10 = 0;
            uVar8 = 0;
        }
    }
    piVar9 = TypedBulkCall_4de870(iVar11, (int)uVar8, (int)uVar10, 100.0f);
    ((CTypedBulkCall_4d8c70*)piVar9)->Call((float)(b[2] * gTypedDraft_8a3500));
    *(float*)(piVar9 + 9) = (float)(b[3] * gTypedDraft_8a34f8);
    ((CTypedBulkCall_4d8dd0*)piVar9)->Call(1.0f, 1.0f);
    piVar9[0xc] = 0;
    if (b[10] != 0 && param_2[3] != 0) {
        unsigned short w2 = param_2[3];
        float A = (float)(b[8] * gTypedDraft_8a3500);
        float B = (float)(b[9] * gTypedDraft_8a34f8);
        float C = (float)(b[10] * gTypedDraft_8a34f0);
        bool go = true;
        if (w2 <= 3) {
            uVar10 = *(unsigned int*)(param_1 + 0x4d4);
        } else {
            uVar10 = b[11];
            if (*(int*)(gTypedDraft_bc612c + 8 + uVar10 * 0x14) < 1) go = false;
        }
        if (go) {
            piVar9 = TypedBulkCall_4de870(*(int*)(param_1 + 0x18), (int)uVar10, (int)w2, 100.0f);
            if (piVar9 != 0) {
                ((CTypedBulkCall_4d8c70*)piVar9)->Call(A);
                *(float*)(piVar9 + 9) = B;
                ((CTypedBulkCall_4d8dd0*)piVar9)->Call(C, 1.0f);
                piVar9[0xc] = 0;
            }
        }
    }
    TypedBulkCall_4e0730(*(int*)(param_1 + 0x18), 0x10);
    unsigned short uVar6b = param_2[6];
    if (uVar6b != 0) {
        float A2 = (float)(b[14] * gTypedDraft_8a3500);
        float B2 = (float)(b[15] * gTypedDraft_8a34f8);
        float C2 = (float)(b[16] * gTypedDraft_8a34f0);
        if (0.0f < C2 && uVar6b != 3) {
            unsigned int idx = b[17];
            int* entry = *(int**)(gTypedDraft_bc612c + idx * 0x14);
            if (entry != 0 && *(char*)((char*)entry + 0x10) != 0) {
                piVar9 = TypedBulkCall_4de870(*(int*)(param_1 + 0x18), (int)idx, (int)uVar6b, 1000.0f);
                ((CTypedBulkCall_4d8c70*)piVar9)->Call(A2);
                *(float*)(piVar9 + 9) = B2;
                *(float*)(piVar9 + 6) = C2;
                *(float*)(piVar9 + 7) = 0.0f;
            }
        }
    }
}

// 0x462910
unsigned int* CTypedBulkView_45f3e0::Func_462910(unsigned int* param_2) {
    unsigned int* param_1 = (unsigned int*)this;
    unsigned int* puVar1;
    int iVar2;

    *param_1 = *param_2;
    ((CTypedBulkCall_460b10*)(param_1 + 1))->Call((unsigned int*)(param_2 + 1));
    param_1[0x2c] = param_2[0x2c];
    param_1[0x2d] = param_2[0x2d];
    param_1[0x2e] = param_2[0x2e];
    param_1[0x2f] = param_2[0x2f];
    param_1[0x30] = param_2[0x30];
    param_1[0x31] = param_2[0x31];
    param_1[0x32] = param_2[0x32];
    param_1[0x33] = param_2[0x33];
    param_1[0x34] = param_2[0x34];
    this->field_d4 = (char)param_2[0x35];
    *(unsigned char*)((intptr_t)param_1 + 0xd5) = *(unsigned char*)((intptr_t)param_2 + 0xd5);
    param_1[0x36] = param_2[0x36];
    this->field_dc = (char)param_2[0x37];
    *(unsigned char*)((intptr_t)param_1 + 0xdd) = *(unsigned char*)((intptr_t)param_2 + 0xdd);
    *(unsigned char*)((intptr_t)param_1 + 0xde) = *(unsigned char*)((intptr_t)param_2 + 0xde);
    *(unsigned char*)((intptr_t)param_1 + 0xdf) = *(unsigned char*)((intptr_t)param_2 + 0xdf);
    param_1[0x38] = param_2[0x38];
    param_1[0x39] = param_2[0x39];
    param_1[0x3a] = param_2[0x3a];
    param_1[0x3b] = param_2[0x3b];
    param_1[0x3c] = param_2[0x3c];
    param_1[0x3d] = param_2[0x3d];
    param_1[0x3e] = param_2[0x3e];
    param_1[0x3f] = param_2[0x3f];
    param_1[0x40] = param_2[0x40];
    param_1[0x41] = param_2[0x41];
    param_1[0x42] = param_2[0x42];
    param_1[0x43] = param_2[0x43];
    param_1[0x44] = param_2[0x44];
    param_1[0x45] = param_2[0x45];
    param_1[0x46] = param_2[0x46];
    param_1[0x47] = param_2[0x47];
    param_1[0x48] = param_2[0x48];
    param_1[0x49] = param_2[0x49];
    param_1[0x4a] = param_2[0x4a];
    param_1[0x4b] = param_2[0x4b];
    this->field_130 = (short)param_2[0x4c];
    param_1[0x4d] = param_2[0x4d];
    param_1[0x4e] = param_2[0x4e];
    param_1[0x4f] = param_2[0x4f];
    param_1[0x50] = param_2[0x50];
    this->field_144 = (short)param_2[0x51];
    *(unsigned char*)((intptr_t)param_1 + 0x146) = *(unsigned char*)((intptr_t)param_2 + 0x146);
    param_1[0x52] = param_2[0x52];
    this->field_14c = (char)param_2[0x53];
    *(unsigned char*)((intptr_t)param_1 + 0x14d) = *(unsigned char*)((intptr_t)param_2 + 0x14d);
    *(unsigned char*)((intptr_t)param_1 + 0x14e) = *(unsigned char*)((intptr_t)param_2 + 0x14e);
    *(unsigned char*)((intptr_t)param_1 + 0x14f) = *(unsigned char*)((intptr_t)param_2 + 0x14f);
    this->field_150 = (char)param_2[0x54];
    *(unsigned char*)((intptr_t)param_1 + 0x151) = *(unsigned char*)((intptr_t)param_2 + 0x151);
    *(unsigned char*)((intptr_t)param_1 + 0x152) = *(unsigned char*)((intptr_t)param_2 + 0x152);
    *(unsigned char*)((intptr_t)param_1 + 0x153) = *(unsigned char*)((intptr_t)param_2 + 0x153);
    this->field_154 = (char)param_2[0x55];
    *(unsigned short*)((intptr_t)param_1 + 0x156) = *(unsigned short*)((intptr_t)param_2 + 0x156);
    param_1[0x56] = param_2[0x56];
    param_1[0x57] = param_2[0x57];
    param_1[0x58] = param_2[0x58];
    puVar1 = param_1 + 0x59;
    iVar2 = 0x20;
    do {
        *(unsigned char*)puVar1 = *(unsigned char*)(((intptr_t)param_2 - (intptr_t)param_1) + (intptr_t)puVar1);
        puVar1 = (unsigned int*)((intptr_t)puVar1 + 1);
        iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
    param_1[0x61] = param_2[0x61];
    this->field_188 = (char)param_2[0x62];
    param_1[99] = param_2[99];
    return param_1;
}

// Record size by type; inlined into Func_461a70 in the original.
static __forceinline unsigned int ReplaySize_460eb0(unsigned char t) {
    switch (t) {
        case 0: return 0x4;
        case 6: return 0x4;
        case 8: return 0x4;
        case 0xd: return 0x4;
        case 0xe: return 0x4;
        case 1: return 0x34;
        case 4: return 0x34;
        case 2: return 0x38;
        case 0xf: return 0x38;
        case 0x10: return 0x38;
        case 0x11: return 0x3c;
        case 0x12: return 0x4c;
        case 3: return 0x8;
        case 7: return 0x8;
        case 9: return 0x8;
        case 5: return 0x5c;
        case 0xa: return 0x1c;
        case 0xc: return 0x10;
        case 0xb: return 0x14;
        case 0x13: return 0x78;
    }
    return 0;
}

// 0x460eb0
unsigned int Func_460eb0(unsigned char param_1) {
    return ReplaySize_460eb0(param_1);
}

extern char gLayoutDraft_9f7548;            // 0x9f7548
extern unsigned char gLayoutAddress_abaa48; // 0xabaa48
extern unsigned char gLayoutFlags_9f7540[]; // 0x9f7540

// 0x461eb0
void Func_461eb0(unsigned int* param_1) {
    struct V3 {
        float x, y, z;
    }* out = (V3*)param_1;
    V3 v = {0.0f, 0.0f, 0.0f};
    *out = v;
    char* p = &gLayoutDraft_9f7548;
    int i = 0;
    do {
        if (gLayoutFlags_9f7540[i]) {
            int off = 0;
            unsigned char t = *p;
            while (t != 0) {
                if (t == 5) {
                    out->x = *(float*)(p + off + 0x4c);
                    out->y = *(float*)(p + off + 0x50);
                    out->z = *(float*)(p + off + 0x54);
                    return;
                }
                off += ReplaySize_460eb0(t);
                t = p[off];
            }
        }
        p += 100000;
        i++;
    } while (p < (char*)&gLayoutAddress_abaa48);
}

// ---- Drafted functions (29) ----

// Externs for drafted functions
extern float g_c007c4_45f;          // 0xc007c4
extern float g_c007c8_45f;          // 0xc007c8
extern float g_c007c4_f_45f;        // 0xc007c4
extern float g_c007c8_f_45f;        // 0xc007c8
extern char g_c007b8_45f;           // 0xc007b8
extern char g_c007b9_45f;           // 0xc007b9
extern int g_9f7054_45f[];          // 0x9f7054
extern char g_95c8b0_45f[];         // 0x95c8b0
extern char g_9f74b7_45f;           // 0x9f74b7
extern float g_9f7050_45f;          // 0x9f7050
extern float g_9f704c_45f;          // 0x9f704c
extern float g_9f7048_45f;          // 0x9f7048
extern float g_9f74f4_45f;          // 0x9f74f4
extern float g_9f74f0_45f;          // 0x9f74f0
extern float g_9f74ec_45f;          // 0x9f74ec
extern int g_bfcd9c_45f;            // 0xbfcd9c
extern int g_bfc45c_45f;            // 0xbfc45c
extern float g_bfc44c_45f[3];       // 0xbfc44c
extern float g_bfcd50_45f[3];       // 0xbfcd50
extern float g_bfcdbc_45f[16];      // 0xbfcdbc
extern char g_9f74ac_45f;           // 0x9f74ac
extern char g_9f7045_45f;           // 0x9f7045
extern char g_9f7046_45f;           // 0x9f7046
extern float g_9f74a0_45f;          // 0x9f74a0
extern float g_9f74a4_45f;          // 0x9f74a4
extern float g_9f74a8_45f;          // 0x9f74a8
extern int g_ca3da8_45f;            // 0xca3da8
extern unsigned int* g_9f74c4_45f;  // 0x9f74c4
extern unsigned int g_bfc448_45f[]; // 0xbfc448
extern unsigned int g_abaa60_45f[]; // 0xabaa60
extern float g_c0fd58_45f;          // 0xc0fd58
extern unsigned int g_c0fd6c_45f;   // 0xc0fd6c
extern float g_c0fd50_45f;          // 0xc0fd50
extern unsigned int g_c0fd60_45f;   // 0xc0fd60
extern float g_c0fd4c_45f;          // 0xc0fd4c
extern unsigned int g_c0fd68_45f;   // 0xc0fd68
extern unsigned int g_c0fd70_45f;   // 0xc0fd70
extern unsigned int g_c0fd78_45f;   // 0xc0fd78
extern unsigned int g_c0fd64_45f;   // 0xc0fd64
extern unsigned int g_c0fd40_45f;   // 0xc0fd40
extern float g_9f7500_45f;          // 0x9f7500
extern unsigned int g_9f751c_45f;   // 0x9f751c
extern float g_9f74fc_45f;          // 0x9f74fc
extern unsigned int g_9f7510_45f;   // 0x9f7510
extern float g_9f74f8_45f;          // 0x9f74f8
extern unsigned int g_9f7524_45f;   // 0x9f7524
extern unsigned int g_9f7518_45f;   // 0x9f7518
extern unsigned int g_9f7520_45f;   // 0x9f7520
extern unsigned int g_9f750c_45f;   // 0x9f750c
extern unsigned int g_9f7514_45f;   // 0x9f7514
extern unsigned int g_9f7508_45f;   // 0x9f7508
extern char g_9f74ae_45f;           // 0x9f74ae
extern char g_9f74af_45f;           // 0x9f74af
extern float g_9f74b0_45f;          // 0x9f74b0
extern short g_9f74b8_45f;          // 0x9f74b8
extern short g_9f74b4_45f;          // 0x9f74b4
extern unsigned int g_c9bf7c_45f[]; // 0xc9bf7c
extern unsigned int g_9f7440_45f[]; // 0x9f7440
extern unsigned int g_9f7498_45f;   // 0x9f7498
extern unsigned int g_9f7494_45f;   // 0x9f7494
extern unsigned int g_9f7490_45f;   // 0x9f7490
extern int g_bffbdc_45f;            // 0xbffbdc
extern unsigned char g_c33987_45f;  // 0xc33987
extern unsigned char g_c33988_45f;  // 0xc33988
extern int g_9f748c_45f;            // 0x9f748c
extern CAudioHelper_45f gAudio_45f; // 0x93c998
extern CAudioHelper_45f gAERadio;   // 0x93b9e0 (the radio; GetRadioStation 0x4f38d0 is called on it)
extern CCamHelper_45f gCam_45f;     // 0xbfc448
extern char g_8a1d6c_45f[];         // 0x8a1d6c

struct CVehicle_70ffe0 {
    void Func_70ffe0(int a0); // 0x70ffe0 (thiscall on the vehicle)
};
void Func_5b34c0(int a0, int a1, int a2);                                                                                   // 0x5b34c0
void Func_57c480(void* ent);                                                                                                // 0x57c480
void Func_57c410(void* ent);                                                                                                // 0x57c410
void Func_548800();                                                                                                         // 0x548800
int Func_5488b0(const char* name);                                                                                          // 0x5488b0
void Func_548910(int fd, const void* buf, int size);                                                                        // 0x548910
void Func_548970(int fd);                                                                                                   // 0x548970
void Func_548760(const char* dir);                                                                                          // 0x548760
void Func_408b00(int model, int flags);                                                                                     // 0x408b00
void Func_40fc00(int a0);                                                                                                   // 0x40fc00
void* Func_6009a0(int size, int poolIdx);                                                                                   // 0x6009a0
void Func_5bc1d0(void* ped, int a1);                                                                                        // 0x5bc1d0
float* Func_5b3220(void* out, const void* a, const void* b);                                                                // 0x5b3220
void Func_8260c0(void* m);                                                                                                  // 0x8260c0
void Func_825120(int frame);                                                                                                // 0x825120
void* Func_825980(int frame);                                                                                               // 0x825980
char Func_584a90(void* p0, void* p1, void* p2, void* p3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11); // 0x584a90
void Func_8229e0(int a0, float a1);                                                                                         // 0x8229e0
void Func_8534bd(void* p);                                                                                                  // 0x8534bd
void* Func_852ef2(unsigned int sz);                                                                                         // 0x852ef2
void Func_53b260(int h, int m, int s);                                                                                      // 0x53b260
int Func_585c80(void* pos);                                                                                                 // 0x585c80
void Func_410790();                                                                                                         // 0x410790
void Func_40fd60(void* pos);                                                                                                // 0x40fd60
void Func_74e1a0();                                                                                                         // 0x74e1a0
void* Func_71d280(int size, int poolIdx);                                                                                   // 0x71d280
void Func_74e180();                                                                                                         // 0x74e180
void Func_75a5f0();                                                                                                         // 0x75a5f0
void Func_5b8ae0(float a0, float a1, float a2, float a3);                                                                   // 0x5b8ae0
struct CVec3Arg_464970 {
    float x, y, z;
};
typedef char CVec3Arg_464970_size_check[sizeof(CVec3Arg_464970) == 12 || sizeof(void*) != 4 ? 1 : -1];
void Func_5b8ae0_v(CVec3Arg_464970 centre, float radius); // 0x5b8ae0
void Func_74c940();                                       // 0x74c940
void Func_775fc0();                                       // 0x775fc0
void Func_769590();                                       // 0x769590
void Func_734ac0();                                       // 0x734ac0
struct CFireMgr_45f {
    void Func_5499a0(); // 0x5499a0
    void Func_5499e0(); // 0x5499e0
};
extern CFireMgr_45f gFireManager_45f; // 0xbff250
void Func_734230(float a0);           // 0x734230

// Forward declarations for internal drafted functions
void Func_4610f0(int param_1, float param_2, int* param_3);
int Func_461500(int param_1, char param_2, int param_3);
void Func_4616c0();
void Func_461940();
void Func_461a70();
int Func_461bd0();
void Func_461ff0();
__declspec(noinline) bool Func_462670(unsigned int param_1);
__declspec(noinline) bool Func_462780(unsigned int param_1);
void Func_463580();
void Func_4637d0();
void Func_463850();
void Func_463a40();
unsigned int Func_463c50(int* param_1, float param_2, unsigned int* param_3);

// 0x45f3e0
void Func_45f3e0(unsigned char param_1) {
    char* veh = *(char**)(gPlayers[gPlayerIndex] + 0xb0);
    if (*(char*)(veh + 0x4a4) == 2) {
        ((CVehicle_70ffe0*)veh)->Func_70ffe0(1);
        // the original re-reads the player's vehicle after the call
        veh = *(char**)(gPlayers[gPlayerIndex] + 0xb0);
        int idx = (int)(veh - gVehiclePool->objects) / 0xa18;
        gMissionEntities_497.Remove((unsigned int)(unsigned char)gVehiclePool->flags[idx] + idx * 0x100, 1);
    }
    veh = *(char**)(gPlayers[gPlayerIndex] + 0xb0);
    *(unsigned char*)(veh + 0x428) &= 0xf7;
    *(unsigned int*)(gPlayers[gPlayerIndex] + 0xe0) = gTimeInMs_462;
    gPlayers[gPlayerIndex][0xdd] = 1;
    gPlayers[gPlayerIndex][0xde] = (char)param_1;
    gPlayers[gPlayerIndex][0xdf] = 1;
}

// 0x45f500
void __stdcall Func_45f500(unsigned int* param_1) {
    param_1[0] = g_c007c4_45f;
    param_1[1] = g_c007c8_45f;
}

// 0x460120
void CUnk_45f3e0::Func_460120(CUnk_45f3e0* p0, float a1) {
    char* rec = (char*)this;
    char* v = (char*)p0;
    if (!v)
        return;

    CMatrix_45f m1, m2;
    ((CMatrix_45f*)(rec + 4))->InitFromCompressed(&m1);
    m2.CopyFrom(p0->field_14);
    ((CBulkView_45f3e0*)&m2)->Func_45f4a0(1.0f - a1);
    ((CBulkView_45f3e0*)&m1)->Func_45f4a0(a1);
    m2.Add(&m1);
    m2.CopyToMatrix(p0->field_14);

    (*(unsigned int*)&p0->pad_3c[20]) = 0;
    (*(unsigned int*)&p0->pad_3c[24]) = 0;
    (*(unsigned int*)&p0->pad_3c[28]) = 0;
    (*(float*)&p0->pad_3c[1156]) = (float)((unsigned int)(unsigned char)rec[2] * 4);
    (*(float*)&p0->pad_3c[1120]) = (float)(unsigned char)rec[3] / 100.0f;

    if ((*(int*)&p0->pad_3c[1364]) == 0)
        Func_5b34c0((*(int*)&this->pad_18[4]), (intptr_t)v, 1);

    float moveScale = 1.0f / 8000.0f;
    (*(float*)&p0->pad_3c[8]) = (float)(int)(signed char)rec[0x20] * moveScale;
    (*(float*)&p0->pad_3c[12]) = (float)(int)(signed char)rec[0x21] * moveScale;
    (*(float*)&p0->pad_3c[16]) = (float)(int)(signed char)rec[0x22] * moveScale;

    unsigned int flags = (*(unsigned int*)&p0->pad_18[4]);
    unsigned int b2f = (unsigned char)rec[0x2f];
    flags ^= ((b2f << 6) ^ flags) & 0x80u;
    flags ^= ((b2f << 0x1c) ^ flags) & 0x40000000u;
    flags = ((b2f << 0x1c) ^ flags) & 0x7fffffffu ^ (b2f << 0x1c);
    (*(unsigned int*)&p0->pad_18[4]) = flags;

    float steer = 0.0f;
    if ((*(short*)&p0->pad_18[10]) == 0x1b0)
        (*(float*)&p0->pad_850[252]) = (float)(int)(signed char)rec[0x23] / 40.764328f;
    else
        steer = (float)(int)(signed char)rec[0x23] / 50.0f;
    (*(float*)&p0->pad_3c[1112]) = steer;

    if ((*(int*)&p0->pad_3c[1364]) == 0) {
        for (int k = 0; k < 4; k++) {
            *(float*)(v + 0x7d4 + k * 4) = (float)(int)(signed char)rec[0x24 + k] / 50.0f;
            *(float*)(v + 0x828 + k * 4) = (float)(int)(signed char)rec[0x28 + k] / 40.764328f;
        }
        (*(float*)&p0->pad_3c[1464]) = (float)(int)(signed char)rec[0x18] / 20.222929f;
        (*(float*)&p0->pad_3c[1488]) = (float)(int)(signed char)rec[0x19] / 20.222929f;
        (*(float*)&p0->pad_3c[1468]) = (*(float*)&p0->pad_3c[1464]);
        (*(float*)&p0->pad_3c[1492]) = (*(float*)&p0->pad_3c[1488]);
        if (rec[0x18] != 0)
            v[0x5ab] = 1;
        if (rec[0x19] != 0)
            v[0x5ac] = 1;
        CDamageMgr_45f* dmg = (CDamageMgr_45f*)(v + 0x5a0);
        for (int d = 0; d < 6; d++) {
            if (((unsigned char)rec[0x2c] & (1 << d)) && dmg->GetDoorStatus(d) != 4) {
                dmg->SetDoorStatus(d, 4);
                ((CVehHelper_45f*)v)->SetDoorDamage(d, 1);
            }
        }
    }

    if (((*(unsigned char*)&p0->pad_3c[1009]) & 2) == 0)
        (*(unsigned char*)&p0->pad_3c[1004]) |= 0x10;
    else
        (*(unsigned char*)&p0->pad_3c[1004]) &= 0xef;

    if ((*(int*)&p0->pad_3c[1364]) == 0)
        v[0x961] = 4;

    v[0x2f] = (char)gCurrArea;
    Func_57c480(v);
    Func_57c410(v);
    (*(unsigned int*)&p0->pad_3c[4]) ^= ((b2f << 0x1d) ^ (*(unsigned int*)&p0->pad_3c[4])) & 0x20000000u;
}

// 0x4605f0
void CReplayRec_462_Ext::Func_4605f0(int* param_2, int param_3) {
    char* rec = (char*)this;
    rec[0] = 0xf;
    ((CReplayRec_462*)this)->StoreVehicle((char*)param_2, param_3);
    rec[0x34] = (char)(int)(CallVfunc_bc_462((char*)param_2)->z * 50.0);
    rec[0x35] = (char)(int)(CallVfunc_bc_462((char*)param_2)->y * 50.0);
}

// 0x460650
void CReplayRec_462_Ext::Func_460650(int* param_2, float param_3) {
    char* rec = (char*)this;
    ((CUnk_45f3e0*)this)->Func_460120((CUnk_45f3e0*)param_2, param_3);
    float y = (float)(int)(signed char)rec[0x35] / 50.0f;
    CallVfunc_bc_462((char*)param_2)->y = y;
    float z = (float)(int)(signed char)rec[0x34] / 50.0f;
    CallVfunc_bc_462((char*)param_2)->z = z;
    *((char*)param_2 + 0x5c8) = 0;
    ((CVehHelper_45f*)param_2)->FixBike_6e5920();
}

// 0x4606d0
void CReplayRec_462_Ext::Func_4606d0(int* param_2, int param_3) {
    char* rec = (char*)this;
    rec[0] = 2;
    ((CReplayRec_462*)this)->StoreVehicle((char*)param_2, param_3);
    rec[0x34] = (char)(int)(CallVfunc_bc_462((char*)param_2)->z * 50.0);
    rec[0x35] = (char)(int)(CallVfunc_bc_462((char*)param_2)->y * 50.0);
}

// 0x460730
void CReplayRec_462_Ext::Func_460730(int* param_2, float param_3) {
    char* rec = (char*)this;
    ((CUnk_45f3e0*)this)->Func_460120((CUnk_45f3e0*)param_2, param_3);
    float y = (float)(int)(signed char)rec[0x35] / 50.0f;
    CallVfunc_bc_462((char*)param_2)->y = y;
    float z = (float)(int)(signed char)rec[0x34] / 50.0f;
    CallVfunc_bc_462((char*)param_2)->z = z;
    *((char*)param_2 + 0x5c8) = 0;
    ((CVehHelper_45f*)param_2)->FixBike_6e5920();
}

// 0x4609b0
void Func_4609b0() {
    Func_548800();
    int fd = Func_5488b0("replay.rep");
    if (fd >= 0) {
        Func_548910(fd, "GtaSA29", 8);
        int i = 0;
        while (i < 8 && gReplayBufferState_9f7540[i] != 2)
            i++;
        int idx = (i + 1) % 8;
        while (gReplayBufferState_9f7540[idx] != 2 && gReplayBufferState_9f7540[idx] != 1)
            idx = (idx + 1) % 8;
        Func_548910(fd, g_9f7548_462 + idx * 100000, 100000);
        while (gReplayBufferState_9f7540[idx] != 2) {
            idx = (idx + 1) % 8;
            Func_548910(fd, g_9f7548_462 + idx * 100000, 100000);
        }
        Func_548970(fd);
    }
    Func_548760(g_8a1d6c_45f);
}

// 0x4610f0
void Func_4610f0(int param_1, float param_2, int* param_3) {
    char* rec = (char*)(param_3[1] + param_3[0]);
    if (param_1 != 0) {
        char* p = (char*)param_1;
        float heading = (float)((int)(signed char)rec[2] * 0.024531250819563866);
        *(float*)(p + 0x558) = heading;
        *(float*)(p + 0x55c) = heading;

        CMatrix_45f m1, m2;
        ((CMatrix_45f*)(rec + 0x18))->InitFromCompressed(&m1);
        m2.CopyFrom(*(void**)(p + 0x14));
        ((CBulkView_45f3e0*)&m2)->Func_45f4a0(1.0f - param_2);
        ((CBulkView_45f3e0*)&m1)->Func_45f4a0(param_2);
        m2.Add(&m1);
        m2.CopyToMatrix(*(void**)(p + 0x14));

        int* vehRef = (int*)(p + 0x58c);
        if (rec[3] == 0) {
            *(unsigned int*)(p + 0x46c) &= ~0x100u;
            if (*vehRef != 0)
                ((CEntityRef_45f*)*vehRef)->CleanUpOldReference(vehRef);
            *vehRef = 0;
        } else {
            if (*vehRef != 0)
                ((CEntityRef_45f*)*vehRef)->CleanUpOldReference(vehRef);
            int slot = g_9f7054_45f[(unsigned char)rec[3]];
            int veh = (!(gVehiclePool->flags[slot] & 0x80)) ? (intptr_t)(gVehiclePool->objects + slot * 0xa18) : 0;
            *vehRef = veh;
            if (veh != 0) {
                ((CEntityRef_45f*)veh)->RegisterReference(vehRef);
                if (rec[3] == 0)
                    *(unsigned int*)(p + 0x46c) &= ~0x100u;
                else
                    *(unsigned int*)(p + 0x46c) |= 0x100u;
            }
        }

        if ((int)*(short*)(rec + 0x2e) != *(int*)(p + 0x4d4)) {
            *(int*)(p + 0x4d4) = (int)*(short*)(rec + 0x2e);
            if (p == FindPlayerPed(-1))
                ((CPedHelper_45f*)p)->UpdatePlayerInfo_6261d0();
        }

        unsigned int flags = *(unsigned int*)(p + 0x1c);
        unsigned int b31 = (unsigned char)rec[0x31];
        flags ^= ((b31 << 7) ^ flags) & 0x80u;
        flags ^= ((b31 << 0x1d) ^ flags) & 0x40000000u;
        flags = ((b31 << 0x1d) ^ flags) & 0x7fffffffu ^ (b31 << 0x1d);
        *(unsigned int*)(p + 0x1c) = flags;

        *(float*)(p + 0x12c) = (float)(unsigned char)rec[0x30] / 100.0f;
        Func_45fb50(param_1, (unsigned short*)(rec + 4));
        ((CPedHelper_45f*)p)->RemoveWeaponModel(-1);
        if (*(short*)(rec + 0x2c) != -1) {
            int wmodel = *(short*)(rec + 0x2c);
            if (g_95c8b0_45f[wmodel * 0x14] == 1)
                ((CPedHelper_45f*)p)->AddWeaponModel(wmodel);
            else
                Func_408b00(wmodel, 0);
        }
        p[0x2f] = (char)gCurrArea;
        Func_57c480(p);
        Func_57c410(p);
    }
    *param_3 += 0x34;
}

// 0x461410
void CReplayTrainRec_462::Func_461410(int param_2, float param_3) {
    char* rec = (char*)this;
    char* v = (char*)param_2;
    ((CUnk_45f3e0*)this)->Func_460120((CUnk_45f3e0*)param_2, param_3);
    *(unsigned int*)(v + 0x5a4) = (*(unsigned int*)&this->trainSpeed);
    *(unsigned int*)(v + 0x5a8) = (*(unsigned int*)&this->currentRailDistance);
    *(unsigned int*)(v + 0x5ac) = (*(unsigned int*)&this->length);
    v[0x5c0] = rec[0x48];
    if ((*(int*)&this->prevCarriageRef) != 0) {
        int* ref = (int*)(v + 0x5d0);
        if (*ref != 0)
            ((CEntityRef_45f*)*ref)->CleanUpOldReference(ref);
        int slot = g_9f7054_45f[(*(int*)&this->prevCarriageRef)];
        int veh = (!(gVehiclePool->flags[slot] & 0x80)) ? (intptr_t)(gVehiclePool->objects + slot * 0xa18) : 0;
        *ref = veh;
        if (veh != 0)
            ((CEntityRef_45f*)veh)->RegisterReference(ref);
    }
    if ((*(int*)&this->nextCarriageRef) != 0) {
        int* ref = (int*)(v + 0x5d4);
        if (*ref != 0)
            ((CEntityRef_45f*)*ref)->CleanUpOldReference(ref);
        int slot = g_9f7054_45f[(*(int*)&this->nextCarriageRef)];
        int veh = (!(gVehiclePool->flags[slot] & 0x80)) ? (intptr_t)(gVehiclePool->objects + slot * 0xa18) : 0;
        *ref = veh;
        if (veh != 0)
            ((CEntityRef_45f*)veh)->RegisterReference(ref);
    }
}

// 0x461500
int Func_461500(int param_1, char param_2, int param_3) {
    char* rec = (char*)param_1;
    int slot = g_9f7210[(unsigned char)rec[1]];
    if (slot < 0 || (!(gPedPool->flags[slot] & 0x80) && gPedPool->objects + slot * 0x7c4 != 0))
        return 0;

    if (rec[4] == 0 && param_2 != 0) {
        Func_408b00(*(short*)(rec + 2), 0);
        Func_40fc00(0);
    }
    if (g_95c8b0_45f[*(short*)(rec + 2) * 0x14] != 1) {
        Func_408b00(*(short*)(rec + 2), 0);
        return 0;
    }

    char* ped = 0;
    if (rec[4] == 0) {
        void* mem = Func_6009a0(0x7a4, g_9f7210[(unsigned char)rec[1]] << 8);
        if (mem)
            ped = (char*)((CPedHelper_45f*)mem)->CtorPlayerPed(0, 1);
        Func_460e30(*(unsigned int**)(*(char**)(ped + 0x480) + 4), param_3);
        Func_5bc1d0(ped, 1);
    } else {
        if (param_2 != 0)
            return 0;
        void* mem = Func_6009a0(0x79c, g_9f7210[(unsigned char)rec[1]] << 8);
        if (mem)
            ped = (char*)((CPedHelper_45f*)mem)->CtorCivilianPed((unsigned char)rec[4], *(short*)(rec + 2));
    }

    *(unsigned int*)(ped + 0x478) |= 0x200000u;
    *(unsigned char*)(ped + 0x36) = (*(unsigned char*)(ped + 0x36) & 7) | 8;
    ((CMatrix_45f*)*(void**)(ped + 0x14))->SetUnity();
    ((CPedHelper_45f*)ped)->SetPedState(3);
    Func_57c480(ped);
    Func_57c410(ped);
    return (intptr_t)ped;
}

// 0x4616c0
void Func_4616c0() {
    int frame = *(int*)(g_bfcd9c_45f + 4);
    if (g_9f74b7_45f == 1) {
        g_bfcdbc_45f[12] = g_9f7050_45f;
        g_bfcdbc_45f[13] = g_9f704c_45f;
        g_bfcdbc_45f[14] = g_9f7048_45f + 15.0f;
        g_bfcdbc_45f[4] = 0.0f;
        g_bfcdbc_45f[5] = 0.0f;
        g_bfcdbc_45f[6] = -1.0f;
        g_bfcdbc_45f[8] = 0.0f;
        g_bfcdbc_45f[9] = 1.0f;
        g_bfcdbc_45f[10] = 0.0f;
        g_bfcdbc_45f[0] = 1.0f;
        g_bfcdbc_45f[1] = 0.0f;
        g_bfcdbc_45f[2] = 0.0f;
    } else if (g_9f74b7_45f == 2) {
        g_bfcdbc_45f[12] = g_9f74f4_45f;
        g_bfcdbc_45f[13] = g_9f74f0_45f;
        g_bfcdbc_45f[14] = g_9f74ec_45f;
        CVector_45f fwd;
        fwd.x = g_9f7050_45f - g_9f74f4_45f;
        fwd.y = g_9f704c_45f - g_9f74f0_45f;
        fwd.z = g_9f7048_45f - g_9f74ec_45f;
        fwd.Normalise();
        CVector_45f up = {0.0f, 0.0f, 1.0f};
        CVector_45f right, tmp;
        float* r = Func_5b3220(&tmp, &up, &fwd);
        right.x = r[0];
        right.y = r[1];
        right.z = r[2];
        right.Normalise();
        float* u = Func_5b3220(&tmp, &fwd, &right);
        up.x = u[0];
        up.y = u[1];
        up.z = u[2];
        up.Normalise();
        g_bfcdbc_45f[4] = fwd.x;
        g_bfcdbc_45f[5] = fwd.y;
        g_bfcdbc_45f[6] = fwd.z;
        g_bfcdbc_45f[8] = up.x;
        g_bfcdbc_45f[9] = up.y;
        g_bfcdbc_45f[10] = up.z;
        g_bfcdbc_45f[0] = right.x;
        g_bfcdbc_45f[1] = right.y;
        g_bfcdbc_45f[2] = right.z;
    }
    if (g_9f74b7_45f == 1 || g_9f74b7_45f == 2) {
        *(float*)(frame + 0x40) = g_bfcdbc_45f[12];
        *(float*)(frame + 0x44) = g_bfcdbc_45f[13];
        *(float*)(frame + 0x48) = g_bfcdbc_45f[14];
        *(float*)(frame + 0x30) = g_bfcdbc_45f[4];
        *(float*)(frame + 0x34) = g_bfcdbc_45f[5];
        *(float*)(frame + 0x38) = g_bfcdbc_45f[6];
        *(float*)(frame + 0x20) = g_bfcdbc_45f[8];
        *(float*)(frame + 0x24) = g_bfcdbc_45f[9];
        *(float*)(frame + 0x28) = g_bfcdbc_45f[10];
        *(float*)(frame + 0x10) = g_bfcdbc_45f[0];
        *(float*)(frame + 0x14) = g_bfcdbc_45f[1];
        *(float*)(frame + 0x18) = g_bfcdbc_45f[2];
    }
    float* camPos = g_bfc45c_45f ? (float*)(g_bfc45c_45f + 0x30) : g_bfc44c_45f;
    g_bfcd50_45f[0] = camPos[0];
    g_bfcd50_45f[1] = camPos[1];
    g_bfcd50_45f[2] = camPos[2];
    gCam_45f.SetFadeColour(0, 1);
    Func_8260c0((void*)(frame + 0x10));
    Func_825120(frame);
    Func_825980(frame);
}

// 0x461940
void Func_461940() {
    CPool_462* peds = gPedPool;
    CPool_462* vehs = gVehiclePool;
    for (int i = vehs->size; i;) {
        i--;
        if (!(vehs->flags[i] & 0x80)) {
            char* v = vehs->objects + i * 0xa18;
            if (v)
                Func_57c480(v);
        }
    }
    for (int i = peds->size; i;) {
        i--;
        if (!(peds->flags[i] & 0x80)) {
            char* p = peds->objects + i * 0x7c4;
            if (p) {
                Func_57c480(p);
                if (*(int*)(p + 0x134) != 0)
                    gRealTimeShadows.Func_745190(*(int*)(p + 0x134));
            }
        }
    }
}

// 0x461a70
void Func_461a70() {
    for (int i = 0; i < 8; i++) {
        if (gReplayBufferState_9f7540[i] != 0) {
            char* buf = g_9f7548_462 + i * 100000;
            int off = 0;
            while (buf[off] != 0) {
                char* rec = buf + off;
                unsigned char type = *(unsigned char*)rec;
                switch (type) {
                    case 1:
                        Func_408b00(*(short*)(buf + off + 0x1a), 0);
                        break;
                    case 2:
                        Func_408b00(*(short*)(buf + off + 0x1a), 0);
                        break;
                    case 3:
                        Func_408b00(*(short*)(buf + off + 2), 0);
                        break;
                }
                off += (int)ReplaySize_460eb0(*(unsigned char*)rec);
            }
        }
    }
    Func_40fc00(0);
}

// 0x461bd0
int Func_461bd0() {
    int playerPed = 0;
    for (int i = 0; i < 8; i++) {
        int idx = ((unsigned char)g_9f7530_462 + i) % 8;
        if (gReplayBufferState_9f7540[idx] != 0) {
            char* buf = g_9f7548_462 + idx * 100000;
            int off = 0;
            while (buf[off] != 0) {
                char type = buf[off];
                if (type == 3) {
                    if (playerPed == 0)
                        playerPed = Func_461500((intptr_t)(buf + off), 1, (intptr_t)(buf + off + 8));
                } else if (type == 4 && playerPed != 0) {
                    int slot = g_9f7210[(unsigned char)buf[off + 1]];
                    if (slot >= 0) {
                        int ped = (!(gPedPool->flags[slot] & 0x80)) ? (intptr_t)(gPedPool->objects + slot * 0x7c4) : 0;
                        if (ped == playerPed) {
                            int cursor[2] = {off, (intptr_t)buf};
                            Func_4610f0(ped, 1.0f, cursor);
                            return playerPed;
                        }
                    }
                }
                off += (int)Func_460eb0((unsigned char)type);
            }
        }
    }
    return 0;
}

static __forceinline float Clamp461(float x) { return x < 15.0 ? (x > 2.0f ? x : 2.0f) : 15.0f; }
static __forceinline float ABS461(float x) { return x >= 0.0f ? x : -x; }

// 0x461ff0
void Func_461ff0() {
    if (g_9f74ac_45f != 0) {
        GetPad(0);
        float dx = g_c007c4_f_45f * 0.005f;
        GetPad(0);
        float dy = g_c007c8_f_45f * 0.005f;
        if (ABS461(dx) > 0.001f || ABS461(dy) > 0.001f) {
            if (g_9f749c_462 == 0) {
                float* camPos = g_bfc45c_45f ? (float*)(g_bfc45c_45f + 0x30) : g_bfc44c_45f;
                CVector ppos;
                CVector* pp = FindPlayerCoors_560ce0(&ppos, -1);
                CVector d;
                d.x = pp->x - camPos[0];
                d.y = pp->y - camPos[1];
                d.z = pp->z - camPos[2];
                float dist = (float)sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
                g_9f74a0_45f = dist;
                g_9f74a0_45f = Clamp461(g_9f74a0_45f);
                CVector ppos2, ppos3;
                g_9f74a8_45f = (float)atan2(camPos[1] - FindPlayerCoors_560ce0(&ppos2, -1)->y, camPos[0] - FindPlayerCoors_560ce0(&ppos3, -1)->x);
            }
            g_9f749c_462 = 0x3c;
        }
        if (g_9f7045_45f == 0) {
            if (g_9f749c_462 != 0) {
                g_9f74a8_45f += dx;
                g_9f749c_462--;
                GetPad(0);
                if (g_c007b8_45f != 0 && (GetPad(0), g_c007b9_45f != 0)) {
                    g_9f74a0_45f += dy * 2.0f;
                    if (g_9f74a0_45f >= 15.0f)
                        g_9f74a0_45f = 15.0f;
                    else if (g_9f74a0_45f <= 2.0f)
                        g_9f74a0_45f = 2.0f;
                } else {
                    g_9f74a4_45f += dy;
                    if (g_9f74a4_45f < -0.5f)
                        g_9f74a4_45f = -0.5f;
                    if (g_9f74a4_45f > 1.0f)
                        g_9f74a4_45f = 1.0f;
                }
                int frame = *(int*)(g_bfcd9c_45f + 4);
                CVector_45f offs;
                float cElev = (float)cos(g_9f74a4_45f);
                offs.x = (float)sin(g_9f74a8_45f) * g_9f74a0_45f * cElev;
                offs.y = (float)cos(g_9f74a8_45f) * g_9f74a0_45f * cElev;
                offs.z = (float)sin(g_9f74a4_45f) * g_9f74a0_45f;
                CVector_45f cam = offs;
                float target[3] = {g_9f7050_45f, g_9f704c_45f, g_9f7048_45f};
                cam.x = target[0] + offs.x;
                cam.y = target[1] + offs.y;
                cam.z = target[2] + offs.z;
                float hit[12];
                int hitEnt = 0;
                if (Func_584a90(&offs, &cam, hit, &hitEnt, 1, 0, 0, 0, 0, 1, 1, 0)) {
                    CVector_45f d = {g_9f7050_45f - hit[0], g_9f704c_45f - hit[1], g_9f7048_45f - hit[2]};
                    d.Normalise();
                    cam.x = hit[0] + d.x * 0.3f;
                    cam.y = hit[1] + d.y * 0.3f;
                    cam.z = hit[2] + d.z * 0.3f;
                }
                CVector_45f fwd = {g_9f7050_45f - cam.x, g_9f704c_45f - cam.y, g_9f7048_45f - cam.z};
                fwd.Normalise();
                CVector_45f up = {0.0f, 0.0f, 1.0f};
                CVector_45f right, tmp;
                float* r = Func_5b3220(&tmp, &up, &fwd);
                right.x = r[0];
                right.y = r[1];
                right.z = r[2];
                right.Normalise();
                float* u = Func_5b3220(&tmp, &fwd, &right);
                up.x = u[0];
                up.y = u[1];
                up.z = u[2];
                up.Normalise();
                g_bfcdbc_45f[12] = cam.x;
                g_bfcdbc_45f[13] = cam.y;
                g_bfcdbc_45f[14] = cam.z;
                g_bfcdbc_45f[4] = fwd.x;
                g_bfcdbc_45f[5] = fwd.y;
                g_bfcdbc_45f[6] = fwd.z;
                g_bfcdbc_45f[8] = up.x;
                g_bfcdbc_45f[9] = up.y;
                g_bfcdbc_45f[10] = up.z;
                g_bfcdbc_45f[0] = right.x;
                g_bfcdbc_45f[1] = right.y;
                g_bfcdbc_45f[2] = right.z;
                *(float*)(frame + 0x40) = g_bfcdbc_45f[12];
                *(float*)(frame + 0x44) = g_bfcdbc_45f[13];
                *(float*)(frame + 0x48) = g_bfcdbc_45f[14];
                *(float*)(frame + 0x30) = g_bfcdbc_45f[4];
                *(float*)(frame + 0x34) = g_bfcdbc_45f[5];
                *(float*)(frame + 0x38) = g_bfcdbc_45f[6];
                *(float*)(frame + 0x20) = g_bfcdbc_45f[8];
                *(float*)(frame + 0x24) = g_bfcdbc_45f[9];
                *(float*)(frame + 0x28) = g_bfcdbc_45f[10];
                *(float*)(frame + 0x10) = g_bfcdbc_45f[0];
                *(float*)(frame + 0x14) = g_bfcdbc_45f[1];
                *(float*)(frame + 0x18) = g_bfcdbc_45f[2];
                gCam_45f.SetFadeColour(0, 1);
                Func_8260c0((void*)(frame + 0x10));
                Func_825120(frame);
                Func_825980(frame);
            }
        } else {
            g_9f749c_462 = 0;
        }
    }
    Func_8229e0(g_ca3da8_45f, 70.0f);
    if (g_9f749c_462 != 0) {
        CPed* p = (CPed*)(FindPlayerPed(-1));
        if (((char*)p))
            p->m_flags |= 0x80u;
        CVehicle* v = (CVehicle*)(FindPlayerVehicle_560da0(-1, false));
        if (((char*)v))
            *(unsigned int*)(((char*)v) + 0x1c) |= 0x80u;
    }
}

// 0x462670
bool Func_462670(unsigned int param_1) {
    for (int i = 0; i < 8; i++) {
        if (gReplayBufferState_9f7540[i] != 0) {
            unsigned char* buf = (unsigned char*)(g_9f7548_462 + i * 100000);
            int off = 0;
            while (buf[off] != 0) {
                if (buf[off] == 3 && buf[off + 1] == param_1)
                    return 1;
                off += (int)Func_460eb0(buf[off]);
            }
        }
    }
    return 0;
}

// 0x462780
bool Func_462780(unsigned int param_1) {
    for (int i = 0; i < 8; i++) {
        if (gReplayBufferState_9f7540[i] != 0) {
            unsigned char* buf = (unsigned char*)(g_9f7548_462 + i * 100000);
            int off = 0;
            while (buf[off] != 0) {
                unsigned char type = buf[off];
                switch (type) {
                    case 1:
                    case 2:
                    case 0xf:
                    case 0x10:
                    case 0x11:
                    case 0x12:
                        if (buf[off + 1] == param_1)
                            return 1;
                        break;
                    case 4:
                        if (buf[off + 3] != 0 && (unsigned int)(buf[off + 3] - 1) == param_1)
                            return 1;
                        break;
                }
                off += (int)ReplaySize_460eb0(type);
            }
        }
    }
    return 0;
}

// 0x462d80
void Func_462d80() {
    g_9f7538_462[g_9f7534_462] = 0;
    gReplayBufferState_9f7540[(unsigned char)g_9f753c_462] = 1;
    g_9f753c_462 = (char)(((unsigned char)g_9f753c_462 + 1) % 8);
    gReplayBufferState_9f7540[(unsigned char)g_9f753c_462] = 2;
    g_9f7538_462 = g_9f7548_462 + (unsigned char)g_9f753c_462 * 100000;
    g_9f7534_462 = 0;
    g_9f7538_462[0] = 0;
    Func_4619f0();
}

// 0x4634c0
void Func_4634c0() {
    if (g_abaa48 == 1)
        return;
    CPool_462* peds = gPedPool;
    memset(g_9f7540_462, 0, 8); // all 8 bytes, as in Func_462c70
    g_9f7534_462 = 0;
    g_9f753c_462 = 0;
    g_9f7538_462 = g_9f7548_462;
    g_9f7540_462[0] = 2;
    g_9f7548_462[0] = 0;
    for (int i = peds->size; i;) {
        i--;
        if (!(peds->flags[i] & 0x80)) {
            char* p = peds->objects + i * 0x7c4;
            if (p)
                *(unsigned int*)(p + 0x470) &= ~0x2000u;
        }
    }
    CPool_462* vehs = gVehiclePool;
    for (int i = vehs->size; i;) {
        i--;
        if (!(vehs->flags[i] & 0x80)) {
            char* v = vehs->objects + i * 0xa18;
            if (v)
                v[0x42b] &= ~4;
        }
    }
}

// 0x463580
void Func_463580() {
    for (int i = 0; i < gPedPool->size; i++) {
        if (!(gPedPool->flags[i] & 0x80)) {
            char* p = gPedPool->objects + i * 0x7c4;
            if (p) {
                if ((*(unsigned int*)(p + 0x478) & 0x200000u) != 0) {
                    void* intel = *(void**)(p + 0x480);
                    if (intel != 0)
                        ((CPedHelper_45f*)intel)->ClearIntelligence_5626a0();
                    Func_57c480(p);
                    ((void(__thiscall*)(void*, int))(*(void***)p)[0])(p, 1);
                } else {
                    Func_57c410(p);
                }
            }
        }
    }
    for (int i = 0; i < gVehiclePool->size; i++) {
        if (!(gVehiclePool->flags[i] & 0x80)) {
            char* v = gVehiclePool->objects + i * 0xa18;
            if (v) {
                if ((*(unsigned char*)(v + 0x42f) & 8) != 0) {
                    Func_57c480(v);
                    ((void(__thiscall*)(void*, int))(*(void***)v)[0])(v, 1);
                } else {
                    Func_57c410(v);
                }
            }
        }
    }
    memcpy(g_bfc448_45f, g_9f74c4_45f, 0x35e * 4);
    Func_8534bd(g_9f74c4_45f);
    g_9f74c4_45f = 0;
    ((CTypedBulkView_45f3e0*)gPlayers[0])->Func_462910(g_abaa60_45f);
    g_c0fd58_45f = g_9f7500_45f;
    g_c0fd6c_45f = g_9f751c_45f;
    g_c0fd50_45f = g_9f74fc_45f;
    g_c0fd60_45f = g_9f7510_45f;
    g_c0fd4c_45f = g_9f74f8_45f;
    gTimeInMs_462 = g_9f7524_45f;
    g_9f74ae_45f++;
    g_c0fd68_45f = g_9f7518_45f;
    g_c0fd70_45f = g_9f7520_45f;
    g_c0fd78_45f = g_9f750c_45f;
    g_c0fd64_45f = g_9f7514_45f;
    g_abaa60_45f[1] = 0;
    g_abaa60_45f[2] = 0;
    g_abaa60_45f[3] = 0;
    g_abaa60_45f[0x61] = 0;
    g_c0fd40_45f = g_9f7508_45f;
    Func_53b260(g_9f74af_45f, g_9f74ae_45f, 0);
    gInterp = g_9f74b0_45f;
    gOldWeather = g_9f74b8_45f;
    gNewWeather = g_9f74b4_45f;
    gCurrArea = (unsigned char)g_9f7046_45f;
    g_c9bf7c_45f[0] = (unsigned int)g_9f7054_45f[0];
    for (int k = 0; k < 4; k++) {
        g_c9bf7c_45f[1 + k] = g_9f7440_45f[k];
        g_c9bf7c_45f[16 + k] = g_9f7440_45f[15 + k];
    }
}

// 0x4637d0
void Func_4637d0() {
    for (int i = 0; i < 0x8c; i++)
        g_9f7210[i] = -1;
    int dst = 0;
    int slot = 0;
    for (int off = 0; off < 0x43f30; off += 0x7c4, slot++) {
        if ((gPedPool->flags[slot] & 0x80) || gPedPool->objects + off == 0) {
            while (!Func_462670(dst)) {
                dst++;
                if (dst >= 0x8c)
                    return;
            }
            g_9f7210[dst] = slot;
            dst++;
            if (dst >= 0x8c)
                return;
        }
    }
}

// 0x463850
void Func_463850() {
    int dst = 0;
    for (int i = 0; i < 0x6e; i++)
        g_9f7058[i] = -1;
    int slot = 0;
    int off = 0;
    do {
        if ((gVehiclePool->flags[slot] & 0x80) || (intptr_t)gVehiclePool->objects + off == 0) {
            while (!Func_462780(dst)) {
                dst++;
                if (dst >= 0x6e)
                    return;
            }
            g_9f7058[dst] = slot;
            dst++;
            if (dst >= 0x6e)
                return;
        }
        off += 0xa18;
        slot++;
    } while (off < 0x45650);
}

// 0x463900
void Func_463900() {
    if (g_abaa48 != 1)
        return;
    Func_463580();
    g_abaa48 = 0;
    if (g_9f7047_462 != 0) {
        float pos[3] = {*(float*)&g_9f7498_45f, *(float*)&g_9f7494_45f, *(float*)&g_9f7490_45f};
        g_bffbdc_45f = Func_585c80(pos);
        Func_410790();
        Func_40fd60(pos);
    }
    g_9f7047_462 = 0;
    if (g_9f74ad_462 != 0) {
        Func_462c70();
        Func_4619f0();
    }
    // the first four calls take the object at 0xbfc448 (same address as g_bfc448_45f), not gAudio_45f
    ((CAudioHelper_45f*)g_bfc448_45f)->Func_518690(0, 0, 0);
    ((CAudioHelper_45f*)g_bfc448_45f)->Func_5172f0(0.0f, 0);
    ((CAudioHelper_45f*)g_bfc448_45f)->Func_517d00();
    ((CAudioHelper_45f*)g_bfc448_45f)->Func_5172f0(1.0f, 1);
    gFireManager_45f.Func_5499e0();
    gAudio_45f.SetEffectsMasterVolume(g_c33987_45f);
    gAudio_45f.SetMusicMasterVolume(g_c33988_45f);
    if (FindPlayerVehicle_560da0(-1, false) && ((*(unsigned char*)(FindPlayerVehicle_560da0(-1, false) + 0x36) & 0xf8) != 0x28)) {
        ((CVehHelper_45f*)(FindPlayerVehicle_560da0(-1, false) + 0x138))->Audio_5014f0();
        gAudio_45f.RetuneRadio_514110((unsigned char)g_9f748c_45f);
    }
}

// 0x463a40
void Func_463a40() {
    g_9f74c4_45f = (unsigned int*)Func_852ef2(0xd78);
    memcpy(g_9f74c4_45f, g_bfc448_45f, 0x35e * 4);
    ((CTypedBulkView_45f3e0*)g_abaa60_45f)->Func_462910((unsigned int*)gPlayers[0]);
    g_9f7500_45f = g_c0fd58_45f;
    *(unsigned int*)(gPlayers[0] + 4) = 0;
    *(unsigned int*)(gPlayers[0] + 8) = 0;
    g_9f74fc_45f = g_c0fd50_45f;
    *(unsigned int*)(gPlayers[0] + 0xc) = 0;
    *(unsigned int*)(gPlayers[0] + 0x184) = 0;
    g_9f74f8_45f = g_c0fd4c_45f;
    *(unsigned int*)(gPlayers[0] + 0x4c) = 0;
    *(unsigned int*)(gPlayers[0] + 0x50) = 0;
    g_9f74b0_45f = gInterp;
    g_9f7524_45f = gTimeInMs_462;
    g_9f7520_45f = g_c0fd70_45f;
    g_9f751c_45f = g_c0fd6c_45f;
    g_9f7518_45f = g_c0fd68_45f;
    g_9f7514_45f = g_c0fd64_45f;
    g_9f7510_45f = g_c0fd60_45f;
    g_9f750c_45f = g_c0fd78_45f;
    g_9f7508_45f = g_c0fd40_45f;
    g_9f74af_45f = gClockHours;
    g_9f74ae_45f = gClockMinutes;
    g_9f74b8_45f = gOldWeather;
    g_9f74b4_45f = gNewWeather;
    // copied in the original's order (high end, middle, low end)
    g_9f7440_45f[18] = g_c9bf7c_45f[19];
    g_9f7440_45f[17] = g_c9bf7c_45f[18];
    g_9f7440_45f[16] = g_c9bf7c_45f[17];
    g_9f7440_45f[15] = g_c9bf7c_45f[16];
    g_9f7440_45f[4] = g_c9bf7c_45f[5];
    g_9f7440_45f[5] = g_c9bf7c_45f[6];
    g_9f7440_45f[6] = g_c9bf7c_45f[7];
    g_9f7440_45f[7] = g_c9bf7c_45f[8];
    g_9f7440_45f[8] = g_c9bf7c_45f[9];
    g_9f7440_45f[9] = g_c9bf7c_45f[10];
    g_9f7440_45f[10] = g_c9bf7c_45f[11];
    g_9f7440_45f[11] = g_c9bf7c_45f[12];
    g_9f7440_45f[12] = g_c9bf7c_45f[13];
    g_9f7440_45f[13] = g_c9bf7c_45f[14];
    g_9f7440_45f[14] = g_c9bf7c_45f[15];
    g_9f7440_45f[3] = g_c9bf7c_45f[4];
    g_9f7440_45f[2] = g_c9bf7c_45f[3];
    g_9f7440_45f[1] = g_c9bf7c_45f[2];
    g_9f7440_45f[0] = g_c9bf7c_45f[1];
    g_9f7054_45f[0] = (int)g_c9bf7c_45f[0];
}

// 0x463c50
unsigned int Func_463c50(int* param_1, float param_2, unsigned int* param_3) {
    Func_74e1a0();
    for (;;) {
        CReplayTrainRec_462* rec = (CReplayTrainRec_462*)((char*)(param_1[0] + param_1[1]));
        char type = ((char*)rec)[0];
        if (type == 8) {
            param_1[0] += 4;
            Func_4616c0();
            return 0;
        }
        switch (type) {
            case 0: {
                unsigned char bufIdx = *(unsigned char*)(param_1 + 2);
                if (gReplayBufferState_9f7540[bufIdx] == 2) {
                    Func_463900();
                    return 1;
                }
                bufIdx = (unsigned char)((bufIdx + 1) % 8);
                *(unsigned char*)(param_1 + 2) = bufIdx;
                param_1[0] = 0;
                param_1[1] = (intptr_t)(g_9f7548_462 + bufIdx * 100000);
                break;
            }
            case 1: {
                int slot = g_9f7058[(unsigned char)((char*)rec)[1]];
                if ((gVehiclePool->flags[slot] & 0x80) || gVehiclePool->objects + slot * 0xa18 == 0) {
                    short model = (*(short*)&rec->modelId);
                    if (g_95c8b0_45f[model * 0x14] != 1) {
                        Func_408b00(model, 0);
                    } else {
                        char* v = 0;
                        switch (((char*)rec)[0x30]) {
                            case 0: {
                                void* m = Func_71d280(0x988, slot << 8);
                                if (m) v = (char*)((CVehHelper_45f*)m)->CtorAutomobile(model, 2, 1);
                                break;
                            }
                            case 1: {
                                void* m = Func_71d280(0x99c, slot << 8);
                                if (m) v = (char*)((CVehHelper_45f*)m)->CtorMonsterTruck(model, 2);
                                break;
                            }
                            case 2: {
                                void* m = Func_71d280(0x9bc, slot << 8);
                                if (m) v = (char*)((CVehHelper_45f*)m)->CtorQuadBike(model, 2);
                                break;
                            }
                            case 5: {
                                void* m = Func_71d280(0x7e8, slot << 8);
                                if (m) v = (char*)((CVehHelper_45f*)m)->CtorBoat(model, 2);
                                break;
                            }
                            case 6: {
                                void* m = Func_71d280(0x6ac, slot << 8);
                                if (m) v = (char*)((CVehHelper_45f*)m)->CtorTrain(model, 2);
                                break;
                            }
                            case 0xb: {
                                void* m = Func_71d280(0x9f4, slot << 8);
                                if (m) v = (char*)((CVehHelper_45f*)m)->CtorTrailer(model, 2);
                                break;
                            }
                        }
                        if (v) {
                            *(unsigned char*)(v + 0x42f) |= 8;
                            *(unsigned int*)(v + 0x1c) &= ~1u;
                            *(unsigned char*)(v + 0x36) = (*(unsigned char*)(v + 0x36) & 7) | 8;
                            ((CMatrix_45f*)(((char*)rec) + 4))->InitFromCompressed(*(void**)(v + 0x14));
                            v[0x434] = ((char*)rec)[0x2d];
                            v[0x435] = ((char*)rec)[0x2e];
                            if (*(int*)(v + 0x594) == 5)
                                *(unsigned char*)(v + 0x5ac) &= 0xfb;
                            Func_57c410(v);
                        }
                    }
                }
                slot = g_9f7058[(unsigned char)((char*)rec)[1]];
                if (!(gVehiclePool->flags[slot] & 0x80) && gVehiclePool->objects + slot * 0xa18 != 0) {
                    char* v = gVehiclePool->objects + slot * 0xa18;
                    ((CUnk_45f3e0*)((char*)rec))->Func_460120((CUnk_45f3e0*)v, param_2);
                }
                param_1[0] += 0x34;
                break;
            }
            case 2: {
                int slot = g_9f7058[(unsigned char)((char*)rec)[1]];
                if ((gVehiclePool->flags[slot] & 0x80) || gVehiclePool->objects + slot * 0xa18 == 0) {
                    short model = (*(short*)&rec->modelId);
                    if (g_95c8b0_45f[model * 0x14] == 1) {
                        void* m = Func_71d280(0x814, slot << 8);
                        char* v = m ? (char*)((CVehHelper_45f*)m)->CtorBike(model, 2) : 0;
                        if (v) {
                            *(unsigned char*)(v + 0x42f) |= 8;
                            *(unsigned int*)(v + 0x1c) &= ~1u;
                            *(unsigned char*)(v + 0x36) = (*(unsigned char*)(v + 0x36) & 7) | 8;
                            ((CMatrix_45f*)(((char*)rec) + 4))->InitFromCompressed(*(void**)(v + 0x14));
                            v[0x434] = ((char*)rec)[0x2d];
                            v[0x435] = ((char*)rec)[0x2e];
                            Func_57c410(v);
                        }
                    } else {
                        Func_408b00(model, 0);
                    }
                }
                slot = g_9f7058[(unsigned char)((char*)rec)[1]];
                if (!(gVehiclePool->flags[slot] & 0x80) && gVehiclePool->objects + slot * 0xa18 != 0) {
                    char* v = gVehiclePool->objects + slot * 0xa18;
                    ((CReplayRec_462_Ext*)((char*)rec))->Func_460730((int*)v, param_2);
                }
                param_1[0] += 0x38;
                break;
            }
            case 3:
                Func_461500((intptr_t)((char*)rec), 0, 0);
                param_1[0] += 8;
                break;
            case 4: {
                int slot = g_9f7210[(unsigned char)((char*)rec)[1]];
                if (slot < 0) {
                    param_1[0] += 0x34;
                } else {
                    int ped = (!(gPedPool->flags[slot] & 0x80)) ? (intptr_t)(gPedPool->objects + slot * 0x7c4) : 0;
                    Func_4610f0(ped, param_2, param_1);
                }
                break;
            }
            case 5: {
                float inv = 1.0f - param_2;
                for (int k = 0; k < 4; k++) {
                    g_bfcdbc_45f[k * 4 + 0] *= inv;
                    g_bfcdbc_45f[k * 4 + 1] *= inv;
                    g_bfcdbc_45f[k * 4 + 2] *= inv;
                }
                CMatrix_45f m;
                m.CopyFrom(((char*)rec) + 4);
                for (int k = 0; k < 4; k++) {
                    m.data[k * 4 + 0] *= param_2;
                    m.data[k * 4 + 1] *= param_2;
                    m.data[k * 4 + 2] *= param_2;
                }
                ((CMatrix_45f*)g_bfcdbc_45f)->Add(&m);
                int frame = *(int*)(g_bfcd9c_45f + 4);
                *(float*)(frame + 0x40) = g_bfcdbc_45f[12];
                *(float*)(frame + 0x44) = g_bfcdbc_45f[13];
                *(float*)(frame + 0x48) = g_bfcdbc_45f[14];
                *(float*)(frame + 0x30) = g_bfcdbc_45f[4];
                *(float*)(frame + 0x34) = g_bfcdbc_45f[5];
                *(float*)(frame + 0x38) = g_bfcdbc_45f[6];
                *(float*)(frame + 0x20) = g_bfcdbc_45f[8];
                *(float*)(frame + 0x24) = g_bfcdbc_45f[9];
                *(float*)(frame + 0x28) = g_bfcdbc_45f[10];
                *(float*)(frame + 0x10) = g_bfcdbc_45f[0];
                *(float*)(frame + 0x14) = g_bfcdbc_45f[1];
                *(float*)(frame + 0x18) = g_bfcdbc_45f[2];
                g_9f7050_45f = g_9f7050_45f * inv + *(float*)(((char*)rec) + 0x4c) * param_2;
                g_9f704c_45f = g_9f704c_45f * inv + *(float*)(((char*)rec) + 0x50) * param_2;
                g_9f7048_45f = g_9f7048_45f * inv + *(float*)(((char*)rec) + 0x54) * param_2;
                g_9f7045_45f = ((char*)rec)[1] != 0;
                gUnderWaterness = *(float*)(((char*)rec) + 0x58);
                param_1[0] += 0x5c;
                break;
            }
            case 6:
                Func_53b260(((char*)rec)[1], ((char*)rec)[2], 0);
                param_1[0] += 4;
                break;
            case 7:
                gOldWeather = (unsigned char)((char*)rec)[1];
                gNewWeather = (unsigned char)((char*)rec)[2];
                gInterp = (*(float*)&rec->matrix[0]);
                param_1[0] += 8;
                break;
            case 9:
                if (param_3)
                    *param_3 = (*(unsigned int*)&rec->matrix[0]);
                gTimeInMs_462 = (*(unsigned int*)&rec->matrix[0]);
                param_1[0] += 8;
                break;
            case 10: {
                unsigned int idx = (unsigned char)((char*)rec)[3];
                gRecords16[idx][0x18] = 1;
                for (int k = 0; k < 6; k++)
                    ((unsigned int*)gRecords16[idx])[k] = ((unsigned int*)(((char*)rec) + 4))[k];
                param_1[0] += 0x1c;
                break;
            }
            case 0xc:
                g_bfc4a4_462 = (*(int*)&rec->matrix[0]);
                g_bfc574 = (*(float*)&rec->matrix[4]);
                g_ce94e9 = ((char*)rec)[0xd] & 1;
                g_ce94ea = ((unsigned char)((char*)rec)[0xd] >> 1) & 1;
                gCurrArea = (unsigned char)((char*)rec)[0xc];
                param_1[0] += 0x10;
                break;
            case 0xd: {
                int slot = g_9f7058[(*(short*)&rec->health)];
                if (slot >= 0 && !(gVehiclePool->flags[slot] & 0x80)) {
                    char* v = gVehiclePool->objects + slot * 0xa18;
                    if (v) {
                        Func_57c480(v);
                        ((void(__thiscall*)(void*, int))(*(void***)v)[0])(v, 1);
                    }
                }
                param_1[0] += 4;
                break;
            }
            case 0xe: {
                int slot = g_9f7210[(*(short*)&rec->health)];
                if (slot >= 0 && !(gPedPool->flags[slot] & 0x80)) {
                    char* p = gPedPool->objects + slot * 0x7c4;
                    if (p) {
                        Func_57c480(p);
                        ((void(__thiscall*)(void*, int))(*(void***)p)[0])(p, 1);
                    }
                }
                param_1[0] += 4;
                break;
            }
            case 0xf: {
                int slot = g_9f7058[(unsigned char)((char*)rec)[1]];
                if ((gVehiclePool->flags[slot] & 0x80) || gVehiclePool->objects + slot * 0xa18 == 0) {
                    short model = (*(short*)&rec->modelId);
                    if (g_95c8b0_45f[model * 0x14] == 1) {
                        void* m = Func_71d280(0x838, slot << 8);
                        char* v = m ? (char*)((CVehHelper_45f*)m)->CtorBmx(model, 2) : 0;
                        if (v) {
                            *(unsigned char*)(v + 0x42f) |= 8;
                            *(unsigned int*)(v + 0x1c) &= ~1u;
                            *(unsigned char*)(v + 0x36) = (*(unsigned char*)(v + 0x36) & 7) | 8;
                            ((CMatrix_45f*)(((char*)rec) + 4))->InitFromCompressed(*(void**)(v + 0x14));
                            v[0x434] = ((char*)rec)[0x2d];
                            v[0x435] = ((char*)rec)[0x2e];
                            Func_57c410(v);
                        }
                    } else {
                        Func_408b00(model, 0);
                    }
                }
                slot = g_9f7058[(unsigned char)((char*)rec)[1]];
                if (!(gVehiclePool->flags[slot] & 0x80) && gVehiclePool->objects + slot * 0xa18 != 0) {
                    char* v = gVehiclePool->objects + slot * 0xa18;
                    ((CReplayRec_462_Ext*)((char*)rec))->Func_460650((int*)v, param_2);
                }
                param_1[0] += 0x38;
                break;
            }
            case 0x10: {
                int slot = g_9f7058[(unsigned char)((char*)rec)[1]];
                if ((gVehiclePool->flags[slot] & 0x80) || gVehiclePool->objects + slot * 0xa18 == 0) {
                    short model = (*(short*)&rec->modelId);
                    if (g_95c8b0_45f[model * 0x14] == 1) {
                        void* m = Func_71d280(0xa18, slot << 8);
                        char* v = m ? (char*)((CVehHelper_45f*)m)->CtorHeli(model, 2) : 0;
                        if (v) {
                            *(unsigned char*)(v + 0x42f) |= 8;
                            *(unsigned int*)(v + 0x1c) &= ~1u;
                            *(unsigned char*)(v + 0x36) = (*(unsigned char*)(v + 0x36) & 7) | 8;
                            ((CMatrix_45f*)(((char*)rec) + 4))->InitFromCompressed(*(void**)(v + 0x14));
                            v[0x434] = ((char*)rec)[0x2d];
                            v[0x435] = ((char*)rec)[0x2e];
                            Func_57c410(v);
                        }
                    } else {
                        Func_408b00(model, 0);
                    }
                }
                slot = g_9f7058[(unsigned char)((char*)rec)[1]];
                if (!(gVehiclePool->flags[slot] & 0x80) && gVehiclePool->objects + slot * 0xa18 != 0) {
                    CUnk_45f3e0* v = (CUnk_45f3e0*)(gVehiclePool->objects + slot * 0xa18);
                    ((CUnk_45f3e0*)((char*)rec))->Func_460120((CUnk_45f3e0*)((char*)v), param_2);
                    (*(unsigned int*)&v->field_84c) = (*(unsigned int*)&rec->trainSpeed);
                }
                param_1[0] += 0x38;
                break;
            }
            case 0x11: {
                int slot = g_9f7058[(unsigned char)((char*)rec)[1]];
                if ((gVehiclePool->flags[slot] & 0x80) || gVehiclePool->objects + slot * 0xa18 == 0) {
                    short model = (*(short*)&rec->modelId);
                    if (g_95c8b0_45f[model * 0x14] == 1) {
                        void* m = Func_71d280(0xa04, slot << 8);
                        char* v = m ? (char*)((CVehHelper_45f*)m)->CtorPlane(model, 2) : 0;
                        if (v) {
                            *(unsigned char*)(v + 0x42f) |= 8;
                            *(unsigned int*)(v + 0x1c) &= ~1u;
                            *(unsigned char*)(v + 0x36) = (*(unsigned char*)(v + 0x36) & 7) | 8;
                            ((CMatrix_45f*)(((char*)rec) + 4))->InitFromCompressed(*(void**)(v + 0x14));
                            v[0x434] = ((char*)rec)[0x2d];
                            v[0x435] = ((char*)rec)[0x2e];
                            Func_57c410(v);
                        }
                    } else {
                        Func_408b00(model, 0);
                    }
                }
                slot = g_9f7058[(unsigned char)((char*)rec)[1]];
                if (!(gVehiclePool->flags[slot] & 0x80) && gVehiclePool->objects + slot * 0xa18 != 0) {
                    CUnk_45f3e0* v = (CUnk_45f3e0*)(gVehiclePool->objects + slot * 0xa18);
                    ((CUnk_45f3e0*)((char*)rec))->Func_460120((CUnk_45f3e0*)((char*)v), param_2);
                    (*(unsigned int*)&v->field_9c8) = (*(unsigned int*)&rec->currentRailDistance);
                    (*(unsigned int*)&v->field_9c4) = (*(unsigned int*)&rec->trainSpeed);
                }
                param_1[0] += 0x3c;
                break;
            }
            case 0x12: {
                int slot = g_9f7058[(unsigned char)((char*)rec)[1]];
                if ((gVehiclePool->flags[slot] & 0x80) || gVehiclePool->objects + slot * 0xa18 == 0) {
                    short model = (*(short*)&rec->modelId);
                    if (g_95c8b0_45f[model * 0x14] == 1) {
                        void* m = Func_71d280(0x6ac, slot << 8);
                        char* v = m ? (char*)((CVehHelper_45f*)m)->CtorTrain(model, 2) : 0;
                        if (v) {
                            *(unsigned char*)(v + 0x42f) |= 8;
                            *(unsigned int*)(v + 0x1c) &= ~1u;
                            *(unsigned char*)(v + 0x36) = (*(unsigned char*)(v + 0x36) & 7) | 8;
                            ((CMatrix_45f*)(((char*)rec) + 4))->InitFromCompressed(*(void**)(v + 0x14));
                            v[0x434] = ((char*)rec)[0x2d];
                            v[0x435] = ((char*)rec)[0x2e];
                            Func_57c410(v);
                        }
                    } else {
                        Func_408b00(model, 0);
                    }
                }
                slot = g_9f7058[(unsigned char)((char*)rec)[1]];
                if (!(gVehiclePool->flags[slot] & 0x80) && gVehiclePool->objects + slot * 0xa18 != 0) {
                    char* v = gVehiclePool->objects + slot * 0xa18;
                    ((CReplayTrainRec_462*)((char*)rec))->Func_461410((intptr_t)v, param_2);
                }
                param_1[0] += 0x4c;
                break;
            }
            case 0x13:
                param_1[0] += 0x78;
                break;
            default:
                break;
        }
    }
}

// 0x464970
void Func_464970(int a, float b, float c, float d, int e) {
    if (g_abaa48 != 0)
        return;
    Func_74e180();
    Func_75a5f0();
    g_9f74f4_45f = b;
    g_9f74f0_45f = c;
    g_abaa48 = 1;
    g_9f74ec_45f = d;
    g_9f74b7_45f = (char)a;
    g_9f74ad_462 = 0;
    g_9f74ac_45f = 1;
    g_9f749c_462 = 0;
    if (FindPlayerVehicle_560da0(-1, false) != 0) {
        g_9f748c_45f = gAERadio.GetRadioStation();
        gAudio_45f.StartRadio(0, 0);
    } else {
        g_9f748c_45f = 0;
    }
    g_9f7046_45f = (char)gCurrArea;
    int i = 0;
    while (i < 8 && gReplayBufferState_9f7540[i] != 2)
        i++;
    int idx = (i + 1) % 8;
    while (gReplayBufferState_9f7540[idx] != 2 && gReplayBufferState_9f7540[idx] != 1)
        idx = (idx + 1) % 8;
    CVec3Arg_464970 pos = {0.0f, 0.0f, 0.0f};
    unsigned char cur = (unsigned char)idx;
    g_9f7530_462 = cur;
    g_9f752c_462 = (intptr_t)(g_9f7548_462 + cur * 100000);
    g_9f7528_462 = 0;
    Func_5b8ae0_v(pos, 999999.9f);
    Func_463a40();
    Func_4637d0();
    Func_463850();
    Func_461940();
    Func_74c940();
    Func_461a70();
    *(int*)gPlayers[0] = Func_461bd0();
    if ((char)e == 0) {
        g_9f7047_462 = 1;
        *(float*)&g_9f7498_45f = (g_bfc45c_45f ? (float*)(g_bfc45c_45f + 0x30) : g_bfc44c_45f)[0];
        *(float*)&g_9f7494_45f = (g_bfc45c_45f ? (float*)(g_bfc45c_45f + 0x30) : g_bfc44c_45f)[1];
        float* camPos = g_bfc45c_45f ? (float*)(g_bfc45c_45f + 0x30) : g_bfc44c_45f;
        *(float*)&g_9f7490_45f = camPos[2];
        Func_461eb0((unsigned int*)&pos);
        g_bffbdc_45f = Func_585c80(&pos);
        Func_410790();
        Func_40fd60(&pos);
    } else {
        g_9f7047_462 = 0;
    }
    Func_775fc0();
    Func_769590();
    Func_734ac0();
    gFireManager_45f.Func_5499a0();
    ((CAudioHelper_45f*)g_bfc448_45f)->Func_5180a0();
    Func_734230(70.0f);
    ((CAudioHelper_45f*)g_bfc448_45f)->Func_518690(0, 0, 0);
    ((CAudioHelper_45f*)g_bfc448_45f)->Func_5172f0(0.0f, 0);
    ((CAudioHelper_45f*)g_bfc448_45f)->Func_517d00();
    ((CAudioHelper_45f*)g_bfc448_45f)->Func_5172f0(1.5f, 1);
}

// 0x464bd0
bool Func_464bd0(unsigned int param_1) {
    unsigned int t = 0;
    if (param_1 != 0) {
        do {
            if ((char)Func_463c50(&g_9f7528_462, 1.0f, &t) != 0)
                return 0;
        } while (t < param_1);
    }
    return 1;
}

// 0x464d40
void Func_464d40() {
    if ((char)Func_463c50(&g_9f7528_462, 1.0f, 0) != 0) {
        gAudio_45f.SetEffectsMasterVolume(g_c33987_45f);
        gAudio_45f.SetMusicMasterVolume(g_c33988_45f);
        return;
    }
    Func_461ff0();
    gAudio_45f.SetEffectsMasterVolume(0);
    gAudio_45f.SetMusicMasterVolume(0);
}
