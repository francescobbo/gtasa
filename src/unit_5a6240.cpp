#include "Vector.h"
#include <windows.h>
#include "Placeable.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "List_4b0300.h"
#include "FurnGroup.h"
#include "Unk_5a74b0.h"
#include "Interior.h"

// Unit 0x5a6240-0x5a74b0 (split from unit_56061a.cpp; start: high objmap boundary).
// 0x5a6520
int Func_5a6520() { return 1; }

// Furniture classes: names from gta-reversed (FurnitureItem, FurnitureSubGroup_c, Furniture_c), matched by size, ctor shape and
// behaviour (0x5a6560 = FurnGroup::AddSubGroup: the three flags a5..a7 sit at +0x18..+0x1a).
// 0x10-byte list node, 0x200 of them at +0x6c of the furniture manager
struct FurnitureItem {
    FurnitureItem();
    CPair_4b02c0 m_pair;
    int pad_c;
};
// 0x1c bytes, 0x80 of them at 0xc3a570: list node (+0x8 the subgroup id), the subgroup's furniture list at +0xc
struct FurnitureSubGroup_c {
    FurnitureSubGroup_c();
    ~FurnitureSubGroup_c();
    CPair_4b02c0 m_pair;
    CList_4b0300 m_list;                     // +0xc
    unsigned char m_canPlaceInFrontOfWindow; // +0x18
    unsigned char m_isTall;                  // +0x19
    unsigned char m_canSteal;                // +0x1a
    char pad_1b;
};
// 0x14 bytes, 0x100 of them at 0xc3b370
struct Furniture_c {
    Furniture_c();
    CPair_4b02c0 m_pair;
    char pad_c[8];
};

// 0x5a6240
CFurnGroup::CFurnGroup() {}
// 0x5a6250 target: ??1CFurnGroup@@QAE@XZ
// 0x5a6260
FurnitureItem::FurnitureItem() {}
// 0x5a6270 target: ??1FurnitureItem@@QAE@XZ
// 0x5a6280
FurnitureSubGroup_c::FurnitureSubGroup_c() {}
// 0x5a6320
Furniture_c::Furniture_c() {}

extern FurnitureSubGroup_c gRecs_c3a570[0x80]; // 0xc3a570
extern unsigned short gNumRecs;                // 0xc384f4
// takes the next free record (false when all 0x80 are used), fills it, puts it at the list's front;
// a1..a4 are unused
// 0x5a6560
bool CFurnGroup::Func_5a6560(int a0, int a1, int a2, int a3, int a4, unsigned char a5, unsigned char a6, unsigned char a7) {
    if (gNumRecs < 0x80) {
        FurnitureSubGroup_c* r = &gRecs_c3a570[gNumRecs++];
        r->m_pair.field_8 = a0;
        r->m_canPlaceInFrontOfWindow = a5;
        r->m_isTall = a6;
        r->m_canSteal = a7;
        m_list.AddToFront((CListNode_4b0300*)r);
        return true;
    }
    return false;
}

// 0x5a67e0
CRec_5a7770::~CRec_5a7770() {}

// Field offsets follow the original object layout.
class CBulkView_5a6240 {
public:
    int Func_5a6830(int param_2);
    unsigned char Func_5a6d90(int param_2, int param_3);
    void Func_5a6f00(int param_2, int param_3, int param_4);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x14];
    int field_14; // +0x14
    char pad_18[0x44];
    int field_5c; // +0x5c
};

// 0x5a6830
int CBulkView_5a6240::Func_5a6830(int param_2) {
    int param_1 = (intptr_t)this;
    int iVar1;

    iVar1 = this->field_5c;
    while (true) {
        if (iVar1 == 0) {
            return 0;
        }
        if (*(int*)(iVar1 + 8) == param_2) break;
        iVar1 = *(int*)(iVar1 + 4);
    }
    return iVar1;
}

// 0x5a6d90
unsigned char CBulkView_5a6240::Func_5a6d90(int param_2, int param_3) {
    int param_1 = (intptr_t)this;
    if ((((param_2 < (int)(unsigned int)*(unsigned char*)(this->field_14 + 2)) &&
          (param_3 < (int)(unsigned int)*(unsigned char*)(this->field_14 + 3))) &&
         (-1 < param_2)) &&
        (-1 < param_3)) {
        return *(unsigned char*)(param_3 + param_2 * 0x1e + 0x68 + param_1);
    }
    return 1;
}

