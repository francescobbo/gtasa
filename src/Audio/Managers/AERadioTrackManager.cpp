#include "AEAudioEntity.h"
#include "AERadioTrackManager.h"
#include "AEAudioHardware.h"
#include "AESound.h"
#include "AESoundManager.h"
#include "AudioEngine.h"
#include "VecMag.h"
#include "Text.h"
#include "AEUserTracks.h"
#include "Pad.h"
#include <math.h>
#include "Vector.h"
class CAEAudioHardware;
extern CAEAudioHardware g_bd6f60; // 0xbd6f60

// 0x93b9e0 (layout from this function only).

// 0x4f3260
int CAERadioTrackManager::Func_4f3260() {
    if (m_ListenTimeWords[11] && !field_5e) {
        return 1;
    }
    return 0;
}

struct CRadioTime_4f3 { int w[14]; };      // what 0x56f620 returns (0x38 bytes, copied to +0x18)
CRadioTime_4f3* GetFullFavoriteRadioStationList();         // 0x56f620
int RandomTrackIndex(int lo, int hi);       // 0x4e4240 random in [lo, hi]
extern int g_bf2138[14][5];             // 0xbf2138 per-station history tables (placeholders)
extern int g_bf1f78[14][8];             // 0xbf1f78
extern int g_bf16b8[14][0x28];          // 0xbf16b8
extern int g_bf1370[14][0xf];           // 0xbf1370
extern char g_bf226b; // 0xbf226b
extern char g_bf226a; // 0xbf226a
extern char g_bf2269; // 0xbf2269
extern char g_bf2252; // 0xbf2252
extern char g_bf2251; // 0xbf2251
extern char g_bf2250; // 0xbf2250
extern char gArr_bf2253[0x16];             // 0xbf2253 .. 0xbf2268
// resets the radio: the time snapshot, the 14 stations' track histories and state (0x2c each at
// +0x10c), a random current station (1..13 at +0xad), the 5 queued tracks
// tracks that never play (cut content ranges)
// Steam-only (the 1.0 exe has nothing between CPad::IsRadioTrackSkipPressed 0x4e7f20 and
// CAERadioTrackManager::Reset 0x4e7f80, its neighbours here): true for the music tracks removed from later
// releases. Each range starts at a song in gta-reversed's 1.0 gRadioMusicTracks (294 = Playback FM's 10th,
// 513 / 527 = K-DST's 1st / 3rd, ...); the 14 ranges cover 17 songs. Name from that behaviour.
// 0x4f32c0 target: ?IsTrackRemoved@@YA_NH@Z
__declspec(noinline) bool IsTrackRemoved(int t) {
    return (t >= 0x126 && t <= 300) || (t >= 0x201 && t <= 0x207) || (t >= 0x20f && t <= 0x215)
        || (t >= 0x350 && t <= 0x356) || (t >= 0x373 && t <= 0x379) || (t >= 0x3a4 && t <= 0x3aa)
        || (t >= 0x45e && t <= 0x464) || (t >= 0x480 && t <= 0x485) || (t >= 0x515 && t <= 0x522)
        || (t >= 0x614 && t <= 0x621) || (t >= 0x6aa && t <= 0x6b0) || (t >= 0x6cd && t <= 0x6d3)
        || (t >= 0x6da && t <= 0x6e7) || (t >= 0x6f6 && t <= 0x6fa) || (unsigned)(t - 0x711) <= 4;
}


// 0x4f33b0
void CAERadioTrackManager::Reset() {
    char* d = (char*)this;
    *(short*)d = 0;
    *(CRadioTime_4f3*)(d + 0x18) = *GetFullFavoriteRadioStationList();
    for (int i = 0; i < 14; i++) {
        for (int k = 0; k < 5; k++) g_bf2138[i][k] = -1;
        for (int k = 0; k < 8; k++) g_bf1f78[i][k] = -1;
        for (int k = 0; k < 0x28; k++) g_bf16b8[i][k] = -1;
        for (int k = 0; k < 0xf; k++) g_bf1370[i][k] = -1;
        char* s = d + 0x110 + i * 0x2c;
        *(int*)(s - 4) = -1;
        *(int*)s = -1;
        *(int*)(s + 4) = -1;
        *(short*)(s + 0x17) = -1;
        for (int j = 0; j < 3; j++) {
            *(int*)(s - 0x10 + j * 4) = 0;
            *(int*)(s + 8 + j * 4) = -1;
            s[0x14 + j] = 6;
        }
        d[8 + i] = 0;
    }
    d[0xad] = (char)RandomTrackIndex(1, 0xd);
    d[0xae] = 0;
    d[0xac] = 2;
    for (int i = 0; i < 5; i++) {
        d[0xbb + i] = -1;
        *(int*)(d + 0x88 + i * 4) = -1;
        d[0xb4 + i] = 6;
    }
    *(short*)(d + 0xb9) = 0x606;
    *(short*)(d + 0xc0) = -1;
    *(short*)(d + 0x16) = -1;
    d[7] = 1;
    d[4] = 1;
    *(int*)(d + 0x9c) = -1;
    *(int*)(d + 0xa0) = -1;
    *(int*)(d + 0xa4) = 0;
    *(int*)(d + 0xa8) = 0;
    *(int*)(d + 0x6c) = 0;
    *(int*)(d + 0x70) = 0;
    *(int*)(d + 0x50) = 0;
    *(int*)(d + 0x54) = 0;
    *(int*)(d + 0x58) = 0;
    *(int*)(d + 0x60) = 0;
    *(int*)(d + 0x5c) = 0;
    *(short*)(d + 2) = 0;
    for (int i = 0; i < 0xf; i++)
        *(int*)(d + 0xc4 + i * 4) = *(int*)(d + 0x88 + i * 4);
    *(int*)(d + 0x74) = -1;
    *(int*)(d + 0x78) = -1;
    *(int*)(d + 0x7c) = -1;
    g_bf226b = 3;
    g_bf226a = -1;
    *(short*)(d + 5) = 0;
    *(int*)(d + 0x80) = 0;
    *(int*)(d + 0x84) = 0;
    g_bf2269 = 0;
    g_bf2252 = -1;
    g_bf2251 = -1;
    g_bf2250 = -1;
    for (int i = 0x15; i >= 0; i--)
        gArr_bf2253[i] = 0;
}

extern char gUserPause; // 0xc0fd3a
extern char gCodePause; // 0xc0fd39
extern int gTime2;                         // 0xc0fd78
extern unsigned short g_bfaf4e; // 0xbfaf4e
// the same reset as the end of 0x4f33b0
// 0x4f36d0
void ResetStatistics() {
    g_bf2269 = 0;
    g_bf2252 = -1;
    g_bf2251 = -1;
    g_bf2250 = -1;
    for (int i = 0x15; i >= 0; i--)
        gArr_bf2253[i] = 0;
}

// 0x4f3760
void CAERadioTrackManager::RetuneRadio(char station) {
    char* d = (char*)this;
    if (station == 12 && g_bfaf4e <= 1)
        station = 13;
    if (!gUserPause && !gCodePause) {
        *(int*)(d + 0x7c) = station;
        return;
    }
    *(int*)(d + 0x78) = station;
    *(int*)(d + 0x5c) = gTime2;
}

// 0x4f37b0
void CAERadioTrackManager::SetRadioAutoRetuneOnOff(char a0) { m_RadioAutoSelect = a0; }

// 0x4f37c0
void CAERadioTrackManager::SetBassSetting(char a0, float a1) {
    m_RequestedSettings.BassGain = a1;
    m_ActiveSettings.BassGain = a1;
    m_RequestedSettings.BassSetting = a0;
    m_ActiveSettings.BassSetting = a0;
    if (m_BassEnhance) {
        g_bd6f60.SetBassSetting(a0, a1);
        return;
    }
    g_bd6f60.SetBassSetting(0, a1);
}

// 0x4f3810
void CAERadioTrackManager::InitialiseRadioStationID(char a0) { m_RequestedSettings.StationID = a0; m_ActiveSettings.StationID = a0; }

