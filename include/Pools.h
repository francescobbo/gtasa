#pragma once
#include "Pool.h"
#include "Ped.h"
#include "Vehicle.h"
#include "Object.h"
#include "Building.h"
#include "Dummy.h"
// The entity pools: one ObjectPool<T> each, one global each (the pool pointers in .data).
// Names of the globals are ours; the element types follow gta-reversed (CPools::ms_pPedPool is a
// CPool<CPed, CPlayerPed>, ms_pVehiclePool a CPool<CVehicle, CHeli>, ms_pObjectPool a
// CPool<CObject, CCutsceneObject>): the slot is the size of the largest class, so the element type here
// has that size (0x7c4 ped, 0xa18 vehicle, 0x19c object). The pool has no vtable; its handle functions
// (GetAtRef/GetRef) are in Pool.h.

// A vehicle pool slot: 0xa18 bytes (the pool's stride at 0x4049b0, 0x71cf20, ...); no vehicle class
// of that size is declared (CVehicle is 0x5a0).
struct CVehiclePoolSlot : CVehicle {
    char slotEnd[0xa18 - 0x5a0];
};

#ifdef GetObject
#undef GetObject // the Win32 macro (GetObjectA); the name is gta-reversed's
#endif
// Handle <-> pointer helpers of the three entity pools (names from gta-reversed's CPools; the same order
// and behaviour: a handle is (slot << 8) + the slot's flags byte).
class CPools {
public:
    static int GetPedRef(CPed* ped);                // 0x565160
    static CPed* GetPed(int handle);                // 0x565190
    static int GetVehicleRef(CVehicle* vehicle);    // 0x5651c0
    static CVehicle* GetVehicle(int handle);        // 0x5651f0
    static int GetObjectRef(CObject* object);       // 0x565220
    static CObject* GetObject(int handle);          // 0x565250
    static void MakeSureSlotInObjectPoolIsEmpty(int slot); // 0x565280
};

extern ObjectPool<CPed>* gPedPool;              // 0xc018a8
extern ObjectPool<CVehiclePoolSlot>* gVehiclePool; // 0xc018ac
extern ObjectPool<CBuilding>* gBuildingPool;     // 0xc018b0 (0x38-byte slots)
extern ObjectPool<CCutsceneObject>* gObjectPool; // 0xc018b4
extern ObjectPool<CDummy>* gDummyPool;           // 0xc018b8 (0x38-byte slots)
