// Boundary: unproven: objmap low confidence for 0x5bb750-0x5bfb00. One clothes object by address run (CClothes methods, gClothesRules, the clothes model loader); named by its dominant class.
#include <stdlib.h>
#include "Streaming.h"
#include "RwTexture.h"
#include <string.h>
#include "Directory.h"
#include "StreamingInfo_407.h"
#include "TaskManager.h"
#include <stdio.h>
#include "Ped.h"
#include "Task.h"
#include "Clothes.h"
#include "BaseModelInfo.h"
#include "RwCamera.h"
#include "RwRaster.h"
#include "RwStream.h"
#include "OctTree.h"
#include "TxdPool.h"
#include "AnimManager.h"
#include "DataGlobalsC.h"
#include "PlayerInfo.h"
#include "PlayerPed.h"
#include "PedIntelligence.h"
#include "RpHAnimHierarchy.h"
#include "RpAtomic.h"
#include "rw_api.h"
#include "RwMatrixWeights.h"
#include "AnimBlendAggregate.h"
#include "FileIO.h"
#include "Hash.h"
#include "MemoryMgr.h"
#include "NodeNamePlugin.h"
#include "RwHelpers.h"
#include "Stats.h"
#include "TxdStore.h"
#include "World.h"
#include "Cutscene.h"
// 0x5bb5d7-0x5bfb00: trivial functions
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.

// the colour quantiser's octree root: the constructor (0x5c0300) and the destructor (0x5c0160) are in Core/OctTree.cpp, called from here
// 0x89b730 target: ??__Eg_c4ece4@@YAXXZ
// 0x89da30 target: ??__Fg_c4ece4@@YAXXZ
COctTreeBase g_c4ece4; // 0xc4ece4

int gClothesRules_c49940[600]; // 0xc49940 600 ints: gap to the next global of ours (0xc4a2a0)
int gNumClothesRules; // 0xc4993c
// noinline: 0x5bcc10 calls it at all three sites (0x5bc??? x3); MSVC inlines one copy otherwise
__declspec(noinline) int Func_5bbdc0(int a0);
// 0x89b6c0 target: ??__EgClothesModels_c4a2a8@@YAXXZ
CClothesPrev gClothesModels_c4a2a8; // 0xc4a2a8
int gPlayerImg; // 0xc49938
int gNextClothesTxd_c4ed24; // 0xc4ed24 (cycles 0-3)
unsigned short gBoneIds_c4a320[10][0x40]; // 0xc4a320
void Func_7814a0_5bd(void* geom);                                                                                    // 0x7814a0: RW internal (rpgeometry): increments the geometry's refCount (+0xe, inc word); RpGeometryAddRef is not in the 3.6 SDK headers
// The first 1024 bytes hold the 256-colour palette. The tree uses the rest.
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies).
float gGameAccelerationConst_Clothes = 0.0004f; // 0x9435f8
// 0x89b600 target: ??__EgGameAccelerationConstX10_Clothes@@YAXXZ
float gGameAccelerationConstX10_Clothes = gGameAccelerationConst_Clothes * 10.0; // 0xc44d18
// RenderWare (and RpSkin / RpHAnim plugin) calls of the builder; placeholder names
CDirEntry gPlayerImgEntries_c4a820[550]; // 0xc4a820 550 entries: Init(0x226) at the use, gap to 0xc4ece0 = 550 * 0x20
char* gDefaultClothes_943634[5] = {"torso", "head", "hands", "legs", "feet"}; // 0x943634 model names for empty slots 0-4
char* gClothesTexNames_943678[10] = {"torso", "head", "torso", "legs", "feet", "necklace", "watch", "glasses", "hat", "extra1"}; // 0x943678 texture names of the 10 materials
CClothesPrev* gOldDesc_c4ece0; // 0xc4ece0 (the previous description: gClothesModels_c4a2a8 or null)
char gRebuildFatMuscle_9436a0 = 1; // 0x9436a0
char gRebuildModels_9436a1 = 1; // 0x9436a1
char gRebuildTextures_9436a2 = 1; // 0x9436a2
char* gClothesNames_943648[12] = {"player_torso", "player_legs", "player_face", "player_feet", "torso", "torso_fat", "torso_ripped", "legs", "legs_fat", "legs_ripped", "face", "face_fat"}; // 0x943648 player_torso, player_legs, player_face, player_feet, then torso / legs / face texture names (normal, fat, ripped)

// 0x5bb5f0
void CClothes::Init() {
    for (int i = 0; i < 28; i++)
        field_0[i] = 0;
    field_70 = 0.0f;
    field_74 = 0.0f;
}

// 0x5bb650
int CClothes::Func_5bb650(int a0, int a1) {
    field_0[a1] = a0;
    return a1;
}

// clothes description fields (CClothes below): +0 the 10 model keys, +0x28 the 18 texture keys
// 0x5bb660
void CClothes::SetModelKey(const char* name, int i) {
    int key = 0;
    if (name)
        key = HashKeyUpper(name);
    field_0[i] = key;
}

// model slot 9 is the balaclava
// 0x5bb690
bool CClothes::HasBalaclava() {
    int model = field_0[9];
    if (model == (int)HashKeyUpper("balaclava"))
        return true;
    return false;
}

// 0x5bb6b0
// model slot 9 is the balaclava, texture slot 1 the head (or afro when a == 1): whether this
// clothes description can take a texture; field_0[8] must be clear
bool CClothes::HasVisibleNewHairCut(int a) {
    int v = field_0[9];
    if (v == (int)HashKeyUpper("balaclava")) return false;
    v = field_0[1];
    if (v == (int)HashKeyUpper("head")) return false;
    if (field_0[8] != 0) return false;
    if (a == 1) {
        v = field_0[1];
        if (v != (int)HashKeyUpper("afro")) return false;
    }
    return true;
}

// clothes component by name (unknown names give 0, like "torso")
// 0x5bb750
int GetClothesComponent_5bb750(const char* name) {
    if (!strcmp(name, "torso")) return 0;
    if (!strcmp(name, "head")) return 1;
    if (!strcmp(name, "hands")) return 2;
    if (!strcmp(name, "legs")) return 3;
    if (!strcmp(name, "feet")) return 4;
    if (!strcmp(name, "necklace")) return 5;
    if (!strcmp(name, "watch")) return 6;
    if (!strcmp(name, "glasses")) return 7;
    if (!strcmp(name, "hat")) return 8;
    if (!strcmp(name, "extra1")) return 9;
    return 0;
}

static void Push_5bb(int v) { gClothesRules_c49940[gNumClothesRules++] = v; }
// DATA\CLOTHES.DAT "rule" blocks: each rule (cuts, setc, tex, hide, ignore, exclusive, ...) as an
// opcode followed by its hashed names / component numbers
// 0x5bb9a0 target: ?LoadClothesRules_5bb9a0@@YAXXZ
__declspec(noinline) void LoadClothesRules_5bb9a0() {
    bool inRule = false;
    char delim[4] = {' ', '\t', ',', 0};
    int op;
    gNumClothesRules = 0;
    FILE* f = FileOpen("DATA\\CLOTHES.DAT", "r");
    for (char* l = LoadLine(f); l; l = LoadLine(f)) {
        if (*l == '#' || !*l)
            continue;
        if (!inRule) {
            if (!strncmp("rule", l, 4))
                inRule = true;
            continue;
        }
        if (!strncmp("end", l, 3)) {
            inRule = false;
            continue;
        }
        char* t = strtok(l, delim);
        if (!t)
            continue;
        if (!_stricmp(t, "cuts")) op = 0;
        else if (!_stricmp(t, "setc")) op = 1;
        else if (!_stricmp(t, "tex")) op = 2;
        else if (!_stricmp(t, "hide")) op = 3;
        else if (!_stricmp(t, "ignore")) op = 5;
        else if (!_stricmp(t, "endignore")) op = 4;
        else if (!_stricmp(t, "exclusive")) op = 7;
        else if (!_stricmp(t, "endexclusive")) op = 6;
        Push_5bb(op);
        char* a = strtok(0, delim);
        char* b = strtok(0, delim);
        switch (op) {
            case 0:
            case 2:
                Push_5bb(HashKeyUpper(a));
                Push_5bb(HashKeyUpper(b));
                break;
            case 1: {
                char* c = strtok(0, delim);
                char* d = strtok(0, delim);
                Push_5bb(HashKeyUpper(a));
                Push_5bb(GetClothesComponent_5bb750(b));
                Push_5bb(!strcmp("-", c) ? 0 : HashKeyUpper(c));
                Push_5bb(!strcmp("-", d) ? 0 : HashKeyUpper(d));
                break;
            }
            case 3:
                Push_5bb(HashKeyUpper(a));
                Push_5bb(GetClothesComponent_5bb750(b));
                break;
            case 4:
            case 5:
            case 6:
            case 7:
                Push_5bb(HashKeyUpper(a));
                break;
        }
    }
    FileClose(f);
}

