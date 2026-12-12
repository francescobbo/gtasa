// Boundary: unproven: real-time shadow cast onto one entity's collision triangles, and the batch helper it uses (0x749500). The original calls 0x749840 from 0x749fa0; it is a separate object from StaticShadows.cpp (found by inlining trial).
#include "ColourSet_577.h"
#include "ColPoint.h"
#include "Maths.h"
#include "Ped.h"
#include "PlayerPed.h"
#include "ColModel.h"
#include "rw_min.h"
#include "RwRaster.h"
#include "RwD3D9Raster.h"
#include "SurfaceInfos.h"
#include "Matrix.h"
#include "ColData.h"
#include "ColFaceGroup.h"
#include "Vehicle.h"
#include "Automobile.h"
#include "Bike.h"
#include "Im2DVertex.h"
#include "RGBA.h"
#include "Vector.h"
#include "RealTimeShadowManager.h"
#include "ColTrianglePlane.h"
#include "ColTriangle.h"
#include "CompressedVector.h"
#include "Im3DVertex.h"
#include "SaveFiles.h"
#include "app_light.h"
#include "MarkerQueue.h"
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include "Pool.h"
#include "PointLight.h"
#include "Shadows.h"
#include "RtShadowInfo.h"
#include "SpeedFx.h"
#include "PtrNode.h"
#include "Rect.h"
#include "PlayerInfo.h"
#include "ColSphere.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdio.h>
#include <math.h>
#include "RwCamera.h"
#include "RpAtomic.h"
#include "BaseModelInfo.h"
#include "AEAudioGameState.h"
#include "FxQuality.h"
#include "FireMgr.h"
#include "List.h"
#include "Placeable.h"
#include "Timer.h"
#include "Camera.h"
#include "Sector.h"
#include "Zone.h"
#include "TimeInfo.h"
#include "FxManager.h"
#include "RwGlobals.h"
#include "Im3DVertex.h"
#include "DataGlobalsC.h"
#include "rw_api.h"
#include "World.h"
#include "MenuMgr.h"

void ReserveShadowBatch_747a70(int nIdx, int nVerts, unsigned short** idx, CIm3DVertex** verts);
void CommitShadowBatch_746f10();
void ColModelGetTrianglePlanes(class CColModel* col);                               // 0x417100
extern CSurfaceInfos gSurfaceInfos;                                              // 0xc0c750
bool TestSphereTriangle(const float* s, const CCompressedVector* verts, const CColTriangle* tri, const CColTrianglePlane* plane); // 0x414c50

// what 0x749500 gets in esi: the light direction, the projection into shadow texture space, the
// intensity and the entity's matrix
// one collision triangle (entity space, in tri) into the shadow batch when it faces the light and
// its projection touches the texture; the original takes info in esi and the normal in edi
// 0x749500
static CVector* AddRtShadowTriangle_749500(CRtShadowInfo* info, const CVector* n, CVector* tri) {
    CVector w[3], p[3];
    RwV3dTransformPoints(w, tri, 3, &info->world);
    CVector d = info->dir;
    if (n->y * d.y + n->x * d.x + n->z * d.z > 0.0f)
        return tri;
    RwV3dTransformPoints(p, w, 3, &info->proj);
    if (p[0].z < 0.0f && p[1].z < 0.0f && p[2].z < 0.0f)
        return tri;
    if (p[0].x < 0.0f && p[1].x < 0.0f && p[2].x < 0.0f)
        return tri;
    if (p[0].x > 1.0f && p[1].x > 1.0f && p[2].x > 1.0f)
        return tri;
    if (p[0].y < 0.0f && p[1].y < 0.0f && p[2].y < 0.0f)
        return tri;
    if (p[0].y > 1.0f && p[1].y > 1.0f && p[2].y > 1.0f)
        return tri;
    unsigned short* idx;
    CIm3DVertex* vtx;
    ReserveShadowBatch_747a70(3, 3, &idx, &vtx);
    for (int i = 0; i < 3; i++) {
        CIm3DVertex* v = vtx + i;
        v->pos.x = w[i].x;
        v->pos.y = w[i].y;
        v->pos.z = w[i].z + 0.06f;
        v->u = p[i].x;
        v->v = p[i].y;
    }
    for (int i = 0; i < 3; i++) {
        unsigned char c;
        if (!info->fade)
            c = info->alpha;
        else {
            float f = 1.0f - p[i].z * p[i].z;
            c = f >= 0.0f ? (unsigned char)(int)(info->alpha * f) : 0;
        }
        vtx[i].color = c | c << 8 | c << 16 | c << 24;
    }
    *(int*)idx = 0x10000;
    idx[2] = 2;
    CommitShadowBatch_746f10();
    return tri;
}

