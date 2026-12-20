#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "MemoryHeap.h"
#include "Timer.h"
#include "Zone.h"
#include "DataGlobalsC.h"
#include "rw_api.h"
#include "RpLight.h"
#include "FileIO.h"
#include "app_light.h"
// Ownership inferred from monotone data order; see build/global-ownership/batch02/plan.json.
float gAmbientCol2[3]; // 0xd13c1c
float gAmbientCol[4]; // 0xd13c2c
float gDirCol_d13c0c[3]; // 0xd13c0c
RpLight* gAmbientLight; // 0xd13c40
RpLight* gDirLight; // 0xd13c44


int gNumPointLights_d13c60; // 0xd13c60
float gPointLightStrength_d13bd4[6]; // 0xd13bd4
float gDirColOut_d13bec[4]; // 0xd13bec
float gAmbColOut_d13bfc[4]; // 0xd13bfc
float gTcAmbBase[3]; // 0xc0d048 (b, g, r order: +0 used for blue)
unsigned char g_94d838[8] = {0, 255, 0, 0, 255, 255}; // 0x94d838
unsigned char g_94d840[8] = {0, 0, 255, 0, 255, 0, 255}; // 0x94d840
unsigned char g_94d848[8] = {0, 0, 0, 255, 0, 255, 255}; // 0x94d848
unsigned g_d13c68; // 0xd13c68
void StreamingDisableTimer();                                  // 0x57a8b0
void StreamingEnableTimer();                                  // 0x57a920
float gSavedDirCol_d13bb4[4]; // 0xd13bb4 (for 0x762db0)
float gSavedAmbCol_d13bc4[4]; // 0xd13bc4
extern float g_94d1ec[4];            // 0x94d1ec
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; the header is Android's handlingMgr.h: static const GAME_ACCELERATION_CONST).
float gGameAccelerationConst_applight = 0.0004f; // 0x94d808
// 0x89cef0 target: ??__EgGameAccelerationConstX10_applight@@YAXXZ
float gGameAccelerationConstX10_applight = gGameAccelerationConst_applight * 10.0; // 0xd13788

// 0x7625a0
RpWorld* RemoveWorldLights_54b(RpWorld* world) {
    if (!world)
        return world;
    if (gAmbientLight) {
        RpWorldRemoveLight(world, gAmbientLight);
        RpLightDestroy(gAmbientLight);
        gAmbientLight = 0;
    }
    if (gDirLight) {
        RpWorldRemoveLight(world, gDirLight);
        RwFrameDestroy(gDirLight->object.parent);
        RpLightDestroy(gDirLight);
        gDirLight = 0;
    }
    for (int i = 0; i < 6; ++i) {
        RpLight*& light = gExtraLights[i];
        if (light) {
            RpWorldRemoveLight(world, light);
            RwFrameDestroy(light->object.parent);
            RpLightDestroy(light);
            light = 0;
        }
    }
    return world;
}

// uses one of the 4 directional extra lights (6 inside interiors) for a light from direction (dx dy dz)
// of colour (r g b): a free one, else the weakest weaker than this one
// 0x7626b0
void AddDirectionalLight(void* world, float dx, float dy, float dz, float r, float g, float b) {
    float col[4];
    col[0] = r;
    col[1] = g;
    float m = r;
    if (!(r > g))
        m = g;
    float strength = m > b ? m : b;
    int best = -1;
    int max = gCurrArea ? 6 : 4;
    int slot = gNumPointLights_d13c60;
    if (slot >= max) {
        float least = strength;
        for (int i = 0; i < max; i++)
            if (gPointLightStrength_d13bd4[i] < least) {
                least = gPointLightStrength_d13bd4[i];
                best = i;
            }
        slot = best;
    }
    if (slot < 0)
        return;
    col[2] = b;
    RpLightSetColor(gExtraLights[slot], (const RwRGBAReal *)col);
    RwFrame* f = gExtraLights[slot]->object.parent;
    f->modelling.at.x = -dx; // +0x30..+0x38 of the frame = its local matrix's at vector (offsets from the code)
    f->modelling.at.y = -dy;
    f->modelling.at.z = -dz;
    RwMatrixUpdate(&f->modelling);
    RwFrameUpdateObjects(f);
    gExtraLights[slot]->object.flags = 1;
    gPointLightStrength_d13bd4[slot] = strength;
    gNumPointLights_d13c60 = gNumPointLights_d13c60 + 1 < max ? gNumPointLights_d13c60 + 1 : max;
}

