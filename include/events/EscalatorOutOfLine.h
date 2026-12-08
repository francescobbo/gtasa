#pragma once
// Moved from src/Events/EventPedReactionOverrides.cpp (was Events/EventPedReactionOverrides.cpp) (no address in it). A view of CEventEscalator's
// dtor at 0x61bac0, which is a jump to the CEvent dtor (0x4b3770); the real class's dtor is the implicit one.
// The ctor 0x61ba80 is the real CEventEscalator::CEventEscalator (EventClasses.h).
class CEscalatorOutOfLine {
public:
    void Func_61bac0();                 // 0x61bac0 the CEventEscalator dtor: a jump to the CEvent dtor (0x4b3770)
};
