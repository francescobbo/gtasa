#pragma once

// declared for the units that call them (tools/declhome.py --move)
int Func_5f39c0();  // 0x5f39c0
void Func_5f3b40();                          // 0x5f3b40
int InitialiseBuildingRenderer();  // 0x5f3990
int IsBuildingAtomic(RpAtomic* atomic);                                               // 0x5f3a10
void SetupBuildingAtomic(RpAtomic* atomic);   // 0x5f39d0
void ShutdownBuildingRenderer();                        // 0x5f39b0
