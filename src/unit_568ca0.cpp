#include "Vector.h"
#include <windows.h>
#include "Placeable.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "Unk_56061a.h"

// Unit 0x568ca0-0x578960 (split from unit_56061a.cpp; start: low objmap boundary, behaviour agrees): entity
// references, stats (messages, reactions, values), surface infos; likely several objects.
extern int g_c0bef0[]; // 0xc0bef0
extern int g_c0c048[]; // 0xc0c048
extern float g_c0c5a8[]; // 0xc0c5a8
class CUnk_56061a;
extern unsigned short g_bfd4c4; // 0xbfd4c4
extern unsigned char g_bfd4c6; // 0xbfd4c6
extern unsigned char g_bfd4c7; // 0xbfd4c7
void Func_762b10(); // 0x762b10
void Func_762be0(); // 0x762be0
void Func_768040(); // 0x768040
extern float g_c0d054; // 0xc0d054
extern int g_c0f694; // 0xc0f694
extern int g_c09ad8; // 0xc09ad8
extern char g_c09e05; // 0xc09e05
extern char g_c0a12d; // 0xc0a12d
extern char g_c0a455; // 0xc0a455
extern char g_c0a77d; // 0xc0a77d
extern char g_c0aaa5; // 0xc0aaa5
extern char g_c0adcd; // 0xc0adcd
extern char g_c0b0f5; // 0xc0b0f5
extern char g_c0b41d; // 0xc0b41d



FILE* FileOpen(const char* name, const char* mode);  // 0x5488a0
int   FileClose(FILE* f);                             // 0x548970
void  SetWorkDir(const char* dir);                    // 0x548760

void SetWorkDir(const char* dir);              // 0x548760

struct CNode_568ca0 { CNode_568ca0* next; int value; };
extern CNode_568ca0 gNodes_c019b8[3000]; // 0xc019b8
extern CNode_568ca0* gFreeNodes_c07778;  // 0xc07778
extern int g_c07770;                     // 0xc07770
// chains the 3000 nodes into the free list (the last one points past the array, sic)
// 0x568ca0
void Func_568ca0() {
    CNode_568ca0* n = gNodes_c019b8;
    gFreeNodes_c07778 = n;
    for (int i = 3000; i; i--) {
        n->next = n + 1;
        n->value = 0;
        n++;
    }
    g_c07770 = 0;
}

// References (CReference, Placeable.h): nodes at 0xc019b8, free list 0xc07778
extern CReference* gFreeReferences_568; // 0xc07778
// unregisters the reference at ptr (node back to the free list)
// 0x568cf0
void CEntity::CleanUpOldReference(void** ptr) {
    CReference** link = &m_references;
    for (CReference* r = m_references; r; link = &r->next, r = r->next)
        if (r->ptr == ptr) {
            *link = r->next;
            r->next = gFreeReferences_568;
            gFreeReferences_568 = r;
            r->ptr = 0;
            return;
        }
}

// clears every pointer registered to this entity and gives the reference nodes back
// 0x568d30
void CEntity::ResolveReferences() {
    for (CReference* r = m_references; r; r = r->next)
        if (*r->ptr == this)
            *r->ptr = 0;
    CReference* r = m_references;
    if (r) {
        r->ptr = 0;
        while (r->next) {
            r = r->next;
            r->ptr = 0;
        }
        r->next = gFreeReferences_568;
        gFreeReferences_568 = m_references;
        m_references = 0;
    }
}

// 0x569110
float Func_569110(float a0, float a1) { return a0 * a1; }

// 0x5691f0
void Func_5691f0() {}

// 0x569200
void Func_569200() {}

// 0x569250
void Func_569250() { Func_762b10(); Func_762be0(); Func_768040(); }

struct CModelInfoT_56b {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual unsigned char* GetTimeInfo(); // +0x14
};
extern CModelInfoT_56b* gModelInfos_56b[]; // 0xb12818
extern unsigned gCurrArea_56b;             // 0xbffbe4
extern float gLodMultiplier_bfc538;        // 0xbfc538
bool GetIsTimeInRange_56b(unsigned char on, unsigned char off); // 0x53aff0
// an entity of this area (or area 13) visible now and within range of pos and its lod distance
// 0x56b070
bool IsEntityInRange_56b070(char* e, float* pos, float range) {
    unsigned char area = e[0x2f];
    if (area != gCurrArea_56b && area != 0xd)
        return false;
    CModelInfoT_56b* mi = gModelInfos_56b[*(short*)(e + 0x22)];
    unsigned char* t = mi->GetTimeInfo();
    if (t && !GetIsTimeInRange_56b(t[0], t[1]))
        return false;
    float* p = *(char**)(e + 0x14) ? (float*)(*(char**)(e + 0x14) + 0x30) : (float*)(e + 4);
    float dx = p[0] - pos[0], dy = p[1] - pos[1], dz = p[2] - pos[2];
    float d = (float)sqrt(dz * dz + dx * dx + dy * dy);
    float r = *(float*)(*(char**)((char*)gModelInfos_56b[*(short*)(e + 0x22)] + 0x14) + 0x24);
    if (!(d <= r + range))
        return false;
    return d < *(float*)((char*)mi + 0x18) * gLodMultiplier_bfc538;
}

