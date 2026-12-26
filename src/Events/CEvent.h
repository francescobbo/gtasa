#pragma once

// declared for the units that call them (tools/declhome.py --move)
struct CDelayedEvent;
struct CDelayedGroupEvent;
extern float gHearingRangeOverride;                 // 0x9158a4
void FlushInformFriendsEvents();                        // 0x4b3a70
void FlushInformGroupEvents();                        // 0x4b3c00
void Func_4b3ac0();                 // 0x4b3ac0
void Func_4ba430();                                 // 0x4ba430
void Func_4ba560();                                 // 0x4ba560
void Func_4ba570();                 // 0x4ba570
bool Func_4bacc0(CEntity* building); // 0x4bacc0

// declared for the units that call them (tools/declhome.py --move)
struct CDelayedEvent;
struct CDelayedGroupEvent;
extern CDelayedEvent gDelayedEvents[8]; // 0xb12728 scripted ped events: ped, event, time
extern CDelayedGroupEvent gDelayedGroupEvents[8]; // 0xb12788 scripted vehicle events: ped, group, event, time
