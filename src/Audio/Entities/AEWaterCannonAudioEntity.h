#pragma once
#include "AESound.h"
#include "AEAudioEntity.h"

class CWaterCannon;

// the water cannon's audio entity (src/unit_50e3e0.cpp, unit_50e40c.cpp)
class CAEWaterCannonAudioEntity : public CAEAudioEntity { // vtable 0x8be25c
public:
    void Initialise(CWaterCannon* owner);                                                                                                                 // 0x50e570
    void ClearSplashInfo();                                                                                                                       // 0x50e410
    void SetSplashInfo(CVector position, float magnitude);                                                                                        // 0x50e450
    void UpdateGenericWaterCannonSound(char on, short index, short bank, short sfx, float speed, float volume, CVector position, float distance); // 0x50e480
    void Service();                                                                                                                               // 0x50e5f0

    virtual void UpdateParameters(CAESound* sound, short playPos); // 0x50e3e0 (forgets a finished sound)
    void Func_50e5c0();                                            // 0x50e5c0 (stops the four sounds)
    CAEWaterCannonAudioEntity() { m_bInitialised = 0; }           // inlined into CWaterCannon's constructor (WaterCannon.h)
    ~CAEWaterCannonAudioEntity();                                  // 0x75aea0
    unsigned char m_bInitialised;                                  // +0x7c
    unsigned char m_bSplashInfoEnabled;                            // +0x7d
    CVector m_SplashPosition; // +0x80
    float m_SplashMagnitude;  // +0x8c
    CAESound* m_Sounds[4];    // +0x90 the four sounds (the manager's copies) (gta-reversed, by use)
};
typedef char CAEWaterCannonAudioEntity_size_check[sizeof(CAEWaterCannonAudioEntity) == 0xa0 || sizeof(void*) != 4 ? 1 : -1];
