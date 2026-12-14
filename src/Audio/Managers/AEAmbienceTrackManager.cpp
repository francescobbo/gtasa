#include "AEAudioUtility.h"
#include "AEAudioPlatform.h"
#include "AEAudioGameState.h"
#include "AEAudioHardware.h"
#include "AudioEngine.h"
#include "AudioZones.h"
// Ambient stream selection and playback; names follow the reference project's matching state/layout.
#include "AEAmbienceTrackManager.h"
#include "Pad.h"
#include <math.h>
#include "Timer.h"
#include "Zone.h"
#include "Camera.h"
#include "MenuMgr.h"
// placeholder: the ambience track player (0x4e1900 per frame, 0x4e1040 picks the track): state +8
// (0 start, 1 starting, 2 ready, 3 playing, 4..7 stopping, 8 idle), script track +0xc, the track's
// resume time +0x10 / time stamp +0x14, volume +0x18 (dB), speed +0x1c, track +0x20
// 0x4e0e80
void CAEAmbienceTrackManager::Reset() {
    m_SpecialMissionAmbienceTrackID = -1;
    (char&)m_OverrideRadio = 0;
    m_LastAmbienceOverrodeRadio = 0;
    m_PrevAmbiencePlayTimeMs = -1;
    m_PrevAmbienceStopTimeMs = 0;
    m_StartAmbienceAtBeginning = 0;
    m_AmbienceRadioStation = -1;
}

// 0x4e0ea0
void CAEAmbienceTrackManager::StopAmbienceTrack() {
    if (m_AmbienceStatus == 0 || m_AmbienceStatus == 1 || m_AmbienceStatus == 2 || m_AmbienceStatus == 3)
        m_AmbienceStatus = 4;
    (char&)m_OverrideRadio = 0;
    m_LastAmbienceOverrodeRadio = 0;
    m_StartAmbienceAtBeginning = 0;
}

// 0x4e0ed0
char CAEAmbienceTrackManager::IsAmbienceTrackActive() { return m_AmbienceStatus != 8; }

// 0x4e0f20
bool CAEAmbienceTrackManager::HasRadioStation() { return m_AmbienceRadioStation >= 0 ? true : false; }

// 0x4e0f30
void CAEAmbienceTrackManager::PlaySpecialMissionAmbienceTrack(int a0) { m_SpecialMissionAmbienceTrackID = a0; }

// 0x4e0f40
void CAEAmbienceTrackManager::StopSpecialMissionAmbienceTrack() {
    if (m_AmbienceStatus == 0 || m_AmbienceStatus == 1 || m_AmbienceStatus == 2 || m_AmbienceStatus == 3)
        m_AmbienceStatus = 4;
    m_SpecialMissionAmbienceTrackID = -1;
    (char&)m_OverrideRadio = 0;
    m_LastAmbienceOverrodeRadio = 0;
    m_PrevAmbiencePlayTimeMs = -1;
    m_PrevAmbienceStopTimeMs = 0;
    m_StartAmbienceAtBeginning = 0;
    m_AmbienceRadioStation = -1;
}

// the track starts sounding: the channel at full speed, its volume, flags 0x21
// 0x4e0f80
void CAEAmbienceTrackManager::StartTrackPlayback() {
    AEAudioHardware.DisableBassEq();
    AEAudioHardware.SetChannelVolume((unsigned short&)m_HwClientHandle, 0, m_Volume, 0);
    AEAudioHardware.SetChannelFlags((unsigned short&)m_HwClientHandle, 0, 0x21);
    AEAudioHardware.StartTrackPlayback();
}

// the speed (0 while paused / in the menu)
// 0x4e0fd0
void CAEAmbienceTrackManager::CheckForPause() {
    float v = (!gUserPause && !gCodePause && !gMenu.m_MainMenu) ? m_FreqFactor : 0.0f;
    AEAudioHardware.SetChannelFrequencyScalingFactor((unsigned short&)m_HwClientHandle, 0, v);
    AEAudioHardware.SetChannelFrequencyScalingFactor((unsigned short&)m_HwClientHandle, 0, v);
}

// the object at 0x93c998 (CAudioEngine) whose method 0x5132f0 is a thunk that loads its own ecx (0x91e68c)
class CAudioEngine; // Audio.h
int Func_56f630();  // 0x56f630

