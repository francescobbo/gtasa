// Unit row 0x4fe3e2-0x4fef00 (no RTTI; after CAEStreamingDecoder): the streaming thread object and the
// stream XOR key (CStreamXorTransform).
#include <windows.h>
#include <mmsystem.h>
#include <dsound.h>
#include "AEAudioChannel.h"
#include "AEStreamingDecoder.h"
#include "AEVorbisDecoder.h"
#include "StreamXorTransform.h"
#include "AEUserTracks.h"
#include "AEAudioEntity.h"
#include "AESound.h"

class CUnk_4e9ad7 { // stream pack / track tables (reads AUDIO\CONFIG\STRMPAKS.DAT, TRAKLKUP.DAT; 0x1fa4 bytes)
public:
    CUnk_4e9ad7* Func_4eb6e0(); // 0x4eb6e0
    bool Func_4eb8f0();         // 0x4eb8f0
    CAEDataStream* Func_4eb9c0(int track); // 0x4eb9c0: open a track's data stream
};
bool Func_77a0f0();                              // 0x77a0f0: game window active
unsigned __int64 Func_4e44e0();                  // 0x4e44e0: milliseconds

// Thread that services the streaming channel and opens the requested tracks (+0xe14 of the sound
// hardware object 0xbd6f60). No RTTI: placeholder-style name from behaviour.
class CStreamThread {
public:
    CStreamThread();                                 // 0x4fe3f0
    ~CStreamThread();                                // 0x4fe400
    int   GetPlayTime();                             // 0x4fe760 (-8 while idle)
    int   GetLength();                               // 0x4fe780
    int   GetActiveStreamID();                       // 0x4fe7a0
    void  Stop();                                    // 0x4fe7b0
    void  Shutdown();                                // 0x4fe7e0
    void  Resume();                                  // 0x4fe410
    DWORD Wait();                                    // 0x4fe440
    void  PlayTrack(int track, int next, int startMs, char flag, char user, char nextUser); // 0x4fe450
    bool  Initialise(CAEStreamingChannel* channel);  // 0x4feb60
    CAEStreamingDecoder* OpenTrack(int track, bool user);
    void  CacheStatus();
    void  Service();                                 // 0x4fe4c0 one step of the thread's loop

    HANDLE               m_hThread;        // +0x0
    DWORD                m_nThreadId;      // +0x4
    CAEStreamingChannel* m_pChannel;       // +0x8
    CUnk_4e9ad7*         m_pTrackTables;   // +0xc
    bool                 m_bInitialised;   // +0x10
    bool                 m_bRunning;       // +0x11 thread loop condition
    bool                 m_bRequest;       // +0x12 a play request is pending (fields below)
    bool                 m_bUserTrack;     // +0x13
    bool                 m_bNextUserTrack; // +0x14
    bool                 m_bIdle;          // +0x15 nothing could be opened
    bool                 m_bStopRequest;   // +0x16
    char                 pad_17;
    int                  m_nTrack;         // +0x18
    int                  m_nStartMs;       // +0x1c
    int                  m_nNextTrack;     // +0x20 -1 = none
    unsigned char        m_nPlayFlag;      // +0x24 passed to Func_4fde60
    char                 pad_25[3];
    int                  m_nPlayTime;      // +0x28 cached channel status
    int                  m_nLength;        // +0x2c
    int                  m_nStreamID;      // +0x30
    int                  m_nActiveStreamID;// +0x34
    CRITICAL_SECTION     m_lock;           // +0x38
};
static_assert(sizeof(CStreamThread) == 0x50, "CStreamThread fields up to +0x50");

class CUnk_4fe3e2 { // placeholder: class unknown (row 0x4fe3e2)
public:
    int Func_4fe790();
    char Func_4fe7d0();
    void Func_4fee60(float a0);
    char pad_0[0x13];
    char field_13; // +0x13
    float field_14; // +0x14
    char pad_18[0x18];
    int field_30; // +0x30
    char pad_34[0x64];
    char field_98; // +0x98
    char pad_99[0x7];
    CUnk_4fe3e2* field_a0; // +0xa0
    CUnk_4fe3e2* field_a4; // +0xa4
};

