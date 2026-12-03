// User-track loading, scanning, decoder selection and emitted container helpers.
// Unit row 0x4ff2d9-0x507360 (no RTTI; among audio classes): CUserTracks (AEUserTracks.h), a thread starter, small helpers of unknown classes.
#include <windows.h>
#include "AESoundManager.h"
#include "AudioEngine.h"
#include "SurfaceInfos.h"
#include "Pad.h"
#include <shlobj.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include <new>
#include <stdlib.h>
#include "AEUserTracks.h"
#include "AEDataStream.h"
#include "AEQTDecoder.h"
#include "AEVorbisDecoder.h"
#include "AEWaveDecoder.h"
#include "AEWMADecoder.h"
#include "AEAudioEntity.h"
#include "AESound.h"
#include "Vehicle.h"
#include "UserTrackVector.h"


extern int g_c339e0; // 0xc339e0
extern int g_c0fd74; // 0xc0fd74
extern char g_c339e4; // 0xc339e4
extern int g_bfaf60; // 0xbfaf60
extern char g_bfaf58; // 0xbfaf58

DWORD WINAPI ThreadProc_5002f0(LPVOID param); // 0x5002f0, gets the object as its parameter


// Helpers emitted with user-track pointer vectors. Names describe operations, not recovered template spellings.
typedef char CUserTracks_size_check[sizeof(CUserTracks) == 0x1c || sizeof(void*) != 4 ? 1 : -1];
typedef char CUserTrackEntryVector_size_check[sizeof(CUserTrackEntryVector) == 0xc || sizeof(void*) != 4 ? 1 : -1];

class CUserTrackPointerAllocator {
public:
    void Deallocate(int address, int count); // 0x4ff880
    int* ConstructElement(int* destination, int* source); // 0x4ff950
    int* CopyElement(int* destination, int* source); // 0x4ffd40
    int MoveElements(int* first, int* last, int destination); // 0x4ffdd0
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
FILE* FileOpen(const char* name, const char* mode); // 0x5488a0
int   FileRead(FILE* f, void* buf, int size);       // 0x5488f0
int   FileClose(FILE* f);                           // 0x548970
int   FileGetSize(FILE* f);                         // 0x548980
void  SetWorkDir(const char* dir);                  // 0x548760
void  SetUserFilesWorkDir();                        // 0x548800
void* RwMalloc(unsigned size, int hint);            // 0x778660
bool  InitLibrary_512720();                                // 0x512720: WMA decoder library loads
bool  InitLibrary();                                // 0x4f2fb0: QuickTime starts
extern int g_93beb4;                                // 0x93beb4


// 0x4ff2e0
const char* Func_4ff2e0(const char* text, int character) { return strrchr(text, character); }

// 0x8ab3a0
extern char g_vt_bad_alloc_8ab3a0[];
// 0x85633a
struct CExceptionCtor_85633a { void Func_85633a(const char* const& message); };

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
void RwFree(void* p); // 0x778680
void ShutDownWma_4ff(); // 0x5127a0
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
    long offset;
    unsigned length;
    int decoder;
};
struct UserTrackExtension {
    char extension[8];
    int decoder;
};
extern const UserTrackExtension gUserTrackExtensions_93bea0[8]; // 0x93bea0
extern const CLSID gShellLinkClass_8d484c; // 0x8d484c

