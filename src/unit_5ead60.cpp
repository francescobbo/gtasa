#include "Placeable.h"
#include "Vector.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "Pool.h"
#include <new>
#include <stdlib.h>
#include "Unk_5cd0de.h"

// Unit 0x5ec2c7-0x5f1820 (0x5ead60-0x5ec2c7 is libjpeg: third_party/jpeg-6b) (split from unit_5cd0de.cpp; start: medium objmap boundary).
class CUnk_5cd0de;
bool Func_5eccb0(void* data, int size); // 0x5eccb0
bool Func_5ecd30(void* data, int size); // 0x5ecd30

class CUnk_5ec2c7 { // placeholder: class unknown (row 0x5ec2c7)
public:
    void Func_5edf70(CUnk_5ec2c7* p0);
    int field_0;   // +0x0
    short field_4; // +0x4
    char field_6;  // +0x6
    char pad_7[0x1];
    float field_8; // +0x8
    int field_c;   // +0xc
    char field_10; // +0x10
    char pad_11[0x3];
    int field_14;  // +0x14
    int field_18;  // +0x18
    char field_1c; // +0x1c
    char field_1d; // +0x1d
    char field_1e; // +0x1e
    char field_1f; // +0x1f
    char field_20; // +0x20
    char field_21; // +0x21
    char field_22; // +0x22
    char field_23; // +0x23
    char field_24; // +0x24
    char pad_25[0x1];
    short field_26; // +0x26
    char pad_28[0x90];
    int field_b8; // +0xb8
    int field_bc; // +0xbc
    int field_c0; // +0xc0
    int field_c4; // +0xc4
    char pad_c8[0x14];
    unsigned char field_dc; // +0xdc
    char pad_dd[0x53];
    short field_130; // +0x130
    char pad_132[0x2];
    float field_134; // +0x134
    char pad_138[0xc];
    unsigned char field_144; // +0x144
    char pad_145[0x7];
    unsigned char field_14c; // +0x14c
    unsigned char field_14d; // +0x14d
    unsigned char field_14e; // +0x14e
    unsigned char field_14f; // +0x14f
    unsigned char field_150; // +0x150
    unsigned char field_151; // +0x151
    unsigned char field_152; // +0x152
    unsigned char field_153; // +0x153
    unsigned char field_154; // +0x154
    char pad_155[0x1];
    short field_156; // +0x156
};

class CUnk_5ec2c7_2 { // placeholder: class unknown (row 0x5ec2c7)
public:
    void Func_5ee030(CUnk_5ec2c7_2* p0);
    int field_0;            // +0x0
    unsigned short field_4; // +0x4
    unsigned char field_6;  // +0x6
    char pad_7[0x1];
    float field_8;          // +0x8
    int field_c;            // +0xc
    unsigned char field_10; // +0x10
    char pad_11[0x3];
    int field_14;           // +0x14
    int field_18;           // +0x18
    unsigned char field_1c; // +0x1c
    unsigned char field_1d; // +0x1d
    unsigned char field_1e; // +0x1e
    unsigned char field_1f; // +0x1f
    unsigned char field_20; // +0x20
    unsigned char field_21; // +0x21
    unsigned char field_22; // +0x22
    unsigned char field_23; // +0x23
    unsigned char field_24; // +0x24
    char pad_25[0x1];
    short field_26; // +0x26
    char pad_28[0x90];
    int field_b8; // +0xb8
    int field_bc; // +0xbc
    int field_c0; // +0xc0
    int field_c4; // +0xc4
    char pad_c8[0x14];
    char field_dc; // +0xdc
    char pad_dd[0x53];
    short field_130; // +0x130
    char pad_132[0x2];
    float field_134; // +0x134
    char pad_138[0xc];
    short field_144; // +0x144
    char pad_146[0x6];
    char field_14c; // +0x14c
    char field_14d; // +0x14d
    char field_14e; // +0x14e
    char field_14f; // +0x14f
    char field_150; // +0x150
    char field_151; // +0x151
    char field_152; // +0x152
    char field_153; // +0x153
    char field_154; // +0x154
    char pad_155[0x1];
    short field_156; // +0x156
};

// 0x5ec2f0
void CUnk_5cd0de::Func_5ec2f0(int a0) { field_0 = a0; }

extern char gSaveSlotNames[]; // 0xca3100
// 0x5ec940
int SaveSlotName(int a0) { return a0 * 260 + (intptr_t)gSaveSlotNames; }

extern char g_b0d05c[]; // 0xb0d05c
extern char g_b0d068[]; // 0xb0d068
// 0x5edf70
void CUnk_5ec2c7::Func_5edf70(CUnk_5ec2c7* p0) {
    field_0 = p0->field_b8;
    field_4 = p0->field_130;
    field_6 = p0->field_dc;
    field_8 = p0->field_134;
    field_c = p0->field_bc;
    field_10 = p0->field_144;
    field_14 = p0->field_c0;
    field_18 = p0->field_c4;
    field_1c = p0->field_14c;
    field_1d = p0->field_14d;
    field_1e = p0->field_14e;
    field_1f = p0->field_14f;
    field_20 = p0->field_150;
    field_21 = p0->field_151;
    field_22 = p0->field_152;
    field_23 = p0->field_153;
    field_24 = p0->field_154;
    field_26 = p0->field_156;
}

// 0x5ee030
void CUnk_5ec2c7_2::Func_5ee030(CUnk_5ec2c7_2* p0) {
    p0->field_b8 = field_0;
    p0->field_130 = field_4;
    p0->field_dc = field_6;
    p0->field_130 = field_4;
    p0->field_134 = field_8;
    p0->field_bc = field_c;
    p0->field_144 = field_10;
    p0->field_c0 = field_14;
    p0->field_c4 = field_18;
    p0->field_14c = field_1c;
    p0->field_14d = field_1d;
    p0->field_14e = field_1e;
    p0->field_14f = field_1f;
    p0->field_150 = field_20;
    p0->field_151 = field_21;
    p0->field_152 = field_22;
    p0->field_153 = field_23;
    p0->field_154 = field_24;
    p0->field_156 = field_26;
}

// 0x5ef8e0
bool Func_5ef8e0() {
    Func_5eccb0(g_b0d05c, 4);
    Func_5eccb0(g_b0d068, 6720);
    return true;
}

// 0x5ef910
bool Func_5ef910() {
    Func_5ecd30(g_b0d05c, 4);
    Func_5ecd30(g_b0d068, 6720);
    return true;
}

// 0x5f1800
int CUnk_5cd0de::Func_5f1800(int a0) { return field_230[a0]; }

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_943fa4; // 0x943fa4
// 0x89b860 target: ??__Eg_c5d10c@@YAXXZ
float g_c5d10c = g_943fa4 * 10.0; // 0xc5d10c
extern float g_943fb8;            // 0x943fb8
// 0x89b880 target: ??__Eg_c8fb2c@@YAXXZ
float g_c8fb2c = g_943fb8 * 10.0; // 0xc8fb2c
extern float g_943fcc;            // 0x943fcc
// 0x89b8a0 target: ??__Eg_c8fb30@@YAXXZ
float g_c8fb30 = g_943fcc * 10.0; // 0xc8fb30

// ---- save game (0x5ec310-): the work buffer, the block loop and the per-block save / load
#include "Unk_5ed5f0.h"
#include "Unk_636e90.h"
#include "Unk_5edc00.h"
#include "Unk_5eddd0.h"
#include "Unk_5edef0.h"
#include "Unk_5eeb40.h"
#include "Object.h"
#include "Automobile.h"
#include "PlayerPed.h"
#include "PlayerData.h"
#include "Wanted.h"
#include "Garage.h"
#include "Pickup.h"
#include "EntryExit.h"
#include "StreamingInfo_407.h"
#include "VehCtor.h"
#include "Matrix.h"
#include "Pool.h"
#include "ObjectPoolSlot.h"
#include "Building.h"
#include "Dummy.h"
#include "RunningScript.h"
#include "IplDef.h"
#include "Unk_5f1580.h"
#include "Unk_5ee100.h"
#include "Unk_5f00b0.h"
#include "PlayerInfo.h"
#include "PathFind.h"
#include "Text.h"
#include "Pad.h"
#include "Acquaintance.h"
#include "CarGenerator.h"
#include "Weapon.h"
#include "BaseModelInfo.h"

int GetUppercaseKey(const char* s);                 // 0x54d060
FILE* FileOpen(const char* name, const char* mode); // 0x5488a0
int FileRead(FILE* f, void* buf, int size);         // 0x5488f0
int FileWrite(FILE* f, const void* buf, int size);  // 0x548910
int FileClose(FILE* f);                             // 0x548970
int FileGetSize(FILE* f);                           // 0x548980
int FileError(FILE* stream);                        // 0x548a00
void* operator_new(unsigned size);                  // 0x852ef2
void operator_delete_arr(void* p);                  // 0x8533b5 (operator delete[])
extern char gSaveFilePrefix[];                      // 0xca3c98: "<user files dir>\\GTASAsf"
extern CUnk_636e90 gSaveState_ca3da0;               // 0xca3da0 (+0 the error code)
// the save work buffer (names from behaviour)
extern unsigned char* gSaveBuffer; // 0xca3c80 0xc801 bytes
extern unsigned gSaveBufferPos;    // 0xca3c84
extern FILE* gSaveFile;            // 0xca3c88
extern unsigned gSaveFilePos;      // 0xca3c8c bytes of the file done
extern unsigned gSaveFileSize;     // 0xca3c90
extern unsigned gSaveBufferFill;   // 0x946384 bytes in the buffer when loading
extern bool gSaveFailed;           // 0xca3c76
extern bool gSaveLoading;          // 0xca3c77
extern unsigned gSaveChecksum;     // 0xca2d5c
extern char gSaveLoadPath[];       // 0xca2d60
extern char gSaveLoadName[];       // 0xca2cf8
extern char gSavePath[];           // 0xca3b50
extern char gSaveLastPath[];       // 0xca2dc8
extern char gSaveBlockTag[];       // 0x94637c "BLOCK"

__declspec(noinline) bool Func_5ec840(bool unused);
__declspec(noinline) int Func_5ec960(); // 0x5ec960 (called by the original, not inlined)
bool Func_5ec990(bool checksum);
__declspec(noinline) bool Func_5ecac0();
bool Func_5eccb0(void* data, int size);
bool Func_5ecd30(void* data, int size);

// 0x5ec310
void Func_5ec310(int block, int kind) {
    char msg[100];
    char name[24];
    switch (block) {
        case 0: strcpy(name, "SIMPLE_VARIABLES"); break;
        case 1: strcpy(name, "SCRIPTS"); break;
        case 2: strcpy(name, "POOLS"); break;
        case 3: strcpy(name, "GARAGES"); break;
        case 4: strcpy(name, "GAMELOGIC"); break;
        case 5: strcpy(name, "PATHS"); break;
        case 6: strcpy(name, "PICKUPS"); break;
        case 7: strcpy(name, "PHONEINFO"); break;
        case 8: strcpy(name, "RESTART"); break;
        case 9: strcpy(name, "RADAR"); break;
        case 10: strcpy(name, "ZONES"); break;
        case 11: strcpy(name, "GANGS"); break;
        case 12: strcpy(name, "CAR_GENERATORS"); break;
        case 13: strcpy(name, "PED_GENERATORS"); break;
        case 14: strcpy(name, "AUDIO_SCRIPT_OBJECT"); break;
        case 15: strcpy(name, "PLAYERINFO"); break;
        case 16: strcpy(name, "STATS"); break;
        case 17: strcpy(name, "SET_PIECES"); break;
        case 18: strcpy(name, "STREAMING"); break;
        case 19: strcpy(name, "PED_TYPES"); break;
        case 20: strcpy(name, "TAGS"); break;
        case 21: strcpy(name, "IPLS"); break;
        case 22: strcpy(name, "SHOPPING"); break;
        case 23: strcpy(name, "GANGWARS"); break;
        case 24: strcpy(name, "STUNTJUMPS"); break;
        case 27: strcpy(name, "USER3DMARKERS"); break;
    }
    // the message is built and dropped (debug output compiled out)
    switch (kind) {
        case 0: sprintf(msg, "Loading sync error: %s", name); break;
        case 1: sprintf(msg, "Loading error: %s", name); break;
        case 2: sprintf(msg, "Saving error: %s", name); break;
    }
}