// 0x4f3830
bool CAERadioTrackManager::IsRadioOn() {
    if (m_Mode == 7 && !m_IsInitialised && !m_StationsListed && !m_StationsListDown) {
        return false;
    }
    return true;
}

// 0x4f3850
char CAERadioTrackManager::HasRadioRetuneJustStarted() { return m_RetuneJustStarted; }

#include <stdio.h>
#include <string.h>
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
    char s = *((char*)this + 0xe9);
    return s == -1 ? 13 : s;
}

int StaticGetPlayerVehicleAudioSettingsForRadio(); // 0x5008c0 the current user-track / cutscene request (char* really)
float GetStatValue(int stat); // 0x56f540
extern unsigned char gClockHours; // 0xbfd4c7
extern unsigned char gClockDay; // 0xbfd4c8
extern unsigned char gClockMonth; // 0xbfd4c9
extern unsigned char gDaysInMonth_93f66c[12]; // 0x93f66c
// the radio news: a story (0x93b9e0's +0x... byte at 0xbf226a) becomes due when its stat counter rises
// (0xb5: mode 1 for 24 h, the others mode 2 for 168 h); mode 3 once the time has passed
// 0x4f38f0
void CAERadioTrackManager::Func_4f38f0() {
    if (g_bf226b != 3) {
        int days = gClockDay - g_bf2252;
        if (days < 0) {
            char m = gClockMonth - 1;
            if (m < 0)
                m += 12;
            days += gDaysInMonth_93f66c[m];
        }
        if (days * 24 - g_bf2251 + gClockHours >= (int)(unsigned char)g_bf2250)
            g_bf226b = 3;
    }
    if ((float)g_bf2269 < GetStatValue(0xb5)) {
        g_bf2269 = (char)(int)GetStatValue(0xb5);
        if (g_bf2269 == 1 || g_bf2269 == 2) {
            g_bf226a = g_bf2269 - 1;
            g_bf2252 = gClockDay;
            g_bf2251 = gClockHours;
            g_bf2250 = 0x18;
            g_bf226b = 1;
        }
    }
    // stat -> story (the story's counter byte is gArr_bf2253[0x15 - story])
    static const short stats[22] = {0x147, 0x148, 0x149, 0x13e, 0x140, 0x14a, 0x14b, 0x14c, 0x14d, 0x137, 0x143,
                                    0x134, 0x136, 0x14f, 0x150, 0x151, 0x12e, 0x152, 0x153, 0x154, 0x155, 0x156};
    for (int k = 0; k < 22; k++) {
        char& c = gArr_bf2253[0x15 - k];
        if ((float)c < GetStatValue(stats[k])) {
            c = (char)(int)GetStatValue(stats[k]);
            if (c == 1) {
                g_bf2252 = gClockDay;
                g_bf2251 = gClockHours;
                g_bf2250 = (char)0xa8;
                g_bf226b = 2;
                g_bf226a = (char)k;
            }
        }
    }
}

extern int gIdentCounts_9392e0[];          // 0x9392e0 per station
// station 11's DJ / ident set: one per stat-gated group (stats 0x12e-0x146, 0xb5), then a random one
// of those not in its recent history; the retry bound is indexed by the count and the 0x4f32c0 test
// gets the set index itself (sic, both as the original)
// 0x4f4300
char CAERadioTrackManager::Func_4f4300() {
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
    char pick;
    bool dup;
    do {
        pick = list[RandomTrackIndex(0, cnt - 1)];
        dup = false;
        if (tries++ < gIdentCounts_9392e0[cnt])
            for (char k = 0; k < cnt - 1; k++)
                if (pick == ((char*)g_bf2138[0xb])[k]) {
                    dup = true;
                    break;
                }
    } while (IsTrackRemoved(pick) || dup);
    return pick;
}

extern int g_938e58; // 0x938e58 the music track id range
extern int g_938e5c; // 0x938e5c
extern int gArr_93b0a0[][0x17];    // 0x93b0a0 per station: 23 excluded ids
// a random music track for `station`: not one of its excluded ids nor (in the first 40 tries) of
// its last 40, and not in the id ranges below (the DJ / advert blocks)
// 0x4f4a60
int CAERadioTrackManager::ChooseAdvertIndex(int station) {
    char st = (char)station;
    int tries = 0;
    for (;;) {
        int id = RandomTrackIndex(g_938e58, g_938e5c);
        bool found = false;
        int i;
        for (i = 0; i < 0x17; i++)
            if (id == gArr_93b0a0[st][i]) {
                found = true;
                break;
            }
        if (!found && tries++ < 0x28) {
            for (i = 0; i < 0x28; i++)
                if (id == g_bf16b8[st][i]) {
                    found = true;
                    break;
                }
        }
        if ((id < 0x126 || id > 300) && (id < 0x201 || id > 0x207) && (id < 0x20f || id > 0x215) &&
            (id < 0x350 || id > 0x356) && (id < 0x373 || id > 0x379) && (id < 0x3a4 || id > 0x3aa) &&
            (id < 0x45e || id > 0x464) && (id < 0x480 || id > 0x485) && (id < 0x515 || id > 0x522) &&
            (id < 0x614 || id > 0x621) && (id < 0x6aa || id > 0x6b0) && (id < 0x6cd || id > 0x6d3) &&
            (id < 0x6da || id > 0x6e7) && (id < 0x6f6 || id > 0x6fa) && (unsigned)(id - 0x711) > 4 && !found)
            return id;
    }
}

// the per-station history of played tracks: kind 3..5 / 7 (DJ / advert ids, bytes, 20 kept), 0 (8
// kept), 1 (40 kept), 2 (15 kept); a new entry is pushed at the front unless it repeats the last
extern int gMusicRanges_939280[][2];        // 0x939280 (lo, hi) music tracks per station; lo 0x782: none
// 0x4f4970
int CAERadioTrackManager::Func_4f4970(char station) {
    int st = station;
    int r = -1;
    int tries = 0;
    if (gMusicRanges_939280[st][0] == 0x782)
        return r;
    bool dup;
    do {
        r = RandomTrackIndex(gMusicRanges_939280[st][0], gMusicRanges_939280[st][1]);
        if (station == 6 && r == 0x44c && GetStatValue(0x152) == 0.0f)
            continue; // re-picked without counting (as the original)
        int n = tries++;
        dup = false;
        int span = gMusicRanges_939280[st][1] - gMusicRanges_939280[st][0];
        if (n < span) {
            int lim = span - 1 < 9 ? span - 1 : 8;
            for (int k = 0; k < lim; k++)
                if (r == g_bf1f78[st][k]) {
                    dup = true;
                    break;
                }
        }
        if (!IsTrackRemoved(r) && !dup)
            break;
    } while (true);
    return r;
}

extern int gSpecialRanges_938f80[][2];       // 0x938f80 (lo, hi) per station
// 0x4f4c00
int CAERadioTrackManager::ChooseDJBanterIndexFromList(char station, int* table) {
    int st = station;
    int lo = table[st * 2];
    int r = -1;
    int seen = 0;
    char bad = 0;
    if (lo == 0x782)
        return -1;
    int count = table[st * 2 + 1] - lo + 1;
    int start = RandomTrackIndex(0, table[st * 2 + 1] - lo);
    for (int i = 0; i < count; i++, seen++) {
        bad = 0;
        r = (i + start) % count + table[st * 2];
        if (seen < 0xf) {
            int span = gSpecialRanges_938f80[st][1] - gSpecialRanges_938f80[st][0] - 1;
            int lim = span < 0x10 ? span : 0xf;
            for (int k = 0; k < lim; k++)
                if (r == g_bf1370[st][k]) {
                    bad = 1;
                    break;
                }
        }
        if (IsTrackRemoved(r))
            bad = 1;
        else if (!bad)
            return r;
    }
    return bad ? -1 : r;
}

// 0x4f4d00 target: ?AddMusicTrackIndexToHistory@CAERadioTrackManager@@QAEXDD@Z
__declspec(noinline) void CAERadioTrackManager::AddMusicTrackIndexToHistory(char station, char id) {
    if (id < 0)
        return;
    char* h = (char*)g_bf2138[station];
    if (h[0] == id)
        return;
    for (int i = 0x13; i > 0; i--)
        h[i] = h[i - 1];
    h[0] = id;
    ((char*)this)[8 + station]++;
}

