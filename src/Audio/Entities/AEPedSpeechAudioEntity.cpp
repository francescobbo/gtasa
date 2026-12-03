#include "AEPedSpeechSlot.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include <string.h>
#include "DraftArg.h"
#include "Matrix.h"
#include "TaskMgr.h"
#include "Task.h"
#include "Ped.h"
#include "AEAudioEntity.h"
extern char g_bf0a16; // 0xbf0a16


// ---- merged from the exe bring-up (build/exe/pending) ----
int RandomTrackIndex(int lo, int hi); // 0x4e4240: random in [lo, hi]
extern int g_c0fd74;             // 0xc0fd74
extern int g_bf0ca8[0x168];      // 0xbf0ca8
extern int g_bf0a20;             // 0xbf0a20

#define ED(o) (*(int*)((char*)this + (o)))

// 0x4ee2e0 target: ??1CAEPedSpeechAudioEntity@@QAE@XZ

// 0x168 timers, each 3..7 s from now
struct CHardware_4ee5 { bool IsSoundLoaded(int a0, int a1, int a2); }; // 0x4e3360
extern CHardware_4ee5 gHardware_4ee5;  // 0xbd6f60
extern char gSpeechSlots_bf1258[6 * 0x1c]; // 0xbf1258 (state +0, entity +4, sound +0xc, bank +0xe, time +0x10, a flag +0x18)
extern unsigned gTimeInMs_4ee5;       // 0xc0fd74
extern char g_bf0a12;                 // 0xbf0a12
// the 6 speech slots: a requested sound (state 1) waits until its bank slot (0x14 + i) has it loaded,
// then (state 2) until its time, when its entity (vtable +0xc) plays it; 0xbf0a12 is set while a
// flagged slot is playing (states 3 / 5)
// 0x4ee550
void CAEPedSpeechAudioEntity::Service() {
    char any = 0;
    for (short i = 0; i <= 5; i++) {
        char* s = gSpeechSlots_bf1258 + i * 0x1c;
        short& st = *(short*)s;
        if (st == 1) {
            if (gHardware_4ee5.IsSoundLoaded(*(short*)(s + 0xe), *(short*)(s + 0xc), i + 0x14)) {
                st = 2;
                goto due;
            }
        }
        if (st == 2) {
        due:
            if (gTimeInMs_4ee5 >= *(unsigned*)(s + 0x10)) {
                void* e = *(void**)(s + 4);
                if (e) {
                    ((void(__thiscall*)(void*))(*(void***)e)[3])(e);
                } else {
                    st = 0;
                    continue;
                }
            }
        }
        if ((st == 5 || st == 3) && s[0x18])
            any = 1;
    }
    g_bf0a12 = any;
}

// 0x4ee5f0
void CAEPedSpeechAudioEntity::Reset() {
    for (int i = 0; i < 0x168; i++)
        g_bf0ca8[i] = g_c0fd74 + RandomTrackIndex(3000, 7000);
    g_bf0a20 = 0;
}

extern const char* gPedVoiceTypes_9382d8[6]; // 0x9382d8: PED_TYPE_GEN, _EMG, _PLAYER, _GANG, _GFD, _SPC
// speech voice type from its name (-1 if unknown)
// 0x4eeb20
int FindVoiceType_4eeb20(const char* name) {
    int i = 0;
    for (;;) {
        if (!strcmp(name, gPedVoiceTypes_9382d8[i]))
            return i;
        if (++i > 5)
            return -1;
    }
}

extern char gVoicesGen_91e890[][0x14];    // 0x91e890
extern char gVoicesEmg_92a2e0[][0x14];    // 0x92a2e0
extern char gVoicesPlayer_92bf80[][0x14]; // 0x92bf80
extern char gVoicesGang_92e3e8[][0x14];   // 0x92e3e8
extern char gVoicesGfd_934360[][0x14];    // 0x934360
// voice index of a name within the voice type's table (-1 if unknown)
// 0x4eeb80
int FindVoice_4eeb80(const char* name, short type) {
    char (*t)[0x14];
    int n;
    switch (type) {
    case 0: t = gVoicesGen_91e890; n = (0x91f8e4 - 0x91e890) / 0x14; break;
    case 1: t = gVoicesEmg_92a2e0; n = (0x92a678 - 0x92a2e0) / 0x14; break;
    case 2: t = gVoicesPlayer_92bf80; n = (0x92c110 - 0x92bf80) / 0x14; break;
    case 3: t = gVoicesGang_92e3e8; n = (0x92e7f8 - 0x92e3e8) / 0x14; break;
    case 4: t = gVoicesGfd_934360; n = (0x9344c8 - 0x934360) / 0x14; break;
    default: return -1;
    }
    for (int i = 0; i < n; i++)
        if (!strcmp(name, t[i]))
            return i;
    return -1;
}

// 0x4eed40
void DisableAllPedSpeech() { g_bf0a16 = 1; }

// 0x4eed50
void EnableAllPedSpeech() { g_bf0a16 = 0; }

// 0x4eede0
char CAEPedSpeechAudioEntity::GetPedTalking() {
    if (!*((char*)this + 0x90)) {
        return 0;
    }
    return *((char*)this + 0x98);
}

// 0x4eee00
void CAEPedSpeechAudioEntity::EnablePedSpeech() {
    if (*((char*)this + 0x90)) {
        *((char*)this + 0x99) = 0;
    }
}

// 0x4eee20
void CAEPedSpeechAudioEntity::EnablePedSpeechForScriptSpeech() {
    if (*((char*)this + 0x90)) {
        *((char*)this + 0x9a) = 0;
    }
}

struct CSlot_4eee { void Func_4ee170(); };            // 0x4ee170
struct CAESound_4eee { void Func_4fb700(); };         // 0x4fb700
extern char g_bf0a13;                                 // 0xbf0a13
// stops what the ped is saying: its talk task (secondary task 3) ends, a playing slot (state 5)
// loses its sound, the slot is released (0x4ee170) or reset
// 0x4eee40
void CAEPedSpeechAudioEntity::StopCurrentSpeech() {
    char* d = (char*)this;
    if (!*((char*)this + 0x90) || !*((char*)this + 0x98))
        return;
    char* ped = (*(char **)&this->m_Entity);
    if (*(char**)(ped + 0x47c)) {
        CTaskMgr* tm = (CTaskMgr*)(*(char**)(ped + 0x47c) + 4);
        if (tm->GetTaskPrimary(3))
            ((CTaskComplexFacial*)((CTask*)((CTaskMgr*)(*(char**)((*(char **)&this->m_Entity) + 0x47c) + 4))->GetTaskPrimary(3)))->StopAll();
    }
    char* s = gSpeechSlots_bf1258 + (*(short*)&this->field_7c[44]) * 0x1c;
    if (*(short*)s == 5) {
        if ((*(CAESound_4eee **)&this->field_7c[36]))
            ((*(CAESound_4eee **)&this->field_7c[36]))->Func_4fb700();
        (*(void **)&this->field_7c[36]) = 0;
    }
    s = gSpeechSlots_bf1258 + (*(short*)&this->field_7c[44]) * 0x1c;
    if (!s[0x19]) {
        if (!s[0x1a])
            ((CSlot_4eee*)s)->Func_4ee170();
        else {
            ((CSlot_4eee*)s)->Func_4ee170();
            (gSpeechSlots_bf1258 + (*(short*)&this->field_7c[44]) * 0x1c)[0x1a] = 1;
            *(short*)(gSpeechSlots_bf1258 + (*(short*)&this->field_7c[44]) * 0x1c) = 4;
        }
    } else {
        *(short*)s = 0;
        *(short*)(s + 0xc) = -1;
        *(short*)(s + 0xe) = -1;
        *(short*)(s + 0x14) = -1;
        *(short*)(s + 0x16) = -1;
        *(int*)(s + 4) = 0;
        *(int*)(s + 8) = 0;
        *(int*)(s + 0x10) = 0;
        *(short*)(s + 0x18) = 0;
        (gSpeechSlots_bf1258 + (*(short*)&this->field_7c[44]) * 0x1c)[0x19] = 1;
        *(short*)(gSpeechSlots_bf1258 + (*(short*)&this->field_7c[44]) * 0x1c) = 4;
    }
    *((char*)this + 0x98) = 0;
    if ((*(short*)&this->field_7c[22]) == 2)
        g_bf0a13 = 0;
    (*(short*)&this->field_7c[44]) = -1;
}

// 0x4eefe0
short CAEPedSpeechAudioEntity::GetAllocatedVoice() { return (*(short*)&this->field_7c[24]); }

unsigned HashKeyUpper(const char* s);   // 0x54d090
extern char gSpeechModelNames_936798[0x2d][0x14]; // 0x936798 model names with a fixed voice
struct CSpeechModelVoice_4ef { unsigned short voice, type; unsigned char b; char pad; };
extern CSpeechModelVoice_4ef gSpeechModelVoices_936b28[0x2d]; // 0x936b28
// the model's fixed voice (by name hash): voice type +0x92, voice +0x94, +0x96
// 0x4ef030
bool CAEPedSpeechAudioEntity::Func_4ef030(int modelKey) {
    short i;
    for (i = 0; i < 0x2d; i++)
        if (HashKeyUpper(gSpeechModelNames_936798[i]) == (unsigned)modelKey)
            break;
    if (i == 0x2d)
        return false;
    CSpeechModelVoice_4ef& v = gSpeechModelVoices_936b28[i];
    if (v.voice == 0xffff || v.type == 0xffff)
        return false;
    char* d = (char*)this;
    (*(unsigned short*)&this->field_7c[22]) = v.type;
    (*(unsigned short*)&this->field_7c[24]) = v.voice;
    (*(unsigned short*)&this->field_7c[26]) = v.b;
    return true;
}

