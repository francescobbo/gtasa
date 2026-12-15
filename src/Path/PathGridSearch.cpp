// Boundary: unproven: the five grid path search functions of the original 0x456e70-0x458120 range, kept as one TU (their old neighbour unit had only these) so they compile as before.
// The 40 x 40 grid path search (0x457a40) and the passes that mark the cells entities block. Its own
// object: 0x457a40 calls the bucket insert 0x456e00 eight times where our build, with both in one unit,
// inlines it (its twin 0x456dc0 is inlined into the path-node code that ends at 0x456e00); the
// CAnimBlendAssociation / phone booth code after 0x458120 belongs to another object (.bss 0x9ef5e0-).
#include "Common.h"
#include "Maths.h"
#include "Pad.h"
#include "HandlingMgr.h"
#include "World.h"
#include "StaticObjects.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "StreamingInfo_407.h"
#include "PathNode.h"
#include "NodeAddress.h"
#include "PathIntersectionInfo.h"
#include "PhoneBooth.h"
#include "Garage.h"
#include "HandlingData.h"
#include "VehicleModelInfo.h"
#include "Weapon.h"
#include "AnimBlendAssoc.h"
#include "AnimManager.h"
#include "Vector2D.h"
#include "Pickup.h"
#include "Automobile.h"
#include "Bike.h"
#include "Bmx.h"
#include "Boat.h"
#include "Heli.h"
#include "Plane.h"
#include "MonsterTruck.h"
#include "QuadBike.h"
#include "Trailer.h"
#include "AudioEngine.h"
#include "Fx.h"
#include "HudColours.h"
#include "TaskManager.h"
#include "Wanted.h"
#include "PathFind.h"
#include "PointRoute.h"
#include "AutoPilot.h"
#include "CarPathLink.h"
#include "StoredCar.h"
#include "PlayerInfo.h"
#include "Text.h"
#include "Camera.h"
#include "Ped.h"
#include "Vehicle.h"
#include "Object.h"
#include <stddef.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <stdio.h>
#include "HashSlotAccessors.h"
#include "RGBA.h"
#include "DamageMgr.h"
#include "Entity.h"
#include "BaseModelInfo.h"
#include "ColModel.h"
#include "ColData.h"
#include "PlayerPed.h"
#include "PedIntelligence.h"
#include "Timer.h"
#include "Sector.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "Pool.h"
#include "Building.h"
#include "Pools.h"
#include "OnscreenTimer.h"
#include "SearchGridCell.h"
#include "CIntList8.h"
#include "rw_api.h"
#include "CPathSearchLink.h"
#include "RunningScript.h"



void ClearScanCodes();                                                // 0x57c660
void LowerSearchGridIndex(SearchGridCell* n, short idx, SearchGridCell* table); // 0x456e00

