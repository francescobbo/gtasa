#include <stddef.h>
#include "AEPedSpeechAudioEntity.h"
#include "AEPedlessSpeechAudioEntity.h"
#include "AEAudioUtility.h"
#include "DataGlobals.h"
#include "AEAudioPlatform.h"
#include "AEPedSpeechState.h"
#include "AEAudioGameState.h"
#include "AEAudioData.h"
#include "Camera.h"
#include "AEAudioHardware.h"
#include "AEPedSpeechSlot.h"
#include "AESoundManager.h"
#include "AudioEngine.h"
#include "AEVehicleAudioState.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include <string.h>
#include "Matrix.h"
#include "TaskManager.h"
#include "Task.h"
#include "Ped.h"
#include "Clothes.h"
#include "AESound.h"
#include "PedIntelligence.h"
#include "Weapon.h"
#include "BaseModelInfo.h"
#include "PedGroup.h"
#include "PedModelInfo.h"
#include "Wanted.h"
#include "Timer.h"
#include "Common.h"
#include "SpecialPedVoice.h"
#include "AEPedSpeechAudioEntityData.inc"
#include "GameLogic.h"
#include "Hash.h"
#include "Stats.h"

// Names inferred from UpdateJetPack: sound 0 uses |sin(angle)|; sound 1 stays fixed.
// Start/end are not numeric min/max: sound 0's end value is lower than its start.
float gJetPackSound1SpeedStart = 0.56f;       // 0x91e7c8
float gJetPackSound1SpeedEnd = 0.56f;         // 0x91e7cc
float gJetPackSound0SpeedStart = 1.0f;        // 0x91e7d8
float gJetPackSound0SpeedEnd = 0.93f;         // 0x91e7dc
// Names inferred from the wind-rush updater at 0x4edce0; these scale playback speed.
float gWindRushVehicleSpeedMin = 0.8f;       // 0x91e828
float gWindRushVehicleSpeedMax = 1.2f;       // 0x91e82c
float gWindRushOnFootSpeedMin = 0.8f;        // 0x91e838
float gWindRushOnFootSpeedMax = 1.6f;        // 0x91e83c
// Only startup end-minus-start calculations reference these pairs; their intended sounds are unknown.
float gUnusedPedAudioRange1Start = 0.8f;     // 0x91e84c
float gUnusedPedAudioRange1End = 1.2f;       // 0x91e850
float gUnusedPedAudioRange2Start = 1.0f;     // 0x91e85c
float gUnusedPedAudioRange2End = 1.6f;       // 0x91e860
// Threshold after normalizing the ped's movement speed by 0.7 (0x4edce0).
float gWindRushOnFootSpeedThreshold = 0.5f;  // 0x91e86c
// Unidentified repeated per-unit initializer inputs, each multiplied by 10.0 at startup.
float gGameAccelerationConst_AEPedSpeechAudioEntity1 = 0.0004f;       // 0x91e884
// Names inferred from speech playback: player volume boost, frontend/forced volume, and roll-off.
float gPlayerSpeechVolumeBoost = 3.0f;      // 0x9382b8
float gSpeechDefaultVolume = 3.0f;          // 0x9382bc
float gSpeechRollOffWithRadioDriver = 3.0f; // 0x9382c0
float gSpeechRollOffWithoutRadioDriver = 2.0f; // 0x9382c4
float gPedlessSpeechRollOffFactor = 3.5f;    // 0x938304
float gPedlessSpeechVolume = 12.0f;         // 0x938308
float gGameAccelerationConst_AEPedSpeechAudioEntity2 = 0.0004f;       // 0x938318

// ---- merged from the exe bring-up (build/exe/pending) ----

// 0x4ee2e0 target: ??1CAEPedSpeechAudioEntity@@QAE@XZ

// Slot getter copies; return widths follow the native AX/AL/EAX writes.
// 0x4ee1c0 target: ?GetAudioEntity@CAEPedSpeechSlot@@QAEPAVCAEPedSpeechAudioEntity@@XZ
// 0x4ee1f0 target: ?GetSoundID@CAEPedSpeechSlot@@QAEFXZ
// 0x4ee210 target: ?GetSoundBankID@CAEPedSpeechSlot@@QAEFXZ
// 0x4ee230 target: ?GetStartPlaybackTime@CAEPedSpeechSlot@@QAEHXZ
// 0x4ee250 target: ?GetGlobalContext@CAEPedSpeechSlot@@QAEFXZ
// 0x4ee280 target: ?GetForceAudible@CAEPedSpeechSlot@@QAEDXZ
// 0x4ee2a0 target: ?IsReservedForPedConversation@CAEPedSpeechSlot@@QAEIXZ
// 0x4ee2c0 target: ?IsReservedForPlayerConversation@CAEPedSpeechSlot@@QAEIXZ

// Getter copies emitted beside the speech destructor; names follow the returned flags.
// 0x4ee2f0 target: ?IsPedSpeechDisabled@CAEPedSpeechAudioEntity@@QAEDXZ
// 0x4ee300 target: ?IsPedSpeechForScriptsDisabled@CAEPedSpeechAudioEntity@@QAEDXZ
// 0x4ee310 target: ?GetAudioPedType@CPedModelInfo@@QAEFXZ
// 0x4ee320 target: ?GetNextVoice@CPedModelInfo@@QAEFXZ

SpecialPedVoice gSpeechModelVoices_936b28[0x2d] = {
    {5, 4, 1, 0},         {5, 4, 1, 0},  {5, 4, 1, 0},         {8, 4, 1, 0},         {8, 4, 1, 0},
    {8, 4, 1, 0},         {6, 4, 1, 0},  {6, 4, 1, 0},         {6, 4, 1, 0},         {0, 4, 1, 0},
    {0, 4, 1, 0},         {0, 4, 1, 0},  {7, 4, 1, 0},         {7, 4, 1, 0},         {7, 4, 1, 0},
    {9, 4, 1, 0},         {9, 4, 1, 0},  {9, 4, 1, 0},         {65535, 65535, 0, 0}, {65535, 65535, 0, 0},
    {65535, 65535, 0, 0}, {23, 3, 0, 0}, {65535, 65535, 0, 0}, {32, 1, 0, 0},        {65535, 65535, 0, 0},
    {32, 3, 0, 0},        {25, 3, 0, 0}, {26, 3, 0, 0},        {26, 3, 0, 0},        {6, 3, 0, 0},
    {40, 3, 0, 0},        {38, 3, 0, 0}, {65535, 65535, 0, 0}, {32, 3, 0, 0},        {65535, 65535, 0, 0},
    {65535, 65535, 0, 0}, {11, 3, 0, 0}, {65535, 65535, 0, 0}, {37, 3, 0, 0},        {4, 4, 1, 0},
    {5, 3, 0, 0},         {5, 3, 0, 0},  {17, 3, 0, 0},        {39, 3, 0, 0},        {51, 3, 0, 0}}; // 0x936b28
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies).
// 0x899f30 target: ??__EgGameAccelerationConstX10_AEPedSpeechAudioEntity1@@YAXXZ
float gGameAccelerationConstX10_AEPedSpeechAudioEntity1 = gGameAccelerationConst_AEPedSpeechAudioEntity1 * 10.0; // 0xbf09e0
// 0x899f50 target: ??__Eg_bf09e4@@YAXXZ
float g_bf09e4 = g_91e7c4 - g_91e7c0; // 0xbf09e4
// 0x899f70 target: ??__Eg_bf09e8@@YAXXZ
float g_bf09e8 = gJetPackSound1SpeedEnd - gJetPackSound1SpeedStart; // 0xbf09e8
// 0x899f90 target: ??__Eg_bf09ec@@YAXXZ
float g_bf09ec = g_91e7d4 - g_91e7d0; // 0xbf09ec
// 0x899fb0 target: ??__Eg_bf09f0@@YAXXZ
float g_bf09f0 = gJetPackSound0SpeedEnd - gJetPackSound0SpeedStart; // 0xbf09f0
// 0x899fd0 target: ??__Eg_bf09f4@@YAXXZ
float g_bf09f4 = g_91e7e4 - g_91e7e0; // 0xbf09f4
// 0x89a000 target: ??__Eg_bf09f8@@YAXXZ
float g_bf09f8 = g_91e7ec - g_91e7e8; // 0xbf09f8
// 0x89a020 target: ??__Eg_bf09fc@@YAXXZ
float g_bf09fc = gWindRushVehicleSpeedMax - gWindRushVehicleSpeedMin; // 0xbf09fc
// 0x89a040 target: ??__Eg_bf0a00@@YAXXZ
float g_bf0a00 = gWindRushOnFootSpeedMax - gWindRushOnFootSpeedMin; // 0xbf0a00
// 0x89a060 target: ??__Eg_bf0a04@@YAXXZ
float g_bf0a04 = gUnusedPedAudioRange1End - gUnusedPedAudioRange1Start; // 0xbf0a04
// 0x89a080 target: ??__Eg_bf0a08@@YAXXZ
float g_bf0a08 = gUnusedPedAudioRange2End - gUnusedPedAudioRange2Start; // 0xbf0a08
// 0x89a0a0 target: ??__Eg_bf0a0c@@YAXXZ
float g_bf0a0c = 1.0f - gWindRushOnFootSpeedThreshold; // 0xbf0a0c
// 0x89a0c0 target: ??__EgGameAccelerationConstX10_AEPedSpeechAudioEntity2@@YAXXZ
float gGameAccelerationConstX10_AEPedSpeechAudioEntity2 = gGameAccelerationConst_AEPedSpeechAudioEntity2 * 10.0; // 0xbf1254
// 0x89a0e0 target: ??__EgSpeechSlots@@YAXXZ
// 0x89d580 target: ??__FgSpeechSlots@@YAXXZ
CAEPedSpeechSlot gSpeechSlots[6]; // 0xbf1258
// ---- the speech functions written in the bulk pass (fields by offset as above: +0x4 the ped, +0x90
// initialised, +0x92 voice type, +0x94 voice, +0x96 gender, +0x98 speaking, +0x99 / +0x9a disabled,
// +0x9b frontend, +0x9c a flag for the slot, +0xa0 the playing sound, +0xa4 / +0xa6 sfx / bank,
// +0xa8 the speech slot, +0xac volume, +0xb0 the phrase, +0xb4 the 0x13 per-entity repeat times)
// Shared audio state storage.
// names (gCJ*, gAPlayerSpeaking, gAllSpeechDisabled, g*ConversationHappening, gPlayerConversationPed,
// gConversationPed*/Slot*, gNextSpeechSlot, gPhraseMemory)
// (same users: SetCJMood, Request/ReleasePedConversation, ...); gGlobalSpeechContextNextPlayTime.
short gCJWellDressed = 0;                      // 0xbf0a10
char gPedSpeechPlaying = 0;               // 0xbf0a12
char gAPlayerSpeaking = 0;                        // 0xbf0a13
short gCJFat = 0;                       // 0xbf0a14
char gAllSpeechDisabled = 0;                        // 0xbf0a16
char gPlayerConversationHappening = 0;                        // 0xbf0a17
short gCJGangBanging = 0;                       // 0xbf0a18
char gPedConversationHappening = 0;                        // 0xbf0a1a
short gCJBasicMood = 0;                       // 0xbf0a1c
int gCJMoodOverrideTime = 0;                         // 0xbf0a20
short gConversationExchanges = 0;         // 0xbf0a24
short gConversationLines[4][2] = {};      // 0xbf0a28
CPed* gPlayerConversationPed = 0;                       // 0xbf0a38
short gConversationPedSlot2 = 0; // 0xbf0a3c
short gConversationPedSlot1 = 0;  // 0xbf0a40
short gNextSpeechSlot = 0;                       // 0xbf0a4c
short gPhraseMemory[0x96][2] = {}; // 0xbf0a50
int gGlobalSpeechContextNextPlayTime[0x168] = {};                 // 0xbf0ca8
int g_bf1248 = 0;                         // 0xbf1248
// Owned settings / state (original initial image).
CPed* gConversationPed1 = 0;              // 0xbf0a48
CPed* gConversationPed2 = 0;              // 0xbf0a44
float gSpeech_9382c8 = 650.0f;   // 0x9382c8
float gSpeech_9382cc = 10000.0f; // 0x9382cc
float gSpeech_9382d0 = 600.0f;   // 0x9382d0
float gSpeech_9382d4 = 200.0f;   // 0x9382d4
float gSpeech_9382f0 = -18.0f;   // 0x9382f0
float gSpeech_9382f4 = -21.0f;   // 0x9382f4
float gSpeech_9382f8 = -6.0f;    // 0x9382f8
float gSpeech_9382fc = 3.0f;     // 0x9382fc
float gSpeech_938300 = -12.0f;   // 0x938300
float g_bf124c = 0;              // 0xbf124c
float g_bf1250 = 0;              // 0xbf1250

