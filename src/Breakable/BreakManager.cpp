// Boundary: unproven: objmap medium confidence (0x5b3860-0x5b58f0 is one run: CBreakObject and CBreakManager). The acos wrapper at 0x5b3840 sits in objmap's CBugstarNetwork block (0x5b3620-0x5b3860); kept here by address adjacency.
#include "FileRecords32.h"
#include "RwD3D9Raster.h"
#include "Vector.h"
#include "Maths.h"
#include <math.h>
#include <new>
#include "BreakManager.h"
#include "BreakPiece.h"
#include "BreakGeometry.h"
#include "rw_min.h"
#ifdef GTA_PORT
#include "Timer.h"
#endif
#include "ColModel.h"
#include "Object.h"
#include "ObjectInfo.h"
#include "RwGlobals.h"
#include "Fx.h"
#include "BaseModelInfo.h"
#include "FxManager.h"
#include "DataGlobalsC.h"
#include "rw_api.h"
#include "RpAtomic.h"
#include "World.h"
#include "PostEffects.h"
#include "CFx.h"
int gPlugin_c41300; // 0xc41300
// 0x5b3832-0x5b58f0: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.

// ---- merged from the exe bring-up (build/exe/pending) ----

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies).
float gGameAccelerationConst_BreakManager1 = 0.0004f; // 0x9434e4
// 0x89b550 target: ??__EgGameAccelerationConstX10_BreakManager1@@YAXXZ
float gGameAccelerationConstX10_BreakManager1 = gGameAccelerationConst_BreakManager1 * 10.0; // 0xc412f4
float gGameAccelerationConst_BreakManager2 = 0.0004f; // 0x94356c
// 0x89b5a0 target: ??__EgGameAccelerationConstX10_BreakManager2@@YAXXZ
float gGameAccelerationConstX10_BreakManager2 = gGameAccelerationConst_BreakManager2 * 10.0; // 0xc41b08
// 0x89b570 target: ??__EgBreakMan@@YAXXZ
// 0x89d990 target: ??__FgBreakMan@@YAXXZ
CBreakManager gBreakMan; // 0xc41308
float gBranchDraft_943538 = 0.05f; // 0x943538
float gBranchDraft_94353c = 0.85f; // 0x94353c
// Draft: builds the per-group vertex buffers (0x48-byte records: pos, pos, pos,
// uv pairs, lit colour bytes) from the source mesh; group records are 0x74 bytes.
float gFlt_943528 = 32.0f; // 0x943528
float gFlt_94352c = 32.0f; // 0x94352c
float gFlt_943530 = 32.0f; // 0x943530
const float gBranchDraft_943534 = 0.8f; // 0x943534
// 0x5b3840
float Func_5b3840(float a0) { return acos(a0); }

// 0x5b3860
void* Func_5b3860(void* obj, int, int) {
    if (gPlugin_c41300 > 0)
        *RWPLUGINOFFSET(CBreakGeometry*, obj, gPlugin_c41300) = NULL;
    return obj;
}

// plugin destructor: the breakable data's textures, then its block
// 0x5b3880
void* DestroyBreakGeometryCB(void* obj, int, int) {
    CBreakGeometry* b = *RWPLUGINOFFSET(CBreakGeometry*, obj, gPlugin_c41300);
    if (gPlugin_c41300 > 0 && b) {
        for (int i = 0; i < b->m_nNumMaterials; i++) {
            if (b->m_pTextures[i])
                RwTextureDestroy((RwTexture*)b->m_pTextures[i]);
        }
        operator delete(b);
    }
    return obj;
}

