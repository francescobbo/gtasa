#include <new>
#include "EventHandler.h"
#include "Intel.h"
#include <stdio.h>
#include <string.h>
#include "Ped.h"
#include "Weapon.h"
#include "Vehicle.h"
#include "Pool.h"
#include "StaticObjects.h"
#include "PedGroup.h"
// ---- CPedIntelligence (placeholder layout: raw offsets) per-frame processing
struct CIntelSlot_623 {
    char data[0x294];
};
extern ObjectPool<CIntelSlot_623>* gIntelPool_623; // 0xc018d8
struct CObj_bffc28_623 {
    void Func_54d1c0(int a); // 0x54d1c0
    void Func_54d1e0(int a); // 0x54d1e0
}; // (timing bracket)
extern CObj_bffc28_623 g_bffc28; // 0xbffc28
struct CIntelSub_623 {
    void Func_621bd0();                             // 0x621bd0 (on the intelligence)
    bool Func_61f030(CPed* ped, void* events);      // 0x61f030 (on +0x264)
    void Func_620a50(CPed* ped, void* events);      // 0x620a50 (on +0x260)
    void Func_61c0a0(CPed* ped);                    // 0x61c0a0 (vehicle scanner +0xd4)
    void Func_61bc40(int a, CPed* ped);             // 0x61bc40 (ped scanner +0x124)
    void Func_4cdf00();                             // 0x4cdf00 (event handler +0x34)
    void Func_61fc70(CPed* ped, void* list, int n); // 0x61fc70 (+0x18c +0x4)
    void Func_622b40(CPed* ped, int a);             // 0x622b40 (a stateless object)
    void Func_622e30(CPed* ped);                    // 0x622e30 (+0x18c +0x10)
    void Func_622610(CPed* ped);                    // 0x622610 (+0x18c +0x1c)
    void Func_620380(CPed* ped);                    // 0x620380 (+0x18c +0xc8)
    void Func_61cbc0(CPed* ped);                    // 0x61cbc0 (intelligence +0x174)
    void Func_620120(CPed* ped, void* list, int n); // 0x620120 (+0x18c +0xbc)
    float Func_621a80(CPed* other, int a);          // 0x621a80 (on the intelligence)
    void ManageTasks();                             // 0x6ade70 (task manager +0x4)
    void Func_61e4c0();                             // 0x61e4c0 (on the intelligence)
};
struct CIntel18c_623 {
    void Func_624510(CPed* ped);
}; // CPedIntelligence +0x18c
struct CIntelTimer_623 {
    void Func_624470(CPed* ped, void* list, int n);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x4];
    int field_4; // +0x4
}; // 0x624470 (+0x18c +0xac)
class CTask;
#include "Task.h"
#include "Event.h"
struct CIntelSub2_623;
struct CEventGroup_623b {
    void Add(void* ev, int b);  // 0x4b2b30
    bool Func_4b2d00(void* ev); // 0x4b2d00
    bool Func_4b2db0(void* ev); // 0x4b2db0
};
struct CTaskMgrRaw_623 {
    CTask* Func_6adb90();            // 0x6adb90
    char* Func_6ad990(int a, int b); // 0x6ad990
    int Func_6ad8d0();               // 0x6ad8d0 the first non-null primary task
    bool Func_6ad9e0(int task);      // 0x6ad9e0
};
struct CGroupIntelRaw_623 {
    int Func_6142f0(CPed* ped); // 0x6142f0
};
struct CStaticRaw_623 {
    __declspec(noinline) void Func_624cd0();
    void Func_624d10(CEntity* ped, int a1, int a2);
    void Func_624d60(CEntity* ped, int command, CTask* task);
    void Func_624dc0(CEntity* ped, int command, CTask* task);
    void Func_624e20(CEntity* ped, int command, CTask* task);
}; // 0x624cd0, 0x624d10 (on a g_c98580 record)
int Func_657d00(CPed* ped);                                             // 0x657d00
extern char gVtblCEventOnFire_8b79c4[];                                 // 0x8b79c4
extern char gVtblCEventEscalator_8b7a0c[];                              // 0x8b7a0c
extern unsigned short gModelId_93fefc;                                  // 0x93fefc (model ids compared with what the ped stands on)
extern unsigned short gModelId_93ff00;                                  // 0x93ff00
extern unsigned gTimeMs;                                                // 0xc0fd74 game time (ms)
extern unsigned g_c97e80_623;                                           // 0xc97e80
char* FindPlayerPed(int player);                                        // 0x560ee0
bool Func_60dae0(CPed* ped);                                            // 0x60dae0
void GenerateDamageEvent(CPed* ped, int a, int b, int c, int d, int e); // 0x76d6f0
extern int g_94571c_623;                                                // 0x94571c scan interval (ms)
struct CIntelScan_623 {
    bool Func_61ff50(CPed* ped);                                                       // 0x61ff50
    void Func_6240a0(CPed* ped, int type, void* list, int n, int* found, int* idx);    // 0x6240a0
    int Func_623b80(CPed* ped, int type, int prev, CPed* other, int* found, int* idx); // 0x623b80
    bool Func_623150(CPed* ped, int type, CPed* other);                                // 0x623150
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x4];
    int field_4; // +0x4
};
extern int g_945720_623;                              // 0x945720
extern int g_945724_623;                              // 0x945724
extern float g_c97e7c_623;                            // 0xc97e7c
bool IsPlayerInSpecialArea();                         // 0x4449a0
bool Func_620010(CPed* ped, CPed* other);             // 0x620010
bool Func_60da60(CEntity* e, CPed* ped, char facing); // 0x60da60
__declspec(noinline) int GetPedTypeBit(int a0);       // 0x6251d0
struct CPedSlots_623 {
    void Update(CPed* ped); // 0x639840
};
CPedSlots_623* GetPedSlots();        // 0x639950
extern CStatic_624cb0 g_c98580[128]; // 0xc98580
void FindObjectsInRange(CVector* pos, float radius, bool flat, short* count, short max, CEntity** out,
                        bool buildings, bool vehicles, bool peds, bool objects, bool dummies); // 0x581ea0
// units.txt row 0x623985-0x625a00: trivial functions (generated by build/lowhang/).
// Placeholder names (Func_<addr>, CUnk_<row>, field_<off>, g_<addr>) wherever no evidence names them.
class CIntelPool_623;
extern CIntelPool_623* g_c018d8; // 0xc018d8
extern int g_c98f80;             // 0xc98f80

