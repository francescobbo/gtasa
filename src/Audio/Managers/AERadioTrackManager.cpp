#include "AEVehicleAudioState.h"
#include "AEAudioEntity.h"
#include "AERadioTrackManager.h"
#include "AEAudioHardware.h"
#include "AESound.h"
#include "AESoundManager.h"
#include "AudioEngine.h"
#include "Text.h"
#include "AEUserTracks.h"
#include "Pad.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "Vector.h"

// Radio manager and inline emissions; original object boundaries remain provisional.
// The pad query at 0x4f3260 is emitted here but belongs to CPad.

// 0x4f3260
int CPad::IsRadioTrackSkipPressed() {
    if (m_NewRadioTrackSkip && !m_OldRadioTrackSkip) {
        return 1;
    }
    return 0;
}

int* GetFullFavoriteRadioStationList();         // 0x56f620
int RandomTrackIndex(int lo, int hi);       // 0x4e4240 random in [lo, hi]
// tracks that never play (cut content ranges)
// Steam-only (the 1.0 exe has nothing between CPad::IsRadioTrackSkipPressed 0x4e7f20 and
// CAERadioTrackManager::Reset 0x4e7f80, its neighbours here): true for the music tracks removed from later
// releases. Each range starts at a song in gta-reversed's 1.0 gRadioMusicTracks (294 = Playback FM's 10th,
// 513 / 527 = K-DST's 1st / 3rd, ...); the 14 ranges cover 17 songs. Name from that behaviour.
// 0x4f32c0 target: ?IsTrackRemoved@@YA_NH@Z
__declspec(noinline) bool IsTrackRemoved(int trackId) {
    return (trackId >= 0x126 && trackId <= 300) || (trackId >= 0x201 && trackId <= 0x207) || (trackId >= 0x20f && trackId <= 0x215)
        || (trackId >= 0x350 && trackId <= 0x356) || (trackId >= 0x373 && trackId <= 0x379) || (trackId >= 0x3a4 && trackId <= 0x3aa)
        || (trackId >= 0x45e && trackId <= 0x464) || (trackId >= 0x480 && trackId <= 0x485) || (trackId >= 0x515 && trackId <= 0x522)
        || (trackId >= 0x614 && trackId <= 0x621) || (trackId >= 0x6aa && trackId <= 0x6b0) || (trackId >= 0x6cd && trackId <= 0x6d3)
        || (trackId >= 0x6da && trackId <= 0x6e7) || (trackId >= 0x6f6 && trackId <= 0x6fa) || (unsigned)(trackId - 0x711) <= 4;
}


// 0x4f33b0
void CAERadioTrackManager::Reset() {
    m_IsInitialised = 0;
    m_DisplayStationName = 0;
    memcpy(m_ListenTimes, GetFullFavoriteRadioStationList(), sizeof(m_ListenTimes));
    for (int i = 0; i < 14; i++) {
        memset(gRadioMusicTrackHistory[i], -1, sizeof(gRadioMusicTrackHistory[i]));
        for (int k = 0; k < 8; k++) gRadioIdentTrackHistory[i][k] = -1;
        for (int k = 0; k < 0x28; k++) gRadioAdvertTrackHistory[i][k] = -1;
        for (int k = 0; k < 0xf; k++) gRadioDJBanterTrackHistory[i][k] = -1;
        tRadioState& saved = m_RadioStates[i];
        saved.TimeInPauseModeInMs = -1;
        saved.TimeInMs = -1;
        saved.TrackPlayTime = -1;
        saved.GameClockDays = -1;
        saved.GameClockHours = -1;
        for (int j = 0; j < 3; j++) {
            saved.Elapsed[j] = 0;
            saved.TrackQueue[j] = -1;
            saved.TrackTypes[j] = RADIO_TRACK_NONE;
        }
        m_TracksInARow[i] = 0;
    }
    m_RequestedSettings.StationID = (char)RandomTrackIndex(1, 0xd);
    m_RequestedSettings.BassSetting = 0;
    m_RequestedSettings.TrackFlags = 2;
    for (int i = 0; i < 5; i++) {
        m_RequestedSettings.TrackIndices[i] = -1;
        m_RequestedSettings.TrackQueue[i] = -1;
        m_RequestedSettings.TrackTypes[i] = RADIO_TRACK_NONE;
    }
    m_RequestedSettings.CurrTrackType = RADIO_TRACK_NONE;
    m_RequestedSettings.PrevTrackType = RADIO_TRACK_NONE;
    m_RequestedSettings.CurrTrackIdx = -1;
    m_RequestedSettings.PrevTrackIdx = -1;
    m_SavedGameClockDays = 0xff;
    m_SavedGameClockHours = 0xff;
    m_RadioAutoSelect = 1;
    m_BassEnhance = 1;
    m_RequestedSettings.CurrTrackID = -1;
    m_RequestedSettings.PrevTrackID = -1;
    m_RequestedSettings.PlayTime = 0;
    m_RequestedSettings.TrackLengthMs = 0;
    m_StationsListed = 0;
    m_StationsListDown = 0;
    m_TimeRadioStationRetuned = 0;
    m_TimeToDisplayRadioName = 0;
    m_SavedTimeMs = 0;
    m_PlayBeginTime = 0;
    m_RetuneStartedTime = 0;
    m_Prev = 0;
    m_EnabledInPauseMode = 0;
    memcpy(&m_ActiveSettings, &m_RequestedSettings, sizeof(m_ActiveSettings));
    m_SavedRadioStationId = -1;
    m_RadioStationMenuRequest = -1;
    m_RadioStationScriptRequest = -1;
    gRadioStatistics.SpecialDJBanterPending = 3;
    gRadioStatistics.SpecialDJBanterIndex = -1;
    m_PauseMode = 0;
    m_RetuneJustStarted = 0;
    m_RadioDuckedVolume = 0.0f;
    m_RadioDuckFadeRate = 0.0f;
    gRadioStatistics.CitiesPassed = 0;
    gRadioStatistics.LastGameClockDays = -1;
    gRadioStatistics.LastGameClockHours = -1;
    gRadioStatistics.TimeoutHours = -1;
    for (int i = 0x15; i >= 0; i--)
        gRadioStatistics.MissionStats[i] = 0;
}

extern char gUserPause; // 0xc0fd3a
extern char gCodePause; // 0xc0fd39
extern int gPauseModeTimeMs;                         // 0xc0fd78
extern unsigned short gUserTrackCount; // 0xbfaf4e
// the same reset as the end of 0x4f33b0
// 0x4f36d0
void CAERadioTrackManager::ResetStatistics() {
    gRadioStatistics.CitiesPassed = 0;
    gRadioStatistics.LastGameClockDays = -1;
    gRadioStatistics.LastGameClockHours = -1;
    gRadioStatistics.TimeoutHours = -1;
    for (int i = 0x15; i >= 0; i--)
        gRadioStatistics.MissionStats[i] = 0;
}

// 0x4f3760
void CAERadioTrackManager::RetuneRadio(char station) {
    if (station == 12 && gUserTrackCount <= 1)
        station = 13;
    if (!gUserPause && !gCodePause) {
        m_RadioStationScriptRequest = station;
        return;
    }
    m_RadioStationMenuRequest = station;
    m_RetuneStartedTime = gPauseModeTimeMs;
}

// 0x4f37b0
void CAERadioTrackManager::SetRadioAutoRetuneOnOff(char enabled) { m_RadioAutoSelect = enabled; }

// 0x4f37c0
void CAERadioTrackManager::SetBassSetting(char bassSetting, float bassGain) {
    m_RequestedSettings.BassGain = bassGain;
    m_ActiveSettings.BassGain = bassGain;
    m_RequestedSettings.BassSetting = bassSetting;
    m_ActiveSettings.BassSetting = bassSetting;
    if (m_BassEnhance) {
        AEAudioHardware.SetBassSetting(bassSetting, bassGain);
        return;
    }
    AEAudioHardware.SetBassSetting(0, bassGain);
}

// 0x4f3810
void CAERadioTrackManager::InitialiseRadioStationID(char station) { m_RequestedSettings.StationID = station; m_ActiveSettings.StationID = station; }

// 0x4f3830
bool CAERadioTrackManager::IsRadioOn() {
    if (m_Mode == RADIO_STOPPED && !m_IsInitialised && !m_StationsListed && !m_StationsListDown) {
        return false;
    }
    return true;
}

// 0x4f3850
char CAERadioTrackManager::HasRadioRetuneJustStarted() { return m_RetuneJustStarted; }

// the text key of a station's name ("FEA_NON" off, "FEA_MP3" user tracks, "FEA_R<n>")
// 0x4f3860
void CAERadioTrackManager::GetRadioStationNameKey(char station, char* key) {
    if (station == 0xd)
        memcpy(key, "FEA_NON", 8);
    else if (station == 0xc)
        memcpy(key, "FEA_MP3", 8);
    else
        sprintf(key, "FEA_R%d", station - 1);
}

// 0x4f38c0
int* CAERadioTrackManager::GetRadioStationListenTimes() { return &m_ListenTimes[0]; }

// current radio station (+0xe9; -1 shows as 13)
// 0x4f38d0
char CAERadioTrackManager::GetCurrentRadioStationID() {
    char s = m_ActiveSettings.StationID;
    return s == -1 ? 13 : s;
}

