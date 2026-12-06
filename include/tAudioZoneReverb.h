#pragma once
// One row of the audio zone reverb table at 0x91d750 (8 bytes per zone, indexed by audio zone).
// environment: the EAX environment byte (GetReverbEnvironmentAndDepth, 0x4e2320, writes it through a char*).
// depth: the reverb depth as an int (read at row + 4 by the same function).
struct tAudioZoneReverb {
    char environment; // +0x0
    char field_1[3];  // +0x1 not read by the code
    int depth;        // +0x4
};
typedef char tAudioZoneReverb_size_check[sizeof(tAudioZoneReverb) == 8 || sizeof(void*) != 4 ? 1 : -1];
