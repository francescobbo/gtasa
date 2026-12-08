// kernel32 / winmm on POSIX: files, threads, synchronisation, time, memory, strings, system info.
// Overlapped reads complete at once (the CD streaming code accepts a TRUE ReadFile as "done").
#include "platform.h"

#include <mmsystem.h>

#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <fnmatch.h>
#ifdef __APPLE__
#include <mach-o/dyld.h>
#include <mach/mach.h>
#include <sys/mount.h>
#include <sys/sysctl.h>
#else
#include <sys/statfs.h>
#include <sys/sysinfo.h>
#endif
#include <pthread.h>
#include <sched.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#include <algorithm>
#include <condition_variable>
#include <mutex>
#include <string>
#include <vector>

using port::Object;

// ---- errors ----
static thread_local DWORD tLastError = 0;

extern "C" DWORD GetLastError(void) { return tLastError; }
extern "C" void SetLastError(DWORD e) { tLastError = e; }
static void SetErrno() { tLastError = port::ErrorFromErrno(errno); }

// ---- waitable objects ----
namespace {

// Something WaitForSingleObject can wait on: `Signalled` is checked and consumed under `m`.
struct Waitable : Object {
    std::mutex m;
    std::condition_variable cv;
    explicit Waitable(Kind k) : Object(k) {}
    virtual bool TryAcquire() = 0;  // with m held: signalled? then consume (auto-reset, count, ownership)
};

struct ThreadObj : Waitable {
    pthread_t th{};
    LPTHREAD_START_ROUTINE start = nullptr;
    LPVOID param = nullptr;
    bool suspended = false, done = false, closed = false;
    DWORD exitCode = 259;  // STILL_ACTIVE
    int priority = THREAD_PRIORITY_NORMAL;
    ThreadObj() : Waitable(Thread) {}
    bool TryAcquire() override { return done; }
};

struct EventObj : Waitable {
    bool manual, state;
    EventObj(bool m_, bool s) : Waitable(Event), manual(m_), state(s) {}
    bool TryAcquire() override {
        if (!state)
            return false;
        if (!manual)
            state = false;
        return true;
    }
};

struct SemaphoreObj : Waitable {
    LONG count, max;
    SemaphoreObj(LONG c, LONG mx) : Waitable(Semaphore), count(c), max(mx) {}
    bool TryAcquire() override {
        if (count <= 0)
            return false;
        count--;
        return true;
    }
};

struct MutexObj : Waitable {
    pthread_t owner{};
    bool owned = false;
    int recursion = 0;
    MutexObj() : Waitable(Mutex) {}
    bool TryAcquire() override {
        if (owned && !pthread_equal(owner, pthread_self()))
            return false;
        owner = pthread_self();
        owned = true;
        recursion++;
        return true;
    }
};

struct FileObj : Object {
    int fd;
    explicit FileObj(int f) : Object(File), fd(f) {}
};

struct FindObj : Object {
    std::vector<std::string> names;
    std::string dir;
    size_t next = 0;
    FindObj() : Object(Find) {}
};

// pseudo-handle of GetCurrentThread
const HANDLE kCurrentThread = (HANDLE)(intptr_t)-2;
thread_local int tCurrentPriority = THREAD_PRIORITY_NORMAL;

template <class T> T* As(HANDLE h, Object::Kind k) {
    if (!h || h == INVALID_HANDLE_VALUE || h == kCurrentThread)
        return nullptr;
    Object* o = (Object*)h;
    return o->kind == k ? (T*)o : nullptr;
}

}  // namespace

static void* ThreadMain(void* arg) {
    ThreadObj* t = (ThreadObj*)arg;
    {
        std::unique_lock<std::mutex> l(t->m);
        t->cv.wait(l, [t] { return !t->suspended; });
    }
    tCurrentPriority = t->priority;
    DWORD code = t->start(t->param);
    bool del;
    {
        std::lock_guard<std::mutex> l(t->m);
        t->exitCode = code;
        t->done = true;
        del = t->closed;
    }
    t->cv.notify_all();
    if (del)
        delete t;
    return nullptr;
}

