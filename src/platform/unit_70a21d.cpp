// Unit row 0x70a21d-0x77aab0 (no RTTI; boundaries not determined): small Windows API wrappers.
// Names from the API semantics (comment on each); the rest of the row is not reconstructed yet.
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include "Pool.h"
#include <stdlib.h>
#include <string.h>

// Same objects as in unit_77aab0.cpp (shared header once unit_77c230.cpp is finished).
struct CStruct_ca3dc0 {
    HWND hWnd; // +0x0
};
extern const char*     gWindowTitle; // 0xca3dac
extern CStruct_ca3dc0* gp_ca3dc0;    // 0xca3dc0

// ---- Rockstar's RenderWare plugins (ids 0x253f2xx). The register calls are RenderWare 3.6 library
// code: (size, id, ctor, dtor, copy) like Rp*RegisterPlugin, (id, read, write, getSize) like
// Rp*RegisterPluginStream; which object type each one is for is not established.
typedef void* (*PluginCB)(void* obj, int offset, int size);
int Func_825a70(int size, unsigned id, PluginCB ctor, PluginCB dtor, PluginCB copy); // 0x825a70
int Func_83bdd0(unsigned id, void* read, void* write, void* getSize);               // 0x83bdd0
int Func_780590(int size, unsigned id, PluginCB ctor, PluginCB dtor, PluginCB copy); // 0x780590
int Func_7805c0(int size, unsigned id, PluginCB ctor, PluginCB dtor, PluginCB copy); // 0x7805c0
int Func_7805f0(unsigned id, void* read, void* write, void* getSize);               // 0x7805f0
int Func_828450(int size, unsigned id, PluginCB ctor, PluginCB dtor, PluginCB copy); // 0x828450
void* Func_763c20(void*, int, int); // 0x763c20
void* Func_763c40(void*, int, int); // 0x763c40
void  Func_763c60();                // 0x763c60
void  Func_763c90();                // 0x763c90
void* Func_765c20(void*, int, int); // 0x765c20
void* Func_765c40(void*, int, int); // 0x765c40
void* Func_765c50(void*, int, int); // 0x765c50
extern int gPlugin_d13c6c; // 0xd13c6c
extern int gPlugin_94d868; // 0x94d868
extern int gPlugin_d14024; // 0xd14024
extern int gPlugin_94d87c; // 0x94d87c
extern int gPlugin_94d880; // 0x94d880
extern int gPlugin_94d884; // 0x94d884

int Func_781560(int size, unsigned id, PluginCB ctor, PluginCB dtor, PluginCB copy); // 0x781560
int Func_781590(unsigned id, void* read, void* write, void* getSize);               // 0x781590
void* Func_729820(void*, int, int); // 0x729820
void* Func_72a070(void*, int, int); // 0x72a070
void* Func_729840(void*, int, int); // 0x729840
void Func_729860(); // 0x729860
void Func_729d60(); // 0x729d60
void Func_729d70(); // 0x729d70
extern int gPlugin_cc60d0; // 0xcc60d0

// Plugin 0x253f2f8 (4 bytes) with stream callbacks.
// 0x72a160
bool Func_72a160() {
    gPlugin_cc60d0 = Func_781560(4, 0x253f2f8, Func_729820, Func_72a070, Func_729840);
    Func_781590(0x253f2f8, Func_729860, Func_729d60, Func_729d70);
    return gPlugin_cc60d0 != -1;
}

extern DWORD g_lastPhysUsed; // 0xd137ac, previous result of GetPhysMemoryUsedDelta

// GlobalMemoryStatus: physical memory in use (total - available) minus the value of the previous call.
// 0x761d40
int GetPhysMemoryUsedDelta() {
    MEMORYSTATUS ms;
    GlobalMemoryStatus(&ms);
    DWORD used = ms.dwTotalPhys - ms.dwAvailPhys;
    int delta = used - g_lastPhysUsed;
    g_lastPhysUsed = used;
    return delta;
}

// ---- Plugin 0x253f2fe: a 0x18-byte name string (callbacks below, then the registration).
void* Func_821340(void* stream, const void* buf, int len); // 0x821340 (RenderWare): stream write
void* Func_8211e0(void* stream, void* buf, int len);       // 0x8211e0 (RenderWare): stream read
extern char* gRwEngineInstance; // 0xd23664: +0x120 strlen

// ctor: empty string.
// 0x763a90
void* Func_763a90(void* obj, int, int) {
    if (gPlugin_d13c6c > 0)
        ((char*)obj)[gPlugin_d13c6c] = 0;
    return obj;
}

// 0x763ab0
void* Func_763ab0(void* obj, int, int) { return obj; }

// copy (dst, src).
// 0x763ac0
void* Func_763ac0(void* dst, int src, int) {
    strncpy((char*)dst + gPlugin_d13c6c, (char*)src + gPlugin_d13c6c, 0x17);
    return dst;
}

// stream write (stream, length, object).
// 0x763af0
void* Func_763af0(void* stream, int len, void* obj) {
    Func_821340(stream, (char*)obj + gPlugin_d13c6c, len);
    return stream;
}

