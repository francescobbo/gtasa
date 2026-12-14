// Boundary: unproven: objmap medium; the game file and work-directory helpers (fopen/fread wrappers, SetDir, gCurrentDir) at 0x548680-0x548a00
#include "Common.h"
#include "ShadowLights.h"
#include "ColourSet_577.h"
#include "RwFileFunctions.h"
#include "CColFileHeader.h"
#include "ColPoint.h"
#include "Maths.h"
#include "Rect.h"
#include "Pickups.h"
#include "Darkel.h"
#include "TheScriptsData.h"
#include "Sprite2d.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "AudioZones.h"
#include "RealTimeShadowManager.h"
#include "App.h"
#include "Text.h"
#include "Pad.h"
#include "AudioEngine.h"
#include "TaskManager.h"
#include "PedIntelligence.h"
#include "AudioEngine.h"
#include "Camera.h"
#include "Ped.h"
#include "Physical.h"
#include "Vehicle.h"
#include "PlayerPed.h"
#include "Automobile.h"
#include <new>
#include "Task.h"
#include "RGBA.h"
#include "PathFind.h"
#include "FxManager.h"
#include "BreakManager.h"
#include "InteriorMgr.h"
#include "ProcObjMan.h"
#include "WaterCreatureManager.h"
#include "Object.h"
#include "ColModel.h"
#include "ColData.h"
#include "Vector2D.h"
#include "Fire.h"
#include "VehicleModelInfo.h"
#include "EntryInfoNode.h"
#include "EntryInfoList.h"
#include "FireMgr.h"
#include "Vector.h"
#include "World.h"
#include "Fx.h"
#include "RpAtomic.h"
#include "ColData.h"
#include "DamageMgr.h"
#include "PedIntelligence.h"
#include "TaskManager.h"
#include "Pad.h"
#include "Cam.h"
#include "PtrVec.h"
#include "LoadMonitor.h"
#include <math.h>
#include <string.h>
#include <direct.h>
#include <stdio.h>
#include <ctype.h>
#include <windows.h>
#include <d3d9.h>
#include <dinput.h>
#include "RwGlobals.h"
#include "BaseModelInfo.h"
#include "StaticObjects.h"
#include "RwCamera.h"
#include "Timer.h"
#include "Zone.h"
#include "TimeInfo.h"
#include "IkMgr.h"
#include "MenuMgr.h"
#include "InterestingEvents.h"
#include "Im3DVertex.h"
#include "DataGlobalsC.h"
#include "OnscreenTimer.h"
#include "AEAudioGameState.h"
#include "List.h"
#include "Pools.h"
#include "PlayerInfo.h"
#include "PsGlobal.h"
#include "KeyboardState.h"
#include "MouseState.h"
#include "FileObjectInstance.h"
#include "ColPool.h"
#include "ControllerState.h"
#include "ControllerConfig.h"
#include "IKBone.h"
#include <vector>
#include "PtrListDouble.h"
#include "ControllerCameraDrafts.h"
#include "rw_api.h"
#include "TextFunctions.h"
#include "RwHelpers.h"
#include "FileIO.h"
class CEntity;
class CPed;
extern float gLODDistance;                                   // 0xccef24
float Func_734240();                                   // 0x734240
extern float gAspectRatio;                                 // 0xccef30
int RsCameraBeginUpdate(RwCamera* cam);                    // 0x6372a0
void Sprite2dInitPerFrame();                                           // 0x756aa0
void Func_541b70();                                                    // 0x541b70
void Func_761290();                                                    // 0x761290
void ShowFrame(RwCamera* cam);                                           // 0x637290
extern int gScreenH;                                                   // 0xca3db4
void Func_7612a0();         // 0x7612a0
float Func_734240();         // 0x734240
void Sprite2dInitPerFrame(); // 0x756aa0
extern CAudioEngine AudioEngine;               // 0x93c998
int RsCameraBeginUpdate(RwCamera* cam);                    // 0x6372a0: begin frame
void Func_7612a0();                                    // 0x7612a0
void FontRender();                                     // 0x737b80
void Func_541b70();                                    // 0x541b70
void Func_761290();                                    // 0x761290
void ShowFrame(RwCamera* cam);                           // 0x637290: show raster
extern float gAspectRatio;                                 // 0xccef30: aspect ratio
extern int gScreenH;                                             // 0xca3db4
extern CAudioEngine AudioEngine;                          // 0x93c998
extern int gScreenH;                         // 0xca3db4
void FontRender();                        // 0x737b80
extern char gCutsceneRunning;               // 0xbd6f3d
extern float gTimeStep; // 0xc0fd50
extern float gTimeStep;        // 0xc0fd50
extern char gCutsceneRunning;            // 0xbd6f3d
extern int gScreenH;             // 0xca3db4
extern float gLODDistance;           // 0xccef24

