// Boundary: unproven: objmap low confidence; entity visibility, model request and sector render-list helpers, address run 0x56a060-0x56bf00

#include "Common.h"
#include "Maths.h"
#include "ColModel.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "StreamingInfo_407.h"
#include "Vector.h"
#include "VecMag.h"
#include "AudioEngine.h"
#include "RadioStats.h"
#include "Text.h"
#include "Camera.h"
#include "Pad.h"
#include <windows.h>
#include "Object.h"
#include "Ped.h"
#include "Vehicle.h"
#include "Bike.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "Chain.h"
#include "ColPoint.h"
#include "SurfaceInfos.h"
#include "StatLineEntry.h"
#include "TimeInfo.h"
#include "RpAtomic.h"
#include "VehicleModelInfo.h"
#include "Automobile.h"
#include "PedGroup.h"
#include "RwGlobals.h"
#include "BaseModelInfo.h"
#include "RwCamera.h"
#include "ColourSet_577.h"
#include "StaticObjects.h"
#include "Sector.h"
#include "VisibilityPlugins.h"
#include "HudMessages.h"
#include "Stats.h"
#include "RGBA.h"
#include "Timer.h"
#include "Zone.h"
#include "AlphaObjectInfo.h"
#include "PlayerInfo.h"
#include "PlayerPed.h"
#include "StatDisplayEntry.h"
#include "RGBAEmptyDtor.h"
#include "Im3DVertex.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "Pools.h"
#include "AEAudioPlatform.h"
#include "World.h"
#include "rw_api.h"
#include "Weather.h"
#include "GameLogic.h"

// ---- externs and prototypes
class CTimeInfo;
extern CChain gChains[8];                                   // 0xc09ae0 (Chain.cpp)
extern int gChainControl;                                   // 0xc09ad8
extern CEntity* gEntity;                                    // 0xc07790
extern CEntity* gListA[1008];                               // 0xc07b40
extern int gNumListA;                                       // 0xc0779c
extern CEntity* gListB[1000];                               // 0xc08b00
extern int gNumListB;                                       // 0xc077a0
extern CEntity* gListD[160];                                // 0xc077c0 (up to 0x95)
extern char** gLodRenderList;                               // 0xc0778c (write cursor into (entity, distance) pairs; they start at the scratch buffer's 6th pointer, 0xd19c40)
extern char** gLodDontRenderList;                           // 0xc07788
extern unsigned short gScanCode;                            // 0xc100c0
extern int gMirrorsOn;                                      // 0xce9500
extern unsigned char gbFirstPersonRunThisFrame;             // 0xbfc060
extern char gReplayMode;                                    // 0xabaa48
extern char gIplLoadingDisabled;                            // 0x95c796
extern char gLoadingPriority;                               // 0xc07783
extern int gNumRequests;                                    // 0x95c89c
extern CEntity** gpEntityList;                              // 0xc09aa4

bool GetIsTimeInRange(unsigned char on, unsigned char off); // 0x53aff0
bool AddToRenderList(CEntity* e, float dist);               // 0x768c10
CSector* GetSector(int x, int y);                           // 0x407410 (two lists; Streaming.cpp)
void RequestModel(int id, int flags);                       // 0x408b00
float LimitAngle(float angle);                              // 0x54ca40
void ClearScanCodes();                                      // 0x57c660
int CullZoneAttribs(CVector pos);                           // 0x760270 (zone flags of the point)
void SetupMirrors();                                        // 0x753560
void UpdateOccluders();                                     // 0x73e4f0
void StartRenderEntities();                             // 0x409af0
void Func_762b20();                                         // 0x762b20
void Func_762650(void* world, float scale);                 // 0x762650
void Func_768be0();                                         // 0x768be0
bool Func_569f30(CEntity* e);                               // 0x569f30
void Func_5694f0(CEntity* e, float dist);                   // 0x5694f0
void Func_569780(CEntity* entity, float distance);          // 0x569780
void Func_5697e0();                                         // 0x5697e0
__declspec(noinline) void SetCurrentSector_569590(int x, int y); // 0x569590
void Func_569620(int x, int y);                             // 0x569620
void Func_5696b0(int x, int y);                             // 0x5696b0

