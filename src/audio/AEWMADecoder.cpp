// AEWMADecoder.cpp (name inferred from class), 0x512320-0x512af7: CAEWMADecoder (RTTI .?AVCAEWMADecoder@@, vtable 0x8ad7ac).
// Data after the vtable: "WMCreateSyncReader" 0x8ad7d0, "wmvcore.dll" 0x8ad7e4, L"Duration" 0x8ad7f0.
// Windows Media is loaded at runtime (the exe does not import wmvcore.dll).
#include <windows.h>
#include <wmsdk.h>
#include "AEDataStream.h"
#include "AEStreamingDecoder.h"

// 0x778660 / 0x778680 (other unit): thin wrappers around malloc / free (second arg unused).
void* Malloc_778660(size_t size, int hint);
void  Free_778680(void* p);

typedef HRESULT(STDMETHODCALLTYPE* tWMCreateSyncReader)(IUnknown*, DWORD, IWMSyncReader**);
static HMODULE             g_hWMVCore;            // 0xbfb098
static tWMCreateSyncReader g_pWMCreateSyncReader; // 0xbfb09c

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

// 0x512320
CAEWMADecoder::CAEWMADecoder(CAEDataStream* stream) : CAEStreamingDecoder(stream) {
    m_bInitialised = false;
    m_bufferedBytes = 0;
}

// 0x512350
int CAEWMADecoder::GetStreamID() { return field_4->field_1c; }

// 0x512360
CAEWMADecoder::~CAEWMADecoder() {
    if (m_bInitialised) {
        m_pReader->Close();
        m_pReader->Release();
    }
}

// Not matching yet: registers are right; only the first min's branch arms are swapped (3 instructions).
// 0x5123d0
unsigned CAEWMADecoder::FillBuffer(void* buf, unsigned size) {
    unsigned left = size;
    INSSBuffer* pSample = NULL;
    DWORD flags = 0;
    DWORD outputNum = 0;
    WORD streamNum = 0;
    DWORD length = 0;
    unsigned done = 0;
    BYTE* pData = NULL;
    HRESULT hr = S_OK;

    if (m_bufferedBytes > 0 && m_bufferedBytes < size) {
        memcpy(buf, m_buffer, m_bufferedBytes);
        done = m_bufferedBytes;
        m_bufferedBytes = 0;
    } else if (m_bufferedBytes > 0) {
        memcpy(buf, m_buffer, size);
        done = size;
        memcpy(m_buffer, m_buffer + size, m_bufferedBytes - size);
        m_bufferedBytes -= size;
    }
    while (SUCCEEDED(hr) && done < size) {
        hr = m_pReader->GetNextSample(m_streamNum, &pSample, &m_sampleTime, &m_sampleDuration, &flags, &outputNum,
                                      &streamNum);
        if (FAILED(hr))
            break;
        if (m_streamNum != streamNum)
            continue;
        left = size - done;
        pSample->GetBufferAndLength(&pData, &length);
        // Unidiomatic: min via a copy of `left` is what gives `left` esi and `this` edi (the plain
        // ternary loses esi to `this`), but it lays the min out with the arms the other way round.
        // `n = length; if (length >= left) n = left;` gives the original's layout and is one
        // `sink(left)` short of its registers (docs/matching-patterns.md, lever table).
        unsigned n = left;
        if (length < n)
            n = length;
        memcpy((char*)buf + done, pData, n);
        if (length > left) {
            m_bufferedBytes = length - left;
            if (m_bufferedBytes > sizeof(m_buffer))
                m_bufferedBytes = sizeof(m_buffer);
            memcpy(m_buffer, pData + left, m_bufferedBytes);
        } else {
            m_bufferedBytes = 0;
        }
        done += length < left ? length : left;
        pSample->Release();
    }
    return done;
}

// 0x512550
HRESULT CAEWMADecoder::FindAudioStream(IWMProfile* pProfile) {
    IWMStreamConfig* pConfig = NULL;
    DWORD count = 0;
    if (!pProfile)
        return E_INVALIDARG;
    HRESULT hr = pProfile->GetStreamCount(&count);
    if (FAILED(hr))
        return hr;
    m_streamNum = 0;
    for (DWORD i = 0; i < count; i++) {
        hr = pProfile->GetStream(i, &pConfig);
        if (FAILED(hr))
            break;
        WORD num = 0;
        hr = pConfig->GetStreamNumber(&num);
        if (FAILED(hr))
            break;
        GUID type;
        hr = pConfig->GetStreamType(&type);
        if (FAILED(hr))
            break;
        if (IsEqualGUID(WMMEDIATYPE_Audio, type)) {
            m_streamNum = num;
            break;
        }
        if (pConfig)
            pConfig->Release();
        pConfig = NULL;
    }
    if (m_streamNum == 0)
        hr = E_INVALIDARG;
    return hr;
}

// 0x512650
int CAEWMADecoder::GetSampleRate() {
    if (m_bInitialised)
        return m_sampleRate;
    return -1;
}

// 0x512670
int CAEWMADecoder::GetStreamLengthMs() {
    if (m_bInitialised)
        return m_lengthMs;
    return -1;
}

