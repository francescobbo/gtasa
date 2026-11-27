#pragma once
// the object at 0xcdb260 (real-time shadows: CPhysical's dtor hands it its shadow, +0x134).
// Placeholder name; src/unit_73eab0.cpp has 0x745190's body under a local name.
class CUnk_745190 {
public:
    void Func_745190(int shadow); // 0x745190
};
extern CUnk_745190 gRealTimeShadows; // 0xcdb260
