#include <windows.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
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
void UpdateRunningStats_627(); // 0x5732c0
CAssoc_627* AddAnimation_627(void* clump, int group, int id); // 0x4ddc10
CAssoc_627* BlendAnimation_627(void* clump, int group, int id, float delta); // 0x4de870
struct CPad_627 {
    char Func_551510();                      // 0x551510
};
struct CPlayerPedP_627 {
    CPad_627* GetPad();                      // 0x6260e0
    float Func_627570(int a);                // 0x627570
    void Func_627780();
    void Func_629410(CVector* target);
    void Func_629740(bool on);
    void Func_6298c0(bool on);
};
extern unsigned g_c0fd74_627;                // 0xc0fd74: game time (ms)
extern char  g_9e0c9f_627;                   // 0x9e0c9f
extern float g_c0fd58_627;                   // 0xc0fd58
extern unsigned short gWeather_bfc5c8_627[]; // 0xbfc5c8 (stride 0x238, index 0xbfc4a1)
extern unsigned char g_bfc4a1_627;           // 0xbfc4a1
struct CAnimAssociationDelete_627 { virtual void DeletingDestructor(unsigned flags); };
static void DeleteAssociation_627(CAssoc_627* association) {
    reinterpret_cast<CAnimAssociationDelete_627*>(association)->DeletingDestructor(1);
}

class CUnk_627771 { // placeholder: class unknown (row 0x627771)
public:
    void Func_629d70(); // 0x629d70
    void Func_62aac0();
};

// Player movement animation branches needed by the intro and ordinary on-foot movement.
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
    CAssoc_627* a89 = GetAssociation_627(clump, 0x89);
    CAssoc_627* a8a = GetAssociation_627(clump, 0x8a);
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
    float moveBlend = *(float*)(pd + 0x14);
    int& moveState = *(int*)(b + 0x534);
    if (moveBlend != 0.0f || sprint) {
        if (a6 || a7 || (!idle && (sprint || moveState == 7)))
            gta_missing_at(0x627cab, "player move anims: sprint or stop transition");
        int group = *(int*)(b + 0x4d4);
        if (idle) {
            if (!a5)
                a5 = AddAnimation_627(clump, group, 5);
            else {
                a5->blendAmount = 1.0f;
                a5->blendDelta = 0.0f;
            }
            if (walk) walk->SetCurrentTime(0.0f);
            if (run) run->SetCurrentTime(0.0f);
            DeleteAssociation_627(idle);
            if (a10) a10->blendDelta = -4.0f;
            if (sprint) DeleteAssociation_627(sprint);
            moveState = 4;
        }
        if (a89) DeleteAssociation_627(a89);
        if (a8a) DeleteAssociation_627(a8a);
        if (!walk) {
            walk = AddAnimation_627(clump, group, 0);
            walk->blendAmount = 0.0f;
        }
        if (!run) {
            run = AddAnimation_627(clump, group, 1);
            run->blendAmount = 0.0f;
        }
        if (a5 && (!(a5->flags & 1) ||
                   *(float*)(a5->hier + 0x10) < a5->currentTime + a5->timeStep)) {
            DeleteAssociation_627(a5);
            walk->flags |= 1;
            run->flags |= 1;
            a5 = 0;
        }
        if (a5) {
            if (moveState == 7) moveState = 1;
            walk->flags &= 0xfffe;
            run->flags &= 0xfffe;
            walk->blendAmount = 0.0f;
            run->blendAmount = 0.0f;
        } else {
            if (moveBlend < 1.0f) {
                walk->blendAmount = 1.0f;
                run->blendAmount = 0.0f;
            } else if (moveBlend < 2.0f) {
                walk->blendAmount = (float)(2.0 - moveBlend);
                run->blendAmount = (float)(moveBlend - 1.0);
            } else {
                walk->blendAmount = 0.0f;
                run->blendAmount = 1.0f;
            }
            walk->blendDelta = 0.0f;
            run->blendDelta = 0.0f;
            moveState = moveBlend >= 1.0f ? 6 : 4;
            if (moveBlend >= 2.0f) UpdateRunningStats_627();
        }
    } else {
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
    }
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

