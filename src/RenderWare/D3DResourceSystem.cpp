#include "Placeable.h"
#include "RdataConsts.h"
#include "Vector.h"
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include "RwD3D9Raster.h"
#include "Pool.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "RwCamera.h"
#include "RwRaster.h"
#include "RwVideoMode.h"
#include "AEAudioGameState.h"
#include "DataGlobalsC.h"
#include "D3DTextureBuffer.h"
#include "D3DIndexDataBuffer.h"
#include "GrowableIntArray.h"
#include "rw_api.h"

// Unit 0x763c20-0x7650c0 (split from Entity/Vehicle/VehicleRender.cpp; start: high objmap boundary): pipeline ids, camera
// size, texture pool.
void* Func_763c20(void* obj, RwInt32, RwInt32);                                     // 0x763c20
void* Func_763c40(void* dst, const void* src, RwInt32, RwInt32);                    // 0x763c40
RwInt32 Func_763c90(const void* obj, RwInt32 offset, RwInt32 size);                 // 0x763c90 (the stream size callback)
int gPlugin_94d868 = -1; // 0x94d868

// The growable int array of 0x764510 / 0x7645b0 / 0x764db0 (see GrowableIntArray.h).

// 0x763c20
void* Func_763c20(void* obj, RwInt32, RwInt32) {
    if (gPlugin_94d868 > 0)
        *RWPLUGINOFFSET(int, obj, gPlugin_94d868) = 0;
    return obj;
}
// 0x763c40
void* Func_763c40(void* dst, const void* src, RwInt32, RwInt32) {
    *RWPLUGINOFFSET(int, dst, gPlugin_94d868) = *RWPLUGINOFFSET(const int, src, gPlugin_94d868);
    return dst;
}

// atomic pipeline id read (plugin 0x94d868)
// 0x763c60
RwStream* ReadPipelineId(RwStream* s, RwInt32 len, void* atomic, RwInt32, RwInt32) {
    RwStreamRead(s, RWPLUGINOFFSET(char, atomic, gPlugin_94d868), len);
    return s;
}

// 0x763c90
RwInt32 Func_763c90(const void*, RwInt32, RwInt32) { return 4; }

// Plugin 0x253f2f3 (4 bytes) with stream callbacks; -1 if the stream registration fails.
// 0x763ca0
int Func_763ca0() {
    gPlugin_94d868 = RpAtomicRegisterPlugin(4, 0x253f2f3, Func_763c20, 0, Func_763c40);
    if (gPlugin_94d868 != -1 && RpAtomicRegisterPluginStream(0x253f2f3, ReadPipelineId, 0, Func_763c90) < 0)
        gPlugin_94d868 = -1;
    return gPlugin_94d868 != -1;
}

extern int gScreenH;                                       // 0xca3db4: height

// atomic pipeline id (plugin at 0x94d868)
// 0x763d10
int GetPipelineId(RpAtomic* atomic) { return *RWPLUGINOFFSET(int, atomic, gPlugin_94d868); }
// 0x763d30
void SetPipelineId(RpAtomic* atomic, int id) { *RWPLUGINOFFSET(int, atomic, gPlugin_94d868) = id; }

// Resizes the camera's frame and z buffers to rect (default: the fullscreen mode's size, or the
// frame buffer's), sets the view window (aspect fixed in fullscreen, else from the rect) and
// stores the size as the window size.
// 0x763d50
void CameraSize(RwCamera* cam, RwRect* rect, float viewWindow, float aspect) {
    if (!cam)
        return;
    RwVideoMode vm;
    RwEngineGetVideoModeInfo(&vm, RwEngineGetCurrentVideoMode());
    int w = cam->frameBuffer->width, h = cam->frameBuffer->height;
    RwRect r;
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
    RwCameraSetViewWindow(cam, (const RwV2d *)vw);
    gScreenW = rect->w;
    gScreenH = rect->h;
}


// 0x763e50
void DestroyCameraAndRasters(RwCamera* camera) {
    if (camera) {
        RwFrame* frame = camera->object.object.parent;
        if (frame) {
            _rwObjectHasFrameSetFrame(camera, 0);
            RwFrameDestroy(frame);
        }
        RwRaster* raster = camera->frameBuffer; // +0x60
        if (raster) {
            RwRaster* parent = raster->parent;
            RwRasterDestroy(raster);
            if (parent && parent != raster)
                RwRasterDestroy(parent);
        }
        raster = camera->zBuffer; // +0x64
        if (raster) {
            RwRaster* parent = raster->parent;
            RwRasterDestroy(raster);
            if (parent && parent != raster)
                RwRasterDestroy(parent);
        }
        RwCameraDestroy(camera);
    }
}

