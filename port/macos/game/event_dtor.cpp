// macOS / Linux port: the out-of-line CEvent dtor (0x4b3770), complete-object variant. Units that define
// CEVENT_DTOR_OUT_OF_LINE call it, as the original does; on x86 the exe build maps it by address
// (src/Events/unit_4b3370.cpp, `target: ??1CEvent@@UAE@XZ`) and no unit has its body. Mach-O happened to link it to
// a weak inline copy; ELF emits none. Only the symbol is given here: defining the dtor out of line would make it the
// key function and move CEvent's vtable into this file.
#include "Event.h"

#ifndef __APPLE__  // Mach-O: the weak inline copy (this file would emit one too)
extern "C" void port_CEventD1(CEvent* e) __asm__(PORT_ASM_NAME("_ZN6CEventD1Ev"));
void port_CEventD1(CEvent* e) { e->CEvent::~CEvent(); }
#endif
