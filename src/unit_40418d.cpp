// Unit row 0x40418d-0x422040 (no RTTI; boundaries not determined): file-handle table wrappers.
#include <windows.h>

// HANDLE table indexed by (file id >> 24) (0x406980); entries are closed with CloseHandle.
extern HANDLE g_fileHandles[];   // 0x95bc08
extern char   g_fileNames[][64]; // 0x95bc90, cleared per slot on close (name inferred: 64-byte strings)

// GetFileSize of the handle in slot 0.
// 0x4063e0
DWORD GetFileSizeSlot0() { return GetFileSize(g_fileHandles[0], NULL); }

// CloseHandle on the slot named by the top byte of id; false if the slot is empty.
// 0x406980
bool CloseFileById(int id) {
    int i = id >> 24;
    if (!g_fileHandles[i]) return false;
    SetLastError(0);
    CloseHandle(g_fileHandles[i]);
    g_fileHandles[i] = NULL;
    g_fileNames[i][0] = 0;
    return true;
}
