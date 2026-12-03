#pragma once
// Bank lookup and streaming request loader. Steam sizes from 0x4e3f40.
class CAEBankLoader {
public:
    void Destructor();                                           // 0x4ea780 (stands in for ~CAEBankLoader)
    void CalculateBankSlotsInfosOffsets();                       // 0x4ea810
    bool LoadBankLookupFile();                                   // 0x4ea840
    bool LoadSFXPakLookupFile();                                 // 0x4ea8f0
    void* GetBankLookup(unsigned short bank);                    // 0x4eae60
    bool LoadBankSlotFile();                                     // 0x4eb2b0
    void* field_0;  // +0x0 the bank slot records (0x12d4 each, LoadBankSlotFile)
    void* field_4;  // +0x4 the bank lookup table (12 bytes each, LoadBankLookupFile)
    void* field_8;  // +0x8 the pak lookup (52 bytes each, freed after use)
    char pad_c[0x14 - 0xc];
    char m_IsInitialised; // +0x14
    char pad_15[0x1c - 0x15];
    void* field_1c; // +0x1c the slots' sample memory (RwMalloc, RwFree'd by the destructor)
    void* field_20; // +0x20 the pak file slots
    char pad_24[0x66a - 0x24];
    short m_StreamingChannel; // +0x66a
};

class CAEMP3BankLoader : public CAEBankLoader {
public:
    CAEMP3BankLoader* Constructor();                             // 0x4ea760 (stands in for the ctor)
    void ResetRequests();                                        // 0x4ea7c0 (name inferred: inlined into Initialise in v1.0)
    int GetBankSlotBuffer(unsigned short slot, int* size);       // 0x4eaa80
    void Service();                                              // 0x4eaad0
    float GetSoundHeadroom(unsigned short sound, short slot);    // 0x4eae90
    bool IsSoundBankLoaded(unsigned short bank, short slot);     // 0x4eaed0
    bool GetSoundBankLoadingStatus(unsigned short bank, short slot); // 0x4eaf00 (a second copy of 0x4eaed0)
    void* GetSoundBuffer(unsigned short sound, short slot, int* size, short* rate); // 0x4eaf40
    int GetLoopOffset(unsigned short sound, short slot);         // 0x4eb050
    bool IsSoundLoaded(unsigned short bank, unsigned short sound, short slot); // 0x4eb080
    bool GetSoundLoadingStatus(unsigned short bank, unsigned short sound, short slot); // 0x4eb0d0 (a second copy of 0x4eb080)
    void UpdateVirtualChannels(short* ids, short* lengths, short* loops); // 0x4eb120
    void LoadSoundBank(unsigned short bank, short slot);         // 0x4eb3c0
    void LoadSound(unsigned short bank, unsigned short sound, short slot); // 0x4eb500
    bool Initialise();                                           // 0x4eb660
    ~CAEMP3BankLoader() { Destructor(); }
    char pad_66c[0x6e4 - 0x66c];
};


typedef char CAEMP3BankLoader_size_check[sizeof(CAEMP3BankLoader) == 0x6e4 || sizeof(void*) != 4 ? 1 : -1];
