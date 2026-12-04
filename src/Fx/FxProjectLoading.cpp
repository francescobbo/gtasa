#include "Fx.h"
// Grouped by class ownership/behaviour; original object boundaries remain provisional.
#include "Placeable.h"
#include "Vector.h"
#include "Pool.h"
#include "Unk_5cd0de.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
// ---- Effects project loading (0x5d4d60-0x5d7250): the effects .fxp text file read into the
// FxSystemBP / FxEmitterBP_c / FxInfo_c / FxInterpInfo*_c objects (class names from RTTI where the
// vtables give them; the rest placeholders, fields by offset). Keywords from the file's own strings.
FILE* Func_4b2940(const char* name, const char* mode);   // 0x4b2940 (FileOpen)
bool Func_4b2950(FILE* f, char* buf, int size);          // 0x4b2950 (FileReadLine)
void Func_4b2960(FILE* f);                               // 0x4b2960 (FileClose)
int AddTxdSlot(const char* name);                        // 0x7662c0
bool LoadTxd(int slot, const char* path);                // 0x7666f0
void AddTxdRef(int slot);                                // 0x766060
void PushCurrentTxd();                                   // 0x765cd0
void SetCurrentTxd(int slot);                            // 0x766020
void PopCurrentTxd();                                    // 0x765ce0
void* RwTextureRead(const char* name, const char* mask); // 0x828300
unsigned HashKeyUpper(const char* s);                    // 0x54d090

extern CFxMemoryPool gFxMemoryPool; // 0xb126fc

