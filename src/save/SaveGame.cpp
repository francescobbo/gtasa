// Boundary: unproven: objmap low confidence. Named by content: the game save slots and save structures. Probes from 0x5eee30 on (bool tests on ped, path and garage objects) are not proven to belong to the save.
#include "Placeable.h"
#include "Pad.h"
#include "CarCounts.h"
#include "BuildingSwaps.h"
#include "StoredCar.h"
#include "GangInfo.h"
#include "TagManager.h"
#include "DataGlobals.h"
#include "Vector.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "Pool.h"
#include "AERadioData.h"
#include "ModelAnimEntry.h"
#include "StuntJump.h"
#include "IplPool.h"
#include <new>
#include <stdlib.h>
#include "AnimGroupSlotWrapper.h"
#include "SetPiece.h"
#include "ScriptConnectLodsObject.h"
#include "SimpleVariablesSaveStructure.h"
#include "PcSave.h"
#include "ObjectSaveStructure.h"
#include "PlayerPedDataSaveStructure.h"
#include "SaveGarage.h"
#include "FileRecords32.h"
#include "FileRecords32Save.h" // GTA_PORT: the file32 records (port/posix/game/save32.cpp)
#include "Object.h"
#include "Automobile.h"
#include "PlayerPed.h"
#include "PlayerData.h"
#include "Wanted.h"
#include "Garage.h"
#include "Pickup.h"
#include "EntryExit.h"
#include "StreamingInfo_407.h"
#include "Bike.h"
#include "Bmx.h"
#include "Boat.h"
#include "MonsterTruck.h"
#include "QuadBike.h"
#include "Trailer.h"
#include "Heli.h"
#include "Plane.h"
#include "Train.h"
#include "Matrix.h"
#include "ObjectPoolSlot.h"
#include "Building.h"
#include "Dummy.h"
#include "RunningScript.h"
#include "IplDef.h"
#include "RadarTrace.h"
#include "GangWarsSaveStructure.h"
#include "PlayerInfo.h"
#include "PlayerInfoSaveStructure.h"
#include "VehicleModelInfo.h"
#include "PathFind.h"
#include "Text.h"
#include "Pad.h"
#include "Acquaintance.h"
#include "CarGenerator.h"
#include "Weapon.h"
#include "BaseModelInfo.h"
#include "VehicleSaveStructure.h"
#include "PedSaveStructure.h"
#include "Timer.h"
#include "Zone.h"
#include "Brains.h"
#include "ZoneInfo.h"
#include "DataGlobalsC.h"
#include "C3dMarker.h"
#include "SpecialPlateHandler.h"
#include "Pools.h"
#include "Camera.h"
#include "StatDisplayEntry.h"
#include "MenuMgr.h"
extern char gCheatActive[0x5c]; // 0x9e0c58
extern char g_abbe21[6]; // 0xabbe21
extern int gScrMisc_abf01c; // 0xabf01c
C_PcSave gPcSave; // 0xca3da0
unsigned short gNumLevelZones_c2eb08; // 0xc2eb08
extern unsigned char g_ca8971; // 0xca8971
extern unsigned char gGeneratorsForced; // 0xca8970

// Unit 0x5ec2c7-0x5f1820 (0x5ead60-0x5ec2c7 is libjpeg: third_party/jpeg-6b) (split from Collision/BoxOwner.cpp; start: medium objmap boundary).
bool Func_5eccb0(void* data, int size); // 0x5eccb0
bool Func_5ecd30(void* data, int size); // 0x5ecd30

// 0x5ec2f0
void CAnimGroupSlotWrapper::Func_5ec2f0(int a0) { field_0 = a0; }

// 0x5ec300
CAnimGroupSlotWrapper* CAnimGroupSlotWrapper::Func_5ec300() { return this; }

// 0x5ec940
char* SaveSlotName(int a0) { return gSaveSlotNames[a0]; }

// 0x5edf70
void CPlayerInfoSaveStructure::Construct(CPlayerInfo* p0) {
    m_nMoney = p0->m_nMoney;
    m_nCarDensityForCurrentZone = p0->m_nCarDensityForCurrentZone;
    m_nPlayerState = p0->m_nPlayerState;
    m_fRoadDensityAroundPlayer = p0->m_fRoadDensityAroundPlayer;
    m_nDisplayMoney = p0->m_nDisplayMoney;
    m_nNumHoursDidntEat = p0->m_nNumHoursDidntEat;
    m_nCollectablesPickedUp = p0->m_nCollectablesPickedUp;
    m_nTotalNumCollectables = p0->m_nTotalNumCollectables;
    m_bDoesNotGetTired = p0->m_bDoesNotGetTired;
    m_bFastReload = p0->m_bFastReload;
    m_bFireProof = p0->m_bFireProof;
    m_nMaxHealth = p0->m_nMaxHealth;
    m_nMaxArmour = p0->m_nMaxArmour;
    m_bGetOutOfJailFree = p0->m_bGetOutOfJailFree;
    m_bFreeHealthCare = p0->m_bFreeHealthCare;
    m_bCanDoDriveBy = p0->m_bCanDoDriveBy;
    m_nBustedAudioStatus = p0->m_nBustedAudioStatus;
    m_nLastBustMessageNumber = p0->m_nLastBustMessageNumber;
}

// 0x5ee030
void CPlayerInfoSaveStructure::Extract(CPlayerInfo* p0) {
    p0->m_nMoney = m_nMoney;
    p0->m_nCarDensityForCurrentZone = m_nCarDensityForCurrentZone;
    p0->m_nPlayerState = m_nPlayerState;
    p0->m_nCarDensityForCurrentZone = m_nCarDensityForCurrentZone; // sic: stored twice
    p0->m_fRoadDensityAroundPlayer = m_fRoadDensityAroundPlayer;
    p0->m_nDisplayMoney = m_nDisplayMoney;
    p0->m_nNumHoursDidntEat = m_nNumHoursDidntEat;
    p0->m_nCollectablesPickedUp = m_nCollectablesPickedUp;
    p0->m_nTotalNumCollectables = m_nTotalNumCollectables;
    p0->m_bDoesNotGetTired = m_bDoesNotGetTired;
    p0->m_bFastReload = m_bFastReload;
    p0->m_bFireProof = m_bFireProof;
    p0->m_nMaxHealth = m_nMaxHealth;
    p0->m_nMaxArmour = m_nMaxArmour;
    p0->m_bGetOutOfJailFree = m_bGetOutOfJailFree;
    p0->m_bFreeHealthCare = m_bFreeHealthCare;
    p0->m_bCanDoDriveBy = m_bCanDoDriveBy;
    p0->m_nBustedAudioStatus = m_nBustedAudioStatus;
    p0->m_nLastBustMessageNumber = m_nLastBustMessageNumber;
}

// 0x5ef8e0
bool Func_5ef8e0() {
    Func_5eccb0(&g_b0d05c, 4);
    Func_5eccb0(g_b0d068, 6720);
    return true;
}

// 0x5ef910
bool Func_5ef910() {
    Func_5ecd30(&g_b0d05c, 4);
    Func_5ecd30(g_b0d068, 6720);
    return true;
}

// 0x5f1800
void* CVehicleModelInfo::GetDirtMaterial(int a0) { return m_apDirtMaterials[a0]; }

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
float g_943fa4 = 0.0004f; // 0x943fa4
// 0x89b860 target: ??__Eg_c5d10c@@YAXXZ
float g_c5d10c = g_943fa4 * 10.0; // 0xc5d10c
float g_943fb8 = 0.0004f; // 0x943fb8
// 0x89b880 target: ??__Eg_c8fb2c@@YAXXZ
float g_c8fb2c = g_943fb8 * 10.0; // 0xc8fb2c
float g_943fcc = 0.0004f; // 0x943fcc
// 0x89b8a0 target: ??__Eg_c8fb30@@YAXXZ
float g_c8fb30 = g_943fcc * 10.0; // 0xc8fb30

// ---- save game (0x5ec310-): the work buffer, the block loop and the per-block save / load

unsigned GetUppercaseKey(const char* str);          // 0x54d060
FILE* FileOpen(const char* name, const char* mode); // 0x5488a0
int FileRead(FILE* f, void* buf, int size);         // 0x5488f0
int FileWrite(FILE* f, const void* buf, int size);  // 0x548910
int FileClose(FILE* f);                             // 0x548970
int FileGetSize(FILE* f);                           // 0x548980
int FileError(FILE* stream);                        // 0x548a00
void* operator_new_852ef2(unsigned size);                  // 0x852ef2
extern char gSaveFilePrefix[260];                      // 0xca3c98: "<user files dir>\\GTASAsf"

// the save work buffer (names from behaviour)
unsigned char* gSaveBuffer; // 0xca3c80 0xc801 bytes
extern unsigned gSaveBufferPos; // 0xca3c84
FILE* gSaveFile; // 0xca3c88
extern unsigned gSaveFilePos; // 0xca3c8c bytes of the file done
extern unsigned gSaveFileSize; // 0xca3c90
unsigned gSaveBufferFill = 51200; // 0x946384 bytes in the buffer when loading
extern bool gSaveFailed; // 0xca3c76
extern bool gSaveLoading; // 0xca3c77
unsigned gSaveChecksum; // 0xca2d5c
char gSaveLoadPath[104]; // 0xca2d60
char gSaveLoadName[100]; // 0xca2cf8
extern char gSavePath[256]; // 0xca3b50
char gSaveLastPath[264]; // 0xca2dc8
char gSaveBlockTag[8] = "BLOCK"; // 0x94637c "BLOCK"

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
        gPcSave.error = 4;
        return false;
    }
    gSaveFileSize = FileGetSize(gSaveFile);
    gSaveFilePos = 0;
    gSaveBufferFill = 0xc800;
    gSaveBufferPos = 0xc800;
    if (!gSaveBuffer)
        gSaveBuffer = (unsigned char*)operator_new_852ef2(0xc801);
    return true;
}

