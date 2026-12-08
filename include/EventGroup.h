#pragma once
class CEvent;
class CEntity;
class CPed;
class CPedGroup;
// CEventGroup: shared class of the units' copies CEventGroup_41e, CEventGroup_426, CEventGroup_43d, CEventGroup_448, CEventGroup_46ad, CEventGroup_4b3, CEventGroup_4c, CEventGroup_562, CEventGroup_581, CEventGroup_5fd, CEventGroup_601, CEventGroup_604, CEventGroup_61d, CEventGroup_61d1, CEventGroup_61e, CEventGroup_622, CEventGroup_623, CEventGroup_623b, CEventGroup_626, CEventGroup_630, CEventGroup_631, CEventGroup_639, CEventGroup_661, CEventGroup_6627, CEventGroup_6637, CEventGroup_669, CEventGroup_66c, CEventGroup_675c, CEventGroup_682, CEventGroup_686, CEventGroup_68b, CEventGroup_694, CEventGroup_6af, CEventGroup_6b1, CEventGroup_6be, CEventGroup_6c1, CEventGroup_6c2, CEventGroup_6d5, CEventGroup_6e4, CEventGroup_702, CEventGroup_b3, CEventGroup_g1 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CEventGroup {
public:
    CEventGroup() {}                               // inlined default ctor (the global group, 0x4b31c0)
    CEventGroup(CPed* ped);                        // 0x4b2a30
    __declspec(noinline) CEvent* Add(CEvent* e, bool unused); // 0x4b2b30 a clone of the event, if the ped accepts it
    void Remove(CEvent* e);                        // 0x4b2cb0
    void TickEvents();                             // 0x4b2de0 every event's +4 counter + 1
    CEvent* GetHighestPriorityEvent();             // 0x4b2ee0
    void AddToEventHandler(CPedGroup* group);      // 0x4b2fd0 copies to group +0x30 (0x612ef0)
    void CopyToPed(CEntity* ped);                     // 0x4b3130 copies into the ped's intelligence +0x68 group
    float Func_4b3030(CPed* entity, struct CVector* pos); // 0x4b3030
    CEvent* GetEventOfType(int type);              // 0x4b2d70  (from Conversations.cpp)
    void Flush(bool keepScriptCommand);            // 0x4b2a80  (from World.cpp)
    bool HasScriptCommandOfTaskType(int taskType); // 0x4b2f70  (from Entity/Ped/PedIntelligenceCore.cpp)
    void Compact();                                // 0x4b2e00  (from Tasks/TaskTypes/TaskAnimations.cpp)
    void RemoveInvalidEvents(bool onlyScript);     // 0x4b2e60  (from Tasks/TaskTypes/TaskAnimations.cpp)
    bool Func_4b2d00(CEvent* e);                   // 0x4b2d00  (from Entity/Ped/PedScriptedTaskRecordData.cpp)
    bool HasEvent(CEvent* e);                   // 0x4b2db0  (true if e is in the group; CEventGroup.cpp) (gta-reversed, by behaviour)
    virtual ~CEventGroup();                        // 0x4b3190  (scalar deleting dtor in the vtable; CEventGroup.cpp)
    void* m_pPed;                                 // +0x4: the owning ped (CEventGroup.cpp) (gta-reversed, by use)
    int m_count;                                   // +0x8: event count (CEventGroup.cpp) (gta-reversed, by use)
    CEvent* m_events[16];                           // +0xc: the events (CEventGroup.cpp) (gta-reversed, by use)
};
