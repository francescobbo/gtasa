#include "Placeable.h"
// Unit row 0x4f86c5-0x4fcb00 (no RTTI; between audio classes): the volume fader (CVolumeFader, AEVolumeFader.h), setters of an unknown class, sound-manager cancel.
#include <windows.h>
#include <mmsystem.h>
#include <dsound.h>
#include <math.h>
#include "AEVolumeFader.h"
#include "AEAudioEntity.h"
#include "AEAudioChannel.h"
class CUnk_4f86c5_2;
// a sound (0x74; layout by offset in the functions below) and the sound manager (300 sounds from +4);
// class names unknown (no RTTI)
struct CAESoundT_4fb {
    void Func_4fafa0();
    void Func_4fb500();
    CAESoundT_4fb* Assign_4fb520(CAESoundT_4fb* o);
    void Func_4fb640();
    void Func_4fb6d0(CEntity* e);
    void Func_4fb700();
    void Func_4fb740(float x, float y, float z);
    void Func_4fb910();
    void Func_4fbd90(short slot, short sfx, void* owner, float x, float y, float z, float volume, float rollOff,
                     float speed, float a10, bool a11, unsigned short flags, float speedVar, short a14);
};
struct CAESoundManager_4fb {
    void Func_4fb340();
    void Func_4fb9b0();
    int Func_4fb390(short slot); // 0x4fb390
    int Func_4fb3f0(short event, void* owner);
    CAESoundT_4fb* Func_4fba20(CAESoundT_4fb* sound);
    void Func_4fbac0(short event, void* owner);
    void Func_4fbb90(short slot, bool stopNow);
    void CancelSoundsOwnedByAudioEntity(void* owner, bool stopNow);
    void Func_4fbf30(); // 0x4fbf30 per-frame update
};
struct CUnk_4e20f2_4fb { // the sound hardware object (unit_4e20f2.cpp)
    float Func_4e32a0(int a0, int a1);                    // 0x4e32a0
    void Func_4e32d0(unsigned short a0, short a1, short a2); // 0x4e32d0
};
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
    int Func_4fa510(int a0, void* a1, float a2, float a3);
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

// as 0x4fa4e0 for an entity a1, at position (-1000, -1000, -1000)
// 0x4fa510
int CUnk_4f86c5::Func_4fa510(int a0, void* a1, float a2, float a3) {
    float pos[3];
    pos[0] = pos[1] = pos[2] = -1000.0f;
    return Func_4f86d0(a0, (int)pos, (int)a1, a2, a3);
}

// 0x4fa550
bool Func_4fa550(float a, float b, float eps) { return fabsf(a - b) < eps; }

// 0x4fa580
CVolumeFader::CVolumeFader() {
    m_hThread = INVALID_HANDLE_VALUE;
    m_nThreadId = 0;
    m_bInitialised = m_bRunning = field_80a = field_80b = 0;
    field_80c = 0;
    m_nTime = 0;
    field_818 = 0;
}

// 0x4fa5b0
CVolumeFader::~CVolumeFader() {}

// 0x4fa5e0
void CVolumeFader::Start() {
    m_bRunning = true;
    ResumeThread(m_hThread);
}

// 0x4fa600
void CVolumeFader::Shutdown() { m_bRunning = false; }

// 0x4fa610
DWORD CVolumeFader::WaitForThread() { return WaitForSingleObject(m_hThread, INFINITE); }

