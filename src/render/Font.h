#pragma once
// Declarations of the GXT string and font functions (Font.cpp, GxtString.cpp) that other units call.

void GxtStrcpy(const char* src, char* dst); // 0x735c40
char* CopyGxtString(char* dst, const char* src); // 0x735cb0 GXT string copy
void Font_736d30(unsigned char a);                  // 0x736d30
void Font_736e60(unsigned char edge);               // 0x736e60
void Font_736e80(unsigned char a);                  // 0x736e80
void Font_736e90(unsigned char a, unsigned char b); // 0x736e90
void Font_736ef0(unsigned char a);                  // 0x736ef0
void PrintString(float x, float y, const char* s);  // 0x738180
