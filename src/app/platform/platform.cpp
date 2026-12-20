#include <windows.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include <math.h>
#include "PtrListDouble.h"
#include "PointList.h"
#include "AEAudioGameState.h"
#include "ViewPreset.h"
#include "RwFileFunctions.h"
#include "CPointListOwner.h"
#include "rw_api.h"

// Unit 0x637310-0x638000 (split from Entity/Ped/PlayerPedControl.cpp; start: medium objmap boundary): platform event
// dispatcher used by WinMain (message ids 0x15..0x26 from WinMain's calls), its handlers and the settings block at 0xca3dac.
int AppEventHandler(int msg, void* arg);      // 0x54f000: game-side handler, 2 = not handled
int SelectVideoDevice();                // 0x77a220
void psTerminate();                     // 0x779910
int Func_77b340();                      // 0x77b340
RwMemoryFunctions* psGetMemoryFunctions();       // 0x779510
int psInstallFileSystem();                      // 0x779520: returns 1
void psNativeTextureSupport();                     // 0x779530
RwBool RsRwInitialize(HWND hWnd);             // 0x637b20 (below)

// Block of globals at 0xca3dac (see SingleInstance.cpp); names from usage only.
extern const char* gWindowTitle; // 0xca3dac
extern int gScreenH;             // 0xca3db4 (height?)
extern int gMaxFPS;        // 0xca3db8 (frame rate? WinMain's timer is 1000 / this)
extern int gQuitFlag;             // 0xca3dbc quit flag
int gKeyboardInputDeviceType; // 0xca3dc4 name: Android RsInitialize RsGlobal.keyboard.inputDeviceType (= rsKEYBOARD 0)
int gMouseInputDeviceType; // 0xca3dd0 name: Android RsInitialize RsGlobal.mouse.inputDeviceType (= rsMOUSE 1)
int gPadInputDeviceType; // 0xca3ddc name: Android RsInitialize RsGlobal.pad.inputDeviceType (= rsPAD 2)
int gVmsFlag = 1; // 0x946604 , cleared by the "-vms" command-line option

typedef int (*InputHandler)(int event, void* param);
int gKeyboardHandlerSet; // 0xca3dc8 keyboard handler set
InputHandler gKeyboardHandler; // 0xca3dcc keyboard handler
int gMouseHandlerSet; // 0xca3dd4 mouse handler set
InputHandler gMouseHandler; // 0xca3dd8 mouse handler
int gPadHandlerSet; // 0xca3de0 pad handler set
InputHandler gPadHandler; // 0xca3de4 pad handler


int RsEventHandler(int msg, void* arg);
char* CopyPathWithBackslashes_779460(const char* path); // 0x779460
float gXaxis[3] = {1.0f}; // 0x9465d0 (see below) name: Android skeleton.cpp static Xaxis
float gYaxis[3] = {0.0f, 1.0f}; // 0x9465dc (see below) name: Android skeleton.cpp static Yaxis
char Func_779500();                            // 0x779500
float gZaxis[3] = {0.0f, 0.0f, 1.0f}; // 0x9465e8 name: Android skeleton.cpp static Zaxis
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; the header is Android's handlingMgr.h: static const GAME_ACCELERATION_CONST).
float gGameAccelerationConst_platform1 = 0.0004f; // 0x9463c4
// 0x89be70 target: ??__EgGameAccelerationConstX10_platform1@@YAXXZ
float gGameAccelerationConstX10_platform1 = gGameAccelerationConst_platform1 * 10.0; // 0xca3d9c
float gGameAccelerationConst_platform2 = 0.0004f; // 0x946614
// 0x89be90 target: ??__EgGameAccelerationConstX10_platform2@@YAXXZ
float gGameAccelerationConstX10_platform2 = gGameAccelerationConst_platform2 * 10.0; // 0xca3e00
float gGameAccelerationConst_platform3 = 0.0004f; // 0x946628
// 0x89bec0 target: ??__EgGameAccelerationConstX10_platform3@@YAXXZ
float gGameAccelerationConstX10_platform3 = gGameAccelerationConst_platform3 * 10.0; // 0xca48fc
float gGameAccelerationConst_platform4 = 0.0004f; // 0x94663c
// 0x89bee0 target: ??__EgGameAccelerationConstX10_platform4@@YAXXZ
float gGameAccelerationConstX10_platform4 = gGameAccelerationConst_platform4 * 10.0; // 0xca4900
extern int gMouseHandlerSet;          // 0xca3dd4
extern InputHandler gMouseHandler; // 0xca3dd8
extern int gPadHandlerSet;          // 0xca3de0
extern InputHandler gPadHandler; // 0xca3de4
// 0x89beb0 target: ??__EgList@@YAXXZ
// 0x89dd30 target: ??__FgList@@YAXXZ
CPtrListDouble gList; // 0xca3e04 (Entity/Ped/PedSlots.cpp: the entities near the player, refreshed every 8 frames)
int gGlobalDraft_946600 = -1; // 0x946600
int g_ca3dec; // 0xca3dec
CViewPreset* gViewPresets; // 0xca3de8
extern float gXaxis[3];                                                         // 0x9465d0 (rotation axis)
extern float gYaxis[3];                                                         // 0x9465dc (rotation axis)
RwImage* psGrabScreen(RwCamera* camera); // 0x7792a0
void LayoutBulkCall_7794e0(void* p); // 0x7794e0
// Linked list of records at 0xca3de8 (count at 0xca3dec): frees each record and its +0x1c buffer.
extern int g_ca3dec; // 0xca3dec
int ShowWarningMessageBox(const char* text); // 0x7791d0
void Func_637990(const char* text); // 0x637990 (ErrorMessageBox.cpp)
int ShowErrorMessageBox(const char* text); // 0x7791b0