float GetStatValue(int stat); // 0x56f540
extern unsigned char gClockHours; // 0xbfd4c7
extern unsigned char gClockDay; // 0xbfd4c8
extern unsigned char gClockMonth; // 0xbfd4c9
extern unsigned char gDaysInMonth[12]; // 0x93f66c
// the radio news: a story (0x93b9e0's +0x... byte at 0xbf226a) becomes due when its stat counter rises
// (0xb5: mode 1 for 24 h, the others mode 2 for 168 h); mode 3 once the time has passed
// 0x4f38f0
void CAERadioTrackManager::CheckForMissionStatsChanges() {
    if (gRadioStatistics.SpecialDJBanterPending != 3) {
        int days = gClockDay - gRadioStatistics.LastGameClockDays;
        if (days < 0) {
            char m = gClockMonth - 1;
            if (m < 0)
                m += 12;
            days += gDaysInMonth[m];
        }
        if (days * 24 - gRadioStatistics.LastGameClockHours + gClockHours >= (int)(unsigned char)gRadioStatistics.TimeoutHours)
            gRadioStatistics.SpecialDJBanterPending = 3;
    }
    if ((float)gRadioStatistics.CitiesPassed < GetStatValue(0xb5)) {
        gRadioStatistics.CitiesPassed = (char)(int)GetStatValue(0xb5);
        if (gRadioStatistics.CitiesPassed == 1 || gRadioStatistics.CitiesPassed == 2) {
            gRadioStatistics.SpecialDJBanterIndex = gRadioStatistics.CitiesPassed - 1;
            gRadioStatistics.LastGameClockDays = gClockDay;
            gRadioStatistics.LastGameClockHours = gClockHours;
            gRadioStatistics.TimeoutHours = 0x18;
            gRadioStatistics.SpecialDJBanterPending = 1;
        }
    }
    // stat -> story (the story's counter byte is gRadioStatistics.MissionStats[0x15 - story])
    static const short stats[22] = {0x147, 0x148, 0x149, 0x13e, 0x140, 0x14a, 0x14b, 0x14c, 0x14d, 0x137, 0x143,
                                    0x134, 0x136, 0x14f, 0x150, 0x151, 0x12e, 0x152, 0x153, 0x154, 0x155, 0x156};
    for (int k = 0; k < 22; k++) {
        char& c = gRadioStatistics.MissionStats[0x15 - k];
        if ((float)c < GetStatValue(stats[k])) {
            c = (char)(int)GetStatValue(stats[k]);
            if (c == 1) {
                gRadioStatistics.LastGameClockDays = gClockDay;
                gRadioStatistics.LastGameClockHours = gClockHours;
                gRadioStatistics.TimeoutHours = (char)0xa8;
                gRadioStatistics.SpecialDJBanterPending = 2;
                gRadioStatistics.SpecialDJBanterIndex = (char)k;
            }
        }
    }
}

extern int gRadioMusicTrackCounts[];          // 0x9392e0 per station
// station 11's DJ / ident set: one per stat-gated group (stats 0x12e-0x146, 0xb5), then a random one
// of those not in its recent history; the retry bound is indexed by the count and the 0x4f32c0 test
// gets the set index itself (sic, both as the original)
// 0x4f4300
char CAERadioTrackManager::ChooseTalkRadioShow() {
    char list[0x1f];
    memset(list, -1, sizeof(list));
    char n = 0;
#define ST(s) GetStatValue(s)
    if (ST(0x136) != 0.0f && ST(0x137) == 0.0f) {
        list[0] = 0xe;
        n = 1;
    } else if (ST(0x138) != 0.0f) {
        list[0] = 0xf;
        n = 1;
    }
    if (ST(0x139) == 0.0f)
        list[n++] = 0xc;
    else if (ST(0x139) != 0.0f && ST(0x138) == 0.0f)
        list[n++] = 0xd;
    if (ST(0x13b) != 0.0f && ST(0x13c) == 0.0f)
        list[n++] = 6;
    if (ST(0x12e) != 0.0f && ST(0x13a) == 0.0f)
        list[n++] = 3;
    else if (ST(0x13c) != 0.0f && ST(0x13d) == 0.0f)
        list[n++] = 4;
    else if (ST(0x13d) != 0.0f)
        list[n++] = 5;
    if (ST(0x13e) == 0.0f)
        list[n++] = 7;
    else if (ST(0x13e) != 0.0f)
        list[n++] = 8;
    if (ST(0x13f) == 0.0f)
        list[n++] = 9;
    else if (ST(0x13f) != 0.0f && ST(0x130) == 0.0f && ST(0x140) == 0.0f)
        list[n++] = 0xa;
    else if (ST(0x140) != 0.0f)
        list[n++] = 0xb;
    if (ST(0x141) == 0.0f)
        list[n++] = 0x1b;
    else if (ST(0x141) != 0.0f)
        list[n++] = 0x1c;
    if (ST(0x142) == 0.0f)
        list[n++] = 0x1d;
    else if (ST(0x142) != 0.0f)
        list[n++] = 0x1e;
    if (ST(0x143) == 0.0f)
        list[n++] = 0;
    else if (ST(0x144) != 0.0f && ST(0x145) == 0.0f)
        list[n++] = 1;
    else if (ST(0x146) != 0.0f)
        list[n++] = 2;
    if (ST(0x12e) == 0.0f)
        list[n++] = 0x10;
    else if (ST(0x12e) != 0.0f && ST(0x12f) == 0.0f)
        list[n++] = 0x11;
    else if (ST(0x12f) != 0.0f && ST(0x143) == 0.0f)
        list[n++] = 0x12;
    else if (ST(0x143) != 0.0f && ST(0x130) == 0.0f)
        list[n++] = 0x13;
    else if (ST(0x130) != 0.0f && ST(0x131) == 0.0f)
        list[n++] = 0x14;
    else if (ST(0x131) != 0.0f && ST(0x132) == 0.0f)
        list[n++] = 0x15;
    else if (ST(0x132) != 0.0f && ST(0x133) == 0.0f)
        list[n++] = 0x16;
    else if (ST(0x133) != 0.0f && ST(0x134) == 0.0f)
        list[n++] = 0x17;
    else if (ST(0x134) != 0.0f && ST(0x135) == 0.0f)
        list[n++] = 0x18;
    else if (ST(0x135) != 0.0f && ST(0xb5) != 4.0f)
        list[n++] = 0x19;
    else if (ST(0xb5) == 4.0f)
        list[n++] = 0x1a;
#undef ST
    int cnt = n;
    int tries = 0;
    char showIndex;
    bool recentlyPlayed;
    do {
        showIndex = list[RandomTrackIndex(0, cnt - 1)];
        recentlyPlayed = false;
        if (tries++ < gRadioMusicTrackCounts[cnt])
            for (char k = 0; k < cnt - 1; k++)
                if (showIndex == gRadioMusicTrackHistory[0xb][k]) {
                    recentlyPlayed = true;
                    break;
                }
    } while (IsTrackRemoved(showIndex) || recentlyPlayed);
    return showIndex;
}

extern int gRadioAdvertFirstTrack; // 0x938e58 the music track id range
extern int gRadioAdvertLastTrack; // 0x938e5c
extern int gRadioExcludedAdvertTracks[][0x17];    // 0x93b0a0 per station: 23 excluded ids
// Choose an advert outside the station exclusions, recent history and Steam removal ranges.
// 0x4f4a60
int CAERadioTrackManager::ChooseAdvertIndex(int station) {
    char stationId = (char)station;
    int tries = 0;
    for (;;) {
        int trackId = RandomTrackIndex(gRadioAdvertFirstTrack, gRadioAdvertLastTrack);
        bool alreadyPlayed = false;
        int i;
        for (i = 0; i < 0x17; i++)
            if (trackId == gRadioExcludedAdvertTracks[stationId][i]) {
                alreadyPlayed = true;
                break;
            }
        if (!alreadyPlayed && tries++ < 0x28) {
            for (i = 0; i < 0x28; i++)
                if (trackId == gRadioAdvertTrackHistory[stationId][i]) {
                    alreadyPlayed = true;
                    break;
                }
        }
        if ((trackId < 0x126 || trackId > 300) && (trackId < 0x201 || trackId > 0x207) && (trackId < 0x20f || trackId > 0x215) &&
            (trackId < 0x350 || trackId > 0x356) && (trackId < 0x373 || trackId > 0x379) && (trackId < 0x3a4 || trackId > 0x3aa) &&
            (trackId < 0x45e || trackId > 0x464) && (trackId < 0x480 || trackId > 0x485) && (trackId < 0x515 || trackId > 0x522) &&
            (trackId < 0x614 || trackId > 0x621) && (trackId < 0x6aa || trackId > 0x6b0) && (trackId < 0x6cd || trackId > 0x6d3) &&
            (trackId < 0x6da || trackId > 0x6e7) && (trackId < 0x6f6 || trackId > 0x6fa) && (unsigned)(trackId - 0x711) > 4 && !alreadyPlayed)
            return trackId;
    }
}

// Per-station ident ranges; 0x782 marks a station with no ident tracks.
extern int gRadioIdentTrackRanges[][2];        // 0x939280 (lo, hi) music tracks per station; lo 0x782: none
// 0x4f4970
int CAERadioTrackManager::ChooseIdentIndex(char station) {
    int st = station;
    int trackId = -1;
    int tries = 0;
    if (gRadioIdentTrackRanges[st][0] == 0x782)
        return trackId;
    bool recentlyPlayed;
    do {
        trackId = RandomTrackIndex(gRadioIdentTrackRanges[st][0], gRadioIdentTrackRanges[st][1]);
        if (station == 6 && trackId == 0x44c && GetStatValue(0x152) == 0.0f)
            continue; // re-picked without counting (as the original)
        int n = tries++;
        recentlyPlayed = false;
        int span = gRadioIdentTrackRanges[st][1] - gRadioIdentTrackRanges[st][0];
        if (n < span) {
            int lim = span - 1 < 9 ? span - 1 : 8;
            for (int k = 0; k < lim; k++)
                if (trackId == gRadioIdentTrackHistory[st][k]) {
                    recentlyPlayed = true;
                    break;
                }
        }
        if (!IsTrackRemoved(trackId) && !recentlyPlayed)
            break;
    } while (true);
    return trackId;
}

extern int gRadioDefaultBanterTrackRanges[];       // 0x938f80 (lo, hi) per station
// 0x4f4c00
int CAERadioTrackManager::ChooseDJBanterIndexFromList(char station, int* table) {
    int stationId = station;
    int lo = table[stationId * 2];
    int trackId = -1;
    int attempts = 0;
    char unavailable = 0;
    if (lo == 0x782)
        return -1;
    int count = table[stationId * 2 + 1] - lo + 1;
    int start = RandomTrackIndex(0, table[stationId * 2 + 1] - lo);
    for (int i = 0; i < count; i++, attempts++) {
        unavailable = 0;
        trackId = (i + start) % count + table[stationId * 2];
        if (attempts < 0xf) {
            int span = gRadioDefaultBanterTrackRanges[stationId * 2 + 1] - gRadioDefaultBanterTrackRanges[stationId * 2] - 1;
            int lim = span < 0x10 ? span : 0xf;
            for (int k = 0; k < lim; k++)
                if (trackId == gRadioDJBanterTrackHistory[stationId][k]) {
                    unavailable = 1;
                    break;
                }
        }
        if (IsTrackRemoved(trackId))
            unavailable = 1;
        else if (!unavailable)
            return trackId;
    }
    return unavailable ? -1 : trackId;
}

