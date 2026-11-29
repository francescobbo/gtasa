#pragma once

#include "Vector.h"
#include "Entity.h"

struct CUnk4a7570_580 {
    void Func_4a7570(CVector* pos); // 0x4a7570
};

struct CColSphere_580 {
    float center[3];
    float radius;
    unsigned char mat, flag, light, pad;
    void Set(float r, const CVector& c, unsigned char m, unsigned char f, unsigned char l); // 0x41aa80
};

struct CColBox_580 {
    float min[3];
    float max[3];
    unsigned char mat, flag, light, pad;
    void Set(const CVector& mn, const CVector& mx, unsigned char m, unsigned char f, unsigned char l); // 0x410040
};

struct CVehDmg_580 {
    void InflictDamage(CEntity* damager, int weapon, float intensity, CVector at); // 0x711d10
};

struct CPhysSpeed_580 {
    CVector* GetSpeedAtPoint(CVector* out, CVector offset); // 0x553ca0
};

struct CEventGroupAdd_580 {
    void* Add(void* ev, bool unused); // 0x4b2b30
};
