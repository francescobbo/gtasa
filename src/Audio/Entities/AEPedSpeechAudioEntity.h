#pragma once
#include "AESound.h"
#include "AEAudioEntity.h"

class CPed;

class CAEPedSpeechAudioEntity : public CAEAudioEntity { // vtable 0x8a8fa0
public:
    char IsPedSpeechDisabled() { return m_IsSpeechDisabled; } // 0x4ee2f0: returned flag proves the name
    char IsPedSpeechForScriptsDisabled() { return m_IsSpeechForScriptsDisabled; } // 0x4ee300
    char GetPedTalking();                             // 0x4eede0
    void EnablePedSpeech();                           // 0x4eee00
    void EnablePedSpeechForScriptSpeech();            // 0x4eee20
    void StopCurrentSpeech();                         // 0x4eee40
    bool IsGlobalContextPain(short context);          // 0x4ef570
    void StopCurrentSpeechAndClearSlot();             // 0x4efe20
    void DisablePedSpeech(short stop);                // 0x4f06f0
    void DisablePedSpeechForScriptSpeech(short stop); // 0x4f0720

    CAEPedSpeechAudioEntity();                                                      // 0x4efed0 (no sounds, voice slots -1)
    ~CAEPedSpeechAudioEntity() {}                                                   // inline; out-of-line copy 0x4ee2e0 (AEPedAudioEntity.cpp) for the unwind funclets
    void Initialise(CPed* ped);                                                     // 0x4f1af0
    static void Service();                                                          // 0x4ee550
    static void Reset();                                                            // 0x4ee5f0
    short AddSayEvent(int a0, short a1, int a2, float a3, char a4, char a5, char a6); // 0x4f1760 (-1: nothing said)
    // audio4S: the voice and sound checks (fields by offset: +0x90 initialised, +0x92 voice type, +0x94 voice)
    bool Func_4ef030(int modelKey);                                         // 0x4ef030 voice type / voice from the model name's hash
    bool IsGlobalContextImportantForStreaming(short s);                     // 0x4ef3d0
    bool Func_4ef4c0(short s);                                              // 0x4ef4c0
    bool CanPedSayGlobalContext(short s);                                   // 0x4f0750 the voice has sound s
    bool CanPedHoldConversation();                                          // 0x4f1c60 the voice has sound 0xa9
    unsigned GetNextPlayTime(short s);                                      // 0x4ef8f0
    short CanWePlayGlobalSpeechContext(short s);                            // 0x4f0fb0 (the speech slot)
    short GetSoundAndBankIDs(short s, short* phrase);                       // 0x4f0950 (the sound, < 0 none; *phrase: its phrase)
    void SetNextPlayTime(short s);                                          // 0x4ef940
    float GetSpeechContextVolumeOffset(short s);                            // 0x4efa00
    void LoadAndPlaySpeech(int delay);                                      // 0x4ef710
    bool GetSexFromModel(int model);                                            // 0x4ef0c0 +0x96 from the ped model (voice type 5 keeps it) (gta-reversed, by behaviour)
    bool GetSoundAndBankIDsForScriptedSpeech(int id);                       // 0x4ef2c0 bank / sound (+0xa6 / +0xa4) of a mission audio id
    bool Func_4ef3b0(short s);                                              // 0x4ef3b0 s is one of the 0x13 per-entity sounds (0x154..0x166)
    short GetNextMoodToUse(short mood);                                     // 0x4ef5c0 the next mood to try (0x4f0950)
    short GetVoiceForMood(short mood);                                      // 0x4ef620 a random column of the mood
    short GetRepeatTime(short s);                                             // 0x4ef6b0 the sound's repeat delay (0x936c38 table) (gta-reversed, by behaviour)
    int GetNumSlotsPlayingContext(short s);                                               // 0x4ef8c0 busy speech slots saying s (gta-reversed, by behaviour)
    bool GetVoiceAndTypeFromModel(int model);                                            // 0x4f08f0 voice type (+0x92) / voice (+0x94) from the ped model (gta-reversed, by behaviour)
    virtual void UpdateParameters(CAESound* a0, short a1);                  // 0x4ee340
    virtual void AddScriptSayEvent(int a0, int a1, int a2, int a3, int a4); // 0x4eff40
    virtual void Terminate();                                               // 0x4f0680
    virtual void PlayLoadedSound();                                         // 0x4f0d20
    virtual short GetAllocatedVoice();                                      // 0x4eefe0
    virtual bool WillPedChatAboutTopic(int a0);                             // 0x4f0820
    virtual short GetPedType();                                             // 0x4eeff0
    virtual bool IsPedFemaleForAudio();                                     // 0x4ef010
    // fields +0x7c..+0xb3: names from gta-reversed (CAEPedSpeechAudioEntity), paired by offset and by use
    // (ctor 0x4efed0: -1 at +0xa4/+0xa6/+0xa8/+0xb0, -100.0f at +0xac); types are what the matched code stores
    CAESound* m_Sounds[5]; // +0x7c not used by the code (gta-reversed)
    char m_IsInitialized;  // +0x90 (bool in gta-reversed)
    short m_PedAudioType;              // +0x92 voice type, 0..5 (the engine's ped audio type)
    short m_VoiceID;                   // +0x94 voice within the type
    short m_IsFemale;                  // +0x96 (read as a byte by IsPedFemaleForAudio)
    char m_IsPlayingSpeech;            // +0x98 (bool in gta-reversed; the ctor clears +0x98/+0x99 with one word store)
    char m_IsSpeechDisabled;           // +0x99
    char m_IsSpeechForScriptsDisabled; // +0x9a
    char m_IsFrontend;                 // +0x9b played directly as a 2D sound
    char m_IsForcedAudible;            // +0x9c copied to the slot's ForceAudible
    CAESound* m_pSound; // +0xa0 the speech sound (object pointer: calls; m_Sound in gta-reversed); name: Android CAEPedSpeechAudioEntity::m_pSound
    short m_SoundID;    // +0xa4 sound of the playing speech, -1 none
    short m_BankID;     // +0xa6 its sound bank
    short m_speechSlot; // +0xa8 index into the speech slots at 0xbf1258 (0x1c bytes each; name from behaviour)
    float m_EventVolume; // +0xac -100.0f when idle
    short m_LastGCtx;    // +0xb0 last global speech context, -1 none
    int m_ContextNextPlayTimes[19]; // +0xb4, contexts 0x154..0x166
public:
    static bool RequestPedConversation(CPed *a, CPed *b); // 0x4f00a0 the two start a conversation
};

// Other units call this speech-context helper.
void SetCJMood(short mood, int time, short a, short b, short c); // 0x4eed60
bool RequestPlayerConversation(CPed* ped); // 0x4ee730
void ReleasePlayerConversation(); // 0x4ee7d0
typedef char CAEPedSpeechAudioEntity_size_check[sizeof(CAEPedSpeechAudioEntity) == 0x100 || sizeof(void*) != 4 ? 1 : -1];

// declared for the units that call them (tools/declhome.py --move)
void DisableAllPedSpeech();                                                    // 0x4eed40
void EnableAllPedSpeech();                     // 0x4eed50
int FindVoice_4eeb80(const char* name, short type);  // 0x4eeb80