// the real-time shadow (camera at shadow->GetCam(), centre near +0x3c) on the collision triangles of
// e within 2 of the shadow's centre, offset by the shadow direction (fx fy)
// 0x749840
void CastRtShadowOnEntity_749840(CEntity* e, CVector* pos, float fx, float fy, float sx, float sy, int alpha, int g, int b,
                                 int a, float zDist, float scale, CPolyBunch** polys, CRealTimeShadow* shadow, char* unk) {
    if (!shadow)
        return;
    CRealTimeShadow* rts = shadow;
    CShadowCamera* cam = rts->GetCam();
    CEntity* ent = e;
    CColModel* colModel = gModelInfos[ent->m_modelIndex]->m_pColModel;
    CColData* col = colModel->m_pColData;
    if (!col)
        return;
    ColModelGetTrianglePlanes(colModel);
    CVector xAxis;
    xAxis.x = 1.0f;
    xAxis.y = 0.0f;
    xAxis.z = 0.0f;
    float camM[16];
    memcpy(camM, &cam->camera->object.object.parent->modelling, sizeof(camM));
    RwMatrixRotate((RwMatrix *)camM, &xAxis, -45.0f, (RwOpCombineType)1);
    CRtShadowInfo info;
    info.dir = *(CVector*)&camM[8];
    if (!ent->m_matrix) {
        ent->AllocateMatrix();
        ent->m_placement.UpdateMatrix(ent->m_matrix);
    }
    ent->m_matrix->CopyToRwMatrix(&info.world);
    RwMatrixInvert(&info.proj, (const RwMatrix *)camM);
    float vw = cam->camera->viewWindow.x;
    CVector sc;
    sc.x = (float)(-0.5 / (0.9f * vw));
    sc.y = sc.x;
    sc.z = (float)(1.0 / (vw * 0.8f + 0.0));
    RwMatrixScale(&info.proj, &sc, (RwOpCombineType)2);
    CVector tr;
    tr.x = 0.5f;
    tr.y = 0.0f;
    tr.z = 0.0f;
    RwMatrixTranslate(&info.proj, &tr, (RwOpCombineType)2);
    info.fade = 0;
    info.alpha = (unsigned char)alpha;
    if (!ent->m_matrix) {
        ent->AllocateMatrix();
        ent->m_placement.UpdateMatrix(ent->m_matrix);
    }
    RwMatrix rw, inv;
    ent->m_matrix->CopyToRwMatrix(&rw);
    RwMatrixInvert(&inv, &rw);
    CVector c = rts->worldCentre;
    c.x += -fx * 1.1f;
    c.y += -fy * 1.1f;
    c.z = (float)(c.z - 0.5);
    CVector lc;
    RwV3dTransformPoints(&lc, &c, 1, &inv);
    CColSphere sphere;
    sphere.Set_41aa80(2.0f, lc, 0, 0, 0xff);
    for (int i = 0; i < (short)col->m_nNumTriangles; i++) {
        CColTriangle* t = col->m_pTriangles + i;
        unsigned char surf = t->m_nMaterial;
        if (gSurfaceInfos.IsShootThrough(surf) || gSurfaceInfos.IsSeeThrough(surf))
            continue;
        CVector v[3];
        col->GetVertex(&v[0], t->m_vertices[0]);
        col->GetVertex(&v[1], t->m_vertices[1]);
        col->GetVertex(&v[2], t->m_vertices[2]);
        CColTrianglePlane* plane = (CColTrianglePlane*)col->m_pTrianglePlanes + i;
        if (!TestSphereTriangle(&sphere.m_center.x, (const CCompressedVector*)col->m_pVertices, t, plane))
            continue;
        CVector n;
        n.x = plane->normalX * 0.000244140625f;
        n.y = plane->normalY * 0.000244140625f;
        n.z = plane->normalZ * 0.000244140625f;
        float ox = (float)(n.x * 0.028f), oy = (float)(n.y * 0.028f), oz = (float)(n.z * 0.028f);
        for (int k = 0; k < 3; k++) {
            v[k].x += ox;
            v[k].y += oy;
            v[k].z += oz;
        }
        if (!AddRtShadowTriangle_749500(&info, &n, v))
            return;
    }
}
