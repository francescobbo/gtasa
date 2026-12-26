#pragma once
#include "Pool.h"
#include "Ped.h"
#include "CopPed.h"
#include "Vehicle.h"
#include "Object.h"
#include "Building.h"
#include "Dummy.h"
// The entity pools: one ObjectPool<T> each, one global each (the pool pointers in .data).
// Names of the globals are ours. Each pool exposes a base type but its storage
// must fit the largest derived class: ObjectPool<CPed> uses CCopPed slots through
// ObjectPoolStorage (0x7c4 on x86). The vehicle/object storage types are already
// CVehiclePoolSlot (0xa18) and CCutsceneObject (0x19c). Handle functions are in Pool.h.

#include "VehiclePoolSlot.h" // CVehiclePoolSlot: the vehicle pool's 0xa18-byte slot

#ifdef GetObject
#undef GetObject // the Win32 macro (GetObjectA)
#endif
// Handle <-> pointer helpers of the three entity pools (the same
// order and behaviour: a handle is (slot << 8) + the slot's flags byte). Free functions here, as PoolInstances.cpp
// defines them (a static and a free cdecl function are the same code).
int GetPedRef(CPed* ped);                       // 0x565160
CPed* GetPed(int handle);                       // 0x565190
int GetVehicleRef(CVehicle* v);                 // 0x5651c0
CVehicle* GetVehicle(int handle);               // 0x5651f0
int GetObjectRef(CObject* o);                   // 0x565220
CObject* GetObject(int handle);                 // 0x565250
void MakeSureSlotInObjectPoolIsEmpty(int slot); // 0x565280

extern ObjectPool<CPed>* gPedPool;              // 0xc018a8
extern ObjectPool<CVehiclePoolSlot>* gVehiclePool; // 0xc018ac
extern ObjectPool<CBuilding>* gBuildingPool;     // 0xc018b0 (0x38-byte slots)
extern ObjectPool<CCutsceneObject>* gObjectPool; // 0xc018b4
extern ObjectPool<CDummy>* gDummyPool;           // 0xc018b8 (0x38-byte slots)

// declared for the units that call them (tools/declhome.py --move)
class CPtrNode;
void CheckPoolsEmpty();                    // 0x567550
void InitialisePools(); // 0x566000
void ShutDownPools();               // 0x567600

// declared for the units that call them (tools/declhome.py --move)
CPtrNode* PtrNodeSingleAlloc(size_t); // 0x567e30
void PtrNodeSingleFree(CPtrNode* n);              // 0x567e40