// Input device handler: 0 keyboard, 1 mouse, 2 pad (from the handlers registered by 0x7780e0).
// 0x637310
int SetInputHandler(int device, InputHandler h) {
    switch (device) {
        case 0:
            gKeyboardHandler = h;
            gKeyboardHandlerSet = 1;
            return 1;
        case 1:
            gMouseHandler = h;
            gMouseHandlerSet = 1;
            return 1;
        case 2:
            gPadHandler = h;
            gPadHandlerSet = 1;
            return 1;
    }
    return 0;
}

// Internal event-1 adapter; the native copy takes its argument in EAX.
// 0x637360
static int Func_637360(void* arg) {
    RsEventHandler(2, arg);
    return 1;
}

// Command-line option "-vms": clears 0x946604. Argument in eax (file-local convention).
// name: Android skeleton rsPreInitCommandLine ("-vms")
// 0x637380
static int rsPreInitCommandLine(const char* arg) {
    if (strcmp(arg, "-vms") == 0) {
        gVmsFlag = 0;
        return 1;
    }
    return 0;
}

// sends a keyboard event to the keyboard handler (2 = not handled)
// 0x6373c0
int SendKeyboardEvent(int msg, void* arg) {
    if (gKeyboardHandlerSet)
        return gKeyboardHandler(msg, arg);
    return 2;
}

// 0x6373e0
int SendKeyboardEvent_6373e0(int msg, void* arg) {
    if (gMouseHandlerSet)
        return gMouseHandler(msg, arg);
    return 2;
}

// name: Android skeleton RsPadEventHandler
// 0x637400
int RsPadEventHandler(int msg, void* arg) {
    if (gPadHandlerSet)
        return gPadHandler(msg, arg);
    return 2;
}

// 0x637430
char* Func_637430(const char* path) {
    return CopyPathWithBackslashes_779460(path);
}

// name: Android skeleton RsRwTerminate
// 0x637440
void RsRwTerminate() {
    RwEngineStop();
    RwEngineClose();
    RwEngineTerm();
}

// Defaults of the settings block: title, 640x480, 30, flags.
// name: Android skeleton RsInitialize ("GTA: San Andreas")
// 0x637460
int RsInitialize() {
    gWindowTitle = "GTA: San Andreas";
    gScreenW = 640;
    gScreenH = 480;
    gMaxFPS = 30;
    gQuitFlag = 0;
    gKeyboardInputDeviceType = 0;
    gKeyboardHandler = 0;
    gKeyboardHandlerSet = 0;
    gMouseInputDeviceType = 1;
    gMouseHandler = 0;
    gMouseHandlerSet = 0;
    gPadInputDeviceType = 2;
    gPadHandler = 0;
    gPadHandlerSet = 0;
    return Func_77b340();
}

