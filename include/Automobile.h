#pragma once
// CAutomobile (split out of Placeable.h). Conventions: see Placeable.h.
#include "Vehicle.h"

class CAutomobile : public CVehicle { // vtable 0x8bc49c
public:
    CAutomobile(int model, int createdBy, bool setupSuspension); // 0x6def80
    CPhysical* SpawnFlyingComponent(int node, int type); // 0x6d6670
    CPhysical* DetachBonnet(); // 0x6d8450 (door 0, node 0x10)
    void Func_6d12b0(int wheel); // 0x6d12b0
    void Func_6d2210(); // 0x6d2210
    float Func_6d3e80(); // 0x6d3e80
    float Func_6d3ef0(); // 0x6d3ef0
    void Func_6dc560(int node, int door, bool detach); // 0x6dc560
    virtual ~CAutomobile();
    virtual void SetModelIndex(int id); // 0x6d44b0
    virtual void ProcessControl(); // 0x6dfe40 (name from behaviour)
    virtual void Teleport(float x, float y, float z, char a3); // 0x6d7e60 (name from behaviour)
    virtual void PreRender(); // 0x6d8e40 (name from behaviour)
    virtual void Render(); // 0x6d0760 (name from behaviour)
    virtual int ProcessEntityCollision(int a0, int a1); // 0x6db560 (returns a count of col points, see 0x55de60) (name from behaviour)
    virtual void Vfunc23(int a0); // 0x6d05d0
    virtual void Vfunc24(int a0); // 0x6dbd20
    virtual void Vfunc25(int a0, int a1); // 0x6cfe00
    virtual bool Vfunc26(int a0); // 0x6cfe40
    virtual void Vfunc27(int a0, int a1, int a2, float a3, int a4); // 0x6d4a20
    virtual float Vfunc29(int a0); // 0x6d41c0
    virtual float Vfunc30(int a0); // 0x6cfe60
    virtual bool Vfunc31(int a0); // 0x6d4270
    virtual bool Vfunc32(int a0); // 0x6cfe80
    virtual bool Vfunc33(int a0); // 0x6d4300
    virtual bool Vfunc34(int a0); // 0x6cfec0
    virtual bool Vfunc35(int a0); // 0x6d4390
    virtual bool Vfunc36(int a0); // 0x6cff00
    virtual bool Vfunc37(int a0); // 0x6d4420
    virtual bool Vfunc38(int a0); // 0x6cff20
    virtual bool Vfunc39(); // 0x6cff40
    virtual void Vfunc40(int a0); // 0x6d0c80
    virtual void Vfunc41(int a0, int a1); // 0x6e1e50
    virtual void Vfunc42(int a0, int a1, int a2, int a3); // 0x6e22a0
    virtual bool Vfunc43(int a0); // 0x6d0cd0
    virtual bool Vfunc44(int a0, int a1); // 0x6d0f80
    virtual bool Vfunc45(int a0, int a1); // 0x6d15d0
    virtual void Vfunc48(); // 0x6d44d0
    virtual CVector* Vfunc49(int a0, int a1); // 0x6cfae0
    virtual void Vfunc50(); // 0x6d1140
    virtual void Vfunc51(); // 0x6e2570
    virtual void Vfunc52(); // 0x6d2550
    virtual float Vfunc53(); // 0x6d41b0
    virtual void Vfunc54(); // 0x6d14e0
    virtual int Vfunc55(); // 0x6d41a0
    virtual void Vfunc56(int a0, int a1, int a2, int a3, int a4, int a5); // 0x6d5600
    virtual bool Vfunc59(int a0, int a1, int a2); // 0x6dd8f0
    virtual bool Vfunc60(int a0, int a1, int a2); // 0x6dd960
    virtual bool Vfunc61(int a0, int a1); // 0x6e2a70
    virtual bool Vfunc62(); // 0x6d2150
    virtual float Vfunc63(int a0); // 0x6d3f50
    virtual bool Vfunc64(); // 0x5f04e0 save
    virtual bool Vfunc65(); // 0x5ee450 load
    virtual bool Vfunc66(int* flags); // 0x6e2e00 (ProcessControl returns when it does)
    virtual void Vfunc67(); // 0x6d06e0
    virtual void Vfunc68(); // 0x6d65d0
    virtual void Vfunc69(); // 0x6d2340
    virtual void Vfunc70(); // 0x6de250
    void Func_6d15a0();     // 0x6d15a0 slot 54 when +0x3db & 3 and not 0x450e40
    // called from ProcessControl (0x6dfe40)
    void Func_6ce1a0();     // 0x6ce1a0
    bool Func_6cef60(float a0); // 0x6cef60
    void Func_6d1620();     // 0x6d1620
    void Func_6d17f0();     // 0x6d17f0
    void Func_6d1950(float a0); // 0x6d1950 nitro effects
    void Func_6d1c20(int a0); // 0x6d1c20
    void Func_6d1ea0();     // 0x6d1ea0
    void Func_6d2c90(int a0, int a1, float steer, CVector* speeds, CVector* points, float traction, float accel, float brake, char a8); // 0x6d2c90 one axle
    bool Func_6d4060();     // 0x6d4060
    void Func_6d4cc0(CVector* pos, float imp, int weapon); // 0x6d4cc0
    void Func_6d5000(char a0); // 0x6d5000
    void Func_6d6d70();     // 0x6d6d70
    void Func_6d6d70_water(CVector* point, CVector* force); // the in-water part of 0x6d6d70 (no address of its own)
    void Func_6d77c0();     // 0x6d77c0
    void Func_6d7f30(int node, int door); // 0x6d7f30 a door of PreRender
    void Func_6d84f0(int node, int a1); // 0x6d84f0 a wheel of PreRender
    void Func_6dcef0();     // 0x6dcef0
    void AutomobileSetup();     // 0x6ddb50 set down on the road
    // called from slot 66 (0x6e2e00)
    void Func_6d2890(int* flags); // 0x6d2890
    void Func_6dc660();     // 0x6dc660
    short Func_6e2640(void* list); // 0x6e2640
    short Func_6e2c30();    // 0x6e2c30
    void Func_6d0130(char a0); // 0x6d0130
    void Func_6d03f0(char a0); // 0x6d03f0
    void Func_6d0bd0(); // 0x6d0bd0
    void Func_6d12d0(int a0, int a1); // 0x6d12d0
    void Func_6d13b0(int a0, int a1); // 0x6d13b0
    void Func_6d2270(); // 0x6d2270
    void Func_6dc760(void* a0); // 0x6dc760
    void Func_6dd820(); // 0x6dd820
    void Func_6de070(); // 0x6de070
    void Func_6de170(); // 0x6de170
    void Func_6deb10(float a0, float a1); // 0x6deb10
    void Func_6df9f0(int a0, char a1); // 0x6df9f0
    void Func_6dfb70(int a0, char a1); // 0x6dfb70
    void Func_6e28b0(); // 0x6e28b0

    char field_5a0[0x18];        // +0x5a0 saved by 0x5f04e0 / 0x5ee450 as 0x18 bytes
    char pad_5b8[0x678 - 0x5b8];
    int field_678;               // +0x678 (CQuadBike)
    int field_67c;               // +0x67c (CQuadBike)
    char pad_680[0x69c - 0x680];
    void* field_69c;             // +0x69c a frame (model 0x220: the ped attached to it follows its LTM, 0x5fbad0)
    char pad_6a0[0x838 - 0x6a0];
    float field_838[4];          // +0x838 per wheel (CMonsterTruck)
    char pad_848[0x888 - 0x848];
    float field_888[4];          // +0x888 per wheel (CMonsterTruck)
    char pad_898[0x8e8 - 0x898];
    CEntity* field_8e8[4];       // +0x8e8 an entity per wheel (0x413790 looks one up)
    char pad_8f8[0x960 - 0x8f8];
    unsigned char field_960;     // +0x960 (0x4b7910, like CBike +0x804)
    char pad_961[0x988 - 0x961];
};
typedef char CAutomobile_size_check[sizeof(CAutomobile) == 0x988 ? 1 : -1]; // CHeli / CPlane / CQuadBike / CMonsterTruck / CTrailer fields start at +0x988
