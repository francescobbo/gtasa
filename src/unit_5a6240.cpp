#include "Vector.h"
#include "RdataConsts.h"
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
#include "FurnitureTypes.h"
#include "FurnitureMgr.h"
#include "InteriorMgr.h"
#include "Interior.h"
#include "Ped.h"
#include "Timer.h"
#include "Object.h"

// Unit 0x5a6240-0x5a74b0 (split from unit_56061a.cpp; start: high objmap boundary).
// 0x5a6520
int Func_5a6520() { return 1; }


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
Interior_c::~Interior_c() {}

// 0x5a6830
int Interior_c::Func_5a6830(int param_2) {
    int iVar1;

    iVar1 = (intptr_t)m_list.head;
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
unsigned char Interior_c::Func_5a6d90(int param_2, int param_3) {
    if ((((param_2 < (int)(unsigned int)m_box[2]) &&
          (param_3 < (int)(unsigned int)m_box[3])) &&
         (-1 < param_2)) &&
        (-1 < param_3)) {
        return *(unsigned char*)(param_3 + param_2 * 0x1e + 0x68 + (intptr_t)this);
    }
    return 1;
}

// counts the columns (dir 1/3) or rows (dir 0/2) that the run of cells can step through before one is off the grid
// or taken; grid is info[2] x info[3] with 0x1e-byte columns at +0x68; dir 0 -y, 1 +x, 2 +y, 3 -x
// 0x5a6de0
int Interior_c::Func_5a6de0(int x, int y, int dir, int run) {
    char* self = (char*)this;
    const unsigned char* info = this->m_box;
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
void Interior_c::Func_5a6f00(int param_2, int param_3, int param_4) {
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
             ((((int)(unsigned int)m_box[2] <= param_2 ||
                ((int)(unsigned int)m_box[3] <= param_3)) ||
               (param_2 < 0)) ||
              ((param_3 < 0 || (*pcVar1 != '\0'))));
             pcVar1 = pcVar1 + iVar2 * 0x1e) {
            param_2 = param_2 + local_8;
        }
    } else {
        while ((((int)(unsigned int)m_box[2] <= param_2 ||
                 ((int)(unsigned int)m_box[3] <= param_3)) ||
                ((param_2 < 0 ||
                  ((param_3 < 0 || (*(char*)(param_3 + param_2 * 0x1e + 0x68 + param_1) != '\0'))))))) {
            param_3 = param_3 + iVar2;
        }
    }
    return;
}

unsigned int BranchBulkCall_853e0c(); // 0x853e0c

