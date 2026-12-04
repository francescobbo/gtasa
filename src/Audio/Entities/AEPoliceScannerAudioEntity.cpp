#include "AEAudioUtility.h"
#include "AEAudioPlatform.h"
#include "AEPedSpeechState.h"
#include "AEAudioGameState.h"
#include "AEAudioHardware.h"
#include "AESoundManager.h"
#include "AudioEngine.h"
#include "AEVehicleAudioState.h"
#include "AEPoliceScannerState.h"
// Police scanner dialogue loading, playback and report scheduling.
#include "AEAudioEntity.h"

#include "Ped.h"
#include "Speech.h"
#include "PedModelInfo.h"
#include "Matrix.h"
#include "Intel.h"
#include "AEAudioEntity.h"
#include "BaseModelInfo.h"
// audio4S: what the ped says (event 0x34 only)
// resets the scripted speech (the pain voice state): front-end event 0x30, timers, the 5 records
// 0x4f1eb0
void Func_4f1eb0() {
    AudioEngine.ReportFrontendAudioEvent(0x30, 0.0f, 1.0f);
    g_bf1304 = 0.0f;
    g_bf135c = gAudioTimeMs + g_938388;
    g_bf1358 = 0;
    unsigned short one = 1;
    gScannerSlotStateWords[0] = gScannerSlotStateWords[1] = one | (one << 16);
    *(unsigned short*)&gScannerSlotStateWords[2] = one;
    g_bf1354 = 0;
    gScannerCurrentReport = 0;
    g_bf1308 = 0;
    int i = 0;
    int n = 5;
    do {
        gScannerReports.IDs[i + 11] = -1;
        gScannerReports.IDs[i + 10] = -1;
        gScannerReports.IDs[i + 1] = -1;
        gScannerReports.IDs[i] = -1;
        i += 2;
    } while (--n);
}

// loads the 5 report sounds (records at *0xbf131c, state per record at 0xbf1320: 0 to load,
// 1 none, 2 loading, 3 loaded) into bank slots 0x21..0x25; state 4 once all are done
// 0x4f1f50
void Func_4f1f50() {
    bool done = true;
    if (!gScannerCurrentReport)
        return;
    short* state = (short*)&gScannerSlotStateWords[0];
    for (int i = 0; i < 5; i++) {
        short* r = (short*)gScannerCurrentReport + i * 2;
        if (state[i] == 0) {
            if (r[0] < 0 || r[1] < 0)
                state[i] = 1;
            else {
                if (!IsVeryBusy()) {
                    AEAudioHardware.LoadSound(r[0], r[1], i + 0x21);
                    state[i] = 2;
                }
                done = false;
            }
        } else if (state[i] == 2) {
            if (AEAudioHardware.IsSoundLoaded(r[0], r[1], i + 0x21))
                state[i] = 3;
            else
                done = false;
        }
    }
    if (done)
        g_bf1358 = 4;
}

// 0x4f2120
void CAEPoliceScannerAudioEntity::Reset() {
    if (g_bf1358) {
        g_bf1308 = 1;
        if (g_bf130c) {
            g_bf130c->StopSoundAndForget();
            g_bf130c = 0;
        }
        Func_4f1eb0();
    }
    Func_4f1eb0();
}

