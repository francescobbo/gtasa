// Boundary: unproven (objmap low confidence). Named by content: the animation aggregate (0x4d8050-0x4d9422 and
// 0x4d9430-0x4e0e80): CAnimBlendClumpData, CAnimBlendNode, CAnimBlendAssociation, CAnimBlendHierarchy, CAnimManager and
// CPad functions. Class runs here are mixed (no run above half), and splitting the block broke TU-level emission, so it stays whole.
#include "CutsceneData.h"
#include "VisibilityPlugins.h"
#include "AudioEngine.h"
#include "Pad.h"
#include "AnimBlendAssoc.h"
#include "PlayerPed.h"
#include "Directory.h"
#include "Quaternion.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "Vector.h"
#include "BaseModelInfo.h"
#include "AnimBlock.h"
#include "AnimBlendAssocGroup.h"
#include "AnimBlendHierarchy.h"
#include "AnimBlendSequence.h"
#include "NodeNamePlugin.h"
#include "AnimBlendAggregate.h"
#include "KeyFrame.h"
#include "KeyFrameTrans.h"
#include "KeyFrameCompressed.h"
#include "KeyFrameTransCompressed.h"
#include "AnimSequenceChunk.h"
#include "AnimFileChunkHeader.h"
#include "AnimManager.h"
#include "AnimBlendClumpData.h"
#include "AnimBlendNode.h"
#include "RpAtomic.h"
#include "RpHAnimHierarchy.h"
#include "AnimStaticAssoc.h"
#include "LinkList.h"
#include "DataGlobalsC.h"
#include "KeyboardState.h"
#include "MouseState.h"
#include "Common.h"
#include "AnimAssocDefinition.h"
#include "InterpFrame.h"
#include "RtAnimInterpolatorInfo.h"
#include "RtAnimAnimation.h"
#include "RootSums.h"
#include "Weapon.h"
#include "rw_api.h"
#include "StreamingInfo_407.h"
void* GetAnimHierarchyFromSkinClump(void* clump); // 0x761890 (RwHelpers.cpp)
CAnimBlendAssocGroup* gAnimAssocGroups; // 0xbc612c
#include "AnimManagerData.inc" // gAnimAssocDefinitions (0x91a640) and its tables (0x917830-0x91a640)
enum { ANIM_NAME_SIZE = 0x18 }; // an animation name in an association definition, with its terminator
// 0x4d9422-0x4e1ae0: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
int gNumAnimAssocDefinitions; // 0xbc6120 first slot to look at;
extern int gCutsceneState;                                // 0xbd6f38
void Func_5cc740();                                 // 0x5cc740
void Func_763bd0(char*, const char*);               // 0x763bd0



// ---- merged from the exe bring-up (build/exe/pending) ----
// names of the next five: RpAnimBlend plugin (checked by behaviour)
void* ClumpAnimConstruct(void* obj, RwInt32 offset, RwInt32 size);                  // 0x4e00e0
void* ClumpAnimDestruct(void* clump, RwInt32 offset, RwInt32 size);                 // 0x4e02d0
void* ClumpAnimCopy(void* dst, const void* src, RwInt32 offset, RwInt32 size);      // 0x4e0140
void RtAnimBlendKeyFrameApply(void* result, void* voidIFrame);                       // 0x4e0150 (the scheme's RtAnimKeyFrameApplyCallBack)
CInterpFrame* RpAnimBlendKeyFrameInterpolate(CInterpFrame* p0);                     // 0x4e0270 (stored as the scheme's RtAnimKeyFrameInterpolateCallBack; reads only its first argument)
int gPluginAnim; // 0xbd6f4c


// 0x4d9540-0x4d9e60 (CAnimBlendHierarchy): AnimBlendHierarchy.cpp

// Animation blocks (0x20): name +0, numAnims +0x18, group +0x1c; 0xbc6128 in use, at 0xbd4b90.
int gNumAnimBlocks; // 0xbc6128
// group descriptor whose block name is name (0x76 if none)
__declspec(noinline) int FindAnimGroup_4ddaf0(const char* block); // 0x4ddaf0
extern char gCutsceneRunning;            // 0xbd6f3d
extern char gCutAnimsLoaded;       // 0xbd6f3c
extern char gCutsceneProcessing;              // 0xbd6f3e
extern char gCutsceneWasSkipped;              // 0xbd6f40
char g_bd6f41_4df; // 0xbd6f41
extern CDirectory* gCutDir; // 0xbd62b4 the cutscene directory (ANIM\CUTS.IMG)
extern int gNumExtraCutModels;             // 0xbd6f44
extern char gCutsceneAnimNames[50][32]; // 0xbd68f8
extern char gExtraCutAnimNames[50][32]; // 0xbd62b8
int gNumUncompressedAnims; // 0xc51064
bool IsAppActive();           // 0x77a100
void Func_5bc2b0(CPed* ped);                    // 0x5bc2b0 rebuilds the player for the current stats
void RebuildClothesFromStats(CPed* ped, int model);         // 0x5bc170
void RequestModel(int id, int flags);           // 0x408b00
void LoadAllRequestedModels(bool onlyPriority); // 0x40fc00
extern CDirectory* gCutDir;                 // 0xbd62b4
void Func_5cc3e0(const char* name);             // 0x5cc3e0 starts loading the cutscene
void Func_5cac20();          // 0x5cac20
void ClearModelFlag4(int a); // 0x40a130
void Func_4dfda0();          // 0x4dfda0
char gEverythingRemoved; // 0xbd6f42
// ---- animation file loading (exe bring-up). Hierarchies (0x18 at 0xbc6130): name hash +0,
// sequences +4, count +8, compressed +0xa, +0xb, block +0xc, total time +0x10. Sequences (0xc):
// hash / bone tag +0, flags +4 (1 rotation, 2 translation, 4 compressed, 8 data not owned, 0x10 bone
// tag), frame count +6, frames +8 (0x14 / 0x20 floats: quat, time +0x10, translation; compressed
// 10 / 0x10 bytes of shorts: quat * 4096, time * 60, translation * 1024).
int gNumAnimations; // 0xbc6124
unsigned HashKeyUpper(const char* s);        // 0x54d090
// static: with external linkage 0x4e04c0 loads the clump before the plugin offset
static CAnimBlendFrameData* gFoundFrame_bd6f50; // 0xbd6f50
__declspec(noinline) void CreateClumpAnimData_4e0100(RwObject* clump);
int ConvertPedNode2BoneTag(int node);                   // 0x4dfa10
void* GetFirstAtomic(void* clump);                // 0x761690
void GetSkinBonePositions(RwObject* clump, float* out);   // 0x7621d0
__declspec(noinline) void InitClumpAnimData(RwObject* clump); // 0x4e0da0
RpAtomic* AtomicRemoveAnimFromSkin(RpAtomic* a, void* d);                                 // 0x762330
// uncompressed-animation cache (0xbd6210): used / free link lists of hierarchies
CLinkList<CAnimBlendHierarchy*> gAnimCache; // 0xbd6210
// is {non-zero, node of assoc 1, node of assoc 2, ..., 0}; each callback advances every node
// pointer by one node (0x18) so the next frame gets the next bone's nodes.
// the clump data being updated (0xbc6118, set by UpdateClumpAnim); its pedPosition (+0xc) is the
// accumulated root offset (x, y) or 0
CAnimBlendClumpData* gCurrentClumpData; // 0xbc6118
// ---- compressed-sequence variants (address order kept within this block only)
// compressed key frames: rotation shorts / 4096, time short +8 / 60, translation shorts +0xa / 1024
static const double kCompTrans_4da = 0.0009765625;       // 0x8a6288
static const double kCompRot_4da = 0.000244140625;       // 0x8a1db8
static void FrameUpdateRoot3_4dc060(CAnimBlendNode** nodes, CAnimBlendFrameData* frame);
void* GetFirstAtomic(void* clump);                                         // 0x761690
void FrameUpdateCompressedCB_4dd470(CAnimBlendFrameData* frame, void* list);        // 0x4dd470 (frames flag 0x40)
void FrameUpdateCB_4dd2a0(CAnimBlendFrameData* f, void* nodes);                     // 0x4dd2a0 (not skinned, below)
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// 0.0004f * 10.0 (230 copies).
float gGameAccelerationConst_AnimBlendAggregate1 = 0.0004f; // 0x917820
// 0x899d40 target: ??__EgGameAccelerationConstX10_AnimBlendAggregate1@@YAXXZ
float gGameAccelerationConstX10_AnimBlendAggregate1 = gGameAccelerationConst_AnimBlendAggregate1 * 10.0; // 0xbc611c
float gGameAccelerationConst_AnimBlendAggregate2 = 0.0004f; // 0x91c200
// 0x899db0 target: ??__EgGameAccelerationConstX10_AnimBlendAggregate2@@YAXXZ
float gGameAccelerationConstX10_AnimBlendAggregate2 = gGameAccelerationConst_AnimBlendAggregate2 * 10.0; // 0xbd6f48
// static initializer of the 180 animation blocks: the inline ctor clears the name and +0x12
// 0x899d90 target: ??__EgAnimBlocks@@YAXXZ
CAnimBlock gAnimBlocks[180]; // 0xbd4b90
void* RwMemoryMove(void* a0);                   // 0x778760
void StreamingRemoveModel(int id);                         // 0x408cd0
void Func_54c670(int a0);                              // 0x54c670
CVector* FindPlayerCoors(CVector* out, int player);     // 0x560ce0
void ClearArea(CVector* centre, float radius, bool a3); // 0x583470 (World.cpp)
void RemoveUnusedCollision();                                    // 0x41bbb0
extern char gProcessCutsceneOnly;                                  // 0xc100b5
void RemoveAllPedModels();                                    // 0x40be70
bool RemoveLoadedVehicle();                             // 0x40d220
void RemoveRadarSections();                                    // 0x5a1eb0
void SetModelIsDeletable(int id);                       // 0x40a060
void SetModelTxdIsDeletable(int modelId);                         // 0x40a0c0
int gNumPlayerWeapons; // 0xbd6248
int gPlayerWeapons[13]; // 0xbd6280
int gPlayerAmmo[13]; // 0xbd624c
void LoadInitialPeds();                                    // 0x40e580
void LoadInitialWeapons();                                    // 0x40a5b0
// 0x899d60 target: ??__EgAnimations@@YAXXZ
// 0x89d510 target: ??__FgAnimations@@YAXXZ
CAnimBlendHierarchy gAnimations[2500]; // 0xbc6130

// 0x4d9e60
CInterpFrame* CInterpFrame::Func_4d9e60(CInterpFrame* p0) {
    q.x = p0->q.x;
    q.y = p0->q.y;
    q.z = p0->q.z;
    q.w = p0->q.w;
    return p0;
}

// 0x4d9e80
void CInterpFrame::Func_4d9e80(float a0) {
    q.x = q.x * a0;
    q.y = q.y * a0;
    q.z = a0 * q.z;
    q.w = a0 * q.w;
}

// 0x4d9eb0
CInterpFrame* CInterpFrame::Func_4d9eb0(CInterpFrame* p0) {
    q.x = p0->q.x;
    q.y = p0->q.y;
    q.z = p0->q.z;
    q.w = p0->q.w;
    return this;
}

// 0x4d9ee0
float Func_4d9ee0(CInterpFrame* p0, CInterpFrame* p1) {
    return p0->q.y * p1->q.y + p0->q.x * p1->q.x + p0->q.z * p1->q.z + p0->q.w * p1->q.w;
}

// 0x4d9f10
void EncodeAnimQuaternion(short* out, const float* components) {
    out[0] = (short)(components[0] * 4096.0);
    out[1] = (short)(components[1] * 4096.0);
    out[2] = (short)(components[2] * 4096.0);
    out[3] = (short)(components[3] * 4096.0);
}

// 0x4d9f60
void DecodeAnimQuaternion(float* out, const short* components) {
    out[0] = components[0] * (1.0 / 4096.0);
    out[1] = components[1] * (1.0 / 4096.0);
    out[2] = components[2] * (1.0 / 4096.0);
    out[3] = components[3] * (1.0 / 4096.0);
}

// 0x4d9fb0
float Func_4d9fb0(short a0) { return a0 * 0.0009765625; }

// 0x4d9fd0
void DecodeAnimTranslationVector(CVector* out, const short* components) {
    out->x = components[0] * (1.0 / 1024.0);
    out->y = components[1] * (1.0 / 1024.0);
    out->z = components[2] * (1.0 / 1024.0);
}

// 0x4db1c0-0x4db910 (CAnimBlendSequence members, frame encoders): Animation/AnimBlendSequence.cpp

// 0x4db910
float CInterpFrame::Func_4db910() {
    return q.y * q.y + q.x * q.x + q.z * q.z + q.w * q.w;
}

// 0x4db940
CInterpFrame* CInterpFrame::Func_4db940(CInterpFrame* p0) {
    q.x = p0->q.x + q.x;
    q.y = p0->q.y + q.y;
    q.z = p0->q.z + q.z;
    q.w = p0->q.w + q.w;
    return this;
}

// 0x4db970
CInterpFrame* CInterpFrame::Func_4db970(CInterpFrame* p0) {
    q.x = q.x - p0->q.x;
    q.y = q.y - p0->q.y;
    q.z = q.z - p0->q.z;
    q.w = q.w - p0->q.w;
    return this;
}

// the default anim association callback: does nothing
// 0x4db9e0
void DefaultAnimCB(CAnimBlendAssociation*, void*) {}

// 0x4dd8b0
void CAnimBlendAssociation::Func_4dd8b0(CAnimBlendNode* a0) { nodes = (CAnimBlendNode*)(intptr_t)a0; }
// 0x4dd9a0
unsigned short CAnimBlendStaticAssociation::Func_4dd9a0(unsigned short a0) {
    flags |= a0;
    return a0;
}

// 0x4dd9b0
void CAnimBlendAssociation::Func_4dd9b0(short a0) { flags = a0; }

// 0x4dda70
CAnimBlock* CAnimManager::GetAnimationBlock(const char* name) {
    for (int i = 0; i < gNumAnimBlocks; i++)
        if (!_stricmp(gAnimBlocks[i].name, name))
            return &gAnimBlocks[i];
    return 0;
}

// anim block index by name (-1 if none)
// 0x4ddac0
int CAnimManager::GetAnimationBlockIndex(const char* name) {
    CAnimBlock* b = GetAnimationBlock(name);
    if (!b)
        return -1;
    return (int)(b - gAnimBlocks);
}

// 0x4ddaf0
int FindAnimGroup_4ddaf0(const char* block) {
    for (int i = 0; i < 0x76; i++)
        if (!_stricmp(gAnimAssocDefinitions[i].BlockName, block))
            return i;
    return 0x76;
}

// 0x4ddb70
const char* CAnimManager::GetAnimGroupName(int i) { return gAnimAssocDefinitions[i].GroupName; }

// 0x4ddb90
const char* CAnimManager::GetAnimBlockName(int a0) { return gAnimAssocDefinitions[a0].BlockName; }

// next free group descriptor, filled from a ANIMGRP.DAT header line
// 0x4ddd20
AnimAssocDefinition* NewAnimBlockDesc_4ddd20(const char* group, const char* block, int modelType, unsigned count,
                                             void* defs) {
    int i = gNumAnimAssocDefinitions;
    if (gAnimAssocDefinitions[i].GroupName[0]) {
        do {
            i++;
        } while (gAnimAssocDefinitions[i].GroupName[0]);
        gNumAnimAssocDefinitions = i;
    }
    AnimAssocDefinition& d = gAnimAssocDefinitions[i];
    strcpy(d.GroupName, group);
    strcpy(d.BlockName, block);
    d.ModelIndex = modelType;
    d.AnimDescr = (AnimDescriptor*)defs;
    d.NumAnims = count;
    d.AnimNames = new char*[count];
    char* s = (char*)operator new(count * ANIM_NAME_SIZE); // scalar operator new in the original
    for (unsigned k = 0; k < count; k++, s += ANIM_NAME_SIZE) {
        d.AnimNames[k] = s;
        d.AnimNames[k][0] = 0;
    }
    if (++gNumAnimAssocDefinitions < 0x91)
        gAnimAssocDefinitions[gNumAnimAssocDefinitions].GroupName[0] = 0;
    return &d;
}

// appends an animation name to the descriptor (first empty name slot)
// 0x4dde00
void AddAnimToGroup_4dde00(AnimAssocDefinition* d, const char* anim) {
    int i = 0;
    while (d->AnimNames[i][0])
        i++;
    strcpy(d->AnimNames[i], anim);
}

// index of the named animation block, registered if new
// 0x4ddfe0
int CAnimManager::RegisterAnimBlock(const char* name) {
    CAnimBlock* b = GetAnimationBlock(name);
    if (!b) {
        b = &gAnimBlocks[gNumAnimBlocks++];
        strncpy(b->name, name, 0x10);
        b->numAnims = 0;
        b->groupId = FindAnimGroup_4ddaf0(b->name);
    }
    return (int)(b - gAnimBlocks);
}

