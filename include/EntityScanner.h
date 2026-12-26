#pragma once
// CEntityScanner and its three subclasses: the 0x50-byte scanners of the ped intelligence (vehicle scanner at
// CPedIntelligence +0xd4, ped scanner at +0x124; an object scanner is built on the stack by 0x622e30).
// Names, class tree and members from RTTI (build/classes.tsv: vtables 0x8b7a50 / 0x8b7aa0 / 0x8b7aa8 / 0x8b7ab0), class names by behaviour.
// Layout from the asm of the methods below: +4 the tick counter (scans when it is 0), +8 its period (16),
// +0xc the 16 entities nearest first, +0x4c the closest one.
// This merges the old per-unit copies CScanner (Scanner.h), CScanner_622, CEntityScanner_622, CEntityScanner_61b.
class CEntity;
class CPed;

class CEntityScanner {
public:
    // the base ctor is inlined everywhere in the original (0x622570, 0x6236b0)
    CEntityScanner() {
        m_counter = 0;
        for (int i = 0; i < 16; i++)
            m_apEntities[i] = 0;
        m_pClosestEntityInRange = 0;
        m_period = 16;
    }
    virtual void ScanForEntitiesInRange(int sectorList, CPed* ped); // 0x61bc40 vtable slot 0; sectorList 0 vehicles, 1 peds, 2 objects (repeat sectors)
    ~CEntityScanner();                                              // 0x622500 sets the base vtable, then Clear
    void Clear();                                             // 0x61bc00 the 16 entities and the closest one released
    int m_counter;                                                  // +0x4
    int m_period;                                                   // +0x8
    CEntity* m_apEntities[16];                                      // +0xc sorted by distance
    CEntity* m_pClosestEntityInRange;                               // +0x4c
};
typedef char CEntityScanner_size_check[sizeof(CEntityScanner) == 0x50 || sizeof(void*) != 4 ? 1 : -1];

class CVehicleScanner : public CEntityScanner {
public:
    ~CVehicleScanner();                      // 0x622560 same body as the base dtor (which of the subclasses owns 0x622560 / 0x6225c0 is not told apart)
    void ScanForVehiclesInRange(CPed* ped);  // 0x61c0a0 a mission ped in a vehicle: that vehicle is the closest one
    CEntity* GetClosestVehicleInRange();     // 0x61c120
};

class CPedScanner : public CEntityScanner {
public:
    ~CPedScanner();                          // 0x6225c0 same
    void ScanForPedsInRange(CPed* ped);      // 0x61c130 (alive peds only)
    CEntity* GetClosestPedInRange();         // 0x61c160
};

class CObjectScanner : public CEntityScanner {
public:
    CObjectScanner();                        // 0x622570
    void ScanForObjectsInRange(CPed* ped);   // 0x61c170
};

// declared for the units that call them (tools/declhome.py --move)
bool Func_61c5c0(CVector* pos, float radius, int modelId, unsigned int attrType, char* scriptName,
                 char checkSpace, void* ignoreFx, void** outFx, CEntity** outEnt); // 0x61c5c0
