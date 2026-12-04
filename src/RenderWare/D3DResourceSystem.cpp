#include "Placeable.h"
#include "DraftArg.h"
#include "Vector.h"
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include "Pool.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "Camera_763d50.h"
#include "Unk_70a21d.h"

// Unit 0x763c20-0x7650c0 (split from platform/unit_70a21d.cpp; start: high objmap boundary): pipeline ids, camera
// size, texture pool.
int Func_780590(int size, unsigned id, PluginCB ctor, PluginCB dtor, PluginCB copy); // 0x780590
int Func_7805f0(unsigned id, void* read, void* write, void* getSize);                // 0x7805f0
void* Func_763c20(void*, int, int);                                                  // 0x763c20
void* Func_763c40(void*, int, int);                                                  // 0x763c40
void Func_763c60();                                                                  // 0x763c60
void Func_763c90();                                                                  // 0x763c90
extern int gPlugin_94d868;                                                           // 0x94d868

class CUnk_763c20 { // placeholder: class unknown (row 0x763c20)
public:
    void Func_7645b0(int); // 0x7645b0
    void Func_764db0(int a0);
    int field_0;  // +0x0
    int field_4;  // +0x4
    int* field_8; // +0x8
};

// 0x763c20
void* Func_763c20(void* obj, int, int) {
    if (gPlugin_94d868 > 0)
        *(int*)((char*)obj + gPlugin_94d868) = 0;
    return obj;
}
// 0x763c40
void* Func_763c40(void* dst, const void* src, int, int) {
    *(int*)((char*)dst + gPlugin_94d868) = *(const int*)((const char*)src + gPlugin_94d868);
    return dst;
}

int RwStreamRead(void* s, void* buf, int len); // 0x8211e0
// atomic pipeline id read (plugin 0x94d868)
// 0x763c60
void* ReadPipelineId_763c60(void* s, int len, char* atomic) {
    RwStreamRead(s, gPlugin_94d868 + atomic, len);
    return s;
}

// Plugin 0x253f2f3 (4 bytes) with stream callbacks; -1 if the stream registration fails.
// 0x763ca0
int Func_763ca0() {
    gPlugin_94d868 = Func_780590(4, 0x253f2f3, Func_763c20, 0, Func_763c40);
    if (gPlugin_94d868 != -1 && Func_7805f0(0x253f2f3, Func_763c60, 0, Func_763c90) < 0)
        gPlugin_94d868 = -1;
    return gPlugin_94d868 != -1;
}

struct CRect_763d50 {
    int x, y, w, h;
};
int Func_827560();                                         // 0x827560 (RenderWare): current video mode
void Func_827530(CVideoMode_763d50* vm, int i);            // 0x827530 (RenderWare): video mode info
void* RwCameraSetViewWindow(void* cam, float* viewWindow); // 0x822c20 (RenderWare): set view window
extern int gScreenW;                                       // 0xca3db0: width
extern int gScreenH;                                       // 0xca3db4: height

// atomic pipeline id (plugin at 0x94d868)
// 0x763d10
int GetPipelineId(char* atomic) { return *(int*)(gPlugin_94d868 + atomic); }
// 0x763d30
void SetPipelineId(char* atomic, int id) { *(int*)(gPlugin_94d868 + atomic) = id; }

// Resizes the camera's frame and z buffers to rect (default: the fullscreen mode's size, or the
// frame buffer's), sets the view window (aspect fixed in fullscreen, else from the rect) and
// stores the size as the window size.
// 0x763d50
void CameraSize(CCamera_763d50* cam, CRect_763d50* rect, float viewWindow, float aspect) {
    if (!cam)
        return;
    CVideoMode_763d50 vm;
    Func_827530(&vm, Func_827560());
    int w = cam->frameBuffer->width, h = cam->frameBuffer->height;
    CRect_763d50 r;
    if (!rect) {
        if (vm.flags & 1) {
            r.w = vm.width;
            r.h = vm.height;
        } else {
            r.w = cam->frameBuffer->width;
            r.h = cam->frameBuffer->height;
        }
        r.y = 0;
        r.x = 0;
        rect = &r;
    }
    if (w != rect->w || h != rect->h) {
        cam->zBuffer->width = cam->frameBuffer->width = rect->w;
        cam->zBuffer->height = cam->frameBuffer->height = rect->h;
    }
    float vw[2];
    if (vm.flags & 1) {
        vw[0] = viewWindow;
        vw[1] = viewWindow / aspect;
    } else if (rect->w > rect->h) {
        vw[0] = viewWindow;
        vw[1] = viewWindow * rect->h / rect->w;
    } else {
        vw[0] = rect->w * viewWindow / rect->h;
        vw[1] = viewWindow;
    }
    RwCameraSetViewWindow(cam, vw);
    gScreenW = rect->w;
    gScreenH = rect->h;
}

