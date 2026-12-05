// StaticObjects.h: placeholder classes of the global objects not identified yet, known only from their
// static initializers (ctor/dtor addresses and element sizes from the eh vector constructor iterator calls).
// Names: CStatic_<ctor> (CStatic_d<dtor> without a ctor). Objects whose dtor is empty share CStaticLifetimeAnchor.
// Fields: what the ctor stores.
// Identified and moved out: CWeapon (gSavedWeapons), CSprite2d (gFontSprites, gButtonSprites), CList,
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

// Unidentified globals whose only code is an empty destructor (atexit registration); one type for all of them.
struct CStaticLifetimeAnchor {
    ~CStaticLifetimeAnchor() {}
};

struct CStatic_d55f9b0 {
    ~CStatic_d55f9b0();         // 0x55f9b0
    int matrixLinks[0x1fc / 4]; // size from CMatrixLinkList
};