// ---- globals defined here (names: android CRenderer / file statics)
int gNumLodList;                      // 0xc07798
CVector gStreamPos;                   // 0xc09aac (android ms_vecCameraPosition)
float gStreamRange;                   // 0xc077a4 (android ms_fFarClipPlane)
int gStreamingFlags;                  // 0xc07784
char gInTheSky;                       // 0xc09aa0 (android ms_bInTheSky)
char gRenderTunnels;                  // 0xc07780 (android ms_bRenderTunnels)
char gRenderOutsideTunnels;           // 0xc07781 (android ms_bRenderOutsideTunnels)
float gEvictBigScale = 1.0f;          // 0x940134 (android ms_lowLodDistScale)
float gCamHeading;                    // 0xc077a8 (android ms_fCameraHeading)
char gCameraBarelyMoved;              // 0xc07782
CVector gPrevCameraPos;               // 0xc09ac4
CVector gPrevCameraFwd;               // 0xc09ab8
float gLowLodDistScaleMinHeight = 80.0f;   // 0x940138
float gLowLodDistScaleMaxHeight = 250.0f;  // 0x94013c
float gLowLodDistScaleMax = 2.2f;          // 0x940140

static inline void* AtomicInfo_56a(CBaseModelInfo* mi) { return mi->AsAtomicModelInfoPtr(); }
static inline char MiType_56a(CBaseModelInfo* mi) { return mi->GetModelType(); }
static inline CTimeInfo* MiTime_56a(CBaseModelInfo* mi) { return mi->GetTimeInfo(); }
static inline CVector* EntPos_56a(CEntity* e) { return e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement; }
static __forceinline float CamDist_56a(CVector* p) {
    CVector d = CVector(p->x - gStreamPos.x, p->y - gStreamPos.y, p->z - gStreamPos.z);
    return d.MagnitudeCall();
}
static inline void PushLodPair_56a(CEntity* e, float d) {
    *(CEntity**)gLodRenderList = e;
    *(float*)(gLodRenderList + 1) = d;
    gLodRenderList += 2;
}
static inline bool ZoneHidden_56a(CEntity* e) {
    unsigned f = e->m_flags;
    if ((int)f < 0)
        return false;
    return (!gRenderTunnels && (f & 0x40000000)) || (!gRenderOutsideTunnels && !(f & 0x40000000));
}
static inline CVector* CamPos_56b1() {
    CPlaceable* c = &gCamera;
    return c->m_matrix ? &c->m_matrix->pos : (CVector*)&c->m_placement;
}
static inline CVector* CamPos_56b8() {
    CPlaceable* c = &gCamera;
    return c->m_matrix ? &c->m_matrix->pos : (CVector*)&c->m_placement;
}

