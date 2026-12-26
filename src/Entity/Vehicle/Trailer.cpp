// 0x703db0-0x70556b: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Trailer.h"
#include "ColData.h"
#include "ColLine.h"
#include "CollisionTests.h"
#include "ColModel.h"
#include "Maths.h"
#include "Pickups.h"
#include "rw_api.h"
#include "Train.h"
#include "Vehicle.h"
#include "World.h"

float TRAILER_TOWED_MINRATIO = 0.9f; // 0x94b4f0
float CTrailer::m_fTrailerSuspensionForce = 1.5f; // 0x94b4e8
float RELINK_TRAILER_DIFF_LIMIT_XY = 0.4f; // 0x94b4f4
float RELINK_TRAILER_DIFF_LIMIT_Z = 1.0f; // 0x94b4f8
float CTrailer::m_fTrailerDampingForce = 0.1f; // 0x94b4ec the support legs' spring damping (name from behaviour: 0x704800 passes it to ApplySpringDamping)

// 0x703f50
void CTrailer::ResetSuspension() {
    CAutomobile::ResetSuspension();
    field_9e0 = 1.0f;
    field_9e4 = 1.0f;
    if (m_pTowingVehicle && field_9ec > -1000.0f)
        field_9ec = 0.0f;
    else
        field_9ec = 1.0f;
}

// 0x703f90
bool CTrailer::GetTowHitchPos(CVector* out, bool flag, CVehicle* other) {
    CVector tmp;
    CBaseModelInfo* info = gModelInfos[m_modelIndex];
    CVehicleStructure* rw = ((CVehicleModelInfo*)info)->m_pVehicleStruct; // +0x5c of the model info
    *out = rw->m_avDummyPos[9]; // +0x6c..+0x74 of the structure: dummy 9, copied as its three floats
    if (other != 0 && other->m_modelIndex == 0x20d) return false;
    if (out->x == 0.0f && out->y == 0.0f && out->z == 0.0f) {
        if (flag == 0) return false;
        out->x = 0.0f;
        out->y = info->m_pColModel->m_vecMax.y + 1.0; // colmodel +0x10
        out->z = 0.5 - this->m_fFrontHeightAboveRoad;
    }
    CVector* r = MultiplyMatrixWithVector(&tmp, (CMatrix*)m_matrix, out);
    out->x = r->x;
    out->y = r->y;
    out->z = r->z;
    return true;
}

// 0x704090
bool CTrailer::BreakTowLink() {
    if (m_pTowingVehicle != 0) {
        m_pTowingVehicle->GetVehicleAudio().AddAudioEvent(0x72, 0.0f);
    }
    if (m_pTowingVehicle != 0) {
        if (m_pTowingVehicle->m_pVehicleBeingTowed != 0) {
            m_pTowingVehicle->m_pVehicleBeingTowed->CleanUpOldReference((CEntity**)&m_pTowingVehicle->m_pVehicleBeingTowed);
            m_pTowingVehicle->m_pVehicleBeingTowed = 0;
        }
        ((CEntity*)m_pTowingVehicle)->CleanUpOldReference((CEntity**)&m_pTowingVehicle);
        m_pTowingVehicle = 0;
    }
    unsigned char type = m_typeStatus >> 3;
    if (type != 10 && type != 11) return false;
    m_typeStatus = (m_typeStatus & 7) | 0x20;
    return true;
}

static inline float TrailerMax(float a, float b) { return b > a ? b : a; }
static inline float TrailerMin(float a, float b) { return b < a ? b : a; }

// field_9ec is how far the support legs are out (0..1, -1000 = no legs); field_9f0 the floor for the two
// support wheel ratios (+0x9e0, +0x9e4).
// 0x703db0
void CTrailer::ProcessControl() {
    CAutomobile::ProcessControl();
    if (GetWasPostponed())
        return;
    if (field_9ec == -1000.0f)
        return;

    if (m_pTowingVehicle && field_9ec > 0.0f) {
        field_9ec = TrailerMax(field_9ec - gTimeStep * 0.002f, 0.0f);
    } else if (!m_pTowingVehicle && field_9ec < 1.0f) {
        if (field_9ec > 0.1f)
            field_9ec = TrailerMin(field_9ec + gTimeStep * 0.002f, 1.0f);
        else
            field_9ec += gTimeStep * 0.0005f;
        m_restFrames = 0;
    }

    unsigned char status = m_typeStatus >> 3;
    if (status == 10 || status == 11)
        field_9f0 = TRAILER_TOWED_MINRATIO > field_9ec ? TRAILER_TOWED_MINRATIO : field_9ec;
    else
        field_9f0 = field_9ec;
    field_9e0 = field_9f0;
    field_9e4 = field_9f0;
}