void* Func_852ef2(unsigned int sz); // 0x852ef2
// 0x4ff520
char* __stdcall ResolveUserTrackShortcut(const char* path) {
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
int __stdcall GetUserTrackDecoder(const char* path) {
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

// 0x4ff62c
// Draft: the original takes its string in EAX and reloads it from the caller's [ebp+8] on
// later iterations (ebp is never set up here); this uses the stack argument throughout.
int __stdcall Func_4ff62c(const char* name) {
    const UserTrackExtension* e = gUserTrackExtensions_93bea0;
    for (unsigned off = 0; off < 0x60; off += 0xc, ++e)
        if (!_stricmp(e->extension, name))
            return e->decoder;
    return 0;
}

bool FileSeek(FILE* file, long offset, int origin); // 0x548930
int RandomTrackIndex_4ff(int first, int last); // 0x4e4240
bool IsTrackRemoved(int track); // 0x4f32c0

// 0x4ff470
char* CUserTracks::LoadTrackFilename(int track) {
    CUserTracks* tracks = this;
    if (track >= (unsigned short)tracks->m_nTracks) // sic: a negative track is not rejected
        return 0;
    SetUserFilesWorkDir();
    FILE* file = FileOpen("sa-ufiles.dat", "rb");
    SetWorkDir("");
    if ((intptr_t)file < 0) // sic: sign test, a FILE* is never negative in user space
        return 0;

    const UserTrackEntry* entry = &((const UserTrackEntry*)tracks->m_pTracks)[track];
    // sic: malloc result, seek and read results are not checked
    char* path = (char*)malloc(entry->length + 1);
    FileSeek(file, entry->offset, SEEK_SET);
    FileRead(file, path, entry->length);
    FileClose(file);
    path[entry->length] = 0;
    return path;
}

// Select a user track. Bound the search when the list contains only the previous track or
// every candidate is filtered by the original track-ID check.
// 0x4ff700
int CUserTracks::SelectTrackIndex() {
    CUserTracks* tracks = this;
    int count = (unsigned short)tracks->m_nTracks;
    if (!count || g_c339e4 < 0)
        return -1;
    if (g_c339e4 > 1) {
        if (g_c339e4 != 2)
            return -1;
        for (int i = 0; i < count; ++i) {
            g_c339e0 = (int)(((unsigned)g_c339e0 + 1) % (unsigned)tracks->m_nTracks);
            if (!IsTrackRemoved(g_c339e0))
                return g_c339e0;
        }
        return -1;
    }

    int eligible = 0;
    for (int track = 0; track < count; ++track)
        if (!IsTrackRemoved(track) && (count == 1 || track != g_c339e0))
            ++eligible;
    if (!eligible)
        return -1;
    int rank = RandomTrackIndex_4ff(0, eligible - 1);
    for (int track = 0; track < count; ++track) {
        if (!IsTrackRemoved(track) && (count == 1 || track != g_c339e0) && rank-- == 0) {
            g_c339e0 = track;
            return track;
        }
    }
    return -1;
}

// 0x4ff7b0
char CUserTracks::GetPlayMode() { return g_c339e4; }

// 0x4ff7c0
void CUserTracks::SetCurrentTrackIndex(int a0) {
    if (a0 != -1) {
        g_c339e0 = a0;
    }
}

// 0x4ff7f0
int CUserTrackEntryVector::ElementAddress(int a0) { return (intptr_t)first + a0 * 4; }

// 0x4ff800
int CUserTrackEntryVector::ContainsAddress(int a0) {
    if ((unsigned)a0 < (uintptr_t)last && (unsigned)(uintptr_t)first <= a0) {
        return 1;
    }
    return 0;
}

// 0x4ff880
void CUserTrackPointerAllocator::Deallocate(int a0, int a1) { operator delete((void*)a0); }

// 0x4ff8b0
int Func_4ff8b0(int a0) { return a0; }

// 0x4ff8c0
void* Func_4ff8c0(unsigned int count) {
    void* p = 0;
    if (count != 0 && (count > 0x3fffffff || (p = operator new(count * 4)) == 0))
#ifdef GTA_PORT
        throw std::bad_alloc();
#else
        throw std::bad_alloc((const char*)0); // MSVC's bad_alloc(const char*)
#endif
    return p;
}

// 0x856442
struct CExceptionCopy_856442 { void Func_856442(const std::bad_alloc* other); };

// 0x4ff920
std::bad_alloc* __fastcall Func_4ff920(std::bad_alloc* self, int, const std::bad_alloc* other) {
    reinterpret_cast<CExceptionCopy_856442*>(self)->Func_856442(other);
    *(void**)self = g_vt_bad_alloc_8ab3a0;
    return self;
}

// 0x4ff940
int Func_4ff940(int a0) { return a0; }

// 0x4ff950
int* CUserTrackPointerAllocator::ConstructElement(int* p0, int* p1) {
    if (p0) {
        *p0 = *p1;
    }
    return p0;
}

// 0x4ff970
int Func_4ff970(int a0) { return a0; }

// 0x4ff980
unsigned char __fastcall Func_4ff980(unsigned int value) {
    union { unsigned int u; unsigned char b[4]; } v;
    v.u = value;
    return v.b[3];
}

// 0x4ff9a0
int* Func_4ff9a0(int* p0, int* p1) {
    if (p0) {
        *p0 = *p1;
    }
    return p0;
}

// 0x4ff9d0
int Func_4ff9d0(int* p0, int* p1, int a2) { int n = p1 - p0; return (intptr_t)memmove((void*)a2, p0, n * sizeof(int)) + n * sizeof(int); }

// 0x4ffa00
void CUserTracks::Initialise() {
    unsigned char ok = LoadUserTracks();
    field_19 = ok;
    field_18 = ok;
    struct { int v; } zero = {};
    *(int*)this = zero.v; // field_0..m_bWMAAvailable cleared in one dword store
    m_bQTAvailable = 0;
    field_1 = 1;
    field_2 = 1;
    m_bWMAAvailable = InitLibrary_512720();
    m_bQTAvailable = InitLibrary();
    if (!m_bQTAvailable) {
        g_93beb4 = 3;
    }
}

// 0x4ffa40
CAEStreamingDecoder* CUserTracks::OpenTrack(int track) {
    if (!field_18)
        return 0;
    if (track < 0 || track >= (unsigned short)m_nTracks)
        return 0;
    if (!((const unsigned char*)this)[((const UserTrackEntry*)m_pTracks)[track].decoder])
        return 0;
    char* file = LoadTrackFilename(track);
    if (!file)
        return 0;
    CAEStreamingDecoder* decoder = 0;
    if (((const UserTrackEntry*)m_pTracks)[track].decoder == 4) {
        decoder = new CAEQTDecoder(file, track);
        return decoder;
    }
    CAEDataStream* stream = new CAEDataStream(track, file, 0, 0, false);
    if (stream) {
        SetUserFilesWorkDir();
        bool ready = stream->Initialise();
        SetWorkDir("");
        if (ready) {
            switch (((const UserTrackEntry*)m_pTracks)[track].decoder) {
            case 1: decoder = new CAEVorbisDecoder(stream, true); break;
            case 2: decoder = new CAEWaveDecoder(stream); break;
            case 3: decoder = new CAEWMADecoder(stream); break;
            }
        }
        if (!decoder) {
            stream->~CAEDataStream();
            operator delete(stream);
        }
    }
    return decoder;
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
        if (count > 0x3fffffff || !(p = operator_new_8535ae(count * 4)))
#ifdef GTA_PORT
            throw std::bad_alloc();
#else
            throw std::bad_alloc((const char*)0); // MSVC's bad_alloc(const char*)
#endif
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
int* CUserTrackPointerAllocator::CopyElement(int* p0, int* p1) {
    if (p0) {
        *p0 = *p1;
    }
    return p0;
}

// 0x4ffd60
int Func_4ffd60(int* p0, int* p1, int a2) { int n = p1 - p0; return (intptr_t)memmove((void*)a2, p0, n * sizeof(int)) + n * sizeof(int); }

// 0x4ffdb0
int* Func_4ffdb0(int a0, int* p1, int* p2) {
    if (p1) {
        *p1 = *p2;
    }
    return p1;
}

// 0x4ffdd0
int CUserTrackPointerAllocator::MoveElements(int* p0, int* p1, int a2) { int n = p1 - p0; return (intptr_t)memmove((void*)a2, p0, n * sizeof(int)) + n * sizeof(int); }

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
    if (count > 0x3fffffff) {
        ThrowLengthError_853034("vector<T> too long");
    }
    unsigned int cap = (unsigned int)(end - first);
    if (cap < count) {
        int* dst = (int*)((CUserTrackStorageAllocator*)((char*)this + 0xc))->Allocate(count);
        memmove(dst, first, (last - first) * sizeof(int));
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
void CUserTrackEntryVector::ClearStorage() {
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
void CUserTrackEntryVector::PushBack(const int* value) {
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
void* operator_new_8535ae(unsigned size); // 0x8535ae (cdecl, 12-byte entries)
extern char gWorkDir[128]; // 0xbfed40

// Write the packed path and index files in the same traversal order.
// The original calls strlen/strcpy/strcat out of line (through their import slots).
#pragma function(strlen, strcpy, strcat)
// 0x4fffb0
int CUserTracks::ScanUserTrackDirectory(const char* directory, CUserTrackEntryVector* entries, FILE* index, long* offset, int depth) {
    if (depth >= 15)
        return 0;
    int count = 0;
    char* search = (char*)malloc(strlen(directory) + 6);
    strcpy(search, directory);
    strcat(search, "\\*.*");
    WIN32_FIND_DATAA data;
    HANDLE find = FindFirstFileA(search, &data);
    free(search);
    if (find == INVALID_HANDLE_VALUE)
        return count;
    long* total = offset; // the caller's offset, kept in ebx
    do {
        if (data.cFileName[0] == '.')
            continue;
        if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            char* path = (char*)malloc(strlen(directory) + strlen(data.cFileName) + 2);
            strcpy(path, directory);
            strcat(path, "\\");
            strcat(path, data.cFileName);
            count += ScanUserTrackDirectory(path, entries, index, total, depth + 1);
            free(path);
            continue;
        }
        const char* extension = strrchr(data.cFileName, '.');
        if (!depth && extension && !_stricmp(extension, ".lnk")) {
            char* path = (char*)malloc(strlen(directory) + strlen(data.cFileName) + 2);
            strcpy(path, directory);
            strcat(path, "\\");
            strcat(path, data.cFileName);
            offset = (long*)path; // the original reuses the parameter slot for this
            char* target = ResolveUserTrackShortcut(path);
            free(offset);
            if (!target)
                continue;
            const DWORD attributes = GetFileAttributesA(target);
            if (attributes == INVALID_FILE_ATTRIBUTES) {
                free(target);
                continue;
            }
            if (attributes & FILE_ATTRIBUTE_DIRECTORY) {
                count += ScanUserTrackDirectory(target, entries, index, total, 1);
                free(target);
                continue;
            }
            if (!GetUserTrackDecoder(target)) {
                free(target);
                continue;
            }
            const unsigned size = (unsigned short)strlen(target);
            UserTrackEntry* entry = (UserTrackEntry*)operator_new_8535ae(sizeof(UserTrackEntry));
            entry->offset = *total;
            entry->length = size;
            offset = (long*)entry;
            ((UserTrackEntry*)offset)->decoder = GetUserTrackDecoder(target);
            FileWrite(index, target, size);
            entries->PushBack((const int*)&offset);
            ++count;
            *total += size;
            free(target);
            continue;
        }
        if (!GetUserTrackDecoder(data.cFileName))
            continue;
        char* path = (char*)malloc(strlen(directory) + strlen(data.cFileName) + 2);
        strcpy(path, directory);
        strcat(path, "\\");
        strcat(path, data.cFileName);
        const unsigned size = (unsigned short)strlen(path);
        UserTrackEntry* entry = (UserTrackEntry*)operator_new_8535ae(sizeof(UserTrackEntry));
        entry->offset = *total;
        entry->length = size;
        offset = (long*)entry;
        ((UserTrackEntry*)offset)->decoder = GetUserTrackDecoder(path);
        FileWrite(index, path, size);
        free(path);
        entries->PushBack((const int*)&offset);
        ++count;
        *total += size;
    } while (FindNextFileA(find, &data));
    FindClose(find);
    return count;
}
#pragma intrinsic(strlen, strcpy, strcat)

// 0x5002f0
DWORD WINAPI ThreadProc_5002f0(LPVOID param) {
    CUserTracks* scan = (CUserTracks*)param;
    HRESULT com = CoInitialize(0);
    SetUserFilesWorkDir();
    FILE* paths = FileOpen("sa-ufiles.dat", "wb");
    FILE* index = paths ? FileOpen("sa-utrax.dat", "wb") : 0;
    bool ok = false;
    if (index) {
        char directory[sizeof(gWorkDir) + sizeof("\\User Tracks\\")];
        strcpy(directory, gWorkDir);
        strcat(directory, "\\User Tracks\\");
        long offset = 0;
        CUserTrackEntryVector entries = {0, 0, 0};
        ok = scan->ScanUserTrackDirectory(directory, &entries, index, &offset, 0) >= 0;
        if (FileClose(index))
            ok = false;
    }
    if (paths && FileClose(paths))
        ok = false;
    SetWorkDir("");
    if (SUCCEEDED(com))
        CoUninitialize();
    if (ok)
        g_c339e0 = 0;
    scan->m_scanState = ok ? 2 : 3;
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
