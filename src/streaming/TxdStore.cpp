#include "AlphaObjectInfo.h"
#include "Placeable.h"
#include "RwD3D9Raster.h"
#include "Vector.h"
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include "Pool.h"
#include "TxdPool.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "rw_api.h"
CTxdPool* gTxdPool; // 0xd14018

// Unit 0x765c20-0x7667c0 (split from Entity/Vehicle/VehicleRender.cpp; start: low objmap boundary, behaviour agrees): txd store.
void* Func_765c20(void*, int, int);                                                  // 0x765c20
void* Func_765c40(void*, int, int);                                                  // 0x765c40
void* Func_765c50(void* dst, const void* src, RwInt32, RwInt32);                    // 0x765c50
int gTxdPluginOffset; // 0xd14024 name: Android TxdStore.cpp static ms_txdPluginOffset
// ---- Texture dictionary stream read. RenderWare calls (library code): 0x821ae0 find chunk,
// the txd pool's (gTxdPool, ObjectPool<CTxdDef>) out-of-line members
// 0x765db0 target: ?GetIndex@?$ObjectPool@UCTxdDef@@@@QAEHPAUCTxdDef@@@Z
template int ObjectPool<CTxdDef>::GetIndex(CTxdDef*);

// 0x765dd0 target: ?IsFreeAt@?$ObjectPool@UCTxdDef@@@@QAE_NH@Z
template bool ObjectPool<CTxdDef>::IsFreeAt(int);

// 0x765e10 target: ?SetFreeAt@?$ObjectPool@UCTxdDef@@@@QAEXH_N@Z
template void ObjectPool<CTxdDef>::SetFreeAt(int, bool);

// 0x765df0 target: ?GetId@?$ObjectPool@UCTxdDef@@@@QAEHH@Z
template int ObjectPool<CTxdDef>::GetId(int);

// 0x765e40 target: ?SetIdAt@?$ObjectPool@UCTxdDef@@@@QAEXHE@Z
template void ObjectPool<CTxdDef>::SetIdAt(int, unsigned char);

// 0x766230 target: ?Delete@?$ObjectPool@UCTxdDef@@@@QAEXPAUCTxdDef@@@Z
template void ObjectPool<CTxdDef>::Delete(CTxdDef*);

// 0x765e60 target: ?Flush@?$ObjectPool@UPoolSlot_765e60@@@@QAEXXZ
struct PoolSlot_765e60;
template void ObjectPool<PoolSlot_765e60>::Flush();

// 0x766190 target: ?Flush@?$ObjectPool@UPoolSlot_766190@@@@QAEXXZ
struct PoolSlot_766190;
template void ObjectPool<PoolSlot_766190>::Flush();

// 0x8211e0 read, 0x827e40 / 0x827ee0 dictionary create / destroy, 0x827f70 for all textures,
// 0x8281c0 add texture, engine table +0xb0 native texture read (shapes from memory, unverified).
void* ReadTxdFromStream(void* stream);                                                   // (TxdStreamRead.cpp)
void* ReadTxdFirstHalf_765410(char* stream);                                             // (TxdStreamRead.cpp)
void* ReadTxdSecondHalf_765620(char* stream, void* txd);                                 // (TxdStreamRead.cpp)

// Plugin 0x253f2f5 ctor: clears the parent pointer.
// 0x765c20
void* Func_765c20(void* obj, int, int) {
    *RWPLUGINOFFSET(void*, obj, gTxdPluginOffset) = NULL;
    return obj;
}

// dtor: nothing.
// 0x765c40
void* Func_765c40(void* obj, int, int) { return obj; }

// copy (dst, src): the parent pointer.
// 0x765c50
void* Func_765c50(void* dst, const void* src, RwInt32, RwInt32) {
    *RWPLUGINOFFSET(void*, dst, gTxdPluginOffset) = *RWPLUGINOFFSET(void* const, src, gTxdPluginOffset);
    return dst;
}