// 0x512690
int CAEWMADecoder::GetStreamPlayTimeMs() {
    if (m_bInitialised)
        return (int)((double)(m_sampleDuration + m_sampleTime) / 10000.0);
    return -1;
}

// 0x5126f0
void CAEWMADecoder::SetCursor(unsigned ms) {
    if (m_bInitialised)
        m_pReader->SetRange(ms * 10000, 0);
}

// 0x512720
bool CAEWMADecoder::LoadLibrary_512720() {
    if (!g_pWMCreateSyncReader) {
        g_hWMVCore = LoadLibraryA("wmvcore.dll");
        if (g_hWMVCore != INVALID_HANDLE_VALUE) {
            g_pWMCreateSyncReader = (tWMCreateSyncReader)GetProcAddress(g_hWMVCore, "WMCreateSyncReader");
            if (!g_pWMCreateSyncReader) {
                FreeLibrary(g_hWMVCore);
                return false;
            }
            IWMSyncReader* pReader;
            if (SUCCEEDED(g_pWMCreateSyncReader(NULL, 0, &pReader))) {
                pReader->Release();
                return true;
            }
            g_pWMCreateSyncReader = NULL;
        }
        return false;
    }
    return true;
}

// 0x5127a0
void CAEWMADecoder::FreeLibrary_5127a0() {
    if (g_pWMCreateSyncReader) {
        FreeLibrary(g_hWMVCore);
        g_pWMCreateSyncReader = NULL;
    }
}

// Unreferenced; inlined into Initialise.
// 0x5127c0
HRESULT CreateSyncReader_5127c0(IUnknown* pUnkCert, DWORD dwRights, IWMSyncReader** ppSyncReader) {
    if (!g_pWMCreateSyncReader)
        return E_UNEXPECTED;
    return g_pWMCreateSyncReader(pUnkCert, dwRights, ppSyncReader);
}

// 0x5127f0 target: ??_GCAEWMADecoder@@UAEPAXI@Z

// 0x512870
bool CAEWMADecoder::Initialise() {
    bool result = false;
    IWMProfile* pProfile = NULL;
    WMT_STREAM_SELECTION selection = WMT_ON;
    WMT_ATTR_DATATYPE type = WMT_TYPE_QWORD;
    CoInitialize(NULL);
    if (SUCCEEDED(CreateSyncReader_5127c0(NULL, 0, &m_pReader))) {
        if (SUCCEEDED(m_pReader->OpenStream((IStream*)field_4))) {
            if (SUCCEEDED(m_pReader->QueryInterface(IID_IWMProfile, (void**)&pProfile))) {
                HRESULT hr = FindAudioStream(pProfile);
                if (pProfile)
                    pProfile->Release();
                pProfile = NULL;
                if (SUCCEEDED(hr)) {
                    m_pReader->SetStreamsSelected(1, &m_streamNum, &selection);
                    m_pReader->SetReadStreamSamples(m_streamNum, FALSE);
                    m_pReader->SetRange(0, 0);
                    DWORD outputNum;
                    m_pReader->GetOutputNumberForStream(m_streamNum, &outputNum);
                    IWMOutputMediaProps* pProps;
                    if (SUCCEEDED(m_pReader->GetOutputProps(outputNum, &pProps))) {
                        DWORD cbType;
                        pProps->GetMediaType(NULL, &cbType);
                        WM_MEDIA_TYPE* pType = (WM_MEDIA_TYPE*)Malloc_778660(cbType, 0);
                        pProps->GetMediaType(pType, &cbType);
                        WAVEFORMATEX* pFormat = (WAVEFORMATEX*)pType->pbFormat;
                        if (pFormat && pFormat->nChannels == 2 && pFormat->wBitsPerSample == 16) {
                            m_sampleRate = pFormat->nSamplesPerSec;
                            IWMHeaderInfo3* pHeader;
                            if (SUCCEEDED(m_pReader->QueryInterface(IID_IWMHeaderInfo3, (void**)&pHeader))) {
                                WORD wCount;
                                DWORD cbLength = sizeof(QWORD);
                                pHeader->GetAttributeIndices(0, g_wszWMDuration, NULL, NULL, &wCount);
                                WORD* pIndices = new WORD[wCount];
                                pHeader->GetAttributeIndices(0, g_wszWMDuration, NULL, pIndices, &wCount);
                                QWORD duration;
                                pHeader->GetAttributeByIndexEx(0, pIndices[0], NULL, &wCount, &type, NULL,
                                                               (BYTE*)&duration, &cbLength);
                                m_lengthMs = (int)(duration / 10000);
                                delete[] pIndices;
                                pHeader->Release();
                                m_bInitialised = true;
                                if (GetStreamLengthMs() >= 7000)
                                    result = true;
                            }
                        }
                        Free_778680(pType);
                    }
                    pProps->Release();
                }
            }
        } else {
            if (m_pReader)
                m_pReader->Release();
            m_pReader = NULL;
        }
    }
    m_bInitialised = result;
    return result;
}
