#include "AEPoliceScannerAudioEntity.h"
#include "Common.h"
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

#include "Ped.h"
#include "Wanted.h"
#include "PedIntelligence.h"
#include "AESound.h"
#include "Vehicle.h"
#include "Weapon.h"
#include "Timer.h"
// A dialogue entry is a bank/sound pair. Per-entry construction retains the native WORD stores.
struct ScannerReportSound {
    short Bank, Sound;
    ScannerReportSound() { Bank = -1; Sound = -1; }
};

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies).
// 0x89a110 target: ??__EgGameAccelerationConstX10_AEPoliceScannerAudioEntity@@YAXXZ
float gGameAccelerationConstX10_AEPoliceScannerAudioEntity = gGameAccelerationConst_AEPoliceScannerAudioEntity * 10.0; // 0xbf1300
struct CZone* FindSmallestZone(float* pos, char skipFlagged); // 0x585d70 (TheZones.cpp) (a zone: +0x8 its 8-char label, +0x10 x1 y1 z1 x2 y2 shorts)

// Availability test recovered from the original unit; name describes behavior, class ownership unresolved.
// 0x4f1e80
bool IsPoliceScannerAvailable() {
    if (gScannerPlaybackState)
        return false;
    if (gTimeMs < gNextNewScannerDialogueTime)
        return false;
    if (gCamera.m_WideScreenOn)
        return false;
    bool enabled = !gScannerDisabled;
    return enabled;
}