// opens a save file for reading (path, or the last one when 0)
// 0x5ec730
bool Func_5ec730(char* path, int slot) {
    if (path) {
        strcpy(gSaveLoadPath, path);
        sprintf(gSaveLoadName, "%s%i%s", gSaveFilePrefix, slot + 1, ".b");
    }
    gSaveFile = FileOpen(gSaveLoadPath, "rb");
    if (!gSaveFile) {
        gSaveState_ca3da0.field_0 = 4;
        return false;
    }
    gSaveFileSize = FileGetSize(gSaveFile);
    gSaveFilePos = 0;
    gSaveBufferFill = 0xc800;
    gSaveBufferPos = 0xc800;
    if (!gSaveBuffer)
        gSaveBuffer = (unsigned char*)operator_new(0xc801);
    return true;
}

// opens the save file for writing
// 0x5ec7e0
bool Func_5ec7e0() {
    gSaveFile = FileOpen(gSavePath, "wb");
    if (!gSaveFile) {
        gSaveState_ca3da0.field_0 = 4;
        return false;
    }
    gSaveFilePos = 0;
    gSaveBufferPos = 0;
    if (!gSaveBuffer)
        gSaveBuffer = (unsigned char*)operator_new(0xc801);
    return true;
}

// 0x5ec840
bool Func_5ec840(bool unused) {
    if (gSaveBuffer) {
        operator_delete_arr(gSaveBuffer);
        gSaveBuffer = 0;
    }
    return FileClose(gSaveFile) == 0;
}

// the save file name of a slot ('?' blanked)
// 0x5ec890
void Func_5ec890(int slot) {
    char path[260];
    path[0] = 0;
    sprintf(path, "%s%i", gSaveFilePrefix, slot + 1);
    if (strlen(path) > 0x100)
        path[0x101] = 0;
    strcat(path, ".b");
    strcpy(gSavePath, path);
    for (char* p = gSavePath; *p && *p != '\n'; p++) {
        if (*p == '?')
            *p = ' ';
    }
}

// the save version: hash of "GTASA2"
// 0x5ec960
int Func_5ec960() {
    char s[40];
    sprintf(s, "GTASA%d", 2);
    return GetUppercaseKey(s);
}

// writes the work buffer out (with the running checksum appended when asked)
// 0x5ec990
bool Func_5ec990(bool checksum) {
    if (gSaveFailed)
        return false;
    if (gSaveBufferPos) {
        for (unsigned i = 0; i < gSaveBufferPos; i++)
            gSaveChecksum += gSaveBuffer[i];
        if (checksum) {
            if (gSaveBufferPos > 0xc7fc)
                Func_5ec990(false);
            *(unsigned*)(gSaveBuffer + gSaveBufferPos) = gSaveChecksum;
            gSaveBufferPos += 4;
        }
        unsigned written = FileWrite(gSaveFile, gSaveBuffer, gSaveBufferPos);
        if (FileError(gSaveFile) || written != gSaveBufferPos) {
            gSaveState_ca3da0.field_0 = 11;
            if (gSaveBuffer) {
                operator_delete_arr(gSaveBuffer);
                gSaveBuffer = 0;
            }
            if (FileClose(gSaveFile))
                gSaveState_ca3da0.field_0 = 6;
            strncpy(gSaveLastPath, gSavePath, 0x103);
            gSaveFailed = true;
            return false;
        }
        gSaveFilePos += gSaveBufferPos;
        gSaveBufferPos = 0;
    }
    return true;
}

// reads the next work buffer
// 0x5ecac0
bool Func_5ecac0() {
    if (gSaveFailed)
        return false;
    unsigned n;
    if (gSaveFilePos + 0xc800 > gSaveFileSize) {
        n = gSaveFileSize - gSaveFilePos;
        if (n == 0 || n != ((n + 3) & ~3u))
            return false;
    } else {
        n = 0xc800;
    }
    unsigned got = FileRead(gSaveFile, gSaveBuffer, n);
    int err = FileError(gSaveFile);
    if (err == 0 && got == n) {
        gSaveFilePos += n;
        gSaveBufferFill = n;
        gSaveBufferPos = err;
        return true;
    }
    gSaveState_ca3da0.field_0 = 5;
    if (!Func_5ec840(true))
        gSaveState_ca3da0.field_0 = 6;
    gSaveFailed = true;
    return false;
}

// checks a save file: byte sum of everything before the last dword equals it
// 0x5ecb70
bool Func_5ecb70(int slot, const char* path) {
    unsigned sum = 0;
    gSaveFailed = false;
    if (!Func_5ec730((char*)path, slot))
        return false;
    while (Func_5ecac0()) {
        unsigned a = 0, b = 0;
        unsigned i = 0;
        if ((int)gSaveBufferFill > 1) {
            do {
                a += gSaveBuffer[i];
                b += gSaveBuffer[i + 1];
                i += 2;
            } while ((int)i < (int)(gSaveBufferFill - 1));
        }
        if (i < gSaveBufferFill)
            sum += gSaveBuffer[i];
        sum += a + b;
    }
    bool ok = false;
    if (gSaveBufferFill > 3 && gSaveState_ca3da0.field_0 == 0) {
        unsigned char* end = gSaveBuffer + gSaveBufferFill;
        unsigned stored = *(unsigned*)(end - 4);
        ok = sum - (end[-4] + end[-3] + end[-2] + end[-1]) == stored;
    }
    if (gSaveBuffer) {
        operator_delete_arr(gSaveBuffer);
        gSaveBuffer = 0;
    }
    FileClose(gSaveFile);
    return ok;
}

// appends to the work buffer (written out when full); noinline: callers call it (only 0x5ece00 / 0x5ed1d0 inline a copy)
// 0x5eccb0 target: ?Func_5eccb0@@YA_NPAXH@Z
__declspec(noinline) bool Func_5eccb0(void* data, int size) {
    if (gSaveFailed)
        return false;
    if (size > 0) {
        if (gSaveBufferPos + size > 0xc800) {
            int part = 0xc800 - gSaveBufferPos;
            if (!Func_5eccb0(data, part))
                return false;
            size -= part;
            data = (char*)data + part;
            if (!Func_5ec990(false))
                return false;
        }
        memcpy(gSaveBuffer + gSaveBufferPos, data, size);
        gSaveBufferPos += size;
    }
    return true;
}

// takes from the work buffer (the next one read when empty)
// 0x5ecd30 target: ?Func_5ecd30@@YA_NPAXH@Z
__declspec(noinline) bool Func_5ecd30(void* data, int size) {
    if (gSaveFailed)
        return false;
    if (size > 0) {
        if (gSaveBufferPos + size > gSaveBufferFill) {
            int part = 0xc800 - gSaveBufferPos;
            if (!Func_5ecd30(data, part))
                return false;
            size -= part;
            data = (char*)data + part;
            if (!Func_5ecac0())
                return false;
        }
        memcpy(data, gSaveBuffer + gSaveBufferPos, size);
        gSaveBufferPos += size;
    }
    return true;
}

void DeleteAllRwObjects_40f(); // 0x409450
// 0x5ecdb0
bool Func_5ecdb0(int slot) {
    char path[260];
    gSaveState_ca3da0.Func_636e90(slot, path);
    if (Func_5ecb70(slot, path)) {
        DeleteAllRwObjects_40f();
        return true;
    }
    gSaveState_ca3da0.field_0 = 7;
    return false;
}

void Func_5f0980();
bool Func_5f0880();
bool Func_5f06a0();
bool Func_5eec90();
bool Func_5ef020();
bool Func_5ef1a0();
bool Func_5ef280();
bool Func_5f1580();
bool Func_5ee970();
bool Func_5ef6d0();
bool Func_5ef520();
bool Func_5ef7b0();
bool Func_5ef8e0();
bool Func_5ee4d0();
bool Func_5ef940();
bool Func_5ef9e0();
bool Func_5f1150();
bool Func_5efa60();
bool Func_5f1250();
bool Func_5f1290();
bool Func_5f16e0();
bool Func_5efb60();
bool Func_5effe0();
void Func_5f0d00();
bool Func_5ee890();
bool Func_5f0790();
bool Func_5eeff0();
bool Func_5eee30();
bool Func_5ef0a0();
bool Func_5ef200();
bool Func_5ef3d0();
bool Func_5f10f0();
bool Func_5eea50();
bool Func_5ef700();
bool Func_5ef610();
bool Func_5ef860();
__declspec(noinline) bool Func_5ef910();
bool Func_5ee520();
bool Func_5ef990();
bool Func_5efa20();
bool Func_5f11d0();
bool Func_5efac0();
bool Func_5efb30();
bool Func_5f1630();
bool Func_5f12e0();
bool Func_5efd90();
bool Func_5effc0();

void Func_43a850();                // 0x43a850
void Func_552d70();                // 0x552d70
void Func_636c70();                // 0x636c70
extern CPlayerInfo gPlayers[2];    // 0xc100d0
extern unsigned char gPlayerIndex; // 0xc100bc
extern CPathFind gPaths;           // 0x9e6a90

// the save: "BLOCK" + each block, padded to 0x317fc bytes, then the checksum
// 0x5ece00
bool Func_5ece00() {
    CUnk_5ed5f0 vars;
    gSaveFailed = false;
    if (!Func_5ec7e0())
        return false;
    gSaveChecksum = 0;
    for (int block = 0; block < 28; block++) {
        if (!Func_5eccb0(gSaveBlockTag, 5))
            goto fail;
        switch (block) {
            case 0:
                vars.Func_5ed5f0();
                gSaveFailed = !Func_5eccb0(&vars, sizeof(vars));
                break;
            case 1: Func_5f0980(); break;
            case 2:
                if (Func_5f0880())
                    Func_5f06a0();
                break;
            case 3: Func_5eec90(); break;
            case 4: Func_5ef020(); break;
            case 5: gPaths.Func_5ef120(); break;
            case 6: Func_5ef1a0(); break;
            case 8: Func_5ef280(); break;
            case 9: Func_5f1580(); break;
            case 10: Func_5ee970(); break;
            case 11: Func_5ef6d0(); break;
            case 12: Func_5ef520(); break;
            case 15: gPlayers[gPlayerIndex].Func_5ef730(); break;
            case 16: Func_5ef7b0(); break;
            case 17: Func_5ef8e0(); break;
            case 18: Func_5ee4d0(); break;
            case 19: Func_5ef940(); break;
            case 20: Func_5ef9e0(); break;
            case 21: Func_5f1150(); break;
            case 22: Func_5efa60(); break;
            case 23: Func_5f1250(); break;
            case 24: Func_5f1290(); break;
            case 25: Func_5f16e0(); break;
            case 26: Func_5efb60(); break;
            case 27: Func_5effe0(); break;
        }
        if (gSaveFailed) {
            if (gSaveBuffer) {
                operator_delete_arr(gSaveBuffer);
                gSaveBuffer = 0;
            }
            FileClose(gSaveFile);
            return false;
        }
    }
    // pad the file to 0x317fc bytes before the checksum
    while (gSaveBufferPos + gSaveFilePos < 0x317fc) {
        unsigned n = 0x317fc - gSaveBufferPos - gSaveFilePos;
        if (gSaveBufferPos + n < 0xc800) {
            gSaveBufferPos += n;
            break;
        }
        gSaveBufferPos = 0xc800;
        if (!Func_5ec990(false)) {
            if (gSaveBuffer) {
                operator_delete_arr(gSaveBuffer);
                gSaveBuffer = 0;
            }
            FileClose(gSaveFile);
            return false;
        }
    }
    if (Func_5ec990(true)) {
        if (gSaveBuffer) {
            operator_delete_arr(gSaveBuffer);
            gSaveBuffer = 0;
        }
        int r = FileClose(gSaveFile);
        strncpy(gSaveLastPath, gSavePath, 0x103);
        if (r == 0) {
            Func_552d70();
            return true;
        }
        return false;
    }
fail:
    if (gSaveBuffer) {
        operator_delete_arr(gSaveBuffer);
        gSaveBuffer = 0;
    }
    FileClose(gSaveFile);
    return false;
}