// one more user of anim block i (ref count, short at +0x12)
// 0x4de140
void CAnimManager::AddAnimBlockRef(int i) {
    CAnimBlock* block = &gAnimBlocks[i];
    ++block->refCnt;
}

// same body
// 0x4dfb60
bool CPad::ButtonCrossJustDown() { return NewState.ButtonCross && !OldState.ButtonCross; }

// 0x4dfba0
void Func_4dfba0() {
    gCutsceneState = 0;
    gCutsceneRunning = 0;
    gCutAnimsLoaded = 0;
    gCutsceneProcessing = 0;
    gCutsceneUseLodMultiplier = 0;
    gCutsceneWasSkipped = 0;
    g_bd6f41_4df = 0;
    gCutDir = new CDirectory(0x200);
}

// 0x4dff40
void AddCutsceneAnimNamePair(const char* first, const char* second) {
    _strlwr(strcpy(gCutsceneAnimNames[gNumExtraCutModels], first));
    _strlwr(strcpy(gExtraCutAnimNames[gNumExtraCutModels], second));
    ++gNumExtraCutModels;
}

// 0x4dfff0
void ReleaseCutsceneAnimTable() {
    delete gCutDir;
}

// adds name to the list (the next entry gets an empty name)
// 0x4dfc30
void Func_4dfc30(const char* name) {
    strcpy(g_c4fd30[gNumUncompressedAnims], name);
    gNumUncompressedAnims++;
    g_c4fd30[gNumUncompressedAnims][0] = 0;
}

// 0x4dfe90
void Func_4dfe90() {
    if (gCutsceneState) {
        Func_5cc740();
        return;
    }
}

// 0x4dfb00
bool CPad::IsCutsceneSkipKeyPressed() {
    if ((gNewKeyState.extended[18] && !gOldKeyState.extended[18]) ||
        (gNewKeyState.extended[33] && !gOldKeyState.extended[33]))
        return true;
    return false;
}

// a "skip" press this frame (pad cross, left mouse, enter / return / space keys), or the window lost focus
// 0x4dfea0
bool IsSkipPressed() {
    CPad* pad = CPad::GetPad(0);
    if (pad->NewState.ButtonCross && !pad->OldState.ButtonCross)
        goto yes;
    CPad::GetPad(0);
    if (gMouseCur.lmb && !gMouseOld.lmb)
        goto yes;
    CPad::GetPad(0);
    if (gNewKeyState.extended[18] && !gOldKeyState.extended[18])
        goto yes;
    if (gNewKeyState.extended[33] && !gOldKeyState.extended[33])
        goto yes;
    CPad::GetPad(0);
    if (gNewKeyState.standardKeys[32] && !gOldKeyState.standardKeys[32])
        goto yes;
    if (IsAppActive())
        return false;
    goto yes;
yes: // one shared "return true" exit, as in the original
    return true;
}

// the player rebuilt and loaded for the cutscene name, the cutscene directory read once
// 0x4e0010
void LoadCutscene(const char* name) {
    CPed* p = FindPlayerPed(-1);
    Func_5bc2b0(p);
    RequestModel(1, 0x1c);
    LoadAllRequestedModels(true);
    RebuildClothesFromStats(p, 1);
    if (gCutDir->count == 0)
        gCutDir->ReadDirFile("ANIM\\CUTS.IMG");
    Func_5cc3e0(name);
}

// the _overlay part, RemoveCutscenePlayer inlined, then the reload
// 0x4e0060
void DeleteCutsceneData() {
    Func_5cac20();
    ClearModelFlag4(1);
    if (gEverythingRemoved)
        Func_4dfda0();
}

// 0x4e0080
void Func_4e0080(void* frame) { GetFrameNodeName(frame); }

// 0x4e0090
char* Func_4e0090(char* a0, const char* a1) {
    Func_763bd0(a0, a1);
    return a0;
}

// 0x4e00b0
CAnimBlendClumpData* CAnimBlendClumpData::Func_4e00b0(char a0) {
    this->~CAnimBlendClumpData();
    if ((a0 & 1)) {
        operator delete(this);
    }
    return this;
}

// anim blend plugin: constructor of the clump extension (no blend data yet)
// 0x4e00e0
void* ClumpAnimConstruct(void* obj, RwInt32 offset, RwInt32) {
    *RWPLUGINOFFSET(CAnimBlendClumpData*, obj, offset) = 0;
    return obj;
}

// 0x4e0270
CInterpFrame* RpAnimBlendKeyFrameInterpolate(CInterpFrame* p0) {
    p0->q.w = 1.0f;
    p0->q.x = 0.0f;
    p0->q.y = 0.0f;
    p0->q.z = 0.0f;
    p0->pos[0] = 0.0f;
    p0->pos[1] = 0.0f;
    p0->pos[2] = 0.0f;
    return p0;
}

// Plugin 0x253f2fb and its descriptor (0x1c / 0x24 sizes).
// 0x4e0310
int RpAnimBlendPluginAttach() {
    gPluginAnim = RpClumpRegisterPlugin(sizeof(CAnimBlendClumpData*), 0x253f2fb, ClumpAnimConstruct, ClumpAnimDestruct, ClumpAnimCopy);
    if (gPluginAnim < 0)
        return 0;
    RtAnimInterpolatorInfo d;
    d.typeID = 0x253f2fb;
    d.interpKeyFrameSize = 0x1c;
    d.animKeyFrameSize = 0x24;
    d.keyFrameApplyCB = RtAnimBlendKeyFrameApply;
    d.keyFrameBlendCB = RpHAnimKeyFrameBlend;
    d.keyFrameInterpolateCB = (RtAnimKeyFrameInterpolateCallBack)RpAnimBlendKeyFrameInterpolate; // cast kept: 0x4e0270 matches with its CInterpFrame* (out) argument and return value; it reads only the output frame
    d.keyFrameAddCB = RpHAnimKeyFrameAdd;
    d.keyFrameMulRecipCB = RpHAnimKeyFrameMulRecip;
    d.keyFrameStreamReadCB = RpHAnimKeyFrameStreamRead;
    d.keyFrameStreamWriteCB = RpHAnimKeyFrameStreamWrite;
    d.keyFrameStreamGetSizeCB = RpHAnimKeyFrameStreamGetSize;
    d.customDataSize = 0;
    RtAnimRegisterInterpolationScheme(&d);
    return 1;
}

// 0x4e03c0
void CAnimBlendClumpData::Func_4e03c0(int a0) { SetNumFrames(a0); }

// 0x4e0560
void ClearFrameFlagsCB(CAnimBlendFrameData* p0, void*) { p0->flags = 0; }

// the clump's first association with any of the flags (+0x2e)
// 0x4e09a0
CAnimBlendAssociation* FirstAssocWithFlag(void* clump, int flags) {
    char* l = **RWPLUGINOFFSET(char**, clump, gPluginAnim);
    for (; l; l = *(char**)l) {
        CAnimBlendAssociation* assoc = CAnimBlendAssociation::FromLink(l);
        unsigned short v = assoc->flags;
        if (flags & v)
            return assoc;
    }
    return 0;
}

// 0x4dd8e0
void PrependAnimLink(void** head, void** link) {
    if (*head)
        ((void**)*head)[1] = link;
    link[0] = *head;
    link[1] = head;
    *head = link;
}

// 0x4e09e0
CAnimBlendAssociation* GetNextAnim(CAnimBlendAssociation* p0) {
    if (p0->link[0]) {
        return CAnimBlendAssociation::FromLink(p0->link[0]);
    }
    return 0;
}

// 0x4e0a00
CAnimBlendAssociation* NextAssocWithFlag(CAnimBlendAssociation* assoc, int flags) {
    for (char* link = (char*)assoc->link[0]; link; link = *reinterpret_cast<char**>(link)) {
        CAnimBlendAssociation* next = CAnimBlendAssociation::FromLink(link);
        if (next->flags & flags)
            return next;
    }
    return 0;
}

// unlinks the whole association list, returning its first association
// 0x4e0b10
void* Func_4e0b10(RwObject* clump) {
    char** data = *RWPLUGINOFFSET(char**, clump, gPluginAnim);
    void** l = (void**)*data;
    *data = 0;
    l[1] = 0;
    return CAnimBlendAssociation::FromLink(l);
}

// 0x4e0b40
// the atomic's geometry (+0x18, RpAtomic::geometry) goes to RenderWare (RpAtomic by that offset)
RpSkin* Func_4e0b40(RpAtomic* p0) { return RpSkinGeometryGetSkin(p0->geometry); }

// 0x4e0b60
void Func_4e0b60(void* clump) { GetAnimHierarchyFromSkinClump(clump); }

// 0x4dd8c0
void CAnimBlendHierarchy::Func_4dd8c0(int a0) { block = a0; }
// 0x4dd920
void CAnimBlendHierarchy::Func_4dd920(int a0) { block = a0; }
// 0x4dd930
void CAnimBlendHierarchy::Func_4dd930(short a0) { numSeqs = a0; }
// 0x4dd940
void CAnimBlendHierarchy::Func_4dd940(CAnimBlendSequence* a0) { seqs = a0; }
// 0x4dd950
void CAnimBlendHierarchy::Func_4dd950(char a0) { compressed = a0; }
// 0x4dd970
void CAnimBlendHierarchy::Func_4dd970(char a0) { field_b = a0; }
// 0x4dd990
void CAnimBlendHierarchy::Func_4dd990(void* a0) { field_14 = a0; }
// 0x4dd9e0
void CAnimBlock::SetName_4dd9e0(const char* n) { strncpy(name, n, 16); }
static void ReadChunk_4de(void* st, AnimFileChunkHeader* hdr, unsigned* size) {
    RwStreamRead((RwStream *)st, hdr, sizeof(AnimFileChunkHeader));
    *size = hdr->size;
    if (*size & 3)
        *size += 4 - (*size & 3);
}
// an IFP file (ANP2 / ANP3, or the old ANPK chunks) into its anim block; uncompressed names (0x20
// apart, empty-terminated) stay uncompressed when compress is set
// 0x4dea80
void LoadAnimFile(void* st, bool compress, const char* uncompressed) {
    AnimFileChunkHeader hdr;
    RwStreamRead((RwStream *)st, &hdr, sizeof(AnimFileChunkHeader));
    int next;
    if (!strncmp(hdr.tag, "ANP2", 4) || !strncmp(hdr.tag, "ANP3", 4)) {
        bool v3 = !strncmp(hdr.tag, "ANP3", 4);
        char name[0x18];
        int count;
        RwStreamRead((RwStream *)st, name, 0x18);
        RwStreamRead((RwStream *)st, &count, 4);
        // the block lookup is written out at both call sites in the original (each helper is called twice)
        CAnimBlock* b = CAnimManager::GetAnimationBlock(name);
        if (!b) {
            b = &gAnimBlocks[gNumAnimBlocks++];
            strncpy(b->name, name, 0x10);
            b->numAnims = count;
            b->firstAnimIdx = gNumAnimations;
            b->groupId = FindAnimGroup_4ddaf0(b->name);
        } else if (!b->numAnims) {
            b->numAnims = count;
            b->firstAnimIdx = gNumAnimations;
        }
        next = b->firstAnimIdx;
        b->isLoaded = 1;
        int blockIdx = (int)(b - gAnimBlocks);
        for (int a = 0; a < count; a++) {
            CAnimBlendHierarchy* h = &gAnimations[next++];
            char* data = 0;
            int nseq;
            RwStreamRead((RwStream *)st, name, 0x18);
            RwStreamRead((RwStream *)st, &nseq, 4);
            if (v3) {
                int size, comp;
                RwStreamRead((RwStream *)st, &size, 4);
                RwStreamRead((RwStream *)st, &comp, 4);
                h->compressed = comp & 1;
                data = (char*)RwMalloc(size, 0);
            }
            h->SetName(name);
            h->block = blockIdx;
            h->numSeqs = (short)nseq;
            h->field_b = 0;
            h->seqs = new CAnimBlendSequence[nseq];
            bool first = true;
            for (int i = 0; i < nseq; i++) {
                int type, nf, tag;
                RwStreamRead((RwStream *)st, name, 0x18);
                RwStreamRead((RwStream *)st, &type, 4);
                RwStreamRead((RwStream *)st, &nf, 4);
                RwStreamRead((RwStream *)st, &tag, 4);
                CAnimBlendSequence* s = &h->seqs[i];
                s->SetName(name);
                s->SetBoneTag(tag);
                if (first) {
                    first = false;
                    h->compressed = !(type == 1 || type == 2);
                }
                int size = 0;
                switch (type) {
                    case 1:
                        s->SetNumFrames(nf, false, false, data);
                        size = nf * 0x14;
                        break;
                    case 2:
                        s->SetNumFrames(nf, true, false, data);
                        size = nf << 5;
                        break;
                    case 3:
                        s->SetNumFrames(nf, false, true, data);
                        size = nf * 10;
                        break;
                    case 4:
                        s->SetNumFrames(nf, true, true, data);
                        size = nf << 4;
                        break;
                }
                if (size)
                    RwStreamRead((RwStream *)st, s->frames, size);
                if (v3) {
                    data += size;
                    s->flags |= 8;
                }
            }
            if (!h->compressed) {
                h->RemoveQuaternionFlips();
                h->CalcTotalTime();
            }
        }
    } else {
        unsigned size;
        char buf[0x1d0];
        ReadChunk_4de(st, &hdr, &size); // INFO
        RwStreamRead((RwStream *)st, buf, size);
        CAnimBlock* b = CAnimManager::GetAnimationBlock(buf + 4);
        if (!b) {
            b = &gAnimBlocks[gNumAnimBlocks++];
            strncpy(b->name, buf + 4, 0x10);
            b->numAnims = *(int*)buf;
            b->firstAnimIdx = gNumAnimations;
            b->groupId = FindAnimGroup_4ddaf0(b->name);
        } else if (!b->numAnims) {
            b->numAnims = *(int*)buf;
            b->firstAnimIdx = gNumAnimations;
        }
        next = b->firstAnimIdx;
        b->isLoaded = 1;
        int blockIdx = (int)(b - gAnimBlocks);
        int count = b->numAnims;
        for (int a = 0; a < count; a++) {
            ReadChunk_4de(st, &hdr, &size); // NAME
            RwStreamRead((RwStream *)st, buf, size);
            CAnimBlendHierarchy* h = &gAnimations[next++];
            h->SetName(buf);
            h->block = blockIdx;
            bool comp = compress;
            if (uncompressed)
                for (int k = 0; uncompressed[k * 0x20]; k++)
                    if (HashKeyUpper(uncompressed + k * 0x20) == h->hash)
                        comp = false;
            h->compressed = comp;
            h->field_b = 0;
            AnimFileChunkHeader dgan;
            unsigned dsize;
            ReadChunk_4de(st, &dgan, &dsize); // DGAN
            ReadChunk_4de(st, &hdr, &size);   // INFO
            RwStreamRead((RwStream *)st, buf, size);
            int nseq = *(int*)buf;
            h->numSeqs = (short)nseq;
            h->seqs = new CAnimBlendSequence[nseq];
            for (int i = 0; i < nseq; i++) {
                ReadChunk_4de(st, &hdr, &size); // CPAN
                ReadChunk_4de(st, &hdr, &size); // ANIM
                RwStreamRead((RwStream *)st, buf, size);
                CAnimBlendSequence* s = &h->seqs[i];
                s->SetName(buf);
                if (size == 0x2c)
                    s->SetBoneTag(((AnimSequenceChunk*)buf)->boneTag);
                int nf = ((AnimSequenceChunk*)buf)->numFrames;
                if (!nf)
                    continue;
                bool scale = false, trans = false;
                RwStreamRead((RwStream *)st, &hdr, sizeof(AnimFileChunkHeader));
                if (!strncmp(hdr.tag, "KRTS", 4)) {
                    scale = true;
                    s->SetNumFrames(nf, true, comp, 0);
                } else if (!strncmp(hdr.tag, "KRT0", 4)) {
                    trans = true;
                    s->SetNumFrames(nf, true, comp, 0);
                } else if (!strncmp(hdr.tag, "KR00", 4))
                    s->SetNumFrames(nf, false, comp, 0);
                bool hasT = (s->flags >> 1 & 1) != 0;
                for (int f = 0; f < s->numFrames; f++) {
                    float v[11];
                    float q[4], t[3] = {0, 0, 0}, time;
                    if (scale) {
                        RwStreamRead((RwStream *)st, v, 0x2c);
                        t[0] = v[4];
                        t[1] = v[5];
                        t[2] = v[6];
                        time = v[10];
                    } else if (trans) {
                        RwStreamRead((RwStream *)st, v, 0x20);
                        t[0] = v[4];
                        t[1] = v[5];
                        t[2] = v[6];
                        time = v[7];
                    } else {
                        RwStreamRead((RwStream *)st, v, 0x14);
                        time = v[4];
                    }
                    q[0] = -v[0];
                    q[1] = -v[1];
                    q[2] = -v[2];
                    q[3] = v[3];
                    if (!comp) {
                        char* fo = s->frames + f * (hasT ? 0x20 : 0x14);
                        KeyFrameTrans* o = (KeyFrameTrans*)fo;
                        o->rot.x = q[0];
                        o->rot.y = q[1];
                        o->rot.z = q[2];
                        o->rot.w = q[3];
                        o->deltaTime = time;
                        if (scale || trans) {
                            o->trans.x = t[0];
                            o->trans.y = t[1];
                            o->trans.z = t[2];
                        }
                    } else {
                        char* fo = s->frames + f * (hasT ? 0x10 : 10);
                        KeyFrameTransCompressed* o = (KeyFrameTransCompressed*)fo;
                        for (int k = 0; k < 4; k++)
                            o->rot[k] = (short)(int)(q[k] * 4096.0);
                        if (scale || trans)
                            for (int k = 0; k < 3; k++)
                                o->trans[k] = (short)(int)(t[k] * 1024.0);
                        o->deltaTime = (short)(int)(time * 60.0 + 0.5);
                    }
                }
            }
            if (!comp) {
                h->RemoveQuaternionFlips();
                h->CalcTotalTime();
            }
        }
    }
    if (gNumAnimations < next)
        gNumAnimations = next;
}