// 0x6374d0
// Draft: string calls go through DAT_00d23664 slots, assumed to be strcpy/strlen/strcat/sprintf (unverified).
int Func_6374d0(const char* param_1) {
    unsigned char sep = Func_779500(); // unsigned: the original passes it with movzx (0x637592)
    char name[1024];
    char name2[1024];
    char local_93f584[16];
    strcpy(name, param_1);
    int len = (int)strlen(name);
    int i = len;
    while (i > 0 && name[i - 1] != '.')
        --i;
    if (i > 0) { // last '.' found: cut the name there as "<sep>;"
        name[i - 1] = sep;
        name[i] = ';';
        name[i + 1] = '\0';
    }
    strcpy(name2, param_1);
    i = (int)strlen(name2);
    while (i > 0 && name2[i - 1] != sep)
        --i;
    if (i > 0)
        name2[i] = '\0';
    sprintf(local_93f584, "textures%c", sep);
    strcat(name, name2);
    strcat(name, local_93f584);
    RwImageSetPath(name);
    return 1;
}

// 0x6377a0
// Draft: the original takes its object (eax), the vector out (edi) and the float out (ebx) in registers;
// they are parameters here, so this is not matchable as written (register ABI unresolved).
void Func_6377a0(RwCamera* obj, float* param_1, float* outVec, float* outFloat) {
    RwMatrix* ltm = RwFrameGetLTM(obj->object.object.parent);
    outVec[0] = ltm->pos.x;
    outVec[1] = ltm->pos.y;
    outVec[2] = ltm->pos.z;
    float fVar1 = ltm->at.z * gYaxis[2] + ltm->at.y * gYaxis[1] + ltm->at.x * gYaxis[0];
    float local_8 = 1.0f;
    if (fVar1 <= 1.0f) {
        local_8 = fVar1;
        if (fVar1 < -1.0f)
            local_8 = -1.0f;
    }
    float local_c = acos(local_8); // 0x854db0 = __CIacos (tools/exe/build.py)
    *param_1 = (float)90.0 - (local_c * (float)180.0) / (float)3.1415927410125732;
    float v[3];
    v[0] = ltm->at.x - local_8 * gYaxis[0];
    v[1] = ltm->at.y - gYaxis[1] * local_8;
    v[2] = ltm->at.z - local_8 * gYaxis[2];
    RwV3dNormalize((RwV3d *)v, (const RwV3d *)v);
    float d2 = gZaxis[1] * v[1] + gZaxis[0] * v[0] + gZaxis[2] * v[2];
    float c2 = 1.0f;
    if (d2 <= 1.0f) {
        c2 = d2;
        if (d2 < -1.0f)
            c2 = -1.0f;
    }
    double t = acos(c2);
    fVar1 = ((float)t * (float)180.0) / (float)3.1415927410125732;
    *outFloat = fVar1;
    float dot = gXaxis[2] * v[2] + gXaxis[0] * v[0] + gXaxis[1] * v[1];
    if ((float)0.0 <= dot)
        return;
    *outFloat = -fVar1;
}

// Dispatcher: the game-side handler first; what it leaves (2) is handled here. 0x1e also sets the
// quit flag.
// 0x637a10
int RsEventHandler(int msg, void* arg) {
    int r = AppEventHandler(msg, arg);
    if (msg == 0x1e)
        gQuitFlag = 1;
    if (r != 2)
        return r;
    switch (msg) {
        case 0x17: r = SelectVideoDevice() != 0; break;
        case 0x01: r = Func_637360(arg); break;
        case 0x03:
        case 0x0a: r = 1; break;
        case 0x25: r = rsPreInitCommandLine((const char*)arg) != 0; break;
        case 0x16: RsRwTerminate(); r = 1; break;
        case 0x15: r = RsRwInitialize((HWND)arg) != 0; break;
        case 0x19: psTerminate(); r = 1; break;
        case 0x18: r = RsInitialize() != 0; break;
        default: r = 2; break;
    }
    return r;
}

// 0x637fd0
CPointListOwner* CPointListOwner::Func_637fd0() {
    ((CPointList*)this)->Empty();
    return this;
}