class CUnk_623985 { // placeholder: class unknown (row 0x623985)
public:
    void Func_624e80(int a0);
    void Func_6259e0(int a0);
    void Func_6259f0(float a0);
    void Func_624ea0(int a0);
    __declspec(noinline) int Func_625320(int a0);
    void Func_625310(int a0, int a1);
    int Func_625350(int a0);
    void Func_625330(int a0, int a1);
    int field_0[1]; // +0x0
    int field_4;    // +0x4
    int field_8;    // +0x8
    char pad_c[0x4];
    int field_10; // +0x10
    char pad_14[0x54c];
    float field_560; // +0x560
    char pad_564[0x34];
    int field_598; // +0x598
};

class CIntelPool_623 { // the ped intelligence pool object at 0xc018d8 (its New; not an intelligence)
public:
    char* Func_622420(); // 0x622420 (intelligence pool New, 0x294 per slot)
};

// 0x623990
void CIntel::Func_623990() {
    char* intel = (char*)this;
    g_bffc28.Func_54d1c0(0);
    ((CIntelSub_623*)intel)->Func_621bd0();
    if (!((CIntelSub_623*)(intel + 0x264))->Func_61f030(*(CPed**)intel, intel + 0x68))
        ((CIntelSub_623*)(intel + 0x260))->Func_620a50(*(CPed**)intel, intel + 0x68);
    char* ped = *(char**)intel;
    if (0.0f < *(float*)(ped + 0xd8)) {
        char* e = *(char**)(ped + 0xdc);
        if (e && (e[0x36] & 7) != 3) {
            char* m = *(char**)(ped + 0x14);
            float d = *(float*)(ped + 0xe4) * *(float*)(m + 0x14) + *(float*)(ped + 0xe0) * *(float*)(m + 0x10) + *(float*)(ped + 0xe8) * *(float*)(m + 0x18);
            if (d < -0.5f)
                *(unsigned*)(ped + 0x478) |= 0x4000;
        }
    }
    ped = *(char**)intel;
    if (*(unsigned*)(ped + 0x46c) & 0x100) {
        char* v = *(char**)(ped + 0x58c);
        if (v && *(int*)(v + 0x590) == 9) {
            v[0x7b4] = 0;
            (*(char**)(*(char**)intel + 0x58c))[0x7b5] = 0;
        }
    }
    *(unsigned*)(*(char**)intel + 0x478) &= ~0x10000u;
    g_bffc28.Func_54d1e0(0);
}

// 0x623b00
void PedIntelligenceDelete(void* p) { gIntelPool_623->Delete((CIntelSlot_623*)p); }

// 0x623a90
char* IntelPoolNew(unsigned size) { return g_c018d8->Func_622420(); } // cdecl(size), the size is ignored

// 0x623aa0
// pool: [0] slot base, [1] flag bytes, [3] scan counter. Marks the slot of handle (handle >> 8)
// in use with the low 7 bits of handle, then counts the flag bytes until the first one with bit 7
// set. Returns the slot address.
int Func_623aa0(int unused, int handle) {
    int* pool = (int*)gIntelPool_623;
    int slot = handle >> 8;
    int base = slot * 0x294 + pool[0];
    unsigned char* flags = (unsigned char*)pool[1];
    flags[slot] &= 0x7f;
    unsigned char* pb = (unsigned char*)pool[1] + slot;
    unsigned char c = *pb ^ (unsigned char)handle;
    c &= 0x7f;
    *pb ^= c;
    int n = 0;
    pool[3] = 0;
    while ((((unsigned char*)pool[1])[n] & 0x80) == 0) {
        n++;
        pool[3] = n;
    }
    return base;
}

// ---- decision files (data\\decision\\allowed\\*.ped / *.grp)
#include <string.h>
#include <stdio.h>
#include "BaseModelInfo.h"
struct CDecision_5dcab0 { // 0x3c bytes: 6 responses
    CDecision_5dcab0();
    void Reset();
    void FromArrays(const int* tasks, const float* probs, const int* flags, const float* unused);
    void Set(const CDecision_5dcab0* src);
    int types[6];              // +0x0
    unsigned char probs[6][4]; // +0x18
    unsigned char flags[6][2]; // +0x30
};
struct CDecisionMaker_46a130 {
    CDecisionMaker_46a130();
    ~CDecisionMaker_46a130();
    CDecision_5dcab0 decisions[41];
};
void* operator_new_8535ae(unsigned size); // 0x8535ae
struct CDecisionMakers_5dcab0 {
    static void* operator new(size_t size) { return operator_new_8535ae(size); }
    CDecisionMakers_5dcab0();
    void LoadEventMap(int* map, const char* name);                        // 0x5d8ea0
    void Func_61cb60();                                                   // 0x61cb60
    void Remove(int i);                                                   // 0x6208d0
    int Add(const CDecision_5dcab0* src, unsigned char type, bool group); // 0x6235b0
    bool HasResponse(class CPed* ped, int* events, int n);                // 0x6207d0
    int field_0;                                                          // +0x0: count
    CDecisionMaker_46a130 makers[20];                                     // +0x4
    int eventMap[96];                                                     // +0xc034: event -> decision index (PedEvent.txt)
    CDecisionMaker_46a130 defaults[5];                                    // +0xc1b4
};
extern CDecisionMakers_5dcab0* gDecisionMakers;     // 0xc97e78
extern unsigned char g_c97e28[20];                  // 0xc97e28: type of each maker
extern unsigned char g_c97e64[20];                  // 0xc97e64: slot used
FILE* FileOpen(const char* name, const char* mode); // 0x5488a0
int FileClose(FILE* f);                             // 0x548970
void SetWorkDir(const char* dir);                   // 0x548760
bool FileReadLine(FILE* f, char* buf, int size);    // 0x548950

static CDecisionMakers_5dcab0* GetDecisionMakers_623cd0() {
    if (!gDecisionMakers)
        gDecisionMakers = new CDecisionMakers_5dcab0;
    return gDecisionMakers;
}

// the first relation type (4..0, before prev) under which the ped reacts to other; raises it
// through 0x623150 and restarts the timer at +0x0
// 0x623b40
void Func_623b40(void* p) { gIntelPool_623->Delete((CIntelSlot_623*)p); }