// the trailer's destructor body is inlined into its deleting destructor (the vehicle destructor 0x6d40e0 runs, then the free)
CTrailer::~CTrailer() {}
// 0x704260 target: ??_GCTrailer@@UAEPAXI@Z

// Field offsets follow the original object layout.

// 0x7046e0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
bool CTrailer::ProcessAI(int* param_2) {
    CTrailer* param_1 = (CTrailer*)(intptr_t)this;
    float fVar1;
    float fVar2;
    bool bVar3;
    unsigned char bVar4;
    long double fVar5;

    bVar3 = CAutomobile::ProcessAI(param_2);
    bVar4 = param_1->m_typeStatus >> 3;
    if ((bVar4 == 4) &&
        (0.5f < this->field_9ec ||
          (-1000.0 == (double)this->field_9ec))) {
        ScanForTowLink();
        return bVar3;
    }
    if ((bVar4 == 10) && (this->m_pTowingVehicle != 0)) {
        if ((double)this->field_9ec != -1000.0) {
            this->m_brakePedal = this->m_pTowingVehicle->m_brakePedal;
            return bVar3;
        }
        fVar5 = (long double)this->m_pTowingVehicle->GetHeading();
        fVar1 = (float)fVar5;
        fVar5 = (long double)this->GetHeading();
        fVar2 = (float)fVar5;
        if (fVar2 + (float)3.1415927410125732 < fVar1) {
            this->m_steerAngle = (fVar1 - (float)6.2831854820251465) - fVar2;
            return bVar3;
        }
        if (fVar1 < fVar2 - (float)3.1415927410125732) {
            fVar1 = fVar1 + (float)6.2831854820251465;
        }
        this->m_steerAngle = fVar1 - fVar2;
        return bVar3;
    }
    return bVar3;
}

// speed along the up vector of the matrix (inlined; the original re-evaluates it in each arm, one stored temp per call)
static float TrailerUpDotSpeed(CMatrix* mtx, CVector* v) {
    return v->y * mtx->up.y + mtx->up.x * v->x + v->z * mtx->up.z;
}

// 0x704c30
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CTrailer::PreRender() {
    bool bVar2;
    CVector pos; // Ghidra had local_24 / local_20 / local_1c
    float local_93f578;
    float local_93f584;

    CAutomobile::PreRender();
    CColData* colData = gModelInfos[this->m_modelIndex]->m_pColModel->m_pColData; // colmodel +0x2c
    CMatrix local_6c; // Ghidra split it into local_6c[48], two floats (its pos.x / pos.y) and local_2c / local_28 (the attached rw matrix and its owner flag, cleared by the inline ctor)
    if (((this->m_aCarNodes[20] != 0) && ('\x04' < colData->m_nNoOfLines)) &&
        ((this->m_vecMoveSpeed.x != 0.0 ||
           (((this->m_vecMoveSpeed.y != 0.0 || (this->m_vecMoveSpeed.z != 0.0)) ||
              (this->m_vecTurnSpeed.x != 0.0)) ||
             (this->m_vecTurnSpeed.y != 0.0 || (this->m_vecTurnSpeed.z != 0.0)))) ||
          (this->m_restFrames == 0))) {
        local_6c.Attach(&this->m_aCarNodes[20]->modelling, false);
        local_93f584 = (this->field_9e4 + this->field_9e0) * (float)0.5;
        pos = local_6c.pos;
        if (local_93f584 > this->field_9ec) {
            local_93f584 = this->field_9ec;
        }
        CColLine* lines = colData->m_pLines; // the suspension line records; lines[4] is at +0x80
        local_93f578 = local_6c.pos.y / lines[4].start.y;
        local_93f584 = (lines[4].end.z - lines[4].start.z) * local_93f584 +
                   lines[4].start.z;
        pos.z = local_93f584 * local_93f578 - (1.0 - local_93f578) * this->m_fFrontHeightAboveRoad;
        if (pos.z > this->field_9e8) {
            pos.z = this->field_9e8;
        }
        local_6c.SetTranslate(pos.x, pos.y, pos.z);
        local_6c.UpdateRW();
    }
    if (this->m_modelIndex == 0x262) {
        if ((float)TWO_PI < this->m_fPropRotate) {
            this->m_fPropRotate = this->m_fPropRotate - (float)TWO_PI;
        }
        CMatrix* mtx = this->m_matrix;
        // clamp of the speed along up to [0, 0.1], written as the original's nested conditionals (the dot product is re-evaluated in each arm)
#define TRAILER_UPDOT TrailerUpDotSpeed(mtx, &this->m_vecMoveSpeed)
        local_93f584 = (0.1f < TRAILER_UPDOT) ? 0.1f : TRAILER_UPDOT;
        local_93f584 = (local_93f584 < 0.0) ? 0.0f : ((0.1f < TRAILER_UPDOT) ? 0.1f : TRAILER_UPDOT);
#undef TRAILER_UPDOT
        local_93f578 = this->m_fPropRotate - local_93f584 * gTimeStep;
        this->m_fPropRotate = local_93f578;
        this->SetComponentRotation(this->m_aCarNodes[21], 0, local_93f578, true);
    }
    return;
}