// the six point lights off
// 0x762880
void Func_762880(void*) { // the argument is not read (0x73f080 passes the world)
    for (int i = 0; i < 6; i++)
        gExtraLights[i]->object.flags = 0;
    gNumPointLights_d13c60 = 0;
}

// directional light flags off / on
// 0x762b10
void Func_762b10() { gDirLight->object.flags = 0; }
// 0x762b20
void Func_762b20() { gDirLight->object.flags = 1; }

// the ambient light back to the time-cycle colour
// 0x762be0
void Func_762be0() { RpLightSetColor(gAmbientLight, (const RwRGBAReal *)gAmbientCol); }
// 0x762c00
void SetAmbientColour(const float* rgba) { RpLightSetColor(gAmbientLight, (const RwRGBAReal *)rgba); }
// 0x762c20
void SetDirectionalColour(const float* rgba) { RpLightSetColor(gDirLight, (const RwRGBAReal *)rgba); }

// Unit 0x762390-0x763a90 (split from Entity/Vehicle/VehicleRender.cpp; start: medium objmap boundary).
// heap init over mem: one free block spanning it, an end marker block, the free list between the
// sentinel nodes at +0x8 / +0x20; with lists, 0x40 size-class lists of 0x3c-byte heads (+0x38)
// 0x763960
void CMemoryHeap::Init(void* mem, unsigned size, int lists) {
    m_FirstBlock = (HeapBlockDesc*)mem;
    // raw: the end marker block is the final header in the heap's memory
    HeapBlockDesc* last = (HeapBlockDesc*)((char*)mem + size) - 1;
    m_LastBlock = last;
    m_nMemId = -1;
    m_nMemUsed = 0;
    m_bMovingRestricted = 1;
    last->m_bInUse = 1;
    m_LastBlock->m_nMemId = -1;
    m_LastBlock->m_nSize = 0;
    m_LastBlock->m_PrevBlock = m_FirstBlock;
    m_FirstBlock->m_nSize = size - 2 * sizeof(HeapBlockDesc);
    m_FirstBlock->m_bInUse = 0;
    m_FirstBlock->m_PrevBlock = 0;
    m_FreeListEnd.m_nSize = 0x7fffffff;
    m_FreeListEnd.m_Prev = &m_FreeListBegin;
    m_FreeListBegin.m_Next = &m_FreeListEnd;
    HeapFreeBlockDesc* first = (HeapFreeBlockDesc*)m_FirstBlock;
    first->m_Next = m_FreeListBegin.m_Next;
    m_FreeListBegin.m_Next->m_Prev = first;
    first->m_Prev = &m_FreeListBegin;
    m_FreeListBegin.m_Next = first;
    m_paCommonSizes = 0;
    if ((char)lists) {
        m_paCommonSizes = (CommonSize*)Malloc(0x40 * sizeof(CommonSize));
        if (!m_paCommonSizes) return;
        for (int i = 0, sz = 0x10; i < 0x40; i++, sz += 0x10) {
            CommonSize* l = &m_paCommonSizes[i];
            l->m_ListEnd.m_Prev = &l->m_ListStart;
            l->m_NumFails = 0;
            l->m_NumFreeBlocks = 0;
            l->m_ListStart.m_Next = &l->m_ListEnd;
            l->m_BlockSize = sz;
        }
    }
}

// fixed lights for the 3d markers: ambient 0.6 grey, directional white (the argument is not read)
// 0x7628c0
void Func_7628c0(float f) {
    gAmbColOut_d13bfc[0] = gAmbientCol[0] * f;
    gAmbColOut_d13bfc[1] = gAmbientCol[1] * f;
    gAmbColOut_d13bfc[2] = gAmbientCol[2] * f;
    gDirColOut_d13bec[0] = gDirCol_d13c0c[0] * f;
    gDirColOut_d13bec[1] = gDirCol_d13c0c[1] * f;
    gDirColOut_d13bec[2] = f * gDirCol_d13c0c[2];
    RpLightSetColor(gAmbientLight, (const RwRGBAReal *)gAmbColOut_d13bfc);
    RpLightSetColor(gDirLight, (const RwRGBAReal *)gDirColOut_d13bec);
}