// records of 8 shorts: the sound (0xffff ends), then its row per voice type
extern unsigned short gSpeechRows_936c38[][8]; // 0x936c38
// the sound's row in the voice type's table, -1 for none
// 0x4ef330
short __stdcall GetSpecificSpeechContext(unsigned short s, unsigned short type) {
    if (s > 0x167 || type > 5)
        return -1;
    short i = 0;
    while (gSpeechRows_936c38[i][0] != 0xffff && gSpeechRows_936c38[i][0] != s)
        i++;
    if (gSpeechRows_936c38[i][0] == 0xffff)
        return -1;
    return (short)gSpeechRows_936c38[i][1 + (short)type];
}

// 0x4ef3d0
bool CAEPedSpeechAudioEntity::IsGlobalContextImportantForStreaming(short s) {
    unsigned short v = (*(unsigned short*)&this->field_7c[22]);
    if (v == 4 || v == 2)
        return true;
    switch (s) {
    case 13: case 15:
    case 48: case 49: case 50: case 51: case 52: case 53: case 54: case 55: case 56: case 57: case 58: case 59:
    case 60: case 61: case 62: case 63: case 64:
    case 125: case 126: case 127:
    case 161: case 162: case 163: case 164: case 165: case 166: case 167: case 168: case 169: case 170: case 171:
        return true;
    }
    return false;
}

// 0x4ef4c0
bool CAEPedSpeechAudioEntity::Func_4ef4c0(short s) {
    switch (s) {
    case 13: case 15: case 125: case 126: case 127:
        return true;
    }
    return false;
}

// can this voice say sound `s` here (the player voices 2 and 4 always; others only 0xd, 0xf, 0x74)?
// 0x4ef570
bool CAEPedSpeechAudioEntity::IsGlobalContextPain(short s) {
    unsigned short v = (*(unsigned short*)&this->field_7c[22]);
    if (v == 4 || v == 2)
        return true;
    return s == 0xd || s == 0xf || s == 0x74;
}


#include "AESound.h"
extern float gSpeechVolFrontend_9382bc; // 0x9382bc (3.0)
extern float gSpeechVolPositioned_938308; // 0x938308 (12.0)
extern float gSpeech_938304;              // 0x938304 (3.5, the positioned sound's +0x18)
// the slot's reset (0x4ee170's body, which these inline)
static inline void ClearSlot_4ef(char* s) {
    *(short*)s = 0;
    *(short*)(s + 0xc) = -1;
    *(short*)(s + 0xe) = -1;
    *(int*)(s + 4) = 0;
    *(int*)(s + 8) = 0;
    *(int*)(s + 0x10) = 0;
    *(short*)(s + 0x14) = -1;
    *(short*)(s + 0x19) = 0;
    s[0x18] = 0;
    *(short*)(s + 0x16) = -1;
}
// the entity the pedless speech is attached to (+0x114, a registered reference); its position
static inline CVector* EntityPos_4ef(char* e) {
    char* m = *(char**)(e + 0x14);
    return m ? (CVector*)(m + 0x30) : (CVector*)(e + 4);
}

// the sound's callback: finished (play position -1) frees the slot and the voice, else the slot is
// playing (5) and an event-0x34 sound follows the entity unless frontend (+0x9b)
// 0x4efc30
void CAEPedlessSpeechAudioEntity::UpdateParameters(int a0, int a1) {
    char* d = (char*)this;
    CAESound* sound = (CAESound*)a0;
    char* s = gSpeechSlots_bf1258 + (*(short*)&this->field_7c[44]) * 0x1c;
    if ((short)a1 == -1) {
        d[0x98] = 0;
        ClearSlot_4ef(s);
        (*(short*)&this->field_7c[40]) = -1;
        (*(short*)&this->field_7c[42]) = -1;
        (*(int*)&this->field_7c[36]) = 0;
        (*(short*)&this->field_7c[44]) = -1;
        d[0x9c] = 0;
    } else {
        *(short*)s = 5;
        if (!d[0x9b] && sound->m_Event == 0x34) {
            char* e = (*(char **)&this->pad_100[20]);
            if (e) {
                CVector p = *EntityPos_4ef(e);
                sound->SetPosition(p);
            }
        }
    }
}

// 0x4efd50
void CAEPedlessSpeechAudioEntity::Initialise() {
    (*(int*)&this->m_Entity) = 0;
    (*(float*)&this->field_7c[48]) = -100.0f;
    (*(int*)&this->pad_100[20]) = 0;
    (*(int*)&this->field_7c[36]) = 0;
    (*(short*)&this->field_7c[52]) = -1;
    for (int o = 0xb4; o <= 0xfc; o += 4)
        ED(o) = 0;
    (*(int*)&this->field_7c[28]) = 0;
    *((char*)this + 0x9c) = 0;
    (*(short*)&this->field_7c[22]) = 4;
    (*(short*)&this->field_7c[26]) = 0;
    *((char*)this + 0x90) = 1;
}

// stops the speech: a playing slot (5) loses its sound, the slot is reset
// 0x4efe20
void CAEPedSpeechAudioEntity::StopCurrentSpeechAndClearSlot() {
    char* d = (char*)this;
    if (!*((char*)this + 0x90) || !*((char*)this + 0x98))
        return;
    if (*(short*)(gSpeechSlots_bf1258 + (*(short*)&this->field_7c[44]) * 0x1c) == 5) {
        if ((*(CAESound **)&this->field_7c[36]))
            ((*(CAESound **)&this->field_7c[36]))->StopSoundAndForget();
        (*(void **)&this->field_7c[36]) = 0;
    }
    ClearSlot_4ef(gSpeechSlots_bf1258 + (*(short*)&this->field_7c[44]) * 0x1c);
    *((char*)this + 0x98) = 0;
    (*(short*)&this->field_7c[44]) = -1;
}

// no sounds, voice slots -1 (fields by offset; the base ctor clears +0x10)
// 0x4efed0
CAEPedSpeechAudioEntity::CAEPedSpeechAudioEntity() {
    char* b = (char*)this;
    (*(float*)&this->field_7c[48]) = -100.0f;
    b[0x90] = 0;
    (*(short*)&this->field_7c[28]) = 0;
    b[0x9a] = 0;
    (*(int*)&this->m_Entity) = 0;
    (*(int*)&this->field_7c[36]) = 0;
    (*(short*)&this->field_7c[22]) = 0;
    (*(short*)&this->field_7c[40]) = -1;
    (*(short*)&this->field_7c[42]) = -1;
    (*(short*)&this->field_7c[44]) = -1;
    (*(short*)&this->field_7c[52]) = -1;
}

extern char g_bf0a1a;                       // 0xbf0a1a a conversation is on
extern char g_bf0a17;                       // 0xbf0a17
extern void* g_bf0a48;                      // 0xbf0a48 the conversation's two peds
extern void* g_bf0a44;                      // 0xbf0a44
extern CMatrix* gCamMatrix;         // 0xbfc45c
extern CVector gCamPos;           // 0xbfc44c
extern short gConversationSlotSecond_bf0a3c; // 0xbf0a3c
extern short gConversationSlotFirst_bf0a40; // 0xbf0a40

// 0x4ee630
bool Func_4ee630() {
    short first = -1;
    for (short i = 0; i < 5; ++i) {
        char* slot = gSpeechSlots_bf1258 + i * 0x1c;
        if (*(short*)slot)
            continue;
        if (first < 0) {
            first = i;
            continue;
        }
        char* firstSlot = gSpeechSlots_bf1258 + first * 0x1c;
        firstSlot[0x19] = 1;
        slot[0x19] = 1;
        *(short*)firstSlot = 4;
        gConversationSlotSecond_bf0a3c = i;
        gConversationSlotFirst_bf0a40 = first;
        *(short*)slot = 4;
        return true;
    }
    return false;
}

extern short gConversationExchanges; // 0xbf0a24
extern short gConversationLines[8]; // 0xbf0a28

static bool UsesAlternateGreeting_4ee880(void* ped) {
    int type = *(int*)((char*)ped + 0x598);
    return type == 0x16 || type == 5;
}

// 0x4ee880
void SetUpConversation() {
    short* lines = gConversationLines;
    for (int i = 0; i < 8; ++i)
        lines[i] = 0;
    lines[0] = UsesAlternateGreeting_4ee880(g_bf0a44) ? 0xa5 : 0xa6;
    lines[1] = UsesAlternateGreeting_4ee880(g_bf0a48) ? 0xa5 : 0xa6;
    int topic = RandomTrackIndex(1, 10);
    switch (topic) {
    case 1: case 2: case 3: case 4: {
        gConversationExchanges = 3;
        bool variant = RandomTrackIndex(0, 1) != 0;
        lines[2] = variant ? 0xab : 0xaa;
        lines[3] = variant ? 0xa2 : 0xa1;
        lines[4] = 0xa9;
        int reply = RandomTrackIndex(0, 2);
        lines[5] = reply == 0 ? 0xa2 : (reply == 1 ? 0xa1 : 0xa3);
        lines[6] = UsesAlternateGreeting_4ee880(g_bf0a44) ? 0xa7 : 0xa8;
        lines[7] = UsesAlternateGreeting_4ee880(g_bf0a48) ? 0xa7 : 0xa8;
        break;
    }
    case 5: case 6: case 7: case 8: {
        gConversationExchanges = 2;
        RandomTrackIndex(0, 1);
        lines[2] = 0xa9;
        int reply = RandomTrackIndex(0, 2);
        lines[3] = reply == 0 ? 0xa2 : (reply == 1 ? 0xa1 : 0xa3);
        lines[4] = UsesAlternateGreeting_4ee880(g_bf0a44) ? 0xa7 : 0xa8;
        lines[5] = UsesAlternateGreeting_4ee880(g_bf0a48) ? 0xa7 : 0xa8;
        break;
    }
    case 9: case 10:
        gConversationExchanges = 1;
        lines[2] = RandomTrackIndex(0, 1) ? 0xab : 0xaa;
        lines[3] = 0xa4;
        break;
    }
}