// texture slot -> model slot (10: none)
// 0x5bbd20
int Func_5bbd20(int slot) {
    switch (slot) {
        case 0: return 0;
        case 1: return 1;
        // Retail emits the slot 17 body before slots 2 and 3.
        case 0x11: return 9;
        case 2: return 3;
        case 3: return 4;
        case 0xd: return 5;
        case 0xe: return 6;
        case 0xf: return 7;
        case 0x10: return 8;
        default: return 10;
    }
}

// 0x5bbdc0
int Func_5bbdc0(int a0) {
    switch (a0) {
        case 0:
            return 0;
        case 1:
            return 1;
        case 3:
            return 2;
        case 4:
            return 3;
        case 5:
            return 13;
        case 6:
            return 14;
        case 7:
            return 15;
        case 8:
            return 16;
        case 9:
            return 17;
        case 2:
        default:
            return 18;
    }
}

// 55 when fat (stat 21 over 500 and above muscle, stat 23), 56 when muscular (stat 23 over 500), else 54
// 0x5bbe40
int Func_5bbe40() {
    if (GetStatValue(21) > 500.0) {
        double m = GetStatValue(23);
        if (GetStatValue(21) > m)
            return 55;
    }
    return GetStatValue(23) > 500.0 ? 56 : 54;
}

// 0x5bbeb0
CClothes::CClothes() { Init(); }

// texture key and model key of a texture slot
// 0x5bbec0
void CClothes::Func_5bbec0(int tex, int model, int slot) {
    int m = Func_5bbd20(slot);
    field_0[10 + slot] = tex;
    if (m != 10)
        field_0[m] = model;
}

// texture and model of a texture slot by name (0 for none)
// 0x5bbef0
void CClothes::Func_5bbef0(const char* tex, const char* model, int slot) {
    int t = 0, m = 0;
    if (tex)
        t = HashKeyUpper(tex);
    if (model)
        m = HashKeyUpper(model);
    int i = Func_5bbd20(slot);
    field_0[10 + slot] = t;
    if (i != 10)
        field_0[i] = m;
}

// clothes init: empty slots, MODELS\PLAYER.IMG, the clothes rules
// 0x5bbf40
void InitClothes() {
    for (int i = 0; i < 18; i++) {
        int m;
        switch (i) {
            case 0: m = 0; break;
            case 1: m = 1; break;
            case 2: m = 3; break;
            case 3: m = 4; break;
            case 0xd: m = 5; break;
            case 0xe: m = 6; break;
            case 0xf: m = 7; break;
            case 0x10: m = 8; break;
            case 0x11: m = 9; break;
            default: m = 10; break;
        }
        gClothesModels_c4a2a8.keys[10 + i] = -1;
        if (m != 10)
            gClothesModels_c4a2a8.keys[m] = -1;
    }
    gNumClothesRules = 0;
    gPlayerImg = AddImageToList("MODELS\\PLAYER.IMG", false);
    LoadClothesRules_5bb9a0();
}

// 0x5bc020
void Func_5bc020() {
    int r0 = Func_5bbe40();
    int r1 = CAnimManager::GetAnimationBlockIndex("fat");
    int r2 = CAnimManager::GetAnimationBlockIndex("muscular");
    if (r0 == 55) {
        RequestModel(r1 + 25575, 18);
        SetModelIsDeletable(r2 + 25575);
        return;
    }
    if (r0 == 56) {
        RequestModel(r2 + 25575, 18);
        SetModelIsDeletable(r1 + 25575);
    } else {
        SetModelIsDeletable(r2 + 25575);
        SetModelIsDeletable(r1 + 25575);
    }
}

// the body type when its record is usable, else 54
// 0x5bc0b0
int CClothes::GetDefaultPlayerMotionGroup() {
    int t = Func_5bbe40();
    CAnimBlock* r;
    if (t == 0x36 || !(r = gAnimAssocGroups[t].block) || !r->isLoaded)
        t = 0x36;
    return t;
}

// rebuilds the model's clump from the clothes description desc (old: the previous one)
// 0x5bc0e0
void Func_5bc0e0(int model, CClothes* desc, CClothesPrev* old, int a3) {
    SuspendCounter();
    CClumpModelInfo* mi = ((CClumpModelInfo*)gModelInfos[model]);
    short slot = mi->m_nTxdIndex;
    CTxdDef* txd = gTxdPool->GetAt(slot);
    void* clump = Func_5bf730(mi->m_pRwObject, txd->txd, desc, old, a3); // sic: no check of txd
    if (clump) {
        Func_5bc020();
        mi->AddTexDictionaryRef();
        mi->DeleteRwObject();
        mi->SetClump((RpClump*)clump);
        mi->RemoveTexDictionaryRef();
        LoadAllRequestedModels(true);
    }
    ResumeCounter();
}

// the clothes description of ped (+0x480 player data, its +4) gets the current fat and muscle stats
// 0x5bc170
void RebuildClothesFromStats(CPed* p, int model) {
    CPlayerPedData* pd = p->m_playerData;
    float f = GetStatValue(21);
    auto fatDesc = pd->m_pPedClothesDesc;
    fatDesc->field_70 = f;
    pd = p->m_playerData;
    f = GetStatValue(23);
    auto muscleDesc = pd->m_pPedClothesDesc;
    muscleDesc->field_74 = f;
    Func_5bc0e0(model, p->m_playerData->m_pPedClothesDesc, 0, 1);
}

// rebuilds the player ped's clump from its clothes description (with the current fat / muscle stats
// unless keepFatMuscle), keeping its animations; the description is saved at 0xc4a2a8
// 0x5bc1d0
void RebuildPlayerClothes(CPed* ped, char keepFatMuscle) {
    void* assoc = Func_4e0b10(ped->m_rwObject);
    CTask* t = ped->m_intelligence->m_TaskMgr.GetTaskSecondary(5); // MakeAbortable is CTask's slot 6
    if (t)
        t->MakeAbortable(ped, 2, 0);
    ped->DeleteRwObject();
    WorldRemove(ped);
    if (!keepFatMuscle) {
        CPlayerPedData* pd = ped->m_playerData;
        float f = GetStatValue(21);
        pd->m_pPedClothesDesc->field_70 = f;
        pd = ped->m_playerData;
        f = GetStatValue(23);
        pd->m_pPedClothesDesc->field_74 = f;
    }
    Func_5bc0e0(ped->m_modelIndex, ped->m_playerData->m_pPedClothesDesc, &gClothesModels_c4a2a8, 0);
    ped->ReloadModel();
    RpAnimBlendClumpGiveAssociations(ped->m_rwObject, assoc);
    memcpy(&gClothesModels_c4a2a8, ped->m_playerData->m_pPedClothesDesc, 0x78);
}

// rebuilds the player when the description's fat or muscle differ from the stats
// 0x5bc2b0
void Func_5bc2b0(CPed* p) {
    double f = p->m_playerData->m_pPedClothesDesc->field_70;
    if (f == GetStatValue(21)) {
        f = p->m_playerData->m_pPedClothesDesc->field_74;
        if (f == GetStatValue(23))
            return;
    }
    RebuildPlayerClothes(p, 0);
}

// 0x5bc320
void Func_5bc320(float a0) {
    SetStatValue(21, a0);
    RebuildPlayerClothes(gPlayerInfos[0].m_ped, 0);
}

// 0x5bc350
void Func_5bc350(float a0) {
    SetStatValue(23, a0);
    RebuildPlayerClothes(gPlayerInfos[0].m_ped, 0);
}

// writes the hashes of a and b (0 for a null name) into two fields of rec
// dstA, dstB: two name-hash slots of the record (CClothes::field_0 is an int array; +0x28 is field_0[10])
static void SetHashPair_5bc380(int* dstA, int* dstB, const char* a, const char* b) {
    unsigned ha = a ? HashKeyUpper(a) : 0;
    unsigned hb = b ? HashKeyUpper(b) : 0;
    *dstA = ha;
    *dstB = hb;
}

