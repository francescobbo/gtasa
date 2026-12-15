#include "AEAudioPlatform.h"
// Sound-bank lookup tables, sample storage, and the asynchronous request ring.
// Original object boundaries remain provisional.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "AEMP3BankLoader.h"
#include "AEAudioUtility.h"
// 0x4ea760
CAEMP3BankLoader::CAEMP3BankLoader() {
    m_IsInitialised = 0;
    m_StreamingChannel = 4;
}

int OpenFileSlot(const char* name, int unused); // 0x4068d0

// 0x4ea780
CAEBankLoader::~CAEBankLoader() {
    if (m_IsInitialised) {
        operator delete(m_BankSlots);
        RwFree(m_BankBuffer);
        operator delete(m_BankLookup);
        operator delete(m_PakFileSlots);
    }
}

// 0x4ea7c0
void CAEMP3BankLoader::ResetRequests() {
    for (int i = 0; i < 50; i++) {
        tAEBankLoadRequest& request = m_Requests[i];
        request.BankID = -1;
        request.SlotID = -1;
        request.SoundID = -1;
        request.BankSlot = 0;
        request.Status = 0;
    }
    // matching: three short stores (merged late into dword+word) keep the zero out of esi
    m_RequestToService = 0;
    m_NumRequests = 0;
    m_NextRequest = 0;
}

// bank slot offsets: each slot starts where the previous one ends
// 0x4ea810
void CAEBankLoader::CalculateBankSlotsInfosOffsets() {
    int offset = 0;
    for (int i = 0; i < m_NumBankSlots; i++) {
        m_BankSlots[i].BufferOffset = offset;
        offset += m_BankSlots[i].BufferSize;
    }
}

// AUDIO\CONFIG\BANKLKUP.DAT: 12-byte entries
// 0x4ea840
bool CAEBankLoader::LoadBankLookupFile() {
    FILE* f = FileOpen("AUDIO\\CONFIG\\BANKLKUP.DAT", "rb");
    if ((intptr_t)f <= 0)
        return false;
    int size = FileGetSize(f);
    if (!size) {
        FileClose(f);
        return false;
    }
    m_NumBanks = (short)((unsigned)size / 12);
    m_BankLookup = new tAEBankLookupEntry[m_NumBanks];
    if (size != FileRead(f, m_BankLookup, size)) {
        operator delete(m_BankLookup);
        m_BankLookup = 0;
        FileClose(f);
        return false;
    }
    FileClose(f);
    return true;
}

// AUDIO\CONFIG\PAKFILES.DAT: 52-byte names, each opened from AUDIO\SFX\ as a file slot
// 0x4ea8f0
bool CAEBankLoader::LoadSFXPakLookupFile() {
    FILE* f = FileOpen("AUDIO\\CONFIG\\PAKFILES.DAT", "rb");
    if ((intptr_t)f <= 0)
        return false;
    int size = FileGetSize(f);
    if (!size) {
        FileClose(f);
        return false;
    }
    m_NumPaks = (short)((unsigned)size / 52);
    m_PakNames = new tAESFXPakName[m_NumPaks];
    int got = FileRead(f, m_PakNames, size);
    FileClose(f);
    if (size != got) {
        operator delete(m_PakNames);
        m_PakNames = 0;
        return false;
    }
    m_PakFileSlots = new unsigned[m_NumPaks];
    for (int i = 0; i < m_NumPaks; i++) {
        char path[0x80];
        strcpy(path, "AUDIO\\SFX\\");
        strcat(path, m_PakNames[i].Name);
        m_PakFileSlots[i] = OpenFileSlot(path, 0);
    }
    operator delete(m_PakNames);
    m_PakNames = 0;
    return true;
}

