#pragma once
#include <stdio.h>
// Declarations of FileIO.cpp's functions that other units call.

FILE* FileOpen(const char* name, const char* mode);   // 0x5488a0
FILE* FileOpenWrite(const char* name);                // 0x5488b0 fopen(name, "wb")
bool FileReadLine(FILE* f, char* buf, int size);      // 0x548950
void SetWorkDir(const char* dir);                     // 0x548760
int FileWrite(FILE* f, const void* buf, int size);    // 0x548910
int FileClose(FILE* f);                               // 0x548970

// Defined in FileIO.cpp
int FileLoad(const char* name, char* buf, int size, const char* mode); // 0x548830

// Defined in Models/ModelFileLoad.cpp
char* LoadLine(FILE* f); // 0x547000

// declared for the units that call them (tools/declhome.py --move)
int FileError(FILE* stream);                        // 0x548a00
bool FileSeek(FILE* file, int offset, int origin); // 0x548930
void Func_548680();                        // 0x548680
void SetDir(const char* dir);                        // 0x5486c0
void SetUserFilesWorkDir();              // 0x548800
extern char gCurrentDir[128];   // 0xbfedc0: the game's start directory (the root of SetDir)
