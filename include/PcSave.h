#pragma once
// C_PcSave: the save-file helper object at 0xca3da0. Name from gta-reversed (C_PcSave: GenerateGameFilename,
// PopulateSlotInfo, one error-code member at +0), behaviour matches: 0x636e90 builds "<prefix><slot + 1>.b",
// 0x636f30 scans the eight save files. Error codes: 4 open failed, 5 read failed, 6 close failed, 7 check failed,
// 11 write failed (set by 0x5ec730..0x5ecdb0).
class C_PcSave {
public:
    C_PcSave();
    void GenerateGameFilename(int slot, char* path); // 0x636e90 path = "<save prefix><slot + 1>.b" (this unused)
    void PopulateSlotInfo();                         // 0x636f30 scans the eight save files (this unused)
    int error;                                       // +0x0 error code
};

typedef char C_PcSave_size_check[sizeof(C_PcSave) == 4 || sizeof(void*) != 4 ? 1 : -1];

extern C_PcSave gPcSave; // 0xca3da0
