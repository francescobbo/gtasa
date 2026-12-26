// Boundary: unproven: objmap low confidence; split by road block creation (0x466360-0x467d80).
#include "Common.h"
#include "ColPoint.h"
#include "PedIntelligence.h"
#include "DataGlobals.h"
#include "StreamingInfo_407.h"
// 0x466292-0x468550: trivial functions
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include <math.h>
#include "PathNode.h"
#include <string.h>
#include <stdlib.h>
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "Pool.h"
#include "Matrix.h"
#include "Wanted.h"
#include "FireMgr.h"
#include "rw_min.h"
#include "World.h"
#include "Object.h"
#include "Automobile.h"
#include "Camera.h"
#include "DecisionMakers.h"
#include "BaseModelInfo.h"
#include "ColModel.h"
#include "Timer.h"
#include "PointRoute.h"
#include "PatrolRoute.h"
#include "FlagByteTable.h"
#include "CameraCutFlags.h"
#include "QueuedRoadBlock.h"
#include "NodeAddress.h"
#include "RGBA.h"
#include "PathFind.h"
#include "CarRoadLinks.h"
#include "FindPlayer.h"
#include "PedPopulation.h"
#include "Streaming.h"
#include "VisibilityPlugins.h"
#include "RoadBlocks.h"
#include "TaskComplexWanderCop.h"





// road blocks while wanted in a vehicle: a 16th of the road block nodes (0xabaf30, count 0xabaf20, done
// flags 0xabadd8) per frame within 90 m get a block across the road (two around a median, or one spanning
// to a matching node within 30 m with no line-of-sight hit); then one of the 16 queued blocks (0xabb448,
// 0x1c each) is placed once the player is back within 90 m
int gNumRoadBlocks; // 0xabaf20
char gRoadBlockDone[0x145]; // 0xabadd8
char gRoadBlocksActive; // 0xabaf24
CQueuedRoadBlock gScriptRoadBlocks[16]; // 0xabb448

static CVector Add_467(const CVector& p, const CVector& d, float s) {
    CVector r;
    r.x = p.x + s * d.x;
    r.y = p.y + s * d.y;
    r.z = p.z + s * d.z;
    return r;
}

