// Provisional source split by class ownership; original object boundaries are not established.
#include "Entity.h"
#include "AEAudioUtility.h"
#include "AEAudioHardware.h"
#include "AEAudioEntity.h"
#include "AEAudioChannel.h"
#include "AESound.h"
#include "AESoundManager.h"
#include "Matrix.h"
#include <math.h>

void GetPositionRelativeToCamera(CVector* out, int* pos); // 0x4e2400
void GetSoundPositionRelativeToCamera(CVector* out, CVector* pos); // 0x4e2400
float RandomFloatInRange(float lo, float hi); // 0x4e4280
float GetDopplerRelativeFrequency(float a, float b, int t0, int t1, float scale); // 0x4e2110
float GetDistanceAttenuation(float distance); // 0x4e2220
float GetDirectionalMikeAttenuation(CVector* direction); // 0x4e2280
extern unsigned gAudioTimeMs; // 0xc0fd74

extern int gFrameCounter;   // 0xc0fd40
extern CPlaceable gCamera;  // 0xbfc448 (its position)
__forceinline float GetSoundDistanceToCamera(float x, float y, float z) {
    CPlaceable* c = &gCamera;
    CVector* p = c->m_matrix ? &c->m_matrix->pos : (CVector*)&c->m_placement;
    CVector d;
    d.x = x - p->x;
    d.y = y - p->y;
    d.z = z - p->z;
    return sqrt(d.y * d.y + d.x * d.x + d.z * d.z);
}

// 0x4fad00
short CAESound::GetSoundId() { return m_SoundId; }

// 0x4fad10
void* CAESound::GetAudioEntity() { return m_AudioEntity; }

// 0x4fad20
float CAESound::GetRollOffFactor() { return m_RollOffFactor; }

// 0x4fad30
float CAESound::GetCurrentCameraDistance() { return m_CurrCamDist; }

// 0x4fad40
float CAESound::GetPreviousCameraDistance() { return m_PrevCamDist; }

// 0x4fad50
float CAESound::GetDoppler() { return m_Doppler; }

// 0x4fad60
unsigned char CAESound::GetFrameDelay() { return m_FrameDelay; }

// 0x4fad70
void CAESound::SetFrameDelay(char delay) { m_FrameDelay = delay; }

// 0x4fad80
float CAESound::GetRelativeFrequency() { return m_ListenerSpeed; }

// 0x4fad90
short CAESound::GetInUse() { return m_IsInUse; }

// 0x4fada0
void CAESound::SetInUse(short inUse) { m_IsInUse = inUse; }

// 0x4fadb0
short CAESound::GetAudioHardwareAware() { return m_IsAudioHardwareAware; }

// 0x4fadc0
void CAESound::SetAudioHardwareAware(short aware) { m_IsAudioHardwareAware = aware; }

// 0x4fadd0
short CAESound::GetPlayTime() { return m_PlayTime; }

// 0x4fade0
short CAESound::GetPhysicallyPlaying() { return m_IsPhysicallyPlaying; }

// 0x4fadf0
void CAESound::SetPhysicallyPlaying(short playing) { m_IsPhysicallyPlaying = playing; }

// 0x4fae00
float CAESound::GetListenerVolume() { return m_ListenerVolume; }

// 0x4fae10
short CAESound::GetHasRequestedStopped() { return m_HasRequestedStopped; }

// 0x4fae20
void CAESound::SetHasRequestedStopped(short stopped) { m_HasRequestedStopped = stopped; }

// 0x4fae30
float CAESound::GetHeadroom() { return m_Headroom; }

// 0x4fae40
void CAESound::SetSoundLength(short length) { m_Length = length; }

// 0x4fae60
short CAESound::GetBankSlot() { return m_BankSlotId; }

// 0x4fae70
void CAESound::SetBankSlot(short slot) { m_BankSlotId = slot; }

