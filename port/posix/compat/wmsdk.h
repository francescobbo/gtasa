// Windows Media Format SDK, only the WMA reader path AEWMADecoder uses (method order is ours).
#pragma once
#include "objbase.h"
#include "mmsystem.h"

typedef QWORD QWORD_;
typedef GUID WMT_GUID_;
typedef enum WMT_ATTR_DATATYPE { WMT_TYPE_DWORD = 0, WMT_TYPE_STRING = 1, WMT_TYPE_BINARY = 2, WMT_TYPE_BOOL = 3,
                                 WMT_TYPE_QWORD = 4, WMT_TYPE_WORD = 5, WMT_TYPE_GUID = 6 } WMT_ATTR_DATATYPE;
typedef enum WMT_STREAM_SELECTION { WMT_OFF = 0, WMT_CLEANPOINT_ONLY = 1, WMT_ON = 2 } WMT_STREAM_SELECTION;
typedef struct _WMMediaType {
    GUID majortype, subtype;
    BOOL bFixedSizeSamples, bTemporalCompression;
    ULONG lSampleSize;
    GUID formattype;
    IUnknown* pUnk;
    ULONG cbFormat;
    BYTE* pbFormat;
} WM_MEDIA_TYPE;

struct INSSBuffer : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetLength(DWORD* len) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetLength(DWORD len) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetMaxLength(DWORD* len) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetBuffer(BYTE** buf) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetBufferAndLength(BYTE** buf, DWORD* len) = 0;
};
struct IWMMediaProps : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetType(GUID* type) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetMediaType(WM_MEDIA_TYPE* type, DWORD* size) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetMediaType(WM_MEDIA_TYPE* type) = 0;
};
struct IWMOutputMediaProps : public IWMMediaProps {
    virtual HRESULT STDMETHODCALLTYPE GetStreamGroupName(WCHAR* name, WORD* len) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetConnectionName(WCHAR* name, WORD* len) = 0;
};
struct IWMStreamConfig : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetStreamType(GUID* type) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetStreamNumber(WORD* num) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetStreamNumber(WORD num) = 0;
};
struct IWMProfile : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetStreamCount(DWORD* count) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetStream(DWORD index, IWMStreamConfig** config) = 0;
};
struct IWMHeaderInfo3 : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetAttributeIndices(WORD stream, LPCWSTR name, WORD* lang, WORD* indices, WORD* count) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetAttributeByIndexEx(WORD stream, WORD index, LPWSTR name, WORD* nameLen,
                                          WMT_ATTR_DATATYPE* type, WORD* lang, BYTE* value, DWORD* len) = 0;
};
struct IWMSyncReader : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE Open(const WCHAR* file) = 0;
    virtual HRESULT STDMETHODCALLTYPE Close() = 0;
    virtual HRESULT STDMETHODCALLTYPE SetRange(QWORD start, LONGLONG duration) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetRangeByFrame(WORD stream, QWORD frame, LONGLONG frames) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetNextSample(WORD stream, INSSBuffer** sample, QWORD* time, QWORD* duration, DWORD* flags,
                                  DWORD* output, WORD* streamNum) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetStreamsSelected(WORD count, WORD* streams, WMT_STREAM_SELECTION* sel) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetReadStreamSamples(WORD stream, BOOL compressed) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetOutputNumberForStream(WORD stream, DWORD* output) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetOutputProps(DWORD output, IWMOutputMediaProps** props) = 0;
    virtual HRESULT STDMETHODCALLTYPE OpenStream(IStream* stream) = 0;
};
extern "C" const GUID IID_IWMProfile, IID_IWMHeaderInfo3, WMMEDIATYPE_Audio;
extern "C" const WCHAR g_wszWMDuration[];
