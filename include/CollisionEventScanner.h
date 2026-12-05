#pragma once
class CPed;
class CEventGroup;
// The ped intelligence's collision event scanner (CPedIntelligence +0x260, one byte). Name from gta-reversed
// (CCollisionEventScanner), same behaviour: the ped's last collision (+0xd8 impulse, +0xdc entity, +0xe0 normal, +0xec point,
// +0xf8 piece) turned into collision / damage events, then a player's rumble with a sound event.
class CCollisionEventScanner {
public:
    void ScanForCollisionEvents(CPed* ped, CEventGroup* events); // 0x620a50
    char busy;                                                   // +0x0 (cleared at the end; set by the ped's collision code)
};
typedef char CCollisionEventScanner_size_check[sizeof(CCollisionEventScanner) == 0x1 || sizeof(void*) != 4 ? 1 : -1];
