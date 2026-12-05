#pragma once
// RenderWare 3.6 RwFileFunctions (rwplcore.h, the SDK's names): the table 0x838980 (RwOsGetFileInterface) returns.
// The slots our code calls: +4 fopen, +8 fclose, +0x14 fgets, +0x18 fputs.
struct RwFileFunctions {
    void* (*fexist)(const char* name);                    // +0x0
    void* (*fopen)(const char* path, const char* mode);   // +0x4
    void (*fclose)(void* file);                           // +0x8
    unsigned (*fread)(void* buf, unsigned size, unsigned count, void* file); // +0xc
    unsigned (*fwrite)(const void* buf, unsigned size, unsigned count, void* file); // +0x10
    int (*fgets)(char* buf, int size, void* file);        // +0x14
    int (*fputs)(const char* buf, void* file);            // +0x18
};
