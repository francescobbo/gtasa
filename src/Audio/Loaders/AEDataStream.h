#pragma once
// RTTI: CAEDataStream (vtable 0x8a8ce0), implements IStream (RTTI bases: IStream,
// ISequentialStream, IUnknown; the 14 vtable slots are IStream's).
// Position/length names follow gta-reversed; offsets and Win32 behavior are Steam v3.0.
// The destructor is NOT virtual: CAEStreamingDecoder's dtor deletes it with a direct
// ~CAEDataStream call + operator delete.
#include <windows.h>
#include <objidl.h>

class CAEDataStream : public IStream {
public:
    CAEDataStream(int trackId, char* fileName, unsigned startPosition, unsigned length, bool encrypted); // 0x4e7100
    CAEDataStream(int trackId, HANDLE file, unsigned startPosition, unsigned length, bool encrypted);    // 0x4e7030
    ~CAEDataStream();                                                                                    // 0x4e6ef0
    unsigned FillBuffer(void* buffer, unsigned size);                                                    // 0x4e6be0, returns bytes read
    unsigned GetCurrentPosition();                                                                       // 0x4e6c40
    unsigned Seek(LONG offset, int origin);                                                              // 0x4e6c60
    int Close();                                                                                         // 0x4e6cb0
    bool Initialise();                                                                                   // 0x4e6cc0, opens the file (CreateFileA...)
    void SetTrackHeader(void* header);                                                                   // 0x4eb6a0
    void SetStartPosition(unsigned position);                                                            // 0x4eb6b0
    void SetLength(unsigned length);                                                                     // 0x4eb6c0
    int GetStreamID() { return m_nTrackId; }
    void* GetTrackHeader() { return m_pTrackHeader; }

    // IUnknown
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv);
    ULONG STDMETHODCALLTYPE AddRef();
    ULONG STDMETHODCALLTYPE Release();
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

    HANDLE m_hFile;              // +0x04
    char* m_pFileName;           // +0x08 owned filename
    bool m_bIsOpen;              // +0x0c
    unsigned m_nCurrentPosition; // +0x10 absolute file position
    unsigned m_nStartPosition;   // +0x14 stream offset within the file
    unsigned m_nLength;          // +0x18 stream length (0 = whole file)
    int m_nTrackId;              // +0x1c
    bool m_bIsEncrypted;         // +0x20 apply the XOR transformer on reads
    void* m_pTrackHeader;        // +0x24 owned 0x1f84-byte header from CAETrackLoader
    LONG m_nRefCount;            // +0x28
};

typedef char CAEDataStream_size_check[sizeof(CAEDataStream) == 0x2c || sizeof(void*) != 4 ? 1 : -1];