void RwObjectSetFrame(void* object, void* frame); // 0x839740
int RwFrameDestroy(void* frame);                  // 0x824db0
int RasterDestroy(void* raster);                  // 0x82f870
int DestroyCamera_763(void* camera);              // 0x822cc0

// 0x763e50
void Func_763e50(void* camera) {
    if (!camera)
        return;
    char* data = (char*)camera;
    void* frame = *(void**)(data + 4);
    if (frame) {
        RwObjectSetFrame(camera, 0);
        RwFrameDestroy(frame);
    }
    for (int offset = 0x60; offset <= 0x64; offset += 4) {
        void* raster = *(void**)(data + offset);
        if (raster) {
            void* parent = *(void**)raster;
            RasterDestroy(raster);
            if (parent && parent != raster)
                RasterDestroy(parent);
        }
    }
    DestroyCamera_763(camera);
}

// Texture pools: entry 0 at 0xd13c78 makes new textures (0x764030), entries 1.. keep released
// square textures by (format, size, levels) for reuse. Layout from 0x764610 and 0x764a50.
struct CList_764a50 {
    int capacity; // +0x0
    int field_4;  // +0x4
    int count;    // +0x8
    int* data;    // +0xc
};
struct CTexPool_d13c78 {
    __declspec(noinline) void* Func_764030(D3DFORMAT fmt, int w, int h, int levels); // 0x764030
    void Init(D3DFORMAT fmt, int size, int levels, int capacity);                    // 0x763f40
    void Resize(int capacity);                                                       // 0x7640f0
    bool Push(IDirect3DTexture9* t);                                                 // 0x764d50
    D3DFORMAT fmt;                                                                   // +0x0
    int size;                                                                        // +0x4
    int levels;                                                                      // +0x8
    CList_764a50 list;                                                               // +0xc
};
extern int gNumTexPools;            // 0xd13c70
extern CTexPool_d13c78 gTexPools[]; // 0xd13c78
extern IDirect3DDevice9* gDevice;   // 0xd23768

// 0x763f40
void CTexPool_d13c78::Init(D3DFORMAT f, int sz, int lv, int cap) {
    fmt = f;
    size = sz;
    levels = lv;
    list.data = new int[cap];
    list.capacity = cap;
    list.count = 0;
    list.field_4 = 0;
}

// Takes a released texture of this format and size (one level, or a full chain) out of the list.
// 0x764030
void* CTexPool_d13c78::Func_764030(D3DFORMAT f, int w, int h, int lv) {
    int i = list.count;
    while (i) {
        IDirect3DTexture9* t = (IDirect3DTexture9*)list.data[--i];
        if ((t->GetLevelCount() == 1) == lv) {
            D3DSURFACE_DESC d;
            t->GetLevelDesc(0, &d);
            if (d.Format == f && d.Width == (UINT)w && d.Height == (UINT)h) {
                list.count--;
                if (list.count > 0 && list.count != i)
                    list.data[i] = list.data[list.count];
                return t;
            }
        }
    }
    return 0;
}

// new capacity; textures beyond it are released
// 0x7640f0
void CTexPool_d13c78::Resize(int cap) {
    if (cap == list.capacity)
        return;
    int* d = new int[cap];
    for (int i = 0; i < list.count && i < cap; i++)
        d[i] = list.data[i];
    if (cap < list.count) {
        int i = cap;
        do {
            ((IUnknown*)list.data[i])->Release();
            ++i;
        } while (i < list.count);
    }
    delete list.data;
    list.data = d;
    list.capacity = cap;
}