// ---- clump anim data (exe bring-up), see Animation/AnimBlendAssociation.cpp for the layout (struct declared at the top of the file)
// 0x4d9430
CAnimBlendClumpData::CAnimBlendClumpData() {
    numFrames = 0;
    pedPosition = 0;
    frames = 0;
    link[0] = 0;
    link[1] = 0;
}
// 0x4d9490
void CAnimBlendClumpData::SetNumFrames(int n) {
    if (frames)
        RwFreeAlign(frames);
    frames = (CAnimBlendFrameData*)RwMallocAlign(((n * sizeof(CAnimBlendFrameData) - 1u >> 6) + 1) * 0x40, 0x40, 0);
    numFrames = n;
}
// 0x4d94e0
void CAnimBlendClumpData::ForAllFrames(void (*cb)(CAnimBlendFrameData*, void*), void* data) {
    for (int i = 0; i < numFrames; i++)
        cb(&frames[i], data);
}
// bone tag of a ped node (1..18), -1 otherwise
// 0x4dfa10 target: ?ConvertPedNode2BoneTag@@YAHH@Z
__declspec(noinline) int ConvertPedNode2BoneTag(int node) {
    int tag = -1;
    switch (node) {
        case 1: tag = 3; break;
        case 2: tag = 5; break;
        case 3: tag = 32; break;
        case 4: tag = 22; break;
        case 5: tag = 34; break;
        case 6: tag = 24; break;
        case 7: tag = 41; break;
        case 8: tag = 51; break;
        case 9: tag = 43; break;
        case 10: tag = 53; break;
        case 12: tag = 42; break;
        case 11: tag = 52; break;
        case 13: tag = 33; break;
        case 14: tag = 23; break;
        case 15: tag = 31; break;
        case 16: tag = 21; break;
        case 17: tag = 4; break;
        case 18: tag = 8; break;
    }
    return tag;
}

// 0x4dfaf0
char CAnimBlendClumpData::Func_4dfaf0() { return numFrames == 0 ? 1 : 0; }

// the anim name of a bone id (0 if none)
// 0x4df7a0
const char* GetBoneName_4df7a0(int id) {
    switch (id) {
        case 5: return "Head";
        case 4: return "Neck";
        case 3: return "Spine1";
        case 2: return "Spine";
        case 1: return "Pelvis";
        case 0: return "Root";
        case 6: return "L Brow";
        case 7: return "R Brow";
        case 8: return "Jaw";
        case 0x15: return "Bip01 R Clavicle";
        case 0x16: return "R UpperArm";
        case 0x17: return "R Forearm";
        case 0x18: return "R Hand";
        case 0x19: return "R Fingers";
        case 0x1a: return "R Finger01";
        case 0x1f: return "Bip01 L Clavicle";
        case 0x20: return "L UpperArm";
        case 0x21: return "L Forearm";
        case 0x22: return "L Hand";
        case 0x23: return "L Fingers";
        case 0x24: return "L Finger01";
        case 0x29: return "L Thigh";
        case 0x2a: return "L Calf";
        case 0x2b: return "L Foot";
        case 0x2c: return "L Toe";
        case 0x33: return "R Thigh";
        case 0x34: return "R Calf";
        case 0x35: return "R Foot";
        case 0x36: return "R Toe";
        case 0xc9: return "Belly";
        case 0x12d: return "R Breast";
        case 0x12e: return "L Breast";
    }
    return 0;
}
// the anim of a block by name
// 0x4de4f0 target: ?GetAnimation@CAnimManager@@SAPAVCAnimBlendHierarchy@@PBDPAVCAnimBlock@@@Z
CAnimBlendHierarchy* CAnimManager::GetAnimation(const char* name, CAnimBlock* b) {
    unsigned h = HashKeyUpper(name);
    CAnimBlendHierarchy* a = &gAnimations[b->firstAnimIdx];
    for (int i = 0; i < b->numAnims; i++, a++)
        if (a->hash == h)
            return a;
    return 0;
}
// 0x4e0100
void CreateClumpAnimData_4e0100(RwObject* clump) {
    *RWPLUGINOFFSET(CAnimBlendClumpData*, clump, gPluginAnim) = new CAnimBlendClumpData();
}
// 0x4e03d0
void FindByBoneNameText(CAnimBlendFrameData* frame, void* name) {
    const char* boneName = GetBoneName_4df7a0(frame->nodeId);
    if (boneName && _stricmp((const char*)name, boneName) == 0)
        gFoundFrame_bd6f50 = frame;
}

// 0x4e0410
void FindByFrameNameText(CAnimBlendFrameData* frame, void* name) {
    if (_stricmp((const char*)name, GetFrameNodeName(frame->frame)) == 0)
        gFoundFrame_bd6f50 = frame;
}

// frame finders (result in 0xbd6f50): skinned by bone name hash, by frame name hash, by bone id
// 0x4e0440
void FindByBoneNameCB_4e0440(CAnimBlendFrameData* f, void* key) {
    const char* n = GetBoneName_4df7a0(f->nodeId);
    if (n && HashKeyUpper(n) == (uintptr_t)key)
        gFoundFrame_bd6f50 = f;
}
// 0x4e0470
void FindByFrameNameCB_4e0470(CAnimBlendFrameData* f, void* key) {
    if (HashKeyUpper(GetFrameNodeName(f->frame)) == (uintptr_t)key)
        gFoundFrame_bd6f50 = f;
}
// 0x4e04a0
void FindByBoneIdCB_4e04a0(CAnimBlendFrameData* f, void* id) {
    if ((intptr_t)id == f->nodeId)
        gFoundFrame_bd6f50 = f;
}
// 0x4e04c0
CAnimBlendFrameData* FindFrameFromBoneId(RwObject* clump, int bone) {
    CAnimBlendClumpData* d = *RWPLUGINOFFSET(CAnimBlendClumpData*, clump, gPluginAnim);
    gFoundFrame_bd6f50 = 0;
    d->ForAllFrames(FindByBoneIdCB_4e04a0, (void*)(intptr_t)bone);
    return gFoundFrame_bd6f50;
}
// ForAllFrames callback: frames[node id of the frame] = f
// 0x4e04f0
void StoreFrameByNodeIdCB_4e04f0(CAnimBlendFrameData* f, void* out) {
    ((CAnimBlendFrameData**)out)[GetFrameHierarchyId((RwFrame*)f->frame)] = f;
}
// skinned clump: out[1..18] = the anim frame of each ped node's bone (the original takes the clump in eax)
// 0x4e0510
static void StoreSkinnedFrames_4e0510(RwObject* clump, CAnimBlendFrameData** out) {
    CAnimBlendClumpData* d = *RWPLUGINOFFSET(CAnimBlendClumpData*, clump, gPluginAnim);
    void* h = GetAnimHierarchyFromSkinClump(clump);
    for (int i = 1; i < 19; i++)
        out[i] = &d->frames[RpHAnimIDGetIndex((RpHAnimHierarchy *)h, ConvertPedNode2BoneTag(i))];
}
// 0x4e0570
RwFrame* CountFramesCB_4e0570(RwFrame* frame, void* count) {
    (*(int*)count)++;
    RwFrameForAllChildren(frame, CountFramesCB_4e0570, count);
    return frame;
}
// 0x4e0590
void InitFrameCB_4e0590(CAnimBlendFrameData* f, void*) {
    RwFrame* fr = (RwFrame*)f->frame;
    f->flags = 0;
    *(CVector*)f->pos = *(CVector*)&fr->modelling.pos;
    f->nodeId = -1;
}
// 0x4e05c0
RwFrame* FillFramesCB_4e05c0(RwFrame* frame, void* cursor) {
    CAnimBlendFrameData*& c = *(CAnimBlendFrameData**)cursor;
    c->frame = frame;
    c++;
    RwFrameForAllChildren(frame, FillFramesCB_4e05c0, cursor);
    return frame;
}
// 0x4e0b70
CAnimBlendFrameData* FindFrameFromName(RwObject* clump, const char* name) {
    CAnimBlendClumpData* data = *RWPLUGINOFFSET(CAnimBlendClumpData*, clump, gPluginAnim);
    gFoundFrame_bd6f50 = 0;
    RpAtomic* atomic = (RpAtomic*)GetFirstAtomic(clump);
    bool skinned = atomic ? RpSkinGeometryGetSkin(atomic->geometry) != 0 : false;
    if (skinned) {
        data->ForAllFrames(FindByBoneNameText, (void*)name);
        return gFoundFrame_bd6f50;
    }
    data->ForAllFrames(FindByFrameNameText, (void*)name);
    return gFoundFrame_bd6f50;
}

// 0x4e0be0
CAnimBlendFrameData* FindFrameFromNameKey(RwObject* clump, unsigned key) {
    CAnimBlendClumpData* d = *RWPLUGINOFFSET(CAnimBlendClumpData*, clump, gPluginAnim);
    gFoundFrame_bd6f50 = 0;
    RpAtomic* a = (RpAtomic*)GetFirstAtomic(clump);
    bool skinned = a ? RpSkinGeometryGetSkin(a->geometry) != 0 : false;
    if (skinned) {
        d->ForAllFrames(FindByBoneNameCB_4e0440, (void*)(uintptr_t)key);
        return gFoundFrame_bd6f50;
    }
    d->ForAllFrames(FindByFrameNameCB_4e0470, (void*)(uintptr_t)key);
    return gFoundFrame_bd6f50;
}
static inline bool IsSkinned_4e0(RwObject* clump) {
    RpAtomic* a = (RpAtomic*)GetFirstAtomic(clump);
    if (!a)
        return false;
    return RpSkinGeometryGetSkin(a->geometry) != 0;
}
// the ped's node frames (out[1..18]) by bone for a skinned clump, else by frame node id
// 0x4e0c50
void GetPedNodeFrames(RwObject* clump, CAnimBlendFrameData** out) {
    CAnimBlendClumpData* d = *RWPLUGINOFFSET(CAnimBlendClumpData*, clump, gPluginAnim);
    if (IsSkinned_4e0(clump)) {
        StoreSkinnedFrames_4e0510(clump, out);
        return;
    }
    d->ForAllFrames(StoreFrameByNodeIdCB_4e04f0, out);
}
// skinned clump: one frame per bone (key frame of the hierarchy, node id, bind position)
// (the original takes the clump in eax; static here: its only caller is in this file)
// 0x4e0cb0
static void InitSkinnedClumpAnim_4e0cb0(RwObject* clump) {
    CreateClumpAnimData_4e0100(clump);
    CAnimBlendClumpData* d = *RWPLUGINOFFSET(CAnimBlendClumpData*, clump, gPluginAnim);
    int n = RpSkinGetNumBones(RpSkinGeometryGetSkin(((RpAtomic*)GetFirstAtomic(clump))->geometry));
    d->SetNumFrames(n);
    RpHAnimHierarchy* h = (RpHAnimHierarchy*)GetAnimHierarchyFromSkinClump(clump);
    float pos[64 * 3] = {0.0f};
    GetSkinBonePositions(clump, pos);
    float* src = pos;
    CAnimBlendFrameData* f = d->frames;
    int node = 0;
    for (int i = 0; i < n; i++) {
        int id = h->pNodeInfo[node].nodeID;
        node++;
        RtAnimInterpolator* interp = h->currentAnim;
        f->frame = interp->interpKeyFrames + interp->maxInterpKeyFrameSize * i;
        f->nodeId = id;
        f->pos[0] = src[0];
        f->pos[1] = src[1];
        f->pos[2] = src[2];
        src += 3;
        f++;
    }
    d->ForAllFrames(ClearFrameFlagsCB, 0);
    d->frames->flags |= 8;
}
// plain clump: one frame per RW frame below the clump's
// (the original takes the clump in eax)
// 0x4e05f0
static void InitClumpAnim_4e05f0(RwObject* clump) {
    CAnimBlendFrameData* c;
    int n = 0;
    CreateClumpAnimData_4e0100(clump);
    CAnimBlendClumpData* d = *RWPLUGINOFFSET(CAnimBlendClumpData*, clump, gPluginAnim);
    RwFrame* root = ((RpClump*)clump)->object.parent;
    RwFrameForAllChildren(root, CountFramesCB_4e0570, &n);
    d->SetNumFrames(n);
    c = d->frames;
    RwFrameForAllChildren(root, FillFramesCB_4e05c0, &c);
    d->ForAllFrames(InitFrameCB_4e0590, 0);
    d->frames->flags |= 8;
}
// 0x4e0da0
void InitClumpAnimData(RwObject* clump) {
    if (IsSkinned_4e0(clump)) {
        InitSkinnedClumpAnim_4e0cb0(clump);
        return;
    }
    InitClumpAnim_4e05f0(clump);
}
// clump association list walks: links at assoc +4, blend amount +0x18, flags +0x2e (0x10 partial)
// the two non-partial associations with the highest blend (second and its blend optional)
// 0x4e0820
CAnimBlendAssociation* RpAnimBlendClumpGetMainAssociation(RwObject* clump, CAnimBlendAssociation** second, float* blend) {
    float best = 0.0f, next = 0.0f;
    CAnimBlendAssociation* main = 0;
    CAnimBlendAssociation* sec = 0;
    CAnimBlendClumpData* d = *RWPLUGINOFFSET(CAnimBlendClumpData*, clump, gPluginAnim);
    void** l = d->link;
    // no named association local: the link-to-association conversion is repeated at each use
    while ((l = (void**)*l) != 0) {
        unsigned short f = CAnimBlendAssociation::FromLink(l)->flags;
        unsigned char b = f >> 4;
        if (!(b & 1)) {
            if (CAnimBlendAssociation::FromLink(l)->blendAmount > best) {
                sec = main;
                next = best;
                main = CAnimBlendAssociation::FromLink(l);
                best = CAnimBlendAssociation::FromLink(l)->blendAmount;
            } else if (CAnimBlendAssociation::FromLink(l)->blendAmount > next) {
                sec = CAnimBlendAssociation::FromLink(l);
                next = CAnimBlendAssociation::FromLink(l)->blendAmount;
            }
        }
    }
    if (second)
        *second = sec;
    if (blend)
        *blend = next;
    return main;
}
// the partial association with the highest blend
// 0x4e08b0
CAnimBlendAssociation* RpAnimBlendClumpGetMainPartialAssociation(RwObject* clump) {
    float best = 0.0f;
    CAnimBlendAssociation* main = 0;
    CAnimBlendClumpData* d = *RWPLUGINOFFSET(CAnimBlendClumpData*, clump, gPluginAnim);
    void** l = d->link;
    while ((l = (void**)*l) != 0) {
        unsigned short f = CAnimBlendAssociation::FromLink(l)->flags;
        unsigned char b = f >> 4;
        if ((b & 1) && CAnimBlendAssociation::FromLink(l)->blendAmount > best) {
            main = CAnimBlendAssociation::FromLink(l);
            best = CAnimBlendAssociation::FromLink(l)->blendAmount;
        }
    }
    return main;
}
// deletes the clump's associations and gives it the list headed by assoc (its link at +4)
// 0x4e0e10
void RpAnimBlendClumpGiveAssociations(RwObject* clump, void* assoc) {
    char** head = *RWPLUGINOFFSET(char**, clump, gPluginAnim);
    char* l = *head;
    if (l) {
        char* next;
        do {
            CAnimBlendAssociation* a = CAnimBlendAssociation::FromLink(l);
            next = *(char**)l;
            if (a)
                delete a;
            l = next;
        } while (l);
    }
    *head = (char*)((CAnimBlendAssociation*)assoc)->link;
    ((CAnimBlendAssociation*)assoc)->link[1] = head;
}

