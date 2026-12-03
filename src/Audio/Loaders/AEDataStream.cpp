// AEDataStream.cpp (name inferred from class), 0x4e6b10-0x4e7143: CAEDataStream (RTTI .?AVCAEDataStream@@, vtable 0x8a8ce0).
#include "AEDataStream.h"
#include "StreamXorTransform.h"

// Out-of-line copies of SDK inlines (guiddef.h, winerror.h), emitted here although every call is inlined:
// 0x4e6b10 target: _IsEqualGUID
// 0x4e6b80 target: _==
// 0x4e6b90 target: _HRESULT_FROM_WIN32
// 0x4e6bb0 target: ??0CStreamXorTransform@@QAE@XZ
// 0x4e6bc0 target: ??1CStreamXorTransform@@QAE@XZ

// Implicit ctors of the DECLSPEC_NOVTABLE interfaces (`mov eax,ecx; ret`, all identical bytes, so
// which address is which is a guess):
// 0x4e6bd0 target: ??0IUnknown@@QAE@XZ
// 0x4e6ee0 target: ??0ISequentialStream@@QAE@XZ
// 0x4e7020 target: ??0IStream@@QAE@XZ

// The stream transformer is shared with AEStreamThread.cpp.

// Dynamic initializer / atexit destructor of the global (placed with the other initializers):
// 0x899ed0 target: ??__EgStreamXorTransform@@YAXXZ
// 0x89d570 target: ??__FgStreamXorTransform@@YAXXZ
CStreamXorTransform gStreamXorTransform; // 0xbf0958

// 0x4e6be0
unsigned CAEDataStream::FillBuffer(void* buffer, unsigned size) {
    unsigned bytesToRead = m_nCurrentPosition - m_nLength - m_nStartPosition; // sic: wraps, so the clamp rarely applies
    if (size < bytesToRead)
        bytesToRead = size;
    size = bytesToRead;
    if (!ReadFile(m_hFile, buffer, size, (DWORD*)&size, NULL))
        GetLastError();
    if (m_bIsEncrypted)
        gStreamXorTransform.Apply(buffer, size, m_nCurrentPosition);
    m_nCurrentPosition += size;
    return size;
}

// 0x4e6c40
unsigned CAEDataStream::GetCurrentPosition() {
    return SetFilePointer(m_hFile, 0, NULL, FILE_CURRENT) - m_nStartPosition;
}

// 0x4e6c60 target: ?Seek@CAEDataStream@@QAEIJH@Z
unsigned CAEDataStream::Seek(long offset, int origin) {
    switch (origin) {
    case SEEK_SET:
        offset += m_nStartPosition;
        break;
    case SEEK_END:
        offset = m_nLength + m_nStartPosition - offset;
        origin = SEEK_SET;
        break;
    }
    m_nCurrentPosition = SetFilePointer(m_hFile, offset, NULL, origin);
    return m_nCurrentPosition - m_nStartPosition;
}

// 0x4e6cb0
int CAEDataStream::Close() {
    m_bIsOpen = false;
    return CloseHandle(m_hFile);
}

