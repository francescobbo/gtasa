#include "Common.h"
#include "StaticObjects.h"
#include "Darkel.h"
#include "DataGlobals.h"
#include "AudioEngine.h"
#include "HudColours.h"
#include <stdio.h>
#include "Pool.h"
#include "Ped.h"
#include "Vehicle.h"
#include <string.h>
#include <stdlib.h>
#include "PlayerPed.h"
#include "PedGroup.h"
#include "EntryExit.h"
#include "BaseModelInfo.h"
#include "Vector2D.h"
#include "Text.h"
#include "Timer.h"
#include "DataGlobalsC.h"
#include "RGBA.h"
#include "PlayerInfo.h"
#include "Weapon.h"
#include "AEAudioGameState.h"
#include "HudMessages.h"
#include "Font.h"
#include "GameLogic.h"
#include "ControllerCameraDrafts.h"
#include "PedPopulation.h"
#include "SaveGame.h"
#include "Stats.h"
#include "GangWars.h"

// Unit from 0x43f700 (split from Models/AtomicModelInfoFlags.cpp; start: low objmap boundary): trivial functions.
// Placeholder names (Func_<addr>, field_<off>, g_<addr>) wherever no evidence names them.
int gAllRandomPedsThisType = -1; // 0x945cb4


// static initializers (.text$yc 0x898fa0-) and the globals they set
// Every unit that includes a certain header gets its own copy of this float, dynamically initialised
// as that header's 0.0004f * 10.0 (230 copies).
float gGameAccelerationConst_Darkel = 0.0004f; // 0x9145d8
// 0x8992b0 target: ??__EgGameAccelerationConstX10_Darkel@@YAXXZ
float gGameAccelerationConstX10_Darkel = gGameAccelerationConst_Darkel * 10.0; // 0x9e152c
// CDarkel's statics (.bss)
char CDarkel::bProperKillFrenzy;                     // 0x9e1538
char CDarkel::bHeadShotRequired;                     // 0x9e1539
char CDarkel::bStandardSoundAndMessages;             // 0x9e153a
short CDarkel::RegisteredKills[800 * 2];             // 0x9e1540 (0xc80 bytes up to 0x9e21c0)
char* CDarkel::pStartMessage;                        // 0x9e21c0
unsigned int CDarkel::AmmoInterruptedWeapon;         // 0x9e21c4
unsigned int CDarkel::InterruptedWeaponType;         // 0x9e21c8
unsigned int CDarkel::InterruptedWeaponTypeSelected; // 0x9e21cc
unsigned int CDarkel::TimeOfFrenzyStart;             // 0x9e21d0
int CDarkel::PreviousTime;                           // 0x9e21d4
int CDarkel::TimeLimit;                              // 0x9e21d8
int CDarkel::KillsNeeded;                            // 0x9e21dc
int CDarkel::ModelToKill[4];                         // 0x9e21e0
unsigned int CDarkel::WeaponType;                    // 0x9e21f0

// rampage (CDarkel-like; name unproven) state 0x9e21f4, start 0x9e21d0, time limit 0x9e21d8, kills left
// 0x440ac0
CVector2D Subtract2D(const CVector2D& a, const CVector2D& b) {
    return CVector2D(a.x - b.x, a.y - b.y);
}

