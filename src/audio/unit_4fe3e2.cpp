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

// ---- Stream thread object (+0xe14 of the sound hardware object 0xbd6f60). Fields by offset:
// +0 thread, +4 id, +8 streaming channel, +0xc track tables, +0x10 ok, +0x11 running,
// +0x12 request pending (+0x13 user track, +0x14 next is user track, +0x18 track, +0x1c start ms,
// +0x20 next track, +0x24 flag), +0x15 idle, +0x16 stop request, +0x28..0x34 cached status,
// +0x38 critical section.
#include <mmsystem.h>
#include <dsound.h>
#include "AEAudioChannel.h"
#include "AEStreamingDecoder.h"
class CAEVorbisDecoder : public CAEStreamingDecoder { // see AEVorbisDecoder.cpp
public:
    CAEVorbisDecoder(CAEDataStream* stream, bool checkLength); // 0x50e300
    bool     Initialise();
    unsigned FillBuffer(void* buf, unsigned size);
    int      GetStreamLengthMs();
    int      GetStreamPlayTimeMs();
    void     SetCursor(unsigned ms);
    int      GetSampleRate();
    ~CAEVorbisDecoder();
    int      GetStreamID();
    char data_8[0x24];
};
class CUnk_4e9ad7 {
public:
    CUnk_4e9ad7* Func_4eb6e0(); // 0x4eb6e0
    bool Func_4eb8f0();         // 0x4eb8f0
    CAEDataStream* Func_4eb9c0(int track); // 0x4eb9c0: open a track's data stream
};
// user track decoder
struct CClass_bfaf34_4fe820 {
    CAEStreamingDecoder* Func_4ffa40(int track); // 0x4ffa40
};
extern CClass_bfaf34_4fe820 gObj_bfaf34_4fe820; // 0xbfaf34
struct CStreamChannelExtra_4fe820 {              // CAEStreamingChannel members used here
    void Func_4fd7e0(CAEStreamingDecoder* next); // 0x4fd7e0
    void Func_4fda20();                          // 0x4fda20
};
bool Func_77a0f0();                              // 0x77a0f0: game window active
unsigned __int64 Func_4e44e0();                  // 0x4e44e0: milliseconds
struct CClass_e14 { bool Func_4feb60(void* streaming); };
#define TB(o) (*(unsigned char*)(self + (o)))
#define TD(o) (*(int*)(self + (o)))
#define TCH ((CAEStreamingChannel*)TD(8))
#define TX ((CStreamChannelExtra_4fe820*)TD(8))

static CAEStreamingDecoder* OpenTrack_4fe820(char* self, int track, bool user) {
    if (user)
        return gObj_bfaf34_4fe820.Func_4ffa40(track);
    return new CAEVorbisDecoder(((CUnk_4e9ad7*)TD(0xc))->Func_4eb9c0(track), false);
}

static void CacheStatus_4fe820(char* self) {
    TD(0x34) = TCH->GetActiveStreamID();
    TD(0x28) = TCH->Vfunc3();
    TD(0x30) = TCH->GetStreamID();
    TD(0x2c) = TCH->Vfunc4();
}

// 0x4fe820
DWORD WINAPI StreamThread_4fe820(void* param) {
    char* self = (char*)param;
    bool wasActive = true, faded = false;
    while (TB(0x11)) {
        bool active = Func_77a0f0();
        if (active) {
            if (!wasActive && faded)
                TCH->Vfunc5(0, 0, 1.0f);
            unsigned t0 = (unsigned)Func_4e44e0();
            if (TB(0x16)) {
                TB(0x16) = 0;
                TCH->Vfunc7();
            }
            if (!TB(0x12)) {
                if (!TB(0x15))
                    CacheStatus_4fe820(self);
            } else {
                EnterCriticalSection((CRITICAL_SECTION*)(self + 0x38));
                bool user = TB(0x13) != 0, nextUser = TB(0x14) != 0;
                int track = TD(0x18), next = TD(0x20), startMs = TD(0x1c);
                unsigned char flag = TB(0x24);
                TB(0x12) = 0;
                CAEStreamingDecoder* nextDec = 0;
                bool done = false;
                if (next != -1) {
                    nextDec = OpenTrack_4fe820(self, next, nextUser);
                    if (nextDec && !nextDec->Initialise()) {
                        delete nextDec;
                        nextDec = 0;
                    }
                    if (TCH->GetActiveStreamID() == track) {
                        if (nextDec)
                            TX->Func_4fd7e0(nextDec);
                        TX->Func_4fda20();
                        done = true;
                    }
                } else
                    TX->Func_4fd7e0(0);
                if (!done) {
                    CAEStreamingDecoder* dec = OpenTrack_4fe820(self, track, user);
                    if (dec && dec->Initialise()) {
                        dec->SetCursor(startMs % dec->GetStreamLengthMs());
                        TX->Func_4fd7e0(nextDec);
                        TCH->Func_4fde60(dec, flag, 1);
                        TB(0x15) = 0;
                    } else {
                        if (dec)
                            delete dec;
                        TX->Func_4fd7e0(0);
                        if (nextDec) {
                            TCH->Func_4fde60(nextDec, flag, 1);
                            TB(0x15) = 0;
                        } else
                            TB(0x15) = 1;
                    }
                }
                if (!TB(0x15))
                    CacheStatus_4fe820(self);
                else if (next == -1)
                    TD(0x34) = TD(0x30) = track;
                else
                    TD(0x34) = TD(0x30) = next;
                LeaveCriticalSection((CRITICAL_SECTION*)(self + 0x38));
            }
            TCH->Vfunc1();
            unsigned now = (unsigned)Func_4e44e0();
            if (now - t0 < 5)
                Sleep(t0 - now + 5);
        } else if (wasActive) {
            if (TCH->IsPlaying()) {
                TCH->FadeOutAndStop();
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
bool CClass_e14::Func_4feb60(void* streaming) {
    char* self = (char*)this;
    CAEStreamingChannel* ch = (CAEStreamingChannel*)streaming;
    *(short*)(self + 0x10) = 1;
    TB(0x12) = 0;
    *(short*)(self + 0x15) = 0;
    TD(0x34) = ch->GetActiveStreamID();
    TD(0x28) = ch->Vfunc3();
    TD(0x30) = ch->GetStreamID();
    TD(0x2c) = ch->Vfunc4();
    HANDLE h = CreateThread(0, 0, StreamThread_4fe820, this, CREATE_SUSPENDED, (DWORD*)(self + 4));
    TD(0) = (int)h;
    SetThreadPriority(h, THREAD_PRIORITY_NORMAL);
    InitializeCriticalSection((CRITICAL_SECTION*)(self + 0x38));
    TD(8) = (int)ch;
    void* p = operator new(0x1fa4);
    TD(0xc) = (int)(p ? ((CUnk_4e9ad7*)p)->Func_4eb6e0() : 0);
    ((CUnk_4e9ad7*)TD(0xc))->Func_4eb8f0();
    return TB(0x10) != 0;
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
