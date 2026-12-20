#pragma once
#include <stddef.h>
// CObject, CCutsceneObject (split out of Placeable.h). Conventions: see Placeable.h.
#include "Physical.h"
#include "RwTexture.h"
class CDummyObject;
struct CObjectInfo; // ObjectInfo.h

// the dword at CObject+0x140, as bits
struct CObjectFlags {
    unsigned : 1;
    unsigned bit1 : 1; // +0x140 bit 1 (set from the pickup's bit 1 by CPickup::GiveUsAPickUpObject 0x45af10)
    unsigned : 7;
    unsigned bit9 : 1; // +0x140 bit 9 (0x5b61e0, 0x5b6200)
    unsigned : 6;
    unsigned bit16 : 1; // 0x10000: a col model reference is held (Init, ~CObject)
    unsigned : 7;
    unsigned bit24 : 1; // +0x143 bit 0 (read by 0x65b640, only when the entity is an object)
    unsigned bit25 : 1; // +0x140 bit 25 (set when the pickup should be invisible, 0x45af10)
    unsigned : 6;
};
// fields from 0x5b6740 (the ctors' common init) and ~CObject (0x5b6510); pool slots are 0x19c (larger subclasses)
class CObject : public CPhysical { // vtable 0x8b1ddc
public:
    void ObjectDamage(float f, void* colPoint, void* normal, CEntity* by, int type); // 0x5b7ee0 (hit by a vehicle: 0x32, 0x37 from 0x55c9d0) (name: Android CObject::ObjectDamage)
    CObject();                                                                                                                                                                // 0x5b8ee0
    CObject(int model, bool b);                                                                                                                                               // 0x5b8f40 (b: SetModelIndex, else SetModelIndexNoCreate)
    CObject(CDummyObject* d);                                                                                                                                                 // 0x5b8fb0 from a dummy: its model, matrix or rw object
    static void* operator new(size_t size);                                                                                                                                   // 0x5b90b0 a slot of the object pool (0xc018b4)
    static void operator delete(void* p);                                                                                                                                     // 0x5b9120 back to the object pool
    static void* operator new(size_t size, int handle);                                                                                                                       // 0x5b90c0 the pool slot of a handle
    bool Func_5ee310();                                                                                                                                                       // 0x5ee310 save (0x5edc00 record)
    bool Func_5ee350();                                                                                                                                                       // 0x5ee350 load
    bool CanBeDeleted();                                                                                                                                                      // 0x5b6000 false for object types 2, 4, 5, 6
    void SetDummy(CEntity* e);                                                                                                                                                // 0x5b6040 field_170 = e, registered as a reference to e (name from behaviour)
    void Init();                                                                                                                                                              // 0x5b6740 the ctors' common init (name from behaviour)
    bool CanBeUsedToTakeCoverBehind();                                                                                                                                                       // 0x5b8cf0 (gta-reversed, by behaviour)
    void ProcessSamSite();                                                                                                                                                    // 0x5b7840 (name from behaviour)
    void ProcessTrainCrossing();                                                                                                                                              // 0x5b7c30 (name from behaviour)
    void ProcessSpecialObject();                                                                                                                                              // 0x5b9b90 per-model setup (chains, scripts) (name from behaviour)
    void EmitParticles();                                                                                                                                                     // 0x5b6a70 (while field_174 is a time ahead) (name from behaviour)
    bool TryToExplode();                                                                                                                                                       // 0x5b61b0 sets m_objectFlags 0x40 (once, when object data +0x1f) and calls 0x5b8490 (gta-reversed, by behaviour)
    void SetObjectTargettable(unsigned char b);                                                                                                                                        // 0x5b61e0 m_objectFlags bit 9 (gta-reversed, by behaviour)
    bool CanBeTargetted();                                                                                                                                                       // 0x5b6200 m_objectFlags bit 9 (gta-reversed, by behaviour)
    void RefModelInfo(int model);                                                                                                                                              // 0x5b6210 m_vehicleModelIndex, with a model reference (gta-reversed, by behaviour)
    void SetRemapTexture(RwTexture* texture, int txd);                                                                                                                                   // 0x5b6230 m_vehicleTexture / m_vehicleTxd, with a txd reference (gta-reversed, by behaviour)
    void SetCentreOfMass(float x, float y, float z) throw();                                                                                                                      // 0x5b9ea0 +0xa4 / +0xa8 / +0xac
    void Func_5b9e80(float a0);                                                                                                                                               // 0x5b9e80 m_airResistance (+0x98)
    void Func_5b9e90(float a0);                                                                                                                                               // 0x5b9e90 +0xa0 as a float (m_buoyancyConstant's bytes)
    void Func_5b9ee0(char a0);                                                                                                                                                // 0x5b9ee0 m_damageEffect (+0x144)
    bool Func_5ba180(float a0, float a1, float a2, float a3, float a4, float a5, float a6, float a7, float a8, float a9, float a10, float a11, float a12, float a13, float* p14); // 0x5ba180 a plane test; the height goes to *p14, this is unused
    void AddToControlCodeList();                                                                                                                                                       // 0x5b62e0 m_listNode: a new node at the head of the list at 0xc2e000 (gta-reversed, by behaviour)
    void RemoveFromControlCodeList();                                                                                                                                                       // 0x5b6330 m_listNode out of that list, freed (gta-reversed, by behaviour)
    void ResetDoorAngle();                                                                                                                                                       // 0x5b6390 back to the m_restHeading heading, static, speeds cleared (gta-reversed, by behaviour)
    void LockDoor();                                                                                                                                                       // 0x5b6470 (gta-reversed, by behaviour)
    void GetLightingFromCollisionBelow();                                                                                                                                                       // 0x5b6c20 field_149 from the ground below (vertical line test) (gta-reversed, by behaviour)
    void Explode();                                                                                                                                                       // 0x5b8490 (gta-reversed, by behaviour)
    void ProcessGarageDoorBehaviour();                                                                                                                                                       // 0x44d860 (garage door objects; garage unit) (gta-reversed, by behaviour)
    void ObjectFireDamage(float damage, CEntity* creator);                                                                                                                         // 0x5b86b0 damage to the breakable models (gta-reversed, by behaviour)
    void GrabObjectToCarryWithRope(CEntity* e);                                                                                                                                             // 0x5b8c10 e becomes the chain record's held entity (+0x318), placed below it (gta-reversed, by behaviour)
    virtual ~CObject();                                                                                                                                                       // 0x5b6510 (slot 0: 0x5b9dc0)
    virtual void SetIsStatic(int a0);                                                                                                                                         // 0x5b77d0 (name from behaviour)
    virtual void CreateRwObject();                                                                                                                                            // 0x5b5ff0
    virtual void ProcessControl();                                                                                                                                            // 0x5b9320 (name from behaviour)
    virtual void Teleport(CVector pos, char a3);                                                                                                                // 0x5b88f0 (name from behaviour)
    virtual void GetCollisionFlags(CEntity* a0, bool a1, char* a2, char* a3, char* a4, char* a5);                                                                                           // 0x5b6e30 (name from behaviour)
    virtual unsigned char GetCollisionSubSteps(char* a0, char* a1);                                                                                                               // 0x5b7220 (name from behaviour)
    virtual void PreRender();                                                                                                                                                 // 0x5b6c80 (name from behaviour)
    virtual void Render();                                                                                                                                                    // 0x5b6060 (name from behaviour)
    virtual bool SetupLighting();                                                                                                                                             // 0x56b180 (name from behaviour)
    virtual void RemoveLighting(int a0);                                                                                                                                      // 0x569f00 (name from behaviour)
    float GetRopeHeight();                                                                                                                                                      // 0x5b6260 the chain record's +0x31c (SetChainLength's value) (gta-reversed, by behaviour)
    void SetChainLength(float f);                                                                                                                                             // 0x5b6280  (from Scripts/ScriptBrainsAndTaskHelpers.cpp) (name from behaviour)
    CEntity* GetChainHeldEntity();                                                                                                                                               // 0x5b62a0 an entity of the object  (from Scripts/ScriptBrainsAndTaskHelpers.cpp) (name from behaviour)
    void ReleaseChainHeldEntity();                                                                                                                                            // 0x5b62c0  (from Scripts/ScriptBrainsAndTaskHelpers.cpp) (name from behaviour)
    void* m_listNode;                                                                                                                                                         // +0x138 node {object, next, prev} in the list at 0xc2e000 (some models)
    unsigned char m_objectType;                                                                                                                                               // +0x13c 1 after init (3: counted in 0xc41b10)
    unsigned char m_pickupAmmo;                                                                                                                                               // +0x13d (name from behaviour)
    unsigned short m_wCostValue;                                                                                                                                                 // +0x13e (gta-reversed, by use)
    union {
        unsigned m_objectFlags;        // +0x140 flags (name from behaviour)
        CObjectFlags m_objectFlagBits; // +0x140 (single-bit accessors compile to bitfield code)
    };
    unsigned char m_damageEffect; // +0x144 (name from behaviour)
    unsigned char m_nSpecialColResponseCase;      // +0x145 (cleared with +0x144 as one word in Init) (gta-reversed, by use)
    char pad_146;
    unsigned char m_garageIndex;    // +0x147 (0xff, set with +0x148 as one word) (name from behaviour)
    signed char m_lastDamageType; // +0x148 (name from behaviour; read as signed: CheckDamagedWeaponType ids are compared as ints)
    unsigned char m_nColLighting;        // +0x149 0x48 after init
    short m_vehicleModelIndex;      // +0x14a a model index (-1: none) (name from behaviour)
    unsigned char m_nCarColor[4];     // +0x14c (gta-reversed, by use)
    int m_removalTime;              // +0x150 (name from behaviour)
    float m_health;                 // +0x154 1000.0 after init (name from behaviour)
    float m_restHeading;            // +0x158 -1001.0 after init (name from behaviour)
    float m_scale;                  // +0x15c 1.0 after init (name from behaviour)
    CObjectInfo* m_objectData;      // +0x160 a record of the table at 0xc41b18 (ObjectInfo.h; was void*) (name from behaviour)
    class CFire* m_fire;            // +0x164 (name from behaviour; Fire.h: Extinguish on removal, +0x21 set by the road blocks)
    short m_brainIndex;             // +0x168 script brain index (-1: none) (name from behaviour)
    short m_vehicleTxd;             // +0x16a (-1: none) (name from behaviour)
    RwTexture* m_vehicleTexture;        // +0x16c (name from behaviour)
    CEntity* m_pDummyObject;             // +0x170
    int m_nBurnTime;                  // +0x174
    float m_fBurnDamage;                // +0x178 (1 - health / 2000 on damage, 0x5b86b0) (size 0x17c: new CObject in 0x56c180) (gta-reversed, by use)
};
void Func_5b8980(int n);                                   // 0x5b8980
void DeleteAllTempObjects();                                        // 0x5b8a00
void DeleteAllMissionObjects();                                        // 0x5b8a70
void Func_5b8ae0(CVector centre, float radius); // 0x5b8ae0
bool Func_5b9d80(CObject* o);                              // 0x5b9d80 o is a used slot of the object pool
typedef char CObject_size_check[sizeof(CObject) == 0x17c || sizeof(void*) != 4 ? 1 : -1];
// fields from the ctor (0x5cca20) and 0x5ccbf0 / 0x5cce80 (src/Entity/Object/CutsceneObject.cpp); 0x19c, CObject pool slot
class CCutsceneObject : public CObject { // vtable 0x8b3924
public:
    CCutsceneObject();                   // 0x5cca20
    ~CCutsceneObject() {}                // ??_G at 0x5cce50
    virtual void SetModelIndex(int id);  // 0x5ccb80
    virtual void ProcessControl();       // 0x5ccbf0 (follows its attachment, else moves by its speed) (name from behaviour)
    virtual void PreRender();            // 0x5cce80 (name from behaviour)
    virtual bool SetupLighting();        // 0x56a040 (name from behaviour)
    virtual void RemoveLighting(int a0); // 0x569430 (name from behaviour)
    union {
        int m_attachBone;               // +0x17c bone index (with +0x180) ...
        struct RwFrame* m_attachFrame;  // +0x17c ... or an rw frame (alone)
    };
    CObject* m_attachTo;                 // +0x180
    CVector m_offset;                    // +0x184
    CVector m_moved;                     // +0x190 integrated move speed
};
typedef char CCutsceneObject_size_check[sizeof(CCutsceneObject) == 0x19c || sizeof(void*) != 4 ? 1 : -1];
extern unsigned short gNumTempObjects; // 0xc41b10

// declared for the units that call them (tools/declhome.py --move)
extern unsigned short g_93ff44;                               // 0x93ff44
extern unsigned short g_93ff48;                               // 0x93ff48
extern unsigned short g_93ff4c;                               // 0x93ff4c
CObject* CreateObject(int model, bool unused); // 0x5b9160 (Object.cpp; the callers push 0 as a 2nd argument)
CObject* Func_5b9260(CDummyObject* d); // 0x5b9260 the object a dummy stands for (0 when none)
void SetTilt_5b60d0(CMatrix* m, float angle); // 0x5b60d0 (Object.cpp)