// 0x9e21dc, text 0x9e21c0, 0x9e153a: the KILLPA intro
// the rampage messages: the brief, the time left (blinking in the last 4 s) and the kills left
// 0x43f700
void CDarkel::DrawMessages() {
    if (gReplayMode == 1)
        return;
    // every case breaks out of the switch: the jump table needs that (the case-2 path ends in the epilogue)
    switch ((unsigned short)CDarkel::Status) {
        case 1:
        case 4: {
            unsigned el = gTimeMs - CDarkel::TimeOfFrenzyStart;
            bool show;
            if (!CDarkel::bStandardSoundAndMessages)
                show = el < 8000;
            else {
                if (el < 3000)
                    goto draw;
                show = el < 11000;
            }
            if (show && CDarkel::pStartMessage)
                PrintBig(CDarkel::pStartMessage, 3000, 0);
        draw:
            FontSetProportional(1);
            FontSetBackground(0, 0);
            FontSetScale((float)((float)gScreenW / 640.0 * 0.5), (float)((float)gScreenH / 448.0));
            FontSetOrientation(2);
            FontSetRightJustifyWrap(0.0f);
            FontSetFontStyle(2);
            FontSetWrapx((float)(640.0 * ((float)gScreenW / 640.0)));
            FontSetEdge(2);
            FontSetDropColor(CRGBA(0, 0, 0, 0xff));
            CRGBA c; // no constructor call in the original: the colour is only passed by address
            FontSetColor(*gHudColours.GetRGBA(&c, 4));
            float y1 = GetYPosBasedOnHealth(1, GetYPosBasedOnHealth(gPlayerIndex, (float)((float)gScreenH / 448.0 * 148.0), 0xc), 0xc);
            float y2 = GetYPosBasedOnHealth(1, GetYPosBasedOnHealth(gPlayerIndex, (float)((float)gScreenH / 448.0 * 20.0 + 148.0 * ((float)gScreenH / 448.0)), 0xc), 0xc);
            if (gPlayerInfos[1].m_ped) {
                double k = (float)gScreenH / 448.0 * 72.0;
                y1 = (float)(y1 + k);
                y2 = (float)(k + y2);
            }
            if (CDarkel::TimeLimit >= 0) {
                unsigned left = CDarkel::TimeLimit - gTimeMs + CDarkel::TimeOfFrenzyStart;
                sprintf(gStatNameBuf, "%d:%02d", left / 60000, left % 60000 / 1000);
                GxtStrcpy(gStatNameBuf, gGxtBuf);
#ifdef GTA_PORT
                // Port: the last 4 s blinked every other frame, ~82 Hz at 165 fps (docs/fps W10). Above 30 fps it
                // blinks on 30 fps frames of game time (gFlashFrame).
                if (left > 4000 || ((PortK() == 1.0f ? CTimer::m_FrameCounter : gFlashFrame) & 1))
#else
                if (left > 4000 || (CTimer::m_FrameCounter & 1))
#endif
                    PrintString((float)((float)gScreenW - (float)gScreenW / 640.0 * 32.0), y1, gGxtBuf);
            }
            sprintf(gStatNameBuf, "%d", CDarkel::KillsNeeded < 0 ? 0 : CDarkel::KillsNeeded);
            GxtStrcpy(gStatNameBuf, gGxtBuf);
            PrintString((float)((float)gScreenW - (float)gScreenW / 640.0 * 32.0), y2, gGxtBuf);
            break;
        }
        case 2:
            if (CDarkel::bStandardSoundAndMessages && gTimeMs - CDarkel::TimeOfFrenzyStart < 5000)
                PrintBig(gText.Get("KILLPA"), 3000, 0);
            break;
        case 3:
            break;
        default:
            break;
    }
}

// 0x43fa50
short CDarkel::ReadStatus() { return CDarkel::Status; }

// 0x43fa60
int CDarkel::FrenzyOnGoing() {
    if (CDarkel::Status != 1 && CDarkel::Status != 4) {
        return 0;
    }
    return 1;
}

// 0x43fb70
bool CDarkel::ThisPedShouldBeKilledForFrenzy(CPed* p0) {
    if (CDarkel::Status == 1 || CDarkel::Status == 4) {
        if (CDarkel::ModelToKill[3] == -1 || p0->m_modelIndex == CDarkel::ModelToKill[3] || p0->m_modelIndex == CDarkel::ModelToKill[2] || p0->m_modelIndex == CDarkel::ModelToKill[1] || p0->m_modelIndex == CDarkel::ModelToKill[0]) {
            if (p0->m_pedType && p0->m_pedType != 1) {
                return true;
            }
            return false;
        }
    }
    return false;
}

// 0x43fbd0
bool CDarkel::ThisVehicleShouldBeKilledForFrenzy(CVehicle* p0) {
    if (CDarkel::Status == 1 || CDarkel::Status == 4) {
        if (CDarkel::ModelToKill[3] != -2 && p0->m_modelIndex != CDarkel::ModelToKill[3] && p0->m_modelIndex != CDarkel::ModelToKill[2] && p0->m_modelIndex != CDarkel::ModelToKill[1] && p0->m_modelIndex != CDarkel::ModelToKill[0]) {
            if (CDarkel::ModelToKill[3] == -3 && p0->m_nVehicleSubType == 9) {
                return true;
            }
            return false;
        } else {
            return true;
        }
    }
    return false;
}

