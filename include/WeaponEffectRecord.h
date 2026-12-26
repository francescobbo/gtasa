#pragma once
// one 0x18-byte row of gWeaponEffects_d162e8 (21 rows, indexed by CWeaponInfo's aim offset index):
// four floats, then four u16 at +0x10..+0x16; names not known.
struct WeaponEffectRecord {
    float field_0, field_4, field_8, field_c;
    unsigned short field_10, field_12, field_14, field_16;
};
typedef char WeaponEffectRecord_size_check[sizeof(WeaponEffectRecord) == 0x18 || sizeof(void*) != 4 ? 1 : -1];
extern WeaponEffectRecord gWeaponEffects_d162e8[21]; // 0xd162e8