// stream read (stream, length, object), NUL-terminated.
// 0x763b20
void* Func_763b20(void* stream, int len, void* obj) {
    char* name = (char*)obj + gPlugin_d13c6c;
    Func_8211e0(stream, name, len);
    name[len] = 0;
    return stream;
}

// stream size: the name's length.
// 0x763b50
int Func_763b50(void* obj) {
    char* name = (char*)obj + gPlugin_d13c6c;
    if (!name)
        return 0;
    return (*(int (**)(const char*))(gRwEngineInstance + 0x120))(name);
}

// Plugin 0x253f2fe (0x18 bytes) with stream callbacks.
// 0x763b80
int Func_763b80() {
    gPlugin_d13c6c = Func_825a70(0x18, 0x253f2fe, Func_763a90, Func_763ab0, Func_763ac0);
    Func_83bdd0(0x253f2fe, Func_763b20, Func_763af0, Func_763b50);
    return gPlugin_d13c6c != -1;
}

// Plugin 0x253f2f3 (4 bytes) with stream callbacks; -1 if the stream registration fails.
// 0x763ca0
int Func_763ca0() {
    gPlugin_94d868 = Func_780590(4, 0x253f2f3, Func_763c20, 0, Func_763c40);
    if (gPlugin_94d868 == -1)
        return 0;
    if (Func_7805f0(0x253f2f3, Func_763c60, 0, Func_763c90) < 0) {
        gPlugin_94d868 = -1;
        return 0;
    }
    return gPlugin_94d868 != -1;
}

// Growable list: capacity, two counters, data (starts with room for 16 ints).
struct CList_764a50 {
    int  capacity; // +0x0
    int  field_4;  // +0x4
    int  field_8;  // +0x8
    int* data;     // +0xc
};
struct CEntry_d13e58 {
    int          field_0; // +0x0: 0x65
    int          field_4; // +0x4: 100 * (index + 1); 0 for the last
    CList_764a50 list;    // +0x8
};
extern int           gField_d13c70;      // 0xd13c70
extern char          gField_94d86c;      // 0x94d86c
extern int           gField_d13c78;      // 0xd13c78
extern int           gField_d13c7c;      // 0xd13c7c
extern int           gField_d13c80;      // 0xd13c80
extern CList_764a50  gList_d13c84;       // 0xd13c84
extern CEntry_d13e58 gEntries_d13e58[17]; // 0xd13e58

// Resets the lists: one at 0xd13c84 and 17 entries (ids 100, 200, ... 1600, then 0).
// 0x764a50
void Func_764a50() {
    gField_d13c70 = 1;
    gField_94d86c = 1;
    gField_d13c78 = 0;
    gField_d13c7c = 0;
    gField_d13c80 = -1;
    gList_d13c84.data = new int[16];
    gList_d13c84.capacity = 0x10;
    gList_d13c84.field_8 = 0;
    gList_d13c84.field_4 = 0;
    int v = 100;
    for (int i = 0; i < 16; i++, v += 100) {
        gEntries_d13e58[i].field_0 = 0x65;
        gEntries_d13e58[i].field_4 = v;
        gEntries_d13e58[i].list.data = new int[16];
        gEntries_d13e58[i].list.capacity = 0x10;
        gEntries_d13e58[i].list.field_8 = 0;
        gEntries_d13e58[i].list.field_4 = 0;
    }
    gEntries_d13e58[16].field_0 = 0x65;
    gEntries_d13e58[16].field_4 = 0;
    gEntries_d13e58[16].list.data = new int[16];
    gEntries_d13e58[16].list.field_8 = 0;
    gEntries_d13e58[16].list.field_4 = 0;
    gEntries_d13e58[16].list.capacity = 0x10;
}

// Plugin 0x253f2f5 ctor: clears the int.
// 0x765c20
void* Func_765c20(void* obj, int, int) {
    *(int*)((char*)obj + gPlugin_d14024) = 0;
    return obj;
}

// dtor: nothing.
// 0x765c40
void* Func_765c40(void* obj, int, int) { return obj; }

// copy (dst, src): the int.
// 0x765c50
void* Func_765c50(void* dst, int src, int) {
    *(int*)((char*)dst + gPlugin_d14024) = *(int*)((char*)src + gPlugin_d14024);
    return dst;
}

// Plugin 0x253f2f5 (4 bytes).
// 0x765c70
bool Func_765c70() {
    gPlugin_d14024 = Func_828450(4, 0x253f2f5, Func_765c20, Func_765c40, Func_765c50);
    return gPlugin_d14024 != -1;
}

// Texture dictionary slots ("TexDictionary" pool, 0x766560), 12 bytes.
struct CTxdDef_766560 {
    void*    txd;      // +0x0
    short    field_4;  // +0x4
    short    parent;   // +0x6, -1 = none
    unsigned hash;     // +0x8, HashKeyUpper of the name
};
struct CTxdPool_766130 : ObjectPool<CTxdDef_766560> {
    CTxdPool_766130(int n, const char* name);
    bool ownsMemory; // +0x10
};

// Pool constructor for 12-byte slots (all free); the name is unused.
// 0x766130
CTxdPool_766130::CTxdPool_766130(int n, const char* name) {
    objects = (CTxdDef_766560*)operator new(n * sizeof(CTxdDef_766560));
    flags = (PoolFlags*)operator new(n);
    ownsMemory = true;
    size = n;
    firstFree = -1;
    for (int i = 0; i < n; i++) {
        flags[i].free = 1;
        flags[i].id = 0;
    }
}