// Texture for a raster: a pooled one when the size is square and a pool fits, else entry 0's
// allocator, else a managed IDirect3DDevice9::CreateTexture. Levels > 1 means a full chain (0).
// 0x764610
HRESULT CreatePooledTexture(int w, int h, int levels, D3DFORMAT fmt, void** out) {
    if (levels > 1)
        levels = 0;
    if (w == h && gNumTexPools > 1) {
        float fw = (float)w;
        for (int i = 1; i < gNumTexPools; i++) {
            CTexPool_d13c78* p = &gTexPools[i];
            if ((float)p->size == fw && levels == p->levels && fmt == p->fmt) {
                void* tex = 0;
                if (p->list.count) {
                    p->list.field_4--;
                    tex = (void*)p->list.data[--p->list.count];
                }
                *out = tex;
                if (tex)
                    return S_OK;
                goto create;
            }
        }
    }
    *out = gTexPools[0].Func_764030(fmt, w, h, levels);
    if (*out)
        return S_OK;
create:
    return gDevice->CreateTexture(w, h, levels, 0, fmt, D3DPOOL_MANAGED, (IDirect3DTexture9**)out, NULL);
}

// Growable lists (CList_764a50 above), starting with room for 16 ints.
struct CEntry_d13e58 {
    IDirect3DIndexBuffer9* TakeBest(int n);
    void Grow(int n);  // 0x764420
    int field_0;       // +0x0: 0x65
    int field_4;       // +0x4: 100 * (index + 1); 0 for the last
    CList_764a50 list; // +0x8
};
extern int gNumTexPools;                  // 0xd13c70
extern char g_94d86c;                     // 0x94d86c
extern int gField_d13c78;                 // 0xd13c78
extern int gField_d13c7c;                 // 0xd13c7c
extern int gField_d13c80;                 // 0xd13c80
extern CList_764a50 gList_d13c84;         // 0xd13c84
extern CEntry_d13e58 gEntries_d13e58[17]; // 0xd13e58

// 0x764420
void CEntry_d13e58::Grow(int capacity) {
    if (capacity == list.capacity)
        return;
    int* data = new int[capacity];
    for (int i = 0; i < list.count && i < capacity; ++i)
        data[i] = list.data[i];
    if (capacity < list.count) {
        int i = capacity;
        do {
            ((IUnknown*)list.data[i])->Release();
            ++i;
        } while (i < list.count);
    }
    delete list.data;
    list.data = data;
    list.capacity = capacity;
}

// the pooled index buffer with the smallest size of at least n indices (removed from the pool)
// 0x764360
IDirect3DIndexBuffer9* CEntry_d13e58::TakeBest(int n) {
    unsigned best = 0x7fffffff;
    int bi = -1;
    unsigned need = n * 2;
    for (int i = list.count; i != 0;) {
        IDirect3DIndexBuffer9* b = (IDirect3DIndexBuffer9*)list.data[i - 1];
        i--;
        D3DINDEXBUFFER_DESC d;
        b->GetDesc(&d);
        if (d.Size < best && d.Size >= need) {
            best = d.Size;
            bi = i;
        }
    }
    if (bi == -1)
        return 0;
    IDirect3DIndexBuffer9* r = (IDirect3DIndexBuffer9*)list.data[bi];
    int c = --list.count;
    if (c > 0 && c != bi)
        list.data[bi] = list.data[c];
    return r;
}

extern int gTexPoolCursor_d13ff0; // 0xd13ff0
// releases up to n pooled textures, round robin over the pools
// 0x7646e0
void Func_7646e0(int n) {
    int misses = 0;
    int i = gTexPoolCursor_d13ff0;
    while (n && misses < gNumTexPools) {
        CList_764a50& l = gTexPools[i].list;
        if (l.count) {
            gTexPoolCursor_d13ff0 = i;
            l.field_4--;
            IUnknown* p = (IUnknown*)l.data[--l.count];
            if (p) {
                p->Release();
                misses = 0;
                n--;
                i = gTexPoolCursor_d13ff0;
            } else
                misses++;
        } else
            misses++;
        i = (i + 1) % gNumTexPools;
    }
    gTexPoolCursor_d13ff0 = i;
}
extern CList_764a50 gLargeIndexBuffers_d13fe0; // 0xd13fe0

