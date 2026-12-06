#include "AEAudioUtility.h"
#include "AEAudioGameState.h"
#include "AEAudioData.h"
#include "AEAudioHardware.h"
#include "AESoundManager.h"
#include "AudioEngine.h"
// Provisional source split by class ownership; original object boundaries are not established.
#include "Entity.h"
#include <windows.h>
#include <math.h>
#include <stddef.h>
#include "AEAudioEntity.h"
#include "AEAudioChannel.h"
#include "AESound.h"
#include "Ped.h"
#include "Matrix.h"
#include "AEAmbienceTrackManager.h"
#include "Timer.h"

bool BloodOn();        // 0x54d750
extern float g_8a2478; // 0x8a2478 (-1000.0f)

// the scripted sound events (script commands' audio event ids): mission sounds in bank slots 0x1a.. (0x4f80c0)
// or as this entity's own sound (0x4f7f30), front-end sounds, door / explosion / ambience sounds; +0x7d the
// event 0x3fb loop (bank 0x2c in slot 0x28) is on, +0x80 a start time, +0x84 / +0x88 volume and speed of
// event 0x68, +0x8c a mode, +0x110 the loop's entity
// 0x4f86d0
void CAEScriptAudioEntity::ProcessMissionAudioEvent(int ev, float* pos, CEntity* entity, float vol, float speed) {
    unsigned id = (unsigned short)ev;
    int sfx, slot, check;
    float vol2, a7, a8;
    if (id <= 1000) {
        if (id == 1000) {
            DisableHelicoptors();
            return;
        }
        if (id != 0x68 || !field_7d)
            return;
        if (!AESoundManager.AreSoundsOfThisEventPlayingForThisEntityAndPhysical((short)ev, this, (CEntity*)((void*)entity)))
            Func_4f7f30(0x28, 0x2c, 1, (unsigned short)ev, pos, (CEntity*)((void*)entity), vol, speed, 0, 2.5f);
        this->field_84 = (float)gFrontendVolumes[id] + vol;
        this->m_CraneFrequencyScaling = speed;
        this->m_LastMiniGameLoopTriggerTimeMs = gTimeMs;
        return;
    }
    switch (id) {
        case 0x3e9:
            EnableHelicoptors();
            return;
        case 0x3ea:
            Func_4f7f30(2, 0x27, 0x40, (unsigned short)ev, pos, (CEntity*)((void*)entity), 0.0f, 0.79f, 0x23, 1.0f);
            return;
        default:
            return;
        case 0x3ed:
        case 0x406:
        case 0x47f:
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, 1, 2, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x3ee:
            AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(0x3ed, this);
            return;
        case 0x3ef:
            a8 = 1.0f;
            slot = 2;
            sfx = 0;
            goto play2;
        case 0x3f0:
            AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(0x3ef, this);
            return;
        case 0x3f1:
        case 0x474:
        case 0x47c:
            Func_4f7f30(2, 0x27, RandomTrackIndex(0x14, 0x1c), (unsigned short)ev, pos, (CEntity*)((void*)entity), 0.0f, 1.0f, 0, 1.0f);
            return;
        case 0x3f2:
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, RandomTrackIndex(0, 2), 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x3f3:
        case 0x43f:
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, 3, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x3f4:
            if (AESoundManager.AreSoundsOfThisEventPlayingForThisEntity((short)ev, this))
                return;
        case 0x416:
        case 0x42f:
            a8 = 1.0f;
            vol2 = 0.0f;
            check = 0;
            slot = 3;
            sfx = 4;
            a7 = 2.0f;
            break;
        case 0x3f6:
            a8 = 1.0f;
            slot = 3;
            sfx = 10;
            goto play2;
        case 0x3f8:
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, 8, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x3f9:
            a8 = 1.0f;
            vol2 = 0.0f;
            check = 0;
            slot = 3;
            sfx = RandomTrackIndex(3, 5);
            break;
        case 0x3fa:
        case 0x45d:
            a8 = 1.0f;
            slot = 3;
            sfx = 7;
            goto play2;
        case 0x3fb:
            if (!AEAudioHardware.IsSoundBankLoaded(0x2c, 0x28)) {
                if (AESoundManager.AreSoundsPlayingInBankSlot(0x28))
                    AESoundManager.CancelSoundsInBankSlot(0x28, 0);
                AEAudioHardware.LoadSoundBank(0x2c, 0x28);
            }
            (this->m_Crane) = (void*)entity;
            field_7d = 1;
            return;
        case 0x3fc:
            if (!field_7d ||AESoundManager.AreSoundsOfThisEventPlayingForThisEntityAndPhysical((short)ev, this, (CEntity*)((void*)entity)))
                return;
            Func_4f7f30(0x28, 0x2c, 1, (unsigned short)ev, pos, (CEntity*)((void*)entity), 0.0f, 1.0f, 0, 2.5f);
            return;
        case 0x3fd:
            if (!field_7d)
                return;
            if (!entity)
                AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(0x3fc, this);
            else
                AESoundManager.CancelSoundsOfThisEventPlayingForThisEntityAndPhysical(0x3fc, this, ((void*)entity));
            Func_4f7f30(0x28, 0x2c, 2, (unsigned short)ev, pos, (CEntity*)((void*)entity), 0.0f, 1.0f, 0, 2.5f);
            return;
        case 0x3fe:
            if (!field_7d)
                return;
            AESoundManager.CancelSoundsInBankSlot(0x28, 1);
            Func_4f7f30(0x28, 0x2c, 3, (unsigned short)ev, pos, (CEntity*)((void*)entity), 0.0f, 1.0f, 0, 2.5f);
            (this->m_Crane) = 0;
            field_7d = 0;
            return;
        case 0x401:
            a8 = 1.0f;
            slot = 3;
            sfx = 1;
            goto play2;
        case 0x402:
        case 0x441:
            a8 = 1.0f;
            vol2 = 0.0f;
            check = 0;
            slot = 3;
            sfx = 0;
            break;
        case 0x403:
            Func_4f7f30(2, 0x27, 0x13, (unsigned short)ev, pos, (CEntity*)((void*)entity), 0.0f, 1.0f, 0x46, 1.0f);
            return;
        case 0x404:
            if (!AEAudioHardware.IsSoundBankLoaded(0xf2, 0x1c)) {
                if (!AEAudioHardware.IsSoundBankLoaded(0x159, 0x1c))
                    return;
                PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, 3, 2, 0, 0.0f, 2.0f, 1.0f);
                return;
            }
        case 0x44e:
        case 0x456:
        case 0x465:
        case 0x480:
            a8 = 1.0f;
            vol2 = 0.0f;
            check = 0;
            slot = 2;
            sfx = 0;
            a7 = 2.0f;
            break;
        case 0x407:
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, RandomTrackIndex(2, 6), 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x408:
        case 0x42a:
        case 0x432:
        case 0x442:
        case 0x461:
            a8 = 1.0f;
            vol2 = 0.0f;
            check = 0;
            slot = 3;
            sfx = 1;
            break;
        case 0x409:
        case 0x490:
            a8 = 1.0f;
            slot = 3;
            sfx = 0;
            goto play2;
        case 0x40a:
            if (!entity)
                AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(0x409, this);
            else
                AESoundManager.CancelSoundsOfThisEventPlayingForThisEntityAndPhysical(0x409, this, ((void*)entity));
            return;
        case 0x40b:
        case 0x481:
            a8 = 1.0f;
            if (entity)
                pos = (float*)(entity->m_matrix ? &entity->m_matrix->pos : (CVector*)&entity->m_placement);
            goto door;
        case 0x40c:
        case 0x482:
            if (!entity) {
                m_door.AddAudioEvent_4e7310(0xa0, (CVector*)pos, 0.0f, 1.0f);
                return;
            }
            goto doorEntity;
        case 0x40f:
            a8 = 1.0f;
            check = 0;
            a7 = 1.0f;
            vol2 = 0.0f;
            sfx = 0x41;
            goto play5;
        case 0x411:
            a8 = 1.0f;
            vol2 = 0.0f;
            check = 0;
            slot = 3;
            sfx = 8;
            break;
        case 0x412:
        case 0x48f:
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, 0, 3, 1, 0.0f, 2.0f, 1.0f);
            this->m_LastMiniGameLoopTriggerTimeMs = gTimeMs;
            return;
        case 0x413:
            check = 1;
            slot = 3;
            goto play1;
        case 0x414:
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, 1, 3, 1, 0.0f, 2.0f, 1.0f);
            return;
        case 0x415:
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, 5, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x417:
        case 0x49a:
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, 3, 3, 1, 0.0f, 2.0f, 1.0f);
            return;
        case 0x418:
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, 7, 3, 1, 0.0f, 2.0f, 1.0f);
            return;
        case 0x419:
            a8 = 1.0f;
            vol2 = 0.0f;
            check = 1;
            slot = 3;
            sfx = 6;
            break;
        case 0x41a:
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, 9, 3, 1, 0.0f, 2.0f, 1.0f);
            return;
        case 0x41b:
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, 10, 3, 1, 0.0f, 2.0f, 1.0f);
            return;
        case 0x41c:
        case 0x41e:
            AudioEngine.ReportFrontendAudioEvent(0x28, 0.0f, 1.0f);
            return;
        case 0x41d:
        case 0x41f:
            AudioEngine.ReportFrontendAudioEvent(0xe, 0.0f, 1.0f);
            return;
        case 0x420:
            AudioEngine.ReportFrontendAudioEvent(0x2c, 0.0f, 1.0f);
            return;
        case 0x421:
            AudioEngine.ReportFrontendAudioEvent(0x2d, 0.0f, 1.0f);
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
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, 2, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x425:
        case 0x45c:
            a8 = 1.0f;
            vol2 = 0.0f;
            check = 0;
            slot = 3;
            sfx = 3;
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
            AEAmbienceTrackManager.StopSpecialMissionAmbienceTrack();
            return;
        case 0x428:
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, 6, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x429:
        case 0x460:
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, 0, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x42b:
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, 4, 3, 1, 0.0f, 2.0f, 1.0f);
            return;
        case 0x42c:
            AEAmbienceTrackManager.PlaySpecialMissionAmbienceTrack(0x96);
            return;
        case 0x42e:
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, 6, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x430:
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, 2, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x431:
        case 0x497:
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, 5, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x433:
            a8 = 0.79f;
            goto play4;
        case 0x434:
            AEAmbienceTrackManager.PlaySpecialMissionAmbienceTrack(0x8d);
            return;
        case 0x436:
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, 3, 3, 1, 0.0f, 2.0f, 1.0f);
            return;
        case 0x437:
            check = 1;
            slot = 2;
            a7 = 3.0f;
        play1:
            a8 = 1.0f;
            vol2 = 0.0f;
            sfx = 2;
            break;
        case 0x438:
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, 1, 2, 1, 0.0f, 3.0f, 1.0f);
            return;
        case 0x439:
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, 3, 2, 1, 0.0f, 3.0f, 1.0f);
            a7 = 3.0f;
            goto pair2;
        case 0x43a:
            AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(0x439, this);
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, 4, 2, 1, 0.0f, 3.0f, 1.0f);
            return;
        case 0x43b:
            AudioEngine.ReportFrontendAudioEvent(1, 0.0f, 1.0f);
            return;
        case 0x43c:
            AudioEngine.ReportFrontendAudioEvent(2, 0.0f, 1.0f);
            return;
        case 0x43d:
            AudioEngine.ReportFrontendAudioEvent(4, 0.0f, 1.0f);
            return;
        case 0x43e:
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, 0, 3, 0, 0.0f, 2.0f, 1.0f);
            this->m_LastMiniGameLoopTriggerTimeMs = gTimeMs;
            field_7c = 0;
            return;
        case 0x440:
            if (!entity)
                AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(0x441, this);
            else
                AESoundManager.CancelSoundsOfThisEventPlayingForThisEntityAndPhysical(0x441, this, ((void*)entity));
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, 2, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x447:
            Func_4f7f30(2, 0x27, 0x41, (unsigned short)ev, pos, (CEntity*)((void*)entity), 0.0f, 1.0f, 0x10, 1.0f);
            return;
        case 0x449:
            AEAmbienceTrackManager.PlaySpecialMissionAmbienceTrack(0x91);
            return;
        case 0x44c:
            if (!this->field_7e)
                Func_4f7f30(2, 0x27, 0x46, (unsigned short)ev, pos, (CEntity*)((void*)entity), 0.0f, 1.0f, 0x3e, 1.0f);
            else
                Func_4f7f30(2, 0x27, 0x45, (unsigned short)ev, pos, (CEntity*)((void*)entity), 0.0f, 1.0f, 0x3f, 1.0f);
            this->field_7e = (char)((this->field_7e + 1) % 2);
            return;
        case 0x44d:
            if (!this->field_7e)
                Func_4f7f30(2, 0x27, 0x46, (unsigned short)ev, pos, (CEntity*)((void*)entity), 0.0f, 1.0f, 0x19, 1.0f);
            else
                Func_4f7f30(2, 0x27, 0x45, (unsigned short)ev, pos, (CEntity*)((void*)entity), 0.0f, 0.94f, 0x21, 1.0f);
            this->field_7e = (char)((this->field_7e + 1) % 2);
            return;
        case 0x44f:
        case 0x450:
        case 0x457:
        case 0x489:
            a8 = 1.0f;
            slot = 2;
            sfx = 1;
            goto play2;
        case 0x453:
            if (!AEAudioHardware.IsSoundBankLoaded(0xa7, 0x1c)) {
                if (!AEAudioHardware.IsSoundBankLoaded(0x159, 0x1c))
                    return;
                PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, 4, 2, 0, 0.0f, 2.0f, 1.0f);
                return;
            }
            sfx = 3;
            a7 = 2.0f;
            goto pair3;
        case 0x454:
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, 1, 2, 0, 0.0f, 2.0f, 1.0f);
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, 0, 2, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x455:
            AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(0x454, this);
        case 0x405:
        case 0x451:
            check = 0;
            slot = 2;
            a7 = 2.0f;
            goto play1;
        case 0x459:
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, 0, 3, 1, -18.0f, 2.0f, 1.0f);
            this->field_8c = 1.0f;
            return;
        case 0x45a:
        case 0x45f:
            this->field_8c = 2.0f;
            return;
        case 0x45e:
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, 1, 3, 1, -18.0f, 2.0f, 1.0f);
            this->field_8c = 1.0f;
            return;
        case 0x462:
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, 2, 3, 1, 0.0f, 2.0f, 1.0f);
            return;
        case 0x463:
        case 0x49b:
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, 4, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x464:
            a8 = 1.0f;
            vol2 = 0.0f;
            check = 1;
            slot = 3;
            sfx = 5;
            break;
        case 0x466:
            sfx = 1;
            goto pair1;
        case 0x467:
            AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(0x466, this);
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, 2, 2, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x468:
            sfx = 2;
        pair1:
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, sfx, 2, 0, 0.0f, 2.0f, 1.0f);
            a7 = 2.0f;
        pair2:
            sfx = 0;
        pair3:
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, sfx, 2, 0, 0.0f, a7, 1.0f);
            return;
        case 0x469:
            if (!entity)
                AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(0x468, this);
            else
                AESoundManager.CancelSoundsOfThisEventPlayingForThisEntityAndPhysical(0x468, this, ((void*)entity));
            vol2 = 0.0f;
            check = 0;
            slot = 2;
            sfx = 3;
            a7 = 2.0f;
            a8 = 1.0f;
            break;
        case 0x46a:
            Func_4f7f30(5, 0x8f, 0x3a, (unsigned short)ev, pos, (CEntity*)((void*)entity), 0.0f, 1.0f, 0, 1.0f);
            a8 = 1.0f;
            check = 0;
            a7 = 1.0f;
            vol2 = 0.0f;
            sfx = 0x28;
            goto play5;
        case 0x46b:
            Func_4f7f30(2, 0x27, 0x21, (unsigned short)ev, pos, (CEntity*)((void*)entity), 0.0f, 1.0f, 0, 1.0f);
            Func_4f7f30(2, 0x27, 0x32, (unsigned short)ev, pos, (CEntity*)((void*)entity), 0.0f, 0.79f, 0x16, 1.0f);
            return;
        case 0x46c:
            if (entity) {
                AudioEngine.ReportWeaponEvent(0x91, 0x2b, (intptr_t)(void*)entity);
                return;
            }
            a8 = 1.0f;
            check = 0;
            a7 = 1.0f;
            vol2 = 0.0f;
            entity = 0;
            sfx = 0x2d;
            goto play5;
        case 0x46d:
            AudioEngine.ReportFrontendAudioEvent(0x2e, 0.0f, 1.0f);
            return;
        case 0x46e:
            AudioEngine.ReportFrontendAudioEvent(0x10, 0.0f, 1.0f);
            return;
        case 0x46f:
            Func_4f7f30(5, 0x8f, 0x22, (unsigned short)ev, pos, (CEntity*)((void*)entity), 5.0f, 1.0f, 0, 1.0f);
            a8 = 1.0f;
            check = 0;
            a7 = 1.0f;
            vol2 = 0.0f;
            sfx = 0x28;
            goto play5;
        case 0x470:
            a8 = 1.0f;
            check = 0;
            a7 = 1.0f;
            sfx = 0x52;
            vol2 = -3.0f;
            goto play5;
        case 0x471:
            a8 = 1.12f;
            goto frontend2b;
        case 0x473:
            a8 = 1.26f;
        frontend2b:
            AudioEngine.ReportFrontendAudioEvent(0x2b, 0.0f, a8);
            return;
        case 0x475:
            Func_4f7f30(2, 0x27, RandomTrackIndex(0x14, 0x1c), (unsigned short)ev, pos, (CEntity*)((void*)entity), 0.0f, 1.0f, 0, 1.0f);
            Func_4f7f30(2, 0x27, 0x41, (unsigned short)ev, pos, (CEntity*)((void*)entity), 0.0f, 1.0f, 0, 1.0f);
            return;
        case 0x476:
            AEAmbienceTrackManager.PlaySpecialMissionAmbienceTrack(0xa0);
            return;
        case 0x478:
            if (!entity) {
                AudioEngine.ReportWaterSplashAtPosition(*(CVector*)pos, -6.0f);
                return;
            }
            AudioEngine.ReportWaterSplash((CPed*)entity, -6.0f, 0);
            return;
        case 0x479:
            Func_4f7f30(2, 0x27, 0x13, (unsigned short)ev, pos, (CEntity*)((void*)entity), 0.0f, 1.0f, 0x41, 1.0f);
            return;
        case 0x47b:
            if (AESoundManager.AreSoundsOfThisEventPlayingForThisEntity((short)ev, this))
                return;
            Func_4f7f30(0x11, 0x4a, 7, (unsigned short)ev, pos, (CEntity*)((void*)entity), 0.0f, 1.0f, 0, 1.0f);
            this->m_LastMiniGameLoopTriggerTimeMs = gTimeMs;
            return;
        case 0x47e:
            AudioEngine.ReportFrontendAudioEvent(7, 0.0f, 1.0f);
            return;
        case 0x483:
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, 0, 2, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x484:
            a8 = 1.0f;
            vol2 = 0.0f;
            check = 0;
            slot = 2;
            sfx = 1;
            break;
        case 0x485:
            if (!entity)
                return;
            AudioEngine.ReportWeaponEvent(0x91, 0x1f, (intptr_t)(void*)entity);
            return;
        case 0x486:
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, 3, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x487:
            if (entity)
                pos = (float*)(entity->m_matrix ? &entity->m_matrix->pos : (CVector*)&entity->m_placement);
            m_explosion.AddAudioEvent_4e76c0(0x81, (CVector*)pos, 0.0f);
            return;
        case 0x48a:
            if (!entity)
                AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(0x489, this);
            else
                AESoundManager.CancelSoundsOfThisEventPlayingForThisEntityAndPhysical(0x489, this, ((void*)entity));
            return;
        case 0x48b:
            Func_4f7f30(0x29, 0, 0, (unsigned short)ev, pos, (CEntity*)((void*)entity), 0.0f, 1.0f, 0, 1.0f);
            return;
        case 0x48c: {
            CVector v;
            v.x = -1.0f;
            v.z = 0.0f;
            v.y = 0.0f;
            PlayMissionBankSound(ev, (float*)&v, 0, 0, 3, 0, 0.0f, 2.0f, 1.0f);
            v.x = 1.0f;
            v.y = 0.0f;
            v.z = 0.0f;
            PlayMissionBankSound(ev, (float*)&v, 0, 1, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        }
        case 0x48d:
            a8 = 0.79f;
            if (entity)
                pos = (float*)(entity->m_matrix ? &entity->m_matrix->pos : (CVector*)&entity->m_placement);
        door:
            m_door.AddAudioEvent_4e7310(0x9f, (CVector*)pos, 0.0f, a8);
            return;
        case 0x48e:
            if (!entity) {
                m_door.AddAudioEvent_4e7310(0xa0, (CVector*)pos, 0.0f, 1.0f);
                return;
            }
        doorEntity:
            m_door.AddAudioEvent_4e7310(0xa0, (entity->m_matrix ? &entity->m_matrix->pos : (CVector*)&entity->m_placement), 0.0f, 1.0f);
            return;
        case 0x491:
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, 1, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x492:
            a8 = 1.0f;
            vol2 = 0.0f;
            check = 0;
            slot = 3;
            sfx = 6;
            break;
        case 0x493:
            a8 = 1.0f;
        play4:
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, 1, 3, 0, 0.0f, 2.0f, a8);
            return;
        case 0x495:
            vol2 = 0.0f;
            check = 0;
            slot = 3;
            sfx = 5;
            a8 = 0.67f;
            break;
        case 0x496:
            a8 = 0.79f;
        play3:
            slot = 3;
            sfx = 5;
        play2:
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, sfx, slot, 0, 0.0f, 2.0f, a8);
            return;
        case 0x498:
            vol2 = 0.0f;
            check = 1;
            slot = 3;
            sfx = 8;
            a8 = 0.38f;
            break;
        case 0x499:
            PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, 0, 3, 1, 0.0f, 2.0f, 1.0f);
            this->m_LastMiniGameLoopTriggerTimeMs = gTimeMs;
            return;
        case 0x49c:
            vol2 = 0.0f;
            check = 0;
            slot = 3;
            sfx = 7;
            a8 = 1.0f;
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
            if (!BloodOn() || !entity || (entity->m_typeStatus & 7) != 3)
                return;
            ((CPed*)entity)->m_audio.Func_4ed9e0(0x77, 0.0f, 1.0f, entity, 0, 0, 0);
            return;
        case 0x4a6:
            a8 = 1.0f;
            check = 0;
            a7 = 1.0f;
            vol2 = 0.0f;
            sfx = RandomTrackIndex(0x4e, 0x50);
        play5:
            // here a7 / vol2 / check / a8 are the 0x4f7f30 arguments a7 / a6 / a8 / a9
            Func_4f7f30(5, 0x8f, sfx, (unsigned short)ev, pos, (CEntity*)((void*)entity), vol2, a7, check, a8);
            return;
    }
    PlayMissionBankSound(ev, pos, (intptr_t)(void*)entity, sfx, slot, check, vol2, a7, a8);
}

