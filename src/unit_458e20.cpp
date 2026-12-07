#include "Common.h"
#include "Maths.h"
#include "Object.h"
#include "rw_min.h"
#include "Pickups.h"
#include "VehicleRecording.h"
#include "ColLine.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "StreamingInfo_407.h"
#include "Weapon.h"
#include "DraftArg.h"
#include "Ped.h"
#include "PlayerPed.h"
#include "AudioEngine.h"
#include "Weapon.h"
#include "Vehicle.h"
#include "Bike.h"
#include "Text.h"
#include "Pad.h"
#include <new>
#include <math.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "HashSlotAccessors.h"
#include "EventGroup.h"
#include "events/EventClasses.h"
#include "PedIntelligence.h"
#include "Automobile.h"
#include "Heli.h"
#include "Plane.h"
#include "tasks/TaskSimpleClasses.h"
#include "Camera.h"
#include "Train.h"
#include "AEAudioPlatform.h"
#include "World.h"
#include "Darkel.h"
#include "RGBA.h"
#include "StaticObjects.h"
#include "BaseModelInfo.h"
#include "ColModel.h"
#include "Wanted.h"
#include "Timer.h"
#include "Im3DVertex.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "Pools.h"
#include "PlayerInfo.h"
#include "CWeaponModelInfo.h"
#include "rw_api.h"
extern void* gShadowTextures_cdb2f0[12]; // 0xcdb2f0
unsigned short gModel_93fe54 = 65535; // 0x93fe54
unsigned short gModel_93fe78 = 65535; // 0x93fe78
tPickupMessage ms_Messages[16]; // 0x9f0098
char gUseCarAI[16]; // 0x9f50c0
CPickup gPickups[620]; // 0x9f02d8
CPath gStreamingArray[475]; // 0x9f5280
unsigned short gModel_93fe44 = 65535; // 0x93fe44
unsigned short g_93fe4c = 65535; // 0x93fe4c
unsigned short gModel_93fe5c = 65535; // 0x93fe5c
unsigned short gModelId_93fe70 = 65535; // 0x93fe70
unsigned short gPickupModel = 65535; // 0x93fe74
unsigned short gModel_93ffdc = 65535; // 0x93ffdc
unsigned short ms_CollectedPickUpIndex; // 0x9f003c
unsigned short ms_NumMessages; // 0x9f0090
int gPlayBackStreamingIndex[16]; // 0x9f5070
char gPlaybackPaused[16]; // 0x9f50d0
char gPlaybackLooped[16]; // 0x9f50e0
char gPlaybackGoingOn[16]; // 0x9f50f0
float gPlaybackSpeed[16]; // 0x9f5100
float gPlaybackRunningTime[16]; // 0x9f5140
int gPlaybackBufferSize[16]; // 0x9f5180
unsigned gPlaybackIndex[16]; // 0x9f51c0
CVehicleStateEachFrame* gPlaybackBuffer[16]; // 0x9f5200
CVehicle* gVehicleForPlayback[16]; // 0x9f5240
int gNumPlayBackFiles; // 0x9f7030

// Unit 0x458e20-0x45f3e0 (split from unit_44ac20.cpp; start: low objmap boundary, after the path-node
// accessors): pickups (0x459b80..0x45b650), car recordings (0x45e5b0).
int ms_PickUpsCollected[20]; // 0x9f0040
char g_914870_458 = 10; // 0x914870
// 0x458e20
void CPickups::Init() {
    ms_NumMessages = 0;
    for (int i = 0; i < 620; i++) {
        gPickups[i].m_nPickupType = 0;
        gPickups[i].m_nReferenceIndex = 1;
        gPickups[i].m_pObject = 0;
    }
    for (int i = 0; i < 20; i++)
        ms_PickUpsCollected[i] = 0;
    ms_CollectedPickUpIndex = 0;
    g_914870_458 = 10;
}

extern int ms_PickUpsCollected[20];             // 0x9f0040
// the weapon type of a pickup model: 0x30 for 0x93fe48 / 0x93fe44, 0x2f for 0x93fe50 / 0x172, a weapon
// model's +0x24, else 0
// 0x458ec0
int CPickups::ModelForWeapon(int type) {
    return GetWeaponInfo_7771e0(type, 1)->model;
}

// 0x458ee0
int CPickups::WeaponForModel(int model) {
    if (model == gModel_93fe48)
        return 0x30;
    if (model == gModel_93fe50)
        return 0x2f;
    if (model == gModel_93fe44)
        return 0x30;
    if (model == 0x172)
        return 0x2f;
    if (model != -1) {
        CBaseModelInfo* mi = gModelInfos[model];
        if (mi->GetModelType() == 4)
            return ((CWeaponModelInfo*)mi)->m_weaponInfo;
    }
    return 0;
}

// clears the first entry equal to v
// 0x458f50
bool CPickups::IsPickUpPickedUp(int v) {
    for (unsigned i = 0; i < 20; i++)
        if (ms_PickUpsCollected[i] == v) {
            ms_PickUpsCollected[i] = 0;
            return true;
        }
    return false;
}

extern char g_bd6f3d;                           // 0xbd6f3d
bool Func_469de0();                             // 0x469de0
char Func_54d7c0();                             // 0x54d7c0
char Func_54d720();                             // 0x54d720
int CGameLogic_IsCoopGameGoingOn();                              // 0x444000
char Func_76dd30(int a);                        // 0x76dd30
unsigned short gDefaultAmmo_914878[48] = {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 8, 8, 8, 8, 4, 4, 30, 10, 10, 15, 10, 10, 60, 60, 80, 80, 60, 20, 10, 4, 3, 100, 500, 5, 1, 500, 500, 36, 0, 0, 1}; // 0x914878
// (not for type 1) a weapon pickup of slot 3, 4 or 5 gives the ped its weapon with the stored ammo (or,
// the first time, the default ammo) and a sound; the ammo is used up
// 0x459000
void CPickup::ExtractAmmoFromPickup(CEntity* ped) {
    CEntity* o = (CEntity*)m_pObject;
    int w = CPickups::WeaponForModel(o->m_modelIndex);
    int slot = (GetWeaponInfo_7771e0(w, 1))->slot;
    if (m_nPickupType == 1 || (slot != 3 && slot != 4 && slot != 5))
        return;
    if (m_nAmmo)
        ((CPed*)ped)->AddWeaponAmmo(w, m_nAmmo);
    else {
        if (m_nFlags & 2)
            goto done;
        ((CPed*)ped)->AddWeaponAmmo(w, gDefaultAmmo_914878[w]);
    }
    AudioEngine.ReportFrontendAudioEvent(6, 0.0f, 1.0f);
done:
    m_nFlags |= 2;
    m_nAmmo = 0;
}

// the pickup's object leaves the world and is deleted
// 0x459090
void CPickup::GetRidOfObjects() {
    if (!m_pObject)
        return;
    WorldRemove((CEntity*)m_pObject);
    if (m_pObject)
        delete (CEntity*)m_pObject;
    m_pObject = 0;
}

// the pickup is not to be shown now (several model / type / game state conditions, and two places for
// model 0x93fe7c)
// 0x4590c0
bool CPickup::PickUpShouldBeInvisible() {
    if (g_bd6f3d)
        return true;
    if (m_nModelIndex == gModel_93fe5c && (Func_469de0() || CDarkel::FrenzyOnGoing() || !Func_54d7c0()))
        return true;
    if (m_nPickupType == 0x15 && FindPlayerPed(1))
        return true;
    if (m_nModelIndex == gModel_93fe7c && Func_54d720()) {
        CVector t;
        CVector* p = GetPosn(&t);
        float dx = p->x - 1479.0, dy = p->y - -1658.0;
        float d = sqrt(dy * dy + dx * dx);
        if (d < 10.0f)
            return true;
        p = GetPosn(&t);
        CVector v;
        v.x = p->x - 2511.0;
        v.y = p->y - 1208.0;
        v.z = p->z - 0.0;
        if (v.Magnitude2D() < 10.0f)
            return true;
    }
    if (gCameraWideScreenOn && m_nPickupType != 0x10 && m_nModelIndex != 0x16e)
        return true;
    if (CGameLogic_IsCoopGameGoingOn() && !Func_76dd30(CPickups::WeaponForModel(m_nModelIndex)))
        return true;
    return false;
}

extern char gStatNameBuf[356];                                                                                       // 0xbfe9b0
void InsertNumbers(const char* s, int n0, int n1, int n2, int n3, int n4, int n5, char* out); // 0x6cb9c0
void GxtStrcpy(const char* s, unsigned short* out);                                                           // 0x735c40
void Font_736e80(int a);                                                                                      // 0x736e80
void Font_736e90(int a, int b);                                                                               // 0x736e90
void FontSetScale(float w, float h);                                                                          // 0x736c00
void Font_736ef0(int a);                                                                                      // 0x736ef0
void Font_736d80(float a);                                                                                    // 0x736d80
void FontSetColor(CRGBA c);                                                                            // 0x736ca0
void Font_736d30(int a);                                                                                      // 0x736d30
void PrintString(float x, float y, const unsigned short* s);                                                  // 0x738180
// draws and clears the queued pickup texts ("$value" for money)
// 0x4593a0
void CPickups::RenderPickUpText() {
    unsigned short n = ms_NumMessages;
    if (n < 1)
        return;
    tPickupMessage* t = ms_Messages;
    for (short i = 0; i < (int)n; i++, t++) {
        const unsigned short* s;
        if (t->Price == 0) {
            if (t->Text == 0)
                continue;
            if (t->Flags & 2) {
                InsertNumbers(t->Text, 0, 0, 0, 0, 0, 0, gGxtBuf);
                s = (unsigned short*)gGxtBuf;
            } else
                s = (const unsigned short*)t->Text;
        } else {
            sprintf(gStatNameBuf, "$%d", t->Price);
            GxtStrcpy(gStatNameBuf, (unsigned short*)gGxtBuf);
            s = (unsigned short*)gGxtBuf;
        }
        {
            Font_736e80(1);
            Font_736e90(0, 0);
            float lim = (float)(gScreenW / 640);
            float h = t->Height / 30.0;
            if (lim < h)
                h = lim;
            float w = t->Width / 30.0;
            if (lim < w)
                w = lim;
            FontSetScale(w, h);
            Font_736ef0(0);
            Font_736d80((float)gScreenW);
            FontSetColor(CRGBA(t->r, t->g, t->b, t->a));
            Font_736d30(3);
            PrintString(t->x, t->y, s);
        }
        n = ms_NumMessages;
    }
    ms_NumMessages = 0;
}

// 0x459680
int CPickups::GetUniquePickupIndex(int a0) { return gPickups[a0].m_nReferenceIndex << 16 | a0; }

// Pickups (0x20 each at 0x9f02d8, 620): +0 ?, object +4, ammo +8, timer +0xc, position * 8 +0x10..
// +0x14, money +0x16, model +0x18, reference +0x1a, type +0x1c, flags +0x1d. Fields by offset.
// pickup index of a handle (index | id << 16), -1 when stale
// 0x4596a0
int CPickups::GetActualPickupIndex(int handle) {
    int i;
    if (handle == -1 || (i = handle & 0xffff, (short)((unsigned)handle >> 16) != (short)gPickups[i].m_nReferenceIndex))
        i = -1;
    return i;
}

void ClearBlip(int type, int handle); // 0x5a52d0

// 0x459540
CPickup* CPickups::FindPickUpForThisObject(CEntity* object) {
    int index = 0;
    for (CPickup* pickup = gPickups; (intptr_t)&pickup->m_pObject < (intptr_t)&gPickups[620].m_pObject; ++pickup, ++index)
        if (pickup->m_nPickupType && pickup->m_pObject == object)
            return &gPickups[index];
    return gPickups;
}
// text key of a pickup message: 1 PROP_3, 2 PROP_4, else FESZ_CA
// 0x459970
const char* CPickups::FindStringForTextIndex(int i) {
    switch (i) {
        case 1:
            return "PROP_3";
        case 2:
            return "PROP_4";
    }
    return "FESZ_CA";
}

// its radar blip and its object (removed from the world and deleted) go; marked removed (flags bit 0)
// 0x459920
int CPickups::FindTextIndexForString(const char* name) {
    if (!name)
        return 0;
    if (_stricmp("PROP_3", name) == 0)
        return 1;
    return _stricmp("PROP_4", name) == 0 ? 2 : 0;
}

// 0x459ae0
void CPickups::UpdateMoneyPerDay(int a0, short a1) {
    if (a0 != -1) {
        int idx = a0 & 65535;
        unsigned short hi = (unsigned short)((unsigned)a0 >> 16);
        if (hi == gPickups[idx].m_nReferenceIndex && idx != -1) {
            gPickups[idx].m_nMoneyPerDay = a1;
        }
        return;
    } else {
        return;
    }
}

// 0x459b20
void CPickup::Remove() {
    unsigned i = this - gPickups;
    ClearBlip(7, (unsigned)gPickups[i].m_nReferenceIndex << 16 | i);
    if (m_pObject) {
        WorldRemove((CEntity*)m_pObject);
        if (m_pObject)
            delete (CEntity*)m_pObject;
        m_pObject = 0;
    }
    m_nFlags |= 1;
    m_nPickupType = 0;
}

// within 100 units (2d) of the camera
// 0x459b80
bool CPickup::IsVisible() {
    float px = m_vecPos.x * 0.125f, py = m_vecPos.y * 0.125f;
    CMatrixLink* m = gCamera.m_matrix;
    float* c = m ? &m->pos.x : &gCamera.m_placement.x;
    float dx = c[0] - px, dy = c[1] - py;
    return sqrtf(dx * dx + dy * dy) < 100.0;
}