// Texture pools: entry 0 at 0xd13c78 makes new textures (0x764030), entries 1.. keep released
// square textures by (format, size, levels) for reuse. Layout from 0x764610 and 0x764a50.
// (D3DTextureBuffer.h; entry 0 of the table holds the textures of any format and size)
D3DTextureBuffer gTexPools[17]; // 0xd13c78
int gNumTexPools; // 0xd13c70
extern IDirect3DDevice9* gDevice;   // 0xd23768

// 0x763f40
void D3DTextureBuffer::Setup(D3DFORMAT f, int sz, int lv, int cap) {
    m_Format = f;
    m_Width = sz;
    m_Levels = lv;
    m_Textures = new IDirect3DTexture9*[cap];
    m_Capacity = cap;
    m_NumTextures = 0;
    m_NumTexturesCounter = 0;
}

// Takes a released texture of this format and size (one level, or a full chain) out of the list.
// 0x764030
IDirect3DTexture9* D3DTextureBuffer::Pop(D3DFORMAT f, int w, int h, int lv) {
    int i = m_NumTextures;
    while (i) {
        IDirect3DTexture9* t = m_Textures[--i];
        if ((t->GetLevelCount() == 1) == lv) {
            D3DSURFACE_DESC d;
            t->GetLevelDesc(0, &d);
            if (d.Format == f && d.Width == (UINT)w && d.Height == (UINT)h) {
                m_NumTextures--;
                if (m_NumTextures > 0 && m_NumTextures != i)
                    m_Textures[i] = m_Textures[m_NumTextures];
                return t;
            }
        }
    }
    return 0;
}

// new capacity; textures beyond it are released
// 0x7640f0
void D3DTextureBuffer::Resize(int cap) {
    if (cap == m_Capacity)
        return;
    IDirect3DTexture9** d = new IDirect3DTexture9*[cap];
    for (int i = 0; i < m_NumTextures && i < cap; i++)
        d[i] = m_Textures[i];
    if (cap < m_NumTextures) {
        int i = cap;
        do {
            m_Textures[i]->Release();
            ++i;
        } while (i < m_NumTextures);
    }
    delete m_Textures;
    m_Textures = d;
    m_Capacity = cap;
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
            D3DTextureBuffer* p = &gTexPools[i];
            if ((float)p->m_Width == fw && levels == p->m_Levels && fmt == p->m_Format) {
                IDirect3DTexture9* tex = 0;
                if (p->m_NumTextures) {
                    p->m_NumTexturesCounter--;
                    tex = p->m_Textures[--p->m_NumTextures];
                }
                *out = (void*)tex;
                if (tex)
                    return S_OK;
                goto create;
            }
        }
    }
    *out = gTexPools[0].Pop(fmt, w, h, levels);
    if (*out)
        return S_OK;
create:
    return gDevice->CreateTexture(w, h, levels, 0, fmt, D3DPOOL_MANAGED, (IDirect3DTexture9**)out, NULL);
}

// The index buffer lists (D3DIndexDataBuffer.h): 16 size classes of 100 indices and the one for the bigger ones;
// each starts with room for 16.
extern int gNumTexPools;                         // 0xd13c70
char gD3DResourcePooling = 1; // 0x94d86c name: behaviour: set by SetD3DResourcePooling, tested before a released texture / index buffer goes to a pool
D3DIndexDataBuffer gIndexBufferPools[17]; // 0xd13e58 name: behaviour: the index buffer pools by size class

// 0x764420
void D3DIndexDataBuffer::Resize(int capacity) {
    if (capacity == m_Capacity)
        return;
    IDirect3DIndexBuffer9** data = new IDirect3DIndexBuffer9*[capacity];
    for (int i = 0; i < m_NumIndexBuffers && i < capacity; ++i)
        data[i] = m_IndexBuffers[i];
    if (capacity < m_NumIndexBuffers) {
        int i = capacity;
        do {
            m_IndexBuffers[i]->Release();
            ++i;
        } while (i < m_NumIndexBuffers);
    }
    delete m_IndexBuffers;
    m_IndexBuffers = data;
    m_Capacity = capacity;
}

