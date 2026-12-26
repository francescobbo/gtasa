#pragma once

// declared for the units that call them (tools/declhome.py --move)
extern float gLodListZShift; // 0x940158 (-100: z shift for the lod list pass)
extern char** gLodDontRenderList;                           // 0xc07788
extern char** gLodRenderList; // 0xc0778c (pointer into (entity, distance) pairs; they start at the scratch buffer's 6th pointer, 0xd19c40)
extern CEntity* gEntity;                 // 0xc07790
extern int gNumListA;            // 0xc0779c
extern int gNumListB;            // 0xc077a0
extern CEntity* gListD[160];                           // 0xc077c0 (up to 0x95)
extern CEntity* gListA[1008];        // 0xc07b40
extern CEntity* gListB[1000];        // 0xc08b00
extern CEntity** gpEntityList;                              // 0xc09aa4
void Func_5691f0();                             // 0x5691f0
void Func_5694f0(CEntity* e, float dist);                   // 0x5694f0
void Func_569620(int x, int y);                             // 0x569620
void Func_5696b0(int x, int y);                             // 0x5696b0
void Func_569780(CEntity* e, float d);              // 0x569780
void Func_5697e0();                                                 // 0x5697e0
void Func_569a80();                                 // 0x569a80
void Func_569b30();                                 // 0x569b30
bool Func_569f30(CEntity* e);                               // 0x569f30
void RenderOneEntity_569290(CEntity* e); // 0x569290
void ShutdownRenderer();                        // 0x569200
extern CEntity* gListC_c07a40 [64];
extern int gNumListC_c07794;

// declared for the units that call them (tools/declhome.py --move)
void Func_569210();                                 // 0x569210
void Func_569250();                                 // 0x569250
void Func_569980();                      // 0x569980
void Func_569dd0();            // 0x569dd0
