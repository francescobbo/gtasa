#pragma once
// CClothes: shared class of the units' copies CClothes_43d, CClothes_4762 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CClothes {
public:
    bool Func_5bb6b0(int a);                                             // 0x5bb6b0  (from unit_43c620.cpp)
    bool Func_5bb710();                                                  // 0x5bb710  (from unit_43c620.cpp)
    void Func_5bbef0(const char* tex, const char* model, int slot);      // 0x5bbef0  (from unit_4756df.cpp)
    __declspec(noinline) CClothes();                                     // 0x5bbeb0 (calls Init)
    void Init();                                                         // 0x5bb5f0 (clears the 28 ints and both floats)
    __declspec(noinline) int Func_5bb650(int a0, int a1);                // 0x5bb650
    __declspec(noinline) void Func_5bb660(const char* name, int i);      // 0x5bb660
    bool Func_5bb690();                                                  // 0x5bb690
    __declspec(noinline) void Func_5bbec0(int tex, int model, int slot); // 0x5bbec0
    int field_0[28];                                                     // +0x0
    float field_70;                                                      // +0x70
    float field_74;                                                      // +0x74
};
typedef char CClothes_size_check[sizeof(CClothes) == 0x78 || sizeof(void*) != 4 ? 1 : -1];
// the texture keys and the two body stats of the clothes at 0xc4a2d0: the same layout as CClothes from +0x28 on (field_0[10..27], field_70, field_74),
// zeroed by the static initializer 0x89b6c0 (the model keys in front of it, 0xc4a2a8..0xc4a2d0, are not)
struct CClothesTextureKeys {
    CClothesTextureKeys() {
        for (int i = 0; i < 18; i++)
            keys[i] = 0;
        fat = 0.0f;
        muscle = 0.0f;
    }
    int keys[18];  // +0x0
    float fat;     // +0x48
    float muscle;  // +0x4c
};
typedef char CClothesTextureKeys_size_check[sizeof(CClothesTextureKeys) == 0x50 || sizeof(void*) != 4 ? 1 : -1];
extern CClothesTextureKeys gClothesSlots_c4a2d0; // 0xc4a2d0 (overlaps CClothes gClothesModels_c4a2a8 from its field_0[10] on)
