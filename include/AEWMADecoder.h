#pragma once
// RTTI: CAEWMADecoder (base CAEStreamingDecoder). Layout from the matched code in src/audio/AEWMADecoder.cpp;
// size 0x20038 from the operator new in the user-track/stream openers (0x4ffa40, 0x4fe820).
#include <windows.h>
#include <wmsdk.h>
#include "AEStreamingDecoder.h"

class CAEWMADecoder : public CAEStreamingDecoder {
public:
    CAEWMADecoder(CAEDataStream* stream);
    bool     Initialise();
    unsigned FillBuffer(void* buf, unsigned size);
    int      GetStreamLengthMs();
    int      GetStreamPlayTimeMs();
    void     SetCursor(unsigned ms);
    int      GetSampleRate();
    ~CAEWMADecoder();
    int      GetStreamID();

    HRESULT     FindAudioStream(IWMProfile* pProfile);
    static bool LoadLibrary_512720();
    static void FreeLibrary_5127a0();

    bool           m_bInitialised;         // +0x8
    QWORD          m_sampleTime;           // +0x10 last GetNextSample time (100 ns)
    QWORD          m_sampleDuration;       // +0x18
    unsigned char  m_buffer[0x20000];      // +0x20 leftover sample bytes
    unsigned       m_bufferedBytes;        // +0x20020
    WORD           m_streamNum;            // +0x20024
    int            m_sampleRate;           // +0x20028
    int            m_lengthMs;             // +0x2002c
    IWMSyncReader* m_pReader;              // +0x20030
};

static_assert(sizeof(CAEWMADecoder) == 0x20038, "CAEWMADecoder size");