// 0x623b80
int CIntelScan_623::Func_623b80(CPed* ped, int type, int prev, CPed* other, int* found, int* idx) {
    char* t = (char*)this;
    float f = ((CIntelSub_623*)ped->m_intelligence)->Func_621a80(other, 0);
    for (int i = 4; i >= 0; i--) {
        if (i == prev)
            return -1;
        if (type == -1) {
            if (i == 2 && other->m_pedType == 6)
                goto check;
        } else if (type != i) {
            continue;
        }
        if (!(((CUnk_623985*)((char*)ped + 0x4e0))->Func_625320(i) & GetPedTypeBit(other->m_pedType))) {
            if (!IsPlayerInSpecialArea() || !Func_620010(ped, other))
                continue;
        }
    check:
        if (f > 0.0f || (i == 4 && f != 0.0f)) {
            *found = (intptr_t)other;
            *idx = i;
            if (type != -1)
                return type;
            if (*found) {
                bool r = ((CIntelScan_623*)this)->Func_623150(ped, i, (CPed*)*found);
                int interval = *idx == 4 && 0.0f > f ? g_945724_623 : g_945720_623;
                t[8] = 1;
                this->field_4 = interval;
                *(unsigned*)t = gTimeMs;
                if (r)
                    return *idx;
            }
        }
    }
    return -1;
}

// 0x623cd0
bool LoadDecisionFile_623cd0(const char* name, CDecision_5dcab0* out) {
    char line[0x200];
    SetWorkDir("data\\decision\\allowed\\");
    FILE* f = FileOpen(name, "r");
    SetWorkDir("");
    if ((intptr_t)f <= 0)
        return false;
    FileReadLine(f, line, 0x200);
    while (FileReadLine(f, line, 0x200)) {
        int event, dummy;
        int tasks[6];
        float probs[6][4];
        int flags[6][2];
        float extra[6][6];
        sscanf(line,
               "%d, %d, %d, %f, %f, %f, %f, %d, %d, %f, %f, %f, %f, %f, %f, %d, %f, %f, %f, %f, %d, %d, %f, %f, %f, %f, %f, %f, "
               "%d, %f, %f, %f, %f, %d, %d, %f, %f, %f, %f, %f, %f, %d, %f, %f, %f, %f, %d, %d, %f, %f, %f, %f, %f, %f, "
               "%d, %f, %f, %f, %f, %d, %d, %f, %f, %f, %f, %f, %f, %d, %f, %f, %f, %f, %d, %d, %f, %f, %f, %f, %f, %f",
               &event, &dummy,
#define DGRP(g) &tasks[g], &probs[g][2], &probs[g][3], &probs[g][1], &probs[g][0], &flags[g][1], &flags[g][0], \
                &extra[g][0], &extra[g][1], &extra[g][2], &extra[g][3], &extra[g][4], &extra[g][5]
               DGRP(0), DGRP(1), DGRP(2), DGRP(3), DGRP(4), DGRP(5));
#undef DGRP
        CDecision_5dcab0 d;
        d.FromArrays(tasks, probs[0], flags[0], extra[0]);
        out[GetDecisionMakers_623cd0()->eventMap[event]].Set(&d);
    }
    FileClose(f);
    return true;
}

// 0x624030
void RemoveDecisionMaker(int i) { GetDecisionMakers_623cd0()->Remove(i); }

// collects the peds of list (alive, ahead of the ped or either in a vehicle) the ped relates to
// (by type, or any when -1), then raises the first one in sight through 0x623b80
// 0x6240a0
void CIntelScan_623::Func_6240a0(CPed* ped, int type, void* list, int n, int* found, int* idx) {
    CPed* hits[16];
    int count = 0;
    *found = 0;
    for (int k = 0; k < n;) {
        CPed* other = ((CPed**)list)[k];
        k++;
        if (!other || !((CPed*)other)->IsAlive())
            continue;
        CVector* op = other->m_matrix ? &other->m_matrix->pos : (CVector*)&other->m_placement;
        CVector* pp = ped->GetPosition();
        float dx = op->x - pp->x;
        float dy = op->y - pp->y;
        float dz = op->z - pp->z;
        CVector d;
        d.x = dx;
        d.y = dy;
        d.z = dz;
        d.Normalise();
        CMatrix* m = ped->m_matrix;
        float dot = m->up.y * d.y + m->up.x * d.x + m->up.z * d.z;
        if (!(g_c97e7c_623 < dot) && !(ped->field_46c & 0x100) && !(other->field_46c & 0x100))
            continue;
        bool ok = false;
        if (type == -1 && other->m_pedType == 6)
            ok = true;
        for (int i = 4; !ok; i--) {
            if (i < 0) {
                if (!IsPlayerInSpecialArea() || !Func_620010(ped, other))
                    goto next;
                break;
            }
            if ((type == -1 || type == i) && (((CUnk_623985*)((char*)ped + 0x4e0))->Func_625320(i) & GetPedTypeBit(other->m_pedType)))
                ok = true;
        }
        if (other->m_pedType != 6) {
            int kinds[4];
            kinds[0] = 0x24;
            kinds[1] = 0x25;
            kinds[2] = 0x27;
            kinds[3] = 0x28;
            if (!IsPlayerInSpecialArea() || !Func_620010(ped, other)) {
                if (!GetDecisionMakers_623cd0()->HasResponse(ped, kinds, 5))
                    continue;
            }
        }
        hits[count++] = other;
    next:;
    }
    int last = -1;
    for (int k = 0; k < count; k++) {
        if (last == 4)
            continue;
        CPed* other = hits[k];
        bool facing = !(ped->field_46c & 0x100) && !(other->field_46c & 0x100);
        if (Func_60da60(ped, other, facing))
            last = Func_623b80(ped, type, last, other, found, idx);
    }
}

// 0x624350
// Removes decision makers 10..19 (the default slots), creating the table on first use.
void Func_624350() {
    int i = 10, n = 10;
    do {
        if (!gDecisionMakers)
            gDecisionMakers = new CDecisionMakers_5dcab0;
        gDecisionMakers->Remove(i);
        i++;
        n--;
    } while (n != 0);
}

// 0x6243d0
int Func_6243d0(const char* name, unsigned char type, bool group) {
    CDecisionMaker_46a130 tmp;
    LoadDecisionFile_623cd0(name, tmp.decisions);
    return GetDecisionMakers_623cd0()->Add(tmp.decisions, type, group);
}