// 0x762950
void Func_762950(float f) {
    if (gTimeMs & 0x100) {
        gAmbColOut_d13bfc[0] = 1.0f;
        gAmbColOut_d13bfc[1] = 1.0f;
        gAmbColOut_d13bfc[2] = 1.0f;
        gDirColOut_d13bec[0] = gDirCol_d13c0c[0];
        gDirColOut_d13bec[1] = gDirCol_d13c0c[1];
        gDirColOut_d13bec[2] = gDirCol_d13c0c[2];
        RpLightSetColor(gAmbientLight, (const RwRGBAReal *)gAmbColOut_d13bfc);
        RpLightSetColor(gDirLight, (const RwRGBAReal *)gDirColOut_d13bec);
        return;
    }
    Func_7628c0(f * 0.75);
}

// 0x7629e0
void Func_7629e0(float f) {
    if (gTimeMs & 0x100) {
        gAmbColOut_d13bfc[0] = 0.65f;
        gAmbColOut_d13bfc[1] = 0.65f;
        gAmbColOut_d13bfc[2] = 0.65f;
        gDirColOut_d13bec[0] = gDirCol_d13c0c[0];
        gDirColOut_d13bec[1] = gDirCol_d13c0c[1];
        gDirColOut_d13bec[2] = gDirCol_d13c0c[2];
        RpLightSetColor(gAmbientLight, (const RwRGBAReal *)gAmbColOut_d13bfc);
        RpLightSetColor(gDirLight, (const RwRGBAReal *)gDirColOut_d13bec);
        return;
    }
    Func_7628c0(f * (double)0.9f);
}

// 0x762b30
void Func_762b30(int n) {
    int i = n - 7 * (n / 7);
    int a = g_94d838[i];
    n = a;
    gAmbColOut_d13bfc[0] = (float)n / 255.0;
    int b = g_94d840[i];
    n = b;
    gAmbColOut_d13bfc[1] = (float)n / 255.0;
    n = g_94d848[i];
    gAmbColOut_d13bfc[2] = (float)n / 255.0;
    RpLightSetColor(gAmbientLight, (const RwRGBAReal *)gAmbColOut_d13bfc);
}

// 0x762e70
char* Func_762e70(char* p) { return p - sizeof(HeapBlockDesc); }

// 0x762e80
char* Func_762e80(char* p) { return p + sizeof(HeapBlockDesc); }

// 0x762e90
char* Func_762e90(char* p) { return p - sizeof(HeapBlockDesc); }

// gta-reversed HeapBlockDesc::_GetNextLocatedBlock
// 0x762e60
HeapBlockDesc* Func_762e60(HeapBlockDesc* p0) { return p0->After(p0->m_nSize); }

// 0x762ea0
void CommonSize::Init(unsigned sz) {
    m_ListStart.m_Next = &m_ListEnd;
    m_ListEnd.m_Prev = (HeapFreeBlockDesc*)this;
    m_BlockSize = sz;
    m_NumFails = 0;
    m_NumFreeBlocks = 0;
}

// 0x762ef0
void HeapFreeBlockDesc::InsertHeapFreeBlock(HeapFreeBlockDesc* n) {
    n->m_Next = m_Next;
    m_Next->m_Prev = n;
    n->m_Prev = this;
    m_Next = n;
}

// 0x762f10
HeapFreeBlockDesc* HeapFreeBlockDesc::FindSmallestFreeBlock(unsigned sz) {
    HeapFreeBlockDesc* p = m_Next;
    while (p->m_nSize < sz)
        p = p->m_Next;
    return p;
}

// 0x762f90
void HeapFreeBlockDesc::ReplaceHeapFreeBlock(HeapFreeBlockDesc* n) {
    n->m_Next = m_Next;
    m_Next->m_Prev = n;
    n->m_Prev = m_Prev;
    m_Prev->m_Next = n;
}

// 0x7632b0
void Func_7632b0(char* p, int v) { ((HeapBlockDesc*)p - 1)->m_pDebugInfo = v; } // p: the block's data

// 0x7632c0
int Func_7632c0(char* p) { return ((HeapBlockDesc*)p - 1)->m_pDebugInfo; } // p: the block's data

// 0x7633c0
void CommonSize::Free(HeapFreeBlockDesc* n) {
    n->m_Next = m_ListStart.m_Next;
    m_ListStart.m_Next->m_Prev = n;
    n->m_Prev = &m_ListStart;
    m_NumFreeBlocks++;
    m_ListStart.m_Next = n;
}

