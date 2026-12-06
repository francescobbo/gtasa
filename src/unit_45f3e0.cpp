#include "Common.h"
#include "ColPoint.h"
#include "Pad.h"
#include "MouseState.h"
#include "Pools.h"
#include "StreamingInfo_407.h"
#include "Ped.h"
#include "Automobile.h"
#include "Plane.h"
#include "Boat.h"
#include "Bmx.h"
#include "QuadBike.h"
#include "MonsterTruck.h"
#include "PlayerPed.h"
#include "PlayerInfo.h"
#include "ReplayBlocks.h"
#include "ControllerConfig.h"
#include "FireMgr.h"
#include "FireMgr.h"
#include "CivilianPed.h"
#include "Train.h"
#include "Trailer.h"
#include "Heli.h"
#include "AnimBlendAssoc.h"
#include "CompressedMatrix.h"
#include "Matrix.h"
#include "RGBA.h"
#include <math.h>
#include <string.h>
#include <stdio.h>
#include "HashSlotAccessors.h"
#include "RealTimeShadowManager.h"
#include "MissionCleanup.h"
#include "AudioEngine.h"
#include "AERadioTrackManager.h"
#include "PlayerPedData.h"
#include "AEAudioEntity.h"
#include "Text.h"
#include "RwCamera.h"
#include "Timer.h"
#include "Camera.h"
#include "Zone.h"
#include "PopulationCounts.h"
#include "AnimManager.h"
#include "DataGlobalsC.h"
#include "BulletTrace.h"
#include "AEAudioGameState.h"
extern int gScreenW, gScreenH;                               // 0xca3db0, 0xca3db4
extern char g_ccef37, g_914ac4;                         // 0xccef37, 0x914ac4 (debug replay keys)
extern float gUnderWaterness, gInterp;                     // 0xd0d07c, 0xd0d05c
extern short gOldWeather, gNewWeather;                     // 0xd0d070, 0xd0d06c (the record keeps the low bytes)
extern char g_ce94e9, g_ce94ea;                            // 0xce94e9, 0xce94ea

// Unit 0x45f3e0-0x464ef0 (split from unit_44ac20.cpp; start: medium objmap boundary).
extern int g_9f7210[];       // 0x9f7210
extern int g_9f7058[];       // 0x9f7058
extern char g_914ac4;        // 0x914ac4

// 0x45f570
void CHashSlotAccessors::Func_45f570(float a0) { field_70 = a0; }

// 0x45f590
void CHashSlotAccessors::Func_45f590(float a0) { field_74 = a0; }

// 0x45f5d0
void CAnimBlendAssociation::Func_45f5d0(float a0) { blendAmount = a0; }

// 0x45f5e0
void CAnimBlendAssociation::Func_45f5e0(float a0) { speed = a0; }

// 0x45f640
int Func_45f640(int a0) { return (intptr_t)&gAnimAssocGroups[a0]; }

// 0x45f690
unsigned char GetAnimAssociationFlag(int index) {
    CAnimBlock* block = gAnimAssocGroups[index].block;
    if (!block)
        return 0;
    return block->isLoaded;
}

// 0x45f6b0
void Func_45f6b0() { g_914ac4 = 0; }

// 0x45f6c0
void Func_45f6c0() { g_914ac4 = 1; }

extern unsigned char g_bfc060;                           // 0xbfc060
static float Clamp4_45f(float v) {
    if (4.0 < v)
        return 4.0f;
    if (-4.0 > v)
        return -4.0f;
    return v;
}
char* RpAnimBlendClumpGetMainAssociation(RwObject* clump, char** second, float* blend); // 0x4e0820
char* RpAnimBlendClumpGetMainPartialAssociation(RwObject* clump);                       // 0x4e08b0
static unsigned char PackClamped_45f(float v, float max, double scale) {
    float r = v <= max ? v : max;
    if (!(0.0 <= r))
        r = 0.0f;
    return (unsigned char)(r * scale);
}
// the ped's main, second and partial animations (id, time, speed, group; blend of the second)
// 0x45f6d0
void StorePedAnimation_45f6d0(CPed* ped, char* out) {
    char* second0;
    float blend;
    CAnimBlendAssociation* a = (CAnimBlendAssociation*)RpAnimBlendClumpGetMainAssociation(ped->m_rwObject, &second0, &blend);
    CAnimBlendAssociation* second = (CAnimBlendAssociation*)second0;
    if (!a) {
        *(int*)out = 0x55000003;
        out[4] = 0;
    } else {
        *(short*)out = a->animId;
        out[2] = PackClamped_45f(a->currentTime, 4.0f, 63.75);
        out[3] = PackClamped_45f(a->speed, 3.0f, 85.0);
        out[4] = (char)a->groupId;
    }
    if (!second) {
        *(int*)(out + 6) = 0;
        *(short*)(out + 10) = 0;
    } else {
        *(short*)(out + 6) = second->animId;
        out[8] = PackClamped_45f(second->currentTime, 4.0f, 63.75);
        out[9] = PackClamped_45f(second->speed, 3.0f, 85.0);
        out[10] = PackClamped_45f(blend, 2.0f, 127.5);
        out[0xb] = (char)second->groupId;
    }
    CAnimBlendAssociation* p = (CAnimBlendAssociation*)RpAnimBlendClumpGetMainPartialAssociation(ped->m_rwObject);
    if (p && p->animId >= 0) {
        *(short*)(out + 0xc) = p->animId;
        out[0xe] = PackClamped_45f(p->currentTime, 4.0f, 63.75);
        out[0xf] = PackClamped_45f(p->speed, 3.0f, 85.0);
        out[0x10] = PackClamped_45f(p->blendAmount, 2.0f, 127.5);
        out[0x11] = (char)p->groupId;
        return;
    }
    *(short*)(out + 0x10) = 0;
    *(int*)(out + 0xc) = 0;
}


// the common part of a vehicle record: index, compressed matrix, health, two control values, move speed,
// model, colours, flags, steering / wheel values, doors (type 0 only), vehicle type
// 0x45fdc0
void tReplayVehicleBlock::StoreVehicle(CVehicle* v, int index) {
    CAutomobile* a = (CAutomobile*)v; // the automobile fields are only read for vehicle type 0
    poolRef = (char)index;
    matrix.Compress((CMatrix*)v->m_matrix);
    float h = v->m_fHealth;
    if (h > 1000.0)
        h = 1000.0f;
    health = (unsigned char)(h * 0.25);
    gasPedal = (unsigned char)(v->m_gasPedal * 100.0);
    this->panels = v->m_nVehicleType == 0 ? a->m_damageManager.m_nPanelsStatus : 0;
    vecMoveSpeed[0] = (unsigned char)(Clamp4_45f(v->m_moveSpeed[0]) * 8000.0);
    vecMoveSpeed[1] = (unsigned char)(Clamp4_45f(v->m_moveSpeed[1]) * 8000.0);
    vecMoveSpeed[2] = (unsigned char)(Clamp4_45f(v->m_moveSpeed[2]) * 8000.0);
    this->modelId = v->m_modelIndex;
    primaryColor = v->m_nPrimaryColor;
    secondaryColor = v->m_nSecondaryColor;
    unsigned f = v->m_flags;
    physicalFlags ^= ((char)(f >> 7) * 2 ^ physicalFlags) & 2;
    physicalFlags ^= ((char)(f >> 30) * 4 ^ physicalFlags) & 4;
    physicalFlags ^= ((char)(f >> 31) * 8 ^ physicalFlags) & 8;
    if (v == FindPlayerVehicle(-1, false) && g_bfc060)
        physicalFlags &= 0xfd;
    if (v->m_modelIndex == 0x1b0)
        steerAngle = (char)(int)(a->m_fDoomVerticalRotation * 40.764328002929688);
    else
        steerAngle = (char)(int)(v->m_steerAngle * 50.0);
    if (v->m_nVehicleType == 0) {
        for (int k = 0; k < 4; k++) {
            wheelsSuspensionCompression[k] = (char)(int)(a->m_fWheelsSuspensionCompression[k] * 50.0);
            wheelRotation[k] = (char)(int)(a->m_wheelRotation[k] * 40.764328002929688);
        }
        angleDoorLF = (char)(int)(a->m_doors[2].m_angle * 20.222929000854492);
        angleDoorRF = (char)(int)(20.222929000854492 * a->m_doors[3].m_angle);
        doorStatus = 0;
        if (a->m_damageManager.m_aDoorsStatus[0] == 4) doorStatus = 1;
        if (a->m_damageManager.m_aDoorsStatus[1] == 4) doorStatus |= 2;
        if (a->m_damageManager.m_aDoorsStatus[2] == 4) doorStatus |= 4;
        if (a->m_damageManager.m_aDoorsStatus[3] == 4) doorStatus |= 8;
        if (a->m_damageManager.m_aDoorsStatus[4] == 4) doorStatus |= 0x10;
        if (a->m_damageManager.m_aDoorsStatus[5] == 4) doorStatus |= 0x20;
    }
    physicalFlags ^= ((char)(v->m_physicalFlags >> 29) ^ physicalFlags) & 1;
    vehicleSubType = v->m_nVehicleSubType;
}

// 0x4605c0
void tReplayVehicleBlock::StoreAutomobile(CVehicle* v, int index) {
    type = 1;
    StoreVehicle(v, index);
}

// 0x4605d0
void tReplayVehicleBlock::Func_4605d0(CAutomobile* v, float a1) { ExtractVehicleUpdateData(v, a1); }

extern unsigned int g_ababf0_460;                            // 0xababf0 blink counter (32-bit slot, masked to 16 bits)
void FontSetScale(float w, float h);                         // 0x736c00
void Font_736ef0(int a);                                     // 0x736ef0
void Font_736e90(int a, int b);                              // 0x736e90
void Font_736d80(float a);                                   // 0x736d80
void Font_736e80(int a);                                     // 0x736e80
void FontSetColor(CRGBA c);                           // 0x736ca0
void Font_736d30(int a);                                     // 0x736d30
void PrintString(float x, float y, const char* s);           // 0x738180
extern CText gText; // 0x949960
// the blinking "REPLAY" text while a replay plays
// 0x4607e0
void tReplayPlaneBlock::Func_4607e0(CPlane* p0, float a1) {
    ExtractVehicleUpdateData(p0, a1);
    p0->field_9c8 = field_38;
    p0->m_fPropSpeed = propSpeed;
}

// 0x4607b0
void tReplayPlaneBlock::Func_4607b0(CPlane* v, int index) {
    type = 0x11;
    StoreVehicle(v, index);
    this->field_38 = v->field_9c8;
    this->propSpeed = v->m_fPropSpeed;
}

// 0x460810
void tReplayHeliBlock::Func_460810(CHeli* v, int index) {
    type = 0x10;
    StoreVehicle(v, index);
    this->rotorSpeed = v->m_wheelSpeed[1];
}

// 0x460840
void tReplayHeliBlock::Func_460840(CHeli* p0, float a1) {
    ExtractVehicleUpdateData(p0, a1);
    p0->m_wheelSpeed[1] = rotorSpeed; // sic: the heli's rotor speed lives in the automobile's wheel speed slot +0x84c
}

// 0x460870
void DisplayReplayText() {
    if (!gReplayMode)
        return;
    g_ababf0_460 = (g_ababf0_460 + 1) & 0xffff;
    if (!(g_ababf0_460 & 0x20))
        return;
    FontSetScale((float)((float)gScreenW / 640.0 * 1.5), (float)((float)gScreenH / 448.0 * 1.5));
    Font_736ef0(1);
    Font_736e90(0, 0);
    Font_736d80((float)(gScreenW - 20));
    Font_736e80(1);
    FontSetColor(CRGBA(0xff, 0xff, 200, 200));
    Font_736d30(1);
    if (gReplayMode == 1)
        PrintString((float)(gScreenW / 10), (float)(gScreenH / 15), gText.Get("REPLAY"));
}

// 0x460aa0
char Func_460aa0() { return gReplayMode != 1; }

// 0x460ab0
int Func_460ab0(int a0) { return g_9f7210[a0]; }

// 0x460ac0
int Func_460ac0(int a0) { return g_9f7058[a0]; }

// 0x460ad0
bool Func_460ad0(int a0) { return g_9f7210[a0] >= 0; }

// 0x460af0
bool Func_460af0(int a0) { return g_9f7058[a0] >= 0; }
extern int g_9f7534_462;        // 0x9f7534
extern int g_9f7528_462;        // 0x9f7528
extern int g_9f752c_462;        // 0x9f752c
extern char g_9f7530_462;       // 0x9f7530
extern int g_9f74c0_462[7];     // 0x9f74c0 (+0, +4, +0xc .. +0x18)
extern int g_9f7544_462;        // 0x9f7544
extern char g_9f753c_462;       // 0x9f753c
extern char* g_9f7538_462;      // 0x9f7538
extern char g_9f7540_462[8];    // 0x9f7540
extern char g_9f7548_462[];     // 0x9f7548
extern char g_9f74ad_462;       // 0x9f74ad
extern char g_9f7047_462;       // 0x9f7047
extern int g_9f749c_462;        // 0x9f749c
extern char g_914ac4;           // 0x914ac4
// a record of type 0x13: 0x70 bytes of the source copied to +4, then two floats (+0x70, +0x74) as shorts
// 0x460db0
void MakeRecord13_460db0(const int* src, char* out) {
    out[0] = 0x13;
    for (int i = 0; i < 10; i++)
        ((int*)(out + 4))[i] = src[i];
    for (int i = 0; i < 0x12; i++)
        ((int*)(out + 0x2c))[i] = src[10 + i];
    *(short*)(out + 0x74) = (short)*(const float*)(src + 0x1c);
    *(short*)(out + 0x76) = (short)*(const float*)(src + 0x1d);
}

void StorePedAnimation_45f6d0(CPed* ped, char* out); // 0x45f6d0
// a ped record (4): index, heading, its vehicle's pool index + 1 (when in one), animation (0x45f6d0 at
// +4), compressed matrix +0x18, two shorts, health and flags
// 0x460f70 target: ?GetIndex@?$ObjectPool@UCVehiclePoolSlot@@@@QAEHPAUCVehiclePoolSlot@@@Z
template int ObjectPool<CVehiclePoolSlot>::GetIndex(CVehiclePoolSlot*);

// 0x460f90 target: ?GetIndex@?$ObjectPool@VCPed@@@@QAEHPAVCPed@@@Z
template int ObjectPool<CPed>::GetIndex(CPed*);

