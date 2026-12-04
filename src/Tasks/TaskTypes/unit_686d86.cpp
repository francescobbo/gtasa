// units.txt row 0x686d86-0x6871a0 (class unknown).
#include "Ped.h"
extern unsigned char gPlayerIndex; // 0xc100bc
extern char gPlayers[][0x190];     // 0xc100d0 player infos (the ped at +0)
extern float g_8add80;             // 0x8add80
int IsStreamingBusy();             // 0x4078a0

#include <stdlib.h>
extern unsigned short gModelId_93ffb0; // 0x93ffb0 CJ_BEAR_BOTTLE (see Tasks/TaskTypes/unit_688710.cpp)
extern unsigned short gModelId;        // 0x93ffb4 CJ_CIGGY
int RandomRange(int lo, int hi);       // 0x407320
class CUnk_686d86 {                    // placeholder: class unknown (row 0x686d86)
public:
    char pad_0[0x22];
    short field_22; // +0x22
};

// a gang chat / idle anim id for the ped holding `held` (bottle, cigarette, else none): 0x117..
// 0x686d90
int Func_686d90(CUnk_686d86* p0) {
    if ((p0->field_22 - 103)) {
        if (!(p0->field_22 - 103 - 2)) {
            return 301;
        }
        return 299;
    }
    return 301;
}

// 0x686db0
int Func_686db0(CUnk_686d86* p0) {
    if ((p0->field_22 - 103)) {
        if (!(p0->field_22 - 103 - 2)) {
            return 302;
        }
        return 300;
    }
    return 302;
}

// 0x686dd0
int ChooseStareGesture(CPed* ped, CEntity* held) {
    if (held) {
        if (held->m_modelIndex == gModelId_93ffb0) {
            if (rand() < 0x3fff) {
                switch (ped->m_modelIndex) {
                    case 0x67:
                    case 0x69:
                        return 0x12d;
                }
                return 0x12b;
            }
            float r = (float)((rand() & 0xffff) * 3.0517578125e-05);
            return 0x117 - (int)(r * -4.0);
        }
        if (held->m_modelIndex == gModelId) {
            if (rand() < 0x3fff) {
                switch (ped->m_modelIndex) {
                    case 0x67:
                    case 0x69:
                        return 0x12e;
                }
                return 0x12c;
            }
            return RandomRange(0, 8) + 0x117;
        }
    }
    float r = (float)((rand() & 0xffff) * 3.0517578125e-05);
    return 0x117 - (int)(r * -8.0);
}

// false while the player drives faster than the limit, or while 0x4078a0 says so
// 0x686ed0
bool Func_686ed0() {
    CPed* ped = *(CPed**)gPlayers[gPlayerIndex];
    char* veh = (char*)ped->field_58c;
    if ((ped->field_46c & 0x100) && veh) {
        float sx = *(float*)(veh + 0x44), sy = *(float*)(veh + 0x48), sz = *(float*)(veh + 0x4c);
        float s2 = sy * sy + sx * sx + sz * sz;
        if (s2 > g_8add80)
            return false;
    }
    if (IsStreamingBusy())
        return false;
    return true;
}

// Chooses the gang-specific speech context while a gang ped stares at another gang ped or the player.
// 0x686f40
void StareAtPedSpeech_688(CPed* ped, CPed* target) {
    if (ped->m_pedType < 7 || ped->m_pedType > 16)
        return;
    if ((target->m_pedType < 7 || target->m_pedType > 16) && !target->IsPlayer())
        return;
    if (target->m_pedType == 7) {
        ped->Say(1, 0, 1.0f, 0, 0, 0);
    } else if (target->m_pedType == 8 || target->IsPlayer()) {
        ped->Say(4, 0, 1.0f, 0, 0, 0);
    } else {
        switch (target->m_pedType) {
            case 10: ped->Say(7, 0, 1.0f, 0, 0, 0); break;
            case 11: ped->Say(8, 0, 1.0f, 0, 0, 0); break;
            case 12: ped->Say(6, 0, 1.0f, 0, 0, 0); break;
            case 13: ped->Say(5, 0, 1.0f, 0, 0, 0); break;
            case 14: ped->Say(3, 0, 1.0f, 0, 0, 0); break;
        }
    }
}

class CPedGroup;
struct CPedGroupV_687 {
    CPed* Func_616970(CPed* ped, float* dist); // 0x616970 the nearest member
};
// the nearest member of the group within 4 (0x616970), unless the ped is a player
// 0x687150
CPed* Func_687150(CPed* ped, CPedGroup* g) {
    float d;
    CPed* p = ((CPedGroupV_687*)g)->Func_616970(ped, &d);
    if (p && 4.0f > d && !((CPed*)ped)->IsPlayer())
        return p;
    return 0;
}

class CNextBulkCall_60bd00 {
public:
    int Call(short, int, float, char, char, char); // 0x60bd00
};
void* NextBulkCall_560ee0(int); // 0x560ee0

// 0x687090
void Func_687090(int param_1, int param_2) {
    int iVar1;
    void* pvVar2;

    if ((((param_1 != 0) && (param_2 != 0)) && (6 < *(int*)(param_1 + 0x598))) &&
        ((*(int*)(param_1 + 0x598) < 0x11 &&
          (((6 < *(int*)(param_2 + 0x598) && (*(int*)(param_2 + 0x598) < 0x11)) ||
            (pvVar2 = NextBulkCall_560ee0((int)(0)), (void*)param_2 == pvVar2)))))) {
        iVar1 = *(int*)(param_2 + 0x598);
        if (iVar1 == 7) {
            ((CNextBulkCall_60bd00*)((void*)param_1))->Call((short)(0x11), (int)(0), (float)(1.0), (char)('\0'), (char)('\0'), (char)('\0'));
            return;
        }
        if (iVar1 == 9) {
            ((CNextBulkCall_60bd00*)((void*)param_1))->Call((short)(0x12), (int)(0), (float)(1.0), (char)('\0'), (char)('\0'), (char)('\0'));
            return;
        }
        if (iVar1 == 0xe) {
            ((CNextBulkCall_60bd00*)((void*)param_1))->Call((short)(0x13), (int)(0), (float)(1.0), (char)('\0'), (char)('\0'), (char)('\0'));
        }
    }
    return;
}
