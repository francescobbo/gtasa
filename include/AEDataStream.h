#pragma once
// RTTI: CAEDataStream (vtable 0x8a8ce0), implements IStream (RTTI bases: IStream,
// ISequentialStream, IUnknown; the 14 vtable slots are IStream's).
// Non-COM method names describe behaviour seen at the call sites (unverified).
// The destructor is NOT virtual: CAEStreamingDecoder's dtor deletes it with a direct
// ~CAEDataStream call + operator delete.
#include <windows.h>
#include <objidl.h>

class CAEDataStream : public IStream {
public:
    CAEDataStream(int id, char* fileName, unsigned start, unsigned size, bool transform); // 0x4e7100
    CAEDataStream(int id, HANDLE file, unsigned start, unsigned size, bool transform);    // 0x4e7030
    ~CAEDataStream();                              // 0x4e6ef0
    unsigned FillBuffer(void* buf, unsigned size); // 0x4e6be0, returns bytes read
    unsigned GetCurrentPosition();                 // 0x4e6c40
    unsigned Seek(long offset, int origin);        // 0x4e6c60
    int      Close();                              // 0x4e6cb0
    bool     Initialise();                         // 0x4e6cc0, opens the file (CreateFileA...)
    int      GetStreamID() { return field_1c; }
    void*    GetField24() { return field_24; }

    // IUnknown
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv);
    ULONG   STDMETHODCALLTYPE AddRef();
    ULONG   STDMETHODCALLTYPE Release();
    // ISequentialStream
    HRESULT STDMETHODCALLTYPE Read(void* pv, ULONG cb, ULONG* pcbRead);
    HRESULT STDMETHODCALLTYPE Write(const void* pv, ULONG cb, ULONG* pcbWritten);
    // IStream
    HRESULT STDMETHODCALLTYPE Seek(LARGE_INTEGER dlibMove, DWORD dwOrigin, ULARGE_INTEGER* plibNewPosition);
    HRESULT STDMETHODCALLTYPE SetSize(ULARGE_INTEGER libNewSize);
    HRESULT STDMETHODCALLTYPE CopyTo(IStream* pstm, ULARGE_INTEGER cb, ULARGE_INTEGER* pcbRead, ULARGE_INTEGER* pcbWritten);
    HRESULT STDMETHODCALLTYPE Commit(DWORD grfCommitFlags);
    HRESULT STDMETHODCALLTYPE Revert();
    HRESULT STDMETHODCALLTYPE LockRegion(ULARGE_INTEGER libOffset, ULARGE_INTEGER cb, DWORD dwLockType);
    HRESULT STDMETHODCALLTYPE UnlockRegion(ULARGE_INTEGER libOffset, ULARGE_INTEGER cb, DWORD dwLockType);
    HRESULT STDMETHODCALLTYPE Stat(STATSTG* pstatstg, DWORD grfStatFlag);
    HRESULT STDMETHODCALLTYPE Clone(IStream** ppstm);

    HANDLE   m_hFile;     // +0x4
    char*    m_pFileName; // +0x8  freed in dtor
    bool     m_bOpen;     // +0xc
    unsigned m_nPos;      // +0x10 absolute file pointer
    unsigned m_nStart;    // +0x14 start of the stream inside the file
    unsigned m_nSize;     // +0x18 stream size (0 = whole file)
    int      field_1c;    // +0x1c ctor arg 1, returned by the decoders' GetStreamID
    bool     field_20;    // +0x20 run reads through the XOR transformer
    void*    field_24;    // +0x24 freed in dtor, never set here
    LONG     m_nRefCount; // +0x28
};