// 0x763270
void CMemoryHeap::RegisterMalloc(HeapFreeBlockDesc* p0) {
    p0->m_bInUse = 1;
    p0->m_nMemId = m_nMemId;
    m_nMemUsed += p0->m_nSize + sizeof(HeapBlockDesc);
}

// 0x763290
void CMemoryHeap::RegisterFree(HeapFreeBlockDesc* p0) { m_nMemUsed -= sizeof(HeapBlockDesc) + p0->m_nSize; }

// 0x763030
void Func_763030() {}

// 0x763040
void CMemoryHeap::IntegrityCheck() {
    HeapFreeBlockDesc* p;
    for (p = m_FreeListBegin.m_Next; p != &m_FreeListEnd; p = p->m_Next) {
    }
    if (m_paCommonSizes) {
        CommonSize* b = m_paCommonSizes;
        for (int n = 0x40; n != 0; --n) {
            p = b->m_ListStart.m_Next;
            while (p != &b->m_ListEnd)
                p = p->m_Next;
            ++b;
        }
    }
    HeapBlockDesc* piVar3 = m_LastBlock;
    int local_54[20];
    local_54[0] = 0;
    local_54[1] = 0;
    local_54[2] = 0;
    local_54[3] = 0;
    local_54[4] = 0;
    local_54[5] = 0;
    local_54[6] = 0;
    local_54[7] = 0;
    local_54[8] = 0;
    local_54[9] = 0;
    local_54[10] = 0;
    local_54[11] = 0;
    local_54[12] = 0;
    local_54[13] = 0;
    local_54[14] = 0;
    local_54[15] = 0;
    local_54[16] = 0;
    local_54[17] = 0;
    local_54[18] = 0;
    local_54[19] = 0;
    for (HeapBlockDesc* piVar4 = m_FirstBlock; piVar4 != piVar3; piVar4 = piVar4->After(piVar4->m_nSize)) {
        if (piVar4->m_bInUse != 0 && piVar4->m_nMemId != -1)
            local_54[piVar4->m_nMemId] += piVar4->m_nSize + sizeof(HeapBlockDesc);
    }
    for (HeapBlockDesc* q = piVar3->m_PrevBlock; q != 0; q = q->m_PrevBlock) {
    }
}

// heap dump to heap.txt: a marker per block, '*' for free ones, a "%5dK:" line header every 64 chars
// 0x763160
void CMemoryHeap::ParseHeap() {
    unsigned count = 0;
    char label[16];
    FILE* fd = FileOpenWrite("heap.txt");
    StreamingDisableTimer();
    HeapBlockDesc* blk = m_FirstBlock;
    if ((uintptr_t)blk < (uintptr_t)m_LastBlock) {
        do {
            unsigned n = blk->m_nSize >> 4;
            unsigned char t = (unsigned char)blk->m_nMemId;
            char c;
            if (t == 0)
                c = '*';
            else
                c = (char)(t + 0x40);
            if ((count & 0x3f) == 0) {
                sprintf(label, "\n%5dK:", (int)count / 64);
                FileWrite(fd, label, 8);
            }
            FileWrite(fd, "#", 1);
            while (count = count + 1, n != 0) {
                n--;
                if ((count & 0x3f) == 0) {
                    sprintf(label, "\n%5dK:", (int)count / 64);
                    FileWrite(fd, label, 8);
                }
                FileWrite(fd, &c, 1);
            }
            blk = blk->After(blk->m_nSize);
        } while ((uintptr_t)blk < (uintptr_t)m_LastBlock);
    }
    StreamingEnableTimer();
    FileClose(fd);
}

