#pragma once
#include "objbase.h"
#define SLGP_SHORTPATH 0x1
#define SLGP_UNCPRIORITY 0x2
#define SLGP_RAWPATH 0x4
#define CSIDL_PERSONAL 0x0005
#define CSIDL_MYMUSIC 0x000d
#define CSIDL_FLAG_CREATE 0x8000
#define SHGFP_TYPE_CURRENT 0
// Real SDK IIDs (__uuidof needs them).
struct __declspec(uuid("000214EE-0000-0000-C000-000000000046")) IShellLinkA : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetPath(LPSTR file, int len, WIN32_FIND_DATAA* data, DWORD flags) = 0;
};
extern "C" HRESULT SHGetFolderPathA(HWND, int, HANDLE, DWORD, LPSTR);
#define SHGetFolderPath SHGetFolderPathA