// 0x704f10
bool CTrailer::GetTowBarPos(CVector* a0, bool param_3, CVehicle*) {
    CVector local_10;
    CVector* puVar1;

    if (((param_3 == '\0') && (m_modelIndex != 0x25e)) &&
        (m_modelIndex != 0x25f)) {
        return 0;
    }
    a0->x = 0.0f;
    // the original stores these as floats (the draft's dword stores converted them to integers)
    a0->y = gModelInfos[m_modelIndex]->m_pColModel->m_vecMin.y - -0.05000000074505806; // colmodel +0x4
    a0->z = 0.5 - m_fFrontHeightAboveRoad;
    puVar1 = MultiplyMatrixWithVector(&local_10, m_matrix, a0);
    *a0 = *puVar1;
    return 1;
}

// 0x704fa0
bool CTrailer::SetTowLink(CAutomobile* a0, int a1) {
    CEntity* other = (CEntity*)(intptr_t)a0;
    char flag = (char)a1;
    if (other == 0) return false;
    unsigned char type = m_typeStatus >> 3;
    if (type != 3 && type != 10 && type != 4) return false;
    m_typeStatus = (m_typeStatus & 7) | 0x50;
    CVehicle** slot = &m_pTowingVehicle;
    *slot = (CVehicle*)other;
    other->RegisterReference((CEntity**)slot);
    CVehicle** slot2 = &((CVehicle*)other)->m_pVehicleBeingTowed; // +0x4c8
    *slot2 = this;
    ((CEntity*)this)->RegisterReference((CEntity**)slot2);
    ((CPhysical*)this)->RemoveFromMovingList();
    ((CPhysical*)other)->RemoveFromMovingList();
    ((CPhysical*)this)->AddToMovingList();
    ((CPhysical*)other)->AddToMovingList();
    if (flag == 0) {
        ((CVehicle*)other)->UpdateTractorLink(1, 0);
    } else {
        // the original stores 0.0 here when the sentinel compare says "above -1000.0"
        if ((double)this->field_9ec > -1000.0) this->field_9ec = 0.0f;
        float local_c;
        if (other->m_matrix != 0) {
            local_c = (float)atan2((double)-other->m_matrix->up.x, (double)other->m_matrix->up.y);
        } else {
            local_c = other->m_placement.heading;
        }
        if (this->m_matrix != 0) {
            this->m_matrix->SetRotateZOnly(local_c);
        } else {
            this->m_placement.heading = local_c;
        }
        CVector vA = CVector(0.0f, 0.0f, 0.0f);
        CVector vB = CVector(0.0f, 0.0f, 0.0f);
        if (!GetTowHitchPos(&vA, true, this)) return false;
        if (!((CVehicle*)other)->GetTowBarPos(&vB, true, this)) return false;
        CVector* P = (this->m_matrix != 0) ? &this->m_matrix->pos : this->m_placement.GetPos();
        vA.x -= P->x;
        vA.y -= P->y;
        vA.z -= P->z;
        CVector tmp = CVector(vB.x - vA.x, vB.y - vA.y, vB.z - vA.z);
        ((CPlaceable*)this)->SetPosnV(&tmp);
        this->m_vecMoveSpeed.x = ((CPhysical*)other)->m_vecMoveSpeed.x;
        this->m_vecMoveSpeed.y = ((CPhysical*)other)->m_vecMoveSpeed.y;
        this->m_vecMoveSpeed.z = ((CPhysical*)other)->m_vecMoveSpeed.z;
        ((CAutomobile*)this)->AutomobileSetup();
    }
    ((CVehicle*)other)->GetVehicleAudio().AddAudioEvent(0x71, 0.0f);
    return true;
}

