// units.txt row 0x65da60-0x65e40c: CTaskComplexEnterCar (class name from RTTI; slot names are placeholders)
#include "Task.h"
#include "Referenced.h"
#include "tasks/TaskComplexClasses.h"

// 0x65da60
CTaskComplexEnterCar::CTaskComplexEnterCar(CReferenced* veh, bool a, bool b, bool c, bool d) : field_c(veh) {
    flag_10_0 = a;
    flag_10_1 = b;
    flag_10_2 = c;
    flag_10_3 = d;
    field_14 = 0;
    field_18 = 0;
    field_1c = 0;
    field_20 = 0;
    field_24 = 6;
    field_28 = 0;
    field_38 = 0;
    field_3c = 0;
    field_40 = 0;
    field_44 = 0;
    field_48 = -1.0f;
    if (field_c)
        field_c->AddReference(&field_c);
}