unsigned HashKeyUpper(const char* s);   // 0x54d090 (unit_5483f0.cpp)
void Func_827d10(void* cb);             // 0x827d10 (RenderWare)
void Func_827d40(void* cb);             // 0x827d40 (RenderWare)
void Func_765d60();                     // 0x765d60
void Func_765d50();                     // 0x765d50
extern CTxdPool_766130* gTxdPool;       // 0xd14018
extern short            gTxdSlots[4];   // 0xd14010: four slots named "*"

// Creates the "TexDictionary" pool (5000) once, four "*" slots, and two RenderWare callbacks.
// 0x766560
void Func_766560() {
    if (!gTxdPool)
        gTxdPool = new CTxdPool_766130(5000, "TexDictionary");
    for (short* p = gTxdSlots; p < gTxdSlots + 4; p++) {
        CTxdDef_766560* d = gTxdPool->New();
        d->txd = 0;
        d->field_4 = 0;
        d->parent = -1;
        d->hash = HashKeyUpper("*");
        *p = (short)(d - gTxdPool->objects);
    }
    Func_827d10(Func_765d60);
    Func_827d40(Func_765d50);
}

// ---- Callbacks of plugins 0x253f200 (two shorts: -1, 0), 0x253f202 (an int), 0x253f201 (a
// function pointer and 0xff).
// 0x7667c0
void* Func_7667c0(void* obj, int, int) {
    *(short*)((char*)obj + gPlugin_94d87c) = -1;
    *(short*)((char*)obj + gPlugin_94d87c + 2) = 0;
    return obj;
}

// 0x7667f0
void* Func_7667f0(void* dst, int src, int) {
    *(short*)((char*)dst + gPlugin_94d87c) = *(short*)((char*)src + gPlugin_94d87c);
    *(short*)((char*)dst + gPlugin_94d87c + 2) = *(short*)((char*)src + gPlugin_94d87c + 2);
    return dst;
}

// 0x766820
void* Func_766820(void* obj, int, int) { return obj; }

// 0x766830
void* Func_766830(void* obj, int, int) {
    *(int*)((char*)obj + gPlugin_94d880) = 0;
    return obj;
}

// 0x766850
void* Func_766850(void* dst, int src, int) {
    *(int*)((char*)dst + gPlugin_94d880) = *(int*)((char*)src + gPlugin_94d880);
    return dst;
}

// 0x766870
void* Func_766870(void* obj, int, int) { return obj; }

// 0x766880
void* Func_766880(void* dst, int src, int) {
    *(int*)((char*)dst + gPlugin_94d884) = *(int*)((char*)src + gPlugin_94d884);
    return dst;
}

// 0x7668a0
void* Func_7668a0(void* obj, int, int) { return obj; }

void Func_767130(); // 0x767130

// 0x767570
void* Func_767570(void* obj, int, int) {
    *(void (**)())((char*)obj + gPlugin_94d884) = Func_767130;
    *(int*)((char*)obj + gPlugin_94d884 + 4) = 0xff;
    return obj;
}

// Plugins 0x253f200 (4 bytes), 0x253f202 (4), 0x253f201 (8); the second isn't checked.
// 0x7675a0
int Func_7675a0() {
    gPlugin_94d87c = Func_780590(4, 0x253f200, Func_7667c0, Func_766820, Func_7667f0);
    gPlugin_94d880 = Func_825a70(4, 0x253f202, Func_766830, Func_766870, Func_766850);
    gPlugin_94d884 = Func_7805c0(8, 0x253f201, Func_767570, Func_7668a0, Func_766880);
    return gPlugin_94d87c != -1 && gPlugin_94d884 != -1;
}

// Doubly linked list with sentinel nodes and a preallocated free list (names ours). Two instances:
// 12-byte data (0x768140, sorted by a float key: the sentinels' keys are set to 0 and 1e8) and
// 4-byte data (0x768240).
template <class T> struct CLinkNode_768140 {
    T                    data;
    CLinkNode_768140<T>* prev;
    CLinkNode_768140<T>* next;
};
template <class T> struct CLinkList_768140 {
    CLinkNode_768140<T>  usedHead, usedTail, freeHead, freeTail;
    CLinkNode_768140<T>* nodes;
    void Init(int n) {
        nodes = new CLinkNode_768140<T>[n];
        freeHead.next = &freeTail;
        freeTail.prev = &freeHead;
        usedHead.next = &usedTail;
        usedTail.prev = &usedHead;
        for (int i = n - 1; i >= 0; i--) {
            CLinkNode_768140<T>* p = &nodes[i];
            p->next = freeHead.next;
            freeHead.next->prev = p;
            p->prev = &freeHead;
            freeHead.next = p;
        }
    }
};
struct CData12_768140 { int a, b; float key; };
struct CSortedList_d14068 { CLinkList_768140<CData12_768140> list; int pad; }; // 0x58 bytes
extern CSortedList_d14068 gSortedLists_d14068[5]; // 0xd14068
extern CLinkList_768140<int> gList_d1421c;         // 0xd1421c

