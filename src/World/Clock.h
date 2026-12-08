#pragma once
// Declaration of GetIsTimeInRange (0x53aff0, src/World/Clock.cpp) for its callers.

// is the clock hour within [on, off) (wrapping past midnight)
bool GetIsTimeInRange(unsigned char on, unsigned char off); // 0x53aff0
