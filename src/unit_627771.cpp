#include <windows.h>
// Unit row 0x627771-0x6399c0 (no RTTI; boundaries not determined): platform event dispatcher used by
// WinMain (message ids 0x15..0x26 from WinMain's calls), its handlers and the settings block at 0xca3dac.
#include <string.h>
#include <stdio.h>

int  Func_54f000(int msg, int arg);   // 0x54f000: game-side handler, 2 = not handled
int  Func_77a220();                  // 0x77a220
void Func_779910();                  // 0x779910
int  Func_77b340();                  // 0x77b340
void Func_827660();                  // 0x827660
void Func_827740();                  // 0x827740
void Func_827970();                  // 0x827970
void* Func_779510();                 // 0x779510
int  Func_779520();                  // 0x779520: returns 1
void Func_779530();                  // 0x779530
int  Func_8279b0(void* a, int b, int c); // 0x8279b0
int  Func_8277b0(void* params);      // 0x8277b0
int  Func_8276b0();                  // 0x8276b0
void Func_827d70(int a);             // 0x827d70
void Func_827da0(int a);             // 0x827da0
int  Func_637b20(int hWnd);          // 0x637b20 (below)

// Block of globals at 0xca3dac (see unit_77aab0.cpp); names from usage only.
extern const char* gWindowTitle;  // 0xca3dac
extern int gField_ca3db0;         // 0xca3db0 (width?)
extern int gField_ca3db4;         // 0xca3db4 (height?)
extern int gField_ca3db8;         // 0xca3db8 (frame rate? WinMain's timer is 1000 / this)
extern int gField_ca3dbc;         // 0xca3dbc quit flag
extern int gField_ca3dc4;         // 0xca3dc4
extern int gField_ca3dd0;         // 0xca3dd0
extern int gField_ca3ddc;         // 0xca3ddc
extern int gField_946604;         // 0x946604, cleared by the "-vms" command-line option

extern char gSaveFilePrefix[]; // 0xca3c98: "<user files dir>\\GTASAsf" (save files GTASAsf<n>.b)

