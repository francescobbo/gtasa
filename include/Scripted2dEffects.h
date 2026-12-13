#pragma once
// The script-controlled ped attractors (script effects, ScriptEffects.cpp). Names from gta-reversed's
// Scripted2dEffects.h (tUserList, CScripted2dEffects::ms_userLists), correlated by behaviour: 64 records of
// four model ids and four ped types, -1 when unused, and a flag that the list is in use.
struct tUserList {                 // 0x24 bytes
    tUserList();                   // 0x729e20
    ~tUserList();                  // 0x729690 empty
    int m_UserTypes[4];            // +0x0 model ids, -2: the ped type of the same index below counts
    int m_UserTypesByPedType[4];   // +0x10 ped types
    char m_bUseList;               // +0x20
    char pad_21[3];
    bool AddPedType(unsigned pedType); // 0x498640 in use; the first free entry takes the ped type (model -2); true when one was free (the found flag lives in al to the ret; the caller 0x49ae74 ignores it)
};
typedef char tUserList_size_check[sizeof(tUserList) == 0x24 || sizeof(void*) != 4 ? 1 : -1];
extern tUserList gScriptedUserLists[64]; // 0xcc60d8 (CScripted2dEffects::ms_userLists)