class CTypedBulkCall_5a6de0 {
public:
    int Call(int x, int y, int dir, int run); // 0x5a6de0
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x14];
    const unsigned char* field_14; // +0x14
};
// counts the columns (dir 1/3) or rows (dir 0/2) that the run of cells can step through before one is off the grid
// or taken; grid is info[2] x info[3] with 0x1e-byte columns at +0x68; dir 0 -y, 1 +x, 2 +y, 3 -x
// 0x5a6de0
int CTypedBulkCall_5a6de0::Call(int x, int y, int dir, int run) {
    char* self = (char*)this;
    const unsigned char* info = this->field_14;
    const char* grid = self + 0x68;
    int step = (dir == 0 || dir == 3) ? -1 : 1;
    int count = 0;
    if (dir == 1 || dir == 3) {
        for (;;) {
            int cy = y;
            for (int i = 0; i < run; i++, cy++) {
                if (x >= info[2] || cy >= info[3] || x < 0 || cy < 0 || grid[x * 0x1e + cy]) return count;
            }
            count++;
            x += step;
        }
    }
    for (;;) {
        int cx = x;
        for (int i = 0; i < run; i++, cx++) {
            if (cx >= info[2] || y >= info[3] || cx < 0 || y < 0 || grid[cx * 0x1e + y]) return count;
        }
        count++;
        y += step;
    }
}

// 0x5a6f00
void CBulkView_5a6240::Func_5a6f00(int param_2, int param_3, int param_4) {
    int param_1 = (intptr_t)this;
    char* pcVar1;
    int iVar2;
    int local_8;

    iVar2 = 1;
    local_8 = 1;
    if ((param_4 == 3) || (param_4 == 0)) {
        iVar2 = -1;
        local_8 = -1;
    }
    if ((param_4 == 3) || (param_4 == 1)) {
        for (pcVar1 = (char*)(param_3 + param_2 * 0x1e + 0x68 + param_1);
             ((((int)(unsigned int)*(unsigned char*)(this->field_14 + 2) <= param_2 ||
                ((int)(unsigned int)*(unsigned char*)(this->field_14 + 3) <= param_3)) ||
               (param_2 < 0)) ||
              ((param_3 < 0 || (*pcVar1 != '\0'))));
             pcVar1 = pcVar1 + iVar2 * 0x1e) {
            param_2 = param_2 + local_8;
        }
    } else {
        while ((((int)(unsigned int)*(unsigned char*)(this->field_14 + 2) <= param_2 ||
                 ((int)(unsigned int)*(unsigned char*)(this->field_14 + 3) <= param_3)) ||
                ((param_2 < 0 ||
                  ((param_3 < 0 || (*(char*)(param_3 + param_2 * 0x1e + 0x68 + param_1) != '\0'))))))) {
            param_3 = param_3 + iVar2;
        }
    }
    return;
}

class CTypedBulkCall_5a6340 {
public:
    int Call(short, unsigned char); // 0x5a6340
};
class CTypedBulkCall_5a6440 {
public:
    int Call(unsigned char); // 0x5a6440
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0xc];
    char* field_c; // +0xc
};
class CTypedBulkCall_5a6ba0 {
public:
    void Call(int, int, int, int, int, char); // 0x5a6ba0
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x14];
    unsigned char* field_14; // +0x14
};

// Field offsets follow the original object layout.
class CTypedBulkView_5a6240 {
public:
    unsigned int Func_5a65c0(int param_2, unsigned int param_3, unsigned int param_4);
    unsigned int Func_5a6600(int param_2, unsigned int param_3);
    unsigned int Func_5a6670(int param_2, int param_3, unsigned int param_4, unsigned int param_5);
    unsigned int Func_5a66b0(int param_2, int param_3, unsigned int param_4);
    void Func_5a6c70(int param_2, int param_3, unsigned int param_4, unsigned int param_5);
    bool Func_5a6b10(int x, int y, int w, int h, char skipTab);             // 0x5a6b10
    bool Func_5a70f0(int param_1, int param_2, int* param_3, int* param_4); // 0x5a70f0
    void Func_5a6fc0(unsigned int want, int* outX, int* outY);              // 0x5a6fc0
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x14];
    char* field_14; // +0x14
};

class CBranchBulkCall_4b03d0 {
public:
    int Call(); // 0x4b03d0
};
unsigned int BranchBulkCall_853e0c(); // 0x853e0c

