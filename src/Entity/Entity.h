#pragma once
// CReference, CEntityFlags, CEntity (split out of Placeable.h). Conventions: see Placeable.h.
#include "Placeable.h"
#include "LinkNode.h"

struct RwObject;
class CColModel;

// a registered pointer to an entity (nodes at 0xc019b8, free list 0xc07778); cleared when the entity goes
struct CReference {
    CReference* next; // +0x0
    CEntity** ptr;     // +0x4 the address of a pointer to the entity
};
// the dword at CEntity+0x1c, as bits (single-bit accessors compile to bitfield code)
struct CEntityFlags {
    unsigned bit0 : 1;
    unsigned bit1 : 1;
    unsigned bit2 : 1;
    unsigned bit3 : 1;
    unsigned bit4 : 1;
    unsigned bit5 : 1;
    unsigned bit6 : 1;
    unsigned bit7 : 1;
    unsigned bit8 : 1;
    unsigned bit9 : 1; // copied from a dummy by CObject(CDummyObject*) (0x5b8fb0)
    unsigned bit10 : 1;
    unsigned bit11 : 1;
    unsigned bit12 : 1;
    unsigned bit13 : 1;
    unsigned bit14 : 1;
    unsigned bit15 : 1;
    unsigned bit16 : 1;
    unsigned bit17 : 1;
    unsigned bit18 : 1;
    unsigned bit19 : 1;
    unsigned bit20 : 1;
    unsigned bit21 : 1;
    unsigned bit22 : 1;
    unsigned bit23 : 1;
    unsigned bit24 : 1;
    unsigned bit25 : 1;
    unsigned bit26 : 1;
    unsigned bit27 : 1;
    unsigned bit28 : 1;
    unsigned bit29 : 1;
    unsigned bit30 : 1;
    unsigned bit31 : 1;
};
// slot names from behaviour (Entity.cpp)
class CEntity : public CPlaceable { // vtable 0x8ae4b4
public:
    RwObject* GetRwObject_407180(); // 0x407180
    CEntity* GetLod_407190(); // 0x407190
    bool GetWasPostponed() const { return m_flagBits.bit6; }
    bool GetIsStuck() const { return m_flagBits.bit4; }          // names from Android CEntity
    bool GetIsInSafePosition() const { return m_flagBits.bit5; }
    bool GetHasHitWall() const { return m_flagBits.bit12; }
    int IsPhysical();                                                                // 0x4e4770: vehicle, ped, or object
    void SetType(char type);                                                         // 0x4e9a70
    void SetFlagBit12_552(unsigned char value);                                      // 0x552f90
    void SetFlagBit6_552(unsigned char value);                                       // 0x552f70
    void SetFlagBit4_552(unsigned char value);                                       // 0x552f40
    void SetFlagBit3_552(unsigned char value);                                       // 0x552f10
    void SetFlagBit1_552(unsigned char value);                                       // 0x552ef0
    void SetFlagBit0_403(unsigned char value);                                       // 0x403dc0
    void SetScanCode(short a0); // 0x407160 sets m_ScanCode (no caller)
    CEntity();                                                                       // 0x5423e0
    virtual ~CEntity();                                                              // 0x545c80 (slot 0: 0x546c70)
    virtual void AddToSectors(const CRect* rect);                                    // 0x544450 the world sectors the rect covers
    virtual void Add();                                                              // 0x542970 AddToSectors(GetBoundRect())
    virtual void Remove();                                                           // 0x5447d0 out of the sectors again
    virtual void SetIsStatic(int a0);                                                // 0x403e20 (name from behaviour)
    virtual void SetModelIndex(int id);                                              // 0x542430 SetModelIndexNoCreate + CreateRwObject
    virtual void SetModelIndexNoCreate(int id);                                      // 0x543000
    virtual void CreateRwObject();                                                   // 0x543600
    virtual void DeleteRwObject();                                                   // 0x543910
    virtual CRect* GetBoundRect(CRect* rect);                                        // 0x543a00 world rect of the col model's box
    virtual void ProcessControl();                                                   // 0x403e40 (name from behaviour)
    virtual void ProcessCollision();                                                 // 0x403e50 (name from behaviour)
    virtual void ProcessShift();                                                     // 0x403e60 (name from behaviour)
    virtual bool TestCollision(int a0);                                              // 0x403e70 (name from behaviour)
    virtual void Teleport(CVector pos, char a3);                       // 0x403e80 (name from behaviour)
    virtual void GetCollisionFlags(CEntity* a0, bool a1, char* a2, char* a3, char* a4, char* a5);  // 0x403e90 (name from behaviour)
    virtual unsigned char GetCollisionSubSteps(char* a0, char* a1);                      // 0x403ea0 collision sub-steps for this frame (a count, 1 by default) (name from behaviour)
    virtual void PreRender();                                                        // 0x545dc0 (name from behaviour)
    virtual void Render();                                                           // 0x543e20 (name from behaviour)
    virtual bool SetupLighting();                                                    // 0x569ea0 (name from behaviour)
    virtual void RemoveLighting(int a0);                                             // 0x5693b0 (name from behaviour)
    virtual void MarkForRemoval();                                                   // 0x403eb0 (name from behaviour)
    void ReplaceModelIndex(int a0);                                                  // 0x403ed0 (name from behaviour)
    void Func_403ec0();                                                              // 0x403ec0 only tail-calls ~CEntity; no caller
    void GetBoundCentreNoReturn(CVector* out);                                       // 0x543d50 (0x55de60: centre for the 0x544060 test) (name from behaviour)
    bool IsPointInBoundSphere(CVector* centre, float radius);                        // 0x544060 (name from behaviour)
    bool DoesNotCollideWithFlyers();                                                              // 0x5426b0
    bool Func_552ee0();                                                              // 0x552ee0 m_status is 0
    void BuildWindSockMatrix();                                                              // 0x542730 the matrix leans against the wind (gta-reversed, by behaviour)
    void ModifyMatrixForCrane();                                                              // 0x542a60 the rw frame turns about z with the time (gta-reversed, by behaviour)
    void Func_542b30();                                                              // 0x542b30 0x738740 unless the model kind is 5, clears bit7
    void* GetModellingMatrix();                                                             // 0x46f200 the rw object's frame matrix (+0x10) (gta-reversed, by behaviour)
    void Func_734b90();                                                              // 0x734b90 deactivates the object groups this entity owns (Font.cpp)
    void ProcessLightsForEntity();                                                              // 0x731390 (lights of the model's 2d effects) (gta-reversed, by behaviour)
    bool LivesInThisNonOverlapSector(int x, int y);                                                  // 0x5429a0 the bound rect's centre is in sector (x, y) (gta-reversed, by behaviour)
    bool GetIsBoundingBoxOnScreen();                                                              // 0x544210 the col box is not beyond the frustum planes (gta-reversed, by behaviour)
    void ModifyMatrixForBannerInWind();                                                              // 0x544d30 the matrix sways (wind table walk) (gta-reversed, by behaviour)
    void CalculateBBProjection(CVector* o1, CVector* o2, CVector* o3, CVector* o4);            // 0x545050 the col box's ground corners (gta-reversed, by behaviour)
    void SetRwObjectAlpha(int a);                                                         // 0x542bb0 0x542b70 on every material of the rw object (gta-reversed, by behaviour)
    bool GetIsTouching(CEntity* e);                                                    // 0x543f10 the col models' bounding spheres overlap (gta-reversed, by behaviour)
    int IsStaticOrWaitingForCollision();                                             // 0x468240 (tests m_flags 4 / 0x40000) (name from behaviour)
    char Func_46f220();                                                              // 0x46f220
    bool HasPreRenderEffects();                                                      // 0x5424d0
    void UpdateRwFrame();                                                            // 0x542460 0x825120 on the rw object's frame (+4)
    void UpdateRW();                                                                 // 0x449e50 the rw frame's matrix from m_matrix (or the placement)
    void Func_5479d0(unsigned char a0);                                              // 0x5479d0 sets flag bit 5
    void UpdateRpHAnim();                                                            // 0x542480
    void MarkAsLodEntity();                                                          // 0x542a40 (name from behaviour)
    void Process2dEffects();                                                         // 0x5430a0
    bool IsOnScreen();                                                               // 0x544140 (name from behaviour)
    bool IsVisibleOnScreen();                                                        // 0x546c10 (name from behaviour)
    void CleanUpOldReference(CEntity** ptr);                                            // 0x568cf0 unregisters ptr (node back to the free list)
    void ResolveReferences();                                                        // 0x568d30 clears every registered pointer, frees the nodes
    void PruneReferences();                                                          // 0x568d80 drops references whose pointer no longer points here
    void RegisterReference(CEntity** ptr);                                              // 0x568e60 registers ptr as a reference to this entity
    char GetAreaCode();                                                               // 0x404400 +0x2f
    char GetIplIndex();                                                               // 0x404420 +0x2e
    CEntity* GetLod();                                                                // 0x404440 +0x30
    int GetStatus();                                                                 // 0x4043f0 m_status
    void Func_41cbb0(char status);                                                   // 0x41cbb0 m_status = status (out-of-line copy of an inline setter)
    int GetModelIndex();                                                             // 0x404430 m_modelIndex (sign-extended)
    void SetIplIndex(char a0);                                                       // 0x404410 sets m_IplIndex (+0x2e)
    void SetLod(CEntity* a0);                                                   // 0x404450 sets m_lod (+0x30)
    bool IsInCurrentArea();                                                          // 0x4071a0 area byte +0x2f is the current area or 13
    bool IsInArea_4071c0(int area);                                                  // 0x4071c0 area byte +0x2f is area or 13
    CVector* GetBoundCentre(CVector* out);                                           // 0x543cd0 (name as in Scripts/RunningScript.cpp)
    CColModel* GetColModel();                                                             // 0x545010 a vehicle's own (0xcb9338) or the model's (+0x14)
    void UpdateAnim();                                                               // 0x545cf0 clump animation step (name from behaviour)
    void Remove2dEffects();                                                          // 0x5434c0 removes what 0x5430a0 set up for the 2d effects (name from behaviour)
    void AttachToRwObject(RwObject* rw, bool updateMatrix);                              // 0x5437b0 as CreateRwObject's setup for a given rw object
    void DetachFromRwObject();                                                       // 0x543890
    void RenderRoadSigns();                                                          // 0x543dc0 (2d effects of type 7, after rendering) (name from behaviour)
    void ApplyWindSway();                                                            // 0x544b50 tree sway in the wind (the rw frame's at vector) (name from behaviour)
    CVector* Get2dEffectPosById(CVector* out, int id);                               // 0x542c80 world position of the model's 2d effect (type 8) id (name from behaviour)
    struct C2dEffectAttractor* Get2dEffect(unsigned type, bool check);                                    // 0x542d10 a random 2d effect of the type
    void GetOffset_542de0(CVector* out, CVector* v);                                 // 0x542de0 matrix (or simple transform) * v
    CVector* GetOffset_542e50(CVector* out, CVector* v);                             // 0x542e50 the same, returning out
    float GetDistanceFromCentreOfMassToBase();                                       // 0x546c30 deletes the rw object, drops an unused model (0x408cd0), sets the index
    void Func_674d20(char a0);                                                       // 0x674d20 byte store to m_flags (from CarEnterExit.cpp)
    bool IsOccluded();                                                               // 0x73dda0  (from Stats.cpp) (name from behaviour)
    RwObject* m_rwObject;                                                            // +0x18 RpAtomic (type byte 1) or RpClump (2), from the model's CreateInstance (RwObject::type is the first byte)
    union {
        unsigned m_flags;        // +0x1c
        CEntityFlags m_flagBits; // +0x1c
    };
    unsigned short m_randomSeed; // +0x20 rand() in the ctor (read unsigned everywhere it is used)
    short m_modelIndex;       // +0x22 index into the model infos at 0xb12818
    CReference* m_references; // +0x24
    CLinkNode<CEntity*>* m_pStreamingLink; // +0x28 node of gRwObjectInstances (0x9dd0b8): from 0x409a30 in CreateRwObject, released through 0x409b50 (name from gta-reversed)
    // m_ScanCode, m_IplIndex: names from gta-reversed's CEntity, paired by offset (both layouts are 0x38 bytes).
    unsigned short m_ScanCode; // +0x2c (Physical.cpp: compared with / set to a scan code)
    union {
        short field_2e; // +0x2e
        struct {
            char m_IplIndex;          // +0x2e
            unsigned char m_areaCode; // +0x2f interior area (IsInCurrentArea 0x4071a0) (name from behaviour)
        };
    };
    union {
        CEntity* m_lod;  // +0x30
        int m_lodIndex;  // +0x30 the lod's index in the instance array while the IPL loader has not resolved it (-1: none; AnimatedBuilding.cpp, IplStore.cpp, FileLoader.cpp)
    };
    unsigned char m_numLodChildren;         // +0x34 (the lod's count drops in ~CEntity)
    unsigned char m_numLodChildrenRendered; // +0x35 (name from behaviour)
    union {
        unsigned char m_typeStatus; // +0x36
        struct {
            unsigned char m_type : 3;   // 1 building (0x403e00), 5 dummy (0x541e50)
            unsigned char m_status : 5; // 4 after the CEntity ctor
        };
    };
    unsigned char field_37; // +0x37
};
bool FindWindModifier(CVector pos, float* dx, float* dy); // 0x75efd0 the wind sources' push added to *dx / *dy (Weather.cpp)
void Func_738740(CEntity* e);                        // 0x738740 (CEntity::Func_542b30)
extern float gWindTable_93f6f8[16];                    // 0x93f6f8 wind sway table (16 + 1; CEntity::ApplyWindSway)
extern float gWindTable_93f738[35];                    // 0x93f738 wind sway table (32; CEntity::ModifyMatrixForBannerInWind)
// size check: pool slot sizes (buildings and dummies 0x38, see Building.cpp / Dummy.cpp)
typedef char CEntity_size_check[sizeof(CEntity) == 0x38 || sizeof(void*) != 4 ? 1 : -1];

// Defined in Entity.cpp
bool IsEntityPointerValid(CEntity* entity); // 0x542c00

// declared for the units that call them (tools/declhome.py --move)
struct RpMaterial;
extern int gNumBuildingsWithRw;                                                       // 0xbfeb1c