extern unsigned char gActiveCam;               // 0xbfc4a1
extern unsigned char gClockHours;              // 0xbfd4c7
unsigned char gPickupColours_459[0x36][8] = {128, 128, 128, 0, 0, 0, 128, 63, 128, 128, 128, 0, 0, 0, 128, 63, 97, 194, 247, 0, 0, 0, 128, 63, 97, 194, 247, 0, 0, 0, 128, 63, 97, 194, 247, 0, 0, 0, 128, 63, 97, 194, 247, 0, 0, 0, 128, 63, 97, 194, 247, 0, 0, 0, 128, 63, 97, 194, 247, 0, 0, 0, 128, 63, 97, 194, 247, 0, 0, 0, 128, 63, 97, 194, 247, 0, 0, 0, 128, 63, 97, 97, 97, 0, 0, 0, 128, 63, 97, 97, 97, 0, 0, 0, 128, 63, 97, 97, 97, 0, 0, 0, 128, 63, 97, 97, 97, 0, 0, 0, 128, 63, 97, 97, 97, 0, 0, 0, 128, 63, 97, 97, 97, 0, 0, 0, 128, 63, 27, 89, 130, 0, 0, 0, 128, 63, 27, 89, 130, 0, 0, 0, 128, 63, 27, 89, 130, 0, 0, 0, 128, 63, 27, 89, 130, 0, 0, 0, 128, 63, 27, 89, 130, 0, 0, 0, 128, 63, 27, 89, 130, 0, 0, 0, 128, 63, 149, 194, 24, 0, 0, 0, 128, 63, 149, 194, 24, 0, 0, 0, 128, 63, 149, 194, 24, 0, 0, 0, 128, 63, 45, 155, 90, 0, 0, 0, 128, 63, 45, 155, 90, 0, 0, 0, 128, 63, 45, 155, 90, 0, 0, 0, 128, 63, 255, 227, 79, 0, 0, 0, 128, 63, 255, 227, 79, 0, 0, 0, 128, 63, 254, 137, 0, 0, 0, 0, 128, 63, 254, 137, 0, 0, 0, 0, 128, 63, 255, 227, 79, 0, 0, 0, 128, 63, 249, 131, 215, 0, 0, 0, 128, 63, 249, 131, 215, 0, 0, 0, 128, 63, 164, 40, 178, 0, 0, 0, 128, 63, 164, 40, 178, 0, 0, 0, 128, 63, 164, 40, 178, 0, 0, 0, 128, 63, 164, 40, 178, 0, 0, 0, 128, 63, 164, 40, 178, 0, 0, 0, 128, 63, 164, 40, 178, 0, 0, 0, 128, 63, 97, 194, 247, 0, 0, 0, 128, 63, 69, 69, 69, 0, 0, 0, 128, 63, 69, 69, 69, 0, 0, 0, 128, 63, 69, 69, 69, 0, 0, 0, 128, 63, 69, 69, 69, 0, 0, 0, 128, 63, 69, 69, 69, 0, 0, 0, 128, 63, 255, 100, 100, 0, 0, 0, 128, 63, 128, 255, 128, 0, 0, 0, 128, 63, 100, 100, 255, 0, 0, 0, 128, 63, 255, 255, 100, 0, 0, 0, 128, 63, 255, 100, 100, 0, 0, 0, 128, 63, 54, 104, 44, 0, 0, 0, 128, 63, 54, 104, 44, 0, 0, 0, 128, 63}; // 0x9148d8 54 rows: index 0x35 is used (line 391); row 54 at 0x914a88 is float data (0x39a3d70a), not a colour row (every row has 00 00 80 3f at +4)
extern CText gText;                        // 0x949960
bool PickupSpecialCoronaZone();                // 0x742760
bool CalcScreenCoors(CVector* in, CVector* out, float* w, float* h, bool checkFar,
                     bool checkNear); // 0x7539f0
void RegisterCorona(uintptr_t id, void* entity, unsigned char r, unsigned char g,
                    unsigned char b, unsigned char a, CVector* pos, float size, float farClip, unsigned char texture,
                    char flare, char reflection, char checkObstacles, char unk, float angle, char longDistance,
                    float nearClip, char fadeState, float fadeSpeed, char onlyFromBelow, char reflectionDelay); // 0x7310c0

// CPlaceable::GetPosition (0x404b30) as the original inlines it (too many uses for the inliner's budget in DoPickUpEffects)
// 0x459c10
void CPickups::DoPickUpEffects(CEntity* object) {
    CPickup* pickup = CPickups::FindPickUpForThisObject(object);
    int model = object->m_modelIndex;
    if (model == gModelId_93fe60) {
        if (gCamera.m_cams[gActiveCam].GetMode() == 0x2e)
            ((CObject*)object)->m_objectFlagBits.bit25 = 0;
        else {
            ((CObject*)object)->m_objectFlagBits.bit25 = 1;
            if (gClockHours < 5 || PickupSpecialCoronaZone()) {
                float random = (float)((rand() & 0xffff) * 0.000030517578125);
                int red = 100 - (int)(random * -50.0);
                float phase = (float)((gTimeMs & 0x1fff) * 0.0007666015881113708);
                float size = (float)((sinf(phase) + (double)1.7f) * (double)3.7f);
                unsigned char colour = (unsigned char)(int)(red * (double)0.7f);
                RegisterCorona((uintptr_t)&colour + 1, 0, (unsigned char)red, colour, colour,
                               255, PLACEABLE_POS(object), size, 100.0f, 1, 0, 0, 0, 0, 0.0f, 0, 1.5f, 0, 15.0f, 0, 0);
            }
        }
    } else {
        ((CObject*)object)->m_objectFlagBits.bit25 = pickup->PickUpShouldBeInvisible();
    }
    if (((CObject*)object)->m_objectFlagBits.bit25)
        return;

    short colourIndex; // sic: several original model branches leave it unset (uninitialised read)
    if (model == gModel_93fe44)
        colourIndex = 0x2f;
    else if (model == gModel_93fe48)
        colourIndex = 0x30;
    else if (model == gModelId_93fe58 || model == g_93fe4c || model == gModel_93fe5c) {
    } else if (model == gModel_93fe50 || model == gModel_93fe54)
        colourIndex = 0x2f;
    else if (model == gModelId_93fe70) {
    } else if (model == gPickupModel)
        colourIndex = 0x2f;
    else if (model == gPickupModel_93fe68)
        colourIndex = 0x35;
    else if (model == g_93fe6c) {
    } else if (model == gModel_93fe78)
        colourIndex = 0x2f;
    else
        colourIndex = (short)CPickups::WeaponForModel(model);

    if ((((CObject*)object)->m_objectFlags & 0xc) || ((CObject*)object)->m_pickupAmmo || ((CObject*)object)->m_wCostValue) {
        float distance = sqrtf((PLACEABLE_POS(&gCamera)->y - PLACEABLE_POS(object)->y) * (PLACEABLE_POS(&gCamera)->y - PLACEABLE_POS(object)->y) +
                               (PLACEABLE_POS(&gCamera)->x - PLACEABLE_POS(object)->x) * (PLACEABLE_POS(&gCamera)->x - PLACEABLE_POS(object)->x));
        if (distance < 14.0 && ms_NumMessages < 16) {
            CVector label;
            label.x = PLACEABLE_POS(object)->x;
            label.y = PLACEABLE_POS(object)->y;
            label.z = (float)(PLACEABLE_POS(object)->z + (double)0.7f);
            CVector screen;
            float width, height;
            if (CalcScreenCoors(&label, &screen, &width, &height, true, true)) {
                ms_Messages[ms_NumMessages].x = screen.x;
                ms_Messages[ms_NumMessages].y = screen.y;
                ms_Messages[ms_NumMessages].Width = width;
                ms_Messages[ms_NumMessages].Height = height;
                ms_Messages[ms_NumMessages].WeaponType = CPickups::WeaponForModel(model);
                ms_Messages[ms_NumMessages].r = gPickupColours_459[colourIndex][0];
                ms_Messages[ms_NumMessages].g = gPickupColours_459[colourIndex][1];
                ms_Messages[ms_NumMessages].b = gPickupColours_459[colourIndex][2];
                ms_Messages[ms_NumMessages].a = (unsigned char)(int)((1.0 - distance / 14.0) * 255.0);
                if (((CObject*)object)->m_objectFlags & 8)
                    ms_Messages[ms_NumMessages].Flags |= 1;
                else
                    ms_Messages[ms_NumMessages].Flags &= ~1;
                ms_Messages[ms_NumMessages].Bonus = ((CObject*)object)->m_pickupAmmo;
                ms_Messages[ms_NumMessages].Price = ((CObject*)object)->m_wCostValue * 5;
                if (model == gPickupModel) {
                    ms_Messages[ms_NumMessages].Text = gText.Get(CPickups::FindStringForTextIndex(CPickups::FindPickUpForThisObject(object)->m_nFlags >> 4 & 7));
                    ms_Messages[ms_NumMessages].Flags |= 2;
                } else {
                    if (model == gModelId_93fe70)
                        ms_Messages[ms_NumMessages].Text = gText.Get(CPickups::FindStringForTextIndex(CPickups::FindPickUpForThisObject(object)->m_nFlags >> 4 & 7));
                    else
                        ms_Messages[ms_NumMessages].Text = 0;
                    ms_Messages[ms_NumMessages].Flags &= ~2;
                }
                ++ms_NumMessages;
            }
        }
    }

    const CColModel* box = gModelInfos[model]->m_pColModel;
    float width = box->m_vecMax.x - box->m_vecMin.x, length = box->m_vecMax.y - box->m_vecMin.y,
          height = box->m_vecMax.z - box->m_vecMin.z;
    float largest = length > height ? length : height;
    if (width > largest)
        largest = width;
    float scale = (float)((double)1.2f / largest);
    if (scale < 1.0f)
        scale = 1.0f;
    scale = (float)((scale - 1.0) * (double)0.6f + 1.0);
    if (model == 0x16a)
        scale = 1.2f;
    float angle = (float)((gTimeMs & 0x7ff) * 0.003056640736758709);
    float cosine = cosf(angle) * scale;
    float sine = sinf(angle) * scale;
    CMatrixLink* matrix = object->GetMatrix();
    matrix->right.x = cosine;
    matrix->right.y = sine;
    matrix->right.z = 0.0f;
    matrix->up.x = -sine;
    matrix->up.y = cosine;
    matrix->up.z = 0.0f;
    matrix->at.x = 0.0f;
    matrix->at.y = 0.0f;
    matrix->at.z = scale;
}

extern int gCutsceneState;           // 0xbd6f38 (== 2: no objects)
CEntity* CreateObject(int model, bool b);               // 0x5b9160
void MakeSureSlotInObjectPoolIsEmpty(int slot);     // 0x565280 (CPools::MakeSureSlotInObjectPoolIsEmpty in Pools.h; not included: its gVehiclePool clashes with VehPool.h)
// pickups of types 4 and 8 within r of pos are removed (blip, object; marked removed, type 0)
// 0x45aa40
void CPickups::RemoveUnnecessaryPickups(const CVector* pos, float r) {
    int off = 0;
    CPickup* p = gPickups;
    do {
        if (0) {}
        if (p->m_nPickupType != 4 && p->m_nPickupType != 8)
            goto next;
        CVector t;
        t.x = (float)(p->m_vecPos.x * 0.125);
        t.y = (float)(p->m_vecPos.y * 0.125);
        t.z = (float)(p->m_vecPos.z * 0.125);
        CVector d;
        d.x = t.x - pos->x;
        d.y = t.y - pos->y;
        d.z = t.z - pos->z;
        if (!((float)sqrt(d.x * d.x + d.y * d.y + d.z * d.z) < r))
            goto next;
        int i = off >> 5;
        ClearBlip(7, gPickups[i].m_nReferenceIndex << 16 | i);
        if (p->m_pObject) {
            WorldRemove((CEntity*)p->m_pObject);
            if (p->m_pObject)
                delete (CEntity*)p->m_pObject;
            p->m_pObject = 0;
        }
        p->m_nFlags |= 1;
        p->m_nPickupType = 0;
    next:
        p++;
        off += 0x20;
    } while (off < 620 * 0x20);
}

// creates the pickup's object (in pool slot `slot` when not negative): placed at the pickup, turned by
// -pi/2, flagged as a pickup object (type 5) and registered in *obj
// 0x45af10
void CPickup::GiveUsAPickUpObject(CObject** obj_, int slot) {
    CEntity** obj = (CEntity**)obj_;
    *obj = 0;
    if (gCutsceneState == 2)
        return;
    if (gModelInfos[(unsigned short)m_nModelIndex]->GetModelType() == 4)
        GetWeaponInfo_7771e0(((CWeaponModelInfo*)gModelInfos[(unsigned short)m_nModelIndex])->m_weaponInfo, 1); // the weapon type is the model's +0x24
    CEntity* o;
    if (slot >= 0) {
        MakeSureSlotInObjectPoolIsEmpty(slot);
        o = *obj;
        if (o)
            goto have;
        o = new (slot << 8) CObject((unsigned short)m_nModelIndex, false);
    } else
        o = CreateObject((unsigned short)m_nModelIndex, false);
    *obj = o;
    if (!o)
        return;
have:
    CEntity* b = o;
    ((CObject*)b)->m_objectType = 5;
    CVector p;
    p.x = m_vecPos.x * 0.125f;
    p.y = m_vecPos.y * 0.125f;
    p.z = m_vecPos.z * 0.125f;
    (*obj)->SetPosnV(&p);
    if ((*obj)->m_modelIndex == gModel_93ffdc)
        (*obj)->m_flags |= 0x100000;
    (*obj)->SetOrientation(0.0f, 0.0f, -HALF_PI);
    CEntity* e = *obj;
    if (e->m_rwObject) {
        RwMatrix* rw = &e->m_rwObject->parent->modelling;
        if (e->m_matrix)
            e->m_matrix->UpdateRwMatrix(rw);
        else
            e->m_placement.UpdateRwMatrix(rw);
    }
    (*obj)->UpdateRwFrame();
    ((CObject*)*obj)->m_physicalFlags &= ~2u;
    ((CObject*)*obj)->m_physicalFlags |= 0x800000;
    (*obj)->m_flags &= ~1u;
    ((CObject*)*obj)->m_objectFlags |= 1;
    ((CObject*)*obj)->m_objectFlagBits.bit1 = m_nFlags >> 1;
    (*obj)->m_flags |= 0x200000;
    ((CObject*)*obj)->m_objectFlagBits.bit25 = PickUpShouldBeInvisible();
    (*obj)->m_flags |= 0x80000000;
    (*obj)->RegisterReference((CEntity**)obj);
    if (m_nModelIndex == (short)gModel_93fe54)
        ((CObject*)*obj)->m_pickupAmmo = (char)m_nAmmo;
    else if (m_nModelIndex == (short)gModel_93fe78)
        ((CObject*)*obj)->m_pickupAmmo = (char)m_nAmmo;
    else
        ((CObject*)*obj)->m_pickupAmmo = 0;
    switch (m_nPickupType) {
        case 7:
            ((CObject*)*obj)->m_objectFlags |= 8;
            ((CObject*)*obj)->m_physicalFlags |= 0x20000000;
            break;
        case 0x12:
            ((CObject*)*obj)->m_objectFlags |= 4;
            ((CObject*)*obj)->m_wCostValue = (short)(m_nAmmo / 5);
            break;
    }
}

void ClearBlip(int type, int handle); // 0x5a52d0
// every type 0x16 pickup removed: its blip cleared, its object taken out of the world and deleted
// 0x45b550
void CPickups::RemoveMissionPickUps() {
    for (CPickup* p = gPickups; (intptr_t)&p->m_pObject < (intptr_t)&gPickups[620].m_pObject; p++) {
        if (p->m_nPickupType != 0x16)
            continue;
        int i = (int)(p - gPickups);
        ClearBlip(7, (unsigned)gPickups[i].m_nReferenceIndex << 16 | i);
        if (p->m_pObject) {
            WorldRemove((CEntity*)p->m_pObject);
            if (p->m_pObject) {
                delete p->m_pObject;
            }
            p->m_pObject = 0;
        }
        p->m_nFlags |= 1;
        p->m_nPickupType = 0;
    }
}