// Streaming request counter getter emitted in this range; original owner is unresolved.
// 0x4ee330
int GetStreamingRequestCount_4ee330() { return gNumRequests; }

// 0x168 timers, each 3..7 s from now
// the 6 speech slots: a requested sound (state 1) waits until its bank slot (0x14 + i) has it loaded,
// then (state 2) until its time, when its entity (vtable +0xc) plays it; 0xbf0a12 is set while a
// flagged slot is playing (states 3 / 5)
// 0x4ee550
void CAEPedSpeechAudioEntity::Service() {
    char any = 0;
    for (int i = 0; (short)i < 6; i++) {
        CAEPedSpeechSlot* s = &gSpeechSlots[i];
        short& st = s->Status;
        if (s->GetStatus() == 1) {
            unsigned short sound = s->GetSoundID();
            unsigned short bank = s->GetSoundBankID();
            if (AEAudioHardware.IsSoundLoaded(bank, sound, i + 20)) s->Status = 2;
        }
        if (st == 2) {
            if ((unsigned)s->GetStartPlaybackTime() <= gTimeMs) {
                CAEPedSpeechAudioEntity* e = s->GetAudioEntity();
                if (e) {
                    e->PlayLoadedSound();
                } else {
                    st = 0;
                    continue;
                }
            }
        }
        if ((st == 5 || st == 3) && s->GetForceAudible()) any = 1;
    }
    gPedSpeechPlaying = any != 0;
}

// 0x4ee5f0
void CAEPedSpeechAudioEntity::Reset() {
    int* p = gGlobalSpeechContextNextPlayTime;
    int n = 0x168;
    do {
        int t = (int&)gTimeMs;
        *p = t + RandomTrackIndex(3000, 7000);
        p++;
    } while (--n);
    gCJMoodOverrideTime = n; // n is 0 here
}

// speech voice type from its name (-1 if unknown)
// 0x4eeb20
int FindVoiceType(const char* name) {
    for (int i = 0; i < 6; i++) {
        if (!strcmp(name, gPedVoiceTypes[i]))
            return i;
    }
    return -1;
}

// voice index of a name within the voice type's table (-1 if unknown)
// 0x4eeb80
int FindVoice_4eeb80(const char* name, short type) {
    switch (type) {
        case 0: {
            int i = 0;
            char (*p)[0x14] = gVoicesGen;
            for (; (intptr_t)p < (intptr_t)(gVoicesGen + 209); i++, p++)
                if (!strcmp(name, *p)) return i;
            return -1;
        }
        case 1: {
            int i = 0;
            char (*p)[0x14] = gVoicesEmg;
            for (; (intptr_t)p < (intptr_t)(gVoicesEmg + 46); i++, p++)
                if (!strcmp(name, *p)) return i;
            return -1;
        }
        case 2: {
            int i = 0;
            char (*p)[0x14] = gVoicesPlayer;
            for (; (intptr_t)p < (intptr_t)(gVoicesPlayer + 20); i++, p++)
                if (!strcmp(name, *p)) return i;
            return -1;
        }
        case 3: {
            int i = 0;
            char (*p)[0x14] = gVoicesGang;
            for (; (intptr_t)p < (intptr_t)(gVoicesGang + 52); i++, p++)
                if (!strcmp(name, *p)) return i;
            return -1;
        }
        case 4: {
            int i = 0;
            char (*p)[0x14] = gVoicesGfd;
            for (; (intptr_t)p < (intptr_t)(gVoicesGfd + 18); i++, p++)
                if (!strcmp(name, *p)) return i;
            return -1;
        }
    }
    return -1;
}

// 0x4eed40
void DisableAllPedSpeech() { gAllSpeechDisabled = 1; }

// 0x4eed50
void EnableAllPedSpeech() { gAllSpeechDisabled = 0; }

// 0x4eede0
char CAEPedSpeechAudioEntity::GetPedTalking() {
    if (!this->m_IsInitialized) { return 0; }
    return this->m_IsPlayingSpeech;
}

// 0x4eee00
void CAEPedSpeechAudioEntity::EnablePedSpeech() {
    if (this->m_IsInitialized) { this->m_IsSpeechDisabled = 0; }
}

// 0x4eee20
void CAEPedSpeechAudioEntity::EnablePedSpeechForScriptSpeech() {
    if (this->m_IsInitialized) { this->m_IsSpeechForScriptsDisabled = 0; }
}

// stops what the ped is saying: its talk task (secondary task 3) ends, a playing slot (state 5)
// loses its sound, the slot is released (0x4ee170) or reset
// 0x4eee40
void CAEPedSpeechAudioEntity::StopCurrentSpeech() {
    if (!this->m_IsInitialized || !this->m_IsPlayingSpeech)
        return;
    CPedIntelligence *tm = ((CPed *)this->m_Entity)->m_intelligence;
    if (tm) {
        if (tm->GetTaskManager()->GetTaskSecondary(3)) {
            CPedIntelligence *intelligence = ((CPed *)this->m_Entity)->m_intelligence;
            ((CTaskComplexFacial *)intelligence->GetTaskManager()->GetTaskSecondary(3))->StopAll();
        }
    }
    if (gSpeechSlots[this->m_speechSlot].Status == 5) {
        if (this->m_pSound)
            this->m_pSound->StopSoundAndForget();
        this->m_pSound = 0;
    }
    int slot = this->m_speechSlot;
    if (gSpeechSlots[slot].IsReservedForPedConversation()) {
        gSpeechSlots[slot].Reset();
        gSpeechSlots[this->m_speechSlot].ReservedForPedConversation = 1;
        gSpeechSlots[this->m_speechSlot].Status = 4;
    } else {
        if (gSpeechSlots[slot].IsReservedForPlayerConversation()) {
            gSpeechSlots[slot].Reset();
            gSpeechSlots[this->m_speechSlot].ReservedForPlayerConversation = 1;
            gSpeechSlots[this->m_speechSlot].Status = 4;
        } else
            gSpeechSlots[slot].Reset();
    }
    this->m_IsPlayingSpeech = 0;
    if (this->m_PedAudioType == 2)
        gAPlayerSpeaking = 0;
    this->m_speechSlot = -1;
}

// 0x4eefe0
short CAEPedSpeechAudioEntity::GetAllocatedVoice() { return this->m_VoiceID; }

// the model's fixed voice (by name hash): voice type +0x92, voice +0x94, +0x96
// 0x4ef030
bool CAEPedSpeechAudioEntity::Func_4ef030(int modelKey) {
    short i;
    for (i = 0; i < 0x2d; i++)
        if (HashKeyUpper(gSpeechModelNames_936798[i]) == (unsigned)modelKey) break;
    if (i == 0x2d) return false;
    SpecialPedVoice& v = gSpeechModelVoices_936b28[i];
    short voice = v.m_VoiceID;
    short type = v.m_PedAudioType;
    unsigned char b = gSpeechModelVoices_936b28[i].m_IsFemale;
    if (voice == -1 || type == -1) return false;
    this->m_PedAudioType = type;
    this->m_VoiceID = voice;
    this->m_IsFemale = b;
    return true;
}

