// Symbols main's newer units reference that the Windows build gets from the original exe's CRT. Globals are
// main's to define (no values copied from the exe here).
#include <cstdarg>
#include <cmath>

// 0x853d40: x87 sqrt; the variadic declaration passes the value as a double
double __CIsqrt(...) {
    va_list ap;
    __builtin_va_start(ap, 0);
    double x = va_arg(ap, double);
    __builtin_va_end(ap);
    return sqrt(x);
}

// 0x8547ea with its operands in st0/st1 (QuadBike.cpp): C++ cannot pass them, stop if it is reached
extern "C" void gta_port_todo(const char* file, int line, const char* what);
float __CIatan2() { gta_port_todo(__FILE__, __LINE__, "__CIatan2 x87 operands (QuadBike.cpp)"); return 0; }