// 0x7054c0
CTrailer::CTrailer(int model, int createdBy) : CAutomobile(model, createdBy, false) {
    field_9e0 = 1.0f;
    field_9e4 = 1.0f;
    field_9ec = 1.0f;
    field_9f0 = 1.0f;
    this->m_nVehicleSubType = 11;
    if (m_modelIndex == 0x25e || m_modelIndex == 0x25f) field_9ec = -1000.0f;
    SetupSuspensionLines();
    m_typeStatus = (m_typeStatus & 7) | 0x20;
}


// CVector(x, y, z): inline in the original (CVector here is an aggregate)
static inline CVector V3_704(float x, float y, float z) {
    CVector v;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}
static inline CVector Mul_704(const CVector& v, float f) { return V3_704(v.x * f, v.y * f, v.z * f); }
static inline CVector Neg_704(const CVector& v) { return V3_704(-v.x, -v.y, -v.z); }
static inline CVector Sub_704(const CVector& a, const CVector& b) { return V3_704(a.x - b.x, a.y - b.y, a.z - b.z); }

// 0x705160
int CTrailer::ProcessEntityCollision(CEntity* other, CColPoint* param3) {
    if (this->field_9ec == (float)-1000.0) {
        return ((CAutomobile*)this)->CAutomobile::ProcessEntityCollision(other, param3);
    }
    if ((m_typeStatus & 0xf8) != 0x10) {
        this->m_vehicleFlagBytes[3] |= 1;
    }
    CColModel* local_10 = GetColModel();
    CColData* local_8 = local_10->m_pColData;
    float ratios[6]; // the six line ratios: four wheels, then the two support legs (field_9e0/9e4)
    for (int k = 0; k < 4; k++) ratios[k] = m_fWheelsSuspensionCompression[k];
    ratios[4] = this->field_9e0;
    ratios[5] = this->field_9e4;
    int local_93f584 = 0;
    unsigned char bVar6 = other->m_typeStatus & 7;
    if ((this->m_physicalFlags & 0x9000) != 0 || bVar6 == 3 || bVar6 == 2) {
        local_8->m_nNoOfLines = 0;
    }
    short sVar12 = -1;
    short sVar5 = -1;
    if (this->m_pTowingVehicle == other || this->m_pVehicleBeingTowed == other) {
        sVar12 = local_8->m_nNumTriangles;
        local_8->m_nNumTriangles = 0;
        CColModel* o = other->GetColModel();
        sVar5 = o->m_pColData->m_nNumTriangles;
        o = other->GetColModel();
        o->m_pColData->m_nNumTriangles = 0;
    }
    if (other->m_matrix == 0) {
        other->AllocateMatrix();
        other->m_placement.UpdateMatrix(other->m_matrix);
    }
    CMatrix* local_93f578 = this->m_matrix;
    int local_c;
    CColPoint local_144[6]; // 4 contact points then 2 more
    local_c = ProcessColModels(local_93f578, local_10, other->m_matrix,
                                      other->GetColModel(), param3, local_144, ratios, false);
    if (sVar12 > -1) local_8->m_nNumTriangles = sVar12;
    if (sVar5 > -1) other->GetColModel()->m_pColData->m_nNumTriangles = sVar5;

    if (local_8->m_nNoOfLines == 0) {
        local_8->m_nNoOfLines = 6;
    } else {
        // first loop: the four contact points against this->+0x7d4..0x7e0
        float* f7d4 = m_fWheelsSuspensionCompression;
        CColPoint* cp = local_144;               // 0x2c per contact point
        CVector* dst = m_vWheelCollisionPos;
        CEntity** slot = m_apWheelCollisionEntity; // one slot per point
        for (int i = 0; i < 4; i++) {
            CColPoint* wp = &m_wheelColPoint[i]; // 0x2c per source point
            float v = ratios[i];
            if (v < 1.0f && v < f7d4[i]) {
                local_93f584++;
                f7d4[i] = v; // decomp shows an int store here; kept as float, check
                wp->Assign(cp);
                m_anCollisionLighting[i] = wp->field_24[1];
                bVar6 = other->m_typeStatus & 7;
                if (bVar6 == 2 || bVar6 == 4) {
                    slot[0] = other;
                    other->RegisterReference(slot);
                    *dst = Sub_704(wp->point, *((CPlaceable*)other)->GetPosition());
                }
                m_nContactSurface = wp->surfaceB;
                if ((other->m_typeStatus & 7) == 1) {
                    this->m_pEntityWeAreOn = other;
                    unsigned int* f1c = &m_flags;
                    unsigned int o1c = other->m_flags;
                    *f1c = *f1c ^ ((*f1c ^ o1c) & 0x40000000);
                    *f1c = ((o1c ^ *f1c) & 0x7fffffff) ^ o1c;
                }
            }
            dst++;
            cp++;
            slot++;
        }
        // second loop: the two entries at this->+0x9e0 / +0x9e4
        float* f9e0 = &field_9e0;
        CColPoint* cp2 = local_144 + 4;
        CColPoint* dst2 = field_988;
        for (int i = 0; i < 2; i++) {
            float v = ratios[4 + i];
            if (v < 1.0f && v < f9e0[i]) {
                f9e0[i] = v;
                local_93f584++;
                dst2->Assign(cp2);
            }
            cp2++;
            dst2++;
        }
    }
    if (0 < local_c || 0 < local_93f584) {
        AddCollidedEntity(other);
        if ((other->m_typeStatus & 7) != 1) {
            ((CPhysical*)other)->AddCollidedEntity(this);
        }
        bVar6 = other->m_typeStatus & 7;
        if (0 < local_c && (bVar6 == 1 || (bVar6 == 4 && (((CPhysical*)other)->m_physicalFlags & 4) != 0))) {
            this->m_flags |= 0x1000;
        }
    }
    return local_c;
}

