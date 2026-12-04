#pragma once
// Shared owned audio data; initial values and extents are reconstructed from Steam v3.0.
#include "AERadioTrackManager.h"

extern CAERadioTrackManager AERadioTrackManager; // 0x93b9e0
extern tRadioStatistics gRadioStatistics;        // 0xbf2250
extern char gRadioMusicTrackHistory[14][20];     // 0xbf2138
extern int gRadioIdentTrackHistory[14][8];       // 0xbf1f78
extern int gRadioAdvertTrackHistory[14][40];     // 0xbf16b8
extern int gRadioDJBanterTrackHistory[14][15];   // 0xbf1370
extern int gRadioMusicTrackCounts[12];           // 0x9392e0
extern int gRadioAdvertFirstTrack;               // 0x938e58
extern int gRadioAdvertLastTrack;                // 0x938e5c
extern int gRadioExcludedAdvertTracks[12][23];   // 0x93b0a0
extern int gRadioIdentTrackRanges[12][2];        // 0x939280
extern int gRadioTalkShowLengths[31];            // 0x93b020
extern int gRadioMusicTracks[12][31];            // 0x939310
extern int gRadioIntroTrackRanges[372][2];       // 0x9398e0
extern int gRadioOutroTrackRanges[372][2];       // 0x93a480
extern int gRadioInitialNewsTracks[12][2];       // 0x938ec0
extern int gRadioCityNewsTracks[12][2];          // 0x938f20
extern int gRadioMissionNewsTracks[12][22];      // 0x93b550
extern int gRadioDefaultBanterTrackRanges[24];   // 0x938f80
extern int gRadioNightBanterTrackRanges[24];     // 0x939100
extern int gRadioWeatherBanterTrackRanges1[24];  // 0x939160
extern int gRadioWeatherBanterTrackRanges2[24];  // 0x9391c0
extern int gRadioWeatherBanterTrackRanges3[24];  // 0x939220
extern int gRadioMorningBanterTrackRanges[24];   // 0x9390a0
extern int gRadioEveningBanterTrackRanges[24];   // 0x939040
