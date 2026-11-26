#include "Placeable.h"
#include <new>
#include <math.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "Unk_4437ab.h"

// Unit 0x458e20-0x45f3e0 (split from unit_44ac20.cpp; start: low objmap boundary, after the path-node
// accessors): pickups (0x459b80..0x45b650), car recordings (0x45e5b0).
class SUnk_9f02f2;

class SUnk_9f02f2 { // placeholder: struct array element, size 0x20
public:
    unsigned short field_0; // +0x0
    char pad_2[0x1e];
};
extern SUnk_9f02f2 g_9f02f2[]; // 0x9f02f2

struct CRec_9f02dc { int a; char pad[0x12]; short b; char c; char pad2[7]; }; // 0x20 bytes
extern short g_9f0090_458;            // 0x9f0090
extern CRec_9f02dc gRecs_9f02dc[620]; // 0x9f02dc
extern int   g_9f0040_458[20];        // 0x9f0040
extern short g_9f003c_458;            // 0x9f003c
extern char  g_914870_458;            // 0x914870
struct CPickup_459 {
    bool IsVisible();
    void GiveUsAPickUpObject(void** obj, int slot); // 0x45af10
    void Remove();                                  // 0x459b20
    CVector* GetPosn(CVector* out);                 // 0x458d50 position (shorts of 1/8)
    bool IsHidden();                                // 0x4590c0
    void Func_459000(CEntity* ped);                 // 0x459000
    void Func_459090();                             // 0x459090
    bool Update(char* ped, char* vehicle, int player); // 0x45baa0
    int   field_0;
    void* object;
    int   ammo;
    int   timer;
    short x, y, z;
    short money;
    short model;
    unsigned short ref;
    unsigned char type;
    unsigned char flags;
    short pad_1e;
};
extern CPickup_459 gPickups_9f02d8[620]; // 0x9f02d8
// 0x458e20
void Func_458e20() {
    g_9f0090_458 = 0;
    for (int i = 0; i < 620; i++) {
        gRecs_9f02dc[i].c = 0;
        gRecs_9f02dc[i].b = 1;
        gRecs_9f02dc[i].a = 0;
    }
    for (int i = 0; i < 20; i++)
        g_9f0040_458[i] = 0;
    g_9f003c_458 = 0;
    g_914870_458 = 10;
}

extern int gList_9f0040[20]; // 0x9f0040
extern unsigned short gModel_93fe48_458; // 0x93fe48
extern unsigned short gModel_93fe50_458; // 0x93fe50
extern unsigned short gModel_93fe44_458; // 0x93fe44
struct CModelInfoV_458 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual char GetModelType(); };
extern CModelInfoV_458* gModelInfos_458[20000]; // 0xb12818
// the weapon type of a pickup model: 0x30 for 0x93fe48 / 0x93fe44, 0x2f for 0x93fe50 / 0x172, a weapon
// model's +0x24, else 0
// 0x458ee0
int GetWeaponTypeForPickupModel_458ee0(int model) {
    if (model == gModel_93fe48_458)
        return 0x30;
    if (model == gModel_93fe50_458)
        return 0x2f;
    if (model == gModel_93fe44_458)
        return 0x30;
    if (model == 0x172)
        return 0x2f;
    if (model != -1) {
        CModelInfoV_458* mi = gModelInfos_458[model];
        if (mi->GetModelType() == 4)
            return *(int*)((char*)mi + 0x24);
    }
    return 0;
}

// clears the first entry equal to v
// 0x458f50
bool RemoveFromList_458f50(int v) {
    for (unsigned i = 0; i < 20; i++)
        if (gList_9f0040[i] == v) {
            gList_9f0040[i] = 0;
            return true;
        }
    return false;
}

extern char  g_bd6f3d_4590;     // 0xbd6f3d
extern short gModel_93fe5c_4590, gModel_93fe7c_4590; // 0x93fe5c, 0x93fe7c
extern char  g_bfc485_4590;     // 0xbfc485
char Func_469de0_4590();        // 0x469de0
char Func_43fa60_4590();        // 0x43fa60
char Func_54d7c0_4590();        // 0x54d7c0
char Func_54d720_4590();        // 0x54d720
int  Func_444000_4590();        // 0x444000
int  Func_458ee0_4590(int model);            // 0x458ee0
char Func_76dd30_4590(int a);   // 0x76dd30
char* FindPlayerPed_4590(int player); // 0x560ee0
char* GetWeaponInfo_4590(int type, int skill);     // 0x7771e0
struct CPed_4590 { void GiveWeapon(int type, int ammo); }; // 0x5fb2f0 (name ours)
extern unsigned short gDefaultAmmo_914878[];       // 0x914878
struct CFrontEndAudio_4590 { void Func_512f80(int ev, float a, float b); }; // 0x512f80
extern CFrontEndAudio_4590 gAudio_4590;            // 0x93c998
// (not for type 1) a weapon pickup of slot 3, 4 or 5 gives the ped its weapon with the stored ammo (or,
// the first time, the default ammo) and a sound; the ammo is used up
// 0x459000
void CPickup_459::Func_459000(CEntity* ped) {
    int w = GetWeaponTypeForPickupModel_458ee0(((CEntity*)object)->m_modelIndex);
    int slot = *(int*)(GetWeaponInfo_4590(w, 1) + 0x14);
    if (type == 1 || (slot != 3 && slot != 4 && slot != 5))
        return;
    if (ammo)
        ((CPed_4590*)ped)->GiveWeapon(w, ammo);
    else {
        if (flags & 2)
            goto done;
        ((CPed_4590*)ped)->GiveWeapon(w, gDefaultAmmo_914878[w]);
    }
    gAudio_4590.Func_512f80(6, 0.0f, 1.0f);
done:
    flags |= 2;
    ammo = 0;
}

