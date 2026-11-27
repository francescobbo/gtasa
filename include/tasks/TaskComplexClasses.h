#pragma once
// Task classes derived from CTaskComplex (RTTI names; vtable addresses in comments).
// One declaration per class, unified from the per-unit declarations of the bulk lifters
// (tools/lowhang). Members are only what matched code proves; slot names: see the base headers.
#include "Task.h"
#include "Referenced.h"
#include "Vector.h"
class CPed;
class CEntity;

class CTaskComplexArrestPed : public CTaskComplex { // vtable 0x8bbc9c
public:
    void* Vfunc10(void* p); // 0x6ba470
    void* Vfunc9(void* p); // 0x6be720
    void* Vfunc8(void* p); // 0x6be070
    bool Vfunc6(void* a, int b, void* c); // 0x6b8c80
    CTask* Clone(); // 0x6b9df0
    ~CTaskComplexArrestPed();
    int GetTaskType();
    char pad_c[0x4];
    CReferenced* field_10; // +0x10
};

class CTaskComplexAttractorPartnerWait : public CTaskComplex { // vtable 0x8b91f4
public:
    CTask* Clone(); // 0x659590
    ~CTaskComplexAttractorPartnerWait() {}
    CTaskComplexAttractorPartnerWait(char, int);
    int GetTaskType();
    void* Vfunc8(void* p);
    void* Vfunc10(void* p);
    void* Vfunc9(void*);
    char field_c; // +0xc
    char pad_d[0x3];
    int field_10; // +0x10
};

class CTaskComplexAvoidEntity : public CTaskComplex { // vtable 0x8bb0b4
public:
    ~CTaskComplexAvoidEntity();
    CTaskComplexAvoidEntity(int, int, int*); // 0x6941c0
    int GetTaskType();
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    int field_c; // +0xc
    int field_10; // +0x10
    char pad_14[0xc];
    int field_20; // +0x20
    char pad_24[0x2f];
    char field_53; // +0x53
};

class CTaskComplexAvoidOtherPedWhileWandering : public CTaskComplex { // vtable 0x8bb06c
public:
    CTaskComplexAvoidOtherPedWhileWandering(CReferenced* ped, CVector* target, int moveState); // 0x6939c0
    ~CTaskComplexAvoidOtherPedWhileWandering();
    CTask* Clone();                       // 0x696b30
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c); // 0x693b10
    void* Vfunc8(void* p);                // 0x693b70
    void* Vfunc9(void* p);                // 0x69f880
    void* Vfunc10(void* p);               // 0x69cc20
    void Func_693ad0(CPed* ped);          // 0x693ad0 ends its look-at
    void Func_693fe0(CPed* ped);          // 0x693fe0 starts a look-at towards the target
    void Func_693bd0(void* sphere, CPed** peds); // 0x693bd0 the sphere round the peds
    bool Func_69c9c0(CPed* ped, void* sphere, CPed** cands, CPed** group); // 0x69c9c0
    void Func_69ca60(CPed* ped, void* sphere); // 0x69ca60 the sphere round the peds in the way
    bool Func_69cb80(CPed* ped);          // 0x69cb80 a way round them (into field_28)
    CReferenced* field_c; // +0xc the ped to avoid
    CVector field_10;     // +0x10 the ped's position when the avoiding started
    CVector field_1c;     // +0x1c the target
    CVector field_28;     // +0x28 (the target again)
    CVector field_34;     // +0x34
    int field_40;         // +0x40
    int field_44;         // +0x44
    short field_48;       // +0x48
    char pad_4a[2];
    int field_4c;         // +0x4c
    int field_50;         // +0x50
    short field_54;       // +0x54
    char pad_56[2];
    int field_58;         // +0x58 move state
    unsigned char field_5c; // +0x5c flags (low 3 bits cleared by the ctor)
};

class CTaskComplexWander : public CTaskComplex { // vtable 0x8bb02c
public:
    CTaskComplexWander(int, char, char, float); // 0x699480
    ~CTaskComplexWander();                      // 0x693530
    int GetTaskType();
    CTask* Clone();
    void* Vfunc8(void*);                        // 0x69f210
    void* Vfunc9(void*);                        // 0x69f0e0
    void* Vfunc10(void*);                       // 0x69feb0
    virtual int Vfunc11() = 0;                  // a per-class constant (WanderFlee 0x682f00: 6)
    virtual void Vfunc12(void* ped) = 0;
    virtual void Vfunc13(void* ped);            // 0x6935b0 may turn the wander direction at a node
    virtual void Vfunc14(void* ped, unsigned char dir, int* prevNode, int* curNode, unsigned char* outDir); // 0x6936e0
};

class CTaskComplexWanderCop : public CTaskComplexWander { // vtable 0x8a3584
public:
    CTaskComplexWanderCop(int moveState, unsigned char dir);
    ~CTaskComplexWanderCop() { if (field_28) delete field_28; }
    CTask* Clone(); // 0x4656c0
    void* Vfunc8(void* ped); // 0x69fab0
    void* Vfunc9(void* ped); // 0x69f9a0
    void* Vfunc10(void* ped); // 0x6a0090
    int Vfunc11(); // 0x465760
    void Vfunc12(void* ped); // 0x69a2a0

    char pad_c[0x1c]; // +0xc, CTaskComplexWander fields stored by its constructor
    CTask* field_28; // +0x28, owned
    int field_2c;   // +0x2c
    int field_30;   // +0x30
    char field_34;  // +0x34 (+0x2c-+0x35 and +0x44-+0x4d look like timers: start, length, set, reset)
    char field_35;  // +0x35
    int field_38;   // +0x38
    int field_3c;   // +0x3c
    int field_40;   // +0x40
    int field_44;   // +0x44
    int field_48;   // +0x48
    char field_4c;  // +0x4c
    char field_4d;  // +0x4d
};
typedef char CTaskComplexWanderCop_size_check[sizeof(CTaskComplexWanderCop) == 0x50 ? 1 : -1];

class CTaskComplexBeCop : public CTaskComplexWanderCop { // vtable 0x8a3cec
public:
    CTaskComplexBeCop(int moveState, unsigned char dir, CTask* sub); // 0x49f280 (sub: owned, field_28)
    CTask* Clone(); // 0x49f350
    int GetTaskType();
};

class CTaskComplexBeInCouple : public CTaskComplex { // vtable 0x8bb9cc
public:
    void* Vfunc10(void* p); // 0x6b1230
    void* Vfunc9(void* p); // 0x6afca0
    void* Vfunc8(void* p); // 0x6b10c0
    bool Vfunc6(void* a, int b, void* c); // 0x6b1000
    CTask* Clone(); // 0x6aff00
    CTaskComplexBeInCouple(CReferenced* partner, char a, char b, char c, float r); // 0x6afbb0
    ~CTaskComplexBeInCouple();
    int GetTaskType();
    char pad_c[0x4];
    CReferenced* field_10; // +0x10 the partner
    char field_14, field_15, field_16; // +0x14 (see 0x6b1230)
    char pad_17;
    float field_18;       // +0x18
    char field_1c;        // +0x1c
};
typedef char CTaskComplexBeInCouple_size_check[sizeof(CTaskComplexBeInCouple) == 0x20 ? 1 : -1];

class CTaskComplexBeInGroup : public CTaskComplex { // vtable 0x8b9194
public:
    ~CTaskComplexBeInGroup() {}
    CTaskComplexBeInGroup(int, char);
    int GetTaskType();
    CTask* Clone();                        // 0x659490
    bool Vfunc6(void* a, int b, void* c);  // 0x6552b0
    void* Vfunc8(void* p);                 // 0x655340
    void* Vfunc9(void* p);                 // 0x6553b0
    void Func_6554d0(void*); // 0x6554d0
    void* Func_655420(void*); // 0x655420
    void* Vfunc10(void*);
    int field_c; // +0xc
    char field_10; // +0x10
    char pad_11[0x3];
    int field_14; // +0x14
    int field_18; // +0x18
    int field_1c; // +0x1c
    int field_20; // +0x20
    int field_24; // +0x24
};

class CTaskComplexBeStill : public CTaskComplex { // vtable 0x8b746c
public:
    CTaskComplexBeStill();
    ~CTaskComplexBeStill() {}
    int GetTaskType();
    CTask* Clone();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void* p);
};

class CTaskComplexCarDrive : public CTaskComplex { // vtable 0x8b993c
public:
    CTaskComplexCarDrive() {}
    CTaskComplexCarDrive(CReferenced* veh, float speed, int a, int style); // 0x660150
    ~CTaskComplexCarDrive();    // 0x660240 (fields at +0xc.., see CTaskComplexCarDriveWander)
    CTask* Clone();             // 0x661970
    int GetTaskType();
    void* Vfunc8(void*);        // 0x669c50
    void* Vfunc9(void*);        // 0x669f60
    void* Vfunc10(void*);       // 0x66a0a0
    virtual void Vfunc11();            // 0x6602e0 saves the vehicle's driving bytes (+0x1d..+0x1f, +0x20 = 1)
    virtual void* Vfunc12(void* ped);  // 0x667990 (0)
    virtual void* Vfunc13(void* ped);  // 0x6602d0 field_8
    CTask* Func_667710(int type, class CPed* ped); // 0x667710 the subtask for a task type
};

class CTaskComplexCarDriveMission : public CTaskComplexCarDrive { // vtable 0x8b99b4
public:
    CTaskComplexCarDriveMission(int, int, int, int, float); // 0x6604a0
    CTask* Clone();
    int GetTaskType();
    void Vfunc11(); // 0x6605b0
};

class CTaskComplexCarDriveMissionFleeScene : public CTaskComplexCarDriveMission { // vtable 0x8a54c0
public:
    CTaskComplexCarDriveMissionFleeScene(int a0) : CTaskComplexCarDriveMission(a0, 0, 1, 2, 40.0f) {} // inline: rebuilt from the copy in Vfunc1
    int GetTaskType();
    CTask* Clone();
    int field_c; // +0xc
    char pad_10[0x1b];
    char field_2b; // +0x2b
};

class CTaskComplexCarDriveMissionKillPed : public CTaskComplexCarDriveMission { // vtable 0x8a54fc
public:
    CTaskComplexCarDriveMissionKillPed(int a0, int a1) : CTaskComplexCarDriveMission(a0, a1, 54, 3, 40.0f) {} // inline: rebuilt from the copy in Vfunc1
    int GetTaskType();
    CTask* Clone();
    int field_c; // +0xc
    char pad_10[0x14];
    int field_24; // +0x24
    char pad_28[0x3];
    char field_2b; // +0x2b
};

class CTaskComplexCarDriveWander : public CTaskComplexCarDrive { // vtable 0x8b9978 (0x24 bytes)
public:
    CTaskComplexCarDriveWander(CReferenced* veh, int style, float speed); // 0x660310
    ~CTaskComplexCarDriveWander() {}
    CTask* Clone();             // 0x661a20
    int GetTaskType();
    void Vfunc11();             // 0x6603b0
    void* Vfunc12(void* ped);   // 0x6679d0 the ped type's wander task (0x69ece0)
    CReferenced* field_c; // +0xc the vehicle
    float field_10;       // +0x10 speed
    int field_14;         // +0x14 -1
    int field_18;         // +0x18
    char field_1c;        // +0x1c 1
    unsigned char field_1d, field_1e, field_1f; // +0x1d vehicle bytes +0x3b9, +0x3ba, +0x3d0 (saved)
    char field_20;        // +0x20 the bytes were saved
    char pad_21[3];
};

class CTaskComplexCarSlowBeDraggedOut : public CTaskComplex { // vtable 0x8b9ffc
public:
    CTaskComplexCarSlowBeDraggedOut(CReferenced* a0, int a1, char a2) { field_c = a0; field_10 = a1; field_14 = a2; field_18 = 0; if (field_c) field_c->AddReference(&field_c); } // inline: rebuilt from the copy in Vfunc1
    int GetTaskType();
    void* Vfunc10(void* p);
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    CReferenced* field_c; // +0xc
    int field_10; // +0x10
    char field_14; // +0x14
    char pad_15[0x3];
    int field_18; // +0x18
};

class CTaskComplexCarSlowBeDraggedOutAndStandUp : public CTaskComplex { // vtable 0x8ba02c
public:
    CTaskComplexCarSlowBeDraggedOutAndStandUp(CReferenced* veh, int door); // 0x66d760
    void* Vfunc9(void* p); // 0x66db50
    void* Vfunc8(void* p); // 0x66da30
    bool Vfunc6(void* a, int b, void* c); // 0x66d830
    CTask* Clone(); // 0x66f690
    ~CTaskComplexCarSlowBeDraggedOutAndStandUp();
    int GetTaskType();
    void* Vfunc10(void* p);
    CReferenced* field_c; // +0xc
    int field_10;         // +0x10 door
};

