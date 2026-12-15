#pragma once

class CHud {
public:
    static bool m_Wants_To_Draw_Hud; // 0xc3552a
};

// a help box text (not during cutscenes and similar): unless the same permanent text is up, the box restarts with it
void SetHelpMessage(const char* text, char quick, bool permanent, bool addToBrief); // 0x594cb0
void SetBigMessage(char* text, unsigned short slot);                               // 0x5950f0
