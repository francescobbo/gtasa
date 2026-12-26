// Boundary: unproven: objmap low confidence (one object 0x61aec0-0x624ec0 per objmap); address run, named by dominant class
#define CEVENT_DTOR_OUT_OF_LINE // the original calls the CEvent dtor (0x4b3770) from these
#define CEVENTESCALATOR_CTOR_INLINE // the original inlines the CEventEscalator ctor into Clone
#define CEVENT_CTOR_OUT_OF_LINE // the original calls the CEvent ctor (0x4b3720) in CEventEscalator::Clone
#include "Ped.h"
#include "PedGroup.h"
#include "Common.h"
#include "PedObstacleRouting.h"
#include "DamageCalc.h"
#include "AttractorScanner.h"
#include "EntityScanner.h"
#include "PtrNodeDouble.h"
#include "Vehicle.h"
#include "IkMgr.h"
#include "Fx.h"
#include "PedAttractorManager.h"
#include "TaskManager.h"
#include "EventGroup.h"
#include "Event.h"
#include <math.h>
#include <string.h>
#include "PedIntelligence.h"
#include "tasks/TaskSimpleClasses.h"
#include "PedGroup.h"
#include "events/EventClasses.h"
#include "Task.h"
#include "DecisionMakers.h"
#include "Pool.h"
#include "tasks/TaskComplexClasses.h"
#include "BaseModelInfo.h"
#include "Pool.h"
#include "InterestingEvents.h"
#include "Sector.h"
#include "DataGlobalsC.h"
#include "Camera.h"
#include "Cam.h"
#include "World.h"
#include "DataGlobals.h"
#include "ScriptEffects.h"
#include "Weather.h"
#include "PedAttractor.h"
#include "PedIntelligenceProcess.h"
// Declarations the other pieces of the old Entity/Ped/PedIntelligenceCore.cpp had at file level.
// 0x61bb76-0x622500: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.


// per attractor type (fx +0x34; shelters (4) only in rain >= 0.2, the others only without) the
// nearest effect (at e's place, or a script one) with space whose position the ped may use
CPedAttractorManager* GetPedAttractorManager();                // 0x608cd0

// the scanner's 16 entities and its closest one released
// 0x61bc00
void CEntityScanner::Clear() {
    void** e = (void**)m_apEntities;
    for (int i = 0; i < 16; i++, e++)
        if (*e) {
            ((CEntity*)*e)->CleanUpOldReference((CEntity**)e);
            *e = 0;
        }
    void** c = (void**)&m_pClosestEntityInRange;
    if (*c) {
        ((CEntity*)*c)->CleanUpOldReference((CEntity**)c);
        *c = 0;
    }
}

// every `period` frames: the 16 nearest entities of list `list` (0..2) within the ped's range
// (the larger of intelligence +0xbc / +0xc0), from the repeat sectors round the ped