// 0x764b60
void FreeD3dPools_54b() {
    // RenderWare leaves these two list counters cleared and frees each backing array.
    for (int i = 0; i < gNumTexPools; ++i) {
        CList_764a50& list = gTexPools[i].list;
        for (int j = 0; j < list.count; ++j)
            ((IUnknown*)list.data[j])->Release();
        list.count = 0;
        list.field_4 = 0;
        delete[] list.data;
        list.data = 0;
    }
    gNumTexPools = 0;
    for (int i = 0; i < 16; ++i) {
        CList_764a50& list = gEntries_d13e58[i].list;
        for (int j = 0; j < list.count; ++j)
            ((IUnknown*)list.data[j])->Release();
        list.count = 0;
        list.field_4 = 0;
        delete[] list.data;
        list.data = 0;
    }
    CList_764a50& list = gLargeIndexBuffers_d13fe0;
    for (int i = 0; i < list.count; ++i)
        ((IUnknown*)list.data[i])->Release();
    list.count = 0;
    list.field_4 = 0;
    delete[] list.data;
    list.data = 0;
    g_94d86c = 0;
}

// Releases every texture of the pools, the index-buffer entries and the large index buffers, keeping their
// arrays (the counts and field_4 are cleared).
// 0x764c70
void Func_764c70() {
    for (int i = 0; i < gNumTexPools; ++i) {
        CList_764a50& list = gTexPools[i].list;
        for (int j = 0; j < list.count; ++j)
            ((IUnknown*)list.data[j])->Release();
        list.count = 0;
        list.field_4 = 0;
    }
    gNumTexPools = 0;
    for (int i = 0; i < 16; ++i) {
        CList_764a50& list = gEntries_d13e58[i].list;
        for (int j = 0; j < list.count; ++j)
            ((IUnknown*)list.data[j])->Release();
        list.count = 0;
        list.field_4 = 0;
    }
    CList_764a50& list = gLargeIndexBuffers_d13fe0;
    for (int i = 0; i < list.count; ++i)
        ((IUnknown*)list.data[i])->Release();
    list.count = 0;
    list.field_4 = 0;
}

// an index buffer for n indices: from the pool of its 100-index size class (or the best fitting big
// one), else a new managed 16-bit one
// 0x764880
HRESULT CreateIndexBuffer_764880(int n, int unused, IDirect3DIndexBuffer9** out) {
    int k = (n - 1) / 100;
    int size = (k + 1) * 100;
    if (k < 16) {
        CEntry_d13e58* e = &gEntries_d13e58[k];
        IDirect3DIndexBuffer9* b;
        if (e->list.count) {
            e->list.field_4--;
            b = (IDirect3DIndexBuffer9*)e->list.data[--e->list.count];
        } else
            b = 0;
        *out = b;
        if (b) {
            D3DINDEXBUFFER_DESC d;
            b->GetDesc(&d);
            return S_OK;
        }
    } else {
        *out = gEntries_d13e58[16].TakeBest(size);
        if (*out)
            return S_OK;
    }
    return gDevice->CreateIndexBuffer(size * 2, D3DUSAGE_WRITEONLY, D3DFMT_INDEX16, D3DPOOL_MANAGED, out, 0);
}

extern int gPoolCursor_d13ff4; // 0xd13ff4
// releases up to n pooled resources: the last list first, then the 16 others round robin
// 0x764920
void Func_764920(int n) {
    int misses = 0;
    if (!n)
        return;
    CList_764a50& first = gEntries_d13e58[16].list;
    while (first.count) {
        first.field_4--;
        IUnknown* p = (IUnknown*)first.data[--first.count];
        if (!p)
            break;
        p->Release();
        if (!--n)
            return;
    }
    while (n && misses < 16) {
        CList_764a50& l = gEntries_d13e58[gPoolCursor_d13ff4].list;
        if (l.count) {
            l.field_4--;
            IUnknown* p = (IUnknown*)l.data[--l.count];
            if (p) {
                p->Release();
                misses = 0;
                n--;
            } else
                misses++;
        } else
            misses++;
        gPoolCursor_d13ff4 = (gPoolCursor_d13ff4 + 1) % 16;
    }
}