// records of 8 shorts: the sound (0xffff ends), then its row per voice type
// the sound's row in the voice type's table, -1 for none
// 0x4ef330
short __stdcall GetSpecificSpeechContext(unsigned short s, unsigned short type) {
    if (s <= 0x167) {
        if (type > 5) return -1;
        short i = 0;
        while ((short)gSpeechRows_936c38[i][0] != -1 && gSpeechRows_936c38[i][0] != s) i++;
        if ((short)gSpeechRows_936c38[i][0] == -1) return -1;
        return (short)gSpeechRows_936c38[i][1 + (short)type];
    }
    return -1;
}

// 0x4ef3d0
bool CAEPedSpeechAudioEntity::IsGlobalContextImportantForStreaming(short s) {
    short v = this->m_PedAudioType;
    if (v == 4) return true;
    if (v == 2) return true;
    switch (s) {
        case 13:
        case 15:
        case 48:
        case 49:
        case 50:
        case 51:
        case 52:
        case 53:
        case 54:
        case 55:
        case 56:
        case 57:
        case 58:
        case 59:
        case 60:
        case 61:
        case 62:
        case 63:
        case 64:
        case 125:
        case 126:
        case 127:
        case 161:
        case 162:
        case 163:
        case 164:
        case 165:
        case 166:
        case 167:
        case 168:
        case 169:
        case 170:
        case 171: return true;
    }
    return false;
}

// 0x4ef4c0
bool CAEPedSpeechAudioEntity::Func_4ef4c0(short s) {
    switch (s) {
        case 13:
        case 15:
        case 125:
        case 126:
        case 127: return true;
    }
    return false;
}

// can this voice say sound `s` here (the player voices 2 and 4 always; others only 0xd, 0xf, 0x74)?
// 0x4ef570
bool CAEPedSpeechAudioEntity::IsGlobalContextPain(short s) {
    short v = this->m_PedAudioType;
    if (v == 4 || v == 2) return true;
    switch (s) {
        case 0xd:
        case 0xf:
        case 0x74: return true;
        default: return false;
    }
}

// the slot's reset (0x4ee170's body, which these inline)
static inline void ClearSlot_4ef(CAEPedSpeechSlot* s) {
    s->Status = 0;
    s->SoundID = -1;
    s->SoundBankID = -1;
    s->AudioEntity = 0;
    s->Sound = 0;
    s->StartPlaybackTime = 0;
    s->GlobalContext = -1;
    s->PedAudioType = -1;
    s->ReservedForPedConversation = 0;
    s->ReservedForPlayerConversation = 0;
    s->ForceAudible = 0;
}
// the entity the pedless speech is attached to (+0x114, a registered reference); its position
static inline CVector* EntityPos_4ef(CEntity* e) {
    return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement.x;
}

// the sound's callback: finished (play position -1) frees the slot and the voice, else the slot is
// playing (5) and an event-0x34 sound follows the entity unless frontend (+0x9b)
// 0x4efc30
void CAEPedlessSpeechAudioEntity::UpdateParameters(CAESound* a0, short a1) {
    CMatrix unused; // an unused local (only its destructor runs)
    CAESound* sound = a0;
    CAEPedSpeechSlot* s = &gSpeechSlots[this->m_speechSlot];
    if (a1 == -1) {
        this->m_IsPlayingSpeech = 0;
        // ClearSlot_4ef's order differs; this is the original's
        s->Status = 0;
        s->SoundID = -1;
        s->SoundBankID = -1;
        s->AudioEntity = 0;
        s->Sound = 0;
        s->StartPlaybackTime = 0;
        s->GlobalContext = -1;
        s->ReservedForPedConversation =
            0; // sic: the original stores 16 bits here, over ReservedForPedConversation and ReservedForPlayerConversation
        s->ReservedForPlayerConversation = 0;
        s->ForceAudible = 0;
        s->PedAudioType = -1;
        this->m_SoundID = -1;
        this->m_BankID = -1;
        this->m_pSound = 0;
        this->m_speechSlot = -1;
        this->m_IsForcedAudible = 0;
    } else {
        s->Status = 5;
        if (!this->m_IsFrontend && sound->m_Event == 0x34) {
            CEntity* e = this->m_AttachedTo;
            if (e) {
                CVector p = *EntityPos_4ef(e);
                sound->SetPosition(p);
            }
        }
    }
}

// 0x4efd50
void CAEPedlessSpeechAudioEntity::Initialise() {
    this->m_Entity = 0;
    this->m_EventVolume = -100.0f;
    this->m_AttachedTo = 0;
    this->m_pSound = 0;
    this->m_LastGCtx = -1;
    for (int i = 0; i < 19; i++) m_ContextNextPlayTimes[i] = 0;
    this->m_IsPlayingSpeech = 0;
    this->m_IsSpeechDisabled = 0;
    this->m_IsSpeechForScriptsDisabled = 0;
    this->m_IsFrontend = 0;
    this->m_IsForcedAudible = 0;
    this->m_PedAudioType = 4;
    this->m_IsFemale = 0;
    this->m_IsInitialized = 1;
}

// stops the speech: a playing slot (5) loses its sound, the slot is reset
// 0x4efe20
void CAEPedSpeechAudioEntity::StopCurrentSpeechAndClearSlot() {
    if (!this->m_IsInitialized || !this->m_IsPlayingSpeech) return;
    if (gSpeechSlots[this->m_speechSlot].Status == 5) {
        if (this->m_pSound) this->m_pSound->StopSoundAndForget();
        this->m_pSound = 0;
    }
    ClearSlot_4ef(&gSpeechSlots[this->m_speechSlot]);
    this->m_IsPlayingSpeech = 0;
    this->m_speechSlot = -1;
}

// no sounds, voice slots -1 (fields by offset; the base ctor clears +0x10)
// 0x4efed0
// Initializer/body separation preserves the original short-store scheduling.
CAEPedSpeechAudioEntity::CAEPedSpeechAudioEntity() : m_PedAudioType(0) {
    m_IsInitialized = 0;
    m_IsPlayingSpeech = 0;
    m_IsSpeechDisabled = 0;
    m_IsSpeechForScriptsDisabled = 0;
    m_Entity = 0;
    m_pSound = 0;
    m_EventVolume = -100.0f;
    m_SoundID = -1;
    m_BankID = -1;
    m_speechSlot = -1;
    m_LastGCtx = -1;
}

// 0x4ee630
bool Func_4ee630() {
    short first = -1;
    short second = -1;
    for (short i = 0; i < 5; ++i) {
        if (gSpeechSlots[i].Status) continue;
        if (first == -1) first = i;
        else { second = i; break; }
    }
    if (second == -1) return false;
    gSpeechSlots[first].ReservedForPedConversation = 1;
    gSpeechSlots[second].ReservedForPedConversation = 1;
    gSpeechSlots[first].Status = 4;
    gConversationPedSlot2 = second;
    gConversationPedSlot1 = first;
    gSpeechSlots[second].Status = 4;
    return true;
}

static bool UsesAlternateGreeting_4ee880(CPed* ped) {
    int type = ped->m_pedType;
    return type == 0x16 || type == 5;
}

// 0x4ee880
void SetUpConversation() {
    short* lines = ((short*)gConversationLines);
    for (int i = 0; i < 8; ++i) lines[i] = 0;
    lines[0] = UsesAlternateGreeting_4ee880(gConversationPed2) ? 0xa5 : 0xa6;
    lines[1] = UsesAlternateGreeting_4ee880(gConversationPed1) ? 0xa5 : 0xa6;
    int topic = RandomTrackIndex(1, 10);
    switch (topic) {
        case 1:
        case 2:
        case 3:
        case 4: {
            gConversationExchanges = 3;
            bool variant = RandomTrackIndex(0, 1) != 0;
            lines[2] = variant ? 0xab : 0xaa;
            lines[3] = variant ? 0xa2 : 0xa1;
            lines[4] = 0xa9;
            int reply = RandomTrackIndex(0, 2);
            lines[5] = reply == 0 ? 0xa2 : (reply == 1 ? 0xa1 : 0xa3);
            lines[6] = UsesAlternateGreeting_4ee880(gConversationPed2) ? 0xa7 : 0xa8;
            lines[7] = UsesAlternateGreeting_4ee880(gConversationPed1) ? 0xa7 : 0xa8;
            break;
        }
        case 5:
        case 6:
        case 7:
        case 8: {
            gConversationExchanges = 2;
            RandomTrackIndex(0, 1);
            lines[2] = 0xa9;
            int reply = RandomTrackIndex(0, 2);
            lines[3] = reply == 0 ? 0xa2 : (reply == 1 ? 0xa1 : 0xa3);
            lines[4] = UsesAlternateGreeting_4ee880(gConversationPed2) ? 0xa7 : 0xa8;
            lines[5] = UsesAlternateGreeting_4ee880(gConversationPed1) ? 0xa7 : 0xa8;
            break;
        }
        case 9:
        case 10:
            gConversationExchanges = 1;
            lines[2] = RandomTrackIndex(0, 1) ? 0xab : 0xaa;
            lines[3] = 0xa4;
            break;
    }
}

