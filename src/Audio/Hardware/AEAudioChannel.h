#pragma once
// CAEAudioChannel family (RTTI; build/classes.tsv). Names follow gta-reversed and SDK usage.
// Steam has ten virtual slots, including virtual SetVolume at slot 8.
// Field offsets from the matched code; sizes checked at the end.
#include <windows.h>
#include "AEStreamingDecoder.h"
#include <mmsystem.h> // WAVEFORMATEX is packed (pshpack1), so it sits unaligned at +0x47
struct IDirectSound8;
struct IDirectSoundBuffer;
struct IDirectSound3DBuffer;
class CAEStreamingDecoder;

class CAEAudioChannel { // vtable 0x8a8c18, 0x60 bytes
public:
    CAEAudioChannel(IDirectSound8* ds, short index, int rate, unsigned short bits); // 0x4e1ae0
    virtual ~CAEAudioChannel();                                                     // slot 0: scalar deleting dtor 0x4e1e80
    virtual void Service() = 0;                                                     // slot 1: per-tick update (streaming: state machine + refill)
    virtual bool IsSoundPlaying() = 0;                                              // slot 2: playing (or about to)
    virtual int GetPlayTime() = 0;                                                  // slot 3: ms
    virtual int GetLength() = 0;                                                    // slot 4: ms
    virtual void Play(int startOffsetMs, int flags, float frequencyFactor) = 0;     // slot 5
    virtual void SynchPlayback() = 0;
    virtual void Stop() = 0;                             // slot 7: fade to -100 dB, then IDirectSoundBuffer::Stop
    virtual void SetVolume(float volume);                // slot 8, 0x4e1ee0: dB; jumps over 60 dB on a playing buffer are faded
    virtual void SetFrequencyScalingFactor(float speed); // 0x4e1fa0 frequency = base * speed; 0 pauses (fade out, Stop), else resumes a paused buffer
    void SetFlags(int flags);                            // 0x4e2710
    void SetOriginalFrequency(unsigned short freq);      // 0x4e1cf0
    float GetVolume();                                   // 0x4e1bf0
    void SetPosition(struct CVector* pos);               // 0x4e1bb0 IDirectSound3DBuffer::SetPosition (deferred)
    DWORD GetCurrentPosition();                          // 0x4e1c10 IDirectSoundBuffer::GetCurrentPosition (play cursor)
    int ConvertFromBytesToMS(int bytes);                 // 0x4e1c40 0x4e4540(bytes, rate, channels)
    int ConvertFromMsToBytes(int ms);                    // 0x4e1c60 0x4e45a0(ms, rate, channels)
    void SetFrequency(unsigned short freq);              // 0x4e1cc0 buffer frequency unless already set
    bool SetReverbAndDepth(char type, int level);        // 0x4e1d20 the EAX environment
    void SetNotInRoom(bool on);                          // 0x4e1dd0 (an EAX property on the buffer)
    bool IsPlaying();                                    // 0x4e1c00: m_nBufferStatus & DSBSTATUS_PLAYING
    bool RestoreBuffer();                                // 0x4e1c80 (true)
    void UpdateStatus();                                 // 0x4e1e50: GetStatus into m_nBufferStatus, restores a lost buffer

    IDirectSound8* m_pDirectSound;                // +0x4
    IDirectSoundBuffer* m_pBuffer;                // +0x8
    IDirectSound3DBuffer* m_pDirectSound3DBuffer; // +0xc owned reference acquired by QueryInterface
    char pad_10[0x14];
    unsigned m_nTotalBufferSize; // +0x24 allocated playback buffer bytes
    int m_nFlags;                // +0x28
    unsigned m_nLengthInBytes;   // +0x2c source sample bytes
    char pad_30[4];
    float m_fVolume;         // +0x34 dB
    unsigned char m_bPaused; // +0x38
    char pad_39;
    short m_nChannelId;          // +0x3a ctor arg index
    int m_nFrequency;            // +0x3c last frequency set on the buffer
    int m_nOriginalFrequency;    // +0x40
    unsigned char m_bLooped;     // +0x44
    unsigned char m_bShouldStop; // +0x45 streaming: end of stream seen once
    char pad_46;
    WAVEFORMATEX m_format; // +0x47
    char pad_59[0x3];
    DWORD m_nBufferStatus; // +0x5c IDirectSoundBuffer::GetStatus
};

