#pragma once
// CModelInfoAccelerator: a list of ushort model ids (0xa08c bytes, 20550 entries) saved on exit and
// loaded from a file (opened "rb"). Name and layout from gta-reversed (ModelInfoAccelerator.h: size 0x1c,
// BUFFER_SIZE 41100, m_szFilePath[20], field_1A "always false"); the offsets and the behaviour of the
// methods are proved by the asm of the placeholder's bodies in Models/ModelInfoClasses.cpp (0x4d0d40-0x4d0ec0).
class CModelInfoAccelerator {
public:
    void AddModelInfoId(unsigned short id); // 0x4d0d40
    bool GetModelInfoIdFile();              // 0x4d0e10 opens m_szFilePath, allocates and reads the ids
    void EndOfLoadPhase();                  // 0x4d0e70 writes the ids unless loaded, then frees them
    void SetName_4d0ec0(const char* name);  // 0x4d0ec0 copies the name, loads the file unless field_1A
    unsigned short* m_pIDs;                 // +0x0
    unsigned short m_nNumIDs;               // +0x4
    char m_szFilePath[0x14];                // +0x6
    bool field_1A;                          // +0x1a always false (gta-reversed)
    bool m_bFileRead;                       // +0x1b
};
typedef char CModelInfoAccelerator_size_check[sizeof(CModelInfoAccelerator) == 0x1c || sizeof(void*) != 4 ? 1 : -1];
