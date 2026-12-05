#pragma once
// One record of the scripted-task table ms_scriptedTasks (0xc98580, 128 records of 0x14 bytes): the script command
// that gave a ped an event or a task, and the state of it. Name and field names from gta-reversed
// (CPedScriptedTaskRecordData: m_opcode, m_event, m_task, m_ped, m_status), correlated by behaviour of the
// methods below. Status: 0 event pending, 1 task, 2 primary, 3 flushed, 4 group, 5 brain (attractor), 6 secondary.
class CEntity;
class CEvent;
class CTask;
class CPedScriptedTaskRecordData {
public:
    CPedScriptedTaskRecordData();                                         // 0x624cb0
    ~CPedScriptedTaskRecordData();                                        // 0x624c60
    __declspec(noinline) void Flush();                                    // 0x624cd0 Flush
    void SetEvent(CEntity* ped, int opcode, CEvent* event);               // 0x624d10 Set (event)
    void SetTask(CEntity* ped, int opcode, CTask* task);                  // 0x624d60 Set (task)
    void SetAsAttractorScriptTask(CEntity* ped, int opcode, CTask* task); // 0x624dc0
    void SetAsGroupTask(CEntity* ped, int opcode, CTask* task);           // 0x624e20
    void AssociateWithEvent(CEvent* event);                               // 0x624e80
    void AssociateWithTask(CTask* task);                                  // 0x624ea0

    int m_opcode;      // +0x0
    CEvent* m_event;   // +0x4
    CTask* m_task;     // +0x8
    CEntity* m_ped;    // +0xc (a referenced pointer)
    int m_status;      // +0x10
};
typedef char CPedScriptedTaskRecordData_size_check[sizeof(CPedScriptedTaskRecordData) == 0x14 || sizeof(void*) != 4 ? 1 : -1];

extern CPedScriptedTaskRecordData ms_scriptedTasks[128]; // 0xc98580

int GetScriptedTaskSlot();                                           // 0x624ec0 GetVacantSlot: first record with no event, task or ped (-1 if none)
CPedScriptedTaskRecordData* GetRecordAssociatedWithEvent(CEvent* event);              // 0x624ef0 (CPedScriptedTaskRecord names from gta-reversed)
void ProcessScriptedTaskRecords();                                                  // 0x624f50 per frame (gta-reversed CPedScriptedTaskRecord::Process)