// the load; *versionMismatch set (and the state restored) when the version differs
// 0x5ed1d0
bool Func_5ed1d0(bool* versionMismatch) {
    CUnk_5ed5f0 loaded;
    CUnk_5ed5f0 current;
    char tag[8];
    int version;
    *versionMismatch = false;
    int block = 0;
    gSaveFailed = false;
    gSaveChecksum = 0;
    Func_43a850();
    gSaveFile = FileOpen(gSaveLoadPath, "rb");
    if (!gSaveFile) {
        gSaveState_ca3da0.field_0 = 4;
        return false;
    }
    gSaveFileSize = FileGetSize(gSaveFile);
    gSaveFilePos = 0;
    gSaveBufferFill = 0xc800;
    gSaveBufferPos = 0xc800;
    if (!gSaveBuffer)
        gSaveBuffer = (unsigned char*)operator_new(0xc801);
    gSaveLoading = true;
    for (;;) {
        if (!Func_5ecd30(tag, 5)) {
            if (gSaveBuffer) {
                operator_delete_arr(gSaveBuffer);
                gSaveBuffer = 0;
            }
            FileClose(gSaveFile);
            return false;
        }
        if (strncmp(tag, gSaveBlockTag, 5) != 0) {
            if (block > 0)
                Func_5ec310(block - 1, 2);
            if (block == 1)
                current.Func_5ed920(&version);
            goto close;
        }
        switch (block) {
            case 0:
                current.Func_5ed5f0();
                gSaveFailed = !Func_5ecd30(&loaded, sizeof(loaded));
                if (gSaveFailed)
                    goto failed;
                loaded.Func_5ed920(&version);
                if (version != Func_5ec960()) {
                    current.Func_5ed920(&version);
                    Func_5ec840(true);
                    *versionMismatch = true;
                    return false;
                }
                break;
            case 1: Func_5f0d00(); break;
            case 2:
                if (Func_5ee890() && Func_5f0790())
                    Func_5eeff0();
                break;
            case 3: Func_5eee30(); break;
            case 4: Func_5ef0a0(); break;
            case 5: gPaths.Func_5ef160(); break;
            case 6: Func_5ef200(); break;
            case 8: Func_5ef3d0(); break;
            case 9: Func_5f10f0(); break;
            case 10: Func_5eea50(); break;
            case 11: Func_5ef700(); break;
            case 12: Func_5ef610(); break;
            case 15: gPlayers[gPlayerIndex].Func_5ef770(); break;
            case 16: Func_5ef860(); break;
            case 17: Func_5ef910(); break;
            case 18: Func_5ee520(); break;
            case 19: Func_5ef990(); break;
            case 20: Func_5efa20(); break;
            case 21: Func_5f11d0(); break;
            case 22: Func_5efac0(); break;
            case 23: Func_5efb30(); break;
            case 24: Func_5f1630(); break;
            case 25: Func_5f12e0(); break;
            case 26: Func_5efd90(); break;
            case 27: Func_5effc0(); break;
        }
        if (gSaveFailed) {
        failed:
            Func_5ec310(block, 1);
        close:
            if (gSaveBuffer) {
                operator_delete_arr(gSaveBuffer);
                gSaveBuffer = 0;
            }
            FileClose(gSaveFile);
            gSaveLoading = false;
            return false;
        }
        if (++block >= 28)
            break;
    }
    gSaveLoading = false;
    if (gSaveBuffer) {
        operator_delete_arr(gSaveBuffer);
        gSaveBuffer = 0;
    }
    if (FileClose(gSaveFile))
        return false;
    Func_636c70();
    return true;
}

extern char gStatsC_c0bc28[];                    // 0xc0bc28 (a mission pack name, or empty)
extern unsigned char g_bffbe0;                   // 0xbffbe0
extern CText gText;                              // 0x949960
void GxtStrcpy(const char* ascii, void* out);    // 0x735c40: ASCII to GXT
void GxtCopy_6cd2e0(void* dst, const void* src); // 0x6cd2e0 GXT string copy
int GxtStrlen_735ce0(const void* s);             // 0x735ce0
extern int g_bffbdc_5dd;                         // 0xbffbdc
extern CVector gCamPos_bfcdec;                   // 0xbfcdec
extern CMatrix gCamMatrix_bfcdbc;                // 0xbfcdbc
extern int g_bfd4d0;                             // 0xbfd4d0
extern int g_bfd4cc;                             // 0xbfd4cc
extern unsigned char gClockMonth;                // 0xbfd4c9
extern unsigned char gClockDay;                  // 0xbfd4c8
extern unsigned char gClockHours;                // 0xbfd4c7
extern unsigned char gClockMinutes;              // 0xbfd4c6
extern unsigned char gClockDayOfWeek;            // 0xbfd4c3
extern unsigned char g_bfd4c2;                   // 0xbfd4c2
extern unsigned char g_bfd4bf;                   // 0xbfd4bf
extern unsigned char g_bfd4be;                   // 0xbfd4be
extern unsigned char g_bfd4bd;                   // 0xbfd4bd
extern unsigned char g_bfd4bc;                   // 0xbfd4bc
CPad* GetPad(int i);                             // 0x550530
extern char g_9e0cb4;                            // 0x9e0cb4
extern unsigned g_c0fd74;                        // 0xc0fd74
extern float gTimeScale;                         // 0xc0fd58
extern float g_c0fd50;                           // 0xc0fd50
extern float gTimeStep_c0fd4c;                   // 0xc0fd4c
extern unsigned gFrameCounter;                   // 0xc0fd40
extern short gOldWeather;                        // 0xd0d070
extern short gNewWeather;                        // 0xd0d06c
extern short g_d0d068;                           // 0xd0d068
extern float gInterp;                            // 0xd0d05c
extern int gWeatherCycleIndex;                   // 0xd0d060
extern float g_d0d074;                           // 0xd0d074
extern int g_bfc4fc_532;                         // 0xbfc4fc
extern int g_bfc510_530;                         // 0xbfc510
extern unsigned char gB_93ea11;                  // 0x93ea11
extern int gCurrArea;                            // 0xbffbe4
extern char g_c007a2;                            // 0xc007a2
extern int g_c0d05c;                             // 0xc0d05c
extern int g_c0f694;                             // 0xc0f694
extern float g_c0d054;                           // 0xc0d054
extern int g_c0d058;                             // 0xc0d058
extern int gWaterFile_cbef30;                    // 0xcbef30
extern char g_bffc14;                            // 0xbffc14
extern char g_bffc15_431;                        // 0xbffc15
extern int g_940880;                             // 0x940880
extern int gMaxChaos;                            // 0x940884
extern char gFlag_bffed9;                        // 0xbffed9
extern char gFlag_bffeda;                        // 0xbffeda
extern char gFlag_bffed8;                        // 0xbffed8
extern int g_c33964;                             // 0xc33964
extern char gJackHelpShown_661;                  // 0xc98f99
extern char gCheat_9e0cb3;                       // 0x9e0cb3
extern char g_9e0cb2;                            // 0x9e0cb2
extern void (*g_914444)();                       // 0x914444 (called instead of toggling 0x9e0cb3 when set)
extern void (*g_914440)();                       // 0x914440 (likewise for 0x9e0cb2)

// 0x5ed5f0
void CUnk_5ed5f0::Func_5ed5f0() {
    const char* key;
    if (gStatsC_c0bc28[0])
        key = gStatsC_c0bc28;
    else if (g_bffbe0)
        key = "MPACKID";
    else
        key = "ITBEG";
    char* name = gText.Get(key);
    char dots[5];
    char gxtDots[4];
    memcpy(dots, "...'", 5);
    GxtStrcpy(dots, gxtDots);
    gxtDots[3] = 0;
    GxtCopy_6cd2e0(field_4, name);
    int len = GxtStrlen_735ce0(field_4);
    field_4[len] = 0;
    if (len > 0x16)
        GxtCopy_6cd2e0(field_4 + 0x12, gxtDots);
    field_4[0x17] = 0;
    field_0 = Func_5ec960();
    field_68 = g_bffbe0;
    field_6c = g_bffbdc_5dd;
    field_70 = gCamPos_bfcdec.x;
    field_74 = gCamPos_bfcdec.y;
    field_78 = gCamPos_bfcdec.z;
    field_7c = g_bfd4d0;
    field_80 = g_bfd4cc;
    field_84 = gClockMonth;
    field_85 = gClockDay;
    field_86 = gClockHours;
    field_87 = gClockMinutes;
    field_88 = gClockDayOfWeek;
    field_89 = g_bfd4c2;
    field_8a = g_bfd4bf;
    field_8b = g_bfd4be;
    field_8c = g_bfd4bd;
    field_8d = g_bfd4bc;
    field_8e = GetPad(0)->field_10a;
    field_90 = g_9e0cb4 != 0;
    field_94 = g_c0fd74;
    field_98 = gTimeScale;
    field_9c = g_c0fd50;
    field_a0 = gTimeStep_c0fd4c;
    field_a4 = gFrameCounter;
    field_a8 = gOldWeather;
    field_aa = gNewWeather;
    field_ac = g_d0d068;
    field_b0 = gInterp;
    field_b4 = gWeatherCycleIndex;
    field_b8 = g_d0d074;
    field_bc = g_bfc4fc_532;
    field_c0 = g_bfc510_530;
    field_11c = gB_93ea11;
    field_c4 = gCurrArea;
    field_c8 = g_c007a2 != 0;
    field_cc = g_c0d05c;
    field_d0 = g_c0f694 != 0;
    field_d4 = g_c0d054;
    field_d8 = g_c0d058;
    field_dc = gWaterFile_cbef30;
    field_e0 = g_bffc14;
    field_e1 = g_bffc15_431;
    field_e4 = g_940880;
    field_e8 = gMaxChaos;
    field_ed = gFlag_bffed9;
    field_ec = gFlag_bffeda;
    field_ee = gFlag_bffed8;
    GetLocalTime(&field_11e);
    field_130 = g_c33964;
    field_134 = gJackHelpShown_661;
    field_135 = gCheat_9e0cb3 != 0;
    field_136 = g_9e0cb2 != 0;
}

// 0x5ed920
void CUnk_5ed5f0::Func_5ed920(int* version) {
    *version = field_0;
    g_bffbe0 = field_68;
    g_bffbdc_5dd = field_6c;
    gCamMatrix_bfcdbc.SetTranslate(field_70, field_74, field_78);
    g_bfd4d0 = field_7c;
    g_bfd4cc = field_80;
    gClockMonth = field_84;
    gClockDay = field_85;
    gClockHours = field_86;
    gClockMinutes = field_87;
    gClockDayOfWeek = field_88;
    g_bfd4c2 = field_89;
    g_bfd4bf = field_8a;
    g_bfd4be = field_8b;
    g_bfd4bd = field_8c;
    g_bfd4bc = field_8d != 0;
    GetPad(0)->field_10a = field_8e;
    g_9e0cb4 = field_90;
    g_c0fd74 = field_94;
    if (field_94 > 4140000000u) {
        g_bfd4cc = 1;
        g_c0fd74 = 1;
    }
    gTimeScale = field_98;
    g_c0fd50 = field_9c;
    gTimeStep_c0fd4c = field_a0;
    gFrameCounter = field_a4;
    gOldWeather = field_a8;
    gNewWeather = field_aa;
    g_d0d068 = field_ac;
    gInterp = field_b0;
    gWeatherCycleIndex = field_b4;
    g_d0d074 = field_b8;
    g_bfc4fc_532 = field_bc;
    g_bfc510_530 = field_c0;
    gB_93ea11 = field_11c;
    gCurrArea = field_c4;
    g_c007a2 = field_c8;
    g_c0d05c = field_cc;
    g_c0f694 = field_d0;
    g_c0d054 = field_d4;
    g_c0d058 = field_d8;
    gWaterFile_cbef30 = field_dc;
    g_bffc14 = field_e0;
    g_bffc15_431 = field_e1;
    g_940880 = field_e4;
    gMaxChaos = field_e8;
    gFlag_bffed9 = field_ed;
    gFlag_bffeda = field_ec;
    gFlag_bffed8 = field_ee;
    g_c33964 = field_130;
    gJackHelpShown_661 = field_134;
    if (field_135) {
        if (g_914444)
            g_914444();
        else
            gCheat_9e0cb3 = !gCheat_9e0cb3;
    }
    if (field_136) {
        if (g_914440) {
            g_914440();
            return;
        }
        g_9e0cb2 = !g_9e0cb2;
    }
}

// 0x5edc00
void CUnk_5edc00::Func_5edc00(CObject* o) {
    m_matrix.Compress(o->m_matrix);
    field_18 = o->m_pickupAmmo;
    field_1a = o->field_13e;
    field_1c = o->m_removalTime;
    field_24 = 0;
    field_20 = o->m_flags;
    field_28 = o->m_objectFlags;
    field_2c = o->m_objectType;
    field_2d = o->m_damageEffect;
    field_2f = 0;
    field_2e = o->field_145;
    if (o->m_physicalFlags & 4)
        field_2f = 1;
    if (o->m_physicalFlags & 0x2000)
        field_2f |= 2;
    if (o->m_physicalFlags & 0x40000)
        field_2f |= 4;
    if (o->m_physicalFlags & 0x80000)
        field_2f |= 8;
    if (o->m_physicalFlags & 0x100000)
        field_2f |= 0x10;
    if (o->m_physicalFlags & 0x200000)
        field_2f |= 0x20;
    if (o->m_physicalFlags & 0x800000)
        field_2f |= 0x40;
}

