#pragma once
// Reference CAEPedSpeechSlot; v3.0 speech-slot stores and reset prove this 0x1c layout.
class CAEPedSpeechAudioEntity;
struct CAESound;
struct CAEPedSpeechSlot {
    CAEPedSpeechSlot();                                  // 0x4ee150 empty
    ~CAEPedSpeechSlot();                                 // 0x4ee160 empty
    short GetStatus() { return Status; }                 // 0x4ee1a0
    CAEPedSpeechAudioEntity* GetAudioEntity() { return AudioEntity; } // 0x4ee1c0
    short GetSoundID() { return SoundID; }                           // 0x4ee1f0
    short GetSoundBankID() { return SoundBankID; }                   // 0x4ee210
    int GetStartPlaybackTime() { return StartPlaybackTime; }         // 0x4ee230
    short GetGlobalContext() { return GlobalContext; }               // 0x4ee250
    char GetForceAudible() { return ForceAudible; }                   // 0x4ee280
    unsigned int IsReservedForPedConversation() { return (unsigned char)ReservedForPedConversation; }       // 0x4ee2a0
    unsigned int IsReservedForPlayerConversation() { return (unsigned char)ReservedForPlayerConversation; } // 0x4ee2c0
    void SetStatus(short value);                         // 0x4ee1b0
    void SetAudioEntity(CAEPedSpeechAudioEntity* value); // 0x4ee1d0
    void SetSound(CAESound* value);                      // 0x4ee1e0
    void SetSoundID(short value);                        // 0x4ee200
    void SetSoundBankID(short value);                    // 0x4ee220
    void SetStartPlaybackTime(int value);                // 0x4ee240
    void SetGlobalContext(short value);                  // 0x4ee260
    void SetPedAudioType(short value);                   // 0x4ee270
    void SetForceAudible(char value);                    // 0x4ee290
    void SetReservedForPedConversation(char value);      // 0x4ee2b0
    void SetReservedForPlayerConversation(char value);   // 0x4ee2d0
    void Reset();                                        // 0x4ee170
    short Status;                                        // +0x0
    char pad_2[2];
    CAEPedSpeechAudioEntity* AudioEntity; // +0x4
    CAESound* Sound;                      // +0x8
    short SoundID;                        // +0xc
    short SoundBankID;                    // +0xe
    int StartPlaybackTime;                // +0x10
    short GlobalContext;                  // +0x14
    short PedAudioType;                   // +0x16
    char ForceAudible;                    // +0x18
    char ReservedForPedConversation;      // +0x19
    char ReservedForPlayerConversation;   // +0x1a
    char pad_1b;
};
typedef char CAEPedSpeechSlot_size_check[sizeof(CAEPedSpeechSlot) == 0x1c || sizeof(void*) != 4 ? 1 : -1];

extern CAEPedSpeechSlot gSpeechSlots[6]; // 0xbf1258