// breakable plugin stream read: a flag dword, then (if set) a 0x34-byte header and its arrays in one
// block: positions (0xc), uvs (8), colours (4) per vertex, triangles (6) and material ids (2) per
// face, per material texture / mask names (0x20 each) and colours (0xc), then the texture pointers
// 0x5b39c0
RwStream* BreakableRead(RwStream* s, RwInt32, void* obj, RwInt32, RwInt32) {
    CBreakGeometry** slot = RWPLUGINOFFSET(CBreakGeometry*, obj, gPlugin_c41300);
#ifdef GTA_PORT
    // the stream holds 32-bit records (FileRecords32.h): a 4-byte present flag and the 0x34-byte header
    uint32_t present;
    RwStreamRead(s, &present, 4); // file32: PluginPresent_File32
    *slot = (CBreakGeometry*)(uintptr_t)present;
    if (!*slot)
        return s;
    CBreakGeometry_File32 h32;
    RwStreamRead(s, &h32, 0x34); // file32: CBreakGeometry_File32
    CBreakGeometry hdr = {};
    hdr.field_0 = h32.field_0;
    hdr.m_nNumVertices = h32.m_nNumVertices;
    hdr.field_6 = h32.field_6;
    hdr.m_nNumFaces = h32.m_nNumFaces;
    hdr.field_16 = h32.field_16;
    hdr.m_nNumMaterials = h32.m_nNumMaterials;
    hdr.field_22 = h32.field_22;
    unsigned nv = hdr.m_nNumVertices, nf = hdr.m_nNumFaces, nm = hdr.m_nNumMaterials;
    // the texture pointers go at a pointer-aligned offset after the arrays
    int oPtr = (int)((sizeof(CBreakGeometry) + nv * 0x14 + nv * 4 + nf * 6 + nf * 2 + nm * 0x20 + nm * 0x20 + nm * 0xc +
                      sizeof(void*) - 1) & ~(sizeof(void*) - 1));
#else
    RwStreamRead(s, slot, 4); // file32: PluginPresent_File32
    if (!*slot)
        return s;
    CBreakGeometry hdr;
    RwStreamRead(s, &hdr, 0x34); // file32: CBreakGeometry_File32
    unsigned nv = hdr.m_nNumVertices, nf = hdr.m_nNumFaces, nm = hdr.m_nNumMaterials;
    int oPtr = sizeof(CBreakGeometry) + nv * 0x14 + nv * 4 + nf * 6 + nf * 2 + nm * 0x20 + nm * 0x20 + nm * 0xc;
#endif
    char* raw = (char*)operator new(oPtr + nm * sizeof(void*));
    CBreakGeometry* b = (CBreakGeometry*)raw;
    *slot = b;
    *b = hdr;
    char* cur = raw + sizeof(CBreakGeometry); // the arrays follow the header in the one block
    b->m_pVertexPos = (float*)cur;
    RwStreamRead(s, b->m_pVertexPos, nv * 0xc);
    cur += nv * 0xc;
    b->m_pTexCoors = (float*)cur;
    RwStreamRead(s, b->m_pTexCoors, nv * 8);
    cur += nv * 8;
    b->m_pVertColors = (unsigned char*)cur;
    RwStreamRead(s, b->m_pVertColors, nv * 4);
    cur += nv * 4;
    b->m_pFaces = (unsigned short*)cur;
    RwStreamRead(s, b->m_pFaces, nf * 6);
    cur += nf * 6;
    b->m_pFaceMaterials = (unsigned short*)cur;
    RwStreamRead(s, b->m_pFaceMaterials, nf * 2);
    cur += nf * 2;
    b->m_pTextureNames = cur;
    RwStreamRead(s, b->m_pTextureNames, nm * 0x20);
    cur += nm * 0x20;
    b->m_pMaskNames = cur;
    RwStreamRead(s, b->m_pMaskNames, nm * 0x20);
    cur += nm * 0x20;
    b->m_pMaterialColors = (float*)cur;
    RwStreamRead(s, b->m_pMaterialColors, nm * 0xc);
    cur += nm * 0xc;
#ifdef GTA_PORT
    b->m_pTextures = (void**)(raw + oPtr);
#else
    b->m_pTextures = (void**)cur;
#endif
    for (int i = 0; i < b->m_nNumMaterials; i++) {
        char* mask = b->m_pMaskNames + i * 0x20;
        void* t = RwTextureRead(b->m_pTextureNames + i * 0x20, *mask ? mask : 0);
        b->m_pTextures[i] = t ? t : 0;
    }
    return s;
}

// the plugin's stream size callback: a constant 0x34
// 0x5b3bd0
RwInt32 Func_5b3bd0(const void* object, RwInt32 offsetInObject, RwInt32 sizeInObject) { return 0x34; }

// Plugin 0x253f2fd (4 bytes) with stream callbacks.
// 0x5b3be0
int Func_5b3be0() {
    gPlugin_c41300 = RpGeometryRegisterPlugin(sizeof(CBreakGeometry*), 0x253f2fd, Func_5b3860, DestroyBreakGeometryCB, 0);
    if (gPlugin_c41300 != -1 && RpGeometryRegisterPluginStream(0x253f2fd, BreakableRead, Func_5b38e0, Func_5b3bd0) < 0)
        gPlugin_c41300 = -1;
    return gPlugin_c41300 != -1;
}

