// units.txt row 0x614135-0x614eb0: ped group intelligence (group + 0x30), see include/PedGroup.h.
#include "PedGroup.h"
#include "Ped.h"
#include "Task.h"
#include "events/EventClasses.h"

char* FindPlayerPed(int player); // 0x560ee0 the player's ped (-1: the current player)
char* FindPlayerWanted(int i);   // 0x560f00 (+0x1e flags)

// the task of p's pair in one of the 8-pair lists (0 when p has none)
static inline CTask* FindTask_614(CPedTaskPair* pairs, CPed* p) {
    CTask* t = 0;
    for (int i = 0; i < 8; i++)
        if (pairs[i].ped == p) {
            t = pairs[i].task;
            break;
        }
    return t;
}

// field_8 of p's pair (-1 when p has none)
static inline int FindField8_614(CPedTaskPair* pairs, CPed* p) {
    int r = -1;
    for (int i = 0; i < 8; i++)
        if (pairs[i].ped == p) {
            r = pairs[i].field_8;
            break;
        }
    return r;
}

// 0x614150
void CPedGroupIntelligence::SetTask_614150(CPed* p, bool setC, CTask* t, bool setAc, CTask* t2, int slot2) {
    if (setC)
        SetTask_612fe0(p, t, pairs_c, -1, false);
    if (setAc)
        SetTask_612fe0(p, t2, pairs_ac, slot2, false);
}

// 0x6141a0
void CPedGroupIntelligence::SetScriptCommandTask(CPed* p, CTask* t) { SetTask_612fe0(p, t, pairs_14c, -1, true); }

// 0x6141c0
void CPedGroupIntelligence::SetDefaultTask(CPed* p, CTask* t) { SetTask_612fe0(p, t, pairs_1ec, -1, false); }

// p's task: from the +0x14c pairs, else +0xc, else the default (+0x1ec) pairs
// 0x6141e0
CTask* CPedGroupIntelligence::Func_6141e0(CPed* p) {
    CTask* t = FindTask_614(pairs_14c, p);
    if (t)
        return t;
    t = FindTask_614(pairs_c, p);
    if (t)
        return t;
    return FindTask_614(pairs_1ec, p);
}

// 0x614270
CTask* CPedGroupIntelligence::Func_614270(CPed* p) { return FindTask_614(pairs_ac, p); }

// 0x6142b0
int CPedGroupIntelligence::Func_6142b0(CPed* p) {
    return FindField8_614(pairs_ac, p);
}

// 0x6142f0
CTask* CPedGroupIntelligence::GetTaskScriptCommand(CPed* p) {
    for (int i = 0; i < 8; i++)
        if (pairs_14c[i].ped == p)
            return pairs_14c[i].task;
    return 0;
}

// 0x614330
CTask* CPedGroupIntelligence::GetDefaultTask(CPed* p) {
    for (int i = 0; i < 8; i++)
        if (pairs_1ec[i].ped == p)
            return pairs_1ec[i].task;
    return 0;
}

// p's task of t's type deleted from the +0x14c pairs, else from +0xc, else from +0xac and the default
// pairs (sic: then the +0xc result, false, is returned)
// 0x614370
bool CPedGroupIntelligence::Func_614370(CPed* p, CTask* t) {
    bool r = Func_613190(p, t, pairs_14c);
    if (!r) {
        r = Func_613190(p, t, pairs_c);
        if (!r) {
            Func_613190(p, t, pairs_ac);
            Func_613190(p, t, pairs_1ec);
        }
    }
    return r;
}

// 0x614450
void CPedGroupIntelligence::FlushTasks_614450() {
    for (int i = 0; i < 8; i++) {
        if (pairs_c[i].task) {
            delete pairs_c[i].task;
            pairs_c[i].task = 0;
        }
    }
    for (int i = 0; i < 8; i++) {
        if (pairs_ac[i].task) {
            delete pairs_ac[i].task;
            pairs_ac[i].task = 0;
        }
    }
}

// the event, its response and the +0xc / +0xac tasks dropped when the player can command the
// group: its leader is the player, or the event's source is in a group the player leads
// 0x6144b0
void CPedGroupIntelligence::Func_6144b0() {
    if (!(FindPlayerWanted(-1)[0x1e] & 4))
        return;
    CPedGroup* g = group;
    if (field_4 && ((CEvent*)((CEventGroupEvent*)field_4)->field_10)->GetEventType() == 0x4d)
        return;
    if (field_4 && ((CEvent*)((CEventGroupEvent*)field_4)->field_10)->GetEventType() == 0x36)
        return;
    if ((char*)g->membership.leader != FindPlayerPed(-1)) {
        if (!field_4)
            return;
        CEntity* src = (CEntity*)((CEvent*)((CEventGroupEvent*)field_4)->field_10)->GetSourceEntity();
        if (!src || src->m_type != 3)
            return;
        CPedGroup* other = FindPedGroupOf((CPed*)src);
        if (!other)
            return;
        if ((char*)other->membership.leader != FindPlayerPed(-1))
            return;
    }
    if (!field_4)
        return;
    delete field_4;
    field_4 = 0;
    if (field_294)
        delete field_294;
    field_294 = 0;
    for (int i = 0; i < 8; i++) {
        if (pairs_c[i].task)
            delete pairs_c[i].task;
        pairs_c[i].task = 0;
    }
    for (int i = 0; i < 8; i++) {
        if (pairs_ac[i].task)
            delete pairs_ac[i].task;
        pairs_ac[i].task = 0;
    }
}

