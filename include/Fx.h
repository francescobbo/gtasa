#pragma once
// The effects (particle) system: the manager at 0xb12650 that loads models\effects.fxp (0x4a5030),
// its system blueprints ("Fx System Blueprint" in 0x4b1200's message, "FX_SYSTEM_DATA:" in the file),
// the systems created from them and the prims (FxPrimBP_c / FxPrim_c / FxEmitterBP_c / FxEmitter_c, RTTI).
// Class names other than the RTTI ones are placeholders (CFx*); fields by offset.
#include <stdio.h>
#include "Vector.h"
#include "rw_min.h"
#include "List_4b0300.h"
#include "FxMemoryPool.h"
#include "AEFireAudioEntity.h"

class CPed;
class FxPrim_c;
class FxPrimBP_c;
struct CFxSystem;
struct CFxParticle;
struct CFxEmitterValues;
struct CFxMovementValues;
struct CFxPrtMult;
struct CFxRenderValues;
// The start of RenderWare 3.6's RwCamera (rwcore.h of the RW SDK: RwObjectHasFrame, projection, the update callbacks, the RwMatrix
// viewMatrix, the buffers, viewWindow ...): only the prefix the game code reads. Only ever used through a pointer: no size claimed.
struct RwFrame;
#ifdef GTA_PORT
// RwCamera_fx: a view of the camera's RW 3.6 prefix; on the port the librw-backed RwCamera, with this header's names
#include "RwCamera.h"
struct RwCamera_fx : RwCamera {
    RWP_FIELD(RwFrame*, parent, this->rw::Camera::object.object.parent);
    RWP_ARRAY(float, 2, viewWindow, this->rw::Camera::viewWindow);
};
#else
struct RwCamera_fx {
    unsigned char type, subType, flags, privateFlags; // RwObject +0x0
    RwFrame* parent;                                  // +0x4 the camera's RwFrame
    char lFrame[8];                                   // +0x8 RwLLLink
    void* sync;                                       // +0x10
    int projectionType;                               // +0x14
    void* beginUpdate;                                // +0x18
    void* endUpdate;                                  // +0x1c
    char viewMatrix[0x40];                            // +0x20 RwMatrix
    void* frameBuffer;                                // +0x60
    void* zBuffer;                                    // +0x64
    float viewWindow[2];                              // +0x68
    float recipViewWindow[2];                         // +0x70
    float viewOffset[2];                              // +0x78
    float nearPlane;                                  // +0x80
    float farPlane;                                   // +0x84
    float fogPlane;                                   // +0x88
    float zScale;                                     // +0x8c
    float zShift;                                     // +0x90
};
#endif
typedef RwMatrix RwMatrix_fx; // the RenderWare matrix (was float[16])

class FxInfo_c;
// the info list of a prim blueprint (+0x2c in FxPrimBP_c; filled by 0x5d5350). Process*: the emission infos
// (all before field_8, type 0x1000; out reset first), the movement infos [field_8, field_9) (type 0x2000; out's
// pos/vel are in and out), the render infos [field_9, m_num) (type 0x4000 or 0x8000; out reset first)
struct CFxInfoList {
    ~CFxInfoList();                                                                                                       // 0x4ab5e0 (empty)
    void Load(FILE* f, int version);                                                                                      // 0x5d5350
    FxInfo_c* CreateInfo(int type);                                                                                       // 0x4af040 creates the info of that type
    void ProcessEmission(float time, float dt, float life, bool flag, CFxEmitterValues* out);                   // 0x4ab5f0
    void ProcessMovement(float time, float sysTime, float dt, float life, bool flag, CFxMovementValues* out); // 0x4ab6b0
    void ProcessRender(float time, float sysTime, float dt, float life, bool flag, CFxRenderValues* out);     // 0x4ab730
    int m_num;                                                                                                            // +0x0
    FxInfo_c** m_infos;                                                                                                   // +0x4
    signed char field_8;                                                                                                  // +0x8 first 0x2000 info
    signed char field_9;                                                                                                  // +0x9 first 0x4000/0x8000 info
};