// Resets the lists: one at 0xd13c84 and 17 entries (ids 100, 200, ... 1600, then 0).
// 0x764a50
void Func_764a50() {
    gNumTexPools = 1;
    g_94d86c = 1;
    gField_d13c78 = 0;
    gField_d13c7c = 0;
    gField_d13c80 = -1;
    gList_d13c84.data = new int[16];
    gList_d13c84.capacity = 0x10;
    gList_d13c84.count = 0;
    gList_d13c84.field_4 = 0;
    int v = 100;
    for (int i = 0; i < 16; i++, v += 100) {
        gEntries_d13e58[i].field_0 = 0x65;
        gEntries_d13e58[i].field_4 = v;
        gEntries_d13e58[i].list.data = new int[16];
        gEntries_d13e58[i].list.capacity = 0x10;
        gEntries_d13e58[i].list.count = 0;
        gEntries_d13e58[i].list.field_4 = 0;
    }
    gEntries_d13e58[16].field_0 = 0x65;
    gEntries_d13e58[16].field_4 = 0;
    gEntries_d13e58[16].list.data = new int[16];
    gEntries_d13e58[16].list.count = 0;
    gEntries_d13e58[16].list.field_4 = 0;
    gEntries_d13e58[16].list.capacity = 0x10;
}

extern char g_94d86c; // 0x94d86c: texture pooling on
// 0x764d40
void Func_764d40(char on) { g_94d86c = on; }

// 0x764d50
bool CTexPool_d13c78::Push(IDirect3DTexture9* t) {
    if (list.count >= list.capacity)
        return false;
    list.data[list.count++] = (intptr_t)t;
    return true;
}

// a raster's texture is done with: kept in a pool by (format, size, levels) for reuse, else released
// 0x764db0
void CUnk_763c20::Func_764db0(int a0) {
    if (field_4 >= field_0) {
        int i;
        for (i = 0; field_4 >= field_0; i++) {
            Func_7645b0(field_0 + field_0);
        }
    }
    field_8[field_4] = a0;
    field_4++;
}

// 0x764df0
void ReleasePooledTexture_764df0(IDirect3DTexture9* t) {
    int lv = 1;
    if (g_94d86c) {
        if (t->GetLevelCount() > 1)
            lv = 0;
        D3DSURFACE_DESC d;
        t->GetLevelDesc(0, &d);
        if (d.Width == d.Height && gNumTexPools > 1) {
            float fw = (float)d.Width;
            for (int i = 1; i < gNumTexPools; i++) {
                CTexPool_d13c78* p = &gTexPools[i];
                if ((float)p->size == fw && d.Format == p->fmt && lv == p->levels) {
                    p->list.field_4++;
                    if (p->list.count < p->list.capacity) {
                        p->list.data[p->list.count++] = (intptr_t)t;
                        return;
                    }
                    p->Resize(p->list.capacity * 2);
                    p->Push(t);
                    return;
                }
            }
        }
        if (gNumTexPools < 0x11 && d.Width == d.Height && d.Width >= 0x20) {
            if (d.Width <= 0x100) {
                CTexPool_d13c78* p = &gTexPools[gNumTexPools];
                p->Init(d.Format, d.Width, lv, 0x10);
                p->list.field_4++;
                if (p->list.count < p->list.capacity)
                    p->list.data[p->list.count++] = (intptr_t)t;
                gNumTexPools++;
                return;
            }
        } else if (d.Width <= 0x100 && d.Height <= 0x100) {
            CTexPool_d13c78* p = &gTexPools[0];
            p->list.field_4++;
            if (p->list.count >= p->list.capacity) {
                p->Resize(p->list.capacity * 2);
                if (p->list.count >= p->list.capacity)
                    return;
            }
            p->list.data[p->list.count++] = (intptr_t)t;
            return;
        }
    }
    t->Release();
}