// a scanner with a timer {start, interval, set, reset} at +0x0: every interval (0x94571c) scans
// the list (0x61ff50 decides, 0x6240a0 scans)
// 0x624470
void CIntelTimer_623::Func_624470(CPed* ped, void* list, int n) {
    char* t = (char*)this;
    bool on = true;
    if (!t[8]) {
        *(unsigned*)t = gTimeMs;
        this->field_4 = g_94571c_623;
        t[8] = on;
        if (!on)
            return;
    }
    if (t[9]) {
        *(unsigned*)t = gTimeMs;
        t[9] = 0;
    }
    if ((*(unsigned int*)&this->field_4) + *(unsigned*)t <= gTimeMs) {
        *(unsigned*)t = gTimeMs;
        this->field_4 = g_94571c_623;
        t[8] = on;
        if (((CIntelScan_623*)this)->Func_61ff50(ped)) {
            int found = 0;
            int idx = -1;
            ((CIntelScan_623*)this)->Func_6240a0(ped, -1, list, n, &found, &idx);
        }
    }
}

// the intelligence's +0x18c scanner set: runs the sub-scanners and raises the events found
// 0x624510
void CIntel18c_623::Func_624510(CPed* pped) {
    char* self = (char*)this;
    if (gTimeMs <= *(unsigned*)self)
        return;
    char* ped = (char*)pped;
    char* intel = (*(char**)&pped->m_intelligence);
    ((CIntelSub_623*)(self + 4))->Func_61fc70(pped, intel + 0xe0, 16);
    char stateless;
    ((CIntelSub_623*)&stateless)->Func_622b40(pped, *(int*)(intel + 0x170));
    ((CIntelSub_623*)(self + 0x10))->Func_622e30(pped);
    char* list130 = intel + 0x130;
    ((CIntelTimer_623*)(self + 0xac))->Func_624470(pped, list130, 16);
    ((CIntelSub_623*)(self + 0x1c))->Func_622610(pped);
    ((CIntelSub_623*)(self + 0xc8))->Func_620380(pped);
    ((CIntelSub_623*)(intel + 0x174))->Func_61cbc0(pped);
    unsigned* f46c = (unsigned*)(ped + 0x46c);
    if (!(*f46c & 1) && ((*f46c & 0x200) || Func_60dae0(pped))) {
        char ev[0x14];
        ((CEvent*)ev)->Ctor_4b85a0();
        ((CEventGroup_623b*)(intel + 0x68))->Add(ev, 0);
        ((CEvent*)ev)->Dtor_4b85f0();
    } else if (*f46c & 0x200) {
        CEvent* cur = ((CEventHandler*)(intel + 0x38))->Func_4c1cf0();
        if (!cur || ((CEventHandler*)(intel + 0x38))->Func_4c1cf0()->GetEventType() != 0x21)
            *f46c &= ~0x200u;
    }
    if (pped->field_730) {
        char ev[0x10];
        ((CEvent*)ev)->CEventCtor_4b3720();
        *(void**)ev = gVtblCEventOnFire_8b79c4;
        CTask* t;
        if (((CPed*)ped)->IsPlayer() || !(t = ((CTaskMgrRaw_623*)(intel + 4))->Func_6adb90()) || t->MakeAbortable(pped, 1, ev))
            ((CEventGroup_623b*)(intel + 0x68))->Add(ev, 0);
        else
            GenerateDamageEvent(pped, *(int*)((((char*)pped->field_730)) + 0x14), 0x25, 5, 3, 0);
        *(void**)ev = gVtblCEventOnFire_8b79c4;
        ((CEvent*)ev)->CEventDtor_4b3770();
    }
    ((CIntelSub_623*)(self + 0xbc))->Func_620120(pped, list130, 16);
    CTaskMgrRaw_623* tm = (CTaskMgrRaw_623*)((*(char**)&pped->m_intelligence) + 4);
    char* t;
    if ((t = tm->Func_6ad990(4, 1000)) || (t = tm->Func_6ad990(3, 1000)) || (t = tm->Func_6ad990(1, 1000)) || (t = tm->Func_6ad990(2, 1000))) {
        char* other = *(char**)(t + 0x10);
        if (other) {
            char* oe = *(char**)(other + 0x584);
            char* me = (((char*)pped->field_584));
            if (oe && me && oe[0x2f] != me[0x2f]) {
                char ev[0x18];
                ((CEvent*)ev)->Ctor_4b9b80(other);
                ((CEventGroup_623b*)((*(char**)&pped->m_intelligence) + 0x68))->Add(ev, 0);
                ((CEvent*)ev)->Dtor_4b9c00();
            }
        }
    }
    CEntity* standing = (CEntity*)((((char*)pped->field_584)));
    if (((char*)standing)) {
        int mi = standing->m_modelIndex;
        if (gModelId_93fefc == mi || gModelId_93ff00 == mi) {
            char ev[0x10];
            ((CEvent*)ev)->CEventCtor_4b3720();
            *(void**)ev = gVtblCEventEscalator_8b7a0c;
            ((CEventGroup_623b*)((*(char**)&pped->m_intelligence) + 0x68))->Add(ev, 0);
            ((CEvent*)ev)->CEventDtor_4b3770();
        }
    }
    if ((*f46c & 0x100) && (((char*)pped->field_58c)) && pped->field_58c->m_nVehicleType == 5 && !((CPed*)ped)->IsPlayer()) {
        char* veh = (((char*)pped->field_58c));
        if (*(char**)(FindPlayerPed(-1) + 0x584) == veh) {
            char ev[0x14];
            ((CEvent*)ev)->Ctor_4b6320(FindPlayerPed(-1), veh, 10);
            *(short*)(ev + 0xe) = 0x2c2;
            ((CEventGroup_623b*)((*(char**)&pped->m_intelligence) + 0x68))->Add(ev, 0);
            ((CEvent*)ev)->Dtor_4b63f0();
        }
    }
    if (0.0f >= pped->field_540 && ((CPed*)ped)->IsAlive() && gTimeMs > g_c97e80_623) {
        char ev[0x44];
        ((CEvent*)ev)->Ctor_4b5070(0, 0, 0x37, 3, 0, 0, 0);
        if (!((CEventGroup_623b*)((*(char**)&pped->m_intelligence) + 0x68))->Func_4b2d00(ev)) {
            GenerateDamageEvent(pped, 0, 0x36, 10, 3, 0);
            g_c97e80_623 = gTimeMs + 2000;
        }
        ((CEvent*)ev)->Dtor_4b5190();
    }
}