// a prim blueprint (abstract: every slot of 0x8a4404 is _purecall)
class FxPrimBP_c {
public:
    FxPrimBP_c();              // 0x4b1330
    virtual ~FxPrimBP_c() = 0; // 0x4b1360
    virtual bool Load(FILE* f, int version, char* textures) = 0;
    virtual bool LoadTextures(char* textures, int version) = 0;
    virtual FxPrim_c* CreateInstance() = 0;
    virtual void Update(float dt) = 0;
    virtual void Render(RwCamera_fx* cam, int a1, float brightness, bool b) = 0;
    virtual bool FreeAParticle(CFxSystem* sys) = 0;
    bool HasInfo(int type);             // 0x4a8db0
    bool Func_5d6ba0(FILE* f, int version, char* textures); // 0x5d6ba0 the part of Load that all prim blueprints share
    void GetRwMatrix(RwMatrix_fx* out); // 0x4b1400 the prim's own matrix
    unsigned char m_type;               // +0x4 (0: emitter)
    unsigned char m_nSrcBlendId;              // +0x5 (gta-reversed, by use)
    unsigned char m_nDstBlendId;              // +0x6 (gta-reversed, by use)
    unsigned char m_bAlphaOn;              // +0x7 (gta-reversed, by use)
    short* m_matrix;                    // +0x8 3x4 in 1/32767, 0 when identity
    void* m_textures[4];                // +0xc RwTexture*
    char pad_1c[4];
    CList m_particles; // +0x20 live particles
    CFxInfoList m_infos;      // +0x2c
    short field_38;           // +0x38
    short field_3a;           // +0x3a
    char field_3c;            // +0x3c
    char field_3d;            // +0x3d
};

// a prim instance in a system (abstract: every slot of 0x8a4424 is _purecall)
class FxPrim_c {
public:
    FxPrim_c();              // 0x4b1530
    virtual ~FxPrim_c() = 0; // 0x4b1550 (pure, but defined: the derived ??_G call it)
    virtual bool Init(FxPrimBP_c* bp, CFxSystem* sys) = 0;
    virtual void Update(float time, float dt) = 0;
    virtual void Reset() = 0;
    virtual void AddParticleMat(RwMatrix_fx* m, CVector* vel, float time, CFxPrtMult* mult, float rotation, float brightness, bool local) = 0;
    virtual void AddParticle(CVector* pos, CVector* vel, float time, CFxPrtMult* mult, float rotation, float brightness, bool local) = 0;
    __declspec(noinline) void Func_4b1560(char v); // 0x4b1560 sets m_enabled
    FxPrimBP_c* m_bp;         // +0x4
    CFxSystem* m_system;      // +0x8
    char m_enabled;           // +0xc
};

class FxEmitterBP_c : public FxPrimBP_c { // vtable 0x8a411c
public:
    FxEmitterBP_c();                                                         // 0x4a81e0
    static void* operator new(size_t size);                                  // 0x4a8210 from the effects pool
    virtual ~FxEmitterBP_c() {}                                              // declared (its ??_G 0x4a9590 stores the vtable)
    virtual bool Load(FILE* f, int version, char* textures);                 // 0x5d7180
    virtual bool LoadTextures(char* textures, int version);                  // 0x5d51c0
    virtual FxPrim_c* CreateInstance();                                      // 0x4a95c0
    virtual void Update(float dt);                                           // 0x4a9640
    virtual void Render(RwCamera_fx* cam, int a1, float brightness, bool b); // 0x4a99f0
    virtual bool FreeAParticle(CFxSystem* sys);                              // 0x4a8df0
    bool UpdateParticle(float dt, CFxParticle* p);                           // 0x4a8a50 (true: dead)
    void RenderHeatHaze(RwCamera_fx* cam, int a1, float brightness);         // 0x4a8260
};

