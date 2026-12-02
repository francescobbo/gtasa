#include "Entity.h"
#include "AEAudioUtility.h"
#include "AEAudioHardware.h"
// Unit row 0x4f86c5-0x4fcb00 (no RTTI; between audio classes): the volume fader (CVolumeFader, AEVolumeFader.h), setters of an unknown class, sound-manager cancel.
#include <windows.h>
#include <mmsystem.h>
#include <dsound.h>
#include <math.h>
#include "AEVolumeFader.h"
#include "AEAudioEntity.h"
#include "AEAudioChannel.h"
#include "AESound.h"
#include "AudioEngine.h"
#include "Ped.h"
#include "Matrix.h"
#include "Unk_91c21c.h"
class CUnk_4f86c5_2;
// a sound (0x74; layout by offset in the functions below) and the sound manager (300 sounds from +4);
// class names unknown (no RTTI)
struct CAESoundT_4fb {
    void StopSound();
    void Func_4fb500();
    CAESoundT_4fb* Assign_4fb520(CAESoundT_4fb* o);
    void Func_4fb640();
    void Func_4fb6d0(CEntity* e);
    void Func_4fb700();
    void Func_4fb740(CVector v); // 0x4fb740
    void Func_4fb910();
    void Func_4fbd90(short slot, short sfx, void* owner, float x, float y, float z, float volume, float rollOff,
                     float speed, float a10, bool a11, unsigned short flags, float speedVar, short a14);
};
struct CAESoundManager_4fb {
    void Func_4fb340();
    void Terminate_4fb9b0();
    int Func_4fb390(short slot); // 0x4fb390
    int Func_4fb3f0(short event, void* owner);
    CAESoundT_4fb* Initialise_4fba20(CAESoundT_4fb* sound);
    void Func_4fbac0(short event, void* owner);
    void Func_4fbb90(short slot, bool stopNow);
    void CancelSoundsOwnedByAudioEntity(void* owner, bool stopNow);
    void Func_4fbf30(); // 0x4fbf30 per-frame update
};
struct CUnk_4e20f2_4fb { // the sound hardware object (AEAudioHardware.cpp)
    float GetSoundHeadroom(int a0, int a1);                    // 0x4e32a0
    void RequestVirtualChannelSoundInfo(unsigned short a0, short a1, short a2); // 0x4e32d0
};
void GetPositionRelativeToCamera(CUnk_4f86c5_2*, int*); // 0x4e2400

class CUnk_4f86c5 { // placeholder: class unknown (row 0x4f86c5)
public:
    void Func_4fad70(char a0);
    void Func_4fada0(short a0);
    void Func_4fadc0(short a0);
    void Func_4fadf0(short a0);
    void Func_4fae20(short a0);
    void Func_4fae40(short a0);
    void Func_4fae70(short a0);
    void Func_4fb380(char a0);
    void SetFlags(short a0, short a1);
    short field_0; // +0x0
    char pad_2[0x52];
    char field_54; // +0x54
    char pad_55[0x1];
    unsigned short field_56; // +0x56
    short field_58; // +0x58
    short field_5a; // +0x5a
    char pad_5c[0x2];
    short field_5e; // +0x5e
    char pad_60[0x8];
    short field_68; // +0x68
    char pad_6a[0x6];
    short field_70; // +0x70
    char pad_72[0x8c43];
    char field_8cb5; // +0x8cb5
};

class CUnk_4f86c5_2 { // placeholder: class unknown (row 0x4f86c5)
public:
    void Func_4fb190(CUnk_4f86c5_2* p0);
    int field_0; // +0x0
    int field_4; // +0x4
    int field_8; // +0x8
    char pad_c[0x18];
    int field_24; // +0x24
    int field_28; // +0x28
    int field_2c; // +0x2c
    char pad_30[0x26];
    char field_56; // +0x56
};



extern unsigned gTimeInMs_4fb;  // 0xc0fd74
extern signed char* gFrontendVolumes; // 0xc5d0fc per-event volume offsets
int RandomTrackIndex(int lo, int hi); // 0x4e4240 (random in [lo, hi])
void DisableHelicoptors(); // 0x5008d0
void EnableHelicoptors(); // 0x5008e0
bool BloodOn();     // 0x54d750
extern CAudioEngine gAudio; // 0x93c998

