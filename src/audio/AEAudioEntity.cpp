// units.txt row 0x512c10-0x512cae (class CAEAudioEntity): destructor bodies (methods, see AEAudioEntity.h).
#include "AEAudioEntity.h"
#include "AESound.h"
#include "Entity.h"

extern char gVtbl_CAEAudioEntity[];              // 0x8a3170 CAEAudioEntity vtable
extern char gVtbl_CAEGlobalWeaponAudioEntity[];  // 0x8ad824

// 0x512c10
void CAEGlobalWeaponAudioEntity::Dtor_512c10() {
    *(void**)this = gVtbl_CAEAudioEntity;
    ((CAESound_4fb*)((char*)this + 8))->~CAESound_4fb();
}

// 0x512c20
void CAEGlobalWeaponAudioEntity::Dtor_512c20() {
    *(void**)this = gVtbl_CAEAudioEntity;
    ((CAESound_4fb*)((char*)this + 8))->~CAESound_4fb();
}

// 0x512c30
void CAEGlobalWeaponAudioEntity::Dtor_512c30() {
    *(void**)this = gVtbl_CAEGlobalWeaponAudioEntity;
    if (field_a0)
        delete field_a0;
    *(void**)this = gVtbl_CAEAudioEntity;
    ((CAESound_4fb*)((char*)this + 8))->~CAESound_4fb();
}

// 0x512ca0
void CAEGlobalWeaponAudioEntity::Dtor_512ca0() {
    *(void**)this = gVtbl_CAEAudioEntity;
    ((CAESound_4fb*)((char*)this + 8))->~CAESound_4fb();
}
