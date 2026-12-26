#pragma once
// Cutscene records (the cutscene manager's data, 0xc4ede0-0xc510a0): lines of the cutscene's text file.
#include "Vector.h"
struct CCutParticle {               // "peffect" line, 0x6c
    char name[0x20];                // +0x0
    void* fx;                       // +0x20
    unsigned start;                 // +0x24 ms
    int duration;                   // +0x28 (-1: until the end)
    int object;                     // +0x2c 1-based object index
    char bone[0x20];                // +0x30
    CVector pos;                    // +0x50
    CVector dir;                    // +0x5c
    char started;                   // +0x68
    char stopped;                   // +0x69
    char pad_6a[2];
};
struct CCutRemove {
    float x, y, z;
    char name[0x20];
}; // "remove" line, 0x2c
struct CCutAttach {
    int object, attachTo, bone;
}; // "attach" line
struct CCutAudioEntry {
    const char* name;
    short track;
};

extern char gCutsceneUseLodMultiplier; // 0xbd6f3f
