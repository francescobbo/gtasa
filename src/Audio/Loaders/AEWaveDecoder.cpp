// AEWaveDecoder.cpp (name inferred from class), 0x50e7b0-0x50e9b7: CAEWaveDecoder (RTTI .?AVCAEWaveDecoder@@, vtable 0x8ad6e4).
// Data: double 44.0 at 0x8ad708, right after the vtable.
#include "AEDataStream.h"
#include "AEStreamingDecoder.h"
#include "AEWaveDecoder.h"

// 0x50e7b0
CAEWaveDecoder::CAEWaveDecoder(CAEDataStream* stream) : CAEStreamingDecoder(stream) {
    m_pDataStreamCopy = stream;
    m_bInitialised = false;
}

// 0x50e7e0
int CAEWaveDecoder::GetStreamID() { return m_pDataStreamCopy->m_nTrackId; }

// 0x50e7f0
CAEWaveDecoder::~CAEWaveDecoder() {}

// 0x50e800
unsigned CAEWaveDecoder::FillBuffer(void* buffer, unsigned size) { return m_pDataStreamCopy->FillBuffer(buffer, size); }

// 0x50e810
bool CAEWaveDecoder::Initialise() {
    m_bInitialised = false;
    if (m_pDataStreamCopy->FillBuffer(&m_header, sizeof(m_header)) == sizeof(m_header)
        && m_header.bitsPerSample == 16 && m_header.numChannels == 2) {
        m_bInitialised = true;
        if (GetStreamLengthMs() < 7000)
            m_bInitialised = false;
    }
    return m_bInitialised;
}

// 0x50e860
int CAEWaveDecoder::GetSampleRate() {
    if (m_bInitialised)
        return m_header.sampleRate;
    return -1;
}

// 0x50e870
int CAEWaveDecoder::GetStreamLengthMs() {
    if (m_bInitialised)
        return (int)((float)m_header.dataSize / (float)(m_header.sampleRate * 4) * 1000.0);
    return -1;
}

// 0x50e8c0
int CAEWaveDecoder::GetStreamPlayTimeMs() {
    if (m_bInitialised)
        return (int)((float)(m_pDataStreamCopy->GetCurrentPosition() - 44) / (float)(m_header.sampleRate * 4) * 1000.0);
    return -1;
}

// 0x50e920
void CAEWaveDecoder::SetCursor(unsigned timeMs) {
    if (m_bInitialised) {
        int position = (int)((float)(m_header.sampleRate * 4) * ((float)timeMs / 1000.0) + 44.0);
        m_pDataStreamCopy->Seek(position + position % 2, 0);
    }
}

// 0x50e990 target: ??_GCAEWaveDecoder@@UAEPAXI@Z
// (scalar deleting destructor: compiler-generated from the virtual dtor)
