// units.txt row 0x507360-0x50754c: CAEVehicleAudioEntity (RTTI), its sound update callback (vtable slot 0).
// Fields by offset (include/AEAudioEntity.h).
#include "AEAudioEntity.h"
#include "AESound.h"
extern char* gFrontendVolumes;   // 0xc5d0fc (+0x5d: a volume offset byte)
extern float g_d0d07c;   // 0xd0d07c
#define VA(t, o) (*(t*)((char*)this + (o)))
static inline CVector* VehPos_507(char* v) {
    return *(char**)(v + 0x14) ? (CVector*)(*(char**)(v + 0x14) + 0x30) : (CVector*)(v + 4);
}

// a sound of this vehicle was updated (playPos -1: it ended): event 0x5d gets its volume from 0x501be0,
// 0x63 follows the vehicle (stopped past the 0xd0d07c fade); the others are forgotten when done, else
// follow the vehicle (or the 0x505350 point for types 4-6); type 0 / 1 track the engine sound's position
// 0x507360
void CAEVehicleAudioEntity::Vfunc0(int sound, int playPos) {
    CAESound_4fb* s = (CAESound_4fb*)sound;
    short pos = (short)playPos;
    if (!s)
        return;
    int ev = s->field_c;
    if (ev == 0x5d) {
        CAEAudioEntity* e = *(CAEAudioEntity**)((char*)s + 8);
        if (e) {
            float base = (float)(int)gFrontendVolumes[0x5d];
            *(float*)((char*)s + 0x14) = Func_501be0(e) + base;
        }
        return;
    }
    if (ev == 0x63) {
        if (pos == -1)
            return;
        CVector* vp = VehPos_507((char*)field_4);
        s->SetPosition(vp->x, vp->y, vp->z);
        if (0.5f <= g_d0d07c)
            s->Func_4fafa0();
    }
    if (pos == -1) {
        static const int slots[7] = {0x158, 0x160, 0x168, 0x170, 0x178, 0x17c, 0x180};
        int k;
        for (k = 0; k < 7; k++)
            if (VA(CAESound_4fb*, slots[k]) == s) {
                VA(CAESound_4fb*, slots[k]) = 0;
                break;
            }
        if (k == 7)
            for (short i = 0; i < 12; i++)
                if (VA(CAESound_4fb*, 0xe8 + i * 8) == s) {
                    VA(CAESound_4fb*, 0xe8 + i * 8) = 0;
                    break;
                }
    } else {
        char t = VA(char, 0x80);
        CVector tmp;
        CVector* p;
        if ((t == 5 || t == 4 || t == 6) && s == VA(CAESound_4fb*, 0x100))
            p = Func_505350(&tmp);
        else
            p = VehPos_507((char*)field_4);
        s->SetPosition(p->x, p->y, p->z);
    }
    char t = VA(char, 0x80);
    if ((t == 0 || t == 1) && s == VA(CAESound_4fb*, 0x108)) {
        VA(short, 0x14a) = VA(short, 0x148);
        VA(short, 0x148) = pos;
    }
}
