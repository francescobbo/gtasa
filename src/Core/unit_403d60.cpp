// First game unit of the exe: small accessors after the HASP library (third_party/hasp, 0x401000-0x403d5f).
// The boundary with the next unit (0x403e00, Building.cpp) is unproven: objmap low confidence.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
#include "Entity.h"
#include "BaseModelInfo.h"

// 0x403da0
void** GetLodArray_403da0(int i) { return (void**)gModelInfos[i]; }

// 0x403dc0
void CEntity::SetFlagBit0_403(unsigned char value) { m_flagBits.bit0 = value; }
