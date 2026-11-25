// units.txt row 0x4b2a30-0x4b31b9: CEventGroup (RTTI, vtable 0x8a4500).
class CEventGroup {
public:
    CEventGroup(void* ped);
    virtual ~CEventGroup(); // 0x4b3190 (scalar deleting dtor in the vtable)
    void* field_4;          // +0x4: the owning ped (CPedIntelligence 0x6236b0 passes it)
    int field_8;            // +0x8: event count
    void* field_c[16];      // +0xc
};

// 0x4b2a30
CEventGroup::CEventGroup(void* ped) : field_4(ped), field_8(0) {
    for (int i = 0; i < 16; i++)
        field_c[i] = 0;
}
