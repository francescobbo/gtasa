#pragma once
// CVehicle (split out of Placeable.h). Conventions: see Placeable.h.
#include "Physical.h"
void VehicleDelete_71d2e0(void* p); // 0x71d2e0 (the vehicle pool's delete)

class CVehicle : public CPhysical { // vtable 0x8bd82c
public:
    void ClearVehicleTexture_70b120(); // 0x70b120
    bool DriverMatchesModel_70bcf0(int model); // 0x70bcf0
    bool Func_70bf10(); // 0x70bf10
    bool Func_70c730(); // 0x70c730
    void RemoveUpgradesAtSlot_70d7d0(int slot); // 0x70d7d0
    void Func_70dd60(int index, bool enable); // 0x70dd60
    int Func_70e170(); // 0x70e170
    void Func_70c870(void* frame, int variant); // 0x70c870
    void Func_70dd90(unsigned char value); // 0x70dd90
    void Func_70deb0(); // 0x70deb0
    void Func_70def0(); // 0x70def0
    CEntity* Func_70df40(); // 0x70df40
    void Func_70df80(float value); // 0x70df80
    float Func_70e070(); // 0x70e070
    bool PassengerMatchesModel_70bc90(int model); // 0x70bc90
    CVehicle(unsigned char createdBy); // 0x710170
    bool Func_70b3a0(CPed* p);          // 0x70b3a0
    void Func_70b4e0(CPed* p, int seat); // 0x70b4e0
    void Func_70d1d0(unsigned char n);   // 0x70d1d0
    void Func_70b6c0(CPed* p);          // 0x70b6c0
    bool Func_70c4c0();                 // 0x70c4c0
    void Func_70c650();                 // 0x70c650 the +0x4a8 alarm / lock state step ("GA_12" garage message)
    bool Func_70f710();                 // 0x70f710
    bool Func_70be30();                 // 0x70be30
    void Func_70bf30();                 // 0x70bf30
    void Func_70c310();                 // 0x70c310
    void Func_70cb20();                 // 0x70cb20
    void Func_70cb80();                 // 0x70cb80
    bool Func_7124a0();                 // 0x7124a0
    bool Func_70be70();                 // 0x70be70
    bool Func_450e40();                 // 0x450e40
    int Func_70b040();                  // 0x70b040
    void Func_712740(int a0, float a1, float a2, float a3, float a4); // 0x712740
    void UpdateComponentTilt(void* frame, float heightA, float heightB, CVector anchor, bool flip); // 0x715cf0
    virtual ~CVehicle();
    virtual void SetModelIndex(int id); // 0x710b50
    virtual void DeleteRwObject(); // 0x7104a0
    virtual void GetCollisionFlags(int a0, int a1, int a2, int a3, int a4, int a5); // 0x7106a0 (name from behaviour)
    virtual unsigned char GetCollisionSubSteps(int a0, int a1); // 0x70ad60 (name from behaviour)
    virtual void PreRender(); // 0x7104f0 (name from behaviour)
    virtual void Render(); // 0x70ad10 (name from behaviour)
    virtual bool SetupLighting(); // 0x56a020 (name from behaviour)
    virtual void RemoveLighting(int a0); // 0x569410 (name from behaviour)
    virtual void MarkForRemoval(); // 0x6d4190 (name from behaviour)
    virtual void Vfunc23(int a0); // 0x6f1060
    virtual void Vfunc24(int a0); // 0x705740
    virtual void Vfunc25(int a0, int a1); // 0x705750
    virtual bool Vfunc26(int a0); // 0x705760
    virtual void Vfunc27(int a0, int a1, int a2, int a3, int a4); // 0x6e3f60
    virtual void Vfunc28(int a0, int a1, int a2, int a3, int a4); // 0x70fa00
    virtual float Vfunc29(int a0); // 0x6e3f70
    virtual float Vfunc30(int a0); // 0x70f9f0
    virtual bool Vfunc31(int a0); // 0x6f10b0
    virtual bool Vfunc32(int a0); // 0x6f1070
    virtual bool Vfunc33(int a0); // 0x6f10c0
    virtual bool Vfunc34(int a0); // 0x6f1080
    virtual bool Vfunc35(int a0); // 0x6f10d0
    virtual bool Vfunc36(int a0); // 0x6f1090
    virtual bool Vfunc37(int a0); // 0x6f10e0
    virtual bool Vfunc38(int a0); // 0x6f10a0
    virtual bool Vfunc39(); // 0x6e3f80
    virtual void Vfunc40(int a0); // 0x6f10f0
    virtual void Vfunc41(int a0, int a1); // 0x705770
    virtual void Vfunc42(int a0, int a1, int a2, int a3); // 0x6e3f90
    virtual bool Vfunc43(int a0); // 0x6f1100
    virtual bool Vfunc44(int a0, int a1); // 0x6f1110
    virtual bool Vfunc45(int a0, int a1); // 0x6f1120
    virtual void Vfunc46(int a0, int a1); // 0x719710
    virtual void* Vfunc47(); // 0x6d4180
    virtual void Vfunc48(); // 0x6f1130
    virtual void Vfunc49(int a0, int a1); // 0x6e3fa0
    virtual void Vfunc50(); // 0x6f1140
    virtual void Vfunc51(); // 0x6f1150
    virtual void Vfunc52(); // 0x6f1160
    virtual float Vfunc53(); // 0x6f21c0
    virtual void Vfunc54(); // 0x6f1170
    virtual int Vfunc55(); // 0x6f1180
    virtual void Vfunc56(int a0, int a1, int a2, int a3, int a4, int a5); // 0x6f1190
    virtual bool Vfunc57(int a0); // 0x70bff0 (returns al)
    virtual bool Vfunc58(int a0); // 0x70c130 (returns al)
    virtual bool Vfunc59(int a0, int a1, int a2); // 0x719df0 (returns al)
    virtual bool Vfunc60(int a0, int a1, int a2); // 0x719e60 (returns al)
    virtual bool Vfunc61(int a0, int a1); // 0x6e3fc0
    virtual bool Vfunc62(); // 0x6e3fd0
    virtual float Vfunc63(int a0); // 0x70dfb0
    virtual void Vfunc64(); // 0x5f0470
    virtual void Vfunc65(); // 0x5ee3e0
    void RemovePassenger(char* ped);   // 0x70b630  (from unit_47a1b1.cpp)
    void Func_70b9a0(int a);           // 0x70b9a0  (from unit_47a1b1.cpp)
    void Func_70c480(int a);           // 0x70c480  (from unit_47a1b1.cpp)
    CVector* GetRight(CVector* out); // 0x41db90  (from unit_427520.cpp)
    CVector* GetForward(CVector* out);    // 0x41dbf0  (from unit_427520.cpp)
    void  Func_6d0130(int a);             // 0x6d0130  (from unit_427520.cpp)
    void  Func_71d740(int a);             // 0x71d740  (from unit_427520.cpp)
    int  Func_70a9c0();                // 0x70a9c0  (from unit_44a000.cpp)
    void Func_70aa60(int a);           // 0x70aa60  (from unit_44a000.cpp)
    char CanBeDeleted();             // 0x70b150  (from unit_47a1b1.cpp)
    bool Func_70b0a0(char* modelInfo); // 0x70b0a0  (from unit_70ad60.cpp)
    char Func_70bec0(CPed* ped); // 0x70bec0 (unwritten)  (from unit_6749a5.cpp)
    void AutomobileSetup(); // 0x6ddb50  (from unit_4224e0.cpp)
    void BikeSetup(); // 0x6edb00  (from unit_4224e0.cpp)
    bool Func_70d270(unsigned model, int slot, int* replaced); // 0x70d270  (from unit_70ad60.cpp)
    void* Func_70d6c0(char* model, char* attachment, void* parent, bool damaged); // 0x70d6c0  (from unit_70ad60.cpp)
    void* Func_70d8a0(char* model, void* parent, unsigned flags, bool damaged, bool keepFrame); // 0x70d8a0  (from unit_70ad60.cpp)
    void Func_70d9c0(int model, int node); // 0x70d9c0  (from unit_70ad60.cpp)
    void Func_719c90(int model, int node); // 0x719c90  (from unit_70ad60.cpp)
    bool Func_70bc60(CPed* ped); // 0x70bc60 ped is one of the passengers  (from unit_664260.cpp)
    bool Func_70bcd0(CPed* ped); // 0x70bcd0  (from unit_664260.cpp)
    void Func_70d1f0(int door);  // 0x70d1f0  (from unit_664260.cpp)
    void Func_70d210(int window); // 0x70d210  (from unit_66668a.cpp)
    void Func_70d240(int window); // 0x70d240  (from unit_66668a.cpp)
    bool Func_70ff60(CPed* ped);  // 0x70ff60  (from unit_66668a.cpp)
    void* SetUpDriver(int pedType, int a, int b);                // 0x70bab0  (from unit_4224e0.cpp)
    CPed* SetupPassenger(int seat, int pedType, int a, int b); // 0x70bb00  (from unit_4224e0.cpp)
    void Func_70ab20(); // 0x70ab20  (from unit_427520.cpp)
    void Func_70ffe0(int a); // 0x70ffe0  (from unit_443e60.cpp)
    void Func_71d8c0(); // 0x71d8c0  (from unit_44a000.cpp)
    char IsSphereTouchingVehicle(float x, float y, float z, float r); // 0x7125c0  (from unit_458e20.cpp)
    void Func_6ff9d0(); // 0x6ff9d0  (from unit_47a1b1.cpp)
    void Func_6ffa10(); // 0x6ffa10  (from unit_47a1b1.cpp)
    CPed* Func_70cbb0(); // 0x70cbb0  (from unit_47a1b1.cpp)
    void Func_70d1b0(unsigned char mask); // 0x70d1b0  (from unit_70ad60.cpp)
    void Func_70d1c0(int mask); // 0x70d1c0  (from unit_70ad60.cpp)
    void SetPosn(float x, float y, float z);     // 0x421d10  (from unit_6f3e47.cpp)
    void SetOrientation(float x, float y, float z); // 0x43bee0  (from unit_6f3e47.cpp)
    float Func_546c30();                         // 0x546c30  (from unit_6f3e47.cpp)
    void Func_70ab00(unsigned char a);           // 0x70ab00  (from unit_6f3e47.cpp)
    bool Func_70b260(CEntity* by, int weapon, char* out); // 0x70b260  (from unit_6cfae0.cpp)
    void Func_70f7b0(CPed* p);        // 0x70f7b0  (from unit_6cfae0.cpp)
    char Func_554450(char* other);    // 0x554450  (from unit_41b0e0.cpp)
    void Func_70c5b0(); // 0x70c5b0  (from unit_57c2e0.cpp)
};