// 0x4f4d60 target: ?AddIdentIndexToHistory@CAERadioTrackManager@@QAEXDH@Z
__declspec(noinline) void CAERadioTrackManager::AddIdentIndexToHistory(char station, int track) {
    int* h = g_bf1f78[station];
    if (h[0] == track)
        return;
    for (int i = 7; i > 0; i--)
        h[i] = h[i - 1];
    h[0] = track;
}

// 0x4f4df0 target: ?AddAdvertIndexToHistory@CAERadioTrackManager@@QAEXDH@Z
__declspec(noinline) void CAERadioTrackManager::AddAdvertIndexToHistory(char station, int track) {
    int* h = g_bf16b8[station];
    if (h[0] == track)
        return;
    for (int i = 0x27; i > 0; i--)
        h[i] = h[i - 1];
    h[0] = track;
    ((char*)this)[8 + station] = 0;
}

// 0x4f4e40 target: ?AddDJBanterIndexToHistory@CAERadioTrackManager@@QAEXDH@Z
__declspec(noinline) void CAERadioTrackManager::AddDJBanterIndexToHistory(char station, int track) {
    int* h = g_bf1370[station];
    if (h[0] == track)
        return;
    for (int i = 0xe; i > 0; i--)
        h[i] = h[i - 1];
    h[0] = track;
    ((char*)this)[8 + station] = 0;
}

// is a retune request pending (its state +0x1b 0, 2 or 3)?
// 0x4f4ea0 target: ?IsVehicleRadioActive@@YA_NXZ
__declspec(noinline) bool IsVehicleRadioActive() {
    char* r = (char*)StaticGetPlayerVehicleAudioSettingsForRadio();
    if (r) {
        char st = r[0x1b];
        if (st == 0 || st == 3 || st == 2)
            return true;
    }
    return false;
}

extern CAudioEngine gAudio;        // 0x93c998
extern char g_abaa48;                       // 0xabaa48
extern unsigned char gClockHours; // 0xbfd4c7 hour?
extern unsigned char gClockDay; // 0xbfd4c8 day?
extern unsigned char gClockMonth; // 0xbfd4c9 month?
extern unsigned char gDaysInMonth_93f66c[12]; // 0x93f66c
extern unsigned gTimeInMs_4f6;             // 0xc0fd74
extern int gArr_93b020[];   // 0x93b020 (indexed by +0xf7, for station 11)
// the radio stops (state < 3): the station being left (+0xe9) remembers where its tracks were
// (positions +0x114.., kinds +0x124.., time / clock at +0x110 / +0x127), its play time (+0x18 + 4s)
// grows; with a retune request `req` the station is reported back (+0x1a, +6) and the last station
// (+0x74) recorded unless the radio was idle
// 0x4f4ec0
void CAERadioTrackManager::StopRadio(char* req, char force) {
    char* d = (char*)this;
    int st = *(int*)(d + 0x68);
    if (st == 0 || st == 1 || st == 2) {
        if (st == 2) {
            for (int j = 0; j < 3; j++) {
                char* s = d + d[0xe9] * 0x2c;
                *(int*)(s + 0x100 + j * 4) = 0;
                *(int*)(s + 0x114) = -1;
                *(int*)(s + 0x118 + j * 4) = -1;
                s[0x124 + j] = 6;
            }
            char* s = d + d[0xe9] * 0x2c;
            *(unsigned*)(s + 0x110) = gTimeInMs_4f6;
            s[0x127] = gClockDay;
            s[0x128] = gClockHours;
            char e9 = d[0xe9];
            if (*(int*)(d + e9 * 0x2c + 0x10c) >= 0 && e9 != 0 && e9 != 0xd)
                *(int*)(d + e9 * 4 + 0x18) += gTime2 - *(int*)(d + e9 * 0x2c + 0x10c);
            if (d[0xe9] == 0xd) {
                *(int*)(d + 0x33c) = 0;
            } else {
                s = d + d[0xe9] * 0x2c;
                *(int*)(s + 0x100) = *(int*)(d + 0xe4) - *(int*)(d + 0xe0) - 100;
                switch (d[0xf5]) {
                case 0:
                case 1:
                case 2:
                case 5:
                    *(int*)(s + 0x114) = *(int*)(d + 0xe0);
                    *(int*)(s + 0x118) = *(int*)(d + 0xd8);
                    s[0x124] = d[0xf5];
                    break;
                case 3:
                    if (d[0xe9] == 0xb)
                        *(int*)(d + 0x2e8) = gArr_93b020[d[0xf7]];
                    else
                        *(int*)(s + 0x104) = 150000;
                    *(int*)(s + 0x108) = 5000;
                    *(int*)(s + 0x114) = *(int*)(d + 0xe0);
                    if (*(int*)(d + 0xc4) == *(int*)(d + 0xd8)) {
                        *(int*)(s + 0x118) = *(int*)(d + 0xc4);
                        s[0x124] = d[0xf0];
                        *(int*)(s + 0x11c) = *(int*)(d + 0xc8);
                        s[0x125] = d[0xf1];
                        *(int*)(s + 0x120) = *(int*)(d + 0xcc);
                        s[0x126] = d[0xf2];
                    } else {
                        *(int*)(s + 0x118) = *(int*)(d + 0xd8);
                        s[0x124] = d[0xf5];
                        *(int*)(s + 0x11c) = *(int*)(d + 0xc4);
                        s[0x125] = d[0xf0];
                        *(int*)(s + 0x120) = *(int*)(d + 0xc8);
                        s[0x126] = d[0xf1];
                    }
                    break;
                case 4:
                case 7:
                    *(int*)(s + 0x104) = 5000;
                    *(int*)(s + 0x114) = *(int*)(d + 0xe0);
                    if (*(int*)(d + 0xc4) == *(int*)(d + 0xd8)) {
                        *(int*)(s + 0x118) = *(int*)(d + 0xc4);
                        s[0x124] = d[0xf0];
                        *(int*)(s + 0x11c) = *(int*)(d + 0xc8);
                        s[0x125] = d[0xf1];
                    } else {
                        *(int*)(s + 0x118) = *(int*)(d + 0xd8);
                        s[0x124] = d[0xf5];
                        *(int*)(s + 0x11c) = *(int*)(d + 0xc4);
                        s[0x125] = d[0xf0];
                    }
                    break;
                }
            }
        }
        if ((!gUserPause && !gCodePause) || force)
            *(int*)(d + 0x68) = 3;
    }
    d[0] = 0;
    d[3] = 0;
    if ((gUserPause || gCodePause) && !force) {
        *(int*)(d + 0x78) = -1;
        *(int*)(d + 0x5c) = 0;
    }
    if (!req) {
        if (force) {
            *(int*)(d + 0x6c) = 0;
            *(int*)(d + 0x70) = 0;
            d[6] = 0;
        }
        return;
    }
    *(int*)(d + 0x6c) = 0;
    *(int*)(d + 0x70) = 0;
    *(int*)(d + 0x7c) = -1;
    d[1] = 0;
    d[6] = 0;
    gAudio.ReportFrontendAudioEvent(0x23, 0.0f, 1.0f);
    if (d[0xe9] == -1)
        d[0xe9] = 0xd;
    req[0x1a] = d[0xe9];
    req[6] = d[0xea];
    if (*(int*)(d + 0x68) != 7 || d[0] || *(int*)(d + 0x6c) || *(int*)(d + 0x70)) {
        *(unsigned*)(d + 0x58) = gTimeInMs_4f6;
        d[0x16] = gClockDay;
        d[0x17] = gClockHours;
        *(int*)(d + 0x74) = d[0xe9];
    }
    if (d[0xe9] == 0)
        d[0xe9] = (char)RandomTrackIndex(1, 0xd);
}

