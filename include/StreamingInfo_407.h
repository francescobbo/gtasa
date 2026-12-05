#pragma once
// Streaming info (0x14 bytes per model id, 26316 at 0x95c8a0): list links next +0 / prev +2, next on cd +4,
// flags +6, img +7, cd offset +8, cd size +0xc, load state +0x10.
struct CStreamingInfo_407 {
    int GetFlags(int mask); // 0x407260
    void Init();
    __declspec(noinline) void AddToList(CStreamingInfo_407* head); // 0x407660
    bool GetCdPosnAndSize(int* pos, int* size);                    // 0x407780
    void SetCdPosnAndSize(int pos, int size);                      // 0x4077c0
    void Func_407220(char a0);  // 0x407220 sets loadState
    void Func_407240(char a0);  // 0x407240 clears the bits a0 in flags
    void Func_407250(char a0);  // 0x407250 sets the bits a0 in flags
    void Func_407280(short a0); // 0x407280 sets nextOnCd
    void Func_407290(char a0);  // 0x407290 sets img
    short next, prev, nextOnCd;
    unsigned char flags, img;
    int cdOffset, cdSize;
    unsigned char loadState;
    char pad[3];
};
