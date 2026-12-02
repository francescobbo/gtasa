// Provisional source split by class ownership; original object boundaries are not established.
#include "Entity.h"
#include "AEAudioUtility.h"
#include "AEAudioHardware.h"
#include <windows.h>
#include <math.h>
#include <stddef.h>
#include "AEAudioEntity.h"
#include "AEAudioChannel.h"
#include "AESound.h"
#include "AudioEngine.h"
#include "Ped.h"
#include "Matrix.h"
#include "AEAmbienceTrackManager.h"
void GetPositionRelativeToCamera(CVector* out, int* pos); // 0x4e2400

extern unsigned gAudioTimeMs;  // 0xc0fd74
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
void CAEScriptAudioEntity::ProcessMissionAudioEvent(int ev, float* pos, void* entity, float vol, float speed) {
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
        if (!AESoundManager.AreSoundsOfThisEventPlayingForThisEntityAndPhysical((short)ev, this, entity))
            Func_4f7f30(0x28, 0x2c, 1, (unsigned short)ev, pos, entity, vol, speed, 0, 2.5f);
        *(float*)(d + 0x84) = (float)gFrontendVolumes[id] + vol;
        *(float*)(d + 0x88) = speed;
        *(unsigned*)(d + 0x80) = gAudioTimeMs;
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
        AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(0x3ed, this);
        return;
    case 0x3ef:
        a8 = 1.0f; slot = 2; sfx = 0;
        goto play2;
    case 0x3f0:
        AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(0x3ef, this);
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
        if (AESoundManager.AreSoundsOfThisEventPlayingForThisEntity((short)ev, this))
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
        if (!AEAudioHardware.IsSoundBankLoaded(0x2c, 0x28)) {
            if (AESoundManager.AreSoundsPlayingInBankSlot(0x28))
                AESoundManager.CancelSoundsInBankSlot(0x28, 0);
            AEAudioHardware.LoadSoundBank(0x2c, 0x28);
        }
        *(void**)(d + 0x110) = entity;
        d[0x7d] = 1;
        return;
    case 0x3fc:
        if (!d[0x7d] || AESoundManager.AreSoundsOfThisEventPlayingForThisEntityAndPhysical((short)ev, this, entity))
            return;
        Func_4f7f30(0x28, 0x2c, 1, (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0, 2.5f);
        return;
    case 0x3fd:
        if (!d[0x7d])
            return;
        if (!entity)
            AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(0x3fc, this);
        else
            AESoundManager.CancelSoundsOfThisEventPlayingForThisEntityAndPhysical(0x3fc, this, entity);
        Func_4f7f30(0x28, 0x2c, 2, (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0, 2.5f);
        return;
    case 0x3fe:
        if (!d[0x7d])
            return;
        AESoundManager.CancelSoundsInBankSlot(0x28, 1);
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
        if (!AEAudioHardware.IsSoundBankLoaded(0xf2, 0x1c)) {
            if (!AEAudioHardware.IsSoundBankLoaded(0x159, 0x1c))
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
            AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(0x409, this);
        else
            AESoundManager.CancelSoundsOfThisEventPlayingForThisEntityAndPhysical(0x409, this, entity);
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
        *(unsigned*)(d + 0x80) = gAudioTimeMs;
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
        AEAmbienceTrackManager.PlaySpecialMissionAmbienceTrack(0x99);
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
        AEAmbienceTrackManager.ResetAndInit_4e0f40();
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
        AEAmbienceTrackManager.PlaySpecialMissionAmbienceTrack(0x96);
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
        AEAmbienceTrackManager.PlaySpecialMissionAmbienceTrack(0x8d);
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
        AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(0x439, this);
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
        *(unsigned*)(d + 0x80) = gAudioTimeMs;
        d[0x7c] = 0;
        return;
    case 0x440:
        if (!entity)
            AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(0x441, this);
        else
            AESoundManager.CancelSoundsOfThisEventPlayingForThisEntityAndPhysical(0x441, this, entity);
        Func_4f80c0(ev, pos, (int)entity, 2, 3, 0, 0.0f, 2.0f, 1.0f);
        return;
    case 0x447:
        Func_4f7f30(2, 0x27, 0x41, (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0x10, 1.0f);
        return;
    case 0x449:
        AEAmbienceTrackManager.PlaySpecialMissionAmbienceTrack(0x91);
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
        if (!AEAudioHardware.IsSoundBankLoaded(0xa7, 0x1c)) {
            if (!AEAudioHardware.IsSoundBankLoaded(0x159, 0x1c))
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
        AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(0x454, this);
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
        AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(0x466, this);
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
            AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(0x468, this);
        else
            AESoundManager.CancelSoundsOfThisEventPlayingForThisEntityAndPhysical(0x468, this, entity);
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
        AEAmbienceTrackManager.PlaySpecialMissionAmbienceTrack(0xa0);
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
        if (AESoundManager.AreSoundsOfThisEventPlayingForThisEntity((short)ev, this))
            return;
        Func_4f7f30(0x11, 0x4a, 7, (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0, 1.0f);
        *(unsigned*)(d + 0x80) = gAudioTimeMs;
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
            AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(0x489, this);
        else
            AESoundManager.CancelSoundsOfThisEventPlayingForThisEntityAndPhysical(0x489, this, entity);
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
        *(unsigned*)(d + 0x80) = gAudioTimeMs;
        return;
    case 0x49c:
        vol2 = 0.0f; check = 0; slot = 3; sfx = 7; a8 = 1.0f;
        break;
    case 0x49d:
        AEAmbienceTrackManager.PlaySpecialMissionAmbienceTrack(0xac);
        return;
    case 0x49f:
        AEAmbienceTrackManager.PlaySpecialMissionAmbienceTrack(0x95);
        return;
    case 0x4a1:
        AEAmbienceTrackManager.PlaySpecialMissionAmbienceTrack(0x8e);
        return;
    case 0x4a3:
        AEAmbienceTrackManager.PlaySpecialMissionAmbienceTrack(0xa1);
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
void CAEScriptAudioEntity::ReportMissionAudioEventAtPosition(int ev, float* pos) { ProcessMissionAudioEvent(ev, pos, 0, 0.0f, 1.0f); }

// as 0x4fa4e0 for an entity a1, at position (-1000, -1000, -1000)
// 0x4fa510
void CAEScriptAudioEntity::ReportMissionAudioEvent(int ev, void* entity, float a2, float a3) {
    float pos[3];
    pos[2] = pos[1] = pos[0] = -1000.0f;
    ProcessMissionAudioEvent(ev, pos, entity, a2, a3);
}
