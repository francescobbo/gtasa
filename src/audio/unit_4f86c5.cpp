// Unit row 0x4f86c5-0x4fcb00 (no RTTI; between audio classes): thread wrappers of an unknown class.
#include <windows.h>

class CThreadOwner_4fa5e0 { // placeholder name
public:
    void Resume();
    DWORD Wait();
    HANDLE hThread;    // +0x0, ResumeThread / WaitForSingleObject handle
    char   pad_4[0x805];
    bool   field_809;  // +0x809, set when the thread is resumed
};

// ResumeThread on the handle at +0, marking +0x809.
// 0x4fa5e0
void CThreadOwner_4fa5e0::Resume() {
    field_809 = true;
    ResumeThread(hThread);
}

// WaitForSingleObject(INFINITE) on the handle at +0.
// 0x4fa610
DWORD CThreadOwner_4fa5e0::Wait() { return WaitForSingleObject(hThread, INFINITE); }
