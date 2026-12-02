#pragma once
// Class family CAEAudioChannel (RTTI; build/classes.tsv). Slot names describe behaviour seen in
// CAEStreamingChannel/CAEStaticChannel (names inferred); Vfunc<i> where unclear.
// Field offsets from the matched code; sizes checked at the end.
#include <windows.h>
#include "AEStreamingDecoder.h"
#include <mmsystem.h> // WAVEFORMATEX is packed (pshpack1), so it sits unaligned at +0x47
struct IDirectSound8;
struct IDirectSoundBuffer;
class CAEStreamingDecoder;

class CAEAudioChannel { // vtable 0x8a8c18, 0x60 bytes
public:
    CAEAudioChannel(IDirectSound8* ds, short index, int rate, unsigned short bits); // 0x4e1ae0
    virtual ~CAEAudioChannel(); // slot 0: scalar deleting dtor 0x4e1e80
    virtual void Service() = 0;     // slot 1: per-tick update (streaming: state machine + refill)
    virtual bool IsSoundPlaying() = 0;     // slot 2: playing (or about to)
    virtual int  GetPlayTime() = 0; // slot 3: ms
    virtual int  GetLength() = 0;   // slot 4: ms
    virtual void Play(int a0, int a1, float a2) = 0; // slot 5: rewinds, Play(DSBPLAY_LOOPING) (0x4fd740)
    virtual void SynchPlayback() = 0;
    virtual void Stop() = 0;        // slot 7: fade to -100 dB, then IDirectSoundBuffer::Stop
    virtual void SetVolume(float volume); // slot 8, 0x4e1ee0: dB; jumps over 60 dB on a playing buffer are faded
    virtual void Vfunc9(float speed); // 0x4e1fa0 frequency = base * speed; 0 pauses (fade out, Stop), else resumes a paused buffer
    void SetFlags(int flags); // 0x4e2710
    void SetFrequency(unsigned short freq); // 0x4e1cf0
    void SetPosition(struct CVector* pos);  // 0x4e1bb0 IDirectSound3DBuffer::SetPosition (deferred)
    DWORD GetCurrentPosition();             // 0x4e1c10 IDirectSoundBuffer::GetCurrentPosition (play cursor)
    int ConvertFromBytesToMS(int bytes);             // 0x4e1c40 0x4e4540(bytes, rate, channels)
    int ConvertFromMsToBytes(int ms);                // 0x4e1c60 0x4e45a0(ms, rate, channels)
    void SetFrequency_4e1cc0(unsigned short freq);  // 0x4e1cc0 buffer frequency unless already set
    bool SetReverbAndDepth(char type, int level); // 0x4e1d20 the EAX environment
    void SetNotInRoom(bool on);              // 0x4e1dd0 (an EAX property on the buffer)
    bool IsPlaying(); // 0x4e1c00: m_nBufferStatus & DSBSTATUS_PLAYING
    bool RestoreBuffer(); // 0x4e1c80 (true)
    void UpdateStatus(); // 0x4e1e50: GetStatus into m_nBufferStatus, restores a lost buffer

    IDirectSound8*      m_pDirectSound;     // +0x4
    IDirectSoundBuffer* m_pBuffer;          // +0x8
    IUnknown*           field_c;            // +0xc second COM interface, released with the buffer (0x4fd120)
    char                pad_10[0x18];
    int                 m_nFlags;           // +0x28
    char                pad_2c[0x8];
    float               m_fVolume;          // +0x34 dB
    unsigned char       field_38;           // +0x38
    char                pad_39;
    short               m_nChannelId;       // +0x3a ctor arg index
    int                 m_nBufferFrequency; // +0x3c last frequency set on the buffer
    int                 m_nFrequency;       // +0x40
    unsigned char       field_44;           // +0x44
    unsigned char       field_45;           // +0x45 streaming: end of stream seen once
    char                pad_46;
    WAVEFORMATEX        m_format;           // +0x47
    char                pad_59[0x3];
    DWORD               m_nBufferStatus;    // +0x5c IDirectSoundBuffer::GetStatus
};

// CAEStreamingChannel::m_nState (behaviour of Service/Play/Stop; -2 not understood)
enum {
    STREAM_STATE_PLAY_REQUESTED = -1, // Play()
    STREAM_STATE_PLAYING = -3,
    STREAM_STATE_ENDED = -4,          // decoder ran out
    STREAM_STATE_STOPPING = -5,       // Stop()
    STREAM_STATE_STOPPED = -6,
    STREAM_STATE_STARTING = -7,
};