// association groups of every loaded block still without associations, made against a model
// instance of the group's model (if any)
// 0x4dde40
void CreateAnimAssocGroups() {
    for (int g = 0; g < gNumAnimAssocDefinitions; g++) {
        AnimAssocDefinition& d = gAnimAssocDefinitions[g];
        for (int b = 0; b < gNumAnimBlocks; b++) {
            if (_stricmp(gAnimBlocks[b].name, d.BlockName))
                continue;
            if (gAnimBlocks[b].isLoaded &&!gAnimAssocGroups[g].assocs) {
                RwObject* clump = 0;
                if (d.ModelIndex != -1) {
                    clump = gModelInfos[d.ModelIndex]->CreateInstance();
                    InitClumpAnimData(clump);
                }
                CAnimBlendAssocGroup& ag = gAnimAssocGroups[g];
                ag.groupId = g;
                AnimDescriptor* descs = d.AnimDescr;
                ag.idOffset = descs[0].AnimId;
                ag.CreateAssociations(d.BlockName, clump, d.AnimNames, d.NumAnims);
                for (unsigned k = 0; k < (unsigned)ag.numAssocs; k++)
                    ag.GetAnimation(descs[k].AnimId)->flags |= (unsigned short)descs[k].Flags;
                if (clump) {
                    RpAtomic* a = (RpAtomic*)GetFirstAtomic(clump);
                    if (a && RpSkinGeometryGetSkin(a->geometry))
                        RpClumpForAllAtomics((RpClump *)clump, AtomicRemoveAnimFromSkin, 0);
                    RpClumpDestroy((RpClump *)clump);
                }
            }
            break;
        }
    }
}
// 0x4df660
void LoadAnimFileByName(const char* path) {
    char name[260];
    sprintf(name, "%s", path);
    SetLastError(0);
    void* stream = RwStreamOpen((RwStreamType)2, (RwStreamAccessType)1, name);
    LoadAnimFile(stream, true, 0);
    RwStreamClose((RwStream *)stream, 0);
}

// ANIM\PED.IFP, then one association group per anim group
// 0x4df6c0
void LoadAnimFiles() {
    char name[260];
    sprintf(name, "%s", "ANIM\\PED.IFP");
    SetLastError(0);
    void* s = RwStreamOpen((RwStreamType)2, (RwStreamAccessType)1, name);
    LoadAnimFile(s, true, 0);
    RwStreamClose((RwStream *)s, 0);
    int n = gNumAnimAssocDefinitions;
    gAnimAssocGroups = new CAnimBlendAssocGroup[n];
    CreateAnimAssocGroups();
}

// the anim of a block by name hash
// 0x4ddb30 target: ?GetAnimation@CAnimManager@@SAPAVCAnimBlendHierarchy@@IPAVCAnimBlock@@@Z
CAnimBlendHierarchy* CAnimManager::GetAnimation(unsigned hash, CAnimBlock* b) {
    CAnimBlendHierarchy* a = &gAnimations[b->firstAnimIdx];
    for (int i = 0; i < b->numAnims; i++, a++)
        if (a->hash == hash)
            return a;
    return 0;
}
// an empty RW animation (2 key frames per node) for the hierarchy
// 0x4e0290
void* CreateRtAnimation(RpHAnimHierarchy* hanim) {
    if (!hanim)
        return 0;
    int n = hanim->numNodes;
    RtAnimAnimation* a = RtAnimAnimationCreate(0x253f2fb, 0, 0, 0.0f);
    if (!a)
        return 0;
    a->numFrames = n * 2;
    return a;
}

// anim blend plugin copy: not supported (returns 0)
// 0x4e0140
void* ClumpAnimCopy(void*, const void*, RwInt32, RwInt32) { return 0; }

// ~CAnimBlendClumpData: out of its list, frames freed
// 0x4d9450
CAnimBlendClumpData::~CAnimBlendClumpData() {
    if (link[1])
        *(void**)link[1] = link[0];
    if (link[0])
        ((void**)link[0])[1] = link[1];
    link[0] = 0;
    link[1] = 0;
    if (frames)
        RwFreeAlign(frames);
}
// deletes every association playing on the clump (linked at +4 of each)
// 0x4e0de0
void RemoveAllAssociations(RwObject* clump) {
    void** link = (void**)**RWPLUGINOFFSET(void**, clump, gPluginAnim);
    while (link) {
        void** next = (void**)*link;
        CAnimBlendAssociation* a = CAnimBlendAssociation::FromLink(link);
        if (a)
            delete a;
        link = next;
    }
}
// anim blend plugin destructor
// 0x4e02d0
void* ClumpAnimDestruct(void* clump, RwInt32, RwInt32) {
    CAnimBlendClumpData* d = *RWPLUGINOFFSET(CAnimBlendClumpData*, clump, gPluginAnim);
    if (d) {
        RemoveAllAssociations((RwObject*)clump);
        d->~CAnimBlendClumpData();
        operator delete(d);
        *RWPLUGINOFFSET(void*, clump, gPluginAnim) = 0;
    }
    return clump;
}

// one user less of anim block i
// 0x4de180
void CAnimManager::RemoveAnimBlockRefWithoutDelete(int i) {
    CAnimBlock* block = &gAnimBlocks[i];
    --block->refCnt;
}

// 0x4de200 target: ?InsertAfter@?$CLinkNode@PAVCAnimBlendHierarchy@@@@QAEXPAU1@@Z
template void CLinkNode<CAnimBlendHierarchy*>::InsertAfter(CLinkNode<CAnimBlendHierarchy*>*);

// 0x4de240 target: ?Shutdown@?$CLinkList@PAVCAnimBlendHierarchy@@@@QAEXXZ
template void CLinkList<CAnimBlendHierarchy*>::Shutdown();

// 0x4de260 target: ?Insert@?$CLinkList@PAVCAnimBlendHierarchy@@@@QAEPAU?$CLinkNode@PAVCAnimBlendHierarchy@@@@ABQAVCAnimBlendHierarchy@@@Z
template CLinkNode<CAnimBlendHierarchy*>* CLinkList<CAnimBlendHierarchy*>::Insert(CAnimBlendHierarchy* const&);

// 0x4de2b0 target: ?Remove@?$CLinkList@PAVCAnimBlendHierarchy@@@@QAEXPAU?$CLinkNode@PAVCAnimBlendHierarchy@@@@@Z
template void CLinkList<CAnimBlendHierarchy*>::Remove(CLinkNode<CAnimBlendHierarchy*>*);

// makes the anim usable: compressed ones are uncompressed into the cache (the least recently used
// one is compressed again when full); cached ones move to the front
// 0x4de380
void CAnimManager::UncompressAnimation(CAnimBlendHierarchy* h) {
    if (h->field_b) {
        if (h->totalTime == 0.0f)
            h->CalcTotalTimeCompressed();
        return;
    }
    CLinkNode<CAnimBlendHierarchy*>* link = ((CLinkNode<CAnimBlendHierarchy*>*)h->field_14);
    if (!h->compressed) {
        if (link) {
            link->Remove();
            gAnimCache.usedHead.InsertAfter(link);
        }
        return;
    }
    CLinkNode<CAnimBlendHierarchy*>* l = gAnimCache.freeHead.next;
    if (l != &gAnimCache.freeTail) {
        l->data = h;
        l->Remove();
        gAnimCache.usedHead.InsertAfter(l);
        h->field_14 = (void*)l;
        h->Uncompress();
        return;
    }
    CLinkNode<CAnimBlendHierarchy*>* lru = gAnimCache.usedTail.prev;
    lru->data->RemoveUncompressedData();
    lru->Remove();
    gAnimCache.freeHead.InsertAfter(lru);
    lru->data->field_14 = (void*)(intptr_t)0;
    h->field_14 = (void*)gAnimCache.Insert(h);
    h->Uncompress();
}
// the hierarchy out of the cache (its link back to the free list)
// 0x4de4a0
void CAnimManager::RemoveFromUncompressedCache(CAnimBlendHierarchy* h) {
    CLinkNode<CAnimBlendHierarchy*>* link = ((CLinkNode<CAnimBlendHierarchy*>*)h->field_14);
    if (!link)
        return;
    link->Remove();
    gAnimCache.freeHead.InsertAfter(link);
    h->field_14 = (void*)(intptr_t)0;
}


// the last anim file's block unloaded: its anims shut down
// 0x4de060
void Func_4de060() {
    gNumAnimBlocks--;
    gNumAnimations = (&gAnimBlocks[gNumAnimBlocks])->firstAnimIdx;
    for (int i = 0; i < (&gAnimBlocks[gNumAnimBlocks])->numAnims; i++)
        gAnimations[(&gAnimBlocks[gNumAnimBlocks])->firstAnimIdx + i].Shutdown();
    gAnimBlocks[gNumAnimBlocks].isLoaded = 0;
}

// 0x4de160
void CAnimManager::RemoveAnimBlockRef(int i) {
    CAnimBlock* block = &gAnimBlocks[i];
    --block->refCnt;
}

// static association of an anim of a group
// 0x4ddbf0 target: ?GetAnimAssociation@CAnimManager@@SAPAVCAnimBlendStaticAssociation@@HPBD@Z
CAnimBlendStaticAssociation* CAnimManager::GetAnimAssociation(int group, const char* name) {
    return gAnimAssocGroups[group].GetAnimation(name);
}

// 0x4ddbd0 target: ?GetAnimAssociation@CAnimManager@@SAPAVCAnimBlendStaticAssociation@@HH@Z
CAnimBlendStaticAssociation* CAnimManager::GetAnimAssociation(int group, int id) { return gAnimAssocGroups[group].GetAnimation(id); }

// ---- animation blend nodes and associations (exe bring-up; layouts as in Animation/AnimBlendAssociation.cpp).
// Sequence (0xc): flags +4 (1 rotation, 2 translation), frame count +6, frames +8. Frames:
// uncompressed quaternion +0 (4 floats), time +0x10, 0x14 bytes (0x20 with translation);
// compressed 4 shorts (/4096), time short +8 (/60), 0xa bytes (0x10 with translation).
static inline KeyFrame* SeqFrameF(CAnimBlendSequence* s, int i) {
    if (s->flags & 2)
        return &((KeyFrameTrans*)s->frames)[i];
    return &((KeyFrame*)s->frames)[i];
}
static inline KeyFrameCompressed* SeqFrameC(CAnimBlendSequence* s, int i) {
    if ((s->flags >> 1) & 1)
        return &((KeyFrameTransCompressed*)s->frames)[i];
    return &((KeyFrameCompressed*)s->frames)[i];
}

// 0x4d9190 target: ?Init@CAnimBlendAssociation@@QAEXAAVCAnimBlendStaticAssociation@@@Z
void CAnimBlendAssociation::Init(CAnimBlendStaticAssociation& s) {
    hier = s.hier;
    numNodes = s.numNodes;
    flags = s.flags;
    animId = s.animId;
    groupId = s.groupId;
    int n = numNodes;
    nodes = (CAnimBlendNode*)RwMallocAlign(((n * sizeof(CAnimBlendNode) - 1u >> 6) + 1) * 0x40, 0x40, 0);
    for (int i = 0; i < n; i++)
        nodes[i].Init();
    for (int i = 0; i < numNodes; i++) {
        nodes[i].seq = s.nodes[i];
        nodes[i].assoc = this;
    }
}

// CAnimBlendAssociation from a static association (behavioural)
// 0x4d93c0 target: ??0CAnimBlendAssociation@@QAE@AAVCAnimBlendStaticAssociation@@@Z
CAnimBlendAssociation::CAnimBlendAssociation(CAnimBlendStaticAssociation& s)
    : nodes(0), blendAmount(1.0f), blendDelta(0.0f), currentTime(0.0f), speed(1.0f), timeStep(0.0f), callback(0) {
    void** l = link; // cleared through a pointer: see 0x4d92f0 (AnimBlendAssociation.cpp)
    l[0] = 0;
    l[1] = 0;
    Init(s);
    // ReferenceAnimBlock (0x4d8c40) inlined
    unsigned short f = flags;
    unsigned char b = f >> 14;
    if (!(b & 1)) {
        CAnimManager::AddAnimBlockRef(hier->block);
        flags |= 0x4000;
    }
}

// (the original ORs an unset register into the -1 of the frame)
// 0x4da020
void CAnimBlendNode::Init() {
    assoc = 0;
    timeLeft = 0.0f;
    seq = 0;
    prevFrame = -1;
    frame = -1;
}

// slerp angle between two quaternions and 1/sin of it (0 for no angle)
// 0x4da620
void CalcSlerp_4da620(const float* q0, const float* q1, float* theta, float* invSin) {
    float c = q0[1] * q1[1] + q0[0] * q1[0] + q0[2] * q1[2] + q0[3] * q1[3];
    if (c > 1.0f)
        c = 1.0f;
    *theta = acosf(c);
    float t = *theta;
    *invSin = t != 0.0f ? 1.0f / sinf(t) : 0.0f;
}

// 0x4da6e0
void CAnimBlendNode::CalcDeltas() {
    if (!(seq->flags & 1))
        return;
    KeyFrame* a = SeqFrameF(seq, prevFrame);
    KeyFrame* b = SeqFrameF(seq, frame);
    float q0[4] = {a->rot.x, a->rot.y, a->rot.z, a->rot.w}, q1[4] = {b->rot.x, b->rot.y, b->rot.z, b->rot.w};
    CalcSlerp_4da620(q0, q1, &theta, &invSin);
}

// the key frame for time t from the start (false at the end of an unlooped anim)
// 0x4da780
bool CAnimBlendNode::FindKeyFrame(float t) {
    if (seq->numFrames < 1)
        return false;
    frame = prevFrame = 0;
    if (seq->numFrames == 1) {
        timeLeft = 0.0f;
        CalcDeltas();
        return true;
    }
    frame = 1;
    for (;;) {
        float ft = SeqFrameF(seq, frame)->deltaTime;
        if (ft >= t) {
            timeLeft = ft - t;
            CalcDeltas();
            return true;
        }
        t -= ft;
        if (frame + 1 >= seq->numFrames) {
            if (!(assoc->flags & 2)) {
                CalcDeltas();
                timeLeft = 0.0f;
                return false;
            }
            frame = 0;
        }
        prevFrame = frame;
        frame = prevFrame + 1;
    }
}

// compressed frames: slerp setup, the second quaternion flipped into the same hemisphere
// 0x4da880
void CAnimBlendNode::CalcDeltasCompressed() {
    if (!(seq->flags & 1))
        return;
    KeyFrameCompressed* a = SeqFrameC(seq, prevFrame);
    KeyFrameCompressed* b = SeqFrameC(seq, frame);
    float q0[4], q1[4];
    for (int i = 0; i < 4; i++) {
        q0[i] = a->rot[i] * (float)(1.0 / 4096.0);
        q1[i] = b->rot[i] * (float)(1.0 / 4096.0);
    }
    float d = q0[1] * q1[1] + q0[0] * q1[0] + q0[2] * q1[2] + q0[3] * q1[3];
    if (d < 0.0f) {
        // unrolled in the original: four _ftol calls, one per component
        q1[0] = -q1[0];
        b->rot[0] = (short)(int)(q1[0] * 4096.0);
        q1[1] = -q1[1];
        b->rot[1] = (short)(int)(q1[1] * 4096.0);
        q1[2] = -q1[2];
        b->rot[2] = (short)(int)(q1[2] * 4096.0);
        q1[3] = -q1[3];
        b->rot[3] = (short)(int)(q1[3] * 4096.0);
    }
    CalcSlerp_4da620(q0, q1, &theta, &invSin);
}

// compressed: start at frame 1 (frame 0 for a single frame)
// 0x4dac00
bool CAnimBlendNode::SetupKeyFrameCompressed() {
    if (seq->numFrames < 1)
        return false;
    frame = 1;
    prevFrame = 0;
    if (seq->numFrames == 1) {
        timeLeft = 0.0f;
        frame = 0;
    } else {
        unsigned short fl = seq->flags;
        unsigned char b = fl >> 1;
        char* f = seq->frames;
        f += (b & 1) ? 0x10 : 0xa;
        timeLeft = (float)(((short*)f)[4] * (double)(1.0f / 60.0f));
    }
    CalcDeltasCompressed();
    return true;
}

// ---- per-frame blending of the associations' nodes (the anim plugin's frame update callbacks
// 0x4dce50 / 0x4dd070, passed to the clump's frame iterator by 0x4dd7f0). The node list passed in

static float BlendOf_4db(CAnimBlendNode* n, float weight) {
    float b = n->assoc->blendAmount;
    if (!(n->assoc->flags & 0x10))
        b *= weight;
    return b;
}

// the node's translation at the current time, times its blend (the weight scales non-partial ones)
// 0x4da100
void CAnimBlendNode::GetCurrentTranslation(float* out, float weight) {
    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = 0.0f;
    float b = assoc->blendAmount;
    unsigned char af = (unsigned char)assoc->flags;
    if (!(bool)(af >> 4 & 1))
        b *= weight;
    if (!(b > 0.0f))
        return;
    char* pa;
    if (seq->flags >> 1 & 1)
        pa = seq->frames + prevFrame * 0x20;
    else
        pa = seq->frames + prevFrame * 0x14;
    char* pc;
    if (seq->flags >> 1 & 1)
        pc = seq->frames + frame * 0x20;
    else
        pc = seq->frames + frame * 0x14;
    KeyFrameTrans* a = (KeyFrameTrans*)pa;
    KeyFrameTrans* c = (KeyFrameTrans*)pc;
    float t = 0.0f;
    if (c->deltaTime != 0.0f)
        t = (c->deltaTime - timeLeft) / c->deltaTime;
    if (!(seq->flags >> 1 & 1))
        return;
    float d5 = c->trans.x - a->trans.x;
    float d6 = c->trans.y - a->trans.y;
    float d7 = c->trans.z - a->trans.z;
    float x = d5 * t;
    float y = d6 * t;
    float z = d7 * t;
    out[0] = x + a->trans.x;
    out[1] = a->trans.y + y;
    out[2] = a->trans.z + z;
    out[0] *= b;
    out[1] *= b;
    out[2] *= b;
}