// a new pickup in a free slot (types 0xb / 0xd and forced ones from the top); replaces the oldest
// type 8, then type 4 / 5 one when full. Returns the handle (reference << 16 | slot) or -1.
// 0x45b650
int CPickups::GenerateNewOne(CVector pos, int model, unsigned char type, int ammo,
                             short money, bool forced, const char* name) {
    int i;
    if (type == 0xd || type == 0xb || forced) {
        for (i = 619; i >= 0; i--)
            if (!gPickups[i].m_nPickupType)
                goto found;
    }
    for (i = 0; i < 620; i++)
        if (!gPickups[i].m_nPickupType)
            goto found;
    for (i = 0; i < 620; i++)
        if (gPickups[i].m_nPickupType == 8)
            goto replace;
    for (i = 0; i < 620; i++)
        if (gPickups[i].m_nPickupType == 4 || gPickups[i].m_nPickupType == 5)
            goto replace;
    return -1;
replace:
    if (gPickups[i].m_pObject) {
        WorldRemove((CEntity*)gPickups[i].m_pObject);
        if (gPickups[i].m_pObject)
            delete (CEntity*)gPickups[i].m_pObject;
        gPickups[i].m_pObject = 0;
    }
found:
    {
        CPickup* p = &gPickups[i];
        p->m_nPickupType = type;
        p->m_fRevenueValue = 0;
        p->m_nAmmo = ammo;
        p->m_nMoneyPerDay = money;
        int t = gTimeMs;
        p->m_nRegenerationTime = t;
        p->m_nFlags = (unsigned char)((forced & 1) * 2) | (p->m_nFlags & 0xf8);
        if (type == 4)
            p->m_nRegenerationTime = t + 20000;
        else if (type == 5)
            p->m_nRegenerationTime = t + 120000;
        else if (type == 8)
            p->m_nRegenerationTime = t + 30000;
        else {
            if (type == 9 || type == 10) {
                p->m_nPickupType = 9;
                p->m_nRegenerationTime = t + 1500;
            }
            if (type == 0xb || type == 0xc) {
                p->m_nPickupType = 0xb;
                p->m_nRegenerationTime = t + 1500;
            }
        }
        p->m_nModelIndex = model;
        int prop = !name ? 0 : !_stricmp("PROP_3", name) ? 1
                           : _stricmp("PROP_4", name)    ? 0
                                                         : 2;
        p->m_nFlags ^= ((prop << 4) ^ p->m_nFlags) & 0x70;
        p->m_vecPos.x = (short)(pos.x * 8.0);
        p->m_vecPos.y = (short)(pos.y * 8.0);
        p->m_vecPos.z = (short)(pos.z * 8.0);
        bool vis = p->IsVisible();
        p->m_pObject = 0;
        p->m_nFlags ^= ((vis << 3) ^ p->m_nFlags) & 8;
        if (p->m_nFlags & 8) {
            p->GiveUsAPickUpObject(&p->m_pObject, -1);
            if (p->m_pObject)
                WorldAdd((CEntity*)p->m_pObject);
        }
        if (p->m_nReferenceIndex < 0xfffe) {
            p->m_nReferenceIndex++;
            return (p->m_nReferenceIndex << 16) | i;
        }
        p->m_nReferenceIndex = 1;
        return i | 0x10000;
    }
}

// removes the pickup of a live handle
// 0x45ba60
void CPickups::RemovePickUp(int handle) {
    if (handle == -1)
        return;
    int idx = handle & 0xffff;
    if ((short)((unsigned)handle >> 16) == (short)gPickups[idx].m_nReferenceIndex && idx != -1)
        gPickups[idx].Remove();
}

int g_9f505c; // 0x9f505c
int g_9f5058; // 0x9f5058
extern unsigned char gPlayerIndex;              // 0xc100bc
extern float gTimeStep;                               // 0xc0fd50
extern unsigned short gPickupModel_93fe24, gPickupModel_93fe48, gPickupModel_93fe50, gPickupModel_93fe58,
    gPickupModel_93fe5c, gPickupModel_93fe60, gPickupModel_93fe6c, gPickupModel_93fe70, gPickupModel_93fe74,
    gPickupModel_93fe7c, gPickupModel_93fe80;
// 0x93fe24, 0x93fe48, 0x93fe50, 0x93fe58, 0x93fe5c, 0x93fe60, 0x93fe6c, 0x93fe70, 0x93fe74, 0x93fe7c, 0x93fe80
extern unsigned short gDefaultAmmo_914878[48];                                                                // 0x914878: per weapon type
extern unsigned char gPlayerIndex;                                                                    // 0xc100bc
extern int g_9f505c; // 0x9f505c
extern int g_9f5058; // 0x9f5058
char g_9f0038_45b; // 0x9f0038
CVehicle* g_9f0034_45b; // 0x9f0034
CVector g_9f5064_45b; // 0x9f5064
unsigned g_9f0030_45b; // 0x9f0030
CVector g_9e244c; // 0x9e244c
float g_9e2300; // 0x9e2300
void SetHelpMessage(const char* text, int a, int b, int c);                                                 // 0x594cb0
char Func_594c10();                                                                                         // 0x594c10
bool GetWaterLevel(float x, float y, float z, float* out, int a, int b);                                    // 0x725b30
void AddExplosion(int a, int b, int type, float x, float y, float z, int c, int d, float e, int f);         // 0x769940
char Func_458cd0(int slot);                                                                                 // 0x458cd0
char Func_54d7c0();                                                                                         // 0x54d7c0
CVector* FindPlayerCoors_560ce0(CVector* out, int player);                                                  // 0x560ce0
static inline CVector* PosOf_45b(CPlayerPed* e) {
    CEntity* p = (CEntity*)e;
    return p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement;
}
// one pickup for one player (ped, his vehicle, player index): the object follows the pickup position;
// asset revenue (type 0x10) accumulates; a removed pickup respawns once its timer passed and the player
// is away; mine / bomb types (9..14) run their own states; otherwise a ped (or the vehicle for model
// 0x93fe58) touching the object collects it by type. True when collected this call.
// 0x45baa0
bool CPickup::Update(CPlayerPed* ped, CVehicle* vehicle, int player) {
    CPed* pedp = (CPed*)ped;
    bool collected = false;
    CEntity* obj = (CEntity*)m_pObject;
    if (obj) {
        float px = m_vecPos.x * 0.125f, py = m_vecPos.y * 0.125f, pz = m_vecPos.z * 0.125f;
        if (obj->m_matrix) {
            obj->m_matrix->pos.x = px;
            obj->m_matrix->pos.y = py;
            obj->m_matrix->pos.z = pz;
        } else {
            obj->m_placement.x = px;
            obj->m_placement.y = py;
            obj->m_placement.z = pz;
        }
    }
    float& revenue = m_fRevenueValue;
    if (m_nPickupType == 0x10) {
        unsigned dt = gTimeMs - m_nRegenerationTime;
        m_nRegenerationTime = gTimeMs;
        CVector p;
        p.x = m_vecPos.x * 0.125f;
        p.y = m_vecPos.y * 0.125f;
        p.z = m_vecPos.z * 0.125f;
        CVector t;
        CVector* pc = FindPlayerCoors_560ce0(&t, -1);
        float dx = pc->x - p.x, dy = pc->y - p.y, dz = pc->z - p.z;
        float d = sqrt(dz * dz + dx * dx + dy * dy);
        if (10.0f < d)
            revenue = (float)((unsigned)m_nMoneyPerDay * dt) / 1440000.0 + revenue;
        float cap = (float)m_nAmmo;
        float v = cap > revenue ? revenue : cap;
        revenue = v;
        if (m_pObject) {
            if (v < 10.0f)
                (m_pObject)->m_wCostValue = 0;
            else
                (m_pObject)->m_wCostValue = (unsigned short)(int)(v / 5.0);
        }
    }
    if (m_nFlags & 1) {
        if (gTimeMs <= (unsigned)m_nRegenerationTime)
            return collected;
        float fx = m_vecPos.x * 0.125f, fy = m_vecPos.y * 0.125f;
        CVector t;
        double ddy = FindPlayerCoors_560ce0(&t, -1)->y - fy;
        double sy = (FindPlayerCoors_560ce0(&t, -1)->y - fy) * ddy;
        double ddx = FindPlayerCoors_560ce0(&t, -1)->x - fx;
        float d = (float)((FindPlayerCoors_560ce0(&t, -1)->x - fx) * ddx + sy);
        if (!(d > 100.0)) {
            if (m_nPickupType != 1)
                return collected;
            if (!(d > 2.4000001f))
                return collected;
        }
        GiveUsAPickUpObject(&m_pObject, -1);
        if (!m_pObject)
            return collected;
        WorldAdd((CEntity*)m_pObject);
        m_nFlags &= 0xfe;
        return collected;
    }
    if (!m_pObject) {
        GiveUsAPickUpObject(&m_pObject, -1);
        if (m_pObject)
            WorldAdd((CEntity*)m_pObject);
    }
    if (!m_pObject)
        return collected;
    obj = (CEntity*)m_pObject;
    CVector* op = PosOf_45b((CPlayerPed*)m_pObject);
    if (m_nPickupType >= 9 && m_nPickupType <= 14) {
        float gz;
        switch (m_nPickupType) {
            case 9: // waiting for the vehicle that dropped it to leave
                if (vehicle && !vehicle->IsSphereTouchingVehicle(op->x, op->y, op->z, 2.0f)) {
                    m_nPickupType = 10;
                    m_nRegenerationTime = gTimeMs + 10000;
                }
                break;
            case 12:
                if (GetWaterLevel(obj->m_matrix->pos.x, obj->m_matrix->pos.y, obj->m_matrix->pos.z + 5.0f, &gz, 1, 0))
                    obj->m_matrix->pos.z = (float)(gz + 0.6000000238418579);
                obj->UpdateRW();
                obj->UpdateRwFrame();
                // fall through
            case 10: {
                bool boom = gTimeMs > (unsigned)m_nRegenerationTime;
                ObjectPool<CVehiclePoolSlot>* vp = gVehiclePool;
                for (int i = vp->size; i;) {
                    i--;
                    CVehicle* v = &vp->objects[i];
                    if (vp->flags[i].free || !v)
                        continue;
                    CVector* q = PosOf_45b((CPlayerPed*)m_pObject);
                    if (v->IsSphereTouchingVehicle(q->x, q->y, q->z, 1.5f))
                        boom = true;
                }
                if (boom) {
                    CVector* q = PosOf_45b((CPlayerPed*)m_pObject);
                    AddExplosion(0, 0, 8, q->x, q->y, q->z, 0, 1, -1.0f, 0);
                    Remove();
                }
                break;
            }
            case 11: {
                if (GetWaterLevel(obj->m_matrix->pos.x, obj->m_matrix->pos.y, obj->m_matrix->pos.z + 5.0f, &gz, 1, 0))
                    obj->m_matrix->pos.z = (float)(gz + 0.6000000238418579);
                obj->UpdateRW();
                obj->UpdateRwFrame();
                bool touching = false;
                ObjectPool<CVehiclePoolSlot>* vp = gVehiclePool;
                for (int i = vp->size; i;) {
                    i--;
                    CVehicle* v = &vp->objects[i];
                    if (vp->flags[i].free || !v)
                        continue;
                    CVector* q = PosOf_45b((CPlayerPed*)m_pObject);
                    if (v->IsSphereTouchingVehicle(q->x, q->y, q->z, 2.0f))
                        touching = true;
                }
                if (!touching) {
                    m_nPickupType = 0xc;
                    m_nRegenerationTime = gTimeMs + 10000;
                }
                break;
            }
            case 13: { // falling
                CVector& sp = m_pObject->m_vecMoveSpeed;
                sp.z = sp.z - (float)(gTimeStep * 0.009999999776482582);
                CVector np = *PosOf_45b((CPlayerPed*)m_pObject);
                np.x = np.x + gTimeStep * sp.x;
                np.y = np.y + sp.y * gTimeStep;
                np.z = np.z + gTimeStep * sp.z;
                obj->SetPosnV(&np);
                obj->UpdateRW();
                obj->UpdateRwFrame();
                if (GetWaterLevel(obj->m_matrix->pos.x, obj->m_matrix->pos.y, obj->m_matrix->pos.z + 5.0f, &gz, 1, 0) && obj->m_matrix->pos.z <= gz)
                    m_nPickupType = 0xe;
                break;
            }
            case 14:
                if (GetWaterLevel(obj->m_matrix->pos.x, obj->m_matrix->pos.y, obj->m_matrix->pos.z + 5.0f, &gz, 1, 0))
                    obj->m_matrix->pos.z = gz;
                obj->UpdateRW();
                obj->UpdateRwFrame();
                if (vehicle) {
                    CVector* q = PosOf_45b((CPlayerPed*)m_pObject);
                    if (vehicle->IsSphereTouchingVehicle(q->x, q->y, q->z, 2.0f)) {
                        Remove();
                        collected = true;
                        AudioEngine.ReportFrontendAudioEvent(0xc, 0.0f, 1.0f);
                    }
                }
                break;
        }
        goto done;
    }
    {
        int m = obj->m_modelIndex;
        bool touch = false;
        bool pedTest = false;
        if (m == gPickupModel_93fe58) {
            if (vehicle)
                touch = vehicle->IsSphereTouchingVehicle(op->x, op->y, op->z, 2.0f) != 0;
            else
                pedTest = true;
        } else if (m == gPickupModel_93fe60)
            touch = false;
        else if ((m != gPickupModel_93fe6c && m != gPickupModel_93fe7c && m != gPickupModel_93fe80) || pedp->Func_626110())
            pedTest = !vehicle && pedp->IsAlive();
        if (pedTest) {
            CVector* pp = PosOf_45b(ped);
            float dz = pp->z - op->z;
            if (dz < 0.0)
                dz = -dz;
            if (dz < 2.0) {
                float d2 = (pp->y - op->y) * (pp->y - op->y) + (pp->x - op->x) * (pp->x - op->x);
                if (d2 < 1.7999999523162842)
                    touch = true;
            }
        }
        if (m_pObject->m_objectFlags & 0x2000000)
            touch = false;
        CPad* pad = ((pedp->GetPad()));
        if (pad && pad->field_10e && ((CEntity*)m_pObject)->m_modelIndex == 0x172)
            goto done;
        if (!touch)
            goto done;
        int wt;
        if (m_nPickupType != 6 && m_nPickupType != 8 && m_nPickupType != 9 && m_nPickupType != 10 && m_nPickupType != 11 && m_nPickupType != 13 && m_nPickupType != 14 && m_nPickupType != 0x10 && m_nPickupType != 0x11 && m_nPickupType != 0x12 && m_nPickupType != 0x13 && (wt = CPickups::WeaponForModel(((CEntity*)m_pObject)->m_modelIndex)) >= 0 && wt < 0x2f) {
            if (CDarkel::FrenzyOnGoing()) {
                m_nFlags &= 0xfb;
                goto done;
            }
            if (wt) {
                int slot = (GetWeaponInfo_7771e0(wt, 1))->slot;
                CWeapon* w = &pedp->m_weapons[slot]; // the ped's weapon in that slot: type +0, ammo +0xc
                if (w->type != wt) {
                    if (gStreamingInfo[((CEntity*)m_pObject)->m_modelIndex].loadState != 1)
                        goto done;
                    if (!w->type || (!w->total && !Func_458cd0(slot))) {
                        if (gTimeMs - pedp->m_playerData->m_nLastTimeFiring < 0x5dc || !CPickups::PlayerCanPickUpThisWeaponTypeAtThisMoment(wt)) {
                            g_9f5058 = 6;
                            goto done;
                        }
                    } else {
                        g_9f5058 = 6;
                        if (Func_458cd0(slot) && (m_nPickupType == 4 || m_nPickupType == 3 || m_nPickupType == 2 || m_nPickupType == 0x16)) {
                            ExtractAmmoFromPickup((CEntity*)ped);
                            w->Reload(0);
                        }
                        if (!CPickups::PlayerCanPickUpThisWeaponTypeAtThisMoment(wt))
                            touch = false;
                        else if (!CPad::GetPad(0)->GetTarget() && g_914870_458 && !(m_nFlags & 4)) {
                            const char* key = 0;
                            switch (CPad::GetPad(0)->Mode) {
                                case 0:
                                case 1: key = "PU_CF1"; break;
                                case 2: key = "PU_CF3"; break;
                                case 3: key = "PU_CF4"; break;
                            }
                            if (key)
                                SetHelpMessage(gText.Get(key), 0, 0, 0);
                            if (g_914870_458)
                                g_914870_458--;
                            m_nFlags |= 4;
                        }
                        if (!g_9f505c)
                            touch = false;
                        if (gTimeMs - pedp->m_playerData->m_nLastTimeFiring < 0x5dc)
                            goto done;
                    }
                }
            }
        }
        if (!touch)
            goto done;
        m = ((CEntity*)m_pObject)->m_modelIndex;
        if (m == gPickupModel_93fe48 && pedp->m_fArmour > gPlayerInfos[player].m_nMaxArmour - 0.2)
            goto done;
        if (m == gPickupModel_93fe50 && pedp->m_fHealth > gPlayerInfos[player].m_nMaxHealth - 0.2)
            goto done;
        if (m == gPickupModel_93fe58) {
            CPlayerPed* p0 = FindPlayerPed(0);
            CWanted* wanted = p0->m_playerData ? p0->m_playerData->m_pWanted : 0;
            if (!wanted->m_WantedLevel)
                goto done;
        }
        if (((CEntity*)m_pObject)->m_modelIndex == gPickupModel_93fe5c && (Func_469de0() || CDarkel::FrenzyOnGoing() || !Func_54d7c0()))
            goto done;
        if (((CEntity*)m_pObject)->m_modelIndex == 0x172 && pedp->m_intelligence->GetTaskJetPack())
            goto done;
        if (m_nPickupType == 0x10 && 10.0f > revenue)
            goto done;
        if (m_nPickupType == 0x15 && Func_469de0())
            goto done;
        m = ((CEntity*)m_pObject)->m_modelIndex;
        if (m != gPickupModel_93fe70 && m != gPickupModel_93fe74 && m_nPickupType != 0x15 && m != gPickupModel_93fe24)
            CPad::GetPad(0)->StartShake(0x78, 100, 0);
        wt = CPickups::WeaponForModel(((CEntity*)m_pObject)->m_modelIndex);
        const char* key;
        int a1, a2, a3;
        switch (m_nPickupType) {
            case 2:
            case 0xf:
                if (!CPickups::GivePlayerGoodiesWithPickUpMI(((CEntity*)m_pObject)->m_modelIndex, player)) {
                    if (!pedp->CanPickUpWeapon(wt, 0))
                        goto done;
                    if (wt) {
                        int am = m_nAmmo ? m_nAmmo : ((m_nFlags & 2) ? 0 : gDefaultAmmo_914878[wt]);
                        pedp->SetPendingWeapon(wt, am);
                        CPlayerPedData* pd = pedp->m_playerData;
                        if ((char)pd->m_nChosenWeapon == pedp->GetWeaponSlot(0))
                            pedp->m_playerData->m_nChosenWeapon = (char)pedp->GetWeaponSlot(wt);
                        AudioEngine.ReportFrontendAudioEvent(6, 0.0f, 1.0f);
                    } else if (((CEntity*)m_pObject)->m_modelIndex == gPickupModel_93fe60 && vehicle) {
                        AudioEngine.ReportFrontendAudioEvent(0xb, 0.0f, 1.0f);
                        g_9f0038_45b = 1;
                        g_9f0034_45b = FindPlayerVehicle(-1, false);
                        g_9f5064_45b = *PosOf_45b((CPlayerPed*)m_pObject);
                        g_9f0030_45b = gTimeMs;
                    }
                }
                if (m_nPickupType == 2)
                    m_nRegenerationTime = gTimeMs + 30000;
                else if (m_nPickupType == 0xf)
                    m_nRegenerationTime = gTimeMs + (((CEntity*)m_pObject)->m_modelIndex == gPickupModel_93fe58 ? 300000 : 360000);
                collected = true;
                GetRidOfObjects();
                m_nFlags |= 1;
                break;
            case 3:
            case 4:
            case 5:
            case 0x16:
                if (!CPickups::GivePlayerGoodiesWithPickUpMI(((CEntity*)m_pObject)->m_modelIndex, player)) {
                    if (!pedp->CanPickUpWeapon(wt, 0)) {
                        ExtractAmmoFromPickup((CEntity*)ped);
                        goto done;
                    }
                    if (wt) {
                        int am = m_nAmmo;
                        if (!am && !(m_nFlags & 2))
                            am = gDefaultAmmo_914878[wt];
                        pedp->SetPendingWeapon(wt, am);
                        CPlayerPedData* pd = pedp->m_playerData;
                        if ((char)pd->m_nChosenWeapon == pedp->GetWeaponSlot(0))
                            pedp->m_playerData->m_nChosenWeapon = (char)pedp->GetWeaponSlot(wt);
                    }
                    if (((CEntity*)m_pObject)->m_modelIndex != gPickupModel_93fe6c) {
                        SetHelpMessage(0, 1, 0, 0);
                        AudioEngine.ReportFrontendAudioEvent(6, 0.0f, 1.0f);
                    }
                }
                collected = true;
                Remove();
                break;
            case 8:
            case 0x13:
                gPlayerInfos[0].m_nMoney += m_nAmmo;
                collected = true;
                Remove();
                AudioEngine.ReportFrontendAudioEvent(7, 0.0f, 1.0f);
                pedp->Say(0xac, 0, 1.0f, 0, 0, 0);
                break;
            case 0x10: {
                int& money = gPlayerInfos[player].m_nMoney;
                money = (int)((float)money + revenue);
                revenue = 0.0f;
                AudioEngine.ReportFrontendAudioEvent(7, 0.0f, 1.0f);
                break;
            }
            case 0x11:
                if (m_nFlags & 4)
                    break;
                m_nFlags |= 4;
                key = CPickups::FindStringForTextIndex(m_nFlags >> 4 & 7);
                a1 = 0, a2 = 0, a3 = 0;
                goto message;
            case 0x12: {
                char s[16];
                strcpy(s, CPickups::FindStringForTextIndex(m_nFlags >> 4 & 7));
                ModifyStringLabelForControlSetting(s);
                InsertNumbers(gText.Get(s), m_nAmmo, 0, 0, 0, 0, 0, gGxtBuf);
                if (!Func_594c10())
                    SetHelpMessage(gGxtBuf, 0, 0, 0);
                if (!g_9f505c)
                    break;
                a1 = 1, a2 = 0, a3 = 0;
                if (Func_469de0())
                    key = "PROP_2";
                else {
                    int& money = gPlayerInfos[gPlayerIndex].m_nMoney;
                    if (money >= m_nAmmo) {
                        money -= m_nAmmo;
                        SetHelpMessage(0, 1, 0, 0);
                        collected = true;
                        Remove();
                        break;
                    }
                    key = "PROP_1";
                }
                goto message;
            }
            case 0x15:
                if (CPad::GetPad(1)->GetTouchedTimeDelta() < 500) {
                    gHudOn = 1;
                    AudioEngine.ReportFrontendAudioEvent(7, 0.0f, 1.0f);
                    collected = true;
                    Remove();
                    SetHelpMessage(0, 1, 0, 0);
                    CVector t;
                    g_9e244c = *FindPlayerCoors_560ce0(&t, -1);
                    g_9e2300 = ((CPlaceable*)FindPlayerPed(-1))->GetHeading();
                    break;
                }
                if (m_nFlags & 4)
                    break;
                m_nFlags |= 4;
                key = "PU_2PLN";
                a1 = 1, a2 = 0, a3 = 1;
            message:
                SetHelpMessage(gText.Get(key), a1, a2, a3);
                break;
        }
    }
done:
    if (!(m_nFlags & 1) && (m_nPickupType == 4 || m_nPickupType == 5 || m_nPickupType == 8) && gTimeMs > (unsigned)m_nRegenerationTime)
        Remove();
    return collected;
}

