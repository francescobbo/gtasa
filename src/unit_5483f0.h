#pragma once
#include <stdio.h>
// Declarations of unit_5483f0.cpp's functions that other units call.

void Func_54c2f0(int unused, bool flush); // 0x54c2f0
FILE* FileOpenWrite(const char* name);                // 0x5488b0 fopen(name, "wb")
int FileWrite(FILE* f, const void* buf, int size);    // 0x548910
int FileClose(FILE* f);                               // 0x548970