// the last key frame's translation, times the blend
// 0x4da260
void CAnimBlendNode::GetEndTranslation(float* out, float weight) {
    out[0] = out[1] = out[2] = 0.0f;
    float b = assoc->blendAmount;
    unsigned char af = (unsigned char)assoc->flags;
    if (!(bool)(af >> 4 & 1))
        b *= weight;
    if (!(b > 0.0f))
        return;
    KeyFrameTrans* f = (KeyFrameTrans*)SeqFrameF(seq, seq->numFrames - 1);
    unsigned char sf = seq->flags;
    if (!(bool)(sf >> 1 & 1))
        return;
    out[0] = f->trans.x * b;
    out[1] = f->trans.y * b;
    out[2] = f->trans.z * b;
}

// SeqFrameF with the flag read as a byte bit (the shape 0x4dac80 matches with)
static inline KeyFrame* SeqFrameB_4dac80(CAnimBlendSequence* s, int i) {
    unsigned char f = (unsigned char)(s->flags >> 1);
    if (f & 1)
        return &((KeyFrameTrans*)s->frames)[i];
    return &((KeyFrame*)s->frames)[i];
}

// steps to the next key frame(s) once the time left runs out (true when the anim looped)
// 0x4daa50
bool CAnimBlendNode::NextKeyFrame() {
    int n = seq->numFrames;
    if (n <= 1)
        return false;
    bool looped = false;
    prevFrame = frame;
    while (timeLeft <= 0.0f) {
        frame++;
        if (frame >= n) {
            unsigned char af = (unsigned char)(assoc->flags >> 1);
            if (!(af & 1)) {
                timeLeft = 0.0f;
                frame--;
                return false;
            }
            frame = 0;
            looped = true;
        }
        timeLeft += SeqFrameB_4dac80(seq, frame)->deltaTime;
    }
    prevFrame = frame - 1;
    if (prevFrame < 0)
        prevFrame += n;
    CalcDeltas();
    return looped;
}

// advances the node by the association's time step (while playing) and returns the blended
// translation and rotation; true when the anim looped
// 0x4dac80
bool CAnimBlendNode::Update(float* trans, CQuaternion* rot, float weight) {
    bool looped = false;
    trans[0] = 0.0f;
    trans[1] = 0.0f;
    trans[2] = 0.0f;
    rot->x = 0.0f;
    rot->y = 0.0f;
    rot->z = 0.0f;
    rot->w = 0.0f;
    if (assoc->flags & 1) {
        timeLeft -= assoc->timeStep;
        if (timeLeft <= 0.0f)
            looped = NextKeyFrame();
    }
    float b = assoc->blendAmount;
    unsigned char af = (unsigned char)(assoc->flags >> 4);
    if (!(af & 1))
        b *= weight;
    if (b > 0.0f) {
        KeyFrame* a = SeqFrameB_4dac80(seq, prevFrame);
        KeyFrame* c = SeqFrameB_4dac80(seq, frame);
        float t;
        if (c->deltaTime != 0.0f)
            t = (c->deltaTime - timeLeft) / c->deltaTime;
        else
            t = 0.0f;
        unsigned char sf = (unsigned char)(seq->flags >> 1);
        if (sf & 1) {
            KeyFrameTrans* ka = (KeyFrameTrans*)a;
            KeyFrameTrans* kc = (KeyFrameTrans*)c;
            *(CVector*)trans = ka->trans + (kc->trans - ka->trans) * t;
            trans[0] *= b;
            trans[1] *= b;
            trans[2] *= b;
        }
        if (seq->flags & 1) {
            CQuaternion qc = {c->rot.x, c->rot.y, c->rot.z, c->rot.w};
            CQuaternion qa = {a->rot.x, a->rot.y, a->rot.z, a->rot.w};
            rot->Slerp(&qa, &qc, theta, invSin, t);
            rot->x *= b;
            rot->y *= b;
            rot->z *= b;
            rot->w *= b;
        }
    }
    return looped;
}

__forceinline static float PartialBlend_4db(CAnimBlendNode** nodes, bool skipFlag400) {
    float sum = 0.0f;
    if (nodes[0])
        for (CAnimBlendNode** p = nodes + 1; *p; p++) {
            CAnimBlendNode* n = *p;
            if (n->seq && (n->assoc->flags & 0x10) && !(skipFlag400 && (n->assoc->flags & 0x400)))
                sum += n->assoc->blendAmount;
        }
    return sum;
}
static void AddQuat_4db(CQuaternion* acc, const CQuaternion* q) {
    if (q->x * acc->x + q->y * acc->y + q->z * acc->z + q->w * acc->w < 0.0f) {
        acc->x -= q->x;
        acc->y -= q->y;
        acc->z -= q->z;
        acc->w -= q->w;
    } else {
        acc->x += q->x;
        acc->y += q->y;
        acc->z += q->z;
        acc->w += q->w;
    }
}

// the skinned frame update with root motion: as 0x4dce50, and the x / y movement of the
// associations moving the root (flag 0x40; x only with 0x80; not with 0x2000) goes to the root
// offset 0xbc6118 +0xc instead of the frame (end positions added when an anim looped); the frame
// keeps the rest, z adjusted between -0.8 and -0.4.
// The original takes the node list in eax (static here: both callers are in this file).
// 0x4dbd20
static void FrameUpdateRoot_4dbd20(CAnimBlendNode** nodes, CAnimBlendFrameData* frame) {
    CInterpFrame* out = (CInterpFrame*)frame->frame;
    float partial = PartialBlend_4db(nodes, true);
    float startX = 0.0f, startY = 0.0f; // moving associations at the current time
    float curX = 0.0f, curY = 0.0f;     // their translation after the update
    float endX = 0.0f, endY = 0.0f;     // their end translation (looped ones)
    float tr[3] = {0.0f, 0.0f, 0.0f};
    CQuaternion acc = {0.0f, 0.0f, 0.0f, 0.0f};
    bool looped = false;
    CAnimBlendNode** p = nodes + 1;
    do {
        CAnimBlendNode* n = *p;
        if (n->seq && (n->seq->flags & 2) && !(n->assoc->flags & 0x2000) && (n->assoc->flags & 0x40)) {
            float t[3];
            n->GetCurrentTranslation(t, 1.0f - partial);
            startY += t[1];
            if (n->assoc->flags & 0x80)
                startX += t[0];
        }
    } while (*++p);
    p = nodes + 1;
    do {
        CAnimBlendNode* n = *p;
        if (n->seq) {
            float t[3];
            CQuaternion q;
            float w = 1.0f - partial;
            bool l = n->Update(t, &q, w);
            AddQuat_4db(&acc, &q);
            if ((n->seq->flags & 2) && !(n->assoc->flags & 0x2000)) {
                tr[0] += t[0];
                tr[1] += t[1];
                tr[2] += t[2];
                unsigned short fl = n->assoc->flags;
                if (fl & 0x40) {
                    curY += t[1];
                    if (fl & 0x80)
                        curX += t[0];
                    looped |= l;
                    if (l) {
                        n->GetEndTranslation(t, w);
                        endY += t[1];
                        if (n->assoc->flags & 0x80)
                            endX += t[0];
                    }
                }
            }
        }
        *p = n + 1;
    } while (*++p);
    if (!(frame->flags & 2)) {
        acc.Normalise();
        out->q = acc;
    }
    if (frame->flags & 4)
        return;
    float* d = gCurrentClumpData->pedPosition;
    d[0] = curX - startX;
    d[1] = curY - startY;
    if (looped) {
        d[0] += endX;
        d[1] += endY;
    }
    out->pos[0] = tr[0] - curX;
    out->pos[1] = tr[1] - curY;
    out->pos[2] = tr[2];
    if (!(out->pos[2] < -0.8f)) {
        if (out->pos[2] > -0.4f)
            out->pos[2] += frame->pos[2];
        else
            out->pos[2] += (float)((out->pos[2] * 2.5 + 2.0) * frame->pos[2]);
    }
    out->pos[0] += frame->pos[0];
    out->pos[1] += frame->pos[1];
}

// 0x4da100 for compressed sequences
// 0x4da320
void CAnimBlendNode::GetCurrentTranslationCompressed(float* out, float weight) {
    out[0] = out[1] = out[2] = 0.0f;
    float b = BlendOf_4db(this, weight);
    if (!(b > 0.0f))
        return;
    KeyFrameTransCompressed* a = (KeyFrameTransCompressed*)SeqFrameC(seq, prevFrame);
    KeyFrameTransCompressed* c = (KeyFrameTransCompressed*)SeqFrameC(seq, frame);
    if (!(seq->flags & 2))
        return;
    float t = 0.0f;
    if (c->deltaTime != 0) {
        float d = (float)(c->deltaTime * 0.01666666753590107);
        t = (d - timeLeft) / d;
    }
    float k = (float)kCompTrans_4da;
    float a0 = a->trans[0] * k, a1 = a->trans[1] * k, a2 = a->trans[2] * k;
    out[0] = t * (c->trans[0] * k - a0) + a0;
    out[1] = a1 + (c->trans[1] * k - a1) * t;
    out[2] = a2 + t * (c->trans[2] * k - a2);
    out[0] *= b;
    out[1] *= b;
    out[2] *= b;
}

// 0x4da260 for compressed sequences
// 0x4da500
void CAnimBlendNode::GetEndTranslationCompressed(float* out, float weight) {
    struct {
        float x, y, z;
    } zero = {0.0f, 0.0f, 0.0f};
    *(decltype(zero)*)out = zero;
    CAnimBlendAssociation* a = assoc;
    float b = a->blendAmount;
    bool partial = (bool)(a->flags >> 4 & 1);
    if (!partial)
        b *= weight;
    if (!(b > 0.0f) || !(bool)(seq->flags >> 1 & 1))
        return;
    char* pf;
    if ((bool)(seq->flags >> 1 & 1))
        pf = seq->frames + (seq->numFrames - 1) * 0x10;
    else
        pf = seq->frames + (seq->numFrames - 1) * 0xa;
    KeyFrameTransCompressed* f = (KeyFrameTransCompressed*)pf;
    float k = (float)kCompTrans_4da;
    out[0] = b * (f->trans[0] * k);
    out[1] = b * (f->trans[1] * k);
    out[2] = b * (f->trans[2] * k);
}

// SeqFrameC with the flag read as a byte bit (the shape 0x4dab10 matches with)
static inline KeyFrameCompressed* SeqFrameCB_4dab10(CAnimBlendSequence* s, int i) {
    unsigned char fl = s->flags >> 1;
    if (fl & 1)
        return &((KeyFrameTransCompressed*)s->frames)[i];
    return &((KeyFrameCompressed*)s->frames)[i];
}

// 0x4daa50 for compressed sequences
// 0x4dab10
bool CAnimBlendNode::NextKeyFrameCompressed() {
    CAnimBlendSequence* s = seq;
    int numFrames = s->numFrames;
    if (numFrames <= 1)
        return false;
    bool looped = false;
    short f = frame;
    prevFrame = f;
    while (timeLeft <= 0.0f) {
        frame = (short)(f + 1);
        f = (short)(f + 1);
        if (f >= numFrames) {
            unsigned char flag = assoc->flags >> 1;
            if (!(flag & 1)) {
                frame--;
                timeLeft = 0.0f;
                return false;
            }
            frame = 0;
            looped = true;
        }
        f = frame;
        timeLeft = (float)(SeqFrameCB_4dab10(s, f)->deltaTime * 0.01666666753590107) + timeLeft;
    }
    prevFrame = frame - 1;
    if (prevFrame < 0)
        prevFrame += numFrames;
    CalcDeltasCompressed();
    return looped;
}

// 0x4dac80 for compressed sequences
// SeqFrameC with the flag read as a byte bit (as SeqFrameB_4dac80)
static inline KeyFrameCompressed* SeqFrameCB_4dae90(CAnimBlendSequence* s, int i) {
    unsigned char f = (unsigned char)(s->flags >> 1);
    if (f & 1)
        return &((KeyFrameTransCompressed*)s->frames)[i];
    return &((KeyFrameCompressed*)s->frames)[i];
}
static inline float DecompressTime_4da(short t) { return t * 0.01666666753590107; }
static inline void DecompressTrans_4da(CVector& out, const short* in) {
    out.x = in[0] * kCompTrans_4da;
    out.y = in[1] * kCompTrans_4da;
    out.z = in[2] * kCompTrans_4da;
}
struct QuatData_4da {
    float x, y, z, w;
};
static inline void DecompressQuat_4da(QuatData_4da& out, const short* in) {
    out.x = in[0] * kCompRot_4da;
    out.y = in[1] * kCompRot_4da;
    out.z = in[2] * kCompRot_4da;
    out.w = in[3] * kCompRot_4da;
}
// 0x4dae90
bool CAnimBlendNode::UpdateCompressed(float* trans, CQuaternion* rot, float weight) {
    bool looped = false;
    *(CVector*)trans = CVector(0.0f, 0.0f, 0.0f);
    rot->x = 0.0f;
    rot->y = 0.0f;
    rot->z = 0.0f;
    rot->w = 0.0f;
    if (assoc->flags & 1) {
        timeLeft -= assoc->timeStep;
        if (timeLeft <= 0.0f)
            looped = NextKeyFrameCompressed();
    }
    float b = assoc->blendAmount;
    unsigned char af = (unsigned char)(assoc->flags >> 4);
    if (!(af & 1))
        b *= weight;
    if (b > 0.0f) {
        KeyFrameCompressed* k1 = SeqFrameCB_4dae90(seq, prevFrame);
        KeyFrameCompressed* k2 = SeqFrameCB_4dae90(seq, frame);
        float t;
        if (k2->deltaTime != 0)
            t = (DecompressTime_4da(k2->deltaTime) - timeLeft) / DecompressTime_4da(k2->deltaTime);
        else
            t = 0.0f;
        unsigned char sf = (unsigned char)(seq->flags >> 1);
        if (sf & 1) {
            CVector t1, t2;
            DecompressTrans_4da(t1, ((KeyFrameTransCompressed*)k1)->trans);
            DecompressTrans_4da(t2, ((KeyFrameTransCompressed*)k2)->trans);
            CVector& tr = *(CVector*)trans;
            tr = t1 + (t2 - t1) * t;
            tr *= b;
        }
        if (seq->flags & 1) {
            QuatData_4da d1, d2;
            DecompressQuat_4da(d1, k1->rot);
            DecompressQuat_4da(d2, k2->rot);
            CQuaternion q2 = {d2.x, d2.y, d2.z, d2.w};
            CQuaternion q1 = {d1.x, d1.y, d1.z, d1.w};
            rot->Slerp(&q1, &q2, theta, invSin, t);
            rot->x *= b;
            rot->y *= b;
            rot->z *= b;
            rot->w *= b;
        }
    }
    return looped;
}

// the root-motion frame update for compressed sequences: the moving associations' (flag 0x40)
// translation (all three axes) goes to the root offset 0xbc6118 +0xc (end positions added when
// an anim looped), the frame keeps the rest plus its own position. The original takes the node
// list in eax (static here: its callers are in this file).
// 0x4dc310
static void FrameUpdateRootCompressed_4dc310(CAnimBlendNode** nodes, CAnimBlendFrameData* frame) {
    // the original zeroes every local up front, then sums the partial blend inline (PartialBlend_4db(nodes, false))
    float partial = 0.0f;
    float start[3] = {0.0f, 0.0f, 0.0f}, cur[3] = {0.0f, 0.0f, 0.0f};
    bool looped = false;
    float end[3] = {0.0f, 0.0f, 0.0f};
    float tr[3] = {0.0f, 0.0f, 0.0f};
    CQuaternion acc = {0.0f, 0.0f, 0.0f, 0.0f};
    if (nodes[0])
        for (CAnimBlendNode** s = nodes + 1; *s; s++) {
            CAnimBlendNode* n = *s;
            if (n->seq && (n->assoc->flags & 0x10))
                partial += n->assoc->blendAmount;
        }
    CInterpFrame* out = (CInterpFrame*)frame->frame;
    float t[3];
    CQuaternion q;
    float w;
    CAnimBlendNode** p = nodes + 1;
    do {
        CAnimBlendNode* n = *p;
        if (n->seq && (n->seq->flags & 2) && (n->assoc->flags & 0x40)) {
            n->GetCurrentTranslationCompressed(t, 1.0f - partial);
            start[0] += t[0];
            start[1] += t[1];
            start[2] += t[2];
        }
    } while (*++p);
    p = nodes + 1;
    do {
        CAnimBlendNode* n = *p;
        if (n->seq) {
            w = 1.0f - partial;
            bool l = n->UpdateCompressed(t, &q, w);
            acc.x += q.x;
            acc.y += q.y;
            acc.z += q.z;
            acc.w += q.w;
            if (n->seq->flags & 2) {
                tr[0] += t[0];
                tr[1] += t[1];
                tr[2] += t[2];
                if (n->assoc->flags & 0x40) {
                    looped |= l;
                    cur[0] += t[0];
                    cur[1] += t[1];
                    cur[2] += t[2];
                    if (l) {
                        n->GetEndTranslationCompressed(t, w);
                        end[0] += t[0];
                        end[1] += t[1];
                        end[2] += t[2];
                    }
                }
            }
        }
        *p = n + 1;
    } while (*++p);
    if (!(frame->flags & 2)) {
        acc.Normalise();
        out->q = acc;
    }
    if (frame->flags & 4)
        return;
    float* d = gCurrentClumpData->pedPosition;
    d[0] = cur[0] - start[0];
    d[1] = cur[1] - start[1];
    d[2] = cur[2] - start[2];
    if (looped) {
        d[0] += end[0];
        d[1] += end[1];
        d[2] += end[2];
    }
    out->pos[0] = tr[0] - cur[0] + frame->pos[0];
    out->pos[1] = tr[1] - cur[1] + frame->pos[1];
    out->pos[2] = tr[2] - cur[2] + frame->pos[2];
}

