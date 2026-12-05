#include "AEAudioUtility.h"
#include "AEAudioPlatform.h"
#include "AEAudioGameState.h"
#include "AEAudioData.h"
#include "AESoundManager.h"
#include "AEUserTracks.h"
#include "AudioEngine.h"
#include "AEVehicleAudioState.h"
// User-track loading, scanning, decoder selection and emitted container helpers.
// Unit row 0x4ff2d9-0x507360 (no RTTI; among audio classes): CUserTracks (AEUserTracks.h), a thread starter, small helpers of unknown classes.
#include <windows.h>
#include "SurfaceInfos.h"
#include "Pad.h"
#include <shlobj.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include <new>
#include <stdlib.h>
#include "AEDataStream.h"
#include "AEQTDecoder.h"
#include "AEVorbisDecoder.h"
#include "AEWaveDecoder.h"
#include "AEWMADecoder.h"
#include "AEAudioEntity.h"
#include "AESound.h"
#include "Vehicle.h"
#include "UserTrackVector.h"

// Helpers emitted with user-track pointer vectors. Names describe operations, not recovered template spellings.
typedef char CUserTracks_size_check[sizeof(CUserTracks) == 0x1c || sizeof(void*) != 4 ? 1 : -1];
typedef char CUserTrackEntryVector_size_check[sizeof(CUserTrackEntryVector) == 0xc || sizeof(void*) != 4 ? 1 : -1];

class CUserTrackPointerAllocator {
public:
    void Deallocate(UserTrackEntry** address, int count);                                                       // 0x4ff880
    UserTrackEntry** ConstructElement(UserTrackEntry** destination, UserTrackEntry* const* source);             // 0x4ff950
    UserTrackEntry** CopyElement(UserTrackEntry** destination, UserTrackEntry* const* source);                  // 0x4ffd40
    UserTrackEntry** MoveElements(UserTrackEntry** first, UserTrackEntry** last, UserTrackEntry** destination); // 0x4ffdd0
};
// 0x4ffc80
unsigned CUserTrackEntryVector::GrowCapacity(unsigned count) {
    unsigned cap = (unsigned)(end - first);
    unsigned half = cap >> 1;
    cap = (0x3fffffff - half < cap) ? 0 : cap + half;
    if (cap < count)
        cap = count;
    return cap;
}

// ---- merged from the exe bring-up (build/exe/pending) ----
void SetUserFilesWorkDir();              // 0x548800
void* RwMalloc(unsigned size, int hint); // 0x778660
bool InitLibrary_512720();               // 0x512720: WMA decoder library loads
bool InitLibrary();                      // 0x4f2fb0: QuickTime starts

// 0x4ff2e0
const char* Func_4ff2e0(const char* text, int character) { return strrchr(text, character); }

extern char g_vt_bad_alloc_8ab3a0[]; // 0x8ab3a0, imported std::bad_alloc vtable
struct CExceptionCtor_85633a {
    void Func_85633a(const char* const& message); // 0x85633a
};

// 0x4ff2f0 target: ?Func_4ff2f0@@YIPAVbad_alloc@std@@PAV12@HPBD@Z
std::bad_alloc* __fastcall Func_4ff2f0(std::bad_alloc* self, int /*edx*/, const char* message) {
    reinterpret_cast<CExceptionCtor_85633a*>(self)->Func_85633a(message);
    *(void**)self = g_vt_bad_alloc_8ab3a0;
    return self;
}

// 0x4ff320
std::bad_alloc* __fastcall Func_4ff320(std::bad_alloc* self, int, unsigned char flags) {
    self->bad_alloc::~bad_alloc();
    if (flags & 1) {
        operator delete(self);
    }
    return self;
}

// 0x4ff350
int Func_4ff350(int a0, int a1) { return a1; }

// 0x4ff380
void CUserTracks::SetScanState(int a0) { m_scanState = a0; }

// sa-utrax.dat in the user files folder: 12-byte entries
void ShutDownWma_4ff();       // 0x5127a0
void ShutDownQuickTime_4ff(); // 0x4f2b10

// 0x4ff3d0
void CUserTracks::Shutdown() {
    char* tracks = (char*)this;
    if (tracks[0x18] && this->m_pTracks)
        RwFree(this->m_pTracks);
    ShutDownWma_4ff();
    ShutDownQuickTime_4ff();
}