// 0x4f4d00 target: ?AddMusicTrackIndexToHistory@CAERadioTrackManager@@QAEXDD@Z
__declspec(noinline) void CAERadioTrackManager::AddMusicTrackIndexToHistory(char station, char id) {
    if (id < 0)
        return;
    char* h = gRadioMusicTrackHistory[station];
    if (h[0] == id)
        return;
    for (int i = 0x13; i > 0; i--)
        h[i] = h[i - 1];
    h[0] = id;
    m_TracksInARow[station]++;
}

// 0x4f4d60 target: ?AddIdentIndexToHistory@CAERadioTrackManager@@QAEXDH@Z
__declspec(noinline) void CAERadioTrackManager::AddIdentIndexToHistory(char station, int track) {
    int* h = gRadioIdentTrackHistory[station];
    if (h[0] == track)
        return;
    for (int i = 7; i > 0; i--)
        h[i] = h[i - 1];
    h[0] = track;
}

// 0x4f4df0 target: ?AddAdvertIndexToHistory@CAERadioTrackManager@@QAEXDH@Z
__declspec(noinline) void CAERadioTrackManager::AddAdvertIndexToHistory(char station, int track) {
    int* h = gRadioAdvertTrackHistory[station];
    if (h[0] == track)
        return;
    for (int i = 0x27; i > 0; i--)
        h[i] = h[i - 1];
    h[0] = track;
    m_TracksInARow[station] = 0;
}

// 0x4f4e40 target: ?AddDJBanterIndexToHistory@CAERadioTrackManager@@QAEXDH@Z
__declspec(noinline) void CAERadioTrackManager::AddDJBanterIndexToHistory(char station, int track) {
    int* h = gRadioDJBanterTrackHistory[station];
    if (h[0] == track)
        return;
    for (int i = 0xe; i > 0; i--)
        h[i] = h[i - 1];
    h[0] = track;
    m_TracksInARow[station] = 0;
}

// is a retune request pending (its state +0x1b 0, 2 or 3)?
// 0x4f4ea0 target: ?IsVehicleRadioActive@CAERadioTrackManager@@QAE_NXZ
__declspec(noinline) bool CAERadioTrackManager::IsVehicleRadioActive() {
    tVehicleAudioSettings* vehicleSettings = StaticGetPlayerVehicleAudioSettingsForRadio();
    if (vehicleSettings) {
        char st = vehicleSettings->RadioType;
        if (st == 0 || st == 3 || st == 2)
            return true;
    }
    return false;
}

extern CAudioEngine gAudio;        // 0x93c998
extern char gReplayMode;                       // 0xabaa48
extern unsigned gAudioTimeMs;             // 0xc0fd74
extern int gRadioTalkShowLengths[];   // 0x93b020 (indexed by +0xf7, for station 11)
// the radio stops (state < 3): the station being left (+0xe9) remembers where its tracks were
// (positions +0x114.., kinds +0x124.., time / clock at +0x110 / +0x127), its play time (+0x18 + 4s)
// grows; with a retune request `req` the station is reported back (+0x1a, +6) and the last station
// (+0x74) recorded unless the radio was idle
// 0x4f4ec0
void CAERadioTrackManager::StopRadio(tVehicleAudioSettings* vehicleSettings, char force) {
    int st = m_Mode;
    if (st == 0 || st == 1 || st == 2) {
        if (st == 2) {
            for (int j = 0; j < 3; j++) {
                tRadioState* saved = &m_RadioStates[m_ActiveSettings.StationID];
                saved->Elapsed[j] = 0;
                saved->TrackPlayTime = -1;
                saved->TrackQueue[j] = -1;
                saved->TrackTypes[j] = RADIO_TRACK_NONE;
            }
            tRadioState* saved = &m_RadioStates[m_ActiveSettings.StationID];
            saved->TimeInMs = gAudioTimeMs;
            saved->GameClockDays = gClockDay;
            saved->GameClockHours = gClockHours;
            char e9 = m_ActiveSettings.StationID;
            if (m_RadioStates[e9].TimeInPauseModeInMs >= 0 && e9 != 0 && e9 != 0xd)
                m_ListenTimes[e9] += gPauseModeTimeMs - m_RadioStates[e9].TimeInPauseModeInMs;
            if (m_ActiveSettings.StationID == 0xd) {
                m_RadioStates[13].Elapsed[0] = 0;
            } else {
                saved = &m_RadioStates[m_ActiveSettings.StationID];
                saved->Elapsed[0] = m_ActiveSettings.TrackLengthMs - m_ActiveSettings.PlayTime - 100;
                switch (m_ActiveSettings.CurrTrackType) {
                case RADIO_TRACK_IDENT:
                case RADIO_TRACK_ADVERT:
                case RADIO_TRACK_DJ_BANTER:
                case RADIO_TRACK_OUTRO:
                    saved->TrackPlayTime = m_ActiveSettings.PlayTime;
                    saved->TrackQueue[0] = m_ActiveSettings.CurrTrackID;
                    saved->TrackTypes[0] = m_ActiveSettings.CurrTrackType;
                    break;
                case RADIO_TRACK_INTRO:
                    if (m_ActiveSettings.StationID == 0xb)
                        m_RadioStates[11].Elapsed[1] = gRadioTalkShowLengths[m_ActiveSettings.TrackIndices[0]];
                    else
                        saved->Elapsed[1] = 150000;
                    saved->Elapsed[2] = 5000;
                    saved->TrackPlayTime = m_ActiveSettings.PlayTime;
                    if (m_ActiveSettings.TrackQueue[0] == m_ActiveSettings.CurrTrackID) {
                        saved->TrackQueue[0] = m_ActiveSettings.TrackQueue[0];
                        saved->TrackTypes[0] = m_ActiveSettings.TrackTypes[0];
                        saved->TrackQueue[1] = m_ActiveSettings.TrackQueue[1];
                        saved->TrackTypes[1] = m_ActiveSettings.TrackTypes[1];
                        saved->TrackQueue[2] = m_ActiveSettings.TrackQueue[2];
                        saved->TrackTypes[2] = m_ActiveSettings.TrackTypes[2];
                    } else {
                        saved->TrackQueue[0] = m_ActiveSettings.CurrTrackID;
                        saved->TrackTypes[0] = m_ActiveSettings.CurrTrackType;
                        saved->TrackQueue[1] = m_ActiveSettings.TrackQueue[0];
                        saved->TrackTypes[1] = m_ActiveSettings.TrackTypes[0];
                        saved->TrackQueue[2] = m_ActiveSettings.TrackQueue[1];
                        saved->TrackTypes[2] = m_ActiveSettings.TrackTypes[1];
                    }
                    break;
                case RADIO_TRACK_MUSIC:
                case RADIO_TRACK_USER:
                    saved->Elapsed[1] = 5000;
                    saved->TrackPlayTime = m_ActiveSettings.PlayTime;
                    if (m_ActiveSettings.TrackQueue[0] == m_ActiveSettings.CurrTrackID) {
                        saved->TrackQueue[0] = m_ActiveSettings.TrackQueue[0];
                        saved->TrackTypes[0] = m_ActiveSettings.TrackTypes[0];
                        saved->TrackQueue[1] = m_ActiveSettings.TrackQueue[1];
                        saved->TrackTypes[1] = m_ActiveSettings.TrackTypes[1];
                    } else {
                        saved->TrackQueue[0] = m_ActiveSettings.CurrTrackID;
                        saved->TrackTypes[0] = m_ActiveSettings.CurrTrackType;
                        saved->TrackQueue[1] = m_ActiveSettings.TrackQueue[0];
                        saved->TrackTypes[1] = m_ActiveSettings.TrackTypes[0];
                    }
                    break;
                }
            }
        }
        if ((!gUserPause && !gCodePause) || force)
            m_Mode = RADIO_STOPPING;
    }
    m_IsInitialised = 0;
    m_EnabledInPauseMode = 0;
    if ((gUserPause || gCodePause) && !force) {
        m_RadioStationMenuRequest = -1;
        m_RetuneStartedTime = 0;
    }
    if (!vehicleSettings) {
        if (force) {
            m_StationsListed = 0;
            m_StationsListDown = 0;
            m_RetuneJustStarted = 0;
        }
        return;
    }
    m_StationsListed = 0;
    m_StationsListDown = 0;
    m_RadioStationScriptRequest = -1;
    m_DisplayStationName = 0;
    m_RetuneJustStarted = 0;
    gAudio.ReportFrontendAudioEvent(0x23, 0.0f, 1.0f);
    if (m_ActiveSettings.StationID == -1)
        m_ActiveSettings.StationID = 0xd;
    vehicleSettings->RadioStation = m_ActiveSettings.StationID;
    vehicleSettings->BassSetting = m_ActiveSettings.BassSetting;
    if (m_Mode != RADIO_STOPPED || m_IsInitialised || m_StationsListed || m_StationsListDown) {
        m_SavedTimeMs = gAudioTimeMs;
        m_SavedGameClockDays = gClockDay;
        m_SavedGameClockHours = gClockHours;
        m_SavedRadioStationId = m_ActiveSettings.StationID;
    }
    if (m_ActiveSettings.StationID == 0)
        m_ActiveSettings.StationID = (char)RandomTrackIndex(1, 0xd);
}

// Sets +0x4; in state 2 copies +0xea/+0xec to +0xae/+0xb0 and passes them (or 0) to 0xbd6f60.
// 0x4f5470
void CAERadioTrackManager::SetBassEnhanceOnOff(char v) {
    m_BassEnhance = v;
    if (m_Mode == RADIO_PLAYING) {
        float f = m_ActiveSettings.BassGain;
        char c = m_ActiveSettings.BassSetting;
        m_RequestedSettings.BassSetting = c;
        m_RequestedSettings.BassGain = f;
        if (v)
            AEAudioHardware.SetBassSetting(c, f);
        else
            AEAudioHardware.SetBassSetting(0, f);
    }
}

