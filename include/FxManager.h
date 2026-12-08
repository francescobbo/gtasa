#pragma once
// The particle effects front end at 0xb125e0 (shared declaration; the methods are defined in src/unit_49f47b.cpp).
// Name CFx from gta-reversed Fx_c (its AddBulletImpact / g_fx front end; by role, the layout is ours).
#include "Vector.h"
#include "Fx.h"
#include "List_4b0300.h"

class CVehicle;
class CIm3DVertex;

class CPlaceable;
// the particle effects front end at 0xb125e0: 17 named particle systems (prt_*), entity effects
class CFx {
public:
    CFx* Func_4a4bc0();                       // 0x4a4bc0 the out-of-line ctor: only m_entityFx has one (src/unit_49f47b.cpp)
    void Func_4a4be0(RwCamera_fx* camera, float dt); // 0x4a4be0 gFxManager.Update
    void Func_4a4c00(RwCamera_fx* camera, bool a1);
    void Func_4a4fe0(int quality); // 0x4a4fe0 sets field_54
    int GetFxQuality();            // 0x4a4ff0 (the getter of field_54)
    int Func_4a0930(int i);        // 0x4a0930 [this+0x5c] + i * 0x20 + 0xb4: dead (no caller, no vtable), the class is a guess
    void Func_4a4c10();
    void Func_4a4df0();
    bool Func_4a5030();
    void Func_4a5080();
    void Func_4a4ef0(RwMatrix* outMatrix, CVector* pos, CVector* dir);                            // 0x4a4ef0
    void Func_4a5de0(CVector* pos, unsigned char* rgba, float size, int n);                       // 0x4a5de0
    void Func_4a6020(CVector* pos, unsigned* color, float size, int n);                           // 0x4a6020
    void AddWater(CVehicle* vehicle, CVector point, int force, bool submerged, float brightness); // 0x4a6200
    void Func_4a6600(CVehicle* vehicle, CVector point, int slow, float brightness);               // 0x4a6600
    void Func_4a68a0(CVehicle* vehicle, CVector point, int slow, float brightness);               // 0x4a68a0
    void Func_4a6b30(CVehicle* vehicle, CVector point, bool slow, float brightness);              // 0x4a6b30
    void Func_4a6dd0(CVehicle* vehicle, CVector point, bool slow, float brightness);              // 0x4a6dd0
    void Func_4a71a0(CVehicle* vehicle, CVector point, bool slow, float brightness);              // 0x4a71a0
    void Func_4a7570(CVector* pos);                                                               // 0x4a7570
    void Func_4a7600(CPlaceable* param_1, CVector* param_2, CVector* param_3, char param_4);              // 0x4a7600
    void Func_4a7890(CVector* pos);                                                               // 0x4a7890 (water_splash_big)
    void Func_4a7920(CVector* pos);                                                               // 0x4a7920 (water_splash)
    void Func_4a79b0(CVector* pos);                                                               // 0x4a79b0 (water_splsh_sml)
    void AddTankFire(CVector* pos, CVector* dir);                                                    // 0x4a77c0 (AddTankFire)
    void AddSparks(CVector* position, CVector* direction, float speed, int count, CVector movement, int type, float spread,
                   float life);                                                     // 0x4a5630
    void AddBlood(CVector* pos, CVector* dir, int n, float light);                   // 0x4a50a0 (defined in unit_49f47b.cpp as another view's method)
    void AddTyreBurst(CVector* pos, CVector* normal);                                     // 0x4a58b0
    void AddBulletImpact(CVector* pos, CVector* normal, int surface, int n, float light); // 0x4a59c0
    void Func_4a5cc0(CVector* pos, CVector* vel, int arg3);                               // 0x4a5cc0
    void Func_4a53f0(CVector* pos, CVector* dir, int count, float speed);                 // 0x4a53f0 (prt_blood burst)
    void Func_4a7a70(CEntity* entity, const char* name, CVector* offset, RwMatrix_fx* rwMatrix);
    void Func_4a7b10(CEntity* entity);
    void Func_4a7b60(); // 0x4a7b60
    void Func_4a7bb0();
    CFxSystem* prt_blood;            // +0x0
    CFxSystem* prt_boatsplash;       // +0x4
    CFxSystem* prt_bubble;           // +0x8
    CFxSystem* prt_cardebris;        // +0xc
    CFxSystem* prt_collisionsmoke;   // +0x10
    CFxSystem* prt_gunshell;         // +0x14
    CFxSystem* prt_sand;             // +0x18
    CFxSystem* prt_sand2;            // +0x1c
    CFxSystem* prt_smoke_huge;       // +0x20
    CFxSystem* prt_smokeII_3_expand; // +0x24
    CFxSystem* prt_spark;            // +0x28
    CFxSystem* prt_spark_2;          // +0x2c
    CFxSystem* prt_splash;           // +0x30
    CFxSystem* prt_wake;             // +0x34
    CFxSystem* prt_watersplash;      // +0x38
    CFxSystem* prt_wheeldirt;        // +0x3c
    CFxSystem* prt_glass;            // +0x40
    CList m_entityFx;         // +0x44 FxEntitySystem (FxEntitySystem.h)
    int field_50;                    // +0x50
    int field_54;                    // +0x54 FxQuality (setter 0x4a4fe0, getter 0x4a4ff0; gta-reversed Fx_c::m_FxQuality)
    // the im3d triangle batch of FxRenderBegin/FxRenderAddTri/FxRenderEnd (0x4a7cb0-0x4a7ec0, free functions that
    // address these as absolute globals; the region runs up to gFxManager at 0xb12650)
    int m_numVerts;        // +0x58 0xb12638 vertices in the batch (flushed at 0x7fd)
    int m_numTris;         // +0x5c 0xb1263c triangles in the batch (flushed at 0xfff)
    int m_im3dFlags;       // +0x60 0xb12640 RwIm3DTransform flags
    void* m_raster;        // +0x64 0xb12644 the raster of the batch (0: no uvs)
    int m_ltm;             // +0x68 0xb12648 RwIm3DTransform matrix (every caller of FxRenderBegin passes 0)
    CIm3DVertex* m_nextVert; // +0x6c 0xb1264c the next vertex of gTempVerts
};
typedef char CFx_size_check[sizeof(CFx) == 0x70 || sizeof(void*) != 4 ? 1 : -1];

extern CFx gFx; // 0xb125e0 (defined in unit_49f47b.cpp)