// 0x4fae80 target: ??0CAESound@@QAE@ABU0@@Z
CAESound::CAESound(const CAESound& o) {
    m_BankSlotId = o.m_BankSlotId;
    m_SoundId = o.m_SoundId;
    m_AudioEntity = o.m_AudioEntity;
    m_Event = o.m_Event;
    m_ClientVariable = o.m_ClientVariable;
    m_Volume = o.m_Volume;
    m_RollOffFactor = o.m_RollOffFactor;
    m_Speed = o.m_Speed;
    m_SpeedVariance = o.m_SpeedVariance;
    m_CurrPos = o.m_CurrPos;
    m_PrevPos = o.m_PrevPos;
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
void CAESound::StopSound() {
    m_HasRequestedStopped = 1;
    void** e = (void**)&m_PhysicalEntity;
    if (*e) {
        ((CEntity*)*e)->CleanUpOldReference(e);
        *e = 0;
    }
}

// 0x4fafd0
int CAESound::IsUncancellable() { if (m_Flags & 0x2) return 1; return 0; }

// 0x4fafe0
int CAESound::IsFrontEnd() { if (m_Flags & 0x1) return 1; return 0; }

// 0x4faff0
int CAESound::GetRequestUpdates() { if (m_Flags & 0x4) return 1; return 0; }

// 0x4fb000
int CAESound::IsUnpausable() { if (m_Flags & 0x10) return 1; return 0; }

// 0x4fb010
int CAESound::GetPlayPhysically() { if (m_Flags & 0x8) return 1; return 0; }

// 0x4fb020
int CAESound::GetPlayTimeIsPercentage() { if (m_Flags & 0x20) return 1; return 0; }

// 0x4fb030
int CAESound::IsMusicMastered() { if (m_Flags & 0x40) return 1; return 0; }

// 0x4fb040
int CAESound::IsLifespanTiedToPhysicalEntity() { if (m_Flags & 0x80) return 1; return 0; }

// 0x4fb050
int CAESound::IsUnduckable() { if (m_Flags & 0x100) return 1; return 0; }

// 0x4fb070
int CAESound::IsIncompressible() { if (m_Flags & 0x200) return 1; return 0; }

// 0x4fb090
int CAESound::GetRolledOff() { if (m_Flags & 0x400) return 1; return 0; }

// 0x4fb0b0
int CAESound::GetSmoothDucking() { if (m_Flags & 0x800) return 1; return 0; }

// 0x4fb0d0
int CAESound::IsForcedFront() { if (m_Flags & 0x1000) return 1; return 0; }
// 0x4fb0f0
void CAESound::SetFlags(short flags, short enabled) {
    if (enabled) {
        m_Flags |= flags;
        return;
    }
    m_Flags &= ~flags;
}

// 0x4fb120
void CAESound::UpdatePlayTime(short length, short loopStart, short frameTime) {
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
void CAESound::GetRelativePosition(CVector* out) {
    if (!(m_Flags & 1)) {
        GetPositionRelativeToCamera(out, (int*)&m_CurrPos);
        return;
    }
    *(int*)&out->x = *(int*)&m_CurrPos.x;
    *(int*)&out->y = *(int*)&m_CurrPos.y;
    *(int*)&out->z = *(int*)&m_CurrPos.z;
}

// 0x4fb1d0
void CAESound::UpdateFrequency() {
    if (m_SpeedVariance > 0.0f && m_Speed > m_SpeedVariance)
        m_ListenerSpeed = RandomFloatInRange((float)(m_SpeedVariance * -1.0), m_SpeedVariance) + m_Speed;
    else
        m_ListenerSpeed = m_Speed;
}

// 0x4fb230
void CAESound::UpdateFrequencyIfNoVariance() { if (m_SpeedVariance == 0.0f) m_ListenerSpeed = m_Speed; }

// 0x4fb250
float CAESound::GetRelativePlaybackFrequencyWithDoppler() {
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

// 0x4fb500
CAESound::~CAESound() {
    void** e = (void**)&m_PhysicalEntity;
    if (*e) {
        ((CEntity*)*e)->CleanUpOldReference(e);
        *e = 0;
    }
}

// Matching: integer reference casts retain the original bit copies of float fields.
// 0x4fb520 target: ??4CAESound@@QAEAAU0@ABU0@@Z
CAESound& CAESound::operator=(const CAESound& o) {
    if (&o == this)
        return *this;
    void** e = (void**)&m_PhysicalEntity;
    if (*e) {
        ((CEntity*)*e)->CleanUpOldReference(e);
        *e = 0;
    }
    m_BankSlotId = o.m_BankSlotId;
    m_SoundId = o.m_SoundId;
    (int&)m_AudioEntity = (const int&)o.m_AudioEntity;
    m_Event = o.m_Event;
    m_ClientVariable = o.m_ClientVariable;
    m_Volume = o.m_Volume;
    m_RollOffFactor = o.m_RollOffFactor;
    m_Speed = o.m_Speed;
    m_SpeedVariance = o.m_SpeedVariance;
    (int&)m_CurrPos.x = (const int&)o.m_CurrPos.x;
    (int&)m_CurrPos.y = (const int&)o.m_CurrPos.y;
    (int&)m_CurrPos.z = (const int&)o.m_CurrPos.z;
    (int&)m_PrevPos.x = (const int&)o.m_PrevPos.x;
    (int&)m_PrevPos.y = (const int&)o.m_PrevPos.y;
    (int&)m_PrevPos.z = (const int&)o.m_PrevPos.z;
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
    (int&)m_ListenerVolume = (const int&)o.m_ListenerVolume;
    (int&)m_ListenerSpeed = (const int&)o.m_ListenerSpeed;
    m_HasRequestedStopped = o.m_HasRequestedStopped;
    (int&)m_Headroom = (const int&)o.m_Headroom;
    m_Length = o.m_Length;
    *e = 0;
    if ((void* const&)o.m_PhysicalEntity) {
        *e = (void* const&)o.m_PhysicalEntity;
        ((CEntity*)(void* const&)o.m_PhysicalEntity)->RegisterReference(e);
    }
    return *this;
}

// 0x4fb640
void CAESound::NewVPSLEntry() {
    (unsigned short&)m_IsPhysicallyPlaying = 0;
    (unsigned short&)m_HasRequestedStopped = 0;
    (unsigned short&)m_IsInUse = 1;
    (unsigned short&)m_IsAudioHardwareAware = 0;
    m_Headroom = AEAudioHardware.GetSoundHeadroom((unsigned short&)m_SoundId, (unsigned short&)m_BankSlotId);
    if (0.0f < m_SpeedVariance && m_SpeedVariance < m_Speed) {
        m_ListenerSpeed = RandomFloatInRange((float)(m_SpeedVariance * -1.0), m_SpeedVariance) + m_Speed;
    } else {
        m_ListenerSpeed = m_Speed;
    }
}

// 0x4fb6d0
void CAESound::RegisterWithPhysicalEntity(void* e) {
    void** r = (void**)&m_PhysicalEntity;
    if (*r) {
        ((CEntity*)*r)->CleanUpOldReference(r);
        *r = 0;
    }
    if (e) {
        *r = e;
        ((CEntity*)e)->RegisterReference(r);
    }
}

// 0x4fb700
void CAESound::StopSoundAndForget() {
    m_HasRequestedStopped = 1;
    (unsigned short&)m_Flags &= 0xfffb;
    (int&)m_AudioEntity = 0;
    void** e = (void**)&m_PhysicalEntity;
    if (*e) {
        ((CEntity*)*e)->CleanUpOldReference(e);
        *e = 0;
    }
}

// 0x4fb740
void CAESound::SetPosition(CVector v) {
    if (!m_LastFrameUpdatedAt) {
        int ix = *(int*)&v.x, iy = *(int*)&v.y, iz = *(int*)&v.z;
        (int&)m_PrevPos.x = ix;
        (int&)m_CurrPos.x = ix;
        (int&)m_PrevPos.y = iy;
        (int&)m_CurrPos.y = iy;
        (int&)m_PrevPos.z = iz;
        (int&)m_CurrPos.z = iz;
        v.z = GetSoundDistanceToCamera(v.x, v.y, v.z); // v.z is dead here: the original spills the sum through the v.z slot
        m_CurrCamDist = v.z;
        m_PrevCamDist = v.z;
        m_LastFrameUpdatedAt = gFrameCounter;
        (unsigned&)m_CurrTimeUpdateMs = gAudioTimeMs;
        (unsigned&)m_PrevTimeUpdateMs = gAudioTimeMs;
        return;
    }
    if (gFrameCounter != m_LastFrameUpdatedAt) {
        m_PrevCamDist = m_CurrCamDist;
        int ox = (int&)m_CurrPos.x, oy = (int&)m_CurrPos.y, oz = (int&)m_CurrPos.z;
        (int&)m_PrevPos.x = ox;
        (int&)m_PrevPos.y = oy;
        (int&)m_PrevPos.z = oz;
        m_PrevTimeUpdateMs = m_CurrTimeUpdateMs;
        m_CurrPos.x = v.x;
        m_CurrPos.y = v.y;
        m_CurrPos.z = v.z;
        m_CurrCamDist = GetSoundDistanceToCamera(v.x, v.y, v.z);
        m_LastFrameUpdatedAt = gFrameCounter;
        (unsigned&)m_CurrTimeUpdateMs = gAudioTimeMs;
        return;
    }
    m_CurrPos.x = v.x;
    m_CurrPos.y = v.y;
    m_CurrPos.z = v.z;
    m_CurrCamDist = GetSoundDistanceToCamera(v.x, v.y, v.z);
    (unsigned&)m_CurrTimeUpdateMs = gAudioTimeMs;
}

// 0x4fb910
void CAESound::CalculateVolume() {
    if ((unsigned char&)m_Flags & 1) {
        m_ListenerVolume = m_Volume;
        m_ListenerVolume = m_ListenerVolume - m_Headroom;
        return;
    }
    float base = m_Volume;
    CVector l;
    GetSoundPositionRelativeToCamera(&l, &m_CurrPos);
    float dist = sqrtf(l.z * l.z + l.x * l.x + l.y * l.y);
    double v = GetDistanceAttenuation(dist / m_RollOffFactor) + base;
    m_ListenerVolume = (float)(GetDirectionalMikeAttenuation(&l) + v);
    m_ListenerVolume = m_ListenerVolume - m_Headroom;
}

// 0x4fbcc0 target: ??0CAESound@@QAE@FFPAVCAEAudioEntity@@UCVector@@MMMMEGM@Z
CAESound::CAESound(short bankSlot, short sfx, CAEAudioEntity* owner, CVector pos, float volume, float rollOff,
                           float speed, float dopplerScale, unsigned char frameDelay, unsigned short flags, float speedVar) {
    m_BankSlotId = bankSlot;
    m_ClientVariable = -1.0f;
    m_SoundId = sfx;
    CVector zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    m_AudioEntity = owner;
    m_PhysicalEntity = 0;
    m_LastFrameUpdatedAt = 0;
    m_PrevPos = zero;
    m_Event = -1;
    SetPosition(pos);
    m_Volume = volume;
    m_RollOffFactor = rollOff;
    m_FrameDelay = frameDelay;
    m_Flags = flags;
    m_Speed = speed;
    m_IsInUse = 1;
    m_Doppler = dopplerScale;
    m_SpeedVariance = speedVar;
    m_PlayTime = 0;
    m_IsPhysicallyPlaying = 0;
    m_Length = -1;
    m_ListenerVolume = -100.0f;
    m_ListenerSpeed = 1.0f;
    m_Headroom = 0.0f;
}

// 0x4fbd90
void CAESound::Initialise(short slot, short sfx, void* owner, CVector position, float volume,
                                float rollOff, float speed, float dopplerScale, bool frameDelay, unsigned short flags,
                                float speedVar, short playTime) {
    m_BankSlotId = slot;
    m_SoundId = sfx;
    m_AudioEntity = owner;
    void** e = (void**)&m_PhysicalEntity;
    if (*e) {
        ((CEntity*)*e)->CleanUpOldReference(e);
        *e = 0;
    }
    m_ClientVariable = -1.0f;
    m_Event = -1;
    m_LastFrameUpdatedAt = 0;
    m_Volume = volume;
    m_RollOffFactor = rollOff;
    m_Speed = speed;
    m_SpeedVariance = speedVar;
    CVector zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    m_PrevPos = zero;
    SetPosition(position);
    m_Doppler = dopplerScale;
    m_ListenerVolume = -100.0f;
    m_FrameDelay = frameDelay;
    m_ListenerSpeed = 1.0f;
    (unsigned short&)m_Flags = flags;
    m_IsInUse = 1;
    m_Headroom = 0.0f;
    m_PlayTime = playTime;
    m_IsPhysicallyPlaying = 0;
    m_HasRequestedStopped = 0;
    m_Length = -1;
}

// 0x4fbe80
void CAESound::UpdateParameters(int playPos) {
    if (m_Flags & 0x80) {
        if (m_PhysicalEntity) {
            CEntity* e = (CEntity*)m_PhysicalEntity;
            CVector* p = e->m_matrix ? &e->m_matrix->pos : (CVector*)&e->m_placement;
            SetPosition(*p);
        } else
            m_HasRequestedStopped = 1;
    }
    if ((m_Flags & 4) && m_AudioEntity) {
        ((CAEAudioEntity*)m_AudioEntity)->UpdateParameters((intptr_t)this, playPos);
        if (m_SpeedVariance == 0.0f)
            m_ListenerSpeed = m_Speed;
    }
}


// 0x4e7a40
void CAESound::SetSpeedVariance(float a0) { m_SpeedVariance = a0; }


// 0x4e9a60
void CAESound::SetRollOffFactor(float a0) { m_RollOffFactor = a0; }