// Plugin 0x253f2f5 (a pointer: the parent dictionary).
// 0x765c70
bool Func_765c70() {
    gTxdPluginOffset = RwTexDictionaryRegisterPlugin(sizeof(void*), 0x253f2f5, Func_765c20, Func_765c40, Func_765c50);
    return gTxdPluginOffset != -1;
}

void* gSavedTxd; // 0xd1401c

// texture-dictionary destroy callback: drops textures still referenced elsewhere from the dictionary
// name: Android RemoveIfRefCountIsGreaterThanOne (same body)
// 0x765ca0
RwTexture* RemoveIfRefCountIsGreaterThanOne(RwTexture* tex, void*) {
    if (tex->refCount > 1) {
        RwTextureDestroy(tex);
        RwTexDictionaryRemoveTexture(tex);
    }
    return tex;
}

// Remembers the current texture dictionary.
// 0x765cd0
void PushCurrentTxd() { gSavedTxd = RwTexDictionaryGetCurrent(); }

// Restores it.
// 0x765ce0
void PopCurrentTxd() {
    RwTexDictionarySetCurrent((RwTexDictionary *)gSavedTxd);
    gSavedTxd = 0;
}

short gTxdSlots[4]; // 0xd14010 four slots named "*"

// 0x765d00
int GetClothesTxdSlot(int i) { return gTxdSlots[i]; }

// Parent pointer of a texture dictionary (plugin 0x253f2f5).
// 0x765d10
void SetTxdParentPtr(void* txd, void* parent) { *RWPLUGINOFFSET(void*, txd, gTxdPluginOffset) = parent; }

// 0x765d30
void* GetTxdParentPtr(void* txd) { return *RWPLUGINOFFSET(void*, txd, gTxdPluginOffset); }

// Texture read callback: nothing.
// 0x765d50
RwTexture* Func_765d50(const RwChar* name, const RwChar* maskName) { return 0; }


// Texture find callback: the current dictionary, then its parents.
// 0x765d60
RwTexture* FindTextureInTxdChain(const char* name) {
    for (void* txd = RwTexDictionaryGetCurrent(); txd; txd = GetTxdParentPtr(txd)) {
        RwTexture* t = RwTexDictionaryFindNamedTexture((RwTexDictionary *)txd, name);
        if (t)
            return t;
    }
    return 0;
}

unsigned HashKeyUpper(const char* s); // 0x54d090 (Pad.cpp)
int gTxdLastSlotFound; // 0xd14020 name: Android CTxdStore::ms_lastSlotFound
// slot of a named dictionary (searched outwards from the last hit), -1 if none
// 0x765ea0
int FindTxdSlot(const char* name) {
    unsigned h = HashKeyUpper(name);
    CTxdPool* p = gTxdPool;
    for (int i = gTxdLastSlotFound; i >= 0; i--)
        if (!p->flags[i].free && &p->objects[i] && p->objects[i].hash == h) {
            gTxdLastSlotFound = i;
            return i;
        }
    for (int i = gTxdLastSlotFound + 1; i < p->size; i++)
        if (!p->flags[i].free && &p->objects[i] && p->objects[i].hash == h) {
            gTxdLastSlotFound = i;
            return i;
        }
    return -1;
}

// first used (not free, non-null) slot whose hash equals h, -1 if none
// 0x765f30
int FindTxdSlotByHash_765f30(unsigned h) {
    CTxdPool* p = gTxdPool;
    for (int i = 0; i < p->size; i++) {
        if (!p->flags[i].free && &p->objects[i] && p->objects[i].hash == h)
            return i;
    }
    return -1;
}

// big dictionary, part 1 (the slot keeps the half-read dictionary)
// 0x765f80
bool StartLoadTxd_765f80(int slot, char* stream) {
    CTxdDef* d = gTxdPool->GetAt(slot);
    if (RwStreamFindChunk((RwStream *)stream, 0x16, 0, 0)) {
        d->txd = ReadTxdFirstHalf_765410(stream);
        return d->txd != 0;
    }
    return false;
}

// Gives the slot a new, empty dictionary.
// 0x765fe0
void CreateEmptyTxd(int slot) { gTxdPool->GetAt(slot)->txd = RwTexDictionaryCreate(); }