// opens the save file for writing
// 0x5ec7e0
bool Func_5ec7e0() {
    gSaveFile = FileOpen(gSavePath, "wb");
    if (!gSaveFile) {
        gPcSave.error = 4;
        return false;
    }
    gSaveFilePos = 0;
    gSaveBufferPos = 0;
    if (!gSaveBuffer)
        gSaveBuffer = (unsigned char*)operator_new_852ef2(0xc801);
    return true;
}

// 0x5ec840
bool Func_5ec840(bool unused) {
    if (gSaveBuffer) {
        delete[] gSaveBuffer;
        gSaveBuffer = 0;
    }
    return FileClose(gSaveFile) == 0 ? true : false;
}

// the save file name of a slot ('?' blanked)
// 0x5ec890
void Func_5ec890(int slot) {
    char path[260];
    path[0] = 0;
    sprintf(path, "%s%i", gSaveFilePrefix, slot + 1);
    if (strlen(path) >= 0x101)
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
            memcpy(gSaveBuffer + gSaveBufferPos, &gSaveChecksum, sizeof(gSaveChecksum));
            gSaveBufferPos += 4;
        }
        unsigned written = FileWrite(gSaveFile, gSaveBuffer, gSaveBufferPos);
        if (FileError(gSaveFile) || written != gSaveBufferPos) {
            gPcSave.error = 11;
            if (gSaveBuffer) {
                delete[] gSaveBuffer;
                gSaveBuffer = 0;
            }
            if (FileClose(gSaveFile))
                gPcSave.error = 6;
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
        if (n == 0)
            return false;
    } else {
        n = 0xc800;
    }
    if (n != ((n + 3) & ~3u))
        return false;
    unsigned got = FileRead(gSaveFile, gSaveBuffer, n);
    int err = FileError(gSaveFile);
    if (err == 0 && got == n) {
        gSaveFilePos += n;
        gSaveBufferFill = n;
        gSaveBufferPos = err;
        return true;
    }
    gPcSave.error = 5;
    if (!Func_5ec840(true))
        gPcSave.error = 6;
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
    if (gSaveBufferFill > 3 && gPcSave.error == 0) {
        unsigned char* end = gSaveBuffer + gSaveBufferFill;
        unsigned stored;
        memcpy(&stored, end - 4, sizeof(stored));
        ok = sum - (end[-4] + end[-3] + end[-2] + end[-1]) == stored;
    }
    if (gSaveBuffer) {
        delete[] gSaveBuffer;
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

void DeleteAllRwObjects_409450(); // 0x409450
// 0x5ecdb0
bool LoadSlot(int slot) {
    char path[260];
    gPcSave.GenerateGameFilename(slot, path);
    if (Func_5ecb70(slot, path)) {
        DeleteAllRwObjects_409450();
        return true;
    }
    gPcSave.error = 7;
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
void Func_5eeff0();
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
void UpdatePads_552df0();          // 0x552df0 (a wrapper of 0x552d70: the original calls the wrapper here)
void Func_636c70();                // 0x636c70
extern CPlayerInfo gPlayerInfos[2];    // 0xc100d0
extern unsigned char gPlayerIndex; // 0xc100bc

// the save: "BLOCK" + each block, padded to 0x317fc bytes, then the checksum
// 0x5ece00
bool Func_5ece00(int) { // the argument is not read (the caller pushes a 0)
    CSimpleVariablesSaveStructure vars;
    gSaveFailed = false;
    if (!Func_5ec7e0())
        return false;
    gSaveChecksum = 0;
    for (int block = 0; block < 28; block++) {
        if (!Func_5eccb0(gSaveBlockTag, 5))
            goto fail;
        switch (block) {
            case 0:
                vars.Construct();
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
            case 15: gPlayerInfos[gPlayerIndex].Func_5ef730(); break;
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
                delete[] gSaveBuffer;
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
                delete[] gSaveBuffer;
                gSaveBuffer = 0;
            }
            FileClose(gSaveFile);
            return false;
        }
    }
    if (Func_5ec990(true)) {
        if (gSaveBuffer) {
            delete[] gSaveBuffer;
            gSaveBuffer = 0;
        }
        int r = FileClose(gSaveFile);
        strncpy(gSaveLastPath, gSavePath, 0x103);
        if (r == 0) {
            UpdatePads_552df0();
            return true;
        }
        return false;
    }
fail:
    if (gSaveBuffer) {
        delete[] gSaveBuffer;
        gSaveBuffer = 0;
    }
    FileClose(gSaveFile);
    return false;
}

// the load; *versionMismatch set (and the state restored) when the version differs
// 0x5ed1d0
bool Func_5ed1d0(bool* versionMismatch) {
    CSimpleVariablesSaveStructure loaded;
    CSimpleVariablesSaveStructure current;
    char tag[8];
    int version;
    *versionMismatch = false;
    int block = 0;
    gSaveFailed = false;
    gSaveChecksum = 0;
    Func_43a850();
    gSaveFile = FileOpen(gSaveLoadPath, "rb");
    if (!gSaveFile) {
        gPcSave.error = 4;
        return false;
    }
    gSaveFileSize = FileGetSize(gSaveFile);
    gSaveFilePos = 0;
    gSaveBufferFill = 0xc800;
    gSaveBufferPos = 0xc800;
    if (!gSaveBuffer)
        gSaveBuffer = (unsigned char*)operator_new_852ef2(0xc801);
    gSaveLoading = true;
    for (;;) {
        if (!Func_5ecd30(tag, 5)) {
            if (gSaveBuffer) {
                delete[] gSaveBuffer;
                gSaveBuffer = 0;
            }
            FileClose(gSaveFile);
            return false;
        }
        if (strncmp(tag, gSaveBlockTag, 5) != 0) {
            if (block > 0)
                Func_5ec310(block - 1, 2);
            if (block == 1)
                current.Extract(&version);
            goto close;
        }
        switch (block) {
            case 0:
                current.Construct();
                gSaveFailed = !Func_5ecd30(&loaded, sizeof(loaded));
                if (gSaveFailed)
                    goto failed;
                loaded.Extract(&version);
                if (version != Func_5ec960()) {
                    current.Extract(&version);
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
            case 15: gPlayerInfos[gPlayerIndex].Func_5ef770(); break;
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
                delete[] gSaveBuffer;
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
        delete[] gSaveBuffer;
        gSaveBuffer = 0;
    }
    if (FileClose(gSaveFile))
        return false;
    Func_636c70();
    return true;
}

char gStatsC[8]; // 0xc0bc28 (a mission pack name, or empty)
extern unsigned char g_bffbe0;                   // 0xbffbe0
extern CText gText;                              // 0x949960
void GxtStrcpy(const char* src, char* dst);      // 0x735c40: ASCII to GXT
void GxtCopy(char* out, const char* in); // 0x6cd2e0 GXT string copy
int GxtStrlen_735ce0(const char* s);             // 0x735ce0
int g_bffbdc; // 0xbffbdc
extern int g_bfd4d0;                             // 0xbfd4d0
extern int gClockLastTick;                             // 0xbfd4cc
extern unsigned char gClockMonth;                // 0xbfd4c9
extern unsigned char gClockDay;                  // 0xbfd4c8
extern unsigned char gClockHours;                // 0xbfd4c7
extern unsigned char gClockMinutes;              // 0xbfd4c6
extern unsigned char gClockDayOfWeek;            // 0xbfd4c3
unsigned char g_bfd4c2; // 0xbfd4c2
char g_bfd4bf; // 0xbfd4bf
char g_bfd4be; // 0xbfd4be
unsigned char g_bfd4bd; // 0xbfd4bd
char g_bfd4bc; // 0xbfd4bc
extern char gCheated;                            // 0x9e0cb4
extern float gTimeScale;                         // 0xc0fd58
extern float gTimeStep;                           // 0xc0fd50
extern float gTimeStep_c0fd4c;                   // 0xc0fd4c
extern short g_d0d068;                           // 0xd0d068
extern float gInterp;                            // 0xd0d05c
extern int gWeatherCycleIndex;                   // 0xd0d060
extern float g_d0d074;                           // 0xd0d074
extern char g_c007a2;                            // 0xc007a2
int g_c0d05c; // 0xc0d05c
extern int g_c0f694;                             // 0xc0f694
extern float g_c0d054;                           // 0xc0d054
int g_c0d058; // 0xc0d058
extern int gWaterFile_cbef30;                    // 0xcbef30
char g_bffc14; // 0xbffc14
char g_bffc15; // 0xbffc15
extern int gMaxChaos;                            // 0x940884
extern char gFlag_bffed9;                        // 0xbffed9
extern char gFlag_bffeda;                        // 0xbffeda
extern char gFlag_bffed8;                        // 0xbffed8
char gJackHelpShown_661; // 0xc98f99
extern void (*gCheatFuncs_9142d8[0x5c])(); // 0x9142d8 the cheat functions: [91] (0x914444) is called instead of toggling
                                           // 0x9e0cb3 when set, [90] (0x914440) likewise for 0x9e0cb2

// 0x5ed5f0
void CSimpleVariablesSaveStructure::Construct() {
    const char* key;
    if (gStatsC[0])
        key = gStatsC;
    else if (g_bffbe0)
        key = "MPACKID";
    else
        key = "ITBEG";
    char* name = gText.Get(key);
    char dots[5];
    char gxtDots[8]; // the copy is 5 bytes (with the NUL): 4 overran the frame onto the saved ebp
    memcpy(dots, "...'", 5);
    GxtStrcpy(dots, gxtDots);
    gxtDots[3] = 0;
    GxtCopy(m_szSaveName, name);
    int len = GxtStrlen_735ce0(m_szSaveName);
    m_szSaveName[len] = 0;
    if (len > 0x16)
        GxtCopy(m_szSaveName + 0x12, gxtDots);
    m_szSaveName[0x17] = 0;
    m_nVersionId = Func_5ec960();
    field_68 = g_bffbe0;
    field_6c = g_bffbdc;
    field_70 = gCamera.field_974.pos.x;
    field_74 = gCamera.field_974.pos.y;
    field_78 = gCamera.field_974.pos.z;
    field_7c = g_bfd4d0;
    m_nLastClockTick = gClockLastTick;
    m_nGameMonth = gClockMonth;
    m_nGameDays = gClockDay;
    m_nGameHours = gClockHours;
    m_nGameMinutes = gClockMinutes;
    m_nGameDayOfWeek = gClockDayOfWeek;
    field_89 = g_bfd4c2;
    field_8a = g_bfd4bf;
    field_8b = g_bfd4be;
    field_8c = g_bfd4bd;
    field_8d = g_bfd4bc;
    m_nPadMode = CPad::GetPad(0)->Mode;
    field_90 = gCheated != 0;
    m_nTimeInMilliseconds = gTimeMs;
    m_fTimeScale = gTimeScale;
    field_9c = gTimeStep;
    field_a0 = gTimeStep_c0fd4c;
    m_nFrameCounter = gFrameCounter;
    field_a8 = gOldWeather;
    field_aa = gNewWeather;
    field_ac = g_d0d068;
    field_b0 = gInterp;
    field_b4 = gWeatherCycleIndex;
    field_b8 = g_d0d074;
    field_bc = gCamera.m_nCarZoom;
    field_c0 = gCamera.field_c8;
    field_11c = gB_93ea11;
    field_c4 = gCurrArea;
    field_c8 = g_c007a2 != 0;
    field_cc = g_c0d05c;
    field_d0 = g_c0f694 != 0;
    field_d4 = g_c0d054;
    field_d8 = g_c0d058;
    field_dc = gWaterFile_cbef30;
    field_e0 = g_bffc14;
    field_e1 = g_bffc15;
    field_e4 = g_940880;
    field_e8 = gMaxChaos;
    field_ed = gFlag_bffed9;
    field_ec = gFlag_bffeda;
    field_ee = gFlag_bffed8;
    GetLocalTime(&m_systemTime);
    field_130 = gMenu.m_nTargetBlipIndex;
    field_134 = gJackHelpShown_661;
    field_135 = gCheatActive[91] != 0;
    field_136 = gCheatActive[90] != 0;
}

// 0x5ed920
void CSimpleVariablesSaveStructure::Extract(int* version) {
    *version = m_nVersionId;
    g_bffbe0 = field_68;
    g_bffbdc = field_6c;
    gCamera.field_974.SetTranslate(field_70, field_74, field_78);
    g_bfd4d0 = field_7c;
    gClockLastTick = m_nLastClockTick;
    gClockMonth = m_nGameMonth;
    gClockDay = m_nGameDays;
    gClockHours = m_nGameHours;
    gClockMinutes = m_nGameMinutes;
    gClockDayOfWeek = m_nGameDayOfWeek;
    g_bfd4c2 = field_89;
    g_bfd4bf = field_8a;
    g_bfd4be = field_8b;
    g_bfd4bd = field_8c;
    g_bfd4bc = field_8d != 0;
    CPad::GetPad(0)->Mode = m_nPadMode;
    gCheated = field_90;
    gTimeMs = m_nTimeInMilliseconds;
    if (m_nTimeInMilliseconds > 4140000000u) {
        gClockLastTick = 1;
        gTimeMs = 1;
    }
    gTimeScale = m_fTimeScale;
    gTimeStep = field_9c;
    gTimeStep_c0fd4c = field_a0;
    gFrameCounter = m_nFrameCounter;
    gOldWeather = field_a8;
    gNewWeather = field_aa;
    g_d0d068 = field_ac;
    gInterp = field_b0;
    gWeatherCycleIndex = field_b4;
    g_d0d074 = field_b8;
    gCamera.m_nCarZoom = field_bc;
    gCamera.field_c8 = field_c0;
    gB_93ea11 = field_11c;
    gCurrArea = field_c4;
    g_c007a2 = field_c8;
    g_c0d05c = field_cc;
    g_c0f694 = field_d0;
    g_c0d054 = field_d4;
    g_c0d058 = field_d8;
    gWaterFile_cbef30 = field_dc;
    g_bffc14 = field_e0;
    g_bffc15 = field_e1;
    g_940880 = field_e4;
    gMaxChaos = field_e8;
    gFlag_bffed9 = field_ed;
    gFlag_bffeda = field_ec;
    gFlag_bffed8 = field_ee;
    gMenu.m_nTargetBlipIndex = field_130;
    gJackHelpShown_661 = field_134;
    if (field_135) {
        if (gCheatFuncs_9142d8[91])
            gCheatFuncs_9142d8[91]();
        else
            gCheatActive[91] = !gCheatActive[91];
    }
    if (field_136) {
        if (gCheatFuncs_9142d8[90]) {
            gCheatFuncs_9142d8[90]();
            return;
        }
        gCheatActive[90] = !gCheatActive[90];
    }
}

// 0x5edc00
void CObjectSaveStructure::Construct(CObject* o) {
    m_matrix.Compress(o->m_matrix);
    m_nBonusValue = o->m_pickupAmmo;
    m_nCostValue = o->m_wCostValue;
    m_nRemovalTime = o->m_removalTime;
    field_24 = 0;
    m_nEntityFlags = o->m_flags;
    m_nObjectFlags = o->m_objectFlags;
    m_nObjectType = o->m_objectType;
    m_nColDamageEffect = o->m_damageEffect;
    m_nPhysicalFlags = 0;
    m_nSpecialColResponseCase = o->m_nSpecialColResponseCase;
    if (o->m_physicalFlags & 4)
        m_nPhysicalFlags = 1;
    if (o->m_physicalFlags & 0x2000)
        m_nPhysicalFlags |= 2;
    if (o->m_physicalFlags & 0x40000)
        m_nPhysicalFlags |= 4;
    if (o->m_physicalFlags & 0x80000)
        m_nPhysicalFlags |= 8;
    if (o->m_physicalFlags & 0x100000)
        m_nPhysicalFlags |= 0x10;
    if (o->m_physicalFlags & 0x200000)
        m_nPhysicalFlags |= 0x20;
    if (o->m_physicalFlags & 0x800000)
        m_nPhysicalFlags |= 0x40;
}

// 0x5edcd0
void CObjectSaveStructure::Extract(CObject* o) {
    m_matrix.Decompress(o->m_matrix);
    o->m_pickupAmmo = m_nBonusValue;
    o->m_wCostValue = m_nCostValue;
    o->m_removalTime = m_nRemovalTime;
    o->m_flags = m_nEntityFlags;
    o->m_objectFlags = m_nObjectFlags;
    o->m_objectType = m_nObjectType;
    o->m_damageEffect = m_nColDamageEffect;
    o->m_nSpecialColResponseCase = m_nSpecialColResponseCase;
    if (m_nPhysicalFlags & 1) o->m_physicalFlags |= 4;
    else o->m_physicalFlags &= ~4u;
    if (m_nPhysicalFlags & 2) o->m_physicalFlags |= 0x2000;
    else o->m_physicalFlags &= ~0x2000u;
    if (m_nPhysicalFlags & 4) o->m_physicalFlags |= 0x40000;
    else o->m_physicalFlags &= ~0x40000u;
    if (m_nPhysicalFlags & 8) o->m_physicalFlags |= 0x80000;
    else o->m_physicalFlags &= ~0x80000u;
    if (m_nPhysicalFlags & 0x10) o->m_physicalFlags |= 0x100000;
    else o->m_physicalFlags &= ~0x100000u;
    if (m_nPhysicalFlags & 0x20) o->m_physicalFlags |= 0x200000;
    else o->m_physicalFlags &= ~0x200000u;
    if (m_nPhysicalFlags & 0x40) {
        o->m_physicalFlags |= 0x800000;
        return;
    }
    o->m_physicalFlags &= ~0x800000u;
}

// 0x5eddd0
void CVehicleSaveStructure::Construct(CVehicle* v) {
    m_matrix = *v->m_matrix;
    m_nPrimaryColor = v->m_nPrimaryColor;
    m_nSecondaryColor = v->m_nSecondaryColor;
    m_nTertiaryColor = v->m_nTertiaryColor;
    m_nQuaternaryColor = v->m_nQuaternaryColor;
    m_nAlarmState = v->m_nAlarmState;
    m_nMaxPassengers = v->m_nMaxPassengers;
    field_54 = v->m_steerAngle;
    field_58 = v->m_gasPedal;
    field_5c = v->m_brakePedal;
    m_nVehicleUpperFlags = v->m_nVehicleUpperFlags;
    m_nVehicleLowerFlags = v->m_nVehicleLowerFlags;
}

// 0x5ede60
void CVehicleSaveStructure::Extract(CVehicle* v) {
    v->SetMatrix_560620(&m_matrix);
    v->m_nPrimaryColor = m_nPrimaryColor;
    v->m_nSecondaryColor = m_nSecondaryColor;
    v->m_nTertiaryColor = m_nTertiaryColor;
    v->m_nQuaternaryColor = m_nQuaternaryColor;
    v->m_nAlarmState = m_nAlarmState;
    v->m_nMaxPassengers = m_nMaxPassengers;
    v->m_steerAngle = field_54;
    v->m_gasPedal = field_58;
    v->m_brakePedal = field_5c;
    v->m_nVehicleUpperFlags = m_nVehicleUpperFlags;
    v->m_nVehicleLowerFlags = m_nVehicleLowerFlags;
}

// 0x5edef0
void CPlayerPedDataSaveStructure::Construct(CPlayerData* d) {
    field_0 = d->m_wanted->m_ChaosLevel;
    field_4 = (unsigned char)d->m_wanted->m_WantedLevel;
    m_clothes = *d->m_clothes;
    field_80 = d->field_20;
}

// 0x5edf30
void CPlayerPedDataSaveStructure::Extract(CPlayerData* d) {
    d->m_wanted->m_ChaosLevel = field_0;
    d->m_wanted->m_WantedLevel = field_4;
    *d->m_clothes = m_clothes;
    d->field_20 = field_80;
}

extern int g_9e2604; // 0x9e2604
extern unsigned g_9e2600; // 0x9e2600 (unsigned: the timer is unsigned in GangWars.cpp)
extern unsigned char* g_9e262c;                                                            // 0x9e262c a zone info (0x11 bytes each at 0xc2eff8) or 0
extern CZone* gGangZone;                                                                    // 0x9e2628 a navigation zone (0x20 bytes each at 0xc309a0) or 0
extern CVector gOffensiveStartPos; // 0x9e2648 (GangWars.cpp)
extern int gGangIndex; // 0x9e2624
extern int g_9e25f0; // 0x9e25f0
extern int gGangWaveBase; // 0x9e25f8
extern unsigned gGangZoneLastSeen; // 0x9e25f4 (unsigned, as in GangWars.cpp)
extern int g_9e25ec; // 0x9e25ec
extern float g_9e25e8;                                                                     // 0x9e25e8
extern CVector gAttackPos_9e2654;                                                          // 0x9e2654 the gang war attack target (x, y, z)
extern int g_9e25e4;                                                                     // 0x9e25e4
extern int gGangBlip;                                                                       // 0x9e2638
extern float g_9e263c;                                                                     // 0x9e263c
extern float g_9e2620;                                                                     // 0x9e2620

// 0x5ee100
void CGangWarsSaveStructure::Construct() {
    field_0 = g_9e2630;
    State = g_9e2604;
    field_8 = g_9e2600;
    field_c = -1;
    if (g_9e262c) {
        for (int i = 0; i < (int)g_c2eff0; i++) {
            if (g_9e262c == (unsigned char*)((unsigned char(*)[0x11])&gZoneInfos)[i]) {
                field_c = i;
                break;
            }
        }
    }
    field_10 = -1;
    if (gGangZone) {
        for (int i = 0; i < (int)g_c30934; i++) {
            if (gGangZone == &gNavigZones_c309a0[i]) {
                field_10 = i;
                break;
            }
        }
    }
    StartCoors = gOffensiveStartPos;
    field_20[0] = gGangIndex;
    field_20[1] = g_9e25f0;
    field_20[2] = gGangWaveBase;
    field_20[3] = gGangZoneLastSeen;
    field_20[4] = g_9e25ec;
    field_34 = g_9e25e8;
    PointOfAttack = gAttackPos_9e2654;
    field_44 = g_9e25e4;
    RadarBlip = gGangBlip;
    field_4c = g_9e2632;
    field_50 = g_9e263c;
    field_54 = g_9e2620;
}

// 0x5ee220
void CGangWarsSaveStructure::Extract() {
    g_9e2630 = field_0;
    g_9e2604 = State;
    g_9e2600 = field_8;
    g_9e262c = field_c == -1 ? 0 : (unsigned char*)((unsigned char(*)[0x11])&gZoneInfos)[field_c];
    gGangZone = field_10 == -1 ? 0 : &gNavigZones_c309a0[field_10];
    gOffensiveStartPos = StartCoors;
    gGangIndex = field_20[0];
    g_9e25f0 = field_20[1];
    gGangWaveBase = field_20[2];
    gGangZoneLastSeen = field_20[3];
    g_9e25ec = field_20[4];
    g_9e25e8 = field_34;
    gAttackPos_9e2654 = PointOfAttack;
    g_9e25e4 = field_44;
    gGangBlip = RadarBlip;
    g_9e2632 = field_4c;
    g_9e263c = field_50;
    g_9e2620 = field_54;
}

// 0x5ee310
bool CObject::Func_5ee310() {
    CObjectSaveStructure s;
    int size = sizeof(s);
    s.Construct(this);
    Func_5eccb0(&size, 4);
    Func_5eccb0(&s, sizeof(s));
    return true;
}

// 0x5ee350
bool CObject::Func_5ee350() {
    CObjectSaveStructure s;
    int size;
    Func_5ecd30(&size, 4);
    Func_5ecd30(&s, sizeof(s));
    s.Extract(this);
    return true;
}

// 0x5ee390
CPedSaveStructure::~CPedSaveStructure() {}

// 0x5ee3b0
CPlayerPedDataSaveStructure::CPlayerPedDataSaveStructure() {}

// 0x5ee3d0
CVehicleSaveStructure::~CVehicleSaveStructure() {}

// 0x5ee3e0
bool CVehicle::Load() {
    CVehicleSaveStructure s;
    int size;
    Func_5ecd30(&size, 4);
#ifdef GTA_PORT
    Save32Read(s); // file32: CVehicleSaveStructure_File32
#else
    Func_5ecd30(&s, sizeof(s));
#endif
    s.Extract(this);
    return true;
}

// 0x5ee450
bool CAutomobile::Load() {
    CVehicle::Load();
    Func_5ecd30(&m_damageManager, 0x18);
    return true;
}


// the streaming flags of every loaded model
// 0x5ee4d0
bool Func_5ee4d0() {
    for (int i = 0; i < 26316; i++) {
        unsigned char f = 0xff;
        if (gStreamingInfo[i].loadState == 1)
            f = gStreamingInfo[i].flags & ~1;
        Func_5eccb0(&f, 1);
    }
    return true;
}

// 0x5ee520
bool Func_5ee520() {
    for (int i = 0; i < 26316; i++) {
        unsigned char f;
        Func_5ecd30(&f, 1);
        if (gStreamingInfo[i].loadState == 1 && f != 0xff && f != 0xfe) {
            f &= 0xfe;
            gStreamingInfo[i].flags |= f;
        }
    }
    return true;
}

void RequestModel_408b00(int id, int flags);    // 0x408b00
void LoadAllRequestedModels_40fc00(bool onlyPriority); // 0x40fc00
void UpdateCarCount(CVehicle* vehicle, char remove); // 0x4257d0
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
        RequestModel_408b00(model, 8);
        LoadAllRequestedModels_40fc00(false);
        void* m;
        CVehicle* v;
        switch (((CVehicleModelInfo*)gModelInfos[model])->m_nVehicleType) {
            case 1:
                v = new (handle) CMonsterTruck(model, 1);
                break;
            case 2:
                v = new (handle) CQuadBike(model, 1);
                break;
            case 3:
                v = new (handle) CHeli(model, 1);
                break;
            case 4:
                v = new (handle) CPlane(model, 1);
                break;
            case 5:
                v = new (handle) CBoat(model, 1);
                break;
            case 6:
                v = new (handle) CTrain(model, 1);
                break;
            case 9:
                v = new (handle) CBike(model, 1);
                ((CBike*)v)->m_bikeFlags |= 0x10; // sic: also through 0 (CBike +0x614 flags)
                break;
            case 10:
                v = new (handle) CBmx(model, 1);
                ((CBike*)v)->m_bikeFlags |= 0x10; // sic
                break;
            case 11:
                v = new (handle) CTrailer(model, 1);
                break;
            default:
                v = new (handle) CAutomobile(model, 1, true);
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
            p->m_nWeaponAccuracy = 100;
            gPlayerInfos[0].m_ped = p;
        }
        p->Vfunc25(); // sic: the last player ped again for other types
        WorldAdd(p);
    }
    return true;
}

extern int g_c3099c;                  // 0xc3099c
void Func_586200();                   // 0x586200

// 0x5ee970
bool Func_5ee970() {
    Func_5eccb0(&g_c3099c, 4);
    Func_5eccb0(&g_c30934, 2);
    Func_5eccb0(&g_c2eff0, 2);
    Func_5eccb0(&gNumLevelZones_c2eb08, 2);
    for (unsigned short i = 0; i < g_c30934; i++)
        Func_5eccb0(&gNavigZones_c309a0[i], 0x20);
    for (unsigned short i = 0; i < g_c2eff0; i++)
        Func_5eccb0(((unsigned char(*)[0x11])&gZoneInfos)[i], 0x11);
    for (unsigned short i = 0; i < gNumLevelZones_c2eb08; i++)
        Func_5eccb0(((char(*)[0x20])&gMapZones_c2eb10)[i], 0x20);
    Func_5eccb0(g_c30938_586, 100);
    Func_5eccb0(&g_c2eff4, 4);
    return true;
}

// 0x5eea50
bool Func_5eea50() {
    Func_586200();
    Func_5ecd30(&g_c3099c, 4);
    Func_5ecd30(&g_c30934, 2);
    Func_5ecd30(&g_c2eff0, 2);
    Func_5ecd30(&gNumLevelZones_c2eb08, 2);
    for (unsigned short i = 0; i < g_c30934; i++)
        Func_5ecd30(&gNavigZones_c309a0[i], 0x20);
    for (unsigned short i = 0; i < g_c2eff0; i++)
        Func_5ecd30(((unsigned char(*)[0x11])&gZoneInfos)[i], 0x11);
    for (unsigned short i = 0; i < gNumLevelZones_c2eb08; i++)
        Func_5ecd30(((char(*)[0x20])&gMapZones_c2eb10)[i], 0x20);
    Func_5ecd30(g_c30938_586, 100);
    Func_5ecd30(&g_c2eff4, 4);
    return true;
}

// 0x5eeb40
void CSaveGarage::Func_5eeb40(CGarage* g) {
    m_type = g->m_nType;
    m_nDoorState = g->m_nDoorState;
    m_nFlags = g->m_nFlags;
    field_4[0] = g->m_vPosn.x;
    field_4[1] = g->m_vPosn.y;
    field_4[2] = g->m_vPosn.z;
    field_4[3] = (&g->m_vPosn.x)[3];
    field_4[4] = (&g->m_vPosn.x)[4];
    field_4[5] = (&g->m_vPosn.x)[5];
    field_4[6] = (&g->m_vPosn.x)[6];
    field_4[7] = (&g->m_vPosn.x)[7];
    field_4[8] = (&g->m_vPosn.x)[8];
    field_4[9] = (&g->m_vPosn.x)[9];
    field_4[10] = (&g->m_vPosn.x)[10];
    field_4[11] = (&g->m_vPosn.x)[11];
    field_4[12] = (&g->m_vPosn.x)[12];
    field_4[13] = (&g->m_vPosn.x)[13];
    field_4[14] = (&g->m_vPosn.x)[14];
    m_nTimeToOpen = g->m_nTimeToOpen;
    strcpy(m_name, g->m_anName);
    m_nOriginalType = g->m_nOriginalType;
}

// 0x5eebe0
void CSaveGarage::Func_5eebe0(CGarage* g) {
    g->m_nType = m_type;
    g->m_nDoorState = m_nDoorState;
    g->m_nFlags = m_nFlags;
    g->m_vPosn.x = field_4[0];
    g->m_vPosn.y = field_4[1];
    g->m_vPosn.z = field_4[2];
    (&g->m_vPosn.x)[3] = field_4[3];
    (&g->m_vPosn.x)[4] = field_4[4];
    (&g->m_vPosn.x)[5] = field_4[5];
    (&g->m_vPosn.x)[6] = field_4[6];
    (&g->m_vPosn.x)[7] = field_4[7];
    (&g->m_vPosn.x)[8] = field_4[8];
    (&g->m_vPosn.x)[9] = field_4[9];
    (&g->m_vPosn.x)[10] = field_4[10];
    (&g->m_vPosn.x)[11] = field_4[11];
    (&g->m_vPosn.x)[12] = field_4[12];
    (&g->m_vPosn.x)[13] = field_4[13];
    (&g->m_vPosn.x)[14] = field_4[14];
    g->m_nTimeToOpen = m_nTimeToOpen;
    g->m_pTargetCar = 0;
    strcpy(g->m_anName, m_name);
    g->m_nOriginalType = m_nOriginalType;
}

void Func_44d3c0();                                  // 0x44d3c0
extern char gNoBombCharge;                           // 0x9e3a77
extern char gNoResprayCharge_9e3a76; // 0x9e3a76
extern char g_9e3a75;                                // 0x9e3a75
extern int g_9e3a94_44a; // 0x9e3a94
extern int g_9e3a90_44a; // 0x9e3a90
extern int g_9e3a8c_44a; // 0x9e3a8c
extern int g_9e3a7c_44a[4]; // 0x9e3a7c
extern CStoredCar gStoredCars[20][4];                // 0x9e2668 (4 records of 0x40 per garage type; 20 types: StoredCarsIndex_44b9c0 returns 0..19)
extern unsigned int gGarageMsgEnd; // 0x9e3aac
extern unsigned int gGarageMsgStart; // 0x9e3ab0
extern char g_9e3a74;                                // 0x9e3a74

// 0x5eec90
bool Func_5eec90() {
    Func_44d3c0();
    Func_5eccb0(&gNumGarages_9e3ab4, 4);
    Func_5eccb0(&gNoBombCharge, 1);
    Func_5eccb0(&gNoResprayCharge_9e3a76, 1);
    Func_5eccb0(&g_9e3a75, 1);
    Func_5eccb0(&g_9e3a94_44a, 4);
    Func_5eccb0(&g_9e3a90_44a, 4);
    Func_5eccb0(&g_9e3a8c_44a, 4);
    for (int i = 0; i < 4; i++)
        Func_5eccb0(&g_9e3a7c_44a[i], 4);
    Func_5eccb0(&g_9e3a70_44a, 4);
    for (int j = 0; j < 4; j++) {
        for (int i = 0; i < 20; i++)
            Func_5eccb0(&gStoredCars[i][j], 0x40);
    }
    for (unsigned i = 0; i < gNumGarages_9e3ab4; i++) {
        CSaveGarage s;
        s.Func_5eeb40(&gGarages[i]);
        Func_5eccb0(&s, sizeof(s));
    }
    return true;
}

// 0x5eee30
bool Func_5eee30() {
    Func_44d3c0();
    Func_5ecd30(&gNumGarages_9e3ab4, 4);
    Func_5ecd30(&gNoBombCharge, 1);
    Func_5ecd30(&gNoResprayCharge_9e3a76, 1);
    Func_5ecd30(&g_9e3a75, 1);
    Func_5ecd30(&g_9e3a94_44a, 4);
    Func_5ecd30(&g_9e3a90_44a, 4);
    Func_5ecd30(&g_9e3a8c_44a, 4);
    for (int i = 0; i < 4; i++)
        Func_5ecd30(&g_9e3a7c_44a[i], 4);
    Func_5ecd30(&g_9e3a70_44a, 4);
    for (int j = 0; j < 4; j++) {
        for (int i = 0; i < 20; i++)
            Func_5ecd30(&gStoredCars[i][j], 0x40);
    }
    for (unsigned i = 0; i < gNumGarages_9e3ab4; i++) {
        CSaveGarage s;
        Func_5ecd30(&s, sizeof(s));
        s.Func_5eebe0(&gGarages[i]);
    }
    gGarageMsgEnd = 0;
    gGarageMsgStart = 0;
    g_9e3a74 = 0;
    return true;
}

void SetObjectLod(int a, int b); // 0x476250

// 0x5eeff0
void Func_5eeff0() {
    for (unsigned i = 0; i < 10; i++) {
        if (ScriptConnectLodsObjects[i].a != -1 && ScriptConnectLodsObjects[i].b != -1)
            SetObjectLod(ScriptConnectLodsObjects[i].a, ScriptConnectLodsObjects[i].b);
    }
}

extern int g_9e230c; // 0x9e230c restart count
char gByte = 1; // 0x9146a0 wasted costs money
char gByte_9146a1 = 1; // 0x9146a1 busted costs money
extern int g_9e2310[16]; // 0x9e2310
CVector g_9e2380[17]; // 0x9e2380 17 entries: next referenced 0x9e244c = next global, gap 204 bytes = 17 CVectors (g_9e2310[16] is the parallel table, unproven)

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

extern char g_914870_458;                     // 0x914870
extern int ms_PickUpsCollected[20];                  // 0x9f0040

// 0x5ef1a0
bool Func_5ef1a0() {
    for (int i = 0; i < 620; i++)
#ifdef GTA_PORT
        Save32Write(gPickups[i]); // file32: CPickup_File32
#else
        Func_5eccb0(&gPickups[i], sizeof(CPickup)); // file32: CPickup_File32
#endif
    Func_5eccb0(&ms_CollectedPickUpIndex, 2);
    Func_5eccb0(&g_914870_458, 1);
    int* q = ms_PickUpsCollected;
    int n = 20;
    do {
        Func_5eccb0(q++, 4);
    } while (--n);
    return true;
}

// 0x5ef200
bool Func_5ef200() {
    for (int i = 0; i < 620; i++) {
#ifdef GTA_PORT
        Save32Read(gPickups[i]); // file32: CPickup_File32
#else
        Func_5ecd30(&gPickups[i], sizeof(CPickup)); // file32: CPickup_File32
#endif
        if (gPickups[i].m_nPickupType && gPickups[i].m_pObject) {
            gPickups[i].m_pObject = 0;
            gPickups[i].m_nFlags &= ~8;
        }
    }
    ms_NumMessages = 0;
    Func_5ecd30(&ms_CollectedPickUpIndex, 2);
    Func_5ecd30(&g_914870_458, 1);
    int* q = ms_PickUpsCollected;
    int n = 20;
    do {
        Func_5ecd30(q++, 4);
    } while (--n);
    return true;
}

extern unsigned short gNumListA_abac14;              // 0xabac14
extern CVector gListAPos[10];                 // 0xabacb8
extern float gListARadius[10];                   // 0xabac90
extern int gListAValue[10]; // 0xabac68
extern CVector gListBPos[10];                 // 0xabad30
extern float gListBRadius[10];                   // 0xabac40
extern int gListBValue[10]; // 0xabac18
extern char g_ababfb; // 0xababfb
extern char g_ababfa; // 0xababfa
extern char g_ababf9; // 0xababf9
extern CVector g_abada8; // 0xabada8
extern CVector gPos; // 0xabadb4
extern CVector gPos_abadc0; // 0xabadc0
extern float gFloat; // 0xabac08
extern float gFloat_abac04; // 0xabac04
extern float gFloat_abac00; // 0xabac00
extern float g_ababfc; // 0xababfc
void Func_464ef0();                          // 0x464ef0

// 0x5ef280
bool Func_5ef280() {
    Func_5eccb0(&gNumListA_abac14, 2);
    for (unsigned short i = 0; i < gNumListA_abac14; i++) {
        Func_5eccb0(&gListAPos[i], 0xc);
        Func_5eccb0(&gListARadius[i], 4);
        Func_5eccb0(&gListAValue[i], 4);
    }
    Func_5eccb0(&gNumListB_abac10, 2);
    for (unsigned short i = 0; i < gNumListB_abac10; i++) {
        Func_5eccb0(&gListBPos[i], 0xc);
        Func_5eccb0(&gListBRadius[i], 4);
        Func_5eccb0(&gListBValue[i], 4);
    }
    Func_5eccb0(&g_ababfb, 1);
    Func_5eccb0(&g_abada8, 0xc);
    Func_5eccb0(&g_ababfa, 1);
    Func_5eccb0(&g_ababf9, 1);
    Func_5eccb0(&gPos, 0xc);
    Func_5eccb0(&gFloat, 4);
    Func_5eccb0(&gFloat_abac04, 4);
    Func_5eccb0(&gPos_abadc0, 0xc);
    Func_5eccb0(&gFloat_abac00, 4);
    Func_5eccb0(&g_ababfc, 4);
    return true;
}

// 0x5ef3d0
bool Func_5ef3d0() {
    Func_464ef0();
    Func_5ecd30(&gNumListA_abac14, 2);
    for (unsigned short i = 0; i < gNumListA_abac14; i++) {
        Func_5ecd30(&gListAPos[i], 0xc);
        Func_5ecd30(&gListARadius[i], 4);
        Func_5ecd30(&gListAValue[i], 4);
    }
    Func_5ecd30(&gNumListB_abac10, 2);
    for (unsigned short i = 0; i < gNumListB_abac10; i++) {
        Func_5ecd30(&gListBPos[i], 0xc);
        Func_5ecd30(&gListBRadius[i], 4);
        Func_5ecd30(&gListBValue[i], 4);
    }
    Func_5ecd30(&g_ababfb, 1);
    Func_5ecd30(&g_abada8, 0xc);
    Func_5ecd30(&g_ababfa, 1);
    Func_5ecd30(&g_ababf9, 1);
    Func_5ecd30(&gPos, 0xc);
    Func_5ecd30(&gFloat, 4);
    Func_5ecd30(&gFloat_abac04, 4);
    Func_5ecd30(&gPos_abadc0, 0xc);
    Func_5ecd30(&gFloat_abac00, 4);
    Func_5ecd30(&g_ababfc, 4);
    return true;
}

extern int gNumCarGenerators;             // 0xca8974
void Func_6f45e0();                     // 0x6f45e0

// 0x5ef520
bool Func_5ef520() {
    int count = 0;
    for (int i = 0; i < 500; i++) {
        if (gCarGenerators[i].m_nIplId == 0 && gCarGenerators[i].field_1d != 0)
            count++;
    }
    Func_5eccb0(&count, 4);
    Func_5eccb0(&g_ca8971, 1);
    Func_5eccb0(&gGeneratorsForced, 1);
    unsigned short i = 0;
    do {
        if (gCarGenerators[i].m_nIplId == 0 && gCarGenerators[i].field_1d != 0) {
            Func_5eccb0(&i, 2);
            Func_5eccb0(&gCarGenerators[i], 0x20);
        }
        i++;
    } while (i < 500);
    Func_5eccb0(&gSpecialPlateHandler.m_nCount, 4);
    i = 0;
    do {
        Func_5eccb0(&gSpecialPlateHandler.m_plateTextEntries[i], 0x10);
        i++;
    } while (i < 15);
    return true;
}

// 0x5ef610
bool Func_5ef610() {
    Func_6f45e0();
    Func_5ecd30(&gNumCarGenerators, 4);
    Func_5ecd30(&g_ca8971, 1);
    Func_5ecd30(&gGeneratorsForced, 1);
    for (unsigned short i = 0; (int)i < gNumCarGenerators; i++) {
        unsigned short index;
        Func_5ecd30(&index, 2);
        if (index < 500)
            Func_5ecd30(&gCarGenerators[index], 0x20);
    }
    Func_5ecd30(&gSpecialPlateHandler.m_nCount, 4);
    char* plate = (char*)gSpecialPlateHandler.m_plateTextEntries;
    int n = 15;
    do {
        Func_5ecd30(plate, 0x10);
        plate += 0x10;
    } while (--n);
    return true;
}

// 0x5ef6d0
bool Func_5ef6d0() {
    char* g = (char*)gGangs;
    int n = 10;
    do {
        Func_5eccb0(g, 0x10);
        g += 0x10;
    } while (--n);
    return true;
}

// 0x5ef700
bool Func_5ef700() {
    char* g = (char*)gGangs;
    int n = 10;
    do {
        Func_5ecd30(g, 0x10);
        g += 0x10;
    } while (--n);
    return true;
}

// 0x5ef730
bool CPlayerInfo::Func_5ef730() {
    CPlayerInfoSaveStructure s;
    int size = 0x28;
    s.Construct(this);
    Func_5eccb0(&size, 4);
    Func_5eccb0(&s, 0x28);
    return true;
}

float Func_56f540(unsigned short stat);           // 0x56f540
void IncrementStat_572cd0(unsigned short stat, float v); // 0x572cd0
void SetStatValue(unsigned short stat, float v);  // 0x570900
bool Func_56f5c0();                               // 0x56f5c0
extern float g_c0c5a8[0x52];                      // 0xc0c5a8 (float stats, 0x148 bytes)
extern int gIntStats_c0c228[0xdf];                        // 0xc0c228 (int stats, 0x37c bytes)
int gStatsB[32]; // 0xc0c0b8 (0x80 bytes)
extern int gRadioStats[14];                          // 0xc0c080 (0x38 bytes)
extern int g_c0bef0[100];                         // 0xc0bef0 (400 bytes)
extern CStatDisplayEntry gStatMessages_c0b428[0x80]; // 0xc0b428 (the shown byte of each is saved)

// 0x5ef7b0
bool Func_5ef7b0() {
    IncrementStat_572cd0(0xb1, Func_56f540(0xb0));
    SetStatValue(0xb0, 0.0f);
    Func_5eccb0(g_c0c5a8, 0x148);
    Func_5eccb0(gIntStats_c0c228, 0x37c);
    Func_5eccb0(gStatsB, 0x80);
    Func_5eccb0(gStatsC, 8);
    Func_56f5c0();
    Func_5eccb0(gRadioStats, 0x38);
    Func_5eccb0(g_c0bef0, 400);
    char* s = (char*)&gStatMessages_c0b428[0].shown;
    int n = 0x80;
    do {
        Func_5eccb0(s, 1);
        s += sizeof(CStatDisplayEntry);
    } while (--n);
    return true;
}

// 0x5ef860
bool Func_5ef860() {
    Func_5ecd30(g_c0c5a8, 0x148);
    Func_5ecd30(gIntStats_c0c228, 0x37c);
    Func_5ecd30(gStatsB, 0x80);
    Func_5ecd30(gStatsC, 8);
    Func_5ecd30(gRadioStats, 0x38);
    Func_5ecd30(g_c0bef0, 400);
    char* s = (char*)&gStatMessages_c0b428[0].shown;
    int n = 0x80;
    do {
        Func_5ecd30(s, 1);
        s += sizeof(CStatDisplayEntry);
    } while (--n);
    return true;
}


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

// 0x5ef9e0
bool Func_5ef9e0() {
    Func_5eccb0(&gPreRenderCount, 4);
    for (unsigned i = 0; i < gPreRenderCount; i++)
        Func_5eccb0(&gTagDesc[i].Alpha, 1);
    return true;
}

// 0x5efa20
bool Func_5efa20() {
    Func_5eccb0(&gPreRenderCount, 4); // sic: written, not read
    for (unsigned i = 0; i < gPreRenderCount; i++)
        Func_5ecd30(&gTagDesc[i].Alpha, 1);
    return true;
}

extern int g_b0fe98[20][2];               // 0xb0fe98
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
    CGangWarsSaveStructure s;
    int size;
    Func_5ecd30(&size, 4);
    Func_5ecd30(&s, sizeof(s));
    s.Extract();
    return true;
}

