// Boundary: unproven: objmap low confidence (run 0x70a21d-0x70ad60). CVehicle render, lighting and remap functions
// (dominant class), with four fragments the objmap places in this run: CTrailer::Func_70a950, the CRideAnimData
// and CAEVehicleAudioEntity destructors, and the free functions Func_70a810, Func_70a930, Func_70a9a0.
#include "Vehicle.h"
#include "Trailer.h"
#include "Transmission.h"
#include "Vector.h"
#include "VehicleModelInfo.h"
#include "ColModel.h"
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include "Pool.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "RwGlobals.h"
#include "BaseModelInfo.h"
#include "AESound.h"
#include "AEAudioEntity.h"
#include "DataGlobalsC.h"
#include "VehicleAnimGroup.h"
#include "DataGlobals.h"
#include "RideAnimData.h"

struct Obj_70a910 {
    char pad_0[0x2fa];
    short field_2fa[1]; // +0x2fa
};

// 0x70a910
// A short table at +0x2fa of an object whose class is not identified: the function is not referenced anywhere in the
// exe (no call, no stored address), and inside CVehicle +0x2fa is the middle of the audio entity's twin loop, so it is
// not a CTrailer method. `this` is the first argument of a __fastcall function (ecx). Obj_70a910 keeps the 32-bit
// offset; a 64-bit build never runs this function.
int __fastcall Func_70a910(Obj_70a910* self, int, short a0) { return self->field_2fa[a0]; }

// 0x70a950
bool CTrailer::Func_70a950() {
    if (field_9ec == -1000.0) {
        return true;
    }
    return false;
}

// 0x70a990
CRideAnimData::~CRideAnimData() {}

// 0x70ab00
void CVehicle::SetCollisionLighting(unsigned char a) {
    *(int*)m_anCollisionLighting = a * 0x1010101; // sic: the original stores the four lighting bytes as one dword
}
// +0x574..+0x577 from the bytes at +0x544 and +0x570
// 0x70ab20
void CVehicle::UpdateLightingFromStoredPolys() {
    // the original reads the low bytes of the two polys' lighting dwords and writes the four bytes one by one
    m_anCollisionLighting[0] = (unsigned char)m_FrontCollPoly.lighting;
    m_anCollisionLighting[1] = (unsigned char)m_FrontCollPoly.lighting;
    m_anCollisionLighting[2] = (unsigned char)m_RearCollPoly.lighting;
    m_anCollisionLighting[3] = (unsigned char)m_RearCollPoly.lighting;
}

extern float gFlt_943ff0; // 0x943ff0
// 0x70ab50
void CVehicle::UpdateFromWheels() {
    CPhysical* vehicle = this;
    const unsigned char* wheels = m_anCollisionLighting;
    float blend = gFlt_943ff0;
    double total = 0.0;
    for (int i = 3; i >= 0; --i) {
        double low = (wheels[i] & 0xf) * 0.5 / 15.0;
        double high = (wheels[i] >> 4) * 0.5 / 15.0;
        total += low * (1.0 - blend) + high * blend;
    }
    vehicle->m_fContactSurfaceBrightness = (float)(total * 0.25);
}

void RestoreVehicleMaterials(RwObject*);  // 0x4d2780

// 0x70acd0
void CVehicle::ResetAfterRender() {
    typedef int(__cdecl * RenderStateSet)(int, int);
    gRwEngineInstance->dOpenDevice.fpRenderStateSet(0x14, (void*)(intptr_t)2);
    CVehicle* vehicle = this;
    RestoreVehicleMaterials(vehicle->m_rwObject);
    if (vehicle->m_nVehicleType == 0)
        ((CAutomobile*)vehicle)->CustomCarPlate_AfterRenderingStop((CVehicleModelInfo*)gModelInfos[vehicle->m_modelIndex]);
}

void SetVehicleDirtLevel_5f1b40(CBaseModelInfo* model, int level); // 0x5f1b40

