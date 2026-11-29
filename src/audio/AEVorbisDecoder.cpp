// AEVorbisDecoder.cpp (name inferred from class), 0x50e040-0x50e3d3: CAEVorbisDecoder (RTTI .?AVCAEVorbisDecoder@@, vtable 0x8ad6b8).
// 15 annotated functions match (Initialise via an unidiomatic aggregate, see there).
// TODO: unreferenced 0x50e3d0 (`ret 8`), owner unknown.
#include "AEDataStream.h"
#include "AEStreamingDecoder.h"
#include "vorbisfile_min.h"
#include "AEVorbisDecoder.h"

// 0x50e040
CAEVorbisDecoder::~CAEVorbisDecoder() {
    if (m_pFile) {
        ov_clear(m_pFile);
        delete m_pFile;
    }
}

void* operator_new_8535ae(unsigned size); // 0x8535ae
// 0x50e0b0 target: ?GetStreamID@CAEDataStream@@QAEHXZ

// 0x50e0c0
inline int CAEVorbisDecoder::GetStreamID() { return field_20->GetStreamID(); }

// 0x50e0d0
unsigned CAEVorbisDecoder::FillBuffer(void* buf, unsigned size) {
    unsigned done = 0;
    int bitstream = -1;
    while (done < size) {
        long n = ov_read(m_pFile, (char*)buf + done, size - done, 0, 2, 1, &bitstream);
        if (n <= 0)
            break;
        done += n;
    }
    return done;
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
    m_pFile = (OggVorbis_File*)operator_new_8535ae(sizeof(OggVorbis_File));
    if (ov_open_callbacks(field_20, m_pFile, zero.ptr, zero.count, m_callbacks) == 0) {
        m_pInfo = ov_info(m_pFile, -1);
        field_1c = true;
        field_28 = (int)(ov_time_total(m_pFile, -1) * 1000.0);
        bool result = !(field_1d != zero.flag && GetStreamLengthMs() < 7000);
        if (!result)
            field_1c = zero.flag;
        return result;
    }
    return zero.flag;
}

// 0x50e1d0
int CAEVorbisDecoder::GetSampleRate() {
    if (field_1c)
        return m_pInfo->rate;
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
    if (!field_1c)
        return -1;
    return field_28;
}

// 0x50e290
int CAEVorbisDecoder::GetStreamPlayTimeMs() {
    if (!field_1c)
        return -1;
    return (int)(ov_time_tell(m_pFile) * 1000.0);
}

// 0x50e2c0
void CAEVorbisDecoder::SetCursor(unsigned ms) {
    if (field_1c)
        ov_time_seek_page(m_pFile, (float)ms / 1000.0);
}

// 0x50e300
CAEVorbisDecoder::CAEVorbisDecoder(CAEDataStream* stream, bool checkLength) : CAEStreamingDecoder(stream) {
    field_20 = stream;
    field_1c = false;
    m_pInfo = NULL;
    field_1d = checkLength;
    m_pFile = NULL;
    m_callbacks.read_func = ReadCallback;
    m_callbacks.close_func = CloseCallback;
    m_callbacks.seek_func = SeekCallback;
    m_callbacks.tell_func = TellCallback;
}

// 0x50e350 target: ??_GCAEVorbisDecoder@@UAEPAXI@Z