// 0x61bc40
void CEntityScanner::ScanForEntitiesInRange(int list, CPed* ped) {
    CEntityScanner* sc = this;
    bool due = false;
    if (!sc->m_counter)
        due = true;
    sc->m_counter++;
    if (sc->m_counter > sc->m_period)
        sc->m_counter = 0;
    if (!due)
        return;
    this->Clear();
    bool isPlayer = (CPed*)FindPlayerPed(-1) == ped;
    CPedIntelligence* in = ped->m_intelligence;
    float range = in->m_fHearingRange > in->m_fSeeingRange ? in->m_fHearingRange : in->m_fSeeingRange;
    CVector* pos = PLACEABLE_POS(ped);
    int count = 0;
    float dists[16];
    for (int i = 0; i < 16; i++)
        dists[i] = 3.402823466e+38F;
    // Bind Y separately for the x87 operand order at the top sector boundary.
    const float& centerY = pos->y;
    float f;
    f = (float)((pos->x - range) / 50.0 + 60.0);
    f = floor(f);
    int x0 = (int)f;
    x0 = x0 > 0 ? x0 : 0;
    f = (float)((centerY - range) / 50.0 + 60.0);
    f = floor(f);
    int y0 = (int)f;
    y0 = y0 > 0 ? y0 : 0;
    f = (float)((pos->x + range) / 50.0 + 60.0);
    f = floor(f);
    int x1 = (int)f;
    if (x1 >= 0x77) x1 = 0x77;
    f = (float)((centerY + range) / 50.0 + 60.0);
    f = floor(f);
    int y1 = (int)f;
    if (y1 >= 0x77) y1 = 0x77;
    if (gScanCode < 0xffff) {
        gScanCode++;
    } else {
        ClearScanCodes();
        gScanCode = 1;
    }
    ped->m_ScanCode = gScanCode;
    for (int y = y0; y <= y1; y++) {
        for (int x = x0; x <= x1; x++) {
            CPtrListDouble* lists = gRepeatSectors[(x & 0xf) + (y & 0xf) * 16].lists;
            CPtrListDouble* sector = 0;
            switch (list) {
                case 0: sector = &lists[0]; break;
                case 1: sector = &lists[1]; break;
                case 2: sector = &lists[2]; break;
            }
            CPtrNodeDouble* node = sector->first;
            while (node) {
                CEntity* e = (CEntity*)node->item;
                node = node->next;
                unsigned short* code = &e->m_ScanCode;
                if (*code == gScanCode)
                    continue;
                *code = gScanCode;
                if (list == 1 && !isPlayer && ((CPed*)e)->m_pedState == 0x37)
                    continue;
                CVector* q = PLACEABLE_POS(e);
                float d2 = (*q - *pos).MagnitudeSqr();
                float r2 = range * range;
                if (!(d2 < r2))
                    continue;
                for (int i = 0; i < 16; i++) {
                    if (!sc->m_apEntities[i]) {
                        count++;
                        dists[i] = d2;
                        sc->m_apEntities[i] = e;
                        break;
                    }
                    if (dists[i] > d2) {
                        float c = (float)count;
                        const float maxIndex = 15.0f;
                        float limit = c < maxIndex ? c : maxIndex;
                        int n = (int)limit;
                        for (int j = n; j > i; j--) {
                            sc->m_apEntities[j] = sc->m_apEntities[j - 1];
                            dists[j] = dists[j - 1];
                        }
                        dists[i] = d2;
                        sc->m_apEntities[i] = e;
                        if (count < 16)
                            count++;
                        break;
                    }
                }
            }
        }
    }
    for (int i = 0; i < count; i++)
        if (sc->m_apEntities[i])
            sc->m_apEntities[i]->RegisterReference((CEntity**)&sc->m_apEntities[i]);
    if (sc->m_apEntities[0]) {
        sc->m_pClosestEntityInRange = sc->m_apEntities[0];
        sc->m_apEntities[0]->RegisterReference((CEntity**)&sc->m_pClosestEntityInRange);
    }
}


// 0x61c0a0
void CVehicleScanner::ScanForVehiclesInRange(CPed* p) {
    if (!p->IsAlive())
        return;
    if (p->m_pVehicle && (p->m_nPedFlags & 0x100)) {
        if (p->m_createdBy == 2)
            CEntityScanner::ScanForEntitiesInRange(0, p);
        CEntity** slot = &m_pClosestEntityInRange;
        if (*slot)
            (*slot)->CleanUpOldReference(slot);
        *slot = (CEntity*)p->m_pVehicle;
        if (*slot)
            (*slot)->RegisterReference(slot);
        return;
    }
    CEntityScanner::ScanForEntitiesInRange(0, p);
}


// 0x61c120
CEntity* CVehicleScanner::GetClosestVehicleInRange() { return m_pClosestEntityInRange; }


// 0x61c130
void CPedScanner::ScanForPedsInRange(CPed* ped) {
    if (ped->IsAlive())
        CEntityScanner::ScanForEntitiesInRange(1, ped);
}


// 0x61c160
CEntity* CPedScanner::GetClosestPedInRange() { return m_pClosestEntityInRange; }


// 0x61c170
void CObjectScanner::ScanForObjectsInRange(CPed* p) {
    if ((!p->m_pVehicle || !(p->m_nPedFlags & 0x100)) && p->IsAlive())
        CEntityScanner::ScanForEntitiesInRange(2, p);
}


// 0x61c1d0
void CAttractorScanner::Init() {
    for (int i = 0; i < 10; i++) {
        field_18[i] = 0;
        field_40[i] = 0;
    }
    for (int i = 0; i < 4; i++)
        field_68[i] = 25.0f;
    field_68[4] = 15.0f * 15.0f;
    field_68[5] = field_68[6] = 25.0f;
    field_68[7] = 15.0f * 15.0f;
    field_68[8] = field_68[9] = 25.0f;
}