struct CListNode_4b0300;
struct CList_4b0300 {
    void AddToFront(CListNode_4b0300* node); // 0x4b0300
};
struct CClass_c9d5c8 {
    bool Func_635000(); // 0x2e bytes of ids, all -1
};
#pragma pack(push, 2)
struct CIdList_62f590 {
    void Clear();
    int   ids[11];
    short last;
};
#pragma pack(pop)
extern float gPopulationScale_945cb0;    // 0x945cb0
extern int   gPopulationCounts_c9bf7c[20]; // 0xc9bf7c: counters, cleared
extern char  g_c9bd1e_62e;               // 0xc9bd1e
extern char  g_c9bd1f_62e;               // 0xc9bd1f
extern int   g_945cb4_62e;               // 0x945cb4
extern int   g_945cb8_62e;               // 0x945cb8
extern int   g_945cbc_62e;               // 0x945cbc
extern char  g_c9d00a_62e[5];            // 0xc9d00a
void LoadPedGroups_62e();                // 0x5da5e0
void LoadCarGroups_62e();                // 0x5da7b0
char* PedPoolNew_62a();                               // 0x600990 (CPed::operator new: a ped pool slot)
struct CPlayerPedCtor_62a {
    void Construct(int playerIndex, bool groupMember);
};
struct CMatrix_62a {
    void SetRotate(float x, float y, float z);       // 0x5b20b0
};
void WorldAdd_62a(void* e);                           // 0x57c410
extern char gPlayers_62a[2][0x190];                   // 0xc100d0
struct CPedCtor_62a {
    void Construct(int pedType);                 // 0x6044a0 (CPed ctor)
};
struct CPlayerDataCtor_62a {
    void Construct();                            // 0x564830 (CPlayerPedData, player info + 4)
};
struct CPedM_62a {
    void SetModelIndex(int id);                  // 0x600b20
    void SetInitialState(bool group);            // 0x629e50
    void Func_629e50(bool groupMember);
    void SetPedState(int s);                     // 0x600740
};
struct CEntityRef_62a {
    void CleanUpOldReference(void** slot);       // 0x568cf0
};
struct CPedGroupMembers_62a {
    void SetLeader(void* ped);                   // 0x617570 (group + 8)
};
struct CPedGroupIntel_62a {
    void SetDefaultTaskAllocatorType(int t);     // 0x617720 (group + 0x30)
};
struct CPedGroup_62a {
    void Process();                              // 0x618480
};
struct CPedSound_62a {
    void Init(void* ped);                        // 0x4f1af0 (ped + 0x294)
};
extern void* gPlayerPedVtbl_8b7eb4[];            // 0x8b7eb4: CPlayerPed vtable
extern char gPlayersD_62a[2][0x190];             // 0xc100d0
extern char gPedGroups_c96780[8][0x2d4];         // 0xc96780
extern int  gPlayerIdleAnimBlock_c98f94;         // 0xc98f94
int   GetAnimBlockIndex_62a(const char* name);   // 0x4ddac0
int   CreatePedGroup_62a();                      // 0x6173e0
float GetPlayerMaxHealth_62a(int stat);          // 0x570260 (from stat 9)
extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what); // runtime.c
struct CAssoc_627 {                          // CAnimBlendAssociation (see unit_4d8050.cpp)
    void* vtbl;
    void* link[2];
    short numNodes, groupId;
    void* nodes;
    char* hier;
    float blendAmount, blendDelta, currentTime, speed, timeStep;
    short animId;
    unsigned short flags;
    void SetCurrentTime(float t);            // 0x4d8c70
};
CAssoc_627* GetAssociation_627(void* clump, int id);                       // 0x4e07c0
CAssoc_627* BlendAnimation_627(void* clump, int group, int id, float delta); // 0x4de870
struct CPad_627 {
    char Func_551510();                      // 0x551510
};
struct CPlayerPedP_627 {
    CPad_627* GetPad();                      // 0x6260e0
    float Func_627570(int a);                // 0x627570
    void Func_627780();
};
extern unsigned g_c0fd74_627;                // 0xc0fd74: game time (ms)
extern char  g_9e0c9f_627;                   // 0x9e0c9f
extern float g_c0fd58_627;                   // 0xc0fd58
extern unsigned short gWeather_bfc5c8_627[]; // 0xbfc5c8 (stride 0x238, index 0xbfc4a1)
extern unsigned char g_bfc4a1_627;           // 0xbfc4a1
// player move anims (walk 0, run 1, sprint 2, idle 3, ...). Partly written: only the standing-still
// path; the other branches stop at their original addresses.
// 0x627780
void CPlayerPedP_627::Func_627780() {
    char* b = (char*)this;
    void* clump = *(void**)(b + 0x18);
    CAssoc_627* walk = GetAssociation_627(clump, 0);
    CAssoc_627* run = GetAssociation_627(clump, 1);
    CAssoc_627* sprint = GetAssociation_627(clump, 2);
    CAssoc_627* a5 = GetAssociation_627(clump, 5);
    CAssoc_627* idle = GetAssociation_627(clump, 3);
    CAssoc_627* a6 = GetAssociation_627(clump, 6);
    CAssoc_627* a7 = GetAssociation_627(clump, 7);
    GetAssociation_627(clump, 0x89);
    GetAssociation_627(clump, 0x8a);
    CAssoc_627* a10 = GetAssociation_627(clump, 10);
    char* pd = *(char**)(b + 0x480);
    if (*(unsigned*)(b + 0x470) & 1) {
        if (walk) walk->SetCurrentTime(0.0f);
        if (run) run->SetCurrentTime(0.0f);
        if (sprint) sprint->SetCurrentTime(0.0f);
        *(unsigned*)(b + 0x470) &= ~1u;
    }
    if ((a6 && (a6->flags & 1)) || (a7 && (a7->flags & 1)))
        gta_missing_at(0x62788d, "player move anims: anim 6/7 playing");
    if ((a6 && a6->blendDelta > 0.0f) || (a7 && a7->blendDelta > 0.0f))
        gta_missing_at(0x6278f3, "player move anims: anim 6/7 blending in");
    if (*(float*)(pd + 0x14) != 0.0f || sprint)
        gta_missing_at(0x627cab, "player move anims: moving");
    if (GetPad()->Func_551510())
        gta_missing_at(0x6279a1, "player move anims: pad 0x551510");
    if (!idle)
        BlendAnimation_627(clump, *(int*)(b + 0x4d4), 3, 4.0f);
    if (*(float*)(pd + 0x18) < 0.0f)
        gta_missing_at(0x627b4e, "player move anims: +0x18 < 0");
    if (a10 && a10->blendAmount > 0.0f && a10->blendDelta >= 0.0f) {
        a10->flags &= 0xfffe;
        a10->blendDelta = -2.0f;
    }
    *(int*)(b + 0x534) = 1;
    // tail (0x6281a2)
    if (*(unsigned char*)(pd + 0x34) & 2) {
        float v;
        if (*(unsigned*)(pd + 0x3c) < g_c0fd74_627 && !g_9e0c9f_627) {
            g_c0fd58_627 = 1.0f;
            *(unsigned*)(pd + 0x34) &= ~2u;
            v = 1.0f;
        } else {
            g_c0fd58_627 = 1.0f / 3.0f;
            v = 2.0f;
        }
        if (a5) a5->speed = v;
        if (walk) walk->speed = v;
        if (run) run->speed = v;
    }
}