#include "AESound.h"
// plays the next loaded report sound (state 3 -> 5, scanner state 7); none left: the intro / outro
// events, and on the first call the records at 0xbf132c are taken (scanner state 2), else reset
// 0x4f21f0
void CAEPoliceScannerAudioEntity::PlayNextDialogueSound() {
    CAESound s;
    CVector origin = {0.0f, 1.0f, 0.0f};
    short* state = (short*)&gScannerSlotStateWords[0];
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
        s.Initialise(i + 0x21, ((short*)gScannerCurrentReport)[i * 2 + 1], this, origin, vol, 1.0f, 1.0f, 1.0f, false, 0,
                     0.0f, 0);
        s.m_Event = 0xa4;
        (&s)->m_ClientVariable = (float)i;
        s.m_Flags = 0x107;
        g_bf130c = AESoundManager.RequestNewSound(&s);
        if (g_bf130c) {
            state[i] = 5;
            g_bf1358 = 7;
        }
        return;
    }
    AudioEngine.ReportFrontendAudioEvent(0x31, g_bf1360 + g_bf1304, 1.0f);
    AudioEngine.ReportFrontendAudioEvent(0x30, 0.0f, 1.0f);
    if (g_bf1310 == 0) {
        g_bf1310 = 1;
        gScannerCurrentReport = gScannerReports.IDs;
        short* ids = (short*)gScannerReports.IDs;
        unsigned n = 5;
        do {
            *state++ = ids[0] < 0 || ids[1] < 0 ? 1 : 0;
            ids += 2;
        } while (--n);
        g_bf1314 = gAudioTimeMs + g_938390;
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
// 0x89a110 target: ??__Eg_bf1300@@YAXXZ
float g_bf1300 = g_938380 * 10.0; // 0xbf1300

// ---- written in the bulk pass
#include "Vehicle.h"
#include "IntelView.h"
#include "Weapon.h"

// the ped weapon audio's events by the ped's current weapon (+0xa0 initialised, +0xa4 the ped)

// the two lists of a report, unless one is going on
// 0x4f1de0
void PopulateScannerDialogueLists(int* a, int* b) {
    if (g_bf1358)
        return;
    for (int i = 0; i < 5; i++) {
        (&gScannerReports.Pairs[5])[i] = a[i];
        ((int*)gScannerReports.IDs)[i] = b[i];
    }
}

// the states of the current list's sounds: 1 none, 0 to load
// 0x4f1e40
void PrepSlots() {
    short* state = (short*)&gScannerSlotStateWords[0];
    short* r = (short*)gScannerCurrentReport;
    if (!r)
        return;
    unsigned n = 5;
    do {
        *state++ = r[0] < 0 || r[1] < 0 ? 1 : 0;
        r += 2;
    } while (--n);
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
        g_bf130c->StopSoundAndForget();
        g_bf130c = 0;
    }
    Func_4f1eb0();
}

extern void* gVtbl_CAEPoliceScannerAudioEntity_8a9000[]; // 0x8a9000
// 0x4f2090
void CAEPoliceScannerAudioEntity::Dtor_4f2090() {
    *(void**)this = gVtbl_CAEPoliceScannerAudioEntity_8a9000;
    if (g_bf1354 == this && g_bf1358) {
        g_bf1308 = 1;
        if (g_bf130c) {
            g_bf130c->StopSoundAndForget();
            g_bf130c = 0;
        }
        Func_4f1eb0();
    }
    *(void**)this = gAudioEntityVtable;
    ((CAESound*)((char*)this + 8))->~CAESound();
}

// 0x4f1e40, called with this in ecx (the original's call site); the callee ignores it
void __fastcall PrepSlotsThiscall(void* self); // 0x4f1e40 (fastcall: this in ecx, no stack args, like the original's call)
// 0x4f2160
void CAEPoliceScannerAudioEntity::PlayPoliceScannerDialogue(short* a, short* b) {
    unsigned now = gAudioTimeMs;
    if (g_bf1358 || now < g_bf135c || gCameraWideScreenOn || g_bf1309)
        return;
    PopulateScannerDialogueLists((int*)a, (int*)b);
    g_bf1310 = 0;
    gScannerCurrentReport = (short*)&gScannerReports.Pairs[5];
    g_bf1354 = this;
    PrepSlotsThiscall(this); // the original's call: this in ecx
    g_bf1358 = 2;
    g_bf1318 = now + g_93838c;
    g_bf1314 = now + g_938390;
}