// Draft: steps each live group by dt (the float the decomp types as float*, see
// note below), then either rotates it or runs the RW normal update; groups with
// no life left return to the shared pass (0x5b4850).
// Ghidra typed param_2 as float*, but the code reads it as the float step.
// 0x5b4cc0
void CBreakObject::Func_5b4cc0(float dt) { // thiscall (ecx = the group), ret 4; dead (no caller)
    CBreakObject* param_1 = this;
    int count = param_1->numPieces;
    int idx = 0;
    bool allDead = true;
    float* pfVar9 = 0; // draft: Ghidra's carried register (the step's bits); only read when the axis byte is not 0..2
    if (count > 0) {
        do {
            float* pfVar10 = pfVar9;
            CBreakPiece* grp = &param_1->pieces[idx];
            if (grp->stopped == 0) {
                grp->speed.z -= dt * 0.00800000037997961;
                grp->pos.x += grp->speed.x * dt;
                grp->pos.y += grp->speed.y * dt;
                grp->pos.z += grp->speed.z * dt;
                if (param_1->frames < 5) {
                    float angle = dt * grp->spin;
                    RwMatrixRotate((RwMatrix *)grp, &grp->spinAxis, angle, (RwOpCombineType)1);
                } else {
                    unsigned char cVar3 = (unsigned char)grp->axisSel;
                    float* pfVar7 = &grp->right.x;
                    pfVar10 = pfVar7;
                    if (cVar3 != 0) {
                        if (cVar3 == 1) {
                            pfVar10 = &grp->up.x;
                        } else {
                            pfVar10 = pfVar9;
                            if (cVar3 == 2) pfVar10 = &grp->at.x;
                        }
                    }
                    float v20 = param_1->normal.x;
                    float v1c = param_1->normal.y;
                    float v18 = param_1->normal.z;
                    float localC = acos(((pfVar10[0] * v20 + pfVar10[1] * v1c) + v18 * pfVar10[2])); // 0x854db0 = __CIacos
                    if (0.01f < fabsf(localC)) {
                        float cross[3];
                        cross[0] = v18 * pfVar10[1] - v1c * pfVar10[2];
                        cross[1] = v20 * pfVar10[2] - pfVar10[0] * v18;
                        cross[2] = pfVar10[0] * v1c - v20 * pfVar10[1];
                        RwV3dNormalize((CVector*)cross, (const CVector*)cross);
                        CVector savedPos = grp->pos; // the rotation leaves the position as it was
                        float angle = ((localC * (float)180.0) / (float)3.1415927410125732) * (float)0.05000000074505806 * dt;
                        RwMatrixRotate((RwMatrix *)grp, (const CVector*)cross, angle, (RwOpCombineType)2);
                        grp->pos = savedPos;
                    }
                }
                if (grp->pos.z - grp->height < param_1->groundZ) {
                    ((CBreakObject*)(intptr_t)param_1)->Func_5b48c0(grp, dt, &param_1->normal, param_1->groundZ);
                }
            }
            int* piVar2 = &grp->life;
            *piVar2 -= 1;
            if (*piVar2 < 1) {
                *piVar2 = 0;
            } else {
                allDead = false;
            }
            idx++;
            pfVar9 = pfVar10;
        } while (idx < count);
    }
    if (allDead) ((CBreakObject*)(intptr_t)param_1)->ReleaseBreakPieces();
    param_1->frames += 1;
}

// Called by CGame::InitialiseCoreDataAfterRW.
// 0x5b5110
bool CBreakManager::Init() { return true; }

// Empty; first call of CGame::Shutdown.
// 0x5b5120
void CBreakManager::Exit() {}

// 0x5b3c50
CBreakObject::CBreakObject() {
    brightAlpha = 0;
    active = 0;
    pieces = 0;
}

// the piece is below the group's ground level: hand it to the bounce (0x5b48c0) with the group's normal
// 0x5b4c80
void CBreakObject::Func_5b4c80(CBreakPiece* p0, float a1) {
    if (p0->pos.z - p0->height < groundZ) {
        Func_5b48c0(p0, a1, &normal, groundZ);
    }
}
// moves the pieces of every active group: gravity, spin while young, then turning towards the group's
// normal and the ground check; a group whose pieces are all spent is finished (0x5b4850)
// 0x5b5130
void CBreakManager::Update(float t) {
    CVector* ax; // sic: kept from the last piece when axisSel is not 0..2
    for (int g = 0; g < 64; g++) {
        CBreakObject* grp = &groups[g];
        if (!grp->active)
            continue;
        bool done = true;
        for (int i = 0; i < grp->numPieces; i++) {
            CBreakPiece* p = &grp->pieces[i];
            if (!p->stopped) {
                p->speed.z -= t * 0.00800000037997961;
                grp->pieces[i].pos.x += grp->pieces[i].speed.x * t;
                grp->pieces[i].pos.y += grp->pieces[i].speed.y * t;
                grp->pieces[i].pos.z += grp->pieces[i].speed.z * t;
                p = &grp->pieces[i];
                if (grp->frames < 5) {
                    RwMatrixRotate((RwMatrix *)p, &p->spinAxis, t * p->spin, (RwOpCombineType)1);
                } else {
                    if (p->axisSel == 0)
                        ax = &p->right;
                    else if (p->axisSel == 1)
                        ax = &p->up;
                    else if (p->axisSel == 2)
                        ax = &p->at;
                    CVector n = grp->normal;
                    float a = acosf(ax->y * n.y + n.x * ax->x + ax->z * n.z);
                    if (fabsf(a) > 0.01f) {
                        CVector c;
                        c.x = ax->y * n.z - ax->z * n.y;
                        c.y = ax->z * n.x - ax->x * n.z;
                        c.z = ax->x * n.y - n.x * ax->y;
                        RwV3dNormalize(&c, &c);
                        CVector keep = p->pos;
                        RwMatrixRotate((RwMatrix *)p, &c, (float)(a * 180.0 / PI * 0.05000000074505806 * t), (RwOpCombineType)2);
                        p->pos = keep;
                    }
                }
                p = &grp->pieces[i];
                if (p->pos.z - p->height < grp->groundZ)
                    grp->Func_5b48c0(p, t, &grp->normal, grp->groundZ);
            }
#ifdef GTA_PORT
            // Port: a piece's life (and its fade, alpha = life * 2) counted frames: debris vanished 5.5x sooner at
            // 165 fps (docs/fps W3). It counts 30 fps ticks (one per frame at 30 fps).
            if ((grp->pieces[i].life -= PortTicks30()) > 0)
#else
            if (--grp->pieces[i].life > 0)
#endif
                done = false;
            else
                grp->pieces[i].life = 0;
        }
        if (done)
            grp->ReleaseBreakPieces();
#ifdef GTA_PORT
        // Port: the spin phase (frames < 5) counts 30 fps ticks as well (docs/fps W3); the spin itself is scaled by t.
        grp->frames += PortTicks30();
#else
        grp->frames++;
#endif
    }
}