// the stream channel's volume: full while playing; while paused only when +3 asks (+5 records the
// pause); a radio with no retune request pending and no front-end hold (0x513420) stops
extern CText gText;                        // 0x949960
// 0x4f54d0
char* CAERadioTrackManager::GetRadioStationName(char station) {
    char key[8];
    if (station <= 0)
        return 0;
    GetRadioStationNameKey(station, key);
    return gText.Get(key);
}

struct CRGBA_4f5 { unsigned char r, g, b, a; CRGBA_4f5* Set(unsigned char r, unsigned char g, unsigned char b, unsigned char a); }; // 0x72f340
struct CHudColours_4f5 { CRGBA_4f5* Get(CRGBA_4f5* out, unsigned char i); }; // 0x59c7a0
extern CHudColours_4f5 gHudColours;            // 0xc3633c
void Font_736d30(unsigned char a);            // 0x736d30
void FontSetBackground(unsigned char a);       // 0x736ee0
void Font_736e90(unsigned char a, unsigned char b); // 0x736e90
void FontSetScale(float x, float y);           // 0x736c00
void Font_736e80(unsigned char a);           // 0x736e80
void Font_736ef0(unsigned char a);     // 0x736ef0
void Font_736d90(float a);                    // 0x736d90
void Font_736e60(unsigned char a);             // 0x736e60
void Font_736db0(CRGBA_4f5 c);           // 0x736db0
void FontSetColor(CRGBA_4f5 c);               // 0x736ca0
void PrintString(float x, float y, const char* s); // 0x738180
void FontRender();                             // 0x737b80
void* FindPlayerVehicle_560da0(int player, bool b);  // 0x560da0
extern char gCameraWideScreenOn;                          // 0xbfc485
extern int gScreenW; // 0xca3db0
extern int gScreenH; // 0xca3db4
// the station name while retuning (for 2.5 s after the radio starts), centred at the top
// 0x4f5510
void CAERadioTrackManager::DisplayRadioStationName() {
    if (gUserPause || gCodePause || gCameraWideScreenOn)
        return;
    if (!FindPlayerVehicle_560da0(-1, false) || gReplayMode == 1)
        return;
    if (m_DisplayStationName && IsVehicleRadioActive()) {
        m_TimeToDisplayRadioName = gAudioTimeMs + 0x9c4;
        m_DisplayStationName = 0;
    }
    if (!(gAudioTimeMs < m_TimeToDisplayRadioName))
        return;
    int st = m_RequestedSettings.StationID + m_StationsListed;
    if (!st)
        return;
    if (st <= 0)
        st += 0xd;
    else if (st >= 0xe)
        st -= 0xd;
    char* name = GetRadioStationName((char)st);
    Font_736d30(2);
    FontSetBackground(0);
    Font_736e90(0, 0);
    FontSetScale((float)(gScreenW / 640.0 * 0.4), (float)(gScreenH / 448.0 * 0.6));
    Font_736e80(1);
    Font_736ef0(0);
    Font_736d90(0.0f);
    Font_736e60(1);
    CRGBA_4f5 c;
    Font_736db0(*c.Set(0, 0, 0, 0xff));
    CRGBA_4f5 h;
    if (!m_StationsListed && !m_StationsListDown)
        FontSetColor(*gHudColours.Get(&h, 6));
    else
        FontSetColor(*gHudColours.Get(&h, 8));
    PrintString((float)(gScreenW / 2), (float)(gScreenH / 448.0 * 33.0), name);
    FontRender();
}

bool IsSlowMotionActive();                             // 0x57a8e0
void GetPositionRelativeToCamera(CVector* out, void* entity);   // 0x4e2400
extern char gPedSpeechPlaying;                               // 0xbf0a12
// the radio volume: ducked (by the hardware's two volumes, in dB) while 0xbf0a12 or a nearby script
// sound plays, recovering at +0x84 per frame; -100 while 0x57a8e0, -16 while 0xbfc485
// 0x4f56e0
void CAERadioTrackManager::UpdateRadioVolumes() {
    float vol = -4.0f;
    if (!((gUserPause || gCodePause) && m_EnabledInPauseMode)) {
        if (IsSlowMotionActive())
            vol = -100.0f;
        else if (gCameraWideScreenOn)
            vol = -16.0f;
        else if (AEAudioHardware.GetEffectsMasterScalingFactor() > 0.0f && AEAudioHardware.GetMusicMasterScalingFactor() > 0.0f) {
            bool duck = gPedSpeechPlaying != 0;
            for (int i = 0; !duck && i < 2; i++) {
                if (gAudio.IsMissionAudioSampleFinished(i) || gAudio.GetMissionAudioEvent(i) == 0xffff)
                    continue;
                void* e = gAudio.GetMissionAudioPosition(i);
                if (!e) {
                    duck = true;
                    break;
                }
                CVector p;
                GetPositionRelativeToCamera(&p, e);
                if (p.Magnitude() <= 15.0)
                    duck = true;
            }
            float* duckedVolume = &m_RadioDuckedVolume;
            if (duck) {
                double a = AEAudioHardware.GetEffectsMasterScalingFactor();
                float r = (float)(a / AEAudioHardware.GetMusicMasterScalingFactor());
                float v = (float)(log10f(r) * 20.0 - 9.0);
                if (!(0.0f <= v)) {
                    double a2 = AEAudioHardware.GetEffectsMasterScalingFactor();
                    float r2 = (float)(a2 / AEAudioHardware.GetMusicMasterScalingFactor());
                    v = (float)(log10f(r2) * 20.0 - 9.0);
                } else
                    v = 0.0f;
                *duckedVolume = v;
                m_RadioDuckFadeRate = (float)(-v / 50.0);
                vol = (float)(v - 4.0);
            } else if (!(0.0f <= *duckedVolume)) {
                float x = m_RadioDuckFadeRate + *duckedVolume;
                *duckedVolume = 0.0f <= x ? 0.0f : x;
                vol = (float)(*duckedVolume - 4.0);
            }
        }
        if (gAudio.IsAmbienceRadioActive())
            vol = (float)(vol - 20.0);
    }
    if (m_BassEnhance) {
        if (m_ActiveSettings.BassSetting == 1)
            vol = (float)(vol - 2.0);
        else if (m_ActiveSettings.BassSetting == 2)
            vol = (float)(vol + 1.5);
    }
    AEAudioHardware.SetChannelVolume((unsigned short)m_HwClientHandle, 0, vol, 0);
}

extern int gRadioMusicTracks[][0x1f];    // 0x939310
extern int gRadioIntroTrackRanges[][2];          // 0x9398e0 per (station * 0x1f + set): (lo, hi)
extern int gRadioOutroTrackRanges[][2];       // 0x93a480
// 0x4f5930
char CAERadioTrackManager::ChooseMusicTrackIndex(char station) {
    if (station == 0xb)
        return ChooseTalkRadioShow();
    int st = station;
    int tries = 0;
    for (;;) {
        char trackIndex = (char)RandomTrackIndex(0, gRadioMusicTrackCounts[st] - 1);
        int n = tries++;
        bool recentlyPlayed = false;
        if (n < gRadioMusicTrackCounts[st]) {
            for (char k = 0;; k++) {
                int lim = gRadioMusicTrackCounts[st] - 2;
                if (lim > 0x14)
                    lim = 0x14;
                if (k >= lim)
                    break;
                if (trackIndex == gRadioMusicTrackHistory[st][k]) {
                    recentlyPlayed = true;
                    break;
                }
            }
        }
        if (!IsTrackRemoved(gRadioMusicTracks[st][trackIndex]) && !recentlyPlayed)
            return trackIndex;
    }
}

extern int gRadioInitialNewsTracks[][2];            // 0x938ec0 (the first: this station's news track)
extern int gRadioCityNewsTracks[][2];            // 0x938f20
extern int gRadioMissionNewsTracks[][0x16];     // 0x93b550 per story
extern int gRadioNightBanterTrackRanges[]; // 0x939100
extern int gRadioWeatherBanterTrackRanges1[]; // 0x939160
extern int gRadioWeatherBanterTrackRanges2[]; // 0x9391c0
extern int gRadioWeatherBanterTrackRanges3[]; // 0x939220
extern int gRadioMorningBanterTrackRanges[]; // 0x9390a0
extern int gRadioEveningBanterTrackRanges[]; // 0x939040
extern unsigned gCurrArea;             // 0xbffbe4
bool IsPlayerInSpecialArea();                    // 0x4449a0
bool IsWeatherInUpcomingCycle(int weather, int a);  // 0x75cbf0
bool RandomBool(float p);             // 0x4e42c0
// the news story, the station's mission / weather / time-of-day specials, else a random advert
// 0x4f59f0
int CAERadioTrackManager::ChooseDJBanterIndex(char station) {
    int r = -1;
    int st = station;
    bool tried = false;
    if (gRadioStatistics.SpecialDJBanterPending == 0) {
        r = gRadioInitialNewsTracks[st][0];
        tried = true;
    } else if (gRadioStatistics.SpecialDJBanterPending == 1) {
        if (gRadioStatistics.SpecialDJBanterIndex == 0 || (gRadioStatistics.SpecialDJBanterIndex == 1 && gRadioCityNewsTracks[st][0] != gRadioCityNewsTracks[st][1])) {
            r = gRadioCityNewsTracks[st][gRadioStatistics.SpecialDJBanterIndex];
            tried = true;
        }
    } else if (gRadioStatistics.SpecialDJBanterPending == 2) {
        r = gRadioMissionNewsTracks[st][gRadioStatistics.SpecialDJBanterIndex];
        tried = true;
    }
    if (tried) {
        if (r == 0x782)
            r = -1;
        else if (r >= 0)
            for (int i = 0; i < 0xf; i++)
                if (r == gRadioDJBanterTrackHistory[st][i]) {
                    r = -1;
                    break;
                }
    }
    if (tried && r != -1)
        return r;
    if (station == 0)
        return ChooseDJBanterIndexFromList(0, IsPlayerInSpecialArea() ? gRadioNightBanterTrackRanges : gRadioDefaultBanterTrackRanges);
    unsigned char hour = gClockHours;
    if (!RandomBool(0.6f) || gCurrArea != 0)
        return r;
    int* t = 0;
    if (IsWeatherInUpcomingCycle(0x10, 3) || IsWeatherInUpcomingCycle(8, 3)) {
        if (RandomBool(0.5f))
            t = gRadioWeatherBanterTrackRanges1;
    } else if ((!IsWeatherInUpcomingCycle(0, 3) && !IsWeatherInUpcomingCycle(2, 3) && !IsWeatherInUpcomingCycle(0xd, 3) && !IsWeatherInUpcomingCycle(6, 3)
                && !IsWeatherInUpcomingCycle(0xb, 3) && !IsWeatherInUpcomingCycle(0x11, 3)) || hour < 8 || hour > 5) {
        if (IsWeatherInUpcomingCycle(9, 3) && RandomBool(0.5f))
            t = gRadioWeatherBanterTrackRanges3;
    } else if (RandomBool(0.5f))
        t = gRadioWeatherBanterTrackRanges2;
    if (t) {
        r = ChooseDJBanterIndexFromList(station, t);
        if (r != -1)
            return r;
    }
    if ((unsigned char)(hour - 6) < 3) {
        if (!RandomBool(0.3f))
            return ChooseDJBanterIndexFromList(station, gRadioDefaultBanterTrackRanges);
        t = gRadioMorningBanterTrackRanges;
    } else if ((unsigned char)(hour - 0x12) < 3) {
        if (!RandomBool(0.3f))
            return ChooseDJBanterIndexFromList(station, gRadioDefaultBanterTrackRanges);
        t = gRadioEveningBanterTrackRanges;
    } else {
        if ((hour < 0x16 && hour > 2) || !RandomBool(0.3f))
            return ChooseDJBanterIndexFromList(station, gRadioDefaultBanterTrackRanges);
        t = gRadioNightBanterTrackRanges;
    }
    r = ChooseDJBanterIndexFromList(station, t);
    if (r != -1)
        return r;
    return ChooseDJBanterIndexFromList(station, gRadioDefaultBanterTrackRanges);
}

