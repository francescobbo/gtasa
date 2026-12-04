#pragma once
// CStreamedScripts: shared class of the units' copies CStreamedScripts_407, CStreamedScripts_46ab, CStreamedScripts_470, CStreamedScripts_475, CStreamedScripts_4759, CStreamedScripts_476, CStreamedScripts_47a, CStreamedScripts_47b, CStreamedScripts_5d2 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CStreamedScripts {
public:
    void Func_475e90();                            // 0x475e90 clears the entries (unit_4756df.cpp has it on its own copy)
    void Init();                                   // 0x475e50  (from unit_5cddb0.cpp)
    bool LoadStreamedScript(void* stream, int id); // 0x476040  (from Streaming.cpp)
    unsigned short FindByBase(char* base);         // 0x476130  (from unit_468550.cpp)
    char* StartNewStreamedScript(int index);       // 0x476090  (from unit_46f3a0.cpp)
    int RegisterScript(const char* name);          // 0x475eb0  (from unit_4756df.cpp)
    int FindByName(const char* name);              // 0x475ef0  (from unit_4756df.cpp)
    short Find(short id);                          // 0x476010  (from TheScripts.cpp)
    char pad_0[0xa44];                             // +0x0 82 entries of 0x20 (name +8), +0xa40 largest (unit_4756df.cpp)
    unsigned short m_count;                        // +0xa44 number of registered scripts
    char pad_a46[2];
};
typedef char CStreamedScripts_size_check[sizeof(CStreamedScripts) == 0xa48 || sizeof(void*) != 4 ? 1 : -1];
