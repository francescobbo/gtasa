#pragma once
// Streaming info (0x14 bytes per model id, 26316 at 0x95c8a0): list links next +0 / prev +2, next on cd +4,
// flags +6, img +7, cd offset +8, cd size +0xc, load state +0x10.
struct CStreamingInfo_407 {
    int GetFlags(int mask); // 0x407260
    void Init();
    __declspec(noinline) void AddToList(CStreamingInfo_407* head); // 0x407660
    bool GetCdPosnAndSize(int* pos, int* size);                    // 0x407780
    void SetCdPosnAndSize(int pos, int size);                      // 0x4077c0
    short next, prev, nextOnCd;
    unsigned char flags, img;
    int cdOffset, cdSize;
    unsigned char loadState;
    char pad[3];
};