// 0x56bed0
void Func_56bed0() {
    g_c09e05 = 0;
    g_c0a12d = 0;
    g_c0a455 = 0;
    g_c0a77d = 0;
    g_c0aaa5 = 0;
    g_c0adcd = 0;
    g_c0b0f5 = 0;
    g_c0b41d = 0;
    g_c09ad8 = 0;
}

// 0x56c140
void CUnk_56061a_2::Func_56c140() {
    if (field_318) {
        field_318->field_40 &= 0xfdffffff;
        field_318->field_40 &= 0x7fffffff;
        field_318 = 0;
    }
    field_314->field_1c |= 1;
    field_326 = 60;
}

// 0x56f530
char Func_56f530(short a0) { return (unsigned)a0 < 82; }

// 0x56f540
float Func_56f540(unsigned short a0) {
    if (a0 < 82) {
        return g_c0c5a8[a0];
    }
    return g_c0c048[a0];
}

// 0x56f580
void Func_56f580(unsigned char a0) {
    if (g_c0bef0[a0] != -1) {
        g_c0bef0[a0] = g_c0bef0[a0] + 1;
    }
}

// 0x56f5a0
void Func_56f5a0(unsigned char a0) { g_c0bef0[a0] = -1; }

extern char g_lit_c0c080[]; // 0xc0c080
// 0x56f620
int Func_56f620() { return (int)g_lit_c0c080; }

// 0x56fd40
bool Func_56fd40(short a0) {
    if (a0 != 65 && a0 != 66 && a0 != 67 && a0 != 21 && a0 != 22 && a0 != 23 && a0 != 24 && a0 != 25 && a0 != 69 && a0 != 70 && a0 != 71 && a0 != 72 && a0 != 73 && a0 != 74 && a0 != 75 && a0 != 76 && a0 != 77 && a0 != 78 && a0 != 79 && a0 != 80 && a0 != 164 && a0 != 165 && a0 != 160 && a0 != 223 && a0 != 225 && a0 != 229 && a0 != 233 && a0 != 241 && a0 != 242 && a0 != 243 && a0 != 244 && a0 != 230) {
        return false;
    }
    return true;
}

// ---- Surface data (data\surface.dat, data\surfinfo.dat, data\surfaud.dat), object at 0xc0c750.
// Layout: 6x6 float adhesion table, then 179 surface entries of 12 bytes
// {tyre grip byte, wet grip byte, flags (+4), audio/other flags (+8)}. Field names follow the files.
struct CSurfaceEntry_c0c750 {
    unsigned char grip;     // +0x0: value * 10
    unsigned char wetGrip;  // +0x1: value * 100
    char pad_2[2];
    unsigned int flags;     // +0x4
    unsigned int flags2;    // +0x8
};
struct CSurfaceInfos_c0c750 {
    void LoadAdhesionTable();                // 0x573f40
    int  GetSurfaceIdFromName(const char* name); // 0x574070
    void LoadSurfaceInfos();                 // 0x577330
    void LoadSurfaceAudioInfos();            // 0x577a90
    void Func_577bb0();                      // 0x577bb0: loads all three
    float adhesion[6][6];                    // +0x0
    CSurfaceEntry_c0c750 entries[179];       // +0x90
};
char* LoadLine(FILE* f); // 0x547000