// split the free block dst to sz bytes (end = the block after it); the rest is merged with
// free neighbours and put back in the size lists or the sorted list. Thiscall, ret 0xc.
// 0x763400
void CMemoryHeap::FillInBlockData(HeapFreeBlockDesc* dst, HeapBlockDesc* endBlock, unsigned sz) {
    HeapBlockDesc* end = endBlock;
    HeapFreeBlockDesc* d = dst;
    HeapFreeBlockDesc* nb = (HeapFreeBlockDesc*)d->After(sz);
    d->m_nSize = sz;
    if ((uintptr_t)nb < (uintptr_t)(end - 1)) {
        d->m_bInUse = 1;
        dst->m_nMemId = (short)m_nMemId;
        m_nMemUsed += sz + sizeof(HeapBlockDesc);
        nb->m_nSize = nb->SizeUntil(end);
        nb->m_PrevBlock = (HeapBlockDesc*)d;
        nb->m_bInUse = 0;
        end->m_PrevBlock = nb;
        HeapFreeBlockDesc* e = nb;
        HeapFreeBlockDesc* nbEnd = (HeapFreeBlockDesc*)nb->After(e->m_nSize);
        if (nbEnd->m_bInUse == 0) {
            HeapFreeBlockDesc* nx = nbEnd;
            nx->m_Next->m_Prev = nx->m_Prev;
            nx->m_Prev->m_Next = nx->m_Next;
            nbEnd = (HeapFreeBlockDesc*)nbEnd->After(nx->m_nSize);
        }
        HeapBlockDesc* fb = (HeapBlockDesc*)nb;
        HeapBlockDesc* pv = nb->m_PrevBlock;
        if (pv != 0 && pv->m_bInUse == 0) {
            HeapFreeBlockDesc* pn = (HeapFreeBlockDesc*)pv;
            pn->m_Next->m_Prev = pn->m_Prev;
            pn->m_Prev->m_Next = pn->m_Next;
            fb = pv;
        }
        HeapFreeBlockDesc* f = (HeapFreeBlockDesc*)fb;
        f->m_nSize = fb->SizeUntil(nbEnd);
        nbEnd->m_PrevBlock = fb;
        if (m_paCommonSizes != 0 && f->m_nSize <= 0x400) {
            unsigned idx = f->m_nSize >> 4;
            CommonSize* base = m_paCommonSizes + (idx - 1); // (idx * 15) * 4 - 0x3c bytes: one CommonSize (0x3c) before idx
            f->m_Next = base->m_ListStart.m_Next;
            base->m_ListStart.m_Next->m_Prev = f;
            f->m_Prev = &base->m_ListStart;
            base->m_NumFreeBlocks++;
            base->m_ListStart.m_Next = f;
            return;
        }
        HeapFreeBlockDesc* p = this->m_FreeListBegin.m_Next;
        if (p->m_nSize < f->m_nSize) {
            do
                p = p->m_Next;
            while (p->m_nSize < f->m_nSize);
        }
        p = p->m_Prev;
        f->m_Next = p->m_Next;
        p->m_Next->m_Prev = f;
        f->m_Prev = p;
        p->m_Next = f;
        return;
    }
    d->m_nSize = d->SizeUntil(end);
    end->m_PrevBlock = d;
    d->m_bInUse = 1;
    dst->m_nMemId = (short)m_nMemId;
    m_nMemUsed += d->m_nSize + sizeof(HeapBlockDesc);
}

// 0x763530
void* CMemoryHeap::Malloc(unsigned size) {
    if (size > ~0xfu) return 0;
    if (!size) size = 0x10; // a free block needs room for two links
    if (size & 0xf)
        size = (size & ~0xfu) + 0x10;
    if (m_paCommonSizes != 0 && size <= 0x400) {
        int idx = (int)(size >> 4) - 1;
        if (idx < 0x40) {
            int off = idx * sizeof(CommonSize);
            CommonSize* b = m_paCommonSizes + idx;
            do {
                HeapFreeBlockDesc* node = b->m_ListStart.m_Next;
                if (node != &b->m_ListEnd) {
                    --b->m_NumFreeBlocks;
                    node->m_Next->m_Prev = node->m_Prev;
                    node->m_Prev->m_Next = node->m_Next;
                    node->m_bInUse = 1;
                    node->m_nMemId = (short)m_nMemId;
                    m_nMemUsed += node->m_nSize + sizeof(HeapBlockDesc);
                    return (HeapBlockDesc*)node + 1;
                }
                ++b->m_NumFails;
                off += sizeof(CommonSize);
                ++b;
            } while (off < (int)(0x40 * sizeof(CommonSize)));
        }
    }
    HeapFreeBlockDesc* p;
    for (p = m_FreeListBegin.m_Next; p != &m_FreeListEnd; p = p->m_Next) {
        if (p->m_nSize >= size) {
            p->m_Next->m_Prev = p->m_Prev;
            p->m_Prev->m_Next = p->m_Next;
            FillInBlockData(p, p->After(p->m_nSize), size);
            return (HeapBlockDesc*)p + 1;
        }
    }
    return 0;
}