// sets the player's clothes name pair for the part named part (the first two names are "-" = none when
// they match it), then rebuilds the player (draft: field names are offsets only)
// 0x5bc380
void Func_5bc380(const char* a, const char* b, const char* part) {
    if (!strcmp(a, "-"))
        a = 0;
    if (!strcmp(b, "-"))
        b = 0;
    CClothes* rec = gPlayerInfos[0].m_ped->m_playerData->m_pPedClothesDesc;
    if (!strcmp(part, "torso")) SetHashPair_5bc380(&rec->field_0[10], &rec->field_0[0], a, b);
    if (!strcmp(part, "legs")) SetHashPair_5bc380(&rec->field_0[12], &rec->field_0[3], a, b);
    if (!strcmp(part, "feet")) SetHashPair_5bc380(&rec->field_0[13], &rec->field_0[4], a, b);
    if (!strcmp(part, "head")) SetHashPair_5bc380(&rec->field_0[11], &rec->field_0[1], a, b);
    if (!strcmp(part, "necklace")) SetHashPair_5bc380(&rec->field_0[23], &rec->field_0[5], a, b);
    if (!strcmp(part, "watch")) SetHashPair_5bc380(&rec->field_0[24], &rec->field_0[6], a, b);
    if (!strcmp(part, "glasses")) SetHashPair_5bc380(&rec->field_0[25], &rec->field_0[7], a, b);
    if (!strcmp(part, "hat")) SetHashPair_5bc380(&rec->field_0[26], &rec->field_0[8], a, b);
    if (!strcmp(part, "extra1")) SetHashPair_5bc380(&rec->field_0[27], &rec->field_0[9], a, b);
    RebuildPlayerClothes(gPlayerInfos[0].m_ped, 0);
}

// sets the player's clothes texture key for the texture slot parsed from slotStr (1..8; the slot
// is stored as texture key slot + 3) and clears the model slot it replaces, then rebuilds the player
// 0x5bc7c0
void Func_5bc7c0(const char* tex, const char* slotStr) {
    CPlayerPedData* pd = gPlayerInfos[0].m_ped->m_playerData;
    if (strcmp(tex, "-") == 0)
        tex = NULL;
    int k = atoi(slotStr);
    if ((unsigned)(k - 1) > 7)
        return;
    CClothes* desc = pd->m_pPedClothesDesc;
    int slot = k + 3;
    unsigned key = 0;
    if (tex)
        key = HashKeyUpper(tex);
    desc->field_0[10 + slot] = key;
    int model = Func_5bbd20(slot);
    if (model != 10)
        desc->field_0[model] = 0;
    RebuildPlayerClothes(gPlayerInfos[0].m_ped, 0);
}

// 0x5bc8b0
RwBool Func_5bc8b0(RwRaster* raster, const RwChar* name) {
    RwImage* r0 = RwImageCreate(raster->width, raster->height, raster->depth);
    RwImageAllocatePixels(r0);
    RwImageSetFromRaster(r0, raster);
    RtPNGImageWrite(r0, name);
    return RwImageDestroy(r0);
}

// requests the clothes model key.DFF of model id from the player image, with its flags 0x200 set
// 0x5bc920
void RequestClothingModel(int id, unsigned key) {
    int first = id;
    gModelInfos[first]->m_nFlags |= 0x200;
    int offset;
    gPlayerImgDir.FindItem_541de0(AppendKey(key, ".DFF"), &offset, &id);
    RequestFile(first, offset, id, gPlayerImg, 0x12);
}

// requests the clothes texture dictionary key.TXD from the player image into the next of four slots;
// returns the slot (-1 for no key)
// 0x5bc980
int Func_5bc980(unsigned key) {
    int slot = GetClothesTxdSlot(gNextClothesTxd_c4ed24);
    if (!key)
        return -1;
    if (++gNextClothesTxd_c4ed24 > 3)
        gNextClothesTxd_c4ed24 = 0;
    int offset, size;
    gPlayerImgDir.FindItem_541de0(AppendKey(key, ".TXD"), &offset, &size);
    RequestFile(slot + 20000, offset, size, gPlayerImg, 0x12);
    return slot;
}

// shares of the fat (stat over 200, per 800), muscle (stat 23 per 1000) and normal body, summing to 1;
// registers in the original (eax desc, esi fat, edi muscle, ebx normal), a static helper of 0x5bf730
// 0x5bca10
void Func_5bca10(CClothes* desc, float* fat, float* muscle, float* normal) {
    float f = desc->field_70;
    float m = GetStatValue(23);
    f = (float)(f - 200.0);
    if (0.0f > m)
        m = 0.0f;
    if (f < 0.0f) {
        f = 0.0f;
        *fat = (float)(f / 800.0);
    } else if (f < 0.0f) // sic: never true
        *fat = (float)(f / 1600.0);
    else
        *fat = (float)(f / 800.0);
    *muscle = (float)(m / 1000.0);
    if (1.0f < *fat)
        *fat = 1.0f;
    if (1.0f < *muscle)
        *muscle = 1.0f;
    *normal = 1.0f - (*fat + *muscle);
    float s = *fat + *muscle;
    if (s > 1.0f) {
        *fat = *fat / s;
        *muscle = *muscle / s;
        *normal = 0.0f;
    }
}

// 0x5bcae0
RpAtomic* Func_5bcae0(RpAtomic* a0, void* data) {
    RpAtomicInstance(a0);
    return a0;
}

// reloads a clump from the streaming buffer: the old clump's atomics are visited first, then it is destroyed
// 0x5bcb00
RpClump* Func_5bcb00(RpClump* clump) {
    RwFrame* p = clump->object.parent;
    FlushChannels();
    CVector vec(0.0f, 0.0f, 0.0f);
    RwFrameScale(p, &vec, rwCOMBINEREPLACE);
    RwCameraBeginUpdate(gRwCamera);
    RpClumpForAllAtomics(clump, Func_5bcae0, 0);
    RwCameraEndUpdate(gRwCamera);
    RwMemory mem = {gStreamingBuffers[0], (unsigned int)gMaxEntrySize << 12};
    RwStream* s = RwStreamOpen((RwStreamType)3, (RwStreamAccessType)3, &mem);
    if (s) {
        s->memoryPosition = 0;
        RpClumpStreamWrite(clump, s);
        RwStreamClose(s, &mem);
    }
    RpClumpDestroy(clump);
    RpClump* result = 0;
    s = RwStreamOpen((RwStreamType)3, (RwStreamAccessType)1, &mem);
    if (s) {
        if (RwStreamFindChunk(s, 0x10, 0, 0))
            result = RpClumpStreamRead(s);
        RwStreamClose(s, 0);
    }
    return result;
}

// 0x5bcbf0
RwTexture* Func_5bcbf0(RwTexture* a0, void* data) {
    RwTexDictionaryRemoveTexture(a0);
    RwTextureDestroy(a0);
    return a0;
}

// applies the clothes rules (0xc49940, from 0x5bb9a0) to the description: per rule an opcode and its
// operands; 4-7 add / remove exclusions (a key that must, or must not, be in the slot), 0-3 replace
// models / textures in the slots holding a key (0 only when a1)
// 0x5bcc10
void Func_5bcc10(CClothes* descArg, int a1) {
    CClothes* desc = descArg;
    int ex[8];
    bool want[8];
    int key, value, tex; // sic: kept from earlier rules where a rule doesn't set them
    for (int j = 0; j < 8; j++)
        ex[j] = -1;
    unsigned i = 0;
    while (i < (unsigned)gNumClothesRules) {
        int op = gClothesRules_c49940[i++];
        int slot = -1;
        int j;
        switch (op) {
            case 0:
                value = gClothesRules_c49940[i + 1];
                key = gClothesRules_c49940[i];
                i += 2;
                break;
            case 1:
                key = gClothesRules_c49940[i];
                slot = gClothesRules_c49940[i + 1];
                value = gClothesRules_c49940[i + 2];
                tex = gClothesRules_c49940[i + 3];
                i += 4;
                break;
            case 2:
                tex = gClothesRules_c49940[i + 1];
                key = gClothesRules_c49940[i];
                i += 2;
                break;
            case 3:
                slot = gClothesRules_c49940[i + 1];
                key = gClothesRules_c49940[i];
                i += 2;
                break;
            case 4:
            case 6:
                key = gClothesRules_c49940[i++];
                for (j = 0; j < 8; j++)
                    if (ex[j] == key) {
                        ex[j] = -1;
                        want[j] = op == 4;
                        break;
                    }
                break;
            case 5:
            case 7:
                for (j = 0; j < 8; j++)
                    if (ex[j] == -1) {
                        ex[j] = gClothesRules_c49940[i++];
                        want[j] = op == 5;
                        break;
                    }
                break;
        }
        for (int k = 0; k < 10; k++) {
            int s = slot != -1 ? slot : k;
            for (j = 0; j < 8; j++)
                if (ex[j] != -1 && (desc->field_0[s] == ex[j]) == want[j])
                    break;
            if (j != 8)
                continue;
            switch (op) {
                case 0:
                    if ((char)a1 && desc->field_0[k] == key)
                        desc->Func_5bb650(value, k);
                    break;
                case 1:
                    if (desc->field_0[k] == key) {
                        if (slot == 2) {
                            desc->Func_5bb650(value, 2);
                            break;
                        }
                        if (!tex)
                            tex = desc->field_0[10 + Func_5bbdc0(slot)];
                        if (!value)
                            value = desc->field_0[slot];
                        desc->Func_5bbec0(tex, value, Func_5bbdc0(slot));
                    }
                    break;
                case 2:
                    if (desc->field_0[k] == key)
                        desc->Func_5bbec0(tex, key, Func_5bbdc0(k));
                    break;
                case 3:
                    if (desc->field_0[k] == key)
                        desc->Func_5bb650(0, slot);
                    break;
            }
        }
    }
}

