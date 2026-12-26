#pragma once

// declared for the units that call them (tools/declhome.py --move)
void ClearSkidmarks();                     // 0x74c940
float Func_74d270(float x);
float Func_74d290(float x);
void InitSkidmarks();                           // 0x74c880
void RenderSkidmarks();        // 0x74c9f0
void ShutdownSkidmarks();                  // 0x74c920
void UpdateSkidmarks();                             // 0x74c970
extern unsigned gSkidColours_94d3b4[4];
extern short gSkidIndices_ce67c8[96];
extern void* gSkidTexture;
