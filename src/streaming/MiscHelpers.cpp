// Boundary: objmap high confidence: 0x4063e0-0x4071e0 is one original object (56 functions); this file holds its
// 24 annotated functions. The name is a theme: the functions mix float wrappers, CVector, CBaseModelInfo, population
// group tables, CEntity and the anim-block getter.

#include "Entity.h"
#include "Vector.h"
#include <math.h>
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include "Pool.h"
#include "Queue.h"
#include "BaseModelInfo.h"
#include "Zone.h"
#include "PopCycleGroups.h"
#include "AnimBlock.h"
#include "StreamChannel.h"
#include "Camera.h"
extern short gPedGroupCounts[36];        // 0xc9bfd0 36 entries (see GameStartup.cpp)
extern int g_945cc0[54];                   // 0x945cc0
extern short gGroupCounts[60];             // 0xc9c018

// 0x406de0
float Abs_406de0(float a0) { return (float)fabs(a0); }

// 0x406df0
float Floor_406df0(float a0) { return (float)floor(a0); }

// 0x406e10
float Func_406e10(float a0) { return sqrt(a0); }

// 0x406e50
float Floor_406e50(float a0) { return (float)floor(a0); }

// 0x406e70
float Func_406e70(float a0) { return sqrt(a0); }

// 0x406e90
float Abs_406e90(float a0) { return (float)fabs(a0); }

// 0x406ea0
CVector* CVector::Set_406ea0(float x, float y, float z) {
    this->x = x;
    this->y = y;
    this->z = z;
    return this;
}

// 0x406ec0
float CVector::Magnitude2D() { return sqrt(x * x + y * y); }

// 0x406f00 target: ??ZCVector@@QAEAAU0@ABU0@@Z
CVector& CVector::operator-=(const CVector& v) {
    x -= v.x;
    y -= v.y;
    z -= v.z;
    return *this;
}

// 0x406f30
float CVector::MagnitudeSqr() { return x * x + y * y + z * z; }

// 0x406f70
float CBaseModelInfo::Func_406f70() { return (float)(m_fDrawDistance * gCamera.field_f0); }

// 0x406f90
void CBaseModelInfo::Func_406f90(char a0) { m_nAlpha = a0; }

unsigned HashKeyUpper(const char* s); // 0x54d090

// 0x406fd0
void CBaseModelInfo::SetModelName(const char* name) { m_nKey = HashKeyUpper(name); } // name: gta-reversed CBaseModelInfo::SetModelName (same behaviour)

// 0x407020
int Func_407020(int a0, int a1, int a2) { return gPedGroupModels[g_945cc0[a2 + a0 * 2 + a0]][a1]; }

// 0x407050
bool IsGroupModelUnset_407050(int a0, int a1, int a2) { return gPedGroupModels[g_945cc0[a2 + a0 * 2 + a0]][a1] == 2000; }

// 0x407080
int Func_407080(int a0, int a1) { return gCarGroupModels[a0][a1]; }

// 0x4070a0
bool IsPedGroupModelUnset_4070a0(int a0, int a1) { return gCarGroupModels[a0][a1] == 2000; }

// 0x4070c0
int Func_4070c0(int a0, int a1) { return gGroupCounts[g_945cc0[a1 + a0 * 2 + a0]]; }

// 0x4070e0
int Func_4070e0(int a0) { return gPedGroupCounts[a0]; }

// 0x4070f0
bool IsModelInGroup_4070f0(int group, unsigned model) {
    for (int i = 0; i < gPedGroupCounts[group]; i++)
        if (gCarGroupModels[group][i] == model)
            return true;
    return false;
}

// 0x407130
char* GetAnimBlock_407130(int i) { return ((char(*)[0x20])&gAnimBlocks)[i]; }

// the entity's area (+0x2f) is the current one or 13
// 0x407160
void CEntity::SetScanCode(short a0) { m_ScanCode = a0; }

// 0x4071a0
bool CEntity::IsInCurrentArea() {
    if (m_areaCode != gCurrArea && m_areaCode != 13)
        return false;
    return true;
}

// 0x4071c0
bool CEntity::IsInArea_4071c0(int area) {
    if (m_areaCode != area && m_areaCode != 13)
        return false;
    return true;
}