// a fade of buffer from its volume now to volume (dB) over a2 ms (-2 / -1: 20/28 or 20/30 ms by the
// buffer's caps), stopping the buffer at the end when a3; false when none is started
bool Func_4fa550(float a, float b, float eps); // 0x4fa550
// 0x4fa620
bool CVolumeFader::Fade(void* buffer, float volume, int a2, int a3) {
    IDirectSoundBuffer* b = (IDirectSoundBuffer*)buffer;
    short duration = (short)a2;
    char stop = (char)a3;
    bool found = false;
    if (!m_bInitialised || field_814)
        return false;
    DWORD status;
    b->GetStatus(&status);
    if (!(status & DSBSTATUS_PLAYING))
        return false;
    LONG v;
    b->GetVolume(&v);
    float now = (float)(v / 100.0);
    if (volume == now || Func_4fa550(now, volume, 0.1f)) {
        if (stop)
            b->Stop();
        return true;
    }
    int idx = a3;
    int i;
    for (i = 0; i < field_818; i++) {
        tVolumeFade* f = &m_aFades[i];
        if (f->state == 0) {
            if (!found) {
                found = true;
                idx = i;
            }
        } else if (f->state == 1 && f->buffer == b && (unsigned)(f->startTime - m_nTime + duration) > 1) {
            found = true;
            idx = i;
            goto use;
        }
    }
    if (!found)
        return false;
use:
    tVolumeFade* f = &m_aFades[idx];
    if (f->state == 1) {
        if (f->stopAtEnd)
            return true;
    } else {
        g_bd6f58++;
        b->AddRef();
        f->buffer = b;
    }
    f->current = now;
    f->start = now;
    f->stopAtEnd = stop;
    f->target = volume;
    f->delta = volume - now;
    if (duration == -2)
        duration = (short)((status & DSBSTATUS_LOOPING) != DSBSTATUS_LOOPING) * 8 + 0x14;
    else if (duration == -1)
        duration = (short)((-(short)((status & DSBSTATUS_LOOPING) != DSBSTATUS_LOOPING) & 10) + 0x14);
    f->duration = duration;
    f->startTime = m_nTime;
    f->state = 1;
    return found;
}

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
DWORD VolumeFadeThread_4faab0(void* param) { // sic: cdecl (plain ret) passed to CreateThread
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
    HANDLE h = CreateThread(0, 0, (LPTHREAD_START_ROUTINE)VolumeFadeThread_4faab0, this, CREATE_SUSPENDED, &m_nThreadId);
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

// 0x4fafa0
void CAESoundT_4fb::Func_4fafa0() {
    void** e = (void**)((char*)this + 8);
    *(short*)((char*)this + 0x68) = 1;
    if (*e) {
        ((CEntity*)*e)->CleanUpOldReference(e);
        *e = 0;
    }
}

// 0x4fae50
CAEChannelSlot_5d4090::~CAEChannelSlot_5d4090() {}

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

// 0x4fb340
void CAESoundManager_4fb::Func_4fb340() {
    char* s = (char*)this + 4;
    for (int n = 300; n; n--, s += 0x74) {
        if (*(short*)(s + 0x58)) {
            *(short*)(s + 0x68) = 1;
            void** e = (void**)(s + 8);
            if (*e) {
                ((CEntity*)*e)->CleanUpOldReference(e);
                *e = 0;
            }
        }
    }
}

// 0x4fb380
void CUnk_4f86c5::Func_4fb380(char a0) { field_8cb5 = a0; }

// sound manager (0xbf2278): 300 sounds of 0x74 from +8 (owner +8, entity +0xc, flags +0x5a,
// used +0x5c, cancel +0x6c). Fields by offset.

// 0 none, 1 a sound of bank slot `slot` is active, 2 one of them is playing
// 0x4fb390
int CAESoundManager_4fb::Func_4fb390(short slot) {
    bool found = false;
    for (short i = 0; i < 300; i++) {
        char* s = (char*)this + 4 + i * 0x74;
        if (*(short*)(s + 0x58) && *(short*)s == slot) {
            if (*(short*)(s + 0x5e))
                return 2;
            found = true;
        }
    }
    return found ? 1 : 0;
}

// 0 none, 1 a sound of (event, entity) is active, 2 one of them is playing
// 0x4fb3f0
int CAESoundManager_4fb::Func_4fb3f0(short event, void* owner) {
    bool found = false;
    for (short i = 0; i < 300; i++) {
        char* s = (char*)this + 4 + i * 0x74;
        if (*(short*)(s + 0x58) && *(int*)(s + 0xc) == event && *(void**)(s + 4) == owner) {
            if (*(short*)(s + 0x5e))
                return 2;
            found = true;
        }
    }
    return found ? 1 : 0;
}

// 0x4fb500
void CAESoundT_4fb::Func_4fb500() {
    void** e = (void**)((char*)this + 8);
    if (*e) {
        ((CEntity*)*e)->CleanUpOldReference(e);
        *e = 0;
    }
}

// the sound copied, its entity reference re-registered
// 0x4fb520
CAESoundT_4fb* CAESoundT_4fb::Assign_4fb520(CAESoundT_4fb* o) {
    if (this == o)
        return this;
    char* d = (char*)this;
    char* s = (char*)o;
    void** e = (void**)(d + 8);
    if (*e) {
        ((CEntity*)*e)->CleanUpOldReference(e);
        *e = 0;
    }
    *(short*)d = *(short*)s;
    *(short*)(d + 2) = *(short*)(s + 2);
    *(int*)(d + 4) = *(int*)(s + 4);
    for (int k = 0xc; k <= 0x50; k += 4)
        *(int*)(d + k) = *(int*)(s + k);
    d[0x54] = s[0x54];
    *(short*)(d + 0x56) = *(short*)(s + 0x56);
    *(short*)(d + 0x58) = *(short*)(s + 0x58);
    *(short*)(d + 0x5c) = *(short*)(s + 0x5c);
    *(short*)(d + 0x5e) = *(short*)(s + 0x5e);
    *(int*)(d + 0x60) = *(int*)(s + 0x60);
    *(int*)(d + 0x64) = *(int*)(s + 0x64);
    *(short*)(d + 0x68) = *(short*)(s + 0x68);
    *(int*)(d + 0x6c) = *(int*)(s + 0x6c);
    *(short*)(d + 0x70) = *(short*)(s + 0x70);
    *e = 0;
    if (*(void**)(s + 8)) {
        *e = *(void**)(s + 8);
        ((CEntity*)*e)->Func_568e60(e);
    }
    return this;
}

extern CUnk_4e20f2_4fb gHardware_4fb; // 0xbd6f60
float Func_4e4280_4fb(float lo, float hi); // 0x4e4280
// 0x4fb640
void CAESoundT_4fb::Func_4fb640() {
    char* d = (char*)this;
    *(short*)(d + 0x5e) = 0;
    *(short*)(d + 0x68) = 0;
    *(short*)(d + 0x58) = 1;
    *(short*)(d + 0x5a) = 0;
    *(float*)(d + 0x6c) = gHardware_4fb.Func_4e32a0(*(short*)(d + 2), *(short*)d);
    float var = *(float*)(d + 0x20);
    if (0.0f < var && var < *(float*)(d + 0x1c)) {
        *(float*)(d + 0x64) = Func_4e4280_4fb((float)(var * -1.0), var) + *(float*)(d + 0x1c);
        return;
    }
    *(float*)(d + 0x64) = *(float*)(d + 0x1c);
}

// 0x4fb6d0
void CAESoundT_4fb::Func_4fb6d0(CEntity* e) {
    void** r = (void**)((char*)this + 8);
    if (*r) {
        ((CEntity*)*r)->CleanUpOldReference(r);
        *r = 0;
    }
    if (e) {
        *r = e;
        e->Func_568e60(r);
    }
}

// 0x4fb700
void CAESoundT_4fb::Func_4fb700() {
    char* d = (char*)this;
    *(unsigned short*)(d + 0x56) &= 0xfffb;
    *(short*)(d + 0x68) = 1;
    *(int*)(d + 4) = 0;
    void** e = (void**)(d + 8);
    if (*e) {
        ((CEntity*)*e)->CleanUpOldReference(e);
        *e = 0;
    }
}

extern int gFrameCounter_4fb;   // 0xc0fd40
extern unsigned gTimeInMs_4fb;  // 0xc0fd74
extern CPlaceable gCamera_4fb;  // 0xbfc448 (its position)
static inline float CamDist_4fb(float x, float y, float z) {
    CPlaceable* c = &gCamera_4fb;
    CVector* p = c->m_matrix ? &c->m_matrix->pos : (CVector*)&c->m_placement;
    float dx = x - p->x, dy = y - p->y, dz = z - p->z;
    return sqrtf(dy * dy + dx * dx + dz * dz);
}
// the sound's position for this frame (the previous one kept once per frame) and its camera distance
// 0x4fb740
void CAESoundT_4fb::Func_4fb740(float x, float y, float z) {
    char* d = (char*)this;
    if (!*(int*)(d + 0x3c)) {
        *(float*)(d + 0x30) = x;
        *(float*)(d + 0x24) = x;
        *(float*)(d + 0x34) = y;
        *(float*)(d + 0x28) = y;
        *(float*)(d + 0x38) = z;
        *(float*)(d + 0x2c) = z;
        float dist = CamDist_4fb(x, y, z);
        *(float*)(d + 0x48) = dist;
        *(float*)(d + 0x4c) = dist;
        *(int*)(d + 0x3c) = gFrameCounter_4fb;
        *(unsigned*)(d + 0x40) = gTimeInMs_4fb;
        *(unsigned*)(d + 0x44) = gTimeInMs_4fb;
        return;
    }
    if (gFrameCounter_4fb != *(int*)(d + 0x3c)) {
        *(int*)(d + 0x4c) = *(int*)(d + 0x48);
        *(int*)(d + 0x30) = *(int*)(d + 0x24);
        *(int*)(d + 0x34) = *(int*)(d + 0x28);
        *(int*)(d + 0x38) = *(int*)(d + 0x2c);
        *(int*)(d + 0x44) = *(int*)(d + 0x40);
        *(float*)(d + 0x24) = x;
        *(float*)(d + 0x28) = y;
        *(float*)(d + 0x2c) = z;
        *(float*)(d + 0x48) = CamDist_4fb(x, y, z);
        *(int*)(d + 0x3c) = gFrameCounter_4fb;
        *(unsigned*)(d + 0x40) = gTimeInMs_4fb;
        return;
    }
    *(float*)(d + 0x24) = x;
    *(float*)(d + 0x28) = y;
    *(float*)(d + 0x2c) = z;
    *(float*)(d + 0x48) = CamDist_4fb(x, y, z);
    *(unsigned*)(d + 0x40) = gTimeInMs_4fb;
}

float Func_4e2220_4fb(float x);       // 0x4e2220
float Func_4e2280_4fb(CVector* d);     // 0x4e2280
void Func_4e2400_4fb(CVector* out, CVector* p); // 0x4e2400
// the final volume: the base volume (flag 1: frontend) plus the distance and direction attenuation,
// minus the head room
// 0x4fb910
void CAESoundT_4fb::Func_4fb910() {
    char* d = (char*)this;
    if (*(unsigned char*)(d + 0x56) & 1) {
        *(float*)(d + 0x60) = *(float*)(d + 0x14);
        *(float*)(d + 0x60) = *(float*)(d + 0x60) - *(float*)(d + 0x6c);
        return;
    }
    CVector l;
    Func_4e2400_4fb(&l, (CVector*)(d + 0x24));
    float dist = sqrtf(l.z * l.z + l.x * l.x + l.y * l.y);
    double v = Func_4e2220_4fb(dist / *(float*)(d + 0x18)) + *(float*)(d + 0x14);
    *(float*)(d + 0x60) = (float)(Func_4e2280_4fb(&l) + v);
    *(float*)(d + 0x60) = *(float*)(d + 0x60) - *(float*)(d + 0x6c);
}

// a free slot takes a copy of sound (whose entity reference is dropped); its channel set up
// 0x4fb9b0
void CAESoundManager_4fb::Func_4fb9b0() {
    char* manager = (char*)this;
    CAEChannelSlot_5d4090*& slots = *(CAEChannelSlot_5d4090**)(manager + 0x87f4);
    short*& offsets = *(short**)(manager + 0x87f8);
    short*& order = *(short**)(manager + 0x87fc);
    delete[] slots;
    operator delete(offsets);
    operator delete(order);
    slots = 0;
    offsets = 0;
    order = 0;
}

// 0x4fba20
CAESoundT_4fb* CAESoundManager_4fb::Func_4fba20(CAESoundT_4fb* sound) {
    int i = 0;
    short k;
    while (k = (short)i, *(short*)((char*)this + k * 0x74 + 0x5c)) {
        i++;
        if ((short)i > 299)
            return 0;
    }
    CAESoundT_4fb* slot = (CAESoundT_4fb*)((char*)this + k * 0x74 + 4);
    slot->Assign_4fb520(sound);
    void** e = (void**)((char*)sound + 8);
    if (*e) {
        ((CEntity*)*e)->CleanUpOldReference(e);
        *e = 0;
    }
    slot->Func_4fb640();
    gHardware_4fb.Func_4e32d0((unsigned short)i, *(short*)((char*)slot + 2), *(short*)slot);
    if (k > 299)
        return 0;
    return slot;
}

// cancels the sounds of (event, entity)
// 0x4fbac0
void CAESoundManager_4fb::Func_4fbac0(short event, void* owner) {
    char* s = (char*)this + 4;
    for (int n = 300; n; n--, s += 0x74) {
        if (*(short*)(s + 0x58) && *(int*)(s + 0xc) == event && *(void**)(s + 4) == owner) {
            *(unsigned short*)(s + 0x56) &= 0xfffb;
            *(short*)(s + 0x68) = 1;
            *(void**)(s + 4) = 0;
            void** e = (void**)(s + 8);
            if (*e) {
                ((CEntity*)*e)->CleanUpOldReference(e);
                *e = 0;
            }
        }
    }
}

// cancels the sounds of bank slot `slot` (detached when stopNow)
// 0x4fbb90
void CAESoundManager_4fb::Func_4fbb90(short slot, bool stopNow) {
    char* s = (char*)this + 4;
    for (int n = 300; n; n--, s += 0x74) {
        if (*(short*)(s + 0x58) && *(short*)s == slot) {
            if (!stopNow)
                *(short*)(s + 0x68) = 1;
            else {
                *(unsigned short*)(s + 0x56) &= 0xfffb;
                *(short*)(s + 0x68) = 1;
                *(void**)(s + 4) = 0;
            }
            void** e = (void**)(s + 8);
            if (*e) {
                ((CEntity*)*e)->CleanUpOldReference(e);
                *e = 0;
            }
        }
    }
}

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
            ((CEntity*)*ent)->CleanUpOldReference(ent);
            *ent = 0;
        }
    }
}