// draws the pieces of the active groups of this pass, one texture switch per change
// 0x5b53b0
void CBreakManager::Render(char pass) {
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xc, (void*)1);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(10, (void*)5);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xb, (void*)6);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0xe, (void*)1);
    for (int g = 0; g < 64; g++) {
        CBreakObject* grp = &groups[g];
        if (!grp->active || pass != grp->pass || grp->numPieces <= 0)
            continue;
        void* cur = 0;
        for (int i = 0; i < grp->numPieces; i++) {
            void* tex = grp->pieces[i].material ? grp->pieces[i].material->raster : 0;
            if (cur != tex) {
                FxRenderEnd();
                cur = tex;
                FxRenderBegin(tex, 0, 1);
            }
            if (!tex && !cur) {
                FxRenderEnd();
                cur = tex;
                FxRenderBegin(0, 0, 1);
            }
            CBreakPiece* p = &grp->pieces[i];
            for (int k = 0; k < p->numTris; k++) {
                CVector v[3];
                RwV3dTransformPoints(v, (const RwV3d *)(grp->pieces[i].tris + k), 3, (const RwMatrix *)p);
                int a = grp->brightAlpha ? grp->pieces[i].life * 4 : grp->pieces[i].life;
                a *= 2;
                if (a > 0xff)
                    a = 0xff;
                CBreakTriangle* tr = grp->pieces[i].tris + k;
                float* uv = tr->uv;
                FxRenderAddTri(v[0].x, v[0].y, v[0].z, v[1].x, v[1].y, v[1].z, v[2].x, v[2].y, v[2].z,
                               uv[0], uv[1], uv[2], uv[3], uv[4], uv[5],
                               tr->rgba[0][0], tr->rgba[0][1], tr->rgba[0][2], (unsigned char)a,
                               tr->rgba[1][0], tr->rgba[1][1], tr->rgba[1][2], (unsigned char)a,
                               tr->rgba[2][0], tr->rgba[2][1], tr->rgba[2][2], (unsigned char)a);
            }
        }
        FxRenderEnd();
    }
}

// 0x5b3c60
CBreakObject::~CBreakObject() {}

// Draft: bounding box of the vertex records, recentred on their middle, then
// the axis of the shortest extent goes to self+0x58 (0,1,2) with its size at +0x5c.
// 0x5b3c70
void CBreakObject::Func_5b3c70(CBreakPiece* self) {
    float minX = 9999999.0f, minY = 9999999.0f, minZ = 9999999.0f;
    float maxX = -9999999.0f, maxY = -9999999.0f, maxZ = -9999999.0f;
    float half = (float)0.5;
    unsigned count = self->numTris;
    if (count != 0) {
        CBreakTriangle* rec = self->tris;
        unsigned n = count;
        do {
            CVector* p = rec->pos;
            for (int i = 3; i != 0; i--) {
                if (p->x < minX) minX = p->x;
                if (maxX < p->x) maxX = p->x;
                if (p->y < minY) minY = p->y;
                if (maxY < p->y) maxY = p->y;
                if (p->z < minZ) minZ = p->z;
                if (maxZ < p->z) maxZ = p->z;
                p++;
            }
            rec++;
        } while (--n != 0);
    }
    float cx = (minX + maxX) * half;
    float cy = (minY + maxY) * half;
    float cz = (minZ + maxZ) * half;
    for (unsigned i = 0; i < count; i++) {
        CBreakTriangle* v = self->tris + i;
        v->pos[0].x -= cx;
        v->pos[0].y -= cy;
        v->pos[0].z -= cz;
        v->pos[1].x -= cx;
        v->pos[1].y -= cy;
        v->pos[1].z -= cz;
        v->pos[2].x -= cx;
        v->pos[2].y -= cy;
        v->pos[2].z -= cz;
    }
    minX -= cx;
    minY -= cy;
    minZ -= cz;
    maxX -= cx;
    maxY -= cy;
    maxZ -= cz;
    float center[3] = {cx, cy, cz};
    float moved[3];
    RwV3dTransformVector((RwV3d *)moved, (const RwV3d *)center, (const RwMatrix *)self);
    self->pos.x += moved[0];
    self->pos.y += moved[1];
    self->pos.z += moved[2];
    maxX -= minX;
    maxY -= minY;
    maxZ -= minZ;
    if (maxX <= maxY && maxX <= maxZ) {
        self->axisSel = 0;
        self->height = maxX * half;
        return;
    }
    if (maxY <= maxX && maxY <= maxZ) {
        self->axisSel = 1;
        self->height = maxY * half;
        return;
    }
    if (maxZ <= maxY && maxZ <= maxX) {
        self->axisSel = 2;
        self->height = maxZ * half;
    }
}