// 0x4fa4e0
void CAEScriptAudioEntity::ReportMissionAudioEventAtPosition(int ev, float* pos) { ProcessMissionAudioEvent(ev, pos, 0, 0.0f, 1.0f); }

// as 0x4fa4e0 for an entity a1, at position (-1000, -1000, -1000)
// 0x4fa510
void CAEScriptAudioEntity::ReportMissionAudioEvent(int ev, CEntity* entity, float a2, float a3) {
    float pos[3];
    pos[2] = pos[1] = pos[0] = -1000.0f;
    ProcessMissionAudioEvent(ev, pos, (CEntity*)((void*)entity), a2, a3);
}

// 0x4f7980
int CAEScriptAudioEntity::GetMissionAudioEvent(unsigned char slot) { return m_aMissionAudioSlots[slot].m_Event; }
// 0x4f7a20
int CAEScriptAudioEntity::SetMissionAudioPosition(unsigned char index, void* position) {
    CAEMissionAudioSlot& slot = m_aMissionAudioSlots[index];
    (int&)slot.m_Position.x = ((int*)position)[0];
    (int&)slot.m_Position.y = ((int*)position)[1];
    (int&)slot.m_Position.z = ((int*)position)[2];
    slot.m_Entity = 0;
    return (index << 5) + (intptr_t)this; // sic: the original returns this + index*0x20, without +0x90.
}

