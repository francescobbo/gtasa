// 0x6559b0-0x655bc7: trivial virtual overrides
// Class names from RTTI; slot names are placeholders (see the base headers).
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"
#include "Ped.h"
#include "PedIntelligence.h"
#include "Fire.h"
#include "PlayerInfo.h"
#include "EventGroup.h"
#include "events/EventClasses.h"
#include "Timer.h"
#include "GameFlags.h"
#include "tasks/TaskComplexClasses.h"

// 0x6559e0
int CTaskSimplePlayerOnFire::GetTaskType() { return 255; }

// 0x6559f0
bool CTaskSimplePlayerOnFire::MakeAbortable(CPed* a, int b, CEvent* c) { return false; }

// 0x6559b0
CTaskSimplePlayerOnFire::CTaskSimplePlayerOnFire() : field_14(0) {}

// burns for 5 s (or until the intelligence has its 0x518 task); the player's ped hurt by the fire
// gets one CEventDamage (weapon 0x25) at the spot 0x655800 finds; done = true puts the fire out
// 0x655a10
bool CTaskSimplePlayerOnFire::ProcessPed(CPed* p) {
    CPed* ped = p;
    int r = 0;
    if (timer.set == r) {
        timer.start = gTimeMs;
        timer.length = 5000;
        timer.set = 1;
    }
    if (((intptr_t)ped->m_pFire) == r)
        return true;
    bool done = false;
    if (timer.set != r) {
        if (timer.reset != r) {
            timer.start = gTimeMs;
            timer.reset = r;
        }
        done = (unsigned)(timer.length + timer.start) <= gTimeMs;
    }
    if (done || ped->GetIntelligence()->GetTaskSwim()) {
        ped->m_pFire->Extinguish();
        return true;
    }
    if ((CPed*)gPlayerInfos[0].m_ped == ped && gPlayerInfos[0].m_bFireProof != r)
        return r;
    float out[3];
    out[0] = 0.0f;
    out[1] = 0.0f;
    *(int*)&out[2] = r;
    CTaskComplexOnFire::ComputeFireDamage(ped, out);
    if (*(char*)&out[2] != r) {
        if (field_14 != r)
            return true;
        if (CLocalisation::PedsOnFire())
            ped->Say(0x15a, r, 0.1f, r, r, r);
        CEventDamage ev(0, gTimeMs, 0x25, 3, r, r, (ped->m_nPedFlags >> 8) & 1);
        ev.response = *(CDamageResponse*)out;
        ped->GetIntelligence()->GetEventGroup()->Add(&ev, false);
        field_14 = 1;
        return r;
    }
    if (CLocalisation::PedsOnFire())
        ped->Say(0x15a, r, 0.1f, r, r, r);
    return r;
}
