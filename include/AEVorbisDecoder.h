#pragma once
// RTTI: CAEVorbisDecoder (base CAEStreamingDecoder). Layout from the matched code in src/audio/AEVorbisDecoder.cpp;
// size 0x2c from the operator new in the user-track/stream openers (0x4ffa40, 0x4fe820).
#include "AEStreamingDecoder.h"
#include "vorbisfile_min.h"

class CAEVorbisDecoder : public CAEStreamingDecoder {
public:
    CAEVorbisDecoder(CAEDataStream* stream, bool checkLength);
    bool     Initialise();
    unsigned FillBuffer(void* buf, unsigned size);
    int      GetStreamLengthMs();
    int      GetStreamPlayTimeMs();
    void     SetCursor(unsigned ms);
    int      GetSampleRate();
    ~CAEVorbisDecoder();
    int      GetStreamID();

    ov_callbacks    m_callbacks; // +0x08
    OggVorbis_File* m_pFile;     // +0x18
    bool            field_1c;    // +0x1c initialised
    bool            field_1d;    // +0x1d ctor arg: reject streams shorter than 7 s
    CAEDataStream*  field_20;    // +0x20
    vorbis_info*    m_pInfo;     // +0x24
    int             field_28;    // +0x28 length in ms
};

static_assert(sizeof(CAEVorbisDecoder) == 0x2c, "CAEVorbisDecoder size");
