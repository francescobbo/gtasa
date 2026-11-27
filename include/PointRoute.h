#pragma once
#include "Vector.h"

// Point-route pool record at 0xc018c8 (0x64 bytes per slot).
struct CPointRoute {
    CPointRoute& CopyFrom_67c6e0(const CPointRoute& source);
    int count;
    CVector points[8];
};
typedef char CPointRoute_size_check[sizeof(CPointRoute) == 0x64 ? 1 : -1];
