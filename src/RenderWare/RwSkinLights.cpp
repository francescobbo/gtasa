// Boundary: unproven: skin and bone code (0x761e80, 0x762140, 0x7621d0, 0x762330) and the time-cycle light
// setup (0x762380, gLightMult, gAmbientCol); the bone table gRec_d137b0 it reads is defined in ClumpStream.cpp.

#include "Placeable.h"
#include "ColourSet_577.h"
#include "DraftArg.h"
#include "IntArrayDraft.h"
#include "Vector.h"
#include "RpAtomic.h"
#include "RpLight.h"
#include "RpHAnimHierarchy.h"
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include "Pool.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "RwGlobals.h"
#include "DataGlobalsC.h"
#include "rw_api.h"
#include "RwTexDictionary.h"
#include "RwStream.h"
#include "BoneTableEntry.h"
#include "RwHelpers.h"

extern float gAmbientCol2[3]; // 0xd13c1c
extern float gAmbientCol[4]; // 0xd13c2c
// 0x761e80
void CalcClumpBoundingSphere_761e80(RwObject* clump, float* sphere, char useLtm) {
    g_94d814_761 = useLtm;
    if (!clump || !sphere)
        return;
    sphere[3] = 0.0f;
    sphere[0] = sphere[1] = sphere[2] = 0.0f;
    int n = RpClumpGetNumAtomics((RpClump *)clump);
    if (!(1.0f <= (float)n))
        return;
    CVector sum;
    sum.x = sum.y = sum.z = 0.0f;
    RpClumpForAllAtomics((RpClump *)clump, Func_7617e0, &sum);
    float k = 1.0f / (float)n;
    float s4[4];
    s4[0] = k * sum.x;
    s4[1] = sum.y * k;
    s4[2] = k * sum.z;
    s4[3] = 0.0f;
    RpClumpForAllAtomics((RpClump *)clump, Func_761d70, s4);
    char inv[0x40];
    if (!g_94d814_761)
        RwMatrixInvert((RwMatrix *)((float*)inv), (const RwMatrix *)(&clump->parent->modelling));
    else
        RwMatrixInvert((RwMatrix *)((float*)inv), (const RwMatrix *)((const float*)RwFrameGetLTM(((void*)clump->parent))));
    RwV3dTransformPoints((CVector*)s4, (CVector*)s4, 1, (const RwMatrix *)inv);
    sphere[3] = s4[3];
    sphere[0] = s4[0];
    sphere[1] = s4[1];
    sphere[2] = s4[2];
}
extern BoneTableEntry gRec_d137b0[64]; // 0xd137b0
// repositions the bones of the clump's skinned atomic: each entry k transforms its point by its
// matrix into the translation of matrix k+1 (the loop starts at matrix 1)
// 0x762140
void Func_762140(void* clump) {
    void* atomic = 0;
    RpClumpForAllAtomics((RpClump *)clump, GetFirstAtomicCB_761680, &atomic);
    void* skin = RpSkinGeometryGetSkin(((RpAtomic*)atomic)->geometry);
    RpHAnimHierarchy* h = 0;
    RpClumpForAllAtomics((RpClump *)clump, GetSkinHierarchyCB_761870, &h);
    RwMatrix* matrices = RpHAnimHierarchyGetMatrixArray(h);
    int n = RpSkinGetNumBones((RpSkin*)skin);
    if (n > 1) {
        for (int k = 0; k < n - 1; k++) {
            const BoneTableEntry* e = &gRec_d137b0[k + 1];
            RwV3dTransformPoints(&matrices[k + 1].pos, &e->pos, 1, &matrices[e->index]);
        }
    }
}
// bind-pose bone positions relative to their parents (hierarchy push / pop flags give the parents)
// 0x7621d0
void GetSkinBonePositions(RwObject* clump, float* out) {
    if (!out)
        return;
    char* atomic = 0;
    RpClumpForAllAtomics((RpClump *)clump, GetFirstAtomicCB_761680, &atomic);
    void* skin = RpSkinGeometryGetSkin(((RpAtomic*)atomic)->geometry);
    RpHAnimHierarchy* h = 0;
    RpClumpForAllAtomics((RpClump *)clump, GetSkinHierarchyCB_761870, &h);
    out[0] = out[1] = out[2] = 0.0f;
    int parent = 0;
    int n = RpSkinGetNumBones((RpSkin*)skin);
    int stack[32];
    int* sp = stack;
    for (int i = 1; i < n; i++) {
        float m[16], pm[16];
        RwMatrix inv;
        memcpy(m, RpSkinGetSkinToBoneMatrices((RpSkin*)skin) + i, 0x40);
        RwMatrixInvert(&inv, (const RwMatrix *)m);
        memcpy(pm, RpSkinGetSkinToBoneMatrices((RpSkin*)skin) + parent, 0x40);
        RwV3dTransformPoints((RwV3d *)out + i, &inv.pos, 1, (const RwMatrix *)pm);
        unsigned f = h->pNodeInfo[i].flags;
        if (f & 2)
            *++sp = parent;
        if (f & 1)
            parent = *sp--;
        else
            parent = i;
    }
}