// two peds with different voices, both able and not talking, both within 40 of the camera, start a
// conversation
// 0x4f00a0
bool CAEPedSpeechAudioEntity::RequestPedConversation(CPed *a, CPed *b) {
    CVector difference;
    if (gAllSpeechDisabled)
        return false;
    if (a->m_speechAudio.m_IsSpeechForScriptsDisabled)
        return false;
    if (a->m_speechAudio.m_IsSpeechDisabled)
        return false;
    if (b->m_speechAudio.m_IsSpeechForScriptsDisabled)
        return false;
    if (b->m_speechAudio.m_IsSpeechDisabled)
        return false;
    if (gPedConversationHappening)
        return false;
    if (gPlayerConversationHappening)
        return false;
    // Integer views retain the native virtual-call and halfword-comparison order.
    if ((int)b->m_speechAudio.GetAllocatedVoice() == (int)a->m_speechAudio.GetAllocatedVoice())
        return false;
    if (!a->CanPedHoldConversation())
        return false;
    if (!b->CanPedHoldConversation())
        return false;
    if (a->IsSpeaking())
        return false;
    if (b->IsSpeaking())
        return false;
    // The original checks both peds' distance to the camera (two inlined copies, each calling MagnitudeSqr).
    {
        CVector *camera = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
        CVector *position = a->m_matrix ? &a->m_matrix->pos : (CVector *)&a->m_placement.x;
        CVector temporary;
        temporary.x = position->x - camera->x;
        temporary.y = position->y - camera->y;
        temporary.z = position->z - camera->z;
        difference = temporary;
        if (difference.MagnitudeSqr() > 1600.0)
            return false;
    }
    {
        CVector *camera = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
        CVector *position = b->m_matrix ? &b->m_matrix->pos : (CVector *)&b->m_placement.x;
        CVector temporary;
        temporary.x = position->x - camera->x;
        temporary.y = position->y - camera->y;
        temporary.z = position->z - camera->z;
        difference = temporary;
        if (difference.MagnitudeSqr() > 1600.0)
            return false;
    }

    if (Func_4ee630()) {
        gPedConversationHappening = 1;
        gConversationPed1 = a;
        gConversationPed2 = b;
        SetUpConversation();
        return true;
    }
    return false;
}

// 0x4f0270
void EndConversation() {
    if (!gPedConversationHappening) return;
    if (gConversationPedSlot1 >= 0 && gConversationPedSlot2 >= 0) {
        // both StopConversationSlot_4f0 calls inlined (stop the speech if playing, then CAEPedSpeechSlot::Reset)
        int state = gSpeechSlots[gConversationPedSlot1].Status;
        if (state > 0 && (state <= 3 || state == 5))
            gSpeechSlots[gConversationPedSlot1].AudioEntity->StopCurrentSpeech();
        gSpeechSlots[gConversationPedSlot1].Reset();
        state = gSpeechSlots[gConversationPedSlot2].Status;
        if (state > 0 && (state <= 3 || state == 5))
            gSpeechSlots[gConversationPedSlot2].AudioEntity->StopCurrentSpeech();
        gSpeechSlots[gConversationPedSlot2].Reset();
        gConversationPed1 = 0;
        gConversationPed2 = 0;
        gConversationPedSlot1 = -1;
        gConversationPedSlot2 = -1;
    }
    gPedConversationHappening = 0;
}

// the entity's speech stopped and its voice cleared (vtable slot 2)
// 0x4f0680
void CAEPedSpeechAudioEntity::Terminate() {
    this->StopCurrentSpeech();
    // Store order and the float temporary preserve the retail register allocation.
    this->m_Entity = 0;
    this->m_IsInitialized = 0;
    this->m_PedAudioType = -1;
    this->m_IsSpeechDisabled = 0;
    this->m_IsPlayingSpeech = 0;
    this->m_IsSpeechForScriptsDisabled = 0;
    this->m_pSound = 0;
    this->m_VoiceID = -1;
    float silenceVolume = -100.0f;
    this->m_EventVolume = silenceVolume;
    this->m_SoundID = -1;
    this->m_BankID = -1;
    m_speechSlot = -1;
}

// 0x4f06f0
void CAEPedSpeechAudioEntity::DisablePedSpeech(short a0) {
    if (this->m_IsInitialized) {
        this->m_IsSpeechDisabled = 1;
        if (a0) {
            StopCurrentSpeech();
            return;
        }
        return;
    } else {
        return;
    }
}

// 0x4f0720
void CAEPedSpeechAudioEntity::DisablePedSpeechForScriptSpeech(short a0) {
    if (this->m_IsInitialized) {
        this->m_IsSpeechForScriptsDisabled = 1;
        if (a0) {
            StopCurrentSpeech();
            return;
        }
        return;
    } else {
        return;
    }
}

// 0x4f0750
bool CAEPedSpeechAudioEntity::CanPedSayGlobalContext(short s) {
    if (!this->m_IsInitialized) return false;
    short type = this->m_PedAudioType;
    short row = GetSpecificSpeechContext(s, type);
    if (row < 0) return false;
    switch (type) {
        case 0:
            if (gGenSfx[row][this->m_VoiceID][0] == 0xff) return false;
            break;
        case 1:
            if (gEmgSfx[row][this->m_VoiceID][0] == -1) return false;
            break;
        case 2:
            if (gPlayerSfx[row][this->m_VoiceID][0] == -1) return false;
            break;
        case 3:
            if (gGangSfx[row][this->m_VoiceID][0] == -1) return false;
            break;
        case 4: return false;
        default: return false;
    }
    return true;
}

// 0x4f1230
CAEPedlessSpeechAudioEntity::CAEPedlessSpeechAudioEntity() {}

// Header-defined overrides emitted with the Pedless constructor.
// 0x4f12a0 target: ?AddScriptSayEvent@CAEPedlessSpeechAudioEntity@@UAEXHHHHH@Z
// 0x4f12b0 target: ?GetAllocatedVoice@CAEPedlessSpeechAudioEntity@@UAEFXZ
// 0x4f12c0 target: ?WillPedChatAboutTopic@CAEPedlessSpeechAudioEntity@@UAE_NH@Z
// 0x4f12d0 target: ?GetPedType@CAEPedlessSpeechAudioEntity@@UAEFXZ
// 0x4f12e0 target: ?IsPedFemaleForAudio@CAEPedlessSpeechAudioEntity@@UAE_NXZ

// the speech stopped and its voice cleared, the entity reference dropped (vtable slot 2)
// 0x4f14f0
void CAEPedlessSpeechAudioEntity::Terminate() {
    this->StopCurrentSpeechAndClearSlot();
    // Store order and the float temporary preserve the retail register allocation.
    this->m_Entity = 0;
    this->m_IsInitialized = 0;
    this->m_PedAudioType = -1;
    this->m_IsSpeechDisabled = 0;
    this->m_IsPlayingSpeech = 0;
    this->m_IsSpeechForScriptsDisabled = 0;
    this->m_pSound = 0;
    this->m_VoiceID = -1;
    float silenceVolume = -100.0f;
    this->m_EventVolume = silenceVolume;
    this->m_SoundID = -1;
    this->m_BankID = -1;
    m_speechSlot = -1;
    if (this->m_AttachedTo) {
        this->m_AttachedTo->CleanUpOldReference((CEntity**)&this->m_AttachedTo);
        this->m_AttachedTo = 0;
    }
}

// plays the loaded speech (vtable slot 3): frontend (+0x9b) or at the entity, then the entity
// reference passes to the sound; no entity: just stopped
// 0x4f1570
void CAEPedlessSpeechAudioEntity::PlayLoadedSound() {
    CVector front;
    front.x = 0.0f;
    front.y = 1.0f;
    front.z = 0.0f;
    CEntity *e = this->m_AttachedTo;
    if (e) {
        CVector *at = EntityPos_4ef(e);
        CAESound *snd = &this->m_Sound;
        if (this->m_IsFrontend) {
            snd->Initialise(this->m_speechSlot + 20, this->m_SoundID, this, front, gSpeechDefaultVolume, 1.0f, 1.0f, 1.0f,
                            false, 0, 0.0f, 0);
            this->m_Sound.m_Flags = 0x387;
        } else {
            snd->Initialise(this->m_speechSlot + 20, this->m_SoundID, this, *at, gPedlessSpeechVolume, 1.0f,
                            1.0f, 1.0f, false, 0, 0.0f, 0);
            this->m_Sound.m_RollOffFactor = gPedlessSpeechRollOffFactor;
            this->m_Sound.m_Flags = 0x86;
        }
        if (this->m_IsForcedAudible)
            this->m_Sound.m_Volume = gSpeechDefaultVolume;
        if (this->m_AttachedTo) {
            snd->RegisterWithPhysicalEntity(this->m_AttachedTo);
            this->m_AttachedTo->CleanUpOldReference((CEntity **)&this->m_AttachedTo);
            this->m_AttachedTo = 0;
        }
        this->m_pSound = AESoundManager.RequestNewSound(snd);
        if (this->m_pSound) {
            gSpeechSlots[this->m_speechSlot].Sound = this->m_pSound;
            gSpeechSlots[this->m_speechSlot].Status = 5;
            return;
        }
        ClearSlot_4ef(&gSpeechSlots[this->m_speechSlot]);
        this->m_IsPlayingSpeech = 0;
        if (this->m_PedAudioType == 2)
            gAPlayerSpeaking = 0;
        this->m_speechSlot = -1;
    } else {
        StopCurrentSpeechAndClearSlot();
    }
}

// 0x4ee150
CAEPedSpeechSlot::CAEPedSpeechSlot() {}