static float CamDistSq_4f0(char* e) {
    CVector* c = gCamMatrix ? &gCamMatrix->pos : &gCamPos;
    char* m = *(char**)(e + 0x14);
    CVector* p = m ? (CVector*)(m + 0x30) : (CVector*)(e + 4);
    CVector d;
    d.x = p->x - c->x;
    d.y = p->y - c->y;
    d.z = p->z - c->z;
    return d.MagnitudeSqr();
}
// two peds with different voices, both able and not talking, both within 40 of the camera, start a
// conversation
// 0x4f00a0
bool Func_4f00a0(char* a, char* b) {
    if (g_bf0a16)
        return false;
    if (a[0x32e] || a[0x32d])
        return false;
    if (b[0x32e] || b[0x32d] || g_bf0a1a || g_bf0a17)
        return false;
    short vb = ((CAEPedSpeechAudioEntity*)(b + 0x294))->GetAllocatedVoice();
    if (((CAEPedSpeechAudioEntity*)(a + 0x294))->GetAllocatedVoice() == vb)
        return false;
    if (!((CPed*)a)->CanPedHoldConversation_60bcc0() || !((CPed*)b)->CanPedHoldConversation_60bcc0())
        return false;
    if (((CPed*)a)->IsSpeaking() || ((CPed*)b)->IsSpeaking())
        return false;
    if (CamDistSq_4f0(a) > 1600.0)
        return false;
    if (CamDistSq_4f0(b) > 1600.0)
        return false;
    if (!Func_4ee630())
        return false;
    g_bf0a1a = 1;
    g_bf0a48 = a;
    g_bf0a44 = b;
    SetUpConversation();
    return true;
}

static void StopConversationSlot_4f0(short& index) {
    char* slot = gSpeechSlots_bf1258 + index * 0x1c;
    short state = *(short*)slot;
    if (state > 0 && (state <= 3 || state == 5))
        (*(CAEPedSpeechAudioEntity**)(slot + 4))->StopCurrentSpeech();
    ClearSlot_4ef(gSpeechSlots_bf1258 + index * 0x1c);
}

// 0x4f0270
void Func_4f0270() {
    if (!g_bf0a1a)
        return;
    if (gConversationSlotFirst_bf0a40 >= 0 && gConversationSlotSecond_bf0a3c >= 0) {
        StopConversationSlot_4f0(gConversationSlotFirst_bf0a40);
        StopConversationSlot_4f0(gConversationSlotSecond_bf0a3c);
        g_bf0a48 = 0;
        g_bf0a44 = 0;
        gConversationSlotFirst_bf0a40 = -1;
        gConversationSlotSecond_bf0a3c = -1;
    }
    g_bf0a1a = 0;
}

// the entity's speech stopped and its voice cleared (vtable slot 2)
// 0x4f0680
void CAEPedSpeechAudioEntity::Terminate() {
    char* d = (char*)this;
    ((CAEPedSpeechAudioEntity*)this)->StopCurrentSpeech();
    (*(float*)&this->field_7c[48]) = -100.0f;
    (*(int*)&this->m_Entity) = 0;
    d[0x90] = 0;
    (*(short*)&this->field_7c[28]) = 0;
    d[0x9a] = 0;
    (*(int*)&this->field_7c[36]) = 0;
    (*(short*)&this->field_7c[22]) = -1;
    (*(short*)&this->field_7c[24]) = -1;
    (*(short*)&this->field_7c[40]) = -1;
    (*(short*)&this->field_7c[42]) = -1;
    (*(short*)&this->field_7c[44]) = -1;
}

