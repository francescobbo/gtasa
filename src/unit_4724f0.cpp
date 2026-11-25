#include "RunningScript.h"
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
    case 0x746: // set relationship (how, of ped type, to ped type)
        CollectParameters(3);
        SetPedRelationship_472(gScriptParams[0], gScriptParams[1], GetPedTypeBit_472(gScriptParams[2]));
        return 0;
    }
    unsigned label = kCases_472860[command - 1800];
    if (label != 0x474606)
        gta_missing_at(label, "ProcessCommands1800To1899 case");
    return -1;
}