unsigned CdStreamGetStatus(int ch);                          // 0x406460
int ReadSectors(int ch, void* buf, unsigned pos, int count); // 0x406af0
// the bank load requests: state 1 reads the bank's header sectors (or the sound's 4 sectors),
// state 2 copies the header (a whole bank: also its data) into the slot, state 3 (single sound)
// copies the sound's data
// 0x4eaad0
void CAEMP3BankLoader::Service() {
    for (int i = 0; i < 0x32; i++) {
        tAEBankLoadRequest& request = m_Requests[i];
        int& state = request.Status;
        short& bank = request.BankID;
        short& slot = request.SlotID;
        short& sound = request.SoundID;
        switch (state) {
            case 1:
                if (!CdStreamGetStatus(this->m_StreamingChannel)) {
                    int sectors = sound == -1 ? ((request.Size + sizeof(tAESoundBankHeader)) >> 11) + 2 : 4;
                    unsigned off = request.StreamOffset;
                    char* buf = (char*)RwMalloc(sectors << 11, 0);
                    request.Data = buf + request.StreamOffset - (off >> 11) * 0x800;
                    request.Buffer = buf;
                    ReadSectors(this->m_StreamingChannel, buf, off >> 11 | m_PakFileSlots[request.PakID], sectors);
                    state = 2;
                }
                break;
            case 2:
                if (!CdStreamGetStatus(this->m_StreamingChannel)) {
                    tAEBankSlot& bankSlot = m_BankSlots[slot];
                    if (sound == -1) {
                        memcpy(m_BankBuffer + request.BankSlot->BufferOffset, request.Data + sizeof(tAESoundBankHeader), request.Size);
                        memcpy(bankSlot.Sounds, request.Data + 4, 0x12c0);
                        bankSlot.BankID = bank;
                        bankSlot.NumSounds = ((tAESoundBankHeader*)request.Data)->NumSounds;
                        m_SingleSoundIDs[slot] = -1;
                        RwFree(request.Buffer);
                        bank = -1;
                        slot = -1;
                        sound = -1;
                        request.Data = 0;
                        state = 0;
                        m_NumRequests--;
                    } else {
                        memcpy(bankSlot.Sounds, request.Data + 4, 0x12c0);
                        bankSlot.BankID = -1;
                        bankSlot.NumSounds = -1;
                        m_SingleSoundIDs[slot] = -1;
                        tAESoundBankHeader* header = (tAESoundBankHeader*)request.Data;
                        int s = sound;
                        int end = s < header->NumSounds - 1 ? header->Sounds[s + 1].Offset : m_BankLookup[bank].Size;
                        unsigned size = end - header->Sounds[s].Offset;
                        int sectors = (size >> 11) + 2;
                        request.Size = size;
                        request.StreamOffset = request.StreamOffset + header->Sounds[s].Offset + sizeof(tAESoundBankHeader);
                        unsigned off = request.StreamOffset;
                        RwFree(request.Buffer);
                        char* buf = (char*)RwMalloc(sectors * 0x800, 0);
                        request.Data = buf + request.StreamOffset - (off >> 11) * 0x800;
                        request.Buffer = buf;
                        ReadSectors(this->m_StreamingChannel, buf, off >> 11 | m_PakFileSlots[request.PakID], sectors);
                        state = 3;
                    }
                }
                break;
            case 3:
                if (!CdStreamGetStatus(this->m_StreamingChannel) && sound != -1) {
                    tAEBankSlot& bankSlot = m_BankSlots[slot];
                    memcpy(m_BankBuffer + request.BankSlot->BufferOffset, request.Data, request.Size);
                    bankSlot.BankID = bank;
                    bankSlot.Sounds[sound].Offset = 0;
                    bankSlot.Sounds[(sound + 1) % 400].Offset = request.Size;
                    m_SingleSoundIDs[slot] = sound;
                    RwFree(request.Buffer);
                    bank = -1;
                    slot = -1;
                    sound = -1;
                    request.Data = 0;
                    state = 0;
                    m_NumRequests--;
                    if (m_RequestToService == i)
                        m_RequestToService = (short)((m_RequestToService + 1) % 0x32);
                }
                break;
        }
    }
}

// the sound's volume offset (slot sound entry +0xa, a short in 1/100 dB)
// 0x4eae90
float CAEMP3BankLoader::GetSoundHeadroom(unsigned short sound, short slot) {
    if (!m_IsInitialised)
        return 0.0f;
    return (float)m_BankSlots[slot].Sounds[sound].Headroom / 100.0f;
}

// is this bank loaded in this slot (slot +0x10)?
// 0x4eaed0
bool CAEMP3BankLoader::IsSoundBankLoaded(unsigned short bank, short slot) {
    if (!m_IsInitialised)
        return false;
    return m_BankSlots[slot].BankID == bank ? true : false;
}

// 0x4eaf00
bool CAEMP3BankLoader::GetSoundBankLoadingStatus(unsigned short bank, short slot) {
    if (!m_IsInitialised)
        return false;
    return IsSoundBankLoaded(bank, slot) ? true : false;
}