// 0x763610
void CMemoryHeap::Free(void* p) {
    if (!p)
        return;
    HeapFreeBlockDesc* node = (HeapFreeBlockDesc*)((HeapBlockDesc*)p - 1);
    m_nMemUsed -= sizeof(HeapBlockDesc) + node->m_nSize;
    HeapBlockDesc* prevBlk = node->m_PrevBlock;
    HeapFreeBlockDesc* end = (HeapFreeBlockDesc*)node->After(node->m_nSize);
    node->m_bInUse = 0;
    if (end->m_bInUse == 0) {
        HeapFreeBlockDesc* f = end;
        f->m_Next->m_Prev = f->m_Prev;
        f->m_Prev->m_Next = f->m_Next;
        end = (HeapFreeBlockDesc*)f->After(f->m_nSize);
    }
    if (prevBlk != 0 && prevBlk->m_bInUse == 0) {
        HeapFreeBlockDesc* pb = (HeapFreeBlockDesc*)prevBlk;
        pb->m_Next->m_Prev = pb->m_Prev;
        pb->m_Prev->m_Next = pb->m_Next;
        node = pb;
    }
    node->m_nSize = node->SizeUntil(end);
    end->m_PrevBlock = node;
    if (m_paCommonSizes != 0 && node->m_nSize <= 0x400) {
        unsigned idx = node->m_nSize >> 4;
        CommonSize* base = m_paCommonSizes + (idx - 1);
        node->m_Next = base->m_ListStart.m_Next;
        base->m_ListStart.m_Next->m_Prev = node;
        node->m_Prev = &base->m_ListStart;
        ++base->m_NumFreeBlocks;
        base->m_ListStart.m_Next = node;
        return;
    }
    HeapFreeBlockDesc* c = m_FreeListBegin.m_Next;
    while (c->m_nSize < node->m_nSize)
        c = c->m_Next;
    c = c->m_Prev;
    node->m_Next = c->m_Next;
    c->m_Next->m_Prev = node;
    node->m_Prev = c;
    c->m_Next = node;
}

// 0x763700
void* CMemoryHeap::Realloc(void* p, unsigned size) {
    if (!p)
        return Malloc(size);
    HeapFreeBlockDesc* node = (HeapFreeBlockDesc*)((HeapBlockDesc*)p - 1);
    if (size > ~0xfu) return 0;
    if (!size) size = 0x10; // a free block needs room for two links
    if (size & 0xf)
        size = (size & ~0xfu) + 0x10;
    unsigned sA = node->m_nSize;
    if (size <= sA) {
        m_nMemUsed -= sizeof(HeapBlockDesc) + sA;
        FillInBlockData(node, node->After(sA), size);
        return p;
    }
    HeapFreeBlockDesc* nb = (HeapFreeBlockDesc*)node->After(sA);
    if (nb->m_bInUse == 0) {
        unsigned nbSize = nb->m_nSize;
        HeapBlockDesc* nbEnd = nb->After(nbSize);
        if (sA + nbSize + sizeof(HeapBlockDesc) >= size) {
            nb->m_Next->m_Prev = nb->m_Prev;
            nb->m_Prev->m_Next = nb->m_Next;
            m_nMemUsed -= sizeof(HeapBlockDesc) + sA;
            FillInBlockData(node, nbEnd, size);
            return p;
        }
    }
    void* r = Malloc(size);
    if (r == 0)
        return 0;
    memcpy(r, p, sA); // 0x855f40 (the copy the original calls here)
    Free(p);
    return r;
}

// 0x763890
void* CMemoryHeap::Func_763890(void* p, void** pOld, unsigned align) {
    uintptr_t old = (uintptr_t)*pOld;
    HeapFreeBlockDesc* N = WhereShouldMemoryMove(p);
    if (!N)
        return p;
    uintptr_t mask = ~(uintptr_t)(align - 1);
    unsigned sA = ((HeapBlockDesc*)p - 1)->m_nSize;
    unsigned mid = ((uintptr_t)p + sA - old) & mask;
    int saved = m_nMemId;
    m_nMemId = ((HeapBlockDesc*)p - 1)->m_nMemId;
    void* newp = (HeapBlockDesc*)N + 1;
    N->m_Next->m_Prev = N->m_Prev;
    N->m_Prev->m_Next = N->m_Next;
    FillInBlockData(N, N->After(N->m_nSize), sA);
    m_nMemId = saved;
    memcpy(newp, p, old - (uintptr_t)p);
    uintptr_t dst = (sA - mid + (uintptr_t)newp) & mask;
    memcpy((void*)dst, *pOld, mid);
    *pOld = (void*)dst;
    g_d13c68 += sA;
    Free(p);
    return newp;
}

