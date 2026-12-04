#include "Placeable.h"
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
#include "Unk_70a21d.h"

// Unit 0x765c20-0x7667c0 (split from platform/unit_70a21d.cpp; start: low objmap boundary, behaviour agrees): txd store.
int Func_828450(int size, unsigned id, PluginCB ctor, PluginCB dtor, PluginCB copy); // 0x828450
void* Func_765c20(void*, int, int);                                                  // 0x765c20
void* Func_765c40(void*, int, int);                                                  // 0x765c40
void* Func_765c50(void*, int, int);                                                  // 0x765c50
extern int gPlugin_d14024;                                                           // 0xd14024
void RwTextureDestroy(void* tex);                                                    // 0x828060 (RenderWare)
// ---- Texture dictionary stream read. RenderWare calls (library code): 0x821ae0 find chunk,
struct PoolSlot_765db0 {
    char b[0xc];
};
struct CPool_765db0 {
    PoolSlot_765db0* slots; // +0x0
    unsigned char* flags;   // +0x4
    int capacity;           // +0x8
    int firstFree;          // +0xc
    int GetIndex_765db0(PoolSlot_765db0* p);
    unsigned char GetFree_765dd0(int idx);
    void SetFree_765e10(int idx, char v);
    int GetFlags_765df0(int idx);
    void SetFlags_765e40(int idx, char v);
    void Delete_766230(PoolSlot_765db0* p);
};

// 0x765db0
int CPool_765db0::GetIndex_765db0(PoolSlot_765db0* p) { return p - slots; }

// 0x765dd0
unsigned char CPool_765db0::GetFree_765dd0(int idx) { return (unsigned char)(flags[idx] & 0x80) >> 7; }

// 0x765e10
void CPool_765db0::SetFree_765e10(int idx, char v) {
    if (v)
        flags[idx] |= 0x80;
    else
        flags[idx] &= 0x7f;
}

// 0x765df0
int CPool_765db0::GetFlags_765df0(int idx) { return flags[idx] & 0x7f; }

// 0x765e40
void CPool_765db0::SetFlags_765e40(int idx, char v) {
    flags[idx] ^= (flags[idx] ^ v) & 0x7f;
}

// 0x766230
void CPool_765db0::Delete_766230(PoolSlot_765db0* p) {
    int idx = p - slots;
    flags[idx] |= 0x80;
    if (idx < firstFree)
        firstFree = idx;
}

// 0x765e60 target: ?Flush@?$ObjectPool@UPoolSlot_765e60@@@@QAEXXZ
struct PoolSlot_765e60;
template <>
struct PoolFreesScalar<PoolSlot_765e60> {
    enum { value = 1 };
}; // scalar delete (0x8534bd), see Pool.h
template void ObjectPool<PoolSlot_765e60>::Flush();

// 0x766190 target: ?Flush@?$ObjectPool@UPoolSlot_766190@@@@QAEXXZ
struct PoolSlot_766190;
template <>
struct PoolFreesScalar<PoolSlot_766190> {
    enum { value = 1 };
}; // scalar delete (0x8534bd), see Pool.h
template void ObjectPool<PoolSlot_766190>::Flush();

// 0x8211e0 read, 0x827e40 / 0x827ee0 dictionary create / destroy, 0x827f70 for all textures,
// 0x8281c0 add texture, engine table +0xb0 native texture read (shapes from memory, unverified).
int RwStreamFindChunk_821ae0(void* stream, int type, unsigned* size, unsigned* version); // 0x821ae0
void* RwTexDictionaryCreate();                                                           // 0x827e40
void RwTexDictionaryDestroy(void* txd);                                                  // 0x827ee0
void RwTexDictionaryForAllTextures(void* txd, void* cb, void* data);                     // 0x827f70
void* ReadTxdFromStream(void* stream);                                                   // (unit_7650c0.cpp)
void* ReadTxdFirstHalf_765410(char* stream);                                             // (unit_7650c0.cpp)
void* ReadTxdSecondHalf_765620(char* stream, void* txd);                                 // (unit_7650c0.cpp)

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

void* RwTexDictionaryGetCurrent();         // 0x8282d0 (RenderWare): current texture dictionary
void RwTexDictionarySetCurrent(void* txd); // 0x8282b0 (RenderWare): set current texture dictionary
extern void* gSavedTxd;                    // 0xd1401c

void RwTexDictionaryRemove(void* tex); // 0x828200 (RenderWare)
// texture-dictionary destroy callback: drops textures still referenced elsewhere from the dictionary
// 0x765ca0
void* Func_765ca0(void* tex, void*) {
    if (*(int*)((char*)tex + 0x54) > 1) {
        RwTextureDestroy(tex);
        RwTexDictionaryRemove(tex);
    }
    return tex;
}

// Remembers the current texture dictionary.
// 0x765cd0
void PushCurrentTxd() { gSavedTxd = RwTexDictionaryGetCurrent(); }

