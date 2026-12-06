#pragma once
// One entry of the scripted brain table (48 entries at 0xca6108, 0x10 bytes each): the ped a script brain is
// set for (a referenced entity, cleared by the ctor) and that ped's task (deleted when replaced or removed).
// The name is from behaviour only (the table holds the tasks that scripts give to peds); no RTTI or string names it.
class CEntity;
class CTask;
struct CScriptedBrainEntry {
    CScriptedBrainEntry();  // 0x650e00 clears the ped and the task
    ~CScriptedBrainEntry(); // 0x650e10 empty
    CEntity* ped;
    int pad[2];
    CTask* task;
};
typedef char CScriptedBrainEntry_size_check[sizeof(CScriptedBrainEntry) == 0x10 || sizeof(void*) != 4 ? 1 : -1];
extern CScriptedBrainEntry gScriptedBrains_ca6108[48]; // 0xca6108
