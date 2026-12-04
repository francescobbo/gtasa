// units.txt row 0x5b58f0-0x5b5a57: CDummyObject (exe bring-up). Layout: include/Placeable.h.
#include "Dummy.h"
#include "Object.h"
#include "IplDef.h"

// 0x5b58f0
CDummyObject::CDummyObject() {}

// CDummyObject scalar deleting destructor (CDummy::operator delete out of line)
// 0x5b5a30 target: ??_GCDummyObject@@UAEPAXI@Z

class CObject;
CObject* Func_5b9260(CDummyObject* d); // 0x5b9260 the object a dummy stands for (0 when none)
struct CScriptsForBrains_5b5 {
    void Func_4756e0(CEntity* e, char type, int a2); // 0x4756e0
};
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

// The IPL definition pool (gIplPool at 0x95bbbc): objects at +0, one free flag byte per slot at +4.
struct CIplPool_5b5a {
    CIplDef* objects;
    unsigned char* flags;
};
extern CIplPool_5b5a* gIplPool; // 0x95bbbc

// 0x5b5a00
// The slot's field 0x2f, or the field of a null pointer when the slot is free (sic: the original reads it that way).
unsigned char Func_5b5a00(int index) {
    CIplPool_5b5a* p = gIplPool;
    CIplDef* d = (p->flags[index] & 0x80) ? 0 : &p->objects[index];
    return d->field_2f;
}

class CEhBulkCall_541e50 {
public:
    unsigned int* Call(); // 0x541e50
};
class CEhBulkCall_543000 {
public:
    void Call(int); // 0x543000
};
class CEhBulkCall_5437b0 {
public:
    void Call(int, char); // 0x5437b0
};
class CEhBulkCall_543890 {
public:
    void Call(); // 0x543890
};
extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
extern void* gDraftVtable_8b1cf4[]; // 0x8b1cf4
void EhBulkCall_404da0(int, int);   // 0x404da0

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

        ((CEhBulkCall_541e50*)(param_1))->Call();
        *param_1 = (uintptr_t)gDraftVtable_8b1cf4;
        ((CEhBulkCall_543000*)((intptr_t)param_1))->Call((int)((int)*(short*)(param_2 + 0x22)));
        if (*(int*)(param_2 + 0x18) != 0) {
            ((CEhBulkCall_5437b0*)((int*)param_1))->Call((int)(*(int*)(param_2 + 0x18)), (char)('\x01'));
        }
        ((CEhBulkCall_543890*)(param_2))->Call();
        bVar1 = *(unsigned char*)(param_2 + 0x2e);
        *(unsigned char*)((intptr_t)param_1 + 0x2e) = bVar1;
        *(unsigned char*)((intptr_t)param_1 + 0x2f) = *(unsigned char*)(param_2 + 0x2f);
        EhBulkCall_404da0((int)((unsigned int)bVar1), (int)((intptr_t)param_1));
        return param_1;
    } catch (...) {
        gta_missing_at(0x889e98, "unwritten exception cleanup for 0x5b5910");
    }
}
