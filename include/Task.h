#pragma once
struct CVector;
class CEntity;
class CPed;
// Bases of the AI task classes (RTTI: CTask, CTaskSimple, CTaskComplex). The base unit is
// 0x6399c0-0x639d37 (src/tasks/Task.cpp): out-of-line ctors/dtors, CTaskComplex slot 7,
// the task pool instances and CTask::operator new/delete (derived ??_G call 0x639c10).
// Slot names: Vfunc<N> placeholders except these, named from behaviour (all overrides in
// build/classes.tsv, 2026-11 refactor survey):
//   1 Clone:       306 overrides, every one builds `new X(fields)` of its own class
//   2 GetSubTask:  CTaskSimple returns NULL, CTaskComplex returns its owned field_8
//   4 GetTaskType: 283 overrides, each `mov eax,<const>; ret`, unique per class
//   CTaskComplex 7 SetSubTask: 0x639ab0 replaces field_8 and sets the new child's +0x4 = this,
//   so +0x4 is the parent task (field `parent`).
// Signatures of the other slots come from the trivial overrides (ret imm = args, al = bool,
// eax = int/pointer, fld = float).
#include "Pool.h"

struct CTaskPoolSlot { char data[0x80]; };      // index = offset >> 7 (0x639be0)
extern ObjectPool<CTaskPoolSlot>* g_taskPool;  // 0xc018c0

class CTask {
public:
    CTask() : parent(0) {}
    virtual ~CTask();                  // 0x6399c0
    virtual CTask* Clone() = 0;        // overrides build a new task of their own class from their fields
    virtual CTask* GetSubTask() = 0;   // CTaskComplex: field_8, CTaskSimple: NULL
    virtual bool   IsSimple() = 0;     // CTaskSimple: true, CTaskComplex: false (0x440cf0, 0x422390)
    virtual int    GetTaskType() = 0;  // a per-class constant
    virtual void   Vfunc5(void* p) {}  // 0x422370
    virtual bool   Vfunc6(void* a, int b, void* c) = 0;

