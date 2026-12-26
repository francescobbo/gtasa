// Boundary: proven by FurnishOffice (0x5afdb0) calling this function: our build inlined it in InteriorOffice.cpp,
// so it is a unit boundary. Interior_c::Shop_FurnishCeiling, an empty function. FurnishOffice (0x5afdb0, InteriorOffice.cpp)
// calls it, so its body was not visible there: in InteriorOffice.cpp our build inlines it and FurnishOffice no
// longer matches. Its own file (a lone ret: perhaps the copy /OPT:ICF kept of several empty functions).
#include "Interior.h"

// 0x5b0410
void Interior_c::Shop_FurnishCeiling() {}