struct CWeaponInfoView_62a5;
CWeaponInfoView_62a5* GetWeaponInfo_62a5(int type, char skill); // 0x7771e0
struct CWeaponView_6282 { void Func_76de50(); }; // 0x76de50
struct CPedView_6282 { void Func_602660(int type); }; // 0x602660 (sets the current weapon)
struct CCameraView_6282 { void Func_5171e0(); };      // 0x5171e0
extern CCameraView_6282 gCamera_6282;                 // 0xbfc448
void Func_775fa0_6282(int pedType);                   // 0x775fa0
// the change to a new weapon type: the old one put away, the clip refilled up to its size, aiming
// dropped for a weapon that cannot aim
// 0x628270
void CPlayerPed::Func_628270(int type) {
    CWeapon* w = &m_weapons[m_currentWeaponSlot];
    if (w)
        ((CWeaponView_6282*)w)->Func_76de50();
    if (m_pedState == 0xc)
        gCamera_6282.Func_5171e0();
    ((CPedView_6282*)this)->Func_602660(type);
    m_playerData[0x20] = m_currentWeaponSlot;
    *(float*)(m_playerData + 0x2c) = 0.0f;
    char* info = (char*)GetWeaponInfo_62a5(m_weapons[m_currentWeaponSlot].type, Func_602970());
    CWeapon* cw = &m_weapons[m_currentWeaponSlot];
    int clip = *(short*)(info + 0x20);
    cw->inClip = cw->total < clip ? cw->total : clip;
    unsigned flags = *(unsigned*)(info + 0x18);
    if (!(flags & 1) && (m_pedType == 0 || m_pedType == 1)) {
        if (field_71c)
            ((CEntity*)field_71c)->CleanUpOldReference((void**)&field_71c);
        field_71c = 0;
        gCamera_6282.Func_5171e0();
        Func_775fa0_6282(m_pedType);
    }
    if (!((*(unsigned*)(info + 0x18) >> 3) & 1))
        *(unsigned*)(m_playerData + 0x34) &= ~8;
    char* a = (char*)GetAssociation_627(m_rwObject, 0xe0);
    if (a)
        *(unsigned short*)(a + 0x2e) |= 9;
    gCamera_6282.Func_5171e0();
}

// 0x628900
void CPlayerPed::Func_628900() {
    if (field_79c)
        gta_missing_at(0x628916, "draw the alternate targeting marker");
}