// 0x5bcf10
void Func_5bcf10(int n) {
    while (n != 0) {
        n--;
        SetModelIsDeletable(n + 384);
    }
}

// atomic callback: data = {name, found}; stops at the atomic whose frame is named name
// 0x5bcf40
RpAtomic* FindAtomicByFrameNameCB(RpAtomic* atomic, void* dataArg) {
    void** data = (void**)dataArg; // data[0]: the name (char*), data[1]: the found atomic
    auto frame = atomic->parent;
    if (!_stricmp((const char*)data[0], GetFrameNodeName(frame))) {
        data[1] = atomic;
        return 0;
    }
    return atomic;
}

// 0x5bcf80
char* Func_5bcf80(void* clump, const char* name) {
    char* data[2];
    data[1] = 0;
    data[0] = (char*)name;
    RpClumpForAllAtomics((RpClump *)clump, (RpAtomicCallBack)FindAtomicByFrameNameCB, data);
    return data[1];
}

// the node ids of the "normal" atomic's hierarchy into row i of 0xc4a320 (0xffff-terminated when short)
// 0x5bd020
void Func_5bd020(void* clump, int i) {
    const char* data[2];
    data[1] = 0;
    data[0] = "normal";
    RpClumpForAllAtomics((RpClump *)clump, (RpAtomicCallBack)FindAtomicByFrameNameCB, data);
    RpHAnimHierarchy* h = RpSkinAtomicGetHAnimHierarchy((const RpAtomic *)((void*)data[1]));
    int n = 0;
    if (h->numNodes > 0) {
        for (n = 0; n < h->numNodes; n++)
            gBoneIds_c4a320[i][n] = (unsigned short)h->pNodeInfo[n].nodeID;
        if (n >= 0x40)
            return;
    }
    gBoneIds_c4a320[i][n] = 0xffff;
}

// adds weight w of bone b to the up to 8 accumulated bones (past the 8th: into acc[8], sic)
static inline void AddBoneWeight_5bd(unsigned char* idx, float* acc, unsigned char b, float w) {
    if (w == 0.0f)
        return;
    int j;
    for (j = 0; j < 8; j++) {
        if (acc[j] == 0.0f) {
            idx[j] = b;
            acc[j + 1] = 0.0f;
            break;
        }
        if (idx[j] == b)
            break;
    }
    acc[j] += w;
}
// the atomics a, b and c of clump (by frame name) blended into a's geometry by the weights: positions,
// normals (renormalised), uvs and skin weights (the four largest bones by order of appearance);
// returns a's geometry
// '3' keeps the overloads apart
// 0x5bd0b0
RpGeometry* BlendGeometry3(void* clump, const char* a, const char* b, const char* c, float wa, float wb, float wc) {
    RpGeometry* geom[3];
    char* atomic[3];
    float* uv[3];
    float* nrm[3];
    float* pos[3];
    unsigned char* bi[3]; // bi[0] is written: the blended indices go into the first skin (the SDK getter returns const)
    float* bw[3];
    // the original unrolls this loop: three RpClumpForAllAtomics sites, one per name
    const char* data[2];
    data[1] = 0;
    data[0] = a;
    RpClumpForAllAtomics((RpClump *)clump, (RpAtomicCallBack)FindAtomicByFrameNameCB, data);
    atomic[0] = (char*)data[1];
    data[1] = 0;
    data[0] = b;
    RpClumpForAllAtomics((RpClump *)clump, (RpAtomicCallBack)FindAtomicByFrameNameCB, data);
    atomic[1] = (char*)data[1];
    data[1] = 0;
    data[0] = c;
    RpClumpForAllAtomics((RpClump *)clump, (RpAtomicCallBack)FindAtomicByFrameNameCB, data);
    atomic[2] = (char*)data[1];
    for (int i = 0; i < 3; i++) {
        RpGeometry* g = ((RpAtomic*)atomic[i])->geometry;
        RpMorphTarget* mt = g->morphTarget;
        geom[i] = g;
        RpSkin* skin = RpSkinGeometryGetSkin(g);
        pos[i] = &mt->verts->x;
        nrm[i] = &mt->normals->x;
        uv[i] = (float*)g->texCoords[0];
        bi[i] = (unsigned char*)RpSkinGetVertexBoneIndices(skin); // four byte bone indices per vertex in each RwUInt32
        bw[i] = RpSkinGetVertexBoneWeights(skin)->w;
    }
    RpGeometry* g0 = geom[0];
    RpGeometryLock(g0, 0xfff);
    for (int v = 0; v < g0->numVertices; v++) {
        pos[0][0] = wc * pos[2][0] + pos[0][0] * wa + pos[1][0] * wb;
        pos[0][1] = pos[2][1] * wc + pos[0][1] * wa + pos[1][1] * wb;
        pos[0][2] = pos[2][2] * wc + pos[0][2] * wa + pos[1][2] * wb;
        nrm[0][0] = nrm[2][0] * wc + nrm[0][0] * wa + nrm[1][0] * wb;
        nrm[0][1] = nrm[2][1] * wc + wa * nrm[0][1] + nrm[1][1] * wb;
        nrm[0][2] = wa * nrm[0][2] + nrm[1][2] * wb + nrm[2][2] * wc;
        RwV3dNormalize((RwV3d *)nrm[0], (const RwV3d *)nrm[0]);
        uv[0][0] = wb * uv[1][0] + wa * uv[0][0] + wc * uv[2][0];
        uv[0][1] = uv[2][1] * wc + uv[0][1] * wa + uv[1][1] * wb;
        unsigned char idx[8];
        float acc[9];
        *(int*)idx = 0;
        acc[0] = 0.0f;
        acc[1] = 0.0f;
        acc[2] = 0.0f;
        acc[3] = 0.0f;
        acc[4] = 0.0f;
        float w3[3] = {wa, wb, wc};
        for (int i = 0; i < 3; i++)
            for (int k = 0; k < 4; k++)
                AddBoneWeight_5bd(idx, acc, bi[i][k], bw[i][k] * w3[i]);
        for (int k = 0; k < 4; k++) {
            bi[0][k] = idx[k];
            bw[0][k] = acc[k];
        }
        if (acc[4] != 0.0f) {
            float s = acc[1] + acc[0] + acc[2] + acc[3];
            bw[0][0] = bw[0][0] / s;
            bw[0][1] = bw[0][1] / s;
            bw[0][2] = bw[0][2] / s;
            bw[0][3] = bw[0][3] / s;
        }
        for (int i = 0; i < 3; i++) {
            uv[i] += 2;
            bi[i] += 4;
            bw[i] += 4;
            pos[i] += 3;
            nrm[i] += 3;
        }
    }
    RpGeometryUnlock(g0);
    Func_7814a0_5bd(g0);
    return g0;
}

