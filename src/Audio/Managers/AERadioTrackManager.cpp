#include "AEVehicleAudioSettings.h"
#include "RadioStats.h"
#include "AEAudioUtility.h"
#include "AEAudioPlatform.h"
#include "AEPedSpeechState.h"
#include "AEAudioGameState.h"
#include "AEAudioData.h"
#include "AEAudioHardware.h"
#include "AERadioTrackManager.h"
#include "AESoundManager.h"
#include "AEUserTracks.h"
#include "AudioEngine.h"
#include "AERadioData.h"
#include "AEVehicleAudioState.h"
#include "AESound.h"
#include "Text.h"
#include "AEUserTracks.h"
#include "Pad.h"
#include "Common.h"
#include "HudColours.h"
#include "RGBA.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "Vector.h"
#include "StaticObjects.h"
#include "Timer.h"
#include "Zone.h"
#include "MenuMgr.h"
float gGameAccelerationConst_AERadioTrackManager1 = 0.0004f; // 0x938dd8
float gGameAccelerationConst_AERadioTrackManager2 = 0.0004f; // 0x93b9d0
unsigned char gDaysInMonth[12] = {31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31}; // 0x93f66c
unsigned char gCodePause; // 0xc0fd39

// Radio manager and inline emissions; original object boundaries remain provisional.
// The pad query at 0x4f3260 is emitted here but belongs to CPad.

float GetStatValue(unsigned short a0); // 0x56f540
void FontSetFontStyle(unsigned char a);                  // 0x736d30
void FontSetJustify(unsigned char a);            // 0x736ee0
void FontSetBackground(unsigned char a, unsigned char b); // 0x736e90
void FontSetScale(float x, float y);                // 0x736c00
void FontSetProportional(unsigned char a);                  // 0x736e80
void FontSetOrientation(unsigned char a);                  // 0x736ef0
void FontSetRightJustifyWrap(float a);                          // 0x736d90
void FontSetEdge(unsigned char a);                  // 0x736e60
void FontSetDropColor(CRGBA c);                   // 0x736db0
void FontSetColor(CRGBA c);                  // 0x736ca0
void PrintString(float x, float y, const char* s);  // 0x738180
void FontRender();                                  // 0x737b80
bool ForecastWeather(int weather, int a); // 0x75cbf0 is weather type `weather` in the upcoming cycle window
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; the header is handlingMgr.h: static const GAME_ACCELERATION_CONST).
// 0x89a130 target: ??__EgGameAccelerationConstX10_AERadioTrackManager1@@YAXXZ
float gGameAccelerationConstX10_AERadioTrackManager1 = gGameAccelerationConst_AERadioTrackManager1 * 10.0; // 0xbf1364
// 0x89a150 target: ??__EgGameAccelerationConstX10_AERadioTrackManager2@@YAXXZ
float gGameAccelerationConstX10_AERadioTrackManager2 = gGameAccelerationConst_AERadioTrackManager2 * 10.0; // 0xbf226c

// (m_bRadioTrackSkip new && !old)
// 0x4f3260
int CPad::RadioTrackSkipJustDown() {
    if (NewState.m_bRadioTrackSkip && !OldState.m_bRadioTrackSkip) {
        return 1;
    }
    return 0;
}

// tracks that never play (cut content ranges)
// Steam-only (the 1.0 exe has nothing between CPad::RadioTrackSkipJustDown 0x4e7f20 and
// CAERadioTrackManager::Reset 0x4e7f80, its neighbours here): true for the music tracks removed from later
// releases. Each range starts at a song in the 1.0 gRadioMusicTracks (294 = Playback FM's 10th,
// 513 / 527 = K-DST's 1st / 3rd, ...); the 14 ranges cover 17 songs. Name from that behaviour.
// 0x4f32c0 target: ?IsTrackRemoved@@YA_NH@Z
__declspec(noinline) bool IsTrackRemoved(int trackId) {
    if ((trackId >= 0x126 && trackId <= 300) || (trackId >= 0x201 && trackId <= 0x207) || (trackId >= 0x20f && trackId <= 0x215) || (trackId >= 0x350 && trackId <= 0x356) || (trackId >= 0x373 && trackId <= 0x379) || (trackId >= 0x3a4 && trackId <= 0x3aa) || (trackId >= 0x45e && trackId <= 0x464) || (trackId >= 0x480 && trackId <= 0x485) || (trackId >= 0x515 && trackId <= 0x522) || (trackId >= 0x614 && trackId <= 0x621) || (trackId >= 0x6aa && trackId <= 0x6b0) || (trackId >= 0x6cd && trackId <= 0x6d3) || (trackId >= 0x6da && trackId <= 0x6e7) || (trackId >= 0x6f6 && trackId <= 0x6fa) || (unsigned)(trackId - 0x711) <= 4)
        return true;
    return false;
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
        m_RadioStates[i].TimeInPauseModeInMs = -1;
        m_RadioStates[i].TimeInMs = -1;
        m_RadioStates[i].TrackPlayTime = -1;
        m_RadioStates[i].GameClockDays = -1;
        m_RadioStates[i].GameClockHours = -1;
        for (int j = 0; j < 3; j++) {
            m_RadioStates[i].Elapsed[j] = 0;
            m_RadioStates[i].TrackQueue[j] = -1;
            m_RadioStates[i].TrackTypes[j] = RADIO_TRACK_NONE;
        }
        m_TracksInARow[i] = 0;
    }
    m_RequestedSettings.StationID = (char)RandomTrackIndex(1, 0xd);
    m_RequestedSettings.BassSetting = 0;
    m_RequestedSettings.TrackFlags = 2;
    m_RequestedSettings.CurrTrackType = RADIO_TRACK_NONE;
    m_RequestedSettings.PrevTrackType = RADIO_TRACK_NONE;
    m_RequestedSettings.CurrTrackIdx = -1;
    m_RequestedSettings.PrevTrackIdx = -1;
    m_SavedGameClockDays = 0xff;
    m_SavedGameClockHours = 0xff;
    m_RadioAutoSelect = 1;
    m_BassEnhance = 1;
    for (int i = 0; i < 5; i++) {
        m_RequestedSettings.TrackIndices[i] = -1;
        m_RequestedSettings.TrackQueue[i] = -1;
        m_RequestedSettings.TrackTypes[i] = RADIO_TRACK_NONE;
    }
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
    gRadioSpecialDJBanterPending = 3;
    gRadioSpecialDJBanterIndex = -1;
    m_PauseMode = 0;
    m_RetuneJustStarted = 0;
    m_RadioDuckedVolume = 0.0f;
    m_RadioDuckFadeRate = 0.0f;
    ResetStatistics();
}

