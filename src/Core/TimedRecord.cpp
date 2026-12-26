#include "Timer.h"
// Boundary: unproven: objmap low confidence; the two CTimedRecord methods (include/TimedRecord.h) are named after their class.
// 0x682ea0-0x682ed0: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.

#include "TimedRecord.h"

// 0x682ea0
void CTimedRecord::Func_682ea0(int a0) {
    field_0 = gTimeMs;
    field_4 = a0;
    field_8 = 1;
}

// 0x682ec0
void CTimedRecord::Func_682ec0(int a0) { field_30 = a0; }
