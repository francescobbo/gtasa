#include <string.h>
#include "Maths.h"
#include "NodeNamePlugin.h"
#include "Pool.h"
#include "Vector.h"
#include "Box.h"
#include "EntryInfoNode.h"
#include "EntryInfoList.h"
#include "ColModel.h"
#include "ColData.h"
#include "ColBox.h"
#include "ColTriangle.h"
#include "ColSphere.h"
#include "CompressedVector.h"
#include "tColFileHeader234.h"
#include "tColFileSphere.h"
#include "BaseModelInfo.h"
#include "VehicleModelInfo.h"
#include "CDamageAtomicModelInfo.h"
#include "CarGenerator.h"
#include "FileCarGenerator.h"
#include <stdio.h>
#include "DataGlobalsC.h"
#include "CShortPosRecord.h"
#include "CBoxHolder.h"
#include "rw_api.h"
#include "RpAtomic.h"

// COL1 file header through the sphere count; sphere records immediately follow it.
struct tColFileHeader1 {
    float boundRadius;
    CVector boundCenter, boundMin, boundMax;
    short numSpheres, padding;
};
typedef char tColFileHeader1_size_check[sizeof(tColFileHeader1) == 0x2c || sizeof(void*) != 4 ? 1 : -1];

// Boundary: unproven: model and clump loaders (0x546f20-0x547620, one address run of Models/ModelFileLoad.cpp: LoadLine, LoadClump, atomic and collision loads) with CShortPosRecord's setters (0x546f60-0x546fd0) and CColData::CountShadowVertices / CBoxHolder (0x5475b0-0x547610) inside it; dominant class: file loading.
bool FileReadLine(FILE* f, char* buf, int size); // 0x548950 (Pad.cpp)
char gLineBuffer[0x200]; // 0xbfeb38
void SetColModelInfo(CClumpModelInfo* mi);                                                   // 0x419d40
void UseVehicleTextures();                                                        // 0x4d17d0
void StopVehicleTextures();                                                       // 0x4d17f0
int gLoadingModelId_bfeb30; // 0xbfeb30
void SetAtomicRenderCB(RpAtomic* atomic, RpAtomicCallBackRender cb); // 0x766fb0
void SetAtomicModelId(RpAtomic* atomic, short id);              // 0x7668b0
float gGameAccelerationConst_ModelFileLoad = 0.0004f; // 0x93f7d8
char Func_761070(void* stream);  // 0x761070 (reads the model's clump)
void* Func_761120(void* stream); // 0x761120 (RwHelpers.cpp)

// 0x89aad0 target: ??__EgGameAccelerationConstX10_ModelFileLoad@@YAXXZ
float gGameAccelerationConstX10_ModelFileLoad = gGameAccelerationConst_ModelFileLoad * 10.0; // 0xbfeb28

// 0x546f60
void CShortPosRecord::Func_546f60(char a0) { field_28 = a0; }

// 0x546f90
void CShortPosRecord::Func_546f90(unsigned char a0) { field_1c_b29 = a0; }

// 0x546fb0
void CShortPosRecord::Func_546fb0(int a0) { field_30 = a0; }

// 0x546fc0
void CShortPosRecord::Func_546fc0(char a0) { field_4c = a0; }

// 0x546fd0
void CShortPosRecord::Func_546fd0(short a0, short a1, short a2, char a3, char a4) {
    field_0 = a0;
    field_2 = a1;
    field_4 = a2;
    field_6 = a3;
    field_7 = a4;
}

// Next line of a data file in a static buffer: control characters and commas become spaces,
// leading blanks are skipped. NULL at the end of the file.
// 0x547000
char* LoadLine(FILE* f) {
    char* line = gLineBuffer;
    if (!FileReadLine(f, line, sizeof(gLineBuffer)))
        return 0;
    for (int i = 0; line[i]; ++i)
        if ((unsigned char)line[i] < ' ' || line[i] == ',')
            line[i] = ' ';
    while ((unsigned char)*line <= ' ' && *line)
        ++line;
    return line;
}

