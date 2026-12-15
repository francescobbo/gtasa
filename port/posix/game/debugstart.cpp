// macOS port: debug start options, for reaching a scene without playing up to it. Port-only (not original code).
//
//   GTA_NEWGAME=1             skip the front end: a new game, as the menu's "New Game" does (CMenuMgr page 6)
//   GTA_LOAD_SLOT=N           skip the front end: load save slot N (1-8), as the menu's load page does (page 13)
//   GTA_TELEPORT=x,y,z[,area] once the game runs, put the player there, on foot (z <= -100: on the ground); or a name
//                             below; or $N: the point in the script globals at byte N (x, y, z), such as a mission
//                             marker: $1836 = INTRO1 (the INT thread starts it there, on foot), $1860 = INTRO2,
//                             $1848 = Sweet's marker: his next mission (decoded from main.scm)
//   F9 in game                save at once into slot GTA_SAVE_SLOT (default 8), wherever the player is: the game's
//                             own save (0x636e50) without the safehouse script. Save between missions: a save made
//                             during a mission does not bring the mission back.
//   autokey tp:x/y/z[/area]   the same during the run (also a name or $N, or x y z with spaces), with the same wait
//   GTA_POSLOG=1              once a second: the player's position, area, health, breath, the water level there, the
//                             cutscene state, the running mission and the player's car; GTA_POSLOG_MODEL=<id> adds
//                             every car of that model
//   GTA_SKIPSCENES=1          skip cutscenes (Enter) and a mission's scripted scenes (Space and W: pad button 16)
//   GTA_MISSION_TP=x y z      in a mission (started from its marker), once its opening cutscene is over: a teleport
//                             there; then GTA_CAR_TP=x y z moves the player's car once the next scripted scene is
//                             over, and GTA_CAR_TP_KEYS=<letter>*<ms> holds a key (s*2500: reverse into a garage)
//   GTA_NOPAUSE=1             (platform/input.cpp) the game keeps running while its window has no focus
//   F10 in game               pass the running story mission: the mission script jumps to its own "passed" routine
//                             (flags, reward, next mission), then its cleanup, as if the player had finished it
//
// PortDebugFrame runs from the message pump (port/posix/platform/input.cpp), between frames.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Common.h"

// The frame limiter's rate (WinMain, 0x77d543): 30 (a true 30 with the gMinFrameTime fix in LoadingScreen.cpp; the
// original runs at about 26), or GTA_FPS=N. At 60 the BMX moves faster than at 30: not every update scales with the time step.
int PortFrameRate() {
    const char* e = getenv("GTA_FPS");
    int n = e ? atoi(e) : 0;
    return n > 0 ? n : 30;
}
#include "MenuMgr.h"
#include "Zone.h"
#include "Vector.h"
#include "PlayerPed.h"
#include "Vehicle.h"
#include "Pools.h"
#include "Pad.h"
#include "RunningScript.h"
#include "PedIntelligence.h"

extern int gWinMainState;             // 0xd19020: WinMain state (7 front end, 9 game running)
extern unsigned char gMissionPackGame;        // 0xbffbe0: mission pack of the game the menu starts (0 = main game)
bool LoadSlot(int slot);           // 0x5ecdb0: checks a slot's save file and clears the RW objects for its load
char __stdcall SaveSlot(char s);   // 0x636e50: saves into slot s (0-based); 2 = failed
void DeleteRwObjectsNotInArea(int area);  // 0x409870
extern void StreamingLoadScene(float* pos); // 0x40fd60
void StreamingDisableTimer();         // 0x57a8b0
void StreamingEnableTimer();          // 0x57a920
extern unsigned gTimeMs;              // 0xc0fd74: game time (ms)
extern int gCutsceneState;             // 0xbd6f38: 1 a cutscene loads, 2 it runs, 0 none
extern char gMissionActive;           // 0xabbe2a: a mission script runs (0x417 sets it)
float FindGroundZFor2DCoord(float x, float y);  // 0x5829f0

