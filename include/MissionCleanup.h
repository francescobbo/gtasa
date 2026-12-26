#pragma once
// CMissionCleanup: shared class of the units' copies CMissionCleanup_46a, CMissionCleanup_46d, CMissionCleanup_46e2, CMissionCleanup_9a2, CMissionCleanup_b3 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CMissionCleanup {
public:
    struct Entry {
        char type;
        int handle;
    } e[0x4b]; // +0x0 (type, handle) of every entity a mission registered
    CMissionCleanup() { // 0x899620 clears all entries, leaving count in zero-initialized storage
        for (unsigned short i = 0; i < 75; i++) {
            e[i].type = 0;
            e[i].handle = 0;
        }
    }
    unsigned char count; // +0x258 number of used entries (0x468700 / 0x46a570)
    void CheckCollisionLoaded();        // 0x46a3a0 (Scripts/RunningScript.cpp)
    void Process();                   // 0x46d390  (from PlacedSlotParams.cpp)
    void Remove(int handle, char type); // 0x46a570  (from TheScripts.cpp)
    void Add(int handle, char type);    // 0x468700  (from TheScripts.cpp)
};
extern CMissionCleanup MissionCleanUp; // 0xb081a8 (the object: 75 entries, then the count at 0xb08400)

// declared for the units that call them (tools/declhome.py --move)
extern char gEnableCraneRelease;                                                                                           // 0xabb9fb
extern int gForcedCarModel;                                                                    // 0xabbe10
extern char gHideAllFrontEndMapBlips; // 0xabbe21
extern char gRadarShowBlipOnAllLevels; // 0xabbe22
extern char gRadarZoomValue; // 0xabbe23
extern char gRiotIntensity; // 0xabbe25
extern char gPlayerHasMetDebbieHarry; // 0xabbe26
extern int gStoreVehicleIndex;
extern char gStoreVehicleWasRandom;