class CAEStreamingChannel : public CAEAudioChannel { // vtable 0x8a90cc, 0x60098 bytes
public:
    CAEStreamingChannel(IDirectSound8* ds, short index); // 0x4fd1c0
    ~CAEStreamingChannel(); // slot 0: scalar deleting dtor 0x4fe310
    void Service(); // 0x4fdff0
    bool IsSoundPlaying(); // 0x4fda70
    int  GetPlayTime(); // 0x4fd3e0
    int  GetLength(); // 0x4fd230
    void Play(int a0, int a1, float a2); // 0x4fd740
    void SynchPlayback(); // 0x4fd220
    void Stop(); // 0x4fdc30
    void Vfunc9(float speed); // 0x4fda90
    bool Initialise(); // 0x4fdd80
    void CreateSilenceBuffer(); // 0x4fd680
    int  GetStreamID(); // 0x4fd440
    int  GetActiveStreamID(); // 0x4fd460
    int  UpdatePlayTime(); // 0x4fd250
    void SetNextStream(CAEStreamingDecoder* next); // 0x4fd7e0: deletes the previous next decoder
    void SetReady(); // 0x4fda20
    void* GetTrackHeader() { return m_pDecoder ? m_pDecoder->GetTrackHeader() : 0; } // 0x4e2740
    void SetBassEQ(char a0, float a1); // 0x4fd960
    void PrepareStream(CAEStreamingDecoder* decoder, unsigned char a1, int a2); // 0x4fde60 (gta-reversed's PrepareStream(decoder, flags, stopCurrent): the same arguments; unpaired in the 1.0 map)
    unsigned FillBuffer(void* buf, unsigned size); // 0x4fd830: from the decoder
    void FadeOutAndStop(); // 0x4fdbe0
    bool Func_4fd500(); // 0x4fd500 (adds the EQ effects)
    void Func_4fd630(); // 0x4fd630 (removes them)
    void Func_4fd4a0(bool stopping); // 0x4fd4a0 fades out and stops (state STOPPING when stopping)

    unsigned char        field_60;          // +0x60 set once the buffer is created
    unsigned char        field_61;          // +0x61 Play() a1 & 1
    unsigned char        field_62;          // +0x62
    unsigned char        field_63;          // +0x63
    unsigned char        field_64;          // +0x64
    unsigned char        field_65;          // +0x65
    unsigned char        m_nPlayingHalf;    // +0x66 half of the DS buffer last seen playing
    unsigned char        m_nFilledHalf;     // +0x67
    void*                m_pBufferData;     // +0x68 = m_aBuffer
    char                 m_aBuffer[0x60000];// +0x6c decoded data for one half of the DS buffer
    CAEStreamingDecoder* m_pDecoder;        // +0x6006c
    CAEStreamingDecoder* m_pNextDecoder;    // +0x60070
    int                  m_nState;          // +0x60074 STREAM_STATE_*
    int                  field_60078;       // +0x60078
    int                  m_nPlayTime;       // +0x6007c ms, as of m_nLastPlayTimeUpdate
    int                  pad_60080;
    int                  m_nStopTicks;      // +0x60084 Service() calls while stopping
    unsigned __int64     m_nLastPlayTimeUpdate; // +0x60088 ms (0x4e44e0)
    IDirectSoundBuffer*  m_pSilenceBuffer;  // +0x60090 looping silence
    float                field_60094;       // +0x60094 1.0 at start
};

class CAEStaticChannel : public CAEAudioChannel { // vtable 0x8a90a0, 0x90 bytes
public:
    CAEStaticChannel(IDirectSound8* ds, short index, bool hw3d, int rate, unsigned short bits); // 0x4fcb00
    ~CAEStaticChannel(); // slot 0: scalar deleting dtor 0x4fd190
    void Service(); // 0x4fcfe0
    bool IsSoundPlaying(); // 0x4fd0c0
    int  GetPlayTime(); // 0x4fd0e0
    int  GetLength(); // 0x4fd110
    void Play(int a0, int a1, float a2); // 0x4fcbd0
    void SynchPlayback(); // 0x4fcf50
    void Stop(); // 0x4fd120
    bool SetAudioBuffer(void* data, unsigned size, short a3, short a4, short loopStart, unsigned short rate); // 0x4fcc40 (new buffer from the sample data; loopStart -1: no loop)

    unsigned char field_60; // +0x60
    char          pad_61;
    unsigned char field_62; // +0x62
    char          pad_63[0x27];
    unsigned char m_bHw3d;  // +0x8a ctor arg
    char          pad_8b[0x5];
};

static_assert(sizeof(CAEAudioChannel) == 0x60, "CAEAudioChannel size");
static_assert(sizeof(CAEStreamingChannel) == 0x60098, "CAEStreamingChannel size");
static_assert(sizeof(CAEStaticChannel) == 0x90, "CAEStaticChannel size");

// Two-byte channel slot used by the sound manager's counted MSVC array.
struct CAEChannelSlot_5d4090 {
    CAEChannelSlot_5d4090();
    ~CAEChannelSlot_5d4090(); // 0x4fae50
    short v;
};