// 0x4e6cc0
bool CAEDataStream::Initialise() {
    if (m_bIsOpen)
        return true;
    bool opened = false;
    if (m_pFileName)
        m_hFile = CreateFileA(m_pFileName, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
    if (m_hFile != INVALID_HANDLE_VALUE) {
        Seek(0, SEEK_SET);
        opened = true;
        m_bIsOpen = opened;
    }
    if (m_nLength == 0)
        m_nLength = GetFileSize(m_hFile, NULL);
    return opened;
}

// 0x4e6d30
HRESULT CAEDataStream::Read(void* pv, ULONG cb, ULONG* pcbRead) {
    *pcbRead = FillBuffer(pv, cb);
    return S_OK;
}

// 0x4e6da0 target: ?Seek@CAEDataStream@@UAGJT_LARGE_INTEGER@@KPAT_ULARGE_INTEGER@@@Z
HRESULT CAEDataStream::Seek(LARGE_INTEGER dlibMove, DWORD dwOrigin, ULARGE_INTEGER* plibNewPosition) {
    DWORD low = Seek(dlibMove.LowPart, dwOrigin);
    if (NULL != plibNewPosition) {
        // This unidiomatic aggregate makes MSVC zero a register before storing HighPart.
        struct {
            DWORD high;
        } pos = {};
        plibNewPosition->HighPart = pos.high;
        plibNewPosition->LowPart = low;
    }
    return S_OK;
}

// 0x4e6e00
HRESULT CAEDataStream::Stat(STATSTG* pstatstg, DWORD grfStatFlag) {
    if (!pstatstg || grfStatFlag != STATFLAG_NONAME)
        return E_INVALIDARG;
    DWORD size = GetFileSize(m_hFile, NULL);
    if (size == INVALID_FILE_SIZE)
        return HRESULT_FROM_WIN32(GetLastError());
    memset(pstatstg, 0, sizeof(STATSTG));
    pstatstg->cbSize.LowPart = size;
    pstatstg->type = STGTY_STREAM;
    return S_OK;
}

// 0x4e6e70
HRESULT CAEDataStream::QueryInterface(REFIID riid, void** ppv) {
    if (IID_IUnknown == riid || IID_IStream == riid) {
        *ppv = this;
        AddRef();
        return S_OK;
    }
    return E_NOINTERFACE;
}

// 0x4e6ec0
ULONG CAEDataStream::AddRef() { return InterlockedIncrement(&m_nRefCount); }

// 0x4e6ef0
CAEDataStream::~CAEDataStream() {
    if (m_bIsOpen)
        Close();
    if (m_pTrackHeader)
        delete m_pTrackHeader;
    if (m_pFileName) {
        delete m_pFileName;
        m_pFileName = NULL;
    }
}

// 0x4e6f40
HRESULT CAEDataStream::Write(const void* pv, ULONG cb, ULONG* pcbWritten) { return E_NOTIMPL; }
// 0x4e6f50
HRESULT CAEDataStream::SetSize(ULARGE_INTEGER libNewSize) { return E_NOTIMPL; }
// 0x4e6f60
HRESULT CAEDataStream::CopyTo(IStream* pstm, ULARGE_INTEGER cb, ULARGE_INTEGER* pcbRead, ULARGE_INTEGER* pcbWritten) { return E_NOTIMPL; }
// 0x4e6f70
HRESULT CAEDataStream::Commit(DWORD grfCommitFlags) { return E_NOTIMPL; }
// 0x4e6f80
HRESULT CAEDataStream::Revert() { return E_NOTIMPL; }
// 0x4e6f90
HRESULT CAEDataStream::LockRegion(ULARGE_INTEGER libOffset, ULARGE_INTEGER cb, DWORD dwLockType) { return E_NOTIMPL; }
// 0x4e6fa0
HRESULT CAEDataStream::UnlockRegion(ULARGE_INTEGER libOffset, ULARGE_INTEGER cb, DWORD dwLockType) { return E_NOTIMPL; }
// 0x4e6fb0
HRESULT CAEDataStream::Clone(IStream** ppstm) { return E_NOTIMPL; }

// Scalar deleting dtor, emitted although the dtor is not virtual and nothing calls it.
// 0x4e6fc0 target: ??_GCAEDataStream@@QAEPAXI@Z

// 0x4e7030 target: ??0CAEDataStream@@QAE@HPAXII_N@Z
CAEDataStream::CAEDataStream(int trackId, HANDLE file, unsigned startPosition, unsigned length, bool encrypted)
    : m_hFile(file), m_pFileName(NULL), m_bIsOpen(false), m_nCurrentPosition(0), m_nStartPosition(startPosition), m_nLength(length),
      m_nTrackId(trackId), m_bIsEncrypted(encrypted), m_pTrackHeader(NULL), m_nRefCount(1) {}

// 0x4e7080
ULONG CAEDataStream::Release() {
    if (InterlockedDecrement(&m_nRefCount) == 0) {
        delete this;
        return 0;
    }
    return 0xbad;
}

// 0x4e7100 target: ??0CAEDataStream@@QAE@HPADII_N@Z
CAEDataStream::CAEDataStream(int trackId, char* fileName, unsigned startPosition, unsigned length, bool encrypted)
    : m_pFileName(fileName), m_bIsOpen(false), m_nCurrentPosition(0), m_nStartPosition(startPosition), m_nLength(length),
      m_nTrackId(trackId), m_bIsEncrypted(encrypted), m_pTrackHeader(NULL), m_nRefCount(1) {}


// 0x4eb6a0
void CAEDataStream::SetTrackHeader(void* header) { m_pTrackHeader = header; }
// 0x4eb6b0
void CAEDataStream::SetStartPosition(unsigned position) { m_nStartPosition = position; m_nCurrentPosition = position; }
// 0x4eb6c0
void CAEDataStream::SetLength(unsigned length) {
    m_nLength = length;
    if (m_nCurrentPosition > length) m_nCurrentPosition = length;
}