// the same reset as the end of 0x4f33b0
// 0x4f36d0
void CAERadioTrackManager::ResetStatistics() {
    gRadioCitiesPassed = 0;
    gRadioLastGameClockDays = -1;
    gRadioLastGameClockHours = -1;
    gRadioTimeoutHours = 0xff;
    gRadioStatsPassedCasino3 = 0;
    gRadioStatsPassedCasino6 = 0;
    gRadioStatsPassedCasino10 = 0;
    gRadioStatsPassedCat1 = 0;
    gRadioStatsPassedDesert1 = 0;
    gRadioStatsPassedDesert3 = 0;
    gRadioStatsPassedDesert5 = 0;
    gRadioStatsPassedDesert8 = 0;
    gRadioStatsPassedDesert10 = 0;
    gRadioStatsPassedFarlie3 = 0;
    gRadioStatsPassedLAFin2 = 0;
    gRadioStatsPassedMansion2 = 0;
    gRadioStatsPassedRyder2 = 0;
    gRadioStatsPassedRiot1 = 0;
    gRadioStatsPassedSCrash1 = 0;
    gRadioStatsPassedStrap4 = 0;
    gRadioStatsPassedSweet2 = 0;
    gRadioStatsPassedTruth2 = 0;
    gRadioStatsPassedVCrash2 = 0;
    gRadioStatsStartedBadlands = 0;
    gRadioStatsStartedCat2 = 0;
    gRadioStatsStartedCrash1 = 0;
}

// 0x4f3760
void CAERadioTrackManager::RetuneRadio(char station) {
    if (station == 12 && gUserTracks.m_nTracks <= 1)
        station = 13;
    if (!gUserPause && !gCodePause) {
        m_RadioStationScriptRequest = station;
        return;
    }
    m_RadioStationMenuRequest = station;
    m_RetuneStartedTime = gTime2;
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
void CAERadioTrackManager::InitialiseRadioStationID(char station) {
    m_RequestedSettings.StationID = station;
    m_ActiveSettings.StationID = station;
}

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
    if (s == -1) s = 13;
    return s;
}

// One story: its counter follows the stat, and the first completion makes the news due for a week.
#define CHECK_MISSION_STAT(counter, stat, story)                 \
    if (GetStatValue(stat) > (float)counter) {                   \
        counter = (char)(int)GetStatValue(stat);                 \
        if (counter == 1) {                                      \
            gRadioLastGameClockDays = gClockDay;                 \
            gRadioLastGameClockHours = gClockHours;              \
            gRadioTimeoutHours = 0xa8;                           \
            gRadioSpecialDJBanterPending = 2;                    \
            gRadioSpecialDJBanterIndex = story;                  \
        }                                                        \
    }