// the sound's parameters (the full initialiser)
// 0x4fbd90
void CAESoundT_4fb::Func_4fbd90(short slot, short sfx, void* owner, float x, float y, float z, float volume,
                                float rollOff, float speed, float a10, bool a11, unsigned short flags,
                                float speedVar, short a14) {
    char* d = (char*)this;
    *(short*)(d + 2) = sfx;
    *(short*)d = slot;
    *(void**)(d + 4) = owner;
    void** e = (void**)(d + 8);
    if (*e) {
        ((CEntity*)*e)->CleanUpOldReference(e);
        *e = 0;
    }
    *(float*)(d + 0x10) = -1.0f;
    *(int*)(d + 0xc) = -1;
    *(int*)(d + 0x3c) = 0;
    *(float*)(d + 0x14) = volume;
    *(float*)(d + 0x18) = rollOff;
    *(float*)(d + 0x1c) = speed;
    *(float*)(d + 0x20) = speedVar;
    *(int*)(d + 0x30) = 0;
    *(int*)(d + 0x34) = 0;
    *(int*)(d + 0x38) = 0;
    Func_4fb740(x, y, z);
    *(float*)(d + 0x50) = a10;
    *(float*)(d + 0x60) = -100.0f;
    d[0x54] = a11;
    *(float*)(d + 0x64) = 1.0f;
    *(unsigned short*)(d + 0x56) = flags;
    *(short*)(d + 0x58) = 1;
    *(int*)(d + 0x6c) = 0;
    *(short*)(d + 0x5c) = a14;
    *(short*)(d + 0x5e) = 0;
    *(short*)(d + 0x68) = 0;
    *(short*)(d + 0x70) = -1;
}

