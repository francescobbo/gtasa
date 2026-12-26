#pragma once
// CProjectile (RTTI: vtable 0x8b1ecc, base CObject; build/classes.tsv). Its ctor is 0x5bb500 (Entity/Object/Projectile.cpp).
// 0x5bb5b0 is its deleting destructor: it sets the vtable, runs ~CObject and frees the object when bit 0 of the flags is set.
#include "Object.h"

class CProjectile : public CObject {
public:
    CProjectile(int model);                         // 0x5bb500
    ~CProjectile();                                 // 0x5bb5b0 deleting destructor (??_GCProjectile@@UAEPAXI@Z)
};
