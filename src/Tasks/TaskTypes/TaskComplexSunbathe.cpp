// 0x654296-0x654510: trivial virtual overrides.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Task.h"
#include "AnimManager.h"
#include "tasks/TaskComplexClasses.h"
#include "Event.h"
#include "PlayerInfo.h"
#include "PlayerPed.h"
#include "Vehicle.h"
#include "Entity.h"
#include "Object.h"
#include "DataGlobalsC.h"
#include "TaskSimpleDie.h"


static inline void InitSunbatheTimer(CTaskTimerData& t) {
    t.start = 0;
    t.length = 0;
    t.set = false;
    t.reset = false;
}

// 0x6542a0
CTaskComplexSunbathe::CTaskComplexSunbathe(CObject* t, unsigned char b)
    : m_bStartStanding(b), field_d(0), m_bBeachAnimsReferenced(0), m_bSunbatheAnimsReferenced(0), m_bAborted(0) {
    InitSunbatheTimer(sunbathe_time);
    m_pTowel = t;
    if (m_pTowel) {
        m_pTowel->RegisterReference((CEntity**)&m_pTowel);
        m_pTowel->m_objectType = 5;
    }
    m_pBeachAnimBlock = CAnimManager::GetAnimationBlock("beach");
    m_BeachAnimBlockIndex = CAnimManager::GetAnimationBlockIndex("beach");
    m_pSunbatheAnimBlock = CAnimManager::GetAnimationBlock("sunbathe");
    m_SunbatheAnimBlockIndex = CAnimManager::GetAnimationBlockIndex("sunbathe");
}

// 0x654350
int CTaskComplexSunbathe::GetTaskType() { return 417; }

// 0x6543f0
bool CTaskComplexSunbathe::MakeAbortable(CPed* a, int b, CEvent* c) {
    if (c) {
        if (c->GetEventType() == 2) return false;
        if (c->GetEventType() == 3) return false;
    }
    if (m_pSubTask->MakeAbortable(a, b, c)) {
        m_bAborted = 1;
        return true;
    }
    return false;
}

// sunbathing weather: 10:00 to 17:59 and a sunny weather type
// CWeather's sunny test, inline
static inline bool IsSunny_654450(short w) { return w == 1 || w == 3 || w == 0xe || w == 5 || w == 0xa || w == 0x12; }
// 0x654450
int IsSunbathingWeather() {
    if (gClockHours >= 10 && gClockHours < 18) {
        // The original tests al: 0x651510 returns bool. Its definition (TaskSimpleDie.cpp) says int, so the
        // cast reads the low byte here.
        if (IsSunny_654450(gNewWeather) || (char)IsExtraSunny(gNewWeather))
            return 1;
    }
    return 0;
}

// 0x6544a0
// True unless the player is in a vehicle moving faster than the threshold (sum of squared move speed).
bool CTaskComplexSunbathe::ShouldLoadSunbatheAnims() {
    CPlayerPed* p = gPlayerInfos[gPlayerIndex].m_ped;
    CVehicle* v = p->m_pVehicle;
    if (!(p->m_nPedFlags & 0x100) || !v) return true;
    float s = v->m_vecMoveSpeed.y * v->m_vecMoveSpeed.y + v->m_vecMoveSpeed.x * v->m_vecMoveSpeed.x +
              v->m_vecMoveSpeed.z * v->m_vecMoveSpeed.z;
    if (!(s > 0.040000003f)) return true;
    return false;
}


// 0x654360
CTaskComplexSunbathe::~CTaskComplexSunbathe() {
    if (m_pTowel != 0) {
        ((CEntity*)m_pTowel)->CleanUpOldReference((CEntity**)&m_pTowel);
        m_pTowel->m_objectType = 3;
    }
    if (m_bBeachAnimsReferenced != '\0') {
        CAnimManager::RemoveAnimBlockRef(m_BeachAnimBlockIndex);
        m_bBeachAnimsReferenced = 0;
    }
    if (m_bSunbatheAnimsReferenced != '\0') {
        CAnimManager::RemoveAnimBlockRef(m_SunbatheAnimBlockIndex);
        m_bSunbatheAnimsReferenced = 0;
    }
}
