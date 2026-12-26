#pragma once
class CEntity;
// One entry of the list of entities waiting for a script brain: gWaitingEntities, 0x96 entries of 8 bytes at 0xabf020.
// Name from behaviour: AddToWaitingForBrain / RemoveFromWaitingForBrain (Scripts/ScriptBrainsAndTaskHelpers.cpp).
struct CWaitingForBrain {
    CEntity* entity; // +0x0 registered with RegisterReference (0 when the entry is free)
    short brain;     // +0x4 the brain index (the low half of the second word; -1 when free)
    char pad_6[2];   // +0x6 not seen in the accesses of the three units
};
typedef char CWaitingForBrain_size_check[sizeof(CWaitingForBrain) == 8 || sizeof(void*) != 4 ? 1 : -1];
extern CWaitingForBrain gWaitingEntities[0x96]; // 0xabf020