// a speech sound's update: playing (state 5) it follows the ped (stopped while the ped is in water,
// +0x46c bit 0x8000 / +0x754 2); ended, the slot is freed (or handed back to a conversation, state 4)
// and the ped's task 3 told
// 0x4ee340
void CAEPedSpeechAudioEntity::UpdateParameters(CAESound* s, short playPos) {
    short m1 = -1;
    CMatrix unused; // an unused local (only its destructor runs)
    unused.m_attached = 0;
    unused.m_ownsAttached = 0;
    if (m1 == playPos) {
        this->m_IsPlayingSpeech = 0;
        if (this->m_PedAudioType == 2) gAPlayerSpeaking = 0;
        ClearSlot_4ef(&gSpeechSlots[this->m_speechSlot]);
        this->m_pSound = 0;
        this->m_SoundID = m1;
        this->m_BankID = m1;
        if (gPedConversationHappening) {
            if (this == &gConversationPed1->m_speechAudio && this->m_speechSlot == gConversationPedSlot1 ||
                this == &gConversationPed2->m_speechAudio && this->m_speechSlot == gConversationPedSlot2)
                gSpeechSlots[this->m_speechSlot].Status = 4;
        } else if (gPlayerConversationHappening && this == &gPlayerConversationPed->m_speechAudio && gConversationPedSlot1 == this->m_speechSlot)
            gSpeechSlots[this->m_speechSlot].Status = 4;
        this->m_speechSlot = -1;
        this->m_IsForcedAudible = 0;
        CPed* ped = (CPed*)m_Entity;
        if (ped->m_intelligence) {
            CTaskManager* tm = &ped->m_intelligence->m_TaskMgr;
            if (tm->GetTaskSecondary(3)) ((CTaskComplexFacial*)tm->GetTaskSecondary(3))->StopAll();
        }
        return;
    }
    gSpeechSlots[this->m_speechSlot].Status = 5;
    CPed* ped = (CPed*)m_Entity;
    if ((ped->m_nPedFlags & 0x8000) && ped->m_nBodypartToRemove == 2) s->StopSound();
    else if (!this->m_IsFrontend && ped) {
        CPlaceable* p = (CPlaceable*)ped;
        CVector* v = p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement;
        s->SetPosition(*v);
    }
}

// a free slot (state 0) taken for the single conversation line (state 4)
// 0x4ee6d0
bool ReservePlayerConversationSpeechSlot() {
    short slot = -1;
    for (short i = 0; i < 5; i++) {
        if (gSpeechSlots[i].Status == 0) {
            slot = i;
            break;
        }
    }
    if (slot == -1) return false;
    gSpeechSlots[slot].ReservedForPlayerConversation = 1;
    gSpeechSlots[slot].Status = 4;
    gConversationPedSlot1 = slot;
    return true;
}

// a single conversation line for the ped, unless one is going on, it or the player is busy
// 0x4ee730
bool RequestPlayerConversation(CPed* ped) {
    if (gAllSpeechDisabled) return false;
    if (ped->m_speechAudio.IsPedSpeechForScriptsDisabled()) return false;
    if (ped->m_speechAudio.IsPedSpeechDisabled()) return false;
    if (!FindPlayerPed(-1)) return false;
    if (((CPed*)FindPlayerPed(-1))->m_speechAudio.IsPedSpeechDisabled()) return false;
    if (((CPed*)FindPlayerPed(-1))->m_speechAudio.IsPedSpeechForScriptsDisabled()) return false;
    if (gPedConversationHappening) return false;
    if (gPlayerConversationHappening) return false;
    if (ped->IsSpeaking()) return false;
    if (!ReservePlayerConversationSpeechSlot()) return false;
    gPlayerConversationPed = ped; gPlayerConversationHappening = 1; return true;
}

// the single conversation line ended: its slot freed (unless busy)
// 0x4ee7d0
void ReleasePlayerConversation() {
    if (!gPlayerConversationHappening) return;
    if (gConversationPedSlot1 < 0) {
        gPlayerConversationHappening = 0;
        return;
    }
    int i = gConversationPedSlot1;
    int state = gSpeechSlots[i].Status;
    if (state == 0 || state == 4) { gSpeechSlots[i].Reset(); }
    gSpeechSlots[i].ReservedForPlayerConversation = 0;
    gPlayerConversationHappening = 0;
    gPlayerConversationPed = 0;
    gConversationPedSlot1 = -1;
}

// overrides for the player's mood (0x4f03c0) for `time` ms (-1: not overridden)
// 0x4eed60
void SetCJMood(short mood, int time, short a, short b, short c) {
    gCJMoodOverrideTime = gTimeMs + time;
    switch (mood) {
        case 1:
        case 5:
        case 7:
        case 9: gCJBasicMood = mood; break;
        default: gCJBasicMood = -1;
    }
    gCJGangBanging = a;
    gCJFat = b;
    gCJWellDressed = c;
}

// 0x4eeff0
short CAEPedSpeechAudioEntity::GetPedType() {
    if (!this->m_IsInitialized) return -1;
    return this->m_PedAudioType;
}

// 0x4ef010
bool CAEPedSpeechAudioEntity::IsPedFemaleForAudio() {
    if (!this->m_IsInitialized) return false;
    return *(bool*)&this->m_IsFemale; // sic: byte read of the 16-bit m_IsFemale (0x4ef010 matches)
}

// 0x4ef0c0
bool CAEPedSpeechAudioEntity::GetSexFromModel(int model) {
    CPedModelInfo* mi = (CPedModelInfo*)gModelInfos[model]; // a ped model
    unsigned short type = (unsigned short)mi->m_nAudioPedType;
    if (type <= 5) {
        if ((short)type == 5) return true;
        int pedType = mi->m_nPedType;
        if (pedType == 5 || pedType == 0x16) this->m_IsFemale = 1;
        else this->m_IsFemale = 0;
        return true;
    }
    return false;
}

// Unreferenced standalone true-return leaf, immediately after GetSexFromModel's RET.
// Original class ownership is unresolved; one stack argument is discarded.
// 0x4ef110
bool __stdcall Func_4ef110(int) { return true; }

// is the player in gang colours on gang territory
// 0x4ef120
bool IsCJDressedInForGangSpeech() {
    CPed* p = (CPed*)FindPlayerPed(0);
    if (!p) return false;
    CClothes* clothes = p->m_playerData->m_pPedClothesDesc;
    int torso = clothes->field_0[10];
    int legs = clothes->field_0[12];
    int hat = clothes->field_0[26];
    int extra = clothes->field_0[25];
    CVector* pos = p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement;
    if (Func_4448b0(*pos) != 1) return false;
    if (torso == HashKeyUpper("hoodyagreen")) return true;
    if (torso == HashKeyUpper("shirtbgang")) return true;
    if (legs == HashKeyUpper("tracktrgang")) return true;
    if (legs == HashKeyUpper("denimsgang")) return true;
    if (hat == HashKeyUpper("bandgang")) return true;
    if (hat == HashKeyUpper("hockey")) return true;
    if (hat == HashKeyUpper("capgang")) return true;
    if (hat == HashKeyUpper("capgangback")) return true;
    if (hat == HashKeyUpper("capgangside")) return true;
    if (hat == HashKeyUpper("capgangover")) return true;
    if (hat == HashKeyUpper("capgangup")) return true;
    if (extra == HashKeyUpper("bandred3")) return true;
    if (extra == HashKeyUpper("bandblue3")) return true;
    if (extra == HashKeyUpper("bandgang3")) return true;
    if (extra == HashKeyUpper("bandblack3")) return true;
    return false;
}

// 0x4ef2c0
bool CAEPedSpeechAudioEntity::GetSoundAndBankIDsForScriptedSpeech(int id) {
    int bank = -1, sfx = -1;
    this->m_BankID = -1;
    this->m_SoundID = -1;
    GetBankAndSoundFromScriptSlotAudioEvent(&id, &bank, &sfx, -1);
    if (bank >= 0 && sfx >= 0) {
        this->m_BankID = (short)bank;
        this->m_SoundID = (short)sfx;
        return true;
    }
    return false;
}

// 0x4ef3b0
bool CAEPedSpeechAudioEntity::Func_4ef3b0(short s) {
    unsigned short t = s - 340;
    return t <= 0x12 ? true : false;
}

// 0x4ef5c0
short CAEPedSpeechAudioEntity::GetNextMoodToUse(short mood) {
    switch (mood) {
        // one case per value: MSVC emits a dword jump table (the original's), not a byte-index table
        case 0: return 1;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5: return 5;
        case 6: return 0;
        case 7: return 1;
        case 8: return 4;
        case 9: return 5;
        default: return 5;
    }
}

// 0x4ef620
short CAEPedSpeechAudioEntity::GetVoiceForMood(short mood) {
    unsigned short r = (unsigned short)RandomTrackIndex(0, 1);
    switch (mood) {
        case 0: return r;
        case 1: return r + 2;
        case 2: return r + 4;
        case 3: return r + 6;
        case 4: return r + 8;
        case 6: return r + 12;
        case 7: return r + 14;
        case 8: return r + 16;
        case 9: return r + 18;
        default: return r + 10;
    }
}

// 0x4ef6b0
short CAEPedSpeechAudioEntity::GetRepeatTime(short s) {
    if ((unsigned short)s <= 0x167) {
        short i = 0;
        while ((short)gSpeechRows_936c38[i][0] != -1 && gSpeechRows_936c38[i][0] != (unsigned short)s) i++;
        if ((short)gSpeechRows_936c38[i][0] != -1) return gSpeechRows_936c38[i][6];
    }
    return 0;
}

// a speech slot request: the sound (+0xa6 bank, +0xa4 sfx) loaded into bank slot 0x14 + the slot, said
// `delay` ms from now
// 0x4ef710
void CAEPedSpeechAudioEntity::LoadAndPlaySpeech(int delay) {
    if (gSpeechSlots[this->m_speechSlot].Status != 0 && gSpeechSlots[this->m_speechSlot].Status != 4) return;
    AEAudioHardware.LoadSound((unsigned short)this->m_BankID, (unsigned short)this->m_SoundID,
                              (unsigned short)this->m_speechSlot + 20);
    gSpeechSlots[this->m_speechSlot].Status = 1;
    gSpeechSlots[this->m_speechSlot].SoundBankID = this->m_BankID;
    gSpeechSlots[this->m_speechSlot].SoundID = this->m_SoundID;
    gSpeechSlots[this->m_speechSlot].AudioEntity = this;
    gSpeechSlots[this->m_speechSlot].StartPlaybackTime = gTimeMs + delay;
    gSpeechSlots[this->m_speechSlot].PedAudioType = this->m_PedAudioType;
    gSpeechSlots[this->m_speechSlot].GlobalContext = this->m_LastGCtx;
    gSpeechSlots[this->m_speechSlot].ForceAudible = this->m_IsForcedAudible;
}

