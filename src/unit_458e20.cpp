#include "Object.h"
#include "Weapon.h"
#include "DraftArg.h"
#include "Ped.h"
#include "PlayerPed.h"
#include "AudioEngine.h"
#include "Weapon.h"
#include "Vehicle.h"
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
#include "Rgba_72f340.h"
#include "StaticObjects.h"

// Unit 0x458e20-0x45f3e0 (split from unit_44ac20.cpp; start: low objmap boundary, after the path-node
// accessors): pickups (0x459b80..0x45b650), car recordings (0x45e5b0).
class SUnk_9f02f2;

class SUnk_9f02ee { // placeholder: struct array element, size 0x20
public:
    short field_0; // +0x0
    char pad_2[0x2];
    unsigned short field_4; // +0x4
    char pad_6[0x1a];
};

class SUnk_9f02f2 { // placeholder: struct array element, size 0x20
public:
    unsigned short field_0; // +0x0
    char pad_2[0x1e];
};
extern SUnk_9f02f2 g_9f02f2[]; // 0x9f02f2

struct CRec_9f02dc {
    int a;
    char pad[0x12];
    short b;
    char c;
    char pad2[7];
}; // 0x20 bytes
extern short g_9f0090_458;            // 0x9f0090
extern CRec_9f02dc gRecs_9f02dc[620]; // 0x9f02dc
extern int gList_9f0040[20];          // 0x9f0040
extern short g_9f003c_458;            // 0x9f003c
extern char g_914870_458;             // 0x914870
struct CPickup_459 {
    bool IsVisible();
    void GiveUsAPickUpObject(void** obj, int slot);    // 0x45af10
    void Remove();                                     // 0x459b20
    CVector* GetPosn(CVector* out);                    // 0x458d50 position (shorts of 1/8)
    bool IsHidden();                                   // 0x4590c0
    void Func_459000(CEntity* ped);                    // 0x459000
    void Func_459090();                                // 0x459090
    bool Update(char* ped, char* vehicle, int player); // 0x45baa0
    int field_0;
    void* object;
    int ammo;
    int timer;
    short x, y, z;
    short money;
    short model;
    unsigned short ref;
    unsigned char type;
    unsigned char flags;
    short pad_1e;
};
extern CPickup_459 gPickups[620]; // 0x9f02d8
extern SUnk_9f02ee g_9f02ee[];    // 0x9f02ee
// 0x458e20
void Func_458e20() {
    g_9f0090_458 = 0;
    for (int i = 0; i < 620; i++) {
        gRecs_9f02dc[i].c = 0;
        gRecs_9f02dc[i].b = 1;
        gRecs_9f02dc[i].a = 0;
    }
    for (int i = 0; i < 20; i++)
        gList_9f0040[i] = 0;
    g_9f003c_458 = 0;
    g_914870_458 = 10;
}

extern int gList_9f0040[20];             // 0x9f0040
extern unsigned short gModel_93fe48_458; // 0x93fe48
extern unsigned short gModel_93fe50_458; // 0x93fe50
extern unsigned short gModel_93fe44;     // 0x93fe44
struct CModelInfoV_458 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual char GetModelType();
    char pad_4[0x20]; // +0x4
    int field_24;     // +0x24 the weapon type, for a model of type 4 (CWeaponModelInfo, 0x28 bytes: unit_4ce300.cpp)
};
extern CModelInfoV_458* gModelInfos_458[20000]; // 0xb12818
// the weapon type of a pickup model: 0x30 for 0x93fe48 / 0x93fe44, 0x2f for 0x93fe50 / 0x172, a weapon
// model's +0x24, else 0
// 0x458ec0
int GetWeaponModelForPickup(int type) {
    return GetWeaponInfo_7771e0(type, 1)->model;
}

// 0x458ee0
int GetWeaponTypeForPickupModel_458ee0(int model) {
    if (model == gModel_93fe48_458)
        return 0x30;
    if (model == gModel_93fe50_458)
        return 0x2f;
    if (model == gModel_93fe44)
        return 0x30;
    if (model == 0x172)
        return 0x2f;
    if (model != -1) {
        CModelInfoV_458* mi = gModelInfos_458[model];
        if (mi->GetModelType() == 4)
            return mi->field_24;
    }
    return 0;
}

// clears the first entry equal to v
// 0x458f50
bool RemoveFromList(int v) {
    for (unsigned i = 0; i < 20; i++)
        if (gList_9f0040[i] == v) {
            gList_9f0040[i] = 0;
            return true;
        }
    return false;
}

extern char g_bd6f3d;                           // 0xbd6f3d
extern short gModel_93fe5c_4590, gModel_93fe7c; // 0x93fe5c, 0x93fe7c
extern char g_bfc485;                           // 0xbfc485
char Func_469de0_4590();                        // 0x469de0
char Func_43fa60_4590();                        // 0x43fa60
char Func_54d7c0();                             // 0x54d7c0
char Func_54d720();                             // 0x54d720
int Func_444000();                              // 0x444000
int Func_458ee0_4590(int model);                // 0x458ee0
char Func_76dd30_4590(int a);                   // 0x76dd30
char* FindPlayerPed_4590(int player);           // 0x560ee0
char* GetWeaponInfo_4590(int type, int skill);  // 0x7771e0
extern unsigned short gDefaultAmmo_914878[];    // 0x914878
// (not for type 1) a weapon pickup of slot 3, 4 or 5 gives the ped its weapon with the stored ammo (or,
// the first time, the default ammo) and a sound; the ammo is used up
// 0x459000
void CPickup_459::Func_459000(CEntity* ped) {
    CEntity* o = (CEntity*)object;
    int w = GetWeaponTypeForPickupModel_458ee0(o->m_modelIndex);
    int slot = *(int*)(GetWeaponInfo_4590(w, 1) + 0x14);
    if (type == 1 || (slot != 3 && slot != 4 && slot != 5))
        return;
    if (ammo)
        ((CPed*)ped)->AddWeaponAmmo(w, ammo);
    else {
        if (flags & 2)
            goto done;
        ((CPed*)ped)->AddWeaponAmmo(w, gDefaultAmmo_914878[w]);
    }
    AudioEngine.ReportFrontendAudioEvent(6, 0.0f, 1.0f);
done:
    flags |= 2;
    ammo = 0;
}

void WorldRemove_4590(void* e); // 0x57c480
struct CEntityV_4590 {
    virtual void DeletingDtor(int flags);
};
// the pickup's object leaves the world and is deleted
// 0x459090
void CPickup_459::Func_459090() {
    if (!object)
        return;
    WorldRemove_4590(object);
    if (object)
        ((CEntityV_4590*)object)->DeletingDtor(1);
    object = 0;
}