// 0x5b38e0
RwStream* Func_5b38e0(RwStream* param_1, RwInt32 param_2, const void* param_3, RwInt32, RwInt32) {
    CBreakGeometry* iVar1; // the plugin data at gPlugin_c41300 (BreakGeometry.h)
    CBreakGeometry** piVar2;

    piVar2 = RWPLUGINOFFSET(CBreakGeometry*, param_3, gPlugin_c41300);
    RwStreamWrite(param_1, piVar2, 4); // file32: PluginPresent_File32
    iVar1 = *piVar2;
    if (iVar1 != 0) {
        RwStreamWrite(param_1, iVar1, 0x34); // file32: CBreakGeometry_File32
        RwStreamWrite(param_1, iVar1->m_pVertexPos, (unsigned int)iVar1->m_nNumVertices * 0xc);
        RwStreamWrite(param_1, iVar1->m_pTexCoors, (unsigned int)iVar1->m_nNumVertices * 8);
        RwStreamWrite(param_1, iVar1->m_pVertColors, (unsigned int)iVar1->m_nNumVertices * 4);
        RwStreamWrite(param_1, iVar1->m_pFaces, (unsigned int)iVar1->m_nNumFaces * 6);
        RwStreamWrite(param_1, iVar1->m_pFaceMaterials, (unsigned int)iVar1->m_nNumFaces * 2);
        RwStreamWrite(param_1, iVar1->m_pTextureNames, (unsigned int)iVar1->m_nNumMaterials << 5);
        RwStreamWrite(param_1, iVar1->m_pMaskNames, (unsigned int)iVar1->m_nNumMaterials << 5);
        RwStreamWrite(param_1, iVar1->m_pMaterialColors, (unsigned int)iVar1->m_nNumMaterials * 0xc);
    }
    return param_1;
}

// Field offsets follow the original object layout.
// 0x5b3f40
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CBreakObject::Func_5b3f40(RwMatrix* param_2, CVector* param_3, float param_4) {
    float* pfVar1;
    float fVar2;
    float fVar3;
    int iVar4;
    int local_10;
    CBreakPiece* piece;

    local_10 = 0;
    if (0 < this->numPieces) {
        do {
            piece = &this->pieces[local_10];
            *(RwMatrix*)piece = *param_2;
            this->Func_5b3c70(piece);
            if (param_3 == 0) {
                fVar2 = -param_4;
                iVar4 = rand();
                fVar3 = param_4 - fVar2;
                piece->speed.x = fVar3 * ((float)iVar4 / (float)32767.0) + fVar2;
                iVar4 = rand();
                piece->speed.y = ((float)iVar4 / (float)32767.0) * fVar3 + fVar2;
                iVar4 = rand();
                piece->speed.z = ((float)iVar4 / (float)32767.0) * fVar3 + fVar2;
            } else {
                piece->speed = *param_3;
                if (param_4 != 0.0) {
                    fVar2 = -param_4;
                    iVar4 = rand();
                    pfVar1 = &piece->speed.x;
                    fVar3 = param_4 - fVar2;
                    *pfVar1 = fVar3 * ((float)iVar4 / (float)32767.0) + fVar2 + *pfVar1;
                    iVar4 = rand();
                    pfVar1 = &piece->speed.y;
                    *pfVar1 = ((float)iVar4 / (float)32767.0) * fVar3 + fVar2 + *pfVar1;
                    iVar4 = rand();
                    pfVar1 = &piece->speed.z;
                    *pfVar1 = ((float)iVar4 / (float)32767.0) * fVar3 + fVar2 + *pfVar1;
                }
            }
            iVar4 = rand();
            piece->spin = (float)3.0 + ((float)iVar4 / (float)32767.0) * (float)3.0;
            iVar4 = rand();
            piece->spinAxis.x = ((float)iVar4 / (float)32767.0 + (float)iVar4 / (float)32767.0) -
                (float)1.0;
            iVar4 = rand();
            piece->spinAxis.y = ((float)iVar4 / (float)32767.0 + (float)iVar4 / (float)32767.0) -
                (float)1.0;
            iVar4 = rand();
            piece->spinAxis.z = ((float)iVar4 / (float)32767.0 + (float)iVar4 / (float)32767.0) -
                (float)1.0;
            RwV3dNormalize(&piece->spinAxis, &piece->spinAxis);
            piece->stopped = 0;
            local_10 = local_10 + 1;
        } while (local_10 < this->numPieces);
    }
    return;
}