extern float g_94083c; // 0x94083c
extern float g_940838; // 0x940838
extern "C" __declspec(noreturn) void __cdecl gta_missing_at(unsigned addr, const char* what); // runtime.c
char* GetPad_56f(int i);            // 0x550530
char Func_594c10();                 // 0x594c10
struct CText_56f {
    char* Get(const char* key); // 0x6cda20
};
extern CText_56f gText_56f;         // 0x949960
void ShowStatUpdate_594cb0(const char* text, int, int, int); // 0x594cb0
extern char g_940296_56f;           // 0x940296
extern char g_bfc485_56f;           // 0xbfc485
extern char g_bd6f3e_56f;           // 0xbd6f3e
extern char g_c3647b_56f;           // 0xc3647b
extern unsigned gNumStatMessages_c0c6f8; // 0xc0c6f8
extern char gStatMessageShown_c0c6fc;   // 0xc0c6fc
// STATDISP.DAT records (0x10): stat +0, shown +2, more-than +3, threshold +4, text key +8
struct CStatMessage_56f {
    unsigned short stat;
    char shown;
    char moreThan;
    float threshold;
    char key[8];
};
extern CStatMessage_56f gStatMessages_c0b428[0x80]; // 0xc0b428
// stat-threshold messages ("lessthan" / "morethan" in STATDISP.DAT), shown once each
// 0x56fed0
void CheckStatMessages_56fed0() {
    if (GetPad_56f(0)[0x117] || !g_940296_56f || g_bfc485_56f || g_bd6f3e_56f || Func_594c10() || g_c3647b_56f)
        return;
    for (unsigned i = 0; i < gNumStatMessages_c0c6f8 && i < 0x80; i++) {
        CStatMessage_56f& m = gStatMessages_c0b428[i];
        if (m.shown)
            continue;
        if (m.moreThan ? m.threshold <= Func_56f540(m.stat) : Func_56f540(m.stat) <= m.threshold) {
            m.shown = 1;
            ShowStatUpdate_594cb0(gText_56f.Get(m.key), 0, 0, 0);
            gStatMessageShown_c0c6fc = 1;
        }
    }
}
// DATA\STATDISP.DAT: "<stat> <name> lessthan|morethan <value> <text key>"
// 0x56ffc0
void LoadStatMessages_56ffc0() {
    float v = 0;
    int id = 0;
    char name[80], cmp[12], key[8];
    SetWorkDir("");
    FILE* f = FileOpen("DATA\\STATDISP.DAT", "rb");
    gNumStatMessages_c0c6f8 = 0;
    int n = 0;
    CStatMessage_56f* m = gStatMessages_c0b428;
    for (char* l = LoadLine(f); l; l = LoadLine(f)) {
        if (*l == '#' || !*l)
            continue;
        sscanf(l, "%d %s %s %f %s", &id, name, cmp, &v, key);
        m->stat = (unsigned short)id;
        m->shown = 0;
        if (!strcmp(cmp, "lessthan"))
            m->moreThan = 0;
        else if (!strcmp(cmp, "morethan"))
            m->moreThan = 1;
        m->threshold = v;
        strcpy(m->key, key);
        n++;
        m++;
    }
    gNumStatMessages_c0c6f8 = n;
    FileClose(f);
}
extern float gStatReactions_c0c138[]; // 0xc0c138
// DATA\AR_STATS.DAT: "<stat> <name> <value>" per-stat reaction values
// 0x570120
void LoadStatReactions_570120() {
    float v = 0;
    int id = 0;
    char name[80];
    SetWorkDir("");
    FILE* f = FileOpen("DATA\\AR_STATS.DAT", "rb");
    for (char* l = LoadLine(f); l; l = LoadLine(f)) {
        if (*l == '#' || !*l)
            continue;
        sscanf(l, "%d %s %f", &id, name, &v);
        gStatReactions_c0c138[id] = v;
    }
    FileClose(f);
}

extern float gStats_c0c5a8_570[0x52]; // 0xc0c5a8
extern int gIntStats_c0c048[];      // 0xc0c048 (int stats from 0x52 on, indexed by stat id)
// stats below 0x52 are floats, the rest ints
// 0x570900
void SetStatValue_570900(unsigned short stat, float v) {
    if (stat < 0x52)
        gStats_c0c5a8_570[stat] = v;
    else
        gIntStats_c0c048[stat] = (short)(int)v;
    CheckStatMessages_56fed0();
}

