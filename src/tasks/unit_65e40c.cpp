// Unit 0x65e40c-0x65e5f0 (no RTTI of its own): CTaskComplexEnterCar helpers (by the callers in
// 0x662780). Bring-up code (behavioural, by raw offsets).
#include "Task.h"
#include "tasks/TaskComplexClasses.h"
#include "Placeable.h"
#include "PedIntelligence.h"

int Func_674d30_65e(void* veh, int door, bool b);       // 0x674d30 the anim flags of a door
struct CVehicleDoors_65e { void Func_70d1b0(unsigned char mask); }; // 0x70d1b0 sets door bits in +0x486
bool Func_6754f0_65e(CVehicle* veh, int door);          // 0x6754f0
char Func_675570_65e(void* veh, int door, CPed* ped);   // 0x675570
CVector Func_674f20_65e(CVehicle* veh, int door);       // 0x674f20 door position
struct CDriveTarget_65e { CDriveTarget_65e* Func_676300(CVector* pos, int time, int a, int b); }; // 0x676300

// 0x65e410
int CTaskComplexEnterCar::Func_65e410() { return flag_10_0 && field_14 == 8 ? 10 : 0; }

// 0x65e430
void CTaskComplexEnterCar::Func_65e430(CPed* ped) {
    char* t = (char*)this;
    unsigned char f = (unsigned char)Func_674d30_65e(field_c, field_14, true);
    ((CVehicleDoors_65e*)field_c)->Func_70d1b0(f);
    field_44 = f;
    t[0x28] = 1;
    ((unsigned char*)field_c)[0x485]++;
    if (field_18) {
        unsigned char g = (unsigned char)Func_674d30_65e(field_c, field_18, true);
        if (g != f) {
            ((CVehicleDoors_65e*)field_c)->Func_70d1b0(g);
            field_44 |= g;
        }
    }
}

// 0x65e4a0
void CTaskComplexEnterCar::Func_65e4a0(CPed* ped) {
    unsigned char v = ((unsigned char*)field_c)[0x3d0];
    if (v)
        field_48 = (float)v;
    if (!ped->IsPlayer() || !Func_6754f0_65e((CVehicle*)field_c, field_14)
        || Func_675570_65e(field_c, field_14, ped))
        ((unsigned char*)field_c)[0x3d0] = 0;
}

// 0x65e510
void CTaskComplexEnterCar::Func_65e510(CPed* ped) {
    *(unsigned*)((char*)ped + 0x1c) &= ~1u;
    CUnk_61bb76* intel = (CUnk_61bb76*)ped->m_intelligence;
    if (intel->Func_61d440(1))
        ((CUnk_61bb76*)ped->m_intelligence)->Func_61d440(1)->Vfunc6(ped, 1, 0);
}

// 0x65e550
void CTaskComplexEnterCar::Func_65e550(CPed* ped) {
    CVector* p = ped->GetPosition();
    CVector door = Func_674f20_65e((CVehicle*)field_c, field_14);
    CVector d;
    d.x = door.x - p->x;
    d.y = door.y - p->y;
    d.z = door.z - p->z;
    void* m = ::operator new(0x1c);
    field_38 = m ? (int)((CDriveTarget_65e*)m)->Func_676300(&d, 600, 0, field_14) : 0;
}
