#pragma once
// CStreamingInfo (same layout by behaviour)
// Streaming info (0x14 bytes per model id, 26316 at 0x95c8a0): list links next +0 / prev +2, next on cd +4,
// flags +6, img +7, cd offset +8, cd size +0xc, load state +0x10.
struct CStreamingInfo {
    int GetFlags(int mask); // 0x407260
    void Init();
    __declspec(noinline) void AddToList(CStreamingInfo* head); // 0x407660
    void RemoveFromList();                                     // 0x4076c0
    bool GetCdPosnAndSize(int* pos, int* size);                    // 0x407780
    void SetCdPosnAndSize(int pos, int size);                      // 0x4077c0
    void SetStatus(char status);  // 0x407220 sets loadState
    void ClearFlag(char flag);  // 0x407240 clears the bits flag in flags
    void SetFlag(char flag);  // 0x407250 sets the bits flag in flags
    void SetNextModelOnCd(short nextModel); // 0x407280 sets nextOnCd
    void SetCdImage(char image);  // 0x407290 sets img
    short next, prev, nextOnCd;
    unsigned char flags, img;
    int cdOffset, cdSize;
    unsigned char loadState;
    char pad[3];
};

extern CStreamingInfo gStreamingInfo[26316]; // 0x95c8a0 (0x95c8b0 = element 0's loadState)
extern CStreamingInfo* gStreamingInfoBase; // 0x9dd090: ids count from here
extern CStreamingInfo* gRequestedListHead; // 0x95c840
extern CStreamingInfo* gRequestedListTail; // 0x95c83c
extern char* gStreamingBuffers[2];             // 0x95c890 (+0x95c894)
