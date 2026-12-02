// Provisional source split by class ownership; original object boundaries are not established.
#include "Entity.h"
#include "AEAudioUtility.h"
#include "AEAudioHardware.h"
#include "AEAudioEntity.h"
#include "AEAudioChannel.h"
#include "AESound.h"
#include "AESoundManager.h"
#include "Matrix.h"
#include <stddef.h>

void GetSoundPositionRelativeToCamera(CVector* out, CVector* pos); // 0x4e2400
// Matching: cancellation loops walk entity slots, preserving the original cursor layout.
static inline CAESound& SoundFromEntitySlot(const void* slot) {
    return *(CAESound*)((const char*)slot - offsetof(CAESound, m_PhysicalEntity));
}

extern char gUserPause; // 0xc0fd3a (game paused / menu)
extern char gCodePause; // 0xc0fd39
extern unsigned gAudioTimeMs;          // 0xc0fd74
extern unsigned gTime2; // 0xc0fd78
extern char gCams[];                // 0xbfc5c8 (0x238 per camera: +0 mode word)
extern unsigned char gActiveCam;    // 0xbfc4a1
extern float gSlowMotionFrequencyScale;                  // 0x93bd68 (0.5: the slow-motion speed factor)
bool IsSlowMotionActive();                 // 0x57a8e0
float GetDopplerRelativeFrequency(float d0, float d1, unsigned t0, unsigned t1, float scale); // 0x4e2110
static inline bool IsSoundManagerPaused(CAESoundManager* m) { return gUserPause || gCodePause || m->m_bManuallyPaused; }
static inline void FollowSoundEntity(CAESound* s) {
    if ((unsigned char&)s->m_Flags & 0x80) {
        CEntity* e = s->m_PhysicalEntity;
        if (!e)
            s->m_HasRequestedStopped = 1;
        else {
            CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
            s->SetPosition(*p);
        }
    }
}
static inline void UpdateSoundOwnerParameters(CAESound* s, int pos) {
    if (((unsigned char&)s->m_Flags & 4) && (CAEAudioEntity*&)s->m_AudioEntity) {
        ((CAEAudioEntity*&)s->m_AudioEntity)->UpdateParameters((int)s, pos);
        if (s->m_SpeedVariance == 0.0f)
            s->m_ListenerSpeed = s->m_Speed;
    }
}
static inline float GetSoundChannelFrequency(CAESound* s) {
    float f = s->m_ListenerSpeed;
    if (!((unsigned char&)s->m_Flags & 1))
        f = GetDopplerRelativeFrequency(s->m_PrevCamDist, s->m_CurrCamDist, (unsigned&)s->m_PrevTimeUpdateMs, (unsigned&)s->m_CurrTimeUpdateMs,
                             s->m_Doppler) * f;
    float slow = (!((unsigned char&)s->m_Flags & 0x10) && IsSlowMotionActive()
                  && *(short*)(gCams + gActiveCam * 0x238) != 0x2e)
                     ? gSlowMotionFrequencyScale
                     : 1.0f;
    return slow * f;
}
static inline void GetSoundChannelPosition(CAESound* s, CVector* v) {
    if (!((unsigned char&)s->m_Flags & 1))
        GetSoundPositionRelativeToCamera(v, &s->m_CurrPos);
    else
        *v = s->m_CurrPos;
}

// 0x4fae50
CAESoundChannelSlot::~CAESoundChannelSlot() {}

// 0x4fb2e0 target: ??_ECAESoundChannelSlot@@QAEPAXI@Z


// 0x4fb340
void CAESoundManager::Reset() {
    CAESound* s = m_aSounds;
    for (int n = 300; n; n--, s++) {
        void** e = (void**)&s->m_PhysicalEntity;
        if (s->m_IsInUse) {
            void* ent = *e;
            s->m_HasRequestedStopped = 1;
            if (ent) {
                ((CEntity*)ent)->CleanUpOldReference(e);
                *e = 0;
            }
        }
    }
}

// 0x4fb380
void CAESoundManager::PauseManually(char a0) { m_bManuallyPaused = a0; }

// 0x4fb390
short CAESoundManager::AreSoundsPlayingInBankSlot(short slot) {
    bool found = false;
    for (short i = 0; i < 300; i++) {
        CAESound* s = &m_aSounds[i];
        if (s->m_IsInUse && s->m_BankSlotId == slot) {
            if (s->m_IsPhysicallyPlaying)
                return 2;
            found = true;
        }
    }
    if (found)
        return 1;
    return 0;
}

