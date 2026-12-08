#pragma once
// CAnimBlendHierarchy: an animation (the exe's hierarchy of per-bone sequences), 0x18 bytes, array gAnimations at
// 0xbc6130; sequences +4. Name from gta-reversed (CAnimBlendHierarchy; layout agrees: hash, sequences, count,
// compressed flags, block id, total time, cache link). Was CAnimHier (include/AnimHier.h).
// Methods 0x4d9540-0x4d9e60: AnimBlendHierarchy.cpp; the small setters 0x4dd8c0-0x4dd990: Animation/AnimBlendAggregate.cpp.
#include "AnimBlendSequence.h"
class CAnimBlendHierarchy {
public:
    CAnimBlendHierarchy();                              // 0x4d95c0 (the static initializer's element constructor)
    ~CAnimBlendHierarchy();                             // 0x4d9e40 (jumps to RemoveAnimSequences)
    void SetName(const char* n);                        // 0x4d9630
    void RemoveQuaternionFlips();                       // 0x4d9980
    CAnimBlendSequence* FindSequenceByName(const char* name); // 0x4d95e0
    void CalcTotalTime();                               // 0x4d9650 (the original calls it from 0x4d9a90, 0x4df266, 0x4df610)
    char* AllocSequenceBlock(bool compressed);          // 0x4d99b0
    void* GetSequenceBlock_4d9a00();                    // 0x4d9a00 (no caller: inlined by its users)
    void Uncompress();
    void RemoveUncompressedData();
    void CalcTotalTimeCompressed();
    void Compress_4d9b70();
    bool MoveMemory_4d9cc0();
    void Func_4d9d70();
    void Func_4d9e50();                                 // 0x4d9e50
    void RemoveAnimSequences();                      // 0x4d9db0 (gta-reversed, by behaviour)
    CAnimBlendSequence* Func_4d8aa0(int a0); // 0x4d8aa0 &seqs[a0]
    void Func_4dd8c0(int a0);                // 0x4dd8c0
    void Func_4dd920(int a0);                // 0x4dd920
    void Func_4dd930(short a0);              // 0x4dd930
    void Func_4dd940(CAnimBlendSequence* a0); // 0x4dd940
    void Func_4dd950(char a0);               // 0x4dd950
    void Func_4dd970(char a0);               // 0x4dd970
    void Func_4dd990(void* a0);              // 0x4dd990
    unsigned hash;
    CAnimBlendSequence* seqs;
    short numSeqs;
    char compressed, field_b;
    int block;
    float totalTime;
    void* field_14;
};
typedef char CAnimBlendHierarchy_size_check[sizeof(CAnimBlendHierarchy) == 0x18 || sizeof(void*) != 4 ? 1 : -1];
extern CAnimBlendHierarchy gAnimations[2500]; // 0xbc6130 (the static initializer: 2500 entries, gta-reversed ms_aAnimations; the gap to 0xbd4b90 is 2500 * 0x18), but gFireMgr_bc9770 (CFireMgr, Routes.cpp) lies inside that range
