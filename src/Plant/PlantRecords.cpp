// 0x5f6f90-0x5f76c0: procedural plant records (CPlantLocTri / CPlantColEntEntry list moves, plant colour,
// wind bending, the procedural-object flag of a model). One object of its own, apart from the plant
// manager code from 0x5f76c0 (render/CustomPipelines.cpp). Evidence: 0x5f7cc0 (65 bytes) and 0x5f7d10 (35
// bytes) call 0x5f7540 / 0x5f7610 and 0x5f80e0 calls 0x5f72d0 (87 bytes) twice, all without inlining;
// no function here calls one from 0x5f76c0 on.
// Boundary: class proof for the two record classes (CPlantLocTri::, CPlantColEntEntry:: mangled names); the start
// 0x5f6f90 is the objmap boundary (low confidence). Named by content: plant records.
#include "VisibilityPlugins.h"
#include "Entity.h"
#include "DataGlobals.h"
#include "DraftArg.h"
#include "FxQuality.h"
#include "ColData.h"
#include "ColModel.h"
#include "ColTriangle.h"
#include "ColFaceGroup.h"
#include "SurfaceInfos.h"
#include "Camera.h"
#include "Vector.h"
#include "Box.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "Pool.h"
#include <stdlib.h>
#include "CustomCarEnvMapPipeline.h"
#include "PipeObjectKind.h"
#include "RxD3D9ResEntryHeader.h"
#include "RwResEntry.h"
#include "RpAtomic.h"
#include "RpTriangle.h"
#include "RpLight.h"
#include "RxPipeline.h"
#include "RwRaster.h"
#include "RwTexture.h"
#include "RpMaterial.h"
#include "MaterialPipeParam.h"
#include "RGBAEmptyDtor.h"
#include "Sphere.h"
#include "PlantLocTri.h"
#include "PlantColEntEntry.h"
#include "PPTriPlantBuffer.h"
#include "d3d9_min.h"
#include "BaseModelInfo.h"
#include "VehicleModelInfo.h"
#include "RGBA.h"
#include "StaticObjects.h"
#include "ProcObjMan.h"
#include "Timer.h"
#include "Sector.h"
#include "Zone.h"
#include "FxManager.h"
#include "RwGlobals.h"
#include "DataGlobalsC.h"
#include "GeometryExtraColours.h"
#include "rw_api.h"
#include "WaterLevel.h"
#include "RwHelpers.h"

extern class CPlantColEntEntry* g_c908e8_5f; // 0xc908e8
extern class CPlantColEntEntry* g_c908ec_5f; // 0xc908ec
extern CSurfaceInfos gSurfaceInfos; // 0xc0c750
extern CPlantLocTri* gPlantFree54_c908d4; // 0xc908d4
extern CPlantLocTri* gPlantLists_c908d8[4]; // 0xc908d8

// 0x5f7270
CPlantColEntEntry* FindPlantRecordForEntity(CEntity* entity) {
    for (CPlantColEntEntry* record = g_c908ec_5f; record; record = record->m_next) {
        if (record->m_entity == entity)
            return record;
    }
    return 0;
}

struct CPlantSurfProp;

// unlink r from (head, prev/next) and put it at the front of to
template <class T>
static __forceinline void MoveRec_5f7(T*& from, T*& to, T* r) {
    if (!r->m_prev) {
        from = r->m_next;
        if (from)
            from->m_prev = 0;
    } else if (!r->m_next) {
        r->m_prev->m_next = 0;
    } else {
        r->m_next->m_prev = r->m_prev;
        r->m_prev->m_next = r->m_next;
    }
    r->m_next = to;
    r->m_prev = 0;
    to = r;
    if (r->m_next)
        r->m_next->m_prev = r;
}

// the plant colours from the time cycle's ambient colour (x 2.5 x 255 + 64, at most 255)
// 0x89b910 target: ??__EgPlantColour@@YAXXZ
// 0x89dab0 target: ??__FgPlantColour@@YAXXZ
CRGBAGlobal gPlantColour(255, 255, 255, 255); // 0xc90990
float Func_578d80();                         // 0x578d80
float Func_578da0();                         // 0x578da0
float Func_578dc0();                         // 0x578dc0
// 0x5f6fd0
void Func_5f6fd0() {
    CVector c;
    c.x = Func_578d80();
    c.y = Func_578da0();
    c.z = Func_578dc0();
    c.x *= 2.5;
    c.y *= 2.5;
    c.z *= 2.5;
    unsigned short r = (unsigned short)(c.x * 255.0) + 0x40;
    unsigned short g = (unsigned short)(c.y * 255.0) + 0x40;
    unsigned short b = (unsigned short)(c.z * 255.0) + 0x40;
    if (r > 0xff)
        r = 0xff;
    if (g > 0xff)
        g = 0xff;
    if (b > 0xff)
        b = 0xff;
    gPlantColour.r = (unsigned char)r;
    gPlantColour.g = (unsigned char)g;
    gPlantColour.b = (unsigned char)b;
}

