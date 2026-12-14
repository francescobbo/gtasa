#pragma once
// Shared declarations used by audio. Game and SDK objects retain their external ownership;
// speech state storage is defined in AEPedSpeechAudioEntity.cpp. Scalar signed views stay explicit at use sites.
#include <windows.h>

class CPed;

extern short gGenBanks[212];                  // 0x91f908
extern unsigned char gGenSfx[0x67][0xd1][2]; // 0x91fab0 103 rows: phrase > 0x67 guard in GetSpeechSfx (count = guard, gap to gVoicesEmg 43056 bytes = 103 rows)
extern char gVoicesEmg[46][0x14];            // 0x92a2e0
extern short gEmgBanks_92a678[76];                  // 0x92a678
extern short gEmgSfx[0x22][0x2e][2];       // 0x92a710 34 rows: gap to gVoicesPlayer exact (6256 = 34 * 184); guard phrase > 0x22
extern char gVoicesPlayer[20][0x14];         // 0x92bf80
extern short gPlayerBanks[20];               // 0x92c110
extern short gPlayerSfx[0x6f][0x14][2];    // 0x92c138 111 rows: guard phrase > 0x6f; gap to gVoicesGang exact (8880 = 111 * 80)
extern char gVoicesGang[52][0x14];           // 0x92e3e8
extern short gGangBanks[52];                 // 0x92e7f8
extern short gGangSfx[0x70][0x34][2];      // 0x92e860 112 rows: guard phrase > 0x70; gap to gVoicesGfd exact (23296 = 112 * 208)
extern char gVoicesGfd[18][0x14];            // 0x934360
extern short gGfdSfx[0x78][0x12][2];       // 0x9344c8 120 rows: guard phrase > 0x78; gap to gSpecialBanks exact (8640 = 120 * 72)
extern short gSpecialBanks_936688[4];              // 0x936688
extern short gSpecialSfx_936690[22][3][2];        // 0x936690 22 rows: gap to gSpeechModelNames exact (264 = 22 * 12)
extern char gSpeechModelNames_936798[0x2d][0x14]; // 0x936798
extern unsigned short gSpeechRows_936c38[360][8]; // 0x936c38 360 rows: gap to gPlayerSpeechVolumeBoost exact (5760 = 360 * 16)
extern float gPlayerSpeechVolumeBoost;          // 0x9382b8
extern float gSpeechDefaultVolume;              // 0x9382bc
extern float gSpeechRollOffWithRadioDriver;     // 0x9382c0
extern float gSpeechRollOffWithoutRadioDriver;  // 0x9382c4
extern const char* gPedVoiceTypes[6];      // 0x9382d8
extern float gPedlessSpeechRollOffFactor;       // 0x938304
extern float gPedlessSpeechVolume;              // 0x938308
extern float g_bf09f0;                            // 0xbf09f0
extern float g_bf09fc;                            // 0xbf09fc
extern float g_bf0a00;                            // 0xbf0a00
extern float g_bf0a0c;                            // 0xbf0a0c
extern short gCJWellDressed;                            // 0xbf0a10
extern char gPedSpeechPlaying;                    // 0xbf0a12
extern char gAPlayerSpeaking;                             // 0xbf0a13
extern short gCJFat;                            // 0xbf0a14
extern char gAllSpeechDisabled;                             // 0xbf0a16
extern char gPlayerConversationHappening;                             // 0xbf0a17
extern short gCJGangBanging;                            // 0xbf0a18
extern char gPedConversationHappening;                             // 0xbf0a1a
extern short gCJBasicMood;                            // 0xbf0a1c
extern int gCJMoodOverrideTime;                              // 0xbf0a20
extern short gConversationExchanges;              // 0xbf0a24
extern short gConversationLines[4][2];            // 0xbf0a28
extern CPed* gPlayerConversationPed;                            // 0xbf0a38
extern short gConversationPedSlot2;      // 0xbf0a3c
extern short gConversationPedSlot1;       // 0xbf0a40
extern short gNextSpeechSlot;                            // 0xbf0a4c
extern short gPhraseMemory[0x96][2];       // 0xbf0a50
extern int gGlobalSpeechContextNextPlayTime[0x168];                       // 0xbf0ca8
extern int g_bf1248;                              // 0xbf1248

extern float gSpeech_9382c8; // 0x9382c8
extern float gSpeech_9382cc; // 0x9382cc
extern float gSpeech_9382d0; // 0x9382d0
extern float gSpeech_9382d4; // 0x9382d4
extern float gSpeech_9382f0; // 0x9382f0
extern float gSpeech_9382f4; // 0x9382f4
extern float gSpeech_9382f8; // 0x9382f8
extern float gSpeech_9382fc; // 0x9382fc
extern float gSpeech_938300; // 0x938300
extern float g_bf124c;       // 0xbf124c
extern float g_bf1250;       // 0xbf1250
extern CPed* gConversationPed2;       // 0xbf0a44
extern CPed* gConversationPed1;       // 0xbf0a48