// 0x466360
void CreateRoadBlockBetween_467(CVector a, CVector b, char flag) {
    CMatrix mat;
    mat.m_attached = 0;
    mat.m_ownsAttached = 0;

    CVector diff;
    diff.x = b.x - a.x;
    diff.y = b.y - a.y;
    diff.z = b.z - a.z;
    float dist = sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);

    CVector dir = diff;
    float half = (float)0.5;
    CVector mid;
    mid.x = (a.x + b.x) * half;
    mid.y = (a.y + b.y) * half;
    mid.z = (a.z + b.z) * half;

    dir.Normalise();

    CVector perp;
    perp.x = dir.y;
    perp.y = -dir.x;
    perp.z = 0.0f;
    perp.Normalise();

    CVector playerPos;
    CVector* pPos = FindPlayerCoors(&playerPos, -1);
    float dot = perp.x * (pPos->x - mid.x) + perp.y * (pPos->y - mid.y) + perp.z * (pPos->z - mid.z);
    if (dot < 0.0f) {
        float neg = (float)-1.0;
        perp.x *= neg;
        perp.y *= neg;
        perp.z *= neg;
    }

    int modelId;
    if (!flag) {
        CWanted* wanted = FindPlayerWanted(-1);
        if (wanted->AreArmyRequired()) {
            modelId = 433; // barracks
        } else if (FindPlayerWanted(-1)->AreFbiRequired()) {
            modelId = 490; // fbiranch
        } else if (FindPlayerWanted(-1)->AreSwatRequired()) {
            modelId = 427; // enforcer
        } else {
            modelId = GetLoadedCopCar(0);
        }
        if (gStreamingInfo[modelId].loadState != 1) {
            modelId = GetLoadedCopCar(0);
        }
        if (modelId == 523) {
            return;
        }
    } else {
        modelId = PickRiotRoadBlockCar();
        if (modelId == -1) {
            return;
        }
    }

    CColModel* colBox = gModelInfos[modelId]->m_pColModel;
    CVector bbMin, bbMax;
    bbMin.x = colBox->m_vecMin.x;
    bbMin.y = colBox->m_vecMin.y;
    bbMin.z = colBox->m_vecMin.z;
    bbMax.x = colBox->m_vecMax.x;
    bbMax.y = colBox->m_vecMax.y;
    bbMax.z = colBox->m_vecMax.z;

    float vehWidth = (bbMax.x - bbMin.x) + (float)2.0;
    float vehLen = (bbMax.y - bbMin.y) + (float)0.20000000298023224;
    if (flag) {
        vehLen += (float)0.5;
    }

    unsigned char orientedPerp[8];
    float remDist = dist;
    int numVehs = 0;
    for (int i = 0; i < 5; ++i) {
        if (modelId == 433 || flag) {
            orientedPerp[i] = 0;
        } else {
            orientedPerp[i] = (unsigned char)(rand() & 1);
        }
        float slotLen = orientedPerp[i] ? vehWidth : vehLen;
        if (remDist < slotLen) {
            break;
        }
        remDist -= slotLen;
        ++numVehs;
        if (numVehs == 5) {
            break;
        }
    }

    float gap = remDist / (float)(numVehs + 1);
    float offset = gap;
    if (numVehs > 0) {
        float halfLen = vehLen * (float)0.5;
        float stepAfter = gap + halfLen;
        for (int i = 0; i < numVehs; ++i) {
            bool flipped = false;
            float angle;
            if (!orientedPerp[i]) {
                offset += halfLen;
                if (flag) {
                    flipped = ((unsigned char)rand()) < 0x40;
                }
                mat.up = dir;
                if (flipped) {
                    mat.right.x = 0.0f;
                    mat.right.y = 0.0f;
                    mat.right.z = 1.0f;
                    mat.at.x = -dir.y;
                    mat.at.y = dir.x;
                    mat.at.z = 0.0f;
                } else {
                    mat.right.x = dir.y;
                    mat.right.y = -dir.x;
                    mat.right.z = 0.0f;
                    mat.at.x = 0.0f;
                    mat.at.y = 0.0f;
                    mat.at.z = 1.0f;
                }
                if (rand() & 1) {
                    if (flipped) {
                        mat.RotateY(3.1415927f);
                    } else {
                        mat.RotateZ(3.1415927f);
                    }
                }
                unsigned char r = (unsigned char)rand();
                if (!flag) {
                    angle = ((float)r - (float)128.0) * (float)0.003000000026077032;
                } else {
                    angle = ((float)r - (float)128.0) * (float)0.006000000052154064;
                }
            } else {
                offset += vehWidth * (float)0.5;
                mat.up = perp;
                mat.right.x = perp.y;
                mat.right.y = -perp.x;
                mat.right.z = 0.0f;
                mat.at.x = 0.0f;
                mat.at.y = 0.0f;
                mat.at.z = 1.0f;
                unsigned char r = (unsigned char)rand();
                if (!flag) {
                    angle = ((float)r - (float)128.0) * (float)0.0020000000949949026;
                } else {
                    angle = ((float)r - (float)128.0) * (float)0.004000000189989805;
                }
            }
            mat.RotateZ(angle);
            mat.SetTranslateOnly(offset * dir.x + a.x, offset * dir.y + a.y, offset * dir.z + a.z);
            float minZ = flipped ? bbMin.x : bbMin.z;
            mat.pos.z += ((float)0.30000001192092896 - minZ);
            offset += stepAfter;

            CVector tmpMin, tmpMax;
            tmpMin = Multiply3x3_VM(bbMin, mat);
            CVector worldMin;
            worldMin.x = tmpMin.x + mat.pos.x;
            worldMin.y = tmpMin.y + mat.pos.y;
            worldMin.z = tmpMin.z + mat.pos.z;

            tmpMax = Multiply3x3_VM(bbMax, mat);
            CVector worldMax;
            worldMax.x = tmpMax.x + mat.pos.x;
            worldMax.y = tmpMax.y + mat.pos.y;
            worldMax.z = tmpMax.z + mat.pos.z;

            if (IsAreaClearForRoadBlock(worldMin, worldMax)) {
                if (!flag || (!flipped && ((unsigned char)rand()) > 0x3f)) {
                    CAutomobile* veh = new CAutomobile(modelId, 1, true);
                    veh->m_typeStatus = (veh->m_typeStatus & 7) | 0x20;

                    float heightAboveRoad = veh->GetHeightAboveRoad();
                    mat.pos.z += (float)(heightAboveRoad - 0.6000000238418579);

                    veh->m_matrix->CMatrix::operator=(mat);
                    veh->AutomobileSetup();
                    veh->SetIsStatic(0);

                    RwObject* rwObj = veh->m_rwObject;
                    if (rwObj) {
                        RwMatrix* rwMat = &rwObj->parent->modelling;
                        CMatrix* entMat = veh->m_matrix;
                        if (!entMat) {
                            ((CPlaceable*)veh)->m_placement.UpdateRwMatrix(rwMat); // 0x560070 reads this+0xc: the placement at +4
                        } else {
                            entMat->UpdateRwMatrix(rwMat);
                        }
                    }

                    veh->m_nDoorLock = 1;
                    JoinCarWithRoadSystem(veh);
                    veh->m_vehicleLowerFlagBytes[0] |= 0x40;
                    veh->m_autoPilot.m_speed = 0.0f;
                    veh->m_vehicleFlagBytes[0] &= 0xe7;
                    bool onFire = false;
                    veh->m_autoPilot.m_nCarMission = 0;
                    veh->m_autoPilot.m_nTempAction = 0;
                    veh->m_autoPilot.m_nCurrentLane = 0;
                    veh->m_autoPilot.m_nNextLane = 0;
                    veh->m_autoPilot.m_nCruiseSpeed = 0;

                    if (!flag) {
                        if (((CVehicle*)veh)->UsesSiren() && (rand() & 1)) {
                            veh->m_vehicleLowerFlagBytes[1] |= 0x80;
                        }
                    } else {
                        int r = (int)((float)(unsigned short)rand() * (float)0.000030517578125);
                        if (r == 0) {
                            veh->SetTotalDamage(1);
                        } else {
                            veh->BlowUpCarCutSceneNoExtras(1, 1, 1, 1);
                            veh->m_nTimeWhenBlowedUp += 1000000;
                            onFire = true;
                        }
                    }

                    CMatrix* vMat = veh->m_matrix;
                    if (vMat->at.z <= (float)0.9399999976158142) {
                        delete veh;
                    } else {
                        SetClumpPluginInt(veh->m_rwObject, 0);
                        WorldAdd((CEntity*)veh);
                        veh->m_vehicleFlagBytes[2] |= 0x10;
                        veh->m_nTimeTillWeNeedThisCar = gTimeMs + 7000;
                        veh->m_nNumPedsForRoadBlock = (numVehs < 4) ? 2 : 1;

                        if (!orientedPerp[i]) {
                            CVector* vPos = vMat ? &vMat->pos : veh->m_placement.GetPos();
                            CVector pTmp;
                            CVector* pp = FindPlayerCoors(&pTmp, -1);
                            float sideDot = vMat->right.x * (vPos->x - pp->x) + vMat->right.y * (vPos->y - pp->y) + vMat->right.z * (vPos->z - pp->z);
                            veh->m_nPedsPositionForRoadBlock = (sideDot >= 0.0f) ? 1 : 0;
                        } else {
                            veh->m_nPedsPositionForRoadBlock = 2;
                            int node2 = CDamageManager::GetCarNodeIndexFromDoor(2);
                            if (veh->m_aCarNodes[node2] != 0) {
                                veh->OpenDoor(0, node2, 2, 1.0f, true);
                            }
                            if (veh->m_nNumPedsForRoadBlock > 1) {
                                int node3 = CDamageManager::GetCarNodeIndexFromDoor(3);
                                if (veh->m_aCarNodes[node3] != 0) {
                                    veh->OpenDoor(0, node3, 3, 1.0f, true);
                                }
                            }
                        }

                        if (onFire) {
                            gFireManager.StartFire((CPhysical*)veh, 0, 2.8f, 1, 60000, 2);
                            CFire* fire = veh->m_pFire;
                            if (fire) {
                                fire->m_RemovalDist = 0x5c;
                            }
                        }
                    }
                } else {
                    CObject* obj = new CObject(g_93fe08, true);
                    obj->m_matrix->CMatrix::operator=(mat);
                    CMatrix* oMat = obj->m_matrix;
                    if (!oMat) {
                        obj->m_placement.x = mat.pos.x;
                        obj->m_placement.y = mat.pos.y;
                        obj->m_placement.z = mat.pos.z;
                    } else {
                        oMat->pos = mat.pos;
                    }
                    obj->SetIsStatic(0);
                    ++gNumTempObjects;
                    obj->m_objectType = 3;
                    obj->m_removalTime = gTimeMs + 600000;
                    WorldAdd((CEntity*)obj);
                    gFireManager.StartFire((CPhysical*)obj, 0, 2.8f, 1, 60000, 2);
                    CFire* fire = obj->m_fire;
                    if (fire) {
                        fire->m_RemovalDist = 0x5c;
                    }
                }
            }
        }
    }

    if (!flag) {
        unsigned int barrierModel = g_93fe04;
        CColModel* bCol = gModelInfos[barrierModel]->m_pColModel;
        bbMin.x = bCol->m_vecMin.x;
        bbMin.y = bCol->m_vecMin.y;
        bbMin.z = bCol->m_vecMin.z;
        bbMax.x = bCol->m_vecMax.x;
        bbMax.y = bCol->m_vecMax.y;
        bbMax.z = bCol->m_vecMax.z;

        float barrierWidth = (bbMax.x - bbMin.x) + (float)0.5;
        int numBarriers = (int)(dist / barrierWidth);
        if (numBarriers > 8) {
            numBarriers = 8;
        }
        float bGap = (dist - (float)numBarriers * barrierWidth) / (float)(numBarriers + 1);
        Func_5b8ae0(mid, dist * 0.5f);

        for (int i = 0; i < numBarriers; ++i) {
            float posAlong = (float)(i + 1) * bGap + ((float)i + (float)0.5) * barrierWidth;
            mat.SetUnity();
            mat.SetTranslate(0.0f, 0.0f, 0.0f);
            mat.up.x = dir.y;
            mat.up.y = -dir.x;
            mat.up.z = 0.0f;
            mat.right = dir;
            mat.at.x = 0.0f;
            mat.at.y = 0.0f;
            mat.at.z = 1.0f;
            unsigned char r = (unsigned char)rand();
            mat.RotateZ(((float)r - (float)128.0) * (float)0.003000000026077032);

            float perpOff = (float)5.0;
            mat.SetTranslateOnly(
                perp.x * perpOff + a.x + posAlong * dir.x,
                perp.y * perpOff + a.y + posAlong * dir.y,
                perp.z * perpOff + a.z + posAlong * dir.z);
            mat.pos.x += (float)(rand() & 0xf) * (float)0.05000000074505806;
            mat.pos.y += (float)(rand() & 0xf) * (float)0.05000000074505806;

            char found = 0;
            mat.pos.z = GroundZ(mat.pos.x, mat.pos.y, mat.pos.z + (float)2.0, (bool*)&found, 0);
            if (found) {
                mat.pos.z -= bbMin.z;
                CVector tmpMin, tmpMax;
                tmpMin = Multiply3x3_VM(bbMin, mat);
                CVector worldMin;
                worldMin.x = tmpMin.x + mat.pos.x;
                worldMin.y = tmpMin.y + mat.pos.y;
                worldMin.z = tmpMin.z + mat.pos.z;

                tmpMax = Multiply3x3_VM(bbMax, mat);
                CVector worldMax;
                worldMax.x = tmpMax.x + mat.pos.x;
                worldMax.y = tmpMax.y + mat.pos.y;
                worldMax.z = tmpMax.z + mat.pos.z;

                if (IsAreaClearForRoadBlock(worldMin, worldMax)) {
                    CObject* obj = new CObject(barrierModel, true);
                    obj->m_matrix->CMatrix::operator=(mat);
                    CMatrix* oMat = obj->m_matrix;
                    if (!oMat) {
                        obj->m_placement.x = mat.pos.x;
                        obj->m_placement.y = mat.pos.y;
                        obj->m_placement.z = mat.pos.z;
                    } else {
                        oMat->pos = mat.pos;
                    }
                    ++gNumTempObjects;
                    obj->m_objectType = 3;
                    obj->m_removalTime = gTimeMs + 600000;
                    WorldAdd((CEntity*)obj);
                }
            }
        }
    }
}