class CTaskComplexChat : public CTaskComplex { // vtable 0x8bb93c
public:
    void* Vfunc10(void* p); // 0x6af4f0
    void* Vfunc9(void* p); // 0x6af270
    CTask* Clone(); // 0x6af1b0
    CTaskComplexChat(char first, CReferenced* partner, int a, short line); // 0x6af0c0
    ~CTaskComplexChat();
    int GetTaskType();
    void* Vfunc8(void* p);
    char field_c;          // +0xc this ped speaks (else a stand still)
    char pad_d[3];
    CReferenced* field_10; // +0x10 the partner
    int field_14;          // +0x14 (the partner task's +0x5b)
    short field_18;        // +0x18 speech line (-1 none)
    char field_1a;         // +0x1a done
    char pad_1b;
    int field_1c;          // +0x1c frames since silent
};
typedef char CTaskComplexChat_size_check[sizeof(CTaskComplexChat) == 0x20 ? 1 : -1];

class CTaskComplexJump : public CTaskComplex { // vtable 0x8bb7bc
public:
    bool Vfunc6(void* a, int b, void* c); // 0x6a57b0
    ~CTaskComplexJump() {}
    CTaskComplexJump(int); // 0x6a5760
    CTask* Clone();
    int GetTaskType();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    int field_c; // +0xc
    char field_10; // +0x10
    char pad_11[0x2];
    char field_13; // +0x13
};

class CTaskComplexClimb : public CTaskComplexJump { // vtable 0x8a3758
public:
    CTaskComplexClimb() : CTaskComplexJump(1) {} // inline: rebuilt from the copy in Vfunc1
    int GetTaskType();
    CTask* Clone();
};

class CTaskComplexCopInCar : public CTaskComplex { // vtable 0x8bbd2c
public:
    ~CTaskComplexCopInCar();
    CTaskComplexCopInCar(int, int, int, unsigned char); // 0x6b97e0
    int GetTaskType();
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    int field_c; // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
    char pad_18[0x18];
    unsigned char field_30_b0 : 1; // +0x30
    unsigned char : 7;
};

class CTaskComplexCrossRoadLookAndAchieveHeading : public CTaskComplex { // vtable 0x8b8f1c
public:
    CTask* Clone(); // 0x658ae0
    ~CTaskComplexCrossRoadLookAndAchieveHeading() {}
    CTaskComplexCrossRoadLookAndAchieveHeading(int, float);
    int GetTaskType();
    void* Vfunc10(void* p);
    bool Vfunc6(void*, int, void*);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    int field_c; // +0xc
    float field_10; // +0x10
};

class CTaskComplexDestroyCar : public CTaskComplex { // vtable 0x8b87b8
public:
    void* Vfunc10(void* p); // 0x649620
    void* Vfunc9(void* p); // 0x64f4e0
    void* Vfunc8(void* p); // 0x64f320
    bool Vfunc6(void* a, int b, void* c); // 0x641c40
    CTask* Clone(); // 0x6435e0
    ~CTaskComplexDestroyCar();
    int GetTaskType();
    char pad_c[0x4];
    CReferenced* field_10; // +0x10
};

class CTaskComplexDestroyCarArmed : public CTaskComplex { // vtable 0x8b881c
public:
    ~CTaskComplexDestroyCarArmed();
    CTaskComplexDestroyCarArmed(int, int, int, int); // 0x641f30
    int GetTaskType();
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    char pad_c[0x4];
    int field_10; // +0x10
    char pad_14[0x44];
    int field_58; // +0x58
    int field_5c; // +0x5c
    int field_60; // +0x60
};

class CTaskComplexDestroyCarMelee : public CTaskComplex { // vtable 0x8b87e8
public:
    void* Vfunc10(void* p); // 0x64fa50
    void* Vfunc9(void* p); // 0x64f610
    void* Vfunc8(void* p); // 0x64f850
    bool Vfunc6(void* a, int b, void* c); // 0x641dc0
    CTask* Clone(); // 0x643670
    ~CTaskComplexDestroyCarMelee();
    int GetTaskType();
    char pad_c[0x4];
    CReferenced* field_10; // +0x10
};

class CTaskComplexDie : public CTaskComplex { // vtable 0x8b8d64
public:
    void* Vfunc9(void* p); // 0x6525d0
    void* Vfunc8(void* p); // 0x6524e0
    bool Vfunc6(void* a, int b, void* c); // 0x6523a0
    CTask* Clone(); // 0x658610
    ~CTaskComplexDie() {}
    CTaskComplexDie(int, int, int, float, float, unsigned char, unsigned char, int, unsigned char);
    int GetTaskType();
    void* Vfunc10(void* p);
    void* Func_652310(int a0, int a1, int a2, float a3, float a4, unsigned char a5, unsigned char a6, int a7, unsigned char a8); // 0x652310  (from unit_4724f0.cpp)
    int field_c; // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
    float field_18; // +0x18
    float field_1c; // +0x1c
    int field_20; // +0x20
    int field_24; // +0x24
};

class CTaskComplexDieInCar : public CTaskComplex { // vtable 0x8b8ce4
public:
    int GetTaskType();
};

class CTaskComplexEvasiveDiveAndGetUp : public CTaskComplex { // vtable 0x8ba364
public:
    void* Vfunc9(void* p); // 0x67cc00
    void* Vfunc8(void* p); // 0x67cad0
    bool Vfunc6(void* a, int b, void* c); // 0x679d30
    CTask* Clone(); // 0x67c130
    ~CTaskComplexEvasiveDiveAndGetUp();
    int GetTaskType();
    void* Vfunc10(void* p);
    CTaskComplexEvasiveDiveAndGetUp(CReferenced* e, int side, CVector* dir, bool getUp); // 0x679c40
    CTask* CreateSubTask(int type); // 0x679e50
    CReferenced* field_c; // +0xc
    int field_10;         // +0x10
    CVector field_14;     // +0x14
    bool field_20;        // +0x20
    bool field_21;        // +0x21 (0 in the ctor)
};

class CTaskComplexDiveFromAttachedEntityAndGetUp : public CTaskComplexEvasiveDiveAndGetUp { // vtable 0x8a3c10
public:
    void* Vfunc8(void* p);
    void* Vfunc9(void* p);
    int GetTaskType();
    void* Vfunc10(void* p);
};

class CTaskComplexEnterCar : public CTaskComplex { // vtable 0x8b96c0 (abstract: Clone, GetTaskType)
public:
    CTaskComplexEnterCar() {}
    CTaskComplexEnterCar(CReferenced* veh, bool a, bool b, bool c, bool d); // 0x65da60 a..d: flag bits 0..3 at +0x10
    ~CTaskComplexEnterCar();                // 0x661d60 (deleting: 0x668350)
    bool Vfunc6(void* a, int b, void* c);   // 0x65dfd0
    void* Vfunc8(void* p);                  // 0x662780
    void* Vfunc9(void* p);                  // 0x668380
    void* Vfunc10(void* p);                 // 0x65e130
    virtual void* Vfunc11(void* p);         // 0x663770
    CTask* CreateSubTask(int type, CPed* ped); // 0x661df0
    int Func_65e410();            // 0x65e410 10 when entering as driver by door 8, else 0
    void Func_65e430(CPed* ped);  // 0x65e430 marks the door(s) in use (vehicle +0x486, +0x485 count)
    void Func_65e4a0(CPed* ped);  // 0x65e4a0 keeps / clears the vehicle's +0x3d0
    void Func_65e510(CPed* ped);  // 0x65e510 ped flag +0x1c bit 0 off, aborts the 0x61d440(1) task
    void Func_65e550(CPed* ped);  // 0x65e550 +0x38: a new drive target to the door
    void Func_65dbc0(CPed* ped, float dist, float* pitch, float* heading, float* ud, float* lr); // 0x65dbc0 camera steering while entering
    CReferenced* Func_65df20();   // 0x65df20 the vehicle while the subtask is one of the getting-in ones, else 0
    CVector Func_65db50();        // 0x65db50 door position: +0x2c once a door is chosen, else a 0x320 subtask's +0x38, else 0
    CReferenced* field_c;   // +0xc the vehicle
    unsigned char flag_10_0 : 1, flag_10_1 : 1, flag_10_2 : 1, flag_10_3 : 1; // +0x10
    char pad_11[3];
    int field_14, field_18, field_1c, field_20; // +0x14..+0x20
    int field_24;           // +0x24 6
    short field_28;         // +0x28
    char pad_2a[0x38 - 0x2a];
    int field_38;           // +0x38
    char field_3c;          // +0x3c
    char pad_3d[3];
    int field_40;           // +0x40
    char field_44;          // +0x44
    char pad_45[3];
    float field_48;         // +0x48
};

class CTaskComplexDragPedFromCar : public CTaskComplexEnterCar { // vtable 0x8b9b9c
public:
    int GetTaskType();
};

class CTaskComplexDriveFireTruck : public CTaskComplex { // vtable 0x8ba694
public:
    void* Vfunc10(void* p); // 0x682d60
    void* Vfunc9(void* p); // 0x682c40
    void* Vfunc8(void* p); // 0x682b50
    CTask* Clone(); // 0x680eb0
    ~CTaskComplexDriveFireTruck();
    int GetTaskType();
    CReferenced* field_c; // +0xc
    char pad_10[0x4];
    CReferenced* field_14; // +0x14
};

class CTaskComplexDrivePointRoute : public CTaskComplex { // vtable 0x8b9c44
public:
    ~CTaskComplexDrivePointRoute();
    CTaskComplexDrivePointRoute(int, int, float, int, int, float, int); // 0x667c00
    void* Vfunc10(void* p);
    int GetTaskType();
    CTask* Clone();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    int field_c; // +0xc
    int field_10; // +0x10
    float field_14; // +0x14
    int field_18; // +0x18
    int field_1c; // +0x1c
    float field_20; // +0x20
    int field_24; // +0x24
    char pad_28[0x3];
    char field_2b; // +0x2b
};

class CTaskComplexDriveToPoint : public CTaskComplexCarDrive { // vtable 0x8b99f0
public:
    // fields (+0x24 target, +0x30 mode, +0x34 radius, +0x38 done) are reached through casts
    CTaskComplexDriveToPoint(CReferenced* veh, CVector* target, float speed, int mode, int a, float radius, int style); // 0x6606b0
    CTask* Clone();            // 0x661b40
    ~CTaskComplexDriveToPoint() {} // 0x667a60 (deleting)
    int GetTaskType();
    void Vfunc11();            // 0x6607f0
    void* Vfunc12(void* ped);  // 0x660770
    void* Vfunc13(void* ped);  // 0x66a300
    bool Func_667a90(void* ped, CEntity** list, int count); // 0x667a90 an entity of the list near the target, close to the ped's vehicle
    bool Func_66a130(void* ped); // 0x66a130 the ped is within 6 of the target and a scanned ped / vehicle is in the way (0x667a90)
    char pad_c[0x30]; // +0xc (size 0x3c: Clone 0x661b40)
};
typedef char CTaskComplexDriveToPoint_size_check[sizeof(CTaskComplexDriveToPoint) == 0x3c ? 1 : -1];

class CTaskComplexEnterAnyCarAsDriver : public CTaskComplex { // vtable 0x8b9a2c
public:
    ~CTaskComplexEnterAnyCarAsDriver() {}
    CTaskComplexEnterAnyCarAsDriver();
    int GetTaskType();
    void* Vfunc8(void* p);
    void* Vfunc10(void* p);
    CTask* Clone();
    void* Vfunc9(void*);
};

class CTaskComplexEnterBoatAsDriver : public CTaskComplex { // vtable 0x8b97b8
public:
    CTaskComplexEnterBoatAsDriver(CReferenced* veh); // 0x65ee00 (0x10)
    void* Vfunc9(void* p); // 0x664fb0
    void* Vfunc8(void* p); // 0x664ed0
    CTask* Clone(); // 0x6614c0
    ~CTaskComplexEnterBoatAsDriver();
    int GetTaskType();
    void* Vfunc10(void* p);
    CReferenced* field_c; // +0xc
};

class CTaskComplexEnterCarAsDriver : public CTaskComplexEnterCar { // vtable 0x8b9acc
public:
    CTaskComplexEnterCarAsDriver(CReferenced* veh); // 0x664120
    CTask* Clone(); // 0x668090
    char pad_4c[0x50 - 0x4c]; // 0x50 bytes (new in 0x668090)
    int GetTaskType();
};

class CTaskComplexEnterCarAsDriverTimed : public CTaskComplex { // vtable 0x8b96f8
public:
    void* Vfunc10(void* p); // 0x65e740
    void* Vfunc9(void* p); // 0x664460
    bool Vfunc6(void* a, int b, void* c); // 0x65e6d0
    void Vfunc5(void* p); // 0x65e840
    CTask* Clone(); // 0x661230
    ~CTaskComplexEnterCarAsDriverTimed();
    int GetTaskType();
    void* Vfunc8(void* p);
    CReferenced* field_c; // +0xc
};