class FxEmitter_c : public FxPrim_c { // vtable 0x8a413c
public:
    FxEmitter_c() {} // 0x4a8230 (out-of-line copy)
    // implicit dtor; its ??_G is 0x4a9610
    virtual bool Init(FxPrimBP_c* bp, CFxSystem* sys);                                                                                           // 0x4a8e30
    virtual void Update(float time, float dt);                                                                                                   // 0x4ab0d0
    virtual void Reset();                                                                                                                        // 0x4a8e50
    virtual void AddParticleMat(RwMatrix_fx* m, CVector* vel, float time, CFxPrtMult* mult, float rotation, float brightness, bool local);       // 0x4aacb0
    virtual void AddParticle(CVector* pos, CVector* vel, float time, CFxPrtMult* mult, float rotation, float brightness, bool local);            // 0x4aab10
    CFxParticle* CreateParticle(CFxEmitterValues* ev, RwMatrix_fx* m, CVector* vel, float time, CFxPrtMult* mult, float brightness, bool local); // 0x4a8e60
    void CreateParticles(float time, float dt);                                                                                                  // 0x4aae50
    float m_emitted;                                                                                                                             // +0x10 emission accumulator
};

// CFxMemoryPool: FxMemoryPool.h

// a sphere with the index of the frustum plane that rejected it last
struct CFxPlane;
struct CFxSphere {
    CFxSphere();                    // 0x4b1580 (m_plane = 0; the units that only see the declaration call it)
    explicit CFxSphere(bool) { m_plane = 0; } // the same constructor inlined where the original's unit sees its body (IsVisible, src/Fx/FxSystemUpdate.cpp; our unit is a file of its own)
    bool IsCollision(CFxSphere* s); // 0x4b15d0 spheres overlap
    float Func_4b1640(CFxPlane* p); // 0x4b1640 signed distance of m_centre to the plane (only +0..+8 of this are read)
    CVector m_centre;               // +0x0
    float m_radius;                 // +0xc
    int m_plane;                    // +0x10
};
typedef char CFxSphere_size_check[sizeof(CFxSphere) == 0x14 || sizeof(void*) != 4 ? 1 : -1];

struct CFxPlane {
    CVector m_normal; // +0x0
    float m_dist;     // +0xc
};

// the camera frustum as a bounding sphere plus 4 side planes
struct CFxFrustum {
    CFxFrustum();                  // 0x4b05a0 (the sphere's constructor; the manager's constructor inlines it)
    int IsCollision(CFxSphere* s); // 0x4b1670
    CFxSphere m_sphere;            // +0x0
    CFxPlane m_planes[4];          // +0x14
};

struct CFxParticle : CFxListItem {            // 0x3c bytes, 1000 of them in the manager
    static void* operator new[](size_t size); // 0x4a81c0 from the effects pool
    float m_life;                             // +0x8 total
    float m_time;                             // +0xc age
    CVector m_pos;                            // +0x10
    CVector m_vel;                            // +0x1c
    CFxSystem* m_system;                      // +0x28
    unsigned char m_mult[6];                  // +0x2c the creator's multipliers x 255 (r, g, b, a, size, rotation speed)
    unsigned char m_rand[3];                  // +0x32 random 0..255
    unsigned char m_brightness;               // +0x35 x 100
    unsigned char m_fixedRot;                 // +0x36 0xff, or a fixed rotation in 2-degree steps (the AddParticle callers' value x 0.5)
    unsigned char m_local;                    // +0x37 the position is relative to the prim's matrix
    float m_rotation;                         // +0x38
};
typedef char CFxParticle_size_check[sizeof(CFxParticle) == 0x3c || sizeof(void*) != 4 ? 1 : -1];

