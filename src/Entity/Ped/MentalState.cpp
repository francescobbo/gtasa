// Boundary: unproven: objmap low confidence (0x422040-0x422340 object, RTTI row CEventAcquaintancePedHate); CMentalState anger, CPedIntelligence anger, plus CCompressedFloatPair and CVehicleModelInfo fragments of the same range.

#include "PedIntelligence.h"
#include "VehicleModelInfo.h"
#include "Timer.h"
#include "tasks/TaskTimer.h"
#include "CompressedFloatPair.h"

// 0x4221d0
void CCompressedFloatPair::Func_4221d0(int a0) { field_c = a0; }

// The timer helpers are inline members in the original (Android: CTaskTimer::IsOutOfTime / Set). Written as
// inline helpers here: the open-coded form drops the bool (`setbe al; test al,al`) and moves the anger add.
static inline bool MentalTimerOut_422240(CTaskTimerData& t) {
    if (t.set) {
        if (t.reset) {
            t.start = gTimeMs;
            t.reset = 0;
        }
        return t.start + t.length <= gTimeMs;
    }
    return false;
}
static inline void MentalTimerSet_422240(CTaskTimerData& t, int d) {
    t.start = gTimeMs;
    t.length = d;
    t.set = true;
}

// 0x4221e0
void CMentalState::IncrementAnger(char a0) {
    if (MentalTimerOut_422240(timer)) {
        MentalTimerSet_422240(timer, 3000);
        anger += a0;
    }
}

// 0x422240
void CPedIntelligence::IncrementAngerAtPlayer(char a0) {
    if (MentalTimerOut_422240(m_mentalState.timer)) {
        MentalTimerSet_422240(m_mentalState.timer, 3000);
        m_mentalState.anger += a0;
    }
}

// 0x4222c0
float CCompressedFloatPair::Func_4222c0() { return field_4 / 16383.5; }

// 0x4222e0
float CCompressedFloatPair::Func_4222e0() { return field_6 / 16383.5; }

// 0x422310
void CVehicleModelInfo::IncreaseNumTimesUsed() { field_50 = field_50 + 1 >= 120 ? 120 : field_50 + 1; } // called on gModelInfos[vehicle model] (Entity/Vehicle/CarRoadLinks.cpp:1683)
