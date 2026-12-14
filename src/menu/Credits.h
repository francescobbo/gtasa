#pragma once
// CCredits: the end credits (names from the Android build's class of the same name; 0xcceedc/0xcceee0 are its statics).

class CCredits {
public:
    static void Init(); // 0x5d7480 Android CCredits::Init
    static bool bCreditsGoing;        // 0xcceee0 script opcodes 0x434-0x436 start / stop them
    static unsigned CreditsStartTime; // 0xcceedc game time (ms) when they started

    static void RenderCredits(); // 0x5c0870 the whole scrolling text, called by the loading screen's frame
    static void PrintCreditText(float ScaleX, float ScaleY, const char* pString, unsigned& PixelsDown, float PixelsScrolled, bool bHeader); // 0x5c0660
    static void PrintCreditSpace(float ScaleY, unsigned& PixelsDown); // 0x5c07f0
};
