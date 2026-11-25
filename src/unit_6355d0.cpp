#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "Placeable.h"
#include <new>
#include "List_4b0300.h"

// Unit 0x6355d0-0x636ad0 (split from unit_627771.cpp; start: high objmap boundary).
struct CClass_ca21e0 { bool Func_635e00(); };
// puts the 32 entries (0x58 bytes) on the free list at +0xb0c
// 0x635e00
bool CClass_ca21e0::Func_635e00() {
    char* self = (char*)this;
    for (int i = 0; i < 0x20; i++)
        ((CList_4b0300*)(self + 0xb0c))->AddToFront((CListNode_4b0300*)(self + i * 0x58));
    return true;
}
