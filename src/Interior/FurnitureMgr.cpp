// Boundary: FurnitureManager_c, FurnitureSubGroup_c and FurnitureGroup_c functions, one address run (0x5dd340-0x5de7d0), with InteriorManager_c::Init (0x5de7d0) as its last function; header include/FurnitureMgr.h.
#include "Common.h"
#include "RwD3D9Raster.h"
#include "AnimAssocDefinition.h"

#include "Maths.h"
#include "IKBone.h"
#include "AnimAssocDefinition.h"
#include "AudioEngine.h"
#include "Pickups.h"
#include "Sprite2d.h"
#include "Weapon.h"
#include "WeaponEffectRecord.h"
#include "CWeaponModelInfo.h"
#include "RGBA.h"
#include "ModelIndices.h"
#include "DataGlobals.h"
#include "RealTimeShadowManager.h"
#include "Entity.h"
#include "RealTimeShadowManager.h"
#include "AudioZones.h"
#include "IkMgr.h"
#include "HandlingMgr.h"
#include "InteriorMgr.h"
#include "FurnitureMgr.h"
#include "DecisionMakers.h"
#include "BreakManager.h"
#include "Text.h"
#include "RpLight.h"
#include "PathFind.h"
#include "SurfaceInfos.h"
#include "Pad.h"
#include "Vector.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "Pool.h"
#include <new>
#include <stdlib.h>
#include "AnimGroupSlotWrapper.h"
#include "Camera.h"
#include "BaseModelInfo.h"
#include "VehicleModelInfo.h"
#include "List_4b0300.h"
#include "WaterCreatureManager.h"
#include "ProcObjMan.h"
#include "ColModel.h"
#include "ColData.h"
#include "ColLine.h"
#include "ColSphere.h"
#include "PlayerInfo.h"
#include "RwCamera.h"
#include "Zone.h"
#include "FxManager.h"
#include "MeleeCombo.h"
#include "ZoneInfo.h"
#include "PopCycleGroups.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "VehicleAnimGroup.h"
#include "AnimManager.h"
#include "LinkList.h"
#include "rw_api.h"
#include "MenuMgr.h"
unsigned short g_currFurnitureId; // 0xc384f0
unsigned short g_currSubGroupId; // 0xc384f4

// Unit 0x5d7270-0x5df790 (split from Collision/BoxOwner.cpp; start: low, by behaviour): anim group data, game
// start-up and data loading (version check, scene lights, fonts, HUD textures, weapon data, ped / car groups);
// likely several objects.
class CAnimGroupSlotWrapper;
void Func_5e31d0(int);          // 0x5e31d0
void Func_5e3190(int);          // 0x5e3190

FILE* FileOpen(const char* name, const char* mode); // 0x5488a0
int FileRead(FILE* f, void* buf, int size);         // 0x5488f0
bool FileSeek(FILE* f, int offset, int origin);    // 0x548930
int FileClose(FILE* f);                             // 0x548970
void LoadingScreen(const char* title, const char* text, const char*);    // 0x54e240: error message
extern char gVersionString[0x40]; // 0xbffee0


int InitialiseCarFXRenderer();  // 0x5f1840
bool InitialiseGrassRenderer(); // 0x5f9690
int InitialiseBuildingRenderer();  // 0x5f3990
void InitialiseTimer(); // 0x57a5b0

// RenderWare 3.6 (library code); shapes like RpLightCreate / RpLightSetColor / RpLightSetRadius /
// RwFrameCreate / object set frame / RwFrameRotate / RpWorldAddLight (from memory, unverified).