// the scripted sound events (script commands' audio event ids): mission sounds in bank slots 0x1a.. (0x4f80c0)
// or as this entity's own sound (0x4f7f30), front-end sounds, door / explosion / ambience sounds; +0x7d the
// event 0x3fb loop (bank 0x2c in slot 0x28) is on, +0x80 a start time, +0x84 / +0x88 volume and speed of
// event 0x68, +0x8c a mode, +0x110 the loop's entity
// 0x4f86d0
void CAEScriptAudioEntity::Func_4f86d0(int ev, float* pos, void* entity, float vol, float speed) {
    char* d = (char*)this;
    unsigned id = (unsigned short)ev;
    int sfx, slot, check;
    float vol2, a7, a8;
    a7 = 2.0f;
    if (id <= 1000) {
        if (id == 1000) {
            DisableHelicoptors();
            return;
        }
        if (id != 0x68 || !d[0x7d])
            return;
        if (!AESoundManager.Func_4fb460((short)ev, this, entity))
            Func_4f7f30(0x28, 0x2c, 1, (unsigned short)ev, pos, entity, vol, speed, 0, 2.5f);
        *(float*)(d + 0x84) = (float)gFrontendVolumes[id] + vol;
        *(float*)(d + 0x88) = speed;
        *(unsigned*)(d + 0x80) = gTimeInMs_4fb;
        return;
    }
    switch (id) {
    case 0x3e9:
        EnableHelicoptors();
        return;
    case 0x3ea:
        Func_4f7f30(2, 0x27, 0x40, (unsigned short)ev, pos, entity, 0.0f, 0.79f, 0x23, 1.0f);
        return;
    default:
        return;
    case 0x3ed:
    case 0x406:
    case 0x47f:
        Func_4f80c0(ev, pos, (int)entity, 1, 2, 0, 0.0f, 2.0f, 1.0f);
        return;
    case 0x3ee:
        AESoundManager.Func_4fbac0(0x3ed, this);
        return;
    case 0x3ef:
        a8 = 1.0f; slot = 2; sfx = 0;
        goto play2;
    case 0x3f0:
        AESoundManager.Func_4fbac0(0x3ef, this);
        return;
    case 0x3f1:
    case 0x474:
    case 0x47c:
        Func_4f7f30(2, 0x27, RandomTrackIndex(0x14, 0x1c), (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0, 1.0f);
        return;
    case 0x3f2:
        Func_4f80c0(ev, pos, (int)entity, RandomTrackIndex(0, 2), 3, 0, 0.0f, 2.0f, 1.0f);
        return;
    case 0x3f3:
    case 0x43f:
        Func_4f80c0(ev, pos, (int)entity, 3, 3, 0, 0.0f, 2.0f, 1.0f);
        return;
    case 0x3f4:
        if (AESoundManager.Func_4fb3f0((short)ev, this))
            return;
    case 0x416:
    case 0x42f:
        a8 = 1.0f; vol2 = 0.0f; check = 0; slot = 3; sfx = 4; a7 = 2.0f;
        break;
    case 0x3f6:
        a8 = 1.0f; slot = 3; sfx = 10;
        goto play2;
    case 0x3f8:
        Func_4f80c0(ev, pos, (int)entity, 8, 3, 0, 0.0f, 2.0f, 1.0f);
        return;
    case 0x3f9:
        a8 = 1.0f; vol2 = 0.0f; check = 0; slot = 3;
        sfx = RandomTrackIndex(3, 5);
        break;
    case 0x3fa:
    case 0x45d:
        a8 = 1.0f; slot = 3; sfx = 7;
        goto play2;
    case 0x3fb:
        if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x2c, 0x28)) {
            if (AESoundManager.Func_4fb390(0x28))
                AESoundManager.Func_4fbb90(0x28, 0);
            gAudioHardware_bd6f60.LoadSoundBank(0x2c, 0x28);
        }
        *(void**)(d + 0x110) = entity;
        d[0x7d] = 1;
        return;
    case 0x3fc:
        if (!d[0x7d] || AESoundManager.Func_4fb460((short)ev, this, entity))
            return;
        Func_4f7f30(0x28, 0x2c, 1, (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0, 2.5f);
        return;
    case 0x3fd:
        if (!d[0x7d])
            return;
        if (!entity)
            AESoundManager.Func_4fbac0(0x3fc, this);
        else
            AESoundManager.Func_4fbb20(0x3fc, this, entity);
        Func_4f7f30(0x28, 0x2c, 2, (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0, 2.5f);
        return;
    case 0x3fe:
        if (!d[0x7d])
            return;
        AESoundManager.Func_4fbb90(0x28, 1);
        Func_4f7f30(0x28, 0x2c, 3, (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0, 2.5f);
        *(void**)(d + 0x110) = 0;
        d[0x7d] = 0;
        return;
    case 0x401:
        a8 = 1.0f; slot = 3; sfx = 1;
        goto play2;
    case 0x402:
    case 0x441:
        a8 = 1.0f; vol2 = 0.0f; check = 0; slot = 3; sfx = 0;
        break;
    case 0x403:
        Func_4f7f30(2, 0x27, 0x13, (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0x46, 1.0f);
        return;
    case 0x404:
        if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0xf2, 0x1c)) {
            if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x159, 0x1c))
                return;
            Func_4f80c0(ev, pos, (int)entity, 3, 2, 0, 0.0f, 2.0f, 1.0f);
            return;
        }
    case 0x44e:
    case 0x456:
    case 0x465:
    case 0x480:
        a8 = 1.0f; vol2 = 0.0f; check = 0; slot = 2; sfx = 0; a7 = 2.0f;
        break;
    case 0x407:
        Func_4f80c0(ev, pos, (int)entity, RandomTrackIndex(2, 6), 3, 0, 0.0f, 2.0f, 1.0f);
        return;
    case 0x408:
    case 0x42a:
    case 0x432:
    case 0x442:
    case 0x461:
        a8 = 1.0f; vol2 = 0.0f; check = 0; slot = 3; sfx = 1;
        break;
    case 0x409:
    case 0x490:
        a8 = 1.0f; slot = 3; sfx = 0;
        goto play2;
    case 0x40a:
        if (!entity)
            AESoundManager.Func_4fbac0(0x409, this);
        else
            AESoundManager.Func_4fbb20(0x409, this, entity);
        return;
    case 0x40b:
    case 0x481:
        a8 = 1.0f;
        if (entity)
            pos = (float*)(((CEntity*)entity)->m_matrix ? &((CEntity*)entity)->m_matrix->pos : (CVector*)&((CEntity*)entity)->m_placement);
        goto door;
    case 0x40c:
    case 0x482:
        if (!entity) {
            m_door.AddAudioEvent_4e7310(0xa0, (CVector*)pos, 0.0f, 1.0f);
            return;
        }
        goto doorEntity;
    case 0x40f:
        a8 = 1.0f; check = 0; a7 = 1.0f; vol2 = 0.0f; sfx = 0x41;
        goto play5;
    case 0x411:
        a8 = 1.0f; vol2 = 0.0f; check = 0; slot = 3; sfx = 8;
        break;
    case 0x412:
    case 0x48f:
        Func_4f80c0(ev, pos, (int)entity, 0, 3, 1, 0.0f, 2.0f, 1.0f);
        *(unsigned*)(d + 0x80) = gTimeInMs_4fb;
        return;
    case 0x413:
        check = 1; slot = 3;
        goto play1;
    case 0x414:
        Func_4f80c0(ev, pos, (int)entity, 1, 3, 1, 0.0f, 2.0f, 1.0f);
        return;
    case 0x415:
        Func_4f80c0(ev, pos, (int)entity, 5, 3, 0, 0.0f, 2.0f, 1.0f);
        return;
    case 0x417:
    case 0x49a:
        Func_4f80c0(ev, pos, (int)entity, 3, 3, 1, 0.0f, 2.0f, 1.0f);
        return;
    case 0x418:
        Func_4f80c0(ev, pos, (int)entity, 7, 3, 1, 0.0f, 2.0f, 1.0f);
        return;
    case 0x419:
        a8 = 1.0f; vol2 = 0.0f; check = 1; slot = 3; sfx = 6;
        break;
    case 0x41a:
        Func_4f80c0(ev, pos, (int)entity, 9, 3, 1, 0.0f, 2.0f, 1.0f);
        return;
    case 0x41b:
        Func_4f80c0(ev, pos, (int)entity, 10, 3, 1, 0.0f, 2.0f, 1.0f);
        return;
    case 0x41c:
    case 0x41e:
        gAudio.ReportFrontendAudioEvent(0x28, 0.0f, 1.0f);
        return;
    case 0x41d:
    case 0x41f:
        gAudio.ReportFrontendAudioEvent(0xe, 0.0f, 1.0f);
        return;
    case 0x420:
        gAudio.ReportFrontendAudioEvent(0x2c, 0.0f, 1.0f);
        return;
    case 0x421:
        gAudio.ReportFrontendAudioEvent(0x2d, 0.0f, 1.0f);
        return;
    case 0x422:
    case 0x472:
    case 0x47d:
        a8 = 1.0f;
        goto frontend2b;
    case 0x423:
        a8 = 1.0f;
        goto play3;
    case 0x424:
    case 0x45b:
    case 0x494:
        Func_4f80c0(ev, pos, (int)entity, 2, 3, 0, 0.0f, 2.0f, 1.0f);
        return;
    case 0x425:
    case 0x45c:
        a8 = 1.0f; vol2 = 0.0f; check = 0; slot = 3; sfx = 3;
        break;
    case 0x426:
        gUnk_91c21c.Func_4e0f30(0x99);
        return;
    case 0x427:
    case 0x42d:
    case 0x435:
    case 0x44a:
    case 0x477:
    case 0x49e:
    case 0x4a0:
    case 0x4a2:
    case 0x4a4:
        gUnk_91c21c.ResetAndInit_4e0f40();
        return;
    case 0x428:
        Func_4f80c0(ev, pos, (int)entity, 6, 3, 0, 0.0f, 2.0f, 1.0f);
        return;
    case 0x429:
    case 0x460:
        Func_4f80c0(ev, pos, (int)entity, 0, 3, 0, 0.0f, 2.0f, 1.0f);
        return;
    case 0x42b:
        Func_4f80c0(ev, pos, (int)entity, 4, 3, 1, 0.0f, 2.0f, 1.0f);
        return;
    case 0x42c:
        gUnk_91c21c.Func_4e0f30(0x96);
        return;
    case 0x42e:
        Func_4f80c0(ev, pos, (int)entity, 6, 3, 0, 0.0f, 2.0f, 1.0f);
        return;
    case 0x430:
        Func_4f80c0(ev, pos, (int)entity, 2, 3, 0, 0.0f, 2.0f, 1.0f);
        return;
    case 0x431:
    case 0x497:
        Func_4f80c0(ev, pos, (int)entity, 5, 3, 0, 0.0f, 2.0f, 1.0f);
        return;
    case 0x433:
        a8 = 0.79f;
        goto play4;
    case 0x434:
        gUnk_91c21c.Func_4e0f30(0x8d);
        return;
    case 0x436:
        Func_4f80c0(ev, pos, (int)entity, 3, 3, 1, 0.0f, 2.0f, 1.0f);
        return;
    case 0x437:
        check = 1; slot = 2; a7 = 3.0f;
    play1:
        a8 = 1.0f; vol2 = 0.0f; sfx = 2;
        break;
    case 0x438:
        Func_4f80c0(ev, pos, (int)entity, 1, 2, 1, 0.0f, 3.0f, 1.0f);
        return;
    case 0x439:
        Func_4f80c0(ev, pos, (int)entity, 3, 2, 1, 0.0f, 3.0f, 1.0f);
        a7 = 3.0f;
        goto pair2;
    case 0x43a:
        AESoundManager.Func_4fbac0(0x439, this);
        Func_4f80c0(ev, pos, (int)entity, 4, 2, 1, 0.0f, 3.0f, 1.0f);
        return;
    case 0x43b:
        gAudio.ReportFrontendAudioEvent(1, 0.0f, 1.0f);
        return;
    case 0x43c:
        gAudio.ReportFrontendAudioEvent(2, 0.0f, 1.0f);
        return;
    case 0x43d:
        gAudio.ReportFrontendAudioEvent(4, 0.0f, 1.0f);
        return;
    case 0x43e:
        Func_4f80c0(ev, pos, (int)entity, 0, 3, 0, 0.0f, 2.0f, 1.0f);
        *(unsigned*)(d + 0x80) = gTimeInMs_4fb;
        d[0x7c] = 0;
        return;
    case 0x440:
        if (!entity)
            AESoundManager.Func_4fbac0(0x441, this);
        else
            AESoundManager.Func_4fbb20(0x441, this, entity);
        Func_4f80c0(ev, pos, (int)entity, 2, 3, 0, 0.0f, 2.0f, 1.0f);
        return;
    case 0x447:
        Func_4f7f30(2, 0x27, 0x41, (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0x10, 1.0f);
        return;
    case 0x449:
        gUnk_91c21c.Func_4e0f30(0x91);
        return;
    case 0x44c:
        if (!d[0x7e])
            Func_4f7f30(2, 0x27, 0x46, (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0x3e, 1.0f);
        else
            Func_4f7f30(2, 0x27, 0x45, (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0x3f, 1.0f);
        d[0x7e] = (char)((d[0x7e] + 1) % 2);
        return;
    case 0x44d:
        if (!d[0x7e])
            Func_4f7f30(2, 0x27, 0x46, (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0x19, 1.0f);
        else
            Func_4f7f30(2, 0x27, 0x45, (unsigned short)ev, pos, entity, 0.0f, 0.94f, 0x21, 1.0f);
        d[0x7e] = (char)((d[0x7e] + 1) % 2);
        return;
    case 0x44f:
    case 0x450:
    case 0x457:
    case 0x489:
        a8 = 1.0f; slot = 2; sfx = 1;
        goto play2;
    case 0x453:
        if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0xa7, 0x1c)) {
            if (!gAudioHardware_bd6f60.IsSoundBankLoaded(0x159, 0x1c))
                return;
            Func_4f80c0(ev, pos, (int)entity, 4, 2, 0, 0.0f, 2.0f, 1.0f);
            return;
        }
        sfx = 3; a7 = 2.0f;
        goto pair3;
    case 0x454:
        Func_4f80c0(ev, pos, (int)entity, 1, 2, 0, 0.0f, 2.0f, 1.0f);
        Func_4f80c0(ev, pos, (int)entity, 0, 2, 0, 0.0f, 2.0f, 1.0f);
        return;
    case 0x455:
        AESoundManager.Func_4fbac0(0x454, this);
    case 0x405:
    case 0x451:
        check = 0; slot = 2; a7 = 2.0f;
        goto play1;
    case 0x459:
        Func_4f80c0(ev, pos, (int)entity, 0, 3, 1, -18.0f, 2.0f, 1.0f);
        *(float*)(d + 0x8c) = 1.0f;
        return;
    case 0x45a:
    case 0x45f:
        *(float*)(d + 0x8c) = 2.0f;
        return;
    case 0x45e:
        Func_4f80c0(ev, pos, (int)entity, 1, 3, 1, -18.0f, 2.0f, 1.0f);
        *(float*)(d + 0x8c) = 1.0f;
        return;
    case 0x462:
        Func_4f80c0(ev, pos, (int)entity, 2, 3, 1, 0.0f, 2.0f, 1.0f);
        return;
    case 0x463:
    case 0x49b:
        Func_4f80c0(ev, pos, (int)entity, 4, 3, 0, 0.0f, 2.0f, 1.0f);
        return;
    case 0x464:
        a8 = 1.0f; vol2 = 0.0f; check = 1; slot = 3; sfx = 5;
        break;
    case 0x466:
        sfx = 1;
        goto pair1;
    case 0x467:
        AESoundManager.Func_4fbac0(0x466, this);
        Func_4f80c0(ev, pos, (int)entity, 2, 2, 0, 0.0f, 2.0f, 1.0f);
        return;
    case 0x468:
        sfx = 2;
    pair1:
        Func_4f80c0(ev, pos, (int)entity, sfx, 2, 0, 0.0f, 2.0f, 1.0f);
        a7 = 2.0f;
    pair2:
        sfx = 0;
    pair3:
        Func_4f80c0(ev, pos, (int)entity, sfx, 2, 0, 0.0f, a7, 1.0f);
        return;
    case 0x469:
        if (!entity)
            AESoundManager.Func_4fbac0(0x468, this);
        else
            AESoundManager.Func_4fbb20(0x468, this, entity);
        vol2 = 0.0f; check = 0; slot = 2; sfx = 3; a7 = 2.0f; a8 = 1.0f;
        break;
    case 0x46a:
        Func_4f7f30(5, 0x8f, 0x3a, (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0, 1.0f);
        a8 = 1.0f; check = 0; a7 = 1.0f; vol2 = 0.0f; sfx = 0x28;
        goto play5;
    case 0x46b:
        Func_4f7f30(2, 0x27, 0x21, (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0, 1.0f);
        Func_4f7f30(2, 0x27, 0x32, (unsigned short)ev, pos, entity, 0.0f, 0.79f, 0x16, 1.0f);
        return;
    case 0x46c:
        if (entity) {
            gAudio.ReportWeaponEvent(0x91, 0x2b, (int)entity);
            return;
        }
        a8 = 1.0f; check = 0; a7 = 1.0f; vol2 = 0.0f; entity = 0; sfx = 0x2d;
        goto play5;
    case 0x46d:
        gAudio.ReportFrontendAudioEvent(0x2e, 0.0f, 1.0f);
        return;
    case 0x46e:
        gAudio.ReportFrontendAudioEvent(0x10, 0.0f, 1.0f);
        return;
    case 0x46f:
        Func_4f7f30(5, 0x8f, 0x22, (unsigned short)ev, pos, entity, 5.0f, 1.0f, 0, 1.0f);
        a8 = 1.0f; check = 0; a7 = 1.0f; vol2 = 0.0f; sfx = 0x28;
        goto play5;
    case 0x470:
        a8 = 1.0f; check = 0; a7 = 1.0f; sfx = 0x52; vol2 = -3.0f;
        goto play5;
    case 0x471:
        a8 = 1.12f;
        goto frontend2b;
    case 0x473:
        a8 = 1.26f;
    frontend2b:
        gAudio.ReportFrontendAudioEvent(0x2b, 0.0f, a8);
        return;
    case 0x475:
        Func_4f7f30(2, 0x27, RandomTrackIndex(0x14, 0x1c), (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0, 1.0f);
        Func_4f7f30(2, 0x27, 0x41, (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0, 1.0f);
        return;
    case 0x476:
        gUnk_91c21c.Func_4e0f30(0xa0);
        return;
    case 0x478:
        if (!entity) {
            gAudio.ReportWaterSplashAtPosition(*(CVector*)pos, -6.0f);
            return;
        }
        gAudio.ReportWaterSplash((CPed*)entity, -6.0f, 0);
        return;
    case 0x479:
        Func_4f7f30(2, 0x27, 0x13, (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0x41, 1.0f);
        return;
    case 0x47b:
        if (AESoundManager.Func_4fb3f0((short)ev, this))
            return;
        Func_4f7f30(0x11, 0x4a, 7, (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0, 1.0f);
        *(unsigned*)(d + 0x80) = gTimeInMs_4fb;
        return;
    case 0x47e:
        gAudio.ReportFrontendAudioEvent(7, 0.0f, 1.0f);
        return;
    case 0x483:
        Func_4f80c0(ev, pos, (int)entity, 0, 2, 0, 0.0f, 2.0f, 1.0f);
        return;
    case 0x484:
        a8 = 1.0f; vol2 = 0.0f; check = 0; slot = 2; sfx = 1;
        break;
    case 0x485:
        if (!entity)
            return;
        gAudio.ReportWeaponEvent(0x91, 0x1f, (int)entity);
        return;
    case 0x486:
        Func_4f80c0(ev, pos, (int)entity, 3, 3, 0, 0.0f, 2.0f, 1.0f);
        return;
    case 0x487:
        if (entity)
            pos = (float*)(((CEntity*)entity)->m_matrix ? &((CEntity*)entity)->m_matrix->pos : (CVector*)&((CEntity*)entity)->m_placement);
        m_explosion.AddAudioEvent_4e76c0(0x81, (CVector*)pos, 0.0f);
        return;
    case 0x48a:
        if (!entity)
            AESoundManager.Func_4fbac0(0x489, this);
        else
            AESoundManager.Func_4fbb20(0x489, this, entity);
        return;
    case 0x48b:
        Func_4f7f30(0x29, 0, 0, (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0, 1.0f);
        return;
    case 0x48c: {
        CVector v;
        v.x = -1.0f;
        v.z = 0.0f;
        v.y = 0.0f;
        Func_4f80c0(ev, (float*)&v, 0, 0, 3, 0, 0.0f, 2.0f, 1.0f);
        v.x = 1.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        Func_4f80c0(ev, (float*)&v, 0, 1, 3, 0, 0.0f, 2.0f, 1.0f);
        return;
    }
    case 0x48d:
        a8 = 0.79f;
        if (entity)
            pos = (float*)(((CEntity*)entity)->m_matrix ? &((CEntity*)entity)->m_matrix->pos : (CVector*)&((CEntity*)entity)->m_placement);
    door:
        m_door.AddAudioEvent_4e7310(0x9f, (CVector*)pos, 0.0f, a8);
        return;
    case 0x48e:
        if (!entity) {
            m_door.AddAudioEvent_4e7310(0xa0, (CVector*)pos, 0.0f, 1.0f);
            return;
        }
    doorEntity:
        m_door.AddAudioEvent_4e7310(0xa0, (((CEntity*)entity)->m_matrix ? &((CEntity*)entity)->m_matrix->pos : (CVector*)&((CEntity*)entity)->m_placement), 0.0f, 1.0f);
        return;
    case 0x491:
        Func_4f80c0(ev, pos, (int)entity, 1, 3, 0, 0.0f, 2.0f, 1.0f);
        return;
    case 0x492:
        a8 = 1.0f; vol2 = 0.0f; check = 0; slot = 3; sfx = 6;
        break;
    case 0x493:
        a8 = 1.0f;
    play4:
        Func_4f80c0(ev, pos, (int)entity, 1, 3, 0, 0.0f, 2.0f, a8);
        return;
    case 0x495:
        vol2 = 0.0f; check = 0; slot = 3; sfx = 5; a8 = 0.67f;
        break;
    case 0x496:
        a8 = 0.79f;
    play3:
        slot = 3; sfx = 5;
    play2:
        Func_4f80c0(ev, pos, (int)entity, sfx, slot, 0, 0.0f, 2.0f, a8);
        return;
    case 0x498:
        vol2 = 0.0f; check = 1; slot = 3; sfx = 8; a8 = 0.38f;
        break;
    case 0x499:
        Func_4f80c0(ev, pos, (int)entity, 0, 3, 1, 0.0f, 2.0f, 1.0f);
        *(unsigned*)(d + 0x80) = gTimeInMs_4fb;
        return;
    case 0x49c:
        vol2 = 0.0f; check = 0; slot = 3; sfx = 7; a8 = 1.0f;
        break;
    case 0x49d:
        gUnk_91c21c.Func_4e0f30(0xac);
        return;
    case 0x49f:
        gUnk_91c21c.Func_4e0f30(0x95);
        return;
    case 0x4a1:
        gUnk_91c21c.Func_4e0f30(0x8e);
        return;
    case 0x4a3:
        gUnk_91c21c.Func_4e0f30(0xa1);
        return;
    case 0x4a5:
        if (!BloodOn() || !entity || (((CEntity*)entity)->m_typeStatus & 7) != 3)
            return;
        ((CPed*)entity)->m_audio.Func_4ed9e0(0x77, 0.0f, 1.0f, (int)entity, 0, 0, 0);
        return;
    case 0x4a6:
        a8 = 1.0f; check = 0; a7 = 1.0f; vol2 = 0.0f;
        sfx = RandomTrackIndex(0x4e, 0x50);
    play5:
        // here a7 / vol2 / check / a8 are the 0x4f7f30 arguments a7 / a6 / a8 / a9
        Func_4f7f30(5, 0x8f, sfx, (unsigned short)ev, pos, entity, vol2, a7, check, a8);
        return;
    }
    Func_4f80c0(ev, pos, (int)entity, sfx, slot, check, vol2, a7, a8);
}

// 0x4fa4e0
void CAEScriptAudioEntity::ReportMissionAudioEventAtPosition(int ev, float* pos) { Func_4f86d0(ev, pos, 0, 0.0f, 1.0f); }

// as 0x4fa4e0 for an entity a1, at position (-1000, -1000, -1000)
// 0x4fa510
void CAEScriptAudioEntity::ReportMissionAudioEvent(int ev, void* entity, float a2, float a3) {
    float pos[3];
    pos[2] = pos[1] = pos[0] = -1000.0f;
    Func_4f86d0(ev, pos, entity, a2, a3);
}

// 0x4fa550
bool Func_4fa550(float a, float b, float eps) { return fabsf(a - b) < eps; }

// 0x4fa580
CVolumeFader::CVolumeFader() {
    m_hThread = INVALID_HANDLE_VALUE;
    m_nThreadId = 0;
    m_bInitialised = m_bRunning = field_80a = field_80b = 0;
    field_80c = 0;
    m_nTime = 0;
    m_nNumAvailableBuffers = 0;
}

// 0x4fa5b0
CVolumeFader::~CVolumeFader() {}

// 0x4fa5e0
void CVolumeFader::Start() {
    m_bRunning = true;
    ResumeThread(m_hThread);
}

// 0x4fa600
void CVolumeFader::Shutdown() { m_bRunning = false; }

// 0x4fa610
DWORD CVolumeFader::WaitForThread() { return WaitForSingleObject(m_hThread, INFINITE); }

// a fade of buffer from its volume now to volume (dB) over a2 ms (-2 / -1: 20/28 or 20/30 ms by the
// buffer's caps), stopping the buffer at the end when a3; false when none is started
bool Func_4fa550(float a, float b, float eps); // 0x4fa550
// 0x4fa620
bool CVolumeFader::Fade(void* buffer, float volume, int a2, int a3) {
    bool found = false;
    if (!m_bInitialised || field_814)
        return false;
    DWORD status;
    ((IDirectSoundBuffer*)buffer)->GetStatus(&status);
    if (!(status & DSBSTATUS_PLAYING))
        return false;
    LONG v;
    ((IDirectSoundBuffer*)buffer)->GetVolume(&v);
    float now = (float)(v / 100.0);
    if (now == volume || Func_4fa550(now, volume, 0.1f)) {
        if ((char)a3)
            ((IDirectSoundBuffer*)buffer)->Stop();
        return true;
    }
    short duration = (short)a2;
    int idx = a3;
    int i;
    int count = m_nNumAvailableBuffers;
    for (i = 0; i < count; i++) {
        tVolumeFade* f = &m_aFades[i];
        if (f->state == 0) {
            if (!found) {
                found = true;
                idx = i;
            }
        } else if (f->state == 1 && f->buffer == buffer && (unsigned)(f->startTime - m_nTime + duration) > 1) {
            found = true;
            idx = i;
            break;
        }
    }
    if (!found)
        return false;
    tVolumeFade* f = &m_aFades[idx];
    if (f->state == 1) {
        if (f->stopAtEnd)
            return true;
    } else {
        gNumSoundChannelsUsed++;
        ((IDirectSoundBuffer*)buffer)->AddRef();
        f->buffer = (IDirectSoundBuffer*)buffer;
    }
    f->current = now;
    f->start = now;
    f->stopAtEnd = (char)a3;
    f->target = volume;
    f->delta = volume - now;
    if (duration == -2)
        duration = (short)((status & DSBSTATUS_LOOPING) != DSBSTATUS_LOOPING) * 8 + 0x14;
    else if (duration == -1)
        duration = (short)((-(short)((status & DSBSTATUS_LOOPING) != DSBSTATUS_LOOPING) & 10) + 0x14);
    f->duration = duration;
    f->startTime = m_nTime;
    f->state = 1;
    return found;
}

// cancels the fades running on buffer
// 0x4fa800
void CVolumeFader::CancelBufferFades(void* buffer) {
    if (field_814)
        return;
    for (int i = 0; i < 0x40; i++) {
        if (m_aFades[i].state == 1 && m_aFades[i].buffer == buffer)
            m_aFades[i].state = 2;
    }
}

// sets a buffer's volume (dB) now; cancels a running fade on it unless the target is (nearly) the same
// 0x4fa860
void CVolumeFader::SetVolume(void* buffer, float volume) {
    if (!field_814) {
        for (int i = 0; i < 0x40; i++) {
            if (m_aFades[i].state == 1 && m_aFades[i].buffer == buffer) {
                if (m_aFades[i].stopAtEnd)
                    return;
                if (volume == m_aFades[i].target)
                    return;
                float d = m_aFades[i].target - volume;
                d = fabsf(d);
                if (d < 0.01f)
                    return;
                m_aFades[i].state = 2;
                break;
            }
        }
    }
    ((IDirectSoundBuffer*)buffer)->SetVolume((LONG)(volume * 100.0));
}

// one pass of the fade thread's loop (0x4faab0) without the sleep
// 0x4fa900
void CVolumeFader::Service() {
    LONG vol = 0;
    m_nTime = (unsigned)CAEAudioUtility::GetCurrentTimeInMS();
    tVolumeFade* f = m_aFades;
    for (int i = 0x40; i; i--, f++) {
        if (f->state == 1 && f->buffer) {
            if (m_nTime < f->startTime)
                continue;
            unsigned elapsed = m_nTime - f->startTime;
            unsigned duration = f->duration;
            if (elapsed >= duration) {
                f->buffer->GetVolume(&vol);
                float v = (float)(vol / 100.0);
                if (!f->stopAtEnd && f->current != v && !Func_4fa550(v, f->current, 0.01f))
                    goto release; // changed by someone else: leave it
                f->buffer->SetVolume((LONG)(f->target * 100.0));
                if (f->stopAtEnd)
                    f->buffer->Stop();
                goto release;
            } else {
                float e = (float)(f->delta / 20.0);
                float p = (float)pow(10.0, (double)e);
                p = (float)(p - 1.0);
                float r = (float)(p * ((double)elapsed / (int)duration));
                r = (float)(1.0 + r);
                r = (float)log10(r);
                r = (float)(r * 20.0 + f->start);
                f->current = r;
                f->buffer->SetVolume((LONG)(r * 100.0));
            }
        } else if (f->state == 2) {
        release:
            gNumSoundChannelsUsed--;
            if (f->buffer)
                f->buffer->Release();
            f->state = 0;
            f->buffer = 0;
        }
    }
}

// 0x4faab0
DWORD VolumeFadeThread_4faab0(void* param) { // sic: cdecl (plain ret) passed to CreateThread
    CVolumeFader* self = (CVolumeFader*)param;
    while (self->m_bRunning) {
        LONG vol = 0;
        unsigned now = (unsigned)CAEAudioUtility::GetCurrentTimeInMS();
        self->m_nTime = now;
        tVolumeFade* f = self->m_aFades;
        for (int i = 0; i < 0x40; i++, f++) {
            if (f->state == 1 && f->buffer) {
                now = self->m_nTime;
                if (now < f->startTime)
                    continue;
                unsigned elapsed = now - f->startTime;
                if (elapsed >= f->duration) {
                    f->buffer->GetVolume(&vol);
                    float v = (float)(vol / 100.0);
                    bool set = true;
                    if (!f->stopAtEnd && v != f->current) {
                        float d = v - f->current;
                        d = fabsf(d);
                        if (d >= 0.01f)
                            set = false; // changed by someone else: leave it
                    }
                    if (set) {
                        f->buffer->SetVolume((LONG)(100.0 * f->target));
                        if (f->stopAtEnd)
                            f->buffer->Stop();
                    }
                    gNumSoundChannelsUsed--;
                    if (f->buffer)
                        f->buffer->Release();
                    f->state = 0;
                    f->buffer = 0;
                } else {
                    float e = (float)(f->delta / 20.0);
                    float p = (float)pow(10.0, (double)e);
                    p = (float)(p - 1.0);
                    float r = (float)(p * ((double)elapsed / f->duration));
                    r = (float)(1.0 + r);
                    r = (float)log10(r);
                    r = (float)(r * 20.0 + f->start);
                    f->current = r;
                    f->buffer->SetVolume((LONG)(r * 100.0));
                }
            } else if (f->state == 2) {
                gNumSoundChannelsUsed--;
                if (f->buffer)
                    f->buffer->Release();
                f->state = 0;
                f->buffer = 0;
            }
        }
        Sleep(1);
    }
    return 0;
}

// creates the fade thread (suspended; 0x4fa5e0 resumes it)
// 0x4faca0
bool CVolumeFader::Initialise() {
    tVolumeFade* f = m_aFades;
    for (int i = 0; i < 0x40; i++) {
        f[i].state = 0;
        f[i].buffer = 0;
    }
    HANDLE h = CreateThread(0, 0, (LPTHREAD_START_ROUTINE)VolumeFadeThread_4faab0, this, CREATE_SUSPENDED, &m_nThreadId);
    m_hThread = h;
    if (h == INVALID_HANDLE_VALUE) {
        m_bInitialised = 0;
        return false;
    }
    SetThreadPriority(h, THREAD_PRIORITY_NORMAL);
    field_814 = 0;
    m_bInitialised = 1;
    return true;
}

// 0x4fad70
void CUnk_4f86c5::Func_4fad70(char a0) { field_54 = a0; }

// 0x4fada0
void CUnk_4f86c5::Func_4fada0(short a0) { field_58 = a0; }

// 0x4fadc0
void CUnk_4f86c5::Func_4fadc0(short a0) { field_5a = a0; }

// 0x4fadf0
void CUnk_4f86c5::Func_4fadf0(short a0) { field_5e = a0; }

// 0x4fae20
void CUnk_4f86c5::Func_4fae20(short a0) { field_68 = a0; }

// 0x4fae40
void CUnk_4f86c5::Func_4fae40(short a0) { field_70 = a0; }

// 0x4fae70
void CUnk_4f86c5::Func_4fae70(short a0) { field_0 = a0; }

// the copy constructor: every field but +0x5a / +0x6a, the entity reference re-registered
// 0x4fae80 target: ??0CAESound@@QAE@ABU0@@Z
CAESound::CAESound(const CAESound& o) {
    m_SoundID = o.m_SoundID;
    field_2 = o.field_2;
    m_AudioEntity = o.m_AudioEntity;
    m_Event = o.m_Event;
    m_ClientVariable = o.m_ClientVariable;
    m_Volume = o.m_Volume;
    m_RollOffFactor = o.m_RollOffFactor;
    m_Speed = o.m_Speed;
    m_SpeedVariance = o.m_SpeedVariance;
    field_24 = o.field_24;
    field_30 = o.field_30;
    m_LastFrameUpdatedAt = o.m_LastFrameUpdatedAt;
    m_CurrTimeUpdateMs = o.m_CurrTimeUpdateMs;
    m_PrevTimeUpdateMs = o.m_PrevTimeUpdateMs;
    m_CurrCamDist = o.m_CurrCamDist;
    m_PrevCamDist = o.m_PrevCamDist;
    m_Doppler = o.m_Doppler;
    m_FrameDelay = o.m_FrameDelay;
    m_Flags = o.m_Flags;
    m_IsInUse = o.m_IsInUse;
    m_PlayTime = o.m_PlayTime;
    m_IsPhysicallyPlaying = o.m_IsPhysicallyPlaying;
    m_ListenerVolume = o.m_ListenerVolume;
    m_ListenerSpeed = o.m_ListenerSpeed;
    m_HasRequestedStopped = o.m_HasRequestedStopped;
    m_Headroom = o.m_Headroom;
    m_Length = o.m_Length;
    m_PhysicalEntity = 0;
    if (o.m_PhysicalEntity) {
        m_PhysicalEntity = o.m_PhysicalEntity;
        ((CEntity*)o.m_PhysicalEntity)->RegisterReference((void**)&m_PhysicalEntity);
    }
}

// 0x4fafa0
void CAESoundT_4fb::StopSound() {
    *(short*)((char*)this + 0x68) = 1;
    void** e = (void**)((char*)this + 8);
    if (*e) {
        ((CEntity*)*e)->CleanUpOldReference(e);
        *e = 0;
    }
}

// 0x4fae50
CAESoundChannelSlot::~CAESoundChannelSlot() {}

// 0x4fb0f0
void CUnk_4f86c5::SetFlags(short a0, short a1) {
    if (a1) {
        field_56 |= a0;
        return;
    }
    field_56 &= ~a0;
}

// advances the play position (+0x5c) by the speed times frameTime; past length it loops to loopStart
// (-1: ends); -1 once the sound is to be stopped (+0x68)
// 0x4fb120
void CAESound::Func_4fb120(short length, short loopStart, short frameTime) {
    m_Length = length;
    if (m_IsPhysicallyPlaying)
        return;
    if (m_HasRequestedStopped) {
        m_PlayTime = -1;
        return;
    }
    m_PlayTime = (short)(int)(m_ListenerSpeed * frameTime + m_PlayTime);
    if (m_PlayTime >= length) {
        if (loopStart == -1)
            m_PlayTime = -1;
        else
            m_PlayTime = m_PlayTime % length + loopStart;
    }
}

// 0x4fb190
void CUnk_4f86c5_2::Func_4fb190(CUnk_4f86c5_2* p0) {
    if (!(field_56 & 1)) {
        GetPositionRelativeToCamera(p0, &field_24);
        return;
    }
    p0->field_0 = field_24;
    p0->field_4 = field_28;
    p0->field_8 = field_2c;
}

float RandomFloatInRange(float lo, float hi); // 0x4e4280
// 0x4fb1d0
void CAESound::UpdateSpeed_4fb1d0() {
    if (m_SpeedVariance > 0.0f && m_Speed > m_SpeedVariance)
        m_ListenerSpeed = RandomFloatInRange((float)(m_SpeedVariance * -1.0), m_SpeedVariance) + m_Speed;
    else
        m_ListenerSpeed = m_Speed;
}

float GetDopplerRelativeFrequency(float a, float b, int t0, int t1, float c); // 0x4e2110 the doppler factor
// 0x4fb250
float CAESound::Func_4fb250() {
    if (m_Flags & 1)
        return m_ListenerSpeed;
    float speed = m_ListenerSpeed;
    int t0 = m_CurrTimeUpdateMs;
    float c = m_Doppler;
    float b = m_CurrCamDist;
    int t1 = m_PrevTimeUpdateMs;
    float a = m_PrevCamDist;
    speed *= GetDopplerRelativeFrequency(a, b, t1, t0, c);
    return speed;
}

// 0x4fb2e0 target: ??_ECAESoundChannelSlot@@QAEPAXI@Z

// 0x4fb340
void CAESoundManager_4fb::Func_4fb340() {
    char* s = (char*)this + 4;
    for (int n = 300; n; n--, s += 0x74) {
        void** e = (void**)(s + 8);
        if (*(short*)(s + 0x58)) {
            void* ent = *e;
            *(short*)(s + 0x68) = 1;
            if (ent) {
                ((CEntity*)ent)->CleanUpOldReference(e);
                *e = 0;
            }
        }
    }
}

// 0x4fb380
void CUnk_4f86c5::Func_4fb380(char a0) { field_8cb5 = a0; }

// sound manager (0xbf2278): 300 sounds of 0x74 from +8 (owner +8, entity +0xc, flags +0x5a,
// used +0x5c, cancel +0x6c). Fields by offset.

// 0 none, 1 a sound of bank slot `slot` is active, 2 one of them is playing
// 0x4fb390
int CAESoundManager_4fb::Func_4fb390(short slot) {
    bool found = false;
    for (short i = 0; i < 300; i++) {
        char* s = (char*)this + i * 0x74;
        if (*(short*)(s + 0x5c) && *(short*)(s + 4) == slot) {
            if (*(short*)(s + 0x62))
                return 2;
            found = true;
        }
    }
    if (found)
        return 1;
    return 0;
}

// 0 none, 1 a sound of (event, entity) is active, 2 one of them is playing
// 0x4fb3f0
int CAESoundManager_4fb::Func_4fb3f0(short event, void* owner) {
    char found = 0;
    for (short i = 0; i < 300; i++) {
        char* s = (char*)this + i * 0x74;
        if (*(short*)(s + 0x5c) && *(int*)(s + 0x10) == event && *(void**)(s + 8) == owner) {
            if (*(short*)(s + 0x62))
                return 2;
            found = 1;
        }
    }
    if (found)
        return 1;
    else
        return 0;
}

// 0 none, 1 a sound of (event, owner, entity) is active, 2 one of them is playing
// 0x4fb460
int CAESoundManager::Func_4fb460(short event, void* owner, void* entity) {
    char found = 0;
    for (short i = 0; i < 300; i++) {
        if (m_sounds[i].m_IsInUse && m_sounds[i].m_Event == event && m_sounds[i].m_AudioEntity == owner &&
            (void*)m_sounds[i].m_PhysicalEntity == entity) {
            if (m_sounds[i].m_IsPhysicallyPlaying)
                return 2;
            found = 1;
        }
    }
    if (found)
        return 1;
    return 0;
}

// 0x4fb4d0
short CAESoundManager::Func_4fb4d0(short channel) {
    int i = (short)(channel - field_2);
    if (i < 0 || i >= field_0)
        return -1;
    return field_87f4[i];
}

// 0x4fb500
void CAESoundT_4fb::Func_4fb500() {
    void** e = (void**)((char*)this + 8);
    if (*e) {
        ((CEntity*)*e)->CleanUpOldReference(e);
        *e = 0;
    }
}

// the sound copied, its entity reference re-registered
// 0x4fb520
CAESoundT_4fb* CAESoundT_4fb::Assign_4fb520(CAESoundT_4fb* o) {
    if (o == this)
        return this;
    char* d = (char*)this;
    char* s = (char*)o;
    void** e = (void**)(d + 8);
    if (*e) {
        ((CEntity*)*e)->CleanUpOldReference(e);
        *e = 0;
    }
    *(short*)d = *(short*)s;
    *(short*)(d + 2) = *(short*)(s + 2);
    *(int*)(d + 4) = *(int*)(s + 4);
    *(int*)(d + 0xc) = *(int*)(s + 0xc);
    *(float*)(d + 0x10) = *(float*)(s + 0x10);
    *(float*)(d + 0x14) = *(float*)(s + 0x14);
    *(float*)(d + 0x18) = *(float*)(s + 0x18);
    *(float*)(d + 0x1c) = *(float*)(s + 0x1c);
    *(float*)(d + 0x20) = *(float*)(s + 0x20);
    *(int*)(d + 0x24) = *(int*)(s + 0x24);
    *(int*)(d + 0x28) = *(int*)(s + 0x28);
    *(int*)(d + 0x2c) = *(int*)(s + 0x2c);
    *(int*)(d + 0x30) = *(int*)(s + 0x30);
    *(int*)(d + 0x34) = *(int*)(s + 0x34);
    *(int*)(d + 0x38) = *(int*)(s + 0x38);
    *(int*)(d + 0x3c) = *(int*)(s + 0x3c);
    *(int*)(d + 0x40) = *(int*)(s + 0x40);
    *(int*)(d + 0x44) = *(int*)(s + 0x44);
    *(float*)(d + 0x48) = *(float*)(s + 0x48);
    *(float*)(d + 0x4c) = *(float*)(s + 0x4c);
    *(float*)(d + 0x50) = *(float*)(s + 0x50);
    d[0x54] = s[0x54];
    *(short*)(d + 0x56) = *(short*)(s + 0x56);
    *(short*)(d + 0x58) = *(short*)(s + 0x58);
    *(short*)(d + 0x5c) = *(short*)(s + 0x5c);
    *(short*)(d + 0x5e) = *(short*)(s + 0x5e);
    *(int*)(d + 0x60) = *(int*)(s + 0x60);
    *(int*)(d + 0x64) = *(int*)(s + 0x64);
    *(short*)(d + 0x68) = *(short*)(s + 0x68);
    *(int*)(d + 0x6c) = *(int*)(s + 0x6c);
    *(short*)(d + 0x70) = *(short*)(s + 0x70);
    *e = 0;
    if (*(void**)(s + 8)) {
        *e = *(void**)(s + 8);
        ((CEntity*)*(void**)(s + 8))->RegisterReference(e);
    }
    return this;
}

extern CUnk_4e20f2_4fb gHardware_4fb; // 0xbd6f60
float RandomFloatInRange(float lo, float hi); // 0x4e4280
// 0x4fb640
void CAESoundT_4fb::Func_4fb640() {
    char* d = (char*)this;
    *(unsigned short*)(d + 0x5e) = 0;
    *(unsigned short*)(d + 0x68) = 0;
    *(unsigned short*)(d + 0x58) = 1;
    *(unsigned short*)(d + 0x5a) = 0;
    *(float*)(d + 0x6c) = gHardware_4fb.GetSoundHeadroom(*(unsigned short*)(d + 2), *(unsigned short*)d);
    if (0.0f < *(float*)(d + 0x20) && *(float*)(d + 0x20) < *(float*)(d + 0x1c)) {
        *(float*)(d + 0x64) = RandomFloatInRange((float)(*(float*)(d + 0x20) * -1.0), *(float*)(d + 0x20)) + *(float*)(d + 0x1c);
    } else {
        *(float*)(d + 0x64) = *(float*)(d + 0x1c);
    }
}

// 0x4fb6d0
void CAESoundT_4fb::Func_4fb6d0(CEntity* e) {
    void** r = (void**)((char*)this + 8);
    if (*r) {
        ((CEntity*)*r)->CleanUpOldReference(r);
        *r = 0;
    }
    if (e) {
        *r = e;
        e->RegisterReference(r);
    }
}

// 0x4fb700
void CAESoundT_4fb::Func_4fb700() {
    char* d = (char*)this;
    *(short*)(d + 0x68) = 1;
    *(unsigned short*)(d + 0x56) &= 0xfffb;
    *(int*)(d + 4) = 0;
    void** e = (void**)(d + 8);
    if (*e) {
        ((CEntity*)*e)->CleanUpOldReference(e);
        *e = 0;
    }
}

extern int gFrameCounter;   // 0xc0fd40
extern CPlaceable gCamera;  // 0xbfc448 (its position)
__forceinline float CamDist_4fb(float x, float y, float z) {
    CPlaceable* c = &gCamera;
    CVector* p = c->m_matrix ? &c->m_matrix->pos : (CVector*)&c->m_placement;
    CVector d;
    d.x = x - p->x;
    d.y = y - p->y;
    d.z = z - p->z;
    return sqrt(d.y * d.y + d.x * d.x + d.z * d.z);
}
// the sound's position for this frame (the previous one kept once per frame) and its camera distance
// 0x4fb740
void CAESoundT_4fb::Func_4fb740(CVector v) {
    char* d = (char*)this;
    if (!*(int*)(d + 0x3c)) {
        int ix = *(int*)&v.x, iy = *(int*)&v.y, iz = *(int*)&v.z;
        *(int*)(d + 0x30) = ix;
        *(int*)(d + 0x24) = ix;
        *(int*)(d + 0x34) = iy;
        *(int*)(d + 0x28) = iy;
        *(int*)(d + 0x38) = iz;
        *(int*)(d + 0x2c) = iz;
        v.z = CamDist_4fb(v.x, v.y, v.z); // v.z is dead here: the original spills the sum through the v.z slot
        *(float*)(d + 0x48) = v.z;
        *(float*)(d + 0x4c) = v.z;
        *(int*)(d + 0x3c) = gFrameCounter;
        *(unsigned*)(d + 0x40) = gTimeInMs_4fb;
        *(unsigned*)(d + 0x44) = gTimeInMs_4fb;
        return;
    }
    if (gFrameCounter != *(int*)(d + 0x3c)) {
        *(float*)(d + 0x4c) = *(float*)(d + 0x48);
        int ox = *(int*)(d + 0x24), oy = *(int*)(d + 0x28), oz = *(int*)(d + 0x2c);
        *(int*)(d + 0x30) = ox;
        *(int*)(d + 0x34) = oy;
        *(int*)(d + 0x38) = oz;
        *(int*)(d + 0x44) = *(int*)(d + 0x40);
        *(float*)(d + 0x24) = v.x;
        *(float*)(d + 0x28) = v.y;
        *(float*)(d + 0x2c) = v.z;
        *(float*)(d + 0x48) = CamDist_4fb(v.x, v.y, v.z);
        *(int*)(d + 0x3c) = gFrameCounter;
        *(unsigned*)(d + 0x40) = gTimeInMs_4fb;
        return;
    }
    *(float*)(d + 0x24) = v.x;
    *(float*)(d + 0x28) = v.y;
    *(float*)(d + 0x2c) = v.z;
    *(float*)(d + 0x48) = CamDist_4fb(v.x, v.y, v.z);
    *(unsigned*)(d + 0x40) = gTimeInMs_4fb;
}

float GetDistanceAttenuation(float x);       // 0x4e2220
float GetDirectionalMikeAttenuation(CVector* d);     // 0x4e2280
void Func_4e2400_4fb(CVector* out, CVector* p); // 0x4e2400
// the final volume: the base volume (flag 1: frontend) plus the distance and direction attenuation,
// minus the head room
// 0x4fb910
void CAESoundT_4fb::Func_4fb910() {
    char* d = (char*)this;
    if (*(unsigned char*)(d + 0x56) & 1) {
        *(float*)(d + 0x60) = *(float*)(d + 0x14);
        *(float*)(d + 0x60) = *(float*)(d + 0x60) - *(float*)(d + 0x6c);
        return;
    }
    float base = *(float*)(d + 0x14);
    CVector l;
    Func_4e2400_4fb(&l, (CVector*)(d + 0x24));
    float dist = sqrtf(l.z * l.z + l.x * l.x + l.y * l.y);
    double v = GetDistanceAttenuation(dist / *(float*)(d + 0x18)) + base;
    *(float*)(d + 0x60) = (float)(GetDirectionalMikeAttenuation(&l) + v);
    *(float*)(d + 0x60) = *(float*)(d + 0x60) - *(float*)(d + 0x6c);
}

// a free slot takes a copy of sound (whose entity reference is dropped); its channel set up
// 0x4fb9b0
void CAESoundManager_4fb::Terminate_4fb9b0() {
    char* manager = (char*)this;
    CAESoundChannelSlot*& slots = *(CAESoundChannelSlot**)(manager + 0x87f4);
    short*& offsets = *(short**)(manager + 0x87f8);
    short*& order = *(short**)(manager + 0x87fc);
    delete[] slots;
    operator delete(offsets);
    operator delete(order);
    slots = 0;
    offsets = 0;
    order = 0;
}

// 0x4fba20
CAESoundT_4fb* CAESoundManager_4fb::Initialise_4fba20(CAESoundT_4fb* sound) {
    short k = 0;
    do {
        if (*(short*)((char*)this + k * 0x74 + 0x5c) == 0)
            break;
        k++;
    } while (k < 300);
    if (k >= 300)
        return 0;
    CAESoundT_4fb* slot = (CAESoundT_4fb*)((char*)this + k * 0x74 + 4);
    slot->Assign_4fb520(sound);
    void** e = (void**)((char*)sound + 8);
    if (*e) {
        ((CEntity*)*e)->CleanUpOldReference(e);
        *e = 0;
    }
    slot->Func_4fb640();
    gHardware_4fb.RequestVirtualChannelSoundInfo((unsigned short)k, *(short*)((char*)slot + 2), *(short*)slot);
    if (k > 299)
        return 0;
    return slot;
}

// cancels the sounds of (event, entity)
// 0x4fbac0
void CAESoundManager_4fb::Func_4fbac0(short event, void* owner) {
    char* s = (char*)this + 0xc;
    for (int n = 300; n; n--, s += 0x74) {
        if (*(short*)(s + 0x50) && *(int*)(s + 4) == event && *(void**)(s - 4) == owner) {
            *(unsigned short*)(s + 0x4e) &= 0xfffb;
            *(short*)(s + 0x60) = 1;
            *(void**)(s - 4) = 0;
            void** e = (void**)s;
            if (*e) {
                ((CEntity*)*e)->CleanUpOldReference(e);
                *e = 0;
            }
        }
    }
}

// cancels the sounds of (event, owner, entity)
// 0x4fbb20
void CAESoundManager::Func_4fbb20(short event, void* owner, void* entity) {
    // the walk points at each sound's field_8 (the entity slot): field_4 = p[-1], field_c = p[1]
    void** p = (void**)((char*)m_sounds + 8);
    int n = 300;
    do {
        if (*(short*)((char*)p + 0x50) && ((int*)p)[1] == event && p[-1] == owner && entity == *p) {
            *(unsigned short*)((char*)p + 0x4e) &= 0xfffb;
            *(short*)((char*)p + 0x60) = 1;
            p[-1] = 0;
            if (*p) {
                ((CEntity*)*p)->CleanUpOldReference(p);
                *p = 0;
            }
        }
        p = (void**)((char*)p + 0x74);
    } while (--n);
}

// cancels the sounds of bank slot `slot` (detached when stopNow)
// 0x4fbb90
void CAESoundManager_4fb::Func_4fbb90(short slot, bool stopNow) {
    char* p = (char*)this + 0xc; // each sound's field_8 (the entity slot); field_0 at p-8
    for (int n = 300; n; n--, p += 0x74) {
        if (*(short*)(p + 0x50) && *(short*)(p - 8) == slot) {
            if (stopNow) {
                *(short*)(p + 0x60) = 1;
                *(unsigned short*)(p + 0x4e) &= 0xfffb;
                *(void**)(p - 4) = 0;
            } else
                *(short*)(p + 0x60) = 1;
            void** e = (void**)p;
            if (*e) {
                ((CEntity*)*e)->CleanUpOldReference(e);
                *e = 0;
            }
        }
    }
}

// sounds of the audio entity: cancelled (and detached with stopNow); entity references dropped
// 0x4fbc00
void CAESoundManager_4fb::CancelSoundsOwnedByAudioEntity(void* owner, bool stopNow) {
    char* p = (char*)this + 0xc; // each sound's field_8 (the entity slot); field_4 (the owner) at p-4
    for (int n = 300; n; n--, p += 0x74) {
        if (*(short*)(p + 0x50) && *(void**)(p - 4) == owner) {
            if (stopNow) {
                *(short*)(p + 0x60) = 1;
                *(unsigned short*)(p + 0x4e) &= 0xfffb;
                *(void**)(p - 4) = 0;
            } else
                *(short*)(p + 0x60) = 1;
            void** e = (void**)p;
            if (*e) {
                ((CEntity*)*e)->CleanUpOldReference(e);
                *e = 0;
            }
        }
    }
}


// 0x4fbcc0 target: ??0CAESound@@QAE@FFPAVCAEAudioEntity@@UCVector@@MMMMEGM@Z
CAESound::CAESound(short bankSlot, short sfx, CAEAudioEntity* owner, CVector pos, float volume, float a6,
                           float speed, float a8, unsigned char a9, unsigned short flags, float speedVar) {
    m_SoundID = bankSlot;
    m_ClientVariable = -1.0f;
    field_2 = sfx;
    CVector zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    m_AudioEntity = owner;
    m_PhysicalEntity = 0;
    m_LastFrameUpdatedAt = 0;
    field_30 = zero;
    m_Event = -1;
    ((CAESoundT_4fb*)this)->Func_4fb740(pos);
    m_Volume = volume;
    m_RollOffFactor = a6;
    m_FrameDelay = a9;
    m_Flags = flags;
    m_Speed = speed;
    m_IsInUse = 1;
    m_Doppler = a8;
    m_SpeedVariance = speedVar;
    m_PlayTime = 0;
    m_IsPhysicallyPlaying = 0;
    m_Length = -1;
    m_ListenerVolume = -100.0f;
    m_ListenerSpeed = 1.0f;
    m_Headroom = 0.0f;
}

// the sound's parameters (the full initialiser)
// 0x4fbd90
void CAESoundT_4fb::Func_4fbd90(short slot, short sfx, void* owner, float x, float y, float z, float volume,
                                float rollOff, float speed, float a10, bool a11, unsigned short flags,
                                float speedVar, short a14) {
    char* d = (char*)this;
    *(short*)d = slot;
    *(short*)(d + 2) = sfx;
    *(void**)(d + 4) = owner;
    void** e = (void**)(d + 8);
    if (*e) {
        ((CEntity*)*e)->CleanUpOldReference(e);
        *e = 0;
    }
    *(float*)(d + 0x10) = -1.0f;
    *(int*)(d + 0xc) = -1;
    *(int*)(d + 0x3c) = 0;
    *(float*)(d + 0x14) = volume;
    *(float*)(d + 0x18) = rollOff;
    *(float*)(d + 0x1c) = speed;
    *(float*)(d + 0x20) = speedVar;
    CVector zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    *(CVector*)(d + 0x30) = zero;
    ((CAESoundT_4fb*)this)->Func_4fb740(*(CVector*)&x); // the params x,y,z are read in place as one CVector
    *(float*)(d + 0x50) = a10;
    *(float*)(d + 0x60) = -100.0f;
    d[0x54] = a11;
    *(float*)(d + 0x64) = 1.0f;
    *(unsigned short*)(d + 0x56) = flags;
    *(short*)(d + 0x58) = 1;
    *(float*)(d + 0x6c) = 0.0f;
    *(short*)(d + 0x5c) = a14;
    *(short*)(d + 0x5e) = 0;
    *(short*)(d + 0x68) = 0;
    *(short*)(d + 0x70) = -1;
}

extern char gUserPause; // 0xc0fd3a (game paused / menu)
extern char gCodePause; // 0xc0fd39
extern unsigned gTimeInMs_4fbf;          // 0xc0fd74
extern unsigned gTime2; // 0xc0fd78
extern char gCams[];                // 0xbfc5c8 (0x238 per camera: +0 mode word)
extern unsigned char gActiveCam;    // 0xbfc4a1
extern float gF_93bd68;                  // 0x93bd68 (0.5: the slow-motion speed factor)
bool IsSlowMotionActive();                 // 0x57a8e0
float GetDopplerRelativeFrequency(float d0, float d1, unsigned t0, unsigned t1, float scale); // 0x4e2110
extern CAEAudioHardware gHardware_4fbf; // 0xbd6f60
#define SND_4FB(i) ((char*)this + 4 + (i) * 0x74)
static inline bool Paused_4fbf(char* m) { return gUserPause || gCodePause || m[0x8cb5]; }
static inline void FollowEntity_4fbf(char* s) {
    if (*(unsigned char*)(s + 0x56) & 0x80) {
        char* e = *(char**)(s + 8);
        if (!e)
            *(short*)(s + 0x68) = 1;
        else {
            CVector* p = *(char**)(e + 0x14) ? (CVector*)(*(char**)(e + 0x14) + 0x30) : (CVector*)(e + 4);
            ((CAESoundT_4fb*)s)->Func_4fb740(*p);
        }
    }
}
static inline void UpdateParams_4fbf(char* s, int pos) {
    if ((*(unsigned char*)(s + 0x56) & 4) && *(CAEAudioEntity**)(s + 4)) {
        (*(CAEAudioEntity**)(s + 4))->UpdateParameters((int)s, pos);
        if (*(float*)(s + 0x20) == 0.0f)
            *(float*)(s + 0x64) = *(float*)(s + 0x1c);
    }
}
static inline float ChannelSpeed_4fbf(char* s) {
    float f = *(float*)(s + 0x64);
    if (!(*(unsigned char*)(s + 0x56) & 1))
        f = GetDopplerRelativeFrequency(*(float*)(s + 0x4c), *(float*)(s + 0x48), *(unsigned*)(s + 0x44), *(unsigned*)(s + 0x40),
                             *(float*)(s + 0x50)) * f;
    float slow = (!(*(unsigned char*)(s + 0x56) & 0x10) && IsSlowMotionActive()
                  && *(short*)(gCams + gActiveCam * 0x238) != 0x2e)
                     ? gF_93bd68
                     : 1.0f;
    return slow * f;
}
static inline void ChannelPos_4fbf(char* s, CVector* v) {
    if (!(*(unsigned char*)(s + 0x56) & 1))
        Func_4e2400_4fb(v, (CVector*)(s + 0x24));
    else
        *v = *(CVector*)(s + 0x24);
}
// per frame: follows the entity (flag 0x80; none left: to be stopped), the owner's callback (flag 4)
// 0x4fbe80
void CAESound::Func_4fbe80(int playPos) {
    if (m_Flags & 0x80) {
        if (m_PhysicalEntity) {
            CEntity* e = (CEntity*)m_PhysicalEntity;
            CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
            ((CAESoundT_4fb*)this)->Func_4fb740(*p);
        } else
            m_HasRequestedStopped = 1;
    }
    if ((m_Flags & 4) && m_AudioEntity) {
        ((CAEAudioEntity*)m_AudioEntity)->UpdateParameters((int)this, playPos);
        if (m_SpeedVariance == 0.0f)
            m_ListenerSpeed = m_Speed;
    }
}

// the per-frame update of all sounds: play positions advanced (frozen while paused, except flag 0x10),
// finished sounds released, positions and parameters from their entities / owners, then the channels
// given to the loudest sounds (flag 2 keeps a channel, flag bit 3 a priority) and their volume,
// position and speed set, then the hardware serviced
// 0x4fbf30
void CAESoundManager_4fb::Func_4fbf30() {
    CVector v;
    v.x = 1.0f; v.y = 0.0f; v.z = 0.0f;
    char* m = (char*)this;
    unsigned short& numCh = *(unsigned short*)m;
    short bank = *(short*)(m + 2);
    short* chanSound = *(short**)(m + 0x87f4);
    short* playTimes = *(short**)(m + 0x87f8);
    short* order = *(short**)(m + 0x87fc);
    short* lengths = (short*)(m + 0x8800);
    short* loops = (short*)(m + 0x8a58);
    int i;
    for (short c = 0; c < (int)numCh; c++)
        (*(short**)(m + 0x87fc))[c] = -1;
    unsigned t;
    unsigned short delta;
    if (!Paused_4fbf(m)) {
        t = gTimeInMs_4fbf;
        if (!m[0x8cb4])
            delta = (unsigned short)((short)t - *(short*)(m + 0x8cb0));
        else
            delta = (unsigned short)((short)t - *(short*)(m + 0x8cb8));
        m[0x8cb4] = 0;
    } else {
        t = gTime2;
        if (!m[0x8cb4]) {
            *(unsigned*)(m + 0x8cb8) = *(unsigned*)(m + 0x8cb0);
            delta = 0;
        } else
            delta = (unsigned short)((short)t - *(short*)(m + 0x8cb0));
        m[0x8cb4] = 1;
    }
    *(unsigned*)(m + 0x8cb0) = t;
    gHardware_4fbf.GetChannelPlayTimes(*(unsigned short*)(m + 2), *(short**)(m + 0x87f8));
    gHardware_4fbf.GetVirtualChannelSoundLengths(lengths);
    gHardware_4fbf.GetVirtualChannelSoundLoopStartTimes(loops);
    for (i = 0; i < 300; i++) {
        char* s = SND_4FB(i);
        if (*(short*)(s + 0x58) && *(short*)(s + 0x5a) && (*(unsigned char*)(s + 0x56) & 0x20)) {
            *(unsigned short*)(s + 0x56) &= 0xffdf;
            if (!*(short*)(s + 0x5e))
                *(short*)(s + 0x5c) = (short)(int)(lengths[i] * *(short*)(s + 0x5c) / 100.0);
        }
    }
    for (short c = 0; c < (int)numCh; c++) {
        short k = (*(short**)(m + 0x87f4))[c];
        if (k != -1) {
            *(short*)(SND_4FB(k) + 0x5c) = (*(short**)(m + 0x87f8))[c];
            if (*(short*)(SND_4FB((*(short**)(m + 0x87f4))[c]) + 0x68))
                gHardware_4fbf.StopSound(*(unsigned short*)(m + 2), c);
        }
    }
    for (i = 0; i < 300; i++) {
        char* s = SND_4FB(i);
        if (!*(short*)(s + 0x58) || !*(short*)(s + 0x5a) || s[0x54])
            continue;
        float k = (!Paused_4fbf(m) || (*(unsigned char*)(s + 0x56) & 0x10)) ? (float)(short)delta : 0.0f;
        short len = lengths[i];
        int loop = (unsigned short)loops[i];
        *(short*)(s + 0x70) = len;
        if (*(short*)(s + 0x5e))
            continue;
        if (*(short*)(s + 0x68)) {
            *(short*)(s + 0x5c) = -1;
            continue;
        }
        short pos = (short)(int)(*(float*)(s + 0x64) * k + *(short*)(s + 0x5c));
        *(short*)(s + 0x5c) = pos;
        if (pos < len)
            continue;
        if ((short)loop == -1)
            *(short*)(s + 0x5c) = -1;
        else
            *(short*)(s + 0x5c) = (short)(pos % len + loop);
    }
    for (short c = 0; c < (int)numCh; c++)
        if ((*(short**)(m + 0x87f8))[c] == -1)
            (*(short**)(m + 0x87f4))[c] = -1;
    for (i = 0; i < 300; i++) {
        char* s = SND_4FB(i);
        if (!*(short*)(s + 0x58) || s[0x54] || *(short*)(s + 0x5c) != -1)
            continue;
        FollowEntity_4fbf(s);
        UpdateParams_4fbf(s, -1);
        *(short*)(s + 0x58) = 0;
        void** e = (void**)(s + 8);
        if (*e) {
            ((CEntity*)*e)->CleanUpOldReference(e);
            *e = 0;
        }
        *(int*)(s + 0x5c) = 0;
    }
    for (i = 0; i < 300; i++) {
        char* s = SND_4FB(i);
        if (!*(short*)(s + 0x58))
            continue;
        unsigned short pos = *(unsigned short*)(s + 0x5c);
        FollowEntity_4fbf(s);
        UpdateParams_4fbf(s, pos);
    }
    for (i = 0; i < 300; i++)
        if (*(short*)(SND_4FB(i) + 0x58))
            ((CAESoundT_4fb*)SND_4FB(i))->Func_4fb910();
    // the sounds keeping their channels first
    int locked = 0;
    for (short c = 0; c < (int)numCh; c++) {
        short k = (*(short**)(m + 0x87f4))[c];
        if (k != -1 && (*(unsigned char*)(SND_4FB(k) + 0x56) & 2))
            (*(short**)(m + 0x87fc))[(short)locked++] = k;
    }
    // then by volume (and priority), into the free places of the order
    for (i = 0; i < 300; i++) {
        char* s = SND_4FB(i);
        if (!*(short*)(s + 0x58) || (*(short*)(s + 0x5e) && (*(unsigned char*)(s + 0x56) & 2)) || s[0x54])
            continue;
        float vol = *(float*)(s + 0x60);
        unsigned prio = (*(unsigned char*)(s + 0x56) >> 3) & 1;
        int last = numCh - 1;
        short j = (short)last;
        while (j >= (short)locked && (*(short**)(m + 0x87fc))[j] == -1)
            j--;
        while (j >= (short)locked) {
            char* o = SND_4FB((*(short**)(m + 0x87fc))[j]);
            if (*(float*)(o + 0x60) > vol && prio <= ((*(unsigned char*)(o + 0x56) >> 3) & 1u))
                break;
            j--;
        }
        if ((int)j != (int)numCh - 1) {
            for (short n = (short)last; (int)n > j + 1; n--)
                (*(short**)(m + 0x87fc))[n] = (*(short**)(m + 0x87fc))[n - 1];
            (*(short**)(m + 0x87fc))[j + 1] = (short)i;
        }
    }
    // channels whose sound is no longer in the order stop
    for (short c = 0; c < (int)numCh; c++) {
        short k = (*(short**)(m + 0x87f4))[c];
        if (k == -1)
            continue;
        short n = 0;
        while ((int)n < (int)numCh && k != (*(short**)(m + 0x87fc))[n])
            n++;
        if ((int)n != (int)numCh)
            (*(short**)(m + 0x87fc))[n] = -1;
        else {
            *(short*)(SND_4FB(k) + 0x5e) = 0;
            (*(short**)(m + 0x87f4))[c] = -1;
            gHardware_4fbf.StopSound(*(unsigned short*)(m + 2), c);
        }
    }
    // the rest start on free channels
    short ch = 0;
    for (short n = 0; n < (int)numCh; n++) {
        short k = (*(short**)(m + 0x87fc))[n];
        if (k == -1 || ch >= (int)numCh)
            continue;
        while ((*(short**)(m + 0x87f4))[ch] != -1)
            if (++ch >= (int)numCh)
                goto next;
        {
            (*(short**)(m + 0x87f4))[ch] = k;
            char* s = SND_4FB((*(short**)(m + 0x87fc))[n]);
            *(short*)(s + 0x5e) = 1;
            float spd = ChannelSpeed_4fbf(s);
            unsigned short f = *(unsigned short*)(s + 0x56);
            unsigned hw = (f & 1) != 0;
            hw |= ((f >> 5) & 1) << 3;
            hw |= ((f >> 8) & 1) << 2;
            hw |= ((f >> 9) & 1) << 1;
            hw |= ((f >> 6) & 1) << 4;
            hw |= ((f >> 10) & 1) << 6;
            hw |= ((f >> 11) & 1) << 7;
            hw |= ((f >> 12) & 1) << 8;
            hw |= ((f & 1) && (f & 0x10) ? 1u : 0u) << 9;
            gHardware_4fbf.PlaySound(*(unsigned short*)(m + 2), ch, *(unsigned short*)(s + 2), *(unsigned short*)s,
                                        *(short*)(s + 0x5c), hw, *(float*)(s + 0x1c));
            gHardware_4fbf.SetChannelVolume(*(unsigned short*)(m + 2), ch, *(float*)(s + 0x60), 0);
            ChannelPos_4fbf(s, &v);
            gHardware_4fbf.SetChannelPosition(*(unsigned short*)(m + 2), ch, &v, 0);
            gHardware_4fbf.SetChannelFrequencyScalingFactor(*(unsigned short*)(m + 2), ch, spd);
            ch++;
        }
    next:;
    }
    // the playing channels follow their sounds
    for (short c = 0; c < (int)numCh; c++) {
        short k = (*(short**)(m + 0x87f4))[c];
        if (k == -1)
            continue;
        char* s = SND_4FB(k);
        if (!*(short*)(s + 0x58))
            continue;
        if (!Paused_4fbf(m) || (*(unsigned char*)(s + 0x56) & 0x10)) {
            gHardware_4fbf.SetChannelVolume(*(unsigned short*)(m + 2), c, *(float*)(s + 0x60), 0);
            gHardware_4fbf.SetChannelFrequencyScalingFactor(*(unsigned short*)(m + 2), c, ChannelSpeed_4fbf(s));
        } else {
            gHardware_4fbf.SetChannelVolume(*(unsigned short*)(m + 2), c, -100.0f, 0);
            gHardware_4fbf.SetChannelFrequencyScalingFactor(*(unsigned short*)(m + 2), c, 0.0f);
        }
        CVector v;
        ChannelPos_4fbf(s, &v);
        gHardware_4fbf.SetChannelPosition(*(unsigned short*)(m + 2), c, &v, 0);
    }
    gHardware_4fbf.Service();
    for (i = 0; i < 300; i++) {
        char* s = SND_4FB(i);
        if (!*(short*)(s + 0x58))
            continue;
        *(short*)(s + 0x5a) = 1;
        signed char w = s[0x54];
        if (w > 0 && (!Paused_4fbf(m) || (*(unsigned char*)(s + 0x56) & 0x10)))
            s[0x54] = w - 1;
    }
}
