#pragma once
// Events queued for a ped to be added to its event group once a time has passed (names from their behaviour:
// src/Events/unit_4b3370.cpp). Eight of each: gDelayedEvents at 0xb12728, gDelayedGroupEvents at 0xb12788.

// the ped (a counted reference), the event and the time it is due
struct CDelayedEvent {                                     // 0xc bytes
    CDelayedEvent();                                       // 0x4b3850
    ~CDelayedEvent();                                      // 0x4ba3f0
    void Flush();                                          // 0x4b3870 the same as the dtor
    void Set(class CPed* ped, class CEvent* e, int delay); // 0x4b38b0 the event for the ped after delay ms
    void Process();                                        // 0x4b38e0 the event into the ped's event group once due
    int field_0;                                           // +0x0 ped
    int field_4;                                           // +0x4 event
    int field_8;                                           // +0x8 due time
};
typedef char CDelayedEvent_size_check[sizeof(CDelayedEvent) == 0xc || sizeof(void*) != 4 ? 1 : -1];

// the same with a number between the ped and the event
struct CDelayedGroupEvent {                                                   // 0x10 bytes
    CDelayedGroupEvent();                                                     // 0x4b3b40
    ~CDelayedGroupEvent();                                                    // 0x4ba440
    void Flush();                                                             // 0x4b3b60 the same as the dtor
    void Set(class CPed* ped, int a, class CEvent* e, int delay);             // 0x4b3ba0
    void Process();                                                           // 0x4ba480 a group event with a clone of the event for the ped's group once due
    int field_0;                                                              // +0x0 ped
    int field_4;                                                              // +0x4 (0x4b3ba0)
    int field_8;                                                              // +0x8 event
    int field_c;                                                              // +0xc due time
};
typedef char CDelayedGroupEvent_size_check[sizeof(CDelayedGroupEvent) == 0x10 || sizeof(void*) != 4 ? 1 : -1];
