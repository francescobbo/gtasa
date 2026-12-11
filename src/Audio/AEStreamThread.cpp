#include "AETwinLoopSoundEntity.h"
#include "AEAudioUtility.h"
#include "AEUserTracks.h"
// Unit row 0x4fe3e2-0x4fef00 (no RTTI; after CAEStreamingDecoder): the streaming thread object and the
// stream XOR key (CStreamXorTransform).
#include <windows.h>
#include "App.h"
#include <mmsystem.h>
#include <dsound.h>
#include "AEAudioChannel.h"
#include "AEStreamingDecoder.h"
#include "AEVorbisDecoder.h"
#include "StreamXorTransform.h"
#include "AEAudioEntity.h"
#include "AESound.h"
#include "AEStreamThread.h"
#include "AEMP3TrackLoader.h"

// 0x4fe3f0
CAEStreamThread::CAEStreamThread() {}

// 0x4fe400
CAEStreamThread::~CAEStreamThread() { DeleteCriticalSection(&m_criticalSection); }

// ResumeThread, marking it running.
// 0x4fe410
void CAEStreamThread::Resume() {
    m_bThreadActive = true;
    ResumeThread(m_nHandle);
}

// WaitForSingleObject(INFINITE) on the thread.
// 0x4fe440
DWORD CAEStreamThread::WaitForExit() { return WaitForSingleObject(m_nHandle, INFINITE); }

// queues a play request for the thread (stopping a channel that still reports -2)
// 0x4fe450
void CAEStreamThread::PlayTrack(int track, int next, int startMs, char flag, bool user, bool nextUser) {
    if (IsTrackRemoved(track))
        return;
    EnterCriticalSection(&m_criticalSection);
    if (m_pStreamingChannel->GetPlayTime() == -2)
        m_pStreamingChannel->Stop();
    m_iNextTrackId = next;
    m_nStartMs = startMs;
    m_iTrackId = track;
    m_TrackFlags = flag;
    m_bIsUserTrack = user;
    m_bNextIsUserTrack = nextUser;
    m_bNeedsService = true;
    LeaveCriticalSection(&m_criticalSection);
}

__forceinline CAEStreamingDecoder* CAEStreamThread::OpenTrack(int track, bool user) { // inlined twice into Service, as in the original
    if (user)
        return gUserTracks.OpenTrack(track);
    return new CAEVorbisDecoder(m_pMp3TrackLoader->GetDataStream(track), false);
}

inline void CAEStreamThread::CacheStatus() {
    m_nPlayingTrackId = m_pStreamingChannel->GetPlayingTrackID();
    m_nPlayTime = m_pStreamingChannel->GetPlayTime();
    m_nActiveTrackId = m_pStreamingChannel->GetActiveTrackID();
    m_nTrackLengthMs = m_pStreamingChannel->GetLength();
}

// one step of the stream thread's work (as in its loop 0x4fe820): a stop request, a pending play request
// (the next track and the requested one opened, the channel given them), else the cached status
// 0x4fe4c0
__forceinline void CAEStreamThread::Service() { // also inlined into MainLoop, as in the original
    struct {
        int v;
    } zero = {};
    if (m_bStopRequest != (unsigned char)zero.v) {
        *(unsigned char*)&m_bStopRequest = (unsigned char)zero.v;
        m_pStreamingChannel->Stop();
    }
    if (m_bNeedsService == (unsigned char)zero.v) {
        if (m_bPreparingStream != (unsigned char)zero.v)
            return;
        CacheStatus();
        return;
    }
    EnterCriticalSection(&m_criticalSection);
    int track = m_iTrackId;
    bool user = m_bIsUserTrack;
    unsigned char flag = m_TrackFlags;
    bool nextUser = m_bNextIsUserTrack;
    unsigned startMs = m_nStartMs;
    int next = m_iNextTrackId;
    *(unsigned char*)&m_bNeedsService = (unsigned char)zero.v;
    CAEStreamingDecoder* nextDec = 0;
    if (next != -1) {
        nextDec = OpenTrack(next, nextUser);
        if (nextDec && !nextDec->Initialise()) {
            delete nextDec;
            nextDec = 0;
        }
        if (m_pStreamingChannel->GetPlayingTrackID() == track) {
            if (nextDec)
                m_pStreamingChannel->SetNextStream(nextDec);
            m_pStreamingChannel->SetReady();
            goto status;
        }
    } else {
        m_pStreamingChannel->SetNextStream(0);
    }
    {
        CAEStreamingDecoder* dec = OpenTrack(track, user);
        if (dec) {
            if (dec->Initialise()) {
                dec->SetCursor(startMs % dec->GetStreamLengthMs());
                m_pStreamingChannel->SetNextStream(nextDec ? nextDec : 0);
                m_pStreamingChannel->PrepareStream(dec, flag, 1);
                m_bPreparingStream = false;
                goto status;
            }
            delete dec;
        }
        m_pStreamingChannel->SetNextStream(0);
        if (nextDec) {
            m_pStreamingChannel->PrepareStream(nextDec, flag, 1);
            m_bPreparingStream = false;
        } else
            m_bPreparingStream = true;
    }
status:
    if (!m_bPreparingStream)
        CacheStatus();
    else if (next == -1)
        m_nPlayingTrackId = m_nActiveTrackId = track;
    else
        m_nPlayingTrackId = m_nActiveTrackId = next;
    LeaveCriticalSection(&m_criticalSection);
}

