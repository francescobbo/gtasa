#pragma once
// Ped groups: 8 records of 0x2d4 at 0xc96780, in-use flags at 0xc96768 (0x613a50 maps a record to
// its index, 0x6139f0 finds the record holding a ped). Names inferred: the record's intelligence
// (+0x30) owns the RTTI CPedGroupDefaultTaskAllocator* object (+0x28c, 0x616e80) and the group
// tasks (CTaskComplexGangFollower ctor 0x6871a0 takes the record and the leader).
// Older units still view these through local placeholder structs (gPedGroups_c96780 etc.).
class CPed;
class CTask;
class CEvent;
class CPedGroup;
class CPedGroupDefaultTaskAllocator;

// one ped/task pair (0x14); ctor 0x605a20, also inlined into the intelligence ctor 0x6129f0
struct CPedTaskPair {
    CPedTaskPair() : ped(0), task(0), field_8(-1), field_c(0), field_10(0) {}
    CPedTaskPair(CPed* ped, CTask* task, int field8); // 0x605a20 (field_c and field_10 cleared)
    void SetTask(CTask* t); // 0x605a90 deletes the old task
    void Flush();           // 0x605ac0
    CTask* Func_605a50();   // 0x605a50 returns +0x4
    int Func_605a60();      // 0x605a60 returns +0x8
    int Func_605a70();      // 0x605a70 reads the dword at +0x10
    CPed* ped;              // +0x0
    CTask* task;            // +0x4 owned
    int field_8;            // +0x8 -1 when clear
    int field_c;            // +0xc
    union {
        char field_10;      // +0x10, cleared as a byte by the ctor
        int field_10_dword; // +0x10, read as a dword by 0x605a70
    };
};
typedef char CPedTaskPair_size_check[sizeof(CPedTaskPair) == 0x14 || sizeof(void*) != 4 ? 1 : -1];

class CPedGroupMembership { // group + 0x8
public:
    CPedGroupMembership() {
        for (int i = 0; i < 8; ++i)
            members[i] = 0; // members[7] = leader
        m_separationRange = 60.0f;
    }
    ~CPedGroupMembership() { Flush(); }
    int IsLeader(CPed* p);                                           // 0x6120d0 p is the leader (gta-reversed, by behaviour)
    bool IsFollower(CPed* p);                                           // 0x6120f0
    int IsMember(CPed* p);                                              // 0x612120 (the original's callers in Darkel test only al; the body returns the full eax)
    int CountMembers();                                                 // 0x612160 followers and leader
    int CountFollowers();                                               // 0x6121a0
    CPed* GetMember(int i);                                             // 0x6120c0 member i (7: the leader)
    CPed* GetLeader();                                                  // 0x6120b0 (+0x20)
    void SetMember(CPed* p, int i);                                     // 0x6121e0
    void AddFollower(CPed* p);                                          // 0x613c10
    __declspec(noinline) void Flush();                                  // 0x616bd0
    void PromoteFollower();                                             // 0x616e00 the first follower becomes leader when there is none
    void SetLeader(CPed* p);                                            // 0x617570
    void Process();                                                     // 0x617600 drops dead / far followers
    void RemoveMember(int i);                                           // 0x613d10
    void Assign_613b80(const CPedGroupMembership& o);                   // 0x613b80 a copy of o's members (referenced), group and +0x24
    void Flush_617560();                                                // 0x617560 Flush (out-of-line copy)
    CPedGroupMembership* CopyFrom_616bb0(const CPedGroupMembership& o); // 0x616bb0 0x613b80
    void RemoveFollowers_616c90(bool keepMission);                      // 0x616c90 the followers removed (keepMission: not the mission peds)
    void RemoveFollowers_616ce0(int n);                                 // 0x616ce0 up to n followers (not mission peds) removed
    __declspec(noinline) void RemoveMemberPed(CPed* p);                     // 0x616d30 (removes a follower; kept out of line: 0x617570 calls it) (Android: RemoveMember(CPed*), an overload of RemoveMember(int); a distinct name for the build tools)
    CPedGroup* group;                                                   // +0x0
    CPed* members[7];                                                   // +0x4 followers
    CPed* leader;                                                       // +0x20
    float m_separationRange;                                                     // +0x24 followers farther than this from the leader are dropped (0x617600) (gta-reversed, by use)
};

