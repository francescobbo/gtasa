#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "Placeable.h"
#include <new>
#include "List_4b0300.h"

// Unit 0x6347f0-0x6355d0 (split from unit_627771.cpp; start: medium objmap boundary).
struct CClass_c9d5c8 {
    bool Func_635000(); // 0x2e bytes of ids, all -1
};

// puts the 128 entries (0x98 bytes) on the free list at +0x4c00
// 0x635000
bool CClass_c9d5c8::Func_635000() {
    char* self = (char*)this;
    for (int i = 0; i < 0x80; i++)
        ((CList_4b0300*)(self + 0x4c00))->AddToFront((CListNode_4b0300*)(self + i * 0x98));
    return true;
}
