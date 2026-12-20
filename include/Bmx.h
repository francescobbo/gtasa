#pragma once
// CBmx (was local to Entity/Vehicle/Bmx.cpp); derives CBike, vtable 0x8bc974.
#include "Bike.h"

class CBmx : public CBike { // vtable 0x8bc974
public:
    CBmx(int model, unsigned char createdBy); // 0x6ee540
    ~CBmx();
    void ProcessControl();
    void PreRender(); // 0x6ef610
    void BlowUpCar(CEntity* damager, bool noEffect);
    bool SetUpWheelColModel(CColModel* colModel);
    bool BurstTyre(int a0, int a1);
    void ProcessDrivingAnims(CPed* a0, unsigned char a1); // 0x6ee880
    float FindWheelWidth(int a0);
    bool ProcessAI(int* flags);
    void GetFrameOffset(float* a0, float* a1); // 0x6ef240 (gta-reversed, by behaviour)
    void Func_6ef340();                     // 0x6ef340
    // Fields: the ctor 0x6ee540 zeroes +0x814..+0x828, sets +0x82c/+0x830 from the front/rear fork frames, +0x834 = 0;
    // names after gta-reversed Bmx.h (paired by offset).
    float m_fControlJump;     // +0x814 hop charge
    float m_fControlPedaling; // +0x818 pedalling input
    float m_fSprintLeanAngle; // +0x81c
    union {
        struct {
            float m_fCrankAngle;  // +0x820
            float m_fPedalAngleL; // +0x824
            float m_fPedalAngleR; // +0x828
        };
        float m_fCrankAndPedalAngles[3]; // +0x820 PreRender indexes nodes 6..8
    };
    float m_fMidWheelDistY;   // +0x82c wheelbase (front Y - rear Y)
    float m_fMidWheelFracY;   // +0x830 front Y / wheelbase
    bool m_bIsFreewheeling;   // +0x834
};
typedef char CBmx_size_check[sizeof(CBmx) == 0x838 || sizeof(void*) != 4 ? 1 : -1];