// 0x4ff3f0
bool CUserTracks::LoadUserTracks() {
    SetUserFilesWorkDir();
    FILE* f = FileOpen("sa-utrax.dat", "rb");
    SetWorkDir("");
    if ((intptr_t)f <= 0)
        return false;
    unsigned size = FileGetSize(f);
    if (!size) {
        FileClose(f);
        return false;
    }
    m_nTracks = (short)(size / 12);
    m_pTracks = RwMalloc(size, 0);
    FileRead(f, m_pTracks, size);
    FileClose(f);
    return true;
}

struct UserTrackEntry {
    int offset; // 32-bit on-disk offset
    unsigned length;
    int decoder;
};
typedef char UserTrackEntry_size_check[sizeof(UserTrackEntry) == 12 ? 1 : -1];
struct UserTrackExtension {
    char extension[8];
    int decoder;
};
extern const UserTrackExtension gUserTrackExtensions_93bea0[8] = {{{46, 111, 103, 103, 0, 0, 0, 0}, 1}, {{46, 109, 112, 51, 0, 0, 0, 0}, 4}, {{46, 119, 97, 118, 0, 0, 0, 0}, 2}, {{46, 119, 109, 97, 0, 0, 0, 0}, 3}, {{46, 119, 109, 118, 0, 0, 0, 0}, 3}, {{46, 97, 97, 99, 0, 0, 0, 0}, 4}, {{46, 109, 52, 97, 0, 0, 0, 0}, 4}, {{46, 109, 111, 118, 0, 0, 0, 0}, 4}}; // 0x93bea0

void* Func_852ef2(unsigned int sz); // 0x852ef2
// The original calls these two as CUserTracks members (thiscall, ecx = this, ignored by the callee: `ret 4`).
struct UserTrackThisCalls {
    char* ResolveShortcut(const char* path); // 0x4ff520
    int GetDecoder(const char* path);        // 0x4ff610
};
// 0x4ff520
char* UserTrackThisCalls::ResolveShortcut(const char* path) {
    IShellLinkA* link;
    if (FAILED(CoCreateInstance(gShellLinkClass_8d484c, 0, CLSCTX_INPROC_SERVER,
                                __uuidof(IShellLinkA), (void**)&link)))
        return 0;
    IPersistFile* file;
    if (FAILED(link->QueryInterface(__uuidof(IPersistFile), (void**)&file))) {
        link->Release();
        return 0;
    }
    wchar_t widePath[MAX_PATH];
    MultiByteToWideChar(CP_ACP, 0, path, -1, widePath, MAX_PATH);
    if (FAILED(file->Load(widePath, STGM_READ))) {
        file->Release();
        link->Release();
        return 0;
    }
    WIN32_FIND_DATAA data;
    char* target = (char*)Func_852ef2(MAX_PATH); // sic: result not checked
    HRESULT hr = link->GetPath(target, MAX_PATH, &data, SLGP_SHORTPATH);
    file->Release();
    link->Release();
    return hr < 0 ? 0 : target;
}

// 0x4ff610
int UserTrackThisCalls::GetDecoder(const char* path) {
    path = strrchr(path, '.');
    if (!path)
        return 0;
    int i = 0;
    const UserTrackExtension* e = gUserTrackExtensions_93bea0;
    for (unsigned off = 0; off < 0x60; off += 0xc, ++i, ++e)
        if (!_stricmp(e->extension, path))
            return gUserTrackExtensions_93bea0[i].decoder;
    return 0;
}

bool FileSeek(FILE* file, long offset, int origin); // 0x548930

// 0x4ff470
char* CUserTracks::LoadTrackFilename(volatile intptr_t track) {
    int idx = (int)track;
    if (idx >= (unsigned short)m_nTracks) // sic: a negative track is not rejected
        return 0;
    SetUserFilesWorkDir();
    FILE* file = FileOpen("sa-ufiles.dat", "rb");
    track = (intptr_t)file; // the FILE* lives in the argument slot
    SetWorkDir("");
    if ((intptr_t)file < 0) // sic: sign test, a FILE* is never negative in user space
        return 0;

    idx *= 12;
    // sic: the allocation, seek and read results are not checked
#define TRK ((char*)*(void* volatile*)&m_pTracks + idx)
    char* path = new char[((UserTrackEntry*)TRK)->length + 1];
    FileSeek((FILE*)track, ((UserTrackEntry*)((char*)m_pTracks + idx))->offset, SEEK_SET);
    FileRead((FILE*)track, path, ((UserTrackEntry*)TRK)->length);
    FileClose((FILE*)track);
    path[((UserTrackEntry*)TRK)->length] = 0;
#undef TRK
    return path;
}

