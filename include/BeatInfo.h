#pragma once
// The beats of the playing radio track around its play position. Names: Android Audio/IOPAudioRPC.h.
struct tBeatInfoBeat {
    int Time; // +0x0 relative to the play position
    int Type; // +0x4
};
struct tBeatInfo {
    tBeatInfoBeat BeatWindow[20]; // +0x0 10 passed, then 10 coming
    int bBeatInfoPresent;         // +0xa0
    int BeatTypeThisFrame;        // +0xa4
    int BeatNumber;               // +0xa8
};
typedef char tBeatInfo_size_check[sizeof(tBeatInfo) == 0xac ? 1 : -1];