namespace {

struct Place { const char* name; float x, y, z; int area; };
const Place kPlaces[] = {
    // in front of the door of CJ's house in Grove Street: the entrance (enex "CARLS", LAe.ipl) is at
    // 2495.33, -1690.75 and faces north; 4 m north of it does not trigger it (the first mission's start marker
    // is there too, so with the story at that point the mission starts)
    {"cjhouse", 2495.33f, -1686.5f, 13.78f, 0},
};

// Every mission script of main.scm has the shape: root { gosub main; [if wasted_or_busted: gosub failed]; gosub
// cleanup; end }, and main ends in a block that calls REGISTER_MISSION_PASSED (0x318) and returns into the root.
// Passing a mission = run that block with the root's return address as the only one on the gosub stack.
// Offsets are from the mission's start (gScriptSpace + 200000, where 0x417 loads it). Missions with no or several
// 0x318 (side missions, odd jobs, CESAR1, CATALIN, FINALEA/B) are not in the table.
struct MissionPass { const char* name; unsigned start, passed, rootReturn; };
// generated from the PC main.scm (scratch tool missions.py / passed.py): name, passed routine, its 0x318, return into the root
const MissionPass kMissionPasses[] = {
    {"INTRO1", 0x470c, 0x4713, 0x12}, {"INTRO2", 0x357c, 0x357c, 0x12}, {"SWEET1", 0x398b, 0x39c1, 0x12},
    {"SWEET1B", 0x3e6b, 0x3e72, 0x12}, {"SWEET3", 0x326c, 0x326c, 0x12}, {"SWEET2", 0x4f50, 0x4f57, 0x12},
    {"SWEET4", 0x5ce9, 0x5cf8, 0x12}, {"HOODS5", 0x3baa, 0x3bb1, 0x12}, {"SWEET6", 0x8c82, 0x8d1c, 0x12},
    {"SWEET7", 0x7ea6, 0x7eb4, 0x12}, {"CRASH4", 0x18c1, 0x18c8, 0x12}, {"CRASH1", 0xa14b, 0xa166, 0x12},
    {"DRUGS3", 0x4ba1, 0x4bc0, 0x12}, {"GUNS1", 0x9ed4, 0x9f0d, 0x12}, {"RYDER3", 0x46d8, 0x4730, 0x12},
    {"RYDER2", 0xa1ad, 0xa1b2, 0x12}, {"TWAR7", 0x5a8f, 0x5ab0, 0x12}, {"SMOKE2", 0x2c58, 0x2c5f, 0x12},
    {"SMOKE3", 0x4e93, 0x4e9a, 0x12}, {"DRUGS1", 0xcb4b, 0xcb57, 0x12}, {"MUSIC1", 0x3cd6, 0x3cdd, 0x12},
    {"MUSIC2", 0x291f, 0x291f, 0x12}, {"MUSIC3", 0x3c96, 0x3cbc, 0x12}, {"MUSIC5", 0x3e65, 0x3e8b, 0x12},
    {"DRUGS4", 0x108b5, 0x108b5, 0x12}, {"LA1FIN2", 0x4e8b, 0x4f13, 0x12}, {"BCRASH1", 0x3529, 0x3529, 0x12},
    {"CAT1", 0x7f01, 0x7f2c, 0x12}, {"CAT2", 0x7687, 0x76cc, 0x7}, {"CAT3", 0x42aa, 0x432a, 0x12},
    {"CAT4", 0x4796, 0x47c8, 0x12}, {"TRUTH1", 0x400d, 0x405b, 0x12}, {"TRUTH2", 0x2ea6, 0x2ecc, 0x12},
    {"GARAG1", 0x5f7e, 0x5f99, 0x12}, {"DECON", 0x5210, 0x5241, 0x12}, {"SCRASH3", 0x46f0, 0x4739, 0x12},
    {"SCRASH2", 0x52d6, 0x52f3, 0x19}, {"WUZI1", 0x6d47, 0x6d73, 0x12}, {"FARLIE4", 0x1f4d, 0x1f7e, 0x12},
    {"DRIV6", 0x31ed, 0x31f4, 0x12}, {"WUZI2", 0x67dc, 0x67e3, 0x12}, {"WUZI5", 0x50cc, 0x5100, 0x12},
    {"SYN1", 0x38e8, 0x38f6, 0x12}, {"SYN2", 0x7a5b, 0x7a62, 0x12}, {"SYN3", 0x4ad6, 0x4add, 0x12},
    {"SYND4", 0x2fd1, 0x3046, 0x12}, {"SYN6", 0x23d1, 0x2405, 0x12}, {"SYN7", 0x398a, 0x39c8, 0x12},
    {"SYN5", 0x5a81, 0x5ab5, 0x12}, {"DRIV2", 0x3255, 0x325c, 0x12}, {"DRIV3", 0x3e25, 0x3e59, 0x12},
    {"STEAL1", 0x1deb, 0x1df9, 0x12}, {"STEAL2", 0x65af, 0x65ec, 0x12}, {"STEAL4", 0x7830, 0x7877, 0x12},
    {"STEAL5", 0x13fd, 0x143a, 0x12}, {"DSKOOL", 0x5faf, 0x6012, 0x12}, {"ZERO1", 0x433f, 0x436f, 0x7},
    {"ZERO2", 0x24a8, 0x24ad, 0x7}, {"ZERO4", 0x6a58, 0x6a89, 0x12}, {"TORENO2", 0x29db, 0x2a0d, 0x12},
    {"DES3", 0x68fb, 0x691f, 0x12}, {"DESERT4", 0x136, 0x13d, 0x12}, {"DESERT6", 0x28db, 0x28ff, 0x12},
    {"DESERT9", 0x558f, 0x55af, 0x12}, {"MAF4", 0x74e4, 0x75b1, 0x12}, {"DES10", 0x1152, 0x118d, 0x7},
    {"CASINO1", 0x4c56, 0x4c5d, 0x12}, {"CASINO2", 0x4003, 0x4044, 0x12}, {"CASINO3", 0x3731, 0x3738, 0x12},
    {"CASINO7", 0x13f, 0x14b, 0x12}, {"CASINO4", 0xb338, 0xb346, 0x12}, {"CASINO5", 0x3220, 0x322d, 0x12},
    {"CASINO6", 0x79fd, 0x7a3a, 0x12}, {"CASINO9", 0x3098, 0x309f, 0x12}, {"CASIN10", 0x3beb, 0x3bf2, 0x12},
    {"VCRASH1", 0x1f2c, 0x1f53, 0x7}, {"VCR2", 0x13c2, 0x13e2, 0x7}, {"DOC2", 0x33b1, 0x33d4, 0x12},
    {"HEIST1", 0x5c8e, 0x5cab, 0x12}, {"HEIST3", 0x59db, 0x5a08, 0x12}, {"HEIST2", 0x497d, 0x4984, 0x12},
    {"HEIST4", 0x337c, 0x33a2, 0x12}, {"HEIST5", 0x35a7, 0x35ae, 0x12}, {"HEIST9", 0xade4, 0xae8e, 0x12},
    {"MANSIO1", 0x9823, 0x9844, 0x12}, {"MANSIO2", 0xccc3, 0xcceb, 0x12}, {"MANSIO3", 0x1a54, 0x1ac1, 0x12},
    {"MANSON5", 0x326a, 0x3271, 0x12}, {"GROVE1", 0x49c1, 0x49c8, 0x12}, {"GROVE2", 0xc57, 0xc67, 0x12},
    {"RIOT1", 0xbb5, 0xbc3, 0x12}, {"RIOT2", 0x7633, 0x7712, 0x12}, {"FINALEC", 0xe06b, 0xe070, 0x7},
};

bool gStartDone, gTeleportDone, gSaveRequested, gPassRequested;
char gTeleportTo[64];  // a teleport asked during the run (autokey tp:...), in place of GTA_TELEPORT
unsigned gFreeSince;  // game time since the player is in control with no mission (0: not)

// The boot front end: WinMain state 7 runs the menu (0x637a10 with 0x1b) until it closes (field_5c clear) or a
// load is asked (field_60); these do what the menu's pages do, once the menu is open.
void StartFromFrontEnd() {
    if (gStartDone || gWinMainState != 7 || !gMenu.InOptionsMenu) return;
    gStartDone = true;
    if (const char* s = getenv("GTA_LOAD_SLOT")) {
        int slot = atoi(s) - 1;
        if (slot < 0 || slot > 7) { fprintf(stderr, "[port] GTA_LOAD_SLOT=%s: slots are 1-8\n", s); return; }
        gMenu.m_SelectedSlot = (unsigned char)slot;
        if (!LoadSlot(slot)) { fprintf(stderr, "[port] GTA_LOAD_SLOT=%d: no valid save in that slot\n", slot + 1); return; }
        // the menu's load page (0x58c9c0, page 13); field_e5 is set at boot, so no 0x586f50 there
        if (!gMenu.m_MainMenu) gMenu.Func_586f50();
        gMenu.m_bDontDrawFrontEnd = 1;
        gMissionPackGame = 0;
        gMenu.WantsToLoad = 1;
        fprintf(stderr, "[port] GTA_LOAD_SLOT: loading slot %d\n", slot + 1);
    } else if (getenv("GTA_NEWGAME")) {
        // the menu's New Game page at boot (src/menu/MenuMgr.cpp: page 6 with field_e5 set)
        gMissionPackGame = 0;
        gMenu.Func_586f50();
        gMenu.m_bDontDrawFrontEnd = 1;  // as the page-6 action at boot (field_e5 set)
        fprintf(stderr, "[port] GTA_NEWGAME: new game\n");
    }
}

bool ParseTeleport(const char* s, float* p, int* area) {
    for (const Place& pl : kPlaces)
        if (!strcmp(s, pl.name)) { p[0] = pl.x; p[1] = pl.y; p[2] = pl.z; *area = pl.area; return true; }
    *area = 0;
    if (s[0] == '$') {
        int at = atoi(s + 1);
        if (at <= 0 || at + 12 > 200000) return false;
        memcpy(p, gScriptSpace + at, 12);
        return true;
    }
    // "x,y,z[,area]", or with spaces in place of the commas (GTA_AUTOKEYS splits its list on commas)
    char buf[96];
    snprintf(buf, sizeof buf, "%s", s);
    for (char* c = buf; *c; c++)
        if (*c == ' ') *c = ',';
    return sscanf(buf, "%f,%f,%f,%d", &p[0], &p[1], &p[2], area) >= 3;
}

// as the script commands do it: area (0x4bb), load scene (0x3cb), then the ped's position
bool gTeleportInMission; // GTA_MISSION_TP: this teleport runs although a mission runs
void Teleport() {
    const char* s = gTeleportTo[0] ? gTeleportTo : getenv("GTA_TELEPORT");
    if (!s || gTeleportDone) return;
    CPlayerPed* player = FindPlayerPed(-1);
    // in game, the front end closed, and the player in control for a moment: after a load the main script plays
    // the safehouse wake-up with the controls off (0x1b4 -> CPlayerInfo::MakePlayerSafe: pad +0x10e bit 0x20),
    // and it would put the player back in the house
    // and no mission (a new game: the intro mission's cutscene would put the player back too)
    if (!player || gMenu.InOptionsMenu || CPad::GetPad(0)->DisablePlayerControls || (gMissionActive && !gTeleportInMission)) { gFreeSince = 0; return; }
    // 3 s: a new game has a moment in control before the main script launches the intro mission
    if (!gFreeSince) gFreeSince = gTimeMs ? gTimeMs : 1;
    if (gTimeMs - gFreeSince < 3000) return;
    gTeleportDone = true;
    float p[3];
    int area;
    if (!ParseTeleport(s, p, &area)) { fprintf(stderr, "[port] GTA_TELEPORT=%s: want x,y,z[,area] or a name\n", s); return; }
    CPed* ped = (CPed*)player;
    gCurrArea = area;
    ped->m_areaCode = (unsigned char)area;
    DeleteRwObjectsNotInArea(area);
    StreamingDisableTimer();
    StreamingLoadScene(p);
    StreamingEnableTimer();
    if (p[2] <= -100.0f) p[2] = FindGroundZFor2DCoord(p[0], p[1]) + 1.0f;
    // out of a vehicle first, as the script's warp of a char from a car (0x362) does; the vehicle stays
    if (ped->m_nPedFlags & 0x100) {
        ped->m_intelligence->FlushImmediately(true);
        p[2] += ped->GetDistanceFromCentreOfMassToBase();
    }
    CVector v;
    v.x = p[0]; v.y = p[1]; v.z = p[2];
    ped->Teleport(v, 0);
    fprintf(stderr, "[port] GTA_TELEPORT: %.2f, %.2f, %.2f, area %d\n", p[0], p[1], p[2], area);
}

void SaveNow() {
    if (!gSaveRequested) return;
    gSaveRequested = false;
    if (gWinMainState != 9 || !FindPlayerPed(-1)) return;
    const char* s = getenv("GTA_SAVE_SLOT");
    int slot = s ? atoi(s) - 1 : 7;
    if (slot < 0 || slot > 7) slot = 7;
    char r = SaveSlot((char)slot);
    fprintf(stderr, "[port] F9: save into slot %d %s\n", slot + 1, r == 2 ? "FAILED" : "done");
}

void PassMission() {
    if (!gPassRequested) return;
    gPassRequested = false;
    char* mission = gScriptSpace + 200000;
    // a mission's cutscene sets its own area and positions, and the mission body puts them back after it: passing
    // from inside one leaves the player in the cutscene's area (in INTRO1: area 3 in the street)
    if (gCutsceneState) {
        fprintf(stderr, "[port] F10: a cutscene runs: skip it first (Enter), then F10\n");
        return;
    }
    for (CRunningScript* s = gActiveScripts; s; s = s->next) {
        if (!s->isMission || s->base != mission) continue;
        for (const MissionPass& m : kMissionPasses) {
            if (strncasecmp(s->name, m.name, 8) != 0) continue; // 0x3a4 stores the name in lower case
            unsigned short op = (unsigned char)mission[m.passed] | (unsigned char)mission[m.passed + 1] << 8;
            if ((op & 0x7fff) != 0x318) {
                fprintf(stderr, "[port] F10: mission %s: no 0x318 at +%#x (another main.scm?)\n", m.name, m.passed);
                return;
            }
            s->ip = mission + m.start;
            s->stack[0] = mission + m.rootReturn;
            s->sp = 1;
            s->wakeTime = 0;
            s->andOrState = 0;
            s->notFlag = 0;
            s->wastedOrBusted = 0;
            fprintf(stderr, "[port] F10: mission %s passed (script jumps to +%#x)\n", m.name, m.start);
            return;
        }
        fprintf(stderr, "[port] F10: mission %.8s is not in the table\n", s->name);
        return;
    }
    fprintf(stderr, "[port] F10: no mission is running; scripts:");
    for (CRunningScript* s = gActiveScripts; s; s = s->next)
        fprintf(stderr, " %.8s%s", s->name, s->isMission ? "(m)" : "");
    fprintf(stderr, "\n");
}

} // namespace

