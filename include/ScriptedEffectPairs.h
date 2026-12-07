#pragma once
// The record of one script 2d effect (0x94 bytes, gScrRecB_cc79d8[i] in src/unit_7296c0.cpp; 64 of them).
// Names from gta-reversed (CScriptedEffectPair, CScriptedEffectPairs: Effects[2], Pairs[4], NumPairs, with the same
// sizes), paired by offset and by the -1 defaults of the ctor below.
struct CScriptedEffectPair { // 0x24 bytes
    struct {
        int Effect;          // +0x0 / +0x10 index of the effect
        int WaitingTask;     // +0x4 / +0x14 task sequence index
        int PartnerTask;     // +0x8 / +0x18 task sequence index
        int PartnerUseMode;  // +0xc / +0x1c use mode (-1: none)
    } Effects[2];
    char UsePartnerImmediately; // +0x20
    char pad_21[3];
    CScriptedEffectPair();  // 0x729f60 (every index -1 except Effects[1].PartnerTask; UsePartnerImmediately 0)
    ~CScriptedEffectPair(); // 0x7296c0 (empty)
};
typedef char CScriptedEffectPair_size_check[sizeof(CScriptedEffectPair) == 0x24 || sizeof(void*) != 4 ? 1 : -1];

struct CScriptedEffectPairs { // 0x94 bytes
    int NumPairs;                // +0x0 entries of Pairs in use
    CScriptedEffectPair Pairs[4]; // +0x4
    CScriptedEffectPairs();                          // 0x729f80 constructs Pairs[4], then Func_729740
    __declspec(noinline) void Func_729740();         // 0x729740 every pair back to its defaults, NumPairs 0
    void Add(const CScriptedEffectPair* pair); // 0x7297c0
};
typedef char CScriptedEffectPairs_size_check[sizeof(CScriptedEffectPairs) == 0x94 || sizeof(void*) != 4 ? 1 : -1];
