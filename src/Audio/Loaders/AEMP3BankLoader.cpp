// Grouped by class ownership/behaviour; original object boundaries remain provisional.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "AEMP3BankLoader.h"
#include "AEMP3TrackLoader.h"
FILE* FileOpen(const char* name, const char* mode); // 0x5488a0
int FileRead(FILE* f, void* buffer, int size); // 0x5488f0
int FileClose(FILE* f); // 0x548970
int FileGetSize(FILE* f); // 0x548980
void RwFree(void* p); // 0x778680
void* RwMalloc(size_t size, int hint); // 0x778660
char* FindGameCdDrive(); // 0x77b1d0
// 0x4ea760
CAEMP3BankLoader* CAEMP3BankLoader::Constructor() { m_IsInitialised = 0; m_StreamingChannel = 4; return this; }

// ---- Audio bank and stream look-up tables (AUDIO\CONFIG\*.DAT). One class here covers both the
// sound bank loader (0x4ea760 object) and the stream track table (0x4eb6e0 object). Fields by offset.
#define QD(o) (*(int*)((char*)this + (o)))
#define QW(o) (*(short*)((char*)this + (o)))
#define QB(o) (*(unsigned char*)((char*)this + (o)))
FILE* FileOpen(const char* name, const char* mode);  // 0x5488a0
int   FileRead(FILE* f, void* buf, int size);        // 0x5488f0
int   FileClose(FILE* f);                            // 0x548970
int   FileGetSize(FILE* f);                          // 0x548980
void* RwMalloc(size_t size, int hint);               // 0x778660
int   OpenFileSlot(const char* name, int unused);    // 0x4068d0
char* FindGameCdDrive();                             // 0x77b1d0

void RwFree(void* p); // 0x778680

// 0x4ea780
void CAEBankLoader::Destructor() {
    char* loader = (char*)this;
    if (m_IsInitialised) {
        operator delete(*(void**)loader);
        RwFree((*(void **)&this->pad_15[7]));
        operator delete((*(void **)&this->pad_0[4]));
        operator delete((*(void **)&this->pad_15[11]));
    }
}

// 0x4ea7c0
void CAEMP3BankLoader::ResetRequests() {
    for (int i = 0; i < 50; i++) {
        char* e = (char*)this + i * 0x20;
        *(short*)(e + 0x3c) = -1;
        *(short*)(e + 0x3e) = -1;
        *(short*)(e + 0x40) = -1;
        *(int*)(e + 0x24) = 0;
        *(int*)(e + 0x38) = 0;
    }
    // matching: three short stores (merged late into dword+word) keep the zero out of esi
    (*(short*)&this->pad_15[1615]) = 0;
    (*(short*)&this->pad_15[1617]) = 0;
    (*(short*)&this->pad_15[1619]) = 0;
}

