#pragma once
// A script menu panel: the 0x418-byte heap record that gScriptMenuPanels[] (0xc36470) points to, made by 0x59f3d0
// (gta-reversed CMenuSystem::CreateNewMenu, its CMenuSystem::Menu). Field names from gta-reversed's Menu, paired by
// offset and by what the code in menu/MenuMgr.cpp does with each; all one-byte fields are plain char
// here because the code reads them signed (and casts to unsigned char where the original zero-extends).
struct CMenuPanel {
    char m_anUsedCarColors[64];                  // +0x0 a grid menu's colours (0x59f330 reads one by index)
    char m_nType;                                // +0x40 0 a list, 1 a grid
    char m_aaacRowTitles[4][12][10];             // +0x41 per column 12 row labels of 10 chars
    char pad_221[3];
    int m_aanNumberInRowTitle[4][12];            // +0x224 per row, -1 = none
    int m_aadw2ndNumberInRowTitle[4][12];        // +0x2e4 per row, -1 = none
    char m_aacColumnHeaders[4][10];              // +0x3a4
    char m_szTitle[10];                          // +0x3cc
    char m_abRowSelectable[12];                  // +0x3d6 the rows' enabled flags
    char m_abRowAlreadyBought[12];               // +0x3e2 (0x59eca0)
    char m_anColumnAlignment[4];                 // +0x3ee
    char m_anColumnHeaderAlignment[4];           // +0x3f2
    char m_nNumRows;                             // +0x3f6 up to the last labelled row
    char m_nNumColumns;                          // +0x3f7
    char m_abColumnInteractive[4];               // +0x3f8 ([0] the creation argument, [1] set to 1 and by 0x59ed20)
    float m_afColumnWidth[4];                    // +0x3fc
    float m_vPosnX;                              // +0x40c
    float m_vPosnY;                              // +0x410
    char m_bColumnBackground;                    // +0x414
    char m_nSelectedRow;                         // +0x415
    char m_nAcceptedRow;                         // +0x416, 0x9d = none
    char pad_417;
};
typedef char CMenuPanel_size_check[sizeof(CMenuPanel) == 0x418 || sizeof(void*) != 4 ? 1 : -1];
extern char gNumMenusInUse; // Android CMenuSystem::num_menus_in_use
void MenuSystemProcess(int menu); // 0x59f6f0 Android CMenuSystem::Process (-99: the menu in use)
