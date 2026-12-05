#pragma once
// Moved from src/Events/unit_61b1d0.cpp under its current name (no address in it). A view: CEventEscalator's ctor is
// inline in EventClasses.h, so the out-of-line copy at 0x61ba80 cannot come from the real class without losing its MATCH.
extern char gDraftVtable_8b7a0c[]; // 0x8b7a0c
class CEscalatorOutOfLine {
public:
    CEscalatorOutOfLine* Func_61ba80(); // 0x61ba80 the CEvent ctor, then the CEventEscalator vtable store
    void Func_61bac0();                 // 0x61bac0 the CEventEscalator dtor: a jump to the CEvent dtor (0x4b3770)
};
