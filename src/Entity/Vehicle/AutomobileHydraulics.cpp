#include "Maths.h"
#include "AEVehicleAudioEntity.h"
// Boundary: unproven: objmap floats these 6 functions between the CEventVehicleDamageCollision and CAutomobile units (0x6ce0b0-0x6cef60); named by content: CVehicleModelInfo wheel getters, model node setup, hydraulics and the moving-collision update, all CAutomobile or model-info methods.
#include "Automobile.h"
#include "ColModel.h"
#include "ColData.h"
#include "ColLine.h"
#include "ColSphere.h"
#include "ColTriangle.h"
#include "DataGlobals.h"
#include "PlayerPed.h"
#include "Pad.h"
#include "rw_min.h"
#include "BaseModelInfo.h"
#include "VehicleModelInfo.h"
#include "ColTrianglePlane.h"
#include <math.h>
#include "GameLogic.h"
#include "MonsterTruck.h"
#include "Plane.h"
#include "CollisionTests.h"
#include "ModelInfoClasses.h"
#ifdef GTA_PORT
#include "Timer.h" // PortK()
#endif
#include "EntryInfoNode.h"
// 0x6ce0a7-0x6cfae0: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.

// a vehicle (CAutomobile 0x6d44c1 calls it): 25 dwords at +0x648 cleared, then filled from the clump (+0x18)

// --- 0x6ce1a0: hydraulics ---
                              // lowered) then four pump values (+0x18..+0x24, set by script 0x7f5)
float g_94a4a8 = 0.025f; // 0x94a4a8
float g_94a4ac = 0.05f; // 0x94a4ac
float g_94a4b0 = 0.05f; // 0x94a4b0
short _ftol2_sse();                                         // 0x853e30 (pad value; ECX not recovered)
float g_94a4b4 = -0.7853982f; // 0x94a4b4
short DEFAULT_COLLISION_EXTENDLIMIT = 2500; // 0x94a404 (per-frame steer cap, as short) (the cap of m_wMiscComponentAngle)

// 0x6ce0b0
float CVehicleModelInfo::GetWheelSize(bool front) { return front ? m_fWheelSizeFront : m_fWheelSizeRear; }

// 0x6ce0f0
char CVehicleModelInfo::Func_6ce0f0(int a0) { return (m_pVehicleStruct->field_310 & 1 << a0) != 0; }

// 0x6ce120
RwObject* FindRenderableComponentAtomic(RwObject* atomic, void* out) {
    if (atomic->flags & 4)
        *(RwObject**)out = atomic;
    return atomic;
}

// 0x6ce140
void CAutomobile::SetupModelNodes() {
    for (int i = 0; i < 25; i++)
        m_aCarNodes[i] = 0;
    BikeClumpNodes(m_rwObject, m_aCarNodes);
}