// 0x456e70
void Func_456e70(CEntity* param_1, SearchGridCell* param_2, float* param_3) {
    CVector vv[3]; // [0] bound centre scratch, [1] up, [2] right: one block in the original's frame
    float local_1c =param_1->GetColModel()->m_vecMax.y + (float)0.30000001192092896;
    float local_20 = param_1->GetColModel()->m_vecMin.y - (float)0.30000001192092896;
    float local_93f578 = param_1->GetColModel()->m_vecMax.x + (float)0.30000001192092896;
    if ((intptr_t)param_1->m_matrix == 0) {
        ((CPlaceable*)(intptr_t)param_1)->AllocateMatrix();
        ((CPlaceable*)(intptr_t)param_1)->m_placement.UpdateMatrix(((CPlaceable*)(intptr_t)param_1)->m_matrix);
    }
    vv[1].x = param_1->m_matrix->up.x;
    if (param_1->m_matrix == 0) {
        param_1->AllocateMatrix();
        param_1->m_placement.UpdateMatrix(param_1->m_matrix);
    }
    vv[1].y = param_1->m_matrix->up.y;
    if (param_1->m_matrix == 0) {
        param_1->AllocateMatrix();
        param_1->m_placement.UpdateMatrix(param_1->m_matrix);
    }
    vv[2].x = param_1->m_matrix->right.x;
    if (param_1->m_matrix == 0) {
        param_1->AllocateMatrix();
        param_1->m_placement.UpdateMatrix(param_1->m_matrix);
    }
    vv[2].y = param_1->m_matrix->right.y;
    if (param_1->m_matrix == 0) {
        param_1->AllocateMatrix();
        param_1->m_placement.UpdateMatrix(param_1->m_matrix);
    }
    float local_c = *param_3 - param_1->m_matrix->pos.x;
    if (param_1->m_matrix == 0) {
        param_1->AllocateMatrix();
        param_1->m_placement.UpdateMatrix(param_1->m_matrix);
    }
    float local_10 = param_3[1] - param_1->m_matrix->pos.y;
    float fVar1 = gModelInfos[param_1->m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
    CVector* pfVar6 = param_1->GetBoundCentre(&vv[0]);
    if ((!(pfVar6->x + fVar1 < *param_3)) &&
        (fVar1 = gModelInfos[param_1->m_modelIndex]->m_pColModel->m_boundSphere.m_radius,
         !(param_1->GetBoundCentre(&vv[0])->y + fVar1 < param_3[1])) &&
        (fVar1 = gModelInfos[param_1->m_modelIndex]->m_pColModel->m_boundSphere.m_radius,
         !(param_1->GetBoundCentre(&vv[0])->x - fVar1 > *param_3 + (float)28.0)) &&
        (fVar1 = gModelInfos[param_1->m_modelIndex]->m_pColModel->m_boundSphere.m_radius,
         !(param_1->GetBoundCentre(&vv[0])->y - fVar1 > param_3[1] + (float)28.0))) {
        float step = (float)0.699999988079071;
        int ix = 0;
        int outer = 0x28;
        do {
            int iy = 0;
            int inner = 0x28;
            do {
                char c = param_2->kind;
                if (c == '\0') {
                    float fVar3 = (float)ix * step + local_c;
                    float fVar4 = (float)iy * step + local_10;
                    float fVar2 = fVar3 * vv[2].x + fVar4 * vv[2].y;
                    if (fVar2 < 0.0f)
                        fVar2 = -fVar2;
                    if (fVar2 < local_93f578) {
                        fVar2 = fVar3 * vv[1].x + vv[1].y * fVar4;
                        if ((fVar2 < local_1c) && (local_20 < fVar2)) {
                            param_2->kind = c | 1;
                        }
                    }
                }
                iy++;
                param_2++;
                inner--;
            } while (inner != 0);
            ix++;
            outer--;
        } while (outer != 0);
    }
}

// 0x457140
void Func_457140(CPtrListDouble* param_1, SearchGridCell* param_2, float* param_3) {
    CVector local_4c;
    CPtrNodeDouble* local_10 = param_1->first;
    while (local_10 != 0) {
        CEntity* iVar6 = (CEntity*)local_10->item;
        local_10 = local_10->next;
        if ((iVar6->m_ScanCode != gScanCode) && ((iVar6->m_flags & 1) != 0)) {
            iVar6->m_ScanCode = gScanCode;
            CColModel* cm = iVar6->GetColModel(); 
            float local_24 = cm->m_vecMax.y + 0.30000001192092896;
            cm = iVar6->GetColModel();
            float local_28 = cm->m_vecMin.y - 0.30000001192092896;
            cm = iVar6->GetColModel();
            float local_20 = cm->m_vecMax.x + 0.30000001192092896;
            if (((CPlaceable*)iVar6)->m_matrix == 0) {
                ((CPlaceable*)iVar6)->AllocateMatrix();
                ((CPlaceable*)iVar6)->m_placement.UpdateMatrix(((CPlaceable*)iVar6)->m_matrix);
            }
            CMatrixLink* mat = ((CPlaceable*)iVar6)->m_matrix;
            float local_40 = mat->up.x;    // mat[4]
            float local_3c = mat->up.y;    // mat[5]
            float local_34 = mat->right.x; // mat[0]
            float local_30 = mat->right.y; // mat[1]
            float local_93f584 = *param_3 - mat->pos.x; // mat[12]
            float local_93f578 = param_3[1] - mat->pos.y; // mat[13]
            float fVar1 = gModelInfos[iVar6->m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
            CVector* pfVar5 = iVar6->GetBoundCentre(&local_4c);
            if ((*param_3 <= pfVar5->x + fVar1) &&
                (param_3[1] <= pfVar5->y + fVar1) &&
                (pfVar5->x - fVar1 <= *param_3 + 28.0) &&
                (pfVar5->y - fVar1 <= param_3[1] + 28.0)) {
                float step = (float)0.699999988079071;
                SearchGridCell* pcVar7 = param_2;
                for (int ix = 0; ix < 0x28; ix++) {
                    for (int iy = 0; iy < 0x28; iy++) {
                        if (pcVar7->kind == '\0') {
                            float fVar2 = (float)ix * step + local_93f584;
                            float fVar3 = (float)iy * step + local_93f578;
                            float local_c = fabsf(fVar2 * local_34 + fVar3 * local_30);
                            if (local_c < local_20) {
                                float local_1c = fVar2 * local_40 + local_3c * fVar3;
                                if ((local_1c < local_24) && (local_28 < local_1c)) {
                                    pcVar7->kind = '\x01';
                                }
                            }
                        }
                        pcVar7 = pcVar7 + 1;
                    }
                }
            }
        }
    }
}

// the body of the 0x457140 loop for one entity (param_1); starting from the entity's own col model
// 0x457450
void Func_457450(CEntity* param_1, SearchGridCell* param_2, float* param_3) {
    CVector vv[3]; // [0] bound centre scratch, [1] up, [2] right: one block in the original's frame
    float local_24, local_20, local_1c, fVar3, local_93f584, local_10, fVar4;
    int ix, iy, outer, inner;
    float fVar2;
    if ((param_1->m_typeStatus & 7) == 1) {
        local_20 = param_1->GetColModel()->m_vecMax.y + 0.30000001192092896;
        local_24 = param_1->GetColModel()->m_vecMin.y - 0.30000001192092896;
        local_1c = param_1->GetColModel()->m_vecMax.x + 0.30000001192092896;
        if (param_1->m_matrix == 0) {
            param_1->AllocateMatrix();
            param_1->m_placement.UpdateMatrix(param_1->m_matrix);
        }
        vv[1].x = param_1->m_matrix->up.x;
        if (param_1->m_matrix == 0) {
            param_1->AllocateMatrix();
            param_1->m_placement.UpdateMatrix(param_1->m_matrix);
        }
        vv[1].y = param_1->m_matrix->up.y;
        if (param_1->m_matrix == 0) {
            param_1->AllocateMatrix();
            param_1->m_placement.UpdateMatrix(param_1->m_matrix);
        }
        vv[2].x = param_1->m_matrix->right.x;
        if (param_1->m_matrix == 0) {
            param_1->AllocateMatrix();
            param_1->m_placement.UpdateMatrix(param_1->m_matrix);
        }
        vv[2].y = param_1->m_matrix->right.y;
        if (param_1->m_matrix == 0) {
            param_1->AllocateMatrix();
            param_1->m_placement.UpdateMatrix(param_1->m_matrix);
        }
        local_10 = *param_3 - param_1->m_matrix->pos.x;
        if (param_1->m_matrix == 0) {
            param_1->AllocateMatrix();
            param_1->m_placement.UpdateMatrix(param_1->m_matrix);
        }
        local_93f584 = param_3[1] - param_1->m_matrix->pos.y;
        float fVar1 = gModelInfos[param_1->m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
        CVector* pfVar6 = param_1->GetBoundCentre(&vv[0]);
        if ((!(pfVar6->x + fVar1 < *param_3)) &&
            (fVar1 = gModelInfos[param_1->m_modelIndex]->m_pColModel->m_boundSphere.m_radius,
             !(param_1->GetBoundCentre(&vv[0])->y + fVar1 < param_3[1])) &&
            (fVar1 = gModelInfos[param_1->m_modelIndex]->m_pColModel->m_boundSphere.m_radius,
             !(param_1->GetBoundCentre(&vv[0])->x - fVar1 > *param_3 + 28.0)) &&
            (fVar1 = gModelInfos[param_1->m_modelIndex]->m_pColModel->m_boundSphere.m_radius,
             !(param_1->GetBoundCentre(&vv[0])->y - fVar1 > param_3[1] + 28.0))) {
            float step = (float)0.699999988079071;
            ix = 0;
            outer = 0x28;
            do {
                iy = 0;
                inner = 0x28;
                do {
                    char c = param_2->kind;
                    if (c == '\0') {
                        fVar3 = (float)ix * step + local_10;
                        fVar4 = (float)iy * step + local_93f584;
                        fVar2 = fVar3 * vv[2].x + fVar4 * vv[2].y;
                        if (fVar2 < 0.0f)
                            fVar2 = -fVar2;
                        if ((fVar2 < local_1c) && ((fVar2 = fVar3 * vv[1].x + vv[1].y * fVar4), fVar2 < local_20) &&
                            (local_24 < fVar2)) {
                            param_2->kind = c | 1;
                        }
                    }
                    iy++;
                    param_2++;
                    inner--;
                } while (inner != 0);
                ix++;
                outer--;
            } while (outer != 0);
        }
    }
}

// 0x457720
void Func_457720(CPtrListDouble* param_1, SearchGridCell* param_2, float* param_3) {
    CVector local_4c;
    CPtrNodeDouble* local_10 = param_1->first;
    while (local_10 != 0) {
        CEntity* iVar6 = (CEntity*)local_10->item;
        local_10 = local_10->next;
        if ((iVar6->m_ScanCode != gScanCode) && ((iVar6->m_flags & 1) != 0)) {
            iVar6->m_ScanCode = gScanCode;
            if ((iVar6->m_typeStatus & 7) == 1) {
                CColModel* cm = iVar6->GetColModel(); 
                float local_24 = cm->m_vecMax.y + 0.30000001192092896;
                cm = iVar6->GetColModel();
                float local_28 = cm->m_vecMin.y - 0.30000001192092896;
                cm = iVar6->GetColModel();
                float local_20 = cm->m_vecMax.x + 0.30000001192092896;
                if (((CPlaceable*)iVar6)->m_matrix == 0) {
                    ((CPlaceable*)iVar6)->AllocateMatrix();
                    ((CPlaceable*)iVar6)->m_placement.UpdateMatrix(((CPlaceable*)iVar6)->m_matrix);
                }
                CMatrixLink* mat = ((CPlaceable*)iVar6)->m_matrix;
                float local_40 = mat->up.x;    // mat[4]
                float local_3c = mat->up.y;    // mat[5]
                float local_34 = mat->right.x; // mat[0]
                float local_30 = mat->right.y; // mat[1]
                float local_93f584 = *param_3 - mat->pos.x; // mat[12]
                float local_93f578 = param_3[1] - mat->pos.y; // mat[13]
                float fVar1 = gModelInfos[iVar6->m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
                CVector* pfVar5 = iVar6->GetBoundCentre(&local_4c);
                if ((*param_3 <= pfVar5->x + fVar1) &&
                    (param_3[1] <= pfVar5->y + fVar1) &&
                    (pfVar5->x - fVar1 <= *param_3 + 28.0) &&
                    (pfVar5->y - fVar1 <= param_3[1] + 28.0)) {
                    float step = (float)0.699999988079071;
                    SearchGridCell* pcVar7 = param_2;
                    for (int ix = 0; ix < 0x28; ix++) {
                        for (int iy = 0; iy < 0x28; iy++) {
                            if (pcVar7->kind == '\0') {
                                float fVar2 = (float)ix * step + local_93f584;
                                float fVar3 = (float)iy * step + local_93f578;
                                float local_c = fabsf(fVar2 * local_34 + fVar3 * local_30);
                                if (local_c < local_20) {
                                    float local_1c = fVar2 * local_40 + local_3c * fVar3;
                                    if ((local_1c < local_24) && (local_28 < local_1c)) {
                                        pcVar7->kind = '\x01';
                                    }
                                }
                            }
                            pcVar7++;
                        }
                    }
                }
            }
        }
    }
}

// name: Android CPedPath::CalcPedRoute: 28 m grid of 40x40 nodes 0.7 apart, step costs 5 / 7, route written to a CVector list
// 0x457a40
unsigned int CalcPedRoute(char param_1, float param_2, float param_3, float param_4, float param_5, float param_6,
                         float param_7, CVector* param_8, short* param_9, short param_10) {
    SearchGridCell grid[0x28 * 0x28];
    SearchGridCell buckets[0x1a0]; // the original's array is 8 bytes longer; its first 8 bytes are never used
    float origin[3];

    float d1 = param_5 - param_2;
    *param_9 = 0;
    float d2 = param_6 - param_3;
    float d3 = param_7 - param_4;
    float fVar3 = d1 < 0 ? -d1 : d1;
    float fVar4 = d2 < 0 ? -d2 : d2;
    float dz = d3 < 0 ? -d3 : d3;
    if ((fVar3 <= 23.800001f) && (fVar4 <= 23.800001f) && (dz <= 23.800001f)) {
        float half = (float)0.5;
        origin[0] = (param_5 + param_2) * half - (float)14.0;
        origin[1] = (param_6 + param_3) * half - (float)14.0;
        origin[2] = (param_4 + param_7) * half - (float)0.0;
        float maxX = origin[0] + (float)28.0;
        float maxY = origin[1] + (float)28.0;
        unsigned short uVar5 = (unsigned short)(int)((param_2 - origin[0]) / 0.699999988079071);
        unsigned short uVar6 = (unsigned short)(int)((param_3 - origin[1]) / 0.699999988079071);
        unsigned short uVar7 = (unsigned short)(int)((param_5 - origin[0]) / 0.699999988079071);
        unsigned short uVar8 = (unsigned short)(int)((param_6 - origin[1]) / 0.699999988079071);
        if ((uVar5 != uVar7) || (uVar6 != uVar8)) {
            for (short sVar15 = 0; sVar15 < 0x28; sVar15++) {
                for (short sVar14 = 0; sVar14 < 0x28; sVar14++) {
                    SearchGridCell* cell = grid + (sVar15 * 0x28 + sVar14);
                    cell->kind = 0;
                    cell->x = (unsigned char)sVar15;
                    cell->y = (unsigned char)sVar14;
                    cell->index = 0x7fff;
                }
            }
            if (gScanCode < 0xffff) {
                gScanCode = gScanCode + 1;
            } else {
                ClearScanCodes();
                gScanCode = 1;
            }
            int minSecX = (int)(float)floor((double)(origin[0] / (float)50.0 + (float)60.0));
            if (minSecX < 0) minSecX = 0;
            int minSecY = (int)(float)floor((double)(origin[1] / (float)50.0 + (float)60.0));
            if (minSecY < 0) minSecY = 0;
            int maxSecX = (int)(float)floor((double)(maxX / (float)50.0 + (float)60.0));
            if (0x76 < maxSecX) maxSecX = 0x77;
            int maxSecY = (int)(float)floor((double)(maxY / (float)50.0 + (float)60.0));
            if (0x76 < maxSecY) maxSecY = 0x77;
            if (param_1 != '\x01') {
                for (int sy = minSecY; sy <= maxSecY; sy++) {
                    for (int sx = minSecX; sx <= maxSecX; sx++) {
                        int iVar11 = (sx & 0xf) + (sy & 0xf) * 0x10;
                        Func_457140(&gRepeatSectors[iVar11].lists[0], grid, origin);
                        Func_457140(&gRepeatSectors[iVar11].lists[2], grid, origin);
                    }
                }
            }
            for (int i = 0; i < 0x1a0; i++) {
                buckets[i].next = 0;
                buckets[i].prev = 0;
            }
            SearchGridCell* startCell = grid + ((int)(short)uVar6 + (short)uVar5 * 0x28);
            int endIdx = (int)(short)uVar8 + (short)uVar7 * 0x28;
            SearchGridCell* endCell = grid + endIdx;
            endCell->kind = 0;
            endCell->index = 0;
            buckets[0].next = endCell;
            endCell->next = 0;
            endCell->prev = buckets;
            int distIdx = 0;
            int cost = 5;
            while (true) {
                for (SearchGridCell* puVar2 = buckets[distIdx].next; puVar2 != 0; puVar2 = puVar2->next) {
                    if (puVar2 == startCell) {
                        *param_9 = 0;
                        if (startCell == endCell) {
                            return 1;
                        }
                        float step = (float)0.699999988079071;
                        SearchGridCell* cur = startCell;
                        while (*param_9 < param_10) {
                            SearchGridCell* next = 0;
                            short curCost = cur->index;
                            if ((0 < (char)cur->x) && ((cur - 40)->index + 5 == (int)curCost)) {
                                next = cur - 40;
                            } else if (((char)cur->x < 0x27) && ((cur + 40)->index + 5 == (int)curCost)) {
                                next = cur + 40;
                            } else if ((0 < (char)cur->y) && ((cur - 1)->index + 5 == (int)curCost)) {
                                next = cur - 1;
                            } else if (((char)cur->y < 0x27) && ((cur + 1)->index + 5 == (int)curCost)) {
                                next = cur + 1;
                            } else if ((0 < (char)cur->x) && (0 < (char)cur->y) && ((cur - 41)->index + 7 == (int)curCost)) {
                                next = cur - 41;
                            } else if ((0 < (char)cur->x) && ((char)cur->y < 0x27) && ((cur - 39)->index + 7 == (int)curCost)) {
                                next = cur - 39;
                            } else if (((char)cur->x < 0x27) && (0 < (char)cur->y) && ((cur + 39)->index + 7 == (int)curCost)) {
                                next = cur + 39;
                            } else if (((char)cur->x < 0x27) && ((char)cur->y < 0x27) && ((cur + 41)->index + 7 == (int)curCost)) {
                                next = cur + 41;
                            }
                            if (next == 0) break;
                            int outIdx = (int)*param_9;
                            param_8[outIdx].x = origin[0] + (float)(int)(char)next->x * step;
                            param_8[outIdx].y = origin[1] + (float)(int)(char)next->y * step;
                            param_8[outIdx].z = origin[2];
                            *param_9 = *param_9 + 1;
                            cur = next;
                            if (cur == endCell) {
                                return 1;
                            }
                        }
                        return 1;
                    }
                    if ('\0' < (char)puVar2->x) {
                        LowerSearchGridIndex(puVar2 - 40, cost, buckets);
                        if ('\0' < (char)puVar2->y) LowerSearchGridIndex(puVar2 - 41, cost + 2, buckets);
                        if ((char)puVar2->y < 0x27) LowerSearchGridIndex(puVar2 - 39, cost + 2, buckets);
                    }
                    if ((char)puVar2->x < 0x27) {
                        LowerSearchGridIndex(puVar2 + 40, cost, buckets);
                        if ('\0' < (char)puVar2->y) LowerSearchGridIndex(puVar2 + 39, cost + 2, buckets);
                        if ((char)puVar2->y < 0x27) LowerSearchGridIndex(puVar2 + 41, cost + 2, buckets);
                    }
                    if ('\0' < (char)puVar2->y) LowerSearchGridIndex(puVar2 - 1, cost, buckets);
                    if ((char)puVar2->y < 0x27) LowerSearchGridIndex(puVar2 + 1, cost, buckets);
                }
                if ((short)cost == 0x1a3) break;
                distIdx = distIdx + 1;
                cost = cost + 1;
            }
        }
        return 0;
    }
    return 0;
}