// Texture dictionaries and sprites ("fonts", "ps2btns" from the strings); font settings via the
// setters at 0x736c00..0x736ef0 (placeholders: their meaning isn't established).
int AddTxdSlot(const char* name);             // 0x7662c0: add a texture dictionary slot
void PushCurrentTxd();                        // 0x765cd0: push current dictionary
void SetCurrentTxd(int slot);                 // 0x766020: make it current
void PopCurrentTxd();                         // 0x765ce0: pop
bool LoadFontValues();                    // 0x735e20
void FontSetScale(float a, float b);      // 0x736c00
void Func_736c70(float a, float b);       // 0x736c70
void FontSetSlant(float a);                // 0x736c90
void FontSetColor(CRGBA c);        // 0x736ca0
void FontSetOrientation(unsigned char a); // 0x736ef0
void FontSetJustify(unsigned char a); // 0x736ee0
void FontSetWrapx(float a);                // 0x736d70
void FontSetCentreSize(float a);                // 0x736d80
void FontSetBackground(unsigned char a, unsigned char b); // 0x736e90
void FontSetBackgroundColor(CRGBA c);         // 0x736eb0
void FontSetProportional(unsigned char a); // 0x736e80
void FontSetFontStyle(unsigned char a); // 0x736d30
void FontSetRightJustifyWrap(float a);                // 0x736d90
void FontSetAlphaFade(float a);                // 0x736da0
void FontSetDropShadowPosition(unsigned char a); // 0x736e40
extern bool gFontsLoaded;                 // 0xcd1c56
int AddTxdSlot(const char* name);         // 0x7662c0
bool LoadTxd(int slot, const char* path); // 0x7666f0
void AddTxdRef(int slot);                 // 0x766060
void PushCurrentTxd();                    // 0x765cd0
void SetCurrentTxd(int slot);             // 0x766020
void PopCurrentTxd();                     // 0x765ce0
void ReInitialiseHud();                       // 0x5948e0
extern CSprite2d gFistSprite[6];  // 0xc3630c
extern tSpriteNameMask gHudSpriteNames[6]; // 0x943f4c

char* LoadLine(FILE* f);                                 // 0x547000
CBaseModelInfo* GetModelInfoByName(const char* name, int* id); // 0x4cf9a0

// 0x5dd340
int FurnitureManager_c::GetGroupId(const char* name) {
    if (strcmp(name, "IT_SHOP") == 0) return 0;
    if (strcmp(name, "IT_OFFICE") == 0) return 1;
    if (strcmp(name, "IT_LOUNGE") == 0) return 2;
    if (strcmp(name, "IT_BEDROOM") == 0) return 3;
    if (strcmp(name, "IT_KITCHEN") == 0) return 4;
    return strcmp(name, "IT_MISC") == 0 ? 8 : -1;
}

// 0x5dd4d0
int FurnitureManager_c::GetSubGroupId(const char* name) {
    if (strcmp(name, "SHOP_UNIT1_L") == 0) return 0;
    if (strcmp(name, "SHOP_UNIT1_R") == 0) return 1;
    if (strcmp(name, "SHOP_UNIT1_M") == 0) return 2;
    if (strcmp(name, "SHOP_UNIT2_L") == 0) return 3;
    if (strcmp(name, "SHOP_UNIT2_R") == 0) return 4;
    if (strcmp(name, "SHOP_UNIT2_M") == 0) return 5;
    if (strcmp(name, "SHOP_UNIT3_L") == 0) return 6;
    if (strcmp(name, "SHOP_UNIT3_R") == 0) return 7;
    if (strcmp(name, "SHOP_UNIT3_M") == 0) return 8;
    if (strcmp(name, "SHOP_UNIT4_L") == 0) return 9;
    if (strcmp(name, "SHOP_UNIT4_R") == 0) return 10;
    if (strcmp(name, "SHOP_UNIT4_M") == 0) return 11;
    if (strcmp(name, "SHOP_CHECKOUTS") == 0) return 12;
    if (strcmp(name, "SHOP_BASKETS") == 0) return 13;
    if (strcmp(name, "SHOP_LIGHTS") == 0) return 14;
    if (strcmp(name, "OFFICE_DESKS") == 0) return 0;
    if (strcmp(name, "OFFICE_CHAIRS") == 0) return 1;
    if (strcmp(name, "OFFICE_WATERCOOLERS") == 0) return 2;
    if (strcmp(name, "OFFICE_FILINGCABS") == 0) return 3;
    if (strcmp(name, "LOUNGE_SOFAS") == 0) return 0;
    if (strcmp(name, "LOUNGE_CHAIRS") == 0) return 1;
    if (strcmp(name, "LOUNGE_TVSTANDS") == 0) return 2;
    if (strcmp(name, "LOUNGE_TVS") == 0) return 3;
    if (strcmp(name, "LOUNGE_TABLES") == 0) return 4;
    if (strcmp(name, "LOUNGE_LAMPS") == 0) return 5;
    if (strcmp(name, "LOUNGE_HIFI_TABLES") == 0) return 6;
    if (strcmp(name, "LOUNGE_VIDEOS") == 0) return 7;
    if (strcmp(name, "LOUNGE_HIFIS") == 0) return 8;
    if (strcmp(name, "LOUNGE_CONSOLES") == 0) return 9;
    if (strcmp(name, "BEDROOM_BEDS") == 0) return 0;
    if (strcmp(name, "BEDROOM_TABLES") == 0) return 1;
    if (strcmp(name, "BEDROOM_DRAWERS") == 0) return 2;
    if (strcmp(name, "BEDROOM_WARDROBES") == 0) return 3;
    if (strcmp(name, "KITCHEN_UNIT_L") == 0) return 0;
    if (strcmp(name, "KITCHEN_UNIT_M") == 0) return 1;
    if (strcmp(name, "KITCHEN_UNIT_R") == 0) return 2;
    if (strcmp(name, "KITCHEN_UNIT_SINKS") == 0) return 3;
    if (strcmp(name, "KITCHEN_UNIT_FRIDGES") == 0) return 4;
    if (strcmp(name, "KITCHEN_UNIT_OVENS") == 0) return 5;
    if (strcmp(name, "KITCHEN_UNIT_WASHERS") == 0) return 6;
    if (strcmp(name, "KITCHEN_UNIT_CORNERS") == 0) return 7;
    if (strcmp(name, "KITCHEN_MICROWAVES") == 0) return 8;
    if (strcmp(name, "KITCHEN_TOASTERS") == 0) return 9;
    if (strcmp(name, "KITCHEN_TVS") == 0) return 10;
    if (strcmp(name, "MISC_PLANTS") == 0) return 0;
    if (strcmp(name, "MISC_LIGHTS") == 0) return 1;
    if (strcmp(name, "MISC_RUGS") == 0) return 2;
    if (strcmp(name, "MISC_PLATES") == 0) return 3;
    if (strcmp(name, "MISC_FOOD") == 0) return 4;
    if (strcmp(name, "MISC_MAGAZINES") == 0) return 5;
    return strcmp(name, "MISC_CLOTHES") == 0 ? 6 : -1;
}