// 0x4fb3f0
short CAESoundManager::AreSoundsOfThisEventPlayingForThisEntity(short event, void* owner) {
    char found = 0;
    for (short i = 0; i < 300; i++) {
        CAESound* s = &m_aSounds[i];
        if (s->m_IsInUse && s->m_Event == event && s->m_AudioEntity == owner) {
            if (s->m_IsPhysicallyPlaying)
                return 2;
            found = 1;
        }
    }
    if (found)
        return 1;
    else
        return 0;
}

// 0x4fb460
int CAESoundManager::AreSoundsOfThisEventPlayingForThisEntityAndPhysical(short event, void* owner, void* entity) {
    char found = 0;
    for (short i = 0; i < 300; i++) {
        if (m_aSounds[i].m_IsInUse && m_aSounds[i].m_Event == event && m_aSounds[i].m_AudioEntity == owner &&
            (void*)m_aSounds[i].m_PhysicalEntity == entity) {
            if (m_aSounds[i].m_IsPhysicallyPlaying)
                return 2;
            found = 1;
        }
    }
    if (found)
        return 1;
    return 0;
}

// 0x4fb4d0
short CAESoundManager::GetVirtualChannelForPhysicalChannel(short channel) {
    int i = (short)(channel - m_nAudioHardwareHandle);
    if (i < 0 || i >= m_nNumAllocatedPhysicalChannels)
        return -1;
    return m_pPhysicallyPlayingSoundList[i];
}

// 0x4fb9b0
void CAESoundManager::Terminate() {
    CAESoundChannelSlot*& slots = (CAESoundChannelSlot*&)m_pPhysicallyPlayingSoundList;
    short*& offsets = m_pChannelPositions;
    short*& order = m_pPrioritisedSoundList;
    delete[] slots;
    operator delete(offsets);
    operator delete(order);
    slots = 0;
    offsets = 0;
    order = 0;
}

// 0x4fba20
CAESound* CAESoundManager::RequestNewSound(CAESound* sound) {
    short k = 0;
    do {
        if (m_aSounds[k].m_IsInUse == 0)
            break;
        k++;
    } while (k < 300);
    if (k >= 300)
        return 0;
    CAESound* slot = &m_aSounds[k];
    *slot = *sound;
    void** e = (void**)&sound->m_PhysicalEntity;
    if (*e) {
        ((CEntity*)*e)->CleanUpOldReference(e);
        *e = 0;
    }
    slot->NewVPSLEntry();
    AEAudioHardware.RequestVirtualChannelSoundInfo((unsigned short)k, slot->m_SoundId, *(short*)slot);
    if (k > 299)
        return 0;
    return slot;
}

// 0x4fbac0
void CAESoundManager::CancelSoundsOfThisEventPlayingForThisEntity(short event, void* owner) {
    char* s = (char*)&m_aSounds[0].m_PhysicalEntity;
    for (int n = 300; n; n--, s += sizeof(CAESound)) {
        if (SoundFromEntitySlot(s).m_IsInUse && SoundFromEntitySlot(s).m_Event == event && SoundFromEntitySlot(s).m_AudioEntity == owner) {
            (unsigned short&)SoundFromEntitySlot(s).m_Flags &= 0xfffb;
            SoundFromEntitySlot(s).m_HasRequestedStopped = 1;
            SoundFromEntitySlot(s).m_AudioEntity = 0;
            void** e = (void**)s;
            if (*e) {
                ((CEntity*)*e)->CleanUpOldReference(e);
                *e = 0;
            }
        }
    }
}

// 0x4fbb20
void CAESoundManager::CancelSoundsOfThisEventPlayingForThisEntityAndPhysical(short event, void* owner, void* entity) {
    // the walk points at each sound's field_8 (the entity slot): field_4 = p[-1], field_c = p[1]
    void** p = (void**)&m_aSounds[0].m_PhysicalEntity;
    int n = 300;
    do {
        if (*(short*)((char*)p + (offsetof(CAESound, m_IsInUse) - offsetof(CAESound, m_PhysicalEntity))) && ((int*)p)[1] == event && p[-1] == owner && entity == *p) {
            *(unsigned short*)((char*)p + (offsetof(CAESound, m_Flags) - offsetof(CAESound, m_PhysicalEntity))) &= 0xfffb;
            *(short*)((char*)p + (offsetof(CAESound, m_HasRequestedStopped) - offsetof(CAESound, m_PhysicalEntity))) = 1;
            p[-1] = 0;
            if (*p) {
                ((CEntity*)*p)->CleanUpOldReference(p);
                *p = 0;
            }
        }
        p = (void**)((char*)p + sizeof(CAESound));
    } while (--n);
}

