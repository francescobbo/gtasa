#pragma once
// The header of the SCM's mission segment (the code after the second jump, read by ReadMissionInfo 0x48bcd0):
// integers and shorts only, as in the file.
struct CMissionSegmentHeader {
    int mainScriptSize;       // +0x0
    int largestMission;       // +0x4
    short numMissions;        // +0x8
    unsigned short numExclusive; // +0xa
    int largestExclusive;     // +0xc
    int missionOffsets[200];  // +0x10 one per mission (the global they are copied to holds 200)
};
typedef char CMissionSegmentHeader_size_check[sizeof(CMissionSegmentHeader) == 0x330 || sizeof(void*) != 4 ? 1 : -1];