// the pooled index buffer with the smallest size of at least n indices (removed from the pool)
// 0x764360
IDirect3DIndexBuffer9* D3DIndexDataBuffer::Pop(int n) {
    unsigned best = 0x7fffffff;
    int bi = -1;
    unsigned need = n * 2;
    for (int i = m_NumIndexBuffers; i != 0;) {
        IDirect3DIndexBuffer9* b = m_IndexBuffers[i - 1];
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
    IDirect3DIndexBuffer9* r = m_IndexBuffers[bi];
    int c = --m_NumIndexBuffers;
    if (c > 0 && c != bi)
        m_IndexBuffers[bi] = m_IndexBuffers[c];
    return r;
}

int gTexPoolCursor_d13ff0; // 0xd13ff0
// releases up to n pooled textures, round robin over the pools
// 0x7646e0
void Func_7646e0(int n) {
    int misses = 0;
    int i = gTexPoolCursor_d13ff0;
    while (n && misses < gNumTexPools) {
        D3DTextureBuffer& l = gTexPools[i];
        if (l.m_NumTextures) {
            gTexPoolCursor_d13ff0 = i;
            l.m_NumTexturesCounter--;
            IUnknown* p = l.m_Textures[--l.m_NumTextures];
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

// D3DResourceSystem::CancelBuffering (gta-reversed, by behaviour): every buffer released and its array freed, then
// the buffering flag cleared.
// 0x764b60
void FreeD3dPools_54b() {
    for (int i = 0; i < gNumTexPools; ++i) {
        D3DTextureBuffer& list = gTexPools[i];
        for (int j = 0; j < list.m_NumTextures; ++j)
            list.m_Textures[j]->Release();
        list.m_NumTextures = 0;
        list.m_NumTexturesCounter = 0;
        delete[] list.m_Textures;
        list.m_Textures = 0;
    }
    gNumTexPools = 0;
    for (int i = 0; i < 16; ++i) {
        D3DIndexDataBuffer& list = gIndexBufferPools[i];
        for (int j = 0; j < list.m_NumIndexBuffers; ++j)
            list.m_IndexBuffers[j]->Release();
        list.m_NumIndexBuffers = 0;
        list.m_NumIndexBuffersCounter = 0;
        delete[] list.m_IndexBuffers;
        list.m_IndexBuffers = 0;
    }
    D3DIndexDataBuffer& list = gIndexBufferPools[16]; // the buffer for the big ones (was a second declaration of its list at 0xd13fe0)
    for (int i = 0; i < list.m_NumIndexBuffers; ++i)
        list.m_IndexBuffers[i]->Release();
    list.m_NumIndexBuffers = 0;
    list.m_NumIndexBuffersCounter = 0;
    delete[] list.m_IndexBuffers;
    list.m_IndexBuffers = 0;
    gD3DResourcePooling = 0;
}

// Releases every texture of the pools, the index-buffer entries and the large index buffers, keeping their
// arrays (the counts are cleared). D3DResourceSystem::Shutdown (gta-reversed, by behaviour).
// name: behaviour: releases every pooled texture / index buffer
// 0x764c70
void ReleasePooledD3DResources() {
    for (int i = 0; i < gNumTexPools; ++i) {
        D3DTextureBuffer& list = gTexPools[i];
        for (int j = 0; j < list.m_NumTextures; ++j)
            list.m_Textures[j]->Release();
        list.m_NumTextures = 0;
        list.m_NumTexturesCounter = 0;
    }
    gNumTexPools = 0;
    for (int i = 0; i < 16; ++i) {
        D3DIndexDataBuffer& list = gIndexBufferPools[i];
        for (int j = 0; j < list.m_NumIndexBuffers; ++j)
            list.m_IndexBuffers[j]->Release();
        list.m_NumIndexBuffers = 0;
        list.m_NumIndexBuffersCounter = 0;
    }
    D3DIndexDataBuffer& list = gIndexBufferPools[16];
    for (int i = 0; i < list.m_NumIndexBuffers; ++i)
        list.m_IndexBuffers[i]->Release();
    list.m_NumIndexBuffers = 0;
    list.m_NumIndexBuffersCounter = 0;
}

// an index buffer for n indices: from the pool of its 100-index size class (or the best fitting big
// one), else a new managed 16-bit one
// 0x764880
HRESULT CreateIndexBuffer_764880(int n, int unused, IDirect3DIndexBuffer9** out) {
    int k = (n - 1) / 100;
    int size = (k + 1) * 100;
    if (k < 16) {
        D3DIndexDataBuffer* e = &gIndexBufferPools[k];
        IDirect3DIndexBuffer9* b;
        if (e->m_NumIndexBuffers) {
            e->m_NumIndexBuffersCounter--;
            b = e->m_IndexBuffers[--e->m_NumIndexBuffers];
        } else
            b = 0;
        *out = b;
        if (b) {
            D3DINDEXBUFFER_DESC d;
            b->GetDesc(&d);
            return S_OK;
        }
    } else {
        *out = gIndexBufferPools[16].Pop(size);
        if (*out)
            return S_OK;
    }
    return gDevice->CreateIndexBuffer(size * 2, D3DUSAGE_WRITEONLY, D3DFMT_INDEX16, D3DPOOL_MANAGED, out, 0);
}

int gPoolCursor_d13ff4; // 0xd13ff4
// releases up to n pooled resources: the last list first, then the 16 others round robin
// 0x764920
void Func_764920(int n) {
    int misses = 0;
    if (!n)
        return;
    D3DIndexDataBuffer& first = gIndexBufferPools[16];
    while (first.m_NumIndexBuffers) {
        first.m_NumIndexBuffersCounter--;
        IUnknown* p = first.m_IndexBuffers[--first.m_NumIndexBuffers];
        if (!p)
            break;
        p->Release();
        if (!--n)
            return;
    }
    while (n && misses < 16) {
        D3DIndexDataBuffer& l = gIndexBufferPools[gPoolCursor_d13ff4];
        if (l.m_NumIndexBuffers) {
            l.m_NumIndexBuffersCounter--;
            IUnknown* p = l.m_IndexBuffers[--l.m_NumIndexBuffers];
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
    gD3DResourcePooling = 1;
    gTexPools[0].m_Format = (D3DFORMAT)0;
    gTexPools[0].m_Width = 0;
    gTexPools[0].m_Levels = -1;
    gTexPools[0].m_Textures = new IDirect3DTexture9*[16];
    gTexPools[0].m_Capacity = 0x10;
    gTexPools[0].m_NumTextures = 0;
    gTexPools[0].m_NumTexturesCounter = 0;
    int v = 100;
    for (int i = 0; i < 16; i++, v += 100) {
        gIndexBufferPools[i].m_Format = (D3DFORMAT)0x65;
        gIndexBufferPools[i].m_MaxNumIndices = v;
        gIndexBufferPools[i].m_IndexBuffers = new IDirect3DIndexBuffer9*[16];
        gIndexBufferPools[i].m_Capacity = 0x10;
        gIndexBufferPools[i].m_NumIndexBuffers = 0;
        gIndexBufferPools[i].m_NumIndexBuffersCounter = 0;
    }
    gIndexBufferPools[16].m_Format = (D3DFORMAT)0x65;
    gIndexBufferPools[16].m_MaxNumIndices = 0;
    gIndexBufferPools[16].m_IndexBuffers = new IDirect3DIndexBuffer9*[16];
    gIndexBufferPools[16].m_NumIndexBuffers = 0;
    gIndexBufferPools[16].m_NumIndexBuffersCounter = 0;
    gIndexBufferPools[16].m_Capacity = 0x10;
}

extern char gD3DResourcePooling; // 0x94d86c: texture pooling on
// name: behaviour: sets the flag ReleasePooledTexture/ReleaseIndexBuffer test to pool
// 0x764d40
void SetD3DResourcePooling(char on) { gD3DResourcePooling = on; }

// Push t while count < capacity. The original also reads and writes the counter back (kept volatile: a no-op).
// 0x764d50
bool D3DTextureBuffer::PushWithoutIncreasingCounter(IDirect3DTexture9* t) {
    volatile int& keep = m_NumTexturesCounter;
    keep = keep;
    if (m_NumTextures < m_Capacity) {
        m_Textures[m_NumTextures] = t;
        m_NumTextures = m_NumTextures + 1;
        return true;
    }
    return false;
}

// appends a0; doubles the capacity until there is room
// 0x764db0
void CGrowableIntArray::Func_764db0(int a0) {
    if (m_Count >= m_Capacity) {
        int i;
        for (i = 0; m_Count >= m_Capacity; i++) {
            Func_7645b0(m_Capacity + m_Capacity);
        }
    }
    m_Data[m_Count] = a0;
    m_Count++;
}

// 0x764df0
void ReleasePooledTexture_764df0(IDirect3DTexture9* t) {
    int lv = 1;
    if (gD3DResourcePooling) {
        if (t->GetLevelCount() > 1)
            lv = 0;
        D3DSURFACE_DESC d;
        t->GetLevelDesc(0, &d);
        if (d.Width == d.Height && gNumTexPools > 1) {
            float fw = (float)d.Width;
            for (int i = 1; i < gNumTexPools; i++) {
                D3DTextureBuffer* p = &gTexPools[i];
                if ((float)p->m_Width == fw && d.Format == p->m_Format && lv == p->m_Levels) {
                    p->m_NumTexturesCounter++;
                    if (p->m_NumTextures < p->m_Capacity) {
                        p->m_Textures[p->m_NumTextures++] = t;
                        return;
                    }
                    p->Resize(p->m_Capacity * 2);
                    p->PushWithoutIncreasingCounter(t);
                    return;
                }
            }
        }
        if (gNumTexPools < 0x11 && d.Width == d.Height && d.Width >= 0x20) {
            if (d.Width <= 0x100) {
                D3DTextureBuffer* p = &gTexPools[gNumTexPools];
                p->Setup(d.Format, d.Width, lv, 0x10);
                p->m_NumTexturesCounter++;
                if (p->m_NumTextures < p->m_Capacity)
                    p->m_Textures[p->m_NumTextures++] = t;
                gNumTexPools++;
                return;
            }
        } else if (d.Width <= 0x100 && d.Height <= 0x100) {
            D3DTextureBuffer* p = &gTexPools[0];
            p->m_NumTexturesCounter++;
            if (p->m_NumTextures >= p->m_Capacity) {
                p->Resize(p->m_Capacity * 2);
                if (p->m_NumTextures >= p->m_Capacity)
                    return;
            }
            p->m_Textures[p->m_NumTextures++] = t;
            return;
        }
    }
    t->Release();
}

// gives an index buffer back to the pool of its size class (or the big one); with pooling off it is
// released first and still pooled, as in the original
// 0x764fd0
void ReleaseIndexBuffer(IDirect3DIndexBuffer9* b) {
    if (!gD3DResourcePooling) {
#ifdef GTA_PORT
        // the original pools the buffer it has just released (sic); with the port's d3d the Release deletes it,
        // and GetDesc below runs on freed memory (crash when a game is loaded from the pause menu)
        b->Release();
        return;
#else
        b->Release();
#endif
    }
    D3DINDEXBUFFER_DESC d;
    b->GetDesc(&d);
    unsigned k = ((d.Size >> 1) - 1) / 100;
    if (k < 16) {
        D3DIndexDataBuffer* e = &gIndexBufferPools[k];
        int n = e->m_NumIndexBuffers;
        e->m_NumIndexBuffersCounter += 1;
        if (n >= e->m_Capacity) {
            e->Resize(e->m_Capacity * 2);
            n = e->m_NumIndexBuffers;
            if (n >= e->m_Capacity)
                return;
        }
        e->m_IndexBuffers[n] = b;
        e->m_NumIndexBuffers += 1;
    } else {
        D3DIndexDataBuffer* e = &gIndexBufferPools[16];
        e->m_NumIndexBuffersCounter += 1;
        if (e->m_NumIndexBuffers >= e->m_Capacity) {
            e->Resize(e->m_Capacity * 2);
            if (e->m_NumIndexBuffers >= e->m_Capacity)
                return;
        }
        e->m_IndexBuffers[e->m_NumIndexBuffers] = b;
        e->m_NumIndexBuffers += 1;
    }
}


// Releases every texture, then empties the list (keeps the array).
// 0x763f90
void D3DTextureBuffer::Clear() {
    for (int i = 0; i < m_NumTextures; i++) {
        IDirect3DTexture9* e = m_Textures[i];
        e->Release();
    }
    m_NumTextures = 0;
    m_NumTexturesCounter = 0;
}

// Same as Clear, then frees the array.
// 0x763fc0
void D3DTextureBuffer::Destroy() {
    for (int i = 0; i < m_NumTextures; i++) {
        IDirect3DTexture9* e = m_Textures[i];
        e->Release();
    }
    void* arr = m_Textures;
    m_NumTextures = 0;
    m_NumTexturesCounter = 0;
    if (arr) {
        operator delete(arr);
        m_Textures = 0;
    }
}

// Appends p if there is room (no growth); returns false when full.
// 0x7640c0
bool D3DTextureBuffer::Push(IDirect3DTexture9* p) {
    m_NumTexturesCounter++;
    if (m_NumTextures < m_Capacity) {
        m_Textures[m_NumTextures] = p;
        m_NumTextures++;
        return true;
    }
    return false;
}


// Estimated bytes of the list's textures: a sum of width*height per element, each one scaled by 4/3 (unsigned,
// via the RenderWare fix-up) when GetLevelCount (slot 13) returns 0. With a format set: count * the first element's
// size, scaled by 2/3 when its GetLevelCount returns 0.
// 0x764180
int D3DTextureBuffer::GetTotalDataSize() {
    int total = 0;
    D3DSURFACE_DESC d;
    if (m_Format == 0) {
        for (int i = 0; i < m_NumTextures; i++) {
            IDirect3DTexture9* e = m_Textures[i];
            e->GetLevelDesc(0, &d);
            int area = (int)d.Width * (int)d.Height;
            if (e->GetLevelCount() == 0)
                total = (int)((double)(unsigned)area * 4.0 / 3.0 + (double)total);
            else
                total += area;
        }
        return total;
    }
    if (m_NumTextures == 0)
        return 0;
    IDirect3DTexture9* e = m_Textures[0];
    e->GetLevelDesc(0, &d);
    int n = m_NumTextures * (int)d.Height * (int)d.Width;
    if (e->GetLevelCount() == 0)
        return (int)((float)n * 1.3333334f);
    return n;
}

// Stores the format and the max index count, allocates n pointers (all-ones size on overflow), capacity n, empty.
// 0x764270
void D3DIndexDataBuffer::Setup(D3DFORMAT a, int b, unsigned n) {
    m_Format = a;
    m_MaxNumIndices = b;
    m_IndexBuffers = new IDirect3DIndexBuffer9*[n];
    m_Capacity = (int)n;
    m_NumIndexBuffers = 0;
    m_NumIndexBuffersCounter = 0;
}

// Releases every buffer, then empties the list (keeps the array).
// 0x7642c0
void D3DIndexDataBuffer::Clear() {
    for (int i = 0; i < m_NumIndexBuffers; i++) {
        IDirect3DIndexBuffer9* e = m_IndexBuffers[i];
        e->Release();
    }
    m_NumIndexBuffers = 0;
    m_NumIndexBuffersCounter = 0;
}

// Same as Clear, then frees the array.
// 0x7642f0
void D3DIndexDataBuffer::Destroy() {
    for (int i = 0; i < m_NumIndexBuffers; i++) {
        IDirect3DIndexBuffer9* e = m_IndexBuffers[i];
        e->Release();
    }
    IDirect3DIndexBuffer9** arr = m_IndexBuffers;
    m_NumIndexBuffers = 0;
    m_NumIndexBuffersCounter = 0;
    if (arr) {
        operator delete(arr);
        m_IndexBuffers = 0;
    }
}

// Appends p if there is room (no growth); returns false when full.
// 0x7643f0
bool D3DIndexDataBuffer::Push(IDirect3DIndexBuffer9* p) {
    m_NumIndexBuffersCounter++;
    if (m_NumIndexBuffers < m_Capacity) {
        m_IndexBuffers[m_NumIndexBuffers] = p;
        m_NumIndexBuffers++;
        return true;
    }
    return false;
}

// Without a format (never the case here): the sum of every buffer's size. Otherwise: count * the size of
// the first one (an estimate). The size is D3DINDEXBUFFER_DESC::Size, from GetDesc (vtable slot 13).
// 0x7644b0
int D3DIndexDataBuffer::GetTotalDataSize() {
    D3DINDEXBUFFER_DESC out;
    int total = 0;
    if (m_Format == 0) {
        for (int i = 0; i < m_NumIndexBuffers; i++) {
            IDirect3DIndexBuffer9* e = m_IndexBuffers[i];
            e->GetDesc(&out);
            total += out.Size;
        }
    } else if (m_NumIndexBuffers != 0) {
        m_IndexBuffers[0]->GetDesc(&out);
        return m_NumIndexBuffers * out.Size;
    }
    return total;
}

// Push p while count < capacity. The original also reads and writes the counter back (kept volatile: a no-op).
// 0x764d80
bool D3DIndexDataBuffer::PushWithoutIncreasingCounter(IDirect3DIndexBuffer9* p) {
    volatile int& keep = m_NumIndexBuffersCounter;
    keep = keep;
    if (m_NumIndexBuffers < m_Capacity) {
        m_IndexBuffers[m_NumIndexBuffers] = p;
        m_NumIndexBuffers = m_NumIndexBuffers + 1;
        return true;
    }
    return false;
}

// capacity = n, data = n ints (all-ones size on overflow), count = 0.
// 0x764510
void CGrowableIntArray::Func_764510(unsigned n) {
    int* p = new int[n];
    m_Capacity = (int)n;
    m_Data = p;
    m_Count = 0;
}

// Resize to n ints: reallocates when n differs, copies min(n, count) old elements.
// 0x7645b0
void CGrowableIntArray::Func_7645b0(int n) {
    if (n == m_Capacity)
        return;
    int* p = new int[n];
    for (int i = 0; i < m_Count && i < n; i++)
        p[i] = m_Data[i];
    operator delete(m_Data);
    m_Data = p;
    m_Capacity = n;
}

// 0x764550 target: ??1CGrowableIntArray@@QAE@XZ
CGrowableIntArray::~CGrowableIntArray() {
    if (m_Data) {
        operator delete(m_Data);
        m_Data = 0;
    }
    m_Count = 0;
}

// 0x764760 draft: the original converts st(0) to int in _ftol2_sse without an argument. This
// draft passes the value as a double argument, so it is not expected to match yet.

// Sums the pool entries' texture sizes (D3DResourceSystem::GetTotalPixelsSize, gta-reversed, by behaviour: count * w * h,
// or per-item area in the format-less pool), each entry's body is D3DTextureBuffer::GetTotalDataSize inlined,
// converting each subtotal through _ftol2_sse.
// 0x764760
int Func_764760() {
    int total = 0;
    int n = gNumTexPools;
    if (n == 0)
        return 0;
    int idx = n;
    do {
        idx--;
        D3DTextureBuffer* pool = &gTexPools[idx];
        D3DSURFACE_DESC buf;
        int sub = 0;
        if (pool->m_Format == 0) {
            for (int j = 0; j < pool->m_NumTextures; j++) {
                IDirect3DTexture9* obj = pool->m_Textures[j];
                obj->GetLevelDesc(0, &buf);
                IDirect3DTexture9* obj2 = pool->m_Textures[j];
                if (obj2->GetLevelCount() == 0) {
                    int prod = buf.Height * buf.Width;
                    double v = (double)prod;
                    if (prod < 0)
                        v += 4294967300.0f;
                    v = v * 4.0 / 3.0 + (double)sub;
                    sub = (int)v; // 0x853e30 = _ftol
                } else {
                    sub += buf.Height * buf.Width;
                }
            }
        } else if (pool->m_NumTextures != 0) {
            IDirect3DTexture9* obj = pool->m_Textures[0];
            obj->GetLevelDesc(0, &buf);
            sub = pool->m_NumTextures * buf.Height * buf.Width;
            IDirect3DTexture9* obj2 = pool->m_Textures[0];
            if (obj2->GetLevelCount() == 0)
                sub = (int)((double)sub * 1.3333334f); // 0x853e30 = _ftol
        }
        total += sub;
    } while (idx != 0);
    return total;
}

// D3DResourceSystem::GetTotalIndexDataSize (gta-reversed, by behaviour): the sum over the 17 index buffer lists.
// 0x7649d0
int Func_7649d0() {
    int total = 0;
    for (int i = 0; i < 17; i++)
        total += gIndexBufferPools[i].GetTotalDataSize();
    return total;
}