// 0x61c250
void CAttractorScanner::Func_61c250(C2dEffectAttractor* fx, CEntity* e, CPed* ped) {
    float* dists = field_68;
    int t = fx->type;
    if (0.2f <= gRain ? t != 4 : t == 4)
        return;
    CVector pos;
    if (e)
        e->GetOffset_542de0(&pos, &fx->pos);
    else
        pos = fx->pos;
    CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    CVector d;
    d.x = pp->x - pos.x;
    d.y = pp->y - pos.y;
    d.z = pp->z - pos.z;
    float d2 = d.z * d.z + d.x * d.x + d.y * d.y;
    if (!(dists[t] > d2))
        return;
    if (fx->type == 7) {
        float r = gScrPos[GetEffectIndex(fx)];
        if (r >= 0.0f) {
            r = r * r;
            if (!(r > d2))
                return;
        }
    }
    if (!GetPedAttractorManager()->HasSpace(fx, e))
        return;
    CMatrix m; // declared after the last early exit: the original destroys it once, on the way out
    m.m_attached = 0;
    m.m_ownsAttached = 0;
    if (e)
        m = *e->GetMatrix();
    else
        m.SetScaleUniform(1.0f);
    if (Func_606ff0(fx, &m, 0, ped)) {
        dists[t] = d2;
        field_18[t] = e;
        field_40[t] = fx;
    }
}

// the scripted shelter (type 4) when one is held, else the nearest of all

// 0x61c410
void CAttractorScanner::FindBest_61c410(C2dEffectAttractor** fx, CEntity** e) {
    *fx = 0;
    *e = 0;
    if (field_18[4]) {
        *fx = field_40[4];
        *e = field_18[4];
        return;
    }
    float* dists = field_68;
    float best = 3.402823466e+38f;
    for (int i = 0; i < 10; i++)
        if (dists[i] < best && field_40[i]) {
            best = dists[i];
            *fx = field_40[i];
            *e = field_18[i];
        }
}


// 0x61c5c0
bool Func_61c5c0(CVector* pos, float radius, int modelId, unsigned int attrType, char* scriptName,
                 char checkSpace, void* ignoreFx, void** outFx, CEntity** outEnt) {
    float bestDist2 = 100000000.0f;
    *outFx = 0;
    *outEnt = 0;
    bool found = false;
    short count = -1;
    CEntity* ents[1024];
    FindObjectsByPositionInRange(pos, radius, false, &count, 0x400, ents, true, false, false, true, false);
    CEntity** pEnt = ents;
    for (int i = 0; i < count; i++, pEnt++) {
        CEntity* ent = *pEnt;
        if (modelId == -1 || modelId == ent->m_modelIndex) {
            CBaseModelInfo* mi = gModelInfos[ent->m_modelIndex];
            for (int j = 0; j < mi->m_n2dfxCount; j++) {
                C2dEffectAttractor* fx = (C2dEffectAttractor*)mi->Get2dEffect(j);
                if ((ignoreFx == 0 || ignoreFx != (void*)fx) && fx->m_Type == 3 && fx->type == attrType && (scriptName == 0 || _stricmp(scriptName, fx->m_szScriptName) == 0)) {
                    if (checkSpace != 0) {
                        if (!GetPedAttractorManager()->HasSpace(fx, ent))
                            continue;
                    }
                    CVector worldPos;
                    if (ent->m_matrix != 0) {
                        CVector localPos = *(CVector*)fx;
                        CVector tmp;
                        worldPos = *MultiplyMatrixWithVector(&tmp, ent->m_matrix, &localPos);
                    } else {
                        TransformSimple(&worldPos, &ent->m_placement, (CVector*)fx);
                    }
                    float dx = pos->x - worldPos.x;
                    float dy = pos->y - worldPos.y;
                    float dz = pos->z - worldPos.z;
                    float d2 = dz * dz + dy * dy + dx * dx;
                    if (d2 < bestDist2) {
                        *outFx = fx;
                        *outEnt = ent;
                        found = true;
                        bestDist2 = d2;
                    }
                }
            }
        }
    }
    return found;
}