// 0x460fb0
void RecordPed_460fb0(CPed* p, int index) {
    tReplayPedUpdateBlock* b = (tReplayPedUpdateBlock*)(g_9f7538_462 + g_9f7534_462);
    b->poolRef = (char)index;
    b->type = 4;
    b->heading = (char)(int)(p->m_fCurrentRotation * 40.764328002929688);
    b->matrix.Compress((CMatrix*)p->m_matrix);
    b->animGroup = (short)p->m_animGroup;
    b->contactSurfaceBrightness = (unsigned char)(p->m_fContactSurfaceBrightness * 100.0);
    b->flags.isTalking = p->m_flags >> 7;
    b->flags.stillOnValidPoly = p->m_flags >> 30;
    b->flags.usesCollision = p->m_flags >> 31;
    if (p == (CPed*)FindPlayerPed(-1) && g_bfc060)
        b->flags.isTalking = 0;
    if ((p->m_nPedFlags & 0x100) && p->m_pVehicle) {
        CVehicle* v = p->m_pVehicle;
        int i = (int)((char*)v - ((char*)gVehiclePool->objects)) / 0xa18;
        b->vehicleIndex = (char)(((unsigned char)((unsigned char*)gVehiclePool->flags)[i] + (i << 8)) >> 8) + 1;
    } else
        b->vehicleIndex = 0;
    b->weaponModel = (short)p->field_740;
    StorePedAnimation_45f6d0(p, b->animState);
    g_9f7534_462 += 0x34;
}

// a train's replay record: the vehicle record (type 0x12), its +0x5a4..+0x5ac floats, +0x5c0 byte, and
// the pool index + 1 (0 = none) of the carriages at +0x5d0 / +0x5d4 (0xa18 per vehicle)
// 0x461360
void tReplayTrainBlock::StoreTrain(CTrain* v, int index) {
    type = 0x12;
    StoreVehicle(v, index);
    this->trainSpeed = v->m_fTrainSpeed;
    this->currentRailDistance = v->m_fCurrentRailDistance;
    this->length = v->m_fLength;
    trackId = v->m_nTrackId;
    this->prevCarriageRef = 0;
    (this->nextCarriageRef) = 0;
    if (v->m_pPrevCarriage)
        this->prevCarriageRef = ((char*)v->m_pPrevCarriage - (char*)((char*)gVehiclePool->objects)) / 0xa18 + 1;
    if (v->m_pNextCarriage)
        (this->nextCarriageRef) = ((char*)v->m_pNextCarriage - (char*)((char*)gVehiclePool->objects)) / 0xa18 + 1;
}

// a replay buffer was started: every ped's flag 0x2000 (+0x470) and every vehicle's flag 4 (+0x42b) cleared
// 0x4619f0
void Func_4619f0() {
    ObjectPool<CPed>* peds = gPedPool;
    for (int i = peds->size; i;) {
        i--;
        if (!(((unsigned char*)peds->flags)[i] & 0x80)) {
            char* p = ((char*)peds->objects) + i * 0x7c4;
            if (p)
                *(unsigned*)(p + 0x470) &= ~0x2000u;
        }
    }
    ObjectPool<CVehiclePoolSlot>* vehicles = gVehiclePool;
    for (int i = vehicles->size; i;) {
        i--;
        if (!(((unsigned char*)vehicles->flags)[i] & 0x80)) {
            char* v = ((char*)vehicles->objects) + i * 0xa18;
            if (v)
                v[0x42b] &= ~4;
        }
    }
}