// Sets +0x4; in state 2 copies +0xea/+0xec to +0xae/+0xb0 and passes them (or 0) to 0xbd6f60.
// 0x4f5470
void CAERadioTrackManager::SetBassEnhanceOnOff(char v) {
    m_BassEnhance = v;
    if (m_Mode == 2) {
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
extern char g_bfc485;                          // 0xbfc485
extern int gScreenW; // 0xca3db0
extern int gScreenH; // 0xca3db4
// the station name while retuning (for 2.5 s after the radio starts), centred at the top
// 0x4f5510
void CAERadioTrackManager::DisplayRadioStationName() {
    char* d = (char*)this;
    if (gUserPause || gCodePause || g_bfc485)
        return;
    if (!FindPlayerVehicle_560da0(-1, false) || g_abaa48 == 1)
        return;
    if (d[1] && ::IsVehicleRadioActive()) {
        *(unsigned*)(d + 0x54) = gTimeInMs_4f6 + 0x9c4;
        d[1] = 0;
    }
    if (!(gTimeInMs_4f6 < *(unsigned*)(d + 0x54)))
        return;
    int st = d[0xad] + *(int*)(d + 0x6c);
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
    if (!*(int*)(d + 0x6c) && !*(int*)(d + 0x70))
        FontSetColor(*gHudColours.Get(&h, 6));
    else
        FontSetColor(*gHudColours.Get(&h, 8));
    PrintString((float)(gScreenW / 2), (float)(gScreenH / 448.0 * 33.0), name);
    FontRender();
}

struct CAEHardwareVol_4f5 {                         // 0xbd6f60
    float GetEffectsMasterScalingFactor();                            // 0x4e3ad0
    float GetMusicMasterScalingFactor();                            // 0x4e3ae0
    void SetChannelVolume(short bank, unsigned short i, float v, int a3); // 0x4e2c50
};
extern CAEHardwareVol_4f5 gAEHardwareVol_4f5;       // 0xbd6f60
bool IsSlowMotionActive();                             // 0x57a8e0
void GetPositionRelativeToCamera(CVector* out, void* entity);   // 0x4e2400
extern char g_bf0a12;                               // 0xbf0a12
// the radio volume: ducked (by the hardware's two volumes, in dB) while 0xbf0a12 or a nearby script
// sound plays, recovering at +0x84 per frame; -100 while 0x57a8e0, -16 while 0xbfc485
// 0x4f56e0
void CAERadioTrackManager::UpdateRadioVolumes() {
    char* d = (char*)this;
    float vol = -4.0f;
    if (!((gUserPause || gCodePause) && d[3])) {
        if (IsSlowMotionActive())
            vol = -100.0f;
        else if (g_bfc485)
            vol = -16.0f;
        else if (gAEHardwareVol_4f5.GetEffectsMasterScalingFactor() > 0.0f && gAEHardwareVol_4f5.GetMusicMasterScalingFactor() > 0.0f) {
            bool duck = g_bf0a12 != 0;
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
                if (((CVecMag*)&p)->Magnitude() <= 15.0)
                    duck = true;
            }
            float* f80 = (float*)(d + 0x80);
            if (duck) {
                double a = gAEHardwareVol_4f5.GetEffectsMasterScalingFactor();
                float r = (float)(a / gAEHardwareVol_4f5.GetMusicMasterScalingFactor());
                float v = (float)(log10f(r) * 20.0 - 9.0);
                if (!(0.0f <= v)) {
                    double a2 = gAEHardwareVol_4f5.GetEffectsMasterScalingFactor();
                    float r2 = (float)(a2 / gAEHardwareVol_4f5.GetMusicMasterScalingFactor());
                    v = (float)(log10f(r2) * 20.0 - 9.0);
                } else
                    v = 0.0f;
                *f80 = v;
                *(float*)(d + 0x84) = (float)(-v / 50.0);
                vol = (float)(v - 4.0);
            } else if (!(0.0f <= *f80)) {
                float x = *(float*)(d + 0x84) + *f80;
                *f80 = 0.0f <= x ? 0.0f : x;
                vol = (float)(*f80 - 4.0);
            }
        }
        if (gAudio.IsAmbienceRadioActive())
            vol = (float)(vol - 20.0);
    }
    if (d[4]) {
        if (d[0xea] == 1)
            vol = (float)(vol - 2.0);
        else if (d[0xea] == 2)
            vol = (float)(vol + 1.5);
    }
    gAEHardwareVol_4f5.SetChannelVolume(*(unsigned short*)(d + 0x64), 0, vol, 0);
}

extern int gIdentTracks_939310[][0x1f];    // 0x939310
extern int gDjRanges_9398e0[][2];          // 0x9398e0 per (station * 0x1f + set): (lo, hi)
extern int gOutroRanges_93a480[][2];       // 0x93a480
// 0x4f5930
char CAERadioTrackManager::Func_4f5930(char station) {
    if (station == 0xb)
        return Func_4f4300();
    int st = station;
    int tries = 0;
    for (;;) {
        char pick = (char)RandomTrackIndex(0, gIdentCounts_9392e0[st] - 1);
        int n = tries++;
        bool dup = false;
        if (n < gIdentCounts_9392e0[st]) {
            for (char k = 0;; k++) {
                int lim = gIdentCounts_9392e0[st] - 2;
                if (lim > 0x14)
                    lim = 0x14;
                if (k >= lim)
                    break;
                if (pick == ((char*)g_bf2138[st])[k]) {
                    dup = true;
                    break;
                }
            }
        }
        if (!IsTrackRemoved(gIdentTracks_939310[st][pick]) && !dup)
            return pick;
    }
}

extern int gTracks_938ec0[][2];            // 0x938ec0 (the first: this station's news track)
extern int gTracks_938f20[][2];            // 0x938f20
extern int gNewsTracks_93b550[][0x16];     // 0x93b550 per story
extern int gTable_939100[]; // 0x939100
extern int gTable_939160[]; // 0x939160
extern int gTable_9391c0[]; // 0x9391c0
extern int gTable_939220[]; // 0x939220
extern int gTable_9390a0[]; // 0x9390a0
extern int gTable_939040[]; // 0x939040
extern int gTable_938f80[];                // 0x938f80
extern unsigned gCurrArea;             // 0xbffbe4
bool IsPlayerInSpecialArea();                    // 0x4449a0
bool Func_75cbf0_4f5(int weather, int a);  // 0x75cbf0
bool RandomBool(float p);             // 0x4e42c0
// the news story, the station's mission / weather / time-of-day specials, else a random advert
// 0x4f59f0
int CAERadioTrackManager::ChooseDJBanterIndex(char station) {
    int r = -1;
    int st = station;
    bool tried = false;
    if (g_bf226b == 0) {
        r = gTracks_938ec0[st][0];
        tried = true;
    } else if (g_bf226b == 1) {
        if (g_bf226a == 0 || (g_bf226a == 1 && gTracks_938f20[st][0] != gTracks_938f20[st][1])) {
            r = gTracks_938f20[st][g_bf226a];
            tried = true;
        }
    } else if (g_bf226b == 2) {
        r = gNewsTracks_93b550[st][g_bf226a];
        tried = true;
    }
    if (tried) {
        if (r == 0x782)
            r = -1;
        else if (r >= 0)
            for (int i = 0; i < 0xf; i++)
                if (r == g_bf1370[st][i]) {
                    r = -1;
                    break;
                }
    }
    if (tried && r != -1)
        return r;
    if (station == 0)
        return ChooseDJBanterIndexFromList(0, IsPlayerInSpecialArea() ? gTable_939100 : gTable_938f80);
    unsigned char hour = gClockHours;
    if (!RandomBool(0.6f) || gCurrArea != 0)
        return r;
    int* t = 0;
    if (Func_75cbf0_4f5(0x10, 3) || Func_75cbf0_4f5(8, 3)) {
        if (RandomBool(0.5f))
            t = gTable_939160;
    } else if ((!Func_75cbf0_4f5(0, 3) && !Func_75cbf0_4f5(2, 3) && !Func_75cbf0_4f5(0xd, 3) && !Func_75cbf0_4f5(6, 3)
                && !Func_75cbf0_4f5(0xb, 3) && !Func_75cbf0_4f5(0x11, 3)) || hour < 8 || hour > 5) {
        if (Func_75cbf0_4f5(9, 3) && RandomBool(0.5f))
            t = gTable_939220;
    } else if (RandomBool(0.5f))
        t = gTable_9391c0;
    if (t) {
        r = ChooseDJBanterIndexFromList(station, t);
        if (r != -1)
            return r;
    }
    if ((unsigned char)(hour - 6) < 3) {
        if (!RandomBool(0.3f))
            return ChooseDJBanterIndexFromList(station, gTable_938f80);
        t = gTable_9390a0;
    } else if ((unsigned char)(hour - 0x12) < 3) {
        if (!RandomBool(0.3f))
            return ChooseDJBanterIndexFromList(station, gTable_938f80);
        t = gTable_939040;
    } else {
        if ((hour < 0x16 && hour > 2) || !RandomBool(0.3f))
            return ChooseDJBanterIndexFromList(station, gTable_938f80);
        t = gTable_939100;
    }
    r = ChooseDJBanterIndexFromList(station, t);
    if (r != -1)
        return r;
    return ChooseDJBanterIndexFromList(station, gTable_938f80);
}

extern CUserTracks gUserTracks_4f5;     // 0xbfaf34
// a track of the kind into list[*n] (kind byte at list+0x2c, set index at list+0x33): 0 music, 1 the
// kind of 0x4f4a60, 2 advert / news, 3 DJ intro + ident + outro, 4 ident + outro (user tracks on 12),
// 5 outro
// 0x4f5da0 target: ?QueueUpTracksForStation@CAERadioTrackManager@@QAE_NDPADDPAH@Z
__declspec(noinline) bool CAERadioTrackManager::QueueUpTracksForStation(char station, char* n, char kind, int* list) {
    char* kinds = (char*)list + 0x2c;
    char* sets = (char*)list + 0x33;
    int base = station * 0x1f;
    switch (kind) {
    case 0:
        if (station == 0xc)
            return false;
        list[*n] = Func_4f4970(station);
        if (list[*n] == -1)
            return false;
        kinds[*n] = 0;
        ++*n;
        return true;
    case 1:
        list[*n] = ChooseAdvertIndex(station);
        kinds[*n] = 1;
        ++*n;
        return true;
    case 2:
        if (station == 0xc)
            return false;
        list[*n] = ChooseDJBanterIndex(station);
        if (list[*n] == -1)
            return false;
        kinds[*n] = 2;
        ++*n;
        return true;
    case 3:
        if (station == 0xc)
            return false;
        sets[*n] = Func_4f5930(station);
        list[*n] = RandomTrackIndex(gDjRanges_9398e0[sets[*n] + base][0], gDjRanges_9398e0[sets[*n] + base][1]);
        kinds[*n] = 3;
        ++*n;
        sets[*n] = sets[*n - 1];
        list[*n] = gIdentTracks_939310[0][sets[*n] + base];
        kinds[*n] = 4;
        ++*n;
        sets[*n] = sets[*n - 1];
        list[*n] = RandomTrackIndex(gOutroRanges_93a480[sets[*n] + base][0], gOutroRanges_93a480[sets[*n] + base][1]);
        kinds[*n] = 5;
        ++*n;
        return true;
    case 4: {
        if (station == 0xc) {
            list[*n] = gUserTracks_4f5.SelectTrackIndex();
            kinds[*n] = 7;
            sets[*n] = (char)list[*n];
            ++*n;
            return true;
        }
        sets[*n] = Func_4f5930(station);
        list[*n] = gIdentTracks_939310[0][sets[*n] + base];
        kinds[*n] = 4;
        ++*n;
        sets[*n] = sets[*n - 1];
        list[*n] = RandomTrackIndex(gOutroRanges_93a480[sets[*n] + base][0], gOutroRanges_93a480[sets[*n] + base][1]);
        if (IsTrackRemoved(list[*n])) {
            for (int t = 4;; t++) {
                if (t > 10) {
                    list[*n] = -1;
                    break;
                }
                list[*n] = RandomTrackIndex(gOutroRanges_93a480[sets[*n] + base][0], gOutroRanges_93a480[sets[*n] + base][1]);
                if (!IsTrackRemoved(list[*n]))
                    break;
            }
        }
        kinds[*n] = 5;
        ++*n;
        return true;
    }
    case 5:
        if (station == 0xc)
            return false;
        sets[*n] = Func_4f5930(station);
        list[*n] = RandomTrackIndex(gOutroRanges_93a480[sets[*n] + base][0], gOutroRanges_93a480[sets[*n] + base][1]);
        kinds[*n] = 5;
        ++*n;
        return true;
    }
    return true;
}

extern char g_c339e4;                   // 0xc339e4 (user tracks: shuffle off?)
// the queue advances when the hardware starts the second track: the next tracks are picked (music,
// then DJ / advert / ident by the station's rules); user-track mode changes restart the queue
// 0x4f60e0
void CAERadioTrackManager::CheckForTrackConcatenation() {
    char* d = (char*)this;
    char n = 1;
    if (d[0xe9] == 0xc) {
        char mode = d[0x368];
        if (mode != gUserTracks_4f5.GetPlayMode()) {
            if ((mode == 2 || gUserTracks_4f5.GetPlayMode() == 2) && *(int*)(d + 0xe0) != -4) {
                gUserTracks_4f5.SetCurrentTrackIndex(*(int*)(d + 0xc4));
                *(int*)(d + 0xc8) = gUserTracks_4f5.SelectTrackIndex();
                d[0xf1] = 7;
                d[0xf8] = d[0xc8];
                n = 2;
                g_bd6f60.PlayTrack(*(int*)(d + 0xc4), *(int*)(d + 0xc8), 0, d[0xe8], d[0xf0] == 7, d[0xf1] == 7);
            }
            d[0x368] = gUserTracks_4f5.GetPlayMode();
        }
    }
    int next = *(int*)(d + 0xc8);
    if (g_bd6f60.GetActiveTrackID() != next || next < 0)
        return;
    int* list = (int*)(d + 0xc4);
    d[0xfd] = d[0xf7];
    *(int*)(d + 0xdc) = list[0];
    d[0xf6] = d[0xf0];
    list[0] = list[1];
    d[0xf7] = d[0xf8];
    d[0xf0] = d[0xf1];
    list[1] = list[2];
    d[0xf8] = d[0xf9];
    d[0xf1] = d[0xf2];
    list[2] = list[3];
    d[0xf9] = d[0xfa];
    d[0xf2] = d[0xf3];
    list[3] = list[4];
    d[0xfa] = d[0xfb];
    d[0xf3] = d[0xf4];
    list[4] = -1;
    d[0xf4] = 6;
    d[0xfb] = (char)0xff;
    if (list[1] == -1) {
        char st = d[0xe9];
        if (st == 0xc) {
            if (!g_c339e4 && RandomBool(0.33f)) {
                list[n] = ChooseAdvertIndex(0xc);
                ((char*)list)[n + 0x2c] = 1;
                n++;
            }
            list[n] = gUserTracks_4f5.SelectTrackIndex();
            ((char*)list)[n + 0x2c] = 7;
            ((char*)list)[n + 0x33] = (char)list[n];
            char m = n + 1;
            list[m] = gUserTracks_4f5.SelectTrackIndex();
            ((char*)list)[m + 0x2c] = 7;
            ((char*)list)[m + 0x33] = (char)list[m];
        } else {
            char k = d[0xf0];
            char kind;
            char who = st;
            if (k == 3 || k == 4 || k == 5) {
                if (st == 0) {
                    kind = 2;
                    who = 0;
                } else {
                    if (d[st + 8] < 2 && RandomBool(0.5f)) {
                        if (RandomBool(0.5f))
                            QueueUpTracksForStation(d[0xe9], &n, 0, list);
                        kind = 3;
                    } else {
                        if (RandomBool(0.5f))
                            QueueUpTracksForStation(d[0xe9], &n, 0, list);
                        if (QueueUpTracksForStation(d[0xe9], &n, 2, list))
                            goto queued;
                        kind = 1;
                    }
                    who = d[0xe9];
                }
            } else
                kind = 3;
            QueueUpTracksForStation(who, &n, kind, list);
        }
    }
queued:
    g_bd6f60.PlayTrack(list[0], *(int*)(d + 0xc8), 0, d[0xe8], d[0xf0] == 7, d[0xf1] == 7);
}

// 0x4f5cc0
void CAERadioTrackManager::CheckForPause() {
    char* d = (char*)this;
    float v;
    if (!gUserPause && !gCodePause) {
        char* r = (char*)StaticGetPlayerVehicleAudioSettingsForRadio();
        if ((!r || (r[0x1b] != 0 && r[0x1b] != 3 && r[0x1b] != 2)) && !gAudio.IsAmbienceRadioActive()) {
            StopRadio(0, 0);
            gAudio.ReportFrontendAudioEvent(0x23, 0.0f, 1.0f);
            d[5] = 0;
            return;
        }
        v = 1.0f;
        d[5] = 0;
    } else {
        v = d[3] ? 1.0f : 0.0f;
        d[5] = 1;
    }
    g_bd6f60.SetChannelFrequencyScalingFactor(*(short*)(d + 0x64), 0, v);
}

// 0x4f5d70
void CAERadioTrackManager::StartTrackPlayback_4f5d70() { g_bd6f60.SetChannelFlags((unsigned short)m_HwClientHandle, 0, 55); g_bd6f60.StartTrackPlayback(); UpdateRadioVolumes(); }

// retunes to `station` (13 = off): while paused only the station's timestamp is refreshed; a
// pending station change may be blocked (event 0x23); else the tuning starts (state 3) at a
// track position (0x4f6470, else a fresh random one via 0x4f6a00)
// resumes the station's saved queue (per station 0x2c at +0x100: 3 durations, the time it was left at
// +0x110, the offset in the first track +0x114, 3 tracks +0x118, kinds +0x124, day +0x127, hour
// +0x128) as if it kept playing; false when it is too old (over 5 game hours / past the queue)
// 0x4f6470
bool CAERadioTrackManager::TrackRadioStation(char station, int a) {
    char* d = (char*)this;
    int st = station;
    char* b = d + st * 0x2c;
    char hour = b[0x128];
    char n = 0;
    int cum = 0;
    if (hour >= 0 && b[0x127] >= 0) {
        int days = gClockDay - b[0x127];
        if (days < 0) {
            char m = gClockMonth - 1;
            if (m < 0)
                m = gClockMonth + 11;
            days += gDaysInMonth_93f66c[m];
        }
        if (days * 24 - hour + gClockHours > 5)
            return false;
    }
    int elapsed = gTimeInMs_4f6 - *(int*)(b + 0x110);
    if (elapsed < 7001)
        elapsed = 7000;
    if ((char)a && elapsed <= *(int*)(b + 0x100) + 1)
        elapsed = *(int*)(b + 0x100) + 1;
    int* list = (int*)(d + 0x88);
    for (int i = 0; i < 5; i++) {
        list[i] = -1;
        d[0xb4 + i] = 6;
        d[0xbb + i] = (char)0xff;
    }
    int* dur = (int*)(b + 0x100);
    int* trk = (int*)(b + 0x118);
    char* kind = b + 0x124;
    for (int i = 0; i < 3; i++) {
        cum += dur[i];
        if (elapsed > cum)
            continue;
        if (i == 0)
            *(int*)(d + 0xa4) = *(int*)(b + 0x114) + elapsed;
        else
            *(int*)(d + 0xa4) = dur[i] - cum + elapsed;
        switch (kind[i]) {
        case 0:
        case 1:
        case 2:
            list[0] = trk[i];
            d[0xb4] = kind[i];
            n = 1;
            if (station == 0xc)
                QueueUpTracksForStation(0xc, &n, 4, list);
            else
                QueueUpTracksForStation(station, &n, 3, list);
            return true;
        case 3:
            list[0] = trk[i];
            d[0xb4] = kind[i];
            list[1] = trk[i + 1];
            d[0xb5] = kind[i + 1];
            list[2] = trk[i + 2];
            d[0xb6] = kind[i + 2];
            return true;
        case 4:
            list[0] = trk[i];
            d[0xb4] = kind[i];
            list[1] = trk[i + 1];
            d[0xb5] = kind[i + 1];
            return true;
        case 5:
            list[0] = trk[i];
            d[0xb4] = kind[i];
            n = 1;
            if (station == 0) {
                QueueUpTracksForStation(0, &n, 2, list);
                return true;
            }
            if (RandomBool(0.5f))
                QueueUpTracksForStation(station, &n, 0, list);
            if (!QueueUpTracksForStation(station, &n, 2, list))
                QueueUpTracksForStation(station, &n, 1, list);
            return true;
        case 7:
            list[0] = trk[i];
            d[0xb4] = kind[i];
            list[1] = trk[i + 1];
            d[0xb5] = kind[i + 1];
            if (list[1] == -1) {
                gUserTracks_4f5.SetCurrentTrackIndex(list[0]);
                list[1] = gUserTracks_4f5.SelectTrackIndex();
                d[0xb5] = 7;
                d[0xbc] = (char)list[1];
            }
            return true;
        default:
            return false;
        }
    }
    char kindNext;
    if (elapsed <= cum + 7000) {
        if (station == 0xc) {
            if (*(int*)(d + 0x328) != -1 && d[0x334] == 7)
                gUserTracks_4f5.SetCurrentTrackIndex(*(int*)(d + 0x328));
            QueueUpTracksForStation(0xc, &n, 4, list);
            kindNext = 4;
        } else
            kindNext = 3;
        QueueUpTracksForStation(station, &n, kindNext, list);
        elapsed -= cum;
        if (elapsed > 4999)
            elapsed = 5000;
        *(int*)(d + 0xa4) = elapsed;
        return true;
    }
    if (elapsed <= cum + 0x25d78) {
        QueueUpTracksForStation(station, &n, 4, list);
        *(int*)(d + 0xa4) = elapsed - cum - 5000;
        return true;
    }
    if (cum + 160000 < elapsed)
        return false;
    if (station == 0xc) {
        if (*(int*)(d + 0x328) != -1 && d[0x334] == 7)
            gUserTracks_4f5.SetCurrentTrackIndex(*(int*)(d + 0x328));
        QueueUpTracksForStation(0xc, &n, 4, list);
        if (g_c339e4 || !RandomBool(0.33f))
            goto done;
        kindNext = 1;
    } else {
        QueueUpTracksForStation(station, &n, 5, list);
        AddMusicTrackIndexToHistory(station, d[0xba + n]);
        if (station == 0)
            kindNext = 2;
        else if (!RandomBool(0.5f)) {
            if (RandomBool(0.5f))
                QueueUpTracksForStation(station, &n, 0, list);
            if (QueueUpTracksForStation(station, &n, 2, list))
                goto done;
            kindNext = 1;
        } else {
            if (RandomBool(0.5f))
                QueueUpTracksForStation(station, &n, 0, list);
            kindNext = 3;
        }
    }
    QueueUpTracksForStation(station, &n, kindNext, list);
done:
    *(int*)(d + 0xa4) = elapsed - cum - 0x25d78;
    return true;
}

// a fresh queue for the station at +0x88 (5 tracks, kinds at +0xb4, sets at +0xbb)
// 0x4f6a00
void CAERadioTrackManager::ChooseTracksForStation(char station) {
    char* d = (char*)this;
    int* list = (int*)(d + 0x88);
    char n = 0;
    for (int i = 0; i < 5; i++) {
        list[i] = -1;
        d[0xb4 + i] = 6;
        d[0xbb + i] = (char)0xff;
    }
    if (!RandomBool(0.95f)) {
        if (station == 0) {
            QueueUpTracksForStation(0, &n, 2, list);
            QueueUpTracksForStation(station, &n, 3, list);
            return;
        }
        if (RandomBool(0.5f))
            QueueUpTracksForStation(station, &n, 0, list);
        if (!QueueUpTracksForStation(station, &n, 2, list))
            QueueUpTracksForStation(station, &n, 1, list);
        if (station == 0xc) {
            QueueUpTracksForStation(0xc, &n, 4, list);
            return;
        }
    } else {
        if (station == 0xc) {
            QueueUpTracksForStation(0xc, &n, 4, list);
            QueueUpTracksForStation(0xc, &n, 4, list);
            if (!g_c339e4 && RandomBool(0.33f))
                QueueUpTracksForStation(0xc, &n, 1, list);
            return;
        }
        if (RandomBool(0.9f)) {
            QueueUpTracksForStation(station, &n, 4, list);
            return;
        }
        if (!RandomBool(0.5f)) {
            QueueUpTracksForStation(station, &n, 5, list);
            AddMusicTrackIndexToHistory(station, d[0xba + n]);
            if (station == 0) {
                QueueUpTracksForStation(0, &n, 2, list);
                return;
            }
            if (!RandomBool(0.5f)) {
                if (RandomBool(0.5f))
                    QueueUpTracksForStation(station, &n, 0, list);
                if (QueueUpTracksForStation(station, &n, 2, list))
                    return;
                QueueUpTracksForStation(station, &n, 1, list);
                return;
            }
        }
        if (RandomBool(0.5f))
            QueueUpTracksForStation(station, &n, 0, list);
    }
    QueueUpTracksForStation(station, &n, 3, list);
}

// 0x4f6c60
void CAERadioTrackManager::StartRadio(char station, char a1, float a2, int a3) {
    char* d = (char*)this;
    if (station >= 0xe)
        station = 0xd;
    if (gUserPause || gCodePause) {
        d[3] = 1;
        if ((*(int*)(d + 0x68) != 7 || d[0] || *(int*)(d + 0x6c) || *(int*)(d + 0x70)) && station == d[0xe9]) {
            *(int*)(d + 0x10c + station * 0x2c) = gTime2;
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
    *(float*)(d + 0xb0) = a2;
    d[0xad] = station;
    d[0xae] = a1;
    if (station == 0xd) {
        for (int i = 0; i < 5; i++) {
            *(int*)(d + 0x88 + i * 4) = -1;
            d[0xb4 + i] = 6;
            d[0xbb + i] = -1;
        }
    } else if (*(int*)(d + 0x110 + station * 0x2c) < 0 || !TrackRadioStation(station, a3)) {
        ChooseTracksForStation(d[0xad]);
        *(int*)(d + 0xa4) = RandomTrackIndex(0, 300000);
    }
    int st = *(int*)(d + 0x68);
    d[0] = 1;
    if (st == 0 || st == 1 || st == 2)
        *(int*)(d + 0x68) = 3;
    *(int*)(d + 0x10c + d[0xad] * 0x2c) = -1;
}

// applies a retune request: state 3 tunes its station; state 0 does too, unless the station the
// player last left (+0x74) is recent enough (within 60 s and less than 6 game hours) to go back to
// 0x4f6df0
void CAERadioTrackManager::StartRadioWithSettings(char* req) {
    if (g_abaa48 == 1)
        return;
    char* d = (char*)this;
    if (req[0x1b] == 3) {
        StartRadio(0, req[6], *(float*)(req + 8), 0);
        return;
    }
    if (req[0x1b] != 0)
        return;
    int last = *(int*)(d + 0x74);
    if (d[7] && last >= 0 && last != req[0x1a] && last != 0xd && last != 0 &&
        gTimeInMs_4f6 <= *(unsigned*)(d + 0x58) + 60000 && d[0x17] >= 0 && d[0x16] >= 0) {
        int days = gClockDay - d[0x16];
        if (days < 0) {
            char m = gClockMonth - 1;
            if (m < 0)
                m = gClockMonth + 11;
            days += gDaysInMonth_93f66c[m];
        }
        if (days * 24 - d[0x17] + gClockHours < 6) {
            gAudio.ReportFrontendAudioEvent(0x22, 0.0f, 1.0f);
            StartRadio(d[0x74], req[6], *(float*)(req + 8), 0);
            return;
        }
    }
    StartRadio(req[0x1a], req[6], *(float*)(req + 8), 0);
}

extern CUserTracks gUserTracks_4f7;         // 0xbfaf34
char* GetPad(int i);                        // 0x550530
extern int g_93bd4c;                            // 0x93bd4c (the stream state of the last call)
// plays the station track at `kind` (0..2 by AddIdentIndexToHistory/4df0/4e40, 3..5 / 7 by AddMusicTrackIndexToHistory)
static void PlayedKind_4f7(CAERadioTrackManager* r, char kind, int track, char extra) {
    char st = ((char*)r)[0xe9];
    if (kind == 3 || kind == 4 || kind == 5 || kind == 7)
        r->AddMusicTrackIndexToHistory(st, extra);
    else if (kind == 0)
        r->AddIdentIndexToHistory(st, track);
    else if (kind == 1)
        r->AddAdvertIndexToHistory(st, track);
    else if (kind == 2)
        r->AddDJBanterIndexToHistory(st, track);
}
extern unsigned short gUserTrackCount_bfaf4e; // 0xbfaf4e (user tracks found; placeholder)
extern float g_bfc56c;            // 0xbfc56c
// the station-change input: a scripted station (+0x7c) or the pad's next / previous buttons step
// the offset +0x6c (+0x70 the last one); after a short pause the station that far from the current
// one (+0xad, 1..13 wrapping) is tuned, 13 (off) and 12 (user tracks, none found) at once
// 0x4f6f30
void CAERadioTrackManager::CheckForMissionStatsChanges() {
    char* d = (char*)this;
    if (!d[0xe9])
        return;
    int st = *(int*)(d + 0x68);
    d[6] = 0;
    if (st == 0 || st == 1 || st == 2 || d[0] || *(int*)(d + 0x6c) || *(int*)(d + 0x70) || d[0xe9] == 0xd) {
        char* r;
        if (!AudioEngine.GetCutsceneTrackStatus() && (r = (char*)StaticGetPlayerVehicleAudioSettingsForRadio()) != 0 && (r[0x1b] == 0 || r[0x1b] == 3 || r[0x1b] == 2) &&
            g_abaa48 != 1) {
            if (((char*)StaticGetPlayerVehicleAudioSettingsForRadio())[0x1b] != 0)
                return;
            if (*(int*)(d + 0x7c) >= 0) {
                *(int*)(d + 0x70) = *(int*)(d + 0x6c);
                *(int*)(d + 0x6c) = *(int*)(d + 0x7c) - d[0xad];
                *(int*)(d + 0x7c) = -1;
                *(unsigned*)(d + 0x50) = gTimeInMs_4f6;
            } else if (((CPad*)GetPad(0))->NextStationJustUp()) {
                *(int*)(d + 0x70) = *(int*)(d + 0x6c);
                *(int*)(d + 0x6c) += 1;
                *(unsigned*)(d + 0x50) = gTimeInMs_4f6;
            } else if (((CPad*)GetPad(0))->LastStationJustUp()) {
                *(int*)(d + 0x70) = *(int*)(d + 0x6c);
                *(int*)(d + 0x6c) -= 1;
                *(unsigned*)(d + 0x50) = gTimeInMs_4f6;
            } else
                goto change;
            d[1] = 1;
            d[6] = 1;
        }
    }
change:
    if (!*(int*)(d + 0x6c) && !*(int*)(d + 0x70))
        return;
    char s = d[0xad] + d[0x6c];
    if (s < 1)
        s += 0xd;
    else if (s > 0xd)
        s -= 0xd;
    if (s == 0xd || (s == 0xc && gUserTrackCount_bfaf4e < 2)) {
        StopRadio(0, 0);
        gAudio.ReportFrontendAudioEvent(0x26, 0.0f, 1.0f);
        gAudio.ReportFrontendAudioEvent(0x23, 0.0f, 1.0f);
        StartRadio(s, d[0xea], *(float*)(d + 0xec), 0);
        *(int*)(d + 0x70) = 0;
        *(int*)(d + 0x6c) = 0;
        return;
    }
    if (d[0xe9] == 0xd) {
        gAudio.ReportFrontendAudioEvent(0x25, 0.0f, 1.0f);
        d[0xe9] = -1;
    } else {
        StopRadio(0, 0);
    }
    gAudio.ReportFrontendAudioEvent(0x22, 0.0f, 1.0f);
    unsigned wait = g_bfc56c > 0.9f ? 4000 : 2000;
    if (*(unsigned*)(d + 0x50) + 1500 < gTimeInMs_4f6 && *(unsigned*)(d + 0x60) + wait < gTimeInMs_4f6) {
        StartRadio(s, d[0xea], *(float*)(d + 0xec), 0);
        *(int*)(d + 0x70) = 0;
        *(int*)(d + 0x6c) = 0;
    }
}

// the radio while paused: a pending station change (+0x78) is applied (13 = switch off) once 700 ms
// have passed since it was asked (+0x5c), with the front-end beeps
// 0x4f71b0
void CAERadioTrackManager::CheckForStationRetune() {
    char* d = (char*)this;
    if (!d[0xe9] && !(*(int*)(d + 0x68) == 7 && !d[0] && !*(int*)(d + 0x6c) && !*(int*)(d + 0x70)))
        return;
    if (*(int*)(d + 0x78) == 0xd) {
        gAudio.ReportFrontendAudioEvent(0x26, 0.0f, 1.0f);
        gAudio.ReportFrontendAudioEvent(0x23, 0.0f, 1.0f);
        StartRadio(0xd, d[0xea], *(float*)(d + 0xec), 0);
        *(int*)(d + 0x78) = -1;
        return;
    }
    if (*(int*)(d + 0x78) < 0)
        return;
    if (d[0xe9] == 0xd) {
        gAudio.ReportFrontendAudioEvent(0x25, 0.0f, 1.0f);
        d[0xe9] = -1;
    } else {
        gAudio.StopRadio(0, 1);
    }
    gAudio.ReportFrontendAudioEvent(0x22, 0.0f, 1.0f);
    if (*(unsigned*)(d + 0x5c) + 700 < (unsigned)gTime2) {
        StartRadio(d[0x78], d[0xea], *(float*)(d + 0xec), 0);
        *(int*)(d + 0x78) = -1;
    }
}

// the radio's per-frame service with the stream state `streamState`: the play queue (+0xc4 tracks,
// +0xf0 kinds) and state machine +0x68 (0 start the stream, 1 wait until it plays (-2) or failed (-8:
// the user-track fallback), 2 playing: track changes are logged, the user-track station (12) moves
// on; 3/5 stop, 4 -> 5, 6 wait for the stop, 7 stopped)
// 0x4f72e0
void CAERadioTrackManager::Service(int streamState) {
    char* d = (char*)this;
    g_93bd4c = *(int*)(d + 0xe0);
    *(int*)(d + 0xe0) = streamState;
    *(int*)(d + 0xe4) = g_bd6f60.GetTrackLengthMs();
    *(int*)(d + 0xd8) = g_bd6f60.GetPlayingTrackID();
    if (!gUserPause && !gCodePause) {
        Func_4f38f0();
        CheckForMissionStatsChanges();
    } else {
        CheckForStationRetune();
    }
    if (d[0] && *(int*)(d + 0x68) == 7) {
        if (d[0xad] == 0xd) {
            for (int i = 0; i < 0xf; i++)
                *(int*)(d + 0xc4 + i * 4) = *(int*)(d + 0x88 + i * 4);
            char* r = (char*)StaticGetPlayerVehicleAudioSettingsForRadio();
            if (r && (r[0x1b] == 0 || r[0x1b] == 3 || r[0x1b] == 2)) {
                d[1] = 1;
                goto service;
            }
        } else {
            if (gAudio.IsAmbienceTrackActive())
                goto service;
            for (int i = 0; i < 0xf; i++)
                *(int*)(d + 0xc4 + i * 4) = *(int*)(d + 0x88 + i * 4);
            *(int*)(d + 0x68) = 0;
            if (::IsVehicleRadioActive()) {
                d[1] = 1;
                goto service;
            }
        }
        d[0] = 0;
    }
service:
    switch (*(int*)(d + 0x68)) {
    case 0:
        if (*(int*)(d + 0xe0) < 0)
            *(int*)(d + 0xe0) = 0;
        AEAudioHardware.SetBassSetting(d[4] ? d[0xea] : 0, *(float*)(d + 0xec));
        g_bd6f60.PlayTrack(*(int*)(d + 0xc4), *(int*)(d + 0xc8), *(int*)(d + 0xe0), d[0xe8], d[0xf0] == 7, d[0xf1] == 7);
        *(int*)(d + 0x68) = 1;
        return;
    case 1:
        if (*(int*)(d + 0xe0) == -2) {
            gAudio.ReportFrontendAudioEvent(0x23, 0.0f, 1.0f);
            StartTrackPlayback_4f5d70();
            *(unsigned*)(d + 0x60) = gTimeInMs_4f6;
            *(int*)(d + 0x10c + d[0xe9] * 0x2c) = gTime2;
            *(int*)(d + 0x68) = 2;
            return;
        }
        if (*(int*)(d + 0xe0) == -8 &&
            (*(int*)(d + 0xd8) == *(int*)(d + 0xc8) || (*(int*)(d + 0xd8) == *(int*)(d + 0xc4) && *(int*)(d + 0xc8) == -1))) {
            *(int*)(d + 0xc4) = ChooseAdvertIndex(0xc);
            d[0xf0] = 1;
            *(int*)(d + 0xc8) = gUserTracks_4f7.SelectTrackIndex();
            d[0xf1] = 7;
            d[0xf8] = d[0xc8];
            *(int*)(d + 0x68) = 0;
            return;
        }
        return;
    case 2:
        if (d[0xe9] == 0xc && *(int*)(d + 0xe0) == -6) {
            if (g_bd6f60.GetActiveTrackID() == *(int*)(d + 0xc4) && *(int*)(d + 0xc8) != -1) {
                *(int*)(d + 0xc4) = *(int*)(d + 0xc8);
                d[0xf7] = d[0xf8];
                d[0xf0] = d[0xf1];
                *(int*)(d + 0xc8) = gUserTracks_4f7.SelectTrackIndex();
                d[0xf1] = 7;
                d[0xf8] = d[0xc8];
            } else {
                *(int*)(d + 0xc4) = gUserTracks_4f7.SelectTrackIndex();
                d[0xf0] = 7;
                d[0xf7] = d[0xc4];
                *(int*)(d + 0xc8) = gUserTracks_4f7.SelectTrackIndex();
                d[0xf1] = 7;
                d[0xf8] = d[0xc8];
            }
            *(int*)(d + 0x68) = 0;
        }
        if (*(int*)(d + 0xc4) == *(int*)(d + 0xd8)) {
            PlayedKind_4f7(this, d[0xf0], *(int*)(d + 0xc4), d[0xf7]);
            d[0xf5] = d[0xf0];
            d[0xfc] = d[0xf7];
        } else if (*(int*)(d + 0xdc) == *(int*)(d + 0xd8)) {
            PlayedKind_4f7(this, d[0xf6], *(int*)(d + 0xdc), d[0xfd]);
            d[0xf5] = d[0xf6];
            d[0xfc] = d[0xfd];
        }
        if (d[0xe9] == 0xc && (d[0xf0] == 7 || !CUserTracks::GetPlayMode())) {
            if (((CAERadioTrackManager*)GetPad(0))->Func_4f3260()) {
                StopRadio(0, 1);
                while (IsRadioOn()) {
                    Service(g_bd6f60.GetTrackPlayTime());
                    g_bd6f60.Service();
                }
                StartRadio(d[0xe9], d[0xea], *(float*)(d + 0xec), 1);
            }
        }
        CheckForPause();
        UpdateRadioVolumes();
        CheckForTrackConcatenation();
        gAudio.ReportFrontendAudioEvent(0x23, 0.0f, 1.0f);
        return;
    case 3:
    case 5:
        g_bd6f60.StopTrack();
        *(int*)(d + 0x68) = 6;
        return;
    case 4:
        *(int*)(d + 0x68) = 5;
        return;
    case 6: {
        int s = *(int*)(d + 0xe0);
        if (s == -6 || s == -8)
            *(int*)(d + 0x68) = 7;
        else if (s == -7 || s == -2)
            g_bd6f60.StopTrack();
        return;
    }
    }
}

// 0x4f7890
void CAERadioTrackManager::Func_4f7890(short a0) { field_5c = a0; }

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
