#pragma once
#include "AEStreamThread.h"
#include <dsound.h>
#ifdef PlaySound
#undef PlaySound // WinMM macro conflicts with the hardware method
#endif
class CAEAudioChannel;
class CAEStreamingChannel;
class CAEMP3TrackLoader;
class CAEMP3BankLoader;
struct CVector;
class CAEAudioHardware { // the sound hardware object 0xbd6f60 (gta-reversed name; size 0x1014 as theirs)
public:
    unsigned char EaxSupportLevel();                                                                  // 0x4e1ad0
    CAEAudioHardware();                                                                               // 0x4e27a0
    void EnableEffectsLoading();                                                                      // 0x4e32b0
    void DisableEffectsLoading();                                                                     // 0x4e32c0
    float GetEffectsMasterScalingFactor();                                                            // 0x4e3ad0
    float GetMusicMasterScalingFactor();                                                              // 0x4e3ae0
    float GetEffectsFaderScalingFactor();                                                             // 0x4e3af0
    short GetNumAvailableChannels();                                                                  // 0x4e2bf0
    void StartTrackPlayback();                                                                        // 0x4e33b0
    void GetVirtualChannelSoundLengths(void* out);                                                    // 0x4e3300 copies 0x96 dwords from +0xb38
    void GetVirtualChannelSoundLoopStartTimes(void* out);                                             // 0x4e3320 copies 0x96 dwords from +0x8e0
    void PlayTrack(int track, int next, int startMs, char flag, bool user, bool nextUser);            // 0x4e3380 (gta-reversed name; passes on to the stream thread)
    void StopTrack();                                                                                 // 0x4e33c0
    int GetTrackPlayTime();                                                                           // 0x4e33e0
    int GetTrackLengthMs();                                                                           // 0x4e33f0
    int GetActiveTrackID();                                                                           // 0x4e3400
    int GetPlayingTrackID();                                                                          // 0x4e3410
    void SetMusicMasterScalingFactor(float a0);                                                       // 0x4e3a90
    void SetEffectsMasterScalingFactor(float a0);                                                     // 0x4e3aa0
    void SetMusicFaderScalingFactor(float a0);                                                        // 0x4e3ab0
    void SetEffectsFaderScalingFactor(float a0);                                                      // 0x4e3ac0
    void SetNonStreamFaderScalingFactor(float a0);                                                    // 0x4e3b00
    void SetStreamFaderScalingFactor(float a0);                                                       // 0x4e3b10
    bool IsSoundBankLoaded(unsigned short bank, short slot);                                          // 0x4e2cd0 is the bank loaded in the slot (0x4eaed0, its types)
    bool GetSoundBankLoadingStatus(int a0, int a1);                                                   // 0x4e2ce0
    float GetSoundHeadroom(int a0, int a1);                                                           // 0x4e32a0 the bank sample's loop/volume value (0x4eae90)
    bool IsSoundLoaded(int a0, int a1, int a2);                                                       // 0x4e3360 (0x4eb080: is the sound loaded)
    bool GetSoundLoadingStatus(int a0, int a1, int a2);                                               // 0x4e3370
    char IsStreamingFromDVD();                                                                        // 0x4e3b20
    bool CheckDVD();                                                                                  // 0x4e3b40
    unsigned char GetDVDDriveLetter();                                                                // 0x4e3b30
    void RescaleChannelVolumes();                                                                     // 0x4e2da0
    void ResumeAllSounds();                                                                           // 0x4e3ba0
    void LoadSoundBank(unsigned short bank, short slot);                                              // 0x4e2cb0 (0x4eb3c0, its types)
    void LoadSound(int a0, int a1, int a2);                                                           // 0x4e3340
    void RequestVirtualChannelSoundInfo(unsigned short a0, short a1, short a2);                       // 0x4e32d0
    bool InitDirectSoundListener(int channels, int rate, int bits);                                   // 0x4e3bb0
    bool Initialise();                                                                                // 0x4e3f40
    void Query3DSoundEffects();                                                                       // 0x4e2860
    void GetChannelPlayTimes(short bank, short* out);                                                 // 0x4e2c00 play times of the bank's channels
    void SetChannelVolume(short bank, unsigned short i, float v, int a3);                             // 0x4e2c50 (a3 unused)
    void StopSound(short bank, unsigned short i);                                                     // 0x4e2cf0 stops the channel
    void SetChannelPosition(short bank, unsigned short i, struct CVector* pos, int a3);               // 0x4e2d30 (a3 unused)
    void SetChannelFrequencyScalingFactor(short bank, unsigned short i, float v);                     // 0x4e2d70
    void PlaySound(short bank, unsigned short i, int a2, int a3, short a4, unsigned flags, float a6); // 0x4e2a90
    void UpdateReverbEnvironment();                                                                   // 0x4e3210 environment onto the channels
    void SetBassSetting(char mode, float gain);                                                       // 0x4e3990
    void DisableBassEq();                                                                             // 0x4e39c0
    void SetChannelFlags(short bank, unsigned short i, short v);                                      // 0x4e3a60
    void PauseAllSounds();                                                                            // 0x4e3b50
    void Terminate();                                                                                 // 0x4e3d50
    void Service();                                                                                   // 0x4e3e40 per-frame service
    char IsUserTrack();                                                                               // 0x4e3420
    void GetBeatInfo(int* out);                                                                       // 0x4e3430 the beat info (0x2b dwords from +0xf64)
    void EnableBassEq();                                                                              // 0x4e3a10
    int AllocateChannels(unsigned short n);                                                           // 0x5d40a0: allocate n channels  (from unit_5d4090.cpp)
    char m_bInitialised;                                                                              // +0x0000
    char m_bDisableEffectsLoading;                                                                    // +0x0001
    char m_bPrevSecondarySlowFadeout;                                                                 // +0x0002
    char m_bPrevGlobalSlowFadeout;                                                                    // +0x0003
    unsigned char m_bHardwareMixAvailable;                                                            // +0x0004
    char m_nReverbEnvironment;                                                                        // +0x0005
    short m_aChannelFlags[64];                                                                        // +0x0006
    short pad_86;                                                                                     // +0x0086
    int m_nReverbDepth;                                                                               // +0x0088
    short m_nNumAvailableChannels;                                                                    // +0x008c
    unsigned short m_nNumChannels;                                                                    // +0x008e
    unsigned short m_aNumChannelsInSlot[64];                                                          // +0x0090
    float m_aChannelVolumes[64];                                                                      // +0x0110
    float m_aChannelGains[64];                                                                        // +0x0210
    float m_aChannelFrequencyScalingFactors[64];                                                      // +0x0310
    float m_fMusicMasterScalingFactor;                                                                // +0x0410
    float m_fEffectsMasterScalingFactor;                                                              // +0x0414
    float m_fMusicFaderScalingFactor;                                                                 // +0x0418
    float m_fEffectsFaderScalingFactor;                                                               // +0x041c
    float m_fNonStreamFaderScalingFactor;                                                             // +0x0420
    float m_fStreamFaderScalingFactor;                                                                // +0x0424
    float m_fPrevMaxSecondaryVolume;                                                                  // +0x0428
    float m_fPrevMaxGlobalVolume;                                                                     // +0x042c
    short m_aVirtualChannelBankSlots[300];                                                            // +0x0430
    short m_aVirtualChannelSoundIds[300];                                                             // +0x0688
    short m_aVirtualChannelLoopTimes[300];                                                            // +0x08e0
    short m_aVirtualChannelSoundLengths[300];                                                         // +0x0b38
    int m_nBassSetting;                                                                               // +0x0d90
    float m_fBassGain;                                                                                // +0x0d94
    CAEMP3BankLoader* m_pMP3BankLoader;                                                               // +0x0d98
    CAEMP3TrackLoader* m_pMP3TrackLoader;                                                             // +0x0d9c
    IDirectSound8* m_pDirectSound;                                                                    // +0x0da0
    DWORD m_nSpeakerConfig;                                                                           // +0x0da4
    unsigned char m_n3dEffectsQueryResult;                                                            // +0x0da8: 0 untested, 1 EAX, 2 unavailable
    char pad_da9[3];
    DSCAPS m_dsCaps;                          // +0x0dac
    IDirectSound3DListener* m_pListener;      // +0x0e0c
    CAEStreamingChannel* m_pStreamingChannel; // +0x0e10
    CAEStreamThread m_streamThread;           // +0x0e14
    CAEAudioChannel* m_aChannels[64];         // +0x0e64
    int m_aBeats[20][2];                      // +0x0f64: relative time, type
    int m_bBeatInfoPresent;                   // +0x1004
    int m_nCurrentBeatType;                   // +0x1008
    int m_nNextBeatIndex;                     // +0x100c
    char m_nPlayingTrackFlags;                // +0x1010
    char m_bStartTrackPlayback;               // +0x1011
};
typedef char CAEAudioHardware_size_check[sizeof(CAEAudioHardware) == 0x1014 || sizeof(void*) != 4 ? 1 : -1];
extern CAEAudioHardware AEAudioHardware; // 0xbd6f60
