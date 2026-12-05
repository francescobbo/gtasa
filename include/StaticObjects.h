// StaticObjects.h: placeholder classes of the global objects not identified yet, known only from their
// static initializers (ctor/dtor addresses and element sizes from the eh vector constructor iterator calls).
// Names: CStatic_<ctor> (CStatic_d<dtor> without a ctor, CStaticE_<initializer> for an object whose
// dtor is empty and whose address the initializer does not show). Fields: what the ctor stores.
// Identified and moved out: CWeapon (gSavedWeapons), CSprite2d (gFontSprites, gButtonSprites), CList_4b0300,
// CDelayedEvent / CDelayedGroupEvent, CAEPedSpeechSlot, CMatrix, CSector / CPtrList / CPtrListDouble (World),
// CBreakGroup_5b5, CPlantLocTri / CPlantColEntEntry, CGangInfo, CBrainEntry_657, tUserList,
// CFallingGlassPane, CStencilShadowObject, CWeaponEffects, CWeaponInfo, CPool_763530.
#pragma once

struct CStatic_4582c0 { // 0x34 bytes
    CStatic_4582c0();   // 0x4582c0
    ~CStatic_4582c0();  // 0x4582d0
    char pad_0[0x34];
};
typedef char CStatic_4582c0_size_check[sizeof(CStatic_4582c0) == 0x34 || sizeof(void*) != 4 ? 1 : -1];

// Provisional: audio unit emits only destructor registration and an empty destructor.
struct CAudioHardwareLifetimeAnchor {
    ~CAudioHardwareLifetimeAnchor() {}
};

// Provisional: collision audio emits destructor registration for an otherwise unknown object.
struct CCollisionAudioLifetimeAnchor {
    ~CCollisionAudioLifetimeAnchor() {}
};

struct CStaticE_89a1d0 {
    ~CStaticE_89a1d0() {}
};

struct CStaticE_89abe0 {
    ~CStaticE_89abe0() {}
};

struct CStaticE_89abf0 {
    ~CStaticE_89abf0() {}
};

struct CStatic_d55f9b0 {
    ~CStatic_d55f9b0();         // 0x55f9b0
    int matrixLinks[0x1fc / 4]; // size from CMatrixLinkList
};

struct CStaticE_89ad80 {
    ~CStaticE_89ad80() {}
};

struct CStatic_468200 { // 0x4 bytes
    CStatic_468200();   // 0x468200
    ~CStatic_468200();  // 0x43f6b0
    char pad_0[0x4];
};
typedef char CStatic_468200_size_check[sizeof(CStatic_468200) == 0x4 || sizeof(void*) != 4 ? 1 : -1];

struct CStaticE_89b900 {
    ~CStaticE_89b900() {}
};

struct CStaticE_89c140 {
    ~CStaticE_89c140() {}
};

struct CStaticE_89ca50 {
    ~CStaticE_89ca50() {}
};

struct CStaticE_89ca60 {
    ~CStaticE_89ca60() {}
};

struct CStaticE_89cae0 {
    ~CStaticE_89cae0() {}
};

struct CStaticE_89caf0 {
    ~CStaticE_89caf0() {}
};

struct CStaticE_89d130 {
    ~CStaticE_89d130() {}
};