// 0x467280
void GenerateRoadBlocks() {
    // sic: the original declares two CMatrix locals that nothing reads: they are constructed at entry
    // (m_attached / m_ownsAttached cleared) and destroyed at exit (two calls to 0x5b1130 under the SEH
    // frame, i.e. the frame's two 0x48-byte objects at ebp-0x2c4 and ebp-0x27c).
    CMatrix unusedMatrix1, unusedMatrix2;
    if (!FindPlayerWanted(-1)->m_ChanceOnRoadBlock || !FindPlayerVehicle(-1, false))
        gRoadBlocksActive = 0;
    else {
        if (!gRoadBlocksActive)
            memset(gRoadBlockDone, 1, 0x145);
        int lo = (int)((CTimer::m_FrameCounter & 0xf) * 0x145) / 16;
        int hi = (int)((CTimer::m_FrameCounter & 0xf) * 0x145 + 0x145) / 16;
        gRoadBlocksActive = 1;
        for (int i = lo; i < (gNumRoadBlocks < hi ? gNumRoadBlocks : hi); i++) {
            unsigned addr = gRoadBlockNodes[i].Raw();
            CPathNode* base = gPaths.m_pPathNodes[addr & 0xffff];
            if (!base)
                continue;
            CPathNode* node = base + (addr >> 16);
            CVector t;
            float nx = (float)(node->field_8 * 0.125);
            float dx = FindPlayerCoors(&t, -1)->x - nx;
            float ny, dy;
            if (dx <= -90.0f || !(dx < 90.0f))
                goto far;
            ny = (float)(node->field_a * 0.125);
            dy = FindPlayerCoors(&t, -1)->y - ny;
            if (dy <= -90.0f || 90.0f <= dy)
                goto far;
            if (!(sqrt(dx * dx + dy * dy) < 90.0f))
                goto far;
            if (gRoadBlockDone[i])
                continue;
            gRoadBlockDone[i] = 1;
            {
                int r = rand() & 0x7f;
                if (r >= (*(unsigned short*)&FindPlayerWanted(-1)->m_ChanceOnRoadBlock))
                    continue;
                float width;
                CVector dir;
                if (!GetRoadBlockNodeInfo(addr, &width, &dir))
                    continue;
                unsigned char median = node->field_16;
                if (median) {
                    // a block on each side of the median
                    float m = (float)(median * 0.0625);
                    CVector a = Add_467(node->GetPos(), dir, m);
                    float h = (float)(width * 0.5 + m);
                    CVector b = Add_467(node->GetPos(), dir, h);
                    CreateRoadBlockBetween_467(b, a, 0);
                    CVector c = Add_467(node->GetPos(), dir, -h);
                    CVector d = Add_467(node->GetPos(), dir, -m);
                    CreateRoadBlockBetween_467(d, c, 0);
                    continue;
                }
                int j;
                for (j = 0; j < gNumRoadBlocks; j++) {
                    unsigned addr2 = gRoadBlockNodes[j].Raw();
                    if (i == j || gRoadBlockDone[j] || !gPaths.m_pPathNodes[addr2 & 0xffff])
                        continue;
                    CPathNode* other = gPaths.m_pPathNodes[addr2 & 0xffff] + (addr2 >> 16);
                    double ox = node->GetPos().x;
                    float ddx = (float)(ox - other->GetPos().x);
                    if (!(-30.0 < ddx) || !(ddx < 30.0))
                        continue;
                    double oy = node->GetPos().y;
                    float ddy = (float)(oy - other->GetPos().y);
                    if (!(-30.0 < ddy) || !(ddy < 30.0))
                        continue;
                    float width2;
                    CVector dir2;
                    if (!GetRoadBlockNodeInfo(addr2, &width2, &dir2) || width != width2)
                        continue;
                    if (!(fabs(dir.z * dir2.z + dir2.x * dir.x + dir.y * dir2.y) > 0.7f))
                        continue;
                    CVector p1 = node->GetPos();
                    p1.x += 0.0f;
                    p1.y += 0.0f;
                    p1.z = (float)(p1.z + 1.0);
                    CVector p2 = other->GetPos();
                    p2.x += 0.0f;
                    p2.y += 0.0f;
                    p2.z = (float)(p2.z + 1.0);
                    CColPoint cp;
                    CEntity* hit;
                    if (ProcessLineOfSight(&p1, &p2, &cp, &hit, true, false, false, false, false, false, false, false))
                        continue;
                    CVector from = node->GetPos();
                    CVector to = other->GetPos();
                    dir.x = to.x - from.x;
                    dir.y = to.y - from.y;
                    dir.z = to.z - from.z;
                    dir.Normalise();
                    float h = (float)(width * 0.5);
                    CVector e = Add_467(node->GetPos(), dir, -h);
                    CVector f = Add_467(other->GetPos(), dir, h);
                    CreateRoadBlockBetween_467(f, e, 0);
                    gRoadBlockDone[j] = 1;
                    break;
                }
                if (j != gNumRoadBlocks)
                    continue;
                float h = (float)(width * 0.5);
                CVector e = Add_467(node->GetPos(), dir, -h);
                CVector f = Add_467(node->GetPos(), dir, h);
                CreateRoadBlockBetween_467(f, e, 0);
                continue;
            }
        far:
            gRoadBlockDone[i] = 0;
        }
    }
    CQueuedRoadBlock* q = &gScriptRoadBlocks[CTimer::m_FrameCounter & 0xf];
    if (!q->used)
        return;
    CVector t;
    CVector mid;
    mid.x = (q->a.x + q->b.x) * 0.5;
    mid.y = (q->a.y + q->b.y) * 0.5;
    mid.z = 0.5 * (q->a.z + q->b.z);
    CVector* p = FindPlayerCoors(&t, -1);
    float dx = mid.x - p->x, dy = mid.y - p->y, dz = mid.z - p->z;
    float d = sqrt(dx * dx + dy * dy + dz * dz);
    if (90.0f <= d)
        q->armed = 1;
    else if (q->armed) {
        CreateRoadBlockBetween_467(q->a, q->b, q->flag);
        q->armed = 0;
    }
}