// 0x4f06f0
void CAEPedSpeechAudioEntity::DisablePedSpeech(short a0) {
    if (*((char*)this + 0x90)) {
        *((char*)this + 0x99) = 1;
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
    if (*((char*)this + 0x90)) {
        *((char*)this + 0x9a) = 1;
        if (a0) {
            StopCurrentSpeech();
            return;
        }
        return;
    } else {
        return;
    }
}

extern unsigned char g_91fab0[]; // 0x91fab0 voice type 0's sounds (0xd1 voices a row, 2 bytes each)
extern unsigned short g_92a710[]; // 0x92a710 type 1's (0x2e a row, 4 bytes each)
extern unsigned short g_92c138[]; // 0x92c138 type 2's (0x14 a row)
extern unsigned short g_92e860[]; // 0x92e860 type 3's (0x34 a row)
// 0x4f0750
bool CAEPedSpeechAudioEntity::CanPedSayGlobalContext(short s) {
    char* d = (char*)this;
    if (!d[0x90])
        return false;
    short type = (*(short*)&this->field_7c[22]);
    short row = GetSpecificSpeechContext(s, type);
    if (row < 0)
        return false;
    int v = (*(short*)&this->field_7c[24]);
    switch (type) {
    case 0:
        return g_91fab0[(row * 0xd1 + v) * 2] != 0xff;
    case 1:
        return g_92a710[(row * 0x2e + v) * 2] != 0xffff;
    case 2:
        return g_92c138[(row * 0x14 + v) * 2] != 0xffff;
    case 3:
        return g_92e860[(row * 0x34 + v) * 2] != 0xffff;
    }
    return false;
}

// 0x4f1230
CAEPedlessSpeechAudioEntity::CAEPedlessSpeechAudioEntity() {}

// 0x4f12a0
void CAEPedlessSpeechAudioEntity::AddScriptSayEvent(int a0, int a1, int a2, int a3, int a4) {}

// 0x4f12b0
short CAEPedlessSpeechAudioEntity::GetAllocatedVoice() { return -1; }

// 0x4f12c0
bool CAEPedlessSpeechAudioEntity::WillPedChatAboutTopic(int a0) { return false; }

// 0x4f12d0
int CAEPedlessSpeechAudioEntity::GetPedType() { return -1; }

// 0x4f12e0
bool CAEPedlessSpeechAudioEntity::IsPedFemaleForAudio() { return false; }

// the speech stopped and its voice cleared, the entity reference dropped (vtable slot 2)
// 0x4f14f0
void CAEPedlessSpeechAudioEntity::Terminate() {
    char* d = (char*)this;
    ((CAEPedSpeechAudioEntity*)this)->StopCurrentSpeechAndClearSlot();
    (*(float*)&this->field_7c[48]) = -100.0f;
    (*(short*)&this->field_7c[24]) = -1;
    (*(short*)&this->field_7c[22]) = -1;
    (*(short*)&this->field_7c[44]) = -1;
    (*(int*)&this->m_Entity) = 0;
    d[0x90] = 0;
    (*(short*)&this->field_7c[28]) = 0;
    d[0x9a] = 0;
    (*(int*)&this->field_7c[36]) = 0;
    (*(short*)&this->field_7c[40]) = -1;
    (*(short*)&this->field_7c[42]) = -1;
    if ((*(void **)&this->pad_100[20])) {
        ((*(CEntity **)&this->pad_100[20]))->CleanUpOldReference((void**)(d + 0x114));
        (*(void **)&this->pad_100[20]) = 0;
    }
}

// plays the loaded speech (vtable slot 3): frontend (+0x9b) or at the entity, then the entity
// reference passes to the sound; no entity: just stopped
// 0x4f1570
void CAEPedlessSpeechAudioEntity::PlayLoadedSound() {
    char* d = (char*)this;
    CVector front;
    front.x = 0.0f;
    front.y = 1.0f;
    front.z = 0.0f;
    char* e = (*(char **)&this->pad_100[20]);
    if (!e) {
        ((CAEPedSpeechAudioEntity*)this)->StopCurrentSpeechAndClearSlot();
        return;
    }
    CAESound* snd = (CAESound*)(d + 8);
    CVector* at = EntityPos_4ef(e);
    short bank = (*(short*)&this->field_7c[44]) + 0x14;
    short sfx = (*(short*)&this->field_7c[40]);
    if (d[0x9b]) {
        snd->Initialise(bank, sfx, this, front, gSpeechVolFrontend_9382bc, 1.0f, 1.0f, 1.0f,
                        false, 0, 0.0f, 0);
        snd->m_Flags = 0x387;
    } else {
        snd->Initialise(bank, sfx, this, *at, gSpeechVolPositioned_938308, 1.0f, 1.0f, 1.0f,
                        false, 0, 0.0f, 0);
        this->m_Sound.m_RollOffFactor = gSpeech_938304;
        snd->m_Flags = 0x86;
    }
    if (d[0x9c])
        (*(float*)&this->m_Sound) = gSpeechVolFrontend_9382bc;
    if ((*(void **)&this->pad_100[20])) {
        snd->RegisterWithPhysicalEntity((*(void **)&this->pad_100[20]));
        ((*(CEntity **)&this->pad_100[20]))->CleanUpOldReference((void**)(d + 0x114));
        (*(void **)&this->pad_100[20]) = 0;
    }
    (*(CAESound **)&this->field_7c[36]) = AESoundManager.RequestNewSound(snd);
    if ((*(void **)&this->field_7c[36])) {
        *(void**)(gSpeechSlots_bf1258 + (*(short*)&this->field_7c[44]) * 0x1c + 8) = (*(void **)&this->field_7c[36]);
        *(short*)(gSpeechSlots_bf1258 + (*(short*)&this->field_7c[44]) * 0x1c) = 5;
        return;
    }
    ClearSlot_4ef(gSpeechSlots_bf1258 + (*(short*)&this->field_7c[44]) * 0x1c);
    d[0x98] = 0;
    if ((*(short*)&this->field_7c[22]) == 2)
        g_bf0a13 = 0;
    (*(short*)&this->field_7c[44]) = -1;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_91e884; // 0x91e884
// 0x899f30 target: ??__Eg_bf09e0@@YAXXZ
float g_bf09e0 = g_91e884 * 10.0; // 0xbf09e0
extern float g_91e7c4; // 0x91e7c4
extern float g_91e7c0; // 0x91e7c0
// 0x899f50 target: ??__Eg_bf09e4@@YAXXZ
float g_bf09e4 = g_91e7c4 - g_91e7c0; // 0xbf09e4
extern float g_91e7cc; // 0x91e7cc
extern float g_91e7c8; // 0x91e7c8
// 0x899f70 target: ??__Eg_bf09e8@@YAXXZ
float g_bf09e8 = g_91e7cc - g_91e7c8; // 0xbf09e8
extern float g_91e7d4; // 0x91e7d4
extern float g_91e7d0; // 0x91e7d0
// 0x899f90 target: ??__Eg_bf09ec@@YAXXZ
float g_bf09ec = g_91e7d4 - g_91e7d0; // 0xbf09ec
extern float g_91e7dc; // 0x91e7dc
extern float g_91e7d8; // 0x91e7d8
// 0x899fb0 target: ??__Eg_bf09f0@@YAXXZ
float g_bf09f0 = g_91e7dc - g_91e7d8; // 0xbf09f0
extern float g_91e7e4; // 0x91e7e4
extern float g_91e7e0; // 0x91e7e0
// 0x899fd0 target: ??__Eg_bf09f4@@YAXXZ
float g_bf09f4 = g_91e7e4 - g_91e7e0; // 0xbf09f4
extern float g_91e7ec; // 0x91e7ec
extern float g_91e7e8; // 0x91e7e8
// 0x89a000 target: ??__Eg_bf09f8@@YAXXZ
float g_bf09f8 = g_91e7ec - g_91e7e8; // 0xbf09f8
extern float g_91e82c; // 0x91e82c
extern float g_91e828; // 0x91e828
// 0x89a020 target: ??__Eg_bf09fc@@YAXXZ
float g_bf09fc = g_91e82c - g_91e828; // 0xbf09fc
extern float g_91e83c; // 0x91e83c
extern float g_91e838; // 0x91e838
// 0x89a040 target: ??__Eg_bf0a00@@YAXXZ
float g_bf0a00 = g_91e83c - g_91e838; // 0xbf0a00
extern float g_91e850; // 0x91e850
extern float g_91e84c; // 0x91e84c
// 0x89a060 target: ??__Eg_bf0a04@@YAXXZ
float g_bf0a04 = g_91e850 - g_91e84c; // 0xbf0a04
extern float g_91e860; // 0x91e860
extern float g_91e85c; // 0x91e85c
// 0x89a080 target: ??__Eg_bf0a08@@YAXXZ
float g_bf0a08 = g_91e860 - g_91e85c; // 0xbf0a08
extern float g_91e86c; // 0x91e86c
// 0x89a0a0 target: ??__Eg_bf0a0c@@YAXXZ
float g_bf0a0c = 1.0f - g_91e86c; // 0xbf0a0c
extern float g_938318; // 0x938318
// 0x89a0c0 target: ??__Eg_bf1254@@YAXXZ
float g_bf1254 = g_938318 * 10.0; // 0xbf1254

#include "StaticObjects.h"
// 0x4ee150
CStatic_4ee150::CStatic_4ee150() {}
// 0x89a0e0 target: ??__Eg_bf1258@@YAXXZ
// 0x89d580 target: ??__Fg_bf1258@@YAXXZ
CStatic_4ee150 g_bf1258[6]; // 0xbf1258

// ---- the speech functions written in the bulk pass (fields by offset as above: +0x4 the ped, +0x90
// initialised, +0x92 voice type, +0x94 voice, +0x96 gender, +0x98 speaking, +0x99 / +0x9a disabled,
// +0x9b frontend, +0x9c a flag for the slot, +0xa0 the playing sound, +0xa4 / +0xa6 sfx / bank,
// +0xa8 the speech slot, +0xac volume, +0xb0 the phrase, +0xb4 the 0x13 per-entity repeat times)
#include "PedIntelligence.h"
#include "Weapon.h"
#define SLOT_4ps(i) (gSpeechSlots_bf1258 + (i) * 0x1c)
#define PS_W(o) (*(short*)((char*)this + (o)))
#define PS_B(o) (*(char*)((char*)this + (o)))
extern void* gModelInfos_b12818[];            // 0xb12818 (CBaseModelInfo*)
extern char g_bfc485;                         // 0xbfc485
extern char g_9e2307;                         // 0x9e2307
extern int g_95c89c;                          // 0x95c89c
extern int g_bfaf50;                          // 0xbfaf50
extern short g_bf0a1c;                        // 0xbf0a1c (0x4eed60's overrides until 0xbf0a20)
extern short g_bf0a18;                        // 0xbf0a18
extern short g_bf0a14;                        // 0xbf0a14
extern short g_bf0a10;                        // 0xbf0a10
extern CPed* g_bf0a38;                        // 0xbf0a38 the ped of the single conversation line
extern short g_bf0a4c;                        // 0xbf0a4c the next speech slot to try
extern unsigned g_abf018;                     // 0xabf018
extern unsigned short gSpeechRepeat_936c38[][8]; // 0x936c38 {sound, .., +0xc delay} until 0xffff
extern short gRecentSpeech_bf0a50[0x96][2];   // 0xbf0a50 the last 0x96 {sfx, bank} said
extern short gSpecialBanks_936688[];          // 0x936688
extern short gSpecialSfx_936690[][3][2];      // 0x936690
extern short gGenBanks_91f908[];              // 0x91f908
extern unsigned char gGenSfx_91fab0[][0xd1][2]; // 0x91fab0
extern short gEmgBanks_92a678[];              // 0x92a678
extern short gEmgSfx_92a710[][0x2e][2];       // 0x92a710
extern short gPlayerBanks_92c110[];           // 0x92c110
extern short gPlayerSfx_92c138[][0x14][2];    // 0x92c138
extern short gGangBanks_92e7f8[];             // 0x92e7f8
extern short gGangSfx_92e860[][0x34][2];      // 0x92e860
extern short gGfdBanks_91f8e4[];              // 0x91f8e4
extern short gGfdSfx_9344c8[][0x12][2];       // 0x9344c8
extern float gSpeech_9382b8;                  // 0x9382b8 (the player's extra volume, 3)
extern float gSpeech_9382bc;                  // 0x9382bc
extern float gSpeech_9382c0;                  // 0x9382c0
extern float gSpeech_9382c4;                  // 0x9382c4
extern float gSpeech_9382c8, gSpeech_9382cc, gSpeech_9382d0, gSpeech_9382d4; // 0x9382c8 0x9382cc 0x9382d0 0x9382d4
extern float gSpeech_9382f0, gSpeech_9382f4, gSpeech_9382f8, gSpeech_9382fc, gSpeech_938300; // 0x9382f0 0x9382f4 0x9382f8 0x9382fc 0x938300
extern float g_bf124c, g_bf1250;              // 0xbf124c 0xbf1250
extern signed char* gFrontendVolumes;         // 0xc5d0fc
extern unsigned gTimeMs;                      // 0xc0fd74
CPed* FindPlayerPed_4ps(int player);          // 0x560ee0
int RandomTrackIndex(int lo, int hi);         // 0x4e4240
bool RandomBool(float p);                     // 0x4e42c0
bool GetBankAndSoundFromScriptSlotAudioEvent(int* id, int* bank, int* sfx, int slot); // 0x4e4310 (mission audio id -> bank, sound)
float GetStatValue_4ps(unsigned short stat);  // 0x56f540
int IsVeryBusy();                           // 0x4078a0
void* FindVehicleOfPlayer();                       // 0x4e4470
static inline bool GetPedTalking_60bc70() { DRAFT_NO_THIS(0x60bc70); } // stub (0x60bc70): a thiscall member whose object the draft lost
int GetCollectableArea_4448b0(float x, float y, float z); // 0x4448b0 (1: gang territory)
int GetTextureKey_54d090(const char* name);   // 0x54d090 (a texture name's hash)
struct CPedModelInfo_4ps { void Func_4d1510(); };          // 0x4d1510
struct CHardware2_4ps { void LoadSound(int bank, int sfx, int slot); }; // 0x4e3340
extern CHardware2_4ps gHardware2_4ps;         // 0xbd6f60
extern CPlaceable gCamera_4ps;                // 0xbfc448
#include "PedGroup.h"

// a speech sound's update: playing (state 5) it follows the ped (stopped while the ped is in water,
// +0x46c bit 0x8000 / +0x754 2); ended, the slot is freed (or handed back to a conversation, state 4)
// and the ped's task 3 told
// 0x4ee340
void CAEPedSpeechAudioEntity::UpdateParameters(int s, int playPos) {
    CMatrix unused; // an unused local (only its destructor runs)
    unused.m_attached = 0;
    unused.m_ownsAttached = 0;
    CAESound* sound = (CAESound*)s;
    if ((short)playPos != -1) {
        *(short*)SLOT_4ps(PS_W(0xa8)) = 5;
        CPed* ped = (CPed*)((char*)m_Entity);
        if ((ped->field_46c & 0x8000) && ((char*)ped)[0x754] == 2)
            sound->StopSound();
        else if (!this->field_7c[31] && (char*)ped) {
            CPlaceable* p = (CPlaceable*)ped;
            CVector* v = p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement;
            sound->SetPosition(*v);
        }
        return;
    }
    this->field_7c[28] = 0;
    if ((*(short*)&this->field_7c[22]) == 2)
        g_bf0a13 = 0;
    ClearSlot_4ef(SLOT_4ps(PS_W(0xa8)));
    (*(int*)&this->field_7c[36]) = 0;
    (*(short*)&this->field_7c[40]) = -1;
    (*(short*)&this->field_7c[42]) = -1;
    if (g_bf0a1a) {
        if ((char*)this == (char*)g_bf0a48 + 0x294 && (*(short*)&this->field_7c[44]) == gConversationSlotFirst_bf0a40
            || (char*)this == (char*)g_bf0a44 + 0x294 && (*(short*)&this->field_7c[44]) == gConversationSlotSecond_bf0a3c)
            *(short*)SLOT_4ps(PS_W(0xa8)) = 4;
    } else if (g_bf0a17 && (char*)this == (char*)g_bf0a38 + 0x294 && gConversationSlotFirst_bf0a40 == (*(short*)&this->field_7c[44]))
        *(short*)SLOT_4ps(PS_W(0xa8)) = 4;
    (*(short*)&this->field_7c[44]) = -1;
    this->field_7c[32] = 0;
    CPed* ped = (CPed*)m_Entity;
    if (ped->m_intelligence) {
        CUnk_6ac4b8_2* tm = (CUnk_6ac4b8_2*)((char*)ped->m_intelligence + 4);
        if (tm->GetTaskSecondary(3))
            ((CTaskComplexFacial*)((CTask*)tm->GetTaskSecondary(3)))->StopAll();
    }
}

// a free slot (state 0) taken for the single conversation line (state 4)
// 0x4ee6d0
bool ReservePlayerConversationSpeechSlot() {
    for (short i = 0; i < 5; i++) {
        if (*(short*)SLOT_4ps(i) == 0) {
            if (i == -1)
                return false;
            gConversationSlotFirst_bf0a40 = i;
            SLOT_4ps(i)[0x1a] = 1;
            *(short*)SLOT_4ps(i) = 4;
            return true;
        }
    }
    return false;
}

// a single conversation line for the ped, unless one is going on, it or the player is busy
// 0x4ee730
bool RequestPlayerConversation(CPed* ped) {
    if (g_bf0a16)
        return false;
    if (((char*)ped)[0x32e] || ((char*)ped)[0x32d])
        return false;
    if (!FindPlayerPed_4ps(-1) || ((char*)FindPlayerPed_4ps(-1))[0x32d] || ((char*)FindPlayerPed_4ps(-1))[0x32e]
        || g_bf0a1a || g_bf0a17 || GetPedTalking_60bc70() || !ReservePlayerConversationSpeechSlot())
        return false;
    g_bf0a38 = ped;
    g_bf0a17 = 1;
    return true;
}

// the single conversation line ended: its slot freed (unless busy)
// 0x4ee7d0
void ReleasePlayerConversation() {
    if (!g_bf0a17)
        return;
    if (gConversationSlotFirst_bf0a40 < 0) {
        g_bf0a17 = 0;
        return;
    }
    int i = gConversationSlotFirst_bf0a40;
    char* s = SLOT_4ps(i);
    if (*(short*)s == 0 || *(short*)s == 4)
        ClearSlot_4ef(s);
    s[0x1a] = 0;
    g_bf0a17 = 0;
    g_bf0a38 = 0;
    gConversationSlotFirst_bf0a40 = -1;
}

// overrides for the player's mood (0x4f03c0) for `time` ms (-1: not overridden)
// 0x4eed60
void SetCJMood(short mood, int time, short a, short b, short c) {
    g_bf0a20 = gTimeMs + time;
    switch (mood) {
    case 1: case 5: case 7: case 9:
        g_bf0a1c = mood;
        break;
    default:
        g_bf0a1c = -1;
    }
    g_bf0a18 = a;
    g_bf0a14 = b;
    g_bf0a10 = c;
}

// 0x4eeff0
int CAEPedSpeechAudioEntity::GetPedType() {
    if (!this->field_7c[20])
        return -1;
    return (*(short*)&this->field_7c[22]);
}

// 0x4ef010
bool CAEPedSpeechAudioEntity::IsPedFemaleForAudio() {
    if (!this->field_7c[20])
        return false;
    return this->field_7c[26] != 0;
}

// 0x4ef0c0
bool CAEPedSpeechAudioEntity::Func_4ef0c0(int model) {
    char* mi = (char*)gModelInfos_b12818[model];
    unsigned short type = *(unsigned short*)(mi + 0x3c);
    if (type > 5)
        return false;
    if (type != 5) {
        int pedType = *(int*)(mi + 0x28);
        if (pedType == 5 || pedType == 0x16)
            (*(short*)&this->field_7c[26]) = 1;
        else
            (*(short*)&this->field_7c[26]) = 0;
    }
    return true;
}

// is the player in gang colours on gang territory
// 0x4ef120
bool IsCJDressedInForGangSpeech() {
    CPed* p = FindPlayerPed_4ps(0);
    if (!p)
        return false;
    char* clothes = (*(char **)&p->m_playerData->m_pPedClothesDesc);
    int torso = *(int*)(clothes + 0x28);
    int legs = *(int*)(clothes + 0x30);
    int hat = *(int*)(clothes + 0x68);
    int extra = *(int*)(clothes + 0x64);
    CVector* pos = p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement;
    if (GetCollectableArea_4448b0(pos->x, pos->y, pos->z) != 1)
        return false;
    if (torso == GetTextureKey_54d090("hoodyagreen") || torso == GetTextureKey_54d090("shirtbgang")
        || legs == GetTextureKey_54d090("tracktrgang") || legs == GetTextureKey_54d090("denimsgang")
        || hat == GetTextureKey_54d090("bandgang") || hat == GetTextureKey_54d090("hockey")
        || hat == GetTextureKey_54d090("capgang") || hat == GetTextureKey_54d090("capgangback")
        || hat == GetTextureKey_54d090("capgangside") || hat == GetTextureKey_54d090("capgangover")
        || hat == GetTextureKey_54d090("capgangup") || extra == GetTextureKey_54d090("bandred3")
        || extra == GetTextureKey_54d090("bandblue3") || extra == GetTextureKey_54d090("bandgang3"))
        return true;
    return extra == GetTextureKey_54d090("bandblack3");
}

// 0x4ef2c0
bool CAEPedSpeechAudioEntity::GetSoundAndBankIDsForScriptedSpeech(int id) {
    int bank = -1, sfx = -1;
    (*(short*)&this->field_7c[42]) = -1;
    (*(short*)&this->field_7c[40]) = -1;
    GetBankAndSoundFromScriptSlotAudioEvent(&id, &bank, &sfx, -1);
    if (bank >= 0 && sfx >= 0) {
        (*(short*)&this->field_7c[42]) = (short)bank;
        (*(short*)&this->field_7c[40]) = (short)sfx;
        return true;
    }
    return false;
}

// 0x4ef3b0
bool CAEPedSpeechAudioEntity::Func_4ef3b0(short s) { return (unsigned short)(s - 0x154) <= 0x12; }

// 0x4ef5c0
short CAEPedSpeechAudioEntity::GetNextMoodToUse(short mood) {
    switch (mood) {
    case 0: case 7:
        return 1;
    case 6:
        return 0;
    case 8:
        return 4;
    default:
        return 5;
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
    case 6: return r + 0xc;
    case 7: return r + 0xe;
    case 8: return r + 0x10;
    case 9: return r + 0x12;
    default: return r + 10;
    }
}

// 0x4ef6b0
short CAEPedSpeechAudioEntity::Func_4ef6b0(short s) {
    if ((unsigned short)s > 0x167)
        return 0;
    short i = 0;
    while (gSpeechRepeat_936c38[i][0] != 0xffff && gSpeechRepeat_936c38[i][0] != (unsigned short)s)
        i++;
    if (gSpeechRepeat_936c38[i][0] == 0xffff)
        return 0;
    return gSpeechRepeat_936c38[i][6];
}

// a speech slot request: the sound (+0xa6 bank, +0xa4 sfx) loaded into bank slot 0x14 + the slot, said
// `delay` ms from now
// 0x4ef710
void CAEPedSpeechAudioEntity::LoadAndPlaySpeech(int delay) {
    char* s = SLOT_4ps(PS_W(0xa8));
    if (*(short*)s != 0 && *(short*)s != 4)
        return;
    gHardware2_4ps.LoadSound((*(short*)&this->field_7c[42]), (*(short*)&this->field_7c[40]), (unsigned short)(*(short*)&this->field_7c[44]) + 0x14);
    *(short*)SLOT_4ps(PS_W(0xa8)) = 1;
    *(short*)(SLOT_4ps(PS_W(0xa8)) + 0xe) = (*(short*)&this->field_7c[42]);
    *(short*)(SLOT_4ps(PS_W(0xa8)) + 0xc) = (*(short*)&this->field_7c[40]);
    *(void**)(SLOT_4ps(PS_W(0xa8)) + 4) = this;
    *(unsigned*)(SLOT_4ps(PS_W(0xa8)) + 0x10) = gTimeMs + delay;
    *(short*)(SLOT_4ps(PS_W(0xa8)) + 0x16) = (*(short*)&this->field_7c[22]);
    *(short*)(SLOT_4ps(PS_W(0xa8)) + 0x14) = (*(short*)&this->field_7c[52]);
    SLOT_4ps(PS_W(0xa8))[0x18] = this->field_7c[32];
}

// the next free speech slot after the last one taken (-1 none)
// 0x4ef850
short CanWePlayScriptedSpeech() {
    short i, slot;
    for (i = 0; i < 5; i++) {
        slot = (short)((i + g_bf0a4c) % 5);
        if (*(short*)SLOT_4ps(slot) == 0)
            break;
    }
    if (i == 5)
        return -1;
    g_bf0a4c = (short)((slot + 1) % 5);
    return slot;
}

// 0x4ef8c0
int CAEPedSpeechAudioEntity::Func_4ef8c0(short s) {
    int n = 0;
    for (int i = 0; i < 5; i++)
        if (*(short*)SLOT_4ps(i) != 0 && *(short*)(SLOT_4ps(i) + 0x14) == s)
            n++;
    return n;
}

// the time sound s may be said again (per entity for 0x154..0x166)
// 0x4ef8f0
unsigned CAEPedSpeechAudioEntity::GetNextPlayTime(short s) {
    if ((unsigned short)s > 0x167)
        return 0;
    if ((unsigned short)(s - 0x154) <= 0x12)
        return *(unsigned*)((char*)this + 0xb4 + (short)(s - 0x154) * 4);
    return g_bf0ca8[s];
}

// the next time sound s may be said: now + its delay + 1..1000 ms
// 0x4ef940
void CAEPedSpeechAudioEntity::SetNextPlayTime(short s) {
    if ((unsigned short)s > 0x167)
        return;
    short i = 0;
    while (gSpeechRepeat_936c38[i][0] != 0xffff && gSpeechRepeat_936c38[i][0] != (unsigned short)s)
        i++;
    if (gSpeechRepeat_936c38[i][0] == 0xffff)
        return;
    short r = (short)RandomTrackIndex(1, 1000);
    if ((unsigned short)(s - 0x154) <= 0x12)
        *(int*)((char*)this + 0xb4 + (short)(s - 0x154) * 4) = (short)(r + gSpeechRepeat_936c38[i][6]) + gTimeMs;
    else
        g_bf0ca8[s] = (short)(r + gSpeechRepeat_936c38[i][6]) + gTimeMs;
}

// (fat - muscle) / 1000 clamped to [-1, 1]
static inline float FatMinusMuscle_4ef() {
    float x = (float)((double)GetStatValue_4ps(0x15) - GetStatValue_4ps(0x17)) / 1000.0f;
    if (x > 1.0)
        return 1.0f;
    if (x < -1.0)
        return -1.0f;
    return x;
}

// a sound's speed: 0x162 / 0x163 from the player's build, a few fixed ones
// 0x4efa00
float CAEPedSpeechAudioEntity::GetSpeechContextVolumeOffset(short s) {
    switch (s) {
    case 0x151:
        return gSpeech_9382f8;
    case 0x152:
        return gSpeech_938300;
    case 0x162: {
        float t = (float)(0.5 + FatMinusMuscle_4ef() * 0.5);
        return (g_bf124c - gSpeech_9382f0) * t + gSpeech_9382f0;
    }
    case 0x163: {
        float t = (float)(0.5 + FatMinusMuscle_4ef() * 0.5);
        return (g_bf1250 - gSpeech_9382f4) * t + gSpeech_9382f4;
    }
    case 0x165:
        return gSpeech_9382fc;
    default:
        return 0.0f;
    }
}

// a scripted line (event 0x35) for mission audio id `id`
// 0x4eff40
void CAEPedSpeechAudioEntity::AddScriptSayEvent(int ev, int id, int force, int flag, int frontend) {
    if (!this->field_7c[20] || g_bf0a16 || g_bfc485 || ev != 0x35 || (this->field_7c[29] && !(char)force) || this->field_7c[28]
        || IsVeryBusy())
        return;
    unsigned short slot;
    if ((*(short*)&this->field_7c[22]) == 2) {
        if (g_bf0a13 && !this->field_7c[28])
            return;
        slot = 5;
    } else {
        slot = (unsigned short)CanWePlayScriptedSpeech();
        if (slot > 4)
            return;
    }
    if (!GetSoundAndBankIDsForScriptedSpeech(id))
        return;
    signed char vol = gFrontendVolumes[0x35];
    this->field_7c[31] = (char)frontend;
    this->field_7c[32] = (char)flag;
    (*(float*)&this->field_7c[48]) = (float)vol;
    CPed* ped = (CPed*)((char*)m_Entity);
    if ((*(CEntity **)&ped->field_58c) && (ped->field_46c & 0x100) && (*(CEntity **)&ped->field_58c) == FindVehicleOfPlayer())
        this->field_7c[31] = 1;
    if ((*(short*)&this->field_7c[22]) == 2)
        (*(float*)&this->field_7c[48]) += gSpeech_9382b8;
    (*(short*)&this->field_7c[44]) = slot;
    this->field_7c[28] = 1;
    if ((*(short*)&this->field_7c[22]) == 2)
        g_bf0a13 = 1;
    (*(short*)&this->field_7c[52]) = -1;
    LoadAndPlaySpeech(0);
}

// the player's mood (0..9) for the player voice's sound columns: from respect / sex appeal, gang
// followers or colours, build, and the time without a girlfriend; overridden by 0x4eed60
// 0x4f03c0
short GetCurrentCJMood() {
    unsigned now = gTimeMs;
    CPed* player = FindPlayerPed_4ps(-1);
    if (!player)
        return 5;
    char cool = GetStatValue_4ps(0x42) > gSpeech_9382c8 && GetStatValue_4ps(0xe) > gSpeech_9382cc;
    char gang = 0;
    CPedGroupMembership* g = &gPedGroups[((FindPlayerPed_4ps(-1))->m_playerData)->m_nPlayerGroup].membership;
    short n = g->CountFollowers();
    if (n >= 2)
        gang = 1;
    else if (n == 1) {
        g = &gPedGroups[((FindPlayerPed_4ps(-1))->m_playerData)->m_nPlayerGroup].membership;
        for (int i = 0; i < 8; i++) {
            CPed* m = (CPed*)((char*)g->GetMember(i));
            if (m && (m->m_pedType == 8
                      || (*(short*)&m->m_speechAudio.field_7c[22]) == 3
                             && ((*(short*)&m->m_speechAudio.field_7c[24]) == 0x1a || (*(short*)&m->m_speechAudio.field_7c[24]) == 0x25
                                 || (*(short*)&m->m_speechAudio.field_7c[24]) == 0x20)))
                gang = 1;
        }
    }
    if (IsCJDressedInForGangSpeech())
        gang = 1;
    char fat = 0;
    if (GetStatValue_4ps(0x15) > gSpeech_9382d0 && GetStatValue_4ps(0x17) < GetStatValue_4ps(0x15) - gSpeech_9382d4)
        fat = 1;
    int* pd = (*(int **)&player->m_playerData);
    short mood;
    if (*(int*)((char*)(pd ? *pd : 0) + 0x2c) >= 4)
        mood = 7;
    else if (*(int*)((char*)(pd ? *pd : 0) + 0x2c) >= 2)
        mood = 1;
    else if (g_abf018 == 0xffffffff || now < g_abf018) {
        g_abf018 = now;
        mood = 5;
    } else
        mood = now < g_abf018 + 180000 ? 9 : 5;
    if (now < (unsigned)g_bf0a20) {
        if (g_bf0a1c != -1)
            mood = g_bf0a1c;
        if (g_bf0a18 != -1)
            gang = (char)g_bf0a18;
        if (g_bf0a14 != -1)
            fat = (char)g_bf0a14;
        if (g_bf0a10 != -1)
            cool = (char)g_bf0a10;
    }
    switch (mood) {
    case 1:
        return !gang;
    case 5:
        break;
    case 7:
        return !gang + 6;
    case 9:
        return !gang + 8;
    default:
        return 5;
    }
    if (gang)
        return 4;
    if (fat)
        return 3;
    return cool ? 2 : 5;
}

// the voice has the per-number sounds 0x30..0x37 (8, 9: always)
// 0x4f0820
bool CAEPedSpeechAudioEntity::WillPedChatAboutTopic(int n) {
    switch ((short)n) {
    case 0: return CanPedSayGlobalContext(0x30);
    case 1: return CanPedSayGlobalContext(0x31);
    case 2: return CanPedSayGlobalContext(0x32);
    case 3: return CanPedSayGlobalContext(0x33);
    case 4: return CanPedSayGlobalContext(0x34);
    case 5: return CanPedSayGlobalContext(0x35);
    case 6: return CanPedSayGlobalContext(0x36);
    case 7: return CanPedSayGlobalContext(0x37);
    case 8: case 9: return true;
    default: return false;
    }
}

// 0x4f08f0
bool CAEPedSpeechAudioEntity::Func_4f08f0(int model) {
    char* mi = (char*)gModelInfos_b12818[model];
    short type = *(short*)(mi + 0x3c);
    (*(short*)&this->field_7c[22]) = type;
    if (type < 0 || type >= 6)
        return false;
    if (type == 5)
        return Func_4ef030(*(int*)(mi + 4));
    short voice = *(short*)(mi + 0x42);
    (*(short*)&this->field_7c[24]) = voice;
    if (voice < 0)
        return false;
    ((CPedModelInfo_4ps*)mi)->Func_4d1510();
    return true;
}

// the sound to say for phrase s (its index in the voice's range, -1 none): bank (+0xa6) and sfx (+0xa4)
// from the voice type's table, avoiding the 0x96 most recently said ones where it can
// 0x4f0950
short CAEPedSpeechAudioEntity::GetSoundAndBankIDs(short s, char* outPhrase) {
    if ((unsigned short)s > 0x167 || (*(short*)&this->field_7c[22]) < 0 || (*(short*)&this->field_7c[22]) > 5)
        return -1;
    short phrase = GetSpecificSpeechContext(s, (*(short*)&this->field_7c[22]));
    if (phrase < 0)
        return -1;
    *(short*)outPhrase = phrase;
    unsigned short first, last;
    if ((unsigned short)(s - 0x154) <= 0x12) {
        short k = 0;
        if ((*(short*)&this->field_7c[22]) != 2)
            k = ((*(short*)&this->field_7c[26]) == 0) + 1;
        (*(short*)&this->field_7c[42]) = gSpecialBanks_936688[k];
        first = gSpecialSfx_936690[phrase][k][0];
        last = gSpecialSfx_936690[phrase][k][1];
        if (first == 0xffff)
            return -1;
    } else {
        switch ((*(short*)&this->field_7c[22])) {
        case 0:
            if ((unsigned short)phrase > 0x67)
                return -1;
            (*(short*)&this->field_7c[42]) = gGenBanks_91f908[(*(short*)&this->field_7c[24])];
            first = gGenSfx_91fab0[phrase][(*(short*)&this->field_7c[24])][0];
            last = gGenSfx_91fab0[phrase][(*(short*)&this->field_7c[24])][1];
            if (gGenSfx_91fab0[phrase][(*(short*)&this->field_7c[24])][0] == 0xff)
                return -1;
            break;
        case 1:
            if ((unsigned short)phrase > 0x22)
                return -1;
            (*(short*)&this->field_7c[42]) = gEmgBanks_92a678[(*(short*)&this->field_7c[24])];
            first = gEmgSfx_92a710[phrase][(*(short*)&this->field_7c[24])][0];
            last = gEmgSfx_92a710[phrase][(*(short*)&this->field_7c[24])][1];
            if (first == 0xffff)
                return -1;
            break;
        case 2: {
            if ((unsigned short)phrase > 0x6f)
                return -1;
            short mood = GetCurrentCJMood();
            short col = GetVoiceForMood(mood);
            while (mood != 5 && gPlayerSfx_92c138[phrase][col][0] == -1) {
                mood = GetNextMoodToUse(mood);
                col = GetVoiceForMood(mood);
            }
            (*(short*)&this->field_7c[42]) = gPlayerBanks_92c110[col];
            first = gPlayerSfx_92c138[phrase][col][0];
            last = gPlayerSfx_92c138[phrase][col][1];
            if (first == 0xffff)
                return -1;
            break;
        }
        case 3:
            if ((unsigned short)phrase > 0x70)
                return -1;
            (*(short*)&this->field_7c[42]) = gGangBanks_92e7f8[(*(short*)&this->field_7c[24])];
            first = gGangSfx_92e860[phrase][(*(short*)&this->field_7c[24])][0];
            last = gGangSfx_92e860[phrase][(*(short*)&this->field_7c[24])][1];
            if (first == 0xffff)
                return -1;
            break;
        case 4:
            if ((unsigned short)phrase > 0x78)
                return -1;
            (*(short*)&this->field_7c[42]) = gGfdBanks_91f8e4[(*(short*)&this->field_7c[24])];
            first = gGfdSfx_9344c8[phrase][(*(short*)&this->field_7c[24])][0];
            last = gGfdSfx_9344c8[phrase][(*(short*)&this->field_7c[24])][1];
            if (first == 0xffff)
                return -1;
            break;
        default:
            return -1;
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
        if (j == 0x96)
            break;
        short sfx = (short)((r + i) % count + first);
        (*(short*)&this->field_7c[40]) = sfx;
        cand[i][0] = sfx;
        for (j = 0; j < 0x96; j++) {
            if (sfx == gRecentSpeech_bf0a50[j][0] && (*(short*)&this->field_7c[42]) == gRecentSpeech_bf0a50[j][1]) {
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
        (*(short*)&this->field_7c[40]) = cand[0][0];
    }
    for (short k = 0x95; k > 0; k--) {
        gRecentSpeech_bf0a50[k][0] = gRecentSpeech_bf0a50[k - 1][0];
        gRecentSpeech_bf0a50[k][1] = gRecentSpeech_bf0a50[k - 1][1];
    }
    gRecentSpeech_bf0a50[0][0] = (*(short*)&this->field_7c[40]);
    gRecentSpeech_bf0a50[0][1] = (*(short*)&this->field_7c[42]);
    return (*(short*)&this->field_7c[40]) - base;
}

// the slot's sound plays: at the ped (or frontend), the slot set playing (5); the ped's task 3 told
// (except for 0x151 / 0x152); a refused sound frees the slot
// 0x4f0d20
void CAEPedSpeechAudioEntity::PlayLoadedSound() {
    CAESound sound;
    CPlaceable* ped = (CPlaceable*)m_Entity;
    if (!ped)
        return;
    CVector* pos = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    if (!this->field_7c[31]) {
        sound.Initialise((*(short*)&this->field_7c[44]) + 0x14, (*(short*)&this->field_7c[40]), this, *pos, (*(float*)&this->field_7c[48]),
                         1.0f, 1.0f, 1.0f, false, 0, 0.0f, 0);
        sound.m_Flags = 6;
        sound.m_RollOffFactor = g_bfaf50 ? gSpeech_9382c0 : gSpeech_9382c4;
    } else {
        sound.Initialise((*(short*)&this->field_7c[44]) + 0x14, (*(short*)&this->field_7c[40]), this, 0.0f, 1.0f, 0.0f, gSpeech_9382bc, 1.0f, 1.0f, 1.0f,
                         false, 0, 0.0f, 0);
        sound.m_Flags = 0x307;
    }
    if (this->field_7c[32])
        sound.m_Volume = gSpeech_9382bc;
    CAESound* s = AESoundManager.RequestNewSound(&sound);
    (*(CAESound **)&this->field_7c[36]) = s;
    if (!s) {
        ClearSlot_4ef(SLOT_4ps(PS_W(0xa8)));
        this->field_7c[28] = 0;
        if ((*(short*)&this->field_7c[22]) == 2)
            g_bf0a13 = 0;
        (*(short*)&this->field_7c[44]) = -1;
    } else {
        *(CAESound**)(SLOT_4ps(PS_W(0xa8)) + 8) = s;
        *(short*)SLOT_4ps(PS_W(0xa8)) = 5;
        if ((*(short*)&this->field_7c[52]) != 0x152 && (*(short*)&this->field_7c[52]) != 0x151) {
            CUnk_6ac4b8_2* tm = (CUnk_6ac4b8_2*)((char*)((CPed*)ped)->m_intelligence + 4);
            ((CTaskComplexFacial*)((CTask*)tm->GetTaskSecondary(3)))->SetRequest(7, 0xaf0, -1, 0);
        }
    }
}

// the speech slot for phrase s: in a conversation the participant's reserved one (state 4), else the
// next free one (-1 when none, or s may not be said again yet)
// 0x4f0fb0
short CAEPedSpeechAudioEntity::CanWePlayGlobalSpeechContext(short s) {
    short slot = -1;
    if (g_bf0a1a) {
        switch (s) {
        case 0xd: case 0xf: case 0x7d: case 0x7e: case 0x7f:
            break;
        default:
            if ((unsigned short)(s - 0x154) > 0x12) {
                if ((char*)this == (char*)g_bf0a48 + 0x294)
                    slot = gConversationSlotFirst_bf0a40;
                else if ((char*)this == (char*)g_bf0a44 + 0x294)
                    slot = gConversationSlotSecond_bf0a3c;
                if (slot != -1)
                    goto reserved;
            }
        }
    }
    if (g_bf0a17) {
        switch (s) {
        case 0xd: case 0xf: case 0x7d: case 0x7e: case 0x7f:
            break;
        default:
            if ((unsigned short)(s - 0x154) > 0x12) {
                if ((char*)this == (char*)g_bf0a38 + 0x294)
                    slot = gConversationSlotFirst_bf0a40;
                if (slot != -1)
                    goto reserved;
            }
        }
    }
    {
        short i, k;
        for (i = 0; i < 5; i++) {
            k = (short)((i + g_bf0a4c) % 5);
            if (*(short*)SLOT_4ps(k) == 0)
                break;
        }
        if (i == 5)
            return -1;
        g_bf0a4c = (short)((k + 1) % 5);
        if ((unsigned short)s < 0x168) {
            unsigned t = (unsigned short)(s - 0x154) <= 0x12 ? *(unsigned*)((char*)this + 0xb4 + (short)(s - 0x154) * 4)
                                                              : (unsigned)g_bf0ca8[s];
            if (gTimeMs < t)
                return -1;
        }
        return k;
    }
reserved:
    if (*(short*)SLOT_4ps(slot) != 4)
        return -1;
    return slot;
}

// the pedless entity says phrase s (event 0x34, sounds 0xad..0xaf) attached to an entity near the camera
// 0x4f12f0
short CAEPedlessSpeechAudioEntity::AddSayEvent(int ev, int s, int e, int delay, float probability, int force, char flag,
                                              char frontend) {
    if (!this->field_7c[20])
        return -1;
    if (!e || g_bf0a16 || this->field_7c[30])
        return -1;
    if (g_bfc485 && !((CAEPedSpeechAudioEntity*)this)->IsGlobalContextPain((short)s))
        return -1;
    if (g_9e2307 == 2 || !RandomBool(probability) || ev != 0x34)
        return -1;
    if ((this->field_7c[29] && !(char)force) || this->field_7c[28] || (unsigned)((short)s - 0xad) >= 3)
        return -1;
    (*(int*)&this->field_7c[22]) = 0xa0004;
    if (!IsGlobalContextImportantForStreaming((short)s) && !flag && !frontend) {
        if (IsVeryBusy())
            return -1;
    } else if (g_95c89c > 0xf && g_bfaf50)
        return -1;
    CPlaceable* ent = (CPlaceable*)e;
    CVector* cam = gCamera_4ps.m_matrix ? &gCamera_4ps.m_matrix->pos : (CVector*)&gCamera_4ps.m_placement;
    CVector* p = ent->m_matrix ? &ent->m_matrix->pos : (CVector*)&ent->m_placement;
    CVector d;
    d.x = p->x - cam->x;
    d.y = p->y - cam->y;
    d.z = p->z - cam->z;
    if (d.MagnitudeSqr() > 3600.0)
        return -1;
    unsigned short slot = (unsigned short)CanWePlayGlobalSpeechContext((short)s);
    if (slot > 4)
        return -1;
    short n = GetSoundAndBankIDs((short)s, (char*)&force);
    if (n < 0)
        return -1;
    CEntity** ref = (CEntity**)((char*)this + 0x114);
    if (*ref) {
        (*ref)->CleanUpOldReference((void**)ref);
        *ref = 0;
    }
    *ref = (CEntity*)e;
    ((CEntity*)e)->RegisterReference((void**)ref);
    SetNextPlayTime((short)s);
    force = gFrontendVolumes[0x34];
    this->field_7c[31] = frontend;
    (*(short*)&this->field_7c[44]) = slot;
    (*(float*)&this->field_7c[48]) = (float)force;
    this->field_7c[32] = flag;
    this->field_7c[28] = 1;
    (*(short*)&this->field_7c[52]) = (short)s;
    LoadAndPlaySpeech(delay);
    return n;
}


#include "Ped.h"
#include "AudioEngine.h"
#include "Speech.h"
#include "PedModelInfo.h"
#include "Matrix.h"
#include "Intel.h"
#include "AEAudioEntity.h"
extern char* gModelInfos[];                         // 0xb12818
// audio4S: what the ped says (event 0x34 only)
extern int g_bf1248;                   // 0xbf1248 added to every delay
extern unsigned gTimeMs;         // 0xc0fd74
extern signed char* gFrontendVolumes;  // 0xc5d0fc
extern char g_bf0a16;              // 0xbf0a16
extern char g_bfc485;              // 0xbfc485
extern char g_9e2307;              // 0x9e2307
extern unsigned gFrameCounter;     // 0xc0fd40
extern char g_bf0a1a;              // 0xbf0a1a
extern char g_bf0a17;              // 0xbf0a17
extern char g_bf0a13;              // 0xbf0a13 the player is talking
extern float gUnderWaterness;                // 0xd0d07c
extern int gNumRequests;               // 0x95c89c
extern int g_bfaf50;               // 0xbfaf50
extern float g_9382b8;                 // 0x9382b8 the player's extra volume (3.0)
extern char gSpeechSlots[6 * 0x1c]; // 0xbf1258
extern CMatrix* gCamMatrix;  // 0xbfc45c
extern CVector gCamPos;     // 0xbfc44c
bool RandomBool(float p);             // 0x4e42c0 (random: true with probability p)
int IsStreamingBusy();                // 0x4078a0
char* FindPlayerPed(int player);         // 0x560ee0 the player's ped
void* FindVehicleOfPlayer();               // 0x4e4470 (the player's vehicle)
static bool HighPrio_4f17(CAEPedSpeechAudioEntity* e, short s) {
    return (unsigned short)(s - 0x154) <= 0x12 || e->Func_4ef4c0(s);
}


// the ped's voice: type (model info +0x3c: 0..4 by the model's voice range +0x42, 5 by the model's
// name key), flag +0x96 for voice types 5 / 0x16 (model +0x28); +0x90 set when the ped can speak


// the ped weapon audio entity's update: the chainsaw (weapon 0x25 in hand, on foot, no task) its
// own sound, else the generic one


// 0x4f1760
int CAEPedSpeechAudioEntity::AddSayEvent(int a0, short a1, int a2, float a3, char a4, char a5, char a6) {
    char* d = (char*)this;
    a2 += g_bf1248;
    if (!d[0x90] || g_bf0a16 || d[0x9a])
        return -1;
    if (g_bfc485 && !IsGlobalContextPain(a1))
        return -1;
    if (g_9e2307 == 2)
        return -1;
    if (a1 == 0x2d) {
        if ((gFrameCounter & 0x3f) || g_bf0a1a || g_bf0a17)
            return -1;
    } else if (a1 == 0x165 && 0.5f > gUnderWaterness)
        return -1;
    if (!RandomBool(a3) || a0 != 0x34)
        return -1;
    if (d[0x99] && !a4)
        return -1;
    if (!HighPrio_4f17(this, a1)) {
        if (d[0x98])
            return -1;
    } else if (d[0x98]) {
        short cur = *(short*)(gSpeechSlots + (*(short*)&this->field_7c[44]) * 0x1c + 0x14);
        if (HighPrio_4f17(this, cur) && cur != 0x166)
            return -1;
        StopCurrentSpeech();
    }
    char* ped = (*(char **)&this->m_Entity);
    if (!((CPed*)ped)->IsAlive() && (unsigned short)(a1 - 0x154) > 0x12)
        return -1;
    if (!IsGlobalContextImportantForStreaming(a1) && !a5 && !a6) {
        if (IsStreamingBusy())
            return -1;
    } else if (gNumRequests > 0xf && g_bfaf50)
        return -1;
    if ((*(short*)&this->field_7c[22]) == 2) {
        if (g_bf0a13 && !d[0x98] && (*(char **)&this->m_Entity) == FindPlayerPed(0))
            return -1;
        if ((*(char **)&this->m_Entity) != FindPlayerPed(0))
            return -1;
    }
    CVector* c = gCamMatrix ? &gCamMatrix->pos : &gCamPos;
    ped = (*(char **)&this->m_Entity);
    char* m = *(char**)(ped + 0x14);
    CVector* p = m ? (CVector*)(m + 0x30) : (CVector*)(ped + 4);
    CVector dv;
    dv.x = p->x - c->x;
    dv.y = p->y - c->y;
    dv.z = p->z - c->z;
    if (dv.MagnitudeSqr() > 1600.0)
        return -1;
    unsigned short slot;
    if ((*(short*)&this->field_7c[22]) == 2) {
        if (gTimeMs < GetNextPlayTime(a1))
            return -1;
        slot = 5;
    } else {
        slot = (unsigned short)CanWePlayGlobalSpeechContext(a1);
        if (slot > 4)
            return -1;
    }
    short snd = GetSoundAndBankIDs(a1, &a4);
    if (snd < 0)
        return -1;
    SetNextPlayTime(a1);
    d[0x9c] = a5;
    d[0x9b] = a6;
    (*(float*)&this->field_7c[48]) = (float)gFrontendVolumes[0x34];
    ped = (*(char **)&this->m_Entity);
    if (*(int*)(ped + 0x58c) && (*(unsigned*)(ped + 0x46c) & 0x100)
        && FindVehicleOfPlayer() == *(void**)((*(char **)&this->m_Entity) + 0x58c) && a1 != 0x151)
        d[0x9b] = 1;
    if ((*(short*)&this->field_7c[22]) == 2)
        (*(float*)&this->field_7c[48]) = (*(float*)&this->field_7c[48]) + g_9382b8;
    (*(short*)&this->field_7c[44]) = slot;
    d[0x98] = 1;
    if ((*(short*)&this->field_7c[22]) == 2)
        g_bf0a13 = 1;
    (*(short*)&this->field_7c[52]) = a1;
    (*(float*)&this->field_7c[48]) = GetSpeechContextVolumeOffset(a1) + (*(float*)&this->field_7c[48]);
    LoadAndPlaySpeech(a2);
    return snd;
}

// 0x4f1af0
void CAEPedSpeechAudioEntity::Initialise(CPed* ped) {
    char* d = (char*)this;
    (*(CPed **)&this->m_Entity) = ped;
    (*(float*)&this->field_7c[48]) = -100.0f;
    (*(int*)&this->field_7c[36]) = 0;
    (*(short*)&this->field_7c[52]) = -1;
    (*(short*)&this->field_7c[26]) = 0;
    for (int o = 0xb4; o <= 0xfc; o += 4)
        *(int*)(d + o) = 0;
    (*(int*)&this->field_7c[28]) = 0;
    d[0x9c] = 0;
    int m = ((CEntity*)ped)->m_modelIndex;
    if (m < 0)
        return;
    char* mi = gModelInfos[m];
    short type = *(short*)(mi + 0x3c);
    (*(short*)&this->field_7c[22]) = type;
    if (type < 0 || type >= 6)
        return;
    if (type == 5) {
        if (!((CSpeech*)this)->Func_4ef030(*(int*)(mi + 4)))
            return;
    } else {
        short v = *(short*)(mi + 0x42);
        (*(short*)&this->field_7c[24]) = v;
        if (v < 0)
            return;
        ((CPedModelInfo*)mi)->Func_4d1510();
    }
    mi = gModelInfos[m];
    unsigned short t = *(unsigned short*)(mi + 0x3c);
    if (t > 5)
        return;
    if (t != 5) {
        int vt = *(int*)(mi + 0x28);
        if (vt != 5 && vt != 0x16) {
            (*(short*)&this->field_7c[26]) = 0;
            d[0x90] = 1;
            return;
        }
        (*(short*)&this->field_7c[26]) = 1;
    }
    d[0x90] = 1;
}

// 0x4f1c60
bool CAEPedSpeechAudioEntity::CanPedHoldConversation() { return CanPedSayGlobalContext(0xa9); }


// 0x4ee170
void CAEPedSpeechSlot::Reset() {
    SoundID = -1;
    SoundBankID = -1;
    GlobalContext = -1;
    Status = 0;
    AudioEntity = 0;
    Sound = 0;
    StartPlaybackTime = 0;
    PedAudioType = -1;
    ReservedForPedConversation = 0;
    ReservedForPlayerConversation = 0;
    ForceAudible = 0;
}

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