// the sound's data in the slot (its size in *size, its sample rate in *rate), 0 when not loaded
// 0x4eaf40
void* CAEMP3BankLoader::GetSoundBuffer(unsigned short sound, short slot, int* size, short* rate) {
    if (!m_IsInitialised)
        return 0;
    if (m_BankSlots[slot].BankID == -1)
        return 0;
    short n = m_BankSlots[slot].NumSounds;
    if (n != -1) {
        if (n <= sound)
            return 0;
    } else if (m_SingleSoundIDs[slot] != sound)
        return 0;
    if ((sound < 400 && n == -1) || sound < n - 1)
        *size = m_BankSlots[slot].Sounds[(sound + 1) % 400].Offset - m_BankSlots[slot].Sounds[sound].Offset;
    else
        *size = m_BankLookup[m_BankSlots[slot].BankID].Size - m_BankSlots[slot].Sounds[sound].Offset;
    *rate = (short)m_BankSlots[slot].Sounds[sound].SampleRate;
    return m_BankBuffer + m_BankSlots[slot].Sounds[sound].Offset + m_BankSlots[slot].BufferOffset;
}

// the sound's loop offset (slot sound entry +8), -1 when none
// 0x4eb050
int CAEMP3BankLoader::GetLoopOffset(unsigned short sound, short slot) {
    if (!m_IsInitialised)
        return -1;
    return m_BankSlots[slot].Sounds[sound].LoopOffset;
}

// is this single sound of the bank loaded in this slot (sound per slot at +0x66c)?
// 0x4eb080
bool CAEMP3BankLoader::IsSoundLoaded(unsigned short bank, unsigned short sound, short slot) {
    if (m_IsInitialised && m_BankSlots[slot].BankID == bank && m_SingleSoundIDs[slot] == sound)
        return true;
    return false;
}

// 0x4eb0d0
bool CAEMP3BankLoader::GetSoundLoadingStatus(unsigned short bank, unsigned short sound, short slot) {
    if (m_IsInitialised && m_BankSlots[slot].BankID == bank && m_SingleSoundIDs[slot] == sound)
        return true;
    return false;
}

// the lengths and loop starts (ms) of the 300 sounds whose (slot, sound) pairs are in ids (300 slots,
// then 300 sounds)
// 0x4eb120
void CAEMP3BankLoader::UpdateVirtualChannels(short* ids, short* lengths, short* loops) {
    for (int i = 0; i < 300; i++) {
        short slot = ids[i], sound = ids[i + 300];
        short n;
        if (slot < 0 || sound < 0 || m_BankSlots[slot].BankID == -1 || ((n = m_BankSlots[slot].NumSounds) <= sound && n >= 0)) {
            lengths[i] = -1;
            loops[i] = -1;
            continue;
        }
        int size;
        if (sound == n - 1)
            size = m_BankLookup[m_BankSlots[slot].BankID].Size - m_BankSlots[slot].Sounds[sound].Offset;
        else
            size = m_BankSlots[slot].Sounds[sound + 1].Offset - m_BankSlots[slot].Sounds[sound].Offset;
        short len = (short)ConvertFromBytesToMSCopy(size, m_BankSlots[slot].Sounds[sound].SampleRate, 1);
        short loop;
        if (m_BankSlots[slot].Sounds[sound].LoopOffset == -1)
            loop = -1;
        else
            loop = (short)ConvertFromBytesToMSCopy(m_BankSlots[slot].Sounds[sound].LoopOffset * 2, m_BankSlots[slot].Sounds[sound].SampleRate, 1);
        lengths[i] = len;
        loops[i] = loop;
    }
}

// AUDIO\CONFIG\BANKSLOT.DAT: slot count, then 0x12d4-byte slots; allocates the bank buffer
// 0x4eb2b0
bool CAEBankLoader::LoadBankSlotFile() {
    FILE* f = FileOpen("AUDIO\\CONFIG\\BANKSLOT.DAT", "rb");
    if ((intptr_t)f <= 0)
        return false;
    unsigned size = FileGetSize(f);
    if (size <= 2) {
        FileClose(f);
        return false;
    }
    FileRead(f, &m_NumBankSlots, sizeof(m_NumBankSlots));
    m_BankSlots = new tAEBankSlot[m_NumBankSlots];
    if (!m_BankSlots) {
        FileClose(f);
        return false;
    }
    if (size - 2 != (unsigned)FileRead(f, m_BankSlots, size - 2)) {
        FileClose(f);
        operator delete(m_BankSlots);
        m_BankSlots = 0;
        return false;
    }
    FileClose(f);
    CalculateBankSlotsInfosOffsets();
    m_BankBufferSize = m_BankSlots[m_NumBankSlots - 1].BufferOffset + m_BankSlots[m_NumBankSlots - 1].BufferSize;
    m_BankBuffer = (char*)RwMalloc(m_BankBufferSize, 0);
    return true;
}