// 0x768140 target: ?Init@?$CLinkList_768140@UCData12_768140@@@@QAEXH@Z
// 0x768240 target: ?Init@?$CLinkList_768140@H@@QAEXH@Z

// Five sorted lists (20, 20, 200, 100, 50 nodes) with key range 0..1e8, one plain list (100).
// 0x768300
void Func_768300() {
    static const int sizes[5] = {20, 20, 200, 100, 50};
    for (int i = 0; i < 5; i++) {
        gSortedLists_d14068[i].list.Init(sizes[i]);
        gSortedLists_d14068[i].list.usedHead.data.key = 0.0f;
        gSortedLists_d14068[i].list.usedTail.data.key = 100000000.0f;
    }
    gList_d1421c.Init(100);
}

typedef int (*InputHandler)(int event, void* param);
int SetInputHandler(int device, InputHandler h); // 0x637310 (unit_627771.cpp)
int KeyboardHandler(int event, void* param);     // 0x777f30
int PadHandler(int event, void* param);          // 0x7780b0

// Event 4: keyboard and pad input handlers.
// 0x7780e0
int InstallInputHandlers() {
    SetInputHandler(0, KeyboardHandler);
    SetInputHandler(2, PadHandler);
    return 1;
}

// Empty (called first by 0x54b8c0).
// 0x7785f0
void Func_7785f0() {}

// Empty.
// 0x778600
void Func_778600() {}

struct CRange_778610 { void* lo; void* hi; };

// lo <= p < hi.
// 0x778610
int PtrInRange(void* p, CRange_778610* r) { return p >= r->lo && p < r->hi; }

class CPool_763530 {
public:
    void* Func_763530(unsigned size); // 0x763530
    void  Func_763960(void* mem, unsigned size, int a); // 0x763960
};
extern CPool_763530 gPool_d189f0; // 0xd189f0: small blocks (<= 0x800)
extern CPool_763530 gPool_d189a8; // 0xd189a8
extern CPool_763530 gPool_d18a38; // 0xd18a38
extern char gPoolMem_d19c28[];    // 0xd19c28

// Small sizes from the first pool, falling back to the second.
// 0x778630
void* PoolAlloc(unsigned size) {
    void* p;
    if (size > 0x800 || !(p = gPool_d189f0.Func_763530(size)))
        p = gPool_d189a8.Func_763530(size);
    return p;
}

// malloc; second argument (RenderWare's memory hint?) unused.
// 0x778660
void* MemAlloc(size_t size, int hint) { return malloc(size); }

// 0x778680
void MemFree(void* p) { free(p); }

// 0x778690
void* MemRealloc(void* p, size_t size, int hint) { return realloc(p, size); }

// 0x7786b0
void* MemCalloc(size_t n, size_t size, int hint) { return calloc(n, size); }

// 0x7786d0
void Func_7786d0() { gPool_d18a38.Func_763960(gPoolMem_d19c28, 0x4000, 0); }

// Empty.
// 0x7786f0
void Func_7786f0() {}

// Empty.
// 0x778700
void Func_778700() {}

// malloc(size + align), rounded up to a multiple of align (a power of two); the raw pointer is
// stored just below the result for FreeAligned. Third argument unused.
// 0x778710
void* MallocAligned(int size, int align, int unused) {
    char* raw = (char*)malloc(size + align);
    char* p = (char*)((int)(raw + align) & ~(align - 1));
    ((void**)p)[-1] = raw;
    return p;
}

// 0x778740
void FreeAligned(void* p) { free(((void**)p)[-1]); }

// Opens the path for reading with FILE_FLAG_BACKUP_SEMANTICS (works for directories); if that
// fails, CreateDirectoryA creates it.
// 0x778f60
void EnsureDirectoryExists(const char* path) {
    HANDLE h = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                           FILE_FLAG_BACKUP_SEMANTICS | FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE) {
        CreateDirectoryA(path, NULL);
        return;
    }
    CloseHandle(h);
}

extern char gUserFilesDir[256];  // 0xd1deb0
extern char gGalleryDir[256];    // 0xd1ddb0
extern char gUserTracksDir[256]; // 0xd1dcb0

// "My Documents" (Explorer Shell Folders\Personal) + "\\GTA San Andreas User Files", created if
// missing, plus its "\\Gallery" and "\\User Tracks" subfolders; "data" if the registry lookup fails.
// 0x778fa0
char* GetUserFilesDir() {
    HKEY key = NULL;
    DWORD type, size;
    if (RegOpenKeyExA(HKEY_CURRENT_USER, "Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Shell Folders",
                      0, KEY_READ, &key) == ERROR_SUCCESS) {
        size = 256;
        if (RegQueryValueExA(key, "Personal", NULL, &type, (BYTE*)gUserFilesDir, &size) == ERROR_SUCCESS) {
            RegCloseKey(key);
            strcat(gUserFilesDir, "\\GTA San Andreas User Files");
            EnsureDirectoryExists(gUserFilesDir);
            strcpy(gGalleryDir, gUserFilesDir);
            strcat(gGalleryDir, "\\Gallery");
            EnsureDirectoryExists(gGalleryDir);
            strcpy(gUserTracksDir, gUserFilesDir);
            strcat(gUserTracksDir, "\\User Tracks");
            EnsureDirectoryExists(gUserTracksDir);
            return gUserFilesDir;
        }
        RegCloseKey(key);
    }
    strcpy(gUserFilesDir, "data");
    return gUserFilesDir;
}

