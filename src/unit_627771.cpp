#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "Placeable.h"
#include <new>

// Unit 0x627771-0x62d160 (no RTTI): player ped move anims and player setup. objmap puts 0x624f50-0x62d160
// in one object with CPlayerPed, so this may be part of entities/PlayerPed.cpp.
char* PedPoolNew_62a();                               // 0x600990 (CPed::operator new: a ped pool slot)
void WorldAdd_62a(void* e);                           // 0x57c410
extern char gPlayers_62a[2][0x190];                   // 0xc100d0
struct CPlayerDataCtor_62a {
    void Construct();                            // 0x564830 (CPlayerPedData, player info + 4)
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
void CPlayerPed::SetInitialState(bool groupMember) {
    char* b = (char*)this;
    CPlayerPed* p = this;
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
    ((CPlayerPedP_627*)this)->Func_627780();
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
CPlayerPed::CPlayerPed(int idx, bool groupMember) : CPed(0) {
    m_playerData = gPlayersD_62a[idx] + 4;
    ((CPlayerDataCtor_62a*)(gPlayersD_62a[idx] + 4))->Construct();
    SetModelIndex(0);
    SetInitialState(groupMember);
    void** ref = (void**)&field_71c;
    if (*ref)
        ((CEntity*)*ref)->CleanUpOldReference(ref);
    *ref = 0;
    SetPedState(1);
    gPlayerIdleAnimBlock_c98f94 = GetAnimBlockIndex_62a("playidles");
    if (!groupMember) {
        char* data = m_playerData;
        *(int*)(data + 0x38) = CreatePedGroup_62a();
        int g = *(int*)(m_playerData + 0x38);
        ((CPedGroupIntel_62a*)(gPedGroups_c96780[g] + 0x30))->SetDefaultTaskAllocatorType(5);
        gPedGroups_c96780[*(int*)(m_playerData + 0x38)][0x2d0] = 1;
        ((CPedGroupMembers_62a*)(gPedGroups_c96780[*(int*)(m_playerData + 0x38)] + 8))->SetLeader(this);
        ((CPedGroup_62a*)gPedGroups_c96780[*(int*)(m_playerData + 0x38)])->Process();
        *(unsigned*)(m_playerData + 0x34) &= 0xfffffeff;
        *(unsigned*)(m_playerData + 0x34) &= 0xfffffdff;
        *(unsigned*)(m_playerData + 0x34) &= 0xfffffbff;
    }
    float h = GetPlayerMaxHealth_62a(9);
    field_544 = h;
    field_540 = h;
    field_72d = 0xf; // the original stores the short 0xf0f over +0x72d / +0x72e
    field_72e = 0xf;
    field_79c = 0;
    field_7a0 = 0;
    m_speechAudio.Initialise(this);
    char* in = (char*)m_intelligence;
    *(float*)(in + 0xc8) = 30.0f;
    *(int*)(in + 0xc4) = 2;
    field_478 ^= ((unsigned)(unsigned char)groupMember << 0x15 ^ field_478) & 0x200000;
}

// player ped idx created (index 1: the second player's ped type) and added to the world
// 0x62aca0
void SetupPlayerPed_62aca0(int idx) {
    void* m = PedPoolNew_62a();
    char* p = 0;
    if (m)
        p = (char*)new (m) CPlayerPed(idx, false);
    *(char**)gPlayers_62a[idx] = p;
    if (idx == 1)
        *(int*)(p + 0x598) = 1;
    p = *(char**)gPlayers_62a[idx];
    char* mat = *(char**)(p + 0x14);
    if (!mat)
        *(float*)(p + 0x10) = 0.0f;
    else {
        float x = *(float*)(mat + 0x30), y = *(float*)(mat + 0x34), z = *(float*)(mat + 0x38);
        ((CMatrix*)mat)->SetRotateXYZ(0, 0, 0);
        char* m2 = *(char**)(p + 0x14);
        *(float*)(m2 + 0x30) += x;
        *(float*)(m2 + 0x34) += y;
        *(float*)(m2 + 0x38) = z + *(float*)(m2 + 0x38);
    }
    WorldAdd_62a(*(char**)gPlayers_62a[idx]);
    (*(char**)gPlayers_62a[idx])[0x71a] = 100;
    gPlayers_62a[idx][0xdc] = 0;
}