    static void* operator new(unsigned int size); // 0x639c00
    static void operator delete(void* p);         // 0x639c10
    void* Func_656d50(int a);  // 0x656d50 ctor (task type 0x640)  (from unit_4724f0.cpp)
    void Func_656ee0(char* ped); // 0x656ee0  (from unit_4724f0.cpp)
    void* Func_6896d0(void* a, int b); // 0x6896d0 (0x24 bytes)  (from unit_617381.cpp)
    void Func_689740();                // 0x689740 dtor  (from unit_617381.cpp)
    void* Func_6882d0(void* veh, int a, int b, float c, float d); // 0x6882d0 CTaskGangHassleVehicle (0x18)  (from unit_617381.cpp)
    void Func_688370();                                // 0x688370 dtor  (from unit_617381.cpp)
    void* Ctor(CPed* o, int a, int b);          // 0x689290 CTaskComplexSignalAtPed (0x18)  (from unit_617381.cpp)
    void Func_689310();                                // 0x689310 dtor  (from unit_617381.cpp)
    void Func_6c06f0(float a, float b); // 0x6c06f0  (from unit_6939c0.cpp)
    bool Func_63bc20();                           // 0x63bc20  (from TaskSimplePlayerOnFoot.cpp)
    bool Func_63bc70(); // 0x63bc70 (on the ducking task, 0x6452c0)
    void Func_6c07e0(); // 0x6c07e0 (on the ducking task, 0x6456d0)
    void Func_63be20(CEntity* target, char mode); // 0x63be20  (from TaskSimplePlayerOnFoot.cpp)
    void Func_63dad0(CPed* ped);                  // 0x63dad0  (from TaskSimplePlayerOnFoot.cpp)
    void Func_63db60(CPed* ped, CEntity* target, char mode); // 0x63db60  (from TaskSimplePlayerOnFoot.cpp)
    bool Func_63dbc0();                           // 0x63dbc0  (from TaskSimplePlayerOnFoot.cpp)
    void Func_63f430(char a, int b, int c);       // 0x63f430  (from TaskSimplePlayerOnFoot.cpp)
    void Func_4c5720(float a); // 0x4c5720  (from unit_4c5f0e.cpp)
    char* Func_65df20(); // 0x65df20  (from unit_40ff50.cpp)
    void Func_6bf420(int a, int b, int c, int d); // 0x6bf420  (from unit_4c12b0.cpp)
    void Func_6bf440(); // 0x6bf440  (from AEPedSpeechAudioEntity.cpp)
    void Func_6a5aa0(char* ped, CVector* pos); // 0x6a5aa0  (from unit_516ff4.cpp)
    void Func_6a45f0(int ped);   // 0x6a45f0  (from Ped.cpp)
    void Func_6a6fd0(CPed* ped); // 0x6a6fd0  (from Ped.cpp)
    void Func_6b7940(CPed* ped); // 0x6b7940  (from Ped.cpp)
    void Func_6ab620(CPed* ped); // 0x6ab620  (from Ped.cpp)
    void* Ctor_6b0800(const char* name, void* target, unsigned char b, float f, int n, CVector v); // 0x6b0800 (0x78)  (from unit_617381.cpp)
    void Func_6b08b0();                                                                             // 0x6b08b0 dtor  (from unit_617381.cpp)
    void Ctor_654510(void* fx, void* entity);                                // 0x654510 CTaskComplexUseEffect  (from unit_4c12b0.cpp)
    void Ctor_6842c0(void* e, bool a, float b, int c, int d, float f);       // 0x6842c0 CTaskComplexSmartFleeEntity  (from unit_4c12b0.cpp)
    void Ctor_689a60(void* a, unsigned char b);                              // 0x689a60 (0x30)  (from unit_4c12b0.cpp)
    void Ctor_6b08c0(const char* name, void* target, char b, float f, int c, int d, int e, CVector v); // 0x6b08c0 (0x78)  (from unit_4c12b0.cpp)
    void Ctor_494270(int time);                                          // 0x494270  (from unit_4c5f0e.cpp)
    void Ctor_4c1780();                                                  // 0x4c1780  (from unit_4c5f0e.cpp)
    void Ctor_4c1850();                                                  // 0x4c1850  (from unit_4c5f0e.cpp)
    void Ctor_639fd0(int a, int b, float c, short d, const char* name, char e); // 0x639fd0 CTaskSimpleRunAnim  (from unit_4c5f0e.cpp)
    void Ctor_63eff0(void* e, int a, int b, int c, int d, int time);     // 0x63eff0  (from unit_4c5f0e.cpp)
    void Ctor_640c70(void* e, int time, int a, int b, int c, int d);     // 0x640c70  (from unit_4c5f0e.cpp)
    void Ctor_640da0(void* e);                                           // 0x640da0  (from unit_4c5f0e.cpp)
    void Ctor_641740(void* e, int a, float r, int b, int c, int d);      // 0x641740  (from unit_4c5f0e.cpp)
    void Ctor_654f40();                                                  // 0x654f40 CTaskComplexSequence  (from unit_4c5f0e.cpp)
    bool AddTask_6550a0(CTask* t);                                       // 0x6550a0 (on a sequence)  (from unit_4c5f0e.cpp)
    void Ctor_656ba0(int a);                                             // 0x656ba0 CTaskComplexUseClosestFreeScriptedAttractor  (from unit_4c5f0e.cpp)
    void Ctor_657940(int i);                                             // 0x657940  (from unit_4c5f0e.cpp)
    void Ctor_65f0d0(void* veh, int a, int b, char c, char d);           // 0x65f0d0 CTaskComplexLeaveCar  (from unit_4c5f0e.cpp)
    void Ctor_660310(void* veh, int style, float speed);                 // 0x660310 CTaskComplexCarDriveWander  (from unit_4c5f0e.cpp)
    void Ctor_6604a0(void* veh, int a, int b, int c, float d);           // 0x6604a0 CTaskComplexCarDriveMission  (from unit_4c5f0e.cpp)
    void Ctor_683500(void* e, bool a, float b, int c, int d, float f);   // 0x683500  (from unit_4c5f0e.cpp)
    void Ctor_684b40(void* e, bool a, float b, int c, int d, int g, float h, int i, float j); // 0x684b40  (from unit_4c5f0e.cpp)
    void Ctor_6b9020(int a, int b);                                      // 0x6b9020 CTaskComplexKillCriminal  (from unit_4c5f0e.cpp)
    void Ctor_6c0290(int a, int time, int b);                            // 0x6c0290  (from unit_4c5f0e.cpp)
    void Ctor_6c32b0(void* e, float a, float b);                         // 0x6c32b0  (from unit_4c5f0e.cpp)
    void Ctor_65f5e0(void* veh, int door, int delay, int a);             // 0x65f5e0 (0x1c)  (from unit_4c5f0e.cpp)
    void Ctor_65fa40(void* veh, int door);                               // 0x65fa40 (0x20)  (from unit_4c5f0e.cpp)
    void Ctor_65f7a0(void* veh, CVector* pos, int door, int delay, int a); // 0x65f7a0 (0x28)  (from unit_4c5f0e.cpp)
    void Ctor_641bc0(void* veh, int a, int b, int c);                    // 0x641bc0 (0x20)  (from unit_4c5f0e.cpp)
    void Ctor_642070(void* ped);                                         // 0x642070 (0x10)  (from unit_4c5f0e.cpp)
    void Ctor_4987d0(int a);                                             // 0x4987d0 (0x24)  (from unit_4c5f0e.cpp)
    void Ctor_6528a0(int a, unsigned char b);                            // 0x6528a0 CTaskSimpleDead (0x10)  (from unit_4c12b0.cpp)
    void Ctor_6c5ce0(void* ped);                                         // 0x6c5ce0 CTaskComplexInvestigateDeadPed (0x3c)  (from unit_4c12b0.cpp)
    void Ctor_688710(void* ped, int a, int b, int c);                    // 0x688710 CTaskGangHasslePed (0x2c)  (from unit_4c12b0.cpp)
    void Ctor_6a37a0();                                                  // 0x6a37a0 CTaskComplexGetUpAndStandStill (0xc)  (from unit_4c12b0.cpp)
    void Ctor_6960b0(CVector* pos, void* entity);                        // 0x6960b0 CTaskComplexInvestigateDisturbance (0x1c)  (from unit_4c12b0.cpp)
    void Ctor_65efe0(void* veh);                                         // 0x65efe0 CTaskComplexStealCar (0x20)  (from unit_4c12b0.cpp)
    void Ctor_6575d0();                                                  // 0x6575d0 CTaskComplexInWater (0xc)  (from unit_4c12b0.cpp)
    void Ctor_6a0e00(int a, int b, int c, unsigned char d);              // 0x6a0e00 CTaskInteriorUseInfo (0x1c)  (from unit_4c12b0.cpp)
    void Ctor_6b8c90();                                                  // 0x6b8c90 CTaskComplexPolicePursuit (0x18)  (from unit_4c12b0.cpp)
    void Ctor_6b8bb0(void* ped);                                         // 0x6b8bb0 CTaskComplexArrestPed (0x24)  (from unit_4c12b0.cpp)
    void Ctor_682f40(CVector* pos, bool a, float r, int b);              // 0x682f40 CTaskComplexFleePoint (0x3c)  (from unit_4c12b0.cpp)
    void Ctor_67bea0(int a, CVector* pos, float r, int* target);         // 0x67bea0 CTaskComplexWalkRoundFire (0x38)  (from unit_4c12b0.cpp)
    void Ctor_6c64f0();                                                  // 0x6c64f0 CTaskComplexExtinguishFires (0x10)  (from unit_4c12b0.cpp)
    void Func_6c0680(void* ped);                                         // 0x6c0680 on a CTaskSimpleDuck (0x19f)  (from unit_4c12b0.cpp)
    void Ctor_689fa0(int a);                                             // 0x689fa0 CTaskComplexGangJoinRespond (0x14)  (from unit_4c12b0.cpp)
    void Func_639a30();                               // 0x639a30 CTaskComplex ctor  (from unit_656b20.cpp)
    void* Func_651550(int time, bool a, bool b, float r); // 0x651550 CTaskSimpleStandStill (0x20)  (from unit_656b20.cpp)
    void* Func_653540(int time, bool b, bool c);      // 0x653540 CTaskComplexSitDownThenIdleThenStandUp (0x14)  (from unit_656b20.cpp)
    void* Func_6542a0(int a, unsigned char b);        // 0x6542a0 CTaskComplexSunbathe (0x38)  (from unit_656b20.cpp)
    void* Func_654c80();                              // 0x654c80 CTaskComplexWaitForBus (0x10)  (from unit_656b20.cpp)
    void* Func_655760(void* attractor);               // 0x655760 CTaskComplexUseScriptedAttractor (0x10)  (from unit_656b20.cpp)
    void* Func_657e10(char* brain);                   // 0x657e10 CTaskComplexUseScriptedBrain (0x1c)  (from unit_656b20.cpp)
    void Func_6a70c0(CPed* ped);                        // 0x6a70c0  (from unit_6a51e0.cpp)

