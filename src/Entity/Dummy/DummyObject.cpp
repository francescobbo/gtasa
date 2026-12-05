// units.txt row 0x5b58f0-0x5b5a57: CDummyObject (exe bring-up). Layout: include/Placeable.h.
#include "Dummy.h"
#include "Brains.h"
#include "Object.h"
#include "IplPool.h"

// 0x5b58f0
CDummyObject::CDummyObject() {}

// CDummyObject scalar deleting destructor (CDummy::operator delete out of line)
// 0x5b5a30 target: ??_GCDummyObject@@UAEPAXI@Z

class CObject;
CObject* Func_5b9260(CDummyObject* d); // 0x5b9260 the object a dummy stands for (0 when none)
// 0x5b59b0
CObject* CDummyObject::Func_5b59b0() {
    m_flags |= 0x2000;
    CObject* o = Func_5b9260(this);
    m_flags &= ~0x2000;
    if (!o)
        return 0;
    gBrains.CheckIfNewEntityNeedsScript((char*)o, 1, 0);
    m_flags &= ~0x81;
    ((CEntity*)o)->m_lod = m_lod;
    m_lod = 0;
    return o;
}

// 0x5b5a00
// The slot's field 0x2f, or the field of a null pointer when the slot is free (sic: the original reads it that way).
unsigned char Func_5b5a00(int index) {
    CIplPool* p = gIplPool;
    CIplDef* d = p->flags[index].free ? 0 : &p->objects[index];
    return d->field_2f;
}

extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
extern void* gDraftVtable_8b1cf4[]; // 0x8b1cf4
void AddEntityToIplRange(int, int);   // 0x404da0

// Field offsets follow the original object layout.
class CEhBulkView_5b58f0 {
public:
    unsigned int* Func_5b5910(int param_2);
};

// 0x5b5910
unsigned int* CEhBulkView_5b58f0::Func_5b5910(int param_2) {
    unsigned int* param_1 = (unsigned int*)this;
    try {
        unsigned char bVar1;

        ((CDummy*)(param_1))->CDummy::CDummy();
        *param_1 = (uintptr_t)gDraftVtable_8b1cf4;
        ((CEntity*)((intptr_t)param_1))->CEntity::SetModelIndexNoCreate((int)((int)*(short*)(param_2 + 0x22)));
        if (*(int*)(param_2 + 0x18) != 0) {
            ((CEntity*)((int*)param_1))->AttachToRwObject((void*)(intptr_t)(*(int*)(param_2 + 0x18)), true);
        }
        ((CEntity*)(param_2))->DetachFromRwObject();
        bVar1 = *(unsigned char*)(param_2 + 0x2e);
        *(unsigned char*)((intptr_t)param_1 + 0x2e) = bVar1;
        *(unsigned char*)((intptr_t)param_1 + 0x2f) = *(unsigned char*)(param_2 + 0x2f);
        AddEntityToIplRange((int)((unsigned int)bVar1), (int)((intptr_t)param_1));
        return param_1;
    } catch (...) {
        gta_missing_at(0x889e98, "unwritten exception cleanup for 0x5b5910");
    }
}