// hydraulics: the suspension lines of the slot's col data moved between the normal, raised and per-wheel pumped
// heights (pad: hop button / stick), with the pump sounds.
// CVehicle::m_aSpecialHydraulicData row: [0] std upper, [1] std lower, [2] jacked upper, [3] jacked lower, [4] stopped upper,
// [5] stopped lower, [6..9] script control
#define HYD CVehicle::m_aSpecialHydraulicData[this->m_vehicleSpecialColIndex]
// the time step through an inline getter: its symbol is made after the three
// trigger constants', which puts it first in the x87 multiplies (c2scope symkeys)
static __forceinline float HydTimeStep() { return gTimeStep; }
// inlined here; the shared Max (0x421950) is out of line
static __forceinline float HydMax(float a, float b) { return a > b ? a : b; }
// 0x6ce1a0
void CAutomobile::HydraulicControl() {
    // named constants: only to match (they give MSVC separate x87 constant symbols, so 0 and 1 are loaded
    // where the original loads them)
    static const float fOne = 1.0f;   // no original storage: the original loads these with fld1 / fldz (no 4-byte 1.0f / 0.0f is read)
    static const float fZero = 0.0f;  // no original storage (see fOne)

    CVehicleModelInfo* pModelInfo = (CVehicleModelInfo*)gModelInfos[m_modelIndex];
    float fWheelRad = pModelInfo->GetWheelSize(true) * 0.5;
    float aWheelColPts[4];

    if ((m_typeStatus >> 3) != 0) {
        if ((m_typeStatus >> 3) != 3 || this->m_nCreatedBy != 2 || this->m_vehicleSpecialColIndex < 0)
            return;
    }
    if (this->m_nHandlingFlags & 0x40000)
        return;

    float fStdUpper, fStdLower, fStdLength;
    float fJackedUpper, fJackedLower, fJackedLength;
    unsigned short i;
    CVector posn;

    CPlayerPed* pPlayerPed = 0;
    if ((m_typeStatus >> 3) == 0) {
        if (this->m_driver && this->m_driver->IsPlayer())
            pPlayerPed = (CPlayerPed*)this->m_driver;
        if (CGameLogic::GameState)
            return;
    }

    if (!this->GetSpecialColModel())
        return;

    CColData* pColData = CVehicle::m_aSpecialColModel[this->m_vehicleSpecialColIndex].m_pColData;

    if (HYD[2] >= 100.0) {
        float fLowestSphereZ = 0.0f;
        for (int i = 0; i < (short)pColData->m_nNumSpheres; i++) {
            if (pColData->m_pSpheres[i].m_center.z - pColData->m_pSpheres[i].m_radius < fLowestSphereZ)
                fLowestSphereZ = pColData->m_pSpheres[i].m_center.z - pColData->m_pSpheres[i].m_radius;
        }

        pModelInfo->GetWheelPosn(0, &posn, false);
        fLowestSphereZ -= posn.z;

        fStdUpper = this->m_pHandling->m_fSuspensionUpperLimit;
        fStdLower = this->m_pHandling->m_fSuspensionLowerLimit;
        if (this->m_nHandlingFlags & 0x10000)
            fStdLength = (fStdUpper - fStdLower) * 1.5;
        else
            fStdLength = (fStdUpper - fStdLower) * 1.0;

        fStdUpper = fStdLower + fStdLength;

        HYD[0] = fStdUpper;
        HYD[1] = fStdLower;

        if (this->m_nHandlingFlags & 0x10000) {
            fJackedUpper = fStdUpper - 0.4f;
            fJackedLower = fStdLower - 0.4f;
        } else {
            fJackedUpper = fStdUpper - 0.2f;
            fJackedLower = fStdLower - 0.2f;
        }

        if (fJackedUpper < fLowestSphereZ + 0.0)
            fJackedUpper = fLowestSphereZ + 0.0;
        fJackedLength = fJackedUpper - fJackedLower;

        HYD[2] = fJackedUpper;
        HYD[3] = fJackedLower;

        HYD[4] = fStdUpper - fStdLength * 0.15f;
        HYD[5] = fStdLower + fStdLength * 0.15f;

        fLowestSphereZ = fWheelRad + fLowestSphereZ;
        if (HYD[5] > fLowestSphereZ - 0.1f) {
            float fMoveDown = HYD[5] - (fLowestSphereZ - 0.1f);
            HYD[4] -= fMoveDown;
            HYD[5] -= fMoveDown;
        }
    } else {
        fStdUpper = HYD[0];
        fStdLower = HYD[1];
        fStdLength = fStdUpper - fStdLower;
        fJackedUpper = HYD[2];
        fJackedLower = HYD[3];
        fJackedLength = fJackedUpper - fJackedLower;
    }

    bool bResetHistory = false;
    if (m_wMiscComponentAngle < 20 && m_PrevSpeed > 0.02f && m_gasPedal != 0.0f) {
        if (m_wMiscComponentAngle == 0) {
            m_wMiscComponentAngle = 20;
            GetVehicleAudio().AddAudioEvent(0x6e, 0.0f);
            bResetHistory = true;
        } else
#ifdef GTA_PORT
        // Port: the ride-height counter (20 frames, 60 after a horn press) counted frames (docs/fps V24): 30 fps ticks.
        if (Port30Tick())
#endif
            m_wMiscComponentAngle++;
#ifdef GTA_PORT
    } else if (m_wMiscComponentAngle > 0 && m_wMiscComponentAngle < 61 && m_PrevSpeed < 0.01f && Port30Tick()) {
#else
    } else if (m_wMiscComponentAngle > 0 && m_wMiscComponentAngle < 61 && m_PrevSpeed < 0.01f) {
#endif
        m_wMiscComponentAngle--;
        if (m_wMiscComponentAngle == 0)
            GetVehicleAudio().AddAudioEvent(0x6f, 0.0f);
    }

    if (pPlayerPed && pPlayerPed->GetPad()->HornJustDown()) {
        if (m_wMiscComponentAngle < 500)
            m_wMiscComponentAngle = 500;
        else
            m_wMiscComponentAngle = 60;

        if (m_wMiscComponentAngle >= 500) {
            for (i = 0; i < 4; i++) {
                aWheelColPts[i] = pColData->m_pLines[i].start.z - m_fWheelsSuspensionCompression[i] * m_aSuspensionLineLength[i];

                pModelInfo->GetWheelPosn(i, &posn, false);

                posn.z += fJackedUpper;
                pColData->m_pLines[i].start = posn;
                posn.z -= fWheelRad + fJackedLength;
                pColData->m_pLines[i].end = posn;
                m_aSuspensionSpringLength[i] = fJackedLength;
                m_aSuspensionLineLength[i] = fWheelRad + fJackedLength;

                if (m_fWheelsSuspensionCompression[i] < 1.0f) {
                    m_fWheelsSuspensionCompression[i] = (pColData->m_pLines[i].start.z - aWheelColPts[i]) / m_aSuspensionLineLength[i];
                    if (m_fWheelsSuspensionCompression[i] > 1.0f)
                        m_fWheelsSuspensionCompression[i] = 1.0f;
                }
            }

            bResetHistory = true;
            GetVehicleAudio().AddAudioEvent(0x6d, 0.0f);
        } else {
            for (i = 0; i < 4; i++) {
                aWheelColPts[i] = pColData->m_pLines[i].start.z - m_fWheelsSuspensionCompression[i] * m_aSuspensionLineLength[i];

                pModelInfo->GetWheelPosn(i, &posn, false);

                posn.z += fStdUpper;
                pColData->m_pLines[i].start = posn;
                posn.z -= fWheelRad + fStdLength;
                pColData->m_pLines[i].end = posn;
                m_aSuspensionSpringLength[i] = fStdLength;
                m_aSuspensionLineLength[i] = fWheelRad + fStdLength;

                if (m_fWheelsSuspensionCompression[i] < 1.0f) {
                    m_fWheelsSuspensionCompression[i] = (pColData->m_pLines[i].start.z - aWheelColPts[i]) / m_aSuspensionLineLength[i];
                    if (m_fWheelsSuspensionCompression[i] > 1.0f)
                        m_fWheelsSuspensionCompression[i] = 1.0f;
                }
            }

            GetVehicleAudio().AddAudioEvent(0x6b, 0.0f);
        }
    } else {
        float fControlArray[4] = {fOne, fOne, fOne, fOne};
        float fNewUpper, fNewLength;
        float fMaxLineEndDelta = fZero;

        if ((m_typeStatus >> 3) == 3) {
            fControlArray[0] = HYD[6];
            fControlArray[1] = HYD[7];
            fControlArray[2] = HYD[8];
            fControlArray[3] = HYD[9];
        } else if (pPlayerPed && !pPlayerPed->GetPad()->GetHydraulicJump()) {
            float fGunLR = pPlayerPed->GetPad()->GetCarGunLeftRight();
            float fGunUD = pPlayerPed->GetPad()->GetCarGunUpDown();

            float fStickMag = sqrtf(fGunLR * fGunLR + fGunUD * fGunUD) * 1.5 / 128.0;
            float fStickAngle = atan2f(fGunLR, fGunUD) + g_94a4b4;

            float fControl_3_0 = cosf(fStickAngle) * fStickMag;
            float fControl_2_1 = sinf(fStickAngle) * fStickMag;

            fControlArray[0] = HydMax(0.0f, -fControl_3_0);
            fControlArray[1] = HydMax(0.0f, -fControl_2_1);
            fControlArray[2] = HydMax(0.0f, fControl_2_1);
            fControlArray[3] = HydMax(0.0f, fControl_3_0);
        }

        if (m_wMiscComponentAngle >= 500) {
            if (m_wMiscComponentAngle < 504)
                m_wMiscComponentAngle++;

            for (i = 0; i < 4; i++) {
                if (fControlArray[i] > 1.0f)
                    fControlArray[i] = 1.0f;

                fNewUpper = fJackedUpper + (fStdUpper - fJackedUpper) * fControlArray[i];
                fNewLength = fJackedLength + (fStdLength - fJackedLength) * fControlArray[i];

                aWheelColPts[i] = pColData->m_pLines[i].start.z - m_fWheelsSuspensionCompression[i] * m_aSuspensionLineLength[i];

                pModelInfo->GetWheelPosn(i, &posn, false);

                posn.z += fNewUpper;
                pColData->m_pLines[i].start = posn;
                posn.z -= fWheelRad + fNewLength;

                if (fabsf(posn.z - pColData->m_pLines[i].end.z) > fabsf(fMaxLineEndDelta))
                    fMaxLineEndDelta = posn.z - pColData->m_pLines[i].end.z;

                pColData->m_pLines[i].end = posn;

                m_aSuspensionSpringLength[i] = fNewLength;
                m_aSuspensionLineLength[i] = fWheelRad + fNewLength;

                if (m_fWheelsSuspensionCompression[i] < 1.0f) {
                    m_fWheelsSuspensionCompression[i] = (pColData->m_pLines[i].start.z - aWheelColPts[i]) / m_aSuspensionLineLength[i];
                    if (m_fWheelsSuspensionCompression[i] > 1.0f)
                        m_fWheelsSuspensionCompression[i] = 1.0f;
                }
            }
        } else {
            if (fControlArray[0] != 0.0f || fControlArray[1] != 0.0f || fControlArray[2] != 0.0f ||
                fControlArray[3] != 0.0f) {
                if (m_wMiscComponentAngle == 0) {
                    fControlArray[0] = fControlArray[1] = fControlArray[2] = fControlArray[3] = 0.0f;
                }
                m_wMiscComponentAngle = 60;
            } else if (m_wMiscComponentAngle == 0) {
                fStdUpper = HYD[4];
                fStdLower = HYD[5];
                fStdLength = fStdUpper - fStdLower;
            }

            for (i = 0; i < 4; i++) {
                if (fControlArray[i] > 1.0f)
                    fControlArray[i] = 1.0f;

                fNewUpper = fStdUpper + (fJackedUpper - fStdUpper) * fControlArray[i];
                fNewLength = fStdLength + (fJackedLength - fStdLength) * fControlArray[i];

                aWheelColPts[i] = pColData->m_pLines[i].start.z - m_fWheelsSuspensionCompression[i] * m_aSuspensionLineLength[i];

                pModelInfo->GetWheelPosn(i, &posn, false);

                posn.z += fNewUpper;
                pColData->m_pLines[i].start = posn;
                posn.z -= fWheelRad + fNewLength;

                if (fabsf(posn.z - pColData->m_pLines[i].end.z) > fabsf(fMaxLineEndDelta))
                    fMaxLineEndDelta = posn.z - pColData->m_pLines[i].end.z;

                pColData->m_pLines[i].end = posn;

                m_aSuspensionSpringLength[i] = fNewLength;
                m_aSuspensionLineLength[i] = fWheelRad + fNewLength;

                if (m_fWheelsSuspensionCompression[i] < 1.0f) {
                    m_fWheelsSuspensionCompression[i] = (pColData->m_pLines[i].start.z - aWheelColPts[i]) / m_aSuspensionLineLength[i];
                    if (m_fWheelsSuspensionCompression[i] > 1.0f)
                        m_fWheelsSuspensionCompression[i] = 1.0f;
                }
            }
        }

        if (fJackedLower - fStdLower != 0.0f && fabsf(fMaxLineEndDelta / (fJackedLower - fStdLower)) > 0.01) {
            // the old lower position shares the delta's stack slot
            fMaxLineEndDelta = (fMaxLineEndDelta + (fJackedLower - fStdLower)) * 0.5f / (fJackedLower - fStdLower);
            if (fMaxLineEndDelta < 0.0f)
                fMaxLineEndDelta = 0.0f;
            else if (fMaxLineEndDelta > 1.0f)
                fMaxLineEndDelta = 1.0f;

            if (fMaxLineEndDelta < 0.4f || fMaxLineEndDelta > 0.6f)
                bResetHistory = true;

            if (fMaxLineEndDelta < 0.5f - g_94a4b0 * HydTimeStep())
                GetVehicleAudio().AddAudioEvent(0x6b, 0.0f);
            else if (fMaxLineEndDelta > HydTimeStep() * g_94a4ac + 0.5f)
                GetVehicleAudio().AddAudioEvent(0x6d, 0.0f);
            else if (fMaxLineEndDelta > HydTimeStep() * g_94a4a8 + 0.5f)
                GetVehicleAudio().AddAudioEvent(0x6b, 0.0f);
        }
    }

    if (bResetHistory) {
        for (i = 0; i < 4; i++) {
            float tempRatio = 1.0f - m_aSuspensionSpringLength[i] / m_aSuspensionLineLength[i];
            m_fWheelsSuspensionCompressionPrev[i] = (m_fWheelsSuspensionCompression[i] - tempRatio) / (1.0f - tempRatio);
        }
    }

    HYD[6] = 0.0f;
    HYD[7] = 0.0f;
    HYD[8] = 0.0f;
    HYD[9] = 0.0f;
}
#undef HYD