// next line of a text buffer (commas and control characters become spaces); null at the end
// 0x547070
char* ReadLineFromBuffer(char** buf, int* size) {
    unsigned char* p = (unsigned char*)*buf;
    char* out = gColPluginBuf.bytes;
    if (*size < 1 || !*p)
        return 0;
    while (*p != '\n' && *p) {
        *out = (*p < 0x20 || *p == ',') ? ' ' : *p;
        (*size)--;
        out++;
        p++;
        if (*size <= 0)
            break;
    }
    p++;
    *buf = (char*)p;
    *out = 0;
    char* l = gColPluginBuf.bytes;
    if ((unsigned char)*l <= 0x20)
        while (*l) {
            l++;
            if ((unsigned char)*l > 0x20)
                return l;
        }
    return l;
}

// the clump of a .dff file (0: none)
// 0x5470e0
RpClump* LoadClump_5470e0(const char* name) {
    RpClump* clump = 0;
    void* s = RwStreamOpen((RwStreamType)2, (RwStreamAccessType)1, name);
    if (RwStreamFindChunk((RwStream *)s, 0x10, 0, 0))
        clump = RpClumpStreamRead((RwStream *)s);
    RwStreamClose((RwStream *)s, 0);
    return clump;
}

// model name of a node: "<name>_dam" (damaged: true) and "<name>_L0" stripped
// 0x547130
void GetNameAndDamage_547130(const char* node, char* name, bool* damaged) {
    int n = strlen(node);
    if (node[n - 4] == '_' && node[n - 3] == 'd' && node[n - 2] == 'a' && node[n - 1] == 'm') {
        *damaged = true;
        strncpy(name, node, n - 4);
        name[n - 4] = 0;
    } else if (node[n - 3] == '_' && (node[n - 2] == 'L' || node[n - 2] == 'l') && node[n - 1] == '0') {
        *damaged = false;
        strncpy(name, node, n - 3);
        name[n - 3] = 0;
    } else {
        *damaged = false;
        strcpy(name, node);
    }
}

// atomic model clump callback: each atomic moves out of the clump onto its own frame and becomes the
// model's (damaged) atomic
// 0x5471e0
RpAtomic* SetAtomicModelCB_5471e0(RpAtomic* atomic, void* clump) {
    CAtomicModelInfo* mi = gModelInfos[gLoadingModelId_bfeb30]->AsAtomicModelInfoPtr();
    bool damaged;
    char name[24];
    GetNameAndDamage_547130(GetFrameNodeName(atomic->parent), name, &damaged);
    SetAtomicRenderCB(atomic, 0);
    if (damaged)
        mi->AsDamageAtomicModelInfoPtr()->SetDamagedAtomic(atomic);
    else
        mi->SetAtomic(atomic);
    RpClumpRemoveAtomic((RpClump *)clump, atomic);
    RpAtomicSetFrame(atomic, RwFrameCreate());
    SetAtomicModelId(atomic, (short)gLoadingModelId_bfeb30);
    return atomic;
}

// an atomic model from the stream: its clump's atomics become the model's (vehicle-textured models,
// flag 0x8000, read with the common vehicle textures)
// 0x547280
bool LoadAtomicFromStream(void* s, int id) {
    CAtomicModelInfo* mi = gModelInfos[id]->AsAtomicModelInfoPtr();
    bool vehTex = false;
    if (mi && (mi->m_nFlags & 0x8000)) {
        vehTex = true;
        UseVehicleTextures();
    }
    if (RwStreamFindChunk((RwStream *)s, 0x10, 0, 0)) {
        RpClump* c = RpClumpStreamRead((RwStream *)s);
        if (!c) {
            if (vehTex)
                StopVehicleTextures();
            return false;
        }
        gLoadingModelId_bfeb30 = id;
        RpClumpForAllAtomics(c, (RpAtomicCallBack)SetAtomicModelCB_5471e0, c);
        RpClumpDestroy(c);
    }
    if (!((CBaseModelInfo*)mi)->m_pRwObject)
        return false;
    if (vehTex)
        StopVehicleTextures();
    return true;
}

// clones the atomic into the clump (data) on the frame at +0xa0 of the atomic's frame
// 0x547320
RpAtomic* CloneAtomicToClump_547320(RpAtomic* atomic, void* clump) {
    void* c = RpAtomicClone(atomic);
    RpAtomicSetFrame((RpAtomic *)c, atomic->parent->field_a0);
    RpClumpAddAtomic((RpClump *)clump, (RpAtomic *)c);
    return atomic;
}