// 1/32 of the pickups a frame get or lose their object by visibility; pad timers; 1/6 of them a frame
// are tested for collection by player 1 (unless busy with tasks 0x2bd / 0x640; collected handles go to
// 0x9f0040) and by player 2
// 0x45d540
void CPickups::Update() {
    if (gReplayMode == 1)
        return;
    int k = (int)(gFrameCounter & 0x1f) * 0x26c;
    for (int i = k / 32; i < (k + 0x26c) / 32; i++) {
        CPickup* p = &gPickups[i];
        if (!p->m_nPickupType)
            continue;
        if (p->IsVisible()) {
            p->m_nFlags |= 8;
            if (!(p->m_nFlags & 1) && !p->m_pObject) {
                p->GiveUsAPickUpObject(&p->m_pObject, -1);
                if (p->m_pObject)
                    WorldAdd((CEntity*)p->m_pObject);
            }
        } else {
            p->m_nFlags &= 0xf7;
            if (p->m_pObject) {
                WorldRemove((CEntity*)p->m_pObject);
                if (p->m_pObject)
                    delete (CEntity*)p->m_pObject;
                p->m_pObject = 0;
            }
        }
    }
    if (CPad::GetPad(0)->CollectPickupJustDown())
        g_9f505c = 6;
    else
        g_9f505c = g_9f505c - 1 >= 0 ? g_9f505c - 1 : 0;
    if (g_9f5058)
        g_9f5058 = g_9f5058 - 1 >= 0 ? g_9f5058 - 1 : 0;
    if (CPad::GetPad(0)->GetTarget())
        g_9f505c = 0;
    CPedIntelligence* tm = gPlayerInfos[0].m_ped->m_intelligence;
    bool two = false;
    bool one = !tm->Func_61d280(0x2bd) && !(gPlayerInfos[0].m_ped->m_intelligence)->Func_61d280(0x640);
    if (gPlayerInfos[1].m_ped) // sic: the tasks are checked on player 1's ped again
        two = !(gPlayerInfos[0].m_ped->m_intelligence)->Func_61d280(0x2bd) && !(gPlayerInfos[0].m_ped->m_intelligence)->Func_61d280(0x640);
    k = (int)(gFrameCounter % 6) * 0x26c;
    for (int i = k / 6; i < (k + 0x26c) / 6; i++) {
        CPickup* p = &gPickups[i];
        if (!p->m_nPickupType || !(p->m_nFlags & 8))
            continue;
        if (one) {
            if (p->Update(FindPlayerPed(-1), FindPlayerVehicle(-1, false), gPlayerIndex)) {
                int v = p->m_nReferenceIndex << 16 | i;
                ms_PickUpsCollected[ms_CollectedPickUpIndex++] = v;
                if (ms_CollectedPickUpIndex >= 20)
                    ms_CollectedPickUpIndex = 0;
                continue;
            }
        }
        if (two && p->m_nPickupType && (p->m_nFlags & 8)) {
            if (p->Update(FindPlayerPed(1), FindPlayerVehicle(1, false), 1))
                CPickups::AddToCollectedPickupsArray(i);
        }
    }
}

// 0x45db60
float CPackedFieldView::Func_45db60() { return field_8 / 16383.5; }

// the rotation rows (not the translation) scaled by s
// 0x45db80
void CMatrix::ScaleRotation_45db80(float s) {
    float* r = &right.x;
    for (int i = 3; i != 0; i--) {
        float a = r[0];
        r[0] = a * s;
        r[1] = s * r[1];
        r[2] = s * r[2];
        r += 4;
    }
}

// 0x45dbd0
void Func_45dbd0() {
    memset(gPlaybackPaused, 0, sizeof(gPlaybackPaused));
    memset(gPlaybackGoingOn, 0, sizeof(gPlaybackGoingOn));
    for (int i = 0; i < 16; i++)
        gPlaybackBuffer[i] = 0;
    for (int i = 0; i < 16; i++)
        gVehicleForPlayback[i] = 0;
    for (int i = 0; i < 475; i++) {
        gStreamingArray[i].m_pData = 0;
        gStreamingArray[i].m_nRefCount = 0;
    }
}

void RemoveModel_408cd0(int id);   // 0x408cd0
// the playback slot ends: its vehicle (+0x424 = -1, +0x40 bit 2 cleared) released; the recording's
// user count drops, at 0 its data is freed and its streaming entry (index + 0x649b) removed
// 0x45dd00
void StopPlayback_45dd00(int slot) {
    if (gVehicleForPlayback[slot]) {
        gVehicleForPlayback[slot]->m_autoPilot.m_vehicleRecordingId = -1; // +0x424 (byte 0xff)
        gVehicleForPlayback[slot]->m_physicalFlags &= ~4u;
    }
    int rec = gPlayBackStreamingIndex[slot];
    gVehicleForPlayback[slot] = 0;
    gPlaybackBuffer[slot] = 0;
    gPlaybackBufferSize[slot] = 0;
    gPlaybackGoingOn[slot] = 0;
    if (!--gStreamingArray[rec].m_nRefCount) {
        RwFree(gStreamingArray[rec].m_pData);
        gStreamingArray[rec].m_pData = 0;
        RemoveModel_408cd0(rec + 0x649b);
    }
}

// a car recording playback slot drives this vehicle

// 0x45dd80
bool IsPlaybackGoingOnForCar(CVehicle* veh) {
    int i;
    for (i = 0; i < 16; i += 4) {
        if (gPlaybackGoingOn[i] && gVehicleForPlayback[i] == veh)
            break;
        if (gPlaybackGoingOn[i + 1] && gVehicleForPlayback[i + 1] == veh) {
            i += 1;
            break;
        }
        if (gPlaybackGoingOn[i + 2] && gVehicleForPlayback[i + 2] == veh) {
            i += 2;
            break;
        }
        if (gPlaybackGoingOn[i + 3] && gVehicleForPlayback[i + 3] == veh) {
            i += 3;
            break;
        }
    }
    if (i < 16)
        return true;
    return false;
}

// 0x45e5a0
void Func_45e5a0() {}

// every loaded car recording not in use (+8) freed and its streaming id (0x649b + n) removed
// 0x45e7a0
void Func_45e7a0() {
    for (int i = 0; i < 475; i++) {
        CPath* r = &gStreamingArray[i];
        if (r->m_pData && !(unsigned char)r->m_nRefCount) {
            RwFree(r->m_pData);
            r->m_pData = 0;
            RemoveModel_408cd0(i + 0x649b);
        }
    }
}

