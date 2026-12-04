// Unit 0x64cec0–0x64d340: reconstructed game code.
#include "Task.h"
#include "DraftArg.h"
#include "tasks/TaskComplexClasses.h"
#include "Ped.h"

// 0x64cec0
void* CTaskComplexKillPedOnFootStealth::CreateNextSubTask(void* p) {
    if (m_pSubTask && (m_pSubTask->GetTaskType() == 0xf4 || m_pSubTask->GetTaskType() == 0x3a7) && field_44 == -1)
        return CTaskComplexKillPedOnFoot::CreateFirstSubTask(p);
    if (field_10)
        (void)(1.0f > ((CPed*)field_10)->field_540); // sic: the compare result is dropped (fld1/fcomp/fnstsw only)
    ((CPed*)p)->field_474 &= 0xffbfffff;
    return 0;
}

class CNextBulkCall_60bd00 {
public:
    int Call(short, int, float, char, char, char); // 0x60bd00
};
class CNextBulkCall_64ca10 {
public:
    int Call(int); // 0x64ca10
};

// Field offsets follow the original object layout.
class CNextBulkView_64cec0 {
public:
    void Func_64cf30(void* param_2);
};

// 0x64cf30
void CNextBulkView_64cec0::Func_64cf30(void* param_2) {
    int param_1 = (intptr_t)this;
    ((CNextBulkCall_60bd00*)(param_2))->Call((short)(0xcd), (int)(0), (float)(1.0), (char)('\0'), (char)('\0'), (char)('\0'));
    ((CNextBulkCall_64ca10*)(param_1))->Call((int)((intptr_t)param_2));
    return;
}

// Draft. Probably a thiscall member of CTaskComplexKillPedOnFootStealth (this = ecx, ret 4).
// header_needs: declare `int Func_64cf70(void* p);` in that class (include/tasks/TaskComplexClasses.h).
// Here self is an explicit first argument, so this does not match yet.

// Entity position: the matrix at +0x14 (+0x30 into it) when present, else the object at +0x4.
static float* Func_64cf70_pos(char* o) {
    void* m = *(void**)(o + 0x14);
    return m ? (float*)((char*)m + 0x30) : (float*)(o + 4);
}

extern int g_c0fd74;                                                                           // 0xc0fd74 (game time)
extern const float g_8a1d68;                                                                   // 0x8a1d68
extern const float g_8a2540;                                                                   // 0x8a2540
extern const float g_8a251c;                                                                   // 0x8a251c
extern float g_c97e7c;                                                                         // 0xc97e7c (threshold)
void __fastcall Func_5b3380(float* v, int);                                                    // 0x5b3380 (thiscall, ecx = v)
char Func_60da60(void* ent, void* ped, int a);                                                 // 0x60da60
int __fastcall Func_646b90(void* self, int, void* p);                                          // 0x646b90 (ecx = this task; ret 4)
float __fastcall Func_621a80(void* intel, int, void* ped, int a);                              // 0x621a80 (ecx = the player's ped intelligence +0x47c; ret 8)
void* Func_639c00(unsigned size);                                                              // 0x639c00 operator new
void* __fastcall Func_654f40(void* self, int);                                                 // 0x654f40 task ctor (returns this)
void* __fastcall Func_651550(void* self, int, int time, char a, char b, float r);              // 0x651550
void __fastcall Func_6550a0(void* self, int, void* task);                                      // 0x6550a0 (ecx = the task made by 0x654f40; ret 4)
void* __fastcall Func_639f80(void* self, int, int group, int id, float blend, int flag);       // 0x639f80
void __fastcall Func_6960b0(void* self, int, void* pos, void* entity);                         // 0x6960b0
void __fastcall Func_60bd00(void* p, int, short id, int a, float vol, char b, char c, char d); // 0x60bd00

// 0x64cf70
int Func_64cf70(void* self, void* p) {
    char* A = (char*)self;
    char* P = (char*)p;
    char* ped = *(char**)(A + 0x10);
    if (!ped) return Func_646b90(self, 0, p);

    char inRange = Func_60da60(p, ped, 1);
    bool reset = false;
    if (*(int*)(A + 0x44) == -1) {
        if (!inRange) {
            *(int*)(A + 0x44) = g_c0fd74;
            return 0;
        }
        reset = true;
    } else if (inRange) {
        float* pa = Func_64cf70_pos(ped);
        float* pp = Func_64cf70_pos(P);
        float v[3] = {pa[0] - pp[0], pa[1] - pp[1], pa[2] - pp[2]};
        char* m = *(char**)(P + 0x14);
        float dot = *(float*)(m + 0x18) * v[2] + *(float*)(m + 0x10) * v[0] + *(float*)(m + 0x14) * v[1];
        Func_5b3380(v, 0);
        float dist = Func_621a80(*(void**)(P + 0x47c), 0, ped, 1);
        if (g_8a1d68 < dist && g_c97e7c < dot)
            reset = true;
    }
    if (reset) {
        *(int*)(A + 0x44) = -1;
        float* pos = Func_64cf70_pos(ped);
        *(float*)(A + 0x38) = pos[0];
        *(float*)(A + 0x3c) = pos[1];
        *(float*)(A + 0x40) = pos[2];
        return 0;
    }

    int t = *(int*)(A + 0x44);
    if (t == -1 || g_c0fd74 - t <= 5000) return 0;
    Func_60bd00(p, 0, 0xce, 0, 1.0f, 0, 0, 0);

    void** sub = *(void***)(A + 8);
    if (g_8a2540 < *(float*)(A + 0x40) && sub) {
        if (((int (*)(void*))(*(void***)sub)[4])(sub) != 0x3a7 &&
            ((char (*)(void*, void*, int, int))(*(void***)sub)[6])(sub, p, 1, 0)) {
            void* n = Func_639c00(0x1c);
            if (n) Func_6960b0((char*)A + 0x38, 0, ped, n);
            return 0;
        }
    }
    if (*(float*)(A + 0x40) <= g_8a2540 && sub) {
        if (((int (*)(void*))(*(void***)sub)[4])(sub) != 0xf4 &&
            ((char (*)(void*, void*, int, int))(*(void***)sub)[6])(sub, p, 1, 0)) {
            void* a = Func_639c00(0x40);
            void* ta = a ? Func_654f40(a, 0) : 0;
            void* b = Func_639c00(0x20);
            void* tb = b ? Func_651550(b, 0, 1000, 0, 0, g_8a251c) : 0;
            Func_6550a0(ta, 0, tb);
            void* c = Func_639c00(0x20);
            void* tc = c ? Func_639f80(c, 0, 4, *(int*)(P + 0x4d4), g_8a2540, 0) : 0;
            Func_6550a0(ta, 0, tc);
            return 0;
        }
    }
    return *(int*)(A + 8) != 0;
}