class CTaskComplexEnterCarAsPassenger : public CTaskComplexEnterCar { // vtable 0x8b9b00
public:
    CTaskComplexEnterCarAsPassenger(CReferenced* veh, int a1, bool a2); // 0x664170 a1 at +0x1c
    CTask* Clone(); // 0x668100
    char pad_4c[0x50 - 0x4c]; // 0x50 bytes (new in 0x668100)
    int GetTaskType();
};

class CTaskComplexEnterCarAsPassengerTimed : public CTaskComplex { // vtable 0x8b9728
public:
    void* Vfunc10(void* p); // 0x65e9d0
    void* Vfunc9(void* p); // 0x664560
    bool Vfunc6(void* a, int b, void* c); // 0x65e960
    void Vfunc5(void* p); // 0x65eb10
    CTask* Clone(); // 0x6612d0
    ~CTaskComplexEnterCarAsPassengerTimed();
    int GetTaskType();
    void* Vfunc8(void* p);
    CReferenced* field_c; // +0xc
};

class CTaskComplexEnterCarAsPassengerWait : public CTaskComplex { // vtable 0x8b9758
public:
    void* Vfunc10(void* p); // 0x664690
    void* Vfunc9(void* p); // 0x668920
    void* Vfunc8(void* p); // 0x6687d0
    CTask* Clone(); // 0x661390
    ~CTaskComplexEnterCarAsPassengerWait();
    int GetTaskType();
    CReferenced* field_c; // +0xc
    CReferenced* field_10; // +0x10
};

class CTaskComplexEvasiveCower : public CTaskComplex { // vtable 0x8ba4d4
public:
    CTaskComplexEvasiveCower(CReferenced* entity, CVector* direction); // 0x67bb50
    CTask* CreateSubTask(int type); // 0x67bc60
    void* Vfunc9(void* p); // 0x67bde0
    void* Vfunc8(void* p); // 0x67bda0
    CTask* Clone(); // 0x67c570
    ~CTaskComplexEvasiveCower();
    int GetTaskType();
    void* Vfunc10(void* p);
    CVector field_c; // +0xc
    CReferenced* field_18; // +0x18
};

class CTaskComplexEvasiveStep : public CTaskComplex { // vtable 0x8ba30c
public:
    CTaskComplexEvasiveStep(CReferenced* e, CVector* pos); // 0x6797b0
    ~CTaskComplexEvasiveStep();
    CTask* CreateSubTask(int type); // 0x6798c0
    CTask* Clone();         // 0x67c020
    int GetTaskType();
    void* Vfunc8(void* p);  // 0x6799f0
    void* Vfunc9(void* p);  // 0x679a30
    void* Vfunc10(void* p);
    CVector field_c;       // +0xc
    CReferenced* field_18; // +0x18
};

class CTaskComplexExtinguishFireOnFoot : public CTaskComplex { // vtable 0x8ba72c
public:
    int GetTaskType();
    void* Vfunc10(void* p);
};

class CTaskComplexExtinguishFires : public CTaskComplex { // vtable 0x8bc128
public:
    ~CTaskComplexExtinguishFires() {}
    CTaskComplexExtinguishFires();
    int GetTaskType();
    CTask* Clone();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    int field_c; // +0xc
};

class CTaskComplexFacial : public CTaskComplex { // vtable 0x8bbde8
public:
    CTaskComplexFacial(); // 0x6beee0
    ~CTaskComplexFacial() {}
    int GetTaskType();
    CTask* Clone();
    bool Vfunc6(void*, int, void*); // 0x6bef60
    void* Vfunc8(void*);            // 0x6bef90
    void* Vfunc9(void*);            // 0x6bf140
    void* Vfunc10(void*);
    char field_c;  // +0xc
    char field_d;  // +0xd
    char field_e;  // +0xe
    char pad_f;
    int field_10;  // +0x10 a requested facial type (-1: none)
    int field_14;  // +0x14 its duration
    int field_18;  // +0x18
    char pad_1c[0x3];
    char field_1f; // +0x1f
};

class CTaskComplexFallAndGetUp : public CTaskComplex { // vtable 0x8bb674
public:
    CTask* Clone(); // 0x6a7de0
    ~CTaskComplexFallAndGetUp() {}
    CTaskComplexFallAndGetUp(int, int, int);
    int GetTaskType();
    void* Vfunc10(void* p);
    bool Vfunc6(void*, int, void*);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    int field_c; // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
};

class CTaskComplexFallAndStayDown : public CTaskComplex { // vtable 0x8bb6a4
public:
    CTask* Clone(); // 0x6a7e50
    ~CTaskComplexFallAndStayDown() {}
    CTaskComplexFallAndStayDown(int, int);
    int GetTaskType();
    void* Vfunc10(void* p);
    void* Vfunc8(void*);
    bool Vfunc6(void*, int, void*);
    void* Vfunc9(void*);
    int field_c; // +0xc
    int field_10; // +0x10
};

class CTaskComplexFallToDeath : public CTaskComplex { // vtable 0x8bb754
public:
    CTaskComplexFallToDeath(unsigned char, int*, unsigned char, unsigned char); // 0x6a47e0
    int GetTaskType();
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    int field_c; // +0xc
    char pad_10[0x10];
    unsigned char field_20; // +0x20
    unsigned char : 3;
    unsigned char field_21_b3 : 1; // +0x21
    unsigned char field_21_b4 : 1; // +0x21
    unsigned char : 3;
};

class CTaskComplexSmartFleeEntity : public CTaskComplex { // vtable 0x8ba8c8
public:
    CTaskComplexSmartFleeEntity(CReferenced* e, bool a1, float a2, int a3, int a4, float a5); // 0x6842c0
    ~CTaskComplexSmartFleeEntity();
    CTask* Clone();         // 0x684ec0
    int GetTaskType();
    void* Vfunc8(void* p);  // 0x684510
    void* Vfunc9(void* p);  // 0x684570
    void* Vfunc10(void* p); // 0x684610
    CTask* CreateSubTask(int type); // 0x6843c0
    CReferenced* field_c; // +0xc the entity fled from (referenced)
    CVector field_10;     // +0x10 its position when last checked
    int field_1c;         // +0x1c
    float field_20;       // +0x20
    char field_24;        // +0x24
    char pad_25[3];
    int field_28;         // +0x28 timer interval (ms)
    float field_2c;       // +0x2c
    int field_30;         // +0x30 7 in the ctor
    int field_34;         // +0x34 timer start
    int field_38;         // +0x38 timer interval
    char field_3c;        // +0x3c timer started
    char field_3d;        // +0x3d timer to restart
};

class CTaskComplexFleeAnyMeans : public CTaskComplexSmartFleeEntity { // vtable 0x8ba93c
public:
    int GetTaskType();
};

class CTaskComplexFleeEntity : public CTaskComplex { // vtable 0x8ba844
public:
    void* Vfunc10(void* p); // 0x6837b0
    void* Vfunc9(void* p); // 0x6836a0
    CTask* Clone(); // 0x684d70
    ~CTaskComplexFleeEntity();
    int GetTaskType();
    void* Vfunc8(void*);
    int field_c; // +0xc
};

class CTaskComplexFleePoint : public CTaskComplex { // vtable 0x8ba804
public:
    int GetTaskType();
};

class CTaskComplexFleeShooting : public CTaskComplexSmartFleeEntity { // vtable 0x8ba90c
public:
    int GetTaskType();
    void* Func_684510(void*); // 0x684510
    void* Vfunc8(void*);
};

class CTaskComplexFollowLeaderAnyMeans : public CTaskComplex { // vtable 0x8bbfa0
public:
    void* Vfunc10(void* p); // 0x6c5c20
    void* Vfunc9(void* p); // 0x6c5ba0
    void* Vfunc8(void* p); // 0x6c59d0
    CTaskComplexFollowLeaderAnyMeans(class CPedGroup* group, CReferenced* leader, const CVector& offset); // 0x6c31c0
    CTask* Clone(); // 0x6c3fc0
    ~CTaskComplexFollowLeaderAnyMeans();
    int GetTaskType();
    class CPedGroup* field_c; // +0xc
    CReferenced* field_10; // +0x10 the leader (a ped)
    CVector field_14;      // +0x14 offset from the leader
};

class CTaskComplexFollowLeaderInFormation : public CTaskComplex { // vtable 0x8bbf70
public:
    void* Vfunc10(void* p); // 0x6c55a0
    void* Vfunc9(void* p); // 0x6c5440
    void* Vfunc8(void* p); // 0x6c5250
    CTaskComplexFollowLeaderInFormation(class CPedGroup* group, CReferenced* leader, const CVector& offset, float dist); // 0x6c30d0
    CTask* Clone(); // 0x6c3f10
    ~CTaskComplexFollowLeaderInFormation();
    int GetTaskType();
    CTask* CreateSubTask(int type, void* ped); // 0x6c4cb0
    class CPedGroup* field_c; // +0xc
    CReferenced* field_10; // +0x10 the leader (a ped)
    CVector field_14;      // +0x14 offset from the leader
    int field_20;          // +0x20 4 in the ctor
    float field_24;        // +0x24 distance
};
typedef char CTaskComplexFollowLeaderInFormation_size_check[sizeof(CTaskComplexFollowLeaderInFormation) == 0x28 ? 1 : -1];

class CTaskComplexFollowNodeRoute : public CTaskComplex { // vtable 0x8bb28c
public:
    CTaskComplexFollowNodeRoute(int moveState, CVector* target, float r1, float r2, float r3, char a, int time, char b); // 0x698990
    ~CTaskComplexFollowNodeRoute();
    int GetTaskType();
    CTask* Clone();                       // 0x69bb60
    void Vfunc5(void* p);                 // 0x692d80
    bool Vfunc6(void* a, int b, void* c); // 0x692db0
    void* Vfunc8(void* p);                // 0x69c190
    void* Vfunc9(void* p);                // 0x69c030
    void* Vfunc10(void* p);               // 0x69c340
    CTask* CreateSubTask(int type, void* ped); // 0x692f20
    bool Func_698ed0(void* ped, CVector* a, CVector* b, float maxDist); // 0x698ed0 a walkable step
    void Func_698f80(void* ped);          // 0x698f80 computes the route
    void Func_693240();                   // 0x693240
    float Func_698d20(void* ped, bool toNext); // 0x698d20 the move ratio near a turn point
    int Func_698b60(void* ped, int type); // 0x698b60 the subtask type for the current point (turn slow-down)
    CVector* Func_693180(CVector* out, void* ped); // 0x693180 the previous point (the ped at the start)
    CVector* Func_6931e0(CVector* out, void* ped); // 0x6931e0 the next point (else the previous)
    void Func_69bf60(void* ped, CVector* target, float r1, float r2, float r3, bool force); // 0x69bf60 a new target: recompute the route
    char pad_c[0x20];
    int field_2c; // +0x2c
    int field_30; // +0x30
};

class CTaskComplexFollowPatrolRoute : public CTaskComplex { // vtable 0x8bb2fc
public:
    int GetTaskType();
};

class CTaskComplexFollowPedFootsteps : public CTaskComplex { // vtable 0x8bc000
public:
    ~CTaskComplexFollowPedFootsteps();
    CTaskComplexFollowPedFootsteps(int); // 0x6c3560
    int GetTaskType();
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    int field_c; // +0xc
    char pad_10[0x8];
    int field_18; // +0x18
    char pad_1c[0x3];
    char field_1f; // +0x1f
};

class CTaskComplexFollowPointRoute : public CTaskComplex { // vtable 0x8bb254
public:
    CTaskComplexFollowPointRoute(int moveState, const void* points, int mode, float radius,
                                 float slowRadius, bool a, bool b, bool c); // 0x69bc90
    void* Vfunc10(void* p); // 0x6987b0
    void* Vfunc9(void* p); // 0x6980e0
    void* Vfunc8(void* p); // 0x69be20
    bool Vfunc6(void* a, int b, void* c); // 0x692780
    CTask* Clone(); // 0x69ebd0
    ~CTaskComplexFollowPointRoute();
    int GetTaskType();
    int mode, laps, moveState;
    float radius, slowRadius;
    struct CPointRoute* field_20; // +0x20
    int field_24;
    unsigned field_28;
    float field_2c[4];

    int NextTaskType();
    CTask* CreateRouteTask(int type, class CPed* ped);
    CVector* PreviousRoutePoint(CVector* out, class CPed* ped);
    CVector* NextRoutePoint(CVector* out, class CPed* ped);
    int UpdateTurnSpeed(class CPed* ped, int type);
    float RouteSpeed(class CPed* ped, bool atTarget);
};