static unsigned char Func_5b41e0_byte(float v, float max) {
    if (max < v) v = max;
    return (unsigned char)(int)(v + 0.5f); // colours are >= 0 here, so this is round-half-up
}
// 0x5b41e0
void CBreakObject::Func_5b41e0_t(CBreakGeometry* src, int arg3) {
    int param_3 = arg3;
    CBreakObject* self = this;
    if (param_3 == 1)
        self->numPieces = src->m_nNumFaces;
    else
        self->numPieces = src->m_nNumMaterials;
    unsigned long long bytes = (unsigned long long)(unsigned)self->numPieces * sizeof(CBreakPiece);
    self->pieces = (CBreakPiece*)operator new((bytes >> 32) ? 0xffffffffu : (unsigned)bytes);
    CBreakPiece* base = self->pieces;
    int groups = self->numPieces;
    unsigned short* table = src->m_pFaceMaterials;
    for (int g = 0; g < groups; g++) {
        CBreakPiece* grp = base + g;
        grp->numTris = 0;
        unsigned uVar13 = 0;
        grp->material = 0;
        if (param_3 == 1) {
            uVar13 = 1;
        } else {
            unsigned cnt = src->m_nNumFaces;
            for (unsigned k = 0; k < cnt; k++)
                if (table[k] == (unsigned)g) uVar13++;
        }
        unsigned long long vb = (unsigned long long)uVar13 * sizeof(CBreakTriangle);
        grp->tris = (CBreakTriangle*)operator new((vb >> 32) ? 0xffffffffu : (unsigned)vb);
        float t = (float)((rand() & 0xffff) * 0.000030517578125); // rand() / 32768
        int r = (int)(t * -32.0);
        grp->life = 0x100 - r;
    }

    unsigned faces = src->m_nNumFaces;
    if (faces != 0) {
        const float* uv = src->m_pTexCoors;
        const float* pos = src->m_pVertexPos;
        const unsigned char* col = src->m_pVertColors;
        const float* nrm = src->m_pMaterialColors;
        void** mat24 = src->m_pTextures;
        for (unsigned face = 0; face < faces; face++) {
            const unsigned short* tri = src->m_pFaces + face * 3;
            unsigned slot = (param_3 == 1) ? face : table[face];
            CBreakPiece* grp = base + slot;
            unsigned mat = table[face];
            unsigned a = tri[0], b = tri[1], c = tri[2];
            CBreakTriangle* rec = grp->tris + (unsigned)grp->numTris;

            const float* pa = pos + a * 3;
            const float* pb = pos + b * 3;
            const float* pc = pos + c * 3;
            rec->pos[0].x = pa[0];
            rec->pos[0].y = pa[1];
            rec->pos[0].z = pa[2];
            rec->pos[1].x = pb[0];
            rec->pos[1].y = pb[1];
            rec->pos[1].z = pb[2];
            rec->pos[2].x = pc[0];
            rec->pos[2].y = pc[1];
            rec->pos[2].z = pc[2];

            grp->material = (RwTexture*)mat24[mat]; // the texture (its refcount at +0x54 is raised below)
            float nx = nrm[mat * 3], ny = nrm[mat * 3 + 1], nz = nrm[mat * 3 + 2];
            if (PickupSpecialCoronaZone() == 0) {
                gFlt_943528 = (float)255.0;
                gFlt_943530 = gAmbientCol[0] * gFlt_943528;
                gFlt_94352c = gAmbientCol[1] * gFlt_943528;
                gFlt_943528 = gAmbientCol[2] * gFlt_943528;
            }
            float fMax = (float)255.0;
            float r0 = gFlt_943530, g0 = gFlt_94352c, b0 = gFlt_943528;
            rec->rgba[0][0] = Func_5b41e0_byte(r0 + nx * col[a * 4], fMax);
            rec->rgba[0][1] = Func_5b41e0_byte(g0 + ny * col[a * 4 + 1], fMax);
            rec->rgba[0][2] = Func_5b41e0_byte(b0 + nz * col[a * 4 + 2], fMax);
            rec->rgba[1][0] = Func_5b41e0_byte(col[b * 4] * nx + r0, fMax);
            rec->rgba[1][1] = Func_5b41e0_byte(col[b * 4 + 1] * ny + g0, fMax);
            rec->rgba[1][2] = Func_5b41e0_byte(col[b * 4 + 2] * nz + b0, fMax);
            rec->rgba[2][0] = Func_5b41e0_byte(r0 + col[c * 4] * nx, fMax);
            rec->rgba[2][1] = Func_5b41e0_byte(col[c * 4 + 1] * ny + g0, fMax);
            rec->rgba[2][2] = Func_5b41e0_byte(b0 + col[c * 4 + 2] * nz, fMax);

            rec->uv[0] = uv[a * 2];
            rec->uv[1] = uv[a * 2 + 1];
            rec->uv[2] = uv[b * 2];
            rec->uv[3] = uv[b * 2 + 1];
            rec->uv[4] = uv[c * 2];
            rec->uv[5] = uv[c * 2 + 1];

            grp->numTris += 1;
        }
    }

    for (int g = 0; g < groups; g++) {
        CBreakPiece* grp = base + g;
        if (grp->material != 0) {
            RwTexture* tex = grp->material;
            tex->refCount += 1; // RwTexture::refCount (+0x54)
        }
    }
}

// 0x5b4850
void CBreakObject::ReleaseBreakPieces() {
    if (pieces) {
        for (int i = 0; i < numPieces; i++) {
            if (pieces[i].material) {
                RwTextureDestroy(pieces[i].material);
                pieces[i].material = 0;
            }
            if (pieces[i].tris)
                ::operator delete((void*)pieces[i].tris);
        }
        ::operator delete((void*)pieces);
    }
    active = 0;
}