// 0x5a6440
int CTypedBulkCall_5a6440::Call(unsigned char c) {
    char* head = this->field_c;
    if (c == 0xff) {
        int n = ((CBranchBulkCall_4b03d0*)((char*)this + 0xc))->Call();
        float t = (float)(rand() & 0xffff) * (1.0 / 32768.0);
        int k = (int)((float)n * t);
        CListNode_4b0300* node = ((CList_4b0300*)((char*)this + 0xc))->GetAt(true, k);
        return (int)*(short*)((char*)node + 0xa);
    }
    int total = 0;
    for (char* node = head; node; node = *(char**)(node + 4)) {
        if (c >= (unsigned char)node[0xe] && c <= (unsigned char)node[0xf]) total++;
    }
    float t = (float)(rand() & 0xffff) * (1.0 / 32768.0);
    int k = (int)((float)total * t);
    int i = 0;
    for (char* node = head; node; node = *(char**)(node + 4)) {
        if (c >= (unsigned char)node[0xe] && c <= (unsigned char)node[0xf]) {
            if (i == k) return *(short*)(node + 0xa);
            i++;
        }
    }
    return -1;
}

// Picks random cells until one holds `want`; returns its x/y through outX/outY.
// Out-of-grid picks read as 1.
// 0x5a6fc0
void CTypedBulkView_5a6240::Func_5a6fc0(unsigned int want, int* outX, int* outY) {
    unsigned char* info = (((unsigned char*)this->field_14));
    int x, y;
    unsigned int cell;
    do {
        float t = (float)(rand() & 0xffff) * (1.0 / 32768.0);
        x = (int)(t * (float)info[2]);
        t = (float)(rand() & 0xffff) * (1.0 / 32768.0);
        y = (int)(t * (float)info[3]);
        if (x < (int)info[2] && y < (int)info[3] && x >= 0 && y >= 0)
            cell = *((unsigned char*)this + 0x68 + x * 0x1e + y);
        else
            cell = 1;
    } while (cell != want);
    *outX = x;
    *outY = y;
}

// 0x5a65c0
unsigned int CTypedBulkView_5a6240::Func_5a65c0(int param_2, unsigned int param_3, unsigned int param_4) {
    int* param_1 = (int*)this;
    int iVar1;
    unsigned int uVar2;

    iVar1 = *param_1;
    while (true) {
        if (iVar1 == 0) {
            return 0;
        }
        if (*(int*)(iVar1 + 8) == param_2) break;
        iVar1 = *(int*)(iVar1 + 4);
    }
    uVar2 = ((CTypedBulkCall_5a6340*)(iVar1))->Call((short)((short)param_3), (unsigned char)((unsigned char)param_4));
    return uVar2;
}

// 0x5a6600
unsigned int CTypedBulkView_5a6240::Func_5a6600(int param_2, unsigned int param_3) {
    int* param_1 = (int*)this;
    int iVar1;
    unsigned int uVar2;

    iVar1 = *param_1;
    while (true) {
        if (iVar1 == 0) {
            return 0xffffffff;
        }
        if (*(int*)(iVar1 + 8) == param_2) break;
        iVar1 = *(int*)(iVar1 + 4);
    }
    uVar2 = ((CTypedBulkCall_5a6440*)(iVar1))->Call((unsigned char)((unsigned char)param_3));
    return uVar2;
}

// 0x5a6670
unsigned int CTypedBulkView_5a6240::Func_5a6670(int param_2, int param_3, unsigned int param_4, unsigned int param_5) {
    int param_1 = (intptr_t)this;
    int iVar1;
    unsigned int uVar2;

    iVar1 = *(int*)(param_1 + param_2 * 0xc);
    while (true) {
        if (iVar1 == 0) {
            return 0;
        }
        if (*(int*)(iVar1 + 8) == param_3) break;
        iVar1 = *(int*)(iVar1 + 4);
    }
    uVar2 = ((CTypedBulkCall_5a6340*)(iVar1))->Call((short)((short)param_4), (unsigned char)((unsigned char)param_5));
    return uVar2;
}

// 0x5a66b0
unsigned int CTypedBulkView_5a6240::Func_5a66b0(int param_2, int param_3, unsigned int param_4) {
    int param_1 = (intptr_t)this;
    int iVar1;
    unsigned int uVar2;

    iVar1 = *(int*)(param_1 + param_2 * 0xc);
    while (true) {
        if (iVar1 == 0) {
            return 0xffffffff;
        }
        if (*(int*)(iVar1 + 8) == param_3) break;
        iVar1 = *(int*)(iVar1 + 4);
    }
    uVar2 = ((CTypedBulkCall_5a6440*)(iVar1))->Call((unsigned char)((unsigned char)param_4));
    return uVar2;
}

