// Unit 0x512af7-0x512c10: audio entity destructors (written as methods, see AEAudioEntity.h).
#include "AEAudioEntity.h"
#include "AESound.h"

extern char gVtbl_CAEAudioEntity[];           // 0x8a3170 CAEAudioEntity vtable
extern char gVtbl_CAEFrontendAudioEntity[];   // 0x8ad814
extern char gVtbl_CAEScriptAudioEntity[];     // 0x8ad81c

// 0x512b00
void CAEFrontendAudioEntity::Dtor_512b00() {
    *(void**)this = gVtbl_CAEFrontendAudioEntity;
    m_twinLoop2.~CAETwinLoopSoundEntity();
    m_twinLoop1.~CAETwinLoopSoundEntity();
    *(void**)this = gVtbl_CAEAudioEntity;
    ((CAESound_4fb*)((char*)this + 8))->~CAESound_4fb();
}

// 0x512b70
void CAEFrontendAudioEntity::Dtor_512b70() {
    *(void**)this = gVtbl_CAEAudioEntity;
    ((CAESound_4fb*)((char*)this + 8))->~CAESound_4fb();
}

// 0x512b80
void CAEScriptAudioEntity::Dtor_512b80() {
    *(void**)this = gVtbl_CAEScriptAudioEntity;
    *(void**)&m_explosion = gVtbl_CAEAudioEntity;
    ((CAESound_4fb*)((char*)&m_explosion + 8))->~CAESound_4fb();
    *(void**)&m_door = gVtbl_CAEAudioEntity;
    ((CAESound_4fb*)((char*)&m_door + 8))->~CAESound_4fb();
    *(void**)this = gVtbl_CAEAudioEntity;
    ((CAESound_4fb*)((char*)this + 8))->~CAESound_4fb();
}
