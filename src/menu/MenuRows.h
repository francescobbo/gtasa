#pragma once

// Defined in MenuRows.cpp
extern unsigned gCarColours[128]; // 0xbc5bc0 (rgba by colour index)

// declared for the units that call them (tools/declhome.py --move)
char CreateMenuPanel(unsigned char type, const char* title, float x, float y, float w, unsigned char cols, char interactive,
                 char background, char align); // 0x59f3d0 (menu/MenuMgr.cpp: a menu)
void FillGridWithCarColours(unsigned char menu);     // 0x59f170
void Func_59eca0(unsigned char menu, unsigned char row, char flag);      // 0x59eca0
void Func_59ee00(unsigned char menu, unsigned char col, unsigned char row, const char* text, int n0, int n1); // 0x59ee00 menu item text
void Func_59f0e0_9db(unsigned char a, unsigned char b, unsigned short c); // 0x59f0e0
void Func_59f110_8d6(unsigned char a, unsigned char b, unsigned char c); // 0x59f110
unsigned char Func_59f330_a22(unsigned char a, unsigned char b); // 0x59f330
void InitialiseMenuSystem();                        // 0x59f350
void InsertMenu(unsigned char menu, unsigned char col, const char* head, const char* r0, const char* r1,
                 const char* r2, const char* r3, const char* r4, const char* r5, const char* r6, const char* r7,
                 const char* r8, const char* r9, const char* r10, const char* r11); // 0x59ee90 (menu/MenuMgr.cpp) menu column labels
void SetActiveMenuItem(unsigned char a, unsigned char b);   // 0x59f150
extern char gMenuInUse [2];