// the channel's play time, -8 while idle
// 0x4fe760
int CAEStreamThread::GetTrackPlayTime() {
    if (!m_bPreparingStream)
        return m_pStreamingChannel->GetPlayTime();
    return -8;
}

// 0x4fe780
int CAEStreamThread::GetTrackLengthMs() { return m_nTrackLengthMs; }

// 0x4fe790
int CAEStreamThread::GetActiveTrackID() { return m_nActiveTrackId; }

// 0x4fe7a0
int CAEStreamThread::GetPlayingTrackID() { return m_nPlayingTrackId; }

// 0x4fe7b0
void CAEStreamThread::StopTrack() {
    m_pStreamingChannel->Stop();
    m_bStopRequest = true;
}

// 0x4fe7d0
char CAEStreamThread::IsUserTrack() { return m_bIsUserTrack; }

// 0x4fe7e0
void CAEStreamThread::Shutdown() {
    m_bThreadActive = false;
    if (m_bActive)
        delete m_pMp3TrackLoader;
    m_bActive = false;
}

// 0x4fe820
DWORD WINAPI CAEStreamThread::MainLoop(void* param) {
    CAEStreamThread* self = (CAEStreamThread*)param;
    bool wasActive = true, faded = false;
    while (self->m_bThreadActive) {
        bool active = IsForegroundApp();
        if (active) {
            if (!wasActive && faded)
                self->m_pStreamingChannel->Play(0, 0, 1.0f);
            unsigned t0 = (unsigned)CAEAudioUtility::GetCurrentTimeInMS();
            self->Service();
            self->m_pStreamingChannel->Service();
            unsigned now = (unsigned)CAEAudioUtility::GetCurrentTimeInMS();
            if (now - t0 < 5)
                Sleep(t0 - now + 5);
        } else if (wasActive) {
            if (self->m_pStreamingChannel->IsPlaying()) {
                self->m_pStreamingChannel->Pause();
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
bool CAEStreamThread::Initialise(CAEStreamingChannel* ch) {
    m_bActive = true;
    m_bThreadActive = false;
    m_bNeedsService = false;
    m_bPreparingStream = false;
    m_bStopRequest = false;
    m_nPlayingTrackId = ch->GetPlayingTrackID();
    m_nPlayTime = ch->GetPlayTime();
    m_nActiveTrackId = ch->GetActiveTrackID();
    m_nTrackLengthMs = ch->GetLength();
    HANDLE h = CreateThread(0, 0, MainLoop, this, CREATE_SUSPENDED, &m_lpThreadId);
    m_nHandle = h;
    SetThreadPriority(h, THREAD_PRIORITY_NORMAL);
    InitializeCriticalSection(&m_criticalSection);
    m_pStreamingChannel = ch;
    m_pMp3TrackLoader = new CAEMP3TrackLoader;
    m_pMp3TrackLoader->Initialise();
    return m_bActive;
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

// 0x4fecb0
void CAETwinLoopSoundEntity::Initialise(short bank, short soundA, short soundB, CAEAudioEntity* parent,
                                        unsigned short swapTimeMin, unsigned short swapTimeMax, short playPercentageA,
                                        short playPercentageB) {
    m_BankSlot = bank;
    m_SoundIDs[0] = soundA;
    m_SoundIDs[1] = soundB;
    m_AudioEntity = parent;
    m_SwapTimeMin = swapTimeMin;
    m_SwapTimeMax = swapTimeMax;
    m_SoundsLengths[0] = -1;
    m_SoundsLengths[1] = -1;
    m_Sounds[0] = 0;
    m_Sounds[1] = 0;
    m_SoundPlayPercentages[0] = playPercentageA;
    m_IsPlayingFirstSound = true;
    m_SoundPlayPercentages[1] = playPercentageB;
    m_IsInUse = 1;
}

// 0x4fed40
void CAETwinLoopSoundEntity::StopSound() {
    if (m_Sounds[0])
        m_Sounds[0]->StopSound();
    if (m_Sounds[1])
        m_Sounds[1]->StopSound();
}

// 0x4fed70
void CAETwinLoopSoundEntity::StopSoundAndForget() {
    if (m_Sounds[0]) {
        m_Sounds[0]->StopSoundAndForget();
        m_Sounds[0] = 0;
    }
    if (m_Sounds[1]) {
        m_Sounds[1]->StopSoundAndForget();
        m_Sounds[1] = 0;
    }
    m_IsInUse = 0;
}

// the position of both sounds, the volume of the one playing, the speed of both
// 0x4fedc0
void CAETwinLoopSoundEntity::UpdateTwinLoopSound(CVector pos, float volume, float speed) {
    if (m_Sounds[0]) {
        m_Sounds[0]->SetPosition(pos);
        if (m_IsPlayingFirstSound)
            m_Sounds[0]->m_Volume = volume;
        m_Sounds[0]->m_Speed = speed;
    }
    if (m_Sounds[1]) {
        m_Sounds[1]->SetPosition(pos);
        if (!m_IsPlayingFirstSound)
            m_Sounds[1]->m_Volume = volume;
        m_Sounds[1]->m_Speed = speed;
    }
}

// 0x4fee60
void CAETwinLoopSoundEntity::SetEmittedVolume(float volume) {
    if (m_Sounds[0] && m_IsPlayingFirstSound)
        m_Sounds[0]->m_Volume = volume;
    if (m_Sounds[1] && !m_IsPlayingFirstSound)
        m_Sounds[1]->m_Volume = volume;
}
