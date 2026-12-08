#pragma once
// macOS port (GTA_PORT builds only): the save game records with pointer slots in their 32-bit layout
// (FileRecords32.h). The save code calls these in place of writing or reading the native struct; the 32-bit build
// writes and reads the native structs as they are. Definitions: port/macos/game/save32.cpp.
#ifdef GTA_PORT
class CVehicleSaveStructure;
class CPedSaveStructure;
class CPickup;
class tRadarTrace;
struct CRunningScript;

bool Save32Write(const CVehicleSaveStructure& s);
bool Save32Read(CVehicleSaveStructure& s);
bool Save32Write(const CPedSaveStructure& s);
bool Save32Read(CPedSaveStructure& s);
bool Save32Write(const CPickup& p);
bool Save32Read(CPickup& p);
bool Save32Write(const tRadarTrace& b);
bool Save32Read(tRadarTrace& b);
bool Save32Write(const CRunningScript& s);
bool Save32Read(CRunningScript& s);
#endif