// adds an item to the subgroup's list if fewer than 256 items exist; its size in whole units from the model's
// bounding box, plus 0.5 when the subgroup's m_canSteal is 0
// 0x5de020
bool FurnitureSubGroup_c::AddFurniture(unsigned short modelId, short id, unsigned char wealthMin, unsigned char wealthMax, unsigned char maxAng) {
    if (g_currFurnitureId >= 0x100)
        return false;
    Furniture_c* it = &gFurnItems_c3b370[g_currFurnitureId++];
    it->field_8 = modelId | ((unsigned int)(unsigned short)id << 16); // m_nModelId (+0x8) and m_nId (+0xa), see Furniture_c
    CColModel* box = gModelInfos[modelId]->m_pColModel;
    float w, d;
    if (m_canSteal) {
        w = box->m_vecMax.x - box->m_vecMin.x;
        d = box->m_vecMax.y - box->m_vecMin.y;
    } else {
        w = box->m_vecMax.x + 0.5;
        d = box->m_vecMax.y + 0.5;
    }
    int n = (int)w;
    char c = (char)n;
    if (w - n >= 0.02f)
        c++;
    it->m_nWidthX = c;
    n = (int)d;
    c = (char)n;
    if (d - n >= 0.02f)
        c++;
    it->m_nWidthY = c;
    it->m_nWealthMax = wealthMax;
    it->m_nWealthMin = wealthMin;
    it->m_nMaxAng = maxAng;
    it->m_bCanPlaceInFrontOfWindow = m_canPlaceInFrontOfWindow;
    it->m_bIsTall = m_isTall;
    it->m_bCanSteal = m_canSteal;
    m_list.AddToFront((CListLink*)it);
    return true;
}

// adds an item of the model to every record of subgroup sub (at most 256 items); its size in whole
// units (rounded up past 0.02) from the model's bounding box, plus 0.5 when the record's +0x1a is 0
// 0x5de170
bool FurnitureGroup_c::AddFurniture(int sub, short model, short a2, char a3, char a4, char a5) {
    for (FurnitureSubGroup_c* r = (FurnitureSubGroup_c*)m_list.head; r; r = (FurnitureSubGroup_c*)r->m_pair.next) {
        if (r->m_SubGroupId != sub)
            continue;
        r->AddFurniture(model, a2, a3, a4, a5);
    }
    return true;
}

