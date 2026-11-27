// units.txt row 0x5b58f0-0x5b5a57: CDummyObject (exe bring-up). Layout: include/Placeable.h.
#include "Dummy.h"
#include "Object.h"

// 0x5b58f0
CDummyObject::CDummyObject() {}

// CDummyObject scalar deleting destructor (CDummy::operator delete out of line)
// 0x5b5a30 target: ??_GCDummyObject@@UAEPAXI@Z

class CObject;
CObject* Func_5b9260(CDummyObject* d); // 0x5b9260 the object a dummy stands for (0 when none)
struct CScriptsForBrains_5b5 { void Func_4756e0(CEntity* e, char type, int a2); }; // 0x4756e0
extern CScriptsForBrains_5b5 gBrains; // 0xb08648
// 0x5b59b0
CObject* CDummyObject::Func_5b59b0() {
    m_flags |= 0x2000;
    CObject* o = Func_5b9260(this);
    m_flags &= ~0x2000;
    if (!o)
        return 0;
    gBrains.Func_4756e0((CEntity*)o, 1, 0);
    m_flags &= ~0x81;
    ((CEntity*)o)->m_lod = m_lod;
    m_lod = 0;
    return o;
}
