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
#include "AESound.h"
#include "Vehicle.h"
#include "UserTrackVector.h"
#include "CUserTrackPointerAllocator.h"
#include "UserTrackEntry.h"
#include "UserTrackExtension.h"
#include "CUserTrackStorageAllocator.h"
#include "MenuMgr.h"

// Helpers emitted with user-track pointer vectors. Names describe operations, not recovered template spellings.
typedef char CUserTracks_size_check[sizeof(CUserTracks) == 0x1c || sizeof(void*) != 4 ? 1 : -1];
typedef char CUserTrackEntryVector_size_check[sizeof(CUserTrackEntryVector) == 0x10 || sizeof(void*) != 4 ? 1 : -1];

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

// 0x4ff2e0
const char* Func_4ff2e0(const char* text, int character) { return strrchr(text, character); }

// std::bad_alloc's constructor from a message, its deleting destructor and its copy constructor: the out-of-line
// copies of the inline members of <exception> (the vtable is the imported one at 0x8ab3a0)
// 0x4ff2f0 target: ??0bad_alloc@std@@QAE@PBD@Z

// 0x4ff320 target: ??_Gbad_alloc@std@@UAEPAXI@Z

// 0x4ff350
int Func_4ff350(int a0, int a1) { return a1; }

// 0x4ff380
void CUserTracks::SetScanState(int a0) { m_scanState = a0; }

// sa-utrax.dat in the user files folder: 12-byte entries

// 0x4ff3d0
void CUserTracks::Shutdown() {
    if (m_bTracksLoaded && this->m_pTracks)
        RwFree(this->m_pTracks);
    CAEWMADecoder::Shutdown();
    CAEQTDecoder::Shutdown();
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
    m_pTracks = (UserTrackEntry*)RwMalloc(size, 0);
    FileRead(f, m_pTracks, size);
    FileClose(f);
    return true;
}

extern const GUID gShellLinkClass_8d484c = {0x00021401, 0x0000, 0x0000, {0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}}; // 0x8d484c (CLSID_ShellLink)
UserTrackExtension gUserTrackExtensions_93bea0[8] = {{{46, 111, 103, 103, 0, 0, 0, 0}, 1}, {{46, 109, 112, 51, 0, 0, 0, 0}, 4}, {{46, 119, 97, 118, 0, 0, 0, 0}, 2}, {{46, 119, 109, 97, 0, 0, 0, 0}, 3}, {{46, 119, 109, 118, 0, 0, 0, 0}, 3}, {{46, 97, 97, 99, 0, 0, 0, 0}, 4}, {{46, 109, 52, 97, 0, 0, 0, 0}, 4}, {{46, 109, 111, 118, 0, 0, 0, 0}, 4}}; // 0x93bea0

void* operator_new_852ef2(unsigned int sz); // 0x852ef2
// 0x4ff520
char* CUserTracks::ResolveShortcut(const char* path) {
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
    char* target = (char*)operator_new_852ef2(MAX_PATH); // sic: result not checked
    HRESULT hr = link->GetPath(target, MAX_PATH, &data, SLGP_SHORTPATH);
    file->Release();
    link->Release();
    return hr < 0 ? 0 : target;
}

// 0x4ff610
int CUserTracks::GetDecoder(const char* path) {
    path = strrchr(path, '.');
    if (!path)
        return 0;
    for (unsigned i = 0; i < sizeof(gUserTrackExtensions_93bea0) / sizeof(*gUserTrackExtensions_93bea0); ++i)
        if (!_stricmp(gUserTrackExtensions_93bea0[i].extension, path))
            return gUserTrackExtensions_93bea0[i].decoder;
    return 0;
}

bool FileSeek(FILE* file, int offset, int origin); // 0x548930

// 0x4ff470
char* CUserTracks::LoadTrackFilename(volatile intptr_t track) {
    int idx = (int)track; // the slot holds the int track index here; it is pointer-sized for the FILE* later
    if (idx >= m_nTracks) // sic: a negative track is not rejected
        return 0;
    SetUserFilesWorkDir();
    FILE* file = FileOpen("sa-ufiles.dat", "rb");
    track = (intptr_t)file; // the FILE* lives in the argument slot
    SetWorkDir("");
    if ((intptr_t)file < 0) // sic: sign test, a FILE* is never negative in user space
        return 0;

    // sic: the allocation, seek and read results are not checked
#define TRK (*(UserTrackEntry* volatile*)&m_pTracks + idx)
    char* path = new char[(TRK)->length + 1];
    FileSeek((FILE*)track, (m_pTracks + idx)->offset, SEEK_SET);
    FileRead((FILE*)track, path, (TRK)->length);
    FileClose((FILE*)track);
    path[(TRK)->length] = 0;
#undef TRK
    return path;
}