extern CUserTracks AEUserTracks;     // 0xbfaf34
// Append an ident, advert, banter, intro/music/outro sequence, or user track to the settings queue.
// 0x4f5da0 target: ?QueueUpTracksForStation@CAERadioTrackManager@@QAE_NDPADDAAUtRadioSettings@@@Z
__declspec(noinline) bool CAERadioTrackManager::QueueUpTracksForStation(char station, char* trackCount, char trackType, tRadioSettings& settings) {
    int* list = settings.TrackQueue;
    char* trackTypes = settings.TrackTypes;
    char* trackIndices = settings.TrackIndices;
    int base = station * 0x1f;
    switch (trackType) {
    case RADIO_TRACK_IDENT:
        if (station == 0xc)
            return false;
        list[*trackCount] = ChooseIdentIndex(station);
        if (list[*trackCount] == -1)
            return false;
        trackTypes[*trackCount] = RADIO_TRACK_IDENT;
        ++*trackCount;
        return true;
    case RADIO_TRACK_ADVERT:
        list[*trackCount] = ChooseAdvertIndex(station);
        trackTypes[*trackCount] = RADIO_TRACK_ADVERT;
        ++*trackCount;
        return true;
    case RADIO_TRACK_DJ_BANTER:
        if (station == 0xc)
            return false;
        list[*trackCount] = ChooseDJBanterIndex(station);
        if (list[*trackCount] == -1)
            return false;
        trackTypes[*trackCount] = RADIO_TRACK_DJ_BANTER;
        ++*trackCount;
        return true;
    case RADIO_TRACK_INTRO:
        if (station == 0xc)
            return false;
        trackIndices[*trackCount] = ChooseMusicTrackIndex(station);
        list[*trackCount] = RandomTrackIndex(gRadioIntroTrackRanges[trackIndices[*trackCount] + base][0], gRadioIntroTrackRanges[trackIndices[*trackCount] + base][1]);
        trackTypes[*trackCount] = RADIO_TRACK_INTRO;
        ++*trackCount;
        trackIndices[*trackCount] = trackIndices[*trackCount - 1];
        list[*trackCount] = gRadioMusicTracks[0][trackIndices[*trackCount] + base];
        trackTypes[*trackCount] = RADIO_TRACK_MUSIC;
        ++*trackCount;
        trackIndices[*trackCount] = trackIndices[*trackCount - 1];
        list[*trackCount] = RandomTrackIndex(gRadioOutroTrackRanges[trackIndices[*trackCount] + base][0], gRadioOutroTrackRanges[trackIndices[*trackCount] + base][1]);
        trackTypes[*trackCount] = RADIO_TRACK_OUTRO;
        ++*trackCount;
        return true;
    case RADIO_TRACK_MUSIC: {
        if (station == 0xc) {
            list[*trackCount] = AEUserTracks.SelectTrackIndex();
            trackTypes[*trackCount] = RADIO_TRACK_USER;
            trackIndices[*trackCount] = (char)list[*trackCount];
            ++*trackCount;
            return true;
        }
        trackIndices[*trackCount] = ChooseMusicTrackIndex(station);
        list[*trackCount] = gRadioMusicTracks[0][trackIndices[*trackCount] + base];
        trackTypes[*trackCount] = RADIO_TRACK_MUSIC;
        ++*trackCount;
        trackIndices[*trackCount] = trackIndices[*trackCount - 1];
        list[*trackCount] = RandomTrackIndex(gRadioOutroTrackRanges[trackIndices[*trackCount] + base][0], gRadioOutroTrackRanges[trackIndices[*trackCount] + base][1]);
        if (IsTrackRemoved(list[*trackCount])) {
            for (int t = 4;; t++) {
                if (t > 10) {
                    list[*trackCount] = -1;
                    break;
                }
                list[*trackCount] = RandomTrackIndex(gRadioOutroTrackRanges[trackIndices[*trackCount] + base][0], gRadioOutroTrackRanges[trackIndices[*trackCount] + base][1]);
                if (!IsTrackRemoved(list[*trackCount]))
                    break;
            }
        }
        trackTypes[*trackCount] = RADIO_TRACK_OUTRO;
        ++*trackCount;
        return true;
    }
    case RADIO_TRACK_OUTRO:
        if (station == 0xc)
            return false;
        trackIndices[*trackCount] = ChooseMusicTrackIndex(station);
        list[*trackCount] = RandomTrackIndex(gRadioOutroTrackRanges[trackIndices[*trackCount] + base][0], gRadioOutroTrackRanges[trackIndices[*trackCount] + base][1]);
        trackTypes[*trackCount] = RADIO_TRACK_OUTRO;
        ++*trackCount;
        return true;
    }
    return true;
}

extern char gUserTrackRadioMode;                   // 0xc339e4 (frontend user-track radio mode)
// the queue advances when the hardware starts the second track: the next tracks are picked (music,
// then DJ / advert / ident by the station's rules); user-track mode changes restart the queue
// 0x4f60e0
void CAERadioTrackManager::CheckForTrackConcatenation() {
    char n = 1;
    if (m_ActiveSettings.StationID == 0xc) {
        char mode = (char)m_UserTrackPlayMode;
        if (mode != AEUserTracks.GetPlayMode()) {
            if ((mode == 2 || AEUserTracks.GetPlayMode() == 2) && m_ActiveSettings.PlayTime != -4) {
                AEUserTracks.SetCurrentTrackIndex(m_ActiveSettings.TrackQueue[0]);
                m_ActiveSettings.TrackQueue[1] = AEUserTracks.SelectTrackIndex();
                m_ActiveSettings.TrackTypes[1] = RADIO_TRACK_USER;
                m_ActiveSettings.TrackIndices[1] = (char)m_ActiveSettings.TrackQueue[1];
                n = 2;
                AEAudioHardware.PlayTrack(m_ActiveSettings.TrackQueue[0], m_ActiveSettings.TrackQueue[1], 0, m_ActiveSettings.TrackFlags, m_ActiveSettings.TrackTypes[0] == RADIO_TRACK_USER, m_ActiveSettings.TrackTypes[1] == RADIO_TRACK_USER);
            }
            m_UserTrackPlayMode = AEUserTracks.GetPlayMode();
        }
    }
    int next = m_ActiveSettings.TrackQueue[1];
    if (AEAudioHardware.GetActiveTrackID() != next || next < 0)
        return;
    tRadioSettings& settings = m_ActiveSettings;
    int* list = settings.TrackQueue;
    m_ActiveSettings.PrevTrackIdx = m_ActiveSettings.TrackIndices[0];
    m_ActiveSettings.PrevTrackID = list[0];
    m_ActiveSettings.PrevTrackType = m_ActiveSettings.TrackTypes[0];
    list[0] = list[1];
    m_ActiveSettings.TrackIndices[0] = m_ActiveSettings.TrackIndices[1];
    m_ActiveSettings.TrackTypes[0] = m_ActiveSettings.TrackTypes[1];
    list[1] = list[2];
    m_ActiveSettings.TrackIndices[1] = m_ActiveSettings.TrackIndices[2];
    m_ActiveSettings.TrackTypes[1] = m_ActiveSettings.TrackTypes[2];
    list[2] = list[3];
    m_ActiveSettings.TrackIndices[2] = m_ActiveSettings.TrackIndices[3];
    m_ActiveSettings.TrackTypes[2] = m_ActiveSettings.TrackTypes[3];
    list[3] = list[4];
    m_ActiveSettings.TrackIndices[3] = m_ActiveSettings.TrackIndices[4];
    m_ActiveSettings.TrackTypes[3] = m_ActiveSettings.TrackTypes[4];
    list[4] = -1;
    m_ActiveSettings.TrackTypes[4] = RADIO_TRACK_NONE;
    m_ActiveSettings.TrackIndices[4] = (char)0xff;
    if (list[1] == -1) {
        char st = m_ActiveSettings.StationID;
        if (st == 0xc) {
            if (!gUserTrackRadioMode && RandomBool(0.33f)) {
                list[n] = ChooseAdvertIndex(0xc);
                settings.TrackTypes[n] = RADIO_TRACK_ADVERT;
                n++;
            }
            list[n] = AEUserTracks.SelectTrackIndex();
            settings.TrackTypes[n] = RADIO_TRACK_USER;
            settings.TrackIndices[n] = (char)list[n];
            char m = n + 1;
            list[m] = AEUserTracks.SelectTrackIndex();
            settings.TrackTypes[m] = RADIO_TRACK_USER;
            settings.TrackIndices[m] = (char)list[m];
        } else {
            char k = m_ActiveSettings.TrackTypes[0];
            char kind;
            char who = st;
            if (k == 3 || k == 4 || k == 5) {
                if (st == 0) {
                    kind = 2;
                    who = 0;
                } else {
                    if (m_TracksInARow[st] < 2 && RandomBool(0.5f)) {
                        if (RandomBool(0.5f))
                            QueueUpTracksForStation(m_ActiveSettings.StationID, &n, RADIO_TRACK_IDENT, settings);
                        kind = 3;
                    } else {
                        if (RandomBool(0.5f))
                            QueueUpTracksForStation(m_ActiveSettings.StationID, &n, RADIO_TRACK_IDENT, settings);
                        if (QueueUpTracksForStation(m_ActiveSettings.StationID, &n, RADIO_TRACK_DJ_BANTER, settings))
                            goto queued;
                        kind = 1;
                    }
                    who = m_ActiveSettings.StationID;
                }
            } else
                kind = 3;
            QueueUpTracksForStation(who, &n, kind, settings);
        }
    }
queued:
    AEAudioHardware.PlayTrack(list[0], m_ActiveSettings.TrackQueue[1], 0, m_ActiveSettings.TrackFlags, m_ActiveSettings.TrackTypes[0] == RADIO_TRACK_USER, m_ActiveSettings.TrackTypes[1] == RADIO_TRACK_USER);
}