char* GetUserFilesDir();        // 0x778fa0 (Entity/Vehicle/VehicleRender.cpp)

struct RwRect;



char gCurrentDir[128]; // 0xbfedc0 _getcwd + "\\"
char gWorkDir[128]; // 0xbfed40 gCurrentDir + subdirectory, chdir'ed to
// 0x548680
void Func_548680() {
    _getcwd(gCurrentDir, 128);
    strcat(gCurrentDir, "\\");
}

extern char gCurrentDir[128];   // 0xbfedc0: the game's start directory (the root of SetDir)
// changes into dir: a leading '\' starts from the root directory, otherwise relative to the current one
// 0x5486c0
void SetDir(const char* dir) {
    if (*dir == '\\') {
        strcpy(gWorkDir, gCurrentDir);
        dir++;
    }
    if (*dir) {
        strcat(gWorkDir, dir);
        if (dir[strlen(dir) - 1] != '\\')
            strcat(gWorkDir, "\\");
    }
    _chdir(gWorkDir);
}

// chdir to gCurrentDir + dir (with a trailing backslash); "" = back to gCurrentDir.
// 0x548760
void SetWorkDir(const char* dir) {
    strcpy(gWorkDir, gCurrentDir);
    if (*dir) {
        strcat(gWorkDir, dir);
        if (dir[strlen(dir) - 1] != '\\')
            strcat(gWorkDir, "\\");
    }
    _chdir(gWorkDir);
}

// chdir to the user files directory.
// 0x548800
void SetUserFilesWorkDir() {
    strcpy(gWorkDir, GetUserFilesDir());
    _chdir(gWorkDir);
}

// whole file into buf (null-terminated); its size or -1
// 0x548830
int FileLoad(const char* name, char* buf, int unused, const char* mode) {
    FILE* f = fopen(name, mode);
    if (!f)
        return -1;
    int n = 0, r;
    do {
        r = (int)fread(buf + n, 1, 0x4000, f);
        if (r < 0)
            return -1;
        n += r;
    } while (r == 0x4000);
    buf[n] = 0;
    fclose(f);
    return n;
}

// 0x5488a0 target: ?FileOpen@@YAPAU_iobuf@@PBD0@Z
__declspec(noinline) FILE* FileOpen(const char* name, const char* mode) { return fopen(name, mode); }

// 0x5488b0
FILE* FileOpenWrite(const char* name) { return fopen(name, "wb"); }

// 0x5488d0
FILE* FileOpenAppend(const char* name) { return fopen(name, "a"); }

// 0x5488f0
int FileRead(FILE* f, void* buf, int size) { return fread(buf, 1, size, f); }

// 0x548910
int FileWrite(FILE* f, const void* buf, int size) { return (int)fwrite(buf, 1, size, f); }

// fseek; true on failure.
// 0x548930
bool FileSeek(FILE* f, int offset, int origin) { return fseek(f, offset, origin) ? true : false; }

// fgets; true if a line was read.
// 0x548950 target: ?FileReadLine@@YA_NPAU_iobuf@@PADH@Z
__declspec(noinline) bool FileReadLine(FILE* f, char* buf, int size) { return fgets(buf, size, f) ? true : false; }

// 0x548970 target: ?FileClose@@YAHPAU_iobuf@@@Z
__declspec(noinline) int FileClose(FILE* f) { return fclose(f); }


// size of an open file; the position is kept
// 0x548980
int FileGetSize(FILE* f) {
    int pos = RwOsGetFileInterface()->ftell(f);
    RwOsGetFileInterface()->fseek(f, 0, SEEK_END);
    int size = RwOsGetFileInterface()->ftell(f);
    RwOsGetFileInterface()->fseek(f, pos, SEEK_SET);
    return size;
}

// 0x5489d0
int FileTell(FILE* stream) {
    return RwOsGetFileInterface()->ftell(stream);
}

// 0x548a00
int FileError(FILE* stream) { return ferror(stream); }

// rounds up

// Constant-return routines retained by retail; original owning type is unestablished.
// 0x548a10
unsigned Func_548a10() { return 0; }

// 0x548a20
unsigned Func_548a20() { return 0; }

// 0x548a30
char Func_548a30() { return 0; }

// 0x548a40
unsigned Func_548a40() { return 0; }

// 0x548a50
char Func_548a50() { return 0; }