class CTaskComplexGangFollower : public CTaskComplex { // vtable 0x8baa9c
public:
    CTaskComplexGangFollower(class CPedGroup* g, CReferenced* leader, unsigned char i, CVector offset, float r); // 0x6871a0
    ~CTaskComplexGangFollower(); // 0x6872a0
    CTask* Clone();         // 0x687390
    int GetTaskType();
    CVector Func_687420();  // 0x687420 the follow offset (world space)
    bool Vfunc6(void* a, int b, void* c); // 0x687320
    void* Vfunc8(void* p);  // 0x68f230
    void* Vfunc9(void* p);  // 0x68f5e0
    void* Vfunc10(void* p); // 0x68b4e0
    class CPedGroup* field_c; // +0xc
    CReferenced* field_10; // +0x10 the leader (referenced)
    CVector field_14;     // +0x14 the leader's position
    CVector field_20;     // +0x20 offset
    CVector field_2c;     // +0x2c offset (copy)
    float field_38;       // +0x38
    unsigned char field_3c; // +0x3c index in the group
    unsigned char bit0 : 1; // +0x3d
    unsigned char bit1 : 1;
    unsigned char bit2 : 1;
    unsigned char bit3 : 1; // the leader is the player
    unsigned char bit4 : 1;
    unsigned char : 3;
    char pad_3e[2];
    int field_40;         // +0x40 timer start
    int field_44;         // +0x44 timer interval
    char field_48;        // +0x48 timer started
    char field_49;        // +0x49
};

class CTaskComplexGangJoinRespond : public CTaskComplex { // vtable 0x8baccc
public:
    void* Vfunc10(void* p); // 0x68a220
    void* Vfunc9(void* p); // 0x68a190
    void* Vfunc8(void* p); // 0x68a060
    CTask* Clone(); // 0x68ac90
    ~CTaskComplexGangJoinRespond();
    CTaskComplexGangJoinRespond(char);
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c);
    char field_c; // +0xc
    char field_d; // +0xd
};

class CTaskComplexGangLeader : public CTaskComplex { // vtable 0x8baa58
public:
    CTaskComplexGangLeader(class CPedGroup* g); // 0x6864f0
    ~CTaskComplexGangLeader();
    CTask* Clone();         // 0x68a910
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c); // 0x6865c0
    void* Vfunc8(void* p);  // 0x686610
    void* Vfunc9(void* p);  // 0x686850
    void* Vfunc10(void* p); // 0x68add0
    virtual void Vfunc11(void* ped); // 0x686860
    class CPedGroup* field_c; // +0xc
    int field_10;         // +0x10 timer start
    int field_14;         // +0x14 timer interval
    char field_18;        // +0x18 timer started
    char field_19;        // +0x19 timer to restart
    char pad_1a[2];
    int field_1c;         // +0x1c second timer
    int field_20;         // +0x20
    char field_24;        // +0x24
    char field_25;        // +0x25
    char pad_26[2];
    int field_28;         // +0x28 third timer
    int field_2c;         // +0x2c
    char field_30;        // +0x30
    char field_31;        // +0x31
    char pad_32[2];
    char field_34; // +0x34
};

class CTaskComplexGetOnBoatSeat : public CTaskComplex { // vtable 0x8ba104
public:
    void* Vfunc9(void* p); // 0x66e4d0
    bool Vfunc6(void* a, int b, void* c); // 0x66e490
    CTask* Clone(); // 0x66f920
    ~CTaskComplexGetOnBoatSeat();
    int GetTaskType();
    void* Vfunc8(void* p);
    void* Vfunc10(void* p);
    CReferenced* field_c; // +0xc
};

class CTaskComplexGetUpAndStandStill : public CTaskComplex { // vtable 0x8bb614
public:
    CTask* Clone(); // 0x6a7d10
    ~CTaskComplexGetUpAndStandStill() {}
    CTaskComplexGetUpAndStandStill();
    int GetTaskType();
    void* Vfunc10(void* p);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
};

class CTaskComplexGoPickUpEntity : public CTaskComplex { // vtable 0x8bbeb8
public:
    CTaskComplexGoPickUpEntity(CEntity* entity, int a); // 0x6bfc30 (0x34 bytes, new in 0x5626e0)
    ~CTaskComplexGoPickUpEntity(); // 0x6bfcd0
    CTask* Clone();         // 0x6c0fc0
    int GetTaskType();
    void* Vfunc8(void* p);  // 0x6bfd60
    void* Vfunc9(void* p);  // 0x6c1c20
    void* Vfunc10(void* p); // 0x6bfff0
    CEntity* field_c; // +0xc registered reference
    CVector field_10; // +0x10 (-999, 0, 0)
    CVector field_1c; // +0x1c (-999, 0, 0)
    int field_28;     // +0x28
    int field_2c;     // +0x2c ctor argument (0x51 from 0x5626e0)
    char field_30;    // +0x30
};
typedef char CTaskComplexGoPickUpEntity_size_check[sizeof(CTaskComplexGoPickUpEntity) == 0x34 ? 1 : -1];

class CTaskComplexGoToAttractor : public CTaskComplex { // vtable 0x8bb0f4
public:
    int GetTaskType();
    void* Vfunc10(void* p);
    CTaskComplexGoToAttractor(void* attractor, CVector* pos, float heading, float r, int a, int moveState); // 0x694ef0
    ~CTaskComplexGoToAttractor() {}       // 0x69a410 (deleting)
    CTask* Clone();                       // 0x696c10
    bool Vfunc6(void* a, int b, void* c); // 0x694f60
    void* Vfunc8(void* p);                // 0x694f70
    void* Vfunc9(void* p);                // 0x69a440
    void* field_c;    // +0xc the attractor (slot 0: its type)
    CVector field_10; // +0x10
    float field_1c;   // +0x1c heading
    float field_20;   // +0x20
    int field_24;     // +0x24
    int field_28;     // +0x28 move state
};

class CTaskComplexGoToBoatSteeringWheel : public CTaskComplex { // vtable 0x8ba0d4
public:
    void* Vfunc10(void* p); // 0x674b00
    void* Vfunc9(void* p); // 0x674a70
    CTask* Clone(); // 0x66f890
    ~CTaskComplexGoToBoatSteeringWheel();
    int GetTaskType();
    void* Vfunc8(void*);
    char pad_c[0xc];
    CReferenced* field_18; // +0x18
    char field_1c; // +0x1c
};

class CTaskComplexGoToCarDoorAndStandStill : public CTaskComplex { // vtable 0x8b9c9c
public:
    CTaskComplexGoToCarDoorAndStandStill(int, int, unsigned char, int, float, float, float, int); // 0x66a6a0
    ~CTaskComplexGoToCarDoorAndStandStill(); // 0x66fb60 (deleting: 0x6735b0)
    int GetTaskType();
    CTask* Clone();                  // 0x66ea60
    bool Vfunc6(void*, int, void*);  // 0x66a750
    void* Vfunc8(void*);             // 0x673630
    void* Vfunc9(void*);             // 0x673850
    void* Vfunc10(void*);            // 0x66fdf0
    bool IsNearVehicle(CPed* ped);   // 0x66a7c0 within +0x20 of the vehicle (3D)
    void ComputeRouteToDoor(CPed* ped); // 0x66a860 the +0x4c route round the vehicle to the door
    CTask* CreateSubTask(int type, CPed* ped); // 0x66fbd0
    int field_c; // +0xc
    int field_10; // +0x10
    unsigned char field_14; // +0x14
    char pad_15[0x3];
    float field_18; // +0x18
    float field_1c; // +0x1c
    float field_20; // +0x20
    int field_24; // +0x24
    char pad_28[0x1c];
    int field_44; // +0x44
    char pad_48[0x7];
    char field_4f; // +0x4f
};

class CTaskComplexGoToPointAiming : public CTaskComplex { // vtable 0x8baf9c
public:
    void* Vfunc10(void* p); // 0x6921d0
    void* Vfunc9(void* p); // 0x697a10
    CTask* Clone(); // 0x696830
    ~CTaskComplexGoToPointAiming();
    int GetTaskType();
    void* Vfunc8(void*);
    char pad_c[0x4];
    CReferenced* field_10; // +0x10
};

class CTaskComplexGoToPointAndStandStill : public CTaskComplex { // vtable 0x8baf3c
public:
    CTaskComplexGoToPointAndStandStill(int, int*, float, float, unsigned char, unsigned char); // 0x691820
    ~CTaskComplexGoToPointAndStandStill() {}
    void Func_691970(class CTaskSimpleGoToPoint* t, void* ped, float r, float r2); // 0x691970 the go-to's move state by distance
    CTask* CreateSubTask(int type, void* ped); // 0x691a00
    int GetTaskType();
    CTask* Clone();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    int field_c; // +0xc
    int field_10; // +0x10
    char pad_14[0x8];
    float field_1c; // +0x1c
    float field_20; // +0x20
    unsigned char field_24_b0 : 1; // +0x24
    unsigned char field_24_b1 : 1; // +0x24
    unsigned char : 6;
};

class CTaskComplexGoToPointAndStandStillAndAchieveHeading : public CTaskComplex { // vtable 0x8baffc
public:
    int GetTaskType();
};

class CTaskComplexGoToPointAnyMeans : public CTaskComplex { // vtable 0x8bb124
public:
    ~CTaskComplexGoToPointAnyMeans();
    CTaskComplexGoToPointAnyMeans(int, int*, int, float, int); // 0x695030
    int GetTaskType();
    CTask* Clone();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    int field_c; // +0xc
    char pad_10[0x8];
    int field_18; // +0x18
    float field_1c; // +0x1c
    int field_20; // +0x20
    int field_24; // +0x24
    char pad_28[0xb];
    char field_33; // +0x33
};

class CTaskComplexGoToPointShooting : public CTaskComplexGoToPointAiming { // vtable 0x8bafcc
public:
    int GetTaskType();
};

class CTaskComplexGotoDoorAndOpen : public CTaskComplex { // vtable 0x8bb184
public:
    int GetTaskType();
};

