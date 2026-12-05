#pragma once
// CAnimHier: an animation hierarchy (0x18 bytes, array at 0xbc6130; sequences +4). Moved from unit_4d9422.cpp, which defines its methods.
#include "AnimSeq.h"
class CAnimHier {
public:
    __declspec(noinline) void SetName(const char* n);   // 0x4d9630
    __declspec(noinline) void RemoveQuaternionFlips();  // 0x4d9980
    CAnimSeq* FindSequenceByName(const char* name); // 0x4d95e0
    void CalcTotalTime();                               // 0x4d9650
    __declspec(noinline) char* AllocSequenceBlock(bool compressed);
    void Uncompress();
    void RemoveUncompressedData();
    void CalcTotalTimeCompressed();
    void Compress_4d9b70();
    bool MoveMemory_4d9cc0();
    void Func_4d9d70();
    __declspec(noinline) void Func_4d9e50(); // 0x4d9e50
    void Func_4d9db0();                      // 0x4d9db0
    CAnimSeq* Func_4d8aa0(int a0);           // 0x4d8aa0 &seqs[a0]
    void Func_4dd8c0(int a0);                // 0x4dd8c0
    void Func_4dd920(int a0);                // 0x4dd920
    void Func_4dd930(short a0);              // 0x4dd930
    void Func_4dd940(CAnimSeq* a0);      // 0x4dd940
    void Func_4dd950(char a0);               // 0x4dd950
    void Func_4dd970(char a0);               // 0x4dd970
    void Func_4dd990(void* a0);              // 0x4dd990
    unsigned hash;
    CAnimSeq* seqs;
    short numSeqs;
    char compressed, field_b;
    int block;
    float totalTime;
    void* field_14;
};
typedef char CAnimHier_size_check[sizeof(CAnimHier) == 0x18 || sizeof(void*) != 4 ? 1 : -1];
extern CAnimHier gAnimations[]; // 0xbc6130