// 0x5a6b10
bool CTypedBulkView_5a6240::Func_5a6b10(int x, int y, int w, int h, char skipTab) {
    if (x >= 0 && y >= 0) {
        unsigned char* info = (((unsigned char*)this->field_14));
        if (x + w <= (int)info[2] && y + h <= (int)info[3]) {
            char* col = (char*)this + 0x68 + x * 0x1e + y;
            for (int i = 0; i < w; i++, col += 0x1e) {
                for (int j = 0; j < h; j++) {
                    if (col[j] != 0 && (skipTab == 0 || col[j] != 9)) return false;
                }
            }
            return true;
        }
    }
    return false;
}

// 0x5a6ba0
void CTypedBulkCall_5a6ba0::Call(int x, int y, int w, int h, int v, char flag) {
    unsigned char* info = this->field_14;
    if (x < 0 || y < 0 || x + w > (int)info[2] || y + h > (int)info[3]) return;
    char* col = (char*)this + 0x68 + x * 0x1e + y;
    for (int i = 0; i < w; i++, col += 0x1e) {
        for (int j = 0; j < h; j++) {
            char c = col[j];
            if (c == 9 && v == 5) col[j] = 10;
            else if (flag == 0) {
                if (c == 3) {
                    if (v == 3) return;
                    if (v == 4) col[j] = 4;
                } else if (c == 0) col[j] = (char)v;
            } else if (c != 5 && c != 7 && c != 8) col[j] = (char)v;
        }
    }
}

// 0x5a6c70
void CTypedBulkView_5a6240::Func_5a6c70(int param_2, int param_3, unsigned int param_4, unsigned int param_5) {
    int param_1 = (intptr_t)this;
    char cVar1;

    cVar1 = (char)param_5;
    if (param_2 == 1) {
        ((CTypedBulkCall_5a6ba0*)(param_1))->Call((int)(0), (int)(0), (int)(param_3), (int)(1), (int)(param_4), (char)(cVar1));
        ((CTypedBulkCall_5a6ba0*)(param_1))->Call((int)(0), (int)(0), (int)(1), (int)(param_3), (int)(param_4), (char)(cVar1));
        return;
    }
    if (param_2 == 0) {
        ((CTypedBulkCall_5a6ba0*)(param_1))->Call((int)(0), (int)(*(unsigned char*)(((intptr_t)this->field_14) + 3) - 1), (int)(param_3), (int)(1), (int)(param_4), (char)(cVar1));
        ((CTypedBulkCall_5a6ba0*)(param_1))->Call((int)(0), (int)((unsigned int)*(unsigned char*)(((intptr_t)this->field_14) + 3) - param_3), (int)(1), (int)(param_3), (int)(param_4), (char)(cVar1));
        return;
    }
    if (param_2 == 2) {
        ((CTypedBulkCall_5a6ba0*)(param_1))->Call((int)((unsigned int)*(unsigned char*)(((intptr_t)this->field_14) + 2) - param_3), (int)(0), (int)(param_3), (int)(1), (int)(param_4), (char)(cVar1));
        ((CTypedBulkCall_5a6ba0*)(param_1))->Call((int)(*(unsigned char*)(((intptr_t)this->field_14) + 2) - 1), (int)(0), (int)(1), (int)(param_3), (int)(param_4), (char)(cVar1));
        return;
    }
    if (param_2 == 3) {
        ((CTypedBulkCall_5a6ba0*)(param_1))->Call((int)((unsigned int)*(unsigned char*)(((intptr_t)this->field_14) + 2) - param_3), (int)(*(unsigned char*)(((intptr_t)this->field_14) + 3) - 1), (int)(param_3), (int)(1), (int)(param_4), (char)(cVar1));
        ((CTypedBulkCall_5a6ba0*)(param_1))->Call((int)(*(unsigned char*)(((intptr_t)this->field_14) + 2) - 1), (int)((unsigned int)*(unsigned char*)(((intptr_t)this->field_14) + 3) - param_3), (int)(1), (int)(param_3), (int)(param_4), (char)(cVar1));
    }
    return;
}

class CMoreBulkCall_5aa800 {
public:
    unsigned int Call(); // 0x5aa800
};
extern double gMoreDraft_8a1dd0;                                                          // 0x8a1dd0
unsigned int* MoreBulkCall_8260d0(unsigned int*, unsigned int*, unsigned int*);           // 0x8260d0
unsigned int MoreBulkCall_8225a0(unsigned int, unsigned int, unsigned int, unsigned int); // 0x8225a0
unsigned int MoreBulkCall_8267f0(unsigned int, float*, float, unsigned int);              // 0x8267f0
void* MoreBulkCall_826c70(float*, float*, int);                                           // 0x826c70

// Field offsets follow the original object layout.