// 0x5edcd0
void CUnk_5edc00::Func_5edcd0(CObject* o) {
    m_matrix.Decompress(o->m_matrix);
    o->m_pickupAmmo = field_18;
    o->field_13e = field_1a;
    o->m_removalTime = field_1c;
    o->m_flags = field_20;
    o->m_objectFlags = field_28;
    o->m_objectType = field_2c;
    o->m_damageEffect = field_2d;
    o->field_145 = field_2e;
    if (field_2f & 1) o->m_physicalFlags |= 4;
    else o->m_physicalFlags &= ~4u;
    if (field_2f & 2) o->m_physicalFlags |= 0x2000;
    else o->m_physicalFlags &= ~0x2000u;
    if (field_2f & 4) o->m_physicalFlags |= 0x40000;
    else o->m_physicalFlags &= ~0x40000u;
    if (field_2f & 8) o->m_physicalFlags |= 0x80000;
    else o->m_physicalFlags &= ~0x80000u;
    if (field_2f & 0x10) o->m_physicalFlags |= 0x100000;
    else o->m_physicalFlags &= ~0x100000u;
    if (field_2f & 0x20) o->m_physicalFlags |= 0x200000;
    else o->m_physicalFlags &= ~0x200000u;
    if (field_2f & 0x40) {
        o->m_physicalFlags |= 0x800000;
        return;
    }
    o->m_physicalFlags &= ~0x800000u;
}

// 0x5eddd0
void CUnk_5eddd0::Func_5eddd0(CVehicle* v) {
    m_matrix.Func_5b1e10(v->m_matrix);
    field_49 = v->m_nPrimaryColor;
    field_4a = v->m_nSecondaryColor;
    field_4b = v->m_nTertiaryColor;
    field_4c = v->m_nQuaternaryColor;
    field_4e = v->m_nAlarmState;
    field_50 = v->m_nMaxPassengers;
    field_54 = *(int*)&v->m_steerAngle;
    field_58 = *(int*)&v->m_gasPedal;
    field_5c = *(int*)&v->m_brakePedal;
    field_60 = v->m_nVehicleUpperFlags;
    field_64 = v->m_nVehicleLowerFlags;
}

// 0x5ede60
void CUnk_5eddd0::Func_5ede60(CVehicle* v) {
    v->SetMatrix_560620(&m_matrix);
    v->m_nPrimaryColor = field_49;
    v->m_nSecondaryColor = field_4a;
    v->m_nTertiaryColor = field_4b;
    v->m_nQuaternaryColor = field_4c;
    v->m_nAlarmState = field_4e;
    v->m_nMaxPassengers = field_50;
    *(int*)&v->m_steerAngle = field_54;
    *(int*)&v->m_gasPedal = field_58;
    *(int*)&v->m_brakePedal = field_5c;
    v->m_nVehicleUpperFlags = field_60;
    v->m_nVehicleLowerFlags = field_64;
}

// 0x5edef0
void CUnk_5edef0::Func_5edef0(CPlayerData* d) {
    field_0 = d->m_wanted->field_0;
    field_4 = (unsigned char)d->m_wanted->field_2c;
    m_clothes = *d->m_clothes;
    field_80 = d->field_20;
}

// 0x5edf30
void CUnk_5edef0::Func_5edf30(CPlayerData* d) {
    d->m_wanted->field_0 = field_0;
    d->m_wanted->field_2c = field_4;
    *d->m_clothes = m_clothes;
    d->field_20 = field_80;
}

extern unsigned char g_9e2630;                                                             // 0x9e2630
extern unsigned char g_9e2632;                                                             // 0x9e2632
extern int g_9e2604, g_9e2600;                                                             // 0x9e2604 0x9e2600
extern char* g_9e262c;                                                                     // 0x9e262c a zone info (0x11 bytes each at 0xc2eff8) or 0
extern char* g_9e2628;                                                                     // 0x9e2628 a navigation zone (0x20 bytes each at 0xc309a0) or 0
extern unsigned char gZoneInfos[][0x11];                                                   // 0xc2eff8
extern unsigned short g_c2eff0;                                                            // 0xc2eff0 zone infos in use
extern char gNavigZones_c309a0[][0x20];                                                    // 0xc309a0
extern unsigned short g_c30934;                                                            // 0xc30934 navigation zones in use
extern int g_9e2648, g_9e264c, g_9e2650, g_9e2624, g_9e25f0, g_9e25f8, g_9e25f4, g_9e25ec; // 0x9e2648..
extern float g_9e25e8;                                                                     // 0x9e25e8
extern int g_9e2654;                                                                       // 0x9e2654
extern float g_9e2658;                                                                     // 0x9e2658
extern int g_9e265c;                                                                       // 0x9e265c
extern int g_9e25e4;                                                                       // 0x9e25e4
extern int g_9e2638;                                                                       // 0x9e2638
extern float g_9e263c;                                                                     // 0x9e263c
extern float g_9e2620;                                                                     // 0x9e2620

// 0x5ee100
void CUnk_5ee100::Func_5ee100() {
    field_0 = g_9e2630;
    field_4 = g_9e2604;
    field_8 = g_9e2600;
    field_c = -1;
    if (g_9e262c) {
        for (int i = 0; i < (int)g_c2eff0; i++) {
            if (g_9e262c == (char*)gZoneInfos[i]) {
                field_c = i;
                break;
            }
        }
    }
    field_10 = -1;
    if (g_9e2628) {
        for (int i = 0; i < (int)g_c30934; i++) {
            if (g_9e2628 == gNavigZones_c309a0[i]) {
                field_10 = i;
                break;
            }
        }
    }
    field_14[0] = g_9e2648;
    field_14[1] = g_9e264c;
    field_14[2] = g_9e2650;
    field_14[3] = g_9e2624;
    field_14[4] = g_9e25f0;
    field_14[5] = g_9e25f8;
    field_14[6] = g_9e25f4;
    field_14[7] = g_9e25ec;
    field_14[8] = g_9e25e8;
    field_14[9] = g_9e2654;
    field_14[10] = g_9e2658;
    field_14[11] = g_9e265c;
    field_14[12] = g_9e25e4;
    field_48 = g_9e2638;
    field_4c = g_9e2632;
    field_50 = g_9e263c;
    field_54 = g_9e2620;
}

// 0x5ee220
void CUnk_5ee100::Func_5ee220() {
    g_9e2630 = field_0;
    g_9e2604 = field_4;
    g_9e2600 = field_8;
    g_9e262c = field_c == -1 ? 0 : (char*)gZoneInfos[field_c];
    g_9e2628 = field_10 == -1 ? 0 : gNavigZones_c309a0[field_10];
    g_9e2648 = field_14[0];
    g_9e264c = field_14[1];
    g_9e2650 = field_14[2];
    g_9e2624 = field_14[3];
    g_9e25f0 = field_14[4];
    g_9e25f8 = field_14[5];
    g_9e25f4 = field_14[6];
    g_9e25ec = field_14[7];
    g_9e25e8 = field_14[8];
    g_9e2654 = field_14[9];
    g_9e2658 = field_14[10];
    g_9e265c = field_14[11];
    g_9e25e4 = field_14[12];
    g_9e2638 = field_48;
    g_9e2632 = field_4c;
    g_9e263c = field_50;
    g_9e2620 = field_54;
}

// 0x5ee310
bool CObject::Func_5ee310() {
    CUnk_5edc00 s;
    int size = sizeof(s);
    s.Func_5edc00(this);
    Func_5eccb0(&size, 4);
    Func_5eccb0(&s, sizeof(s));
    return true;
}

// 0x5ee350
bool CObject::Func_5ee350() {
    CUnk_5edc00 s;
    int size;
    Func_5ecd30(&size, 4);
    Func_5ecd30(&s, sizeof(s));
    s.Func_5edcd0(this);
    return true;
}

// 0x5ee390
CUnk_5f00b0::~CUnk_5f00b0() {}

// 0x5ee3b0
CUnk_5edef0::CUnk_5edef0() {}

// 0x5ee3d0
CUnk_5eddd0::~CUnk_5eddd0() {}

// 0x5ee3e0
bool CVehicle::Load() {
    CUnk_5eddd0 s;
    int size;
    Func_5ecd30(&size, 4);
    Func_5ecd30(&s, sizeof(s));
    s.Func_5ede60(this);
    return true;
}

// 0x5ee450
bool CAutomobile::Load() {
    CUnk_5eddd0 s;
    int size;
    Func_5ecd30(&size, 4);
    Func_5ecd30(&s, sizeof(s));
    s.Func_5ede60(this);
    Func_5ecd30(&m_damageManager, 0x18);
    return true;
}

extern CStreamingInfo_407 gStreamingInfo[26316]; // 0x95c8a0

// the streaming flags of every loaded model
// 0x5ee4d0
bool Func_5ee4d0() {
    for (CStreamingInfo_407* s = gStreamingInfo; s < gStreamingInfo + 26316; s++) {
        unsigned char f = 0xff;
        if (s->loadState == 1)
            f = s->flags & ~1;
        Func_5eccb0(&f, 1);
    }
    return true;
}

// 0x5ee520
bool Func_5ee520() {
    for (CStreamingInfo_407* s = gStreamingInfo; s < gStreamingInfo + 26316; s++) {
        unsigned char f;
        Func_5ecd30(&f, 1);
        if (s->loadState == 1 && f != 0xff && f != 0xfe)
            s->flags |= f & 0xfe;
    }
    return true;
}

void RequestModel(int id, int flags);           // 0x408b00
void LoadAllRequestedModels(bool onlyPriority); // 0x40fc00
extern CBaseModelInfo* gModelInfos_4226[20000]; // 0xb12818
extern int gCarCounts[9];                       // 0x9e0bd4
void UpdateCarCount(CVehicle* v, int a);        // 0x4257d0
void WorldAdd(CEntity* e);                      // 0x57c410
void WorldRemove(CEntity* e);                   // 0x57c480

// the vehicles of the save (handle, model, then the vehicle's own load)
// 0x5ee570
bool Func_5ee570() {
    int count;
    Func_5ecd30(&count, 4);
    for (int i = 0; i < count; i++) {
        int handle, model;
        Func_5ecd30(&handle, 4);
        Func_5ecd30(&model, 4);
        RequestModel(model, 8);
        LoadAllRequestedModels(false);
        void* m;
        CVehicle* v;
        switch (*(int*)(((char*)gModelInfos_4226[model]) + 0x3c)) {
            case 1:
                m = CVehicle::operator new(0x99c, handle);
                v = m ? (CVehicle*)((CVehCtor*)m)->Ctor1(model, 1) : 0;
                break;
            case 2:
                m = CVehicle::operator new(0x9bc, handle);
                v = m ? (CVehicle*)((CVehCtor*)m)->Ctor2(model, 1) : 0;
                break;
            case 3:
                m = CVehicle::operator new(0xa18, handle);
                v = m ? (CVehicle*)((CVehCtor*)m)->Ctor3(model, 1) : 0;
                break;
            case 4:
                m = CVehicle::operator new(0xa04, handle);
                v = m ? (CVehicle*)((CVehCtor*)m)->Ctor4(model, 1) : 0;
                break;
            case 5:
                m = CVehicle::operator new(0x7e8, handle);
                v = m ? (CVehicle*)((CVehCtor*)m)->Ctor5(model, 1) : 0;
                break;
            case 6:
                m = CVehicle::operator new(0x6ac, handle);
                v = m ? (CVehicle*)((CVehCtor*)m)->Ctor6(model, 1) : 0;
                break;
            case 9:
                m = CVehicle::operator new(0x814, handle);
                v = m ? (CVehicle*)((CVehCtor*)m)->Ctor9(model, 1) : 0;
                ((char*)v)[0x614] |= 0x10; // sic: also through 0 (CBike +0x614 flags)
                break;
            case 10:
                m = CVehicle::operator new(0x838, handle);
                v = m ? (CVehicle*)((CVehCtor*)m)->Ctor10(model, 1) : 0;
                ((char*)v)[0x614] |= 0x10; // sic
                break;
            case 11:
                m = CVehicle::operator new(0x9f4, handle);
                v = m ? (CVehicle*)((CVehCtor*)m)->Ctor11(model, 1) : 0;
                break;
            default:
                m = CVehicle::operator new(0x988, handle);
                v = m ? (CVehicle*)((CVehCtor*)m)->CtorDefault(model, 1, 1) : 0;
                break;
        }
        v->Load();
        gCarCounts[0]--;
        UpdateCarCount(v, 0);
        WorldAdd(v);
    }
    return true;
}