// an audio entity owning 4 sound slots (0x20 each at +0x90) and an entity at +0x110 (class unknown)
// (CAEScriptAudioEntity, vtable 0x8ad81c, inside the audio engine at +0x2a0; slot i at +0x90 + i * 0x20:
// position, +0xc the entity, +0x10 the playing sound, +0x14 the id, +0x18 bank, +0x1c sound; bank slots 0x1a..)
// the script audio entity: CAEScriptAudioEntity (AEAudioEntity.h)
// 0x4f78b0
char CAEScriptAudioEntity::GetMissionAudioLoadingStatus(int slot) {
    unsigned char i = (unsigned char)slot;
    char r = 1;
    if (i < 4) {
        CAEMissionAudioSlot* b = &m_aMissionAudioSlots[i]; // the original keeps this + i * 0x20 and reads the fields at +0xa8 / +0xac
        if (b->m_Bank >= 0) {
            if (b->m_SoundId >= 0) {
                unsigned short sid = i;
                sid += 0x1a;
                r = AEAudioHardware.GetSoundLoadingStatus((unsigned short)b->m_Bank, (unsigned short)b->m_SoundId, sid);
            } else {
                unsigned short sid = i;
                sid += 0x1a;
                r = AEAudioHardware.GetSoundBankLoadingStatus((unsigned short)b->m_Bank, sid);
            }
        }
    }
    return r;
}

