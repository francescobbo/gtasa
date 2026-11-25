#include "RunningScript.h"
#include "Task.h"
// units.txt row 0x4724f0-0x4747b0 (exe bring-up). Placeholder names; fields by offset.

struct CVec_472 {
    float x, y, z;
};
// script brains (0xb08648, 0x14 per brain: model / streamed script index +0, type +2, ...)
struct CScriptsForBrains_472 {
    void StartNewStreamedScriptBrain(unsigned char brain, char* entity, bool b); // 0x4706b0
    bool IsWithinActivationRange(char* entity, CVec_472* playerPos);           // 0x470800
    void StartBrain(unsigned char brain, char* entity, char type, char check); // 0x4724f0
};
extern CScriptsForBrains_472 gBrains_b08648; // 0xb08648
extern char gBrainData_b08648[][0x14];       // 0xb08648
extern char gStreamedScriptLoaded_9dc9e8[][0x14]; // 0x9dc9e8: streaming info of the script models
extern char gPlayers_c100d0[2][0x190];       // 0xc100d0
extern unsigned char gPlayerIndex_c100bc;    // 0xc100bc
extern char gWaitingForBrain_abf020[0x96][8]; // 0xabf020: entity, short brain index
CVec_472* FindPlayerCoors_472(int player);   // 0x560f20
void RequestModel_472(int id, int flags);    // 0x408b00

// starts the brain script of an entity once its streamed script is in (else requests it); flag
// 0x100000 -> 0x200000 at +0x140 for type-1 brains
static void StartBrain_472(char type, char* e, unsigned char brain) {
    if (type == 1)
        *(unsigned*)(e + 0x140) = (*(unsigned*)(e + 0x140) & 0xffefffff) | 0x200000;
    int script = *(short*)gBrainData_b08648[brain];
    if (gStreamedScriptLoaded_9dc9e8[script][0] == 1)
        gBrains_b08648.StartNewStreamedScriptBrain(brain, e, false);
    else
        RequestModel_472(script + 0x6676, 4);
}
void AddToWaitingForBrain_472(char* e, short brain); // 0x46fbc0
// starts (or, when its script is not loaded yet, requests and queues) brain `brain` for the entity; with
// check, only active brains and entities without a running / pending brain (peds +0x474 bits 23-24,
// objects +0x140 bits 20-21)
// 0x4724f0
void CScriptsForBrains_472::StartBrain(unsigned char brain, char* e, char type, char check) {
    if (check) {
        if (!gBrainData_b08648[brain][4])
            return;
        switch (type) {
        case 0:
        case 3:
            if (*(unsigned*)(e + 0x474) & 0x800000)
                return;
            if (*(unsigned*)(e + 0x474) & 0x1000000)
                return;
            break;
        case 1:
        case 4:
            if (*(unsigned*)(e + 0x140) & 0x300000)
                return;
            break;
        }
    }
    if (type == 1) {
        if (!check)
            *(unsigned*)(e + 0x140) = (*(unsigned*)(e + 0x140) & 0xffefffff) | 0x200000;
        else {
            *(short*)(e + 0x168) = brain;
            *(unsigned*)(e + 0x140) = (*(unsigned*)(e + 0x140) & 0xffdfffff) | 0x100000;
            AddToWaitingForBrain_472(e, brain);
        }
    }
    int script = *(short*)gBrainData_b08648[brain];
    if (gStreamedScriptLoaded_9dc9e8[script][0] != 1) {
        RequestModel_472(script + 0x6676, 4);
        if ((type == 0 || (type > 2 && type < 5)) && check) {
            *(unsigned*)(e + 0x474) |= 0x1000000;
            *(short*)(e + 0x794) = brain;
            AddToWaitingForBrain_472(e, brain);
        }
        return;
    }
    StartNewStreamedScriptBrain(brain, e, false);
}

