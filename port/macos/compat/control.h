// DirectShow control interfaces, only what src/ calls (method order is ours).
#pragma once
#include "strmif.h"
typedef WCHAR* BSTR;
struct IDispatch : public IUnknown {};
struct IMediaControl : public IDispatch {
    virtual HRESULT Run() = 0;
    virtual HRESULT Pause() = 0;
    virtual HRESULT Stop() = 0;
    virtual HRESULT GetState(LONG timeoutMs, OAFilterState* state) = 0;
    virtual HRESULT RenderFile(BSTR file) = 0;
};
struct IMediaEvent : public IDispatch {
    virtual HRESULT GetEvent(long* code, LONG_PTR* p1, LONG_PTR* p2, long timeoutMs) = 0;
    virtual HRESULT WaitForCompletion(long timeoutMs, long* code) = 0;
    virtual HRESULT FreeEventParams(long code, LONG_PTR p1, LONG_PTR p2) = 0;
};
struct IMediaEventEx : public IMediaEvent {
    virtual HRESULT SetNotifyWindow(OAHWND wnd, long msg, LONG_PTR instance) = 0;
};
struct IVideoWindow : public IDispatch {
    virtual HRESULT put_Owner(OAHWND owner) = 0;
    virtual HRESULT put_WindowStyle(long style) = 0;
    virtual HRESULT put_MessageDrain(OAHWND drain) = 0;
    virtual HRESULT put_Visible(long visible) = 0;
    virtual HRESULT SetWindowPosition(long left, long top, long width, long height) = 0;
};
struct IGraphBuilder : public IUnknown {
    virtual HRESULT RenderFile(LPCWSTR file, LPCWSTR playlist) = 0;
};
extern "C" const GUID CLSID_FilterGraph, IID_IGraphBuilder, IID_IMediaControl, IID_IMediaEventEx, IID_IVideoWindow;
#define EC_COMPLETE 0x01
#define EC_USERABORT 0x02
#define EC_ERRORABORT 0x03
