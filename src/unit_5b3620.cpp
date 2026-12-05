// units.txt row 0x5b3620-0x5b3642: CBugstarNetwork scalar deleting dtor (vtable 0x8b1c38).
#include "BugstarInterface.h"
#include "NetworkPC.h"

// The base's dtor is inline in the header; this unit's object emits CBugstarNetwork's vtable (and so its scalar
// deleting dtor) because CNetworkPC's ctor, which the original builds in the same object, is compiled here too.
// (The copy of that ctor at 0x5b3650 is in unit_5b3730.cpp.)
CNetworkPC::CNetworkPC() {}

// 0x5b3620 target: ??_GCBugstarNetwork@@UAEPAXI@Z
// (no body here: the symbol is the compiler's, from the header's inline dtor)