struct CPed_629e {
    void Func_5fafd0();               // 0x5fafd0
    void Func_5fd600();               // 0x5fd600
    void SetPedState(int s);          // 0x600740
    void Func_5faca0(int a);          // 0x5faca0
    void Func_627780();               // 0x627780 (player move anims)
};
struct CUnk730_629e {
    void Func_549220(); // 0x549220 (ped +0x730)
};
struct CIntel_629e {
    void Func_61e1a0(); // 0x61e1a0
};
struct CTaskMgr_629e {
    void SetTask(void* task, int slot, int a);        // 0x6add10
    void SetTaskSecondary(void* task, int slot);      // 0x6adda0
};
struct CPlayerData_629e {
    void Func_562070(); // 0x562070
};
struct CPedGroupIntel_629e {
    void SetDefaultTaskAllocatorType(int t);          // 0x617720
};
struct CPedGroupEv_629e {
    void Func_612ef0(void* ev); // 0x612ef0 (group + 0x30)
};
struct CEventCmd_629e {                                // CEventPlayerCommandToGroup (0x1c)
    void Construct(int cmd, void* target);            // 0x4b9dc0
    void Func_4bd620(void* group);                    // 0x4bd620
    char Func_4b3c90();                               // 0x4b3c90
    void Destruct();                                  // 0x4b9e60
    char b[0x1c];
};
struct CEventGroupEv_629e {                            // event for the group (0x14)
    void Construct(void* ped, void* ev);              // 0x4b5800
    void Destruct();                                  // 0x4b58a0
    char b[0x14];
};
void  Func_73b830_629e();                              // 0x73b830
void  Func_4e0de0_629e(void* clump);                   // 0x4e0de0
void* TaskNew_629e(int size);                          // 0x639c00
void* EventNew_629e(int size);                         // 0x4bd3d0
struct CTaskCtor_629e {
    void* PlayerOnFoot();                              // 0x6b23a0
    void* Func_6beee0();                               // 0x6beee0
};
extern float g_c0fd58_629e;                            // 0xc0fd58
extern void* gVtbl_CEventPlayerCommandToGroupAttack_8b739c[]; // 0x8b739c
extern void* gVtbl_CEventPlayerCommandToGroupGather_8b7e6c[]; // 0x8b7e6c
extern char gGroupUsed_c96784[];                       // 0xc96784 (stride 0x2d4)
// player ped initial state: flags, ped state 1, player on-foot task, secondary task 3, and (not
// a group member, no flag 0x400) its ped group made active with a gather command.
// behavioural (the original has an EH frame)
// 0x629e50
void CPedM_62a::Func_629e50(bool groupMember) {
    char* b = (char*)this;
    CPed_629e* p = (CPed_629e*)this;
    Func_73b830_629e();
    g_c0fd58_629e = 1.0f;
    *(unsigned*)(b + 0x1c) |= 1;
    *(unsigned*)(b + 0x40) |= 2;
    p->Func_5fafd0();
    p->Func_5fd600();
    *(unsigned*)(b + 0x46c) |= 0x2000;
    if (*(void**)(b + 0x730))
        (*(CUnk730_629e**)(b + 0x730))->Func_549220();
    p->SetPedState(1);
    p->Func_5faca0(1);
    *(unsigned*)(b + 0x46c) &= 0xfbffffff;
    *(unsigned*)(b + 0x474) = (*(unsigned*)(b + 0x474) & 0xffffffbd) | 0x4000000;
    (*(CIntel_629e**)(b + 0x47c))->Func_61e1a0();
    Func_4e0de0_629e(*(void**)(b + 0x18));
    void* t = TaskNew_629e(0x1c);
    t = t ? ((CTaskCtor_629e*)t)->PlayerOnFoot() : 0;
    ((CTaskMgr_629e*)(*(char**)(b + 0x47c) + 4))->SetTask(t, 4, 0);
    char* data = *(char**)(b + 0x480);
    *(unsigned*)(b + 0x46c) &= 0xffefffff;
    *(int*)(b + 0x4d4) = 0x36;
    if (data)
        *(unsigned*)(data + 0x34) &= ~2u;
    p->Func_627780();
    (*(char**)(b + 0x59c))[0x25] = 0x32;
    if (*(int*)(b + 0xfc) && !(*(unsigned*)(b + 0x1c) & 1))
        *(unsigned*)(b + 0x1c) |= 1;
    *(int*)(b + 0xfc) = 0;
    *(int*)(b + 0x784) = 0;
    t = TaskNew_629e(0x20);
    t = t ? ((CTaskCtor_629e*)t)->Func_6beee0() : 0;
    ((CTaskMgr_629e*)(*(char**)(b + 0x47c) + 4))->SetTaskSecondary(t, 3);
    data = *(char**)(b + 0x480);
    if (!groupMember && !(*(unsigned*)(data + 0x34) & 0x400)) {
        int g = *(int*)(data + 0x38);
        gGroupUsed_c96784[g * 0x2d4] = 1;
        g = *(int*)(*(char**)(b + 0x480) + 0x38);
        ((CPedGroupIntel_629e*)(gPedGroups_c96780[g] + 0x30))->SetDefaultTaskAllocatorType(5);
        CEventCmd_629e ev;
        ev.Construct(0, 0);
        *(void***)ev.b = gVtbl_CEventPlayerCommandToGroupAttack_8b739c;
        ev.Func_4bd620(gPedGroups_c96780[*(int*)(*(char**)(b + 0x480) + 0x38)]);
        if (ev.Func_4b3c90()) {
            CEventCmd_629e* e = (CEventCmd_629e*)EventNew_629e(0x1c);
            if (e) {
                e->Construct(2, 0);
                *(void***)e->b = gVtbl_CEventPlayerCommandToGroupGather_8b7e6c;
            }
            *(short*)(e->b + 0xe) = *(short*)(ev.b + 0xe);
            CEventGroupEv_629e ge;
            ge.Construct(this, e);
            ((CPedGroupEv_629e*)(gPedGroups_c96780[*(int*)(*(char**)(b + 0x480) + 0x38)] + 0x30))->Func_612ef0(&ge);
            ge.Destruct();
        }
        *(void***)ev.b = gVtbl_CEventPlayerCommandToGroupAttack_8b739c;
        ev.Destruct();
    }
    if (*(char**)(b + 0x480))
        (*(CPlayerData_629e**)(b + 0x480))->Func_562070();
}