// The three CFxInfoList processors' out structs (names ours; fields named after the info class
// (FxInfo.h) that writes them; FxEmitter_c (0x4a81e0...) reads them).
// emission (0x1000 infos), 0x68 bytes; defaults from 0x4ab5f0
struct CFxEmitterValues {
    float m_count;      // +0x00 EmRate: particles to emit this frame (default dt * 10)
    float m_radius;     // +0x04 EmSize curve 0: sphere (0: box)
    CVector m_sizeMin;  // +0x08 EmSize curves 1, 3, 5 (box min)
    CVector m_sizeMax;  // +0x14 EmSize curves 2, 4, 6 (box max)
    float m_speed;      // +0x20 EmSpeed curve 0
    float m_speedBias;  // +0x24 EmSpeed curve 1
    CVector m_dir;      // +0x28 EmDir (default 0, 0, 1; x > 10: none)
    float m_angleMin;   // +0x34 EmAngle curve 0 (degrees)
    float m_angleMax;   // +0x38 EmAngle curve 1
    float m_life;       // +0x3c EmLife curve 0 (default 1)
    float m_lifeBias;   // +0x40 EmLife curve 1
    CVector m_pos;      // +0x44 EmPos (offset)
    float m_rotMin;     // +0x50 EmRotation curve 0
    float m_rotMax;     // +0x54 EmRotation curve 1
    float m_weather[4]; // +0x58 EmWeather curves 0..3 (default 0, 2, 0, 2): emits only while 0xd0d040 is in [0, 1]
                        //       and 0xd0d074 in [2, 3]
};
typedef char CFxEmitterValues_size_check[sizeof(CFxEmitterValues) == 0x68 || sizeof(void*) != 4 ? 1 : -1];

// movement (0x2000 infos): the particle's position and velocity in and out (0x2c bytes)
struct CFxMovementValues {
    CVector m_pos;       // +0x00 (Jitter adds to it, GroundCollide clamps z)
    CVector m_vel;       // +0x0c (Force, Friction, AttractPt/Line, Wind, Noise, GroundCollide)
    float m_rotSpeed[4]; // +0x18 RotSpeed curves 0..3: clockwise min, max, counter-clockwise min, max (cleared by 0x4ab6b0)
    bool m_float;        // +0x28 a Float info is present: keep above the water level
    bool m_underwater;   // +0x29 an Underwater info is present: dies above the water level
    char pad_2a[2];
};
typedef char CFxMovementValues_size_check[sizeof(CFxMovementValues) == 0x2c || sizeof(void*) != 4 ? 1 : -1];

// render (0x4000/0x8000 infos), 0xa4 bytes; defaults from 0x4ab730 (filled on 0x4a99f0's stack)
struct CFxRenderValues {
    unsigned char m_colour[4];    // +0x00 r g b a: Colour; ColourRange the minima (curves 0,2,4,6); ColourBright curves 0..3 (default ff ff ff ff)
    unsigned char m_colourMax[3]; // +0x04 ColourRange maxima (curves 1,3,5)
    unsigned char m_bright;       // +0x07 ColourBright curve 4
    int m_colourMode;             // +0x08 0 plain, 1 range (by the particle's random bytes), 2 bright
    float m_sizeX;                // +0x0c Size curve 0 (default 0.1)
    float m_sizeY;                // +0x10 Size curve 1 (default 0.1)
    float m_sizeXBias;            // +0x14 Size curve 2 when it has 4 curves, else 0
    float m_sizeYBias;            // +0x18 Size curve 3 likewise
    float m_rect[4];              // +0x1c SpriteRect curves 0..3 (default 0.5, -0.5, 0.5, -0.5: up+, up-, right+, right-)
    int m_trailMode;              // +0x2c Trail: 1 by velocity, or 2 (also camera movement) when curve 1 > 0.1 (default 0)
    float m_trail;                // +0x30 Trail curve 0 (length)
    char m_animTex;         // +0x34 AnimTexture present
    char m_animFrame;       // +0x35 AnimTexture curve 0 (1..4)
    char m_heatHaze;        // +0x36 HeatHaze present
    char m_selfLit;         // +0x37 SelfLit present
    float m_flatMatrix[16]; // +0x38 Flat: RwMatrix right = curves 0..2, up 3..5, at 6..8 (RwMatrixUpdate'd)
    char m_flat;            // +0x78 Flat present
    char m_hasDir;          // +0x79 Dir present
    char m_dirZero;         // +0x7a Dir length < 0.001 (the direction then comes from the velocity)
    signed char m_smoke;    // +0x7b Smoke curve 0 (default -1; >= 0: leaves smoke)
    CVector m_dir;          // +0x7c Dir curves 0..2
    float m_smokeVals[7];   // +0x88 Smoke curves 1..7: colour r, g, b, a (0..255), bright range, size, life
};
typedef char CFxRenderValues_size_check[sizeof(CFxRenderValues) == 0xa4 || sizeof(void*) != 4 ? 1 : -1];

