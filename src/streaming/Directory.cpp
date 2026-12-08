#define DIRECTINPUT_VERSION 0x0800
#include "Common.h"
#include "ColourSet_577.h"
#include "ColPoint.h"
#include "Maths.h"
#include "tasks/TaskSimpleClasses.h"
#include "AEAudioPlatform.h"
#include "AEAudioData.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "IkMgr.h"
#include "tasks/TaskComplexClasses.h"
#include <stdio.h>
#include "PedIntelligence.h"
#include "RwCamera.h"
#include "Cam.h"
#include "Sprite2d.h"
#include "IdleCam.h"
#include "PedModelInfo.h"
#include "ColModel.h"
#include "Text.h"
#include "AudioEngine.h"
#include "Task.h"
#include "Pad.h"
#include "CCamAimRecord.h"
#include "KeyboardState.h"
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <new>
#include <windows.h>
#include <dinput.h>
#include "Matrix.h"
#include "Ped.h"
#include "Vehicle.h"
#include "RwGlobals.h"
#include "BaseModelInfo.h"
#include "StaticObjects.h"
#include "Camera.h"
#include "CCamSettings.h"
#include "ControllerCameraDrafts.h"
#include "RecordBuffer.h"
#include "PlayerInfo.h"
#include "Weapon.h"
#include "Clothes.h"
#include "Bike.h"
#include "Automobile.h"
#include "Directory.h"
#include "DirEntry.h"
#include "Wanted.h"
#include "ColSphere.h"
#include "ColData.h"
#include "Garage.h"
#include "CullZone.h"
#include "TaskManager.h"
#include "PlayerPed.h"
#include "ControllerConfig.h"
#include "MouseState.h"
#include "Timer.h"
#include "Zone.h"
#include "InterestingEvents.h"
#include "Im3DVertex.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "Pools.h"
#include "World.h"
#include "PsGlobal.h"
#include "rw_api.h"
#include "MenuMgr.h"
#include "Vector.h"
#include "HandlingMgr.h"
#include "BugstarInterface.h"
#include "BugstarMessage.h"
#include "VehicleModelInfo.h"
#include "AccidentManager.h"

// Boundary: CDirectory (0x541ba0-0x541de0); CRecordBuffer::SaveToFile (0x541d20) sits inside the run (unproven).
int FileRead(FILE* f, void* buf, int size);      // 0x5488f0
extern CCamShakeEntry_94 gCamTable_bfc0c0_5235[6];                  // 0xbfc0c0: six CCamShakeEntry_94 entries (see 0x51a240; the static initializer's count)
int FileWrite(FILE* f, const void* buf, int size); // 0x548910
FILE* FileOpen(const char* name, const char* mode); // 0x5488a0
int FileRead(FILE* f, void* buf, int size);     // 0x5488f0
int FileClose(FILE* f);                             // 0x548970
unsigned HashKeyUpper(const char* s); // 0x54d090 (crc of the uppercased name)

// 0x541ba0 target: ??0CDirectory@@QAE@XZ
CDirectory::CDirectory() {
    count = 0;
    capacity = 0;
    entries = 0;
}

// 0x541bb0 target: ??0CDirectory@@QAE@H@Z
CDirectory::CDirectory(int cap) {
    capacity = cap;
    count = 0;
    entries = new CDirEntry[cap];
    owns = true;
}

// 0x541bf0
CDirectory::~CDirectory() {
    if (entries && owns)
        operator delete((void*)entries);
}

// 0x541c10
void CDirectory::Init(int n, CDirEntry* e) {
    count = 0;
    capacity = n;
    entries = e;
    owns = false;
}

// 0x541c30
void CDirectory::Add(const CDirEntry* e) {
    if (count < capacity) {
        entries[count++] = *e;
        return;
    }
    printf("Too many objects without modelinfo structures\n");
}

// reads a directory file: 4-byte version, count, the entries
// 0x541c70
void CDirectory::ReadDirFile(const char* name) {
    FILE* f = FileOpen(name, "rb");
    char ver[5] = {0};
    int n;
    FileRead(f, ver, 4);
    FileRead(f, &n, 4);
    while (n--) {
        CDirEntry e;
        FileRead(f, &e, 0x20);
        if (count < capacity)
            entries[count++] = e;
        else
            printf("Too many objects without modelinfo structures\n");
    }
    FileClose(f);
}

// 0x541d20
bool CRecordBuffer::SaveToFile(const char* fileName) {
    FILE* file = FileOpenWrite(fileName);
    int written = (int)(FileWrite(file, records, count << 5));
    FileClose(file);
    return written == (int)(count << 5);
}

// 0x541de0
bool CDirectory::FindItem_541de0(unsigned key, int* offset, int* size) {
    for (int i = 0; i < count; i++) {
        if (key == HashKeyUpper(entries[i].name)) {
            *size = entries[i].streamingSize;
            *offset = entries[i].offset;
            return true;
        }
    }
    return false;
}
