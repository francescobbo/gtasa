#pragma once
// CGangInfo: one of the ten gangs (CGangs::Gang at 0xc960e8, src/Entity/Ped/GangInfo.cpp). Names: CGangs / CGangInfo, correlated by behaviour (0x5fa550 sets the three weapons, 0x5fa580 the ped model
// override, 0x5fa5a0 picks a model from the gang's group: the first one when the override is set).
struct CGangInfo {              // 0x10 bytes
    CGangInfo();                // 0x5fa520
    ~CGangInfo();               // 0x5fa540 empty
    char m_nPedModelOverride;   // +0x0 -1: none
    char pad_1[3];
    int m_nGangWeapons[3];      // +0x4 weapon types
};
typedef char CGangInfo_size_check[sizeof(CGangInfo) == 0x10 || sizeof(void*) != 4 ? 1 : -1];
extern CGangInfo gGangs[10]; // 0xc960e8 (CGangs::Gang)
// the first model of the gang's group whose streaming byte is 1, in shuffled order (-1 when none);
// the first model of its group when the override is set
int ChooseGangPedModel(short type); // 0x5fa5a0 (GangInfo.cpp)

// declared for the units that call them (tools/declhome.py --move)
int InitialiseGangs();                                                                                                                                                           // 0x5fa680
void SetGangWeapons(short i, int a, int b, int c); // 0x5fa550 (cdecl)