static __forceinline CVector* CamPos_4e1() { return gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos(); }
static inline float CamZ_4e1() { return gCamera.m_matrix ? gCamera.m_matrix->pos.z : gCamera.m_placement.z; }

// picks the track (script, ambient level, audio zone, or the sea / altitude one 0xae) and fades
// its volume / speed; a zone may want a radio station instead
// 0x4e1040
void CAEAmbienceTrackManager::UpdateAmbienceTrackAndVolume() {
    float vol = -6.0f;
    float speed;
    int special = m_SpecialMissionAmbienceTrackID;
    signed char oldStation = m_AmbienceRadioStation;
    int track = -1;
    bool level = false;
    (char&)m_OverrideRadio = 0;
    m_StartAmbienceAtBeginning = 0;
    m_AmbienceRadioStation = -1;
    if (special >= 0) {
        track = special;
        m_StartAmbienceAtBeginning = 1;
        (char&)m_OverrideRadio = 1;
    } else if (gSandstorm > 0.0f) {
        if (!gCurrArea && !PlayerNoRain() && !WheelEffectsInterior()) {
            track = 0xa7;
            vol = (float)(log10(gSandstorm) * 20.0 - 6.0);
        }
        level = true;
    }
    if (track == -1) {
        short id;
        CVector zpos, d;
        if (gNumActiveAudioSpheres > 0) {
            id = gAudioSpheres_bfbfe0[gActiveAudioSphereIndices[0]].m_nAudioZone;
            zpos = gAudioSpheres_bfbfe0[gActiveAudioSphereIndices[0]].m_Centre;
        } else if (gNumActiveAudioBoxes > 0) {
            id = gAudioBoxes_bfb110[gActiveAudioBoxIndices[0]].m_nAudioZone;
        } else
            goto chosen;
        if (id >= 0) {
            switch (id) {
                // the case order follows the original's code order (its jump table)
                case 0x14: track = 0x88; break;
                case 0x24: track = 0x9b; break;
                case 0x29:
                    track = 0xa9;
                    (char&)m_OverrideRadio = 1;
                    break;
                case 0x1c:
                case 0x1d: track = 0x93; break;
                case 0x13: track = 0x8a; break;
                case 5:
                    track = 0x8c;
                    GetPositionRelativeToCamera(&d, &zpos);
                    vol = (float)(GetDistanceAttenuation((float)(d.Magnitude() / 5.0)) - 6.0);
                    break;
                case 13:
                    track = 0x9d;
                    GetPositionRelativeToCamera(&d, &zpos);
                    vol = (float)(GetDistanceAttenuation((float)(d.Magnitude() / 5.0)) - 6.0);
                    (char&)m_OverrideRadio = 1;
                    break;
                case 8: track = 0xa5; break;
                case 0xc: track = 0xa8; break;
                case 0xf: track = 0xa4; break;
                case 10:
                    track = 0x8b;
                    GetPositionRelativeToCamera(&d, &zpos);
                    vol = (float)(GetDistanceAttenuation((float)(d.Magnitude() / 5.0)) - 6.0);
                    break;
                case 4: {
                    track = 0x8f;
                    if (CamPos_4e1()->z > 1372.0f)
                        vol = -6.0f;
                    else
                        vol = (float)(-6.0 - (1372.0 - CamPos_4e1()->z) * 9.0);
                    break;
                }
                case 0x25:
                    track = 0x90;
                    m_StartAmbienceAtBeginning = 1;
                    break;
                case 0x11: track = 0x92; break;
                case 0x17: track = 0x94; break;
                case 0x2c: track = 0x98; break;
                case 0x1a: track = 0x9a; break;
                case 0x33: track = 0x9c; break;
                case 0x19: track = 0x9e; break;
                case 0x18: track = 0x9f; break;
                case 0x32: track = 0xad; break;
                case 0x22: track = 0xa2; break;
                case 0x42: track = 0xaa; break;
                case 0x43: track = 0xab; break;
                case 0x15: track = 0x87; break;
                case 0x30: track = 0x89; break;
                case 0x40: track = 0x97; break;
                case 0x27: track = 0xa3; break;
                case 0x34: m_AmbienceRadioStation = 1; break;
                case 0x35: m_AmbienceRadioStation = 2; break;
                case 0x36: m_AmbienceRadioStation = 3; break;
                case 0x37: m_AmbienceRadioStation = 4; break;
                case 0x38: m_AmbienceRadioStation = 5; break;
                case 0x39: m_AmbienceRadioStation = 6; break;
                case 0x3a: m_AmbienceRadioStation = 7; break;
                case 0x3b: m_AmbienceRadioStation = 8; break;
                case 0x3c: m_AmbienceRadioStation = 9; break;
                case 0x3d: m_AmbienceRadioStation = 10; break;
                case 0x3e: m_AmbienceRadioStation = 11; break;
                case 0x1e: m_AmbienceRadioStation = Func_56f630(); break;
            }
        }
    }
chosen:
    if (m_AmbienceRadioStation >= 0) {
        if (!AudioEngine.IsRadioOn()) {
            AudioEngine.StartRadio_5140c0(m_AmbienceRadioStation, 2);
            return;
        }
        if (AudioEngine.GetCurrentRadioStationID() == m_AmbienceRadioStation)
            return;
        AudioEngine.StopRadio(0, 0);
        return;
    }
    bool radio = AudioEngine.IsRadioOn();
    if (oldStation >= 0) {
        if (radio)
            AudioEngine.StopRadio(0, 0);
        return;
    }
    if (radio) {
        if ((char&)m_OverrideRadio) {
            AudioEngine.StopRadio(0, 1);
            AudioEngine.ReportFrontendAudioEvent(0x23, 0.0f, 1.0f);
        }
        m_LastAmbienceOverrodeRadio = (char&)m_OverrideRadio;
        return;
    }
    if (track >= 0) {
        if (track == m_SpecialMissionAmbienceTrackID) {
            if (m_AmbienceStatus == 8) {
                m_RequestedSettings.TrackID = track;
                m_Volume = -2.0f;
                m_AmbienceStatus = 0;
                m_FreqFactor = 1.0f;
                return;
            }
            if (m_RequestedSettings.TrackID != track)
                StopAmbienceTrack();
            return;
        }
        if (m_AmbienceStatus == 8) {
            m_RequestedSettings.TrackID = track;
            m_AmbienceStatus = 0;
            m_Volume = -34.0f;
            m_FreqFactor = 1.0f;
            return;
        }
        if (m_RequestedSettings.TrackID != track) {
            if (m_Volume > -40.0f)
                m_Volume = (float)(m_Volume - 0.4f);
            else
                StopAmbienceTrack();
            return;
        }
        if (m_Volume + 1.0 < vol)
            m_Volume = (float)(m_Volume + 1.0);
        else
            m_Volume = vol;
        return;
    }
    if (gUnderWaterness >= 0.5f) {
        vol = 14.0f;
        speed = 0.0625f;
    } else {
        float dz = CamPos_4e1()->z - gCamera.m_fWavyWaterLevel;
        float dist = (float)(sqrtf(gCamera.m_fDistToWavyWater * gCamera.m_fDistToWavyWater + dz * dz) / 1.75);
        vol = (float)(GetDistanceAttenuation(dist) - 12.0);
        speed = 1.0f;
        if (vol <= -34.0f) {
            if (!IsPlayerInSpecialArea() || gCurrArea) {
                if (m_AmbienceStatus == 8)
                    return;
                if (m_RequestedSettings.TrackID == 0xae) {
                    if (vol < -40.0f)
                        StopAmbienceTrack();
                    m_Volume = -100.0f;
                    m_FreqFactor = 1.0f;
                    return;
                }
                if (level && m_Volume > -40.0f) {
                    m_Volume = (float)(m_Volume - 0.4f);
                    m_FreqFactor = 1.0f;
                    return;
                }
                StopAmbienceTrack();
                if (m_LastAmbienceOverrodeRadio)
                    AudioEngine.StartRadio_5140c0(AudioEngine.GetCurrentRadioStationID(), 0);
                else if (AudioEngine.IsVehicleRadioActive())
                    AudioEngine.StartRadio_5140c0(AudioEngine.GetCurrentRadioStationID(), 0);
                m_FreqFactor = 1.0f;
                return;
            }
            if (m_AmbienceStatus == 8) {
                m_RequestedSettings.TrackID = 0xa6;
                m_AmbienceStatus = 0;
                m_Volume = -34.0f;
                m_FreqFactor = 1.0f;
                return;
            }
            if (m_RequestedSettings.TrackID == 0xa6) {
                if (m_Volume + 1.0 < -12.0)
                    m_Volume = (float)(m_Volume + 1.0);
                else
                    m_Volume = -12.0f;
                return;
            }
            if (m_Volume > -40.0f)
                m_Volume = (float)(m_Volume - 0.4f);
            else
                StopAmbienceTrack();
            return;
        }
    }
    if (m_AmbienceStatus == 8) {
        m_RequestedSettings.TrackID = 0xae;
        m_AmbienceStatus = 0;
        m_Volume = -34.0f;
        m_FreqFactor = gUnderWaterness < 0.5f ? 1.0f : 0.0625f;
    } else if (m_RequestedSettings.TrackID == 0xae) {
        if (m_Volume < vol) {
            if (m_Volume + 1.0 < vol)
                m_Volume = (float)(m_Volume + 1.0);
            else
                m_Volume = vol;
        } else if (m_Volume > vol) {
            if (m_Volume - 1.0 > vol)
                m_Volume = (float)(m_Volume - 1.0);
            else
                m_Volume = vol;
        }
    } else if (m_Volume <= -40.0f)
        StopAmbienceTrack();
    else
        m_Volume = (float)(m_Volume - 0.4f);
    if (m_FreqFactor < speed) {
        if (m_FreqFactor + 0.25 < speed)
            m_FreqFactor = (float)(m_FreqFactor + 0.25);
        else
            m_FreqFactor = speed;
    } else if (m_FreqFactor > speed) {
        if (m_FreqFactor - 0.25 > speed)
            m_FreqFactor = (float)(m_FreqFactor - 0.25);
        else
            m_FreqFactor = speed;
    }
}