class CTypedBulkCall_5a6860 {
public:
    int Call(float*, float, float, float); // 0x5a6860
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x14];
    const unsigned char* field_14; // +0x14
    float field_18;                // +0x18
    float field_1c;                // +0x1c
    float field_20;                // +0x20
    char pad_24[0x4];
    float field_28; // +0x28
    float field_2c; // +0x2c
    float field_30; // +0x30
    char pad_34[0x4];
    float field_38; // +0x38
    float field_3c; // +0x3c
    float field_40; // +0x40
    char pad_44[0x4];
    float field_48; // +0x48
    float field_4c; // +0x4c
    float field_50; // +0x50
};
// point inside the box at this+0x48 with axes at +0x18/+0x28/+0x38 (+0x1c/+0x2c/+0x3c, +0x20/+0x30/+0x40);
// each slab half-width is the arg plus info byte +2/+3/+4 times the 1-unit constant; returns 1 when all three pass
// 0x5a6860
int CTypedBulkCall_5a6860::Call(float* p, float e0, float e1, float e2) {
    char* self = (char*)this;
    const unsigned char* info = this->field_14;
    float dx = p[0] - this->field_48;
    float dy = p[1] - this->field_4c;
    float dz = p[2] - this->field_50;
    float k = (float)gMoreDraft_8a1dd0;
    float d0 = fabsf(dy * this->field_1c + dx * this->field_18 + dz * this->field_20);
    e0 = e0 + (float)info[2] * k;
    if (!(d0 > e0)) {
        float d1 = fabsf(this->field_30 * dz + this->field_28 * dx + this->field_2c * dy);
        e1 = e1 + (float)info[3] * k;
        if (e1 >= d1) {
            float d2 = fabsf(dz * this->field_40 + this->field_3c * dy + this->field_38 * dx);
            e2 = e2 + (float)info[4] * k;
            if (d2 <= e2) return 1;
        }
    }
    return 0;
}

// 0x5a6970
void Interior_c::Func_5a6970(unsigned int param_2) {
    int param_1 = (intptr_t)this;
    unsigned int* puVar1;
    unsigned int uVar2;
    unsigned int local_10;
    unsigned int local_c;
    unsigned int local_8;

    local_10 = 0;
    local_c = 0;
    (*(unsigned int*)&this->pad_18[12]) = (*(unsigned int*)&this->pad_18[12]) | 0x20003;
    local_8 = 0x3f800000;
    (*(unsigned int*)&this->pad_18[40]) = 0x3f800000;
    puVar1 = (unsigned int*)(param_1 + 0x18);
    (*(unsigned int*)&this->pad_18[20]) = 0x3f800000;
    *puVar1 = 0x3f800000;
    (*(unsigned int*)&this->pad_18[16]) = 0;
    (*(unsigned int*)&this->pad_18[8]) = 0;
    (*(unsigned int*)&this->pad_18[4]) = 0;
    (*(unsigned int*)&this->pad_18[36]) = 0;
    (*(unsigned int*)&this->pad_18[32]) = 0;
    (*(unsigned int*)&this->pad_18[24]) = 0;
    (*(unsigned int*)&this->pad_18[56]) = 0;
    (*(unsigned int*)&this->pad_18[52]) = 0;
    (*(unsigned int*)&this->pad_18[48]) = 0;
    MoreBulkCall_8267f0((uintptr_t)(puVar1), (float*)(&local_10), (float)(*(unsigned int*)((*(int*)&this->m_box) + 0x20)), (unsigned int)(0));
    MoreBulkCall_826c70((float*)(puVar1), (float*)(param_2), (int)(2));
    uVar2 = ((CMoreBulkCall_5aa800*)((*(int*)&this->m_pGroup)))->Call();
    if (*(int*)(uVar2 + 0x18) != 0) {
        MoreBulkCall_8260d0((unsigned int*)(puVar1), (unsigned int*)(puVar1), (unsigned int*)(*(int*)(*(int*)(uVar2 + 0x18) + 4) + 0x10));
        return;
    }
    MoreBulkCall_8260d0((unsigned int*)(puVar1), (unsigned int*)(puVar1), (unsigned int*)(0));
    return;
}

// 0x5a7080
void Interior_c::Func_5a7080(float param_2, float param_3, float* param_4) {
    int param_1 = (intptr_t)this;
    int iVar1;
    float fVar2;

    iVar1 = (*(int*)&this->m_box);
    fVar2 = (float)0.5;
    *param_4 = param_2 + (float)(int)-(unsigned int)*(unsigned char*)(iVar1 + 2) * fVar2 + fVar2;
    param_4[1] = (float)(int)-(unsigned int)*(unsigned char*)(iVar1 + 3) * fVar2 + param_3 + fVar2;
    param_4[2] = fVar2 * (float)(int)-(unsigned int)*(unsigned char*)(iVar1 + 4);
    MoreBulkCall_8225a0((uintptr_t)(param_4), (uintptr_t)(param_4), (unsigned int)(1), (unsigned int)(param_1 + 0x18));
    return;
}

