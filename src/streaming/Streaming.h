#pragma once
// Declarations of Streaming.cpp's free functions that other units call.

void RequestFile(int id, unsigned pos, int size, int img, int flags); // 0x40a520
void LoadAllRequestedModels(bool onlyPriority);               // 0x40fc00 loads everything requested (or only the priority requests)

// Defined in Streaming.cpp
int RandomRange(int lo, int hi); // 0x407320
int GetLoadedCopPed(); // 0x407ea0 (model of a cop for the current zone)
__declspec(noinline) void RequestModel(int id, int flags); // 0x408b00
void StreamingRemoveModel(int model); // 0x408cd0
__declspec(noinline) void SetModelIsDeletable(int id); // 0x40a060
void SetModelTxdIsDeletable(int id); // 0x40a0c0
void ClearModelFlag4(int id); // 0x40a130
void StreamingLoadScene(float* pos); // 0x40fd60
extern unsigned short MI_HARVESTERBODYPART1; // 0x93ff6c
extern bool gStreamHarvesterModelsThisFrame; // 0x95c4ce

// More of Streaming.cpp's functions (the streaming units call them)
class CIdList;
struct CVector;
__declspec(noinline) void RequestAnim(int block, int flags); // 0x4072c0
__declspec(noinline) void RequestTxd(int slot, int flags); // 0x4072a0
__declspec(noinline) bool IsCarModelNeededInCurrentZone(unsigned model); // 0x408080
__declspec(noinline) void* GetTxdOfSlot(int slot); // 0x4086a0
__declspec(noinline) bool RemoveLeastUsedModel(int flags); // 0x40e1a0
void DeleteRwObjectsBehindCamera(int limit); // 0x40e940
bool ProcessLoadingChannel(int ch); // 0x40f330
void RemoveCarModel(int id); // 0x4083f0
bool AddToLoadedVehiclesList(int id); // 0x408300
bool RemoveLoadedVehicle(); // 0x40d220
void RemoveTxdAndModels(int slot); // 0x40d380
void AddLodsToRequestList(CVector* pos, int flags); // 0x40d730
void AddModelsToRequestList(float* pos, int flags); // 0x40e5a0
void RequestModelStream(int ch); // 0x40dd60
void MakeSpaceFor(unsigned bytes); // 0x40f2e0
void StreamOneNewCar(); // 0x40c4a0
void StreamGangs(CVector* unused); // 0x40b630
void StreamZonePeds(CVector* unused); // 0x40b0e0
void ResortCarLists(); // 0x40bc10
bool IsPlayerVehicleFast(); // 0x408210

// Globals owned by Streaming.cpp (CStreaming's statics in the Android sources)
extern int gNumRequests; // 0x95c89c ms_numModelsRequested
extern int gPedModelSlots[8]; // 0x95c7e8 ms_pedsLoaded
extern int gNumPedModels; // 0x95c79c ms_numPedsLoaded
extern int gCurrentZoneType; // 0x95c808 ms_currentZoneType
extern CIdList gLoadedVehicles; // 0x95c80c ms_vehiclesLoaded
extern int gDesiredNumVehiclesLoaded; // 0x914078
extern bool gBoatsNeeded; // 0x9dd098 m_bBoatsNeeded
extern bool gEnableRequestListPurge; // 0x95c4cf ms_bEnableRequestListPurge
extern bool gbForceLayerRead; // 0x9dd0a0
extern char gLoadingPriority; // 0xc07783 CRenderer::m_loadingPriority
extern int gZonesCurrLevel; // 0xc3099c CTheZones::m_CurrLevel
extern char gCutsceneProcessing; // 0xbd6f3e CCutsceneMgr::ms_cutsceneProcessing
extern char gPopulationEnabled; // 0x91407c
extern int gCopCarList[5]; // 0x914080
extern int gCopList[5]; // 0x914094
extern bool gGenerateCopsOnBikes; // 0x9dd09a
extern char gDisableCopsOnBikes; // 0x9dd09b
extern CIdList gAppropriateCars; // 0xc9bd50
extern CIdList gSpecialCars; // 0xc9bcf0
extern CIdList gInappropriateCars; // 0xc9bd20
void RequestVehicleUpgrade(int id, int flags); // 0x409010
int GetLoadedCopCar(int noFifth); // 0x407ef0
bool AnySpecialCarFlag(); // 0x4075e0
int GetDefaultCabDriverModel(); // 0x408000
int GetDefaultMedicModel(); // 0x407fc0
int GetDefaultFiremanModel(); // 0x407fe0
int IsModelLoadedAndListed(int id); // 0x408270
extern int gGroupCursor[18]; // 0x95c7a0 next model per group kind
bool StreamAmbulanceAndMedic(char load); // 0x40a780
bool StreamFireEngineAndFireman(char load); // 0x40ac30
int GetDefaultAmbulanceModel(); // 0x407fd0
int GetDefaultFireEngineModel(); // 0x408070
