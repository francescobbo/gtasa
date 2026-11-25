// units.txt row 0x4fef00-0x4ff2d9: CAETwinLoopSoundEntity (RTTI) - two looped sounds of one bank slot
// that alternate at random times. Fields by offset (include/AEAudioEntity.h).
#include "AEAudioEntity.h"
#include "AESound.h"
extern int gTimeInMs_c0fd78;               // 0xc0fd78
int Func_4e4240_4ff(int lo, int hi);       // 0x4e4240 (random in [lo, hi])
extern char gVtblTwinLoop_8a912c[];        // 0x8a912c CAETwinLoopSoundEntity vtable
extern char gVtblAudioEntity_8a3170[];     // 0x8a3170 CAEAudioEntity vtable

#define TWIN_S(o) (*(short*)((char*)this + (o)))
#define TWIN_P(o) (*(CAESound_4fb**)((char*)this + (o)))

// the destructor's body (stops both sounds, then the base's sound at +8); written as a method because a
// C++ destructor on these classes would also run inside CPed's hand-written teardown (Ped.cpp)
// 0x4fefa0
void CAETwinLoopSoundEntity::Dtor_4fefa0() {
    *(void**)this = gVtblTwinLoop_8a912c;
    if (field_88) {
        if (field_a0) {
            TWIN_P(0xa0)->StopSoundAndForget();
            field_a0 = 0;
        }
        if (field_a4) {
            TWIN_P(0xa4)->StopSoundAndForget();
            field_a4 = 0;
        }
        field_88 = 0;
    }
    *(void**)this = gVtblAudioEntity_8a3170;
    ((CAESound_4fb*)((char*)this + 8))->~CAESound_4fb();
}

// the other loop takes over the volume, the next switch at a random time in [+0x8e, +0x90] ms
// 0x4ff040
void CAETwinLoopSoundEntity::Func_4ff040() {
    if (!field_a0 || !field_a4)
        return;
    float* v0 = (float*)((char*)TWIN_P(0xa0) + 0x14);
    float* v1 = (float*)((char*)TWIN_P(0xa4) + 0x14);
    char& which = *((char*)this + 0x98);
    if (which) {
        *v1 = *v0;
        *v0 = -100.0f;
        which = 0;
    } else {
        *v0 = *v1;
        *v1 = -100.0f;
        which = 1;
    }
    *(int*)((char*)this + 0x94) = gTimeInMs_c0fd78 + Func_4e4240_4ff((unsigned short)TWIN_S(0x8e), (unsigned short)TWIN_S(0x90));
}

// 0x4ff0d0
char CAETwinLoopSoundEntity::DoSoundsSwitchThisFrame() {
    return (unsigned)gTimeInMs_c0fd78 > (unsigned)*(int*)((char*)this + 0x94);
}

// starts both loops (the second silent), the next switch at a random time in [+0x8e, +0x90] ms
// 0x4ff0e0
void CAETwinLoopSoundEntity::Play(CVector pos, float volume, float a2, float a3, float a4, short flags) {
    CAESound_4fb sound;
    if (field_a0)
        TWIN_P(0xa0)->StopSoundAndForget();
    if (field_a4)
        TWIN_P(0xa4)->StopSoundAndForget();
    short r = TWIN_S(0x9a);
    if (r == -1)
        r = (short)Func_4e4240_4ff(0, 99);
    sound.Initialise(TWIN_S(0x7c), TWIN_S(0x7e), this, pos.x, pos.y, pos.z, volume, a3, a2, a4, 0, flags | 0x24, 0.0f, 0);
    sound.field_5c = r;
    field_a0 = (int)gSoundManager_bf2278.RequestNewSound(&sound);
    r = TWIN_S(0x9c);
    if (r == -1)
        r = (short)Func_4e4240_4ff(0, 99);
    sound.Initialise(TWIN_S(0x7c), TWIN_S(0x80), this, pos.x, pos.y, pos.z, -100.0f, a3, a2, a4, 0, flags | 0x24, 0.0f, 0);
    sound.field_5c = r;
    field_a4 = (int)gSoundManager_bf2278.RequestNewSound(&sound);
    int now = gTimeInMs_c0fd78;
    *(int*)((char*)this + 0x94) = Func_4e4240_4ff(TWIN_S(0x8e), TWIN_S(0x90)) + now;
    *((unsigned char*)this + 0x98) = 1;
}

// a loop that ended is forgotten; the first one's update switches the loops when it is time
// 0x4ff290
void CAETwinLoopSoundEntity::Vfunc0(int sound, int playPos) {
    if ((short)playPos == -1) {
        if (sound == field_a0)
            field_a0 = 0;
        if (sound == field_a4)
            field_a4 = 0;
    }
    if (sound == field_a0 && (unsigned)gTimeInMs_c0fd78 > (unsigned)*(int*)((char*)this + 0x94))
        Func_4ff040();
}