// --- 0x6cef60: wheel / suspension-point update of the vehicle's col data and hydraulic slot (draft) ---
// Ghidra does not recover ECX for the thiscall callees here; they are declared by address and not yet matched.

// 0x6cef60
bool CAutomobile::UpdateMovingCollision(float a0) {
    short model = this->m_modelIndex;
    CPad* pad = 0; // the driver's pad (decomp local_20, which treated it as a float)
    if (model == 0x1bb || model == 0x1e6 || model == 0x196 || model == 0x20c || model == 0x250 || model == 0x212)
        this->m_wMiscComponentAnglePrev = this->m_wMiscComponentAngle;
    if ((this->m_typeStatus & 0xf8) != 0) {
        if (this->m_nCreatedBy != 2 || a0 < 0.0f ||
            (model != 0x1bb && model != 0x1e6 && model != 0x196 && model != 0x20c && model != 0x250 &&
             model != 0x220 && model != 0x212))
            return false;
    } else {
        if (this->m_driver == 0)
            return false;
        if (!this->m_driver->IsPlayer())
            return false;
        if (CGameLogic::GameState != 0)
            return false;
        pad = this->m_driver->GetPad();
    }
    if (this->m_modelIndex == 0x20c || this->m_modelIndex == 0x220) {
        this->m_wMiscComponentAnglePrev = this->m_wMiscComponentAngle;
        if (a0 >= 0.0f) {
            this->m_wMiscComponentAngle = (short)(unsigned)((float)DEFAULT_COLLISION_EXTENDLIMIT * a0);
            return false;
        }
        if (pad != 0) {
            if ((double)pad->GetCarGunUpDown() < -10.0) {
                short d = (short)(int)(2 * (int)pad->GetCarGunUpDown() * 10.0 * gTimeStep * 0.0078125);
                this->m_wMiscComponentAngle = (short)(unsigned)Min((float)DEFAULT_COLLISION_EXTENDLIMIT, (float)(int)((unsigned)this->m_wMiscComponentAngle - (unsigned)(unsigned short)d));
                return false;
            }
            if (this->m_wMiscComponentAngle != 0) {
                float f = (float)((int)this->m_wMiscComponentAngle - (int)(short)(int)((pad->GetCarGunUpDown() + 100) * 10.0 * gTimeStep * 0.0078125));
                if (f < 0.0)
                    f = 0.0f;
                this->m_wMiscComponentAngle = (short)(unsigned)f;
            }
        }
        return false;
    }
    CColModel* colModel = gModelInfos[this->m_modelIndex]->m_pColModel; // decomp local_93f578
    CColData* cd = colModel->m_pColData;                        // decomp iVar1: vertex and triangle tables
    if (!this->GetSpecialColModel())
        return false;
    int slot = this->m_vehicleSpecialColIndex;
    bool result = false;
    CColData* psVar2 = CVehicle::m_aSpecialColModel[slot].m_pColData;
    if (a0 < 0.0f) {
        bool skip = pad == 0;
        if (!skip && fabsf((float)(int)pad->GetCarGunUpDown()) <= 10.0f)
            skip = true;
        if (skip) {
            this->m_wMiscComponentAnglePrev = this->m_wMiscComponentAngle;
            return result;
        }
    }
    this->m_wMiscComponentAnglePrev = this->m_wMiscComponentAngle;
    if (!(a0 >= 0.0f)) {
        float k = 10.0f; // 0x8bc368; the this->m_modelIndex 0x212 picks -10 / -20 by the sign of the pad's gun up-down
        if (this->m_modelIndex == 0x212)
            k = ((double)pad->GetCarGunUpDown() < 0.0) ? -10.0f : -20.0f;
        short r;
        if ((short)(int)((double)pad->GetCarGunUpDown() * k * gTimeStep * 0.0078125) + this->m_wMiscComponentAngle < 0)
            r = 0;
        else
            r = (short)(int)((double)pad->GetCarGunUpDown() * k * gTimeStep * 0.0078125) + this->m_wMiscComponentAngle;
        this->m_wMiscComponentAngle = r;
        if ((int)DEFAULT_COLLISION_EXTENDLIMIT < (int)this->m_wMiscComponentAngle)
            this->m_wMiscComponentAngle = DEFAULT_COLLISION_EXTENDLIMIT;
    } else {
        this->m_wMiscComponentAngle = (short)(unsigned)((float)DEFAULT_COLLISION_EXTENDLIMIT * a0);
    }
    // the body matrix (decomp local_d8, filled by the CMatrix setters) and the base position it moves about
    CMatrix matObj;
    CMatrix* mat = &matObj;
    float base[3] = {0.0f, 0.0f, 0.0f};
    if (this->m_modelIndex == 0x1e6 && this->m_aCarNodes[20] != 0) {
        mat->SetRotateX((float)this->m_wMiscComponentAngle * 0.00019999999494757503);
        RwFrame* m = this->m_aCarNodes[20];
        base[0] = m->modelling.pos.x;
        base[1] = m->modelling.pos.y;
        base[2] = m->modelling.pos.z;
    } else if (this->m_modelIndex == 0x196 && this->m_nVehicleSubType == 1 && this->m_aCarNodes[22] != 0) {
        mat->SetRotateX((float)this->m_wMiscComponentAngle * CMonsterTruck::DUMPER_COL_ANGLEMULT);
        RwFrame* m = this->m_aCarNodes[22];
        base[0] = m->modelling.pos.x;
        base[1] = m->modelling.pos.y;
        base[2] = m->modelling.pos.z;
    } else if (this->m_modelIndex == 0x250 && this->m_aCarNodes[24] != 0) {
        mat->SetRotateX((float)this->m_wMiscComponentAngle * CPlane::ANDROM_COL_ANGLE_MULT);
        RwFrame* m = this->m_aCarNodes[24];
        base[0] = m->modelling.pos.x;
        base[1] = m->modelling.pos.y;
        base[2] = m->modelling.pos.z;
    } else if (this->m_modelIndex != 0x1bb || this->m_aCarNodes[20] == 0) {
        if (this->m_modelIndex == 0x212 && this->m_aCarNodes[20] != 0)
            mat->SetTranslate(0.0f, 0.0f, (float)((float)this->m_wMiscComponentAngle * 0.0006000000284984708));
    } else {
        mat->SetRotateX((float)this->m_wMiscComponentAngle * -0.00009999999747378752);
        RwFrame* m = this->m_aCarNodes[20];
        base[0] = m->modelling.pos.x;
        base[1] = m->modelling.pos.y;
        base[2] = m->modelling.pos.z;
    }
    // LAB_6cf41a: the bounds of the col data's z, from the two triangle tables
    float pHi = -1000.0f;
    float pLo = 1000.0f;
    if ((short)psVar2->m_nNumTriangles > 0) {
        for (int i = 0; i < (short)psVar2->m_nNumTriangles; i++) {
            CColTriangle* ent = &psVar2->m_pTriangles[i];
            if (ent->m_nMaterial != 'A')
                continue;
#define MC_VERT(K) \
            { \
                CVector cur, diff, out; \
                UncompressVector(&cur, (const short*)cd->m_pVertices + cd->m_pTriangles[i].m_vertices[K] * 3); \
                diff.x = cur.x - base[0]; \
                diff.y = cur.y - base[1]; \
                diff.z = cur.z - base[2]; \
                CVector* r = MultiplyMatrixWithVector(&out, mat, &diff); \
                cur.x = r->x + base[0]; \
                cur.y = r->y + base[1]; \
                cur.z = r->z + base[2]; \
                CompressVector_546f20((short*)psVar2->m_pVertices + psVar2->m_pTriangles[i].m_vertices[K] * 3, &cur); \
                if (cur.z <= pHi) { \
                    if (cur.z < pLo) \
                        pLo = cur.z; \
                } else { \
                    pHi = cur.z; \
                } \
            }
            MC_VERT(0)
            MC_VERT(1)
            MC_VERT(2)
#undef MC_VERT
        }
    }
    if (psVar2->m_pTrianglePlanes != 0 && (short)psVar2->m_nNumTriangles > 0) {
        for (int i = 0; i < (short)psVar2->m_nNumTriangles; i++)
            ((CColTrianglePlane*)psVar2->m_pTrianglePlanes + i)->Set((CCompressedVector*)psVar2->m_pVertices, psVar2->m_pTriangles + i);
    }
    if ((short)psVar2->m_nNumSpheres > 0) {
        // the points of the second table (0x14 bytes each: xyz, a radius, flag 'A' at +0x10)
        CColSphere* pts = psVar2->m_pSpheres;
        CColSphere* srcPts = cd->m_pSpheres;
        for (int i = 0; i < (short)psVar2->m_nNumSpheres; i++) {
            if (pts[i].m_Surface.m_nMaterial != 'A')
                continue;
            CVector d, out;
            CColSphere* s = &srcPts[i];
            d.x = s->m_center.x - base[0];
            d.y = s->m_center.y - base[1];
            d.z = s->m_center.z - base[2];
            MultiplyMatrixWithVector(&out, mat, &d);
            CColSphere* e = &pts[i];
            e->m_center.x = base[0] + out.x;
            e->m_center.y = base[1] + out.y;
            e->m_center.z = base[2] + out.z;
            if (e->m_radius + e->m_center.z <= pHi) {
                if (e->m_center.z - e->m_radius < pLo)
                    pLo = e->m_center.z - e->m_radius;
            } else {
                pHi = e->m_radius + e->m_center.z;
            }
        }
    }
    if (colModel->m_vecMax.z < pHi)
        CVehicle::m_aSpecialColModel[slot].m_vecMax.z = pHi; // hyd[5] of the old view: +0x14
    if (pLo < colModel->m_vecMin.z)
        CVehicle::m_aSpecialColModel[slot].m_vecMin.z = pLo; // hyd[2] of the old view: +0x8
    result = true;
    return result;
}