bool  IsStatCapped_572(unsigned short stat);        // 0x56fd40
float GetStatValue_572(unsigned short stat);        // 0x56f540
char* FindPlayerPed_572(int player);                // 0x560ee0
unsigned long long GetFatAndMuscle_572();           // 0x5701b0 (value, player data in the high dword)
void  ShowStatChange_572(int how, int stat, float value, float max); // 0x594e20
// the HUD's "stat increased" message for a changed stat (with the stat's display maximum)
// 0x572370
void DisplayStatUpdate_572370(int how, unsigned stat, float value) {
    if (GetPad_56f(0)[0x117] || !g_940296_56f || g_bfc485_56f || Func_594c10() || gStatMessageShown_c0c6fc
        || g_c3647b_56f) {
        gStatMessageShown_c0c6fc = 0;
        return;
    }
    if (IsStatCapped_572((unsigned short)stat) && !(GetStatValue_572((unsigned short)stat) < 1000.0))
        return;
    if (stat > 0x150)
        return;
    if (stat == 0x150) {
        if (FindPlayerPed_572(-1)) {
            FindPlayerPed_572(-1);
            unsigned long long r = GetFatAndMuscle_572();
            unsigned v = (unsigned)r;
            if ((int)*(unsigned char*)((char*)(unsigned)(r >> 32) + 0x43) <= (int)v)
                v = *(unsigned char*)(*(char**)(FindPlayerPed_572(-1) + 0x480) + 0x43);
            ShowStatChange_572(how, 0x150, value, (float)(int)v);
        }
        return;
    }
    switch (stat) {
    case 0x15: case 0x16: case 0x17: case 0x18: case 0x19: case 0x45: case 0x46: case 0x47: case 0x48:
    case 0x49: case 0x4a: case 0x4b: case 0x4c: case 0x4d: case 0x4e: case 0x4f: case 0x51: case 0xa0:
    case 0xa4: case 0xa5: case 0xdf: case 0xe1: case 0xe5: case 0xe6: case 0xe9:
        if (value > 1.0f)
            ShowStatChange_572(how, stat, value, 1000.0f);
        return;
    case 0x40:
        ShowStatChange_572(how, stat, value, 1000.0f);
        return;
    case 0xd2:
        ShowStatChange_572(how, stat, value, 10.0f);
        return;
    case 0xfc: case 0xfd: case 0xfe: case 0xff: case 0x100: case 0x101:
        ShowStatChange_572(how, stat, value, 100.0f);
        return;
    }
}

// with reset: both rating values to the "unset" value, else recomputes the rating from the stats
// 0x572640
void Func_572640(int reset) {
    if ((char)reset) {
        g_94083c = g_940838 = -99.0f;
        return;
    }
    gta_missing_at(0x572662, "Func_572640: rating from the stats (not written yet)");
}

extern float gStats_c0c5a8_572[0x52];  // 0xc0c5a8 (float stats)
extern float gStat_c0c608;             // 0xc0c608
extern float gStat_c0c600;             // 0xc0c600
extern int   gIntStats_c0c228[0xdf];   // 0xc0c228
extern int   g_c0fd74_572;             // 0xc0fd74
extern int   gStatsA_c0bef0[100];      // 0xc0bef0
extern int   gStatsB_c0c0b8[32];       // 0xc0c0b8 (to 0xc0c138)
extern int   gStatsC_c0bc28[2];        // 0xc0bc28
extern int   gRadioStats_c0c080[14];   // 0xc0c080 (to 0xc0c0b8)
extern int   gStatsD_c0c700[11];       // 0xc0c700 (to 0xc0c72c; +8 / +0x10 kept)
struct CAudioEngine_572 {
    int* GetRadioStats(); // 0x5131a0
};
extern CAudioEngine_572 gAudioEngine_572; // 0x93c998
// stats init
// 0x572b60
void InitStats_572b60() {
    for (int i = 0; i < 0x52; i++)
        gStats_c0c5a8_572[i] = 0;
    gStat_c0c608 = 569.0f;
    gStatMessageShown_c0c6fc = 0;
    g_c0fd74_572 = 0;
    for (int i = 0; i < 0xdf; i++)
        gIntStats_c0c228[i] = 0;
    CheckStatMessages_56fed0();
    gStat_c0c600 = 100.0f;
    CheckStatMessages_56fed0();
    for (int i = 0; i < 100; i++)
        gStatsA_c0bef0[i] = 0;
    for (int i = 0; i < 32; i++)
        gStatsB_c0c0b8[i] = 0;
    gStatsC_c0bc28[0] = 0;
    gStatsC_c0bc28[1] = 0;
    int* r = gAudioEngine_572.GetRadioStats();
    for (int i = 0; i < 14; i++)
        gRadioStats_c0c080[i] = r[i];
    LoadStatReactions_570120();
    LoadStatMessages_56ffc0();
    static const unsigned char z[] = {0, 1, 3, 5, 6, 7, 8, 9, 10};
    for (int k = 0; k < (int)sizeof z; k++)
        gStatsD_c0c700[z[k]] = 0;
}

