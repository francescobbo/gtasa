#pragma once
// Ped group and car group model tables of the population (model ids per group).
extern unsigned short gPedGroupModels[57][21]; // 0xc9c6b0 21 per group
extern unsigned short gCarGroupModels[34][23]; // 0xc9c090 23 per group, 34 groups: gap to gPedGroupModels (0xc9c6b0) = 1568 bytes = 34 x 46. gGangCarModels (0xc9c3cc, index 18..27) is a separate object inside it. keep extern: gGangCarModels overlaps