// the pickup is not to be shown now (several model / type / game state conditions, and two places for
// model 0x93fe7c)
// 0x4590c0
bool CPickup_459::IsHidden() {
    if (g_bd6f3d)
        return true;
    if (model == gModel_93fe5c_4590 && (Func_469de0_4590() || Func_43fa60_4590() || !Func_54d7c0()))
        return true;
    if (type == 0x15 && FindPlayerPed_4590(1))
        return true;
    if (model == gModel_93fe7c && Func_54d720()) {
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
    if (g_bfc485 && type != 0x10 && model != 0x16e)
        return true;
    if (Func_444000() && !Func_76dd30_4590(Func_458ee0_4590(model)))
        return true;
    return false;
}

// queued pickup texts (0x24 each at 0x9f0098, count 0x9f0090): position, scale, colour, flags (bit 1:
// text is a key with numbers), a money value or a text
struct CPickupText_459 {
    float x, y;
    int weapon;
    float w, h;
    unsigned char r, g, b, a;
    unsigned char flags, ammunition, pad[2];
    int value;
    const char* text;
};
extern CPickupText_459 gPickupTexts_9f0098[];                                                                 // 0x9f0098
extern unsigned short gNumPickupTexts_9f0090;                                                                 // 0x9f0090
extern char g_bfe9b0[];                                                                                       // 0xbfe9b0
extern unsigned short gGxtBuf_ca7c48[];                                                                       // 0xca7c48
extern int gScreenW;                                                                                          // 0xca3db0
void InsertNumbersInString_459(const char* s, int a, int b, int c, int d, int e, int f, unsigned short* out); // 0x6cb9c0
void GxtStrcpy(const char* s, unsigned short* out);                                                           // 0x735c40
void Font_736e80(int a);                                                                                      // 0x736e80
void Font_736e90(int a, int b);                                                                               // 0x736e90
void FontSetScale(float w, float h);                                                                          // 0x736c00
void Font_736ef0(int a);                                                                                      // 0x736ef0
void Font_736d80(float a);                                                                                    // 0x736d80
void FontSetColor(CRGBA_72f340 c);                                                                            // 0x736ca0
void Font_736d30(int a);                                                                                      // 0x736d30
void PrintString(float x, float y, const unsigned short* s);                                                  // 0x738180
// draws and clears the queued pickup texts ("$value" for money)
// 0x4593a0
void RenderPickupTexts() {
    unsigned short n = gNumPickupTexts_9f0090;
    if (n < 1)
        return;
    CPickupText_459* t = gPickupTexts_9f0098;
    for (short i = 0; i < (int)n; i++, t++) {
        const unsigned short* s;
        if (t->value == 0) {
            if (t->text == 0)
                continue;
            if (t->flags & 2) {
                InsertNumbersInString_459(t->text, 0, 0, 0, 0, 0, 0, gGxtBuf_ca7c48);
                s = gGxtBuf_ca7c48;
            } else
                s = (const unsigned short*)t->text;
        } else {
            sprintf(g_bfe9b0, "$%d", t->value);
            GxtStrcpy(g_bfe9b0, gGxtBuf_ca7c48);
            s = gGxtBuf_ca7c48;
        }
        {
            Font_736e80(1);
            Font_736e90(0, 0);
            float lim = (float)(gScreenW / 640);
            float h = t->h / 30.0;
            if (lim < h)
                h = lim;
            float w = t->w / 30.0;
            if (lim < w)
                w = lim;
            FontSetScale(w, h);
            Font_736ef0(0);
            Font_736d80((float)gScreenW);
            FontSetColor(CRGBA_72f340(t->r, t->g, t->b, t->a));
            Font_736d30(3);
            PrintString(t->x, t->y, s);
        }
        n = gNumPickupTexts_9f0090;
    }
    gNumPickupTexts_9f0090 = 0;
}

// 0x459680
int Func_459680(int a0) { return g_9f02f2[a0].field_0 << 16 | a0; }

// Pickups (0x20 each at 0x9f02d8, 620): +0 ?, object +4, ammo +8, timer +0xc, position * 8 +0x10..
// +0x14, money +0x16, model +0x18, reference +0x1a, type +0x1c, flags +0x1d. Fields by offset.
extern char gCameraPlaceable_bfc448[];  // 0xbfc448 (camera placeable: position +4, matrix +0x14)
extern short gPickupIds_9f02f2[][0x10]; // 0x9f02f2: +0x12 of each 0x20-byte pickup at 0x9f02e0
// pickup index of a handle (index | id << 16), -1 when stale
// 0x4596a0
int GetActualPickupIndex(int handle) {
    int i;
    if (handle == -1 || (i = handle & 0xffff, (short)((unsigned)handle >> 16) != gPickupIds_9f02f2[i][0]))
        i = -1;
    return i;
}

void ClearBlip(int type, int handle); // 0x5a52d0
struct CEntityV_459 {
    virtual void DeletingDtor(int flags);
};
void WorldRemove_459(void* e); // 0x57c480

// 0x459540
CPickup_459* FindPickupForObject_459540(void* object) {
    int index = 0;
    for (CRec_9f02dc* pickup = gRecs_9f02dc; (intptr_t)pickup < (intptr_t)(gRecs_9f02dc + 620); ++pickup, ++index)
        if (pickup->c && pickup->a == (intptr_t)object)
            return &gPickups[index];
    return gPickups;
}
// text key of a pickup message: 1 PROP_3, 2 PROP_4, else FESZ_CA
// 0x459970
const char* GetPropertyKey_459970(int i) {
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
int PickupPropertyType(const char* name) {
    if (!name)
        return 0;
    if (_stricmp("PROP_3", name) == 0)
        return 1;
    return _stricmp("PROP_4", name) == 0 ? 2 : 0;
}

// 0x459ae0
void Func_459ae0(int a0, short a1) {
    if (a0 != -1) {
        int idx = a0 & 65535;
        unsigned short hi = (unsigned short)((unsigned)a0 >> 16);
        if (hi == g_9f02ee[idx].field_4 && idx != -1) {
            g_9f02ee[idx].field_0 = a1;
        }
        return;
    } else {
        return;
    }
}

// 0x459b20
void CPickup_459::Remove() {
    unsigned i = (unsigned)(this - gPickups);
    ClearBlip(7, (unsigned)g_9f02f2[i].field_0 << 16 | i);
    if (object) {
        WorldRemove_459(object);
        if (object)
            ((CEntityV_459*)object)->DeletingDtor(1);
        object = 0;
    }
    flags |= 1;
    type = 0;
}

// within 100 units (2d) of the camera
// 0x459b80
bool CPickup_459::IsVisible() {
    float px = x * 0.125f, py = y * 0.125f;
    char* m = *(char**)(gCameraPlaceable_bfc448 + 0x14);
    float* c = m ? (float*)(m + 0x30) : (float*)(gCameraPlaceable_bfc448 + 4);
    float dx = c[0] - px, dy = c[1] - py;
    return sqrtf(dx * dx + dy * dy) < 100.0;
}

extern CPlaceable gPickupCamera_459;           // 0xbfc448
extern unsigned char gActiveCam;               // 0xbfc4a1
extern char gCams[][0x238];                    // 0xbfc5c8
extern unsigned char gClockHours;              // 0xbfd4c7
extern unsigned gPickupTime_459;               // 0xc0fd74
extern unsigned char gPickupColours_459[][8];  // 0x9148d8
extern unsigned short gPickupHealthModel_459;  // 0x93fe48
extern unsigned short g_93fe4c;                // 0x93fe4c
extern unsigned short gPickupModel_93fe50_459; // 0x93fe50
extern unsigned short gPickupModel_93fe54_459; // 0x93fe54
extern unsigned short gModelId_93fe58;         // 0x93fe58
extern unsigned short gPickupModel_93fe5c_459; // 0x93fe5c
extern unsigned short gPickupModel_93fe60_459; // 0x93fe60
extern unsigned short gPickupModel_93fe68;     // 0x93fe68
extern unsigned short g_93fe6c;                // 0x93fe6c
extern unsigned short gPickupModel_93fe70_459; // 0x93fe70
extern unsigned short gPickupModel;            // 0x93fe74
extern unsigned short gPickupModel_93fe78_459; // 0x93fe78
extern char* gPickupRenderModels_459[];        // 0xb12818
extern CText gText_45b;                        // 0x949960
bool PickupSpecialCoronaZone();                // 0x742760
bool CalcScreenCoors(CVector* in, CVector* out, float* w, float* h, bool checkFar,
                     bool checkNear); // 0x7539f0
void RegisterCorona(unsigned id, void* entity, unsigned char r, unsigned char g,
                    unsigned char b, unsigned char a, CVector* pos, float size, float farClip, unsigned char texture,
                    char flare, char reflection, char checkObstacles, char unk, float angle, char longDistance,
                    float nearClip, char fadeState, float fadeSpeed, char onlyFromBelow, char reflectionDelay); // 0x7310c0

// 0x459c10
void Func_459c10_545(void* object) {
    CEntity* entity = (CEntity*)object;
    char* data = (char*)object;
    CPickup_459* pickup = FindPickupForObject_459540(object);
    int model = entity->m_modelIndex;
    if (model == gPickupModel_93fe60_459) {
        if (*(short*)gCams[gActiveCam] == 0x2e)
            *(unsigned*)(data + 0x140) &= ~0x2000000u;
        else {
            *(unsigned*)(data + 0x140) |= 0x2000000;
            if (gClockHours < 5 || PickupSpecialCoronaZone()) {
                float random = (float)((rand() & 0xffff) * 0.000030517578125);
                int red = 100 - (int)(random * -50.0);
                unsigned char colour = (unsigned char)(int)(red * (double)0.7f);
                float phase = (float)((gPickupTime_459 & 0x1fff) * 0.0007666015881113708);
                float size = (float)((sinf(phase) + (double)1.7f) * (double)3.7f);
                RegisterCorona((uintptr_t)&object + 1, 0, (unsigned char)red, colour, colour,
                               255, entity->GetPosition(), size, 100.0f, 1, 0, 0, 0, 0, 0.0f, 0, 1.5f, 0, 15.0f, 0, 0);
            }
        }
    } else {
        if (pickup->IsHidden())
            *(unsigned*)(data + 0x140) |= 0x2000000;
        else
            *(unsigned*)(data + 0x140) &= ~0x2000000u;
    }
    if (*(unsigned*)(data + 0x140) & 0x2000000)
        return;

    short colourIndex = (short)(uintptr_t)object; // sic: several original model branches keep the input word
    if (model == gModel_93fe44 || model == gPickupModel_93fe50_459 || model == gPickupModel_93fe54_459 ||
        model == gPickupModel || model == gPickupModel_93fe78_459)
        colourIndex = 0x2f;
    else if (model == gPickupHealthModel_459)
        colourIndex = 0x30;
    else if (model == gPickupModel_93fe68)
        colourIndex = 0x35;
    else if (model != gModelId_93fe58 && model != g_93fe4c &&
             model != gPickupModel_93fe5c_459 && model != gPickupModel_93fe70_459 &&
             model != g_93fe6c)
        colourIndex = (short)GetWeaponTypeForPickupModel_458ee0(model);

    if ((*(unsigned*)(data + 0x140) & 0xc) || data[0x13d] || *(short*)(data + 0x13e)) {
        const CVector& camera = *gPickupCamera_459.GetPosition();
        const CVector& position = *entity->GetPosition();
        float x = camera.x - position.x, y = camera.y - position.y;
        float distance = sqrtf(x * x + y * y);
        if (distance < 14.0 && gNumPickupTexts_9f0090 <= 15) {
            CVector label = position;
            label.z = (float)(label.z + (double)0.7f);
            CVector screen;
            float width, height;
            if (CalcScreenCoors(&label, &screen, &width, &height, true, true)) {
                CPickupText_459& entry = gPickupTexts_9f0098[gNumPickupTexts_9f0090];
                entry.x = screen.x;
                entry.y = screen.y;
                entry.w = width;
                entry.h = height;
                entry.weapon = GetWeaponTypeForPickupModel_458ee0(model);
                entry.r = gPickupColours_459[colourIndex][0];
                entry.g = gPickupColours_459[colourIndex][1];
                entry.b = gPickupColours_459[colourIndex][2];
                entry.a = (unsigned char)(int)((1.0 - distance / 14.0) * 255.0);
                entry.flags = (entry.flags & ~1) | ((*(unsigned*)(data + 0x140) >> 3) & 1);
                entry.ammunition = (unsigned char)data[0x13d];
                entry.value = *(unsigned short*)(data + 0x13e) * 5;
                if (model == gPickupModel_93fe70_459 || model == gPickupModel) {
                    unsigned property = FindPickupForObject_459540(object)->flags >> 4 & 7;
                    entry.text = gText_45b.Get(GetPropertyKey_459970(property));
                } else
                    entry.text = 0;
                if (model == gPickupModel)
                    entry.flags |= 2;
                else
                    entry.flags &= ~2;
                ++gNumPickupTexts_9f0090;
            }
        }
    }

    const float* box = *(float**)(gPickupRenderModels_459[model] + 0x14);
    float width = box[3] - box[0], length = box[4] - box[1], height = box[5] - box[2];
    float largest = length > height ? length : height;
    if (width > largest)
        largest = width;
    float scale = (float)((double)1.2f / largest);
    if (scale < 1.0f)
        scale = 1.0f;
    scale = (float)((scale - 1.0) * (double)0.6f + 1.0);
    if (model == 0x16a)
        scale = 1.2f;
    float angle = (float)((gPickupTime_459 & 0x7ff) * 0.003056640736758709);
    float cosine = cosf(angle) * scale;
    float sine = sinf(angle) * scale;
    CMatrixLink* matrix = entity->GetMatrix();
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

struct CEntityDel_45b {
    virtual void* DeletingDtor(unsigned flags);
};
void WorldRemove_45b(void* e); // 0x57c480
void WorldAdd_45b(void* e);    // 0x57c410
extern int gTimeInMs_45b;      // 0xc0fd74
extern int g_bd6f38;           // 0xbd6f38 (== 2: no objects)
struct CModelInfoV_45a {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual char GetModelType();
    char pad_4[0x20]; // +0x4
    int field_24;     // +0x24 the weapon type, for a model of type 4 (CWeaponModelInfo, 0x28 bytes: unit_4ce300.cpp)
};
extern CModelInfoV_45a* gModelInfos_45a[20000];         // 0xb12818
void Func_7771e0_45a(int a, int b);                     // 0x7771e0 (with the weapon model's +0x24)
CEntity* CreateObject(int model, bool b);               // 0x5b9160
void MakeSureSlotInObjectPoolIsEmpty_45a(int slot);     // 0x565280
void* ObjectNewAtHandle_45a(unsigned size, int handle); // 0x5b90c0
// kept: the real CObject ctor (Object.h) is inlined here and costs the match of 0x45af10
struct CObjectCtor_45a {
    void* Construct(int model, bool b); // 0x5b8f40 (ctor on this, returns it)
};
extern unsigned short gModel_93ffdc;               // 0x93ffdc
extern short gModel_93fe54_45a, gModel_93fe78_45a; // 0x93fe54, 0x93fe78
// pickups of types 4 and 8 within r of pos are removed (blip, object; marked removed, type 0)
// 0x45aa40
void RemovePickupsInArea(const CVector* pos, float r) {
    int off = 0;
    CPickup_459* p = gPickups;
    do {
        if (0) {}
        if (p->type != 4 && p->type != 8)
            goto next;
        CVector t;
        t.x = (float)(p->x * 0.125);
        t.y = (float)(p->y * 0.125);
        t.z = (float)(p->z * 0.125);
        CVector d;
        d.x = t.x - pos->x;
        d.y = t.y - pos->y;
        d.z = t.z - pos->z;
        if (!((float)sqrt(d.x * d.x + d.y * d.y + d.z * d.z) < r))
            goto next;
        int i = off >> 5;
        ClearBlip(7, gPickups[i].ref << 16 | i);
        if (p->object) {
            WorldRemove_459(p->object);
            if (p->object)
                ((CEntityV_459*)p->object)->DeletingDtor(1);
            p->object = 0;
        }
        p->flags |= 1;
        p->type = 0;
    next:
        p++;
        off += 0x20;
    } while (off < 620 * 0x20);
}

// creates the pickup's object (in pool slot `slot` when not negative): placed at the pickup, turned by
// -pi/2, flagged as a pickup object (type 5) and registered in *obj
// the object's flag word at +0x140 (bitfield stores in the original)
struct CObjBits_45a {
    char pad[0x140];
    unsigned b0 : 1, b1 : 1, pad2 : 23, b25 : 1;
};
// 0x45af10
void CPickup_459::GiveUsAPickUpObject(void** obj_, int slot) {
    CEntity** obj = (CEntity**)obj_;
    *obj = 0;
    if (g_bd6f38 == 2)
        return;
    if (gModelInfos_45a[(unsigned short)model]->GetModelType() == 4)
        Func_7771e0_45a(gModelInfos_45a[(unsigned short)model]->field_24, 1);
    CEntity* o;
    if (slot >= 0) {
        MakeSureSlotInObjectPoolIsEmpty_45a(slot);
        o = *obj;
        if (o)
            goto have;
        void* mem = ObjectNewAtHandle_45a(0x17c, slot << 8);
        o = mem ? (CEntity*)((CObjectCtor_45a*)mem)->Construct((unsigned short)model, false) : 0;
    } else
        o = CreateObject((unsigned short)model, false);
    *obj = o;
    if (!o)
        return;
have:
    char* b = (char*)o;
    b[0x13c] = 5;
    CVector p;
    p.x = x * 0.125f;
    p.y = y * 0.125f;
    p.z = z * 0.125f;
    (*obj)->SetPosnV(&p);
    if ((*obj)->m_modelIndex == gModel_93ffdc)
        (*obj)->m_flags |= 0x100000;
    (*obj)->SetOrientation(0.0f, 0.0f, -1.5707964f);
    CEntity* e = *obj;
    if (e->m_rwObject) {
        float* rw = (float*)(*(char**)((char*)e->m_rwObject + 4) + 0x10);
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
    ((CObjBits_45a*)*obj)->b1 = flags >> 1;
    (*obj)->m_flags |= 0x200000;
    ((CObjBits_45a*)*obj)->b25 = IsHidden();
    (*obj)->m_flags |= 0x80000000;
    (*obj)->RegisterReference((CEntity**)obj);
    if (model == gModel_93fe54_45a)
        ((char*)*obj)[0x13d] = (char)ammo;
    else if (model == gModel_93fe78_45a)
        ((char*)*obj)[0x13d] = (char)ammo;
    else
        ((char*)*obj)[0x13d] = 0;
    switch (type) {
        case 7:
            ((CObject*)*obj)->m_objectFlags |= 8;
            ((CObject*)*obj)->m_physicalFlags |= 0x20000000;
            break;
        case 0x12:
            ((CObject*)*obj)->m_objectFlags |= 4;
            ((CObject*)*obj)->field_13e = (short)(ammo / 5);
            break;
    }
}

void ClearBlip(int type, int handle); // 0x5a52d0
void WorldRemove_45b5(void* e);       // 0x57c480
// every type 0x16 pickup removed: its blip cleared, its object taken out of the world and deleted
// 0x45b550
void Func_45b550() {
    for (CRec_9f02dc* p = gRecs_9f02dc; (intptr_t)p < (intptr_t)(gRecs_9f02dc + 620); p++) {
        if (p->c != 0x16)
            continue;
        int i = (int)(p - gRecs_9f02dc);
        ClearBlip(7, (unsigned)g_9f02f2[i].field_0 << 16 | i);
        if (p->a) {
            WorldRemove_45b5((void*)p->a);
            if (p->a) {
                typedef void(__thiscall * Del)(void*, int);
                (**(Del**)p->a)(p->a == 0 ? 0 : (void*)p->a, 1);
            }
            p->a = 0;
        }
        p->pad2[0] |= 1;
        p->c = 0;
    }
}

// a new pickup in a free slot (types 0xb / 0xd and forced ones from the top); replaces the oldest
// type 8, then type 4 / 5 one when full. Returns the handle (reference << 16 | slot) or -1.
// 0x45b650
int GenerateNewPickup(CVector pos, short model, unsigned char type, int ammo,
                      short money, bool forced, const char* name) {
    int i;
    if (type == 0xd || type == 0xb || forced) {
        for (i = 619; i >= 0; i--)
            if (!gPickups[i].type)
                goto found;
    }
    for (i = 0; i < 620; i++)
        if (!gPickups[i].type)
            goto found;
    for (i = 0; i < 620; i++)
        if (gPickups[i].type == 8)
            goto replace;
    for (i = 0; i < 620; i++)
        if (gPickups[i].type == 4 || gPickups[i].type == 5)
            goto replace;
    return -1;
replace:
    if (gPickups[i].object) {
        WorldRemove_45b(gPickups[i].object);
        if (gPickups[i].object)
            ((CEntityDel_45b*)gPickups[i].object)->DeletingDtor(1);
        gPickups[i].object = 0;
    }
found:
    {
        CPickup_459* p = &gPickups[i];
        p->type = type;
        p->field_0 = 0;
        p->ammo = ammo;
        p->money = money;
        int t = gTimeInMs_45b;
        p->timer = t;
        p->flags = (unsigned char)((forced & 1) * 2) | (p->flags & 0xf8);
        if (type == 4)
            p->timer = t + 20000;
        else if (type == 5)
            p->timer = t + 120000;
        else if (type == 8)
            p->timer = t + 30000;
        else {
            if (type == 9 || type == 10) {
                p->type = 9;
                p->timer = t + 1500;
            }
            if (type == 0xb || type == 0xc) {
                p->type = 0xb;
                p->timer = t + 1500;
            }
        }
        p->model = model;
        int prop = !name ? 0 : !_stricmp("PROP_3", name) ? 1
                           : _stricmp("PROP_4", name)    ? 0
                                                         : 2;
        p->flags ^= ((prop << 4) ^ p->flags) & 0x70;
        p->x = (short)(pos.x * 8.0);
        p->y = (short)(pos.y * 8.0);
        p->z = (short)(pos.z * 8.0);
        bool vis = p->IsVisible();
        p->object = 0;
        p->flags ^= ((vis << 3) ^ p->flags) & 8;
        if (p->flags & 8) {
            p->GiveUsAPickUpObject(&p->object, -1);
            if (p->object)
                WorldAdd_45b(p->object);
        }
        if (p->ref < 0xfffe) {
            p->ref++;
            return (p->ref << 16) | i;
        }
        p->ref = 1;
        return i | 0x10000;
    }
}

// removes the pickup of a live handle
// 0x45ba60
void RemovePickup(int handle) {
    if (handle == -1)
        return;
    int idx = handle & 0xffff;
    if ((short)((unsigned)handle >> 16) == (short)gPickups[idx].ref && idx != -1)
        gPickups[idx].Remove();
}

extern char g_abaa48;                                 // 0xabaa48
extern unsigned gFrameCounter;                        // 0xc0fd40
extern int g_9f505c_45d, g_9f5058_45d;                // 0x9f505c, 0x9f5058
extern char* gPlayer0Ped_c100d0_45d;                  // 0xc100d0 (player infos +0: ped)
extern int g_c10260;                                  // 0xc10260 (second player's ped)
extern unsigned char gCurrentPlayer_45d;              // 0xc100bc
extern unsigned short gNumCollected_9f003c;           // 0x9f003c
CPad* GetPad_45d(int i);                              // 0x550530
char* FindPlayerPed_45d(int player);                  // 0x560ee0
char* FindPlayerVehicle_45d(int player, bool remote); // 0x560da0
void WorldAdd_45d(void* e);                           // 0x57c410
void WorldRemove_45d(void* e);                        // 0x57c480
void Func_459640_45d(int index);                      // 0x459640
extern unsigned gTimeInMsU_45b;                       // 0xc0fd74
extern float gTimeStep;                               // 0xc0fd50
extern char gStreamingLoaded[][0x14];                 // 0x95c8b0: load state per model id
extern unsigned short gPickupModel_93fe24, gPickupModel_93fe48, gPickupModel_93fe50, gPickupModel_93fe58,
    gPickupModel_93fe5c, gPickupModel_93fe60, gPickupModel_93fe6c, gPickupModel_93fe70, gPickupModel_93fe74,
    gPickupModel_93fe7c, gPickupModel_93fe80;
// 0x93fe24, 0x93fe48, 0x93fe50, 0x93fe58, 0x93fe5c, 0x93fe60, 0x93fe6c, 0x93fe70, 0x93fe74, 0x93fe7c, 0x93fe80
extern unsigned short gDefaultAmmo_914878[];                                                                // 0x914878: per weapon type
extern char gPlayerInfos_45b[][0x190];                                                                      // 0xc100d0 (+0xb8 money, +0x14f max health, +0x150 max armour)
extern int gPlayerMoney;                                                                                    // 0xc10188
extern unsigned char gCurrentPlayer_45b;                                                                    // 0xc100bc
extern int g_9f505c_45b, g_9f5058_45b;                                                                      // 0x9f505c, 0x9f5058
extern char g_9f0038_45b;                                                                                   // 0x9f0038
extern char* g_9f0034_45b;                                                                                  // 0x9f0034
extern CVector g_9f5064_45b;                                                                                // 0x9f5064
extern unsigned g_9f0030_45b;                                                                               // 0x9f0030
extern char gHudOn;                                                                                         // 0xc3552a
extern CVector g_9e244c;                                                                                    // 0x9e244c
extern float g_9e2300;                                                                                      // 0x9e2300
extern char gPropertyText_ca7c48[];                                                                         // 0xca7c48
CPad* GetPad_45b(int i);                                                                                    // 0x550530
void SetHelpMessage(const char* text, int a, int b, int c);                                                 // 0x594cb0
char Func_594c10();                                                                                         // 0x594c10
void InsertNumberInString_45b(const char* text, int n1, int n2, int n3, int n4, int n5, int n6, char* out); // 0x6cb9c0
const char* GetPropertyKey_459970(int i);                                                                   // 0x459970
void Func_458f90_45b(char* s);                                                                              // 0x458f90
bool GetWaterLevel(float x, float y, float z, float* out, int a, int b);                                    // 0x725b30
void AddExplosion(int a, int b, int type, float x, float y, float z, int c, int d, float e, int f);         // 0x769940
int GetWeaponTypeForModel_458ee0(int model);                                                                // 0x458ee0
char* GetWeaponInfo_45b(int wt, int skill);                                                                 // 0x7771e0
char Func_458cd0(int slot);                                                                                 // 0x458cd0
char Func_4598e0_45b(int wt);                                                                               // 0x4598e0
char Func_45ac00_45b(short model, int player);                                                              // 0x45ac00
char Func_43fa60_45b();                                                                                     // 0x43fa60
char Func_469de0_45b();                                                                                     // 0x469de0
char Func_54d7c0();                                                                                         // 0x54d7c0
char* FindPlayerPed_45b(int player);                                                                        // 0x560ee0
char* FindPlayerVehicle_45b(int player, bool remote);                                                       // 0x560da0
CVector* FindPlayerCoors_560ce0(CVector* out, int player);                                                  // 0x560ce0
void WorldAdd_45b(void* e);                                                                                 // 0x57c410
struct CPool_45b {
    char* objects;
    signed char* flags;
    int size;
};
extern CPool_45b* gVehiclePool; // 0xc018ac (0xa18)
static inline CVector* PosOf_45b(void* e) {
    CEntity* p = (CEntity*)e;
    return p->m_matrix ? &p->m_matrix->pos : (CVector*)&p->m_placement;
}
// one pickup for one player (ped, his vehicle, player index): the object follows the pickup position;
// asset revenue (type 0x10) accumulates; a removed pickup respawns once its timer passed and the player
// is away; mine / bomb types (9..14) run their own states; otherwise a ped (or the vehicle for model
// 0x93fe58) touching the object collects it by type. True when collected this call.
// 0x45baa0
bool CPickup_459::Update(char* ped, char* vehicle, int player) {
    CPed* pedp = (CPed*)ped;
    bool collected = false;
    CEntity* obj = (CEntity*)object;
    if (obj) {
        float px = x * 0.125f, py = y * 0.125f, pz = z * 0.125f;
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
    float& revenue = *(float*)&field_0;
    if (type == 0x10) {
        unsigned dt = gTimeInMsU_45b - timer;
        timer = gTimeInMsU_45b;
        CVector p;
        p.x = x * 0.125f;
        p.y = y * 0.125f;
        p.z = z * 0.125f;
        CVector t;
        CVector* pc = FindPlayerCoors_560ce0(&t, -1);
        float dx = pc->x - p.x, dy = pc->y - p.y, dz = pc->z - p.z;
        float d = sqrt(dz * dz + dx * dx + dy * dy);
        if (10.0f < d)
            revenue = (float)((unsigned)money * dt) / 1440000.0 + revenue;
        float cap = (float)ammo;
        float v = cap > revenue ? revenue : cap;
        revenue = v;
        if (object) {
            if (v < 10.0f)
                *(short*)((char*)object + 0x13e) = 0;
            else
                *(short*)((char*)object + 0x13e) = (short)(int)(v / 5.0);
        }
    }
    if (flags & 1) {
        if (gTimeInMsU_45b <= (unsigned)timer)
            return collected;
        float fx = x * 0.125f, fy = y * 0.125f;
        CVector t;
        double ddy = FindPlayerCoors_560ce0(&t, -1)->y - fy;
        double sy = (FindPlayerCoors_560ce0(&t, -1)->y - fy) * ddy;
        double ddx = FindPlayerCoors_560ce0(&t, -1)->x - fx;
        float d = (float)((FindPlayerCoors_560ce0(&t, -1)->x - fx) * ddx + sy);
        if (!(d > 100.0)) {
            if (type != 1)
                return collected;
            if (!(d > 2.4000001f))
                return collected;
        }
        GiveUsAPickUpObject(&object, -1);
        if (!object)
            return collected;
        WorldAdd_45b(object);
        flags &= 0xfe;
        return collected;
    }
    if (!object) {
        GiveUsAPickUpObject(&object, -1);
        if (object)
            WorldAdd_45b(object);
    }
    if (!object)
        return collected;
    obj = (CEntity*)object;
    CVector* op = PosOf_45b(object);
    if (type >= 9 && type <= 14) {
        float gz;
        switch (type) {
            case 9: // waiting for the vehicle that dropped it to leave
                if (vehicle && !((CVehicle*)vehicle)->IsSphereTouchingVehicle(op->x, op->y, op->z, 2.0f)) {
                    type = 10;
                    timer = gTimeInMsU_45b + 10000;
                }
                break;
            case 12:
                if (GetWaterLevel(obj->m_matrix->pos.x, obj->m_matrix->pos.y, obj->m_matrix->pos.z + 5.0f, &gz, 1, 0))
                    obj->m_matrix->pos.z = (float)(gz + 0.6000000238418579);
                obj->UpdateRW();
                obj->UpdateRwFrame();
                // fall through
            case 10: {
                bool boom = gTimeInMsU_45b > (unsigned)timer;
                CPool_45b* vp = gVehiclePool;
                for (int i = vp->size; i;) {
                    i--;
                    char* v = vp->objects + i * 0xa18;
                    if (vp->flags[i] & 0x80 || !v)
                        continue;
                    CVector* q = PosOf_45b(object);
                    if (((CVehicle*)v)->IsSphereTouchingVehicle(q->x, q->y, q->z, 1.5f))
                        boom = true;
                }
                if (boom) {
                    CVector* q = PosOf_45b(object);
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
                CPool_45b* vp = gVehiclePool;
                for (int i = vp->size; i;) {
                    i--;
                    char* v = vp->objects + i * 0xa18;
                    if (vp->flags[i] & 0x80 || !v)
                        continue;
                    CVector* q = PosOf_45b(object);
                    if (((CVehicle*)v)->IsSphereTouchingVehicle(q->x, q->y, q->z, 2.0f))
                        touching = true;
                }
                if (!touching) {
                    type = 0xc;
                    timer = gTimeInMsU_45b + 10000;
                }
                break;
            }
            case 13: { // falling
                float* sp = (float*)((char*)object + 0x44);
                sp[2] = sp[2] - (float)(gTimeStep * 0.009999999776482582);
                CVector np = *PosOf_45b(object);
                np.x = np.x + gTimeStep * sp[0];
                np.y = np.y + sp[1] * gTimeStep;
                np.z = np.z + gTimeStep * sp[2];
                obj->SetPosnV(&np);
                obj->UpdateRW();
                obj->UpdateRwFrame();
                if (GetWaterLevel(obj->m_matrix->pos.x, obj->m_matrix->pos.y, obj->m_matrix->pos.z + 5.0f, &gz, 1, 0) && obj->m_matrix->pos.z <= gz)
                    type = 0xe;
                break;
            }
            case 14:
                if (GetWaterLevel(obj->m_matrix->pos.x, obj->m_matrix->pos.y, obj->m_matrix->pos.z + 5.0f, &gz, 1, 0))
                    obj->m_matrix->pos.z = gz;
                obj->UpdateRW();
                obj->UpdateRwFrame();
                if (vehicle) {
                    CVector* q = PosOf_45b(object);
                    if (((CVehicle*)vehicle)->IsSphereTouchingVehicle(q->x, q->y, q->z, 2.0f)) {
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
                touch = ((CVehicle*)vehicle)->IsSphereTouchingVehicle(op->x, op->y, op->z, 2.0f) != 0;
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
        if (*(unsigned*)((char*)object + 0x140) & 0x2000000)
            touch = false;
        CPad* pad = (CPad*)((char*)(pedp->GetPad()));
        if (((char*)pad) && pad->field_10e && ((CEntity*)object)->m_modelIndex == 0x172)
            goto done;
        if (!touch)
            goto done;
        int wt;
        if (type != 6 && type != 8 && type != 9 && type != 10 && type != 11 && type != 13 && type != 14 && type != 0x10 && type != 0x11 && type != 0x12 && type != 0x13 && (wt = GetWeaponTypeForModel_458ee0(((CEntity*)object)->m_modelIndex)) >= 0 && wt < 0x2f) {
            if (Func_43fa60_45b()) {
                flags &= 0xfb;
                goto done;
            }
            if (wt) {
                int slot = *(int*)(GetWeaponInfo_45b(wt, 1) + 0x14);
                CWeapon* w = (CWeapon*)((char*)pedp + slot * 0x1c + 0x5a0); // the ped's weapon in that slot: type +0, ammo +0xc
                if (*(int*)((char*)w) != wt) {
                    if (gStreamingLoaded[((CEntity*)object)->m_modelIndex][0] != 1)
                        goto done;
                    if (!*(int*)((char*)w) || (!w->total && !Func_458cd0(slot))) {
                        if (gTimeInMsU_45b - pedp->m_playerData->m_nLastTimeFiring < 0x5dc || !Func_4598e0_45b(wt)) {
                            g_9f5058_45b = 6;
                            goto done;
                        }
                    } else {
                        g_9f5058_45b = 6;
                        if (Func_458cd0(slot) && (type == 4 || type == 3 || type == 2 || type == 0x16)) {
                            Func_459000((CEntity*)ped);
                            ((CWeapon*)((char*)w))->Reload(0);
                        }
                        if (!Func_4598e0_45b(wt))
                            touch = false;
                        else if (!GetPad_45b(0)->Func_5510a0() && g_914870_458 && !(flags & 4)) {
                            const char* key = 0;
                            switch ((*(unsigned short*)&(GetPad_45b(0))->field_10a)) {
                                case 0:
                                case 1: key = "PU_CF1"; break;
                                case 2: key = "PU_CF3"; break;
                                case 3: key = "PU_CF4"; break;
                            }
                            if (key)
                                SetHelpMessage(gText_45b.Get(key), 0, 0, 0);
                            if (g_914870_458)
                                g_914870_458--;
                            flags |= 4;
                        }
                        if (!g_9f505c_45b)
                            touch = false;
                        if (gTimeInMsU_45b - pedp->m_playerData->m_nLastTimeFiring < 0x5dc)
                            goto done;
                    }
                }
            }
        }
        if (!touch)
            goto done;
        m = ((CEntity*)object)->m_modelIndex;
        if (m == gPickupModel_93fe48 && pedp->field_548 > (unsigned char)gPlayerInfos_45b[player][0x150] - 0.2)
            goto done;
        if (m == gPickupModel_93fe50 && pedp->field_540 > (unsigned char)gPlayerInfos_45b[player][0x14f] - 0.2)
            goto done;
        if (m == gPickupModel_93fe58) {
            char* p0 = FindPlayerPed_45b(0);
            char* wanted = *(char***)(p0 + 0x480) ? **(char***)(p0 + 0x480) : 0;
            if (!*(int*)(wanted + 0x2c))
                goto done;
        }
        if (((CEntity*)object)->m_modelIndex == gPickupModel_93fe5c && (Func_469de0_45b() || Func_43fa60_45b() || !Func_54d7c0()))
            goto done;
        if (((CEntity*)object)->m_modelIndex == 0x172 && ((CPedIntelligence*)(*(char**)&pedp->m_intelligence))->GetTaskJetPack())
            goto done;
        if (type == 0x10 && 10.0f > revenue)
            goto done;
        if (type == 0x15 && Func_469de0_45b())
            goto done;
        m = ((CEntity*)object)->m_modelIndex;
        if (m != gPickupModel_93fe70 && m != gPickupModel_93fe74 && type != 0x15 && m != gPickupModel_93fe24)
            GetPad_45b(0)->StartShake(0x78, 100, 0);
        wt = GetWeaponTypeForModel_458ee0(((CEntity*)object)->m_modelIndex);
        const char* key;
        int a1, a2, a3;
        switch (type) {
            case 2:
            case 0xf:
                if (!Func_45ac00_45b(((CEntity*)object)->m_modelIndex, player)) {
                    if (!pedp->CanPickUpWeapon(wt, 0))
                        goto done;
                    if (wt) {
                        int am = ammo ? ammo : ((flags & 2) ? 0 : gDefaultAmmo_914878[wt]);
                        pedp->SetPendingWeapon(wt, am);
                        CPlayerPedData* pd = pedp->m_playerData;
                        if (((char*)pd)[0x20] == pedp->GetWeaponSlot(0))
                            ((char*)pedp->m_playerData)[0x20] = (char)pedp->GetWeaponSlot(wt);
                        AudioEngine.ReportFrontendAudioEvent(6, 0.0f, 1.0f);
                    } else if (((CEntity*)object)->m_modelIndex == gPickupModel_93fe60 && vehicle) {
                        AudioEngine.ReportFrontendAudioEvent(0xb, 0.0f, 1.0f);
                        g_9f0038_45b = 1;
                        g_9f0034_45b = FindPlayerVehicle_45b(-1, false);
                        g_9f5064_45b = *PosOf_45b(object);
                        g_9f0030_45b = gTimeInMsU_45b;
                    }
                }
                if (type == 2)
                    timer = gTimeInMsU_45b + 30000;
                else if (type == 0xf)
                    timer = gTimeInMsU_45b + (((CEntity*)object)->m_modelIndex == gPickupModel_93fe58 ? 300000 : 360000);
                collected = true;
                Func_459090();
                flags |= 1;
                break;
            case 3:
            case 4:
            case 5:
            case 0x16:
                if (!Func_45ac00_45b(((CEntity*)object)->m_modelIndex, player)) {
                    if (!pedp->CanPickUpWeapon(wt, 0)) {
                        Func_459000((CEntity*)ped);
                        goto done;
                    }
                    if (wt) {
                        int am = ammo;
                        if (!am && !(flags & 2))
                            am = gDefaultAmmo_914878[wt];
                        pedp->SetPendingWeapon(wt, am);
                        CPlayerPedData* pd = pedp->m_playerData;
                        if (((char*)pd)[0x20] == pedp->GetWeaponSlot(0))
                            ((char*)pedp->m_playerData)[0x20] = (char)pedp->GetWeaponSlot(wt);
                    }
                    if (((CEntity*)object)->m_modelIndex != gPickupModel_93fe6c) {
                        SetHelpMessage(0, 1, 0, 0);
                        AudioEngine.ReportFrontendAudioEvent(6, 0.0f, 1.0f);
                    }
                }
                collected = true;
                Remove();
                break;
            case 8:
            case 0x13:
                gPlayerMoney += ammo;
                collected = true;
                Remove();
                AudioEngine.ReportFrontendAudioEvent(7, 0.0f, 1.0f);
                pedp->Say(0xac, 0, 1.0f, 0, 0, 0);
                break;
            case 0x10: {
                int& money = *(int*)(gPlayerInfos_45b[player] + 0xb8);
                money = (int)((float)money + revenue);
                revenue = 0.0f;
                AudioEngine.ReportFrontendAudioEvent(7, 0.0f, 1.0f);
                break;
            }
            case 0x11:
                if (flags & 4)
                    break;
                flags |= 4;
                key = GetPropertyKey_459970(flags >> 4 & 7);
                a1 = 0, a2 = 0, a3 = 0;
                goto message;
            case 0x12: {
                char s[16];
                strcpy(s, GetPropertyKey_459970(flags >> 4 & 7));
                Func_458f90_45b(s);
                InsertNumberInString_45b(gText_45b.Get(s), ammo, 0, 0, 0, 0, 0, gPropertyText_ca7c48);
                if (!Func_594c10())
                    SetHelpMessage(gPropertyText_ca7c48, 0, 0, 0);
                if (!g_9f505c_45b)
                    break;
                a1 = 1, a2 = 0, a3 = 0;
                if (Func_469de0_45b())
                    key = "PROP_2";
                else {
                    int& money = *(int*)(gPlayerInfos_45b[gCurrentPlayer_45b] + 0xb8);
                    if (money >= ammo) {
                        money -= ammo;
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
                if (GetPad_45b(1)->Func_54fcf0() < 500) {
                    gHudOn = 1;
                    AudioEngine.ReportFrontendAudioEvent(7, 0.0f, 1.0f);
                    collected = true;
                    Remove();
                    SetHelpMessage(0, 1, 0, 0);
                    CVector t;
                    g_9e244c = *FindPlayerCoors_560ce0(&t, -1);
                    g_9e2300 = ((CPlaceable*)FindPlayerPed_45b(-1))->GetHeading();
                    break;
                }
                if (flags & 4)
                    break;
                flags |= 4;
                key = "PU_2PLN";
                a1 = 1, a2 = 0, a3 = 1;
            message:
                SetHelpMessage(gText_45b.Get(key), a1, a2, a3);
                break;
        }
    }
done:
    if (!(flags & 1) && (type == 4 || type == 5 || type == 8) && gTimeInMsU_45b > (unsigned)timer)
        Remove();
    return collected;
}

// 1/32 of the pickups a frame get or lose their object by visibility; pad timers; 1/6 of them a frame
// are tested for collection by player 1 (unless busy with tasks 0x2bd / 0x640; collected handles go to
// 0x9f0040) and by player 2
// 0x45d540
void UpdatePickups() {
    if (g_abaa48 == 1)
        return;
    int k = (int)(gFrameCounter & 0x1f) * 0x26c;
    for (int i = k / 32; i < (k + 0x26c) / 32; i++) {
        CPickup_459* p = &gPickups[i];
        if (!p->type)
            continue;
        if (p->IsVisible()) {
            p->flags |= 8;
            if (!(p->flags & 1) && !p->object) {
                p->GiveUsAPickUpObject(&p->object, -1);
                if (p->object)
                    WorldAdd_45d(p->object);
            }
        } else {
            p->flags &= 0xf7;
            if (p->object) {
                WorldRemove_45d(p->object);
                if (p->object)
                    ((CEntityV_459*)p->object)->DeletingDtor(1);
                p->object = 0;
            }
        }
    }
    if (GetPad_45d(0)->Func_5514a0())
        g_9f505c_45d = 6;
    else
        g_9f505c_45d = g_9f505c_45d - 1 >= 0 ? g_9f505c_45d - 1 : 0;
    if (g_9f5058_45d)
        g_9f5058_45d = g_9f5058_45d - 1 >= 0 ? g_9f5058_45d - 1 : 0;
    if (GetPad_45d(0)->Func_5510a0())
        g_9f505c_45d = 0;
    CPedIntelligence* tm = (CPedIntelligence*)*(char**)(gPlayer0Ped_c100d0_45d + 0x47c);
    bool two = false;
    bool one = !tm->Func_61d280(0x2bd) && !((CPedIntelligence*)*(char**)(gPlayer0Ped_c100d0_45d + 0x47c))->Func_61d280(0x640);
    if (g_c10260) // sic: the tasks are checked on player 1's ped again
        two = !((CPedIntelligence*)*(char**)(gPlayer0Ped_c100d0_45d + 0x47c))->Func_61d280(0x2bd) && !((CPedIntelligence*)*(char**)(gPlayer0Ped_c100d0_45d + 0x47c))->Func_61d280(0x640);
    k = (int)(gFrameCounter % 6) * 0x26c;
    for (int i = k / 6; i < (k + 0x26c) / 6; i++) {
        CPickup_459* p = &gPickups[i];
        if (!p->type || !(p->flags & 8))
            continue;
        if (one) {
            if (p->Update(FindPlayerPed_45d(-1), FindPlayerVehicle_45d(-1, false), gCurrentPlayer_45d)) {
                int v = p->ref << 16 | i;
                gList_9f0040[gNumCollected_9f003c++] = v;
                if (gNumCollected_9f003c >= 20)
                    gNumCollected_9f003c = 0;
                continue;
            }
        }
        if (two && p->type && (p->flags & 8)) {
            if (p->Update(FindPlayerPed_45d(1), FindPlayerVehicle_45d(1, false), 1))
                Func_459640_45d(i);
        }
    }
}

// 0x45db60
float CPackedFieldView::Func_45db60() { return field_8 / 16383.5; }

extern int g_9f50d0[4];      // 0x9f50d0
extern int g_9f50f0_45d[4];  // 0x9f50f0
extern int g_9f5200_45d[32]; // 0x9f5200
struct CRec_9f5284 {
    int a;
    int pad;
    char b;
    char pad2[7];
};
extern CRec_9f5284 gRecs_9f5284[475]; // 0x9f5284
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
    for (int i = 0; i < 4; i++)
        g_9f50d0[i] = 0;
    for (int i = 0; i < 4; i++)
        g_9f50f0_45d[i] = 0;
    for (int i = 0; i < 32; i++)
        g_9f5200_45d[i] = 0;
    for (int i = 0; i < 475; i++) {
        gRecs_9f5284[i].a = 0;
        gRecs_9f5284[i].b = 0;
    }
}

extern char gRecActive_45dd[16];   // 0x9f50f0
extern char* gRecVehicle_45dd[16]; // 0x9f5240
extern char* gRecBuffer_45dd[16];  // 0x9f5200
extern int gRecSize_45dd[16];      // 0x9f5180
extern int gRecIndex[16];          // 0x9f5070
void RwFree_45dd(void* p);         // 0x778680
void RemoveModel_45dd(int id);     // 0x408cd0
// the playback slot ends: its vehicle (+0x424 = -1, +0x40 bit 2 cleared) released; the recording's
// user count drops, at 0 its data is freed and its streaming entry (index + 0x649b) removed
// 0x45dd00
void StopPlayback_45dd00(int slot) {
    if (gRecVehicle_45dd[slot]) {
        *(unsigned char*)(gRecVehicle_45dd[slot] + 0x424) = 0xff;
        *(unsigned*)(gRecVehicle_45dd[slot] + 0x40) &= ~4u;
    }
    int rec = gRecIndex[slot];
    gRecVehicle_45dd[slot] = 0;
    gRecBuffer_45dd[slot] = 0;
    gRecSize_45dd[slot] = 0;
    gRecActive_45dd[slot] = 0;
    if (!--gRecs_9f5284[rec].b) {
        RwFree_45dd((void*)gRecs_9f5284[rec].a);
        gRecs_9f5284[rec].a = 0;
        RemoveModel_45dd(rec + 0x649b);
    }
}

// a car recording playback slot drives this vehicle

// 0x45dd80
bool IsPlaybackGoingOnForCar(char* veh) {
    int i;
    for (i = 0; i < 16; i += 4) {
        if (gRecActive_45dd[i] && gRecVehicle_45dd[i] == veh)
            break;
        if (gRecActive_45dd[i + 1] && gRecVehicle_45dd[i + 1] == veh) {
            i += 1;
            break;
        }
        if (gRecActive_45dd[i + 2] && gRecVehicle_45dd[i + 2] == veh) {
            i += 2;
            break;
        }
        if (gRecActive_45dd[i + 3] && gRecVehicle_45dd[i + 3] == veh) {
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

struct CCarRecStream_45e7 {
    void* data;
    int pad_4;
    unsigned char locked;
    char pad_9[7];
};
extern CCarRecStream_45e7 gCarRecStreams_45e7[475]; // 0x9f5284
void Free_45e7(void* p);                            // 0x778680
void RemoveModel_45e7(int id);                      // 0x408cd0
// every loaded car recording not in use (+8) freed and its streaming id (0x649b + n) removed
// 0x45e7a0
void Func_45e7a0() {
    for (int i = 0; i < 475; i++) {
        CCarRecStream_45e7* r = &gCarRecStreams_45e7[i];
        if (r->data && !r->locked) {
            Free_45e7(r->data);
            r->data = 0;
            RemoveModel_45e7(i + 0x649b);
        }
    }
}

// Clears tables at 0x9f50d0..0x9f703c.
struct CEntry_45e7f0 { // 0x10 bytes, 475 entries at 0x9f5284
    int field_0;
    int field_4;
    unsigned char field_8;
    char pad_9[7];
};
extern CEntry_45e7f0 gEntries_9f5284[475]; // 0x9f5284
extern int g_9f50d0[4];                    // 0x9f50d0
extern int g_9f50f0[4];                    // 0x9f50f0
extern int g_9f5200[32];                   // 0x9f5200

struct CCarRec_9f5280 {
    int number;
    int data;
    int pad[2];
};
extern CCarRec_9f5280 gCarRecs_9f5280[]; // 0x9f5280
extern int gNumCarRecs_9f7030;           // 0x9f7030
// registers carrec<n>.rrr; returns its index
// 0x45e5b0
int RegisterCarRecording_45e5b0(const char* name) {
    int n = 0x352;
    if (!sscanf(name, "carrec%d", &n))
        sscanf(name, "CARREC%d", &n);
    gCarRecs_9f5280[gNumCarRecs_9f7030].number = n;
    gCarRecs_9f5280[gNumCarRecs_9f7030++].data = 0;
    return gNumCarRecs_9f7030 - 1;
}

void RequestModel(int id, int flags); // 0x408b00
// index of car recording number n (0 when not registered)
// 0x45e620
int FindCarRecording_45e(int n) {
    for (int i = 0; i < gNumCarRecs_9f7030; i++)
        if (gCarRecs_9f5280[i].number == n)
            return i;
    return 0;
}

// requests car recording n (streaming id 0x649b + index)
// 0x45e650
void RequestCarRecording(int n) { RequestModel(FindCarRecording_45e(n) + 0x649b, 0xc); }

// 0x45e690
bool HasCarRecordingBeenLoaded(int n) { return gCarRecs_9f5280[FindCarRecording_45e(n)].data != 0; }

// 0x45e7f0
void Func_45e7f0() {
    for (int i = 0; i < 475; i++)
        gEntries_9f5284[i].field_0 = 0;
    for (int i = 0; i < 4; i++)
        g_9f50d0[i] = 0;
    for (int i = 0; i < 4; i++)
        g_9f50f0[i] = 0;
    for (int i = 0; i < 32; i++)
        g_9f5200[i] = 0;
    for (int i = 0; i < 475; i++) {
        gEntries_9f5284[i].field_0 = 0;
        gEntries_9f5284[i].field_8 = 0;
    }
}

extern int gRecOffset_45e9[16]; // 0x9f51c0
// the playback position of the slot: the frame (0x20 bytes, position at +0x14) nearest pos
// 0x45e900
void Func_45e900(int slot, CVector pos) {
    float best = 999999.875f;
    int size = gRecSize_45dd[slot];
    if (size > 0) {
        char* p0 = gRecBuffer_45dd[slot] + 0x18;
        int off = 0;
        do {
            CVector p;
            CVector* q = (CVector*)(p0 - 4);
            p.x = q->x;
            p.y = q->y;
            p.z = q->z;
            CVector diff;
            diff.x = pos.x - p.x;
            diff.y = pos.y - p.y;
            diff.z = pos.z - p.z;
            float sum = diff.MagnitudeSqrInline();
            float d = (float)sqrt(sum);
            if (d < best) {
                best = d;
                gRecOffset_45e9[slot] = off;
            }
            off += 0x20;
            p0 += 0x20;
        } while (off < size);
    }
}

// the playback slot driving v, if any, ends
// 0x45e9c0
void StopPlaybackOfVehicle(char* v) {
    int i = 0;
    do {
        if (gRecActive_45dd[i] && gRecVehicle_45dd[i] == v) {
            goto stop;
        }
        if (gRecActive_45dd[i + 1] && gRecVehicle_45dd[i + 1] == v) {
            i = i + 1;
            goto stop;
        }
        if (gRecActive_45dd[i + 2] && gRecVehicle_45dd[i + 2] == v) {
            i = i + 2;
            goto stop;
        }
        if (gRecActive_45dd[i + 3] && gRecVehicle_45dd[i + 3] == v) {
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
extern float g_914864; // 0x914864
// car recording playback (16 slots): active 0x9f50f0, paused 0x9f50c0, time frozen 0x9f50d0, looped 0x9f50e0,
// speed 0x9f5100, time 0x9f5140, buffer 0x9f5200 / size 0x9f5180 / offset 0x9f51c0, vehicle 0x9f5240;
// frames are 0x20 bytes with the time (ms) at +0
extern char gRecActive_9f50f0[16], gRecPaused_9f50c0[16], gRecTimeFrozen_9f50d0[16], gRecLooped_9f50e0[16];
extern float gRecSpeed_9f5100[16], gRecTime_9f5140[16];
extern char* gRecBuffer_9f5200[16];
extern int gRecSize_9f5180[16], gRecOffset_9f51c0[16];
extern char* gRecVehicle_9f5240[16];
extern unsigned gPrevTimeInMs_c0fd60, gTimeInMs_45e;         // 0xc0fd60 (the previous frame's), 0xc0fd74
void StopPlayback_45dd00(int slot);                          // 0x45dd00
void StopPlaybackOfVehicle(char* v);                         // 0x45e9c0
void RestoreFrame_45e0c0(char* v, char* frame, bool stop);   // 0x45e0c0
void InterpolateFrame_45e1b0(char* v, char* frame, float t); // 0x45e1b0
void MarkPlaybackArea(CVector pos, float r, char* v, int a); // 0x706960
// 0x45ec20
void UpdateCarRecordings() {
    if (g_abaa48 == 1)
        return;
    for (int i = 0; i < 16; i++) {
        if (!gRecActive_9f50f0[i])
            continue;
        if (!gRecVehicle_9f5240[i] || (*(unsigned*)(gRecVehicle_9f5240[i] + 0x40) & 0x20000000)) {
            StopPlayback_45dd00(i);
            continue;
        }
        if (gRecPaused_9f50c0[i])
            continue;
        if (!gRecTimeFrozen_9f50d0[i]) {
            float dt = (float)(gTimeInMs_45e - gPrevTimeInMs_c0fd60);
            if (500.0 < dt * gRecSpeed_9f5100[i] * 0.25)
                printf("That's a really big step\n");
            dt = (float)(gTimeInMs_45e - gPrevTimeInMs_c0fd60);
            gRecTime_9f5140[i] = dt * gRecSpeed_9f5100[i] * 0.25 + gRecTime_9f5140[i];
        }
        char* base = gRecBuffer_9f5200[i];
        char* f = base + gRecOffset_9f51c0[i];
        char* next = f + 0x20;
        if (gRecTime_9f5140[i] > (float)*(unsigned*)next)
            do {
                if (next >= base + gRecSize_9f5180[i])
                    break;
                gRecOffset_9f51c0[i] += 0x20;
                next += 0x20;
                f += 0x20;
            } while (gRecTime_9f5140[i] > (float)*(unsigned*)next);
        if (gRecTime_9f5140[i] < (float)*(unsigned*)f)
            do {
                if (f <= base)
                    break;
                gRecOffset_9f51c0[i] -= 0x20;
                f -= 0x20;
                next -= 0x20;
            } while (gRecTime_9f5140[i] < (float)*(unsigned*)f);
        if (next >= base + gRecSize_9f5180[i]) {
            if (gRecLooped_9f50e0[i]) {
                gRecOffset_9f51c0[i] = 0;
                gRecTime_9f5140[i] = 0.0f;
            } else
                StopPlaybackOfVehicle(gRecVehicle_9f5240[i]);
        } else {
            RestoreFrame_45e0c0(gRecVehicle_9f5240[i], f, 0);
            unsigned t0 = *(unsigned*)f;
            float num = gRecTime_9f5140[i] - (float)t0;
            float t = num / (float)(*(unsigned*)next - t0);
            InterpolateFrame_45e1b0(gRecVehicle_9f5240[i], next, t);
            if (*(int*)(gRecVehicle_9f5240[i] + 0x594) == 6)
                ((CTrain*)gRecVehicle_9f5240[i])->Func_706f90();
            ((void(__thiscall*)(char*, int))(*(void***)gRecVehicle_9f5240[i])[0x5c / 4])(gRecVehicle_9f5240[i], 0);
            ((CVehicle*)gRecVehicle_9f5240[i])->UpdateSectorEntries();
            ((CVehicle*)gRecVehicle_9f5240[i])->UpdateRW();
            ((CVehicle*)gRecVehicle_9f5240[i])->UpdateRwFrame();
            char* v = gRecVehicle_9f5240[i];
            CVector* p = *(char**)(v + 0x14) ? (CVector*)(*(char**)(v + 0x14) + 0x30) : (CVector*)(v + 4);
            MarkPlaybackArea(*p, 5.0f, v, 1);
        }
    }
}

extern int gRecIndex[16];                    // 0x9f5070: car recording index per slot
void Func_45e900_45f(int slot, CVector pos); // 0x45e900
// starts playing car recording `path` on veh in the first free slot; useCarAI (stored at 0x9f50c0) keeps
// the vehicle's AI driving (mission 0x22) instead of the physics flags
// 0x45ef80
void StartPlaybackRecordedCar(char* veh, int path, int useCarAI, int looped) {
    // unidiomatic: the original keeps one register for the index and resets it unconditionally when the scan falls through
    int idx;
    for (idx = 0; idx < gNumCarRecs_9f7030; idx++)
        if (gCarRecs_9f5280[idx].number == path)
            goto found_rec;
    idx = 0;
found_rec:
    int s = 0;
    while (gRecActive_9f50f0[s] && ++s < 16) {
    }
    char** slot = &gRecVehicle_9f5240[s];
    *slot = veh;
    ((CEntity*)veh)->RegisterReference((CEntity**)slot);
    gRecTime_9f5140[s] = 0.0f;
    gRecLooped_9f50e0[s] = (char)looped;
    gRecIndex[s] = idx;
    gRecSpeed_9f5100[s] = 1.0f;
    CCarRec_9f5280* r = &gCarRecs_9f5280[idx];
    char* buf = (char*)r->data;
    int size = r->pad[0];
    ((char*)r)[0xc]++; // users
    gRecPaused_9f50c0[s] = (char)useCarAI;
    char* v = *slot;
    gRecOffset_9f51c0[s] = 0;
    gRecBuffer_9f5200[s] = buf;
    gRecSize_9f5180[s] = size;
    gRecActive_9f50f0[s] = 1;
    gRecTimeFrozen_9f50d0[s] = 0;
    if ((char)useCarAI) {
        v[0x3ba] = 0x22;
        char* m = *(char**)(veh + 0x14);
        CVector* p = m ? (CVector*)(m + 0x30) : (CVector*)(veh + 4);
        Func_45e900_45f(s, *p);
        (*slot)[0x424] = (char)s;
        return;
    }
    *(unsigned*)(v + 0x40) |= 4;
    *(unsigned*)(*slot + 0x40) &= ~8u;
    (*slot)[0x424] = (char)s;
}

// 0x8994b0 target: ??__Eg_9ef5f8@@YAXXZ
float g_9ef5f8 = g_914864 * 10.0; // 0x9ef5f8
extern float g_914a94;            // 0x914a94
// 0x899500 target: ??__Eg_9f5060@@YAXXZ
float g_9f5060 = g_914a94 * 10.0; // 0x9f5060
extern float g_914aa8;            // 0x914aa8
// 0x899520 target: ??__Eg_9f7034@@YAXXZ
float g_9f7034 = g_914aa8 * 10.0; // 0x9f7034

class SUnk_9f02ee;
// 0x4582c0
CStatic_4582c0::CStatic_4582c0() {}
// 0x8994d0 target: ??__Eg_9ef608@@YAXXZ
// 0x89d2a0 target: ??__Fg_9ef608@@YAXXZ
CStatic_4582c0 g_9ef608[50]; // 0x9ef608

struct CarRecordingFrame_45e {
    unsigned time;
    short velocity[3];
    signed char right[3], forward[3];
    signed char steer, accelerator, brake;
    unsigned char handbrake;
    CVector pos;
};
typedef char CarRecordingFrame_size_check[sizeof(CarRecordingFrame_45e) == 0x20 || sizeof(void*) != 4 ? 1 : -1];

void* RwMalloc(unsigned size, int hint);                                            // 0x778660
unsigned RwStreamRead(void* stream, void* buffer, unsigned size);                   // 0x8211e0
int RwStreamClose(void* stream, void* data);                                        // 0x821630
CVector* CrossRecordingBasis_45e(CVector* out, const CVector* a, const CVector* b); // 0x5b3220

extern float g_8a1ef8_45e; // 0x8a1ef8 (2^32 as float, unsigned fix-up)

// 0x45e720 target: ?SmoothCarRecordingTimes_45e720@@YAXH@Z
__declspec(noinline) void SmoothCarRecordingTimes_45e720(int index) {
    if ((unsigned)gCarRecs_9f5280[index].pad[0] - 0x20 > 0x20) {
        int* base = (int*)gCarRecs_9f5280[index].data;
        int* p = base + 0x10;
        int negBase = -0x20 - (intptr_t)base;
        do {
            int sum = p[-0x10] + *p;
            double d = (double)sum;
            if (sum < 0)
                d += g_8a1ef8_45e;
            p[-8] = (int)(d * 0.5);
            p += 8;
        } while ((unsigned)((intptr_t)p + negBase) < (unsigned)gCarRecs_9f5280[index].pad[0] - 0x20);
    }
}

// 0x45ef00
void LoadCarRecording_45ef00(void* stream, int index, int size) {
    void* buffer = RwMalloc(size, 0);
    gCarRecs_9f5280[index].data = (intptr_t)buffer;
    gCarRecs_9f5280[index].pad[0] = RwStreamRead(stream, buffer, 9999999);
    RwStreamClose(stream, 0);
    for (int offset = 0; offset < gCarRecs_9f5280[index].pad[0]; offset += sizeof(CarRecordingFrame_45e)) {
        CarRecordingFrame_45e* frames = (CarRecordingFrame_45e*)gCarRecs_9f5280[index].data;
        if (!frames[offset / sizeof(*frames)].time && offset != 0)
            gCarRecs_9f5280[index].pad[0] = offset;
    }
    SmoothCarRecordingTimes_45e720(index);
}

// 0x45e000
void DecodeRecordingMatrix_45e000(CMatrix* matrix, const CarRecordingFrame_45e* frame) {
    matrix->right.x = (float)(frame->right[0] / 127.0);
    matrix->right.y = (float)(frame->right[1] / 127.0);
    matrix->right.z = (float)(frame->right[2] / 127.0);
    matrix->up.x = (float)(frame->forward[0] / 127.0);
    matrix->up.y = (float)(frame->forward[1] / 127.0);
    matrix->up.z = (float)(frame->forward[2] / 127.0);
    CVector cross;
    CVector at = *CrossRecordingBasis_45e(&cross, &matrix->right, &matrix->up);
    matrix->at.x = at.x;
    matrix->at.y = at.y;
    matrix->at.z = at.z;
    matrix->pos.x = frame->pos.x;
    matrix->pos.y = frame->pos.y;
    matrix->pos.z = frame->pos.z;
}

// 0x45e0c0
void RestoreFrame_45e0c0(char* v, char* bytes, bool stop) {
    const CarRecordingFrame_45e* frame = (const CarRecordingFrame_45e*)bytes;
    DecodeRecordingMatrix_45e000(*(CMatrix**)(v + 0x14), frame);
    float* velocity = (float*)(v + 0x44);
    for (int i = 0; i < 3; ++i)
        velocity[i] = (float)(frame->velocity[i] / 16383.5);
    *(float*)(v + 0x50) = 0.0f;
    *(float*)(v + 0x54) = 0.0f;
    *(float*)(v + 0x58) = 0.0f;
    *(float*)(v + 0x494) = (float)(frame->steer / 20.0);
    *(float*)(v + 0x49c) = (float)(frame->accelerator / 100.0);
    *(float*)(v + 0x4a0) = (float)(frame->brake / 100.0);
    if (frame->handbrake)
        v[0x428] |= 0x20;
    else
        v[0x428] &= ~0x20;
    if (stop) {
        v[0x428] &= ~0x20;
        *(float*)(v + 0x49c) = 0.0f;
        *(float*)(v + 0x4a0) = 0.0f;
        velocity[0] = 0.0f;
        velocity[1] = 0.0f;
        velocity[2] = 0.0f;
    }
    if (*(int*)(v + 0x590) == 9)
        v[0x614] &= ~0x18;
}

CMatrix* AddMatrices_5b26e0(CMatrix* out, const CMatrix* left, const CMatrix* right); // 0x5b26e0

// 0x45e1b0
void InterpolateFrame_45e1b0(char* v, char* bytes, float t) {
    const CarRecordingFrame_45e* frame = (const CarRecordingFrame_45e*)bytes;
    CMatrix to;
    CMatrix from(*(CMatrix*)*(char**)(v + 0x14));
    DecodeRecordingMatrix_45e000(&to, frame);
    float complement = 1.0f - t;
    float* tf = (float*)&to;
    float* ff = (float*)&from;
    for (int i = 0; i < 12; i += 3) {
        tf[i] = tf[i] * t;
        tf[i + 1] = tf[i + 1] * t;
        tf[i + 2] = tf[i + 2] * t;
    }
    to.pos.x = to.pos.x * t;
    to.pos.y = to.pos.y * t;
    to.pos.z = to.pos.z * t;
    for (int i = 0; i < 12; i += 3) {
        ff[i] = ff[i] * complement;
        ff[i + 1] = ff[i + 1] * complement;
        ff[i + 2] = ff[i + 2] * complement;
    }
    from.pos.x = from.pos.x * complement;
    from.pos.y = from.pos.y * complement;
    from.pos.z = from.pos.z * complement;
    CMatrix sum;
    AddMatrices_5b26e0(&sum, &to, &from);
    (*(CMatrix**)(v + 0x14))->Func_5b1e10(&sum);
    float* velocity = (float*)(v + 0x44);
    for (int i = 0; i < 3; ++i)
        velocity[i] = t * ((float)frame->velocity[i] / 16383.0f) + velocity[i] * complement;
}

bool BulkCall_54d7d0();                                            // 0x54d7d0
void BulkCall_45d0c0(CVector pos, int money);                      // 0x45d0c0
void BulkCall_45d1e0(float, float, float, float*, float*, float*); // 0x45d1e0

// 0x45d8f0
void CPed::Func_45d8f0() {
    char* p = (char*)this;
    if (!BulkCall_54d7d0())
        return;
    int v = this->m_pedType;
    if (v == 6 || v == 0x12 || v == 0x13)
        return;
    if (this->m_createdBy == 2 && (this->field_470 & 0x20000) == 0)
        return;
    if (this->field_46c & 0x100)
        return;
    unsigned int n = (*(unsigned short*)&this->field_756);
    if (n < 10)
        return;
    char* m = (*(char**)&this->m_matrix);
    CVector* pos = m ? (CVector*)(m + 0x30) : (CVector*)(p + 4);
    BulkCall_45d0c0(*pos, n);
    (*(unsigned short*)&this->field_756) = 0;
}

// 0x45d980
void CPed::Func_45d980(float* param_2, float* param_3, float* param_4) {
    int param_1 = (intptr_t)this;
    int iVar1;
    int iVar2;
    int iVar3;
    unsigned int* puVar4;

    iVar3 = (*(int*)&this->m_matrix);
    iVar1 = iVar3 + 0x30;
    if (iVar3 == 0) {
        iVar1 = param_1 + 4;
        iVar2 = param_1 + 4;
        puVar4 = (unsigned int*)(param_1 + 4);
    } else {
        iVar2 = iVar3 + 0x30;
        puVar4 = (unsigned int*)(iVar3 + 0x30);
    }
    BulkCall_45d1e0((float)(*puVar4), (float)(*(unsigned int*)(iVar2 + 4)), (float)(*(unsigned int*)(iVar1 + 8)), (float*)(param_2), (float*)(param_3), (float*)(param_4));
    return;
}

extern float gIndexedDraft_9f5100;          // 0x9f5100
extern unsigned char gIndexedDraft_9f50f0;  // 0x9f50f0
extern unsigned char gIndexedDraft_9f50f1;  // 0x9f50f1
extern unsigned char gIndexedDraft_9f50f2;  // 0x9f50f2
extern unsigned char gIndexedDraft_9f50f3;  // 0x9f50f3
extern unsigned int gIndexedDraft_9f0040;   // 0x9f0040
extern unsigned int gIndexedDraft_9f5240;   // 0x9f5240
extern unsigned int gIndexedDraft_9f5244;   // 0x9f5244
extern unsigned int gIndexedDraft_9f5248;   // 0x9f5248
extern unsigned int gIndexedDraft_9f524c;   // 0x9f524c
extern unsigned short gIndexedDraft_9f003c; // 0x9f003c
extern unsigned short gIndexedDraft_9f02f2; // 0x9f02f2

// 0x459640
void Func_459640(unsigned int param_1) {
    unsigned int v = param_1 | (unsigned int)(unsigned short)g_9f02f2[param_1].field_0 << 16;
    unsigned int uVar1 = (unsigned int)gIndexedDraft_9f003c;
    (&gIndexedDraft_9f0040)[uVar1] = v;
    gIndexedDraft_9f003c = gIndexedDraft_9f003c + 1;
    if (gIndexedDraft_9f003c >= 0x14) {
        gIndexedDraft_9f003c = 0;
    }
    return;
}

// 0x45b160
unsigned int Func_45b160(unsigned int param_1) {
    unsigned short uVar1 = (&gIndexedDraft_9f02f2)[param_1 * 0x10];

    if (uVar1 < 0xfffe)
        uVar1 = uVar1 + 1;
    else
        uVar1 = 1;
    (&gIndexedDraft_9f02f2)[param_1 * 0x10] = uVar1;
    return (unsigned int)uVar1 << 0x10 | param_1;
}

// 0x45de70
void Func_45de70(int param_1, float param_2) {
    int i = 0;
    do {
        if (gRecActive_45dd[i] && (intptr_t)gRecVehicle_45dd[i] == param_1) {
            goto store;
        }
        if (gRecActive_45dd[i + 1] && (intptr_t)gRecVehicle_45dd[i + 1] == param_1) {
            i = i + 1;
            goto store;
        }
        if (gRecActive_45dd[i + 2] && (intptr_t)gRecVehicle_45dd[i + 2] == param_1) {
            i = i + 2;
            goto store;
        }
        if (gRecActive_45dd[i + 3] && (intptr_t)gRecVehicle_45dd[i + 3] == param_1) {
            i = i + 3;
            goto store;
        }
        i = i + 4;
    } while (i < 16);
    return;
store:
    if (i < 16) {
        gRecSpeed_9f5100[i] = param_2;
    }
}

unsigned int* TypedBulkCall_7771e0(int, char); // 0x7771e0

extern float gMoreDraft_8a1dc8;                                                                        // 0x8a1dc8
extern float gMoreDraft_8a24b8;                                                                        // 0x8a24b8
unsigned int MoreBulkCall_769940(int, int, int, float, float, float, int, unsigned char, float, char); // 0x769940

// Field offsets follow the original object layout.

extern unsigned char gBulkAddress_9f50d3; // 0x9f50d3
extern unsigned char gGlobalDraft_9f50d0; // 0x9f50d0
extern unsigned char gGlobalDraft_9f50d1; // 0x9f50d1
extern unsigned char gGlobalDraft_9f50d2; // 0x9f50d2
extern unsigned char gGlobalDraft_9f50f0; // 0x9f50f0
extern unsigned char gGlobalDraft_9f50f1; // 0x9f50f1
extern unsigned char gGlobalDraft_9f50f2; // 0x9f50f2
extern unsigned char gGlobalDraft_9f50f3; // 0x9f50f3
extern unsigned int gGlobalDraft_9f5240;  // 0x9f5240
extern unsigned int gGlobalDraft_9f5244;  // 0x9f5244
extern unsigned int gGlobalDraft_9f5248;  // 0x9f5248
extern unsigned int gGlobalDraft_9f524c;  // 0x9f524c

// 0x45df80
void Func_45df80(int param_1) {
    int iVar1;

    iVar1 = 0;
    do {
        if (((&gGlobalDraft_9f50f0)[iVar1] != '\0') && ((&gGlobalDraft_9f5240)[iVar1] == param_1)) break;
        if (((&gGlobalDraft_9f50f1)[iVar1] != '\0') && ((&gGlobalDraft_9f5244)[iVar1] == param_1)) {
            (&gGlobalDraft_9f50d1)[iVar1] = 0;
            return;
        }
        if (((&gGlobalDraft_9f50f2)[iVar1] != '\0') && ((&gGlobalDraft_9f5248)[iVar1] == param_1)) {
            (&gGlobalDraft_9f50d2)[iVar1] = 0;
            return;
        }
        if (((&gGlobalDraft_9f50f3)[iVar1] != '\0') && ((&gGlobalDraft_9f524c)[iVar1] == param_1)) {
            *(unsigned char*)(iVar1 + ((uintptr_t)&gBulkAddress_9f50d3)) = 0;
            return;
        }
        iVar1 = iVar1 + 4;
    } while (iVar1 < 0x10);
    (&gGlobalDraft_9f50d0)[iVar1] = 0;
    return;
}

bool NextBulkCall_415ae0(float*, float*); // 0x415ae0
// kept: the real CColLine ctor (ColLine.h) is inlined here and costs the match of 0x45d000 / 0x45d810
class CNextBulkCall_4100f0 {
public:
    void* Call(unsigned int*, unsigned int*); // 0x4100f0
};
extern float gNextDraft_8a1dc8;                                                                                            // 0x8a1dc8
extern float gNextDraft_8a24b8;                                                                                            // 0x8a24b8
extern unsigned char gNextDraft_9f50d0;                                                                                    // 0x9f50d0
extern unsigned char gNextDraft_9f50d1;                                                                                    // 0x9f50d1
extern unsigned char gNextDraft_9f50d2;                                                                                    // 0x9f50d2
extern unsigned char gNextDraft_9f50f0;                                                                                    // 0x9f50f0
extern unsigned char gNextDraft_9f50f1;                                                                                    // 0x9f50f1
extern unsigned char gNextDraft_9f50f2;                                                                                    // 0x9f50f2
extern unsigned char gNextDraft_9f50f3;                                                                                    // 0x9f50f3
extern unsigned int gNextDraft_9f5240;                                                                                     // 0x9f5240
extern unsigned int gNextDraft_9f5244;                                                                                     // 0x9f5244
extern unsigned int gNextDraft_9f5248;                                                                                     // 0x9f5248
extern unsigned int gNextDraft_9f524c;                                                                                     // 0x9f524c
int GenerateNewPickup(CVector pos, short model, unsigned char type, int ammo, short money, bool forced, const char* name); // 0x45b650
unsigned int* NextBulkCall_7771e0(int, char);                                                                              // 0x7771e0
bool NextBulkCall_769940(int, int, int, CVector, int, unsigned char, float, char);                                         // 0x769940 (CVector by value)
unsigned short* NextBulkCall_550530(int);                                                                                  // 0x550530

// Field offsets follow the original object layout.
class CNextBulkView_458e20 {
public:
    void Func_45d000(unsigned int param_2, unsigned int param_3);
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x4];
    int field_4; // +0x4
};

// 0x458f90
void Func_458f90(char* param_1) {
    char cVar1;
    char* pcVar2;
    int iVar3;
    void* pvVar4;

    pcVar2 = param_1;
    char* pcVar5 = pcVar2 + 1;
    do {
        cVar1 = *pcVar2;
        pcVar2 = pcVar2 + 1;
    } while (cVar1 != '\0');
    iVar3 = (intptr_t)pcVar2 - (intptr_t)pcVar5;
    if ((2 < iVar3) && (param_1[iVar3 + -2] == '_')) {
        pvVar4 = NextBulkCall_550530((int)(0));
        switch (*(unsigned short*)((intptr_t)pvVar4 + 0x10a)) {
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
void Func_45ba10(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8) {
    void* pvVar1;

    pvVar1 = NextBulkCall_7771e0((int)(param_4), (char)('\x01'));
    // the original call site passes every argument as a full dword (an int-typed prototype): view GenerateNewPickup that way
    ((int (*)(CVector, int, int, int, int, int, const char*))GenerateNewPickup)(*(CVector*)&param_1, (int)*(unsigned int*)((intptr_t)pvVar1 + 0xc), (int)param_5, (int)param_6, 0, (int)param_7, (const char*)param_8);
    return;
}

// 0x45d000
void CNextBulkView_458e20::Func_45d000(unsigned int param_2, unsigned int param_3) {
    int param_1 = (intptr_t)this;
    int iVar1;
    bool bVar2;
    unsigned int* puVar3;
    float* pfVar4;
    unsigned char local_38[32];
    float vec[5]; // only 4 are used; the 5th reproduces the original's 0x34 frame (layout, not behaviour)

    ((CNextBulkCall_4100f0*)(local_38))->Call((unsigned int*)((void*)param_2), (unsigned int*)((void*)param_3));
    iVar1 = this->field_4;
    if (iVar1 != 0) {
        if (*(int*)(iVar1 + 0x14) != 0) {
            puVar3 = (unsigned int*)(*(int*)(iVar1 + 0x14) + 0x30);
        } else {
            puVar3 = (unsigned int*)(iVar1 + 4);
        }
        ((unsigned int*)vec)[0] = puVar3[0];
        ((unsigned int*)vec)[1] = puVar3[1];
        ((unsigned int*)vec)[2] = puVar3[2];
        vec[3] = gNextDraft_8a24b8;
        bVar2 = NextBulkCall_415ae0((float*)(local_38), vec);
        if (bVar2) {
            iVar1 = *(int*)(this->field_4 + 0x14);
            if (iVar1 != 0) {
                pfVar4 = (float*)(iVar1 + 0x30);
            } else {
                pfVar4 = (float*)(this->field_4 + 4);
            }
            NextBulkCall_769940((int)(0), (int)(0), (int)(8), *(CVector*)pfVar4, (int)(0), (unsigned char)(1), gNextDraft_8a1dc8, (char)('\0'));
            ((CPickup_459*)((void*)param_1))->Remove();
        }
    }
    return;
}

// 0x45def0
void Func_45def0(int param_1) {
    int iVar1;

    iVar1 = 0;
    do {
        if (((&gNextDraft_9f50f0)[iVar1] != '\0') && ((&gNextDraft_9f5240)[iVar1] == param_1)) break;
        if (((&gNextDraft_9f50f1)[iVar1] != '\0') && ((&gNextDraft_9f5244)[iVar1] == param_1)) {
            (&gNextDraft_9f50d1)[iVar1] = 1;
            return;
        }
        if (((&gNextDraft_9f50f2)[iVar1] != '\0') && ((&gNextDraft_9f5248)[iVar1] == param_1)) {
            (&gNextDraft_9f50d2)[iVar1] = 1;
            return;
        }
        if (((&gNextDraft_9f50f3)[iVar1] != '\0') && ((&gNextDraft_9f524c)[iVar1] == param_1)) {
            (&gNextDraft_9f50d0)[iVar1 + 3] = 1;
            return;
        }
        iVar1 = iVar1 + 4;
    } while (iVar1 < 0x10);
    (&gNextDraft_9f50d0)[iVar1] = 1;
    return;
}

bool LayoutBulkCall_415ae0(float*, float*); // 0x415ae0
// kept: the real CColLine ctor (ColLine.h) is inlined here and costs the match
// kept: CPickup_459::Remove is defined in this unit and would be inlined here
class CLayoutBulkCall_459b20 {
public:
    void Call(); // 0x459b20
};
class CLayoutBulkCall_4100f0 {
public:
    void* Call(unsigned int*, unsigned int*); // 0x4100f0
};
extern double gLayoutDraft_8a1ed8;                                                               // 0x8a1ed8
extern float gLayoutDraft_8a1dc8;                                                                // 0x8a1dc8
extern float gLayoutDraft_8a24b8;                                                                // 0x8a24b8
extern int gLayoutDraft_9f02dc;                                                                  // 0x9f02dc
extern short gLayoutDraft_9f02e8;                                                                // 0x9f02e8
extern unsigned int gLayoutAddress_9f505c;                                                       // 0x9f505c
extern unsigned char gLayoutAddress_9f5064;                                                      // 0x9f5064
extern unsigned char gLayoutAddress_9f5068;                                                      // 0x9f5068
extern unsigned int gLayoutDraft_9f02e4;                                                         // 0x9f02e4
bool LayoutBulkCall_769940(int, int, int, float, float, float, int, unsigned char, float, char); // 0x769940

// 0x459580
void Func_459580(unsigned int param_1) {
    // Each draft entry is 0x20 bytes: a time at +0 and a type byte at +0x10; five per 0xa0-byte slot.
    struct Entry {
        unsigned int time;
        unsigned char pad[0xc];
        unsigned char type;
        unsigned char pad2[0xf];
    };
    Entry* e = (Entry*)&gLayoutDraft_9f02e4;
    do {
        for (int i = 0; i < 5; i++) {
            if (e[i].type != '\0' && e[i].type != '\x10') {
                if (e[i].time > param_1) e[i].time = e[i].time - param_1;
                else e[i].time = 0;
            }
        }
        e += 5;
    } while ((intptr_t)e < (intptr_t)&gLayoutAddress_9f5064);
}

// 0x45b480
void Func_45b480(float param_1, float param_2, float param_3, float param_4, float param_5, float param_6) {
    double scale = gLayoutDraft_8a1ed8; // kept as double: the original multiplies in double
    struct E {
        short v[3];
        char pad[6];
        char on;
        char pad2[0x13];
    };
    E* p = (E*)&gLayoutDraft_9f02e8;
    E* end = (E*)&gLayoutAddress_9f5068;
    do {
        if (p->on != 0) {
            float v = (float)((double)(int)p->v[0] * scale);
            if (v >= param_1 && v <= param_2) {
                v = (float)((double)(int)p->v[1] * scale);
                if (v >= param_3 && v <= param_4) {
                    v = (float)((double)(int)p->v[2] * scale);
                    if (v >= param_5 && v <= param_6) {
                        ((CPickup_459*)((char*)&p->v[0] - 0x10))->Remove();
                        scale = gLayoutDraft_8a1ed8;
                    }
                }
            }
        }
        p++;
    } while (p < end);
}

// 0x45d810
void Func_45d810(unsigned int param_1, unsigned int param_2) {
    int iVar1;
    bool bVar2;
    unsigned int* puVar3;
    float* pdVar4;
    int* piVar5;
    unsigned char local_38[32];
    struct {
        unsigned int v[3];
        float r;          // 0x8a24b8 (+0xc)
        unsigned int pad; // frame size only
    } local_18;

    piVar5 = &gLayoutDraft_9f02dc;
    do {
        if ((char)piVar5[6] == '\f') {
            ((CLayoutBulkCall_4100f0*)(local_38))->Call((unsigned int*)((void*)param_1), (unsigned int*)((void*)param_2));
            iVar1 = *piVar5;
            if (iVar1 != 0) {
                if (*(int*)(iVar1 + 0x14) == 0) {
                    puVar3 = (unsigned int*)(iVar1 + 4);
                } else {
                    puVar3 = (unsigned int*)(*(int*)(iVar1 + 0x14) + 0x30);
                }
                local_18.v[0] = puVar3[0];
                local_18.v[1] = puVar3[1];
                local_18.r = gLayoutDraft_8a24b8;
                local_18.v[2] = puVar3[2];
                bVar2 = LayoutBulkCall_415ae0((float*)(local_38), (float*)(&local_18));
                if (bVar2) {
                    iVar1 = *(int*)(*piVar5 + 0x14);
                    if (iVar1 == 0) {
                        pdVar4 = (float*)(*piVar5 + 4);
                    } else {
                        pdVar4 = (float*)(iVar1 + 0x30);
                    }
                    LayoutBulkCall_769940((int)(0), (int)(0), (int)(8), pdVar4[0], pdVar4[1], pdVar4[2], (int)(0), (unsigned char)(1), (float)(gLayoutDraft_8a1dc8), (char)('\0'));
                    ((CLayoutBulkCall_459b20*)(piVar5 + -1))->Call();
                }
            }
        }
        piVar5 = piVar5 + 8;
    } while ((intptr_t)piVar5 < ((intptr_t)&gLayoutAddress_9f505c));
    return;
}

extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what);
extern unsigned char gBranchAddress_9f7034; // 0x9f7034
extern unsigned int gBranchDraft_9f5284;    // 0x9f5284
void BranchBulkCall_408cd0(int);            // 0x408cd0

// 0x45dcc0
// frees every car recording slot still holding data and removes its streaming entry
void Func_45dcc0() {
    for (int i = 0; i < 475; i++) {
        if (gRecs_9f5284[i].a) {
            RwFree_45dd((void*)gRecs_9f5284[i].a);
            gRecs_9f5284[i].a = 0;
            RemoveModel_45dd(i + 0x649b);
        }
    }
}

// 0x45e6d0
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void Func_45e6d0(int param_1) {
    unsigned int* puVar1;
    unsigned int iVar2;

    iVar2 = 0;
    puVar1 = &gBranchDraft_9f5284;
    do {
        if (((puVar1[-1] == (unsigned int)param_1) && (*puVar1 != 0)) &&
            (*(char*)(puVar1 + 2) == '\0')) {
            RwFree_45dd((void*)*puVar1);
            *puVar1 = 0;
            BranchBulkCall_408cd0((int)(iVar2 + 0x649b));
        }
        puVar1 = puVar1 + 4;
        iVar2 = iVar2 + 1;
    } while ((intptr_t)puVar1 < (intptr_t)&gBranchAddress_9f7034);
    return;
}

// ---- Drafted unstarted functions (22) ----

extern CCamera gCamera;                         // 0xbfc448
extern int gUnk458_PlayerMoney;                 // 0xc10188
extern unsigned short gUnk458_Model93ffe0;      // 0x93ffe0
extern void* gUnk458_ShadowTex;                 // 0xcdb304
extern char gUnk458_CamFlag_bfcdb8;             // 0xbfcdb8
extern char gUnk458_Frustum1[];                 // 0xbfce94
extern char gUnk458_Frustum2[];                 // 0xbfcedc
extern unsigned char gUnk458_RecPlayFlag[16];   // 0x9f50c0
extern unsigned char gUnk458_RecActive[16];     // 0x9f50f0
extern int gUnk458_RecSlot[16];                 // 0x9f5070
extern float gUnk458_RecTime[16];               // 0x9f5140
extern unsigned int gUnk458_RecSize[16];        // 0x9f5180
extern unsigned int gUnk458_RecOffset[16];      // 0x9f51c0
extern char* gUnk458_RecData[16];               // 0x9f5200
extern void* gUnk458_RecVeh[16];                // 0x9f5240
extern char gUnk458_RecEntries[];               // 0x9f5280
extern short gUnk458_LineIndices[];             // 0xced2a8
extern char gUnk458_LineVerts[];                // 0xcef2a8
extern void* gUnk458_PlayerRemoteVeh[];         // 0xc10180
extern unsigned char gUnk458_PlayerMaxHealth[]; // 0xc1021f
extern unsigned char gUnk458_PlayerMaxArmour[]; // 0xc10220

void Unk458_IncrementStat(unsigned short stat, float amount);                                                                                                                                                                                                        // 0x572cd0
float Unk458_GetStatValue(unsigned short stat);                                                                                                                                                                                                                      // 0x56f540
void Unk458_ShowCollectableMsg(const char* key, int a, int b, int c);                                                                                                                                                                                                // 0x44aa80
void Unk458_AddShadow(unsigned id, unsigned char type, void* tex, CVector* pos, float x1, float y1, float x2, float y2, short intensity, unsigned char r, unsigned char g, unsigned char b, float zDist, float scale, float drawDist, bool temporary, float upDist); // 0x74b1d0
void Unk458_ResetAdrenaline();                                                                                                                                                                                                                                       // 0x6271c0
void Unk458_AddHealthStat(int delta);                                                                                                                                                                                                                                // 0x573e70
float Unk458_FindGroundZFor3DCoord(float x, float y, float z, char* found, void* entity);                                                                                                                                                                            // 0x582a50
char Unk458_GetIsLineOfSightClear(CVector* a, CVector* b, bool buildings, bool vehicles, bool peds, bool objects, bool dummies, bool seeThrough, bool ignoreCamera);                                                                                                 // 0x583820
int Unk458_TestSphereAgainstWorld(float x, float y, float z, float radius, void* ignore, bool buildings, bool vehicles, bool peds, bool objects, bool dummies, bool doCamera);                                                                                       // 0x5831a0
void Unk458_RestoreFrame(char* v, char* bytes, bool stop);                                                                                                                                                                                                           // 0x45e0c0
int Unk458_RwIm3DTransform(void* verts, unsigned numVerts, void* ltm, unsigned flags);                                                                                                                                                                               // 0x823c60
int Unk458_RwIm3DRenderIndexedPrimitive(int primType, short* indices, int numIndices);                                                                                                                                                                               // 0x823d60
int Unk458_RwIm3DEnd();                                                                                                                                                                                                                                              // 0x823d30
void Unk458_FindNearestRecordingPoint(int slot, float x, float y, float z);                                                                                                                                                                                          // 0x45e900
void Unk458_FreeRecordingData(void* ptr);                                                                                                                                                                                                                            // 0x778680
char Unk458_IsHeliModel(int model);                                                                                                                                                                                                                                  // 0x4cfb90
char Unk458_IsBikeModel(int model);                                                                                                                                                                                                                                  // 0x4cfbd0
void* Unk458_VehPoolNew(unsigned size);                                                                                                                                                                                                                              // 0x71d270
void Unk458_SetupRemoteVehicle(void* veh);                                                                                                                                                                                                                           // 0x4314d0

// The matrix is re-checked before every store (the original inlines the lazy allocation each time).
#define MATRIX_459220(e)                              \
    if ((e)->m_matrix == 0) {                         \
        (e)->AllocateMatrix();                        \
        (e)->m_placement.UpdateMatrix((e)->m_matrix); \
    }
// 0x459220
void Func_459220(CEntity* entity) {
    float angle = (float)((float)(gPickupTime_459 & 0x7ff) * 0.003056640736758709);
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
void Func_4596d0() {
    AudioEngine.ReportFrontendAudioEvent(0xd, 0.0f, 1.0f);
    Unk458_IncrementStat(0xf3, 1.0f);
    gUnk458_PlayerMoney += 100;
    double cur = Unk458_GetStatValue(0xf3);
    if (cur == (double)Unk458_GetStatValue(0xf4)) {
        Unk458_ShowCollectableMsg("OY_ALL", -1, 5000, -1);
        gUnk458_PlayerMoney += 100000;
        return;
    }
    int totI = (int)Unk458_GetStatValue(0xf4);
    int curI = (int)Unk458_GetStatValue(0xf3);
    Unk458_ShowCollectableMsg("OY_ONE", (unsigned short)curI, 5000, (unsigned short)totI);
}

// 0x4597a0
void Func_4597a0() {
    AudioEngine.ReportFrontendAudioEvent(0xd, 0.0f, 1.0f);
    Unk458_IncrementStat(0xf1, 1.0f);
    float ratio = 1000.0 / Unk458_GetStatValue(0xf2);
    Unk458_IncrementStat(0xe9, ratio);
    gUnk458_PlayerMoney += 100;
    double cur = Unk458_GetStatValue(0xf1);
    float tot2 = Unk458_GetStatValue(0xf2);
    if (cur == (double)tot2) {
        Unk458_ShowCollectableMsg("HO_ALL", -1, 5000, -1);
        gUnk458_PlayerMoney += 100000;
        return;
    }
    int totI = (int)Unk458_GetStatValue(0xf2);
    int curI = (int)Unk458_GetStatValue(0xf1);
    Unk458_ShowCollectableMsg("HO_ONE", (unsigned short)curI, 5000, (unsigned short)totI);
}

// 0x459890
void Func_459890() {
    for (int i = 0; i < 620; i++) {
        CPickup_459* p = &gPickups[i];
        if (p->type != 0 && p->object != 0) {
            if (p->object) {
                WorldRemove_459(p->object);
                if (p->object)
                    ((CEntityV_459*)p->object)->DeletingDtor(1);
                p->object = 0;
            }
            p->flags &= ~8u;
        }
    }
}

// 0x4598e0
char Func_4598e0_45b(int wt) {
    char* wi = GetWeaponInfo_45b(wt, 1);
    unsigned char flags = (unsigned char)(*(unsigned int*)(wi + 0x18) >> 1);
    if ((flags & 1) == 0) {
        char* ped = FindPlayerPed_45b(-1);
        if (((CPed*)ped)->GetIntelligence()->GetTaskJetPack() != 0)
            return 0;
    }
    return 1;
}

// 0x4599e0
bool Func_4599e0(float x, float y, float z, int weaponType, char pickupType, int ammo, int unk) {
    (void)unk;
    int model = *(int*)(GetWeaponInfo_45b(weaponType, 1) + 0xc);
    for (int i = 0; i < 364; i++) {
        CPickup_459* p = &gPickups[i];
        if (p->type == (unsigned char)pickupType && (unsigned short)p->model == model) {
            CVector pos, d;
            pos.x = p->x * 0.125;
            pos.y = p->y * 0.125;
            pos.z = p->z * 0.125;
            d.x = pos.x - x;
            d.y = pos.y - y;
            d.z = pos.z - z;
            if (sqrtf(d.MagnitudeSqrInline()) < 3.0f) {
                gPickups[i].ammo += ammo;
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
void Func_45a3a0(CEntity* entity) {
    CVector pos = *PlaceablePos_458(entity);
    const CVector& cam = *PlaceablePos_458(&gPickupCamera_459);
    CVector d = {cam.x - pos.x, cam.y - pos.y, cam.z - pos.z};
    float dist = sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
    if (dist < 14.0) {
        float phase = (float)((gPickupTime_459 + (uintptr_t)entity) & 0x7ff) * 0.003066406352445483;
        float sn = sinf(phase);
        float factor = (float)(0.5 + sn * 0.5);
        float intensity = (float)(((14.0 - dist) * factor) / 14.0);
        unsigned char c = (unsigned char)(int)(intensity * 255.0);
        Unk458_AddShadow((uintptr_t)entity, 2, gUnk458_ShadowTex, &pos, 2.0f, 0.0f, 0.0f, -2.0f,
                         0, c, c, c, 4.0f, 1.0f, 40.0f, false, 0.0f);
        RegisterCorona((uintptr_t)entity, 0, c, c, c, 255, &pos, 0.6f, 40.0f, 9,
                       0, 0, 0, 0, 0.0f, 0, 1.5f, 0, 15.0f, 0, 0);
    }
    float angle = (float)((gPickupTime_459 & 0xfff) * 0.0015283203683793545);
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
void Func_45a6f0(CEntity* entity) {
    CVector pos = *PlaceablePos_458(entity);
    const CVector& cam = *PlaceablePos_458(&gPickupCamera_459);
    CVector d = {cam.x - pos.x, cam.y - pos.y, cam.z - pos.z};
    float dist = sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
    if (dist < 20.0f) {
        float phase = (float)((gPickupTime_459 + (uintptr_t)entity) & 0x1ff) * 0.012265625409781933;
        float sn = sinf(phase);
        float factor = (float)(0.5 + sn * 0.5);
        float intensity = (float)(((20.0 - dist) * factor) / 20.0);
        unsigned char c = (unsigned char)(int)(intensity * 64.0);
        Unk458_AddShadow((uintptr_t)entity, 2, gUnk458_ShadowTex, &pos, 2.0f, 0.0f, 0.0f, -2.0f,
                         0, c, 0, 0, 4.0f, 1.0f, 40.0f, false, 0.0f);
        RegisterCorona((uintptr_t)entity, 0, c, 0, 0, 255, &pos, 0.6f, 40.0f, 9,
                       0, 0, 0, 0, 0.0f, 0, 1.5f, 0, 15.0f, 0, 0);
    }
    float angle = (float)((gPickupTime_459 & 0xfff) * 0.0015283203683793545);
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
bool Func_45ab50(float x, float y, float z, float radius) {
    for (int i = 0; i < 620; i++) {
        CPickup_459* p = &gPickups[i];
        CVector q = {p->x * 0.125, p->y * 0.125, p->z * 0.125};
        CVector d = {q.x - x, q.y - y, q.z - z};
        if (sqrtf(d.x * d.x + d.y * d.y + d.z * d.z) < radius)
            return true;
    }
    return false;
}

// Event object whose ctor/dtor run as a C++ scope (the original's SEH frame comes from this).
struct EventScope_458 {
    CEventScriptCommand ev;
    EventScope_458(int a, void* b, int c) : ev(a, (CTask*)b, c != 0) {}
};

// 0x45ac00
char Func_45ac00_45b(short model, int player) {
    CPlayerPed* ped;
    if (player > 0)
        ped = *(CPlayerPed**)(gPlayerInfos_45b[player]);
    else
        ped = *(CPlayerPed**)(gPlayerInfos_45b[gCurrentPlayer_45b]);
    if (model == (short)gModel_93fe44) {
        CPlayerPedData* pdata = ped->m_playerData;
        pdata->m_nPlayerFlags |= 2;
        (*(int*)&ped->m_playerData->m_nAdrenalineEndTime) = gTimeInMs_45b + 20000;
        ped->Func_6271c0();
        AudioEngine.ReportFrontendAudioEvent(9, 0.0f, 1.0f);
        return 1;
    }
    if (model == (short)gPickupModel_93fe48) {
        ped->field_548 = (float)gUnk458_PlayerMaxArmour[player * 0x190];
        AudioEngine.ReportFrontendAudioEvent(10, 0.0f, 1.0f);
        return 1;
    }
    if (model == (short)g_93fe4c) {
        AudioEngine.ReportFrontendAudioEvent(0xb, 0.0f, 1.0f);
        return 1;
    }
    if (model == (short)gPickupModel_93fe50) {
        unsigned delta = (unsigned)((float)gUnk458_PlayerMaxHealth[player * 0x190] - ped->field_540);
        Unk458_AddHealthStat(delta);
        ped->field_540 = (float)gUnk458_PlayerMaxHealth[player * 0x190];
        AudioEngine.ReportFrontendAudioEvent(8, 0.0f, 1.0f);
        return 1;
    }
    if (model == (short)gPickupModel_93fe54_459) {
        AudioEngine.ReportFrontendAudioEvent(0xb, 0.0f, 1.0f);
        return 1;
    }
    if (model == (short)gPickupModel_93fe58) {
        // the original asks the player ped twice (the second time only when the level is not below 0)
        int lvl = ((CPed*)FindPlayerPed_45b(-1))->GetWantedLevel() - 1;
        if (lvl < 0)
            lvl = 0;
        else
            lvl = ((CPed*)FindPlayerPed_45b(-1))->GetWantedLevel() - 1;
        ((CPed*)FindPlayerPed_45b(0))->SetWantedLevel(lvl);
        Unk458_IncrementStat(0xb6, 1.0f);
        AudioEngine.ReportFrontendAudioEvent(0xb, 0.0f, 1.0f);
        return 1;
    }
    if (model == (short)gPickupModel_93fe5c) {
        AudioEngine.ReportFrontendAudioEvent(0xb, 0.0f, 1.0f);
        return 1;
    }
    if (model == 0x172) {
        void* task = new CTaskSimpleJetPack(0, 1.0f, 0, 0);
        EventScope_458 ev(3, task, 0);
        CEventGroup* evGroup = (CEventGroup*)((*(char**)&ped->m_intelligence) + 0x68);
        evGroup->Add(&ev.ev, false);
        AudioEngine.ReportFrontendAudioEvent(0xb, 0.0f, 1.0f);
        return 1;
    }
    if (model == (short)gModel_93ffdc) {
        Func_4596d0();
        return 1;
    }
    if (model == (short)gUnk458_Model93ffe0) {
        Func_4597a0();
        return 1;
    }
    return 0;
}

// 0x45b1b0
void Func_45b1b0() {
    float bestDist = 10000.0f;
    int bestIdx = -1;
    for (int i = 0; i < 620; i++) {
        CPickup_459* p = &gPickups[i];
        if (p->type != 0x14)
            continue;
        const CVector& cam = *gPickupCamera_459.GetPosition();
        CVector pos;
        pos.x = p->x * 0.125f;
        pos.y = p->y * 0.125f;
        pos.z = p->z * 0.125f;
        float dx = pos.x - cam.x;
        float dy = pos.y - cam.y;
        float dz = pos.z - cam.z;
        float dist = sqrtf(dx * dx + dy * dy + dz * dz);
        if (dist < (70.0 / gCamera.Func_5173f0()) * 40.0) {
            if (gCamera.IsSphereVisibleM(&pos, 0.5f, gUnk458_Frustum1) ||
                (gUnk458_CamFlag_bfcdb8 && gCamera.IsSphereVisibleM(&pos, 0.5f, gUnk458_Frustum2))) {
                if (dist < bestDist) {
                    bestDist = dist;
                    bestIdx = i;
                }
            }
        }
    }
    if (bestIdx >= 0) {
        CPickup_459* p = &gPickups[bestIdx];
        p->Remove();
        gUnk458_PlayerMoney += 100;
        AudioEngine.ReportFrontendAudioEvent(0xd, 0.0f, 1.0f);
        Unk458_IncrementStat(0xe7, 1.0f);
        float cur = Unk458_GetStatValue(0xe7);
        float total = Unk458_GetStatValue(0xe8);
        if ((double)cur == (double)total) {
            Unk458_ShowCollectableMsg("SN_ALL", -1, 5000, -1);
            *(int*)(gPlayerInfos_45b[gCurrentPlayer_45b] + 0xb8) += 100000;
            return;
        }
        int totI = (int)Unk458_GetStatValue(0xe8);
        int curI = (int)Unk458_GetStatValue(0xe7);
        Unk458_ShowCollectableMsg("SN_ONE", curI, totI, 5000);
    }
}

// 0x45b5d0
void Func_45b5d0() {
    gNumPickupTexts_9f0090 = 0;
    for (int i = 0; i < 620; i++) {
        if (gPickups[i].type != 0)
            gPickups[i].Remove();
    }
    Func_458e20();
}

// 0x45d0c0
void BulkCall_45d0c0(CVector pos, int money) {
    int count = money / 20 + 1;
    if (count >= 7)
        count = 7;
    int perPickup = money / count;
    for (int i = 0; i < count; i++) {
        float a = (float)(rand() & 0xff) * 0.024543693f;
        pos.x += sinf(a) * 1.5f;
        a = (float)(rand() & 0xff) * 0.024543693f;
        pos.y += cosf(a) * 1.5f;
        char found;
        pos.z = Unk458_FindGroundZFor3DCoord(pos.x, pos.y, pos.z, &found, 0) + 0.5f;
        if (found) {
            int bonus = rand() & 3;
            GenerateNewPickup(pos, (short)gPickupModel_93fe24, 8, perPickup + bonus, 0, false, 0);
        }
    }
}

// 0x45d1e0
void BulkCall_45d1e0(float x, float y, float z, float* outX, float* outY, float* outZ) {
    for (int attempt = 0; attempt < 32; attempt++) {
        float angle = (float)(rand() & 0xff) * 0.024543693;
        float px = x + (float)sin(angle) * 1.5;
        float py = y + (float)cos(angle) * 1.5;
        char found = 0;
        float pz = Unk458_FindGroundZFor3DCoord(px, py, z, &found, 0) + 0.5f;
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
                if (attempt > 16 || !Func_45ab50(px, py, pz, 1.5f))
                    ok = true;
            } else if (attempt > 16) {
                ok = true;
            }
            if (ok) {
                bool checkDyn = attempt < 16;
                if (Unk458_GetIsLineOfSightClear(&end, &start, true, checkDyn, false, checkDyn, false, false, false)) {
                    if (attempt > 16 ||
                        Unk458_TestSphereAgainstWorld(px, py, pz, 0.3f, 0, false, true, false, false, false, false) == 0) {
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
    char* ped = (char*)this;
    if ((this->field_46c & 0x100) != 0 || (this->field_474 & 0x200) != 0)
        return;
    int* slot = (int*)(ped + 0x5a0);
    for (int i = 0; i < 13; i++, slot += 7) {
        int wt = slot[0];
        if (wt != 0 && wt != 0x28 && (slot[3] != 0 || ((CWeapon*)slot)->Func_76dcb0() != 0)) {
            float x, y, z;
            Func_45d980(&x, &y, &z);
            z += 0.5;
            int maxAmmo = (int)(gDefaultAmmo_914878[wt] >> 1);
            int ammo = slot[3] < maxAmmo ? slot[3] : maxAmmo;
            if (!Func_4599e0(x, y, z, wt, 4, ammo, 0)) {
                unsigned char pType = (this->field_478 & 0x80000) ? 0x16 : 4;
                int model = *(int*)(GetWeaponInfo_45b(wt, 1) + 0xc);
                CVector pos = {x, y, z};
                GenerateNewPickup(pos, (short)model, pType, ammo, 0, false, 0);
            }
        }
    }
    RemoveAllWeapons();
}

// 0x45de00
// sic: the original clears al on every exit (found or not), so this always returns false
bool Func_45de00(void* vehicle) {
    for (int i = 0; i < 16; i += 4) {
        if (gUnk458_RecActive[i] != 0 && gUnk458_RecVeh[i] == vehicle)
            return false;
        if (gUnk458_RecActive[i + 1] != 0 && gUnk458_RecVeh[i + 1] == vehicle)
            return false;
        if (gUnk458_RecActive[i + 2] != 0 && gUnk458_RecVeh[i + 2] == vehicle)
            return false;
        if (gUnk458_RecActive[i + 3] != 0 && gUnk458_RecVeh[i + 3] == vehicle)
            return false;
    }
    return false;
}

// 0x45e380
void Func_45e380(void* vehicle, float dist) {
    int idx = 0;
    for (; idx < 16; idx += 4) {
        if (gUnk458_RecActive[idx] != 0 && gUnk458_RecVeh[idx] == vehicle)
            break;
        if (gUnk458_RecActive[idx + 1] != 0 && gUnk458_RecVeh[idx + 1] == vehicle) {
            idx += 1;
            break;
        }
        if (gUnk458_RecActive[idx + 2] != 0 && gUnk458_RecVeh[idx + 2] == vehicle) {
            idx += 2;
            break;
        }
        if (gUnk458_RecActive[idx + 3] != 0 && gUnk458_RecVeh[idx + 3] == vehicle) {
            idx += 3;
            break;
        }
    }
    char* base = gUnk458_RecData[idx];
    unsigned int* offp = &gUnk458_RecOffset[idx];
    int* curFrame = (int*)(base + *offp);
    while (true) {
        if (dist > 0.0f) {
            if (*offp >= gUnk458_RecSize[idx] - 0x20)
                break;
            float* p0 = (float*)(base + *offp + 0x14);
            *offp += 0x20;
            curFrame = (int*)(base + *offp);
            float* p1 = (float*)(base + *offp + 0x14);
            float dx = p0[0] - p1[0], dy = p0[1] - p1[1], dz = p0[2] - p1[2];
            dist -= sqrtf(dx * dx + dy * dy + dz * dz);
            if (dist <= 0.0f)
                break;
        } else {
            if (*offp < 0x21)
                break;
            float* p0 = (float*)(base + *offp + 0x14);
            *offp -= 0x20;
            curFrame = (int*)(base + *offp);
            float* p1 = (float*)(base + *offp + 0x14);
            float dx = p0[0] - p1[0], dy = p0[1] - p1[1], dz = p0[2] - p1[2];
            dist += sqrtf(dx * dx + dy * dy + dz * dz);
            if (dist >= 0.0f)
                break;
        }
    }
    gUnk458_RecTime[idx] = (float)(unsigned int)*curFrame;
    if (gUnk458_RecPlayFlag[idx] != 0) {
        Unk458_RestoreFrame((char*)gUnk458_RecVeh[idx], base + *offp, false);
        ((CVehicle*)gUnk458_RecVeh[idx])->ProcessControlCollisionCheck(0); // vtable slot 23
    }
}

// 0x45e520
void Func_45e520(int* count) {
    if (*count > 1) {
        for (int i = 0; i < *count - 1; i++) {
            gUnk458_LineIndices[i * 2] = (short)i;
            gUnk458_LineIndices[i * 2 + 1] = (short)(i + 1);
        }
        if (Unk458_RwIm3DTransform(gUnk458_LineVerts, (unsigned)*count, 0, 0) != 0) {
            Unk458_RwIm3DRenderIndexedPrimitive(1, gUnk458_LineIndices, *count * 2 - 2);
            Unk458_RwIm3DEnd();
        }
    }
    *count = 0;
}

// 0x45ea40
void Func_45ea40(void* vehicle) {
    int idx = 0;
    for (; idx < 16; idx++) {
        if (gUnk458_RecActive[idx] != 0 && gUnk458_RecVeh[idx] == vehicle)
            break;
    }
    gUnk458_RecPlayFlag[idx] = 1;
    char* v = (char*)vehicle;
    v[0x3ba] = 0x22;
    Func_45e900_45f(idx, *PosOf_45b(vehicle));
    *(unsigned int*)(v + 0x40) &= ~4u;
    ((CVehicle*)vehicle)->ProcessControlCollisionCheck(0); // vtable slot 23
    v[0x36] = (v[0x36] & 7) | 0x18;
}

// 0x45eb10
void Func_45eb10(void* vehicle) {
    int idx = 0;
    for (; idx < 16; idx += 4) {
        if (gUnk458_RecActive[idx] != 0 && gUnk458_RecVeh[idx] == vehicle)
            break;
        if (gUnk458_RecActive[idx + 1] != 0 && gUnk458_RecVeh[idx + 1] == vehicle) {
            idx += 1;
            break;
        }
        if (gUnk458_RecActive[idx + 2] != 0 && gUnk458_RecVeh[idx + 2] == vehicle) {
            idx += 2;
            break;
        }
        if (gUnk458_RecActive[idx + 3] != 0 && gUnk458_RecVeh[idx + 3] == vehicle) {
            idx += 3;
            break;
        }
    }
    if (idx < 16) {
        char* v = (char*)gUnk458_RecVeh[idx];
        *(unsigned int*)(v + 0x40) &= ~4u;
        Unk458_RestoreFrame(v, gUnk458_RecData[idx] + gUnk458_RecSize[idx] - 0x20, false);
        ((CVehicle*)v)->ProcessControlCollisionCheck(0); // vtable slot 23
        gUnk458_RecVeh[idx] = 0;
        gUnk458_RecData[idx] = 0;
        gUnk458_RecSize[idx] = 0;
        gUnk458_RecActive[idx] = 0;
        ((char*)vehicle)[0x424] = (char)0xff;
        int recSlot = gUnk458_RecSlot[idx];
        char* entry = gUnk458_RecEntries + recSlot * 0x10;
        entry[0xc] -= 1;
        if (entry[0xc] == 0) {
            Unk458_FreeRecordingData(*(void**)(entry + 4));
            *(void**)(entry + 4) = 0;
            BranchBulkCall_408cd0(recSlot + 0x649b);
        }
    }
}

// 0x45f0a0
void Func_45f0a0(float x, float y, float z, float angle, short model) {
    CVehicle* veh = 0;
    if (Unk458_IsHeliModel(model)) {
        void* mem = Unk458_VehPoolNew(0xa18);
        if (mem)
            veh = ::new (mem) CHeli(model, 2);
    } else if (Unk458_IsBikeModel(model)) {
        void* mem = Unk458_VehPoolNew(0xa04);
        if (mem)
            veh = ::new (mem) CPlane(model, 2); // sic: the model test is IsBikeModel (0x4cfbd0), the ctor is the plane's (0x6fdb00)
    } else {
        void* mem = Unk458_VehPoolNew(0x988);
        if (mem)
            veh = ::new (mem) CAutomobile(model, 2, true);
    }
    char found = 0;
    float groundZ = Unk458_FindGroundZFor3DCoord(x, y, z + 1.0f, &found, 0);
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
    char* v = (char*)veh;
    v[0x428] |= 8;
    v[0x36] = (v[0x36] & 7) | 0x40;
    Unk458_SetupRemoteVehicle(veh);
    *(int*)(v + 0x3c8) = 0;
    *(short*)(v + 0x3ba) = 0;
    v[0x3b9] = 0;
    v[0x3d0] = 9;
    *(short*)(v + 0x3b7) = 0;
    if ((v[0x42d] & 2) == 0)
        v[0x428] |= 0x10;
    else
        v[0x428] &= ~0x10;
    WorldAdd_45b(veh);
    char* curVeh = FindPlayerVehicle_45b(-1, false);
    if (curVeh)
        curVeh[0x36] = (curVeh[0x36] & 7) | 0x48;
    unsigned int pIdx = gCurrentPlayer_45b;
    gUnk458_PlayerRemoteVeh[pIdx * 100] = veh;
    veh->RegisterReference((CEntity**)&gUnk458_PlayerRemoteVeh[pIdx * 100]);
    gCamera.Func_518f70(veh, 0x12, 1, 1);
    gCamera.Func_518960(1);
}

// 0x45f2b0
void Func_45f2b0(void* vehicle) {
    bool hadOther = false;
    if (gUnk458_PlayerRemoteVeh[gCurrentPlayer_45b * 100]) {
        char* oldVeh = (char*)gUnk458_PlayerRemoteVeh[gCurrentPlayer_45b * 100];
        oldVeh[0x36] = (oldVeh[0x36] & 7) | 0x18;
        if (gUnk458_PlayerRemoteVeh[gCurrentPlayer_45b * 100] != vehicle)
            hadOther = true;
    }
    char* v = (char*)vehicle;
    v[0x428] |= 8;
    *(float*)(v + 0x3c8) = 9.0f;
    v[0x36] = (v[0x36] & 7) | 0x40;
    unsigned char flags = v[0x428];
    *(short*)(v + 0x3ba) = 0;
    v[0x3b9] = 0;
    v[0x3d0] = 9;
    *(short*)(v + 0x3b7) = 0;
    if ((v[0x42d] & 2) == 0)
        flags |= 0x10;
    else
        flags &= ~0x10;
    v[0x428] = flags;
    if (FindPlayerVehicle_45b(-1, false)) {
        char* curVeh = FindPlayerVehicle_45b(-1, false);
        curVeh[0x36] = (curVeh[0x36] & 7) | 0x48;
    }
    if (gUnk458_PlayerRemoteVeh[gCurrentPlayer_45b * 100])
        ((CEntity*)gUnk458_PlayerRemoteVeh[gCurrentPlayer_45b * 100])->CleanUpOldReference((CEntity**)&gUnk458_PlayerRemoteVeh[gCurrentPlayer_45b * 100]);
    gUnk458_PlayerRemoteVeh[gCurrentPlayer_45b * 100] = vehicle;
    ((CEntity*)vehicle)->RegisterReference((CEntity**)&gUnk458_PlayerRemoteVeh[gCurrentPlayer_45b * 100]);
    gCamera.Func_518f70(vehicle, 0x12, hadOther ? 2 : 1, 1);
    gCamera.Func_518960(1);
}
