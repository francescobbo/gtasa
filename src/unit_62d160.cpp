#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "Placeable.h"
#include <new>

// Unit 0x62d160-0x6347f0 (split from unit_627771.cpp; start: low objmap boundary, behaviour agrees):
// population counters and model groups.
#pragma pack(push, 2)
struct CIdList_62f590 {
    void Clear();
    int   ids[11];
    short last;
};
#pragma pack(pop)
extern float gPopulationScale_945cb0;    // 0x945cb0
extern int   gPopulationCounts_c9bf7c[20]; // 0xc9bf7c: counters, cleared
extern char  g_c9bd1e_62e;               // 0xc9bd1e
extern char  g_c9bd1f_62e;               // 0xc9bd1f
extern int   g_945cb4_62e;               // 0x945cb4
extern int   g_945cb8_62e;               // 0x945cb8
extern int   g_945cbc_62e;               // 0x945cbc
extern char  g_c9d00a_62e[5];            // 0xc9d00a
void LoadPedGroups_62e();                // 0x5da5e0
void LoadCarGroups_62e();                // 0x5da7b0

// population init: counters cleared, the ped and car groups
// 0x62e7d0
void InitPopulation_62e7d0() {
    gPopulationScale_945cb0 = 1.0f;
    for (int i = 0; i < 20; i++)
        if (i != 5) // 0xc9bf90 is not one of them
            gPopulationCounts_c9bf7c[i] = 0;
    g_c9bd1f_62e = 5;
    g_c9bd1e_62e = 0;
    g_945cb4_62e = -1;
    g_945cb8_62e = 0x19;
    g_945cbc_62e = 0x28;
    for (int i = 0; i < 5; i++)
        g_c9d00a_62e[i] = 0;
    LoadPedGroups_62e();
    LoadCarGroups_62e();
}

extern int gGroupOfType_945cc0[][3];         // 0x945cc0: three model groups per type
extern short gGroupCounts_c9c018[];         // 0xc9c018
extern unsigned short gModelGroups_c9c6b0[][21]; // 0xc9c6b0: model ids (0x2a per group)
// is the model in one of the three model groups (0x2a: 21 ids) of the type?
// 0x62dbf0
bool IsModelInGroupOfType_62dbf0(int model, int type) {
    for (int i = 0; i < 3; i++) {
        int g = gGroupOfType_945cc0[type][i];
        for (int k = 0; k < gGroupCounts_c9c018[g]; k++)
            if (model == gModelGroups_c9c6b0[g][k])
                return true;
    }
    return false;
}

extern int gPedTypeCounts_c9bf78[21]; // 0xc9bf78: live peds per category (indexed by ped type)
// counts the ped in (add) or out of its type's population bucket once (ped flag 0x4 at +0x474)
// 0x62ef40
void Func_62ef40(char* ped, char remove) {
    int& flags = *(int*)(ped + 0x474);
    int type = *(int*)(ped + 0x598);
    int d;
    if (!remove) {
        if (flags & 4)
            return;
        flags |= 4;
        d = 1;
    } else {
        if (!(flags & 4))
            return;
        flags &= ~4;
        d = -1;
    }
    switch (type) {
    case 4: case 20: gPedTypeCounts_c9bf78[20] += d; break;
    case 5: case 22: gPedTypeCounts_c9bf78[19] += d; break;
    case 6: gPedTypeCounts_c9bf78[18] += d; break;
    case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16:
        gPedTypeCounts_c9bf78[type] += d; break;
    case 17: gPedTypeCounts_c9bf78[6] += d; break;
    case 18: case 19: gPedTypeCounts_c9bf78[17] += d; break;
    }
}

// 0x62f590
void CIdList_62f590::Clear() {
    ids[0] = -1; ids[1] = -1; ids[2] = -1; ids[3] = -1; ids[4] = -1; ids[5] = -1;
    ids[6] = -1; ids[7] = -1; ids[8] = -1; ids[9] = -1; ids[10] = -1;
    last = -1;
}

// list of up to 23 model ids (shorts), ended by a negative one
struct CIdList_62f {
    int Count();
    void Add(short id);
    short ids[23];
};
// adds the model in the first free (negative) slot
// 0x62f5d0
void CIdList_62f::Add(short id) {
    for (int i = 0; i < 0x17; i++)
        if (ids[i] < 0) {
            ids[i] = id;
            return;
        }
}

// 0x62f660
int CIdList_62f::Count() {
    int n = 0;
    for (int i = 0; i < 0x17 && ids[i] >= 0; i++)
        n++;
    return n;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_945bac; // 0x945bac
// 0x89bcf0 target: ??__Eg_c98f9c@@YAXXZ
float g_c98f9c = g_945bac * 10.0; // 0xc98f9c
extern float g_945ca4; // 0x945ca4
// 0x89bd10 target: ??__Eg_c9bcec@@YAXXZ
float g_c9bcec = g_945ca4 * 10.0; // 0xc9bcec