// 0x70ad10
void CVehicle::Render() {
    CVehicle* vehicle = this;
    int level = (unsigned char)vehicle->m_fDirtLevel & 0xf;
    SetVehicleDirtLevel_5f1b40(gModelInfos[vehicle->m_modelIndex], level);
    vehicle->CEntity::Render();
}

extern unsigned char gChosenExtras[2]; // 0xbc5b34 (the two chosen extras, see VehicleModelInfo.cpp)

// 0x70a930
void Func_70a930(unsigned char* param_1, unsigned char* param_2) {
    *param_1 = gChosenExtras[0];
    *param_2 = gChosenExtras[1];
    return;
}

void RemoveTxdRef_766090(int slot); // 0x766090

// 0x70aa10
void CVehicle::SetRemapTexDictionary(int param_2) {
    if (param_2 != this->m_nPreviousRemapTxd) {
        if (param_2 == -1) {
            this->m_pRemapTexture = 0;
            RemoveTxdRef_766090((int)this->m_nPreviousRemapTxd);
            this->m_nPreviousRemapTxd = (short)0xffff;
        }
        this->m_nRemapTxd = (short)param_2;
    }
    return;
}

// 0x70aa60
void CVehicle::SetRemap(int a) {
    if (a == -1) {
        short cur = this->m_nPreviousRemapTxd;
        if ((short)-1 == cur)
            return;
        this->m_pRemapTexture = 0;
        RemoveTxdRef_766090(cur);
        this->m_nPreviousRemapTxd = -1;
        this->m_nRemapTxd = -1;
        return;
    }
    CBaseModelInfo* info = gModelInfos[this->m_modelIndex];
    int want = ((CVehicleModelInfo*)info)->m_anRemapTxds[(short)a];
    int cur = this->m_nPreviousRemapTxd;
    if (want == cur)
        return;
    if (want == -1) {
        this->m_pRemapTexture = 0;
        RemoveTxdRef_766090(cur);
        this->m_nPreviousRemapTxd = (short)(this->m_modelIndex | want);
    }
    this->m_nRemapTxd = (short)want;
}


// 0x70a810
unsigned int Func_70a810(int param_1) {
    return gVehicleAnimGroups[param_1].flags >> 2 & 0xffffff01;
}

// 0x70a840
CAEVehicleAudioEntity::~CAEVehicleAudioEntity() {
    if (m_IsInitialised)
        Terminate();
}

// 0x70a8b0
int CVehicle::GetDirtLevel() {
    float v = this->m_fDirtLevel;
    long long r;
    unsigned int cw2;
    unsigned short cw;
    int outv;
#ifdef GTA_PORT
    (void)cw2; (void)cw;
    r = (long long)v; // rounding control 0xc00: truncate toward zero
    outv = (int)r & 0xf;
#else
    __asm {
        fld v
        fnstcw cw
        movzx eax, cw
        or eax, 0xc00
        mov cw2, eax
        fldcw cw2
        fistp r
        mov eax, dword ptr r
        and eax, 0xf
        mov outv, eax
        fldcw cw
    }
#endif
    return outv;
}

// 0x70a9a0
void Func_70a9a0() {
    for (CColModel* p = gColModel; (intptr_t)p < (intptr_t)(gColModel + 4); p++) { // signed compare: the original's
        if (p->m_pColData != 0)
            p->RemoveCollisionVolumes();
    }
}

// 0x70a9c0
int CVehicle::GetRemapIndex() {
    CVehicleModelInfo* m = (CVehicleModelInfo*)gModelInfos[m_modelIndex];
    int n = m->GetNumRemaps();
    int i = 0;
    if (n > 0) {
        do {
            if (m->m_anRemapTxds[i] == m_nPreviousRemapTxd)
                return i;
            i++;
            n = m->GetNumRemaps();
        } while (i < n);
    }
    return -1;
}