// the radio news: a story (0x93b9e0's +0x... byte at 0xbf226a) becomes due when its stat counter rises
// (0xb5: mode 1 for 24 h, the others mode 2 for 168 h); mode 3 once the time has passed
// 0x4f38f0
void CAERadioTrackManager::CheckForMissionStatsChanges() {
    if (gRadioSpecialDJBanterPending != 3) {
        int lastDay = gRadioLastGameClockDays;
        int days = gClockDay - lastDay;
        if (days < 0) {
            char m = gClockMonth - 1;
            if (m < 0)
                m += 12;
            days += gDaysInMonth[m];
        }
        if (days * 24 - gRadioLastGameClockHours + gClockHours >= gRadioTimeoutHours)
            gRadioSpecialDJBanterPending = 3;
    }
    if (GetStatValue(0xb5) > (float)gRadioCitiesPassed) {
        gRadioCitiesPassed = (char)(int)GetStatValue(0xb5);
        if (gRadioCitiesPassed == 1 || gRadioCitiesPassed == 2) {
            gRadioLastGameClockDays = gClockDay;
            gRadioLastGameClockHours = gClockHours;
            gRadioTimeoutHours = 0x18;
            gRadioSpecialDJBanterPending = 1;
            gRadioSpecialDJBanterIndex = gRadioCitiesPassed - 1;
        }
    }
    CHECK_MISSION_STAT(gRadioStatsPassedCasino3, 0x147, 0)
    CHECK_MISSION_STAT(gRadioStatsPassedCasino6, 0x148, 1)
    CHECK_MISSION_STAT(gRadioStatsPassedCasino10, 0x149, 2)
    CHECK_MISSION_STAT(gRadioStatsPassedCat1, 0x13e, 3)
    CHECK_MISSION_STAT(gRadioStatsPassedDesert1, 0x140, 4)
    CHECK_MISSION_STAT(gRadioStatsPassedDesert3, 0x14a, 5)
    CHECK_MISSION_STAT(gRadioStatsPassedDesert5, 0x14b, 6)
    CHECK_MISSION_STAT(gRadioStatsPassedDesert8, 0x14c, 7)
    CHECK_MISSION_STAT(gRadioStatsPassedDesert10, 0x14d, 8)
    CHECK_MISSION_STAT(gRadioStatsPassedFarlie3, 0x137, 9)
    CHECK_MISSION_STAT(gRadioStatsPassedLAFin2, 0x143, 10)
    CHECK_MISSION_STAT(gRadioStatsPassedMansion2, 0x134, 11)
    CHECK_MISSION_STAT(gRadioStatsPassedRyder2, 0x136, 12)
    CHECK_MISSION_STAT(gRadioStatsPassedRiot1, 0x14f, 13)
    CHECK_MISSION_STAT(gRadioStatsPassedSCrash1, 0x150, 14)
    CHECK_MISSION_STAT(gRadioStatsPassedStrap4, 0x151, 15)
    CHECK_MISSION_STAT(gRadioStatsPassedSweet2, 0x12e, 16)
    CHECK_MISSION_STAT(gRadioStatsPassedTruth2, 0x152, 17)
    CHECK_MISSION_STAT(gRadioStatsPassedVCrash2, 0x153, 18)
    CHECK_MISSION_STAT(gRadioStatsStartedBadlands, 0x154, 19)
    CHECK_MISSION_STAT(gRadioStatsStartedCat2, 0x155, 20)
    CHECK_MISSION_STAT(gRadioStatsStartedCrash1, 0x156, 21)
}