// 0x4f7930 target: ?IsMissionAudioSampleFinished@CAEScriptAudioEntity@@QAE_NH@Z
__declspec(noinline) bool CAEScriptAudioEntity::IsMissionAudioSampleFinished(int slot) {
    unsigned char i = (unsigned char)slot;
    if (i >= 4)
        return true;
    if (i >= 2) {
        bool f = AESoundManager.AreSoundsPlayingInBankSlot((short)(i + 0x1a)) == 0;
        return f;
    }
    bool e = m_aMissionAudioSlots[i].m_Sound == 0; // separate bool: keeps the zero compare as cmp mem,0
    return e;
}

// 0x4f79a0
void CAEScriptAudioEntity::ClearMissionAudio(int slot) {
    unsigned char i = (unsigned char)slot;
    if (i >= 4)
        return;
    AESoundManager.CancelSoundsInBankSlot((short)(i + 0x1a), true);
    CVector v;
    v.x = g_8a2478;
    v.y = g_8a2478;
    v.z = g_8a2478;
    m_aMissionAudioSlots[i].m_Position = v;
    m_aMissionAudioSlots[i].m_Sound = 0;
    m_aMissionAudioSlots[i].m_Entity = 0;
}

// 0x4f7a60
void CAEScriptAudioEntity::AttachMissionAudioToPhysical(unsigned char slot, void* entity) {
    CVector v;
    v.x = g_8a2478;
    v.y = g_8a2478;
    v.z = g_8a2478;
    m_aMissionAudioSlots[slot].m_Position = v;
    m_aMissionAudioSlots[slot].m_Entity = (CEntity*)entity;
}