// SetWindowTextA on the main window (the HWND used by IsAlreadyRunning).
// 0x779190
void SetMainWindowText(const char* text) { SetWindowTextA(gp_ca3dc0->hWnd, text); }

// MessageBoxA with the window title as caption, MB_ICONERROR | MB_TASKMODAL | MB_TOPMOST.
// 0x7791b0
int ShowErrorMessageBox(const char* text) { return MessageBoxA(NULL, text, gWindowTitle, MB_ICONERROR | MB_TASKMODAL | MB_TOPMOST); }

// Same with MB_ICONWARNING.
// 0x7791d0
int ShowWarningMessageBox(const char* text) { return MessageBoxA(NULL, text, gWindowTitle, MB_ICONWARNING | MB_TASKMODAL | MB_TOPMOST); }

// timeGetTime with the timer resolution raised to its minimum period around the call.
// 0x779260
DWORD GetTimeMsPrecise() {
    TIMECAPS tc;
    timeGetDevCaps(&tc, sizeof(tc));
    timeBeginPeriod(tc.wPeriodMin);
    DWORD t = timeGetTime();
    timeEndPeriod(tc.wPeriodMin);
    return t;
}

// ShowCursor passthrough.
// 0x7793d0
void ShowMouseCursor(BOOL show) { ShowCursor(show); }

extern char gField_94db78[]; // 0x94db78: passed to 0x8279b0 by 0x637b20
void Func_82e480();          // 0x82e480

// 0x779510
void* Func_779510() { return gField_94db78; }

// 0x779520
int Func_779520() { return 1; }

// 0x779530
void Func_779530() { Func_82e480(); }

extern int         gField_ca3db0;    // 0xca3db0: window width
extern int         gField_ca3db4;    // 0xca3db4: window height
extern const char* gWindowClassName; // 0x94db28

// The main window: WS_OVERLAPPEDWINDOW sized so the client area is width x height.
// 0x779560
HWND CreateMainWindow(HINSTANCE hInstance) {
    RECT rc;
    rc.top = 0;
    rc.left = 0;
    rc.right = gField_ca3db0;
    rc.bottom = gField_ca3db4;
    AdjustWindowRect(&rc, WS_OVERLAPPEDWINDOW, FALSE);
    return CreateWindowExA(0, gWindowClassName, gWindowTitle, WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
                           rc.right - rc.left, rc.bottom - rc.top, NULL, NULL, hInstance, NULL);
}

extern const GUID gIID_IDirectDraw7; // 0x8a2edc: IID_IDirectDraw7 {15e65ec0-3b9c-11d2-b92f-00609797ea5b}

// IDirectDraw7::GetAvailableVidMem for DDSCAPS_VIDEOMEMORY; HRESULT.
// 0x7795e0
HRESULT GetVideoMemory(DWORD* total, DWORD* avail) {
    LPDIRECTDRAW7 dd;
    HRESULT hr = DirectDrawCreateEx(NULL, (void**)&dd, gIID_IDirectDraw7, NULL);
    if (FAILED(hr))
        return hr;
    DDSCAPS2 caps = {};
    caps.dwCaps = DDSCAPS_VIDEOMEMORY;
    hr = dd->GetAvailableVidMem(&caps, total, avail);
    dd->Release();
    return hr;
}

typedef HRESULT (WINAPI* DirectDrawCreateExFn)(GUID* guid, void** dd, REFIID iid, IUnknown* outer);

// DirectX version from what loads: DDRAW.DLL + DirectDrawCreateEx (else 0), D3D8.DLL (else 0x700),
// dpnhpast.dll (else 0x800), D3D9.DLL (else 0x801), else 0x900. Messages from the strings.
// 0x779640
unsigned GetDirectXVersion() {
    HMODULE ddraw = LoadLibraryA("DDRAW.DLL");
    if (!ddraw) {
        OutputDebugStringA("Please check you have installed Direct X 9 correctly : Couldn't LoadLibrary DDraw\r\n");
        return 0;
    }
    DirectDrawCreateExFn create = (DirectDrawCreateExFn)GetProcAddress(ddraw, "DirectDrawCreateEx");
    if (!create) {
        FreeLibrary(ddraw);
        OutputDebugStringA("Please check you have installed Direct X 9 correctly : Couldn't GetProcAddress DirectDrawCreateEx\r\n");
        return 0;
    }
    IUnknown* dd;
    if (FAILED(create(NULL, (void**)&dd, gIID_IDirectDraw7, NULL))) {
        FreeLibrary(ddraw);
        OutputDebugStringA("Please check you have installed Direct X 9 correctly : Couldn't DirectDrawCreateEx\r\n");
        return 0;
    }
    dd->Release();
    HMODULE d3d8 = LoadLibraryA("D3D8.DLL");
    if (!d3d8) {
        FreeLibrary(ddraw);
        OutputDebugStringA("Please check you have installed Direct X 9 correctly : Couldn't LoadLibrary D3D8.DLL\r\n");
        return 0x700;
    }
    HMODULE dpnh = LoadLibraryA("dpnhpast.dll");
    if (!dpnh) {
        FreeLibrary(dpnh); // sic: NULL
        FreeLibrary(ddraw);
        FreeLibrary(d3d8);
        OutputDebugStringA("Please check you have installed Direct X 9 correctly : Couldn't LoadLibrary dpnhpast.dll\r\n");
        return 0x800;
    }
    HMODULE d3d9 = LoadLibraryA("D3D9.DLL");
    if (!d3d9) {
        FreeLibrary(dpnh);
        FreeLibrary(ddraw);
        FreeLibrary(d3d8);
        OutputDebugStringA("Please check you have installed Direct X 9 correctly : Couldn't LoadLibrary D3D9.DLL\r\n");
        return 0x801;
    }
    FreeLibrary(dpnh);
    FreeLibrary(ddraw);
    FreeLibrary(d3d8);
    FreeLibrary(d3d9);
    return 0x900;
}

