#pragma once
// The effects (particle) system: the manager at 0xb12650 that loads models\effects.fxp (0x4a5030),
// its system blueprints ("Fx System Blueprint" in 0x4b1200's message, "FX_SYSTEM_DATA:" in the file),
// the systems created from them and the prims (FxPrimBP_c / FxPrim_c / FxEmitterBP_c / FxEmitter_c, RTTI).
// Class names other than the RTTI ones are placeholders (CFx*); fields by offset.
#include <stdio.h>
#include "Vector.h"
#include "List_4b0300.h"

class FxPrim_c;
class FxPrimBP_c;
struct CFxSystem;
struct RwCamera_fx; // RenderWare camera, by offset only
typedef float RwMatrix_fx[16];

class FxInfo_c;
// the info list of a prim blueprint (+0x2c; filled by 0x5d5350)
struct CFxInfoList {
    ~CFxInfoList(); // 0x4ab5e0 (empty)
    int m_num;           // +0x0
    FxInfo_c** m_infos;  // +0x4
    signed char field_8; // +0x8 first 0x2000 info
    signed char field_9; // +0x9 first 0x4000/0x8000 info
};

// a prim blueprint (abstract: every slot of 0x8a4404 is _purecall)
class FxPrimBP_c {
public:
    FxPrimBP_c();                    // 0x4b1330
    virtual ~FxPrimBP_c() = 0;       // 0x4b1360
    virtual bool Load(FILE* f, int version, char* textures) = 0;
    virtual bool LoadTextures(char* textures, int version) = 0;
    virtual FxPrim_c* CreateInstance() = 0;
    virtual void Update(float dt) = 0;
    virtual void Render(RwCamera_fx* cam, int a1, float brightness, bool b) = 0;
    virtual void Vfunc6() = 0;
    bool HasInfo(int type); // 0x4a8db0
    unsigned char m_type;   // +0x4 (0: emitter)
    unsigned char field_5;  // +0x5
    unsigned char field_6;  // +0x6
    unsigned char field_7;  // +0x7
    short* m_matrix;        // +0x8 3x4 in 1/32767, 0 when identity
    void* m_textures[4];    // +0xc RwTexture*
    char pad_1c[4];
    CList_4b0300 m_particles; // +0x20 live particles
    CFxInfoList m_infos;    // +0x2c
    short field_38;         // +0x38
    short field_3a;         // +0x3a
    char field_3c;          // +0x3c
    char field_3d;          // +0x3d
};

// a prim instance in a system (abstract: every slot of 0x8a4424 is _purecall)
class FxPrim_c {
public:
    FxPrim_c();  // 0x4b1530
    virtual ~FxPrim_c() = 0; // 0x4b1550 (pure, but defined: the derived ??_G call it)
    virtual bool Init(FxPrimBP_c* bp, CFxSystem* sys) = 0;
    virtual void Update(float time, float dt) = 0;
    virtual void Reset() = 0;
    virtual void Vfunc4() = 0;
    virtual void Vfunc5() = 0;
    FxPrimBP_c* m_bp;    // +0x4
    CFxSystem* m_system; // +0x8
    char m_enabled;      // +0xc
};

class FxEmitterBP_c : public FxPrimBP_c { // vtable 0x8a411c
public:
    FxEmitterBP_c(); // 0x4a81e0
    static void* operator new(unsigned int size); // 0x4a8210 from the effects pool
    virtual ~FxEmitterBP_c() {} // declared (its ??_G 0x4a9590 stores the vtable)
    virtual bool Load(FILE* f, int version, char* textures); // 0x5d7180
    virtual bool LoadTextures(char* textures, int version);  // 0x5d51c0
    virtual FxPrim_c* CreateInstance();                      // 0x4a95c0
    virtual void Update(float dt);                           // 0x4a9640
    virtual void Render(RwCamera_fx* cam, int a1, float brightness, bool b); // 0x4a99f0
    virtual void Vfunc6();                                   // 0x4a8df0
    void RenderHeatHaze(RwCamera_fx* cam, int a1, float brightness); // 0x4a8260
};