// 0x43ff70
short CDarkel::QueryModelsKilledByPlayer(int a0, int a1) { return CDarkel::RegisteredKills[a1 + a0 * 2]; }

// the running timer (states 1 / 4): ticks the seconds (beeps under 12), runs out into state 3; then, unless
// 0x9e21dc is positive, state 2 (stat 0xa8 with 0x9e1538, 0x626b30(0) on the player)
// 0x440380
void CDarkel::Update() {
    unsigned short st = CDarkel::Status;
    switch (st) {
        case 1:
        case 4:
            break;
        default:
            return;
    }
    unsigned now = gTimeMs;
    int remain = CDarkel::TimeLimit + CDarkel::TimeOfFrenzyStart - now;
    if ((remain <= 0 && CDarkel::TimeLimit >= 0) || (st == 4 && !gPlayerInfos[1].m_ped)) {
        if (st == 4) {
            CGameLogic::GameState = 3;
            gTimeOfLastEvent = now;
        }
        CDarkel::Status = 3;
        gAllRandomPedsThisType = -1;
        CDarkel::TimeOfFrenzyStart = now;
        CDarkel::DealWithWeaponChangeAtEndOfFrenzy();
        st = CDarkel::Status;
        now = gTimeMs;
    } else {
        int secs = remain / 1000;
        if (secs != CDarkel::PreviousTime) {
            if (CDarkel::PreviousTime < 12) {
                AudioEngine.ReportFrontendAudioEvent(0x21, 0.0f, 1.0f);
                st = CDarkel::Status;
                now = gTimeMs;
            }
            CDarkel::PreviousTime = secs;
        }
    }
    if (CDarkel::KillsNeeded > 0)
        return;
    if (st == 4) {
        CGameLogic::GameState = (char)st;
        gTimeOfLastEvent = now;
    }
    CDarkel::Status = 2;
    gAllRandomPedsThisType = -1;
    if (CDarkel::bProperKillFrenzy) {
        IncrementStat(0xa8, 1.0f);
        now = gTimeMs;
    }
    CDarkel::TimeOfFrenzyStart = now;
    FindPlayerPed(-1)->SetWantedLevel(0);
    CDarkel::DealWithWeaponChangeAtEndOfFrenzy();
}

// 0x4404e0
void CDarkel::ResetOnPlayerDeath() {
    SetHelpMessage(0, 1, 0, 0);
    if (CDarkel::Status != 1 && CDarkel::Status != 4) {
        return;
    }
    CDarkel::Status = 3;
    gAllRandomPedsThisType = -1;
    CDarkel::TimeOfFrenzyStart = gTimeMs;
    CDarkel::DealWithWeaponChangeAtEndOfFrenzy();
}

// 0x440530
void CDarkel::FailKillFrenzy() {
    if (CDarkel::Status == 4) {
        CGameLogic::GameState = 3;
        gTimeOfLastEvent = gTimeMs;
    }
    SetHelpMessage(0, 1, 0, 0);
    if (CDarkel::Status != 1 && CDarkel::Status != 4) {
        return;
    }
    CDarkel::Status = 3;
    gAllRandomPedsThisType = -1;
    CDarkel::TimeOfFrenzyStart = gTimeMs;
    CDarkel::DealWithWeaponChangeAtEndOfFrenzy();
}

// 0x4409d0
CRect* CRect::SetFromCenter(float a0, float a1, float a2) {
    left = a0 - a2;
    top = a1 - a2;
    right = a0 + a2;
    bottom = a1 + a2;
    return this;
}

// 0x440a10
void CRect::GetCenter(float* p0, float* p1) {
    *p0 = (right + left) * 0.5;
    *p1 = 0.5 * (top + bottom);
}

// 0x440a40
unsigned short CEntryExit::Func_440a40(unsigned short a0) {
    m_Flags |= a0;
    return a0;
}