// the player peds of the save
// 0x5ee890
bool Func_5ee890() {
    int count;
    CPlayerPed* p = 0;
    Func_5ecd30(&count, 4);
    for (int i = 0; i < count; i++) {
        int handle, model, type;
        Func_5ecd30(&handle, 4);
        Func_5ecd30(&model, 4);
        Func_5ecd30(&type, 4);
        if (type == 0) {
            p = new (handle) CPlayerPed(0, 0);
            p->field_71a = 100;
            gPlayers[0].m_ped = p;
        }
        p->Vfunc25(); // sic: the last player ped again for other types
        WorldAdd(p);
    }
    return true;
}

extern int g_c3099c;                  // 0xc3099c
extern unsigned short g_c2eb08;       // 0xc2eb08 map zones in use
extern char gMapZones_c2eb10[][0x20]; // 0xc2eb10
extern char gMapRevealed[100];        // 0xc30938
extern unsigned g_c2eff4;             // 0xc2eff4
void Func_586200();                   // 0x586200

// 0x5ee970
bool Func_5ee970() {
    Func_5eccb0(&g_c3099c, 4);
    Func_5eccb0(&g_c30934, 2);
    Func_5eccb0(&g_c2eff0, 2);
    Func_5eccb0(&g_c2eb08, 2);
    for (unsigned short i = 0; i < g_c30934; i++)
        Func_5eccb0(gNavigZones_c309a0[i], 0x20);
    for (unsigned short i = 0; i < g_c2eff0; i++)
        Func_5eccb0(gZoneInfos[i], 0x11);
    for (unsigned short i = 0; i < g_c2eb08; i++)
        Func_5eccb0(gMapZones_c2eb10[i], 0x20);
    Func_5eccb0(gMapRevealed, 100);
    Func_5eccb0(&g_c2eff4, 4);
    return true;
}

// 0x5eea50
bool Func_5eea50() {
    Func_586200();
    Func_5ecd30(&g_c3099c, 4);
    Func_5ecd30(&g_c30934, 2);
    Func_5ecd30(&g_c2eff0, 2);
    Func_5ecd30(&g_c2eb08, 2);
    for (unsigned short i = 0; i < g_c30934; i++)
        Func_5ecd30(gNavigZones_c309a0[i], 0x20);
    for (unsigned short i = 0; i < g_c2eff0; i++)
        Func_5ecd30(gZoneInfos[i], 0x11);
    for (unsigned short i = 0; i < g_c2eb08; i++)
        Func_5ecd30(gMapZones_c2eb10[i], 0x20);
    Func_5ecd30(gMapRevealed, 100);
    Func_5ecd30(&g_c2eff4, 4);
    return true;
}

// 0x5eeb40
void CUnk_5eeb40::Func_5eeb40(CGarage* g) {
    m_type = g->m_type;
    field_1 = g->field_4d;
    field_2 = g->field_4e;
    for (int i = 0; i < 15; i++)
        field_4[i] = g->field_0[i];
    field_40 = g->field_3c;
    strcpy(m_name, g->m_name);
    field_4c = g->field_4f;
}

// 0x5eebe0
void CUnk_5eeb40::Func_5eebe0(CGarage* g) {
    g->m_type = m_type;
    g->field_4d = field_1;
    g->field_4e = field_2;
    for (int i = 0; i < 15; i++)
        g->field_0[i] = field_4[i];
    g->field_3c = field_40;
    g->field_40 = 0;
    strcpy(g->m_name, m_name);
    g->field_4f = field_4c;
}

void Func_44d3c0_445();                              // 0x44d3c0
extern unsigned gNumGarages_9e3ab4;                  // 0x9e3ab4
extern CGarage gGarages_9e3ac0[50];                  // 0x9e3ac0
extern char gNoBombCharge;                           // 0x9e3a77
extern char gNoResprayCharge_9e3a76;                 // 0x9e3a76
extern char g_9e3a75;                                // 0x9e3a75
extern int g_9e3a94_44a, g_9e3a90_44a, g_9e3a8c_44a; // 0x9e3a94 0x9e3a90 0x9e3a8c
extern int g_9e3a7c_44a[4];                          // 0x9e3a7c
extern int g_9e3a70_44a;                             // 0x9e3a70
extern char gStoredCars[][0x100];                    // 0x9e2668 (4 records of 0x40 per garage type)
extern int g_9e3aac_44a, g_9e3ab0_44a;               // 0x9e3aac 0x9e3ab0
extern char g_9e3a74;                                // 0x9e3a74

// 0x5eec90
bool Func_5eec90() {
    Func_44d3c0_445();
    Func_5eccb0(&gNumGarages_9e3ab4, 4);
    Func_5eccb0(&gNoBombCharge, 1);
    Func_5eccb0(&gNoResprayCharge_9e3a76, 1);
    Func_5eccb0(&g_9e3a75, 1);
    Func_5eccb0(&g_9e3a94_44a, 4);
    Func_5eccb0(&g_9e3a90_44a, 4);
    Func_5eccb0(&g_9e3a8c_44a, 4);
    for (int* p = g_9e3a7c_44a; p < g_9e3a7c_44a + 4; p++)
        Func_5eccb0(p, 4);
    Func_5eccb0(&g_9e3a70_44a, 4);
    for (char* t = gStoredCars[0]; t < gStoredCars[0] + 0x100; t += 0x40) {
        char* r = t;
        for (int i = 20; i != 0; i--) {
            Func_5eccb0(r, 0x40);
            r += 0x100;
        }
    }
    for (unsigned i = 0; i < gNumGarages_9e3ab4; i++) {
        CUnk_5eeb40 s;
        s.Func_5eeb40(&gGarages_9e3ac0[i]);
        Func_5eccb0(&s, sizeof(s));
    }
    return true;
}

// 0x5eee30
bool Func_5eee30() {
    Func_44d3c0_445();
    Func_5ecd30(&gNumGarages_9e3ab4, 4);
    Func_5ecd30(&gNoBombCharge, 1);
    Func_5ecd30(&gNoResprayCharge_9e3a76, 1);
    Func_5ecd30(&g_9e3a75, 1);
    Func_5ecd30(&g_9e3a94_44a, 4);
    Func_5ecd30(&g_9e3a90_44a, 4);
    Func_5ecd30(&g_9e3a8c_44a, 4);
    for (int* p = g_9e3a7c_44a; p < g_9e3a7c_44a + 4; p++)
        Func_5ecd30(p, 4);
    Func_5ecd30(&g_9e3a70_44a, 4);
    for (char* t = gStoredCars[0]; t < gStoredCars[0] + 0x100; t += 0x40) {
        char* r = t;
        for (int i = 20; i != 0; i--) {
            Func_5ecd30(r, 0x40);
            r += 0x100;
        }
    }
    for (unsigned i = 0; i < gNumGarages_9e3ab4; i++) {
        CUnk_5eeb40 s;
        Func_5ecd30(&s, sizeof(s));
        s.Func_5eebe0(&gGarages_9e3ac0[i]);
    }
    g_9e3aac_44a = 0;
    g_9e3ab0_44a = 0;
    g_9e3a74 = 0;
    return true;
}

extern int gScriptPairs_abc170[10][2]; // 0xabc170
void Func_476250(int a, int b);        // 0x476250

// 0x5eeff0
bool Func_5eeff0() {
    for (unsigned i = 0; i < 10; i++) {
        if (gScriptPairs_abc170[i][0] != -1 && gScriptPairs_abc170[i][1] != -1)
            Func_476250(gScriptPairs_abc170[i][0], gScriptPairs_abc170[i][1]);
    }
    return true;
}

extern int g_9e230c;       // 0x9e230c restart count
extern char gByte;         // 0x9146a0 wasted costs money
extern char gByte_9146a1;  // 0x9146a1 busted costs money
extern char g_9e2307;      // 0x9e2307
extern int g_9e2360;       // 0x9e2360
extern int g_9e2310[];     // 0x9e2310
extern CVector g_9e2380[]; // 0x9e2380

// 0x5ef020
bool Func_5ef020() {
    Func_5eccb0(&g_9e230c, 4);
    Func_5eccb0(&gByte, 1);
    Func_5eccb0(&gByte_9146a1, 1);
    Func_5eccb0(&g_9e2307, 1);
    Func_5eccb0(&g_9e2360, 4);
    for (int i = 0; i < g_9e230c; i++) {
        Func_5eccb0(&g_9e2380[i], 0xc);
        Func_5eccb0(&g_9e2310[i], 4);
    }
    return true;
}

// 0x5ef0a0
bool Func_5ef0a0() {
    Func_5ecd30(&g_9e230c, 4);
    Func_5ecd30(&gByte, 1);
    Func_5ecd30(&gByte_9146a1, 1);
    Func_5ecd30(&g_9e2307, 1);
    Func_5ecd30(&g_9e2360, 4);
    for (int i = 0; i < g_9e230c; i++) {
        Func_5ecd30(&g_9e2380[i], 0xc);
        Func_5ecd30(&g_9e2310[i], 4);
    }
    return true;
}

// 0x5ef120
bool CPathFind::Func_5ef120() {
    Func_5eccb0(&m_nNumNodeSwitches, 4);
    for (int i = 0; i < m_nNumNodeSwitches; i++)
        Func_5eccb0(&m_aNodeSwitches[i], 0x1c);
    return true;
}

// 0x5ef160
bool CPathFind::Func_5ef160() {
    Func_5ecd30(&m_nNumNodeSwitches, 4);
    for (int i = 0; i < m_nNumNodeSwitches; i++)
        Func_5ecd30(&m_aNodeSwitches[i], 0x1c);
    return true;
}

extern CPickup gPickups[620];                 // 0x9f02d8
extern unsigned short gNumCollected_9f003c;   // 0x9f003c
extern char g_914870_458;                     // 0x914870
extern int gList_9f0040[20];                  // 0x9f0040
extern unsigned short gNumPickupTexts_9f0090; // 0x9f0090

// 0x5ef1a0
bool Func_5ef1a0() {
    for (CPickup* p = gPickups; p < gPickups + 620; p++)
        Func_5eccb0(p, sizeof(CPickup));
    Func_5eccb0(&gNumCollected_9f003c, 2);
    Func_5eccb0(&g_914870_458, 1);
    for (int i = 0; i < 20; i++)
        Func_5eccb0(&gList_9f0040[i], 4);
    return true;
}

// 0x5ef200
bool Func_5ef200() {
    for (CPickup* p = gPickups; p < gPickups + 620; p++) {
        Func_5ecd30(p, sizeof(CPickup));
        if (p->m_type && p->m_object) {
            p->m_flags &= ~8;
            p->m_object = 0;
        }
    }
    gNumPickupTexts_9f0090 = 0;
    Func_5ecd30(&gNumCollected_9f003c, 2);
    Func_5ecd30(&g_914870_458, 1);
    for (int i = 0; i < 20; i++)
        Func_5ecd30(&gList_9f0040[i], 4);
    return true;
}

extern unsigned short g_abac14;              // 0xabac14
extern CVector g_abacb8[];                   // 0xabacb8
extern float g_abac90[];                     // 0xabac90
extern int g_abac68[];                       // 0xabac68
extern unsigned short g_abac10;              // 0xabac10
extern CVector g_abad30[];                   // 0xabad30
extern float g_abac40[];                     // 0xabac40
extern int g_abac18[];                       // 0xabac18
extern char g_ababfb, g_ababfa, g_ababf9;    // 0xababfb 0xababfa 0xababf9
extern CVector g_abada8, g_abadb4, g_abadc0; // 0xabada8 0xabadb4 0xabadc0
extern int g_abac08;                         // 0xabac08
extern float g_abac04;                       // 0xabac04
extern int g_abac00;                         // 0xabac00
extern float g_ababfc;                       // 0xababfc
void Func_464ef0();                          // 0x464ef0