// resets the 4 sounds (bank slots 0x1a..0x1d) and the entity
// 0x4f7ab0
void CAEScriptAudioEntity::Reset() {
    for (int i = 0; i < 4; i++)
        ClearMissionAudio(i); // the original inlines ClearMissionAudio here
    this->m_Crane = (void*)(intptr_t)(0);
    this->field_8c = 2.0f;
    this->field_7c = 0;
    this->field_7d = 0;
}

// keeps event 0x3fb's sound (bank 0x28 sfx 0x2c) going on the entity +0x110
bool Func_46fd30(const CVector* a, const CVector* b); // 0x46fd30 (vectors equal)
// 0x4f7b50
void CAEScriptAudioEntity::PreloadMissionAudio(int slot, int id) {
    unsigned char i = (unsigned char)slot;
    if (i >= 4 || !IsMissionAudioSampleFinished(slot))
        return;
    CAEMissionAudioSlot* t = &m_aMissionAudioSlots[i];
    if (!GetBankAndSoundFromScriptSlotAudioEvent(&id, &t->m_Bank, &t->m_SoundId, i))
        return;
    if (t->m_SoundId >= 0)
        AEAudioHardware.LoadSound((unsigned short)t->m_Bank, (unsigned short)t->m_SoundId, (unsigned short)(i + 0x1a));
    else
        AEAudioHardware.LoadSoundBank((unsigned short)t->m_Bank, (unsigned short)(i + 0x1a));
    CVector v;
    v.x = v.y = v.z = g_8a2478;
    m_aMissionAudioSlots[i].m_Event = id;
    m_aMissionAudioSlots[i].m_Position.x = v.x;
    m_aMissionAudioSlots[i].m_Position.y = v.y;
    m_aMissionAudioSlots[i].m_Entity = 0;
    m_aMissionAudioSlots[i].m_Position.z = v.z;
}

