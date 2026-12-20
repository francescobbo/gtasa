#pragma once
#include "AESound.h"
#include "AEAudioEntity.h"

// the police scanner (one per player info, at its +0x21c); its state is static (0xbf1300..0xbf1360,
// src/AEPoliceScannerAudioEntity.cpp)
class CAEPoliceScannerAudioEntity : public CAEAudioEntity { // vtable 0x8a9000
public:
    static unsigned s_nPlaybackStartTime; // 0xbf1318 (name: Android CAEPoliceScannerAudioEntity::s_nPlaybackStartTime)
    static unsigned s_nAbortPlaybackTime; // 0xbf1314 (name: Android CAEPoliceScannerAudioEntity::s_nAbortPlaybackTime)
    static short s_nSectionPlaying; // 0xbf1310 (name: Android CAEPoliceScannerAudioEntity::s_nSectionPlaying)
    static CAESound* s_pSound; // 0xbf130c (name: Android CAEPoliceScannerAudioEntity::s_pSound)
    static char s_bStoppingScanner; // 0xbf1308 (name: Android CAEPoliceScannerAudioEntity::s_bStoppingScanner)
    ~CAEPoliceScannerAudioEntity();                                // 0x4f2090 stops a report it started
    virtual void UpdateParameters(CAESound* sound, short playPos); // 0x4f2820 the report's sounds, one after the other
    void PrepSlots();                                              // 0x4f1e40 name: gta-reversed CAEPoliceScannerAudioEntity::PrepSlots (this unused)
    void PlayPoliceScannerDialogue(short* a, short* b);            // 0x4f2160 starts a report of the two 5-sound lists
    void PlayNextDialogueSound();                                  // 0x4f21f0
    void AddAudioEvent_4f2460(int ev, int crime, CVector* pos);    // 0x4f2460 a crime report (event 0xa4) at pos
    static void EnableScanner();                                   // 0x4f2040
    static void StopScanner(int stopNow);                          // 0x4f2050
    static void Reset();                                           // 0x4f2120
    static void DisableScanner(char a0, int a1);                   // 0x4f2420
    static void Service();                                         // 0x4f28c0
};
typedef char CAEPoliceScannerAudioEntity_size_check[sizeof(CAEPoliceScannerAudioEntity) == 0x7c || sizeof(void*) != 4 ? 1 : -1];