// 0x4dce50 for compressed sequences: root frames (flag 8 while 0xbc6118 +0xc is set) go to 0x4dc310
// 0x4dd0a0
void FrameUpdateCompressedCB_4dd0a0(CAnimBlendFrameData* frame, void* list) {
    CAnimBlendNode** nodes = (CAnimBlendNode**)list;
    if ((frame->flags & 8) && gCurrentClumpData->pedPosition) {
        FrameUpdateRootCompressed_4dc310(nodes, frame);
        return;
    }
    CInterpFrame* out = (CInterpFrame*)frame->frame;
    float partial = PartialBlend_4db(nodes, false);
    float tr[3] = {0.0f, 0.0f, 0.0f};
    float transBlend = 0.0f;
    CQuaternion acc = {0.0f, 0.0f, 0.0f, 0.0f};
    CAnimBlendNode** p = nodes + 1;
    do {
        CAnimBlendNode* n = *p;
        if (n->seq) {
            float t[3];
            CQuaternion q;
            n->UpdateCompressed(t, &q, 1.0f - partial);
            if (n->seq->flags & 2) {
                tr[0] += t[0];
                tr[1] += t[1];
                tr[2] += t[2];
                transBlend += n->assoc->blendAmount;
            }
            AddQuat_4db(&acc, &q);
        }
        *p = n + 1;
    } while (*++p);
    if (!(frame->flags & 2)) {
        acc.Normalise();
        out->q = acc;
    }
    if (frame->flags & 4)
        return;
    out->pos[0] = transBlend * tr[0];
    out->pos[1] = tr[1] * transBlend;
    out->pos[2] = tr[2] * transBlend;
    float r = 1.0f - transBlend;
    out->pos[0] = frame->pos[0] * r + out->pos[0];
    out->pos[1] = frame->pos[1] * r + out->pos[1];
    out->pos[2] = r * frame->pos[2] + out->pos[2];
}

// the frame update callback (skinned clumps): frames with root motion (flag 8, while 0xbc6118 +0xc
// is set) go to 0x4dbd20 / 0x4dc060 (flag 0x10); others get the blended rotation and the
// translation blended with the frame's own position by the moving associations' total blend
// 0x4dce50
void FrameUpdateCB_4dce50(CAnimBlendFrameData* frame, void* list) {
    if ((frame->flags & 8) && gCurrentClumpData->pedPosition) {
        if (frame->flags & 0x10)
            FrameUpdateRoot3_4dc060((CAnimBlendNode**)list, frame);
        else
            FrameUpdateRoot_4dbd20((CAnimBlendNode**)list, frame);
        return;
    }
    // The local block order/sizes reproduce the original stack packer's slots: the rotation
    // union lets the final translation temporary reuse the quaternion's y/z/w slots.
    struct QuatCopy { float pad, x, y, z; };
    union QuatSlot { CQuaternion quat; QuatCopy copy; };
    CInterpFrame* out = (CInterpFrame*)frame->frame;
    CVector vec(0.0f, 0.0f, 0.0f);
    QuatSlot quat = { { 0.0f, 0.0f, 0.0f, 0.0f } };
    struct {
        CQuaternion rot;
        CVector trans;
    } temp;
    float blendWithTrans = 0.0f;
    float partialBlend = 0.0f;
    if (*(CAnimBlendNode**)list) {
        CAnimBlendNode** p = (CAnimBlendNode**)list + 1;
        do {
            CAnimBlendNode* n = *p;
            if (n->seq && ((unsigned char)(n->assoc->flags >> 4) & 1))
                partialBlend += n->assoc->blendAmount;
        } while (*++p);
    }
    CAnimBlendNode** p = (CAnimBlendNode**)list + 1;
    do {
        if ((*p)->seq) {
            (*p)->Update(&temp.trans.x, &temp.rot, 1.0f - partialBlend);
            if (((unsigned char)((*p)->seq->flags >> 1) & 1)) {
                vec += temp.trans;
                blendWithTrans += (*p)->assoc->blendAmount;
            }
            float dot = temp.rot.y * quat.quat.y + temp.rot.x * quat.quat.x + temp.rot.z * quat.quat.z + temp.rot.w * quat.quat.w;
            if (dot < 0.0f) {
                quat.quat.x -= temp.rot.x;
                quat.quat.y -= temp.rot.y;
                quat.quat.z -= temp.rot.z;
                quat.quat.w -= temp.rot.w;
            } else {
                quat.quat.x += temp.rot.x;
                quat.quat.y += temp.rot.y;
                quat.quat.z += temp.rot.z;
                quat.quat.w += temp.rot.w;
            }
        }
        ++*p;
    } while (*++p);
    if (!(frame->flags & 2)) {
        quat.quat.Normalise();
        out->q.x = quat.quat.x;
        out->q.y = quat.quat.y;
        out->q.z = quat.quat.z;
        out->q.w = quat.quat.w;
    }
    if (frame->flags & 4)
        return;
    // per-component bit copies: same schedule as the original's CVector temporary copy
    quat.copy.x = vec.x * blendWithTrans;
    memcpy(&out->pos[0], &quat.copy.x, 4);
    quat.copy.y = vec.y * blendWithTrans;
    memcpy(&out->pos[1], &quat.copy.y, 4);
    quat.copy.z = vec.z * blendWithTrans;
    memcpy(&out->pos[2], &quat.copy.z, 4);
    out->pos[0] += (1.0f - blendWithTrans) * frame->pos[0];
    out->pos[1] += (1.0f - blendWithTrans) * frame->pos[1];
    out->pos[2] += (1.0f - blendWithTrans) * frame->pos[2];
}

// the root-motion-only callback: 0x4dbd20 for frames with flag 8 while 0xbc6118 +0xc is set
// 0x4dd070
void FrameUpdateRootCB_4dd070(CAnimBlendFrameData* frame, void* list) {
    CAnimBlendNode** nodes = (CAnimBlendNode**)list;
    if ((frame->flags & 8) && gCurrentClumpData->pedPosition)
        FrameUpdateRoot_4dbd20(nodes, frame);
}

// advances the current time by the time step (+0x28) while playing (flag 1): at the end a looped
// anim (flag 2) wraps, others stop there, start blending out with flag 8 (delta -4) and fire a
// pending finish callback (type 1, then the delete callback 0x4db9e0 is set)
// 0x4dba30
bool CAnimBlendAssociation::UpdateTime(float, float) {
    if (!((unsigned char)flags & 1))
        return true;
    if (currentTime >= hier->totalTime) {
        flags &= 0xfffe;
        return true;
    }
    float t = timeStep + currentTime;
    currentTime = t;
    if (currentTime >= hier->totalTime) {
        unsigned short f = flags;
        unsigned char b1 = f >> 1;
        if (b1 & 1) {
            currentTime -= hier->totalTime;
            return true;
        }
        currentTime = hier->totalTime;
        unsigned char b3 = f >> 3;
        if (b3 & 1) {
            blendDelta = -4.0f;
            flags = f | 4;
        }
        if (callback == 1) {
            callback = 0;
            callbackFn(this, callbackData);
            SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
        }
    }
    return true;
}

// blends by delta * ts into [0, 1]; fully blended out with flag 4 the association fires its
// callback (types 1, 2) and deletes itself (false)
// 0x4dbb00
bool CAnimBlendAssociation::UpdateBlend(float ts) {
    ts = ts * blendDelta;
    ts = ts + blendAmount;
    blendAmount = ts;
    if (blendAmount <= 0.0f && blendDelta < 0.0f) {
        blendAmount = 0.0f;
        if (blendDelta < 0.0f)
            blendDelta = 0.0f;
        unsigned char removeFlag = flags >> 2;
        if (removeFlag & 1) {
            if (callback == 2 || callback == 1) {
                callbackFn(this, callbackData);
                if (callback == 2)
                    SetDeleteCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
                else
                    SetFinishCallback((void (*)(CAnimBlendAssociation*, void*))DefaultAnimCB, 0);
            }
            delete this;
            return false;
        }
    }
    if (blendAmount > 1.0f) {
        blendAmount = 1.0f;
        if (blendDelta > 0.0f)
            blendDelta = 0.0f;
    }
    return true;
}

// every node of the associations, for frames without root motion, back to the key frame of its
// association's current time (the original takes the node list in eax)
// 0x4dbbe0
static void ResetKeyFrames_4dbbe0(CAnimBlendNode** list, CAnimBlendFrameData* frames, int numFrames) {
    for (CAnimBlendNode** p = list + 1; *p; p++) {
        CAnimBlendAssociation* a = (*p)->assoc;
        for (int i = 0; i < numFrames; i++) {
            if ((frames[i].flags & 8) && gCurrentClumpData->pedPosition)
                continue;
            CAnimBlendNode* n = *p + i;
            if (n->seq)
                n->FindKeyFrame(a->currentTime);
        }
    }
}

static bool IsSkinned_4dd(RwObject* clump) {
    RpAtomic* a = (RpAtomic*)GetFirstAtomic(((void*)clump));
    if (!a)
        return false;
    return RpSkinGeometryGetSkin(a->geometry) != 0;
}
// a clump's animations for one time step: blends updated (finished ones deleted), node list built
// (up to 11 associations), the moving associations' time steps scaled to one common speed, then
// every frame updated by the callback for its kind (only root motion when off screen) and the
// times advanced
// 0x4dd630
void UpdateClumpAnim(RwObject* clump, float ts, bool onScreen) {
    float totalLength = 0.0f, totalBlend = 0.0f;
    CAnimBlendClumpData* data = *RWPLUGINOFFSET(CAnimBlendClumpData*, clump, gPluginAnim);
    gCurrentClumpData = data;
    void** link = (void**)data->link[0];
    if (!link)
        return;
    int n = 0;
    CAnimBlendNode* list[13]; // 13 pointers = 0x34: list[0] the "some association does not loop" flag
                              // (the frame is 0x44 only with 13; the callbacks index nodes from list+1)
    list[0] = 0;
    CAnimBlendNode** nodes = list + 1;
    do {
        CAnimBlendAssociation* a = CAnimBlendAssociation::FromLink(link);
        void** next = (void**)*link;
        if (a->UpdateBlend(ts) && a->hier->seqs) {
            CAnimManager::UncompressAnimation(a->hier);
            if (n < 11)
                nodes[n++] = a->GetNode(0);
            if (a->flags & 0x20) {
                totalLength += a->hier->totalTime / a->speed * a->blendAmount;
                totalBlend += a->blendAmount;
            } else
                list[0] = (CAnimBlendNode*)1;
        }
        link = next;
    } while (link);
    for (link = (void**)data->link[0]; link; link = (void**)*link) {
        CAnimBlendAssociation* a = CAnimBlendAssociation::FromLink(link);
        float s;
        if (totalLength == 0.0f) {
            if (!(a->flags & 1))
                continue;
            s = (a->flags & 0x20) ? a->hier->totalTime : a->speed;
        } else {
            if (!(a->flags & 1))
                continue;
            s = (a->flags & 0x20) ? totalBlend / totalLength * a->hier->totalTime : a->speed;
        }
        a->timeStep = s * ts;
    }
    nodes[n] = 0;
    data->frames->flags |= 0x80;
    bool resetKeys = ((char)data->frames->flags >> 5) & 1; // char: the original loads the flags with movsx (0x4dd769)
#ifdef GTA_PORT
    // An update in which no listed animation has any blend weight sets every bone to the identity rotation: the
    // skeleton's bind pose, the model lying flat. The original does this too, for one frame: the player's
    // sprint -> run change (CPlayerPed::Func_627780 removes the sprint anim with blendDelta -1000 and only sets the
    // blends of the walk and run anims on the next call). The port keeps the last pose for that update instead.
    bool anyWeight = false;
    for (int i = 0; i < n && !anyWeight; i++)
        if (nodes[i]->assoc->blendAmount > 0.0f)
            anyWeight = true;
    if (n > 0 && !anyWeight) {
        if (data->pedPosition) {
            data->pedPosition[0] = 0.0f; // no root motion in this update
            data->pedPosition[1] = 0.0f;
        }
    } else
#endif
    if (data->frames->flags & 0x40) {
        if (IsSkinned_4dd(clump))
            data->ForAllFrames(FrameUpdateCompressedCB_4dd0a0, list);
        else
            data->ForAllFrames(FrameUpdateCompressedCB_4dd470, list);
    } else if (onScreen) {
        if (resetKeys)
            ResetKeyFrames_4dbbe0(list, data->frames, data->numFrames);
        if (IsSkinned_4dd(clump))
            data->ForAllFrames(FrameUpdateCB_4dce50, list);
        else
            data->ForAllFrames(FrameUpdateCB_4dd2a0, list);
        data->frames->flags &= 0xdf;
    } else {
        data->ForAllFrames(FrameUpdateRootCB_4dd070, list);
        data->frames->flags |= 0x20;
    }
    for (link = (void**)data->link[0]; link; link = (void**)*link) {
        CAnimBlendAssociation* a = CAnimBlendAssociation::FromLink(link);
        a->UpdateTime(ts, totalLength == 0.0f ? 1.0f : totalBlend / totalLength);
    }
    RwFrameUpdateObjects(((RpClump*)clump)->object.parent);
}

// ---- root-motion variants (0x4dc060, 0x4dc5c0, 0x4dc890, 0x4dcb70; they take the node list in eax
// in the original, static here). Each has its own copy of the two-pass blend/translation sum below,
// as the original does: all three axes move the root, except in 0x4dc5c0, which moves x / y only
// (x only with assoc flag 0x80; flag 0x2000 excludes a node there), and 0x4dcb70, which sums the
// compressed key frames.


// the non-skinned frame's matrix: identity, then the rotation from the quaternion
static void SetMatrixRotation_4dc(RwMatrix* m, CQuaternion* q) {
    m->flags |= 0x20003;
    m->at.z = m->up.y = m->right.x = 1.0f;
    m->up.x = m->right.z = m->right.y = m->at.y = m->at.x = m->up.z = 0.0f;
    m->pos.z = m->pos.y = m->pos.x = 0.0f;
    q->Normalise();
    q->Get(m);
}

// 0x4dbd20 with all three axes moving the root (frames flag 0x10; partial ones flagged 0x400 not
// counted)
// 0x4dc060
static void FrameUpdateRoot3_4dc060(CAnimBlendNode** nodes, CAnimBlendFrameData* frame) {
    CInterpFrame* out = (CInterpFrame*)frame->frame;
    CRootSums s;
    float partial = PartialBlend_4db(nodes, true);
    for (int i = 0; i < 3; i++)
        s.start[i] = s.cur[i] = s.end[i] = s.tr[i] = 0.0f;
    s.acc.x = s.acc.y = s.acc.z = s.acc.w = 0.0f;
    s.looped = false;
    CAnimBlendNode** p = nodes + 1;
    do {
        CAnimBlendNode* n = *p;
        if (n->seq && (n->seq->flags & 2) && (n->assoc->flags & 0x40)) {
            float t[3];
            n->GetCurrentTranslation(t, 1.0f - partial);
            for (int i = 0; i < 3; i++)
                s.start[i] += t[i];
        }
    } while (*++p);
    p = nodes + 1;
    do {
        CAnimBlendNode* n = *p;
        if (n->seq) {
            float t[3];
            CQuaternion q;
            float w = 1.0f - partial;
            bool l = n->Update(t, &q, w);
            s.acc.x += q.x;
            s.acc.y += q.y;
            s.acc.z += q.z;
            s.acc.w += q.w;
            if (n->seq->flags & 2) {
                for (int i = 0; i < 3; i++)
                    s.tr[i] += t[i];
                if (n->assoc->flags & 0x40) {
                    s.looped |= l;
                    for (int i = 0; i < 3; i++)
                        s.cur[i] += t[i];
                    if (l) {
                        n->GetEndTranslation(t, w);
                        for (int i = 0; i < 3; i++)
                            s.end[i] += t[i];
                    }
                }
            }
        }
        *p = n + 1;
    } while (*++p);
    if (!(frame->flags & 2)) {
        s.acc.Normalise();
        out->q = s.acc;
    }
    if (frame->flags & 4)
        return;
    float* d = gCurrentClumpData->pedPosition;
    for (int i = 0; i < 3; i++) {
        d[i] = s.cur[i] - s.start[i];
        if (s.looped)
            d[i] += s.end[i];
    }
    for (int i = 0; i < 3; i++)
        out->pos[i] = s.tr[i] - s.cur[i] + frame->pos[i];
}