// 0x4f5cc0
void CAERadioTrackManager::CheckForPause() {
    float v;
    if (!gUserPause && !gCodePause) {
        tVehicleAudioSettings* vehicleSettings = StaticGetPlayerVehicleAudioSettingsForRadio();
        if ((!vehicleSettings || (vehicleSettings->RadioType != 0 && vehicleSettings->RadioType != 3 && vehicleSettings->RadioType != 2)) && !gAudio.IsAmbienceRadioActive()) {
            StopRadio(0, 0);
            gAudio.ReportFrontendAudioEvent(0x23, 0.0f, 1.0f);
            m_PauseMode = 0;
            return;
        }
        v = 1.0f;
        m_PauseMode = 0;
    } else {
        v = m_EnabledInPauseMode ? 1.0f : 0.0f;
        m_PauseMode = 1;
    }
    AEAudioHardware.SetChannelFrequencyScalingFactor((short)m_HwClientHandle, 0, v);
}

// 0x4f5d70
void CAERadioTrackManager::StartTrackPlayback() { AEAudioHardware.SetChannelFlags((unsigned short)m_HwClientHandle, 0, 55); AEAudioHardware.StartTrackPlayback(); UpdateRadioVolumes(); }

// retunes to `station` (13 = off): while paused only the station's timestamp is refreshed; a
// pending station change may be blocked (event 0x23); else the tuning starts (state 3) at a
// track position (0x4f6470, else a fresh random one via 0x4f6a00)
// resumes the station's saved queue (per station 0x2c at +0x100: 3 durations, the time it was left at
// +0x110, the offset in the first track +0x114, 3 tracks +0x118, kinds +0x124, day +0x127, hour
// +0x128) as if it kept playing; false when it is too old (over 5 game hours / past the queue)
// 0x4f6470
bool CAERadioTrackManager::TrackRadioStation(char station, int skipTrack) {
    int st = station;
    tRadioState* saved = &m_RadioStates[st];
    char hour = saved->GameClockHours;
    char n = 0;
    int cum = 0;
    if (hour >= 0 && saved->GameClockDays >= 0) {
        int days = gClockDay - saved->GameClockDays;
        if (days < 0) {
            char m = gClockMonth - 1;
            if (m < 0)
                m = gClockMonth + 11;
            days += gDaysInMonth[m];
        }
        if (days * 24 - hour + gClockHours > 5)
            return false;
    }
    int elapsed = gAudioTimeMs - saved->TimeInMs;
    if (elapsed < 7001)
        elapsed = 7000;
    if ((char)skipTrack && elapsed <= saved->Elapsed[0] + 1)
        elapsed = saved->Elapsed[0] + 1;
    tRadioSettings& settings = m_RequestedSettings;
    int* list = settings.TrackQueue;
    for (int i = 0; i < 5; i++) {
        list[i] = -1;
        m_RequestedSettings.TrackTypes[i] = RADIO_TRACK_NONE;
        m_RequestedSettings.TrackIndices[i] = (char)0xff;
    }
    int* dur = saved->Elapsed;
    int* trk = saved->TrackQueue;
    char* kind = saved->TrackTypes;
    for (int i = 0; i < 3; i++) {
        cum += dur[i];
        if (elapsed > cum)
            continue;
        if (i == 0)
            m_RequestedSettings.PlayTime = saved->TrackPlayTime + elapsed;
        else
            m_RequestedSettings.PlayTime = dur[i] - cum + elapsed;
        switch (kind[i]) {
        case RADIO_TRACK_IDENT:
        case RADIO_TRACK_ADVERT:
        case RADIO_TRACK_DJ_BANTER:
            list[0] = trk[i];
            m_RequestedSettings.TrackTypes[0] = kind[i];
            n = 1;
            if (station == 0xc)
                QueueUpTracksForStation(0xc, &n, RADIO_TRACK_MUSIC, settings);
            else
                QueueUpTracksForStation(station, &n, RADIO_TRACK_INTRO, settings);
            return true;
        case RADIO_TRACK_INTRO:
            list[0] = trk[i];
            m_RequestedSettings.TrackTypes[0] = kind[i];
            list[1] = trk[i + 1];
            m_RequestedSettings.TrackTypes[1] = kind[i + 1];
            list[2] = trk[i + 2];
            m_RequestedSettings.TrackTypes[2] = kind[i + 2];
            return true;
        case RADIO_TRACK_MUSIC:
            list[0] = trk[i];
            m_RequestedSettings.TrackTypes[0] = kind[i];
            list[1] = trk[i + 1];
            m_RequestedSettings.TrackTypes[1] = kind[i + 1];
            return true;
        case RADIO_TRACK_OUTRO:
            list[0] = trk[i];
            m_RequestedSettings.TrackTypes[0] = kind[i];
            n = 1;
            if (station == 0) {
                QueueUpTracksForStation(0, &n, RADIO_TRACK_DJ_BANTER, settings);
                return true;
            }
            if (RandomBool(0.5f))
                QueueUpTracksForStation(station, &n, RADIO_TRACK_IDENT, settings);
            if (!QueueUpTracksForStation(station, &n, RADIO_TRACK_DJ_BANTER, settings))
                QueueUpTracksForStation(station, &n, RADIO_TRACK_ADVERT, settings);
            return true;
        case RADIO_TRACK_USER:
            list[0] = trk[i];
            m_RequestedSettings.TrackTypes[0] = kind[i];
            list[1] = trk[i + 1];
            m_RequestedSettings.TrackTypes[1] = kind[i + 1];
            if (list[1] == -1) {
                AEUserTracks.SetCurrentTrackIndex(list[0]);
                list[1] = AEUserTracks.SelectTrackIndex();
                m_RequestedSettings.TrackTypes[1] = RADIO_TRACK_USER;
                m_RequestedSettings.TrackIndices[1] = (char)list[1];
            }
            return true;
        default:
            return false;
        }
    }
    char kindNext;
    if (elapsed <= cum + 7000) {
        if (station == 0xc) {
            if (m_RadioStates[12].TrackQueue[0] != -1 && m_RadioStates[12].TrackTypes[0] == 7)
                AEUserTracks.SetCurrentTrackIndex(m_RadioStates[12].TrackQueue[0]);
            QueueUpTracksForStation(0xc, &n, RADIO_TRACK_MUSIC, settings);
            kindNext = 4;
        } else
            kindNext = 3;
        QueueUpTracksForStation(station, &n, kindNext, settings);
        elapsed -= cum;
        if (elapsed > 4999)
            elapsed = 5000;
        m_RequestedSettings.PlayTime = elapsed;
        return true;
    }
    if (elapsed <= cum + 0x25d78) {
        QueueUpTracksForStation(station, &n, RADIO_TRACK_MUSIC, settings);
        m_RequestedSettings.PlayTime = elapsed - cum - 5000;
        return true;
    }
    if (cum + 160000 < elapsed)
        return false;
    if (station == 0xc) {
        if (m_RadioStates[12].TrackQueue[0] != -1 && m_RadioStates[12].TrackTypes[0] == 7)
            AEUserTracks.SetCurrentTrackIndex(m_RadioStates[12].TrackQueue[0]);
        QueueUpTracksForStation(0xc, &n, RADIO_TRACK_MUSIC, settings);
        if (gUserTrackRadioMode || !RandomBool(0.33f))
            goto done;
        kindNext = 1;
    } else {
        QueueUpTracksForStation(station, &n, RADIO_TRACK_OUTRO, settings);
        AddMusicTrackIndexToHistory(station, m_RequestedSettings.TrackIndices[n - 1]);
        if (station == 0)
            kindNext = 2;
        else if (!RandomBool(0.5f)) {
            if (RandomBool(0.5f))
                QueueUpTracksForStation(station, &n, RADIO_TRACK_IDENT, settings);
            if (QueueUpTracksForStation(station, &n, RADIO_TRACK_DJ_BANTER, settings))
                goto done;
            kindNext = 1;
        } else {
            if (RandomBool(0.5f))
                QueueUpTracksForStation(station, &n, RADIO_TRACK_IDENT, settings);
            kindNext = 3;
        }
    }
    QueueUpTracksForStation(station, &n, kindNext, settings);
done:
    m_RequestedSettings.PlayTime = elapsed - cum - 0x25d78;
    return true;
}

