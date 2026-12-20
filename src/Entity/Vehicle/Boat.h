#pragma once
// CBoat (vtable 0x8bcab4, RTTI). Was local to Boat.cpp. Layout: only what matched code proves; see Vehicle.h.
// Fields seen in the ctor 0x6f3a90 / SetModelIndex 0x6f2220 (not named yet): +0x5b0..0x5dc zeroed block (RW frame data),
// +0x5e0..0x62c, +0x63c..0x64c, +0x748..0x7c8. No sizeof check: the only size seen is the vehicle pool's shared slot
// size 0x7e8 (operator new 0x71d270 push 0x7e8 at the ctor's callers), not CBoat's own.
#include "Vehicle.h"
#include "Door.h"

class CBoat : public CVehicle {
public:
    // Fields: offsets from the ctor 0x6f3a90 / SetModelIndex 0x6f2220 stores, names after gta-reversed Boat.h (paired by offset).
    float m_Scan;               // +0x5a0
    float m_EngineSpeed;        // +0x5a4
    float m_PropellerAngle;     // +0x5a8
    unsigned char m_nBoatFlags; // +0x5ac |= 7 in the ctor (in water, engine in water, anchored)
    char pad_5ad[3];
    RwFrame* m_BoatNodes[12];     // +0x5b0 (RW frame data, zeroed and filled by BikeClumpNodes)
    CDoor m_BoatDoor;            // +0x5e0 (float, float, short, byte as in CDoor)
    tBoatHandlingData* m_BoatHandling;      // +0x5f8
    float m_LockedHeading;       // +0x5fc
    int m_NextTalkTimer;         // +0x600
    int m_TimeOfLastParticle;    // +0x604
    float m_BlowUpTimer;         // +0x608
    CEntity* m_pKiller;          // +0x60c the entity it collided with as its health reached 0; blamed by BlowUpCar (by use)
    CVector field_610;           // +0x610 zeroed in the ctor; the door's previous-move vector (PreRender: CDoor::Process arg 2)
    CVector field_61c;           // +0x61c zeroed in the ctor; the door's previous-turn vector (CDoor::Process arg 3)
    class CFxSystem* field_628[2]; // +0x628 killed in the dtor 0x6f0fc0 (CFxSystem::Kill), cleared in the ctor
    CVector field_630;          // +0x630 three floats stored from one vector (ProcessBoatControl 0x715e30, the buoyancy vector); no name yet
    unsigned char m_CurrentField; // +0x63c
    unsigned char m_PadNum;       // +0x63d
    char pad_63e[2];
    float m_PrevVolume;             // +0x640
    unsigned short m_NumWakeCoords; // +0x644
    char pad_646[0x2];
    float m_WakeCoords[32][2]; // +0x648 wake samples (x, y); [0] set by AddWakePoint, shifted up one entry per new sample (0x6f3640)
    float m_WakePtCounters[32];                                // +0x748..0x7c8 zeroed in the ctor, read as float (Func_6f1e60)
    unsigned char m_WakeFlags[32];                             // +0x7c8 flag byte of each wake sample (set by AddWakePoint; ends at the 0x7e8 slot size)
    CBoat(int model, int createdBy);                           // 0x6f3a90
    ~CBoat();                                                  // 0x6f0fc0 (deleting destructor 0x6f21f0)
    virtual void SetModelIndex(int id);                        // 0x6f2220 (slot 5)
    virtual void Teleport(CVector pos, char a3); // 0x6f31d0 (slot 14)
    bool IsComponentPresent(int a0);
    void ProcessOpenDoor(CPed* a0, int a1, int a2, int a3, float a4);
    virtual void PreRender();                                      // 0x6f2270 (slot 17)
    virtual void Render();                                         // 0x6f1230 (slot 18)
    void AddWakePoint(float a0, float a1, float a2);                // 0x6f3640 (wake sample; called from 0x71659f, not a vtable slot) (gta-reversed, by behaviour)
    virtual void ProcessControlInputs(int a0);                     // 0x6f1a00 (slot 24)
    virtual void ProcessControl();                                 // 0x6f2860 (slot 10)
    void AdjustRudderAngle(const bool* increase);                                   // 0x6f1dc0
    void DisplayHandlingData();                                            // 0x6f1d60 (debug text: thrust and rudder angle) (gta-reversed, by behaviour)
    void PruneWakeTrail();                                         // 0x6f1e00 (the wake point counters: first free slot, the others counted down) (gta-reversed, by behaviour)
    virtual void GetComponentWorldPosition(int node, CVector* out); // 0x6f11f0 (slot 25; the position of a boat node's frame)
    virtual void BlowUpCar(CEntity* damager, bool noEffect);                        // 0x6f3290 (slot 41; draft: the explode / bomb path)
};
extern float gWakeLifetime; // 0x94a624 (defined in Boat.cpp)
extern float gWakeCounterScale; // 0xca8968 = 1.2 / gWakeLifetime (dynamic initialiser, Buoyancy.cpp)
extern CVehicle* gNearBoats[4]; // 0xca8944 (the boats near the camera, set by FillBoatList; Boat.cpp)
void FillBoatList(); // 0x6f3810 (name: Android CBoat::FillBoatList: collects the boats near the camera into gNearBoats)

// declared for the units that call them (tools/declhome.py --move)
extern float g_94a628;           // 0x94a628
extern float g_94a62c;           // 0x94a62c