extern "C" {

HANDLE CreateThread(LPSECURITY_ATTRIBUTES, SIZE_T stack, LPTHREAD_START_ROUTINE start, LPVOID param, DWORD flags,
                    LPDWORD id) {
    ThreadObj* t = new ThreadObj;
    t->start = start;
    t->param = param;
    t->suspended = (flags & CREATE_SUSPENDED) != 0;
    pthread_attr_t a;
    pthread_attr_init(&a);
    // 64-bit code needs more stack than the 32-bit original asked for
    pthread_attr_setstacksize(&a, std::max<size_t>(stack * 4, 1 << 20));
    pthread_attr_setdetachstate(&a, PTHREAD_CREATE_DETACHED);
    int r = pthread_create(&t->th, &a, ThreadMain, t);
    pthread_attr_destroy(&a);
    if (r) {
        delete t;
        tLastError = port::ErrorFromErrno(r);
        return NULL;
    }
    if (id) {
#ifdef __APPLE__
        mach_port_t mp = pthread_mach_thread_np(t->th);
        *id = (DWORD)mp;
#else
        *id = (DWORD)(uintptr_t)t;  // the thread's kernel id is known only inside it; callers keep it as a number
#endif
    }
    return (HANDLE)t;
}

DWORD ResumeThread(HANDLE h) {
    ThreadObj* t = As<ThreadObj>(h, Object::Thread);
    if (!t)
        return (DWORD)-1;
    DWORD prev;
    {
        std::lock_guard<std::mutex> l(t->m);
        prev = t->suspended ? 1 : 0;
        t->suspended = false;
    }
    t->cv.notify_all();
    return prev;
}

DWORD SuspendThread(HANDLE) { PORT_UNIMPLEMENTED("no POSIX equivalent; not called by the game so far"); }

BOOL TerminateThread(HANDLE h, DWORD code) {
    ThreadObj* t = As<ThreadObj>(h, Object::Thread);
    if (!t)
        return FALSE;
    std::unique_lock<std::mutex> l(t->m);
    if (!t->done) {
        pthread_cancel(t->th);
        t->exitCode = code;
        t->done = true;
    }
    l.unlock();
    t->cv.notify_all();
    return TRUE;
}

BOOL SetThreadPriority(HANDLE h, int p) {
    if (h == kCurrentThread) {
        tCurrentPriority = p;
        return TRUE;
    }
    ThreadObj* t = As<ThreadObj>(h, Object::Thread);
    if (!t)
        return FALSE;
    t->priority = p;  // a scheduling hint only; macOS QoS is left at the default
    return TRUE;
}

int GetThreadPriority(HANDLE h) {
    if (h == kCurrentThread)
        return tCurrentPriority;
    ThreadObj* t = As<ThreadObj>(h, Object::Thread);
    return t ? t->priority : 0x7fffffff;  // THREAD_PRIORITY_ERROR_RETURN
}

HANDLE GetCurrentThread(void) { return kCurrentThread; }
#ifdef __APPLE__
DWORD GetCurrentThreadId(void) { return (DWORD)pthread_mach_thread_np(pthread_self()); }
#else
DWORD GetCurrentThreadId(void) { return (DWORD)gettid(); }
#endif

HANDLE CreateEventA(LPSECURITY_ATTRIBUTES, BOOL manual, BOOL initial, LPCSTR) {
    return (HANDLE) new EventObj(manual != 0, initial != 0);
}

static BOOL SetEventState(HANDLE h, bool s) {
    EventObj* e = As<EventObj>(h, Object::Event);
    if (!e)
        return FALSE;
    {
        std::lock_guard<std::mutex> l(e->m);
        e->state = s;
    }
    if (s)
        e->cv.notify_all();
    return TRUE;
}
BOOL SetEvent(HANDLE h) { return SetEventState(h, true); }
BOOL ResetEvent(HANDLE h) { return SetEventState(h, false); }

HANDLE CreateSemaphoreA(LPSECURITY_ATTRIBUTES, LONG initial, LONG max, LPCSTR) {
    return (HANDLE) new SemaphoreObj(initial, max);
}

BOOL ReleaseSemaphore(HANDLE h, LONG n, LPLONG prev) {
    SemaphoreObj* s = As<SemaphoreObj>(h, Object::Semaphore);
    if (!s)
        return FALSE;
    {
        std::lock_guard<std::mutex> l(s->m);
        if (s->count + n > s->max) {
            tLastError = 298;  // ERROR_TOO_MANY_POSTS
            return FALSE;
        }
        if (prev)
            *prev = s->count;
        s->count += n;
    }
    s->cv.notify_all();
    return TRUE;
}

HANDLE CreateMutexA(LPSECURITY_ATTRIBUTES, BOOL initialOwner, LPCSTR) {
    MutexObj* m = new MutexObj;
    if (initialOwner)
        m->TryAcquire();
    return (HANDLE)m;
}

BOOL ReleaseMutex(HANDLE h) {
    MutexObj* m = As<MutexObj>(h, Object::Mutex);
    if (!m)
        return FALSE;
    {
        std::lock_guard<std::mutex> l(m->m);
        if (!m->owned || !pthread_equal(m->owner, pthread_self()))
            return FALSE;
        if (--m->recursion == 0)
            m->owned = false;
    }
    m->cv.notify_all();
    return TRUE;
}

DWORD WaitForSingleObjectEx(HANDLE h, DWORD ms, BOOL) {
    Object* o = (Object*)h;
    if (!h || h == INVALID_HANDLE_VALUE) {
        tLastError = 6;
        return WAIT_FAILED;
    }
    if (o->kind == Object::File)
        return WAIT_OBJECT_0;  // overlapped reads complete at once
    if (o->kind == Object::Find)
        return WAIT_FAILED;
    Waitable* w = (Waitable*)o;
    std::unique_lock<std::mutex> l(w->m);
    if (ms == INFINITE) {
        w->cv.wait(l, [w] { return w->TryAcquire(); });
        return WAIT_OBJECT_0;
    }
    return w->cv.wait_for(l, std::chrono::milliseconds(ms), [w] { return w->TryAcquire(); }) ? WAIT_OBJECT_0
                                                                                              : WAIT_TIMEOUT;
}

DWORD WaitForSingleObject(HANDLE h, DWORD ms) { return WaitForSingleObjectEx(h, ms, FALSE); }

BOOL CloseHandle(HANDLE h) {
    if (!h || h == INVALID_HANDLE_VALUE || h == kCurrentThread)
        return FALSE;
    Object* o = (Object*)h;
    switch (o->kind) {
        case Object::File:
            close(((FileObj*)o)->fd);
            delete o;
            return TRUE;
        case Object::Thread: {
            ThreadObj* t = (ThreadObj*)o;
            std::unique_lock<std::mutex> l(t->m);
            if (!t->done) {  // the thread frees itself when it ends
                t->closed = true;
                return TRUE;
            }
            l.unlock();
            delete t;
            return TRUE;
        }
        default:
            delete o;
            return TRUE;
    }
}

// ---- critical sections (recursive, as on Windows) ----
void InitializeCriticalSection(LPCRITICAL_SECTION cs) {
    memset(cs, 0, sizeof(*cs));
    pthread_mutex_t* m = new pthread_mutex_t;
    pthread_mutexattr_t a;
    pthread_mutexattr_init(&a);
    pthread_mutexattr_settype(&a, PTHREAD_MUTEX_RECURSIVE);
    pthread_mutex_init(m, &a);
    pthread_mutexattr_destroy(&a);
    cs->DebugInfo = m;
}
void DeleteCriticalSection(LPCRITICAL_SECTION cs) {
    pthread_mutex_t* m = (pthread_mutex_t*)cs->DebugInfo;
    if (m) {
        pthread_mutex_destroy(m);
        delete m;
    }
    cs->DebugInfo = nullptr;
}
void EnterCriticalSection(LPCRITICAL_SECTION cs) { pthread_mutex_lock((pthread_mutex_t*)cs->DebugInfo); }
void LeaveCriticalSection(LPCRITICAL_SECTION cs) { pthread_mutex_unlock((pthread_mutex_t*)cs->DebugInfo); }

LONG InterlockedIncrement(LONG volatile* p) { return __atomic_add_fetch(p, 1, __ATOMIC_SEQ_CST); }
LONG InterlockedDecrement(LONG volatile* p) { return __atomic_sub_fetch(p, 1, __ATOMIC_SEQ_CST); }
LONG InterlockedExchange(LONG volatile* p, LONG v) { return __atomic_exchange_n(p, v, __ATOMIC_SEQ_CST); }

// ---- files ----
HANDLE CreateFileA(LPCSTR name, DWORD access, DWORD, LPSECURITY_ATTRIBUTES, DWORD disposition, DWORD, HANDLE) {
    std::string p = port::Path(name);
    int flags = (access & GENERIC_WRITE) ? ((access & GENERIC_READ) ? O_RDWR : O_WRONLY) : O_RDONLY;
    switch (disposition) {
        case CREATE_NEW: flags |= O_CREAT | O_EXCL; break;
        case CREATE_ALWAYS: flags |= O_CREAT | O_TRUNC; break;
        case OPEN_ALWAYS: flags |= O_CREAT; break;
        case 5 /* TRUNCATE_EXISTING */: flags |= O_TRUNC; break;
        default: break;
    }
    struct stat st;
    bool existed = stat(p.c_str(), &st) == 0;
    if (existed && S_ISDIR(st.st_mode)) {
        tLastError = 5;
        return INVALID_HANDLE_VALUE;
    }
    int fd = open(p.c_str(), flags, 0644);
    if (fd < 0) {
        SetErrno();
        return INVALID_HANDLE_VALUE;
    }
    tLastError = (existed && (disposition == CREATE_ALWAYS || disposition == OPEN_ALWAYS)) ? ERROR_ALREADY_EXISTS : 0;
    return (HANDLE) new FileObj(fd);
}

BOOL ReadFile(HANDLE h, LPVOID buf, DWORD n, LPDWORD nRead, LPOVERLAPPED ov) {
    FileObj* f = As<FileObj>(h, Object::File);
    if (!f) {
        tLastError = 6;
        return FALSE;
    }
    ssize_t r = ov ? pread(f->fd, buf, n, (off_t)(((uint64_t)ov->OffsetHigh << 32) | ov->Offset))
                   : read(f->fd, buf, n);
    if (r < 0) {
        SetErrno();
        return FALSE;
    }
    if (nRead)
        *nRead = (DWORD)r;
    if (ov) {
        ov->Internal = 0;
        ov->InternalHigh = (ULONG_PTR)r;
        if (ov->hEvent)
            SetEvent(ov->hEvent);
    }
    return TRUE;
}

BOOL WriteFile(HANDLE h, LPCVOID buf, DWORD n, LPDWORD written, LPOVERLAPPED ov) {
    FileObj* f = As<FileObj>(h, Object::File);
    if (!f) {
        tLastError = 6;
        return FALSE;
    }
    ssize_t r = ov ? pwrite(f->fd, buf, n, (off_t)(((uint64_t)ov->OffsetHigh << 32) | ov->Offset))
                   : write(f->fd, buf, n);
    if (r < 0) {
        SetErrno();
        return FALSE;
    }
    if (written)
        *written = (DWORD)r;
    if (ov) {
        ov->Internal = 0;
        ov->InternalHigh = (ULONG_PTR)r;
    }
    return TRUE;
}

BOOL GetOverlappedResult(HANDLE, LPOVERLAPPED ov, LPDWORD n, BOOL) {
    if (n)
        *n = (DWORD)ov->InternalHigh;
    return ov->Internal == 0;
}

DWORD SetFilePointer(HANDLE h, LONG lo, LPLONG hi, DWORD method) {
    FileObj* f = As<FileObj>(h, Object::File);
    if (!f) {
        tLastError = 6;
        return INVALID_FILE_SIZE;
    }
    off_t off = hi ? (off_t)(((int64_t)*hi << 32) | (uint32_t)lo) : (off_t)lo;
    int whence = method == FILE_CURRENT ? SEEK_CUR : method == FILE_END ? SEEK_END : SEEK_SET;
    off_t r = lseek(f->fd, off, whence);
    if (r < 0) {
        SetErrno();
        return INVALID_FILE_SIZE;
    }
    if (hi)
        *hi = (LONG)(r >> 32);
    tLastError = 0;
    return (DWORD)r;
}

DWORD GetFileSize(HANDLE h, LPDWORD hi) {
    FileObj* f = As<FileObj>(h, Object::File);
    struct stat st;
    if (!f || fstat(f->fd, &st)) {
        tLastError = 6;
        return INVALID_FILE_SIZE;
    }
    if (hi)
        *hi = (DWORD)((uint64_t)st.st_size >> 32);
    return (DWORD)st.st_size;
}

BOOL DeleteFileA(LPCSTR name) {
    if (unlink(port::Path(name).c_str())) {
        SetErrno();
        return FALSE;
    }
    return TRUE;
}

BOOL CreateDirectoryA(LPCSTR name, LPSECURITY_ATTRIBUTES) {
    if (mkdir(port::Path(name).c_str(), 0755)) {
        SetErrno();
        return FALSE;
    }
    return TRUE;
}

static DWORD AttributesOf(const struct stat& st) {
    DWORD a = S_ISDIR(st.st_mode) ? FILE_ATTRIBUTE_DIRECTORY : 0;
    if (!(st.st_mode & S_IWUSR))
        a |= FILE_ATTRIBUTE_READONLY;
    return a ? a : FILE_ATTRIBUTE_NORMAL;
}

DWORD GetFileAttributesA(LPCSTR name) {
    struct stat st;
    if (stat(port::Path(name).c_str(), &st)) {
        SetErrno();
        return INVALID_FILE_ATTRIBUTES;
    }
    return AttributesOf(st);
}

static void FileTimeOf(time_t t, FILETIME* ft) {
    uint64_t v = ((uint64_t)t + 11644473600ull) * 10000000ull;  // 100 ns since 1601
    ft->dwLowDateTime = (DWORD)v;
    ft->dwHighDateTime = (DWORD)(v >> 32);
}

static BOOL FillFind(FindObj* f, LPWIN32_FIND_DATAA d) {
    while (f->next < f->names.size()) {
        const std::string& n = f->names[f->next++];
        struct stat st;
        std::string full = f->dir.empty() ? n : f->dir + "/" + n;
        if (stat(full.c_str(), &st))
            continue;
        memset(d, 0, sizeof(*d));
        d->dwFileAttributes = AttributesOf(st);
#ifdef __APPLE__
        FileTimeOf(st.st_birthtimespec.tv_sec, &d->ftCreationTime);
        FileTimeOf(st.st_atimespec.tv_sec, &d->ftLastAccessTime);
        FileTimeOf(st.st_mtimespec.tv_sec, &d->ftLastWriteTime);
#else
        FileTimeOf(st.st_ctim.tv_sec, &d->ftCreationTime);  // no birth time in struct stat: the change time
        FileTimeOf(st.st_atim.tv_sec, &d->ftLastAccessTime);
        FileTimeOf(st.st_mtim.tv_sec, &d->ftLastWriteTime);
#endif
        d->nFileSizeHigh = (DWORD)((uint64_t)st.st_size >> 32);
        d->nFileSizeLow = (DWORD)st.st_size;
        strlcpy(d->cFileName, n.c_str(), sizeof(d->cFileName));
        return TRUE;
    }
    tLastError = 18;  // ERROR_NO_MORE_FILES
    return FALSE;
}

HANDLE FindFirstFileA(LPCSTR pattern, LPWIN32_FIND_DATAA d) {
    std::string p = port::Path(pattern);
    size_t slash = p.rfind('/');
    std::string dir = slash == std::string::npos ? "" : p.substr(0, slash);
    std::string pat = slash == std::string::npos ? p : p.substr(slash + 1);
    if (pat == "*.*")  // Windows: every name, with or without a dot
        pat = "*";
    DIR* dp = opendir(dir.empty() ? "." : dir.c_str());
    if (!dp) {
        SetErrno();
        return INVALID_HANDLE_VALUE;
    }
    FindObj* f = new FindObj;
    f->dir = dir;
    while (dirent* e = readdir(dp))
        if (!fnmatch(pat.c_str(), e->d_name, FNM_CASEFOLD))
            f->names.push_back(e->d_name);
    closedir(dp);
    if (!FillFind(f, d)) {
        delete f;
        tLastError = ERROR_FILE_NOT_FOUND;
        return INVALID_HANDLE_VALUE;
    }
    return (HANDLE)f;
}

BOOL FindNextFileA(HANDLE h, LPWIN32_FIND_DATAA d) {
    FindObj* f = As<FindObj>(h, Object::Find);
    return f ? FillFind(f, d) : FALSE;
}

BOOL FindClose(HANDLE h) {
    FindObj* f = As<FindObj>(h, Object::Find);
    if (!f)
        return FALSE;
    delete f;
    return TRUE;
}

DWORD GetCurrentDirectoryA(DWORD n, LPSTR buf) {
    char tmp[1024];
    if (!getcwd(tmp, sizeof tmp))
        return 0;
    DWORD len = (DWORD)strlen(tmp);
    if (len + 1 > n)
        return len + 1;
    memcpy(buf, tmp, len + 1);
    return len;
}

BOOL SetCurrentDirectoryA(LPCSTR p) {
    if (chdir(port::Path(p).c_str())) {
        SetErrno();
        return FALSE;
    }
    return TRUE;
}

DWORD GetModuleFileNameA(HMODULE, LPSTR buf, DWORD n) {
    char tmp[1024];
    uint32_t size = sizeof tmp;
#ifdef __APPLE__
    if (_NSGetExecutablePath(tmp, &size))
        return 0;
#else
    ssize_t k = readlink("/proc/self/exe", tmp, size - 1);
    if (k < 0)
        return 0;
    tmp[k] = 0;
#endif
    strlcpy(buf, tmp, n);
    return (DWORD)strlen(buf);
}

// No drive letters on macOS: no CD drive is found (the game then runs from its folder, as the Steam build does).
DWORD GetLogicalDriveStringsA(DWORD, LPSTR) { return 0; }
UINT GetDriveTypeA(LPCSTR) { return 3; }  // DRIVE_FIXED
BOOL GetVolumeInformationA(LPCSTR, LPSTR, DWORD, LPDWORD, LPDWORD, LPDWORD, LPSTR, DWORD) {
    tLastError = 21;  // ERROR_NOT_READY
    return FALSE;
}

BOOL GetDiskFreeSpaceA(LPCSTR root, LPDWORD sectorsPerCluster, LPDWORD bytesPerSector, LPDWORD freeClusters,
                       LPDWORD totalClusters) {
    struct statfs s;
    if (statfs(root ? port::Path(root).c_str() : ".", &s)) {
        SetErrno();
        return FALSE;
    }
    // Win32 reports at most 2 GB through this API on old systems; clamp the cluster counts to 32 bits
    uint64_t cluster = s.f_bsize;
    if (sectorsPerCluster)
        *sectorsPerCluster = (DWORD)(cluster / 512 ? cluster / 512 : 1);
    if (bytesPerSector)
        *bytesPerSector = 512;
    if (freeClusters)
        *freeClusters = (DWORD)std::min<uint64_t>(s.f_bavail, 0xffffffffu);
    if (totalClusters)
        *totalClusters = (DWORD)std::min<uint64_t>(s.f_blocks, 0xffffffffu);
    return TRUE;
}

// ---- modules: no DLLs on macOS, except the DirectX ones whose API the port provides (the game checks its DirectX
// version by loading them, 0x779640). The rest fail: the callers go without the optional component (WMA decoding).
static char gModuleSelf;
static char gModuleDirectX[4];  // ddraw, d3d8, dpnhpast, d3d9: handles only
HMODULE LoadLibraryA(LPCSTR name) {
    static const char* const kDirectX[] = {"ddraw.dll", "d3d8.dll", "dpnhpast.dll", "d3d9.dll"};
    for (int i = 0; i < 4; i++)
        if (name && !strcasecmp(name, kDirectX[i])) return (HMODULE)&gModuleDirectX[i];
    tLastError = 126;  // ERROR_MOD_NOT_FOUND
    return NULL;
}
BOOL FreeLibrary(HMODULE) { return TRUE; }
extern "C" HRESULT DirectDrawCreateEx(GUID* guid, LPVOID* dd, REFIID iid, IUnknown* outer);  // d3d9.cpp
FARPROC GetProcAddress(HMODULE m, LPCSTR name) {
    if (m == (HMODULE)&gModuleDirectX[0] && name && !strcmp(name, "DirectDrawCreateEx")) return (FARPROC)DirectDrawCreateEx;
    tLastError = 127;  // ERROR_PROC_NOT_FOUND
    return NULL;
}
HMODULE GetModuleHandleA(LPCSTR name) { return name ? NULL : (HMODULE)&gModuleSelf; }

// ---- memory ----
HLOCAL LocalAlloc(UINT flags, SIZE_T n) {
    void* p = (flags & LMEM_ZEROINIT) ? calloc(1, n ? n : 1) : malloc(n ? n : 1);
    if (!p)
        tLastError = 8;
    return p;
}
HLOCAL LocalFree(HLOCAL p) {
    free(p);
    return NULL;
}

void GlobalMemoryStatus(LPMEMORYSTATUS ms) {
    // As a 32-bit process sees it: values above 2 GB are reported as 2 GB.
    const SIZE_T cap = 0x7fffffff;
    uint64_t total = 0;
    uint64_t avail = 0;
#ifdef __APPLE__
    size_t len = sizeof total;
    sysctlbyname("hw.memsize", &total, &len, NULL, 0);
    vm_statistics64_data_t vm;
    mach_msg_type_number_t cnt = HOST_VM_INFO64_COUNT;
    if (host_statistics64(mach_host_self(), HOST_VM_INFO64, (host_info64_t)&vm, &cnt) == KERN_SUCCESS)
        avail = (uint64_t)(vm.free_count + vm.inactive_count) * (uint64_t)vm_page_size;
#else
    struct sysinfo si;
    if (!sysinfo(&si)) {
        total = (uint64_t)si.totalram * si.mem_unit;
        avail = (uint64_t)(si.freeram + si.bufferram) * si.mem_unit;
    }
#endif
    ms->dwLength = sizeof(*ms);
    ms->dwMemoryLoad = total ? (DWORD)(100 - avail * 100 / total) : 0;
    ms->dwTotalPhys = (SIZE_T)std::min<uint64_t>(total, cap);
    ms->dwAvailPhys = (SIZE_T)std::min<uint64_t>(avail, cap);
    ms->dwTotalPageFile = ms->dwTotalPhys;
    ms->dwAvailPageFile = ms->dwAvailPhys;
    ms->dwTotalVirtual = cap;
    ms->dwAvailVirtual = cap;
}

// ---- strings ----
int lstrlenA(LPCSTR s) { return s ? (int)strlen(s) : 0; }
LPSTR lstrcpyA(LPSTR d, LPCSTR s) { return strcpy(d, s); }
LPSTR lstrcatA(LPSTR d, LPCSTR s) { return strcat(d, s); }
int lstrcmpiA(LPCSTR a, LPCSTR b) { return strcasecmp(a, b); }

// CP_ACP as Latin-1 (the game passes file names and its own ASCII text)
int MultiByteToWideChar(UINT, DWORD, LPCSTR s, int n, LPWSTR out, int outN) {
    if (n < 0)
        n = (int)strlen(s) + 1;
    if (outN == 0)
        return n;
    if (n > outN) {
        tLastError = 122;  // ERROR_INSUFFICIENT_BUFFER
        return 0;
    }
    for (int i = 0; i < n; i++)
        out[i] = (WCHAR)(unsigned char)s[i];
    return n;
}

int WideCharToMultiByte(UINT, DWORD, LPCWSTR s, int n, LPSTR out, int outN, LPCSTR, LPBOOL usedDefault) {
    if (n < 0) {
        n = 0;
        while (s[n])
            n++;
        n++;
    }
    if (outN == 0)
        return n;
    if (n > outN) {
        tLastError = 122;
        return 0;
    }
    BOOL lossy = FALSE;
    for (int i = 0; i < n; i++) {
        if ((unsigned)s[i] > 0xff) {
            out[i] = '?';
            lossy = TRUE;
        } else
            out[i] = (char)s[i];
    }
    if (usedDefault)
        *usedDefault = lossy;
    return n;
}

// ---- time ----
#ifdef __APPLE__
static uint64_t NowNs() { return clock_gettime_nsec_np(CLOCK_UPTIME_RAW); }
#else
static uint64_t NowNs() {
    timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000u + (uint64_t)ts.tv_nsec;
}
#endif

BOOL QueryPerformanceFrequency(LARGE_INTEGER* f) {
    f->QuadPart = 10000000;  // 10 MHz, as Windows 10 and later report
    return TRUE;
}
BOOL QueryPerformanceCounter(LARGE_INTEGER* c) {
    c->QuadPart = (LONGLONG)(NowNs() / 100);
    return TRUE;
}
DWORD GetTickCount(void) { return (DWORD)(NowNs() / 1000000); }
DWORD timeGetTime(void) { return (DWORD)(NowNs() / 1000000); }
MMRESULT timeGetDevCaps(LPTIMECAPS tc, UINT) {
    tc->wPeriodMin = 1;
    tc->wPeriodMax = 1000000;
    return 0;
}
MMRESULT timeBeginPeriod(UINT) { return 0; }
MMRESULT timeEndPeriod(UINT) { return 0; }

void Sleep(DWORD ms) {
    if (ms == 0)
        sched_yield();
    else
        usleep((useconds_t)ms * 1000);
}

static void SystemTimeOf(const struct tm& tm, long ms, LPSYSTEMTIME st) {
    st->wYear = (WORD)(tm.tm_year + 1900);
    st->wMonth = (WORD)(tm.tm_mon + 1);
    st->wDayOfWeek = (WORD)tm.tm_wday;
    st->wDay = (WORD)tm.tm_mday;
    st->wHour = (WORD)tm.tm_hour;
    st->wMinute = (WORD)tm.tm_min;
    st->wSecond = (WORD)tm.tm_sec;
    st->wMilliseconds = (WORD)ms;
}
void GetLocalTime(LPSYSTEMTIME st) {
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    struct tm tm;
    localtime_r(&ts.tv_sec, &tm);
    SystemTimeOf(tm, ts.tv_nsec / 1000000, st);
}
void GetSystemTime(LPSYSTEMTIME st) {
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    struct tm tm;
    gmtime_r(&ts.tv_sec, &tm);
    SystemTimeOf(tm, ts.tv_nsec / 1000000, st);
}

// ---- system info ----
LCID GetSystemDefaultLCID(void) { return 0x409; }  // en-US
LCID GetUserDefaultLCID(void) { return 0x409; }

BOOL GetVersionExA(LPOSVERSIONINFOA vi) {  // reported as Windows 7 SP1
    vi->dwMajorVersion = 6;
    vi->dwMinorVersion = 1;
    vi->dwBuildNumber = 7601;
    vi->dwPlatformId = VER_PLATFORM_WIN32_NT;
    strlcpy(vi->szCSDVersion, "Service Pack 1", sizeof vi->szCSDVersion);
    return TRUE;
}

static UINT gErrorMode = 0;
UINT SetErrorMode(UINT m) {
    UINT prev = gErrorMode;
    gErrorMode = m;
    return prev;
}

void OutputDebugStringA(LPCSTR s) { fputs(s, stderr); }

}  // extern "C"