// a clump model from the stream (vehicles read with the common vehicle textures); models with flag
// 0x200 merge every clump in the stream into one
// 0x547360
bool LoadClumpFromStream(void* s, int id) {
    CClumpModelInfo* mi = (CClumpModelInfo*)gModelInfos[id];
    char type = mi->GetModelType();
    if (!(mi->m_nFlags & 0x200)) {
        if (!RwStreamFindChunk((RwStream *)s, 0x10, 0, 0))
            return false;
        if (type == 6) {
            SetColModelInfo(mi);
            UseVehicleTextures();
        }
        RpClump* c = RpClumpStreamRead((RwStream *)s);
        if (type == 6) {
            SetColModelInfo(0);
            StopVehicleTextures();
        }
        if (!c)
            return false;
        mi->SetClump(c);
        if (id == 0x1fc)
            ((CVehicleModelInfo*)mi)->m_nNumDoors = 2; // id 0x1fc (508) is a vehicle model: the +0x4c door count
        return true;
    }
    RpClump* clump = RpClumpCreate();
    RwFrame* frame = RwFrameCreate();
    clump->object.parent = frame;
    for (int found = RwStreamFindChunk((RwStream *)s, 0x10, 0, 0); found; found = RwStreamFindChunk((RwStream *)s, 0x10, 0, 0)) {
        RpClump* c = RpClumpStreamRead((RwStream *)s);
        if (!c)
            return false;
        RwFrameAddChild(frame, RwFrameCloneHierarchy(c->object.parent));
        RpClumpForAllAtomics(c, (RpAtomicCallBack)CloneAtomicToClump_547320, clump);
        RpClumpDestroy(c);
    }
    mi->SetClump(clump);
    return true;
}

// 0x5474a0
char StartLoadClumpFile(void* stream, int model) {
    char type = gModelInfos[model]->GetModelType();
    if (RwStreamFindChunk((RwStream *)stream, 0x10, 0, 0)) {
        if (type == 6)
            UseVehicleTextures();
        char r = Func_761070(stream);
        if (type == 6)
            StopVehicleTextures();
        return r;
    }
    return 0;
}

// 0x547500
bool FinishLoadClumpFile(void* stream, int model) {
    bool isVehicle = gModelInfos[model]->GetModelType() == 6;
    if (isVehicle)
        UseVehicleTextures();
    char* clump = (char*)Func_761120(stream);
    if (isVehicle)
        StopVehicleTextures();
    if (clump) {
        ((CClumpModelInfo*)gModelInfos[model])->SetClump((RpClump*)clump);
        return true;
    }
    return false;
}

// the bounds of a version 1 collision file record: radius, centre, box min / max
// 0x547560
void LoadCollisionBounds_547560(const float* src, CColModel* m) {
    m->m_boundSphere.m_radius = src[0];
    m->m_boundSphere.m_center.x = src[1];
    m->m_boundSphere.m_center.y = src[2];
    m->m_boundSphere.m_center.z = src[3];
    m->m_vecMin.x = src[4];
    m->m_vecMin.y = src[5];
    m->m_vecMin.z = src[6];
    m->m_vecMax.x = src[7];
    m->m_vecMax.y = src[8];
    m->m_vecMax.z = src[9];
}

// number of shadow vertices: the largest index in the shadow faces, plus one
// 0x5475b0
unsigned CColData::CountShadowVertices() {
    unsigned highest = 0;
    if (m_nNumShadowTriangles) {
        for (int i = 0; i < m_nNumShadowTriangles; ++i) {
            const CColTriangle* t = &((const CColTriangle*)m_pShadowTriangles)[i];
            if (t->m_vertices[0] > highest) highest = t->m_vertices[0];
            if (t->m_vertices[1] > highest) highest = t->m_vertices[1];
            if (t->m_vertices[2] > highest) highest = t->m_vertices[2];
        }
        ++highest;
    }
    return highest;
}

// 0x5475f0
CBoxHolder* CBoxHolder::Func_5475f0() {
    this->CBoundingBox::CBoundingBox();
    return this;
}

