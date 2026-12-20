// Boundary: unproven: the animation callback table gAnimBlendCallbacks (0x943410) and the functions that index it; address run 0x5b3470-0x5b3620

#include "Vector.h"
#include "rw_min.h"
#include "Maths.h"
#include "Quaternion.h"
#include <windows.h>
#include "Placeable.h"
#include "CompressedMatrix.h"
#include "Automobile.h"
#include "tasks/TaskSimpleClasses.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>

class CAnimBlendAssociation;
// The animation callbacks by index (0x943410): CAnimBlendAssociation callbacks are saved as their index here.
typedef void (*AnimBlendCallback)(CAnimBlendAssociation* assoc, void* data);
void PhoneAnimFinishCB(CAnimBlendAssociation* assoc, void* data); // 0x458260
void Func_458160(CAnimBlendAssociation* assoc, void* data); // 0x458160
void Func_5b3470(CAnimBlendAssociation* assoc, void* data); // 0x5b3470
void Func_5fba50(CAnimBlendAssociation* assoc, void* data); // 0x5fba50
void DefaultAnimCB(CAnimBlendAssociation* assoc, void* data); // 0x4db9e0
void FinishRunAnimCB(CAnimBlendAssociation* assoc, void* data); // 0x639f60
void ThrowAnimFinishCB(CAnimBlendAssociation* assoc, void* data); // 0x63f4b0
void FinishAnimGetUpCB(CAnimBlendAssociation* assoc, void* data); // 0x6a3770
void FinishFallAnimCB(CAnimBlendAssociation* assoc, void* data); // 0x6a3de0
void FinishAnimLaunchCB(CAnimBlendAssociation* assoc, void* data); // 0x6a5740
void DieAnimFinishCallback(CAnimBlendAssociation* assoc, void* data); // 0x651e20
void AlignAnimFinished(CAnimBlendAssociation* assoc, void* data); // 0x66adc0
void OpenLockedDoorAnimFinished(CAnimBlendAssociation* assoc, void* data); // 0x66b190
void PickUpAnimFinished(CAnimBlendAssociation* assoc, void* data); // 0x66b2f0
void CloseDoorInAnimFinished_66b4a0(CAnimBlendAssociation* assoc, void* data); // 0x66b4a0
void GetInAnimFinished(CAnimBlendAssociation* assoc, void* data); // 0x66b830
void ShuffleAnimFinished(CAnimBlendAssociation* assoc, void* data); // 0x66b9d0
void SlowDragAnimFinished_66d250(CAnimBlendAssociation* assoc, void* data); // 0x66d250
void FinishAnimLandCB(CAnimBlendAssociation* assoc, void* data); // 0x6a4720
void UseGunAnimFinishCB(CAnimBlendAssociation* assoc, void* data); // 0x63efa0
// Ownership inferred from monotone .bss order between surrounding globals.
float gSinTable[256]; // 0xc40ef0
AnimBlendCallback gAnimBlendCallbacks[45] = { // 0x943410 (45 entries: FindIndexIn943410 searches 45)
    0,
    PhoneAnimFinishCB,
    Func_458160,
    Func_5b3470,
    Func_5fba50,
    DefaultAnimCB,
    FinishRunAnimCB,
    ThrowAnimFinishCB,
    CTaskSimpleBeKickedOnGround::FinishAnimBeKickedOnGroundCB,
    CTaskSimpleBeHitWhileMoving::FinishAnimBeHitWhileMovingCB,
    CTaskSimpleBeHit::FinishAnimBeHitCB,
    FinishAnimGetUpCB,
    FinishFallAnimCB,
    FinishAnimLaunchCB,
    DieAnimFinishCallback,
    CTaskSimpleSitDown::FinishAnimSitDownCB,
    CTaskSimpleStandUp::FinishAnimStandUpCB,
    CTaskSimpleTurn180::FinishAnimTurn180CB,
    CTaskSimpleCarDrive::FinishAnimCloseDoorRollingCB,
    AlignAnimFinished,
    CTaskSimpleCarOpenDoorFromOutside::FinishAnimCB_66afb0,
    OpenLockedDoorAnimFinished,
    PickUpAnimFinished,
    CloseDoorInAnimFinished_66b4a0,
    CTaskSimpleCarCloseDoorFromOutside::FinishAnimCarCloseDoorFromOutsideCB,
    GetInAnimFinished,
    ShuffleAnimFinished,
    CTaskSimpleCarGetOut::FinishAnimCarGetOutCB,
    CTaskSimpleCarJumpOut::FinishAnimCarJumpOutCB,
    SlowDragAnimFinished_66d250,
    CTaskSimpleCarSlowBeDraggedOut::FinishAnimCarSlowBeDraggedOutCB,
    CTaskSimpleBikeJacked::FinishAnimBikeHitCB,
    CTaskSimpleHitHead::FinishAnimHitHeadCB,
    CTaskSimpleEvasiveStep::FinishAnimEvasiveStepCB,
    CTaskSimpleEvasiveDive::FinishAnimEvasiveDiveCB,
    CTaskSimpleGiveCPR::FinishGiveCPRAnimCB,
    CTaskSimpleArrestPed::FinishAnimArrestPedCB,
    CTaskSimpleShakeFist::FinishAnimShakeFistCB,
    CTaskSimpleInAir::DeleteInAirAnimCB,
    FinishAnimLandCB,
    CTaskSimpleFight::FinishMeleeAnimCB,
    CTaskSimpleHoldEntity::FinishAnimHoldEntityCB,
    UseGunAnimFinishCB,
    0,
    0,
};
// 0x48-byte matrix: four 3-float rows (stride 0x10) and an attached RenderWare matrix.
// Matrix links (0x54 bytes: a CMatrix of 0x48 with the RW matrix at +0x40 and "owns it" at +0x44,
// then owner +0x48, prev +0x4c, next +0x50) and the list object at 0xc01600: used head/tail at
// +0x0/+0x54, a second list at +0xa8/+0xfc, free head/tail at +0x150/+0x1a4, the array at +0x1f8.
// matrix links and their list: include/Placeable.h
extern "C" int RwMatrixDestroy(void* m); // 0x827260 (RenderWare): matrix destroy
extern float gSinTable[256]; // 0xc40ef0: sin(i * 2pi / 256)
// Euler angles in the rotation order coded by `order` (bit 0 frame, bit 1 repetition, bit 2 parity,
// bits 3-4 the first axis: K. Shoemake's encoding, Graphics Gems IV; the tables give the axis sequence)
extern const unsigned char gEulSafe_8b1c00 [4];
extern const unsigned char gEulNext_8b1bf8 [4];
// angles from the rotation part
RwMatrix* RwMatrixUpdate(RwMatrix* matrix); // 0x8260c0
void CalcSlerp_4da620(const float* a, const float* b, float* theta, float* invSin); // 0x4da620
float gGameAccelerationConst_AnimBlendCallbacks1 = 0.0004f; // 0x943408
float gGameAccelerationConst_AnimBlendCallbacks2 = 0.0004f; // 0x9434d0