void Func_421900(const char* fmt, ...); // 0x421900: empty debug printf
extern char gCpuVendor[13]; // 0x94db88: CPUID leaf 0 vendor string (ebx, edx, ecx)

// CPUID: vendor string and MMX / SSE / 3DNow! flags, only reported through the debug printf.
// 0x779800
void DetectCpu() {
    unsigned features, extFeatures;
    __asm {
        mov eax, 1
        cpuid
        mov features, edx
        mov eax, 0x80000000
        cpuid
        cmp eax, 0x80000000
        jbe noext
        mov eax, 0x80000001
        cpuid
        mov extFeatures, edx
        jmp done
    noext:
        xor eax, eax
        mov extFeatures, eax
    done:
        xor eax, eax
        cpuid
        mov dword ptr gCpuVendor, ebx
        mov dword ptr gCpuVendor + 4, edx
        mov dword ptr gCpuVendor + 8, ecx
    }
    Func_421900("Running on a %s", gCpuVendor);
    if (features & 0x800000)
        Func_421900("with MMX");
    if (features & 0x2000000)
        Func_421900("with SSE");
    if (extFeatures & 0x80000000)
        Func_421900("with 3DNow");
}

// CoInitialize, then a DirectSound8 device must report its caps: 1 if so.
// 0x7798b0
int HaveSoundCard() {
    int ok = 1;
    CoInitialize(NULL);
    LPDIRECTSOUND8 ds;
    if (FAILED(DirectSoundCreate8(NULL, &ds, NULL)))
        return 0;
    DSCAPS caps;
    caps.dwSize = sizeof(caps);
    if (ds->GetCaps(&caps))
        ok = 0;
    ds->Release();
    return ok;
}

struct CVideoMode { int width, height, depth, flags, refRate, format; }; // flags & 1: fullscreen (exclusive)
int  Func_8274a0();                        // 0x8274a0: current subsystem
int  Func_827500();                        // 0x827500: number of video modes
void Func_827530(CVideoMode* vm, int i);   // 0x827530: video mode info
extern DWORD gVideoMem;                    // 0xd18ae0: total video memory (0x7795e0)
extern char*  gRwEngineInstance; // 0xd23664: RenderWare engine instance (function table: +0xf0 sprintf, +0x138 free)
extern char** gModeNames;        // 0xd1dc30: per video mode, its "W X H X D" name or NULL if unusable
extern int    gModeNamesSub;     // 0x94db98: subsystem the list was made for
void* MemCalloc(size_t n, size_t size, int hint); // 0x7786b0 (below)

// Frees the mode name list.
// 0x779ad0
int FreeVideoModeNames() {
    int n = Func_827500();
    if (gModeNames) {
        for (int i = 0; i < n; i++)
            (*(void (**)(void*))(gRwEngineInstance + 0x138))(gModeNames[i]);
        (*(void (**)(void*))(gRwEngineInstance + 0x138))(gModeNames);
        gModeNames = 0;
    }
    return 1;
}

// Usable video modes: fullscreen, at least 640x480, aspect (h/w) 3/4, 0.6, 5/8 or 9/16, and (except
// 640x480) leaving more than 0xb4000 * 64 bytes of video memory after one frame buffer.
// 0x779b40
char** GetVideoModeNames() {
    if (gModeNames) {
        if (gModeNamesSub == Func_8274a0())
            return gModeNames;
        FreeVideoModeNames();
    }
    gModeNamesSub = Func_8274a0();
    int n = Func_827500();
    gModeNames = (char**)MemCalloc(n, 4, 0);
    for (int i = 0; i < n; i++) {
        CVideoMode vm;
        Func_827530(&vm, i);
        if (!(vm.flags & 1)) {
            gModeNames[i] = 0;
            continue;
        }
        float aspect = (float)vm.height / vm.width;
        if (vm.width < 640 || vm.height < 480
            || (aspect != 0.75f && aspect != 0.6f && aspect != 0.625f && aspect != 0.5625f)) {
            gModeNames[i] = 0;
            continue;
        }
        if (!(vm.width == 640 && vm.height == 480)
            && (gVideoMem >> 6) - vm.depth * vm.width * vm.height / 8 / 64 <= 0xb4000) {
            gModeNames[i] = 0;
            continue;
        }
        gModeNames[i] = (char*)MemCalloc(100, 1, 0);
        (*(int (**)(char*, const char*, ...))(gRwEngineInstance + 0xf0))(gModeNames[i], "%lu X %lu X %lu",
                                                                         vm.width, vm.height, vm.depth);
    }
    return gModeNames;
}