// 0x547600
CBoxHolder* CBoxHolder::Func_547600() {
    this->CBoundingBox::CBoundingBox();
    return this;
}

// 0x547610
CBoxHolder* CBoxHolder::Func_547610() {
    this->CBoundingBox::CBoundingBox();
    return this;
}

// a version 1 collision record (bounds, spheres, lines (skipped), boxes, vertices, faces) into m
// 0x547620
void LoadCollisionModel(const char* src, CColModel* m, const char* name) { // name: unused (the caller 0x5d2e70 passes it)
    LoadCollisionBounds_547560((const float*)src, m);
    CColData* d = new CColData;
    m->m_pColData = d;
    const tColFileHeader1* hdr = (const tColFileHeader1*)src;
    const char* p = src + sizeof(tColFileHeader1);
    // the COL1 record starts with the same bounds and sphere count as the COL2-4 header (+0x28 short)
    d->m_nNumSpheres = hdr->numSpheres;
    if (d->m_nNumSpheres > 0) {
        d->m_pSpheres = (CColSphere*)RwMalloc(d->m_nNumSpheres * sizeof(CColSphere), 0);
        for (int i = 0; i < d->m_nNumSpheres; i++) {
            const tColFileSphere* sp = (const tColFileSphere*)p;
            d->m_pSpheres[i].Set(sp->radius, sp->centre, sp->m_Surface.m_nMaterial, sp->m_Surface.m_nPiece, sp->m_Surface.m_nLight);
            p += sizeof(tColFileSphere);
        }
    } else
        d->m_pSpheres = 0;
    char numLines = *p;
    const short* q = (const short*)p;
    q += 2;
    d->m_nNoOfLines = numLines;
    if (numLines > 0)
        q += numLines * 0xc;
    else
        d->m_pLines = 0;
    d->m_nNoOfLines = 0;
    d->m_pLines = 0;
    d->m_nNumBoxes = *q;
    q += 2;
    const int* r = (const int*)q;
    if (d->m_nNumBoxes > 0) {
        d->m_pBoxes = (CColBox*)RwMalloc(d->m_nNumBoxes * sizeof(CColBox), 0);
        for (int i = 0; i < d->m_nNumBoxes; i++) {
            const CColBox* bx = (const CColBox*)r; // the 0x1c-byte box record has the CColBox layout
            d->m_pBoxes[i].Set(bx->m_min, bx->m_max, bx->m_Surface.m_nMaterial, bx->m_Surface.m_nPiece, bx->m_Surface.m_nLight);
            r += 7;
        }
    } else
        d->m_pBoxes = 0;
    int numVertices = *r++;
    if (numVertices > 0) {
        d->m_pVertices = RwMalloc(numVertices * sizeof(CCompressedVector), 0);
        for (int off = 0; numVertices != 0; numVertices--, off += 6, r += 3) {
            short* v = (short*)d->m_pVertices + off / 2;
            v[0] = (short)(*(float*)&r[0] * 128.0);
            v[1] = (short)(*(float*)&r[1] * 128.0);
            v[2] = (short)(*(float*)&r[2] * 128.0);
        }
    } else
        d->m_pVertices = 0;
    d->m_nNumTriangles = (short)*r++;
    if (d->m_nNumTriangles > 0) {
        d->m_pTriangles = (CColTriangle*)RwMalloc(d->m_nNumTriangles * sizeof(CColTriangle), 0);
        int i;
        for (i = 0; i < d->m_nNumTriangles; i++) {
            CColTriangle* f = &d->m_pTriangles[i];
            f->m_vertices[0] = (short)r[0];
            f->m_vertices[1] = (short)r[1];
            f->m_vertices[2] = (short)r[2];
            f->m_nMaterial = (char)r[3];
            f->m_nLighting = ((char*)r)[0xf];
            r += 4;
        }
        d->m_nNumTriangles = (short)i;
    } else
        d->m_pTriangles = 0;
    d->m_flags &= ~4;
    d->m_pShadowTriangles = 0;
    d->m_pShadowVertices = 0;
    m->m_pColData->m_nNumShadowVertices = 0;
    if (d->m_nNumSpheres || d->m_nNumBoxes || d->m_nNumTriangles)
        m->m_flags |= 1;
}