// 0x4fe3f0
CStreamThread::CStreamThread() {}

// 0x4fe400
CStreamThread::~CStreamThread() { DeleteCriticalSection(&m_lock); }

// ResumeThread, marking it running.
// 0x4fe410
void CStreamThread::Resume() {
    m_bRunning = true;
    ResumeThread(m_hThread);
}

// WaitForSingleObject(INFINITE) on the thread.
// 0x4fe440
DWORD CStreamThread::Wait() { return WaitForSingleObject(m_hThread, INFINITE); }

bool Func_4f32c0(int track); // 0x4f32c0 (true: the track is not to be played)
// queues a play request for the thread (stopping a channel that still reports -2)
// 0x4fe450
void CStreamThread::PlayTrack(int track, int next, int startMs, char flag, char user, char nextUser) {
    if (Func_4f32c0(track))
        return;
    EnterCriticalSection(&m_lock);
    if (m_pChannel->GetPlayTime() == -2)
        m_pChannel->Stop();
    m_nNextTrack = next;
    m_nStartMs = startMs;
    m_nTrack = track;
    m_nPlayFlag = flag;
    m_bUserTrack = user;
    m_bNextUserTrack = nextUser;
    m_bRequest = true;
    LeaveCriticalSection(&m_lock);
}

inline CAEStreamingDecoder* CStreamThread::OpenTrack(int track, bool user) {
    if (user)
        return gUserTracks.OpenTrack(track);
    return new CAEVorbisDecoder(m_pTrackTables->Func_4eb9c0(track), false);
}

inline void CStreamThread::CacheStatus() {
    m_nActiveStreamID = m_pChannel->GetActiveStreamID();
    m_nPlayTime = m_pChannel->GetPlayTime();
    m_nStreamID = m_pChannel->GetStreamID();
    m_nLength = m_pChannel->GetLength();
}

// one step of the stream thread's work (as in its loop 0x4fe820): a stop request, a pending play request
// (the next track and the requested one opened, the channel given them), else the cached status
// 0x4fe4c0
void CStreamThread::Service() {
    CAEStreamingDecoder* nextDec = 0;
    if (m_bStopRequest) {
        m_bStopRequest = false;
        m_pChannel->Stop();
    }
    if (!m_bRequest) {
        if (m_bIdle)
            return;
        CacheStatus();
        return;
    }
    EnterCriticalSection(&m_lock);
    bool user = m_bUserTrack;
    int track = m_nTrack, next = m_nNextTrack;
    unsigned char flag = m_nPlayFlag;
    unsigned startMs = m_nStartMs;
    m_bRequest = false;
    if (next == -1)
        m_pChannel->SetNextStream(0);
    else {
        nextDec = OpenTrack(next, m_bNextUserTrack);
        if (nextDec && !nextDec->Initialise()) {
            delete nextDec;
            nextDec = 0;
        }
        if (m_pChannel->GetActiveStreamID() == track) {
            if (nextDec)
                m_pChannel->SetNextStream(nextDec);
            m_pChannel->Func_4fda20();
            goto status;
        }
    }
    {
        CAEStreamingDecoder* dec = OpenTrack(track, user);
        if (dec) {
            if (dec->Initialise()) {
                dec->SetCursor(startMs % dec->GetStreamLengthMs());
                m_pChannel->SetNextStream(nextDec ? nextDec : 0);
                m_pChannel->Func_4fde60(dec, flag, 1);
                m_bIdle = false;
                goto status;
            }
            delete dec;
        }
        m_pChannel->SetNextStream(0);
        if (!nextDec)
            m_bIdle = true;
        else {
            m_pChannel->Func_4fde60(nextDec, flag, 1);
            m_bIdle = false;
        }
    }
status:
    if (!m_bIdle)
        CacheStatus();
    else if (next == -1)
        m_nActiveStreamID = m_nStreamID = track;
    else
        m_nActiveStreamID = m_nStreamID = next;
    LeaveCriticalSection(&m_lock);
}

