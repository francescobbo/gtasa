#pragma once
// RTTI: CAEVorbisDecoder (base CAEStreamingDecoder). Layout from the matched code in src/Audio/Loaders/AEVorbisDecoder.cpp;
// size 0x2c from the operator new in the user-track/stream openers (0x4ffa40, 0x4fe820).
#include "AEStreamingDecoder.h"
#include "vorbisfile_min.h"

class CAEVorbisDecoder : public CAEStreamingDecoder {
public:
    CAEVorbisDecoder(CAEDataStream* stream, bool userTrack);
    bool     Initialise();
    unsigned FillBuffer(void* buffer, unsigned size);
    int      GetStreamLengthMs();
    int      GetStreamPlayTimeMs();
    void     SetCursor(unsigned timeMs);
    int      GetSampleRate();
    ~CAEVorbisDecoder();
    int      GetStreamID();

    ov_callbacks    m_sCallbacks;          // +0x08
    OggVorbis_File* m_pVorbisFileHandle;   // +0x18
    bool            m_bInitialised;        // +0x1c initialised
    bool            m_bIsUserTrack;        // +0x1d ctor arg: reject streams shorter than 7 s
    CAEDataStream*  m_pDataStreamCopy;     // +0x20
    vorbis_info*    m_pVorbisInfo;         // +0x24
    int             m_nLengthMs;           // +0x28 length in milliseconds
};

static_assert(sizeof(CAEVorbisDecoder) == 0x2c || sizeof(void*) != 4, "CAEVorbisDecoder size");