// a fresh queue for the station at +0x88 (5 tracks, kinds at +0xb4, sets at +0xbb)
// 0x4f6a00
void CAERadioTrackManager::ChooseTracksForStation(char station) {
    tRadioSettings& settings = m_RequestedSettings;
    int* list = settings.TrackQueue;
    char n = 0;
    for (int i = 0; i < 5; i++) {
        list[i] = -1;
        m_RequestedSettings.TrackTypes[i] = RADIO_TRACK_NONE;
        m_RequestedSettings.TrackIndices[i] = (char)0xff;
    }
    if (!RandomBool(0.95f)) {
        if (station == 0) {
            QueueUpTracksForStation(0, &n, RADIO_TRACK_DJ_BANTER, settings);
            QueueUpTracksForStation(station, &n, RADIO_TRACK_INTRO, settings);
            return;
        }
        if (RandomBool(0.5f))
            QueueUpTracksForStation(station, &n, RADIO_TRACK_IDENT, settings);
        if (!QueueUpTracksForStation(station, &n, RADIO_TRACK_DJ_BANTER, settings))
            QueueUpTracksForStation(station, &n, RADIO_TRACK_ADVERT, settings);
        if (station == 0xc) {
            QueueUpTracksForStation(0xc, &n, RADIO_TRACK_MUSIC, settings);
            return;
        }
    } else {
        if (station == 0xc) {
            QueueUpTracksForStation(0xc, &n, RADIO_TRACK_MUSIC, settings);
            QueueUpTracksForStation(0xc, &n, RADIO_TRACK_MUSIC, settings);
            if (!gUserTrackRadioMode && RandomBool(0.33f))
                QueueUpTracksForStation(0xc, &n, RADIO_TRACK_ADVERT, settings);
            return;
        }
        if (RandomBool(0.9f)) {
            QueueUpTracksForStation(station, &n, RADIO_TRACK_MUSIC, settings);
            return;
        }
        if (!RandomBool(0.5f)) {
            QueueUpTracksForStation(station, &n, RADIO_TRACK_OUTRO, settings);
            AddMusicTrackIndexToHistory(station, m_RequestedSettings.TrackIndices[n - 1]);
            if (station == 0) {
                QueueUpTracksForStation(0, &n, RADIO_TRACK_DJ_BANTER, settings);
                return;
            }
            if (!RandomBool(0.5f)) {
                if (RandomBool(0.5f))
                    QueueUpTracksForStation(station, &n, RADIO_TRACK_IDENT, settings);
                if (QueueUpTracksForStation(station, &n, RADIO_TRACK_DJ_BANTER, settings))
                    return;
                QueueUpTracksForStation(station, &n, RADIO_TRACK_ADVERT, settings);
                return;
            }
        }
        if (RandomBool(0.5f))
            QueueUpTracksForStation(station, &n, RADIO_TRACK_IDENT, settings);
    }
    QueueUpTracksForStation(station, &n, RADIO_TRACK_INTRO, settings);
}

// 0x4f6c60
void CAERadioTrackManager::StartRadio(char station, char bassSetting, float bassGain, int skipTrack) {
    if (station >= 0xe)
        station = 0xd;
    if (gUserPause || gCodePause) {
        m_EnabledInPauseMode = 1;
        if ((m_Mode != RADIO_STOPPED || m_IsInitialised || m_StationsListed || m_StationsListDown) && station == m_ActiveSettings.StationID) {
            m_RadioStates[station].TimeInPauseModeInMs = gPauseModeTimeMs;
            return;
        }
    }
    if (station != 0xd && gAudio.IsAmbienceTrackActive()) {
        if (!gUserPause && !gCodePause && gAudio.DoesAmbienceTrackOverrideRadio()) {
            gAudio.ReportFrontendAudioEvent(0x23, 0.0f, 1.0f);
            return;
        }
        gAudio.StopAmbienceTrack(0);
    }
    m_RequestedSettings.BassGain = bassGain;
    m_RequestedSettings.StationID = station;
    m_RequestedSettings.BassSetting = bassSetting;
    if (station == 0xd) {
        for (int i = 0; i < 5; i++) {
            m_RequestedSettings.TrackQueue[i] = -1;
            m_RequestedSettings.TrackTypes[i] = RADIO_TRACK_NONE;
            m_RequestedSettings.TrackIndices[i] = -1;
        }
    } else if (m_RadioStates[station].TimeInMs < 0 || !TrackRadioStation(station, skipTrack)) {
        ChooseTracksForStation(m_RequestedSettings.StationID);
        m_RequestedSettings.PlayTime = RandomTrackIndex(0, 300000);
    }
    int st = m_Mode;
    m_IsInitialised = 1;
    if (st == 0 || st == 1 || st == 2)
        m_Mode = RADIO_STOPPING;
    m_RadioStates[m_RequestedSettings.StationID].TimeInPauseModeInMs = -1;
}

// applies a retune request: state 3 tunes its station; state 0 does too, unless the station the
// player last left (+0x74) is recent enough (within 60 s and less than 6 game hours) to go back to
// 0x4f6df0
void CAERadioTrackManager::StartRadioWithSettings(tVehicleAudioSettings* vehicleSettings) {
    if (gReplayMode == 1)
        return;
    if (vehicleSettings->RadioType == 3) {
        StartRadio(0, vehicleSettings->BassSetting, vehicleSettings->BassFactor, 0);
        return;
    }
    if (vehicleSettings->RadioType != 0)
        return;
    int last = m_SavedRadioStationId;
    if (m_RadioAutoSelect && last >= 0 && last != vehicleSettings->RadioStation && last != 0xd && last != 0 &&
        gAudioTimeMs <= m_SavedTimeMs + 60000 && (char)m_SavedGameClockHours >= 0 && (char)m_SavedGameClockDays >= 0) {
        int days = gClockDay - (char)m_SavedGameClockDays;
        if (days < 0) {
            char m = gClockMonth - 1;
            if (m < 0)
                m = gClockMonth + 11;
            days += gDaysInMonth[m];
        }
        if (days * 24 - (char)m_SavedGameClockHours + gClockHours < 6) {
            gAudio.ReportFrontendAudioEvent(0x22, 0.0f, 1.0f);
            StartRadio((char)m_SavedRadioStationId, vehicleSettings->BassSetting, vehicleSettings->BassFactor, 0);
            return;
        }
    }
    StartRadio(vehicleSettings->RadioStation, vehicleSettings->BassSetting, vehicleSettings->BassFactor, 0);
}

char* GetPad(int i);                        // 0x550530
extern int gRadioPreviousStreamState;                            // 0x93bd4c (the stream state of the last call)
// plays the station track at `kind` (0..2 by AddIdentIndexToHistory/4df0/4e40, 3..5 / 7 by AddMusicTrackIndexToHistory)
static void RecordPlayedTrack(CAERadioTrackManager* r, char kind, int track, char extra) {
    char st = r->m_ActiveSettings.StationID;
    if (kind == 3 || kind == 4 || kind == 5 || kind == 7)
        r->AddMusicTrackIndexToHistory(st, extra);
    else if (kind == 0)
        r->AddIdentIndexToHistory(st, track);
    else if (kind == 1)
        r->AddAdvertIndexToHistory(st, track);
    else if (kind == 2)
        r->AddDJBanterIndexToHistory(st, track);
}
extern float gCameraAverageSpeed;            // 0xbfc56c
// the station-change input: a scripted station (+0x7c) or the pad's next / previous buttons step
// the offset +0x6c (+0x70 the last one); after a short pause the station that far from the current
// one (+0xad, 1..13 wrapping) is tuned, 13 (off) and 12 (user tracks, none found) at once
// 0x4f6f30
void CAERadioTrackManager::CheckForStationRetune() {
    if (!m_ActiveSettings.StationID)
        return;
    int st = m_Mode;
    m_RetuneJustStarted = 0;
    if (st == 0 || st == 1 || st == 2 || m_IsInitialised || m_StationsListed || m_StationsListDown || m_ActiveSettings.StationID == 0xd) {
        tVehicleAudioSettings* vehicleSettings;
        if (!AudioEngine.GetCutsceneTrackStatus() && (vehicleSettings = StaticGetPlayerVehicleAudioSettingsForRadio()) != 0 && (vehicleSettings->RadioType == 0 || vehicleSettings->RadioType == 3 || vehicleSettings->RadioType == 2) &&
            gReplayMode != 1) {
            if ((StaticGetPlayerVehicleAudioSettingsForRadio())->RadioType != 0)
                return;
            if (m_RadioStationScriptRequest >= 0) {
                m_StationsListDown = m_StationsListed;
                m_StationsListed = m_RadioStationScriptRequest - m_RequestedSettings.StationID;
                m_RadioStationScriptRequest = -1;
                m_TimeRadioStationRetuned = gAudioTimeMs;
            } else if (((CPad*)GetPad(0))->NextStationJustUp()) {
                m_StationsListDown = m_StationsListed;
                m_StationsListed += 1;
                m_TimeRadioStationRetuned = gAudioTimeMs;
            } else if (((CPad*)GetPad(0))->LastStationJustUp()) {
                m_StationsListDown = m_StationsListed;
                m_StationsListed -= 1;
                m_TimeRadioStationRetuned = gAudioTimeMs;
            } else
                goto change;
            m_DisplayStationName = 1;
            m_RetuneJustStarted = 1;
        }
    }
change:
    if (!m_StationsListed && !m_StationsListDown)
        return;
    char s = m_RequestedSettings.StationID + (char)m_StationsListed;
    if (s < 1)
        s += 0xd;
    else if (s > 0xd)
        s -= 0xd;
    if (s == 0xd || (s == 0xc && gUserTrackCount < 2)) {
        StopRadio(0, 0);
        gAudio.ReportFrontendAudioEvent(0x26, 0.0f, 1.0f);
        gAudio.ReportFrontendAudioEvent(0x23, 0.0f, 1.0f);
        StartRadio(s, m_ActiveSettings.BassSetting, m_ActiveSettings.BassGain, 0);
        m_StationsListDown = 0;
        m_StationsListed = 0;
        return;
    }
    if (m_ActiveSettings.StationID == 0xd) {
        gAudio.ReportFrontendAudioEvent(0x25, 0.0f, 1.0f);
        m_ActiveSettings.StationID = -1;
    } else {
        StopRadio(0, 0);
    }
    gAudio.ReportFrontendAudioEvent(0x22, 0.0f, 1.0f);
    unsigned wait = gCameraAverageSpeed > 0.9f ? 4000 : 2000;
    if (m_TimeRadioStationRetuned + 1500 < gAudioTimeMs && m_PlayBeginTime + wait < gAudioTimeMs) {
        StartRadio(s, m_ActiveSettings.BassSetting, m_ActiveSettings.BassGain, 0);
        m_StationsListDown = 0;
        m_StationsListed = 0;
    }
}