// 0x4fbb90
void CAESoundManager::CancelSoundsInBankSlot(short slot, bool stopNow) {
    char* p = (char*)&m_aSounds[0].m_PhysicalEntity; // Matching: cursor walks the entity-reference slots.
    for (int n = 300; n; n--, p += sizeof(CAESound)) {
        if (*(short*)(p + (offsetof(CAESound, m_IsInUse) - offsetof(CAESound, m_PhysicalEntity))) && *(short*)(p - 8) == slot) {
            if (stopNow) {
                *(short*)(p + (offsetof(CAESound, m_HasRequestedStopped) - offsetof(CAESound, m_PhysicalEntity))) = 1;
                *(unsigned short*)(p + (offsetof(CAESound, m_Flags) - offsetof(CAESound, m_PhysicalEntity))) &= 0xfffb;
                *(void**)(p - 4) = 0;
            } else
                *(short*)(p + (offsetof(CAESound, m_HasRequestedStopped) - offsetof(CAESound, m_PhysicalEntity))) = 1;
            void** e = (void**)p;
            if (*e) {
                ((CEntity*)*e)->CleanUpOldReference(e);
                *e = 0;
            }
        }
    }
}

// 0x4fbc00
void CAESoundManager::CancelSoundsOwnedByAudioEntity(void* owner, bool stopNow) {
    char* p = (char*)&m_aSounds[0].m_PhysicalEntity; // Matching: cursor walks the entity-reference slots.
    for (int n = 300; n; n--, p += sizeof(CAESound)) {
        if (*(short*)(p + (offsetof(CAESound, m_IsInUse) - offsetof(CAESound, m_PhysicalEntity))) && *(void**)(p - 4) == owner) {
            if (stopNow) {
                *(short*)(p + (offsetof(CAESound, m_HasRequestedStopped) - offsetof(CAESound, m_PhysicalEntity))) = 1;
                *(unsigned short*)(p + (offsetof(CAESound, m_Flags) - offsetof(CAESound, m_PhysicalEntity))) &= 0xfffb;
                *(void**)(p - 4) = 0;
            } else
                *(short*)(p + (offsetof(CAESound, m_HasRequestedStopped) - offsetof(CAESound, m_PhysicalEntity))) = 1;
            void** e = (void**)p;
            if (*e) {
                ((CEntity*)*e)->CleanUpOldReference(e);
                *e = 0;
            }
        }
    }
}