// Restores it.
// 0x765ce0
void PopCurrentTxd() {
    RwTexDictionarySetCurrent(gSavedTxd);
    gSavedTxd = 0;
}

extern short gTxdSlots[4]; // 0xd14010: four slots named "*"

// 0x765d00
int GetClothesTxdSlot(int i) { return gTxdSlots[i]; }

// Parent pointer of a texture dictionary (plugin 0x253f2f5).
// 0x765d10
void SetTxdParentPtr(void* txd, void* parent) { *(void**)((char*)txd + gPlugin_d14024) = parent; }

// 0x765d30
void* GetTxdParentPtr(void* txd) { return *(void**)((char*)txd + gPlugin_d14024); }

// Texture read callback: nothing.
// 0x765d50
void* Func_765d50() { return 0; }

void* RwTexDictionaryFindNamedTexture(void* txd, const char* name); // 0x828230 (RenderWare): find named texture

// Texture find callback: the current dictionary, then its parents.
// 0x765d60
void* FindTextureInTxdChain(const char* name) {
    for (void* txd = RwTexDictionaryGetCurrent(); txd; txd = GetTxdParentPtr(txd)) {
        void* t = RwTexDictionaryFindNamedTexture(txd, name);
        if (t)
            return t;
    }
    return 0;
}

// Texture dictionary slots ("TexDictionary" pool, 0x766560), 12 bytes.
struct CTxdDef_766560 {
    void* txd;     // +0x0
    short field_4; // +0x4
    short parent;  // +0x6, -1 = none
    unsigned hash; // +0x8, HashKeyUpper of the name
};
struct CTxdPool_766130 : ObjectPool<CTxdDef_766560> {
    __declspec(noinline) CTxdPool_766130(int n, const char* name);
    bool ownsMemory; // +0x10
};

extern CTxdPool_766130* gTxdPool; // 0xd14018

unsigned HashKeyUpper(const char* s); // 0x54d090 (unit_5483f0.cpp)
extern int gLastTxdFound_d14020;      // 0xd14020
// slot of a named dictionary (searched outwards from the last hit), -1 if none
// 0x765ea0
int FindTxdSlot(const char* name) {
    unsigned h = HashKeyUpper(name);
    CTxdPool_766130* p = gTxdPool;
    for (int i = gLastTxdFound_d14020; i >= 0; i--)
        if (!p->flags[i].free && &p->objects[i] && p->objects[i].hash == h) {
            gLastTxdFound_d14020 = i;
            return i;
        }
    for (int i = gLastTxdFound_d14020 + 1; i < p->size; i++)
        if (!p->flags[i].free && &p->objects[i] && p->objects[i].hash == h) {
            gLastTxdFound_d14020 = i;
            return i;
        }
    return -1;
}

// first used (not free, non-null) slot whose hash equals h, -1 if none
// 0x765f30
int FindTxdSlotByHash_765f30(unsigned h) {
    CTxdPool_766130* p = gTxdPool;
    for (int i = 0; i < p->size; i++) {
        if (!p->flags[i].free && &p->objects[i] && p->objects[i].hash == h)
            return i;
    }
    return -1;
}