class CTaskComplexHitByGunResponse : public CTaskComplex { // vtable 0x8b8fa4
public:
    CTask* Clone(); // 0x658c20
    ~CTaskComplexHitByGunResponse() {}
    CTaskComplexHitByGunResponse(int);
    int GetTaskType();
    void* Vfunc8(void* p);
    bool Vfunc6(void*, int, void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    int field_c; // +0xc
};

class CTaskComplexHitPedWithCar : public CTaskComplex { // vtable 0x8ba394
public:
    void* Vfunc9(void* p); // 0x67cfd0
    void* Vfunc8(void* p); // 0x67ebb0
    CTask* CreateSubTask(int type); // 0x67cd80
    CTask* Clone(); // 0x67c1d0
    CTaskComplexHitPedWithCar(CReferenced* e, float f); // 0x67a000
    ~CTaskComplexHitPedWithCar();
    int GetTaskType();
    void* Vfunc10(void* p);
    CReferenced* field_c; // +0xc
    float field_10;       // +0x10
    int field_14;         // +0x14
    int field_18;         // +0x18 1000 in the ctor
    CVector field_1c;     // +0x1c the evasive step's position
    bool Func_67a130(void* ped); // 0x67a130 (a hurt rather than an evasive step)
};
typedef char CTaskComplexHitPedWithCar_size_check[sizeof(CTaskComplexHitPedWithCar) == 0x28 ? 1 : -1];

class CTaskComplexHitResponse : public CTaskComplex { // vtable 0x8b8f74
public:
    CTask* Clone(); // 0x658bc0
    ~CTaskComplexHitResponse() {}
    CTaskComplexHitResponse(int);
    int GetTaskType();
    void* Vfunc8(void* p);
    void* Vfunc10(void* p);
    void* Vfunc9(void*);
    int field_c; // +0xc
};

class CTaskComplexInAirAndLand : public CTaskComplex { // vtable 0x8bb6d4
public:
    ~CTaskComplexInAirAndLand() {}
    CTaskComplexInAirAndLand(char, char);
    CTask* Clone(); // 0x6a7ec0
    int GetTaskType();
    void* Vfunc8(void* ped);  // 0x6a8970
    void* Vfunc9(void* ped);  // 0x6a88f0
    void* Vfunc10(void* ped); // 0x6a8e70
    char field_c; // +0xc
    char field_d; // +0xd
    char field_e; // +0xe
};

class CTaskComplexInWater : public CTaskComplex { // vtable 0x8b9494
public:
    ~CTaskComplexInWater() {}
    CTaskComplexInWater();
    int GetTaskType();
    void* Vfunc10(void* p);
    CTask* Clone();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
};

class CTaskComplexInvestigateDeadPed : public CTaskComplex { // vtable 0x8bc088
public:
    void* Vfunc10(void* p); // 0x6c6c50
    void* Vfunc9(void* p); // 0x6c6b60
    void* Vfunc8(void* p); // 0x6c68b0
    CTask* Clone(); // 0x6c65d0
    ~CTaskComplexInvestigateDeadPed();
    int GetTaskType();
    CReferenced* field_c; // +0xc
};

class CTaskComplexInvestigateDisturbance : public CTaskComplex { // vtable 0x8bb1e4
public:
    void* Vfunc9(void* p); // 0x6961b0
    void* Vfunc8(void* p); // 0x69fc30
    bool Vfunc6(void* a, int b, void* c); // 0x696190
    CTask* Clone(); // 0x696f80
    ~CTaskComplexInvestigateDisturbance();
    int GetTaskType();
    void* Vfunc10(void* p);
    char pad_c[0xc];
    CReferenced* field_18; // +0x18
};

class CTaskComplexKillAllThreats : public CTaskComplex { // vtable 0x8b887c
public:
    ~CTaskComplexKillAllThreats() {}
    CTaskComplexKillAllThreats(int, int, int);
    int GetTaskType();
    void* Vfunc10(void* p);
    CTask* Clone();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    int field_c; // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
};

class CTaskComplexKillCriminal : public CTaskComplex { // vtable 0x8bbcfc
public:
    CTaskComplexKillCriminal(int, int); // 0x6b9020
    int GetTaskType();
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    int field_c; // +0xc
    char pad_10[0xf];
    char field_1f; // +0x1f
};

class CTaskComplexKillPedFromBoat : public CTaskComplex { // vtable 0x8b8904
public:
    void* Vfunc10(void* p); // 0x642950
    void* Vfunc9(void* p); // 0x6428d0
    void* Vfunc8(void* p); // 0x642860
    CTask* Clone(); // 0x643a10
    ~CTaskComplexKillPedFromBoat();
    int GetTaskType();
    CReferenced* field_c; // +0xc
};

class CTaskComplexKillPedGroupOnFoot : public CTaskComplex { // vtable 0x8b88ac
public:
    void* Vfunc9(void* p); // 0x64a680
    void* Vfunc8(void* p); // 0x64a550
    CTask* Clone(); // 0x6438f0
    ~CTaskComplexKillPedGroupOnFoot();
    int GetTaskType();
    void* Vfunc10(void* p);
    char pad_c[0x4];
    CReferenced* field_10; // +0x10
};

class CTaskComplexKillPedOnFoot : public CTaskComplex { // vtable 0x8b86cc
public:
    void* Vfunc10(void* p); // 0x646b90
    void* Vfunc9(void* p); // 0x64ca10
    void* Vfunc8(void* p); // 0x64c4b0
    bool Vfunc6(void* a, int b, void* c); // 0x646700
    CTask* Clone(); // 0x6433d0
    ~CTaskComplexKillPedOnFoot();
    int GetTaskType();
    char pad_c[0x4];
    CReferenced* field_10; // +0x10
};

class CTaskComplexKillPedOnFootArmed : public CTaskComplex { // vtable 0x8b8760
public:
    void* Vfunc10(void* p); // 0x64e600
    void* Vfunc9(void* p); // 0x64d790
    void* Vfunc8(void* p); // 0x64da60
    bool Vfunc6(void* a, int b, void* c); // 0x6411a0
    CTask* Clone(); // 0x643570
    ~CTaskComplexKillPedOnFootArmed();
    int GetTaskType();
    CReferenced* field_c; // +0xc
};

class CTaskComplexKillPedOnFootMelee : public CTaskComplex { // vtable 0x8b872c
public:
    void* Vfunc10(void* p); // 0x647850
    void* Vfunc9(void* p); // 0x64d5b0
    void* Vfunc8(void* p); // 0x64d340
    bool Vfunc6(void* a, int b, void* c); // 0x640fe0
    CTask* Clone(); // 0x6434c0
    ~CTaskComplexKillPedOnFootMelee();
    int GetTaskType();
    CReferenced* field_c; // +0xc
};

class CTaskComplexKillPedOnFootStealth : public CTaskComplexKillPedOnFoot { // vtable 0x8b86fc
public:
    int GetTaskType();
};

class CTaskComplexLeaveAnyCar : public CTaskComplex { // vtable 0x8a21e4
public:
    ~CTaskComplexLeaveAnyCar();
    CTaskComplexLeaveAnyCar(void* p, bool a, bool b);
    CTask* Clone();
    int GetTaskType();
    void* Vfunc8(void* p);  // 0x65f4f0
    void* Vfunc9(void* p);  // 0x65f500
    void* Vfunc10(void* p); // 0x65f5d0
    void* field_c; // +0xc, ctor argument
    bool field_10; // +0x10, ctor argument
    bool field_11; // +0x11, ctor argument
};

class CTaskComplexLeaveBoat : public CTaskComplex { // vtable 0x8b9848
public:
    // 0x65f380 out of line; inlined into 0x665650 and 0x666370
    CTaskComplexLeaveBoat(CReferenced* veh, int a) : field_c(veh), field_10(a) { if (veh) veh->AddReference(&field_c); }
    void* Vfunc9(void* p); // 0x666700
    CTask* Clone(); // 0x661650
    ~CTaskComplexLeaveBoat();
    int GetTaskType();
    void* Vfunc8(void* p);
    void* Vfunc10(void* p);
    CReferenced* field_c; // +0xc
    int field_10;         // +0x10 (ctor argument)
};

// the object at CTaskComplexLeaveCar +0x1c as its dtor uses it (0x676340, empty)
struct CDriveTargetDtor { ~CDriveTargetDtor(); }; // 0x676340
class CTaskComplexLeaveCar : public CTaskComplex { // vtable 0x8b9818
public:
    CTaskComplexLeaveCar(int, int, int, char, char); // 0x65f0d0
    ~CTaskComplexLeaveCar();                         // 0x65f180
    CTask* Clone();
    int GetTaskType();
    void* Vfunc8(void*);  // 0x665b20
    void* Vfunc9(void*);  // 0x666370
    void* Vfunc10(void*); // 0x666580
    bool Vfunc6(void*, int, void*); // 0x6652b0
    void Func_65f210(void* ped);    // 0x65f210 opens the door for the ped (+0x20 door flags, +0x21 counted)
    void* Func_665650(int type, CPed* ped); // 0x665650 a new subtask of that task type (0 for others)
    int field_c; // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
    unsigned char field_18; // +0x18
    unsigned char field_19; // +0x19
    char field_1a; // +0x1a
    char pad_1b;
    CDriveTargetDtor* field_1c; // +0x1c a 0x1c object, deleted by the dtor
    unsigned char field_20; // +0x20 door
    unsigned char field_21; // +0x21 subtracted from the vehicle's +0x485 by the dtor
    char pad_22[2];
    int field_24;   // +0x24 15
    float field_28; // +0x28 4.0
    float field_2c; // +0x2c 1.0
    char field_30;  // +0x30
    char pad_31[2];
    char field_33; // +0x33
};

class CTaskComplexLeaveCarAndDie : public CTaskComplexLeaveCar { // vtable 0x8b8bc4
public:
    CTaskComplexLeaveCarAndDie(int a0, int a1, int a2) : CTaskComplexLeaveCar(a0, a1, a2, 0, 1) { field_1a = 1; } // inline: rebuilt from the copy in Vfunc1
    int GetTaskType();
    CTask* Clone();
    void* Vfunc9(void*); // 0x666770
};

class CTaskComplexLeaveCarAndFlee : public CTaskComplex { // vtable 0x8b98a8
public:
    void* Vfunc9(void* p); // 0x666b40
    void* Vfunc8(void* p); // 0x6669a0
    CTask* Clone(); // 0x661760
    ~CTaskComplexLeaveCarAndFlee();
    int GetTaskType();
    void* Vfunc10(void* p);
    CReferenced* field_c; // +0xc
};

class CTaskComplexLeaveCarAndWander : public CTaskComplex { // vtable 0x8b9878
public:
    void* Vfunc9(void* p); // 0x666870
    void* Vfunc8(void* p); // 0x666800
    CTask* Clone(); // 0x6616d0
    ~CTaskComplexLeaveCarAndWander();
    int GetTaskType();
    void* Vfunc10(void* p);
    CReferenced* field_c; // +0xc
};

class CTaskComplexLeaveCarAsPassengerWait : public CTaskComplex { // vtable 0x8b9788
public:
    void* Vfunc10(void* p); // 0x668bc0
    void* Vfunc9(void* p); // 0x668b00
    void* Vfunc8(void* p); // 0x668aa0
    CTask* Clone(); // 0x661440
    ~CTaskComplexLeaveCarAsPassengerWait();
    int GetTaskType();
    CReferenced* field_c; // +0xc
};

class CTaskComplexMedicTreatInjuredPed : public CTaskComplex { // vtable 0x8ba634
public:
    int GetTaskType();
};

class CTaskComplexMoveBackAndJump : public CTaskComplex { // vtable 0x8ba4a4
public:
    ~CTaskComplexMoveBackAndJump() {}
    CTaskComplexMoveBackAndJump();
    int GetTaskType();
    void* Vfunc10(void* p);
    CTask* Clone();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
};

class CTaskComplexObserveTrafficLights : public CTaskComplex { // vtable 0x8b8eb0
public:
    CTaskComplexObserveTrafficLights();          // 0x653860
    ~CTaskComplexObserveTrafficLights() {}       // 0x65ae00 (deleting)
    CTask* Clone();                              // 0x658a00
    int field_c;    // +0xc
    int field_10;   // +0x10
    short field_14; // +0x14
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c);
    void* Vfunc8(void* ped); // 0x6538b0
    void* Vfunc9(void* ped); // 0x6539d0
    void* Vfunc10(void*);
};

class CTaskComplexObserveTrafficLightsAndAchieveHeading : public CTaskComplex { // vtable 0x8b8eec
public:
    CTask* Clone(); // 0x658a70
    ~CTaskComplexObserveTrafficLightsAndAchieveHeading() {}
    CTaskComplexObserveTrafficLightsAndAchieveHeading(int, float);
    int GetTaskType();
    void* Vfunc10(void* p);
    bool Vfunc6(void*, int, void*);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    int field_c; // +0xc
    float field_10; // +0x10
};

class CTaskComplexOnFire : public CTaskComplex { // vtable 0x8b9284
public:
    CTask* Clone(); // 0x6596d0
    ~CTaskComplexOnFire() {}
    CTaskComplexOnFire();
    int GetTaskType();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
};

class CTaskComplexOpenDriverDoor : public CTaskComplexEnterCar { // vtable 0x8b9b34
public:
    int GetTaskType();
};

class CTaskComplexOpenPassengerDoor : public CTaskComplexEnterCar { // vtable 0x8b9b68
public:
    int GetTaskType();
};

class CTaskComplexPartner : public CTaskComplex { // vtable 0x8bb8f8
public:
    int GetTaskType();
    void* Vfunc9(void* p);       // 0x6ae250
    void* Vfunc10(void* p);      // 0x6b0670
    virtual void Vfunc11();      // 0x6ae680 references the anim block named at +0x5e
    ~CTaskComplexPartner();      // 0x6affa0
    void* Vfunc8(void* p);       // 0x6b0050
    virtual void Vfunc12();      // 0x6ae700 releases that anim block
    virtual void* Vfunc13() = 0; // the derived classes' next sub task (Deal: 0x6ae7e0)
    void Func_6ae300(CPed* ped, CVector* out1, CVector* out2); // 0x6ae300 the two meeting points
    int Func_6ae610();           // 0x6ae610 the partner's state in its partner task
    // inline in the derived ctors (0x6b0800, 0x6b08c0); the name is not stored here
    CTaskComplexPartner(const char* name, CReferenced* partner, bool b58, float f3c, char b5b, bool b5d, CVector pt) {
        field_3c = f3c;
        field_58 = b58;
        field_5b = b5b;
        field_40 = pt;
        field_38 = partner;
        field_5c = 0;
        field_59 = 1;
        field_5a = -1;
        field_5d = b5d;
        field_6e = 0;
        field_5e[0] = 0;
        if (partner)
            partner->AddReference(&field_38);
    }
    char pad_c[0x8];
    char field_14[0x20];         // +0x14 (CTaskComplexPartnerChat copies its name argument here)
    int field_34;                // +0x34 the partner's task type
    CReferenced* field_38;       // +0x38 the partner
    float field_3c;              // +0x3c
    CVector field_40;            // +0x40
    char pad_4c[0xc];
    bool field_58;               // +0x58
    char field_59;               // +0x59 state
    char field_5a;               // +0x5a
    char field_5b;               // +0x5b
    char field_5c;               // +0x5c
    char field_5d;               // +0x5d
    char field_5e[0x10];         // +0x5e anim block name ("" none)
    char field_6e;               // +0x6e anim block referenced
    char pad_6f;
    short field_70;              // +0x70
    char pad_72[2];
};

class CTaskComplexPartnerChat : public CTaskComplexPartner { // vtable 0x8bba78
public:
    int GetTaskType();
    CTaskComplexPartnerChat(const char* name, CReferenced* partner, bool b58, float f3c, char b5b, bool b74, bool b75, CVector pt); // 0x6b08c0
    ~CTaskComplexPartnerChat();           // 0x6b0980 (deleting: 0x6b19c0)
    static void Func_4f0270();            // 0x4f0270 (ends the conversation, see 0x4f00a0)
    CTask* Clone();                       // 0x6b1800
    bool Vfunc6(void* a, int b, void* c); // 0x6af070
    void* Vfunc13();                      // 0x6b09e0
    bool field_74; // +0x74
    bool field_75; // +0x75
    char field_76; // +0x76 a conversation was started
    char pad_77;
};