// 0x5efb60
bool Func_5efb60() {
    for (int s = 0; s < 14; s++) {
        for (int i = 0; i < 0x14; i++)
            Func_5eccb0(&gRadioMusicTrackHistory[s][i], 1);
        for (int i = 0; i < 8; i++)
            Func_5eccb0(&gRadioIdentTrackHistory[s][i], 4);
        for (int i = 0; i < 40; i++)
            Func_5eccb0(&gRadioAdvertTrackHistory[s][i], 4);
        for (int i = 0; i < 15; i++)
            Func_5eccb0(&gRadioDJBanterTrackHistory[s][i], 4);
    }
    // the statistics byte by byte, from +0x19 down to +0
    Func_5eccb0(&gRadioStatistics.CitiesPassed, 1);
    Func_5eccb0(&gRadioStatistics.MissionStats[21], 1);
    Func_5eccb0(&gRadioStatistics.MissionStats[20], 1);
    Func_5eccb0(&gRadioStatistics.MissionStats[19], 1);
    Func_5eccb0(&gRadioStatistics.MissionStats[18], 1);
    Func_5eccb0(&gRadioStatistics.MissionStats[17], 1);
    Func_5eccb0(&gRadioStatistics.MissionStats[16], 1);
    Func_5eccb0(&gRadioStatistics.MissionStats[15], 1);
    Func_5eccb0(&gRadioStatistics.MissionStats[14], 1);
    Func_5eccb0(&gRadioStatistics.MissionStats[13], 1);
    Func_5eccb0(&gRadioStatistics.MissionStats[12], 1);
    Func_5eccb0(&gRadioStatistics.MissionStats[11], 1);
    Func_5eccb0(&gRadioStatistics.MissionStats[10], 1);
    Func_5eccb0(&gRadioStatistics.MissionStats[9], 1);
    Func_5eccb0(&gRadioStatistics.MissionStats[8], 1);
    Func_5eccb0(&gRadioStatistics.MissionStats[7], 1);
    Func_5eccb0(&gRadioStatistics.MissionStats[6], 1);
    Func_5eccb0(&gRadioStatistics.MissionStats[5], 1);
    Func_5eccb0(&gRadioStatistics.MissionStats[4], 1);
    Func_5eccb0(&gRadioStatistics.MissionStats[3], 1);
    Func_5eccb0(&gRadioStatistics.MissionStats[2], 1);
    Func_5eccb0(&gRadioStatistics.MissionStats[1], 1);
    Func_5eccb0(&gRadioStatistics.MissionStats[0], 1);
    Func_5eccb0(&gRadioStatistics.LastGameClockDays, 1);
    Func_5eccb0(&gRadioStatistics.LastGameClockHours, 1);
    Func_5eccb0(&gRadioStatistics.TimeoutHours, 1);
    Func_5eccb0(&gRadioStatistics.SpecialDJBanterPending, 1);
    Func_5eccb0(&gRadioStatistics.SpecialDJBanterIndex, 1);
    return true;
}

