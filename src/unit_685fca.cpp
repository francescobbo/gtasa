// units.txt row 0x685fca-0x686050 (class unknown).
#include "Vector.h"
void __stdcall Func_553a40(CVector a, CVector b); // 0x553a40

// the two points as vectors, passed on to 0x553a40
// 0x685fd0
void __stdcall Func_685fd0(float ax, float ay, float az, float bx, float by, float bz) {
    CVector b;
    b.x = bx;
    b.y = by;
    b.z = bz;
    CVector a;
    a.x = ax;
    a.y = ay;
    a.z = az;
    Func_553a40(a, b);
}