#include "PedGroupDefaultTaskAllocator.h"
// 0x6145e0
void CPedGroupIntelligence::Func_6145e0(CPed* p) {
    for (int i = 0; i < 8; i++)
        if (!p || pairs_1ec[i].ped == p) {
            if (pairs_1ec[i].task)
                delete pairs_1ec[i].task;
            pairs_1ec[i].task = 0;
        }
    defaultAllocator->AllocateDefaultTasks((intptr_t)group, (intptr_t)p);
}

// draft stand-ins for the original's thiscall callees (ecx = this): free functions until their classes are named
void __fastcall Func_654f40(void* self, int);                                             // 0x654f40 temp sequence ctor
void __fastcall Func_6550a0(void* self, int, void* task);                                 // 0x6550a0 sequence add
void __fastcall Func_65bad0(void* self, int);                                             // 0x65bad0 temp sequence dtor
void __fastcall Func_65ebe0(void* self, int);                                             // 0x65ebe0
void __fastcall Func_639a10(void* self, int);                                             // 0x639a10 temp CTaskSimple ctor
void __fastcall Func_639a20(void* self, int);                                             // 0x639a20 temp CTaskSimple dtor
void __fastcall Func_639a30(void* self, int);                                             // 0x639a30 temp CTaskComplexLeaveAnyCar ctor
void __fastcall Func_639a50(void* self, int);                                             // 0x639a50 its dtor
void* Func_639c00(unsigned size);                                                         // 0x639c00 operator new (TaskNew)
void* __fastcall Func_65eb40(void* self, int, CPed* src, int type, unsigned flag, int n); // 0x65eb40
void* __fastcall Func_657940(void* self, int, int fieldWord);                             // 0x657940
void* __fastcall Func_65fb50(void* self, int, CPed* src, int a, int b);                   // 0x65fb50
int Func_6121a0_614(void* self);                                                          // 0x6121a0 (CountFollowers, stand-in)
int Vcall_614(void* obj, int slot);                                                       // virtual call at slot*4 of obj (stand-in)
void Vcall_614_void(void* obj, int slot, int arg);                                        // virtual call, one int argument (stand-in)
bool __fastcall Func_5fb9a0(CPed* p, int /* unused edx */);                               // 0x5fb9a0
extern char DAT_00ca5118[];                                                               // 0xca5118 per-type table, 0x40-byte rows

static inline unsigned char PedFlag484_614(CPed* p) { return *((unsigned char*)p + 0x484); }