// per frame: chooses the track (unless the game is paused / the radio retunes), then steps the
// stream state with the channel's state (-2 ready, -6 stopped, -7 failed)
// 0x4e1900
void CAEAmbienceTrackManager::Service(int streamState) {
    if (!AudioEngine.IsCutsceneTrackActive() && !gUserPause && !gCodePause && !gMenu.m_MainMenu)
        UpdateAmbienceTrackAndVolume();
    switch (m_AmbienceStatus) {
        case 0: {
            int at;
            if (m_StartAmbienceAtBeginning)
                at = 0;
            else if (m_PrevAmbiencePlayTimeMs >= 0) {
                at = m_PrevAmbiencePlayTimeMs;
                if (m_PrevAmbienceStopTimeMs)
                    at += (int&)gTimeMs - m_PrevAmbienceStopTimeMs;
                if (at <= m_PrevAmbiencePlayTimeMs + 7000)
                    at = m_PrevAmbiencePlayTimeMs + 7000;
            } else
                at = RandomTrackIndex(0, 600000);
            AEAudioHardware.PlayTrack(m_RequestedSettings.TrackID, -1, at, m_RequestedSettings.TrackFlags, 0, 0);
            m_AmbienceStatus = 1;
            return;
        }
        case 1:
            if (streamState == -2)
                m_AmbienceStatus = 2;
            break;
        case 2:
            StartTrackPlayback();
            m_AmbienceStatus = 3;
            return;
        case 3:
            CheckForPause();
            AEAudioHardware.SetChannelVolume((unsigned short&)m_HwClientHandle, 0, m_Volume, 0);
            return;
        case 4:
            if (m_RequestedSettings.TrackID == m_SpecialMissionAmbienceTrackID) {
                m_PrevAmbiencePlayTimeMs = -1;
                m_PrevAmbienceStopTimeMs = 0;
            } else {
                m_PrevAmbiencePlayTimeMs = streamState;
                m_PrevAmbienceStopTimeMs = (int&)gTimeMs;
            }
            m_Volume = -100.0f;
            AEAudioHardware.StopTrack();
            m_AmbienceStatus = 7;
            return;
        case 5:
            AEAudioHardware.StopSound((unsigned short&)m_HwClientHandle, 0);
            m_AmbienceStatus = 6;
            return;
        case 6:
            AEAudioHardware.StopTrack();
            m_AmbienceStatus = 7;
            return;
        case 7:
            if (streamState == -6) {
                m_AmbienceStatus = 8;
                return;
            }
            if (streamState == -7 || streamState == -2)
                AEAudioHardware.StopTrack();
            break;
    }
}

// 0x4e1ac0
float AudioFloatAbs(float value) { return fabs(value); }