// CPlayerPed ctor: player data, model 0, initial state; a non-group player gets its own ped group
// (led by it); health from the stats
// 0x62aad0
void CPlayerPedCtor_62a::Construct(int idx, bool groupMember) {
    char* b = (char*)this;
    ((CPedCtor_62a*)this)->Construct(0);
    *(void***)b = gPlayerPedVtbl_8b7eb4;
    *(char**)(b + 0x480) = gPlayersD_62a[idx] + 4;
    ((CPlayerDataCtor_62a*)(gPlayersD_62a[idx] + 4))->Construct();
    ((CPedM_62a*)this)->SetModelIndex(0);
    ((CPedM_62a*)this)->SetInitialState(groupMember);
    void** ref = (void**)(b + 0x71c);
    if (*ref)
        ((CEntityRef_62a*)*ref)->CleanUpOldReference(ref);
    *ref = 0;
    ((CPedM_62a*)this)->SetPedState(1);
    gPlayerIdleAnimBlock_c98f94 = GetAnimBlockIndex_62a("playidles");
    if (!groupMember) {
        char* data = *(char**)(b + 0x480);
        *(int*)(data + 0x38) = CreatePedGroup_62a();
        int g = *(int*)(*(char**)(b + 0x480) + 0x38);
        ((CPedGroupIntel_62a*)(gPedGroups_c96780[g] + 0x30))->SetDefaultTaskAllocatorType(5);
        gPedGroups_c96780[*(int*)(*(char**)(b + 0x480) + 0x38)][0x2d0] = 1;
        ((CPedGroupMembers_62a*)(gPedGroups_c96780[*(int*)(*(char**)(b + 0x480) + 0x38)] + 8))->SetLeader(this);
        ((CPedGroup_62a*)gPedGroups_c96780[*(int*)(*(char**)(b + 0x480) + 0x38)])->Process();
        *(unsigned*)(*(char**)(b + 0x480) + 0x34) &= 0xfffffeff;
        *(unsigned*)(*(char**)(b + 0x480) + 0x34) &= 0xfffffdff;
        *(unsigned*)(*(char**)(b + 0x480) + 0x34) &= 0xfffffbff;
    }
    float h = GetPlayerMaxHealth_62a(9);
    *(float*)(b + 0x544) = h;
    *(float*)(b + 0x540) = h;
    *(unsigned short*)(b + 0x72d) = 0xf0f;
    *(int*)(b + 0x79c) = 0;
    *(int*)(b + 0x7a0) = 0;
    ((CPedSound_62a*)(b + 0x294))->Init(this);
    char* in = *(char**)(b + 0x47c);
    *(float*)(in + 0xc8) = 30.0f;
    *(int*)(in + 0xc4) = 2;
    *(unsigned*)(b + 0x478) ^= ((unsigned)(unsigned char)groupMember << 0x15 ^ *(unsigned*)(b + 0x478)) & 0x200000;
}