// the event e's task allocator for group g, from its source ped and the members
// 0x614640
CTaskAllocator* Func_614640(CEvent* e, CPedGroup* g, CPed* p) {
    (void)p;
    CPedGroupMembership* m = &g->membership;
    CPedGroupIntelligence* in = &g->intel;
    int evType = ((CEventEditableResponse*)e)->field_e;
    CPed* src = (CPed*)((CEventLeaderEnteredCarAsDriver*)e)->field_14;
    CPed* leader = m->leader;
    if (!leader || !src)
        return 0;

    unsigned maxN = PedFlag484_614(src);
    int fieldWord = in->field_29c;

    // members[0..6] whose 0x484 flag is 2 first, then the others
    CPed* cand[7] = {0, 0, 0, 0, 0, 0, 0};
    int n = 0;
    for (int i = 0; i < 7; i++)
        if (m->members[i] && PedFlag484_614(m->members[i]) == 2)
            cand[n++] = m->members[i];
    for (int i = 0; i < 7; i++)
        if (m->members[i] && PedFlag484_614(m->members[i]) != 2)
            cand[n++] = m->members[i];

    unsigned count = 0;
    CPed* prev = leader;
    for (int k = 0; k < 7; k++) {
        CPed* t = cand[k];
        if (!t)
            continue;
        if ((int)count < (int)maxN) {
            // the per-type table row for 0x5e9 events
            if (evType == 0x5e9 && (unsigned)fieldWord < 0x40 && *(int*)(DAT_00ca5118 + fieldWord * 0x40) != 0) {
                unsigned flag = 0;
                if (m->CountFollowers() == 1 && ((intptr_t)src->field_590) != 9 && src->field_594 != 2) {
                    CPed* pc = src->field_464;
                    flag = 1;
                    if (pc && pc != t) {
                        bool found = false;
                        for (int i = 0; i < 7; i++)
                            if (m->members[i] == pc) {
                                found = true;
                                break;
                            }
                        if (found || m->leader == pc || (pc->field_46c & 0x20000000))
                            flag = 0;
                    }
                }
                char seq[0x1c]; // the temp sequence of the original (its class not named yet)
                Func_654f40(seq, 0);
                void* a1 = Func_639c00(0x24);
                Func_6550a0(seq, 0, a1 ? Func_65eb40(a1, 0, src, (intptr_t)prev, flag, 6) : 0);
                void* a2 = Func_639c00(0x1c);
                Func_6550a0(seq, 0, a2 ? Func_657940(a2, 0, fieldWord) : 0);
                in->SetTask_612fe0(t, (CTask*)seq, in->pairs_c, -1, false);
                Func_65bad0(seq, 0);
                count++;
                prev = t;
            } else {
                unsigned flag = 0;
                if (m->CountFollowers() == 1 && ((intptr_t)src->field_590) != 9 && src->field_594 != 2) {
                    CPed* pc = src->field_464;
                    flag = 1;
                    if (pc && pc != t) {
                        bool found = false;
                        for (int i = 0; i < 7; i++)
                            if (m->members[i] == pc) {
                                found = true;
                                break;
                            }
                        if (found || m->leader == pc || (pc->field_46c & 0x20000000))
                            flag = 0;
                    }
                }
                Func_65eb40(&e, 0, src, (intptr_t)prev, flag, 6);
                Func_639a10(&e, 0);
                // the matching pair of the +0xc list: its task replaced when the response differs
                for (int i = 0; i < 8; i++) {
                    if (in->pairs_c[i].ped == t) {
                        if (in->pairs_c[i].task) {
                            CTask* old = in->pairs_c[i].task;
                            int a = Vcall_614(old, 4);
                            int b = Vcall_614(&e, 4);
                            if (a != b) {
                                in->pairs_c[i].task = (CTask*)Vcall_614(&e, 1);
                                in->pairs_c[i].field_8 = -1;
                                if (old)
                                    Vcall_614_void(old, 0, 1);
                                break;
                            }
                        }
                        if (!in->pairs_c[i].task) {
                            in->pairs_c[i].task = (CTask*)Vcall_614(&e, 1);
                            in->pairs_c[i].field_8 = -1;
                        }
                        break;
                    }
                }
                Func_639a20(&e, 0);
                if ((t->field_474 & 0x2000000) == 0) {
                    t->field_474 |= 0x2000000;
                    char seq2[0x1c];
                    Func_654f40(seq2, 0);
                    void* a3 = Func_639c00(0x60);
                    Func_6550a0(seq2, 0, a3 ? Func_65fb50(a3, 0, src, 1, 0) : 0);
                    // the +0x1ec default pair of t: its task replaced when the response differs
                    for (int i = 0; i < 8; i++) {
                        if (in->pairs_1ec[i].ped == t) {
                            if (in->pairs_1ec[i].task) {
                                int a = Vcall_614(in->pairs_1ec[i].task, 4);
                                (void)a;
                            }
                            break;
                        }
                    }
                    Func_65bad0(seq2, 0);
                }
                Func_65ebe0(&e, 0);
                count++;
                prev = t;
            }
        } else {
            // the count is full: the member's +0xc pair is cleared out of the way
            Func_639a30(&e, 0);
            Func_639a10(&e, 0);
            for (int i = 0; i < 8; i++) {
                if (in->pairs_c[i].ped == t) {
                    if (in->pairs_c[i].task) {
                        CTask* old = in->pairs_c[i].task;
                        if (Vcall_614(old, 4) != Vcall_614(&e, 4)) {
                            in->pairs_c[i].task = (CTask*)Vcall_614(&e, 1);
                            in->pairs_c[i].field_8 = -1;
                            if (old)
                                Vcall_614_void(old, 0, 1);
                            break;
                        }
                    }
                    if (!in->pairs_c[i].task) {
                        in->pairs_c[i].task = (CTask*)Vcall_614(&e, 1);
                        in->pairs_c[i].field_8 = -1;
                    }
                    break;
                }
            }
            Func_639a20(&e, 0);
            Func_639a50(&e, 0);
        }
    }

    // the leader's own response, when the group is not held by the player's command
    if (!Func_5fb9a0(leader, 0) && (leader->field_474 & 0x2000000) == 0) {
        leader->field_474 |= 0x2000000;
        char seq3[0x1c];
        Func_654f40(seq3, 0);
        void* a4 = Func_639c00(0x60);
        Func_6550a0(seq3, 0, a4 ? Func_65fb50(a4, 0, src, 0, 1) : 0);
        Func_65bad0(seq3, 0);
    }
    return 0;
}
