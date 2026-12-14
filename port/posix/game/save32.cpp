// macOS port: the save game records with pointer slots, read and written in the original's 32-bit layout
// (include/FileRecords32.h), so a 64-bit build loads the PC game's saves and writes saves it can load.
//
// The save code (src/save/SaveGame.cpp, the `file32` sites) calls these in place of reading or writing the native
// struct. A pointer slot is written as the low 4 bytes of the native pointer, as the 32-bit game writes its pointer;
// it is read back as that number in the native slot. Each loader then clears or rebuilds the slot as the original
// does (see the field comments in FileRecords32.h): no address crosses a save.
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "FileRecords32.h"
#include "FileRecords32Save.h"
#include "VehicleSaveStructure.h"
#include "PedSaveStructure.h"
#include "Pickup.h"
#include "RadarTrace.h"
#include "RunningScript.h"

bool Func_5eccb0(void* data, int size);  // 0x5eccb0: appends to the save buffer
bool LoadDataFromWorkBuffer(void* data, int size);  // 0x5ecd30: takes from the load buffer

namespace {

uint32_t Low32(const void* p) { return (uint32_t)(uintptr_t)p; }
template <class T> T* FromLow32(uint32_t v) { return (T*)(uintptr_t)v; }

// a run of fields that has the same layout in both: [first, last] of the native struct to [dst, dst + n)
#define RUN_SIZE(T, first, last) (offsetof(T, last) + sizeof(((T*)0)->last) - offsetof(T, first))

void MatrixTo32(const CMatrix& m, CMatrix_File32& f) {
    memcpy(&f, &m, 0x40);  // right .. field_3c: floats and unsigned
    f.m_attached_slot = Low32(m.m_attached);
    f.m_ownsAttached = m.m_ownsAttached;
}
void MatrixFrom32(const CMatrix_File32& f, CMatrix& m) {
    memcpy(&m, &f, 0x40);
    m.m_attached = FromLow32<RwMatrix>(f.m_attached_slot);
    m.m_ownsAttached = f.m_ownsAttached;
}

const size_t kVehicleTail = RUN_SIZE(CVehicleSaveStructure, pad_48, m_nVehicleLowerFlags);
typedef char vehicle_tail_check[kVehicleTail == sizeof(CVehicleSaveStructure_File32) - offsetof(CVehicleSaveStructure_File32, pad_48) ? 1 : -1];

void WeaponTo32(const CWeapon& w, CWeapon_File32& f) {
    memcpy(&f, &w, 0x16);  // type .. field_14
    f.pad_16 = 0;
    memcpy(&f.pad_16, (const char*)&w + 0x16, 2);
    f.m_pFxSystem_slot = Low32(w.m_pFxSystem);
}
void WeaponFrom32(const CWeapon_File32& f, CWeapon& w) {
    memcpy(&w, &f, 0x18);
    w.m_pFxSystem = FromLow32<CFxSystem>(f.m_pFxSystem_slot);
}

const size_t kPedHead = RUN_SIZE(CPedSaveStructure, m_pos, m_Armour);
const size_t kPedTail = RUN_SIZE(CPedSaveStructure, m_CreatedBy, pad_18a);
typedef char ped_head_check[kPedHead == offsetof(CPedSaveStructure_File32, m_weapons) ? 1 : -1];
typedef char ped_tail_check[kPedTail == sizeof(CPedSaveStructure_File32) - offsetof(CPedSaveStructure_File32, m_CreatedBy) ? 1 : -1];

const size_t kPickupTail = RUN_SIZE(CPickup, m_nAmmo, pad_1e);
typedef char pickup_tail_check[kPickupTail == sizeof(CPickup_File32) - offsetof(CPickup_File32, m_nAmmo) ? 1 : -1];

const size_t kBlipHead = RUN_SIZE(tRadarTrace, m_nColour, pad_1e);
const size_t kBlipTail = RUN_SIZE(tRadarTrace, m_nBlipSprite, pad_27);
typedef char blip_head_check[kBlipHead == offsetof(tRadarTrace_File32, m_entryExit_slot) ? 1 : -1];
typedef char blip_tail_check[kBlipTail == sizeof(tRadarTrace_File32) - offsetof(tRadarTrace_File32, m_nBlipSprite) ? 1 : -1];

const size_t kScriptTail = RUN_SIZE(CRunningScript, sp, pad_dd);
typedef char script_tail_check[kScriptTail == sizeof(CRunningScript_File32) - offsetof(CRunningScript_File32, sp) ? 1 : -1];

} // namespace

