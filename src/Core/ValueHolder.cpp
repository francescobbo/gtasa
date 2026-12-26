// Boundary: unproven: objmap low confidence; named by content (CValueHolder, plus three CVector2D scalar helpers at 0x6a3480-0x6a34c0 that no other file in the range holds).
#include "Vector2D.h"
// 0x6a347c-0x6a35d0: trivial functions
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
// left: owner of +0x18/+0x1c/+0x25 unknown (no caller in the exe; the 3 helpers below are CVector2D scalar ops)
// name inferred: 0x6a34f0 sets +0x18 and +0x1c to one value (current/target), 0x6a3530 a byte at +0x25; no caller
#include "CValueHolder.h"

// 0x6a3480
CVector2D* Func_6a3480(CVector2D* p0, float a1, CVector2D* p2) {
    p0->x = p2->x * a1;
    p0->y = a1 * p2->y;
    return p0;
}

// 0x6a34a0
CVector2D* Func_6a34a0(CVector2D* p0, CVector2D* p1, float a2) {
    p0->x = p1->x * a2;
    p0->y = a2 * p1->y;
    return p0;
}

// 0x6a34c0
CVector2D* Func_6a34c0(CVector2D* p0, CVector2D* p1, float a2) {
    p0->x = p1->x * (float)(1.0f / a2);
    p0->y = (float)(1.0f / a2) * p1->y;
    return p0;
}

// 0x6a34f0
void CValueHolder::Func_6a34f0(int a0) {
    field_1c = a0;
    field_18 = a0;
}

// 0x6a3530
void CValueHolder::Func_6a3530(char a0) { field_25 = a0; }

// 0x6a3500
void CValueHolder::Func_6a3500() { field_e = 1; }

// 0x6a3510
char CValueHolder::Func_6a3510() { return field_e != 0; }

// 0x6a3520
unsigned CValueHolder::Func_6a3520() { return field_38; }

// 0x6a3540
char CValueHolder::Func_6a3540() { return field_23; }

// 0x6a3550
char CValueHolder::Func_6a3550() { return field_21; }

// 0x6a3560
int CValueHolder::Func_6a3560() { return field_1c; }

// 0x6a3570
char CValueHolder::Func_6a3570() { return field_c; }

// 0x6a3580
char CValueHolder::Func_6a3580() { return field_e != 0 || field_10 != 0.0f; }

// 0x6a35a0
void CValueHolder::ClearWordC() { word_c = 0; }

// 0x6a35c0
int CValueHolder::Func_6a35c0() { return field_18; }