// 0x5ef280
bool Func_5ef280() {
    Func_5eccb0(&g_abac14, 2);
    for (unsigned short i = 0; i < g_abac14; i++) {
        Func_5eccb0(&g_abacb8[i], 0xc);
        Func_5eccb0(&g_abac90[i], 4);
        Func_5eccb0(&g_abac68[i], 4);
    }
    Func_5eccb0(&g_abac10, 2);
    for (unsigned short i = 0; i < g_abac10; i++) {
        Func_5eccb0(&g_abad30[i], 0xc);
        Func_5eccb0(&g_abac40[i], 4);
        Func_5eccb0(&g_abac18[i], 4);
    }
    Func_5eccb0(&g_ababfb, 1);
    Func_5eccb0(&g_abada8, 0xc);
    Func_5eccb0(&g_ababfa, 1);
    Func_5eccb0(&g_ababf9, 1);
    Func_5eccb0(&g_abadb4, 0xc);
    Func_5eccb0(&g_abac08, 4);
    Func_5eccb0(&g_abac04, 4);
    Func_5eccb0(&g_abadc0, 0xc);
    Func_5eccb0(&g_abac00, 4);
    Func_5eccb0(&g_ababfc, 4);
    return true;
}

// 0x5ef3d0
bool Func_5ef3d0() {
    Func_464ef0();
    Func_5ecd30(&g_abac14, 2);
    for (unsigned short i = 0; i < g_abac14; i++) {
        Func_5ecd30(&g_abacb8[i], 0xc);
        Func_5ecd30(&g_abac90[i], 4);
        Func_5ecd30(&g_abac68[i], 4);
    }
    Func_5ecd30(&g_abac10, 2);
    for (unsigned short i = 0; i < g_abac10; i++) {
        Func_5ecd30(&g_abad30[i], 0xc);
        Func_5ecd30(&g_abac40[i], 4);
        Func_5ecd30(&g_abac18[i], 4);
    }
    Func_5ecd30(&g_ababfb, 1);
    Func_5ecd30(&g_abada8, 0xc);
    Func_5ecd30(&g_ababfa, 1);
    Func_5ecd30(&g_ababf9, 1);
    Func_5ecd30(&g_abadb4, 0xc);
    Func_5ecd30(&g_abac08, 4);
    Func_5ecd30(&g_abac04, 4);
    Func_5ecd30(&g_abadc0, 0xc);
    Func_5ecd30(&g_abac00, 4);
    Func_5ecd30(&g_ababfc, 4);
    return true;
}

extern CCarGenerator gCarGenerators[500]; // 0xca8a70
extern int gNumCarGenerators;             // 0xca8974
extern char g_ca8971, g_ca8970;           // 0xca8971 0xca8970
extern int g_ca8a68;                      // 0xca8a68
extern int g_ca8978[15][4];               // 0xca8978
void Func_6f45e0();                       // 0x6f45e0

// 0x5ef520
bool Func_5ef520() {
    int count = 0;
    for (int i = 0; i < 500; i++) {
        if (gCarGenerators[i].field_1c == 0 && gCarGenerators[i].field_1d != 0)
            count++;
    }
    Func_5eccb0(&count, 4);
    Func_5eccb0(&g_ca8971, 1);
    Func_5eccb0(&g_ca8970, 1);
    unsigned short i = 0;
    do {
        if (gCarGenerators[i].field_1c == 0 && gCarGenerators[i].field_1d != 0) {
            Func_5eccb0(&i, 2);
            Func_5eccb0(&gCarGenerators[i], 0x20);
        }
        i++;
    } while (i < 500);
    Func_5eccb0(&g_ca8a68, 4);
    i = 0;
    do {
        Func_5eccb0(g_ca8978[i], 0x10);
        i++;
    } while (i < 15);
    return true;
}

// 0x5ef610
bool Func_5ef610() {
    Func_6f45e0();
    Func_5ecd30(&gNumCarGenerators, 4);
    Func_5ecd30(&g_ca8971, 1);
    Func_5ecd30(&g_ca8970, 1);
    for (unsigned short i = 0; (int)i < gNumCarGenerators; i++) {
        unsigned short index;
        Func_5ecd30(&index, 2);
        if (index < 500)
            Func_5ecd30(&gCarGenerators[index], 0x20);
    }
    Func_5ecd30(&g_ca8a68, 4);
    for (int i = 0; i < 15; i++)
        Func_5ecd30(g_ca8978[i], 0x10);
    return true;
}

extern char g_c960e8[10][0x10]; // 0xc960e8

// 0x5ef6d0
bool Func_5ef6d0() {
    for (int i = 0; i < 10; i++)
        Func_5eccb0(g_c960e8[i], 0x10);
    return true;
}

// 0x5ef700
bool Func_5ef700() {
    for (int i = 0; i < 10; i++)
        Func_5ecd30(g_c960e8[i], 0x10);
    return true;
}

// 0x5ef730
bool CPlayerInfo::Func_5ef730() {
    CUnk_5ec2c7 s;
    int size = 0x28;
    s.Func_5edf70((CUnk_5ec2c7*)this);
    Func_5eccb0(&size, 4);
    Func_5eccb0(&s, 0x28);
    return true;
}

// 0x5ef770
bool CPlayerInfo::Func_5ef770() {
    CUnk_5ec2c7_2 s;
    int size;
    Func_5ecd30(&size, 4);
    Func_5ecd30(&s, 0x28);
    s.Func_5ee030((CUnk_5ec2c7_2*)this);
    return true;
}

float GetStatValue(unsigned short stat);          // 0x56f540
void IncrementStat(unsigned short stat, float v); // 0x572cd0
void SetStatValue(int stat, float v);             // 0x570900
bool Func_56f5c0();                               // 0x56f5c0
extern char g_c0c5a8[0x148];                      // 0xc0c5a8
extern char g_c0c228[0x37c];                      // 0xc0c228
extern char g_c0c0b8[0x80];                       // 0xc0c0b8
extern char g_c0c080[0x38];                       // 0xc0c080
extern char g_c0bef0[400];                        // 0xc0bef0
extern char g_c0b42a[0x80][0x10];                 // 0xc0b42a (byte 0 of each)

// 0x5ef7b0
bool Func_5ef7b0() {
    IncrementStat(0xb1, GetStatValue(0xb0));
    SetStatValue(0xb0, 0.0f);
    Func_5eccb0(g_c0c5a8, 0x148);
    Func_5eccb0(g_c0c228, 0x37c);
    Func_5eccb0(g_c0c0b8, 0x80);
    Func_5eccb0(gStatsC_c0bc28, 8);
    Func_56f5c0();
    Func_5eccb0(g_c0c080, 0x38);
    Func_5eccb0(g_c0bef0, 400);
    for (int i = 0; i < 0x80; i++)
        Func_5eccb0(g_c0b42a[i], 1);
    return true;
}

// 0x5ef860
bool Func_5ef860() {
    Func_5ecd30(g_c0c5a8, 0x148);
    Func_5ecd30(g_c0c228, 0x37c);
    Func_5ecd30(g_c0c0b8, 0x80);
    Func_5ecd30(gStatsC_c0bc28, 8);
    Func_5ecd30(g_c0c080, 0x38);
    Func_5ecd30(g_c0bef0, 400);
    for (int i = 0; i < 0x80; i++)
        Func_5ecd30(g_c0b42a[i], 1);
    return true;
}

extern CAcquaintance* gPedRelations_c98f80; // 0xc98f80 (one per ped type)

// 0x5ef940
bool Func_5ef940() {
    for (unsigned t = 0; t < 32; t++) {
        for (unsigned how = 0; how < 5; how++) {
            unsigned bits = gPedRelations_c98f80[t].GetAcquaintances(how);
            Func_5eccb0(&bits, 4);
        }
    }
    return true;
}

// 0x5ef990
bool Func_5ef990() {
    for (unsigned t = 0; t < 32; t++) {
        for (unsigned how = 0; how < 5; how++) {
            unsigned bits;
            Func_5ecd30(&bits, 4);
            gPedRelations_c98f80[t].SetAcquaintances(how, bits);
        }
    }
    return true;
}

extern unsigned gPreRenderCount; // 0xb12588 (count of the 8-byte records at 0xb120d8)
extern char g_b120d8[][8];       // 0xb120d8 (byte +4 saved)

// 0x5ef9e0
bool Func_5ef9e0() {
    Func_5eccb0(&gPreRenderCount, 4);
    for (unsigned i = 0; i < gPreRenderCount; i++)
        Func_5eccb0(&g_b120d8[i][4], 1);
    return true;
}

// 0x5efa20
bool Func_5efa20() {
    Func_5eccb0(&gPreRenderCount, 4); // sic: written, not read
    for (unsigned i = 0; i < gPreRenderCount; i++)
        Func_5ecd30(&g_b120d8[i][4], 1);
    return true;
}

extern unsigned g_b12018_4a2;             // 0xb12018
extern int g_b0fe98[][2];                 // 0xb0fe98
extern int gNumShopPrices_b11b58;         // 0xb11b58
extern char gShopItemFlags_b0eae8[0x230]; // 0xb0eae8

// 0x5efa60
bool Func_5efa60() {
    Func_5eccb0(&g_b12018_4a2, 4);
    for (unsigned i = 0; i < g_b12018_4a2; i++)
        Func_5eccb0(g_b0fe98[i], 8);
    Func_5eccb0(&gNumShopPrices_b11b58, 4);
    Func_5eccb0(gShopItemFlags_b0eae8, gNumShopPrices_b11b58);
    return true;
}

// 0x5efac0
bool Func_5efac0() {
    Func_5ecd30(&g_b12018_4a2, 4);
    for (unsigned i = 0; i < g_b12018_4a2; i++)
        Func_5ecd30(g_b0fe98[i], 8);
    Func_5ecd30(&gNumShopPrices_b11b58, 4);
    Func_5ecd30(gShopItemFlags_b0eae8, gNumShopPrices_b11b58);
    return true;
}

// 0x5efb30
bool Func_5efb30() {
    CUnk_5ee100 s;
    int size;
    Func_5ecd30(&size, 4);
    Func_5ecd30(&s, sizeof(s));
    s.Func_5ee220();
    return true;
}

extern int g_bf1370[14][15]; // 0xbf1370
extern int g_bf16b8[14][40]; // 0xbf16b8
extern int g_bf1f78[14][8];  // 0xbf1f78
extern int g_bf2138[14][5];  // 0xbf2138
extern char g_bf2250[0x1c];  // 0xbf2250

// 0x5efb60
bool Func_5efb60() {
    for (int s = 0; s < 14; s++) {
        for (int i = 0; i < 0x14; i++)
            Func_5eccb0((char*)g_bf2138[s] + i, 1);
        for (int i = 0; i < 8; i++)
            Func_5eccb0(&g_bf1f78[s][i], 4);
        for (int i = 0; i < 40; i++)
            Func_5eccb0(&g_bf16b8[s][i], 4);
        for (int i = 0; i < 15; i++)
            Func_5eccb0(&g_bf1370[s][i], 4);
    }
    for (int i = 0x19; i >= 0; i--)
        Func_5eccb0(&g_bf2250[i], 1);
    Func_5eccb0(&g_bf2250[0x1b], 1);
    Func_5eccb0(&g_bf2250[0x1a], 1);
    return true;
}

// 0x5efd90
bool Func_5efd90() {
    for (int s = 0; s < 14; s++) {
        for (int i = 0; i < 0x14; i++)
            Func_5ecd30((char*)g_bf2138[s] + i, 1);
        for (int i = 0; i < 8; i++)
            Func_5ecd30(&g_bf1f78[s][i], 4);
        for (int i = 0; i < 40; i++)
            Func_5ecd30(&g_bf16b8[s][i], 4);
        for (int i = 0; i < 15; i++)
            Func_5ecd30(&g_bf1370[s][i], 4);
    }
    for (int i = 0x19; i >= 0; i--)
        Func_5ecd30(&g_bf2250[i], 1);
    Func_5ecd30(&g_bf2250[0x1b], 1);
    Func_5ecd30(&g_bf2250[0x1a], 1);
    return true;
}

extern char g_ced020[5][0x1c]; // 0xced020

// 0x5effc0
bool Func_5effc0() {
    for (int i = 0; i < 5; i++)
        Func_5ecd30(g_ced020[i], 0x1c);
    return true;
}

// 0x5effe0
bool Func_5effe0() {
    for (int i = 0; i < 5; i++)
        Func_5eccb0(g_ced020[i], 0x1c);
    return true;
}