// gives an index buffer back to the pool of its size class (or the big one); with pooling off it is
// released first and still pooled, as in the original
// 0x764fd0
void ReleaseIndexBuffer(IDirect3DIndexBuffer9* b) {
    if (!g_94d86c)
        b->Release();
    D3DINDEXBUFFER_DESC d;
    b->GetDesc(&d);
    unsigned k = ((d.Size >> 1) - 1) / 100;
    if (k < 16) {
        CEntry_d13e58* e = &gEntries_d13e58[k];
        int n = e->list.count;
        e->list.field_4 += 1;
        if (n >= e->list.capacity) {
            e->Grow(e->list.capacity * 2);
            n = e->list.count;
            if (n >= e->list.capacity)
                return;
        }
        e->list.data[n] = (intptr_t)b;
        e->list.count += 1;
    } else {
        CEntry_d13e58* e = &gEntries_d13e58[16];
        e->list.field_4 += 1;
        if (e->list.count >= e->list.capacity) {
            e->Grow(e->list.capacity * 2);
            if (e->list.count >= e->list.capacity)
                return;
        }
        e->list.data[e->list.count] = (intptr_t)b;
        e->list.count += 1;
    }
}

// Pointer list with a per-element virtual (slot 2, stdcall, takes the element) run on Clear.
// Owner unknown: layout from 0x763f90, 0x763fc0 and 0x7640c0.
void operator_delete_443(void* p);        // 0x8534bd
void* operator_new_8535ae(unsigned size); // 0x8535ae
typedef void(__stdcall* ElemSlot2Fn)(void*);
struct CPtrList_763f90 {
    int field_0;               // +0x0
    int field_4;               // +0x4
    int field_8;               // +0x8
    int capacity;              // +0xc
    int field_10;              // +0x10: bumped by Add
    int count;                 // +0x14
    void** data;               // +0x18
    void Func_763f90();        // 0x763f90
    void Func_763fc0();        // 0x763fc0
    bool Func_7640c0(void* p); // 0x7640c0
    int Func_764180();         // 0x764180
};

// Calls slot 2 of every element, then empties the list (keeps the array).
// 0x763f90
void CPtrList_763f90::Func_763f90() {
    for (int i = 0; i < count; i++) {
        void* e = data[i];
        ((ElemSlot2Fn)(*(void***)e)[2])(e);
    }
    count = 0;
    field_10 = 0;
}

// Same as 0x763f90, then frees the array.
// 0x763fc0
void CPtrList_763f90::Func_763fc0() {
    for (int i = 0; i < count; i++) {
        void* e = data[i];
        ((ElemSlot2Fn)(*(void***)e)[2])(e);
    }
    void* arr = data;
    count = 0;
    field_10 = 0;
    if (arr) {
        operator_delete_443(arr);
        data = 0;
    }
}

// Appends p if there is room (no growth); returns false when full.
// 0x7640c0
bool CPtrList_763f90::Func_7640c0(void* p) {
    field_10++;
    if (count < capacity) {
        data[count] = p;
        count++;
        return true;
    }
    return false;
}

extern double gConst_8a1de8_d; // 0x8a1de8 (4.0)
extern double gConst_8a2220_d; // 0x8a2220 (3.0)
extern float gConst_8ae750;    // 0x8ae750 (2/3)

// Estimated bytes of the list's textures: a sum of width*height per element, each one scaled by 4/3 (unsigned,
// via the RenderWare fix-up) when slot 13 returns 0. With field_0 set: count * the first element's
// size, scaled by 2/3 when slot 13 of the first element returns 0.
// 0x764180
int CPtrList_763f90::Func_764180() {
    int total = 0;
    D3DSURFACE_DESC d;
    if (field_0 == 0) {
        for (int i = 0; i < count; i++) {
            void* e = data[i];
            ((int(__stdcall*)(void*, unsigned, D3DSURFACE_DESC*))(*(void***)e)[17])(e, 0, &d);
            int area = (int)d.Width * (int)d.Height;
            if (((int(__stdcall*)(void*))(*(void***)e)[13])(e) == 0)
                total = (int)((double)(unsigned)area * gConst_8a1de8_d / gConst_8a2220_d + (double)total);
            else
                total += area;
        }
        return total;
    }
    if (count == 0)
        return 0;
    void* e = data[0];
    ((int(__stdcall*)(void*, unsigned, D3DSURFACE_DESC*))(*(void***)e)[17])(e, 0, &d);
    int n = count * (int)d.Height * (int)d.Width;
    if (((int(__stdcall*)(void*))(*(void***)e)[13])(e) == 0)
        return (int)((float)n * gConst_8ae750);
    return n;
}