// the radio while paused: a pending station change (+0x78) is applied (13 = switch off) once 700 ms
// have passed since it was asked (+0x5c), with the front-end beeps
// 0x4f71b0
void CAERadioTrackManager::CheckForStationRetuneDuringPause() {
    if (!m_ActiveSettings.StationID && !(m_Mode == RADIO_STOPPED && !m_IsInitialised && !m_StationsListed && !m_StationsListDown))
        return;
    if (m_RadioStationMenuRequest == 0xd) {
        gAudio.ReportFrontendAudioEvent(0x26, 0.0f, 1.0f);
        gAudio.ReportFrontendAudioEvent(0x23, 0.0f, 1.0f);
        StartRadio(0xd, m_ActiveSettings.BassSetting, m_ActiveSettings.BassGain, 0);
        m_RadioStationMenuRequest = -1;
        return;
    }
    if (m_RadioStationMenuRequest < 0)
        return;
    if (m_ActiveSettings.StationID == 0xd) {
        gAudio.ReportFrontendAudioEvent(0x25, 0.0f, 1.0f);
        m_ActiveSettings.StationID = -1;
    } else {
        gAudio.StopRadio(0, 1);
    }
    gAudio.ReportFrontendAudioEvent(0x22, 0.0f, 1.0f);
    if (m_RetuneStartedTime + 700 < (unsigned)gPauseModeTimeMs) {
        StartRadio((char)m_RadioStationMenuRequest, m_ActiveSettings.BassSetting, m_ActiveSettings.BassGain, 0);
        m_RadioStationMenuRequest = -1;
    }
}

// the radio's per-frame service with the stream state `streamState`: the play queue (+0xc4 tracks,
// +0xf0 kinds) and state machine +0x68 (0 start the stream, 1 wait until it plays (-2) or failed (-8:
// the user-track fallback), 2 playing: track changes are logged, the user-track station (12) moves
// on; 3/5 stop, 4 -> 5, 6 wait for the stop, 7 stopped)
// 0x4f72e0
void CAERadioTrackManager::Service(int streamState) {
    gRadioPreviousStreamState = m_ActiveSettings.PlayTime;
    m_ActiveSettings.PlayTime = streamState;
    m_ActiveSettings.TrackLengthMs = AEAudioHardware.GetTrackLengthMs();
    m_ActiveSettings.CurrTrackID = AEAudioHardware.GetPlayingTrackID();
    if (!gUserPause && !gCodePause) {
        CheckForMissionStatsChanges();
        CheckForStationRetune();
    } else {
        CheckForStationRetuneDuringPause();
    }
    if (m_IsInitialised && m_Mode == RADIO_STOPPED) {
        if (m_RequestedSettings.StationID == 0xd) {
            memcpy(&m_ActiveSettings, &m_RequestedSettings, sizeof(m_ActiveSettings));
            tVehicleAudioSettings* vehicleSettings = StaticGetPlayerVehicleAudioSettingsForRadio();
            if (vehicleSettings && (vehicleSettings->RadioType == 0 || vehicleSettings->RadioType == 3 || vehicleSettings->RadioType == 2)) {
                m_DisplayStationName = 1;
                goto service;
            }
        } else {
            if (gAudio.IsAmbienceTrackActive())
                goto service;
            memcpy(&m_ActiveSettings, &m_RequestedSettings, sizeof(m_ActiveSettings));
            m_Mode = RADIO_STARTING;
            if (IsVehicleRadioActive()) {
                m_DisplayStationName = 1;
                goto service;
            }
        }
        m_IsInitialised = 0;
    }
service:
    switch (m_Mode) {
    case RADIO_STARTING:
        if (m_ActiveSettings.PlayTime < 0)
            m_ActiveSettings.PlayTime = 0;
        AEAudioHardware.SetBassSetting(m_BassEnhance ? m_ActiveSettings.BassSetting : 0, m_ActiveSettings.BassGain);
        AEAudioHardware.PlayTrack(m_ActiveSettings.TrackQueue[0], m_ActiveSettings.TrackQueue[1], m_ActiveSettings.PlayTime, m_ActiveSettings.TrackFlags, m_ActiveSettings.TrackTypes[0] == RADIO_TRACK_USER, m_ActiveSettings.TrackTypes[1] == RADIO_TRACK_USER);
        m_Mode = RADIO_WAITING_TO_PLAY;
        return;
    case RADIO_WAITING_TO_PLAY:
        if (m_ActiveSettings.PlayTime == -2) {
            gAudio.ReportFrontendAudioEvent(0x23, 0.0f, 1.0f);
            StartTrackPlayback();
            m_PlayBeginTime = gAudioTimeMs;
            m_RadioStates[m_ActiveSettings.StationID].TimeInPauseModeInMs = gPauseModeTimeMs;
            m_Mode = RADIO_PLAYING;
            return;
        }
        if (m_ActiveSettings.PlayTime == -8 &&
            (m_ActiveSettings.CurrTrackID == m_ActiveSettings.TrackQueue[1] || (m_ActiveSettings.CurrTrackID == m_ActiveSettings.TrackQueue[0] && m_ActiveSettings.TrackQueue[1] == -1))) {
            m_ActiveSettings.TrackQueue[0] = ChooseAdvertIndex(0xc);
            m_ActiveSettings.TrackTypes[0] = RADIO_TRACK_ADVERT;
            m_ActiveSettings.TrackQueue[1] = AEUserTracks.SelectTrackIndex();
            m_ActiveSettings.TrackTypes[1] = RADIO_TRACK_USER;
            m_ActiveSettings.TrackIndices[1] = (char)m_ActiveSettings.TrackQueue[1];
            m_Mode = RADIO_STARTING;
            return;
        }
        return;
    case RADIO_PLAYING:
        if (m_ActiveSettings.StationID == 0xc && m_ActiveSettings.PlayTime == -6) {
            if (AEAudioHardware.GetActiveTrackID() == m_ActiveSettings.TrackQueue[0] && m_ActiveSettings.TrackQueue[1] != -1) {
                m_ActiveSettings.TrackQueue[0] = m_ActiveSettings.TrackQueue[1];
                m_ActiveSettings.TrackIndices[0] = m_ActiveSettings.TrackIndices[1];
                m_ActiveSettings.TrackTypes[0] = m_ActiveSettings.TrackTypes[1];
                m_ActiveSettings.TrackQueue[1] = AEUserTracks.SelectTrackIndex();
                m_ActiveSettings.TrackTypes[1] = RADIO_TRACK_USER;
                m_ActiveSettings.TrackIndices[1] = (char)m_ActiveSettings.TrackQueue[1];
            } else {
                m_ActiveSettings.TrackQueue[0] = AEUserTracks.SelectTrackIndex();
                m_ActiveSettings.TrackTypes[0] = RADIO_TRACK_USER;
                m_ActiveSettings.TrackIndices[0] = (char)m_ActiveSettings.TrackQueue[0];
                m_ActiveSettings.TrackQueue[1] = AEUserTracks.SelectTrackIndex();
                m_ActiveSettings.TrackTypes[1] = RADIO_TRACK_USER;
                m_ActiveSettings.TrackIndices[1] = (char)m_ActiveSettings.TrackQueue[1];
            }
            m_Mode = RADIO_STARTING;
        }
        if (m_ActiveSettings.TrackQueue[0] == m_ActiveSettings.CurrTrackID) {
            RecordPlayedTrack(this, m_ActiveSettings.TrackTypes[0], m_ActiveSettings.TrackQueue[0], m_ActiveSettings.TrackIndices[0]);
            m_ActiveSettings.CurrTrackType = m_ActiveSettings.TrackTypes[0];
            m_ActiveSettings.CurrTrackIdx = m_ActiveSettings.TrackIndices[0];
        } else if (m_ActiveSettings.PrevTrackID == m_ActiveSettings.CurrTrackID) {
            RecordPlayedTrack(this, m_ActiveSettings.PrevTrackType, m_ActiveSettings.PrevTrackID, m_ActiveSettings.PrevTrackIdx);
            m_ActiveSettings.CurrTrackType = m_ActiveSettings.PrevTrackType;
            m_ActiveSettings.CurrTrackIdx = m_ActiveSettings.PrevTrackIdx;
        }
        if (m_ActiveSettings.StationID == 0xc && (m_ActiveSettings.TrackTypes[0] == RADIO_TRACK_USER || !CUserTracks::GetPlayMode())) {
            if (((CPad*)GetPad(0))->IsRadioTrackSkipPressed()) {
                StopRadio(0, 1);
                while (IsRadioOn()) {
                    Service(AEAudioHardware.GetTrackPlayTime());
                    AEAudioHardware.Service();
                }
                StartRadio(m_ActiveSettings.StationID, m_ActiveSettings.BassSetting, m_ActiveSettings.BassGain, 1);
            }
        }
        CheckForPause();
        UpdateRadioVolumes();
        CheckForTrackConcatenation();
        gAudio.ReportFrontendAudioEvent(0x23, 0.0f, 1.0f);
        return;
    case RADIO_STOPPING:
    case RADIO_STOPPING_CHANNELS_STOPPED:
        AEAudioHardware.StopTrack();
        m_Mode = RADIO_WAITING_TO_STOP;
        return;
    case RADIO_STOPPING_SILENCED:
        m_Mode = RADIO_STOPPING_CHANNELS_STOPPED;
        return;
    case RADIO_WAITING_TO_STOP: {
        int s = m_ActiveSettings.PlayTime;
        if (s == -6 || s == -8)
            m_Mode = RADIO_STOPPED;
        else if (s == -7 || s == -2)
            AEAudioHardware.StopTrack();
        return;
    }
    }
}

// Inferred inline CAESound emission: the halfword store agrees with its m_PlayTime layout.
// No direct callers survive; the owner/name remain provisional.
// 0x4f7890
void CAESound::SetPlayTime(short value) { m_PlayTime = value; }

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_938dd8; // 0x938dd8
// 0x89a130 target: ??__Eg_bf1364@@YAXXZ
float g_bf1364 = g_938dd8 * 10.0; // 0xbf1364
extern float g_93b9d0; // 0x93b9d0
// 0x89a150 target: ??__Eg_bf226c@@YAXXZ
float g_bf226c = g_93b9d0 * 10.0; // 0xbf226c

#include "StaticObjects.h"
// the object is not identifiable: its dtor is empty
// 0x89a170 target: ??__EgStatic_89a170@@YAXXZ
// 0x89d5a0 target: ??__FgStatic_89a170@@YAXXZ
CStaticE_89a170 gStatic_89a170;