extern const double g_8a1cf8; // 0x8a1cf8

// 0x5a70f0
// draft: two random offsets scaled by the box size; tries Func_5a6b10 up to 100 times
bool CTypedBulkView_5a6240::Func_5a70f0(int param_1, int param_2, int* param_3, int* param_4) {
    int local_4 = 0;
    int local_8, local_c;
    do {
        unsigned char* info = (((unsigned char*)this->field_14));
        local_c = (int)info[2] - param_1;
        float f = (float)((rand() & 0xffff) * g_8a1cf8);
        int x = (int)((double)f * local_c);
        local_8 = (int)info[3] - param_2;
        f = (float)((rand() & 0xffff) * g_8a1cf8);
        int y = (int)((double)f * local_8);
        if (Func_5a6b10(x, y, param_1, param_2, 1)) {
            *param_3 = x;
            *param_4 = y;
            return true;
        }
        local_4++;
    } while (local_4 < 100);
    return false;
}

// 0x5a71b0
void Interior_c::Func_5a71b0(int param_2, int param_3, float param_4, float param_5) {
    int param_1 = (intptr_t)this;
    int iVar1;
    char cVar2;
    int iVar3;
    char* pcVar4;
    float local_10;
    float local_c;
    float local_8;

    if ((this->pad_18[1012] < '\x10') &&
        (((((iVar3 = (*(int*)&this->m_box), param_2 < (int)(unsigned int)*(unsigned char*)(iVar3 + 2) &&
                                                (param_3 < (int)(unsigned int)*(unsigned char*)(iVar3 + 3))) &&
            (-1 < param_2)) &&
           ((-1 < param_3 &&
             (iVar1 = param_3 + param_2 * 0x1e, *(char*)(iVar1 + 0x68 + param_1) == '\x03')))) ||
          ((((param_2 < (int)(unsigned int)*(unsigned char*)(iVar3 + 2) &&
              ((param_3 < (int)(unsigned int)*(unsigned char*)(iVar3 + 3) && (-1 < param_2)))) &&
             (-1 < param_3)) &&
            (iVar1 = param_3 + param_2 * 0x1e, *(char*)(iVar1 + 0x68 + param_1) == '\a')))))) {
        pcVar4 = (char*)(iVar1 + 0x68 + param_1);
        local_8 = (float)gMoreDraft_8a1dd0;
        local_10 = (float)param_2 + param_4 + (float)(int)-(unsigned int)*(unsigned char*)(iVar3 + 2) * local_8 +
                   local_8;
        local_c = (float)(int)-(unsigned int)*(unsigned char*)(iVar3 + 3) * local_8 + (float)param_3 + param_5 + local_8;
        local_8 = local_8 * (float)(int)-(unsigned int)*(unsigned char*)(iVar3 + 4);
        MoreBulkCall_8225a0((uintptr_t)(&local_10), (uintptr_t)(&local_10), (unsigned int)(1), (unsigned int)(param_1 + 0x18));
        cVar2 = this->pad_18[1012];
        *(float*)(param_1 + 0x414 + cVar2 * 0x10) = local_10;
        iVar3 = param_1 + 0x414 + cVar2 * 0x10;
        *(float*)(iVar3 + 4) = local_c;
        *(float*)(iVar3 + 8) = local_8;
        *(char*)(param_1 + (this->pad_18[1012] + 0x41) * 0x10) = (char)param_2;
        *(char*)(param_1 + 0x411 + this->pad_18[1012] * 0x10) = (char)param_3;
        if (((param_2 + 1 <= (int)(unsigned int)*(unsigned char*)((*(int*)&this->m_box) + 2)) &&
             (param_3 + 1 <= (int)(unsigned int)*(unsigned char*)((*(int*)&this->m_box) + 3))) &&
            ((cVar2 = *pcVar4, cVar2 == '\x03' || (cVar2 == '\0')))) {
            *pcVar4 = '\x04';
        }
        this->pad_18[1012] = this->pad_18[1012] + '\x01';
    }
    return;
}