// entities waiting for their script brain (peds: brain +0x794; objects: brain +0x168, mode in bits
// 20-21 of +0x140: 1 = when the player is in range, 2 = always)
// 0x472670
void ProcessWaitingForScriptBrain_472670() {
    if (!*(int*)gPlayers_c100d0[gPlayerIndex_c100bc])
        return;
    CVec_472 player = *FindPlayerCoors_472(gPlayerIndex_c100bc);
    for (int i = 0; i < 0x96; i++) {
        char* e = *(char**)gWaitingForBrain_abf020[i];
        if (!e)
            continue;
        char type = gBrainData_b08648[*(short*)(gWaitingForBrain_abf020[i] + 4)][2];
        switch (type) {
        case 0:
        case 3:
            StartBrain_472(type, e, (unsigned char)e[0x794]);
            break;
        case 1:
        case 4: {
            unsigned mode = *(unsigned*)(e + 0x140) >> 20 & 3;
            if (mode == 1) {
                if (gBrains_b08648.IsWithinActivationRange(e, &player))
                    StartBrain_472(type, e, (unsigned char)e[0x168]);
            } else if (mode == 2)
                StartBrain_472(type, e, (unsigned char)e[0x168]);
            break;
        }
        }
    }
}




int  GetPedTypeBit_472(int pedType);                           // 0x6251d0
void SetPedRelationship_472(int how, int pedType, int otherBit); // 0x625890
void Func_5bc1d0_d18(int ped, char keepFatMuscle); // 0x5bc1d0 rebuilds the player clump from its clothes
void Func_462c70_d18();                           // 0x462c70
int  Func_586840_d18(const char* name, int type); // 0x586840 navigation zone index by name (type 2), -1
extern char gNavigZones_d18[][0x20];              // 0xc309a0: zone info index (u16) at +0x1c
extern char gZoneInfo_d18[][0x11];                // 0xc2eff8
struct CPedPool_d18 { char* AtHandle(int h); };     // 0x4049e0
extern CPedPool_d18* gPedPool_d18;                  // 0xc018a8
struct CObjectPool_d18 { char* AtHandle(int h); };  // 0x46a0d0
extern CObjectPool_d18* gObjectPool_d18;            // 0xc018b4
struct CPedIntelligence_d18 { bool Func_61d150(int type); }; // 0x61d150
int  Func_59f940_d18(int handle);                   // 0x59f940 blip index of a handle, -1 when stale
int  GetScriptThingIndex_d18(int handle, unsigned char type); // 0x488d00
struct CDecisionMakers_d18 {
    void Func_6209c0(int index, int a);                                  // 0x6209c0
    void Func_620a10(int index, int a, int b, float* chances, int* tasks); // 0x620a10
};
CDecisionMakers_d18* GetDecisionMakers_d18();       // 0x46d320
void* TaskNew_d18(unsigned size);                   // 0x639c00
struct CTaskComplexDie_d18 { void* Func_652310(int a0, int a1, int a2, float a3, float a4, unsigned char a5, unsigned char a6, int a7, unsigned char a8); }; // 0x652310 ctor
struct CTask656_d18 {
    void* Func_656d50(int a);  // 0x656d50 ctor (task type 0x640)
    void Func_656ee0(char* ped); // 0x656ee0
};
struct CTaskMgr_d18 { CTask* FindTaskByTypeInSlot(int slot, int type); }; // 0x6ad990
struct CUnk_c019a8_lb8 {
    bool Func_567bf0(int a0, int a1, int a2); // 0x567bf0 (always false)
};
extern CUnk_c019a8_lb8 g_c019a8_lb8;         // 0xc019a8
extern const char gUsedInScript_8a3808_lb8[]; // 0x8a3808 "Used in script..."
struct CVehPool_lb8 {
    char* GetAt(int i); // 0x41dae0 (0 when the slot is free)
    char* objects;
    signed char* flags;
    int size;
};
extern CVehPool_lb8* gVehPool_lb8; // 0xc018ac
struct CVehicle_lb8 {
    int Func_70b040();    // 0x70b040 vehicle kind
    char CanBeDeleted();  // 0x70b150
};
struct CVector_lb8 {
    float x, y, z;
    float Magnitude(); // 0x408600
};
void Func_43cde0_lb8(char* ped);              // 0x43cde0
void Func_43d3e0_lb8(int a);                  // 0x43d3e0
bool Func_43d630_lb8(const char* name, char* ped); // 0x43d630
struct CUnk_c019a8b_lb8 {
    bool Func_567c00(int a0, int a1, int a2); // 0x567c00 (always false)
};
extern CUnk_c019a8b_lb8 g_c019a8b_lb8;        // 0xc019a8
struct CVehPoolH_lb8 { char* AtHandle(int h); }; // 0x4049b0
extern CVehPoolH_lb8* gVehPoolH_lb8;          // 0xc018ac
void Func_4a1850_lb8(const char* name);       // 0x4a1850
void Func_4a1b80_lb8(const char* name);       // 0x4a1b80
extern int g_b12038_lb8;                      // 0xb12038
extern int g_b11b60_lb8[];                    // 0xb11b60
int  Func_4a0cd0_lb8(int a);                  // 0x4a0cd0
struct CTask6c16e0_lb8 { void Func_6c16e0(char* ped, char flag); }; // 0x6c16e0
struct CPedIntel_lb8 { CTask6c16e0_lb8* Func_61d390(char a); }; // 0x61d390
// commands 1800-1899; written lazily: a command not written yet stops at its original case label
// 0x472860
char CRunningScript::ProcessCommands1800To1899(int command) {
    static const unsigned kCases_472860[100] = { // original case label of commands 1800.. (default 0x474606)
        0x47289c, 0x4728e1, 0x47296c, 0x472987, 0x4729f2, 0x472a37, 0x472a75, 0x472acb,
        0x472b58, 0x4728cc, 0x4728cc, 0x472c06, 0x472d4d, 0x472da6, 0x472ddd, 0x472ee8,
        0x4728cc, 0x472f1f, 0x472f3e, 0x4728cc, 0x4728cc, 0x4728cc, 0x472f9f, 0x472fe5,
        0x4728cc, 0x4728cc, 0x4728cc, 0x473025, 0x473169, 0x4728cc, 0x4731c7, 0x473273,
        0x4728cc, 0x4732e6, 0x473388, 0x4733ec, 0x47346d, 0x47349b, 0x47349b, 0x4734a6,
        0x47351c, 0x473562, 0x4735ea, 0x473605, 0x47361f, 0x473629, 0x473652, 0x473687,
        0x4728cc, 0x4728cc, 0x4728cc, 0x4737d0, 0x47380a, 0x4728cc, 0x47384f, 0x4739cf,
        0x4728cc, 0x473ba9, 0x473bdf, 0x473c09, 0x4728cc, 0x473c80, 0x473cbf, 0x473ced,
        0x4728cc, 0x473d1b, 0x473d30, 0x473daf, 0x473f15, 0x473f86, 0x473ff8, 0x474034,
        0x474072, 0x4740ac, 0x474174, 0x474606, 0x474180, 0x47418f, 0x474606, 0x474606,
        0x4728cc, 0x4728cc, 0x474264, 0x47434b, 0x474363, 0x474391, 0x4743ad, 0x4743c9,
        0x4743e3, 0x47440a, 0x474432, 0x474498, 0x4728cc, 0x4728cc, 0x4728cc, 0x47450f,
        0x474606, 0x474606, 0x47456c, 0x4745bd,
    };
    switch (command) {
    case 0x736: // condition: 0x567bf0 (model, 1, "Used in script") -- always false
        CollectParameters(1);
        UpdateCompareFlag(g_c019a8_lb8.Func_567bf0((unsigned short)gScriptParams[0], 1, (int)gUsedInScript_8a3808_lb8));
        return 0;
    case 0x73e: { // random car in sphere, no save (x, y, z, radius, model; <0 any deletable) -> nearest handle or -1
        CollectParameters(5);
        float px = *(float*)&gScriptParams[0], py = *(float*)&gScriptParams[1], pz = *(float*)&gScriptParams[2];
        float r = *(float*)&gScriptParams[3];
        float best = 9999.900390625f;
        int found = -1;
        CVehPool_lb8* pool = gVehPool_lb8;
        for (int i = pool->size; i;) {
            i--;
            char* v = pool->GetAt(i);
            if (!v)
                continue;
            int k = ((CVehicle_lb8*)v)->Func_70b040();
            if (k != 1 && k != 2)
                continue;
            if (*(unsigned char*)(v + 0x428) & 1)
                continue;
            if (*(short*)(v + 0x22) != gScriptParams[4]
                && (gScriptParams[4] >= 0 || !((CVehicle_lb8*)v)->CanBeDeleted()))
                continue;
            float* p = *(float**)(v + 0x14) ? *(float**)(v + 0x14) + 12 : (float*)(v + 4);
            CVector_lb8 d = {p[0] - px, p[1] - py, p[2] - pz};
            float dist = d.Magnitude();
            if (r > dist && best > dist) {
                best = dist;
                found = ((v - pool->objects) / 0xa18 << 8) + (unsigned char)pool->flags[(v - pool->objects) / 0xa18];
            }
        }
        gScriptParams[0] = found;
        StoreParameters(1);
        return 0;
    }
    case 0x70a: // (0x470360)
        Func_470360(command);
        return 0;
    case 0x70b: { // ped (handle): its 0x61d390(0) task gets 0x6c16e0(ped, param 1 != 0)
        CollectParameters(2);
        char* ped = gPedPool_d18->AtHandle(gScriptParams[0]);
        char f = gScriptParams[1] != 0;
        if (((CPedIntel_lb8*)*(char**)(ped + 0x47c))->Func_61d390(0))
            ((CPedIntel_lb8*)*(char**)(ped + 0x47c))->Func_61d390(0)->Func_6c16e0(ped, f);
        return 0;
    }
    case 0x717: // 0x43cde0 (ped handle)
        CollectParameters(1);
        Func_43cde0_lb8(gPedPool_d18->AtHandle(gScriptParams[0]));
        return 0;
    case 0x719: // 0x43d3e0 (0)
        Func_43d3e0_lb8(0);
        return 0;
    case 0x71a: { // condition: 0x43d630 (label, ped handle)
        CollectParameters(1);
        char* ped = gPedPool_d18->AtHandle(gScriptParams[0]);
        char s[8];
        ReadTextLabel(s, 8);
        UpdateCompareFlag(Func_43d630_lb8(s, ped));
        return 0;
    }
    case 0x72d: // (0x48df60)
        Func_48df60(command);
        return 0;
    case 0x735: // condition: 0x567c00 (model, 1, "Used in script") -- always false
        CollectParameters(1);
        UpdateCompareFlag(g_c019a8b_lb8.Func_567c00((unsigned short)gScriptParams[0], 1, (int)gUsedInScript_8a3808_lb8));
        return 0;
    case 0x73b: { // vehicle (handle) +0x3db bit 6 = !param
        CollectParameters(2);
        char* v = gVehPoolH_lb8->AtHandle(gScriptParams[0]);
        if (gScriptParams[1])
            v[0x3db] &= 0xbf;
        else
            v[0x3db] |= 0x40;
        return 0;
    }
    case 0x75d: case 0x75e: { // 0x4a1850 / 0x4a1b80 (16-char label)
        char s[0x10];
        ReadTextLabel(s, 0x10);
        if (command == 0x75d)
            Func_4a1850_lb8(s);
        else
            Func_4a1b80_lb8(s);
        return 0;
    }
    case 0x75f: // -> 0xb12038
        gScriptParams[0] = g_b12038_lb8;
        StoreParameters(1);
        return 0;
    case 0x760: // 0xb11b60[param]
        CollectParameters(1);
        gScriptParams[0] = g_b11b60_lb8[gScriptParams[0]];
        StoreParameters(1);
        return 0;
    case 0x761: // 0x4a0cd0 (param) -> value
        CollectParameters(1);
        gScriptParams[0] = Func_4a0cd0_lb8(gScriptParams[0]);
        StoreParameters(1);
        return 0;
    case 0x749: // as 0x708
    case 0x708: { // (decision maker, a): 0x6209c0
        CollectParameters(2);
        int i = GetScriptThingIndex_d18(gScriptParams[0], 7);
        if (i <= 0x13)
            GetDecisionMakers_d18()->Func_6209c0(i, gScriptParams[1]);
        return 0;
    }
    case 0x709: { // add decision maker event response (decision maker, event, task, 4 chances, 2 flags)
        CollectParameters(9);
        int i = GetScriptThingIndex_d18(gScriptParams[0], 7);
        float* f = (float*)gScriptParams;
        float chances[4] = {f[6], f[5], f[3], f[4]}; // the original's stack order
        int tasks[2] = {gScriptParams[8], gScriptParams[7]};
        if (i <= 0x13)
            GetDecisionMakers_d18()->Func_620a10(i, gScriptParams[1], gScriptParams[2], chances, tasks);
        return 0;
    }
    case 0x729: { // (ped, on): on gives task 0x640, off ends a running one (0x656ee0)
        CollectParameters(2);
        int h = gScriptParams[0];
        if (gScriptParams[1] > 0) {
            void* t = TaskNew_d18(0x20);
            if (t)
                t = ((CTask656_d18*)t)->Func_656d50(-1);
            Func_46ad60(h, t, command);
        } else {
            char* ped = gPedPool_d18->AtHandle(h);
            CTask* t = ((CTaskMgr_d18*)(*(char**)(ped + 0x47c) + 4))->FindTaskByTypeInSlot(3, 0x640);
            if (t && t->GetTaskType() == 0x640)
                ((CTask656_d18*)t)->Func_656ee0(ped);
        }
        return 0;
    }
    case 0x74f: // (ped, type): intelligence 0x61d150
        CollectParameters(2);
        UpdateCompareFlag((*(CPedIntelligence_d18**)(gPedPool_d18->AtHandle(gScriptParams[0]) + 0x47c))->Func_61d150(gScriptParams[1]));
        return 0;
    case 0x750: { // (object flag 0x80 at +0x1c) (object, on)
        CollectParameters(2);
        char* o = gObjectPool_d18->AtHandle(gScriptParams[0]);
        if (gScriptParams[1])
            *(unsigned*)(o + 0x1c) |= 0x80;
        else
            *(unsigned*)(o + 0x1c) &= ~0x80u;
        return 0;
    }
    case 0x75c: // does blip exist (handle)
        CollectParameters(1);
        UpdateCompareFlag(Func_59f940_d18(gScriptParams[0]) != -1);
        return 0;
    case 0x762: { // task die (ped)
        CollectParameters(1);
        void* t = TaskNew_d18(0x28);
        if (t)
            t = ((CTaskComplexDie_d18*)t)->Func_652310(0, 0, 0xf, 4.0f, 0.0f, 0, 0, 0, 0);
        Func_46ad60(gScriptParams[0], t, command);
        return 0;
    }
    case 0x70d: // rebuild player (player): clump from its clothes description
        CollectParameters(1);
        Func_5bc1d0_d18(*(int*)gPlayers_c100d0[gScriptParams[0]], 0);
        Func_462c70_d18();
        return 0;
    case 0x767: case 0x76a: { // zone info of a navigation zone (name, value): 0x767 flags +0xf low 5 bits, 0x76a byte +0xa
        char name[8];
        ReadTextLabel(name, 8);
        CollectParameters(1);
        short z = (short)Func_586840_d18(name, 2);
        if (z < 0)
            return 0;
        char* info = gZoneInfo_d18[*(unsigned short*)(gNavigZones_d18[z] + 0x1c)];
        if (command == 0x767)
            info[0xf] ^= (info[0xf] ^ (char)gScriptParams[0]) & 0x1f;
        else
            info[0xa] = (char)gScriptParams[0];
        return 0;
    }
    case 0x746: // set relationship (how, of ped type, to ped type)
        CollectParameters(3);
        SetPedRelationship_472(gScriptParams[0], gScriptParams[1], GetPedTypeBit_472(gScriptParams[2]));
        return 0;
    }
    unsigned label = kCases_472860[command - 1800];
    if (label == 0x4728cc) // commands that do nothing
        return 0;
    if (label != 0x474606)
        gta_missing_at(label, "ProcessCommands1800To1899 case");
    return -1;
}