// name: Android skeleton RsRwInitialize
// 0x637b20
RwBool RsRwInitialize(HWND hWnd) {
    RwEngineOpenParams param;

    if (!RwEngineInit(psGetMemoryFunctions(), 0, 0x400000))
        return 0;

    RsEventHandler(3, 0);
    psInstallFileSystem();
    if (!RsEventHandler(9, 0))
        return 0;
    if (!RsEventHandler(4, 0))
        return 0;

    param.displayID = hWnd;
    if (!RwEngineOpen(&param)) {
        RwEngineTerm();
        return 0;
    }

    // Separate failure paths keep the shared cleanup before the success block in MSVC.
    if (!RsEventHandler(0x17, hWnd)) {
        RwEngineClose();
        RwEngineTerm();
        return 0;
    }

    if (!RwEngineStart()) {
        RwEngineClose();
        RwEngineTerm();
        return 0;
    }

    RsEventHandler(0xa, 0);
    psNativeTextureSupport();
    RwTextureSetMipmapping(1);
    RwTextureSetAutoMipmapping(1);
    return 1;
}


// 0x637600
unsigned int GlobalBulkCall_637600(RwCamera* param_1, int param_2) {
    if (param_1 == 0 || g_ca3dec == 0 || param_2 >= g_ca3dec || param_2 < 0)
        return 0;
    int count = g_ca3dec - param_2 - 1;
    CViewPreset* node = gViewPresets;
    RwFrame* frame = param_1->object.object.parent;
    gGlobalDraft_946600 = param_2;
    // Walk to the node at index param_2 (stops early at the end of the list).
    for (; count > 0 && node; --count)
        node = node->next;

    RwFrameSetIdentity(frame);
    RwFrameRotate(frame, (const RwV3d *)gXaxis, -node->values[3], (RwOpCombineType)0);
    RwFrameRotate(frame, (const RwV3d *)gYaxis, node->values[4], (RwOpCombineType)2);
    RwFrameTranslate(frame, (const RwV3d *)node->values, (RwOpCombineType)2);
    RwFrameUpdateObjects(frame);
    RwCameraSetNearClipPlane(param_1, node->values[5]);
    RwCameraSetFarClipPlane(param_1, node->values[6]);
    return 1;
}

// 0x6376d0
int Func_6376d0(RwCamera* param_1) {
    unsigned int uVar1;

    if ((param_1 != 0) && (g_ca3dec != 0)) {
        gGlobalDraft_946600 = gGlobalDraft_946600 + 1;
        if (gGlobalDraft_946600 >= g_ca3dec) {
            gGlobalDraft_946600 = 0;
        }
        uVar1 = GlobalBulkCall_637600(param_1, (int)gGlobalDraft_946600);
        return uVar1 != 0;
    }
    return false;
}

// 0x637710
int Func_637710(RwCamera* param_1) {
    unsigned int uVar1;

    if ((param_1 != 0) && (g_ca3dec != 0)) {
        gGlobalDraft_946600 = gGlobalDraft_946600 + -1;
        if (gGlobalDraft_946600 < 0) {
            gGlobalDraft_946600 = g_ca3dec + -1;
        }
        uVar1 = GlobalBulkCall_637600(param_1, (int)gGlobalDraft_946600);
        return uVar1 != 0;
    }
    return false;
}

// 0x637420
void Func_637420(void* param_1) {
    LayoutBulkCall_7794e0(param_1);
    return;
}

// 0x637980
RwImage* RsGrabScreen(RwCamera* camera) {
    return psGrabScreen(camera);
}

// 0x637750
int Func_637750() {
    CViewPreset* node = gViewPresets;
    while (node) {
        CViewPreset* next = node->next;
        if (node->name)
            RwFree(node->name);
        RwFree(node);
        node = next;
    }
    gViewPresets = 0;
    g_ca3dec = 0;
    return 1;
}

// Same as Func_637990 with the warning box.
// 0x6379d0
void Func_6379d0(const char* text) {
    int local = 0x420;
    if (gKeyboardHandlerSet)
        gKeyboardHandler(0x1d, &local);
    ShowWarningMessageBox(text);
}