// 0x56b070
bool IsEntityInRange(CEntity* e, float* pos, float range) {
    unsigned char area = e->m_areaCode;
    if (area != gCurrArea && area != 0xd)
        return false;
    CBaseModelInfo* mi = gModelInfos[e->m_modelIndex];
    CTimeInfo* t = mi->GetTimeInfo();
    if (t) {
        unsigned b = t->off;
        unsigned a = t->on;
        if (!GetIsTimeInRange(a, b))
            return false;
    }
    CVector p = *(e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement);
    p.x -= pos[0];
    p.y -= pos[1];
    p.z -= pos[2];
    float d = sqrt(p.x * p.x + p.y * p.y + p.z * p.z);
    float r = gModelInfos[e->m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
    if (d <= r + range && d < mi->m_fDrawDistance * gCamera.LODDistMultiplier)
        return true;
    return false;
}

// 0x56b180
bool CObject::SetupLighting() {
    if (m_physicalFlags & 0x20000000) {
        Func_762650(gWorld, 0.18f);
        return true;
    }
    if (m_flags & 0x10000000) {
        Func_762b20();
        return Func_569f30(this);
    }
    return false;
}

// ---- render list setup (slice3 round 3); model info virtuals: +4 atomic info, +0x10 type, +0x14 time info

// the map entity (or lod) against its draw distance: 0 skip, 1 render, 2 invisible now, 3 needs its
// model / is a lod parent with children to come (pairs at 0xc0778c)

// 0x56a060
int SetupMapEntityVisibility(CEntity* e, CBaseModelInfo* mi, float dist, bool timeOk) {
    float margin = 20.0f;
    CEntity* lod = e->m_lod;
    float lodDist = mi->m_fDrawDistance * gCamera.LODDistMultiplier;
    float draw = mi->m_pColModel->m_boundSphere.m_radius + gStreamRange;
    if (!(draw <= lodDist))
        draw = lodDist;
    if (ZoneHidden_56a(e))
        return 0;
    if (!lod) {
        float m = mi->m_fDrawDistance;
        if (draw <= m)
            m = draw;
        if (150.0f < m)
            margin = (float)(m / 15.0 + 10.0);
        if (e->m_flags & 0x100)
            draw = draw * gEvictBigScale;
    }
    if (!mi->m_pRwObject) {
        if (lod && lod->m_numLodChildren > 1 && margin + dist - 20.0 < draw) {
            PushLodPair_56a(e, dist);
            return 3;
        }
    } else if (margin + dist - 20.0 < draw) {
        if (!e->m_rwObject) {
            e->CreateRwObject();
            if (!e->m_rwObject)
                return 0;
        }
        if (!(e->m_flags & 0x80))
            return 0;
        if (!e->IsOnScreen() || e->IsOccluded()) {
            if (!(mi->m_nFlags & 1))
                mi->m_nAlpha = 0xff;
            mi->m_nFlags &= 0xfffe;
            return 2;
        }
        if ((char)mi->m_nAlpha == -1)
            e->m_flags &= ~0x8000u;
        else
            e->m_flags |= 0x8000;
        if (!lod)
            return 1;
        if ((char)mi->m_nAlpha == -1)
            lod->m_numLodChildrenRendered++;
        if (lod->m_numLodChildren < 2)
            return 1;
        Func_569780(e, dist);
        return 0;
    }
    if (e->m_flags & 0x80000)
        return 0;
    if (!mi->m_pRwObject || draw <= dist - 20.0) {
        if (draw <= dist - 50.0)
            return 0;
        if (!timeOk)
            return 0;
        if (!(e->m_flags & 0x80))
            return 0;
        if (!e->m_rwObject)
            e->CreateRwObject();
        return 3;
    }
    if (!e->m_rwObject) {
        e->CreateRwObject();
        if (!e->m_rwObject)
            return 0;
    }
    if (!(e->m_flags & 0x80))
        return 0;
    if (!e->IsOnScreen() || e->IsOccluded()) {
        if (!(mi->m_nFlags & 1))
            mi->m_nAlpha = 0xff;
        mi->m_nFlags &= 0xfffe;
        return 0;
    }
    e->m_flags |= 0x8000;
    if (!e->m_lod || e->m_lod->m_numLodChildren < 2) {
        Func_5694f0(e, dist);
        return 0;
    }
    Func_569780(e, dist);
    return 0;
}

// Android CRenderer::SetupEntityVisibility. Steam also checks replay mode in first person.

// 0x56a350
int SetupEntityVisibility(CEntity* e, float* dist) {
    CBaseModelInfo* mi = gModelInfos[e->m_modelIndex];
    void* atomic = AtomicInfo_56a(mi);
    bool timeOk = true;
    if ((e->m_typeStatus & 7) == 2 && !(e->m_flags & 0x80000000)) {
        if (!gRenderTunnels && (e->m_flags & 0x40000000))
            return 0;
        if (!gRenderOutsideTunnels && !(e->m_flags & 0x40000000))
            return 0;
    }
    if (!atomic) {
        if (MiType_56a(mi) != 5 && MiType_56a(mi) != 4) {
            if ((CEntity*)FindPlayerVehicle(-1, false) == e && gbFirstPersonRunThisFrame && gReplayMode != 1) {
                int mode = gCamera.m_cams[gCamera.m_nActiveCam].m_nDirectionWasLooking;
                if (!(FindPlayerVehicle(-1, false)->m_nVehicleType == 9 && (((CBike*)FindPlayerVehicle(-1, false))->m_bikeFlags & 0x80))) {
                    if (mode == 3)
                        return 2;
                    short m = e->m_modelIndex;
                    if (m == 0x1b0 || m == 0x1b5 || gCamera.m_bInATunnelAndABigVehicle)
                        return 2;
                    bool skip = false;
                    if (mode == 0) {
                        if (((CVehicle*)e)->m_pHandling->m_nModelFlags & 0x4000)
                            return 2;
                        if (((CVehicle*)e)->m_nVehicleType == 5 && m != 0x1c5 && m != 0x1c6 && m != 0x1ae && m != 0x1cc)
                            skip = true;
                    }
                    if (!skip) {
                        gEntity = e;
                        return 2;
                    }
                }
            }
            if (!e->m_rwObject)
                return 0;
            if (!(e->m_flags & 0x80) && (!gMirrorsOn || e->m_modelIndex != 0))
                return 0;
            if (!e->IsInCurrentArea() && (e->m_typeStatus & 7) == 2)
                return 0;
            if (!e->IsOnScreen() || e->IsOccluded())
                return 2;
            if (!(e->m_flags & 0x4000))
                return 1;
            e->m_flags &= ~0x8000u;
            Func_5694f0(e, CamDist_56a(EntPos_56a(e)));
            return 0;
        }
    } else if (MiType_56a(mi) == 3) {
        CTimeInfo* t = MiTime_56a(mi);
        int other = t->otherModel;
        // Android's time getters return int. Keep both promotions for the original register order.
        int off = t->off;
        int on = t->on;
        if (!GetIsTimeInRange(on, off)) {
            if (other == -1 || gModelInfos[other]->m_pRwObject) {
                e->DeleteRwObject();
                return 0;
            }
            timeOk = false;
        } else if (other != -1 && gModelInfos[other]->m_pRwObject)
            mi->m_nAlpha = 0xff;
    } else if (e->m_flags & 0x80000) {
        if (!e->m_rwObject)
            return 0;
        if (!(e->m_flags & 0x80) && (!gMirrorsOn || e->m_modelIndex != 0))
            return 0;
        if (!e->IsOnScreen() || e->IsOccluded())
            return 2;
        if (e->m_flags & 0x4000) {
            AddToRenderList(e, CamDist_56a(EntPos_56a(e)));
            e->m_flags &= ~0x8000u;
            return 0;
        }
        return 1;
    }
    unsigned char area = e->m_areaCode;
    if (area != gCurrArea && area != 0xd)
        return 0;
    CVector delta;
    if (e->m_lod)
        delta = *PLACEABLE_POS(e->m_lod);
    else
        delta = *PLACEABLE_POS(e);
    delta -= gStreamPos;
    // Steam inlines this magnitude but calls 0x408600 in both draw-last branches.
    *dist = sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
    if (*dist > 300.0f) {
        float drawDistance = mi->m_fDrawDistance * gCamera.LODDistMultiplier;
        if (300.0f < drawDistance && *dist < drawDistance + 20.0f)
            *dist += drawDistance - 300.0f;
    }
    return SetupMapEntityVisibility(e, mi, *dist, timeOk);
}

// a big building (lod sector list) against the render list

// 0x56a7b0
int SetupBigBuildingVisibility(CEntity* e, float* dist) {
    CBaseModelInfo* mi = gModelInfos[e->m_modelIndex];
    bool timeOk = true;
    unsigned char area = e->m_areaCode;
    if (area != gCurrArea && area != 0xd)
        return 0;
    if (MiType_56a(mi) == 3) {
        CTimeInfo* t = MiTime_56a(mi);
        int other = t->otherModel;
        if (!GetIsTimeInRange(t->on, t->off)) {
            if (other == -1 || gModelInfos[other]->m_pRwObject) {
                e->DeleteRwObject();
                return 0;
            }
            timeOk = false;
        } else if (other != -1 && gModelInfos[other]->m_pRwObject)
            mi->m_nAlpha = 0xff;
    } else if (MiType_56a(mi) == 6) {
        if (!e->IsVisibleOnScreen())
            return 0;
        if (e->IsOccluded())
            return 0;
        return 1;
    }
    CEntity* lod = e->m_lod;
    CVector q = *EntPos_56a(e);
    float dx = q.x - gStreamPos.x, dy = q.y - gStreamPos.y, dz = q.z - gStreamPos.z;
    float d = sqrtf(dy * dy + dx * dx + dz * dz);
    *dist = d;
    if ((char)e->m_numLodChildrenRendered > 0) {
        if (lod)
            lod->m_numLodChildrenRendered++;
        if (e->m_numLodChildren < 2)
            e->m_numLodChildrenRendered = 0;
        else
            PushLodPair_56a(e, *dist);
        if (!e->m_rwObject)
            e->CreateRwObject();
        return 3;
    }
    int r = SetupMapEntityVisibility(e, mi, d, timeOk);
    if (r == 1) {
        if (e->m_numLodChildren > 1) {
            if (lod && (char)mi->m_nAlpha == -1)
                lod->m_numLodChildrenRendered++;
            PushLodPair_56a(e, *dist);
            return 0;
        }
        return 1;
    }
    return r;
}

// the lists of one sector cell (see 0x569590) against the render list; models out of view are
// requested while the cell is near or in front of the camera

// 0x56a9b0
void ScanSectorList(int x, int y) {
    bool inView = false;
    float dx = (float)((x - 60) * 50.0 + 25.0) - gStreamPos.x;
    float dy = (float)(50.0 * (y - 60) + 25.0) - gStreamPos.y;
    if (!(dx * dx + dy * dy < 10000.0f)) {
        float a = (atan2f(-dx, dy) - gCamHeading);
        if (fabs(LimitAngle(a)) < 0.36f)
            inView = true;
    } else
        inView = true;
    SetCurrentSector_569590(x, y);
    for (int k = 0; k < 5; k++) {
        CPtrNode** l = (CPtrNode**)gColPluginBuf.ptrs[k];
        if (!l)
            continue;
        for (CPtrNode* n = *l; n;) {
            CEntity* e = (CEntity*)n->item;
            n = n->next;
            if (e->m_ScanCode == gScanCode)
                continue;
            e->m_flags &= ~0x20000u;
            e->m_ScanCode = gScanCode;
            float d;
            switch (SetupEntityVisibility(e, &d)) {
                case 0:
                    if ((e->m_typeStatus & 7) == 4) {
                        CAtomicModelInfo* atomic = (CAtomicModelInfo*)AtomicInfo_56a(gModelInfos[e->m_modelIndex]);
                        unsigned short f;
                        if (atomic && ((f = atomic->m_nFlags & 0x7800) == 0x2000 || f == 0x2800))
                            goto invisible;
                    }
                    break;
                case 1:
                    Func_5694f0(e, d);
                    break;
                case 2:
                invisible:
                    e->m_flags |= 0x20000;
                    if (e->m_flags & 0x200000) {
                        CVector* p = EntPos_56a(e);
                        float range = 30.0f;
                        if ((e->m_typeStatus & 7) == 2 && (((CVehicle*)e)->m_vehicleLowerFlagBytes[1] & 1))
                            range = 200.0f;
                        float ex = gStreamPos.x - p->x;
                        if (-range < ex && ex < range) {
                            float ey = gStreamPos.y - EntPos_56a(e)->y;
                            if (-range < ey && ey < range && gNumLodList < 0x95)
                                gListD[gNumLodList++] = e;
                        }
                    }
                    break;
                case 3:
                    if (!gIplLoadingDisabled && e->IsOnScreen() && !gInTheSky) {
                        bool req;
                        if (gStreamingInfo[e->m_modelIndex].loadState == 1)
                            req = inView || !(gLoadingPriority && gNumRequests > 0);
                        else if (!e->IsOccluded() && inView) {
                            gLoadingPriority = 1;
                            req = true;
                        } else
                            req = !(gLoadingPriority && gNumRequests > 0);
                        if (req)
                            RequestModel(e->m_modelIndex,0);
                    }
                    break;
            }
        }
    }
}

// a lod cell (30 x 30 of 200 m) against the render list

// 0x56acc0
void ScanBigBuildingList(int x, int y) {
    if (x < 0 || y < 0 || x >= 0x1e || y >= 0x1e)
        return;
    bool inView = false;
    CPtrNode* n = gLodLists[x + y * 30].head;
    float dx = (float)((x - 15) * 200.0 + 100.0) - gStreamPos.x;
    float dy = (float)(200.0 * (y - 15) + 100.0) - gStreamPos.y;
    float d2 = dx * dx + dy * dy;
    if (d2 < 80000.0f)
        inView = true;
    else {
        float a = (atan2f(-dx, dy) - gCamHeading);
        if (fabs(LimitAngle(a)) <= 0.7f)
            inView = true;
    }
    for (; n; n = n->next) {
        CEntity* e = (CEntity*)n->item;
        if (e->m_ScanCode == gScanCode)
            continue;
        e->m_ScanCode = gScanCode;
        float d;
        int r = SetupBigBuildingVisibility(e, &d);
        switch (r) {
            case 1:
                Func_5694f0(e, (float)(d + 0.01f));
                e->m_flags &= ~0x20000u;
                break;
            case 3:
                if (!gIplLoadingDisabled && inView)
                    RequestModel(e->m_modelIndex,0);
                break;
        }
    }
}

// the world scan for the render list: the camera's view frustum as 13 points (apex, the far corners,
// the corners at 300 m and those narrowed to 0.2), in world space, then the sector cells under the near
// polygon (0x56a9b0) and the lod cells under the far one (0x56acc0); 0xc07782 is set while the camera
// barely moved or turned since last frame

// 0x56b1d0
void ScanWorld() {
    float farDist = gCamera.m_pRwCamera->farPlane;
    float wx = gCamera.m_pRwCamera->viewWindow.x, wy = gCamera.m_pRwCamera->viewWindow.y;
    float v[13][3];
    v[0][0] = 0.0f;
    v[0][1] = 0.0f;
    v[0][2] = 0.0f;
    v[1][0] = farDist * -wx;
    v[1][1] = wy * farDist;
    v[1][2] = farDist;
    v[2][0] = wx * farDist;
    v[2][1] = wy * farDist;
    v[2][2] = farDist;
    v[3][0] = wx * farDist;
    v[3][1] = -wy * farDist;
    v[3][2] = farDist;
    v[4][0] = -wx * farDist;
    v[4][1] = -wy * farDist;
    v[4][2] = farDist;
    memset(v[5], 0, 0x60);
    RwFrame* frame = gCamera.m_pRwCamera->object.object.parent;
    gEntity = 0;
    Func_768be0();
    if (gScanCode < 0xffff)
        gScanCode++;
    else {
        ClearScanCodes();
        gScanCode = 1;
    }
    CVector* cp = CamPos_56b1();
    float dx = cp->x - gPrevCameraPos.x, dy = cp->y - gPrevCameraPos.y, dz = cp->z - gPrevCameraPos.z;
    if (dx * dx + dy * dy + dz * dz < 16.0f && gCamera.m_cameraMatrix.up.y * gPrevCameraFwd.y + gCamera.m_cameraMatrix.up.x * gPrevCameraFwd.x + gCamera.m_cameraMatrix.up.z * gPrevCameraFwd.z > 0.98f)
        gCameraBarelyMoved = 1;
    else
        gCameraBarelyMoved = 0;
    gPrevCameraPos = *CamPos_56b1();
    gPrevCameraFwd = gCamera.m_cameraMatrix.up;
    float inv = 1.0f / farDist;
    static const int near_[4] = {5, 6, 9, 10}, src[4] = {1, 2, 3, 4}, narrow[4] = {7, 8, 11, 12};
    for (int k = 0; k < 4; k++) {
        float a = (float)(v[src[k]][0] * 300.0), b = (float)(v[src[k]][1] * 300.0), c = (float)(v[src[k]][2] * 300.0);
        float* n = v[near_[k]];
        n[0] = inv * a;
        n[1] = inv * b;
        n[2] = inv * c;
        float* w = v[narrow[k]];
        w[0] = (float)(n[0] * 0.2f);
        w[1] = (float)(n[1] * 0.2f);
        w[2] = n[2];
    }
    RwV3dTransformPoints((RwV3d *)v[0], (const RwV3d *)v[0], 13, &frame->modelling);
    gLoadingPriority = 0;
    float poly[10];
    static const int nearPoly[5] = {0, 5, 6, 9, 10}, farPoly[5] = {0, 1, 2, 3, 4};
    for (int k = 0; k < 5; k++) {
        poly[k * 2] = (float)(v[nearPoly[k]][0] / 50.0 + 60.0);
        poly[k * 2 + 1] = (float)(v[nearPoly[k]][1] / 50.0 + 60.0);
    }
    ScanPolygon(poly, 5, ScanSectorList);
    for (int k = 0; k < 5; k++) {
        poly[k * 2] = (float)(v[farPoly[k]][0] / 200.0 + 15.0);
        poly[k * 2 + 1] = (float)(v[farPoly[k]][1] / 200.0 + 15.0);
    }
    ScanPolygon(poly, 5, ScanBigBuildingList);
}

// requests the models of the list's entities (once per scan) that are visible now and within the
// range of the point at 0xc09aac and their lod distance

// 0x56b730
void ScanPtrList_RequestModels(CPtrNode** list) {
    for (CPtrNode* n = *list; n;) {
        CEntity* e = (CEntity*)n->item;
        n = n->next;
        if (e->m_ScanCode == gScanCode)
            continue;
        e->m_ScanCode = gScanCode;
        float range = gStreamRange;
        unsigned char area = e->m_areaCode;
        if (area != gCurrArea && area != 0xd)
            continue;
        CBaseModelInfo* mi = gModelInfos[e->m_modelIndex];
        CTimeInfo* t = mi->GetTimeInfo();
        if (t) {
            unsigned b = t->off;
            unsigned a = t->on;
            if (!GetIsTimeInRange(a, b))
                continue;
        }
        CVector p = *(e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement);
        p.x -= gStreamPos.x;
        p.y -= gStreamPos.y;
        p.z -= gStreamPos.z;
        float d = (float)sqrt((double)(p.x * p.x + p.y * p.y + p.z * p.z));
        float r = gModelInfos[e->m_modelIndex]->m_pColModel->m_boundSphere.m_radius;
        if (d <= r + range && d < mi->m_fDrawDistance * gCamera.LODDistMultiplier)
            RequestModel(e->m_modelIndex,gStreamingFlags);
    }
}

// the render list for this frame: zone flags at the camera, the lod multiplier from the player's height
// (flying), the stream position / heading / range, then the world scan (0x56b1d0) and 0x5697e0

// 0x56b890
void ConstructRenderList() {
    int z = CullZoneAttribs(*CamPos_56b8());
    gRenderTunnels = (z & 0x880) != 0;
    if ((z & 0x80) || (gRenderOutsideTunnels = 0, !(z & 0x800)))
        gRenderOutsideTunnels = 1;
    gEvictBigScale = 1.0f;
    gInTheSky = 0;
    CPlayerPed* ped = FindPlayerPed(-1);
    if (ped && !(char)ped->m_areaCode) {
        float h0 = gCamera.CalculateGroundHeight(0);
        float h2 = gCamera.CalculateGroundHeight(2);
        CVector* pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
        if (pp->z - h0 > 50.0) {
            pp = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
            if (pp->z - h2 > 10.0 && FindPlayerVehicle(-1, false))
                gInTheSky = 1;
        }
        float cz = CamPos_56b8()->z;
        if (cz > gLowLodDistScaleMinHeight) {
            float t = (cz - gLowLodDistScaleMinHeight) / (gLowLodDistScaleMaxHeight - gLowLodDistScaleMinHeight);
            if (t > 1.0f)
                t = 1.0f;
            gEvictBigScale = (gLowLodDistScaleMax - 1.0f) * t + 1.0f;
        }
    }
    gEvictBigScale = gCurColours.m_fLodDistMult * gEvictBigScale;
    SetupMirrors();
    UpdateOccluders();
    gNumListB = 0;
    gNumListA = 0;
    gNumLodList = 0;
    gStreamPos = *CamPos_56b8();
    CPlaceable* c = &gCamera;
    float heading = c->m_matrix ? atan2f(-c->m_matrix->up.x, c->m_matrix->up.y) : c->m_placement.heading;
    gCamHeading = heading;
    gStreamRange = gCamera.m_pRwCamera->farPlane;
    gLodRenderList = &gColPluginBuf.pairs[6];
    gLodDontRenderList = &gColPluginBuf.pairs[0x800]; // the second half of the scratch buffer (0xd1bc28)
    ScanWorld();
    Func_5697e0();
    StartRenderEntities();
}

// 0x56bac0
void ScanSectorList_RequestModels(int x, int y) {
    if (x >= 0 && y >= 0 && x < 120 && y < 120) {
        CPtrNode** s = (CPtrNode**)GetSector(x, y);
        ScanPtrList_RequestModels(s);
        ScanPtrList_RequestModels(s + 1);
        ScanPtrList_RequestModels(&gRepeatSectors[(y & 0xf) * 0x10 + (x & 0xf)].lists[2].AsPtrList()->head);
    }
}

// requests the models in the sectors under the view triangle of the camera matrix m (the camera's
// frame when 0), streamed with flags; the triangle's far edge at 300 m on the side facing the ground

// 0x56bb20
void Renderer_RequestObjectsInFrustum(RwMatrix* m, int flags) {
    RwCamera* cam = gCamera.m_pRwCamera;
    float farDist = cam->farPlane;
    float wx = cam->viewWindow.x, wy = cam->viewWindow.y;
    float v[13][3];
    v[0][0] = v[0][1] = v[0][2] = 0.0f;
    v[1][0] = farDist * -wx;
    v[1][1] = wy * farDist;
    v[1][2] = farDist;
    v[2][0] = wx * farDist;
    v[2][1] = wy * farDist;
    v[2][2] = farDist;
    v[3][0] = wx * farDist;
    v[3][1] = -wy * farDist;
    v[3][2] = farDist;
    v[4][0] = -wx * farDist;
    v[4][1] = -wy * farDist;
    v[4][2] = farDist;
    memset(v[5], 0, 0x60);
    if (gScanCode < 0xffff)
        gScanCode++;
    else {
        ClearScanCodes();
        gScanCode = 1;
        cam = gCamera.m_pRwCamera;
    }
    if (!m)
        m = &cam->object.object.parent->modelling;
    gStreamPos.x = m->pos.x;
    gStreamPos.y = m->pos.y;
    gStreamPos.z = m->pos.z;
    gStreamRange = 300.0f;
    gStreamingFlags = flags;
    float* a;
    float* b;
    if (m->at.z > 0.0f) {
        a = v[4];
        b = v[3];
    } else {
        a = v[1];
        b = v[2];
    }
    float inv = 1.0f / farDist;
    v[5][0] = inv * a[0] * 300.0f;
    v[5][1] = inv * a[1] * 300.0f;
    v[5][2] = inv * a[2] * 300.0f;
    v[6][0] = inv * (b[0] * 300.0f);
    v[6][1] = inv * (b[1] * 300.0f);
    v[6][2] = inv * (b[2] * 300.0f);
    RwV3dTransformPoints((RwV3d *)v[0], (const RwV3d *)v[0], 13, m);
    float poly[6];
    poly[0] = (float)(v[0][0] / 50.0 + 60.0);
    poly[1] = (float)(v[0][1] / 50.0 + 60.0);
    poly[2] = (float)(v[5][0] / 50.0 + 60.0);
    poly[3] = (float)(v[5][1] / 50.0 + 60.0);
    poly[4] = (float)(v[6][0] / 50.0 + 60.0);
    poly[5] = (float)(v[6][1] / 50.0 + 60.0);
    ScanPolygon(poly, 3, ScanSectorList_RequestModels);
}

// the same for a point and heading (a matrix looking down 90 degrees, turned by the heading)

// 0x56be00
void RequestObjectsInDirection(CVector* pos, float heading, int unused) { // unused: every caller pushes a third int (0x20)
    float m[16];
    m[0] = 1.0f;
    m[1] = 0.0f;
    m[2] = 0.0f;
    *(unsigned*)&m[3] |= 0x20003;
    m[4] = 0.0f;
    m[5] = 1.0f;
    m[6] = 0.0f;
    m[8] = 0.0f;
    m[9] = 0.0f;
    m[10] = 1.0f;
    m[12] = 0.0f;
    m[13] = 0.0f;
    m[14] = 0.0f;
    float xAxis[3] = {1.0f, 0.0f, 0.0f}, zAxis[3] = {0.0f, 0.0f, 1.0f};
    RwMatrixRotate((RwMatrix *)m, (const RwV3d *)xAxis, 90.0f, (RwOpCombineType)0);
    RwMatrixRotate((RwMatrix *)m, (const RwV3d *)zAxis, (float)(heading * 180.0 / PI + 180.0), (RwOpCombineType)2);
    RwMatrixTranslate((RwMatrix *)m, (const RwV3d *)pos, (RwOpCombineType)2);
    Renderer_RequestObjectsInFrustum((RwMatrix*)m, 0x20);
}

// name: Android CRopes::Init (8 ropes type=0, crane control=0)
// 0x56bed0
void InitRopes() {
    gChains[0].type = 0;
    gChains[1].type = 0;
    gChains[2].type = 0;
    gChains[3].type = 0;
    gChains[4].type = 0;
    gChains[5].type = 0;
    gChains[6].type = 0;
    gChains[7].type = 0;
    gChainControl = 0;
}

// one record at 0xc09ae0 (8 of them): a chain of 32 points, as 0x56d120 sets it up
// index of the used record whose id is key, else -1

// 0x56ae40
int GetObjectsInFrustum(CEntity** outEntities, float farPlane, RwMatrix* matrix) {
    RwCamera* cam = gCamera.m_pRwCamera;
    CVector pts[13];
    pts[0].x = 0.0f;
    pts[0].y = 0.0f;
    pts[0].z = 0.0f;
    pts[1].x = -cam->viewWindow.x * farPlane;
    pts[1].y = cam->viewWindow.y * farPlane;
    pts[1].z = farPlane;
    pts[2].x = cam->viewWindow.x * farPlane;
    pts[2].y = cam->viewWindow.y * farPlane;
    pts[2].z = farPlane;
    pts[3].x = cam->viewWindow.x * farPlane;
    pts[3].y = -cam->viewWindow.y * farPlane;
    pts[3].z = farPlane;
    pts[4].x = -cam->viewWindow.x * farPlane;
    pts[4].y = -cam->viewWindow.y * farPlane;
    pts[4].z = farPlane;
    memset(&pts[5], 0, 8 * sizeof(CVector));
    if (gScanCode < 0xffff) {
        gScanCode++;
    } else {
        ClearScanCodes();
        gScanCode = 1;
        cam = gCamera.m_pRwCamera;
    }
    RwMatrix* mat = (RwMatrix*)(matrix ? (void*)matrix : (void*)&cam->object.object.parent->modelling);
    CVector* pos = gCamera.m_matrix ? &gCamera.m_matrix->pos : gCamera.m_placement.GetPos();
    gStreamPos = *pos;
    gStreamRange = 300.0f;
    if (mat->at.z > 0.0f) {
        pts[1] = pts[4];
        pts[2] = pts[3];
    }
    RwV3dTransformPoints(pts, pts, 13, mat);
    gpEntityList = outEntities;
    float tri[6];
    tri[0] = pts[0].x / 50.0 + 60.0;
    tri[1] = pts[0].y / 50.0 + 60.0;
    tri[2] = pts[1].x / 50.0 + 60.0;
    tri[3] = pts[1].y / 50.0 + 60.0;
    tri[4] = pts[2].x / 50.0 + 60.0;
    tri[5] = pts[2].y / 50.0 + 60.0;
    ScanPolygon(tri, 3, matrix ? Func_569620 : Func_5696b0);
    return (int)(gpEntityList - outEntities);
}

// Retail leaf entries return incoming ECX without accessing storage. The owning
// types are unestablished; fastcall adapters preserve the observed x86 ABI.
// 0x56bec0
void* __fastcall DeadCode_56bec0(void* self) { return self; }
