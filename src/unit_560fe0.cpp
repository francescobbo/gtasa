#include "Vector.h"
#include <windows.h>
#include "Placeable.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "Unk_56061a.h"

// Unit 0x560fe0-0x566000 (split from unit_56061a.cpp; start: low objmap boundary): player info (clear, skin, data).
class CUnk_56061a;

// 0x561250
char CUnk_56061a::Func_561250() { return field_dc == 1; }

// 0x561260
char CUnk_56061a::Func_561260() { return field_dc == 2; }

// 0x561580
void CUnk_56061a::Func_561580(int a0) {}

extern int gTimeInMs_562;                 // 0xc0fd74
extern char gPlayerIndex_562;             // 0xc100bc
extern char gPlayerInfos_562[][400];      // 0xc100d0
void Func_444000_562();                   // 0x444000
void RemoveModel_562(int id);             // 0x40a060
struct CPlayerInfo_562 {
    void Clear();
    void LoadPlayerSkin();
    int d[100];
};
// resets the player info (ped, vehicle, money, stats, timers); a loaded parachute model goes away
// 0x562170
void CPlayerInfo_562::Clear() {
    d[0] = 0;
    d[0x2c] = 0;
    if (d[0x2d]) {
        *(unsigned*)(d[0x2d] + 0x40) &= 0xfbffffff;
        d[0x2d] = 0;
    }
    *(float*)&d[0x4d] = 1.0f;
    d[0x2f] = 0;
    d[0x2e] = 0;
    *(short*)&d[0x4c] = 0;
    d[0x37] = 0;
    *(short*)&d[0x35] = 0;
    d[0x33] = 0;
    d[0x3f] = 0;
    d[0x42] = 0;
    d[0x34] = gTimeInMs_562;
    d[0x44] = 0;
    d[0x30] = 0;
    d[0x47] = 0;
    d[0x31] = 3;
    d[0x49] = 0;
    d[0x39] = 0;
    d[0x4b] = 0;
    d[0x3a] = 0;
    d[0x3b] = 0;
    d[0x3d] = 0;
    d[0x3c] = 0;
    d[0x3e] = 0;
    d[0x40] = 0;
    d[0x41] = 0;
    d[0x43] = 0;
    d[0x45] = 0;
    d[0x46] = 0;
    d[0x48] = 0;
    d[0x4a] = 0;
    *(short*)&d[0x53] = 0;
    *((char*)this + 0x14e) = 0;
    *(int*)((char*)this + 0x14f) = 0x6464;
    *((char*)this + 0x153) = 1;
    d[0x4e] = 0;
    d[0x4f] = 0;
    d[0x50] = 0;
    *(short*)(gPlayerInfos_562[(unsigned char)gPlayerIndex_562] + 0x144) = 0;
    d[0x52] = 0;
    *(short*)((char*)this + 0x156) = 1;
    *(char*)&d[0x55] = 0;
    *(char*)&d[0x56] = 0;
    d[99] = 0;
    if (*(char*)&d[0x62]) {
        Func_444000_562();
        if (*(char*)&d[0x62]) {
            RemoveModel_562(0x173);
            *(char*)&d[0x62] = 0;
            d[99] = 0;
        }
    }
}

void  RwTextureDestroy_562(void* t);         // 0x828060
void* GetPlayerSkinTexture_562(const char* name); // 0x73e970
// the player skin texture from the skin name (+0x164)
// 0x5625d0
void CPlayerInfo_562::LoadPlayerSkin() {
    void*& t = *(void**)((char*)this + 0x184);
    if (t) {
        RwTextureDestroy_562(t);
        t = 0;
    }
    t = GetPlayerSkinTexture_562((char*)this + 0x164);
}

struct CWantedInit_564 {
    void Func_57b490(); // 0x57b490
};
struct CClothesDesc_564 {
    void Construct();   // 0x5bbeb0
    void Init();        // 0x5bb5f0
};
extern char gPoliceScannerVtbl_8a9000[];         // 0x8a9000: CAEPoliceScannerAudioEntity (RTTI)
struct CPlayerData_564 { char* wanted; char* clothes; void Construct(); };
// player data: creates the wanted object (0x29c, police scanner audio entity at +0x21c) and the
// clothes description (0x78) if missing, then resets both. Behavioural (no EH frame).
// 0x564830
void CPlayerData_564::Construct() {
    if (!wanted) {
        char* w = (char*)::operator new(0x29c);
        if (w) {
            *(int*)(w + 0x22c) = 0;
            *(char**)(w + 0x21c) = gPoliceScannerVtbl_8a9000;
        }
        wanted = w;
    }
    ((CWantedInit_564*)wanted)->Func_57b490();
    if (!clothes) {
        char* c = (char*)::operator new(0x78);
        if (c)
            ((CClothesDesc_564*)c)->Construct();
        clothes = c;
    }
    ((CClothesDesc_564*)clothes)->Init();
}

// 0x564930
bool CUnk_56061a::Func_564930(int a0) { return field_4[a0].free; }

// 0x564970
bool CUnk_56061a::Func_564970(int a0) { return field_4[a0].free; }

// 0x564990
void CUnk_56061a_4::Func_564990(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x5649c0
void CUnk_56061a::Func_5649c0(int a0, char a1) { field_4[a0].id = a1; }

// 0x5649e0
bool CUnk_56061a::Func_5649e0(int a0) { return field_4[a0].free; }

// 0x564a00
void CUnk_56061a_4::Func_564a00(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x564a30
void CUnk_56061a::Func_564a30(int a0, char a1) { field_4[a0].id = a1; }

// 0x564a50
bool CUnk_56061a::Func_564a50(int a0) { return field_4[a0].free; }

// 0x564a70
void CUnk_56061a_4::Func_564a70(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x564aa0
void CUnk_56061a::Func_564aa0(int a0, char a1) { field_4[a0].id = a1; }

// 0x564ac0
void CUnk_56061a_4::Func_564ac0(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x564af0
void CUnk_56061a::Func_564af0(int a0, char a1) { field_4[a0].id = a1; }

// 0x564b10
void CUnk_56061a_4::Func_564b10(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x564b40
void CUnk_56061a::Func_564b40(int a0, char a1) { field_4[a0].id = a1; }

// 0x564b60
bool CUnk_56061a::Func_564b60(int a0) { return field_4[a0].free; }

// 0x564b80
void CUnk_56061a_4::Func_564b80(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x564bb0
void CUnk_56061a::Func_564bb0(int a0, char a1) { field_4[a0].id = a1; }

// 0x564bd0
bool CUnk_56061a::Func_564bd0(int a0) { return field_4[a0].free; }

// 0x564bf0
void CUnk_56061a_4::Func_564bf0(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x564c20
void CUnk_56061a::Func_564c20(int a0, char a1) { field_4[a0].id = a1; }

// 0x564c40
bool CUnk_56061a::Func_564c40(int a0) { return field_4[a0].free; }

// 0x564c60
void CUnk_56061a_4::Func_564c60(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x564c90
void CUnk_56061a::Func_564c90(int a0, char a1) { field_4[a0].id = a1; }

// 0x564cb0
bool CUnk_56061a::Func_564cb0(int a0) { return field_4[a0].free; }

// 0x564cd0
void CUnk_56061a_4::Func_564cd0(int a0, char a1) {
    if (a1) {
        field_4[a0] |= 128;
        return;
    }
    field_4[a0] &= 127;
}

// 0x564d00
void CUnk_56061a::Func_564d00(int a0, char a1) { field_4[a0].id = a1; }