// the multipliers a creator passes for a particle (7 floats; ctor 0x4b2970 sets all 1.0)
struct CFxPrtMult {
    CFxPrtMult();                                                                                  // 0x4b2970
    CFxPrtMult(float r, float g, float b, float a, float size, float rotation, float life);        // 0x4b2990
    void SetUp_4b29d0(float r, float g, float b, float a, float size, float rotation, float life); // 0x4b29d0 the same values, set later
    float m_mult[6];                                                                               // +0x0 r, g, b, a, size, rotation speed
    float m_life;                                                                                  // +0x18
};

// FX_SYSTEM_DATA: one effect as loaded from the project (0x24 bytes)
struct CFxSystemBP : CFxListItem {
    CFxSystemBP();                                           // 0x4b16f0
    static void* operator new(size_t size);                  // 0x4b1720 from the effects pool
    int Update(float dt);                                    // 0x4b1750 (always 0)
    bool Load(char* name, FILE* f, int version);             // 0x5d4d60
    void Render(RwCamera_fx* cam, float brightness, bool b); // 0x4b1790
    void SetBoundingSphere(CVector* centre, float radius);   // 0x4b1820
    bool FreePrtFromPrims(CFxSystem* sys);                   // 0x4b17d0 one particle of sys freed
    CFxSphere* GetBoundingSphere();                         // 0x4b1810 returns +0x20 (name inferred)
    unsigned m_nameKey;                                      // +0x8
    float m_fLength;                                           // +0xc (gta-reversed, by use)
    float m_fLoopIntervalMin;                                          // +0x10 loop interval min (gta-reversed, by use)
    float m_fLoopLength;                                          // +0x14 loop interval max (gta-reversed, by use)
    short field_18;                                          // +0x18 (x 256)
    char field_1a;                                           // +0x1a
    signed char m_numPrims;                                  // +0x1b
    FxPrimBP_c** m_prims;                                    // +0x1c
    CFxSphere* m_sphere;                                     // +0x20
};