// Makes the slot's dictionary current (a free slot reads through NULL, sic).
// 0x766020
void SetCurrentTxd(int slot) { RwTexDictionarySetCurrent((RwTexDictionary *)gTxdPool->GetAt(slot)->txd); }

// 0x766060
void AddTxdRef(int slot) { gTxdPool->GetAt(slot)->refCount++; }

void StreamingRemoveModel(int id); // 0x408cd0
// one user less; the dictionary is removed when nobody uses it
// 0x766090
void RemoveTxdRef_766090(int slot) {
    CTxdDef* d = gTxdPool->GetAt(slot);
    if (--d->refCount <= 0)
        StreamingRemoveModel(slot + 20000);
}

// one user less (the dictionary stays loaded)
// 0x7660d0
void RemoveTxdRef(int slot) { gTxdPool->GetAt(slot)->refCount--; }

// Pool constructor for 12-byte slots (all free); the name is unused.
// 0x766130
CTxdPool::CTxdPool(int n, const char* name) {
    objects = new CTxdDef[n];
    flags = new PoolFlags[n];
    ownsArrays = true;
    size = n;
    firstFree = -1;
    for (int i = 0; i < n; i++) {
        flags[i].free = 1;
        flags[i].id = 0;
    }
}

// 0x765da0
unsigned CTxdDef::GetHash() { return hash; }

unsigned HashKeyUpper(const char* s);          // 0x54d090 (Pad.cpp)
RwTexture* FindTextureInTxdChain(const char* name); // 0x765d60
RwTexture* Func_765d50(const RwChar* name, const RwChar* maskName); // 0x765d50

// Out-of-line ObjectPool<CTxdDef>::New (Pool.h) for the TexDictionary pool.
// 0x7661d0 target: ?New@?$ObjectPool@UCTxdDef@@@@QAEPAUCTxdDef@@XZ

// New slot named name (empty, no parent); returns its index.
// 0x7662c0
int AddTxdSlot(const char* name) {
    CTxdDef* d = gTxdPool->New();
    d->txd = 0;
    d->refCount = 0;
    d->parent = -1;
    d->hash = HashKeyUpper(name);
    return d - gTxdPool->objects;
}

// Destroys the slot's dictionary (if loaded) and frees the slot.
// 0x766310
void RemoveTxdSlot(int slot) {
    void* txd = gTxdPool->GetAt(slot)->txd;
    if (txd)
        RwTexDictionaryDestroy((RwTexDictionary *)txd);
    gTxdPool->Delete(gTxdPool->GetAt(slot));
}

extern int gTxdPluginOffset; // 0xd14024: texture dictionary parent pointer plugin

// Links the slot's dictionary to its parent slot's (plugin 0x253f2f5) and references the parent.
// 0x766390
void SetTxdParent(int slot) {
    CTxdDef* d = gTxdPool->GetAt(slot);
    if (d->parent == -1)
        return;
    *RWPLUGINOFFSET(void*, d->txd, gTxdPluginOffset) = gTxdPool->GetAt(d->parent)->txd;
    gTxdPool->GetAt(d->parent)->refCount++;
}

// Reads the stream's texture dictionary into the slot.
// 0x766410
bool LoadTxd_766410(int slot, void* stream) {
    CTxdDef* d = gTxdPool->GetAt(slot);
    if (RwStreamFindChunk((RwStream *)stream, 0x16, 0, 0)) {
        d->txd = ReadTxdFromStream(stream);
        if (d->txd)
            SetTxdParent(slot);
        return d->txd != 0;
    }
    return false;
}

// big dictionary, part 2, then linked to its parent
// 0x766480
bool FinishLoadTxd_766480(int slot, char* stream) {
    CTxdDef* d = gTxdPool->GetAt(slot);
    d->txd = ReadTxdSecondHalf_765620(stream, d->txd);
    if (d->txd)
        SetTxdParent(slot);
    return d->txd != 0;
}