extern float gWind;                 // 0xd0d040
float gWindTable_93f6f8[16] = {1.0f, 0.5f, 0.2f, 0.7f, 0.4f, 1.0f, 0.5f, 0.3f, 0.2f, 0.1f, 0.7f, 0.6f, 0.3f, 1.0f, 0.5f, 0.2f}; // 0x93f6f8
// the plants' wind bending: an interpolated table walk in strong wind, a slow sine otherwise
// 0x5f70c0
float Func_5f70c0() {
    static unsigned s_offset = rand();
    if (gWind >= 0.5f) {
        unsigned u = s_offset + gTimeMs * 8 & 0xffff;
        unsigned k = (u >> 12 & 0xf) + 1;
        float f = (float)((u & 0xfff) * (1.0 / 4096));
        float w = (1.0f - f) * gWindTable_93f6f8[k - 1] + 1.0f + f * gWindTable_93f6f8[k & 0xf];
        return w * 0.015 * gWind;
    }
    if (gWind >= 0.2)
        return sin((float)((gTimeMs & 0xfff) * 0.0015332)) * 0.008;
    return sin((float)((gTimeMs & 0xfff) * 0.0015332)) * 0.005;
}

// 0x5f72d0
void Func_5f72d0(CPlantLocTri** from, CPlantLocTri** to, CPlantLocTri* r) {
    MoveRec_5f7(*from, *to, r);
}

// 0x5f7440
void CPlantLocTri::Func_5f7440() {
    field_40 = 0;
    field_42 = 0;
    field_44 = 0;
    if (m_flags & 4)
        g_c44d20.Func_5bb430(this);
    if ((m_flags & 2) && !(m_flags & 1)) {
        MoveRec_5f7(gPlantLists_c908d8[3], gPlantFree54_c908d4, this);
        m_flags &= 0xf8;
        m_surface = 0xfe;
        return;
    }
    CPlantSurfProp* s = GetSurfaceEntry(m_surface);
    MoveRec_5f7(gPlantLists_c908d8[s->m_SlotId], gPlantFree54_c908d4, this);
    m_flags &= 0xf8;
    m_surface = 0xff;
}

// 0x5f7540
CPlantColEntEntry* CPlantColEntEntry::AddEntry(CEntity* e) {
    m_entity = e;
    e->RegisterReference((CEntity**)this);
    CColData* tris = e->GetColModel()->m_pColData;
    if (!tris)
        return 0;
    short n = tris->m_nNumTriangles;
    if (n <= 0)
        return 0;
    int count = n;
    m_numTris = n;
    m_tris = (CPlantLocTri**)RwMalloc(count * sizeof(CPlantLocTri*), 0);
    for (int i = 0; i < count; i++)
        m_tris[i] = 0;
    MoveRec_5f7(g_c908e8_5f, g_c908ec_5f, this);
    return this;
}

// 0x5f7610
void CPlantColEntEntry::ReleaseEntry() {
    if (m_tris) {
        for (int i = 0; i < m_numTris; i++) {
            CPlantLocTri* t = m_tris[i];
            if (t)
                t->Func_5f7440();
        }
        RwFree(m_tris);
        m_tris = 0;
        m_numTris = 0;
    }
    if (m_entity) {
        m_entity->CleanUpOldReference((CEntity**)this);
        m_entity = 0;
    }
    MoveRec_5f7(g_c908ec_5f, g_c908e8_5f, this);
}

// flag 0x200 (+0x12) when a collision face has a surface with procedural objects
// 0x5f7390
bool SetProcObjFlag(CBaseModelInfo* mi) {
    mi->m_nFlags &= 0xfdff;
    CColData* data = mi->m_pColModel->m_pColData;
    if (!data)
        return false;
    short n = data->m_nNumTriangles;
    if (!n)
        return false;
    for (int i = 0; i < n; i++) {
        CColTriangle* face = data->m_pTriangles + i;
        // the calls return bool in al (header declares int): test the low byte
        if ((unsigned char)gSurfaceInfos.IsProcObjSurface1(face->m_nMaterial)) {
            mi->m_nFlags |= 0x200;
            return true;
        }
        if ((unsigned char)gSurfaceInfos.IsProcObjSurface2(face->m_nMaterial)) {
            mi->m_nFlags |= 0x200;
            return true;
        }
    }
    return false;
}



// 0x5f7210
int Func_5f7210(CPlantLocTri* obj) {
    float radius = obj->m_radius;
    if (gCamera.IsSphereVisibleM((CVector*)&obj->field_0[9], radius, &gCamera.field_a4c) != 0)
        return 1;
    if (gCamera.m_bMirrorActive != 0 && gCamera.IsSphereVisibleM((CVector*)&obj->field_0[9], radius, &gCamera.field_a94) != 0)
        return 1;
    return 0;
}

// 0x5f7330
void Func_5f7330(CPlantColEntEntry** srcList, CPlantColEntEntry** dstList, CPlantColEntEntry* node) {
    // moves the entry from the head-linked list *srcList to the head of *dstList
    CPlantColEntEntry* prev = node->m_prev;
    if (prev == 0) {
        CPlantColEntEntry* next = node->m_next;
        *srcList = next;
        if (next != 0)
            next->m_prev = 0;
    } else if (node->m_next == 0) {
        prev->m_next = 0;
    } else {
        node->m_next->m_prev = prev;
        node->m_prev->m_next = node->m_next;
    }
    node->m_next = *dstList;
    node->m_prev = 0;
    *dstList = node;
    if (node->m_next != 0)
        node->m_next->m_prev = node;
}

// Constant-return routines retained by retail; original owning type is unestablished.
// 0x5f7290
char Func_5f7290() { return 1; }

// 0x5f72a0
char Func_5f72a0() { return 1; }

// 0x5f72b0
char Func_5f72b0() { return 1; }

// 0x5f72c0
char Func_5f72c0() { return 1; }

// Separate retail leaf entries return incoming ECX without accessing storage.
// The fastcall adapters preserve observed ABI; original class ownership is unestablished.
// 0x5f6fb0
void* __fastcall Func_5f6fb0(void* self) { return self; }
