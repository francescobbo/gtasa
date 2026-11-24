// AEWaveDecoder.cpp (name inferred from class), 0x50e7b0-0x50e9b7: CAEWaveDecoder (RTTI .?AVCAEWaveDecoder@@, vtable 0x8ad6e4).
// Data: double 44.0 at 0x8ad708, right after the vtable.
#include "AEDataStream.h"
#include "AEStreamingDecoder.h"

// Standard RIFF/WAVE header (44 bytes); field names from the WAV format.
struct tWavHeader {
    char     riff[4];        // +0x00
    unsigned riffSize;       // +0x04
    char     wave[4];        // +0x08
    char     fmt[4];         // +0x0c
    unsigned fmtSize;        // +0x10
    short    format;         // +0x14
    short    numChannels;    // +0x16
    unsigned sampleRate;     // +0x18
    unsigned byteRate;       // +0x1c
    short    blockAlign;     // +0x20
    short    bitsPerSample;  // +0x22
    char     data[4];        // +0x24
    unsigned dataSize;       // +0x28
};

class CAEWaveDecoder : public CAEStreamingDecoder {
public:
    CAEWaveDecoder(CAEDataStream* stream);
    bool     Initialise();
    unsigned FillBuffer(void* buf, unsigned size);
    int      GetStreamLengthMs();
    int      GetStreamPlayTimeMs();
    void     SetCursor(unsigned ms);
    int      GetSampleRate();
    ~CAEWaveDecoder();
    int      GetStreamID();

    bool           field_8;  // +0x8  header valid / initialised
    CAEDataStream* field_c;  // +0xc
    tWavHeader     m_header; // +0x10
};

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
