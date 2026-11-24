// Unit row 0x70a21d-0x77aab0 (no RTTI; boundaries not determined): small Windows API wrappers.
// Names from the API semantics (comment on each); the rest of the row is not reconstructed yet.
#include <windows.h>
#include <mmsystem.h>

// Same objects as in unit_77aab0.cpp (shared header once unit_77c230.cpp is finished).
struct CStruct_ca3dc0 {
    HWND hWnd; // +0x0
};
extern const char*     gWindowTitle; // 0xca3dac
extern CStruct_ca3dc0* gp_ca3dc0;    // 0xca3dc0

extern DWORD g_lastPhysUsed; // 0xd137ac, previous result of GetPhysMemoryUsedDelta

// GlobalMemoryStatus: physical memory in use (total - available) minus the value of the previous call.
// 0x761d40
int GetPhysMemoryUsedDelta() {
    MEMORYSTATUS ms;
    GlobalMemoryStatus(&ms);
    DWORD used = ms.dwTotalPhys - ms.dwAvailPhys;
    int delta = used - g_lastPhysUsed;
    g_lastPhysUsed = used;
    return delta;
}

// Opens the path for reading with FILE_FLAG_BACKUP_SEMANTICS (works for directories); if that
// fails, CreateDirectoryA creates it.
// 0x778f60
void EnsureDirectoryExists(const char* path) {
    HANDLE h = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                           FILE_FLAG_BACKUP_SEMANTICS | FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE) {
        CreateDirectoryA(path, NULL);
        return;
    }
    CloseHandle(h);
}

// SetWindowTextA on the main window (the HWND used by IsAlreadyRunning).
// 0x779190
void SetMainWindowText(const char* text) { SetWindowTextA(gp_ca3dc0->hWnd, text); }

// MessageBoxA with the window title as caption, MB_ICONERROR | MB_TASKMODAL | MB_TOPMOST.
// 0x7791b0
int ShowErrorMessageBox(const char* text) { return MessageBoxA(NULL, text, gWindowTitle, MB_ICONERROR | MB_TASKMODAL | MB_TOPMOST); }

// Same with MB_ICONWARNING.
// 0x7791d0
int ShowWarningMessageBox(const char* text) { return MessageBoxA(NULL, text, gWindowTitle, MB_ICONWARNING | MB_TASKMODAL | MB_TOPMOST); }

// timeGetTime with the timer resolution raised to its minimum period around the call.
// 0x779260
DWORD GetTimeMsPrecise() {
    TIMECAPS tc;
    timeGetDevCaps(&tc, sizeof(tc));
    timeBeginPeriod(tc.wPeriodMin);
    DWORD t = timeGetTime();
    timeEndPeriod(tc.wPeriodMin);
    return t;
}

// ShowCursor passthrough.
// 0x7793d0
void ShowMouseCursor(BOOL show) { ShowCursor(show); }