// 0x624900
void CIntel::Func_624900() {
    char* intel = (char*)this;
    g_bffc28.Func_54d1c0(0);
    ((CIntelSub_623*)(intel + 0xd4))->Func_61c0a0(*(CPed**)intel);
    CPed* ped = *(CPed**)intel;
    if (((CPed*)ped)->IsAlive())
        ((CIntelSub_623*)(intel + 0x124))->Func_61bc40(1, ped);
    ((CIntel18c_623*)(intel + 0x18c))->Func_624510(*(CPed**)intel);
    ((CIntelSub_623*)(intel + 0x34))->Func_4cdf00();
    ((CIntelSub_623*)(intel + 4))->ManageTasks();
    GetPedSlots()->Update(*(CPed**)intel);
    ((CIntelSub_623*)intel)->Func_61e4c0();
    g_bffc28.Func_54d1e0(0);
}

// whether no entity of the kinds asked for lies within radius of pos
// 0x624980
bool Func_624980(CVector* pos, float radius, int max, CEntity** out, bool vehicles, bool peds, bool objects) {
    if (radius == -1.0)
        radius = 0.75f;
    if (max == -1)
        max = 2;
    short n;
    FindObjectsInRange(pos, radius, true, &n, (short)max, out, false, vehicles, peds, objects, false);
    return n == 0;
}

// puts pos 1 above the higher of the ground (buildings, vehicles, dummies) under it and under a
// point 0.1 to the side, when one is above -99
bool ProcessVerticalLine(CVector* pos, float zStop, void* colPoint, CEntity** hit, bool b0, bool b1, bool b2,
                         bool b3, bool b4, bool b5, int* b6);                                                           // 0x5807f0
extern float g_8a36b8;                                                                                                  // 0x8a36b8 -100
extern float g_8aef50_624;                                                                                              // 0x8aef50 -99
extern float g_8a1f3c;                                                                                                  // 0x8a1f3c 0.25 (repeated for the order below)
CEntity* Func_5831a0(CVector pos, float radius, CEntity* ignore, bool a3, bool a4, bool a5, bool a6, bool a7, bool a8); // 0x5831a0 (repeated for the order below)
// 0x624a00
void Func_624a00(CVector* pos) { Func_5831a0(*pos, g_8a1f3c, nullptr, false, true, false, false, false, false); }

// 0x624a40
bool Func_624a40(CVector* pos) {
    float z1 = -1e+02f;
    float z2 = -1e+02f;
    char cp[0x2c];
    CEntity* hit;
    CVector start;
    start.x = pos->x + 0.0f;
    start.y = pos->y + 0.0f;
    start.z = (float)(pos->z + 0.5);
    if (ProcessVerticalLine(&start, (float)(pos->z - 100.0), cp, &hit, true, true, false, false, true, false, 0))
        z1 = *(float*)(cp + 8);
    start.x = (float)(start.x + 0.1);
    start.y = (float)(0.1 + start.y);
    if (ProcessVerticalLine(&start, (float)(pos->z - 100.0), cp, &hit, true, true, false, false, true, false, 0))
        z2 = *(float*)(cp + 8);
    float z = z2 < z1 ? z1 : z2;
    if (!(z > -99.0f))
        return false;
    pos->z = (float)(z + 1.0);
    return true;
}

CEntity* Func_5831a0(CVector pos, float radius, CEntity* ignore, bool a3, bool a4, bool a5, bool a6, bool a7, bool a8); // 0x5831a0 first entity in a sphere
int ProcessColModels_417140(CMatrix* m1, void* col1, CMatrix* m2, void* col2, void* cps, void* a, void* b, bool c);     // 0x417140
extern CBaseModelInfo* gModelInfos[];                                                                                   // 0xb12818
extern char g_c97ff0_624[];                                                                                             // 0xc97ff0 col points
extern float g_8a1f3c;                                                                                                  // 0x8a1f3c 0.25
// the vehicle within 0.25 of the ped whose collision touches it (a vehicle of kind 0 only with flag
// +0x429 & 4; without that flag it is returned untested), or 0
// 0x624b60
CEntity* Func_624b60(CPed* ped) {
    CVector* p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
    CEntity* e = Func_5831a0(*p, g_8a1f3c, 0, false, true, false, false, false, false);
    if (!e)
        return 0;
    CVehicle* veh = (CVehicle*)e; // Func_5831a0 finds vehicles here (comment above)
    if (veh->m_nVehicleSubType == 0 && !(*((unsigned char*)e + 0x429) & 4))
        return e;
    return ProcessColModels_417140(ped->m_matrix, (*(void**)&gModelInfos[ped->m_modelIndex]->m_pColModel), e->m_matrix,
                                   (*(void**)&gModelInfos[e->m_modelIndex]->m_pColModel), g_c97ff0_624, 0, 0, false)
               ? e
               : 0;
}

// the record emptied (state 3, id -1, its ped's reference dropped)
// 0x624cd0
void CStaticRaw_623::Func_624cd0() {
    CStatic_624cb0* r = (CStatic_624cb0*)this;
    if (r->field_c)
        ((CEntity*)r->field_c)->CleanUpOldReference((void**)&r->field_c);
    r->field_c = 0;
    r->field_4 = 0;
    r->field_8 = 0;
    r->field_10 = 3;
    r->field_0 = -1;
}

// the record for ped (referenced) with id a1 and +0x4 a2, state 0
// 0x624d10
void CStaticRaw_623::Func_624d10(CEntity* ped, int a1, int a2) {
    CStatic_624cb0* r = (CStatic_624cb0*)this;
    // 0x624cd0 inlined
    if (r->field_c)
        ((CEntity*)r->field_c)->CleanUpOldReference((void**)&r->field_c);
    r->field_c = 0;
    r->field_4 = 0;
    r->field_8 = 0;
    r->field_10 = 3;
    r->field_0 = -1;
    r->field_c = (intptr_t)ped;
    ped->RegisterReference((void**)&r->field_c);
    r->field_8 = 0;
    r->field_10 = 0;
    r->field_0 = a1;
    r->field_4 = a2;
}

