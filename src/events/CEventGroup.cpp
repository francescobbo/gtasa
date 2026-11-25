// units.txt row 0x4b2a30-0x4b31b9: CEventGroup (RTTI, vtable 0x8a4500).
class CEventGroup {
public:
    CEventGroup(void* ped);
    void Flush(bool keepScriptCommand);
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

struct CEventV_4b2 {
    virtual void DeletingDtor(int flags);
    virtual int GetEventType();          // +0x4
};
struct CTaskV_4b2 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual int GetTaskType();           // +0x10
};
// deletes every event; optionally keeps the first type 0x20 event whose task is of type 0xf3
// 0x4b2a80
void CEventGroup::Flush(bool keep) {
    CEventV_4b2* kept = 0;
    if (keep)
        for (int i = 0; i < field_8; i++) {
            CEventV_4b2* e = (CEventV_4b2*)field_c[i];
            if (e->GetEventType() == 0x20) {
                CTaskV_4b2* t = *(CTaskV_4b2**)((char*)e + 0x10);
                if (t && t->GetTaskType() == 0xf3) {
                    kept = e;
                    field_c[i] = 0;
                    break;
                }
            }
        }
    for (int i = 0; i < field_8; i++) {
        if (field_c[i])
            ((CEventV_4b2*)field_c[i])->DeletingDtor(1);
        field_c[i] = 0;
    }
    field_8 = 0;
    if (kept) {
        field_c[0] = kept;
        field_8 = 1;
    }
}