class CPedGroupIntelligence { // group + 0x30
public:
    ~CPedGroupIntelligence() { Flush(); }
    CPedGroupIntelligence() throw();                                                             // 0x6129f0
    void Flush();                                                                        // 0x612da0
    void Func_612d90(int a0);                                                            // 0x612d90 sets m_iDecisionMaker
    bool AddEvent(CEvent* e);                                                            // 0x612ef0
    void SetDefaultTaskAllocatorType(int t);                                             // 0x617720
    void SetTask_612fe0(CPed* p, CTask* t, CPedTaskPair* pairs, int slot, bool force);   // 0x612fe0 a copy of t for p's pair (kept when force is clear and the type is the same)
    void Func_6132f0();                                                                  // 0x6132f0
    CTask* GetTaskMain(CPed* p);                                                         // 0x6141e0 p's task (+0x14c, else +0xc, else default pairs) (gta-reversed, by behaviour)
    CTask* GetTaskSecondary(CPed* p);                                                         // 0x614270 p's task in the +0xac pairs
    int GetTaskSecondarySlot(CPed* p);                                                            // 0x6142b0 field_8 of p's +0xac pair (-1) (gta-reversed, by behaviour)
    void ProcessIgnorePlayerGroup();                                                                  // 0x6144b0 (gta-reversed, by behaviour)
    void SetScriptCommandTask(CPed* p, CTask* t);                                        // 0x6141a0 a copy of t for p's +0x14c pair (forced)
    CTask* GetTaskScriptCommand(CPed* p);                                                // 0x6142f0 p's +0x14c task (0)
    void ComputeDefaultTasks(CPed* p);                                                           // 0x6145e0 p's default tasks (all when 0) dropped, then reallocated (gta-reversed, by behaviour)
    bool ReportFinishedTask(CPed* p, CTask* t);                                                 // 0x614370 p's task of t's type deleted (+0x14c, +0xc, else +0xac and default pairs)
    bool Func_613190(CPed* p, CTask* t, CPedTaskPair* pairs);                            // 0x613190 p's pair's task of t's type deleted
    bool IsGroupResponding();                                                                  // 0x613240 any +0xc or +0xac pair with a ped and a task (gta-reversed, by behaviour)
    bool IsCurrentEventValid();                                                                  // 0x613280 (gta-reversed, by behaviour)
    class CTaskAllocator* ComputeEventResponseTasks();                                                 // 0x618090 (gta-reversed, by behaviour)
    void Process();                                                                      // 0x618100
    void SetDefaultTaskAllocator(CPedGroupDefaultTaskAllocator* a);                      // 0x616e80
    void SetAllocator290(class CTaskAllocator* a);                                       // 0x612e70 the old one deleted
    void SetAllocator294(class CTaskAllocator* a);                                       // 0x612eb0 the old one deleted
    void SetPairTask(int i, CTask* t, CPedTaskPair* pairs, int slot, bool force);        // 0x613080 pair i's task: a copy of t (kept when force is clear and the type is the same)
    CTask* GetPairTask(CPed* p, CPedTaskPair* pairs);                                    // 0x613110 p's pair's task (0)
    int GetPairField8(CPed* p, CPedTaskPair* pairs);                                     // 0x613150 p's pair's field_8 (-1)
    void FlushPairTasks(CPedTaskPair* pairs);                                            // 0x613210 every pair's task deleted
    void FlushPairTasksOf(CPedTaskPair* pairs, CPed* p);                                 // 0x613510 p's (all when 0) pair tasks deleted
    void SetTask_614150(CPed* p, bool setC, CTask* t, bool setAc, CTask* t2, int slot2); // 0x614150 a copy of t for p's +0xc pair, of t2 for its +0xac pair
    void SetDefaultTask(CPed* p, CTask* t);                                              // 0x6141c0 a copy of t for p's default pair (+0x1ec)
    CTask* GetDefaultTask(CPed* p);                                                      // 0x614330 p's default (+0x1ec) task (0)
    void FlushTasks_614450();                                                            // 0x614450 the +0xc and +0xac pair tasks deleted
    CPedGroup* group;                                                                    // +0x0
    CEvent* m_CurrentEvent;                                                                     // +0x4 owned (gta-reversed, by use)
    CEvent* m_pHighestPriorityEvent;                                                                     // +0x8 owned; name: Android CPedGroupIntelligence::m_pHighestPriorityEvent
    CPedTaskPair pairs_c[8];                                                             // +0xc
    CPedTaskPair pairs_ac[8];                                                            // +0xac
    CPedTaskPair pairs_14c[8];                                                           // +0x14c
    CPedTaskPair pairs_1ec[8];                                                           // +0x1ec default tasks
    CPedGroupDefaultTaskAllocator* defaultAllocator;                                     // +0x28c
    class CTaskAllocator* m_PrimaryTaskAllocator;                                                     // +0x290 owned (gta-reversed, by use)
    class CTaskAllocator* m_EventResponseTaskAllocator;                                                     // +0x294 owned (made by 0x618090 for the event) (gta-reversed, by use)
    int m_iDecisionMaker;                                                                       // +0x298; name: Android CPedGroupIntelligence::m_iDecisionMaker (Flush stores -1)
    int m_iSequenceTaskID;                                                                       // +0x29c; name: Android CPedGroupIntelligence::m_iSequenceTaskID (Flush stores -1)
};
typedef char CPedGroupIntelligence_size_check[sizeof(CPedGroupIntelligence) == 0x2a0 || sizeof(void*) != 4 ? 1 : -1];

