// AEWaveDecoder.cpp (name inferred from class), 0x50e7b0-0x50e9b7: CAEWaveDecoder (RTTI .?AVCAEWaveDecoder@@, vtable 0x8ad6e4).
// Data: double 44.0 at 0x8ad708, right after the vtable.
#include "AEDataStream.h"
#include "AEStreamingDecoder.h"
#include "AEWaveDecoder.h"

// 0x50e7b0
CAEWaveDecoder::CAEWaveDecoder(CAEDataStream* stream) : CAEStreamingDecoder(stream) {
    field_c = stream;
    field_8 = false;
}

// 0x50e7e0
int CAEWaveDecoder::GetStreamID() { return field_c->field_1c; }

// 0x50e7f0
CAEWaveDecoder::~CAEWaveDecoder() {}

// 0x50e800
unsigned CAEWaveDecoder::FillBuffer(void* buf, unsigned size) { return field_c->FillBuffer(buf, size); }

// 0x50e810
bool CAEWaveDecoder::Initialise() {
    field_8 = false;
    if (field_c->FillBuffer(&m_header, sizeof(m_header)) == sizeof(m_header)
        && m_header.bitsPerSample == 16 && m_header.numChannels == 2) {
        field_8 = true;
        if (GetStreamLengthMs() < 7000)
            field_8 = false;
    }
    return field_8;
}

// 0x50e860
int CAEWaveDecoder::GetSampleRate() {
    if (field_8)
        return m_header.sampleRate;
    return -1;
}

// 0x50e870
int CAEWaveDecoder::GetStreamLengthMs() {
    if (field_8)
        return (int)((float)m_header.dataSize / (float)(m_header.sampleRate * 4) * 1000.0);
    return -1;
}

// 0x50e8c0
int CAEWaveDecoder::GetStreamPlayTimeMs() {
    if (field_8)
        return (int)((float)(field_c->GetCurrentPosition() - 44) / (float)(m_header.sampleRate * 4) * 1000.0);
    return -1;
}

// 0x50e920
void CAEWaveDecoder::SetCursor(unsigned ms) {
    if (field_8) {
        int pos = (int)((float)(m_header.sampleRate * 4) * ((float)ms / 1000.0) + 44.0);
        field_c->Seek(pos + pos % 2, 0);
    }
}

// 0x50e990 target: ??_GCAEWaveDecoder@@UAEPAXI@Z
// (scalar deleting destructor: compiler-generated from the virtual dtor)
