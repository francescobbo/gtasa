// Unit row 0x4f86c5-0x4fcb00 (no RTTI; between audio classes): thread wrappers of an unknown class.
#include <windows.h>
#include <mmsystem.h>
#include <dsound.h>
#include <math.h>
class CUnk_4f86c5_2;
void Func_4e2400(CUnk_4f86c5_2*, int*); // 0x4e2400

class CThreadOwner_4fa5e0 { // placeholder name
public:
    void Resume();
    DWORD Wait();
    HANDLE hThread;    // +0x0, ResumeThread / WaitForSingleObject handle
    char   pad_4[0x805];
    bool   field_809;  // +0x809, set when the thread is resumed
};

class CUnk_4f86c5 { // placeholder: class unknown (row 0x4f86c5)
public:
    void Func_4fa600();
    void Func_4fad70(char a0);
    void Func_4fada0(short a0);
    void Func_4fadc0(short a0);
    void Func_4fadf0(short a0);
    void Func_4fae20(short a0);
    void Func_4fae40(short a0);
    void Func_4fae70(short a0);
    void Func_4fb380(char a0);
    void Func_4fb0f0(short a0, short a1);
    int Func_4f86d0(int, int, int, float, float); // 0x4f86d0
    int Func_4fa4e0(int a0, int a1);
    short field_0; // +0x0
    char pad_2[0x52];
    char field_54; // +0x54
    char pad_55[0x1];
    unsigned short field_56; // +0x56
    short field_58; // +0x58
    short field_5a; // +0x5a
    char pad_5c[0x2];
    short field_5e; // +0x5e
    char pad_60[0x8];
    short field_68; // +0x68
    char pad_6a[0x6];
    short field_70; // +0x70
    char pad_72[0x797];
    char field_809; // +0x809
    char pad_80a[0x84ab];
    char field_8cb5; // +0x8cb5
};

class CUnk_4f86c5_2 { // placeholder: class unknown (row 0x4f86c5)
public:
    CUnk_4f86c5_2* Func_4fa580();
    void Func_4fb190(CUnk_4f86c5_2* p0);
    int field_0; // +0x0
    int field_4; // +0x4
    int field_8; // +0x8
    char pad_c[0x18];
    int field_24; // +0x24
    int field_28; // +0x28
    int field_2c; // +0x2c
    char pad_30[0x26];
    char field_56; // +0x56
    char pad_57[0x7b1];
    int field_808; // +0x808
    short field_80c; // +0x80c
    char pad_80e[0x2];
    int field_810; // +0x810
    char pad_814[0x4];
    int field_818; // +0x818
};


// ---- merged from the exe bring-up (build/exe/pending) ----
// 64 volume fades of 0x20 bytes from +0x8 {buffer, ..., +0x10 target, +0x14 byte, +0x18 state}.
struct CClass_bd7f78_4e1ee0 {
    bool Func_4fa620(void* buffer, float volume, int step, int a3); // 0x4fa620
    void Func_4fa860(void* buffer, float volume);
};

// volumes (dB, logarithmic in amplitude) and releases each buffer when its fade ends.
struct CVolumeFade_4faab0 {          // 0x20 bytes, 64 of them at +0x8
    IDirectSoundBuffer* buffer;      // +0x0
    float start;                     // +0x4 (dB)
    float target;                    // +0x8
    float delta;                     // +0xc
    float current;                   // +0x10
    unsigned char stopAtEnd;         // +0x14
    char pad_15;
    unsigned short duration;         // +0x16 (ms)
    int state;                       // +0x18: 1 running, 2 cancelled
    unsigned startTime;              // +0x1c
};
unsigned __int64 Func_4e44e0();      // 0x4e44e0: milliseconds
extern int g_bd6f58;                 // 0xbd6f58: buffers held by fades
#define FB(o) (*(unsigned char*)((char*)self + (o)))

// ResumeThread on the handle at +0, marking +0x809.
// 0x4fa4e0
int CUnk_4f86c5::Func_4fa4e0(int a0, int a1) { return Func_4f86d0(a0, a1, 0, 0.0f, 1.0f); }

// 0x4fa580
CUnk_4f86c5_2* CUnk_4f86c5_2::Func_4fa580() {
    field_0 = 0xffffffff;
    field_4 = 0;
    field_808 = 0;
    field_80c = 0;
    field_810 = 0;
    field_818 = 0;
    return this;
}

// 0x4fa5e0
void CThreadOwner_4fa5e0::Resume() {
    field_809 = true;
    ResumeThread(hThread);
}

// WaitForSingleObject(INFINITE) on the handle at +0.
// 0x4fa600
void CUnk_4f86c5::Func_4fa600() { field_809 = 0; }

// 0x4fa610
DWORD CThreadOwner_4fa5e0::Wait() { return WaitForSingleObject(hThread, INFINITE); }

// sets a buffer's volume (dB) now; cancels a running fade on it unless the target is (nearly) the same
// 0x4fa860
void CClass_bd7f78_4e1ee0::Func_4fa860(void* buffer, float volume) {
    char* self = (char*)this;
    if (!self[0x814]) {
        for (int i = 0; i < 0x40; i++) {
            char* e = self + i * 0x20;
            if (*(int*)(e + 0x20) == 1 && *(void**)(e + 8) == buffer) {
                if (e[0x1c])
                    return;
                if (volume == *(float*)(e + 0x10))
                    return;
                float d = *(float*)(e + 0x10) - volume;
                d = fabsf(d);
                if (d < 0.01f)
                    return;
                *(int*)(e + 0x20) = 2;
                break;
            }
        }
    }
    ((IDirectSoundBuffer*)buffer)->SetVolume((LONG)(volume * 100.0));
}