// the non-skinned root update (x / y): into the frame's matrix, translation without the frame's
// own position
// 0x4dc5c0
static void FrameUpdateRootMatrix_4dc5c0(CAnimBlendNode** nodes, CAnimBlendFrameData* frame) {
    RwFrame* fr = (RwFrame*)frame->frame;
    float* m = &fr->modelling.right.x;
    CRootSums s;
    float partial = PartialBlend_4db(nodes, false);
    for (int i = 0; i < 3; i++)
        s.start[i] = s.cur[i] = s.end[i] = s.tr[i] = 0.0f;
    s.acc.x = s.acc.y = s.acc.z = s.acc.w = 0.0f;
    s.looped = false;
    CAnimBlendNode** p = nodes + 1;
    do {
        CAnimBlendNode* n = *p;
        if (n->seq && (n->seq->flags & 2) && !(n->assoc->flags & 0x2000) && (n->assoc->flags & 0x40)) {
            float t[3];
            n->GetCurrentTranslation(t, 1.0f - partial);
            s.start[1] += t[1];
            if (n->assoc->flags & 0x80)
                s.start[0] += t[0];
        }
    } while (*++p);
    p = nodes + 1;
    do {
        CAnimBlendNode* n = *p;
        if (n->seq) {
            float t[3];
            CQuaternion q;
            float w = 1.0f - partial;
            bool l = n->Update(t, &q, w);
            s.acc.x += q.x;
            s.acc.y += q.y;
            s.acc.z += q.z;
            s.acc.w += q.w;
            if ((n->seq->flags & 2) && !(n->assoc->flags & 0x2000)) {
                for (int i = 0; i < 3; i++)
                    s.tr[i] += t[i];
                if (n->assoc->flags & 0x40) {
                    s.looped |= l;
                    s.cur[1] += t[1];
                    if (n->assoc->flags & 0x80)
                        s.cur[0] += t[0];
                    if (l) {
                        n->GetEndTranslation(t, w);
                        s.end[1] += t[1];
                        if (n->assoc->flags & 0x80)
                            s.end[0] += t[0];
                    }
                }
            }
        }
        *p = n + 1;
    } while (*++p);
    if (!(frame->flags & 2))
        SetMatrixRotation_4dc(&fr->modelling, &s.acc);
    if (!(frame->flags & 4)) {
        float* d = gCurrentClumpData->pedPosition;
        for (int i = 0; i < 2; i++) {
            d[i] = s.cur[i] - s.start[i];
            if (s.looped)
                d[i] += s.end[i];
        }
        m[12] = s.tr[0] - s.cur[0];
        m[13] = s.tr[1] - s.cur[1];
        m[14] = s.tr[2];
    }
    RwMatrixUpdate((RwMatrix *)m);
}

// the non-skinned root update with all three axes (frames flag 0x10)
// 0x4dc890
static void FrameUpdateRootMatrix3_4dc890(CAnimBlendNode** nodes, CAnimBlendFrameData* frame) {
    RwFrame* fr = (RwFrame*)frame->frame;
    float* m = &fr->modelling.right.x;
    CRootSums s;
    float partial = PartialBlend_4db(nodes, false);
    for (int i = 0; i < 3; i++)
        s.start[i] = s.cur[i] = s.end[i] = s.tr[i] = 0.0f;
    s.acc.x = s.acc.y = s.acc.z = s.acc.w = 0.0f;
    s.looped = false;
    CAnimBlendNode** p = nodes + 1;
    do {
        CAnimBlendNode* n = *p;
        if (n->seq && (n->seq->flags & 2) && (n->assoc->flags & 0x40)) {
            float t[3];
            n->GetCurrentTranslation(t, 1.0f - partial);
            for (int i = 0; i < 3; i++)
                s.start[i] += t[i];
        }
    } while (*++p);
    p = nodes + 1;
    do {
        CAnimBlendNode* n = *p;
        if (n->seq) {
            float t[3];
            CQuaternion q;
            float w = 1.0f - partial;
            bool l = n->Update(t, &q, w);
            s.acc.x += q.x;
            s.acc.y += q.y;
            s.acc.z += q.z;
            s.acc.w += q.w;
            if (n->seq->flags & 2) {
                for (int i = 0; i < 3; i++)
                    s.tr[i] += t[i];
                if (n->assoc->flags & 0x40) {
                    s.looped |= l;
                    for (int i = 0; i < 3; i++)
                        s.cur[i] += t[i];
                    if (l) {
                        n->GetEndTranslation(t, w);
                        for (int i = 0; i < 3; i++)
                            s.end[i] += t[i];
                    }
                }
            }
        }
        *p = n + 1;
    } while (*++p);
    if (!(frame->flags & 2))
        SetMatrixRotation_4dc(&fr->modelling, &s.acc);
    if (!(frame->flags & 4)) {
        float* d = gCurrentClumpData->pedPosition;
        for (int i = 0; i < 3; i++) {
            d[i] = s.cur[i] - s.start[i];
            if (s.looped)
                d[i] += s.end[i];
        }
        for (int i = 0; i < 3; i++)
            m[12 + i] = s.tr[i] - s.cur[i] + frame->pos[i];
    }
    RwMatrixUpdate((RwMatrix *)m);
}

// the frame update callback for non-skinned clumps: the blended rotation into the frame's matrix
// (+0x10 of the RwFrame), the translation plus the frame's own position by the rest of the moving
// associations' blend; root-motion frames (flag 8) stop at their variants 0x4dc5c0 / 0x4dc890
// 0x4dd2a0
void FrameUpdateCB_4dd2a0(CAnimBlendFrameData* frame, void* list) {
    CAnimBlendNode** nodes = (CAnimBlendNode**)list;
    if ((frame->flags & 8) && gCurrentClumpData->pedPosition) {
        if (frame->flags & 0x10)
            FrameUpdateRootMatrix3_4dc890(nodes, frame);
        else
            FrameUpdateRootMatrix_4dc5c0(nodes, frame);
        return;
    }
    RwFrame* fr = (RwFrame*)frame->frame;
    float* m = &fr->modelling.right.x;
    float partial = 0.0f;
    if (nodes[0])
        for (CAnimBlendNode** p = nodes + 1; *p; p++)
            if ((*p)->seq && ((*p)->assoc->flags & 0x10))
                partial += (*p)->assoc->blendAmount;
    float tr[3] = {0.0f, 0.0f, 0.0f};
    float transBlend = 0.0f;
    CQuaternion acc = {0.0f, 0.0f, 0.0f, 0.0f};
    for (CAnimBlendNode** p = nodes + 1; *p; p++) {
        CAnimBlendNode* n = *p;
        if (n->seq) {
            float t[3];
            CQuaternion q;
            n->Update(t, &q, 1.0f - partial);
            if (n->seq->flags & 2) {
                tr[0] += t[0];
                tr[1] += t[1];
                tr[2] += t[2];
                transBlend += n->assoc->blendAmount;
            }
            acc.x += q.x;
            acc.y += q.y;
            acc.z += q.z;
            acc.w += q.w;
        }
        *p = n + 1;
    }
    if (!(frame->flags & 2)) {
        fr->modelling.flags |= 0x20003;
        fr->modelling.at.z = fr->modelling.up.y = fr->modelling.right.x = 1.0f;
        fr->modelling.up.x = fr->modelling.right.z = fr->modelling.right.y = fr->modelling.at.y = fr->modelling.at.x = fr->modelling.up.z = 0.0f;
        fr->modelling.pos.z = fr->modelling.pos.y = fr->modelling.pos.x = 0.0f;
        acc.Normalise();
        (&acc)->Get(&fr->modelling);
    }
    if (!(frame->flags & 4)) {
        float r = 1.0f - transBlend;
        m[12] = tr[0];
        m[13] = tr[1];
        m[14] = tr[2];
        m[12] += frame->pos[0] * r;
        m[13] += frame->pos[1] * r;
        m[14] += r * frame->pos[2];
    }
    RwMatrixUpdate((RwMatrix *)m);
}

// the non-skinned root update on all three axes for compressed sequences (as 0x4dc890)
// 0x4dcb70
static void FrameUpdateRootMatrixCompressed_4dcb70(CAnimBlendNode** nodes, CAnimBlendFrameData* frame) {
    RwFrame* fr = (RwFrame*)frame->frame;
    float* m = &fr->modelling.right.x;
    CRootSums s;
    float partial = PartialBlend_4db(nodes, false);
    for (int i = 0; i < 3; i++)
        s.start[i] = s.cur[i] = s.end[i] = s.tr[i] = 0.0f;
    s.acc.x = s.acc.y = s.acc.z = s.acc.w = 0.0f;
    s.looped = false;
    CAnimBlendNode** p = nodes + 1;
    do {
        CAnimBlendNode* n = *p;
        if (n->seq && (n->seq->flags & 2) && (n->assoc->flags & 0x40)) {
            float t[3];
            n->GetCurrentTranslationCompressed(t, 1.0f - partial);
            for (int i = 0; i < 3; i++)
                s.start[i] += t[i];
        }
    } while (*++p);
    p = nodes + 1;
    do {
        CAnimBlendNode* n = *p;
        if (n->seq) {
            float t[3];
            CQuaternion q;
            float w = 1.0f - partial;
            bool l = n->UpdateCompressed(t, &q, w);
            s.acc.x += q.x;
            s.acc.y += q.y;
            s.acc.z += q.z;
            s.acc.w += q.w;
            if (n->seq->flags & 2) {
                for (int i = 0; i < 3; i++)
                    s.tr[i] += t[i];
                if (n->assoc->flags & 0x40) {
                    s.looped |= l;
                    for (int i = 0; i < 3; i++)
                        s.cur[i] += t[i];
                    if (l) {
                        n->GetEndTranslationCompressed(t, w);
                        for (int i = 0; i < 3; i++)
                            s.end[i] += t[i];
                    }
                }
            }
        }
        *p = n + 1;
    } while (*++p);
    if (!(frame->flags & 2))
        SetMatrixRotation_4dc(&fr->modelling, &s.acc);
    if (!(frame->flags & 4)) {
        float* d = gCurrentClumpData->pedPosition;
        for (int i = 0; i < 3; i++) {
            d[i] = s.cur[i] - s.start[i];
            if (s.looped)
                d[i] += s.end[i];
        }
        for (int i = 0; i < 3; i++)
            m[12 + i] = s.tr[i] - s.cur[i] + frame->pos[i];
    }
    RwMatrixUpdate((RwMatrix *)m);
}

// 0x4dd2a0 for compressed sequences (root-motion frames: 0x4dcb70)
// 0x4dd470
void FrameUpdateCompressedCB_4dd470(CAnimBlendFrameData* frame, void* list) {
    CAnimBlendNode** nodes = (CAnimBlendNode**)list;
    if ((frame->flags & 8) && gCurrentClumpData->pedPosition) {
        FrameUpdateRootMatrixCompressed_4dcb70(nodes, frame);
        return;
    }
    RwFrame* fr = (RwFrame*)frame->frame;
    float* m = &fr->modelling.right.x;
    float partial = PartialBlend_4db(nodes, false);
    float tr[3] = {0.0f, 0.0f, 0.0f};
    float transBlend = 0.0f;
    CQuaternion acc = {0.0f, 0.0f, 0.0f, 0.0f};
    for (CAnimBlendNode** p = nodes + 1; *p; p++) {
        CAnimBlendNode* n = *p;
        if (n->seq) {
            float t[3];
            CQuaternion q;
            n->UpdateCompressed(t, &q, 1.0f - partial);
            if (n->seq->flags & 2) {
                tr[0] += t[0];
                tr[1] += t[1];
                tr[2] += t[2];
                transBlend += n->assoc->blendAmount;
            }
            acc.x += q.x;
            acc.y += q.y;
            acc.z += q.z;
            acc.w += q.w;
        }
        *p = n + 1;
    }
    if (!(frame->flags & 2))
        SetMatrixRotation_4dc(&fr->modelling, &acc);
    if (!(frame->flags & 4)) {
        float r = 1.0f - transBlend;
        m[12] = frame->pos[0] * r + tr[0];
        m[13] = frame->pos[1] * r + tr[1];
        m[14] = r * frame->pos[2] + tr[2];
    }
    RwMatrixUpdate((RwMatrix *)m);
}

// 0x4ddbb0
CAnimBlendAssociation* CAnimManager::CreateAnimAssociation(int group, int id) {
    return gAnimAssocGroups[group].CopyAnimation(id);
}

// 0x4de540 target: ?AddAnimation@CAnimManager@@SAPAVCAnimBlendAssociation@@PAXPAVCAnimBlendHierarchy@@H@Z
CAnimBlendAssociation* CAnimManager::AddAnimation(void* clump_, CAnimBlendHierarchy* h, int flags) {
    RwObject* clump = (RwObject*)clump_;
    CAnimBlendAssociation* a = new CAnimBlendAssociation(clump, h);
    a->flags = flags;
    a->ReferenceAnimBlock();
    UncompressAnimation(h);
    void** list = *RWPLUGINOFFSET(void**, clump, gPluginAnim);
    CAnimBlendAssociation* sync = 0;
    if (a->flags & 0x20) {
        for (void** link = (void**)*list; link; link = (void**)*link) {
            CAnimBlendAssociation* candidate = CAnimBlendAssociation::FromLink(link);
            if (candidate->flags & 0x20) {
                sync = candidate;
                break;
            }
        }
    }
    if (sync) {
        a->SyncAnimation(sync);
        a->flags |= 1;
    } else {
        a->Start(0.0f);
    }
    void** link = a->link;
    if (*list)
        ((void**)*list)[1] = link;
    link[0] = *list;
    link[1] = list;
    *list = link;
    return a;
}

// 0x4de620 target: ?BlendAnimation@CAnimManager@@SAPAVCAnimBlendAssociation@@PAXPAVCAnimBlendHierarchy@@HM@Z
CAnimBlendAssociation* CAnimManager::BlendAnimation(void* clump_, CAnimBlendHierarchy* hier, int flags, float delta) {
    RwObject* clump = (RwObject*)clump_;
    void** list = *RWPLUGINOFFSET(void**, clump, gPluginAnim);
    bool partial = (flags & 0x10) != 0;
    bool fading = false;
    CAnimBlendAssociation* existing = 0;
    for (void** link = (void**)*list; link; link = (void**)*link) {
        CAnimBlendAssociation* a = CAnimBlendAssociation::FromLink(link);
        if (a->hier && a->hier == hier) {
            existing = a;
        } else if (((a->flags & 0x10) != 0) == partial) {
            if (!(a->blendAmount > 0.0f)) {
                a->blendDelta = -1.0f;
            } else if (-(double)delta * a->blendAmount < a->blendDelta || !partial ||
                       (a->hier->block == hier->block && a->hier->block)) {
                float nextDelta = -delta * a->blendAmount;
                a->blendDelta = nextDelta > (double)-0.05f ? -0.05f : nextDelta;
            }
            a->flags |= 4;
            fading = true;
        }
    }
    if (existing) {
        existing->blendDelta = (1.0f - existing->blendAmount) * delta;
        if (existing->hier->totalTime == existing->currentTime)
            existing->Start(0.0f);
    } else {
        existing = new CAnimBlendAssociation(clump, hier);
        existing->flags = (unsigned short)flags;
        existing->ReferenceAnimBlock();
        UncompressAnimation(hier);
        void** link = existing->link;
        if (*list)
            ((void**)*list)[1] = link;
        link[0] = *list;
        link[1] = list;
        *list = link;
        existing->Start(0.0f);
        if (!fading && !partial) {
            existing->blendAmount = 1.0f;
            return existing;
        }
        existing->blendAmount = 0.0f;
        existing->blendDelta = delta;
    }
    UncompressAnimation(existing->hier);
    return existing;
}