// slots 0 / 1 sound in the world (at the entity, else at the position, else front end), 2 / 3 front end
// 0x4f7c30
void CAEScriptAudioEntity::PlayLoadedMissionAudio(int slot) {
    CAESound snd;
    bool frontEnd = false, world = false;
    unsigned char i = (unsigned char)slot;
    if (i >= 4)
        return;
    CAEMissionAudioSlot* t = &m_aMissionAudioSlots[i];
    if (t->m_Bank < 0 || t->m_SoundId < 0 || GetMissionAudioLoadingStatus(slot) != 1)
        return;
    int id = t->m_Event;
    float vol;
    if (id == 0xffff)
        vol = -100.0f;
    else {
        vol = (float)gFrontendVolumes[id];
        if (i < 2) {
            world = true;
            if (vol == -128.0f)
                vol = 6.0f;
        }
    }
    float x, y, z;
    CEntity* e = t->m_Entity;
    if (e) {
        CMatrix* m = e->m_matrix;
        float* p = m ? (float*)&m->pos : (float*)&e->m_placement;
        x = p[0];
        y = p[1];
        z = p[2];
    } else {
        CVector unset, zero;
        unset.x = unset.y = unset.z = -1000.0f;
        zero.x = zero.y = zero.z = 0.0f;
        if (Func_46fd30(&t->m_Position, &unset) || Func_46fd30(&t->m_Position, &zero)) {
            frontEnd = true;
            x = 0.0f;
            y = 1.0f;
            z = 0.0f;
        } else {
            x = t->m_Position.x;
            y = t->m_Position.y;
            z = t->m_Position.z;
        }
    }
    snd.Initialise((short)(i + 0x1a), (short)t->m_SoundId, this, x, y, z, vol, 2.0f, 1.0f, 1.0f, false, 0, 0.0f, 0);
    snd.m_Flags = 0xe;
    snd.SetFlags(1, frontEnd);
    snd.SetFlags(0x100, world);
    snd.SetFlags(0x200, world);
    snd.SetFlags(0x800, world);
    t->m_Sound = AESoundManager.RequestNewSound(&snd);
}