// 0x440a50
void CEntryExit::Func_440a50(CVector* p0) {
    p0->x = (m_entranceRect.right + m_entranceRect.left) * 0.5;
    p0->y = 0.5 * (m_entranceRect.top + m_entranceRect.bottom);
    p0->z = m_entranceZ;
}

// 0x440a80
void CPlaceable::SetHeading(float a0) {
    if (m_matrix) {
        m_matrix->SetRotateZOnly(a0);
        return;
    }
    m_placement.heading = a0;
}

// 0x440ae0
CVector2D* CVector2D::Func_440ae0(const CVector2D* p0) {
    x = p0->x;
    y = p0->y;
    return this;
}

// 0x440b20
void CEntryExit::Func_440b20(char a0) { *((char*)&m_ExitAngle + 3) = a0; } // byte +0x2f, the top byte of m_ExitAngle (sic, as the original)

// 0x440b70: ~CPtrList (include/PtrList.h; annotated in World.cpp, where the lod lists are an array)

// 0x440040
// Partial reconstruction. Unwritten call paths stop at their original addresses.
void CDarkel::DealWithWeaponChangeAtEndOfFrenzy() {
    CPlayerPed* ped;   // the player ped (FindPlayerPed)
    CWeaponInfo* wi;   // a weapon info record (GetWeaponInfo)
    CVehicle* veh;     // the player's vehicle (FindPlayerVehicle)
    CPlayerPedData* pd; // the player ped's data (CPed +0x480)
    int iVar2;
    char cVar3;
    unsigned int uVar4;
    unsigned int iSlot; // the ped weapon slot, an index into m_weapons (CWeapon is 0x1c bytes)
    int iVar5;
    int iVar6;

    if (CDarkel::WeaponType == 0x34) {
        iVar6 = 0x1c;
    } else {
        iVar6 = CDarkel::WeaponType;
        if (0x2e < CDarkel::WeaponType) goto LAB_0044019f;
    }
    if (CDarkel::InterruptedWeaponType != 0) {
        wi = GetWeaponInfo((int)CDarkel::InterruptedWeaponType, '\x01');
        gModelInfos[wi->model]->RemoveRef();
    }
    wi = GetWeaponInfo(iVar6, '\x01');
    cVar3 = '\x01';
    iSlot = (unsigned int)(unsigned char)wi->slot;
    ped = FindPlayerPed((-1));
    wi = GetWeaponInfo(ped->m_weapons[iSlot].type, cVar3);
    iVar2 = wi->model;
    ped = FindPlayerPed((-1));
    ((CPed*)ped)->RemoveWeaponModel(iVar2);
    ped = FindPlayerPed((-1));
    ped->m_weapons[iSlot].type = 0;
    ped = FindPlayerPed((-1));
    ped->m_weapons[iSlot].total = 0;
    ped = FindPlayerPed((-1));
    ped->m_weapons[iSlot].inClip = 0;
    ped = FindPlayerPed((-1));
    uVar4 = -1000.0f;
    ped->m_weapons[iSlot].state = 0;
    iVar2 = iVar6;
    FindPlayerPed((-1))->RemoveWeaponAnims(iVar6, -1000.0f);
    wi = GetWeaponInfo(iVar6, '\x01');
    if (0 < gModelInfos[wi->model]->m_nRefCount) {
        wi = GetWeaponInfo(iVar6, '\x01');
        gModelInfos[wi->model]->RemoveRef();
    }
    ped = FindPlayerPed((-1));
    pd = ped->m_playerData;
    wi = GetWeaponInfo((int)CDarkel::InterruptedWeaponTypeSelected, '\x01');
    pd->m_nChosenWeapon = (unsigned char)wi->slot;
    iVar5 = 1;
    iVar6 = CDarkel::InterruptedWeaponType;
    iVar2 = CDarkel::AmmoInterruptedWeapon;
    ped = FindPlayerPed((-1));
    ((CPed*)ped)->GiveWeapon(iVar6, iVar2, iVar5);
LAB_0044019f:
    veh = FindPlayerVehicle(-1, false);
    if (veh != (void*)0x0) {
        ped = FindPlayerPed((-1));
        wi = GetWeaponInfo(ped->m_weapons[ped->m_currentWeaponSlot].type, '\x01');
        iVar6 = wi->model;
        ped = FindPlayerPed((-1));
        ((CPed*)ped)->RemoveWeaponModel(iVar6);
        ped = FindPlayerPed((-1));
        // CPed +0x610 is m_weapons[4].type (0x5a0 + 4 * 0x1c)
        if (ped->m_weapons[4].type == 0) {
            ped = FindPlayerPed((-1));
            ped->m_playerData->m_nChosenWeapon = 0;
            ped = FindPlayerPed((-1));
            cVar3 = ped->m_playerData->m_nChosenWeapon;
        } else {
            ped = FindPlayerPed((-1));
            ped->m_playerData->m_nChosenWeapon = 4;
            ped = FindPlayerPed((-1));
            cVar3 = ped->m_playerData->m_nChosenWeapon;
        }
        iVar6 = (int)cVar3;
        ped = FindPlayerPed((-1));
        ((CPed*)ped)->SetCurrentWeaponSlot(iVar6);
        ped = FindPlayerPed((-1));
        iVar6 = ped->m_weapons[ped->m_currentWeaponSlot].type;
        ped = FindPlayerPed((-1));
        ped->MakeChangesForNewWeapon(iVar6);
    }
    return;
}