    CTask* parent; // +0x4, set by CTaskComplex::SetSubTask (0x639ab0)
};

class CTaskSimple : public CTask {
public:
    CTaskSimple();                     // 0x639a10
    ~CTaskSimple();                    // 0x639a20
    CTask* GetSubTask() { return 0; }  // 0x440ce0
    bool   IsSimple() { return true; } // 0x440cf0
    virtual bool Vfunc7(void* p) = 0;
    virtual bool Vfunc8(void* p) { return false; } // 0x440d00
};

class CTaskComplex : public CTask {
public:
    CTaskComplex();                     // 0x639a30
    ~CTaskComplex();                    // 0x639a50
    CTask* GetSubTask() { return field_8; } // 0x422380
    bool   IsSimple() { return false; } // 0x422390
    bool   Vfunc6(void* a, int b, void* c) { return field_8->Vfunc6(a, b, c); } // 0x4223a0
    virtual void  SetSubTask(CTask* t); // 0x639ab0: replaces (deletes) field_8, sets t->parent
    virtual void* Vfunc8(void* p) = 0;
    virtual void* Vfunc9(void* p) = 0;
    virtual void* Vfunc10(void* p) = 0;

    CTask* field_8; // +0x8, owned (deleted by the dtor and SetSubTask)
};