// Select a user track. Bound the search when the list contains only the previous track or
// every candidate is filtered by the original track-ID check.
// 0x4ff700
int CUserTracks::SelectTrackIndex() {
    unsigned short count = m_nTracks;
    if (!count || gMenu.m_PrefsPlayMode < 0 || (gMenu.m_PrefsPlayMode > 1 && gMenu.m_PrefsPlayMode != 2))
        return -1;
    if (gMenu.m_PrefsPlayMode > 1) {
        gMenu.m_PrefsLastUserTrackID = (int)(((unsigned)gMenu.m_PrefsLastUserTrackID + 1) % count);
        while (IsTrackRemoved(gMenu.m_PrefsLastUserTrackID))
            gMenu.m_PrefsLastUserTrackID = (int)(((unsigned)gMenu.m_PrefsLastUserTrackID + 1) % (unsigned)m_nTracks);
        return gMenu.m_PrefsLastUserTrackID;
    }
    int track;
    do {
        int last = m_nTracks;
        track = RandomTrackIndex(0, last - 1);
    } while (track == gMenu.m_PrefsLastUserTrackID || IsTrackRemoved(track));
    gMenu.m_PrefsLastUserTrackID = track;
    return track;
}

// 0x4ff7b0
char CUserTracks::GetPlayMode() { return gMenu.m_PrefsPlayMode; }

// 0x4ff7c0
void CUserTracks::SetCurrentTrackIndex(int a0) {
    if (a0 != -1) {
        gMenu.m_PrefsLastUserTrackID = a0;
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
#ifdef GTA_PORT
        throw std::bad_alloc();
#else
        throw std::bad_alloc((const char*)0); // MSVC's bad_alloc(const char*)
#endif
    return p;
}

// 0x4ff920 target: ??0bad_alloc@std@@QAE@ABV01@@Z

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
    m_bTracksLoaded = ok;
    struct {
        int v;
    } zero = {};
    memcpy(m_decoderOk, &zero.v, 4); // m_decoderOk[0..3] cleared in one dword store
    m_decoderOk[4] = 0;
    m_decoderOk[1] = 1;
    m_decoderOk[2] = 1;
    m_decoderOk[3] = CAEWMADecoder::InitLibrary(); // 0x512720: WMA decoder library loads
    m_decoderOk[4] = CAEQTDecoder::Startup();
    if (!m_decoderOk[4]) {
        gUserTrackExtensions_93bea0[1].decoder = 3; // MP3 fallback when QuickTime is unavailable
    }
    return true; // the original returns mov al,1 on both paths
}