// 0x573f40
void CSurfaceInfos_c0c750::LoadAdhesionTable() {
    char name[0x100];
    SetWorkDir("");
    FILE* f = FileOpen("data\\surface.dat", "rb");
    int row = 0;
    for (char* line = LoadLine(f); line; line = LoadLine(f)) {
        if (line[0] == ';' || line[0] == 0)
            continue;
        sscanf(line, "%s", name);
        while (*line != ' ' && *line != '\t')
            line++;
        for (int col = 0; col <= row; col++) {
            while (*line == ' ' || *line == '\t')
                line++;
            float v = 0.0f;
            if (*line != '-')
                sscanf(line, "%f", &v);
            while (*line != ' ' && *line != '\t' && *line != 0)
                line++;
            adhesion[row][col] = v;
            adhesion[col][row] = v;
        }
        row++;
    }
    FileClose(f);
}

static const char* const sSurfaceNames_574070[179] = {
    "DEFAULT",
    "TARMAC",
    "TARMAC_FUCKED",
    "TARMAC_REALLYFUCKED",
    "PAVEMENT",
    "PAVEMENT_FUCKED",
    "GRAVEL",
    "FUCKED_CONCRETE",
    "PAINTED_GROUND",
    "GRASS_SHORT_LUSH",
    "GRASS_MEDIUM_LUSH",
    "GRASS_LONG_LUSH",
    "GRASS_SHORT_DRY",
    "GRASS_MEDIUM_DRY",
    "GRASS_LONG_DRY",
    "GOLFGRASS_ROUGH",
    "GOLFGRASS_SMOOTH",
    "STEEP_SLIDYGRASS",
    "STEEP_CLIFF",
    "FLOWERBED",
    "MEADOW",
    "WASTEGROUND",
    "WOODLANDGROUND",
    "VEGETATION",
    "MUD_WET",
    "MUD_DRY",
    "DIRT",
    "DIRTTRACK",
    "SAND_DEEP",
    "SAND_MEDIUM",
    "SAND_COMPACT",
    "SAND_ARID",
    "SAND_MORE",
    "SAND_BEACH",
    "CONCRETE_BEACH",
    "ROCK_DRY",
    "ROCK_WET",
    "ROCK_CLIFF",
    "WATER_RIVERBED",
    "WATER_SHALLOW",
    "CORNFIELD",
    "HEDGE",
    "WOOD_CRATES",
    "WOOD_SOLID",
    "WOOD_THIN",
    "GLASS",
    "GLASS_WINDOWS_LARGE",
    "GLASS_WINDOWS_SMALL",
    "EMPTY1",
    "EMPTY2",
    "GARAGE_DOOR",
    "THICK_METAL_PLATE",
    "SCAFFOLD_POLE",
    "LAMP_POST",
    "METAL_GATE",
    "METAL_CHAIN_FENCE",
    "GIRDER",
    "FIRE_HYDRANT",
    "CONTAINER",
    "NEWS_VENDOR",
    "WHEELBASE",
    "CARDBOARDBOX",
    "PED",
    "CAR",
    "CAR_PANEL",
    "CAR_MOVINGCOMPONENT",
    "TRANSPARENT_CLOTH",
    "RUBBER",
    "PLASTIC",
    "TRANSPARENT_STONE",
    "WOOD_BENCH",
    "CARPET",
    "FLOORBOARD",
    "STAIRSWOOD",
    "P_SAND",
    "P_SAND_DENSE",
    "P_SAND_ARID",
    "P_SAND_COMPACT",
    "P_SAND_ROCKY",
    "P_SANDBEACH",
    "P_GRASS_SHORT",
    "P_GRASS_MEADOW",
    "P_GRASS_DRY",
    "P_WOODLAND",
    "P_WOODDENSE",
    "P_ROADSIDE",
    "P_ROADSIDEDES",
    "P_FLOWERBED",
    "P_WASTEGROUND",
    "P_CONCRETE",
    "P_OFFICEDESK",
    "P_711SHELF1",
    "P_711SHELF2",
    "P_711SHELF3",
    "P_RESTUARANTTABLE",
    "P_BARTABLE",
    "P_UNDERWATERLUSH",
    "P_UNDERWATERBARREN",
    "P_UNDERWATERCORAL",
    "P_UNDERWATERDEEP",
    "P_RIVERBED",
    "P_RUBBLE",
    "P_BEDROOMFLOOR",
    "P_KIRCHENFLOOR",
    "P_LIVINGRMFLOOR",
    "P_CORRIDORFLOOR",
    "P_711FLOOR",
    "P_FASTFOODFLOOR",
    "P_SKANKYFLOOR",
    "P_MOUNTAIN",
    "P_MARSH",
    "P_BUSHY",
    "P_BUSHYMIX",
    "P_BUSHYDRY",
    "P_BUSHYMID",
    "P_GRASSWEEFLOWERS",
    "P_GRASSDRYTALL",
    "P_GRASSLUSHTALL",
    "P_GRASSGRNMIX",
    "P_GRASSBRNMIX",
    "P_GRASSLOW",
    "P_GRASSROCKY",
    "P_GRASSSMALLTREES",
    "P_DIRTROCKY",
    "P_DIRTWEEDS",
    "P_GRASSWEEDS",
    "P_RIVEREDGE",
    "P_POOLSIDE",
    "P_FORESTSTUMPS",
    "P_FORESTSTICKS",
    "P_FORRESTLEAVES",
    "P_DESERTROCKS",
    "P_FORRESTDRY",
    "P_SPARSEFLOWERS",
    "P_BUILDINGSITE",
    "P_DOCKLANDS",
    "P_INDUSTRIAL",
    "P_INDUSTJETTY",
    "P_CONCRETELITTER",
    "P_ALLEYRUBISH",
    "P_JUNKYARDPILES",
    "P_JUNKYARDGRND",
    "P_DUMP",
    "P_CACTUSDENSE",
    "P_AIRPORTGRND",
    "P_CORNFIELD",
    "P_GRASSLIGHT",
    "P_GRASSLIGHTER",
    "P_GRASSLIGHTER2",
    "P_GRASSMID1",
    "P_GRASSMID2",
    "P_GRASSDARK",
    "P_GRASSDARK2",
    "P_GRASSDIRTMIX",
    "P_RIVERBEDSTONE",
    "P_RIVERBEDSHALLOW",
    "P_RIVERBEDWEEDS",
    "P_SEAWEED",
    "DOOR",
    "PLASTICBARRIER",
    "PARKGRASS",
    "STAIRSSTONE",
    "STAIRSMETAL",
    "STAIRSCARPET",
    "FLOORMETAL",
    "FLOORCONCRETE",
    "BIN_BAG",
    "THIN_METAL_SHEET",
    "METAL_BARREL",
    "PLASTIC_CONE",
    "PLASTIC_DUMPSTER",
    "METAL_DUMPSTER",
    "WOOD_PICKET_FENCE",
    "WOOD_SLATTED_FENCE",
    "WOOD_RANCH_FENCE",
    "UNBREAKABLE_GLASS",
    "HAY_BALE",
    "GORE",
    "RAILTRACK"
};
// shortcut: a table loop instead of the original's 179 inlined strcmp calls; same result.
// 0x574070
int CSurfaceInfos_c0c750::GetSurfaceIdFromName(const char* name) {
    for (int i = 0; i < 179; i++)
        if (!strcmp(name, sSurfaceNames_574070[i]))
            return i;
    return 0;
}