// player ped idx created (index 1: the second player's ped type) and added to the world
// 0x62aca0
void SetupPlayerPed_62aca0(int idx) {
    void* m = PedPoolNew_62a();
    char* p = 0;
    if (m) {
        ((CPlayerPedCtor_62a*)m)->Construct(idx, false);
        p = (char*)m;
    }
    *(char**)gPlayers_62a[idx] = p;
    if (idx == 1)
        *(int*)(p + 0x598) = 1;
    p = *(char**)gPlayers_62a[idx];
    char* mat = *(char**)(p + 0x14);
    if (!mat)
        *(float*)(p + 0x10) = 0.0f;
    else {
        float x = *(float*)(mat + 0x30), y = *(float*)(mat + 0x34), z = *(float*)(mat + 0x38);
        ((CMatrix_62a*)mat)->SetRotate(0, 0, 0);
        char* m2 = *(char**)(p + 0x14);
        *(float*)(m2 + 0x30) += x;
        *(float*)(m2 + 0x34) += y;
        *(float*)(m2 + 0x38) = z + *(float*)(m2 + 0x38);
    }
    WorldAdd_62a(*(char**)gPlayers_62a[idx]);
    (*(char**)gPlayers_62a[idx])[0x71a] = 100;
    gPlayers_62a[idx][0xdc] = 0;
}

// population init: counters cleared, the ped and car groups
// 0x62e7d0
void InitPopulation_62e7d0() {
    gPopulationScale_945cb0 = 1.0f;
    for (int i = 0; i < 20; i++)
        if (i != 5) // 0xc9bf90 is not one of them
            gPopulationCounts_c9bf7c[i] = 0;
    g_c9bd1f_62e = 5;
    g_c9bd1e_62e = 0;
    g_945cb4_62e = -1;
    g_945cb8_62e = 0x19;
    g_945cbc_62e = 0x28;
    for (int i = 0; i < 5; i++)
        g_c9d00a_62e[i] = 0;
    LoadPedGroups_62e();
    LoadCarGroups_62e();
}

extern int gGroupOfType_945cc0[][3];         // 0x945cc0: three model groups per type
extern short gGroupCounts_c9c018[];         // 0xc9c018
extern unsigned short gModelGroups_c9c6b0[][21]; // 0xc9c6b0: model ids (0x2a per group)
// is the model in one of the three model groups (0x2a: 21 ids) of the type?
// 0x62dbf0
bool IsModelInGroupOfType_62dbf0(int model, int type) {
    for (int i = 0; i < 3; i++) {
        int g = gGroupOfType_945cc0[type][i];
        for (int k = 0; k < gGroupCounts_c9c018[g]; k++)
            if (model == gModelGroups_c9c6b0[g][k])
                return true;
    }
    return false;
}