// 0x4ffa40
CAEStreamingDecoder* CUserTracks::OpenTrack(int track) {
    if (!m_bTracksLoaded)
        return 0;
    if (track >= 0 && track < m_nTracks &&
        m_decoderOk[m_pTracks[track].decoder]) {
        char* file = LoadTrackFilename(track);
        if (file) {
            CAEStreamingDecoder* decoder = 0;
            if (m_pTracks[track].decoder == 4) {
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
                    switch (m_pTracks[track].decoder) {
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
__declspec(noinline) void* CUserTrackStorageAllocator::Allocate(unsigned int count) {
    void* p = 0;
    if (count != 0) {
        if (count > (unsigned)-1 / sizeof(UserTrackEntry*) || !(p = operator new(count * sizeof(UserTrackEntry*))))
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


// the C++ library's vector<T> length check (libcpmt xthrow.cpp: throws length_error; the code at 0x853034
// builds exception(const char* const&) and stores the length_error vtable 0x8d4be8)
namespace std {
__declspec(noreturn) void __cdecl _Xlength_error(const char* msg); // 0x853034
}


// 0x4ffe30
void CUserTrackEntryVector::Reserve(
unsigned int count) {
    if (count > (unsigned)-1 / sizeof(UserTrackEntry*)) {
        std::_Xlength_error("vector<T> too long");
    }
    unsigned int cap = (unsigned int)(end - first);
    if (cap < count) {
        UserTrackEntry** dst = (UserTrackEntry**)((CUserTrackStorageAllocator*)&field_c)->Allocate(count);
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
        std::_Xlength_error("vector<T> too long");
    } else if ((size += count) <= (unsigned int)(end - first)) {
        ;
    } else {
        unsigned int cap = (unsigned int)(end - first);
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


// Write the packed path and index files in the same traversal order.
// The original calls strlen/strcpy/strcat out of line (through their import slots).
#pragma function(strlen, strcpy, strcat)
// 0x4fffb0
int CUserTracks::ScanUserTrackDirectory(const char* directory, CUserTrackEntryVector* entries, FILE* index, int* offset, int depth) {
    if (depth >= 15)
        return 0;
    char* search = new char[lstrlenA(directory) + 6];
    lstrcpyA(search, directory);
    lstrcatA(search, "\\*.*");
    unsigned short size;
    int count = 0;
    WIN32_FIND_DATAA data;
    HANDLE find = FindFirstFileA(search, &data);
    delete[] search;
    int* total;
    if (find == INVALID_HANDLE_VALUE)
        goto done;
    total = offset; // the caller's offset, kept in ebx
    do {
        if (data.cFileName[0] == '.')
            continue;
        if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            char* path = new char[lstrlenA(directory) + lstrlenA(data.cFileName) + 2];
            lstrcpyA(path, directory);
            lstrcatA(path, "\\");
            lstrcatA(path, data.cFileName);
            count += ScanUserTrackDirectory(path, entries, index, total, depth + 1);
            delete[] path;
            continue;
        }
        const char* extension;
        if (!depth && (extension = strrchr(data.cFileName, '.')) != 0 && !_stricmp(extension, ".lnk")) {
            char* path = new char[lstrlenA(directory) + lstrlenA(data.cFileName) + 2];
            lstrcpyA(path, directory);
            lstrcatA(path, "\\");
            lstrcatA(path, data.cFileName);
            offset = (int*)path; // the original reuses the parameter slot for this
            char* target = this->ResolveShortcut(path);
            delete[] (char*)offset;
            if (!target)
                continue;
            const DWORD attributes = GetFileAttributesA(target);
            if (attributes != INVALID_FILE_ATTRIBUTES) {
                if (attributes & FILE_ATTRIBUTE_DIRECTORY) {
                    count += ScanUserTrackDirectory(target, entries, index, total, 1);
                    delete[] target;
                    continue;
                }
                if (this->GetDecoder(target)) {
                    size = (unsigned short)lstrlenA(target);
                    offset = (int*)operator new(sizeof(UserTrackEntry));
                    ((UserTrackEntry*)offset)->offset = *total;
                    ((UserTrackEntry*)offset)->length = size;
                    ((UserTrackEntry*)offset)->decoder = this->GetDecoder(target);
                    FileWrite(index, target, size);
                    UserTrackEntry* entry = (UserTrackEntry*)offset;
                    entries->PushBack(&entry);
                    ++count;
                    *total += size;
                }
            }
            delete[] target;
            continue;
        }
        if (!this->GetDecoder(data.cFileName))
            continue;
        char* path = new char[lstrlenA(directory) + lstrlenA(data.cFileName) + 2];
        lstrcpyA(path, directory);
        lstrcatA(path, "\\");
        lstrcatA(path, data.cFileName);
        size = (unsigned short)lstrlenA(path);
        offset = (int*)operator new(sizeof(UserTrackEntry));
        ((UserTrackEntry*)offset)->offset = *total;
        ((UserTrackEntry*)offset)->length = size;
        ((UserTrackEntry*)offset)->decoder = this->GetDecoder(path);
        FileWrite(index, path, size);
        delete[] path;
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
    int offset = 0;
    CoInitialize(0);
    // the original's frame has a dead dword after the vector (slot at ebp-0x14, never referenced): CUserTrackEntryVector::field_c
    CUserTrackEntryVector entries;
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
    gMenu.m_PrefsLastUserTrackID = 0;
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

// Small out-of-line accessors recovered from retail; original owning type is unestablished.
// 0x4ff8a0
unsigned Func_4ff8a0() { return 0x3fffffff; }

// 0x4ffc70
unsigned Func_4ffc70() { return 0x3fffffff; }


// Constant-return routines retained by retail; original owning type is unestablished.
// 0x4ff9c0
unsigned Func_4ff9c0() { return 0; }


// Retail leaf entries return incoming ECX without accessing storage. The owning
// types are unestablished; fastcall adapters preserve the observed x86 ABI.
// 0x4ff840
void* __fastcall Func_4ff840(void* self) { return self; }
