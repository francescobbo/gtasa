#pragma once
#include "AESound.h"
// gta-reversed's CAEGlobalWeaponAudioEntity (Audio/Entities/AEGlobalWeaponAudioEntity.h): the weapon sounds without a ped
// (the audio engine +0x1e34). Its own header: the inline dtor deletes a CPhysical (Physical.h is required for its inline new/delete).
#include "AEWeaponAudioEntity.h"
#include "Physical.h"

class CAEGlobalWeaponAudioEntity : public CAEWeaponAudioEntity { // vtable 0x8ad824
public:
    CAEGlobalWeaponAudioEntity() { // out-of-line copy 0x5137d0 (AudioEngine.cpp: its `new`)
        field_a4 = 0;
        m_Physical = new CPhysical;
    }
    virtual void UpdateParameters(CAESound* sound, short playPos); // 0x4e9a90
    void PickAmbientGunFire(int* count, int* type, int* delay);    // 0x4e9ae0
    void ProjectileFire(int type, CEntity* entity, int event);          // 0x4e9b60
    void Service();                                                // 0x4e9d60
    void AddAudioEvent(int ev, int weaponType, CEntity* physical);                      // 0x4ea6f0
    ~CAEGlobalWeaponAudioEntity() {                                // out-of-line copy 0x512c30 (AudioEngine.cpp), deleting dtor 0x512e00
        if (m_Physical)
            delete m_Physical;
    }
    class CPhysical* m_Physical; // +0xa0 (gta-reversed name and type; deleted by the destructor through its virtual dtor; its position used by 0x4e9d60)
    char field_a4;               // +0xa4 (0 in the ctor)
};
typedef char CAEGlobalWeaponAudioEntity_size_check[sizeof(CAEGlobalWeaponAudioEntity) == 0xa8 || sizeof(void*) != 4 ? 1 : -1];
