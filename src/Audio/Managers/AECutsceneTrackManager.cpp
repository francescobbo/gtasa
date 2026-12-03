#include "AECutsceneTrackManager.h"
#include "AEAudioHardware.h"
extern CAEAudioHardware g_bd6f60; // 0xbd6f60
extern char gCodePause; // 0xc0fd39
extern char gUserPause; // 0xc0fd3a
extern int g_91e6c0; // 0x91e6c0
extern unsigned short gCutsceneTracks_91e65c[]; // 0x91e65c
// 0x4e66e0
void CAECutsceneTrackManager::PlayPreloadedCutsceneTrack() { *(short*)this = 1; }

// 0x4e66f0
void CAECutsceneTrackManager::StopCutsceneTrack() {
    int& st = *(int*)((char*)this + 8);
    if (st == 0 || st == 1 || st == 2 || st == 3)
        st = 4;
    *(short*)this = 0;
}

// 0x4e6720
bool CAECutsceneTrackManager::IsCutsceneTrackActive() {
    // Matching: retain the original byte return without clearing the upper EAX bits.
    union { char value; bool active; } result;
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
    g_bd6f60.DisableBassEq();
    g_bd6f60.SetChannelFlags((unsigned short&)m_nAudioChannel, 0, 0x27);
    g_bd6f60.SetChannelVolume((unsigned short&)m_nAudioChannel, 0, -3.0f, 0);
    g_bd6f60.StartTrackPlayback();
}

// 0x4e67d0
void CAECutsceneTrackManager::CheckForPause() {
    g_bd6f60.SetChannelFrequencyScalingFactor((unsigned short&)m_nAudioChannel, 0, (!gUserPause && !gCodePause && !m_bPaused) ? 1.0f : 0.0f);
}

// 0x4e6820
void CAECutsceneTrackManager::Service(int streamState) {
    char* d = (char*)this;
    int& st = *(int*)(d + 8);
    g_91e6c0 = *(int*)(d + 0x28);
    *(int*)(d + 0x28) = streamState;
    *(int*)(d + 0x2c) = g_bd6f60.GetTrackLengthMs();
    *(int*)(d + 0x24) = g_bd6f60.GetPlayingTrackID();
    switch (st) {
    case 0:
        g_bd6f60.PlayTrack(*(int*)(d + 0xc), -1, *(int*)(d + 0x14), d[0x1c], 0, 0);
        st = 1;
        return;
    case 1:
        if (*(int*)(d + 0x28) == -2)
            st = 2;
        return;
    case 2:
        if (d[0]) {
            StartTrackPlayback();
            st = 3;
            d[0] = 0;
        }
        return;
    case 3:
        CheckForPause();
        if (*(int*)(d + 0x28) != -6)
            return;
        break;
    case 4:
    case 6:
        g_bd6f60.StopTrack();
        st = 7;
        return;
    case 5:
        g_bd6f60.StopSound(*(short*)(d + 4), 0);
        st = 6;
        return;
    case 7: {
        int s = *(int*)(d + 0x28);
        if (s != -6) {
            if (s == -2 || s == -7)
                g_bd6f60.StopTrack();
            return;
        }
        break;
    }
    default:
        return;
    }
    st = 8;
}

// 0x4e6950
void CAECutsceneTrackManager::PreloadCutsceneTrack(int track, int wait) {
    char* d = (char*)this;
    *(int*)(d + 0x14) = 0;
    *(int*)(d + 0xc) = (short)track;
    *(int*)(d + 8) = 0;
    if (!(char)wait)
        return;
    do {
        Service(g_bd6f60.GetTrackPlayTime());
        g_bd6f60.Service();
    } while (*(int*)(d + 8) != 2);
}

// 0x4e6af0
void CAECutsceneTrackManager::PreloadBeatTrack(int id, int wait) { PreloadCutsceneTrack(gCutsceneTracks_91e65c[(short)id], wait); }