// 0x576d40
int CUnk_56061a::Func_576d40(int a0) { return field_94[a0 + a0 * 2] & 7; }

// 0x576dd0
int CUnk_56061a::Func_576dd0(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 3 & 3; }

// 0x576df0
int CUnk_56061a::Func_576df0(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 5 & 7; }

// 0x576e10
int CUnk_56061a::Func_576e10(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 8 & 7; }

// 0x576e30
int CUnk_56061a::Func_576e30(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 11 & 1; }

// 0x576e50
int CUnk_56061a::Func_576e50(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 12 & 1; }

// 0x576e70
int CUnk_56061a::Func_576e70(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 13 & 1; }

// 0x576e90
int CUnk_56061a::Func_576e90(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 14 & 1; }

// 0x576eb0
int CUnk_56061a::Func_576eb0(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 15 & 1; }

// 0x576ef0
int CUnk_56061a::Func_576ef0(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 17 & 1; }

// 0x576f10
int CUnk_56061a::Func_576f10(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 18 & 1; }

// 0x576f30
int CUnk_56061a::Func_576f30(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 19 & 1; }

// 0x576f50
int CUnk_56061a::Func_576f50(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 20 & 1; }

// 0x576f70
int CUnk_56061a::Func_576f70(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 21 & 1; }

// 0x576f90
int CUnk_56061a::Func_576f90(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 22 & 1; }

// 0x576fb0
int CUnk_56061a::Func_576fb0(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 23 & 3; }

// 0x576fd0
int CUnk_56061a::Func_576fd0(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 25 & 3; }

// 0x576ff0
int CUnk_56061a::Func_576ff0(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 27 & 1; }

// 0x577010
int CUnk_56061a::Func_577010(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 28 & 1; }

// 0x577030
int CUnk_56061a::Func_577030(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 29 & 1; }

// 0x577050
int CUnk_56061a::Func_577050(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 30 & 1; }

// 0x577070
int CUnk_56061a::Func_577070(int a0) { return (unsigned)field_94[a0 + a0 * 2] >> 31; }

