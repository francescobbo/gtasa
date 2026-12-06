// DirectShow control interfaces, only what src/ calls (method order is ours).
#pragma once
#include "strmif.h"
typedef WCHAR* BSTR;
struct IDispatch : public IUnknown {};
struct IMediaControl : public IDispatch {
    virtual HRESULT STDMETHODCALLTYPE Run() = 0;
    virtual HRESULT STDMETHODCALLTYPE Pause() = 0;
    virtual HRESULT STDMETHODCALLTYPE Stop() = 0;
    virtual HRESULT STDMETHODCALLTYPE GetState(LONG timeoutMs, OAFilterState* state) = 0;
    virtual HRESULT STDMETHODCALLTYPE RenderFile(BSTR file) = 0;
};
struct IMediaEvent : public IDispatch {
    virtual HRESULT STDMETHODCALLTYPE GetEvent(long* code, LONG_PTR* p1, LONG_PTR* p2, long timeoutMs) = 0;
    virtual HRESULT STDMETHODCALLTYPE WaitForCompletion(long timeoutMs, long* code) = 0;
    virtual HRESULT STDMETHODCALLTYPE FreeEventParams(long code, LONG_PTR p1, LONG_PTR p2) = 0;
};
struct IMediaEventEx : public IMediaEvent {
    virtual HRESULT STDMETHODCALLTYPE SetNotifyWindow(OAHWND wnd, long msg, LONG_PTR instance) = 0;
};
struct IVideoWindow : public IDispatch {
    virtual HRESULT STDMETHODCALLTYPE put_Owner(OAHWND owner) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_WindowStyle(long style) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_MessageDrain(OAHWND drain) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_Visible(long visible) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetWindowPosition(long left, long top, long width, long height) = 0;
};
struct IGraphBuilder : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE RenderFile(LPCWSTR file, LPCWSTR playlist) = 0;
};
struct IMediaSeeking : public IUnknown {}; // only Released
extern "C" const GUID CLSID_FilterGraph, IID_IGraphBuilder, IID_IMediaControl, IID_IMediaEventEx, IID_IVideoWindow;
#define EC_COMPLETE 0x01
#define EC_USERABORT 0x02
#define EC_ERRORABORT 0x03
