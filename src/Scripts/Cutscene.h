#pragma once

// declared for the units that call them (tools/declhome.py --move)
class CCutsceneObject;
class CDirectory;
extern int gCutsceneState;                                     // 0xbd6f38 (2 running)
extern char gCutsceneWasSkipped;                                                                                // 0xbd6f40
extern char gCutsceneLoaded;        // 0xc51075
extern char gCutCamLoaded;          // 0xc51076
void Func_5cb0b0(RwObject* clump, int model);                                      // 0x5cb0b0
CCutsceneObject* Func_5cb180(int model);                          // 0x5cb180 creates a cutscene object, returns it
void Func_5cb3c0();          // 0x5cb3c0
unsigned int Func_5cb440();                                                               // 0x5cb440
void Func_5cc460();                                                                               // 0x5cc460
bool HasCutsceneFinished();                                                                               // 0x5cb480
void SkipCutscene();                                          // 0x5cc720

// declared for the units that call them (tools/declhome.py --move)
class CCutsceneObject;
class CDirectory;
extern CDirectory* gCutDir; // 0xbd62b4
extern CDirectory gPlayerImgDir;                                    // 0xc4ed14
void Func_5cb260(const char* anim, CCutsceneObject* object);      // 0x5cb260