// Select a user track. Bound the search when the list contains only the previous track or
// every candidate is filtered by the original track-ID check.
// 0x4ff700
int CUserTracks::SelectTrackIndex() {
    unsigned short count = m_nTracks;
    if (!count || gUserTrackRadioMode < 0 || (gUserTrackRadioMode > 1 && gUserTrackRadioMode != 2))
        return -1;
    if (gUserTrackRadioMode > 1) {
        g_c339e0 = (int)(((unsigned)g_c339e0 + 1) % count);
        while (IsTrackRemoved(g_c339e0))
            g_c339e0 = (int)(((unsigned)g_c339e0 + 1) % (unsigned)(unsigned short)m_nTracks);
        return g_c339e0;
    }
    int track;
    do {
        int last = (unsigned short)m_nTracks;
        track = RandomTrackIndex(0, last - 1);
    } while (track == g_c339e0 || IsTrackRemoved(track));
    g_c339e0 = track;
    return track;
}

// 0x4ff7b0
char CUserTracks::GetPlayMode() { return gUserTrackRadioMode; }

// 0x4ff7c0
void CUserTracks::SetCurrentTrackIndex(int a0) {
    if (a0 != -1) {
        g_c339e0 = a0;
    }
}

// 0x4ff7f0
UserTrackEntry** CUserTrackEntryVector::ElementAddress(int a0) { return first + a0; }

// 0x4ff800
int CUserTrackEntryVector::ContainsAddress(UserTrackEntry** a0) {
    if ((uintptr_t)a0 < (uintptr_t)last && (uintptr_t)first <= (uintptr_t)a0) {
        return 1;
    }
    return 0;
}

// 0x4ff880
void CUserTrackPointerAllocator::Deallocate(UserTrackEntry** a0, int a1) { operator delete(a0); }

// 0x4ff8b0
int Func_4ff8b0(int a0) { return a0; }

// 0x4ff8c0
void* Func_4ff8c0(unsigned int count) {
    void* p = 0;
    if (count != 0 && (count > (unsigned)-1 / sizeof(UserTrackEntry*) || (p = operator new(count * sizeof(UserTrackEntry*))) == 0))
        throw std::bad_alloc((const char*)0);
    return p;
}

struct CExceptionCopy_856442 {
    void Func_856442(const std::bad_alloc* other); // 0x856442
};

// 0x4ff920
std::bad_alloc* __fastcall Func_4ff920(std::bad_alloc* self, int, const std::bad_alloc* other) {
    reinterpret_cast<CExceptionCopy_856442*>(self)->Func_856442(other);
    *(void**)self = g_vt_bad_alloc_8ab3a0;
    return self;
}

// 0x4ff940
int Func_4ff940(int a0) { return a0; }

// 0x4ff950
UserTrackEntry** CUserTrackPointerAllocator::ConstructElement(UserTrackEntry** p0, UserTrackEntry* const* p1) {
    if (p0) {
        *p0 = *p1;
    }
    return p0;
}

// 0x4ff970
int Func_4ff970(int a0) { return a0; }

// 0x4ff980
unsigned char __fastcall Func_4ff980(unsigned int value) {
    unsigned int v;
    return ((unsigned char*)&v)[3];
}

// 0x4ff9a0
int* Func_4ff9a0(int* p0, int* p1) {
    if (p0) {
        *p0 = *p1;
    }
    return p0;
}

// 0x4ff9d0
UserTrackEntry** Func_4ff9d0(UserTrackEntry** p0, UserTrackEntry** p1, UserTrackEntry** a2) {
    int n = p1 - p0;
    return (UserTrackEntry**)memmove(a2, p0, n * sizeof(UserTrackEntry*)) + n;
}

// 0x4ffa00
bool CUserTracks::Initialise() {
    unsigned char ok = LoadUserTracks();
    field_19 = ok;
    field_18 = ok;
    struct {
        int v;
    } zero = {};
    *(int*)this = zero.v; // field_0..m_bWMAAvailable cleared in one dword store
    m_bQTAvailable = 0;
    field_1 = 1;
    field_2 = 1;
    m_bWMAAvailable = InitLibrary_512720();
    m_bQTAvailable = InitLibrary();
    if (!m_bQTAvailable) {
        g_93beb4 = 3;
    }
    return true; // the original returns mov al,1 on both paths
}

