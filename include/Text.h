#pragma once
// CText: shared class of the units' copies CText_43b, CText_43e, CText_43f, CText_445, CText_44a6, CText_44d, CText_45b, CText_460, CText_46c, CText_46e2, CText_492, CText_4a2, CText_4f5, CText_53d, CText_56f, CText_57a, CText_593ec0, CText_5cc, CText_636f30, CText_661, CText_a19, CText_b3, CText_c7, CText_d10, CText_f, CText_la (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
#include <stdio.h>
#include <string.h>
// Text tables (paired by layout and behaviour, not by address).
// TKEY: 8-byte entries (offset into TDAT, made absolute after loading; hash).
struct CKeyArray {
    struct Key {
        char* offset; // a file offset into TDAT until Load/Update adds the block's address (then a text pointer)
        unsigned hash;
    };
    ~CKeyArray(); // 0x6cd970
    bool Load(unsigned size, FILE* f, int* offset, bool skipRead); // 0x6cce50
    void Update(uintptr_t base); // uintptr_t: unsigned int on MSVC x86 (same code), a whole pointer on 64-bit
    Key* BinarySearch(unsigned hash, Key* entries, short lo, short hi);
    char* Search(const char* key, bool* found); // 0x6cd9d0
    void Unload();                              // 0x6ccee0
    Key* m_data;                                // +0x0
    unsigned m_size;                            // +0x4
};
#ifdef GTA_PORT
#include <string.h>
// The file's keys are 8 bytes (TDAT offset, hash); Key holds a pointer, 16 bytes on 64-bit. The buffer gets
// sizeof(Key) per key and the keys are widened in place, last first. Not in the original (Key is 8 bytes there).
static inline void PortWidenKeys(CKeyArray::Key* keys, unsigned n) {
    const unsigned char* b = (const unsigned char*)keys;
    for (unsigned i = n; i-- > 0;) {
        unsigned off, hash;
        memcpy(&off, b + i * 8, 4);
        memcpy(&hash, b + i * 8 + 4, 4);
        keys[i].offset = (char*)(uintptr_t)off;
        keys[i].hash = hash;
    }
}
#define PORT_KEY_BYTES sizeof(CKeyArray::Key)
#else
#define PORT_KEY_BYTES 8
#endif
// TDAT: the raw text block.
struct CData {
    ~CData(); // 0x6cd9a0
    bool Load(unsigned size, FILE* f, int* offset, bool skipRead); // 0x6ccf90
    void Unload();   // 0x6cd000
    char* m_data;    // +0x0
    unsigned m_size; // +0x4
};
// TABL: 12-byte entries (8-char name, file offset), count at +0x960 (room for 200).
struct CMissionTextOffsets {
    void Load(unsigned size, FILE* f, int* offset, int unused);
    struct Entry {
        char name[8];
        int offset;
    };
    Entry m_offsets[200];  // +0x0
    unsigned short m_size; // +0x960
};
extern char gMissingText[0x19]; // 0xca7a00 returned for unknown keys (zeroed by CText::CText, which the original inlines at 0x89c540)
// the text tables (global at 0x949960; was CClass_949960 in Text.cpp)
class CText {
public:
    char* Get(const char* key);                  // 0x6cda20  (from Cheats.cpp)
    void LoadMissionText(const char* name);      // 0x6cd5a0  (from TheScripts.cpp)
    void GetNameOfLoadedMissionText(char* out);  // 0x6cd580  (from menu/MenuMgr.cpp)
    void Load(bool keepMissionPack);             // 0x6cdba0  (from menu/MenuMgr.cpp)
    void Unload(bool keepMissionPack);           // 0x6cd8f0  (from Win32Platform.cpp)
    unsigned char GetUpperCase(unsigned char c); // 0x6cd0f0 c in upper case for the language (+0x20)
    void LoadMissionPackText();                  // 0x6cd370 the mission pack's TEXT.GXT into the second pair
    // inlined into the static initializer 0x89c540; the compiler folds its constant stores into gText's .data
    // (m_nLangCode = 'e' at 0x949980), so the zeroing is a loop to stay code (gMissingText is only declared here,
    // so its memset stays)
    CText() {
        m_nLangCode = 'e';
        for (int i = 0; i < 8; i++)
            m_szMissionName[i] = 0;
        memset(gMissingText, 0, 0x19);
    }
    ~CText();                                    // 0x6cdb40: the members' destructors (reverse order)
    CKeyArray m_MainKeyArray;                    // +0x0
    CData m_MainText;                            // +0x8
    CKeyArray m_MissionKeyArray;                 // +0x10
    CData m_MissionText;                         // +0x18
    unsigned char m_nLangCode;                   // +0x20 'e', 'f', 'g', 'i' or 's'
    // +0x21..+0x24 (behaviour agrees):
    bool m_bIsMissionTextOffsetsLoaded;       // +0x21: TABL chunk read
    bool m_bCdErrorLoaded;                    // +0x22: set after cdError is filled
    bool m_bIsMissionPackLoaded;              // +0x23: second pair holds mission text
    char m_szMissionName[8];                  // +0x24
    char m_szCdErrorText[0x100];              // +0x2c: "CDERROR" text, converted
    CMissionTextOffsets m_MissionTextOffsets; // +0x12c
};

extern CText gText; // 0x949960
void Func_6ccd40(char* text, int time, unsigned short style); // 0x6ccd40
void Func_6cc080(const char* text, int time, unsigned short style, int n1, int n2, int n3, int n4, int n5, int n6); // 0x6cc080

// declared for the units that call them (tools/declhome.py --move)
extern char gGxtBuf2[552]; // 0xca7a20
void AddToBrief(const char* text, int n1, int n2, int n3, int n4, int n5, int n6, const char* s); // 0x6cb890
void ClearPrints(bool keep);                                                   // 0x6cb810
void ClearPrintsAndBriefs(bool keep); // 0x6cc7a0
void Func_6cbfa0(const char* text, int time, unsigned short style, int n1, int n2, int n3, int n4, int n5, int n6,
                 char flag);                                          // 0x6cbfa0
void Func_6cc460(const char* text);                                                               // 0x6cc460
void Func_6cc760(int g);                                              // 0x6cc760
void Func_6cc840();                 // 0x6cc840
void GxtCopy(char* out, const char* in); // 0x6cd2e0 GXT string copy
unsigned short GxtStrlen(const char* s);                                    // 0x6cb670
char* GxtToAnsi(const char* text, unsigned char skip);                            // 0x6cd190
void InitMessages();                        // 0x6cc7e0
void InsertString(char* s, const char* sub); // 0x6cbb40 the string inserted into s
void RemoveBigMessage(char* text);                                                                              // 0x6cc5e0 big message of this text removed
void ShowBigMessage(char* text, int time, short flags, const char* str, char brief);                          // 0x6cc390 big message (key text, string)