// Streaming states from Play/Stop/Service. READY names the prepared, not-yet-playing state.
enum {
    STREAM_STATE_READY = -2,          // inferred: buffer prepared, awaiting Play
    STREAM_STATE_PLAY_REQUESTED = -1, // Play()
    STREAM_STATE_PLAYING = -3,
    STREAM_STATE_ENDED = -4,    // decoder ran out
    STREAM_STATE_STOPPING = -5, // Stop()
    STREAM_STATE_STOPPED = -6,
    STREAM_STATE_PAUSED = -7,
};

enum { STREAM_BUFFER_HALF_SIZE = 0x60000,
       STREAM_BUFFER_SIZE = 0xc0000 };

class CAEStreamingChannel : public CAEAudioChannel { // vtable 0x8a90cc, 0x60098 bytes
public:
    CAEStreamingChannel(IDirectSound8* ds, short index);                                        // 0x4fd1c0
    ~CAEStreamingChannel();                                                                     // slot 0: scalar deleting dtor 0x4fe310
    void Service();                                                                             // 0x4fdff0
    bool IsSoundPlaying();                                                                      // 0x4fda70
    int GetPlayTime();                                                                          // 0x4fd3e0
    int GetLength();                                                                            // 0x4fd230
    void Play(int startOffsetMs, int flags, float frequencyFactor);                             // 0x4fd740
    void SynchPlayback();                                                                       // 0x4fd220
    void Stop();                                                                                // 0x4fdc30
    void SetFrequencyScalingFactor(float speed);                                                // 0x4fda90
    bool Initialise();                                                                          // 0x4fdd80
    void InitialiseSilence();                                                                   // 0x4fd680
    int GetActiveTrackID();                                                                     // 0x4fd440
    int GetPlayingTrackID();                                                                    // 0x4fd460
    int UpdatePlayTime();                                                                       // 0x4fd250
    int SetNextStream(CAEStreamingDecoder* next);                                               // 0x4fd7e0: deletes the previous next decoder
    void SetReady();                                                                            // 0x4fda20
    void* GetTrackHeader() { return m_pDecoder ? m_pDecoder->GetTrackHeader() : 0; }            // 0x4e2740
    void SetBassEQ(char mode, float gain);                                                      // 0x4fd960
    int PrepareStream(CAEStreamingDecoder* decoder, unsigned char trackFlags, int stopCurrent); // 0x4fde60 (gta-reversed's PrepareStream(decoder, flags, stopCurrent): the same arguments; unpaired in the 1.0 map)
    unsigned FillBuffer(void* buf, unsigned size);                                              // 0x4fd830: from the decoder
    void Pause();                                                                               // 0x4fdbe0
    bool AddFX();                                                                               // 0x4fd500 (adds the EQ effects)
    void RemoveFX();                                                                            // 0x4fd630 (removes them)
    void StopAndReset(bool stopping);                                                           // 0x4fd4a0 fades out and stops (state STOPPING when stopping)