// the record for ped (referenced) with the script command and a task (state 1)
// 0x624d60
void CStaticRaw_623::Func_624d60(CEntity* ped, int command, CTask* task) {
    CStatic_624cb0* r = (CStatic_624cb0*)this;
    // 0x624cd0 inlined
    if (r->field_c)
        ((CEntity*)r->field_c)->CleanUpOldReference((void**)&r->field_c);
    r->field_4 = 0;
    r->field_8 = 0;
    r->field_10 = 3;
    r->field_0 = -1;
    r->field_c = (intptr_t)ped;
    ped->RegisterReference((void**)&r->field_c);
    r->field_0 = command;
    r->field_4 = 0;
    r->field_8 = (intptr_t)task;
    r->field_10 = 1;
}

// the record for ped (referenced) with the script command and a brain task (state 5)
// 0x624dc0
void CStaticRaw_623::Func_624dc0(CEntity* ped, int command, CTask* task) {
    CStatic_624cb0* r = (CStatic_624cb0*)this;
    // 0x624cd0 inlined
    if (r->field_c)
        ((CEntity*)r->field_c)->CleanUpOldReference((void**)&r->field_c);
    r->field_4 = 0;
    r->field_8 = 0;
    r->field_10 = 3;
    r->field_0 = -1;
    r->field_c = (intptr_t)ped;
    ped->RegisterReference((void**)&r->field_c);
    r->field_0 = command;
    r->field_4 = 0;
    r->field_8 = (intptr_t)task;
    r->field_10 = 5;
}

// the record for ped (referenced) with the script command and a group task (state 4)
// 0x624e20
void CStaticRaw_623::Func_624e20(CEntity* ped, int command, CTask* task) {
    CStatic_624cb0* r = (CStatic_624cb0*)this;
    // 0x624cd0 inlined
    if (r->field_c)
        ((CEntity*)r->field_c)->CleanUpOldReference((void**)&r->field_c);
    r->field_4 = 0;
    r->field_8 = 0;
    r->field_10 = 3;
    r->field_0 = -1;
    r->field_c = (intptr_t)ped;
    ped->RegisterReference((void**)&r->field_c);
    r->field_0 = command;
    r->field_4 = 0;
    r->field_8 = (intptr_t)task;
    r->field_10 = 4;
}

// 0x624e80
void CUnk_623985::Func_624e80(int a0) {
    field_4 = a0;
    field_10 = 0;
}

// 0x624ea0
void CUnk_623985::Func_624ea0(int a0) {
    field_4 = 0;
    field_8 = a0;
    field_10 = 1;
}

extern const char* gPedTypeNames_945a60[32]; // 0x945a60: "PLAYER1" ... "MISSION8"
// the first record of g_c98580 with +0x4, +0x8 and +0xc clear (-1 if none)
// 0x624ec0
int GetScriptedTaskSlot() {
    for (int i = 0; i < 128; i++)
        if (!g_c98580[i].field_4 && !g_c98580[i].field_8 && !g_c98580[i].field_c)
            return i;
    return -1;
}

// the record of g_c98580 whose +0x4 is p (0 if none)
// 0x624ef0
CStatic_624cb0* Func_624ef0(int p) {
    for (int i = 0; i < 128; i++)
        if (g_c98580[i].field_4 == p)
            return &g_c98580[i];
    return 0;
}

// the first record of g_c98580 whose +0x8 is a0 (0 if none)
// 0x624f20
CStatic_624cb0* Func_624f20(int a0) {
    for (int i = 0; i < 128; i++)
        if (g_c98580[i].field_8 == a0)
            return &g_c98580[i];
    return 0;
}

// per frame: the records of g_c98580 follow their ped's event / task (+0x10 state: 0 event pending,
// 1 active task, 2 primary task, 6 secondary, 3 cleared; 4/5 group / other owners)
// 0x624f50
void Func_624f50() {
    for (int i = 0; i < 128; i++) {
        CStatic_624cb0* r = &g_c98580[i];
        if (!r->field_4 && !r->field_8 && !r->field_c)
            continue;
        CPed* ped = (CPed*)((char*)r->field_c);
        if (((char*)ped)) {
            if (r->field_4) {
                r->field_10 = 0;
                if (((CEventGroup_623b*)((*(char**)&ped->m_intelligence) + 0x68))->Func_4b2db0((void*)r->field_4))
                    continue;
                if (r->field_c)
                    ((CEntity*)r->field_c)->CleanUpOldReference((void**)&r->field_c);
            } else {
                if (!r->field_8)
                    continue;
                if (r->field_10 == 5) {
                    if (Func_657d00((CPed*)((char*)ped)) == r->field_8)
                        continue;
                } else if (r->field_10 == 4) {
                    CPedGroup* g = FindPedGroupOf((CPed*)((char*)ped));
                    if (g && ((CGroupIntelRaw_623*)&g->intel)->Func_6142f0((CPed*)r->field_c) == r->field_8)
                        continue;
                } else {
                    char* intel = (*(char**)&ped->m_intelligence);
                    if (((CTaskMgrRaw_623*)(intel + 4))->Func_6ad8d0() == r->field_8) {
                        r->field_10 = 1;
                        continue;
                    }
                    int t = *(int*)(intel + 4);
                    if (!t && !(t = *(int*)(intel + 8)))
                        t = *(int*)(intel + 0xc);
                    if (t == r->field_8 || *(int*)(intel + 0x10) == r->field_8 || *(int*)(intel + 0x14) == r->field_8) {
                        r->field_10 = 2;
                        continue;
                    }
                    if (((CTaskMgrRaw_623*)(intel + 4))->Func_6ad9e0(r->field_8)) {
                        r->field_10 = 6;
                        continue;
                    }
                }
                ((CStaticRaw_623*)r)->Func_624cd0();
                continue;
            }
        }
        r->field_c = 0;
        r->field_4 = 0;
        r->field_8 = 0;
        r->field_10 = 3;
        r->field_0 = -1;
    }
}

// whether the ped is one of the 128 entries (0x14 bytes, ped first) at 0xc9858c
extern char g_c9858c_625[128][0x14]; // 0xc9858c
// the state (+0x10) of ped's record with id a1 (-1: any id), -1 if none
// 0x625070
int Func_625070(int ped, int a1) {
    for (int i = 0; i < 128; i++)
        if ((a1 == -1 || g_c98580[i].field_0 == a1) && g_c98580[i].field_c == ped)
            return g_c98580[i].field_10;
    return -1;
}

// 0x6250b0
int Func_6250b0(CPed* ped) {
    for (char (*e)[0x14] = g_c9858c_625; e < g_c9858c_625 + 128; e++)
        if (*(CPed**)*e == ped)
            return true;
    return false;
}