void WorldRemove_4590(void* e); // 0x57c480
struct CEntityV_4590 { virtual void DeletingDtor(int flags); };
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
    if (g_bd6f3d_4590)
        return true;
    if (model == gModel_93fe5c_4590 && (Func_469de0_4590() || Func_43fa60_4590() || !Func_54d7c0_4590()))
        return true;
    if (type == 0x15 && FindPlayerPed_4590(1))
        return true;
    if (model == gModel_93fe7c_4590 && Func_54d720_4590()) {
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
    if (g_bfc485_4590 && type != 0x10 && model != 0x16e)
        return true;
    if (Func_444000_4590() && !Func_76dd30_4590(Func_458ee0_4590(model)))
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
extern CPickupText_459 gPickupTexts_9f0098[]; // 0x9f0098
extern unsigned short gNumPickupTexts_9f0090; // 0x9f0090
extern char gTextBuf_bfe9b0[];                // 0xbfe9b0
extern unsigned short gGxtBuf_ca7c48[];       // 0xca7c48
extern int gScreenWidth_ca3db0;               // 0xca3db0
void InsertNumbersInString_459(const char* s, int a, int b, int c, int d, int e, int f, unsigned short* out); // 0x6cb9c0
void AsciiToGxt_459(const char* s, unsigned short* out); // 0x735c40
void Font_736e80(int a);           // 0x736e80
void Font_736e90(int a, int b);    // 0x736e90
void FontSetScale_459(float w, float h); // 0x736c00
void Font_736ef0(int a);           // 0x736ef0
void Font_736d80(float a);         // 0x736d80
struct CRGBA_72f340 { unsigned char r, g, b, a; CRGBA_72f340(unsigned char r, unsigned char g, unsigned char b, unsigned char a); }; // 0x72f340
void FontSetColor_459(CRGBA_72f340 c); // 0x736ca0
void Font_736d30(int a);           // 0x736d30
void FontPrintString_459(float x, float y, const unsigned short* s); // 0x738180
// draws and clears the queued pickup texts ("$value" for money)
// 0x4593a0
void RenderPickupTexts_4593a0() {
    if (!gNumPickupTexts_9f0090)
        return;
    for (short i = 0; i < gNumPickupTexts_9f0090; i++) {
        CPickupText_459* t = &gPickupTexts_9f0098[i];
        const unsigned short* s;
        if (t->value) {
            sprintf(gTextBuf_bfe9b0, "$%d", t->value);
            AsciiToGxt_459(gTextBuf_bfe9b0, gGxtBuf_ca7c48);
            s = gGxtBuf_ca7c48;
        } else {
            if (!t->text)
                continue;
            if (t->flags & 2) {
                InsertNumbersInString_459(t->text, 0, 0, 0, 0, 0, 0, gGxtBuf_ca7c48);
                s = gGxtBuf_ca7c48;
            } else
                s = (const unsigned short*)t->text;
        }
        Font_736e80(1);
        Font_736e90(0, 0);
        float lim = (float)(gScreenWidth_ca3db0 / 640);
        float h = t->h / 30.0;
        if (lim < h)
            h = lim;
        float w = t->w / 30.0;
        if (lim < w)
            w = lim;
        FontSetScale_459(w, h);
        Font_736ef0(0);
        Font_736d80((float)gScreenWidth_ca3db0);
        FontSetColor_459(CRGBA_72f340(t->r, t->g, t->b, t->a));
        Font_736d30(3);
        FontPrintString_459(t->x, t->y, s);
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
int GetActualPickupIndex_4596a0(int handle) {
    int i;
    if (handle == -1 || (i = handle & 0xffff, (short)((unsigned)handle >> 16) != gPickupIds_9f02f2[i][0]))
        i = -1;
    return i;
}

void ClearBlipForEntity_459(int type, int handle); // 0x5a52d0
struct CEntityV_459 { virtual void DeletingDtor(int flags); };
void WorldRemove_459(void* e);                     // 0x57c480

// 0x459540
CPickup_459* FindPickupForObject_459540(void* object) {
    int index = 0;
    for (CRec_9f02dc* pickup = gRecs_9f02dc; (int)pickup < (int)(gRecs_9f02dc + 620); ++pickup, ++index)
        if (pickup->c && pickup->a == (int)object)
            return &gPickups_9f02d8[index];
    return gPickups_9f02d8;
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
// 0x459b20
void CPickup_459::Remove() {
    unsigned i = (unsigned)(this - gPickups_9f02d8);
    ClearBlipForEntity_459(7, ref << 16 | i);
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

extern CPlaceable gPickupCamera_459; // 0xbfc448
extern unsigned char gPickupActiveCamera_459; // 0xbfc4a1
extern char gPickupCameraModes_459[][0x238]; // 0xbfc5c8
extern unsigned char gPickupClockHour_459; // 0xbfd4c7
extern unsigned gPickupTime_459; // 0xc0fd74
extern unsigned char gPickupColours_459[][8]; // 0x9148d8
extern unsigned short gPickupHealthModel_459; // 0x93fe48
extern unsigned short gPickupModel_93fe4c_459; // 0x93fe4c
extern unsigned short gPickupModel_93fe50_459; // 0x93fe50
extern unsigned short gPickupModel_93fe54_459; // 0x93fe54
extern unsigned short gPickupModel_93fe58_459; // 0x93fe58
extern unsigned short gPickupModel_93fe5c_459; // 0x93fe5c
extern unsigned short gPickupModel_93fe60_459; // 0x93fe60
extern unsigned short gPickupModel_93fe68_459; // 0x93fe68
extern unsigned short gPickupModel_93fe6c_459; // 0x93fe6c
extern unsigned short gPickupModel_93fe70_459; // 0x93fe70
extern unsigned short gPickupModel_93fe74_459; // 0x93fe74
extern unsigned short gPickupModel_93fe78_459; // 0x93fe78
extern char* gPickupRenderModels_459[]; // 0xb12818
struct CPickupRenderText_459 { const char* Get(const char* key); }; // 0x6cda20
extern CPickupRenderText_459 gPickupRenderText_459; // 0x949960
bool PickupSpecialCoronaZone_459(); // 0x742760
bool CalcPickupScreenCoors_459(CVector* in, CVector* out, float* w, float* h, bool checkFar,
                               bool checkNear); // 0x7539f0
void RegisterPickupCorona_459(unsigned id, void* entity, unsigned char r, unsigned char g,
    unsigned char b, unsigned char a, CVector* pos, float size, float farClip, unsigned char texture,
    char flare, char reflection, char checkObstacles, char unk, float angle, char longDistance,
    float nearClip, char fadeState, float fadeSpeed, char onlyFromBelow, char reflectionDelay); // 0x7310c0

// 0x459c10
void Func_459c10_545(void* object) {
    CEntity* entity = (CEntity*)object;
    char* data = (char*)object;
    CPickup_459* pickup = FindPickupForObject_459540(object);
    unsigned& flags = *(unsigned*)(data + 0x140);
    int model = entity->m_modelIndex;
    if (model == gPickupModel_93fe60_459) {
        if (*(short*)gPickupCameraModes_459[gPickupActiveCamera_459] == 0x2e)
            flags &= ~0x2000000u;
        else {
            flags |= 0x2000000;
            if (gPickupClockHour_459 < 5 || PickupSpecialCoronaZone_459()) {
                float random = (float)((rand() & 0xffff) * 0.000030517578125);
                int red = 100 - (int)(random * -50.0);
                unsigned char colour = (unsigned char)(int)(red * (double)0.7f);
                float phase = (float)((gPickupTime_459 & 0x1fff) * 0.0007666015881113708);
                float size = (float)((sinf(phase) + (double)1.7f) * (double)3.7f);
                RegisterPickupCorona_459((unsigned)&object + 1, 0, (unsigned char)red, colour, colour,
                    255, entity->GetPosition(), size, 100.0f, 1, 0, 0, 0, 0, 0.0f, 0, 1.5f, 0, 15.0f, 0, 0);
            }
        }
    } else {
        if (pickup->IsHidden())
            flags |= 0x2000000;
        else
            flags &= ~0x2000000u;
    }
    if (flags & 0x2000000)
        return;

    short colourIndex = (short)(unsigned)object; // sic: several original model branches keep the input word
    if (model == gModel_93fe44_458 || model == gPickupModel_93fe50_459 || model == gPickupModel_93fe54_459 ||
        model == gPickupModel_93fe74_459 || model == gPickupModel_93fe78_459)
        colourIndex = 0x2f;
    else if (model == gPickupHealthModel_459)
        colourIndex = 0x30;
    else if (model == gPickupModel_93fe68_459)
        colourIndex = 0x35;
    else if (model != gPickupModel_93fe58_459 && model != gPickupModel_93fe4c_459 &&
             model != gPickupModel_93fe5c_459 && model != gPickupModel_93fe70_459 &&
             model != gPickupModel_93fe6c_459)
        colourIndex = (short)GetWeaponTypeForPickupModel_458ee0(model);

    if ((flags & 0xc) || data[0x13d] || *(short*)(data + 0x13e)) {
        const CVector& camera = *gPickupCamera_459.GetPosition();
        const CVector& position = *entity->GetPosition();
        float x = camera.x - position.x, y = camera.y - position.y;
        float distance = sqrtf(x * x + y * y);
        if (distance < 14.0 && gNumPickupTexts_9f0090 <= 15) {
            CVector label = position;
            label.z = (float)(label.z + (double)0.7f);
            CVector screen;
            float width, height;
            if (CalcPickupScreenCoors_459(&label, &screen, &width, &height, true, true)) {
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
                entry.flags = (entry.flags & ~1) | ((flags >> 3) & 1);
                entry.ammunition = (unsigned char)data[0x13d];
                entry.value = *(unsigned short*)(data + 0x13e) * 5;
                if (model == gPickupModel_93fe70_459 || model == gPickupModel_93fe74_459) {
                    unsigned property = FindPickupForObject_459540(object)->flags >> 4 & 7;
                    entry.text = gPickupRenderText_459.Get(GetPropertyKey_459970(property));
                } else
                    entry.text = 0;
                if (model == gPickupModel_93fe74_459)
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

struct CEntityDel_45b { virtual void* DeletingDtor(unsigned flags); };
void WorldRemove_45b(void* e); // 0x57c480
void WorldAdd_45b(void* e);    // 0x57c410
extern int gTimeInMs_45b;      // 0xc0fd74
extern int gGameState_bd6f38_45a;  // 0xbd6f38 (== 2: no objects)
struct CModelInfoV_45a { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual char GetModelType(); };
extern CModelInfoV_45a* gModelInfos_45a[20000]; // 0xb12818
void Func_7771e0_45a(int a, int b);            // 0x7771e0 (with the weapon model's +0x24)
CEntity* CreateObject_45a(int model, bool b);  // 0x5b9160
void MakeSureSlotInObjectPoolIsEmpty_45a(int slot); // 0x565280
void* ObjectNewAtHandle_45a(unsigned size, int handle); // 0x5b90c0
struct CObjectCtor_45a { CObjectCtor_45a(int model, bool b); };        // 0x5b8f40
extern unsigned short gModel_93ffdc_45a; // 0x93ffdc
extern short gModel_93fe54_45a, gModel_93fe78_45a; // 0x93fe54, 0x93fe78
// pickups of types 4 and 8 within r of pos are removed (blip, object; marked removed, type 0)
// 0x45aa40
void RemovePickupsInArea_45aa40(const CVector* pos, float r) {
    for (int i = 0; i < 620; i++) {
        CPickup_459* p = &gPickups_9f02d8[i];
        if (p->type != 4 && p->type != 8)
            continue;
        CVector d;
        d.x = (float)(p->x * 0.125) - pos->x;
        d.y = (float)(p->y * 0.125) - pos->y;
        d.z = (float)(p->z * 0.125) - pos->z;
        if (!((float)sqrt(d.x * d.x + d.y * d.y + d.z * d.z) < r))
            continue;
        ClearBlipForEntity_459(7, p->ref << 16 | i);
        if (p->object) {
            WorldRemove_459(p->object);
            if (p->object)
                ((CEntityV_459*)p->object)->DeletingDtor(1);
            p->object = 0;
        }
        p->flags |= 1;
        p->type = 0;
    }
}

// creates the pickup's object (in pool slot `slot` when not negative): placed at the pickup, turned by
// -pi/2, flagged as a pickup object (type 5) and registered in *obj
// 0x45af10
void CPickup_459::GiveUsAPickUpObject(void** obj_, int slot) {
    CEntity** obj = (CEntity**)obj_;
    *obj = 0;
    if (gGameState_bd6f38_45a == 2)
        return;
    if (gModelInfos_45a[model]->GetModelType() == 4)
        Func_7771e0_45a(*(int*)((char*)gModelInfos_45a[model] + 0x24), 1);
    CEntity* o;
    if (slot < 0)
        o = CreateObject_45a(model, false);
    else {
        MakeSureSlotInObjectPoolIsEmpty_45a(slot);
        o = *obj;
        if (o)
            goto have;
        void* mem = ObjectNewAtHandle_45a(0x17c, slot << 8);
        o = mem ? (CEntity*)new (mem) CObjectCtor_45a(model, false) : 0;
    }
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
    o->SetPosnV(&p);
    if ((*obj)->m_modelIndex == gModel_93ffdc_45a)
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
    b = (char*)*obj;
    *(unsigned*)(b + 0x40) &= ~2u;
    *(unsigned*)(b + 0x40) |= 0x800000;
    (*obj)->m_flags &= ~1u;
    *(unsigned*)((char*)*obj + 0x140) |= 1;
    *(unsigned*)((char*)*obj + 0x140) ^= (flags ^ *(unsigned*)((char*)*obj + 0x140)) & 2;
    (*obj)->m_flags |= 0x200000;
    unsigned h = IsHidden();
    *(unsigned*)((char*)*obj + 0x140) ^= (h << 25 ^ *(unsigned*)((char*)*obj + 0x140)) & 0x2000000;
    (*obj)->m_flags |= 0x80000000;
    (*obj)->Func_568e60((void**)obj);
    if (model == gModel_93fe54_45a)
        ((char*)*obj)[0x13d] = (char)ammo;
    else if (model == gModel_93fe78_45a)
        ((char*)*obj)[0x13d] = (char)ammo;
    else
        ((char*)*obj)[0x13d] = 0;
    if (type == 7) {
        *(unsigned*)((char*)*obj + 0x140) |= 8;
        *(unsigned*)((char*)*obj + 0x40) |= 0x20000000;
    } else if (type == 0x12) {
        *(unsigned*)((char*)*obj + 0x140) |= 4;
        *(short*)((char*)*obj + 0x13e) = (short)(ammo / 5);
    }
}

void ClearBlip_45b5(int type, int handle); // 0x5a52d0
void WorldRemove_45b5(void* e);            // 0x57c480
// every type 0x16 pickup removed: its blip cleared, its object taken out of the world and deleted
// 0x45b550
void Func_45b550() {
    for (int i = 0; i < 620; i++) {
        CPickup_459* p = &gPickups_9f02d8[i];
        if (p->type != 0x16)
            continue;
        ClearBlip_45b5(7, gPickups_9f02d8[i].ref << 16 | i);
        if (p->object) {
            WorldRemove_45b5(p->object);
            if (p->object) {
                typedef void(__thiscall * Del)(void*, int);
                (**(Del**)p->object)(p->object, 1);
            }
            p->object = 0;
        }
        p->flags |= 1;
        p->type = 0;
    }
}

// a new pickup in a free slot (types 0xb / 0xd and forced ones from the top); replaces the oldest
// type 8, then type 4 / 5 one when full. Returns the handle (reference << 16 | slot) or -1.
// 0x45b650
int GenerateNewPickup_45b650(float px, float py, float pz, short model, unsigned char type, int ammo,
                             short money, bool forced, const char* name) {
    int i;
    if (type == 0xd || type == 0xb || forced) {
        for (i = 619; i >= 0; i--)
            if (!gPickups_9f02d8[i].type)
                goto found;
    }
    for (i = 0; i < 620; i++)
        if (!gPickups_9f02d8[i].type)
            goto found;
    for (i = 0; i < 620; i++)
        if (gPickups_9f02d8[i].type == 8)
            goto replace;
    for (i = 0; i < 620; i++)
        if (gPickups_9f02d8[i].type == 4 || gPickups_9f02d8[i].type == 5)
            goto replace;
    return -1;
replace:
    if (gPickups_9f02d8[i].object) {
        WorldRemove_45b(gPickups_9f02d8[i].object);
        if (gPickups_9f02d8[i].object)
            ((CEntityDel_45b*)gPickups_9f02d8[i].object)->DeletingDtor(1);
        gPickups_9f02d8[i].object = 0;
    }
found:
    {
        CPickup_459* p = &gPickups_9f02d8[i];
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
        int prop = !name ? 0 : !_stricmp("PROP_3", name) ? 1 : _stricmp("PROP_4", name) ? 0 : 2;
        p->flags ^= ((prop << 4) ^ p->flags) & 0x70;
        p->x = (short)(px * 8.0);
        p->y = (short)(py * 8.0);
        p->z = (short)(pz * 8.0);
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
void RemovePickup_45ba60(int handle) {
    if (handle != -1 && (short)((unsigned)handle >> 16) == (short)gPickups_9f02d8[handle & 0xffff].ref
        && (handle & 0xffff) != -1)
        gPickups_9f02d8[handle & 0xffff].Remove();
}

extern char  gReplayMode_45d;         // 0xabaa48
extern unsigned gFrameCounter_45d;    // 0xc0fd40
extern int   g_9f505c_45d, g_9f5058_45d; // 0x9f505c, 0x9f5058
extern char* gPlayer0Ped_c100d0_45d;  // 0xc100d0 (player infos +0: ped)
extern int   gPlayer1Ped_c10260_45d;  // 0xc10260 (second player's ped)
extern unsigned char gCurrentPlayer_45d; // 0xc100bc
extern unsigned short gNumCollected_9f003c; // 0x9f003c
struct CPad_45d { char Func_5514a0(); char Func_5510a0(); }; // 0x5514a0, 0x5510a0
CPad_45d* GetPad_45d(int i);           // 0x550530
struct CTaskManager_45d { void* FindActiveTaskByType(int type); }; // 0x61d280 (on the intelligence)
char* FindPlayerPed_45d(int player);   // 0x560ee0
char* FindPlayerVehicle_45d(int player, bool remote); // 0x560da0
void  WorldAdd_45d(void* e);           // 0x57c410
void  WorldRemove_45d(void* e);        // 0x57c480
void  Func_459640_45d(int index);      // 0x459640
extern unsigned gTimeInMsU_45b;          // 0xc0fd74
extern float gTimeStep_45b;             // 0xc0fd50
extern char gStreamingLoaded_45b[][0x14]; // 0x95c8b0: load state per model id
extern unsigned short gPickupModel_93fe24, gPickupModel_93fe48, gPickupModel_93fe50, gPickupModel_93fe58,
    gPickupModel_93fe5c, gPickupModel_93fe60, gPickupModel_93fe6c, gPickupModel_93fe70, gPickupModel_93fe74,
    gPickupModel_93fe7c, gPickupModel_93fe80;
// 0x93fe24, 0x93fe48, 0x93fe50, 0x93fe58, 0x93fe5c, 0x93fe60, 0x93fe6c, 0x93fe70, 0x93fe74, 0x93fe7c, 0x93fe80
extern unsigned short gDefaultAmmo_914878[]; // 0x914878: per weapon type
extern char gPlayerInfos_45b[][0x190];       // 0xc100d0 (+0xb8 money, +0x14f max health, +0x150 max armour)
extern int  gPlayer0Money_c10188;            // 0xc10188
extern unsigned char gCurrentPlayer_45b;     // 0xc100bc
extern int  g_9f505c_45b, g_9f5058_45b;      // 0x9f505c, 0x9f5058
extern char g_9f0038_45b;                    // 0x9f0038
extern char* g_9f0034_45b;                   // 0x9f0034
extern CVector g_9f5064_45b;                 // 0x9f5064
extern unsigned g_9f0030_45b;                // 0x9f0030
extern char g_c3552a_45b;                    // 0xc3552a
extern CVector g_9e244c_45b;                 // 0x9e244c
extern float g_9e2300_45b;                   // 0x9e2300
extern char gPropertyText_ca7c48[];          // 0xca7c48
struct CVehicle_45b { char IsSphereTouchingVehicle(float x, float y, float z, float r); }; // 0x7125c0
struct CPed_45b {
    char Func_626110();                     // 0x626110
    char Func_5fbea0();                     // 0x5fbea0
    char* GetPad();                         // 0x6260e0
    char CanPickUpWeapon(int wt, int b);    // 0x6262a0
    void GiveWeapon(int wt, int ammo);      // 0x604eb0
    int GetWeaponSlot(int wt);              // 0x5fb2d0
    void Func_60bd00(int a, int b, float c, int d, int e, int f); // 0x60bd00
};
struct CPedIntelligence_45b { int Func_61d4b0(); }; // 0x61d4b0
struct CWeapon_45b { void Func_76dc60(int a); };     // 0x76dc60
struct CPad_45b { char Func_5510a0(); unsigned Func_54fcf0(); void Shake(int a, int b, int c); }; // 0x5510a0, 0x54fcf0, 0x550480
CPad_45b* GetPad_45b(int i);                // 0x550530
struct CText_45b { char* Get(const char* key); }; // 0x6cda20
extern CText_45b gText_45b;                 // 0x949960
struct CAudio_45b { void ReportFrontendAudioEvent(int ev, float a, float b); }; // 0x512f80
extern CAudio_45b gAudio_45b;               // 0x93c998
void SetHelpMessage_45b(const char* text, int a, int b, int c); // 0x594cb0
char Func_594c10_45b();                     // 0x594c10
void InsertNumberInString_45b(const char* text, int n1, int n2, int n3, int n4, int n5, int n6, char* out); // 0x6cb9c0
const char* GetPropertyKey_459970(int i);   // 0x459970
void Func_458f90_45b(char* s);              // 0x458f90
bool FindGroundZFor3DCoord_45b(float x, float y, float z, float* out, int a, int b); // 0x725b30
void AddExplosion_45b(int a, int b, int type, float x, float y, float z, int c, int d, float e, int f); // 0x769940
int  GetWeaponTypeForModel_458ee0(int model); // 0x458ee0
char* GetWeaponInfo_45b(int wt, int skill);  // 0x7771e0
char Func_458cd0_45b(int slot);              // 0x458cd0
char Func_4598e0_45b(int wt);                // 0x4598e0
char Func_45ac00_45b(int model, int player); // 0x45ac00
char Func_43fa60_45b();                      // 0x43fa60
char Func_469de0_45b();                      // 0x469de0
char Func_54d7c0_45b();                      // 0x54d7c0
char* FindPlayerPed_45b(int player);         // 0x560ee0
char* FindPlayerVehicle_45b(int player, bool remote); // 0x560da0
CVector* FindPlayerCoors_45b(CVector* out, int player); // 0x560ce0
void WorldAdd_45b(void* e);                  // 0x57c410
struct CPool_45b { char* objects; signed char* flags; int size; };
extern CPool_45b* gVehiclePool_45b;          // 0xc018ac (0xa18)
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
        CVector* pc = FindPlayerCoors_45b(&t, -1);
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
        double ddy = FindPlayerCoors_45b(&t, -1)->y - fy;
        double sy = (FindPlayerCoors_45b(&t, -1)->y - fy) * ddy;
        double ddx = FindPlayerCoors_45b(&t, -1)->x - fx;
        float d = (float)((FindPlayerCoors_45b(&t, -1)->x - fx) * ddx + sy);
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
            if (vehicle && !((CVehicle_45b*)vehicle)->IsSphereTouchingVehicle(op->x, op->y, op->z, 2.0f)) {
                type = 10;
                timer = gTimeInMsU_45b + 10000;
            }
            break;
        case 12:
            if (FindGroundZFor3DCoord_45b(obj->m_matrix->pos.x, obj->m_matrix->pos.y, obj->m_matrix->pos.z + 5.0f, &gz, 1, 0))
                obj->m_matrix->pos.z = (float)(gz + 0.6000000238418579);
            obj->UpdateRW();
            obj->UpdateRwFrame();
            // fall through
        case 10: {
            bool boom = gTimeInMsU_45b > (unsigned)timer;
            CPool_45b* vp = gVehiclePool_45b;
            for (int i = vp->size; i;) {
                i--;
                char* v = vp->objects + i * 0xa18;
                if (vp->flags[i] & 0x80 || !v)
                    continue;
                CVector* q = PosOf_45b(object);
                if (((CVehicle_45b*)v)->IsSphereTouchingVehicle(q->x, q->y, q->z, 1.5f))
                    boom = true;
            }
            if (boom) {
                CVector* q = PosOf_45b(object);
                AddExplosion_45b(0, 0, 8, q->x, q->y, q->z, 0, 1, -1.0f, 0);
                Remove();
            }
            break;
        }
        case 11: {
            if (FindGroundZFor3DCoord_45b(obj->m_matrix->pos.x, obj->m_matrix->pos.y, obj->m_matrix->pos.z + 5.0f, &gz, 1, 0))
                obj->m_matrix->pos.z = (float)(gz + 0.6000000238418579);
            obj->UpdateRW();
            obj->UpdateRwFrame();
            bool touching = false;
            CPool_45b* vp = gVehiclePool_45b;
            for (int i = vp->size; i;) {
                i--;
                char* v = vp->objects + i * 0xa18;
                if (vp->flags[i] & 0x80 || !v)
                    continue;
                CVector* q = PosOf_45b(object);
                if (((CVehicle_45b*)v)->IsSphereTouchingVehicle(q->x, q->y, q->z, 2.0f))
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
            sp[2] = sp[2] - (float)(gTimeStep_45b * 0.009999999776482582);
            CVector np = *PosOf_45b(object);
            np.x = np.x + gTimeStep_45b * sp[0];
            np.y = np.y + sp[1] * gTimeStep_45b;
            np.z = np.z + gTimeStep_45b * sp[2];
            obj->SetPosnV(&np);
            obj->UpdateRW();
            obj->UpdateRwFrame();
            if (FindGroundZFor3DCoord_45b(obj->m_matrix->pos.x, obj->m_matrix->pos.y, obj->m_matrix->pos.z + 5.0f, &gz, 1, 0)
                && obj->m_matrix->pos.z <= gz)
                type = 0xe;
            break;
        }
        case 14:
            if (FindGroundZFor3DCoord_45b(obj->m_matrix->pos.x, obj->m_matrix->pos.y, obj->m_matrix->pos.z + 5.0f, &gz, 1, 0))
                obj->m_matrix->pos.z = gz;
            obj->UpdateRW();
            obj->UpdateRwFrame();
            if (vehicle) {
                CVector* q = PosOf_45b(object);
                if (((CVehicle_45b*)vehicle)->IsSphereTouchingVehicle(q->x, q->y, q->z, 2.0f)) {
                    Remove();
                    collected = true;
                    gAudio_45b.ReportFrontendAudioEvent(0xc, 0.0f, 1.0f);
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
                touch = ((CVehicle_45b*)vehicle)->IsSphereTouchingVehicle(op->x, op->y, op->z, 2.0f) != 0;
            else
                pedTest = true;
        } else if (m == gPickupModel_93fe60)
            touch = false;
        else if ((m != gPickupModel_93fe6c && m != gPickupModel_93fe7c && m != gPickupModel_93fe80) || ((CPed_45b*)ped)->Func_626110())
            pedTest = !vehicle && ((CPed_45b*)ped)->Func_5fbea0();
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
        char* pad = ((CPed_45b*)ped)->GetPad();
        if (pad && *(short*)(((CPed_45b*)ped)->GetPad() + 0x10e) && ((CEntity*)object)->m_modelIndex == 0x172)
            goto done;
        if (!touch)
            goto done;
        int wt;
        if (type != 6 && type != 8 && type != 9 && type != 10 && type != 11 && type != 13 && type != 14 && type != 0x10
            && type != 0x11 && type != 0x12 && type != 0x13
            && (wt = GetWeaponTypeForModel_458ee0(((CEntity*)object)->m_modelIndex)) >= 0 && wt < 0x2f) {
            if (Func_43fa60_45b()) {
                flags &= 0xfb;
                goto done;
            }
            if (wt) {
                int slot = *(int*)(GetWeaponInfo_45b(wt, 1) + 0x14);
                char* w = ped + slot * 0x1c + 0x5a0; // the ped's weapon in that slot: type +0, ammo +0xc
                if (*(int*)w != wt) {
                    if (gStreamingLoaded_45b[((CEntity*)object)->m_modelIndex][0] != 1)
                        goto done;
                    if (!*(int*)w || (!*(int*)(w + 0xc) && !Func_458cd0_45b(slot))) {
                        if (gTimeInMsU_45b - *(unsigned*)(*(char**)(ped + 0x480) + 0x6c) < 0x5dc || !Func_4598e0_45b(wt)) {
                            g_9f5058_45b = 6;
                            goto done;
                        }
                    } else {
                        g_9f5058_45b = 6;
                        if (Func_458cd0_45b(slot) && (type == 4 || type == 3 || type == 2 || type == 0x16)) {
                            Func_459000((CEntity*)ped);
                            ((CWeapon_45b*)w)->Func_76dc60(0);
                        }
                        if (!Func_4598e0_45b(wt))
                            touch = false;
                        else if (!GetPad_45b(0)->Func_5510a0() && g_914870_458 && !(flags & 4)) {
                            const char* key = 0;
                            switch (*(unsigned short*)((char*)GetPad_45b(0) + 0x10a)) {
                            case 0:
                            case 1: key = "PU_CF1"; break;
                            case 2: key = "PU_CF3"; break;
                            case 3: key = "PU_CF4"; break;
                            }
                            if (key)
                                SetHelpMessage_45b(gText_45b.Get(key), 0, 0, 0);
                            if (g_914870_458)
                                g_914870_458--;
                            flags |= 4;
                        }
                        if (!g_9f505c_45b)
                            touch = false;
                        if (gTimeInMsU_45b - *(unsigned*)(*(char**)(ped + 0x480) + 0x6c) < 0x5dc)
                            goto done;
                    }
                }
            }
        }
        if (!touch)
            goto done;
        m = ((CEntity*)object)->m_modelIndex;
        if (m == gPickupModel_93fe48 && *(float*)(ped + 0x548) > (unsigned char)gPlayerInfos_45b[player][0x150] - 0.2)
            goto done;
        if (m == gPickupModel_93fe50 && *(float*)(ped + 0x540) > (unsigned char)gPlayerInfos_45b[player][0x14f] - 0.2)
            goto done;
        if (m == gPickupModel_93fe58) {
            char* p0 = FindPlayerPed_45b(0);
            char* wanted = *(char***)(p0 + 0x480) ? **(char***)(p0 + 0x480) : 0;
            if (!*(int*)(wanted + 0x2c))
                goto done;
        }
        if (((CEntity*)object)->m_modelIndex == gPickupModel_93fe5c && (Func_469de0_45b() || Func_43fa60_45b() || !Func_54d7c0_45b()))
            goto done;
        if (((CEntity*)object)->m_modelIndex == 0x172 && ((CPedIntelligence_45b*)*(char**)(ped + 0x47c))->Func_61d4b0())
            goto done;
        if (type == 0x10 && 10.0f > revenue)
            goto done;
        if (type == 0x15 && Func_469de0_45b())
            goto done;
        m = ((CEntity*)object)->m_modelIndex;
        if (m != gPickupModel_93fe70 && m != gPickupModel_93fe74 && type != 0x15 && m != gPickupModel_93fe24)
            GetPad_45b(0)->Shake(0x78, 100, 0);
        wt = GetWeaponTypeForModel_458ee0(((CEntity*)object)->m_modelIndex);
        const char* key;
        int a1, a2, a3;
        switch (type) {
        case 2:
        case 0xf:
            if (!Func_45ac00_45b(((CEntity*)object)->m_modelIndex, player)) {
                if (!((CPed_45b*)ped)->CanPickUpWeapon(wt, 0))
                    goto done;
                if (wt) {
                    int am = ammo ? ammo : ((flags & 2) ? 0 : gDefaultAmmo_914878[wt]);
                    ((CPed_45b*)ped)->GiveWeapon(wt, am);
                    char* pd = *(char**)(ped + 0x480);
                    if (pd[0x20] == ((CPed_45b*)ped)->GetWeaponSlot(0))
                        (*(char**)(ped + 0x480))[0x20] = (char)((CPed_45b*)ped)->GetWeaponSlot(wt);
                    gAudio_45b.ReportFrontendAudioEvent(6, 0.0f, 1.0f);
                } else if (((CEntity*)object)->m_modelIndex == gPickupModel_93fe60 && vehicle) {
                    gAudio_45b.ReportFrontendAudioEvent(0xb, 0.0f, 1.0f);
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
                if (!((CPed_45b*)ped)->CanPickUpWeapon(wt, 0)) {
                    Func_459000((CEntity*)ped);
                    goto done;
                }
                if (wt) {
                    int am = ammo;
                    if (!am && !(flags & 2))
                        am = gDefaultAmmo_914878[wt];
                    ((CPed_45b*)ped)->GiveWeapon(wt, am);
                    char* pd = *(char**)(ped + 0x480);
                    if (pd[0x20] == ((CPed_45b*)ped)->GetWeaponSlot(0))
                        (*(char**)(ped + 0x480))[0x20] = (char)((CPed_45b*)ped)->GetWeaponSlot(wt);
                }
                if (((CEntity*)object)->m_modelIndex != gPickupModel_93fe6c) {
                    SetHelpMessage_45b(0, 1, 0, 0);
                    gAudio_45b.ReportFrontendAudioEvent(6, 0.0f, 1.0f);
                }
            }
            collected = true;
            Remove();
            break;
        case 8:
        case 0x13:
            gPlayer0Money_c10188 += ammo;
            collected = true;
            Remove();
            gAudio_45b.ReportFrontendAudioEvent(7, 0.0f, 1.0f);
            ((CPed_45b*)ped)->Func_60bd00(0xac, 0, 1.0f, 0, 0, 0);
            break;
        case 0x10: {
            int& money = *(int*)(gPlayerInfos_45b[player] + 0xb8);
            money = (int)((float)money + revenue);
            revenue = 0.0f;
            gAudio_45b.ReportFrontendAudioEvent(7, 0.0f, 1.0f);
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
            if (!Func_594c10_45b())
                SetHelpMessage_45b(gPropertyText_ca7c48, 0, 0, 0);
            if (!g_9f505c_45b)
                break;
            a1 = 1, a2 = 0, a3 = 0;
            if (Func_469de0_45b())
                key = "PROP_2";
            else {
                int& money = *(int*)(gPlayerInfos_45b[gCurrentPlayer_45b] + 0xb8);
                if (money >= ammo) {
                    money -= ammo;
                    SetHelpMessage_45b(0, 1, 0, 0);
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
                g_c3552a_45b = 1;
                gAudio_45b.ReportFrontendAudioEvent(7, 0.0f, 1.0f);
                collected = true;
                Remove();
                SetHelpMessage_45b(0, 1, 0, 0);
                CVector t;
                g_9e244c_45b = *FindPlayerCoors_45b(&t, -1);
                g_9e2300_45b = ((CPlaceable*)FindPlayerPed_45b(-1))->GetHeading();
                break;
            }
            if (flags & 4)
                break;
            flags |= 4;
            key = "PU_2PLN";
            a1 = 1, a2 = 0, a3 = 1;
        message:
            SetHelpMessage_45b(gText_45b.Get(key), a1, a2, a3);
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
void UpdatePickups_45d540() {
    if (gReplayMode_45d == 1)
        return;
    unsigned s = (int)((gFrameCounter_45d & 0x1f) * 0x26c) >> 5;
    unsigned e = (int)((gFrameCounter_45d & 0x1f) * 0x26c + 0x26c) >> 5;
    for (unsigned i = s; i < e; i++) {
        CPickup_459* p = &gPickups_9f02d8[i];
        if (!p->type)
            continue;
        if (!p->IsVisible()) {
            p->flags &= 0xf7;
            if (p->object) {
                WorldRemove_45d(p->object);
                if (p->object)
                    ((CEntityV_459*)p->object)->DeletingDtor(1);
                p->object = 0;
            }
        } else {
            p->flags |= 8;
            if (!(p->flags & 1) && !p->object) {
                p->GiveUsAPickUpObject(&p->object, -1);
                if (p->object)
                    WorldAdd_45d(p->object);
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
    CTaskManager_45d* tm = (CTaskManager_45d*)*(char**)(gPlayer0Ped_c100d0_45d + 0x47c);
    bool one = !tm->FindActiveTaskByType(0x2bd) && !((CTaskManager_45d*)*(char**)(gPlayer0Ped_c100d0_45d + 0x47c))->FindActiveTaskByType(0x640);
    bool two = false;
    if (gPlayer1Ped_c10260_45d) // sic: the tasks are checked on player 1's ped again
        two = !((CTaskManager_45d*)*(char**)(gPlayer0Ped_c100d0_45d + 0x47c))->FindActiveTaskByType(0x2bd)
            && !((CTaskManager_45d*)*(char**)(gPlayer0Ped_c100d0_45d + 0x47c))->FindActiveTaskByType(0x640);
    int k = gFrameCounter_45d % 6 * 0x26c;
    int a = k / 6, b = (k + 0x26c) / 6;
    for (int i = a; i < b; i++) {
        CPickup_459* p = &gPickups_9f02d8[i];
        if (!p->type || !(p->flags & 8))
            continue;
        if (one) {
            int pl = gCurrentPlayer_45d;
            char* v = FindPlayerVehicle_45d(-1, false);
            if (p->Update(FindPlayerPed_45d(-1), v, pl)) {
                gList_9f0040[gNumCollected_9f003c++] = p->ref << 16 | i;
                if (gNumCollected_9f003c >= 20)
                    gNumCollected_9f003c = 0;
                continue;
            }
        }
        if (two && p->type && (p->flags & 8)) {
            char* v = FindPlayerVehicle_45d(1, false);
            if (p->Update(FindPlayerPed_45d(1), v, 1))
                Func_459640_45d(i);
        }
    }
}

// 0x45db60
float CUnk_4437ab_2::Func_45db60() { return field_8 / 16383.5; }

extern int g_9f50d0_45d[4]; // 0x9f50d0
extern int g_9f50f0_45d[4]; // 0x9f50f0
extern int g_9f5200_45d[32]; // 0x9f5200
struct CRec_9f5284 { int a; int pad; char b; char pad2[7]; };
extern CRec_9f5284 gRecs_9f5284[475]; // 0x9f5284
// the rotation rows (not the translation) scaled by s
// 0x45db80
void CMatrix::ScaleRotation_45db80(float s) {
    float* r = &right.x;
    for (int i = 3; i != 0; i--) {
        r[0] = r[0] * s;
        r[1] = s * r[1];
        r[2] = s * r[2];
        r += 4;
    }
}

// 0x45dbd0
void Func_45dbd0() {
    for (int i = 0; i < 4; i++)
        g_9f50d0_45d[i] = 0;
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
extern int gRecIndex_45dd[16];     // 0x9f5070
void RwFree_45dd(void* p);         // 0x778680
void RemoveModel_45dd(int id);     // 0x408cd0
// the playback slot ends: its vehicle (+0x424 = -1, +0x40 bit 2 cleared) released; the recording's
// user count drops, at 0 its data is freed and its streaming entry (index + 0x649b) removed
// 0x45dd00
void StopPlayback_45dd00(int slot) {
    if (gRecVehicle_45dd[slot]) {
        gRecVehicle_45dd[slot][0x424] = (char)0xff;
        *(unsigned*)(gRecVehicle_45dd[slot] + 0x40) &= ~4u;
    }
    int rec = gRecIndex_45dd[slot];
    char left = --gRecs_9f5284[rec].b;
    gRecVehicle_45dd[slot] = 0;
    gRecBuffer_45dd[slot] = 0;
    gRecSize_45dd[slot] = 0;
    gRecActive_45dd[slot] = 0;
    if (!left) {
        RwFree_45dd((void*)gRecs_9f5284[rec].a);
        gRecs_9f5284[rec].a = 0;
        RemoveModel_45dd(rec + 0x649b);
    }
}

// a car recording playback slot drives this vehicle
// 0x45dd80
bool IsPlaybackGoingOnForCar_45dd80(char* veh) {
    for (int i = 0; i < 16; i++)
        if (gRecActive_45dd[i] && gRecVehicle_45dd[i] == veh)
            return true;
    return false;
}

// 0x45e5a0
void Func_45e5a0() {}

struct CCarRecStream_45e7 { void* data; int pad_4; unsigned char locked; char pad_9[7]; };
extern CCarRecStream_45e7 gCarRecStreams_45e7[475]; // 0x9f5284
void Free_45e7(void* p);        // 0x778680
void RemoveModel_45e7(int id);  // 0x408cd0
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
extern int g_9f50d0[4];  // 0x9f50d0
extern int g_9f50f0[4];  // 0x9f50f0
extern int g_9f5200[32]; // 0x9f5200

struct CCarRec_9f5280 { int number; int data; int pad[2]; };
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

void RequestModel_45e(int id, int flags); // 0x408b00
// index of car recording number n (0 when not registered)
static int FindCarRecording_45e(int n) {
    for (int i = 0; i < gNumCarRecs_9f7030; i++)
        if (gCarRecs_9f5280[i].number == n)
            return i;
    return 0;
}

// requests car recording n (streaming id 0x649b + index)
// 0x45e650
void RequestCarRecording_45e650(int n) { RequestModel_45e(FindCarRecording_45e(n) + 0x649b, 0xc); }

// 0x45e690
bool HasCarRecordingBeenLoaded_45e690(int n) { return gCarRecs_9f5280[FindCarRecording_45e(n)].data != 0; }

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
void Func_45e900(CVector pos, int slot) {
    float best = 999999.875f;
    char* f = gRecBuffer_45dd[slot];
    for (int off = 0; off < gRecSize_45dd[slot]; off += 0x20) {
        CVector p = *(CVector*)(f + off + 0x14);
        float dx = pos.x - p.x, dy = pos.y - p.y, dz = pos.z - p.z;
        float d = (float)sqrt(dx * dx + dy * dy + dz * dz);
        if (d < best) {
            best = d;
            gRecOffset_45e9[slot] = off;
        }
    }
}

// the playback slot driving v, if any, ends
// 0x45e9c0
void StopPlaybackOfVehicle_45e9c0(char* v) {
    for (int i = 0; i < 16; i++)
        if (gRecActive_45dd[i] && gRecVehicle_45dd[i] == v) {
            StopPlayback_45dd00(i);
            return;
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
extern unsigned gPrevTimeInMs_45e, gTimeInMs_45e; // 0xc0fd60 (the previous frame's), 0xc0fd74
void StopPlayback_45dd00(int slot);               // 0x45dd00
void StopPlaybackOfVehicle_45e9c0(char* v);       // 0x45e9c0
void RestoreFrame_45e0c0(char* v, char* frame, bool stop); // 0x45e0c0
void InterpolateFrame_45e1b0(char* v, char* frame, float t); // 0x45e1b0
struct CVehicleRec_45e {
    void Func_706f90();       // 0x706f90 (trains)
    void Func_553530();       // 0x553530
    void UpdateRW();          // 0x449e50
    void UpdateRwFrame();     // 0x542460
};
void Func_706960_45e(CVector pos, float r, char* v, int a); // 0x706960
// 0x45ec20
void UpdateCarRecordings_45ec20() {
    if (gReplayMode_45d == 1)
        return;
    for (int i = 0; i < 16; i++) {
        if (!gRecActive_9f50f0[i])
            continue;
        char* v = gRecVehicle_9f5240[i];
        if (!v || (*(unsigned*)(v + 0x40) & 0x20000000)) {
            StopPlayback_45dd00(i);
            continue;
        }
        if (gRecPaused_9f50c0[i])
            continue;
        if (!gRecTimeFrozen_9f50d0[i]) {
            float dt = (float)(gTimeInMs_45e - gPrevTimeInMs_45e);
            if (500.0 < dt * gRecSpeed_9f5100[i] * 0.25)
                printf("That's a really big step\n");
            dt = (float)(gTimeInMs_45e - gPrevTimeInMs_45e);
            gRecTime_9f5140[i] = dt * gRecSpeed_9f5100[i] * 0.25 + gRecTime_9f5140[i];
        }
        char* base = gRecBuffer_9f5200[i];
        char* f = base + gRecOffset_9f51c0[i];
        char* next = f + 0x20;
        if ((float)*(unsigned*)next < gRecTime_9f5140[i])
            do {
                if (base + gRecSize_9f5180[i] <= next)
                    break;
                gRecOffset_9f51c0[i] += 0x20;
                next += 0x20;
                f += 0x20;
            } while ((float)*(unsigned*)next < gRecTime_9f5140[i]);
        if (gRecTime_9f5140[i] < (float)*(unsigned*)f)
            do {
                if (f <= base)
                    break;
                gRecOffset_9f51c0[i] -= 0x20;
                f -= 0x20;
                next -= 0x20;
            } while (gRecTime_9f5140[i] < (float)*(unsigned*)f);
        if (next < base + gRecSize_9f5180[i]) {
            RestoreFrame_45e0c0(v, f, 0);
            unsigned t0 = *(unsigned*)f;
            float t = (float)((gRecTime_9f5140[i] - (float)t0) / (float)(*(unsigned*)next - t0));
            InterpolateFrame_45e1b0(gRecVehicle_9f5240[i], next, t);
            v = gRecVehicle_9f5240[i];
            if (*(int*)(v + 0x594) == 6)
                ((CVehicleRec_45e*)v)->Func_706f90();
            ((void (__thiscall*)(char*, int))(*(void***)gRecVehicle_9f5240[i])[0x5c / 4])(gRecVehicle_9f5240[i], 0);
            ((CVehicleRec_45e*)gRecVehicle_9f5240[i])->Func_553530();
            ((CVehicleRec_45e*)gRecVehicle_9f5240[i])->UpdateRW();
            ((CVehicleRec_45e*)gRecVehicle_9f5240[i])->UpdateRwFrame();
            v = gRecVehicle_9f5240[i];
            CVector* p = *(char**)(v + 0x14) ? (CVector*)(*(char**)(v + 0x14) + 0x30) : (CVector*)(v + 4);
            Func_706960_45e(*p, 5.0f, v, 1);
        } else if (!gRecLooped_9f50e0[i])
            StopPlaybackOfVehicle_45e9c0(gRecVehicle_9f5240[i]);
        else {
            gRecOffset_9f51c0[i] = 0;
            gRecTime_9f5140[i] = 0.0f;
        }
    }
}

extern int gRecIndex_9f5070[16]; // 0x9f5070: car recording index per slot
struct CEntityRef_45f { void RegisterReference(char** ref); }; // 0x568e60
void Func_45e900_45f(CVector pos, int slot); // 0x45e900
// starts playing car recording `path` on veh in the first free slot; useCarAI (stored at 0x9f50c0) keeps
// the vehicle's AI driving (mission 0x22) instead of the physics flags
// 0x45ef80
void StartPlaybackRecordedCar_45ef80(char* veh, int path, int useCarAI, int looped) {
    int idx = 0;
    for (int i = 0; i < gNumCarRecs_9f7030; i++)
        if (gCarRecs_9f5280[i].number == path) {
            idx = i;
            break;
        }
    int s = 0;
    while (gRecActive_9f50f0[s] && ++s < 16) {
    }
    gRecVehicle_9f5240[s] = veh;
    ((CEntityRef_45f*)veh)->RegisterReference(&gRecVehicle_9f5240[s]);
    gRecTime_9f5140[s] = 0.0f;
    gRecLooped_9f50e0[s] = (char)looped;
    gRecIndex_9f5070[s] = idx;
    gRecSpeed_9f5100[s] = 1.0f;
    CCarRec_9f5280* r = &gCarRecs_9f5280[idx];
    ((char*)r)[0xc]++; // users
    gRecPaused_9f50c0[s] = (char)useCarAI;
    gRecOffset_9f51c0[s] = 0;
    gRecBuffer_9f5200[s] = (char*)r->data;
    gRecSize_9f5180[s] = r->pad[0];
    gRecActive_9f50f0[s] = 1;
    gRecTimeFrozen_9f50d0[s] = 0;
    if ((char)useCarAI) {
        veh[0x3ba] = 0x22;
        char* m = *(char**)(veh + 0x14);
        CVector* p = m ? (CVector*)(m + 0x30) : (CVector*)(veh + 4);
        Func_45e900_45f(*p, s);
    } else {
        *(unsigned*)(veh + 0x40) |= 4;
        *(unsigned*)(veh + 0x40) &= ~8u;
    }
    veh[0x424] = (char)s;
}

// 0x8994b0 target: ??__Eg_9ef5f8@@YAXXZ
float g_9ef5f8 = g_914864 * 10.0; // 0x9ef5f8
extern float g_914a94; // 0x914a94
// 0x899500 target: ??__Eg_9f5060@@YAXXZ
float g_9f5060 = g_914a94 * 10.0; // 0x9f5060
extern float g_914aa8; // 0x914aa8
// 0x899520 target: ??__Eg_9f7034@@YAXXZ
float g_9f7034 = g_914aa8 * 10.0; // 0x9f7034

#include "StaticObjects.h"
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
typedef char CarRecordingFrame_size_check[sizeof(CarRecordingFrame_45e) == 0x20 ? 1 : -1];

void* AllocateCarRecording_45ef(unsigned size, int hint); // 0x778660
unsigned ReadCarRecording_45ef(void* stream, void* buffer, unsigned size); // 0x8211e0
int CloseCarRecordingStream_45ef(void* stream, void* data); // 0x821630
CVector* CrossRecordingBasis_45e(CVector* out, const CVector* a, const CVector* b); // 0x5b3220

// 0x45e720
void SmoothCarRecordingTimes_45e720(int index) {
    CCarRec_9f5280& rec = gCarRecs_9f5280[index];
    CarRecordingFrame_45e* frames = (CarRecordingFrame_45e*)rec.data;
    unsigned count = (unsigned)rec.pad[0] / sizeof(*frames);
    for (unsigned i = 1; i + 1 < count; ++i)
        frames[i].time = (unsigned)((frames[i - 1].time + frames[i + 1].time) * 0.5);
}

// 0x45ef00
void LoadCarRecording_45ef00(void* stream, int index, int size) {
    CCarRec_9f5280& rec = gCarRecs_9f5280[index];
    void* buffer = AllocateCarRecording_45ef(size, 0);
    rec.data = (int)buffer;
    rec.pad[0] = ReadCarRecording_45ef(stream, buffer, 9999999);
    CloseCarRecordingStream_45ef(stream, 0);
    CarRecordingFrame_45e* frames = (CarRecordingFrame_45e*)buffer;
    for (int offset = 0; offset < rec.pad[0]; offset += sizeof(*frames)) {
        if (!frames[offset / sizeof(*frames)].time && offset != 0)
            rec.pad[0] = offset;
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
    matrix->at = *CrossRecordingBasis_45e(&cross, &matrix->right, &matrix->up);
    matrix->pos = frame->pos;
}

// 0x45e0c0
void RestoreFrame_45e0c0(char* v, char* bytes, bool stop) {
    const CarRecordingFrame_45e* frame = (const CarRecordingFrame_45e*)bytes;
    DecodeRecordingMatrix_45e000(*(CMatrix**)(v + 0x14), frame);
    float* velocity = (float*)(v + 0x44);
    for (int i = 0; i < 3; ++i)
        velocity[i] = (float)(frame->velocity[i] / 16383.0);
    *(CVector*)(v + 0x50) = CVector();
    *(float*)(v + 0x494) = (float)(frame->steer / 20.0);
    *(float*)(v + 0x49c) = (float)(frame->accelerator / 100.0);
    *(float*)(v + 0x4a0) = (float)(frame->brake / 100.0);
    if (frame->handbrake)
        v[0x428] |= 0x20;
    else
        v[0x428] &= ~0x20;
    if (stop) {
        v[0x428] &= ~0x20;
        *(float*)(v + 0x49c) = *(float*)(v + 0x4a0) = 0.0f;
        velocity[0] = velocity[1] = velocity[2] = 0.0f;
    }
    if (*(int*)(v + 0x590) == 9)
        v[0x614] &= ~0x18;
}

// 0x45e1b0
void InterpolateFrame_45e1b0(char* v, char* bytes, float t) {
    const CarRecordingFrame_45e* frame = (const CarRecordingFrame_45e*)bytes;
    CMatrix* current = *(CMatrix**)(v + 0x14);
    CMatrix next;
    DecodeRecordingMatrix_45e000(&next, frame);
    float complement = (float)(1.0 - t);
    CVector* axes[] = {&current->right, &current->up, &current->at, &current->pos};
    const CVector* target[] = {&next.right, &next.up, &next.at, &next.pos};
    for (int i = 0; i < 4; ++i) {
        CVector from = *axes[i];
        CVector to = *target[i];
        axes[i]->x = to.x * t + from.x * complement;
        axes[i]->y = to.y * t + from.y * complement;
        axes[i]->z = to.z * t + from.z * complement;
    }
    current->Func_5b1e00();
    float* velocity = (float*)(v + 0x44);
    for (int i = 0; i < 3; ++i)
        velocity[i] = (float)(frame->velocity[i] / 16383.0 * t + velocity[i] * complement);
}