// the next free speech slot after the last one taken (-1 none)
// 0x4ef850
// really a thiscall member that ignores this: fastcall stand-in so the caller sets ecx like the original
short __fastcall CanWePlayScriptedSpeech(CAEPedSpeechAudioEntity* self) {
    short i, slot;
    for (i = 0; i < 5; i++) {
        slot = (short)((i + gNextSpeechSlot) % 5);
        if (gSpeechSlots[slot].Status == 0) break;
    }
    if (i == 5) return -1;
    gNextSpeechSlot = (short)((slot + 1) % 5);
    return slot;
}

// 0x4ef8c0
int CAEPedSpeechAudioEntity::GetNumSlotsPlayingContext(short s) {
    int n = 0;
    // Match the original cursor at GlobalContext while following the native slot layout.
    uintptr_t cursor = (uintptr_t)&gSpeechSlots[0].GlobalContext;
    for (int i = 5; i; --i, cursor += sizeof(CAEPedSpeechSlot)) {
        CAEPedSpeechSlot* slot = (CAEPedSpeechSlot*)(cursor - offsetof(CAEPedSpeechSlot, GlobalContext));
        if (slot->Status != 0 && *(short*)cursor == s) n++;
    }
    return n;
}

// the time sound s may be said again (per entity for 0x154..0x166)
// 0x4ef8f0
unsigned CAEPedSpeechAudioEntity::GetNextPlayTime(short s) {
    if ((unsigned short)s <= 0x167) {
        if ((unsigned short)(s - 340) <= 0x12) return this->m_ContextNextPlayTimes[(short)(s - 340)];
        return gGlobalSpeechContextNextPlayTime[s];
    }
    return 0;
}

// the next time sound s may be said: now + its delay + 1..1000 ms
// 0x4ef940
void CAEPedSpeechAudioEntity::SetNextPlayTime(short s) {
    if ((unsigned short)s > 0x167) return;
    short i = 0;
    while ((short)gSpeechRows_936c38[i][0] != -1 && gSpeechRows_936c38[i][0] != (unsigned short)s) i++;
    if ((short)gSpeechRows_936c38[i][0] == -1) return;
    unsigned r = (unsigned short)(RandomTrackIndex(1, 1000) + gSpeechRows_936c38[i][6]);
    short index = s - 340;
    if (s >= 0x154 && s <= 0x166)
        this->m_ContextNextPlayTimes[index] = (short)r + gTimeMs;
    else gGlobalSpeechContextNextPlayTime[s] = (short)r + gTimeMs;
}

// Nested min/max macros re-evaluate the stat expression, as the original does.
#define SPEECH_BUILD_RATIO (((double)GetStatValue(0x15) - GetStatValue(0x17)) / 1000.0)
#define SPEECH_MIN(a, b) ((a) < (b) ? (a) : (b))
#define SPEECH_MAX(a, b) ((a) > (b) ? (a) : (b))

// a sound's volume offset: 0x162 / 0x163 from the player's build, a few fixed ones
// 0x4efa00
float CAEPedSpeechAudioEntity::GetSpeechContextVolumeOffset(short s) {
    switch (s) {
        case 0x162: {
            float t = (float)(0.5 + SPEECH_MAX(-1.0, SPEECH_MIN(1.0, SPEECH_BUILD_RATIO)) * 0.5);
            return (g_bf124c - gSpeech_9382f0) * t + gSpeech_9382f0;
        }
        case 0x163: {
            float t = (float)(0.5 + SPEECH_MAX(-1.0, SPEECH_MIN(1.0, SPEECH_BUILD_RATIO)) * 0.5);
            return (g_bf1250 - gSpeech_9382f4) * t + gSpeech_9382f4;
        }
        case 0x151: return gSpeech_9382f8;
        case 0x165: return gSpeech_9382fc;
        case 0x152: return gSpeech_938300;
        default: return 0.0f;
    }
}

#undef SPEECH_BUILD_RATIO
#undef SPEECH_MIN
#undef SPEECH_MAX

// a scripted line (event 0x35) for mission audio id `id`
// 0x4eff40
void CAEPedSpeechAudioEntity::AddScriptSayEvent(int ev, int id, int force, int flag, int frontend) {
    if (!this->m_IsInitialized || gAllSpeechDisabled || gCamera.m_WideScreenOn || ev != 0x35 ||
        (this->m_IsSpeechDisabled && !(char)force) || this->m_IsPlayingSpeech ||
        (char)IsVeryBusy()) // the original tests al only
        return;
    unsigned short slot;
    if (this->m_PedAudioType == 2) {
        if (gAPlayerSpeaking && !this->m_IsPlayingSpeech) return;
        slot = 5;
    } else {
        slot = (unsigned short)CanWePlayScriptedSpeech(this);
        if (slot > 4) return;
    }
    if (!GetSoundAndBankIDsForScriptedSpeech(id)) return;
    // the original keeps the volume in the `force` parameter's slot (force is dead here)
    force = (signed char)gFrontendVolumes[0x35];
    this->m_IsFrontend = (char)frontend;
    this->m_IsForcedAudible = (char)flag;
    this->m_EventVolume = (float)force;
    // m_Entity is re-read at each use (no ped local: it would take edi from the slot)
    if (((CEntity*)((CPed*)m_Entity)->m_pVehicle) && (((CPed*)m_Entity)->m_nPedFlags & 0x100) &&
        ((CEntity*)((CPed*)m_Entity)->m_pVehicle) == FindVehicleOfPlayer())
        this->m_IsFrontend = 1;
    if (this->m_PedAudioType == 2) this->m_EventVolume += gPlayerSpeechVolumeBoost;
    this->m_speechSlot = slot;
    this->m_IsPlayingSpeech = 1;
    if (this->m_PedAudioType == 2) gAPlayerSpeaking = 1;
    this->m_LastGCtx = -1;
    LoadAndPlaySpeech(0);
}

// the player's mood (0..9) for the player voice's sound columns: from respect / sex appeal, gang
// followers or colours, build, and the time without a girlfriend; overridden by 0x4eed60
// 0x4f03c0
short GetCurrentCJMood() {
    unsigned now = gTimeMs;
    CPed *player = (CPed *)FindPlayerPed(-1);
    if (player) {
        unsigned char cool = GetStatValue(0x42) >= gSpeech_9382c8 && GetStatValue(0xe) >= gSpeech_9382cc;
        char gang = 0;
        CPedGroupMembership *g = &gPedGroups[((CPed *)FindPlayerPed(-1))->m_playerData->m_nPlayerGroup].membership;
        int n = (unsigned short)g->CountFollowers();
        if ((short)n > 1)
            gang = 1;
        else if ((short)n == 1) {
            g = &gPedGroups[((CPed *)FindPlayerPed(-1))->m_playerData->m_nPlayerGroup].membership;
            int i = 0;
            int remaining = 8;
            do {
                CPed *m = g->GetMember(i);
                if (m &&
                    (m->m_pedType == 8 || m->m_speechAudio.m_VoiceID == 0x1a && m->m_speechAudio.m_PedAudioType == 3 ||
                     m->m_speechAudio.m_VoiceID == 0x25 && m->m_speechAudio.m_PedAudioType == 3 ||
                     m->m_speechAudio.m_VoiceID == 0x20 && m->m_speechAudio.m_PedAudioType == 3))
                    gang = 1;
                ++i;
            } while (--remaining);
        }
        if (IsCJDressedInForGangSpeech())
            gang = 1;
        char fat = GetStatValue(0x15) >= gSpeech_9382d0 && GetStatValue(0x17) < GetStatValue(0x15) - gSpeech_9382d4;
        CPlayerPedData *pd = player->m_playerData;
        int mood;
        if ((pd ? pd->m_pWanted : (CWanted *)0)->m_WantedLevel > 3)
            mood = 7;
        else if ((pd ? pd->m_pWanted : (CWanted *)0)->m_WantedLevel > 1)
            mood = 1;
        else {
            if (gLastMissionPassedTime != 0xffffffff) {
                if (now >= gLastMissionPassedTime)
                    mood = now < gLastMissionPassedTime + 180000 ? 9 : 5;
                else {
                    gLastMissionPassedTime = now;
                    mood = 5;
                }
            } else
                mood = 5;
        }
        if ((unsigned)gCJMoodOverrideTime > now) {
            if (gCJBasicMood != -1)
                mood = (unsigned short)gCJBasicMood;
            if (gCJGangBanging != -1)
                gang = (char)gCJGangBanging;
            if (gCJFat != -1)
                fat = (char)gCJFat;
            if (gCJWellDressed != -1)
                cool = (char)gCJWellDressed;
        }
        switch ((short)mood) {
        case 5:
            if (gang)
                return 4;
            if (fat)
                return 3;
            return cool ? 2 : 5;
        case 7:
            return !gang + 6;
        case 1:
            return !gang;
        case 9:
            return !gang + 8;
        default:
            break;
        }
    }
    return 5;
}

// the voice has the per-number sounds 0x30..0x37 (8, 9: always)
// 0x4f0820
bool CAEPedSpeechAudioEntity::WillPedChatAboutTopic(int n) {
short context;
switch((short)n) {
case 0: context = 48; break;
case 1: context = 49; break;
case 2: context = 50; break;
case 3: context = 51; break;
case 4: context = 52; break;
case 5: context = 53; break;
case 6: context = 54; break;
case 7: context = 55; break;
case 8: case 9:return true; default:return false;
}
return CanPedSayGlobalContext(context);
}

// 0x4f08f0
bool CAEPedSpeechAudioEntity::GetVoiceAndTypeFromModel(int model) {
    CPedModelInfo* mi = (CPedModelInfo*)gModelInfos[model]; // a ped model (IncrementVoice below)
    short type = mi->GetAudioPedType();
    this->m_PedAudioType = type;
    if (this->m_PedAudioType < 0 || this->m_PedAudioType >= 6) return false;
    if (type == 5) {
        int bank = mi->m_nKey;
        return Func_4ef030(bank);
    }
    short voice = mi->GetNextVoice();
    this->m_VoiceID = voice;
    if (voice < 0) return false;
    mi->IncrementVoice();
    return true;
}

