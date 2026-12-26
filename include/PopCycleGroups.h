#pragma once
// Ped group and car group model tables of the population (model ids per group).
extern short gPedGroupCounts[36]; // 0xc9bfd0 36 entries
extern short gGroupCounts[60]; // 0xc9c018
extern unsigned short gPedGroupModels[57][21]; // 0xc9c6b0 21 per group
extern unsigned short gCarGroupModels[34][23]; // 0xc9c090 23 per group, 34 groups: gap to gPedGroupModels (0xc9c6b0) = 1568 bytes = 34 x 46. rows 18..27 (0xc9c3cc) are the gangs' cars, row 28 (0xc9c598) the special car of the random-car pick (CarCtrl.cpp)
