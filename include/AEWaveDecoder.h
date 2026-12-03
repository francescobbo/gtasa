#pragma once
// RTTI: CAEWaveDecoder (base CAEStreamingDecoder). Layout from the matched code in src/Audio/Loaders/AEWaveDecoder.cpp;
// size 0x3c from the operator new in the user-track/stream openers (0x4ffa40, 0x4fe820).
#include "AEStreamingDecoder.h"

// Standard RIFF/WAVE header (44 bytes); field names from the WAV format.
struct tWavHeader {
    char     riff[4];                      // +0x00
    unsigned riffSize;                     // +0x04
    char     wave[4];                      // +0x08
    char     fmt[4];                       // +0x0c
    unsigned fmtSize;                      // +0x10
    short    format;                       // +0x14
    short    numChannels;                  // +0x16
    unsigned sampleRate;                   // +0x18
    unsigned byteRate;                     // +0x1c
    short    blockAlign;                   // +0x20
    short    bitsPerSample;                // +0x22
    char     data[4];                      // +0x24
    unsigned dataSize;                     // +0x28
};

class CAEWaveDecoder : public CAEStreamingDecoder {
public:
    CAEWaveDecoder(CAEDataStream* stream);
    bool     Initialise();
    unsigned FillBuffer(void* buffer, unsigned size);
    int      GetStreamLengthMs();
    int      GetStreamPlayTimeMs();
    void     SetCursor(unsigned timeMs);
    int      GetSampleRate();
    ~CAEWaveDecoder();
    int      GetStreamID();

    bool           m_bInitialised;         // +0x8  header valid / initialised
    CAEDataStream* m_pDataStreamCopy;      // +0xc
    tWavHeader     m_header;               // +0x10
};

static_assert(sizeof(CAEWaveDecoder) == 0x3c || sizeof(void*) != 4, "CAEWaveDecoder size");