// Queues a bank load into the 50-entry request ring.
// sic: both load methods accept a bank/slot equal to the count (the original tests >).
// 0x4eb3c0
void CAEMP3BankLoader::LoadSoundBank(unsigned short bank, short slot) {
    if (!m_IsInitialised)
        return;
    if (bank > m_NumBanks)
        return;
    if (slot < 0)
        return;
    if (slot > m_NumBankSlots)
        return;
    if (IsSoundBankLoaded(bank, slot))
        return;
    for (int i = 0; i < 50; i++) {
        if (m_Requests[i].BankID == bank && m_Requests[i].SlotID == slot)
            return;
    }
    tAEBankLookupEntry* lookup = bank >= m_NumBanks ? 0 : &m_BankLookup[bank];
    m_Requests[m_NextRequest].BankID = bank;
    m_Requests[m_NextRequest].SlotID = slot;
    m_Requests[m_NextRequest].SoundID = -1;
    m_Requests[m_NextRequest].BankSlot = &m_BankSlots[slot];
    m_Requests[m_NextRequest].PakID = lookup->PakID;
    m_Requests[m_NextRequest].StreamOffset = lookup->Offset;
    m_Requests[m_NextRequest].Size = lookup->Size;
    m_Requests[m_NextRequest].Status = 1;
    m_NumRequests++;
    m_NextRequest = (short)((m_NextRequest + 1) % 50);
}

// queues one sound (< 400) of a bank into a slot
// 0x4eb500
void CAEMP3BankLoader::LoadSound(unsigned short bank, unsigned short sound, short slot) {
    if (!m_IsInitialised)
        return;
    if (sound >= 400)
        return;
    if (bank > m_NumBanks)
        return;
    if (slot < 0)
        return;
    if (slot > m_NumBankSlots)
        return;
    if (IsSoundLoaded(bank, sound, slot))
        return;
    for (int i = 0; i < 50; i++) {
        if (m_Requests[i].SoundID == sound && m_Requests[i].BankID == bank && m_Requests[i].SlotID == slot)
            return;
    }
    tAEBankLookupEntry* lookup = bank >= m_NumBanks ? 0 : &m_BankLookup[bank];
    m_Requests[m_NextRequest].BankID = bank;
    m_Requests[m_NextRequest].SlotID = slot;
    m_Requests[m_NextRequest].SoundID = sound;
    m_Requests[m_NextRequest].BankSlot = &m_BankSlots[slot];
    m_Requests[m_NextRequest].PakID = lookup->PakID;
    m_Requests[m_NextRequest].StreamOffset = lookup->Offset;
    m_Requests[m_NextRequest].Status = 1;
    m_NumRequests++;
    m_NextRequest = (short)((m_NextRequest + 1) % 50);
}

// 0x4eb660
bool CAEMP3BankLoader::Initialise() {
    ResetRequests();
    if (!LoadBankSlotFile())
        return false;
    if (!LoadBankLookupFile())
        return false;
    if (!LoadSFXPakLookupFile())
        return false;
    m_IsInitialised = 1;
    return true;
}

// the bank slot table view: +0 the slots (0x12d4 each: +0 offset, +4 size), +0xc count, +0x14 loaded,
// +0x1c the data
// 0x4eaa80
char* CAEMP3BankLoader::GetBankSlotBuffer(unsigned short sound, int* size) {
    if (m_IsInitialised) {
        if ((int)sound >= m_NumBankSlots) {
            *size = 0;
        } else {
            *size = m_BankSlots[sound].BufferSize;
            return m_BankBuffer + m_BankSlots[sound].BufferOffset;
        }
    }
    return 0;
}

// 0x4eae60
void* CAEBankLoader::GetBankLookup(unsigned short sound) {
    if (!m_IsInitialised)
        return 0;
    if (sound >= m_NumBanks)
        return 0;
    return &m_BankLookup[sound];
}
