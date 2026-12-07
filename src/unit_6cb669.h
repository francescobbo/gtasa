#pragma once
// Declarations of unit_6cb669.cpp's functions (GXT lookup and mission text) that other units call.

// a message with numbers queued (8 entries), added to the brief when first
void Func_6cbe50(char* text, int time, short flags, int n1, int n2, int n3, int n4, int n5, int n6, char brief); // 0x6cbe50

void InsertNumbers(const char* s, int n0, int n1, int n2, int n3, int n4, int n5, char* out); // 0x6cb9c0
char* Func_6cd280(const unsigned char* s); // 0x6cd280: GXT to ASCII
void PrintMessageNow(const char* text, int time, short style, char brief); // 0x6ccaa0 a message shown at once (the first slot)
void Func_6cc9a0(char all); // 0x6cc9a0 (all: the queued big messages re-shown)
