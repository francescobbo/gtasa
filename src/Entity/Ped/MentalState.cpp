// Boundary: unproven: objmap low confidence (0x422040-0x422340 object, RTTI row CEventAcquaintancePedHate); CMentalState anger, CPedIntelligence anger, plus CCompressedFloatPair and CVehicleModelInfo fragments of the same range.

#include "PedIntelligence.h"
#include "VehicleModelInfo.h"
#include "Timer.h"
#include "CompressedFloatPair.h"

// 0x4221d0
void CCompressedFloatPair::Func_4221d0(int a0) { field_c = a0; }

// 0x4221e0
void CMentalState::IncrementAnger(char a0) {
    if (timer.set) {
        if (timer.reset) {
            timer.start = gTimeMs;
            timer.reset = 0;
        }
        if (((unsigned)(timer.length + timer.start) <= gTimeMs)) {
            timer.start = gTimeMs;
            timer.length = 3000;
            timer.set = 1;
            anger += a0;
        }
        return;
    } else {
        return;
    }
}

// 0x422240
void CPedIntelligence::IncrementAngerAtPlayer(char a0) {
    if (m_mentalState.timer.set) {
        if (m_mentalState.timer.reset) {
            m_mentalState.timer.start = gTimeMs;
            m_mentalState.timer.reset = 0;
        }
        if (((unsigned)(m_mentalState.timer.length + m_mentalState.timer.start) <= gTimeMs)) {
            m_mentalState.timer.start = gTimeMs;
            m_mentalState.timer.length = 3000;
            m_mentalState.timer.set = 1;
            m_mentalState.anger += a0;
        }
        return;
    } else {
        return;
    }
}

// 0x4222c0
float CCompressedFloatPair::Func_4222c0() { return field_4 / 16383.5; }

// 0x4222e0
float CCompressedFloatPair::Func_4222e0() { return field_6 / 16383.5; }

// 0x422310
void CVehicleModelInfo::Func_422310() { field_50 = field_50 + 1 >= 120 ? 120 : field_50 + 1; } // called on gModelInfos[vehicle model] (Entity/Vehicle/CarRoadLinks.cpp:1683)
