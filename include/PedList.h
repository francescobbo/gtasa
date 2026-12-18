#pragma once
// A list of up to 30 peds (0x7c bytes; row 0x6c7ba2).
// Layout from the original's code: count at +0x0, peds at +0x4.
class CPed;
class CPedGroupMembership;

class CPedList {
public:
    // CPedList() is Empty() (locals: the call to 0x6c7cd0; the statics of CFormation: Empty inlined into the static initializers)
    CPedList() { Empty(); }
    ~CPedList() {}
    void Empty();                               // 0x6c7cd0 cleared
    void BuildListFromGroup_NoLeader(CPedGroupMembership* m);   // 0x6c7d40 the group's members (gta-reversed, by behaviour)
    void FillUpHoles();                         // 0x6c7da0 compacted (nulls removed)
    void AddMember(CPed* p);                  // 0x6c7e20 appended
    void BuildListFromGroup_NotInCar_NoLeader(CPedGroupMembership* m);   // 0x6c8230 the members whose intelligence 0x61e0c0 is 0
    void BuildListOfPedsOfPedType(int pedType); // 0x6c82a0 the pool's peds of a type
    void RemovePedsThatDontListenToPlayer();                         // 0x6c8310 without the peds flagged 0x20 at +0x474 (gta-reversed, by behaviour)
    void RemovePedsAttackingPedType(int pedType);              // 0x6c83b0 the peds whose task 1000 targets a ped of the type
    void ExtractPedsWithGuns(CPedList* from);           // 0x6c8480 moves over the peds of from whose weapon 0x76dcb0 fails
    CPedList* Func_611f80();                    // 0x611f80 Empty(), returns this
    int count;                                  // +0x0
    CPed* peds[30];                             // +0x4
};
typedef char CPedList_size_check[sizeof(CPedList) == 0x7c || sizeof(void*) != 4 ? 1 : -1];
