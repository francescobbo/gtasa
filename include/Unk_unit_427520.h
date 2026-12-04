#pragma once

// Unit-specific helper declarations for src/unit_427520.cpp rough drafts.

struct CVector_427520 {
    float x, y, z;
    void Normalise(); // 0x5b3380
};

struct CPathFind_427520 {
    void DoPathSearch(int pathType, float sx, float sy, float sz, unsigned startNode,
                      float tx, float ty, float tz, unsigned* outNodes, short* outCount,
                      int maxNodes, float* outDist, float maxDist, unsigned* targetNode,
                      float maxTargetDist, bool oneSideOnly, unsigned forbiddenNode,
                      bool includeWater, bool waterOnly);                      // 0x455230
    void FindCarPathLink(unsigned short* out, unsigned nodeA, unsigned nodeB); // 0x454fc0
};

struct CCarPathLink_427520 {
    float OneWayLaneOffset(); // 0x451470
};

struct CPlaceable_427520 {
    void AllocateMatrix();             // 0x560570
    void UpdateMatrix(void* matrix);   // 0x5600f0
    float* GetPosition();              // 0x404b30
    float* GetForward(float* out);     // 0x41dbf0
    void SetPosn(const float* pos);    // 0x4259e0
    void CopyMatrix(void* srcMatrix);  // 0x5b1e10
    void RegisterReference(void* ref); // 0x568e60
};

struct CVehicle_427520 {
    char IsDriverOrSomething();                                                // 0x70be30
    float GetSpeed();                                                          // 0x408600
    void FireWeapon();                                                         // 0x7712e0
    void* CtorAutomobile(int modelIndex, int createdBy, bool setupSuspension); // 0x6def80
    void SetupSuspensionLines();                                               // 0x6ddb50
    void SetupBikeSuspension();                                                // 0x6edb00
    float GetHeightAboveRoad();                                                // 0x546c30
    char IsOnScreen();                                                         // 0x544140
    void SetSirenOrAlarm(int v);                                               // 0x70c480
    float* GetSpawnPos(float* out);                                            // 0x421b80
};

struct CAutoPilot_427520 {
    void PopPathNode(); // 0x41c7a0
};

struct CTaskManager_427520 {
    int* GetActiveTask();                          // 0x6ad8d0
    void SetTask(void* task, int slot, int force); // 0x6add10
};

struct CTask_427520 {
    void* CtorKillPedOnFoot(void* target, int a2, float a3);     // 0x660310
    void* CtorLeaveAnyCar(int delay, bool sensible, bool force); // 0x422340
    void CtorComplexBase();                                      // 0x639a30
};

struct CEvent_427520 {
    void* CtorAcquaintance(void* ped); // 0x4b7090
    void AddEvent(void* ev, bool b);   // 0x4b2b30
    void DtorAcquaintance();           // 0x4b7100
};