// the sound to say for phrase s (its index in the voice's range, -1 none): bank (+0xa6) and sfx (+0xa4)
// from the voice type's table, avoiding the 0x96 most recently said ones where it can
// 0x4f0950
short CAEPedSpeechAudioEntity::GetSoundAndBankIDs(short s, short* outPhrase) {
    if ((unsigned short)s > 0x167 || this->m_PedAudioType < 0 || this->m_PedAudioType >= 6) return -1;
    short phrase = GetSpecificSpeechContext(s, this->m_PedAudioType);
    if (phrase < 0) return -1;
    *outPhrase = phrase;
    unsigned short first, last;
    if ((unsigned short)(s - 340) <= 0x12) {
        short k = 0;
        if (this->m_PedAudioType != 2) k = (this->m_IsFemale == 0) + 1;
        this->m_BankID = gSpecialBanks_936688[k];
        first = gSpecialSfx_936690[phrase][k][0];
        last = gSpecialSfx_936690[phrase][k][1];
        if (first == 0xffff) return -1;
    } else {
        switch (this->m_PedAudioType) {
            case 0:
                if ((unsigned short)phrase > 0x67) return -1;
                this->m_BankID = gGenBanks[this->m_VoiceID];
                first = gGenSfx[phrase][this->m_VoiceID][0];
                last = gGenSfx[phrase][this->m_VoiceID][1];
                if (gGenSfx[phrase][this->m_VoiceID][0] == 0xff) return -1;
                break;
            case 1:
                if ((unsigned short)phrase > 0x22) return -1;
                this->m_BankID = gEmgBanks_92a678[this->m_VoiceID];
                first = gEmgSfx[phrase][this->m_VoiceID][0];
                last = gEmgSfx[phrase][this->m_VoiceID][1];
                if (first == 0xffff) return -1;
                break;
            case 2: {
                if ((unsigned short)phrase > 0x6f) return -1;
                short mood = GetCurrentCJMood();
                short col = GetVoiceForMood(mood);
                while (mood != 5 && gPlayerSfx[phrase][col][0] == -1) {
                    mood = GetNextMoodToUse(mood);
                    col = GetVoiceForMood(mood);
                }
                this->m_BankID = gPlayerBanks[col];
                first = gPlayerSfx[phrase][col][0];
                last = gPlayerSfx[phrase][col][1];
                if (first == 0xffff) return -1;
                break;
            }
            case 3:
                if ((unsigned short)phrase > 0x70) return -1;
                this->m_BankID = gGangBanks[this->m_VoiceID];
                first = gGangSfx[phrase][this->m_VoiceID][0];
                last = gGangSfx[phrase][this->m_VoiceID][1];
                if (first == 0xffff) return -1;
                break;
            case 4:
                if ((unsigned short)phrase > 0x78) return -1;
                this->m_BankID = gGfdBanks_91f8e4[this->m_VoiceID];
                first = gGfdSfx[phrase][this->m_VoiceID][0];
                last = gGfdSfx[phrase][this->m_VoiceID][1];
                if (first == 0xffff) return -1;
                break;
            default: return -1;
        }
    }
    int base = (short)first;
    int range = (short)last - base;
    short r = (short)RandomTrackIndex(0, range);
    int count = range + 1;
    short tries = count < 0x14 ? (short)count : 0x14;
    short cand[0x14][2];
    short i = 0, j = 0;
    for (; i < tries; i++) {
        if (j == 0x96) break;
        short sfx = (short)((r + i) % count + first);
        this->m_SoundID = sfx;
        cand[i][0] = sfx;
        for (j = 0; j < 0x96; j++) {
            if (sfx == gPhraseMemory[j][0] && this->m_BankID == gPhraseMemory[j][1]) {
                cand[i][1] = j;
                break;
            }
        }
    }
    if (i == tries && j != 0x96) {
        short best = 0;
        for (short k = 0; k < tries; k++) {
            if (best < cand[k][1]) {
                cand[0][0] = cand[k][0];
                best = cand[k][1];
            }
        }
        this->m_SoundID = cand[0][0];
    }
    for (short k = 0x95; k > 0; k--) {
        gPhraseMemory[k][0] = gPhraseMemory[k - 1][0];
        gPhraseMemory[k][1] = gPhraseMemory[k - 1][1];
    }
    gPhraseMemory[0][0] = this->m_SoundID;
    gPhraseMemory[0][1] = this->m_BankID;
    return this->m_SoundID - base;
}

// the slot's sound plays: at the ped (or frontend), the slot set playing (5); the ped's task 3 told
// (except for 0x151 / 0x152); a refused sound frees the slot
// 0x4f0d20
void CAEPedSpeechAudioEntity::PlayLoadedSound() {
    CVector front(0.0f, 1.0f, 0.0f);
    CAESound sound;
    CPlaceable *ped = (CPlaceable *)m_Entity;
    if (ped) {
        CVector *pos = ped->m_matrix ? &ped->m_matrix->pos : (CVector *)&ped->m_placement;
        if (this->m_IsFrontend) {
            sound.Initialise(this->m_speechSlot + 20, this->m_SoundID, this, front, gSpeechDefaultVolume, 1.0f, 1.0f, 1.0f,
                             false, 0, 0.0f, 0);
            sound.m_Flags = 0x307;
        } else {
            sound.Initialise(this->m_speechSlot + 20, this->m_SoundID, this, *pos, this->m_EventVolume, 1.0f, 1.0f,
                             1.0f, false, 0, 0.0f, 0);
            sound.m_Flags = 6;
            sound.m_RollOffFactor = gVehicleAudioRadioDriver ? gSpeechRollOffWithRadioDriver : gSpeechRollOffWithoutRadioDriver;
        }
        if (this->m_IsForcedAudible)
            sound.m_Volume = gSpeechDefaultVolume;
        CAESound *s = AESoundManager.RequestNewSound(&sound);
        this->m_pSound = s;
        if (s) {
            gSpeechSlots[this->m_speechSlot].SetSound(s);
            gSpeechSlots[this->m_speechSlot].SetStatus(5);
            if (this->m_LastGCtx != 0x152 && this->m_LastGCtx != 0x151) {
                CPedIntelligence *intelligence = ((CPed *)m_Entity)->m_intelligence;
                ((CTaskComplexFacial *)intelligence->GetTaskManager()->GetTaskSecondary(3))
                    ->SetRequest(7, 0xaf0, -1, 0);
            }
        } else {
            ClearSlot_4ef(&gSpeechSlots[this->m_speechSlot]);
            this->m_IsPlayingSpeech = 0;
            if (this->m_PedAudioType == 2)
                gAPlayerSpeaking = 0;
            this->m_speechSlot = -1;
        }
    }
}

// the speech slot for phrase s: in a conversation the participant's reserved one (state 4), else the
// next free one (-1 when none, or s may not be said again yet)
// 0x4f0fb0
short CAEPedSpeechAudioEntity::CanWePlayGlobalSpeechContext(short s) {
    short slot = -1;
    if (gPedConversationHappening) {
        switch (s) {
            case 0xd:
            case 0xf:
            case 0x7d:
            case 0x7e:
            case 0x7f: break;
            default:
                if ((unsigned short)(s - 340) > 0x12) {
                    if (this == &gConversationPed1->m_speechAudio) slot = gConversationPedSlot1;
                    else if (this == &gConversationPed2->m_speechAudio) slot = gConversationPedSlot2;
                    if (slot != -1) {
                        if (gSpeechSlots[slot].Status != 4) return -1;
                        return slot;
                    }
                }
        }
    }
    if (gPlayerConversationHappening) {
        switch (s) {
            case 0xd:
            case 0xf:
            case 0x7d:
            case 0x7e:
            case 0x7f: break;
            default:
                if ((unsigned short)(s - 340) > 0x12) {
                    if (this == &gPlayerConversationPed->m_speechAudio) slot = gConversationPedSlot1;
                    if (slot != -1) {
                        if (gSpeechSlots[slot].Status != 4) return -1;
                        return slot;
                    }
                }
        }
    }
    {
        short i, k;
        for (i = 0; i < 5; i++) {
            k = (short)((i + gNextSpeechSlot) % 5);
            if (gSpeechSlots[k].Status == 0) break;
        }
        if (i == 5) return -1;
        gNextSpeechSlot = (short)((k + 1) % 5);
        if ((unsigned short)s <= 0x167) {
            short index = s - 340;
            unsigned t;
            if (s >= 0x154 && s <= 0x166) t = m_ContextNextPlayTimes[index];
            else t = gGlobalSpeechContextNextPlayTime[s];
            if (gTimeMs < t) return -1;
        }
        return k;
    }
}

// Inline eligibility check retains the original early return layout for matching.
static inline bool CanStartPedlessSpeech(CAEPedlessSpeechAudioEntity* self, CPed* entity) {
    return entity && !gAllSpeechDisabled && !self->m_IsSpeechForScriptsDisabled;
}

