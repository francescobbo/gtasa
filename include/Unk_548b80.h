#pragma once
// The fire manager object at 0xbff250 is CFireMgr (FireMgr.h), and its fire record CUnk_549a70 is in
// FireMgr.h too. This header is kept so that the units that include it still see both.
#include "FireMgr.h"

extern CFireMgr g_bff250; // 0xbff250 (defined in unit_5483f0.cpp)
