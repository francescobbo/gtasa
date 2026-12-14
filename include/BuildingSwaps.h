#pragma once
// Building swaps of the script engine (0xabc3a0): 25 entries of 3 words: building (pointer, 0 = free slot),
// model, old model. Shape from the units that index it (save/SaveGame.cpp, TheScripts); the record and field names
// are gta-reversed's tBuildingSwap (by behaviour).
class CEntity;
struct tBuildingSwap {
    CEntity* m_pBuilding;     // +0x0 0 = free slot
    unsigned m_nNewModelIndex; // +0x4 the model it was swapped to (0xffffffff when free)
    unsigned m_nOldModelIndex; // +0x8 the model to restore (0xffffffff when free)
};
typedef char tBuildingSwap_size_check[sizeof(tBuildingSwap) == 0xc || sizeof(void*) != 4 ? 1 : -1];
extern tBuildingSwap gBuildingSwapArray[25]; // 0xabc3a0 building swaps