char* FindSmallestZone_585d70(CVector* pos, int a); // 0x585d70 (a zone: +0x8 its 8-char label, +0x10 x1 y1 z1 x2 y2 shorts)
char* GetPlayerInfo_560f00(int i);                  // 0x560f00 (+0x21c its police scanner)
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
    for (i = 0; label[0] != gScannerZoneLabels_9383e0[i][0] || label[1] != gScannerZoneLabels_9383e0[i][1] || gScannerZoneSfx_9389f0[i] < 0;) {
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
            a[2][0] = 0x95;
            a[2][1] = 2;
            northSouth = true;
        } else if (pos->y < cy - h) {
            a[2][0] = 0x95;
            a[2][1] = 3;
            northSouth = true;
        }
        if (pos->x > cx + w) {
            a[3][0] = 0x95;
            a[3][1] = 1;
        } else if (pos->x < cx - w) {
            a[3][0] = 0x95;
            a[3][1] = 4;
        } else if (!northSouth) {
            a[3][0] = 0x95;
            a[3][1] = 0;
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
                b[4][0] = 0x96;
                b[4][1] = 2;
            } else {
                if (in->GetTaskJetPack())
                    goto report;
                b[4][0] = 0x96;
                b[4][1] = 4;
            }
            b[0][0] = 0x96;
            b[0][1] = 7;
        } else {
            CVehicle* v = (ped->field_58c);
            unsigned k;
            if (v && (k = (unsigned)*((char*)v + 0x1d4)) < 0x2e && gScannerVehSfx_938c40[k] >= 0) {
                b[0][0] = 0x96;
                b[0][1] = 7;
                b[1][0] = 0x96;
                b[1][1] = k == 0x19 || k == 0x1d || k == 0x1e || k == 0x25 || k == 0x29 || k == 0x22 ? 3 : 1;
                if (gScannerVehColoured_938c9c[k]) {
                    if (v->GetRemapIndex() == -1) {
                        unsigned char c = *((unsigned char*)v + 0x434);
                        if (c && c < 0x7f && gScannerColourSfx_938cd0[c] >= 0) {
                            b[3][0] = 0x94;
                            b[3][1] = gScannerColourSfx_938cd0[c];
                        }
                    } else {
                        b[3][0] = 0x94;
                        b[3][1] = 4;
                    }
                }
                b[4][0] = 0x98;
                b[4][1] = gScannerVehSfx_938c40[k];
            }
        }
    }
report:
    PlayPoliceScannerDialogue(&a[0][0], &b[0][0]);
}

// units.txt row 0x4f28bf-0x4f2a20 (follows CAEPoliceScannerAudioEntity; its static state at 0xbf1300..).

// the police scanner's per-frame service: state 2 waits (0x4f1f50) until its time, 4 plays the
// intro events (0x31, 0x2f) then 5 waits 300 ms for the report (0x4f21f0, state 7); an abort
// (0xbf1308, forced by 0xbfc485) resets it
// 0x4f28c0
void CAEPoliceScannerAudioEntity::Service() {
    if (gCameraWideScreenOn && g_bf1358)
        g_bf1308 = 1;
    switch (g_bf1358) {
        case 0:
            return;
        case 1:
            return;
        case 3:
            return;
        case 6:
            return;
        case 7:
            return;
        case 2:
            if (gAudioTimeMs > g_bf1314) {
                Func_4f1eb0();
                return;
            }
            if (g_bf1308) {
                Func_4f1eb0();
                return;
            }
            Func_4f1f50();
            return;
        case 4:
            if (g_bf1308) {
                Func_4f1eb0();
                return;
            }
            if (gAudioTimeMs < g_bf1318)
                return;
            g_bf1304 = gVehicleAudioRadioDriver ? 0.0f : -8.0f;
            AudioEngine.ReportFrontendAudioEvent(0x31, g_bf1360 + g_bf1304, 1.0f);
            AudioEngine.ReportFrontendAudioEvent(0x2f, -6.0f + g_bf1304, 1.0f);
            g_bf1318 = gAudioTimeMs + g_93839c;
            g_bf1358 = 5;
            return;
        case 5:
            if (g_bf1308) {
                Func_4f1eb0();
                return;
            }
            if (gAudioTimeMs < g_bf1318)
                return;
            if (!g_bf1354)
                return;
            g_bf1358 = 7;
            g_bf1354->PlayNextDialogueSound();
            return;
    }
}

// units.txt row 0x4f2820-0x4f28bf: CAEPoliceScannerAudioEntity's sound callback.
#include "AEAudioEntity.h"
#include "AESound.h"

// a report sound: ended (or near its end, unless sfx bank 0x25) the next one starts; a cut report fades
// 0x4f2820
void CAEPoliceScannerAudioEntity::UpdateParameters(CAESound* sound, short playPos) {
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
        PlayNextDialogueSound(); // the call written in each branch (the original has it twice; the merged one reloads ecx)
    } else {
        if (g_bf1308) {
            sound->m_Volume -= g_938398;
            return;
        }
        if (sound->m_Length <= 0 || pos <= sound->m_Length - g_938394 || sound->m_BankSlotId == 0x25)
            return;
        sound->SetFlags(4, 0);
        g_bf130c = 0;
        PlayNextDialogueSound();
    }
}

#include "AEPoliceScannerAudioEntityData.inc"