// pool members, out of line here (unreferenced instances)
template int ObjectPool<CEntryExit>::GetIndex(CEntryExit* p);
// 0x5f0000 target: ?GetIndex@?$ObjectPool@VCEntryExit@@@@QAEHPAVCEntryExit@@@Z
template int ObjectPool<CCutsceneObject>::GetIndex(CCutsceneObject* p);
// 0x5f0030 target: ?GetIndex@?$ObjectPool@VCCutsceneObject@@@@QAEHPAVCCutsceneObject@@@Z
template int ObjectPool<CEntity>::GetIndex(CEntity* p);
// 0x5f0050 target: ?GetIndex@?$ObjectPool@VCEntity@@@@QAEHPAVCEntity@@@Z
// a second 0x38-element GetIndex instance (the building and dummy ones are at 0x4048c0 / 0x404950): element type unknown, placeholder char[0x38]
template int ObjectPool<char[0x38]>::GetIndex(char (*p)[0x38]);
// 0x5f0080 target: ?GetIndex@?$ObjectPool@$$BY0DI@D@@QAEHPAY0DI@D@Z

extern ObjectPool<CEntryExit>* gEntryExits; // 0x9e22b0

// 0x5f00b0
void CUnk_5f00b0::Func_5f00b0(CPed* ped) {
    CVector* p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    m_pos[0] = p->x;
    m_pos[1] = p->y;
    m_pos[2] = p->z;
    field_c = ped->field_540;
    field_10 = ped->field_548;
    field_180 = ped->m_createdBy;
    field_181 = ped->m_currentWeaponSlot;
    field_182 = ped->m_areaCode;
    field_188 = ped->field_72d;
    field_189 = ped->field_72e;
    field_184 = -1;
    CEntryExit* e = (CEntryExit*)ped->field_78c;
    if (e) {
        CEntryExit* t = e;
        if (e->m_link)
            t = e->m_link;
        if (t->field_32)
            field_184 = e - gEntryExits->objects;
    }
    for (int i = 0; i < 13; i++)
        m_weapons[i] = ped->m_weapons[i];
}

CWeaponInfo* GetWeaponInfo_7771e0(int type, char skill); // 0x7771e0

// 0x5f0190
void CUnk_5f00b0::Func_5f0190(CPed* ped) {
    if (!ped->m_matrix) {
        ((CVector*)&ped->m_placement)->x = m_pos[0];
        ((CVector*)&ped->m_placement)->y = m_pos[1];
        ((CVector*)&ped->m_placement)->z = m_pos[2];
    } else {
        ped->m_matrix->pos.x = m_pos[0];
        ped->m_matrix->pos.y = m_pos[1];
        ped->m_matrix->pos.z = m_pos[2];
    }
    ped->field_540 = field_c;
    ped->field_548 = field_10;
    ped->m_currentWeaponSlot = field_181;
    ped->SetCharCreatedBy(field_180);
    ped->field_72d = field_188;
    ped->field_72e = field_189;
    for (int i = 0; i < 13; i++) {
        CWeapon* w = &m_weapons[i];
        if (w->type) {
            CWeaponInfo* info = GetWeaponInfo_7771e0(w->type, 1);
            if (info->model != -1) {
                RequestModel(info->model, 8);
                LoadAllRequestedModels(false);
            }
            info = GetWeaponInfo_7771e0(w->type, 1);
            if (info->model2 != -1) {
                RequestModel(info->model2, 8);
                LoadAllRequestedModels(false);
            }
            ped->GiveWeapon(w->type, w->total, 0);
            ped->m_weapons[i].inClip = w->inClip;
        }
    }
    ped->SetCurrentWeaponSlot(field_181);
    ped->m_areaCode = field_182;
    if (field_184 != -1) {
        if (gEntryExits->flags[field_184].free) {
            ped->field_78c = (void*)(intptr_t)(0);
            return;
        }
        ped->field_78c = (void*)(intptr_t)((intptr_t)&gEntryExits->objects[field_184]);
        return;
    }
    ped->field_78c = (void*)(intptr_t)(0);
}

// 0x5f0350
bool CPed::Vfunc25() {
    CUnk_5f00b0 s;
    int size;
    Func_5ecd30(&size, 4);
    Func_5ecd30(&s, sizeof(s));
    s.Func_5f0190(this);
    return true;
}

// 0x5f03f0
bool CPlayerPed::Vfunc25() {
    CUnk_5edef0 s;
    int size;
    CPed::Vfunc25();
    Func_5ecd30(&size, 4);
    Func_5ecd30(&s, sizeof(s));
    s.Func_5edf30((CPlayerData*)m_playerData);
    return true;
}

// 0x5f0470
bool CVehicle::Save() {
    CUnk_5eddd0 s;
    int size = sizeof(s);
    s.Func_5eddd0(this);
    Func_5eccb0(&size, 4);
    Func_5eccb0(&s, sizeof(s));
    return true;
}

// 0x5f04e0
bool CAutomobile::Save() {
    {
        CUnk_5eddd0 s;
        int size = sizeof(s);
        s.Func_5eddd0(this);
        Func_5eccb0(&size, 4);
        Func_5eccb0(&s, sizeof(s));
    }
    Func_5eccb0(&m_damageManager, 0x18);
    return true;
}

extern ObjectPool<CPed>* gPedPool;               // 0xc018a8
extern ObjectPool<char[0xa18]>* gVehiclePool;    // 0xc018ac
extern ObjectPool<CBuilding>* gBuildingPool;     // 0xc018b0
extern ObjectPool<CObjectPoolSlot>* gObjectPool; // 0xc018b4
extern ObjectPool<CDummy>* gDummyPool;           // 0xc018b8
int Func_565160(CPed* ped);                      // 0x565160 the ped's pool handle
int Func_5651c0(CVehicle* v);                    // 0x5651c0 the vehicle's pool handle
int Func_565220(CObject* o);                     // 0x565220 the object's pool handle
void Func_632470(CEntity* obj);                  // 0x632470 the object turned back into its dummy

// the mission vehicles without occupants
// 0x5f0570
bool Func_5f0570() {
    int count = 0;
    int size = gVehiclePool->size;
    for (int i = 0; i < size; i++) {
        if (gVehiclePool->flags[i].free)
            continue;
        CVehicle* v = (CVehicle*)&gVehiclePool->objects[i];
        if (v && v->m_nCreatedBy == 2) {
            bool occupied = false;
            for (int j = 0; j < 8 && !occupied; j++) {
                if (v->m_passengers[j])
                    occupied = true;
            }
            if (!v->m_driver && !occupied)
                count++;
        }
    }
    Func_5eccb0(&count, 4);
    for (int i = 0; i < size; i++) {
        if (gVehiclePool->flags[i].free)
            continue;
        CVehicle* v = (CVehicle*)&gVehiclePool->objects[i];
        if (v && v->m_nCreatedBy == 2) {
            bool occupied = false;
            for (int j = 0; j < 8 && !occupied; j++) {
                if (v->m_passengers[j])
                    occupied = true;
            }
            if (!v->m_driver && !occupied) {
                int handle = Func_5651c0(v);
                int model = v->m_modelIndex;
                Func_5eccb0(&handle, 4);
                Func_5eccb0(&model, 4);
                v->Save();
            }
        }
    }
    return true;
}

// the mission objects
// 0x5f06a0
bool Func_5f06a0() {
    int count = 0;
    int size = gObjectPool->size;
    for (int i = 0; i < size; i++) {
        if (!gObjectPool->flags[i].free && &gObjectPool->objects[i] && ((CObject*)&gObjectPool->objects[i])->m_objectType == 2)
            count++;
    }
    Func_5eccb0(&count, 4);
    for (int i = 0; i < size; i++) {
        if (gObjectPool->flags[i].free)
            continue;
        CObject* o = (CObject*)&gObjectPool->objects[i];
        if (o && o->m_objectType == 2) {
            int handle = Func_565220(o);
            int model = o->m_modelIndex;
            Func_5eccb0(&handle, 4);
            Func_5eccb0(&model, 4);
            o->Func_5ee310(); // inlined in the original
        }
    }
    return true;
}

// 0x5f0790
bool Func_5f0790() {
    int count = 0;
    Func_5ecd30(&count, 4);
    for (int i = 0; i < count; i++) {
        int handle, model;
        Func_5ecd30(&handle, 4);
        Func_5ecd30(&model, 4);
        int slot = handle >> 8;
        if (!gObjectPool->flags[slot].free && &gObjectPool->objects[slot])
            Func_632470(gObjectPool->flags[slot].free ? 0 : (CEntity*)&gObjectPool->objects[slot]);
        CObject* o = new (handle) CObject(model, false);
        o->Func_5ee350(); // inlined in the original
        WorldAdd(o);
    }
    return true;
}

// the peds not in a vehicle that aren't players
// 0x5f0880
bool Func_5f0880() {
    int count = 0;
    int size = gPedPool->size;
    for (int i = 0; i < size; i++) {
        if (gPedPool->flags[i].free)
            continue;
        CPed* p = &gPedPool->objects[i];
        if (p && !(p->field_46c & 0x100) && p->m_pedType == 0)
            count++;
    }
    Func_5eccb0(&count, 4);
    for (int i = 0; i < size; i++) {
        if (gPedPool->flags[i].free)
            continue;
        CPed* p = &gPedPool->objects[i];
        if (p && !(p->field_46c & 0x100) && p->m_pedType == 0) {
            int handle = Func_565160(p);
            int model = p->m_modelIndex;
            int type = p->m_pedType;
            Func_5eccb0(&handle, 4);
            Func_5eccb0(&model, 4);
            Func_5eccb0(&type, 4);
            p->Vfunc24();
        }
    }
    return true;
}

extern char gScriptSpace[];                                            // 0xac12d0
extern char gBrains[70][0x14];                                         // 0xb08648
extern int g_abf01c, g_abf018;                                         // 0xabf01c 0xabf018
extern int gScrJ_abc3a0[25][3];                                        // 0xabc3a0 building swaps: building, model, old model
extern CEntity* gObjects[20];                                          // 0xabc350 invisible entities
extern int gListB_abc260[0x14];                                        // 0xabc260
extern char gScriptRecords_abc1c0[8][0x14];                            // 0xabc1c0 model + anim file name
extern char g_abbe2b, g_abbe26;                                        // 0xabbe2b 0xabbe26
extern int gMainScriptSize_abbe40;                                     // 0xabbe40
extern int gLargestMission_abbe3c;                                     // 0xabbe3c
extern short gNumMissions_abbe38;                                      // 0xabbe38
extern short gNumExclusive;                                            // 0xabbe34
extern int gLargestExclusive_abbe30;                                   // 0xabbe30
extern CRunningScript* gActiveScripts;                                 // 0xb02d98
int GetRunningScriptIndex(CRunningScript* script);                     // 0x469da0
CRunningScript* StartNewScript_469d10(char* ip, unsigned short index); // 0x469d10
void InitScripts();                                                    // 0x46dbb0
bool SetModelAnimFile(int model, const char* name);                    // 0x47a0a0

// 0x5f0980
void Func_5f0980() {
    int size = *(int*)(gScriptSpace + 3);
    Func_5eccb0(&size, 4);
    int off = 0;
    int rest = size;
    if (size > 0xc800) {
        int n = (unsigned)(size - 0xc801) / 0xc800 + 1;
        rest = size - n * 0xc800;
        do {
            Func_5eccb0(gScriptSpace + off, 0xc800);
            off += 0xc800;
        } while (--n);
    }
    Func_5eccb0(gScriptSpace + off, rest);
    for (int i = 0; i < 70; i++)
        Func_5eccb0(gBrains[i], 0x14);
    Func_5eccb0(&g_abf01c, 4);
    Func_5eccb0(&g_abf018, 4);
    for (int i = 0; i < 25; i++) {
        int type, index;
        if (gScrJ_abc3a0[i][0] == 0) {
            type = 0;
            index = 0;
        } else {
            type = 2;
            index = (CBuilding*)gScrJ_abc3a0[i][0] - gBuildingPool->objects + 1;
        }
        Func_5eccb0(&type, 4);
        Func_5eccb0(&index, 4);
        Func_5eccb0(&gScrJ_abc3a0[i][1], 4);
        Func_5eccb0(&gScrJ_abc3a0[i][2], 4);
    }
    for (int i = 0; i < 20; i++) {
        int type, index;
        CEntity* e = gObjects[i];
        if (!e) {
            type = 0;
            index = 0;
        } else {
            switch (e->m_type) {
                case 1:
                    type = 2;
                    index = (CBuilding*)e - gBuildingPool->objects + 1;
                    break;
                case 4:
                    type = 3;
                    index = (CObjectPoolSlot*)e - gObjectPool->objects + 1;
                    break;
                case 5:
                    type = 4;
                    index = (CDummy*)e - gDummyPool->objects + 1;
                    break;
            }
        }
        Func_5eccb0(&type, 4);
        Func_5eccb0(&index, 4);
    }
    for (int i = 0; i < 0x14; i++)
        Func_5eccb0(&gListB_abc260[i], 4);
    for (int i = 0; i < 10; i++)
        Func_5eccb0(gScriptPairs_abc170[i], 8);
    for (int i = 0; i < 8; i++)
        Func_5eccb0(gScriptRecords_abc1c0[i], 0x14);
    Func_5eccb0(&g_abbe2b, 1);
    Func_5eccb0(&g_abbe26, 1);
    Func_5eccb0(&gMainScriptSize_abbe40, 4);
    Func_5eccb0(&gLargestMission_abbe3c, 4);
    Func_5eccb0(&gNumMissions_abbe38, 2);
    Func_5eccb0(&gNumExclusive, 2);
    Func_5eccb0(&gLargestExclusive_abbe30, 4);
    int count = 0;
    for (CRunningScript* s = gActiveScripts; s; s = s->next) {
        if (!s->external && s->brainType == 0xff)
            count++;
    }
    Func_5eccb0(&count, 4);
    CRunningScript* last = gActiveScripts;
    while (last->next)
        last = last->next;
    for (CRunningScript* s = last; s; s = s->prev) {
        if (!s->external && s->brainType == 0xff) {
            int index = (unsigned short)GetRunningScriptIndex(s);
            Func_5eccb0(&index, 2);
            Func_5eccb0(s, 0xe0);
            int ip = s->ip - gScriptSpace;
            Func_5eccb0(&ip, 4);
            for (int i = 0; i < 8; i++) {
                int ret = s->stack[i] ? s->stack[i] - gScriptSpace : 0;
                Func_5eccb0(&ret, 4);
            }
        }
    }
}

