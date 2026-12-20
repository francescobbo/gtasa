#include "AEScriptAudioEntity.h"
#include "AEAudioUtility.h"
#include "AEAudioGameState.h"
#include "AEAudioHardware.h"
#include "AESoundManager.h"
#include "AudioEngine.h"
// Provisional source split by class ownership; original object boundaries are not established.
#include "Entity.h"
#include <windows.h>
#include <math.h>
#include "AEAudioEntity.h"
#include "AESound.h"
#include "Ped.h"
#include "Matrix.h"
#include "AEAmbienceTrackManager.h"
#include "Timer.h"
#include "GameFlags.h"
#include "ScriptBrainsAndTaskHelpers.h"


// keeps event 0x3fb's sound (bank 0x28 sfx 0x2c) going on the entity +0x110

// the scripted sound events (script commands' audio event ids): mission sounds in bank slots 0x1a.. (0x4f80c0)
// or as this entity's own sound (0x4f7f30), front-end sounds, door / explosion / ambience sounds; +0x7d the
// event 0x3fb loop (bank 0x2c in slot 0x28) is on, +0x80 a start time, +0x84 / +0x88 volume and speed of
// event 0x68, +0x8c a mode, +0x110 the loop's entity
// 0x4f86d0
void CAEScriptAudioEntity::ProcessMissionAudioEvent(int ev, float* pos, CEntity* entity, float vol, float speed) {
    int id = (unsigned short)ev;
    if (id <= 1000) {
        if (id == 1000) {
            DisableHelicoptors();
            return;
        }
        if (id != 0x68 || !m_bInACrane)
            return;
        if (!AESoundManager.AreSoundsOfThisEventPlayingForThisEntityAndPhysical((short)ev, this, entity))
            Func_4f7f30(0x28, 0x2c, 1, (unsigned short)ev, pos, entity, vol, speed, 0, 2.5f);
        this->m_fCraneVolume = (float)gFrontendVolumes[id] + vol;
        this->m_CraneFrequencyScaling = speed;
        this->m_LastMiniGameLoopTriggerTimeMs = gTimeMs;
        return;
    }
    switch (id) {
        case 0x3e9:
            EnableHelicoptors();
            return;
        case 0x412:
        case 0x48f:
            PlayMissionBankSound(ev, pos, entity, 0, 3, 1, 0.0f, 2.0f, 1.0f);
            this->m_LastMiniGameLoopTriggerTimeMs = gTimeMs;
            return;
        case 0x413:
            PlayMissionBankSound(ev, pos, entity, 2, 3, 1, 0.0f, 2.0f, 1.0f);
            return;
        case 0x414:
            PlayMissionBankSound(ev, pos, entity, 1, 3, 1, 0.0f, 2.0f, 1.0f);
            return;
        case 0x415:
            PlayMissionBankSound(ev, pos, entity, 5, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x417:
        case 0x49a:
            PlayMissionBankSound(ev, pos, entity, 3, 3, 1, 0.0f, 2.0f, 1.0f);
            return;
        case 0x418:
            PlayMissionBankSound(ev, pos, entity, 7, 3, 1, 0.0f, 2.0f, 1.0f);
            return;
        case 0x419:
            PlayMissionBankSound(ev, pos, entity, 6, 3, 1, 0.0f, 2.0f, 1.0f);
            return;
        case 0x41a:
            PlayMissionBankSound(ev, pos, entity, 9, 3, 1, 0.0f, 2.0f, 1.0f);
            return;
        case 0x41b:
            PlayMissionBankSound(ev, pos, entity, 10, 3, 1, 0.0f, 2.0f, 1.0f);
            return;
        case 0x411:
            PlayMissionBankSound(ev, pos, entity, 8, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x42c:
            AEAmbienceTrackManager.PlaySpecialMissionAmbienceTrack(0x96);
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
        case 0x423:
            PlayMissionBankSound(ev, pos, entity, 5, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x424:
        case 0x45b:
        case 0x494:
            PlayMissionBankSound(ev, pos, entity, 2, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x425:
        case 0x45c:
            PlayMissionBankSound(ev, pos, entity, 3, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x428:
            PlayMissionBankSound(ev, pos, entity, 6, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x429:
        case 0x460:
            PlayMissionBankSound(ev, pos, entity, 0, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x408:
        case 0x42a:
        case 0x432:
        case 0x442:
        case 0x461:
            PlayMissionBankSound(ev, pos, entity, 1, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x42b:
            PlayMissionBankSound(ev, pos, entity, 4, 3, 1, 0.0f, 2.0f, 1.0f);
            return;
        case 0x426:
            AEAmbienceTrackManager.PlaySpecialMissionAmbienceTrack(0x99);
            return;
        case 0x462:
            PlayMissionBankSound(ev, pos, entity, 2, 3, 1, 0.0f, 2.0f, 1.0f);
            return;
        case 0x463:
        case 0x49b:
            PlayMissionBankSound(ev, pos, entity, 4, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x464:
            PlayMissionBankSound(ev, pos, entity, 5, 3, 1, 0.0f, 2.0f, 1.0f);
            return;
        case 0x486:
            PlayMissionBankSound(ev, pos, entity, 3, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x476:
            AEAmbienceTrackManager.PlaySpecialMissionAmbienceTrack(0xa0);
            return;
        case 0x42e:
            PlayMissionBankSound(ev, pos, entity, 6, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x430:
            PlayMissionBankSound(ev, pos, entity, 2, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x431:
        case 0x497:
            PlayMissionBankSound(ev, pos, entity, 5, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x433:
            PlayMissionBankSound(ev, pos, entity, 1, 3, 0, 0.0f, 2.0f, 0.79f);
            return;
        case 0x436:
            PlayMissionBankSound(ev, pos, entity, 3, 3, 1, 0.0f, 2.0f, 1.0f);
            return;
        case 0x434:
            AEAmbienceTrackManager.PlaySpecialMissionAmbienceTrack(0x8d);
            return;
        case 0x492:
            PlayMissionBankSound(ev, pos, entity, 6, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x493:
            PlayMissionBankSound(ev, pos, entity, 1, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x495:
            PlayMissionBankSound(ev, pos, entity, 5, 3, 0, 0.0f, 2.0f, 0.67f);
            return;
        case 0x496:
            PlayMissionBankSound(ev, pos, entity, 5, 3, 0, 0.0f, 2.0f, 0.79f);
            return;
        case 0x498:
            PlayMissionBankSound(ev, pos, entity, 8, 3, 1, 0.0f, 2.0f, 0.38f);
            return;
        case 0x499:
            PlayMissionBankSound(ev, pos, entity, 0, 3, 1, 0.0f, 2.0f, 1.0f);
            this->m_LastMiniGameLoopTriggerTimeMs = gTimeMs;
            return;
        case 0x49c:
            PlayMissionBankSound(ev, pos, entity, 7, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x49d:
            AEAmbienceTrackManager.PlaySpecialMissionAmbienceTrack(0xac);
            return;
        case 0x40b:
        case 0x481:
            if (entity)
                pos = entity->m_matrix ? &entity->m_matrix->pos.x : &entity->m_placement.x;
            m_door.AddAudioEvent_4e7310(0x9f, (CVector*)pos, 0.0f, 1.0f);
            return;
        case 0x40c:
        case 0x482:
            if (!entity) {
                m_door.AddAudioEvent_4e7310(0xa0, (CVector*)pos, 0.0f, 1.0f);
                return;
            }
            m_door.AddAudioEvent_4e7310(0xa0, (entity->m_matrix ? &entity->m_matrix->pos : (CVector*)&entity->m_placement), 0.0f, 1.0f);
            return;
        case 0x485:
            if (!entity)
                return;
            AudioEngine.ReportWeaponEvent(0x91, 0x1f, entity);
            return;
        case 0x46c:
            if (entity) {
                AudioEngine.ReportWeaponEvent(0x91, 0x2b, entity);
                return;
            }
            entity = 0;
            Func_4f7f30(5, 0x8f, 0x2d, (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0, 1.0f);
            return;
        case 0x487:
            if (entity)
                pos = entity->m_matrix ? &entity->m_matrix->pos.x : &entity->m_placement.x;
            m_explosion.AddAudioEvent_4e76c0(0x81, (CVector*)pos, 0.0f);
            return;
        case 0x46b:
            Func_4f7f30(2, 0x27, 0x21, (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0, 1.0f);
            Func_4f7f30(2, 0x27, 0x32, (unsigned short)ev, pos, entity, 0.0f, 0.79f, 0x16, 1.0f);
            return;
        case 0x479:
            Func_4f7f30(2, 0x27, 0x13, (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0x41, 1.0f);
            return;
        case 0x44c:
            if (!this->m_nMeshGateTriggerCount)
                Func_4f7f30(2, 0x27, 0x46, (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0x3e, 1.0f);
            else
                Func_4f7f30(2, 0x27, 0x45, (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0x3f, 1.0f);
            this->m_nMeshGateTriggerCount = (char)((this->m_nMeshGateTriggerCount + 1) % 2);
            return;
        case 0x44d:
            if (!this->m_nMeshGateTriggerCount)
                Func_4f7f30(2, 0x27, 0x46, (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0x19, 1.0f);
            else
                Func_4f7f30(2, 0x27, 0x45, (unsigned short)ev, pos, entity, 0.0f, 0.94f, 0x21, 1.0f);
            this->m_nMeshGateTriggerCount = (char)((this->m_nMeshGateTriggerCount + 1) % 2);
            return;
        case 0x46a:
            Func_4f7f30(5, 0x8f, 0x3a, (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0, 1.0f);
            Func_4f7f30(5, 0x8f, 0x28, (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0, 1.0f);
            return;
        case 0x46f:
            Func_4f7f30(5, 0x8f, 0x22, (unsigned short)ev, pos, entity, 5.0f, 1.0f, 0, 1.0f);
            Func_4f7f30(5, 0x8f, 0x28, (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0, 1.0f);
            return;
        case 0x470:
            Func_4f7f30(5, 0x8f, 0x52, (unsigned short)ev, pos, entity, -3.0f, 1.0f, 0, 1.0f);
            return;
        case 0x3f1:
        case 0x474:
        case 0x47c:
            Func_4f7f30(2, 0x27, RandomTrackIndex(0x14, 0x1c), (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0, 1.0f);
            return;
        case 0x4a5:
            if (!BloodOn() || !entity || (entity->m_typeStatus & 7) != 3)
                return;
            ((CPed*)entity)->m_audio.AddAudioEvent(0x77, 0.0f, 1.0f, entity, 0, 0, 0);
            return;
        case 0x468:
            PlayMissionBankSound(ev, pos, entity, 2, 2, 0, 0.0f, 2.0f, 1.0f);
            PlayMissionBankSound(ev, pos, entity, 0, 2, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x469:
            if (!entity)
                AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(0x468, this);
            else
                AESoundManager.CancelSoundsOfThisEventPlayingForThisEntityAndPhysical(0x468, this, entity);
            PlayMissionBankSound(ev, pos, entity, 3, 2, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x44f:
        case 0x450:
        case 0x457:
        case 0x489:
            PlayMissionBankSound(ev, pos, entity, 1, 2, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x48a:
            if (!entity)
                AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(0x489, this);
            else
                AESoundManager.CancelSoundsOfThisEventPlayingForThisEntityAndPhysical(0x489, this, entity);
            return;
        case 0x3f3:
        case 0x43f:
            PlayMissionBankSound(ev, pos, entity, 3, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x402:
        case 0x441:
            PlayMissionBankSound(ev, pos, entity, 0, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x440:
            if (!entity)
                AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(0x441, this);
            else
                AESoundManager.CancelSoundsOfThisEventPlayingForThisEntityAndPhysical(0x441, this, entity);
            PlayMissionBankSound(ev, pos, entity, 2, 3, 0, 0.0f, 2.0f, 1.0f);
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
            PlayMissionBankSound(ev, pos, entity, 0, 3, 0, 0.0f, 2.0f, 1.0f);
            this->m_LastMiniGameLoopTriggerTimeMs = gTimeMs;
            m_bMiniGameOneShotTriggered = 0;
            return;
        case 0x3f6:
            PlayMissionBankSound(ev, pos, entity, 10, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x3f8:
            PlayMissionBankSound(ev, pos, entity, 8, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x3f9:
            PlayMissionBankSound(ev, pos, entity, RandomTrackIndex(3, 5), 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x3fa:
        case 0x45d:
            PlayMissionBankSound(ev, pos, entity, 7, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x454:
            PlayMissionBankSound(ev, pos, entity, 1, 2, 0, 0.0f, 2.0f, 1.0f);
            PlayMissionBankSound(ev, pos, entity, 0, 2, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x455:
            AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(0x454, this);
        case 0x405:
        case 0x451:
            PlayMissionBankSound(ev, pos, entity, 2, 2, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x3f2:
            PlayMissionBankSound(ev, pos, entity, RandomTrackIndex(0, 2), 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x3f4:
            if (AESoundManager.AreSoundsOfThisEventPlayingForThisEntity((short)ev, this))
                return;
        case 0x416:
        case 0x42f:
            PlayMissionBankSound(ev, pos, entity, 4, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x3ef:
            PlayMissionBankSound(ev, pos, entity, 0, 2, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x3f0:
            AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(0x3ef, this);
            return;
        case 0x3ed:
        case 0x406:
        case 0x47f:
            PlayMissionBankSound(ev, pos, entity, 1, 2, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x3ee:
            AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(0x3ed, this);
            return;
        case 0x453:
            if (!AEAudioHardware.IsSoundBankLoaded(0xa7, 0x1c)) {
                if (!AEAudioHardware.IsSoundBankLoaded(0x159, 0x1c))
                    return;
                PlayMissionBankSound(ev, pos, entity, 4, 2, 0, 0.0f, 2.0f, 1.0f);
                return;
            }
            PlayMissionBankSound(ev, pos, entity, 3, 2, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x40f:
            Func_4f7f30(5, 0x8f, 0x41, (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0, 1.0f);
            return;
        case 0x48c: {
            CVector v;
            v = CVector(-1.0f, 0.0f, 0.0f);
            PlayMissionBankSound(ev, &v.x, 0, 0, 3, 0, 0.0f, 2.0f, 1.0f);
            v = CVector(1.0f, 0.0f, 0.0f);
            PlayMissionBankSound(ev, &v.x, 0, 1, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        }
        case 0x48d:
            if (entity)
                pos = entity->m_matrix ? &entity->m_matrix->pos.x : &entity->m_placement.x;
            m_door.AddAudioEvent_4e7310(0x9f, (CVector*)pos, 0.0f, 0.79f);
            return;
        case 0x48e:
            if (!entity) {
                m_door.AddAudioEvent_4e7310(0xa0, (CVector*)pos, 0.0f, 1.0f);
                return;
            }
            m_door.AddAudioEvent_4e7310(0xa0, (entity->m_matrix ? &entity->m_matrix->pos : (CVector*)&entity->m_placement), 0.0f, 1.0f);
            return;
        case 0x48b:
            Func_4f7f30(0x29, 0, 0, (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0, 1.0f);
            return;
        case 0x447:
            Func_4f7f30(2, 0x27, 0x41, (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0x10, 1.0f);
            return;
        case 0x3fb:
            if (!AEAudioHardware.IsSoundBankLoaded(0x2c, 0x28)) {
                if (AESoundManager.AreSoundsPlayingInBankSlot(0x28))
                    AESoundManager.CancelSoundsInBankSlot(0x28, 0);
                AEAudioHardware.LoadSoundBank(0x2c, 0x28);
            }
            this->m_Crane = (void*)entity;
            m_bInACrane = 1;
            return;
        case 0x3fe:
            if (!m_bInACrane)
                return;
            AESoundManager.CancelSoundsInBankSlot(0x28, 1);
            Func_4f7f30(0x28, 0x2c, 3, (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0, 2.5f);
            this->m_Crane = 0;
            m_bInACrane = 0;
            return;
        case 0x3fc:
            if (!m_bInACrane ||AESoundManager.AreSoundsOfThisEventPlayingForThisEntityAndPhysical((short)ev, this, entity))
                return;
            Func_4f7f30(0x28, 0x2c, 1, (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0, 2.5f);
            return;
        case 0x3fd:
            if (!m_bInACrane)
                return;
            if (!entity)
                AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(0x3fc, this);
            else
                AESoundManager.CancelSoundsOfThisEventPlayingForThisEntityAndPhysical(0x3fc, this, entity);
            Func_4f7f30(0x28, 0x2c, 2, (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0, 2.5f);
            return;
        case 0x403:
            Func_4f7f30(2, 0x27, 0x13, (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0x46, 1.0f);
            return;
        case 0x459:
            PlayMissionBankSound(ev, pos, entity, 0, 3, 1, -18.0f, 2.0f, 1.0f);
            this->m_fMissionSoundEnvelopePhase = 1.0f;
            return;
        case 0x45a:
        case 0x45f:
            this->m_fMissionSoundEnvelopePhase = 2.0f;
            return;
        case 0x45e:
            PlayMissionBankSound(ev, pos, entity, 1, 3, 1, -18.0f, 2.0f, 1.0f);
            this->m_fMissionSoundEnvelopePhase = 1.0f;
            return;
        case 0x404:
            if (!AEAudioHardware.IsSoundBankLoaded(0xf2, 0x1c)) {
                if (!AEAudioHardware.IsSoundBankLoaded(0x159, 0x1c))
                    return;
                PlayMissionBankSound(ev, pos, entity, 3, 2, 0, 0.0f, 2.0f, 1.0f);
                return;
            }
        case 0x44e:
        case 0x456:
        case 0x465:
        case 0x480:
            PlayMissionBankSound(ev, pos, entity, 0, 2, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x475:
            Func_4f7f30(2, 0x27, RandomTrackIndex(0x14, 0x1c), (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0, 1.0f);
            Func_4f7f30(2, 0x27, 0x41, (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0, 1.0f);
            return;
        case 0x3ea:
            Func_4f7f30(2, 0x27, 0x40, (unsigned short)ev, pos, entity, 0.0f, 0.79f, 0x23, 1.0f);
            return;
        case 0x483:
            PlayMissionBankSound(ev, pos, entity, 0, 2, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x484:
            PlayMissionBankSound(ev, pos, entity, 1, 2, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x466:
            PlayMissionBankSound(ev, pos, entity, 1, 2, 0, 0.0f, 2.0f, 1.0f);
            PlayMissionBankSound(ev, pos, entity, 0, 2, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x467:
            AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(0x466, this);
            PlayMissionBankSound(ev, pos, entity, 2, 2, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x409:
        case 0x490:
            PlayMissionBankSound(ev, pos, entity, 0, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x40a:
            if (!entity)
                AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(0x409, this);
            else
                AESoundManager.CancelSoundsOfThisEventPlayingForThisEntityAndPhysical(0x409, this, entity);
            return;
        case 0x407:
            PlayMissionBankSound(ev, pos, entity, RandomTrackIndex(2, 6), 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x47b:
            if (AESoundManager.AreSoundsOfThisEventPlayingForThisEntity((short)ev, this))
                return;
            Func_4f7f30(0x11, 0x4a, 7, (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0, 1.0f);
            this->m_LastMiniGameLoopTriggerTimeMs = gTimeMs;
            return;
        case 0x438:
            PlayMissionBankSound(ev, pos, entity, 1, 2, 1, 0.0f, 3.0f, 1.0f);
            return;
        case 0x437:
            PlayMissionBankSound(ev, pos, entity, 2, 2, 1, 0.0f, 3.0f, 1.0f);
            return;
        case 0x439:
            PlayMissionBankSound(ev, pos, entity, 3, 2, 1, 0.0f, 3.0f, 1.0f);
            PlayMissionBankSound(ev, pos, entity, 0, 2, 0, 0.0f, 3.0f, 1.0f);
            return;
        case 0x43a:
            AESoundManager.CancelSoundsOfThisEventPlayingForThisEntity(0x439, this);
            PlayMissionBankSound(ev, pos, entity, 4, 2, 1, 0.0f, 3.0f, 1.0f);
            return;
        case 0x401:
            PlayMissionBankSound(ev, pos, entity, 1, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x478:
            if (!entity) {
                AudioEngine.ReportWaterSplashAtPosition(*(CVector*)pos, -6.0f);
                return;
            }
            AudioEngine.ReportWaterSplash((CPed*)entity, -6.0f, 0);
            return;
        case 0x491:
            PlayMissionBankSound(ev, pos, entity, 1, 3, 0, 0.0f, 2.0f, 1.0f);
            return;
        case 0x449:
            AEAmbienceTrackManager.PlaySpecialMissionAmbienceTrack(0x91);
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
        case 0x422:
        case 0x472:
        case 0x47d:
            AudioEngine.ReportFrontendAudioEvent(0x2b, 0.0f, 1.0f);
            return;
        case 0x471:
            AudioEngine.ReportFrontendAudioEvent(0x2b, 0.0f, 1.12f);
            return;
        case 0x473:
            AudioEngine.ReportFrontendAudioEvent(0x2b, 0.0f, 1.26f);
            return;
        case 0x41c:
        case 0x41e:
            AudioEngine.ReportFrontendAudioEvent(0x28, 0.0f, 1.0f);
            return;
        case 0x41d:
        case 0x41f:
            AudioEngine.ReportFrontendAudioEvent(0xe, 0.0f, 1.0f);
            return;
        case 0x46d:
            AudioEngine.ReportFrontendAudioEvent(0x2e, 0.0f, 1.0f);
            return;
        case 0x46e:
            AudioEngine.ReportFrontendAudioEvent(0x10, 0.0f, 1.0f);
            return;
        case 0x420:
            AudioEngine.ReportFrontendAudioEvent(0x2c, 0.0f, 1.0f);
            return;
        case 0x421:
            AudioEngine.ReportFrontendAudioEvent(0x2d, 0.0f, 1.0f);
            return;
        case 0x47e:
            AudioEngine.ReportFrontendAudioEvent(7, 0.0f, 1.0f);
            return;
        case 0x4a6:
            Func_4f7f30(5, 0x8f, RandomTrackIndex(0x4e, 0x50), (unsigned short)ev, pos, entity, 0.0f, 1.0f, 0, 1.0f);
            return;
        default:
            return;
    }
}

// 0x4fa4e0
void CAEScriptAudioEntity::ReportMissionAudioEventAtPosition(int ev, float* pos) { ProcessMissionAudioEvent(ev, pos, 0, 0.0f, 1.0f); }

// as 0x4fa4e0 for an entity a1, at position (-1000, -1000, -1000)
// 0x4fa510
void CAEScriptAudioEntity::ReportMissionAudioEvent(int ev, CEntity* entity, float a2, float a3) {
    float pos[3];
    pos[2] = pos[1] = pos[0] = -1000.0f;
    ProcessMissionAudioEvent(ev, pos, entity, a2, a3);
}

// 0x4f7980
int CAEScriptAudioEntity::GetMissionAudioEvent(unsigned char slot) { return m_aMissionAudioSlots[slot].m_Event; }
// 0x4f7a20
void CAEScriptAudioEntity::SetMissionAudioPosition(unsigned char index, void* position) {
    m_aMissionAudioSlots[index].m_Position = *(CVector*)position;
    m_aMissionAudioSlots[index].m_Entity = 0;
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
        if (m_aMissionAudioSlots[i].m_Bank >= 0) {
            if (m_aMissionAudioSlots[i].m_SoundId >= 0) {
                unsigned short sid = i;
                sid += 26;
                r = AEAudioHardware.GetSoundLoadingStatus((unsigned short)m_aMissionAudioSlots[i].m_Bank, (unsigned short)m_aMissionAudioSlots[i].m_SoundId, sid);
            } else {
                unsigned short sid = i;
                sid += 26;
                r = AEAudioHardware.GetSoundBankLoadingStatus((unsigned short)m_aMissionAudioSlots[i].m_Bank, sid);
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
        bool f = AESoundManager.AreSoundsPlayingInBankSlot((short)(i + 26)) == 0;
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
    AESoundManager.CancelSoundsInBankSlot((short)(i + 26), true);
    CVector v;
    v.x = -1000.0f;
    v.y = -1000.0f;
    v.z = -1000.0f;
    m_aMissionAudioSlots[i].m_Sound = 0;
    m_aMissionAudioSlots[i].m_Entity = 0;
    m_aMissionAudioSlots[i].m_Position = v;
}

// 0x4f7a60
void CAEScriptAudioEntity::AttachMissionAudioToPhysical(unsigned char slot, CPhysical* entity) {
    CVector v;
    v.x = -1000.0f;
    v.y = -1000.0f;
    v.z = -1000.0f;
    m_aMissionAudioSlots[slot].m_Entity = (CEntity*)entity;
    m_aMissionAudioSlots[slot].m_Position = v;
}

// resets the 4 sounds (bank slots 0x1a..0x1d) and the entity
// 0x4f7ab0
void CAEScriptAudioEntity::Reset() {
    for (int i = 0; i < 4; i++)
        ClearMissionAudio(i); // the original inlines ClearMissionAudio here
    this->m_Crane = (void*)(intptr_t)0;
    this->m_fMissionSoundEnvelopePhase = 2.0f;
    this->m_bMiniGameOneShotTriggered = 0;
    this->m_bInACrane = 0;
}

// 0x4f7b50
void CAEScriptAudioEntity::PreloadMissionAudio(int slot, int id) {
    unsigned char i = (unsigned char)slot;
    if (i >= 4 || !IsMissionAudioSampleFinished(slot))
        return;
    CAEMissionAudioSlot* t = &m_aMissionAudioSlots[i];
    if (!GetBankAndSoundFromScriptSlotAudioEvent(&id, &t->m_Bank, &t->m_SoundId, i))
        return;
    if (t->m_SoundId >= 0)
        AEAudioHardware.LoadSound((unsigned short)t->m_Bank, (unsigned short)t->m_SoundId, (unsigned short)(i + 26));
    else
        AEAudioHardware.LoadSoundBank((unsigned short)t->m_Bank, (unsigned short)(i + 26));
    CVector v;
    v.x = -1000.0f;
    v.y = -1000.0f;
    v.z = -1000.0f;
    m_aMissionAudioSlots[i].m_Event = id;
    m_aMissionAudioSlots[i].m_Entity = 0;
    m_aMissionAudioSlots[i].m_Position = v;
}

// slots 0 / 1 sound in the world (at the entity, else at the position, else front end), 2 / 3 front end
// 0x4f7c30
void CAEScriptAudioEntity::PlayLoadedMissionAudio(int slot) {
    bool frontEnd = false, world = false;
    CAESound snd;
    unsigned char i = (unsigned char)slot;
    if (i < 4 && m_aMissionAudioSlots[i].m_Bank >= 0 && m_aMissionAudioSlots[i].m_SoundId >= 0 &&
        GetMissionAudioLoadingStatus(slot) == 1) {
        int id = m_aMissionAudioSlots[i].m_Event;
        float vol;
        if (id == 0xffff)
            vol = -100.0f;
        else {
            vol = (float)gFrontendVolumes[m_aMissionAudioSlots[i].m_Event];
            if (i < 2) {
                world = true;
                if (vol == -128.0f)
                    vol = 6.0f;
            }
        }
        CVector position;
        CEntity* e = m_aMissionAudioSlots[i].m_Entity;
        if (e) {
            CMatrix* m = e->m_matrix;
            position = m ? m->pos : *(CVector*)&e->m_placement;
        } else {
            CVector check;
            check.x = -1000.0f;
            check.y = -1000.0f;
            check.z = -1000.0f;
            if (!(char)Func_46fd30(&m_aMissionAudioSlots[i].m_Position, &check)) {
                check.x = 0.0f;
                check.y = 0.0f;
                check.z = 0.0f;
                if (!(char)Func_46fd30(&m_aMissionAudioSlots[i].m_Position, &check)) {
                    position = m_aMissionAudioSlots[i].m_Position;
                    goto play;
                }
            }
            frontEnd = true;
            check.x = 0.0f;
            check.y = 1.0f;
            check.z = 0.0f;
            position = check;
        }
play:
        snd.Initialise((short)(i + 26), (short)m_aMissionAudioSlots[i].m_SoundId, this, position, vol, 2.0f, 1.0f, 1.0f, false, 0, 0.0f, 0);
        snd.m_Flags = 0xe;
        snd.SetFlags(1, frontEnd);
        snd.SetFlags(0x100, world);
        snd.SetFlags(0x200, world);
        snd.SetFlags(0x800, world);
        m_aMissionAudioSlots[i].m_Sound = AESoundManager.RequestNewSound(&snd);
    }
}

// Keep the boolean helper boundary: its inline exits preserve the original shared null-return layout.
static bool PositionComponentsEqual(const CVector& p, double value) {
    return p.x == value && p.y == value && p.z == value;
}
// the slot's position: its entity's, else its own unless unset (-1000) or zero
// 0x4f7e70
void* CAEScriptAudioEntity::GetMissionAudioPosition(unsigned char slot) {
    CEntity* e = m_aMissionAudioSlots[slot].m_Entity;
    if (e) {
        CMatrix* m = e->m_matrix;
        return m ? &m->pos : e->m_placement.GetPos();
    }
    CVector* p = &m_aMissionAudioSlots[slot].m_Position;
    if (!PositionComponentsEqual(*p,-1000.0)) { if (!PositionComponentsEqual(*p,0.0)) return p; }
    return 0;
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
    CVector position;
    if (entity) {
        CEntity* e = entity;
        CMatrix* m = e->m_matrix;
        CVector* p = m ? &m->pos : (CVector*)&e->m_placement;
        position = *p;
    } else {
        CVector temp;
        if (!(pos[0] == -1000.0 && pos[1] == -1000.0 && pos[2] == -1000.0)) {
            temp.x = 0.0f;
            temp.y = 0.0f;
            temp.z = 0.0f;
            if (!(char)Func_46fd30((CVector*)pos, &temp)) {
                position = *(CVector*)pos;
                goto play; // Keep one listener path to match the original cold-tail layout.
            }
        }
        temp.x = 0.0f;
        temp.y = 1.0f;
        temp.z = 0.0f;
        position = temp;
        frontEnd = true;
    }
play:
    CAESound* s = &this->m_Sound;
    s->Initialise((short)bank, (short)a2, this, position, vol, a9, a7, 1.0f, false, 0, 0.0f, 0);
    this->m_Sound.m_PlayTime = (short)a8;
    this->m_Sound.m_Flags = 0x26;
    s->SetFlags(1, frontEnd);
    if (entity) {
        s->SetFlags(0x80, 1);
        s->RegisterWithPhysicalEntity(entity);
    }
    this->m_Sound.m_Event = event;
    AESoundManager.RequestNewSound(s);
}

// plays sound a3 of bank slot 0x1a + a4 (slots 2 / 3 only) as this entity's sound at +8: at the
// entity a2, else at pos (the listener when pos is unset / zero / (-1,0,0) / (1,0,0)); a5: not if
// this event is already playing
// 0x4f80c0
void CAEScriptAudioEntity::PlayMissionBankSound(int ev, float* pos, CEntity* a2, int a3, int a4, int a5, float a6, float a7, float a8) {
    bool frontEnd = false;
    unsigned char slot = (unsigned char)a4;
    if ((unsigned char)(slot - 2) > 1)
        return;
    if ((char)a5 && AESoundManager.AreSoundsOfThisEventPlayingForThisEntity((short)ev, (CAEAudioEntity*)this))
        return;
    unsigned short bankSlot = (unsigned short)(slot + 26);
    if (!AEAudioHardware.IsSoundBankLoaded((unsigned short)m_aMissionAudioSlots[slot].m_Bank, bankSlot))
        return;
    int id = (unsigned short)ev;
    float vol = (float)gFrontendVolumes[id] + a6;
    float x, y, z;
    CEntity* e = a2;
    if (e) {
        CMatrix* m = e->m_matrix;
        CVector* p = m ? &m->pos : (CVector*)&e->m_placement;
        x = p->x;
        y = p->y;
        z = p->z;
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
        s->RegisterWithPhysicalEntity(a2);
    }
    this->m_Sound.m_Event = id;
    AESoundManager.RequestNewSound(s);
}

// 0x4f82c0
void CAEScriptAudioEntity::Service() {
    float pos[3] = {-1000.0f, -1000.0f, -1000.0f};
    if (this->m_Crane && AESoundManager.AreSoundsOfThisEventPlayingForThisEntity(0x3fb, this) == 0)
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
        if (s == t->m_Sound) {
            if (playPos == -1) {
                m_aMissionAudioSlots[i].m_Sound = 0;
                return;
            }
            CEntity* e = t->m_Entity;
            if (e) {
                CMatrix* m = e->m_matrix;
                CVector* p = m ? &m->pos : (CVector*)&e->m_placement;
                s->SetPosition(*p);
            }
            continue;
        }
        unsigned now = gTimeMs;
        unsigned& start = this->m_LastMiniGameLoopTriggerTimeMs;
        int ev = s->m_Event;
        float volume;
#ifdef GTA_PORT
        // Port: the volume and speed ramps below stepped per frame, 5.5x faster at 165 fps (docs/fps S19). Each step
        // is scaled to a 30 fps frame (k is exactly 1 at 30 fps or slower).
        const double k = PortK();
#endif
        switch (ev) {
            case 0x68:
                if (now > start + 300) {
                    s->StopSoundAndForget();
                    start = 0;
                    Func_4f7f30(0x28, 0x2c, 2, 0x3fd, &s->m_CurrPos.x, s->m_PhysicalEntity, -12.0f, 1.0f, 0,
                                2.5f);
                } else {
                    s->m_Volume = this->m_fCraneVolume;
                    s->m_Speed = this->m_CraneFrequencyScaling;
                }
                break;
            case 0x43e:
                if (now > start + 4500) {
                    volume = s->m_Volume;
                    if (volume > -40.0f)
#ifdef GTA_PORT
                        s->m_Volume = (float)(volume - (double)0.1f * k);
#else
                        s->m_Volume = (float)(volume - (double)0.1f);
#endif
                    else {
                        s->StopSoundAndForget();
                        start = 0;
                    }
                    float speed = s->m_Speed;
                    if (speed > 0.0f) {
#ifdef GTA_PORT
                        double n = speed - (double)0.001f * k;
#else
                        double n = speed - (double)0.001f;
#endif
                        s->m_Speed = 0.0f > n ? 0.0f : n;
                    }
                }
                if (now > start + 4800 && !m_bMiniGameOneShotTriggered) {
                    PlayMissionBankSound(0x488, pos, 0, RandomTrackIndex(1, 3), 3, 0, 0.0f, 2.0f, 1.0f);
                    m_bMiniGameOneShotTriggered = 1;
                }
                break;
            case 0x459: {
                float target = (float)gFrontendVolumes[0x459];
                if (this->m_fMissionSoundEnvelopePhase == 1.0f) {
                    volume = s->m_Volume;
                    if (volume < target) {
#ifdef GTA_PORT
                        double n = volume + (double)0.1f * k;
#else
                        double n = volume + (double)0.1f;
#endif
                        s->m_Volume = target > n ? n : target;
                    }
                } else if (this->m_fMissionSoundEnvelopePhase == 2.0f) {
                    target = (float)(target - 18.0);
                    volume = s->m_Volume;
                    if (volume > target) {
#ifdef GTA_PORT
                        double n = volume - (double)0.1f * k;
#else
                        double n = volume - (double)0.1f;
#endif
                        s->m_Volume = target < n ? n : target;
                    } else
                        s->StopSoundAndForget();
                }
                break;
            }
            case 0x45e: {
                float target = (float)gFrontendVolumes[0x45e];
                if (this->m_fMissionSoundEnvelopePhase == 1.0f) {
                    volume = s->m_Volume;
                    if (volume < target) {
#ifdef GTA_PORT
                        double n = volume + (double)0.1f * k;
#else
                        double n = volume + (double)0.1f;
#endif
                        s->m_Volume = target > n ? n : target;
                    }
                } else if (this->m_fMissionSoundEnvelopePhase == 2.0f) {
                    target = (float)(target - 18.0);
                    volume = s->m_Volume;
                    if (volume > target) {
#ifdef GTA_PORT
                        double n = volume - (double)0.1f * k;
#else
                        double n = volume - (double)0.1f;
#endif
                        s->m_Volume = target < n ? n : target;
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