class CTaskComplexPartnerDeal : public CTaskComplexPartner { // vtable 0x8bba00
public:
    CTaskComplexPartnerDeal(const char* name, CReferenced* partner, bool lead, float distance, CVector point); // 0x6b0740
    ~CTaskComplexPartnerDeal(); // 0x6b07f0
    CTask* Clone(); // 0x6b16e0
    int GetTaskType();
    void* Func_6ae250(void*); // 0x6ae250
    void* Vfunc9(void*);
    void Vfunc11(); // 0x6ae770
    void* Vfunc13(); // 0x6ae7e0
};
typedef char CTaskComplexPartnerDeal_size_check[sizeof(CTaskComplexPartnerDeal) == 0x74 ? 1 : -1];

class CTaskComplexPartnerGreet : public CTaskComplexPartner { // vtable 0x8bba3c
public:
    int GetTaskType();
    void* Func_6ae250(void*); // 0x6ae250
    void* Vfunc9(void*);
    CTaskComplexPartnerGreet(const char* name, CReferenced* partner, bool b58, float f3c, int a74, CVector pt); // 0x6b0800
    ~CTaskComplexPartnerGreet();     // 0x6b08b0 (deleting: 0x6b1990)
    CTask* Clone();                  // 0x6b1770
    void Vfunc11();                  // 0x6ae960
    void* Vfunc13();                 // 0x6ae9e0
    int field_74; // +0x74
};

class CTaskComplexPartnerShove : public CTaskComplexPartner { // vtable 0x8bbab4
public:
    int GetTaskType();
};

class CTaskComplexPassObject : public CTaskComplex { // vtable 0x8bac84
public:
    void* Vfunc10(void* p); // 0x689e50
    void* Vfunc9(void* p); // 0x689c60
    void* Vfunc8(void* p); // 0x689b70
    bool Vfunc6(void* a, int b, void* c); // 0x68d960
    CTask* Clone(); // 0x68abf0
    ~CTaskComplexPassObject();
    int GetTaskType();
    CTaskComplexPassObject(CReferenced* partner, bool b); // 0x689a60
    CReferenced* field_c; // +0xc the partner
    char field_10;        // +0x10 (0: the partner holds the object)
    char pad_11[3];
    CVector field_14;     // +0x14 the point to look / point at
    unsigned field_20;    // +0x20 timer start
    unsigned field_24;    // +0x24 timer length
    char field_28;        // +0x28 timer set
    char field_29;        // +0x29 timer restart
    char pad_2a[2];
    CReferenced* field_2c; // +0x2c the held object
};

class CTaskComplexPlayHandSignalAnim : public CTaskComplex { // vtable 0x8b83e0
public:
    void* Vfunc10(void* p); // 0x63acd0
    void* Vfunc9(void* p); // 0x63ac00
    CTask* Clone(); // 0x63b1c0
    ~CTaskComplexPlayHandSignalAnim(); // 0x63b620
    CTaskComplexPlayHandSignalAnim(int, float);
    int GetTaskType();
    void* Vfunc8(void* p);
    int field_c; // +0xc
    float field_10; // +0x10
    unsigned char field_14; // +0x14
};

class CTaskComplexPolicePursuit : public CTaskComplex { // vtable 0x8bbccc
public:
    ~CTaskComplexPolicePursuit(); // 0x6ba9d0
    CTaskComplexPolicePursuit();
    void Func_6b8cf0(void* ped);     // 0x6b8cf0 (while the subtask or the choice is 0x44d)
    bool Func_6b8e00(void* ped);     // 0x6b8e00 (slot 9: a target to arrest)
    bool Func_6b8f70(void* ped);     // 0x6b8f70 (slot 10: keep the subtask)
    CTask* CreateSubTask(int type, void* ped); // 0x6baa60
    int GetTaskType();
    void* Vfunc8(void* p);
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    char field_c; // +0xc
    char pad_d[0x3];
    int field_10; // +0x10
    int field_14; // +0x14
};

class CTaskComplexPresentIDToCop : public CTaskComplex { // vtable 0x8ba664
public:
    void* Vfunc9(void* p); // 0x682ab0
    void* Vfunc8(void* p); // 0x682a50
    CTask* Clone(); // 0x680e40
    ~CTaskComplexPresentIDToCop();
    int GetTaskType();
    void* Vfunc10(void*);
    int field_c; // +0xc
};

class CTaskComplexProstituteSolicit : public CTaskComplex { // vtable 0x8bacfc
public:
    CTaskComplexProstituteSolicit(int); // 0x68a340
    int GetTaskType();
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    int field_c; // +0xc
    char pad_10[0x1f];
    char field_2f; // +0x2f
};

class CTaskComplexReactToAttack : public CTaskComplex { // vtable 0x8b869c
public:
    void* Vfunc9(void* p); // 0x6463d0
    bool Vfunc6(void* a, int b, void* c); // 0x6409f0
    CTask* Clone(); // 0x643330
    ~CTaskComplexReactToAttack();
    int GetTaskType();
    void* Vfunc8(void*);
    void* Vfunc10(void*);
    char field_c; // +0xc
    char field_d; // +0xd
    char pad_e[0x6];
    CReferenced* field_14; // +0x14
};

class CTaskComplexReactToGunAimedAt : public CTaskComplex { // vtable 0x8bc0c8
public:
    void* Vfunc10(void* p); // 0x6c7b30
    void* Vfunc9(void* p); // 0x6c7aa0
    void* Vfunc8(void* p); // 0x6c7860
    CTask* Clone(); // 0x6c6680
    ~CTaskComplexReactToGunAimedAt();
    int GetTaskType();
    CReferenced* field_c; // +0xc
};

class CTaskComplexRoadRage : public CTaskComplex { // vtable 0x8b884c
public:
    void* Vfunc10(void* p); // 0x650420
    void* Vfunc9(void* p); // 0x6500f0
    void* Vfunc8(void* p); // 0x650250
    bool Vfunc6(void* a, int b, void* c); // 0x642140
    CTask* Clone(); // 0x643780
    ~CTaskComplexRoadRage();
    int GetTaskType();
    CReferenced* field_c; // +0xc
};

class CTaskComplexScreamInCarThenLeave : public CTaskComplex { // vtable 0x8b98d8
public:
    void* Vfunc10(void* p); // 0x669170
    void* Vfunc9(void* p); // 0x6690c0
    void* Vfunc8(void* p); // 0x669050
    bool Vfunc6(void* a, int b, void* c); // 0x65fb20
    CTask* Clone(); // 0x661800
    ~CTaskComplexScreamInCarThenLeave();
    int GetTaskType();
    CReferenced* field_c; // +0xc
};

class CTaskComplexSeekCoverUntilTargetDead : public CTaskComplex { // vtable 0x8b8934
public:
    void* Vfunc10(void* p); // 0x650a30
    void* Vfunc9(void* p); // 0x650840
    CTask* Clone(); // 0x643a90
    ~CTaskComplexSeekCoverUntilTargetDead();
    CTaskComplexSeekCoverUntilTargetDead(int);
    int GetTaskType();
    void* Vfunc8(void*);
    int field_c; // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
};

class CTaskComplexSeekEntityAiming : public CTaskComplex { // vtable 0x8bbfd0
public:
    void* Vfunc10(void* p); // 0x6c3390
    void* Vfunc9(void* p); // 0x6c46b0
    void* Vfunc8(void* p); // 0x6c45a0
    CTask* Clone(); // 0x6c4050
    ~CTaskComplexSeekEntityAiming();
    int GetTaskType();
    CReferenced* field_c; // +0xc
};

class CTaskComplexSequence : public CTaskComplex { // vtable 0x8b9164
public:
    CTaskComplexSequence(); // 0x654f40
    CTask* Clone(); // 0x611dd0
    ~CTaskComplexSequence(); // 0x65bad0 deletes the tasks
    bool AddTask(CTask* t); // 0x6550a0 into the first free slot (else deleted)
    void* Vfunc9(void* p); // 0x65bb70 clone of the current task
    int GetTaskType();
    void* Vfunc10(void* p);
    bool Vfunc6(void* a, int b, void* c); // 0x654f80 forwards to the sub task
    void* Func_654fe0(void*, int*, int*); // 0x654fe0 clone of the next task (wraps per field_30)
    void SetClosed(char closed); // 0x468520
    void Func_654f90(); // 0x654f90 deletes the tasks, resets the index and repeat fields
    void* Vfunc8(void*);
    int field_c; // +0xc current index
    CTask* tasks[8]; // +0x10
    int field_30; // +0x30 0: once, 1: forever, else repeat count
    int field_34; // +0x34
    char field_38; // +0x38
    int field_3c; // +0x3c
};

class CTaskComplexShuffleSeats : public CTaskComplex { // vtable 0x8b9a5c
public:
    int GetTaskType();
};

class CTaskComplexSignalAtPed : public CTaskComplex { // vtable 0x8babec
public:
    void* Vfunc10(void* p); // 0x6895e0
    void* Vfunc9(void* p); // 0x689510
    void* Vfunc8(void* p); // 0x689390
    CTask* Clone(); // 0x68aaf0
    ~CTaskComplexSignalAtPed();
    int GetTaskType();
    CTaskComplexSignalAtPed(CReferenced* ped, int time, bool b); // 0x689290
    CReferenced* field_c; // +0xc the ped signalled at
    int field_10;  // +0x10 stand-still time (-1: random)
    char field_14; // +0x14
    char field_15; // +0x15 gangs anim block referenced
};

class CTaskComplexSitDownThenIdleThenStandUp : public CTaskComplex { // vtable 0x8b8e74
public:
    CTask* Clone(); // 0x658980
    ~CTaskComplexSitDownThenIdleThenStandUp();
    CTaskComplexSitDownThenIdleThenStandUp(int, char, char);
    int GetTaskType();
    bool Vfunc6(void*, int, void*);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    int field_c; // +0xc
    char field_10; // +0x10
    char field_11; // +0x11
    char field_12; // +0x12
};

class CTaskComplexSmartFleePoint : public CTaskComplex { // vtable 0x8ba884
public:
    CTaskComplexSmartFleePoint(CVector* pos, bool a1, float a2, int a3); // 0x683930
    ~CTaskComplexSmartFleePoint() {} // ??_G 0x685450 stores the vtable
    CTask* Clone();         // 0x684e50
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c); // 0x6839c0
    void* Vfunc8(void* p);  // 0x683cc0
    void* Vfunc9(void* p);  // 0x683dd0
    void* Vfunc10(void* p); // 0x683f20
    void Func_683a00(void* ped); // 0x683a00
    void Func_684240(CVector* pos, float a1, bool a2); // 0x684240
    CVector field_c;      // +0xc the ped's position at the start
    CVector field_18;     // +0x18 the point fled from
    char field_24;        // +0x24
    char pad_25[3];
    int field_28;         // +0x28 timer interval (ms), -1: none
    float field_2c;       // +0x2c
    int field_30;         // +0x30 7 in the ctor
    int field_34;         // +0x34 timer start
    int field_38;         // +0x38 timer interval
    char field_3c;        // +0x3c timer started
    char field_3d;        // +0x3d timer to restart
    char pad_3e[2];
    unsigned char field_40; // +0x40 wander direction
    char field_41;        // +0x41
};

class CTaskComplexStareAtPed : public CTaskComplex { // vtable 0x8bab84
public:
    CTaskComplexStareAtPed(class CPedGroup* group, CPed* target, int duration); // 0x688a70
    void* Vfunc10(void* p); // 0x688e00
    void* Vfunc9(void* p); // 0x688d50
    void* Vfunc8(void* p); // 0x688c50
    CTask* Clone(); // 0x688b90
    ~CTaskComplexStareAtPed();
    int GetTaskType();
    class CPedGroup* group; // +0xc
    CReferenced* field_10; // +0x10
    int duration; // +0x14
    unsigned timerStart; // +0x18
    int timerInterval; // +0x1c
    unsigned char timerStarted; // +0x20
    unsigned char timerReset; // +0x21
    char pad_22[2];
    char field_24; // +0x24
    char field_25; // +0x25
};
typedef char CTaskComplexStareAtPed_size_check[sizeof(CTaskComplexStareAtPed) == 0x28 ? 1 : -1];

class CTaskComplexStealCar : public CTaskComplex { // vtable 0x8b97e8
public:
    void* Vfunc10(void* p); // 0x668f60
    void* Vfunc9(void* p); // 0x668e40
    void* Vfunc8(void* p); // 0x668c90
    CTask* Clone(); // 0x661540
    ~CTaskComplexStealCar();
    int GetTaskType();
    CReferenced* field_c; // +0xc
    char pad_10[0xc];
    CReferenced* field_1c; // +0x1c
};

class CTaskComplexStuckInAir : public CTaskComplex { // vtable 0x8bb878
public:
    ~CTaskComplexStuckInAir() {}
    CTaskComplexStuckInAir();
    int GetTaskType();
    CTask* Clone();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
};