void PortDebugRequestSave() { gSaveRequested = true; }
void PortDebugRequestPass() { gPassRequested = true; }
void PortDebugRequestTeleport(const char* to) {
    snprintf(gTeleportTo, sizeof gTeleportTo, "%s", to);
    for (char* c = gTeleportTo; *c; c++)
        if (*c == '/') *c = ',';  // the autokey list is comma-separated: tp:x/y/z
    gTeleportDone = false;
    gFreeSince = 0;
}

// GTA_POSLOG=1: once a second of game time, the player's position, breath and vehicle, and the water level the
// game finds there (0x725b30), to see where a run goes wrong without the screen
bool GetWaterLevel(float x, float y, float z, float* level, bool waves, CVector* normal); // 0x725b30
static void PosLog() {
    static const bool on = getenv("GTA_POSLOG") && *getenv("GTA_POSLOG") == '1';
    static unsigned last;
    if (!on || gTimeMs - last < 1000) return;
    last = gTimeMs;
    CPlayerPed* ped = FindPlayerPed(-1);
    if (!ped) return;
    CVector p = *ped->GetPosition();
    float level = 0.0f;
    bool water = GetWaterLevel(p.x, p.y, p.z, &level, false, nullptr);
    fprintf(stderr, "[port] POS t=%u ped %.2f, %.2f, %.2f area %d health %.0f breath %.0f water %s%.2f cutscene %d",
            gTimeMs, p.x, p.y, p.z, (int)ped->m_areaCode, ped->m_fHealth,
            ped->m_playerData ? ped->m_playerData->m_fBreath : -1.0f, water ? "" : "none ", level, gCutsceneState);
    for (CRunningScript* s = gActiveScripts; s; s = s->next)
        if (s->isMission) fprintf(stderr, " mission %.8s", s->name);
    if ((ped->m_nPedFlags & 0x100) && ped->m_pVehicle) {
        CVehicle* v = ped->m_pVehicle;
        CVector q = *v->GetPosition();
        fprintf(stderr, " | veh model %d %.2f, %.2f, %.2f status %d flags3 %#x phys %#x", (int)v->m_modelIndex, q.x, q.y,
                q.z, ((unsigned char)v->m_typeStatus) >> 3, (unsigned char)v->m_vehicleFlagBytes[3],
                (unsigned)v->m_physicalFlags);
    }
    fprintf(stderr, "\n");
    // and every vehicle of model GTA_POSLOG_MODEL (CESAR1: Cesar's car is 567)
    static const int watch = getenv("GTA_POSLOG_MODEL") ? atoi(getenv("GTA_POSLOG_MODEL")) : -1;
    for (int i = 0; watch >= 0 && i < gVehiclePool->size; i++) {
        CVehicle* v = (CVehicle*)gVehiclePool->GetAt(i);
        if (!v || v->m_modelIndex != watch) continue;
        CVector q = *v->GetPosition();
        fprintf(stderr, "[port] POS   veh#%d model %d %.2f, %.2f, %.2f speed %.3f status %d flags3 %#x phys %#x flags %#x health %.0f\n",
                i, watch, q.x, q.y, q.z, v->m_vecMoveSpeed.z, ((unsigned char)v->m_typeStatus) >> 3,
                (unsigned char)v->m_vehicleFlagBytes[3], (unsigned)v->m_physicalFlags, (unsigned)v->m_flags,
                v->m_fHealth);
    }
}