// station 11's DJ / ident set: one per stat-gated group (stats 0x12e-0x146, 0xb5), then a random one
// of those not in its recent history; the retry bound is indexed by the count and the 0x4f32c0 test
// gets the set index itself (sic, both as the original)
// 0x4f4300
char CAERadioTrackManager::ChooseTalkRadioShow() {
    char list[0x1f];
    char n = 0;
    memset(list, -1, sizeof(list));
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
    int tries = 0;
    int cnt = n;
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
// 0x4f4970
int CAERadioTrackManager::ChooseIdentIndex(char station) {
    int st = station;
    int tries = 0;
    int trackId = -1;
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
    if (gRadioMusicTrackHistory[station][0] == id)
        return;
    for (int i = 0x13; i > 0; i--)
        gRadioMusicTrackHistory[station][i] = gRadioMusicTrackHistory[station][i - 1];
    gRadioMusicTrackHistory[station][0] = id;
    m_TracksInARow[station]++;
}

// 0x4f4d60 target: ?AddIdentIndexToHistory@CAERadioTrackManager@@QAEXDH@Z
__declspec(noinline) void CAERadioTrackManager::AddIdentIndexToHistory(char station, int track) {
    if (gRadioIdentTrackHistory[station][0] == track)
        return;
    for (int i = 7; i > 0; i--)
        gRadioIdentTrackHistory[station][i] = gRadioIdentTrackHistory[station][i - 1];
    gRadioIdentTrackHistory[station][0] = track;
}

// 0x4f4df0 target: ?AddAdvertIndexToHistory@CAERadioTrackManager@@QAEXDH@Z
__declspec(noinline) void CAERadioTrackManager::AddAdvertIndexToHistory(char station, int track) {
    if (gRadioAdvertTrackHistory[station][0] == track)
        return;
    for (int i = 0x27; i > 0; i--)
        gRadioAdvertTrackHistory[station][i] = gRadioAdvertTrackHistory[station][i - 1];
    gRadioAdvertTrackHistory[station][0] = track;
    m_TracksInARow[station] = 0;
}

// 0x4f4e40 target: ?AddDJBanterIndexToHistory@CAERadioTrackManager@@QAEXDH@Z
__declspec(noinline) void CAERadioTrackManager::AddDJBanterIndexToHistory(char station, int track) {
    if (gRadioDJBanterTrackHistory[station][0] == track)
        return;
    for (int i = 0xe; i > 0; i--)
        gRadioDJBanterTrackHistory[station][i] = gRadioDJBanterTrackHistory[station][i - 1];
    gRadioDJBanterTrackHistory[station][0] = track;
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
            saved->TimeInMs = gTimeMs;
            saved->GameClockDays = gClockDay;
            saved->GameClockHours = gClockHours;
            char e9 = m_ActiveSettings.StationID;
            if (m_RadioStates[e9].TimeInPauseModeInMs >= 0 && e9 != 0 && e9 != 0xd)
                m_ListenTimes[e9] += gTime2 - m_RadioStates[e9].TimeInPauseModeInMs;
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
    AudioEngine.ReportFrontendAudioEvent(0x23, 0.0f, 1.0f);
    if (m_ActiveSettings.StationID == -1)
        m_ActiveSettings.StationID = 0xd;
    vehicleSettings->RadioStation = m_ActiveSettings.StationID;
    vehicleSettings->BassSetting = m_ActiveSettings.BassSetting;
    if (m_Mode != RADIO_STOPPED || m_IsInitialised || m_StationsListed || m_StationsListDown) {
        m_SavedTimeMs = gTimeMs;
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
    if (m_Mode == RADIO_PLAYING)
        SetBassSetting(m_ActiveSettings.BassSetting, m_ActiveSettings.BassGain); // inlined in the original
}

// the stream channel's volume: full while playing; while paused only when +3 asks (+5 records the
// pause); a radio with no retune request pending and no front-end hold (0x513420) stops
// 0x4f54d0
char* CAERadioTrackManager::GetRadioStationName(char station) {
    char key[8];
    if (station > 0) {
        GetRadioStationNameKey(station, key);
        return gText.Get(key);
    }
    return 0;
}

// the station name while retuning (for 2.5 s after the radio starts), centred at the top
// 0x4f5510
void CAERadioTrackManager::DisplayRadioStationName() {
    if (gUserPause || gCodePause || gCamera.m_WideScreenOn)
        return;
    if (!FindPlayerVehicle(-1, false) || gReplayMode == 1)
        return;
    if (m_DisplayStationName && IsVehicleRadioActive()) {
        m_TimeToDisplayRadioName = gTimeMs + 2500;
        m_DisplayStationName = 0;
    }
    if (!(gTimeMs < m_TimeToDisplayRadioName))
        return;
    int st = m_RequestedSettings.StationID + m_StationsListed;
    if (!st)
        return;
    if (st <= 0)
        st += 13;
    else if (st >= 0xe)
        st -= 13;
    char* name = GetRadioStationName((char)st);
    FontSetFontStyle(2);
    FontSetJustify(0);
    FontSetBackground(0, 0);
    FontSetScale((float)(gScreenW / 640.0 * (double)0.4f), (float)(gScreenH / 448.0 * (double)0.6f));
    FontSetProportional(1);
    FontSetOrientation(0);
    FontSetRightJustifyWrap(0.0f);
    FontSetEdge(1);
    FontSetDropColor(CRGBA(0, 0, 0, 0xff));
    {
        unsigned int h; // CRGBA without a constructor call: GetRGBA fills it
        if (!m_StationsListed && !m_StationsListDown)
            FontSetColor(*gHudColours.GetRGBA((CRGBA*)&h, 6));
        else
            FontSetColor(*gHudColours.GetRGBA((CRGBA*)&h, 8));
    }
    PrintString((float)(gScreenW / 2), (float)(gScreenH / 448.0 * 33.0), name);
    FontRender();
}

// the radio volume: ducked (by the hardware's two volumes, in dB) while 0xbf0a12 or a nearby script
// sound plays, recovering at +0x84 per frame; -100 while 0x57a8e0, -16 while 0xbfc485
// 0x4f56e0
void CAERadioTrackManager::UpdateRadioVolumes() {
    float vol = -4.0f;
    if (!((gUserPause || gCodePause) && m_EnabledInPauseMode)) {
        if (IsSlowMotionActive())
            vol = -100.0f;
        else if (gCamera.m_WideScreenOn)
            vol = -16.0f;
        else if (AEAudioHardware.GetEffectsMasterScalingFactor() > 0.0f && AEAudioHardware.GetMusicMasterScalingFactor() > 0.0f) {
            bool duck = gPedSpeechPlaying != 0;
            for (int i = 0; !duck && i < 2; i++) {
                if (AudioEngine.IsMissionAudioSampleFinished(i) || AudioEngine.GetMissionAudioEvent(i) == 0xffff)
                    continue;
                void* e = AudioEngine.GetMissionAudioPosition(i);
                if (!e) {
                    duck = true;
                    break;
                }
                CVector p;
                GetPositionRelativeToCamera(&p, (CVector*)e);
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
        if (AudioEngine.IsAmbienceRadioActive())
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

// 0x4f5930
char CAERadioTrackManager::ChooseMusicTrackIndex(char station) {
    int tries = 0;
    if (station == 0xb)
        return ChooseTalkRadioShow();
    int st = station;
    for (;;) {
        char trackIndex = (char)RandomTrackIndex(0, gRadioMusicTrackCounts[st] - 1);
        bool recentlyPlayed = false;
        if (tries++ < gRadioMusicTrackCounts[st]) {
            for (char k = 0;; k++) {
                // ternary recomputing the count (not an if-clamp) gives the original's registers
                int lim = gRadioMusicTrackCounts[st] - 2 > 0x14 ? 0x14 : gRadioMusicTrackCounts[st] - 2;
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

// the news story, the station's mission / weather / time-of-day specials, else a random advert
// 0x4f59f0
int CAERadioTrackManager::ChooseDJBanterIndex(char station) {
    int r = -1;
    switch (gRadioSpecialDJBanterPending) {
        case 0:
            r = gRadioInitialNewsTracks[station][0];
            break;
        case 1:
            if (gRadioSpecialDJBanterIndex == 0 || (gRadioSpecialDJBanterIndex == 1 && gRadioCityNewsTracks[station][0] != gRadioCityNewsTracks[station][1]))
                r = gRadioCityNewsTracks[station][gRadioSpecialDJBanterIndex];
            break;
        case 2:
            r = gRadioMissionNewsTracks[station][gRadioSpecialDJBanterIndex];
            break;
    }
    if (r == 0x782)
        r = -1;
    else if (r >= 0)
        for (int i = 0; i < 0xf; i++)
            if (r == gRadioDJBanterTrackHistory[station][i]) {
                r = -1;
                break;
            }
    if (r != -1)
        return r;
    if (station == 0)
        return ChooseDJBanterIndexFromList(0, IsPlayerInSpecialArea() ? gRadioNightBanterTrackRanges : gRadioDefaultBanterTrackRanges);
    unsigned char hour = gClockHours;
    if (!RandomBool(0.6f) || gCurrArea != 0)
        return r;
    int* t = 0;
    if (ForecastWeather(0x10, 3) || ForecastWeather(8, 3)) {
        if (RandomBool(0.5f))
            t = gRadioWeatherBanterTrackRanges1;
    } else if ((!ForecastWeather(0, 3) && !ForecastWeather(2, 3) && !ForecastWeather(0xd, 3) && !ForecastWeather(6, 3) && !ForecastWeather(0xb, 3) && !ForecastWeather(0x11, 3)) || hour < 8 || hour > 5) {
        if (ForecastWeather(9, 3) && RandomBool(0.5f))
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
    } else if ((unsigned char)(hour - 18) < 3) {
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

// Append an ident, advert, banter, intro/music/outro sequence, or user track to the settings queue.
// 0x4f5da0 target: ?QueueUpTracksForStation@CAERadioTrackManager@@QAE_NDPADDAAUtRadioSettings@@@Z
__declspec(noinline) bool CAERadioTrackManager::QueueUpTracksForStation(char station, char* trackCount, char trackType, tRadioSettings& settings) {
    switch (trackType) {
        case RADIO_TRACK_MUSIC: {
            if (station == 0xc) {
                settings.TrackQueue[*trackCount] = gUserTracks.SelectTrackIndex();
                settings.TrackTypes[*trackCount] = RADIO_TRACK_USER;
                settings.TrackIndices[*trackCount] = (char)settings.TrackQueue[*trackCount];
                ++*trackCount;
                return true;
            }
            settings.TrackIndices[*trackCount] = ChooseMusicTrackIndex(station);
            settings.TrackQueue[*trackCount] = gRadioMusicTracks[0][settings.TrackIndices[*trackCount] + station * 0x1f];
            settings.TrackTypes[*trackCount] = RADIO_TRACK_MUSIC;
            ++*trackCount;
            settings.TrackIndices[*trackCount] = settings.TrackIndices[*trackCount - 1];
            settings.TrackQueue[*trackCount] = RandomTrackIndex(gRadioOutroTrackRanges[settings.TrackIndices[*trackCount] + station * 0x1f][0], gRadioOutroTrackRanges[settings.TrackIndices[*trackCount] + station * 0x1f][1]);
            if (IsTrackRemoved(settings.TrackQueue[*trackCount])) {
                for (int t = 0;;) {
                    if (t++ > 10) {
                        settings.TrackQueue[*trackCount] = -1;
                        break;
                    }
                    settings.TrackQueue[*trackCount] = RandomTrackIndex(gRadioOutroTrackRanges[settings.TrackIndices[*trackCount] + station * 0x1f][0], gRadioOutroTrackRanges[settings.TrackIndices[*trackCount] + station * 0x1f][1]);
                    if (!IsTrackRemoved(settings.TrackQueue[*trackCount]))
                        break;
                }
            }
            settings.TrackTypes[*trackCount] = RADIO_TRACK_OUTRO;
            ++*trackCount;
            return true;
        }
        case RADIO_TRACK_INTRO: {
            if (station == 0xc)
                return false;
            settings.TrackIndices[*trackCount] = ChooseMusicTrackIndex(station);
            int base = station * 0x1f;
            settings.TrackQueue[*trackCount] = RandomTrackIndex(gRadioIntroTrackRanges[settings.TrackIndices[*trackCount] + base][0], gRadioIntroTrackRanges[settings.TrackIndices[*trackCount] + base][1]);
            settings.TrackTypes[*trackCount] = RADIO_TRACK_INTRO;
            ++*trackCount;
            settings.TrackIndices[*trackCount] = settings.TrackIndices[*trackCount - 1];
            settings.TrackQueue[*trackCount] = gRadioMusicTracks[0][settings.TrackIndices[*trackCount] + base];
            settings.TrackTypes[*trackCount] = RADIO_TRACK_MUSIC;
            ++*trackCount;
            settings.TrackIndices[*trackCount] = settings.TrackIndices[*trackCount - 1];
            settings.TrackQueue[*trackCount] = RandomTrackIndex(gRadioOutroTrackRanges[settings.TrackIndices[*trackCount] + base][0], gRadioOutroTrackRanges[settings.TrackIndices[*trackCount] + base][1]);
            settings.TrackTypes[*trackCount] = RADIO_TRACK_OUTRO;
            ++*trackCount;
            return true;
        }
        case RADIO_TRACK_OUTRO: {
            if (station == 0xc)
                return false;
            settings.TrackIndices[*trackCount] = ChooseMusicTrackIndex(station);
            int base = station * 0x1f;
            settings.TrackQueue[*trackCount] = RandomTrackIndex(gRadioOutroTrackRanges[settings.TrackIndices[*trackCount] + base][0], gRadioOutroTrackRanges[settings.TrackIndices[*trackCount] + base][1]);
            settings.TrackTypes[*trackCount] = RADIO_TRACK_OUTRO;
            ++*trackCount;
            return true;
        }
        case RADIO_TRACK_IDENT:
            if (station == 0xc)
                return false;
            settings.TrackQueue[*trackCount] = ChooseIdentIndex(station);
            if (settings.TrackQueue[*trackCount] == -1)
                return false;
            settings.TrackTypes[*trackCount] = RADIO_TRACK_IDENT;
            ++*trackCount;
            return true;
        case RADIO_TRACK_ADVERT:
            settings.TrackQueue[*trackCount] = ChooseAdvertIndex(station);
            settings.TrackTypes[*trackCount] = RADIO_TRACK_ADVERT;
            ++*trackCount;
            return true;
        case RADIO_TRACK_DJ_BANTER:
            if (station == 0xc)
                return false;
            settings.TrackQueue[*trackCount] = ChooseDJBanterIndex(station);
            if (settings.TrackQueue[*trackCount] == -1)
                return false;
            settings.TrackTypes[*trackCount] = RADIO_TRACK_DJ_BANTER;
            ++*trackCount;
            return true;
    }
    return true;
}

// the queue advances when the hardware starts the second track: the next tracks are picked (music,
// then DJ / advert / ident by the station's rules); user-track mode changes restart the queue
// 0x4f60e0
void CAERadioTrackManager::CheckForTrackConcatenation() {
    char n = 1;
    if (m_ActiveSettings.StationID == 0xc) {
        char mode = (char)m_UserTrackPlayMode;
        if (mode != gUserTracks.GetPlayMode()) {
            if ((mode == 2 || gUserTracks.GetPlayMode() == 2) && m_ActiveSettings.PlayTime != -4) {
                gUserTracks.SetCurrentTrackIndex(m_ActiveSettings.TrackQueue[0]);
                m_ActiveSettings.TrackQueue[n] = gUserTracks.SelectTrackIndex();
                m_ActiveSettings.TrackTypes[n] = RADIO_TRACK_USER;
                m_ActiveSettings.TrackIndices[n] = (char)m_ActiveSettings.TrackQueue[n];
                n = 2;
                AEAudioHardware.PlayTrack(m_ActiveSettings.TrackQueue[0], m_ActiveSettings.TrackQueue[1], 0, m_ActiveSettings.TrackFlags, m_ActiveSettings.TrackTypes[0] == RADIO_TRACK_USER, m_ActiveSettings.TrackTypes[1] == RADIO_TRACK_USER);
            }
            m_UserTrackPlayMode = gUserTracks.GetPlayMode();
        }
    }
    int next = m_ActiveSettings.TrackQueue[1];
    if (AEAudioHardware.GetActiveTrackID() != next || next < 0)
        return;
    m_ActiveSettings.PrevTrackID = m_ActiveSettings.TrackQueue[0];
    m_ActiveSettings.PrevTrackType = m_ActiveSettings.TrackTypes[0];
    m_ActiveSettings.PrevTrackIdx = m_ActiveSettings.TrackIndices[0];
    for (int i = 0; i < 4; i++) {
        m_ActiveSettings.TrackQueue[i] = m_ActiveSettings.TrackQueue[i + 1];
        m_ActiveSettings.TrackTypes[i] = m_ActiveSettings.TrackTypes[i + 1];
        m_ActiveSettings.TrackIndices[i] = m_ActiveSettings.TrackIndices[i + 1];
    }
    m_ActiveSettings.TrackQueue[4] = -1;
    m_ActiveSettings.TrackTypes[4] = RADIO_TRACK_NONE;
    m_ActiveSettings.TrackIndices[4] = (char)0xff;
    tRadioSettings& settings = m_ActiveSettings;
    if (m_ActiveSettings.TrackQueue[1] == -1) {
        char st = m_ActiveSettings.StationID;
        if (st == 0xc) {
            if (!gMenu.m_PrefsPlayMode && RandomBool(0.33f)) {
                settings.TrackQueue[n] = ChooseAdvertIndex(0xc);
                settings.TrackTypes[n] = RADIO_TRACK_ADVERT;
                n++;
            }
            settings.TrackQueue[n] = gUserTracks.SelectTrackIndex();
            settings.TrackTypes[n] = RADIO_TRACK_USER;
            settings.TrackIndices[n] = (char)settings.TrackQueue[n];
            char m = n + 1;
            settings.TrackQueue[m] = gUserTracks.SelectTrackIndex();
            settings.TrackTypes[m] = RADIO_TRACK_USER;
            settings.TrackIndices[m] = (char)settings.TrackQueue[m];
        } else {
            char k = m_ActiveSettings.TrackTypes[0];
            if (k == 3 || k == 4 || k == 5) {
                if (st == 0) {
                    QueueUpTracksForStation(0, &n, 2, settings);
                } else {
                    if (m_TracksInARow[st] < 2 && RandomBool(0.5f)) {
                        if (RandomBool(0.5f))
                            QueueUpTracksForStation(m_ActiveSettings.StationID, &n, RADIO_TRACK_IDENT, settings);
                        QueueUpTracksForStation(m_ActiveSettings.StationID, &n, 3, settings);
                    } else {
                        if (RandomBool(0.5f))
                            QueueUpTracksForStation(m_ActiveSettings.StationID, &n, RADIO_TRACK_IDENT, settings);
                        if (QueueUpTracksForStation(m_ActiveSettings.StationID, &n, RADIO_TRACK_DJ_BANTER, settings))
                            goto queued;
                        QueueUpTracksForStation(m_ActiveSettings.StationID, &n, 1, settings);
                    }
                }
            } else
                QueueUpTracksForStation(m_ActiveSettings.StationID, &n, 3, settings);
        }
    }
queued:
    AEAudioHardware.PlayTrack(m_ActiveSettings.TrackQueue[0], m_ActiveSettings.TrackQueue[1], 0, m_ActiveSettings.TrackFlags, m_ActiveSettings.TrackTypes[0] == RADIO_TRACK_USER, m_ActiveSettings.TrackTypes[1] == RADIO_TRACK_USER);
}

// 0x4f5cc0
void CAERadioTrackManager::CheckForPause() {
    float v;
    if (!gUserPause && !gCodePause) {
        tVehicleAudioSettings* vehicleSettings = StaticGetPlayerVehicleAudioSettingsForRadio();
        if ((!vehicleSettings || (vehicleSettings->RadioType != 0 && vehicleSettings->RadioType != 3 && vehicleSettings->RadioType != 2)) && !AudioEngine.IsAmbienceRadioActive()) {
            StopRadio(0, 0);
            AudioEngine.ReportFrontendAudioEvent(0x23, 0.0f, 1.0f);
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
void CAERadioTrackManager::StartTrackPlayback() {
    AEAudioHardware.SetChannelFlags((unsigned short)m_HwClientHandle, 0, 55);
    AEAudioHardware.StartTrackPlayback();
    UpdateRadioVolumes();
}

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
    int elapsed = gTimeMs - saved->TimeInMs;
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
                    gUserTracks.SetCurrentTrackIndex(list[0]);
                    list[1] = gUserTracks.SelectTrackIndex();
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
                gUserTracks.SetCurrentTrackIndex(m_RadioStates[12].TrackQueue[0]);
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
    if (elapsed <= cum + 155000) {
        QueueUpTracksForStation(station, &n, RADIO_TRACK_MUSIC, settings);
        m_RequestedSettings.PlayTime = elapsed - cum - 5000;
        return true;
    }
    if (cum + 160000 < elapsed)
        return false;
    if (station == 0xc) {
        if (m_RadioStates[12].TrackQueue[0] != -1 && m_RadioStates[12].TrackTypes[0] == 7)
            gUserTracks.SetCurrentTrackIndex(m_RadioStates[12].TrackQueue[0]);
        QueueUpTracksForStation(0xc, &n, RADIO_TRACK_MUSIC, settings);
        if (gMenu.m_PrefsPlayMode || !RandomBool(0.33f))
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
    m_RequestedSettings.PlayTime = elapsed - cum - 155000;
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
            if (!gMenu.m_PrefsPlayMode && RandomBool(0.33f))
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
            m_RadioStates[station].TimeInPauseModeInMs = gTime2;
            return;
        }
    }
    if (station != 0xd && AudioEngine.IsAmbienceTrackActive()) {
        if (!gUserPause && !gCodePause && AudioEngine.DoesAmbienceTrackOverrideRadio()) {
            AudioEngine.ReportFrontendAudioEvent(0x23, 0.0f, 1.0f);
            return;
        }
        AudioEngine.StopAmbienceTrack(0);
    }
    m_RequestedSettings.StationID = station;
    m_RequestedSettings.BassSetting = bassSetting;
    m_RequestedSettings.BassGain = bassGain;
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
    // the saved station is read from the member each time: a local here moves the load above the m_RadioAutoSelect test
    if (m_RadioAutoSelect && m_SavedRadioStationId >= 0 && m_SavedRadioStationId != vehicleSettings->RadioStation && m_SavedRadioStationId != 0xd && m_SavedRadioStationId != 0 &&
        gTimeMs <= m_SavedTimeMs + 60000 && (char)m_SavedGameClockHours >= 0 && (char)m_SavedGameClockDays >= 0) {
        int days = gClockDay - (char)m_SavedGameClockDays;
        if (days < 0) {
            char m = gClockMonth - 1;
            if (m < 0)
                m += 12;
            days += gDaysInMonth[m];
        }
        if (days * 24 - (char)m_SavedGameClockHours + gClockHours <= 5) {
            AudioEngine.ReportFrontendAudioEvent(0x22, 0.0f, 1.0f);
            StartRadio((char)m_SavedRadioStationId, vehicleSettings->BassSetting, vehicleSettings->BassFactor, 0);
            return;
        }
    }
    StartRadio(vehicleSettings->RadioStation, vehicleSettings->BassSetting, vehicleSettings->BassFactor, 0);
}

// plays the station track at `kind` (0..2 by AddIdentIndexToHistory/4df0/4e40, 3..5 / 7 by AddMusicTrackIndexToHistory)
__forceinline static void RecordPlayedTrack(CAERadioTrackManager* r, char kind, int track, char extra) {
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
            if (StaticGetPlayerVehicleAudioSettingsForRadio()->RadioType != 0)
                return;
            if (m_RadioStationScriptRequest >= 0) {
                m_StationsListDown = m_StationsListed;
                m_StationsListed = m_RadioStationScriptRequest - m_RequestedSettings.StationID;
                m_RadioStationScriptRequest = -1;
                m_TimeRadioStationRetuned = gTimeMs;
            } else if (CPad::GetPad(0)->NextStationJustUp()) {
                m_StationsListDown = m_StationsListed;
                m_StationsListed += 1;
                m_TimeRadioStationRetuned = gTimeMs;
            } else if (CPad::GetPad(0)->LastStationJustUp()) {
                m_StationsListDown = m_StationsListed;
                m_StationsListed -= 1;
                m_TimeRadioStationRetuned = gTimeMs;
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
        s += 13;
    else if (s > 0xd)
        s -= 13;
    if (s == 0xd || (s == 0xc && gUserTracks.m_nTracks < 2)) {
        StopRadio(0, 0);
        AudioEngine.ReportFrontendAudioEvent(0x26, 0.0f, 1.0f);
        AudioEngine.ReportFrontendAudioEvent(0x23, 0.0f, 1.0f);
        StartRadio(s, m_ActiveSettings.BassSetting, m_ActiveSettings.BassGain, 0);
        m_StationsListDown = 0;
        m_StationsListed = 0;
        return;
    }
    if (m_ActiveSettings.StationID == 0xd) {
        AudioEngine.ReportFrontendAudioEvent(0x25, 0.0f, 1.0f);
        m_ActiveSettings.StationID = -1;
    } else {
        StopRadio(0, 0);
    }
    AudioEngine.ReportFrontendAudioEvent(0x22, 0.0f, 1.0f);
    unsigned wait = gCamera.m_fCameraAverageSpeed > 0.9f ? 4000 : 2000;
    if (m_TimeRadioStationRetuned + 1500 < gTimeMs && m_PlayBeginTime + wait < gTimeMs) {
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
        AudioEngine.ReportFrontendAudioEvent(0x26, 0.0f, 1.0f);
        AudioEngine.ReportFrontendAudioEvent(0x23, 0.0f, 1.0f);
        StartRadio(0xd, m_ActiveSettings.BassSetting, m_ActiveSettings.BassGain, 0);
        m_RadioStationMenuRequest = -1;
        return;
    }
    if (m_RadioStationMenuRequest < 0)
        return;
    if (m_ActiveSettings.StationID == 0xd) {
        AudioEngine.ReportFrontendAudioEvent(0x25, 0.0f, 1.0f);
        m_ActiveSettings.StationID = -1;
    } else {
        AudioEngine.StopRadio(0, 1);
    }
    AudioEngine.ReportFrontendAudioEvent(0x22, 0.0f, 1.0f);
    if ((unsigned)(int&)gTime2 > m_RetuneStartedTime + 700) {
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
    int prevPlayTime = m_ActiveSettings.PlayTime;
    m_ActiveSettings.PlayTime = streamState;
    AERadioTrackManager.m_PreviousStreamState = prevPlayTime;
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
            }
        } else {
            if (AudioEngine.IsAmbienceTrackActive())
                goto service;
            memcpy(&m_ActiveSettings, &m_RequestedSettings, sizeof(m_ActiveSettings));
            m_Mode = RADIO_STARTING;
            if (IsVehicleRadioActive())
                m_DisplayStationName = 1;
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
                AudioEngine.ReportFrontendAudioEvent(0x23, 0.0f, 1.0f);
                StartTrackPlayback();
                m_PlayBeginTime = gTimeMs;
                m_RadioStates[m_ActiveSettings.StationID].TimeInPauseModeInMs = gTime2;
                m_Mode = RADIO_PLAYING;
                return;
            }
            if (m_ActiveSettings.PlayTime == -8 &&
                (m_ActiveSettings.CurrTrackID == m_ActiveSettings.TrackQueue[1] || (m_ActiveSettings.CurrTrackID == m_ActiveSettings.TrackQueue[0] && m_ActiveSettings.TrackQueue[1] == -1))) {
                m_ActiveSettings.TrackQueue[0] = ChooseAdvertIndex(0xc);
                m_ActiveSettings.TrackTypes[0] = RADIO_TRACK_ADVERT;
                m_ActiveSettings.TrackQueue[1] = gUserTracks.SelectTrackIndex();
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
                    m_ActiveSettings.TrackQueue[1] = gUserTracks.SelectTrackIndex();
                    m_ActiveSettings.TrackTypes[1] = RADIO_TRACK_USER;
                    m_ActiveSettings.TrackIndices[1] = (char)m_ActiveSettings.TrackQueue[1];
                } else {
                    m_ActiveSettings.TrackQueue[0] = gUserTracks.SelectTrackIndex();
                    m_ActiveSettings.TrackTypes[0] = RADIO_TRACK_USER;
                    m_ActiveSettings.TrackIndices[0] = (char)m_ActiveSettings.TrackQueue[0];
                    m_ActiveSettings.TrackQueue[1] = gUserTracks.SelectTrackIndex();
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
            if (m_ActiveSettings.StationID == 0xc && (m_ActiveSettings.TrackTypes[0] == RADIO_TRACK_USER || !gUserTracks.GetPlayMode())) {
                if (CPad::GetPad(0)->RadioTrackSkipJustDown()) {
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
            AudioEngine.ReportFrontendAudioEvent(0x23, 0.0f, 1.0f);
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


// The radio manager owns the empty atexit destructor.
// 0x89a170 target: ??__EAERadioTrackManager@@YAXXZ
// 0x89d5a0 target: ??__FAERadioTrackManager@@YAXXZ

#include "AERadioTrackManagerData.inc"
