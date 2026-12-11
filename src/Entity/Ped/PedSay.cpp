// Boundary: unproven: the original calls 0x60bd00 (CPed::Say) from 0x60c060 (CPed::HandleHitByVehicle); it is a separate object from PedObstacleRouting.cpp (found by inlining trial).
#include "Common.h"
#include "Ped.h"

// 0x60bd00
short CPed::Say(short a0, int a1, float a2, char a3, char a4, char a5) {
    if (a0)
        return m_speechAudio.AddSayEvent(0x34, a0, a1, a2, a3, a4, a5);
    return -1;
}
