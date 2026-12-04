// Police scanner dialogue loading, playback and report scheduling.
extern char g_bf1309; // 0xbf1309
extern int g_bf1354; // 0xbf1354
extern short g_bf1358; // 0xbf1358


#include "Ped.h"
#include "AudioEngine.h"
#include "Speech.h"
#include "PedModelInfo.h"
#include "Matrix.h"
#include "Intel.h"
#include "AEAudioEntity.h"
#include "BaseModelInfo.h"
extern CBaseModelInfo* gModelInfos[];                         // 0xb12818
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
extern CAudioEngine gAudio; // 0x93c998
extern float g_bf1304;                     // 0xbf1304
extern unsigned g_bf135c;                  // 0xbf135c
extern unsigned gTimeMs;             // 0xc0fd74
extern unsigned g_938388;                  // 0x938388
extern int g_bf1320; // 0xbf1320
extern int g_bf1324; // 0xbf1324
extern int g_bf1328; // 0xbf1328
extern int g_bf131c; // 0xbf131c
extern char g_bf1308;                  // 0xbf1308
extern short gArr_bf132c[20];              // 0xbf132c (5 records of 4 shorts)
// resets the scripted speech (the pain voice state): front-end event 0x30, timers, the 5 records
// 0x4f1eb0
void Func_4f1eb0() {
    gAudio.ReportFrontendAudioEvent(0x30, 0.0f, 1.0f);
    g_bf1304 = 0.0f;
    g_bf135c = gTimeMs + g_938388;
    g_bf1358 = 0;
    g_bf1320 = 0x10001;
    g_bf1324 = 0x10001;
    g_bf1328 = 1;
    g_bf1354 = 0;
    g_bf131c = 0;
    g_bf1308 = 0;
    for (int i = 0; i < 5; i++) {
        gArr_bf132c[i * 2 + 11] = -1;
        gArr_bf132c[i * 2 + 10] = -1;
        gArr_bf132c[i * 2 + 1] = -1;
        gArr_bf132c[i * 2] = -1;
    }
}

struct CHardware_4f1 {                     // 0xbd6f60
    void LoadSound(int a0, int a1, int slot); // 0x4e3340 (requests the sound into the bank slot)
    bool IsSoundLoaded(int a0, int a1, int slot); // 0x4e3360 (is it loaded)
};
extern CHardware_4f1 gHardware_4f1;        // 0xbd6f60
int IsStreamingBusy();                    // 0x4078a0
// loads the 5 report sounds (records at *0xbf131c, state per record at 0xbf1320: 0 to load,
// 1 none, 2 loading, 3 loaded) into bank slots 0x21..0x25; state 4 once all are done
// 0x4f1f50
void Func_4f1f50() {
    bool done = true;
    if (!g_bf131c)
        return;
    short* state = (short*)&g_bf1320;
    for (int i = 0; i < 5; i++) {
        short* r = (short*)g_bf131c + i * 2;
        if (state[i] == 0) {
            if (r[0] < 0 || r[1] < 0)
                state[i] = 1;
            else {
                if (!IsStreamingBusy()) {
                    gHardware_4f1.LoadSound(r[0], r[1], i + 0x21);
                    state[i] = 2;
                }
                done = false;
            }
        } else if (state[i] == 2) {
            if (gHardware_4f1.IsSoundLoaded(r[0], r[1], i + 0x21))
                state[i] = 3;
            else
                done = false;
        }
    }
    if (done)
        g_bf1358 = 4;
}

struct CAESound_4f21 { void Func_4fb700(); }; // 0x4fb700
extern CAESound_4f21* g_bf130c;               // 0xbf130c
// 0x4f2120
void CAEPoliceScannerAudioEntity::Reset() {
    if (g_bf1358) {
        g_bf1308 = 1;
        if (g_bf130c) {
            g_bf130c->Func_4fb700();
            g_bf130c = 0;
        }
        Func_4f1eb0();
    }
    Func_4f1eb0();
}