extern int gPedTypeCounts_c9bf78[21]; // 0xc9bf78: live peds per category (indexed by ped type)
// counts the ped in (add) or out of its type's population bucket once (ped flag 0x4 at +0x474)
// 0x62ef40
void Func_62ef40(char* ped, char remove) {
    int& flags = *(int*)(ped + 0x474);
    int type = *(int*)(ped + 0x598);
    int d;
    if (!remove) {
        if (flags & 4)
            return;
        flags |= 4;
        d = 1;
    } else {
        if (!(flags & 4))
            return;
        flags &= ~4;
        d = -1;
    }
    switch (type) {
    case 4: case 20: gPedTypeCounts_c9bf78[20] += d; break;
    case 5: case 22: gPedTypeCounts_c9bf78[19] += d; break;
    case 6: gPedTypeCounts_c9bf78[18] += d; break;
    case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16:
        gPedTypeCounts_c9bf78[type] += d; break;
    case 17: gPedTypeCounts_c9bf78[6] += d; break;
    case 18: case 19: gPedTypeCounts_c9bf78[17] += d; break;
    }
}

// 0x62f590
void CIdList_62f590::Clear() {
    ids[0] = -1; ids[1] = -1; ids[2] = -1; ids[3] = -1; ids[4] = -1; ids[5] = -1;
    ids[6] = -1; ids[7] = -1; ids[8] = -1; ids[9] = -1; ids[10] = -1;
    last = -1;
}

// list of up to 23 model ids (shorts), ended by a negative one
struct CIdList_62f {
    int Count();
    void Add(short id);
    short ids[23];
};
// adds the model in the first free (negative) slot
// 0x62f5d0
void CIdList_62f::Add(short id) {
    for (int i = 0; i < 0x17; i++)
        if (ids[i] < 0) {
            ids[i] = id;
            return;
        }
}

// 0x62f660
int CIdList_62f::Count() {
    int n = 0;
    for (int i = 0; i < 0x17 && ids[i] >= 0; i++)
        n++;
    return n;
}

// puts the 128 entries (0x98 bytes) on the free list at +0x4c00
// 0x635000
bool CClass_c9d5c8::Func_635000() {
    char* self = (char*)this;
    for (int i = 0; i < 0x80; i++)
        ((CList_4b0300*)(self + 0x4c00))->AddToFront((CListNode_4b0300*)(self + i * 0x98));
    return true;
}

struct CClass_ca21e0 { bool Func_635e00(); };
// puts the 32 entries (0x58 bytes) on the free list at +0xb0c
// 0x635e00
bool CClass_ca21e0::Func_635e00() {
    char* self = (char*)this;
    for (int i = 0; i < 0x20; i++)
        ((CList_4b0300*)(self + 0xb0c))->AddToFront((CListNode_4b0300*)(self + i * 0x58));
    return true;
}

extern char gSaveSlotDates_ca2ed0_b[8][0x46]; // 0xca2ed0
// 0x636ae0
char* SaveSlotDate_636ae0(int slot) { return gSaveSlotDates_ca2ed0_b[slot]; }

// 0x636e30
void Func_636e30(const char* dir) { sprintf(gSaveFilePrefix, "%s\\%s", dir, "GTASAsf"); }

DWORD GetTimeMsPrecise(); // 0x779260 (platform/unit_70a21d.cpp)

