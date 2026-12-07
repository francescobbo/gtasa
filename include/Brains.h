#pragma once
struct CVector;
class CEntity;
class CPed;
class CObject;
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
    // +0xc, 8 bytes, two writers of the same record (both proved by their asm, same owner):
    // the named AddNewStreamedScriptBrainForCodeUse (0x46fa20) stores a name here; the unnamed
    // AddNewScriptBrain (0x46f9a0) stores two shorts here (+0xc, +0xe), not a name.
    union {
        char m_ScriptName[8]; // 0x46fa20
        struct {
            short m_PedModelOrPedGeneratorIndex; // +0xc: 0x46f9a0 (its a argument) (gta-reversed, by use)
            short m_PercentageChance; // +0xe: 0x46f9a0 (its b argument) (gta-reversed, by use)
            int field_10;             // +0x10: cleared by 0x46f930 (the second half of the 8 bytes)
        };
    };
};
typedef char tScriptForBrains_size_check[sizeof(tScriptForBrains) == 0x14 || sizeof(void*) != 4 ? 1 : -1];

class CBrains {
public:
    CBrains();                                         // 0x4706a0 (the static initializer of 0xb08648 jumps here)
    __declspec(noinline) void Func_46f930();           // 0x46f930 every record: id -1, types 0xff, active 1, radius 5.0
    void SwitchAllObjectBrainsWithThisID(char objectGroupingId, char isBrainActive); // 0x46f970 (gta-reversed name, the behaviour matches)
    // gta-reversed names (ScriptsForBrains.cpp), behaviour matches; the bodies are in src/Tasks/TaskTypes/unit_46f3a0.cpp
    void AddNewScriptBrain(short id, short a, short b, char c, char d, float t);  // 0x46f9a0
    void AddNewStreamedScriptBrainForCodeUse(short id, const char* name, char c); // 0x46fa20
    // more gta-reversed names (ScriptsForBrains.cpp), paired by behaviour; the bodies are in unit_46f3a0.cpp,
    // unit_4724f0.cpp and unit_4756df.cpp
    short GetIndexOfScriptBrainWithThisName(const char* name, char brainType);             // 0x46fa90
    void RequestAttractorScriptBrainWithThisName(const char* name);                        // 0x46fae0
    void MarkAttractorScriptBrainWithThisNameAsNoLongerNeeded(const char* name);           // 0x46fb40
    char HasAttractorScriptBrainWithThisNameLoaded(const char* name);                      // 0x46fb80
    void StartNewStreamedScriptBrain(unsigned char index, CEntity* entity, bool useAttractorInstantly); // 0x4706b0 (a ped or an object by the brain's type)
    void StartAttractorScriptBrainWithThisName(const char* name, CPed* ped, bool useAttractorInstantly); // 0x4707c0
    bool IsObjectWithinBrainActivationRange(CObject* object, CVector* point);                // 0x470800
    void StartOrRequestNewStreamedScriptBrain(unsigned char index, CEntity* entity, char brainType, char isFirstTime); // 0x4724f0
    void StartOrRequestNewStreamedScriptBrainWithThisName(const char* name, CEntity* entity, char brainType);         // 0x472630
    void CheckIfNewEntityNeedsScript(CEntity* entity, char brainType, int unused);           // 0x4756e0 (third argument not read)
    tScriptForBrains m_aScriptForBrains[70];                                      // +0x0: 70 records, 0x14 each
};
typedef char CBrains_size_check[sizeof(CBrains) == 0x578 || sizeof(void*) != 4 ? 1 : -1];
extern CBrains gBrains; // 0xb08648 keep extern: the class has a constructor, its initializer is not written yet