// 0x89b510 target: ??__EgGameAccelerationConstX10_AnimBlendCallbacks1@@YAXXZ
float gGameAccelerationConstX10_AnimBlendCallbacks1 = gGameAccelerationConst_AnimBlendCallbacks1 * 10.0; // 0xc40eec
// 0x89b530 target: ??__EgGameAccelerationConstX10_AnimBlendCallbacks2@@YAXXZ
float gGameAccelerationConstX10_AnimBlendCallbacks2 = gGameAccelerationConst_AnimBlendCallbacks2 * 10.0; // 0xc412f0

// 0x5b3470
void Func_5b3470(CAnimBlendAssociation* assoc, void* data) {} // an empty animation callback (entry 3 of 0x943410)

// 0x5b3480
unsigned char FindIndexIn943410(AnimBlendCallback value) {
    for (int i = 0; i < 45; i++) {
        if (value == gAnimBlendCallbacks[i])
            return i;
    }
    return 0;
}

// 0x5b34b0
AnimBlendCallback Func_5b34b0(unsigned char a0) { return gAnimBlendCallbacks[a0]; }

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; the header is Android's handlingMgr.h: static const GAME_ACCELERATION_CONST).

// 0x5b34c0
void Func_5b34c0(unsigned int param_1, CAutomobile* param_2, unsigned int param_3) {
    unsigned int uVar1;
    char cVar2;

    CAutomobile* a = (CAutomobile*)(intptr_t)param_2;
    cVar2 = (char)param_3;
    if ((a->m_damageManager.m_nPanelsStatus & 0xf) != (param_1 & 0xf)) {
        a->m_damageManager.m_nPanelsStatus = a->m_damageManager.m_nPanelsStatus & 0xfffffff0 | param_1 & 0xf;
        a->SetPanelDamage(0, cVar2);
    }
    uVar1 = a->m_damageManager.m_nPanelsStatus;
    if ((uVar1 ^ param_1) & 0xf0) {
        a->m_damageManager.m_nPanelsStatus = uVar1 ^ ((uVar1 ^ param_1) & 0xf0);
        a->SetPanelDamage(1, cVar2);
    }
    uVar1 = a->m_damageManager.m_nPanelsStatus;
    if ((uVar1 ^ param_1) & 0xf00) {
        a->m_damageManager.m_nPanelsStatus = uVar1 ^ ((uVar1 ^ param_1) & 0xf00);
    }
    uVar1 = a->m_damageManager.m_nPanelsStatus;
    if ((uVar1 ^ param_1) & 0xf000) {
        a->m_damageManager.m_nPanelsStatus = uVar1 ^ ((uVar1 ^ param_1) & 0xf000);
    }
    uVar1 = a->m_damageManager.m_nPanelsStatus;
    if ((uVar1 ^ param_1) & 0xf0000) {
        a->m_damageManager.m_nPanelsStatus = uVar1 ^ ((uVar1 ^ param_1) & 0xf0000);
        a->SetPanelDamage(4, cVar2);
    }
    uVar1 = a->m_damageManager.m_nPanelsStatus;
    if ((uVar1 ^ param_1) & 0xf00000) {
        a->m_damageManager.m_nPanelsStatus = uVar1 ^ ((uVar1 ^ param_1) & 0xf00000);
        a->SetBumperDamage(5, cVar2);
    }
    uVar1 = a->m_damageManager.m_nPanelsStatus;
    if ((uVar1 ^ param_1) & 0xf000000) {
        a->m_damageManager.m_nPanelsStatus = uVar1 ^ ((uVar1 ^ param_1) & 0xf000000);
        a->SetBumperDamage(6, cVar2);
    }
    return;
}


// CCompressedMatrix::Decompress (CompressedMatrix.h)
