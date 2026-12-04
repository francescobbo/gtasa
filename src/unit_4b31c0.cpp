// Static initializers (and their globals) of unit 0x4b31c0, whose file is being split:
// temporary home, to be merged into the unit's file. Also CEventGlobalGroup (RTTI, vtable 0x8a4508).

// CEventGroup is defined out of line in Events/CEventGroup.cpp (0x4b2a30); this unit inlines its
// ctor (0x4b31c0), so the class is repeated here; the dtor stays out of line (one definition).
class CEventGroup {
public:
    CEventGroup() {}                    // own default ctor: the (ped) one is out of line in CEventGroup.cpp
    virtual ~CEventGroup();             // defined in Events/CEventGroup.cpp (its body, Flush(false), is inlined into 0x4b3190 / 0x4b3230 in the original)
    void Flush(bool keepScriptCommand); // 0x4b2a80
    void* field_4;                      // +0x4: the owning ped
    int field_8;                        // +0x8: event count
    void* field_c[16];                  // +0xc
};
class CEventGlobalGroup : public CEventGroup {
public:
    CEventGlobalGroup() {
        field_4 = 0;
        field_8 = 0;
        for (int i = 0; i < 16; i++)
            field_c[i] = 0;
    }
};
extern CEventGlobalGroup* g_b12714; // 0xb12714: created once by 0x4b31c0

// the global event group, created on first use
// 0x4b31c0
CEventGlobalGroup* GetEventGlobalGroup() {
    if (!g_b12714)
        g_b12714 = new CEventGlobalGroup;
    return g_b12714;
}

// 0x4b3230 target: ??_GCEventGlobalGroup@@UAEPAXI@Z

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_91584c; // 0x91584c
// 0x899a10 target: ??__Eg_b12710@@YAXXZ
float g_b12710 = g_91584c * 10.0; // 0xb12710
extern float g_91589c;            // 0x91589c
// 0x899a30 target: ??__Eg_b12718@@YAXXZ
float g_b12718 = g_91589c * 10.0; // 0xb12718
