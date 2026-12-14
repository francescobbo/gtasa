// Boundary: unproven: objmap low; CEntity flag setters, CPhysical flags, CEntryInfoNode and CColData helpers at 0x552e00-0x553130
#include "ColLine.h"
#include "Common.h"
#include "ShadowLights.h"
#include "ColourSet_577.h"
#include "RwFileFunctions.h"
#include "CColFileHeader.h"
#include "ColPoint.h"
#include "Maths.h"
#include "Rect.h"
#include "Pickups.h"
#include "Darkel.h"
#include "TheScriptsData.h"
#include "Sprite2d.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "AudioZones.h"
#include "RealTimeShadowManager.h"
#include "App.h"
#include "Text.h"
#include "Pad.h"
#include "AudioEngine.h"
#include "TaskManager.h"
#include "PedIntelligence.h"
#include "AudioEngine.h"
#include "Camera.h"
#include "Ped.h"
#include "Physical.h"
#include "Vehicle.h"
#include "PlayerPed.h"
#include "Automobile.h"
#include <new>
#include "Task.h"
#include "RGBA.h"
#include "PathFind.h"
#include "FxManager.h"
#include "BreakManager.h"
#include "InteriorMgr.h"
#include "ProcObjMan.h"
#include "WaterCreatureManager.h"
#include "Object.h"
#include "ColModel.h"
#include "ColData.h"
#include "Vector2D.h"
#include "Fire.h"
#include "VehicleModelInfo.h"
#include "EntryInfoNode.h"
#include "EntryInfoList.h"
#include "FireMgr.h"
#include "Vector.h"
#include "World.h"
#include "Fx.h"
#include "RpAtomic.h"
#include "ColData.h"
#include "DamageMgr.h"
#include "PedIntelligence.h"
#include "TaskManager.h"
#include "Pad.h"
#include "Cam.h"
#include "PtrVec.h"
#include "LoadMonitor.h"
#include <math.h>
#include <string.h>
#include <direct.h>
#include <stdio.h>
#include <ctype.h>
#include <windows.h>
#include <d3d9.h>
#include <dinput.h>
#include "RwGlobals.h"
#include "BaseModelInfo.h"
#include "StaticObjects.h"
#include "RwCamera.h"
#include "Timer.h"
#include "Zone.h"
#include "TimeInfo.h"
#include "IkMgr.h"
#include "MenuMgr.h"
#include "InterestingEvents.h"
#include "Im3DVertex.h"
#include "DataGlobalsC.h"
#include "OnscreenTimer.h"
#include "AEAudioGameState.h"
#include "List.h"
#include "Pools.h"
#include "PlayerInfo.h"
#include "PsGlobal.h"
#include "KeyboardState.h"
#include "MouseState.h"
#include "FileObjectInstance.h"
#include "ColPool.h"
#include "ControllerState.h"
#include "ControllerConfig.h"
#include "IKBone.h"
#include <vector>
#include "PtrListDouble.h"
#include "ControllerCameraDrafts.h"
#include "rw_api.h"
#include "TextFunctions.h"
#include "RwHelpers.h"
class CEntity;
class CPed;
extern float gLODDistance;                                   // 0xccef24
float Func_734240();                                   // 0x734240
extern float gAspectRatio;                                 // 0xccef30
int RsCameraBeginUpdate(RwCamera* cam);                    // 0x6372a0
void Sprite2dInitPerFrame();                                           // 0x756aa0
void Func_541b70();                                                    // 0x541b70
void Func_761290();                                                    // 0x761290
void ShowFrame(RwCamera* cam);                                           // 0x637290
extern int gScreenH;                                                   // 0xca3db4
void Func_7612a0();         // 0x7612a0
float Func_734240();         // 0x734240
void Sprite2dInitPerFrame(); // 0x756aa0
extern CAudioEngine AudioEngine;               // 0x93c998
int RsCameraBeginUpdate(RwCamera* cam);                    // 0x6372a0: begin frame
void Func_7612a0();                                    // 0x7612a0
void FontRender();                                     // 0x737b80
void Func_541b70();                                    // 0x541b70
void Func_761290();                                    // 0x761290
void ShowFrame(RwCamera* cam);                           // 0x637290: show raster
extern float gAspectRatio;                                 // 0xccef30: aspect ratio
extern int gScreenH;                                             // 0xca3db4
extern CAudioEngine AudioEngine;                          // 0x93c998
extern int gScreenH;                         // 0xca3db4
void FontRender();                        // 0x737b80
extern char gCutsceneRunning;               // 0xbd6f3d
extern float gTimeStep; // 0xc0fd50
extern float gTimeStep;        // 0xc0fd50
extern char gCutsceneRunning;            // 0xbd6f3d
extern int gScreenH;             // 0xca3db4
extern float gLODDistance;           // 0xccef24