// registers carrec<n>.rrr; returns its index
// 0x45e5b0
int RegisterCarRecording_45e5b0(const char* name) {
    int n = 0x352;
    if (!sscanf(name, "carrec%d", &n))
        sscanf(name, "CARREC%d", &n);
    gStreamingArray[gNumPlayBackFiles].m_nNumber = n;
    gStreamingArray[gNumPlayBackFiles++].m_pData = 0;
    return gNumPlayBackFiles - 1;
}

void RequestModel_408b00(int id, int flags); // 0x408b00
// index of car recording number n (0 when not registered)
// 0x45e620
int FindCarRecording_45e(int n) {
    for (int i = 0; i < gNumPlayBackFiles; i++)
        if (gStreamingArray[i].m_nNumber == n)
            return i;
    return 0;
}

// requests car recording n (streaming id 0x649b + index)
// 0x45e650
void RequestCarRecording(int n) { RequestModel_408b00(FindCarRecording_45e(n) + 0x649b, 0xc); }

// 0x45e690
bool HasCarRecordingBeenLoaded(int n) { return gStreamingArray[FindCarRecording_45e(n)].m_pData != 0; }

// 0x45e7f0
void Func_45e7f0() {
    for (int i = 0; i < 475; i++)
        gStreamingArray[i].m_pData = 0;
    memset(gPlaybackPaused, 0, sizeof(gPlaybackPaused));
    memset(gPlaybackGoingOn, 0, sizeof(gPlaybackGoingOn));
    for (int i = 0; i < 16; i++)
        gPlaybackBuffer[i] = 0;
    for (int i = 0; i < 16; i++)
        gVehicleForPlayback[i] = 0;
    for (int i = 0; i < 475; i++) {
        gStreamingArray[i].m_pData = 0;
        gStreamingArray[i].m_nRefCount = 0;
    }
}

// the playback position of the slot: the frame (0x20 bytes, position at +0x14) nearest pos
// 0x45e900
void Func_45e900(int slot, CVector pos) {
    float best = 999999.875f;
    int size = gPlaybackBufferSize[slot];
    if (size > 0) {
        CVehicleStateEachFrame* frame = gPlaybackBuffer[slot];
        int off = 0;
        do {
            CVector p;
            p.x = frame->pos.x;
            p.y = frame->pos.y;
            p.z = frame->pos.z;
            CVector diff;
            diff.x = pos.x - p.x;
            diff.y = pos.y - p.y;
            diff.z = pos.z - p.z;
            float sum = diff.MagnitudeSqrInline();
            float d = (float)sqrt(sum);
            if (d < best) {
                best = d;
                gPlaybackIndex[slot] = off;
            }
            off += 0x20;
            frame++;
        } while (off < size);
    }
}