// 0x4faab0
DWORD WINAPI VolumeFadeThread_4faab0(void* param) {
    char* self = (char*)param;
    while (FB(0x809)) {
        LONG vol = 0;
        unsigned now = (unsigned)Func_4e44e0();
        *(unsigned*)(self + 0x810) = now;
        CVolumeFade_4faab0* f = (CVolumeFade_4faab0*)(self + 8);
        for (int i = 0; i < 0x40; i++, f++) {
            if (f->state == 1 && f->buffer) {
                now = *(unsigned*)(self + 0x810);
                if (now < f->startTime)
                    continue;
                unsigned elapsed = now - f->startTime;
                if (elapsed >= f->duration) {
                    f->buffer->GetVolume(&vol);
                    float v = (float)(vol / 100.0);
                    bool set = true;
                    if (!f->stopAtEnd && v != f->current) {
                        float d = v - f->current;
                        d = fabsf(d);
                        if (d >= 0.01f)
                            set = false; // changed by someone else: leave it
                    }
                    if (set) {
                        f->buffer->SetVolume((LONG)(100.0 * f->target));
                        if (f->stopAtEnd)
                            f->buffer->Stop();
                    }
                    g_bd6f58--;
                    if (f->buffer)
                        f->buffer->Release();
                    f->state = 0;
                    f->buffer = 0;
                } else {
                    float e = (float)(f->delta / 20.0);
                    float p = (float)pow(10.0, (double)e);
                    p = (float)(p - 1.0);
                    float r = (float)(p * ((double)elapsed / f->duration));
                    r = (float)(1.0 + r);
                    r = (float)log10(r);
                    r = (float)(r * 20.0 + f->start);
                    f->current = r;
                    f->buffer->SetVolume((LONG)(r * 100.0));
                }
            } else if (f->state == 2) {
                g_bd6f58--;
                if (f->buffer)
                    f->buffer->Release();
                f->state = 0;
                f->buffer = 0;
            }
        }
        Sleep(1);
    }
    return 0;
}

struct CClass_bd7f78 { bool Func_4faca0(); };

// creates the fade thread (suspended; 0x4fa5e0 resumes it)
// 0x4faca0
bool CClass_bd7f78::Func_4faca0() {
    char* self = (char*)this;
    CVolumeFade_4faab0* f = (CVolumeFade_4faab0*)(self + 8);
    for (int i = 0; i < 0x40; i++) {
        f[i].state = 0;
        f[i].buffer = 0;
    }
    HANDLE h = CreateThread(0, 0, VolumeFadeThread_4faab0, this, CREATE_SUSPENDED, (DWORD*)(self + 4));
    *(HANDLE*)self = h;
    if (h == INVALID_HANDLE_VALUE) {
        FB(0x808) = 0;
        return false;
    }
    SetThreadPriority(h, THREAD_PRIORITY_NORMAL);
    FB(0x814) = 0;
    FB(0x808) = 1;
    return true;
}

// 0x4fad70
void CUnk_4f86c5::Func_4fad70(char a0) { field_54 = a0; }

// 0x4fada0
void CUnk_4f86c5::Func_4fada0(short a0) { field_58 = a0; }

// 0x4fadc0
void CUnk_4f86c5::Func_4fadc0(short a0) { field_5a = a0; }

// 0x4fadf0
void CUnk_4f86c5::Func_4fadf0(short a0) { field_5e = a0; }

// 0x4fae20
void CUnk_4f86c5::Func_4fae20(short a0) { field_68 = a0; }

// 0x4fae40
void CUnk_4f86c5::Func_4fae40(short a0) { field_70 = a0; }

// 0x4fae70
void CUnk_4f86c5::Func_4fae70(short a0) { field_0 = a0; }

// 0x4fb0f0
void CUnk_4f86c5::Func_4fb0f0(short a0, short a1) {
    if (a1) {
        field_56 |= a0;
        return;
    }
    field_56 &= ~a0;
}

// 0x4fb190
void CUnk_4f86c5_2::Func_4fb190(CUnk_4f86c5_2* p0) {
    if (!(field_56 & 1)) {
        Func_4e2400(p0, &field_24);
        return;
    }
    p0->field_0 = field_24;
    p0->field_4 = field_28;
    p0->field_8 = field_2c;
}

// 0x4fb380
void CUnk_4f86c5::Func_4fb380(char a0) { field_8cb5 = a0; }

struct CEntityRefs_4fb {
    void CleanUpOldReference(void** ptr); // 0x568cf0
};
// sound manager (0xbf2278): 300 sounds of 0x74 from +8 (owner +8, entity +0xc, flags +0x5a,
// used +0x5c, cancel +0x6c). Fields by offset.
struct CAESoundManager_4fb {
    void CancelSoundsOwnedByAudioEntity(void* owner, bool stopNow);
};
// sounds of the audio entity: cancelled (and detached with stopNow); entity references dropped
// 0x4fbc00
void CAESoundManager_4fb::CancelSoundsOwnedByAudioEntity(void* owner, bool stopNow) {
    char* s = (char*)this + 8;
    for (int i = 0; i < 300; i++, s += 0x74) {
        if (!*(short*)(s + 0x54) || *(void**)s != owner)
            continue;
        if (stopNow) {
            *(unsigned short*)(s + 0x52) &= 0xfffb;
            *(short*)(s + 0x64) = 1;
            *(void**)s = 0;
        } else
            *(short*)(s + 0x64) = 1;
        void** ent = (void**)(s + 4);
        if (*ent) {
            ((CEntityRefs_4fb*)*ent)->CleanUpOldReference(ent);
            *ent = 0;
        }
    }
}