// 0x5efd90
bool Func_5efd90() {
    for (int s = 0; s < 14; s++) {
        for (int i = 0; i < 0x14; i++)
            Func_5ecd30(&gRadioMusicTrackHistory[s][i], 1);
        for (int i = 0; i < 8; i++)
            Func_5ecd30(&gRadioIdentTrackHistory[s][i], 4);
        for (int i = 0; i < 40; i++)
            Func_5ecd30(&gRadioAdvertTrackHistory[s][i], 4);
        for (int i = 0; i < 15; i++)
            Func_5ecd30(&gRadioDJBanterTrackHistory[s][i], 4);
    }
    Func_5ecd30(&gRadioStatistics.CitiesPassed, 1);
    Func_5ecd30(&gRadioStatistics.MissionStats[21], 1);
    Func_5ecd30(&gRadioStatistics.MissionStats[20], 1);
    Func_5ecd30(&gRadioStatistics.MissionStats[19], 1);
    Func_5ecd30(&gRadioStatistics.MissionStats[18], 1);
    Func_5ecd30(&gRadioStatistics.MissionStats[17], 1);
    Func_5ecd30(&gRadioStatistics.MissionStats[16], 1);
    Func_5ecd30(&gRadioStatistics.MissionStats[15], 1);
    Func_5ecd30(&gRadioStatistics.MissionStats[14], 1);
    Func_5ecd30(&gRadioStatistics.MissionStats[13], 1);
    Func_5ecd30(&gRadioStatistics.MissionStats[12], 1);
    Func_5ecd30(&gRadioStatistics.MissionStats[11], 1);
    Func_5ecd30(&gRadioStatistics.MissionStats[10], 1);
    Func_5ecd30(&gRadioStatistics.MissionStats[9], 1);
    Func_5ecd30(&gRadioStatistics.MissionStats[8], 1);
    Func_5ecd30(&gRadioStatistics.MissionStats[7], 1);
    Func_5ecd30(&gRadioStatistics.MissionStats[6], 1);
    Func_5ecd30(&gRadioStatistics.MissionStats[5], 1);
    Func_5ecd30(&gRadioStatistics.MissionStats[4], 1);
    Func_5ecd30(&gRadioStatistics.MissionStats[3], 1);
    Func_5ecd30(&gRadioStatistics.MissionStats[2], 1);
    Func_5ecd30(&gRadioStatistics.MissionStats[1], 1);
    Func_5ecd30(&gRadioStatistics.MissionStats[0], 1);
    Func_5ecd30(&gRadioStatistics.LastGameClockDays, 1);
    Func_5ecd30(&gRadioStatistics.LastGameClockHours, 1);
    Func_5ecd30(&gRadioStatistics.TimeoutHours, 1);
    Func_5ecd30(&gRadioStatistics.SpecialDJBanterPending, 1);
    Func_5ecd30(&gRadioStatistics.SpecialDJBanterIndex, 1);
    return true;
}


