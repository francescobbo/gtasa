#pragma once
// RTTI: CAEWMADecoder (base CAEStreamingDecoder). Layout from the matched code in src/Audio/Loaders/AEWMADecoder.cpp;
// size 0x20038 from the operator new in the user-track/stream openers (0x4ffa40, 0x4fe820).
#include <windows.h>
#include <wmsdk.h>
#include "AEStreamingDecoder.h"

class CAEWMADecoder : public CAEStreamingDecoder {
public:
    CAEWMADecoder(CAEDataStream* stream);
    bool     Initialise();
    unsigned FillBuffer(void* buffer, unsigned size);
    int      GetStreamLengthMs();
    int      GetStreamPlayTimeMs();
    void     SetCursor(unsigned timeMs);
    int      GetSampleRate();
    ~CAEWMADecoder();
    int      GetStreamID();

    HRESULT     FindAudioStream(IWMProfile* pProfile);
    static bool InitLibrary();
    static void Shutdown();

    bool           m_bInitialised;         // +0x8
    QWORD          m_nSampleTime;          // +0x10 last GetNextSample time (100 ns)
    QWORD          m_nSampleDuration;      // +0x18
    unsigned char  m_buffer[0x20000];      // +0x20 leftover sample bytes
    unsigned       m_nBufferedBytes;       // +0x20020
    WORD           m_nStreamNumber;        // +0x20024
    int            m_nSampleRate;          // +0x20028
    int            m_nLengthMs;            // +0x2002c
    IWMSyncReader* m_pReader;              // +0x20030
};

static_assert(sizeof(CAEWMADecoder) == 0x20038 || sizeof(void*) != 4, "CAEWMADecoder size");