// ---- Video device / mode selection. 0x827440..0x827590, 0x82cd40, 0x82cdd0 are RenderWare 3.6
// library calls; their shapes match RwEngineGetNumSubSystems / GetSubSystemInfo /
// GetCurrentSubSystem / SetSubSystem / GetNumVideoModes / GetVideoModeInfo / SetVideoMode
// (from memory, unverified), so they stay unnamed.
int  Func_827440();                        // 0x827440: number of subsystems
void Func_827470(void* info, int i);       // 0x827470: subsystem info (0x50 bytes)
int  Func_8274d0(int sub);                 // 0x8274d0: select subsystem
int  Func_827590(int i);                   // 0x827590: set video mode
void Func_82cd40(int a);                   // 0x82cd40
void Func_82cdd0(int refRate);             // 0x82cdd0
int  FindRefreshRate(int w, int h, int depth); // 0x77a130 (below)
INT_PTR CALLBACK Func_779ee0(HWND, UINT, WPARAM, LPARAM); // 0x779ee0: device selection dialog
extern int  gField_d1dc5c;          // 0xd1dc5c: selection done before
extern int  gNumSubSystems;         // 0xd1dc50
extern char gSubSystems[16][0x50];  // 0xd18b20
extern int  gCurSubSystem;          // 0xd1dc54
extern unsigned gTsc_d1dc64;        // 0xd1dc64: rdtsc high
extern unsigned gTsc_d1dc68;        // 0xd1dc68: rdtsc low
extern int  gField_d1dc78;          // 0xd1dc78: more than one subsystem
extern int  gVideoMode;             // 0x94db24
extern int  gField_94db14;          // 0x94db14: insist on 800x600x32 fullscreen
extern int  gField_c33a0c;          // 0xc33a0c: saved video mode
extern int  gField_c33a08;          // 0xc33a08
extern int  gField_c3398c;          // 0xc3398c
extern int  gField_c339fc;          // 0xc339fc
extern bool gField_d1dc28;          // 0xd1dc28: 32-bit mode

// Lowest refresh rate >= 60 Hz the current adapter offers for w x h at the depth's format
// (32: X8R8G8B8, 24: R8G8B8, else R5G6B5); 0 if one reports 0 Hz, -1 if none.
// 0x77a130
int FindRefreshRate(int w, int h, int depth) {
    IDirect3D9* d3d = Direct3DCreate9(D3D_SDK_VERSION);
    UINT best = 0x7fffffff;
    D3DFORMAT fmt = depth == 32 ? D3DFMT_X8R8G8B8 : depth == 24 ? D3DFMT_R8G8B8 : D3DFMT_R5G6B5;
    int n = d3d->GetAdapterModeCount(gCurSubSystem, fmt);
    for (int i = 0; i < n; i++) {
        D3DDISPLAYMODE m;
        d3d->EnumAdapterModes(gCurSubSystem, fmt, i, &m);
        if (m.Width == (UINT)w && m.Height == (UINT)h && m.Format == fmt) {
            if (m.RefreshRate == 0) {
                d3d->Release();
                return 0;
            }
            if (m.RefreshRate < best && m.RefreshRate >= 60)
                best = m.RefreshRate;
        }
    }
    d3d->Release();
    return best == 0x7fffffff ? -1 : best;
}

// Event 0x17 default: picks the device (dialog 0x68 if there are several) and the video mode
// (the saved one if usable, else the first 800x600x32 fullscreen one), sets it; fullscreen modes
// set the window size and refresh rate.
// 0x77a220
int SelectVideoDevice() {
    HWND hWnd;
    HINSTANCE hInst;
    if (!gField_d1dc5c) {
        hWnd = gp_ca3dc0->hWnd;
        hInst = (HINSTANCE)((void**)gp_ca3dc0)[1];
        gNumSubSystems = Func_827440();
        if (!gNumSubSystems)
            return 0;
        if (gNumSubSystems > 16)
            gNumSubSystems = 16;
        for (int i = 0; i < gNumSubSystems; i++)
            Func_827470(gSubSystems[i], i);
        gCurSubSystem = Func_8274a0();
        unsigned hi, lo;
        __asm {
            rdtsc
            mov hi, edx
            mov lo, eax
        }
        gTsc_d1dc64 = hi;
        gTsc_d1dc68 = lo;
    }
    CVideoMode vm;
    if (gNumSubSystems > 1) {
        gField_d1dc78 = 1;
        if (!gField_d1dc5c && !DialogBoxParamA(hInst, MAKEINTRESOURCEA(0x68), hWnd, Func_779ee0, 0))
            return 0;
        if (!Func_8274d0(gCurSubSystem))
            return 0;
    } else {
        gField_d1dc78 = 0;
        if (!Func_8274d0(gCurSubSystem))
            return 0;
        if (!gField_d1dc5c) {
            char** usable = GetVideoModeNames();
            if (usable[gField_c33a0c] && gField_c33a0c) {
                gField_c33a08 = gField_c33a0c;
                gVideoMode = gField_c33a0c;
            } else {
                for (;;) {
                    if (gVideoMode >= Func_827500()) {
                        MessageBoxA(NULL, "Cannot find 800x600x32 video mode", "GTA: San Andreas", 0);
                        return 0;
                    }
                    Func_827530(&vm, gVideoMode);
                    if (!gField_94db14)
                        break;
                    if (vm.width == 800 && vm.height == 600 && vm.depth == 32 && (vm.flags & 1))
                        break;
                    gVideoMode++;
                }
            }
        }
    }
    Func_827530(&vm, gVideoMode);
    gField_c3398c = 0;
    if (!Func_827590(gVideoMode))
        return 0;
    if (vm.flags & 1) {
        Func_421900("%dx%dx%d", vm.width, vm.height, vm.depth);
        int rr = FindRefreshRate(vm.width, vm.height, vm.depth);
        if (rr != -1) {
            Func_421900("refresh %d", rr);
            Func_82cdd0(rr);
        }
        if (vm.flags & 1) {
            gField_ca3db0 = vm.width;
            gField_ca3db4 = vm.height;
            ((int*)gp_ca3dc0)[2] = 1;
        }
    }
    if (vm.depth == 32)
        gField_d1dc28 = true;
    Func_82cd40(gField_c339fc);
    return 1;
}

