// units.txt row 0x66668a-0x667c00 (car drive task helpers). Placeholder names.
#include "Task.h"
#include "tasks/TaskSimpleClasses.h"
#include "tasks/TaskComplexClasses.h"
#include "Placeable.h"
#include <new>

// shortcut: placement stand-ins for ctors of classes still abstract in the task headers
struct CEnterCarInit_667 { void* Func_65da60(CReferenced* veh, char driver, char a, char b, char c); }; // 0x65da60 CTaskComplexEnterCar
struct CGoToInit_667 { void* Func_66e5a0(CVector* pos, int a); };     // 0x66e5a0 (0x34)
extern char gVtbl_CTaskComplexEnterCarAsDriver_8b9acc[];    // 0x8b9acc
extern char gVtbl_CTaskComplexEnterCarAsPassenger_8b9b00[]; // 0x8b9b00
extern char gVtbl_CTaskComplexEnterAnyCarAsDriver_8b9a2c[]; // 0x8b9a2c
CTask* GetWanderTaskByPedType_667(CPed* ped);              // 0x69ece0
struct CTaskComplexInit_667 { void Func_639a30(); };       // 0x639a30 CTaskComplex ctor

// 0x667710
CTask* CTaskComplexCarDrive::Func_667710(int type, CPed* ped) {
    CReferenced* veh = *(CReferenced**)((char*)this + 0xc);
    switch (type) {
    case 0x2bc: {
        void* m = CTask::operator new(0x50);
        if (!m)
            return 0;
        ((CEnterCarInit_667*)m)->Func_65da60(veh, 0, 0, 0, 0);
        *(void**)m = gVtbl_CTaskComplexEnterCarAsPassenger_8b9b00;
        *(int*)((char*)m + 0x1c) = 0;
        return (CTask*)m;
    }
    case 0x2bd: {
        void* m = CTask::operator new(0x50);
        if (!m)
            return 0;
        ((CEnterCarInit_667*)m)->Func_65da60(veh, 1, 0, 0, 0);
        *(void**)m = gVtbl_CTaskComplexEnterCarAsDriver_8b9acc;
        return (CTask*)m;
    }
    case 0x2c5: {
        Vfunc11();
        void* m = CTask::operator new(0x60);
        if (!m)
            return 0;
        return ::new (m) CTaskSimpleCarDrive(*(CReferenced**)((char*)this + 0xc), 0, 0);
    }
    case 0x2ca: {
        void* m = CTask::operator new(0x14);
        if (!m)
            return 0;
        return ::new (m) CTaskComplexLeaveAnyCar(0, 1, 0);
    }
    case 0x2cd: {
        void* m = CTask::operator new(0xc);
        if (!m)
            return 0;
        ((CTaskComplexInit_667*)m)->Func_639a30();
        *(void**)m = gVtbl_CTaskComplexEnterAnyCarAsDriver_8b9a2c;
        return (CTask*)m;
    }
    case 0x60d: {
        void* m = CTask::operator new(0x34);
        if (!m)
            return 0;
        CVector* p = ped->m_matrix ? &ped->m_matrix->pos : (CVector*)&ped->m_placement;
        return (CTask*)((CGoToInit_667*)m)->Func_66e5a0(p, *(int*)((char*)this + 0x14));
    }
    case 0x65d:
        return GetWanderTaskByPedType_667(ped);
    }
    return 0;
}
