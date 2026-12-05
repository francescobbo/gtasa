#pragma once
// The on-screen script timer and counters, object gOnscreenTimer at 0xc0fd80 (0x154 bytes): one clock (+0x0)
// and four counters (0x44 each from +0x40), drawn under the money (0x597560) and driven by script commands.
// Class and field names from gta-reversed (COnscreenTimer, COnscreenTimerEntry, COnscreenCounterEntry),
// paired by offset and behaviour; method addresses are this exe's.
// The object lives with CPlaceName (0xc0fed8) and CCurrentVehicle (0xc0fee0): gta-reversed's CUserDisplay members.
struct COnscreenTimerEntry {
    void Process(); // 0x450280 per frame: the variable moves by the frame time; a countdown stops at 0 and beeps near its end

    unsigned m_nVarId;                  // +0x0 script variable offset (0 = unused)
    char m_szDescriptionTextKey[10];    // +0x4
    char m_szDisplayedText[42];         // +0xe
    unsigned char m_bEnabled;           // +0x38
    unsigned char m_nTimerDirection;    // +0x39 0 counts up, else down
    char pad_3a[2];
    unsigned m_nClockBeepCountdownSecs; // +0x3c
};
typedef char COnscreenTimerEntry_size_check[sizeof(COnscreenTimerEntry) == 0x40 || sizeof(void*) != 4 ? 1 : -1];

struct COnscreenCounterEntry {
    void ProcessForDisplayCounter(unsigned type); // 0x450200 the text: the variable, or "value / max" for type 2
    void SetColourID(char colourId);              // 0x450270

    unsigned m_nVarId;                        // +0x0
    unsigned m_nMaxVarValue;                  // +0x4
    char m_szDescriptionTextKey[10];          // +0x8
    unsigned short m_nType;                   // +0x12
    char m_szDisplayedText[42];               // +0x14
    unsigned char m_bEnabled;                 // +0x3e
    unsigned char m_bFlashWhenFirstDisplayed; // +0x3f
    unsigned char m_nColourId;                // +0x40 (written as a byte)
    char pad_41[3];
};
typedef char COnscreenCounterEntry_size_check[sizeof(COnscreenCounterEntry) == 0x44 || sizeof(void*) != 4 ? 1 : -1];

struct COnscreenTimer {
    void Init();                                                                       // 0x450350
    void ProcessForDisplay();                                                          // 0x4503a0
    void Process();                                                                    // 0x4504d0
    void AddClock(int varId, const char* gxt, bool countDown);                         // 0x4505c0
    void AddCounter(int varId, int type, const char* gxt, int counterIndex);           // 0x450610
    void AddCounterCounter(unsigned varId, unsigned maxValue, char* gxt, unsigned short counterIndex); // 0x450670 (gta-reversed name; type 2 "value / max")
    void ClearClock(int varId);                                                        // 0x4506e0
    void ClearCounter(int varId);                                                      // 0x450700
    void SetCounterFlashWhenFirstDisplayed(int varId, char flash);                     // 0x450740
    void SetClockBeepCountdownSecs(int varId, int secs);                               // 0x450770
    void SetCounterColourID(int varId, char colourId);                                 // 0x4507a0

    COnscreenTimerEntry m_Clock;          // +0x0
    COnscreenCounterEntry m_aCounters[4]; // +0x40
    unsigned char m_bDisplay;             // +0x150 something is shown
    unsigned char m_bPaused;              // +0x151
    char pad_152[2];
};
typedef char COnscreenTimer_size_check[sizeof(COnscreenTimer) == 0x154 || sizeof(void*) != 4 ? 1 : -1];

extern COnscreenTimer gOnscreenTimer; // 0xc0fd80
