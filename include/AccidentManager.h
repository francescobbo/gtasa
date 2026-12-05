#pragma once
// names from gta-reversed (CAccidentManager). The 16-entry list at 0xbfc040 is created on first use by
// GetInstance (0x515ab0); the medic tasks (0x67f8f0-0x682ea0) look up an entry and mark it.
#include "Accident.h"
struct CVector;
class CPed;

class CAccidentManager {
public:
    CAccidentManager() {
        for (int i = 0; i < 16; i++) {
            m_Accidents[i].m_pPed = 0;
            m_Accidents[i].m_bIsTreated = 0;
            m_Accidents[i].m_bIsRevived = 0;
        }
    }
    // accidents with a ped whose +0x40 flag 0x100 is clear and both bytes 0
    int GetNumberOfFreeAccidents();                                                                          // 0x515a70
    // the nearest free accident to pos, except `thisOne`; notFlag8000: skip peds with +0x46c flag 0x8000
    CAccident* GetNearestFreeAccidentExceptThisOne(CVector* pos, CAccident* thisOne, char notFlag8000);      // 0x515b40
    CAccident* GetNearestFreeAccident(CVector* pos, int notFlag8000);                                        // 0x515c20 = GetNearestFreeAccidentExceptThisOne(pos, 0, b)
    void ReportAccident(CPed* ped);                                                                          // 0x515a10
    static CAccidentManager* GetInstance();                                                                  // 0x515ab0 the list at 0xbfc040, created on first use
    CAccident m_Accidents[16];                                                                               // +0x0
};
typedef char CAccidentManager_size_check[sizeof(CAccidentManager) == 0x80 || sizeof(void*) != 4 ? 1 : -1];
extern CAccidentManager* gAccidentManager; // 0xbfc040