// loads the clothes models key[i] (.DFF, model ids 0x180+i, the next one requested ahead) and keeps the
// geometry blended by the three weights, plus the bone ids (0x5bd020); out[i] 0 for no key
// 0x5be000
void Func_5be000(void** out, unsigned* keys, float wNormal, float wFat, float wMuscle) {
    for (int i = 0; i < 10; i++) {
        int id = 0x180 + i;
        if (!keys[i]) {
            out[i] = 0;
            continue;
        }
        gModelInfos[id]->m_nFlags |= 0x200;
        int offset, size;
        gPlayerImgDir.FindItem_541de0(AppendKey(keys[i], ".DFF"), &offset, &size);
        RequestFile(id, offset, size, gPlayerImg, 0x12);
        LoadAllRequestedModels(true);
        if (id + 1 - 384 < 10 && keys[i + 1]) {
            gModelInfos[id + 1]->m_nFlags |= 0x200;
            int offset2, size2;
            gPlayerImgDir.FindItem_541de0(AppendKey(keys[i + 1], ".DFF"), &offset2, &size2);
            RequestFile(id + 1, offset2, size2, gPlayerImg, 0x12);
            LoadRequestedModels();
        }
        CBaseModelInfo* mi = gModelInfos[id];
        out[i] = BlendGeometry3(mi->m_pRwObject, "normal", "fat", "ripped", wNormal, wFat, wMuscle);
        Func_5bd020(mi->m_pRwObject, i);
        StreamingRemoveModel(id);
    }
}

// 0x5be170
void Func_5be170(void* a0, void* a1) {
    operator delete(a0);
    operator delete(a1);
}

// one byte per bone of row i of 0xc4a320: the hierarchy's node index of that id, 0 if missing; stops at 0xffff
// 0x5be190
void Func_5be190(char* out, int* hier, int i) {
    for (int n = 0; n < 0x40; n++) {
        int id = (short)gBoneIds_c4a320[i][n];
        if (id == -1)
            return;
        char c = (char)RpHAnimIDGetIndex((RpHAnimHierarchy *)hier, id);
        if (c == -1)
            c = 0;
        out[n] = c;
    }
}

// copy of a texture (new raster with the same pixels, level 0)
// 0x5be1e0
RwTexture* CopyTexture_5be1e0(RwTexture* tex) {
    RwRaster* src = tex->raster;
    RwRaster* r = RwRasterCreate(src->width, src->height, src->depth,
                             (src->format & 0xffffff6f) << 8 | 4);
    void* from = RwRasterLock(src, 0, 2);
    void* to = RwRasterLock(r, 0, 1);
    memcpy(to, from, src->stride * src->height);
    RwRasterUnlock(src);
    RwRasterUnlock(r);
    RwTexture* t = RwTextureCreate(r);
    t->filter = 2;
    return t;
}

// copies src's pixels that have any alpha onto dst (both textures' rasters, 32-bit)
// 0x5be260
void Func_5be260(RwTexture* dst, RwTexture* src) {
    RwRaster* d = dst->raster;
    RwRaster* s = src->raster;
    unsigned* sp = (unsigned*)RwRasterLock(s, 0, 3);
    unsigned* dp = (unsigned*)RwRasterLock(d, 0, 3);
    for (int i = 0; i < s->width * s->height; i++)
        if (sp[i] & 0xff000000)
            dp[i] = sp[i];
    RwRasterUnlock(s);
    RwRasterUnlock(d);
}

// tex's rgb = tex * wNormal + fatTex * wFat + rippedTex * wMuscle per pixel (32-bit rasters, the fat
// one's size; alpha kept); a6 unused
// tex's rgb = tex * wThin + fatTex * wFat per pixel (32-bit rasters, the fat one's size; alpha kept);
// a4 unused
// 0x5be2d0
void Func_5be2d0(RwTexture* tex, RwTexture* fatTex, float wThin, float wFat, int a4) {
    RwRaster* f = fatTex->raster;
    RwRaster* d = tex->raster;
    SuspendCounter();
    unsigned char* fp = (unsigned char*)RwRasterLock(f, 0, 2);
    unsigned char* dp = (unsigned char*)RwRasterLock(d, 0, 3);
    for (int i = 0; i < f->width * f->height; i++) {
        unsigned char c0 = (unsigned char)(int)(dp[0] * wThin + fp[0] * wFat);
        unsigned char c1 = (unsigned char)(int)(dp[1] * wThin + fp[1] * wFat);
        unsigned char c2 = (unsigned char)(int)(dp[2] * wThin + fp[2] * wFat);
        dp[2] = c2;
        dp[0] = c0;
        dp[1] = c1;
        fp += 4;
        dp += 4;
    }
    RwRasterUnlock(f);
    RwRasterUnlock(d);
    ResumeCounter();
}

// 0x5be4a0
void Func_5be4a0(RwTexture* tex, RwTexture* fatTex, RwTexture* rippedTex, float wNormal, float wFat, float wMuscle, int a6) {
    RwRaster* f = fatTex->raster;
    RwRaster* r = rippedTex->raster;
    RwRaster* d = tex->raster;
    SuspendCounter();
    unsigned char* fp = (unsigned char*)RwRasterLock(f, 0, 2);
    unsigned char* rp = (unsigned char*)RwRasterLock(r, 0, 2);
    unsigned char* dp = (unsigned char*)RwRasterLock(d, 0, 3);
    for (int i = 0; i < f->width * f->height; i++) {
        unsigned char c[3];
        for (int k = 0; k < 3; k++) {
            unsigned char v = (unsigned char)(int)(fp[k] * wFat + dp[k] * wNormal + rp[k] * wMuscle);
            c[k] = v > 0 ? v : 0; // (a clamp to 0-255 that the byte already satisfies)
        }
        dp[0] = c[0];
        dp[2] = c[2];
        dp[1] = c[1];
        fp += 4;
        rp += 4;
        dp += 4;
    }
    RwRasterUnlock(f);
    RwRasterUnlock(r);
    RwRasterUnlock(d);
    ResumeCounter();
}

// like 0x5be4a0, then the tattoo texture blended over by its alpha: c += (tattoo - c) * a / 255
// 0x5be6f0
void Func_5be6f0(RwTexture* tex, RwTexture* fatTex, RwTexture* rippedTex, float wNormal, float wFat, float wMuscle, int a6,
                 RwTexture* tattoo) {
    RwRaster* f = fatTex->raster;
    RwRaster* d = tex->raster;
    RwRaster* r = rippedTex->raster;
    RwRaster* t = tattoo->raster;
    SuspendCounter();
    unsigned char* fp = (unsigned char*)RwRasterLock(f, 0, 2);
    unsigned char* rp = (unsigned char*)RwRasterLock(r, 0, 2);
    unsigned char* dp = (unsigned char*)RwRasterLock(d, 0, 3);
    unsigned char* tp = (unsigned char*)RwRasterLock(t, 0, 2);
    for (int i = 0; i < f->width * f->height; i++) {
        unsigned char c[3];
        for (int k = 0; k < 3; k++)
            c[k] = (unsigned char)(int)(rp[k] * wMuscle + dp[k] * wNormal + fp[k] * wFat);
        unsigned a = tp[3];
        for (int k = 0; k < 3; k++)
            dp[k] = (unsigned char)(int)((double)(int)((tp[k] - c[k]) * a) / 255.0 + c[k]);
        fp += 4;
        rp += 4;
        dp += 4;
        tp += 4;
    }
    RwRasterUnlock(f);
    RwRasterUnlock(r);
    RwRasterUnlock(d);
    RwRasterUnlock(t);
    ResumeCounter();
}

// 0x5bea30
void Func_5bea30(int a0) {
    Func_5c01c0(&gColPluginBuf.bytes[1024], 0x3c00);
    g_c4ece4.Func_5c0000(a0);
}

// 0x5bea70
void Func_5bea70(int a0) { g_c4ece4.ReduceBranches(a0); }

// 0x5bea90
void Func_5bea90(unsigned char* p) {
    if (p[3] == 0) g_c4ece4.m_bHasTransparentPixels = 1;
    g_c4ece4.Func_5c04e0(p[0], p[1], p[2]);
}

// 0x5beac0
void Func_5beac0(unsigned char* a0) { g_c4ece4.FillPalette(a0); }

// the texture of txd slot (merged onto tex by alpha, or copied when tex is 0), with the next clothes
// txd for key requested into *nextSlot (-1 without a key); the slot is released afterwards
// 0x5beb10
RwTexture* Func_5beb10(RwTexture* tex, int slot, unsigned key, int* nextSlot) {
    if (slot == -1) {
        if (key) {
            *nextSlot = Func_5bc980(key);
            LoadRequestedModels();
            return tex;
        }
        *nextSlot = -1;
        return tex;
    }
    LoadAllRequestedModels(true);
    if (key) {
        *nextSlot = Func_5bc980(key);
        LoadRequestedModels();
    } else
        *nextSlot = -1;
    CTxdDef* txd = gTxdPool->GetAt(slot);
    RwTexture* t = (RwTexture*)GetFirstTexture(txd->txd);
    if (tex)
        Func_5be260(tex, t);
    else
        tex = CopyTexture_5be1e0(t);
    StreamingRemoveModel(slot + 20000);
    return tex;
}