struct RwRect;



// 0x552e30
int CColData::GetLineCount() {
    if (this->m_flags & 1)
        return 0;
    return this->m_nNoOfLines;
}

// 0x552eb0
void CMatrix::RotateByVector(const CVector* angles) {
    Rotate(angles->x, angles->y, angles->z);
}

// is the entity's status (+0x36 bits 3..7) 0, i.e. the player?
// 0x552ee0
bool CEntity::Func_552ee0() { return (m_typeStatus & 0xf8) ? false : true; }

// 0x552ef0
void CEntity::SetFlagBit1_552(unsigned char value) {
    m_flagBits.bit1 = value;
}

// 0x552f10
void CEntity::SetFlagBit3_552(unsigned char value) {
    m_flagBits.bit3 = value;
}

// 0x552f40
void CEntity::SetFlagBit4_552(unsigned char value) {
    m_flagBits.bit4 = value;
}

// 0x552f70
void CEntity::SetFlagBit6_552(unsigned char value) {
    m_flagBits.bit6 = value;
}

// 0x552f90
void CEntity::SetFlagBit12_552(unsigned char value) {
    m_flagBits.bit12 = value;
}

// the time step, at least 1e-5
// 0x552fc0
void SetTimeStep(float step) {
    if (step <= 0.00001f)
        step = 0.00001f;
    gTimeStep = step;
}

// 0x553000
void CEntryInfoList::FlushDetached_553000() { Flush(); }

// 0x553020
void CPhysical::SetElasticity_553020(float value) { m_elasticity = value; }

// 0x553030
unsigned CPhysical::GetPhysicalFlagBit23_553030() { return (m_physicalFlags >> 23) & 1; }

// 0x553040
void CPhysical::SetPhysicalFlagBit25_553040(unsigned char value) {
    m_physicalFlagBit25 = value;
}

// 0x5530c0
CEntryInfoNode::CEntryInfoNode(void* sectorValue, CPtrListDouble* listValue, CPtrNodeDouble* nodeValue) {
    sector = sectorValue;
    list = listValue;
    node = nodeValue;
}

// 0x553110
void CEntryInfoNode::SetSector(void* value) { sector = value; }

// 0x553120
void CEntryInfoNode::SetList(CPtrListDouble* value) { list = value; }

// 0x553130
void CEntryInfoNode::InsertAtHead(CEntryInfoNode** head) {
    prev = 0;
    next = *head;
    if (*head)
        (*head)->prev = this;
    *head = this;
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
// 0x552e00 target: ?Func_552e00@@YA?AUCVector@@PBU1@0@Z
// returns the result by value (hidden pointer in eax on return), arguments are pointers
CVector Func_552e00(const CVector* a, const CVector* b) {
    CVector r;
    r.x = a->x * b->x;
    r.y = a->y * b->y;
    r.z = a->z * b->z;
    return r;
}

// 0x552e40
CColLine* CColData::Func_552e40(int param_2) {
    return &this->m_pLines[param_2];
}

struct Obj_552e50 {
    char pad_0[0x10];
    CVector field_10; // +0x10
};

// 0x552e50
// Sets the CVector at +0x10 of an object whose class is not known: the function is not referenced anywhere in the
// exe (no call, no stored address), and many classes have a CVector there (CMatrix up, CColLine end, CColPoint
// normal). `this` is the first argument of a __fastcall function (ecx). A 64-bit build never runs it.
void __fastcall Func_552e50(Obj_552e50* self, int, float x, float y, float z) {
    CVector v;
    v.x = x;
    v.y = y;
    v.z = z;
    self->field_10 = v;
}

// The owners of these byte getters are unknown; only their accessed offsets
// are established. Keep their layout separate from Obj_552e50.
struct Obj_552e80 {
    char pad_0[0x20];
    char field_20;
    char field_21;
    char pad_22[2];
    char field_24;
};

// 0x552e80
char __fastcall Func_552e80(Obj_552e80* self, int) { return self->field_20; }

// 0x552e90
char __fastcall Func_552e90(Obj_552e80* self, int) { return self->field_21; }

// 0x552ea0
char __fastcall Func_552ea0(Obj_552e80* self, int) { return self->field_24; }
