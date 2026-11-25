// units.txt row 0x5b58f0-0x5b5a57: CDummyObject (exe bring-up). Raw layout with the original vtable.
extern void* const gVtbl_CDummyObject_8b1cf4[]; // 0x8b1cf4
struct CDummy_5b5 {
    CDummy_5b5(); // 0x541e50
    char b[0x38];
};
struct CDummyObject_5b5 : CDummy_5b5 {
    CDummyObject_5b5();
};
// 0x5b58f0
CDummyObject_5b5::CDummyObject_5b5() { *(void* const**)b = gVtbl_CDummyObject_8b1cf4; }

struct CDummyDtor_5b5 {
    void Destroy(); // 0x541e70 (~CDummy)
};
void DummyDelete_5b5(void* p); // 0x541ff0
struct CDummyObjectDtor_5b5 {
    void* DeletingDtor(unsigned flags);
    void* const* vtbl;
};
// CDummyObject scalar deleting destructor
// 0x5b5a30
void* CDummyObjectDtor_5b5::DeletingDtor(unsigned flags) {
    vtbl = gVtbl_CDummyObject_8b1cf4;
    ((CDummyDtor_5b5*)this)->Destroy();
    if (flags & 1)
        DummyDelete_5b5(this);
    return this;
}
