#pragma once
// CAESoundManager: shared class of the units' copies CAESoundManager_4e8, CAESoundManager_4ec, CAESoundManager_4f7, CAESoundManager_4fb, CAESoundManager_500, CAESoundManager_501, CAESoundManager_50e, CAESoundManager_513 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CAESoundManager {
public:
    short Func_4fb390(short slot);         // 0x4fb390  (from unit_4ec0a8.cpp)
    short Func_4fb460(short a, void* entity, void* b); // 0x4fb460 (nonzero: such a sound is playing)  (from unit_4ec0a8.cpp)
    void Func_4fbb90(short slot, char a1); // 0x4fbb90 (stops the slot's sounds)  (from unit_4ec0a8.cpp)
    void Func_4fbc00(void* entity, bool stopNow); // 0x4fbc00 (cancels the entity's sounds)  (from unit_4ec0a8.cpp)
    int Func_4fb3f0(short event, void* owner);   // 0x4fb3f0 sounds of this event and owner  (from unit_4f321f.cpp)
};