#include "AESound.h"
extern float g_bf1360;                 // 0xbf1360
extern short g_bf1310;                     // 0xbf1310
extern unsigned g_bf1314;              // 0xbf1314
extern unsigned g_bf1318;              // 0xbf1318
extern unsigned g_938390;                  // 0x938390
extern signed char* gFrontendVolumes;     // 0xc5d0fc
// plays the next loaded report sound (state 3 -> 5, scanner state 7); none left: the intro / outro
// events, and on the first call the records at 0xbf132c are taken (scanner state 2), else reset
// 0x4f21f0
void Func_4f21f0() {
    CAESound s;
    short* state = (short*)&g_bf1320;
    short i;
    for (i = 0; i < 5; i++)
        if (state[i] == 5)
            break;
    if (i == 5)
        i = 0;
    for (; i < 5; i++) {
        if (state[i] != 3)
            continue;
        float vol = (float)gFrontendVolumes[0xa4] + g_bf1304;
        int k = i;
        // the original passes its incoming ecx (unset by the cdecl callers) as the entity
        s.Initialise(i + 0x21, ((short*)g_bf131c)[k * 2 + 1], 0, 0.0f, 1.0f, 0.0f, vol, 1.0f, 1.0f, 1.0f, false, 0,
                     0.0f, 0);
        s.m_Event = 0xa4;
        (&s)->m_ClientVariable = (float)k;
        s.m_Flags = 0x107;
        g_bf130c = (CAESound_4f21*)AESoundManager.RequestNewSound(&s);
        if (g_bf130c) {
            state[k] = 5;
            g_bf1358 = 7;
        }
        return;
    }
    gAudio.ReportFrontendAudioEvent(0x31, g_bf1360 + g_bf1304, 1.0f);
    gAudio.ReportFrontendAudioEvent(0x30, 0.0f, 1.0f);
    if (g_bf1310 == 0) {
        g_bf1310 = 1;
        g_bf131c = (intptr_t)gArr_bf132c;
        for (int j = 0; j < 5; j++)
            state[j] = (gArr_bf132c[j * 2] < 0 || gArr_bf132c[j * 2 + 1] < 0) ? 1 : 0;
        g_bf1314 = gTimeMs + g_938390;
        g_bf1318 = 0;
        g_bf1358 = 2;
    } else
        Func_4f1eb0();
}

