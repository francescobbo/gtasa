#pragma once
// The ped event handler (CPedIntelligence +0x34?: ped +0x0, history +0x4, response tasks +0x20..+0x30)
// and what it uses; placeholder names. Functions in unit_4c12b0.cpp and EventHandler.cpp.
#include "Event.h"
#include "Task.h"

struct CEventGroup_4cd {
    void Remove(CEvent* e);                    // 0x4b2cb0
    void TickEvents();                         // 0x4b2de0
    void Compact();                            // 0x4b2e00
    void RemoveInvalidEvents(bool onlyScript); // 0x4b2e60
    CEvent* GetHighestPriorityEvent();         // 0x4b2ee0
    CEvent* Add(CEvent* e, bool b);            // 0x4b2b30
    CEvent* GetEventOfType(int type);          // 0x4b2d70
};
struct CTaskMgr_4cd {
    CTask* tasks[5];                           // primary tasks
    CTask* GetActiveTask();                    // 0x6ad8d0
    void Func_6adb60(CEvent* e);               // 0x6adb60 slot 5 on every primary task
    CTask* GetSimplestActiveTask();            // 0x6adb90
    void SetTask(CTask* t, int slot, int b);   // 0x6add10
    void SetTaskSecondary(CTask* t, int slot); // 0x6adda0
};
struct CIntel_4cd {
    char pad_0[4];
    CTaskMgr_4cd taskMgr; // +0x4
    char pad_18[0x68 - 0x18];
    CEventGroup_4cd events;            // +0x68
    void Func_4c1560(CEvent* e);       // 0x4c1560 taskMgr.Func_6adb60(e)
    void Func_4c15f0(CEvent* e);       // 0x4c15f0 events.Remove(e)
    void Func_4c1610(bool onlyScript); // 0x4c1610 events.RemoveInvalidEvents
    bool Func_61e750();                // 0x61e750
};
// the event history at handler +0x4 (unit_4c12b0.cpp CEventHistory_4c)
struct CEventHistory_4cd {
    bool HasEventOfType(int type);          // 0x4c1bc0 checks current and stored events
    CEvent* GetCurrentEvent();              // 0x4c1cf0 temp, else current
    void Func_4c5770(void* ped, CEvent* e); // 0x4c5770 records the event being responded to
    bool Func_4c5880(CEvent* e);            // 0x4c5880 does e take priority over the recorded ones?
    void Flush();                           // 0x4c5840
    void StoreCurrent_4c1c30();             // 0x4c1c30 current -> stored (2000 ms)
    void ClearTemp_4c1c80();                // 0x4c1c80
    void ClearCurrent_4c1ca0();             // 0x4c1ca0
    void Flush_4cd310();                    // 0x4cd310 temp, current, stored deleted
    void Flush_4cde20();                    // 0x4cde20 the same
    CTask* task;                            // +0x0 the active task when the response was given
    CEvent* current;                        // +0x4
    CEvent* temp;                           // +0x8
    CEvent* stored;                         // +0xc
    int storedTime;                         // +0x10
    int storedFor;                          // +0x14
    bool field_18;                          // +0x18
    char pad_19[3];
};
struct CPedV_4cd {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Vfunc4(int a); // +0x10
};
// the ped's event handler (ped +0x0, history +0x4, response task +0x24)
struct CEventHandler_4cd {
    int GetCurrentEventType();                                                    // 0x4c1d10
    void HandleEvents();                                                          // 0x4cdf00
    void HandleEvent(CEvent* e, CTask* task);                                     // 0x4cd450
    void Func_4c1b80(CTask* t);                                                   // 0x4c1b80 sets field_30 (no caller)
    void Func_4c1ba0(CTask* a, CTask* b, CTask* c);                               // 0x4c1ba0 sets field_20, field_24, field_28 (no caller)
    void Flush_4cd360();                                                          // 0x4cd360 response tasks and history deleted
    void Response_4c8db0(CEvent* e, char* other);                                 // 0x4c8db0 e's response task (+0xe) towards the ped other
    void StartResponse(CEvent* e);                                                // 0x4c5910
    bool HasEventOfType_61ab50(int type);                                         // 0x61ab50 history.HasEventOfType
    void Response_4c1d40(CEvent* e, CTask* active, CTask* simplest);              // 0x4c1d40
    void Response_4c2350(CEvent* e, CTask* active, CTask* simplest);              // 0x4c2350
    void Response_4c24b0(CEvent* e, CTask* active, CTask* simplest);              // 0x4c24b0
    void Response_4c2520(CEvent* e, CTask* active, CTask* simplest);              // 0x4c2520
    void Response_4c2790(CEvent* e, CTask* active, CTask* simplest);              // 0x4c2790
    void Response_4c2870(CEvent* e, CTask* active, CTask* simplest);              // 0x4c2870
    void Response_4c29a0(CEvent* e, CTask* active, CTask* simplest);              // 0x4c29a0
    void Response_4c2aa0(CEvent* e, CTask* active, CTask* simplest);              // 0x4c2aa0
    void Response_4c2b50(CEvent* e, CTask* active, CTask* simplest);              // 0x4c2b50
    void Response_4c2c10(CEvent* e, CTask* active, CTask* simplest);              // 0x4c2c10
    void Response_4c2cb0(CEvent* e, CTask* active, CTask* simplest);              // 0x4c2cb0
    void Response_4c2db0(CEvent* e, CTask* active, CTask* simplest);              // 0x4c2db0
    void Response_4c2e60(CEvent* e, CTask* active, CTask* simplest);              // 0x4c2e60
    void Response_4c2f10(CEvent* e, CTask* active, CTask* simplest);              // 0x4c2f10
    void Response_4c30a0(CEvent* e, CTask* active, CTask* simplest);              // 0x4c30a0
    void Response_4c3110(CEvent* e, CTask* active, CTask* simplest);              // 0x4c3110
    void Response_4c3890(CEvent* e, CTask* active, CTask* simplest);              // 0x4c3890
    void Response_4c3990(CEvent* e, CTask* active, CTask* simplest);              // 0x4c3990
    void Response_4c3a80(CEvent* e, CTask* active, CTask* simplest);              // 0x4c3a80
    void Response_4c3b40(CEvent* e, CTask* active, CTask* simplest);              // 0x4c3b40
    void Response_4c3c00(CEvent* e, CTask* active, CTask* simplest);              // 0x4c3c00
    void Response_4c3d40(CEvent* e, CTask* active, CTask* simplest);              // 0x4c3d40
    void Response_4c3e80(CEvent* e, CTask* active, CTask* simplest);              // 0x4c3e80
    void Response_4c3f70(CEvent* e, CTask* active, CTask* simplest);              // 0x4c3f70
    void Response_4c40c0(CEvent* e, CTask* active, CTask* simplest);              // 0x4c40c0
    void Response_4c4130(CEvent* e, CTask* active, CTask* simplest);              // 0x4c4130
    void Response_4c41b0(CEvent* e, CTask* active, CTask* simplest);              // 0x4c41b0
    void Response_4c4230(CEvent* e, CTask* active, CTask* simplest);              // 0x4c4230
    void Response_4c42b0(CEvent* e, CTask* active, CTask* simplest);              // 0x4c42b0
    void Response_4c43d0(CEvent* e, CTask* active, CTask* simplest);              // 0x4c43d0
    void Response_4c4440(CEvent* e, CTask* active, CTask* simplest);              // 0x4c4440
    void Response_4c4920(CEvent* e, CTask* active, CTask* simplest);              // 0x4c4920
    void Response_4c49e0(CEvent* e, CTask* active, CTask* simplest);              // 0x4c49e0
    void Response_4c4da0(CEvent* e, CTask* active, CTask* simplest);              // 0x4c4da0
    void Response_4c4e40(CEvent* e, CTask* active, CTask* simplest);              // 0x4c4e40
    void Response_4c4ef0(CEvent* e, CTask* active, CTask* simplest);              // 0x4c4ef0
    void Response_4c5050(CEvent* e, CTask* active, CTask* simplest);              // 0x4c5050
    void Response_4c5160(CEvent* e, CTask* active, CTask* simplest);              // 0x4c5160
    void Response_4c51c0(CEvent* e, CTask* active, CTask* simplest);              // 0x4c51c0
    void Response_4c5260(CEvent* e, CTask* active, CTask* simplest);              // 0x4c5260
    void Response_4c5380(CEvent* e, CTask* active, CTask* simplest);              // 0x4c5380
    void Response_4c5400(CEvent* e, CTask* active, CTask* simplest);              // 0x4c5400
    void Response_4c5470(CEvent* e, CTask* active, CTask* simplest);              // 0x4c5470
    void Response_4c5a30(CEvent* e, CTask* active, CTask* simplest);              // 0x4c5a30
    void Response_4c5fe0(CEvent* e, CTask* active, CTask* simplest);              // 0x4c5fe0
    void Response_4c6a70(CEvent* e, CTask* active, CTask* simplest);              // 0x4c6a70
    void Response_4c6fe0(CEvent* e, CTask* active, CTask* simplest);              // 0x4c6fe0
    void Response_4c7bd0(CEvent* e, CTask* active, CTask* simplest);              // 0x4c7bd0
    void Response_4c86a0(CEvent* e, CTask* active, CTask* simplest);              // 0x4c86a0
    void Response_4ca0b0(CEvent* e, CTask* active, CTask* simplest);              // 0x4ca0b0
    void Response_4cab70(CEvent* e, CTask* active, CTask* simplest);              // 0x4cab70
    void Response_4caf00(CEvent* e, CTask* active, CTask* simplest);              // 0x4caf00
    void Response_4cafa0(CEvent* e, CTask* active, CTask* simplest);              // 0x4cafa0
    void Response_4cbd30(CEvent* e, CTask* active, CTask* simplest);              // 0x4cbd30
    void Response_4cbfa0(CEvent* e, CTask* active, CTask* simplest);              // 0x4cbfa0
    void Response_4cca10(CEvent* e, CTask* active, CTask* simplest);              // 0x4cca10
    void Response_4ccf60(CEvent* e, CTask* active, CTask* simplest);              // 0x4ccf60
    void Response_4cd1b0(CEvent* e, CTask* active, CTask* simplest);              // 0x4cd1b0
    void Response_4c95e0(CEvent* e, CTask* active, CTask* simplest, CTask* task); // 0x4c95e0
    char* ped;                                                                    // +0x0
    CEventHistory_4cd history;                                                    // +0x4 (to +0x20)
    CTask* field_20;                                                              // +0x20 response tasks (+0x20..+0x30, set by the responses)
    CTask* field_24;                                                              // +0x24
    CTask* field_28;                                                              // +0x28
    CTask* field_2c;                                                              // +0x2c
    CTask* field_30;                                                              // +0x30
};
