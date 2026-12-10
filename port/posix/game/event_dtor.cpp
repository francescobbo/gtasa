// macOS / Linux port: the out-of-line CEvent dtor (0x4b3770), complete-object variant. Units that define
// CEVENT_DTOR_OUT_OF_LINE call it, as the original does; on x86 the exe build maps it by address
// (src/Events/CEvent.cpp, `target: ??1CEvent@@UAE@XZ`) and no unit has its body. Mach-O happened to link it to
// a weak inline copy; ELF emits none. Only the symbol is given here: defining the dtor out of line would make it the
// key function and move CEvent's vtable into this file.
#include "Event.h"

#ifndef __APPLE__  // Mach-O: the weak inline copy (this file would emit one too)
extern "C" void port_CEventD1(CEvent* e) __asm__(PORT_ASM_NAME("_ZN6CEventD1Ev"));
void port_CEventD1(CEvent* e) { e->CEvent::~CEvent(); }
#endif

// Same gap for the other out-of-line ctors/dtors the original calls by address (ELF emits no weak inline copy).
#ifndef __APPLE__
#include "EventEditableResponse.h"
#include "tasks/TaskComplexClasses.h"
extern "C" void port_CEventC1(CEvent* e) __asm__(PORT_ASM_NAME("_ZN6CEventC2Ev"));
void port_CEventC1(CEvent* e) { e->field_4 = 0; e->field_8 = false; }  // the vtable store is the derived ctor's next step
extern "C" void port_CEERD1(CEventEditableResponse* e) __asm__(PORT_ASM_NAME("_ZN22CEventEditableResponseD2Ev"));
void port_CEERD1(CEventEditableResponse* e) { e->CEventEditableResponse::~CEventEditableResponse(); }
extern "C" void port_CTCJD1(CTaskComplexJump* e) __asm__(PORT_ASM_NAME("_ZN16CTaskComplexJumpD2Ev"));
void port_CTCJD1(CTaskComplexJump* e) { e->CTaskComplexJump::~CTaskComplexJump(); }
extern "C" void port_CTCUCFSAD1(CTaskComplexUseClosestFreeScriptedAttractor* e)
    __asm__(PORT_ASM_NAME("_ZN43CTaskComplexUseClosestFreeScriptedAttractorD2Ev"));
void port_CTCUCFSAD1(CTaskComplexUseClosestFreeScriptedAttractor* e) { e->CTaskComplexUseClosestFreeScriptedAttractor::~CTaskComplexUseClosestFreeScriptedAttractor(); }
#endif