// big dictionary, part 1 (the slot keeps the half-read dictionary)
// 0x765f80
bool StartLoadTxd_765f80(int slot, char* stream) {
    CTxdDef_766560* d = gTxdPool->GetAt(slot);
    if (RwStreamFindChunk_821ae0(stream, 0x16, 0, 0)) {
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
void SetCurrentTxd(int slot) { RwTexDictionarySetCurrent(gTxdPool->GetAt(slot)->txd); }

// 0x766060
void AddTxdRef(int slot) { gTxdPool->GetAt(slot)->field_4++; }

void RemoveModel_7660(int id); // 0x408cd0
// one user less; the dictionary is removed when nobody uses it
// 0x766090
void RemoveTxdRef_766090(int slot) {
    CTxdDef_766560* d = gTxdPool->GetAt(slot);
    if (--d->field_4 <= 0)
        RemoveModel_7660(slot + 20000);
}

// one user less (the dictionary stays loaded)
// 0x7660d0
void RemoveTxdRef(int slot) { gTxdPool->GetAt(slot)->field_4--; }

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

unsigned HashKeyUpper(const char* s);          // 0x54d090 (unit_5483f0.cpp)
void Func_827d10(void* cb);                    // 0x827d10 (RenderWare)
void Func_827d40(void* cb);                    // 0x827d40 (RenderWare)
void* FindTextureInTxdChain(const char* name); // 0x765d60
void* Func_765d50();                           // 0x765d50

// Out-of-line ObjectPool<CTxdDef_766560>::New (Pool.h) for the TexDictionary pool.
// 0x7661d0 target: ?New@?$ObjectPool@UCTxdDef_766560@@@@QAEPAUCTxdDef_766560@@XZ

// New slot named name (empty, no parent); returns its index.
// 0x7662c0
int AddTxdSlot(const char* name) {
    CTxdDef_766560* d = gTxdPool->New();
    d->txd = 0;
    d->field_4 = 0;
    d->parent = -1;
    d->hash = HashKeyUpper(name);
    return d - gTxdPool->objects;
}

// Destroys the slot's dictionary (if loaded) and frees the slot.
// 0x766310
void RemoveTxdSlot(int slot) {
    void* txd = gTxdPool->GetAt(slot)->txd;
    if (txd)
        RwTexDictionaryDestroy(txd);
    gTxdPool->Delete(gTxdPool->GetAt(slot));
}

extern int gPlugin_d14024; // 0xd14024: texture dictionary parent pointer plugin

// Links the slot's dictionary to its parent slot's (plugin 0x253f2f5) and references the parent.
// 0x766390
void SetTxdParent(int slot) {
    CTxdDef_766560* d = gTxdPool->GetAt(slot);
    if (d->parent == -1)
        return;
    *(void**)((char*)d->txd + gPlugin_d14024) = gTxdPool->GetAt(d->parent)->txd;
    gTxdPool->GetAt(d->parent)->field_4++;
}

// Reads the stream's texture dictionary into the slot.
// 0x766410
bool LoadTxd_766410(int slot, void* stream) {
    CTxdDef_766560* d = gTxdPool->GetAt(slot);
    if (RwStreamFindChunk_821ae0(stream, 0x16, 0, 0)) {
        d->txd = ReadTxdFromStream(stream);
        if (d->txd)
            SetTxdParent(slot);
        return d->txd != 0;
    }
    return false;
}

void RemoveModel_408cd0(int id); // 0x408cd0 (streaming)
// big dictionary, part 2, then linked to its parent
// 0x766480
bool FinishLoadTxd_766480(int slot, char* stream) {
    CTxdDef_766560* d = gTxdPool->GetAt(slot);
    d->txd = ReadTxdSecondHalf_765620(stream, d->txd);
    if (d->txd)
        SetTxdParent(slot);
    return d->txd != 0;
}

// releases the slot's dictionary and one reference on its parent (which is unloaded at zero)
// 0x7664d0
void RemoveTxd(int slot) {
    CTxdDef_766560* d = gTxdPool->GetAt(slot);
    if (d->txd) {
        RwTexDictionaryForAllTextures(d->txd, (void*)Func_765ca0, 0);
        RwTexDictionaryDestroy(d->txd);
    }
    if (d->parent != -1) {
        int parent = d->parent;
        CTxdDef_766560* p = gTxdPool->GetAt(parent);
        if (--p->field_4 < 1)
            RemoveModel_408cd0(parent + 20000);
    }
    d->txd = 0;
}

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
    Func_827d10(FindTextureInTxdChain);
    Func_827d40(Func_765d50);
}

// 0x766640
void FreeTextureDictionaryPool() {
    CTxdPool_766130* pool = gTxdPool;
    if (pool) {
        pool->Flush();
        delete pool;
    }
}

void* RwStreamOpen(int type, int access, const void* data); // 0x821700 (RenderWare): stream open
int RwStreamClose(void* stream, void* data);                // 0x821630 (RenderWare): stream close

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
        stream = RwStreamOpen(2, 1, buf);
        if (stream)
            break;
        if (tries++ >= 10) {
            GetLastError();
            return ok;
        }
    }
    ok = LoadTxd_766410(slot, stream);
    RwStreamClose(stream, 0);
    GetLastError();
    return ok;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_94d85c; // 0x94d85c
// 0x89cf10 target: ??__Eg_d13c64@@YAXXZ
float g_d13c64 = g_94d85c * 10.0; // 0xd13c64

// 0x766100
int GetTxdNumRefs_766100(int slot) {
    return gTxdPool->GetAt(slot)->field_4;
}

// Pool of 0xc-byte slots whose deleting dtor frees the slots' arrays with the scalar delete.
struct PoolSlot_766260 {
    char b[0xc];
};
template <>
struct PoolFreesScalar<PoolSlot_766260> {
    enum { value = 1 };
};
struct Pool_766260 : ObjectPool<PoolSlot_766260> {
    Pool_766260* DeletingDtor_766260(unsigned char flags);
};

// 0x766260 target: ?DeletingDtor_766260@Pool_766260@@QAEPAU1@E@Z
Pool_766260* Pool_766260::DeletingDtor_766260(unsigned char flags) {
    Flush();
    if (flags & 1)
        operator delete(this);
    return this;
}

// Frees every free-flagged-clear slot whose field_4 is zero (the first 5000 slots, 12 bytes each).
// 0x7666a0
void FreeUnreferencedTxdSlots_7666a0() {
    for (int i = 0; i < 5000; i++) {
        if (!gTxdPool->flags[i].free && &gTxdPool->objects[i] && gTxdPool->objects[i].field_4 == 0)
            RemoveTxdSlot(i);
    }
}

// Returns whether the second object's float at +8 is greater than the first's.
// 0x766780
int CmpFloatAt8_766780(const char* a, const char* b) {
    return *(const float*)(a + 8) >= *(const float*)(b + 8);
}