    unsigned char m_bInitialised;            // +0x60 set once the buffer is created
    unsigned char m_bLoopTrack;              // +0x61 loop-track flag
    unsigned char m_bNeedSwitch;             // +0x62 decoder switch pending
    unsigned char m_bSilenced;               // +0x63 padding silence before decoder switch
    unsigned char m_bNeedToFinish;           // +0x64 initial fill reached end of stream
    unsigned char m_bEQEnabled;              // +0x65 parametric EQ installed
    unsigned char m_nPlayingHalf;            // +0x66 half of the DS buffer last seen playing
    unsigned char m_nFilledHalf;             // +0x67
    void* m_pDecodedBuffer;                  // +0x68 = m_aBuffer
    char m_aBuffer[STREAM_BUFFER_HALF_SIZE]; // +0x6c decoded data for one half of the DS buffer
    CAEStreamingDecoder* m_pDecoder;         // +0x6006c
    CAEStreamingDecoder* m_pNextDecoder;     // +0x60070
    int m_nState;                            // +0x60074 STREAM_STATE_*
    int m_nDecoderPlayTimeMs;                // +0x60078 decoder position after last fill (ms)
    int m_nPlayTime;                         // +0x6007c ms, as of m_nLastPlayTimeUpdate
    int pad_60080;
    int m_nStopTicks;                       // +0x60084 Service() calls while stopping
    unsigned __int64 m_nLastPlayTimeUpdate; // +0x60088 ms (0x4e44e0)
    IDirectSoundBuffer* m_pSilenceBuffer;   // +0x60090 looping silence
    float m_fEQScaleFactor;                 // +0x60094 EQ scale, initialised to 1.0
};

class CAEStaticChannel : public CAEAudioChannel { // vtable 0x8a90a0, 0x90 bytes
public:
    CAEStaticChannel(IDirectSound8* ds, short index, bool hw3d, int rate, unsigned short bits);                                   // 0x4fcb00
    ~CAEStaticChannel();                                                                                                          // slot 0: scalar deleting dtor 0x4fd190
    void Service();                                                                                                               // 0x4fcfe0
    bool IsSoundPlaying();                                                                                                        // 0x4fd0c0
    int GetPlayTime();                                                                                                            // 0x4fd0e0
    int GetLength();                                                                                                              // 0x4fd110
    void Play(int startOffsetMs, int flags, float frequencyFactor);                                                               // 0x4fcbd0
    void SynchPlayback();                                                                                                         // 0x4fcf50
    void Stop();                                                                                                                  // 0x4fd120
    bool SetAudioBuffer(void* data, unsigned size, short soundId, short bankSlotId, short loopOffset, unsigned short sampleRate); // 0x4fcc40 (new buffer from the sample data; loopStart -1: no loop)

    unsigned char m_bOverwriteIntroWhenWrapped; // +0x60 replace intro with loop data after first pass
    unsigned char m_bNeedFade;                  // +0x61 playback begins at an offset
    unsigned char m_bShouldPlay;                // +0x62 pending SynchPlayback
    char pad_63;
    unsigned m_nLoopStartOffset;          // +0x64 bytes, 0 for no intro
    unsigned m_nLoopEndOffset;            // +0x68 bytes
    unsigned m_nTotalLoops;               // +0x6c loop copies in playback buffer
    unsigned m_nSyncTime;                 // +0x70 game time at Play
    unsigned m_nIntroLengthMs;            // +0x74 time before intro can be overwritten
    unsigned m_nIntroOverwriteOffset;     // +0x78
    unsigned m_nLoopLengthBytes;          // +0x7c
    unsigned short m_nNumLoopsCoverIntro; // +0x80
    char pad_82[2];
    void* m_pSampleData;                   // +0x84 bank-owned source PCM
    unsigned short m_nSoundId;             // +0x88
    unsigned char m_bHardwareMixAvailable; // +0x8a
    char pad_8b;
    unsigned short m_nBankSlotId; // +0x8c
    char pad_8e[2];
};

static_assert(sizeof(CAEAudioChannel) == 0x60 || sizeof(void*) != 4, "CAEAudioChannel size");
static_assert(sizeof(CAEStreamingChannel) == 0x60098 || sizeof(void*) != 4, "CAEStreamingChannel size");
static_assert(sizeof(CAEStaticChannel) == 0x90 || sizeof(void*) != 4, "CAEStaticChannel size");

// Two-byte channel-to-sound mapping used by the sound manager's counted array.
struct CAESoundChannelSlot {
    CAESoundChannelSlot();
    ~CAESoundChannelSlot(); // 0x4fae50
    short m_nSoundIndex;    // channel -> sound-manager entry
};

static_assert(sizeof(CAESoundChannelSlot) == 2, "CAESoundChannelSlot size");
