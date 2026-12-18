#pragma once
// Declarations of Text.cpp functions (GXT lookup, messages, mission text) that other units call.

// a message with numbers queued (8 entries), added to the brief when first
void Func_6cbe50(char* text, int time, short flags, int n1, int n2, int n3, int n4, int n5, int n6, char brief); // 0x6cbe50

void InsertNumbers(const char* s, int n0, int n1, int n2, int n3, int n4, int n5, char* out); // 0x6cb9c0
char* Func_6cd280(const unsigned char* s); // 0x6cd280: GXT to ASCII
void PrintMessageNow(const char* text, int time, short style, char brief); // 0x6ccaa0 a message shown at once (the first slot)
void PrintMessage(char* text, unsigned duration, short flag, char addToBrief); // 0x6ccbd0
void ClearScriptTimers(); // 0x6cb870
void Func_6cc9a0(char all); // 0x6cc9a0 (all: the queued big messages re-shown)
void GxtStrncpy(char* dst, const char* src, unsigned short n); // 0x6cb690 (copies at most n)
bool GxtStrncmp(const char* a, const char* b, unsigned short n); // 0x6cb700
void ExpandKeyTokens(char* s); // 0x6cbc50