// Splits the command line at unquoted whitespace (<= ' '); quotes around an argument are dropped.
// One malloc holds the pointer array and a copy of the string; *argc gets the count.
// 0x77a520
char** ParseCommandLine(char* cmd, int* argc) {
    int count = 0;
    int len = strlen(cmd);
    int inArg = 0, inQuote = 0;
    for (int i = 0; i <= len; i++) {
        unsigned char c = cmd[i];
        if (c == '"')
            inQuote = !inQuote;
        if ((c <= ' ' && !inQuote) || i == len) {
            if (inArg) {
                inArg = 0;
                count++;
            }
        } else if (!inArg)
            inArg = 1;
    }
    char** argv = (char**)malloc(len + count * 4 + 1);
    char* buf = (char*)(argv + count);
    char** out = argv;
    strcpy(buf, cmd);
    inQuote = 0;
    inArg = 0;
    for (int i = 0; i <= len; i++) {
        unsigned char c = cmd[i];
        if (c == '"')
            inQuote = !inQuote;
        if ((c <= ' ' && !inQuote) || i == len) {
            if (inArg) {
                if (buf[i - 1] == '"')
                    buf[i - 1] = 0;
                else
                    buf[i] = 0;
                inArg = 0;
            }
        } else if (!inArg && c != '"') {
            *out++ = &buf[i];
            inArg = 1;
        }
    }
    *argc = count;
    return argv;
}

void Func_54d6a0(); // 0x54d6a0 (unit_5483f0.cpp)
void Func_54d6c0(); // 0x54d6c0
void Func_54d6e0(); // 0x54d6e0
void Func_54d700(); // 0x54d700
class CClass_949960 {
public:
    void Func_6cd8f0(bool keepSecond); // 0x6cd8f0
    void Func_6cdba0(bool a); // 0x6cdba0
};
extern CClass_949960 gObj_949960; // 0x949960
extern int  gSystemLanguage;   // 0xc339b4: PRIMARYLANGID of the system LCID
extern int  gKeyboardLanguage; // 0xc339b8: 0 other, 1 French, 2 German, 3 Italian, 4 Spanish
extern char gLanguage;         // 0xc339bc: same coding, from the user LCID

// Language detection from GetSystemDefaultLCID / GetUserDefaultLCID / GetKeyboardLayout (primary
// language ids 7 German, 0xa Spanish, 0xc French, 0x10 Italian; 9 English as the fallback).
// 0x77a670
void DetectLanguage() {
    Func_54d6a0();
    int sys = GetSystemDefaultLCID() & 0x3ff;
    int user = GetUserDefaultLCID() & 0x3ff;
    int kb = (int)GetKeyboardLayout(0) & 0x3ff;
    GetSystemDefaultLCID();
    int sub = (WORD)GetUserDefaultLCID() >> 10;
    GetKeyboardLayout(0);
    Func_54d6c0();
    if (sys == 7 || user == 7 || kb == 7)
        Func_54d700();
    if (sys == 0xc || user == 0xc || kb == 0xc)
        Func_54d6e0();
    int lang;
    if (user == 7 || user == 0xc || user == 0xa || user == 0x10)
        lang = user;
    else
        lang = sub == 3 ? -99 : 9; // sic? sublanguage 3 gives no language
    gSystemLanguage = sys;
    switch (kb) {
    case 0xc:  gKeyboardLanguage = 1; break;
    case 7:    gKeyboardLanguage = 2; break;
    case 0xa:  gKeyboardLanguage = 4; break;
    case 0x10: gKeyboardLanguage = 3; break;
    default:   gKeyboardLanguage = 0; break;
    }
    switch (lang) {
    case 0xc:  gLanguage = 1; break;
    case 7:    gLanguage = 2; break;
    case 0xa:  gLanguage = 4; break;
    case 0x10: gLanguage = 3; break;
    default:   gLanguage = 0; break;
    }
    gObj_949960.Func_6cd8f0(0);
    gObj_949960.Func_6cdba0(0);
}