// cutscene / replay-ish state reset; clears a ped flag (0x2000 at +0x470) and a vehicle flag (4 at +0x42b)
// 0x462c70
void Func_462c70() {
    ObjectPool<CPed>* peds = gPedPool;
    memset(g_9f7540_462, 0, 8);
    g_9f7534_462 = 0;
    g_9f7528_462 = 0;
    g_9f752c_462 = 0;
    g_9f7530_462 = 0;
    gReplayMode = 0;
    g_9f74c0_462[6] = 0;
    g_9f74c0_462[5] = 0;
    g_9f74c0_462[4] = 0;
    g_9f74c0_462[3] = 0;
    g_9f74c0_462[1] = 0;
    g_9f74c0_462[0] = 0;
    g_9f753c_462 = 0;
    g_9f7538_462 = g_9f7548_462;
    g_9f7540_462[0] = 2;
    g_9f7548_462[0] = 0;
    g_9f74ad_462 = 0;
    g_9f7047_462 = 0;
    g_9f749c_462 = 0;
    g_914ac4 = 1;
    for (int i = peds->size; i;) {
        i--;
        if (!(((unsigned char*)peds->flags)[i] & 0x80)) {
            char* p = ((char*)peds->objects) + i * 0x7c4;
            if (p)
                *(unsigned*)(p + 0x470) &= ~0x2000u;
        }
    }
    ObjectPool<CVehiclePoolSlot>* vehs = gVehiclePool;
    for (int i = vehs->size; i;) {
        i--;
        if (!(((unsigned char*)vehs->flags)[i] & 0x80)) {
            char* v = ((char*)vehs->objects) + i * 0xa18;
            if (v)
                v[0x42b] &= ~4;
        }
    }
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_914abc;                                  // 0x914abc
extern char g_bd6f3e, g_c33994; // 0xbd6f3e, 0xc33994
extern int g_9e22a4;                                    // 0x9e22a4
extern unsigned gLastRecord_9f7504;                     // 0x9f7504
void Func_464d40();                                        // 0x464d40 playback step
void RecordThisFrame_462de0();                             // 0x462de0
void Func_464970(int a, float b, float c, float d, int e); // 0x464970
void Func_4609b0();                                        // 0x4609b0
void Func_464c20();                                        // 0x464c20 (loads replay.rep)
void Func_463900();                                        // 0x463900 finish playback
void Func_462c70();                                        // 0x462c70
CVector* FindPlayerCoors_560ce0(CVector* out, int player); // 0x560ce0
extern char gReplayBufferState_9f7540[8];                  // 0x9f7540: 1 full, 2 current
extern CMatrix gCamMatrix_bfcdbc;                          // 0xbfcdbc
extern unsigned char gPlayerIndex;                         // 0xc100bc
extern int g_bfc4a4_462;                                   // 0xbfc4a4
extern float g_bfc574;                                     // 0xbfc574
void Func_4619f0();                                        // 0x4619f0 (below)
// the vehicle's virtual at vtable +0xbc (returns a vector; class layout of the slot not declared yet)
static CVector* CallVfunc_bc_462(CVehicle* v) { return ((CVector * (__thiscall*)(char*))(*(void***)v)[0xbc / 4])(((char*)v)); }
void RecordPed_460fb0(char* ped, int index); // 0x460fb0
// one replay frame: switches to the next 100000-byte buffer when this frame would not fit, then writes
// the camera / player (5), two state records (6, 7), the time (9), every vehicle by type, every ped (3
// once, 0x13 for its weapon data, then 0x460fb0), the active 0xce9510 records (10), the clock (0xc) and
// the end (8, 0)
// 0x462de0
void RecordThisFrame_462de0() {
    ObjectPool<CPed>* peds = gPedPool;
    ObjectPool<CVehiclePoolSlot>* vehs = gVehiclePool;
    int size = 0x78;
    if (0 < vehs->size) {
        int off = 0;
        int i = 0;
        do {
            if (!(((unsigned char*)vehs->flags)[i] & 0x80)) {
                CAutomobile* v = (CAutomobile*)(((char*)vehs->objects) + off);
                if (v && v->m_rwObject) {
                    switch (v->m_nVehicleSubType) {
                        case 0:
                        case 1:
                        case 2:
                        case 5:
                        case 0xb: size += 0x34; break;
                        case 3:
                        case 9:
                        case 10: size += 0x38; break;
                        case 4: size += 0x3c; break;
                        case 6: size += 0x4c; break;
                    }
                }
            }
            i++;
            off += 0xa18;
        } while (i < vehs->size);
    }
    for (int i = 0; i < peds->size; i++) {
        CPed* p = (CPed*)(((char*)peds->objects) + i * 0x7c4);
        if ((((unsigned char*)peds->flags)[i] & 0x80) || !p || !p->m_rwObject)
            continue;
        if (!(p->field_470 & 0x2000)) {
            size += 8;
            if (p->IsPlayer())
                size += 0x78;
        }
        size += 0x34;
    }
    for (int i = 0; i < 16; i++)
        if (gBulletTraces[i].m_bExists)
            size += 0x1c;
    if ((unsigned)(g_9f7534_462 + 0x14 + size) > 100000) {
        g_9f7538_462[g_9f7534_462] = 0;
        gReplayBufferState_9f7540[(unsigned char)g_9f753c_462] = 1;
        g_9f753c_462 = (char)(((unsigned char)g_9f753c_462 + 1) % 8);
        gReplayBufferState_9f7540[(unsigned char)g_9f753c_462] = 2;
        g_9f7538_462 = g_9f7548_462 + (unsigned char)g_9f753c_462 * 100000;
        g_9f7534_462 = 0;
        g_9f7538_462[0] = 0;
        Func_4619f0();
    }
    tReplayCameraFrameBlock* cf = (tReplayCameraFrameBlock*)(g_9f7538_462 + g_9f7534_462);
    cf->type = 5;
    cf->matrix.CopyOnlyMatrix(&gCamMatrix_bfcdbc);
    CVector t;
    cf->playerX = FindPlayerCoors_560ce0(&t, -1)->x;
    cf->playerY = FindPlayerCoors_560ce0(&t, -1)->y;
    cf->playerZ = FindPlayerCoors_560ce0(&t, -1)->z;
    cf->underwaterness = gUnderWaterness;
    cf->remoteVehicle = gPlayerInfos[gPlayerIndex].m_pRemoteVehicle != 0;
    g_9f7534_462 += 0x5c;
    char* r = g_9f7538_462 + g_9f7534_462;
    r[0] = 6;
    r[1] = gClockHours;
    r[2] = gClockMinutes;
    g_9f7534_462 += 4;
    tReplayWeatherBlock* wb = (tReplayWeatherBlock*)(g_9f7538_462 + g_9f7534_462);
    wb->type = 7;
    wb->oldWeather = (char)gOldWeather;
    wb->newWeather = (char)gNewWeather;
    wb->interp = gInterp;
    g_9f7534_462 += 8;
    ((tReplayTimeMsBlock*)(g_9f7538_462 + g_9f7534_462))->type = 9;
    ((tReplayTimeMsBlock*)(g_9f7538_462 + g_9f7534_462))->timeMs = gTimeMs;
    g_9f7534_462 += 8;
    for (int i = 0; i < vehs->size; i++) {
        CAutomobile* v = (CAutomobile*)(((char*)vehs->objects) + i * 0xa18);
        if ((((unsigned char*)vehs->flags)[i] & 0x80) || !v || !v->m_rwObject)
            continue;
        tReplayVehicleBlock* rec = (tReplayVehicleBlock*)(g_9f7538_462 + g_9f7534_462);
        tReplayVehicleBlock* b = rec;
        switch (v->m_nVehicleSubType) {
            case 0:
            case 1:
            case 2:
            case 5:
            case 0xb:
                ((char*)b)[0] = 1;
                rec->StoreVehicle(v, i);
                g_9f7534_462 += 0x34;
                break;
            case 3:
                ((char*)b)[0] = 0x10;
                rec->StoreVehicle(v, i);
                ((tReplayHeliBlock*)rec)->rotorSpeed = v->m_wheelSpeed[1];
                g_9f7534_462 += 0x38;
                break;
            case 4:
                ((char*)b)[0] = 0x11;
                rec->StoreVehicle(v, i);
                ((tReplayPlaneBlock*)rec)->field_38 = ((CPlane*)v)->field_9c8;
                ((tReplayPlaneBlock*)rec)->propSpeed = ((CPlane*)v)->m_fPropSpeed;
                g_9f7534_462 += 0x3c;
                break;
            case 6:
                ((tReplayTrainBlock*)rec)->StoreTrain((CTrain*)v, i);
                g_9f7534_462 += 0x4c;
                break;
            case 9:
            case 10:
                ((char*)b)[0] = v->m_nVehicleSubType == 9 ? 2 : 0xf;
                rec->StoreVehicle(v, i);
                ((char*)b)[0x34] = (char)(int)(CallVfunc_bc_462((CVehicle*)v)->z * 50.0);
                ((char*)b)[0x35] = (char)(int)(CallVfunc_bc_462((CVehicle*)v)->y * 50.0);
                g_9f7534_462 += 0x38;
                break;
        }
    }
    for (int i = 0; i < peds->size; i++) {
        CPed* p = (CPed*)(((char*)peds->objects) + i * 0x7c4);
        if ((((unsigned char*)peds->flags)[i] & 0x80) || !p || !p->m_rwObject)
            continue;
        if (!(p->field_470 & 0x2000)) {
            char* b = g_9f7538_462 + g_9f7534_462;
            b[0] = 3;
            b[1] = (char)i;
            *(short*)(b + 2) = p->m_modelIndex;
            if ((unsigned short)(p->m_modelIndex - 0x122) <= 10)
                *(short*)(b + 2) = 7;
            b[4] = ((char*)p)[0x598];
            g_9f7534_462 += 8;
            if (p->IsPlayer()) {
                MakeRecord13_460db0((const int*)p->m_playerData->m_pPedClothesDesc, g_9f7538_462 + g_9f7534_462);
                g_9f7534_462 += 0x78;
            }
            p->field_470 |= 0x2000;
        }
        RecordPed_460fb0(p, i);
    }
    for (int i = 0; i < 16; i++) {
        CBulletTrace* s = &gBulletTraces[i];
        if (!s->m_bExists)
            continue;
        char* b = g_9f7538_462 + g_9f7534_462;
        b[0] = 10;
        b[3] = (char)i;
        ((CVector*)(b + 4))[0] = s->m_vecStart;
        ((CVector*)(b + 4))[1] = s->m_vecEnd;
        g_9f7534_462 += 0x1c;
    }
    tReplayCameraBlock* cb = (tReplayCameraBlock*)(g_9f7538_462 + g_9f7534_462);
    cb->type = 0xc;
    cb->field_4 = g_bfc4a4_462;
    cb->field_8 = g_bfc574;
    cb->flags ^= (cb->flags ^ g_ce94e9) & 1;
    cb->flags ^= (g_ce94ea * 2 ^ cb->flags) & 2;
    cb->area = (char)gCurrArea;
    g_9f7534_462 += 0x10;
    g_9f7538_462[g_9f7534_462] = 8;
    g_9f7534_462 += 4;
    g_9f7538_462[g_9f7534_462] = 0;
}

void Func_462d80(); // 0x462d80 (the buffer is full)
// while recording, a record 0xd with the vehicle's pool index
// 0x4633e0
void RecordVehicleDeleted(CVehicle* v) {
    if (gReplayMode != 0)
        return;
    if ((unsigned)(g_9f7534_462 + 4) > 100000)
        Func_462d80();
    tReplayRemoveBlock* b = (tReplayRemoveBlock*)(g_9f7538_462 + g_9f7534_462);
    b->type = 0xd;
    b->index = (short)((int)((char*)v - ((char*)gVehiclePool->objects)) / 0xa18);
    g_9f7534_462 += 4;
    g_9f7538_462[g_9f7534_462] = 0;
}

// while recording, a record 0xe with the ped's pool index
// 0x463450
void RecordPedDeleted(CPed* p) {
    if (gReplayMode != 0)
        return;
    if ((unsigned)(g_9f7534_462 + 4) > 100000)
        Func_462d80();
    tReplayRemoveBlock* b = (tReplayRemoveBlock*)(g_9f7538_462 + g_9f7534_462);
    b->type = 0xe;
    b->index = (short)((int)((char*)p - ((char*)gPedPool->objects)) / 0x7c4);
    g_9f7534_462 += 4;
    g_9f7538_462[g_9f7534_462] = 0;
}

// the replay: records a frame every 27 ms (or plays one back); debug keys 0x3e9..0x3eb start / load /
// stop a replay; in cutscenes, menus and the like playback ends and 0x462c70 runs
// 0x464da0
void UpdateReplay() {
    if (g_bd6f3e || (*(short*)&(CPad::GetPad(0))->field_10e) || g_c33994 || g_9e22a4) {
        if (gReplayMode == 1)
            Func_463900();
        Func_462c70();
        return;
    }
    if (gCodePause || gUserPause)
        return;
    if (gReplayMode == 0) {
        if (gTimeMs - gLastRecord_9f7504 > 0x1a) {
            gLastRecord_9f7504 = gTimeMs;
            RecordThisFrame_462de0();
        }
    } else if (gReplayMode == 1)
        Func_464d40();
    if (g_ccef37 || !g_914ac4)
        return;
    if (gReplayMode == 0) {
        if (gControls.GetIsKeyboardKeyJustDown(0x3e9))
            Func_464970(0, 0.0f, 0.0f, 0.0f, 0);
        else if (gControls.GetIsKeyboardKeyJustDown(0x3ea))
            Func_4609b0();
        else if (gControls.GetIsKeyboardKeyJustDown(0x3eb))
            Func_464c20();
    } else if (gReplayMode == 1 && (gControls.GetIsKeyboardKeyJustDown(0x3e9) || gControls.GetIsKeyboardKeyJustDown(0x3eb)))
        Func_463900();
}

// 0x899540 target: ??__Eg_9f7038@@YAXXZ
float g_9f7038 = g_914abc * 10.0; // 0x9f7038

// 0x45f4a0
void CMatrix::Func_45f4a0(float param_2) {
    float* pfVar1 = &this->right.z;
    int iVar2 = 4;
    do {
        pfVar1[-2] = pfVar1[-2] * param_2;
        pfVar1[-1] = param_2 * pfVar1[-1];
        *pfVar1 = param_2 * *pfVar1;
        pfVar1 = pfVar1 + 4;
        iVar2 = iVar2 - 1;
    } while (iVar2 != 0);
    return;
}

// 0x45f520
void CPhysical::SetTurnSpeed(float param_2, float param_3, float param_4) {
    CVector v;
    v.x = param_2;
    v.y = param_3;
    v.z = param_4;
    m_vecTurnSpeed = v;
}

// 0x460b10
void CPlayerPedData::Func_460b10(const unsigned int* param_2) {
    unsigned int* param_1 = (unsigned int*)this;
    unsigned int uVar1;

    *param_1 = *param_2;
    param_1[1] = param_2[1];
    param_1[2] = param_2[2];
    param_1[3] = param_2[3];
    param_1[4] = param_2[4];
    param_1[5] = param_2[5];
    param_1[6] = param_2[6];
    param_1[7] = param_2[7];
    *(unsigned char*)((intptr_t)param_1 + 0x20) = *(unsigned char*)(param_2 + 8);
    *(unsigned char*)((intptr_t)param_1 + 0x21) = *(unsigned char*)((intptr_t)param_2 + 0x21);
    param_1[9] = param_2[9];
    param_1[10] = param_2[10];
    param_1[0xb] = param_2[0xb];
    param_1[0xc] = param_2[0xc];
    param_1[0xd] = param_1[0xd] ^ (param_1[0xd] ^ param_2[0xd]) & 1;
    uVar1 = (param_2[0xd] ^ param_1[0xd]) & 2 ^ param_1[0xd];
    param_1[0xd] = uVar1;
    uVar1 = (param_2[0xd] ^ uVar1) & 4 ^ uVar1;
    param_1[0xd] = uVar1;
    uVar1 = (param_2[0xd] ^ uVar1) & 8 ^ uVar1;
    param_1[0xd] = uVar1;
    uVar1 = (param_2[0xd] ^ uVar1) & 0x10 ^ uVar1;
    param_1[0xd] = uVar1;
    uVar1 = (param_2[0xd] ^ uVar1) & 0x20 ^ uVar1;
    param_1[0xd] = uVar1;
    uVar1 = (param_2[0xd] ^ uVar1) & 0x40 ^ uVar1;
    param_1[0xd] = uVar1;
    uVar1 = (param_2[0xd] ^ uVar1) & 0x80 ^ uVar1;
    param_1[0xd] = uVar1;
    uVar1 = (param_2[0xd] ^ uVar1) & 0x100 ^ uVar1;
    param_1[0xd] = uVar1;
    uVar1 = (param_2[0xd] ^ uVar1) & 0x200 ^ uVar1;
    param_1[0xd] = uVar1;
    uVar1 = (param_2[0xd] ^ uVar1) & 0x400 ^ uVar1;
    param_1[0xd] = uVar1;
    uVar1 = (param_2[0xd] ^ uVar1) & 0x800 ^ uVar1;
    param_1[0xd] = uVar1;
    param_1[0xd] = (param_2[0xd] ^ uVar1) & 0x1000 ^ uVar1;
    param_1[0xe] = param_2[0xe];
    param_1[0xf] = param_2[0xf];
    *(unsigned char*)((intptr_t)param_1 + 0x40) = *(unsigned char*)(param_2 + 0x10);
    *(unsigned char*)((intptr_t)param_1 + 0x41) = *(unsigned char*)((intptr_t)param_2 + 0x41);
    *(unsigned char*)((intptr_t)param_1 + 0x42) = *(unsigned char*)((intptr_t)param_2 + 0x42);
    *(unsigned char*)((intptr_t)param_1 + 0x43) = *(unsigned char*)((intptr_t)param_2 + 0x43);
    param_1[0x11] = param_2[0x11];
    param_1[0x12] = param_2[0x12];
    param_1[0x13] = param_2[0x13];
    param_1[0x14] = param_2[0x14];
    param_1[0x15] = param_2[0x15];
    param_1[0x16] = param_2[0x16];
    param_1[0x17] = param_2[0x17];
    param_1[0x18] = param_2[0x18];
    param_1[0x19] = param_2[0x19];
    param_1[0x1a] = param_2[0x1a];
    param_1[0x1b] = param_2[0x1b];
    param_1[0x1c] = param_2[0x1c];
    param_1[0x1d] = param_2[0x1d];
    param_1[0x1e] = param_2[0x1e];
    param_1[0x1f] = param_2[0x1f];
    param_1[0x20] = param_2[0x20];
    *(unsigned char*)((intptr_t)param_1 + 0x84) = *(unsigned char*)(param_2 + 0x21);
    *(unsigned char*)((intptr_t)param_1 + 0x85) = *(unsigned char*)((intptr_t)param_2 + 0x85);
    *(unsigned char*)((intptr_t)param_1 + 0x86) = *(unsigned char*)((intptr_t)param_2 + 0x86);
    *(unsigned short*)((intptr_t)param_1 + 0x88) = *(unsigned short*)(param_2 + 0x22);
    *(unsigned short*)((intptr_t)param_1 + 0x8a) = *(unsigned short*)((intptr_t)param_2 + 0x8a);
    *(unsigned char*)((intptr_t)param_1 + 0x8c) = *(unsigned char*)(param_2 + 0x23);
    *(unsigned char*)((intptr_t)param_1 + 0x8d) = *(unsigned char*)((intptr_t)param_2 + 0x8d);
    *(unsigned char*)((intptr_t)param_1 + 0x8e) = *(unsigned char*)((intptr_t)param_2 + 0x8e);
    param_1[0x24] = param_2[0x24];
    param_1[0x25] = param_2[0x25];
    param_1[0x26] = param_2[0x26];
    param_1[0x27] = param_2[0x27];
    param_1[0x28] = param_1[0x28] ^ (param_1[0x28] ^ param_2[0x28]) & 0x7fffffff;
    param_1[0x28] = (param_2[0x28] ^ param_1[0x28]) & 0x7fffffff ^ param_2[0x28];
    param_1[0x29] = param_2[0x29];
    param_1[0x2a] = param_2[0x2a];
    return;
}

// 0x460e30
void Func_460e30(unsigned int* param_1, int param_2) {
    unsigned int* src = (unsigned int*)param_2;
    unsigned int* dst = param_1;
    int iVar3;

    *dst = src[1];
    dst[1] = src[2];
    dst[2] = src[3];
    dst[3] = src[4];
    dst[4] = src[5];
    dst[5] = src[6];
    dst[6] = src[7];
    dst[7] = src[8];
    dst[8] = src[9];
    dst[9] = src[10];
    iVar3 = 0x12;
    do {
        *(unsigned int*)((char*)dst + 0x28 + (0x12 - iVar3) * 4) = *(unsigned int*)((char*)src + 0x2c + (0x12 - iVar3) * 4);
        iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
    param_2 = *(short*)((char*)src + 0x74);
    ((float*)dst)[0x1c] = (float)param_2;
    param_2 = *(short*)((char*)src + 0x76);
    ((float*)dst)[0x1d] = (float)param_2;
    return;
}

extern double gTypedDraft_8a34f0;                // 0x8a34f0
extern double gTypedDraft_8a34f8;                // 0x8a34f8
extern double gTypedDraft_8a3500;                // 0x8a3500
extern float gTypedDraft_8a2444;                 // 0x8a2444
extern float gTypedDraft_8a24c8;                 // 0x8a24c8
void DeleteClumpAssociationsByFlags(RwObject* clump, int flags); // 0x4e0730

// 0x45fb50
void Func_45fb50(CPed* ped, unsigned short* param_2) {
    unsigned char* b = (unsigned char*)param_2;
    unsigned int uVar10 = param_2[0];
    unsigned int uVar8;
    RwObject* iVar11;
    CAnimBlendAssociation* piVar9;

    if (uVar10 <= 3) {
        iVar11 = ped->m_rwObject;
        uVar8 = ped->m_animGroup;
    } else {
        uVar8 = b[4];
        iVar11 = ped->m_rwObject;
        if (gAnimAssocGroups[uVar8].block == 0 || gAnimAssocGroups[uVar8].block->isLoaded == 0) {
            uVar10 = 0;
            uVar8 = 0;
        }
    }
    piVar9 = CAnimManager::BlendAnimation(((void*)iVar11), (int)uVar8, (int)uVar10, 100.0f);
    piVar9->SetCurrentTime((float)(b[2] * gTypedDraft_8a3500));
    piVar9->speed = (float)(b[3] * gTypedDraft_8a34f8);
    piVar9->SetBlend(1.0f, 1.0f);
    piVar9->callback = 0;
    if (b[10] != 0 && param_2[3] != 0) {
        unsigned short w2 = param_2[3];
        float A = (float)(b[8] * gTypedDraft_8a3500);
        float B = (float)(b[9] * gTypedDraft_8a34f8);
        float C = (float)(b[10] * gTypedDraft_8a34f0);
        bool go = true;
        if (w2 <= 3) {
            uVar10 = ped->m_animGroup;
        } else {
            uVar10 = b[11];
            if (gAnimAssocGroups[uVar10].numAssocs < 1) go = false;
        }
        if (go) {
            piVar9 = CAnimManager::BlendAnimation(ped->m_rwObject, (int)uVar10, (int)w2, 100.0f);
            if (piVar9 != 0) {
                piVar9->SetCurrentTime(A);
                piVar9->speed = B;
                piVar9->SetBlend(C, 1.0f);
                piVar9->callback = 0;
            }
        }
    }
    DeleteClumpAssociationsByFlags(ped->m_rwObject, 0x10);
    unsigned short uVar6b = param_2[6];
    if (uVar6b != 0) {
        float A2 = (float)(b[14] * gTypedDraft_8a3500);
        float B2 = (float)(b[15] * gTypedDraft_8a34f8);
        float C2 = (float)(b[16] * gTypedDraft_8a34f0);
        if (0.0f < C2 && uVar6b != 3) {
            unsigned int idx = b[17];
            CAnimBlock* entry = gAnimAssocGroups[idx].block;
            if (entry != 0 && entry->isLoaded != 0) {
                piVar9 = CAnimManager::BlendAnimation(ped->m_rwObject, (int)idx, (int)uVar6b, 1000.0f);
                piVar9->SetCurrentTime(A2);
                piVar9->speed = B2;
                piVar9->blendAmount = C2;
                piVar9->blendDelta = 0.0f;
            }
        }
    }
}

// 0x462910
unsigned int* CPlayerInfo::Func_462910(const CPlayerInfo* src) {
    unsigned int* param_1 = (unsigned int*)this;
    const unsigned int* param_2 = (const unsigned int*)src;
    unsigned int* puVar1;
    int iVar2;

    *param_1 = *param_2;
    m_PlayerData.Func_460b10(param_2 + 1);
    param_1[0x2c] = param_2[0x2c];
    param_1[0x2d] = param_2[0x2d];
    param_1[0x2e] = param_2[0x2e];
    param_1[0x2f] = param_2[0x2f];
    param_1[0x30] = param_2[0x30];
    param_1[0x31] = param_2[0x31];
    param_1[0x32] = param_2[0x32];
    param_1[0x33] = param_2[0x33];
    param_1[0x34] = param_2[0x34];
    *(char*)((intptr_t)param_1 + 0xd4) = (char)param_2[0x35];
    *(unsigned char*)((intptr_t)param_1 + 0xd5) = *(unsigned char*)((intptr_t)param_2 + 0xd5);
    param_1[0x36] = param_2[0x36];
    *(char*)((intptr_t)param_1 + 0xdc) = (char)param_2[0x37];
    *(unsigned char*)((intptr_t)param_1 + 0xdd) = *(unsigned char*)((intptr_t)param_2 + 0xdd);
    *(unsigned char*)((intptr_t)param_1 + 0xde) = *(unsigned char*)((intptr_t)param_2 + 0xde);
    *(unsigned char*)((intptr_t)param_1 + 0xdf) = *(unsigned char*)((intptr_t)param_2 + 0xdf);
    param_1[0x38] = param_2[0x38];
    param_1[0x39] = param_2[0x39];
    param_1[0x3a] = param_2[0x3a];
    param_1[0x3b] = param_2[0x3b];
    param_1[0x3c] = param_2[0x3c];
    param_1[0x3d] = param_2[0x3d];
    param_1[0x3e] = param_2[0x3e];
    param_1[0x3f] = param_2[0x3f];
    param_1[0x40] = param_2[0x40];
    param_1[0x41] = param_2[0x41];
    param_1[0x42] = param_2[0x42];
    param_1[0x43] = param_2[0x43];
    param_1[0x44] = param_2[0x44];
    param_1[0x45] = param_2[0x45];
    param_1[0x46] = param_2[0x46];
    param_1[0x47] = param_2[0x47];
    param_1[0x48] = param_2[0x48];
    param_1[0x49] = param_2[0x49];
    param_1[0x4a] = param_2[0x4a];
    param_1[0x4b] = param_2[0x4b];
    *(short*)((intptr_t)param_1 + 0x130) = (short)param_2[0x4c];
    param_1[0x4d] = param_2[0x4d];
    param_1[0x4e] = param_2[0x4e];
    param_1[0x4f] = param_2[0x4f];
    param_1[0x50] = param_2[0x50];
    *(short*)((intptr_t)param_1 + 0x144) = (short)param_2[0x51];
    *(unsigned char*)((intptr_t)param_1 + 0x146) = *(unsigned char*)((intptr_t)param_2 + 0x146);
    param_1[0x52] = param_2[0x52];
    *(char*)((intptr_t)param_1 + 0x14c) = (char)param_2[0x53];
    *(unsigned char*)((intptr_t)param_1 + 0x14d) = *(unsigned char*)((intptr_t)param_2 + 0x14d);
    *(unsigned char*)((intptr_t)param_1 + 0x14e) = *(unsigned char*)((intptr_t)param_2 + 0x14e);
    *(unsigned char*)((intptr_t)param_1 + 0x14f) = *(unsigned char*)((intptr_t)param_2 + 0x14f);
    *(char*)((intptr_t)param_1 + 0x150) = (char)param_2[0x54];
    *(unsigned char*)((intptr_t)param_1 + 0x151) = *(unsigned char*)((intptr_t)param_2 + 0x151);
    *(unsigned char*)((intptr_t)param_1 + 0x152) = *(unsigned char*)((intptr_t)param_2 + 0x152);
    *(unsigned char*)((intptr_t)param_1 + 0x153) = *(unsigned char*)((intptr_t)param_2 + 0x153);
    *(char*)((intptr_t)param_1 + 0x154) = (char)param_2[0x55];
    *(unsigned short*)((intptr_t)param_1 + 0x156) = *(unsigned short*)((intptr_t)param_2 + 0x156);
    param_1[0x56] = param_2[0x56];
    param_1[0x57] = param_2[0x57];
    param_1[0x58] = param_2[0x58];
    puVar1 = param_1 + 0x59;
    iVar2 = 0x20;
    do {
        *(unsigned char*)puVar1 = *(unsigned char*)(((intptr_t)param_2 - (intptr_t)param_1) + (intptr_t)puVar1);
        puVar1 = (unsigned int*)((intptr_t)puVar1 + 1);
        iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
    param_1[0x61] = param_2[0x61];
    *(char*)((intptr_t)param_1 + 0x188) = (char)param_2[0x62];
    param_1[99] = param_2[99];
    return param_1;
}

// Record size by type; inlined into Func_461a70 in the original.
static __forceinline unsigned int ReplaySize_460eb0(unsigned char t) {
    switch (t) {
        case 0: return 0x4;
        case 6: return 0x4;
        case 8: return 0x4;
        case 0xd: return 0x4;
        case 0xe: return 0x4;
        case 1: return 0x34;
        case 4: return 0x34;
        case 2: return 0x38;
        case 0xf: return 0x38;
        case 0x10: return 0x38;
        case 0x11: return 0x3c;
        case 0x12: return 0x4c;
        case 3: return 0x8;
        case 7: return 0x8;
        case 9: return 0x8;
        case 5: return 0x5c;
        case 0xa: return 0x1c;
        case 0xc: return 0x10;
        case 0xb: return 0x14;
        case 0x13: return 0x78;
    }
    return 0;
}

// 0x460eb0
unsigned int Func_460eb0(unsigned char param_1) {
    return ReplaySize_460eb0(param_1);
}

// 0x461eb0
void Func_461eb0(unsigned int* param_1) {
    CVector* out = (CVector*)param_1;
    CVector v = {0.0f, 0.0f, 0.0f};
    *out = v;
    char* p = g_9f7548_462;
    int i = 0;
    do {
        if (g_9f7540_462[i]) {
            int off = 0;
            unsigned char t = *p;
            while (t != 0) {
                if (t == 5) {
                    out->x = *(float*)(p + off + 0x4c);
                    out->y = *(float*)(p + off + 0x50);
                    out->z = *(float*)(p + off + 0x54);
                    return;
                }
                off += ReplaySize_460eb0(t);
                t = p[off];
            }
        }
        p += 100000;
        i++;
    } while (p < g_9f7548_462 + 8 * 100000); // the buffer ends at gReplayMode (0xabaa48)
}

// ---- Drafted functions (29) ----

// Externs for drafted functions
extern float g_c007c4_45f;          // 0xc007c4
extern float g_c007c8_45f;          // 0xc007c8
extern float g_c007c4_45f;        // 0xc007c4
extern float g_c007c8_45f;        // 0xc007c8
extern char g_c007b9_45f;           // 0xc007b9
extern int g_9f7054_45f[];          // 0x9f7054
extern char g_9f74b7_45f;           // 0x9f74b7
extern float g_9f7050_45f;          // 0x9f7050
extern float g_9f704c_45f;          // 0x9f704c
extern float g_9f7048_45f;          // 0x9f7048
extern float g_9f74f4_45f;          // 0x9f74f4
extern float g_9f74f0_45f;          // 0x9f74f0
extern float g_9f74ec_45f;          // 0x9f74ec
extern float g_bfcd50_45f[3];       // 0xbfcd50
extern CMatrix gCamMatrix_bfcdbc;   // 0xbfcdbc
extern char g_9f74ac_45f;           // 0x9f74ac
extern char g_9f7045_45f;           // 0x9f7045
extern char g_9f7046_45f;           // 0x9f7046
extern float g_9f74a0_45f;          // 0x9f74a0
extern float g_9f74a4_45f;          // 0x9f74a4
extern float g_9f74a8_45f;          // 0x9f74a8
extern unsigned int* g_9f74c4_45f;  // 0x9f74c4
extern CPlayerInfo g_abaa60_45f; // 0xabaa60 the replay's saved copy of gPlayerInfos[0]
extern float g_c0fd58_45f;          // 0xc0fd58
extern float g_c0fd50_45f;          // 0xc0fd50
extern int g_c0fd60_45f;            // 0xc0fd60
extern float g_c0fd4c_45f;          // 0xc0fd4c
extern int g_c0fd68_45f;            // 0xc0fd68
extern int g_c0fd70_45f;            // 0xc0fd70
extern int g_c0fd64_45f;            // 0xc0fd64
extern float g_9f7500_45f;          // 0x9f7500
extern unsigned int g_9f751c_45f;   // 0x9f751c
extern float g_9f74fc_45f;          // 0x9f74fc
extern unsigned int g_9f7510_45f;   // 0x9f7510
extern float g_9f74f8_45f;          // 0x9f74f8
extern unsigned int g_9f7524_45f;   // 0x9f7524
extern unsigned int g_9f7518_45f;   // 0x9f7518
extern unsigned int g_9f7520_45f;   // 0x9f7520
extern unsigned int g_9f750c_45f;   // 0x9f750c
extern unsigned int g_9f7514_45f;   // 0x9f7514
extern unsigned int g_9f7508_45f;   // 0x9f7508
extern char g_9f74ae_45f;           // 0x9f74ae
extern char g_9f74af_45f;           // 0x9f74af
extern float g_9f74b0_45f;          // 0x9f74b0
extern short g_9f74b8_45f;          // 0x9f74b8
extern short g_9f74b4_45f;          // 0x9f74b4
extern unsigned int g_9f7440_45f[]; // 0x9f7440
extern float g_9f7498_45f;          // 0x9f7498
extern float g_9f7494_45f;          // 0x9f7494
extern float g_9f7490_45f;          // 0x9f7490
extern int g_bffbdc_45f;            // 0xbffbdc
extern int g_9f748c_45f;            // 0x9f748c
extern char g_8a1d6c_45f[];         // 0x8a1d6c

void Func_5b34c0(int a0, CAutomobile* a1, int a2);                                                                                   // 0x5b34c0
void WorldRemove(void* ent);                                                                                                // 0x57c480
void WorldAdd(void* ent);                                                                                                // 0x57c410
void SetUserFilesWorkDir();                                                                                                         // 0x548800
int FileOpenWrite(const char* name);                                                                                          // 0x5488b0
void FileWrite(int fd, const void* buf, int size);                                                                        // 0x548910
void FileClose(int fd);                                                                                                   // 0x548970
void SetWorkDir(const char* dir);                                                                                          // 0x548760
void RequestModel_408b00(int model, int flags);                                                                                     // 0x408b00
void LoadAllRequestedModels_40fc00(bool onlyPriority);                                                                                                 // 0x40fc00
void* Func_6009a0(int size, int poolIdx);                                                                                   // 0x6009a0
void Func_5bc1d0(CPed* ped, char a1);                                                                                     // 0x5bc1d0
CVector* CrossProduct(CVector* out, const CVector* a, const CVector* b);                                                                // 0x5b3220
void RwMatrixUpdate_8260c0(void* m);                                                                                                  // 0x8260c0
void* RwFrameUpdateObjects(void* frame);                                                                                               // 0x825120
void* RwFrameOrthoNormalize(void* frame);                                                                                               // 0x825980
bool ProcessLineOfSight(CVector* s, CVector* e, CColPoint* colPoint, CEntity** hit, bool b, bool v, bool p, bool o, bool d, bool a11, bool a12, bool a13); // 0x584a90
void RwCameraSetNearClipPlane(void* a0, float a1);                                                                                         // 0x8229e0
void CrtFree(void* p);                                                                                                  // 0x8534bd
void* Func_852ef2(unsigned int sz);                                                                                         // 0x852ef2
void SetTimeOfDay(int h, int m, int s);                                                                                      // 0x53b260
int extended(void* pos);                                                                                                 // 0x585c80
void LoadCollisionAroundCamera();                                                                                                         // 0x410790
void LoadScene_40fd60(float* pos);                                                                                              // 0x40fd60
void Func_74e1a0();                                                                                                         // 0x74e1a0
void Func_74e180();                                                                                                         // 0x74e180
void Func_75a5f0();                                                                                                         // 0x75a5f0
void Func_5b8ae0_v(CVector centre, float radius); // 0x5b8ae0 (the position by value: the call copies the CVector as the original does)
void Func_5b8ae0(float a0, float a1, float a2, float a3);                                                                   // 0x5b8ae0
void ClearSkidmarks();                               // 0x74c940
void Func_775fc0_445();                                    // 0x775fc0
void InitFxRecords_769590();                                    // 0x769590
void Func_734ac0();                                       // 0x734ac0
void Func_734230(float a0);           // 0x734230

// Forward declarations for internal drafted functions
void Func_4610f0(int param_1, float param_2, int* param_3);
int Func_461500(int param_1, char param_2, int param_3);
void Func_4616c0();
void Func_461940();
void Func_461a70();
int Func_461bd0();
void Func_461ff0();
__declspec(noinline) bool Func_462670(unsigned int param_1);
__declspec(noinline) bool Func_462780(unsigned int param_1);
void Func_463580();
void Func_4637d0();
void Func_463850();
void Func_463a40();
unsigned int Func_463c50(int* param_1, float param_2, unsigned int* param_3);

// 0x45f3e0
void Func_45f3e0(unsigned char param_1) {
    CVehicle* veh = gPlayerInfos[gPlayerIndex].m_pRemoteVehicle;
    if ((char)veh->m_nCreatedBy == 2) {
        veh->SetVehicleCreatedBy(1);
        // the original re-reads the player's vehicle after the call
        veh = gPlayerInfos[gPlayerIndex].m_pRemoteVehicle;
        int idx = (int)((char*)veh - ((char*)gVehiclePool->objects)) / 0xa18;
        MissionCleanUp.Remove((unsigned int)(unsigned char)((unsigned char*)gVehiclePool->flags)[idx] + idx * 0x100, 1);
    }
    veh = gPlayerInfos[gPlayerIndex].m_pRemoteVehicle;
    *(unsigned char*)((char*)veh + 0x428) &= 0xf7;
    gPlayerInfos[gPlayerIndex].m_nTimeOfRemoteVehicleExplosion = gTimeMs;
    gPlayerInfos[gPlayerIndex].m_bAfterRemoteVehicleExplosion = 1;
    gPlayerInfos[gPlayerIndex].m_bCreateRemoteVehicleExplosion = (char)param_1;
    gPlayerInfos[gPlayerIndex].m_bFadeAfterRemoteVehicleExplosion = 1;
}

// 0x45f500
void __stdcall Func_45f500(unsigned int* param_1) {
    param_1[0] = g_c007c4_45f;
    param_1[1] = g_c007c8_45f;
}

// 0x460120
void tReplayVehicleBlock::ExtractVehicleUpdateData(CAutomobile* v, float a1) {
    if (!v)
        return;

    CMatrix m1;
    matrix.Decompress(&m1);
    CMatrix m2(*v->m_matrix);
    m2.Func_45f4a0(1.0f - a1);
    m1.Func_45f4a0(a1);
    m2.Func_5b1250(&m1);
    v->m_matrix->Func_5b1e10(&m2);

    float noTurn[3] = {0.0f, 0.0f, 0.0f}; // the inlined CPhysical::SetTurnSpeed(0, 0, 0) (copied through a local)
    memcpy(v->m_turnSpeed, noTurn, sizeof noTurn);
    v->m_fHealth = (float)((unsigned int)health * 4);
    v->m_gasPedal = (float)gasPedal / 100.0f;

    if (v->m_nVehicleType == 0)
        Func_5b34c0(panels, v, 1);

    float moveScale = 1.0f / 8000.0f;
    float speed[3] = {(float)(int)vecMoveSpeed[0] * moveScale, (float)(int)vecMoveSpeed[1] * moveScale, (float)(int)vecMoveSpeed[2] * moveScale}; // the inlined SetMoveSpeed
    memcpy(v->m_moveSpeed, speed, sizeof speed);

    unsigned int flags = v->m_flags;
    unsigned int b2f = physicalFlags;
    flags ^= ((b2f << 6) ^ flags) & 0x80u;
    flags ^= ((b2f << 0x1c) ^ flags) & 0x40000000u;
    flags = ((b2f << 0x1c) ^ flags) & 0x7fffffffu ^ (b2f << 0x1c);
    v->m_flags = flags;

    float steer = 0.0f;
    if (v->m_modelIndex == 0x1b0)
        v->m_fDoomVerticalRotation = (float)(int)steerAngle / 40.764328f;
    else
        steer = (float)(int)steerAngle / 50.0f;
    v->m_steerAngle = steer;

    if (v->m_nVehicleType == 0) {
        for (int k = 0; k < 4; k++) {
            v->m_fWheelsSuspensionCompression[k] = (float)(int)wheelsSuspensionCompression[k] / 50.0f;
            v->m_wheelRotation[k] = (float)(int)this->wheelRotation[k] / 40.764328f;
        }
        v->m_doors[2].m_prevAngle = (float)(int)(signed char)angleDoorLF / 20.222929f;
        v->m_doors[3].m_prevAngle = (float)(int)(signed char)angleDoorRF / 20.222929f;
        v->m_doors[2].m_angVel = v->m_doors[2].m_prevAngle;
        v->m_doors[3].m_angVel = v->m_doors[3].m_prevAngle;
        if (angleDoorLF != 0)
            v->m_damageManager.m_aDoorsStatus[2] = 1;
        if (angleDoorRF != 0)
            v->m_damageManager.m_aDoorsStatus[3] = 1;
        for (int d = 0; d < 6; d++) {
            if ((doorStatus & (1 << d)) && v->m_damageManager.GetDoorStatus(d) != 4) {
                v->m_damageManager.SetDoorStatus(d, 4);
                v->SetDoorDamage(d, 1);
            }
        }
    }

    if ((v->m_vehicleLowerFlagBytes[1] & 2) == 0)
        v->m_vehicleFlagBytes[0] |= 0x10;
    else
        v->m_vehicleFlagBytes[0] &= 0xef;

    if (v->m_nVehicleType == 0)
        v->m_NumDriveWheelsOnGround = 4;

    v->m_areaCode = (char)gCurrArea;
    WorldRemove(v);
    WorldAdd(v);
    v->m_physicalFlags ^= ((b2f << 0x1d) ^ v->m_physicalFlags) & 0x20000000u;
}

// 0x4605f0
void tReplayBikeBlock::MakeBikeUpdateData(CBike* v, int index) {
    type = 0xf;
    StoreVehicle(v, index);
    animLean = (char)(int)(CallVfunc_bc_462((CVehicle*)v)->z * 50.0);
    steerAngle = (char)(int)(CallVfunc_bc_462((CVehicle*)v)->y * 50.0);
}

// 0x460650
void tReplayBikeBlock::ExtractBikeUpdateData(CBike* v, float interp) {
    ExtractVehicleUpdateData((CAutomobile*)v, interp);
    float y = (float)(int)steerAngle / 50.0f;
    CallVfunc_bc_462((CVehicle*)v)->y = y;
    float z = (float)(int)animLean / 50.0f;
    CallVfunc_bc_462((CVehicle*)v)->z = z;
    v->m_bLeanMatrixCalculated = 0;
    v->CalculateLeanMatrix();
}

// 0x4606d0
void tReplayBmxBlock::MakeBmxUpdateData(CBike* v, int index) {
    type = 2;
    StoreVehicle(v, index);
    animLean = (char)(int)(CallVfunc_bc_462((CVehicle*)v)->z * 50.0);
    steerAngle = (char)(int)(CallVfunc_bc_462((CVehicle*)v)->y * 50.0);
}

// 0x460730
void tReplayBmxBlock::ExtractBmxUpdateData(CBike* v, float interp) {
    ExtractVehicleUpdateData((CAutomobile*)v, interp);
    float y = (float)(int)steerAngle / 50.0f;
    CallVfunc_bc_462((CVehicle*)v)->y = y;
    float z = (float)(int)animLean / 50.0f;
    CallVfunc_bc_462((CVehicle*)v)->z = z;
    v->m_bLeanMatrixCalculated = 0;
    v->CalculateLeanMatrix();
}

// 0x4609b0
void Func_4609b0() {
    SetUserFilesWorkDir();
    int fd = FileOpenWrite("replay.rep");
    if (fd >= 0) {
        FileWrite(fd, "GtaSA29", 8);
        int i = 0;
        while (i < 8 && gReplayBufferState_9f7540[i] != 2)
            i++;
        int idx = (i + 1) % 8;
        while (gReplayBufferState_9f7540[idx] != 2 && gReplayBufferState_9f7540[idx] != 1)
            idx = (idx + 1) % 8;
        FileWrite(fd, g_9f7548_462 + idx * 100000, 100000);
        while (gReplayBufferState_9f7540[idx] != 2) {
            idx = (idx + 1) % 8;
            FileWrite(fd, g_9f7548_462 + idx * 100000, 100000);
        }
        FileClose(fd);
    }
    SetWorkDir(g_8a1d6c_45f);
}

// 0x4610f0
void Func_4610f0(int param_1, float param_2, int* param_3) {
    tReplayPedUpdateBlock* rec = (tReplayPedUpdateBlock*)(param_3[1] + param_3[0]);
    if (param_1 != 0) {
        CPed* p = (CPed*)param_1;
        float heading = (float)((int)rec->heading * 0.024531250819563866);
        p->m_fCurrentRotation = heading;
        p->m_fAimingRotation = heading;

        CMatrix m1;
        rec->matrix.Decompress(&m1);
        CMatrix m2(*p->m_matrix);
        m2.Func_45f4a0(1.0f - param_2);
        m1.Func_45f4a0(param_2);
        m2.Func_5b1250(&m1);
        p->m_matrix->Func_5b1e10(&m2);

        CVehicle** vehRef = &p->m_pVehicle;
        if (rec->vehicleIndex == 0) {
            p->m_nPedFlags &= ~0x100u;
            if (*vehRef != 0)
                (*vehRef)->CleanUpOldReference((CEntity**)vehRef);
            *vehRef = 0;
        } else {
            if (*vehRef != 0)
                (*vehRef)->CleanUpOldReference((CEntity**)vehRef);
            int slot = g_9f7054_45f[rec->vehicleIndex];
            CVehicle* veh = (!(((unsigned char*)gVehiclePool->flags)[slot] & 0x80)) ? (CVehicle*)(((char*)gVehiclePool->objects) + slot * 0xa18) : 0;
            *vehRef = veh;
            if (veh != 0) {
                veh->RegisterReference((CEntity**)vehRef);
                if (rec->vehicleIndex == 0)
                    p->m_nPedFlags &= ~0x100u;
                else
                    p->m_nPedFlags |= 0x100u;
            }
        }

        if ((int)(short)rec->animGroup != p->m_animGroup) {
            p->m_animGroup = (int)(short)rec->animGroup;
            if (p == (CPed*)FindPlayerPed(-1))
                ((CPlayerPed*)p)->UpdatePlayerInfo();
        }

        unsigned int flags = p->m_flags;
        unsigned int b31 = ((unsigned char*)rec)[0x31];
        flags ^= ((b31 << 7) ^ flags) & 0x80u;
        flags ^= ((b31 << 0x1d) ^ flags) & 0x40000000u;
        flags = ((b31 << 0x1d) ^ flags) & 0x7fffffffu ^ (b31 << 0x1d);
        p->m_flags = flags;

        p->m_fContactSurfaceBrightness = (float)rec->contactSurfaceBrightness / 100.0f;
        Func_45fb50(p, (unsigned short*)rec->animState);
        p->RemoveWeaponModel(-1);
        if (rec->weaponModel != -1) {
            int wmodel = rec->weaponModel;
            if (gStreamingInfo[wmodel].loadState == 1)
                p->AddWeaponModel(wmodel);
            else
                RequestModel_408b00(wmodel, 0);
        }
        p->m_areaCode = (char)gCurrArea;
        WorldRemove(p);
        WorldAdd(p);
    }
    *param_3 += 0x34;
}

// 0x461410
void tReplayTrainBlock::ExtractTrainUpdateData(int param_2, float param_3) {
    char* v = (char*)param_2;
    ((tReplayVehicleBlock*)this)->ExtractVehicleUpdateData((CAutomobile*)param_2, param_3);
    *(float*)(v + 0x5a4) = this->trainSpeed;
    *(float*)(v + 0x5a8) = this->currentRailDistance;
    *(float*)(v + 0x5ac) = this->length;
    v[0x5c0] = trackId;
    if (this->prevCarriageRef != 0) {
        int* ref = (int*)(v + 0x5d0);
        if (*ref != 0)
            ((CEntity*)(intptr_t)*ref)->CleanUpOldReference((CEntity**)ref);
        int slot = g_9f7054_45f[this->prevCarriageRef];
        int veh = (!(((unsigned char*)gVehiclePool->flags)[slot] & 0x80)) ? (intptr_t)(((char*)gVehiclePool->objects) + slot * 0xa18) : 0;
        *ref = veh;
        if (veh != 0)
            ((CEntity*)(intptr_t)veh)->RegisterReference((CEntity**)ref);
    }
    if ((this->nextCarriageRef) != 0) {
        int* ref = (int*)(v + 0x5d4);
        if (*ref != 0)
            ((CEntity*)(intptr_t)*ref)->CleanUpOldReference((CEntity**)ref);
        int slot = g_9f7054_45f[(this->nextCarriageRef)];
        int veh = (!(((unsigned char*)gVehiclePool->flags)[slot] & 0x80)) ? (intptr_t)(((char*)gVehiclePool->objects) + slot * 0xa18) : 0;
        *ref = veh;
        if (veh != 0)
            ((CEntity*)(intptr_t)veh)->RegisterReference((CEntity**)ref);
    }
}

// 0x461500
int Func_461500(int param_1, char param_2, int param_3) {
    char* rec = (char*)param_1;
    int slot = g_9f7210[(unsigned char)rec[1]];
    if (slot < 0 || (!(((unsigned char*)gPedPool->flags)[slot] & 0x80) && ((char*)gPedPool->objects) + slot * 0x7c4 != 0))
        return 0;

    if (rec[4] == 0 && param_2 != 0) {
        RequestModel_408b00(*(short*)(rec + 2), 0);
        LoadAllRequestedModels_40fc00(false);
    }
    if (gStreamingInfo[*(short*)(rec + 2)].loadState != 1) {
        RequestModel_408b00(*(short*)(rec + 2), 0);
        return 0;
    }

    CPed* ped = 0;
    if (rec[4] == 0) {
        ped = (CPed*)new (g_9f7210[(unsigned char)rec[1]] << 8) CPlayerPed(0, 1);
        Func_460e30(((unsigned int*)ped->m_playerData->m_pPedClothesDesc), param_3);
        Func_5bc1d0(ped, 1);
    } else {
        if (param_2 != 0)
            return 0;
        ped = (CPed*)new (g_9f7210[(unsigned char)rec[1]] << 8) CCivilianPed((unsigned char)rec[4], *(short*)(rec + 2));
    }

    ped->field_478 |= 0x200000u;
    ped->m_typeStatus = (ped->m_typeStatus & 7) | 8;
    ((CMatrix*)(void*)ped->m_matrix)->SetUnity();
    ped->SetCharCreatedBy(3);
    WorldRemove(((char*)ped));
    WorldAdd(((char*)ped));
    return (intptr_t)(char*)ped;
}

// 0x4616c0
void Func_4616c0() {
    RwFrame* frame = g_bfcd9c->object.object.parent;
    if (g_9f74b7_45f == 1) {
        gCamMatrix_bfcdbc.pos.x = g_9f7050_45f;
        gCamMatrix_bfcdbc.pos.y = g_9f704c_45f;
        gCamMatrix_bfcdbc.pos.z = g_9f7048_45f + 15.0f;
        gCamMatrix_bfcdbc.up.x = 0.0f;
        gCamMatrix_bfcdbc.up.y = 0.0f;
        gCamMatrix_bfcdbc.up.z = -1.0f;
        gCamMatrix_bfcdbc.at.x = 0.0f;
        gCamMatrix_bfcdbc.at.y = 1.0f;
        gCamMatrix_bfcdbc.at.z = 0.0f;
        gCamMatrix_bfcdbc.right.x = 1.0f;
        gCamMatrix_bfcdbc.right.y = 0.0f;
        gCamMatrix_bfcdbc.right.z = 0.0f;
    } else if (g_9f74b7_45f == 2) {
        gCamMatrix_bfcdbc.pos.x = g_9f74f4_45f;
        gCamMatrix_bfcdbc.pos.y = g_9f74f0_45f;
        gCamMatrix_bfcdbc.pos.z = g_9f74ec_45f;
        CVector fwd;
        fwd.x = g_9f7050_45f - g_9f74f4_45f;
        fwd.y = g_9f704c_45f - g_9f74f0_45f;
        fwd.z = g_9f7048_45f - g_9f74ec_45f;
        fwd.Normalise();
        CVector up = {0.0f, 0.0f, 1.0f};
        CVector right, tmp;
        float* r = (float*)CrossProduct(&tmp, &up, &fwd);
        right.x = r[0];
        right.y = r[1];
        right.z = r[2];
        right.Normalise();
        float* u = (float*)CrossProduct(&tmp, &fwd, &right);
        up.x = u[0];
        up.y = u[1];
        up.z = u[2];
        up.Normalise();
        gCamMatrix_bfcdbc.up.x = fwd.x;
        gCamMatrix_bfcdbc.up.y = fwd.y;
        gCamMatrix_bfcdbc.up.z = fwd.z;
        gCamMatrix_bfcdbc.at.x = up.x;
        gCamMatrix_bfcdbc.at.y = up.y;
        gCamMatrix_bfcdbc.at.z = up.z;
        gCamMatrix_bfcdbc.right.x = right.x;
        gCamMatrix_bfcdbc.right.y = right.y;
        gCamMatrix_bfcdbc.right.z = right.z;
    }
    if (g_9f74b7_45f == 1 || g_9f74b7_45f == 2) {
        frame->modelling.pos.x = gCamMatrix_bfcdbc.pos.x;
        frame->modelling.pos.y = gCamMatrix_bfcdbc.pos.y;
        frame->modelling.pos.z = gCamMatrix_bfcdbc.pos.z;
        frame->modelling.at.x = gCamMatrix_bfcdbc.up.x;
        frame->modelling.at.y = gCamMatrix_bfcdbc.up.y;
        frame->modelling.at.z = gCamMatrix_bfcdbc.up.z;
        frame->modelling.up.x = gCamMatrix_bfcdbc.at.x;
        frame->modelling.up.y = gCamMatrix_bfcdbc.at.y;
        frame->modelling.up.z = gCamMatrix_bfcdbc.at.z;
        frame->modelling.right.x = gCamMatrix_bfcdbc.right.x;
        frame->modelling.right.y = gCamMatrix_bfcdbc.right.y;
        frame->modelling.right.z = gCamMatrix_bfcdbc.right.z;
    }
    float* camPos = ((int)(intptr_t)gCamera.m_matrix) ? (float*)(((int)(intptr_t)gCamera.m_matrix) + 0x30) : ((float*)gCamera.m_placement.GetPos());
    g_bfcd50_45f[0] = camPos[0];
    g_bfcd50_45f[1] = camPos[1];
    g_bfcd50_45f[2] = camPos[2];
    gCamera.CalculateDerivedValues(false, true);
    RwMatrixUpdate_8260c0(&frame->modelling);
    RwFrameUpdateObjects(frame);
    RwFrameOrthoNormalize(frame);
}

// 0x461940
void Func_461940() {
    ObjectPool<CPed>* peds = gPedPool;
    ObjectPool<CVehiclePoolSlot>* vehs = gVehiclePool;
    for (int i = vehs->size; i;) {
        i--;
        if (!(((unsigned char*)vehs->flags)[i] & 0x80)) {
            char* v = ((char*)vehs->objects) + i * 0xa18;
            if (v)
                WorldRemove(v);
        }
    }
    for (int i = peds->size; i;) {
        i--;
        if (!(((unsigned char*)peds->flags)[i] & 0x80)) {
            char* p = ((char*)peds->objects) + i * 0x7c4;
            if (p) {
                WorldRemove(p);
                if (*(int*)(p + 0x134) != 0)
                    gRealTimeShadows.ReturnRealTimeShadow(*(int*)(p + 0x134));
            }
        }
    }
}

// 0x461a70
void Func_461a70() {
    for (int i = 0; i < 8; i++) {
        if (gReplayBufferState_9f7540[i] != 0) {
            char* buf = g_9f7548_462 + i * 100000;
            int off = 0;
            while (buf[off] != 0) {
                char* rec = buf + off;
                unsigned char type = *(unsigned char*)rec;
                switch (type) {
                    case 1:
                        RequestModel_408b00(*(short*)(buf + off + 0x1a), 0);
                        break;
                    case 2:
                        RequestModel_408b00(*(short*)(buf + off + 0x1a), 0);
                        break;
                    case 3:
                        RequestModel_408b00(*(short*)(buf + off + 2), 0);
                        break;
                }
                off += (int)ReplaySize_460eb0(*(unsigned char*)rec);
            }
        }
    }
    LoadAllRequestedModels_40fc00(false);
}

// 0x461bd0
int Func_461bd0() {
    CPed* playerPed = 0;
    for (int i = 0; i < 8; i++) {
        int idx = ((unsigned char)g_9f7530_462 + i) % 8;
        if (gReplayBufferState_9f7540[idx] != 0) {
            char* buf = g_9f7548_462 + idx * 100000;
            int off = 0;
            while (buf[off] != 0) {
                char type = buf[off];
                if (type == 3) {
                    if (playerPed == 0)
                        playerPed = (CPed*)Func_461500((intptr_t)(buf + off), 1, (intptr_t)(buf + off + 8));
                } else if (type == 4 && playerPed != 0) {
                    int slot = g_9f7210[(unsigned char)buf[off + 1]];
                    if (slot >= 0) {
                        int ped = (!(((unsigned char*)gPedPool->flags)[slot] & 0x80)) ? (intptr_t)(((char*)gPedPool->objects) + slot * 0x7c4) : 0;
                        if (ped == (intptr_t)playerPed) {
                            int cursor[2] = {off, (intptr_t)buf};
                            Func_4610f0(ped, 1.0f, cursor);
                            return (intptr_t)playerPed;
                        }
                    }
                }
                off += (int)Func_460eb0((unsigned char)type);
            }
        }
    }
    return 0;
}

static __forceinline float Clamp461(float x) { return x < 15.0 ? (x > 2.0f ? x : 2.0f) : 15.0f; }
static __forceinline float ABS461(float x) { return x >= 0.0f ? x : -x; }

// 0x461ff0
void Func_461ff0() {
    if (g_9f74ac_45f != 0) {
        CPad::GetPad(0);
        float dx = g_c007c4_45f * 0.005f;
        CPad::GetPad(0);
        float dy = g_c007c8_45f * 0.005f;
        if (ABS461(dx) > 0.001f || ABS461(dy) > 0.001f) {
            if (g_9f749c_462 == 0) {
                float* camPos = ((int)(intptr_t)gCamera.m_matrix) ? (float*)(((int)(intptr_t)gCamera.m_matrix) + 0x30) : ((float*)gCamera.m_placement.GetPos());
                CVector ppos;
                CVector* pp = FindPlayerCoors_560ce0(&ppos, -1);
                CVector d;
                d.x = pp->x - camPos[0];
                d.y = pp->y - camPos[1];
                d.z = pp->z - camPos[2];
                float dist = (float)sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
                g_9f74a0_45f = dist;
                g_9f74a0_45f = Clamp461(g_9f74a0_45f);
                CVector ppos2, ppos3;
                g_9f74a8_45f = (float)atan2(camPos[1] - FindPlayerCoors_560ce0(&ppos2, -1)->y, camPos[0] - FindPlayerCoors_560ce0(&ppos3, -1)->x);
            }
            g_9f749c_462 = 0x3c;
        }
        if (g_9f7045_45f == 0) {
            if (g_9f749c_462 != 0) {
                g_9f74a8_45f += dx;
                g_9f749c_462--;
                CPad::GetPad(0);
                if (gMouseCur.lmb != 0 && (CPad::GetPad(0), g_c007b9_45f != 0)) {
                    g_9f74a0_45f += dy * 2.0f;
                    if (g_9f74a0_45f >= 15.0f)
                        g_9f74a0_45f = 15.0f;
                    else if (g_9f74a0_45f <= 2.0f)
                        g_9f74a0_45f = 2.0f;
                } else {
                    g_9f74a4_45f += dy;
                    if (g_9f74a4_45f < -0.5f)
                        g_9f74a4_45f = -0.5f;
                    if (g_9f74a4_45f > 1.0f)
                        g_9f74a4_45f = 1.0f;
                }
                RwFrame* frame = g_bfcd9c->object.object.parent;
                CVector offs;
                float cElev = (float)cos(g_9f74a4_45f);
                offs.x = (float)sin(g_9f74a8_45f) * g_9f74a0_45f * cElev;
                offs.y = (float)cos(g_9f74a8_45f) * g_9f74a0_45f * cElev;
                offs.z = (float)sin(g_9f74a4_45f) * g_9f74a0_45f;
                CVector cam = offs;
                float target[3] = {g_9f7050_45f, g_9f704c_45f, g_9f7048_45f};
                cam.x = target[0] + offs.x;
                cam.y = target[1] + offs.y;
                cam.z = target[2] + offs.z;
                CColPoint hit;
                int hitEnt = 0;
                if (ProcessLineOfSight(&offs, &cam, &hit, (CEntity**)&hitEnt, 1, 0, 0, 0, 0, 1, 1, 0)) {
                    CVector d = {g_9f7050_45f - hit.point.x, g_9f704c_45f - hit.point.y, g_9f7048_45f - hit.point.z};
                    d.Normalise();
                    cam.x = hit.point.x + d.x * 0.3f;
                    cam.y = hit.point.y + d.y * 0.3f;
                    cam.z = hit.point.z + d.z * 0.3f;
                }
                CVector fwd = {g_9f7050_45f - cam.x, g_9f704c_45f - cam.y, g_9f7048_45f - cam.z};
                fwd.Normalise();
                CVector up = {0.0f, 0.0f, 1.0f};
                CVector right, tmp;
                float* r = (float*)CrossProduct(&tmp, &up, &fwd);
                right.x = r[0];
                right.y = r[1];
                right.z = r[2];
                right.Normalise();
                float* u = (float*)CrossProduct(&tmp, &fwd, &right);
                up.x = u[0];
                up.y = u[1];
                up.z = u[2];
                up.Normalise();
                gCamMatrix_bfcdbc.pos.x = cam.x;
                gCamMatrix_bfcdbc.pos.y = cam.y;
                gCamMatrix_bfcdbc.pos.z = cam.z;
                gCamMatrix_bfcdbc.up.x = fwd.x;
                gCamMatrix_bfcdbc.up.y = fwd.y;
                gCamMatrix_bfcdbc.up.z = fwd.z;
                gCamMatrix_bfcdbc.at.x = up.x;
                gCamMatrix_bfcdbc.at.y = up.y;
                gCamMatrix_bfcdbc.at.z = up.z;
                gCamMatrix_bfcdbc.right.x = right.x;
                gCamMatrix_bfcdbc.right.y = right.y;
                gCamMatrix_bfcdbc.right.z = right.z;
                frame->modelling.pos.x = gCamMatrix_bfcdbc.pos.x;
                frame->modelling.pos.y = gCamMatrix_bfcdbc.pos.y;
                frame->modelling.pos.z = gCamMatrix_bfcdbc.pos.z;
                frame->modelling.at.x = gCamMatrix_bfcdbc.up.x;
                frame->modelling.at.y = gCamMatrix_bfcdbc.up.y;
                frame->modelling.at.z = gCamMatrix_bfcdbc.up.z;
                frame->modelling.up.x = gCamMatrix_bfcdbc.at.x;
                frame->modelling.up.y = gCamMatrix_bfcdbc.at.y;
                frame->modelling.up.z = gCamMatrix_bfcdbc.at.z;
                frame->modelling.right.x = gCamMatrix_bfcdbc.right.x;
                frame->modelling.right.y = gCamMatrix_bfcdbc.right.y;
                frame->modelling.right.z = gCamMatrix_bfcdbc.right.z;
                gCamera.CalculateDerivedValues(false, true);
                RwMatrixUpdate_8260c0(&frame->modelling);
                RwFrameUpdateObjects(frame);
                RwFrameOrthoNormalize(frame);
            }
        } else {
            g_9f749c_462 = 0;
        }
    }
    RwCameraSetNearClipPlane(gRwCamera, 70.0f);
    if (g_9f749c_462 != 0) {
        CPed* p = (CPed*)((char*)FindPlayerPed(-1));
        if (((char*)p))
            p->m_flags |= 0x80u;
        CVehicle* v = (CVehicle*)((char*)FindPlayerVehicle(-1, false));
        if (((char*)v))
            v->m_flags |= 0x80u;
    }
}

// 0x462670
bool Func_462670(unsigned int param_1) {
    for (int i = 0; i < 8; i++) {
        if (gReplayBufferState_9f7540[i] != 0) {
            unsigned char* buf = (unsigned char*)(g_9f7548_462 + i * 100000);
            int off = 0;
            while (buf[off] != 0) {
                if (buf[off] == 3 && buf[off + 1] == param_1)
                    return 1;
                off += (int)Func_460eb0(buf[off]);
            }
        }
    }
    return 0;
}

// 0x462780
bool Func_462780(unsigned int param_1) {
    for (int i = 0; i < 8; i++) {
        if (gReplayBufferState_9f7540[i] != 0) {
            unsigned char* buf = (unsigned char*)(g_9f7548_462 + i * 100000);
            int off = 0;
            while (buf[off] != 0) {
                unsigned char type = buf[off];
                switch (type) {
                    case 1:
                    case 2:
                    case 0xf:
                    case 0x10:
                    case 0x11:
                    case 0x12:
                        if (buf[off + 1] == param_1)
                            return 1;
                        break;
                    case 4:
                        if (buf[off + 3] != 0 && (unsigned int)(buf[off + 3] - 1) == param_1)
                            return 1;
                        break;
                }
                off += (int)ReplaySize_460eb0(type);
            }
        }
    }
    return 0;
}

// 0x462d80
void Func_462d80() {
    g_9f7538_462[g_9f7534_462] = 0;
    gReplayBufferState_9f7540[(unsigned char)g_9f753c_462] = 1;
    g_9f753c_462 = (char)(((unsigned char)g_9f753c_462 + 1) % 8);
    gReplayBufferState_9f7540[(unsigned char)g_9f753c_462] = 2;
    g_9f7538_462 = g_9f7548_462 + (unsigned char)g_9f753c_462 * 100000;
    g_9f7534_462 = 0;
    g_9f7538_462[0] = 0;
    Func_4619f0();
}

// 0x4634c0
void Func_4634c0() {
    if (gReplayMode == 1)
        return;
    ObjectPool<CPed>* peds = gPedPool;
    memset(g_9f7540_462, 0, 8); // all 8 bytes, as in Func_462c70
    g_9f7534_462 = 0;
    g_9f753c_462 = 0;
    g_9f7538_462 = g_9f7548_462;
    g_9f7540_462[0] = 2;
    g_9f7548_462[0] = 0;
    for (int i = peds->size; i;) {
        i--;
        if (!(((unsigned char*)peds->flags)[i] & 0x80)) {
            char* p = ((char*)peds->objects) + i * 0x7c4;
            if (p)
                *(unsigned int*)(p + 0x470) &= ~0x2000u;
        }
    }
    ObjectPool<CVehiclePoolSlot>* vehs = gVehiclePool;
    for (int i = vehs->size; i;) {
        i--;
        if (!(((unsigned char*)vehs->flags)[i] & 0x80)) {
            char* v = ((char*)vehs->objects) + i * 0xa18;
            if (v)
                v[0x42b] &= ~4;
        }
    }
}

// 0x463580
void Func_463580() {
    for (int i = 0; i < gPedPool->size; i++) {
        if (!(((unsigned char*)gPedPool->flags)[i] & 0x80)) {
            char* p = ((char*)gPedPool->objects) + i * 0x7c4;
            if (p) {
                if ((*(unsigned int*)(p + 0x478) & 0x200000u) != 0) {
                    void* intel = *(void**)(p + 0x480);
                    if (intel != 0)
                        ((CPlayerPedData*)intel)->ClearIntelligence();
                    WorldRemove(p);
                    ((void(__thiscall*)(void*, int))(*(void***)p)[0])(p, 1);
                } else {
                    WorldAdd(p);
                }
            }
        }
    }
    for (int i = 0; i < gVehiclePool->size; i++) {
        if (!(((unsigned char*)gVehiclePool->flags)[i] & 0x80)) {
            char* v = ((char*)gVehiclePool->objects) + i * 0xa18;
            if (v) {
                if ((*(unsigned char*)(v + 0x42f) & 8) != 0) {
                    WorldRemove(v);
                    ((void(__thiscall*)(void*, int))(*(void***)v)[0])(v, 1);
                } else {
                    WorldAdd(v);
                }
            }
        }
    }
    memcpy(&gCamera, g_9f74c4_45f, 0x35e * 4);
    CrtFree(g_9f74c4_45f);
    g_9f74c4_45f = 0;
    gPlayerInfos[0].Func_462910(&g_abaa60_45f);
    g_c0fd58_45f = g_9f7500_45f;
    gPrevTimeInMs = g_9f751c_45f;
    g_c0fd50_45f = g_9f74fc_45f;
    g_c0fd60_45f = g_9f7510_45f;
    g_c0fd4c_45f = g_9f74f8_45f;
    gTimeMs = g_9f7524_45f;
    g_9f74ae_45f++;
    g_c0fd68_45f = g_9f7518_45f;
    g_c0fd70_45f = g_9f7520_45f;
    gTime2 = g_9f750c_45f;
    g_c0fd64_45f = g_9f7514_45f;
    g_abaa60_45f.m_PlayerData.m_pWanted = 0;
    g_abaa60_45f.m_PlayerData.m_pPedClothesDesc = 0;
    g_abaa60_45f.m_PlayerData.m_pArrestingCop = 0;
    g_abaa60_45f.m_pSkinTexture = 0;
    gFrameCounter = g_9f7508_45f;
    SetTimeOfDay(g_9f74af_45f, g_9f74ae_45f, 0);
    gInterp = g_9f74b0_45f;
    gOldWeather = g_9f74b8_45f;
    gNewWeather = g_9f74b4_45f;
    gCurrArea = (unsigned char)g_9f7046_45f;
    gPopulationCounts[0] = (unsigned int)g_9f7054_45f[0];
    for (int k = 0; k < 4; k++) {
        gPopulationCounts[1 + k] = g_9f7440_45f[k];
        gPopulationCounts[16 + k] = g_9f7440_45f[15 + k];
    }
}

// 0x4637d0
void Func_4637d0() {
    for (int i = 0; i < 0x8c; i++)
        g_9f7210[i] = -1;
    int dst = 0;
    int slot = 0;
    for (int off = 0; off < 0x43f30; off += 0x7c4, slot++) {
        if ((((unsigned char*)gPedPool->flags)[slot] & 0x80) || ((char*)gPedPool->objects) + off == 0) {
            while (!Func_462670(dst)) {
                dst++;
                if (dst >= 0x8c)
                    return;
            }
            g_9f7210[dst] = slot;
            dst++;
            if (dst >= 0x8c)
                return;
        }
    }
}

// 0x463850
void Func_463850() {
    int dst = 0;
    for (int i = 0; i < 0x6e; i++)
        g_9f7058[i] = -1;
    int slot = 0;
    int off = 0;
    do {
        if ((((unsigned char*)gVehiclePool->flags)[slot] & 0x80) || (intptr_t)((char*)gVehiclePool->objects) + off == 0) {
            while (!Func_462780(dst)) {
                dst++;
                if (dst >= 0x6e)
                    return;
            }
            g_9f7058[dst] = slot;
            dst++;
            if (dst >= 0x6e)
                return;
        }
        off += 0xa18;
        slot++;
    } while (off < 0x45650);
}

// 0x463900
void Func_463900() {
    if (gReplayMode != 1)
        return;
    Func_463580();
    gReplayMode = 0;
    if (g_9f7047_462 != 0) {
        float pos[3] = {g_9f7498_45f, g_9f7494_45f, g_9f7490_45f};
        g_bffbdc_45f = extended(pos);
        LoadCollisionAroundCamera();
        LoadScene_40fd60((float*)pos);
    }
    g_9f7047_462 = 0;
    if (g_9f74ad_462 != 0) {
        Func_462c70();
        Func_4619f0();
    }
    gCamera.RestoreWithJumpCut(0, 0, 0);
    gCamera.Fade(0.0f, 0);
    gCamera.ProcessFade();
    gCamera.Fade(1.0f, 1);
    g_bff250.CreateAllFxSystems();
    AudioEngine.SetEffectsMasterVolume(g_c33987_45f);
    AudioEngine.SetMusicMasterVolume(g_c33988_45f);
    if ((char*)FindPlayerVehicle(-1, false) && (((FindPlayerVehicle(-1, false))->m_typeStatus & 0xf8) != 0x28)) {
        ((CVehicle*)(char*)FindPlayerVehicle(-1, false))->GetVehicleAudio().TurnOnRadioForVehicle();
        AudioEngine.RetuneRadio((unsigned char)g_9f748c_45f);
    }
}

// 0x463a40
void Func_463a40() {
    g_9f74c4_45f = (unsigned int*)Func_852ef2(0xd78);
    memcpy(g_9f74c4_45f, &gCamera, 0x35e * 4);
    g_abaa60_45f.Func_462910(&gPlayerInfos[0]);
    g_9f7500_45f = g_c0fd58_45f;
    gPlayerInfos[0].m_PlayerData.m_pWanted = 0;
    gPlayerInfos[0].m_PlayerData.m_pPedClothesDesc = 0;
    g_9f74fc_45f = g_c0fd50_45f;
    gPlayerInfos[0].m_PlayerData.m_pArrestingCop = 0;
    gPlayerInfos[0].m_pSkinTexture = 0;
    g_9f74f8_45f = g_c0fd4c_45f;
    gPlayerInfos[0].m_PlayerData.m_nMeleeWeaponAnimReferenced = 0;
    gPlayerInfos[0].m_PlayerData.m_nMeleeWeaponAnimReferencedExtra = 0;
    g_9f74b0_45f = gInterp;
    g_9f7524_45f = gTimeMs;
    g_9f7520_45f = g_c0fd70_45f;
    g_9f751c_45f = gPrevTimeInMs;
    g_9f7518_45f = g_c0fd68_45f;
    g_9f7514_45f = g_c0fd64_45f;
    g_9f7510_45f = g_c0fd60_45f;
    g_9f750c_45f = gTime2;
    g_9f7508_45f = gFrameCounter;
    g_9f74af_45f = gClockHours;
    g_9f74ae_45f = gClockMinutes;
    g_9f74b8_45f = gOldWeather;
    g_9f74b4_45f = gNewWeather;
    // copied in the original's order (high end, middle, low end)
    g_9f7440_45f[18] = gPopulationCounts[19];
    g_9f7440_45f[17] = gPopulationCounts[18];
    g_9f7440_45f[16] = gPopulationCounts[17];
    g_9f7440_45f[15] = gPopulationCounts[16];
    g_9f7440_45f[4] = gPopulationCounts[5];
    g_9f7440_45f[5] = gPopulationCounts[6];
    g_9f7440_45f[6] = gPopulationCounts[7];
    g_9f7440_45f[7] = gPopulationCounts[8];
    g_9f7440_45f[8] = gPopulationCounts[9];
    g_9f7440_45f[9] = gPopulationCounts[10];
    g_9f7440_45f[10] = gPopulationCounts[11];
    g_9f7440_45f[11] = gPopulationCounts[12];
    g_9f7440_45f[12] = gPopulationCounts[13];
    g_9f7440_45f[13] = gPopulationCounts[14];
    g_9f7440_45f[14] = gPopulationCounts[15];
    g_9f7440_45f[3] = gPopulationCounts[4];
    g_9f7440_45f[2] = gPopulationCounts[3];
    g_9f7440_45f[1] = gPopulationCounts[2];
    g_9f7440_45f[0] = gPopulationCounts[1];
    g_9f7054_45f[0] = (int)gPopulationCounts[0];
}

// 0x463c50
unsigned int Func_463c50(int* param_1, float param_2, unsigned int* param_3) {
    Func_74e1a0();
    for (;;) {
        tReplayTrainBlock* rec = (tReplayTrainBlock*)((char*)(param_1[0] + param_1[1]));
        char type = (char)rec->type;
        if (type == 8) {
            param_1[0] += 4;
            Func_4616c0();
            return 0;
        }
        switch (type) {
            case 0: {
                unsigned char bufIdx = *(unsigned char*)(param_1 + 2);
                if (gReplayBufferState_9f7540[bufIdx] == 2) {
                    Func_463900();
                    return 1;
                }
                bufIdx = (unsigned char)((bufIdx + 1) % 8);
                *(unsigned char*)(param_1 + 2) = bufIdx;
                param_1[0] = 0;
                param_1[1] = (intptr_t)(g_9f7548_462 + bufIdx * 100000);
                break;
            }
            case 1: {
                int slot = g_9f7058[(unsigned char)(char)rec->poolRef];
                if ((((unsigned char*)gVehiclePool->flags)[slot] & 0x80) || ((char*)gVehiclePool->objects) + slot * 0xa18 == 0) {
                    short model = rec->modelId;
                    if (gStreamingInfo[model].loadState != 1) {
                        RequestModel_408b00(model, 0);
                    } else {
                        CVehicle* v = 0;
                        switch ((char)rec->vehicleSubType) {
                            case 0: {
                                v = (CVehicle*)new (slot << 8) CAutomobile(model, 2, true);
                                break;
                            }
                            case 1: {
                                v = (CVehicle*)new (slot << 8) CMonsterTruck(model, 2);
                                break;
                            }
                            case 2: {
                                v = (CVehicle*)new (slot << 8) CQuadBike(model, 2);
                                break;
                            }
                            case 5: {
                                v = (CVehicle*)new (slot << 8) CBoat(model, 2);
                                break;
                            }
                            case 6: {
                                v = (CVehicle*)new (slot << 8) CTrain(model, 2);
                                break;
                            }
                            case 0xb: {
                                v = (CVehicle*)new (slot << 8) CTrailer(model, 2);
                                break;
                            }
                        }
                        if (v) {
                            v->m_vehicleLowerFlagBytes[3] |= 8;
                            v->m_flags &= ~1u;
                            v->m_typeStatus = (v->m_typeStatus & 7) | 8;
                            (&rec->matrix)->Decompress((CMatrix*)(void*)v->m_matrix);
                            ((char*)v)[0x434] = (char)rec->primaryColor;
                            ((char*)v)[0x435] = (char)rec->secondaryColor;
                            if (v->m_nVehicleSubType == 5)
                                *(unsigned char*)((char*)v + 0x5ac) &= 0xfb;
                            WorldAdd(((char*)v));
                        }
                    }
                }
                slot = g_9f7058[(unsigned char)(char)rec->poolRef];
                if (!(((unsigned char*)gVehiclePool->flags)[slot] & 0x80) && ((char*)gVehiclePool->objects) + slot * 0xa18 != 0) {
                    char* v = ((char*)gVehiclePool->objects) + slot * 0xa18;
                    ((tReplayVehicleBlock*)((char*)rec))->ExtractVehicleUpdateData((CAutomobile*)v, param_2);
                }
                param_1[0] += 0x34;
                break;
            }
            case 2: {
                int slot = g_9f7058[(unsigned char)(char)rec->poolRef];
                if ((((unsigned char*)gVehiclePool->flags)[slot] & 0x80) || ((char*)gVehiclePool->objects) + slot * 0xa18 == 0) {
                    short model = rec->modelId;
                    if (gStreamingInfo[model].loadState == 1) {
                        CBike* v = new (slot << 8) CBike(model, 2);
                        if (v) {
                            v->m_vehicleLowerFlagBytes[3] |= 8;
                            v->m_flags &= ~1u;
                            v->m_typeStatus = (v->m_typeStatus & 7) | 8;
                            (&rec->matrix)->Decompress((CMatrix*)(void*)v->m_matrix);
                            ((char*)v)[0x434] = (char)rec->primaryColor;
                            ((char*)v)[0x435] = (char)rec->secondaryColor;
                            WorldAdd(((char*)v));
                        }
                    } else {
                        RequestModel_408b00(model, 0);
                    }
                }
                slot = g_9f7058[(unsigned char)(char)rec->poolRef];
                if (!(((unsigned char*)gVehiclePool->flags)[slot] & 0x80) && ((char*)gVehiclePool->objects) + slot * 0xa18 != 0) {
                    char* v = ((char*)gVehiclePool->objects) + slot * 0xa18;
                    ((tReplayBmxBlock*)rec)->ExtractBmxUpdateData((CBike*)v, param_2);
                }
                param_1[0] += 0x38;
                break;
            }
            case 3:
                Func_461500((intptr_t)((char*)rec), 0, 0);
                param_1[0] += 8;
                break;
            case 4: {
                int slot = g_9f7210[(unsigned char)(char)rec->poolRef];
                if (slot < 0) {
                    param_1[0] += 0x34;
                } else {
                    int ped = (!(((unsigned char*)gPedPool->flags)[slot] & 0x80)) ? (intptr_t)(((char*)gPedPool->objects) + slot * 0x7c4) : 0;
                    Func_4610f0(ped, param_2, param_1);
                }
                break;
            }
            case 5: {
                float inv = 1.0f - param_2;
                float* camRows = &gCamMatrix_bfcdbc.right.x;
                for (int k = 0; k < 4; k++) {
                    camRows[k * 4 + 0] *= inv;
                    camRows[k * 4 + 1] *= inv;
                    camRows[k * 4 + 2] *= inv;
                }
                tReplayCameraFrameBlock* cr = (tReplayCameraFrameBlock*)rec;
                CMatrix m(cr->matrix);
                for (int k = 0; k < 4; k++) {
                    ((float*)&m)[k * 4 + 0] *= param_2;
                    ((float*)&m)[k * 4 + 1] *= param_2;
                    ((float*)&m)[k * 4 + 2] *= param_2;
                }
                gCamMatrix_bfcdbc.Func_5b1250(&m);
                RwFrame* frame = g_bfcd9c->object.object.parent;
                frame->modelling.pos.x = gCamMatrix_bfcdbc.pos.x;
                frame->modelling.pos.y = gCamMatrix_bfcdbc.pos.y;
                frame->modelling.pos.z = gCamMatrix_bfcdbc.pos.z;
                frame->modelling.at.x = gCamMatrix_bfcdbc.up.x;
                frame->modelling.at.y = gCamMatrix_bfcdbc.up.y;
                frame->modelling.at.z = gCamMatrix_bfcdbc.up.z;
                frame->modelling.up.x = gCamMatrix_bfcdbc.at.x;
                frame->modelling.up.y = gCamMatrix_bfcdbc.at.y;
                frame->modelling.up.z = gCamMatrix_bfcdbc.at.z;
                frame->modelling.right.x = gCamMatrix_bfcdbc.right.x;
                frame->modelling.right.y = gCamMatrix_bfcdbc.right.y;
                frame->modelling.right.z = gCamMatrix_bfcdbc.right.z;
                g_9f7050_45f = g_9f7050_45f * inv + cr->playerX * param_2;
                g_9f704c_45f = g_9f704c_45f * inv + cr->playerY * param_2;
                g_9f7048_45f = g_9f7048_45f * inv + cr->playerZ * param_2;
                g_9f7045_45f = cr->remoteVehicle != 0;
                gUnderWaterness = cr->underwaterness;
                param_1[0] += 0x5c;
                break;
            }
            case 6:
                SetTimeOfDay(((char)rec->poolRef), ((char)rec->health), 0);
                param_1[0] += 4;
                break;
            case 7:
                gOldWeather = (unsigned char)(char)rec->poolRef;
                gNewWeather = (unsigned char)(char)rec->health;
                gInterp = ((tReplayWeatherBlock*)rec)->interp;
                param_1[0] += 8;
                break;
            case 9:
                if (param_3)
                    *param_3 = ((tReplayTimeMsBlock*)rec)->timeMs;
                gTimeMs = ((tReplayTimeMsBlock*)rec)->timeMs;
                param_1[0] += 8;
                break;
            case 10: {
                unsigned int idx = (unsigned char)(char)rec->gasPedal;
                gBulletTraces[idx].m_bExists = true;
                gBulletTraces[idx].m_vecStart = (&rec->matrix.pos)[0];
                gBulletTraces[idx].m_vecEnd = (&rec->matrix.pos)[1];
                param_1[0] += 0x1c;
                break;
            }
            case 0xc:
                g_bfc4a4_462 = ((tReplayCameraBlock*)rec)->field_4;
                g_bfc574 = ((tReplayCameraBlock*)rec)->field_8;
                g_ce94e9 = ((char*)rec)[0xd] & 1;
                g_ce94ea = ((unsigned char)((char*)rec)[0xd] >> 1) & 1;
                gCurrArea = (unsigned char)((char*)rec)[0xc];
                param_1[0] += 0x10;
                break;
            case 0xd: {
                int slot = g_9f7058[((tReplayRemoveBlock*)rec)->index];
                if (slot >= 0 && !(((unsigned char*)gVehiclePool->flags)[slot] & 0x80)) {
                    char* v = ((char*)gVehiclePool->objects) + slot * 0xa18;
                    if (v) {
                        WorldRemove(v);
                        ((void(__thiscall*)(void*, int))(*(void***)v)[0])(v, 1);
                    }
                }
                param_1[0] += 4;
                break;
            }
            case 0xe: {
                int slot = g_9f7210[((tReplayRemoveBlock*)rec)->index];
                if (slot >= 0 && !(((unsigned char*)gPedPool->flags)[slot] & 0x80)) {
                    char* p = ((char*)gPedPool->objects) + slot * 0x7c4;
                    if (p) {
                        WorldRemove(p);
                        ((void(__thiscall*)(void*, int))(*(void***)p)[0])(p, 1);
                    }
                }
                param_1[0] += 4;
                break;
            }
            case 0xf: {
                int slot = g_9f7058[(unsigned char)(char)rec->poolRef];
                if ((((unsigned char*)gVehiclePool->flags)[slot] & 0x80) || ((char*)gVehiclePool->objects) + slot * 0xa18 == 0) {
                    short model = rec->modelId;
                    if (gStreamingInfo[model].loadState == 1) {
                        CBmx* v = new (slot << 8) CBmx(model, 2);
                        if (v) {
                            v->m_vehicleLowerFlagBytes[3] |= 8;
                            v->m_flags &= ~1u;
                            v->m_typeStatus = (v->m_typeStatus & 7) | 8;
                            (&rec->matrix)->Decompress((CMatrix*)(void*)v->m_matrix);
                            ((char*)v)[0x434] = (char)rec->primaryColor;
                            ((char*)v)[0x435] = (char)rec->secondaryColor;
                            WorldAdd(((char*)v));
                        }
                    } else {
                        RequestModel_408b00(model, 0);
                    }
                }
                slot = g_9f7058[(unsigned char)(char)rec->poolRef];
                if (!(((unsigned char*)gVehiclePool->flags)[slot] & 0x80) && ((char*)gVehiclePool->objects) + slot * 0xa18 != 0) {
                    char* v = ((char*)gVehiclePool->objects) + slot * 0xa18;
                    ((tReplayBikeBlock*)rec)->ExtractBikeUpdateData((CBike*)v, param_2);
                }
                param_1[0] += 0x38;
                break;
            }
            case 0x10: {
                int slot = g_9f7058[(unsigned char)(char)rec->poolRef];
                if ((((unsigned char*)gVehiclePool->flags)[slot] & 0x80) || ((char*)gVehiclePool->objects) + slot * 0xa18 == 0) {
                    short model = rec->modelId;
                    if (gStreamingInfo[model].loadState == 1) {
                        CHeli* v = new (slot << 8) CHeli(model, 2);
                        if (v) {
                            v->m_vehicleLowerFlagBytes[3] |= 8;
                            v->m_flags &= ~1u;
                            v->m_typeStatus = (v->m_typeStatus & 7) | 8;
                            (&rec->matrix)->Decompress((CMatrix*)(void*)v->m_matrix);
                            ((char*)v)[0x434] = (char)rec->primaryColor;
                            ((char*)v)[0x435] = (char)rec->secondaryColor;
                            WorldAdd(((char*)v));
                        }
                    } else {
                        RequestModel_408b00(model, 0);
                    }
                }
                slot = g_9f7058[(unsigned char)(char)rec->poolRef];
                if (!(((unsigned char*)gVehiclePool->flags)[slot] & 0x80) && ((char*)gVehiclePool->objects) + slot * 0xa18 != 0) {
                    CHeli* v = (CHeli*)(((char*)gVehiclePool->objects) + slot * 0xa18);
                    ((tReplayVehicleBlock*)((char*)rec))->ExtractVehicleUpdateData(v, param_2);
                    v->m_wheelSpeed[1] = rec->trainSpeed;
                }
                param_1[0] += 0x38;
                break;
            }
            case 0x11: {
                int slot = g_9f7058[(unsigned char)(char)rec->poolRef];
                if ((((unsigned char*)gVehiclePool->flags)[slot] & 0x80) || ((char*)gVehiclePool->objects) + slot * 0xa18 == 0) {
                    short model = rec->modelId;
                    if (gStreamingInfo[model].loadState == 1) {
                        CPlane* v = new (slot << 8) CPlane(model, 2);
                        if (v) {
                            v->m_vehicleLowerFlagBytes[3] |= 8;
                            v->m_flags &= ~1u;
                            v->m_typeStatus = (v->m_typeStatus & 7) | 8;
                            (&rec->matrix)->Decompress((CMatrix*)(void*)v->m_matrix);
                            ((char*)v)[0x434] = (char)rec->primaryColor;
                            ((char*)v)[0x435] = (char)rec->secondaryColor;
                            WorldAdd(((char*)v));
                        }
                    } else {
                        RequestModel_408b00(model, 0);
                    }
                }
                slot = g_9f7058[(unsigned char)(char)rec->poolRef];
                if (!(((unsigned char*)gVehiclePool->flags)[slot] & 0x80) && ((char*)gVehiclePool->objects) + slot * 0xa18 != 0) {
                    CPlane* v = (CPlane*)(((char*)gVehiclePool->objects) + slot * 0xa18);
                    ((tReplayVehicleBlock*)((char*)rec))->ExtractVehicleUpdateData(v, param_2);
                    v->field_9c8 = rec->currentRailDistance;
                    v->m_fPropSpeed = rec->trainSpeed;
                }
                param_1[0] += 0x3c;
                break;
            }
            case 0x12: {
                int slot = g_9f7058[(unsigned char)(char)rec->poolRef];
                if ((((unsigned char*)gVehiclePool->flags)[slot] & 0x80) || ((char*)gVehiclePool->objects) + slot * 0xa18 == 0) {
                    short model = rec->modelId;
                    if (gStreamingInfo[model].loadState == 1) {
                        CTrain* v = new (slot << 8) CTrain(model, 2);
                        if (v) {
                            v->m_vehicleLowerFlagBytes[3] |= 8;
                            v->m_flags &= ~1u;
                            v->m_typeStatus = (v->m_typeStatus & 7) | 8;
                            (&rec->matrix)->Decompress((CMatrix*)(void*)v->m_matrix);
                            ((char*)v)[0x434] = (char)rec->primaryColor;
                            ((char*)v)[0x435] = (char)rec->secondaryColor;
                            WorldAdd(((char*)v));
                        }
                    } else {
                        RequestModel_408b00(model, 0);
                    }
                }
                slot = g_9f7058[(unsigned char)(char)rec->poolRef];
                if (!(((unsigned char*)gVehiclePool->flags)[slot] & 0x80) && ((char*)gVehiclePool->objects) + slot * 0xa18 != 0) {
                    char* v = ((char*)gVehiclePool->objects) + slot * 0xa18;
                    ((tReplayTrainBlock*)((char*)rec))->ExtractTrainUpdateData((intptr_t)v, param_2);
                }
                param_1[0] += 0x4c;
                break;
            }
            case 0x13:
                param_1[0] += 0x78;
                break;
            default:
                break;
        }
    }
}

// 0x464970
void Func_464970(int a, float b, float c, float d, int e) {
    if (gReplayMode != 0)
        return;
    Func_74e180();
    Func_75a5f0();
    g_9f74f4_45f = b;
    g_9f74f0_45f = c;
    gReplayMode = 1;
    g_9f74ec_45f = d;
    g_9f74b7_45f = (char)a;
    g_9f74ad_462 = 0;
    g_9f74ac_45f = 1;
    g_9f749c_462 = 0;
    if ((char*)FindPlayerVehicle(-1, false) != 0) {
        g_9f748c_45f = AERadioTrackManager.GetCurrentRadioStationID();
        AudioEngine.StopRadio(0, 0);
    } else {
        g_9f748c_45f = 0;
    }
    g_9f7046_45f = (char)gCurrArea;
    int i = 0;
    while (i < 8 && gReplayBufferState_9f7540[i] != 2)
        i++;
    int idx = (i + 1) % 8;
    while (gReplayBufferState_9f7540[idx] != 2 && gReplayBufferState_9f7540[idx] != 1)
        idx = (idx + 1) % 8;
    CVector pos = {0.0f, 0.0f, 0.0f};
    unsigned char cur = (unsigned char)idx;
    g_9f7530_462 = cur;
    g_9f752c_462 = (intptr_t)(g_9f7548_462 + cur * 100000);
    g_9f7528_462 = 0;
    Func_5b8ae0_v(pos, 999999.9f);
    Func_463a40();
    Func_4637d0();
    Func_463850();
    Func_461940();
    ClearSkidmarks();
    Func_461a70();
    gPlayerInfos[0].m_ped = (CPlayerPed*)(intptr_t)Func_461bd0();
    if ((char)e == 0) {
        g_9f7047_462 = 1;
        g_9f7498_45f = (((int)(intptr_t)gCamera.m_matrix) ? (float*)(((int)(intptr_t)gCamera.m_matrix) + 0x30) : ((float*)gCamera.m_placement.GetPos()))[0];
        g_9f7494_45f = (((int)(intptr_t)gCamera.m_matrix) ? (float*)(((int)(intptr_t)gCamera.m_matrix) + 0x30) : ((float*)gCamera.m_placement.GetPos()))[1];
        float* camPos = ((int)(intptr_t)gCamera.m_matrix) ? (float*)(((int)(intptr_t)gCamera.m_matrix) + 0x30) : ((float*)gCamera.m_placement.GetPos());
        g_9f7490_45f = camPos[2];
        Func_461eb0((unsigned int*)&pos);
        g_bffbdc_45f = extended(&pos);
        LoadCollisionAroundCamera();
        LoadScene_40fd60((float*)&pos);
    } else {
        g_9f7047_462 = 0;
    }
    Func_775fc0_445();
    InitFxRecords_769590();
    Func_734ac0();
    g_bff250.DestroyAllFxSystems();
    gCamera.Func_5180a0();
    Func_734230(70.0f);
    gCamera.RestoreWithJumpCut(0, 0, 0);
    gCamera.Fade(0.0f, 0);
    gCamera.ProcessFade();
    gCamera.Fade(1.5f, 1);
}

// 0x464bd0
bool Func_464bd0(unsigned int param_1) {
    unsigned int t = 0;
    if (param_1 != 0) {
        do {
            if ((char)Func_463c50(&g_9f7528_462, 1.0f, &t) != 0)
                return 0;
        } while (t < param_1);
    }
    return 1;
}

// 0x464d40
void Func_464d40() {
    if ((char)Func_463c50(&g_9f7528_462, 1.0f, 0) != 0) {
        AudioEngine.SetEffectsMasterVolume(g_c33987_45f);
        AudioEngine.SetMusicMasterVolume(g_c33988_45f);
        return;
    }
    Func_461ff0();
    AudioEngine.SetEffectsMasterVolume(0);
    AudioEngine.SetMusicMasterVolume(0);
}