// audio4S: what the ped says (event 0x34 only)
// resets the scripted speech (the pain voice state): front-end event 0x30, timers, the 5 records
// 0x4f1eb0
void Func_4f1eb0() {
    AudioEngine.ReportFrontendAudioEvent(0x30, 0.0f, 1.0f);
    gScannerVolumeOffset = 0.0f;
    gNextNewScannerDialogueTime = gTimeMs + gScannerDialogueIntervalMs;
    gScannerPlaybackState = 0;
    unsigned short one = 1;
    gScannerSlotStateWords.words[0] = gScannerSlotStateWords.words[1] = one | (one << 16);
    gScannerSlotStateWords.state[4] = one;
    gScannerPSControlling = 0;
    gScannerCurrentReport = 0;
    CAEPoliceScannerAudioEntity::s_bStoppingScanner = 0;
    int i = 0;
    int n = 5;
    do {
        gScannerReportIntro.IDs[i + 1] = -1;
        gScannerReportIntro.IDs[i] = -1;
        gScannerReportTail.IDs[i + 1] = -1;
        gScannerReportTail.IDs[i] = -1;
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
    int bankSlot = 0x21;
    int i = 0;
    for (short n = 0; n < 5; n++) {
        switch (gScannerSlotStateWords.state[n]) {
        case 0:
            if (gScannerCurrentReport[i] < 0 || gScannerCurrentReport[i + 1] < 0)
                gScannerSlotStateWords.state[n] = 1;
            else {
                if (!(char)IsVeryBusy()) {
                    AEAudioHardware.LoadSound((unsigned short)gScannerCurrentReport[i],
                                               (unsigned short)gScannerCurrentReport[i + 1], bankSlot);
                    gScannerSlotStateWords.state[n] = 2;
                }
                done = false;
            }
            break;
        case 2:
            if (AEAudioHardware.IsSoundLoaded((unsigned short)gScannerCurrentReport[i],
                                               (unsigned short)gScannerCurrentReport[i + 1], bankSlot))
                gScannerSlotStateWords.state[n] = 3;
            else
                done = false;
            break;
        }
        bankSlot++;
        i += 2;
    }
    if (done)
        gScannerPlaybackState = 4;
}

// 0x4f2120
void CAEPoliceScannerAudioEntity::Reset() {
    if (gScannerPlaybackState) {
        CAEPoliceScannerAudioEntity::s_bStoppingScanner = 1;
        if (CAEPoliceScannerAudioEntity::s_pSound) {
            CAEPoliceScannerAudioEntity::s_pSound->StopSoundAndForget();
            CAEPoliceScannerAudioEntity::s_pSound = 0;
        }
        Func_4f1eb0();
    }
    Func_4f1eb0();
}

// plays the next loaded report sound (state 3 -> 5, scanner state 7); none left: the intro / outro
// events, and on the first call the records at 0xbf132c are taken (scanner state 2), else reset
// 0x4f21f0
void CAEPoliceScannerAudioEntity::PlayNextDialogueSound() {
    CAESound s;
    CVector origin = CVector(0.0f, 1.0f, 0.0f);
    short* state = gScannerSlotStateWords.state;
    short i;
    for (i = 0; i < 5; i++)
        if (state[i] == 5)
            break;
    if (i == 5)
        i = 0;
    for (; i < 5; i++) {
        if (state[i] != 3)
            continue;
        float vol = (float)gFrontendVolumes[0xa4] + gScannerVolumeOffset;
        s.Initialise(i + 33, gScannerCurrentReport[i * 2 + 1], this, origin, vol, 1.0f, 1.0f, 1.0f, false, 0,
                     0.0f, 0);
        s.m_Event = 0xa4;
        (&s)->m_ClientVariable = (float)i;
        s.m_Flags = 0x107;
        CAEPoliceScannerAudioEntity::s_pSound = AESoundManager.RequestNewSound(&s);
        if (CAEPoliceScannerAudioEntity::s_pSound) {
            state[i] = 5;
            gScannerPlaybackState = 7;
        }
        return;
    }
    AudioEngine.ReportFrontendAudioEvent(0x31, gScannerClickVolumeOffset + gScannerVolumeOffset, 1.0f);
    AudioEngine.ReportFrontendAudioEvent(0x30, 0.0f, 1.0f);
    if (CAEPoliceScannerAudioEntity::s_nSectionPlaying == 0) {
        CAEPoliceScannerAudioEntity::s_nSectionPlaying = 1;
        gScannerCurrentReport = gScannerReportTail.IDs;
        short* ids = gScannerReportTail.IDs;
        unsigned n = 5;
        do {
            *state++ = ids[0] < 0 || ids[1] < 0 ? 1 : 0;
            ids += 2;
        } while (--n);
        CAEPoliceScannerAudioEntity::s_nAbortPlaybackTime = gTimeMs + gScannerLoadTimeoutMs;
        CAEPoliceScannerAudioEntity::s_nPlaybackStartTime = 0;
        gScannerPlaybackState = 2;
    } else
        Func_4f1eb0();
}

// 0x4f2420
void CAEPoliceScannerAudioEntity::DisableScanner(char a0, int a1) {
    gScannerDisabled = 1;
    if (a0 && gScannerPlaybackState && gScannerPSControlling) {
        StopScanner(a1);
        return;
    }
}

// ---- written in the bulk pass

// the ped weapon audio's events by the ped's current weapon (+0xa0 initialised, +0xa4 the ped)

// the two lists of a report, unless one is going on
// 0x4f1de0
void PopulateScannerDialogueLists(int* a, int* b) {
    if (gScannerPlaybackState)
        return;
    for (short i = 0; i < 5; i++) {
        gScannerReportIntro.Pairs[i] = a[i];
        gScannerReportTail.Pairs[i] = b[i];
    }
}

// the states of the current list's sounds: 1 none, 0 to load
// 0x4f1e40
void CAEPoliceScannerAudioEntity::PrepSlots() {
    short* report = gScannerCurrentReport;
    if (!report)
        return;
    short* state = gScannerSlotStateWords.state;
    unsigned n = 5;
    do {
        if (report[0] < 0 || report[1] < 0)
            *state = 1;
        else
            *state = 0;
        report += 2;
        state++;
    } while (--n);
}

// clears the flag DisableScanner (0x4f2420) sets
// 0x4f2040
void CAEPoliceScannerAudioEntity::EnableScanner() { gScannerDisabled = 0; }

// a report going on is cut (its sound stopped when stopNow)
// 0x4f2050
void CAEPoliceScannerAudioEntity::StopScanner(int stopNow) {
    if (!gScannerPlaybackState)
        return;
    CAEPoliceScannerAudioEntity::s_bStoppingScanner = 1;
    if (!(char)stopNow)
        return;
    if (CAEPoliceScannerAudioEntity::s_pSound) {
        CAEPoliceScannerAudioEntity::s_pSound->StopSoundAndForget();
        CAEPoliceScannerAudioEntity::s_pSound = 0;
    }
    Func_4f1eb0();
}

// 0x4f2090
CAEPoliceScannerAudioEntity::~CAEPoliceScannerAudioEntity() {
    if (gScannerPSControlling == this && gScannerPlaybackState) {
        CAEPoliceScannerAudioEntity::s_bStoppingScanner = 1;
        if (CAEPoliceScannerAudioEntity::s_pSound) {
            CAEPoliceScannerAudioEntity::s_pSound->StopSoundAndForget();
            CAEPoliceScannerAudioEntity::s_pSound = 0;
        }
        Func_4f1eb0();
    }
}

// 0x4f2160
void CAEPoliceScannerAudioEntity::PlayPoliceScannerDialogue(short* a, short* b) {
    if (gScannerPlaybackState)
        return;
    unsigned now = gTimeMs;
    if (now < gNextNewScannerDialogueTime || gCamera.m_WideScreenOn || gScannerDisabled)
        return;
    PopulateScannerDialogueLists((int*)a, (int*)b);
    gScannerPSControlling = this;
    CAEPoliceScannerAudioEntity::s_nSectionPlaying = 0;
    gScannerCurrentReport = gScannerReportIntro.IDs;
    PrepSlots(); // the original's call: this in ecx
    gScannerPlaybackState = 2;
    CAEPoliceScannerAudioEntity::s_nPlaybackStartTime = now + gScannerLoadDelayMs;
    CAEPoliceScannerAudioEntity::s_nAbortPlaybackTime = now + gScannerLoadTimeoutMs;
}

// a crime report (event 0xa4, crimes 2..0x16): "a crime" + the crime, the zone (with a direction for
// big ones), then the suspect: on foot / in a vehicle of a kind and colour
// 0x4f2460
void CAEPoliceScannerAudioEntity::AddAudioEvent_4f2460(int ev, int crime, CVector* pos) {
    CPed* ped = 0;
    ScannerReportSound a[5], b[5];
    bool northSouth = false;
    if (ev != 0xa4 || (unsigned)(crime - 2) > 0x14)
        return;
    a[0].Bank = 0x96;
    a[0].Sound = gScannerRand_9383a8[RandomTrackIndex(0, 3)];
    a[1].Bank = 0x97;
    a[1].Sound = gScannerCrime_9383b0[crime];
    CZone* z = FindSmallestZone(&pos->x, 1);
    if (!z)
        return;
    int labelFirst = ((int*)z->label)[0];
    int labelSecond = ((int*)z->label)[1];
    short* box = &z->x1;
    int i;
    for (i = 0; labelFirst != gScannerZoneLabels_9383e0[i][0] || labelSecond != gScannerZoneLabels_9383e0[i][1] || gScannerZoneSfx_9389f0[i] < 0;) {
        if (++i >= 0xc2)
            return;
    }
    if (gScannerZoneDir_938b78[i]) {
        float w = (float)(box[3] - box[0]);
        float h = (float)(box[4] - box[1]);
        float cx = (float)(box[0] + w * 0.5);
        float cy = (float)(box[1] + h * 0.5);
        float quarterWidth = (float)(w * 0.25);
        float quarterHeight = (float)(h * 0.25);
        if (pos->y > (float)(quarterHeight + cy)) {
            a[2].Bank = 0x95;
            a[2].Sound = 2;
            northSouth = true;
        } else if (pos->y < (float)(cy - quarterHeight)) {
            a[2].Bank = 0x95;
            a[2].Sound = 3;
            northSouth = true;
        }
        if (pos->x > (float)(cx + quarterWidth)) {
            a[3].Bank = 0x95;
            a[3].Sound = 1;
        } else if (pos->x < (float)(cx - quarterWidth)) {
            a[3].Bank = 0x95;
            a[3].Sound = 4;
        } else if (!northSouth) {
            a[3].Bank = 0x95;
            a[3].Sound = 0;
        }
    }
    a[4].Bank = 0x93;
    a[4].Sound = gScannerZoneSfx_9389f0[i];
    for (int p = 0; p < 2; p++)
        if (&FindPlayerWanted(p)->m_policeScanner == this)
            ped = (CPed*)FindPlayerPed(p);
    if (ped) {
        if (ped->m_nPedFlags & 0x100) {
            CVehicle* v = ped->m_pVehicle;
            unsigned k;
            if (v && (k = (unsigned)v->m_vehicleAudio.m_AuSettings.VehicleAudioTypeForName) <= 0x2d && gScannerVehSfx_938c40[k] >= 0) {
                b[0].Bank = 0x96;
                b[0].Sound = 7;
                b[1].Bank = 0x96;
                b[1].Sound = k == 0x19 || k == 0x1d || k == 0x1e || k == 0x25 || k == 0x29 || k == 0x22 ? 3 : 1;
                if (gScannerVehColoured_938c9c[k]) {
                    if (v->GetRemapIndex() != -1) {
                        b[3].Bank = 0x94;
                        b[3].Sound = 4;
                    } else {
                        unsigned char c = v->m_nPrimaryColor;
                        if (c && c < 0x7f && gScannerColourSfx_938cd0[c] >= 0) {
                            b[3].Bank = 0x94;
                            b[3].Sound = gScannerColourSfx_938cd0[c];
                        }
                    }
                }
                b[4].Bank = 0x98;
                b[4].Sound = gScannerVehSfx_938c40[k];
            }
        } else {
if (ped->m_intelligence->GetTaskSwim()) {
                b[4].Bank = 0x96;
                b[4].Sound = 2;
                b[0].Bank = 0x96;
                b[0].Sound = 7;
            } else if (!ped->m_intelligence->GetTaskJetPack()) {
                b[4].Bank = 0x96;
                b[4].Sound = 4;
                b[0].Bank = 0x96;
                b[0].Sound = 7;
            }
        }
    }
    PlayPoliceScannerDialogue(&a[0].Bank, &b[0].Bank);
}

// 0x4f28bf-0x4f2a20 (follows CAEPoliceScannerAudioEntity; its static state at 0xbf1300..).

// the police scanner's per-frame service: state 2 waits (0x4f1f50) until its time, 4 plays the
// intro events (0x31, 0x2f) then 5 waits 300 ms for the report (0x4f21f0, state 7); an abort
// (0xbf1308, forced by 0xbfc485) resets it
// 0x4f28c0
void CAEPoliceScannerAudioEntity::Service() {
    if (gCamera.m_WideScreenOn && gScannerPlaybackState)
        CAEPoliceScannerAudioEntity::s_bStoppingScanner = 1;
    // Matching: bind the delay early, but retain its native load after the frontend callbacks.
    const unsigned& startDelay = gScannerSpeechDelayMs;
    char abortRequested = CAEPoliceScannerAudioEntity::s_bStoppingScanner;
    switch (gScannerPlaybackState) {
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
            if (gTimeMs > CAEPoliceScannerAudioEntity::s_nAbortPlaybackTime) {
                Func_4f1eb0();
                return;
            }
            if (abortRequested) {
                Func_4f1eb0();
                return;
            }
            Func_4f1f50();
            return;
        case 4: {
            if (abortRequested) {
                Func_4f1eb0();
                return;
            }
            if (gTimeMs < CAEPoliceScannerAudioEntity::s_nPlaybackStartTime)
                return;
            gScannerVolumeOffset = gVehicleAudioRadioDriver ? 0.0f : gScannerOutsideVehicleVolumeOffset;
            AudioEngine.ReportFrontendAudioEvent(0x31, gScannerClickVolumeOffset + gScannerVolumeOffset, 1.0f);
            AudioEngine.ReportFrontendAudioEvent(0x2f, gScannerNoiseVolumeOffset + gScannerVolumeOffset, 1.0f);
            CAEPoliceScannerAudioEntity::s_nPlaybackStartTime = gTimeMs + startDelay;
            gScannerPlaybackState = 5;
            return;
        }
        case 5:
            if (abortRequested) {
                Func_4f1eb0();
                return;
            }
            if (gTimeMs < CAEPoliceScannerAudioEntity::s_nPlaybackStartTime)
                return;
            if (!gScannerPSControlling)
                return;
            gScannerPlaybackState = 7;
            gScannerPSControlling->PlayNextDialogueSound();
            return;
    }
}

// 0x4f2820-0x4f28bf: CAEPoliceScannerAudioEntity's sound callback.

// a report sound: ended (or near its end, unless sfx bank 0x25) the next one starts; a cut report fades
// 0x4f2820
void CAEPoliceScannerAudioEntity::UpdateParameters(CAESound* sound, short playPos) {
    short pos = playPos;
    if (pos == -1) {
        CAEPoliceScannerAudioEntity::s_pSound = 0;
        if (CAEPoliceScannerAudioEntity::s_bStoppingScanner) {
            if (!gScannerPlaybackState)
                return;
            CAEPoliceScannerAudioEntity::s_bStoppingScanner = 1;
            Func_4f1eb0();
            return;
        }
        PlayNextDialogueSound(); // the call written in each branch (the original has it twice; the merged one reloads ecx)
    } else {
        if (CAEPoliceScannerAudioEntity::s_bStoppingScanner) {
#ifdef GTA_PORT
            // Port: the scanner stop fade stepped per frame, 5.5x faster at 165 fps (docs/fps S19). Step scaled to a
            // 30 fps frame (PortK() is exactly 1 at 30 fps or slower).
            sound->m_Volume -= gScannerStopFadeStepDb * PortK();
#else
            sound->m_Volume -= gScannerStopFadeStepDb;
#endif
            return;
        }
        if (sound->m_Length <= 0 || pos <= sound->m_Length - gScannerNextSoundOverlapMs || sound->m_BankSlotId == 0x25)
            return;
        sound->SetFlags(4, 0);
        CAEPoliceScannerAudioEntity::s_pSound = 0;
        PlayNextDialogueSound();
    }
}

#include "AEPoliceScannerAudioEntityData.inc"
