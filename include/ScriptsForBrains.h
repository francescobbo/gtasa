#pragma once
// CScriptsForBrains: shared class of the units' copies CScriptsForBrains_472, CScriptsForBrains_5b5 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CScriptsForBrains {
public:
};

struct CVec_472;
struct CScriptsForBrains_472 {
    short FindBrainByName(const char* name, char type);                          // 0x46fa90
    void RequestBrainByName(const char* name);                                   // 0x46fae0
    char IsBrainLoadedByName(const char* name);                                  // 0x46fb80
    void StartPedBrainByName(const char* name, char* ped, bool b);               // 0x4707c0
    void StartNewStreamedScriptBrain(unsigned char brain, char* entity, bool b); // 0x4706b0
    bool IsWithinActivationRange(char* entity, CVec_472* playerPos);             // 0x470800
    void StartBrainByName(const char* name, char* entity, char type);            // 0x472630
    void StartBrain(unsigned char brain, char* entity, char type, char check);   // 0x4724f0
};
