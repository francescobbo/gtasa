// StaticObjects.h: placeholder classes of the global objects not identified yet, known only from their
// static initializers (ctor/dtor addresses and element sizes from the eh vector constructor iterator calls).
// Names: CStatic_<ctor> (CStatic_d<dtor> without a ctor). Objects whose dtor is empty share CStaticLifetimeAnchor.
// Fields: what the ctor stores.
// Identified and moved out: CWeapon (gSavedWeapons), CSprite2d (gFontSprites, gButtonSprites), CList,
// CDelayedEvent / CDelayedGroupEvent, CAEPedSpeechSlot, CMatrix, CSector / CPtrList / CPtrListDouble (World),
// CBreakObject, CPlantLocTri / CPlantColEntEntry, CGangInfo, CBrainEntry_657, tUserList,
// CFallingGlassPane, CStencilShadowObject, CWeaponEffects, CWeaponInfo, CMemoryHeap, CPhoneBooth.
#pragma once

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