// the slot's position: its entity's, else its own unless unset (-1000) or zero
// 0x4f7e70
void* CAEScriptAudioEntity::GetMissionAudioPosition(unsigned char slot) {
    CEntity* e = m_aMissionAudioSlots[slot].m_Entity;
    if (e) {
        CMatrix* m = e->m_matrix;
        return m ? (float*)&m->pos : (float*)&e->m_placement;
    }
    float* p = &m_aMissionAudioSlots[slot].m_Position.x;
    if (p[0] == g_8a8d20 && p[1] == g_8a8d20 && p[2] == g_8a8d20)
        return 0;
    if (p[0] == 0.0f && p[1] == 0.0f && p[2] == 0.0f)
        return 0;
    return p;
}

// plays sfx (bank slot a0, bank a1) as this entity's sound at +8: at the entity, else at pos (the
// listener when pos is unset / zero)
// 0x4f7f30
void CAEScriptAudioEntity::Func_4f7f30(int bank, int sfx, int a2, unsigned short event, float* pos, CEntity* entity,
                                       float a6, float a7, int a8, float a9) {
    bool frontEnd = false;
    if (!AEAudioHardware.IsSoundBankLoaded(sfx, bank))
        return;
    float vol = (float)gFrontendVolumes[event] + a6;
    float x, y, z;
    if (entity) {
        CEntity* e = entity;
        CMatrix* m = e->m_matrix;
        float* p = m ? (float*)&m->pos : (float*)&e->m_placement;
        x = p[0];
        y = p[1];
        z = p[2];
    } else {
        CVector zero;
        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;
        if ((pos[0] == -1000.0f && pos[1] == -1000.0f && pos[2] == -1000.0f) || Func_46fd30((CVector*)pos, &zero)) {
            x = 0.0f;
            y = 1.0f;
            z = 0.0f;
            frontEnd = true;
        } else {
            x = pos[0];
            y = pos[1];
            z = pos[2];
        }
    }
    CAESound* s = &this->m_Sound;
    s->Initialise((short)bank, (short)a2, this, x, y, z, vol, a9, a7, 1.0f, false, 0, 0.0f, 0);
    s->m_PlayTime = (short)a8;
    s->m_Flags = 0x26;
    s->SetFlags(1, frontEnd);
    if (entity) {
        s->SetFlags(0x80, 1);
        s->RegisterWithPhysicalEntity(((void*)entity));
    }
    this->m_Sound.m_Event = event;
    AESoundManager.RequestNewSound(s);
}