// 0x7637e0
void* CMemoryHeap::MoveHeapBlock(HeapFreeBlockDesc* dst, HeapFreeBlockDesc* src) {
    int saved = m_nMemId;
    m_nMemId = src->m_nMemId;
    dst->m_Next->m_Prev = dst->m_Prev;
    dst->m_Prev->m_Next = dst->m_Next;
    void* dstData = (HeapBlockDesc*)dst + 1;
    FillInBlockData(dst, dst->After(dst->m_nSize), src->m_nSize);
    m_nMemId = saved;
    void* srcData = (HeapBlockDesc*)src + 1;
    memcpy(dstData, srcData, src->m_nSize);
    g_d13c68 += src->m_nSize;
    Free(srcData);
    return dstData;
}

// 0x762a80
void Func_762a80(float unused) {
    gAmbColOut_d13bfc[0] = 0.6f;
    gAmbColOut_d13bfc[1] = 0.6f;
    gAmbColOut_d13bfc[2] = 0.6f;
    gDirColOut_d13bec[0] = 1.0f;
    gDirColOut_d13bec[1] = 1.0f;
    gDirColOut_d13bec[2] = 1.0f;
    RpLightSetColor(gAmbientLight, (const RwRGBAReal *)gAmbColOut_d13bfc);
    RpLightSetColor(gDirLight, (const RwRGBAReal *)gDirColOut_d13bec);
}
// the ambient and directional lights back to their colours
// 0x762ae0
void Func_762ae0() {
    RpLightSetColor(gAmbientLight, (const RwRGBAReal *)gAmbientCol);
    RpLightSetColor(gDirLight, (const RwRGBAReal *)gDirCol_d13c0c);
}
// lights scaled by f: directional = colour * f, ambient = time-cycle base + colour * f
// 0x762c40
void SetLightsWithScale(float f) {
    gAmbColOut_d13bfc[0] = gAmbientCol2[0] * f;
    gAmbColOut_d13bfc[1] = gAmbientCol2[1] * f;
    gAmbColOut_d13bfc[2] = gAmbientCol2[2] * f;
    gDirColOut_d13bec[0] = gDirCol_d13c0c[0] * f;
    gDirColOut_d13bec[1] = gDirCol_d13c0c[1] * f;
    gDirColOut_d13bec[2] = f * gDirCol_d13c0c[2];
    gAmbColOut_d13bfc[0] = gTcAmbBase[2] + gAmbColOut_d13bfc[0];
    gAmbColOut_d13bfc[1] = gTcAmbBase[1] + gAmbColOut_d13bfc[1];
    gAmbColOut_d13bfc[2] = gTcAmbBase[0] + gAmbColOut_d13bfc[2];
    RpLightSetColor(gAmbientLight, (const RwRGBAReal *)gAmbColOut_d13bfc);
    RpLightSetColor(gDirLight, (const RwRGBAReal *)gDirColOut_d13bec);
}

// the current light colours saved, both lights set to the infrared colour
// 0x762d30
void Func_762d30() {
    for (int i = 0; i < 4; i++) {
        gSavedDirCol_d13bb4[i] = gDirColOut_d13bec[i];
        gSavedAmbCol_d13bc4[i] = gAmbColOut_d13bfc[i];
    }
    RpLightSetColor(gAmbientLight, (const RwRGBAReal *)g_94d1ec);
    RpLightSetColor(gDirLight, (const RwRGBAReal *)g_94d1ec);
}

// the saved light colours back
// 0x762db0
void Func_762db0() {
    RpLightSetColor(gAmbientLight, (const RwRGBAReal *)gSavedAmbCol_d13bc4);
    RpLightSetColor(gDirLight, (const RwRGBAReal *)gSavedDirCol_d13bb4);
}

// 0x762fc0
CMemoryHeap::CMemoryHeap() { m_FirstBlock = 0; }