// Second pointer list (same family as CPtrList_763f90, different offsets): capacity +0x8, field_c +0xc
// (bumped by Add, decremented by Pop), count +0x10, data +0x14. Layouts disagree, so not merged yet.
struct CPtrListRaw_764270 {
    int field_0;                                // +0x0
    int field_4;                                // +0x4
    int capacity;                               // +0x8
    int field_c;                                // +0xc
    int count;                                  // +0x10
    void** data;                                // +0x14
    void Func_764270(int a, int b, unsigned n); // 0x764270
    void Func_7642c0();                         // 0x7642c0
    void Func_7642f0();                         // 0x7642f0
    bool Func_7643f0(void* p);                  // 0x7643f0
    int Func_7644b0();                          // 0x7644b0
};

// Layout of 0x764510 (not yet tied to a class): field_0 = n, field_4 = 0, data at +0x8.
struct CUnk_764510 {
    int field_0;                  // +0x0
    int field_4;                  // +0x4
    void** data;                  // +0x8
    void Func_764510(unsigned n); // 0x764510
};

void* operator_new_8535ae(unsigned size); // 0x8535ae

// Stores two words, allocates n pointers (all-ones size on overflow), capacity n, empty.
// 0x764270
void CPtrListRaw_764270::Func_764270(int a, int b, unsigned n) {
    field_0 = a;
    field_4 = b;
    unsigned long long bytes = (unsigned long long)n * 4;
    data = (void**)operator_new_8535ae((bytes >> 32) ? 0xffffffffu : (unsigned)bytes);
    capacity = (int)n;
    count = 0;
    field_c = 0;
}

// Calls slot 2 of every element, then empties the list (keeps the array).
// 0x7642c0
void CPtrListRaw_764270::Func_7642c0() {
    for (int i = 0; i < count; i++) {
        void* e = data[i];
        ((ElemSlot2Fn)(*(void***)e)[2])(e);
    }
    count = 0;
    field_c = 0;
}

// Same as 0x7642c0, then frees the array.
// 0x7642f0
void CPtrListRaw_764270::Func_7642f0() {
    for (int i = 0; i < count; i++) {
        void* e = data[i];
        ((ElemSlot2Fn)(*(void***)e)[2])(e);
    }
    void** arr = data;
    count = 0;
    field_c = 0;
    if (arr) {
        operator_delete_443(arr);
        data = 0;
    }
}

typedef void(__stdcall* Slot13Fn)(void*, void*);

// Appends p if there is room (no growth); returns false when full.
// 0x7643f0
bool CPtrListRaw_764270::Func_7643f0(void* p) {
    field_c++;
    if (count < capacity) {
        data[count] = p;
        count++;
        return true;
    }
    return false;
}

// Flag 0: sums slot 13 (out[4]) over every element. Otherwise: element 0's value times count.
// 0x7644b0
int CPtrListRaw_764270::Func_7644b0() {
    int out[5];
    int total = 0;
    if (field_0 == 0) {
        for (int i = 0; i < count; i++) {
            void* e = data[i];
            ((Slot13Fn)(*(void***)e)[13])(e, out);
            total += out[4];
        }
    } else if (count != 0) {
        ((Slot13Fn)(*(void***)data[0])[13])(data[0], out);
        return count * out[4];
    }
    return total;
}

// field_0 = n, data = n pointers (all-ones size on overflow), field_4 = 0.
// 0x764510
void CUnk_764510::Func_764510(unsigned n) {
    void** p = new void*[n];
    field_0 = (int)n;
    data = p;
    field_4 = 0;
}

// Resize to n ints: reallocates when n differs, copies min(n, count) old elements.
// 0x7645b0
void CUnk_763c20::Func_7645b0(int n) {
    if (n == field_0)
        return;
    unsigned long long bytes = (unsigned long long)(unsigned)n * 4;
    int* p = (int*)operator_new_8535ae((bytes >> 32) ? 0xffffffffu : (unsigned)bytes);
    for (int i = 0; i < field_4 && i < n; i++)
        p[i] = field_8[i];
    operator_delete_443(field_8);
    field_8 = p;
    field_0 = n;
}