class CPedGroup {
public:
    CPedGroup();                               // 0x617db0
    ~CPedGroup();                              // 0x617e00
    bool IsAnyoneUsingCar(class CVehicle* v);       // 0x613910 (gta-reversed, by behaviour)
    void PlayerGaveCommand_Attack(CPed* ped, CPed* target); // 0x613820 ped commands the group to attack target (and says so) (gta-reversed, by behaviour)
    void PlayerGaveCommand_Gather(CPed* p);                 // 0x616820 the members spread over points around p (or its vehicle) (gta-reversed, by behaviour)
    void Flush_617390();                       // 0x617390 membership and intelligence flushed
    void Teleport_613630(struct CVector* pos); // 0x613630 the group teleported (unless its event is 0x4d)
    CPed* GetClosestGroupPed(CPed* ped, float* dist); // 0x616970 the nearest member (not ped), its squared distance in *dist (gta-reversed, by behaviour)
    float FindDistanceToFurthestMember();                       // 0x616a20 the largest distance of a follower from the leader (asm: ecx = the group record) (gta-reversed, by behaviour)
    float FindDistanceToNearestMember(CPed** out);             // 0x616ae0 the distance from the leader to its nearest follower (gta-reversed, by behaviour)
    CPed* field_0;                             // +0x0 the ped the group was last told to go along with
    char m_bMembersEnterLeadersVehicle;                              // +0x4 (gta-reversed, by use)
    char pad_5[3];
    CPedGroupMembership membership; // +0x8
    CPedGroupIntelligence intel;    // +0x30
    char field_2d0;                 // +0x2d0
    char pad_2d1[3];
    void Process();    // 0x618480 membership, then intelligence
    void Func_493c30(char a0); // 0x493c30 field_2d0 = a0 (no caller)
};
typedef char CPedGroup_size_check[sizeof(CPedGroup) == 0x2d4 || sizeof(void*) != 4 ? 1 : -1];

extern CPedGroup gPedGroups[8]; // 0xc96780
extern char gPedGroupActive[8]; // 0xc96768

CPedGroup* FindPedGroupOf(CPed* p);           // 0x6139f0
int GetPedGroupIndex(CPedGroup* g);           // 0x613a50
bool PedsInSameGroup(CPed* a, CPed* b);       // 0x613ac0
bool Func_6135b0(CPedGroup* g, CPed* leader); // 0x6135b0 the group may attack (+0x2d0, or a weapon 0x76dcb0 fails)
void RemoveGroup(int i);                      // 0x617430 an active group flushed and freed
void RemoveAllFollowers(int i);               // 0x617470 an active group's followers removed
void CleanUpPedGroupsForShutDown();                 // 0x617520 every group's 0x617390
int AddPedGroup();                            // 0x6173e0 a free group (flushed), -1 when all in use

// Defined in PedGroupTaskAllocation.cpp
bool IsInPedGroup(CPed* p); // 0x613a80
