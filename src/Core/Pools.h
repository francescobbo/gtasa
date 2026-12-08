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

#include "VehiclePoolSlot.h" // CVehiclePoolSlot: the vehicle pool's 0xa18-byte slot

#ifdef GetObject
#undef GetObject // the Win32 macro (GetObjectA); the name is gta-reversed's
#endif
// Handle <-> pointer helpers of the three entity pools (names from gta-reversed's CPools statics; the same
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