// 0x577090
int CUnk_56061a::Func_577090(int a0) { return field_98[a0 + a0 * 2] & 1; }

// 0x5770d0
int CUnk_56061a::Func_5770d0(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 2 & 1; }

// 0x5770f0
int CUnk_56061a::Func_5770f0(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 3 & 1; }

// 0x577110
int CUnk_56061a::Func_577110(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 4 & 1; }

// 0x577130
int CUnk_56061a::Func_577130(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 5 & 1; }

// 0x577150
int CUnk_56061a::Func_577150(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 6 & 1; }

// 0x577170
int CUnk_56061a::Func_577170(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 7 & 1; }

// 0x577190
int CUnk_56061a::Func_577190(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 8 & 1; }

// 0x5771b0
int CUnk_56061a::Func_5771b0(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 9 & 1; }

// 0x5771d0
int CUnk_56061a::Func_5771d0(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 10 & 1; }

// 0x5771f0
int CUnk_56061a::Func_5771f0(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 11 & 1; }

// 0x577210
int CUnk_56061a::Func_577210(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 12 & 1; }

// 0x577230
int CUnk_56061a::Func_577230(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 13 & 1; }

// 0x577250
int CUnk_56061a::Func_577250(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 14 & 1; }

// 0x577270
int CUnk_56061a::Func_577270(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 15 & 1; }

// 0x5772b0
int CUnk_56061a::Func_5772b0(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 17 & 1; }

// 0x5772d0
int CUnk_56061a::Func_5772d0(int a0) { return (unsigned)field_98[a0 + a0 * 2] >> 18 & 1; }

// 0x5772f0
float CUnk_56061a_4::Func_5772f0(CUnk_56061a_4* p0) {
    return field_0[(field_94[p0->field_20 + p0->field_20 * 2] & 7) + ((field_94[p0->field_23 + p0->field_23 * 2] & 7) + (field_94[p0->field_23 + p0->field_23 * 2] & 7) * 2) * 2];
}

// 0x577330
void CSurfaceInfos_c0c750::LoadSurfaceInfos() {
    char name[0x40], tyre[0x40], skid[0x20], frict[0x20], fx[0x40];
    float grip, wet;
    int b[29];
    FILE* f = FileOpen("data\\surfinfo.dat", "r");
    for (char* line = LoadLine(f); line; line = LoadLine(f)) {
        if (line[0] == '#' || line[0] == 0)
            continue;
        sscanf(line, "%s %s %f %f %s %s %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %s",
               name, tyre, &grip, &wet, skid, frict, &b[0], &b[1], &b[2], &b[3], &b[4], &b[5], &b[6], &b[7], &b[8],
               &b[9], &b[10], &b[11], &b[12], &b[13], &b[14], &b[15], &b[16], &b[17], &b[18], &b[19], &b[20],
               &b[21], &b[22], &b[23], &b[24], &b[25], &b[26], &b[27], &b[28], fx);
        CSurfaceEntry_c0c750* e = &entries[GetSurfaceIdFromName(name)];
        static const char* const tyres[6] = {"RUBBER", "HARD", "ROAD", "LOOSE", "SAND", "WET"};
        for (unsigned i = 0; i < 6; i++)
            if (!strcmp(tyre, tyres[i])) {
                e->flags = (e->flags & ~7u) | i;
                break;
            }
        e->grip = (unsigned char)(int)(grip * 10.0);
        e->wetGrip = (unsigned char)(int)(wet * 100.0);
        if (!strcmp(skid, "DEFAULT"))
            e->flags &= ~0x18u;
        else if (!strcmp(skid, "SANDY"))
            e->flags = (e->flags & ~0x18u) | 0x10;
        else if (!strcmp(skid, "MUDDY"))
            e->flags = (e->flags & ~0x18u) | 0x8;
        if (!strcmp(frict, "NONE"))
            e->flags &= ~0xe0u;
        else if (!strcmp(frict, "SPARKS"))
            e->flags = (e->flags & ~0xe0u) | 0x20;
        static const char* const fxs[5] = {"NONE", "SPARKS", "SAND", "WOOD", "DUST"};
        for (unsigned i = 0; i < 5; i++)
            if (!strcmp(fx, fxs[i])) {
                e->flags = (e->flags & ~0x700u) | (i << 8);
                break;
            }
        // bits 11..31: b[0..11] one bit each, b[12] and b[13] two bits, b[14..18] one bit
        unsigned hi = 0;
        int sh = 0;
        for (int i = 0; i <= 18; i++) {
            int w = (i == 12 || i == 13) ? 2 : 1;
            hi |= (unsigned)(b[i] & ((1 << w) - 1)) << sh;
            sh += w;
        }
        e->flags = (e->flags & 0x7ff) | (hi << 11);
        unsigned lo = 0;
        for (int i = 19; i <= 28; i++)
            lo |= (unsigned)(b[i] & 1) << (i - 19);
        e->flags2 = (e->flags2 & ~0x3ffu) | lo;
    }
    FileClose(f);
}