// move anim speed (player data +0x14): twice the 2d distance to target (at least 2), else by the
// move state (+0x534: 4 -> 1, 6 -> 1.8, 7 -> 2.5, other 0); then 0x627780
// 0x629410
void CPlayerPedP_627::Func_629410(CVector* target) {
    CPed* ped = (CPed*)this;
    if (target) {
        CVector* pos = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
        float d[2];
        d[0] = target->x - pos->x;
        d[1] = target->y - pos->y;
        *(float*)(ped->m_playerData + 0x14) = (float)sqrt(d[1] * d[1] + d[0] * d[0]) * 2.0f;
        if (2.0f >= *(float*)(ped->m_playerData + 0x14))
            *(float*)(ped->m_playerData + 0x14) = 2.0f;
    } else {
        switch (ped->field_534) {
        case 4: *(float*)(ped->m_playerData + 0x14) = 1.0f; break;
        case 6: *(float*)(ped->m_playerData + 0x14) = 1.8f; break;
        case 7: *(float*)(ped->m_playerData + 0x14) = 2.5f; break;
        default: *(float*)(ped->m_playerData + 0x14) = 0.0f; break;
        }
    }
    Func_627780();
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
// player data +0x34 flag 0x200 set / cleared; set (without 0x400) makes the player's group active
// (allocator 5) with a gather command when the attack command test (0x4b3c90) allows it
// behavioural (the original has an EH frame)
// 0x629740
void CPlayerPedP_627::Func_629740(bool on) {
    char* b = (char*)this;
    if (!on) {
        *(unsigned*)(*(char**)(b + 0x480) + 0x34) &= ~0x200u;
        return;
    }
    *(unsigned*)(*(char**)(b + 0x480) + 0x34) |= 0x200;
    char* data = *(char**)(b + 0x480);
    if (*(unsigned*)(data + 0x34) & 0x400)
        return;
    gGroupUsed_c96784[*(int*)(data + 0x38) * 0x2d4] = 1;
    ((CPedGroupIntel_629e*)(gPedGroups_c96780[*(int*)(*(char**)(b + 0x480) + 0x38)] + 0x30))->SetDefaultTaskAllocatorType(5);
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

// player data +0x34 flag 0x400 set / cleared; set (without 0x200) makes the player's group inactive
// 0x6298c0
void CPlayerPedP_627::Func_6298c0(bool on) {
    CPlayerPed* p = (CPlayerPed*)this;
    if (on) {
        *(unsigned*)(p->m_playerData + 0x34) |= 0x400;
        if (!(*(unsigned*)(p->m_playerData + 0x34) & 0x200)) {
            gGroupUsed_c96784[*(int*)(p->m_playerData + 0x38) * 0x2d4] = 0;
            ((CPedGroupIntel_629e*)(gPedGroups_c96780[*(int*)(p->m_playerData + 0x38)] + 0x30))->SetDefaultTaskAllocatorType(5);
        }
    } else
        *(unsigned*)(p->m_playerData + 0x34) &= ~0x400u;
}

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

// ---- for 0x62a550 / 0x62adb0
class CTask;
struct CPadView_62a5 {
    bool Func_551bf0();   // 0x551bf0 (group recruit held)
    bool Func_551c10();   // 0x551c10 (group disband held)
    bool Func_551070();   // 0x551070 next weapon
    bool Func_551040();   // 0x551040 previous weapon
    int Func_550b90(CPed* ped); // 0x550b90
};
struct CPlayerPedView_62a5 {
    void Func_626d00();            // 0x626d00
    void Func_629930(CEntity* e);  // 0x629930
    void Func_60bf60(int slot, float f); // 0x60bf60
    void Func_628270(int type);    // 0x628270
};
struct CGroupView_62a5 { float Func_616a20(); }; // 0x616a20
struct CMembers_62a5 { int Func_6121a0(); };     // 0x6121a0 the follower count
struct CWeaponView_62a5 { bool Func_76dda0(); bool Func_771290(); }; // 0x76dda0, 0x771290
struct CIntelView_62a5 { CTask* Func_61d4b0(); char* Func_61d310(); }; // 0x61d4b0, 0x61d310
struct CWeaponInfoView_62a5 { int fireType; };
CWeaponInfoView_62a5* GetWeaponInfo_62a5(int type, char skill); // 0x7771e0
struct CAcqView_62a5 { void Func_625330(int how, unsigned bits); }; // 0x625330 (clears the bits)
bool Func_625f00();               // 0x625f00
int Func_560da0_62a5(int a, int b); // 0x560da0
short Func_468270();              // 0x468270
int Func_43fa60_62a5();           // 0x43fa60
int Func_444000_62a5();           // 0x444000
int Func_6251d0_62a5(int pedType); // 0x6251d0 the ped type's bit
char* Func_560ee0_62a5(int player); // 0x560ee0 the player's ped
struct CPedPool_62a5 { char* objects; unsigned char* flags; int size; };
extern CPedPool_62a5* gPedPool_62a5;  // 0xc018a8
extern char g_abaa48;             // 0xabaa48
extern char g_bfc063_62a5;        // 0xbfc063
extern float g_c0fd4c;            // 0xc0fd4c
extern unsigned g_c0fd40_62a5;    // 0xc0fd40
extern short g_bfcc78;            // 0xbfcc78 a camera mode
static inline CPedGroupIntel_629e* GroupIntel_62a5(char* pd) { return (CPedGroupIntel_629e*)(gPedGroups_c96780[*(int*)(pd + 0x38)] + 0x30); }
static inline CMembers_62a5* GroupMembers_62a5(char* pd) { return (CMembers_62a5*)(gPedGroups_c96780[*(int*)(pd + 0x38)] + 8); }

// the group buttons: held to the end (1.2 s) 0x626d00; tapped, a recruit / follow-me command (with
// a remark by distance), or the disband; every 32 frames the gang (type 8) acquaintance to type 6
// follows the player's wanted level
// 0x62a550
void CPlayerPed::Func_62a550(void* p) {
    CPadView_62a5* pad = (CPadView_62a5*)p;
    if (g_abaa48 == 1)
        return;
    CEntity* tgt = (CEntity*)field_71c;
    if (g_bfc063_62a5 && !tgt)
        tgt = (CEntity*)field_79c;
    if (!Func_560da0_62a5(-1, 0)) {
        if (pad->Func_551bf0()) {
            char* pd = m_playerData;
            *(unsigned short*)(pd + 0x8a) += (short)(int)(g_c0fd4c / 50.0 * 1000.0);
            pd = m_playerData;
            if (*(unsigned short*)(pd + 0x8a) == 1200 && !(*(unsigned*)(pd + 0x34) & 0x100))
                ((CPlayerPedView_62a5*)this)->Func_626d00();
        } else {
            char* pd = m_playerData;
            unsigned short t = *(unsigned short*)(pd + 0x8a);
            if (t && t < 1200) {
                if (tgt && tgt->m_type == 3 && (((CPed*)tgt)->m_pedType == 8 || Func_625f00())) {
                    if (!(*(unsigned*)(pd + 0x34) & 0x100))
                        ((CPlayerPedView_62a5*)this)->Func_629930(tgt);
                } else if (!(*(unsigned*)(pd + 0x34) & 0x400) && GroupMembers_62a5(pd)->Func_6121a0()) {
                    gPedGroups_c96780[*(int*)(m_playerData + 0x38)][4] = 1;
                    GroupIntel_62a5(m_playerData)->SetDefaultTaskAllocatorType(5);
                    CEventCmd_629e ev;
                    ev.Construct(0, 0);
                    *(void***)ev.b = gVtbl_CEventPlayerCommandToGroupAttack_8b739c;
                    ev.Func_4bd620(gPedGroups_c96780[*(int*)(m_playerData + 0x38)]);
                    if (ev.Func_4b3c90()) {
                        CEventCmd_629e* e = (CEventCmd_629e*)EventNew_629e(0x1c);
                        if (e) {
                            e->Construct(2, 0);
                            *(void***)e->b = gVtbl_CEventPlayerCommandToGroupGather_8b7e6c;
                        }
                        *(short*)(e->b + 0xe) = *(short*)(ev.b + 0xe);
                        CEventGroupEv_629e ge;
                        ge.Construct(this, e);
                        ((CPedGroupEv_629e*)(gPedGroups_c96780[*(int*)(m_playerData + 0x38)] + 0x30))->Func_612ef0(&ge);
                        ge.Destruct();
                    }
                    *(void***)ev.b = gVtbl_CEventPlayerCommandToGroupAttack_8b739c;
                    ev.Destruct();
                    int n = GroupMembers_62a5(m_playerData)->Func_6121a0();
                    if (n > 0) {
                        float d = ((CGroupView_62a5*)gPedGroups_c96780[*(int*)(m_playerData + 0x38)])->Func_616a20();
                        int id;
                        if (n <= 1)
                            id = d < 3.0f ? 0x9c : d < 10.0f ? 0x9a : 0x98;
                        else
                            id = d < 3.0f ? 0x9b : d < 10.0f ? 0x99 : 0x97;
                        Func_60bd00(id, 0, 1.0f, 0, 0, 0);
                    }
                }
            }
            *(unsigned short*)(m_playerData + 0x8a) = 0;
        }
    }
    if (*(unsigned*)(m_playerData + 0x34) & 0x100)
        return;
    if (!Func_560da0_62a5(-1, 0)) {
        if (pad->Func_551c10()) {
            char* pd = m_playerData;
            *(unsigned short*)(pd + 0x88) += Func_468270();
            if (*(unsigned short*)(m_playerData + 0x88) >= 1200)
                ((CPlayerPedView_62a5*)this)->Func_626d00();
        } else {
            char* pd = m_playerData;
            unsigned short t = *(unsigned short*)(pd + 0x88);
            if (t && t < 1200) {
                if (tgt && tgt->m_type == 3 && ((CPed*)tgt)->m_pedType == 8) {
                    ((CPlayerPedView_62a5*)this)->Func_629930(tgt);
                } else if (!(*(unsigned*)(pd + 0x34) & 0x200) && GroupMembers_62a5(pd)->Func_6121a0()) {
                    gPedGroups_c96780[*(int*)(m_playerData + 0x38)][4] = 0;
                    GroupIntel_62a5(m_playerData)->SetDefaultTaskAllocatorType(5);
                    int n = GroupMembers_62a5(m_playerData)->Func_6121a0();
                    if (n > 0) {
                        ((CGroupView_62a5*)gPedGroups_c96780[*(int*)(m_playerData + 0x38)])->Func_616a20();
                        Func_60bd00(n <= 1 ? 0xa0 : 0x9f, 0, 1.0f, 0, 0, 0);
                    }
                }
            }
            *(unsigned short*)(m_playerData + 0x88) = 0;
        }
    }
    if ((g_c0fd40_62a5 & 0x1f) != 6)
        return;
    CPedPool_62a5* pool = gPedPool_62a5;
    for (int i = pool->size; i; ) {
        i--;
        if (pool->flags[i] & 0x80)
            continue;
        CPed* ped = (CPed*)(pool->objects + i * 0x7c4);
        if (!ped || ped->m_pedType != 8)
            continue;
        char* pp = Func_560ee0_62a5(-1);
        char* w = ((CPed*)pp)->m_playerData ? *(char**)((CPed*)pp)->m_playerData : 0;
        if (*(int*)(w + 0x2c) > 0)
            ped->m_acquaintance.SetAsAcquaintance(4, Func_6251d0_62a5(6));
        else
            ((CAcqView_62a5*)&ped->m_acquaintance)->Func_625330(4, Func_6251d0_62a5(6));
        pool = gPedPool_62a5;
    }
}

// CPlayerPed ctor: player data, model 0, initial state; a non-group player gets its own ped group
// (led by it); health from the stats
// 0x62aac0
void CUnk_627771::Func_62aac0() { Func_629d70(); }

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

static inline bool Usable_62a(CPed* ped, int i) {
    return ped->m_weapons[i].type && ((CWeaponView_62a5*)&ped->m_weapons[i])->Func_76dda0();
}
// the weapon switch buttons: the next / previous usable weapon slot (+0x20 of the player data); an
// empty gun falls back to a lower slot; the change is made unless an aim task blocks it
// 0x62adb0
void CPlayerPed::Func_62adb0(void* p) {
    CPadView_62a5* pad = (CPadView_62a5*)p;
    if (Func_43fa60_62a5() & 0xff)
        return;
    if (field_fc)
        return;
    if (((CIntelView_62a5*)m_intelligence)->Func_61d4b0())
        return;
    char* pd = m_playerData;
    if (!field_71c && !(*(unsigned*)(pd + 0x34) & 8) && !pd[0x85] && !(*(unsigned*)(pd + 0x34) & 0x800)) {
        if (pad->Func_551070()) {
            short m = g_bfcc78;
            if (m != 0x22 && m != 0x2a && m != 7 && m != 0x27 && m != 8 && m != 0x28 && m != 0x33 && m != 0x34 && m != 0x2e) {
                m_playerData[0x20] = m_currentWeaponSlot + 1;
                for (; m_playerData[0x20] < 13; m_playerData[0x20]++) {
                    if (Usable_62a(this, m_playerData[0x20])) {
                        if (!(Func_444000_62a5() & 0xff))
                            goto picked;
                        if (((CWeaponView_62a5*)&m_weapons[m_playerData[0x20]])->Func_771290())
                            goto picked;
                    }
                }
                m_playerData[0x20] = 0;
            }
        } else if (pad->Func_551040()) {
            short m = g_bfcc78;
            if (m != 0x22 && m != 7 && m != 8 && m != 0x33 && m != 0x2e) {
                m_playerData[0x20] = m_currentWeaponSlot - 1;
                for (;;) {
                    if (m_playerData[0x20] < 0)
                        m_playerData[0x20] = 12;
                    if (!m_playerData[0x20])
                        break;
                    if (Usable_62a(this, m_playerData[0x20])) {
                        if (!(Func_444000_62a5() & 0xff))
                            break;
                        if (((CWeaponView_62a5*)&m_weapons[m_playerData[0x20]])->Func_771290())
                            break;
                    }
                    m_playerData[0x20]--;
                }
            }
        }
    }
picked:
    if (!GetWeaponInfo_62a5(m_weapons[m_currentWeaponSlot].type, 1)->fireType)
        goto change;
    if (pad->Func_550b90(this) && m_weapons[m_currentWeaponSlot].type == 0x26)
        goto change;
    if (m_weapons[m_currentWeaponSlot].total > 0)
        goto change;
    {
        short m = g_bfcc78;
        if (m == 0x22 || m == 7 || m == 8 || m == 0x33)
            return;
    }
    if (m_weapons[m_currentWeaponSlot].type == 0x28 && m_weapons[8].type == 0x27)
        m_playerData[0x20] = 8;
    else
        m_playerData[0x20] = m_currentWeaponSlot - 1;
    for (;;) {
        signed char c = m_playerData[0x20];
        if (c < 0) {
            m_playerData[0x20] = 0;
            break;
        }
        if (c == 5 && m_weapons[5].type == 5)
            break;
        if (m_weapons[c].total > 0 && c != 0x12 && c != 0x11 && c != 0x10)
            break;
        m_playerData[0x20]--;
    }
change:
    if (m_playerData[0x20] == m_currentWeaponSlot)
        return;
    {
        CIntelView_62a5* in = (CIntelView_62a5*)m_intelligence;
        if (in->Func_61d310()) {
            char b = in->Func_61d310()[0x10];
            if (b == 2 || b == 3)
                return;
            char* t = in->Func_61d310();
            if (t[0x10] == 4 && *(int*)(t + 0x2c))
                return;
        }
    }
    ((CPlayerPedView_62a5*)this)->Func_60bf60(m_currentWeaponSlot, -1000.0f);
    signed char s = m_playerData[0x20];
    if (s != -1)
        ((CPlayerPedView_62a5*)this)->Func_628270(m_weapons[s].type);
}

// ---- 0x62c1a0 the player's per-frame control
struct CPadView_62c {
    bool Func_550c60(CPed* ped); // 0x550c60
    int Func_550b90(CPed* ped);  // 0x550b90
    bool Func_5510a0();          // 0x5510a0
    bool Func_54f9d0();          // 0x54f9d0
    char pad_0[0x12];
    short field_12;              // +0x12
    char pad_14[0x2e];
    short field_42;              // +0x42
};
CPadView_62c* GetPad_550530(int i);  // 0x550530
struct CPlayerPedView_62c {
    void Func_57beb0();                     // 0x57beb0 (on the player data's +0x0)
    void Func_568d80();                     // 0x568d80
    bool Func_6271e0(bool use, float rate); // 0x6271e0
    void Func_626880();                     // 0x626880
    bool Func_5fb0a0();                     // 0x5fb0a0
    void Func_62adb0(CPadView_62c* pad);    // 0x62adb0
    void Func_6264a0();                     // 0x6264a0
    void Func_5fae60(float heading, int a, int b); // 0x5fae60
    void Func_5fb980(int t);                // 0x5fb980
    void Func_5fd600();                     // 0x5fd600
    void Func_62a550(CPadView_62c* pad);    // 0x62a550
    void Func_542480();                     // 0x542480 UpdateRpHAnim
    char* Func_545010();                    // 0x545010 the col model
    float Func_555750();                    // 0x555750
};
struct CWeaponView_62c { void Func_770c00(CPed* ped); }; // 0x770c00
struct CIntelView_62c { void* Func_61d310(); void* Func_61d410(); }; // 0x61d310, 0x61d410
struct CAudioFront_62c { void Func_512f80(int ev, float a, float b); }; // 0x512f80
extern CAudioFront_62c gAudioFront_93c998; // 0x93c998
struct CCameraView_62c { bool Func_518770(); }; // 0x518770
extern CCameraView_62c gCamera_62c; // 0xbfc448
struct CGroupView_62c { float Func_616ae0(CPed** out); }; // 0x616ae0
struct CMembershipView_62c { int Func_6121a0(); CPed* Func_6120c0(int i); }; // 0x6121a0, 0x6120c0
void Func_73b830();                // 0x73b830
void Func_73b7e0(float f);         // 0x73b7e0
float Func_570260(int stat);       // 0x570260
int Func_57d1a0(CPed* ped);        // 0x57d1a0 the player index
void Func_4255a0(int veh);         // 0x4255a0
bool GetWaterLevel_62c(float x, float y, float z, float* level, bool a, CVector* n); // 0x725b30
int Func_560da0(int a, int b);     // 0x560da0
unsigned Func_41cbe0();            // 0x41cbe0
float Func_41cc40(float lo, float hi); // 0x41cc40 random float
int RandomRange_62c(int lo, int hi);   // 0x407320
bool Func_440df0();                // 0x440df0
float LimitAngle_62c(float a);     // 0x54ca40
extern float g_c0fd50_62c;         // 0xc0fd50 time step
extern unsigned g_c0fd74_62c;      // 0xc0fd74
extern unsigned g_c0fd40_62c;      // 0xc0fd40
extern unsigned char g_bfc4a1_62c; // 0xbfc4a1 the active camera
extern char g_bfc5c8_62c[];        // 0xbfc5c8 the cameras (0x238 each)
extern char gPlayers_c100d0_62c[][0x190]; // 0xc100d0 player records
extern int g_bffbe4;               // 0xbffbe4
extern char gPedGroupRaw_62c[][0x2d4];    // 0xc96780 the ped groups
// the player's per-frame control: timers, the base ped control, aiming / heading from the
// camera, standing still, breath under water and remarks to the group
// 0x62c1a0
void CPlayerPed::Vfunc10() {
    CPlayerPedView_62c* self = (CPlayerPedView_62c*)this;
    char* pd = m_playerData;
    if (*(unsigned char*)(pd + 0x21))
        (*(unsigned char*)(pd + 0x21))--;
    if (!*(unsigned char*)(m_playerData + 0x21))
        *(int*)(m_playerData + 0x30) = 0;
    pd = m_playerData;
    if (pd[0x41]) {
        if ((int)*(unsigned char*)(pd + 0x40) - 1 > 0) {
            pd[0x40]--;
        } else {
            pd[0x40] = 0;
            Func_73b830();
            m_playerData[0x41] = 0;
        }
    }
    if (m_playerData[0x40])
        Func_73b7e0((float)(*(unsigned char*)(m_playerData + 0x40) / 255.0));
    pd = m_playerData;
    if (pd[0x34] & 0x80) {
        double v = *(float*)(pd + 0x44);
        if (Func_570260(8) > v)
            *(float*)(m_playerData + 0x44) = g_c0fd50_62c + g_c0fd50_62c + *(float*)(m_playerData + 0x44);
        *(unsigned*)(m_playerData + 0x34) &= ~0x80;
    }
    *(unsigned*)(m_playerData + 0x34) |= 0x80;
    CPed::Vfunc10();
    field_478 |= 0x100;
    if ((m_flags >> 6) & 1)
        return;
    CPadView_62c* pad;
    if (m_pedType == 0)
        pad = GetPad_550530(0);
    else if (m_pedType == 1)
        pad = GetPad_550530(1);
    else
        pad = 0;
    ((CPlayerPedView_62c*)(m_playerData ? *(char**)m_playerData : 0))->Func_57beb0();
    self->Func_568d80();
    if (m_weapons[m_currentWeaponSlot].type == 0x26)
        gta_missing_at(0x62c304, "player control: sniper rifle zoom");
    if (m_weapons[m_currentWeaponSlot].type == 9 && m_pedState != 0x10 && !(field_46c & 0x100))
        ((CIntelView_62c*)m_intelligence)->Func_61d410();
    if (field_71c)
        gta_missing_at(0x62c49e, "player control: a locked-on target");
    {
        int s = field_534;
        if (s == 6) {
            self->Func_6271e0(0, 0.3f);
        } else if (s == 0) {
            if ((field_46c & 0x100) && field_58c && *(int*)((char*)field_58c + 0x594) != 0xa)
                self->Func_6271e0(0, 1.0f);
        } else if (s != 7) {
            self->Func_6271e0(0, 1.0f);
        }
    }
    ((CWeaponView_62c*)&m_weapons[m_currentWeaponSlot])->Func_770c00(this);
    if (m_pedState == 0x37 || m_pedState == 0x36) {
        self->Func_626880();
        return;
    }
    if (pad) {
        if (pad->Func_550c60(this)) {
            int t = m_weapons[m_currentWeaponSlot].type;
            if ((!gCamera_62c.Func_518770() || m_weapons[m_currentWeaponSlot].state == 3)
                && !((CIntelView_62c*)m_intelligence)->Func_61d410()) {
                if (t == 0x22)
                    gAudioFront_93c998.Func_512f80(0x29, 0.0f, 1.0f);
                else if (t == 0x23 || t == 0x24)
                    gAudioFront_93c998.Func_512f80(0x2a, 0.0f, 1.0f);
            }
        }
        if (self->Func_5fb0a0() && m_pedState != 0x24 && !*(int*)(gPlayers_c100d0_62c[Func_57d1a0(this)] + 0xb0))
            self->Func_62adb0(pad);
    }
    self->Func_6264a0();
    if (pad) {
        char* cam = g_bfc5c8_62c + g_bfc4a1_62c * 0x238;
        if (*(short*)cam == 4 && !*(int*)(cam + 0x1c)) {
            field_748 = 0;
            cam = g_bfc5c8_62c + g_bfc4a1_62c * 0x238;
            float y = -*(float*)(cam + 0x184);
            float x = *(float*)(cam + 0x188);
            float h = (float)atan2(y, x);
            float want = LimitAngle_62c(h);
            float diff = fabsf(want - field_558);
            if (m_pedState == 0x10) {
                self->Func_5fd600();
            } else if (!(diff > 0.5235987901687622f) || !(5.759586811065674f > diff)) {
                self->Func_5fd600();
            } else {
                float h2 = want;
                if (2.6179940700531006f < diff && diff < 3.665191650390625) {
                    float a = LimitAngle_62c((float)(field_558 - 2.6179940700531006));
                    float b = LimitAngle_62c((float)(field_558 + 2.6179940700531006));
                    if (field_73c != 999999.0 && !(field_46c & 0x4000000)) {
                        float da = fabsf(a - field_73c);
                        float db = fabsf(b - field_73c);
                        h2 = da > db ? b : a;
                    } else {
                        h2 = a;
                    }
                }
                self->Func_5fae60(h2, 1, 0);
                double r = Func_41cbe0();
                self->Func_5fb980((int)(__int64)(r * 5.0));
            }
        }
    }
    if (field_534 == 7 && (field_46c & 4)) {
        self->Func_5fd600();
        self->Func_5fb980(0xfa);
    }
    {
        float mx = *(float*)((char*)this + 0x44);
        float my = *(float*)((char*)this + 0x48);
        float sp = sqrtf(mx * mx + my * my);
        pd = m_playerData;
        if (sp < 0.1) {
            unsigned t = *(unsigned*)(pd + 0x24);
            if (!t)
                *(unsigned*)(pd + 0x24) = g_c0fd74_62c + 500;
            else if (g_c0fd74_62c > t)
                *(unsigned*)(pd + 0x34) |= 1;
        } else {
            *(int*)(pd + 0x24) = 0;
            *(unsigned*)(m_playerData + 0x34) &= ~1;
        }
    }
    if (m_playerData[0x85] && IsPlayer() && !GetPad_550530(0)->Func_5510a0())
        m_playerData[0x85] = 0;
    if (m_pedState != 0xc && m_weapons[m_currentWeaponSlot].state == 1)
        *(unsigned*)(m_playerData + 0x6c) = g_c0fd74_62c;
    self->Func_62a550(pad);
    if (field_46c & 0x100)
        Func_4255a0(field_58c);
    if (!(m_flags & 0x80))
        self->Func_542480();
    if (field_46c & 0x100) {
        CPadView_62c* p0 = GetPad_550530(0);
        if (p0->field_12 && !p0->field_42)
            m_playerData[0x8d] = 0;
        else if (GetPad_550530(0)->Func_54f9d0())
            m_playerData[0x8d] = 1;
    }
    // how far under water (+0x8e, 0..100)
    if (*(unsigned*)((char*)this + 0x40) & 0x100) {
        CVector* p = m_matrix ? &m_matrix->pos : (CVector*)&m_placement;
        float x = p->x, y = p->y, z = p->z;
        float zz = (float)(z + 1.5);
        if (GetWaterLevel_62c(x, y, zz, (float*)(m_playerData + 0x90), 1, 0)) {
            float lo = *(float*)(self->Func_545010() + 0x8) + z;
            float hi = *(float*)(self->Func_545010() + 0x14) + z;
            float lvl = *(float*)(m_playerData + 0x90);
            if (hi > lvl) {
                if (lo < lvl)
                    m_playerData[0x8e] = (char)(int)((lvl - lo) / (hi - lo) * 100.0);
                else
                    m_playerData[0x8e] = 0;
            } else {
                m_playerData[0x8e] = 0x64;
            }
        } else {
            *(unsigned*)((char*)this + 0x40) &= ~0x100;
        }
    } else {
        m_playerData[0x8e] = 0;
    }
    // now and then a remark to the group, and its followers answer
    if (!(g_c0fd40_62c & 0x7f) && !Func_560da0(-1, 0)) {
        int g = *(int*)(m_playerData + 0x38);
        if (gPedGroupRaw_62c[g][4]) {
            int n = ((CMembershipView_62c*)(gPedGroupRaw_62c[g] + 8))->Func_6121a0();
            if (n > 0) {
                float a = ((CGroupView_62c*)gPedGroupRaw_62c[*(int*)(m_playerData + 0x38)])->Func_616ae0(0);
                if (a > 20.0f) {
                    float b = ((CGroupView_62c*)gPedGroupRaw_62c[*(int*)(m_playerData + 0x38)])->Func_616ae0(0);
                    if (b < 100.0 && !g_bffbe4) {
                        Func_60bd00(n == 1 ? 0x9e : 0x9d, 0, 1.0f, 0, 0, 0);
                        for (int i = 0; i < 7; i++) {
                            CPed* m = ((CMembershipView_62c*)(gPedGroupRaw_62c[*(int*)(m_playerData + 0x38)] + 8))->Func_6120c0(i);
                            if (m && Func_41cc40(0.0f, 1.0f) < 0.5f)
                                m->Func_60bd00(0x5c, RandomRange_62c(3000, 4500), 1.0f, 0, 0, 0);
                        }
                    }
                }
            }
        }
    }
    if (!(field_46c & 0x100) && self->Func_555750() <= 0.05 && !Func_440df0())
        Func_60bd00(0x152, 0, 1.0f, 0, 0, 0);
}