static void* Txd_5be(int slot) {
    CTxdDef* t = gTxdPool->GetAt(slot);
    return t->txd; // sic: no check of a free slot
}
// the player's skin textures into txd: torso (with the tattoos of texture slots 4-12) and legs blended by
// the body weights, face, then the clothes textures of slots 0-3 and 13-17 over them
// 0x5bebe0
void ConstructTextures(void* txd, unsigned* keys, float wNormal, float wFat, float wMuscle) {
    RwTexture* tattoo = 0;
    int slot = Func_5bc980(keys[4]);
    LoadRequestedModels();
    int next, torsoSlot;
    for (int k = 4; k <= 12; k++) {
        if (k < 12)
            tattoo = Func_5beb10(tattoo, slot, keys[k + 1], &next);
        else
            tattoo = Func_5beb10(tattoo, slot, HashKeyUpper(gClothesNames_943648[0]), &torsoSlot);
        slot = next;
    }
    if (wFat < 0.0f) {
        wNormal = wFat + wNormal;
        wFat = 0.0f;
    }
    LoadAllRequestedModels(true);
    int clothesSlot = Func_5bc980(keys[0]);
    LoadRequestedModels();
    void* t = Txd_5be(torsoSlot);
    RwTexture* base = RwTexDictionaryFindNamedTexture((RwTexDictionary *)t, gClothesNames_943648[4]);
    RwTexture* fatT = RwTexDictionaryFindNamedTexture((RwTexDictionary *)t, gClothesNames_943648[5]);
    RwTexture* ripT = RwTexDictionaryFindNamedTexture((RwTexDictionary *)t, gClothesNames_943648[6]);
    RwTexture* torso = CopyTexture_5be1e0(base);
    if (tattoo) {
        Func_5be6f0(torso, fatT, ripT, wNormal, wFat, wMuscle, 0x6c, tattoo);
        RwTextureDestroy(tattoo);
    } else
        Func_5be4a0(torso, fatT, ripT, wNormal, wFat, wMuscle, 0x6c);
    StreamingRemoveModel(torsoSlot + 20000);
    int legsSlot;
    Func_5beb10(torso, clothesSlot, HashKeyUpper(gClothesNames_943648[1]), &legsSlot);
    RwTextureSetName(torso, gClothesTexNames_943678[0]);
    RwTexDictionaryAddTexture((RwTexDictionary *)txd, torso);
    LoadAllRequestedModels(true);
    clothesSlot = Func_5bc980(keys[2]);
    LoadRequestedModels();
    t = Txd_5be(legsSlot);
    base = RwTexDictionaryFindNamedTexture((RwTexDictionary *)t, gClothesNames_943648[7]);
    fatT = RwTexDictionaryFindNamedTexture((RwTexDictionary *)t, gClothesNames_943648[8]);
    ripT = RwTexDictionaryFindNamedTexture((RwTexDictionary *)t, gClothesNames_943648[9]);
    RwTexture* legs = CopyTexture_5be1e0(base);
    Func_5be4a0(legs, fatT, ripT, wNormal, wFat, wMuscle, 0x6c);
    StreamingRemoveModel(legsSlot + 20000);
    int faceSlot;
    unsigned faceKey = keys[1] ? keys[1] : HashKeyUpper(gClothesNames_943648[2]);
    Func_5beb10(legs, clothesSlot, faceKey, &faceSlot);
    RwTextureSetName(legs, gClothesTexNames_943678[3]);
    RwTexDictionaryAddTexture((RwTexDictionary *)txd, legs);
    LoadAllRequestedModels(true);
    int feetSlot = keys[3] ? Func_5bc980(keys[3]) : Func_5bc980(HashKeyUpper(gClothesNames_943648[3]));
    LoadRequestedModels();
    t = Txd_5be(faceSlot);
    base = RwTexDictionaryFindNamedTexture((RwTexDictionary *)t, gClothesNames_943648[10]);
    RwTexture* faceFat = RwTexDictionaryFindNamedTexture((RwTexDictionary *)t, gClothesNames_943648[11]);
    RwTexture* face;
    if (base) {
        face = CopyTexture_5be1e0(base);
        if (faceFat)
            Func_5be2d0(face, faceFat, (wMuscle + wNormal) / (wFat + wMuscle + wNormal), wFat / (wMuscle + wNormal + wFat), 0x6c);
    } else
        face = CopyTexture_5be1e0((RwTexture*)GetFirstTexture(t));
    StreamingRemoveModel(faceSlot + 20000);
    RwTextureSetName(face, gClothesTexNames_943678[1]);
    RwTexDictionaryAddTexture((RwTexDictionary *)txd, face);
    int s4, s8;
    RwTexture* c = Func_5beb10(0, feetSlot, keys[13], &s4);
    RwTextureSetName(c, gClothesTexNames_943678[4]);
    RwTexDictionaryAddTexture((RwTexDictionary *)txd, c);
    // four accessory textures, unrolled in the original (pairs at 0x5bf11d, 0x5bf14c, 0x5bf17f, 0x5bf1b2):
    // the source slot alternates between s4 and s8
    c = Func_5beb10(0, s4, keys[14], &s8);
    if (c) {
        RwTextureSetName(c, gClothesTexNames_943678[5]);
        RwTexDictionaryAddTexture((RwTexDictionary *)txd, c);
    }
    c = Func_5beb10(0, s8, keys[15], &s4);
    if (c) {
        RwTextureSetName(c, gClothesTexNames_943678[6]);
        RwTexDictionaryAddTexture((RwTexDictionary *)txd, c);
    }
    c = Func_5beb10(0, s4, keys[16], &s8);
    if (c) {
        RwTextureSetName(c, gClothesTexNames_943678[7]);
        RwTexDictionaryAddTexture((RwTexDictionary *)txd, c);
    }
    c = Func_5beb10(0, s8, keys[17], &s4);
    if (c) {
        RwTextureSetName(c, gClothesTexNames_943678[8]);
        RwTexDictionaryAddTexture((RwTexDictionary *)txd, c);
    }
    if (s4 != -1) {
        LoadAllRequestedModels(true);
        RwTexture* last = CopyTexture_5be1e0((RwTexture*)GetFirstTexture(Txd_5be(s4)));
        StreamingRemoveModel(s4 + 20000);
        RwTextureSetName(last, gClothesTexNames_943678[9]);
        RwTexDictionaryAddTexture((RwTexDictionary *)txd, last);
    }
}

// two atomics (by frame name) blended into a's geometry by the weights wa and wb: positions, normals
// (renormalised), uvs and skin weights; returns a's geometry (draft)
// 0x5bd840
RpGeometry* Func_5bd840(void* clump, const char* a, const char* b, float wa, float wb) {
    RpGeometry* g[2];
    float* pos[2];
    float* nrm[2];
    float* uv[2];
    unsigned char* bi[2]; // bi[0] is written: the blended indices go into the first skin (the SDK getter returns const)
    float* bw[2];
    const char* names[2] = {a, b};
    const float w[2] = {wa, wb};
    for (int i = 0; i < 2; i++) {
        g[i] = ((RpAtomic*)Func_5bcf80(clump, names[i]))->geometry;
        RpMorphTarget* mt = g[i]->morphTarget;
        RpSkin* skin = RpSkinGeometryGetSkin(g[i]);
        pos[i] = &mt->verts->x;
        nrm[i] = &mt->normals->x;
        uv[i] = (float*)g[i]->texCoords[0];
        bi[i] = (unsigned char*)RpSkinGetVertexBoneIndices(skin); // four byte bone indices per vertex in each RwUInt32
        bw[i] = RpSkinGetVertexBoneWeights(skin)->w;
    }
    RpGeometry* g0 = g[0];
    RpGeometryLock(g0, 0xfff);
    for (int v = 0; v < g0->numVertices; v++) {
        for (int k = 0; k < 3; k++)
            pos[0][k] = wa * pos[0][k] + wb * pos[1][k];
        for (int k = 0; k < 3; k++)
            nrm[0][k] = wa * nrm[0][k] + wb * nrm[1][k];
        RwV3dNormalize((RwV3d *)nrm[0], (const RwV3d *)nrm[0]);
        for (int k = 0; k < 2; k++)
            uv[0][k] = wa * uv[0][k] + wb * uv[1][k];
        unsigned char idx[8];
        float acc[9];
        *(int*)idx = 0;
        for (int k = 0; k < 5; k++)
            acc[k] = 0.0f;
        for (int i = 0; i < 2; i++)
            for (int k = 0; k < 4; k++)
                AddBoneWeight_5bd(idx, acc, bi[i][k], bw[i][k] * w[i]);
        for (int k = 0; k < 4; k++) {
            bi[0][k] = idx[k];
            bw[0][k] = acc[k];
        }
        if (acc[4] != 0.0f) {
            float s = acc[0] + acc[1] + acc[2] + acc[3];
            for (int k = 0; k < 4; k++)
                bw[0][k] /= s;
        }
        for (int i = 0; i < 2; i++) {
            pos[i] += 3;
            nrm[i] += 3;
            uv[i] += 2;
            bi[i] += 4;
            bw[i] += 4;
        }
    }
    RpGeometryUnlock(g0);
    Func_7814a0_5bd(g0);
    return g0;
}

