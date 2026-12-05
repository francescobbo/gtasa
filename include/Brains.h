#pragma once
// CBrains: shared class of the units' copies CBrains_4762, CBrains_47b, CBrains_65b (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
// gta-reversed calls this global (0xb08648, 70 records) CScriptsForBrains: names only, the layout is from the code.

// One record of the array (0x14 bytes). Names from gta-reversed tScriptForBrains; offsets from the code of
// 0x46f970 (+0x3, +0x4), 0x46f9a0 (+0x0, +0x2, +0x3, +0x4, +0x8) and 0x46fa20 (+0xc).
struct tScriptForBrains {
    short m_StreamedScriptIndex;         // +0x0: -1 when the record is free
    char m_TypeOfBrain;                  // +0x2
    char m_ObjectGroupingId;             // +0x3
    char m_IsBrainActive;                // +0x4: a byte (0x46f970 stores its argument as a byte)
    char pad_5[3];                       // +0x5
    float m_ObjectBrainActivationRadius; // +0x8: 5.0 unless the caller gives a positive value
    // +0xc: a name (AddNamed, FindBrainByName). The non-named Add stores two shorts here and at +0xe
    // (ped model index, percentage chance); one view only, see the note in src/Tasks/TaskTypes/unit_46f3a0.cpp.
    char m_ScriptName[8]; // +0xc
};
typedef char tScriptForBrains_size_check[sizeof(tScriptForBrains) == 0x14 ? 1 : -1];

class CBrains {
public:
    void SwitchAllObjectBrainsWithThisID(char objectGroupingId, char isBrainActive); // 0x46f970 (gta-reversed name, the behaviour matches)
    tScriptForBrains m_aScriptForBrains[70];                                         // +0x0: 70 records, 0x14 each
};
typedef char CBrains_size_check[sizeof(CBrains) == 0x578 || sizeof(void*) != 4 ? 1 : -1];
