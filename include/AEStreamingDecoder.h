#pragma once
// RTTI: CAEStreamingDecoder (vtable 0x8a9104): abstract, slots 0-5 and 7 are _purecall.
// Decoder operations agree with gta-reversed; slot 8 is a Steam addition.
#include "AEDataStream.h"

class CAEStreamingDecoder {
public:
    CAEStreamingDecoder(CAEDataStream* stream);                // 0x4fe340 (other unit)
    virtual bool Initialise() = 0;                             // slot 0
    virtual unsigned FillBuffer(void* buf, unsigned size) = 0; // slot 1
    virtual int GetStreamLengthMs() = 0;                       // slot 2
    virtual int GetStreamPlayTimeMs() = 0;                     // slot 3
    virtual void SetCursor(unsigned ms) = 0;                   // slot 4
    virtual int GetSampleRate() = 0;                           // slot 5
    virtual ~CAEStreamingDecoder();                            // slot 6, 0x4fe370 (other unit)
    virtual int GetStreamID() = 0;                             // slot 7
    // slot 8, 0x4f2a70: inline, emitted in AEQTDecoder.cpp (first user in link order)
    virtual void* GetTrackHeader() {
        if (m_dataStream) return m_dataStream->GetTrackHeader();
        return 0;
    }

    CAEDataStream* m_dataStream; // +0x4
};

typedef char CAEStreamingDecoder_size_check[sizeof(CAEStreamingDecoder) == 0x8 || sizeof(void*) != 4 ? 1 : -1];