// the playback slot driving v, if any, ends
// 0x45e9c0
void StopPlaybackOfVehicle(CVehicle* v) {
    int i = 0;
    do {
        if (gPlaybackGoingOn[i] && gVehicleForPlayback[i] == v) {
            goto stop;
        }
        if (gPlaybackGoingOn[i + 1] && gVehicleForPlayback[i + 1] == v) {
            i = i + 1;
            goto stop;
        }
        if (gPlaybackGoingOn[i + 2] && gVehicleForPlayback[i + 2] == v) {
            i = i + 2;
            goto stop;
        }
        if (gPlaybackGoingOn[i + 3] && gVehicleForPlayback[i + 3] == v) {
            i = i + 3;
            goto stop;
        }
        i = i + 4;
    } while (i < 16);
    return;
stop:
    if (i < 16) {
        StopPlayback_45dd00(i);
    }
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
float g_914864 = 0.0004f; // 0x914864
// car recording playback: 16 slots (VehicleRecording.h); frames are 0x20 bytes with the time (ms) at +0
extern unsigned gPrevTimeInMs_c0fd60;                        // 0xc0fd60 (the previous frame's), unsigned: fild + fadd fix-up at 0x45ec84
extern unsigned gTimeInMs_45e;                               // 0xc0fd74
void StopPlayback_45dd00(int slot);                          // 0x45dd00
void StopPlaybackOfVehicle(CVehicle* v);                     // 0x45e9c0
void RestoreFrame_45e0c0(CVehicle* v, CVehicleStateEachFrame* frame, bool stop);   // 0x45e0c0
void InterpolateFrame_45e1b0(CVehicle* v, CVehicleStateEachFrame* frame, float t); // 0x45e1b0
void MarkPlaybackArea(CVector pos, float r, CPhysical* v, int a); // 0x706960
// 0x45ec20
void UpdateCarRecordings() {
    if (gReplayMode == 1)
        return;
    for (int i = 0; i < 16; i++) {
        if (!gPlaybackGoingOn[i])
            continue;
        if (!gVehicleForPlayback[i] || (gVehicleForPlayback[i]->m_physicalFlags & 0x20000000)) {
            StopPlayback_45dd00(i);
            continue;
        }
        if (gUseCarAI[i])
            continue;
        if (!gPlaybackPaused[i]) {
            float dt = (float)(gTimeInMs_45e - gPrevTimeInMs_c0fd60);
            if (500.0 < dt * gPlaybackSpeed[i] * 0.25)
                printf("That's a really big step\n");
            dt = (float)(gTimeInMs_45e - gPrevTimeInMs_c0fd60);
            gPlaybackRunningTime[i] = dt * gPlaybackSpeed[i] * 0.25 + gPlaybackRunningTime[i];
        }
        CVehicleStateEachFrame* base = gPlaybackBuffer[i];
        // raw: the recording; the index and the size are byte counts
        CVehicleStateEachFrame* f = (CVehicleStateEachFrame*)((char*)base + gPlaybackIndex[i]);
        CVehicleStateEachFrame* next = f + 1;
        if (gPlaybackRunningTime[i] > (float)next->time)
            do {
                // raw: the end of the recording, a byte count
                if (next >= (CVehicleStateEachFrame*)((char*)base + gPlaybackBufferSize[i]))
                    break;
                gPlaybackIndex[i] += sizeof(CVehicleStateEachFrame);
                next++;
                f++;
            } while (gPlaybackRunningTime[i] > (float)next->time);
        if (gPlaybackRunningTime[i] < (float)f->time)
            do {
                if (f <= base)
                    break;
                gPlaybackIndex[i] -= sizeof(CVehicleStateEachFrame);
                f--;
                next--;
            } while (gPlaybackRunningTime[i] < (float)f->time);
        // raw: the end of the recording, a byte count
        if (next >= (CVehicleStateEachFrame*)((char*)base + gPlaybackBufferSize[i])) {
            if (gPlaybackLooped[i]) {
                gPlaybackIndex[i] = 0;
                gPlaybackRunningTime[i] = 0.0f;
            } else
                StopPlaybackOfVehicle(gVehicleForPlayback[i]);
        } else {
            RestoreFrame_45e0c0(gVehicleForPlayback[i], f, 0);
            unsigned t0 = f->time;
            float num = gPlaybackRunningTime[i] - (float)t0;
            float t = num / (float)(next->time - t0);
            InterpolateFrame_45e1b0(gVehicleForPlayback[i], next, t);
            if (gVehicleForPlayback[i]->m_nVehicleSubType == 6)
                ((CTrain*)gVehicleForPlayback[i])->Func_706f90();
            gVehicleForPlayback[i]->ProcessControlCollisionCheck(0); // vtable slot 23
            gVehicleForPlayback[i]->UpdateSectorEntries();
            gVehicleForPlayback[i]->UpdateRW();
            gVehicleForPlayback[i]->UpdateRwFrame();
            CVehicle* v = gVehicleForPlayback[i];
            CVector* p = v->m_matrix ? &v->m_matrix->pos : v->m_placement.GetPos();
            MarkPlaybackArea(*p, 5.0f, (CPhysical*)v, 1);
        }
    }
}

// starts playing car recording `path` on veh in the first free slot; useCarAI (stored at 0x9f50c0) keeps
// the vehicle's AI driving (mission 0x22) instead of the physics flags
// 0x45ef80
void StartPlaybackRecordedCar(CVehicle* veh, int path, int useCarAI, int looped) {
    // unidiomatic: the original keeps one register for the index and resets it unconditionally when the scan falls through
    int idx;
    for (idx = 0; idx < gNumPlayBackFiles; idx++)
        if (gStreamingArray[idx].m_nNumber == path)
            goto found_rec;
    idx = 0;
found_rec:
    int s = 0;
    while (gPlaybackGoingOn[s] && ++s < 16) {
    }
    CVehicle** slot = &gVehicleForPlayback[s];
    *slot = veh;
    veh->RegisterReference((CEntity**)slot);
    gPlaybackRunningTime[s] = 0.0f;
    gPlaybackLooped[s] = (char)looped;
    gPlayBackStreamingIndex[s] = idx;
    gPlaybackSpeed[s] = 1.0f;
    CPath* r = &gStreamingArray[idx];
    CVehicleStateEachFrame* buf = (CVehicleStateEachFrame*)r->m_pData;
    int size = r->m_nSize;
    r->m_nRefCount++;
    gUseCarAI[s] = (char)useCarAI;
    CVehicle* v = *slot;
    gPlaybackIndex[s] = 0;
    gPlaybackBuffer[s] = buf;
    gPlaybackBufferSize[s] = size;
    gPlaybackGoingOn[s] = 1;
    gPlaybackPaused[s] = 0;
    if ((char)useCarAI) {
        v->m_autoPilot.m_nCarMission = 0x22;
        CMatrixLink* m = veh->m_matrix;
        CVector* p = m ? &m->pos : veh->m_placement.GetPos();
        Func_45e900(s, *p);
        (*slot)->m_autoPilot.m_vehicleRecordingId = (char)s;
        return;
    }
    v->m_physicalFlags |= 4;
    (*slot)->m_physicalFlags &= ~8u;
    (*slot)->m_autoPilot.m_vehicleRecordingId = (char)s;
}

// 0x8994b0 target: ??__Eg_9ef5f8@@YAXXZ
float g_9ef5f8 = g_914864 * 10.0; // 0x9ef5f8
float g_914a94 = 0.0004f; // 0x914a94
// 0x899500 target: ??__Eg_9f5060@@YAXXZ
float g_9f5060 = g_914a94 * 10.0; // 0x9f5060
float g_914aa8 = 0.0004f; // 0x914aa8
// 0x899520 target: ??__Eg_9f7034@@YAXXZ
float g_9f7034 = g_914aa8 * 10.0; // 0x9f7034

// 0x4582c0
CStatic_4582c0::CStatic_4582c0() {}
// 0x8994d0 target: ??__Eg_9ef608@@YAXXZ
// 0x89d2a0 target: ??__Fg_9ef608@@YAXXZ
CStatic_4582c0 g_9ef608[50]; // 0x9ef608


CVector* CrossProduct(CVector* out, const CVector* a, const CVector* b);            // 0x5b3220


// 0x45e720 target: ?SmoothCarRecordingTimes_45e720@@YAXH@Z
__declspec(noinline) void SmoothCarRecordingTimes_45e720(int index) {
    if ((unsigned)gStreamingArray[index].m_nSize - 0x20 > 0x20) {
        int* base = (int*)gStreamingArray[index].m_pData;
        int* p = base + 0x10;
        do {
            int sum = p[-0x10] + *p;
            double d = (double)sum;
            if (sum < 0)
                d += 4294967300.0f;
            p[-8] = (int)(d * 0.5);
            p += 8;
        } while ((unsigned)((char*)p - (char*)base) - 0x20 < (unsigned)gStreamingArray[index].m_nSize - 0x20);
    }
}

// 0x45ef00
void LoadCarRecording_45ef00(void* stream, int index, int size) {
    void* buffer = RwMalloc(size, 0);
    gStreamingArray[index].m_pData = buffer;
    gStreamingArray[index].m_nSize = RwStreamRead((RwStream *)stream, buffer, 9999999);
    RwStreamClose((RwStream *)stream, 0);
    for (int offset = 0; offset < gStreamingArray[index].m_nSize; offset += sizeof(CVehicleStateEachFrame)) {
        CVehicleStateEachFrame* frames = (CVehicleStateEachFrame*)gStreamingArray[index].m_pData;
        if (!frames[offset / sizeof(*frames)].time && offset != 0)
            gStreamingArray[index].m_nSize = offset;
    }
    SmoothCarRecordingTimes_45e720(index);
}

// 0x45e000
void DecodeRecordingMatrix_45e000(CMatrix* matrix, const CVehicleStateEachFrame* frame) {
    matrix->right.x = (float)(frame->right[0] / 127.0);
    matrix->right.y = (float)(frame->right[1] / 127.0);
    matrix->right.z = (float)(frame->right[2] / 127.0);
    matrix->up.x = (float)(frame->forward[0] / 127.0);
    matrix->up.y = (float)(frame->forward[1] / 127.0);
    matrix->up.z = (float)(frame->forward[2] / 127.0);
    CVector cross;
    CVector at = *CrossProduct(&cross, &matrix->right, &matrix->up);
    matrix->at.x = at.x;
    matrix->at.y = at.y;
    matrix->at.z = at.z;
    matrix->pos.x = frame->pos.x;
    matrix->pos.y = frame->pos.y;
    matrix->pos.z = frame->pos.z;
}

// 0x45e0c0
void RestoreFrame_45e0c0(CVehicle* v, CVehicleStateEachFrame* frame, bool stop) {
    DecodeRecordingMatrix_45e000(((CMatrix*)v->m_matrix), frame);
    float* velocity = &v->m_moveSpeed[0];
    for (int i = 0; i < 3; ++i)
        velocity[i] = (float)(frame->velocity[i] / 16383.5);
    v->m_turnSpeed[0] = 0.0f;
    v->m_turnSpeed[1] = 0.0f;
    v->m_turnSpeed[2] = 0.0f;
    v->m_steerAngle = (float)(frame->steer / 20.0);
    v->m_gasPedal = (float)(frame->accelerator / 100.0);
    v->m_brakePedal = (float)(frame->brake / 100.0);
    if (frame->handbrake)
        v->m_vehicleFlagBytes[0] |= 0x20;
    else
        v->m_vehicleFlagBytes[0] &= ~0x20;
    if (stop) {
        v->m_vehicleFlagBytes[0] &= ~0x20;
        v->m_gasPedal = 0.0f;
        v->m_brakePedal = 0.0f;
        velocity[0] = 0.0f;
        velocity[1] = 0.0f;
        velocity[2] = 0.0f;
    }
    if (v->m_nVehicleType == 9)
        ((CBike*)v)->m_bikeFlags &= ~0x18;
}

CMatrix* AddMatrices_5b26e0(CMatrix* out, const CMatrix* left, const CMatrix* right); // 0x5b26e0

// 0x45e1b0
void InterpolateFrame_45e1b0(CVehicle* v, CVehicleStateEachFrame* bytes, float t) {
    const CVehicleStateEachFrame* frame = (const CVehicleStateEachFrame*)bytes;
    CCamMatrix to;
    CMatrix from(*(CMatrix*)v->m_matrix);
    DecodeRecordingMatrix_45e000(&to, frame);
    to.right.x *= t;
    to.right.y *= t;
    to.right.z *= t;
    to.up.x *= t;
    to.up.y *= t;
    to.up.z *= t;
    to.at.x *= t;
    to.at.y *= t;
    to.at.z *= t;
    to.pos.x *= t;
    to.pos.y *= t;
    to.pos.z *= t;
    float complement = 1.0f - t;
    from.right.x *= complement;
    from.right.y *= complement;
    from.right.z *= complement;
    from.up.x *= complement;
    from.up.y *= complement;
    from.up.z *= complement;
    from.at.x *= complement;
    from.at.y *= complement;
    from.at.z *= complement;
    from.pos.x *= complement;
    from.pos.y *= complement;
    from.pos.z *= complement;
    CMatrix sum;
    AddMatrices_5b26e0(&sum, &to, &from);
    ((CMatrix*)v->m_matrix)->Func_5b1e10(&sum);
    float* velocity = &v->m_moveSpeed[0];
    for (int i = 0; i < 3; ++i)
        velocity[i] = t * ((float)frame->velocity[i] / 16383.0f) + velocity[i] * complement;
}

bool Func_54d7d0();                                            // 0x54d7d0

// 0x45d8f0
void CPed::Func_45d8f0() {
    if (!Func_54d7d0())
        return;
    int v = this->m_pedType;
    if (v == 6 || v == 0x12 || v == 0x13)
        return;
    if (this->m_createdBy == 2 && (this->field_470 & 0x20000) == 0)
        return;
    if (this->m_nPedFlags & 0x100)
        return;
    unsigned int n = this->field_756;
    if (n < 10)
        return;
    CVector* pos = this->m_matrix ? &this->m_matrix->pos : (CVector*)&this->m_placement;
    CPickups::CreateSomeMoney(*pos, n);
    this->field_756 = 0;
}

// 0x45d980
void CPed::CreateDeadPedPickupCoors(float* param_2, float* param_3, float* param_4) {
    // the matrix's position, or the placement's (the original loads the three floats as floats)
    CVector* pos = this->m_matrix ? &this->m_matrix->pos : (CVector*)&this->m_placement;
    CPickups::CreatePickupCoorsCloseToCoors(pos->x, pos->y, pos->z, (float*)(param_2), (float*)(param_3), (float*)(param_4));
    return;
}


// 0x459640
void CPickups::AddToCollectedPickupsArray(unsigned int param_1) {
    unsigned int v = param_1 | (unsigned int)gPickups[param_1].m_nReferenceIndex << 16;
    unsigned int uVar1 = (unsigned int)ms_CollectedPickUpIndex;
    ms_PickUpsCollected[uVar1] = v;
    ms_CollectedPickUpIndex = ms_CollectedPickUpIndex + 1;
    if (ms_CollectedPickUpIndex >= 0x14) {
        ms_CollectedPickUpIndex = 0;
    }
    return;
}

// 0x45b160
unsigned int CPickups::GetNewUniquePickupIndex(unsigned int param_1) {
    unsigned short uVar1 = gPickups[param_1].m_nReferenceIndex;

    if (uVar1 < 0xfffe)
        uVar1 = uVar1 + 1;
    else
        uVar1 = 1;
    gPickups[param_1].m_nReferenceIndex = uVar1;
    return (unsigned int)uVar1 << 0x10 | param_1;
}

// 0x45de70
void Func_45de70(CVehiclePoolSlot* param_1, float param_2) {
    int i = 0;
    do {
        if (gPlaybackGoingOn[i] && (intptr_t)gVehicleForPlayback[i] == (intptr_t)param_1) {
            goto store;
        }
        if (gPlaybackGoingOn[i + 1] && (intptr_t)gVehicleForPlayback[i + 1] == (intptr_t)param_1) {
            i = i + 1;
            goto store;
        }
        if (gPlaybackGoingOn[i + 2] && (intptr_t)gVehicleForPlayback[i + 2] == (intptr_t)param_1) {
            i = i + 2;
            goto store;
        }
        if (gPlaybackGoingOn[i + 3] && (intptr_t)gVehicleForPlayback[i + 3] == (intptr_t)param_1) {
            i = i + 3;
            goto store;
        }
        i = i + 4;
    } while (i < 16);
    return;
store:
    if (i < 16) {
        gPlaybackSpeed[i] = param_2;
    }
}

bool AddExplosion(int, int, int, CVector, int, unsigned char, float, char); // 0x769940 (CVector by value)

// Field offsets follow the original object layout.

// the playback of this vehicle no longer stands still (sic: when it has none, the store lands one past the
// slots, in gPlaybackLooped[0])
// 0x45df80
void Func_45df80(CVehiclePoolSlot* param_1) {
    int iVar1;

    iVar1 = 0;
    do {
        if (gPlaybackGoingOn[iVar1] && (intptr_t)gVehicleForPlayback[iVar1] == (intptr_t)param_1) break;
        if (gPlaybackGoingOn[iVar1 + 1] && (intptr_t)gVehicleForPlayback[iVar1 + 1] == (intptr_t)param_1) {
            gPlaybackPaused[iVar1 + 1] = 0;
            return;
        }
        if (gPlaybackGoingOn[iVar1 + 2] && (intptr_t)gVehicleForPlayback[iVar1 + 2] == (intptr_t)param_1) {
            gPlaybackPaused[iVar1 + 2] = 0;
            return;
        }
        if (gPlaybackGoingOn[iVar1 + 3] && (intptr_t)gVehicleForPlayback[iVar1 + 3] == (intptr_t)param_1) {
            gPlaybackPaused[iVar1 + 3] = 0;
            return;
        }
        iVar1 = iVar1 + 4;
    } while (iVar1 < 0x10);
    gPlaybackPaused[iVar1] = 0;
    return;
}

bool TestLineSphere(const float* line, const float* sphere); // 0x415ae0

// 0x458f90
void ModifyStringLabelForControlSetting(char* param_1) {
    char cVar1;
    char* pcVar2;
    ptrdiff_t iVar3;
    CPad* pvVar4;

    pcVar2 = param_1;
    char* pcVar5 = pcVar2 + 1;
    do {
        cVar1 = *pcVar2;
        pcVar2 = pcVar2 + 1;
    } while (cVar1 != '\0');
    iVar3 = pcVar2 - pcVar5;
    if ((2 < iVar3) && (param_1[iVar3 + -2] == '_')) {
        pvVar4 = CPad::GetPad(0);
        switch (pvVar4->Mode) {
            case 0:
            case 1:
                param_1[iVar3 + -1] = 'L';
                return;
            case 2:
                param_1[iVar3 + -1] = 'T';
                return;
            case 3:
                param_1[iVar3 + -1] = 'C';
        }
    }
    return;
}

// 0x45ba10
void CPickups::GenerateNewOne_WeaponType(CVector pos, int weaponType, unsigned char pickupType, int ammo, bool isEmpty, const char* message) {
    CWeaponInfo* info = GetWeaponInfo_7771e0(weaponType, 1);
    GenerateNewOne(pos, info->model, pickupType, ammo, 0, isEmpty, message);
}

// 0x45d000
void CPickup::ProcessGunShot(const CVector& param_2, const CVector& param_3) {
    bool bVar2;
    CVector* puVar3;
    float vec[5]; // only 4 are used; the 5th reproduces the original's 0x34 frame (layout, not behaviour)
    CColLine line(param_2, param_3);
    if (m_pObject != 0) {
        if (m_pObject->m_matrix != 0) {
            puVar3 = &m_pObject->m_matrix->pos;
        } else {
            puVar3 = m_pObject->m_placement.GetPos();
        }
        vec[0] = puVar3->x;
        vec[1] = puVar3->y;
        vec[2] = puVar3->z;
        vec[3] = 4.0f;
        bVar2 = TestLineSphere(&line.start.x, vec);
        if (bVar2) {
            if (m_pObject->m_matrix != 0) {
                puVar3 = &m_pObject->m_matrix->pos;
            } else {
                puVar3 = m_pObject->m_placement.GetPos();
            }
            AddExplosion((int)(0), (int)(0), (int)(8), *puVar3, (int)(0), (unsigned char)(1), -1.0f, (char)('\0'));
            Remove();
        }
    }
    return;
}

// 0x45def0
void Func_45def0(CVehiclePoolSlot* param_1) {
    int iVar1;

    iVar1 = 0;
    do {
        if (gPlaybackGoingOn[iVar1] && (intptr_t)gVehicleForPlayback[iVar1] == (intptr_t)param_1) break;
        if (gPlaybackGoingOn[iVar1 + 1] && (intptr_t)gVehicleForPlayback[iVar1 + 1] == (intptr_t)param_1) {
            gPlaybackPaused[iVar1 + 1] = 1;
            return;
        }
        if (gPlaybackGoingOn[iVar1 + 2] && (intptr_t)gVehicleForPlayback[iVar1 + 2] == (intptr_t)param_1) {
            gPlaybackPaused[iVar1 + 2] = 1;
            return;
        }
        if (gPlaybackGoingOn[iVar1 + 3] && (intptr_t)gVehicleForPlayback[iVar1 + 3] == (intptr_t)param_1) {
            gPlaybackPaused[iVar1 + 3] = 1;
            return;
        }
        iVar1 = iVar1 + 4;
    } while (iVar1 < 0x10);
    gPlaybackPaused[iVar1] = 1;
    return;
}


// 0x459580
void CPickups::PassTime(unsigned int param_1) {
    // the regeneration time of every pickup that is not empty or an asset revenue, five per round
    CPickup* e = gPickups;
    do {
        for (int i = 0; i < 5; i++) {
            if (e[i].m_nPickupType != '\0' && e[i].m_nPickupType != '\x10') {
                if ((unsigned int)e[i].m_nRegenerationTime > param_1) e[i].m_nRegenerationTime = e[i].m_nRegenerationTime - param_1;
                else e[i].m_nRegenerationTime = 0;
            }
        }
        e += 5;
    } while (&e->m_nRegenerationTime < &gPickups[620].m_nRegenerationTime);
}

// 0x45b480
void CPickups::RemovePickUpsInArea(float param_1, float param_2, float param_3, float param_4, float param_5, float param_6) {
    double scale = 0.125; // kept as double: the original multiplies in double
    CPickup* p = gPickups;
    do {
        if (p->m_nPickupType != 0) {
            float v = (float)((double)(int)p->m_vecPos.x * scale);
            if (v >= param_1 && v <= param_2) {
                v = (float)((double)(int)p->m_vecPos.y * scale);
                if (v >= param_3 && v <= param_4) {
                    v = (float)((double)(int)p->m_vecPos.z * scale);
                    if (v >= param_5 && v <= param_6) {
                        p->Remove();
                        scale = 0.125;
                    }
                }
            }
        }
        p++;
    } while (&p->m_vecPos < &gPickups[620].m_vecPos);
}

// 0x45d810
void CPickups::DetonateMinesHitByGunShot(const CVector& param_1, const CVector& param_2) {
    bool bVar2;
    float* pdVar4;
    CPickup* piVar5;
    struct {
        float v[3];
        float r;          // 0x8a24b8 (+0xc)
        unsigned int pad; // frame size only
    } local_93f578;

    piVar5 = gPickups;
    do {
        if (piVar5->m_nPickupType == '\f') {
            CColLine line(param_1, param_2);
            CObject* obj = piVar5->m_pObject;
            if (obj != 0) {
                if (obj->m_matrix == 0) {
                    pdVar4 = &obj->m_placement.x;
                } else {
                    pdVar4 = &obj->m_matrix->pos.x;
                }
                local_93f578.v[0] = pdVar4[0];
                local_93f578.v[1] = pdVar4[1];
                local_93f578.r = 4.0f;
                local_93f578.v[2] = pdVar4[2];
                bVar2 = TestLineSphere(&line.start.x, local_93f578.v);
                if (bVar2) {
                    if (obj->m_matrix == 0) {
                        pdVar4 = &obj->m_placement.x;
                    } else {
                        pdVar4 = &obj->m_matrix->pos.x;
                    }
                    AddExplosion((int)(0), (int)(0), (int)(8), pdVar4[0], pdVar4[1], pdVar4[2], (int)(0), (unsigned char)(1), (float)(-1.0f), (char)('\0'));
                    piVar5->Remove();
                }
            }
        }
        piVar5 = piVar5 + 1;
    } while (&piVar5->m_pObject < &gPickups[620].m_pObject);
    return;
}

// 0x45dcc0
// frees every car recording slot still holding data and removes its streaming entry
void Func_45dcc0() {
    for (int i = 0; i < 475; i++) {
        if (gStreamingArray[i].m_pData) {
            RwFree(gStreamingArray[i].m_pData);
            gStreamingArray[i].m_pData = 0;
            RemoveModel_408cd0(i + 0x649b);
        }
    }
}

// 0x45e6d0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void Func_45e6d0(int param_1) {
    for (int i = 0; i < 475; i++) {
        CPath* p = &gStreamingArray[i];
        if (p->m_nNumber == param_1 && p->m_pData != 0 && p->m_nRefCount == 0) {
            RwFree(p->m_pData);
            p->m_pData = 0;
            RemoveModel_408cd0(i + 0x649b);
        }
    }
    return;
}

// ---- Drafted unstarted functions (22) ----

extern char g_bfcdb8;             // 0xbfcdb8
extern char gCamMat[72];                 // 0xbfce94
extern char gCamMatrix2[192];                 // 0xbfcedc

void IncrementStat_572cd0(unsigned short stat, float amount);                                                                                                                                                                                                        // 0x572cd0
float Func_56f540(unsigned short stat);                                                                                                                                                                                                                      // 0x56f540
void ShowGarageMessage_44aa80(const char* key, short num1, unsigned short time, short num2);                                                                                                                                                                                                // 0x44aa80
void StoreStaticShadow(uintptr_t id, unsigned char type, void* tex, CVector* pos, float x1, float y1, float x2, float y2, short intensity, unsigned char r, unsigned char g, unsigned char b, float zDist, float scale, float drawDist, bool temporary, float upDist); // 0x74b1d0
void Func_573e70(int delta);                                                                                                                                                                                                                                // 0x573e70
float GroundZ(float x, float y, float z, bool* found, CEntity** hit);                                                                                                                                                                            // 0x582a50
char IsLineOfSightClear(CVector* a, CVector* b, bool buildings, bool vehicles, bool peds, bool objects, bool dummies, bool seeThrough, bool ignoreCamera);                                                                                                 // 0x583820
CEntity* TestSphereAgainstWorld(CVector centre, float radius, CEntity* ignore, bool buildings, bool vehicles, bool peds, bool objects, bool dummies, bool checkTime);                                                                                       // 0x5831a0
bool IsVehicleClass3_4cfb90(int id);                                                                                                                                                                                                                                  // 0x4cfb90
bool IsVehicleClass4_4cfbd0(int id);                                                                                                                                                                                                                                  // 0x4cfbd0
void* VehicleNew(unsigned size);                                                                                                                                                                                                                              // 0x71d270
void JoinCarWithRoadSystem(CVehicle* veh);                                                                                                                                                                                                                         // 0x4314d0

