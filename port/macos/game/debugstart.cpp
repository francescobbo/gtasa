// macOS port: debug start options, for reaching a scene without playing up to it. Port-only (not original code).
//
//   GTA_NEWGAME=1             skip the front end: a new game, as the menu's "New Game" does (CMenuMgr page 6)
//   GTA_LOAD_SLOT=N           skip the front end: load save slot N (1-8), as the menu's load page does (page 13)
//   GTA_TELEPORT=x,y,z[,area] once the game runs, put the player there (z <= -100: on the ground); or a name below
//   F9 in game                save at once into slot GTA_SAVE_SLOT (default 8), wherever the player is: the game's
//                             own save (0x636e50) without the safehouse script. Save between missions: a save made
//                             during a mission does not bring the mission back.
//
// PortDebugFrame runs from the message pump (port/macos/platform/input.cpp), between frames.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Common.h"
#include "MenuMgr.h"
#include "Zone.h"
#include "Vector.h"
#include "PlayerPed.h"
#include "Pad.h"

extern int gField_d19020;             // 0xd19020: WinMain state (7 front end, 9 game running)
extern unsigned char g_bffbe0;        // 0xbffbe0: mission pack of the game the menu starts (0 = main game)
bool Func_5ecdb0(int slot);           // 0x5ecdb0: checks a slot's save file and clears the RW objects for its load
char __stdcall Func_636e50(char s);   // 0x636e50: saves into slot s (0-based); 2 = failed
void DeleteRwObjectsNotInArea(int area);  // 0x409870
extern void LoadScene_40fd60(float* pos); // 0x40fd60
void StreamingDisableTimer();         // 0x57a8b0
void StreamingEnableTimer();          // 0x57a920
float FindGroundZFor2DCoord(float x, float y);  // 0x5829f0

namespace {

struct Place { const char* name; float x, y, z; int area; };
const Place kPlaces[] = {
    // in front of the door of CJ's house in Grove Street: the entrance (enex "CARLS", LAe.ipl) is at
    // 2495.33, -1690.75 and faces north; 4 m north of it does not trigger it (the first mission's start marker
    // is there too, so with the story at that point the mission starts)
    {"cjhouse", 2495.33f, -1686.5f, 13.78f, 0},
};

bool gStartDone, gTeleportDone, gSaveRequested;
int gRunningFrames;

// The boot front end: WinMain state 7 runs the menu (0x637a10 with 0x1b) until it closes (field_5c clear) or a
// load is asked (field_60); these do what the menu's pages do, once the menu is open.
void StartFromFrontEnd() {
    if (gStartDone || gField_d19020 != 7 || !gMenu.field_5c) return;
    gStartDone = true;
    if (const char* s = getenv("GTA_LOAD_SLOT")) {
        int slot = atoi(s) - 1;
        if (slot < 0 || slot > 7) { fprintf(stderr, "[port] GTA_LOAD_SLOT=%s: slots are 1-8\n", s); return; }
        gMenu.m_SelectedSlot = (unsigned char)slot;
        if (!Func_5ecdb0(slot)) { fprintf(stderr, "[port] GTA_LOAD_SLOT=%d: no valid save in that slot\n", slot + 1); return; }
        // the menu's load page (0x58c9c0, page 13); field_e5 is set at boot, so no 0x586f50 there
        if (!gMenu.field_e5) gMenu.Func_586f50();
        gMenu.m_bDontDrawFrontEnd = 1;
        g_bffbe0 = 0;
        gMenu.field_60 = 1;
        fprintf(stderr, "[port] GTA_LOAD_SLOT: loading slot %d\n", slot + 1);
    } else if (getenv("GTA_NEWGAME")) {
        // the menu's New Game page at boot (src/menu/unit_586ad0.cpp: page 6 with field_e5 set)
        g_bffbe0 = 0;
        gMenu.Func_586f50();
        gMenu.m_bDontDrawFrontEnd = 1;  // as the page-6 action at boot (field_e5 set)
        fprintf(stderr, "[port] GTA_NEWGAME: new game\n");
    }
}

bool ParseTeleport(const char* s, float* p, int* area) {
    for (const Place& pl : kPlaces)
        if (!strcmp(s, pl.name)) { p[0] = pl.x; p[1] = pl.y; p[2] = pl.z; *area = pl.area; return true; }
    *area = 0;
    return sscanf(s, "%f,%f,%f,%d", &p[0], &p[1], &p[2], area) >= 3;
}

// as the script commands do it: area (0x4bb), load scene (0x3cb), then the ped's position
void Teleport() {
    const char* s = getenv("GTA_TELEPORT");
    if (!s || gTeleportDone) return;
    CPlayerPed* player = FindPlayerPed(-1);
    // in game, the front end closed, and the player in control for a moment: after a load the main script plays
    // the safehouse wake-up with the controls off (0x1b4 -> CPlayerInfo::MakePlayerSafe: pad +0x10e bit 0x20),
    // and it would put the player back in the house
    if (!player || gMenu.field_5c || CPad::GetPad(0)->field_10e) { gRunningFrames = 0; return; }
    if (++gRunningFrames < 30) return;
    gTeleportDone = true;
    float p[3];
    int area;
    if (!ParseTeleport(s, p, &area)) { fprintf(stderr, "[port] GTA_TELEPORT=%s: want x,y,z[,area] or a name\n", s); return; }
    CPed* ped = (CPed*)player;
    gCurrArea = area;
    ped->m_areaCode = (unsigned char)area;
    DeleteRwObjectsNotInArea(area);
    StreamingDisableTimer();
    LoadScene_40fd60(p);
    StreamingEnableTimer();
    if (p[2] <= -100.0f) p[2] = FindGroundZFor2DCoord(p[0], p[1]) + 1.0f;
    CVector v;
    v.x = p[0]; v.y = p[1]; v.z = p[2];
    ped->Teleport(v, 0);
    fprintf(stderr, "[port] GTA_TELEPORT: %.2f, %.2f, %.2f, area %d\n", p[0], p[1], p[2], area);
}

void SaveNow() {
    if (!gSaveRequested) return;
    gSaveRequested = false;
    if (gField_d19020 != 9 || !FindPlayerPed(-1)) return;
    const char* s = getenv("GTA_SAVE_SLOT");
    int slot = s ? atoi(s) - 1 : 7;
    if (slot < 0 || slot > 7) slot = 7;
    char r = Func_636e50((char)slot);
    fprintf(stderr, "[port] F9: save into slot %d %s\n", slot + 1, r == 2 ? "FAILED" : "done");
}

} // namespace

void PortDebugRequestSave() { gSaveRequested = true; }

void PortDebugFrame() {
    StartFromFrontEnd();
    if (gField_d19020 == 9) {
        Teleport();
        SaveNow();
    }
}
