#include "AEAudioUtility.h"
#include "AESmoothFadeThread.h"
// Provisional source split by class ownership; original object boundaries are not established.
#include <dsound.h>
#include <mmsystem.h>
#include <math.h>

// 0x4fa550
bool AreAudioFloatsEqual(float a, float b, float eps) { return fabsf(a - b) < eps; }

// 0x4fa580
CAESmoothFadeThread::CAESmoothFadeThread() {
    m_hThread = INVALID_HANDLE_VALUE;
    m_nThreadId = 0;
    m_bInitialised = m_bRunning = m_nRequestCountLow = m_nRequestCountHigh = 0;
    m_nLastRequest = 0;
    m_nTime = 0;
    m_nNumAvailableBuffers = 0;
}

// 0x4fa5b0
CAESmoothFadeThread::~CAESmoothFadeThread() {}

// 0x4fa5e0
void CAESmoothFadeThread::Start() {
    m_bRunning = true;
    ResumeThread(m_hThread);
}

// 0x4fa600
void CAESmoothFadeThread::Shutdown() { m_bRunning = false; }

// 0x4fa610
DWORD CAESmoothFadeThread::WaitForThread() { return WaitForSingleObject(m_hThread, INFINITE); }

// a fade of buffer from its volume now to volume (dB) over fadeTimeMs ms (-2 / -1: 20/28 or 20/30 ms by the
// buffer's caps), stopping the buffer at the end when stopAtEnd; false when none is started
// 0x4fa620
bool CAESmoothFadeThread::Fade(IDirectSoundBuffer* buffer, float volume, int fadeTimeMs, int stopAtEnd) {
    bool found = false;
    if (!m_bInitialised || m_bSmoothFadesDisabled)
        return false;
    DWORD status;
    ((IDirectSoundBuffer*)buffer)->GetStatus(&status);
    if (!(status & DSBSTATUS_PLAYING))
        return false;
    LONG v;
    ((IDirectSoundBuffer*)buffer)->GetVolume(&v);
    float now = (float)(v / 100.0);
    if (now == volume || AreAudioFloatsEqual(now, volume, 0.1f)) {
        if ((char)stopAtEnd)
            ((IDirectSoundBuffer*)buffer)->Stop();
        return true;
    }
    short duration = (short)fadeTimeMs;
    int idx = stopAtEnd;
    int i;
    int count = m_nNumAvailableBuffers;
    for (i = 0; i < count; i++) {
        tVolumeFade* f = &m_aFades[i];
        if (f->state == 0) {
            if (!found) {
                found = true;
                idx = i;
            }
        } else if (f->state == 1 && f->buffer == (void*)buffer && (unsigned)(f->startTime - m_nTime + duration) > 1) {
            found = true;
            idx = i;
            break;
        }
    }
    if (!found)
        return false;
    tVolumeFade* f = &m_aFades[idx];
    if (f->state == 1) {
        if (f->stopAtEnd)
            return true;
    } else {
        gNumSoundChannelsUsed++;
        ((IDirectSoundBuffer*)buffer)->AddRef();
        f->buffer = (IDirectSoundBuffer*)buffer;
    }
    f->current = now;
    f->start = now;
    f->stopAtEnd = (char)stopAtEnd;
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

// cancels the fades running on buffer
// 0x4fa800
void CAESmoothFadeThread::CancelBufferFades(IDirectSoundBuffer* buffer) {
    if (m_bSmoothFadesDisabled)
        return;
    for (int i = 0; i < 0x40; i++) {
        if (m_aFades[i].state == 1 && m_aFades[i].buffer == (void*)buffer)
            m_aFades[i].state = 2;
    }
}

// sets a buffer's volume (dB) now; cancels a running fade on it unless the target is (nearly) the same
// 0x4fa860
void CAESmoothFadeThread::SetVolume(IDirectSoundBuffer* buffer, float volume) {
    if (!m_bSmoothFadesDisabled) {
        for (int i = 0; i < 0x40; i++) {
            if (m_aFades[i].state == 1 && m_aFades[i].buffer == (void*)buffer) {
                if (m_aFades[i].stopAtEnd)
                    return;
                if (volume == m_aFades[i].target)
                    return;
                float d = m_aFades[i].target - volume;
                d = fabsf(d);
                if (d < 0.01f)
                    return;
                m_aFades[i].state = 2;
                break;
            }
        }
    }
    ((IDirectSoundBuffer*)buffer)->SetVolume((LONG)(volume * 100.0));
}

// one pass of the fade thread's loop (0x4faab0) without the sleep
// 0x4fa900
void CAESmoothFadeThread::Service() {
    LONG vol = 0;
    m_nTime = (unsigned)CAEAudioUtility::GetCurrentTimeInMS();
    tVolumeFade* f = m_aFades;
    for (int i = 0; i < 0x40; i++, f++) {
        if (f->state == 1 && f->buffer) {
            unsigned elapsed = m_nTime; // time first, then turned into the elapsed in place (matches the register use)
            if (elapsed < f->startTime)
                continue;
            elapsed -= f->startTime;
            unsigned duration = f->duration;
            if (elapsed >= duration) {
                f->buffer->GetVolume(&vol);
                float v = (float)(vol / 100.0);
                if (!f->stopAtEnd && v != f->current && !AreAudioFloatsEqual(v, f->current, 0.01f))
                    goto release; // changed by someone else: leave it
                f->buffer->SetVolume((LONG)(f->target * 100.0));
                if (f->stopAtEnd)
                    f->buffer->Stop();
                goto release;
            } else {
                float e = (float)(f->delta / 20.0);
                float p = (float)pow(10.0, (double)e);
                p = p - 1.0f;
                float r = p * ((float)elapsed / (int)duration);
                r = 1.0f + r;
                r = (float)log10(r);
                r = (float)(r * 20.0 + f->start);
                f->current = r;
                f->buffer->SetVolume((LONG)(r * 100.0));
            }
        } else if (f->state == 2) {
        release:
            gNumSoundChannelsUsed--;
            if (f->buffer)
                f->buffer->Release();
            f->state = 0;
            f->buffer = 0;
        }
    }
}

// 0x4faab0
DWORD RunSmoothFadeThread(void* param) { // sic: cdecl (plain ret) passed to CreateThread
    CAESmoothFadeThread* self = (CAESmoothFadeThread*)param;
    while (self->m_bRunning) {
        LONG vol = 0;
        self->m_nTime = (unsigned)CAEAudioUtility::GetCurrentTimeInMS();
        tVolumeFade* f = self->m_aFades;
        for (int i = 0; i < 0x40; i++, f++) {
            if (f->state == 1 && f->buffer) {
                if (self->m_nTime < f->startTime)
                    continue;
                unsigned elapsed = self->m_nTime - f->startTime;
                if (elapsed >= f->duration) {
                    f->buffer->GetVolume(&vol);
                    float v = (float)(vol / 100.0);
                    bool set = true;
                    if (!f->stopAtEnd && v != f->current) {
                        float d = v - f->current;
                        d = fabsf(d);
                        if (!(d < 0.01f))
                            set = false; // changed by someone else: leave it
                    }
                    if (set) {
                        f->buffer->SetVolume((LONG)(100.0 * f->target));
                        if (f->stopAtEnd)
                            f->buffer->Stop();
                    }
                    gNumSoundChannelsUsed--;
                    if (f->buffer)
                        f->buffer->Release();
                    f->state = 0;
                    f->buffer = 0;
                } else {
                    float e = (float)(f->delta / 20.0);
                    float p = (float)pow(10.0, (double)e);
                    p = p - 1.0f;
                    float r = p * ((float)elapsed / f->duration);
                    r = 1.0f + r;
                    r = (float)log10(r);
                    r = (float)(r * 20.0 + f->start);
                    f->current = r;
                    f->buffer->SetVolume((LONG)(r * 100.0));
                }
            } else if (f->state == 2) {
                gNumSoundChannelsUsed--;
                if (f->buffer)
                    f->buffer->Release();
                f->buffer = 0;
                f->state = 0;
            }
        }
        Sleep(1);
    }
    return 0;
}

// creates the fade thread (suspended; 0x4fa5e0 resumes it)
// 0x4faca0
bool CAESmoothFadeThread::Initialise() {
    tVolumeFade* f = m_aFades;
    for (int i = 0; i < 0x40; i++) {
        f[i].state = 0;
        f[i].buffer = 0;
    }
    HANDLE h = CreateThread(0, 0, (LPTHREAD_START_ROUTINE)RunSmoothFadeThread, this, CREATE_SUSPENDED, &m_nThreadId);
    m_hThread = h;
    if (h == INVALID_HANDLE_VALUE) {
        m_bInitialised = 0;
        return false;
    }
    SetThreadPriority(h, THREAD_PRIORITY_NORMAL);
    m_bSmoothFadesDisabled = 0;
    m_bInitialised = 1;
    return true;
}