// The matrix is re-checked before every store (the original inlines the lazy allocation each time).
#define MATRIX_459220(e)                              \
    if ((e)->m_matrix == 0) {                         \
        (e)->AllocateMatrix();                        \
        (e)->m_placement.UpdateMatrix((e)->m_matrix); \
    }
// 0x459220
void CPickups::DoMoneyEffects(CEntity* entity) {
    float angle = (float)((float)(gTimeMs & 0x7ff) * 0.003056640736758709);
    float c = cosf(angle);
    float s = sinf(angle);
    MATRIX_459220(entity)
    entity->m_matrix->right.x = c;
    MATRIX_459220(entity)
    entity->m_matrix->right.y = s;
    MATRIX_459220(entity)
    entity->m_matrix->right.z = 0.0f;
    MATRIX_459220(entity)
    entity->m_matrix->up.x = -s;
    MATRIX_459220(entity)
    entity->m_matrix->up.y = c;
    MATRIX_459220(entity)
    entity->m_matrix->up.z = 0.0f;
    MATRIX_459220(entity)
    entity->m_matrix->at.x = 0.0f;
    MATRIX_459220(entity)
    entity->m_matrix->at.y = 0.0f;
    MATRIX_459220(entity)
    entity->m_matrix->at.z = 1.0f;
}
#undef MATRIX_459220

// 0x4596d0
void CPickups::PickedUpOyster() {
    AudioEngine.ReportFrontendAudioEvent(0xd, 0.0f, 1.0f);
    IncrementStat_572cd0(0xf3, 1.0f);
    gPlayerInfos[0].m_nMoney += 100;
    double cur = Func_56f540(0xf3);
    if (cur == (double)Func_56f540(0xf4)) {
        ShowGarageMessage_44aa80("OY_ALL", -1, 5000, -1);
        gPlayerInfos[0].m_nMoney += 100000;
        return;
    }
    int totI = (int)Func_56f540(0xf4);
    int curI = (int)Func_56f540(0xf3);
    ShowGarageMessage_44aa80("OY_ONE", (unsigned short)curI, 5000, (unsigned short)totI);
}

// 0x4597a0
void CPickups::PickedUpHorseShoe() {
    AudioEngine.ReportFrontendAudioEvent(0xd, 0.0f, 1.0f);
    IncrementStat_572cd0(0xf1, 1.0f);
    float ratio = 1000.0 / Func_56f540(0xf2);
    IncrementStat_572cd0(0xe9, ratio);
    gPlayerInfos[0].m_nMoney += 100;
    double cur = Func_56f540(0xf1);
    float tot2 = Func_56f540(0xf2);
    if (cur == (double)tot2) {
        ShowGarageMessage_44aa80("HO_ALL", -1, 5000, -1);
        gPlayerInfos[0].m_nMoney += 100000;
        return;
    }
    int totI = (int)Func_56f540(0xf2);
    int curI = (int)Func_56f540(0xf1);
    ShowGarageMessage_44aa80("HO_ONE", (unsigned short)curI, 5000, (unsigned short)totI);
}

// 0x459890
void CPickups::RemovePickupObjects() {
    for (int i = 0; i < 620; i++) {
        CPickup* p = &gPickups[i];
        if (p->m_nPickupType != 0 && p->m_pObject != 0) {
            if (p->m_pObject) {
                WorldRemove((CEntity*)p->m_pObject);
                if (p->m_pObject)
                    delete (CEntity*)p->m_pObject;
                p->m_pObject = 0;
            }
            p->m_nFlags &= ~8u;
        }
    }
}

// 0x4598e0
char CPickups::PlayerCanPickUpThisWeaponTypeAtThisMoment(int wt) {
    CWeaponInfo* wi = GetWeaponInfo_7771e0(wt, 1);
    unsigned char flags = (unsigned char)(wi->flags >> 1);
    if ((flags & 1) == 0) {
        CPlayerPed* ped = FindPlayerPed(-1);
        if (((CPed*)ped)->GetIntelligence()->GetTaskJetPack() != 0)
            return 0;
    }
    return 1;
}

// 0x4599e0
bool CPickups::TryToMerge_WeaponType(float x, float y, float z, int weaponType, char pickupType, int ammo, int unk) {
    (void)unk;
    int model = (GetWeaponInfo_7771e0(weaponType, 1))->model;
    for (int i = 0; i < 364; i++) {
        CPickup* p = &gPickups[i];
        if (p->m_nPickupType == (unsigned char)pickupType && (unsigned short)p->m_nModelIndex == model) {
            CVector pos, d;
            pos.x = p->m_vecPos.x * 0.125;
            pos.y = p->m_vecPos.y * 0.125;
            pos.z = p->m_vecPos.z * 0.125;
            d.x = pos.x - x;
            d.y = pos.y - y;
            d.z = pos.z - z;
            if (sqrtf(d.MagnitudeSqrInline()) < 3.0f) {
                gPickups[i].m_nAmmo += ammo;
                return true;
            }
        }
    }
    return false;
}

// CPlaceable::GetPosition / GetMatrix as the original inlines them
static inline CVector* PlaceablePos_458(CPlaceable* p) {
    return p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement;
}
static inline CMatrixLink* PlaceableMatrix_458(CPlaceable* p) {
    if (!p->m_matrix) {
        p->AllocateMatrix();
        p->m_placement.UpdateMatrix(p->m_matrix);
    }
    return p->m_matrix;
}

// 0x45a3a0
void CPickups::DoCollectableEffects(CEntity* entity) {
    CVector pos = *PlaceablePos_458(entity);
    const CVector& cam = *PlaceablePos_458(&gCamera);
    CVector d = {cam.x - pos.x, cam.y - pos.y, cam.z - pos.z};
    float dist = sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
    if (dist < 14.0) {
        float phase = (float)((gTimeMs + (uintptr_t)entity) & 0x7ff) * 0.003066406352445483;
        float sn = sinf(phase);
        float factor = (float)(0.5 + sn * 0.5);
        float intensity = (float)(((14.0 - dist) * factor) / 14.0);
        unsigned char c = (unsigned char)(int)(intensity * 255.0);
        StoreStaticShadow((uintptr_t)entity, 2, gShadowTextures_cdb2f0[5], &pos, 2.0f, 0.0f, 0.0f, -2.0f,
                         0, c, c, c, 4.0f, 1.0f, 40.0f, false, 0.0f);
        RegisterCorona((uintptr_t)entity, 0, c, c, c, 255, &pos, 0.6f, 40.0f, 9,
                       0, 0, 0, 0, 0.0f, 0, 1.5f, 0, 15.0f, 0, 0);
    }
    float angle = (float)((gTimeMs & 0xfff) * 0.0015283203683793545);
    float co = cosf(angle);
    float si = sinf(angle);
    PlaceableMatrix_458(entity)->right.x = co;
    PlaceableMatrix_458(entity)->right.y = si;
    PlaceableMatrix_458(entity)->right.z = 0.0f;
    PlaceableMatrix_458(entity)->up.x = -si;
    PlaceableMatrix_458(entity)->up.y = co;
    PlaceableMatrix_458(entity)->up.z = 0.0f;
    PlaceableMatrix_458(entity)->at.x = 0.0f;
    PlaceableMatrix_458(entity)->at.y = 0.0f;
    PlaceableMatrix_458(entity)->at.z = 1.0f;
}

// 0x45a6f0
void CPickups::DoMineEffects(CEntity* entity) {
    CVector pos = *PlaceablePos_458(entity);
    const CVector& cam = *PlaceablePos_458(&gCamera);
    CVector d = {cam.x - pos.x, cam.y - pos.y, cam.z - pos.z};
    float dist = sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
    if (dist < 20.0f) {
        float phase = (float)((gTimeMs + (uintptr_t)entity) & 0x1ff) * 0.012265625409781933;
        float sn = sinf(phase);
        float factor = (float)(0.5 + sn * 0.5);
        float intensity = (float)(((20.0 - dist) * factor) / 20.0);
        unsigned char c = (unsigned char)(int)(intensity * 64.0);
        StoreStaticShadow((uintptr_t)entity, 2, gShadowTextures_cdb2f0[5], &pos, 2.0f, 0.0f, 0.0f, -2.0f,
                         0, c, 0, 0, 4.0f, 1.0f, 40.0f, false, 0.0f);
        RegisterCorona((uintptr_t)entity, 0, c, 0, 0, 255, &pos, 0.6f, 40.0f, 9,
                       0, 0, 0, 0, 0.0f, 0, 1.5f, 0, 15.0f, 0, 0);
    }
    float angle = (float)((gTimeMs & 0xfff) * 0.0015283203683793545);
    float co = cosf(angle);
    float si = sinf(angle);
    PlaceableMatrix_458(entity)->right.x = co;
    PlaceableMatrix_458(entity)->right.y = si;
    PlaceableMatrix_458(entity)->right.z = 0.0f;
    PlaceableMatrix_458(entity)->up.x = -si;
    PlaceableMatrix_458(entity)->up.y = co;
    PlaceableMatrix_458(entity)->up.z = 0.0f;
    PlaceableMatrix_458(entity)->at.x = 0.0f;
    PlaceableMatrix_458(entity)->at.y = 0.0f;
    PlaceableMatrix_458(entity)->at.z = 1.0f;
}

// 0x45ab50
bool CPickups::TestForPickupsInBubble(float x, float y, float z, float radius) {
    for (int i = 0; i < 620; i++) {
        CPickup* p = &gPickups[i];
        CVector q = {p->m_vecPos.x * 0.125, p->m_vecPos.y * 0.125, p->m_vecPos.z * 0.125};
        CVector d = {q.x - x, q.y - y, q.z - z};
        if (sqrtf(d.x * d.x + d.y * d.y + d.z * d.z) < radius)
            return true;
    }
    return false;
}

// 0x45ac00
char CPickups::GivePlayerGoodiesWithPickUpMI(short model, int player) {
    CPlayerPed* ped;
    if (player > 0)
        ped = gPlayerInfos[player].m_ped;
    else
        ped = gPlayerInfos[gPlayerIndex].m_ped;
    if (model == (short)gModel_93fe44) {
        CPlayerPedData* pdata = ped->m_playerData;
        pdata->m_nPlayerFlags |= 2;
        ped->m_playerData->m_nAdrenalineEndTime = gTimeMs + 20000;
        ped->ResetSprintEnergy();
        AudioEngine.ReportFrontendAudioEvent(9, 0.0f, 1.0f);
        return 1;
    }
    if (model == (short)gPickupModel_93fe48) {
        ped->m_fArmour = (float)gPlayerInfos[player].m_nMaxArmour;
        AudioEngine.ReportFrontendAudioEvent(10, 0.0f, 1.0f);
        return 1;
    }
    if (model == (short)g_93fe4c) {
        AudioEngine.ReportFrontendAudioEvent(0xb, 0.0f, 1.0f);
        return 1;
    }
    if (model == (short)gPickupModel_93fe50) {
        unsigned delta = (unsigned)((float)gPlayerInfos[player].m_nMaxHealth - ped->m_fHealth);
        Func_573e70(delta);
        ped->m_fHealth = (float)gPlayerInfos[player].m_nMaxHealth;
        AudioEngine.ReportFrontendAudioEvent(8, 0.0f, 1.0f);
        return 1;
    }
    if (model == (short)gModel_93fe54) {
        AudioEngine.ReportFrontendAudioEvent(0xb, 0.0f, 1.0f);
        return 1;
    }
    if (model == (short)gPickupModel_93fe58) {
        // the original asks the player ped twice (the second time only when the level is not below 0)
        int lvl = ((CPed*)FindPlayerPed(-1))->GetWantedLevel() - 1;
        if (lvl < 0)
            lvl = 0;
        else
            lvl = ((CPed*)FindPlayerPed(-1))->GetWantedLevel() - 1;
        ((CPed*)FindPlayerPed(0))->SetWantedLevel(lvl);
        IncrementStat_572cd0(0xb6, 1.0f);
        AudioEngine.ReportFrontendAudioEvent(0xb, 0.0f, 1.0f);
        return 1;
    }
    if (model == (short)gPickupModel_93fe5c) {
        AudioEngine.ReportFrontendAudioEvent(0xb, 0.0f, 1.0f);
        return 1;
    }
    if (model == 0x172) {
        CTaskSimpleJetPack* task = new CTaskSimpleJetPack(0, 1.0f, 0, 0);
        CEventScriptCommand ev(3, (CTask*)task, false);
        CEventGroup* evGroup = ped->m_intelligence->GetEventGroup();
        evGroup->Add(&ev, false);
        AudioEngine.ReportFrontendAudioEvent(0xb, 0.0f, 1.0f);
        return 1;
    }
    if (model == (short)gModel_93ffdc) {
        CPickups::PickedUpOyster();
        return 1;
    }
    if (model == (short)g_93ffe0) {
        CPickups::PickedUpHorseShoe();
        return 1;
    }
    return 0;
}

// 0x45b1b0
void CPickups::PictureTaken() {
    float bestDist = 10000.0f;
    int bestIdx = -1;
    for (int i = 0; i < 620; i++) {
        CPickup* p = &gPickups[i];
        if (p->m_nPickupType != 0x14)
            continue;
        const CVector& cam = *gCamera.GetPosition();
        CVector pos;
        pos.x = p->m_vecPos.x * 0.125f;
        pos.y = p->m_vecPos.y * 0.125f;
        pos.z = p->m_vecPos.z * 0.125f;
        float dx = pos.x - cam.x;
        float dy = pos.y - cam.y;
        float dz = pos.z - cam.z;
        float dist = sqrtf(dx * dx + dy * dy + dz * dz);
        if (dist < (70.0 / gCamera.FindCamFOV()) * 40.0) {
            if (gCamera.IsSphereVisibleM(&pos, 0.5f, gCamMat) ||
                (g_bfcdb8 && gCamera.IsSphereVisibleM(&pos, 0.5f, gCamMatrix2))) {
                if (dist < bestDist) {
                    bestDist = dist;
                    bestIdx = i;
                }
            }
        }
    }
    if (bestIdx >= 0) {
        CPickup* p = &gPickups[bestIdx];
        p->Remove();
        gPlayerInfos[0].m_nMoney += 100;
        AudioEngine.ReportFrontendAudioEvent(0xd, 0.0f, 1.0f);
        IncrementStat_572cd0(0xe7, 1.0f);
        float cur = Func_56f540(0xe7);
        float total = Func_56f540(0xe8);
        if ((double)cur == (double)total) {
            ShowGarageMessage_44aa80("SN_ALL", -1, 5000, -1);
            gPlayerInfos[gPlayerIndex].m_nMoney += 100000;
            return;
        }
        int totI = (int)Func_56f540(0xe8);
        int curI = (int)Func_56f540(0xe7);
        ShowGarageMessage_44aa80("SN_ONE", curI, totI, 5000);
    }
}

// 0x45b5d0
void CPickups::ReInit() {
    ms_NumMessages = 0;
    for (int i = 0; i < 620; i++) {
        if (gPickups[i].m_nPickupType != 0)
            gPickups[i].Remove();
    }
    CPickups::Init();
}