// 0x43fa80
void CDarkel::RegisterKillNotByPlayer(CPed* ped, int weaponType) { // weaponType: its only caller (0x4c249d) pushes it, unused
    CPed* player = FindPlayerPed(-1);
    if (ped != player) {
        CPlayerPedData* playerData = FindPlayerPed(-1)->m_playerData;
        int unitIdx = playerData->m_nPlayerGroup;
        if (gPedGroups[unitIdx].membership.IsMember(ped)) {
            DecrementStat(0x44, 2.0f);
            IncrementStat(0xa3, 1.0f);
            DisplayStatUpdate(0, 0x150, 1.0f);
        }
    }
    IncrementStat(0x78, 1.0f);
    switch (ped->m_pedType) {
        case 7:
        case 9:
        case 10:
        case 0xb:
        case 0xc:
        case 0xd:
        case 0xe:
        case 0xf:
        case 0x10:
            IncrementStat(0xef, 1.0f);
            return;
        case 8:
            IncrementStat(0xf0, 1.0f);
            return;
    }
}

// 0x43fc30
void CDarkel::StartFrenzy(int weaponType, int timeLimit, unsigned short killsNeeded, int targetModel1,
                 char* text, int targetModel2, int targetModel3, int targetModel4,
                 char showIntro, char headshotsOnly) {
    ResetGameLogicState(0);
    int actualWeapon = (weaponType == 0x34) ? 0x1c : weaponType;
    if (CGameLogic::IsCoopGameGoingOn()) {
        CDarkel::Status = 4;
        Func_4456e0(0);
    } else {
        CDarkel::Status = 1;
    }
    CDarkel::KillsNeeded = (unsigned int)killsNeeded;
    CDarkel::ModelToKill[2] = targetModel2;
    CDarkel::ModelToKill[3] = targetModel1;
    CDarkel::pStartMessage = text;
    CDarkel::WeaponType = (unsigned int)weaponType;
    CDarkel::ModelToKill[1] = targetModel3;
    CDarkel::ModelToKill[0] = targetModel4;
    char* page00 = gText.Get("PAGE_00");
    CDarkel::bProperKillFrenzy = (CDarkel::pStartMessage == page00) ? 1 : 0;
    if (CDarkel::bProperKillFrenzy) {
        CDarkel::pStartMessage = 0;
    }
    CDarkel::bHeadShotRequired = headshotsOnly;
    CDarkel::bStandardSoundAndMessages = showIntro;
    CDarkel::TimeOfFrenzyStart = gTimeMs;
    CDarkel::PreviousTime = timeLimit / 1000;
    CDarkel::TimeLimit = timeLimit;
    if (actualWeapon < 0x2f) {
        CPed* player = FindPlayerPed(-1);
        CDarkel::InterruptedWeaponTypeSelected = (unsigned int)player->m_weapons[player->m_currentWeaponSlot].type;
        FindPlayerPed(-1)->RemoveWeaponAnims((int)CDarkel::InterruptedWeaponTypeSelected, -1000.0f);

        CWeaponInfo* wInfo = GetWeaponInfo(actualWeapon, 1);
        int slot = wInfo->slot;
        player = FindPlayerPed(-1);
        CDarkel::InterruptedWeaponType = (unsigned int)player->m_weapons[slot].type;

        wInfo = GetWeaponInfo(actualWeapon, 1);
        slot = wInfo->slot;
        player = FindPlayerPed(-1);
        CDarkel::AmmoInterruptedWeapon = (unsigned int)player->m_weapons[slot].total;

        if (CDarkel::InterruptedWeaponType != 0) {
            wInfo = GetWeaponInfo((int)CDarkel::InterruptedWeaponType, 1);
            gModelInfos[wInfo->model]->AddRef();
        }

        for (int i = 0; i < 2; ++i) {
            CPed* p = FindPlayerPed(i);
            if (p != 0) {
                ((CPed*)FindPlayerPed(i))->GiveWeapon(actualWeapon, 30000, 1);
                FindPlayerPed(i)->SetCurrentWeapon(actualWeapon);
                FindPlayerPed(i)->MakeChangesForNewWeapon(actualWeapon);
            }
        }

        if (FindPlayerVehicle(-1, false) != 0) {
            player = FindPlayerPed(-1);
            int savedSlot = (int)(signed char)player->m_playerData->m_nChosenWeapon; // signed: the original loads it with movsx (0x43fe5e)
            ((CPed*)FindPlayerPed(-1))->SetCurrentWeaponSlot(savedSlot);

            player = FindPlayerPed(-1);
            char activeSlot = player->m_currentWeaponSlot;
            CPed* p2 = FindPlayerPed(-1);
            wInfo = GetWeaponInfo(p2->m_weapons[p2->m_currentWeaponSlot].type, 1);
            int clipAmmo;
            if (player->m_weapons[activeSlot].total < (int)wInfo->clipSize) {
                player = FindPlayerPed(-1);
                clipAmmo = player->m_weapons[player->m_currentWeaponSlot].total;
            } else {
                player = FindPlayerPed(-1);
                wInfo = GetWeaponInfo(player->m_weapons[player->m_currentWeaponSlot].type, 1);
                clipAmmo = (int)wInfo->clipSize;
            }
            p2 = FindPlayerPed(-1);
            p2->m_weapons[p2->m_currentWeaponSlot].inClip = clipAmmo;
            FindPlayerPed(-1)->ClearWeaponTarget();
        }
    }
}