// 0x5effc0
bool Func_5effc0() {
    for (int i = 0; i < 5; i++)
        Func_5ecd30(&gUser3dMarkers[i], 0x1c);
    return true;
}

// 0x5effe0
bool Func_5effe0() {
    for (int i = 0; i < 5; i++)
        Func_5eccb0(&gUser3dMarkers[i], 0x1c);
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


// 0x5f00b0
void CPedSaveStructure::Construct(CPed* ped) {
    CVector* p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    m_pos[0] = p->x;
    m_pos[1] = p->y;
    m_pos[2] = p->z;
    m_Health = ped->m_fHealth;
    m_Armour = ped->m_fArmour;
    m_CreatedBy = ped->m_createdBy;
    m_ActiveWeaponSlot = ped->m_currentWeaponSlot;
    m_AreaCode = ped->m_areaCode;
    m_FightingStyle = ped->m_nFightingStyle;
    m_AllowedAttackMoves = ped->m_nAllowedAttackMoves;
    m_EnexIndex = -1;
    CEntryExit* e = (CEntryExit*)ped->m_pEnex;
    if (e) {
        CEntryExit* t = e;
        if (e->m_link)
            t = e->m_link;
        if (t->field_32)
            m_EnexIndex = e - gEntryExits->objects;
    }
    for (int i = 0; i < 13; i++)
        m_weapons[i] = ped->m_weapons[i];
}

CWeaponInfo* GetWeaponInfo_7771e0(int type, char skill); // 0x7771e0

// 0x5f0190
void CPedSaveStructure::Extract(CPed* ped) {
    if (!ped->m_matrix) {
        ped->m_placement.GetPos()->x = m_pos[0];
        ped->m_placement.GetPos()->y = m_pos[1];
        ped->m_placement.GetPos()->z = m_pos[2];
    } else {
        ped->m_matrix->pos.x = m_pos[0];
        ped->m_matrix->pos.y = m_pos[1];
        ped->m_matrix->pos.z = m_pos[2];
    }
    ped->m_fHealth = m_Health;
    ped->m_fArmour = m_Armour;
    ped->m_currentWeaponSlot = m_ActiveWeaponSlot;
    ped->SetCharCreatedBy(m_CreatedBy);
    ped->m_nFightingStyle = m_FightingStyle;
    ped->m_nAllowedAttackMoves = m_AllowedAttackMoves;
    for (int i = 0; i < 13; i++) {
        CWeapon* w = &m_weapons[i];
        if (w->type) {
            CWeaponInfo* info = GetWeaponInfo_7771e0(w->type, 1);
            if (info->model != -1) {
                RequestModel_408b00(info->model, 8);
                LoadAllRequestedModels_40fc00(false);
            }
            info = GetWeaponInfo_7771e0(w->type, 1);
            if (info->model2 != -1) {
                RequestModel_408b00(info->model2, 8);
                LoadAllRequestedModels_40fc00(false);
            }
            ped->GiveWeapon(w->type, w->total, 0);
            ped->m_weapons[i].inClip = w->inClip;
        }
    }
    ped->SetCurrentWeaponSlot(m_ActiveWeaponSlot);
    ped->m_areaCode = m_AreaCode;
    if (m_EnexIndex != -1) {
        if (gEntryExits->flags[m_EnexIndex].free) {
            ped->m_pEnex = (void*)(intptr_t)0;
            return;
        }
        ped->m_pEnex = (void*)((intptr_t)&gEntryExits->objects[m_EnexIndex]);
        return;
    }
    ped->m_pEnex = (void*)(intptr_t)0;
}

// 0x5f0350
bool CPed::Vfunc25() {
    CPedSaveStructure s;
    int size;
    Func_5ecd30(&size, 4);
#ifdef GTA_PORT
    Save32Read(s); // file32: CPedSaveStructure_File32
#else
    Func_5ecd30(&s, sizeof(s));
#endif
    s.Extract(this);
    return true;
}

// 0x5f03f0
bool CPlayerPed::Vfunc25() {
    CPlayerPedDataSaveStructure s;
    int size;
    CPed::Vfunc25();
    Func_5ecd30(&size, 4);
    Func_5ecd30(&s, sizeof(s));
    s.Extract((CPlayerData*)m_playerData);
    return true;
}

// 0x5f0470
bool CVehicle::Save() {
    CVehicleSaveStructure s;
#ifdef GTA_PORT
    int size = sizeof(CVehicleSaveStructure_File32); // file32: the record's size in the file
#else
    int size = sizeof(s);
#endif
    s.Construct(this);
    Func_5eccb0(&size, 4);
#ifdef GTA_PORT
    Save32Write(s); // file32: CVehicleSaveStructure_File32
#else
    Func_5eccb0(&s, sizeof(s));
#endif
    return true;
}

// 0x5f04e0
bool CAutomobile::Save() {
    CVehicle::Save();
    Func_5eccb0(&m_damageManager, 0x18);
    return true;
}

ObjectPool<CBuilding>* gBuildingPool; // 0xc018b0
extern ObjectPool<CDummy>* gDummyPool;           // 0xc018b8
int GetPedRef(CPed* ped);                      // 0x565160 the ped's pool handle
int GetVehicleRef(CVehicle* v);                    // 0x5651c0 the vehicle's pool handle
int GetObjectRef(CObject* o);                     // 0x565220 the object's pool handle
void Func_632470(CEntity* obj);                  // 0x632470 the object turned back into its dummy

// the mission vehicles without occupants
// 0x5f0570
bool Func_5f0570() {
    int count = 0;
    unsigned int size = gVehiclePool->size;
    for (unsigned int i = 0; i < size; i++) {
        if (gVehiclePool->flags[i].free)
            continue;
        CVehicle* v = &gVehiclePool->objects[i];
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
    for (unsigned int i = 0; i < size; i++) {
        if (gVehiclePool->flags[i].free)
            continue;
        CVehicle* v = &gVehiclePool->objects[i];
        if (v && v->m_nCreatedBy == 2) {
            bool occupied = false;
            for (int j = 0; j < 8 && !occupied; j++) {
                if (v->m_passengers[j])
                    occupied = true;
            }
            if (!v->m_driver && !occupied) {
                int handle = GetVehicleRef(v);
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
        if (!gObjectPool->flags[i].free && &gObjectPool->objects[i] && gObjectPool->objects[i].m_objectType == 2)
            count++;
    }
    Func_5eccb0(&count, 4);
    for (int i = 0; i < size; i++) {
        if (gObjectPool->flags[i].free)
            continue;
        CObject* o = &gObjectPool->objects[i];
        if (o && o->m_objectType == 2) {
            int handle = GetObjectRef(o);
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
    unsigned int size = gPedPool->size;
    for (unsigned int i = 0; i < size; i++) {
        if (gPedPool->flags[i].free)
            continue;
        CPed* p = ((CPed*)(&gPedPool->objects[i]));
        if (p && !(p->m_nPedFlags & 0x100) && p->m_pedType == 0)
            count++;
    }
    Func_5eccb0(&count, 4);
    for (unsigned int i = 0; i < size; i++) {
        if (gPedPool->flags[i].free)
            continue;
        CPed* p = ((CPed*)(&gPedPool->objects[i]));
        if (p && !(p->m_nPedFlags & 0x100) && p->m_pedType == 0) {
            int handle = GetPedRef(p);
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

extern unsigned g_abf018; // 0xabf018 unsigned: jb/jbe compares at 0x4f0568-0x4f0598
CEntity* gObjects[20]; // 0xabc350 invisible entities
extern int gListB_abc260[0x14];                                        // 0xabc260
char g_abbe2b; // 0xabbe2b
int gMainScriptSize_abbe40; // 0xabbe40
int gLargestMission_abbe3c; // 0xabbe3c
short gNumMissions_abbe38; // 0xabbe38
extern short gNumExclusive;                                            // 0xabbe34
int gLargestExclusive_abbe30; // 0xabbe30
extern CRunningScript* gActiveScripts;                                 // 0xb02d98
int GetRunningScriptIndex(CRunningScript* script);                     // 0x469da0
CRunningScript* StartNewScriptAtIndex_469d10(char* ip, unsigned short index); // 0x469d10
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
        Func_5eccb0(&gBrains.m_aScriptForBrains[i], 0x14);
    Func_5eccb0(&gScrMisc_abf01c, 4);
    Func_5eccb0(&g_abf018, 4);
    for (int i = 0; i < 25; i++) {
        int type, index;
        if (gScrJ_abc3a0[i].m_pBuilding == 0) {
            type = 0;
            index = 0;
        } else {
            type = 2;
            index = (CBuilding*)gScrJ_abc3a0[i].m_pBuilding - gBuildingPool->objects + 1;
        }
        Func_5eccb0(&type, 4);
        Func_5eccb0(&index, 4);
        Func_5eccb0(&gScrJ_abc3a0[i].m_nNewModelIndex, 4);
        Func_5eccb0(&gScrJ_abc3a0[i].m_nOldModelIndex, 4);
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
                    index = (CCutsceneObject*)e - gObjectPool->objects + 1;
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
        Func_5eccb0(&ScriptConnectLodsObjects[i], 8);
    for (int i = 0; i < 8; i++)
        Func_5eccb0(&gModelAnims_abc1c0[i], 0x14);
    Func_5eccb0(&g_abbe2b, 1);
    Func_5eccb0(&g_abbe21[5], 1);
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
#ifdef GTA_PORT
            Save32Write(*s); // file32: CRunningScript_File32
#else
            Func_5eccb0(s, 0xe0);
#endif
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
        Func_5ecd30(&gBrains.m_aScriptForBrains[i], 0x14);
    Func_5ecd30(&gScrMisc_abf01c, 4);
    Func_5ecd30(&g_abf018, 4);
    for (int i = 0; i < 25; i++) {
        int type, index;
        Func_5ecd30(&type, 4);
        Func_5ecd30(&index, 4);
        Func_5ecd30(&gScrJ_abc3a0[i].m_nNewModelIndex, 4);
        Func_5ecd30(&gScrJ_abc3a0[i].m_nOldModelIndex, 4);
        switch (type) {
            case 0:
                gScrJ_abc3a0[i].m_pBuilding = 0;
                break;
            case 1:
                index--;
                break;
            case 2:
                index--;
                gScrJ_abc3a0[i].m_pBuilding = gBuildingPool->flags[index].free ? 0 : &gBuildingPool->objects[index];
                break;
        }
        CEntity* b = gScrJ_abc3a0[i].m_pBuilding;
        if (b) {
            WorldRemove(b);
            b->ReplaceModelIndex((short)gScrJ_abc3a0[i].m_nNewModelIndex);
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
        Func_5ecd30(&ScriptConnectLodsObjects[i], 8);
    for (int i = 0; i < 8; i++) {
        Func_5ecd30(&gModelAnims_abc1c0[i], 0x14);
        if (gModelAnims_abc1c0[i].model != -1)
            SetModelAnimFile(gModelAnims_abc1c0[i].model, gModelAnims_abc1c0[i].name);
    }
    Func_5ecd30(&g_abbe2b, 1);
    Func_5ecd30(&g_abbe21[5], 1);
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
        CRunningScript* s = StartNewScriptAtIndex_469d10(0, index);
        CRunningScript* next = s->next;
        CRunningScript* prev = s->prev;
#ifdef GTA_PORT
        Save32Read(*s); // file32: CRunningScript_File32
#else
        Func_5ecd30(s, 0xe0);
#endif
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

void InitRadar();                      // 0x5a5800

// 0x5f10f0
bool Func_5f10f0() {
    InitRadar();
#ifdef GTA_PORT
    for (int i = 0; i < 175; i++) {
        tRadarTrace* blip = &gBlips_c36858[i];
        Save32Read(*blip); // file32: tRadarTrace_File32
        if (blip->m_entryExit) {
            intptr_t index = (intptr_t)blip->m_entryExit - 1;
            blip->m_entryExit = gEntryExits->flags[index].free ? 0 : &gEntryExits->objects[index];
        }
    }
#else
    CEntryExit** p = &gBlips_c36858[0].m_entryExit;
    int n = 175;
    do {
        Func_5ecd30((char*)p - 0x20, sizeof(tRadarTrace)); // file32: tRadarTrace_File32
        if (*p) {
            intptr_t index = (intptr_t)(*p) - 1;
            *p = gEntryExits->flags[index].free ? 0 : &gEntryExits->objects[index];
        }
        p = (CEntryExit**)((char*)p + sizeof(tRadarTrace));
    } while (--n);
#endif
    return true;
}

void RequestIplAndIgnore(int slot);   // 0x405950
void RemoveIplAndIgnore(int slot);           // 0x405990

// 0x5f1150
bool Func_5f1150() {
    int count = 0x100;
    Func_5eccb0(&count, 4);
    for (unsigned i = 1; i < 0x100; i++) {
        char on;
        CIplDef* d = gIplPool->flags[i].free ? 0 : &gIplPool->objects[i];
        if (d && d->loaded && d->disableDynamicStreaming)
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
    for (unsigned i = 1; i < 0x100; i++) {
        CIplDef* d = gIplPool->flags[i].free ? 0 : &gIplPool->objects[i];
        char on;
        Func_5ecd30(&on, 1);
        if (d) {
            if (on)
                RequestIplAndIgnore(i);
            else if (d->loaded && d->disableDynamicStreaming)
                RemoveIplAndIgnore(i);
        }
    }
    return true;
}

// 0x5f1250
bool Func_5f1250() {
    CGangWarsSaveStructure s;
    int size = sizeof(s);
    s.Construct();
    Func_5eccb0(&size, 4);
    Func_5eccb0(&s, sizeof(s));
    return true;
}

// 0x5f1290
bool Func_5f1290() {
    Func_5eccb0(&gUSJCount, 4);
    for (int i = 0; i < 0x100; i++) {
        if (((signed char*)gPool_b120b8->flags)[i] >= 0)
            Func_5eccb0(&gPool_b120b8->objects[i], 0x44);
    }
    return true;
}

extern CEntryExit* gEntryExitStack_9e2200[4]; // 0x9e2200

// 0x5f12e0
bool Func_5f12e0() {
    short index;
    Func_5ecd30(&g_9e22a0, 4);
    for (int i = 0; i < g_9e22a0; i++) {
        Func_5ecd30(&index, 2);
        gEntryExitStack_9e2200[i] = gEntryExits->flags[index].free ? 0 : &gEntryExits->objects[index];
    }
    Func_5ecd30(&index, 2);
    while (index != -1) {
        CEntryExit* e = gEntryExits->flags[index].free ? 0 : &gEntryExits->objects[index];
        short a, link;
        Func_5ecd30(&a, 2);
        Func_5ecd30(&link, 2);
        if (e) {
            e->m_Flags = a;
            if (link != -1)
                e->m_link = gEntryExits->flags[link].free ? 0 : &gEntryExits->objects[link];
            else
                e->m_link = 0;
        }
        Func_5ecd30(&index, 2);
    }
    return true;
}

template bool ObjectPool<CEntryExit>::IsValidPtr(CEntryExit* p);
// 0x5f1410 target: ?IsValidPtr@?$ObjectPool@VCEntryExit@@@@QAE_NPAVCEntryExit@@@Z

// 0x5f1450
bool CPed::Vfunc24() {
    CPedSaveStructure s;
#ifdef GTA_PORT
    int size = sizeof(CPedSaveStructure_File32); // file32: the record's size in the file
#else
    int size = sizeof(s);
#endif
    s.Construct(this);
    Func_5eccb0(&size, 4);
#ifdef GTA_PORT
    Save32Write(s); // file32: CPedSaveStructure_File32
#else
    Func_5eccb0(&s, sizeof(s));
#endif
    return true;
}

// 0x5f1500
bool CPlayerPed::Vfunc24() {
    int size = sizeof(CPlayerPedDataSaveStructure);
    CPlayerPedDataSaveStructure s;
    s.Construct((CPlayerData*)m_playerData);
    CPed::Vfunc24();
    Func_5eccb0(&size, 4);
    Func_5eccb0(&s, sizeof(s));
    return true;
}

// 0x5f1580
bool Func_5f1580() {
    for (int i = 0; i < 175; i++) {
        tRadarTrace* b = &gBlips_c36858[i];
        CEntryExit* e = b->m_entryExit;
        CEntryExit* saved = 0;
        if (e) {
            int index = e - gEntryExits->objects;
            if (index >= 0 && index < gEntryExits->size && !gEntryExits->flags[index].free) {
                b->m_entryExit = (CEntryExit*)(index + 1); // sic: the pointer slot holds the pool index + 1 while the blips are saved (restored by the loader)
                saved = e;
            }
        }
        unsigned char type = (b->m_type >> 2) & 0xf;
        bool cleared = false;
        if (type != 4 && type != 5 && (b->m_flags & 2)) {
            b->m_flags &= ~2;
            cleared = true;
        }
#ifdef GTA_PORT
        Save32Write(*b); // file32: tRadarTrace_File32
#else
        Func_5eccb0(b, sizeof(tRadarTrace));
#endif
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
    int index;
    Func_5eccb0(&g_9e22a0, 4);
    for (int i = 0; i < g_9e22a0; i++) {
        index = (unsigned short)(gEntryExitStack_9e2200[i] - gEntryExits->objects);
        Func_5eccb0(&index, 2);
    }
    for (int i = 0; i < 400; i++) {
        if (gEntryExits->flags[i].free)
            continue;
        CEntryExit* e = &gEntryExits->objects[i];
        if (!e)
            continue;
        index = (unsigned short)i;
        int link;
        if (e->m_link) {
            int idx = e->m_link - gEntryExits->objects;
            if (idx >= 0 && idx < gEntryExits->size && !gEntryExits->flags[idx].free)
                link = (unsigned short)idx;
            else
                link = -1;
        } else {
            link = -1;
        }
        Func_5eccb0(&index, 2);
        Func_5eccb0(&e->m_Flags, 2);
        Func_5eccb0(&link, 2);
    }
    index = -1;
    Func_5eccb0(&index, 2);
    return true;
}