// a new association of the group's anim on the clump: a movement anim syncs to the clump's running
// one, else it starts at 0; linked at the head of the clump's list
// 0x4ddc10 target: ?AddAnimation@CAnimManager@@SAPAVCAnimBlendAssociation@@PAXHH@Z
CAnimBlendAssociation* CAnimManager::AddAnimation(void* clump_, int group, int id) {
    RwObject* clump = (RwObject*)clump_;
    CAnimBlendAssociation* a = gAnimAssocGroups[group].CopyAnimation(id);
    void** list = *RWPLUGINOFFSET(void**, clump, gPluginAnim);
    CAnimBlendAssociation* sync = 0;
    if ((a->flags >> 5 & 1)) {
        for (void** l = (void**)*list; l; l = (void**)*l) {
            CAnimBlendAssociation* o = CAnimBlendAssociation::FromLink(l);
            if ((o->flags >> 5 & 1)) {
                sync = o;
                break;
            }
        }
    }
    if (sync) {
        a->SyncAnimation(sync);
        a->flags |= 1;
    } else
        a->Start(0.0f);
    void** link = a->link;
    if (*list)
        ((void**)*list)[1] = link;
    link[1] = list;
    link[0] = *list;
    *list = link;
    return a;
}

// RpHAnim key frame (quaternion x y z w, then position) to a matrix (rows right +0, up +0x10,
// at +0x20, pos +0x30; flags +0xc = 3); the hierarchy update calls it
// 0x4e0150
void RtAnimBlendKeyFrameApply(void* result, void* voidIFrame) {
    float* m = (float*)result;            // the RwMatrix
    const float* f = (const float*)voidIFrame; // the key frame
    float x = f[0], y = f[1], z = f[2], w = f[3];
    // Group the products to preserve their contiguous stack layout.
    struct { float xx, yy, zz, yz, xz, xy, xw, yw, zw; } q;
    q.xx = x * x; q.yy = y * y; q.zz = z * z;
    q.yz = z * y; q.xz = z * x; q.xy = y * x;
    q.xw = x * w; q.yw = y * w; q.zw = z * w;
    m[0] = 1.0 - ((q.yy + q.zz) * 2.0);
    m[1] = (float)((q.xy + q.zw) * 2.0);
    m[2] = (float)((q.xz - q.yw) * 2.0);
    m[4] = (float)((q.xy - q.zw) * 2.0);
    m[5] = 1.0 - ((q.xx + q.zz) * 2.0);
    m[6] = (float)((q.yz + q.xw) * 2.0);
    m[8] = (float)((q.yw + q.xz) * 2.0);
    m[9] = (float)((q.yz - q.xw) * 2.0);
    m[10] = 1.0 - ((q.xx + q.yy) * 2.0);
    ((int*)m)[3] = 3;
    m[14] = m[13] = m[12] = 0.0f;
    m[12] = f[4];
    m[13] = f[5];
    m[14] = f[6];
}

// does the clump have anim blend data with frames (numFrames at +0x8)?
// 0x4e0670
int Func_4e0670(RwObject* clump) {
    if (*RWPLUGINOFFSET(CAnimBlendClumpData*, clump, gPluginAnim) &&
        (*RWPLUGINOFFSET(CAnimBlendClumpData*, clump, gPluginAnim))->numFrames)
        return true;
    return false;
}

// 0x4e06a0
CAnimBlendAssociation* PrependClumpAssociation(char* clump, CAnimBlendAssociation* assoc,
                                               unsigned short flags, float time, float blend) {
    void** head = *RWPLUGINOFFSET(void**, clump, gPluginAnim);
    void** link = assoc->link;
    if (*head)
        ((void**)*head)[1] = link;
    link[0] = *head;
    link[1] = head;
    *head = link;
    assoc->Start(time);
    assoc->blendAmount = blend;
    assoc->flags |= flags;
    return assoc;
}

// 0x4e06f0
void SetClumpBlendDelta(void* clump, int flags, float delta) {
    for (char* link = **RWPLUGINOFFSET(char**, clump, gPluginAnim); link;) {
        char* next = *(char**)link;
        CAnimBlendAssociation* assoc = CAnimBlendAssociation::FromLink(link);
        if (!flags || (flags & assoc->flags))
            assoc->blendDelta = delta;
        link = next;
    }
}

// 0x4e0730
void DeleteClumpAssociationsByFlags(RwObject* clump, int flags) {
    for (char* link = **RWPLUGINOFFSET(char**, clump, gPluginAnim); link;) {
        char* next = *(char**)link;
        CAnimBlendAssociation* assoc = CAnimBlendAssociation::FromLink(link);
        if ((!flags || (flags & assoc->flags)) && assoc)
            delete assoc;
        link = next;
    }
}

// 0x4e0780
void* GetAnimAssociation_4e0780(RwObject* clump, const char* name) {
    char** head = *RWPLUGINOFFSET(char**, clump, gPluginAnim);
    unsigned key = HashKeyUpper(name);
    for (char* link = *head; link; link = *(char**)link)
        if (CAnimBlendAssociation::FromLink(link)->hier->hash == key)
            return CAnimBlendAssociation::FromLink(link);
    return 0;
}

// the clump's association with the anim id (0 if none)
// 0x4e07c0
CAnimBlendAssociation* GetAssociation(RwObject* clump, int id) {
    for (void** l = (void**)**RWPLUGINOFFSET(void**, clump, gPluginAnim); l; l = (void**)*l)
        if (CAnimBlendAssociation::FromLink(l)->animId == id)
            return CAnimBlendAssociation::FromLink(l);
    return 0;
}

// 0x4e0a30
void PauseClumpAssociations(char* clump) {
    for (char* link = **RWPLUGINOFFSET(char**, clump, gPluginAnim); link; link = *(char**)link)
        CAnimBlendAssociation::FromLink(link)->flags &= 0xfffe;
}

// 0x4e0a60
void ResumeClumpAssociations(char* clump) {
    for (char* link = **RWPLUGINOFFSET(char**, clump, gPluginAnim); link; link = *(char**)link)
        CAnimBlendAssociation::FromLink(link)->flags |= 1;
}

// 0x4e0a90
int CountClumpAssociations(char* clump) {
    int count = 0;
    for (char* link = **RWPLUGINOFFSET(char**, clump, gPluginAnim); link; link = *(char**)link)
        ++count;
    return count;
}

// 0x4e07f0
CAnimBlendAssociation* GetAssoc(RwObject* clump, int, CAnimBlendHierarchy* hier) {
    for (void** link = (void**)**RWPLUGINOFFSET(void**, clump, gPluginAnim); link; link = (void**)*link)
        if (link[4] == hier)
            return CAnimBlendAssociation::FromLink(link);
    return 0;
}

// blends the anim in at delta: others of the same kind (partial flag 0x10, flag 0x8000) fade out
// (delta -blend*delta, at most -0.05; -1 when already out); an existing one blends back in.
// behavioural
// 0x4de870 target: ?BlendAnimation@CAnimManager@@SAPAVCAnimBlendAssociation@@PAXHHM@Z
CAnimBlendAssociation* CAnimManager::BlendAnimation(void* clump_, int group, int id, float delta) {
    RwObject* clump = (RwObject*)clump_;
    CAnimBlendStaticAssociation* s = gAnimAssocGroups[group].GetAnimation(id);
    bool isMove = (s->flags >> 5) & 1, isPartial = (s->flags >> 4) & 1, isKeep = (s->flags >> 15) & 1;
    CAnimBlendAssociation *found = 0, *moveSync = 0;
    bool fading = false;
    void** list = *RWPLUGINOFFSET(void**, clump, gPluginAnim);
    for (void** l = (void**)*list; l; l = (void**)*l) {
        CAnimBlendAssociation* a = CAnimBlendAssociation::FromLink(l);
        if (isMove && (a->flags & 0x20))
            moveSync = a;
        if (a->animId == id && a->groupId == group) {
            found = a;
            continue;
        }
        if (((a->flags >> 4) & 1) != isPartial)
            continue;
        if (((a->flags >> 15) & 1) != isKeep)
            continue;
        if (a->blendAmount > 0.0f) {
            float d = -delta * a->blendAmount;
            if (a->blendDelta > d || !isPartial)
                a->blendDelta = d < -0.05f ? d : -0.05f;
        } else
            a->blendDelta = -1.0f;
        a->flags |= 4;
        fading = true;
    }
    if (found) {
        found->blendDelta = (1.0f - found->blendAmount) * delta;
        if (found->currentTime == found->hier->totalTime)
            found->Start(0.0f);
        UncompressAnimation(found->hier);
        return found;
    }
    CAnimBlendAssociation* a = AddAnimationAndSync(clump, moveSync, group, id);
    if (!fading && !isPartial) {
        a->blendAmount = 1.0f;
        return a;
    }
    a->blendAmount = 0.0f;
    a->blendDelta = delta;
    UncompressAnimation(a->hier);
    return a;
}

// 0x4de1a0
int CAnimManager::GetNumRefsToAnimBlock(int block) {
    return gAnimBlocks[block].refCnt;
}

// 0x4de0d0
void RemoveAnimBlock(int index) {
    CAnimBlock& block = gAnimBlocks[index];
    for (int i = 0; i < gNumAnimAssocDefinitions; ++i)
        if (gAnimAssocGroups[i].block == &block)
            gAnimAssocGroups[i].DestroyAssociations();
    for (int i = 0; i < block.numAnims; ++i)
        gAnimations[block.firstAnimIdx + i].Shutdown();
    block.isLoaded = 0;
    (&block)->refCnt = 0;
}

// 0x4d8330 target: ??1CAnimBlendAssocGroup@@QAE@XZ
__declspec(noinline) CAnimBlendAssocGroup::~CAnimBlendAssocGroup() {
    if (assocs) {
        delete[] assocs;
        assocs = 0;
        numAssocs = 0;
    }
}

// ---- drafted unstarted functions ----

// 0x4da040
bool CAnimBlendNode::NextKeyFrameNoCalc() {
    short numFrames = seq->numFrames;
    if (numFrames <= 1)
        return false;
    bool looped = false;
    prevFrame = frame;
    while (timeLeft <= 0.0f) {
        frame++;
        if (frame >= numFrames) {
            if (!(assoc->flags >> 1 & 1)) {
                timeLeft = 0.0f;
                frame--;
                return false;
            }
            frame = 0;
            looped = true;
        }
        if ((bool)(seq->flags >> 1 & 1))
            timeLeft += ((KeyFrameTrans*)seq->frames)[frame].deltaTime;
        else
            timeLeft += ((KeyFrame*)seq->frames)[frame].deltaTime;
    }
    prevFrame = frame - 1;
    if (prevFrame < 0)
        prevFrame += numFrames;
    return looped;
}

// 0x4da5e0
CQuaternion* CQuaternion::Copy(const CQuaternion* src) {
    float a = src->y;
    float b = src->z;
    float c = src->w;
    x = src->x;
    y = a;
    z = b;
    w = c;
    return this;
}

// 0x4da6a0
bool CAnimBlendNode::UpdateTime() {
    if ((unsigned char)assoc->flags & 1) {
        timeLeft -= assoc->timeStep;
        if (timeLeft <= 0.0f)
            return NextKeyFrameNoCalc();
    }
    return false;
}

// 0x4db9f0
void CAnimBlendAssociation::UpdateTimeStep(float timeStep, float oneOverTotalTime) {
    // the original reads the low flag byte only (test byte [this+0x2e])
    unsigned char* lowFlags = (unsigned char*)&flags;
    if (*lowFlags & 1) {
        float timeScale;
        if (!((*lowFlags >> 5) & 1))
            timeScale = speed;
        else
            timeScale = hier->totalTime * oneOverTotalTime;
        this->timeStep = timeScale * timeStep;
    }
}

// the compiler's vector deleting destructor, emitted for the `delete[] gAnimAssocGroups` in ShutdownAnimManager
// 0x4dda10 target: ??_ECAnimBlendAssocGroup@@QAEPAXI@Z

// same loops, delete[] of the assoc groups
// 0x4de2f0
void ShutdownAnimManager() {
    for (int i = 0; i < 0xb4; i++)
        StreamingRemoveModel(i + 25575);
    for (int i = 0; i < gNumAnimations; i++)
        gAnimations[i].Shutdown();
    gAnimCache.Shutdown();
    if (gAnimAssocGroups)
        delete[] gAnimAssocGroups;
}

// one standard key just pressed, by key code
// 0x4dfb30
bool CPad::GetKeyJustDown(unsigned char key) {
    return gNewKeyState.standardKeys[key] != 0 && gOldKeyState.standardKeys[key] == 0;
}

// 0x4dfc70
void Func_4dfc70() {
    if (gEverythingRemoved) {
        Func_54c670(1);
        return;
    }
    CVector pos;
    ClearArea(FindPlayerCoors(&pos, -1), 120.0f, true);
    RemoveUnusedCollision();
    gProcessCutsceneOnly = 1;
    RemoveAllPedModels();
    while (RemoveLoadedVehicle()) {}
    RemoveRadarSections();
    SetModelIsDeletable(7);
    SetModelTxdIsDeletable(7);
    SetModelIsDeletable(0x15a);
    SetModelTxdIsDeletable(0x15a);
    SetModelIsDeletable(0x14e);
    SetModelTxdIsDeletable(0x14e);
    SetModelIsDeletable(0x159);
    SetModelTxdIsDeletable(0x159);
    CPlayerPed* ped = FindPlayerPed(-1);
    ped->RemoveWeaponAnims(0, -1000.0f);
    int n = 0;
    gNumPlayerWeapons = n;
    int* slot = &ped->m_weapons[0].type;
    for (int i = 0; i < 0xd; i++, slot += 7) {
        if (slot[0] != 0) {
            gPlayerWeapons[n] = slot[0];
            gPlayerAmmo[n] = slot[3];
            n++;
        }
    }
    gNumPlayerWeapons = n;
    ((CPed*)ped)->RemoveAllWeapons();
    gEverythingRemoved = 1;
    Func_54c670(1);
}

// 0x4dfda0
void Func_4dfda0() {
    gEverythingRemoved = 0;
    LoadInitialPeds();
    LoadInitialWeapons();
    CPlayerPed* ped = FindPlayerPed(-1);
    for (int i = 0; i < gNumPlayerWeapons; i++) {
        CWeaponInfo* winfo = GetWeaponInfo(gPlayerWeapons[i], 1);
        int modelId = winfo->model;
        unsigned int flags = gStreamingInfo[modelId].flags;
        RequestModel(modelId, 2);
        LoadAllRequestedModels(false);
        if (GetWeaponInfo(gPlayerWeapons[i], 1)->model2 != -1) {
            int modelId2 = GetWeaponInfo(gPlayerWeapons[i], 1)->model2;
            RequestModel(modelId2, 0);
            LoadAllRequestedModels(false);
        }
        if (!(flags & 2))
            SetModelIsDeletable(modelId);
        ((CPed*)ped)->GiveWeapon(gPlayerWeapons[i], gPlayerAmmo[i], 1);
    }
    gNumPlayerWeapons = 0;
}

// 0x4e0900
void* GetNthMainAssoc_4e0900(void* clump, int index) {
    int count = 0;
    CAnimBlendClumpData* d = *RWPLUGINOFFSET(CAnimBlendClumpData*, clump, gPluginAnim);
    void** link = d->link;
    while ((link = (void**)*link) != 0) {
        unsigned short f = CAnimBlendAssociation::FromLink(link)->flags;
        unsigned char b = f >> 4;
        if (!(b & 1)) {
            if (count == index)
                return CAnimBlendAssociation::FromLink(link);
            count++;
        }
    }
    return 0;
}

// 0x4e0950
void* GetNthPartialAssoc_4e0950(void* clump, int index) {
    int count = 0;
    CAnimBlendClumpData* d = *RWPLUGINOFFSET(CAnimBlendClumpData*, clump, gPluginAnim);
    void** link = d->link;
    while ((link = (void**)*link) != 0) {
        unsigned short f = CAnimBlendAssociation::FromLink(link)->flags;
        unsigned char b = f >> 4;
        if (b & 1) {
            if (count == index)
                return CAnimBlendAssociation::FromLink(link);
            count++;
        }
    }
    return 0;
}

// 0x4e0ab0
int GetNumPartialAssocs_4e0ab0(void* clump) {
    int count = 0;
    for (void** link = **RWPLUGINOFFSET(void***, clump, gPluginAnim); link; link = (void**)*link) {
        unsigned short f = CAnimBlendAssociation::FromLink(link)->flags;
        unsigned char b = f >> 4;
        if (b & 1)
            count++;
    }
    return count;
}

// 0x4e0ae0
int GetNumMainAssocs_4e0ae0(void* clump) {
    int count = 0;
    for (void** link = **RWPLUGINOFFSET(void***, clump, gPluginAnim); link; link = (void**)*link) {
        unsigned short f = CAnimBlendAssociation::FromLink(link)->flags;
        unsigned char b = f >> 4;
        if (!(b & 1))
            count++;
    }
    return count;
}

// Separate retail leaf entries return incoming ECX without accessing storage.
// The fastcall adapters preserve observed ABI; original class ownership is unestablished.
// 0x4db9d0
void* __fastcall Func_4db9d0(void* self) { return self; }

// 0x4de040
void* __fastcall Func_4de040(void* self) { return self; }

// 0x4de050
void* __fastcall Func_4de050(void* self) { return self; }

// 0x4de1d0
void* __fastcall Func_4de1d0(void* self) { return self; }