// a's vertices take b's positions, normals, uvs and skin weights (copy, no blend) (draft)
// 0x5bde20
RpGeometry* Func_5bde20(void* clump, const char* a, const char* b) {
    RpGeometry* g[2];
    float* pos[2];
    float* nrm[2];
    float* uv[2];
    unsigned char* bi[2]; // bi[0] is written: the blended indices go into the first skin (the SDK getter returns const)
    float* bw[2];
    const char* names[2] = {a, b};
    for (int i = 0; i < 2; i++) {
        g[i] = ((RpAtomic*)Func_5bcf80(clump, names[i]))->geometry;
        RpMorphTarget* mt = g[i]->morphTarget;
        RpSkin* skin = RpSkinGeometryGetSkin(g[i]);
        pos[i] = &mt->verts->x;
        nrm[i] = &mt->normals->x;
        uv[i] = (float*)g[i]->texCoords[0];
        bi[i] = (unsigned char*)RpSkinGetVertexBoneIndices(skin); // four byte bone indices per vertex in each RwUInt32
        bw[i] = RpSkinGetVertexBoneWeights(skin)->w;
    }
    RpGeometry* ga = g[0];
    RpGeometryLock(ga, 0xfff);
    for (int v = 0; v < ga->numVertices; v++) {
        for (int k = 0; k < 3; k++) {
            pos[0][k] = pos[1][k];
            nrm[0][k] = nrm[1][k];
        }
        for (int k = 0; k < 2; k++)
            uv[0][k] = uv[1][k];
        for (int k = 0; k < 4; k++) {
            bi[0][k] = bi[1][k];
            bw[0][k] = bw[1][k];
        }
        for (int i = 0; i < 2; i++) {
            pos[i] += 3;
            nrm[i] += 3;
            uv[i] += 2;
            bi[i] += 4;
            bw[i] += 4;
        }
    }
    RpGeometryUnlock(ga);
    for (int i = 0; i < 2; i++) {
        RpSkin* skin = RpSkinGeometryGetSkin(g[i]);
        RpSkinGetVertexBoneIndices(skin); // results unused here, the original makes the calls
        RpSkinGetVertexBoneWeights(skin);
    }
    Func_7814a0_5bd(ga);
    return ga;
}

// one geometry from the n clothes geometries (positions, normals, uvs; triangles with mats[i]), and the
// skin's weights / bone indices of all their vertices remapped to hier's node indices (0xc4a320 rows)
// 0x5bf2c0
void Func_5bf2c0(RpHAnimHierarchy* hier, RpGeometry** geomOut, RwMatrixWeights** weightsOut, RwUInt32** indicesOut, int n, void** geoms, RpMaterial** mats) {
    int numVerts = 0, numTris = 0;
    for (int i = 0; i < n; i++) {
        RpGeometry* g = (RpGeometry*)geoms[i];
        if (g) {
            numVerts += g->numVertices;
            numTris += g->numTriangles;
        }
    }
    RpGeometry* geom = RpGeometryCreate(numVerts, numTris, 0x35);
    *geomOut = geom;
    RpMorphTarget* mt = geom->morphTarget;
    float* uv = (float*)geom->texCoords[0];
    float* pos = &mt->verts->x;
    float* nrm = &mt->normals->x;
    char* tri = (char*)geom->triangles;
    int base = 0;
    for (int i = 0; i < n; i++) {
        RpGeometry* g = (RpGeometry*)geoms[i];
        if (!g)
            continue;
        RpMorphTarget* gmt = g->morphTarget;
        int nv = g->numVertices;
        int nt = g->numTriangles;
        for (int v = 0; v < nv; v++) {
            float* sp = &gmt->verts[v].x;
            pos[0] = sp[0];
            pos[1] = sp[1];
            pos[2] = sp[2];
            float* sn = &gmt->normals[v].x;
            nrm[0] = sn[0];
            nrm[1] = sn[1];
            nrm[2] = sn[2];
            float* su = (float*)g->texCoords[0] + v * 2;
            uv[0] = su[0];
            uv[1] = su[1];
            uv += 2;
            pos += 3;
            nrm += 3;
        }
        short* st = (short*)g->triangles;
        for (int t = nt; t; t--) {
            short b = (short)base;
            RpGeometryTriangleSetVertexIndices(geom, (RpTriangle *)tri, st[0] + b, st[1] + b, st[2] + b);
            RpGeometryTriangleSetMaterial(geom, (RpTriangle *)tri, mats[i]);
            tri += 8;
            st += 4;
        }
        base += nv;
    }
    float sphere[4];
    RpMorphTargetCalcBoundingSphere(mt, (RwSphere *)sphere);
    memcpy(&mt->boundingSphere, sphere, 0x10);
    RpGeometryUnlock(geom);
    RwMatrixWeights* w = (RwMatrixWeights*)operator new(numVerts * sizeof(RwMatrixWeights));
    *weightsOut = w;
    char* idx = (char*)operator new(numVerts * sizeof(int));
    *indicesOut = (RwUInt32*)idx; // four byte bone indices per vertex
    for (int i = 0; i < n; i++) {
        RpGeometry* g = (RpGeometry*)geoms[i];
        if (!g)
            continue;
        RpSkin* skin = RpSkinGeometryGetSkin(g);
        int nv = g->numVertices;
        char remap[0x40];
        for (int k = 0; k < 0x40; k++) {
            if ((short)gBoneIds_c4a320[i][k] == -1)
                break;
            char c = (char)RpHAnimIDGetIndex(hier, (short)gBoneIds_c4a320[i][k]);
            if (c == -1)
                c = 0;
            remap[k] = c;
        }
        for (int v = 0; v < nv; v++) {
            const unsigned char* bi = (const unsigned char*)RpSkinGetVertexBoneIndices(skin) + v * 4; // four byte indices per vertex
            idx[0] = remap[bi[0]];
            idx[1] = remap[bi[1]];
            idx[2] = remap[bi[2]];
            idx[3] = remap[bi[3]];
            float* sw = (RpSkinGetVertexBoneWeights(skin) + v)->w;
            w->w[0] = sw[0];
            w->w[1] = sw[1];
            w->w[2] = sw[2];
            w->w[3] = sw[3];
            idx += 4;
            w++;
        }
    }
}