// the channel's play time, -8 while idle
// 0x4fe760
int CStreamThread::GetPlayTime() {
    if (!m_bIdle)
        return m_pChannel->GetPlayTime();
    return -8;
}

// 0x4fe780
int CStreamThread::GetLength() { return m_nLength; }

// 0x4fe790
int CUnk_4fe3e2::Func_4fe790() { return field_30; }

// 0x4fe7a0
int CStreamThread::GetActiveStreamID() { return m_nActiveStreamID; }

// 0x4fe7b0
void CStreamThread::Stop() {
    m_pChannel->Stop();
    m_bStopRequest = true;
}

// 0x4fe7d0
char CUnk_4fe3e2::Func_4fe7d0() { return field_13; }

struct CTrackTables { void Shutdown(); }; // 0x4eb700

// 0x4fe7e0
void CStreamThread::Shutdown() {
    m_bRunning = false;
    if (m_bInitialised) {
        CUnk_4e9ad7* tables = m_pTrackTables;
        if (tables) {
            ((CTrackTables*)tables)->Shutdown();
            operator delete(tables);
        }
        m_bInitialised = false;
        return;
    }
    m_bInitialised = false;
}

// 0x4fe820
DWORD WINAPI StreamThread_4fe820(void* param) {
    CStreamThread* self = (CStreamThread*)param;
    bool wasActive = true, faded = false;
    while (self->m_bRunning) {
        bool active = Func_77a0f0();
        if (active) {
            if (!wasActive && faded)
                self->m_pChannel->Play(0, 0, 1.0f);
            unsigned t0 = (unsigned)Func_4e44e0();
            if (self->m_bStopRequest) {
                self->m_bStopRequest = false;
                self->m_pChannel->Stop();
            }
            if (!self->m_bRequest) {
                if (!self->m_bIdle)
                    self->CacheStatus();
            } else {
                EnterCriticalSection(&self->m_lock);
                bool user = self->m_bUserTrack, nextUser = self->m_bNextUserTrack;
                int track = self->m_nTrack, next = self->m_nNextTrack, startMs = self->m_nStartMs;
                unsigned char flag = self->m_nPlayFlag;
                self->m_bRequest = false;
                CAEStreamingDecoder* nextDec = 0;
                bool done = false;
                if (next != -1) {
                    nextDec = self->OpenTrack(next, nextUser);
                    if (nextDec && !nextDec->Initialise()) {
                        delete nextDec;
                        nextDec = 0;
                    }
                    if (self->m_pChannel->GetActiveStreamID() == track) {
                        if (nextDec)
                            self->m_pChannel->SetNextStream(nextDec);
                        self->m_pChannel->Func_4fda20();
                        done = true;
                    }
                } else
                    self->m_pChannel->SetNextStream(0);
                if (!done) {
                    CAEStreamingDecoder* dec = self->OpenTrack(track, user);
                    if (dec && dec->Initialise()) {
                        dec->SetCursor(startMs % dec->GetStreamLengthMs());
                        self->m_pChannel->SetNextStream(nextDec);
                        self->m_pChannel->Func_4fde60(dec, flag, 1);
                        self->m_bIdle = false;
                    } else {
                        if (dec)
                            delete dec;
                        self->m_pChannel->SetNextStream(0);
                        if (nextDec) {
                            self->m_pChannel->Func_4fde60(nextDec, flag, 1);
                            self->m_bIdle = false;
                        } else
                            self->m_bIdle = true;
                    }
                }
                if (!self->m_bIdle)
                    self->CacheStatus();
                else if (next == -1)
                    self->m_nActiveStreamID = self->m_nStreamID = track;
                else
                    self->m_nActiveStreamID = self->m_nStreamID = next;
                LeaveCriticalSection(&self->m_lock);
            }
            self->m_pChannel->Service();
            unsigned now = (unsigned)Func_4e44e0();
            if (now - t0 < 5)
                Sleep(t0 - now + 5);
        } else if (wasActive) {
            if (self->m_pChannel->IsPlaying()) {
                self->m_pChannel->FadeOutAndStop();
                faded = true;
            } else
                faded = false;
        }
        wasActive = active;
        Sleep(100);
    }
    return 0;
}