FILE* FileOpen_636(const char* name, const char* mode); // 0x5488a0
int  FileRead_636(FILE* f, void* buf, int size);        // 0x5488f0
bool FileSeek_636(FILE* f, long off, int origin);       // 0x548930
int  FileClose_636(FILE* f);                            // 0x548970
bool Func_5ecb70(int slot, const char* path);           // 0x5ecb70: check a save file
struct CText_636f30 {
    const char* Get(const char* key); // 0x6cda20
};
extern CText_636f30 gText_949960_636;                  // 0x949960
void Func_6cb9c0(const char* fmt, int n, int a, int b, int c, int d, int e, void* out); // 0x6cb9c0: insert numbers
char* Func_6cd280(const char* s);                       // 0x6cd280: GXT to ASCII
void Func_735c40(const char* ascii, void* out);         // 0x735c40: ASCII to GXT
extern int gSaveSlotState_ca3c54_636[8];                // 0xca3c54: 1 empty, 0 used
extern char gSaveSlotNames_ca3100[8][0x104];            // 0xca3100
extern char gSaveSlotDates_ca2ed0[8][0x46];             // 0xca2ed0
extern int g_ca3da0;                                    // 0xca3da0
// scans the eight save files: name (+4) and SYSTEMTIME (+0x11e) of each
// 0x636f30
void Func_636f30() {
    const char* month = 0;
    g_ca3da0 = 0;
    for (int i = 0; i < 8; i++) {
        gSaveSlotState_ca3c54_636[i] = 1;
        gSaveSlotNames_ca3100[i][0] = 0;
        gSaveSlotDates_ca2ed0[i][0] = 0;
    }
    for (int slot = 0; slot < 8; slot++) {
        char path[260];
        unsigned char buf[0x138];
        sprintf(path, "%s%i%s", gSaveFilePrefix, slot + 1, ".b");
        FILE* f = FileOpen_636(path, "rb");
        if (f) {
            FileSeek_636(f, 5, 0);
            FileRead_636(f, buf, 0x138);
            if (strncmp((char*)buf + 4, "THIS FILE IS NOT VALID YET", 0x1a)) {
                gSaveSlotState_ca3c54_636[slot] = 0;
                memcpy(gSaveSlotNames_ca3100[slot], buf + 4, 0x30);
                gSaveSlotNames_ca3100[slot][0x18] = 0;
            }
            FileClose_636(f);
        }
        if (gSaveSlotState_ca3c54_636[slot] == 0) {
            if (!Func_5ecb70(slot, path)) {
                Func_6cb9c0(gText_949960_636.Get("FEC_SLC"), slot + 1, -1, -1, -1, -1, -1, gSaveSlotNames_ca3100[slot]);
                continue;
            }
            SYSTEMTIME* t = (SYSTEMTIME*)(buf + 0x11e);
            static const char* const months[12] = {"MONTH1", "MONTH2", "MONTH3", "MONTH4", "MONTH5", "MONTH6",
                                                    "MONTH7", "MONTH8", "MONTH9", "MONTH10", "MONTH11", "MONTH12"};
            if (t->wMonth >= 1 && t->wMonth <= 12)
                month = Func_6cd280(gText_949960_636.Get(months[t->wMonth - 1]));
            char date[76];
            sprintf(date, "%02d %s %04d %02d:%02d:%02d", t->wDay, month, t->wYear, t->wHour, t->wMinute, t->wSecond);
            Func_735c40(date, gSaveSlotDates_ca2ed0[slot]);
        }
    }
}

// 0x637260
DWORD Func_637260() { return GetTimeMsPrecise(); }

int ShowCameraRaster(void* cam); // 0x779220 (platform/unit_70a21d.cpp)

// 0x637290
void Func_637290(void* cam) { ShowCameraRaster(cam); }

struct CVector2_7793e0 { float x, y; };
void SetMousePosition(CVector2_7793e0* v); // 0x7793e0 (platform/unit_70a21d.cpp)

int CameraBeginUpdate_7791f0(void* cam); // 0x7791f0
// 0x6372a0
int Func_6372a0(void* cam) { return CameraBeginUpdate_7791f0(cam); }

// 0x6372f0
void Func_6372f0(CVector2_7793e0* v) { SetMousePosition(v); }

typedef int (*InputHandler)(int event, void* param);
extern int          gField_ca3dc8; // 0xca3dc8: keyboard handler set
extern InputHandler gField_ca3dcc; // 0xca3dcc: keyboard handler
extern int          gField_ca3dd4; // 0xca3dd4: mouse handler set
extern InputHandler gField_ca3dd8; // 0xca3dd8: mouse handler
extern int          gField_ca3de0; // 0xca3de0: pad handler set
extern InputHandler gField_ca3de4; // 0xca3de4: pad handler