// 0x5bf5e0
// Draft (Ghidra-based): rebuilds the 256-entry palette at gColPluginBuf from raster data.
void Func_5bf5e0(RwRaster** param_1, int param_2) {
    RwRaster* iVar2 = *param_1;
    int* puVar4;
    unsigned char* local_8;
    unsigned char* pbVar7;
    int* puVar1;
    int iVar5;
    int iVar6;
    unsigned char bVar3;

    SuspendCounter();
    Func_7786f0();
    local_8 = (unsigned char*)RwRasterLock(iVar2, 0, 2);
    puVar4 = (int*)RwRasterLockPalette(iVar2, 2);
    Func_5c01c0(&gColPluginBuf.bytes[1024], 0x3c00);
    g_c4ece4.Func_5c0000(0x100);
    iVar6 = 0;
    pbVar7 = local_8;
    if (0 < iVar2->height * iVar2->stride) {
        do {
            puVar1 = puVar4 + *pbVar7;
            if (((unsigned char*)puVar4)[(unsigned)*pbVar7 * 4 + 3] == 0)
                g_c4ece4.m_bHasTransparentPixels = 1;
            g_c4ece4.Func_5c04e0(((unsigned char*)puVar1)[0], ((unsigned char*)puVar1)[1],
                                 ((unsigned char*)puVar1)[2]);
            iVar6 = iVar6 + 1;
            pbVar7 = pbVar7 + 1;
        } while (iVar6 < iVar2->height * iVar2->stride);
    }
    g_c4ece4.ReduceBranches(0x100 - param_2);
    g_c4ece4.FillPalette((unsigned char*)gColPluginBuf.bytes);
    iVar6 = 0;
    if (0 < iVar2->height * iVar2->stride) {
        do {
            puVar1 = puVar4 + *local_8;
            if (((unsigned char*)puVar4)[(unsigned)*local_8 * 4 + 3] == 0)
                bVar3 = 0;
            else
                bVar3 = (unsigned char)g_c4ece4.FindNearestColour(((unsigned char*)puVar1)[0],
                                                            ((unsigned char*)puVar1)[1],
                                                            ((unsigned char*)puVar1)[2]);
            *local_8 = bVar3;
            local_8 = local_8 + 1;
            iVar6 = iVar6 + 1;
        } while (iVar6 < iVar2->height * iVar2->stride);
    }
    int* colSrc = gColPluginBuf.ints; // the scratch buffer, read in step with puVar4
    iVar5 = 0x100;
    do {
        *puVar4 = *colSrc;
        puVar4 = puVar4 + 1;
        colSrc = colSrc + 1;
        iVar5 = iVar5 - 1;
    } while (iVar5 != 0);
    RwRasterUnlock(iVar2);
    RwRasterUnlockPalette(iVar2);
    Func_5bfce0();
    Func_778700();
    ResumeCounter();
}

// a new skinned player clump from the clothes description desc (0 when nothing differs from old):
// the clothes models blended by fat / muscle into one geometry with the textures of txd
// 0x5bf730
void* Func_5bf730(void* clump, void* txd, CClothes* desc, CClothesPrev* old, int a4) {
    CClothes local;
    gPlayerImgDir.Init(0x226, gPlayerImgEntries_c4a820);
    gPlayerImgDir.ReadDirFile("MODELS\\PLAYER.IMG");
    // the original unrolls this loop: five checks, one call site each
    if (!desc->field_0[0])
        desc->SetModelKey(gDefaultClothes_943634[0], 0);
    if (!desc->field_0[1])
        desc->SetModelKey(gDefaultClothes_943634[1], 1);
    if (!desc->field_0[2])
        desc->SetModelKey(gDefaultClothes_943634[2], 2);
    if (!desc->field_0[3])
        desc->SetModelKey(gDefaultClothes_943634[3], 3);
    if (!desc->field_0[4])
        desc->SetModelKey(gDefaultClothes_943634[4], 4);
    gOldDesc_c4ece0 = old;
    if (!old) {
        gRebuildFatMuscle_9436a0 = 1;
        gRebuildModels_9436a1 = 1;
        gRebuildTextures_9436a2 = 1;
    } else {
        gRebuildModels_9436a1 = 0;
        gRebuildTextures_9436a2 = 0;
        if (desc->field_70 == old->fat && desc->field_74 == old->muscle)
            gRebuildFatMuscle_9436a0 = 0;
        else {
            gRebuildFatMuscle_9436a0 = 1;
            gRebuildModels_9436a1 = 1;
        }
        for (int i = 0; i < 10; i++)
            if (desc->field_0[i] != old->keys[i]) {
                gRebuildModels_9436a1 = 1;
                break;
            }
        for (int i = 0; i < 18; i++)
            if (desc->field_0[10 + i] != old->keys[10 + i]) {
                gRebuildTextures_9436a2 = 1;
                break;
            }
        if (!gRebuildFatMuscle_9436a0 && !gRebuildModels_9436a1 && !gRebuildTextures_9436a2)
            return 0;
    }
    memcpy(&local, desc, 0x78);
    Func_5bcc10(&local, a4);
    float fat, muscle, normal;
    Func_5bca10(&local, &fat, &muscle, &normal);
    if ((gRebuildTextures_9436a2 || gRebuildFatMuscle_9436a0) && !(char)a4) {
        RwTexDictionaryForAllTextures((const RwTexDictionary *)txd, Func_5bcbf0, 0);
        ConstructTextures(txd, (unsigned*)&local.field_0[10], normal, fat, muscle);
    }
    RpMaterial* mats[10];
    for (int i = 0; i < 10; i++) {
        void* tex = RwTexDictionaryFindNamedTexture((RwTexDictionary *)txd, gClothesTexNames_943678[i]);
        if (tex) {
            RwRGBA white = {0xff, 0xff, 0xff, 0xff};
            RpMaterial* m = RpMaterialCreate();
            mats[i] = m;
            m->color = white;
            RpMaterialSetTexture(m, (RwTexture *)tex);
        } else
            mats[i] = 0;
    }
    void* geoms[10];
    Func_5be000(geoms, (unsigned*)local.field_0, normal, fat, muscle);
    RpAtomic* atomic = (RpAtomic*)GetFirstAtomic(clump);
    RpSkin* skin = RpSkinGeometryGetSkin(atomic->geometry);
    RpHAnimHierarchy* hier = RpSkinAtomicGetHAnimHierarchy((const RpAtomic *)atomic);
    RpGeometry* geom;
    RwMatrixWeights* weights;
    RwUInt32* indices;
    Func_5bf2c0(hier, &geom, &weights, &indices, 10, geoms, mats);
    int numVerts = geom->numVertices;
    int a1 = RpSkinGetNumBones(skin);
    RpSkinGeometrySetSkin(geom, RpSkinCreate(numVerts, a1, weights, indices, const_cast<RwMatrix*>(RpSkinGetSkinToBoneMatrices(skin))));
    operator delete(weights);
    operator delete(indices);
    RpHAnimHierarchy* newHier = RpHAnimHierarchyCreateFromHierarchy(hier, (RpHAnimHierarchyFlag)hier->flags, hier->currentAnim->field_20);
    RwFrame* frame = RwFrameCreate();
    RpHAnimFrameSetHierarchy(frame, newHier);
    RpAtomic* newAtomic = RpAtomicCreate();
    RpAtomicSetGeometry(newAtomic, geom, 0);
    RpSkinAtomicSetHAnimHierarchy(newAtomic, newHier);
    RpAtomicSetFrame(newAtomic, frame);
    RpSkinAtomicSetType(newAtomic, rpSKINTYPEGENERIC);
    void* root = RwFrameCreate();
    RwFrameAddChild((RwFrame *)root, frame);
    RpClump* newClump = RpClumpCreate();
    newClump->object.parent = (RwFrame*)root;
    RpClumpAddAtomic(newClump, newAtomic);
    RpGeometryDestroy(geom);
    geom->flags |= 2;
    RwTexDictionarySetCurrent((RwTexDictionary *)txd);
    for (int i = 0; i < 10; i++) {
        if (geoms[i])
            RpGeometryDestroy((RpGeometry *)geoms[i]);
        if (mats[i])
            RpMaterialDestroy(mats[i]);
    }
    return newClump;
}

// 0x5bb710
bool CClothes::HasVisibleTattoo() {
  // Nine tattoo texture keys.
    // Nine separate tests, not a loop (a single || expression gives another tail).
    if (field_0[14]) return true;
    if (field_0[15]) return true;
    if (field_0[16]) return true;
    if (field_0[17]) return true;
    if (field_0[18]) return true;
    if (field_0[19]) return true;
    if (field_0[20]) return true;
    if (field_0[21]) return true;
    if (field_0[22]) return true;
    return false;
}

// 0x5bcfb0
void Func_5bcfb0(float* param_1, unsigned char* param_2, float param_3, unsigned int param_4) {
    int iVar1;

    if (param_3 == 0.0) {
        return;
    }
    iVar1 = 0;
    do {
        if (param_1[iVar1] == 0.0) {
            param_2[iVar1] = (unsigned char)param_4;
            param_1[iVar1 + 1] = 0;
            param_1[iVar1] = param_3 + param_1[iVar1];
            return;
        }
    } while ((param_2[iVar1] != param_4) && (iVar1 = iVar1 + 1, iVar1 < 8));
    param_1[iVar1] = param_3 + param_1[iVar1];
    return;
}

// 0x5beae0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
unsigned int Func_5beae0(unsigned char* param_1) {
    unsigned int uVar1;

    if (param_1[3] == 0) {
        return 0;
    }
    uVar1 = (unsigned int)g_c4ece4.FindNearestColour(param_1[0], param_1[1], param_1[2]);
    return uVar1;
}