// ---- Drafts (0x704110, 0x704290, 0x704800). Placeholders where names are unknown. ----

// 0x704110
void CTrailer::ScanForTowLink() {
    CEntity* param_1 = this; // the object's address for the vtable calls below
    CVector a;
    CVector b;
    CVector d;
    CEntity* local_70[16];
    short local_8[2];
    CEntity* piVar1;
    short sVar3;
    char cVar2;

    if (m_pTowingVehicle != 0) return;
    cVar2 = IsPlaybackGoingOnForCar(this);
    if (cVar2 != 0) return;
    if (m_modelIndex == 0x262) return;

    a.x = a.y = a.z = 0.0f;
    b.x = b.y = b.z = 0.0f;
    cVar2 = GetTowHitchPos(&a, false, this);
    if (cVar2 == 0) return;

    FindObjectsByPositionInRange(&a, 10.0f, true, local_8, 0x10, local_70, false, true, false, false, false);
    sVar3 = 0;
    if (0 < local_8[0]) {
        do {
            piVar1 = local_70[sVar3];
            if (piVar1 != param_1 &&
                (cVar2 = ((CVehicle*)piVar1)->GetTowBarPos(&b, false, this), cVar2 != 0)) {
                d.x = a.x - b.x;
                d.y = a.y - b.y;
                d.z = a.z - b.z;
                float dist2 = d.x * d.x + d.y * d.y;
                float dist = sqrtf(dist2);
                float absz = d.z < 0.0f ? -d.z : d.z;
                if (dist < RELINK_TRAILER_DIFF_LIMIT_XY && absz < RELINK_TRAILER_DIFF_LIMIT_Z) {
                    SetTowLink((CAutomobile*)piVar1, 0);
                    return;
                }
            }
            sVar3 = sVar3 + 1;
            if (local_8[0] <= sVar3) return;
        } while (true);
    }
}