// plays sound a3 of bank slot 0x1a + a4 (slots 2 / 3 only) as this entity's sound at +8: at the
// entity a2, else at pos (the listener when pos is unset / zero / (-1,0,0) / (1,0,0)); a5: not if
// this event is already playing
// 0x4f80c0
void CAEScriptAudioEntity::PlayMissionBankSound(int ev, float* pos, int a2, int a3, int a4, int a5, float a6, float a7, float a8) {
    bool frontEnd = false;
    unsigned char slot = (unsigned char)a4;
    if ((unsigned char)(slot - 2) > 1)
        return;
    if ((char)a5 && AESoundManager.AreSoundsOfThisEventPlayingForThisEntity((short)ev, (CAEAudioEntity*)this))
        return;
    unsigned short bankSlot = (unsigned short)(slot + 0x1a);
    if (!AEAudioHardware.IsSoundBankLoaded((unsigned short)m_aMissionAudioSlots[slot].m_Bank, bankSlot))
        return;
    int id = (unsigned short)ev;
    float vol = (float)gFrontendVolumes[id] + a6;
    float x, y, z;
    CEntity* e = (CEntity*)a2;
    if (e) {
        CMatrix* m = e->m_matrix;
        float* p = m ? (float*)&m->pos : (float*)&e->m_placement;
        x = p[0];
        y = p[1];
        z = p[2];
    } else {
        CVector v;
        v.x = v.y = v.z = -1000.0f;
        if (Func_46fd30((CVector*)pos, &v)) {
            x = 0.0f;
            y = 1.0f;
            z = 0.0f;
            frontEnd = true;
        } else {
            v.x = v.y = v.z = 0.0f;
            if (Func_46fd30((CVector*)pos, &v)) {
                x = 0.0f;
                y = 1.0f;
                z = 0.0f;
                frontEnd = true;
            } else {
                v.x = -1.0f;
                v.y = v.z = 0.0f;
                if (!Func_46fd30((CVector*)pos, &v)) {
                    v.x = 1.0f;
                    v.y = v.z = 0.0f;
                    if (!Func_46fd30((CVector*)pos, &v)) {
                        x = pos[0];
                        y = pos[1];
                        z = pos[2];
                        goto play;
                    }
                }
                x = pos[0];
                y = pos[1];
                z = pos[2];
                frontEnd = true;
            }
        }
    }
play:
    CAESound* s = &this->m_Sound;
    s->Initialise(bankSlot, (short)a3, this, x, y, z, vol, a7, a8, 1.0f, false, 0, 0.0f, 0);
    s->m_Flags = 6;
    s->SetFlags(1, frontEnd);
    if (a2) {
        s->SetFlags(0x80, 1);
        s->RegisterWithPhysicalEntity((void*)a2);
    }
    this->m_Sound.m_Event = id;
    AESoundManager.RequestNewSound(s);
}

// 0x4f82c0
void CAEScriptAudioEntity::Service() {
    float pos[3] = {g_8a2478, g_8a2478, g_8a2478};
    if (this->m_Crane && (short)AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(0x3fb, this) == 0)
        Func_4f7f30(0x28, 0x2c, 0, 0x3fb, pos, (CEntity*)this->m_Crane, 0.0f, 1.0f, 0, 2.5f);
}

// the sound update callback: a slot's sound follows its entity (playPos -1: the slot's sound has ended);
// the other script sounds by event (+0x80 their start time, +0x84 / +0x88 volume and speed, +0x8c a mode)
// 0x4f8340
void CAEScriptAudioEntity::UpdateParameters(CAESound* sound, short playPos) {
    CAESound* s = sound;
    float pos[3] = {-1000.0f, -1000.0f, -1000.0f};
    if (!s)
        return;
    for (int i = 0; i < 4; i++) {
        CAEMissionAudioSlot* t = &m_aMissionAudioSlots[i];
        if (t->m_Sound == s) {
            if ((short)playPos == -1) {
                t->m_Sound = 0;
                return;
            }
            CEntity* e = t->m_Entity;
            if (e) {
                CMatrix* m = e->m_matrix;
                float* p = m ? (float*)&m->pos : (float*)&e->m_placement;
                s->SetPosition(p[0], p[1], p[2]);
            }
            continue;
        }
        float* sv = &s->m_Volume;
        float* ss = &s->m_Speed;
        unsigned now = gTimeMs;
        unsigned& start = this->m_LastMiniGameLoopTriggerTimeMs;
        int ev = s->m_Event;
        switch (ev) {
            case 0x68:
                if (now > start + 300) {
                    s->StopSoundAndForget();
                    start = 0;
                    Func_4f7f30(0x28, 0x2c, 2, 0x3fd, &s->m_CurrPos.x, s->m_PhysicalEntity, -12.0f, 1.0f, 0,
                                2.5f);
                } else {
                    *sv = this->field_84;
                    *ss = this->m_CraneFrequencyScaling;
                }
                break;
            case 0x43e:
                if (now > start + 4500) {
                    if (*sv > -40.0f)
                        *sv = (float)(*sv - (double)0.1f);
                    else {
                        s->StopSoundAndForget();
                        start = 0;
                    }
                    if (*ss > 0.0f) {
                        float n = (float)(*ss - (double)0.001f);
                        *ss = 0.0f > n ? 0.0f : n;
                    }
                }
                if (now > start + 4800 && !field_7c) {
                    PlayMissionBankSound(0x488, pos, 0, RandomTrackIndex(1, 3), 3, 0, 0.0f, 2.0f, 1.0f);
                    field_7c = 1;
                }
                break;
            case 0x459:
            case 0x45e: {
                float target = (float)gFrontendVolumes[ev];
                float mode = this->field_8c;
                if (mode == 1.0f) {
                    if (target > *sv) {
                        float n = (float)(*sv + (double)0.1f);
                        *sv = target <= n ? target : n;
                    }
                } else if (mode == 2.0f) {
                    target = target - 18.0f;
                    if (target < *sv) {
                        float n = (float)(*sv - (double)0.1f);
                        *sv = target >= n ? target : n;
                    } else
                        s->StopSoundAndForget();
                }
                break;
            }
            case 0x412:
            case 0x48f:
            case 0x499:
                if (now > start + 300) {
                    s->StopSoundAndForget();
                    start = 0;
                }
                break;
            case 0x47b:
                if (now > start + 500) {
                    s->StopSoundAndForget();
                    start = 0;
                }
                break;
        }
    }
}
