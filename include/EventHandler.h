#pragma once
// The ped event handler (CPedIntelligence +0x34: ped +0x0, history +0x4, response tasks +0x20..+0x30)
// and what it uses; placeholder names. Functions in unit_4c12b0.cpp and EventHandler.cpp.
// One definition for what was CEventHandler (old EventHandler.h: a view at +0x34 / +0x38 / +0x30 with
// field_4[6]) and CEventHandler_4cd / CEventHistory_4cd / CEventHandlerHistory_4cd. Kept the _4cd layout:
// the ctor 0x4cde70 zeroes +0x4..+0x34 (history, 7 ints with the flag at +0x1c, and the 5 response tasks), the
// intelligence's next member (+0x68, events) leaves 0x34 bytes.
#include "Event.h"
#include "Task.h"
#include "EventGroup.h"

// the event history at handler +0x4 (unit_4c12b0.cpp CEventHistory_4c)
struct CEventHistory {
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
struct CEventHandler {
    CEventHandler(void* ped);                                                     // 0x4cde70 zeroes everything after the ped
    ~CEventHandler();                                                             // 0x4cdeb0 temp, current, stored deleted
    void Flush_4cd400();                                                          // 0x4cd400 the same (not the dtor's copy)
    int GetCurrentEventType();                                                  // 0x4c1d10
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
    CEventHistory history;                                                        // +0x4 (to +0x20)
    CTask* field_20;                                                              // +0x20 response tasks (+0x20..+0x30, set by the responses)
    CTask* field_24;                                                              // +0x24
    CTask* field_28;                                                              // +0x28
    CTask* field_2c;                                                              // +0x2c
    CTask* field_30;                                                              // +0x30
};
typedef char CEventHistory_size_check[sizeof(CEventHistory) == 0x1c || sizeof(void*) != 4 ? 1 : -1];
typedef char CEventHandler_size_check[sizeof(CEventHandler) == 0x34 || sizeof(void*) != 4 ? 1 : -1];
