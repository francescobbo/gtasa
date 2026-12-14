#pragma once
// Game logic statics (name: CGameLogic in the Android source).
class CGameLogic {
public:
    __declspec(noinline) static int IsCoopGameGoingOn(); // 0x444000 both player peds exist; the original calls it (not inlined)
};
