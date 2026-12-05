#include "Fx.h"
#include "FxInterpInfo.h"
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

// view of FxInfo_c (vtable 0x8a4180): kept because FxInfo.h declares its own CFxInfoList and cannot be included with Fx.h
class FxInfo_c_5d4 {
public:
    virtual void Vfunc0(int a0) = 0;
    virtual void Load(FILE* f, int version) = 0; // slot 1
    unsigned short m_type;                       // +0x4
    unsigned char field_6;                       // +0x6
};

// 0x5d4d60
bool CFxSystemBP::Load(char* name, FILE* f, int version) {
    char textures[8][128];
    char unused[128];
    char hashName[32];
    char line[256];
    CVector sphere;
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
    m_nameKey = HashKeyUpper(hashName);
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
        sscanf(line, "%s %f %f %f %f", word, &sphere.x, &sphere.y, &sphere.z, &radius);
        m_sphere = 0;
        SetBoundingSphere(&sphere, radius);
    }
    Func_4b2950(f, line, 256);
    sscanf(line, "%s %d", word, &n);
    m_numPrims = (signed char)n;
    m_prims = (FxPrimBP_c**)gFxMemoryPool.GetMem(m_numPrims * 4, 4);
    for (int i = 0; i < m_numPrims; i++) {
        Func_4b2950(f, line, 256);
        sscanf(line, "%s", word);
        if (strcmp(word, "FX_PRIM_EMITTER_DATA:") == 0) {
            m_prims[i] = new FxEmitterBP_c;
            m_prims[i]->field_3c = 0;
            m_prims[i]->field_3d = 0;
            Func_4b2950(f, line, 256);
            m_prims[i]->Load(f, version, textures[i]);
            m_prims[i]->field_3c = m_prims[i]->HasInfo(0x4020);
            m_prims[i]->field_3d = m_prims[i]->HasInfo(0x4008);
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
    for (int i = 0; i < m_numPrims; i++)
        m_prims[i]->LoadTextures(textures[i], version);
    return false; // sic: always false
}

// 0x5d51c0
bool FxEmitterBP_c::LoadTextures(char* textures, int version) {
    char mask[64];
    sprintf(mask, "%sm", textures);
    m_textures[0] = RwTextureRead(textures, mask);
    if (!m_textures[0])
        m_textures[0] = RwTextureRead(textures, 0);
    if (version > 101) {
        for (int i = 1; i < 4; i++) {
            char* name = textures + i * 0x20;
            if (strcmp(name, "NULL") != 0) {
                sprintf(mask, "%sm", name);
                m_textures[i] = RwTextureRead(name, mask);
                if (!m_textures[i])
                    m_textures[i] = RwTextureRead(name, 0);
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
void CFxInfoList::Load(FILE* f, int version) {
    char line[256];
    char word[128];
    Func_4b2950(f, line, 256);
    Func_4b2950(f, line, 256);
    sscanf(line, "%s %d", word, &m_num);
    *(short*)&field_8 = -1;
    m_infos = (FxInfo_c**)gFxMemoryPool.GetMem(m_num * 4, 4);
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
            m_infos[i] = CreateInfo(type);
            ((FxInfo_c_5d4*)m_infos[i])->Load(f, version);
            Func_4b2950(f, line, 256);
            break;
        }
        ((FxInfo_c_5d4*)m_infos[i])->field_6 = (unsigned char)flag; // sic: also when no keyword matched
        unsigned short t = ((FxInfo_c_5d4*)m_infos[i])->m_type;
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

// 0x5d6260
void FxInterpInfoFloat_c::Load(FILE* f) {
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
void FxInterpInfoU255_c::Load(FILE* f) {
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
void FxInterpInfo32_c::Load(FILE* f) {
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
void FxInterpInfo255_c::Load(FILE* f) {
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
bool FxPrimBP_c::Func_5d6ba0(FILE* f, int version, char* textures) {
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
        m_matrix = 0;
    } else {
        m_matrix = (short*)gFxMemoryPool.GetMem(0x18, 2);
        float* p = m;
        for (int i = 0; i < 12; i++)
            m_matrix[i] = (short)(int)(*p++ * 32767.0);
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
    m_infos.Load(f, version);
    return true;
}

// the effects manager (0x5d6f00's this: +0 the system blueprint list, +0x28 the txd slot, +0xac)

// 0x5d6b00
CFxSystemBP* CFxManager::Func_5d6b00(char* name, FILE* f) {
    char line[256];
    int version;
    Func_4b2950(f, line, 256);
    sscanf(line, "%d", &version);
    CFxSystemBP* bp = new CFxSystemBP;
    bp->Load(name, f, version);
    m_systemBPs.AddToFront((CListNode_4b0300*)bp);
    return bp;
}

// 0x5d6f00
bool CFxManager::LoadFxProject(char* name) {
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
        CFxSystemBP* bp = new CFxSystemBP;
        bp->Load(name, f, version);
        m_systemBPs.AddToFront((CListNode_4b0300*)bp);
        Func_4b2950(f, line, 256);
        Func_4b2950(f, line, 256);
        sscanf(line, "%s", word);
    }
    Func_4b2960(f);
    PopCurrentTxd();
    m_pool.Optimise();
    return true;
}

// 0x5d7180
bool FxEmitterBP_c::Load(FILE* f, int version, char* textures) {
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
