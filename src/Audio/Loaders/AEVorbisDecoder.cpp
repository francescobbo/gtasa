// AEVorbisDecoder.cpp (name inferred from class), 0x50e040-0x50e3d3: CAEVorbisDecoder (RTTI .?AVCAEVorbisDecoder@@, vtable 0x8ad6b8).
// 15 annotated functions match (Initialise via an unidiomatic aggregate, see there).
// TODO: unreferenced 0x50e3d0 (`ret 8`), owner unknown.
#include "AEDataStream.h"
#include "AEStreamingDecoder.h"
#include "vorbisfile_min.h"
#include "AEVorbisDecoder.h"

// 0x50e040
CAEVorbisDecoder::~CAEVorbisDecoder() {
    if (m_pVorbisFileHandle) {
        ov_clear(m_pVorbisFileHandle);
        delete m_pVorbisFileHandle;
    }
}

void* operator_new_8535ae(unsigned size); // 0x8535ae
// 0x50e0b0 target: ?GetStreamID@CAEDataStream@@QAEHXZ

// 0x50e0c0
inline int CAEVorbisDecoder::GetStreamID() { return m_pDataStreamCopy->GetStreamID(); }

// 0x50e0d0
unsigned CAEVorbisDecoder::FillBuffer(void* buffer, unsigned size) {
    unsigned bytesWritten = 0;
    int bitstream = -1;
    while (bytesWritten < size) {
        long bytesRead = ov_read(m_pVorbisFileHandle, (char*)buffer + bytesWritten, size - bytesWritten, 0, 2, 1, &bitstream);
        if (bytesRead <= 0)
            break;
        bytesWritten += bytesRead;
    }
    return bytesWritten;
}

// Matches, but unidiomatic: the zero-initialised aggregate forces the original's shared
// zero register (ebx). The real source probably looked different – revisit when we
// understand what produces that allocation naturally.
// 0x50e130
bool CAEVorbisDecoder::Initialise() {
    struct {
        char* ptr;
        long count;
        bool flag;
    } zero = {};
    m_pVorbisFileHandle = (OggVorbis_File*)operator_new_8535ae(sizeof(OggVorbis_File));
    if (ov_open_callbacks(m_pDataStreamCopy, m_pVorbisFileHandle, zero.ptr, zero.count, m_sCallbacks) == 0) {
        m_pVorbisInfo = ov_info(m_pVorbisFileHandle, -1);
        m_bInitialised = true;
        m_nLengthMs = (int)(ov_time_total(m_pVorbisFileHandle, -1) * 1000.0);
        bool result = !(m_bIsUserTrack != zero.flag && GetStreamLengthMs() < 7000);
        if (!result)
            m_bInitialised = zero.flag;
        return result;
    }
    return zero.flag;
}

// 0x50e1d0
int CAEVorbisDecoder::GetSampleRate() {
    if (m_bInitialised)
        return m_pVorbisInfo->rate;
    return -1;
}

// 0x50e1f0
static size_t ReadCallback(void* ptr, size_t size, size_t nmemb, void* datasource) {
    if (!datasource)
        return 0;
    return ((CAEDataStream*)datasource)->FillBuffer(ptr, size * nmemb) / size;
}

// 0x50e220
static int SeekCallback(void* datasource, ogg_int64_t offset, int whence) {
    if (!datasource)
        return -1;
    return ((CAEDataStream*)datasource)->Seek((long)offset, whence);
}

// 0x50e240
static int CloseCallback(void* datasource) {
    if (!datasource)
        return -1;
    return ((CAEDataStream*)datasource)->Close();
}

// 0x50e260
static long TellCallback(void* datasource) {
    if (!datasource)
        return -1;
    return ((CAEDataStream*)datasource)->GetCurrentPosition();
}

// 0x50e280
int CAEVorbisDecoder::GetStreamLengthMs() {
    if (!m_bInitialised)
        return -1;
    return m_nLengthMs;
}

// 0x50e290
int CAEVorbisDecoder::GetStreamPlayTimeMs() {
    if (!m_bInitialised)
        return -1;
    return (int)(ov_time_tell(m_pVorbisFileHandle) * 1000.0);
}

// 0x50e2c0
void CAEVorbisDecoder::SetCursor(unsigned timeMs) {
    if (m_bInitialised)
        ov_time_seek_page(m_pVorbisFileHandle, (float)timeMs / 1000.0);
}

// 0x50e300
CAEVorbisDecoder::CAEVorbisDecoder(CAEDataStream* stream, bool userTrack) : CAEStreamingDecoder(stream) {
    m_pDataStreamCopy = stream;
    m_bInitialised = false;
    m_pVorbisInfo = NULL;
    m_bIsUserTrack = userTrack;
    m_pVorbisFileHandle = NULL;
    m_sCallbacks.read_func = ReadCallback;
    m_sCallbacks.close_func = CloseCallback;
    m_sCallbacks.seek_func = SeekCallback;
    m_sCallbacks.tell_func = TellCallback;
}

// 0x50e350 target: ??_GCAEVorbisDecoder@@UAEPAXI@Z
