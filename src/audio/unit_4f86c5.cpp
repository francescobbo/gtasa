// Unit row 0x4f86c5-0x4fcb00 (no RTTI; between audio classes): the volume fader (CVolumeFader, AEVolumeFader.h), setters of an unknown class, sound-manager cancel.
#include <windows.h>
#include <mmsystem.h>
#include <dsound.h>
#include <math.h>
#include "AEVolumeFader.h"
class CUnk_4f86c5_2;
void Func_4e2400(CUnk_4f86c5_2*, int*); // 0x4e2400

class CUnk_4f86c5 { // placeholder: class unknown (row 0x4f86c5)
public:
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
    char pad_72[0x8c43];
    char field_8cb5; // +0x8cb5
};

class CUnk_4f86c5_2 { // placeholder: class unknown (row 0x4f86c5)
public:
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
};


unsigned __int64 Func_4e44e0();      // 0x4e44e0: milliseconds

// 0x4fa4e0
int CUnk_4f86c5::Func_4fa4e0(int a0, int a1) { return Func_4f86d0(a0, a1, 0, 0.0f, 1.0f); }

// 0x4fa580
CVolumeFader::CVolumeFader() {
    m_hThread = INVALID_HANDLE_VALUE;
    m_nThreadId = 0;
    m_bInitialised = m_bRunning = field_80a = field_80b = 0;
    field_80c = 0;
    m_nTime = 0;
    field_818 = 0;
}

// 0x4fa5e0
void CVolumeFader::Start() {
    m_bRunning = true;
    ResumeThread(m_hThread);
}

// 0x4fa600
void CVolumeFader::Shutdown() { m_bRunning = false; }

// 0x4fa610
DWORD CVolumeFader::WaitForThread() { return WaitForSingleObject(m_hThread, INFINITE); }

// sets a buffer's volume (dB) now; cancels a running fade on it unless the target is (nearly) the same
// 0x4fa860
void CVolumeFader::SetVolume(void* buffer, float volume) {
    if (!field_814) {
        for (int i = 0; i < 0x40; i++) {
            tVolumeFade* f = &m_aFades[i];
            if (f->state == 1 && f->buffer == buffer) {
                if (f->stopAtEnd)
                    return;
                if (volume == f->target)
                    return;
                float d = f->target - volume;
                d = fabsf(d);
                if (d < 0.01f)
                    return;
                f->state = 2;
                break;
            }
        }
    }
    ((IDirectSoundBuffer*)buffer)->SetVolume((LONG)(volume * 100.0));
}

// 0x4faab0
DWORD WINAPI VolumeFadeThread_4faab0(void* param) {
    CVolumeFader* self = (CVolumeFader*)param;
    while (self->m_bRunning) {
        LONG vol = 0;
        unsigned now = (unsigned)Func_4e44e0();
        self->m_nTime = now;
        tVolumeFade* f = self->m_aFades;
        for (int i = 0; i < 0x40; i++, f++) {
            if (f->state == 1 && f->buffer) {
                now = self->m_nTime;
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

// creates the fade thread (suspended; 0x4fa5e0 resumes it)
// 0x4faca0
bool CVolumeFader::Initialise() {
    tVolumeFade* f = m_aFades;
    for (int i = 0; i < 0x40; i++) {
        f[i].state = 0;
        f[i].buffer = 0;
    }
    HANDLE h = CreateThread(0, 0, VolumeFadeThread_4faab0, this, CREATE_SUSPENDED, &m_nThreadId);
    m_hThread = h;
    if (h == INVALID_HANDLE_VALUE) {
        m_bInitialised = 0;
        return false;
    }
    SetThreadPriority(h, THREAD_PRIORITY_NORMAL);
    field_814 = 0;
    m_bInitialised = 1;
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
