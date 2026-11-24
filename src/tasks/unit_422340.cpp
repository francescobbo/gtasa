// units.txt row 0x422340-0x422467: CTaskComplexLeaveAnyCar (RTTI). Its vtable is emitted here, which
// also emits the inline base slots of include/Task.h (0x422370-0x4223a0).
#include "Task.h"

class CTaskComplexLeaveAnyCar : public CTaskComplex { // vtable 0x8a21e4
public:
    CTaskComplexLeaveAnyCar(void* p, bool a, bool b);
    ~CTaskComplexLeaveAnyCar();
    CTask* Vfunc1();
    int Vfunc4();
    void* Vfunc8(void* p);  // 0x65f4f0
    void* Vfunc9(void* p);  // 0x65f500
    void* Vfunc10(void* p); // 0x65f5d0
    void* field_c; // +0xc, ctor argument
    bool field_10; // +0x10, ctor argument
    bool field_11; // +0x11, ctor argument
};

// 0x422340
CTaskComplexLeaveAnyCar::CTaskComplexLeaveAnyCar(void* p, bool a, bool b) : field_c(p), field_10(a), field_11(b) {}

// 0x422370 target: ?Vfunc5@CTask@@UAEXPAX@Z
// 0x422380 target: ?Vfunc2@CTaskComplex@@UAEPAVCTask@@XZ
// 0x422390 target: ?IsSimple@CTaskComplex@@UAE_NXZ
// 0x4223a0 target: ?Vfunc6@CTaskComplex@@UAE_NPAXH0@Z

// 0x4223b0
CTaskComplexLeaveAnyCar::~CTaskComplexLeaveAnyCar() {}

// A copy built from the fields.
// 0x4223c0
CTask* CTaskComplexLeaveAnyCar::Vfunc1() { return new CTaskComplexLeaveAnyCar(field_c, field_10, field_11); }

// 0x422430
int CTaskComplexLeaveAnyCar::Vfunc4() { return 714; }

// 0x422440 target: ??_GCTaskComplexLeaveAnyCar@@UAEPAXI@Z