// Stack<unsigned long,64> layout: +0 field_0, +4 count, +8 data.
struct StackU32x64_764550 {
    int field_0;   // +0x0
    int field_4;   // +0x4
    void* field_8; // +0x8
    ~StackU32x64_764550();
};

// 0x764550 target: ??1StackU32x64_764550@@QAE@XZ
StackU32x64_764550::~StackU32x64_764550() {
    if (field_8) {
        operator_delete_443(field_8);
        field_8 = 0;
    }
    field_4 = 0;
}

// 0x764760 draft: the original converts st(0) to int in Func_853e30 without an argument. This
// draft passes the value as a double argument, so it is not expected to match yet.
// Stdcall vtable slots: +0x44 fills buf (w = buf[7], h = buf[6]), +0x34 returns nonzero to skip.
extern double gDbl_8a1de8; // 0x8a1de8
extern double gDbl_8a2220; // 0x8a2220
extern float gFlt_8a1ef8;  // 0x8a1ef8 (2^32 as float, unsigned fix-up)
extern float gFlt_8ae750;  // 0x8ae750

typedef void(__stdcall* VFn44_764760)(void* obj, int, int* buf);
typedef int(__stdcall* VFn34_764760)(void* obj);

// Sums the pool entries' texture sizes (pool.list.count * w * h, or per-item area in the
// fmt == 0 pools), converting each subtotal through Func_853e30.
// 0x764760
int Func_764760() {
    int total = 0;
    int n = gNumTexPools;
    if (n == 0)
        return 0;
    int idx = n;
    do {
        idx--;
        CTexPool_d13c78* pool = &gTexPools[idx];
        int buf[8];
        int sub = 0;
        if (pool->fmt == 0) {
            for (int j = 0; j < pool->list.count; j++) {
                void* obj = (void*)pool->list.data[j];
                ((VFn44_764760)(*(int**)obj)[0x44 / 4])(obj, 0, buf);
                void* obj2 = (void*)pool->list.data[j];
                if (((VFn34_764760)(*(int**)obj2)[0x34 / 4])(obj2) == 0) {
                    int prod = buf[7] * buf[6];
                    double v = (double)prod;
                    if (prod < 0)
                        v += gFlt_8a1ef8;
                    v = v * gDbl_8a1de8 / gDbl_8a2220 + (double)sub;
                    sub = (int)v; // 0x853e30 = _ftol
                } else {
                    sub += buf[7] * buf[6];
                }
            }
        } else if (pool->list.count != 0) {
            void* obj = (void*)pool->list.data[0];
            ((VFn44_764760)(*(int**)obj)[0x44 / 4])(obj, 0, buf);
            sub = pool->list.count * buf[7] * buf[6];
            void* obj2 = (void*)pool->list.data[0];
            if (((VFn34_764760)(*(int**)obj2)[0x34 / 4])(obj2) == 0)
                sub = (int)((double)sub * gFlt_8ae750); // 0x853e30 = _ftol
        }
        total += sub;
    } while (idx != 0);
    return total;
}

// 17 CPtrListRaw objects (stride 0x18); the last one is summed separately in the original.
extern CPtrListRaw_764270 gPtrListTable_d13e58[17]; // 0xd13e58

// Sums Func_7644b0 over all 17 lists.
// 0x7649d0
int Func_7649d0() {
    int total = 0;
    for (int i = 0; i < 17; i++)
        total += gPtrListTable_d13e58[i].Func_7644b0();
    return total;
}

// layout unknown beyond what 0x764d80 touches; +0xc is a read-modify-write no-op (kept volatile)
class CUnk_764d80 {
public:
    bool Func_764d80(int v); // 0x764d80
    int field_0;             // +0x0
    int field_4;             // +0x4
    int capacity;            // +0x8
    volatile int field_c;    // +0xc
    int count;               // +0x10
    int* data;               // +0x14
};

// 0x764d80
bool CUnk_764d80::Func_764d80(int v) {
    field_c = field_c;
    if (count < capacity) {
        data[count] = v;
        count = count + 1;
        return true;
    }
    return false;
}