// 0x5b48c0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CBreakObject::Func_5b48c0(CBreakPiece* piece, float param_3, CVector* normalArg, float param_5) {
    CBreakPiece* param_2 = piece;
    float fVar1;
    float fVar2;
    int iVar3;
    int iVar4;
    unsigned int uVar5;
    long double fVar6;
    unsigned int uVar7;
    unsigned int uVar8;
    unsigned int uVar9;
    unsigned int uVar10;
    unsigned int uVar11;
    unsigned int uVar12;
    float local_44;
    float local_40;
    float local_3c;
    CVector local_38;
    CVector local_2c;
    CVector rnd; // Ghidra had three floats (local_20, local_1c, local_93f578) and passed the first one's address as a vector
    CVector ref; // likewise local_93f584, local_10, local_c

    ref.x = piece->speed.x; // copied first, the dot product reads the copy
    ref.y = piece->speed.y;
    ref.z = piece->speed.z;
    fVar1 = (ref.x * normalArg->x + ref.y * normalArg->y + ref.z * normalArg->z) * 2.0f * gBranchDraft_94353c;
    ref.x = ref.x - fVar1 * normalArg->x; // ref still holds the copy of speed
    ref.y = ref.y - normalArg->y * fVar1;
    ref.z = ref.z - fVar1 * normalArg->z;
    iVar3 = rand();
    fVar1 = (float)(iVar3 / 32767.0);
    rnd.x = (fVar1 + fVar1) - 1.0;
    iVar3 = rand();
    fVar1 = (float)(iVar3 / 32767.0);
    rnd.y = (fVar1 + fVar1) - 1.0;
    iVar3 = rand();
    fVar1 = (float)(iVar3 / 32767.0);
    rnd.z = (fVar1 + fVar1) - 1.0;
    RwV3dNormalize((RwV3d *)(&rnd), (const RwV3d *)(&rnd));
    rnd.x = rnd.x * (gBranchDraft_943538 * param_3);
    rnd.y = rnd.y * (gBranchDraft_943538 * param_3);
    rnd.z = (gBranchDraft_943538 * param_3) * rnd.z;
    fVar6 = (long double)RwV3dLength((const RwV3d *)(&ref));
    fVar1 = (float)fVar6;
    ref.x = rnd.x + ref.x;
    ref.y = rnd.y + ref.y;
    ref.z = rnd.z + ref.z;
    RwV3dNormalize((RwV3d *)(&ref), (const RwV3d *)(&ref));
    ref.x = fVar1 * ref.x;
    ref.y = fVar1 * ref.y;
    ref.z = fVar1 * ref.z;
    piece->speed.x = gBranchDraft_943534 * ref.x;
    piece->speed.y = ref.y * gBranchDraft_943534;
    piece->speed.z = gBranchDraft_943534 * ref.z;
    piece->pos.z = piece->height + param_5;
    param_2->spin = 0; // a zero dword (0.0f); the original stores it as an integer (score 26.6 -> 24.8)
    if (fVar1 < (float)0.05000000074505806) {
        piece->stopped = 1;
        if (brightAlpha == '\0') goto LAB_005b4a9c;
        iVar3 = (int)((float)((rand() & 0xffff) * 3.0517578125e-05) * -32.0); // rand() in [0, 2) * -32
        piece->life = 0x20 - iVar3;
    }
    if (brightAlpha != '\0') {
        return;
    }
LAB_005b4a9c:
    CFxPrtMult mult((float)1.0, (float)1.0, (float)1.0, 0.1f, 0.3f, (float)0.0, 0.15f);
    iVar3 = 4;
    do {
        local_2c = piece->pos;
        iVar4 = rand();
        local_2c.x = (float)((float)(iVar4 / 32767.0) - 0.5) + local_2c.x;
        iVar4 = rand();
        local_2c.y = (float)((float)(iVar4 / 32767.0) - 0.5) + local_2c.y;
        iVar4 = rand();
        local_38.x = (float)((float)(iVar4 / 32767.0) * 0.30000001192092896 - 0.15000000596046448);
        iVar4 = rand();
        local_38.y = (float)((float)(iVar4 / 32767.0) * 0.30000001192092896 - 0.15000000596046448);
        local_38.z = 0;
        gFx.prt_smokeII_3_expand->AddParticle(&local_2c, &local_38, (float)0.0, &mult, (-1.0f), 1.2f, 0.6f, false);
        iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
    if (field_2 != '\0') {
        // a spark burst at the piece: count by its speed, straight up, no extra movement
        float speedLen = RwV3dLength((const RwV3d *)(&param_2->speed.x));
        CVector position = CVector(param_2->pos.x, param_2->pos.y, param_2->pos.z);
        // up and movement: the loop's dead scratch vectors, as the original reuses them
        local_2c.x = 0.0f;
        local_2c.y = 0.0f;
        local_2c.z = 1.0f;
        local_38.x = 0.0f;
        local_38.y = 0.0f;
        local_38.z = 0.0f;
        gFx.AddSparks(&position, &local_2c, 2.0f, (int)(speedLen * 100.0), local_38, 1, 0.4f, 1.0f);
    }
    return;
}