class FxEmitter_c : public FxPrim_c { // vtable 0x8a413c
public:
    FxEmitter_c() {} // 0x4a8230 (out-of-line copy)
    // implicit dtor; its ??_G is 0x4a9610
    virtual bool Init(FxPrimBP_c* bp, CFxSystem* sys); // 0x4a8e30
    virtual void Update(float time, float dt); // 0x4ab0d0
    virtual void Reset();           // 0x4a8e50
    virtual void Vfunc4();          // 0x4aacb0
    virtual void Vfunc5();          // 0x4aab10
    float m_emitted; // +0x10 emission accumulator
};

// {prev, next}: the node base of everything kept in a CList_4b0300 (ctor 0x4b02c0, dtor 0x4b02d0 out of line)
struct CFxListItem {
    CFxListItem();  // 0x4b02c0
    ~CFxListItem(); // 0x4b02d0
    CFxListItem* prev; // +0x0
    CFxListItem* next; // +0x4
};

// the effects memory: one block, bump allocated, shrunk to what was used after loading
struct CFxMemoryPool {
    CFxMemoryPool();                     // 0x4b1260 (nothing to do)
    void Reset();                        // 0x4b12d0
    bool Init();                         // 0x4b1280 (1 MB)
    void* GetMem(int size, int align);   // 0x4b12e0
    void Optimise();                     // 0x4b1310
    char* m_data; // +0x0
    int m_size;   // +0x4
    int m_used;   // +0x8
};

// a sphere with the index of the frustum plane that rejected it last
struct CFxSphere {
    CFxSphere() { m_plane = 0; } // 0x4b1580 (also inlined)
    bool IsCollision(CFxSphere* s);  // 0x4b15d0 spheres overlap
    CVector m_centre; // +0x0
    float m_radius;   // +0xc
    int m_plane;      // +0x10
};

struct CFxPlane {
    CVector m_normal; // +0x0
    float m_dist;     // +0xc
};

// the camera frustum as a bounding sphere plus 4 side planes
struct CFxFrustum {
    int IsCollision(CFxSphere* s); // 0x4b1670
    CFxSphere m_sphere;    // +0x0
    CFxPlane m_planes[4];  // +0x14
};

struct CFxParticle : CFxListItem { // 0x3c bytes, 1000 of them in the manager
    static void* operator new[](unsigned int size); // 0x4a81c0 from the effects pool
    char pad_8[0x20];
    CFxSystem* m_system; // +0x28
    char pad_2c[0x10];
};

// FX_SYSTEM_DATA: one effect as loaded from the project (0x24 bytes)
struct CFxSystemBP : CFxListItem {
    CFxSystemBP(); // 0x4b16f0
    static void* operator new(unsigned int size); // 0x4b1720 from the effects pool
    int Update(float dt);                          // 0x4b1750 (always 0)
    void Render(RwCamera_fx* cam, float brightness, bool b); // 0x4b1790
    void SetBoundingSphere(CVector* centre, float radius);    // 0x4b1820
    unsigned m_nameKey;   // +0x8
    float field_c;        // +0xc
    float field_10;       // +0x10 loop interval min
    float field_14;       // +0x14 loop interval max
    short field_18;       // +0x18 (x 256)
    char field_1a;        // +0x1a
    signed char m_numPrims; // +0x1b
    FxPrimBP_c** m_prims; // +0x1c
    CFxSphere* m_sphere;  // +0x20
};

// the fire/effect sound entity inside a system (+0x7c; vtable 0x8a44e0 = CAEFireAudioEntity, base
// CAEAudioEntity 0x8a3170 whose sound member at +0x8 is destroyed by 0x4fb500)
struct CFxSound_4fb { ~CFxSound_4fb(); }; // 0x4fb500
struct CFxSystemAudio {
    void Initialise(CFxSystem* sys);              // 0x4e7a50
    void Terminate();                             // 0x4e7a70
    void AddAudioEvent(int event, CVector* pos);  // 0x4e7f50
    const void* m_vtable; // +0x0
    int field_4;          // +0x4
    char m_sound[8];      // +0x8
    int field_10;         // +0x10
    char pad_14[0x70];
    CFxSystem* m_system;  // +0x84
};

