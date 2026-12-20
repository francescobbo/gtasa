// The PC controls page calls ScaleX and ScaleY out of line, unlike the map in MenuMgr.cpp.
#include "MenuMgr.h"
#include "ControllerConfig.h"
#include "Text.h"
#include "Screen.h"
#include "FrontendRect.h"

extern unsigned gTime2; // 0xc0fd78
extern CText gText; // 0x949960
extern const int gFootBindingLabels_8b0318[28]; // 0x8b0318
extern const int gVehicleBindingLabels_8b0388[25]; // 0x8b0388
unsigned gControlsBlinkTime_c3549c; // 0xc3549c
bool gControlsBlink_c35498; // 0xc35498

void FontSetOrientation(unsigned char a);                  // 0x736ef0: alignment
void FontSetWrapx(float a);                          // 0x736d70: wrap x
void FontSetFontStyle(unsigned char a);                  // 0x736d30: font style
void FontSetScale(float x, float y);                // 0x736c00: scale
void FontSetColor(CRGBA c);                  // 0x736ca0: colour
void PrintString(float x, float y, const char* s);  // 0x738180

// name: Android CMenuManager::DrawControllerBound(69, bool): the same two calls
// 0x592790
void CMenuMgr::DrawControllerBound(unsigned short top, bool measureOnly) {
    // The two control pages are 0 (foot) and 1 (vehicle).
    unsigned char spacing;
    switch (m_RedefiningControls) {
    case 0: spacing = m_ControlMethod == 0 ? 15 : 11; break;
    case 1: spacing = 13; break;
    }

    int action = 0;
    int y = (int)ScaleY(top);
    unsigned char rows;
    switch (m_RedefiningControls) {
    case 0: rows = m_ControlMethod == 0 ? 22 : 28; break;
    case 1: rows = 25; break;
    }
    int row = 0;
    ScaleY(top);
    while (row < rows) {
        int x = (int)ScaleX(270.0f);
        int rank = 1;
        int count = 0;
        FontSetColor(CRGBA(255, 255, 255, 255));
        switch (m_RedefiningControls) {
        case 0:
            switch (gFootBindingLabels_8b0318[row]) {
            case 0: action = 0; break;
            case 1: action = 1; break;
            case 2: action = 2; break;
            case 3: action = 3; break;
            case 12: action = 49; break;
            case 13: action = 50; break;
            case 11: action = 48; break;
            case 10: action = 47; break;
            case 4: action = 4; break;
            case 5: action = 5; break;
            case 6: action = 6; break;
            case 7: action = 7; break;
            case 14: action = 8; break;
            case 15: action = 9; break;
            case 16: action = 10; break;
            case 17: action = -1; break;
            case 18: action = -1; break;
            case 19: action = -1; break;
            case 20: action = -1; break;
            case 21: action = -1; break;
            case 22: action = 11; break;
            case 23: action = 12; break;
            case 24: action = 13; break;
            case 25: action = -1; break;
            case 26: action = 45; break;
            case 27: action = 15; break;
            case 28: action = 16; break;
            case 29: action = 17; break;
            case 30: action = -1; break;
            case 31: action = -1; break;
            case 32: action = -1; break;
            case 33: action = -1; break;
            case 34: action = 14; break;
            case 35: action = -1; break;
            // Steam sign-extends the method byte for both look actions.
            case 36: action = (signed char)m_ControlMethod ? 32 : -1; break;
            case 37: action = (signed char)m_ControlMethod ? 33 : -1; break;
            case 38: action = 51; break;
            case 39: action = 52; break;
            case 42: action = 44; break;
            }
            break;
        case 1:
            switch (gVehicleBindingLabels_8b0388[row]) {
            case 0: action = 18; break;
            case 1: action = 19; break;
            case 2: action = -1; break;
            case 3: action = -1; break;
            case 4: action = 24; break;
            case 5: action = 25; break;
            case 6: action = 20; break;
            case 7: action = 21; break;
            case 8: action = 22; break;
            case 9: action = 23; break;
            case 10: action = 47; break;
            case 11: action = -1; break;
            case 12: action = -1; break;
            case 13: action = -1; break;
            case 14: action = -1; break;
            case 15: action = -1; break;
            case 16: action = 10; break;
            case 17: action = 26; break;
            case 18: action = 27; break;
            case 19: action = 28; break;
            case 20: action = 29; break;
            case 21: action = 30; break;
            case 22: action = 11; break;
            case 23: action = -1; break;
            case 24: action = -1; break;
            case 25: action = 31; break;
            case 26: action = -1; break;
            case 27: action = -1; break;
            case 28: action = -1; break;
            case 29: action = -1; break;
            case 34: action = 36; break;
            case 35: action = 37; break;
            case 36: action = 34; break;
            case 37: action = 35; break;
            case 30: action = 38; break;
            case 31: action = 39; break;
            case 32: action = 41; break;
            case 33: action = 40; break;
            case 38: action = -1; break;
            case 39: action = -1; break;
            case 42: action = -1; break;
            }
            break;
        }

        if (m_controlsSelectedRow == row && !measureOnly) {
            short box = top + m_controlsSelectedRow * spacing + 1;
            DrawRect(FrontendRect(ScaleX(260.0f), ScaleY(box), gScreenW - ScaleX(20.0f), ScaleY(box + 10)),
                     CRGBA(172, 203, 241, 255));
            FontSetColor(CRGBA(255, 255, 255, 255));
        }
        FontSetOrientation(1);
        FontSetScale(ScaleX(0.3f), ScaleY(0.6f));
        FontSetFontStyle(1);
        FontSetWrapx(gScreenW + ScaleX(100.0f));

        for (; rank < 5 && action != -1 && !(field_1b07 && m_controlsSelectedRow == row); ++rank) {
            const char* label = gControls.BindingLabel(action, rank);
            if (label)
                ++count;
            if (label) {
                if (!measureOnly)
                    PrintString(x, y, label);
                x += ScaleX(75.0f);
            }
        }
        if (action != -1) {
            if (action == -2) {
                FontSetColor(CRGBA(0, 0, 0, 255));
                if (!measureOnly)
                    PrintString(x, y, gText.Get("FEC_CMP"));
            } else if (!count) {
                field_1ae5 = 0;
                if (m_controlsSelectedRow != row) {
                    FontSetColor(CRGBA(200, 50, 50, 255));
                    if (!measureOnly)
                        PrintString(x, y, gText.Get("FEC_UNB"));
                } else if (!field_1b05) {
                    FontSetColor(CRGBA(200, 50, 50, 255));
                    if (!measureOnly)
                        PrintString(x, y, gText.Get("FEC_UNB"));
                }
            }
        }
        if (row == m_controlsSelectedRow && action != -1 && action != -2) {
            field_1b08 = action;
            if (field_1b05) {
                if (gTime2 - gControlsBlinkTime_c3549c > 150) {
                    gControlsBlink_c35498 = !gControlsBlink_c35498;
                    gControlsBlinkTime_c3549c = gTime2;
                }
                if (gControlsBlink_c35498) {
                    FontSetColor(CRGBA(0, 0, 0, 255));
                    const char* label = gText.Get("FEC_QUE");
                    if (!measureOnly)
                        PrintString(x, y, label);
                }
                if (!field_1b06)
                    Func_5920a0("FET_RIG");
                else
                    Func_5920a0("FET_CIG");
                m_controlsWaitingForKey = 1;
            } else {
                Func_5920a0("FET_CIG");
                m_controlsWaitingForKey = 0;
                field_1b06 = 0;
            }
        } else if (row == m_controlsSelectedRow)
            Func_5920a0("FET_EIG");

        ++row;
        y = (int)ScaleY(top + row * spacing);
    }
}