// ped type from its name (0x20 if unknown)
// 0x6250f0
int FindPedType_6250f0(const char* name) {
    for (int i = 0; i < 0x20; i++)
        if (!strcmp(name, gPedTypeNames_945a60[i]))
            return i;
    if (!strcmp(name, "PLAYER_NETWORK"))
        return 2;
    if (!strcmp(name, "PLAYER_UNUSED"))
        return 3;
    return 0x20;
}

// 0x6251d0
int GetPedTypeBit(int a0) {
    if (a0 < 32) {
        return 1 << a0;
    }
    return 0;
}

extern char* gEntries; // 0xc98f84: 0x2b ped stats of 0x34 bytes, name at +4
// ped stat index from its name (0x10 if unknown)
// 0x6251f0
void FreePedStats() {
    delete[] gEntries;
}

// 0x625270
unsigned short FindPedStat_625270(const char* name) {
    unsigned short i = 0;
    for (;;) {
        if (!strcmp(gEntries + i * 0x34 + 4, name))
            return i;
        if (++i > 0x2a)
            return 0x10;
    }
}

// 0x625310
void CUnk_623985::Func_625310(int a0, int a1) { field_0[a0] = a1; }

// 0x625320
int CUnk_623985::Func_625320(int a0) { return field_0[a0]; }

// 0x625330
void CUnk_623985::Func_625330(int a0, int a1) {
    if ((a1 & field_0[a0])) {
        field_0[a0] = ~a1 & field_0[a0];
        return;
    }
}

// 0x625350
int CUnk_623985::Func_625350(int a0) {
    field_0[a0] = 0;
    return a0;
}

// 0x625370
int GetPedDecisionMaker(int a0) { return g_c98f80 + (a0 + a0 * 4) * 4; }

extern unsigned (*gPedRelations_c98f80)[5]; // 0xc98f80
// the ped type's relationship `how` loses the bits (when it has any of them)
// 0x6253b0
void Func_6253b0(int how, int pedType, unsigned bits) {
    unsigned* r = gPedRelations_c98f80[pedType];
    if (bits & r[how])
        r[how] &= ~bits;
}

// the ped type's relationship `how` cleared
// 0x6253e0
void Func_6253e0(int how, int pedType) { gPedRelations_c98f80[pedType][how] = 0; }

// 0x625400
int Func_625400(int a0) {
    if (a0 >= 7) {
        if (a0 > 16) {
            if (a0 != 20 && a0 != 17) {
                return 0;
            }
            return 1;
        } else {
            return 1;
        }
    }
    if (a0 != 20 && a0 != 17) {
        return 0;
    }
    return 1;
}

// ped relationships (0x14 per ped type at 0xc98f80): respect +0, like +4, neutral +8, dislike +0xc,
// hate +0x10, each a mask of ped types
extern unsigned (*gPedRelations_c98f80)[5];             // 0xc98f80
FILE* FileOpen_625(const char* name, const char* mode); // 0x5488a0
char* LoadLine(FILE* f);                                // 0x547000
int FileClose_625(FILE* f);                             // 0x548970
static unsigned ReadTypeMask_625(char* l) {
    unsigned m = 0;
    strtok(l, " ,\t");
    for (char* t = strtok(0, " ,\t"); t; t = strtok(0, " ,\t")) {
        int i = FindPedType_6250f0(t);
        m |= i < 0x20 ? 1u << (i & 0x1f) : 0;
    }
    return m;
}
// DATA\PED.DAT: a ped type line, then its Hate / Dislike / Like / Respect lines
void Func_6250e0(void* p);                                                          // 0x6250e0 (ret: the element dtor of the 0x14-byte array below)
void __stdcall VecDtorIter_8542a3(void* ptr, unsigned size, int count, void* dtor); // 0x8542a3
void operator_delete_arr_443(void* p);                                              // 0x8533b5
void operator_delete_443(void* p);                                                  // 0x8534bd
struct CUnk_625460 {
    void* Func_625460(unsigned char flags); // 0x625460
};
// deleting destructor of a 0x14-byte element with a trivial dtor: flags bit 2 = array (count at -4,
// returns the block start), bit 1 = free
// 0x625460
void* CUnk_625460::Func_625460(unsigned char flags) {
    if (flags & 2) {
        int count = ((int*)this)[-1];
        void* base = (char*)this - 4;
        VecDtorIter_8542a3(this, 0x14, count, (void*)Func_6250e0);
        if (flags & 1)
            operator_delete_arr_443(base);
        return base;
    }
    if (flags & 1)
        operator_delete_443(this);
    return this;
}

// 0x625510 target: ?LoadPedRelations_625510@@YAXXZ
__declspec(noinline) void LoadPedRelations_625510() {
    int type = 0x20;
    FILE* f = FileOpen_625("DATA\\PED.DAT", "r");
    for (char* l = LoadLine(f); l; l = LoadLine(f)) {
        if (*l == '#' || !*l)
            continue;
        char w[32];
        sscanf(l, "%s", w);
        if (!strcmp(w, "Hate"))
            gPedRelations_c98f80[type][4] = ReadTypeMask_625(l);
        else if (!strcmp(w, "Dislike"))
            gPedRelations_c98f80[type][3] = ReadTypeMask_625(l);
        else if (!strcmp(w, "Like"))
            gPedRelations_c98f80[type][1] = ReadTypeMask_625(l);
        else if (!strcmp(w, "Respect"))
            gPedRelations_c98f80[type][0] = ReadTypeMask_625(l);
        else
            type = FindPedType_6250f0(w);
    }
    FileClose_625(f);
}

// a ped type's acquaintances: 5 relationship masks (respect, like, -, dislike, hate)
struct CAcquaintance_625 {
    void SetAsAcquaintance(int how, unsigned bits);
    unsigned rel[5];
};
// sets bits in rel[how] and clears them from the other relationships
// 0x625800
void CAcquaintance_625::SetAsAcquaintance(int how, unsigned bits) {
    if (bits & rel[how])
        return;
    rel[how] |= bits;
    for (int i = 0; i < 5; i++)
        if (how != i && (bits & rel[i]))
            rel[i] &= ~bits;
}
extern CAcquaintance_625* gPedTypes_c98f80; // 0xc98f80 (0x14 per ped type)
// 0x625890
void SetPedRelationship(int how, int pedType, unsigned bits) {
    gPedTypes_c98f80[pedType].SetAsAcquaintance(how, bits);
}