// 0x4fbf30
void CAESoundManager::Service() {
    CVector v;
    v.x = 1.0f; v.y = 0.0f; v.z = 0.0f;
    unsigned short& numCh = m_nNumAllocatedPhysicalChannels;
    short bank = m_nAudioHardwareHandle;
    short* chanSound = m_pPhysicallyPlayingSoundList;
    short* playTimes = m_pChannelPositions;
    short* order = m_pPrioritisedSoundList;
    short* lengths = m_aVirtualChannelSoundLengths;
    short* loops = m_aVirtualChannelLoopStartTimes;
    int i;
    for (short c = 0; c < (int)numCh; c++)
        (m_pPrioritisedSoundList)[c] = -1;
    unsigned t;
    unsigned short delta;
    if (!IsSoundManagerPaused(this)) {
        t = gAudioTimeMs;
        if (!m_bWasGamePausedLastFrame)
            delta = (unsigned short)((short)t - (short&)m_nTimeLastCalled);
        else
            delta = (unsigned short)((short)t - (short&)m_nTimeLastCalledUnpaused);
        m_bWasGamePausedLastFrame = 0;
    } else {
        t = gTime2;
        if (!m_bWasGamePausedLastFrame) {
            m_nTimeLastCalledUnpaused = m_nTimeLastCalled;
            delta = 0;
        } else
            delta = (unsigned short)((short)t - (short&)m_nTimeLastCalled);
        m_bWasGamePausedLastFrame = 1;
    }
    m_nTimeLastCalled = t;
    AEAudioHardware.GetChannelPlayTimes((unsigned short&)m_nAudioHardwareHandle, m_pChannelPositions);
    AEAudioHardware.GetVirtualChannelSoundLengths(lengths);
    AEAudioHardware.GetVirtualChannelSoundLoopStartTimes(loops);
    for (i = 0; i < 300; i++) {
        CAESound* s = (&m_aSounds[i]);
        if (s->m_IsInUse && s->m_IsAudioHardwareAware && ((unsigned char&)s->m_Flags & 0x20)) {
            (unsigned short&)s->m_Flags &= 0xffdf;
            if (!s->m_IsPhysicallyPlaying)
                s->m_PlayTime = (short)(int)(lengths[i] * s->m_PlayTime / 100.0);
        }
    }
    for (short c = 0; c < (int)numCh; c++) {
        short k = (m_pPhysicallyPlayingSoundList)[c];
        if (k != -1) {
            m_aSounds[k].m_PlayTime = (m_pChannelPositions)[c];
            if (m_aSounds[(m_pPhysicallyPlayingSoundList)[c]].m_HasRequestedStopped)
                AEAudioHardware.StopSound((unsigned short&)m_nAudioHardwareHandle, c);
        }
    }
    for (i = 0; i < 300; i++) {
        CAESound* s = (&m_aSounds[i]);
        if (!s->m_IsInUse || !s->m_IsAudioHardwareAware || s->m_FrameDelay)
            continue;
        float k = (!IsSoundManagerPaused(this) || ((unsigned char&)s->m_Flags & 0x10)) ? (float)(short)delta : 0.0f;
        short len = lengths[i];
        int loop = (unsigned short)loops[i];
        s->m_Length = len;
        if (s->m_IsPhysicallyPlaying)
            continue;
        if (s->m_HasRequestedStopped) {
            s->m_PlayTime = -1;
            continue;
        }
        short pos = (short)(int)(s->m_ListenerSpeed * k + s->m_PlayTime);
        s->m_PlayTime = pos;
        if (pos < len)
            continue;
        if ((short)loop == -1)
            s->m_PlayTime = -1;
        else
            s->m_PlayTime = (short)(pos % len + loop);
    }
    for (short c = 0; c < (int)numCh; c++)
        if ((m_pChannelPositions)[c] == -1)
            (m_pPhysicallyPlayingSoundList)[c] = -1;
    for (i = 0; i < 300; i++) {
        CAESound* s = (&m_aSounds[i]);
        if (!s->m_IsInUse || s->m_FrameDelay || s->m_PlayTime != -1)
            continue;
        FollowSoundEntity(s);
        UpdateSoundOwnerParameters(s, -1);
        s->m_IsInUse = 0;
        void** e = (void**)&s->m_PhysicalEntity;
        if (*e) {
            ((CEntity*)*e)->CleanUpOldReference(e);
            *e = 0;
        }
        (int&)s->m_PlayTime = 0;
    }
    for (i = 0; i < 300; i++) {
        CAESound* s = (&m_aSounds[i]);
        if (!s->m_IsInUse)
            continue;
        unsigned short pos = (unsigned short&)s->m_PlayTime;
        FollowSoundEntity(s);
        UpdateSoundOwnerParameters(s, pos);
    }
    for (i = 0; i < 300; i++)
        if (m_aSounds[i].m_IsInUse)
            ((CAESound*)(&m_aSounds[i]))->CalculateVolume();
    // the sounds keeping their channels first
    int locked = 0;
    for (short c = 0; c < (int)numCh; c++) {
        short k = (m_pPhysicallyPlayingSoundList)[c];
        if (k != -1 && ((unsigned char&)m_aSounds[k].m_Flags & 2))
            (m_pPrioritisedSoundList)[(short)locked++] = k;
    }
    // then by volume (and priority), into the free places of the order
    for (i = 0; i < 300; i++) {
        CAESound* s = (&m_aSounds[i]);
        if (!s->m_IsInUse || (s->m_IsPhysicallyPlaying && ((unsigned char&)s->m_Flags & 2)) || s->m_FrameDelay)
            continue;
        float vol = s->m_ListenerVolume;
        unsigned prio = ((unsigned char&)s->m_Flags >> 3) & 1;
        int last = numCh - 1;
        short j = (short)last;
        while (j >= (short)locked && (m_pPrioritisedSoundList)[j] == -1)
            j--;
        while (j >= (short)locked) {
            CAESound* o = (&m_aSounds[(m_pPrioritisedSoundList)[j]]);
            if (o->m_ListenerVolume > vol && prio <= (((unsigned char&)o->m_Flags >> 3) & 1u))
                break;
            j--;
        }
        if ((int)j != (int)numCh - 1) {
            for (short n = (short)last; (int)n > j + 1; n--)
                (m_pPrioritisedSoundList)[n] = (m_pPrioritisedSoundList)[n - 1];
            (m_pPrioritisedSoundList)[j + 1] = (short)i;
        }
    }
    // channels whose sound is no longer in the order stop
    for (short c = 0; c < (int)numCh; c++) {
        short k = (m_pPhysicallyPlayingSoundList)[c];
        if (k == -1)
            continue;
        short n = 0;
        while ((int)n < (int)numCh && k != (m_pPrioritisedSoundList)[n])
            n++;
        if ((int)n != (int)numCh)
            (m_pPrioritisedSoundList)[n] = -1;
        else {
            m_aSounds[k].m_IsPhysicallyPlaying = 0;
            (m_pPhysicallyPlayingSoundList)[c] = -1;
            AEAudioHardware.StopSound((unsigned short&)m_nAudioHardwareHandle, c);
        }
    }
    // the rest start on free channels
    short ch = 0;
    for (short n = 0; n < (int)numCh; n++) {
        short k = (m_pPrioritisedSoundList)[n];
        if (k == -1 || ch >= (int)numCh)
            continue;
        while ((m_pPhysicallyPlayingSoundList)[ch] != -1)
            if (++ch >= (int)numCh)
                goto next;
        {
            (m_pPhysicallyPlayingSoundList)[ch] = k;
            CAESound* s = (&m_aSounds[(m_pPrioritisedSoundList)[n]]);
            s->m_IsPhysicallyPlaying = 1;
            float spd = GetSoundChannelFrequency(s);
            unsigned short f = (unsigned short&)s->m_Flags;
            unsigned hw = (f & 1) != 0;
            hw |= ((f >> 5) & 1) << 3;
            hw |= ((f >> 8) & 1) << 2;
            hw |= ((f >> 9) & 1) << 1;
            hw |= ((f >> 6) & 1) << 4;
            hw |= ((f >> 10) & 1) << 6;
            hw |= ((f >> 11) & 1) << 7;
            hw |= ((f >> 12) & 1) << 8;
            hw |= ((f & 1) && (f & 0x10) ? 1u : 0u) << 9;
            AEAudioHardware.PlaySound((unsigned short&)m_nAudioHardwareHandle, ch, (unsigned short&)s->m_SoundId, (unsigned short&)s->m_BankSlotId,
                                        s->m_PlayTime, hw, s->m_Speed);
            AEAudioHardware.SetChannelVolume((unsigned short&)m_nAudioHardwareHandle, ch, s->m_ListenerVolume, 0);
            GetSoundChannelPosition(s, &v);
            AEAudioHardware.SetChannelPosition((unsigned short&)m_nAudioHardwareHandle, ch, &v, 0);
            AEAudioHardware.SetChannelFrequencyScalingFactor((unsigned short&)m_nAudioHardwareHandle, ch, spd);
            ch++;
        }
    next:;
    }
    // the playing channels follow their sounds
    for (short c = 0; c < (int)numCh; c++) {
        short k = (m_pPhysicallyPlayingSoundList)[c];
        if (k == -1)
            continue;
        CAESound* s = (&m_aSounds[k]);
        if (!s->m_IsInUse)
            continue;
        if (!IsSoundManagerPaused(this) || ((unsigned char&)s->m_Flags & 0x10)) {
            AEAudioHardware.SetChannelVolume((unsigned short&)m_nAudioHardwareHandle, c, s->m_ListenerVolume, 0);
            AEAudioHardware.SetChannelFrequencyScalingFactor((unsigned short&)m_nAudioHardwareHandle, c, GetSoundChannelFrequency(s));
        } else {
            AEAudioHardware.SetChannelVolume((unsigned short&)m_nAudioHardwareHandle, c, -100.0f, 0);
            AEAudioHardware.SetChannelFrequencyScalingFactor((unsigned short&)m_nAudioHardwareHandle, c, 0.0f);
        }
        CVector v;
        GetSoundChannelPosition(s, &v);
        AEAudioHardware.SetChannelPosition((unsigned short&)m_nAudioHardwareHandle, c, &v, 0);
    }
    AEAudioHardware.Service();
    for (i = 0; i < 300; i++) {
        CAESound* s = (&m_aSounds[i]);
        if (!s->m_IsInUse)
            continue;
        s->m_IsAudioHardwareAware = 1;
        signed char w = s->m_FrameDelay;
        if (w > 0 && (!IsSoundManagerPaused(this) || ((unsigned char&)s->m_Flags & 0x10)))
            s->m_FrameDelay = w - 1;
    }
}