class FxInfo_c_5d4 { // FxInfo_c (vtable 0x8a4180)
public:
    virtual void Vfunc0(int a0) = 0;
    virtual void Load(FILE* f, int version) = 0; // slot 1
    unsigned short m_type;                       // +0x4
    unsigned char field_6;                       // +0x6
};
// the info list of an emitter (+0x2c in FxPrimBP_c)
struct CFxInfoList_5d5 {
    FxInfo_c_5d4* AddFxInfo(int type); // 0x4af040 creates the info of that type
    void Load(FILE* f, int version);   // 0x5d5350
    int m_num;                         // +0x0
    FxInfo_c_5d4** m_infos;            // +0x4
    signed char field_8;               // +0x8 first 0x2000 info
    signed char field_9;               // +0x9 first 0x4000/0x8000 info
};
class FxPrimBP_c_5d4 { // FxPrimBP_c (vtable 0x8a4404)
public:
    virtual ~FxPrimBP_c_5d4();
    virtual bool Load(FILE* f, int version, char* textures);
    virtual bool LoadTextures(char* textures, int version);
    bool Func_5d6ba0(FILE* f, int version, char* textures); // 0x5d6ba0 FxPrimBP_c::Load
    char Func_4a8db0(int type);                             // 0x4a8db0 has an info of that type
    char pad_4[0x1];
    unsigned char field_5; // +0x5
    unsigned char field_6; // +0x6
    unsigned char field_7; // +0x7
    short* field_8;        // +0x8 the 3x4 matrix in 1/32767, 0 when identity
    void* field_c[4];      // +0xc textures
    char pad_1c[0x10];
    CFxInfoList_5d5 field_2c; // +0x2c
    short field_38;           // +0x38
    short field_3a;           // +0x3a
    char field_3c;            // +0x3c
    char field_3d;            // +0x3d
};
class FxEmitterBP_c_5d4 : public FxPrimBP_c_5d4 { // FxEmitterBP_c (vtable 0x8a411c)
public:
    FxEmitterBP_c_5d4();                                    // 0x4a81e0
    static void* operator new(size_t size);                 // 0x4a8210 from the effects pool
    bool Func_5d7180(FILE* f, int version, char* textures); // 0x5d7180 (slot 1)
    bool Func_5d51c0(char* textures, int version);          // 0x5d51c0 (slot 2)
};
// effect system blueprint (0x24 bytes, built by 0x5d6f00)
struct CFxSystemBP_5d4 {
    CFxSystemBP_5d4();                                          // 0x4b16f0
    static void* operator new(size_t size);                     // 0x4b1720 from the effects pool
    void SetBoundingSphere_4b1820(float* centre, float radius); // 0x4b1820 bounding sphere
    bool Load(char* name, FILE* f, int version);                // 0x5d4d60
    int field_0;                                                // +0x0
    int field_4;                                                // +0x4
    unsigned field_8;                                           // +0x8 name hash
    float field_c;                                              // +0xc
    float field_10;                                             // +0x10
    float field_14;                                             // +0x14
    short field_18;                                             // +0x18 (x 256)
    char field_1a;                                              // +0x1a
    signed char field_1b;                                       // +0x1b number of prims
    FxPrimBP_c_5d4** field_1c;                                  // +0x1c
    int field_20;                                               // +0x20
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
    field_1c = (FxPrimBP_c_5d4**)gFxMemoryPool.GetMem(field_1b * 4, 4);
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
static const struct {
    const char* name;
    int type;
} kFxInfoTypes_5d5[] = {
    {"FX_INFO_EMRATE_DATA:", 0x1001},
    {"FX_INFO_EMSIZE_DATA:", 0x1004},
    {"FX_INFO_EMSPEED_DATA:", 0x1008},
    {"FX_INFO_EMDIR_DATA:", 0x1010},
    {"FX_INFO_EMANGLE_DATA:", 0x1020},
    {"FX_INFO_EMLIFE_DATA:", 0x1040},
    {"FX_INFO_EMPOS_DATA:", 0x1080},
    {"FX_INFO_EMWEATHER_DATA:", 0x1100},
    {"FX_INFO_EMROTATION_DATA:", 0x1200},
    {"FX_INFO_NOISE_DATA:", 0x2001},
    {"FX_INFO_FORCE_DATA:", 0x2002},
    {"FX_INFO_FRICTION_DATA:", 0x2004},
    {"FX_INFO_ATTRACTPT_DATA:", 0x2008},
    {"FX_INFO_ATTRACTLINE_DATA:", 0x2010},
    {"FX_INFO_GROUNDCOLLIDE_DATA:", 0x2020},
    {"FX_INFO_WIND_DATA:", 0x2040},
    {"FX_INFO_JITTER_DATA:", 0x2080},
    {"FX_INFO_ROTSPEED_DATA:", 0x2100},
    {"FX_INFO_FLOAT_DATA:", 0x2200},
    {"FX_INFO_UNDERWATER_DATA:", 0x2400},
    {"FX_INFO_COLOUR_DATA:", 0x4001},
    {"FX_INFO_SIZE_DATA:", 0x4002},
    {"FX_INFO_SPRITERECT_DATA:", 0x4004},
    {"FX_INFO_HEATHAZE_DATA:", 0x4008},
    {"FX_INFO_TRAIL_DATA:", 0x4010},
    {"FX_INFO_FLAT_DATA:", 0x4020},
    {"FX_INFO_DIR_DATA:", 0x4040},
    {"FX_INFO_ANIMTEX_DATA:", 0x4080},
    {"FX_INFO_COLOURRANGE_DATA:", 0x4100},
    {"FX_INFO_SELFLIT_DATA:", 0x4200},
    {"FX_INFO_COLOURBRIGHT_DATA:", 0x4400},
    {"FX_INFO_SMOKE_DATA:", 0x8001},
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
    m_infos = (FxInfo_c_5d4**)gFxMemoryPool.GetMem(m_num * 4, 4);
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
    signed char field_4;       // +0x4
    signed char m_numKeys;     // +0x5
    signed char m_numCurves;   // +0x6
    short* m_times;            // +0x8
    void** m_values;           // +0xc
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
            m_times = (short*)gFxMemoryPool.GetMem((signed char)n * 2, 2);
        m_values[c] = (void*)gFxMemoryPool.GetMem(m_numKeys * 4, 4);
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
            m_times = (short*)gFxMemoryPool.GetMem((signed char)n * 2, 2);
        m_values[c] = (void*)gFxMemoryPool.GetMem(m_numKeys * 2, 2);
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
            m_times = (short*)gFxMemoryPool.GetMem((signed char)n * 2, 2);
        m_values[c] = (void*)gFxMemoryPool.GetMem(m_numKeys * 2, 2);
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
            m_times = (short*)gFxMemoryPool.GetMem((signed char)n * 2, 2);
        m_values[c] = (void*)gFxMemoryPool.GetMem(m_numKeys * 2, 2);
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
        field_8 = (short*)gFxMemoryPool.GetMem(0x18, 2);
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
    bool LoadFxProject_5d6f00(char* name);             // 0x5d6f00 loads an .fxp effects project and its txd
    CFxSystemBP_5d4* Func_5d6b00(char* name, FILE* f); // 0x5d6b00 reads one system blueprint, adds it to m_systems
    CFxSysList_5d4 m_systems;                          // +0x0
    char pad_1[0x27];
    int m_txdSlot; // +0x28
    char pad_2c[0x80];
    CFxMemPool_5d4 field_ac; // +0xac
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
    if ((intptr_t)f <= 0)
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