// 32 relationship records, cleared, then PED.DAT
// 0x6258b0
void InitPedRelations() {
    int* p = (int*)operator new[](0x284);
    unsigned (*r)[5] = 0;
    if (p) {
        *p = 0x20;
        r = (unsigned (*)[5])(p + 1);
        for (int i = 0; i < 0x20; i++)
            r[i][0] = r[i][1] = r[i][2] = r[i][3] = r[i][4] = 0;
    }
    gPedRelations_c98f80 = r;
    for (int i = 0; i < 0x20; i++)
        for (int k = 0; k < 5; k++)
            gPedRelations_c98f80[i][k] = 0;
    LoadPedRelations_625510();
}

// 0x6259e0
void CUnk_623985::Func_6259e0(int a0) { field_598 = a0; }

// 0x6259f0
void CUnk_623985::Func_6259f0(float a0) { field_560 = a0; }

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_945a30; // 0x945a30
// 0x89bc40 target: ??__Eg_c97fe8@@YAXXZ
float g_c97fe8 = g_945a30 * 10.0; // 0xc97fe8
extern float g_945a44;            // 0x945a44
// 0x89bc60 target: ??__Eg_c98570@@YAXXZ
float g_c98570 = g_945a44 * 10.0; // 0xc98570
extern float g_945a58;            // 0x945a58
// 0x89bc80 target: ??__Eg_c98578@@YAXXZ
float g_c98578 = g_945a58 * 10.0; // 0xc98578

#include "StaticObjects.h"
// 0x624cb0
CStatic_624cb0::CStatic_624cb0() {
    field_0 = -1;
    field_4 = 0;
    field_8 = 0;
    field_c = 0;
    field_10 = 3;
}
// 0x89bca0 target: ??__Eg_c98580@@YAXXZ
// 0x89dc50 target: ??__Fg_c98580@@YAXXZ
CStatic_624cb0 g_c98580[128]; // 0xc98580

// 0x624c60
CStatic_624cb0::~CStatic_624cb0() {}

extern unsigned int gDraft_c98f84; // 0xc98f84

// 0x625200
int Func_625200(unsigned char* param_1) {
    unsigned char bVar1;
    unsigned char* pbVar2;
    int iVar3;
    unsigned char* pbVar4;
    unsigned short uVar5;
    bool bVar6;

    uVar5 = 0;
    do {
        pbVar2 = (unsigned char*)((unsigned int)uVar5 * 0x34 + 4 + gDraft_c98f84);
        pbVar4 = param_1;
        do {
            bVar1 = *pbVar2;
            bVar6 = bVar1 < *pbVar4;
            if (bVar1 != *pbVar4) {
            LAB_00625240:
                iVar3 = (1 - (unsigned int)bVar6) - (unsigned int)(bVar6 != 0);
                goto LAB_00625245;
            }
            if (bVar1 == 0) break;
            bVar1 = pbVar2[1];
            bVar6 = bVar1 < pbVar4[1];
            if (bVar1 != pbVar4[1]) goto LAB_00625240;
            pbVar2 = pbVar2 + 2;
            pbVar4 = pbVar4 + 2;
        } while (bVar1 != 0);
        iVar3 = 0;
    LAB_00625245:
        if (iVar3 == 0) {
            return (unsigned int)uVar5 * 0x34 + gDraft_c98f84;
        }
        uVar5 = uVar5 + 1;
        if (0x2a < uVar5) {
            return 0;
        }
    } while (true);
}

// 0x6252e0
int Func_6252e0(int param_1) {
    int iVar1;
    int iVar2;

    iVar1 = 0;
    iVar2 = gDraft_c98f84;
    do {
        if (param_1 == iVar2) {
            return iVar1;
        }
        iVar1 = iVar1 + 1;
        iVar2 = iVar2 + 0x34;
    } while (iVar1 < 0x2b);
    return 0;
}

// 0x625970
float CWeaponInfo::Func_625970(bool param_2) {
    int param_1 = (intptr_t)this;
    if (param_2 != '\0') {
        return (long double)(*(float*)&this->pad_22[42]);
    }
    return (long double)(*(float*)&this->pad_22[30]);
}

// 0x6259a0
float CWeaponInfo::Func_6259a0(bool param_2) {
    int param_1 = (intptr_t)this;
    if (param_2 != '\0') {
        return (long double)(*(float*)&this->pad_22[46]);
    }
    return (long double)(*(float*)&this->pad_22[34]);
}

int BulkCall_6250f0(unsigned char*); // 0x6250f0

// 0x625430
int Func_625430(unsigned int param_1) {
    int iVar1;

    iVar1 = BulkCall_6250f0((unsigned char*)(param_1));
    if (iVar1 < 0x20) {
        return 1 << ((unsigned char)iVar1 & 0x1f);
    }
    return 0;
}

extern unsigned int gGlobalDraft_c98f80; // 0xc98f80

// 0x625390
unsigned int Func_625390(int param_1, int param_2) {
    return *(unsigned int*)(gGlobalDraft_c98f80 + param_1 * 4 + param_2 * 0x14);
}

class CLayoutBulkCall_4b2db0 {
public:
    bool Call(int); // 0x4b2db0
};
class CLayoutBulkCall_6ad9e0 {
public:
    bool Call(void*); // 0x6ad9e0
};

// Field offsets follow the original object layout.
class CLayoutBulkView_623985 {
public:
    void Func_624c90(void* param_2);
    void Func_624ca0(int param_2);
};

// 0x624c90
void CLayoutBulkView_623985::Func_624c90(void* param_2) {
    int param_1 = (intptr_t)this;
    ((CLayoutBulkCall_6ad9e0*)((void*)(param_1 + 4)))->Call((void*)(param_2));
    return;
}

// 0x624ca0
void CLayoutBulkView_623985::Func_624ca0(int param_2) {
    int param_1 = (intptr_t)this;
    ((CLayoutBulkCall_4b2db0*)((void*)(param_1 + 0x68)))->Call((int)(param_2));
    return;
}

// frees the ped relationship table (0x14-byte elements, count at -4) when it exists
// 0x6254e0
void Func_6254e0() {
    if (gPedRelations_c98f80) {
        int* hdr = (int*)gPedRelations_c98f80 - 1;
        VecDtorIter_8542a3(gPedRelations_c98f80, 0x14, hdr[0], (void*)Func_6250e0);
        operator_delete_arr_443(hdr);
    }
}
