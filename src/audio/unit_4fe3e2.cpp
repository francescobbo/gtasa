// Unit row 0x4fe3e2-0x4fef00 (no RTTI; after CAEStreamingDecoder): thread wrappers of an unknown class.
#include <windows.h>

class CThreadOwner_4fe410 { // placeholder name
public:
    void Resume();
    DWORD Wait();
    HANDLE hThread;   // +0x0, ResumeThread / WaitForSingleObject handle
    char   pad_4[0xd];
    bool   field_11;  // +0x11, set when the thread is resumed
};

// ResumeThread on the handle at +0, marking +0x11.
// 0x4fe410
void CThreadOwner_4fe410::Resume() {
    field_11 = true;
    ResumeThread(hThread);
}

// WaitForSingleObject(INFINITE) on the handle at +0.
// 0x4fe440
DWORD CThreadOwner_4fe410::Wait() { return WaitForSingleObject(hThread, INFINITE); }

#include "StreamXorTransform.h"

// Key = a fixed 16-byte table, byte i XORed with i.
// 0x4fec30
void CStreamXorTransform::InitKey() {
    unsigned char key[16] = {0xea, 0x3b, 0xc6, 0xa2, 0x9e, 0xad, 0x12, 0xf4,
                             0x40, 0xb9, 0xdd, 0x28, 0x91, 0xe5, 0xf1, 0xfe};
    for (int i = 0; i < 16; i++)
        m_key[i] = key[i] ^ i;
}

// buf[i] ^= key[(pos + i) % 16].
// 0x4fec80
void CStreamXorTransform::Apply(void* buf, unsigned size, unsigned pos) {
    unsigned char* p = (unsigned char*)buf;
    for (unsigned i = 0; i < size; i++)
        p[i] ^= m_key[(pos + i) % 16];
}
