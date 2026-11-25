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

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_945e58; // 0x945e58
// 0x89bd30 target: ??__Eg_c9d018@@YAXXZ
float g_c9d018 = g_945e58 * 10.0; // 0xc9d018
extern float g_946370; // 0x946370
// 0x89bdc0 target: ??__Eg_ca21d8@@YAXXZ
float g_ca21d8 = g_946370 * 10.0; // 0xca21d8