// 0x4ffa40
CAEStreamingDecoder* CUserTracks::OpenTrack(int track) {
    if (!field_18)
        return 0;
    if (track >= 0 && track < (unsigned short)m_nTracks &&
        ((const unsigned char*)this)[((const UserTrackEntry*)m_pTracks)[track].decoder]) {
        char* file = LoadTrackFilename(track);
        if (file) {
            CAEStreamingDecoder* decoder = 0;
            if (((const UserTrackEntry*)m_pTracks)[track].decoder == 4) {
                decoder = new CAEQTDecoder(file, track);
            } else {
                CAEDataStream* stream = new CAEDataStream(track, file, 0, 0, false);
                if (stream) {
                    SetUserFilesWorkDir();
                    bool ready = stream->Initialise();
                    SetWorkDir("");
                    if (!ready) {
                        stream->~CAEDataStream();
                        operator delete(stream);
                        return 0;
                    }
                    switch (((const UserTrackEntry*)m_pTracks)[track].decoder) {
                        case 1: decoder = new CAEVorbisDecoder(stream, true); break;
                        case 2: decoder = new CAEWaveDecoder(stream); break;
                        case 3: decoder = new CAEWMADecoder(stream); break;
                    }
                    if (!decoder) {
                        stream->~CAEDataStream();
                        operator delete(stream);
                    }
                } else return 0;
            }
            return decoder;
        }
    }
    return 0;
}

// 0x4ffcb0 target: ?Allocate@CUserTrackStorageAllocator@@QAEPAXI@Z
// the original calls it with ecx = the caller's this+0xc (a thiscall member of another object; this is unused)
struct CUserTrackStorageAllocator {
    __declspec(noinline) void* Allocate(unsigned int count);
};
void* operator_new_8535ae(unsigned size); // 0x8535ae (cdecl, 12-byte entries)
__declspec(noinline) void* CUserTrackStorageAllocator::Allocate(unsigned int count) {
    void* p = 0;
    if (count != 0) {
        if (count > (unsigned)-1 / sizeof(UserTrackEntry*) || !(p = operator_new_8535ae(count * sizeof(UserTrackEntry*))))
            throw std::bad_alloc((const char*)0);
    }
    return p;
}

// 0x4ffd10
int* Func_4ffd10(int a0, int* p1, int* p2) {
    if (p1) {
        *p1 = *p2;
    }
    return p1;
}

// 0x4ffd40
UserTrackEntry** CUserTrackPointerAllocator::CopyElement(UserTrackEntry** p0, UserTrackEntry* const* p1) {
    if (p0) {
        *p0 = *p1;
    }
    return p0;
}

// 0x4ffd60
UserTrackEntry** Func_4ffd60(UserTrackEntry** p0, UserTrackEntry** p1, UserTrackEntry** a2) {
    int n = p1 - p0;
    return (UserTrackEntry**)memmove(a2, p0, n * sizeof(UserTrackEntry*)) + n;
}

// 0x4ffdb0
int* Func_4ffdb0(int a0, int* p1, int* p2) {
    if (p1) {
        *p1 = *p2;
    }
    return p1;
}

// 0x4ffdd0
UserTrackEntry** CUserTrackPointerAllocator::MoveElements(UserTrackEntry** p0, UserTrackEntry** p1, UserTrackEntry** a2) {
    int n = p1 - p0;
    return (UserTrackEntry**)memmove(a2, p0, n * sizeof(UserTrackEntry*)) + n;
}

// 0x4ffe00
void CUserTrackEntryVector::ReleaseStorage() {
    if (first) {
        operator delete((void*)first);
    }
    first = 0;
    last = 0;
    end = 0;
}

__declspec(noreturn) void ThrowLengthError_853034(const char* msg); // 0x853034

// 0x4ffe30
void CUserTrackEntryVector::Reserve(unsigned int count) {
    if (count > (unsigned)-1 / sizeof(UserTrackEntry*)) {
        ThrowLengthError_853034("vector<T> too long");
    }
    unsigned int cap = (unsigned int)(end - first);
    if (cap < count) {
        UserTrackEntry** dst = (UserTrackEntry**)((CUserTrackStorageAllocator*)((char*)this + 0xc))->Allocate(count);
        // sic: the original calls memmove with a null source when the vector is empty.
        memmove(dst, first, (last - first) * sizeof(UserTrackEntry*));
        int size = last - first;
        if (first) {
            operator delete(first);
        }
        first = dst;
        end = dst + count;
        last = dst + size;
    }
}