// 0x5a6440
int FurnitureSubGroup_c::Func_5a6440(unsigned char c) {
    char* head = (char*)m_list.head;
    if (c == 0xff) {
        int n = ((CList_4b0300*)((char*)this + 0xc))->Func_4b03d0();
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
void Interior_c::Func_5a6fc0(unsigned int want, int* outX, int* outY) {
    unsigned char* info = m_box;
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
unsigned int CFurnGroup::Func_5a65c0(int param_2, unsigned int param_3, unsigned int param_4) {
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
    uVar2 = ((FurnitureSubGroup_c*)(intptr_t)(iVar1))->Func_5a6340((short)((short)param_3), (unsigned char)((unsigned char)param_4));
    return uVar2;
}

// 0x5a6600
unsigned int CFurnGroup::Func_5a6600(int param_2, unsigned int param_3) {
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
    uVar2 = ((FurnitureSubGroup_c*)(intptr_t)(iVar1))->Func_5a6440((unsigned char)((unsigned char)param_3));
    return uVar2;
}

// 0x5a6670
unsigned int CFurnitureMgr::Func_5a6670(int param_2, int param_3, unsigned int param_4, unsigned int param_5) {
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
    uVar2 = ((FurnitureSubGroup_c*)(intptr_t)(iVar1))->Func_5a6340((short)((short)param_4), (unsigned char)((unsigned char)param_5));
    return uVar2;
}

// 0x5a66b0
unsigned int CFurnitureMgr::Func_5a66b0(int param_2, int param_3, unsigned int param_4) {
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
    uVar2 = ((FurnitureSubGroup_c*)(intptr_t)(iVar1))->Func_5a6440((unsigned char)((unsigned char)param_4));
    return uVar2;
}

// 0x5a6b10
bool Interior_c::Func_5a6b10(int x, int y, int w, int h, char skipTab) {
    if (x >= 0 && y >= 0) {
        unsigned char* info = m_box;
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
void Interior_c::Func_5a6ba0(int x, int y, int w, int h, int v, char flag) {
    unsigned char* info = m_box;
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
void Interior_c::Func_5a6c70(int param_2, int param_3, unsigned int param_4, unsigned int param_5) {
    char cVar1;

    cVar1 = (char)param_5;
    if (param_2 == 1) {
        Func_5a6ba0((int)(0), (int)(0), (int)(param_3), (int)(1), (int)(param_4), (char)(cVar1));
        Func_5a6ba0((int)(0), (int)(0), (int)(1), (int)(param_3), (int)(param_4), (char)(cVar1));
        return;
    }
    if (param_2 == 0) {
        Func_5a6ba0((int)(0), (int)(*(unsigned char*)((intptr_t)m_box +3) - 1), (int)(param_3), (int)(1), (int)(param_4), (char)(cVar1));
        Func_5a6ba0((int)(0), (int)((unsigned int)*(unsigned char*)((intptr_t)m_box +3) - param_3), (int)(1), (int)(param_3), (int)(param_4), (char)(cVar1));
        return;
    }
    if (param_2 == 2) {
        Func_5a6ba0((int)((unsigned int)*(unsigned char*)((intptr_t)m_box +2) - param_3), (int)(0), (int)(param_3), (int)(1), (int)(param_4), (char)(cVar1));
        Func_5a6ba0((int)(*(unsigned char*)((intptr_t)m_box +2) - 1), (int)(0), (int)(1), (int)(param_3), (int)(param_4), (char)(cVar1));
        return;
    }
    if (param_2 == 3) {
        Func_5a6ba0((int)((unsigned int)*(unsigned char*)((intptr_t)m_box +2) - param_3), (int)(*(unsigned char*)((intptr_t)m_box +3) - 1), (int)(param_3), (int)(1), (int)(param_4), (char)(cVar1));
        Func_5a6ba0((int)(*(unsigned char*)((intptr_t)m_box +2) - 1), (int)((unsigned int)*(unsigned char*)((intptr_t)m_box +3) - param_3), (int)(1), (int)(param_3), (int)(param_4), (char)(cVar1));
    }
    return;
}

unsigned int* MoreBulkCall_8260d0(unsigned int*, unsigned int*, unsigned int*);           // 0x8260d0
unsigned int MoreBulkCall_8225a0(unsigned int, unsigned int, unsigned int, unsigned int); // 0x8225a0
unsigned int MoreBulkCall_8267f0(unsigned int, float*, float, unsigned int);              // 0x8267f0
void* MoreBulkCall_826c70(float*, float*, int);                                           // 0x826c70

// Field offsets follow the original object layout.

// point inside the box at this+0x48 with axes at +0x18/+0x28/+0x38 (+0x1c/+0x2c/+0x3c, +0x20/+0x30/+0x40);
// each slab half-width is the arg plus info byte +2/+3/+4 times the 1-unit constant; returns 1 when all three pass
// 0x5a6860
int Interior_c::Func_5a6860(float* p, float e0, float e1, float e2) {
    const unsigned char* info = this->m_box;
    float dx = p[0] - m_matrix.pos.x;
    float dy = p[1] - m_matrix.pos.y;
    float dz = p[2] - m_matrix.pos.z;
    float k = (float)g_8a1dd0;
    float d0 = fabsf(dy * m_matrix.right.y + dx * m_matrix.right.x + dz * m_matrix.right.z);
    e0 = e0 + (float)info[2] * k;
    if (!(d0 > e0)) {
        float d1 = fabsf(m_matrix.up.z * dz + m_matrix.up.x * dx + m_matrix.up.y * dy);
        e1 = e1 + (float)info[3] * k;
        if (e1 >= d1) {
            float d2 = fabsf(dz * m_matrix.at.z + m_matrix.at.y * dy + m_matrix.at.x * dx);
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
    m_matrix.flags = m_matrix.flags | 0x20003;
    local_8 = 0x3f800000;
    *(unsigned int*)&m_matrix.at.z = 0x3f800000;
    puVar1 = (unsigned int*)(param_1 + 0x18);
    *(unsigned int*)&m_matrix.up.y = 0x3f800000;
    *puVar1 = 0x3f800000;
    *(unsigned int*)&m_matrix.up.x = 0;
    *(unsigned int*)&m_matrix.right.z = 0;
    *(unsigned int*)&m_matrix.right.y = 0;
    *(unsigned int*)&m_matrix.at.y = 0;
    *(unsigned int*)&m_matrix.at.x = 0;
    *(unsigned int*)&m_matrix.up.z = 0;
    *(unsigned int*)&m_matrix.pos.z = 0;
    *(unsigned int*)&m_matrix.pos.y = 0;
    *(unsigned int*)&m_matrix.pos.x = 0;
    MoreBulkCall_8267f0((uintptr_t)(puVar1), (float*)(&local_10), (float)(*(unsigned int*)((intptr_t)this->m_box + 0x20)), (unsigned int)(0));
    MoreBulkCall_826c70((float*)(puVar1), (float*)(param_2), (int)(2));
    uVar2 = (uintptr_t)this->m_pGroup->Func_5aa800();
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

    iVar1 = (intptr_t)this->m_box;
    fVar2 = (float)0.5;
    *param_4 = param_2 + (float)(int)-(unsigned int)*(unsigned char*)(iVar1 + 2) * fVar2 + fVar2;
    param_4[1] = (float)(int)-(unsigned int)*(unsigned char*)(iVar1 + 3) * fVar2 + param_3 + fVar2;
    param_4[2] = fVar2 * (float)(int)-(unsigned int)*(unsigned char*)(iVar1 + 4);
    MoreBulkCall_8225a0((uintptr_t)(param_4), (uintptr_t)(param_4), (unsigned int)(1), (unsigned int)(param_1 + 0x18));
    return;
}


// 0x5a70f0
// draft: two random offsets scaled by the box size; tries Func_5a6b10 up to 100 times
bool Interior_c::Func_5a70f0(int param_1, int param_2, int* param_3, int* param_4) {
    int local_4 = 0;
    int local_8, local_c;
    do {
        unsigned char* info = m_box;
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

    if ((this->pad_3f2[26] < '\x10') &&
        (((((iVar3 = (intptr_t)this->m_box, param_2 < (int)(unsigned int)*(unsigned char*)(iVar3 + 2) &&
                                                (param_3 < (int)(unsigned int)*(unsigned char*)(iVar3 + 3))) &&
            (-1 < param_2)) &&
           ((-1 < param_3 &&
             (iVar1 = param_3 + param_2 * 0x1e, *(char*)(iVar1 + 0x68 + param_1) == '\x03')))) ||
          ((((param_2 < (int)(unsigned int)*(unsigned char*)(iVar3 + 2) &&
              ((param_3 < (int)(unsigned int)*(unsigned char*)(iVar3 + 3) && (-1 < param_2)))) &&
             (-1 < param_3)) &&
            (iVar1 = param_3 + param_2 * 0x1e, *(char*)(iVar1 + 0x68 + param_1) == '\a')))))) {
        pcVar4 = (char*)(iVar1 + 0x68 + param_1);
        local_8 = (float)g_8a1dd0;
        local_10 = (float)param_2 + param_4 + (float)(int)-(unsigned int)*(unsigned char*)(iVar3 + 2) * local_8 +
                   local_8;
        local_c = (float)(int)-(unsigned int)*(unsigned char*)(iVar3 + 3) * local_8 + (float)param_3 + param_5 + local_8;
        local_8 = local_8 * (float)(int)-(unsigned int)*(unsigned char*)(iVar3 + 4);
        MoreBulkCall_8225a0((uintptr_t)(&local_10), (uintptr_t)(&local_10), (unsigned int)(1), (unsigned int)(param_1 + 0x18));
        cVar2 = this->pad_3f2[26];
        *(float*)(param_1 + 0x414 + cVar2 * 0x10) = local_10;
        iVar3 = param_1 + 0x414 + cVar2 * 0x10;
        *(float*)(iVar3 + 4) = local_c;
        *(float*)(iVar3 + 8) = local_8;
        *(char*)(param_1 + (this->pad_3f2[26] + 0x41) * 0x10) = (char)param_2;
        *(char*)(param_1 + 0x411 + this->pad_3f2[26] * 0x10) = (char)param_3;
        if (((param_2 + 1 <= (int)(unsigned int)*(unsigned char*)((intptr_t)this->m_box + 2)) &&
             (param_3 + 1 <= (int)(unsigned int)*(unsigned char*)((intptr_t)this->m_box + 3))) &&
            ((cVar2 = *pcVar4, cVar2 == '\x03' || (cVar2 == '\0')))) {
            *pcVar4 = '\x04';
        }
        this->pad_3f2[26] = this->pad_3f2[26] + '\x01';
    }
    return;
}

extern double gMoreDraft_8a1f60;                                                      // 0x8a1f60
void RwV3dTransformPoints_5a7330(float* out, const float* in, int n, const void* m);  // 0x8225a0
void RwV3dTransformVectors_5a7330(float* out, const float* in, int n, const void* m); // 0x822600
// appends one 0x20-byte entry to the table at +0x590 (type byte, position, direction, extra word) when fewer than 16;
// dir is -1 (no direction) or 0..3 and the direction is transformed by the matrix at +0x18
// 0x5a7330
unsigned int Interior_c::Func_5a7330(unsigned char c, float x, float y, int dir, unsigned int extra) {
    char* self = (char*)this;
    signed char n = this->pad_3f2[27]; // +0x40d: the count of the 0x20-byte entries at +0x590
    if (n > 0x0f) return 0;
    const unsigned char* info = this->m_box;
    float k = (float)g_8a1dd0;
    float pos[3];
    float dirv[3] = {0.0f, 0.0f, 0.0f};
    pos[0] = x + (float)(-(int)info[2]) * k + k;
    pos[1] = (float)(-(int)info[3]) * k + y + k;
    pos[2] = k * (float)(-(int)info[4]);
    RwV3dTransformPoints_5a7330(pos, pos, 1, self + 0x18);
    pos[2] = pos[2] + (float)gMoreDraft_8a1f60;
    if (dir != -1) {
        if (dir == 3) dirv[0] = g_8a1dc8;
        else if (dir == 1) dirv[0] = 1.0f;
        else if (dir == 2) dirv[1] = 1.0f;
        else if (dir == 0) dirv[1] = g_8a1dc8;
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
    this->pad_3f2[27] = (signed char)(n + 1);
    return 1;
}

// 0x5a62d0
FurnitureSubGroup_c::~FurnitureSubGroup_c() {}

// 0x5a6530
void CFurnGroup::Func_5a6530() {
    int* param_1 = (int*)this;
    int iVar1;

    for (iVar1 = *param_1; iVar1 != 0; iVar1 = *(int*)(iVar1 + 4)) {
        ((CList_4b0300*)((void*)(iVar1 + 0xc)))->Func_4b03c0();
    }
    ((CList_4b0300*)(param_1))->Func_4b03c0();
    return;
}

extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
unsigned int BranchBulkCall_853e0c(); // 0x853e0c

// 0x5a6340
// Partial reconstruction. Unwritten call paths stop at their original addresses.
int FurnitureSubGroup_c::Func_5a6340(short param_2, unsigned char param_3) {
    int param_1 = (intptr_t)this;
    int iVar1;
    void* pvVar2;
    int iVar3;
    int iVar4;

    if (param_2 < 0) {
        if (param_3 == 0xffffffff) {
            ((CList_4b0300*)((void*)(param_1 + 0xc)))->Func_4b03d0();
            BranchBulkCall_853e0c();
            iVar1 = (gta_missing_at(0x5a6404, "unwritten call in bulk reconstruction"), (int)0);
            pvVar2 = ((CList_4b0300*)((void*)(param_1 + 0xc)))->GetAt((bool)(true), (int)(iVar1));
            return (intptr_t)pvVar2;
        }
        for (iVar1 = (intptr_t)m_list.head; iVar1 != 0; iVar1 = *(int*)(iVar1 + 4)) {
        }
        BranchBulkCall_853e0c();
        iVar3 = (gta_missing_at(0x5a6404, "unwritten call in bulk reconstruction"), (int)0);
        iVar4 = 0;
        for (iVar1 = (intptr_t)m_list.head; iVar1 != 0; iVar1 = *(int*)(iVar1 + 4)) {
            if ((*(unsigned char*)(iVar1 + 0xe) <= param_3) && (param_3 <= *(unsigned char*)(iVar1 + 0xf))) {
                if (iVar4 == iVar3) {
                    return iVar1;
                }
                iVar4 = iVar4 + 1;
            }
        }
    } else {
        iVar1 = (intptr_t)m_list.head;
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

// 0x5a66f0
CFurnitureMgr::CFurnitureMgr() {}

// clears the list at +0x206c, then for each of the 9 entries walks its node list (payload +0xc) and clears the entry
// 0x5a6630
void CFurnitureMgr::Func_5a6630() {
    int* param_1 = (int*)this;
    int iVar2 = 9;
    ((CList_4b0300*)((char*)this + 0x206c))->Func_4b03c0();
    do {
        for (int iVar1 = *param_1; iVar1 != 0; iVar1 = *(int*)(iVar1 + 4)) {
            ((CList_4b0300*)((char*)iVar1 + 0xc))->Func_4b03c0();
        }
        ((CList_4b0300*)(param_1))->Func_4b03c0();
        param_1 += 3;
        iVar2--;
    } while (iVar2 != 0);
}

// 0x5a6770
// implicit member destruction (m_freeList, then m_nodes, then m_groups); the original's element dtors are thunks to 0x4b02f0 / 0x4b02d0
CFurnitureMgr::~CFurnitureMgr() {}

char* FindPlayerPed(int player);     // 0x560ee0 the player's ped (-1: the current player)
void WorldRemove(char* e);           // 0x57c480
struct CDeletable_5a6a60 {
    virtual void Delete(int flags); // slot 0 (the deleting dtor)
};

// walks the list at +0x5c: a node whose entity the player still holds (type 4, flag 0x2000) is kept and
// reset to 3 with a timer; any other entity is removed from the world and deleted; each node goes to the free list
// 0x5a6a60
void Interior_c::Func_5a6a60() {
    CList_4b0300* list = &m_list;
    CListNode_4b0300* node = list->head;
    while (node) {
        CListNode_4b0300* next = node->next;
        char* ped = FindPlayerPed(-1);
        char* held = 0;
        if (ped) held = (char*)((CPed*)ped)->GetHeldEntity();
        if (held && held == *(char**)((char*)node + 8) && (held[0x36] & 7) == 4 && (*(unsigned*)(held + 0x140) & 0x2000)) {
            gNumTempObjects++;
            held[0x13c] = 3;                                  // m_objectType
            *(unsigned*)(held + 0x150) = gTimeMs + 0x5f5e0ff; // m_removalTime
        } else {
            WorldRemove(*(char**)((char*)node + 8));
            if (*(char**)((char*)node + 8)) ((CDeletable_5a6a60*)*(char**)((char*)node + 8))->Delete(1);
        }
        *(char**)((char*)node + 8) = 0;
        list->Remove(node);
        gFurnitureMgr.m_freeList.AddToFront(node);
        node = next;
    }
}