// 0x5b4f20
void CBreakObject::Func_5b4f20(char drawPass) {
    if (drawPass != pass || numPieces <= 0)
        return;
    void* curTex = 0;
    for (int i = 0; i < numPieces; i++) {
        CBreakPiece* p = &pieces[i];
        void* tex = p->material ? p->material->raster : 0;
        if (curTex != tex) {
            FxRenderEnd();
            FxRenderBegin(tex, 0, 1);
            curTex = tex;
        }
        if (tex == 0 && curTex == 0) {
            FxRenderEnd();
            FxRenderBegin(0, 0, 1);
            curTex = tex;
        }
        if (p->numTris != 0) {
            int k = brightAlpha ? p->life * 8 : p->life * 2; // alpha per frame of life, x4 when brightAlpha
            unsigned char alpha = (unsigned char)(k > 0xff ? 0xff : k);
            for (int t = 0; t < (int)p->numTris; t++) {
                CBreakTriangle* tri = p->tris + t;
                float tv[9];
                RwV3dTransformPoints((CVector*)tv, (const RwV3d *)tri, 3, (const RwMatrix *)p);
                float* uv = tri->uv;
                FxRenderAddTri(tv[0], tv[1], tv[2], tv[3], tv[4], tv[5], tv[6], tv[7], tv[8],
                               uv[0], uv[1], uv[2], uv[3], uv[4], uv[5],
                               tri->rgba[0][0], tri->rgba[0][1], tri->rgba[0][2], alpha,
                               tri->rgba[1][0], tri->rgba[1][1], tri->rgba[1][2], alpha,
                               tri->rgba[2][0], tri->rgba[2][1], tri->rgba[2][2], alpha);
            }
        }
    }
    FxRenderEnd();
}


// Called by CGame::ShutDownForRestart.
// 0x5b55e0
void CBreakManager::ResetAll() {
    for (int i = 0; i < 64; i++)
        if (groups[i].active)
            groups[i].ReleaseBreakPieces();
}

// 0x5b5660
bool CBreakObject::Func_5b5660(CObject* o, CVector* v, float f, int a) {
    RwObject* rw = o->m_rwObject;
    if (rw == 0 || rw->type != 1)
        return false;
    // rw is an RpAtomic: its geometry (+0x18) holds the plugin's data pointer at the plugin offset (RpAtomic is not declared)
    CBreakGeometry** slot = RWPLUGINOFFSET(CBreakGeometry*, ((RpAtomic*)rw)->geometry, gPlugin_c41300);
    if (*slot == 0)
        return false;
    Func_5b41e0_t(*slot, a);
    RwMatrix* m = RwFrameGetLTM(rw->parent); // RW frame matrix: +0x30 position
    Func_5b3f40(m, v, f);
    brightAlpha = (unsigned char)a;
    active = 1;
    field_2 = (char)o->m_objectData->sparksOnImpact; // the low byte of +0x4c
    pass = (char)((o->m_flags >> 14) & 1);
    frames = 0;

    // ground point the group rests on: from the matrix, or interpolated from the table entry
    CVector vec;
    CBaseModelInfo* ent = gModelInfos[o->m_modelIndex];
    CColModel* st = ent->m_pColModel;
    if ((*slot)->field_0 == 0) {
        vec.x = m->pos.x;
        vec.y = m->pos.y;
        vec.z = (float)(st->m_vecMin.z + 0.25 + m->pos.z);
    } else {
        CVector box[2]; // local copy of the two corners of the box (the callee writes its result over the first)
        box[0].x = st->m_vecMin.x;
        box[0].y = st->m_vecMin.y;
        box[0].z = st->m_vecMin.z;
        box[1].x = st->m_vecMax.x;
        box[1].y = st->m_vecMax.y;
        box[1].z = st->m_vecMax.z;
        float t = (float)0.5;
        vec.x = (box[1].x - box[0].x) * t + box[0].x;
        vec.y = (box[1].y - box[0].y) * t + box[0].y;
        vec.z = (float)(box[0].z + (box[1].z - box[0].z) * t + 0.25);
        CVector* r = MultiplyMatrixWithVector(&box[0], o->m_matrix, &vec);
        vec.x = r->x;
        vec.y = r->y;
        vec.z = r->z;
    }

    CColPoint cp;
    CEntity* hitEnt;
    if (ProcessVerticalLine(&vec, -1000.0f, &cp, &hitEnt, true, false, false, false, false, false, 0)) {
        groundZ = cp.point.z;
        normal.x = cp.normal.x;
        normal.y = cp.normal.y;
        normal.z = cp.normal.z;
        if (fabsf(normal.x) < 0.01f && fabsf(normal.y) < 0.01f && fabsf(normal.z) < 0.01f) {
            normal.x = 0.0f;
            normal.y = 0.0f;
            normal.z = 1.0f;
        }
    } else {
        groundZ = -1000.0f;
        normal.x = 0.0f;
        normal.y = 0.0f;
        normal.z = 1.0f;
    }
    return true;
}

// 0x5b58a0
bool CBreakManager::Add(CObject* o, CVector* v, float f, int a) {
    CBreakObject* g = 0;
    int i = 0;
    unsigned char* p = &groups[0].active;
    do {
        if (*p == 0) {
            g = &groups[i];
            break;
        }
        i++;
        p += sizeof(CBreakObject); // sizeof, not 0x20: the struct grows with its 64-bit pointer
    } while (i < 0x40);
    if (g && g->Func_5b5660(o, v, f, a))
        return true;
    return false;
}