// 0x5f0d00
void Func_5f0d00() {
    InitScripts();
    int size;
    Func_5ecd30(&size, 4);
    int off = 0;
    if (size > 0xc800) {
        int n = (unsigned)(size - 0xc801) / 0xc800 + 1;
        size -= n * 0xc800;
        do {
            Func_5ecd30(gScriptSpace + off, 0xc800);
            off += 0xc800;
        } while (--n);
    }
    Func_5ecd30(gScriptSpace + off, size);
    for (int i = 0; i < 70; i++)
        Func_5ecd30(gBrains[i], 0x14);
    Func_5ecd30(&g_abf01c, 4);
    Func_5ecd30(&g_abf018, 4);
    for (int i = 0; i < 25; i++) {
        int type, index;
        Func_5ecd30(&type, 4);
        Func_5ecd30(&index, 4);
        Func_5ecd30(&gScrJ_abc3a0[i][1], 4);
        Func_5ecd30(&gScrJ_abc3a0[i][2], 4);
        switch (type) {
            case 0:
                gScrJ_abc3a0[i][0] = 0;
                break;
            case 1:
                index--;
                break;
            case 2:
                index--;
                gScrJ_abc3a0[i][0] = gBuildingPool->flags[index].free ? 0 : (intptr_t)&gBuildingPool->objects[index];
                break;
        }
        CEntity* b = (CEntity*)gScrJ_abc3a0[i][0];
        if (b) {
            WorldRemove(b);
            b->ReplaceModelIndex((short)gScrJ_abc3a0[i][1]);
            WorldAdd(b);
        }
    }
    for (int i = 0; i < 20; i++) {
        int type, index;
        Func_5ecd30(&type, 4);
        Func_5ecd30(&index, 4);
        switch (type) {
            case 0:
                gObjects[i] = 0;
                break;
            case 1:
                index--;
                break;
            case 2:
                index--;
                gObjects[i] = gBuildingPool->flags[index].free ? 0 : &gBuildingPool->objects[index];
                break;
            case 3:
                index--;
                gObjects[i] = gObjectPool->flags[index].free ? 0 : (CEntity*)&gObjectPool->objects[index];
                break;
            case 4:
                index--;
                gObjects[i] = gDummyPool->flags[index].free ? 0 : &gDummyPool->objects[index];
                break;
        }
        if (gObjects[i]) {
            gObjects[i]->m_flags &= ~0x80u;
            gObjects[i]->m_flags &= ~1u;
        }
    }
    for (int i = 0; i < 0x14; i++)
        Func_5ecd30(&gListB_abc260[i], 4);
    for (int i = 0; i < 10; i++)
        Func_5ecd30(gScriptPairs_abc170[i], 8);
    for (int i = 0; i < 8; i++) {
        Func_5ecd30(gScriptRecords_abc1c0[i], 0x14);
        if (*(int*)gScriptRecords_abc1c0[i] != -1)
            SetModelAnimFile(*(int*)gScriptRecords_abc1c0[i], gScriptRecords_abc1c0[i] + 4);
    }
    Func_5ecd30(&g_abbe2b, 1);
    Func_5ecd30(&g_abbe26, 1);
    int skip;
    short skip2;
    Func_5ecd30(&skip, 4);
    Func_5ecd30(&skip, 4);
    Func_5ecd30(&skip2, 2);
    Func_5ecd30(&skip2, 2);
    Func_5ecd30(&skip, 4);
    int count = 0;
    for (CRunningScript* s = gActiveScripts; s; s = s->next)
        count++;
    Func_5ecd30(&count, 4);
    for (int n = 0; n < count; n++) {
        unsigned short index;
        Func_5ecd30(&index, 2);
        CRunningScript* s = StartNewScript_469d10(0, index);
        CRunningScript* next = s->next;
        CRunningScript* prev = s->prev;
        Func_5ecd30(s, 0xe0);
        s->next = next;
        s->prev = prev;
        int off2;
        Func_5ecd30(&off2, 4);
        s->ip = gScriptSpace + off2;
        for (int i = 0; i < 8; i++) {
            Func_5ecd30(&off2, 4);
            s->stack[i] = off2 ? gScriptSpace + off2 : 0;
        }
    }
}

extern CUnk_5f1580 gBlips_c36858[175]; // 0xc36858
void InitRadar();                      // 0x5a5800

// 0x5f10f0
bool Func_5f10f0() {
    InitRadar();
    for (int i = 0; i < 175; i++) {
        Func_5ecd30(&gBlips_c36858[i], sizeof(CUnk_5f1580));
        if (gBlips_c36858[i].m_entryExit) {
            int index = (intptr_t)gBlips_c36858[i].m_entryExit - 1;
            gBlips_c36858[i].m_entryExit = gEntryExits->flags[index].free ? 0 : &gEntryExits->objects[index];
        }
    }
    return true;
}

extern ObjectPool<CIplDef>* gIplPool; // 0x95bbbc
void RequestIplAndIgnore(int slot);   // 0x405950
void Func_405990(int slot);           // 0x405990

// 0x5f1150
bool Func_5f1150() {
    int count = 0x100;
    Func_5eccb0(&count, 4);
    for (int i = 1; i < 0x100; i++) {
        char on;
        CIplDef* d = gIplPool->flags[i].free ? 0 : &gIplPool->objects[i];
        if (d && d->field_2d && d->field_2f)
            on = 1;
        else
            on = 0;
        Func_5eccb0(&on, 1);
    }
    return true;
}

// 0x5f11d0
bool Func_5f11d0() {
    int count;
    Func_5ecd30(&count, 4);
    for (int i = 1; i < 0x100; i++) {
        CIplDef* d = gIplPool->flags[i].free ? 0 : &gIplPool->objects[i];
        char on;
        Func_5ecd30(&on, 1);
        if (d) {
            if (on)
                RequestIplAndIgnore(i);
            else if (d->field_2d && d->field_2f)
                Func_405990(i);
        }
    }
    return true;
}

// 0x5f1250
bool Func_5f1250() {
    CUnk_5ee100 s;
    int size = sizeof(s);
    s.Func_5ee100();
    Func_5eccb0(&size, 4);
    Func_5eccb0(&s, sizeof(s));
    return true;
}

extern int gUSJCount;                        // 0xb120cc
extern ObjectPool<char[0x44]>* gPool_b120b8; // 0xb120b8 256 records of 0x44 bytes

// 0x5f1290
bool Func_5f1290() {
    Func_5eccb0(&gUSJCount, 4);
    for (int i = 0; i < 0x100; i++) {
        if (!gPool_b120b8->flags[i].free)
            Func_5eccb0(gPool_b120b8->objects[i], 0x44);
    }
    return true;
}

extern int g_9e22a0;                         // 0x9e22a0
extern CEntryExit* gEntryExitStack_9e2200[]; // 0x9e2200

// 0x5f12e0
bool Func_5f12e0() {
    Func_5ecd30(&g_9e22a0, 4);
    for (int i = 0; i < g_9e22a0; i++) {
        short index;
        Func_5ecd30(&index, 2);
        gEntryExitStack_9e2200[i] = gEntryExits->flags[index].free ? 0 : &gEntryExits->objects[index];
    }
    short index;
    Func_5ecd30(&index, 2);
    while (index != -1) {
        CEntryExit* e = gEntryExits->flags[index].free ? 0 : &gEntryExits->objects[index];
        short a, link;
        Func_5ecd30(&a, 2);
        Func_5ecd30(&link, 2);
        if (e) {
            e->field_30 = a;
            if (link == -1)
                e->m_link = 0;
            else
                e->m_link = gEntryExits->flags[link].free ? 0 : &gEntryExits->objects[link];
        }
        Func_5ecd30(&index, 2);
    }
    return true;
}

template bool ObjectPool<CEntryExit>::IsValidPtr(CEntryExit* p);
// 0x5f1410 target: ?IsValidPtr@?$ObjectPool@VCEntryExit@@@@QAE_NPAVCEntryExit@@@Z

// 0x5f1450
bool CPed::Vfunc24() {
    CUnk_5f00b0 s;
    int size = sizeof(s);
    s.Func_5f00b0(this);
    Func_5eccb0(&size, 4);
    Func_5eccb0(&s, sizeof(s));
    return true;
}

// 0x5f1500
bool CPlayerPed::Vfunc24() {
    CUnk_5edef0 s;
    int size = sizeof(s);
    s.Func_5edef0((CPlayerData*)m_playerData);
    CPed::Vfunc24();
    Func_5eccb0(&size, 4);
    Func_5eccb0(&s, sizeof(s));
    return true;
}

// 0x5f1580
bool Func_5f1580() {
    for (int i = 0; i < 175; i++) {
        CUnk_5f1580* b = &gBlips_c36858[i];
        CEntryExit* e = b->m_entryExit;
        CEntryExit* saved = 0;
        if (e) {
            int index = e - gEntryExits->objects;
            if (index >= 0 && index < gEntryExits->size && !gEntryExits->flags[index].free) {
                b->m_entryExit = (CEntryExit*)(index + 1);
                saved = e;
            }
        }
        unsigned char type = (b->m_type >> 2) & 0xf;
        bool cleared = false;
        if (type != 4 && type != 5 && (b->m_flags & 2)) {
            b->m_flags &= ~2;
            cleared = true;
        }
        Func_5eccb0(b, sizeof(CUnk_5f1580));
        if (saved)
            b->m_entryExit = saved;
        if (cleared)
            b->m_flags |= 2;
    }
    return true;
}

// 0x5f1630
bool Func_5f1630() {
    int count;
    Func_5ecd30(&count, 4);
    for (int i = 0; i < count; i++)
        Func_5ecd30(gPool_b120b8->New(), 0x44);
    gUSJCount = count;
    return true;
}

// 0x5f16e0
bool Func_5f16e0() {
    Func_5eccb0(&g_9e22a0, 4);
    for (int i = 0; i < g_9e22a0; i++) {
        int index = (unsigned short)(gEntryExitStack_9e2200[i] - gEntryExits->objects);
        Func_5eccb0(&index, 2);
    }
    for (unsigned i = 0; i < 400; i++) {
        if (gEntryExits->flags[i].free)
            continue;
        CEntryExit* e = &gEntryExits->objects[i];
        if (!e)
            continue;
        int index = (unsigned short)i;
        int link;
        if (!e->m_link) {
            link = -1;
        } else {
            link = e->m_link - gEntryExits->objects;
            if (link < 0 || link >= gEntryExits->size || gEntryExits->flags[link].free)
                link = -1;
            else
                link &= 0xffff;
        }
        Func_5eccb0(&index, 2);
        Func_5eccb0(&e->field_30, 2);
        Func_5eccb0(&link, 2);
    }
    int end = -1;
    Func_5eccb0(&end, 2);
    return true;
}