extern char g_c0fd3a_4fb; // 0xc0fd3a (game paused / menu)
extern char g_c0fd39_4fb; // 0xc0fd39
extern unsigned gTimeInMs_4fbf;          // 0xc0fd74
extern unsigned gTimeInMsNonPaused_4fbf; // 0xc0fd78
extern char gCams_4fbf[];                // 0xbfc5c8 (0x238 per camera: +0 mode word)
extern unsigned char gActiveCam_4fbf;    // 0xbfc4a1
extern float gF_93bd68;                  // 0x93bd68 (0.5: the slow-motion speed factor)
bool Func_57a8e0_4fbf();                 // 0x57a8e0
float Func_4e2110_4fbf(float d0, float d1, unsigned t0, unsigned t1, float scale); // 0x4e2110
struct CHardware_4fbf {
    void Func_4e2a90(short bank, unsigned short i, int a2, int a3, short a4, unsigned flags, float a6); // 0x4e2a90
    void Func_4e2c00(short bank, short* out);                    // 0x4e2c00
    void Func_4e2c50(short bank, unsigned short i, float v, int a3); // 0x4e2c50
    void Func_4e2cf0(short bank, unsigned short i);              // 0x4e2cf0
    void Func_4e2d30(short bank, unsigned short i, CVector* pos, int a3); // 0x4e2d30
    void Func_4e2d70(short bank, unsigned short i, float v);     // 0x4e2d70
    void Func_4e3300(void* out);                                 // 0x4e3300
    void Func_4e3320(void* out);                                 // 0x4e3320
    void Func_4e3e40();                                          // 0x4e3e40
};
extern CHardware_4fbf gHardware_4fbf; // 0xbd6f60
#define SND_4FB(i) ((char*)this + 4 + (i) * 0x74)
static inline bool Paused_4fbf(char* m) { return g_c0fd3a_4fb || g_c0fd39_4fb || m[0x8cb5]; }
static inline void FollowEntity_4fbf(char* s) {
    if (*(unsigned char*)(s + 0x56) & 0x80) {
        char* e = *(char**)(s + 8);
        if (!e)
            *(short*)(s + 0x68) = 1;
        else {
            CVector* p = *(char**)(e + 0x14) ? (CVector*)(*(char**)(e + 0x14) + 0x30) : (CVector*)(e + 4);
            ((CAESoundT_4fb*)s)->Func_4fb740(p->x, p->y, p->z);
        }
    }
}
static inline void UpdateParams_4fbf(char* s, int pos) {
    if ((*(unsigned char*)(s + 0x56) & 4) && *(CAEAudioEntity**)(s + 4)) {
        (*(CAEAudioEntity**)(s + 4))->Vfunc0((int)s, pos);
        if (*(float*)(s + 0x20) == 0.0f)
            *(float*)(s + 0x64) = *(float*)(s + 0x1c);
    }
}
static inline float ChannelSpeed_4fbf(char* s) {
    float f = *(float*)(s + 0x64);
    if (!(*(unsigned char*)(s + 0x56) & 1))
        f = Func_4e2110_4fbf(*(float*)(s + 0x4c), *(float*)(s + 0x48), *(unsigned*)(s + 0x44), *(unsigned*)(s + 0x40),
                             *(float*)(s + 0x50)) * f;
    float slow = (!(*(unsigned char*)(s + 0x56) & 0x10) && Func_57a8e0_4fbf()
                  && *(short*)(gCams_4fbf + gActiveCam_4fbf * 0x238) != 0x2e)
                     ? gF_93bd68
                     : 1.0f;
    return slow * f;
}
static inline void ChannelPos_4fbf(char* s, CVector* v) {
    if (!(*(unsigned char*)(s + 0x56) & 1))
        Func_4e2400_4fb(v, (CVector*)(s + 0x24));
    else
        *v = *(CVector*)(s + 0x24);
}
// the per-frame update of all sounds: play positions advanced (frozen while paused, except flag 0x10),
// finished sounds released, positions and parameters from their entities / owners, then the channels
// given to the loudest sounds (flag 2 keeps a channel, flag bit 3 a priority) and their volume,
// position and speed set, then the hardware serviced
// 0x4fbf30
void CAESoundManager_4fb::Func_4fbf30() {
    char* m = (char*)this;
    unsigned short& numCh = *(unsigned short*)m;
    short bank = *(short*)(m + 2);
    short* chanSound = *(short**)(m + 0x87f4);
    short* playTimes = *(short**)(m + 0x87f8);
    short* order = *(short**)(m + 0x87fc);
    short* lengths = (short*)(m + 0x8800);
    short* loops = (short*)(m + 0x8a58);
    int i;
    for (short c = 0; c < (int)numCh; c++)
        (*(short**)(m + 0x87fc))[c] = -1;
    unsigned t;
    unsigned short delta;
    if (!Paused_4fbf(m)) {
        t = gTimeInMs_4fbf;
        if (!m[0x8cb4])
            delta = (unsigned short)((short)t - *(short*)(m + 0x8cb0));
        else
            delta = (unsigned short)((short)t - *(short*)(m + 0x8cb8));
        m[0x8cb4] = 0;
    } else {
        t = gTimeInMsNonPaused_4fbf;
        if (!m[0x8cb4]) {
            *(unsigned*)(m + 0x8cb8) = *(unsigned*)(m + 0x8cb0);
            delta = 0;
        } else
            delta = (unsigned short)((short)t - *(short*)(m + 0x8cb0));
        m[0x8cb4] = 1;
    }
    *(unsigned*)(m + 0x8cb0) = t;
    gHardware_4fbf.Func_4e2c00(*(unsigned short*)(m + 2), *(short**)(m + 0x87f8));
    gHardware_4fbf.Func_4e3300(lengths);
    gHardware_4fbf.Func_4e3320(loops);
    for (i = 0; i < 300; i++) {
        char* s = SND_4FB(i);
        if (*(short*)(s + 0x58) && *(short*)(s + 0x5a) && (*(unsigned char*)(s + 0x56) & 0x20)) {
            *(unsigned short*)(s + 0x56) &= 0xffdf;
            if (!*(short*)(s + 0x5e))
                *(short*)(s + 0x5c) = (short)(int)(lengths[i] * *(short*)(s + 0x5c) / 100.0);
        }
    }
    for (short c = 0; c < (int)numCh; c++) {
        short k = (*(short**)(m + 0x87f4))[c];
        if (k != -1) {
            *(short*)(SND_4FB(k) + 0x5c) = (*(short**)(m + 0x87f8))[c];
            if (*(short*)(SND_4FB((*(short**)(m + 0x87f4))[c]) + 0x68))
                gHardware_4fbf.Func_4e2cf0(*(unsigned short*)(m + 2), c);
        }
    }
    for (i = 0; i < 300; i++) {
        char* s = SND_4FB(i);
        if (!*(short*)(s + 0x58) || !*(short*)(s + 0x5a) || s[0x54])
            continue;
        float k = (!Paused_4fbf(m) || (*(unsigned char*)(s + 0x56) & 0x10)) ? (float)(short)delta : 0.0f;
        short len = lengths[i];
        int loop = (unsigned short)loops[i];
        *(short*)(s + 0x70) = len;
        if (*(short*)(s + 0x5e))
            continue;
        if (*(short*)(s + 0x68)) {
            *(short*)(s + 0x5c) = -1;
            continue;
        }
        short pos = (short)(int)(*(float*)(s + 0x64) * k + *(short*)(s + 0x5c));
        *(short*)(s + 0x5c) = pos;
        if (pos < len)
            continue;
        if ((short)loop == -1)
            *(short*)(s + 0x5c) = -1;
        else
            *(short*)(s + 0x5c) = (short)(pos % len + loop);
    }
    for (short c = 0; c < (int)numCh; c++)
        if ((*(short**)(m + 0x87f8))[c] == -1)
            (*(short**)(m + 0x87f4))[c] = -1;
    for (i = 0; i < 300; i++) {
        char* s = SND_4FB(i);
        if (!*(short*)(s + 0x58) || s[0x54] || *(short*)(s + 0x5c) != -1)
            continue;
        FollowEntity_4fbf(s);
        UpdateParams_4fbf(s, -1);
        *(short*)(s + 0x58) = 0;
        void** e = (void**)(s + 8);
        if (*e) {
            ((CEntity*)*e)->CleanUpOldReference(e);
            *e = 0;
        }
        *(int*)(s + 0x5c) = 0;
    }
    for (i = 0; i < 300; i++) {
        char* s = SND_4FB(i);
        if (!*(short*)(s + 0x58))
            continue;
        unsigned short pos = *(unsigned short*)(s + 0x5c);
        FollowEntity_4fbf(s);
        UpdateParams_4fbf(s, pos);
    }
    for (i = 0; i < 300; i++)
        if (*(short*)(SND_4FB(i) + 0x58))
            ((CAESoundT_4fb*)SND_4FB(i))->Func_4fb910();
    // the sounds keeping their channels first
    int locked = 0;
    for (short c = 0; c < (int)numCh; c++) {
        short k = (*(short**)(m + 0x87f4))[c];
        if (k != -1 && (*(unsigned char*)(SND_4FB(k) + 0x56) & 2))
            (*(short**)(m + 0x87fc))[(short)locked++] = k;
    }
    // then by volume (and priority), into the free places of the order
    for (i = 0; i < 300; i++) {
        char* s = SND_4FB(i);
        if (!*(short*)(s + 0x58) || (*(short*)(s + 0x5e) && (*(unsigned char*)(s + 0x56) & 2)) || s[0x54])
            continue;
        float vol = *(float*)(s + 0x60);
        unsigned prio = (*(unsigned char*)(s + 0x56) >> 3) & 1;
        int last = numCh - 1;
        short j = (short)last;
        while (j >= (short)locked && (*(short**)(m + 0x87fc))[j] == -1)
            j--;
        while (j >= (short)locked) {
            char* o = SND_4FB((*(short**)(m + 0x87fc))[j]);
            if (*(float*)(o + 0x60) > vol && prio <= ((*(unsigned char*)(o + 0x56) >> 3) & 1u))
                break;
            j--;
        }
        if ((int)j != (int)numCh - 1) {
            for (short n = (short)last; (int)n > j + 1; n--)
                (*(short**)(m + 0x87fc))[n] = (*(short**)(m + 0x87fc))[n - 1];
            (*(short**)(m + 0x87fc))[j + 1] = (short)i;
        }
    }
    // channels whose sound is no longer in the order stop
    for (short c = 0; c < (int)numCh; c++) {
        short k = (*(short**)(m + 0x87f4))[c];
        if (k == -1)
            continue;
        short n = 0;
        while ((int)n < (int)numCh && k != (*(short**)(m + 0x87fc))[n])
            n++;
        if ((int)n != (int)numCh)
            (*(short**)(m + 0x87fc))[n] = -1;
        else {
            *(short*)(SND_4FB(k) + 0x5e) = 0;
            (*(short**)(m + 0x87f4))[c] = -1;
            gHardware_4fbf.Func_4e2cf0(*(unsigned short*)(m + 2), c);
        }
    }
    // the rest start on free channels
    short ch = 0;
    for (short n = 0; n < (int)numCh; n++) {
        short k = (*(short**)(m + 0x87fc))[n];
        if (k == -1 || ch >= (int)numCh)
            continue;
        while ((*(short**)(m + 0x87f4))[ch] != -1)
            if (++ch >= (int)numCh)
                goto next;
        {
            (*(short**)(m + 0x87f4))[ch] = k;
            char* s = SND_4FB((*(short**)(m + 0x87fc))[n]);
            *(short*)(s + 0x5e) = 1;
            float spd = ChannelSpeed_4fbf(s);
            unsigned short f = *(unsigned short*)(s + 0x56);
            unsigned hw = (f & 1) != 0;
            hw |= ((f >> 5) & 1) << 3;
            hw |= ((f >> 8) & 1) << 2;
            hw |= ((f >> 9) & 1) << 1;
            hw |= ((f >> 6) & 1) << 4;
            hw |= ((f >> 10) & 1) << 6;
            hw |= ((f >> 11) & 1) << 7;
            hw |= ((f >> 12) & 1) << 8;
            hw |= ((f & 1) && (f & 0x10) ? 1u : 0u) << 9;
            gHardware_4fbf.Func_4e2a90(*(unsigned short*)(m + 2), ch, *(unsigned short*)(s + 2), *(unsigned short*)s,
                                        *(short*)(s + 0x5c), hw, *(float*)(s + 0x1c));
            gHardware_4fbf.Func_4e2c50(*(unsigned short*)(m + 2), ch, *(float*)(s + 0x60), 0);
            CVector v;
            ChannelPos_4fbf(s, &v);
            gHardware_4fbf.Func_4e2d30(*(unsigned short*)(m + 2), ch, &v, 0);
            gHardware_4fbf.Func_4e2d70(*(unsigned short*)(m + 2), ch, spd);
            ch++;
        }
    next:;
    }
    // the playing channels follow their sounds
    for (short c = 0; c < (int)numCh; c++) {
        short k = (*(short**)(m + 0x87f4))[c];
        if (k == -1)
            continue;
        char* s = SND_4FB(k);
        if (!*(short*)(s + 0x58))
            continue;
        if (!Paused_4fbf(m) || (*(unsigned char*)(s + 0x56) & 0x10)) {
            gHardware_4fbf.Func_4e2c50(*(unsigned short*)(m + 2), c, *(float*)(s + 0x60), 0);
            gHardware_4fbf.Func_4e2d70(*(unsigned short*)(m + 2), c, ChannelSpeed_4fbf(s));
        } else {
            gHardware_4fbf.Func_4e2c50(*(unsigned short*)(m + 2), c, -100.0f, 0);
            gHardware_4fbf.Func_4e2d70(*(unsigned short*)(m + 2), c, 0.0f);
        }
        CVector v;
        ChannelPos_4fbf(s, &v);
        gHardware_4fbf.Func_4e2d30(*(unsigned short*)(m + 2), c, &v, 0);
    }
    gHardware_4fbf.Func_4e3e40();
    for (i = 0; i < 300; i++) {
        char* s = SND_4FB(i);
        if (!*(short*)(s + 0x58))
            continue;
        *(short*)(s + 0x5a) = 1;
        signed char w = s[0x54];
        if (w > 0 && (!Paused_4fbf(m) || (*(unsigned char*)(s + 0x56) & 0x10)))
            s[0x54] = w - 1;
    }
}
