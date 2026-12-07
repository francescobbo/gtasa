#pragma once
// FxInfo_c, the base of the effects blueprint properties (RTTI name, vtable 0x8a4180, build/classes.tsv).
// Own header so that Fx.h users (the info list loader, 0x5d5350) see the real class without the info
// classes of FxInfo.h; FxInfo.h includes it.
#include <stdio.h>
#include <stddef.h>
#include "Fx.h" // gFxManager: its m_pool (+0xac, 0xb126fc) is the effects memory pool

class FxInfo_c { // vtable 0x8a4180, 0x18 bytes with its curve data
public:
    virtual ~FxInfo_c() {}
    virtual void Load(FILE* f, int version) = 0;
    virtual void GetValue(float time, float sysTime, float dt, float life, bool flag, void* out) = 0;
    // C4291 is expected: no matching delete, the original also unwinds with the global operator delete
    static void* operator new(size_t size) { return gFxManager.m_pool.GetMem(size, 4); }
    unsigned short m_type; // +0x4 0x1000 emitter, 0x2000 movement, 0x4000/0x8000 render infos
    unsigned char m_flag;  // +0x6 (the "%s %d" line after 0x2000+ keywords)
};
