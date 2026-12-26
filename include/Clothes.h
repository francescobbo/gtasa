#pragma once
#include "RwGlobals.h"
// CClothes: shared class of the units' copies CClothes_43d, CClothes_4762 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CClothes {
public:
    bool HasVisibleNewHairCut(int a);                                             // 0x5bb6b0  (from Conversations.cpp)
    bool HasVisibleTattoo();                                                  // 0x5bb710  (from Conversations.cpp)
    void Func_5bbef0(const char* tex, const char* model, int slot);      // 0x5bbef0  (from Scripts/StreamedScripts.cpp)
    __declspec(noinline) CClothes();                                     // 0x5bbeb0 (calls Init)
    void Init();                                                         // 0x5bb5f0 (clears the 28 ints and both floats)
    __declspec(noinline) int Func_5bb650(int a0, int a1);                // 0x5bb650
    __declspec(noinline) void SetModelKey(const char* name, int i);      // 0x5bb660
    bool HasBalaclava();                                                  // 0x5bb690
    __declspec(noinline) void Func_5bbec0(int tex, int model, int slot); // 0x5bbec0
    int field_0[28];                                                     // +0x0
    float field_70;                                                      // +0x70
    float field_74;                                                      // +0x74
public:
    static int GetDefaultPlayerMotionGroup(); // 0x5bc0b0
};
typedef char CClothes_size_check[sizeof(CClothes) == 0x78 || sizeof(void*) != 4 ? 1 : -1];
// The player's previous clothes description at 0xc4a2a8 (0x5bc1c0 passes it to 0x5bc0e0 as the old one, then
// copies the new one over it): CClothes' 0x78-byte layout, but not a CClothes: its static initializer 0x89b6c0
// clears only the texture keys and the two stats (an inline ctor; the model keys keep .bss's zeros), where
// CClothes() (0x5bbeb0) clears all 28 keys through Init. Name ours.
struct CClothesPrev {
    CClothesPrev() {
        for (int i = 10; i < 28; i++)
            keys[i] = 0;
        fat = 0.0f;
        muscle = 0.0f;
    }
    int keys[28]; // +0x0 model keys [0, 10), texture keys [10, 28) (CClothes::field_0)
    float fat;    // +0x70 (CClothes::field_70)
    float muscle; // +0x74 (CClothes::field_74)
};
typedef char CClothesPrev_size_check[sizeof(CClothesPrev) == 0x78 || sizeof(void*) != 4 ? 1 : -1];
extern CClothesPrev gClothesModels_c4a2a8; // 0xc4a2a8
class CPed;
void RebuildPlayerClothes(CPed*, char); // 0x5bc1d0
int Func_5bbd20(int a); // 0x5bbd20
extern CClothes gSavedClothes; // 0xb12040 the player's clothes saved before the shop (CShopping::StoreClothesState)

// declared for the units that call them (tools/declhome.py --move)
struct RpGeometry;
struct RpHAnimHierarchy;
struct RpMaterial;
struct RwMatrixWeights;
struct RwTexture;
extern int gPlayerImg;                                              // 0xc49938
extern int gNumClothesRules;                             // 0xc4993c
void ConstructTextures(void* txd, unsigned* texKeys, float wNormal, float wFat, float wMuscle);                                   // 0x5bebe0
int Func_5bbe40();                             // 0x5bbe40 the player's body type: 54 normal, 55 fat, 56 muscular
extern void Func_5bc2b0(CPed* ped);                                                                                                                     // 0x5bc2b0
void Func_5bcc10(CClothes* desc, int a1);                                                                                   // 0x5bcc10
void* Func_5bf730(void* clump, void* txd, CClothes* desc, CClothesPrev* old, int a4); // 0x5bf730
void InitClothes();                             // 0x5bbf40

// declared for the units that call them (tools/declhome.py --move)
struct RpGeometry;
struct RpHAnimHierarchy;
struct RpMaterial;
struct RwMatrixWeights;
struct RwTexture;
RpGeometry* BlendGeometry3(void* clump, const char* a, const char* b, const char* c, float wa, float wb, float wc); // 0x5bd0b0
RwTexture* CopyTexture_5be1e0(RwTexture* tex);             // 0x5be1e0
RwTexture* Func_5bcbf0(RwTexture* a0, void* data);                                                                          // 0x5bcbf0
void Func_5bf2c0(RpHAnimHierarchy* hier, RpGeometry** geomOut, RwMatrixWeights** weightsOut, RwUInt32** indicesOut, int n, void** geoms, RpMaterial** mats); // 0x5bf2c0
