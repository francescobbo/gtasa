#pragma once
// Volume fades on DirectSound buffers, serviced by a thread (0x4faab0). Single global at 0xbd7f78.
// No RTTI: class name follows gta-reversed; thread/fade behaviour and layout agree.
#include <windows.h>
struct IDirectSoundBuffer;

struct tVolumeFade {            // 0x20 bytes
    IDirectSoundBuffer* buffer; // +0x0 AddRef'd while the fade runs
    float start;                // +0x4 dB
    float target;               // +0x8
    float delta;                // +0xc
    float current;              // +0x10
    unsigned char stopAtEnd;    // +0x14
    char pad_15;
    unsigned short duration; // +0x16 ms
    int state;               // +0x18: 0 free, 1 running, 2 cancelled
    unsigned startTime;      // +0x1c
};

class CAESmoothFadeThread {
public:
    void SetNumAvailableBuffers(int count);                               // 0x4e2790
    CAESmoothFadeThread();                                                // 0x4fa580
    ~CAESmoothFadeThread();                                               // 0x4fa5b0 (empty)
    bool Initialise();                                                    // 0x4faca0: creates the thread suspended
    void Start();                                                         // 0x4fa5e0: ResumeThread
    void Shutdown();                                                      // 0x4fa600: lets the thread loop end
    DWORD WaitForThread();                                                // 0x4fa610
    bool Fade(IDirectSoundBuffer* buffer, float volume, int fadeTimeMs, int stopAtEnd); // 0x4fa620: false = no fade started
    void SetVolume(IDirectSoundBuffer* buffer, float volume);                           // 0x4fa860: dB, now; cancels a fade
    void CancelBufferFades(IDirectSoundBuffer* buffer);                                 // 0x4fa800 (drops the buffer's fades)
    void Service();                                                       // 0x4fa900 one step of the fade thread's loop

    HANDLE m_hThread;                     // +0x0
    DWORD m_nThreadId;                    // +0x4
    tVolumeFade m_aFades[64];             // +0x8
    unsigned char m_bInitialised;         // +0x808
    unsigned char m_bRunning;             // +0x809 thread loop condition
    unsigned char m_nRequestCountLow;     // +0x80a request count, low byte (byte stores retained for matching)
    unsigned char m_nRequestCountHigh;    // +0x80b request count, high byte
    short m_nLastRequest;                 // +0x80c
    unsigned m_nTime;                     // +0x810 ms, the thread's current tick
    unsigned char m_bSmoothFadesDisabled; // +0x814 set: SetVolume doesn't look for fades
    int m_nNumAvailableBuffers;           // +0x818
};
static_assert(sizeof(tVolumeFade) == 0x20 || sizeof(void*) != 4, "tVolumeFade size");
static_assert(sizeof(CAESmoothFadeThread) == 0x81c || sizeof(void*) != 4, "CAESmoothFadeThread size");

extern CAESmoothFadeThread gVolumeFader; // 0xbd7f78
extern int gNumSoundChannelsUsed;        // 0xbd6f58: buffers held by fades