extern float gMoreDraft_8a1dc8;                                                       // 0x8a1dc8
extern double gMoreDraft_8a1f60;                                                      // 0x8a1f60
void RwV3dTransformPoints_5a7330(float* out, const float* in, int n, const void* m);  // 0x8225a0
void RwV3dTransformVectors_5a7330(float* out, const float* in, int n, const void* m); // 0x822600
class CTypedBulkCall_5a7330 {
public:
    unsigned int Call(unsigned char, float, float, int, unsigned int); // 0x5a7330
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x14];
    const unsigned char* field_14; // +0x14
    char pad_18[0x3f5];
    signed char field_40d; // +0x40d
};
// appends one 0x20-byte entry to the table at +0x590 (type byte, position, direction, extra word) when fewer than 16;
// dir is -1 (no direction) or 0..3 and the direction is transformed by the matrix at +0x18
// 0x5a7330
unsigned int CTypedBulkCall_5a7330::Call(unsigned char c, float x, float y, int dir, unsigned int extra) {
    char* self = (char*)this;
    signed char n = this->field_40d;
    if (n > 0x0f) return 0;
    const unsigned char* info = this->field_14;
    float k = (float)gMoreDraft_8a1dd0;
    float pos[3];
    float dirv[3] = {0.0f, 0.0f, 0.0f};
    pos[0] = x + (float)(-(int)info[2]) * k + k;
    pos[1] = (float)(-(int)info[3]) * k + y + k;
    pos[2] = k * (float)(-(int)info[4]);
    RwV3dTransformPoints_5a7330(pos, pos, 1, self + 0x18);
    pos[2] = pos[2] + (float)gMoreDraft_8a1f60;
    if (dir != -1) {
        if (dir == 3) dirv[0] = gMoreDraft_8a1dc8;
        else if (dir == 1) dirv[0] = 1.0f;
        else if (dir == 2) dirv[1] = 1.0f;
        else if (dir == 0) dirv[1] = gMoreDraft_8a1dc8;
        RwV3dTransformVectors_5a7330(dirv, dirv, 1, self + 0x18);
    }
    int off = n * 0x20;
    *(unsigned char*)(self + 0x590 + off) = c;
    *(float*)(self + 0x594 + off) = pos[0];
    *(float*)(self + 0x598 + off) = pos[1];
    *(float*)(self + 0x59c + off) = pos[2];
    *(unsigned char*)(self + 0x591 + off) = 0;
    *(float*)(self + 0x5a0 + off) = dirv[0];
    *(float*)(self + 0x5a4 + off) = dirv[1];
    *(float*)(self + 0x5a8 + off) = dirv[2];
    *(unsigned int*)(self + 0x5ac + off) = extra;
    this->field_40d = (signed char)(n + 1);
    return 1;
}

// 0x5a62d0
FurnitureSubGroup_c::~FurnitureSubGroup_c() {}

class CLayoutBulkCall_4b03c0 {
public:
    void Call(); // 0x4b03c0
};

// Field offsets follow the original object layout.
class CLayoutBulkView_5a6240 {
public:
    void Func_5a6530();
};

// 0x5a6530
void CLayoutBulkView_5a6240::Func_5a6530() {
    int* param_1 = (int*)this;
    int iVar1;

    for (iVar1 = *param_1; iVar1 != 0; iVar1 = *(int*)(iVar1 + 4)) {
        ((CLayoutBulkCall_4b03c0*)((void*)(iVar1 + 0xc)))->Call();
    }
    ((CLayoutBulkCall_4b03c0*)(param_1))->Call();
    return;
}

class CBranchBulkCall_4b0520 {
public:
    unsigned int* Call(bool, int); // 0x4b0520
};
extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
unsigned int BranchBulkCall_853e0c(); // 0x853e0c

// Field offsets follow the original object layout.
class CBranchBulkView_5a6240 {
public:
    int Func_5a6340(short param_2, unsigned char param_3);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0xc];
    int field_c; // +0xc
};

// 0x5a6340
// Partial reconstruction. Unwritten call paths stop at their original addresses.
int CBranchBulkView_5a6240::Func_5a6340(short param_2, unsigned char param_3) {
    int param_1 = (intptr_t)this;
    int iVar1;
    void* pvVar2;
    int iVar3;
    int iVar4;

    if (param_2 < 0) {
        if (param_3 == 0xffffffff) {
            ((CBranchBulkCall_4b03d0*)((void*)(param_1 + 0xc)))->Call();
            BranchBulkCall_853e0c();
            iVar1 = (gta_missing_at(0x5a6404, "unwritten call in bulk reconstruction"), (int)0);
            pvVar2 = ((CBranchBulkCall_4b0520*)((void*)(param_1 + 0xc)))->Call((bool)(true), (int)(iVar1));
            return (intptr_t)pvVar2;
        }
        for (iVar1 = this->field_c; iVar1 != 0; iVar1 = *(int*)(iVar1 + 4)) {
        }
        BranchBulkCall_853e0c();
        iVar3 = (gta_missing_at(0x5a6404, "unwritten call in bulk reconstruction"), (int)0);
        iVar4 = 0;
        for (iVar1 = this->field_c; iVar1 != 0; iVar1 = *(int*)(iVar1 + 4)) {
            if ((*(unsigned char*)(iVar1 + 0xe) <= param_3) && (param_3 <= *(unsigned char*)(iVar1 + 0xf))) {
                if (iVar4 == iVar3) {
                    return iVar1;
                }
                iVar4 = iVar4 + 1;
            }
        }
    } else {
        iVar1 = this->field_c;
        if (iVar1 != 0) {
            do {
                if (*(short*)(iVar1 + 10) == param_2) {
                    return iVar1;
                }
                iVar1 = *(int*)(iVar1 + 4);
            } while (iVar1 != 0);
            return 0;
        }
    }
    return 0;
}

