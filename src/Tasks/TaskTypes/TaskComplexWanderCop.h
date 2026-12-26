#pragma once

// declared for the units that call them (tools/declhome.py --move)
extern CNodeAddress gRoadBlockNodes[325];                             // 0xabaf30
bool GenerateRoadBlockPedsForCar(CVehicle* vehicle, int pedsPosition, int pedType);  // 0x465b80 CRoadBlocks::GenerateRoadBlockPedsForCar (RoadBlocks has no header yet)
bool GetRoadBlockNodeInfo(unsigned node, float* width, CVector* dir); // 0x4658c0
void InitRoadBlocks();                     // 0x465b10
bool IsAreaClearForRoadBlock(CVector a, CVector b);                   // 0x465a30