// 0x577a90
void CSurfaceInfos_c0c750::LoadSurfaceAudioInfos() {
    char name[0x40];
    int b[9];
    FILE* f = FileOpen("data\\surfaud.dat", "r");
    for (char* line = LoadLine(f); line; line = LoadLine(f)) {
        if (line[0] == '#' || line[0] == 0)
            continue;
        sscanf(line, "%s %d %d %d %d %d %d %d %d %d", name, &b[0], &b[1], &b[2], &b[3], &b[4], &b[5], &b[6], &b[7], &b[8]);
        CSurfaceEntry_c0c750* e = &entries[GetSurfaceIdFromName(name)];
        unsigned bits = 0;
        for (int i = 0; i < 9; i++)
            bits |= (unsigned)(b[i] & 1) << i;
        e->flags2 = (e->flags2 & 0xfff803ff) | (bits << 10);
    }
    FileClose(f);
}

// 0x577bb0
void CSurfaceInfos_c0c750::Func_577bb0() {
    LoadAdhesionTable();
    LoadSurfaceInfos();
    LoadSurfaceAudioInfos();
}

// 0x577be0
float Func_577be0(float a0) { return a0; }

// 0x577c00
float Func_577c00() { return g_bfd4c6 + ((g_bfd4c7 << 4) - g_bfd4c7) * 4 + g_bfd4c4 / 60.0; }

// 0x578940
void Func_578940(char a0) {
    g_c0f694 = 0;
    if (!a0) {
        g_c0d054 = 0.0f;
    }
}

// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies; placeholder names, the header is unknown).
extern float g_940114; // 0x940114
// 0x89ace0 target: ??__Eg_c019ac@@YAXXZ
float g_c019ac = g_940114 * 10.0; // 0xc019ac
extern float g_940128; // 0x940128
// 0x89ad00 target: ??__Eg_c0777c@@YAXXZ
float g_c0777c = g_940128 * 10.0; // 0xc0777c
extern float g_940150; // 0x940150
// 0x89ad20 target: ??__Eg_c09aa8@@YAXXZ
float g_c09aa8 = g_940150 * 10.0; // 0xc09aa8
extern float g_9401ec; // 0x9401ec
// 0x89ad40 target: ??__Eg_c09adc@@YAXXZ
float g_c09adc = g_9401ec * 10.0; // 0xc09adc
extern float g_9407c4; // 0x9407c4
// 0x89ad60 target: ??__Eg_c0c740@@YAXXZ
float g_c0c740 = g_9407c4 * 10.0; // 0xc0c740
extern float g_940858; // 0x940858
// 0x89ad90 target: ??__Eg_c0f698@@YAXXZ
float g_c0f698 = g_940858 * 10.0; // 0xc0f698
extern short g_d0d070; // 0xd0d070
// 0x89ade0 target: ??__Eg_c0fd18@@YAXXZ
short g_c0fd18 = g_d0d070; // 0xc0fd18
extern short g_d0d06c; // 0xd0d06c
// 0x89adf0 target: ??__Eg_c0fd1c@@YAXXZ
short g_c0fd1c = g_d0d06c; // 0xc0fd1c

#include "StaticObjects.h"
// the object is not identifiable: its dtor is empty
// 0x89ad80 target: ??__EgStatic_89ad80@@YAXXZ
// 0x89d710 target: ??__FgStatic_89ad80@@YAXXZ
CStaticE_89ad80 gStatic_89ad80;

#include "Rgba_72f340.h"
// the colour object's class has an empty dtor (atexit of a `ret`, 0x89d720), which the shared CRGBA_72f340
// does not declare: a derived placeholder gives the same code (unidiomatic, only to match)
struct CRGBA_c0f69c : CRGBA_72f340 { CRGBA_c0f69c(unsigned char r, unsigned char g, unsigned char b, unsigned char a) : CRGBA_72f340(r, g, b, a) {} ~CRGBA_c0f69c() {} };
// 0x89adb0 target: ??__Eg_c0f69c@@YAXXZ
// 0x89d720 target: ??__Fg_c0f69c@@YAXXZ
CRGBA_c0f69c g_c0f69c(70, 70, 70, 255); // 0xc0f69c
