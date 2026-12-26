// Boundary: unproven: objmap low confidence; split by CDecisionMaker / CDecisionMakers (mangled names).
#include "Common.h"
#include "PedIntelligence.h"
#include "DataGlobals.h"
// 0x466292-0x468550: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include <math.h>
#include "PathNode.h"
#include "tasks/TaskComplexClasses.h"
#include "tasks/TaskSimpleClasses.h"
#include "Pool.h"
#include "Wanted.h"
#include "World.h"
#include "Camera.h"
#include "DecisionMakers.h"
#include "NodeAddress.h"
#include "PathFind.h"
#include "PlayerInfo.h"
#include "Pad.h"
#include "RunningScript.h"
#include "UpsideDownCarCheck.h"
#include "StuckCarCheck.h"
#include "PedGroupMembers.h"
#include "PedGroup.h"
#include "StreamedScripts.h"
#include "Vehicle.h"
#include "Physical.h"
#include "Ped.h"
#include "Vector.h"
#include "DataGlobalsC.h"
#include "Sprite2d.h"
#include "TheScriptsData.h"
#include "CarRoadLinks.h"
#include "ColStore.h"
#include "EntryExitManager.h"
#include "FindPlayer.h"
#include "IplStore.h"
#include "PathSteering.h"
#include "PedPopulation.h"
#include "Streaming.h"
#include "TheScripts.h"
#include "TxdStore.h"
#include "VisibilityPlugins.h"
#include "Decision.h"
#include "RoadBlocks.h"
#include "ScriptManager.h"
#include "TaskComplexUseMobilePhone.h"
#include "TaskComplexWanderCop.h"
#include "TheScripts.h"


// 0x468550-0x46ad39: trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.





// ---- decision makers singleton (0xc97e78, see 0x5dcab0)






// 0x4683c0
CDecisionMaker::~CDecisionMaker() {}

// 0x4683d0
void CDecisionMaker::Reset() {
    for (int i = 0; i < 41; ++i)
        decisions[i].Reset();
}

// A separate one-byte function immediately after the decision reset.
// 0x4683f0
void Func_4683f0() {}

// 0x46a130
CDecisionMaker::CDecisionMaker() {
    for (int i = 0; i < 41; i++)
        decisions[i].Reset();
}

// 0x46a180
CDecisionMakers::CDecisionMakers()
    : field_0(0) {
    for (int i = 0; i < 20; i++) {
        g_c97e64[i] = 0;
        g_c97e3c[i] = 1;
        gDecisionMakerTypes[i] = 0;
    }
}
