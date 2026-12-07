// Unit 0x5b0410: Interior_c::Shop_FurnishCeiling, an empty function. FurnishOffice (0x5afdb0, unit_5a74b0.cpp)
// calls it, so its body was not visible there: in unit_5a74b0.cpp our build inlines it and FurnishOffice no
// longer matches. Its own file until the object boundaries around it are known (a lone ret: perhaps the
// copy /OPT:ICF kept of several empty functions).
#include "Interior.h"

// 0x5b0410
void Interior_c::Shop_FurnishCeiling() {}