class CTaskComplexSunbathe : public CTaskComplex { // vtable 0x8b8fe8
public:
    CTaskComplexSunbathe(int, unsigned char); // 0x6542a0
    int GetTaskType();
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    unsigned char field_c; // +0xc
    char pad_d[0x27];
    int field_34; // +0x34
};

class CTaskComplexTrackEntity : public CTaskComplex { // vtable 0x8baaf4
public:
    void* Vfunc10(void* p); // 0x68c200
    void* Vfunc9(void* p); // 0x687eb0
    void* Vfunc8(void* p); // 0x687d10
    bool Vfunc6(void* a, int b, void* c); // 0x687c30
    CTask* Clone(); // 0x687c60
    ~CTaskComplexTrackEntity();
    int GetTaskType();
    CReferenced* field_c; // +0xc
};

class CTaskComplexTreatAccident : public CTaskComplex { // vtable 0x8ba604
public:
    ~CTaskComplexTreatAccident() {}
    CTaskComplexTreatAccident(int);
    int GetTaskType();
    void* Vfunc10(void* p);
    CTask* Clone();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    int field_c; // +0xc
};

class CTaskComplexTurnToFaceEntityOrCoord : public CTaskComplex { // vtable 0x8bb154
public:
    CTaskComplexTurnToFaceEntityOrCoord(CReferenced* e, float a, float b); // 0x695120
    ~CTaskComplexTurnToFaceEntityOrCoord();
    int GetTaskType();
    CTask* Clone();         // 0x696d30
    void* Vfunc8(void* p);
    void* Vfunc9(void* p);  // 0x69a970
    void* Vfunc10(void* p); // 0x69aa30
    float Func_695250(void* ped); // 0x695250 the heading towards the entity / coord
    CReferenced* field_c; // +0xc the entity
    bool field_10;        // +0x10 face the entity (else the coord)
    char pad_11[3];
    CVector field_14;     // +0x14 the coord
    float field_20;       // +0x20
    float field_24;       // +0x24
};

class CTaskComplexUseAttractor : public CTaskComplex { // vtable 0x8b907c
public:
    CTask* Clone(); // 0x659270
    ~CTaskComplexUseAttractor() {}
    CTaskComplexUseAttractor(int);
    int GetTaskType();
    void* Vfunc8(void*);  // 0x654a60
    void* Vfunc9(void*);  // 0x65b640
    void* Vfunc10(void*); // 0x654b20
    int field_c; // +0xc the CPedAttractor
};

class CTaskComplexUseAttractorPartner : public CTaskComplex { // vtable 0x8b9224
public:
    CTask* Clone(); // 0x659600
    ~CTaskComplexUseAttractorPartner() {}
    CTaskComplexUseAttractorPartner(char, int);
    int GetTaskType();
    void* Vfunc8(void* p);
    void* Vfunc10(void* p);
    void* Vfunc9(void*);
    char field_c; // +0xc
    char pad_d[0x3];
    int field_10; // +0x10
};

class CTaskComplexUseClosestFreeScriptedAttractor : public CTaskComplex { // vtable 0x8b93c0
public:
    ~CTaskComplexUseClosestFreeScriptedAttractor() {}
    CTaskComplexUseClosestFreeScriptedAttractor(int); // 0x656ba0
    CTask* Clone();
    int GetTaskType();
    void* Vfunc8(void* p);
    void* Vfunc9(void*);
    void* Vfunc10(void* p);
    int field_c; // +0xc
};

class CTaskComplexUseClosestFreeScriptedAttractorRun : public CTaskComplexUseClosestFreeScriptedAttractor { // vtable 0x8a5460
public:
    CTaskComplexUseClosestFreeScriptedAttractorRun() : CTaskComplexUseClosestFreeScriptedAttractor(0) { field_c = 6; } // inline: rebuilt from the copy in Vfunc1
    int GetTaskType();
    CTask* Clone();
};

class CTaskComplexUseClosestFreeScriptedAttractorSprint : public CTaskComplexUseClosestFreeScriptedAttractor { // vtable 0x8a5490
public:
    CTaskComplexUseClosestFreeScriptedAttractorSprint() : CTaskComplexUseClosestFreeScriptedAttractor(0) { field_c = 7; } // inline: rebuilt from the copy in Vfunc1
    int GetTaskType();
    CTask* Clone();
};

class CTaskComplexUseEffect : public CTaskComplex { // vtable 0x8b9018 (0x24)
public:
    CTaskComplexUseEffect(char* fx, CEntity* e); // 0x654510
    ~CTaskComplexUseEffect();                    // 0x654590 (deleting 0x65b550)
    CTask* Clone();                              // 0x658cf0
    int GetTaskType();
    bool Vfunc6(void* ped, int prio, void* event); // 0x654610
    void* Vfunc8(void* ped);                     // 0x654750
    void* Vfunc9(void* ped);                     // 0x654790
    void* Vfunc10(void* ped);                    // 0x654890
    char* field_c;          // +0xc the 2d effect
    CEntity* field_10;      // +0x10 its entity (registered)
    class CPedAttractor* field_14; // +0x14 the attractor in use
    CEntity* field_18;      // +0x18 the ped (registered)
    int field_1c;           // +0x1c 4
    bool field_20;          // +0x20 do not use the attractor again
};

class CTaskComplexUseEffectRunning : public CTaskComplexUseEffect { // vtable 0x8b954c
public:
    int GetTaskType();
};

class CTaskComplexUseEffectSprinting : public CTaskComplexUseEffect { // vtable 0x8b957c
public:
    int GetTaskType();
};

class CTaskComplexUseGoggles : public CTaskComplex { // vtable 0x8b944c
public:
    ~CTaskComplexUseGoggles() {}
    CTaskComplexUseGoggles();
    int GetTaskType();
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
};

class CTaskComplexUseMobilePhone : public CTaskComplex { // vtable 0x8b93f0
public:
    int GetTaskType();
};

class CTaskComplexUsePairedAttractor : public CTaskComplex { // vtable 0x8b91c4
public:
    CTask* Clone(); // 0x659510
    ~CTaskComplexUsePairedAttractor() {}
    CTaskComplexUsePairedAttractor(int);
    int GetTaskType();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    int field_c; // +0xc
    int field_10; // +0x10
    char field_14; // +0x14
    char pad_15[0x3];
    int field_18; // +0x18
    int field_1c; // +0x1c
    int field_20; // +0x20
};

class CTaskComplexUseScriptedAttractor : public CTaskComplex { // vtable 0x8b9254
public:
    CTask* Clone(); // 0x659670
    ~CTaskComplexUseScriptedAttractor() {}
    CTaskComplexUseScriptedAttractor(int);
    int GetTaskType();
    void* Vfunc8(void* p);
    void* Vfunc10(void* p);
    void* Vfunc9(void*);
    int field_c; // +0xc
};

class CTaskComplexUseScriptedBrain : public CTaskComplex { // vtable 0x8b951c
public:
    void* Vfunc10(void* p); // 0x6580e0
    void* Vfunc9(void* p); // 0x658010
    void* Vfunc8(void* p); // 0x657f20
    bool Vfunc6(void* a, int b, void* c); // 0x657ec0
    CTask* Clone(); // 0x659b30
    ~CTaskComplexUseScriptedBrain();
    int GetTaskType();
    char pad_c[0xc];
    int field_18; // +0x18
};

class CTaskComplexUseSequence : public CTaskComplex { // vtable 0x8b94c4
public:
    int GetTaskType();
    void* Vfunc10(void* p);
};

class CTaskComplexUseSwatRope : public CTaskComplex { // vtable 0x8ba6c4
public:
    void* Vfunc10(void* p); // 0x681b50
    void* Vfunc9(void* p); // 0x681ae0
    void* Vfunc8(void* p); // 0x681a20
    bool Vfunc6(void* a, int b, void* c); // 0x6807a0
    CTask* Clone(); // 0x680f50
    ~CTaskComplexUseSwatRope() {}
    CTaskComplexUseSwatRope(int);
    int GetTaskType();
    int field_c; // +0xc
    float field_10; // +0x10
    unsigned char field_14; // +0x14
    char pad_15[0x3];
    int field_18; // +0x18
};

class CTaskComplexUseWaterCannon : public CTaskComplex { // vtable 0x8ba6fc
public:
    ~CTaskComplexUseWaterCannon() {}
    CTaskComplexUseWaterCannon(int);
    int GetTaskType();
    CTask* Clone();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    int field_c; // +0xc
};

class CTaskComplexWaitAtAttractor : public CTaskComplex { // vtable 0x8b904c
public:
    CTask* Clone(); // 0x659200
    ~CTaskComplexWaitAtAttractor() {}
    CTaskComplexWaitAtAttractor(int, int);
    int GetTaskType();
    void* Vfunc8(void* p);
    void* Vfunc10(void* p);
    void* Vfunc9(void*);
    int field_c; // +0xc
    int field_10; // +0x10
};

class CTaskComplexWaitForBackup : public CTaskComplex { // vtable 0x8bc0f8
public:
    void* Vfunc9(void* p); // 0x6c74d0
    void* Vfunc8(void* p); // 0x6c7270
    CTask* Clone(); // 0x6c6710
    ~CTaskComplexWaitForBackup();
    int GetTaskType();
    void* Vfunc10(void* p);
    char pad_c[0x4];
    CReferenced* field_10; // +0x10
    CReferenced* field_14; // +0x14
};

class CTaskComplexWaitForBus : public CTaskComplex { // vtable 0x8b90dc
public:
    CTask* Clone(); // 0x659320
    ~CTaskComplexWaitForBus() {}
    CTaskComplexWaitForBus();
    int GetTaskType();
    void* Vfunc10(void* p);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    int field_c; // +0xc
};

class CTaskComplexWaitForDryWeather : public CTaskComplex { // vtable 0x8b90ac
public:
    CTask* Clone(); // 0x6592d0
    ~CTaskComplexWaitForDryWeather() {}
    CTaskComplexWaitForDryWeather();
    int GetTaskType();
    void* Vfunc10(void* p);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
};

class CTaskComplexWaitForPed : public CTaskComplex { // vtable 0x8bb99c
public:
    void* Vfunc10(void* p); // 0x6af970
    void* Vfunc9(void* p); // 0x6af8e0
    CTask* Clone(); // 0x6afe50
    ~CTaskComplexWaitForPed();
    int GetTaskType();
    bool Vfunc6(void* a, int b, void* c);
    void* Vfunc8(void* p);
    CTaskComplexWaitForPed(CReferenced* ped, float r, int time, char a); // 0x6af7e0
    CReferenced* field_c; // +0xc
    float field_10;       // +0x10
    int field_14;         // +0x14
    char field_18;        // +0x18
    int field_1c;         // +0x1c timer start
    int field_20;         // +0x20 timer interval
    char field_24;        // +0x24 timer started
    char field_25;        // +0x25 timer reset
    char pad_26[2];
    int field_28;         // +0x28 frame counter (0..10)
};
typedef char CTaskComplexWaitForPed_size_check[sizeof(CTaskComplexWaitForPed) == 0x2c ? 1 : -1];

class CTaskComplexWalkAlongsidePed : public CTaskComplex { // vtable 0x8bb96c
public:
    void* Vfunc10(void* p); // 0x6b1bc0
    void* Vfunc9(void* p); // 0x6b2190
    void* Vfunc8(void* p); // 0x6b2280
    bool Vfunc6(void* a, int b, void* c); // 0x6af7b0
    CTask* Clone(); // 0x6afdc0
    ~CTaskComplexWalkAlongsidePed();
    int GetTaskType();
    CTaskComplexWalkAlongsidePed(CReferenced* ped, float r); // 0x6af6d0
    CTask* Func_6b1a60(int type, void* ped); // 0x6b1a60 the sub task of a type (0x2c0 leave car, 0x38b seek the ped, 0xcb stand still)
    CReferenced* field_c; // +0xc the ped walked with
    float field_10;       // +0x10
    CVector field_14;     // +0x14
};