// 0x43ff50
void CDarkel::ResetModelsKilledByPlayer(int playerIndex) {
    short* p = &CDarkel::RegisteredKills[playerIndex];
    for (int i = 0; i < 800; ++i) {
        *p = 0;
        p += 2;
    }
}

// 0x43ff90
int CDarkel::FindTotalPedsKilledByPlayer(int playerIndex) {
    int sum = 0;
    for (int i = 0; i < 400; ++i) {
        sum += CDarkel::RegisteredKills[playerIndex + i * 2];
    }
    return sum;
}

// 0x43ffe0
unsigned char CDarkel::CalcFade(unsigned int time, unsigned int startTime, unsigned int endTime) {
    if (time < startTime || time > endTime) {
        return 0;
    }
    if (time < startTime + 500) {
        return (unsigned char)(((time - startTime) * 0xff) / 500);
    }
    if (time > endTime - 500) {
        return (unsigned char)(((endTime - time) * 0xff) / 500);
    }
    return 0xff;
}

// 0x4402a0
bool CDarkel::CheckDamagedWeaponType(int weaponType, int rampageWeapon) {
    if (weaponType == -1) return false;
    if (rampageWeapon == 0x38) {
        switch (weaponType) {
            case 0: return true;
            case 1: return true;
            case 2: return true;
            case 3: return true;
            case 4: return true;
            case 5: return true;
            case 6: return true;
            case 7: return true;
            case 8: return true;
            case 9: return true;
            case 10: return true;
            case 11: return true;
            case 12: return true;
            case 13: return true;
            case 14: return true;
            case 15: return true;
            case 16: return false;
            case 17: return false;
            case 18: return false;
            case 19: return false;
            case 20: return false;
            case 21: return false;
            case 22: return false;
            case 23: return false;
            case 24: return false;
            case 25: return false;
            case 26: return false;
            case 27: return false;
            case 28: return false;
            case 29: return false;
            case 30: return false;
            case 31: return false;
            case 32: return false;
            case 33: return false;
            case 34: return false;
            case 35: return false;
            case 36: return false;
            case 37: return false;
            case 38: return false;
            case 39: return false;
            case 40: return false;
            case 41: return false;
            case 42: return false;
            case 43: return false;
            case 44: return false;
            case 45: return false;
            case 46: return false;
            case 47: return false;
            case 48: return false;
            case 49: return false;
            case 50: return false;
            case 51: return false;
            case 52: return false;
            case 53: return false;
            case 54: return false;
            case 55: return false;
            case 56: return false;
            case 57: return false;
            case 58: return false;
        }
    } else if (rampageWeapon == 0x39) {
        switch (weaponType) {
            case 0: return true;
            case 1: return true;
            case 2: return true;
            case 3: return true;
            case 4: return true;
            case 5: return true;
            case 6: return true;
            case 7: return true;
            case 8: return true;
            case 9: return true;
            case 10: return true;
            case 11: return true;
            case 12: return true;
            case 13: return true;
            case 14: return true;
            case 15: return true;
            case 16: return true;
            case 17: return true;
            case 18: return true;
            case 19: return true;
            case 20: return true;
            case 21: return true;
            case 22: return true;
            case 23: return true;
            case 24: return true;
            case 25: return true;
            case 26: return true;
            case 27: return true;
            case 28: return true;
            case 29: return true;
            case 30: return true;
            case 31: return true;
            case 32: return true;
            case 33: return true;
            case 34: return true;
            case 35: return true;
            case 36: return true;
            case 37: return true;
            case 38: return true;
            case 39: return true;
            case 40: return true;
            case 41: return true;
            case 42: return true;
            case 43: return true;
            case 44: return true;
            case 45: return true;
            case 46: return false;
            case 47: return false;
            case 48: return false;
            case 49: return false;
            case 50: return false;
            case 51: return true;
            case 52: return true;
            case 53: return false;
            case 54: return false;
            case 55: return false;
            case 56: return false;
            case 57: return false;
            case 58: return false;
        }
    }
    return false;
}

