#pragma once
// Placeholders of row 0x6c7ba2-0x6c9550 (src/unit_6c7ba2.cpp): lists of peds and of points used to
// spread a group of peds over points (assignments in the globals at 0xca6e30-0xca70b4).
#include "Vector.h"
#include "PedList.h"
#include "PointList.h"
class CPed;
class CPedGroupMembership;

extern int g_ca6e30[8];     // 0xca6e30 per ped of g_ca7038: the index of its point / entity (-1: none)
extern int g_ca6e50[8];     // 0xca6e50 the same, scratch of 0x6c8ad0
extern CPointList g_ca6e78; // 0xca6e78 the points (CPointList)
extern CPedList g_ca6fb8;   // 0xca6fb8 entities to share out (0x6c9090)
extern CPedList g_ca7038;   // 0xca7038 the peds being placed
