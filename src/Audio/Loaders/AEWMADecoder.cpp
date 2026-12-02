// AEWMADecoder.cpp (name inferred from class), 0x512320-0x512af7: CAEWMADecoder (RTTI .?AVCAEWMADecoder@@, vtable 0x8ad7ac).
// Data after the vtable: "WMCreateSyncReader" 0x8ad7d0, "wmvcore.dll" 0x8ad7e4, L"Duration" 0x8ad7f0.
// Windows Media is loaded at runtime (the exe does not import wmvcore.dll).
#include <windows.h>
#include <wmsdk.h>
#include "AEDataStream.h"
#include "AEStreamingDecoder.h"
#include "AEWMADecoder.h"

// 0x778660 / 0x778680 (other unit): thin wrappers around malloc / free (second arg unused).
void* Malloc_778660(size_t size, int hint);
void  Free_778680(void* p);

typedef HRESULT(STDMETHODCALLTYPE* tWMCreateSyncReader)(IUnknown*, DWORD, IWMSyncReader**);
static HMODULE             g_hWMVCore;            // 0xbfb098
static tWMCreateSyncReader g_pWMCreateSyncReader; // 0xbfb09c

// 0x512320
CAEWMADecoder::CAEWMADecoder(CAEDataStream* stream) : CAEStreamingDecoder(stream) {
    m_bInitialised = false;
    m_nBufferedBytes = 0;
}

// 0x512350
int CAEWMADecoder::GetStreamID() { return m_dataStream->m_nTrackId; }

// 0x512360
CAEWMADecoder::~CAEWMADecoder() {
    if (m_bInitialised) {
        m_pReader->Close();
        m_pReader->Release();
    }
}

// 0x5123d0
unsigned CAEWMADecoder::FillBuffer(void* buffer, unsigned size) {
    unsigned bytesRemaining = size;
    INSSBuffer* pSample = NULL;
    DWORD flags = 0;
    DWORD outputNum = 0;
    WORD streamNum = 0;
    DWORD length = 0;
    unsigned bytesWritten = 0;
    BYTE* pData = NULL;
    HRESULT hr = S_OK;

    if (m_nBufferedBytes > 0 && m_nBufferedBytes < size) {
        memcpy(buffer, m_buffer, m_nBufferedBytes);
        bytesWritten = m_nBufferedBytes;
        m_nBufferedBytes = 0;
    } else if (m_nBufferedBytes > 0) {
        memcpy(buffer, m_buffer, size);
        bytesWritten = size;
        memcpy(m_buffer, m_buffer + size, m_nBufferedBytes - size);
        m_nBufferedBytes -= size;
    }
    while (SUCCEEDED(hr) && bytesWritten < size) {
        hr = m_pReader->GetNextSample(m_nStreamNumber, &pSample, &m_nSampleTime, &m_nSampleDuration, &flags, &outputNum,
                                      &streamNum);
        if (FAILED(hr))
            break;
        if (m_nStreamNumber != streamNum)
            continue;
        bytesRemaining = size - bytesWritten;
        pSample->GetBufferAndLength(&pData, &length);
        unsigned bytesToCopy = length;
        if (length >= bytesRemaining)
            bytesToCopy = bytesRemaining;
        memcpy((char*)buffer + bytesWritten, pData, bytesToCopy);
        if (length > bytesRemaining) {
            m_nBufferedBytes = length - bytesRemaining;
            if (m_nBufferedBytes > sizeof(m_buffer))
                m_nBufferedBytes = sizeof(m_buffer);
            memcpy(m_buffer, pData + bytesRemaining, m_nBufferedBytes);
        } else {
            m_nBufferedBytes = 0;
        }
        // The repeated bound check gives bytesRemaining esi. MSVC folds it into one compare and branch.
        if (bytesRemaining > length)
            bytesRemaining = length <= bytesRemaining ? length : bytesRemaining;
        bytesWritten += bytesRemaining;
        pSample->Release();
    }
    return bytesWritten;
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
    m_nStreamNumber = 0;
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
            m_nStreamNumber = num;
            break;
        }
        if (pConfig)
            pConfig->Release();
        pConfig = NULL;
    }
    if (m_nStreamNumber == 0)
        hr = E_INVALIDARG;
    return hr;
}

// 0x512650
int CAEWMADecoder::GetSampleRate() {
    if (m_bInitialised)
        return m_nSampleRate;
    return -1;
}

// 0x512670
int CAEWMADecoder::GetStreamLengthMs() {
    if (m_bInitialised)
        return m_nLengthMs;
    return -1;
}

// 0x512690
int CAEWMADecoder::GetStreamPlayTimeMs() {
    if (m_bInitialised)
        return (int)((double)(m_nSampleDuration + m_nSampleTime) / 10000.0);
    return -1;
}

// 0x5126f0
void CAEWMADecoder::SetCursor(unsigned timeMs) {
    if (m_bInitialised)
        m_pReader->SetRange(timeMs * 10000, 0);
}

// 0x512720
bool CAEWMADecoder::InitLibrary() {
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
void CAEWMADecoder::Shutdown() {
    if (g_pWMCreateSyncReader) {
        FreeLibrary(g_hWMVCore);
        g_pWMCreateSyncReader = NULL;
    }
}

// Unreferenced; inlined into Initialise.
// 0x5127c0
HRESULT CreateWindowsMediaSyncReader(IUnknown* pUnkCert, DWORD dwRights, IWMSyncReader** ppSyncReader) {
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
    if (SUCCEEDED(CreateWindowsMediaSyncReader(NULL, 0, &m_pReader))) {
        if (SUCCEEDED(m_pReader->OpenStream((IStream*)m_dataStream))) {
            if (SUCCEEDED(m_pReader->QueryInterface(IID_IWMProfile, (void**)&pProfile))) {
                HRESULT hr = FindAudioStream(pProfile);
                if (pProfile)
                    pProfile->Release();
                pProfile = NULL;
                if (SUCCEEDED(hr)) {
                    m_pReader->SetStreamsSelected(1, &m_nStreamNumber, &selection);
                    m_pReader->SetReadStreamSamples(m_nStreamNumber, FALSE);
                    m_pReader->SetRange(0, 0);
                    DWORD outputNum;
                    m_pReader->GetOutputNumberForStream(m_nStreamNumber, &outputNum);
                    IWMOutputMediaProps* pProps;
                    if (SUCCEEDED(m_pReader->GetOutputProps(outputNum, &pProps))) {
                        DWORD cbType;
                        pProps->GetMediaType(NULL, &cbType);
                        WM_MEDIA_TYPE* pType = (WM_MEDIA_TYPE*)Malloc_778660(cbType, 0);
                        pProps->GetMediaType(pType, &cbType);
                        WAVEFORMATEX* pFormat = (WAVEFORMATEX*)pType->pbFormat;
                        if (pFormat && pFormat->nChannels == 2 && pFormat->wBitsPerSample == 16) {
                            m_nSampleRate = pFormat->nSamplesPerSec;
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
                                m_nLengthMs = (int)(duration / 10000);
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