// Input device handler: 0 keyboard, 1 mouse, 2 pad (from the handlers registered by 0x7780e0).
// 0x637310
int SetInputHandler(int device, InputHandler h) {
    switch (device) {
    case 0: gField_ca3dcc = h; gField_ca3dc8 = 1; return 1;
    case 1: gField_ca3dd8 = h; gField_ca3dd4 = 1; return 1;
    case 2: gField_ca3de4 = h; gField_ca3de0 = 1; return 1;
    }
    return 0;
}

// Command-line option "-vms": clears 0x946604. Argument in eax (file-local convention).
// 0x637380
static int Func_637380(const char* arg) {
    if (strcmp(arg, "-vms") == 0) {
        gField_946604 = 0;
        return 1;
    }
    return 0;
}

// sends a keyboard event to the keyboard handler (2 = not handled)
// 0x6373c0
int SendKeyboardEvent(int msg, void* arg) {
    if (gField_ca3dc8)
        return gField_ca3dcc(msg, arg);
    return 2;
}

// 0x637440
void Func_637440() {
    Func_827660();
    Func_827740();
    Func_827970();
}

// Defaults of the settings block: title, 640x480, 30, flags.
// 0x637460
int Func_637460() {
    gWindowTitle = "GTA: San Andreas";
    gField_ca3db0 = 640;
    gField_ca3db4 = 480;
    gField_ca3db8 = 30;
    gField_ca3dbc = 0;
    gField_ca3dc4 = 0;
    gField_ca3dcc = 0;
    gField_ca3dc8 = 0;
    gField_ca3dd0 = 1;
    gField_ca3dd8 = 0;
    gField_ca3dd4 = 0;
    gField_ca3ddc = 2;
    gField_ca3de4 = 0;
    gField_ca3de0 = 0;
    return Func_77b340();
}

// Dispatcher: the game-side handler first; what it leaves (2) is handled here. 0x1e also sets the
// quit flag.
// 0x637a10
int Func_637a10(int msg, int arg) {
    int r = Func_54f000(msg, arg);
    if (msg == 0x1e)
        gField_ca3dbc = 1;
    if (r != 2)
        return r;
    switch (msg) {
    case 0x17: return Func_77a220() != 0;
    case 0x01: Func_637a10(2, arg); return 1;
    case 0x03:
    case 0x0a: return 1;
    case 0x25: return Func_637380((const char*)arg) != 0;
    case 0x16: Func_637440(); return 1;
    case 0x15: return Func_637b20(arg) != 0;
    case 0x19: Func_779910(); return 1;
    case 0x18: return Func_637460() != 0;
    }
    return 2;
}

// Engine start-up for the window (event 0x15): 0x8279b0 with 0x779510() and 0x400000, then events 3,
// 9 and 4 (2 = not handled is fine), 0x8277b0 with the window handle, event 0x17 (default
// 0x77a220), 0x8276b0; on failure undoes with 0x827740 / 0x827970. Same shape as RenderWare's
// skeleton RwEngineInit/Open/Start (from memory, unverified), so no names.
// 0x637b20
int Func_637b20(int hWnd) {
    if (!Func_8279b0(Func_779510(), 0, 0x400000))
        return 0;
    Func_54f000(3, 0);
    Func_779520();
    int r = Func_54f000(9, 0);
    if (r != 2 && !r)
        return 0;
    r = Func_54f000(4, 0);
    if (r != 2 && !r)
        return 0;
    int param = hWnd;
    if (Func_8277b0(&param)) {
        r = Func_54f000(0x17, hWnd);
        if (r == 2)
            r = Func_77a220() != 0;
        if (r && Func_8276b0()) {
            Func_54f000(0xa, 0);
            Func_779530();
            Func_827d70(1);
            Func_827da0(1);
            return 1;
        }
        Func_827740();
    }
    Func_827970();
    return 0;
}

struct CPtrListDouble_638 {
    void Flush(); // 0x567f20
};
extern int g_ca3df4_638;                     // 0xca3df4
extern CPtrListDouble_638 gList_ca3e04_638;  // 0xca3e04
struct CRec_ca3e08 { char used; char pad[0x1b]; };
extern CRec_ca3e08 gRecs_ca3e08[100];         // 0xca3e08
// 0x638000
void Func_638000() {
    g_ca3df4_638 = 0;
    gList_ca3e04_638.Flush();
    for (int i = 0; i < 100; i++)
        gRecs_ca3e08[i].used = 0;
}