// the pedless entity says phrase s (event 0x34, sounds 0xad..0xaf) attached to an entity near the camera
// 0x4f12f0
short CAEPedlessSpeechAudioEntity::AddSayEvent(int ev, int s, CPed* e, int delay, float probability, int force,
                                               char flag, char frontend) {
    if (!this->m_IsInitialized) return -1;
    if (!CanStartPedlessSpeech(this, e)) return -1;
    if (gCamera.m_WideScreenOn && !((CAEPedSpeechAudioEntity*)this)->IsGlobalContextPain((short)s)) return -1;
    if (CGameLogic::GameState == 2 || !RandomBool(probability) || ev != 0x34) return -1;
    if ((this->m_IsSpeechDisabled && !(char)force) || this->m_IsPlayingSpeech) return -1;
    switch ((short)s) {
    case 0xad: case 0xae: case 0xaf: break;
    default: return -1;
    }
    this->m_PedAudioType = 4;
    this->m_VoiceID = 0xa;
    if (!IsGlobalContextImportantForStreaming((short)s) && !flag && !frontend) {
        if ((char)IsVeryBusy()) return -1;
    } else if (gNumRequests > 0xf && gVehicleAudioRadioDriver) return -1;
    CPlaceable* ent = (CPlaceable*)e;
    CVector* cam = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    CVector* p = ent->m_matrix ? &ent->m_matrix->pos : (CVector*)&ent->m_placement;
    CVector t;
    t.x = p->x - cam->x;
    t.y = p->y - cam->y;
    t.z = p->z - cam->z;
    CVector d = t;
    if (d.MagnitudeSqr() > 3600.0) return -1;
    unsigned short slot = (unsigned short)CanWePlayGlobalSpeechContext((short)s);
    if (slot > 4) return -1;
    short phrase;
    short n = GetSoundAndBankIDs((short)s, &phrase);
    if (n < 0) return -1;
    CEntity** ref = &this->m_AttachedTo;
    if (*ref) {
        (*ref)->CleanUpOldReference(ref);
        *ref = 0;
    }
    *ref = (CEntity*)e;
    ((CEntity*)e)->RegisterReference(ref);
    SetNextPlayTime((short)s);
    force = gFrontendVolumes[0x34];
    this->m_IsFrontend = frontend;
    this->m_EventVolume = (float)force;
    this->m_IsForcedAudible = flag;
    this->m_speechSlot = slot;
    this->m_IsPlayingSpeech = 1;
    this->m_LastGCtx = (short)s;
    LoadAndPlaySpeech(delay);
    return n;
}

// audio4S: what the ped says (event 0x34 only)
static bool HighPrio_4f17(CAEPedSpeechAudioEntity* e, short s) {
    return (unsigned short)(s - 340) <= 0x12 || e->Func_4ef4c0(s);
}

// the ped's voice: type (model info +0x3c: 0..4 by the model's voice range +0x42, 5 by the model's
// name key), flag +0x96 for voice types 5 / 0x16 (model +0x28); +0x90 set when the ped can speak

// the ped weapon audio entity's update: the chainsaw (weapon 0x25 in hand, on foot, no task) its
// own sound, else the generic one

// 0x4f1760
short CAEPedSpeechAudioEntity::AddSayEvent(int a0, short a1, int a2, float a3, char a4, char a5, char a6) {
    a2 += g_bf1248;
    if (!this->m_IsInitialized) return -1;
    if (gAllSpeechDisabled) return -1;
    if (this->m_IsSpeechForScriptsDisabled) return -1;
    if (gCamera.m_WideScreenOn && !IsGlobalContextPain(a1)) return -1;
    if (CGameLogic::GameState == 2) return -1;
    if (a1 == 0x2d) {
#ifdef GTA_PORT
        // Port: ped chat could start only every 64 frames, 5.5x more often at 165 fps (docs/fps S8). The window opens
        // when a counter of 30 fps frames is a multiple of 64 (m_FrameCounter itself at 30 fps or slower); all peds
        // still roll in the same open frame. Statics, as the frame counter is global: the result is per frame.
        static unsigned s_chatFrame30;
        static unsigned s_chatLastFrame = ~0u;
        static bool s_chatOpen;
        if (CTimer::m_FrameCounter != s_chatLastFrame) {
            s_chatLastFrame = CTimer::m_FrameCounter;
            if (PortK() == 1.0f) {
                s_chatFrame30 = CTimer::m_FrameCounter;
                s_chatOpen = !(s_chatFrame30 & 0x3f);
            } else if (Port30Tick()) {
                ++s_chatFrame30;
                s_chatOpen = !(s_chatFrame30 & 0x3f);
            } else {
                s_chatOpen = false;
            }
        }
        if (!s_chatOpen) return -1;
#else
        if ((CTimer::m_FrameCounter & 0x3f)) return -1;
#endif
        if (gPedConversationHappening) return -1;
        if (gPlayerConversationHappening) return -1;
    } else if (a1 == 0x165 && 0.5f > gUnderWaterness) return -1;
    if (!RandomBool(a3)) return -1;
    if (a0 != 0x34) return -1;
    if (this->m_IsSpeechDisabled && !a4) return -1;
    if (!((unsigned short)(a1 - 340) <= 0x12 || Func_4ef4c0(a1))) {
        if (this->m_IsPlayingSpeech) return -1;
    } else if (this->m_IsPlayingSpeech) {
        short cur = gSpeechSlots[m_speechSlot].GlobalContext;
        if (HighPrio_4f17(this, cur) && cur != 0x166) return -1;
        StopCurrentSpeech();
    }
    CPed* ped = (CPed*)this->m_Entity;
    if (!ped->IsAlive() && (unsigned short)(a1 - 340) > 0x12) return -1;
    if (!IsGlobalContextImportantForStreaming(a1) && !a5 && !a6) {
        if ((char)IsVeryBusy()) return -1;
    } else if (gNumRequests > 0xf && gVehicleAudioRadioDriver) return -1;
    if (this->m_PedAudioType == 2) {
        if (gAPlayerSpeaking && !this->m_IsPlayingSpeech && this->m_Entity == (CPed*)FindPlayerPed(0)) return -1;
        if (this->m_Entity != (CPed*)FindPlayerPed(0)) return -1;
    }
    CVector* c = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    ped = (CPed*)this->m_Entity;
    CVector* p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement.x;
    CVector t;
    t.x = p->x - c->x;
    t.y = p->y - c->y;
    t.z = p->z - c->z;
    CVector dv = t;
    if (dv.MagnitudeSqr() > 1600.0) return -1;
    unsigned short slot;
    if (this->m_PedAudioType == 2) {
        if (gTimeMs < GetNextPlayTime(a1)) return -1;
        slot = 5;
    } else {
        slot = (unsigned short)CanWePlayGlobalSpeechContext(a1);
        if (slot > 4) return -1;
    }
    short phrase;
    short snd = GetSoundAndBankIDs(a1, &phrase);
    if (snd < 0) return -1;
    SetNextPlayTime(a1);
    this->m_IsForcedAudible = a5;
    this->m_IsFrontend = a6;
    this->m_EventVolume = (float)gFrontendVolumes[0x34];
    ped = (CPed*)this->m_Entity;
    if (ped->m_pVehicle && (ped->m_nPedFlags & 0x100) &&
        FindVehicleOfPlayer() == (void*)((CPed*)this->m_Entity)->m_pVehicle && a1 != 0x151)
        this->m_IsFrontend = 1;
    if (this->m_PedAudioType == 2) this->m_EventVolume = this->m_EventVolume + gPlayerSpeechVolumeBoost;
    this->m_speechSlot = slot;
    this->m_IsPlayingSpeech = 1;
    if (this->m_PedAudioType == 2) gAPlayerSpeaking = 1;
    this->m_LastGCtx = a1;
    this->m_EventVolume = GetSpeechContextVolumeOffset(a1) + this->m_EventVolume;
    LoadAndPlaySpeech(a2);
    return snd;
}

// 0x4f1af0
void CAEPedSpeechAudioEntity::Initialise(CPed* ped) {
    this->m_Entity = ped;
    this->m_EventVolume = -100.0f;
    this->m_pSound = 0;
    this->m_LastGCtx = -1;
    this->m_IsFemale = 0;
    for (int o = 0; o < 19; o++) this->m_ContextNextPlayTimes[o] = 0;
    this->m_IsPlayingSpeech = 0;
    this->m_IsSpeechDisabled = 0;
    this->m_IsSpeechForScriptsDisabled = 0;
    this->m_IsFrontend = 0;
    this->m_IsForcedAudible = 0;
    int model = m_Entity->m_modelIndex;
    if (model >= 0 && GetVoiceAndTypeFromModel(model) && GetSexFromModel(model)) m_IsInitialized = 1;
}

// 0x4f1c60
bool CAEPedSpeechAudioEntity::CanPedHoldConversation() { return CanPedSayGlobalContext(0xa9); }

// 0x4ee160
CAEPedSpeechSlot::~CAEPedSpeechSlot() {}

// 0x4ee170
void CAEPedSpeechSlot::Reset() {
    Status = 0;
    AudioEntity = 0;
    Sound = 0;
    StartPlaybackTime = 0;
    SoundID = -1;
    SoundBankID = -1;
    GlobalContext = -1;
    PedAudioType = -1;
    ReservedForPedConversation = 0;
    ReservedForPlayerConversation = 0;
    ForceAudible = 0;
}

// Slot status getter is defined inline beside its proven field.
// 0x4ee1a0 target: ?GetStatus@CAEPedSpeechSlot@@QAEFXZ

// 0x4ee1b0
void CAEPedSpeechSlot::SetStatus(short a0) { Status = a0; }

// 0x4ee1d0
void CAEPedSpeechSlot::SetAudioEntity(CAEPedSpeechAudioEntity* a0) { AudioEntity = a0; }

// 0x4ee1e0
void CAEPedSpeechSlot::SetSound(CAESound* a0) { Sound = a0; }

// 0x4ee200
void CAEPedSpeechSlot::SetSoundID(short a0) { SoundID = a0; }

// 0x4ee220
void CAEPedSpeechSlot::SetSoundBankID(short a0) { SoundBankID = a0; }

// 0x4ee240
void CAEPedSpeechSlot::SetStartPlaybackTime(int a0) { StartPlaybackTime = a0; }

// 0x4ee260
void CAEPedSpeechSlot::SetGlobalContext(short a0) { GlobalContext = a0; }

// 0x4ee270
void CAEPedSpeechSlot::SetPedAudioType(short a0) { PedAudioType = a0; }

// 0x4ee290
void CAEPedSpeechSlot::SetForceAudible(char a0) { ForceAudible = a0; }

// 0x4ee2b0
void CAEPedSpeechSlot::SetReservedForPedConversation(char a0) { ReservedForPedConversation = a0; }

// 0x4ee2d0
void CAEPedSpeechSlot::SetReservedForPlayerConversation(char a0) { ReservedForPlayerConversation = a0; }
