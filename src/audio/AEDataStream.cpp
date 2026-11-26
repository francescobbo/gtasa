// AEDataStream.cpp (name inferred from class), 0x4e6b10-0x4e7143: CAEDataStream (RTTI .?AVCAEDataStream@@, vtable 0x8a8ce0).
#include "AEDataStream.h"
#include "StreamXorTransform.h"

class CUnk_4e6b10_t4706a0 { // placeholder: layout of CUnk_46f3a0 (copy of 0x4706a0)
public:
    void Func_4fec30(); // 0x4fec30
    CUnk_4e6b10_t4706a0* Func_4e6bb0();
    float field_0; // +0x0
    float field_4; // +0x4
    float field_8; // +0x8
    float field_c; // +0xc
    char field_10; // +0x10
    char pad_11[0xf];
    float field_20; // +0x20
    char pad_24[0xd];
    char field_31; // +0x31
    char pad_32[0x12];
    int field_44; // +0x44
};

// Out-of-line copies of SDK inlines (guiddef.h, winerror.h), emitted here although every call is inlined:
// 0x4e6b10 target: _IsEqualGUID
// 0x4e6b80 target: _==
// 0x4e6b90 target: _HRESULT_FROM_WIN32
// Implicit ctors of the DECLSPEC_NOVTABLE interfaces (`mov eax,ecx; ret`, all identical bytes, so
// which address is which is a guess):
// 0x4e6bb0
CUnk_4e6b10_t4706a0* CUnk_4e6b10_t4706a0::Func_4e6bb0() { Func_4fec30(); return this; }

// 0x4e6bd0 target: ??0IUnknown@@QAE@XZ
// 0x4e6ee0 target: ??0ISequentialStream@@QAE@XZ
// 0x4e7020 target: ??0IStream@@QAE@XZ

// CStreamXorTransform: placeholder name, declared in StreamXorTransform.h; methods live in unit_4fe3e2.

// Dynamic initializer / atexit destructor of the global (placed with the other initializers):
// 0x899ed0 target: ??__EgStreamXorTransform@@YAXXZ
// 0x89d570 target: ??__FgStreamXorTransform@@YAXXZ
CStreamXorTransform gStreamXorTransform; // 0xbf0958

// 0x4e6be0
unsigned CAEDataStream::FillBuffer(void* buf, unsigned size) {
    unsigned left = m_nPos - m_nSize - m_nStart; // sic: wraps, so the clamp rarely applies
    if (size < left)
        left = size;
    size = left;
    if (!ReadFile(m_hFile, buf, size, (DWORD*)&size, NULL))
        GetLastError();
    if (field_20)
        gStreamXorTransform.Apply(buf, size, m_nPos);
    m_nPos += size;
    return size;
}

// 0x4e6c40
unsigned CAEDataStream::GetCurrentPosition() {
    return SetFilePointer(m_hFile, 0, NULL, FILE_CURRENT) - m_nStart;
}

// 0x4e6c60 target: ?Seek@CAEDataStream@@QAEIJH@Z
unsigned CAEDataStream::Seek(long offset, int origin) {
    switch (origin) {
    case SEEK_SET:
        offset += m_nStart;
        break;
    case SEEK_END:
        offset = m_nSize + m_nStart - offset;
        origin = SEEK_SET;
        break;
    }
    m_nPos = SetFilePointer(m_hFile, offset, NULL, origin);
    return m_nPos - m_nStart;
}

// 0x4e6cb0
int CAEDataStream::Close() {
    m_bOpen = false;
    return CloseHandle(m_hFile);
}

// 0x4e6cc0
bool CAEDataStream::Initialise() {
    if (m_bOpen)
        return true;
    bool ok = false;
    if (m_pFileName)
        m_hFile = CreateFileA(m_pFileName, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
    if (m_hFile != INVALID_HANDLE_VALUE) {
        Seek(0, SEEK_SET);
        ok = true;
        m_bOpen = ok;
    }
    if (m_nSize == 0)
        m_nSize = GetFileSize(m_hFile, NULL);
    return ok;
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
    if (m_bOpen)
        Close();
    if (field_24)
        delete field_24;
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
CAEDataStream::CAEDataStream(int id, HANDLE file, unsigned start, unsigned size, bool transform)
    : m_hFile(file), m_pFileName(NULL), m_bOpen(false), m_nPos(0), m_nStart(start), m_nSize(size),
      field_1c(id), field_20(transform), field_24(NULL), m_nRefCount(1) {}

// 0x4e7080
ULONG CAEDataStream::Release() {
    if (InterlockedDecrement(&m_nRefCount) == 0) {
        delete this;
        return 0;
    }
    return 0xbad;
}

// 0x4e7100 target: ??0CAEDataStream@@QAE@HPADII_N@Z
CAEDataStream::CAEDataStream(int id, char* fileName, unsigned start, unsigned size, bool transform)
    : m_pFileName(fileName), m_bOpen(false), m_nPos(0), m_nStart(start), m_nSize(size),
      field_1c(id), field_20(transform), field_24(NULL), m_nRefCount(1) {}