// a running effect (0x104 bytes)
struct CFxSystem : CFxListItem {
    CFxSystem();                                                                                                                                        // 0x4b25f0
    ~CFxSystem();                                                                                                                                       // 0x4b1880
    void* DeleteSelf(unsigned char flags);                                                                                                              // 0x4b08d0 ~CFxSystem, then operator delete when bit 0 is set (the scalar deleting form)
    bool Init(CFxSystemBP* bp, RwMatrix_fx* local, RwMatrix_fx* parent);                                                                                // 0x4b1de0
    void Exit();                                                                                                                                        // 0x4b1ef0
    void Play();                                                                                                                                        // 0x4b1910
    void AddParticle(CVector* pos, CVector* vel, float time, CFxPrtMult* mult, float rotation, float brightness, float maxBrightness, bool local);      // 0x4b1a90
    void AddParticleMat(RwMatrix_fx* m, CVector* vel, float time, CFxPrtMult* mult, float rotation, float brightness, float maxBrightness, bool local); // 0x4b1b70
    void GetBoundingBoxWld(float* out);                                                                                                                 // 0x4b2100 six floats (min,max of x,y,z); by behaviour, the name is ours
    void GetCompositeMatrix(RwMatrix_fx* out);                                                                                                          // 0x4b1f70
    int GetPlayStatus();                                                                                                                                // 0x4b1fb0 (+0x50; 1: stopped)
    void Stop();                                                                                                                                        // 0x4b19b0 time 0, play status 1, prims reset
    void PlayAndKill();                                                                                                                                 // 0x4b19f0 play, then kill status 1 unless the blueprint loops (+0x1a)
    void Kill();                                                                                                                                        // 0x4b1a10 restart with play status 1, kill status 2; name: gta-reversed FxSystem_c::Kill (Stop + kill status)
    void SetConstTime(unsigned char on, float time);                                                                                                    // 0x4b1d00
    void Func_4b1c50(int idx, unsigned char val); // 0x4b1c50 forwards val to m_prims[idx] (defined on a local view in src/Fx/FxSystem.cpp)
    void SetRateMult(float m);                                                                                                                          // 0x4b1d40
    bool GetBoundingSphereWld(CFxSphere* out);                                                                                                          // 0x4b21b0
    bool Update(RwCamera_fx* cam, float dt);                                                                                                            // 0x4b2660 (true: finished, destroy)
    void DoFxAudio(CVector pos);                                                                                                                        // 0x4b23a0 the audio event for the effect's name
    bool IsVisible();                                                                                                                                   // 0x4b2620
    void Func_4b1f40();                                                                                                                                 // 0x4b1f40  (from Ped.cpp)
    void SetTimeMult(float m);                                                                                                                          // 0x4b1d80 (stores m * 1000 truncated at +0x60)
    void Func_4b2380(bool on); // 0x4b2380 sets flag bit 5 of +0x62
    void SetLocalParticles(bool a0);                                                                                                                         // 0x4b1fc0  (from Ped.cpp)
    RwMatrix* Func_4b1ca0(CVector* pos);                                                                                                                      // 0x4b1ca0 sets the matrix position (+0x40..), then RwMatrixUpdate
    void Func_4b1c70(RwMatrix* m); // 0x4b1c70 copies the matrix into the parent, or becomes the parent (flag ownsParent)
    bool Func_4b2230(CFxSphere* out);    // 0x4b2230 copies m_sphere (5 dwords) to out; false when m_sphere is null
    void Func_4b2270(CFxSphere* param_2); // 0x4b2270 sets m_sphere's 5 dwords from param_2 (or clears m_sphere when param_2 is null)
    void Func_4b22f0();                     // 0x4b22f0 copies m_bp->m_sphere's 5 dwords into m_sphere
    RwMatrix* Func_4b1cd0(CVector* pos);                                                                                                                     // 0x4b1cd0 adds to the matrix position
    void Func_4b1dc0(CVector* v);                                                                                                                       // 0x4b1dc0 sets m_velocity
    int Func_4b1fe0(void (*cb)(CFxParticle*, int, float**), float* extra);                                                                                        // 0x4b1fe0 calls cb for every particle of this system (in prims whose type is 0), returns the count
    void Func_4b2360(char on);                                                                                                                          // 0x4b2360 sets flag bit 2 of +0x62
    void Func_4b1a50(CPed* ped, int bone);                                                                                                              // 0x4b1a50  (from Scripts/StreamedScripts.cpp)
    CFxSystemBP* m_bp;                                                                                                                                  // +0x8
    RwMatrix_fx* m_parent;                                                                                                                              // +0xc
    RwMatrix_fx m_local;                                                                                                                                // +0x10
    unsigned char m_playStatus;                                                                                                                         // +0x50
    unsigned char m_killStatus;                                                                                                                         // +0x51
    unsigned char field_52;                                                                                                                             // +0x52
    char pad_53;
    float m_time;     // +0x54
    float m_camDist;  // +0x58 distance to the camera (last update)
    unsigned short field_5c;   // +0x5c
    unsigned short m_rateMult; // +0x5e (x 1000)
    unsigned short m_timeMult; // +0x60 (x 1000)
    unsigned char m_ownsParent : 1, field_62_b1 : 1, field_62_b2 : 1, field_62_b3 : 1, field_62_b4 : 1,
        field_62_b5 : 1, field_62_b6 : 1, field_62_b7 : 1; // +0x62
    char pad_63;
    float m_loopInterval;   // +0x64
    CVector m_velocity;     // +0x68
    CFxSphere* m_sphere;    // +0x74
    FxPrim_c** m_prims;     // +0x78
    CAEFireAudioEntity m_audio; // +0x7c (vtable 0x8a44e0)
};
typedef char CFxSystem_size_check[sizeof(CFxSystem) == 0x104 || sizeof(void*) != 4 ? 1 : -1];