bool Save32Write(const CVehicleSaveStructure& s) {
    CVehicleSaveStructure_File32 f;
    MatrixTo32(s.m_matrix, f.m_matrix);
    memcpy(&f.pad_48, &s.pad_48, kVehicleTail);
    return Func_5eccb0(&f, sizeof f);
}
bool Save32Read(CVehicleSaveStructure& s) {
    CVehicleSaveStructure_File32 f;
    if (!LoadDataFromWorkBuffer(&f, sizeof f)) return false;
    MatrixFrom32(f.m_matrix, s.m_matrix);
    memcpy(&s.pad_48, &f.pad_48, kVehicleTail);
    return true;
}

bool Save32Write(const CPedSaveStructure& s) {
    CPedSaveStructure_File32 f;
    memcpy(&f, &s.m_pos, kPedHead);
    for (int i = 0; i < 13; i++) WeaponTo32(s.m_weapons[i], f.m_weapons[i]);
    memcpy(&f.m_CreatedBy, &s.m_CreatedBy, kPedTail);
    return Func_5eccb0(&f, sizeof f);
}
bool Save32Read(CPedSaveStructure& s) {
    CPedSaveStructure_File32 f;
    if (!LoadDataFromWorkBuffer(&f, sizeof f)) return false;
    memcpy(&s.m_pos, &f, kPedHead);
    for (int i = 0; i < 13; i++) WeaponFrom32(f.m_weapons[i], s.m_weapons[i]);
    memcpy(&s.m_CreatedBy, &f.m_CreatedBy, kPedTail);
    return true;
}

bool Save32Write(const CPickup& p) {
    CPickup_File32 f;
    f.m_fRevenueValue = p.m_fRevenueValue;
    f.m_pObject_slot = Low32(p.m_pObject);
    memcpy(&f.m_nAmmo, &p.m_nAmmo, kPickupTail);
    return Func_5eccb0(&f, sizeof f);
}
bool Save32Read(CPickup& p) {
    CPickup_File32 f;
    if (!LoadDataFromWorkBuffer(&f, sizeof f)) return false;
    p.m_fRevenueValue = f.m_fRevenueValue;
    p.m_pObject = FromLow32<CObject>(f.m_pObject_slot);
    memcpy(&p.m_nAmmo, &f.m_nAmmo, kPickupTail);
    return true;
}

bool Save32Write(const tRadarTrace& b) {
    tRadarTrace_File32 f;
    memcpy(&f, &b, kBlipHead);
    f.m_entryExit_slot = Low32(b.m_entryExit);  // the pool index + 1 while saving (0x5f1580)
    memcpy(&f.m_nBlipSprite, &b.m_nBlipSprite, kBlipTail);
    return Func_5eccb0(&f, sizeof f);
}
bool Save32Read(tRadarTrace& b) {
    tRadarTrace_File32 f;
    if (!LoadDataFromWorkBuffer(&f, sizeof f)) return false;
    memcpy(&b, &f, kBlipHead);
    b.m_entryExit = FromLow32<CEntryExit>(f.m_entryExit_slot);
    memcpy(&b.m_nBlipSprite, &f.m_nBlipSprite, kBlipTail);
    return true;
}

bool Save32Write(const CRunningScript& s) {
    CRunningScript_File32 f;
    f.next_slot = Low32(s.next);
    f.prev_slot = Low32(s.prev);
    memcpy(f.name, s.name, sizeof f.name);
    f.base_slot = Low32(s.base);
    f.ip_slot = Low32(s.ip);
    for (int i = 0; i < 8; i++) f.stack_slot[i] = Low32(s.stack[i]);
    memcpy(&f.sp, &s.sp, kScriptTail);
    return Func_5eccb0(&f, sizeof f);
}
bool Save32Read(CRunningScript& s) {
    CRunningScript_File32 f;
    if (!LoadDataFromWorkBuffer(&f, sizeof f)) return false;
    s.next = FromLow32<CRunningScript>(f.next_slot);  // the loader puts its own links back
    s.prev = FromLow32<CRunningScript>(f.prev_slot);
    memcpy(s.name, f.name, sizeof f.name);
    s.base = FromLow32<char>(f.base_slot);  // 0 for every saved script (see FileRecords32.h)
    s.ip = FromLow32<char>(f.ip_slot);      // the loader replaces ip and stack from the offsets after the record
    for (int i = 0; i < 8; i++) s.stack[i] = FromLow32<char>(f.stack_slot[i]);
    memcpy(&s.sp, &f.sp, kScriptTail);
    return true;
}
