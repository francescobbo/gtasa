// AEStreamingDecoder.cpp (name inferred from class), 0x4fe340-0x4fe3e0: CAEStreamingDecoder (RTTI .?AVCAEStreamingDecoder@@, vtable 0x8a9104).
// Slot 8 (0x4f2a70) lives in another object: probably an inline function from the header.
#include "AEDataStream.h"
#include "AEStreamingDecoder.h"
#include <stddef.h>

// 0x4fe340
CAEStreamingDecoder::CAEStreamingDecoder(CAEDataStream* stream) {
    m_dataStream = stream;
    if (stream)
        stream->Initialise();
}

// 0x4fe370
CAEStreamingDecoder::~CAEStreamingDecoder() {
    if (m_dataStream) {
        delete m_dataStream;
        m_dataStream = NULL;
    }
}

// 0x4fe3a0 target: ??_GCAEStreamingDecoder@@UAEPAXI@Z