// bank slot offsets: each slot starts where the previous one ends
// 0x4ea810
void CAEBankLoader::CalculateBankSlotsInfosOffsets() {
    int offset = 0;
    for (int i = 0; i < (*(short*)&this->pad_0[12]); i++) {
        char* slot = (char*)(*(int*)&this->pad_0[0]) + i * 0x12d4;
        *(int*)slot = offset;
        offset += *(int*)(slot + 4);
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
    (*(short*)&this->pad_0[14]) = (short)(size / 12);
    (*(int*)&this->pad_0[4]) = (intptr_t)operator new((*(short*)&this->pad_0[14]) * 12);
    if (size != FileRead(f, (void*)(*(int*)&this->pad_0[4]), size)) {
        operator delete((void*)(*(int*)&this->pad_0[4]));
        (*(int*)&this->pad_0[4]) = 0;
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
    (*(short*)&this->pad_0[16]) = (short)(size / 52);
    (*(int*)&this->pad_0[8]) = (intptr_t)operator new((*(short*)&this->pad_0[16]) * 52);
    int got = FileRead(f, (void*)(*(int*)&this->pad_0[8]), size);
    FileClose(f);
    if (size != got) {
        operator delete((void*)(*(int*)&this->pad_0[8]));
        (*(int*)&this->pad_0[8]) = 0;
        return false;
    }
    (*(int*)&this->pad_15[11]) = (intptr_t)operator new((*(short*)&this->pad_0[16]) * 4);
    for (int i = 0; i < (*(short*)&this->pad_0[16]); i++) {
        char path[0x88] = "AUDIO\\SFX\\";
        strcat(path, (char*)(*(int*)&this->pad_0[8]) + i * 52);
        ((int*)(*(int*)&this->pad_15[11]))[i] = OpenFileSlot(path, 0);
    }
    operator delete((void*)(*(int*)&this->pad_0[8]));
    (*(int*)&this->pad_0[8]) = 0;
    return true;
}

unsigned CdStreamGetStatus(int ch);                // 0x406460
int ReadSectors(int ch, void* buf, unsigned pos, int count); // 0x406af0
void RwFree(void* p);                             // 0x778680
// the bank load requests: state 1 reads the bank's header sectors (or the sound's 4 sectors),
// state 2 copies the header (a whole bank: also its data) into the slot, state 3 (single sound)
// copies the sound's data
// 0x4eaad0
void CAEMP3BankLoader::Service() {
    for (int i = 0; i < 0x32; i++) {
        char* e = (char*)this + i * 0x20;
        int& state = *(int*)(e + 0x38);
        short& bank = *(short*)(e + 0x3c);
        short& slot = *(short*)(e + 0x3e);
        short& sound = *(short*)(e + 0x40);
        if (state == 1) {
            if (!CdStreamGetStatus(this->m_StreamingChannel)) {
                int sectors = sound == -1 ? ((unsigned)(*(int*)(e + 0x2c) + 0x12c4) >> 11) + 2 : 4;
                unsigned off = *(unsigned*)(e + 0x28);
                char* buf = (char*)RwMalloc(sectors << 11, 0);
                *(char**)(e + 0x30) = buf + *(int*)(e + 0x28) - (off >> 11) * 0x800;
                *(char**)(e + 0x34) = buf;
                ReadSectors(this->m_StreamingChannel, buf, off >> 11 | ((unsigned*)(*(int*)&this->pad_15[11]))[*(unsigned char*)(e + 0x42)], sectors);
                state = 2;
            }
        } else if (state == 2) {
            if (!CdStreamGetStatus(this->m_StreamingChannel)) {
                char* sl = (char*)(*(int*)&this->pad_0[0]) + slot * 0x12d4;
                if (sound == -1) {
                    memcpy((char*)(*(int*)&this->pad_15[7]) + **(int**)(e + 0x24), *(char**)(e + 0x30) + 0x12c4, *(size_t*)(e + 0x2c));
                    memcpy(sl + 0x14, *(char**)(e + 0x30) + 4, 0x12c0);
                    *(short*)(sl + 0x10) = bank;
                    *(short*)(sl + 0x12) = **(short**)(e + 0x30);
                    *(short*)((char*)this + slot * 2 + 0x66c) = -1;
                    RwFree(*(void**)(e + 0x34));
                    bank = -1;
                    slot = -1;
                    sound = -1;
                    *(int*)(e + 0x30) = 0;
                    state = 0;
                    (*(short*)&this->pad_15[1617])--;
                } else {
                    memcpy(sl + 0x14, *(char**)(e + 0x30) + 4, 0x12c0);
                    *(short*)(sl + 0x10) = -1;
                    *(short*)(sl + 0x12) = -1;
                    *(short*)((char*)this + slot * 2 + 0x66c) = -1;
                    short* hdr = *(short**)(e + 0x30);
                    int s = sound;
                    int end = s < hdr[0] - 1 ? *(int*)(hdr + s * 6 + 8) : *(int*)((char*)(*(int*)&this->pad_0[4]) + 8 + bank * 0xc);
                    unsigned size = end - *(int*)(hdr + s * 6 + 2);
                    int sectors = (size >> 11) + 2;
                    *(unsigned*)(e + 0x2c) = size;
                    *(int*)(e + 0x28) = *(int*)(e + 0x28) + *(int*)(hdr + s * 6 + 2) + 0x12c4;
                    unsigned off = *(unsigned*)(e + 0x28);
                    RwFree(*(void**)(e + 0x34));
                    char* buf = (char*)RwMalloc(sectors * 0x800, 0);
                    *(char**)(e + 0x30) = buf + *(int*)(e + 0x28) - (off >> 11) * 0x800;
                    *(char**)(e + 0x34) = buf;
                    ReadSectors(this->m_StreamingChannel, buf, off >> 11 | ((unsigned*)(*(int*)&this->pad_15[11]))[*(unsigned char*)(e + 0x42)], sectors);
                    state = 3;
                }
            }
        } else if (state == 3 && !CdStreamGetStatus(this->m_StreamingChannel) && sound != -1) {
            char* sl = (char*)(*(int*)&this->pad_0[0]) + slot * 0x12d4;
            memcpy((char*)(*(int*)&this->pad_15[7]) + **(int**)(e + 0x24), *(void**)(e + 0x30), *(size_t*)(e + 0x2c));
            *(short*)(sl + 0x10) = bank;
            *(int*)(sl + sound * 0xc + 0x14) = 0;
            *(int*)(sl + ((sound + 1) % 400) * 0xc + 0x14) = *(int*)(e + 0x2c);
            *(short*)((char*)this + slot * 2 + 0x66c) = sound;
            RwFree(*(void**)(e + 0x34));
            bank = -1;
            slot = -1;
            sound = -1;
            *(int*)(e + 0x30) = 0;
            state = 0;
            (*(short*)&this->pad_15[1617])--;
            if ((*(short*)&this->pad_15[1615]) == i)
                (*(short*)&this->pad_15[1615]) = (short)(((*(short*)&this->pad_15[1615]) + 1) % 0x32);
        }
    }
}

// the sound's volume offset (slot sound entry +0xa, a short in 1/100 dB)
// 0x4eae90
float CAEMP3BankLoader::GetSoundHeadroom(unsigned short sound, short slot) {
    if (!(*(unsigned char*)&this->m_IsInitialised))
        return 0.0f;
    return (float)*(short*)((char*)(*(int*)&this->pad_0[0]) + slot * 0x12d4 + sound * 0xc + 0x1e) / 100.0f;
}

// is this bank loaded in this slot (slot +0x10)?
// 0x4eaed0
bool CAEMP3BankLoader::IsSoundBankLoaded(unsigned short bank, short slot) {
    if (!(*(unsigned char*)&this->m_IsInitialised))
        return false;
    return *(short*)((char*)(*(int*)&this->pad_0[0]) + slot * 0x12d4 + 0x10) == bank;
}

// 0x4eaf00
bool CAEMP3BankLoader::GetSoundBankLoadingStatus(unsigned short bank, short slot) {
    if (!(*(unsigned char*)&this->m_IsInitialised))
        return false;
    return *(short*)((char*)(*(int*)&this->pad_0[0]) + slot * 0x12d4 + 0x10) == bank;
}

// the sound's data in the slot (its size in *size, its sample rate in *rate), 0 when not loaded
// 0x4eaf40
void* CAEMP3BankLoader::GetSoundBuffer(unsigned short sound, short slot, int* size, short* rate) {
    if (!(*(unsigned char*)&this->m_IsInitialised))
        return 0;
    char* base = (char*)(*(int*)&this->pad_0[0]);
    int so = slot * 0x12d4;
    short n;
    if (*(short*)(base + 0x10 + so) == -1)
        return 0;
    n = *(short*)(base + 0x12 + so);
    if (n != -1) {
        if ((int)n <= (int)sound)
            return 0;
    } else if (*(short*)((char*)this + slot * 2 + 0x66c) != (int)sound)
        return 0;
    int eo = so + sound * 0xc;
    if ((sound < 400 && n == -1) || (int)sound < n - 1)
        *size = *(int*)(base + ((sound + 1) % 400) * 0xc + 0x14 + so) - *(int*)(eo + 0x14 + base);
    else
        *size = *(int*)((char*)(*(int*)&this->pad_0[4]) + 8 + *(short*)(base + 0x10 + so) * 0xc) - *(int*)(eo + 0x14 + base);
    *rate = *(short*)(eo + 0x1c + (*(int*)&this->pad_0[0]));
    return (char*)(*(int*)(eo + 0x14 + (*(int*)&this->pad_0[0])) + *(int*)((*(int*)&this->pad_0[0]) + so) + (*(int*)&this->pad_15[7]));
}

// the sound's loop offset (slot sound entry +8), -1 when none
// 0x4eb050
int CAEMP3BankLoader::GetLoopOffset(unsigned short sound, short slot) {
    if (!(*(unsigned char*)&this->m_IsInitialised))
        return -1;
    return *(int*)((char*)(*(int*)&this->pad_0[0]) + slot * 0x12d4 + (sound * 3 + 6) * 4);
}

// is this single sound of the bank loaded in this slot (sound per slot at +0x66c)?
// 0x4eb080
bool CAEMP3BankLoader::IsSoundLoaded(unsigned short bank, unsigned short sound, short slot) {
    if (!(*(unsigned char*)&this->m_IsInitialised))
        return false;
    if (*(short*)((char*)(*(int*)&this->pad_0[0]) + slot * 0x12d4 + 0x10) != bank)
        return false;
    return *(short*)((char*)this + 0x66c + slot * 2) == sound;
}

// 0x4eb0d0
bool CAEMP3BankLoader::GetSoundLoadingStatus(unsigned short bank, unsigned short sound, short slot) {
    if (!(*(unsigned char*)&this->m_IsInitialised))
        return false;
    if (*(short*)((char*)(*(int*)&this->pad_0[0]) + slot * 0x12d4 + 0x10) != bank)
        return false;
    return *(short*)((char*)this + 0x66c + slot * 2) == sound;
}

int ConvertFromBytesToMSCopy(int bytes, int rate, unsigned short channels); // 0x4e4610
// the lengths and loop starts (ms) of the 300 sounds whose (slot, sound) pairs are in ids (300 slots,
// then 300 sounds)
// 0x4eb120
void CAEMP3BankLoader::UpdateVirtualChannels(short* ids, short* lengths, short* loops) {
    for (int i = 0; i < 300; i++) {
        short slot = ids[i], sound = ids[i + 300];
        char* sl;
        short n;
        if (slot < 0 || sound < 0 || *(short*)((sl = (char*)(*(int*)&this->pad_0[0]) + slot * 0x12d4) + 0x10) == -1
            || ((n = *(short*)(sl + 0x12)) <= sound && n >= 0)) {
            lengths[i] = -1;
            loops[i] = -1;
            continue;
        }
        int size;
        if (sound == n - 1)
            size = *(int*)((char*)(*(int*)&this->pad_0[4]) + 8 + *(short*)(sl + 0x10) * 0xc) - *(int*)(sl + sound * 0xc + 0x14);
        else
            size = *(int*)(sl + sound * 0xc + 0x20) - *(int*)(sl + sound * 0xc + 0x14);
        short len = (short)ConvertFromBytesToMSCopy(size, *(unsigned short*)(sl + sound * 0xc + 0x1c), 1);
        short loop;
        sl = (char*)(*(int*)&this->pad_0[0]) + slot * 0x12d4;
        if (*(int*)(sl + (sound * 3 + 6) * 4) == -1)
            loop = -1;
        else
            loop = (short)ConvertFromBytesToMSCopy(*(int*)(sl + (sound * 3 + 6) * 4) * 2, *(unsigned short*)(sl + sound * 0xc + 0x1c), 1);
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
    FileRead(f, (char*)this + 0xc, 2);
    (*(int*)&this->pad_0[0]) = (intptr_t)operator new((*(short*)&this->pad_0[12]) * 0x12d4);
    if (!(*(int*)&this->pad_0[0])) {
        FileClose(f);
        return false;
    }
    if (size - 2 != (unsigned)FileRead(f, (void*)(*(int*)&this->pad_0[0]), size - 2)) {
        FileClose(f);
        operator delete((void*)(*(int*)&this->pad_0[0]));
        (*(int*)&this->pad_0[0]) = 0;
        return false;
    }
    FileClose(f);
    CalculateBankSlotsInfosOffsets();
    char* last = (char*)(*(int*)&this->pad_0[0]) + ((*(short*)&this->pad_0[12]) - 1) * 0x12d4;
    (*(int*)&this->pad_15[3]) = *(int*)last + *(int*)(last + 4);
    (*(int*)&this->pad_15[7]) = (intptr_t)RwMalloc((*(int*)&this->pad_15[3]), 0);
    return true;
}

// queues a bank load into a slot: 50 requests of 0x20 bytes at +0x24 (ring, next at +0x668)
// 0x4eb3c0
void CAEMP3BankLoader::LoadSoundBank(unsigned short bank, short slot) {
    if (!(*(unsigned char*)&this->m_IsInitialised) || bank > (*(short*)&this->pad_0[14]) || slot < 0 || slot > (*(short*)&this->pad_0[12]) || IsSoundBankLoaded(bank, slot))
        return;
    for (int i = 0; i < 50; i++) {
        char* e = (char*)this + i * 0x20;
        if (*(short*)(e + 0x3c) == bank && *(short*)(e + 0x3e) == slot)
            return;
    }
    char* lk = bank < (*(short*)&this->pad_0[14]) ? (char*)(*(int*)&this->pad_0[4]) + bank * 12 : 0;
    char* e = (char*)this + (*(short*)&this->pad_15[1619]) * 0x20;
    *(short*)(e + 0x3c) = bank;
    *(short*)(e + 0x3e) = slot;
    *(short*)(e + 0x40) = -1;
    *(int*)(e + 0x24) = (*(int*)&this->pad_0[0]) + slot * 0x12d4;
    *(unsigned char*)(e + 0x42) = lk[0];
    *(int*)(e + 0x28) = *(int*)(lk + 4);
    *(int*)(e + 0x2c) = *(int*)(lk + 8);
    *(int*)(e + 0x38) = 1;
    (*(short*)&this->pad_15[1617])++;
    (*(short*)&this->pad_15[1619]) = (short)(((*(short*)&this->pad_15[1619]) + 1) % 50);
}

// queues one sound (< 400) of a bank into a slot
// 0x4eb500
void CAEMP3BankLoader::LoadSound(unsigned short bank, unsigned short sound, short slot) {
    if (!(*(unsigned char*)&this->m_IsInitialised) || sound >= 400 || bank > (*(short*)&this->pad_0[14]) || slot < 0 || slot > (*(short*)&this->pad_0[12]) || IsSoundLoaded(bank, sound, slot))
        return;
    for (int i = 0; i < 50; i++) {
        char* e = (char*)this + i * 0x20;
        if (*(short*)(e + 0x40) == sound && *(short*)(e + 0x3c) == bank && *(short*)(e + 0x3e) == slot)
            return;
    }
    char* lk = bank < (*(short*)&this->pad_0[14]) ? (char*)(*(int*)&this->pad_0[4]) + bank * 12 : 0;
    char* e = (char*)this + (*(short*)&this->pad_15[1619]) * 0x20;
    *(short*)(e + 0x3c) = bank;
    *(short*)(e + 0x3e) = slot;
    *(short*)(e + 0x40) = sound;
    *(int*)(e + 0x24) = (*(int*)&this->pad_0[0]) + slot * 0x12d4;
    *(unsigned char*)(e + 0x42) = lk[0];
    *(int*)(e + 0x28) = *(int*)(lk + 4);
    *(int*)(e + 0x38) = 1;
    (*(short*)&this->pad_15[1617])++;
    (*(short*)&this->pad_15[1619]) = (short)(((*(short*)&this->pad_15[1619]) + 1) % 50);
}

// 0x4eb660
bool CAEMP3BankLoader::Initialise() {
    ResetRequests();
    if (!LoadBankSlotFile() || !LoadBankLookupFile() || !LoadSFXPakLookupFile())
        return false;
    (*(unsigned char*)&this->m_IsInitialised) = 1;
    return true;
}

// the bank slot table view: +0 the slots (0x12d4 each: +0 offset, +4 size), +0xc count, +0x14 loaded,
// +0x1c the data
// 0x4eaa80
int CAEMP3BankLoader::GetBankSlotBuffer(unsigned short sound, int* size) {
    if ((*(unsigned char*)&this->m_IsInitialised)) {
        if ((int)sound < (*(short*)&this->pad_0[12])) {
            char* e = (char*)(*(int*)&this->pad_0[0]) + sound * 0x12d4;
            *size = *(int*)(e + 4);
            return *(int*)e + (*(int*)&this->pad_15[7]);
        }
        *size = 0;
    }
    return 0;
}

// 0x4eae60
void* CAEBankLoader::GetBankLookup(unsigned short sound) {
    if (!(*(unsigned char*)&this->m_IsInitialised) || (int)sound >= (*(short*)&this->pad_0[14]))
        return 0;
    return (char*)(*(int*)&this->pad_0[4]) + sound * 0xc;
}
