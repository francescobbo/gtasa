#pragma once
// CStreamedScripts: shared class of the units' copies CStreamedScripts_407, CStreamedScripts_46ab, CStreamedScripts_470, CStreamedScripts_475, CStreamedScripts_4759, CStreamedScripts_476, CStreamedScripts_47a, CStreamedScripts_47b, CStreamedScripts_5d2 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
// one streamed script (0x20 bytes), "Script streaming info" in Scripts/StreamedScripts.cpp: the name is at +8
// (RegisterScript, FindByName), the offset at +0x1c; field_0, field_4, field_6 are not named yet
struct CStreamedScriptInfo {
    char* m_StreamedScriptMemory;   // +0x0 the script's code (a uint8*; StartNewStreamedScript, FindByBase)
    char m_NumberOfUsers;    // +0x4
    char pad_5[0x1]; // +0x5
    short m_IndexUsedByScriptFile;   // +0x6
    char name[0x14]; // +0x8
    int m_SizeInBytes;    // +0x1c
};
typedef char CStreamedScriptInfo_size_check[sizeof(CStreamedScriptInfo) == 0x20 || sizeof(void*) != 4 ? 1 : -1];

// The streamed-script segment of the SCM image (read by 0x475f50): the largest external size, then a record
// per streamed script (0x1c bytes: the name, one int not read, the size in bytes). No pointers: file layout.
struct CStreamedScriptSegmentRecord {
    char name[0x14]; // +0x0
    int field_14;    // +0x14 not read
    int size;        // +0x18 -> m_SizeInBytes
};
struct CStreamedScriptSegment {
    int largest;     // +0x0 -> m_nLargestExternalSize
    int field_4;     // +0x4 not read
    CStreamedScriptSegmentRecord records[1]; // +0x8, m_count of them
};
struct CRunningScript;
class CStreamedScripts {
public:
    void ReInitialise();                            // 0x475e90 clears the entries' byte +4 (defined in Scripts/StreamedScripts.cpp)
    int Func_475f40(const char* name);             // 0x475f40 tail jump to FindByName (same this and argument)
    char* GetName(unsigned short index);           // 0x476110 entries[index].name (name behaviour; 0x20 stride, name at +8)
    int Init();                                    // 0x475e50 clears the 82 entries and the count (returns 0; from FileLoader.cpp)
    char* Func_475840(int a0);                     // 0x475840 entries[a0].field_0
    bool LoadStreamedScript(void* stream, int id); // 0x476040  (from Streaming.cpp)
    int FindByBase(char* base);                    // 0x476130  (from Scripts/RunningScript.cpp)
    CRunningScript* StartNewStreamedScript(int index);       // 0x476090  (from Scripts/ScriptBrainsAndTaskHelpers.cpp)
    int RegisterScript(const char* name);          // 0x475eb0  (from Scripts/StreamedScripts.cpp)
    int FindByName(const char* name);              // 0x475ef0  (from Scripts/StreamedScripts.cpp)
    void ReadStreamedScriptData();                 // 0x475f50 (from Scripts/StreamedScripts.cpp)
    void Remove(int index);                       // 0x4760e0 (the entry's buffer freed)
    short Find(short id);                          // 0x476010  (from TheScripts.cpp)
    CStreamedScriptInfo entries[82];               // +0x0
    int m_nLargestExternalSize;                                 // +0xa40 "largest" (Scripts/StreamedScripts.cpp comment)
    unsigned short m_count;                        // +0xa44 number of registered scripts
    char pad_a46[2];
};
typedef char CStreamedScripts_size_check[sizeof(CStreamedScripts) == 0xa48 || sizeof(void*) != 4 ? 1 : -1];
extern CStreamedScripts gStreamedScripts; // 0xabf4d0 (defined in TheScripts.cpp)

// declared for the units that call them (tools/declhome.py --move)
class CObject;
void InitScriptPairs();                             // 0x476180
void ResetCommandState();                      // 0x475b50
void SetObjectLod(int a, int b); // 0x476250