// 0x4405a0
void CDarkel::RegisterKillByPlayer(CPed* ped, int weaponType, char headshot, int playerIndex) {
    switch (ped->m_pedType) {
        case 6:
        case 0x11:
            IncrementStat(0x44, 1.5f);
            break;
        case 7:
        case 9:
        case 10:
        case 0xb:
        case 0xc:
        case 0xd:
        case 0xe:
        case 0xf:
        case 0x10:
            IncrementStat(0x44, 0.75f);
            IncrementStat(0xef, 1.0f);
            break;
        case 8:
            DecrementStat(0x44, 5.0f);
            IncrementStat(0xf0, 1.0f);
            CPlayerPedData* playerData = FindPlayerPed(-1)->m_playerData;
            int unitIdx = playerData->m_nPlayerGroup;
            if (gPedGroups[unitIdx].membership.IsMember(ped)) {
                IncrementStat(0xa3, 1.0f);
                DisplayStatUpdate(0, 0x150, 1.0f);
            }
            break;
    }

    if (CDarkel::Status == 1 || CDarkel::Status == 4) {
        bool weaponMatch = false;
        if ((CDarkel::WeaponType == 0x38 || CDarkel::WeaponType == 0x39) && weaponType != -1) {
            if (CDarkel::WeaponType == 0x38) {
                switch (weaponType) {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                    case 7:
                    case 8:
                    case 9:
                    case 0xa:
                    case 0xb:
                    case 0xc:
                    case 0xd:
                    case 0xe:
                    case 0xf:
                        weaponMatch = true;
                        break;
                    default:
                        break;
                }
            } else if (CDarkel::WeaponType == 0x39) {
                switch (weaponType) {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                    case 7:
                    case 8:
                    case 9:
                    case 0xa:
                    case 0xb:
                    case 0xc:
                    case 0xd:
                    case 0xe:
                    case 0xf:
                    case 0x10:
                    case 0x11:
                    case 0x12:
                    case 0x13:
                    case 0x14:
                    case 0x15:
                    case 0x16:
                    case 0x17:
                    case 0x18:
                    case 0x19:
                    case 0x1a:
                    case 0x1b:
                    case 0x1c:
                    case 0x1d:
                    case 0x1e:
                    case 0x1f:
                    case 0x20:
                    case 0x21:
                    case 0x22:
                    case 0x23:
                    case 0x24:
                    case 0x25:
                    case 0x26:
                    case 0x27:
                    case 0x28:
                    case 0x29:
                    case 0x2a:
                    case 0x2b:
                    case 0x2c:
                    case 0x2d:
                    case 0x33:
                    case 0x34:
                        weaponMatch = true;
                        break;
                    default:
                        break;
                }
            }
        }
        if (!weaponMatch) {
            if (weaponType == (int)CDarkel::WeaponType || weaponType == 0x33) {
                weaponMatch = true;
            } else if (weaponType == 0x34) {
                weaponMatch = (CDarkel::WeaponType == 0x1c);
            } else if (weaponType == 0x31) {
                weaponMatch = (CDarkel::WeaponType == 0x32);
            } else if (weaponType == 0x32) {
                weaponMatch = (CDarkel::WeaponType == 0x31);
            } else if (weaponType == 0x25) {
                weaponMatch = (CDarkel::WeaponType == 0x12);
            }
        }
        if (weaponMatch) {
            if (CDarkel::ThisPedShouldBeKilledForFrenzy(ped) && (!CDarkel::bHeadShotRequired || headshot)) {
                CDarkel::KillsNeeded -= 1;
                AudioEngine.ReportFrontendAudioEvent(0x2b, 0.0f, 1.0f);
            }
            unsigned short statId = (ped->m_pedType == 6) ? 0xce : 0xcd;
            IncrementStat(statId, 1.0f);
        }
    }

    CDarkel::RegisteredKills[playerIndex + ped->m_modelIndex * 2] += 1;
    IncrementStat(0x79, 1.0f);
    if ((ped->m_nSecondPedFlags & 0x400) == 0) {
        gStatsB[ped->m_pedType] += 1;
    } else {
        gStatsB[20] += 1;
    }
    if (headshot) {
        IncrementStat(0x82, 1.0f);
    }
    IncrementStat(0xb0, 1.0f);
    if (playerIndex == 0 && (gPlayerInfos[0].m_ped->m_nPedFlags & 0x100) == 0) {
        Func_4467b0(ped->m_pedType);
    }
    if (ped->m_pedType > 0x10) {
        PlayerKilledADealer();
    }
}