class CTaskComplexWalkRoundBuildingAttempt : public CTaskComplex { // vtable 0x8ba444
public:
    void* Vfunc10(void* p); // 0x67f190
    void* Vfunc9(void* p); // 0x67afe0
    void* Vfunc8(void* p); // 0x67dd40
    bool Vfunc6(void* a, int b, void* c); // 0x67afb0
    CTask* Clone(); // 0x67c430
    CTaskComplexWalkRoundBuildingAttempt(char moveState, CVector* target, CVector* a, CVector* b, bool headOn); // 0x67ad30
    CTaskComplexWalkRoundBuildingAttempt(char moveState, CReferenced* entity, CVector* offset, CVector* a, CVector* b,
                                         bool headOn); // 0x67ae30
    ~CTaskComplexWalkRoundBuildingAttempt();
    int GetTaskType();
    CTask* CreateSubTask(int type, void* ped); // 0x67b300
    void OffsetAlongDetourDirection(CVector* point); // 0x67b2b0
    void Func_67b1c0(CPed* ped, CVector* out); // 0x67b1c0
    void Func_67de80(CPed* ped); // 0x67de80
    void Func_67ed50(void* ped);               // 0x67ed50 (slot 10 while bit 1 is clear)
    int field_c; // +0xc point route (pool 0xc018c8)
    int field_10; // +0x10 point route
    CVector field_14; // +0x14 target (position ctor)
    CVector field_20; // +0x20
    CVector field_2c; // +0x2c flattened (z = 0) and normalised
    CReferenced* field_38; // +0x38 entity (entity ctor)
    CVector field_3c; // +0x3c offset from field_38
    char field_48; // +0x48 move state
    unsigned char field_49_0 : 1; // +0x49 bit 0 head-on
    unsigned char field_49_1 : 1;
    unsigned char field_49_2 : 1; // set by the entity ctor
    unsigned char field_49_3 : 1;
    unsigned char field_49_4 : 1;
    unsigned char field_49_5 : 1;
    char field_4a; // +0x4a
};
typedef char CTaskComplexWalkRoundBuildingAttempt_size_check[sizeof(CTaskComplexWalkRoundBuildingAttempt) == 0x4c ? 1 : -1];

class CTaskComplexWalkRoundCar : public CTaskComplex { // vtable 0x8ba414
public:
    CTaskComplexWalkRoundCar(char moveState, CVector* target, CReferenced* car,
                             bool adjustTarget, unsigned char side); // 0x67a7e0
    void SetCar(CReferenced* car, unsigned char side); // 0x67a8c0
    CTask* FollowRoute(CPed* ped); // 0x67a900
    float BuildRoute(CPed* ped); // 0x67ab70
    float BuildUprightRoute(CPed* ped); // 0x67d9f0
    float Func_67ed30(CPed* ped); // 0x67ed30
    void* Vfunc10(void* p); // 0x67a990
    void* Vfunc9(void* p); // 0x67f410
    void* Vfunc8(void* p); // 0x67d9b0
    CTask* Clone(); // 0x67c3a0
    ~CTaskComplexWalkRoundCar();
    int GetTaskType();
    char field_c; // +0xc
    unsigned char field_d; // +0xd
    unsigned char field_e; // +0xe
    char pad_f;
    CVector field_10; // +0x10
    CReferenced* field_1c; // +0x1c
    int field_20; // +0x20
    unsigned field_24; // +0x24
    unsigned field_28; // +0x28
    char field_2c; // +0x2c
    char field_2d; // +0x2d
    char pad_2e[2];
    CVector field_30; // +0x30
    CVector field_3c; // +0x3c
    CVector field_48; // +0x48
    int field_54; // +0x54
};
typedef char CTaskComplexWalkRoundCar_size_check[sizeof(CTaskComplexWalkRoundCar) == 0x58 ? 1 : -1];

class CTaskComplexWalkRoundFire : public CTaskComplex { // vtable 0x8ba504
public:
    CTaskComplexWalkRoundFire(int moveState, CVector* fireCenter, float fireRadius, CVector* destination);
    ~CTaskComplexWalkRoundFire();
    CTask* Clone();
    int GetTaskType();
    void* Vfunc8(void* p);
    void* Vfunc9(void* p);
    void* Vfunc10(void* p);
    void FindDetourPoint(CPed* ped, CVector* out);
    int moveState; // +0xc
    CVector fireCenter; // +0x10
    float fireRadius; // +0x1c
    CVector destination; // +0x20
    CVector start; // +0x2c
};
typedef char CTaskComplexWalkRoundFire_size_check[sizeof(CTaskComplexWalkRoundFire) == 0x38 ? 1 : -1];

class CTaskComplexWalkRoundObject : public CTaskComplex { // vtable 0x8ba474
public:
    ~CTaskComplexWalkRoundObject();
    CTaskComplexWalkRoundObject(int, int*, int); // 0x67b6f0
    int GetTaskType();
    CTask* Clone();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    void* FollowRoute(void* ped); // 0x67b820
    float BuildRoute(class CPed* ped); // 0x67b8b0
    void* CreateSubTask(int type, void* ped); // 0x67b980
    int field_c; // +0xc
    int field_10; // +0x10
    char pad_14[0x8];
    int field_1c; // +0x1c
    int field_20; // +0x20
    unsigned timerStart; // +0x24
    unsigned timerDuration; // +0x28
    unsigned char timerStarted; // +0x2c
    unsigned char timerReset; // +0x2d
    char pad_2e[2];
    CVector obstaclePosition; // +0x30
    CVector obstacleForward; // +0x3c
    CVector obstacleRight; // +0x48
};
typedef char CTaskComplexWalkRoundObject_size_check[sizeof(CTaskComplexWalkRoundObject) == 0x54 ? 1 : -1];

class CTaskComplexWanderFlee : public CTaskComplexWander { // vtable 0x8ba7c4
public:
    CTaskComplexWanderFlee(int a0, unsigned char a1) : CTaskComplexWander(a0, a1, 0, 0.5f) {} // inline: rebuilt from the copy in Vfunc1
    ~CTaskComplexWanderFlee() {} // ??_G 0x6850b0 stores the vtable
    int Vfunc11();               // 0x682f00
    void Vfunc12(void* ped);     // 0x682f10
    void* Func_69feb0(void*); // 0x69feb0
    void* Vfunc10(void*);
    CTask* Clone();
    int field_c; // +0xc
    unsigned char field_10; // +0x10
    char pad_11[0x16];
    char field_27; // +0x27
};

class CTaskComplexWanderGang : public CTaskComplexWander { // vtable 0x8bb2bc
public:
    CTaskComplexWanderGang(int moveState, unsigned char dir, int time, bool b, float r); // 0x699640
    CTask* Clone();             // 0x69bbf0
    int Vfunc11();              // 0x6996b0
    void Vfunc12(void* ped);    // 0x6996c0
    char pad_c[0x28 - 0xc];     // CTaskComplexWander's data (declared by no one yet)
    int field_28;               // +0x28 timer start
    int field_2c;               // +0x2c timer interval
    char field_30;              // +0x30 timer started
    char field_31;              // +0x31
    char pad_32[2];
    int field_34;               // +0x34
};

class CTaskComplexWanderStandard : public CTaskComplexWander { // vtable 0x8a3ab4
public:
    CTask* Clone();            // 0x493e20
    int Vfunc11();             // 0x493ec0
    void Vfunc12(void* ped);   // 0x69d0f0
    CTaskComplexWanderStandard(int a, char b, char c); // 0x493dd0
    ~CTaskComplexWanderStandard() {}                   // 0x493ed0 (deleting)
};

class CTaskComplexWanderCriminal : public CTaskComplexWander { // vtable 0x8a3af4
public:
    int Vfunc11();             // 0x493ff0
    void Vfunc12(void* ped);   // 0x69a340
    CTaskComplexWanderCriminal(int a, char b, char c); // 0x493f00
    ~CTaskComplexWanderCriminal() {}                   // 0x494000 (deleting)
};

class CTaskComplexWanderProstitute : public CTaskComplexWanderStandard { // vtable 0x8bb32c
public:
    void* Func_69f0e0(void*); // 0x69f0e0
    void* Vfunc9(void*);
};

class CTaskGangHasslePed : public CTaskComplex { // vtable 0x8bab54
public:
    CTaskGangHasslePed(CPed* target, int mode, int minTime, int maxTime);
    void* Vfunc10(void* p); // 0x688820
    void* Vfunc9(void* p); // 0x68d020
    void* Vfunc8(void* p); // 0x68cf60
    CTask* Clone(); // 0x68aa30
    ~CTaskGangHasslePed();
    int GetTaskType();
    CReferenced* field_c; // +0xc
    int mode;             // +0x10
    int minTime;          // +0x14
    int maxTime;          // +0x18
    char field_1c;        // +0x1c animation block reference held
    unsigned timerStart;  // +0x20
    int timerInterval;    // +0x24
    bool timerStarted;    // +0x28
    bool timerReset;      // +0x29
};
typedef char CTaskGangHasslePed_size_check[sizeof(CTaskGangHasslePed) == 0x2c ? 1 : -1];

class CTaskGangHassleVehicle : public CTaskComplex { // vtable 0x8bab24
public:
    CTaskGangHassleVehicle(CReferenced* veh, int unused, char a, float r1, float r2); // 0x6882d0
    ~CTaskGangHassleVehicle(); // 0x688370
    CTask* Clone();            // 0x688410
    int GetTaskType();
    void* Vfunc8(void* p);     // 0x6884c0
    void* Vfunc9(void* p);     // 0x68dea0
    void* Vfunc10(void* p);    // 0x68c370
    void Func_68cdc0();        // 0x68cdc0 (after a seat was taken)
    char pad_c[0x4];
    CReferenced* field_10; // +0x10 the vehicle
    int field_14;          // +0x14 seat taken in it (-1 none)
    char field_18;         // +0x18
    char pad_19[3];
    float field_1c;        // +0x1c
    float field_20;        // +0x20
    CVector field_24;      // +0x24 offset tracked
    char field_30;         // +0x30 the gangs anim block referenced
    char field_31;         // +0x31 state
    char pad_32[2];
    CReferenced* field_34; // +0x34 the vehicle's driver
    unsigned field_38;     // +0x38 timer start
    int field_3c;          // +0x3c timer interval
    char field_40;         // +0x40 timer started
    char field_41;         // +0x41 timer reset
    char pad_42[2];
};
typedef char CTaskGangHassleVehicle_size_check[sizeof(CTaskGangHassleVehicle) == 0x44 ? 1 : -1];

class CTaskGoToVehicleAndLean : public CTaskComplex { // vtable 0x8bac2c
public:
    void* Vfunc10(void* p); // 0x68e170
    void* Vfunc9(void* p); // 0x68e030
    void* Vfunc8(void* p); // 0x68d3a0
    bool Vfunc6(void* a, int b, void* c); // 0x68d300
    CTask* Clone(); // 0x68ab70
    ~CTaskGoToVehicleAndLean();
    int GetTaskType();
    CTaskGoToVehicleAndLean(CReferenced* veh, int a); // 0x6896d0
    void Func_6897c0(void* ped);            // 0x6897c0 frees the vehicle's lean flag, aborts the sub task
    CVector Func_68d5b0(void* ped);         // 0x68d5b0 the lean position beside the vehicle (sets field_15)
    CReferenced* field_c; // +0xc the vehicle
    int field_10; // +0x10
    char field_14; // +0x14 gangs anim block referenced
    char field_15; // +0x15 side (1: the bounding box max x)
    char pad_16[0x2];
    CVector field_18; // +0x18 lean position
};

class CTaskInteriorBeInHouse : public CTaskComplex { // vtable 0x8bb3c8
public:
    ~CTaskInteriorBeInHouse() {}
    CTaskInteriorBeInHouse(int);
    int GetTaskType();
    void* Vfunc10(void* p);
    CTask* Clone();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    int field_c; // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
};

class CTaskInteriorBeInOffice : public CTaskComplex { // vtable 0x8bb404
public:
    ~CTaskInteriorBeInOffice() {}
    CTaskInteriorBeInOffice(int);
    int GetTaskType();
    void* Vfunc10(void* p);
    CTask* Clone();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    int field_c; // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
};

class CTaskInteriorBeInShop : public CTaskComplexWander { // vtable 0x8bb434
public:
    int GetTaskType();
};

class CTaskInteriorGoToInfo : public CTaskComplex { // vtable 0x8bb4b4
public:
    ~CTaskInteriorGoToInfo() {}
    CTaskInteriorGoToInfo(int, int, char);
    int GetTaskType();
    CTask* Clone();
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    int field_c; // +0xc
    int field_10; // +0x10
    char field_14; // +0x14
};

class CTaskInteriorShopKeeper : public CTaskComplex { // vtable 0x8bb484
public:
    void* Vfunc10(void* p); // 0x6a0ac0
    void* Vfunc9(void* p); // 0x6a19a0
    void* Vfunc8(void* p); // 0x6a1930
    CTask* Clone(); // 0x6a0a30
    ~CTaskInteriorShopKeeper() {}
    CTaskInteriorShopKeeper(int, char);
    int GetTaskType();
    char field_c; // +0xc
    char pad_d[0x3];
    int field_10; // +0x10
    char field_14; // +0x14
    char pad_15[0x3];
    int field_18; // +0x18
    int field_1c; // +0x1c
};

class CTaskInteriorUseInfo : public CTaskComplex { // vtable 0x8bb4e4
public:
    CTaskInteriorUseInfo(int a0, int a1, int a2, char a3) { field_c = a0; field_10 = a1; field_14 = a2; field_18 = a3; } // inline: rebuilt from the copy in Vfunc1
    int GetTaskType();
    CTask* Clone();
    bool Vfunc6(void*, int, void*);
    void* Vfunc8(void*);
    void* Vfunc9(void*);
    void* Vfunc10(void*);
    int field_c; // +0xc
    int field_10; // +0x10
    int field_14; // +0x14
    char field_18; // +0x18
};