// 0x4feb60
bool CStreamThread::Initialise(CAEStreamingChannel* ch) {
    m_bInitialised = true;
    m_bRunning = false;
    m_bRequest = false;
    m_bIdle = false;
    m_bStopRequest = false;
    m_nActiveStreamID = ch->GetActiveStreamID();
    m_nPlayTime = ch->GetPlayTime();
    m_nStreamID = ch->GetStreamID();
    m_nLength = ch->GetLength();
    HANDLE h = CreateThread(0, 0, StreamThread_4fe820, this, CREATE_SUSPENDED, &m_nThreadId);
    m_hThread = h;
    SetThreadPriority(h, THREAD_PRIORITY_NORMAL);
    InitializeCriticalSection(&m_lock);
    m_pChannel = ch;
    void* p = operator new(0x1fa4);
    m_pTrackTables = p ? ((CUnk_4e9ad7*)p)->Func_4eb6e0() : 0;
    m_pTrackTables->Func_4eb8f0();
    return m_bInitialised;
}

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

#define TWIN_B(o) (*(unsigned char*)((char*)this + (o)))
#define TWIN_S(o) (*(short*)((char*)this + (o)))
#define TWIN_P(o) (*(CAESound_4fb**)((char*)this + (o)))
// 0x4fecb0
void CAETwinLoopSoundEntity::Initialise(short bank, short sfx1, short sfx2, CAEAudioEntity* parent, short a4,
                                        short a5, short a6, short a7) {
    TWIN_S(0x7e) = sfx1;
    TWIN_S(0x7c) = bank;
    *(CAEAudioEntity**)((char*)this + 0x84) = parent;
    TWIN_S(0x80) = sfx2;
    TWIN_S(0x8e) = a4;
    TWIN_S(0x90) = a5;
    TWIN_S(0x8a) = -1;
    field_a0 = 0;
    field_a4 = 0;
    TWIN_S(0x8c) = -1;
    TWIN_S(0x9a) = a6;
    TWIN_B(0x98) = 1;
    TWIN_S(0x9c) = a7;
    field_88 = 1;
}

// 0x4fed40
void CAETwinLoopSoundEntity::StopSounds_4fed40() {
    if (field_a0)
        TWIN_P(0xa0)->Func_4fafa0();
    if (field_a4)
        TWIN_P(0xa4)->Func_4fafa0();
}

// 0x4fed70
void CAETwinLoopSoundEntity::StopSoundAndForget() {
    if (field_a0) {
        TWIN_P(0xa0)->StopSoundAndForget();
        field_a0 = 0;
    }
    if (field_a4) {
        TWIN_P(0xa4)->StopSoundAndForget();
        field_a4 = 0;
    }
    field_88 = 0;
}

// the position of both sounds, the volume of the one playing, the speed of both
// 0x4fedc0
void CAETwinLoopSoundEntity::Update(CVector pos, float volume, float speed) {
    if (field_a0) {
        TWIN_P(0xa0)->SetPosition(pos.x, pos.y, pos.z);
        if (TWIN_B(0x98))
            *(float*)((char*)TWIN_P(0xa0) + 0x14) = volume;
        *(float*)((char*)TWIN_P(0xa0) + 0x1c) = speed;
    }
    if (field_a4) {
        TWIN_P(0xa4)->SetPosition(pos.x, pos.y, pos.z);
        if (!TWIN_B(0x98))
            *(float*)((char*)TWIN_P(0xa4) + 0x14) = volume;
        *(float*)((char*)TWIN_P(0xa4) + 0x1c) = speed;
    }
}

// 0x4fee60
void CUnk_4fe3e2::Func_4fee60(float a0) {
    if (field_a0 && field_98) {
        field_a0->field_14 = a0;
    }
    if (field_a4 && !field_98) {
        field_a4->field_14 = a0;
    }
}
