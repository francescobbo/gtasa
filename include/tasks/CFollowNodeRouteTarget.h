// A CTaskComplexFollowNodeRoute with the fields FollowNodeRouteShooting_ControlSubTask (0x69db60) uses past its 0x60 bytes.
// The class that owns them is not identified (no caller or vtable slot in src/ yet); the struct only
// states the layout the code proves. Names by use: m_pTarget is passed as the target of
// CTaskSimpleUseGun; the timer pair and the two flags follow the timerStart/timerReset pattern of
// CTaskComplexFollowNodeRoute (+0x40..+0x49).
#pragma once
#include "tasks/TaskComplexClasses.h"

class CEntity;

class CFollowNodeRouteTarget : public CTaskComplexFollowNodeRoute {
public:
    static int ms_iShootTime;        // 0x948810 (Android CTaskComplexFollowNodeRouteShooting::ms_iShootTime)
    static int ms_iShootRecoverTime; // 0x948814
    CEntity* m_pTarget;  // +0x60 target entity
    int timerStart;      // +0x64 time the timer started (gTimeMs)
    int timerLength;     // +0x68 length in ms
    char timerSet;       // +0x6c set once the timer has started
    char timerReset;     // +0x6d restart from now on the next check
};
typedef char CFollowNodeRouteTarget_size_check[sizeof(CFollowNodeRouteTarget) == 0x70 || sizeof(void*) != 4 ? 1 : -1];