// 0x4ffeb0
CUserTrackEntryVector::~CUserTrackEntryVector() {
    if (first) {
        operator delete((void*)first);
    }
    first = 0;
    last = 0;
    end = 0;
}

// 0x4ffee0
void CUserTrackEntryVector::ReserveForAppend(unsigned int count) {
    unsigned int size = (unsigned int)(last - first);
    if (0x3fffffff - count < size) {
        ThrowLengthError_853034("vector<T> too long");
    }
    size += count;
    unsigned int cap = (unsigned int)(end - first);
    if (size > cap) {
        unsigned int half = cap >> 1;
        cap = (0x3fffffff - half < cap) ? 0 : cap + half;
        if (cap < size) {
            cap = size;
        }
        Reserve(cap);
    }
}

// 0x4fff40
void CUserTrackEntryVector::PushBack(UserTrackEntry* const* value) {
    if (value < last && first <= value) {
        int idx = (int)(value - first);
        if (last == end) {
            ReserveForAppend(1);
        }
        if (last) {
            *last = first[idx];
        }
        ++last;
        return;
    }
    if (last == end) {
        ReserveForAppend(1);
    }
    if (last) {
        *last = *value;
    }
    ++last;
}

int FileWrite(FILE* file, const void* buffer, int size); // 0x548910
void* operator_new_8535ae(unsigned size);                // 0x8535ae (cdecl, 12-byte entries)

// Write the packed path and index files in the same traversal order.
// The original calls strlen/strcpy/strcat out of line (through their import slots).
#pragma function(strlen, strcpy, strcat)
// 0x4fffb0
int CUserTracks::ScanUserTrackDirectory(const char* directory, CUserTrackEntryVector* entries, FILE* index, long* offset, int depth) {
    if (depth >= 15)
        return 0;
    char* search = (char*)malloc(lstrlenA(directory) + 6);
    lstrcpyA(search, directory);
    lstrcatA(search, "\\*.*");
    unsigned short size;
    int count = 0;
    WIN32_FIND_DATAA data;
    HANDLE find = FindFirstFileA(search, &data);
    free(search);
    long* total;
    if (find == INVALID_HANDLE_VALUE)
        goto done;
    total = offset; // the caller's offset, kept in ebx
    do {
        if (data.cFileName[0] == '.')
            continue;
        if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            char* path = (char*)malloc(lstrlenA(directory) + lstrlenA(data.cFileName) + 2);
            lstrcpyA(path, directory);
            lstrcatA(path, "\\");
            lstrcatA(path, data.cFileName);
            count += ScanUserTrackDirectory(path, entries, index, total, depth + 1);
            free(path);
            continue;
        }
        const char* extension;
        if (!depth && (extension = strrchr(data.cFileName, '.')) != 0 && !_stricmp(extension, ".lnk")) {
            char* path = (char*)malloc(lstrlenA(directory) + lstrlenA(data.cFileName) + 2);
            lstrcpyA(path, directory);
            lstrcatA(path, "\\");
            lstrcatA(path, data.cFileName);
            offset = (long*)path; // the original reuses the parameter slot for this
            char* target = ((UserTrackThisCalls*)this)->ResolveShortcut(path);
            free(offset);
            if (!target)
                continue;
            const DWORD attributes = GetFileAttributesA(target);
            if (attributes != INVALID_FILE_ATTRIBUTES) {
                if (attributes & FILE_ATTRIBUTE_DIRECTORY) {
                    count += ScanUserTrackDirectory(target, entries, index, total, 1);
                    free(target);
                    continue;
                }
                if (((UserTrackThisCalls*)this)->GetDecoder(target)) {
                    size = (unsigned short)lstrlenA(target);
                    offset = (long*)operator_new_8535ae(sizeof(UserTrackEntry));
                    ((UserTrackEntry*)offset)->offset = *total;
                    ((UserTrackEntry*)offset)->length = size;
                    ((UserTrackEntry*)offset)->decoder = ((UserTrackThisCalls*)this)->GetDecoder(target);
                    FileWrite(index, target, size);
                    UserTrackEntry* entry = (UserTrackEntry*)offset;
                    entries->PushBack(&entry);
                    ++count;
                    *total += size;
                }
            }
            free(target);
            continue;
        }
        if (!((UserTrackThisCalls*)this)->GetDecoder(data.cFileName))
            continue;
        char* path = (char*)malloc(lstrlenA(directory) + lstrlenA(data.cFileName) + 2);
        lstrcpyA(path, directory);
        lstrcatA(path, "\\");
        lstrcatA(path, data.cFileName);
        size = (unsigned short)lstrlenA(path);
        offset = (long*)operator_new_8535ae(sizeof(UserTrackEntry));
        ((UserTrackEntry*)offset)->offset = *total;
        ((UserTrackEntry*)offset)->length = size;
        ((UserTrackEntry*)offset)->decoder = ((UserTrackThisCalls*)this)->GetDecoder(path);
        FileWrite(index, path, size);
        free(path);
        UserTrackEntry* entry = (UserTrackEntry*)offset;
        entries->PushBack(&entry);
        ++count;
        *total += size;
    } while (FindNextFileA(find, &data));
    FindClose(find);