// 0x4408d0
void CDarkel::RegisterCarBlownUpByPlayer(CVehicle* vehicle, int playerIndex) {
    if (CDarkel::ThisVehicleShouldBeKilledForFrenzy(vehicle)) {
        CDarkel::KillsNeeded -= 1;
        AudioEngine.ReportFrontendAudioEvent(0x2b, 0.0f, 1.0f);
    }
    CDarkel::RegisteredKills[playerIndex + vehicle->m_modelIndex * 2] += 1;
    int vehType = vehicle->GetVehicleAppearance();
    switch (vehType) {
        case 4:
            IncrementStat(0x7b, 1.0f);
            break;
        case 1:
        case 2:
            IncrementStat(0x7a, 1.0f);
            break;
        case 3:
        case 5:
            IncrementStat(0x7c, 1.0f);
            break;
    }
    if (CDarkel::Status == 1 || CDarkel::Status == 4) {
        if (vehicle->m_modelIndex == 0x1b0) {
            IncrementStat(0xd1, 1.0f);
            return;
        }
        if (vehicle->IsLawEnforcementVehicle()) {
            IncrementStat(0xd0, 1.0f);
            return;
        }
        IncrementStat(0xcf, 1.0f);
    }
}

// CDarkel::Status (0x9e21f4) is not defined here: a short defined in this unit makes Update (0x440380) load it
// with `movzx ebx, word` where the original has `mov bx, word; movzx eax, bx` (40.6% instead of MATCH)

// Retail leaf entries return incoming ECX without accessing storage. The owning
// types are unestablished; fastcall adapters preserve the observed x86 ABI.
// 0x440ab0
void* __fastcall Func_440ab0(void* self) { return self; }