// 0x762650
void Func_762650(void* world, float a) {
    float col[4];
    col[0] = a;
    col[1] = a;
    col[2] = a;
    RpLightSetColor(gAmbientLight, (const RwRGBAReal *)col);
    gDirLight->object.flags = 0;
}

// 0x762de0
void Func_762de0() {
    float col[4] = {0.0f, 0.0f, 1.0f, 1.0f};
    RpLightSetColor(gAmbientLight, (const RwRGBAReal *)col);
    RpLightSetColor(gDirLight, (const RwRGBAReal *)col);
}

// 0x762e20
void Func_762e20() {
    float col[4] = {0.0f, 1.0f, 0.0f, 1.0f};
    RpLightSetColor(gAmbientLight, (const RwRGBAReal *)col);
    RpLightSetColor(gDirLight, (const RwRGBAReal *)col);
}

// 0x762f30
void HeapFreeBlockDesc::InsertOrderedHeapFreeBlock(HeapFreeBlockDesc* n) {
    HeapFreeBlockDesc* p = m_Next;
    while (p->m_nSize < n->m_nSize)
        p = p->m_Next;
    HeapFreeBlockDesc* q = p->m_Prev;
    n->m_Next = q->m_Next;
    q->m_Next->m_Prev = n;
    n->m_Prev = q;
    q->m_Next = n;
}

// 0x762fd0
void __stdcall Func_762fd0(HeapFreeBlockDesc* p) {
    HeapFreeBlockDesc* q = (HeapFreeBlockDesc*)p->After(p->m_nSize);
    HeapFreeBlockDesc* prev = (HeapFreeBlockDesc*)p->m_PrevBlock;
    if (!q->m_bInUse) {
        q->m_Next->m_Prev = q->m_Prev;
        q->m_Prev->m_Next = q->m_Next;
        q = (HeapFreeBlockDesc*)q->After(q->m_nSize);
    }
    if (prev && !prev->m_bInUse) {
        prev->m_Next->m_Prev = prev->m_Prev;
        prev->m_Prev->m_Next = prev->m_Next;
        p = prev;
    }
    p->m_nSize = p->SizeUntil(q);
    q->m_PrevBlock = p;
}


// Tail jump to the overlap-safe CRT copy.
// 0x7632d0
// Thunk: this CRT copy is distinct from memmove at 0x856580.
void* __cdecl Func_7632d0(void* dst, const void* src, unsigned n) { return memcpy(dst, src, n); } // 0x855f40: the CRT's memcpy (overlap-safe in libcmt)

// 0x7633e0
void __fastcall Func_7633e0(void** p) {
    free(*p);
    *p = 0;
}


// 0x7632e0
// Find in the size-sorted list at this+0x18; float test against this+0x3c. Thiscall, ret 4.
HeapFreeBlockDesc* CMemoryHeap::WhereShouldMemoryMove(void* p) {
    HeapBlockDesc* h = (HeapBlockDesc*)p - 1; // p: the block's data
    unsigned a = h->m_nSize;
    unsigned esi = a;
    HeapBlockDesc* after = h->After(a);
    if (after->m_bInUse == 0)
        esi = a + after->m_nSize + sizeof(HeapBlockDesc);
    HeapBlockDesc* q = h->m_PrevBlock;
    if (q && q->m_bInUse == 0)
        esi += q->m_nSize + sizeof(HeapBlockDesc);
    if (esi == a)
        return 0;
    HeapFreeBlockDesc* node = this->m_FreeListBegin.m_Next;
    while (node->m_nSize < a)
        node = node->m_Next;
    unsigned size = node->m_nSize;
    esi -= sizeof(HeapBlockDesc);
    if (size >= esi)
        return 0;
    if (m_bMovingRestricted == 0)
        return node;
    double lhs = (double)a * 1.25 + sizeof(HeapBlockDesc); // constants from 0x8a1f48 and 0x8add38
    if (!(lhs > (double)size))
        return 0;
    return node;
}

// 0x763860
// no `mov ecx` before the MoveHeapBlock call: the compiler knows WhereShouldMemoryMove (same unit) keeps ecx
void* CMemoryHeap::MoveMemory(void* p) {
    HeapFreeBlockDesc* r = WhereShouldMemoryMove(p);
    if (r != 0)
        return MoveHeapBlock(r, (HeapFreeBlockDesc*)((HeapBlockDesc*)p - 1));
    return p;
}
