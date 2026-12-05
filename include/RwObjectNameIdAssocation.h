#pragma once
// One entry of a vehicle / ped frame table (0x917730 per vehicle type, 0x916250 for peds): a frame's
// name, its hierarchy id and the component flags; the tables end with a null name.
// Name and fields from gta-reversed (RwObjectNameIdAssocation), the layout checked against
// CClumpModelInfo::SetFrameIds (0x4cf4c0) and CVehicleModelInfo::SetupComponents_4d31e0.
struct RwObjectNameIdAssocation {
    const char* m_pName;      // +0x0
    unsigned m_dwHierarchyId; // +0x4
    unsigned m_dwFlags;       // +0x8
};
typedef char RwObjectNameIdAssocation_size_check[sizeof(RwObjectNameIdAssocation) == 0xc || sizeof(void*) != 4 ? 1 : -1];