// 0x704290
void CTrailer::SetupSuspensionLines() {
    CVehicleModelInfo* info = (CVehicleModelInfo*)gModelInfos[this->m_modelIndex];
    CColModel* col = GetColModel();
    CColData* blk = col->m_pColData;
    RwMatrix local_74;
    CVector wheel;
    CVector corner;
    float l1, l2;
    float fVar1, fVar3, fVar4;
    float local_20;

    if (-1000.0 == this->field_9ec) {
        CAutomobile::SetupSuspensionLines();
        return;
    }
    if (blk->m_pLines == 0) {
        blk->m_nNoOfLines = 6;
        blk->m_pLines = (CColLine*)RwMalloc(6 * sizeof(CColLine), 0);
    }
    CColLine* lines = blk->m_pLines; // 6 records: the four wheels' suspension lines, then two more (0x80..0xbf)
    tHandlingData* mp = this->m_pHandling;
    for (int i = 0; i < 4; i++) {
        info->GetWheelPosn(i, &wheel, false);
        this->m_wheelPosition[i] = wheel.z;
        wheel.z = wheel.z + mp->m_fSuspensionUpperLimit;
        lines[i].start = wheel;
        double span = (double)(mp->m_fSuspensionLowerLimit - mp->m_fSuspensionUpperLimit);
        float t = info->GetWheelSize(true);
        wheel.z = (float)(span - (double)t * 0.5 + (double)wheel.z);
        lines[i].end = wheel;
        this->m_aSuspensionSpringLength[i] = mp->m_fSuspensionUpperLimit - mp->m_fSuspensionLowerLimit;
        this->m_aSuspensionLineLength[i] = lines[i].start.z - lines[i].end.z;
    }

    if (lines[0].end.z < col->m_vecMin.z) {
        col->m_vecMin.z = lines[0].end.z;
    }
    l1 = sqrtf(col->m_vecMin.z * col->m_vecMin.z + col->m_vecMin.x * col->m_vecMin.x + col->m_vecMin.y * col->m_vecMin.y);
    fVar1 = col->m_vecMax.x * col->m_vecMax.x;
    l2 = sqrtf(col->m_vecMax.y * col->m_vecMax.y + fVar1 + col->m_vecMax.z * col->m_vecMax.z);
    if (l1 <= l2) {
        l1 = sqrtf(col->m_vecMax.y * col->m_vecMax.y + fVar1 + col->m_vecMax.z * col->m_vecMax.z);
    }
    if (col->m_boundSphere.m_radius < l1) {
        col->m_boundSphere.m_radius = l1;
    }

    RwFrame* node = this->m_aCarNodes[20];
    if (node != 0) {
        local_74 = node->modelling; // the 16 words of the matrix (flags and pads included), one struct copy
        RwFrame* anc = ((RwObject*)node)->parent; // RwObject::parent at +4 (RW SDK name)
        do {
            if (anc == 0) break;
            RwMatrixTransform(&local_74, &anc->modelling, rwCOMBINEPOSTCONCAT);
            anc = ((RwObject*)anc)->parent;
        } while (anc != node);
        this->field_9e8 = local_74.pos.z;
    }
    corner = col->m_vecMax;
    corner.x = col->m_vecMin.x;
    corner.z = col->m_vecMax.z;
    lines[4].start = corner;
    corner.z = col->m_vecMin.z;
    lines[4].end = corner;
    corner.x = (float)(corner.x * -1.0);
    corner.z = col->m_vecMax.z;
    lines[5].start = corner;
    corner.z = col->m_vecMin.z;
    lines[5].end = corner;

    float fz = lines[0].start.z;
    float ay = lines[4].start.y;
    fVar3 = (ay < 0 ? -ay : ay) /
            ((lines[1].start.y + lines[0].start.y < 0 ? -(lines[1].start.y + lines[0].start.y) : (lines[1].start.y + lines[0].start.y)) * (float)0.5 +
             (ay < 0 ? -ay : ay));
    fVar4 = (this->m_aSuspensionSpringLength[0] *
                 (1.0f - fVar3 / (this->m_pHandling->m_fSuspensionForceLevel * (float)4.0)) -
             fz) +
            info->m_fWheelSizeFront * (float)0.5; // m_fWheelSizeFront (+0x40)
    this->m_fFrontHeightAboveRoad = fVar4;
    this->m_fRearHeightAboveRoad = fVar4;
    fVar1 = lines[4].start.z;
    local_20 = (fVar4 + fVar1) / (1.0f - (1.0f - fVar3) / (CTrailer::m_fTrailerSuspensionForce + CTrailer::m_fTrailerSuspensionForce));
    lines[4].end.z = fVar1 - local_20;
    lines[5].end.z = lines[4].end.z;

    for (int i = 0; i < 4; i++) {
        float t2 = info->GetWheelSize(true);
        this->m_wheelPosition[i] = (t2 * (float)0.5 - this->m_fFrontHeightAboveRoad);
    }
}

