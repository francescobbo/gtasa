#pragma once

// declared for the units that call them (tools/declhome.py --move)
void CleanUpTaskSequencesForShutdown();                   // 0x6551a0
int FindFreeSequence(char missionCleanup);                        // 0x655200
void InitTaskSequences();                                 // 0x655130
