#pragma once
// Car recordings (carrec<n>.rrr) and their playback. Names from gta-reversed (CVehicleRecording, CPath,
// CVehicleStateEachFrame), layouts and addresses checked against the code in unit_458e20.cpp (the gta-reversed
// addresses are for v1.0 and do not apply: the arrays here are 0x77a00 higher).
#include "Vector.h"

struct CVehicle;

// one recorded frame (0x20 bytes): time in ms, velocity, orientation, controls and position
struct CVehicleStateEachFrame {
    unsigned time;               // +0x0 (gta-reversed m_nTime)
    short velocity[3];           // +0x4
    signed char right[3], forward[3]; // +0xa (the matrix's right and top, /127)
    signed char steer, accelerator, brake; // +0x10
    unsigned char handbrake;     // +0x13
    CVector pos;                 // +0x14
};
typedef char CVehicleStateEachFrame_size_check[sizeof(CVehicleStateEachFrame) == 0x20 || sizeof(void*) != 4 ? 1 : -1];

// one recording slot (0x10 bytes), 475 of them (gStreamingArray); streaming id 0x649b + index
struct CPath {
    int m_nNumber;       // +0x0 the file number
    void* m_pData;       // +0x4 the loaded frames (CVehicleStateEachFrame[]), 0 when not loaded
    int m_nSize;         // +0x8 byte size
    char m_nRefCount;    // +0xc playbacks using it
    char pad_d[3];
};
typedef char CPath_size_check[sizeof(CPath) == 0x10 || sizeof(void*) != 4 ? 1 : -1];

extern CPath gStreamingArray[475];       // 0x9f5280 (gta-reversed StreamingArray)
extern int gNumPlayBackFiles;            // 0x9f7030 (gta-reversed NumPlayBackFiles)
extern char gUseCarAI[16];               // 0x9f50c0 (gta-reversed bUseCarAI)
extern char gPlaybackPaused[16];         // 0x9f50d0 (gta-reversed bPlaybackPaused): the slot's time stands still
extern char gPlaybackLooped[16];         // 0x9f50e0 (gta-reversed bPlaybackLooped)
extern char gPlaybackGoingOn[16];        // 0x9f50f0 (gta-reversed bPlaybackGoingOn)
extern float gPlaybackSpeed[16];         // 0x9f5100 (gta-reversed PlaybackSpeed)
extern float gPlaybackRunningTime[16];   // 0x9f5140 (gta-reversed PlaybackRunningTime)
extern int gPlaybackBufferSize[16];      // 0x9f5180 (gta-reversed PlaybackBufferSize)
extern unsigned gPlaybackIndex[16];      // 0x9f51c0 (gta-reversed PlaybackIndex): the byte offset of the current frame
extern CVehicleStateEachFrame* gPlaybackBuffer[16]; // 0x9f5200 (gta-reversed pPlaybackBuffer)
extern CVehicle* gVehicleForPlayback[16];   // 0x9f5240 (gta-reversed pVehicleForPlayback)
extern int gPlayBackStreamingIndex[16];  // 0x9f5070 (gta-reversed PlayBackStreamingIndex): the recording of each slot
