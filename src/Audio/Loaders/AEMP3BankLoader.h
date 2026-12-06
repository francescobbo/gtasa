#pragma once
// Bank lookup and streaming request loader. Steam sizes from 0x4e3f40.
// Disk formats and request records proved by the loader's 12/0x12c4/0x12d4/0x20 strides.
struct tAEBankLookupEntry {
    unsigned char PakID; // +0x0
    char pad_1[3];
    unsigned Offset; // +0x4
    unsigned Size;   // +0x8, sample bytes following the bank header
};
struct tAESoundBankSample {
    int Offset;                // +0x0, byte offset into the bank's sample data
    int LoopOffset;            // +0x4, samples; -1 means no loop
    unsigned short SampleRate; // +0x8
    short Headroom;            // +0xa, hundredths of a dB
};
struct tAESoundBankHeader {
    short NumSounds; // +0x0
    char pad_2[2];
    tAESoundBankSample Sounds[400]; // +0x4
};
struct tAEBankSlot {
    int BufferOffset; // +0x0
    int BufferSize;   // +0x4
    char field_8[8];
    short BankID;                   // +0x10
    short NumSounds;                // +0x12; -1 for a single-sound load
    tAESoundBankSample Sounds[400]; // +0x14
};
struct tAESFXPakName {
    char Name[52];
};
struct tAEBankLoadRequest {
    tAEBankSlot* BankSlot; // +0x0
    unsigned StreamOffset; // +0x4
    unsigned Size;         // +0x8
    char* Data;            // +0xc, sector buffer plus the unaligned file offset
    char* Buffer;          // +0x10, original allocation to free
    int Status;            // +0x14: idle / header requested / header ready / sample requested
    short BankID;          // +0x18
    short SlotID;          // +0x1a
    short SoundID;         // +0x1c; -1 for the whole bank
    unsigned char PakID;   // +0x1e
    char pad_1f;
};
typedef char tAEBankLookupEntry_size_check[sizeof(tAEBankLookupEntry) == 12 || sizeof(void*) != 4 ? 1 : -1];
typedef char tAESoundBankSample_size_check[sizeof(tAESoundBankSample) == 12 || sizeof(void*) != 4 ? 1 : -1];
typedef char tAESoundBankHeader_size_check[sizeof(tAESoundBankHeader) == 0x12c4 || sizeof(void*) != 4 ? 1 : -1];
typedef char tAEBankSlot_size_check[sizeof(tAEBankSlot) == 0x12d4 || sizeof(void*) != 4 ? 1 : -1];
typedef char tAEBankLoadRequest_size_check[sizeof(tAEBankLoadRequest) == 0x20 || sizeof(void*) != 4 ? 1 : -1];

class CAEBankLoader {
public:
    ~CAEBankLoader();                         // 0x4ea780
    void CalculateBankSlotsInfosOffsets();    // 0x4ea810
    bool LoadBankLookupFile();                // 0x4ea840
    bool LoadSFXPakLookupFile();              // 0x4ea8f0
    void* GetBankLookup(unsigned short bank); // 0x4eae60
    bool LoadBankSlotFile();                  // 0x4eb2b0
    tAEBankSlot* m_BankSlots;                 // +0x0
    tAEBankLookupEntry* m_BankLookup;         // +0x4
    tAESFXPakName* m_PakNames;                // +0x8, freed after opening the file slots
    short m_NumBankSlots;                     // +0xc
    short m_NumBanks;                         // +0xe
    short m_NumPaks;                          // +0x10
    char pad_12[2];
    char m_IsInitialised; // +0x14
    char pad_15[3];
    int m_BankBufferSize;     // +0x18
    char* m_BankBuffer;       // +0x1c
    unsigned* m_PakFileSlots; // +0x20, file-slot bits ORed with sector indices
};

class CAEMP3BankLoader : public CAEBankLoader {
public:
    CAEMP3BankLoader();                                                                // 0x4ea760
    void ResetRequests();                                                              // 0x4ea7c0 (name inferred: inlined into Initialise in v1.0)
    char* GetBankSlotBuffer(unsigned short slot, int* size);                           // 0x4eaa80
    void Service();                                                                    // 0x4eaad0
    float GetSoundHeadroom(unsigned short sound, short slot);                          // 0x4eae90
    bool IsSoundBankLoaded(unsigned short bank, short slot);                           // 0x4eaed0
    bool GetSoundBankLoadingStatus(unsigned short bank, short slot);                   // 0x4eaf00 (a second copy of 0x4eaed0)
    void* GetSoundBuffer(unsigned short sound, short slot, int* size, short* rate);    // 0x4eaf40
    int GetLoopOffset(unsigned short sound, short slot);                               // 0x4eb050
    bool IsSoundLoaded(unsigned short bank, unsigned short sound, short slot);         // 0x4eb080
    bool GetSoundLoadingStatus(unsigned short bank, unsigned short sound, short slot); // 0x4eb0d0 (a second copy of 0x4eb080)
    void UpdateVirtualChannels(short* ids, short* lengths, short* loops);              // 0x4eb120
    void LoadSoundBank(unsigned short bank, short slot);                               // 0x4eb3c0
    void LoadSound(unsigned short bank, unsigned short sound, short slot);             // 0x4eb500
    bool Initialise();                                                                 // 0x4eb660
    ~CAEMP3BankLoader() {}
    tAEBankLoadRequest m_Requests[50]; // +0x24
    short m_RequestToService;          // +0x664
    short m_NumRequests;               // +0x666
    short m_NextRequest;               // +0x668
    short m_StreamingChannel;          // +0x66a
    short m_SingleSoundIDs[60];        // +0x66c, one per bank slot
};

typedef char CAEMP3BankLoader_size_check[sizeof(CAEMP3BankLoader) == 0x6e4 || sizeof(void*) != 4 ? 1 : -1];
typedef char CAEBankLoader_size_check[sizeof(CAEBankLoader) == 0x24 || sizeof(void*) != 4 ? 1 : -1];
