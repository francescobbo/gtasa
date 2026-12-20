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
extern int gTranslationArray[54];                   // 0x945cc0
extern short gGroupCounts[60];             // 0xc9c018

// 0x406de0
float Abs_406de0(float a0) { return fabs(a0); }

// 0x406df0
float Floor_406df0(float a0) { return floor(a0); }

// 0x406e10
float Func_406e10(float a0) { return sqrt(a0); }

// 0x406e50
float Floor_406e50(float a0) { return floor(a0); }

// 0x406e70
float Func_406e70(float a0) { return sqrt(a0); }

// 0x406e90
float Abs_406e90(float a0) { return fabs(a0); }

// 0x406ea0 target: ??0CVector@@QAE@MMM@Z

// 0x406ec0 target: ?Magnitude2D@CVector@@QBEMXZ

// 0x406f00 target: ??ZCVector@@QAEAAU0@ABU0@@Z

// 0x406f30 target: ?MagnitudeSqrCall@CVector@@QBEMXZ
float CVector::MagnitudeSqrCall() const { return MagnitudeSqr(); } // the emitted copy of the inline MagnitudeSqr

// 0x406f70
float CBaseModelInfo::Func_406f70() { return (m_fDrawDistance * gCamera.LODDistMultiplier); }

// 0x406f90
void CBaseModelInfo::Func_406f90(char a0) { m_nAlpha = a0; }

unsigned HashKeyUpper(const char* s); // 0x54d090

// 0x406fd0
void CBaseModelInfo::SetModelName(const char* name) { m_nKey = HashKeyUpper(name); } // name: gta-reversed CBaseModelInfo::SetModelName (same behaviour)

// 0x407020
int Func_407020(int a0, int a1, int a2) { return gPedGroupModels[gTranslationArray[a2 + a0 * 2 + a0]][a1]; }

// 0x407050
bool IsGroupModelUnset_407050(int a0, int a1, int a2) { return gPedGroupModels[gTranslationArray[a2 + a0 * 2 + a0]][a1] == 2000; }

// 0x407080
int Func_407080(int a0, int a1) { return gCarGroupModels[a0][a1]; }

// 0x4070a0
bool IsPedGroupModelUnset_4070a0(int a0, int a1) { return gCarGroupModels[a0][a1] == 2000; }

// 0x4070c0
int Func_4070c0(int a0, int a1) { return gGroupCounts[gTranslationArray[a1 + a0 * 2 + a0]]; }

// 0x4070e0
int Func_4070e0(int a0) { return gPedGroupCounts[a0]; }

// 0x4070f0
bool IsModelInGroup(int group, unsigned model) {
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

// 0x406f60
unsigned CBaseModelInfo::GetNameKey_406f60() { return m_nKey; }

// 0x406fa0
CColModel* CBaseModelInfo::GetColModel_406fa0() { return m_pColModel; }

// 0x406fc0
RwObject* CBaseModelInfo::GetRwObject_406fc0() { return m_pRwObject; }

// 0x407180
RwObject* CEntity::GetRwObject_407180() { return m_rwObject; }

// 0x407190
CEntity* CEntity::GetLod_407190() { return m_lod; }
