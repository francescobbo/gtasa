#pragma once
// RenderWare 3.6 RwFileFunctions (rwplcore.h, the SDK's names): the table 0x838980 (RwOsGetFileInterface) returns.
// The slots our code calls: +4 fopen, +8 fclose, +0x14 fgets, +0x18 fputs, +0x20 seek, +0x28 tell (0x548980).
struct RwFileFunctions {
    void* (*fexist)(const char* name);                    // +0x0
    void* (*fopen)(const char* path, const char* mode);   // +0x4
    void (*fclose)(void* file);                           // +0x8
    unsigned (*fread)(void* buf, unsigned size, unsigned count, void* file); // +0xc
    unsigned (*fwrite)(const void* buf, unsigned size, unsigned count, void* file); // +0x10
    int (*fgets)(char* buf, int size, void* file);        // +0x14
    int (*fputs)(const char* buf, void* file);            // +0x18
    int (*feof)(void* file);                              // +0x1c (SDK name)
    int (*fseek)(void* file, int offset, int whence);     // +0x20 (0x548980: SEEK_END, then back with SEEK_SET)
    int (*fflush)(void* file);                            // +0x24 (SDK name)
    int (*ftell)(void* file);                             // +0x28 (0x548980: the position, then the size)
};
