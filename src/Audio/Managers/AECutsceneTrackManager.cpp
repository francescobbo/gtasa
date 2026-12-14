#include "AEAudioGameState.h"
#include "AEAudioData.h"
#include "AEAudioHardware.h"
#include "AECutsceneTrackManager.h"
unsigned short gCutsceneTracks_91e65c[20] = {180, 175, 178, 179, 178, 175, 175, 175, 175, 176, 184, 183, 182, 181, 55050, 14755, 55050, 15523, 14564, 16862}; // 0x91e65c
int gCutsceneTrackPrevPlayTime = -1; // 0x91e6c0 name from behaviour: the play time before Service's update (Android keeps it in a local, OldPlayTime)
// 0x4e66e0
void CAECutsceneTrackManager::PlayPreloadedCutsceneTrack() {
    m_bPlayRequest = 1;
    m_bPaused = 0;
}

// 0x4e66f0
void CAECutsceneTrackManager::StopCutsceneTrack() {
    int& st = this->m_nStatus;
    if (st == 0 || st == 1 || st == 2 || st == 3)
        st = 4;
    m_bPlayRequest = 0;
    m_bPaused = 0;
}

// 0x4e6720
bool CAECutsceneTrackManager::IsCutsceneTrackActive() {
    // Matching: retain the original byte return without clearing the upper EAX bits.
    union {
        char value;
        bool active;
    } result;
    result.value = m_nStatus != 8;
    return result.active;
}

// 0x4e6730
char CAECutsceneTrackManager::GetCutsceneTrackStatus() {
    switch (m_nStatus) {
        case 0:
        case 1:
            return 1;
        case 2:
            return 2;
        case 3:
            return 3;
        case 4:
        case 5:
        case 6:
        case 7:
            return 4;
        default:
            return 0;
    }
}

// 0x4e6770
void CAECutsceneTrackManager::PauseTrack(unsigned char v) { m_bPaused = v; }

// 0x4e6780
void CAECutsceneTrackManager::StartTrackPlayback() {
    AEAudioHardware.DisableBassEq();
    AEAudioHardware.SetChannelFlags((short)m_nAudioChannel, 0, 0x27);
    AEAudioHardware.SetChannelVolume((short)m_nAudioChannel, 0, -3.0f, 0);
    AEAudioHardware.StartTrackPlayback();
}

// 0x4e67d0
void CAECutsceneTrackManager::CheckForPause() {
    AEAudioHardware.SetChannelFrequencyScalingFactor((short)m_nAudioChannel, 0, (!gUserPause && !gCodePause && !m_bPaused) ? 1.0f : 0.0f);
}

// 0x4e6820
void CAECutsceneTrackManager::Service(int streamState) {
    int& st = this->m_nStatus;
    int oldPlayTime = this->m_nTrackPlayTime;
    this->m_nTrackPlayTime = streamState;
    gCutsceneTrackPrevPlayTime = oldPlayTime;
    this->m_nTrackLengthMs = AEAudioHardware.GetTrackLengthMs();
    this->m_nPlayingTrackId = AEAudioHardware.GetPlayingTrackID();
    switch (st) {
        case 0:
            AEAudioHardware.PlayTrack(this->m_nTrackId, -1, this->m_nStartPosition, this->m_bIsUserTrack, 0, 0);
            st = 1;
            return;
        case 1:
            if (this->m_nTrackPlayTime == -2)
                st = 2;
            return;
        case 2:
            if (this->m_bPlayRequest) {
                StartTrackPlayback();
                st = 3;
                this->m_bPlayRequest = 0;
            }
            return;
        case 4:
        case 6:
            AEAudioHardware.StopTrack();
            st = 7;
            return;
        case 5:
            AEAudioHardware.StopSound((short)this->m_nAudioChannel, 0);
            st = 6;
            return;
        case 7: {
            int s = this->m_nTrackPlayTime;
            if (s != -6) {
                if (s == -2 || s == -7)
                    AEAudioHardware.StopTrack();
                return;
            }
            break;
        }
        case 3:
            CheckForPause();
            if (this->m_nTrackPlayTime != -6)
                return;
            break;
        default:
            return;
    }
    st = 8;
}

// 0x4e6950
void CAECutsceneTrackManager::PreloadCutsceneTrack(int track, int wait) {
    this->m_nStartPosition = 0;
    this->m_nTrackId = (short)track;
    this->m_nStatus = 0;
    if (!(char)wait)
        return;
    do {
        int streamState = AEAudioHardware.GetTrackPlayTime();
        gCutsceneTrackPrevPlayTime = this->m_nTrackPlayTime;
        this->m_nTrackPlayTime = streamState;
        this->m_nTrackLengthMs = AEAudioHardware.GetTrackLengthMs();
        this->m_nPlayingTrackId = AEAudioHardware.GetPlayingTrackID();
        switch (this->m_nStatus) {
            case 0:
                AEAudioHardware.PlayTrack(this->m_nTrackId, -1, this->m_nStartPosition, this->m_bIsUserTrack, 0, 0);
                this->m_nStatus = 1;
                break;
            case 1:
                if (this->m_nTrackPlayTime == -2)
                    this->m_nStatus = 2;
                break;
            case 2:
                if (this->m_bPlayRequest) {
                    StartTrackPlayback();
                    this->m_nStatus = 3;
                    this->m_bPlayRequest = 0;
                }
                break;
            case 4:
                AEAudioHardware.StopTrack();
                this->m_nStatus = 7;
                break;
            case 6:
                AEAudioHardware.StopTrack();
                this->m_nStatus = 7;
                break;
            case 5:
                AEAudioHardware.StopSound((short)this->m_nAudioChannel, 0);
                this->m_nStatus = 6;
                break;
            case 7:
                if (this->m_nTrackPlayTime != -6) {
                    if (this->m_nTrackPlayTime == -2 || this->m_nTrackPlayTime == -7)
                        AEAudioHardware.StopTrack();
                    break;
                }
                this->m_nStatus = 8;
                break;
            case 3:
                // The inlined CheckForPause temp is coloured into the dead `wait` slot;
                // reusing `wait` as the float storage reproduces that stack layout.
                *(float*)&wait = (!gUserPause && !gCodePause && !this->m_bPaused) ? 1.0f : 0.0f;
                AEAudioHardware.SetChannelFrequencyScalingFactor((short)this->m_nAudioChannel, 0, *(float*)&wait);
                if (this->m_nTrackPlayTime == -6)
                    this->m_nStatus = 8;
                break;
            default:
                break;
        }
        AEAudioHardware.Service();
    } while (this->m_nStatus != 2);
}

// 0x4e6af0
void CAECutsceneTrackManager::PreloadBeatTrack(int id, int wait) { PreloadCutsceneTrack(gCutsceneTracks_91e65c[(short)id], wait); }