// destroys the current RW animation of a skinned atomic's hierarchy
// 0x762330
RpAtomic* AtomicRemoveAnimFromSkin(RpAtomic* atomic, void*) {
    if (RpSkinGeometryGetSkin(atomic->geometry)) {
        RpHAnimHierarchy* h = RpSkinAtomicGetHAnimHierarchy(atomic);
        if (h) {
            RtAnimInterpolator* anim = h->currentAnim;
            if (anim->pCurrentAnim)
                RtAnimAnimationDestroy((RtAnimAnimation *)anim->pCurrentAnim);
            anim->pCurrentAnim = 0;
        }
    }
    return atomic;
}

float gLightMult = 1.0f; // 0x94c614
extern CVector gTimeCycVec;                                      // 0xc0f74c
float Func_578d80();                                             // 0x578d80
float Func_578da0();                                             // 0x578da0
float Func_578dc0();                                             // 0x578dc0
float Func_578de0();                                             // 0x578de0
float Func_578df0();                                             // 0x578df0
float Func_578e00();                                             // 0x578e00
// the ambient light colours from the time cycle (white while lightning flashes) and the directional
// light's colour and orientation
// 0x762380
void SetLightsFromTimeCycle(void*) { // the argument is not read (the caller passes the world)
    if (gAmbientLight) {
        float f;
        f = Func_578d80();
        gAmbientCol[0] = f * gLightMult;
        f = Func_578da0();
        gAmbientCol[1] = f * gLightMult;
        f = Func_578dc0();
        gAmbientCol[2] = f * gLightMult;
        f = Func_578de0();
        gAmbientCol2[0] = f * gLightMult;
        f = Func_578df0();
        gAmbientCol2[1] = f * gLightMult;
        f = Func_578e00();
        gAmbientCol2[2] = f * gLightMult;
        if (gLightningFlash) {
            gAmbientCol[2] = gAmbientCol[1] = gAmbientCol[0] = 1.0f;
            gAmbientCol2[2] = gAmbientCol2[1] = gAmbientCol2[0] = 1.0f;
        }
        RpLightSetColor(gAmbientLight, (const RwRGBAReal *)gAmbientCol);
    }
    if (gDirLight) {
        float c = (float)(gCurColours_c0f6a0.m_fIllumination * 255.0 * 0.00390625);
        c = c * gLightMult;
        gDirCol_d13c0c[0] = c;
        gDirCol_d13c0c[1] = c;
        gDirCol_d13c0c[2] = c;
        RpLightSetColor(gDirLight, (const RwRGBAReal *)gDirCol_d13c0c);
        CVector dir = gTimeCycVec;
        CVector z;
        z.x = 0.0f;
        z.y = 0.0f;
        z.z = 1.0f;
        CVector t;
        CVector right = (t = CrossProduct(z, dir));
        right.Normalise();
        CVector up = (t = CrossProduct(right, dir));
        struct {
            CVector right;
            int flags;
            CVector up;
            int pad1;
            CVector at;
            int pad2;
            CVector pos;
            int pad3;
        } m;
        m.at.x = -dir.x;
        m.at.y = -dir.y;
        m.at.z = -dir.z;
        m.right = up;
        m.up = right;
        RwFrameTransform(gDirLight->object.parent, (const RwMatrix *)(&m), (RwOpCombineType)0);
    }
}

// Drafts (behavioural, not matching): the original takes its operands in ebx/edi/esi.
// Array object: IntArrayDraft.h

// 0x761fd0
void Func_761fd0(void* clump) {
    if (gBuilt_d13bb0 != 0)
        return;
    gBuilt_d13bb0 = 1;
    RpAtomic* first = nullptr;
    RpClumpForAllAtomics((RpClump *)clump, GetFirstAtomicCB_761680, &first);
    RpSkin* skin = RpSkinGeometryGetSkin(first->geometry);
    RpHAnimHierarchy* hier = nullptr;
    RpClumpForAllAtomics((RpClump *)clump, GetSkinHierarchyCB_761870, &hier);
    gRec_d137b0[0].index = -1;
    gRec_d137b0[0].pos.x = 0.0f;
    gRec_d137b0[0].pos.y = 0.0f;
    gRec_d137b0[0].pos.z = 0.0f;
    int parent = 0;
    int nBones = RpSkinGetNumBones(skin);
    int stack[32];
    int* sp = stack;
    int idx = 1;
    if (1 < nBones) {
        do {
            unsigned tmp[16], inv[16], pt[16];
            memcpy(tmp, RpSkinGetSkinToBoneMatrices(skin) + idx, 64);
            RwMatrixInvert((RwMatrix *)((float*)inv), (const RwMatrix *)((const float*)tmp)); // result unused by the original too
            memcpy(pt, RpSkinGetSkinToBoneMatrices(skin) + parent, 64);
            float origin[4] = {0, 0, 0, 0};
            RwV3dTransformPoints(&gRec_d137b0[idx].pos, (CVector*)origin, 1, (const RwMatrix *)pt);
            gRec_d137b0[idx].index = parent;
            unsigned flags = hier->pNodeInfo[idx].flags;
            if (flags & 2) {
                *++sp = parent;
            }
            if ((flags & 1) == 0) {
                parent = idx;
            } else {
                parent = *sp;
                sp--;
            }
            idx++;
        } while (idx < nBones);
    }
}