// 0x5de2f0
void FurnitureManager_c::LoadFurniture() {
    char msg[128];
    char name[64];
    char word[32];
    int model;
    FILE* f = FileOpen("data\\furnitur.dat", "rb");
    int group = -1;
    int sub = -1;
    for (char* line = LoadLine(f); line; line = LoadLine(f)) {
        if (*line == '#' || *line == '\0')
            continue;
        sscanf(line, "%s", word);
        if (strcmp(word, "GROUP:") == 0) {
            sscanf(line, "%s %s", word, name);
            group = GetGroupId(name);
        } else if (strcmp(word, "SUBGROUP:") == 0) {
            int a0, a1, a2, a3, a4, a5, a6;
            sscanf(line, "%s %s %d %d %d %d %d %d %d", word, name, &a0, &a1, &a2, &a3, &a4, &a5, &a6);
            sub = GetSubGroupId(name);
            m_groups[group].AddSubGroup(sub, a0, a1, a2, a3, (unsigned char)a4, (unsigned char)a5, (unsigned char)a6);
        } else if (strcmp(word, "ITEM:") == 0) {
            int id, wealthMin, wealthMax, maxAng;
            sscanf(line, "%s %s %d %d %d %d", word, name, &id, &wealthMin, &wealthMax, &maxAng);
            if (GetModelInfoByName(name, &model))
                m_groups[group].AddFurniture(sub, (short)model, (short)id, (char)wealthMin, (char)wealthMax, (char)maxAng);
            else
                sprintf(msg, "Cannot find model %s", name);
        }
    }
    FileClose(f);
}

// 0x5de540
void FurnitureManager_c::Init() {
    g_currFurnitureId = 0;
    g_currSubGroupId = 0;
    for (int i = 0; i < 0x200; i++)
        m_freeList.AddToFront((CListLink*)&m_nodes[i]);
    for (int i = 0; i < 9; i++)
        m_groups[i].Init();
    char msg[128];
    char name[64];
    char word[64];
    int v[7];
    int model;
    FILE* f = FileOpen("data\\furnitur.dat", "rb");
    int group = -1;
    int sub = -1;
    for (char* line = LoadLine(f); line; line = LoadLine(f)) {
        if (*line == '#' || *line == '\0')
            continue;
        sscanf(line, "%s", word);
        if (strcmp(word, "GROUP:") == 0) {
            sscanf(line, "%s %s", word, name);
            group = GetGroupId(name);
        } else if (strcmp(word, "SUBGROUP:") == 0) {
            sscanf(line, "%s %s %d %d %d %d %d %d %d", word, name, &v[0], &v[1], &v[2], &v[3], &v[4], &v[5], &v[6]);
            sub = GetSubGroupId(name);
            m_groups[group].AddSubGroup(sub, v[0], v[1], v[2], v[3], v[4], v[5], v[6]);
        } else if (strcmp(word, "ITEM:") == 0) {
            sscanf(line, "%s %s %d %d %d %d", word, name, &v[0], &v[1], &v[2], &v[3]);
            if (GetModelInfoByName(name, &model))
                m_groups[group].AddFurniture(sub, (short)model, (short)v[0], (char)v[1], (char)v[2], (char)v[3]);
            else
                sprintf(msg, "Cannot find model %s", name);
        }
    }
    FileClose(f);
}

// the interior manager at 0xc3c788 (8 interiors of 0x794 bytes, then 8 records of 0xbc at +0x3cac)

// 0x5de7d0
bool InteriorManager_c::Init() {
    m_IsFrozen = 0;
    m_IsActive = 1;
    m_ArePedsEnabled = 1;
    Interior_c* in = m_Interiors;
    for (int i = 8; i != 0; i--) {
        g_interiorMan.ReturnInteriorToPool((CListLink*)in);
        in++;
    }
    InteriorGroup_c* g = m_InteriorGroups;
    for (int i = 0; i < 8; i++) {
        g->m_id = (char)i;
        m_InteriorGroupPool.AddToFront((CListLink*)g);
        g++;
    }
    g_currSubGroupId = 0;
    g_currFurnitureId = 0;
    for (int i = 0; i < 0x200; i++) // FurnitureManager_c::Init, inlined (Android: index loops)
        g_furnitureMan.m_freeList.AddToFront((CListLink*)&g_furnitureMan.m_nodes[i]);
    for (int i = 0; i < 9; i++)
        g_furnitureMan.m_groups[i].Init();
    g_furnitureMan.LoadFurniture();
    this->m_EnEx = 0;
    this->m_InteriorCount = 0;
    this->m_ObjectCount = 0;
    for (int i = 0; i < 16; i++)
        m_PedFlags[i] = 1;
    this->m_TimeLastPickupsGenerated = 0xfffd40e0;
    return true;
}