// 0x45d0c0
void CPickups::CreateSomeMoney(CVector pos, int money) {
    int count = money / 20 + 1;
    if (count >= 7)
        count = 7;
    int perPickup = money / count;
    for (int i = 0; i < count; i++) {
        float a = (float)(rand() & 0xff) * 0.024543693f;
        pos.x += sinf(a) * 1.5f;
        a = (float)(rand() & 0xff) * 0.024543693f;
        pos.y += cosf(a) * 1.5f;
        bool found;
        pos.z = GroundZ(pos.x, pos.y, pos.z, &found, 0) + 0.5f;
        if (found) {
            int bonus = rand() & 3;
            CPickups::GenerateNewOne(pos, gPickupModel_93fe24, 8, perPickup + bonus, 0, false, 0);
        }
    }
}

// 0x45d1e0
void CPickups::CreatePickupCoorsCloseToCoors(float x, float y, float z, float* outX, float* outY, float* outZ) {
    for (int attempt = 0; attempt < 32; attempt++) {
        float angle = (float)(rand() & 0xff) * 0.024543693;
        float px = x + (float)sin(angle) * 1.5;
        float py = y + (float)cos(angle) * 1.5;
        bool found = false;
        float pz = GroundZ(px, py, z, &found, 0) + 0.5f;
        if (found) {
            CVector start;
            start.x = x;
            start.y = y;
            start.z = z + 0.5f;
            CVector diff;
            diff.x = px - start.x;
            diff.y = py - start.y;
            diff.z = pz - start.z;
            float len = sqrtf(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
            float scale = (len + 0.3f) / len;
            CVector end;
            end.x = start.x + diff.x * scale;
            end.y = start.y + diff.y * scale;
            end.z = start.z + diff.z * scale;
            CVector pPos;
            FindPlayerCoors_560ce0(&pPos, -1);
            float dx = px - pPos.x;
            float dy = py - pPos.y;
            float pDist = sqrtf(dx * dx + dy * dy);
            bool ok = false;
            if (pDist > 2.0f) {
                if (attempt > 16 || !CPickups::TestForPickupsInBubble(px, py, pz, 1.5f))
                    ok = true;
            } else if (attempt > 16) {
                ok = true;
            }
            if (ok) {
                bool checkDyn = attempt < 16;
                if (IsLineOfSightClear(&end, &start, true, checkDyn, false, checkDyn, false, false, false)) {
                    CVector probe = {px, py, pz};
                    if (attempt > 16 ||
                        TestSphereAgainstWorld(probe, 0.3f, 0, false, true, false, false, false, false) == 0) {
                        *outX = px;
                        *outY = py;
                        *outZ = pz;
                        return;
                    }
                }
            }
        }
    }
    *outX = x;
    *outY = y;
    *outZ = z + 0.3f;
}

// 0x45d9e0
void CPed::DropWeapons_45d9e0() {
    if ((this->m_nPedFlags & 0x100) != 0 || (this->field_474 & 0x200) != 0)
        return;
    CWeapon* slot = m_weapons;
    for (int i = 0; i < 13; i++, slot++) {
        int wt = slot->type;
        if (wt != 0 && wt != 0x28 && (slot->total != 0 || slot->Func_76dcb0() != 0)) {
            float x, y, z;
            CreateDeadPedPickupCoors(&x, &y, &z);
            z += 0.5;
            int maxAmmo = (int)(gDefaultAmmo_914878[wt] >> 1);
            int ammo = slot->total < maxAmmo ? slot->total : maxAmmo;
            if (!CPickups::TryToMerge_WeaponType(x, y, z, wt, 4, ammo, 0)) {
                unsigned char pType = (this->field_478 & 0x80000) ? 0x16 : 4;
                int model = (GetWeaponInfo_7771e0(wt, 1))->model;
                CVector pos = {x, y, z};
                CPickups::GenerateNewOne(pos, (short)model, pType, ammo, 0, false, 0);
            }
        }
    }
    RemoveAllWeapons();
}

// 0x45de00
// sic: the original clears al on every exit (found or not), so this always returns false
bool Func_45de00(void* vehicle) {
    for (int i = 0; i < 16; i += 4) {
        if (gPlaybackGoingOn[i] != 0 && gVehicleForPlayback[i] == vehicle)
            return false;
        if (gPlaybackGoingOn[i + 1] != 0 && gVehicleForPlayback[i + 1] == vehicle)
            return false;
        if (gPlaybackGoingOn[i + 2] != 0 && gVehicleForPlayback[i + 2] == vehicle)
            return false;
        if (gPlaybackGoingOn[i + 3] != 0 && gVehicleForPlayback[i + 3] == vehicle)
            return false;
    }
    return false;
}

// 0x45e380
void Func_45e380(CVehiclePoolSlot* vehicle, float dist) {
    int idx = 0;
    for (; idx < 16; idx += 4) {
        if (gPlaybackGoingOn[idx] != 0 && gVehicleForPlayback[idx] == vehicle)
            break;
        if (gPlaybackGoingOn[idx + 1] != 0 && gVehicleForPlayback[idx + 1] == vehicle) {
            idx += 1;
            break;
        }
        if (gPlaybackGoingOn[idx + 2] != 0 && gVehicleForPlayback[idx + 2] == vehicle) {
            idx += 2;
            break;
        }
        if (gPlaybackGoingOn[idx + 3] != 0 && gVehicleForPlayback[idx + 3] == vehicle) {
            idx += 3;
            break;
        }
    }
    CVehicleStateEachFrame* base = gPlaybackBuffer[idx];
    unsigned int* offp = &gPlaybackIndex[idx];
    CVehicleStateEachFrame* curFrame = base + *offp / sizeof(CVehicleStateEachFrame);
    while (true) {
        if (dist > 0.0f) {
            if (*offp >= (unsigned int)gPlaybackBufferSize[idx] - 0x20)
                break;
            CVector* p0 = &curFrame->pos;
            *offp += 0x20;
            curFrame = base + *offp / sizeof(CVehicleStateEachFrame);
            CVector* p1 = &curFrame->pos;
            float dx = p0->x - p1->x, dy = p0->y - p1->y, dz = p0->z - p1->z;
            dist -= sqrtf(dx * dx + dy * dy + dz * dz);
            if (dist <= 0.0f)
                break;
        } else {
            if (*offp < 0x21)
                break;
            CVector* p0 = &curFrame->pos;
            *offp -= 0x20;
            curFrame = base + *offp / sizeof(CVehicleStateEachFrame);
            CVector* p1 = &curFrame->pos;
            float dx = p0->x - p1->x, dy = p0->y - p1->y, dz = p0->z - p1->z;
            dist += sqrtf(dx * dx + dy * dy + dz * dz);
            if (dist >= 0.0f)
                break;
        }
    }
    gPlaybackRunningTime[idx] = (float)curFrame->time;
    if (gUseCarAI[idx] != 0) {
        RestoreFrame_45e0c0(gVehicleForPlayback[idx], base + *offp / sizeof(CVehicleStateEachFrame), false);
        gVehicleForPlayback[idx]->ProcessControlCollisionCheck(0); // vtable slot 23
    }
}

// 0x45e520
void Func_45e520(int* count) {
    if (*count > 1) {
        for (int i = 0; i < *count - 1; i++) {
            gTempIndices[i * 2] = (short)i;
            gTempIndices[i * 2 + 1] = (short)(i + 1);
        }
        if (RwIm3DTransform(gTempVerts, (unsigned)*count, 0, 0) != 0) {
            RwIm3DRenderIndexedPrimitive(1, ((short*)gTempIndices), *count * 2 - 2);
            RwIm3DEnd();
        }
    }
    *count = 0;
}

// 0x45ea40
void Func_45ea40(void* vehicle) {
    int idx = 0;
    for (; idx < 16; idx++) {
        if (gPlaybackGoingOn[idx] != 0 && gVehicleForPlayback[idx] == vehicle)
            break;
    }
    gUseCarAI[idx] = 1;
    CVehicle* v = (CVehicle*)vehicle;
    v->m_autoPilot.m_nCarMission = 0x22;
    Func_45e900(idx, *PosOf_45b((CPlayerPed*)vehicle));
    v->m_physicalFlags &= ~4u;
    ((CVehicle*)vehicle)->ProcessControlCollisionCheck(0); // vtable slot 23
    v->m_typeStatus = (v->m_typeStatus & 7) | 0x18;
}

// 0x45eb10
void Func_45eb10(CVehiclePoolSlot* vehicle) {
    int idx = 0;
    for (; idx < 16; idx += 4) {
        if (gPlaybackGoingOn[idx] != 0 && gVehicleForPlayback[idx] == vehicle)
            break;
        if (gPlaybackGoingOn[idx + 1] != 0 && gVehicleForPlayback[idx + 1] == vehicle) {
            idx += 1;
            break;
        }
        if (gPlaybackGoingOn[idx + 2] != 0 && gVehicleForPlayback[idx + 2] == vehicle) {
            idx += 2;
            break;
        }
        if (gPlaybackGoingOn[idx + 3] != 0 && gVehicleForPlayback[idx + 3] == vehicle) {
            idx += 3;
            break;
        }
    }
    if (idx < 16) {
        CVehicle* v = gVehicleForPlayback[idx];
        v->m_physicalFlags &= ~4u;
        RestoreFrame_45e0c0(v, gPlaybackBuffer[idx] + gPlaybackBufferSize[idx] / (int)sizeof(CVehicleStateEachFrame) - 1, false);
        v->ProcessControlCollisionCheck(0); // vtable slot 23
        gVehicleForPlayback[idx] = 0;
        gPlaybackBuffer[idx] = 0;
        gPlaybackBufferSize[idx] = 0;
        gPlaybackGoingOn[idx] = 0;
        v->m_autoPilot.m_vehicleRecordingId = (char)0xff;
        int recSlot = gPlayBackStreamingIndex[idx];
        CPath* entry = &gStreamingArray[recSlot];
        entry->m_nRefCount -= 1;
        if (entry->m_nRefCount == 0) {
            RwFree(entry->m_pData);
            entry->m_pData = 0;
            RemoveModel_408cd0(recSlot + 0x649b);
        }
    }
}

// 0x45f0a0
void Func_45f0a0(float x, float y, float z, float angle, short model) {
    CVehicle* veh = 0;
    if (IsVehicleClass3_4cfb90(model)) {
        void* mem = VehicleNew(0xa18);
        if (mem)
            veh = ::new (mem) CHeli(model, 2);
    } else if (IsVehicleClass4_4cfbd0(model)) {
        void* mem = VehicleNew(0xa04);
        if (mem)
            veh = ::new (mem) CPlane(model, 2); // sic: the model test is IsBikeModel (0x4cfbd0), the ctor is the plane's (0x6fdb00)
    } else {
        void* mem = VehicleNew(0x988);
        if (mem)
            veh = ::new (mem) CAutomobile(model, 2, true);
    }
    bool found = false;
    float groundZ = GroundZ(x, y, z + 1.0f, &found, 0);
    float height = veh->GetDistanceFromCentreOfMassToBase();
    veh->m_matrix->SetRotateZOnly(angle);
    CEntity* ent = (CEntity*)veh;
    if (ent->m_matrix) {
        ent->m_matrix->pos.x = x;
        ent->m_matrix->pos.y = y;
        ent->m_matrix->pos.z = groundZ + height;
    } else {
        ent->m_placement.x = x;
        ent->m_placement.y = y;
        ent->m_placement.z = groundZ + height;
    }
    CVehicle* v = veh;
    v->m_vehicleFlagBytes[0] |= 8;
    v->m_typeStatus = (v->m_typeStatus & 7) | 0x40;
    JoinCarWithRoadSystem(veh);
    v->m_autoPilot.m_speed = 0.0f;
    v->m_autoPilot.m_nCarMission = 0;
    v->m_autoPilot.m_nTempAction = 0;
    v->m_autoPilot.m_nCarDrivingStyle = 0;
    v->m_autoPilot.m_nCruiseSpeed = 9;
    v->m_autoPilot.m_nCurrentLane = 0;
    v->m_autoPilot.m_nNextLane = 0;
    if ((v->m_vehicleLowerFlagBytes[1] & 2) == 0)
        v->m_vehicleFlagBytes[0] |= 0x10;
    else
        v->m_vehicleFlagBytes[0] &= ~0x10;
    WorldAdd((CEntity*)veh);
    CVehicle* curVeh = FindPlayerVehicle(-1, false);
    if (curVeh)
        curVeh->m_typeStatus = (curVeh->m_typeStatus & 7) | 0x48;
    unsigned int pIdx = gPlayerIndex;
    gPlayerInfos[pIdx].m_pRemoteVehicle = veh;
    veh->RegisterReference(&gPlayerInfos[pIdx].m_pRemoteVehicle);
    gCamera.TakeControl(veh, 0x12, 1, 1);
    gCamera.Func_518960(1);
}

// 0x45f2b0
void Func_45f2b0(CVehiclePoolSlot* vehicle) {
    bool hadOther = false;
    if (gPlayerInfos[gPlayerIndex].m_pRemoteVehicle) {
        CVehicle* oldVeh = gPlayerInfos[gPlayerIndex].m_pRemoteVehicle;
        oldVeh->m_typeStatus = (oldVeh->m_typeStatus & 7) | 0x18;
        if (gPlayerInfos[gPlayerIndex].m_pRemoteVehicle != vehicle)
            hadOther = true;
    }
    CVehicle* v = (CVehicle*)vehicle;
    v->m_vehicleFlagBytes[0] |= 8;
    v->m_autoPilot.m_speed = 9.0f;
    v->m_typeStatus = (v->m_typeStatus & 7) | 0x40;
    unsigned char flags = v->m_vehicleFlagBytes[0];
    v->m_autoPilot.m_nCarMission = 0;
    v->m_autoPilot.m_nTempAction = 0;
    v->m_autoPilot.m_nCarDrivingStyle = 0;
    v->m_autoPilot.m_nCruiseSpeed = 9;
    v->m_autoPilot.m_nCurrentLane = 0;
    v->m_autoPilot.m_nNextLane = 0;
    if ((v->m_vehicleLowerFlagBytes[1] & 2) == 0)
        flags |= 0x10;
    else
        flags &= ~0x10;
    v->m_vehicleFlagBytes[0] = flags;
    if (FindPlayerVehicle(-1, false)) {
        CVehicle* curVeh = FindPlayerVehicle(-1, false);
        curVeh->m_typeStatus = (curVeh->m_typeStatus & 7) | 0x48;
    }
    if (gPlayerInfos[gPlayerIndex].m_pRemoteVehicle)
        gPlayerInfos[gPlayerIndex].m_pRemoteVehicle->CleanUpOldReference(&gPlayerInfos[gPlayerIndex].m_pRemoteVehicle);
    gPlayerInfos[gPlayerIndex].m_pRemoteVehicle = (CVehicle*)vehicle;
    ((CVehicle*)vehicle)->RegisterReference(&gPlayerInfos[gPlayerIndex].m_pRemoteVehicle);
    gCamera.TakeControl((CPhysical*)vehicle, 0x12, hadOther ? 2 : 1, 1);
    gCamera.Func_518960(1);
}