// a running effect (0x104 bytes)
struct CFxSystem : CFxListItem {
    CFxSystem();  // 0x4b25f0
    ~CFxSystem(); // 0x4b1880
    bool Init(CFxSystemBP* bp, RwMatrix_fx* local, RwMatrix_fx* parent); // 0x4b1de0
    void Exit();                    // 0x4b1ef0
    void Play();                    // 0x4b1910
    void Stop();                    // 0x4b19b0 time 0, play status 1, prims reset
    void Func_4b1a10();             // 0x4b1a10 restart with play status 1, kill status 2
    void SetRateMult(float m);      // 0x4b1d40
    bool GetBoundingSphereWld(CFxSphere* out); // 0x4b21b0
    bool Update(RwCamera_fx* cam, float dt);   // 0x4b2660 (true: finished, destroy)
    void DoFxAudio(CVector pos);               // 0x4b23a0 the audio event for the effect's name
    bool IsVisible();                          // 0x4b2620
    CFxSystemBP* m_bp;     // +0x8
    RwMatrix_fx* m_parent; // +0xc
    RwMatrix_fx m_local;   // +0x10
    unsigned char m_playStatus; // +0x50
    unsigned char m_killStatus; // +0x51
    unsigned char field_52;     // +0x52
    char pad_53;
    float m_time;          // +0x54
    float m_camDist;       // +0x58 distance to the camera (last update)
    short field_5c;        // +0x5c
    short m_rateMult;      // +0x5e (x 1000)
    short m_timeMult;      // +0x60 (x 1000)
    unsigned char m_ownsParent : 1, field_62_b1 : 1, field_62_b2 : 1, field_62_b3 : 1, field_62_b4 : 1,
        field_62_b5 : 1, field_62_b6 : 1, field_62_b7 : 1; // +0x62
    char pad_63;
    float m_loopInterval;  // +0x64
    CVector m_velocity;    // +0x68
    CFxSphere* m_sphere;   // +0x74
    FxPrim_c** m_prims;    // +0x78
    CFxSystemAudio m_audio; // +0x7c
};
typedef char CFxSystem_size_check[sizeof(CFxSystem) == 0x104 ? 1 : -1];

// the manager (0xb12650)
struct CFxManager {
    bool Init();                                      // 0x4b0f00
    CFxFrustum* GetFrustumInfo();                     // 0x4b0640
    void CalcFrustumInfo(RwCamera_fx* cam);           // 0x4b0650
    void Render(RwCamera_fx* cam, bool b);            // 0x4b0810
    CFxSystemBP* FindFxSystemBP(const char* name);    // 0x4b0900
    void SetWindData(void* dir, void* strength);      // 0x4b0980
    RwMatrix_fx* FxRwMatrixCreate();                  // 0x4b09e0 (from the 8-matrix stack)
    void FxRwMatrixDestroy(RwMatrix_fx* m);           // 0x4b0a00
    bool ShouldCreate(CFxSystemBP* bp, RwMatrix_fx* local, RwMatrix_fx* parent, bool ignoreBounds); // 0x4b0aa0
    CFxSystem* CreateFxSystem(CFxSystemBP* bp, CVector* pos, RwMatrix_fx* parent, bool ignoreBounds); // 0x4b0c50
    void DestroyFxSystem(CFxSystem* sys);             // 0x4b0db0
    void Update(RwCamera_fx* cam, float dt);          // 0x4b1080
    CFxSystem* CreateFxSystemByName(const char* name, CVector* pos, RwMatrix_fx* parent, bool ignoreBounds); // 0x4b1200
    CList_4b0300 m_systemBPs;     // +0x0
    CList_4b0300 m_systems;       // +0xc
    CFxParticle* m_particles;     // +0x18
    CList_4b0300 m_freeParticles; // +0x1c
    int m_txdSlot;                // +0x28
    void* m_windDir;              // +0x2c
    void* m_windStrength;         // +0x30
    CFxFrustum m_frustum;         // +0x34
    int m_numMatrices;            // +0x88
    RwMatrix_fx* m_matrices[8];   // +0x8c
    CFxMemoryPool m_pool;         // +0xac
    char field_b8;                // +0xb8
};
extern CFxManager gFxManager; // 0xb12650