// 0x637c00
// Draft: the original's interface slots 0xf0..0x130 are taken as CRT sprintf/strlen/strcpy/strcat/sscanf.
bool Func_637c00() {
    Func_637750();
    gGlobalDraft_946600 = -1;
    RwFileFunctions* iface = RwOsGetFileInterface();
    if (!iface)
        return g_ca3dec != 0;
    char* path = CopyPathWithBackslashes_779460("./views.txt");
    void* file = iface->fopen(path, "r");
    LayoutBulkCall_7794e0(path);
    if (file) {
        char line[1024];
        char name[64];
        float fv[7];
        int n = iface->fgets(line, 0x3ff, file);
        while (n != 0) {
            char* s = line;
            char* d = line;
            for (; *s; ++s)
                if (isprint((unsigned char)*s))
                    *d++ = *s;
            *d = '\0';
            // format string in the binary is unterminated after "%[^" (kept as found)
            int cnt = sscanf(line, "%f%f%f%f%f%f%f %[^", &fv[0], &fv[1], &fv[2], &fv[3], &fv[4], &fv[5], &fv[6], name);
            if (cnt > 6) {
                if (cnt == 7)
                    sprintf(name, "%s%d", "View", g_ca3dec);
                CViewPreset* rec = (CViewPreset*)RwMalloc(sizeof(CViewPreset), 0);
                if (!rec) {
                    Func_637990("Out of memory - not all preset views loaded");
                    return false;
                }
                float* f = rec->values;
                for (int k = 0; k < 7; ++k)
                    f[k] = fv[k];
                char* nm = (char*)RwMalloc((int)strlen(name) + 1, 0);
                rec->name = nm;
                if (!nm) {
                    Func_637990("Out of memory - not all preset views loaded");
                    RwFree(rec);
                    return false;
                }
                strcpy(nm, name);
                g_ca3dec = g_ca3dec + 1;
                rec->next = gViewPresets;
                gViewPresets = rec;
            }
            n = iface->fgets(line, 0x3ff, file);
        }
        iface->fclose(file);
    }
    return g_ca3dec != 0;
}

// Func_637990 (ErrorMessageBox.cpp) written out here: the original inlines its body into 0x637e30
static __forceinline void PresetViewError_637e30(const char* text) {
    int local = 0x420;
    if (gKeyboardHandlerSet)
        gKeyboardHandler(0x1d, &local);
    ShowErrorMessageBox(text);
}

// 0x637e30
// Draft: writes one preset view line for obj (floats at +0x80/+0x84 plus the vector from 0x6377a0)
// to views.txt, then appends the record via 0x637c00 (reload) and 0x637600 (count fixup).
int Func_637e30(RwCamera* obj) {
    int result = 0;
    RwFileFunctions* iface = RwOsGetFileInterface();
    if (!iface)
        return 0;
    char* path = CopyPathWithBackslashes_779460("./views.txt");
    void* file = iface->fopen(path, "a");
    LayoutBulkCall_7794e0(path);
    if (!file) {
        PresetViewError_637e30("Cannot open preset view file");
        return result;
    }
    float pos[3];
    float local_4;
    float local_10;
    Func_6377a0(obj, &local_4, pos, &local_10);
    char buf[1024];
    sprintf(buf, "%0.6f %0.6f %0.6f  %0.6f %0.6f  %0.6f %0.6f %s%d\n", (double)pos[0], (double)pos[1], (double)pos[2], (double)local_4,
            (double)local_10, (double)obj->nearPlane,
            (double)obj->farPlane, "View", g_ca3dec);
    strlen(buf); // +0x120 slot of the original (strlen per TxdStreamRead.cpp); result unused
    if (iface->fputs(buf, file) < 1) {
        PresetViewError_637e30("Cannot write to preset view file");
        result = 0;
    } else {
        result = Func_637c00();
        if (result != 0)
            GlobalBulkCall_637600(obj, g_ca3dec - 1);
    }
    iface->fclose(file);
    return result;
}

// Separate retail leaf entries return incoming ECX without accessing storage.
// The fastcall adapters preserve observed ABI; original class ownership is unestablished.
// 0x637ff0
void* __fastcall Func_637ff0(void* self) { return self; }
