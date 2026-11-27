#pragma once
// CObject, CCutsceneObject (split out of Placeable.h). Conventions: see Placeable.h.
#include "Physical.h"
class CDummyObject;

class CDummyObject;
// fields from 0x5b6740 (the ctors' common init) and ~CObject (0x5b6510); pool slots are 0x19c (larger subclasses)
class CObject : public CPhysical { // vtable 0x8b1ddc
public:
    void TakeDamage(float f, void* colPoint, void* normal, CEntity* by, int type); // 0x5b7ee0 (hit by a vehicle: 0x32, 0x37 from 0x55c9d0) (name from behaviour)
    CObject();                       // 0x5b8ee0
    CObject(int model, bool b); // 0x5b8f40 (b: SetModelIndex, else SetModelIndexNoCreate)
    CObject(CDummyObject* d);        // 0x5b8fb0 from a dummy: its model, matrix or rw object
    static void* operator new(unsigned int size); // 0x5b90b0 a slot of the object pool (0xc018b4)
    static void operator delete(void* p);         // 0x5b9120 back to the object pool
    bool CanBeDeleted();              // 0x5b6000 false for object types 2, 4, 5, 6
    void SetDummy(CEntity* e);    // 0x5b6040 field_170 = e, registered as a reference to e (name from behaviour)
    void Init();              // 0x5b6740 the ctors' common init (name from behaviour)
    bool Func_5b8cf0();              // 0x5b8cf0
    void ProcessSamSite();              // 0x5b7840 (name from behaviour)
    void ProcessTrainCrossing();              // 0x5b7c30 (name from behaviour)
    void ProcessSpecialObject();              // 0x5b9b90 per-model setup (chains, scripts) (name from behaviour)
    void EmitParticles();              // 0x5b6a70 (while field_174 is a time ahead) (name from behaviour)
    virtual ~CObject();              // 0x5b6510 (slot 0: 0x5b9dc0)
    virtual void SetIsStatic(int a0); // 0x5b77d0 (name from behaviour)
    virtual void CreateRwObject(); // 0x5b5ff0
    virtual void ProcessControl(); // 0x5b9320 (name from behaviour)
    virtual void Teleport(int a0, int a1, int a2, int a3); // 0x5b88f0 (name from behaviour)
    virtual void GetCollisionFlags(int a0, int a1, int a2, int a3, int a4, int a5); // 0x5b6e30 (name from behaviour)
    virtual unsigned char GetCollisionSubSteps(int a0, int a1); // 0x5b7220 (name from behaviour)
    virtual void PreRender(); // 0x5b6c80 (name from behaviour)
    virtual void Render(); // 0x5b6060 (name from behaviour)
    virtual bool SetupLighting(); // 0x56b180 (name from behaviour)
    virtual void RemoveLighting(int a0); // 0x569f00 (name from behaviour)
    void SetChainLength(float f); // 0x5b6280  (from unit_46f3a0.cpp) (name from behaviour)
    char* GetChainHeldEntity();       // 0x5b62a0 an entity of the object  (from unit_46f3a0.cpp) (name from behaviour)
    void ReleaseChainHeldEntity();        // 0x5b62c0  (from unit_46f3a0.cpp) (name from behaviour)
    void* m_listNode;          // +0x138 node {object, next, prev} in the list at 0xc2e000 (some models)
    unsigned char m_objectType; // +0x13c 1 after init (3: counted in 0xc41b10)
    unsigned char m_pickupAmmo;   // +0x13d (name from behaviour)
    unsigned short field_13e;  // +0x13e
    unsigned m_objectFlags;        // +0x140 flags (name from behaviour)
    unsigned short m_damageEffect;  // +0x144 (name from behaviour)
    char pad_146;
    unsigned char m_garageIndex;   // +0x147 (0xff, set with +0x148 as one word) (name from behaviour)
    unsigned char m_lastDamageType;   // +0x148 (name from behaviour)
    unsigned char field_149;   // +0x149 0x48 after init
    short m_vehicleModelIndex;           // +0x14a a model index (-1: none) (name from behaviour)
    unsigned char field_14c[4]; // +0x14c
    int m_removalTime;             // +0x150 (name from behaviour)
    float m_health;           // +0x154 1000.0 after init (name from behaviour)
    float m_restHeading;           // +0x158 -1001.0 after init (name from behaviour)
    float m_scale;           // +0x15c 1.0 after init (name from behaviour)
    void* m_objectData;           // +0x160 0xc41b18 after init (name from behaviour)
    void* m_fire;           // +0x164 (name from behaviour)
    short m_brainIndex;           // +0x168 script brain index (-1: none) (name from behaviour)
    short m_vehicleTxd;           // +0x16a (-1: none) (name from behaviour)
    int m_vehicleTexture;             // +0x16c (name from behaviour)
    CEntity* field_170;        // +0x170
    int field_174;             // +0x174
    char pad_178[0x4];         // (size 0x17c: new CObject in 0x56c180)
};
typedef char CObject_size_check[sizeof(CObject) == 0x17c ? 1 : -1];
// fields from the ctor (0x5cca20) and 0x5ccbf0 / 0x5cce80 (src/unit_5cca20.cpp); 0x19c, CObject pool slot
class CCutsceneObject : public CObject { // vtable 0x8b3924
public:
    CCutsceneObject();                  // 0x5cca20
    ~CCutsceneObject() {}               // ??_G at 0x5cce50
    virtual void SetModelIndex(int id); // 0x5ccb80
    virtual void ProcessControl();             // 0x5ccbf0 (follows its attachment, else moves by its speed) (name from behaviour)
    virtual void PreRender();             // 0x5cce80 (name from behaviour)
    virtual bool SetupLighting();             // 0x56a040 (name from behaviour)
    virtual void RemoveLighting(int a0);       // 0x569430 (name from behaviour)
    int m_attachBone;                   // +0x17c bone index (with +0x180) or an rw frame (alone)
    CObject* m_attachTo;                // +0x180
    CVector m_offset;                   // +0x184
    CVector m_moved;                    // +0x190 integrated move speed
};
typedef char CCutsceneObject_size_check[sizeof(CCutsceneObject) == 0x19c ? 1 : -1];