// 0x704800
// The two support legs (used while field_9ec != -1000): a spring at each leg's colpoint (field_988[i],
// compression field_9e0[i] against field_9f0), its damping, then one wheel pair driven by the legs.
void CTrailer::ProcessSuspension() {
    ((CAutomobile*)this)->CAutomobile::ProcessSuspension();
    if (-1000.0 == this->field_9ec) return;
    float force[2];
    CVector speeds[2];
    CVector pts[2];
    for (int i = 0; i < 2; i++) {
        force[i] = 0.0f;
        speeds[i] = V3_704(0.0f, 0.0f, 0.0f);
        pts[i] = V3_704(0.0f, 0.0f, 0.0f);
    }
    float* ratio = &this->field_9e0;
    for (int i = 0; i < 2; i++) {
        if (ratio[i] < this->field_9f0 && this->field_9f0 > 0.1f) {
            CVector* at = &m_matrix->at;
            float dy = at->y * -1.0f;
            float dz = at->z * -1.0f;
            CVector dir;
            dir.x = at->x * -1.0f;
            dir.y = dy;
            dir.z = dz;
            pts[i] = Sub_704(field_988[i].point, *GetPosition());
            ApplySpringCollision(CTrailer::m_fTrailerSuspensionForce, &dir, &pts[i], ratio[i] / this->field_9f0, 1.0f, &field_988[i].normal, &force[i]);
        }
    }
    for (int i = 0; i < 2; i++) {
        if (ratio[i] < this->field_9f0 && this->field_9f0 > 0.1f)
            speeds[i] = GetSpeedAtPoint(pts[i]);
    }
    for (int i = 0; i < 2; i++) {
        if (ratio[i] < this->field_9f0 && this->field_9f0 > 0.1f) {
            CVector* at = &m_matrix->at;
            float dy = at->y * -1.0f;
            float dz = at->z * -1.0f;
            CVector dir;
            dir.x = at->x * -1.0f;
            dir.y = dy;
            dir.z = dz;
            if (field_988[i].normal.z > 0.35f)
                dir = Neg_704(field_988[i].normal);
            ApplySpringDamping(CTrailer::m_fTrailerDampingForce, force[i], &dir, &pts[i], &speeds[i]);
        }
    }
    unsigned char type = m_typeStatus >> 3;
    if (type == 10 || type == 11) return;
    unsigned char saved[2];
    for (int i = 0; i < 2; i++) {
        saved[i] = m_damageManager.GetWheelStatus(i);
        if (ratio[i] < this->field_9f0 && this->field_9f0 > 0.1f) {
            speeds[i] = GetSpeedAtPoint(pts[i]);
            m_damageManager.SetWheelStatus(i, 0);
        } else
            m_damageManager.SetWheelStatus(i, 2);
    }
    ProcessCarWheelPair(0, 1, 0.0f, speeds, pts, m_pHandling->m_fTractionMultiplier * gGameAccelerationConstX10_Train1 * 0.25, 0.0f, 1000.0f, 1);
    m_damageManager.SetWheelStatus(0, saved[0]);
    m_damageManager.SetWheelStatus(1, saved[1]);
}