// Object at +0x0: 9 CFurnGroup (0xc each), then 0x200 FurnitureItem (0x10 each) at +0x6c, then a list at +0x206c.
struct CFurnitureMgr_5a6240 {
    CFurnitureMgr_5a6240();
    ~CFurnitureMgr_5a6240();
    CFurnGroup m_a[9];        // +0x0
    FurnitureItem m_b[0x200]; // +0x6c
    CList_4b0300 m_list;      // +0x206c
};

// 0x5a66f0
CFurnitureMgr_5a6240::CFurnitureMgr_5a6240() {}

class CFurnitureDtor_5adf70 {
public:
    void Func_5a6630(); // 0x5a6630
};

// clears the list at +0x206c, then for each of the 9 entries walks its node list (payload +0xc) and clears the entry
// 0x5a6630
void CFurnitureDtor_5adf70::Func_5a6630() {
    int* param_1 = (int*)this;
    int iVar2 = 9;
    ((CLayoutBulkCall_4b03c0*)((char*)this + 0x206c))->Call();
    do {
        for (int iVar1 = *param_1; iVar1 != 0; iVar1 = *(int*)(iVar1 + 4)) {
            ((CLayoutBulkCall_4b03c0*)((char*)iVar1 + 0xc))->Call();
        }
        ((CLayoutBulkCall_4b03c0*)(param_1))->Call();
        param_1 += 3;
        iVar2--;
    } while (iVar2 != 0);
}

// 0x5a6770
// implicit member destruction (m_list, then m_b, then m_a); the original's element dtors are thunks to 0x4b02f0 / 0x4b02d0
CFurnitureMgr_5a6240::~CFurnitureMgr_5a6240() {}

char* FindPlayerPed(int player);     // 0x560ee0 the player's ped (-1: the current player)
void WorldRemove(char* e);           // 0x57c480
extern unsigned short gCount_c41b10; // 0xc41b10
extern unsigned gTimeMs;             // 0xc0fd74
extern CList_4b0300 gList_c3a564;    // 0xc3a564
class CPedBulkCall_5fc010 {
public:
    char* Call(); // 0x5fc010 the ped's held entity
};
struct CDeletable_5a6a60 {
    virtual void Delete(int flags); // slot 0 (the deleting dtor)
};
class CTypedBulkCall_5a6a60 {
public:
    void Call(); // 0x5a6a60
};

// walks the list at +0x5c: a node whose entity the player still holds (type 4, flag 0x2000) is kept and
// reset to 3 with a timer; any other entity is removed from the world and deleted; each node goes to the free list
// 0x5a6a60
void CTypedBulkCall_5a6a60::Call() {
    CList_4b0300* list = (CList_4b0300*)((char*)this + 0x5c);
    CListNode_4b0300* node = list->head;
    while (node) {
        CListNode_4b0300* next = node->next;
        char* ped = FindPlayerPed(-1);
        char* held = 0;
        if (ped) held = ((CPedBulkCall_5fc010*)ped)->Call();
        if (held && held == *(char**)((char*)node + 8) && (held[0x36] & 7) == 4 && (*(unsigned*)(held + 0x140) & 0x2000)) {
            gCount_c41b10++;
            held[0x13c] = 3;                                  // m_objectType
            *(unsigned*)(held + 0x150) = gTimeMs + 0x5f5e0ff; // m_removalTime
        } else {
            WorldRemove(*(char**)((char*)node + 8));
            if (*(char**)((char*)node + 8)) ((CDeletable_5a6a60*)*(char**)((char*)node + 8))->Delete(1);
        }
        *(char**)((char*)node + 8) = 0;
        list->Remove(node);
        gList_c3a564.AddToFront(node);
        node = next;
    }
}