// releases the slot's dictionary and one reference on its parent (which is unloaded at zero)
// 0x7664d0
void RemoveTxd(int slot) {
    CTxdDef* d = gTxdPool->GetAt(slot);
    if (d->txd) {
        RwTexDictionaryForAllTextures((const RwTexDictionary *)d->txd, RemoveIfRefCountIsGreaterThanOne, 0);
        RwTexDictionaryDestroy((RwTexDictionary *)d->txd);
    }
    if (d->parent != -1) {
        int parent = d->parent;
        CTxdDef* p = gTxdPool->GetAt(parent);
        if (--p->refCount < 1)
            StreamingRemoveModel(parent + 20000);
    }
    d->txd = 0;
}

// Creates the "TexDictionary" pool (5000) once, four "*" slots, and two RenderWare callbacks.
// 0x766560
void Func_766560() {
    if (!gTxdPool)
        gTxdPool = new CTxdPool(5000, "TexDictionary");
    for (short* p = gTxdSlots; (intptr_t)p < (intptr_t)(gTxdSlots + 4); p++) {
        CTxdDef* d = gTxdPool->New();
        d->txd = 0;
        d->refCount = 0;
        d->parent = -1;
        d->hash = HashKeyUpper("*");
        *p = (short)(d - gTxdPool->objects);
    }
    RwTextureSetFindCallBack(FindTextureInTxdChain);
    RwTextureSetReadCallBack(Func_765d50);
}

// 0x766640
void FreeTextureDictionaryPool() {
    // The pool's destructor (Flush) through a local type: `delete gTxdPool` with ~Pool() inline is the original shape.
    struct Dtor : CTxdPool {
        ~Dtor() { Flush(); }
    };
    delete (Dtor*)gTxdPool;
}


// Opens path (up to 11 tries) and reads the texture dictionary into the slot.
// 0x7666f0
bool LoadTxd(int slot, const char* path) {
    char buf[0x104];
    bool ok = false;
    int tries = 0;
    sprintf(buf, "%s", path);
    SetLastError(0);
    void* stream;
    for (;;) {
        stream = RwStreamOpen((RwStreamType)2, (RwStreamAccessType)1, buf);
        if (stream)
            break;
        if (tries++ >= 10) {
            GetLastError();
            return ok;
        }
    }
    ok = LoadTxd_766410(slot, stream);
    RwStreamClose((RwStream *)stream, 0);
    GetLastError();
    return ok;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
float gAccelConstTxdStore = 0.0004f; // 0x94d85c
// 0x89cf10 target: ??__EgAccelConstX10TxdStore@@YAXXZ
float gAccelConstX10TxdStore = gAccelConstTxdStore * 10.0; // 0xd13c64

// 0x766100
int GetTxdNumRefs_766100(int slot) {
    return gTxdPool->GetAt(slot)->refCount;
}

// Pool of 0xc-byte slots whose deleting dtor frees the slots' arrays with the scalar delete.
// 0x766260 target: ?ScalarDeleting@?$ObjectPool@UCTxdDef@@@@QAEPAU1@D@Z
template ObjectPool<CTxdDef>* ObjectPool<CTxdDef>::ScalarDeleting(char flags);

// Frees every free-flagged-clear slot whose field_4 is zero (the first 5000 slots, 12 bytes each).
// 0x7666a0
void FreeUnreferencedTxdSlots() {
    for (int i = 0; i < 5000; i++) {
        if (!gTxdPool->flags[i].free && &gTxdPool->objects[i] && gTxdPool->objects[i].refCount == 0)
            RemoveTxdSlot(i);
    }
}

// 0x766780
// Not referenced anywhere in the exe (no call, no stored address). The record type is inferred: the float at +8
// after two pointer-sized fields is AlphaObjectInfo's sort key `distance`, the field the alpha lists sort on
// (CLinkList::InsertSorted, 0x7681c0), and the function sits right before VisibilityPlugins (0x7667c0).
int CmpAlphaDistance_766780(const AlphaObjectInfo* a, const AlphaObjectInfo* b) {
    return a->distance >= b->distance;
}