// the manager (0xb12650)
struct CFxManager {
    CFxManager();                                                                                            // 0x4b0a10
    ~CFxManager();                                                                                           // 0x4b05b0
    bool Init();                                                                                             // 0x4b0f00
    CFxSystemBP* Func_5d6b00(char* name, FILE* f);                                                           // 0x5d6b00 reads one system blueprint, adds it to m_systemBPs
    bool LoadFxProject(char* name);                                                                          // 0x5d6f00 the .fxp text file and its txd (slice3)
    CFxFrustum* GetFrustumInfo();                                                                            // 0x4b0640
    void CalcFrustumInfo(RwCamera_fx* cam);                                                                  // 0x4b0650
    void Render(RwCamera_fx* cam, bool b);                                                                   // 0x4b0810
    CFxSystemBP* FindFxSystemBP(const char* name);                                                           // 0x4b0900
    void SetWindData(CVector* dir, float* strength);                                                           // 0x4b0980
    RwMatrix_fx* FxRwMatrixCreate();                                                                         // 0x4b09e0 (from the 8-matrix stack)
    void FxRwMatrixDestroy(RwMatrix_fx* m);                                                                  // 0x4b0a00
    bool ShouldCreate(CFxSystemBP* bp, RwMatrix_fx* local, RwMatrix_fx* parent, bool ignoreBounds);          // 0x4b0aa0
    CFxSystem* Func_4b0b50(CFxSystemBP* bp, RwMatrix_fx* local, RwMatrix_fx* parent, bool ignoreBounds);     // 0x4b0b50 the same at a matrix
    CFxSystem* CreateFxSystem(CFxSystemBP* bp, CVector* pos, RwMatrix_fx* parent, bool ignoreBounds);        // 0x4b0c50
    void DestroyFxSystem(CFxSystem* sys);                                                                    // 0x4b0db0
    void Update(RwCamera_fx* cam, float dt);                                                                 // 0x4b1080
    void Func_4b10f0();                                                                                      // 0x4b10f0
    void Func_4b1020();                                                                                      // 0x4b1020 (Fx/FxManager.cpp)
    void DestroyAllFxSystems();                                                                                      // 0x4b0e40 (CLayoutBulkCall_4b0e40::Call in Fx/FxManager.cpp)
    CFxParticle* GetParticle(bool none);                                                                     // 0x4b0960 a free particle (0 when none, or when asked for none)
    void ReturnParticle(CFxParticle* p);                                                                     // 0x4b0950
    void FreeUpParticle();                                                                                   // 0x4b09a0 frees one particle of a random system
    CFxSystem* CreateFxSystemByName(const char* name, CVector* pos, RwMatrix_fx* parent, bool ignoreBounds); // 0x4b1200
    CFxSystem* Func_4b11a0(const char* name, RwMatrix_fx* local, RwMatrix_fx* parent, bool ignoreBounds);    // 0x4b11a0 the same at a matrix
    CList m_systemBPs;                                                                                // +0x0
    CList m_systems;                                                                                  // +0xc
    CFxParticle* m_particles;                                                                                // +0x18
    CList m_freeParticles;                                                                            // +0x1c
    int m_txdSlot;                                                                                           // +0x28
    CVector* m_windDir;                                                                                      // +0x2c
    float* m_windStrength;                                                                                   // +0x30
    CFxFrustum m_frustum;                                                                                    // +0x34
    int m_numMatrices;                                                                                       // +0x88
    RwMatrix_fx* m_matrices[8];                                                                              // +0x8c
    CFxMemoryPool m_pool;                                                                                    // +0xac
    char field_b8;                                                                                           // +0xb8
};
extern CFxManager gFxManager; // 0xb12650