// 0x4f2420
void CAEPoliceScannerAudioEntity::DisableScanner(char a0, int a1) {
    g_bf1309 = 1;
    if (a0 && g_bf1358 && g_bf1354) {
        StopScanner(a1);
        return;
    }
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_938380; // 0x938380
// 0x89a110 target: ??__Eg_bf1300@@YAXXZ
float g_bf1300 = g_938380 * 10.0; // 0xbf1300

// ---- written in the bulk pass
#include "Vehicle.h"
#include "IntelView.h"
#include "Weapon.h"

// the ped weapon audio's events by the ped's current weapon (+0xa0 initialised, +0xa4 the ped)


extern int g_bf1340[5];                // 0xbf1340 (the report's first list, 5 {bank, sfx})
// the two lists of a report, unless one is going on
// 0x4f1de0
void PopulateScannerDialogueLists(int* a, int* b) {
    if (g_bf1358)
        return;
    for (int i = 0; i < 5; i++) {
        g_bf1340[i] = a[i];
        ((int*)gArr_bf132c)[i] = b[i];
    }
}

// the states of the current list's sounds: 1 none, 0 to load
// 0x4f1e40
void PrepSlots() {
    short* r = (short*)g_bf131c;
    if (!r)
        return;
    short* state = (short*)&g_bf1320;
    for (int i = 0; i < 5; i++, r += 2)
        state[i] = r[0] < 0 || r[1] < 0 ? 1 : 0;
}

// a report going on is cut (its sound stopped when stopNow)
// 0x4f2050
void CAEPoliceScannerAudioEntity::StopScanner(int stopNow) {
    if (!g_bf1358)
        return;
    g_bf1308 = 1;
    if (!(char)stopNow)
        return;
    if (g_bf130c) {
        g_bf130c->Func_4fb700();
        g_bf130c = 0;
    }
    Func_4f1eb0();
}

extern void* gVtbl_CAEPoliceScannerAudioEntity_8a9000[]; // 0x8a9000
extern void* gVtbl_CAEAudioEntity_8a3170[];              // 0x8a3170
// 0x4f2090
void CAEPoliceScannerAudioEntity::Dtor_4f2090() {
    *(void**)this = gVtbl_CAEPoliceScannerAudioEntity_8a9000;
    if ((void*)g_bf1354 == this && g_bf1358) {
        g_bf1308 = 1;
        if (g_bf130c) {
            g_bf130c->Func_4fb700();
            g_bf130c = 0;
        }
        Func_4f1eb0();
    }
    *(void**)this = gVtbl_CAEAudioEntity_8a3170;
    ((CAESound*)((char*)this + 8))->~CAESound();
}

extern unsigned g_93838c; // 0x93838c
int RandomTrackIndex(int lo, int hi); // 0x4e4240
// 0x4f2160
void CAEPoliceScannerAudioEntity::PlayPoliceScannerDialogue(short* a, short* b) {
    unsigned now = gTimeMs;
    if (g_bf1358 || now < g_bf135c || g_bfc485 || g_bf1309)
        return;
    PopulateScannerDialogueLists((int*)a, (int*)b);
    g_bf1310 = 0;
    g_bf131c = (intptr_t)g_bf1340;
    g_bf1354 = (intptr_t)this;
    PrepSlots();
    g_bf1318 = now + g_93838c;
    g_bf1314 = now + g_938390;
    g_bf1358 = 2;
}

char* FindSmallestZone_585d70(CVector* pos, int a);        // 0x585d70 (a zone: +0x8 its 8-char label, +0x10 x1 y1 z1 x2 y2 shorts)
char* GetPlayerInfo_560f00(int i);                          // 0x560f00 (+0x21c its police scanner)
extern short gScannerRand_9383a8[4];                        // 0x9383a8
extern short gScannerCrime_9383b0[];                        // 0x9383b0
extern int gScannerZoneLabels_9383e0[0xc2][2];              // 0x9383e0 ("ALDEA", ...)
extern short gScannerZoneSfx_9389f0[0xc2];                  // 0x9389f0
extern char gScannerZoneDir_938b78[0xc2];                   // 0x938b78
extern short gScannerVehSfx_938c40[0x2e];                   // 0x938c40
extern char gScannerVehColoured_938c9c[0x2e];               // 0x938c9c
extern short gScannerColourSfx_938cd0[0x7f];                // 0x938cd0
// a crime report (event 0xa4, crimes 2..0x16): "a crime" + the crime, the zone (with a direction for
// big ones), then the suspect: on foot / in a vehicle of a kind and colour
// 0x4f2460
void CAEPoliceScannerAudioEntity::AddAudioEvent_4f2460(int ev, int crime, CVector* pos) {
    short a[5][2], b[5][2];
    for (int i = 0; i < 5; i++)
        a[i][0] = a[i][1] = b[i][0] = b[i][1] = -1;
    bool northSouth = false;
    CPed* ped = 0;
    if (ev != 0xa4 || (unsigned)(crime - 2) > 0x14)
        return;
    a[0][0] = 0x96;
    a[0][1] = gScannerRand_9383a8[RandomTrackIndex(0, 3)];
    a[1][0] = 0x97;
    a[1][1] = gScannerCrime_9383b0[crime];
    char* z = FindSmallestZone_585d70(pos, 1);
    if (!z)
        return;
    int* label = (int*)(z + 8);
    short* box = (short*)(z + 0x10);
    int i;
    for (i = 0; label[0] != gScannerZoneLabels_9383e0[i][0] || label[1] != gScannerZoneLabels_9383e0[i][1]
                || gScannerZoneSfx_9389f0[i] < 0;) {
        if (++i > 0xc1)
            return;
    }
    if (gScannerZoneDir_938b78[i]) {
        float w = (float)(box[3] - box[0]);
        float h = (float)(box[4] - box[1]);
        float cx = (float)(box[0] + w * 0.5);
        float cy = (float)(box[1] + h * 0.5);
        w = (float)(w * 0.25);
        h = (float)(h * 0.25);
        if (pos->y > cy + h) {
            a[2][0] = 0x95; a[2][1] = 2;
            northSouth = true;
        } else if (pos->y < cy - h) {
            a[2][0] = 0x95; a[2][1] = 3;
            northSouth = true;
        }
        if (pos->x > cx + w) {
            a[3][0] = 0x95; a[3][1] = 1;
        } else if (pos->x < cx - w) {
            a[3][0] = 0x95; a[3][1] = 4;
        } else if (!northSouth) {
            a[3][0] = 0x95; a[3][1] = 0;
        }
    }
    a[4][1] = gScannerZoneSfx_9389f0[i];
    a[4][0] = 0x93;
    for (int p = 0; p < 2; p++)
        if (GetPlayerInfo_560f00(p) + 0x21c == (char*)this)
            ped = (CPed*)FindPlayerPed(p);
    if (ped) {
        if (!(ped->field_46c & 0x100)) {
            CIntelView* in = (CIntelView*)ped->m_intelligence;
            if (in->GetTaskSwim()) {
                b[4][0] = 0x96; b[4][1] = 2;
            } else {
                if (in->GetTaskJetPack())
                    goto report;
                b[4][0] = 0x96; b[4][1] = 4;
            }
            b[0][0] = 0x96; b[0][1] = 7;
        } else {
            CVehicle* v = (ped->field_58c);
            unsigned k;
            if (v && (k = (unsigned)*((char*)v + 0x1d4)) < 0x2e && gScannerVehSfx_938c40[k] >= 0) {
                b[0][0] = 0x96; b[0][1] = 7;
                b[1][0] = 0x96;
                b[1][1] = k == 0x19 || k == 0x1d || k == 0x1e || k == 0x25 || k == 0x29 || k == 0x22 ? 3 : 1;
                if (gScannerVehColoured_938c9c[k]) {
                    if (v->GetRemapIndex() == -1) {
                        unsigned char c = *((unsigned char*)v + 0x434);
                        if (c && c < 0x7f && gScannerColourSfx_938cd0[c] >= 0) {
                            b[3][0] = 0x94; b[3][1] = gScannerColourSfx_938cd0[c];
                        }
                    } else {
                        b[3][0] = 0x94; b[3][1] = 4;
                    }
                }
                b[4][0] = 0x98; b[4][1] = gScannerVehSfx_938c40[k];
            }
        }
    }
report:
    PlayPoliceScannerDialogue(&a[0][0], &b[0][0]);
}


#include "AudioEngine.h"
// units.txt row 0x4f28bf-0x4f2a20 (follows CAEPoliceScannerAudioEntity; its static state at 0xbf1300..).
extern CAudioEngine gAudio; // 0x93c998
extern char g_bfc485;          // 0xbfc485
extern short g_bf1358;         // 0xbf1358 the scanner state
extern char g_bf1308;          // 0xbf1308 abort request
extern unsigned g_bf1314;      // 0xbf1314
extern unsigned g_bf1318;      // 0xbf1318
extern int g_bf1354;           // 0xbf1354
extern float g_bf1304;         // 0xbf1304
extern float g_bf1360;         // 0xbf1360
extern int g_bfaf50;           // 0xbfaf50
extern unsigned gTimeMs; // 0xc0fd74
extern unsigned g_93839c;      // 0x93839c (300)
void Func_4f1eb0();            // 0x4f1eb0 reset
void Func_4f1f50();            // 0x4f1f50
void Func_4f21f0();            // 0x4f21f0

// the police scanner's per-frame service: state 2 waits (0x4f1f50) until its time, 4 plays the
// intro events (0x31, 0x2f) then 5 waits 300 ms for the report (0x4f21f0, state 7); an abort
// (0xbf1308, forced by 0xbfc485) resets it
// 0x4f28c0
void CAEPoliceScannerAudioEntity::Service() {
    if (g_bfc485 && g_bf1358)
        g_bf1308 = 1;
    switch (g_bf1358) {
    case 2:
        if (gTimeMs <= g_bf1314 && !g_bf1308) {
            Func_4f1f50();
            return;
        }
        Func_4f1eb0();
        return;
    case 4:
        if (g_bf1308) {
            Func_4f1eb0();
            return;
        }
        if (g_bf1318 <= gTimeMs) {
            g_bf1304 = g_bfaf50 ? 0.0f : -8.0f;
            gAudio.ReportFrontendAudioEvent(0x31, g_bf1360 + g_bf1304, 1.0f);
            gAudio.ReportFrontendAudioEvent(0x2f, -6.0f + g_bf1304, 1.0f);
            g_bf1318 = gTimeMs + g_93839c;
            g_bf1358 = 5;
        }
        return;
    case 5:
        if (g_bf1308) {
            Func_4f1eb0();
            return;
        }
        if (g_bf1318 <= gTimeMs && g_bf1354) {
            g_bf1358 = 7;
            Func_4f21f0();
        }
        return;
    }
}


// units.txt row 0x4f2820-0x4f28bf: CAEPoliceScannerAudioEntity's sound callback.
#include "AEAudioEntity.h"
#include "AESound.h"
struct CAESound_4f21;
extern char g_bf1308;               // 0xbf1308 the report is cut
extern CAESound_4f21* g_bf130c;     // 0xbf130c the report's playing sound
extern short g_bf1358;              // 0xbf1358 the report's state
extern float g_938398;              // 0x938398 (the cut sound's fade per frame)
extern short g_938394;              // 0x938394 (40: ms before a sound's end the next one starts)
void Func_4f1eb0();                 // 0x4f1eb0 resets the report
void Func_4f21f0();                 // 0x4f21f0 plays the report's next sound

// a report sound: ended (or near its end, unless sfx bank 0x25) the next one starts; a cut report fades
// 0x4f2820
void CAEPoliceScannerAudioEntity::UpdateParameters(int s, int playPos) {
    CAESound* sound = (CAESound*)s;
    short pos = (short)playPos;
    if (pos == -1) {
        g_bf130c = 0;
        if (g_bf1308) {
            if (!g_bf1358)
                return;
            g_bf1308 = 1;
            Func_4f1eb0();
            return;
        }
    } else {
        if (g_bf1308) {
            sound->m_Volume -= g_938398;
            return;
        }
        if (sound->m_Length <= 0 || pos <= sound->m_Length - g_938394 || sound->m_BankSlotId == 0x25)
            return;
        sound->SetFlags(4, 0);
        g_bf130c = 0;
    }
    Func_4f21f0();
}
