// Static initializers (and their globals) of unit 0x4b31c0, whose file is being split:
// temporary home, to be merged into the unit's file. Also CEventGlobalGroup (RTTI, vtable 0x8a4508).

#include "events/EventGlobalGroup.h"

CEventGlobalGroup* gEventGlobalGroup; // 0xb12714 created once by 0x4b31c0
// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; the header is handlingMgr.h: static const GAME_ACCELERATION_CONST).
float gGameAccelerationConst_EventGlobalGroup1 = 0.0004f; // 0x91584c
// 0x899a10 target: ??__EgGameAccelerationConstX10_EventGlobalGroup1@@YAXXZ
float gGameAccelerationConstX10_EventGlobalGroup1 = gGameAccelerationConst_EventGlobalGroup1 * 10.0; // 0xb12710
float gGameAccelerationConst_EventGlobalGroup2 = 0.0004f; // 0x91589c
// 0x899a30 target: ??__EgGameAccelerationConstX10_EventGlobalGroup2@@YAXXZ
float gGameAccelerationConstX10_EventGlobalGroup2 = gGameAccelerationConst_EventGlobalGroup2 * 10.0; // 0xb12718

// This unit inlines the base destructor into 0x4b3230.
#ifndef GTA_PORT // the port keeps one body: CEventGroup.cpp
inline CEventGroup::~CEventGroup() { Flush(false); }
#endif

// the global event group, created on first use
// 0x4b31c0
CEventGlobalGroup* GetEventGlobalGroup() {
    if (!gEventGlobalGroup)
        gEventGlobalGroup = new CEventGlobalGroup;
    return gEventGlobalGroup;
}

// 0x4b3230 target: ??_GCEventGlobalGroup@@UAEPAXI@Z
