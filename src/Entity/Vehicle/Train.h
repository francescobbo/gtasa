#pragma once
// CTrain (was local to src/Entity/Vehicle/Train.cpp). Layout: ctor 0x706300 + ProcessControl; member names after
// gta-reversed Train.h, paired by offset.
#include "Vehicle.h"
#include "Door.h"

struct RwFrame;

class CTrain : public CVehicle { // vtable 0x8bd524
public:
    // Static members: class and names from the Android symbols (addresses at the definitions).
    static int GenTrain_Track; // 0xcb91b0
    static unsigned int GenTrain_TrainConfig; // 0xcb91b4
    static bool GenTrain_Direction; // 0xcb91b8
    static int GenTrain_GenerationNode; // 0xcb91bc
    static int GenTrain_Status; // 0xcb91c0

    CTrain(int model, int createdBy);        // 0x706300
    ~CTrain();                               // 0x7056e0
    virtual void SetModelIndex(int id);      // 0x705780 (slot 5; was CTypedBulkView_7056e0::Func_705780)
    float GetDooorAngleOpenRatioU32(int a0); // 0x705bb0
    void ProcessControl();
    void Render();
    bool IsRoomForPedToLeaveCar(int a0, int a1);
    __declspec(noinline) bool FindMaximumSpeedToStopAtStations(float* maxSpeed); // 0x705e30 the usable speed near a station
    void FindPositionOnTrackFromCoors(); // 0x706f90 (the train placed on its track)
    void AddNearbyPedAsRandomPassenger();                                              // 0x708510
    void OpenDoor(CPed* ped, int component, int door, float openRatio, bool playSound);          // 0x7066c0 (slot 27)
    void PreRender();
    float GetDooorAngleOpenRatio(int idx); // 0x705c60 (slot 30) the door ratio of m_aDoors[idx] (returned in st0)
    void Teleport(CVector pos, char a3); // 0x7074e0 (slot 14)
    __declspec(noinline) bool IsInTunnel(); // 0x706660 (the vertical line test from the train's position; was CNextBulkView_7056e0)
    // Fields from the ctor 0x706300 / ProcessControl; names after gta-reversed Train.h (paired by offset). CVehicle is 0x5a0 long.
    unsigned short m_nNodeIndex; // +0x5a0
    char pad_5a2[2];
    float m_fTrainSpeed;          // +0x5a4
    float m_fCurrentRailDistance; // +0x5a8
    float m_fLength;              // +0x5ac
    float m_fTrainGas;            // +0x5b0
    float m_fTrainBrake;          // +0x5b4
    union {
        struct {
            unsigned short b01 : 1;
            unsigned short bStoppedAtStation : 1;
            unsigned short bPassengersCanEnterAndLeave : 1;
            unsigned short bIsFrontCarriage : 1;
            unsigned short bIsLastCarriage : 1;
            unsigned short bMissionTrain : 1;
            unsigned short bClockwiseDirection : 1;
            unsigned short bStopsAtStations : 1;
            unsigned short bNotOnARailRoad : 1;
            unsigned short bForceSlowDown : 1;
            unsigned short bIsStreakModel : 1;
        } trainFlags; // +0x5b8
        struct {
            char field_5b8; // +0x5b8 low flag byte
            char field_5b9; // +0x5b9 high flag byte
        };
        unsigned short m_nTrainFlags; // +0x5b8
    };
    char pad_5ba[2];
    unsigned m_nTimeWhenStoppedAtStation; // +0x5bc
    char m_nTrackId;                      // +0x5c0
    char pad_5c1[3];
    unsigned m_nTimeWhenCreated;       // +0x5c4
    short field_5c8;                   // +0x5c8
    char m_nPassengersGenerationState; // +0x5ca
    unsigned char m_nPassengerCounts;  // +0x5cb low nibble: to leave, high nibble: to enter
    CPed* m_pTemporaryPassenger;       // +0x5cc the ped made by 0x706b10 (a registered reference; was int)
    CTrain* m_pPrevCarriage;           // +0x5d0
    CTrain* m_pNextCarriage;           // +0x5d4
    CDoor m_aDoors[6];            // +0x5d8 (memset 0x90 in the ctor)
    RwFrame* m_aTrainNodes[17];        // +0x668 (memset 0x44 in the ctor, cleared in SetModelIndex)
};
// CVehicle is 0x5a0 long; the ctor memsets m_aTrainNodes (0x44 bytes at +0x668), so the class ends at +0x6ac.
typedef char CTrain_size_check[sizeof(CTrain) == 0x6ac || sizeof(void*) != 4 ? 1 : -1];

// Defined in Train.cpp
extern float gGameAccelerationConstX10_Train1; // 0xcb919c

// declared for the units that call them (tools/declhome.py --move)
extern float gTrackLengths[4];                                    // 0xcb91a0
extern char gTrain;                                               // 0xcb91b9
extern float gFloatTable[6];                              // 0xcb91e8
void CreateMissionTrain(CVector p, bool dir, int config, CTrain** out, CTrain** last, int node, int track, bool b); // 0x7078c0
void DisableRandomTrains(char a0);                                                                                          // 0x706060
CTrain* FindCaboose(CTrain* param_1);                                                                                                         // 0x706150 end of the +0x5d4 chain (the definition says void, eax holds it)
CEntity* FindNearestTrain(CVector pos, int a1); // 0x7073a0 (CTrain's unit) the nearest train to pos
void InitTrains();                         // 0x7077a0
char IsNextStationAllowed(CTrain* v);                                                          // 0x7075a0
void MarkPlaybackArea(CVector pos, float radius, CPhysical* vehicle, bool onlyVehicles); // 0x706960 (Train.cpp)
void ReleaseMissionTrains();                                                                                                                       // 0x706e20
void ReleaseOneMissionTrain(class CTrain* param_1);                                                         // 0x7060b0
void RemoveAllTrains();                                                                                                                       // 0x706d60
void RemoveMissionTrains();                                                                                                 // 0x706ce0 (over the vehicle pool)
void RemoveOneMissionTrain(class CTrain* p);                                                               // 0x706070
void SetTrainCruiseSpeed(CVehicle* train, float v);                                                                             // 0x706120 byte +0x3d0
void SetTrainPosition(class CTrain* param_1, CVector pos);                                         // 0x707480
void SetTrainSpeed(CTrain* p0, float a1);                                                                             // 0x7060e0
void ShutdownTrains();                        // 0x705b50
void SkipToNextAllowedStation(CTrain* v);                                               // 0x707630
void UpdateTrains();                             // 0x705b80