done:
    return count;
}
#pragma intrinsic(strlen, strcpy, strcat)

// 0x5002f0
DWORD WINAPI ThreadProc_5002f0(LPVOID param) {
    CUserTracks* scan = (CUserTracks*)param;
    long offset = 0;
    CoInitialize(0);
    // the original's frame has a dead dword after the vector (matching: slot at ebp-0x14, never referenced)
    // Open (relocs.py): the original's unwind funclet calls the vector's destructor 0x4ffeb0 directly; ours
    // calls L's destructor, which calls it. The wrapper L is only here for that dead dword.
    struct L {
        CUserTrackEntryVector e;
        int pad;
        L() {
            e.first = 0;
            e.last = 0;
            e.end = 0;
        }
    } ent;
    CUserTrackEntryVector& entries = ent.e;
    SetUserFilesWorkDir();
    FILE* paths = FileOpen("sa-ufiles.dat", "wb");
    if (!paths) {
        scan->m_scanState = 3;
        return 0;
    }
    char* directory = new char[lstrlenA(gWorkDir) + 15];
    lstrcpyA(directory, gWorkDir);
    lstrcatA(directory, "\\User Tracks\\");
    int count = scan->ScanUserTrackDirectory(directory, &entries, paths, &offset, 0);
    delete[] directory;
    FileClose(paths);
    FILE* index = FileOpen("sa-utrax.dat", "wb");
    if (count == 1)
        FileWrite(index, *entries.first, sizeof(UserTrackEntry)); // sic: the loop writes it again
    for (unsigned i = 0; i < (unsigned)(entries.last - entries.first); ++i) {
        FileWrite(index, entries.first[i], sizeof(UserTrackEntry));
        operator delete(entries.first[i]); // re-read after the write, as the original does
    }
    FileClose(index);
    SetWorkDir("");
    g_c339e0 = 0;
    scan->m_scanState = 2;
    CoUninitialize();
    return 0;
}

// State 0: CreateThread(ThreadProc_5002f0, this) and state 1. Returns true only in states 2 and 3.
// 0x500470
bool CUserTracks::ScanUserTracks() {
    bool done = false;
    switch (m_scanState) {
        case 0:
            m_scanState = 1;
            m_hScanThread = CreateThread(NULL, 0, ThreadProc_5002f0, this, 0, &m_scanThreadId);
            done = false;
            break;
        case 1:
            done = false;
            break;
        case 2:
            done = true;
            break;
        case 3:
            done = true;
            break;
    }
    return done;
}

// 0x4ff680
bool __stdcall IsShortcutPath_4ff680(const char* path) {
    const char* ext = strrchr(path, '.');
    if (ext && !_stricmp(ext, ".lnk"))
        return true;
    return false;
}

// the scan thread killed, both scan files deleted
// 0x4ff6c0
void CUserTracks::StopScan_4ff6c0() {
    TerminateThread(m_hScanThread, 0);
    SetUserFilesWorkDir();
    DeleteFileA("sa-ufiles.dat");
    DeleteFileA("sa-utrax.dat");
    SetWorkDir("");
    m_scanState = 0;
}

// false while bank slot 0x28 holds the +0xde bank and the vehicle (params) idles in neutral

CUserTracks gUserTracks; // 0xbfaf34

// Shared audio state storage.
int g_c339e0 = 0;             // 0xc339e0
char gUserTrackRadioMode = 0; // 0xc339e4