void SetCarCoordinates(CVehicle* veh, float x, float y, float z, int a, char b); // 0x4367a0
void PortQueueKey(char letter, int holdMs); // platform/input.cpp
// GTA_SKIPSCENES=1: every 0.5 s, Enter while a cutscene runs; Space and W (pad button 16, which scripted scenes
// test for a skip) while a mission holds the player's controls
static void SkipScenes() {
    static const bool on = getenv("GTA_SKIPSCENES") && *getenv("GTA_SKIPSCENES") == '1';
    static unsigned last;
    if (!on || gTimeMs - last < 500) return;
    last = gTimeMs;
    if (gCutsceneState == 2)
        PortQueueKey('\r', 100);
    else if (gMissionActive && CPad::GetPad(0)->DisablePlayerControls) {
        PortQueueKey(' ', 100);
        PortQueueKey('w', 100);
    }
}

// GTA_MISSION_TP=<x y z>: a mission started (from its marker, e.g. a save and GTA_TELEPORT='$1848' for Sweet's):
// 3 s after its opening cutscene, a teleport there, which runs although a mission runs (to its next trigger).
// GTA_CAR_TP=<x y z>: then, once the player has had control for 3 s in a car (a scripted scene with a recorded car is
// over), the player's car moved there (as script command 0xab); GTA_CAR_TP_KEYS=<letter>*<ms>: then that key held
// (s*2500: reverse, e.g. into a mod garage)
static void MissionSteps() {
    static int step;
    if (step == 0 && gMissionActive) step = 1;
    if (step == 1) {
        static const char* tp = getenv("GTA_MISSION_TP");
        static unsigned freeSince;
        if (!tp) return;
        if (gCutsceneState) { freeSince = 0; return; }
        if (!freeSince) freeSince = gTimeMs;
        if (gTimeMs - freeSince < 3000) return;
        fprintf(stderr, "[port] GTA_MISSION_TP: %s\n", tp);
        gTeleportInMission = true;
        PortDebugRequestTeleport(tp);
        step = 2;
        return;
    }
    if (step == 2) {
        static const char* carTp = getenv("GTA_CAR_TP");
        static unsigned carAt;
        if (!carTp) return;
        CPlayerPed* pl = FindPlayerPed(-1);
        if (!pl || CPad::GetPad(0)->DisablePlayerControls || !(pl->m_nPedFlags & 0x100) || !pl->m_pVehicle) {
            carAt = 0;
            return;
        }
        if (!carAt) carAt = gTimeMs + 3000;
        if (gTimeMs < carAt) return;
        step = 3;
        float p[3];
        int area;
        if (!ParseTeleport(carTp, p, &area)) {
            fprintf(stderr, "[port] GTA_CAR_TP=%s: want x y z\n", carTp);
            return;
        }
        SetCarCoordinates(pl->m_pVehicle, p[0], p[1], p[2], 0, 1);
        fprintf(stderr, "[port] GTA_CAR_TP: %.2f %.2f %.2f\n", p[0], p[1], p[2]);
        if (const char* k = getenv("GTA_CAR_TP_KEYS"); k && k[0] && k[1] == '*') PortQueueKey(k[0], atoi(k + 2));
    }
}

void PortDebugFrame() {
    StartFromFrontEnd();
    if (gWinMainState == 9) {
        Teleport();
        SaveNow();
        PassMission();
        MissionSteps();
        SkipScenes();
        PosLog();
    }
}
